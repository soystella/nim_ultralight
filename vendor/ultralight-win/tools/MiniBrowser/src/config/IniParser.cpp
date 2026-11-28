#include "IniParser.h"
#include <fstream>
#include <algorithm>
#include <charconv>
#include <cctype>
#include <cstdlib>

bool IniParser::Load(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) return false;

    std::string line, current_section;
    while (std::getline(file, line)) {
        auto trimmed = Trim(line);
        if (trimmed.empty() || trimmed.starts_with('#') || trimmed.starts_with(';'))
            continue;

        if (trimmed.starts_with('[') && trimmed.ends_with(']')) {
            current_section = trimmed.substr(1, trimmed.size() - 2);
        } else if (auto eq = trimmed.find('='); eq != std::string_view::npos) {
            auto key = Trim(trimmed.substr(0, eq));
            auto value = Trim(trimmed.substr(eq + 1));

            // Handle quoted strings
            if (value.size() >= 2 && value.starts_with('"') && value.ends_with('"')) {
                value = value.substr(1, value.size() - 2);
            } else {
                // Remove inline comments for unquoted values
                if (auto comment = value.find_first_of("#;"); comment != std::string_view::npos)
                    value = Trim(value.substr(0, comment));
            }
            data_[std::string(current_section) + "." + std::string(key)] = std::string(value);
        }
    }
    return true;
}

std::optional<bool> IniParser::GetBool(std::string_view section, std::string_view key) const {
    auto value = GetRawValue(section, key);
    if (!value) return std::nullopt;

    auto lower = ToLower(*value);
    if (lower == "auto") return std::nullopt;
    if (lower == "true" || lower == "yes" || lower == "1") return true;
    if (lower == "false" || lower == "no" || lower == "0") return false;
    return std::nullopt;  // Invalid value
}

std::optional<int> IniParser::GetInt(std::string_view section, std::string_view key) const {
    auto value = GetRawValue(section, key);
    if (!value) return std::nullopt;
    if (ToLower(*value) == "auto") return std::nullopt;

    int result = 0;
    auto [ptr, ec] = std::from_chars(value->data(), value->data() + value->size(), result);
    if (ec == std::errc() && ptr == value->data() + value->size())
        return result;
    return std::nullopt;
}

std::optional<double> IniParser::GetDouble(std::string_view section, std::string_view key) const {
    auto value = GetRawValue(section, key);
    if (!value) return std::nullopt;
    if (ToLower(*value) == "auto") return std::nullopt;

    // std::from_chars for double is not supported on older libc++ (macOS), use strtod instead
    std::string value_str(*value);
    char* end = nullptr;
    double result = std::strtod(value_str.c_str(), &end);
    if (end == value_str.c_str() + value_str.size())
        return result;
    return std::nullopt;
}

std::optional<std::string> IniParser::GetString(std::string_view section, std::string_view key) const {
    auto value = GetRawValue(section, key);
    if (!value) return std::nullopt;
    if (ToLower(*value) == "auto") return std::nullopt;
    return std::string(*value);
}

std::optional<std::string_view> IniParser::GetRawValue(std::string_view section,
                                                        std::string_view key) const {
    auto full_key = std::string(section) + "." + std::string(key);
    if (auto it = data_.find(full_key); it != data_.end() && it->second.empty() == false)
        return it->second;
    return std::nullopt;
}

std::string_view IniParser::Trim(std::string_view s) {
    constexpr std::string_view whitespace = " \t\r\n";
    auto start = s.find_first_not_of(whitespace);
    if (start == std::string_view::npos) return {};
    auto end = s.find_last_not_of(whitespace);
    return s.substr(start, end - start + 1);
}

std::string IniParser::ToLower(std::string_view s) {
    std::string result(s);
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return result;
}
