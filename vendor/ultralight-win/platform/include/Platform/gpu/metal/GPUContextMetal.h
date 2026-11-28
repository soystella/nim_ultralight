#pragma once
#import <MetalKit/MetalKit.h>
#import <Ultralight/platform/GPUDriver.h>
#import <Ultralight/platform/Config.h>
#include <Platform/GPUDriver.h>
#include <atomic>
#include <memory>
#include <map>
#include <unordered_map>
#include <vector>

namespace ultralight::platform {

class GPUDriverMetal;
class MetalDrawableTarget;

///
/// Inform the GPU of a CPU write to a managed buffer (required before any GPU read, undefined
/// behavior otherwise). This is a no-op for shared buffers, so you can call it unconditionally
/// after every CPU write.
///
inline void DidModifyIfManaged(id<MTLBuffer> buffer, NSUInteger offset, NSUInteger length) {
  if (buffer && buffer.storageMode == MTLStorageModeManaged)
    [buffer didModifyRange:NSMakeRange(offset, length)];
}

///
/// The render state a pipeline state object is generated from.
///
struct RenderState {
  RenderState();

  size_t Hash();

  ShaderType shader_type;
  bool blend_enabled;
  uint8_t blend_src_factor;
  uint8_t blend_dst_factor;
  uint8_t blend_equation;
  MTLPixelFormat pixel_format;
  NSUInteger sample_count;
};

#if ULP_TESTING
///
/// Testing-only. Activity counters kept by the Metal driver.
///
/// The fields are relaxed atomics because the command-buffer completion handlers bump a few of
/// them from Metal's completion queue while the main thread encodes. No field is read to make a
/// decision, they are only copied out by GPUDriverMetal::GetDriverCounters().
///
struct GPUActivityCounters {
  std::atomic<uint64_t> frames{0};
  std::atomic<uint64_t> frame_permit_wait_us{0};
  std::atomic<uint64_t> command_buffers_committed{0};
  std::atomic<uint64_t> command_buffers_completed{0};
  std::atomic<uint64_t> render_passes{0};
  std::atomic<uint64_t> render_passes_window{0};
  std::atomic<uint64_t> render_passes_clear{0};
  std::atomic<uint64_t> blit_encoders{0};
  std::atomic<uint64_t> draws{0};
  std::atomic<uint64_t> draws_dropped{0};
  std::atomic<uint64_t> clears_requested{0};
  std::atomic<uint64_t> clears_folded{0};
  std::atomic<uint64_t> textures_created{0};
  std::atomic<uint64_t> textures_destroyed{0};
  std::atomic<uint64_t> render_targets_created{0};
  std::atomic<uint64_t> render_targets_destroyed{0};
  std::atomic<uint64_t> texture_uploads{0};
  std::atomic<uint64_t> texture_upload_bytes{0};
  std::atomic<uint64_t> texture_uploads_partial{0};
  std::atomic<uint64_t> staging_buffers_reused{0};
  std::atomic<uint64_t> staging_buffers_allocated{0};
  std::atomic<uint64_t> staging_buffers_discarded{0};
  std::atomic<uint64_t> geometry_created{0};
  std::atomic<uint64_t> geometry_destroyed{0};
  std::atomic<uint64_t> geometry_updates{0};
  std::atomic<uint64_t> geometry_upload_bytes{0};
  std::atomic<uint64_t> geometry_buffers_allocated{0};
  std::atomic<uint64_t> drawables_acquired{0};
  std::atomic<uint64_t> drawables_missed{0};
  std::atomic<uint64_t> frames_presented{0};
  std::atomic<uint64_t> presented_frame_copies{0};
  std::atomic<uint64_t> presented_frame_textures_created{0};
  std::atomic<uint64_t> pipeline_states_created{0};
  std::atomic<uint64_t> readbacks{0};
};
#define UL_GPU_COUNT_ADD(ctx, field, n) \
  (ctx)->counters().field.fetch_add((n), std::memory_order_relaxed)
#else
#define UL_GPU_COUNT_ADD(ctx, field, n) ((void)0)
#endif
#define UL_GPU_COUNT(ctx, field) UL_GPU_COUNT_ADD(ctx, field, 1)

///
/// Metal GPU context (the device, command queue, per-frame command buffer, pipeline-state cache,
/// and staging-buffer pool used by GPUDriverMetal).
///
class GPUContextMetal {
 public:
  GPUContextMetal(id<MTLDevice> device, bool enable_msaa);

  virtual ~GPUContextMetal();

  virtual GPUDriver* driver() const { return (GPUDriver*)driver_.get(); }
  
  virtual ultralight::FaceWinding face_winding() const {
    return ultralight::FaceWinding::CounterClockwise;
  }
  
  virtual void BeginDrawing();
  
  virtual void EndDrawing();
  
  ///
  /// Register a drawable target so its render buffer id can be bound.
  ///
  virtual void AddWindow(MetalDrawableTarget* window);

  ///
  /// Unregister a drawable target.
  ///
  virtual void RemoveWindow(MetalDrawableTarget* window);

  ///
  /// Look up a registered drawable target by its render buffer id (null if none).
  ///
  virtual MetalDrawableTarget* GetWindowByRenderBufferId(uint32_t render_buffer_id);

