#if defined(DRIVER_D3D11)
#pragma once
#include <d3d11.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <stdint.h>
#include <Ultralight/Geometry.h>
#include <unordered_map>
#include <Platform/Defines.h>
#include <Platform/Profiling.h>

#define ENABLE_MSAA 1

namespace ultralight::platform {

class SwapChainD3D11;

#if ULP_TESTING
///
/// Testing-only. Activity counters kept by the Direct3D 11 driver.
///
/// Every field is bumped on the render thread, so plain integers suffice. Nothing reads them to
/// make a decision, they are only copied out by GPUDriverD3D11::GetDriverCounters().
///
struct GPUActivityCountersD3D11 {
  uint64_t frames = 0;
  uint64_t draws = 0;
  uint64_t draws_dropped = 0;
  uint64_t clears_requested = 0;
  uint64_t textures_created = 0;
  uint64_t textures_destroyed = 0;
  uint64_t render_targets_created = 0;
  uint64_t render_targets_destroyed = 0;
  uint64_t texture_uploads = 0;
  uint64_t texture_upload_bytes = 0;
  uint64_t texture_uploads_partial = 0;
  uint64_t geometry_created = 0;
  uint64_t geometry_destroyed = 0;
  uint64_t geometry_updates = 0;
  uint64_t geometry_upload_bytes = 0;
  uint64_t frames_presented = 0;
  uint64_t readbacks = 0;
  uint64_t gpu_busy_us = 0;
  uint64_t gpu_timed_frames = 0;
};
#ifndef UL_GPU_COUNT_ADD
#define UL_GPU_COUNT_ADD(ctx, field, n) ((void)((ctx)->counters().field += (n)))
#endif
#else
#ifndef UL_GPU_COUNT_ADD
#define UL_GPU_COUNT_ADD(ctx, field, n) ((void)0)
#endif
#endif
#ifndef UL_GPU_COUNT
#define UL_GPU_COUNT(ctx, field) UL_GPU_COUNT_ADD(ctx, field, 1)
#endif

///
/// Direct3D 11 GPU context (the device, immediate context, and shared render state used by
/// GPUDriverD3D11 and SwapChainD3D11).
///
class GPUContextD3D11 {
 public:
  GPUContextD3D11();

  virtual ~GPUContextD3D11();

  virtual void BeginDrawing();

  virtual void EndDrawing();

#if ULP_TESTING
  GPUActivityCountersD3D11& counters() { return counters_; }

  // Bracket the engine's command list (GPUDriverD3D11::DrawCommandList) with the
  // timestamp pair; bracketing the whole frame would include the present's
  // vblank wait and any held frame on the GPU timeline.
  void BeginFrameTiming();
  void EndFrameTiming();
#endif

  virtual ID3D11Device* device();

  virtual ID3D11DeviceContext* immediate_context();

  virtual void EnableBlend();
  virtual void DisableBlend();

  ///
  /// Set a specific blend state (source factor, destination factor, and equation) for subsequent
  /// draws.
  ///
  virtual void SetBlendState(uint8_t src_factor, uint8_t dst_factor, uint8_t equation);

  virtual void EnableScissor();
  virtual void DisableScissor();

  ///
  /// Register a swap chain so its render buffer id can be bound.
  ///
  void AddSwapChain(SwapChainD3D11* swap_chain);

  ///
  /// Unregister a swap chain.
  ///
  void RemoveSwapChain(SwapChainD3D11* swap_chain);

  ///
  /// Look up a registered swap chain by its render buffer id (null if none).
  ///
  SwapChainD3D11* GetSwapChainByRenderBufferId(uint32_t render_buffer_id);

  ///
  /// Get the process-local video memory usage and budget reported by DXGI.
  ///
  /// @return  Returns false when the adapter query interface is unavailable.
  ///
  bool QueryVideoMemoryInfo(uint64_t& usage_bytes, uint64_t& budget_bytes);

