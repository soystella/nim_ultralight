#if defined(DRIVER_D3D12)
#pragma once
#include <d3d12.h>
#include <wrl/client.h>
#include <map>
#include <vector>
#include <memory>
#include <Platform/GPUDriver.h>
#include <Platform/gpu/d3d12/D3D12MemAlloc.h>
#include <Platform/gpu/d3d12/GPUContextD3D12.h>

using Microsoft::WRL::ComPtr;

namespace ultralight::platform {

class GPUContextD3D12;
class SwapChainD3D12;

///
/// GPUDriver implementation for Direct3D 12.
///
class GPUDriverD3D12 : public GPUDriver {
public:
  GPUDriverD3D12(GPUContextD3D12* context);
  virtual ~GPUDriverD3D12();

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

  virtual const char* name() override { return "Direct3D 12"; }

  virtual void BeginDrawing() override;

  virtual void EndDrawing() override;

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

  virtual bool GetDriverCounters(GPUDriverCounters& counters) override;
#endif

  virtual bool GetMemoryStats(GPUMemoryStats& stats) override;

protected:
  void BindGeometry(uint32_t id);
  void SetViewport(float width, float height);
  void UpdateConstantBuffer(const GPUState& state);
  void UpdateTextureResource(ID3D12Resource* resource, RefPtr<Bitmap> bitmap, bool is_msaa);
  void UpdateTextureRegion(ID3D12Resource* resource, RefPtr<Bitmap> bitmap, const IntRect& rect);
  Matrix ApplyProjection(const Matrix4x4& transform, float screen_width, float screen_height);

  GPUContextD3D12* context_;

  DescriptorHandle* cbv0_ = nullptr;
  DescriptorHandle* srv0_ = nullptr;
  DescriptorHandle* srv1_ = nullptr;
  DescriptorHandle* srv2_ = nullptr;
  DescriptorHandle* srv3_ = nullptr;

  struct GeometryEntry {
    VertexBufferFormat format;
    static const UINT num_frames = GPUContextD3D12::FrameCount;
    struct Frame {
      ComPtr<D3D12MA::Allocation> vertex_buffer;
      ComPtr<D3D12MA::Allocation> index_buffer;
      D3D12_VERTEX_BUFFER_VIEW vertex_buffer_view;
      D3D12_INDEX_BUFFER_VIEW index_buffer_view;
    } frames[num_frames];
    UINT cur_frame = 0;
  };
  typedef std::map<uint32_t, GeometryEntry> GeometryMap;
  GeometryMap geometry_;

  struct TextureEntry {
    ComPtr<D3D12MA::Allocation> texture;
    DescriptorHandle texture_srv_handle;

    // The texture's DXGI format. The bound pipeline's render-target format
    // and MSAA resolves must match it; render targets are not all BGRA (a
    // single-channel A8 target backs onto R8, as the engine's GPUDriver
    // interface specifies).
    DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM;

    // Whether this entry backs a render target (vs a sampled texture).
    bool is_render_target = false;

    // Whether or not the texture is currently D3D12_RESOURCE_STATE_RENDER_TARGET,
    // otherwise it is D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE
    bool is_bound_render_target;

    // These members are only used when MSAA is enabled
    bool is_msaa_render_target = false;
    bool needs_resolve = false;
    ComPtr<D3D12MA::Allocation> resolve_texture;
    DescriptorHandle resolve_texture_srv_handle;
  };

  typedef std::map<uint32_t, TextureEntry> TextureMap;
  TextureMap textures_;

  struct RenderTargetEntry {
    DescriptorHandle rtv_handle;
    uint32_t render_target_texture_id;
  };

  typedef std::map<uint32_t, RenderTargetEntry> RenderTargetMap;
  RenderTargetMap render_targets_;

  // Tracks which swap chain back buffer is currently bound as a render target, by its
  // render-buffer id (needed so we can transition it back to PRESENT state). Stored as an
  // id, not a pointer: a window can be destroyed between paints, and the id re-resolves
  // through the context registry so a removed swap chain simply skips its un-transition
  // (ids are never reused). Zero = none bound.
  uint32_t current_swap_chain_rb_id_ = 0;

  // Resolves the tracked swap chain (null when none is bound or it was removed).
  SwapChainD3D12* current_swap_chain() const;

  // Texture backing the currently bound offscreen render target (0 when a
  // swap chain is bound). A stale GPUState texture id can name this texture;
  // sample-binding it would transition the resource out of RENDER_TARGET
  // state mid-draw and void the draw, so DrawGeometry skips such binds.
  uint32_t bound_render_target_texture_id_ = 0;
};

}  // namespace ultralight::platform

#endif
