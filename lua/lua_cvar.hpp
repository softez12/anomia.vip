#pragma once
#include <string>

namespace nl::lua {

class CvarApi {
public:
    static CvarApi& Instance();
    void Register();
    bool GetBool(const std::string& name, bool fallback = false);
    int GetInt(const std::string& name, int fallback = 0);
    float GetFloat(const std::string& name, float fallback = 0.f);
    std::string GetString(const std::string& name, const std::string& fallback = {});
    bool Set(const std::string& name, const std::string& value);
};

} // namespace nl::lua
