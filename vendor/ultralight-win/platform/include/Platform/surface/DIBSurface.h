#pragma once
#include <Ultralight/platform/Surface.h>
#include <Windows.h>

namespace ultralight::platform {

///
/// Surface implementation backed by a Windows DIB section (for CPU-rendered windows).
///
/// Pixels are 32-bit BGRA, top-down.
///
/// The bitmap stays selected into a memory device context compatible with the window, so you can
/// blit it directly to the window (see dc()).
///
/// The backing bitmap only grows. dc() stays valid across every Resize() call, and bitmap() changes
/// only when a resize outgrows the current allocation.
///
/// @note  Rows may be padded. Always step rows by row_bytes().
///
class DIBSurface final : public Surface {
public:
  ///
  /// Create a surface of a certain size, compatible with a certain window.
  ///
  /// @param  window_dc  The window's device context (used only to create a compatible memory
  ///                    context, it isn't retained).
  ///
  /// @param  width      The width in pixels.
  ///
  /// @param  height     The height in pixels.
  ///
  DIBSurface(HDC window_dc, uint32_t width, uint32_t height);
  ~DIBSurface();

  virtual uint32_t width() const override;

  virtual uint32_t height() const override;

  virtual uint32_t row_bytes() const override;

  virtual size_t size() const override;

  virtual void* LockPixels() override;

  virtual void UnlockPixels() override;

  virtual void Resize(uint32_t width, uint32_t height) override;

  ///
  /// Shift a rectangle of pixels in place. Only the DIB moves, so this always returns false.
  ///
  virtual bool Scroll(const IntRect& rect, int dx, int dy) override;

  ///
  /// Get the memory device context the bitmap is selected into.
  ///
  HDC dc() { return dc_; }

  ///
  /// Get the DIB section handle.
  ///
  HBITMAP bitmap() { return bitmap_; }

protected:
  void CreateBitmap(uint32_t width, uint32_t height);

  HDC dc_ = nullptr;
  HBITMAP bitmap_ = nullptr;
  void* bits_ = nullptr;
  uint32_t width_ = 0, height_ = 0, row_bytes_ = 0;
  uint32_t capacity_width_ = 0, capacity_height_ = 0;
  size_t size_ = 0;
};

///
/// SurfaceFactory that creates DIBSurface%s compatible with a certain window.
///
class DIBSurfaceFactory final : public SurfaceFactory {
public:
  ///
  /// Create a factory for a certain window.
  ///
  /// @param  window_dc  The window's device context (must stay valid while the factory is in
  ///                    use).
  ///
  DIBSurfaceFactory(HDC window_dc) : window_dc_(window_dc) {}

  virtual ~DIBSurfaceFactory() {}

  virtual Surface* CreateSurface(uint32_t width, uint32_t height) { return new DIBSurface(window_dc_, width, height); }

  virtual void DestroySurface(Surface* surface) { delete static_cast<DIBSurface*>(surface); }

protected:
  HDC window_dc_;
};

}  // namespace ultralight::platform
