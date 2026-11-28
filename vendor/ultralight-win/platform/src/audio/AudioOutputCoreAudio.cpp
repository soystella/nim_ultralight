#include <Ultralight/Defines.h>

#if UL_HAS(MEDIA)

#include <Platform/audio/AudioOutputCoreAudio.h>

#include <AudioToolbox/AudioToolbox.h>
#include <CoreAudio/CoreAudio.h>

#include <Ultralight/platform/Platform.h>
#include <Ultralight/platform/Logger.h>
#include "../Log.h"

#include <cstdarg>
#include <cstdio>
#include <ctime>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <shared_mutex>
#include <vector>

namespace ultralight::platform {

namespace {

// Debug-only: logs to the platform Logger at Debug level; a no-op under NDEBUG.
void LogF(const char* fmt, ...) {
#ifndef NDEBUG
  char buf[512];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  detail::Log(LogLevel::Debug, "media.audio", buf);
#else
  (void)fmt;
#endif
}

// The HAL's output latency for `unit`'s device (device latency + safety
// offset + stream latency) in source-rate frames. A failed query counts as 0,
// which only costs accuracy.
uint64_t QueryOutputLatencyFrames(AudioUnit unit, uint32_t source_sample_rate) {
  if (!unit || source_sample_rate == 0)
    return 0;

  // Ask the unit, not the system: after a default-device switch the system
  // answer can be a device this stream isn't playing to yet.
  AudioDeviceID device = kAudioObjectUnknown;
  UInt32 size = sizeof(device);
  if (AudioUnitGetProperty(unit, kAudioOutputUnitProperty_CurrentDevice,
                           kAudioUnitScope_Global, 0, &device, &size) != noErr
      || device == kAudioObjectUnknown) {
    return 0;
  }

  // The HAL reports latency in device-rate frames.
  AudioObjectPropertyAddress addr = {kAudioDevicePropertyNominalSampleRate,
                                     kAudioObjectPropertyScopeGlobal,
                                     kAudioObjectPropertyElementMain};
  Float64 device_rate = 0.0;
  size = sizeof(device_rate);
  if (AudioObjectGetPropertyData(device, &addr, 0, nullptr, &size, &device_rate)
          != noErr
      || device_rate <= 0.0) {
    return 0;
  }

  auto frame_count = [](AudioObjectID object, AudioObjectPropertySelector sel,
                        AudioObjectPropertyScope scope) -> UInt32 {
    AudioObjectPropertyAddress a = {sel, scope,
                                    kAudioObjectPropertyElementMain};
    UInt32 value = 0;
    UInt32 sz = sizeof(value);
    if (AudioObjectGetPropertyData(object, &a, 0, nullptr, &sz, &value)
        != noErr)
      return 0;
    return value;
  };

  const UInt32 device_latency = frame_count(device, kAudioDevicePropertyLatency,
                                            kAudioObjectPropertyScopeOutput);
  const UInt32 safety_offset =
      frame_count(device, kAudioDevicePropertySafetyOffset,
                  kAudioObjectPropertyScopeOutput);

  UInt32 stream_latency = 0;
  addr.mSelector = kAudioDevicePropertyStreams;
  addr.mScope = kAudioObjectPropertyScopeOutput;
  size = 0;
  if (AudioObjectGetPropertyDataSize(device, &addr, 0, nullptr, &size) == noErr
      && size >= sizeof(AudioStreamID)) {
    std::vector<AudioStreamID> streams(size / sizeof(AudioStreamID));
    if (AudioObjectGetPropertyData(device, &addr, 0, nullptr, &size,
                                   streams.data()) == noErr) {
      stream_latency = frame_count(streams[0], kAudioStreamPropertyLatency,
                                   kAudioObjectPropertyScopeGlobal);
    }
  }

  const UInt32 device_frames = device_latency + safety_offset + stream_latency;
  const uint64_t source_frames = static_cast<uint64_t>(std::llround(
      device_frames * static_cast<double>(source_sample_rate) / device_rate));
  LogF("latency device=%u rate=%.0f dev_latency=%u "
       "safety=%u stream=%u -> %llu source frames",
       static_cast<unsigned>(device), device_rate,
       static_cast<unsigned>(device_latency),
       static_cast<unsigned>(safety_offset),
       static_cast<unsigned>(stream_latency),
       static_cast<unsigned long long>(source_frames));
  return source_frames;
}

}  // namespace

// ----- Stream ----------------------------------------------------------------

struct AudioOutputCoreAudio::Stream {
  // A DefaultOutput unit converts to the device format and follows the system
  // default device on its own.
  AudioUnit unit = nullptr;

