#if defined(DRIVER_D3D12)
#pragma once
#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <stdint.h>
#include <map>
#include <unordered_map>
#include <vector>
#include <memory>
#include <Platform/gpu/d3d12/D3D12MemAlloc.h>
#include <Platform/gpu/d3d12/DescriptorAllocator.h>
#include <Platform/Defines.h>
#include <Ultralight/Geometry.h>
#include <Ultralight/platform/GPUDriver.h>

#define ENABLE_MSAA 1

using Microsoft::WRL::ComPtr;

namespace ultralight::platform {

class SwapChainD3D12;

///
/// The render state a pipeline state object is generated from.
///
struct RenderState {
  RenderState();

  size_t Hash();

  void Reset();

  ShaderType shader_type;
  bool blend_enabled;
  uint8_t blend_src_factor;
  uint8_t blend_dst_factor;
  uint8_t blend_equation;
  DXGI_FORMAT render_target_format;
  UINT sample_count;
};

#if ULP_TESTING
///
/// Testing-only. Activity counters kept by the Direct3D 12 driver.
///
/// Every field is bumped on the render thread, so plain integers suffice. Nothing reads them to
/// make a decision, they are only copied out by GPUDriverD3D12::GetDriverCounters().
///
struct GPUActivityCountersD3D12 {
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
/// Direct3D 12 GPU context (the device, command queue and list, resource and descriptor allocators,
/// and per-frame release lists used by GPUDriverD3D12 and SwapChainD3D12).
///
class GPUContextD3D12 {
public:
  GPUContextD3D12();

  virtual ~GPUContextD3D12();

  ///
  /// Initialize the device, allocator, command queue, root signature, shaders, and fence. No window
  /// is needed-- swap chains are created separately.
  ///
  /// @return  Returns whether or not initialization succeeded.
  ///
  bool Initialize();

  ///
  /// Load the compiled-in shader blobs for every ShaderType (Initialize() calls this for you).
  ///
  /// @return  Always returns true.
  ///
  bool LoadShaders();

  virtual ID3D12Device* device();

  virtual ID3D12CommandQueue* command_queue() { return command_queue_.Get(); }

  virtual ID3D12GraphicsCommandList* command_list() { return command_list_.Get(); }

  D3D12MA::Allocator* allocator();

  DescriptorAllocator* descriptor_allocator() { return descriptor_allocator_.get(); }

  GPUDescriptorRingBuffer* gpu_descriptor_ring_buffer() { return gpu_descriptor_ring_buffer_.get(); }

  virtual void BeginDrawing();

  virtual void EndDrawing();

  ///
  /// Execute the command list, signal the fence, and move to the next frame.
  ///
  /// You should call this after all swap chains have been presented.
  ///
  virtual void Flush();

#if ULP_TESTING
  ///
  /// Testing-only. Close and execute the command list, block until the GPU completes it, then
  /// reset the command list to a recordable state (without advancing the frame index). This lets a
  /// texture readback run synchronously outside the normal frame loop.
  ///
  /// @note  Only available when ULP_TESTING is set (see Defines.h).
  ///
  void ExecuteAndWait();

  GPUActivityCountersD3D12& counters() { return counters_; }
#endif

  virtual void set_shader_type(ShaderType type) { render_state_.shader_type = type; }
  virtual ShaderType shader_type() const { return render_state_.shader_type; }

  virtual void set_blend_enabled(bool val) { render_state_.blend_enabled = val; }
  virtual bool blend_enabled() const { return render_state_.blend_enabled; }

  ///
  /// Enable blending for subsequent draws.
  ///
  virtual void EnableBlend();

  ///
  /// Disable blending for subsequent draws.
  ///
  virtual void DisableBlend();

  ///
  /// Set a specific blend state (source factor, destination factor, and equation) for subsequent
  /// draws.
  ///
  virtual void SetBlendState(uint8_t src_factor, uint8_t dst_factor, uint8_t equation);

  virtual void set_render_target_format(DXGI_FORMAT format) { render_state_.render_target_format = format; }
  virtual DXGI_FORMAT render_target_format() { return render_state_.render_target_format; }

  virtual void set_sample_count(UINT sample_count) { render_state_.sample_count = sample_count; }
  virtual UINT sample_count() { return render_state_.sample_count; }

  ///
  /// Get the pipeline state for the current render state (generated and cached on first use).
  ///
  ComPtr<ID3D12PipelineState> pipeline_state();

  ///
  /// Release a resource once the GPU has finished the current frame.
  ///
  void ReleaseWhenFrameComplete(ComPtr<D3D12MA::Allocation>&& resource);

  ///
  /// Release a descriptor handle once the GPU has finished the current frame.
  ///
  void ReleaseWhenFrameComplete(DescriptorHandle&& handle);

  ///
  /// Register a swap chain so its render buffer id can be bound.
  ///
  void AddSwapChain(SwapChainD3D12* swap_chain);

  ///
  /// Unregister a swap chain.
  ///
  void RemoveSwapChain(SwapChainD3D12* swap_chain);

