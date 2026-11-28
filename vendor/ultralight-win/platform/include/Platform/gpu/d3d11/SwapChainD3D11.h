#if defined(DRIVER_D3D11)
#pragma once
#include <Platform/gpu/d3d11/GPUContextD3D11.h>

namespace ultralight::platform {

class GPUDriverD3D11;

///
/// Direct3D 11 swap chain for a window, registered with the context under a render buffer id.
///
class SwapChainD3D11 {
 public:
  ///
  /// Create a swap chain for a window.
  ///
  /// When `for_composition` is true, the swap chain is created for system composition with
  /// premultiplied per-pixel alpha and no HWND binding instead of presenting to the window
  /// directly. You attach it to the window's composition visual tree yourself.
  ///
  /// When `frame_latency` is nonzero on a composition swap chain, the chain is created with a
  /// frame-latency waitable object and queues at most that many frames for display (see
  /// frame_latency_waitable()). If the runtime refuses the object, the chain is created without it.
  ///
  /// The chain has two buffers, so only a `frame_latency` of 1 keeps every present from blocking.
  ///
  /// @note  `frame_latency` is ignored for window-bound swap chains.
  ///
  SwapChainD3D11(GPUContextD3D11* context, GPUDriverD3D11* driver, HWND hWnd, int screen_width,
                 int screen_height, double screen_scale, bool fullscreen, bool enable_vsync,
                 bool sRGB, int samples, bool for_composition = false, UINT frame_latency = 0);

  virtual ~SwapChainD3D11();

  ///
  /// Present the current frame.
  ///
  /// @param  do_not_wait  Skip the present instead of waiting if the call would block because no
  ///                      back buffer is free yet. The frame remains in the back buffer and can be
  ///                      presented again later.
  ///
  /// @return  Returns whether the frame was queued.
  ///
  virtual bool PresentFrame(bool do_not_wait = false);

  ///
  /// The frame-latency waitable object, or null if the chain has none.
  ///
  /// Wait on this handle before drawing each frame. A satisfied wait reserves one queued frame slot
  /// that the next PresentFrame() consumes, so with a `frame_latency` of 1 a present never blocks
  /// on the display.
  ///
  /// @note  The swap chain owns this handle.
  ///
  HANDLE frame_latency_waitable() const { return frame_latency_waitable_; }

  ///
  /// Resize to a certain screen size, in virtual units (the back buffer is sized from the window's
  /// client rect).
  ///
  virtual void Resize(int width, int height);

  ///
  /// Get the DXGI swap chain (null if swap chain creation failed).
  ///
  virtual IDXGISwapChain* swap_chain();

  ///
  /// Get the render target view for the back buffer.
  ///
  virtual ID3D11RenderTargetView* render_target_view();

  ///
  /// Get the render buffer id the engine binds to draw into this swap chain (0 if swap chain
  /// creation failed).
  ///
  uint32_t render_buffer_id() const { return render_buffer_id_; }

  ///
  /// Set the DPI scale of the window (the ratio of pixels to virtual units).
  ///
  virtual void set_scale(double scale);
  virtual double scale() const;

  ///
  /// Set the screen size, in virtual units (not pixels).
  ///
  virtual void set_screen_size(uint32_t width, uint32_t height);
  virtual void screen_size(uint32_t& width, uint32_t& height);

  ///
  /// Get the back buffer width, in pixels.
  ///
  UINT back_buffer_width();

  ///
  /// Get the back buffer height, in pixels.
  ///
  UINT back_buffer_height();

  ///
  /// Get the total bytes of back-buffer storage across all buffers in the chain.
  ///
  uint64_t back_buffer_bytes() const;

 private:
  GPUContextD3D11* context_;
  GPUDriverD3D11* driver_;
  uint32_t render_buffer_id_;
  Microsoft::WRL::ComPtr<IDXGISwapChain> swap_chain_;
  Microsoft::WRL::ComPtr<ID3D11RenderTargetView> back_buffer_view_;
  HWND hwnd_;
  double scale_;
  bool enable_vsync_;
  uint32_t width_;
  uint32_t height_;
  UINT back_buffer_width_ = 0;
  UINT back_buffer_height_ = 0;
  int samples_ = 1;
  HANDLE frame_latency_waitable_ = nullptr;
  // The creation flags; ResizeBuffers must repeat them (the waitable-object flag cannot be
  // added or removed after creation).
  UINT swap_chain_flags_ = 0;
};

} // namespace ultralight::platform

#endif