  uint32_t channels = 0;
  uint32_t source_sample_rate = 0;

  std::atomic<float> volume{1.0f};
  std::atomic<bool> paused{true};
  std::atomic<bool> started{false};

  // Set by Stop() and DestroyStream(): pushes drop their samples and return
  // instead of waiting for ring space. Flush() clears it, which is how a
  // stopped stream plays again on loop or replay.
  std::atomic<bool> drop_pushes{false};

  // Source-rate frames the render callback has read from the ring: the base
  // of the playback clock. It freezes while paused and doesn't advance across
  // underruns. GetPlaybackPosition() subtracts what's still on its way to the
  // speaker.
  std::atomic<uint64_t> frames_consumed{0};

  // Output latency in source-rate frames (see QueryOutputLatencyFrames),
  // sampled at CreateStream() and each Flush().
  std::atomic<uint64_t> latency_frames{0};

  // The last callback's IO buffer, which has left the ring but not yet
  // reached the speaker.
  std::atomic<uint32_t> last_io_frames{0};

  // CLOCK_UPTIME_RAW ns of the last callback that read frames (0 = none since
  // create, flush, or unpause). After the ring drains, the position advances
  // from here so it reaches the last pushed frame instead of stopping short.
  std::atomic<uint64_t> last_read_time_ns{0};

  // PushSamples holds this shared while writing. Flush() and DestroyStream()
  // set drop_pushes, then take it exclusive, so no push is mid-write when
  // they touch the ring or the AudioUnit.
  std::shared_mutex lifecycle_mutex;

  // SPSC ring (PushSamples -> render callback). One frame slot stays empty to
  // tell full from empty.
  std::vector<float> ring;
  size_t capacity_frames = 0;
  std::atomic<size_t> write_idx{0};
  std::atomic<size_t> read_idx{0};

  // Signaled by the render callback after each read; a PushSamples waiting on
  // a full ring wakes here, which paces the decoder to playback.
  std::mutex space_mutex;
  std::condition_variable space_cv;

