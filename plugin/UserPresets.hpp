#pragma once
#include "Parameters.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

namespace awakth {

struct UserPreset {
    std::string name;
    std::filesystem::path path;
    Patch patch;
};

inline std::string serializePatch(const Patch &patch) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << "# Awakth Patch\n";
    out << std::setprecision(9);
    for (int i = 0; i < Count; ++i)
        out << specs[i].symbol << " = " << specs[i].clamp(patch[i]) << '\n';
    return out.str();
}

inline bool deserializePatch(const std::string &text, Patch &out) {
    Patch parsed = initial();
    std::istringstream in(text);
    in.imbue(std::locale::classic());
    std::string line;
    int matched = 0;
    while (std::getline(in, line)) {
        const auto hash = line.find('#');
        if (hash != std::string::npos)
            line.erase(hash);
        const auto eq = line.find('=');
        if (eq == std::string::npos)
            continue;
        auto trim = [](std::string s) {
            const auto first = s.find_first_not_of(" \t\r\n");
            if (first == std::string::npos)
                return std::string{};
            const auto last = s.find_last_not_of(" \t\r\n");
            return s.substr(first, last - first + 1);
        };
        const std::string key = trim(line.substr(0, eq));
        const std::string val = trim(line.substr(eq + 1));
        if (key.empty() || val.empty())
            continue;
        std::istringstream num(val);
        num.imbue(std::locale::classic());
        float v = 0;
        if (!(num >> v) || !std::isfinite(v))
            continue;
        for (int i = 0; i < Count; ++i) {
            if (specs[i].symbol == key) {
                parsed[i] = specs[i].clamp(v);
                ++matched;
                break;
            }
        }
    }
    if (!matched)
        return false;
    out = parsed;
    return true;
}

inline std::filesystem::path userPresetsDir() {
    if (const char *overrideDir = std::getenv("AWAKTH_PRESETS_DIR"); overrideDir && *overrideDir)
        return std::filesystem::path(overrideDir);
#ifdef _WIN32
    if (const char *appdata = std::getenv("APPDATA"); appdata && *appdata)
        return std::filesystem::path(appdata) / "Awakth" / "Presets";
    return std::filesystem::path("AwakthPresets");
#elif defined(__APPLE__)
    if (const char *home = std::getenv("HOME"); home && *home)
        return std::filesystem::path(home) / "Library" / "Application Support" / "Awakth" / "Presets";
    return std::filesystem::path("AwakthPresets");
#else
    if (const char *xdg = std::getenv("XDG_DATA_HOME"); xdg && *xdg)
        return std::filesystem::path(xdg) / "awakth" / "presets";
    if (const char *home = std::getenv("HOME"); home && *home)
        return std::filesystem::path(home) / ".local" / "share" / "awakth" / "presets";
    return std::filesystem::path("AwakthPresets");
#endif
}

inline std::string sanitizePresetName(const std::string &raw) {
    std::string clean;
    for (char c : raw) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ' ' ||
            c == '-' || c == '_')
            clean += c;
    }
    const auto first = clean.find_first_not_of(' ');
    if (first == std::string::npos)
        return {};
    const auto last = clean.find_last_not_of(' ');
    return clean.substr(first, last - first + 1);
}

inline std::vector<UserPreset> loadUserPresets() {
    std::vector<UserPreset> list;
    std::error_code ec;
    const auto dir = userPresetsDir();
    if (!std::filesystem::exists(dir, ec))
        return list;
    for (const auto &entry : std::filesystem::directory_iterator(dir, ec)) {
        if (!entry.is_regular_file(ec) || entry.path().extension() != ".awakth")
            continue;
        std::ifstream file(entry.path());
        if (!file)
            continue;
        std::ostringstream buf;
        buf << file.rdbuf();
        Patch patch{};
        if (deserializePatch(buf.str(), patch))
            list.push_back({entry.path().stem().string(), entry.path(), patch});
    }
    std::sort(list.begin(), list.end(),
              [](const UserPreset &a, const UserPreset &b) { return a.name < b.name; });
    return list;
}

inline bool saveUserPreset(const std::string &name, const Patch &patch, std::string &savedName) {
    const std::string clean = sanitizePresetName(name);
    if (clean.empty())
        return false;
    std::error_code ec;
    const auto dir = userPresetsDir();
    std::filesystem::create_directories(dir, ec);
    if (ec)
        return false;
    std::ofstream file(dir / (clean + ".awakth"), std::ios::binary | std::ios::trunc);
    if (!file)
        return false;
    file << serializePatch(patch);
    if (!file)
        return false;
    savedName = clean;
    return true;
}

inline std::string nextUserPresetName(const std::vector<UserPreset> &existing) {
    for (int n = 1; n <= 999; ++n) {
        const std::string candidate = "User " + std::to_string(n);
        const bool taken = std::any_of(existing.begin(), existing.end(),
                                       [&](const UserPreset &u) { return u.name == candidate; });
        if (!taken)
            return candidate;
    }
    return "User Patch";
}

} // namespace awakth
