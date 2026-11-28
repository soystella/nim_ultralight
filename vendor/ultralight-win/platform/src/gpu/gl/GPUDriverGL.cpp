#include <Platform/gpu/gl/GPUDriverGL.h>
#include <Platform/gpu/gl/GPUContextGL.h>
#include <cstring>
#include <iostream>
#include <sstream>
// Include generated GLSL shader headers
#include "glsl/shaders.h"


// A driver failure is logged once and the call returns; it never takes the
// host process down (the previous form blocked on stdin and exited).
#define FATAL(x) { std::ostringstream _msg; _msg << "GPUDriverGL: " << x; \
  ultralight::platform::GPUDriver::LogErrorOnce(_msg.str().c_str()); }


inline char const* glErrorString(GLenum const err) noexcept
{
  switch (err)
  {
  // OpenGL 2.0+ Errors:
  case GL_NO_ERROR: return "GL_NO_ERROR";
  case GL_INVALID_ENUM: return "GL_INVALID_ENUM";
  case GL_INVALID_VALUE: return "GL_INVALID_VALUE";
  case GL_INVALID_OPERATION: return "GL_INVALID_OPERATION";
  case GL_STACK_OVERFLOW: return "GL_STACK_OVERFLOW";
  case GL_STACK_UNDERFLOW: return "GL_STACK_UNDERFLOW";
  case GL_OUT_OF_MEMORY: return "GL_OUT_OF_MEMORY";
  // OpenGL 3.0+ Errors
  case GL_INVALID_FRAMEBUFFER_OPERATION: return "GL_INVALID_FRAMEBUFFER_OPERATION";
  default: return "UNKNOWN ERROR";
  }
}

inline std::string GetShaderLog(GLuint shader_id) {
  GLint length, result;
  glGetShaderiv(shader_id, GL_INFO_LOG_LENGTH, &length);
  std::string str(length, ' ');
  glGetShaderInfoLog(shader_id, (GLsizei)str.length(), &result, &str[0]);
  return str;
}

inline std::string GetProgramLog(GLuint program_id) {
  GLint length, result;
  glGetProgramiv(program_id, GL_INFO_LOG_LENGTH, &length);
  std::string str(length, ' ');
  glGetProgramInfoLog(program_id, (GLsizei)str.length(), &result, &str[0]);
  return str;
}

static GLuint LoadShaderFromSource(GLenum shader_type, const char* source, const char* filename) {
  GLint compileStatus;
  GLuint shader_id = glCreateShader(shader_type);
  glShaderSource(shader_id, 1, &source, NULL);
  glCompileShader(shader_id);
  glGetShaderiv(shader_id, GL_COMPILE_STATUS, &compileStatus);
  if (compileStatus == GL_FALSE)
    FATAL("Unable to compile shader. Filename: " << filename << "\n\tError:"
      << glErrorString(glGetError()) << "\n\tLog: " << GetShaderLog(shader_id))
    return shader_id;
}

#ifdef _DEBUG
#define CHECK_GL()  {if (GLenum err = glGetError()) FATAL(glErrorString(err)) }                                                     
#else
#define CHECK_GL()
#endif   

