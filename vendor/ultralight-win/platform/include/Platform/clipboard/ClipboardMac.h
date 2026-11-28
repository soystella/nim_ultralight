#pragma once
#include <Ultralight/platform/Clipboard.h>

namespace ultralight::platform {

///
/// Clipboard implementation for macOS.
///
class ClipboardMac : public Clipboard {
public:
  ClipboardMac() {}

  virtual void Clear() override;

  virtual RefPtr<ClipboardData> Read() override;

  virtual void Write(RefPtr<ClipboardData> data) override;
};

}  // namespace ultralight::platform
