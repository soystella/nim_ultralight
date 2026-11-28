#include <Platform/logger/FileLogger.h>
#include <iostream>

namespace ultralight::platform {

FileLogger::FileLogger(const String& log_path) : log_file_(log_path.utf8().data()) {
  if (!log_file_.is_open()) {
    std::cerr << "Could not open log file for writing with path: " <<
      log_path.utf8().data() << std::endl;
  }
}

FileLogger::~FileLogger() {
}

void FileLogger::LogMessage(LogLevel log_level, const String& message) {
  if (!log_file_.is_open())
    return;

  // The library logs from more than one thread, and two of them can be in here at once.
  std::lock_guard<std::mutex> lock(log_mutex_);
  log_file_ << "> " << String(message).utf8().data() << std::endl << std::endl;
}

}  // namespace ultralight::platform