namespace ultralight::platform {

// Map platform-agnostic BlendFactor enum to OpenGL blend constants
static GLenum MapBlendFactor(BlendFactor factor) {
  switch (factor) {
  case BlendFactor::Zero:             return GL_ZERO;
  case BlendFactor::One:              return GL_ONE;
  case BlendFactor::SrcColor:         return GL_SRC_COLOR;
  case BlendFactor::InvSrcColor:      return GL_ONE_MINUS_SRC_COLOR;
  case BlendFactor::SrcAlpha:         return GL_SRC_ALPHA;
  case BlendFactor::InvSrcAlpha:      return GL_ONE_MINUS_SRC_ALPHA;
  case BlendFactor::DestColor:        return GL_DST_COLOR;
  case BlendFactor::InvDestColor:     return GL_ONE_MINUS_DST_COLOR;
  case BlendFactor::DestAlpha:        return GL_DST_ALPHA;
  case BlendFactor::InvDestAlpha:     return GL_ONE_MINUS_DST_ALPHA;
  case BlendFactor::SrcAlphaSaturate: return GL_SRC_ALPHA_SATURATE;
  default:                            return GL_ONE;
  }
}

// Map platform-agnostic BlendEquation enum to OpenGL blend operation
static GLenum MapBlendEquation(BlendEquation equation) {
  switch (equation) {
  case BlendEquation::Add:         return GL_FUNC_ADD;
  case BlendEquation::Subtract:    return GL_FUNC_SUBTRACT;
  case BlendEquation::RevSubtract: return GL_FUNC_REVERSE_SUBTRACT;
  case BlendEquation::Min:         return GL_MIN;
  case BlendEquation::Max:         return GL_MAX;
  default:                         return GL_FUNC_ADD;
  }
}

GPUDriverGL::GPUDriverGL(GPUContextGL* context) : context_(context) {
  glGenBuffers(1, &ubo_id_);
  glBindBuffer(GL_UNIFORM_BUFFER, ubo_id_);
  glBufferData(GL_UNIFORM_BUFFER, sizeof(Uniforms), nullptr, GL_DYNAMIC_DRAW);
  glBindBuffer(GL_UNIFORM_BUFFER, 0);
  CHECK_GL();
}

GPUDriverGL::~GPUDriverGL() {
  if (ubo_id_)
    glDeleteBuffers(1, &ubo_id_);
}

// Whether `format` is one of the typed data-page formats (raw numeric texels
// read with texelFetch). Integer textures are incomplete under LINEAR
// filtering and glGenerateMipmap is an INVALID_OPERATION on them, so all
// three formats stay NEAREST with no mipmaps (they are only ever read at
// LOD 0 by texel address).
static bool IsDataPageFormat(BitmapFormat format) {
  return format == BitmapFormat::RGBA16F || format == BitmapFormat::RGBA16UI
      || format == BitmapFormat::RGBA32F;
}

// glTexImage2D arguments for a typed data-page format.
static void GLDataPageFormat(BitmapFormat format, GLint& internal_format, GLenum& gl_format,
                             GLenum& gl_type) {
  if (format == BitmapFormat::RGBA16F) {
    internal_format = GL_RGBA16F;
    gl_format = GL_RGBA;
    gl_type = GL_HALF_FLOAT;
  } else if (format == BitmapFormat::RGBA16UI) {
    internal_format = GL_RGBA16UI;
    gl_format = GL_RGBA_INTEGER;
    gl_type = GL_UNSIGNED_SHORT;
  } else {
    internal_format = GL_RGBA32F;
    gl_format = GL_RGBA;
    gl_type = GL_FLOAT;
  }
}

static bool GLCompressedInternalFormat(BitmapFormat format, GLenum& out) {
  switch (format) {
    case BitmapFormat::BC1_UNORM: out = GL_COMPRESSED_RGBA_S3TC_DXT1_EXT; return true;
    case BitmapFormat::BC2_UNORM: out = GL_COMPRESSED_RGBA_S3TC_DXT3_EXT; return true;
    case BitmapFormat::BC3_UNORM: out = GL_COMPRESSED_RGBA_S3TC_DXT5_EXT; return true;
    case BitmapFormat::BC7_UNORM: out = GL_COMPRESSED_RGBA_BPTC_UNORM; return true;
    default: return false;
  }
}

static bool GLHasExtension(const char* name) {
  GLint num = 0;
  glGetIntegerv(GL_NUM_EXTENSIONS, &num);
  for (GLint i = 0; i < num; ++i) {
    const GLubyte* ext = glGetStringi(GL_EXTENSIONS, (GLuint)i);
    if (ext && std::string(reinterpret_cast<const char*>(ext)) == name)
      return true;
  }
  return false;
}

// Upload a block-compressed bitmap as the top mip of the currently bound 2D
// texture. Compressed uploads ignore GL_UNPACK_ROW_LENGTH (the data is tightly
// packed) and cannot be mipmapped, so neither is touched here. Returns false
// for an unrecognized compressed format so the caller can bail gracefully
// rather than aborting.
static bool GLUploadCompressedTexture(RefPtr<Bitmap> bitmap) {
  GLenum internal_format;
  if (!GLCompressedInternalFormat(bitmap->format(), internal_format))
    return false;
  auto pixels = bitmap->LockPixelsSafe();
  glCompressedTexImage2D(GL_TEXTURE_2D, 0, internal_format, bitmap->width(),
    bitmap->height(), 0, (GLsizei)bitmap->size(), pixels.data());
  return true;
}

void GPUDriverGL::CreateTexture(uint32_t texture_id,
  RefPtr<Bitmap> bitmap, uint32_t flags) {
  if (flags & kGPUTextureFlag_RenderTarget) {
    CreateFBOTexture(texture_id, bitmap, (flags & kGPUTextureFlag_Antialiased) != 0);
    return;
  }

  TextureEntry& entry = texture_map[texture_id];
  entry.bytes = bitmap->size();
  glGenTextures(1, &entry.tex_id);
  glActiveTexture(GL_TEXTURE0 + 0);
  glBindTexture(GL_TEXTURE_2D, entry.tex_id);
  CHECK_GL();
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  CHECK_GL();
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  if (bitmap->is_compressed()) {
    if (!GLUploadCompressedTexture(bitmap))
      FATAL("Unhandled compressed texture format: " << (int)bitmap->format());
    CHECK_GL();
    return;
  }
  glPixelStorei(GL_UNPACK_ROW_LENGTH, bitmap->row_bytes() / bitmap->bpp());
  CHECK_GL();
  if (bitmap->format() == BitmapFormat::A8_UNORM) {
    auto pixels = bitmap->LockPixelsSafe();
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, bitmap->width(), bitmap->height(), 0,
      GL_RED, GL_UNSIGNED_BYTE, pixels.data());
    // GL_R8 stores data in .r, but HLSL A8_UNORM reads .a — set up swizzle to match
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_R, GL_ZERO);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_G, GL_ZERO);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_B, GL_ZERO);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_A, GL_RED);
  } else if (bitmap->format() == BitmapFormat::RG8_UNORM) {
    auto pixels = bitmap->LockPixelsSafe();
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RG8, bitmap->width(), bitmap->height(), 0,
      GL_RG, GL_UNSIGNED_BYTE, pixels.data());
  } else if (bitmap->format() == BitmapFormat::BGRA8_UNORM_SRGB) {
    auto pixels = bitmap->LockPixelsSafe();
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, bitmap->width(), bitmap->height(), 0,
      GL_BGRA, GL_UNSIGNED_BYTE, pixels.data());
  } else if (IsDataPageFormat(bitmap->format())) {
    GLint internal_format;
    GLenum gl_format, gl_type;
    GLDataPageFormat(bitmap->format(), internal_format, gl_format, gl_type);
    auto pixels = bitmap->LockPixelsSafe();
    glTexImage2D(GL_TEXTURE_2D, 0, internal_format, bitmap->width(), bitmap->height(), 0,
      gl_format, gl_type, pixels.data());
    entry.is_data_page = true;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  } else {
    FATAL("Unhandled texture format: " << (int)bitmap->format())
  }

  // No mip chain: every sampled texture is bound with GL_LINEAR, which reads
  // level 0 only, so generated mips would cost upload time and memory for
  // nothing.
  CHECK_GL();
}

// The pixel-transfer format and type for an uncompressed sampled texture.
static bool GLUploadFormat(BitmapFormat format, GLenum& gl_format, GLenum& gl_type) {
  GLint internal_format;
  switch (format) {
  case BitmapFormat::A8_UNORM:
    gl_format = GL_RED;
    gl_type = GL_UNSIGNED_BYTE;
    return true;
  case BitmapFormat::RG8_UNORM:
    gl_format = GL_RG;
    gl_type = GL_UNSIGNED_BYTE;
    return true;
  case BitmapFormat::BGRA8_UNORM_SRGB:
    gl_format = GL_BGRA;
    gl_type = GL_UNSIGNED_BYTE;
    return true;
  default:
    if (IsDataPageFormat(format)) {
      GLDataPageFormat(format, internal_format, gl_format, gl_type);
      return true;
    }
    return false;
  }
}

