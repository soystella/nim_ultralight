#if defined(DRIVER_D3D11)
#include <Platform/gpu/d3d11/GPUDriverD3D11.h>
#include <Platform/gpu/d3d11/GPUContextD3D11.h>
#include <Platform/gpu/d3d11/SwapChainD3D11.h>
#include <directxcolors.h>
#include <d3dcompiler.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <string>
#include <sstream>
// Include generated shader headers
#include "d3d11/shaders.h"
#include <Ultralight/platform/Platform.h>
#include <Platform/Profiling.h>

namespace {

struct Vertex_2f_4ub_2f {
  DirectX::XMFLOAT2 pos;
  uint8_t color[4];
  DirectX::XMFLOAT2 obj;
};

struct Vertex_2f_4ub_2f_2f_28f {
  DirectX::XMFLOAT2 pos;
  uint8_t color[4];
  DirectX::XMFLOAT2 tex;
  DirectX::XMFLOAT2 obj;
  DirectX::XMFLOAT4 data_0;
  DirectX::XMFLOAT4 data_1;
  DirectX::XMFLOAT4 data_2;
  DirectX::XMFLOAT4 data_3;
  DirectX::XMFLOAT4 data_4;
  DirectX::XMFLOAT4 data_5;
  DirectX::XMFLOAT4 data_6;
};

struct Uniforms {
  DirectX::XMFLOAT4 State;           // time, screenWidth, screenHeight, screenScale
  DirectX::XMMATRIX Transform;       // Model-view-projection matrix
  DirectX::XMINT4 Integer4[2];       // 8 integer values for shader parameters
  DirectX::XMFLOAT4 Scalar4[2];      // 8 scalar values for shader parameters
  DirectX::XMFLOAT4 Vector[8];       // 8 vector values for colors, gradients, etc.
  DirectX::XMINT4 ClipData;          // x = ClipSize, yzw = reserved for future use
  DirectX::XMMATRIX Clip[8];         // Clip region matrices
};



} // namespace

namespace ultralight::platform {

GPUDriverD3D11::GPUDriverD3D11(GPUContextD3D11* context) : context_(context) { }

GPUDriverD3D11::~GPUDriverD3D11() { }

// Estimated GPU bytes for one width x height surface of the given format,
// computed from block geometry (BCn-aware).
static uint64_t ComputeSurfaceBytes(uint32_t width, uint32_t height, BitmapFormat format) {
  BitmapFormatInfo info = GetBitmapFormatInfo(format);
  uint64_t blocks_wide = (width + info.block_width - 1) / info.block_width;
  uint64_t blocks_high = (height + info.block_height - 1) / info.block_height;
  return blocks_wide * blocks_high * (uint64_t)info.block_bytes;
}

static DXGI_FORMAT DXGIFormatFromBitmapFormat(BitmapFormat format, bool is_render_target = false) {
  // A single-channel render target backs onto R8: A8 is not universally
  // renderable in D3D11, and the GPUDriver contract samples render-target
  // coverage from the red channel (no alpha swizzle). Sampled A8 textures
  // keep the classic A8 mapping (coverage in alpha).
  if (is_render_target && format == BitmapFormat::A8_UNORM)
    return DXGI_FORMAT_R8_UNORM;
  switch (format) {
    case BitmapFormat::A8_UNORM:         return DXGI_FORMAT_A8_UNORM;
    case BitmapFormat::BGRA8_UNORM_SRGB: return DXGI_FORMAT_B8G8R8A8_UNORM;
    case BitmapFormat::RG8_UNORM:        return DXGI_FORMAT_R8G8_UNORM;
    // BCn maps to the plain UNORM DXGI format (not _SRGB), as BGRA8_UNORM_SRGB
    // maps to B8G8R8A8_UNORM: the renderer blends the stored sRGB values as-is,
    // and an _SRGB format would make the GPU convert them to linear on sampling.
    case BitmapFormat::BC1_UNORM:        return DXGI_FORMAT_BC1_UNORM;
    case BitmapFormat::BC2_UNORM:        return DXGI_FORMAT_BC2_UNORM;
    case BitmapFormat::BC3_UNORM:        return DXGI_FORMAT_BC3_UNORM;
    case BitmapFormat::BC7_UNORM:        return DXGI_FORMAT_BC7_UNORM;
    case BitmapFormat::RGBA16F:          return DXGI_FORMAT_R16G16B16A16_FLOAT;
    case BitmapFormat::RGBA16UI:         return DXGI_FORMAT_R16G16B16A16_UINT;
    case BitmapFormat::RGBA32F:          return DXGI_FORMAT_R32G32B32A32_FLOAT;
  }
  return DXGI_FORMAT_A8_UNORM;
}

// Whether `format` is one of the typed data-page formats (raw numeric texels
// read with texel loads; never filtered, never mipmapped).
static bool IsDataPageFormat(BitmapFormat format) {
  return format == BitmapFormat::RGBA16F || format == BitmapFormat::RGBA16UI
      || format == BitmapFormat::RGBA32F;
}

void GPUDriverD3D11::CreateTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap,
                                   uint32_t flags) {
  ProfiledZone;

  auto i = textures_.find(texture_id);
  if (i != textures_.end()) {
    LogErrorOnce("GPUDriverD3D11::CreateTexture: texture id already exists.");
    return;
  }

  bool is_render_target = (flags & kGPUTextureFlag_RenderTarget) != 0;
  bool is_compressed = bitmap->is_compressed();
  // A block-compressed texture is always immutable (its content path cannot be
  // mapped); the engine also marks other write-once textures immutable.
  bool use_immutable = (flags & kGPUTextureFlag_Immutable) || is_compressed;

  if (!(bitmap->format() == BitmapFormat::BGRA8_UNORM_SRGB
        || bitmap->format() == BitmapFormat::A8_UNORM
        || bitmap->format() == BitmapFormat::RG8_UNORM
        || IsDataPageFormat(bitmap->format())
        || is_compressed)) {
    LogErrorOnce("GPUDriverD3D11::CreateTexture: unsupported format.");
    return;
  }

  D3D11_TEXTURE2D_DESC desc;
  ZeroMemory(&desc, sizeof(desc));
  desc.Width = bitmap->width();
  desc.Height = bitmap->height();
  desc.MipLevels = desc.ArraySize = 1;
  desc.Format = DXGIFormatFromBitmapFormat(bitmap->format(), is_render_target);
  desc.SampleDesc.Count = 1;
  if (use_immutable) {
    // Immutable / block-compressed content: created once with its data and
    // never written again (UpdateSubresource is disallowed on USAGE_IMMUTABLE).
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.CPUAccessFlags = 0;
  } else {
    // Default usage so UpdateTexture can write only its dirty box through
    // UpdateSubresource; a dynamic texture's WRITE_DISCARD map invalidates the
    // whole resource and forces every update to rewrite it in full.
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.CPUAccessFlags = 0;
  }
  desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
  desc.MiscFlags = 0;

  // Build the entry locally and insert into textures_ only after every GPU
  // resource succeeds, so a partial failure leaves no half-built entry (the
  // follow-on CreateRenderBuffer then cleanly sees "texture id doesn't exist").
  TextureEntry texture_entry;
  texture_entry.format = desc.Format;
  // A render target overrides the usage below (USAGE_DEFAULT), so immutable
  // storage applies only to sampled (non-render-target) textures.
  texture_entry.is_immutable = use_immutable && !is_render_target;
  HRESULT hr;

  if (is_render_target) {
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.CPUAccessFlags = 0;
    texture_entry.is_render_target = true;
#if ENABLE_MSAA
    if (flags & kGPUTextureFlag_Antialiased) {
      desc.SampleDesc.Count = 8;
      desc.SampleDesc.Quality = D3D11_STANDARD_MULTISAMPLE_PATTERN;

      texture_entry.is_msaa_render_target = true;
    }
#endif

    hr = context_->device()->CreateTexture2D(&desc, NULL, texture_entry.texture.GetAddressOf());
  } else {
    auto pixels = bitmap->LockPixelsSafe();
    D3D11_SUBRESOURCE_DATA tex_data;
    ZeroMemory(&tex_data, sizeof(tex_data));
    tex_data.pSysMem = pixels.data();
    tex_data.SysMemPitch = bitmap->row_bytes();
    tex_data.SysMemSlicePitch = (UINT)bitmap->size();

    hr = context_->device()->CreateTexture2D(&desc, &tex_data,
                                             texture_entry.texture.GetAddressOf());
  }

  if (FAILED(hr)) {
    LogErrorOnce("GPUDriverD3D11::CreateTexture: unable to create texture.");
    return;
  }

  uint64_t surface_bytes
      = ComputeSurfaceBytes(bitmap->width(), bitmap->height(), bitmap->format());
#if ENABLE_MSAA
  if (texture_entry.is_msaa_render_target) {
    // 8 sample planes plus the single-sample resolve texture created below.
    surface_bytes *= 9;
  }
#endif
  texture_entry.bytes = surface_bytes;

  D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc;
  ZeroMemory(&srv_desc, sizeof(srv_desc));
  srv_desc.Format = desc.Format;
  srv_desc.ViewDimension = texture_entry.is_msaa_render_target ? D3D11_SRV_DIMENSION_TEXTURE2DMS
                                                               : D3D11_SRV_DIMENSION_TEXTURE2D;
  srv_desc.Texture2D.MostDetailedMip = 0;
  srv_desc.Texture2D.MipLevels = 1;

  hr = context_->device()->CreateShaderResourceView(texture_entry.texture.Get(), &srv_desc,
                                                    texture_entry.texture_srv.GetAddressOf());

  if (FAILED(hr)) {
    LogErrorOnce("GPUDriverD3D11::CreateTexture: unable to create shader resource view.");
    return;
  }

#if ENABLE_MSAA
  if (texture_entry.is_msaa_render_target) {
    // Create resolve texture and shader resource view

    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    hr = context_->device()->CreateTexture2D(&desc, NULL,
                                             texture_entry.resolve_texture.GetAddressOf());

    if (FAILED(hr)) {
      LogErrorOnce("GPUDriverD3D11::CreateTexture: unable to create MSAA resolve texture.");
      return;
    }

    srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;

    hr = context_->device()->CreateShaderResourceView(
        texture_entry.resolve_texture.Get(), &srv_desc,
        texture_entry.resolve_texture_srv.GetAddressOf());

    if (FAILED(hr)) {
      LogErrorOnce(
          "GPUDriverD3D11::CreateTexture: unable to create MSAA resolve shader resource view.");
      return;
    }
  }
#endif

  if (is_render_target) {
    UL_GPU_COUNT(context_, render_targets_created);
  } else {
    UL_GPU_COUNT(context_, textures_created);
    UL_GPU_COUNT(context_, texture_uploads);
    UL_GPU_COUNT_ADD(context_, texture_upload_bytes, (uint64_t)bitmap->size());
  }
  textures_[texture_id] = std::move(texture_entry);
}

