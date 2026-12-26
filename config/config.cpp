#include "config/config.hpp"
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
}

void Config::LoadDefaults() {
    RegisterDefaults();
    // Defaults are populated by feature modules through Set* on first use.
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
        } else {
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
            default: break;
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

bool Config::GetBool(const std::string& key, bool fallback) const {
    const auto* v = Find(key);
    return v && v->type == ConfigValue::Type::Bool ? v->b : fallback;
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
