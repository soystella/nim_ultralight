#include <Ultralight/Defines.h>
#if UL_HAS(MEDIA)
#include <Platform/audio/AudioOutputWASAPI.h>

#include <windows.h>
#include <objbase.h>
#include <Mmdeviceapi.h>
#include <Audioclient.h>
#include <mmreg.h>
#include <ks.h>
#include <ksmedia.h>
#include <avrt.h>

#include <Ultralight/platform/Platform.h>
#include <Ultralight/platform/Logger.h>
#include "../Log.h"

#include <cstdio>

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstring>
#include <shared_mutex>
#include <thread>
#include <vector>

namespace ultralight::platform {

namespace {

template <typename T>
void SafeRelease(T*& p) {
  if (p) {
    p->Release();
    p = nullptr;
  }
}

// Debug-only: logs to the platform Logger at Debug level and OutputDebugStringA; a no-op
// under NDEBUG.
void LogF(const char* fmt, ...) {
#ifndef NDEBUG
  char buf[512];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  detail::Log(LogLevel::Debug, "media.audio", buf);
  OutputDebugStringA(buf);
  OutputDebugStringA("\n");
#else
  (void)fmt;
#endif
}

// Returns 0 for an unrecognized layout, which lets Windows pick a default.
DWORD DefaultChannelMask(uint32_t channels) {
  switch (channels) {
    case 1:
      return SPEAKER_FRONT_CENTER;
    case 2:
      return SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT;
    case 4:
      return SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_BACK_LEFT
             | SPEAKER_BACK_RIGHT;
    case 6:
      return SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_FRONT_CENTER
             | SPEAKER_LOW_FREQUENCY | SPEAKER_BACK_LEFT | SPEAKER_BACK_RIGHT;
    case 8:
      return SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_FRONT_CENTER
             | SPEAKER_LOW_FREQUENCY | SPEAKER_BACK_LEFT | SPEAKER_BACK_RIGHT
             | SPEAKER_SIDE_LEFT | SPEAKER_SIDE_RIGHT;
    default:
      return 0;
  }
}

}  // namespace

// ----- Stream ----------------------------------------------------------------

struct AudioOutputWASAPI::Stream {
  IMMDevice* device = nullptr;
  IAudioClient* client = nullptr;
  IAudioRenderClient* render_client = nullptr;
  IAudioClock* audio_clock = nullptr;
  HANDLE event_handle = nullptr;

  uint32_t channels = 0;
  uint32_t source_sample_rate = 0;
  UINT32 endpoint_buffer_frames = 0;
  UINT64 clock_frequency = 0;

  std::atomic<float> volume{1.0f};
  std::atomic<bool> paused{true};
  std::atomic<bool> started{false};

  // Set by Stop() and DestroyStream(): pushes drop their samples and return
  // instead of waiting for ring space. Flush() clears it, which is how a
  // stopped stream plays again on loop or replay.
  std::atomic<bool> drop_pushes{false};

  // PushSamples holds this shared while writing. Flush() and DestroyStream()
  // set drop_pushes, then take it exclusive, so no push is mid-write when
  // they touch the ring or the IAudioClient.
  std::shared_mutex lifecycle_mutex;

  // SPSC ring (PushSamples -> mixer thread). One frame slot stays empty to
  // tell full from empty.
  std::vector<float> ring;
  size_t capacity_frames = 0;
  std::atomic<size_t> write_idx{0};
  std::atomic<size_t> read_idx{0};

  // Signaled by the mixer after each read; a PushSamples waiting on a full
  // ring wakes here, which paces the decoder to playback.
  std::mutex space_mutex;
  std::condition_variable space_cv;

  // Started last so the thread does not observe half-constructed state.
  std::jthread mixer_thread;

