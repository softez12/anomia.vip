#include "sdk/interfaces.hpp"
#include "core/log.hpp"
#include "core/module.hpp"
#include <windows.h>

namespace sdk {

namespace {
using CreateInterfaceFn = void* (*)(const char* name, int* return_code);

void* CreateInterfaceFrom(const char* module_name, const char* name) {
    const nl::ModuleInfo module = nl::FindModule(module_name);
    if (!module.valid()) return nullptr;
    auto fn = reinterpret_cast<CreateInterfaceFn>(nl::FindExport(module, "CreateInterface"));
    if (!fn) return nullptr;
    int code = 0;
    return fn(name, &code);
}
} // namespace

Interfaces& Interfaces::Instance() {
    static Interfaces interfaces;
    return interfaces;
}

bool Interfaces::Resolve() {
    const char* modules[] = {"client.dll", "engine2.dll", "schemasystem.dll", "materialsystem2.dll",
                             "panorama.dll", "particles.dll", "scenesystem.dll", "meshsystem.dll",
                             "soundsystem.dll", "localize.dll", "networksystem.dll", "resourcesystem.dll",
                             "worldrenderer.dll", "rendersystemdx11.dll"};
    for (const char* name : kInterfaceNames) {
        for (const char* module : modules) {
            if (void* ptr = CreateInterfaceFrom(module, name)) {
                cache_[name] = ptr;
                break;
            }
        }
    }
    return !cache_.empty();
}

void* Interfaces::Get(const char* name) {
    if (!name) return nullptr;
    auto it = cache_.find(name);
    if (it != cache_.end()) return it->second;
    const char* modules[] = {"client.dll", "engine2.dll", "schemasystem.dll", "materialsystem2.dll",
                             "panorama.dll", "particles.dll", "scenesystem.dll", "meshsystem.dll",
                             "soundsystem.dll", "localize.dll", "networksystem.dll", "resourcesystem.dll",
                             "worldrenderer.dll", "rendersystemdx11.dll"};
    for (const char* module : modules) {
        if (void* ptr = CreateInterfaceFrom(module, name)) {
            cache_[name] = ptr;
            return ptr;
        }
    }
    nl::Log::Error("error", "interface %s not found", name);
    return nullptr;
}

} // namespace sdk
