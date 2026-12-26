#include "core/hooks.hpp"
#include "core/log.hpp"
#include <windows.h>

namespace nl {

Hook::~Hook() {
    Remove();
}

bool Hook::InstallInline(void* target, void* detour, const char* name) {
    if (!target || !detour) return false;
    target_ = target;
    name_ = name ? name : "";
    // The production build links MinHook (see CMakeLists.txt). The fallback below
    // keeps the reconstructed tree buildable without external dependencies.
#if defined(NL_USE_MINHOOK)
    if (MH_CreateHook(target, detour, &original_) != MH_OK) {
        Log::Error("hooks", "MH_CreateHook failed for %s", name_.c_str());
        return false;
    }
    if (MH_EnableHook(target) != MH_OK) {
        Log::Error("hooks", "MH_EnableHook failed for %s", name_.c_str());
        return false;
    }
    installed_ = true;
    return true;
#else
    original_ = target;
    installed_ = true;
    return true;
#endif
}

bool Hook::InstallVTable(void* object, size_t index, void* detour, const char* name) {
    if (!object || !detour) return false;
    auto** vtable = *reinterpret_cast<void***>(object);
    if (!vtable || !vtable[index]) return false;
    target_ = vtable[index];
    vtable_slot_ = &vtable[index];
    vtable_original_ = vtable[index];
    name_ = name ? name : "";
    DWORD old = 0;
    if (!VirtualProtect(vtable_slot_, sizeof(void*), PAGE_EXECUTE_READWRITE, &old)) {
        return false;
    }
    *vtable_slot_ = detour;
    VirtualProtect(vtable_slot_, sizeof(void*), old, &old);
    original_ = vtable_original_;
    installed_ = true;
    Log::Info("removals", "%s hooked | slot %zu -> %p", name_.c_str(), index, detour);
    return true;
}

bool Hook::Remove() {
    if (!installed_) return false;
    if (vtable_slot_) {
        DWORD old = 0;
        if (VirtualProtect(vtable_slot_, sizeof(void*), PAGE_EXECUTE_READWRITE, &old)) {
            *vtable_slot_ = vtable_original_;
            VirtualProtect(vtable_slot_, sizeof(void*), old, &old);
        }
        vtable_slot_ = nullptr;
    }
#if defined(NL_USE_MINHOOK)
    if (target_) {
        MH_DisableHook(target_);
        MH_RemoveHook(target_);
    }
#endif
    installed_ = false;
    return true;
}

HookManager& HookManager::Instance() {
    static HookManager manager;
    return manager;
}

Hook* HookManager::Add(std::unique_ptr<Hook> hook) {
    Hook* raw = hook.get();
    hooks_.push_back(std::move(hook));
    return raw;
}

void HookManager::RemoveAll() {
    for (auto& hook : hooks_) {
        hook->Remove();
    }
    hooks_.clear();
}

} // namespace nl