// Uploads only the dirty box. The runtime copies the rows out of the bitmap
// before returning (into the command stream, or a staging copy when the GPU
// still reads the texture), so the bitmap need not outlive the call.
void GPUDriverD3D11::UpdateTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap,
                                   const IntRect& dirty_rect) {
  ProfiledZone;

  auto i = textures_.find(texture_id);
  if (i == textures_.end()) {
    LogErrorOnce("GPUDriverD3D11::UpdateTexture: texture id doesn't exist.");
    return;
  }

  auto& entry = i->second;
  if (entry.is_immutable) {
    // Immutable storage cannot be written; a write-once texture that changes
    // must be recreated, not updated. The engine never updates one, so this
    // is a caller bug.
    LogErrorOnce("GPUDriverD3D11::UpdateTexture: texture is immutable.");
    return;
  }

  IntRect full = { 0, 0, (int)bitmap->width(), (int)bitmap->height() };
  IntRect rect = dirty_rect.IsValid() ? dirty_rect.Intersect(full) : full;
  if (!rect.IsValid())
    return;

  auto pixels = bitmap->LockPixelsSafe();
  const uint8_t* src = static_cast<const uint8_t*>(pixels.data())
                       + (size_t)rect.top * bitmap->row_bytes()
                       + (size_t)rect.left * bitmap->bpp();
  D3D11_BOX box = { (UINT)rect.left, (UINT)rect.top, 0, (UINT)rect.right, (UINT)rect.bottom, 1 };
  context_->immediate_context()->UpdateSubresource(entry.texture.Get(), 0, &box, src,
                                                   bitmap->row_bytes(), 0);
  UL_GPU_COUNT(context_, texture_uploads);
  UL_GPU_COUNT_ADD(context_, texture_upload_bytes,
                   (uint64_t)rect.width() * rect.height() * bitmap->bpp());
  if (!(rect == full))
    UL_GPU_COUNT(context_, texture_uploads_partial);
}

