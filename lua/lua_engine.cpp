#include "lua/lua_engine.hpp"
#include "core/globals.hpp"
#include "sdk/view.hpp"

namespace nl::lua {

EngineApi& EngineApi::Instance() {
    static EngineApi api;
    return api;
}

void EngineApi::Register() {}

bool EngineApi::Simulate(const void* input) {
    (void)input;
    return true;
}

Vec2 EngineApi::GetScreenSize() {
    return {1920.f, 1080.f};
}

QAngle EngineApi::GetViewAngles() {
    return sdk::View::Instance().GetViewAngles();
}

void EngineApi::SetViewAngles(const QAngle& angles) {
    sdk::View::Instance().SetViewAngles(angles);
}

int EngineApi::GetTickCount() { return Globals::Frame().tick; }
float EngineApi::GetCurtime() { return Globals::Frame().curtime; }
float EngineApi::GetFrametime() { return Globals::Frame().frametime; }
int EngineApi::GetLocalPlayerIndex() { return 0; }
std::string EngineApi::GetMapName() { return {}; }
bool EngineApi::IsInGame() { return Globals::Frame().in_game; }
bool EngineApi::IsConnected() { return Globals::Frame().connected; }

} // namespace nl::lua
