#pragma once
#include <Ultralight/platform/Logger.h>
#include <Ultralight/String.h>
#include <fstream>
#include <mutex>

namespace ultralight::platform {

///
/// Logger implementation that writes each message to a file.
///
/// Messages of every level are written to the file. Nothing is shown on screen, not even for
/// LogLevel::Fatal.
///
class FileLogger : public Logger {
  std::ofstream log_file_;
  std::mutex log_mutex_;
public:
  ///
  /// Create a logger that writes to a certain file.
  ///
  /// @param  log_path  The file to write to. It's created (or truncated) here; if it can't be
  ///                   opened, a warning is printed to stderr and every message is dropped.
  ///
  FileLogger(const String& log_path);
  virtual ~FileLogger();

  virtual void LogMessage(LogLevel log_level, const String& message) override;
};

}  // namespace ultralight::platform
