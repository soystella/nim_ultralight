#if defined(DRIVER_D3D11)
#pragma once
#include <d3d11.h>
#include <wrl/client.h>
#include <Platform/GPUDriver.h>
#include <map>
#include <vector>
#include <memory>

using Microsoft::WRL::ComPtr;

namespace ultralight::platform {

class GPUContextD3D11;

///
/// GPUDriver implementation for Direct3D 11.
///
class GPUDriverD3D11 : public GPUDriver {
 public:
  GPUDriverD3D11(GPUContextD3D11* context);
  virtual ~GPUDriverD3D11();

  // Inherited from ultralight::GPUDriver:

  virtual void CreateTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap,
                             uint32_t flags) override;

  virtual void UpdateTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap,
                             const IntRect& dirty_rect) override;

  virtual void DestroyTexture(uint32_t texture_id) override;

  virtual void CreateRenderBuffer(uint32_t render_buffer_id, const RenderBuffer& buffer) override;

  virtual void DestroyRenderBuffer(uint32_t render_buffer_id) override;

  virtual void CreateGeometry(uint32_t geometry_id, const VertexBuffer& vertices,
                              const IndexBuffer& indices) override;

  virtual void UpdateGeometry(uint32_t geometry_id, const VertexBuffer& vertices,
                              const IndexBuffer& indices) override;

  virtual void DestroyGeometry(uint32_t geometry_id) override;

  virtual void GetDeviceCaps(GPUDeviceCaps& caps) override;

  // Inherited from GPUDriver

  virtual const char* name() override { return "Direct3D 11"; }

  virtual void BeginDrawing() override { }

  virtual void EndDrawing() override { }

  virtual void BindTexture(uint8_t texture_unit, uint32_t texture_id) override;

  virtual void BindRenderBuffer(uint32_t render_buffer_id) override;

  virtual void ClearRenderBuffer(uint32_t render_buffer_id) override;

  virtual void DrawGeometry(uint32_t geometry_id, uint32_t indices_count, uint32_t indices_offset,
                            const GPUState& state) override;

  virtual void Flush() override;

  virtual void DrawCommandList() override;

#if ULP_TESTING
  virtual RefPtr<Bitmap> ReadbackTexture(uint32_t texture_id) override;

  virtual bool GetDriverCounters(GPUDriverCounters& counters) override;
