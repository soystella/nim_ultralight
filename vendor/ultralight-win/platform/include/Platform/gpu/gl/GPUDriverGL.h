#pragma once
#include <Ultralight/platform/GPUDriver.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <Platform/gpu/gl/GPUContextGL.h>
#include <Platform/GPUDriver.h>
#include <vector>
#include <map>
#include <cstdint>
#include <cstring>

namespace ultralight::platform {

typedef ShaderType ProgramType;

///
/// Uniform buffer layout, matching the std140 `type_Uniforms` block in the generated GLSL shaders.
///
#pragma pack(push, 1)
struct alignas(16) Uniforms {
  float State[4];           // vec4: [time, screenWidth, screenHeight, screenScale]
  float Transform[16];      // row_major mat4
  int32_t Integer4[8];      // ivec4[2]
  float Scalar4[8];         // vec4[2]
  float Vector[32];         // vec4[8]
  int32_t ClipData[4];      // ivec4
  float Clip[128];          // row_major mat4[8]
};
#pragma pack(pop)

static_assert(sizeof(Uniforms) == 800, "Uniforms struct size must be 800 bytes to match std140 layout");

///
/// GPUDriver implementation for OpenGL.
///
class GPUDriverGL : public GPUDriver {
public:
  GPUDriverGL(GPUContextGL* context);

  virtual ~GPUDriverGL();

  virtual const char* name() override { return "OpenGL"; }

  virtual void BeginDrawing() override {}

  virtual void EndDrawing() override {}

  virtual void CreateTexture(uint32_t texture_id,
    RefPtr<Bitmap> bitmap, uint32_t flags) override;

  virtual void UpdateTexture(uint32_t texture_id,
    RefPtr<Bitmap> bitmap, const IntRect& dirty_rect) override;

  virtual void BindTexture(uint8_t texture_unit,
    uint32_t texture_id) override;

  virtual void DestroyTexture(uint32_t texture_id) override;

  virtual void GetDeviceCaps(GPUDeviceCaps& caps) override;

  virtual bool GetMemoryStats(GPUMemoryStats& stats) override;

  virtual void CreateRenderBuffer(uint32_t render_buffer_id,
    const RenderBuffer& buffer) override;

  virtual void BindRenderBuffer(uint32_t render_buffer_id) override;

  virtual void ClearRenderBuffer(uint32_t render_buffer_id) override;

  virtual void Flush() override;

  virtual void DestroyRenderBuffer(uint32_t render_buffer_id) override;

  virtual void CreateGeometry(uint32_t geometry_id,
    const VertexBuffer& vertices,
    const IndexBuffer& indices) override;

  virtual void UpdateGeometry(uint32_t geometry_id,
    const VertexBuffer& vertices,
    const IndexBuffer& indices) override;

  virtual void DrawGeometry(uint32_t geometry_id,
    uint32_t indices_count,
    uint32_t indices_offset,
    const GPUState& state) override;

  virtual void DestroyGeometry(uint32_t geometry_id) override;

  virtual void DrawCommandList() override;

#if ULP_TESTING
  virtual RefPtr<Bitmap> ReadbackTexture(uint32_t texture_id) override;
#endif

  void BindUltralightTexture(uint32_t ultralight_texture_id);

  void LoadPrograms();
  void DestroyPrograms();

  void LoadProgram(ProgramType type);
  void SelectProgram(ProgramType type);
  void UpdateUniforms(const GPUState& state);
  void SetViewport(uint32_t width, uint32_t height);

protected:
  Matrix ApplyProjection(const Matrix4x4& transform, float screen_width, float screen_height, bool flip_y);

  void CreateFBOTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap, bool is_antialiased);

  struct TextureEntry {
    GLuint tex_id = 0; // GL Texture ID
    GLuint msaa_tex_id = 0; // GL Texture ID (only used if MSAA is enabled)
    uint32_t render_buffer_id = 0; // Used to check if we need to perform MSAA resolve
    GLuint width, height; // Used when resolving MSAA FBO, only valid if FBO
    // Typed data-page texture: must stay NEAREST-filtered with no mipmaps
    // (integer formats are incomplete under LINEAR).
    bool is_data_page = false;
    // Whether this render target requested antialiasing. MSAA lives on the FBO
    // here, so the multisampled texture/FBO are built only when this is set (and
    // the context supports MSAA).
    bool is_antialiased = false;
    bool is_render_target = false;
    // Driver-tracked size (the multisampled storage counted on antialiased
    // targets), for GetMemoryStats.
    uint64_t bytes = 0;
  };

  // Maps Ultralight Texture IDs to OpenGL texture handles
  std::map<uint32_t, TextureEntry> texture_map;
  
  struct GeometryEntry {
    // VAOs are not shared across GL contexts so we create them lazily for each
    std::map<GLFWwindow*, GLuint> vao_map;
    VertexBufferFormat vertex_format;
    GLuint vbo_vertices = 0; // VBO id for vertices
    GLuint vbo_indices = 0; // VBO id for indices
    uint64_t bytes = 0; // vertex + index bytes, for GetMemoryStats
  };
  std::map<uint32_t, GeometryEntry> geometry_map;

  // The texture behind the bound offscreen target (0 for a window
  // backbuffer); DrawGeometry never samples it.
  uint32_t bound_render_target_texture_id_ = 0;

  struct FBOEntry {
    GLuint fbo_id = 0; // GL FBO ID (if MSAA is enabled, this will be used for resolve)
    GLuint msaa_fbo_id = 0; // GL FBO ID for MSAA
    bool needs_resolve = false; // Whether or not we need to perform MSAA resolve
  };

  struct RenderBufferEntry {
    // FBOs are not shared across GL contexts so we create them lazily for each
    std::map<GLFWwindow*, FBOEntry> fbo_map;
    uint32_t texture_id = 0; // The Ultralight texture ID backing this RenderBuffer.
  };

  void CreateFBOIfNeededForActiveContext(uint32_t render_buffer_id);

  // Makes the context draws land in current: the active window's, or the
  // context's own hidden window before any window has painted.
  void MakeDrawContextCurrent();

  // Whether the id names a window backbuffer (a registered per-window id, or
  // the legacy id 0 alias for the current window) rather than an offscreen FBO.
  bool IsWindowBackbuffer(uint32_t render_buffer_id);

  void CreateVAOIfNeededForActiveContext(uint32_t geometry_id);

  void ResolveIfNeeded(uint32_t render_buffer_id);

  std::map<uint32_t, RenderBufferEntry> render_buffer_map;

  struct ProgramEntry {
    GLuint program_id;
    GLuint vert_shader_id;
    GLuint frag_shader_id;
  };
  std::map<ProgramType, ProgramEntry> programs_;
  GLuint cur_program_id_ = 0;
  GLuint ubo_id_ = 0;

  GPUContextGL* context_;
};

}  // namespace ultralight::platform
