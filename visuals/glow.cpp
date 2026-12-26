#include "visuals/glow.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "sdk/entity.hpp"

namespace nl::features {

Glow& Glow::Instance() {
    static Glow glow;
    return glow;
}

GlowSettings Glow::Settings() const {
    GlowSettings settings;
    auto& cfg = Config::Instance();
    settings.enabled = cfg.GetBool(cfg::keys::kModelEnemyBehindWalls, false);
    settings.color = cfg.GetColor(cfg::keys::kModelEnemyPlayer, Color{255, 255, 255, 255});
    settings.strength = 1.f;
    return settings;
}

void Glow::Apply(const sdk::Entity& entity, const GlowSettings& settings) {
    (void)entity;
    (void)settings;
}

void Glow::Run() {
    const GlowSettings settings = Settings();
    if (!settings.enabled) return;
    for (int i = 1; i <= sdk::EntityList::Instance().MaxClients(); ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || !entity.alive()) continue;
        if (entity.is_enemy() && settings.enemy) Apply(entity, settings);
        else if (!entity.is_enemy() && settings.team) Apply(entity, settings);
    }
}

} // namespace nl::features