  ///
  /// Get the estimated bytes held by window drawables (each window's backbuffer bytes times its
  /// layer's drawable pool) and the window count.
  ///
  void GetSwapChainStats(uint64_t& bytes, uint32_t& count);

  virtual bool msaa_enabled() const { return msaa_enabled_; }
  
  virtual void set_shader_type(ShaderType type) { render_state_.shader_type = type; }
  virtual ShaderType shader_type() const { return render_state_.shader_type; }

  void SetBlendState(uint8_t src_factor, uint8_t dst_factor, uint8_t equation);
  void DisableBlend();
  
  virtual void set_pixel_format(MTLPixelFormat format) { render_state_.pixel_format = format; }
  virtual MTLPixelFormat pixel_format() { return render_state_.pixel_format; }
  
  virtual void set_sample_count(NSUInteger count) { render_state_.sample_count = count; }
  virtual NSUInteger sample_count() { return render_state_.sample_count; }
  
  virtual id<MTLDevice> device() { return device_; }
  virtual id<MTLSamplerState> sampler_state() { return sampler_state_; }
  virtual id<MTLRenderPipelineState> render_pipeline_state();

  virtual id<MTLCommandBuffer> command_buffer();
  virtual void CommitCommandBuffer();
  virtual id<MTLCommandQueue> command_queue() { return command_queue_; }

  ///
  /// Commit any pending command buffer and block until it completes.
  ///
  /// This is for readback-class callers between paints, the frame path never waits.
  ///
  void DrainPending();

  ///
  /// Acquire a CPU-writable buffer for a copy encoded on the current command buffer.
  ///
  /// Buffers come from a pool and return to it when the command buffer that read them completes,
  /// so steady-state uploads allocate nothing. Write the contents, call DidModifyIfManaged() on the
  /// written range, and encode the copy before the next commit.
  ///
  /// @param  length  The minimum size of the buffer, in bytes.
  ///
  id<MTLBuffer> AcquireStagingBuffer(NSUInteger length);

  ///
  /// Get the storage options for CPU-written buffers (shared on unified-memory devices, managed
  /// elsewhere, since shared buffers don't exist on discrete GPUs). Pair every CPU write with
  /// DidModifyIfManaged().
  ///
  MTLResourceOptions buffer_storage_options() const { return buffer_storage_options_; }

  ///
  /// Whether or not a frame is open (between BeginDrawing() and EndDrawing()). Nothing may commit
  /// the frame command buffer mid-frame, and a re-entrant BeginDrawing() is refused.
  ///
  bool frame_open() const { return frame_open_; }

#if ULP_TESTING
  GPUActivityCounters& counters() { return *counters_; }

  ///
  /// Testing-only. Get the staging pool's own tallies for a counters snapshot.
  ///
  void GetStagingPoolCounters(uint64_t& reused, uint64_t& allocated, uint64_t& discarded,
                              uint64_t& free_bytes);
#endif

  ///
  /// Get the pipeline state that clears a target of a certain pixel format (generated and cached
  /// on first use).
  ///
  virtual id<MTLRenderPipelineState> GetClearPipelineState(MTLPixelFormat format);

  static const NSUInteger FrameCount = 3;

protected:
  void LoadShaders();
  void AttachStagingRecycle(id<MTLCommandBuffer> buffer);
  void AttachCompletionCount(id<MTLCommandBuffer> buffer);

protected:
  struct StagingPool;

  dispatch_semaphore_t fence_;

  id<MTLDevice> device_;
  RenderState render_state_;
  std::map<size_t, id<MTLRenderPipelineState>> render_pipeline_states_;
  
  // Vertex and fragment shader libraries per shader type.
  std::map<ShaderType, std::pair<id<MTLLibrary>, id<MTLLibrary>>> shader_libraries_;
  
  // Clear pipeline state support
  id<MTLLibrary> clear_vertex_library_;
  id<MTLLibrary> clear_fragment_library_;
  std::map<MTLPixelFormat, id<MTLRenderPipelineState>> clear_pipeline_states_;
  
  id<MTLCommandQueue> command_queue_;
  id<MTLCommandBuffer> command_buffer_;
  id<MTLSamplerState> sampler_state_;
  std::unique_ptr<GPUDriverMetal> driver_;
  bool msaa_enabled_;
  MTLResourceOptions buffer_storage_options_ = MTLResourceStorageModeShared;
  bool frame_open_ = false;
  // Begins refused while a frame was open; pairs each refused BeginDrawing
  // with its matching EndDrawing so only the paint that opened the frame
  // closes it (the permit/handler arithmetic depends on that pairing).
  uint32_t refused_begins_ = 0;
  std::unordered_map<uint32_t, MetalDrawableTarget*> windows_by_render_buffer_id_;
  // Shared with the completion handlers that recycle buffers, so a handler
  // firing after the context is gone still has a pool to return to.
  std::shared_ptr<StagingPool> staging_pool_;
  // Staging buffers handed out since the last commit; they ride the next
  // committed command buffer's completion back into the pool.
  std::vector<id<MTLBuffer>> staging_in_use_;
#if ULP_TESTING
  // Shared with the command-buffer completion handlers, which may fire after
  // the context is gone (the same arrangement as the staging pool).
  std::shared_ptr<GPUActivityCounters> counters_;
#endif
};

}  // namespace ultralight::platform

