#include <Platform/gpu/gl/GPUContextGL.h>
#include <Platform/gpu/gl/GPUDriverGL.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

namespace ultralight::platform {

GPUContextGL::GPUContextGL(bool enable_vsync, bool enable_msaa) : 
  msaa_enabled_(enable_msaa) {
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  // The windows only ever receive textured quads, so their default
  // framebuffers stay single-sampled; antialiasing happens on the engine's
  // render targets (GPUDriverGL creates a multisample FBO per antialiased
  // target). msaa_enabled_ is the policy for those targets, not a property
  // of any window.

  // Make the window offscreen
  glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
  GLFWwindow* win = glfwCreateWindow(10, 10, "", NULL, NULL);
  window_ = win;
  // A server without GLX (or without a GL 4.2 core profile) yields no window; the
  // context is then invalid and the caller decides (GLFW reports the reason
  // through its error callback).
  if (!window_)
    return;

  glfwMakeContextCurrent(window_);
  gladLoadGL((GLADloadfunc)glfwGetProcAddress);
  glfwSwapInterval(enable_vsync ? 1 : 0);

  driver_.reset(new GPUDriverGL(this));
}

GPUContextGL::~GPUContextGL() {
  if (!window_)
    return;
  glfwMakeContextCurrent(window_);
  for (GLsync& fence : frame_fences_) {
    if (fence)
      glDeleteSync(fence);
    fence = nullptr;
  }
}

// A fence that never signals (a lost context) must not hang the app.
static constexpr GLuint64 kFenceTimeoutNs = 1000000000ull;

static void WaitForFence(GLsync fence) {
  glClientWaitSync(fence, GL_SYNC_FLUSH_COMMANDS_BIT, kFenceTimeoutNs);
}

void GPUContextGL::BeginDrawing() {
  GLsync& fence = frame_fences_[frame_index_ % kFramesInFlight];
  if (!fence)
    return;
  WaitForFence(fence);
  glDeleteSync(fence);
  fence = nullptr;
}

void GPUContextGL::FramePresented(bool wait_for_completion) {
  GLsync& fence = frame_fences_[frame_index_ % kFramesInFlight];
  if (fence)
    glDeleteSync(fence);
  fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
  ++frame_index_;
  if (wait_for_completion && fence)
    WaitForFence(fence);
}

void GPUContextGL::GetSwapChainStats(uint64_t& bytes, uint32_t& count) {
  bytes = 0;
  count = 0;
  for (auto& i : windows_by_render_buffer_id_) {
    int width = 0, height = 0;
    glfwGetFramebufferSize(i.second, &width, &height);
    bytes += (uint64_t)width * (uint64_t)height * 4 * 2;
    ++count;
  }
}

}  // namespace ultralight::platform
