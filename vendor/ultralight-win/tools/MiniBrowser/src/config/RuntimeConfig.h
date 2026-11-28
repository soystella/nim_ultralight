#pragma once
#include <optional>
#include <string>
#include <filesystem>

class RuntimeConfig {
public:
    // Singleton access
    static RuntimeConfig& Get() {
        static RuntimeConfig instance;
        return instance;
    }

    // Load config from file (call once at startup)
    // Returns true if file was loaded, false if file doesn't exist (defaults are used)
    bool LoadFromFile(const std::filesystem::path& path);

    // [renderer]
    bool use_gpu = true;
    bool force_repaint = false;
    bool paint_full_layers = false;
    bool ignore_ssl_errors = false;
    // Sync animation time to the moment each frame reaches the screen
    // (Settings::sync_animations_to_present; see its doc for platform
    // support). rAF timestamps then lead performance.now() by ~one refresh.
    bool sync_animations_to_present = true;

    // [window]
    bool show_statistics = true;
    int window_width = 1024;
    int window_height = 768;
    std::optional<double> device_scale;  // nullopt = auto (use OS detection)

    // [profiler]
    bool enable_profiler = false;
    bool auto_render_trace = false;

    // [browser]
    std::string initial_url;  // defaults to DEFAULT_PAGE_URL from Config.h.in
    // Create page views with scripting disabled (ViewConfig::enable_javascript = false).
    // Applies to page tabs only; the browser chrome and inspector views keep JavaScript.
    // Pages still load and render, and native DOM wiring (dom::Triggers; the chrome's own
    // toolbar is the in-tree example) keeps working.
    bool enable_javascript = true;

    // [media]
    // Memory vs. performance tuning for HTML5 <video> and <audio> playback.
    // Accepted values (case-insensitive):
    //   "balanced"          : sensible default
    //   "favor_memory"      : lower memory footprint, slightly less smooth playback / seeking
    //   "favor_performance" : smoothest playback and snappiest seeking, higher peak memory
    // Mapped to ultralight::MediaProfile in Browser.cpp.
    std::string media_profile = "balanced";

    // [fonts]
    // Font-appearance preset. Accepted values (case-insensitive):
    //   "auto"         : pick by OS (windows_like on Windows/Linux, macos_like on macOS)
    //   "default"      : the standard appearance (currently equals windows_like)
    //   "macos_like"   : fuller stroke weight, closer to Apple platforms
    //   "windows_like" : moderate weight, like mainstream Windows browsers
    //   "light"        : minimal weight compensation, thinnest stems
    // Mapped to ultralight::FontProfile in Browser.cpp.
    std::string font_profile = "auto";
    std::string font_blend_mode = "profile";
    // Per-knob overrides; unset = the preset's value.
    std::optional<double> font_gamma;
    std::optional<double> font_contrast;
    std::optional<double> font_stem_darkening;
    std::optional<double> font_embolden;

private:
    void PrintConfig(const std::filesystem::path& source) const;
    RuntimeConfig();  // Private constructor for singleton (defined in .cpp to access DEFAULT_PAGE_URL)
    RuntimeConfig(const RuntimeConfig&) = delete;
    RuntimeConfig& operator=(const RuntimeConfig&) = delete;
};
