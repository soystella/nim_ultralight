#pragma once
#include <Ultralight/platform/FileSystem.h>

namespace ultralight::platform {

///
/// FileSystem implementation for macOS.
///
class FileSystemMac : public FileSystem {
 public:
    ///
    /// Create a file system rooted at a certain directory.
    ///
    /// @param  baseDir  The directory every file path is resolved against (eg, your HTML asset
    ///                  directory). Pass `@resource_path` to use the app bundle's Resources
    ///                  directory.
    ///
    FileSystemMac(const String& baseDir);
    virtual ~FileSystemMac();
    
    virtual bool FileExists(const String& path) override;

    virtual String GetFileMimeType(const String& file_path) override;

    virtual String GetFileCharset(const String& file_path) override;

    virtual RefPtr<Buffer> OpenFile(const String& file_path) override;
  
protected:
    String16 base_dir_;
    
    String16 getRelative(const String16& path);
};

}  // namespace ultralight::platform

    
