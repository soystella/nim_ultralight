#include "RuntimeConfig.h"
#include "IniParser.h"
#include <iostream>

// Config.h is generated from Config.h.in by CMake (provides DEFAULT_PAGE_URL)
#include "Config.h"

RuntimeConfig::RuntimeConfig()
    : initial_url(DEFAULT_PAGE_URL)
{
}

void RuntimeConfig::PrintConfig(const std::filesystem::path& source) const {
    std::cout << "=== RuntimeConfig";
    if (!source.empty())
        std::cout << " loaded from " << source;
    std::cout << " ===\n";
    std::cout << "[renderer]\n";
    std::cout << "  use_gpu = " << (use_gpu ? "true" : "false") << "\n";
    std::cout << "  force_repaint = " << (force_repaint ? "true" : "false") << "\n";
    std::cout << "  paint_full_layers = " << (paint_full_layers ? "true" : "false") << "\n";
    std::cout << "  ignore_ssl_errors = " << (ignore_ssl_errors ? "true" : "false") << "\n";
    std::cout << "  sync_animations_to_present = " << (sync_animations_to_present ? "true" : "false") << "\n";
    std::cout << "[window]\n";
    std::cout << "  show_statistics = " << (show_statistics ? "true" : "false") << "\n";
    std::cout << "  window_width = " << window_width << "\n";
    std::cout << "  window_height = " << window_height << "\n";
    std::cout << "  device_scale = " << (device_scale.has_value() ? std::to_string(device_scale.value()) : "auto") << "\n";
    std::cout << "[profiler]\n";
    std::cout << "  enable_profiler = " << (enable_profiler ? "true" : "false") << "\n";
    std::cout << "  auto_render_trace = " << (auto_render_trace ? "true" : "false") << "\n";
    std::cout << "[browser]\n";
    std::cout << "  initial_url = " << initial_url << "\n";
    std::cout << "  enable_javascript = " << (enable_javascript ? "true" : "false") << "\n";
    std::cout << "[media]\n";
    std::cout << "  media_profile = " << media_profile << "\n";
    std::cout << "[fonts]\n";
    std::cout << "  font_profile = " << font_profile << "\n";
    std::cout << "  font_blend_mode = " << font_blend_mode << "\n";
    auto knob = [](const std::optional<double>& v) {
        return v.has_value() ? std::to_string(v.value()) : std::string("profile default");
    };
    std::cout << "  font_gamma = " << knob(font_gamma) << "\n";
    std::cout << "  font_contrast = " << knob(font_contrast) << "\n";
    std::cout << "  font_stem_darkening = " << knob(font_stem_darkening) << "\n";
    std::cout << "  font_embolden = " << knob(font_embolden) << "\n";
    std::cout << "==========================================\n";
}

bool RuntimeConfig::LoadFromFile(const std::filesystem::path& path) {
    IniParser ini;

    if (!ini.Load(path)) {
        std::cerr << "Warning: Failed to load config from '" << path << "', using defaults.\n";
        PrintConfig({});
        return false;
    }

    // Use .value_or() for defaults
    use_gpu = ini.GetBool("renderer", "use_gpu").value_or(true);
    force_repaint = ini.GetBool("renderer", "force_repaint").value_or(false);
    paint_full_layers = ini.GetBool("renderer", "paint_full_layers").value_or(false);
    ignore_ssl_errors = ini.GetBool("renderer", "ignore_ssl_errors").value_or(false);
    sync_animations_to_present = ini.GetBool("renderer", "sync_animations_to_present").value_or(true);
    show_statistics = ini.GetBool("window", "show_statistics").value_or(true);
    window_width = ini.GetInt("window", "window_width").value_or(1024);
    window_height = ini.GetInt("window", "height").value_or(768);
    device_scale = ini.GetDouble("window", "device_scale");  // nullopt = auto
    enable_profiler = ini.GetBool("profiler", "enable_profiler").value_or(false);
    auto_render_trace = ini.GetBool("profiler", "auto_render_trace").value_or(false);
    initial_url = ini.GetString("browser", "initial_url").value_or(DEFAULT_PAGE_URL);
    enable_javascript = ini.GetBool("browser", "enable_javascript").value_or(true);
    media_profile = ini.GetString("media", "media_profile").value_or("balanced");
    font_profile = ini.GetString("fonts", "font_profile").value_or("auto");
    font_blend_mode = ini.GetString("fonts", "font_blend_mode").value_or("profile");
    font_gamma = ini.GetDouble("fonts", "font_gamma");
    font_contrast = ini.GetDouble("fonts", "font_contrast");
    font_stem_darkening = ini.GetDouble("fonts", "font_stem_darkening");
    font_embolden = ini.GetDouble("fonts", "font_embolden");

    PrintConfig(path);
    return true;
}