  ~Stream() {
    // No push should be in flight by now; wake one anyway as a safety margin.
    drop_pushes.store(true, std::memory_order_release);
    {
      std::lock_guard<std::mutex> lk(space_mutex);
      space_cv.notify_all();
    }
    if (unit) {
      if (started.load(std::memory_order_acquire))
        AudioOutputUnitStop(unit);
      // Stop and Uninitialize wait for the HAL's IO cycle, so no callback can
      // be reading this Stream once they return.
      AudioUnitUninitialize(unit);
      AudioComponentInstanceDispose(unit);
      unit = nullptr;
    }
  }
};

// ----- Ring buffer helpers (SPSC) --------------------------------------------

static size_t RingWrite(AudioOutputCoreAudio::Stream& s, const float* src,
                        size_t frames) {
  const size_t slots = s.capacity_frames + 1;
  const size_t read = s.read_idx.load(std::memory_order_acquire);
  size_t write = s.write_idx.load(std::memory_order_relaxed);
  const size_t avail = (read + slots - write - 1) % slots;
  const size_t to_write = std::min(frames, avail);
  if (to_write == 0)
    return 0;

  const size_t ch = s.channels;
  const size_t chunk1 = std::min(to_write, slots - write);
  std::memcpy(&s.ring[write * ch], src, chunk1 * ch * sizeof(float));
  if (to_write > chunk1) {
    std::memcpy(&s.ring[0], src + chunk1 * ch,
                (to_write - chunk1) * ch * sizeof(float));
  }
  write = (write + to_write) % slots;
  s.write_idx.store(write, std::memory_order_release);
  return to_write;
}

static size_t RingRead(AudioOutputCoreAudio::Stream& s, float* dst,
                       size_t frames) {
  const size_t slots = s.capacity_frames + 1;
  const size_t write = s.write_idx.load(std::memory_order_acquire);
  size_t read = s.read_idx.load(std::memory_order_relaxed);
  const size_t avail = (write + slots - read) % slots;
  const size_t to_read = std::min(frames, avail);
  if (to_read == 0)
    return 0;

  const size_t ch = s.channels;
  const size_t chunk1 = std::min(to_read, slots - read);
  std::memcpy(dst, &s.ring[read * ch], chunk1 * ch * sizeof(float));
  if (to_read > chunk1) {
    std::memcpy(dst + chunk1 * ch, &s.ring[0],
                (to_read - chunk1) * ch * sizeof(float));
  }
  read = (read + to_read) % slots;
  s.read_idx.store(read, std::memory_order_release);
  return to_read;
}

// Call only under exclusive `lifecycle_mutex` (no PushSamples mid-write).
static void RingReset(AudioOutputCoreAudio::Stream& s) {
  s.read_idx.store(0, std::memory_order_relaxed);
  s.write_idx.store(0, std::memory_order_release);
}

// ----- Render callback -------------------------------------------------------

// Runs on the HAL's realtime IO thread and reads in the client (source)
// format, so `frames_consumed` counts source-rate frames. It takes
// `space_mutex` to signal; the producer holds it only around a bounded wait,
// so contention costs push latency, never correctness.
static OSStatus RenderCallback(void* in_ref_con,
                               AudioUnitRenderActionFlags* io_action_flags,
                               const AudioTimeStamp* in_time_stamp,
                               UInt32 in_bus_number,
                               UInt32 in_number_frames,
                               AudioBufferList* io_data) {
  (void)in_time_stamp;
  (void)in_bus_number;
  auto* s = static_cast<AudioOutputCoreAudio::Stream*>(in_ref_con);

  // The interleaved client format yields a single buffer.
  if (!io_data || io_data->mNumberBuffers < 1 || !io_data->mBuffers[0].mData)
    return noErr;

  float* out = static_cast<float*>(io_data->mBuffers[0].mData);
  const size_t channels = s->channels;

  s->last_io_frames.store(in_number_frames, std::memory_order_relaxed);

  // Pause stops the unit; a callback that slips through gets silence.
  if (s->paused.load(std::memory_order_acquire)) {
    std::memset(out, 0, in_number_frames * channels * sizeof(float));
    if (io_action_flags)
      *io_action_flags |= kAudioUnitRenderAction_OutputIsSilence;
    return noErr;
  }

  const size_t frames_read = RingRead(*s, out, in_number_frames);
  const float vol = s->volume.load(std::memory_order_relaxed);
  if (vol != 1.0f) {
    const size_t n = frames_read * channels;
    for (size_t i = 0; i < n; ++i)
      out[i] *= vol;
  }
  if (frames_read < in_number_frames) {
    std::memset(out + frames_read * channels, 0,
                (in_number_frames - frames_read) * channels * sizeof(float));
    if (frames_read == 0 && io_action_flags)
      *io_action_flags |= kAudioUnitRenderAction_OutputIsSilence;
  }

  if (frames_read > 0) {
    s->frames_consumed.fetch_add(frames_read, std::memory_order_relaxed);
    s->last_read_time_ns.store(clock_gettime_nsec_np(CLOCK_UPTIME_RAW),
                               std::memory_order_relaxed);
    std::lock_guard<std::mutex> lk(s->space_mutex);
    s->space_cv.notify_one();
  }

  return noErr;
}

// ----- AudioOutputCoreAudio --------------------------------------------------

AudioOutputCoreAudio::AudioOutputCoreAudio() {
  // Only answers preferred_output_format(), which the library doesn't read.
  // Streams follow the default device on their own, so this can go stale.
  AudioDeviceID device = kAudioObjectUnknown;
  UInt32 size = sizeof(device);
  AudioObjectPropertyAddress addr = {kAudioHardwarePropertyDefaultOutputDevice,
                                     kAudioObjectPropertyScopeGlobal,
                                     kAudioObjectPropertyElementMain};
  OSStatus err = AudioObjectGetPropertyData(kAudioObjectSystemObject, &addr, 0,
                                            nullptr, &size, &device);
  if (err != noErr || device == kAudioObjectUnknown) {
    LogF("ctor default-output query err=%d",
         static_cast<int>(err));
    return;
  }

  Float64 nominal_rate = 0.0;
  size = sizeof(nominal_rate);
  addr.mSelector = kAudioDevicePropertyNominalSampleRate;
  addr.mScope = kAudioObjectPropertyScopeGlobal;
  if (AudioObjectGetPropertyData(device, &addr, 0, nullptr, &size,
                                 &nominal_rate) == noErr
      && nominal_rate > 0.0) {
    device_format_.sample_rate = static_cast<uint32_t>(nominal_rate);
  }

  addr.mSelector = kAudioDevicePropertyStreamConfiguration;
  addr.mScope = kAudioObjectPropertyScopeOutput;
  size = 0;
  if (AudioObjectGetPropertyDataSize(device, &addr, 0, nullptr, &size) == noErr
      && size >= sizeof(AudioBufferList)) {
    std::vector<uint8_t> storage(size);
    auto* list = reinterpret_cast<AudioBufferList*>(storage.data());
    if (AudioObjectGetPropertyData(device, &addr, 0, nullptr, &size, list)
        == noErr) {
      uint32_t total_channels = 0;
      for (UInt32 i = 0; i < list->mNumberBuffers; ++i)
        total_channels += list->mBuffers[i].mNumberChannels;
      if (total_channels > 0)
        device_format_.channels = total_channels;
    }
  }

  LogF("ctor device_format channels=%u rate=%u",
       device_format_.channels, device_format_.sample_rate);
}

AudioOutputCoreAudio::~AudioOutputCoreAudio() {
  // The renderer is destroyed first, so no stream calls are in flight.
  std::lock_guard<std::mutex> lk(mutex_);
  streams_.clear();
}

void AudioOutputCoreAudio::CreateStream(uint32_t stream_id,
                                        const AudioStreamFormat& format) {
  LogF("CreateStream id=%u ch=%u rate=%u", stream_id,
       format.channels, format.sample_rate);
  if (format.channels == 0 || format.sample_rate == 0)
    return;

  std::lock_guard<std::mutex> lk(mutex_);
  if (streams_.count(stream_id))
    return;

  auto s = std::make_unique<Stream>();
  s->channels = format.channels;
  s->source_sample_rate = format.sample_rate;

  AudioComponentDescription desc = {};
  desc.componentType = kAudioUnitType_Output;
  desc.componentSubType = kAudioUnitSubType_DefaultOutput;
  desc.componentManufacturer = kAudioUnitManufacturer_Apple;
  AudioComponent component = AudioComponentFindNext(nullptr, &desc);
  if (!component) {
    LogF("AudioComponentFindNext(DefaultOutput) failed");
    return;
  }

  OSStatus err = AudioComponentInstanceNew(component, &s->unit);
  if (err != noErr || !s->unit) {
    LogF("AudioComponentInstanceNew err=%d",
         static_cast<int>(err));
    return;
  }

  // The unit converts from this client format to the device's, so the render
  // callback always works in source-rate frames.
  AudioStreamBasicDescription asbd = {};
  asbd.mSampleRate = format.sample_rate;
  asbd.mFormatID = kAudioFormatLinearPCM;
  asbd.mFormatFlags = kAudioFormatFlagsNativeFloatPacked;
  asbd.mFramesPerPacket = 1;
  asbd.mChannelsPerFrame = format.channels;
  asbd.mBitsPerChannel = 32;
  asbd.mBytesPerFrame = static_cast<UInt32>(format.channels * sizeof(float));
  asbd.mBytesPerPacket = asbd.mBytesPerFrame;
  err = AudioUnitSetProperty(s->unit, kAudioUnitProperty_StreamFormat,
                             kAudioUnitScope_Input, 0, &asbd, sizeof(asbd));
  if (err != noErr) {
    LogF("SetProperty(StreamFormat) err=%d",
         static_cast<int>(err));
    return;
  }

  // The Stream never moves, so this pointer is valid until ~Stream.
  AURenderCallbackStruct callback = {};
  callback.inputProc = RenderCallback;
  callback.inputProcRefCon = s.get();
  err = AudioUnitSetProperty(s->unit, kAudioUnitProperty_SetRenderCallback,
                             kAudioUnitScope_Input, 0, &callback,
                             sizeof(callback));
  if (err != noErr) {
    LogF("SetProperty(SetRenderCallback) err=%d",
         static_cast<int>(err));
    return;
  }

  err = AudioUnitInitialize(s->unit);
  if (err != noErr) {
    LogF("AudioUnitInitialize err=%d",
         static_cast<int>(err));
    return;
  }

  // The unit picks its device at initialize, so query latency after it.
  s->latency_frames.store(QueryOutputLatencyFrames(s->unit, format.sample_rate),
                          std::memory_order_relaxed);

  // Ring capacity: 500 ms at source rate.
  s->capacity_frames = format.sample_rate / 2;
  s->ring.assign((s->capacity_frames + 1) * format.channels, 0.0f);

  // Streams start paused; SetPaused(false) starts the unit.
  LogF("CreateStream id=%u OK", stream_id);
  streams_.emplace(stream_id, std::move(s));
}

void AudioOutputCoreAudio::PushSamples(uint32_t stream_id, const float* samples,
                                       uint32_t num_frames) {
  if (!samples || num_frames == 0)
    return;

  // Take the shared lifecycle lock before releasing mutex_, so DestroyStream()
  // can't free the Stream while we hold a raw pointer to it.
  Stream* s = nullptr;
  std::shared_lock<std::shared_mutex> push_lock;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    auto it = streams_.find(stream_id);
    if (it == streams_.end())
      return;
    s = it->second.get();
    push_lock = std::shared_lock<std::shared_mutex>(s->lifecycle_mutex);
  }

