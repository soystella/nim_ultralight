#pragma once
#include <Ultralight/platform/Clipboard.h>

namespace ultralight::platform {

///
/// Clipboard implementation for Windows.
///
class ClipboardWin : public Clipboard {
public:
  ClipboardWin() {}

  virtual void Clear() override;

  virtual RefPtr<ClipboardData> Read() override;

  virtual void Write(RefPtr<ClipboardData> data) override;
};

}  // namespace ultralight::platform
