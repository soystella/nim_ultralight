#pragma once
#include <Platform/Defines.h>
#include <AppCore/GPUMemoryStats.h>
#include <AppCore/GPUDriverCounters.h>
#include <Ultralight/platform/GPUDriver.h>
#include <Ultralight/Bitmap.h>
#include <vector>

namespace ultralight::platform {

///
/// Common base class for the reference GPU drivers.
///
/// This class implements the parts of ultralight::GPUDriver that every backend shares (id
/// generation and command-list batching) and declares the immediate-mode drawing primitives that
/// DrawCommandList() dispatches each command to. Commands received via UpdateCommandList() are
/// queued until you call DrawCommandList().
///
class GPUDriver : public ultralight::GPUDriver {
public:
  GPUDriver();
  virtual ~GPUDriver();

  ///
  /// Get a human-readable name for the backend (eg, "Direct3D 11").
  ///
  virtual const char* name() = 0;

  ///
  /// Prepare the backend for a frame of drawing.
  ///
  virtual void BeginDrawing() = 0;

  ///
  /// Finish the frame's drawing.
  ///
  virtual void EndDrawing() = 0;

  ///
  /// Bind a texture to a certain texture unit for the next draw.
  ///
  virtual void BindTexture(uint8_t texture_unit, uint32_t texture_id) = 0;

  ///
  /// Bind a render buffer as the target for the next draw.
  ///
  virtual void BindRenderBuffer(uint32_t render_buffer_id) = 0;

  ///
  /// Clear a render buffer to transparent black.
  ///
  virtual void ClearRenderBuffer(uint32_t render_buffer_id) = 0;

  ///
  /// Draw a range of indices from a certain geometry with a certain GPU state.
  ///
  virtual void DrawGeometry(uint32_t geometry_id,
                            uint32_t indices_count,
                            uint32_t indices_offset,
                            const GPUState& state) = 0;

  ///
  /// Handle a CommandType::Flush command.
  ///
  /// The engine issues one before it re-targets a render buffer whose texture was sampled earlier
  /// in the same command list. Backends without per-resource barriers should submit their pending
  /// work here, otherwise the pending sampling draws may reorder against the upcoming clear and
  /// draws.
  ///
  virtual void Flush() { }

#if ULP_TESTING
  ///
  /// Testing-only. Read back the contents of a GPU texture into a Bitmap.
  ///
  /// The base implementation returns null. The Direct3D and Metal drivers override it, the OpenGL
  /// driver doesn't.
  ///
  /// @note  Only available when ULP_TESTING is set (see Defines.h).
  ///
  virtual RefPtr<Bitmap> ReadbackTexture(uint32_t texture_id) { return RefPtr<Bitmap>(); }
#endif

  ///
  /// Fill in GPU memory statistics for this driver.
  ///
  /// The base implementation returns false. The Direct3D and Metal drivers override it, the OpenGL
  /// driver doesn't.
  ///
  /// @return  Returns whether or not `stats` was filled in.
  ///
  virtual bool GetMemoryStats(GPUMemoryStats& stats) { return false; }

#if ULP_TESTING
  ///
  /// Testing-only. Fill in the driver's activity counters.
  ///
  /// The base implementation returns false. The Metal, Direct3D 11 and Direct3D 12 drivers
  /// override it; counters a backend does not track read as zero.
  ///
  /// @return  Returns whether or not `counters` was filled in.
  ///
  /// @note  Only available when ULP_TESTING is set (see Defines.h).
  ///
  virtual bool GetDriverCounters(GPUDriverCounters& counters) { return false; }
#endif

  ///
  /// Whether or not there are queued commands that DrawCommandList() hasn't executed yet.
  ///
  virtual bool HasCommandsPending();

  ///
  /// Execute the queued command list (dispatching each command to ClearRenderBuffer(),
  /// DrawGeometry(), or Flush()) and then clear it.
  ///
  virtual void DrawCommandList();

  ///
  /// Get the number of commands executed by the last call to DrawCommandList().
  ///
  virtual int batch_count() const;

  // Inherited from ultralight::GPUDriver

  virtual void BeginSynchronize() override;

  virtual void EndSynchronize() override;

  virtual uint32_t NextTextureId() override;

  virtual uint32_t NextRenderBufferId() override;

  virtual uint32_t NextGeometryId() override;

  virtual void UpdateCommandList(const CommandList& list) override;

  ///
  /// Log a GPU-driver error to the platform Logger at most once per unique message string, so a
  /// per-frame failure (a Create* or Bind* that keeps failing while a page repaints) can't flood
  /// the log.
  ///
  /// Messages are logged at LogLevel::Error (the driver recovers by dropping the failed
  /// operation). This is public so the GPU context that owns the driver can report pipeline and
  /// shader failures through the same channel.
  ///
  static void LogErrorOnce(const char* message);

protected:

  uint32_t next_texture_id_ = 1;
  uint32_t next_render_buffer_id_ = 1; // render buffer id 0 is reserved for default render target view.
  uint32_t next_geometry_id_ = 1;
  std::vector<Command> command_list_;
  int batch_count_;
};

}  // namespace ultralight::platform