  ///
  /// Get the dedicated VRAM and UTF-8 name of the active adapter.
  ///
  /// @return  Returns false when the adapter query interface is unavailable.
  ///
  bool GetAdapterInfo(uint64_t& dedicated_video_bytes, char* description,
                      size_t description_size);

  ///
  /// Get the total back-buffer bytes and count across all registered swap chains.
  ///
  void GetSwapChainStats(uint64_t& bytes, uint32_t& count);

#if ULP_HAS_APPCORE && defined(TRACY_PROFILE_PERFORMANCE)
  TracyD3D11Ctx GetTracyContext() { return tracy_ctx_; }
#endif

 private:
  // Helper method to get or create a blend state based on blend parameters
  ID3D11BlendState* GetOrCreateBlendState(uint8_t src_factor, uint8_t dst_factor, uint8_t equation);

  // Create a unique key for blend state cache from parameters
  uint32_t MakeBlendStateKey(uint8_t src_factor, uint8_t dst_factor, uint8_t equation) const {
    return (static_cast<uint32_t>(src_factor) << 16) |
           (static_cast<uint32_t>(dst_factor) << 8) |
           static_cast<uint32_t>(equation);
  }

  Microsoft::WRL::ComPtr<ID3D11Device> device_;
  Microsoft::WRL::ComPtr<ID3D11DeviceContext> immediate_context_;
  Microsoft::WRL::ComPtr<IDXGIAdapter3> dxgi_adapter_;
  Microsoft::WRL::ComPtr<ID3D11BlendState> blend_state_;
  Microsoft::WRL::ComPtr<ID3D11BlendState> disabled_blend_state_;
  Microsoft::WRL::ComPtr<ID3D11RasterizerState> rasterizer_state_;
  Microsoft::WRL::ComPtr<ID3D11RasterizerState> scissored_rasterizer_state_;
  D3D_FEATURE_LEVEL feature_level_;

  // Cache for dynamically created blend states
  std::unordered_map<uint32_t, Microsoft::WRL::ComPtr<ID3D11BlendState>> blend_state_cache_;

  // Current blend state (for tracking)
  Microsoft::WRL::ComPtr<ID3D11BlendState> current_blend_state_;

  std::unordered_map<uint32_t, SwapChainD3D11*> swap_chains_by_render_buffer_id_;
#if ULP_HAS_APPCORE && defined(TRACY_PROFILE_PERFORMANCE)
  TracyD3D11Ctx tracy_ctx_ = nullptr;
#endif

#if ULP_TESTING
  // Testing-only GPU frame timing: a small ring of timestamp-query triples so a
  // frame's result is read back a few frames later without ever waiting on the GPU.
  struct TimestampSlot {
    Microsoft::WRL::ComPtr<ID3D11Query> disjoint;
    Microsoft::WRL::ComPtr<ID3D11Query> begin;
    Microsoft::WRL::ComPtr<ID3D11Query> end;
    bool pending = false;
  };
  static const uint32_t kTimestampSlots = 4;

  bool EnsureTimestampSlots();

  GPUActivityCountersD3D11 counters_;
  TimestampSlot timestamp_slots_[kTimestampSlots];
  uint32_t timestamp_read_ = 0;
  uint32_t timestamp_write_ = 0;
  bool timestamp_slots_attempted_ = false;
  bool frame_timed_ = false;
#endif
};

// Helper macro for GPU zones that automatically gets the Tracy context
// Usage: ProfileGPUZone("GPU_DrawGeometry")
// Requires context_ to be a GPUContextD3D11* member variable
#if ULP_HAS_APPCORE && defined(TRACY_PROFILE_PERFORMANCE)
#define ProfileGPUZone(name) \
  auto ___tracy_gpu_ctx = context_->GetTracyContext(); \
  TracyD3D11Zone(___tracy_gpu_ctx, name)
#else
#define ProfileGPUZone(name)
#endif

} // namespace ultralight::platform

#endif