// Uploads only the dirty rect through glTexSubImage2D; the row length set
// from the bitmap's stride lets the source pointer start inside a row.
void GPUDriverGL::UpdateTexture(uint32_t texture_id,
  RefPtr<Bitmap> bitmap, const IntRect& dirty_rect) {
  glActiveTexture(GL_TEXTURE0 + 0);
  TextureEntry& entry = texture_map[texture_id];
  glBindTexture(GL_TEXTURE_2D, entry.tex_id);
  CHECK_GL();
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

  if (bitmap->is_compressed()) {
    if (!GLUploadCompressedTexture(bitmap))
      FATAL("Unhandled compressed texture format: " << (int)bitmap->format());
    CHECK_GL();
    return;
  }
  if (bitmap->IsEmpty())
    return;

  IntRect full = { 0, 0, (int)bitmap->width(), (int)bitmap->height() };
  IntRect rect = dirty_rect.IsValid() ? dirty_rect.Intersect(full) : full;
  if (!rect.IsValid())
    return;

  GLenum gl_format, gl_type;
  if (!GLUploadFormat(bitmap->format(), gl_format, gl_type)) {
    FATAL("Unhandled texture format: " << (int)bitmap->format());
    return;
  }

  glPixelStorei(GL_UNPACK_ROW_LENGTH, bitmap->row_bytes() / bitmap->bpp());
  auto pixels = bitmap->LockPixelsSafe();
  const uint8_t* src = static_cast<const uint8_t*>(pixels.data())
                       + (size_t)rect.top * bitmap->row_bytes()
                       + (size_t)rect.left * bitmap->bpp();
  glTexSubImage2D(GL_TEXTURE_2D, 0, rect.left, rect.top, rect.width(), rect.height(),
                  gl_format, gl_type, src);
  CHECK_GL();
}

void GPUDriverGL::GetDeviceCaps(GPUDeviceCaps& caps) {
  // S3TC (BC1-BC3) and BPTC (BC7) are independent extensions; a context can
  // expose one without the other.
  if (GLHasExtension("GL_EXT_texture_compression_s3tc"))
    caps.compressed_formats |= kGPUCompressedFormat_BC1_BC3;
  if (GLHasExtension("GL_ARB_texture_compression_bptc"))
    caps.compressed_formats |= kGPUCompressedFormat_BC7;

  // Multisample textures are core since 3.2; the sample count matches the
  // antialiased render targets CreateTexture allocates.
  if (context_->msaa_enabled()) {
    caps.supports_msaa = 1;
    caps.max_msaa_samples = 4;
  }

  GLint max_texture_size = 0;
  glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_texture_size);
  if (max_texture_size > 0)
    caps.max_texture_dimension = static_cast<uint32_t>(max_texture_size);

  // Framebuffer contents persist between frames (cleared only on an explicit clear),
  // so redrawing part of a View target costs what the drawn area costs.
  caps.supports_partial_redraw = 1;
}

bool GPUDriverGL::GetMemoryStats(GPUMemoryStats& stats) {
  stats = GPUMemoryStats();

  for (auto& i : texture_map) {
    auto& entry = i.second;
    if (entry.is_render_target) {
      stats.render_target_bytes += entry.bytes;
      ++stats.render_target_count;
    } else {
      stats.texture_bytes += entry.bytes;
      ++stats.texture_count;
    }
  }

  for (auto& i : geometry_map) {
    stats.geometry_bytes += i.second.bytes;
    ++stats.geometry_count;
  }

  context_->GetSwapChainStats(stats.swap_chain_bytes, stats.swap_chain_count);

  if (ubo_id_)
    stats.transient_bytes = sizeof(Uniforms);

  // GL has no per-process usage or budget; those fields stay zero. The
  // adapter figures come from the context's own strings and, where the
  // driver exposes it, the NVX memory-info extension (whole-system totals,
  // kilobytes).
  MakeDrawContextCurrent();
  if (const GLubyte* renderer = glGetString(GL_RENDERER)) {
    std::strncpy(stats.adapter_description, (const char*)renderer,
                 sizeof(stats.adapter_description) - 1);
  }
  if (GLHasExtension("GL_NVX_gpu_memory_info")) {
    constexpr GLenum kDedicatedVidmemNVX = 0x9047;
    GLint dedicated_kb = 0;
    glGetIntegerv(kDedicatedVidmemNVX, &dedicated_kb);
    if (dedicated_kb > 0)
      stats.adapter_video_memory_bytes = (uint64_t)dedicated_kb * 1024;
  }
  while (glGetError() != GL_NO_ERROR) {
  }

  return true;
}

void GPUDriverGL::BindTexture(uint8_t texture_unit, uint32_t texture_id) {
  glActiveTexture(GL_TEXTURE0 + texture_unit);
  BindUltralightTexture(texture_id);
  // Data pages must keep NEAREST: re-applying LINEAR here would make an
  // integer texture incomplete (texelFetch would return zeros).
  GLint filter = texture_map[texture_id].is_data_page ? GL_NEAREST : GL_LINEAR;
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
  CHECK_GL();
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  CHECK_GL();
}

void GPUDriverGL::DestroyTexture(uint32_t texture_id) {
  TextureEntry& entry = texture_map[texture_id];
  glDeleteTextures(1, &entry.tex_id);
  CHECK_GL();
  if (entry.msaa_tex_id)
    glDeleteTextures(1, &entry.msaa_tex_id);
  CHECK_GL();
  texture_map.erase(texture_id);
}

void GPUDriverGL::CreateRenderBuffer(uint32_t render_buffer_id,
  const RenderBuffer& buffer) {
  if (render_buffer_id == 0) {
    FATAL("CreateRenderBuffer: id 0 is reserved for the window backbuffer.");
    return;
  }

  RenderBufferEntry& entry = render_buffer_map[render_buffer_id];
  entry.texture_id = buffer.texture_id;

  TextureEntry& textureEntry = texture_map[buffer.texture_id];
  textureEntry.render_buffer_id = render_buffer_id;

  // We don't actually create FBOs here-- they are lazily-created
  // for each active window during BindRenderBuffer (this is because
  // FBOs are not shared between contexts in GL 3.2)
}