void GPUDriverD3D11::DestroyTexture(uint32_t texture_id) {
  ProfiledZone;

  auto i = textures_.find(texture_id);
  if (i != textures_.end()) {
    if (i->second.is_render_target)
      UL_GPU_COUNT(context_, render_targets_destroyed);
    else
      UL_GPU_COUNT(context_, textures_destroyed);
    textures_.erase(i);
  }
}

void GPUDriverD3D11::GetDeviceCaps(GPUDeviceCaps& caps) {
  // BC1-BC3 and BC7 are core required formats on Direct3D 11 feature level
  // 11.0+, which every device this driver runs on satisfies.
  caps.compressed_formats = kGPUCompressedFormat_BC1_BC3 | kGPUCompressedFormat_BC7;
  // Max 2D texture dimension is 16384 at feature level 11.0+, 8192 at 10.x.
  caps.max_texture_dimension =
      context_->device()->GetFeatureLevel() >= D3D_FEATURE_LEVEL_11_0 ? 16384 : 8192;
#if ENABLE_MSAA
  caps.supports_msaa = 1;
  // Matches the antialiased render-target sample count used in CreateTexture.
  caps.max_msaa_samples = 8;
#endif
  // Desktop render targets persist and a partial View redraw measured 20-85 %
  // cheaper in GPU time than the full recomposite on small-change pages.
  caps.supports_partial_redraw = 1;
}

bool GPUDriverD3D11::GetMemoryStats(GPUMemoryStats& stats) {
  stats = GPUMemoryStats();

  for (auto& i : textures_) {
    auto& entry = i.second;
    if (entry.is_render_target) {
      stats.render_target_bytes += entry.bytes;
      ++stats.render_target_count;
    } else {
      stats.texture_bytes += entry.bytes;
      ++stats.texture_count;
    }
  }

  for (auto& i : geometry_) {
    stats.geometry_bytes += i.second.bytes;
    ++stats.geometry_count;
  }

  context_->GetSwapChainStats(stats.swap_chain_bytes, stats.swap_chain_count);

  if (constant_buffer_)
    stats.transient_bytes = sizeof(Uniforms);

  // OS-level queries may be unavailable (the fields stay zero in that case).
  context_->QueryVideoMemoryInfo(stats.process_usage_bytes, stats.process_budget_bytes);
  context_->GetAdapterInfo(stats.adapter_video_memory_bytes, stats.adapter_description,
                           sizeof(stats.adapter_description));

  return true;
}

void GPUDriverD3D11::CreateRenderBuffer(uint32_t render_buffer_id, const RenderBuffer& buffer) {
  ProfiledZone;

  if (render_buffer_id == 0) {
    LogErrorOnce(
        "GPUDriverD3D11::CreateRenderBuffer: render buffer ID 0 is reserved for the default RTV.");
    return;
  }

  auto i = render_targets_.find(render_buffer_id);
  if (i != render_targets_.end()) {
    LogErrorOnce("GPUDriverD3D11::CreateRenderBuffer: render buffer id already exists.");
    return;
  }

  auto tex_entry = textures_.find(buffer.texture_id);
  if (tex_entry == textures_.end()) {
    LogErrorOnce("GPUDriverD3D11::CreateRenderBuffer: texture id doesn't exist.");
    return;
  }

  D3D11_RENDER_TARGET_VIEW_DESC renderTargetViewDesc;
  ZeroMemory(&renderTargetViewDesc, sizeof(renderTargetViewDesc));
  renderTargetViewDesc.Format = tex_entry->second.format;
  renderTargetViewDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
#if ENABLE_MSAA
  // The view dimension must match the texture's sample count: a single-sample
  // (non-antialiased) render target needs a 2D, not 2DMS, view.
  if (tex_entry->second.is_msaa_render_target)
    renderTargetViewDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMS;
#endif

  ComPtr<ID3D11Texture2D> tex = tex_entry->second.texture;
  // Build locally and insert only on success, so a failed RTV leaves no
  // half-built render-target entry for BindRenderBuffer to dereference.
  RenderTargetEntry render_target_entry{};
  HRESULT hr = context_->device()->CreateRenderTargetView(
      tex.Get(), &renderTargetViewDesc, render_target_entry.render_target_view.GetAddressOf());
  if (FAILED(hr)) {
    LogErrorOnce("GPUDriverD3D11::CreateRenderBuffer: unable to create render target view.");
    return;
  }

  render_target_entry.render_target_texture_id = buffer.texture_id;
  render_targets_[render_buffer_id] = std::move(render_target_entry);
}

void GPUDriverD3D11::DestroyRenderBuffer(uint32_t render_buffer_id) {
  ProfiledZone;

  auto i = render_targets_.find(render_buffer_id);
  if (i != render_targets_.end()) {
    i->second.render_target_view.Reset();
    render_targets_.erase(i);
  }
}

void GPUDriverD3D11::CreateGeometry(uint32_t geometry_id,
                                    const VertexBuffer& vertices,
                                    const IndexBuffer& indices) {
  ProfiledZone;

  BindVertexLayout(vertices.format);

  if (geometry_.find(geometry_id) != geometry_.end())
    return;

  GeometryEntry geometry;
  geometry.format = vertices.format;

  HRESULT hr;

  D3D11_BUFFER_DESC vertex_desc;
  ZeroMemory(&vertex_desc, sizeof(vertex_desc));
  vertex_desc.Usage = D3D11_USAGE_DYNAMIC;
  vertex_desc.ByteWidth = vertices.size;
  vertex_desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vertex_desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

  D3D11_SUBRESOURCE_DATA vertex_data;
  ZeroMemory(&vertex_data, sizeof(vertex_data));
  vertex_data.pSysMem = vertices.data;

  hr = context_->device()->CreateBuffer(&vertex_desc, &vertex_data,
                                        geometry.vertexBuffer.GetAddressOf());
  if (FAILED(hr))
    return;

  D3D11_BUFFER_DESC index_desc;
  ZeroMemory(&index_desc, sizeof(index_desc));
  index_desc.Usage = D3D11_USAGE_DYNAMIC;
  index_desc.ByteWidth = indices.size;
  index_desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
  index_desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

  D3D11_SUBRESOURCE_DATA index_data;
  ZeroMemory(&index_data, sizeof(index_data));
  index_data.pSysMem = indices.data;

  hr = context_->device()->CreateBuffer(&index_desc, &index_data,
                                        geometry.indexBuffer.GetAddressOf());
  if (FAILED(hr))
    return;

  geometry.bytes = (uint64_t)vertices.size + indices.size;

  geometry_.insert({ geometry_id, std::move(geometry) });
  UL_GPU_COUNT(context_, geometry_created);
}

