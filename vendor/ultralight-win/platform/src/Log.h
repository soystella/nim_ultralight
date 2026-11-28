#pragma once
#include <Ultralight/platform/Config.h>
#include <Ultralight/platform/Logger.h>
#include <Ultralight/platform/Platform.h>
#include <string>

namespace ultralight::platform::detail {

// Sends a message to the installed Logger the way the library's own messages arrive: dropped
// below Config::diagnostics.min_log_level, prefixed with "[<tag>] ". The library's own filter is
// private API, and this module builds against the public SDK alone, so it applies the same rule
// through the public Config.
inline void Log(LogLevel level, const char* tag, const char* message) {
  Platform& platform = Platform::instance();
  Logger* logger = platform.logger();
  if (!logger || level > platform.config().diagnostics.min_log_level)
    return;
  std::string tagged = std::string("[") + tag + "] " + message;
  logger->LogMessage(level, String(tagged.data(), tagged.size()));
}

}  // namespace ultralight::platform::detail
