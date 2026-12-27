#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/log.hpp"
#include <windows.h>
#include <cstdio>
#include <filesystem>
#include <fstream>

namespace nl {

namespace {
std::string DefaultDirectory() {
    char path[MAX_PATH]{};
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    std::filesystem::path p(path);
    return (p.parent_path() / "neverlose").string();
}
} // namespace

Config& Config::Instance() {
    static Config config;
    return config;
}

void Config::RegisterDefaults() {
    directory_ = DefaultDirectory();
    std::filesystem::create_directories(directory_);
    SeedMenuDefaults();
}

void Config::SeedMenuDefaults() {
    // Defaults shown on the Miscellaneous page of the current menu build.
    SetBool(cfg::keys::kMiscAntiAfk, true);                       // Prevent AFK kick
    SetBool(cfg::keys::kMiscUnlockLoadout, true);                 // Unlock loadout
    SetBool(cfg::keys::kMiscDisablePanoramaExtensions, true);     // Disable panorama UI extensions
    SetBool(cfg::keys::kMiscPanoramaExtensions, true);            // Panorama UI extensions
    SetColor(cfg::keys::kMiscHitLogColor, Color{126, 211, 33, 255});   // Log damage dealt
    SetColor(cfg::keys::kMiscHurtLogColor, Color{255, 210, 50, 255});  // Log damage taken
    SetBool(cfg::keys::kHotkeyListEnabled, true);                      // Hotkey list overlay
    SetBool(cfg::keys::kBoxEnabled, true);                             // Box ESP on by default
    SetBool(cfg::keys::kRagebotEnabled, true);                         // Ragebot on by default
    SetBool(cfg::keys::kRagebotAutomaticFire, true);                   // Automatic fire
    SetFloat(cfg::keys::kRagebotMinDamage, 15.f);                      // Min damage
    SetFloat(cfg::keys::kRagebotHitchance, 50.f);                      // Hitchance
    SetFloat(cfg::keys::kRagebotMaxFov, 180.f);                        // Max FOV
    SetFloat(cfg::keys::kRagebotMinDamageOverrideValue, 15.f);         // Override damage
    SetFloat(cfg::keys::kRagebotHitchanceOverrideValue, 50.f);         // Override hitchance
}

void Config::LoadDefaults() {
    RegisterDefaults();
    // Defaults are populated by feature modules through Set* on first use.
}

void Config::ResetDefaults() {
    values_.clear();
    SeedMenuDefaults();
}

bool Config::Load(const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;
    // The production build uses nlohmann::json; the reconstructed tree keeps the
    // on-disk format compatible with the wl_* profile files (key -> scalar).
    std::string line;
    while (std::getline(in, line)) {
        const auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = line.substr(0, eq);
        const std::string value = line.substr(eq + 1);
        if (value == "true" || value == "false") {
            SetBool(key, value == "true");
        } else if (value.rfind("color:", 0) == 0) {
            int r = 255, g = 255, b = 255, a = 255;
            if (std::sscanf(value.c_str(), "color:%d,%d,%d,%d", &r, &g, &b, &a) >= 3) {
                SetColor(key, Color{static_cast<uint8_t>(r), static_cast<uint8_t>(g),
                                    static_cast<uint8_t>(b), static_cast<uint8_t>(a)});
            }
        } else if (value.rfind("bind:", 0) == 0) {
            int k = 0, mode = 0;
            if (std::sscanf(value.c_str(), "bind:%d,%d", &k, &mode) >= 1) {
                Keybind bind;
                bind.key = k;
                bind.mode = mode;
                SetKeybind(key, bind);
            }
        } else {
            // Plain numbers load as numbers so GetInt/GetFloat keep working.
            try {
                std::size_t used = 0;
                const long long iv = std::stoll(value, &used);
                if (used == value.size()) {
                    SetInt(key, static_cast<int>(iv));
                    continue;
                }
                const float fv = std::stof(value, &used);
                if (used == value.size()) {
                    SetFloat(key, fv);
                    continue;
                }
            } catch (...) {
            }
            SetString(key, value);
        }
    }
    return true;
}

bool Config::Save(const std::string& path) const {
    std::ofstream out(path);
    if (!out) return false;
    for (const auto& [key, value] : values_) {
        switch (value.type) {
            case ConfigValue::Type::Bool: out << key << "=" << (value.b ? "true" : "false") << "\n"; break;
            case ConfigValue::Type::Int: out << key << "=" << value.i << "\n"; break;
            case ConfigValue::Type::Float: out << key << "=" << value.f << "\n"; break;
            case ConfigValue::Type::String: out << key << "=" << value.s << "\n"; break;
            case ConfigValue::Type::Color:
                out << key << "=color:" << int(value.color.r) << "," << int(value.color.g) << ","
                    << int(value.color.b) << "," << int(value.color.a) << "\n";
                break;
            case ConfigValue::Type::Keybind:
                out << key << "=bind:" << value.keybind.key << "," << value.keybind.mode << "\n";
                break;
        }
    }
    return true;
}

bool Config::LoadProfile(const std::string& name) {
    return Load(directory_ + "\\" + name + ".cfg");
}

bool Config::SaveProfile(const std::string& name) const {
    return Save(directory_ + "\\" + name + ".cfg");
}

ConfigValue* Config::Find(const std::string& key) {
    auto it = values_.find(key);
    return it == values_.end() ? nullptr : &it->second;
}

const ConfigValue* Config::Find(const std::string& key) const {
    auto it = values_.find(key);
    return it == values_.end() ? nullptr : &it->second;
}

bool Config::GetBoolRaw(const std::string& key, bool fallback) const {
    const auto* v = Find(key);
    return v && v->type == ConfigValue::Type::Bool ? v->b : fallback;
}

bool Config::GetBool(const std::string& key, bool fallback) const {
    const auto* v = Find(key);
    const bool value = v && v->type == ConfigValue::Type::Bool ? v->b : fallback;
    if (!value) return false;
    // Keybind gate: a bound feature is only "enabled" while its bind is active.
    if (bind_gate_ && !bind_gate_(key)) return false;
    return true;
}

int Config::GetInt(const std::string& key, int fallback) const {
    const auto* v = Find(key);
    return v && v->type == ConfigValue::Type::Int ? static_cast<int>(v->i) : fallback;
}

float Config::GetFloat(const std::string& key, float fallback) const {
    const auto* v = Find(key);
    return v && v->type == ConfigValue::Type::Float ? v->f : fallback;
}

std::string Config::GetString(const std::string& key, const std::string& fallback) const {
    const auto* v = Find(key);
    return v && v->type == ConfigValue::Type::String ? v->s : fallback;
}

Color Config::GetColor(const std::string& key, Color fallback) const {
    const auto* v = Find(key);
    return v && v->type == ConfigValue::Type::Color ? v->color : fallback;
}

Keybind Config::GetKeybind(const std::string& key) const {
    const auto* v = Find(key);
    return v && v->type == ConfigValue::Type::Keybind ? v->keybind : Keybind{};
}

void Config::SetBool(const std::string& key, bool value) {
    auto& v = values_[key];
    v.type = ConfigValue::Type::Bool;
    v.b = value;
}

void Config::SetInt(const std::string& key, int value) {
    auto& v = values_[key];
    v.type = ConfigValue::Type::Int;
    v.i = value;
}

void Config::SetFloat(const std::string& key, float value) {
    auto& v = values_[key];
    v.type = ConfigValue::Type::Float;
    v.f = value;
}

void Config::SetString(const std::string& key, const std::string& value) {
    auto& v = values_[key];
    v.type = ConfigValue::Type::String;
    v.s = value;
}

void Config::SetColor(const std::string& key, Color value) {
    auto& v = values_[key];
    v.type = ConfigValue::Type::Color;
    v.color = value;
}

void Config::SetKeybind(const std::string& key, Keybind value) {
    auto& v = values_[key];
    v.type = ConfigValue::Type::Keybind;
    v.keybind = value;
}

} // namespace nl