  ~Stream() {
    if (mixer_thread.joinable()) {
      mixer_thread.request_stop();
      if (event_handle)
        SetEvent(event_handle);
      // Wake a waiting PushSamples so it sees the stop without a timeout.
      {
        std::lock_guard<std::mutex> lk(space_mutex);
        space_cv.notify_all();
      }
      mixer_thread.join();
    }
    if (client && started.load(std::memory_order_acquire))
      client->Stop();
    SafeRelease(audio_clock);
    SafeRelease(render_client);
    SafeRelease(client);
    SafeRelease(device);
    if (event_handle) {
      CloseHandle(event_handle);
      event_handle = nullptr;
    }
  }
};

// ----- Ring buffer helpers (SPSC) --------------------------------------------

static size_t RingWrite(AudioOutputWASAPI::Stream& s, const float* src,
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

static size_t RingRead(AudioOutputWASAPI::Stream& s, float* dst,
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
static void RingReset(AudioOutputWASAPI::Stream& s) {
  s.read_idx.store(0, std::memory_order_relaxed);
  s.write_idx.store(0, std::memory_order_release);
}

// ----- Mixer thread ----------------------------------------------------------

// One per Stream, under MMCSS "Pro Audio" so playback isn't preempted. The
// 200 ms wait timeout lets the thread see `stop` if the device stops
// signaling `event_handle`.
static void MixerThreadMain(AudioOutputWASAPI::Stream* s,
                            std::stop_token stop) {
  HRESULT co_hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  DWORD task_index = 0;
  HANDLE mmcss = AvSetMmThreadCharacteristicsW(L"Pro Audio", &task_index);

  const UINT32 buffer_frames = s->endpoint_buffer_frames;
  const UINT32 channels = s->channels;

  while (!stop.stop_requested()) {
    DWORD wait = WaitForSingleObject(s->event_handle, 200);
    if (wait == WAIT_TIMEOUT)
      continue;
    if (wait != WAIT_OBJECT_0)
      break;
    if (s->paused.load(std::memory_order_acquire))
      continue;

    UINT32 padding = 0;
    if (FAILED(s->client->GetCurrentPadding(&padding)))
      continue;
    UINT32 frames_to_fill = buffer_frames - padding;
    if (frames_to_fill == 0)
      continue;

    BYTE* data = nullptr;
    if (FAILED(s->render_client->GetBuffer(frames_to_fill, &data)))
      continue;

    float* out = reinterpret_cast<float*>(data);
    const size_t frames_read = RingRead(*s, out, frames_to_fill);
    const float vol = s->volume.load(std::memory_order_relaxed);
    if (vol != 1.0f) {
      const size_t n = frames_read * channels;
      for (size_t i = 0; i < n; ++i)
        out[i] *= vol;
    }
    if (frames_read < frames_to_fill) {
      std::memset(out + frames_read * channels, 0,
                  (frames_to_fill - frames_read) * channels * sizeof(float));
    }
    s->render_client->ReleaseBuffer(frames_to_fill, 0);

    if (frames_read > 0) {
      std::lock_guard<std::mutex> lk(s->space_mutex);
      s->space_cv.notify_one();
    }
  }

  if (mmcss)
    AvRevertMmThreadCharacteristics(mmcss);
  if (SUCCEEDED(co_hr))
    CoUninitialize();
}

// ----- AudioOutputWASAPI ------------------------------------------------------

AudioOutputWASAPI::AudioOutputWASAPI() {
  HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  com_initialized_ = SUCCEEDED(hr);
  LogF("ctor CoInitializeEx hr=0x%08lx owned=%d",
       static_cast<long>(hr), com_initialized_ ? 1 : 0);

  IMMDeviceEnumerator* enumerator = nullptr;
  HRESULT cc_hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                   CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                   (void**)&enumerator);
  if (FAILED(cc_hr)) {
    LogF("ctor CoCreateInstance(MMDeviceEnumerator) "
         "hr=0x%08lx",
         static_cast<long>(cc_hr));
    return;
  }

  IMMDevice* device = nullptr;
  if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                    &device))) {
    IAudioClient* client = nullptr;
    if (SUCCEEDED(device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                   (void**)&client))) {
      WAVEFORMATEX* mix_format = nullptr;
      if (SUCCEEDED(client->GetMixFormat(&mix_format)) && mix_format) {
        device_format_.channels = mix_format->nChannels;
        device_format_.sample_rate = mix_format->nSamplesPerSec;
        CoTaskMemFree(mix_format);
      }
      client->Release();
    }
    device->Release();
  }
  enumerator->Release();
  LogF("ctor device_format channels=%u rate=%u",
       device_format_.channels, device_format_.sample_rate);
}

