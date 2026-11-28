#pragma once
#include <AppCore/AppCore.h>
#include <memory>
#include <string>
#ifdef UL_EMBED_FILES
#include "platform/EmbeddedFileSystem.h"
#endif

using namespace ultralight;

class UI;

class Browser : public AppListener {
public:
  Browser();
  ~Browser();

  void Run();

  void SetTitle(const String& title);

#if UL_HAS(RENDER_TRACE)
  // Toggle render trace recording. Returns true if a trace was started, false if stopped.
  bool ToggleRenderTrace();
#endif

  RefPtr<App> app() { return app_; }
  RefPtr<Window> window() { return window_; }

  // AppListener interface
  void OnUpdate() override {}
  void OnIdle(double utilization) override;

protected:
#if UL_HAS(RENDER_TRACE)
  std::string GenerateRenderTracePath();
#endif

  RefPtr<App> app_;
  RefPtr<Window> window_;
  std::unique_ptr<UI> ui_;
  std::string cache_path_;
#ifdef UL_EMBED_FILES
  std::unique_ptr<EmbeddedFileSystem> file_system_;
#endif
};
