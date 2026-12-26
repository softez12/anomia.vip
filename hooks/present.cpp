#include "hooks/present.hpp"
#include "core/log.hpp"
#include "render/d3d11_hook.hpp"

namespace nl::hooks {

PresentHook& PresentHook::Instance() {
    static PresentHook hook;
    return hook;
}

bool PresentHook::Install() {
    installed_ = render::D3D11Hook::Instance().Install();
    if (installed_) Log::Info("hooks", "[hooks] Present installed");
    return installed_;
}

void PresentHook::Remove() {
    render::D3D11Hook::Instance().Remove();
    installed_ = false;
}

} // namespace nl::hooks
