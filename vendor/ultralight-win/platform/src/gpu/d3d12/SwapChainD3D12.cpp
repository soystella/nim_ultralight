#if defined(DRIVER_D3D12)
#include <Platform/gpu/d3d12/SwapChainD3D12.h>
#include <Platform/gpu/d3d12/GPUContextD3D12.h>
#include <Platform/gpu/d3d12/GPUDriverD3D12.h>
#include <Platform/gpu/d3d12/d3dx12.h>
#include <cassert>
#include <Ultralight/platform/Platform.h>
#include <Ultralight/platform/Logger.h>
#include "../../Log.h"

namespace ultralight::platform {

static void LogSwapChain(LogLevel level, const char* message) {
  detail::Log(level, "render", message);
}

SwapChainD3D12::SwapChainD3D12(GPUContextD3D12* context, GPUDriverD3D12* driver, HWND hWnd,
                               int screen_width, int screen_height, double screen_scale,
                               bool fullscreen, bool enable_vsync, bool sRGB, int samples,
                               bool for_composition, UINT frame_latency)
    : context_(context), driver_(driver), hwnd_(hWnd), enable_vsync_(enable_vsync),
      render_buffer_id_(0), back_buffer_width_(0), back_buffer_height_(0) {
  set_screen_size(screen_width, screen_height);
  set_scale(screen_scale);

  // Get the actual device width/height (may be different than screen size)
  RECT rc;
  ::GetClientRect(hWnd, &rc);
  UINT width = rc.right - rc.left;
  UINT height = rc.bottom - rc.top;

  // Create DXGI factory to create the swap chain
  ComPtr<IDXGIFactory4> factory;
  UINT dxgiFactoryFlags = 0;
#if defined(_DEBUG)
  dxgiFactoryFlags |= DXGI_CREATE_FACTORY_DEBUG;
#endif
  HRESULT hr = CreateDXGIFactory2(dxgiFactoryFlags, IID_PPV_ARGS(&factory));
  if (FAILED(hr))
    return;

  // Describe and create the swap chain
  DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};
  swapChainDesc.BufferCount = BufferCount;
  swapChainDesc.Width = width ? width : 1;
  swapChainDesc.Height = height ? height : 1;
  swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
  swapChainDesc.SampleDesc.Count = 1;

  ComPtr<IDXGISwapChain1> swapChain;
  if (for_composition) {
    // Premultiplied alpha is the only alpha mode the flip model supports for composition.
    swapChainDesc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    swapChainDesc.Flags
        = frame_latency > 0 ? DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT : 0;
    hr = factory->CreateSwapChainForComposition(
      context_->command_queue(), // D3D12 swap chain requires command queue
      &swapChainDesc,
      nullptr,
      &swapChain);
    if (FAILED(hr) && swapChainDesc.Flags != 0) {
      LogSwapChain(LogLevel::Warning,
                   "SwapChainD3D12: the runtime refused a frame-latency waitable object; "
                   "presenting without one.");
      swapChainDesc.Flags = 0;
      hr = factory->CreateSwapChainForComposition(context_->command_queue(), &swapChainDesc,
                                                  nullptr, &swapChain);
    }
  } else {
    hr = factory->CreateSwapChainForHwnd(
      context_->command_queue(), // D3D12 swap chain requires command queue
      hWnd,
      &swapChainDesc,
      nullptr,
      nullptr,
      &swapChain);
  }

  if (FAILED(hr))
    return;

  // Disable Alt+Enter fullscreen toggle
  if (!for_composition)
    factory->MakeWindowAssociation(hWnd, DXGI_MWA_NO_ALT_ENTER);

  // Get IDXGISwapChain3 interface for GetCurrentBackBufferIndex()
  hr = swapChain.As(&swap_chain_);
  if (FAILED(hr))
    return;

  swap_chain_flags_ = swapChainDesc.Flags;
  if (swapChainDesc.Flags != 0) {
    // A waitable chain's queue limit is per chain (1 by default), not the device's.
    swap_chain_->SetMaximumFrameLatency(frame_latency);
    frame_latency_waitable_ = swap_chain_->GetFrameLatencyWaitableObject();
  }

