#pragma once
#include <Ultralight/Defines.h>

#if UL_HAS(MEDIA)

#include <Ultralight/platform/AudioOutput.h>
#include <memory>
#include <mutex>
#include <unordered_map>

namespace ultralight::platform {

///
/// AudioOutput implementation for macOS.
///
/// This is the AudioOutput that App::Create() and platform::CreateAudioOutput() provide on macOS.
/// Each stream plays to the default output device and follows it when the user switches devices.
/// Any sample rate and channel count is converted to the device's format.
///
/// PushSamples() waits while a stream's buffer (about 500 ms of audio) is full.
///
/// @pre  Requires the Pro edition or higher.
///
/// @see  AudioOutput
///
class AudioOutputCoreAudio : public AudioOutput {
 public:
  AudioOutputCoreAudio();
  ~AudioOutputCoreAudio() override;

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

  struct Stream;

 private:
  std::mutex mutex_;
  std::unordered_map<uint32_t, std::unique_ptr<Stream>> streams_;

  AudioFormat device_format_{2, 48000};
};

}  // namespace ultralight::platform

#endif  // UL_HAS(MEDIA)
