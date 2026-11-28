#include <Platform/GPUDriver.h>
#include <Platform/Profiling.h>
#include <Ultralight/platform/Platform.h>
#include <Ultralight/platform/Logger.h>
#include "Log.h"
#include <mutex>
#include <set>
#include <string>

namespace ultralight::platform {

GPUDriver::GPUDriver() : batch_count_(0) {}

GPUDriver::~GPUDriver() {}

void GPUDriver::LogErrorOnce(const char* message) {
  // A failing Create*/Bind* recurs every repaint, so collapse each distinct
  // message to a single log line. Render-thread only in practice; the seen-set
  // is mutex-guarded defensively since this is a cold (error-only) path.
  static std::mutex s_mutex;
  static std::set<std::string> s_seen;
  {
    std::lock_guard<std::mutex> lock(s_mutex);
    if (!s_seen.insert(message).second)
      return;
  }
  detail::Log(LogLevel::Error, "render", message);
}

bool GPUDriver::HasCommandsPending() {
  return !command_list_.empty();
}

void GPUDriver::DrawCommandList() {
  ProfiledZone;

  if (command_list_.empty())
    return;

  batch_count_ = 0;

  for (auto& cmd : command_list_) {
    if (cmd.command_type == CommandType::DrawGeometry) {
      ZoneScopedN("ProcessDrawGeometryCmd");
      DrawGeometry(cmd.geometry_id, cmd.indices_count, cmd.indices_offset, cmd.gpu_state);
    } else if (cmd.command_type == CommandType::ClearRenderBuffer) {
      ZoneScopedN("ProcessClearCmd");
      ClearRenderBuffer(cmd.gpu_state.render_buffer_id);
    } else if (cmd.command_type == CommandType::Flush) {
      ZoneScopedN("ProcessFlushCmd");
      Flush();
    }
    batch_count_++;
  }

  command_list_.clear();
}

int GPUDriver::batch_count() const {
  return batch_count_;
}

void GPUDriver::BeginSynchronize() {}

void GPUDriver::EndSynchronize() {}

uint32_t GPUDriver::NextTextureId() { return next_texture_id_++; }

uint32_t GPUDriver::NextRenderBufferId() { return next_render_buffer_id_++; }

uint32_t GPUDriver::NextGeometryId() { return next_geometry_id_++; }

void GPUDriver::UpdateCommandList(const CommandList& list) {
  if (list.size) {
    command_list_.resize(list.size);
    memcpy(&command_list_[0], list.commands, sizeof(Command) * list.size);
  }
}

}  // namespace ultralight::platform
