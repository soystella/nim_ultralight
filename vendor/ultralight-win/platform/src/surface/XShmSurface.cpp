#include <Platform/surface/XShmSurface.h>
#include <X11/Xutil.h>
#include <dlfcn.h>
#include <cstring>
#include <sys/ipc.h>
#include <sys/shm.h>

namespace ultralight::platform {

namespace {

constexpr uint32_t kCapacityQuantum = 64;

uint32_t GrowCapacity(uint32_t requested, uint32_t current) {
  uint32_t target = requested > current ? requested : current;
  return ((target + kCapacityQuantum - 1) / kCapacityQuantum) * kCapacityQuantum;
}

// The MIT-SHM entry points, resolved from libXext at first use so the
// library never links it (the vendored GLFW loads the same module).
struct ShmApi {
  Bool (*query_version)(Display*, int*, int*, Bool*);
  XImage* (*create_image)(Display*, Visual*, unsigned int, int, char*, XShmSegmentInfo*,
                          unsigned int, unsigned int);
  Bool (*attach)(Display*, XShmSegmentInfo*);
  Bool (*detach)(Display*, XShmSegmentInfo*);
  Bool (*put_image)(Display*, Drawable, GC, XImage*, int, int, int, int, unsigned int,
                    unsigned int, Bool);
};

template <typename Fn>
bool Resolve(void* handle, const char* name, Fn& out) {
  out = reinterpret_cast<Fn>(dlsym(handle, name));
  return out != nullptr;
}

const ShmApi* LoadShm() {
  static const ShmApi* api = [] () -> const ShmApi* {
    void* handle = dlopen("libXext.so.6", RTLD_NOW | RTLD_LOCAL);
    if (!handle)
      return nullptr;
    static ShmApi table;
    bool ok = Resolve(handle, "XShmQueryVersion", table.query_version)
              && Resolve(handle, "XShmCreateImage", table.create_image)
              && Resolve(handle, "XShmAttach", table.attach)
              && Resolve(handle, "XShmDetach", table.detach)
              && Resolve(handle, "XShmPutImage", table.put_image);
    return ok ? &table : nullptr;
  }();
  return api;
}

// The server may refuse a segment it cannot map (a connection from another
// host, a sandbox); the refusal arrives as a protocol error, which the default
// Xlib handler turns into a process exit.
bool g_attach_failed = false;
Display* g_attach_display = nullptr;
int (*g_previous_handler)(Display*, XErrorEvent*) = nullptr;

// The handler is process-wide: an error on another connection (the clipboard's)
// during the attach round trip is not a refusal and goes to its own handler.
int AttachErrorHandler(Display* display, XErrorEvent* event) {
  if (display != g_attach_display)
    return g_previous_handler ? g_previous_handler(display, event) : 0;
  g_attach_failed = true;
  return 0;
}

bool AttachChecked(Display* display, const ShmApi* api, XShmSegmentInfo* info) {
  g_attach_failed = false;
  g_attach_display = display;
  g_previous_handler = XSetErrorHandler(AttachErrorHandler);
  Bool attached = api->attach(display, info);
  XSync(display, False);
  XSetErrorHandler(g_previous_handler);
  return attached && !g_attach_failed;
}

bool IsLocalDisplay(Display* display) {
  const char* name = DisplayString(display);
  if (!name)
    return false;
  // ":0", "unix:0", or a display name with no host part; anything else names
  // a host the server reaches over a socket.
  return name[0] == ':' || !strncmp(name, "unix:", 5);
}

}  // namespace

bool XShmSurfaceFactory::Supported(Display* display) {
  const ShmApi* api = LoadShm();
  if (!api || !display || !IsLocalDisplay(display))
    return false;
  int major = 0, minor = 0;
  Bool pixmaps = False;
  if (!api->query_version(display, &major, &minor, &pixmaps))
    return false;
  XShmSegmentInfo info = {};
  info.shmid = shmget(IPC_PRIVATE, 4096, IPC_CREAT | 0600);
  if (info.shmid < 0)
    return false;
  info.shmaddr = static_cast<char*>(shmat(info.shmid, nullptr, 0));
  info.readOnly = False;
  bool ok = info.shmaddr != reinterpret_cast<char*>(-1) && AttachChecked(display, api, &info);
  if (ok) {
    api->detach(display, &info);
    XSync(display, False);
  }
  if (info.shmaddr != reinterpret_cast<char*>(-1))
    shmdt(info.shmaddr);
  shmctl(info.shmid, IPC_RMID, nullptr);
  return ok;
}

Surface* XShmSurfaceFactory::CreateSurface(uint32_t width, uint32_t height) {
  auto* surface = new XShmSurface(display_, width, height);
  surfaces_.insert(surface);
  return surface;
}

void XShmSurfaceFactory::DestroySurface(Surface* surface) {
  surfaces_.erase(surface);
  delete static_cast<XShmSurface*>(surface);
}

XShmSurface::XShmSurface(Display* display, uint32_t width, uint32_t height) : display_(display) {
  // Exact at creation: a surface that is never resized pays no padding.
  if (CreateSegment(width, height)) {
    width_ = width;
    height_ = height;
  }
}

XShmSurface::~XShmSurface() {
  DestroySegment();
}

uint32_t XShmSurface::width() const { return width_; }

uint32_t XShmSurface::height() const { return height_; }

uint32_t XShmSurface::row_bytes() const { return row_bytes_; }

size_t XShmSurface::size() const { return static_cast<size_t>(row_bytes_) * height_; }

void* XShmSurface::LockPixels() { return shm_.shmaddr; }

void XShmSurface::UnlockPixels() { }

void XShmSurface::Resize(uint32_t width, uint32_t height) {
  if (width == width_ && height == height_)
    return;
  if (width <= capacity_width_ && height <= capacity_height_ && shm_.shmaddr) {
    width_ = width;
    height_ = height;
    return;
  }
  // The server must be done reading the old segment before it goes away.
  XSync(display_, False);
  DestroySegment();
  if (CreateSegment(GrowCapacity(width, capacity_width_), GrowCapacity(height, capacity_height_))) {
    width_ = width;
    height_ = height;
  }
}

bool XShmSurface::Scroll(const IntRect& rect, int dx, int dy) {
  if (shm_.shmaddr)
    Surface::ShiftPixels(shm_.shmaddr, row_bytes_, rect, dx, dy);
  if (!target_)
    return false;
  // The shown copy moves by the same offset: the part of rect that stays
  // inside rect after the shift, read before it is overwritten (the server
  // orders an overlapping copy correctly).
  const int copy_w = rect.width() - (dx < 0 ? -dx : dx);
  const int copy_h = rect.height() - (dy < 0 ? -dy : dy);
  if (copy_w <= 0 || copy_h <= 0)
    return false;
  const int src_x = target_x_ + rect.left + (dx < 0 ? -dx : 0);
  const int src_y = target_y_ + rect.top + (dy < 0 ? -dy : 0);
  const int dst_x = target_x_ + rect.left + (dx > 0 ? dx : 0);
  const int dst_y = target_y_ + rect.top + (dy > 0 ? dy : 0);
  XCopyArea(display_, target_, target_, target_gc_, src_x, src_y, copy_w, copy_h, dst_x, dst_y);
  return true;
}

bool XShmSurface::Put(Drawable drawable, GC gc, const IntRect& rect, int dst_x, int dst_y) {
  if (!shm_.shmaddr || !DescribeImage(drawable))
    return false;
  const ShmApi* api = LoadShm();
  if (rect.width() <= 0 || rect.height() <= 0)
    return true;
  api->put_image(display_, drawable, gc, image_, rect.left, rect.top, dst_x, dst_y,
                 rect.width(), rect.height(), False);
  return true;
}

void XShmSurface::set_present_target(Drawable drawable, GC gc, int x, int y) {
  target_ = drawable;
  target_gc_ = gc;
  target_x_ = x;
  target_y_ = y;
}

bool XShmSurface::CreateSegment(uint32_t width, uint32_t height) {
  const ShmApi* api = LoadShm();
  if (!api || width == 0 || height == 0)
    return false;
  const uint32_t row_bytes = width * 4;
  const size_t bytes = static_cast<size_t>(row_bytes) * height;
  XShmSegmentInfo info = {};
  info.shmid = shmget(IPC_PRIVATE, bytes, IPC_CREAT | 0600);
  if (info.shmid < 0)
    return false;
  info.shmaddr = static_cast<char*>(shmat(info.shmid, nullptr, 0));
  info.readOnly = False;
  bool attached = info.shmaddr != reinterpret_cast<char*>(-1)
                  && AttachChecked(display_, api, &info);
  // Marked for removal at once: the segment lives while the client and the
  // server stay attached and never outlives a crashed process.
  shmctl(info.shmid, IPC_RMID, nullptr);
  if (!attached) {
    if (info.shmaddr != reinterpret_cast<char*>(-1))
      shmdt(info.shmaddr);
    return false;
  }
  memset(info.shmaddr, 0, bytes);
  shm_ = info;
  row_bytes_ = row_bytes;
  capacity_width_ = width;
  capacity_height_ = height;
  return true;
}

void XShmSurface::DestroySegment() {
  if (image_) {
    // The image borrows the segment; XDestroyImage would free it as heap memory.
    image_->data = nullptr;
    XDestroyImage(image_);
    image_ = nullptr;
    image_depth_ = 0;
    image_drawable_ = 0;
  }
  if (shm_.shmaddr) {
    if (const ShmApi* api = LoadShm())
      api->detach(display_, &shm_);
    shmdt(shm_.shmaddr);
  }
  shm_ = {};
  capacity_width_ = capacity_height_ = 0;
  row_bytes_ = 0;
  target_ = 0;
}

bool XShmSurface::DescribeImage(Drawable drawable) {
  // A put needs an image described for the drawable's depth (a transparent
  // window is 32-bit, an opaque one 24-bit); both read the segment's rows as
  // little-endian 0xAARRGGBB pixels, so one segment serves either. The
  // attributes query is a round trip that waits behind the server's copy of
  // the previous put, so it runs once per drawable, never per put.
  if (image_ && image_drawable_ == drawable)
    return true;
  XWindowAttributes attrs;
  if (!XGetWindowAttributes(display_, drawable, &attrs))
    return false;
  if (image_ && image_depth_ == attrs.depth) {
    image_drawable_ = drawable;
    return true;
  }
  if (image_) {
    image_->data = nullptr;
    XDestroyImage(image_);
    image_ = nullptr;
  }
  const ShmApi* api = LoadShm();
  XImage* image = api->create_image(display_, attrs.visual, attrs.depth, ZPixmap, nullptr, &shm_,
                                    capacity_width_, capacity_height_);
  if (!image)
    return false;
  if (image->bytes_per_line != static_cast<int>(row_bytes_) || image->bits_per_pixel != 32) {
    XDestroyImage(image);
    return false;
  }
  image->data = shm_.shmaddr;
  image->byte_order = LSBFirst;
  image_ = image;
  image_depth_ = attrs.depth;
  image_drawable_ = drawable;
  return true;
}

}  // namespace ultralight::platform
