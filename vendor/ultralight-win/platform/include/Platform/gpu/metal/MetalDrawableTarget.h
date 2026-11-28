#pragma once
#import <QuartzCore/CAMetalLayer.h>
#include <cstdint>

namespace ultralight::platform {

///
/// The presentation target a Metal context renders window frames into.
///
/// GPUContextMetal tracks one target per render buffer id (see GPUContextMetal::AddWindow()). When
/// a command list binds that id, GPUDriverMetal encodes its draws into the target's current
/// drawable.
///
class MetalDrawableTarget {
 public:
  virtual ~MetalDrawableTarget() = default;

  ///
  /// The engine render buffer id this target presents.
  ///
  virtual uint32_t render_buffer_id() const = 0;

  ///
  /// The drawable to render the current frame into (nil when none was acquired this frame).
  ///
  virtual id<CAMetalDrawable> current_drawable() = 0;

  ///
  /// Whether or not the drawable still holds stale pool contents and must be cleared before its
  /// next draw or present.
  ///
  virtual bool drawable_needs_clear() const = 0;

  ///
  /// Set whether or not the drawable still needs to be cleared.
  ///
  virtual void set_drawable_needs_clear(bool needs_clear) = 0;

  ///
  /// The drawable's width, in device pixels.
  ///
  virtual uint32_t device_width() const = 0;

  ///
  /// The drawable's height, in device pixels.
  ///
  virtual uint32_t device_height() const = 0;

  ///
  /// The number of drawables the target layer keeps pooled (its `maximumDrawableCount`). The
  /// context uses this to estimate the memory the target's drawables hold.
  ///
  virtual uint32_t drawable_pool_size() const { return 3; }
};

}  // namespace ultralight::platform
