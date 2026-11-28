#if defined(DRIVER_D3D11)
#include <Platform/gpu/d3d11/SwapChainD3D11.h>
#include <Platform/gpu/d3d11/GPUDriverD3D11.h>
#include <cassert>
#include <Ultralight/platform/Platform.h>
#include <Ultralight/platform/Logger.h>
#include "../../Log.h"
#include <Platform/Profiling.h>

namespace ultralight::platform {

static void LogSwapChain(LogLevel level, const char* message) {
  detail::Log(level, "render", message);
}

SwapChainD3D11::SwapChainD3D11(GPUContextD3D11* context, GPUDriverD3D11* driver, HWND hWnd,
                               int screen_width, int screen_height, double screen_scale,
                               bool fullscreen, bool enable_vsync, bool sRGB, int samples,
                               bool for_composition, UINT frame_latency)
    : context_(context), driver_(driver), hwnd_(hWnd), enable_vsync_(enable_vsync),
      render_buffer_id_(0) {
  samples_ = samples;
#if ENABLE_MSAA
  samples_ = 4;
#endif
  enable_vsync_ = enable_vsync;
  set_screen_size(screen_width, screen_height);
  set_scale(screen_scale);

  HRESULT hr = S_OK;

  // Get the actual device width/height (may be different than screen size)
  RECT rc;
  ::GetClientRect(hWnd, &rc);
  UINT width = rc.right - rc.left;
  UINT height = rc.bottom - rc.top;

  Microsoft::WRL::ComPtr<IDXGIDevice> dxgiDevice;
  hr = context_->device()->QueryInterface(__uuidof(IDXGIDevice),
                                          (void**)dxgiDevice.GetAddressOf());

  Microsoft::WRL::ComPtr<IDXGIAdapter> dxgiAdapter;
  hr = dxgiDevice->GetAdapter(dxgiAdapter.GetAddressOf());

  Microsoft::WRL::ComPtr<IDXGIFactory> dxgiFactory;
  dxgiAdapter->GetParent(__uuidof(IDXGIFactory), (void**)dxgiFactory.GetAddressOf());

  if (for_composition) {
    // Composition swap chains must be flip-model with nonzero dimensions, and premultiplied
    // alpha is the only alpha mode the flip model supports there.
    Microsoft::WRL::ComPtr<IDXGIFactory2> dxgiFactory2;
    hr = dxgiFactory->QueryInterface(__uuidof(IDXGIFactory2), (void**)dxgiFactory2.GetAddressOf());
    if (FAILED(hr)) {
      swap_chain_.Reset();
      return;
    }

    DXGI_SWAP_CHAIN_DESC1 sd1 = {};
    sd1.Width = width ? width : 1;
    sd1.Height = height ? height : 1;
    sd1.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd1.SampleDesc.Count = 1;
    sd1.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd1.BufferCount = 2;
    sd1.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd1.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    sd1.Flags = frame_latency > 0 ? DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT : 0;

    Microsoft::WRL::ComPtr<IDXGISwapChain1> swap_chain1;
    hr = dxgiFactory2->CreateSwapChainForComposition(context_->device(), &sd1, nullptr,
                                                     swap_chain1.GetAddressOf());
    if (FAILED(hr) && sd1.Flags != 0) {
      LogSwapChain(LogLevel::Warning,
                   "SwapChainD3D11: the runtime refused a frame-latency waitable object; "
                   "presenting without one.");
      sd1.Flags = 0;
      hr = dxgiFactory2->CreateSwapChainForComposition(context_->device(), &sd1, nullptr,
                                                       swap_chain1.GetAddressOf());
    }
    if (FAILED(hr)) {
      swap_chain_.Reset();
      return;
    }
    swap_chain_ = swap_chain1;
    swap_chain_flags_ = sd1.Flags;
    if (sd1.Flags != 0) {
      // A waitable chain's queue limit is per chain (1 by default), not the device's.
      Microsoft::WRL::ComPtr<IDXGISwapChain2> swap_chain2;
      if (SUCCEEDED(swap_chain1.As(&swap_chain2))) {
        swap_chain2->SetMaximumFrameLatency(frame_latency);
        frame_latency_waitable_ = swap_chain2->GetFrameLatencyWaitableObject();
      }
    }
  } else {
    DXGI_SWAP_CHAIN_DESC sd;
    ::ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = width;
    sd.BufferDesc.Height = height;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 120;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = !fullscreen;
    sd.Flags = fullscreen ? DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH : 0;

    hr = dxgiFactory->CreateSwapChain(context_->device(), &sd, swap_chain_.GetAddressOf());

    if (FAILED(hr)) {
      // Unable to create swap chain
      swap_chain_.Reset();
      return;
    }
    swap_chain_flags_ = sd.Flags;
  }

  // Create a render target view
  ID3D11Texture2D* pBackBuffer = nullptr;
  hr = swap_chain_->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
  if (FAILED(hr)) {
    // Unable get back buffer
    swap_chain_.Reset();
    return;
  }

  hr = context_->device()->CreateRenderTargetView(pBackBuffer, nullptr,
                                                  back_buffer_view_.GetAddressOf());
  pBackBuffer->Release();
  if (FAILED(hr)) {
    // Unable create back buffer view
    swap_chain_.Reset();
    return;
  }

  render_buffer_id_ = driver_->NextRenderBufferId();

  context_->immediate_context()->OMSetRenderTargets(1, back_buffer_view_.GetAddressOf(), nullptr);

  // Setup the viewport
  D3D11_VIEWPORT vp;
  ZeroMemory(&vp, sizeof(vp));
  vp.Width = (float)width * (float)scale();
  vp.Height = (float)height * (float)scale();
  vp.MinDepth = 0.0f;
  vp.MaxDepth = 1.0f;
  vp.TopLeftX = 0;
  vp.TopLeftY = 0;
  context_->immediate_context()->RSSetViewports(1, &vp);

  back_buffer_width_ = width;
  back_buffer_height_ = height;
}

SwapChainD3D11::~SwapChainD3D11() {
  if (frame_latency_waitable_)
    CloseHandle(frame_latency_waitable_);
}

IDXGISwapChain* SwapChainD3D11::swap_chain() { return swap_chain_.Get(); }

ID3D11RenderTargetView* SwapChainD3D11::render_target_view() { return back_buffer_view_.Get(); }

bool SwapChainD3D11::PresentFrame(bool do_not_wait) {
  ProfiledZone;
  if (!swap_chain_)
    return false;
  const UINT flags = do_not_wait ? DXGI_PRESENT_DO_NOT_WAIT : 0;
  const bool presented = SUCCEEDED(swap_chain_->Present(enable_vsync_ ? 1 : 0, flags));
  if (presented)
    UL_GPU_COUNT(context_, frames_presented);
  return presented;
}

void SwapChainD3D11::Resize(int width, int height) {
  ProfiledZone;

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

  context_->immediate_context()->OMSetRenderTargets(0, 0, 0);
  back_buffer_view_.Reset();

  HRESULT hr;
  hr = swap_chain_->ResizeBuffers(0, client_width, client_height, DXGI_FORMAT_UNKNOWN,
                                  swap_chain_flags_);
  bool resized = SUCCEEDED(hr);
  if (!resized) {
    // A failed resize leaves the swap chain's buffers unchanged; rebuild the view over
    // the old buffer and keep running at the previous size instead of tearing down.
    LogSwapChain(LogLevel::Error,
                 "SwapChainD3D11::Resize: IDXGISwapChain::ResizeBuffers failed; keeping the "
                 "previous backbuffer size.");
  }

  // Create a render target view
  ID3D11Texture2D* pBackBuffer = nullptr;
  hr = swap_chain_->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
  if (FAILED(hr)) {
    LogSwapChain(LogLevel::Error,
                 "SwapChainD3D11::Resize: unable to get the back buffer; the window will not "
                 "display until a later resize succeeds.");
    return;
  }

  hr = context_->device()->CreateRenderTargetView(pBackBuffer, nullptr,
                                                  back_buffer_view_.GetAddressOf());
  pBackBuffer->Release();
  if (FAILED(hr)) {
    LogSwapChain(LogLevel::Error,
                 "SwapChainD3D11::Resize: unable to create a render target view; the window will "
                 "not display until a later resize succeeds.");
    return;
  }

  context_->immediate_context()->OMSetRenderTargets(1, back_buffer_view_.GetAddressOf(), nullptr);

  if (!resized)
    return;

  // Setup the viewport
  D3D11_VIEWPORT vp;
  ZeroMemory(&vp, sizeof(vp));
  vp.Width = (float)client_width * (float)scale();
  vp.Height = (float)client_height * (float)scale();
  vp.MinDepth = 0.0f;
  vp.MaxDepth = 1.0f;
  vp.TopLeftX = 0;
  vp.TopLeftY = 0;
  context_->immediate_context()->RSSetViewports(1, &vp);

  back_buffer_width_ = client_width;
  back_buffer_height_ = client_height;
}

// Scale is calculated from monitor DPI, see Application::SetScale
void SwapChainD3D11::set_scale(double scale) { scale_ = scale; }

double SwapChainD3D11::scale() const { return scale_; }

// This is in units, not actual pixels.
void SwapChainD3D11::set_screen_size(uint32_t width, uint32_t height) {
  width_ = width;
  height_ = height;
}

void SwapChainD3D11::screen_size(uint32_t& width, uint32_t& height) {
  width = width_;
  height = height_;
}

UINT SwapChainD3D11::back_buffer_width() { return back_buffer_width_; }

UINT SwapChainD3D11::back_buffer_height() { return back_buffer_height_; }

uint64_t SwapChainD3D11::back_buffer_bytes() const {
  if (!swap_chain_)
    return 0;

  DXGI_SWAP_CHAIN_DESC desc = {};
  if (FAILED(swap_chain_->GetDesc(&desc)))
    return 0;

  // All formats this class creates are 32-bit.
  return (uint64_t)desc.BufferDesc.Width * desc.BufferDesc.Height * 4 * desc.BufferCount;
}

} // namespace ultralight::platform

#endif