AudioOutputWASAPI::~AudioOutputWASAPI() {
  {
    std::lock_guard<std::mutex> lk(mutex_);
    streams_.clear();
  }
  if (com_initialized_)
    CoUninitialize();
}

void AudioOutputWASAPI::CreateStream(uint32_t stream_id,
                                     const AudioStreamFormat& format) {
  LogF("CreateStream id=%u ch=%u rate=%u", stream_id,
       format.channels, format.sample_rate);
  if (format.channels == 0 || format.sample_rate == 0)
    return;

  // The caller's thread may not have joined COM, and CoCreateInstance would
  // then fail with CO_E_NOTINITIALIZED. There's no matching CoUninitialize;
  // the reference lasts only as long as the caller's thread.
  HRESULT init_hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  LogF("CreateStream CoInitializeEx hr=0x%08lx",
       static_cast<long>(init_hr));

  std::lock_guard<std::mutex> lk(mutex_);
  if (streams_.count(stream_id))
    return;

  auto s = std::make_unique<Stream>();
  s->channels = format.channels;
  s->source_sample_rate = format.sample_rate;

  IMMDeviceEnumerator* enumerator = nullptr;
  HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                (void**)&enumerator);
  if (FAILED(hr)) {
    LogF("CoCreateInstance(MMDeviceEnumerator) hr=0x%08lx",
         static_cast<long>(hr));
    return;
  }
  hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &s->device);
  enumerator->Release();
  if (FAILED(hr)) {
    LogF("GetDefaultAudioEndpoint hr=0x%08lx",
         static_cast<long>(hr));
    return;
  }

  hr = s->device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                           (void**)&s->client);
  if (FAILED(hr)) {
    LogF("IAudioClient Activate hr=0x%08lx",
         static_cast<long>(hr));
    return;
  }

  WAVEFORMATEXTENSIBLE wfx = {};
  wfx.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
  wfx.Format.nChannels = static_cast<WORD>(format.channels);
  wfx.Format.nSamplesPerSec = format.sample_rate;
  wfx.Format.wBitsPerSample = 32;
  wfx.Format.nBlockAlign =
      static_cast<WORD>(format.channels * sizeof(float));
  wfx.Format.nAvgBytesPerSec = format.sample_rate * wfx.Format.nBlockAlign;
  wfx.Format.cbSize = sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX);
  wfx.Samples.wValidBitsPerSample = 32;
  wfx.dwChannelMask = DefaultChannelMask(format.channels);
  wfx.SubFormat = KSDATAFORMAT_SUBTYPE_IEEE_FLOAT;

  const REFERENCE_TIME requested_duration = 2000000;  // 200 ms in 100-ns units
  const DWORD stream_flags = AUDCLNT_STREAMFLAGS_EVENTCALLBACK
                             | AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM
                             | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY;
  hr = s->client->Initialize(AUDCLNT_SHAREMODE_SHARED, stream_flags,
                             requested_duration, 0, &wfx.Format, nullptr);
  if (FAILED(hr)) {
    LogF("IAudioClient::Initialize hr=0x%08lx",
         static_cast<long>(hr));
    return;
  }

  s->event_handle = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  if (!s->event_handle) {
    LogF("CreateEventW failed");
    return;
  }
  hr = s->client->SetEventHandle(s->event_handle);
  if (FAILED(hr)) {
    LogF("SetEventHandle hr=0x%08lx",
         static_cast<long>(hr));
    return;
  }

  hr = s->client->GetBufferSize(&s->endpoint_buffer_frames);
  if (FAILED(hr)) {
    LogF("GetBufferSize hr=0x%08lx",
         static_cast<long>(hr));
    return;
  }

  hr = s->client->GetService(__uuidof(IAudioRenderClient),
                             (void**)&s->render_client);
  if (FAILED(hr)) {
    LogF("GetService(RenderClient) hr=0x%08lx",
         static_cast<long>(hr));
    return;
  }

  if (SUCCEEDED(s->client->GetService(__uuidof(IAudioClock),
                                      (void**)&s->audio_clock))) {
    s->audio_clock->GetFrequency(&s->clock_frequency);
  }

  LogF("CreateStream id=%u endpoint_frames=%u OK",
       stream_id, s->endpoint_buffer_frames);

  // Ring capacity: 500 ms at source rate.
  s->capacity_frames = format.sample_rate / 2;
  s->ring.assign((s->capacity_frames + 1) * format.channels, 0.0f);

  Stream* raw = s.get();
  s->mixer_thread = std::jthread(
      [raw](std::stop_token st) { MixerThreadMain(raw, std::move(st)); });

  streams_.emplace(stream_id, std::move(s));
}