  // Create RTVs for each back buffer
  for (UINT i = 0; i < BufferCount; i++) {
    hr = swap_chain_->GetBuffer(i, IID_PPV_ARGS(&render_targets_[i]));
    if (FAILED(hr))
      return;

    rtv_handles_[i] = context_->descriptor_allocator()->Create(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

    D3D12_RENDER_TARGET_VIEW_DESC rtvDesc = {};
    rtvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;
    context_->device()->CreateRenderTargetView(render_targets_[i].Get(), &rtvDesc,
                                               rtv_handles_[i].cpu_handle());
  }

  render_buffer_id_ = driver_->NextRenderBufferId();

  back_buffer_width_ = width;
  back_buffer_height_ = height;
}

SwapChainD3D12::~SwapChainD3D12() {
  if (frame_latency_waitable_)
    CloseHandle(frame_latency_waitable_);
}

IDXGISwapChain3* SwapChainD3D12::swap_chain() { return swap_chain_.Get(); }

ID3D12Resource* SwapChainD3D12::render_target() {
  if (!swap_chain_)
    return nullptr;
  UINT index = swap_chain_->GetCurrentBackBufferIndex();
  return render_targets_[index].Get();
}

D3D12_CPU_DESCRIPTOR_HANDLE SwapChainD3D12::render_target_view() {
  UINT index = swap_chain_ ? swap_chain_->GetCurrentBackBufferIndex() : 0;
  return rtv_handles_[index].cpu_handle();
}

bool SwapChainD3D12::PresentFrame(bool do_not_wait) {
  if (!swap_chain_)
    return false;
  const UINT flags = do_not_wait ? DXGI_PRESENT_DO_NOT_WAIT : 0;
  const bool presented = SUCCEEDED(swap_chain_->Present(enable_vsync_ ? 1 : 0, flags));
  if (presented)
    UL_GPU_COUNT(context_, frames_presented);
  return presented;
}

void SwapChainD3D12::Resize(int width, int height) {
  set_screen_size(width, height);

  // Get the actual device width/height (may be different than screen size)
  RECT rc;
  ::GetClientRect(hwnd_, &rc);
  UINT client_width = rc.right - rc.left;
  UINT client_height = rc.bottom - rc.top;

  // A minimized window reports a 0x0 client area. Zero extents mean use-the-window-size
  // only for HWND-bound swap chains (a composition swap chain has no target window and
  // the call fails), so keep the current buffers; the restore delivers a real size.
  if (client_width == 0 || client_height == 0)
    return;

  // Release back buffer references before resize
  for (UINT i = 0; i < BufferCount; i++)
    render_targets_[i].Reset();

  HRESULT hr = swap_chain_->ResizeBuffers(BufferCount, client_width, client_height,
                                          DXGI_FORMAT_UNKNOWN, swap_chain_flags_);
  bool resized = SUCCEEDED(hr);
  if (!resized) {
    // A failed resize leaves the swap chain's buffers unchanged; rebuild the views over
    // the old buffers and keep running at the previous size instead of leaving
    // render_target() null.
    LogSwapChain(LogLevel::Error,
                 "SwapChainD3D12::Resize: IDXGISwapChain::ResizeBuffers failed; keeping the "
                 "previous backbuffer size.");
  }

  // Recreate RTVs for each back buffer
  for (UINT i = 0; i < BufferCount; i++) {
    hr = swap_chain_->GetBuffer(i, IID_PPV_ARGS(&render_targets_[i]));
    if (FAILED(hr)) {
      LogSwapChain(LogLevel::Error,
                   "SwapChainD3D12::Resize: unable to get a back buffer; the window will not "
                   "display until a later resize succeeds.");
      return;
    }

    D3D12_RENDER_TARGET_VIEW_DESC rtvDesc = {};
    rtvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;
    context_->device()->CreateRenderTargetView(render_targets_[i].Get(), &rtvDesc,
                                               rtv_handles_[i].cpu_handle());
  }

  if (!resized)
    return;

  back_buffer_width_ = client_width;
  back_buffer_height_ = client_height;
}

void SwapChainD3D12::set_scale(double scale) { scale_ = scale; }

double SwapChainD3D12::scale() const { return scale_; }

void SwapChainD3D12::set_screen_size(uint32_t width, uint32_t height) {
  width_ = width;
  height_ = height;
}

void SwapChainD3D12::screen_size(uint32_t& width, uint32_t& height) {
  width = width_;
  height = height_;
}

UINT SwapChainD3D12::back_buffer_width() { return back_buffer_width_; }

UINT SwapChainD3D12::back_buffer_height() { return back_buffer_height_; }

uint64_t SwapChainD3D12::back_buffer_bytes() const {
  if (!swap_chain_)
    return 0;

  DXGI_SWAP_CHAIN_DESC1 desc = {};
  if (FAILED(swap_chain_->GetDesc1(&desc)))
    return 0;

  // All formats this class creates are 32-bit.
  return (uint64_t)desc.Width * desc.Height * 4 * desc.BufferCount;
}

} // namespace ultralight::platform

#endif