void GPUDriverD3D11::UpdateGeometry(uint32_t geometry_id,
                                    const VertexBuffer& vertices,
                                    const IndexBuffer& indices) {
  ProfiledZone;

  auto i = geometry_.find(geometry_id);
  if (i == geometry_.end()) {
    LogErrorOnce("GPUDriverD3D11::UpdateGeometry: geometry id doesn't exist.");
    return;
  }

  auto& entry = i->second;
  D3D11_MAPPED_SUBRESOURCE res;

  context_->immediate_context()->Map(entry.vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &res);
  memcpy(res.pData, vertices.data, vertices.size);
  context_->immediate_context()->Unmap(entry.vertexBuffer.Get(), 0);

  context_->immediate_context()->Map(entry.indexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &res);
  memcpy(res.pData, indices.data, indices.size);
  context_->immediate_context()->Unmap(entry.indexBuffer.Get(), 0);
  UL_GPU_COUNT(context_, geometry_updates);
  UL_GPU_COUNT_ADD(context_, geometry_upload_bytes, (uint64_t)vertices.size + indices.size);
}

void GPUDriverD3D11::DestroyGeometry(uint32_t geometry_id) {
  ProfiledZone;

  auto i = geometry_.find(geometry_id);
  if (i != geometry_.end()) {
    i->second.vertexBuffer.Reset();
    i->second.indexBuffer.Reset();
    geometry_.erase(i);
    UL_GPU_COUNT(context_, geometry_destroyed);
  }
}

// Inherited from GPUDriver

void GPUDriverD3D11::BindTexture(uint8_t texture_unit, uint32_t texture_id) {
  ProfiledZone;

  ID3D11ShaderResourceView* srv = GetTextureSRV(texture_id);
  if (!srv)
    return;

  // Mirror every bind to the vertex stage: FillPhotonGrid's vertex shader
  // reads the data pages, and extra VS-stage SRVs are inert for the shaders
  // that declare no textures there.
  context_->immediate_context()->PSSetShaderResources(texture_unit, 1, &srv);
  context_->immediate_context()->VSSetShaderResources(texture_unit, 1, &srv);
}

ID3D11ShaderResourceView* GPUDriverD3D11::GetTextureSRV(uint32_t texture_id) {
  auto i = textures_.find(texture_id);
  if (i == textures_.end()) {
    LogErrorOnce("GPUDriverD3D11::BindTexture: texture id doesn't exist.");
    return nullptr;
  }

  auto& entry = i->second;
  if (!entry.is_msaa_render_target)
    return entry.texture_srv.Get();

  if (entry.needs_resolve) {
    ProfileGPUZone("GPU_MSAA_Resolve");
    context_->immediate_context()->ResolveSubresource(
        entry.resolve_texture.Get(), 0, entry.texture.Get(), 0, entry.format);
    entry.needs_resolve = false;
  }
  return entry.resolve_texture_srv.Get();
}

void GPUDriverD3D11::BindRenderBuffer(uint32_t render_buffer_id) {
  ProfiledZone;

  // Unbind any textures/shader resources to avoid warnings in case a render
  // buffer that we would like to bind is already bound as an input texture.
  ID3D11ShaderResourceView* nullSRV[4] = { nullptr, nullptr, nullptr, nullptr };
  context_->immediate_context()->PSSetShaderResources(0, 4, nullSRV);
  context_->immediate_context()->VSSetShaderResources(0, 4, nullSRV);

  bound_render_target_texture_id_ = 0;
  auto rt_entry = render_targets_.find(render_buffer_id);
  if (rt_entry != render_targets_.end())
    bound_render_target_texture_id_ = rt_entry->second.render_target_texture_id;

  ID3D11RenderTargetView* target = GetRenderTargetView(render_buffer_id);
  if (!target) {
    LogErrorOnce("GPUDriverD3D11::BindRenderBuffer: render buffer id doesn't exist.");
    return;
  }

  context_->immediate_context()->OMSetRenderTargets(1, &target, nullptr);
}

