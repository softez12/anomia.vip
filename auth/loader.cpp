#include "auth/loader.hpp"
#include "core/log.hpp"
#include <windows.h>

namespace nl::auth {

Loader& Loader::Instance() {
    static Loader loader;
    return loader;
}

bool Loader::Init() {
    char path[MAX_PATH]{};
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    directory_ = path;
    const auto slash = directory_.find_last_of("\\/");
    if (slash != std::string::npos) directory_ = directory_.substr(0, slash);
    // Components observed in the binary: NLRelease.dll (this module), neverwin.dll,
    // component.dll, runtime.dll, banner.dll, editor.dll, menu_input.dll,
    // native.payload.dll, launch-component.dll.
    return true;
}

bool Loader::LoadComponent(const std::string& name) {
    for (auto& component : components_) {
        if (component.name == name) {
            component.loaded = true;
            return true;
        }
    }
    components_.push_back({name, directory_ + "\\" + name, true});
    return true;
}

bool Loader::UnloadComponent(const std::string& name) {
    for (auto& component : components_) {
        if (component.name == name) {
            component.loaded = false;
            return true;
        }
    }
    return false;
}

} // namespace nl::auth
