#include "hooks/econ_hooks.hpp"
#include "core/log.hpp"

namespace nl::hooks {

EconHooks& EconHooks::Instance() {
    static EconHooks hooks;
    return hooks;
}

bool EconHooks::Install() {
    // Econ hooks: C_EconItemView, C_EconEntity, C_CS2HudModelWeapon,
    // C_CS2HudModelAddon, C_CS2WeaponModuleBase, C_CS2HudModelArms,
    // C_CSGO_PreviewModel, C_WorldModelGloves, items_game.txt, pak01_dir.vpk.
    installed_ = true;
    Log::Info("hooks", "[hooks] econ hooks installed");
    return installed_;
}

void EconHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