  if (s->drop_pushes.load(std::memory_order_acquire))
    return;

  // Wait for space whenever the ring is full; this paces the decoder to
  // playback.
  size_t written = 0;
  while (written < num_frames) {
    const size_t chunk = RingWrite(*s, samples + written * s->channels,
                                   num_frames - written);
    written += chunk;
    if (written >= num_frames)
      break;
    // Bounded so a missed wake can't hang teardown.
    std::unique_lock<std::mutex> lk(s->space_mutex);
    s->space_cv.wait_for(lk, std::chrono::milliseconds(50));
    if (s->drop_pushes.load(std::memory_order_acquire))
      break;
  }
}

void AudioOutputCoreAudio::SetVolume(uint32_t stream_id, float volume) {
  if (volume < 0.0f)
    volume = 0.0f;
  if (volume > 1.0f)
    volume = 1.0f;
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end())
    return;
  it->second->volume.store(volume, std::memory_order_relaxed);
}

void AudioOutputCoreAudio::SetPaused(uint32_t stream_id, bool paused) {
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end()) {
    LogF("SetPaused id=%u paused=%d NO_STREAM",
         stream_id, paused ? 1 : 0);
    return;
  }
  Stream& s = *it->second;
  if (paused) {
    s.paused.store(true, std::memory_order_release);
    // Stopping the unit freezes frames_consumed, so the position holds.
    if (s.unit && s.started.load(std::memory_order_acquire)) {
      AudioOutputUnitStop(s.unit);
      s.started.store(false, std::memory_order_release);
    }
    LogF("SetPaused id=%u paused=1", stream_id);
  } else {
    // Otherwise the paused gap would count as played time.
    s.last_read_time_ns.store(0, std::memory_order_relaxed);
    s.paused.store(false, std::memory_order_release);
    if (s.unit && !s.started.load(std::memory_order_acquire)) {
      OSStatus err = AudioOutputUnitStart(s.unit);
      if (err == noErr)
        s.started.store(true, std::memory_order_release);
      LogF("SetPaused id=%u paused=0 Start err=%d",
           stream_id, static_cast<int>(err));
    } else {
      LogF("SetPaused id=%u paused=0 already_started",
           stream_id);
    }
  }
}

