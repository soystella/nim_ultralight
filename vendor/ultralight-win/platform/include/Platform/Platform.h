#pragma once

///
/// Umbrella header for the Ultralight Platform reference implementations.
///
/// Includes the factories and every implementation header available on this OS (see Defines.h for
/// the ULP_* availability macros; the Direct3D headers additionally need DRIVER_D3D11 or
/// DRIVER_D3D12 to be defined).
///
#include "Defines.h"
#include "Factories.h"
#include "GPUDriver.h"
#include "Profiling.h"
#include "logger/FileLogger.h"
#include "filesystem/FileUtils.h"

#if ULP_OS_WIN
  #include "filesystem/FileSystemWin.h"
  #include "fonts/FontLoaderWin.h"
  #include "clipboard/ClipboardWin.h"
  #include "surface/DIBSurface.h"
  #if ULP_HAS_AUDIO
    #include "audio/AudioOutputWASAPI.h"
  #endif
  #if defined(DRIVER_D3D11)
    #include "gpu/d3d11/GPUContextD3D11.h"
    #include "gpu/d3d11/GPUDriverD3D11.h"
    #include "gpu/d3d11/SwapChainD3D11.h"
  #endif
  #if defined(DRIVER_D3D12)
    #include "gpu/d3d12/GPUContextD3D12.h"
    #include "gpu/d3d12/GPUDriverD3D12.h"
    #include "gpu/d3d12/SwapChainD3D12.h"
    #include "gpu/d3d12/DescriptorAllocator.h"
  #endif
#endif

#if ULP_OS_MAC
  #include "filesystem/FileSystemMac.h"
  #include "fonts/FontLoaderMac.h"
  #include "clipboard/ClipboardMac.h"
  #if ULP_HAS_AUDIO
    #include "audio/AudioOutputCoreAudio.h"
  #endif
  #ifdef __OBJC__
    #include "gpu/metal/MetalDrawableTarget.h"
    #include "gpu/metal/GPUContextMetal.h"
    #include "gpu/metal/GPUDriverMetal.h"
  #endif
#endif

#if ULP_OS_LINUX
  #include "filesystem/FileSystemBasic.h"
  #include "fonts/FontLoaderLinux.h"
  #include "clipboard/ClipboardX11.h"
  #include "surface/XShmSurface.h"
  #if ULP_HAS_AUDIO
    #include "audio/AudioOutputPulse.h"
  #endif
  #include "gpu/gl/GPUContextGL.h"
  #include "gpu/gl/GPUDriverGL.h"
#endif
