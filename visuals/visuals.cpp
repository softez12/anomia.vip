#include "visuals/visuals.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "visuals/chams.hpp"
#include "visuals/esp.hpp"
#include "visuals/glow.hpp"
#include "visuals/hud.hpp"
#include "visuals/removals.hpp"
#include "visuals/world.hpp"
#include "visuals/world_extra.hpp"

namespace nl::features {

Visuals& Visuals::Instance() {
    static Visuals visuals;
    return visuals;
}

void Visuals::Reset() {}

void Visuals::RunEsp() { Esp::Instance().Run(); }
void Visuals::RunChams() { Chams::Instance().Run(); }
void Visuals::RunGlow() { Glow::Instance().Run(); }
void Visuals::RunWorld() { World::Instance().Run(); }
void Visuals::RunHud() { Hud::Instance().Run(); }
void Visuals::RunWorldExtra() { WorldExtra::Instance().Run(); }

void Visuals::Run() {
    if (!Globals::Frame().in_game) return;
    RunEsp();
    RunChams();
    RunGlow();
    RunWorld();
    RunHud();
    RunWorldExtra();
}

void Visuals::OnRender() {
    Esp::Instance().Render();
    Hud::Instance().Render();
    WorldExtra::Instance().Render();
}

void Visuals::OnFrameStage(int stage) {
    Removals::Instance().OnFrameStage(stage);
    Chams::Instance().OnFrameStage(stage);
    World::Instance().OnFrameStage(stage);
}

} // namespace nl::features