void GPUDriverGL::BindRenderBuffer(uint32_t render_buffer_id) {
  // A window's default framebuffer is only reachable through its own GL
  // context, so a registered window id switches context as part of the bind.
  bound_render_target_texture_id_ = 0;

  if (GLFWwindow* window = context_->GetWindowByRenderBufferId(render_buffer_id)) {
    glfwMakeContextCurrent(window);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return;
  }

  if (render_buffer_id == 0) {
    // Id '0' remains the legacy alias for the CURRENT window's backbuffer.
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return;
  }

  CreateFBOIfNeededForActiveContext(render_buffer_id);

  RenderBufferEntry& entry = render_buffer_map[render_buffer_id];
  bound_render_target_texture_id_ = entry.texture_id;

  auto i = entry.fbo_map.find(glfwGetCurrentContext());
  if (i == entry.fbo_map.end())
    return;

  auto& fbo_entry = i->second;

  // Multisampling is a per-target property (the same rule as the D3D and
  // Metal drivers): only a target created antialiased has a multisample
  // FBO, draws land there, and the single-sample FBO receives the resolve.
  // Every other target draws into its single-sample FBO directly. Keying
  // this on the context's flag instead bound FBO 0 (the window's own
  // backbuffer) for single-sample targets.
  if (fbo_entry.msaa_fbo_id) {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_entry.msaa_fbo_id);
    fbo_entry.needs_resolve = true;
  } else {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_entry.fbo_id);
  }

  CHECK_GL();
}

void GPUDriverGL::ClearRenderBuffer(uint32_t render_buffer_id) {
  // A window-backbuffer id switches to its own context inside BindRenderBuffer;
  // offscreen buffers bind FBOs in the active window's context.
  if (!context_->GetWindowByRenderBufferId(render_buffer_id))
    MakeDrawContextCurrent();

  BindRenderBuffer(render_buffer_id);
  glDisable(GL_SCISSOR_TEST);
  CHECK_GL();
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  CHECK_GL();
  glClear(GL_COLOR_BUFFER_BIT);
  CHECK_GL();
}

void GPUDriverGL::Flush() {
  MakeDrawContextCurrent();

  // GL orders same-context access by spec, but the engine is about to
  // re-target a texture that pending draws still sample (see
  // CommandType::Flush); submit the pending work so driver stacks that lose
  // that ordering on target/sample/target alternation cannot reorder it.
  glFlush();
  CHECK_GL();
}

void GPUDriverGL::DestroyRenderBuffer(uint32_t render_buffer_id) {
  if (render_buffer_id == 0)
    return;

  auto previous_context = glfwGetCurrentContext();
  
  RenderBufferEntry& entry = render_buffer_map[render_buffer_id];
  for (auto i = entry.fbo_map.begin(); i != entry.fbo_map.end(); ++i) {
    auto context = i->first;
    auto fbo_entry = i->second;
    glfwMakeContextCurrent(context);
    glDeleteFramebuffers(1, &fbo_entry.fbo_id);
    CHECK_GL();
    if (fbo_entry.msaa_fbo_id)
      glDeleteFramebuffers(1, &fbo_entry.msaa_fbo_id);
    CHECK_GL();
  }

  CHECK_GL();
  render_buffer_map.erase(render_buffer_id);

  glfwMakeContextCurrent(previous_context);
}

void GPUDriverGL::CreateGeometry(uint32_t geometry_id,
  const VertexBuffer& vertices,
  const IndexBuffer& indices) {

  GeometryEntry geometry;
  geometry.vertex_format = vertices.format;
  geometry.bytes = (uint64_t)vertices.size + (uint64_t)indices.size;

  glGenBuffers(1, &geometry.vbo_vertices);
  glBindBuffer(GL_ARRAY_BUFFER, geometry.vbo_vertices);
  glBufferData(GL_ARRAY_BUFFER, vertices.size, vertices.data, GL_DYNAMIC_DRAW);
  CHECK_GL();

  glGenBuffers(1, &geometry.vbo_indices);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, geometry.vbo_indices);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size, indices.data,
    GL_STATIC_DRAW);
  CHECK_GL();

  geometry_map[geometry_id] = geometry;
}

void GPUDriverGL::UpdateGeometry(uint32_t geometry_id,
  const VertexBuffer& vertices,
  const IndexBuffer& indices) {

  auto it = geometry_map.find(geometry_id);
  if (it == geometry_map.end()) {
    FATAL("UpdateGeometry: geometry id doesn't exist.");
    return;
  }
  GeometryEntry& geometry = it->second;
  geometry.bytes = (uint64_t)vertices.size + (uint64_t)indices.size;
  CHECK_GL();
  glBindBuffer(GL_ARRAY_BUFFER, geometry.vbo_vertices);
  glBufferData(GL_ARRAY_BUFFER, vertices.size, vertices.data, GL_DYNAMIC_DRAW);
  CHECK_GL();
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, geometry.vbo_indices);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size, indices.data, GL_STATIC_DRAW);
  CHECK_GL();
  CHECK_GL();

}

void GPUDriverGL::DrawGeometry(uint32_t geometry_id,
  uint32_t indices_count,
  uint32_t indices_offset,
  const GPUState& state) {

  MakeDrawContextCurrent();

  if (programs_.empty())
    LoadPrograms();

  BindRenderBuffer(state.render_buffer_id);

  SetViewport(state.viewport_width, state.viewport_height);

  GeometryEntry& geometry = geometry_map[geometry_id];
  SelectProgram((ProgramType)state.shader_type);
  UpdateUniforms(state);
  
  CHECK_GL();

  CreateVAOIfNeededForActiveContext(geometry_id);
  auto vao_entry = geometry.vao_map[glfwGetCurrentContext()];
  glBindVertexArray(vao_entry);
  CHECK_GL();

  // Sampling the bound target's own texture while it is the draw target is
  // undefined. The library already zeroes such ids (a stale id can name the
  // target after pooled render-texture reuse), so this skip is
  // defense-in-depth, as in the D3D drivers.
  const uint32_t texture_ids[4] = { state.texture_1_id, state.texture_2_id,
                                    state.texture_3_id, state.texture_4_id };
  for (uint8_t unit = 0; unit < 4; ++unit) {
    if (unit == 3 && !texture_ids[unit])
      continue;
    if (texture_ids[unit] && texture_ids[unit] == bound_render_target_texture_id_)
      continue;
    BindTexture(unit, texture_ids[unit]);
  }

  CHECK_GL();

  if (state.enable_scissor) {
    glEnable(GL_SCISSOR_TEST);
    const IntRect& r = state.scissor_rect;
    // Offscreen targets are drawn y-flipped, so engine rows are GL rows; a
    // window backbuffer keeps GL's bottom-left origin.
    const int y = IsWindowBackbuffer(state.render_buffer_id)
                      ? (int)state.viewport_height - r.bottom : r.top;
    glScissor(r.left, y, (r.right - r.left), (r.bottom - r.top));
  } else {
    glDisable(GL_SCISSOR_TEST);
  }

  if (state.enable_blend) {
    glEnable(GL_BLEND);
    glBlendFunc(MapBlendFactor(state.blend_src_factor),
                MapBlendFactor(state.blend_dst_factor));
    glBlendEquation(MapBlendEquation(state.blend_equation));
  } else {
    glDisable(GL_BLEND);
  }
  CHECK_GL();
  glDrawElements(GL_TRIANGLES, indices_count, GL_UNSIGNED_INT,
    (GLvoid*)(indices_offset * sizeof(unsigned int)));
  CHECK_GL();
  glBindVertexArray(0);

  batch_count_++;

  CHECK_GL();
}

