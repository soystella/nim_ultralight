#import <Platform/gpu/metal/GPUContextMetal.h>
#import <Platform/gpu/metal/GPUDriverMetal.h>
#include <Platform/gpu/metal/MetalDrawableTarget.h>
#include <Platform/gpu/metal/ShaderTypes.h>
#import <dispatch/dispatch.h>
// Include generated Metal shader headers
#include "shaders.h"
#include <memory>
#include <functional>
#include <chrono>
#include <mutex>
#include <Ultralight/platform/Platform.h>
#include <Ultralight/platform/Config.h>

namespace ultralight::platform {

// Boost's hash_combine formula (Boost Software License).
inline size_t hash_combine(size_t lhs, size_t rhs) {
#if defined(__x86_64__)
  lhs ^= rhs + 0x9e3779b97f4a7c15 + (lhs << 6) + (lhs >> 2);
#else
  lhs ^= rhs + 0x9e3779b9 + (lhs << 6) + (lhs >> 2);
#endif
  return lhs;
}

// Map platform-agnostic BlendFactor enum to Metal blend constants
static MTLBlendFactor MapBlendFactor(uint8_t factor) {
  switch (static_cast<BlendFactor>(factor)) {
  case BlendFactor::Zero:             return MTLBlendFactorZero;
  case BlendFactor::One:              return MTLBlendFactorOne;
  case BlendFactor::SrcColor:         return MTLBlendFactorSourceColor;
  case BlendFactor::InvSrcColor:      return MTLBlendFactorOneMinusSourceColor;
  case BlendFactor::SrcAlpha:         return MTLBlendFactorSourceAlpha;
  case BlendFactor::InvSrcAlpha:      return MTLBlendFactorOneMinusSourceAlpha;
  case BlendFactor::DestColor:        return MTLBlendFactorDestinationColor;
  case BlendFactor::InvDestColor:     return MTLBlendFactorOneMinusDestinationColor;
  case BlendFactor::DestAlpha:        return MTLBlendFactorDestinationAlpha;
  case BlendFactor::InvDestAlpha:     return MTLBlendFactorOneMinusDestinationAlpha;
  case BlendFactor::SrcAlphaSaturate: return MTLBlendFactorSourceAlphaSaturated;
  default:                            return MTLBlendFactorOne;
  }
}

// Map platform-agnostic BlendEquation enum to Metal blend operation
static MTLBlendOperation MapBlendEquation(uint8_t equation) {
  switch (static_cast<BlendEquation>(equation)) {
  case BlendEquation::Add:         return MTLBlendOperationAdd;
  case BlendEquation::Subtract:    return MTLBlendOperationSubtract;
  case BlendEquation::RevSubtract: return MTLBlendOperationReverseSubtract;
  case BlendEquation::Min:         return MTLBlendOperationMin;
  case BlendEquation::Max:         return MTLBlendOperationMax;
  default:                         return MTLBlendOperationAdd;
  }
}

RenderState::RenderState()
    : shader_type(ShaderType::Fill)
    , blend_enabled(true)
    , blend_src_factor((uint8_t)BlendFactor::One)
    , blend_dst_factor((uint8_t)BlendFactor::InvSrcAlpha)
    , blend_equation((uint8_t)BlendEquation::Add)
    , pixel_format(MTLPixelFormatBGRA8Unorm)
    , sample_count(1) {}

size_t RenderState::Hash() {
  size_t result = std::hash<size_t>{}((size_t)shader_type);
  result = hash_combine(result, std::hash<size_t>{}((size_t)blend_enabled));
  result = hash_combine(result, std::hash<uint8_t>{}(blend_src_factor));
  result = hash_combine(result, std::hash<uint8_t>{}(blend_dst_factor));
  result = hash_combine(result, std::hash<uint8_t>{}(blend_equation));
  result = hash_combine(result, std::hash<size_t>{}((size_t)pixel_format));
  result = hash_combine(result, std::hash<size_t>{}((size_t)sample_count));
  return result;
}

// Recycled CPU-to-GPU staging buffers. Uploads previously allocated a fresh
// MTLBuffer each, which a command buffer retains until completion; under a
// video stream (two plane uploads per frame) or a seek scrub (a burst of
// decoded frames) the driver-side allocations outran their release by
// gigabytes and the kernel time spent mapping and zeroing them starved the
// main thread's timers. Size classes keep reuse high across the varying
// dirty-rect heights; the byte cap keeps a burst from hoarding memory.
struct GPUContextMetal::StagingPool {
  static constexpr NSUInteger kSizeClass = 64 * 1024;
  static constexpr NSUInteger kMaxFreeBytes = 64 * 1024 * 1024;

