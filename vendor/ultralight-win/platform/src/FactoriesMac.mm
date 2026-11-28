#include <Platform/Factories.h>

#if ULP_OS_MAC

#include <Platform/fonts/FontLoaderMac.h>
#include <Platform/filesystem/FileSystemMac.h>
#include <Platform/clipboard/ClipboardMac.h>
#if ULP_HAS_AUDIO
  #include <Platform/audio/AudioOutputCoreAudio.h>
#endif
#include <Platform/gpu/metal/GPUContextMetal.h>

namespace ultralight::platform {

std::unique_ptr<FontLoader> CreateFontLoader() {
  return std::make_unique<FontLoaderMac>();
}

std::unique_ptr<FileSystem> CreateFileSystem(const String& base_dir) {
  return std::make_unique<FileSystemMac>(base_dir.utf16());
}

std::unique_ptr<Clipboard> CreateClipboard() {
  return std::make_unique<ClipboardMac>();
}

#if ULP_HAS_AUDIO
std::unique_ptr<AudioOutput> CreateAudioOutput() {
  return std::make_unique<AudioOutputCoreAudio>();
}
#endif

std::unique_ptr<GPUContextMetal> CreateGPUContextMetal(id<MTLDevice> device, bool enable_msaa) {
  return std::make_unique<GPUContextMetal>(device, enable_msaa);
}

}  // namespace ultralight::platform

#endif  // ULP_OS_MAC
