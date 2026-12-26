#include "core/convars.hpp"
#include "sdk/interfaces.hpp"
#include "core/log.hpp"

namespace nl {

ConVars& ConVars::Instance() {
    static ConVars convars;
    return convars;
}

bool ConVars::Resolve() {
    interface_ = sdk::Interfaces::Instance().Get("VEngineCvar007");
    if (!interface_) {
        Log::Error("error", "convars | VEngineCvar007 not found");
    }
    return interface_ != nullptr;
}

void* ConVars::Find(const char* name) {
    if (!interface_ || !name) return nullptr;
    // VEngineCvar007::FindVar — slot resolved by pattern in the production build.
    using FindFn = void* (*)(void*, const char*);
    auto** vtable = *reinterpret_cast<void***>(interface_);
    auto fn = reinterpret_cast<FindFn>(vtable[5]);
    return fn ? fn(interface_, name) : nullptr;
}

bool ConVars::GetBool(const char* name, bool fallback) {
    void* var = Find(name);
    if (!var) return fallback;
    return *reinterpret_cast<bool*>(reinterpret_cast<uint8_t*>(var) + 0x30);
}

int ConVars::GetInt(const char* name, int fallback) {
    void* var = Find(name);
    if (!var) return fallback;
    return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(var) + 0x30);
}

float ConVars::GetFloat(const char* name, float fallback) {
    void* var = Find(name);
    if (!var) return fallback;
    return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(var) + 0x30);
}

bool ConVars::SetBool(const char* name, bool value) {
    void* var = Find(name);
    if (!var) return false;
    *reinterpret_cast<bool*>(reinterpret_cast<uint8_t*>(var) + 0x30) = value;
    return true;
}

bool ConVars::SetInt(const char* name, int value) {
    void* var = Find(name);
    if (!var) return false;
    *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(var) + 0x30) = value;
    return true;
}

bool ConVars::SetFloat(const char* name, float value) {
    void* var = Find(name);
    if (!var) return false;
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(var) + 0x30) = value;
    return true;
}

} // namespace nl