  std::mutex mutex;
  std::vector<id<MTLBuffer>> free_buffers;
  NSUInteger free_bytes = 0;
#if ULP_TESTING
  // Kept on the pool rather than the context: Recycle runs from completion
  // handlers that can outlive the context.
  std::atomic<uint64_t> reused{0};
  std::atomic<uint64_t> allocated{0};
  std::atomic<uint64_t> discarded{0};
#endif

  id<MTLBuffer> Acquire(id<MTLDevice> device, NSUInteger length, MTLResourceOptions options) {
    const NSUInteger wanted = ((length + kSizeClass - 1) / kSizeClass) * kSizeClass;
    {
      std::lock_guard<std::mutex> lock(mutex);
      // Best fit: the smallest free buffer that holds the request, as long
      // as it is not so large that a small upload pins a big buffer.
      size_t best = free_buffers.size();
      for (size_t i = 0; i < free_buffers.size(); ++i) {
        NSUInteger len = free_buffers[i].length;
        if (len < wanted || len > wanted * 2)
          continue;
        if (best == free_buffers.size() || len < free_buffers[best].length)
          best = i;
      }
      if (best != free_buffers.size()) {
        id<MTLBuffer> buffer = free_buffers[best];
        free_buffers[best] = free_buffers.back();
        free_buffers.pop_back();
        free_bytes -= buffer.length;
#if ULP_TESTING
        reused.fetch_add(1, std::memory_order_relaxed);
#endif
        return buffer;
      }
    }
#if ULP_TESTING
    allocated.fetch_add(1, std::memory_order_relaxed);
#endif
    return [device newBufferWithLength:wanted options:options];
  }

  // Called from a command buffer's completion handler (Metal's completion
  // queue), hence the mutex.
  void Recycle(std::vector<id<MTLBuffer>>& buffers) {
    std::lock_guard<std::mutex> lock(mutex);
    for (id<MTLBuffer> buffer : buffers) {
      if (free_bytes + buffer.length > kMaxFreeBytes) {
#if ULP_TESTING
        discarded.fetch_add(1, std::memory_order_relaxed);
#endif
        continue;
      }
      free_buffers.push_back(buffer);
      free_bytes += buffer.length;
    }
    buffers.clear();
  }