void GPUDriverGL::DestroyGeometry(uint32_t geometry_id) {
  GeometryEntry& geometry = geometry_map[geometry_id];
  CHECK_GL();
  glDeleteBuffers(1, &geometry.vbo_indices);
  glDeleteBuffers(1, &geometry.vbo_vertices);
  CHECK_GL();

  auto previous_context = glfwGetCurrentContext();

  for (auto i = geometry.vao_map.begin(); i != geometry.vao_map.end(); ++i) {
    auto context = i->first;
    auto vao_entry = i->second;
    glfwMakeContextCurrent(context);
    glDeleteVertexArrays(1, &vao_entry);
    CHECK_GL();
  }

  CHECK_GL();
  geometry_map.erase(geometry_id);

  glfwMakeContextCurrent(previous_context);
}

void GPUDriverGL::DrawCommandList() {
  if (command_list_.empty())
    return;

  MakeDrawContextCurrent();

  CHECK_GL();

  batch_count_ = 0;

  glDisable(GL_SCISSOR_TEST);
  glDisable(GL_DEPTH_TEST);
  glDepthFunc(GL_NEVER);

  CHECK_GL();

  for (auto i = command_list_.begin(); i != command_list_.end(); ++i) {
    switch (i->command_type) {
    case CommandType::DrawGeometry:
      DrawGeometry(i->geometry_id, i->indices_count, i->indices_offset, i->gpu_state);
      break;
    case CommandType::ClearRenderBuffer:
      ClearRenderBuffer(i->gpu_state.render_buffer_id);
      break;
    case CommandType::Flush:
      Flush();
      break;
    };
  }

  command_list_.clear();
  glDisable(GL_SCISSOR_TEST);

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  CHECK_GL();
}

void GPUDriverGL::BindUltralightTexture(uint32_t ultralight_texture_id) {
  TextureEntry& entry = texture_map[ultralight_texture_id];
  ResolveIfNeeded(entry.render_buffer_id);
  glBindTexture(GL_TEXTURE_2D, entry.tex_id);
  CHECK_GL();
}

void GPUDriverGL::LoadPrograms(void) {
  LoadProgram(ultralight::ShaderType::Fill);
  LoadProgram(ultralight::ShaderType::FillPath);
  LoadProgram(ultralight::ShaderType::FilterBasic);
  LoadProgram(ultralight::ShaderType::FilterBlur);
  LoadProgram(ultralight::ShaderType::FilterDropShadow);
  LoadProgram(ultralight::ShaderType::FillPhoton);
  LoadProgram(ultralight::ShaderType::FillPhotonGrid);
}

void GPUDriverGL::DestroyPrograms(void) {
  glUseProgram(0);
  for (auto i = programs_.begin(); i != programs_.end(); i++) {
    ProgramEntry& prog = i->second;
    glDetachShader(prog.program_id, prog.vert_shader_id);
    glDetachShader(prog.program_id, prog.frag_shader_id);
    glDeleteShader(prog.vert_shader_id);
    glDeleteShader(prog.frag_shader_id);
    glDeleteProgram(prog.program_id);
  }
  programs_.clear();
}

