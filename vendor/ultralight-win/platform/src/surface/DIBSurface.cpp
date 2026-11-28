#include <Platform/surface/DIBSurface.h>
#include <Windows.h>

namespace ultralight::platform {

namespace {

constexpr uint32_t kCapacityQuantum = 64;

uint32_t GrowCapacity(uint32_t requested, uint32_t current) {
  uint32_t target = requested > current ? requested : current;
  return ((target + kCapacityQuantum - 1) / kCapacityQuantum) * kCapacityQuantum;
}

}  // namespace

DIBSurface::DIBSurface(HDC window_dc, uint32_t width, uint32_t height) {
  dc_ = CreateCompatibleDC(window_dc);

  // Exact at creation: a surface that is never resized pays no padding.
  CreateBitmap(width, height);
  if (bitmap_) {
    width_ = width;
    height_ = height;
    size_ = static_cast<size_t>(row_bytes_) * height_;
  }
}

DIBSurface::~DIBSurface() {
  // Delete the DC first: GDI refuses to delete a bitmap still selected into a DC.
  DeleteDC(dc_);
  if (bitmap_)
    DeleteObject(bitmap_);
}

uint32_t DIBSurface::width() const { return width_; }

uint32_t DIBSurface::height() const { return height_; }

uint32_t DIBSurface::row_bytes() const { return row_bytes_; }

size_t DIBSurface::size() const { return size_; }

void* DIBSurface::LockPixels() { return bits_; }

void DIBSurface::UnlockPixels() { }

void DIBSurface::Resize(uint32_t width, uint32_t height) {
  if (width == width_ && height == height_)
    return;

  // Within the current allocation there is no GDI work to do: the DIB stays selected and
  // consumers read the logical size out of a larger surface.
  if (width <= capacity_width_ && height <= capacity_height_ && bitmap_) {
    width_ = width;
    height_ = height;
    size_ = static_cast<size_t>(row_bytes_) * height_;
    return;
  }

  CreateBitmap(GrowCapacity(width, capacity_width_), GrowCapacity(height, capacity_height_));
  if (bitmap_) {
    width_ = width;
    height_ = height;
    size_ = static_cast<size_t>(row_bytes_) * height_;
  }
}

bool DIBSurface::Scroll(const IntRect& rect, int dx, int dy) {
  if (bits_)
    Surface::ShiftPixels(bits_, row_bytes_, rect, dx, dy);
  return false;
}

void DIBSurface::CreateBitmap(uint32_t width, uint32_t height) {
  BITMAPINFO bmi;
  memset(&bmi, 0, sizeof(BITMAPINFO));
  bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth = static_cast<LONG>(width);
  bmi.bmiHeader.biHeight = -static_cast<LONG>(height);
  bmi.bmiHeader.biPlanes = 1;
  bmi.bmiHeader.biBitCount = 32;
  bmi.bmiHeader.biCompression = BI_RGB;
  bmi.bmiHeader.biSizeImage = width * height * 4;

  void* bits = nullptr;
  HBITMAP new_bitmap = CreateDIBSection(dc_, &bmi, DIB_RGB_COLORS, &bits, NULL, 0x0);
  if (!new_bitmap)
    return;

  // Select the new bitmap in BEFORE deleting the old one: GDI refuses to delete a bitmap
  // while it is selected into a DC, so the reverse order silently leaks the old DIB
  // section on every resize.
  SelectObject(dc_, new_bitmap);
  if (bitmap_)
    DeleteObject(bitmap_);
  bitmap_ = new_bitmap;
  bits_ = bits;
  capacity_width_ = width;
  capacity_height_ = height;
  row_bytes_ = width * 4;
}

}  // namespace ultralight::platform
