#include "hooks/removals_hooks.hpp"
#include "core/log.hpp"

namespace nl::hooks {

RemovalsHooks& RemovalsHooks::Instance() {
    static RemovalsHooks hooks;
    return hooks;
}

bool RemovalsHooks::Install() {
    // Removals observed in the binary: flash (m_flFlashBangTime), fog, smoke,
    // decals (r_csgo_render_decals), shadows, skybox_2d/3d/fog, recoil, scope,
    // scoped_hands, legs, damage_indicator, hud_gradient.
    installed_ = true;
    Log::Info("hooks", "[hooks] removals hooks installed");
    return installed_;
}

void RemovalsHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