void AudioOutputCoreAudio::Flush(uint32_t stream_id) {
  // Same signal-then-barrier as DestroyStream(): RingReset() is safe only
  // once no PushSamples is mid-write.
  Stream* s = nullptr;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    auto it = streams_.find(stream_id);
    if (it == streams_.end())
      return;
    s = it->second.get();
    s->drop_pushes.store(true, std::memory_order_release);
    std::lock_guard<std::mutex> slk(s->space_mutex);
    s->space_cv.notify_all();
  }

  // A concurrent DestroyStream() could free `s` while we wait here. The
  // pipeline never does that (it joins the demux thread, the only Flush
  // caller, first); if it ever could, pin the Stream here and in the other
  // sinks.
  std::unique_lock<std::shared_mutex> barrier(s->lifecycle_mutex);

  const bool was_started = s->started.load(std::memory_order_acquire);
  const bool was_paused = s->paused.load(std::memory_order_acquire);
  LogF("Flush id=%u was_started=%d was_paused=%d",
       stream_id, was_started ? 1 : 0, was_paused ? 1 : 0);
  if (s->unit && was_started) {
    AudioOutputUnitStop(s->unit);
    s->started.store(false, std::memory_order_release);
  }
  RingReset(*s);
  // Reset the clock together with the ring: the library re-anchors its time
  // origin on the first push after a flush.
  s->frames_consumed.store(0, std::memory_order_relaxed);
  s->last_read_time_ns.store(0, std::memory_order_relaxed);
  // The unit may have switched devices since the last query. A mid-playback
  // switch keeps the old latency until the next Flush().
  s->latency_frames.store(
      QueryOutputLatencyFrames(s->unit, s->source_sample_rate),
      std::memory_order_relaxed);
  // Re-open for pushes (this is how a stopped stream replays).
  s->drop_pushes.store(false, std::memory_order_release);
  // A paused stream stays stopped; the library resumes it with SetPaused().
  if (was_started && !was_paused) {
    if (AudioOutputUnitStart(s->unit) == noErr)
      s->started.store(true, std::memory_order_release);
  }
}

