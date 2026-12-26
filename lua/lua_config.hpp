#pragma once
#include <string>

namespace nl::lua {

class ConfigApi {
public:
    static ConfigApi& Instance();
    void Register();
    bool GetBool(const std::string& key, bool fallback = false);
    int GetInt(const std::string& key, int fallback = 0);
    float GetFloat(const std::string& key, float fallback = 0.f);
    std::string GetString(const std::string& key, const std::string& fallback = {});
    bool Set(const std::string& key, const std::string& value);
    bool SetBool(const std::string& key, bool value);
    bool SetInt(const std::string& key, int value);
    bool SetFloat(const std::string& key, float value);
    bool SetString(const std::string& key, const std::string& value);
};

} // namespace nl::lua