void GPUDriverGL::LoadProgram(ProgramType type) {
  ProgramEntry prog;
  
  // Map shader types to vertex and fragment shaders
  switch (type) {
    case ShaderType::Fill:
      prog.vert_shader_id = LoadShaderFromSource(GL_VERTEX_SHADER,
        vertex_quad_vs_source, "vertex_quad.vs");
      prog.frag_shader_id = LoadShaderFromSource(GL_FRAGMENT_SHADER,
        fill_fs_source, "fill.fs");
      break;
    case ShaderType::FillPath:
      prog.vert_shader_id = LoadShaderFromSource(GL_VERTEX_SHADER,
        vertex_path_vs_source, "vertex_path.vs");
      prog.frag_shader_id = LoadShaderFromSource(GL_FRAGMENT_SHADER,
        fill_path_fs_source, "fill_path.fs");
      break;
    case ShaderType::FilterBasic:
      prog.vert_shader_id = LoadShaderFromSource(GL_VERTEX_SHADER,
        vertex_quad_vs_source, "vertex_quad.vs");
      prog.frag_shader_id = LoadShaderFromSource(GL_FRAGMENT_SHADER,
        filter_basic_fs_source, "filter_basic.fs");
      break;
    case ShaderType::FilterBlur:
      prog.vert_shader_id = LoadShaderFromSource(GL_VERTEX_SHADER,
        vertex_quad_vs_source, "vertex_quad.vs");
      prog.frag_shader_id = LoadShaderFromSource(GL_FRAGMENT_SHADER,
        filter_blur_fs_source, "filter_blur.fs");
      break;
    case ShaderType::FilterDropShadow:
      prog.vert_shader_id = LoadShaderFromSource(GL_VERTEX_SHADER,
        vertex_quad_vs_source, "vertex_quad.vs");
      prog.frag_shader_id = LoadShaderFromSource(GL_FRAGMENT_SHADER,
        filter_dropshadow_fs_source, "filter_dropshadow.fs");
      break;
    case ShaderType::FillPhoton:
      prog.vert_shader_id = LoadShaderFromSource(GL_VERTEX_SHADER,
        vertex_quad_vs_source, "vertex_quad.vs");
      prog.frag_shader_id = LoadShaderFromSource(GL_FRAGMENT_SHADER,
        fill_photon_fs_source, "fill_photon.fs");
      break;
    case ShaderType::FillPhotonGrid:
      prog.vert_shader_id = LoadShaderFromSource(GL_VERTEX_SHADER,
        vertex_photon_grid_vs_source, "vertex_photon_grid.vs");
      prog.frag_shader_id = LoadShaderFromSource(GL_FRAGMENT_SHADER,
        fill_photon_grid_fs_source, "fill_photon_grid.fs");
      break;
    default:
      FATAL("Unknown shader type: " << (int)type);
      return;
  }

  prog.program_id = glCreateProgram();
  glAttachShader(prog.program_id, prog.vert_shader_id);
  glAttachShader(prog.program_id, prog.frag_shader_id);

  // Bind vertex attributes to match GLSL layout locations.
  // Note: shaders use explicit layout(location = N), so these are redundant
  // but kept for documentation and compatibility.
  glBindAttribLocation(prog.program_id, 0, "in_var_POSITION");
  if (type == ShaderType::FillPhotonGrid) {
    glBindAttribLocation(prog.program_id, 1, "in_var_TEXCOORD0");
    glBindAttribLocation(prog.program_id, 2, "in_var_TEXCOORD1");
  } else {
    glBindAttribLocation(prog.program_id, 1, "in_var_COLOR0");
    glBindAttribLocation(prog.program_id, 2, "in_var_TEXCOORD0");
    glBindAttribLocation(prog.program_id, 3, "in_var_TEXCOORD1");
    if (type != ShaderType::FillPath) {
      glBindAttribLocation(prog.program_id, 4, "in_var_COLOR1");
      glBindAttribLocation(prog.program_id, 5, "in_var_COLOR2");
      glBindAttribLocation(prog.program_id, 6, "in_var_COLOR3");
      glBindAttribLocation(prog.program_id, 7, "in_var_COLOR4");
      glBindAttribLocation(prog.program_id, 8, "in_var_COLOR5");
      glBindAttribLocation(prog.program_id, 9, "in_var_COLOR6");
      glBindAttribLocation(prog.program_id, 10, "in_var_COLOR7");
    }
  }

  glLinkProgram(prog.program_id);

  GLint linkStatus;
  glGetProgramiv(prog.program_id, GL_LINK_STATUS, &linkStatus);
  if (linkStatus == GL_FALSE)
    FATAL("Unable to link shader.\n\tError:" << glErrorString(glGetError()) << "\n\tLog: " << GetProgramLog(prog.program_id))

  glUseProgram(prog.program_id);

  // Bind the uniform block to binding point 0 (for shaders that have it)
  GLuint blockIndex = glGetUniformBlockIndex(prog.program_id, "type_Uniforms");
  if (blockIndex != GL_INVALID_INDEX)
    glUniformBlockBinding(prog.program_id, blockIndex, 0);

  // Set texture sampler uniforms (these are regular uniforms, not in the UBO block)
  if (type == ShaderType::Fill || type == ShaderType::FilterBasic ||
      type == ShaderType::FilterBlur || type == ShaderType::FilterDropShadow) {
    glUniform1i(glGetUniformLocation(prog.program_id, "SPIRV_Cross_CombinedTexture0Sampler0"), 0);
    glUniform1i(glGetUniformLocation(prog.program_id, "SPIRV_Cross_CombinedTexture1Sampler0"), 1);
  } else if (type == ShaderType::FillPhoton || type == ShaderType::FillPhotonGrid) {
    // The photon shaders only texel-fetch, so spirv-cross pairs each texture
    // with its synthesized dummy sampler; the combined-uniform names differ
    // from the sampled shaders above. Units 0/2/3 are live (curve page,
    // constants page, index page; nothing binds at unit 1); the grid
    // program's vertex-stage reads share the same combined-uniform names, so
    // one set per program covers both stages.
    glUniform1i(glGetUniformLocation(prog.program_id,
                                     "SPIRV_Cross_CombinedTexture0SPIRV_Cross_DummySampler"), 0);
    glUniform1i(glGetUniformLocation(prog.program_id,
                                     "SPIRV_Cross_CombinedTexture2SPIRV_Cross_DummySampler"), 2);
    glUniform1i(glGetUniformLocation(prog.program_id,
                                     "SPIRV_Cross_CombinedIndexTextureSPIRV_Cross_DummySampler"), 3);
  }
  programs_[type] = prog;
}

void GPUDriverGL::SelectProgram(ProgramType type) {
  auto i = programs_.find(type);
  if (i != programs_.end()) {
    cur_program_id_ = i->second.program_id;
    glUseProgram(i->second.program_id);
  } else {
    FATAL("Missing shader type: " << (int)type);
  }
}

void GPUDriverGL::UpdateUniforms(const GPUState& state) {
  // Offscreen FBO rendering is y-flipped; a window backbuffer (a registered
  // per-window id, or the legacy id 0 alias) is not.
  bool flip_y = !IsWindowBackbuffer(state.render_buffer_id);
  Matrix model_view_projection = ApplyProjection(state.transform,
    (float)state.viewport_width, (float)state.viewport_height, flip_y);

  Uniforms uniforms;

  // State: [time, screenWidth, screenHeight, screenScale]
  uniforms.State[0] = 0.0f;
  uniforms.State[1] = (float)state.viewport_width;
  uniforms.State[2] = (float)state.viewport_height;
  uniforms.State[3] = 1.0f;

  // Transform (row-major mat4)
  Matrix4x4 mat = model_view_projection.GetMatrix4x4();
  memcpy(uniforms.Transform, mat.data, sizeof(uniforms.Transform));

  // Integer4 (ivec4[2])
  memcpy(uniforms.Integer4, state.uniform_integer, sizeof(uniforms.Integer4));

  // Scalar4 (vec4[2])
  memcpy(uniforms.Scalar4, state.uniform_scalar, sizeof(uniforms.Scalar4));

  // Vector (vec4[8])
  memcpy(uniforms.Vector, &state.uniform_vector[0].x, sizeof(uniforms.Vector));

  // ClipData (ivec4)
  uniforms.ClipData[0] = (int32_t)state.clip_size;
  uniforms.ClipData[1] = 0;
  uniforms.ClipData[2] = 0;
  uniforms.ClipData[3] = 0;

  // Clip matrices (row-major mat4[8])
  memcpy(uniforms.Clip, &state.clip[0].data[0], sizeof(uniforms.Clip));

  // Upload to UBO and bind
  glBindBuffer(GL_UNIFORM_BUFFER, ubo_id_);
  glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(Uniforms), &uniforms);
  glBindBufferBase(GL_UNIFORM_BUFFER, 0, ubo_id_);

  CHECK_GL();
}

