#pragma once
#include "core/types.hpp"
#include <vector>

namespace nl::lua {

struct LuaSimTick {
    Vec3 origin{};
    Vec3 velocity{};
    QAngle angles{};
    int flags = 0;
    float duck = 0.f;
    bool on_ground = false;
};

class PredictionApi {
public:
    static PredictionApi& Instance();
    void Register();
    std::vector<LuaSimTick> Simulate(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks);
    std::vector<LuaSimTick> Pixelsurf(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks);
    std::vector<LuaSimTick> TextureBug(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks);
    std::vector<LuaSimTick> Planner(const Vec3& origin, const Vec3& velocity, const QAngle& angles, int ticks);
};

} // namespace nl::lua
