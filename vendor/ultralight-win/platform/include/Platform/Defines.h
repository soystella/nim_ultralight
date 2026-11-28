#pragma once
#include <Ultralight/Defines.h>

///
/// Operating-system detection, derived from compiler macros so these headers work unchanged when
/// copied into another build system.
///
#if defined(_WIN32)
  #define ULP_OS_WIN 1
#else
  #define ULP_OS_WIN 0
#endif

#if defined(__APPLE__)
  #define ULP_OS_MAC 1
#else
  #define ULP_OS_MAC 0
#endif

#if defined(__linux__)
  #define ULP_OS_LINUX 1
#else
  #define ULP_OS_LINUX 0
#endif

///
/// Whether or not each GPU backend is available on this OS.
///
#define ULP_HAS_D3D11 ULP_OS_WIN
#define ULP_HAS_D3D12 ULP_OS_WIN
#define ULP_HAS_METAL ULP_OS_MAC
#define ULP_HAS_GL    ULP_OS_LINUX

///
/// Whether or not the audio output implementations are available. This follows the engine's media
/// feature (see `<Ultralight/Config.h>`).
///
#if UL_HAS(MEDIA)
  #define ULP_HAS_AUDIO 1
#else
  #define ULP_HAS_AUDIO 0
#endif

///
/// Nonzero when these sources are compiled inside the AppCore framework, where framework code and
/// private engine API are available. Standalone builds leave it 0 (you should not define it
/// yourself).
///
#ifndef ULP_HAS_APPCORE
  #define ULP_HAS_APPCORE 0
#endif

///
/// Whether or not the testing-only surface is compiled. This follows the engine's testing feature
/// and is only ever set inside the AppCore build (standalone builds never compile it).
///
#if ULP_HAS_APPCORE && UL_HAS(TESTING)
  #define ULP_TESTING 1
#else
  #define ULP_TESTING 0
#endif
