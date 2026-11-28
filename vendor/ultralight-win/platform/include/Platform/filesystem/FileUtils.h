#pragma once

namespace ultralight::platform {
namespace FileUtils {

///
/// Get the MIME type for a file extension.
///
/// @param  ext  The file extension, without the leading dot (eg, `html`). Matching is
///              case-sensitive.
///
/// @return  Returns the MIME type (`application/octet-stream` if the extension isn't recognized).
///
const char* FileExtensionToMimeType(const char* ext);

} // namespace FileUtils
} // namespace ultralight::platform
