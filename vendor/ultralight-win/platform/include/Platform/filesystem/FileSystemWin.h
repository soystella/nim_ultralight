#pragma once
#include <Ultralight/platform/FileSystem.h>
#include <Windows.h>
#include <memory>

namespace ultralight::platform {

///
/// FileSystem implementation for Windows.
///
class FileSystemWin : public FileSystem {
public:
  ///
  /// Create a file system rooted at a certain directory.
  ///
  /// @param  baseDir  The directory every file path is resolved against (eg, your HTML asset
  ///                  directory).
  ///
  FileSystemWin(LPCWSTR baseDir);

  virtual ~FileSystemWin();

  virtual bool FileExists(const String& file_path) override;

  virtual String GetFileMimeType(const String& file_path) override;

  virtual String GetFileCharset(const String& file_path) override;

  virtual RefPtr<Buffer> OpenFile(const String& file_path) override;

protected:
  std::unique_ptr<WCHAR[]> GetRelative(const String& path);

  std::unique_ptr<WCHAR[]> baseDir_;
};

}  // namespace ultralight::platform
