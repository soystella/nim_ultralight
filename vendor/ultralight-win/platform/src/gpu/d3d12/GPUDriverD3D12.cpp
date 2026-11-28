#if defined(DRIVER_D3D12)
#include <Platform/gpu/d3d12/GPUDriverD3D12.h>
#include <Platform/gpu/d3d12/GPUContextD3D12.h>
#include <Platform/gpu/d3d12/SwapChainD3D12.h>
#include <Platform/gpu/d3d12/d3dx12.h>
#include <DirectXMath.h>
#include <string>
#include <Ultralight/Bitmap.h>
#include <Ultralight/platform/GPUDriver.h>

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
  DirectX::XMFLOAT4 State;
  DirectX::XMMATRIX Transform;
  DirectX::XMINT4 Integer4[2];
  DirectX::XMFLOAT4 Scalar4[2];
  DirectX::XMFLOAT4 Vector[8];
  DirectX::XMINT4 ClipData;
  DirectX::XMMATRIX Clip[8];
};

// D3D12 constant buffers must be 256-byte aligned
static constexpr UINT kUniformsAlignedSize = (sizeof(Uniforms) + 255) & ~255;

} // namespace

namespace ultralight::platform {

GPUDriverD3D12::GPUDriverD3D12(GPUContextD3D12* context) : context_(context) {
}

GPUDriverD3D12::~GPUDriverD3D12() {
  while (geometry_.size())
    DestroyGeometry(geometry_.begin()->first);
  while (textures_.size())
    DestroyTexture(textures_.begin()->first);
  while (render_targets_.size())
    DestroyRenderBuffer(render_targets_.begin()->first);
}

static DXGI_FORMAT DXGIFormatFromBitmapFormat(BitmapFormat format, bool is_render_target = false) {
  // A single-channel render target backs onto R8: A8 is not a required
  // render-target format, and the GPUDriver contract samples render-target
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

void GPUDriverD3D12::CreateTexture(uint32_t texture_id,
  RefPtr<Bitmap> bitmap, uint32_t flags) {
  auto i = textures_.find(texture_id);
  if (i != textures_.end()) {
    LogErrorOnce("GPUDriverD3D12::CreateTexture: texture id already exists.");
    return;
  }

  bool is_render_target = (flags & kGPUTextureFlag_RenderTarget) != 0;

  if (!(bitmap->format() == BitmapFormat::BGRA8_UNORM_SRGB
        || bitmap->format() == BitmapFormat::A8_UNORM
        || bitmap->format() == BitmapFormat::RG8_UNORM
        || IsDataPageFormat(bitmap->format())
        || bitmap->is_compressed())) {
    LogErrorOnce("GPUDriverD3D12::CreateTexture: unsupported format.");
    return;
  }

  D3D12_RESOURCE_DESC resourceDesc = {};
  resourceDesc.MipLevels = 1;
  resourceDesc.Format = DXGIFormatFromBitmapFormat(bitmap->format(), is_render_target);
  resourceDesc.Width = bitmap->width();
  resourceDesc.Height = bitmap->height();
  resourceDesc.Flags = D3D12_RESOURCE_FLAG_NONE;
  resourceDesc.DepthOrArraySize = 1;
  resourceDesc.SampleDesc.Count = 1;
  resourceDesc.SampleDesc.Quality = 0;
  resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;

  D3D12_CLEAR_VALUE clearValue = {};
  clearValue.Format = resourceDesc.Format;
  clearValue.Color[0] = 0.0f;
  clearValue.Color[1] = 0.0f;
  clearValue.Color[2] = 0.0f;
  clearValue.Color[3] = 0.0f;

  auto& entry = textures_[texture_id];
  entry.format = resourceDesc.Format;

  if (is_render_target) {
    resourceDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
    entry.is_render_target = true;
#if ENABLE_MSAA
    if (flags & kGPUTextureFlag_Antialiased) {
      resourceDesc.SampleDesc.Count = 8;
      resourceDesc.SampleDesc.Quality = DXGI_STANDARD_MULTISAMPLE_QUALITY_PATTERN;
      entry.is_msaa_render_target = true;
    }
#endif
  }

  D3D12MA::ALLOCATION_DESC allocationDesc = {};
  allocationDesc.HeapType = D3D12_HEAP_TYPE_DEFAULT;
  D3D12MA::Allocation* alloc = nullptr;
  HRESULT hr = context_->allocator()->CreateResource(
    &allocationDesc,
    &resourceDesc,
    D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
    is_render_target ? &clearValue : nullptr,
    &alloc,
    __uuidof(ID3D12Resource),
    nullptr);
  if (FAILED(hr)) {
    LogErrorOnce("GPUDriverD3D12::CreateTexture: unable to create texture resource.");
    textures_.erase(texture_id);  // don't leave a half-built entry
    return;
  }
  entry.texture.Attach(alloc);

  if (!is_render_target) {
    UpdateTextureResource(entry.texture->GetResource(), bitmap, false);
  }
  else {
    RefPtr<Bitmap> zeroBitmap = Bitmap::Create(bitmap->width(), bitmap->height(), bitmap->format());
    zeroBitmap->Erase();
    UpdateTextureResource(entry.texture->GetResource(), zeroBitmap, entry.is_msaa_render_target);
  }

  // Describe and create a SRV for the texture.
  D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
  srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
  srvDesc.Format = resourceDesc.Format;
  srvDesc.ViewDimension = entry.is_msaa_render_target ? D3D12_SRV_DIMENSION_TEXTURE2DMS : D3D12_SRV_DIMENSION_TEXTURE2D;
  srvDesc.Texture2D.MipLevels = 1;
  entry.texture_srv_handle = context_->descriptor_allocator()->Create(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
  context_->device()->CreateShaderResourceView(entry.texture->GetResource(), &srvDesc, entry.texture_srv_handle.cpu_handle());
  entry.is_bound_render_target = false;

#if ENABLE_MSAA
  if (entry.is_msaa_render_target) {
    // Create resolve texture and shader resource view
    resourceDesc.SampleDesc.Count = 1;
    resourceDesc.SampleDesc.Quality = 0;

    alloc = nullptr;
    hr = context_->allocator()->CreateResource(
      &allocationDesc,
      &resourceDesc,
      D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
      is_render_target ? &clearValue : nullptr,
      &alloc,
      __uuidof(ID3D12Resource),
      nullptr);
    if (FAILED(hr)) {
      LogErrorOnce("GPUDriverD3D12::CreateTexture: unable to create MSAA resolve texture.");
      textures_.erase(texture_id);  // don't leave a half-built entry
      return;
    }
    entry.resolve_texture.Attach(alloc);

    RefPtr<Bitmap> zeroBitmap = Bitmap::Create(bitmap->width(), bitmap->height(), bitmap->format());
    zeroBitmap->Erase();
    UpdateTextureResource(entry.resolve_texture->GetResource(), zeroBitmap, false);

    srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
    entry.resolve_texture_srv_handle = context_->descriptor_allocator()->Create(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    context_->device()->CreateShaderResourceView(entry.resolve_texture->GetResource(), &srvDesc, entry.resolve_texture_srv_handle.cpu_handle());
  }
#endif

  if (is_render_target)
    UL_GPU_COUNT(context_, render_targets_created);
  else
    UL_GPU_COUNT(context_, textures_created);
}

void GPUDriverD3D12::UpdateTexture(uint32_t texture_id,
  RefPtr<Bitmap> bitmap, const IntRect& dirty_rect) {
  auto i = textures_.find(texture_id);
  if (i == textures_.end()) {
    LogErrorOnce("GPUDriverD3D12::UpdateTexture: texture id doesn't exist.");
    return;
  }

  auto& entry = i->second;
  IntRect full = { 0, 0, (int)bitmap->width(), (int)bitmap->height() };
  IntRect rect = dirty_rect.IsValid() ? dirty_rect.Intersect(full) : full;
  if (!rect.IsValid())
    return;
  // Block-compressed rows are block rows, so the region path's per-pixel
  // arithmetic only applies to uncompressed bitmaps.
  if (rect == full || bitmap->is_compressed())
    UpdateTextureResource(entry.texture->GetResource(), bitmap, false);
  else
    UpdateTextureRegion(entry.texture->GetResource(), bitmap, rect);
}

void GPUDriverD3D12::GetDeviceCaps(GPUDeviceCaps& caps) {
  // BC1-BC3 and BC7 are core required formats on Direct3D 12.
  caps.compressed_formats = kGPUCompressedFormat_BC1_BC3 | kGPUCompressedFormat_BC7;
  // Max 2D texture dimension on Direct3D 12 (resource binding tier-independent).
  caps.max_texture_dimension = 16384;
#if ENABLE_MSAA
  caps.supports_msaa = 1;
  // Matches the antialiased render-target sample count used in CreateTexture.
  caps.max_msaa_samples = 8;
#endif
  // Render targets keep their contents between frames (no discard on bind), so
  // redrawing part of a View target costs what the drawn area costs.
  caps.supports_partial_redraw = 1;
}

bool GPUDriverD3D12::GetMemoryStats(GPUMemoryStats& stats) {
  stats = GPUMemoryStats();

  for (auto& i : textures_) {
    auto& entry = i.second;
    uint64_t bytes = entry.texture ? entry.texture->GetSize() : 0;
    if (entry.resolve_texture)
      bytes += entry.resolve_texture->GetSize();
    if (entry.is_render_target) {
      stats.render_target_bytes += bytes;
      ++stats.render_target_count;
    } else {
      stats.texture_bytes += bytes;
      ++stats.texture_count;
    }
  }

  for (auto& i : geometry_) {
    for (auto& frame : i.second.frames) {
      if (frame.vertex_buffer)
        stats.geometry_bytes += frame.vertex_buffer->GetSize();
      if (frame.index_buffer)
        stats.geometry_bytes += frame.index_buffer->GetSize();
    }
    ++stats.geometry_count;
  }

  context_->GetSwapChainStats(stats.swap_chain_bytes, stats.swap_chain_count);
  stats.transient_bytes = context_->GetTransientBytes();

  // Swap chains and descriptor heaps count toward the OS usage figure but
  // not toward allocator-committed bytes (they are not allocator heaps).
  context_->GetMemoryBudget(stats.allocator_committed_bytes, stats.process_usage_bytes,
                            stats.process_budget_bytes);
  context_->GetAdapterInfo(stats.adapter_video_memory_bytes, stats.adapter_description,
                           sizeof(stats.adapter_description));

  return true;
}

void GPUDriverD3D12::DestroyTexture(uint32_t texture_id) {
  auto i = textures_.find(texture_id);
  if (i == textures_.end())
    return;

  if (i->second.is_render_target)
    UL_GPU_COUNT(context_, render_targets_destroyed);
  else
    UL_GPU_COUNT(context_, textures_destroyed);
  context_->ReleaseWhenFrameComplete(std::move(i->second.texture));
  context_->ReleaseWhenFrameComplete(std::move(i->second.texture_srv_handle));
  context_->ReleaseWhenFrameComplete(std::move(i->second.resolve_texture));
  context_->ReleaseWhenFrameComplete(std::move(i->second.resolve_texture_srv_handle));
  textures_.erase(i);
}

void GPUDriverD3D12::CreateRenderBuffer(uint32_t render_buffer_id,
  const RenderBuffer& buffer) {
  auto i = render_targets_.find(render_buffer_id);
  if (i != render_targets_.end()) {
    LogErrorOnce("GPUDriverD3D12::CreateRenderBuffer: render buffer id already exists.");
    return;
  }

  auto tex_entry = textures_.find(buffer.texture_id);
  if (tex_entry == textures_.end()) {
    LogErrorOnce("GPUDriverD3D12::CreateRenderBuffer: texture id doesn't exist.");
    return;
  }

  auto& render_target_entry = render_targets_[render_buffer_id];
  render_target_entry.rtv_handle = context_->descriptor_allocator()->Create(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
  context_->device()->CreateRenderTargetView(tex_entry->second.texture->GetResource(), nullptr, render_target_entry.rtv_handle.cpu_handle());
  render_target_entry.render_target_texture_id = buffer.texture_id;
}

void GPUDriverD3D12::CreateGeometry(uint32_t geometry_id,
  const VertexBuffer& vertices,
  const IndexBuffer& indices) {
  if (geometry_.find(geometry_id) != geometry_.end())
    return;

  GeometryEntry& geometry = geometry_[geometry_id];
  geometry.format = vertices.format;

  D3D12MA::ALLOCATION_DESC allocationDesc = {};
  allocationDesc.HeapType = D3D12_HEAP_TYPE_UPLOAD;

  for (UINT i = 0; i < GeometryEntry::num_frames; ++i) {
    GeometryEntry::Frame& frame = geometry.frames[i];

    D3D12MA::Allocation* alloc = nullptr;
    auto vb_desc = CD3DX12_RESOURCE_DESC::Buffer(vertices.size);
    HRESULT hr = context_->allocator()->CreateResource(
      &allocationDesc,
      &vb_desc,
      D3D12_RESOURCE_STATE_GENERIC_READ,
      NULL,
      &alloc,
      __uuidof(ID3D12Resource),
      nullptr);
    if (FAILED(hr))
      return;

    // Copy vertex data for current frame
    if (i == geometry.cur_frame) {
      UINT8* pData;
      CD3DX12_RANGE readRange(0, 0);
      hr = alloc->GetResource()->Map(0, &readRange, reinterpret_cast<void**>(&pData));
      if (FAILED(hr))
        return;
      memcpy(pData, vertices.data, vertices.size);
      alloc->GetResource()->Unmap(0, nullptr);
    }

    UINT stride = 0;
    if (vertices.format == VertexBufferFormat::_2f_4ub_2f)
      stride = sizeof(Vertex_2f_4ub_2f);
    else if (vertices.format == VertexBufferFormat::_2f_2ui)
      stride = sizeof(Vertex_2f_2ui);
    else
      stride = sizeof(Vertex_2f_4ub_2f_2f_28f);

    // Initialize the vertex buffer view.
    frame.vertex_buffer_view.BufferLocation = alloc->GetResource()->GetGPUVirtualAddress();
    frame.vertex_buffer_view.StrideInBytes = stride;
    frame.vertex_buffer_view.SizeInBytes = vertices.size;

    // Take ownership of alloc (vertex buffer resource)
    frame.vertex_buffer.Attach(alloc);

    // Create index buffer allocation
    alloc = nullptr;
    auto ib_desc = CD3DX12_RESOURCE_DESC::Buffer(indices.size);
    hr = context_->allocator()->CreateResource(
      &allocationDesc,
      &ib_desc,
      D3D12_RESOURCE_STATE_GENERIC_READ,
      NULL,
      &alloc,
      __uuidof(ID3D12Resource),
      nullptr);
    if (FAILED(hr))
      return;

    // Copy index data for current frame
    if (i == geometry.cur_frame) {
      UINT8* pData;
      CD3DX12_RANGE readRange(0, 0);
      hr = alloc->GetResource()->Map(0, &readRange, reinterpret_cast<void**>(&pData));
      if (FAILED(hr))
        return;
      memcpy(pData, indices.data, indices.size);
      alloc->GetResource()->Unmap(0, nullptr);
    }

    // Initialize the index buffer view.
    frame.index_buffer_view.BufferLocation = alloc->GetResource()->GetGPUVirtualAddress();
    frame.index_buffer_view.Format = DXGI_FORMAT_R32_UINT;
    frame.index_buffer_view.SizeInBytes = indices.size;

    // Take ownership of alloc (index buffer resource)
    frame.index_buffer.Attach(alloc);
  }
  UL_GPU_COUNT(context_, geometry_created);
}

void GPUDriverD3D12::UpdateGeometry(uint32_t geometry_id,
  const VertexBuffer& vertices,
  const IndexBuffer& indices) {
  auto i = geometry_.find(geometry_id);
  if (i == geometry_.end()) {
    LogErrorOnce("GPUDriverD3D12::UpdateGeometry: geometry id doesn't exist.");
    return;
  }

  GeometryEntry& geometry = i->second;

  // Iterate current geometry frame, we buffer geometry uploads per-frame
  geometry.cur_frame = (geometry.cur_frame + 1) % GeometryEntry::num_frames;

  GeometryEntry::Frame& frame = geometry.frames[geometry.cur_frame];

  // Copy vertex data
  {
    ID3D12Resource* resource = frame.vertex_buffer->GetResource();
    UINT8* pData;
    CD3DX12_RANGE readRange(0, 0);
    resource->Map(0, &readRange, reinterpret_cast<void**>(&pData));
    memcpy(pData, vertices.data, vertices.size);
    resource->Unmap(0, nullptr);
  }

  // Copy index data
  {
    ID3D12Resource* resource = frame.index_buffer->GetResource();
    UINT8* pData;
    CD3DX12_RANGE readRange(0, 0);
    resource->Map(0, &readRange, reinterpret_cast<void**>(&pData));
    memcpy(pData, indices.data, indices.size);
    resource->Unmap(0, nullptr);
  }
  UL_GPU_COUNT(context_, geometry_updates);
  UL_GPU_COUNT_ADD(context_, geometry_upload_bytes, (uint64_t)vertices.size + indices.size);
}

void GPUDriverD3D12::DestroyGeometry(uint32_t geometry_id) {
  auto i = geometry_.find(geometry_id);
  if (i == geometry_.end())
    return;

  for (UINT id = 0; id < GPUContextD3D12::FrameCount; ++id) {
    GeometryEntry::Frame& frame = i->second.frames[id];
    if (frame.vertex_buffer) {
      context_->ReleaseWhenFrameComplete(std::move(frame.vertex_buffer));
      context_->ReleaseWhenFrameComplete(std::move(frame.index_buffer));
    }
  }

  geometry_.erase(i);
  UL_GPU_COUNT(context_, geometry_destroyed);
}

// Inherited from GPUDriver:

SwapChainD3D12* GPUDriverD3D12::current_swap_chain() const {
  if (!current_swap_chain_rb_id_)
    return nullptr;
  return context_->GetSwapChainByRenderBufferId(current_swap_chain_rb_id_);
}

void GPUDriverD3D12::BeginDrawing() {
  current_swap_chain_rb_id_ = 0;
}

void GPUDriverD3D12::EndDrawing() {
  // Transition any bound swap chain back buffer to PRESENT state
  if (auto* chain = current_swap_chain()) {
    auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
      chain->render_target(),
      D3D12_RESOURCE_STATE_RENDER_TARGET,
      D3D12_RESOURCE_STATE_PRESENT);
    context_->command_list()->ResourceBarrier(1, &barrier);
  }
  current_swap_chain_rb_id_ = 0;
}

void GPUDriverD3D12::BindTexture(uint8_t texture_unit,
  uint32_t texture_id) {
  auto i = textures_.find(texture_id);
  if (i == textures_.end()) {
    LogErrorOnce("GPUDriverD3D12::BindTexture: texture id doesn't exist.");
    return;
  }

  if (i->second.is_bound_render_target) {
    // Signal the resource that we are transitioning it for use in shader
    auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(i->second.texture->GetResource(),
      D3D12_RESOURCE_STATE_RENDER_TARGET,
      D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, 0);
    context_->command_list()->ResourceBarrier(1, &barrier);
    i->second.is_bound_render_target = false;
  }

  if (i->second.is_msaa_render_target && i->second.needs_resolve) {
    // Signal both resources that we are transitioning into MSAA resolve operation
    {
      D3D12_RESOURCE_BARRIER barriers[2] = {
          CD3DX12_RESOURCE_BARRIER::Transition(i->second.texture->GetResource(),
              D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RESOLVE_SOURCE),
          CD3DX12_RESOURCE_BARRIER::Transition(i->second.resolve_texture->GetResource(),
              D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RESOLVE_DEST)
      };
      context_->command_list()->ResourceBarrier(2, barriers);
    }

    context_->command_list()->ResolveSubresource(i->second.resolve_texture->GetResource(), 0, i->second.texture->GetResource(), 0, i->second.format);
    i->second.needs_resolve = false;

    // Signal both resources that we are transitioning for use in shader
    {
      D3D12_RESOURCE_BARRIER barriers[2] = {
          CD3DX12_RESOURCE_BARRIER::Transition(i->second.texture->GetResource(),
              D3D12_RESOURCE_STATE_RESOLVE_SOURCE, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE),
          CD3DX12_RESOURCE_BARRIER::Transition(i->second.resolve_texture->GetResource(),
              D3D12_RESOURCE_STATE_RESOLVE_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE)
      };
      context_->command_list()->ResourceBarrier(2, barriers);
    }
  }

  DescriptorHandle* texture_handle = nullptr;
  if (i->second.is_msaa_render_target)
    texture_handle = &i->second.resolve_texture_srv_handle;
  else
    texture_handle = &i->second.texture_srv_handle;

  // Cache handle so we can bind to descriptor table later in DrawGeometry
  if (texture_unit == 0)
    srv0_ = texture_handle;
  else if (texture_unit == 1)
    srv1_ = texture_handle;
  else if (texture_unit == 2)
    srv2_ = texture_handle;
  else if (texture_unit == 3)
    srv3_ = texture_handle;
  else
    LogErrorOnce("GPUDriverD3D12::BindTexture: texture unit out of range.");
}


void GPUDriverD3D12::BindRenderBuffer(uint32_t render_buffer_id) {
  // First check our local render target map (offscreen render targets)
  auto i = render_targets_.find(render_buffer_id);
  if (i != render_targets_.end()) {
    D3D12_CPU_DESCRIPTOR_HANDLE rtv_handle = i->second.rtv_handle.cpu_handle();
    UINT sample_count = 1;

    // We need to transition the resource state to a render target
    auto tex_entry = textures_.find(i->second.render_target_texture_id);
    if (tex_entry == textures_.end()) {
      LogErrorOnce("GPUDriverD3D12::BindRenderBuffer: texture id doesn't exist.");
      return;
    }

    // The pipeline state's render-target format must match the bound
    // texture (single-channel A8 targets back onto R8, not BGRA).
    context_->set_render_target_format(tex_entry->second.format);

    // Signal the resource that we are transitioning it for use as a render target
    if (!tex_entry->second.is_bound_render_target) {
      auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(tex_entry->second.texture->GetResource(),
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET, 0);
      context_->command_list()->ResourceBarrier(1, &barrier);
      tex_entry->second.is_bound_render_target = true;
    }

#if ENABLE_MSAA
    if (tex_entry->second.is_msaa_render_target) {
      tex_entry->second.needs_resolve = true;
      sample_count = 8;
    }
#endif

    bound_render_target_texture_id_ = i->second.render_target_texture_id;
    context_->set_sample_count(sample_count);
    context_->command_list()->OMSetRenderTargets(1, &rtv_handle, false, nullptr);
    return;
  }

  // Check swap chains for this render buffer id
  auto swap_chain = context_->GetSwapChainByRenderBufferId(render_buffer_id);
  if (swap_chain) {
    if (render_buffer_id != current_swap_chain_rb_id_) {
      // If we're switching from a different swap chain, transition the old one back to
      // PRESENT (skipped when that swap chain was destroyed with its window).
      if (auto* previous = current_swap_chain()) {
        auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
          previous->render_target(),
          D3D12_RESOURCE_STATE_RENDER_TARGET,
          D3D12_RESOURCE_STATE_PRESENT);
        context_->command_list()->ResourceBarrier(1, &barrier);
      }

      // Transition back buffer from PRESENT to RENDER_TARGET
      auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
        swap_chain->render_target(),
        D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET);
      context_->command_list()->ResourceBarrier(1, &barrier);
      current_swap_chain_rb_id_ = render_buffer_id;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE rtv_handle = swap_chain->render_target_view();
    bound_render_target_texture_id_ = 0;
    context_->set_render_target_format(DXGI_FORMAT_R8G8B8A8_UNORM);
    context_->set_sample_count(1);
    context_->command_list()->OMSetRenderTargets(1, &rtv_handle, false, nullptr);
    return;
  }

  LogErrorOnce("GPUDriverD3D12::BindRenderBuffer: render buffer id doesn't exist.");
}

void GPUDriverD3D12::Flush() {
  // The engine is re-targeting a render buffer whose texture pending draws
  // sampled (see CommandType::Flush). The per-resource state transitions this
  // driver already records (PIXEL_SHADER_RESOURCE <-> RENDER_TARGET around
  // every target bind and clear) are the barriers that order those accesses,
  // so no additional work is recorded here.
  // TODO: artifacts resembling this hazard have been reported on d3d12
  // stacks; if they reproduce here, split the command list at this point
  // (requires a submission path that does not reset the in-flight frame's
  // command allocator).
}

void GPUDriverD3D12::ClearRenderBuffer(uint32_t render_buffer_id) {
  UL_GPU_COUNT(context_, clears_requested);
  float color[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

  // Check local render target map first
  auto i = render_targets_.find(render_buffer_id);
  if (i != render_targets_.end()) {
    auto tex_entry = textures_.find(i->second.render_target_texture_id);
    if (tex_entry == textures_.end()) {
      LogErrorOnce("GPUDriverD3D12::ClearRenderBuffer: texture id doesn't exist.");
      return;
    }

    // Signal the resource that we are transitioning it for use as a render target
    if (!tex_entry->second.is_bound_render_target) {
      auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(tex_entry->second.texture->GetResource(),
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET, 0);
      context_->command_list()->ResourceBarrier(1, &barrier);
      tex_entry->second.is_bound_render_target = true;
    }

#if ENABLE_MSAA
    if (tex_entry->second.is_msaa_render_target)
      tex_entry->second.needs_resolve = true;
#endif

    context_->command_list()->ClearRenderTargetView(i->second.rtv_handle.cpu_handle(), color, 0, nullptr);
    return;
  }

  // Check swap chains
  auto swap_chain = context_->GetSwapChainByRenderBufferId(render_buffer_id);
  if (swap_chain) {
    // Ensure back buffer is in RENDER_TARGET state
    if (render_buffer_id != current_swap_chain_rb_id_) {
      // Un-transition the previous swap chain (skipped when it was destroyed with its
      // window).
      if (auto* previous = current_swap_chain()) {
        auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
          previous->render_target(),
          D3D12_RESOURCE_STATE_RENDER_TARGET,
          D3D12_RESOURCE_STATE_PRESENT);
        context_->command_list()->ResourceBarrier(1, &barrier);
      }

      auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
        swap_chain->render_target(),
        D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET);
      context_->command_list()->ResourceBarrier(1, &barrier);
      current_swap_chain_rb_id_ = render_buffer_id;
    }

    context_->command_list()->ClearRenderTargetView(swap_chain->render_target_view(), color, 0, nullptr);
    return;
  }

  LogErrorOnce("GPUDriverD3D12::ClearRenderBuffer: render buffer id doesn't exist.");
}

void GPUDriverD3D12::DestroyRenderBuffer(uint32_t render_buffer_id) {
  auto i = render_targets_.find(render_buffer_id);
  if (i == render_targets_.end())
    return;

  context_->ReleaseWhenFrameComplete(std::move(i->second.rtv_handle));
  render_targets_.erase(i);
}


void GPUDriverD3D12::DrawGeometry(uint32_t geometry_id,
  uint32_t indices_count,
  uint32_t indices_offset,
  const GPUState& state) {
  cbv0_ = nullptr;
  srv0_ = nullptr;
  srv1_ = nullptr;
  srv2_ = nullptr;
  srv3_ = nullptr;

  BindRenderBuffer(state.render_buffer_id);

  SetViewport((float)state.viewport_width, (float)state.viewport_height);

  // Never sample-bind the texture backing the bound render target:
  // transitioning it for sampling here would leave the OM target in a
  // non-RENDER_TARGET state and void the draw. The library already zeroes
  // such ids (a stale id can name the target after pooled render-texture
  // reuse), so this check is defense-in-depth.
  uint32_t rt_tex = bound_render_target_texture_id_;

  if (state.texture_1_id && state.texture_1_id != rt_tex)
    BindTexture(0, state.texture_1_id);

  if (state.texture_2_id && state.texture_2_id != rt_tex)
    BindTexture(1, state.texture_2_id);

  if (state.texture_3_id && state.texture_3_id != rt_tex)
    BindTexture(2, state.texture_3_id);

  if (state.texture_4_id && state.texture_4_id != rt_tex)
    BindTexture(3, state.texture_4_id);

  UpdateConstantBuffer(state);

  BindGeometry(geometry_id);

  context_->set_shader_type((ShaderType)state.shader_type);

  if (state.enable_blend) {
    context_->SetBlendState(
      static_cast<uint8_t>(state.blend_src_factor),
      static_cast<uint8_t>(state.blend_dst_factor),
      static_cast<uint8_t>(state.blend_equation)
    );
  } else {
    context_->DisableBlend();
  }

  if (state.enable_scissor) {
    CD3DX12_RECT scissor_rect(
      (LONG)(state.scissor_rect.left),
      (LONG)(state.scissor_rect.top),
      (LONG)(state.scissor_rect.right),
      (LONG)(state.scissor_rect.bottom));
    context_->command_list()->RSSetScissorRects(1, &scissor_rect);
  }
  else {
    CD3DX12_RECT scissor_rect(
      (LONG)(0),
      (LONG)(0),
      (LONG)(state.viewport_width),
      (LONG)(state.viewport_height));
    context_->command_list()->RSSetScissorRects(1, &scissor_rect);
  }

  D3D12_GPU_DESCRIPTOR_HANDLE table = context_->gpu_descriptor_ring_buffer()->StoreTable(cbv0_, srv0_, srv1_, srv2_, srv3_);
  context_->command_list()->SetGraphicsRootDescriptorTable(0, table);

  // A null PSO means CreateGraphicsPipelineState failed for this render state;
  // passing it to SetPipelineState faults inside D3D12Core, so drop the draw.
  auto pso = context_->pipeline_state();
  if (!pso.Get()) {
    UL_GPU_COUNT(context_, draws_dropped);
    return;
  }

  context_->command_list()->SetPipelineState(pso.Get());
  context_->command_list()->DrawIndexedInstanced(indices_count, 1, indices_offset, 0, 0);
  batch_count_++;
  UL_GPU_COUNT(context_, draws);
}

// Protected methods:

void GPUDriverD3D12::BindGeometry(uint32_t id) {
  auto i = geometry_.find(id);
  if (i == geometry_.end())
    return;

  GeometryEntry::Frame& geometry_frame = i->second.frames[i->second.cur_frame];

  context_->command_list()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
  context_->command_list()->IASetVertexBuffers(0, 1, &geometry_frame.vertex_buffer_view);
  context_->command_list()->IASetIndexBuffer(&geometry_frame.index_buffer_view);
}

void GPUDriverD3D12::SetViewport(float width, float height) {
  CD3DX12_VIEWPORT viewport(0.0f, 0.0f, width, height);
  context_->command_list()->RSSetViewports(1, &viewport);
}

void GPUDriverD3D12::UpdateConstantBuffer(const GPUState& state) {
  Matrix model_view_projection = ApplyProjection(state.transform, (float)state.viewport_width, (float)state.viewport_height);

  float screen_width = (float)state.viewport_width;
  float screen_height = (float)state.viewport_height;

  Uniforms uniforms;
  uniforms.State = { 0.0f, screen_width, screen_height, 1.0f };
  uniforms.Transform = DirectX::XMMATRIX(model_view_projection.GetMatrix4x4().data);
  uniforms.Integer4[0] = { state.uniform_integer[0], state.uniform_integer[1],
                           state.uniform_integer[2], state.uniform_integer[3] };
  uniforms.Integer4[1] = { state.uniform_integer[4], state.uniform_integer[5],
                           state.uniform_integer[6], state.uniform_integer[7] };
  uniforms.Scalar4[0] =
  { state.uniform_scalar[0], state.uniform_scalar[1], state.uniform_scalar[2], state.uniform_scalar[3] };
  uniforms.Scalar4[1] =
  { state.uniform_scalar[4], state.uniform_scalar[5], state.uniform_scalar[6], state.uniform_scalar[7] };
  for (size_t i = 0; i < 8; ++i)
    uniforms.Vector[i] = DirectX::XMFLOAT4(state.uniform_vector[i].x, state.uniform_vector[i].y,
                                           state.uniform_vector[i].z, state.uniform_vector[i].w);
  uniforms.ClipData = { (int)state.clip_size, 0, 0, 0 };
  for (size_t i = 0; i < state.clip_size; ++i)
    uniforms.Clip[i] = DirectX::XMMATRIX(state.clip[i].data);

  // Get a constant buffer for writing
  GPUContextD3D12::ConstantBuffer* cb = context_->GetConstantBufferForWriting();
  if (!cb)
    return;

  // Update data
  {
    ID3D12Resource* resource = cb->buffer_->GetResource();
    UINT8* pData;
    CD3DX12_RANGE readRange(0, 0);
    HRESULT hr = resource->Map(0, &readRange, reinterpret_cast<void**>(&pData));
    if (FAILED(hr))
      return;
    memcpy(pData, &uniforms, sizeof(Uniforms));
    resource->Unmap(0, nullptr);
  }

  // Cache handle so we can bind to descriptor table later in DrawGeometry
  cbv0_ = &cb->cbv_handle_;
}

void GPUDriverD3D12::UpdateTextureResource(ID3D12Resource* resource, RefPtr<Bitmap> bitmap, bool is_msaa) {
  // Ignore requests to update MSAA texture resources
  if (is_msaa)
    return;

  if (bitmap->IsEmpty()) {
    LogErrorOnce("GPUDriverD3D12::UpdateTextureResource: bitmap is empty.");
    return;
  }

  auto barrier_to_copy = CD3DX12_RESOURCE_BARRIER::Transition(resource, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_COPY_DEST);
  context_->command_list()->ResourceBarrier(1, &barrier_to_copy);

  const UINT64 uploadBufferSize = GetRequiredIntermediateSize(resource, 0, 1);

  D3D12_RESOURCE_DESC desc = CD3DX12_RESOURCE_DESC::Buffer(uploadBufferSize);

  D3D12MA::Allocation* upload_alloc = nullptr;
  D3D12MA::ALLOCATION_DESC allocationDesc = {};
  allocationDesc.HeapType = D3D12_HEAP_TYPE_UPLOAD;
  HRESULT hr = context_->allocator()->CreateResource(
    &allocationDesc,
    &desc,
    D3D12_RESOURCE_STATE_GENERIC_READ,
    NULL,
    &upload_alloc,
    __uuidof(ID3D12Resource),
    nullptr);
  if (FAILED(hr))
    return;

  auto pixels = bitmap->LockPixelsSafe();
  D3D12_SUBRESOURCE_DATA textureData = {};
  textureData.pData = pixels.data();
  textureData.RowPitch = bitmap->row_bytes();
  // size() is the true block-data size; for block-compressed formats the row
  // count is block-rows, so RowPitch * height would over-read the source.
  textureData.SlicePitch = (LONG_PTR)bitmap->size();
  UpdateSubresources(context_->command_list(), resource, upload_alloc->GetResource(), 0, 0, 1, &textureData);
  UL_GPU_COUNT(context_, texture_uploads);
  UL_GPU_COUNT_ADD(context_, texture_upload_bytes, (uint64_t)bitmap->size());

  auto barrier_to_shader = CD3DX12_RESOURCE_BARRIER::Transition(resource, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
  context_->command_list()->ResourceBarrier(1, &barrier_to_shader);

  ComPtr<D3D12MA::Allocation> upload_ptr;
  upload_ptr.Attach(upload_alloc);
  context_->ReleaseWhenFrameComplete(std::move(upload_ptr));
}

// Copies only `rect` of the bitmap into the resource: an upload buffer sized
// for the region's footprint, the rows repacked to the 256-byte pitch the copy
// engine requires, then one CopyTextureRegion at the rect's origin.
void GPUDriverD3D12::UpdateTextureRegion(ID3D12Resource* resource, RefPtr<Bitmap> bitmap,
                                         const IntRect& rect) {
  D3D12_RESOURCE_DESC region_desc = resource->GetDesc();
  region_desc.Width = rect.width();
  region_desc.Height = rect.height();

  D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint = {};
  UINT num_rows = 0;
  UINT64 row_size_bytes = 0;
  UINT64 total_bytes = 0;
  context_->device()->GetCopyableFootprints(&region_desc, 0, 1, 0, &footprint, &num_rows,
                                            &row_size_bytes, &total_bytes);

  D3D12_RESOURCE_DESC upload_desc = CD3DX12_RESOURCE_DESC::Buffer(total_bytes);
  D3D12MA::Allocation* upload_alloc = nullptr;
  D3D12MA::ALLOCATION_DESC allocation_desc = {};
  allocation_desc.HeapType = D3D12_HEAP_TYPE_UPLOAD;
  HRESULT hr = context_->allocator()->CreateResource(&allocation_desc, &upload_desc,
                                                     D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
                                                     &upload_alloc, __uuidof(ID3D12Resource),
                                                     nullptr);
  if (FAILED(hr))
    return;
  ComPtr<D3D12MA::Allocation> upload_ptr;
  upload_ptr.Attach(upload_alloc);

  uint8_t* mapped = nullptr;
  CD3DX12_RANGE no_read(0, 0);
  hr = upload_alloc->GetResource()->Map(0, &no_read, reinterpret_cast<void**>(&mapped));
  if (FAILED(hr))
    return;
  {
    auto pixels = bitmap->LockPixelsSafe();
    const uint8_t* src = static_cast<const uint8_t*>(pixels.data())
                         + (size_t)rect.top * bitmap->row_bytes()
                         + (size_t)rect.left * bitmap->bpp();
    for (UINT row = 0; row < num_rows; ++row) {
      memcpy(mapped + (size_t)row * footprint.Footprint.RowPitch,
             src + (size_t)row * bitmap->row_bytes(), (size_t)row_size_bytes);
    }
  }
  upload_alloc->GetResource()->Unmap(0, nullptr);

  auto barrier_to_copy = CD3DX12_RESOURCE_BARRIER::Transition(
      resource, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_COPY_DEST);
  context_->command_list()->ResourceBarrier(1, &barrier_to_copy);

  CD3DX12_TEXTURE_COPY_LOCATION dst(resource, 0);
  CD3DX12_TEXTURE_COPY_LOCATION src_location(upload_alloc->GetResource(), footprint);
  context_->command_list()->CopyTextureRegion(&dst, rect.left, rect.top, 0, &src_location,
                                              nullptr);
  UL_GPU_COUNT(context_, texture_uploads);
  UL_GPU_COUNT(context_, texture_uploads_partial);
  UL_GPU_COUNT_ADD(context_, texture_upload_bytes, (uint64_t)num_rows * row_size_bytes);

  auto barrier_to_shader = CD3DX12_RESOURCE_BARRIER::Transition(
      resource, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
  context_->command_list()->ResourceBarrier(1, &barrier_to_shader);

  context_->ReleaseWhenFrameComplete(std::move(upload_ptr));
}

Matrix GPUDriverD3D12::ApplyProjection(const Matrix4x4& transform, float screen_width, float screen_height) {
  Matrix transform_mat;
  transform_mat.Set(transform);

  Matrix result;
  result.SetOrthographicProjection(screen_width, screen_height, false);
  result.Transform(transform_mat);

  return result;
}

#if ULP_TESTING
RefPtr<Bitmap> GPUDriverD3D12::ReadbackTexture(uint32_t texture_id) {
  auto i = textures_.find(texture_id);
  if (i == textures_.end())
    return RefPtr<Bitmap>();

  TextureEntry& entry = i->second;
  if (!entry.texture)
    return RefPtr<Bitmap>();

  ID3D12Resource* tex_resource = entry.texture->GetResource();
  if (!tex_resource)
    return RefPtr<Bitmap>();

  D3D12_RESOURCE_DESC tex_desc = tex_resource->GetDesc();
  if (tex_desc.Format != DXGI_FORMAT_B8G8R8A8_UNORM)
    return RefPtr<Bitmap>();

  // Resolve MSAA into the single-sample resolve_texture, then copy from
  // there. After this block, source_resource is the texture we actually
  // copy out, in COPY_SOURCE state.
  ID3D12Resource* source_resource = nullptr;
  D3D12_RESOURCE_STATES source_initial_state = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
  bool source_is_msaa_resolve = false;

  if (entry.is_msaa_render_target) {
    if (!entry.resolve_texture)
      return RefPtr<Bitmap>();
    source_is_msaa_resolve = true;

    // Bring the MSAA target out of RENDER_TARGET if BindRenderBuffer left it
    // there; resolve_texture is normally PIXEL_SHADER_RESOURCE.
    std::vector<D3D12_RESOURCE_BARRIER> pre_resolve_barriers;
    if (entry.is_bound_render_target) {
      pre_resolve_barriers.push_back(CD3DX12_RESOURCE_BARRIER::Transition(
          entry.texture->GetResource(),
          D3D12_RESOURCE_STATE_RENDER_TARGET,
          D3D12_RESOURCE_STATE_RESOLVE_SOURCE));
      entry.is_bound_render_target = false;
    } else {
      pre_resolve_barriers.push_back(CD3DX12_RESOURCE_BARRIER::Transition(
          entry.texture->GetResource(),
          D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
          D3D12_RESOURCE_STATE_RESOLVE_SOURCE));
    }
    pre_resolve_barriers.push_back(CD3DX12_RESOURCE_BARRIER::Transition(
        entry.resolve_texture->GetResource(),
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
        D3D12_RESOURCE_STATE_RESOLVE_DEST));
    context_->command_list()->ResourceBarrier(
        static_cast<UINT>(pre_resolve_barriers.size()), pre_resolve_barriers.data());

    if (entry.needs_resolve) {
      context_->command_list()->ResolveSubresource(
          entry.resolve_texture->GetResource(), 0,
          entry.texture->GetResource(), 0,
          entry.format);
      entry.needs_resolve = false;
    }

    // Move the (single-sample) resolve_texture into COPY_SOURCE for our
    // CopyTextureRegion below, and shuttle the MSAA target back into a
    // shader-readable state.
    D3D12_RESOURCE_BARRIER post_resolve_barriers[2] = {
        CD3DX12_RESOURCE_BARRIER::Transition(
            entry.resolve_texture->GetResource(),
            D3D12_RESOURCE_STATE_RESOLVE_DEST,
            D3D12_RESOURCE_STATE_COPY_SOURCE),
        CD3DX12_RESOURCE_BARRIER::Transition(
            entry.texture->GetResource(),
            D3D12_RESOURCE_STATE_RESOLVE_SOURCE,
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE),
    };
    context_->command_list()->ResourceBarrier(2, post_resolve_barriers);

    source_resource = entry.resolve_texture->GetResource();
  } else {
    source_resource = entry.texture->GetResource();
    source_initial_state = entry.is_bound_render_target
        ? D3D12_RESOURCE_STATE_RENDER_TARGET
        : D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;

    auto barrier_to_copy = CD3DX12_RESOURCE_BARRIER::Transition(
        source_resource, source_initial_state, D3D12_RESOURCE_STATE_COPY_SOURCE);
    context_->command_list()->ResourceBarrier(1, &barrier_to_copy);
  }

  // Compute footprint and allocate readback buffer.
  D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint = {};
  UINT num_rows = 0;
  UINT64 row_size_bytes = 0;
  UINT64 total_bytes = 0;
  context_->device()->GetCopyableFootprints(&tex_desc, 0, 1, 0,
                                            &footprint, &num_rows, &row_size_bytes, &total_bytes);

  D3D12_RESOURCE_DESC readback_desc = CD3DX12_RESOURCE_DESC::Buffer(total_bytes);
  D3D12MA::ALLOCATION_DESC readback_alloc_desc = {};
  readback_alloc_desc.HeapType = D3D12_HEAP_TYPE_READBACK;

  D3D12MA::Allocation* readback_alloc_raw = nullptr;
  HRESULT hr = context_->allocator()->CreateResource(
      &readback_alloc_desc,
      &readback_desc,
      D3D12_RESOURCE_STATE_COPY_DEST,
      nullptr,
      &readback_alloc_raw,
      __uuidof(ID3D12Resource),
      nullptr);
  ComPtr<D3D12MA::Allocation> readback_alloc;
  readback_alloc.Attach(readback_alloc_raw);
  if (FAILED(hr) || !readback_alloc)
    return RefPtr<Bitmap>();

  ID3D12Resource* readback_buffer = readback_alloc->GetResource();

  CD3DX12_TEXTURE_COPY_LOCATION dst(readback_buffer, footprint);
  CD3DX12_TEXTURE_COPY_LOCATION src(source_resource, 0);
  context_->command_list()->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
  UL_GPU_COUNT(context_, readbacks);

  // Restore source state so subsequent draws find it where they expect.
  if (source_is_msaa_resolve) {
    auto barrier_back = CD3DX12_RESOURCE_BARRIER::Transition(
        source_resource,
        D3D12_RESOURCE_STATE_COPY_SOURCE,
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    context_->command_list()->ResourceBarrier(1, &barrier_back);
  } else {
    auto barrier_back = CD3DX12_RESOURCE_BARRIER::Transition(
        source_resource, D3D12_RESOURCE_STATE_COPY_SOURCE, source_initial_state);
    context_->command_list()->ResourceBarrier(1, &barrier_back);
  }

  // Submit synchronously; then ResetCommandList rolls the list back into
  // a recordable state without advancing the frame index.
  context_->ExecuteAndWait();

  // Map and copy out.
  void* mapped_data = nullptr;
  D3D12_RANGE read_range = { 0, static_cast<SIZE_T>(total_bytes) };
  hr = readback_buffer->Map(0, &read_range, &mapped_data);
  if (FAILED(hr) || !mapped_data)
    return RefPtr<Bitmap>();

  const uint32_t w = static_cast<uint32_t>(tex_desc.Width);
  const uint32_t h = tex_desc.Height;
  const uint32_t row_bytes = w * 4;

  RefPtr<Bitmap> bitmap = Bitmap::Create(w, h, BitmapFormat::BGRA8_UNORM_SRGB);
  if (bitmap) {
    void* dst_pixels = bitmap->LockPixels();
    const uint32_t dst_row_bytes = bitmap->row_bytes();
    const uint8_t* src_pixels = static_cast<const uint8_t*>(mapped_data);
    for (uint32_t y = 0; y < h; ++y) {
      memcpy(static_cast<uint8_t*>(dst_pixels) + y * dst_row_bytes,
             src_pixels + y * footprint.Footprint.RowPitch,
             row_bytes);
    }
    bitmap->UnlockPixels();
  }

  D3D12_RANGE write_range = { 0, 0 };
  readback_buffer->Unmap(0, &write_range);

  return bitmap;
}

bool GPUDriverD3D12::GetDriverCounters(GPUDriverCounters& counters) {
  counters = GPUDriverCounters();
  const GPUActivityCountersD3D12& c = context_->counters();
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

}  // namespace ultralight::platform

#endif
