#include "Browser.h"
#include "Config.h"
#include "config/RuntimeConfig.h"
#include "UI.h"
#include <Ultralight/Renderer.h>
#include <Ultralight/platform/Config.h>
#include <Ultralight/platform/Platform.h>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <filesystem>
#include <chrono>
#include <ctime>

Browser::Browser()
{
    auto& rtconfig = RuntimeConfig::Get();

    Settings settings;
    settings.force_cpu_renderer = !rtconfig.use_gpu;
    settings.device_scale_override = rtconfig.device_scale.value_or(0.0);  // 0 = auto
    settings.enable_profiler = rtconfig.enable_profiler;
    settings.sync_animations_to_present = rtconfig.sync_animations_to_present;
    settings.developer_name = "Ultralight";
    settings.app_name = "MiniBrowser";

    Config config;
    config.force_repaint = rtconfig.force_repaint;
    config.paint_full_layers = rtconfig.paint_full_layers;
    config.ignore_ssl_errors = rtconfig.ignore_ssl_errors;
    // A development tool: API diagnostics warn by default, and the diagnostics environment
    // variables can override them.
    config.diagnostics.developer_mode = true;

#if UL_HAS(MEDIA)
    // Map the case-insensitive `[media] media_profile` config string onto
    // the `MediaProfile` enum. Unrecognised values fall back to Balanced
    // with a stderr warning so a typo doesn't silently disable a tighter
    // memory profile a user wanted.
    {
        std::string mp = rtconfig.media_profile;
        std::transform(mp.begin(), mp.end(), mp.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        if (mp == "favor_memory")
            config.media_profile = MediaProfile::FavorMemory;
        else if (mp == "favor_performance")
            config.media_profile = MediaProfile::FavorPerformance;
        else if (mp == "balanced" || mp.empty())
            config.media_profile = MediaProfile::Balanced;
        else {
            std::cerr << "Warning: unknown media_profile '" << rtconfig.media_profile
                      << "', falling back to 'balanced'.\n";
            config.media_profile = MediaProfile::Balanced;
        }
    }
#endif

    // Map the `[fonts]` section. "auto" keeps the OS-picked appearance
    // (Settings::auto_font_profile); an explicit preset pins the profile.
    // Unknown values fall back to auto with a stderr warning.
    {
        std::string fp = rtconfig.font_profile;
        std::transform(fp.begin(), fp.end(), fp.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        if (fp == "macos_like") {
            settings.auto_font_profile = false;
            config.font_profile = FontProfile::MacOSLike;
        } else if (fp == "windows_like") {
            settings.auto_font_profile = false;
            config.font_profile = FontProfile::WindowsLike;
        } else if (fp == "light") {
            settings.auto_font_profile = false;
            config.font_profile = FontProfile::Light;
        } else if (fp == "default") {
            settings.auto_font_profile = false;
            config.font_profile = FontProfile::Default;
        } else if (fp != "auto" && !fp.empty()) {
            std::cerr << "Warning: unknown font_profile '" << rtconfig.font_profile
                      << "', falling back to 'auto'.\n";
        }
        std::string bm = rtconfig.font_blend_mode;
        std::transform(bm.begin(), bm.end(), bm.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        if (bm == "gamma_corrected") {
            config.font_blend_mode = FontBlendMode::GammaCorrected;
        } else if (bm == "srgb") {
            config.font_blend_mode = FontBlendMode::SRGB;
        } else if (bm != "profile" && !bm.empty()) {
            std::cerr << "Warning: unknown font_blend_mode '" << rtconfig.font_blend_mode
                      << "', falling back to 'profile'.\n";
        }
        if (rtconfig.font_gamma.has_value())
            config.font_gamma = rtconfig.font_gamma.value();
        if (rtconfig.font_contrast.has_value())
            config.font_contrast = rtconfig.font_contrast.value();
        if (rtconfig.font_stem_darkening.has_value())
            config.font_stem_darkening = rtconfig.font_stem_darkening.value();
        if (rtconfig.font_embolden.has_value())
            config.font_embolden = rtconfig.font_embolden.value();
    }

#ifdef UL_EMBED_FILES
    // Use our custom FileSystem
    file_system_ = std::make_unique<EmbeddedFileSystem>();
    Platform::instance().set_file_system(file_system_.get());
#endif

    app_ = App::Create(settings, config);
    app_->set_listener(this);

    cache_path_ = String(Platform::instance().config().cache_path).utf8().data();

    if (app_->is_profiler_active()) {
        std::cout << "\n"
                     "[Profiler] Recording...\n"
                     "  Path: " << app_->profiler_trace_path() << "\n"
                     "  Open: https://ui.perfetto.dev\n" << std::endl;
    }

#if UL_HAS(RENDER_TRACE)
    // Auto-start render trace if configured
    if (rtconfig.auto_render_trace) {
        auto trace_path = GenerateRenderTracePath();
        if (app_->renderer()->BeginRenderTrace(trace_path.c_str(), true)) {
            std::cout << "\n"
                         "[Render Trace] Recording...\n"
                         "  Path: " << trace_path << "\n"
                         "  Open: https://ui.perfetto.dev\n" << std::endl;
        }
    }
#endif

    window_ = Window::Create(app_->main_monitor(),
                             rtconfig.window_width, rtconfig.window_height,
                             false,
                             WindowFlags::Resizable | WindowFlags::Titled | WindowFlags::Maximizable
                                 | WindowFlags::Hidden);
    if (rtconfig.show_statistics)
        window_->EnableFrameStatistics();
    SetTitle("Welcome!");

    // Create the UI
    ui_.reset(new UI(this));
    window_->set_listener(ui_.get());
}

Browser::~Browser()
{
#if UL_HAS(RENDER_TRACE)
    if (app_->renderer()->is_render_trace_active()) {
        app_->renderer()->EndRenderTrace();
        std::cout << "\n[Render Trace] Stopped (app exit).\n" << std::endl;
    }
#endif

    window_->set_listener(nullptr);

    ui_.reset();

    window_ = nullptr;
    app_->set_listener(nullptr);
    app_ = nullptr;
}

void Browser::Run()
{
    app_->Run();
}

void Browser::OnIdle(double utilization)
{
    //std::cout << "OnIdle: CPU thread utilization=" << utilization << std::endl;
}

void Browser::SetTitle(const String& title)
{
    std::ostringstream str;
    str << "Ultralight MiniBrowser - " << title.utf8().data();
    window_->SetTitle(str.str().c_str());
}

#if UL_HAS(RENDER_TRACE)
std::string Browser::GenerateRenderTracePath()
{
    auto traces_dir = std::filesystem::path(cache_path_) / "render_traces";
    std::filesystem::create_directories(traces_dir);

    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm{};
#ifdef _WIN32
    localtime_s(&local_tm, &time_t);
#else
    localtime_r(&time_t, &local_tm);
#endif
    char timestamp[32];
    std::strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", &local_tm);

    return (traces_dir / ("trace_" + std::string(timestamp) + ".perfetto-trace")).string();
}

bool Browser::ToggleRenderTrace()
{
    auto renderer = app_->renderer();

    if (renderer->is_render_trace_active()) {
        renderer->EndRenderTrace();
        std::cout << "\n[Render Trace] Stopped.\n" << std::endl;
        return false;
    }

    auto trace_path = GenerateRenderTracePath();
    if (renderer->BeginRenderTrace(trace_path.c_str(), true)) {
        std::cout << "\n"
                     "[Render Trace] Recording...\n"
                     "  Path: " << trace_path << "\n"
                     "  Open: https://ui.perfetto.dev\n" << std::endl;
        return true;
    }

    std::cerr << "\n[Render Trace] Failed to start.\n" << std::endl;
    return false;
}
#endif // UL_HAS(RENDER_TRACE)
