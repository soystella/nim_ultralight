#pragma once
#include <Ultralight/platform/Surface.h>
#include <X11/Xlib.h>
#include <X11/extensions/XShm.h>
#include <unordered_set>

namespace ultralight::platform {

///
/// Surface implementation backed by an X shared-memory image (for CPU-rendered windows on X11).
///
/// Pixels are premultiplied 32-bit BGRA, top-down. The X server reads them straight from the
/// shared segment when you call Put(), so presenting a surface costs one server-side copy and no
/// socket write.
///
/// The backing segment only grows. width() and height() report the logical size; the segment is
/// kept while the logical size fits.
///
/// @note  Rows may be padded. Always step rows by row_bytes().
///
/// @note  Put() is asynchronous. Wait for the server (XSync, or the completion event of a Put
///        that requests one) before writing the pixels again.
///
class XShmSurface final : public Surface {
public:
  ///
  /// Create a surface of a certain size on a display.
  ///
  /// @param  display  The connection the surface is presented through (must outlive the surface).
  ///
  /// @param  width    The width in pixels.
  ///
  /// @param  height   The height in pixels.
  ///
  XShmSurface(Display* display, uint32_t width, uint32_t height);
  ~XShmSurface();

  virtual uint32_t width() const override;

  virtual uint32_t height() const override;

  virtual uint32_t row_bytes() const override;

  virtual size_t size() const override;

  virtual void* LockPixels() override;

  virtual void UnlockPixels() override;

  virtual void Resize(uint32_t width, uint32_t height) override;

  ///
  /// Shift a rectangle of pixels in place. When a present target is set, the same rectangle of
  /// the target drawable is copied by the same offset (XCopyArea) and this returns true; otherwise
  /// only the segment moves and this returns false.
  ///
  virtual bool Scroll(const IntRect& rect, int dx, int dy) override;

  ///
  /// Whether the shared segment exists (false when the server refused it; the surface then holds
  /// no pixels and LockPixels() returns null).
  ///
  bool valid() const { return shm_.shmaddr != nullptr; }

  ///
  /// Copy a rectangle of this surface to a drawable at a position (XShmPutImage). The drawable's
  /// depth selects the image description; the pixel layout is the same on 24-bit and 32-bit
  /// TrueColor visuals.
  ///
  /// @return  Returns false when nothing was copied (no segment, or an image could not be
  ///          described for the drawable).
  ///
  bool Put(Drawable drawable, GC gc, const IntRect& rect, int dst_x, int dst_y);

  ///
  /// Tell the surface where its pixels are shown, so Scroll() can shift the shown copy too.
  /// Set it only while every put has landed and the drawable still holds what was put (a
  /// mapped window under a compositing manager); clear it otherwise.
  ///
  /// @param  drawable  The drawable the surface was last put on (0 clears the target).
  ///
  /// @param  gc        A graphics context for the drawable (graphics exposures off).
  ///
  /// @param  x         Where the surface's origin sits on the drawable.
  ///
  /// @param  y         Where the surface's origin sits on the drawable.
  ///
  void set_present_target(Drawable drawable, GC gc, int x, int y);

protected:
  bool CreateSegment(uint32_t width, uint32_t height);
  void DestroySegment();
  bool DescribeImage(Drawable drawable);

  Display* display_;
  XImage* image_ = nullptr;
  int image_depth_ = 0;
  Drawable image_drawable_ = 0;
  XShmSegmentInfo shm_ = {};
  uint32_t width_ = 0, height_ = 0, row_bytes_ = 0;
  uint32_t capacity_width_ = 0, capacity_height_ = 0;
  Drawable target_ = 0;
  GC target_gc_ = nullptr;
  int target_x_ = 0, target_y_ = 0;
};

///
/// SurfaceFactory that creates XShmSurface%s on a display.
///
class XShmSurfaceFactory final : public SurfaceFactory {
public:
  ///
  /// Whether the server accepts shared-memory images from this client: the MIT-SHM extension is
  /// present, the display is local, and a test segment attaches. Check it before creating the
  /// factory.
  ///
  static bool Supported(Display* display);

  ///
  /// Create a factory for a display (must stay valid while the factory is in use).
  ///
  explicit XShmSurfaceFactory(Display* display) : display_(display) {}

  virtual ~XShmSurfaceFactory() {}

  virtual Surface* CreateSurface(uint32_t width, uint32_t height) override;

  virtual void DestroySurface(Surface* surface) override;

  ///
  /// Whether a surface was created by this factory and is still alive.
  ///
  bool Owns(const Surface* surface) const { return surfaces_.count(surface) != 0; }

protected:
  Display* display_;
  std::unordered_set<const Surface*> surfaces_;
};

}  // namespace ultralight::platform
