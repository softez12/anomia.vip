#pragma once
#include "core/types.hpp"
#include "sdk/usercmd.hpp"
#include <vector>

namespace nl::features {

struct GrenadeTrajectory {
    std::vector<Vec3> points;
    Vec3 detonation{};
    float damage = 0.f;
    int type = 0;
    bool valid = false;
};

class Grenade {
public:
    static Grenade& Instance();
    void Run(sdk::CUserCmd* cmd);
    void OnTick();
    GrenadeTrajectory Predict(const Vec3& origin, const Vec3& velocity, int type, float fuse_time);
    bool ShouldRelease(const Vec3& origin, const Vec3& velocity, int type);
    const std::vector<GrenadeTrajectory>& trajectories() const { return trajectories_; }

private:
    std::vector<GrenadeTrajectory> trajectories_;
    bool release_ = false;
};

} // namespace nl::features
