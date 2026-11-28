#if defined(DRIVER_D3D12)
#pragma once
#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <stdint.h>
#include <Platform/gpu/d3d12/DescriptorAllocator.h>

using Microsoft::WRL::ComPtr;

namespace ultralight::platform {

class GPUContextD3D12;
class GPUDriverD3D12;

///
/// Direct3D 12 swap chain for a window, registered with the context under a render buffer id.
///
class SwapChainD3D12 {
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
  SwapChainD3D12(GPUContextD3D12* context, GPUDriverD3D12* driver, HWND hWnd, int screen_width,
                 int screen_height, double screen_scale, bool fullscreen, bool enable_vsync,
                 bool sRGB, int samples, bool for_composition = false, UINT frame_latency = 0);

  virtual ~SwapChainD3D12();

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
  virtual IDXGISwapChain3* swap_chain();

  ///
  /// Get the current back buffer resource (for resource barriers).
  ///
  virtual ID3D12Resource* render_target();

  ///
  /// Get the render target view descriptor handle for the current back buffer.
  ///
  virtual D3D12_CPU_DESCRIPTOR_HANDLE render_target_view();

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
  static const UINT BufferCount = 2;

  GPUContextD3D12* context_;
  GPUDriverD3D12* driver_;
  uint32_t render_buffer_id_;
  ComPtr<IDXGISwapChain3> swap_chain_;
  ComPtr<ID3D12Resource> render_targets_[BufferCount];
  DescriptorHandle rtv_handles_[BufferCount];
  HWND hwnd_;
  double scale_;
  bool enable_vsync_;
  uint32_t width_;
  uint32_t height_;
  UINT back_buffer_width_;
  UINT back_buffer_height_;
  HANDLE frame_latency_waitable_ = nullptr;
  // The creation flags; ResizeBuffers must repeat them (the waitable-object flag cannot be
  // added or removed after creation).
  UINT swap_chain_flags_ = 0;
};

} // namespace ultralight::platform

#endif
