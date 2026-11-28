#pragma once
#include <Ultralight/platform/GPUDriver.h>
#include <Ultralight/platform/Config.h>
#include <Platform/GPUDriver.h>
#include <memory>
#include <unordered_map>

typedef struct GLFWwindow GLFWwindow;
typedef struct __GLsync* GLsync;

namespace ultralight::platform {

///
/// OpenGL GPU context, owns the GL context (via a hidden GLFW window) that every window shares and
/// the GPUDriverGL that draws with it.
///
class GPUContextGL {
protected:
  std::unique_ptr<GPUDriver> driver_;
  GLFWwindow* window_;
  GLFWwindow* active_window_ = nullptr;
  bool msaa_enabled_;
  std::unordered_map<uint32_t, GLFWwindow*> windows_by_render_buffer_id_;
public:
  ///
  /// How many presented frames may be in flight on the GPU: the CPU builds
  /// one frame while the GPU finishes the previous one and waits for the
  /// frame before that (the same policy as the Direct3D 12 and Metal contexts).
  ///
  static constexpr uint32_t kFramesInFlight = 2;
protected:
  GLsync frame_fences_[kFramesInFlight] = {};
  uint32_t frame_index_ = 0;
public:
  GPUContextGL(bool enable_vsync, bool enable_msaa);

  virtual ~GPUContextGL();

  ///
  /// Whether the context was created. False when the server has no usable OpenGL (no GLX, or no
  /// GL 4.2 core profile); driver() and window() are null then.
  ///
  bool valid() const { return window_ != nullptr; }

  virtual GPUDriver* driver() const { return driver_.get(); }

  virtual ultralight::FaceWinding face_winding() const { return ultralight::FaceWinding::CounterClockwise; }

  ///
  /// Start a frame: waits until the frame that last used this frame slot has
  /// finished on the GPU (see kFramesInFlight).
  ///
  virtual void BeginDrawing();

  virtual void EndDrawing() {}

  ///
  /// Mark the end of a presented frame, right after the window's buffer swap
  /// (a fence is inserted behind it). Pass wait_for_completion to block until
  /// the frame, swap included, has landed.
  ///
  virtual void FramePresented(bool wait_for_completion);

  virtual bool msaa_enabled() const { return msaa_enabled_; }

  ///
  /// Get the hidden window that owns the OpenGL context. Every other window created during the
  /// app's lifetime shares this context.
  ///
  virtual GLFWwindow* window() { return window_; }

  ///
  /// Set the window whose GL context is current. Framebuffer objects aren't shared across GL
  /// contexts (and don't need to be shared across windows here), so the driver creates them
  /// against the active window's context.
  ///
  virtual void set_active_window(GLFWwindow* win) { active_window_ = win; }

  virtual GLFWwindow* active_window() { return active_window_; }

  ///
  /// Register a window under a render buffer id, so binding that id draws to the window's default
  /// framebuffer (as the Direct3D and Metal contexts do for their swap chains and drawables).
  ///
  virtual void AddWindow(uint32_t render_buffer_id, GLFWwindow* window) {
    windows_by_render_buffer_id_[render_buffer_id] = window;
  }

  ///
  /// Unregister a window.
  ///
  virtual void RemoveWindow(uint32_t render_buffer_id) {
    windows_by_render_buffer_id_.erase(render_buffer_id);
  }

  ///
  /// Get the total size and count of the registered windows' backbuffers.
  ///
  void GetSwapChainStats(uint64_t& bytes, uint32_t& count);

  ///
  /// Look up a registered window by its render buffer id (null if none).
  ///
  virtual GLFWwindow* GetWindowByRenderBufferId(uint32_t render_buffer_id) {
    auto i = windows_by_render_buffer_id_.find(render_buffer_id);
    return i == windows_by_render_buffer_id_.end() ? nullptr : i->second;
  }
};

}  // namespace ultralight::platform