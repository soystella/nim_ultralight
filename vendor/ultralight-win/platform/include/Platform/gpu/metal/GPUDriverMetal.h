#pragma once
#import <Platform/gpu/metal/GPUContextMetal.h>
#include <Platform/GPUDriver.h>
#import <MetalKit/MetalKit.h>
#include <map>
#include <unordered_map>
#import <simd/simd.h>
#include <vector>

namespace ultralight::platform {

class GPUContextMetal;

///
/// GPUDriver implementation for Metal.
///
class GPUDriverMetal : public GPUDriver {
public:
    GPUDriverMetal(GPUContextMetal* context);
    virtual ~GPUDriverMetal();

    // Inherited from ultralight::GPUDriver:

    virtual void CreateTexture(uint32_t texture_id,
        RefPtr<Bitmap> bitmap, uint32_t flags) override;

    virtual void UpdateTexture(uint32_t texture_id,
        RefPtr<Bitmap> bitmap, const IntRect& dirty_rect) override;

    virtual void DestroyTexture(uint32_t texture_id) override;

    virtual void CreateRenderBuffer(uint32_t render_buffer_id,
        const RenderBuffer& buffer) override;

    virtual void DestroyRenderBuffer(uint32_t render_buffer_id) override;

    virtual void CreateGeometry(uint32_t geometry_id,
        const VertexBuffer& vertices,
        const IndexBuffer& indices) override;

    virtual void UpdateGeometry(uint32_t geometry_id,
        const VertexBuffer& vertices,
        const IndexBuffer& indices) override;

    virtual void DestroyGeometry(uint32_t geometry_id) override;

    virtual void GetDeviceCaps(GPUDeviceCaps& caps) override;

    // Inherited from GPUDriver:

    virtual const char* name() override { return "Metal"; }

    virtual void BeginDrawing() override {}

    virtual void EndDrawing() override;

    ///
    /// End any open render or blit encoder so the command buffer can be committed.
    ///
    void EndEncoders();

    ///
    /// Clear a window drawable to transparent as its own render pass.
    ///
    /// A window's deferred clear normally runs as the next bind's load action, but a clear-only
    /// frame never binds the drawable. You should call this before presenting such a frame,
    /// otherwise the pool drawable's stale contents reach the screen.
    ///
    void ClearDrawableForPresent(id<MTLTexture> texture);

    virtual void BindTexture(uint8_t texture_unit,
        uint32_t texture_id) override;

    virtual void BindRenderBuffer(uint32_t render_buffer_id) override;

    virtual void ClearRenderBuffer(uint32_t render_buffer_id) override;

    virtual void Flush() override;

    virtual void DrawGeometry(uint32_t geometry_id,
        uint32_t indices_count,
        uint32_t indices_offset,
        const GPUState& state) override;

#if ULP_TESTING
    virtual RefPtr<Bitmap> ReadbackTexture(uint32_t texture_id) override;
#endif

    virtual bool GetMemoryStats(GPUMemoryStats& stats) override;

#if ULP_TESTING
    virtual bool GetDriverCounters(GPUDriverCounters& counters) override;
#endif

protected:
    void SetGPUState(const GPUState& state);

    Matrix ApplyProjection(const Matrix4x4& transform, float screen_width, float screen_height);

    void ApplyScissor(const GPUState& state);

    void FailBind();

    void UpdateTextureResource(id<MTLTexture> texture, RefPtr<Bitmap> bitmap,
        const IntRect& dirty_rect);
    
    void ClearTexture(id<MTLTexture> texture, const MTLClearColor& color, id<MTLTexture> resolveTexture = nil);

    // Runs a deferred clear whose target is about to be read (sampled or read
    // back) before any pass binds it.
    void FlushPendingClearForTexture(uint32_t texture_id);

    // Offscreen render buffers with a ClearRenderBuffer outstanding, keyed by
    // render buffer id -> texture id. A clear rides the next bind's load
    // action instead of its own render pass: on this GPU family every pass
    // costs a fixed driver allocation and a tile load/store, and the engine
    // clears each pooled layer target right before drawing into it.
    std::unordered_map<uint32_t, uint32_t> pending_clears_;

    GPUContextMetal* context_;

    // The render command encoder only exists during rendering
    id<MTLRenderCommandEncoder> render_encoder_;
    uint32_t render_encoder_render_buffer_id_;
    NSUInteger render_encoder_render_buffer_width_;
    NSUInteger render_encoder_render_buffer_height_;
    // The bound target's pixel format; the draw pipeline state must match it
    // (single-channel A8 targets back onto R8, not BGRA).
    MTLPixelFormat render_encoder_pixel_format_ = MTLPixelFormatBGRA8Unorm;

    // The blit command encoder only exists during rendering
    id<MTLBlitCommandEncoder> blit_encoder_;

    struct TextureEntry {
        id<MTLTexture> texture_;
        id<MTLTexture> resolve_texture_;
        bool needs_init_ = true;
        bool is_render_target_ = false;
        // Estimated GPU bytes, computed at create time (all sample planes
        // plus any resolve texture).
        uint64_t bytes_ = 0;
    };

    typedef std::map<uint32_t, TextureEntry> TextureMap;
    TextureMap textures_;

    typedef std::map<uint32_t, RenderBuffer> RenderBufferMap;
    RenderBufferMap render_buffers_;

    struct GeometryEntry {
        struct Slot {
            id<MTLBuffer> vertex_buffer;
            id<MTLBuffer> index_buffer;
        };
        // Triple-buffered: a CPU rewrite must never touch a slot a
        // committed-but-incomplete frame reads. Draws bind the cursor slot
        // and set bound_since_write; an update advances the cursor only
        // when the flag is set (the slot's content has a reader), else it
        // rewrites the cursor slot in place (never bound, no reader).
        // Slots past 0 allocate lazily at the creation sizes.
        Slot slots[GPUContextMetal::FrameCount];
        uint32_t cur_slot = 0;
        bool bound_since_write = false;
        uint32_t vertex_capacity = 0;
        uint32_t index_capacity = 0;
    };

    void UpdateGeometryResource(GeometryEntry& geometry, const VertexBuffer& vertices,
        const IndexBuffer& indices);

    typedef std::map<uint32_t, GeometryEntry> GeometryMap;
    GeometryMap geometry_;

    bool is_drawing_to_window_ = false;

    // Texture backing the currently bound offscreen render target (0 when a
    // window drawable is bound). A stale GPUState texture id can name this
    // texture after pooled render-texture reuse; sample-binding it alongside
    // the color attachment is a read-write hazard, so DrawGeometry skips
    // such binds (the same guard the Direct3D drivers have).
    uint32_t bound_render_target_texture_id_ = 0;
};

}  // namespace ultralight::platform
