#pragma once
#include <string>

namespace nl {

class ConVars {
public:
    static ConVars& Instance();
    bool Resolve();
    void* Find(const char* name);
    bool GetBool(const char* name, bool fallback = false);
    int GetInt(const char* name, int fallback = 0);
    float GetFloat(const char* name, float fallback = 0.f);
    bool SetBool(const char* name, bool value);
    bool SetInt(const char* name, int value);
    bool SetFloat(const char* name, float value);

private:
    void* interface_ = nullptr;
};

} // namespace nl
