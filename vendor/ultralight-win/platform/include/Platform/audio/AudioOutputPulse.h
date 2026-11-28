#pragma once
#include <Ultralight/Defines.h>

#if UL_HAS(MEDIA)

#include <Ultralight/platform/AudioOutput.h>
#include <memory>
#include <mutex>
#include <unordered_map>

typedef struct pa_threaded_mainloop pa_threaded_mainloop;
typedef struct pa_context pa_context;

namespace ultralight::platform {

struct PulseApi;

///
/// AudioOutput implementation for Linux.
///
/// This is the AudioOutput that App::Create() and platform::CreateAudioOutput() provide on Linux.
/// Each stream plays through the user's sound server (PulseAudio or PipeWire) on the default output
/// and follows it when the user switches devices. The server converts any sample rate and channel
/// count to the device's format.
///
/// PushSamples() waits while a stream's buffer (about 500 ms of audio) is full.
///
/// If the PulseAudio client library isn't installed or no sound server answers, the output is
/// silent (it logs one warning, and media keeps time with the system clock).
///
/// @pre  Requires the Pro edition or higher.
///
/// @see  AudioOutput
///
class AudioOutputPulse : public AudioOutput {
 public:
  AudioOutputPulse();
  ~AudioOutputPulse() override;

  void CreateStream(uint32_t stream_id, const AudioStreamFormat& format) override;
  void PushSamples(uint32_t stream_id, const float* samples,
                   uint32_t num_frames) override;
  void SetVolume(uint32_t stream_id, float volume) override;
  void SetPaused(uint32_t stream_id, bool paused) override;
  void Flush(uint32_t stream_id) override;
  void Stop(uint32_t stream_id) override;
  void DestroyStream(uint32_t stream_id) override;
  uint64_t GetPlaybackPosition(uint32_t stream_id) override;
  AudioFormat preferred_output_format() const override;

  ///
  /// Whether or not a sound server answered when this output was created. When false, the output is
  /// silent.
  ///
  bool available() const { return available_; }

  struct Stream;

 private:
  // Waits on the mainloop (which the caller has locked) until `done` is set
  // by a callback or the deadline passes; false on timeout.
  bool WaitLocked(const volatile bool& done, int timeout_ms);

  std::mutex mutex_;
  std::unordered_map<uint32_t, std::unique_ptr<Stream>> streams_;

  const PulseApi* api_ = nullptr;
  pa_threaded_mainloop* mainloop_ = nullptr;
  pa_context* context_ = nullptr;
  bool available_ = false;
  AudioFormat device_format_{2, 48000};
};

}  // namespace ultralight::platform

#endif  // UL_HAS(MEDIA)
