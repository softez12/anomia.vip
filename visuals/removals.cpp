#include "visuals/removals.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/hooks.hpp"
#include "core/log.hpp"

namespace nl::features {

Removals& Removals::Instance() {
    static Removals removals;
    return removals;
}

RemovalSettings Removals::Settings() const {
    RemovalSettings settings;
    auto& cfg = Config::Instance();
    settings.flash = cfg.GetBool(cfg::keys::kRemovalsFlash, false);
    settings.fog = cfg.GetBool(cfg::keys::kRemovalsFog, false);
    settings.smoke = cfg.GetBool(cfg::keys::kRemovalsSmoke, false);
    settings.decals = cfg.GetBool(cfg::keys::kRemovalsDecals, false);
    settings.shadows = cfg.GetBool(cfg::keys::kRemovalsShadows, false);
    settings.skybox_2d = cfg.GetBool(cfg::keys::kRemovalsSkybox2d, false);
    settings.skybox_3d = cfg.GetBool(cfg::keys::kRemovalsSkybox3d, false);
    settings.skybox_fog = cfg.GetBool(cfg::keys::kRemovalsSkyboxFog, false);
    settings.recoil = cfg.GetBool(cfg::keys::kRemovalsRecoil, false);
    settings.scope = cfg.GetBool(cfg::keys::kRemovalsScope, false);
    settings.scoped_hands = cfg.GetBool(cfg::keys::kRemovalsScopedHands, false);
    settings.legs = cfg.GetBool(cfg::keys::kRemovalsLegs, false);
    settings.damage_indicator = cfg.GetBool(cfg::keys::kRemovalsDamageIndicator, false);
    settings.hud_gradient = cfg.GetBool(cfg::keys::kRemovalsHudGradient, false);
    return settings;
}

void Removals::Apply(const RemovalSettings& settings) {
    settings_ = settings;
}

void Removals::HookVTable(const char* name, void* object, size_t slot, void* detour) {
    if (!object) {
        Log::Error("error", "removals | %s: vtable not found", name);
        return;
    }
    auto* hook = new Hook();
    if (!hook->InstallVTable(object, slot, detour, name)) {
        Log::Error("error", "removals | %s: hook failed", name);
    }
}

void Removals::Run() {
    Apply(Settings());
}

void Removals::OnFrameStage(int stage) {
    if (stage == 5) Run();
}

} // namespace nl::features
