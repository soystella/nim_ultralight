#include <Ultralight/Defines.h>

#if UL_HAS(MEDIA)

#include <Platform/audio/AudioOutputPulse.h>
#include <Platform/Defines.h>

#include <pulse/pulseaudio.h>
#include <dlfcn.h>

#include <Ultralight/platform/Platform.h>
#include <Ultralight/platform/Logger.h>
#include "../Log.h"

#include <sys/time.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <shared_mutex>
#include <vector>

namespace ultralight::platform {

// Resolved with dlsym at construction so libpulse is never a link-time
// dependency: a machine without it plays silently instead of failing to load.
#define UL_PULSE_SYMBOLS(X)                                                    \
  X(pa_strerror)                                                               \
  X(pa_threaded_mainloop_new) X(pa_threaded_mainloop_start)                    \
  X(pa_threaded_mainloop_stop) X(pa_threaded_mainloop_free)                    \
  X(pa_threaded_mainloop_get_api) X(pa_threaded_mainloop_lock)                 \
  X(pa_threaded_mainloop_unlock) X(pa_threaded_mainloop_wait)                  \
  X(pa_threaded_mainloop_signal)                                               \
  X(pa_context_new_with_proplist) X(pa_context_connect)                        \
  X(pa_context_disconnect) X(pa_context_unref) X(pa_context_get_state)         \
  X(pa_context_set_state_callback) X(pa_context_get_server_info)               \
  X(pa_context_errno)                                                          \
  X(pa_proplist_new) X(pa_proplist_sets) X(pa_proplist_free)                   \
  X(pa_stream_new_with_proplist) X(pa_stream_unref)                            \
  X(pa_stream_connect_playback) X(pa_stream_disconnect)                        \
  X(pa_stream_get_state) X(pa_stream_set_state_callback)                       \
  X(pa_stream_set_write_callback) X(pa_stream_set_underflow_callback)          \
  X(pa_stream_set_latency_update_callback) X(pa_stream_begin_write)            \
  X(pa_stream_cancel_write) X(pa_stream_write) X(pa_stream_cork)               \
  X(pa_stream_flush) X(pa_stream_update_timing_info) X(pa_stream_get_latency)  \
  X(pa_stream_get_timing_info)                                                 \
  X(pa_operation_cancel) X(pa_operation_unref)

struct PulseApi {
#define UL_PULSE_DECL(name) decltype(&::name) name = nullptr;
  UL_PULSE_SYMBOLS(UL_PULSE_DECL)
#undef UL_PULSE_DECL
  bool loaded = false;
};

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

void LogWarning(const char* message) {
  detail::Log(LogLevel::Warning, "media.audio", message);
}

// Never unloaded: libpulse isn't safe to unload while its threads may exist.
const PulseApi* LoadPulse() {
  static PulseApi api = [] {
    PulseApi result;
#if ULP_TESTING
    // Testing-only: report the library missing so the silent path can be
    // exercised on a machine that has it.
    if (const char* v = std::getenv("UL_APPCORE_NO_PULSE"); v && *v)
      return result;
#endif
    void* lib = dlopen("libpulse.so.0", RTLD_NOW | RTLD_LOCAL);
    if (!lib)
      return result;
    bool ok = true;
#define UL_PULSE_LOAD(name)                                                    \
  result.name = reinterpret_cast<decltype(&::name)>(dlsym(lib, #name));       \
  ok = ok && result.name != nullptr;
    UL_PULSE_SYMBOLS(UL_PULSE_LOAD)
#undef UL_PULSE_LOAD
    result.loaded = ok;
    return result;
  }();
  return api.loaded ? &api : nullptr;
}

// A mainloop timer for a bounded wait: it sets the flag and wakes the waiter.
struct Deadline {
  const PulseApi* api;
  pa_threaded_mainloop* mainloop;
  volatile bool fired = false;
};

void DeadlineCallback(pa_mainloop_api*, pa_time_event*, const struct timeval*, void* userdata) {
  auto* deadline = static_cast<Deadline*>(userdata);
  deadline->fired = true;
  deadline->api->pa_threaded_mainloop_signal(deadline->mainloop, 0);
}

pa_time_event* ArmDeadline(const PulseApi* api, pa_threaded_mainloop* mainloop, int timeout_ms,
                           Deadline* deadline) {
  pa_mainloop_api* loop_api = api->pa_threaded_mainloop_get_api(mainloop);
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  tv.tv_sec += timeout_ms / 1000;
  tv.tv_usec += (timeout_ms % 1000) * 1000;
  if (tv.tv_usec >= 1000000) {
    tv.tv_sec += 1;
    tv.tv_usec -= 1000000;
  }
  return loop_api->time_new(loop_api, &tv, DeadlineCallback, deadline);
}

void DisarmDeadline(const PulseApi* api, pa_threaded_mainloop* mainloop, pa_time_event* timer) {
  if (timer)
    api->pa_threaded_mainloop_get_api(mainloop)->time_free(timer);
}

}  // namespace

// ----- Stream ----------------------------------------------------------------

struct AudioOutputPulse::Stream {
  const PulseApi* api = nullptr;
  pa_threaded_mainloop* mainloop = nullptr;
  pa_stream* stream = nullptr;

  uint32_t channels = 0;
  uint32_t source_sample_rate = 0;

  std::atomic<float> volume{1.0f};
  std::atomic<bool> paused{true};
  // The context or the stream failed (the server died): pushes return at
  // once and the position reads 0 from then on.
  std::atomic<bool> dead{false};

  // Set by Stop() and DestroyStream(): pushes drop their samples and return
  // instead of waiting for ring space. Flush() clears it, which is how a
  // stopped stream plays again on loop or replay.
  std::atomic<bool> drop_pushes{false};

  // Source-rate frames written to the server since CreateStream() or
  // Flush(): the base of the playback clock. The server's own stream time
  // can't be used (it doesn't reset on flush and counts underrun silence).
  std::atomic<uint64_t> frames_written{0};

  // The position reads 0 until the first timing update after a flush, since
  // the latency reported before it describes the discarded audio.
  std::atomic<uint32_t> timing_updates{0};
  std::atomic<uint32_t> timing_updates_at_flush{0};
  // In source-rate frames; used when a query has no fresh data.
  std::atomic<uint64_t> last_latency_frames{0};

  std::atomic<uint32_t> underflows{0};

  // PushSamples holds this shared while writing. Flush() and DestroyStream()
  // set drop_pushes, then take it exclusive, so no push is mid-write when
  // they touch the ring or the stream.
  std::shared_mutex lifecycle_mutex;

  // SPSC ring (PushSamples -> write callback). One frame slot stays empty to
  // tell full from empty.
  std::vector<float> ring;
  size_t capacity_frames = 0;
  std::atomic<size_t> write_idx{0};
  std::atomic<size_t> read_idx{0};

  // Signaled by the write callback after each read; a PushSamples waiting on
  // a full ring wakes here, which paces the decoder to playback.
  std::mutex space_mutex;
  std::condition_variable space_cv;

  ~Stream() {
    drop_pushes.store(true, std::memory_order_release);
    {
      std::lock_guard<std::mutex> lk(space_mutex);
      space_cv.notify_all();
    }
    if (stream) {
      // With the callbacks cleared under the mainloop lock, none can run
      // against this Stream after it's freed.
      api->pa_threaded_mainloop_lock(mainloop);
      api->pa_stream_set_write_callback(stream, nullptr, nullptr);
      api->pa_stream_set_state_callback(stream, nullptr, nullptr);
      api->pa_stream_set_underflow_callback(stream, nullptr, nullptr);
      api->pa_stream_set_latency_update_callback(stream, nullptr, nullptr);
      api->pa_stream_disconnect(stream);
      api->pa_stream_unref(stream);
      api->pa_threaded_mainloop_unlock(mainloop);
      stream = nullptr;
    }
  }
};

// ----- Ring buffer helpers (SPSC) --------------------------------------------

static size_t RingWrite(AudioOutputPulse::Stream& s, const float* src, size_t frames) {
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
  if (to_write > chunk1)
    std::memcpy(&s.ring[0], src + chunk1 * ch, (to_write - chunk1) * ch * sizeof(float));
  write = (write + to_write) % slots;
  s.write_idx.store(write, std::memory_order_release);
  return to_write;
}

static size_t RingRead(AudioOutputPulse::Stream& s, float* dst, size_t frames) {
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
  if (to_read > chunk1)
    std::memcpy(dst + chunk1 * ch, &s.ring[0], (to_read - chunk1) * ch * sizeof(float));
  read = (read + to_read) % slots;
  s.read_idx.store(read, std::memory_order_release);
  return to_read;
}

// Call only under exclusive `lifecycle_mutex` (no PushSamples mid-write).
static void RingReset(AudioOutputPulse::Stream& s) {
  s.read_idx.store(0, std::memory_order_relaxed);
  s.write_idx.store(0, std::memory_order_release);
}

// ----- Mainloop callbacks (the mainloop thread, its lock held) ---------------

// Writes nothing when the ring is empty, since zero-fill would count silence
// in frames_written. With prebuf 0 the server plays silence on its own.
static void WriteCallback(pa_stream* stream, size_t nbytes, void* userdata) {
  auto* s = static_cast<AudioOutputPulse::Stream*>(userdata);
  if (s->paused.load(std::memory_order_acquire) || s->dead.load(std::memory_order_acquire))
    return;
  const size_t frame_bytes = s->channels * sizeof(float);
  if (frame_bytes == 0)
    return;
  void* data = nullptr;
  size_t bytes = nbytes;
  if (s->api->pa_stream_begin_write(stream, &data, &bytes) < 0 || !data || bytes < frame_bytes)
    return;
  const size_t frames_read = RingRead(*s, static_cast<float*>(data), bytes / frame_bytes);
  if (frames_read == 0) {
    s->api->pa_stream_cancel_write(stream);
    return;
  }
  const float vol = s->volume.load(std::memory_order_relaxed);
  if (vol != 1.0f) {
    float* out = static_cast<float*>(data);
    const size_t n = frames_read * s->channels;
    for (size_t i = 0; i < n; ++i)
      out[i] *= vol;
  }
  s->api->pa_stream_write(stream, data, frames_read * frame_bytes, nullptr, 0, PA_SEEK_RELATIVE);
  s->frames_written.fetch_add(frames_read, std::memory_order_relaxed);
  std::lock_guard<std::mutex> lk(s->space_mutex);
  s->space_cv.notify_one();
}

static void LatencyUpdateCallback(pa_stream* stream, void* userdata) {
  auto* s = static_cast<AudioOutputPulse::Stream*>(userdata);
  pa_usec_t usec = 0;
  int negative = 0;
  if (s->api->pa_stream_get_latency(stream, &usec, &negative) == 0) {
    const uint64_t frames = negative ? 0 : usec * s->source_sample_rate / 1000000ULL;
    s->last_latency_frames.store(frames, std::memory_order_relaxed);
  }
  s->timing_updates.fetch_add(1, std::memory_order_release);
  s->api->pa_threaded_mainloop_signal(s->mainloop, 0);
}

static void UnderflowCallback(pa_stream*, void* userdata) {
  auto* s = static_cast<AudioOutputPulse::Stream*>(userdata);
  s->underflows.fetch_add(1, std::memory_order_relaxed);
}

static void StreamStateCallback(pa_stream* stream, void* userdata) {
  auto* s = static_cast<AudioOutputPulse::Stream*>(userdata);
  const pa_stream_state_t state = s->api->pa_stream_get_state(stream);
  if (state == PA_STREAM_FAILED || state == PA_STREAM_TERMINATED) {
    // A parked push must wake and return, or a teardown join would hang.
    s->dead.store(true, std::memory_order_release);
    s->drop_pushes.store(true, std::memory_order_release);
    std::lock_guard<std::mutex> lk(s->space_mutex);
    s->space_cv.notify_all();
  }
  s->api->pa_threaded_mainloop_signal(s->mainloop, 0);
}

static void OperationDoneCallback(pa_stream*, int, void* userdata) {
  *static_cast<volatile bool*>(userdata) = true;
}

// ----- AudioOutputPulse ------------------------------------------------------

namespace {

struct ServerInfoCapture {
  const PulseApi* api;
  pa_threaded_mainloop* mainloop;
  volatile bool done = false;
  AudioFormat format{2, 48000};
};

void ServerInfoCallback(pa_context*, const pa_server_info* info, void* userdata) {
  auto* capture = static_cast<ServerInfoCapture*>(userdata);
  if (info && info->sample_spec.rate > 0 && info->sample_spec.channels > 0) {
    capture->format.channels = info->sample_spec.channels;
    capture->format.sample_rate = info->sample_spec.rate;
  }
  capture->done = true;
  capture->api->pa_threaded_mainloop_signal(capture->mainloop, 0);
}

// The context state callback only wakes the constructor's wait.
void ContextSignalCallback(pa_context*, void* userdata) {
  auto* capture = static_cast<ServerInfoCapture*>(userdata);
  capture->api->pa_threaded_mainloop_signal(capture->mainloop, 0);
}

}  // namespace

bool AudioOutputPulse::WaitLocked(const volatile bool& done, int timeout_ms) {
  Deadline deadline{ api_, mainloop_ };
  pa_time_event* timer = ArmDeadline(api_, mainloop_, timeout_ms, &deadline);
  while (!done && !deadline.fired)
    api_->pa_threaded_mainloop_wait(mainloop_);
  DisarmDeadline(api_, mainloop_, timer);
  return done;
}

AudioOutputPulse::AudioOutputPulse() {
  api_ = LoadPulse();
  if (!api_) {
    LogWarning("libpulse.so.0 not found; media plays silently.");
    return;
  }
  mainloop_ = api_->pa_threaded_mainloop_new();
  if (!mainloop_)
    return;
  ServerInfoCapture capture{ api_, mainloop_ };

  pa_proplist* props = api_->pa_proplist_new();
  api_->pa_proplist_sets(props, PA_PROP_MEDIA_ROLE, "video");
  api_->pa_threaded_mainloop_lock(mainloop_);
  context_ = api_->pa_context_new_with_proplist(api_->pa_threaded_mainloop_get_api(mainloop_),
                                                "Ultralight", props);
  api_->pa_proplist_free(props);
  bool connected = false;
  if (context_) {
    api_->pa_context_set_state_callback(context_, ContextSignalCallback, &capture);
    if (api_->pa_context_connect(context_, nullptr, PA_CONTEXT_NOFLAGS, nullptr) >= 0
        && api_->pa_threaded_mainloop_start(mainloop_) >= 0) {
      // The connect completes on the mainloop thread; a missing server
      // fails within the local round trip, a stalled one at the deadline.
      Deadline deadline{ api_, mainloop_ };
      pa_time_event* timer = ArmDeadline(api_, mainloop_, 2000, &deadline);
      for (;;) {
        const pa_context_state_t state = api_->pa_context_get_state(context_);
        if (state == PA_CONTEXT_READY) {
          connected = true;
          break;
        }
        if (state == PA_CONTEXT_FAILED || state == PA_CONTEXT_TERMINATED || deadline.fired)
          break;
        api_->pa_threaded_mainloop_wait(mainloop_);
      }
      DisarmDeadline(api_, mainloop_, timer);
    }
  }
  if (connected) {
    // The default sink's format answers preferred_output_format().
    if (pa_operation* op = api_->pa_context_get_server_info(context_, ServerInfoCallback,
                                                           &capture)) {
      if (WaitLocked(capture.done, 1000))
        device_format_ = capture.format;
      else
        api_->pa_operation_cancel(op);  // a late reply would write into this frame
      api_->pa_operation_unref(op);
    }
    // The capture lives on this stack: the state callback must not outlive it.
    api_->pa_context_set_state_callback(context_, nullptr, nullptr);
  }
  api_->pa_threaded_mainloop_unlock(mainloop_);
  available_ = connected;
  if (!connected)
    LogWarning("No sound server answered; media plays silently.");
  LogF("ctor available=%d device_format channels=%u rate=%u",
       available_ ? 1 : 0, device_format_.channels, device_format_.sample_rate);
}

AudioOutputPulse::~AudioOutputPulse() {
  // The renderer is destroyed first, so no stream calls are in flight.
  {
    std::lock_guard<std::mutex> lk(mutex_);
    streams_.clear();
  }
  if (!api_ || !mainloop_)
    return;
  if (context_) {
    api_->pa_threaded_mainloop_lock(mainloop_);
    api_->pa_context_set_state_callback(context_, nullptr, nullptr);
    api_->pa_context_disconnect(context_);
    api_->pa_context_unref(context_);
    api_->pa_threaded_mainloop_unlock(mainloop_);
  }
  // Stop without the lock held: the thread must be able to finish its turn.
  api_->pa_threaded_mainloop_stop(mainloop_);
  api_->pa_threaded_mainloop_free(mainloop_);
}

void AudioOutputPulse::CreateStream(uint32_t stream_id, const AudioStreamFormat& format) {
  LogF("CreateStream id=%u ch=%u rate=%u", stream_id, format.channels,
       format.sample_rate);
  if (!available_ || format.channels == 0 || format.sample_rate == 0)
    return;

  std::lock_guard<std::mutex> lk(mutex_);
  if (streams_.count(stream_id))
    return;

  auto s = std::make_unique<Stream>();
  s->api = api_;
  s->mainloop = mainloop_;
  s->channels = format.channels;
  s->source_sample_rate = format.sample_rate;
  // Ring capacity: 500 ms at source rate.
  s->capacity_frames = format.sample_rate / 2;
  s->ring.assign((s->capacity_frames + 1) * format.channels, 0.0f);

  pa_sample_spec spec;
  spec.format = PA_SAMPLE_FLOAT32LE;
  spec.rate = format.sample_rate;
  spec.channels = static_cast<uint8_t>(std::min<uint32_t>(format.channels, PA_CHANNELS_MAX));
  // prebuf 0: the default re-buffers a whole tlength after every underrun,
  // adding latency per decode hiccup. With 0 the server plays silence through
  // it and the clock holds.
  pa_buffer_attr attr;
  attr.maxlength = static_cast<uint32_t>(-1);
  attr.tlength = static_cast<uint32_t>(format.sample_rate / 5 * format.channels * sizeof(float));
  attr.prebuf = 0;
  attr.minreq = static_cast<uint32_t>(-1);
  attr.fragsize = static_cast<uint32_t>(-1);

  api_->pa_threaded_mainloop_lock(mainloop_);
  pa_proplist* props = api_->pa_proplist_new();
  api_->pa_proplist_sets(props, PA_PROP_MEDIA_ROLE, "video");
  s->stream = api_->pa_stream_new_with_proplist(context_, "Ultralight media", &spec, nullptr,
                                                props);
  api_->pa_proplist_free(props);
  bool ready = false;
  if (s->stream) {
    api_->pa_stream_set_state_callback(s->stream, StreamStateCallback, s.get());
    api_->pa_stream_set_write_callback(s->stream, WriteCallback, s.get());
    api_->pa_stream_set_underflow_callback(s->stream, UnderflowCallback, s.get());
    api_->pa_stream_set_latency_update_callback(s->stream, LatencyUpdateCallback, s.get());
    const auto flags = static_cast<pa_stream_flags_t>(
        PA_STREAM_START_CORKED | PA_STREAM_INTERPOLATE_TIMING | PA_STREAM_AUTO_TIMING_UPDATE
        | PA_STREAM_ADJUST_LATENCY);
    if (api_->pa_stream_connect_playback(s->stream, nullptr, &attr, flags, nullptr, nullptr)
        >= 0) {
      Deadline deadline{ api_, mainloop_ };
      pa_time_event* timer = ArmDeadline(api_, mainloop_, 2000, &deadline);
      for (;;) {
        const pa_stream_state_t state = api_->pa_stream_get_state(s->stream);
        if (state == PA_STREAM_READY) {
          ready = true;
          break;
        }
        if (state == PA_STREAM_FAILED || state == PA_STREAM_TERMINATED || deadline.fired)
          break;
        api_->pa_threaded_mainloop_wait(mainloop_);
      }
      DisarmDeadline(api_, mainloop_, timer);
    }
  }
  api_->pa_threaded_mainloop_unlock(mainloop_);

  if (!ready) {
    LogF("CreateStream id=%u stream not ready: %s", stream_id,
         api_->pa_strerror(api_->pa_context_errno(context_)));
    // ~Stream disconnects whatever was created; the media plays silently.
    return;
  }
  // Streams start corked; SetPaused(false) uncorks.
  LogF("CreateStream id=%u OK", stream_id);
  streams_.emplace(stream_id, std::move(s));
}

void AudioOutputPulse::PushSamples(uint32_t stream_id, const float* samples,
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
    const size_t chunk = RingWrite(*s, samples + written * s->channels, num_frames - written);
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

void AudioOutputPulse::SetVolume(uint32_t stream_id, float volume) {
  volume = std::clamp(volume, 0.0f, 1.0f);
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end())
    return;
  it->second->volume.store(volume, std::memory_order_relaxed);
}

void AudioOutputPulse::SetPaused(uint32_t stream_id, bool paused) {
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end()) {
    LogF("SetPaused id=%u paused=%d NO_STREAM", stream_id, paused ? 1 : 0);
    return;
  }
  Stream& s = *it->second;
  s.paused.store(paused, std::memory_order_release);
  if (s.dead.load(std::memory_order_acquire))
    return;
  // Corking freezes the server's timing, so the clock holds while paused. An
  // uncork requests a timing update so the position moves right away.
  api_->pa_threaded_mainloop_lock(mainloop_);
  if (pa_operation* op = api_->pa_stream_cork(s.stream, paused ? 1 : 0, nullptr, nullptr))
    api_->pa_operation_unref(op);
  if (!paused) {
    if (pa_operation* op = api_->pa_stream_update_timing_info(s.stream, nullptr, nullptr))
      api_->pa_operation_unref(op);
  }
  api_->pa_threaded_mainloop_unlock(mainloop_);
  LogF("SetPaused id=%u paused=%d", stream_id, paused ? 1 : 0);
}

void AudioOutputPulse::Flush(uint32_t stream_id) {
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

  LogF("Flush id=%u paused=%d", stream_id,
       s->paused.load(std::memory_order_acquire) ? 1 : 0);
  // Empty the ring before the server flush, under the mainloop lock, so the
  // write callback can't re-feed pre-seek samples.
  api_->pa_threaded_mainloop_lock(mainloop_);
  RingReset(*s);
  // Reset the clock together with the ring: the library re-anchors its time
  // origin on the first push after a flush.
  s->frames_written.store(0, std::memory_order_relaxed);
  if (!s->dead.load(std::memory_order_acquire)) {
    volatile bool done = false;
    if (pa_operation* op = api_->pa_stream_flush(s->stream, OperationDoneCallback,
                                                 const_cast<bool*>(&done))) {
      // Wait so the next timing update describes the flushed stream. The
      // cork state is untouched, so a paused stream stays paused.
      if (!WaitLocked(done, 500))
        api_->pa_operation_cancel(op);  // a late reply would write into this frame
      api_->pa_operation_unref(op);
    }
    s->timing_updates_at_flush.store(s->timing_updates.load(std::memory_order_acquire),
                                     std::memory_order_release);
    if (pa_operation* op = api_->pa_stream_update_timing_info(s->stream, nullptr, nullptr))
      api_->pa_operation_unref(op);
  }
  api_->pa_threaded_mainloop_unlock(mainloop_);
  // Re-open for pushes (this is how a stopped stream replays).
  if (!s->dead.load(std::memory_order_acquire))
    s->drop_pushes.store(false, std::memory_order_release);
}

void AudioOutputPulse::Stop(uint32_t stream_id) {
  // The stream stays valid and the server plays out the ring. A waiting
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

void AudioOutputPulse::DestroyStream(uint32_t stream_id) {
  LogF("DestroyStream id=%u", stream_id);
  std::unique_ptr<Stream> doomed;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    auto it = streams_.find(stream_id);
    if (it == streams_.end())
      return;
    // Signal before releasing mutex_: a push that already holds the shared
    // lock then returns at once.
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
  doomed.reset();
}

uint64_t AudioOutputPulse::GetPlaybackPosition(uint32_t stream_id) {
  std::lock_guard<std::mutex> lk(mutex_);
  auto it = streams_.find(stream_id);
  if (it == streams_.end())
    return 0;
  Stream& s = *it->second;
  if (s.dead.load(std::memory_order_acquire))
    return 0;
  // Frames written minus the server's latency, never below 0. It stays 0
  // until the first timing update after a flush.
  if (s.timing_updates.load(std::memory_order_acquire)
      <= s.timing_updates_at_flush.load(std::memory_order_acquire))
    return 0;
  const uint64_t written = s.frames_written.load(std::memory_order_relaxed);
  uint64_t latency = s.last_latency_frames.load(std::memory_order_relaxed);
  api_->pa_threaded_mainloop_lock(mainloop_);
  pa_usec_t usec = 0;
  int negative = 0;
  if (api_->pa_stream_get_latency(s.stream, &usec, &negative) == 0)
    latency = negative ? 0 : usec * s.source_sample_rate / 1000000ULL;
  api_->pa_threaded_mainloop_unlock(mainloop_);
  return latency >= written ? 0 : written - latency;
}

AudioFormat AudioOutputPulse::preferred_output_format() const {
  return device_format_;
}

}  // namespace ultralight::platform

#endif  // UL_HAS(MEDIA)