#endif

  virtual bool GetMemoryStats(GPUMemoryStats& stats) override;

 protected:
  void LoadCompiledVertexShader(const unsigned char* data, unsigned int len,
                                ID3D11VertexShader** ppVertexShader,
                                const D3D11_INPUT_ELEMENT_DESC* pInputElementDescs,
                                UINT NumElements, ID3D11InputLayout** ppInputLayout);
  void LoadCompiledPixelShader(const unsigned char* data, unsigned int len,
                               ID3D11PixelShader** ppPixelShader);
  void LoadShaders();
  void BindShader(ShaderType shader);
  void BindVertexLayout(VertexBufferFormat format);
  void BindGeometry(uint32_t id);
  // The view to sample `texture_id` through (an MSAA render target is
  // resolved first), or null when the id does not exist.
  ID3D11ShaderResourceView* GetTextureSRV(uint32_t texture_id);
  ID3D11RenderTargetView* GetRenderTargetView(uint32_t render_buffer_id);
  ComPtr<ID3D11SamplerState> GetSamplerState();
  ComPtr<ID3D11Buffer> GetConstantBuffer();
  void SetViewport(uint32_t width, uint32_t height);
  void UpdateConstantBuffer(const GPUState& state);
  Matrix ApplyProjection(const Matrix4x4& transform, float screen_width, float screen_height);

  GPUContextD3D11* context_;
  ComPtr<ID3D11InputLayout> vertex_layout_2f_4ub_2f_;
  ComPtr<ID3D11InputLayout> vertex_layout_2f_4ub_2f_2f_28f_;
  ComPtr<ID3D11InputLayout> vertex_layout_2f_2ui_;
  ComPtr<ID3D11SamplerState> sampler_state_;
  ComPtr<ID3D11Buffer> constant_buffer_;

  struct GeometryEntry {
    VertexBufferFormat format;
    ComPtr<ID3D11Buffer> vertexBuffer;
    ComPtr<ID3D11Buffer> indexBuffer;

    // Combined vertex + index buffer size, recorded at create.
    uint64_t bytes = 0;
  };
  typedef std::map<uint32_t, GeometryEntry> GeometryMap;
  GeometryMap geometry_;

  struct TextureEntry {
    ComPtr<ID3D11Texture2D> texture;
    ComPtr<ID3D11ShaderResourceView> texture_srv;

    // The texture's DXGI format. Render-target views and MSAA resolves must
    // match it; render targets are not all BGRA (a single-channel A8 target
    // backs onto R8, as the engine's GPUDriver interface specifies).
    DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM;

    // Whether this entry backs a render target (vs a sampled texture).
    bool is_render_target = false;

    // Whether this entry was created with immutable GPU storage (no CPU-side
    // staging). UpdateTexture() must never be called on it.
    bool is_immutable = false;

    // Estimated allocation computed from the resource description at create,
    // including multisample storage and the resolve texture when present.
    uint64_t bytes = 0;

    // These members are only used when MSAA is enabled
    bool is_msaa_render_target = false;
    bool needs_resolve = false;
    ComPtr<ID3D11Texture2D> resolve_texture;
    ComPtr<ID3D11ShaderResourceView> resolve_texture_srv;
  };

  typedef std::map<uint32_t, TextureEntry> TextureMap;
  TextureMap textures_;

  struct RenderTargetEntry {
    ComPtr<ID3D11RenderTargetView> render_target_view;
    uint32_t render_target_texture_id;
  };

  typedef std::map<uint32_t, RenderTargetEntry> RenderTargetMap;
  RenderTargetMap render_targets_;

  typedef std::map<ShaderType, std::pair<ComPtr<ID3D11VertexShader>, ComPtr<ID3D11PixelShader>>>
      ShaderMap;
  ShaderMap shaders_;

  // Texture backing the currently bound offscreen render target (0 when the
  // window back buffer is bound). A stale GPUState texture id can name this
  // texture; sample-binding it would make the runtime's hazard handling
  // unbind one side and void the draw, so DrawGeometry skips such binds.
  uint32_t bound_render_target_texture_id_ = 0;

  // What DrawGeometry last bound, so a draw skips the binds (and the
  // constant-buffer upload) its predecessor already made. Used only inside
  // DrawCommandList: between lists, and for draws issued outside one, swap
  // chains, uploads, and readbacks change the context behind it. A clear
  // invalidates it too, since it flags its target for an MSAA resolve that a
  // skipped texture bind would miss.
  struct BoundState {
    // Inside DrawCommandList with the cache enabled.
    bool active = false;
    // The fields below match the context.
    bool valid = false;
    uint32_t render_buffer_id = 0;
    // The texture bound at each slot, 0 when the slot holds null.
    uint32_t texture_id[4] = {};
    uint32_t viewport_width = 0;
    uint32_t viewport_height = 0;
    uint32_t geometry_id = 0;
    ShaderType shader_type = ShaderType::Fill;
    bool enable_blend = false;
    BlendFactor blend_src_factor = BlendFactor::One;
    BlendFactor blend_dst_factor = BlendFactor::One;
    BlendEquation blend_equation = BlendEquation::Add;
    bool enable_scissor = false;
    bool has_scissor_rect = false;
    IntRect scissor_rect = {};
    // The state the constant buffer was last filled from.
    GPUState uniform_state;
  };
  BoundState bound_;
};

} // namespace ultralight::platform

#endif
