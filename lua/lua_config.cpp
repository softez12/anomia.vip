#include "lua/lua_config.hpp"
#include "config/config.hpp"
#include "core/log.hpp"

namespace nl::lua {

ConfigApi& ConfigApi::Instance() {
    static ConfigApi api;
    return api;
}

void ConfigApi::Register() {}

bool ConfigApi::GetBool(const std::string& key, bool fallback) { return Config::Instance().GetBool(key, fallback); }
int ConfigApi::GetInt(const std::string& key, int fallback) { return Config::Instance().GetInt(key, fallback); }
float ConfigApi::GetFloat(const std::string& key, float fallback) { return Config::Instance().GetFloat(key, fallback); }
std::string ConfigApi::GetString(const std::string& key, const std::string& fallback) { return Config::Instance().GetString(key, fallback); }

bool ConfigApi::Set(const std::string& key, const std::string& value) {
    if (value == "true" || value == "false") return SetBool(key, value == "true");
    return SetString(key, value);
}

bool ConfigApi::SetBool(const std::string& key, bool value) {
    Config::Instance().SetBool(key, value);
    return true;
}

bool ConfigApi::SetInt(const std::string& key, int value) {
    Config::Instance().SetInt(key, value);
    return true;
}

bool ConfigApi::SetFloat(const std::string& key, float value) {
    Config::Instance().SetFloat(key, value);
    return true;
}

bool ConfigApi::SetString(const std::string& key, const std::string& value) {
    Config::Instance().SetString(key, value);
    return true;
}

} // namespace nl::lua
