#include "visuals/world.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "sdk/entity.hpp"

namespace nl::features {

World& World::Instance() {
    static World world;
    return world;
}

void World::ApplyFog() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kWorldFog, false)) return;
    Log::File("wl_world.log", "[ambience] fog | color %08x density %.3f distance %.1f",
              cfg.GetColor(cfg::keys::kWorldFogColor, Color{}).packed(),
              cfg.GetFloat(cfg::keys::kWorldFogDensity, 0.5f),
              cfg.GetFloat(cfg::keys::kWorldFogDistance, 1000.f));
}

void World::ApplyBloom() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kWorldBloom, false)) return;
    (void)cfg.GetFloat(cfg::keys::kWorldBloomAmount, 1.f);
}

void World::ApplyDof() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kWorldDof, false)) return;
    (void)cfg.GetFloat(cfg::keys::kWorldDofNearBlurry, 1.f);
    (void)cfg.GetFloat(cfg::keys::kWorldDofFarBlurry, 1.f);
}

void World::ApplyGamma() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kWorldGamma, false)) return;
    (void)cfg.GetFloat(cfg::keys::kWorldGammaValue, 1.f);
}

void World::ApplyModulation() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kWorldModulation, false)) return;
    (void)cfg.GetColor(cfg::keys::kWorldModulationColor, Color{});
}

void World::ApplyWetness() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kWorldWetness, false)) return;
    (void)cfg.GetFloat(cfg::keys::kWorldWetnessDensity, 1.f);
    (void)cfg.GetFloat(cfg::keys::kWorldWetnessSpeed, 1.f);
}

void World::ApplyWind() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kWorldWind, false)) return;
    (void)cfg.GetFloat(cfg::keys::kWorldWindStrength, 1.f);
    (void)cfg.GetFloat(cfg::keys::kWorldWindDirection, 0.f);
}

void World::Run() {
    ApplyFog();
    ApplyBloom();
    ApplyDof();
    ApplyGamma();
    ApplyModulation();
    ApplyWetness();
    ApplyWind();
}

void World::OnFrameStage(int stage) {
    if (stage == 6) { // FRAME_RENDER_END
        Run();
    }
}

} // namespace nl::features
