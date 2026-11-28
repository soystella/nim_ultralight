#pragma once
#include "Defines.h"
#include <Ultralight/platform/FileSystem.h>
#include <Ultralight/platform/FontLoader.h>
#include <Ultralight/platform/Logger.h>
#include <Ultralight/platform/Clipboard.h>
#if ULP_HAS_AUDIO
  #include <Ultralight/platform/AudioOutput.h>
#endif
#include <Ultralight/String.h>
#include <Ultralight/View.h>
#include <memory>

#if ULP_HAS_METAL && defined(__OBJC__)
  #import <Metal/Metal.h>
#endif

namespace ultralight::platform {

///
/// Factories for the reference platform services.
///
/// The parameterless factory returns the OS-native default and every variant is an explicit call.
/// Since this is a source module, you can also construct the class you want directly.
///

///
/// Create the OS-native font loader (DirectWrite / Core Text / fontconfig).
///
std::unique_ptr<FontLoader> CreateFontLoader();

///
/// Create the OS-native file system, used to load data for file:/// URLs.
///
/// @param  base_dir  A base file path used to resolve relative file paths. You can pass
///                   "@resource_path" on macOS to use the app bundle's resource path.
///
std::unique_ptr<FileSystem> CreateFileSystem(const String& base_dir);

///
/// Create a logger that writes each message to a file (an existing file is overwritten).
///
/// @param  log_path  A file path to write the log to.
///
std::unique_ptr<Logger> CreateFileLogger(const String& log_path);

///
/// Create the OS-native clipboard.
///
std::unique_ptr<Clipboard> CreateClipboard();

#if ULP_HAS_AUDIO
///
/// Create the OS-native audio output (WASAPI / Core Audio / PulseAudio).
///
/// @pre  Requires the Pro edition or higher.
///
std::unique_ptr<AudioOutput> CreateAudioOutput();
#endif

///
/// Apply the host OS's default browser font families to a ViewConfig (the families this OS's
/// browsers resolve the generic CSS families to).
///
/// @param  config  The ViewConfig to update.
///
void ApplyDefaultFontFamilies(ViewConfig& config);

// The D3D factories follow the DRIVER_* selection (one backend per AppCore build, both in
// the export) so a declared factory is always defined.
#if ULP_HAS_D3D11 && defined(DRIVER_D3D11)
class GPUContextD3D11;
///
/// Create a Direct3D 11 GPU context.
///
/// @return  Returns the new context, or null if no usable device exists.
///
std::unique_ptr<GPUContextD3D11> CreateGPUContextD3D11();
#endif

#if ULP_HAS_D3D12 && defined(DRIVER_D3D12)
class GPUContextD3D12;
///
/// Create a Direct3D 12 GPU context.
///
/// @return  Returns the new context, or null if initialization fails.
///
std::unique_ptr<GPUContextD3D12> CreateGPUContextD3D12();
#endif

#if ULP_HAS_METAL && defined(__OBJC__)
class GPUContextMetal;
///
/// Create a Metal GPU context on a certain device.
///
/// @param  device       The Metal device to render with.
///
/// @param  enable_msaa  Whether or not antialiased render targets are multisampled (4x).
///
std::unique_ptr<GPUContextMetal> CreateGPUContextMetal(id<MTLDevice> device, bool enable_msaa);
#endif

#if ULP_HAS_GL
class GPUContextGL;
///
/// Create an OpenGL GPU context (a 4.2 core-profile context).
///
/// You must call glfwInit() before creating the context.
///
/// @param  enable_vsync  Whether or not buffer swaps wait for vertical sync.
///
/// @param  enable_msaa   Whether or not antialiased render targets are multisampled (4x).
///
/// @return  Returns the context, or null when the display cannot provide the OpenGL context.
///
std::unique_ptr<GPUContextGL> CreateGPUContextGL(bool enable_vsync, bool enable_msaa);
#endif

}  // namespace ultralight::platform