void AudioOutputCoreAudio::Stop(uint32_t stream_id) {
  // The stream stays valid and the callback plays out the ring. A waiting
  // PushSamples must return now: the ring drains at playback speed, which
  // would stall the caller's shutdown or cancel.
  LogF("Stop id=%u", stream_id);
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end())
    return;
  Stream& s = *it->second;
  s.drop_pushes.store(true, std::memory_order_release);
  std::lock_guard<std::mutex> slk(s.space_mutex);
  s.space_cv.notify_all();
}

void AudioOutputCoreAudio::DestroyStream(uint32_t stream_id) {
  LogF("DestroyStream id=%u", stream_id);
  std::unique_ptr<Stream> doomed;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    auto it = streams_.find(stream_id);
    if (it == streams_.end())
      return;
    // Signal before releasing mutex_: a push that already holds the shared
    // lock then returns at once instead of waiting on a unit that's about to
    // stop.
    it->second->drop_pushes.store(true, std::memory_order_release);
    {
      std::lock_guard<std::mutex> slk(it->second->space_mutex);
      it->second->space_cv.notify_all();
    }
    doomed = std::move(it->second);
    streams_.erase(it);
  }
  // Wait for any in-flight PushSamples to return before the Stream is freed.
  {
    std::unique_lock<std::shared_mutex> barrier(doomed->lifecycle_mutex);
  }
  // `doomed` is freed here, outside mutex_, so disposing its unit doesn't
  // block other streams.
}

uint64_t AudioOutputCoreAudio::GetPlaybackPosition(uint32_t stream_id) {
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end())
    return 0;
  // The audible frame: frames read plus the time since the last read, less
  // the IO buffer and output latency still in flight. Capped at the frames
  // read, so it never runs ahead of the ring.
  const Stream& s = *it->second;
  const uint64_t consumed = s.frames_consumed.load(std::memory_order_relaxed);
  const uint64_t in_flight = s.latency_frames.load(std::memory_order_relaxed)
                             + s.last_io_frames.load(std::memory_order_relaxed);
  uint64_t played_out = 0;
  const uint64_t last_read = s.last_read_time_ns.load(std::memory_order_relaxed);
  if (last_read != 0 && !s.paused.load(std::memory_order_acquire)) {
    const uint64_t now = clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
    if (now > last_read) {
      played_out = static_cast<uint64_t>(
          static_cast<double>(now - last_read) * 1e-9 * s.source_sample_rate);
    }
  }
  const int64_t pos = static_cast<int64_t>(consumed) + static_cast<int64_t>(played_out)
                      - static_cast<int64_t>(in_flight);
  if (pos <= 0)
    return 0;
  return std::min(static_cast<uint64_t>(pos), consumed);
}

AudioFormat AudioOutputCoreAudio::preferred_output_format() const {
  return device_format_;
}

}  // namespace ultralight::platform

#endif  // UL_HAS(MEDIA)