void GPUDriverGL::SetViewport(uint32_t width, uint32_t height) {
  glViewport(0, 0, static_cast<GLsizei>(width),
                   static_cast<GLsizei>(height));
}

Matrix GPUDriverGL::ApplyProjection(const Matrix4x4& transform, float screen_width, float screen_height, bool flip_y) {
  Matrix transform_mat;
  transform_mat.Set(transform);

  Matrix result;
  result.SetOrthographicProjection(screen_width, screen_height, flip_y);
  result.Transform(transform_mat);

  return result;
}

void GPUDriverGL::CreateFBOTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap, bool is_antialiased) {
  CHECK_GL();
  TextureEntry& entry = texture_map[texture_id];
  entry.width = bitmap->width();
  entry.height = bitmap->height();
  entry.is_antialiased = is_antialiased;
  entry.is_render_target = true;
  entry.bytes = (uint64_t)entry.width * (uint64_t)entry.height * 4;

  // A single-channel render target backs onto R8 WITHOUT the sampled-A8
  // swizzle: the GPUDriver contract samples render-target coverage from the
  // red channel directly.
  bool single_channel = bitmap->format() == BitmapFormat::A8_UNORM;
  GLint internal_format = single_channel ? GL_R8 : GL_RGBA8;
  GLenum upload_format = single_channel ? GL_RED : GL_BGRA;

  // Allocate a single-sampled texture
  glGenTextures(1, &entry.tex_id);
  glActiveTexture(GL_TEXTURE0 + 0);
  glBindTexture(GL_TEXTURE_2D, entry.tex_id);

  // Plain RGBA8, not GL_SRGB8_ALPHA8: the renderer blends the stored sRGB
  // values as-is, so no conversion happens on write or sampling.
  glTexImage2D(GL_TEXTURE_2D, 0, internal_format, entry.width, entry.height, 0,
    upload_format, GL_UNSIGNED_BYTE, nullptr);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  CHECK_GL();

  if (is_antialiased && context_->msaa_enabled()) {
    // Allocate the multisampled texture
    glGenTextures(1, &entry.msaa_tex_id);
    glActiveTexture(GL_TEXTURE0 + 0);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, entry.msaa_tex_id);
    glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, 4, internal_format, entry.width, entry.height, false);
    // Four sample planes plus the single-sample resolve texture.
    entry.bytes *= 5;
  }

  CHECK_GL();
}

void GPUDriverGL::MakeDrawContextCurrent() {
  GLFWwindow* window = context_->active_window();
  glfwMakeContextCurrent(window ? window : context_->window());
}

bool GPUDriverGL::IsWindowBackbuffer(uint32_t render_buffer_id) {
  return render_buffer_id == 0
      || context_->GetWindowByRenderBufferId(render_buffer_id) != nullptr;
}

void GPUDriverGL::CreateFBOIfNeededForActiveContext(uint32_t render_buffer_id) {
  if (render_buffer_id == 0)
    return;

  auto i = render_buffer_map.find(render_buffer_id);
  if (i == render_buffer_map.end()) {
    FATAL("Error, render buffer entry should exist here.")
    return;
  }

  RenderBufferEntry& entry = i->second;
  auto j = entry.fbo_map.find(glfwGetCurrentContext());
  if (j != entry.fbo_map.end())
    return; // Already exists, we can return

  FBOEntry& fbo_entry = entry.fbo_map[glfwGetCurrentContext()];

  glGenFramebuffers(1, &fbo_entry.fbo_id);
  CHECK_GL();
  glBindFramebuffer(GL_FRAMEBUFFER, fbo_entry.fbo_id);
  CHECK_GL();

  TextureEntry& textureEntry = texture_map[entry.texture_id];

  glBindTexture(GL_TEXTURE_2D, textureEntry.tex_id);
  CHECK_GL();
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureEntry.tex_id, 0);
  CHECK_GL();

  GLenum drawBuffers[1] = { GL_COLOR_ATTACHMENT0 };
  glDrawBuffers(1, drawBuffers);
  CHECK_GL();

  GLenum result = glCheckFramebufferStatus(GL_FRAMEBUFFER);
  if (result != GL_FRAMEBUFFER_COMPLETE)
    FATAL("Error creating FBO, this usually fails if your DPI scale is invalid or View dimensions are massive: " << result);
  CHECK_GL();

  if (!textureEntry.is_antialiased || !context_->msaa_enabled()) {
    return;
  }

  // Create MSAA FBO
  glGenFramebuffers(1, &fbo_entry.msaa_fbo_id);
  CHECK_GL();
  glBindFramebuffer(GL_FRAMEBUFFER, fbo_entry.msaa_fbo_id);
  CHECK_GL();

  glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, textureEntry.msaa_tex_id);
  CHECK_GL();
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, textureEntry.msaa_tex_id, 0);
  CHECK_GL();

  glDrawBuffers(1, drawBuffers);
  CHECK_GL();

  result = glCheckFramebufferStatus(GL_FRAMEBUFFER);
  if (result != GL_FRAMEBUFFER_COMPLETE)
    FATAL("Error creating MSAA FBO, this usually fails if your DPI scale is invalid or View dimensions are massive: " << result);
  CHECK_GL();
}