  ///
  /// Look up a registered swap chain by its render buffer id (null if none).
  ///
  SwapChainD3D12* GetSwapChainByRenderBufferId(uint32_t render_buffer_id);

  ///
  /// Get the allocator-committed heap bytes plus the process-local video memory usage and budget,
  /// from the allocator's budget query.
  ///
  /// @return  Returns false when the allocator is unavailable.
  ///
  bool GetMemoryBudget(uint64_t& allocator_committed_bytes, uint64_t& usage_bytes,
                       uint64_t& budget_bytes);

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

  ///
  /// Get the bytes of per-frame transient GPU memory (pending upload-heap releases, constant-buffer
  /// pools, and the shader-visible descriptor ring).
  ///
  uint64_t GetTransientBytes();

  UINT frame_index() { return frame_index_; }
  static const UINT FrameCount = 2;

  struct ConstantBuffer {
    ComPtr<D3D12MA::Allocation> buffer_;
    DescriptorHandle cbv_handle_;
  };

  ConstantBuffer* GetConstantBufferForWriting() { return frame().constant_buffer_pool_.GetBufferForWriting(this); }

private:
  void GetHardwareAdapter(_In_ IDXGIFactory2* pFactory, _Outptr_result_maybenull_ IDXGIAdapter1** ppAdapter);
  void MoveToNextFrame();
  void WaitForGpu();
  void ResetCommandList();

  // The active frame index currently being drawn on the CPU (always < FrameCount)
  UINT frame_index_;

  // Fence to track which frames have been processed by GPU.
  HANDLE fence_event_;
  ComPtr<ID3D12Fence> fence_;

  struct ConstantBufferPool {
    std::vector<ConstantBuffer> pool_;
    size_t next_idx_ = 0;

    void Reset() { next_idx_ = 0; }

    // Gets a ConstantBuffer from the pool or creates one if none available.
    ConstantBuffer* GetBufferForWriting(GPUContextD3D12* ctx);
  };

  // Each Frame keeps track of its own allocator(s), resources, and handles.
  struct Frame {
    ComPtr<ID3D12CommandAllocator> command_allocator_;

    // All temporary resources (eg, UPLOAD HEAP) allocated during this frame.
    // These resources will be released after this frame has been processed on GPU.
    std::vector<ComPtr<D3D12MA::Allocation>> resources_to_release_;

    // All temporary descriptor handles allocated during this frame.
    // These handles will be released after this frame has been processed on GPU.
    std::vector<DescriptorHandle> handles_to_release_;

    // Fence value so we can track which frame has been processed by GPU.
    UINT64 fence_value_ = 0;

    // We use a per-frame pool of ConstantBuffers. The size of this pool currently never decreases.
    ConstantBufferPool constant_buffer_pool_;
  } frames_[FrameCount];

  Frame& frame() { return frames_[frame_index_]; }

  ComPtr<ID3D12Device> device_;
  ComPtr<IDXGIAdapter3> dxgi_adapter_;

  ComPtr<ID3D12CommandQueue> command_queue_;
  ComPtr<ID3D12RootSignature> root_signature_;
  ComPtr<ID3D12GraphicsCommandList> command_list_;

  // Custom resource allocator, we use this to manage all resource allocations
  ComPtr<D3D12MA::Allocator> allocator_;

  // Custom CPU-only descriptor allocator, uses a freelist to recycle descriptors
  std::unique_ptr<DescriptorAllocator> descriptor_allocator_;

  // Ring buffer for passing descriptors to GPU. Uses a fixed-size heap.
  std::unique_ptr<GPUDescriptorRingBuffer> gpu_descriptor_ring_buffer_;

  struct ShaderEntry {
    D3D12_INPUT_LAYOUT_DESC input_layout;
    ComPtr<ID3DBlob> vertex_shader;
    ComPtr<ID3DBlob> pixel_shader;
  };
  typedef std::map<ShaderType, ShaderEntry> ShaderMap;
  ShaderMap shaders_;

  // We generate and cache pipeline states based on the active RenderState.
  RenderState render_state_;
  std::map<size_t, ComPtr<ID3D12PipelineState>> pipeline_states_;

  // Multi-swap-chain support
  std::unordered_map<uint32_t, SwapChainD3D12*> swap_chains_by_render_buffer_id_;

  D3D_FEATURE_LEVEL feature_level_;

#if ULP_TESTING
  // Testing-only GPU frame timing: two timestamp queries per frame slot, resolved
  // into a readback buffer at frame end and read when the slot comes around again.
  // Declared after allocator_ so the readback allocation is released before it.
  void BeginFrameTiming();
  void EndFrameTiming();
  bool EnsureTimestampResources();

  GPUActivityCountersD3D12 counters_;
  ComPtr<ID3D12QueryHeap> timestamp_heap_;
  ComPtr<D3D12MA::Allocation> timestamp_readback_;
  UINT64 timestamp_frequency_ = 0;
  bool timestamp_slot_timed_[FrameCount] = {};
  bool timestamp_init_attempted_ = false;
  bool frame_timed_ = false;
#endif
};

}  // namespace ultralight::platform

#endif
