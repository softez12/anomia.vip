#pragma once
#include "core/types.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace nl {

struct Keybind {
    int key = 0;
    int mode = 0; // 0 = hold, 1 = toggle, 2 = always
    bool active = false;
};

struct ConfigValue {
    enum class Type { Bool, Int, Float, String, Color, Keybind };
    Type type = Type::Bool;
    bool b = false;
    int64_t i = 0;
    float f = 0.f;
    std::string s;
    Color color{};
    Keybind keybind{};
};

class Config {
public:
    static Config& Instance();

    void LoadDefaults();
    void ResetDefaults();
    bool Load(const std::string& path);
    bool Save(const std::string& path) const;
    bool LoadProfile(const std::string& name);
    bool SaveProfile(const std::string& name) const;

    ConfigValue* Find(const std::string& key);
    const ConfigValue* Find(const std::string& key) const;

    bool GetBool(const std::string& key, bool fallback = false) const;
    int GetInt(const std::string& key, int fallback = 0) const;
    float GetFloat(const std::string& key, float fallback = 0.f) const;
    std::string GetString(const std::string& key, const std::string& fallback = {}) const;
    Color GetColor(const std::string& key, Color fallback = {}) const;
    Keybind GetKeybind(const std::string& key) const;

    void SetBool(const std::string& key, bool value);
    void SetInt(const std::string& key, int value);
    void SetFloat(const std::string& key, float value);
    void SetString(const std::string& key, const std::string& value);
    void SetColor(const std::string& key, Color value);
    void SetKeybind(const std::string& key, Keybind value);

    void RegisterDefaults();
    const std::unordered_map<std::string, ConfigValue>& values() const { return values_; }

private:
    void SeedMenuDefaults();
    std::unordered_map<std::string, ConfigValue> values_;
    std::string directory_;
};

} // namespace nl