  NSUInteger FreeBytes() {
    std::lock_guard<std::mutex> lock(mutex);
    return free_bytes;
  }
};

GPUContextMetal::GPUContextMetal(id<MTLDevice> device, bool enable_msaa) {
  device_ = device;
  staging_pool_ = std::make_shared<StagingPool>();
#if ULP_TESTING
  counters_ = std::make_shared<GPUActivityCounters>();
#endif
  msaa_enabled_ = enable_msaa;
  msaa_enabled_ = false; // Disable MSAA for now, it's causing issues with Metal on macOS

  // Shared storage does not exist on discrete GPUs; managed is the
  // CPU-visible mode there (every CPU write then needs DidModifyIfManaged).
  buffer_storage_options_ = device_.hasUnifiedMemory ? MTLResourceStorageModeShared
                                                     : MTLResourceStorageModeManaged;

  // Only allow FrameCount - 1 number of frames in-flight-- testing on MacBook Pros older than 2016 shows corruption
  // if we use semaphore == FrameCount.
  fence_ = dispatch_semaphore_create(FrameCount - 1);

  // Create the command queue
  command_queue_ = [device_ newCommandQueue];
  
  // Create a default sampler state for texture sampling
  MTLSamplerDescriptor *samplerDescriptor = [[MTLSamplerDescriptor alloc] init];
  samplerDescriptor.minFilter = MTLSamplerMinMagFilterLinear;
  samplerDescriptor.magFilter = MTLSamplerMinMagFilterLinear;
  samplerDescriptor.mipFilter = MTLSamplerMipFilterNotMipmapped;
  samplerDescriptor.sAddressMode = MTLSamplerAddressModeClampToEdge;
  samplerDescriptor.tAddressMode = MTLSamplerAddressModeClampToEdge;
  samplerDescriptor.rAddressMode = MTLSamplerAddressModeClampToEdge;
  sampler_state_ = [device_ newSamplerStateWithDescriptor:samplerDescriptor];
  
  MTLCaptureManager *sharedCaptureManager = [MTLCaptureManager sharedCaptureManager];
  id<MTLCaptureScope> myCaptureScope = [sharedCaptureManager newCaptureScopeWithDevice:device_];
  myCaptureScope.label = @"Draw Ultralight Frame";
  sharedCaptureManager.defaultCaptureScope = myCaptureScope;
  
  driver_.reset(new GPUDriverMetal(this));
}
    
GPUContextMetal::~GPUContextMetal() {
  // Drain: re-acquire every permit so both in-flight frames' completed
  // handlers have run, then restore the semaphore to its creation value
  // before ARC releases it (libdispatch traps when a semaphore deallocates
  // below its initial value).
  if (fence_) {
    for (NSUInteger i = 0; i < FrameCount - 1; ++i)
      dispatch_semaphore_wait(fence_, DISPATCH_TIME_FOREVER);
    for (NSUInteger i = 0; i < FrameCount - 1; ++i)
      dispatch_semaphore_signal(fence_);
  }
}

void GPUContextMetal::BeginDrawing() {
  // A re-entrant paint (a window listener painting another window from a
  // paint callback) would commit the open frame's command buffer below
  // without its completion handler and leak a frame permit; refuse it.
  if (frame_open_) {
    driver_->LogErrorOnce(
        "GPUContextMetal::BeginDrawing: re-entrant frame, dropping the nested begin.");
    ++refused_begins_;
    return;
  }

  // We may have uncommitted command buffers from UpdateTextureResource calls when synchronizing
  // textures. Commit them now (queue order runs them before this frame's draws) before creating
  // the new frame command buffer below.
  CommitCommandBuffer();

  // Wait to ensure only `FrameCount` number of frames are getting processed
  // by any stage in the Metal pipeline (CPU, GPU, Metal, Drivers, etc.).
#if ULP_TESTING
  const auto wait_began = std::chrono::steady_clock::now();
#endif
  dispatch_semaphore_wait(fence_, DISPATCH_TIME_FOREVER);
#if ULP_TESTING
  UL_GPU_COUNT_ADD(this, frame_permit_wait_us,
      std::chrono::duration_cast<std::chrono::microseconds>(
          std::chrono::steady_clock::now() - wait_began).count());
  UL_GPU_COUNT(this, frames);
#endif
  frame_open_ = true;

  MTLCaptureManager *sharedCaptureManager = [MTLCaptureManager sharedCaptureManager];

  [sharedCaptureManager.defaultCaptureScope beginScope];

  // Create a new command buffer for each render pass to the current drawable
  command_buffer_ = [command_queue_ commandBuffer];
  command_buffer_.label = @"UltralightCommandBuffer";
}

void GPUContextMetal::EndDrawing() {
  // A nested paint whose BeginDrawing was refused still calls EndDrawing:
  // pair it here and keep the outer frame open, or the nested end would
  // commit the outer frame's command buffer and add a second completion
  // handler (one semaphore wait, two signals; the frames-in-flight bound the
  // geometry ring depends on erodes with each occurrence).
  if (refused_begins_ > 0) {
    --refused_begins_;
    return;
  }

  frame_open_ = false;

  if (!command_buffer_)
    return;

  driver_->EndDrawing();

  // Add a completion handler that signals `fence_` when Metal and the GPU have fully
  // finished processing the commands that were encoded for this frame.
  // This completion indicates that the dynamic buffers that were written-to in this frame, are no
  // longer needed by Metal and the GPU; therefore, the CPU can overwrite the buffer contents
  // without corrupting any rendering operations. Nothing blocks on completion, so this handler
  // is also the only place a GPU fault surfaces.
  __block dispatch_semaphore_t block_semaphore = fence_;
  GPUDriverMetal* driver = driver_.get();
  [command_buffer_ addCompletedHandler:^(id<MTLCommandBuffer> buffer) {
    if (buffer.status == MTLCommandBufferStatusError)
      driver->LogErrorOnce(
          "GPUContextMetal: a frame command buffer completed with an error (GPU fault); that "
          "frame's output was dropped.");
    dispatch_semaphore_signal(block_semaphore);
  }];

  CommitCommandBuffer();

  MTLCaptureManager *sharedCaptureManager = [MTLCaptureManager sharedCaptureManager];
  [sharedCaptureManager.defaultCaptureScope endScope];
}

void GPUContextMetal::AddWindow(MetalDrawableTarget* window) {
  windows_by_render_buffer_id_[window->render_buffer_id()] = window;
}

void GPUContextMetal::RemoveWindow(MetalDrawableTarget* window) {
  auto i = windows_by_render_buffer_id_.find(window->render_buffer_id());
  if (i != windows_by_render_buffer_id_.end())
    windows_by_render_buffer_id_.erase(i);
}

MetalDrawableTarget* GPUContextMetal::GetWindowByRenderBufferId(uint32_t render_buffer_id) {
  auto i = windows_by_render_buffer_id_.find(render_buffer_id);
  if (i != windows_by_render_buffer_id_.end())
    return i->second;

  return nullptr;
}

void GPUContextMetal::GetSwapChainStats(uint64_t& bytes, uint32_t& count) {
  bytes = 0;
  count = 0;
  for (auto& i : windows_by_render_buffer_id_) {
    MetalDrawableTarget* window = i.second;
    // BGRA8 drawables; the layer pools up to its maximumDrawableCount of
    // them, so this is the steady-state ceiling per window.
    bytes += (uint64_t)window->device_width() * window->device_height() * 4
        * window->drawable_pool_size();
    ++count;
  }
}

void GPUContextMetal::LoadShaders() {
  if (!shader_libraries_.empty())
    return;

  NSError* error = nil;

  // Load FillPath shader (uses vertex_path and fill_path)
  dispatch_data_t vertex_path_data = dispatch_data_create(vertex_path_vs_data, vertex_path_vs_size, NULL, nil);
  dispatch_data_t fill_path_data = dispatch_data_create(fill_path_ps_data, fill_path_ps_size, NULL, nil);
  id<MTLLibrary> vertex_path_lib = [device_ newLibraryWithData:vertex_path_data error:&error];
  if (!vertex_path_lib) {
    NSLog(@"Failed to load vertex_path shader: %@", error);
  }
  id<MTLLibrary> fill_path_lib = [device_ newLibraryWithData:fill_path_data error:&error];
  if (!fill_path_lib) {
    NSLog(@"Failed to load fill_path shader: %@", error);
  }
  shader_libraries_[ShaderType::FillPath] = std::make_pair(vertex_path_lib, fill_path_lib);

  // Load Fill shader (uses vertex_quad and fill)
  dispatch_data_t vertex_quad_data = dispatch_data_create(vertex_quad_vs_data, vertex_quad_vs_size, NULL, nil);
  dispatch_data_t fill_data = dispatch_data_create(fill_ps_data, fill_ps_size, NULL, nil);
  id<MTLLibrary> vertex_quad_lib = [device_ newLibraryWithData:vertex_quad_data error:&error];
  if (!vertex_quad_lib) {
    NSLog(@"Failed to load vertex_quad shader: %@", error);
  }
  id<MTLLibrary> fill_lib = [device_ newLibraryWithData:fill_data error:&error];
  if (!fill_lib) {
    NSLog(@"Failed to load fill shader: %@", error);
  }
  shader_libraries_[ShaderType::Fill] = std::make_pair(vertex_quad_lib, fill_lib);

  // Load FilterBasic shader (uses vertex_quad and filter_basic)
  dispatch_data_t filter_basic_data = dispatch_data_create(filter_basic_ps_data, filter_basic_ps_size, NULL, nil);
  id<MTLLibrary> filter_basic_lib = [device_ newLibraryWithData:filter_basic_data error:&error];
  if (!filter_basic_lib) {
    NSLog(@"Failed to load filter_basic shader: %@", error);
  }
  shader_libraries_[ShaderType::FilterBasic] = std::make_pair(vertex_quad_lib, filter_basic_lib);

  // Load FilterBlur shader (uses vertex_quad and filter_blur)
  dispatch_data_t filter_blur_data = dispatch_data_create(filter_blur_ps_data, filter_blur_ps_size, NULL, nil);
  id<MTLLibrary> filter_blur_lib = [device_ newLibraryWithData:filter_blur_data error:&error];
  if (!filter_blur_lib) {
    NSLog(@"Failed to load filter_blur shader: %@", error);
  }
  shader_libraries_[ShaderType::FilterBlur] = std::make_pair(vertex_quad_lib, filter_blur_lib);

  // Load FilterDropShadow shader (uses vertex_quad and filter_dropshadow)
  dispatch_data_t filter_dropshadow_data = dispatch_data_create(filter_dropshadow_ps_data, filter_dropshadow_ps_size, NULL, nil);
  id<MTLLibrary> filter_dropshadow_lib = [device_ newLibraryWithData:filter_dropshadow_data error:&error];
  if (!filter_dropshadow_lib) {
    NSLog(@"Failed to load filter_dropshadow shader: %@", error);
  }
  shader_libraries_[ShaderType::FilterDropShadow] = std::make_pair(vertex_quad_lib, filter_dropshadow_lib);

  // Load FillPhoton shader (uses vertex_quad and fill_photon)
  dispatch_data_t fill_photon_data = dispatch_data_create(fill_photon_ps_data, fill_photon_ps_size, NULL, nil);
  id<MTLLibrary> fill_photon_lib = [device_ newLibraryWithData:fill_photon_data error:&error];
  if (!fill_photon_lib) {
    NSLog(@"Failed to load fill_photon shader: %@", error);
  }
  shader_libraries_[ShaderType::FillPhoton] = std::make_pair(vertex_quad_lib, fill_photon_lib);

  // Load FillPhotonGrid shader (uses vertex_photon_grid and fill_photon_grid)
  dispatch_data_t vertex_photon_grid_data = dispatch_data_create(vertex_photon_grid_vs_data, vertex_photon_grid_vs_size, NULL, nil);
  id<MTLLibrary> vertex_photon_grid_lib = [device_ newLibraryWithData:vertex_photon_grid_data error:&error];
  if (!vertex_photon_grid_lib) {
    NSLog(@"Failed to load vertex_photon_grid shader: %@", error);
  }
  dispatch_data_t fill_photon_grid_data = dispatch_data_create(fill_photon_grid_ps_data, fill_photon_grid_ps_size, NULL, nil);
  id<MTLLibrary> fill_photon_grid_lib = [device_ newLibraryWithData:fill_photon_grid_data error:&error];
  if (!fill_photon_grid_lib) {
    NSLog(@"Failed to load fill_photon_grid shader: %@", error);
  }
  shader_libraries_[ShaderType::FillPhotonGrid] = std::make_pair(vertex_photon_grid_lib, fill_photon_grid_lib);

  // Load Clear shaders
  dispatch_data_t clear_vertex_data = dispatch_data_create(clear_vertex_vs_data, clear_vertex_vs_size, NULL, nil);
  clear_vertex_library_ = [device_ newLibraryWithData:clear_vertex_data error:&error];
  if (!clear_vertex_library_) {
    NSLog(@"Failed to load clear vertex shader: %@", error);
  }
  
  dispatch_data_t clear_fragment_data = dispatch_data_create(clear_fragment_ps_data, clear_fragment_ps_size, NULL, nil);
  clear_fragment_library_ = [device_ newLibraryWithData:clear_fragment_data error:&error];
  if (!clear_fragment_library_) {
    NSLog(@"Failed to load clear fragment shader: %@", error);
  }
}
    
id<MTLRenderPipelineState> GPUContextMetal::render_pipeline_state() {
  LoadShaders();
  
  size_t hash = render_state_.Hash();
  
  auto i = render_pipeline_states_.find(hash);
  if (i != render_pipeline_states_.end())
    return i->second;
  
  // RenderPipelineState hasn't yet been created for this RenderState permutation. Create it now.
  
  auto shader_iter = shader_libraries_.find(render_state_.shader_type);
  if (shader_iter == shader_libraries_.end()) {
    // Degrade instead of aborting: the caller drops the draw on nil (the
    // failure behavior GetClearPipelineState documents).
    driver_->LogErrorOnce(
        "GPUContextMetal::render_pipeline_state: shader type not loaded, dropping draws.");
    return nil;
  }
  
  id<MTLLibrary> vertex_library = shader_iter->second.first;
  id<MTLLibrary> fragment_library = shader_iter->second.second;
  
  MTLRenderPipelineDescriptor *pipelineStateDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
  pipelineStateDescriptor.label = @"Ultralight RenderPipelineState";
  pipelineStateDescriptor.vertexFunction = [vertex_library newFunctionWithName:@"main0"];
  pipelineStateDescriptor.fragmentFunction = [fragment_library newFunctionWithName:@"main0"];
  
  // Create vertex descriptor based on shader type
  MTLVertexDescriptor *vertexDescriptor = [[MTLVertexDescriptor alloc] init];
  
  if (render_state_.shader_type == ShaderType::FillPath) {
    // Simple vertex format: float2 pos, uchar4 color, float2 obj
    vertexDescriptor.attributes[0].format = MTLVertexFormatFloat2;
    vertexDescriptor.attributes[0].offset = 0;
    vertexDescriptor.attributes[0].bufferIndex = 1;

    // The vertex buffer has 4 bytes (RGBA as unsigned chars) and shader expects float4
    // We use UChar4Normalized to automatically normalize 0-255 to 0.0-1.0
    vertexDescriptor.attributes[1].format = MTLVertexFormatUChar4Normalized;
    vertexDescriptor.attributes[1].offset = 8;
    vertexDescriptor.attributes[1].bufferIndex = 1;

    vertexDescriptor.attributes[2].format = MTLVertexFormatFloat2;
    vertexDescriptor.attributes[2].offset = 12;
    vertexDescriptor.attributes[2].bufferIndex = 1;

    vertexDescriptor.layouts[1].stride = 20; // 8 + 4 + 8 = 20 bytes
    vertexDescriptor.layouts[1].stepRate = 1;
    vertexDescriptor.layouts[1].stepFunction = MTLVertexStepFunctionPerVertex;
  } else if (render_state_.shader_type == ShaderType::FillPhotonGrid) {
    // Instance vertex format: float2 pos, uint header_addr, uint path_slot
    vertexDescriptor.attributes[0].format = MTLVertexFormatFloat2;
    vertexDescriptor.attributes[0].offset = 0;
    vertexDescriptor.attributes[0].bufferIndex = 1;

    vertexDescriptor.attributes[1].format = MTLVertexFormatUInt;
    vertexDescriptor.attributes[1].offset = 8;
    vertexDescriptor.attributes[1].bufferIndex = 1;

    vertexDescriptor.attributes[2].format = MTLVertexFormatUInt;
    vertexDescriptor.attributes[2].offset = 12;
    vertexDescriptor.attributes[2].bufferIndex = 1;

    vertexDescriptor.layouts[1].stride = 16; // 8 + 4 + 4 = 16 bytes
    vertexDescriptor.layouts[1].stepRate = 1;
    vertexDescriptor.layouts[1].stepFunction = MTLVertexStepFunctionPerVertex;
  } else {
    // Complex vertex format: float2 pos, uchar4 color, float2 tex, float2 obj, float4[7] data
    vertexDescriptor.attributes[0].format = MTLVertexFormatFloat2;
    vertexDescriptor.attributes[0].offset = 0;
    vertexDescriptor.attributes[0].bufferIndex = 1;
    
    vertexDescriptor.attributes[1].format = MTLVertexFormatUChar4Normalized;
    vertexDescriptor.attributes[1].offset = 8;
    vertexDescriptor.attributes[1].bufferIndex = 1;
    
    vertexDescriptor.attributes[2].format = MTLVertexFormatFloat2;
    vertexDescriptor.attributes[2].offset = 12;
    vertexDescriptor.attributes[2].bufferIndex = 1;
    
    vertexDescriptor.attributes[3].format = MTLVertexFormatFloat2;
    vertexDescriptor.attributes[3].offset = 20;
    vertexDescriptor.attributes[3].bufferIndex = 1;
    
    // Data0-Data6 (7 float4 attributes)
    for (int i = 0; i < 7; i++) {
      vertexDescriptor.attributes[4 + i].format = MTLVertexFormatFloat4;
      vertexDescriptor.attributes[4 + i].offset = 28 + (i * 16);
      vertexDescriptor.attributes[4 + i].bufferIndex = 1;
    }
    
    vertexDescriptor.layouts[1].stride = 140; // 8 + 4 + 8 + 8 + (7 * 16) = 140 bytes
    vertexDescriptor.layouts[1].stepRate = 1;
    vertexDescriptor.layouts[1].stepFunction = MTLVertexStepFunctionPerVertex;
  }
  
  pipelineStateDescriptor.vertexDescriptor = vertexDescriptor;
  pipelineStateDescriptor.sampleCount = render_state_.sample_count;
  pipelineStateDescriptor.colorAttachments[0].pixelFormat = render_state_.pixel_format;
  
  if (render_state_.blend_enabled) {
    MTLBlendFactor src = MapBlendFactor(render_state_.blend_src_factor);
    MTLBlendFactor dst = MapBlendFactor(render_state_.blend_dst_factor);
    MTLBlendOperation op = MapBlendEquation(render_state_.blend_equation);
    pipelineStateDescriptor.colorAttachments[0].blendingEnabled = YES;
    pipelineStateDescriptor.colorAttachments[0].sourceRGBBlendFactor = src;
    pipelineStateDescriptor.colorAttachments[0].destinationRGBBlendFactor = dst;
    pipelineStateDescriptor.colorAttachments[0].rgbBlendOperation = op;
    pipelineStateDescriptor.colorAttachments[0].sourceAlphaBlendFactor = src;
    pipelineStateDescriptor.colorAttachments[0].destinationAlphaBlendFactor = dst;
    pipelineStateDescriptor.colorAttachments[0].alphaBlendOperation = op;
    pipelineStateDescriptor.colorAttachments[0].writeMask = MTLColorWriteMaskAll;
  } else {
    pipelineStateDescriptor.colorAttachments[0].blendingEnabled = NO;
    pipelineStateDescriptor.colorAttachments[0].writeMask = MTLColorWriteMaskAll;
  }
  
  NSError *error = NULL;
  id<MTLRenderPipelineState> result = [device_ newRenderPipelineStateWithDescriptor:pipelineStateDescriptor
                                                                              error:&error];
  if (!result || error)
  {
    // Pipeline State creation could fail if we haven't properly set up our pipeline descriptor.
    //  If the Metal API validation is enabled, we can find out more information about what
    //  went wrong.  (Metal API validation is enabled by default when a debug build is run
    //  from Xcode)
    NSLog(@"Failed to create pipeline state, error %@", error);
    driver_->LogErrorOnce(
        "GPUContextMetal::render_pipeline_state: pipeline state creation failed, dropping draws.");
    return nil;
  }

  render_pipeline_states_[hash] = result;
  UL_GPU_COUNT(this, pipeline_states_created);
  return result;
}

id<MTLRenderPipelineState> GPUContextMetal::GetClearPipelineState(MTLPixelFormat format) {
  LoadShaders();
  
  // Check if we have already created a pipeline state for this format
  auto it = clear_pipeline_states_.find(format);
  if (it != clear_pipeline_states_.end()) {
    return it->second;
  }
  
  // Make sure clear shaders are loaded
  if (!clear_vertex_library_ || !clear_fragment_library_) {
    NSLog(@"Clear shaders not loaded!");
    return nil;
  }
  
  // Create pipeline state descriptor for clear operation
  MTLRenderPipelineDescriptor *pipelineDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
  pipelineDescriptor.label = @"Clear Pipeline";
  pipelineDescriptor.vertexFunction = [clear_vertex_library_ newFunctionWithName:@"main0"];
  pipelineDescriptor.fragmentFunction = [clear_fragment_library_ newFunctionWithName:@"main0"];
  
  // No vertex descriptor needed - we generate vertices in shader
  pipelineDescriptor.vertexDescriptor = nil;
  
  // Configure for the target pixel format
  pipelineDescriptor.colorAttachments[0].pixelFormat = format;
  
  // Disable blending - we want to replace pixels, not blend
  auto colorAttachment = pipelineDescriptor.colorAttachments[0];
  colorAttachment.blendingEnabled = NO;
  colorAttachment.writeMask = MTLColorWriteMaskAll;
  
  // Create the pipeline state
  NSError *error = nil;
  id<MTLRenderPipelineState> pipelineState = [device_ newRenderPipelineStateWithDescriptor:pipelineDescriptor error:&error];
  
  if (!pipelineState) {
    NSLog(@"Failed to create clear pipeline state: %@", error);
    return nil;
  }
  
  // Cache the pipeline state
  clear_pipeline_states_[format] = pipelineState;
  UL_GPU_COUNT(this, pipeline_states_created);
  return pipelineState;
}
    
id<MTLCommandBuffer> GPUContextMetal::command_buffer() {
  if (!command_buffer_) {
    command_buffer_ = [command_queue_ commandBuffer];
    command_buffer_.label = @"UltralightCommandBuffer";
  }
  
  return command_buffer_;
}

void GPUContextMetal::CommitCommandBuffer() {
  if (!command_buffer_)
    return;

  // Uploads leave their blit encoder open for coalescing; a command buffer
  // cannot commit with a live encoder.
  driver_->EndEncoders();
  AttachStagingRecycle(command_buffer_);
  AttachCompletionCount(command_buffer_);
  // Commit without waiting: frames overlap (the semaphore in BeginDrawing
  // bounds them), and command buffers on one queue run in commit order, so
  // later work always observes earlier work. Readback-class callers that
  // need completion use DrainPending() or their own command buffer + wait.
  [command_buffer_ commit];
  command_buffer_ = nullptr;
}

void GPUContextMetal::DrainPending() {
  if (!command_buffer_)
    return;

  driver_->EndEncoders();
  id<MTLCommandBuffer> buffer = command_buffer_;
  command_buffer_ = nullptr;
  AttachStagingRecycle(buffer);
  AttachCompletionCount(buffer);
  [buffer commit];
  [buffer waitUntilCompleted];
}

void GPUContextMetal::AttachCompletionCount(id<MTLCommandBuffer> buffer) {
#if ULP_TESTING
  UL_GPU_COUNT(this, command_buffers_committed);
  std::shared_ptr<GPUActivityCounters> counters = counters_;
  [buffer addCompletedHandler:^(id<MTLCommandBuffer>) {
    counters->command_buffers_completed.fetch_add(1, std::memory_order_relaxed);
  }];
#endif
}

#if ULP_TESTING
void GPUContextMetal::GetStagingPoolCounters(uint64_t& reused, uint64_t& allocated,
                                             uint64_t& discarded, uint64_t& free_bytes) {
  reused = staging_pool_->reused.load(std::memory_order_relaxed);
  allocated = staging_pool_->allocated.load(std::memory_order_relaxed);
  discarded = staging_pool_->discarded.load(std::memory_order_relaxed);
  free_bytes = staging_pool_->FreeBytes();
}
#endif

id<MTLBuffer> GPUContextMetal::AcquireStagingBuffer(NSUInteger length) {
  id<MTLBuffer> buffer = staging_pool_->Acquire(device_, length, buffer_storage_options_);
  if (buffer)
    staging_in_use_.push_back(buffer);
  return buffer;
}

void GPUContextMetal::AttachStagingRecycle(id<MTLCommandBuffer> buffer) {
  if (staging_in_use_.empty())
    return;
  auto used = std::make_shared<std::vector<id<MTLBuffer>>>(std::move(staging_in_use_));
  staging_in_use_.clear();
  std::shared_ptr<StagingPool> pool = staging_pool_;
  [buffer addCompletedHandler:^(id<MTLCommandBuffer>) { pool->Recycle(*used); }];
}

void GPUContextMetal::SetBlendState(uint8_t src_factor, uint8_t dst_factor, uint8_t equation) {
  render_state_.blend_enabled = true;
  render_state_.blend_src_factor = src_factor;
  render_state_.blend_dst_factor = dst_factor;
  render_state_.blend_equation = equation;
}

void GPUContextMetal::DisableBlend() {
  render_state_.blend_enabled = false;
}

}  // namespace ultralight::platform
