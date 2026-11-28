#include <Platform/Factories.h>
#include <Platform/logger/FileLogger.h>

#if ULP_OS_WIN
  #include <Platform/fonts/FontLoaderWin.h>
  #include <Platform/filesystem/FileSystemWin.h>
  #include <Platform/clipboard/ClipboardWin.h>
  #if ULP_HAS_AUDIO
    #include <Platform/audio/AudioOutputWASAPI.h>
  #endif
  #if defined(DRIVER_D3D11)
    #include <Platform/gpu/d3d11/GPUContextD3D11.h>
  #endif
  #if defined(DRIVER_D3D12)
    #include <Platform/gpu/d3d12/GPUContextD3D12.h>
  #endif
  #include <Windows.h>
  #include <Shlwapi.h>
#elif ULP_OS_LINUX
  #include <Platform/fonts/FontLoaderLinux.h>
  #include <Platform/filesystem/FileSystemBasic.h>
  #include <Platform/clipboard/ClipboardX11.h>
  #include <Platform/gpu/gl/GPUContextGL.h>
  #if ULP_HAS_AUDIO
    #include <Platform/audio/AudioOutputPulse.h>
  #endif
#endif

namespace ultralight::platform {

std::unique_ptr<Logger> CreateFileLogger(const String& log_path) {
  return std::make_unique<FileLogger>(log_path);
}

#if ULP_OS_WIN

std::unique_ptr<FontLoader> CreateFontLoader() {
  return std::make_unique<FontLoaderWin>();
}

std::unique_ptr<FileSystem> CreateFileSystem(const String& base_dir) {
  std::wstring base_dir_wstr(base_dir.utf16().data());

  WCHAR cur_dir[_MAX_PATH];
  GetCurrentDirectoryW(_MAX_PATH, cur_dir);
  WCHAR absolute_dir[_MAX_PATH];
  PathCombineW(absolute_dir, cur_dir, base_dir_wstr.c_str());

  return std::make_unique<FileSystemWin>(absolute_dir);
}

std::unique_ptr<Clipboard> CreateClipboard() {
  return std::make_unique<ClipboardWin>();
}

#if ULP_HAS_AUDIO
std::unique_ptr<AudioOutput> CreateAudioOutput() {
  return std::make_unique<AudioOutputWASAPI>();
}
#endif

#if defined(DRIVER_D3D11)
std::unique_ptr<GPUContextD3D11> CreateGPUContextD3D11() {
  auto context = std::make_unique<GPUContextD3D11>();
  if (!context->device())
    return nullptr;
  return context;
}
#endif

#if defined(DRIVER_D3D12)
std::unique_ptr<GPUContextD3D12> CreateGPUContextD3D12() {
  auto context = std::make_unique<GPUContextD3D12>();
  if (!context->Initialize())
    return nullptr;
  return context;
}
#endif

#elif ULP_OS_LINUX

std::unique_ptr<FontLoader> CreateFontLoader() {
  return std::make_unique<FontLoaderLinux>();
}

std::unique_ptr<FileSystem> CreateFileSystem(const String& base_dir) {
  return std::make_unique<FileSystemBasic>(base_dir.utf8().data());
}

std::unique_ptr<Clipboard> CreateClipboard() {
  return std::make_unique<ClipboardX11>();
}

std::unique_ptr<GPUContextGL> CreateGPUContextGL(bool enable_vsync, bool enable_msaa) {
  auto context = std::make_unique<GPUContextGL>(enable_vsync, enable_msaa);
  if (!context->valid())
    return nullptr;
  return context;
}

#if ULP_HAS_AUDIO
std::unique_ptr<AudioOutput> CreateAudioOutput() {
  return std::make_unique<AudioOutputPulse>();
}
#endif

#endif

}  // namespace ultralight::platform
