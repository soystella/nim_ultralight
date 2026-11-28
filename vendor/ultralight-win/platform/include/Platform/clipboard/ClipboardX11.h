#pragma once
#include <Ultralight/platform/Clipboard.h>
#include <memory>

namespace ultralight::platform {

///
/// Clipboard implementation for Linux (X11, including XWayland).
///
/// This is the Clipboard provided for you on Linux when you call App::Create(). It owns the
/// CLIPBOARD selection from its own X connection on a background thread, so other applications
/// can paste what you copied even while your main thread is busy, and it reads other owners'
/// selections from a second connection with short timeouts so a paste from an unresponsive
/// application cannot stall your app.
///
/// Every entry in a ClipboardData round-trips: `text/plain` as the standard text targets,
/// `text/html` as `text/html` (with the source URL on a private target that other Ultralight
/// apps read back), `text/uri-list` verbatim plus the file-manager target GNOME and KDE paste
/// files from, and any other MIME-typed entry under its own name as raw bytes. Large payloads
/// transfer incrementally in both directions.
///
/// @note  Xlib must be initialized for multithreading (XInitThreads()) before the first X
///        connection is opened in your process. GLFW does this for you.
///
/// @see Clipboard
///
class ClipboardX11 : public Clipboard {
 public:
  ClipboardX11();
  ~ClipboardX11() override;

  void Clear() override;
  RefPtr<ClipboardData> Read() override;
  void Write(RefPtr<ClipboardData> data) override;

  ///
  /// Whether an X display was opened. False = the clipboard is inert (Read() returns an empty
  /// payload, Write() and Clear() do nothing).
  ///
  bool available() const;

  struct Owner;
  struct Requestor;

 private:
  std::unique_ptr<Owner> owner_;
  std::unique_ptr<Requestor> requestor_;
};

}  // namespace ultralight::platform
