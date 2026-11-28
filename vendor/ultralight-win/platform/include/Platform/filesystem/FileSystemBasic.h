#pragma once
#include <Ultralight/platform/FileSystem.h>
#include <string>

namespace ultralight::platform {

///
/// Portable FileSystem implementation that uses only the C++ standard library.
///
/// Files are read into memory in full when opened (FileSystemWin and FileSystemMac map them
/// instead).
///
class FileSystemBasic : public FileSystem {
 public:
    ///
    /// Create a file system rooted at a certain directory.
    ///
    /// @param  baseDir  The directory every file path is resolved against (eg, your HTML asset
    ///                  directory).
    ///
    FileSystemBasic(const char* baseDir);
    virtual ~FileSystemBasic() {}
    
    virtual bool FileExists(const String& path) override;

    virtual String GetFileMimeType(const String& file_path) override;

    virtual String GetFileCharset(const String& file_path) override;

    virtual RefPtr<Buffer> OpenFile(const String& file_path) override;

protected:
    std::string baseDir_;
    std::string getRelative(const String& path);
};

}  // namespace ultralight::platform

