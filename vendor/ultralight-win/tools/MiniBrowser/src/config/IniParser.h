#pragma once
#include <string>
#include <string_view>
#include <unordered_map>
#include <optional>
#include <filesystem>

class IniParser {
public:
    bool Load(const std::filesystem::path& path);

    // All getters return std::optional - returns nullopt if:
    // - Key not found
    // - Value is "auto" (case-insensitive)
    // - Parse fails
    // Caller uses .value_or(default) when needed
    [[nodiscard]] std::optional<bool> GetBool(std::string_view section, std::string_view key) const;
    [[nodiscard]] std::optional<int> GetInt(std::string_view section, std::string_view key) const;
    [[nodiscard]] std::optional<double> GetDouble(std::string_view section, std::string_view key) const;
    [[nodiscard]] std::optional<std::string> GetString(std::string_view section, std::string_view key) const;

private:
    std::unordered_map<std::string, std::string> data_;

    [[nodiscard]] std::optional<std::string_view> GetRawValue(std::string_view section,
                                                               std::string_view key) const;
    [[nodiscard]] static std::string_view Trim(std::string_view s);
    [[nodiscard]] static std::string ToLower(std::string_view s);
};
