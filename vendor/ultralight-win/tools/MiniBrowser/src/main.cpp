#include "Browser.h"
#include "config/RuntimeConfig.h"
#include <filesystem>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <limits.h>
#endif

std::filesystem::path getConfigPath() {
#ifdef __APPLE__
    char execPath[PATH_MAX];
    uint32_t size = sizeof(execPath);
    if (_NSGetExecutablePath(execPath, &size) == 0) {
        std::filesystem::path exePath(execPath);
        std::filesystem::path bundlePath = exePath.parent_path().parent_path();

        // Check if we're actually in a bundle
        if (bundlePath.filename() == "Contents" &&
            std::filesystem::exists(bundlePath / "Resources")) {
            return bundlePath / "Resources" / "config.ini";
        }
    }
    return "config.ini";
#else
    return "config.ini";
#endif
}

int main()
{
    // Load runtime config from INI file (prints warning and uses defaults if file doesn't exist)
    RuntimeConfig::Get().LoadFromFile(getConfigPath());

    Browser browser;
    browser.Run();

    return 0;
}
