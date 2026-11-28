#pragma once
#include "Defines.h"

#if ULP_HAS_APPCORE
  // Provided by AppCore's tree; maps these macros to its profiler.
  #include "AppCoreProfiling.h"
#else
  ///
  /// Profiling zones are no-ops outside the AppCore build. Point these at your own profiler if you
  /// want per-method timing of the reference implementations (a definition you provide before
  /// including this header wins).
  ///
  #ifndef ProfiledZone
    #define ProfiledZone
  #endif
  #ifndef ZoneScopedN
    #define ZoneScopedN(name)
  #endif
#endif