void GPUDriverGL::CreateVAOIfNeededForActiveContext(uint32_t geometry_id) {
  auto i = geometry_map.find(geometry_id);
  if (i == geometry_map.end()) {
    FATAL("Geometry ID doesn't exist.");
    return;
  }

  auto& geometry_entry = i->second;

  auto j = geometry_entry.vao_map.find(glfwGetCurrentContext());
  if (j != geometry_entry.vao_map.end())
    return; // Already exists, we can return

  GLuint vao_entry;

  glGenVertexArrays(1, &vao_entry);
  glBindVertexArray(vao_entry);

  glBindBuffer(GL_ARRAY_BUFFER, geometry_entry.vbo_vertices);
  CHECK_GL();

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, geometry_entry.vbo_indices);
  CHECK_GL();

  if (geometry_entry.vertex_format == VertexBufferFormat::_2f_4ub_2f_2f_28f) {
    GLsizei stride = 140;

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)0);
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, stride, (GLvoid*)8);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)12);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)20);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, stride, (GLvoid*)28);
    glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, stride, (GLvoid*)44);
    glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, stride, (GLvoid*)60);
    glVertexAttribPointer(7, 4, GL_FLOAT, GL_FALSE, stride, (GLvoid*)76);
    glVertexAttribPointer(8, 4, GL_FLOAT, GL_FALSE, stride, (GLvoid*)92);
    glVertexAttribPointer(9, 4, GL_FLOAT, GL_FALSE, stride, (GLvoid*)108);
    glVertexAttribPointer(10, 4, GL_FLOAT, GL_FALSE, stride, (GLvoid*)124);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glEnableVertexAttribArray(3);
    glEnableVertexAttribArray(4);
    glEnableVertexAttribArray(5);
    glEnableVertexAttribArray(6);
    glEnableVertexAttribArray(7);
    glEnableVertexAttribArray(8);
    glEnableVertexAttribArray(9);
    glEnableVertexAttribArray(10);

    CHECK_GL();
  } else if (geometry_entry.vertex_format == VertexBufferFormat::_2f_4ub_2f) {
    GLsizei stride = 20;

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)0);
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, stride, (GLvoid*)8);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)12);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    CHECK_GL();
  } else if (geometry_entry.vertex_format == VertexBufferFormat::_2f_2ui) {
    GLsizei stride = 16;

    // Integer attributes must use the I-variant pointer or they arrive
    // converted to float garbage.
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)0);
    glVertexAttribIPointer(1, 1, GL_UNSIGNED_INT, stride, (GLvoid*)8);
    glVertexAttribIPointer(2, 1, GL_UNSIGNED_INT, stride, (GLvoid*)12);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    CHECK_GL();
  } else {
    FATAL("Unhandled vertex format: " << (int)geometry_entry.vertex_format);
  }

  glBindVertexArray(0);

  geometry_entry.vao_map[glfwGetCurrentContext()] = vao_entry;
}
  
void GPUDriverGL::ResolveIfNeeded(uint32_t render_buffer_id) {
  if (render_buffer_id == 0)
    return;

  RenderBufferEntry& renderBufferEntry = render_buffer_map[render_buffer_id];
  if (!renderBufferEntry.texture_id)
    return;

  auto i = renderBufferEntry.fbo_map.find(glfwGetCurrentContext());
  if (i == renderBufferEntry.fbo_map.end())
    return;

  FBOEntry& fbo_entry = i->second;
  if (!fbo_entry.msaa_fbo_id)
    return;

  TextureEntry& textureEntry = texture_map[renderBufferEntry.texture_id];
  if (fbo_entry.needs_resolve) {
    GLint drawFboId = 0, readFboId = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &drawFboId);
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFboId);
    CHECK_GL();
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo_entry.fbo_id);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo_entry.msaa_fbo_id);
    CHECK_GL();
    // A blit is clipped by the scissor test, and a resolve runs from the
    // texture-binding step of a draw, before that draw has set its own
    // scissor. Leaving the previous draw's rect enabled resolves only the
    // part of the target it covers and leaves the rest stale.
    GLboolean scissor_enabled = glIsEnabled(GL_SCISSOR_TEST);
    if (scissor_enabled)
      glDisable(GL_SCISSOR_TEST);
    glBlitFramebuffer(0, 0, textureEntry.width, textureEntry.height, 0, 0, 
      textureEntry.width, textureEntry.height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    CHECK_GL();
    if (scissor_enabled)
      glEnable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, drawFboId);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, readFboId);
    CHECK_GL();
    fbo_entry.needs_resolve = false;
  }
}

#if ULP_TESTING
RefPtr<Bitmap> GPUDriverGL::ReadbackTexture(uint32_t texture_id) {
  auto i = texture_map.find(texture_id);
  if (i == texture_map.end() || !i->second.tex_id || i->second.is_data_page)
    return RefPtr<Bitmap>();
  TextureEntry& entry = i->second;

  // Texture objects are shared by every context, but the multisample
  // framebuffer a resolve reads is not: an antialiased target resolves in
  // the context that drew it.
  GLFWwindow* previous_context = glfwGetCurrentContext();
  MakeDrawContextCurrent();
  if (entry.render_buffer_id)
    ResolveIfNeeded(entry.render_buffer_id);

  glActiveTexture(GL_TEXTURE0 + 0);
  glBindTexture(GL_TEXTURE_2D, entry.tex_id);
  GLint internal_format = 0, width = 0, height = 0;
  glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_INTERNAL_FORMAT, &internal_format);
  glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width);
  glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &height);
  CHECK_GL();

  // Only the four-channel format View render targets use; anything else
  // returns null rather than garbled pixels (the D3D drivers do the same).
  RefPtr<Bitmap> bitmap;
  bool readable = (internal_format == GL_RGBA8 || internal_format == GL_SRGB8_ALPHA8)
      && width > 0 && height > 0;
  if (readable)
    bitmap = Bitmap::Create((uint32_t)width, (uint32_t)height, BitmapFormat::BGRA8_UNORM_SRGB);
  if (bitmap) {
    auto pixels = bitmap->LockPixelsSafe();
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ROW_LENGTH, (GLint)(bitmap->row_bytes() / 4));
    // Offscreen targets are drawn y-flipped, so texture row 0 is the top
    // row of the content and the rows come out in bitmap order.
    glGetTexImage(GL_TEXTURE_2D, 0, GL_BGRA, GL_UNSIGNED_BYTE, pixels.data());
    glPixelStorei(GL_PACK_ROW_LENGTH, 0);
    CHECK_GL();
  }

  if (previous_context && previous_context != glfwGetCurrentContext())
    glfwMakeContextCurrent(previous_context);
  return bitmap;
}
#endif

}  // namespace ultralight::platform