void GPUDriverD3D11::ClearRenderBuffer(uint32_t render_buffer_id) {
  ProfiledZone;
  ProfileGPUZone("GPU_ClearRenderBuffer");
  UL_GPU_COUNT(context_, clears_requested);
  bound_.valid = false;

  float color[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

  ID3D11RenderTargetView* target = GetRenderTargetView(render_buffer_id);
  if (!target) {
    LogErrorOnce("GPUDriverD3D11::ClearRenderBuffer: render buffer id doesn't exist.");
    return;
  }

  context_->immediate_context()->ClearRenderTargetView(target, color);
}

void GPUDriverD3D11::Flush() {
  ProfiledZone;
  ProfileGPUZone("GPU_Flush");

  // D3D11 orders these accesses by spec, but some driver stacks lose the
  // ordering on rapid target/sample/target alternation of one texture
  // (observed on desktop NVIDIA as nondeterministic block-shaped dropouts in
  // the sampling draw); submitting the pending work closes the window.
  context_->immediate_context()->Flush();
}

// UL_FORCE_D3D11_NO_STATE_CACHE=1 (testing builds) makes every draw bind all
// of its state and upload its constants, the reference arm for the bind
// cache in DrawGeometry.
static bool StateCacheEnabled() {
#if ULP_TESTING
  static const bool enabled = [] {
    const char* value = std::getenv("UL_FORCE_D3D11_NO_STATE_CACHE");
    return !(value && *value && *value != '0');
  }();
  return enabled;
#else
  return true;
#endif
}

// True when `a` and `b` fill the constant buffer identically (the shaders
// read only the first clip_size clip matrices).
static bool SameUniforms(const GPUState& a, const GPUState& b) {
  if (a.viewport_width != b.viewport_width || a.viewport_height != b.viewport_height
      || a.clip_size != b.clip_size)
    return false;
  size_t num_clips = std::min<size_t>(a.clip_size, ARRAYSIZE(a.clip));
  return !memcmp(&a.transform, &b.transform, sizeof(a.transform))
      && !memcmp(a.uniform_integer, b.uniform_integer, sizeof(a.uniform_integer))
      && !memcmp(a.uniform_scalar, b.uniform_scalar, sizeof(a.uniform_scalar))
      && !memcmp(a.uniform_vector, b.uniform_vector, sizeof(a.uniform_vector))
      && !memcmp(a.clip, b.clip, num_clips * sizeof(a.clip[0]));
}

void GPUDriverD3D11::DrawGeometry(uint32_t geometry_id,
                                  uint32_t indices_count,
                                  uint32_t indices_offset,
                                  const GPUState& state) {
  ProfiledZone;
  ProfileGPUZone("GPU_DrawGeometry");

  auto immediate_ctx = context_->immediate_context();
  const bool full = !bound_.valid;
  if (full)
    bound_.has_scissor_rect = false;

  if (full || state.render_buffer_id != bound_.render_buffer_id) {
    // This also unbinds every texture slot.
    BindRenderBuffer(state.render_buffer_id);
    bound_.render_buffer_id = state.render_buffer_id;
    std::fill(std::begin(bound_.texture_id), std::end(bound_.texture_id), 0u);
  }

  if (full || state.viewport_width != bound_.viewport_width
      || state.viewport_height != bound_.viewport_height) {
    SetViewport(state.viewport_width, state.viewport_height);
    bound_.viewport_width = state.viewport_width;
    bound_.viewport_height = state.viewport_height;
  }

  // Never sample-bind the texture backing the bound render target: the
  // runtime's SRV-vs-RTV hazard handling would unbind one side and void the
  // draw. The library already zeroes such ids (a stale id can name the target
  // after pooled render-texture reuse), so this check is defense-in-depth.
  // A slot whose id is 0, skipped, or unknown holds null.
  uint32_t rt_tex = bound_render_target_texture_id_;
  const uint32_t texture_ids[4] = { state.texture_1_id, state.texture_2_id, state.texture_3_id,
                                    state.texture_4_id };
  for (UINT slot = 0; slot < 4; ++slot) {
    uint32_t id = texture_ids[slot] != rt_tex ? texture_ids[slot] : 0;
    if (id == bound_.texture_id[slot])
      continue;
    ID3D11ShaderResourceView* srv = id ? GetTextureSRV(id) : nullptr;
    immediate_ctx->PSSetShaderResources(slot, 1, &srv);
    immediate_ctx->VSSetShaderResources(slot, 1, &srv);
    bound_.texture_id[slot] = id;
  }

  if (full || !SameUniforms(state, bound_.uniform_state)) {
    UpdateConstantBuffer(state);
    bound_.uniform_state = state;
  }

  if (full || geometry_id != bound_.geometry_id) {
    BindGeometry(geometry_id);
    bound_.geometry_id = geometry_id;
  }

  if (full) {
    auto sampler_state = GetSamplerState();
    immediate_ctx->PSSetSamplers(0, 1, sampler_state.GetAddressOf());
  }

  if (full || state.shader_type != bound_.shader_type) {
    BindShader(state.shader_type);
    bound_.shader_type = state.shader_type;
  }

  if (full || state.enable_blend != bound_.enable_blend
      || (state.enable_blend
          && (state.blend_src_factor != bound_.blend_src_factor
              || state.blend_dst_factor != bound_.blend_dst_factor
              || state.blend_equation != bound_.blend_equation))) {
    if (state.enable_blend) {
      // Use the specific blend state from GPUState
      context_->SetBlendState(
        static_cast<uint8_t>(state.blend_src_factor),
        static_cast<uint8_t>(state.blend_dst_factor),
        static_cast<uint8_t>(state.blend_equation)
      );
    } else {
      context_->DisableBlend();
    }
    bound_.enable_blend = state.enable_blend;
    bound_.blend_src_factor = state.blend_src_factor;
    bound_.blend_dst_factor = state.blend_dst_factor;
    bound_.blend_equation = state.blend_equation;
  }

  if (full || state.enable_scissor != bound_.enable_scissor) {
    if (state.enable_scissor)
      context_->EnableScissor();
    else
      context_->DisableScissor();
    bound_.enable_scissor = state.enable_scissor;
  }

  if (state.enable_scissor
      && (!bound_.has_scissor_rect || state.scissor_rect != bound_.scissor_rect)) {
    D3D11_RECT scissor_rect
        = { (LONG)(state.scissor_rect.left), (LONG)(state.scissor_rect.top),
            (LONG)(state.scissor_rect.right), (LONG)(state.scissor_rect.bottom) };

    immediate_ctx->RSSetScissorRects(1, &scissor_rect);
    bound_.has_scissor_rect = true;
    bound_.scissor_rect = state.scissor_rect;
  }

  if (full) {
    immediate_ctx->VSSetConstantBuffers(0, 1, constant_buffer_.GetAddressOf());
    immediate_ctx->PSSetConstantBuffers(0, 1, constant_buffer_.GetAddressOf());
  }
  immediate_ctx->DrawIndexed(indices_count, indices_offset, 0);
  batch_count_++;
  UL_GPU_COUNT(context_, draws);
  bound_.valid = bound_.active;
}


void GPUDriverD3D11::LoadCompiledVertexShader(const unsigned char* data,
                                              unsigned int len,
                                              ID3D11VertexShader** ppVertexShader,
                                              const D3D11_INPUT_ELEMENT_DESC* pInputElementDescs,
                                              UINT NumElements,
                                              ID3D11InputLayout** ppInputLayout) {
  HRESULT hr;

  // Create the vertex shader
  hr = context_->device()->CreateVertexShader(data, len, nullptr, ppVertexShader);

  if (FAILED(hr)) {
    MessageBoxW(nullptr,
                L"GPUDriverD3D11::LoadVertexShader, Vertex shader could not be compiled. Check "
                L"your working directory.",
                L"Error", MB_OK);
    return;
  }

  // Create the input layout
  hr = context_->device()->CreateInputLayout(pInputElementDescs, NumElements, data, len,
                                             ppInputLayout);

  if (FAILED(hr)) {
    MessageBoxW(nullptr, L"GPUDriverD3D11::LoadVertexShader, Could not create vertex input layout.",
                L"Error", MB_OK);
    return;
  }
}

void GPUDriverD3D11::LoadCompiledPixelShader(const unsigned char* data,
                                             unsigned int len,
                                             ID3D11PixelShader** ppPixelShader) {
  HRESULT hr;

  // Create the pixel shader
  hr = context_->device()->CreatePixelShader(data, len, nullptr, ppPixelShader);

  if (FAILED(hr)) {
    MessageBoxW(nullptr,
                L"GPUDriverD3D11::LoadPixelShader, Pixel shader could not be compiled. Check your "
                L"working directory.",
                L"Error", MB_OK);
    return;
  }
}

void GPUDriverD3D11::LoadShaders() {
  ProfiledZone;

  if (!shaders_.empty())
    return;

  const D3D11_INPUT_ELEMENT_DESC layout_2f_4ub_2f[] = {
    { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
  };

  // Load FillPath shader (uses vertex_path vertex shader)
  auto& shader_fill_path = shaders_[ShaderType::FillPath];
  LoadCompiledVertexShader(vertex_path_vs_data, vertex_path_vs_size,
                           shader_fill_path.first.GetAddressOf(), layout_2f_4ub_2f,
                           ARRAYSIZE(layout_2f_4ub_2f), vertex_layout_2f_4ub_2f_.GetAddressOf());
  LoadCompiledPixelShader(fill_path_ps_data, fill_path_ps_size,
                          shader_fill_path.second.GetAddressOf());

  const D3D11_INPUT_ELEMENT_DESC layout_2f_4ub_2f_2f_28f[] = {
    { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "TEXCOORD", 1, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 3, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 4, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 5, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 6, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 7, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
  };

  // Load Fill shader (uses vertex_quad vertex shader)
  auto& shader_fill = shaders_[ShaderType::Fill];
  LoadCompiledVertexShader(vertex_quad_vs_data, vertex_quad_vs_size,
                           shader_fill.first.GetAddressOf(), layout_2f_4ub_2f_2f_28f,
                           ARRAYSIZE(layout_2f_4ub_2f_2f_28f),
                           vertex_layout_2f_4ub_2f_2f_28f_.GetAddressOf());
  LoadCompiledPixelShader(fill_ps_data, fill_ps_size, shader_fill.second.GetAddressOf());

  // Load FilterBasic shader (uses vertex_quad vertex shader)
  auto& shader_filter_basic = shaders_[ShaderType::FilterBasic];
  LoadCompiledVertexShader(vertex_quad_vs_data, vertex_quad_vs_size,
                           shader_filter_basic.first.GetAddressOf(), layout_2f_4ub_2f_2f_28f,
                           ARRAYSIZE(layout_2f_4ub_2f_2f_28f),
                           vertex_layout_2f_4ub_2f_2f_28f_.GetAddressOf());
  LoadCompiledPixelShader(filter_basic_ps_data, filter_basic_ps_size,
                          shader_filter_basic.second.GetAddressOf());

  // Load FilterBlur shader (uses vertex_quad vertex shader)
  auto& shader_filter_blur = shaders_[ShaderType::FilterBlur];
  LoadCompiledVertexShader(vertex_quad_vs_data, vertex_quad_vs_size,
                           shader_filter_blur.first.GetAddressOf(), layout_2f_4ub_2f_2f_28f,
                           ARRAYSIZE(layout_2f_4ub_2f_2f_28f),
                           vertex_layout_2f_4ub_2f_2f_28f_.GetAddressOf());
  LoadCompiledPixelShader(filter_blur_ps_data, filter_blur_ps_size,
                          shader_filter_blur.second.GetAddressOf());
  
  // Load FilterDropShadow shader (uses vertex_quad vertex shader)
  auto& shader_filter_dropshadow = shaders_[ShaderType::FilterDropShadow];
  LoadCompiledVertexShader(vertex_quad_vs_data, vertex_quad_vs_size,
                           shader_filter_dropshadow.first.GetAddressOf(), layout_2f_4ub_2f_2f_28f,
                           ARRAYSIZE(layout_2f_4ub_2f_2f_28f),
                           vertex_layout_2f_4ub_2f_2f_28f_.GetAddressOf());
  LoadCompiledPixelShader(filter_dropshadow_ps_data, filter_dropshadow_ps_size,
                          shader_filter_dropshadow.second.GetAddressOf());

  // Load FillPhoton shader (uses vertex_quad vertex shader)
  auto& shader_fill_photon = shaders_[ShaderType::FillPhoton];
  LoadCompiledVertexShader(vertex_quad_vs_data, vertex_quad_vs_size,
                           shader_fill_photon.first.GetAddressOf(), layout_2f_4ub_2f_2f_28f,
                           ARRAYSIZE(layout_2f_4ub_2f_2f_28f),
                           vertex_layout_2f_4ub_2f_2f_28f_.GetAddressOf());
  LoadCompiledPixelShader(fill_photon_ps_data, fill_photon_ps_size,
                          shader_fill_photon.second.GetAddressOf());

  const D3D11_INPUT_ELEMENT_DESC layout_2f_2ui[] = {
    { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "TEXCOORD", 0, DXGI_FORMAT_R32_UINT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "TEXCOORD", 1, DXGI_FORMAT_R32_UINT, 0, D3D11_APPEND_ALIGNED_ELEMENT,
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
  };

  // Load FillPhotonGrid shader (its own instance vertex shader)
  auto& shader_fill_photon_grid = shaders_[ShaderType::FillPhotonGrid];
  LoadCompiledVertexShader(vertex_photon_grid_vs_data, vertex_photon_grid_vs_size,
                           shader_fill_photon_grid.first.GetAddressOf(), layout_2f_2ui,
                           ARRAYSIZE(layout_2f_2ui), vertex_layout_2f_2ui_.GetAddressOf());
  LoadCompiledPixelShader(fill_photon_grid_ps_data, fill_photon_grid_ps_size,
                          shader_fill_photon_grid.second.GetAddressOf());
}

void GPUDriverD3D11::BindShader(ShaderType shader) {
  ProfiledZone;

  LoadShaders();

  ShaderType shader_type = (ShaderType)shader;
  switch (shader_type) {
  case ShaderType::Fill : {
    auto& shader = shaders_[ShaderType::Fill];
    context_->immediate_context()->VSSetShader(shader.first.Get(), nullptr, 0);
    context_->immediate_context()->PSSetShader(shader.second.Get(), nullptr, 0);
    break;
  }
  case ShaderType::FillPath: {
    auto& shader = shaders_[ShaderType::FillPath];
    context_->immediate_context()->VSSetShader(shader.first.Get(), nullptr, 0);
    context_->immediate_context()->PSSetShader(shader.second.Get(), nullptr, 0);
    break;
  }
  case ShaderType::FilterBasic: {
    auto& shader = shaders_[ShaderType::FilterBasic];
    context_->immediate_context()->VSSetShader(shader.first.Get(), nullptr, 0);
    context_->immediate_context()->PSSetShader(shader.second.Get(), nullptr, 0);
    break;
  }
  case ShaderType::FilterBlur: {
    auto& shader = shaders_[ShaderType::FilterBlur];
    context_->immediate_context()->VSSetShader(shader.first.Get(), nullptr, 0);
    context_->immediate_context()->PSSetShader(shader.second.Get(), nullptr, 0);
    break;
  }
  case ShaderType::FilterDropShadow: {
    auto& shader = shaders_[ShaderType::FilterDropShadow];
    context_->immediate_context()->VSSetShader(shader.first.Get(), nullptr, 0);
    context_->immediate_context()->PSSetShader(shader.second.Get(), nullptr, 0);
    break;
  }
  case ShaderType::FillPhoton: {
    auto& shader = shaders_[ShaderType::FillPhoton];
    context_->immediate_context()->VSSetShader(shader.first.Get(), nullptr, 0);
    context_->immediate_context()->PSSetShader(shader.second.Get(), nullptr, 0);
    break;
  }
  case ShaderType::FillPhotonGrid: {
    auto& shader = shaders_[ShaderType::FillPhotonGrid];
    context_->immediate_context()->VSSetShader(shader.first.Get(), nullptr, 0);
    context_->immediate_context()->PSSetShader(shader.second.Get(), nullptr, 0);
    break;
  }
  }
}

void GPUDriverD3D11::BindVertexLayout(VertexBufferFormat format) {
  LoadShaders();

  switch (format) {
  case VertexBufferFormat::_2f_4ub_2f:
    context_->immediate_context()->IASetInputLayout(vertex_layout_2f_4ub_2f_.Get());
    break;
  case VertexBufferFormat::_2f_4ub_2f_2f_28f:
    context_->immediate_context()->IASetInputLayout(vertex_layout_2f_4ub_2f_2f_28f_.Get());
    break;
  case VertexBufferFormat::_2f_2ui:
    context_->immediate_context()->IASetInputLayout(vertex_layout_2f_2ui_.Get());
    break;
  };
}

void GPUDriverD3D11::BindGeometry(uint32_t id) {
  ProfiledZone;

  auto i = geometry_.find(id);
  if (i == geometry_.end())
    return;

  auto immediate_ctx = context_->immediate_context();

  auto& geometry = i->second;
  UINT stride;
  switch (geometry.format) {
  case VertexBufferFormat::_2f_4ub_2f:
    stride = sizeof(Vertex_2f_4ub_2f);
    break;
  case VertexBufferFormat::_2f_2ui:
    stride = sizeof(Vertex_2f_2ui);
    break;
  default:
    stride = sizeof(Vertex_2f_4ub_2f_2f_28f);
    break;
  }
  UINT offset = 0;
  immediate_ctx->IASetVertexBuffers(0, 1, geometry.vertexBuffer.GetAddressOf(), &stride, &offset);
  immediate_ctx->IASetIndexBuffer(geometry.indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
  immediate_ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
  BindVertexLayout(geometry.format);
}

ID3D11RenderTargetView* GPUDriverD3D11::GetRenderTargetView(uint32_t render_buffer_id) {
  ID3D11RenderTargetView* target = nullptr;

  auto i = render_targets_.find(render_buffer_id);
  if (i != render_targets_.end()) {
    target = i->second.render_target_view.Get();

#if ENABLE_MSAA
    auto j = textures_.find(i->second.render_target_texture_id);
    if (j == textures_.end()) {
      LogErrorOnce("GPUDriverD3D11::GetRenderTargetView: render target texture id doesn't exist.");
      return nullptr;
    }

    // Flag the MSAA render target texture for Resolve when we bind it to
    // a shader for reading later.
    if (j->second.is_msaa_render_target) {
      j->second.needs_resolve = true;
    }
#endif
  } else {
    // Couldn't find the render buffer id in our local render target map.
    // Search the swap chains instead.
    auto swap_chain = context_->GetSwapChainByRenderBufferId(render_buffer_id);
    if (swap_chain) {
      target = swap_chain->render_target_view();
    }
  }

  return target;
}

ComPtr<ID3D11SamplerState> GPUDriverD3D11::GetSamplerState() {
  if (sampler_state_)
    return sampler_state_;

  D3D11_SAMPLER_DESC sampler_desc;
  ZeroMemory(&sampler_desc, sizeof(sampler_desc));
  sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
  // sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
  sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
  sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
  sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
  sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
  sampler_desc.MinLOD = 0;
  // sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;
  // sampler_desc.MaxAnisotropy = 16;
  // sampler_desc.MaxLOD = 0;
  HRESULT hr = context_->device()->CreateSamplerState(&sampler_desc, &sampler_state_);

  if (FAILED(hr)) {
    MessageBoxW(nullptr, L"GPUDriverD3D11::GetSamplerState, unable to create sampler state.",
                L"Error", MB_OK);
  }

  return sampler_state_;
}

ComPtr<ID3D11Buffer> GPUDriverD3D11::GetConstantBuffer() {
  if (constant_buffer_)
    return constant_buffer_;

  D3D11_BUFFER_DESC desc;
  ZeroMemory(&desc, sizeof(desc));
  desc.Usage = D3D11_USAGE_DYNAMIC;
  desc.ByteWidth = sizeof(Uniforms);
  desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
  desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

  HRESULT hr = context_->device()->CreateBuffer(&desc, nullptr, constant_buffer_.GetAddressOf());
  if (FAILED(hr)) {
    MessageBoxW(nullptr, L"GPUDriverD3D11::GetConstantBuffer, unable to create constant buffer.",
                L"Error", MB_OK);
  }

  return constant_buffer_;
}

void GPUDriverD3D11::SetViewport(uint32_t width, uint32_t height) {
  ProfiledZone;

  D3D11_VIEWPORT vp;
  ZeroMemory(&vp, sizeof(vp));
  vp.Width = (float)width;
  vp.Height = (float)height;
  vp.MinDepth = 0.0f;
  vp.MaxDepth = 1.0f;
  vp.TopLeftX = 0;
  vp.TopLeftY = 0;
  context_->immediate_context()->RSSetViewports(1, &vp);
}

void GPUDriverD3D11::UpdateConstantBuffer(const GPUState& state) {
  ProfiledZone;

  auto buffer = GetConstantBuffer();

  Matrix model_view_projection
      = ApplyProjection(state.transform, (float)state.viewport_width, (float)state.viewport_height);

  float screen_width = (float)state.viewport_width;
  float screen_height = (float)state.viewport_height;

  Uniforms uniforms;
  uniforms.State = { 0.0f, screen_width, screen_height, (float)1.0f };
  uniforms.Transform = DirectX::XMMATRIX(model_view_projection.GetMatrix4x4().data);
  
  uniforms.Integer4[0] = { state.uniform_integer[0], state.uniform_integer[1],
                           state.uniform_integer[2], state.uniform_integer[3] };
  uniforms.Integer4[1] = { state.uniform_integer[4], state.uniform_integer[5],
                           state.uniform_integer[6], state.uniform_integer[7] };
  uniforms.Scalar4[0] = { state.uniform_scalar[0], state.uniform_scalar[1], state.uniform_scalar[2],
                          state.uniform_scalar[3] };
  uniforms.Scalar4[1] = { state.uniform_scalar[4], state.uniform_scalar[5], state.uniform_scalar[6],
                          state.uniform_scalar[7] };
  for (size_t i = 0; i < 8; ++i)
    uniforms.Vector[i] = DirectX::XMFLOAT4(state.uniform_vector[i].x, state.uniform_vector[i].y,
                                           state.uniform_vector[i].z, state.uniform_vector[i].w);
  uniforms.ClipData = { (int)state.clip_size, 0, 0, 0 };
  for (size_t i = 0; i < state.clip_size; ++i)
    uniforms.Clip[i] = DirectX::XMMATRIX(state.clip[i].data);

  D3D11_MAPPED_SUBRESOURCE res;
  context_->immediate_context()->Map(buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &res);
  memcpy(res.pData, &uniforms, sizeof(Uniforms));
  context_->immediate_context()->Unmap(buffer.Get(), 0);
}

Matrix GPUDriverD3D11::ApplyProjection(const Matrix4x4& transform,
                                       float screen_width,
                                       float screen_height) {
  Matrix transform_mat;
  transform_mat.Set(transform);

  Matrix result;
  result.SetOrthographicProjection(screen_width, screen_height, false);
  result.Transform(transform_mat);

  return result;
}

void GPUDriverD3D11::DrawCommandList() {
  bound_.active = StateCacheEnabled();
  bound_.valid = false;
#if ULP_TESTING
  // Time only lists that carry work: an empty list (a skipped composite) would
  // count a zero-length frame and hide the cost per composite.
  const bool timed = HasCommandsPending();
  if (timed)
    context_->BeginFrameTiming();
#endif
  GPUDriver::DrawCommandList();
#if ULP_TESTING
  if (timed)
    context_->EndFrameTiming();
#endif
  bound_.active = false;
  bound_.valid = false;
}

#if ULP_TESTING
RefPtr<Bitmap> GPUDriverD3D11::ReadbackTexture(uint32_t texture_id) {
  auto i = textures_.find(texture_id);
  if (i == textures_.end())
    return RefPtr<Bitmap>();

  auto& entry = i->second;
  ID3D11Texture2D* source = entry.texture.Get();
  if (!source)
    return RefPtr<Bitmap>();

  // For MSAA render targets, resolve into the single-sample resolve texture
  // first; that's the texture we copy to staging.
  if (entry.is_msaa_render_target) {
    if (!entry.resolve_texture)
      return RefPtr<Bitmap>();

    if (entry.needs_resolve) {
      context_->immediate_context()->ResolveSubresource(
          entry.resolve_texture.Get(), 0, entry.texture.Get(), 0, entry.format);
      entry.needs_resolve = false;
    }

    source = entry.resolve_texture.Get();
  }

  D3D11_TEXTURE2D_DESC desc = {};
  source->GetDesc(&desc);

  // Restrict to the single format we expect View render targets to use; bail
  // gracefully on anything else rather than producing garbled pixels.
  if (desc.Format != DXGI_FORMAT_B8G8R8A8_UNORM)
    return RefPtr<Bitmap>();

  D3D11_TEXTURE2D_DESC staging_desc = desc;
  staging_desc.MipLevels = 1;
  staging_desc.ArraySize = 1;
  staging_desc.SampleDesc.Count = 1;
  staging_desc.SampleDesc.Quality = 0;
  staging_desc.Usage = D3D11_USAGE_STAGING;
  staging_desc.BindFlags = 0;
  staging_desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
  staging_desc.MiscFlags = 0;

  ComPtr<ID3D11Texture2D> staging;
  HRESULT hr = context_->device()->CreateTexture2D(&staging_desc, nullptr,
                                                   staging.GetAddressOf());
  if (FAILED(hr))
    return RefPtr<Bitmap>();

  context_->immediate_context()->CopyResource(staging.Get(), source);
  UL_GPU_COUNT(context_, readbacks);

  D3D11_MAPPED_SUBRESOURCE mapped = {};
  hr = context_->immediate_context()->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &mapped);
  if (FAILED(hr))
    return RefPtr<Bitmap>();

  const uint32_t w = desc.Width;
  const uint32_t h = desc.Height;
  const uint32_t row_bytes = w * 4;

  RefPtr<Bitmap> bitmap = Bitmap::Create(w, h, BitmapFormat::BGRA8_UNORM_SRGB);
  if (bitmap) {
    auto pixels = bitmap->LockPixelsSafe();
    const uint32_t dst_row_bytes = bitmap->row_bytes();
    const uint8_t* src = static_cast<const uint8_t*>(mapped.pData);
    uint8_t* dst = static_cast<uint8_t*>(pixels.data());
    for (uint32_t y = 0; y < h; ++y) {
      memcpy(dst + y * dst_row_bytes, src + y * mapped.RowPitch, row_bytes);
    }
  }

  context_->immediate_context()->Unmap(staging.Get(), 0);
  return bitmap;
}

bool GPUDriverD3D11::GetDriverCounters(GPUDriverCounters& counters) {
  counters = GPUDriverCounters();
  const GPUActivityCountersD3D11& c = context_->counters();
  counters.frames = c.frames;
  counters.draws = c.draws;
  counters.draws_dropped = c.draws_dropped;
  counters.clears_requested = c.clears_requested;
  counters.textures_created = c.textures_created;
  counters.textures_destroyed = c.textures_destroyed;
  counters.render_targets_created = c.render_targets_created;
  counters.render_targets_destroyed = c.render_targets_destroyed;
  counters.texture_uploads = c.texture_uploads;
  counters.texture_upload_bytes = c.texture_upload_bytes;
  counters.texture_uploads_partial = c.texture_uploads_partial;
  counters.geometry_created = c.geometry_created;
  counters.geometry_destroyed = c.geometry_destroyed;
  counters.geometry_updates = c.geometry_updates;
  counters.geometry_upload_bytes = c.geometry_upload_bytes;
  counters.frames_presented = c.frames_presented;
  counters.readbacks = c.readbacks;
  counters.gpu_busy_us = c.gpu_busy_us;
  counters.gpu_timed_frames = c.gpu_timed_frames;
  return true;
}
#endif

} // namespace ultralight::platform

#endif
