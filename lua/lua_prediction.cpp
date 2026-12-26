#include "lua/lua_prediction.hpp"
#include "sdk/prediction.hpp"

namespace nl::lua {

PredictionApi& PredictionApi::Instance() {
    static PredictionApi api;
    return api;
}

void PredictionApi::Register() {}

std::vector<LuaSimTick> PredictionApi::Simulate(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks) {
    sdk::SimInput input;
    input.move = origin;
    input.angles = angles;
    input.tick = 0;
    std::vector<LuaSimTick> out;
    for (const auto& tick : sdk::Prediction::Instance().Run(input, ticks)) {
        out.push_back({tick.origin, tick.velocity, tick.angles, tick.flags, tick.duck, tick.on_ground});
    }
    (void)velocity;
    return out;
}

std::vector<LuaSimTick> PredictionApi::Pixelsurf(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks) {
    return Simulate(origin, velocity, angles, ticks);
}

std::vector<LuaSimTick> PredictionApi::TextureBug(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks) {
    return Simulate(origin, velocity, angles, ticks);
}

std::vector<LuaSimTick> PredictionApi::Planner(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks) {
    return Simulate(origin, velocity, angles, ticks);
}

} // namespace nl::lua
