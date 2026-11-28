#import <Platform/gpu/metal/GPUDriverMetal.h>
#import <Platform/gpu/metal/GPUContextMetal.h>
#include <Platform/gpu/metal/MetalDrawableTarget.h>
#include <Platform/gpu/metal/ShaderTypes.h>
#include <Platform/Profiling.h>
#include <cstring>

namespace ultralight::platform {

// Estimated GPU bytes for one width x height surface of the given format,
// computed from block geometry (BCn-aware).
static uint64_t ComputeSurfaceBytes(uint32_t width, uint32_t height, BitmapFormat format)
{
    BitmapFormatInfo info = GetBitmapFormatInfo(format);
    uint64_t blocks_wide = (width + info.block_width - 1) / info.block_width;
    uint64_t blocks_high = (height + info.block_height - 1) / info.block_height;
    return blocks_wide * blocks_high * (uint64_t)info.block_bytes;
}

GPUDriverMetal::GPUDriverMetal(GPUContextMetal* context)
    : context_(context)
{
}

GPUDriverMetal::~GPUDriverMetal() {}

// Textures

void GPUDriverMetal::CreateTexture(uint32_t texture_id,
    RefPtr<Bitmap> bitmap, uint32_t flags)
{
    ProfiledZone;

    if (textures_.find(texture_id) != textures_.end()) {
        LogErrorOnce("GPUDriverMetal::CreateTexture: texture id already exists.");
        return;
    }

    bool is_render_target = (flags & kGPUTextureFlag_RenderTarget) != 0;
    MTLPixelFormat format;
    switch (bitmap->format()) {
        case BitmapFormat::BGRA8_UNORM_SRGB: format = MTLPixelFormatBGRA8Unorm; break;
        // A single-channel render target backs onto R8: A8Unorm is not
        // color-renderable, and the GPUDriver contract samples render-target
        // coverage from the red channel (no alpha swizzle). Sampled A8
        // textures keep the classic A8 mapping (coverage in alpha).
        case BitmapFormat::A8_UNORM:
            format = is_render_target ? MTLPixelFormatR8Unorm : MTLPixelFormatA8Unorm;
            break;
        case BitmapFormat::RG8_UNORM:        format = MTLPixelFormatRG8Unorm; break;
        // BCn maps to the plain (non-sRGB) Metal format, as BGRA8_UNORM_SRGB does:
        // the renderer blends the stored sRGB values as-is, and an sRGB format
        // would make the GPU convert them to linear on sampling.
        case BitmapFormat::BC1_UNORM:        format = MTLPixelFormatBC1_RGBA; break;
        case BitmapFormat::BC2_UNORM:        format = MTLPixelFormatBC2_RGBA; break;
        case BitmapFormat::BC3_UNORM:        format = MTLPixelFormatBC3_RGBA; break;
        case BitmapFormat::BC7_UNORM:        format = MTLPixelFormatBC7_RGBAUnorm; break;
        // Typed data-page formats: raw numeric texels read with texel loads
        // (never filtered, never mipmapped).
        case BitmapFormat::RGBA16F:          format = MTLPixelFormatRGBA16Float; break;
        case BitmapFormat::RGBA16UI:         format = MTLPixelFormatRGBA16Uint; break;
        case BitmapFormat::RGBA32F:          format = MTLPixelFormatRGBA32Float; break;
        default:
            LogErrorOnce("GPUDriverMetal::CreateTexture: unhandled bitmap format.");
            return;
    }

    MTLTextureDescriptor* textureDescriptor = [MTLTextureDescriptor
        texture2DDescriptorWithPixelFormat:format
                                     width:bitmap->width()
                                    height:bitmap->height()
                                 mipmapped:NO];
    TextureEntry texture_entry;
    texture_entry.is_render_target_ = is_render_target;
    texture_entry.bytes_ = ComputeSurfaceBytes(bitmap->width(), bitmap->height(), bitmap->format());

    if (is_render_target) {
        textureDescriptor.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;

        // No zero-fill upload here: needs_init_ makes the first bind of a
        // fresh render target load with MTLLoadActionClear (free on tile
        // memory), so initial contents are deterministically transparent
        // without staging a full-surface upload.
        if ((flags & kGPUTextureFlag_Antialiased) && context_->msaa_enabled()) {
            // 4 sample planes plus the single-sample resolve texture.
            texture_entry.bytes_ *= 5;
            textureDescriptor.sampleCount = 4;
            textureDescriptor.textureType = MTLTextureType2DMultisample;
            textureDescriptor.storageMode = MTLStorageModePrivate;
            texture_entry.texture_ = [context_->device() newTextureWithDescriptor:textureDescriptor];

            textureDescriptor.sampleCount = 1;
            textureDescriptor.textureType = MTLTextureType2D;
            texture_entry.resolve_texture_ = [context_->device() newTextureWithDescriptor:textureDescriptor];

            if (!texture_entry.texture_ || !texture_entry.resolve_texture_) {
                LogErrorOnce("GPUDriverMetal::CreateTexture: unable to create render target.");
                return;
            }
        } else {
            textureDescriptor.storageMode = MTLStorageModePrivate;
            textureDescriptor.sampleCount = 1;
            textureDescriptor.textureType = MTLTextureType2D;
            texture_entry.texture_ = [context_->device() newTextureWithDescriptor:textureDescriptor];

            if (!texture_entry.texture_) {
                LogErrorOnce("GPUDriverMetal::CreateTexture: unable to create render target.");
                return;
            }
        }
    } else {
        textureDescriptor.usage = MTLTextureUsageShaderRead;
        textureDescriptor.sampleCount = 1;
        textureDescriptor.textureType = MTLTextureType2D;
        textureDescriptor.storageMode = MTLStorageModePrivate;

        texture_entry.texture_ = [context_->device() newTextureWithDescriptor:textureDescriptor];

        if (!texture_entry.texture_) {
            LogErrorOnce("GPUDriverMetal::CreateTexture: unable to create texture.");
            return;
        }

        UpdateTextureResource(texture_entry.texture_, bitmap,
            IntRect { 0, 0, (int)bitmap->width(), (int)bitmap->height() });
    }

    textures_[texture_id] = texture_entry;
    if (is_render_target)
        UL_GPU_COUNT(context_, render_targets_created);
    else
        UL_GPU_COUNT(context_, textures_created);
}

void GPUDriverMetal::GetDeviceCaps(GPUDeviceCaps& caps)
{
    // BC support is per-device at runtime on Apple GPUs (Intel Macs always
    // support it); a single device property covers every BC family.
    if (@available(macOS 11.0, *)) {
        if (context_->device().supportsBCTextureCompression)
            caps.compressed_formats = kGPUCompressedFormat_BC1_BC3 | kGPUCompressedFormat_BC7;
    }

    // Metal has no device limit query; the GPU family implies the maximum 2D
    // texture dimension (16384 on every Mac2-family device, 8192 below it).
    caps.max_texture_dimension =
        [context_->device() supportsFamily:MTLGPUFamilyMac2] ? 16384 : 8192;

    if (context_->msaa_enabled())
        caps.supports_msaa = 1;
    // Matches the antialiased render-target sample count in CreateTexture.
    caps.max_msaa_samples = 4;
    // A bound render target loads its previous contents (MTLLoadActionLoad unless a
    // clear is pending), so redrawing part of a View target costs what the drawn area costs.
    caps.supports_partial_redraw = 1;
}

bool GPUDriverMetal::GetMemoryStats(GPUMemoryStats& stats)
{
    stats = GPUMemoryStats();

    for (auto& i : textures_) {
        auto& entry = i.second;
        if (entry.is_render_target_) {
            stats.render_target_bytes += entry.bytes_;
            ++stats.render_target_count;
        } else {
            stats.texture_bytes += entry.bytes_;
            ++stats.texture_count;
        }
    }

    for (auto& i : geometry_) {
        for (auto& slot : i.second.slots)
            stats.geometry_bytes += [slot.vertex_buffer length] + [slot.index_buffer length];
        ++stats.geometry_count;
    }

    context_->GetSwapChainStats(stats.swap_chain_bytes, stats.swap_chain_count);

    // Uniform data rides each frame's command buffer (set*Bytes), so there is
    // no transient allocation to report.
    stats.transient_bytes = 0;

    // Process-level figures come from the Metal device: currentAllocatedSize
    // is this device's allocation for the process, recommendedMaxWorkingSetSize
    // is the OS budget (also the closest adapter-memory figure on unified-
    // memory hardware).
    id<MTLDevice> device = context_->device();
    stats.process_usage_bytes = device.currentAllocatedSize;
    stats.process_budget_bytes = device.recommendedMaxWorkingSetSize;
    stats.adapter_video_memory_bytes = device.recommendedMaxWorkingSetSize;

    const char* device_name = device.name.UTF8String;
    if (device_name) {
        strncpy(stats.adapter_description, device_name, sizeof(stats.adapter_description) - 1);
        stats.adapter_description[sizeof(stats.adapter_description) - 1] = '\0';
    }

    return true;
}

#if ULP_TESTING
bool GPUDriverMetal::GetDriverCounters(GPUDriverCounters& counters)
{
    counters = GPUDriverCounters();
    const GPUActivityCounters& c = context_->counters();
    auto load = [](const std::atomic<uint64_t>& v) { return v.load(std::memory_order_relaxed); };

    counters.frames = load(c.frames);
    counters.frame_permit_wait_us = load(c.frame_permit_wait_us);
    counters.command_buffers_committed = load(c.command_buffers_committed);
    counters.command_buffers_completed = load(c.command_buffers_completed);
    counters.render_passes = load(c.render_passes);
    counters.render_passes_window = load(c.render_passes_window);
    counters.render_passes_clear = load(c.render_passes_clear);
    counters.blit_encoders = load(c.blit_encoders);
    counters.draws = load(c.draws);
    counters.draws_dropped = load(c.draws_dropped);
    counters.clears_requested = load(c.clears_requested);
    counters.clears_folded = load(c.clears_folded);
    counters.clears_pending = pending_clears_.size();
    counters.textures_created = load(c.textures_created);
    counters.textures_destroyed = load(c.textures_destroyed);
    counters.render_targets_created = load(c.render_targets_created);
    counters.render_targets_destroyed = load(c.render_targets_destroyed);
    counters.texture_uploads = load(c.texture_uploads);
    counters.texture_upload_bytes = load(c.texture_upload_bytes);
    counters.texture_uploads_partial = load(c.texture_uploads_partial);
    context_->GetStagingPoolCounters(counters.staging_buffers_reused,
        counters.staging_buffers_allocated, counters.staging_buffers_discarded,
        counters.staging_pool_free_bytes);
    counters.geometry_created = load(c.geometry_created);
    counters.geometry_destroyed = load(c.geometry_destroyed);
    counters.geometry_updates = load(c.geometry_updates);
    counters.geometry_upload_bytes = load(c.geometry_upload_bytes);
    counters.geometry_buffers_allocated = load(c.geometry_buffers_allocated);
    counters.drawables_acquired = load(c.drawables_acquired);
    counters.drawables_missed = load(c.drawables_missed);
    counters.frames_presented = load(c.frames_presented);
    counters.presented_frame_copies = load(c.presented_frame_copies);
    counters.presented_frame_textures_created = load(c.presented_frame_textures_created);
    counters.pipeline_states_created = load(c.pipeline_states_created);
    counters.readbacks = load(c.readbacks);
    return true;
}
#endif

void GPUDriverMetal::UpdateTexture(uint32_t texture_id,
    RefPtr<Bitmap> bitmap, const IntRect& dirty_rect)
{
    ProfiledZone;

    auto i = textures_.find(texture_id);
    if (i == textures_.end()) {
        LogErrorOnce("GPUDriverMetal::UpdateTexture: texture id doesn't exist.");
        return;
    }

    auto& texture_entry = i->second;
    auto& texture = texture_entry.texture_;

    if (!bitmap->IsEmpty()) {
        UpdateTextureResource(texture, bitmap, dirty_rect);
    }
}

void GPUDriverMetal::DestroyTexture(uint32_t texture_id)
{
    ProfiledZone;

    auto i = textures_.find(texture_id);
    if (i != textures_.end()) {
        if (i->second.is_render_target_)
            UL_GPU_COUNT(context_, render_targets_destroyed);
        else
            UL_GPU_COUNT(context_, textures_destroyed);
        textures_.erase(i);
    }
}

// Offscreen Rendering

void GPUDriverMetal::CreateRenderBuffer(uint32_t render_buffer_id,
    const RenderBuffer& buffer)
{
    ProfiledZone;

    if (render_buffer_id == 0) {
        LogErrorOnce(
            "GPUDriverMetal::CreateRenderBuffer: render buffer id 0 is reserved for the window backbuffer.");
        return;
    }

    if (render_buffers_.find(render_buffer_id) != render_buffers_.end()) {
        LogErrorOnce("GPUDriverMetal::CreateRenderBuffer: render buffer id already exists.");
        return;
    }

    render_buffers_[render_buffer_id] = buffer;
}

void GPUDriverMetal::DestroyRenderBuffer(uint32_t render_buffer_id)
{
    ProfiledZone;

    pending_clears_.erase(render_buffer_id);
    auto i = render_buffers_.find(render_buffer_id);
    if (i != render_buffers_.end()) {
        render_buffers_.erase(i);
    }
}

// Geometry

void GPUDriverMetal::CreateGeometry(uint32_t geometry_id,
    const VertexBuffer& vertices,
    const IndexBuffer& indices)
{
    ProfiledZone;

    if (geometry_.find(geometry_id) != geometry_.end()) {
        LogErrorOnce("GPUDriverMetal::CreateGeometry: geometry id already exists.");
        return;
    }

    static_assert(sizeof(ultralight::Vertex_2f_4ub_2f_2f_28f) == sizeof(Vertex), "must be equal");

    GeometryEntry geometry;
    geometry.vertex_capacity = vertices.size;
    geometry.index_capacity = indices.size;
    auto& slot = geometry.slots[0];
    slot.vertex_buffer = [context_->device() newBufferWithLength:vertices.size
                                                         options:context_->buffer_storage_options()];
    slot.index_buffer = [context_->device() newBufferWithLength:indices.size
                                                        options:context_->buffer_storage_options()];

    if (!slot.vertex_buffer || !slot.index_buffer) {
        LogErrorOnce("GPUDriverMetal::CreateGeometry: unable to allocate buffers.");
        return;
    }
    UL_GPU_COUNT_ADD(context_, geometry_buffers_allocated, 2);

    UpdateGeometryResource(geometry, vertices, indices);
    geometry_[geometry_id] = geometry;
    UL_GPU_COUNT(context_, geometry_created);
}

void GPUDriverMetal::UpdateGeometry(uint32_t geometry_id,
    const VertexBuffer& vertices,
    const IndexBuffer& indices)
{
    ProfiledZone;

    auto i = geometry_.find(geometry_id);
    if (i == geometry_.end()) {
        LogErrorOnce("GPUDriverMetal::UpdateGeometry: geometry id doesn't exist.");
        return;
    }

    GeometryEntry& geometry = i->second;

    UpdateGeometryResource(geometry, vertices, indices);
}

simd_float4 ToFloat4(const ultralight::vec4& v)
{
    return { v.x, v.y, v.z, v.w };
}

simd_float4x4 ToFloat4x4(const ultralight::Matrix4x4& m)
{
    simd_float4 X = { m.data[0], m.data[1], m.data[2], m.data[3] };
    simd_float4 Y = { m.data[4], m.data[5], m.data[6], m.data[7] };
    simd_float4 Z = { m.data[8], m.data[9], m.data[10], m.data[11] };
    simd_float4 W = { m.data[12], m.data[13], m.data[14], m.data[15] };
    return { X, Y, Z, W };
}

void GPUDriverMetal::DestroyGeometry(uint32_t geometry_id)
{
    ProfiledZone;

    auto i = geometry_.find(geometry_id);
    if (i != geometry_.end()) {
        geometry_.erase(i);
        UL_GPU_COUNT(context_, geometry_destroyed);
    }
}

// Inherited from GPUDriver:

void GPUDriverMetal::EndDrawing()
{
    EndEncoders();
}

void GPUDriverMetal::EndEncoders()
{
    if (render_encoder_) {
        [render_encoder_ endEncoding];
        render_encoder_ = nullptr;
    }
    if (blit_encoder_) {
        [blit_encoder_ endEncoding];
        blit_encoder_ = nullptr;
    }
}

void GPUDriverMetal::Flush()
{
    ProfiledZone;

    // The engine is re-targeting a render buffer whose texture pending draws
    // sampled (see CommandType::Flush). Ending the open encoders forces a
    // pass boundary, which is the synchronization point Metal's hazard
    // tracking orders tracked-resource access across; the next command
    // begins a fresh encoder.
    if (render_encoder_) {
        [render_encoder_ endEncoding];
        render_encoder_ = nullptr;
    }
    if (blit_encoder_) {
        [blit_encoder_ endEncoding];
        blit_encoder_ = nullptr;
    }
}

void GPUDriverMetal::BindTexture(uint8_t texture_unit,
    uint32_t texture_id)
{
    ProfiledZone;

    auto i = textures_.find(texture_id);
    if (i == textures_.end()) {
        LogErrorOnce("GPUDriverMetal::BindTexture: texture id doesn't exist.");
        return;
    }

    auto& texture = i->second;

    id<MTLTexture> tex;
    // In case this texture is a MSAA render target, make sure that we
    // select the resolve texture instead.
    if (texture.resolve_texture_)
        tex = texture.resolve_texture_;
    else
        tex = texture.texture_;

    if (render_encoder_) {
        [render_encoder_ setFragmentTexture:tex
                                    atIndex:texture_unit];
        [render_encoder_ setFragmentSamplerState:context_->sampler_state()
                                         atIndex:texture_unit];
        // Mirror the bind to the vertex stage: Metal argument tables are
        // per-stage and FillPhotonGrid's vertex shader reads the data pages
        // by texel load (no vertex sampler needed). Extra vertex-stage
        // texture slots are inert for shaders that read none.
        [render_encoder_ setVertexTexture:tex
                                  atIndex:texture_unit];
    }
}

void GPUDriverMetal::BindRenderBuffer(uint32_t render_buffer_id)
{
    ProfiledZone;

    if (render_encoder_ && render_encoder_render_buffer_id_ == render_buffer_id)
        return;

    id<MTLTexture> texture, resolveTexture;
    bool force_clear = false;
    uint32_t bound_texture_id = 0;

    // Id 0 is the legacy alias for the current window backbuffer: keep the
    // current pass.
    if (!render_buffer_id)
        return;

    auto i = render_buffers_.find(render_buffer_id);

    if (i != render_buffers_.end()) {
        auto renderBuffer = i->second;
        auto j = textures_.find(renderBuffer.texture_id);
        if (j == textures_.end()) {
            LogErrorOnce(
                "GPUDriverMetal::BindRenderBuffer: render buffer's texture id doesn't exist.");
            FailBind();
            return;
        }

        texture = j->second.texture_;
        resolveTexture = j->second.resolve_texture_;
        bound_texture_id = renderBuffer.texture_id;

        // First bind of a fresh render target clears it (CreateTexture no
        // longer zero-fills; the clear load action is what guarantees
        // deterministic transparent initial contents).
        if (j->second.needs_init_) {
            j->second.needs_init_ = false;
            force_clear = true;
        }
        if (pending_clears_.erase(render_buffer_id))
            force_clear = true;
        if (force_clear)
            UL_GPU_COUNT(context_, clears_folded);
        is_drawing_to_window_ = false;
    } else {
        // Check if this render buffer id actually belongs to a GPUContext instead.
        MetalDrawableTarget* window = context_->GetWindowByRenderBufferId(render_buffer_id);
        if (!window) {
            LogErrorOnce("GPUDriverMetal::BindRenderBuffer: render buffer id doesn't exist.");
            FailBind();
            return;
        }

        auto drawable = window->current_drawable();
        texture = drawable.texture;
        if (!texture) {
            // The window has no drawable this frame (acquisition failed or
            // the paint arm skipped it); drop draws targeting it.
            LogErrorOnce(
                "GPUDriverMetal::BindRenderBuffer: window has no drawable, dropping its draws.");
            FailBind();
            return;
        }
        force_clear = window->drawable_needs_clear();
        if (force_clear) {
            window->set_drawable_needs_clear(false);
            UL_GPU_COUNT(context_, clears_folded);
        }
        is_drawing_to_window_ = true;
    }

    if (render_encoder_) {
        [render_encoder_ endEncoding];
        render_encoder_ = nullptr;
    }
    if (blit_encoder_) {
        [blit_encoder_ endEncoding];
        blit_encoder_ = nullptr;
    }

    auto renderPassDescriptor = [MTLRenderPassDescriptor new];
    renderPassDescriptor.colorAttachments[0].loadAction = force_clear ? MTLLoadActionClear : MTLLoadActionLoad;
    renderPassDescriptor.colorAttachments[0].clearColor = MTLClearColorMake(0.0, 0.0, 0.0, 0.0);
    renderPassDescriptor.colorAttachments[0].storeAction = MTLStoreActionStore;
    renderPassDescriptor.colorAttachments[0].texture = texture;
    renderPassDescriptor.colorAttachments[0].level = 0;

    if (!is_drawing_to_window_ && context_->msaa_enabled()) {
        renderPassDescriptor.colorAttachments[0].storeAction = MTLStoreActionMultisampleResolve;
        renderPassDescriptor.colorAttachments[0].resolveTexture = resolveTexture;
    }

    render_encoder_ =
        [context_->command_buffer() renderCommandEncoderWithDescriptor:renderPassDescriptor];
    render_encoder_render_buffer_id_ = render_buffer_id;
    render_encoder_render_buffer_width_ = texture.width;
    render_encoder_render_buffer_height_ = texture.height;
    render_encoder_pixel_format_ = texture.pixelFormat;
    render_encoder_.label = @"BindRenderBuffer";
    bound_render_target_texture_id_ = bound_texture_id;
    UL_GPU_COUNT(context_, render_passes);
    if (is_drawing_to_window_)
        UL_GPU_COUNT(context_, render_passes_window);
}

void GPUDriverMetal::FailBind()
{
    // A failed bind must not leave the previous pass live: a subsequent draw
    // would encode into the wrong target. End the encoder and clear the bind
    // state so DrawGeometry drops the draw instead.
    if (render_encoder_) {
        [render_encoder_ endEncoding];
        render_encoder_ = nullptr;
    }
    render_encoder_render_buffer_id_ = 0;
    bound_render_target_texture_id_ = 0;
}

void GPUDriverMetal::ClearRenderBuffer(uint32_t render_buffer_id)
{
    ProfiledZone;

    if (!render_buffer_id)
        return;

    UL_GPU_COUNT(context_, clears_requested);

    // The clear lands on the target's next bind as the pass load action
    // instead of running its own pass (BindRenderBuffer consumes the
    // pending flag; a read of the target before that bind flushes it through
    // FlushPendingClearForTexture). A pass already open on this target ends
    // here so the re-bind starts the cleared pass after the draws encoded so
    // far.
    auto end_open_pass = [&]() {
        if (render_encoder_ && render_encoder_render_buffer_id_ == render_buffer_id) {
            [render_encoder_ endEncoding];
            render_encoder_ = nullptr;
            render_encoder_render_buffer_id_ = 0;
            bound_render_target_texture_id_ = 0;
        }
    };

    auto i = render_buffers_.find(render_buffer_id);
    if (i != render_buffers_.end()) {
        auto renderBuffer = i->second;
        if (textures_.find(renderBuffer.texture_id) == textures_.end()) {
            LogErrorOnce(
                "GPUDriverMetal::ClearRenderBuffer: render buffer's texture id doesn't exist.");
            return;
        }
        end_open_pass();
        pending_clears_[render_buffer_id] = renderBuffer.texture_id;
        return;
    }

    // Check if this render buffer id actually belongs to a GPUContext instead.
    MetalDrawableTarget* window = context_->GetWindowByRenderBufferId(render_buffer_id);
    if (!window) {
        LogErrorOnce("GPUDriverMetal::ClearRenderBuffer: render buffer id doesn't exist.");
        return;
    }
    end_open_pass();
    window->set_drawable_needs_clear(true);
}

void GPUDriverMetal::DrawGeometry(uint32_t geometry_id,
    uint32_t indices_count,
    uint32_t indices_offset,
    const GPUState& state)
{
    ProfiledZone;

    auto i = geometry_.find(geometry_id);
    if (i == geometry_.end()) {
        LogErrorOnce("GPUDriverMetal::DrawGeometry: geometry id doesn't exist.");
        UL_GPU_COUNT(context_, draws_dropped);
        return;
    }

    // A clear still pending on a texture this draw samples runs as its own
    // pass first. ClearTexture ends the live encoder, so it has to happen
    // before the target is bound: flushed from inside BindTexture, after the
    // bind, it would leave this draw with no encoder and drop it silently.
    for (uint32_t sampled : { state.texture_1_id, state.texture_2_id,
                              state.texture_3_id, state.texture_4_id }) {
        if (sampled)
            FlushPendingClearForTexture(sampled);
    }

    BindRenderBuffer(state.render_buffer_id);

    // Drop the draw if the bind did not take (unknown render buffer id, or a
    // failed pass setup left no live encoder): encoding into the previous
    // pass would draw to the wrong target.
    if (!render_encoder_
        || (state.render_buffer_id
            && render_encoder_render_buffer_id_ != state.render_buffer_id)) {
        UL_GPU_COUNT(context_, draws_dropped);
        return;
    }

    // Set the region of the drawable to which we'll draw.
    [render_encoder_ setViewport:(MTLViewport) { 0.0, 0.0, (float)state.viewport_width, (float)state.viewport_height, -1.0, 1.0 }];

    // The pipeline's color-attachment format must match the bound target
    // (single-channel A8 targets back onto R8, not BGRA).
    context_->set_pixel_format(render_encoder_pixel_format_);
    context_->set_shader_type((ShaderType)state.shader_type);

    if (state.enable_blend) {
        context_->SetBlendState(
            static_cast<uint8_t>(state.blend_src_factor),
            static_cast<uint8_t>(state.blend_dst_factor),
            static_cast<uint8_t>(state.blend_equation));
    } else {
        context_->DisableBlend();
    }

    if (!is_drawing_to_window_ && context_->msaa_enabled())
        context_->set_sample_count(4);
    else
        context_->set_sample_count(1);

    id<MTLRenderPipelineState> pipeline_state = context_->render_pipeline_state();
    if (!pipeline_state) {
        // Already warned by the context; drop the draw.
        UL_GPU_COUNT(context_, draws_dropped);
        return;
    }
    [render_encoder_ setRenderPipelineState:pipeline_state];

    // Never sample-bind the texture backing the bound render target:
    // sampling the live color attachment is a read-write hazard. The library
    // already zeroes such ids (a stale id can name the target after pooled
    // render-texture reuse), so this check is defense-in-depth, as in the
    // D3D backends.
    uint32_t rt_tex = bound_render_target_texture_id_;

    if (state.texture_1_id && state.texture_1_id != rt_tex)
        BindTexture(0, state.texture_1_id);

    if (state.texture_2_id && state.texture_2_id != rt_tex)
        BindTexture(1, state.texture_2_id);

    if (state.texture_3_id && state.texture_3_id != rt_tex)
        BindTexture(2, state.texture_3_id);

    if (state.texture_4_id && state.texture_4_id != rt_tex)
        BindTexture(3, state.texture_4_id);

    ApplyScissor(state);

    SetGPUState(state);

    auto& geometry = i->second;
    auto& slot = geometry.slots[geometry.cur_slot];
    if (!slot.vertex_buffer || !slot.index_buffer) {
        LogErrorOnce("GPUDriverMetal::DrawGeometry: geometry has no backing buffers.");
        UL_GPU_COUNT(context_, draws_dropped);
        return;
    }

    // Set vertex buffer for stage_in attribute data
    // This MUST be at the same index configured in the vertex descriptor (bufferIndex)
    [render_encoder_ setVertexBuffer:slot.vertex_buffer
                              offset:0
                             atIndex:1];

    [render_encoder_ drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                                indexCount:indices_count
                                 indexType:MTLIndexTypeUInt32
                               indexBuffer:slot.index_buffer
                         indexBufferOffset:indices_offset * sizeof(uint32_t)];

    // This slot now has a reader; the next update must advance off it.
    geometry.bound_since_write = true;
    UL_GPU_COUNT(context_, draws);
}

// Protected members:

void GPUDriverMetal::SetGPUState(const GPUState& state)
{
    ProfiledZone;

    Matrix model_view_projection = ApplyProjection(state.transform, state.viewport_width, state.viewport_height);

    Uniforms uniforms = {};
    uniforms.State = { 0.0f, (float)state.viewport_width, (float)state.viewport_height, 1.0f };
    uniforms.Transform = ToFloat4x4(model_view_projection.GetMatrix4x4());
    
    // Initialize integer values (for discrete parameters like fill types, blend modes)
    uniforms.Integer4[0] = { state.uniform_integer[0], state.uniform_integer[1], state.uniform_integer[2], state.uniform_integer[3] };
    uniforms.Integer4[1] = { state.uniform_integer[4], state.uniform_integer[5], state.uniform_integer[6], state.uniform_integer[7] };
    
    uniforms.Scalar4[0] = { state.uniform_scalar[0], state.uniform_scalar[1], state.uniform_scalar[2], state.uniform_scalar[3] };
    uniforms.Scalar4[1] = { state.uniform_scalar[4], state.uniform_scalar[5], state.uniform_scalar[6], state.uniform_scalar[7] };
    uniforms.Vector[0] = ToFloat4(state.uniform_vector[0]);
    uniforms.Vector[1] = ToFloat4(state.uniform_vector[1]);
    uniforms.Vector[2] = ToFloat4(state.uniform_vector[2]);
    uniforms.Vector[3] = ToFloat4(state.uniform_vector[3]);
    uniforms.Vector[4] = ToFloat4(state.uniform_vector[4]);
    uniforms.Vector[5] = ToFloat4(state.uniform_vector[5]);
    uniforms.Vector[6] = ToFloat4(state.uniform_vector[6]);
    uniforms.Vector[7] = ToFloat4(state.uniform_vector[7]);
    uniforms.ClipData = { (int)state.clip_size, 0, 0, 0 };
    for (size_t i = 0; i < (size_t)state.clip_size; i++)
        uniforms.Clip[i] = ToFloat4x4(state.clip[i]);
    
    // Per-draw data this small rides the command buffer itself: set*Bytes
    // copies it at encode time, so no buffer outlives the draw and no
    // storage-mode or frame-lifetime management applies.
    static_assert(sizeof(Uniforms) <= 4096, "set*Bytes requires data under 4 KB");
    [render_encoder_ setVertexBytes:&uniforms
                             length:sizeof(Uniforms)
                            atIndex:0];

    [render_encoder_ setFragmentBytes:&uniforms
                               length:sizeof(Uniforms)
                              atIndex:0];
}

Matrix GPUDriverMetal::ApplyProjection(const Matrix4x4& transform, float screen_width, float screen_height)
{
    Matrix transform_mat;
    transform_mat.Set(transform);

    Matrix result;
    result.SetOrthographicProjection(screen_width, screen_height, false);
    result.Transform(transform_mat);

    return result;
}

void GPUDriverMetal::ApplyScissor(const GPUState& state)
{
    MTLScissorRect rect;
    rect.x = 0;
    rect.y = 0;
    rect.width = render_encoder_render_buffer_width_;
    rect.height = render_encoder_render_buffer_height_;

    if (state.enable_scissor) {
        MTLScissorRect r;
        r.x = state.scissor_rect.left;
        r.y = state.scissor_rect.top;
        r.width = state.scissor_rect.width();
        r.height = state.scissor_rect.height();

        // We have to clamp our scissor rect to render buffer dimensions otherwise Metal validation fails.
        if (r.x < render_encoder_render_buffer_width_ && r.y < render_encoder_render_buffer_height_) {
            r.width = std::min(r.width, render_encoder_render_buffer_width_ - r.x);
            r.height = std::min(r.height, render_encoder_render_buffer_height_ - r.y);
            rect = r;
        }
    }

    [render_encoder_ setScissorRect:rect];
}

void GPUDriverMetal::UpdateTextureResource(id<MTLTexture> texture, RefPtr<Bitmap> bitmap,
    const IntRect& dirty_rect)
{
    ProfiledZone;

    const int width = (int)bitmap->width();
    const int height = (int)bitmap->height();
    const uint32_t bpp = bitmap->bpp();

    // Upload only the dirty region when the format and rect allow it. Fall
    // back to the whole surface for block-compressed bitmaps (bpp() == 0:
    // rect math is block-based, and those textures are write-once anyway)
    // or a rect outside the surface bounds (an out-of-bounds blit is a
    // Metal validation failure, so never trust the rect blindly).
    IntRect rect = dirty_rect;
    bool partial = bpp > 0 && rect.left >= 0 && rect.top >= 0 && rect.right <= width
        && rect.bottom <= height && rect.width() > 0 && rect.height() > 0
        && !(rect.left == 0 && rect.top == 0 && rect.right == width && rect.bottom == height);

    if (partial && bpp < 4) {
        // Keep the blit's source offset 4-byte aligned for sub-4-byte texel
        // formats by widening the rect to a 4-byte texel boundary.
        const int texels_per_word = 4 / (int)bpp;
        rect.left -= rect.left % texels_per_word;
        rect.right += (texels_per_word - rect.right % texels_per_word) % texels_per_word;
        if (rect.right > width)
            rect.right = width;
    }

    const NSUInteger row_bytes = bitmap->row_bytes();
    const char* pixels = (const char*)bitmap->LockPixels();

    // Stage the dirty rows whole (stride preserved); the blit's source
    // offset selects the rect's first texel within them.
    const char* upload_src = pixels;
    NSUInteger upload_length = bitmap->size();
    NSUInteger source_offset = 0;
    MTLSize upload_size = MTLSizeMake(bitmap->width(), bitmap->height(), 1);
    MTLOrigin upload_origin = MTLOriginMake(0, 0, 0);
    if (partial) {
        upload_src = pixels + (NSUInteger)rect.top * row_bytes;
        upload_length = (NSUInteger)rect.height() * row_bytes;
        source_offset = (NSUInteger)rect.left * bpp;
        upload_size = MTLSizeMake(rect.width(), rect.height(), 1);
        upload_origin = MTLOriginMake(rect.left, rect.top, 0);
    }

    id<MTLBuffer> uploadBuffer = context_->AcquireStagingBuffer(upload_length);
    if (uploadBuffer)
        memcpy([uploadBuffer contents], upload_src, upload_length);

    bitmap->UnlockPixels();

    if (!uploadBuffer) {
        LogErrorOnce("GPUDriverMetal::UpdateTextureResource: unable to allocate staging buffer.");
        return;
    }

    DidModifyIfManaged(uploadBuffer, 0, upload_length);
    UL_GPU_COUNT(context_, texture_uploads);
    UL_GPU_COUNT_ADD(context_, texture_upload_bytes, upload_length);
    if (partial)
        UL_GPU_COUNT(context_, texture_uploads_partial);

    if (render_encoder_) {
        [render_encoder_ endEncoding];
        render_encoder_ = nullptr;
    }

    if (!blit_encoder_) {
        blit_encoder_ = [context_->command_buffer() blitCommandEncoder];
        UL_GPU_COUNT(context_, blit_encoders);
    }

    [blit_encoder_ copyFromBuffer:uploadBuffer
                     sourceOffset:source_offset
                sourceBytesPerRow:row_bytes
              sourceBytesPerImage:upload_length
                       sourceSize:upload_size
                        toTexture:texture
                 destinationSlice:0
                 destinationLevel:0
                destinationOrigin:upload_origin];
    // The encoder stays open so consecutive uploads share one pass; the next
    // render encoder, Flush, or EndDrawing ends it.
}

void GPUDriverMetal::UpdateGeometryResource(GeometryEntry& geometry, const VertexBuffer& vertices,
    const IndexBuffer& indices)
{
    ProfiledZone;

    if (vertices.size > geometry.vertex_capacity || indices.size > geometry.index_capacity) {
        LogErrorOnce(
            "GPUDriverMetal::UpdateGeometryResource: update exceeds the allocated buffers.");
        return;
    }

    // Frames overlap, so a CPU write must never touch a slot an in-flight
    // frame reads. The advance rule guarantees it: a slot is rewritten in
    // place only while nothing has bound it since its last write, and an
    // advance lands on the slot written three bound-slots back, whose last
    // reader predates the two frame submissions in between (the frame
    // semaphore admits at most two incomplete frames). Updates can arrive
    // outside the paint cycle too (event-time layout resolves), which this
    // rule handles without caring who the caller is. The one pattern that
    // would corrupt is draw -> update -> draw of one geometry repeated
    // three times inside a single frame; no engine path updates a geometry
    // after drawing it in the same frame.
    if (geometry.bound_since_write) {
        uint32_t next_slot = (geometry.cur_slot + 1) % GPUContextMetal::FrameCount;
        auto& slot = geometry.slots[next_slot];
        if (!slot.vertex_buffer) {
            slot.vertex_buffer =
                [context_->device() newBufferWithLength:geometry.vertex_capacity
                                                options:context_->buffer_storage_options()];
            slot.index_buffer =
                [context_->device() newBufferWithLength:geometry.index_capacity
                                                options:context_->buffer_storage_options()];
            if (!slot.vertex_buffer || !slot.index_buffer) {
                // Keep the current slot (stale geometry beats a lost draw);
                // the next update retries the allocation.
                slot.vertex_buffer = nil;
                slot.index_buffer = nil;
                LogErrorOnce(
                    "GPUDriverMetal::UpdateGeometryResource: unable to allocate a geometry "
                    "slot; keeping the previous contents.");
                return;
            }
            UL_GPU_COUNT_ADD(context_, geometry_buffers_allocated, 2);
        }
        geometry.cur_slot = next_slot;
        geometry.bound_since_write = false;
    }

    auto& slot = geometry.slots[geometry.cur_slot];
    memcpy([slot.vertex_buffer contents], vertices.data, vertices.size);
    memcpy([slot.index_buffer contents], indices.data, indices.size);
    DidModifyIfManaged(slot.vertex_buffer, 0, vertices.size);
    DidModifyIfManaged(slot.index_buffer, 0, indices.size);
    UL_GPU_COUNT(context_, geometry_updates);
    UL_GPU_COUNT_ADD(context_, geometry_upload_bytes, (uint64_t)vertices.size + indices.size);
}

void GPUDriverMetal::FlushPendingClearForTexture(uint32_t texture_id)
{
    if (pending_clears_.empty())
        return;
    for (auto it = pending_clears_.begin(); it != pending_clears_.end(); ++it) {
        if (it->second != texture_id)
            continue;
        uint32_t render_buffer_id = it->first;
        pending_clears_.erase(it);
        auto j = textures_.find(texture_id);
        if (j == textures_.end())
            return;
        // A sampled target may still be the bound pass's target only through
        // the self-bind hazard the engine guards against; ClearTexture ends
        // any open pass, and the caller's draw re-binds its own target.
        if (render_encoder_ && render_encoder_render_buffer_id_ == render_buffer_id) {
            render_encoder_render_buffer_id_ = 0;
            bound_render_target_texture_id_ = 0;
        }
        j->second.needs_init_ = false;
        ClearTexture(j->second.texture_, MTLClearColorMake(0.0, 0.0, 0.0, 0.0),
            context_->msaa_enabled() ? j->second.resolve_texture_ : nil);
        return;
    }
}

void GPUDriverMetal::ClearDrawableForPresent(id<MTLTexture> texture) {
    ClearTexture(texture, MTLClearColorMake(0.0, 0.0, 0.0, 0.0));
}

void GPUDriverMetal::ClearTexture(id<MTLTexture> texture, const MTLClearColor& color, id<MTLTexture> resolveTexture) {
    ProfiledZone;

    // End any existing render encoder
    if (render_encoder_) {
        [render_encoder_ endEncoding];
        render_encoder_ = nullptr;
    }
    
    // Get the clear pipeline state for this texture's pixel format
    id<MTLRenderPipelineState> clearPipeline = context_->GetClearPipelineState(texture.pixelFormat);
    if (!clearPipeline) {
        LogErrorOnce("GPUDriverMetal::ClearTexture: no clear pipeline state for pixel format.");
        return;
    }
    
    // Create a render pass descriptor for this texture
    MTLRenderPassDescriptor *renderPassDescriptor = [MTLRenderPassDescriptor new];
    renderPassDescriptor.colorAttachments[0].texture = texture;
    renderPassDescriptor.colorAttachments[0].loadAction = MTLLoadActionLoad;
    renderPassDescriptor.colorAttachments[0].level = 0;
    
    // Handle MSAA resolve if provided
    if (resolveTexture) {
        renderPassDescriptor.colorAttachments[0].storeAction = MTLStoreActionMultisampleResolve;
        renderPassDescriptor.colorAttachments[0].resolveTexture = resolveTexture;
    } else {
        renderPassDescriptor.colorAttachments[0].storeAction = MTLStoreActionStore;
    }
    
    if (blit_encoder_) {
        [blit_encoder_ endEncoding];
        blit_encoder_ = nullptr;
    }
    // Create a render encoder
    id<MTLRenderCommandEncoder> clearEncoder = [context_->command_buffer() renderCommandEncoderWithDescriptor:renderPassDescriptor];
    clearEncoder.label = @"ClearTexture";
    UL_GPU_COUNT(context_, render_passes);
    UL_GPU_COUNT(context_, render_passes_clear);
    
    // Set the clear pipeline state
    [clearEncoder setRenderPipelineState:clearPipeline];
    
    // Pass the clear color as a constant to the fragment shader
    float clearColorArray[4] = {
        static_cast<float>(color.red),
        static_cast<float>(color.green),
        static_cast<float>(color.blue),
        static_cast<float>(color.alpha)
    };
    [clearEncoder setFragmentBytes:clearColorArray length:sizeof(clearColorArray) atIndex:0];
    
    // Draw the full-screen triangle (3 vertices)
    [clearEncoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];

    // End encoding
    [clearEncoder endEncoding];
}

#if ULP_TESTING
RefPtr<Bitmap> GPUDriverMetal::ReadbackTexture(uint32_t texture_id) {
    auto i = textures_.find(texture_id);
    if (i == textures_.end())
        return RefPtr<Bitmap>();

    // View render targets are always single-sample BGRA8; bail on anything
    // else rather than return garbled pixels (the D3D backends do the same).
    id<MTLTexture> texture = i->second.texture_;
    if (!texture || texture.pixelFormat != MTLPixelFormatBGRA8Unorm
        || texture.sampleCount != 1)
        return RefPtr<Bitmap>();

    // Finish everything encoded so far (an out-of-frame DrawCommandList may
    // have left open encoders and an uncommitted command buffer) so the
    // texture contents are final before the copy. Safe between paints only:
    // during an open frame the drain below would commit the frame's command
    // buffer without its completion handler and leak a frame permit, so
    // refuse rather than proceed.
    if (context_->frame_open()) {
        LogErrorOnce(
            "GPUDriverMetal::ReadbackTexture called during an open frame; readback is only "
            "safe between paints, refusing.");
        return RefPtr<Bitmap>();
    }
    FlushPendingClearForTexture(texture_id);
    EndDrawing();
    context_->DrainPending();

    const NSUInteger width = texture.width;
    const NSUInteger height = texture.height;
    const NSUInteger row_bytes = width * 4;
    const NSUInteger size = row_bytes * height;
    id<MTLBuffer> readback_buffer =
        [context_->device() newBufferWithLength:size options:context_->buffer_storage_options()];
    if (!readback_buffer)
        return RefPtr<Bitmap>();

    // The copy commits and waits on its own command buffer (never the shared
    // frame buffer); command buffers on one queue run in commit order, so
    // everything drained above is visible to the copy.
    id<MTLCommandBuffer> command_buffer = [context_->command_queue() commandBuffer];
    command_buffer.label = @"UltralightReadbackTexture";
    id<MTLBlitCommandEncoder> blit = [command_buffer blitCommandEncoder];
    UL_GPU_COUNT(context_, readbacks);
    UL_GPU_COUNT(context_, blit_encoders);
    UL_GPU_COUNT(context_, command_buffers_committed);
    UL_GPU_COUNT(context_, command_buffers_completed);
    [blit copyFromTexture:texture
                 sourceSlice:0
                 sourceLevel:0
                sourceOrigin:MTLOriginMake(0, 0, 0)
                  sourceSize:MTLSizeMake(width, height, 1)
                    toBuffer:readback_buffer
           destinationOffset:0
      destinationBytesPerRow:row_bytes
    destinationBytesPerImage:size];
    // A managed buffer's CPU copy is undefined after a GPU write until a
    // synchronize command runs (no-op arm on unified-memory devices).
    if (readback_buffer.storageMode == MTLStorageModeManaged)
        [blit synchronizeResource:readback_buffer];
    [blit endEncoding];
    [command_buffer commit];
    [command_buffer waitUntilCompleted];

    return Bitmap::Create((uint32_t)width, (uint32_t)height, BitmapFormat::BGRA8_UNORM_SRGB,
                          (uint32_t)row_bytes, [readback_buffer contents], size, true);
}
#endif // ULP_TESTING

}  // namespace ultralight::platform
