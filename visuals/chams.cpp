#include "visuals/chams.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "sdk/entity.hpp"

namespace nl::features {

Chams& Chams::Instance() {
    static Chams chams;
    return chams;
}

ChamsSettings Chams::SettingsFor(const char* target) const {
    ChamsSettings settings;
    auto& cfg = Config::Instance();
    const std::string prefix = std::string("targets.") + target + ".chams.";
    settings.enabled = cfg.GetBool(prefix + "visible", false) || cfg.GetBool(prefix + "occluded", false);
    settings.visible = cfg.GetColor(prefix + "visible", Color{255, 255, 255, 255});
    settings.occluded = cfg.GetColor(prefix + "occluded", Color{255, 0, 0, 255});
    settings.overlay = cfg.GetBool(prefix + "overlay", false);
    return settings;
}

void Chams::ApplyOverride(void* entity, const ChamsSettings& settings) {
    (void)entity;
    (void)settings;
}

void Chams::ApplyEnemy() {
    const ChamsSettings settings = SettingsFor("enemy");
    if (!settings.enabled) return;
    for (int i = 1; i <= sdk::EntityList::Instance().MaxClients(); ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || !entity.alive() || !entity.is_enemy()) continue;
        ApplyOverride(entity.raw(), settings);
    }
}

void Chams::ApplyTeam() {
    const ChamsSettings settings = SettingsFor("team");
    if (!settings.enabled) return;
    for (int i = 1; i <= sdk::EntityList::Instance().MaxClients(); ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || !entity.alive() || entity.is_enemy()) continue;
        ApplyOverride(entity.raw(), settings);
    }
}

void Chams::ApplyLocal() {
    const ChamsSettings settings = SettingsFor("local");
    if (!settings.enabled) return;
    ApplyOverride(sdk::EntityList::Instance().LocalPlayer().raw(), settings);
}

void Chams::ApplyRagdolls() {
    const ChamsSettings settings = SettingsFor("ragdolls");
    if (!settings.enabled) return;
}

void Chams::Run() {
    ApplyEnemy();
    ApplyTeam();
    ApplyLocal();
    ApplyRagdolls();
}

void Chams::OnFrameStage(int stage) {
    if (stage == 5) { // FRAME_RENDER_START
        Run();
    }
}

} // namespace nl::features