void AudioOutputWASAPI::PushSamples(uint32_t stream_id, const float* samples,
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
    if (s->mixer_thread.get_stop_token().stop_requested()
        || s->drop_pushes.load(std::memory_order_acquire))
      break;
  }
}

void AudioOutputWASAPI::SetVolume(uint32_t stream_id, float volume) {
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

void AudioOutputWASAPI::SetPaused(uint32_t stream_id, bool paused) {
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end()) {
    LogF("SetPaused id=%u paused=%d NO_STREAM", stream_id,
         paused ? 1 : 0);
    return;
  }
  Stream& s = *it->second;
  if (paused) {
    s.paused.store(true, std::memory_order_release);
    if (s.client && s.started.load(std::memory_order_acquire)) {
      s.client->Stop();
      s.started.store(false, std::memory_order_release);
    }
    LogF("SetPaused id=%u paused=1", stream_id);
  } else {
    s.paused.store(false, std::memory_order_release);
    if (s.client && !s.started.load(std::memory_order_acquire)) {
      HRESULT hr = s.client->Start();
      if (SUCCEEDED(hr))
        s.started.store(true, std::memory_order_release);
      LogF("SetPaused id=%u paused=0 Start hr=0x%08lx",
           stream_id, static_cast<long>(hr));
    } else {
      LogF("SetPaused id=%u paused=0 already_started",
           stream_id);
    }
  }
}

void AudioOutputWASAPI::Flush(uint32_t stream_id) {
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
  const bool was_paused  = s->paused.load(std::memory_order_acquire);
  LogF("Flush id=%u was_started=%d was_paused=%d",
       stream_id, was_started ? 1 : 0, was_paused ? 1 : 0);
  if (s->client && was_started) {
    s->client->Stop();
    s->started.store(false, std::memory_order_release);
  }
  RingReset(*s);
  if (s->client)
    s->client->Reset();  // zeroes IAudioClock::GetPosition
  // Re-open for pushes (this is how a stopped stream replays).
  s->drop_pushes.store(false, std::memory_order_release);
  // A paused stream stays stopped; the library resumes it with SetPaused().
  if (was_started && !was_paused) {
    if (SUCCEEDED(s->client->Start()))
      s->started.store(true, std::memory_order_release);
  }
}

void AudioOutputWASAPI::Stop(uint32_t stream_id) {
  // The stream stays valid and the mixer plays out the ring. A waiting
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

void AudioOutputWASAPI::DestroyStream(uint32_t stream_id) {
  LogF("DestroyStream id=%u", stream_id);
  std::unique_ptr<Stream> doomed;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    auto it = streams_.find(stream_id);
    if (it == streams_.end())
      return;
    // Signal before releasing mutex_: a push that already holds the shared
    // lock then returns at once instead of waiting on a mixer that's about
    // to be joined.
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
  // `doomed` is freed here, outside mutex_, so joining its mixer thread
  // doesn't block other streams.
}

uint64_t AudioOutputWASAPI::GetPlaybackPosition(uint32_t stream_id) {
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end())
    return 0;
  Stream& s = *it->second;
  if (!s.audio_clock || s.clock_frequency == 0)
    return 0;

  UINT64 position = 0;
  if (FAILED(s.audio_clock->GetPosition(&position, nullptr)))
    return 0;

  // GetPosition() counts in clock_frequency units per second, and the
  // device may run at another rate (AUTOCONVERTPCM), so convert to
  // source-rate frames.
  return static_cast<uint64_t>(
      (static_cast<double>(position) * s.source_sample_rate)
      / static_cast<double>(s.clock_frequency));
}

AudioFormat AudioOutputWASAPI::preferred_output_format() const {
  return device_format_;
}

}  // namespace ultralight::platform

#endif  // UL_HAS(MEDIA)
