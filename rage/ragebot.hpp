#pragma once
#include "core/types.hpp"
#include "sdk/entity.hpp"
#include "sdk/usercmd.hpp"
#include <vector>

namespace nl::features {

struct RageTarget {
    sdk::Entity entity;
    int index = -1;
    float distance = 0.f;
    float fov = 0.f;
    int hitbox = 0;
    int hit_group = 0;
    float damage = 0.f;
    float hitchance = 0.f;
    bool visible = false;
    bool lethal = false;
    Vec3 aim_point{};
};

struct RageShot {
    int target_index = -1;
    int hitbox = 0;
    int hit_group = 0;
    float damage = 0.f;
    float hitchance = 0.f;
    Vec3 aim_point{};
    QAngle angle{};
    int tick = 0;
};

class Ragebot {
public:
    static Ragebot& Instance();
    void Run(sdk::CUserCmd* cmd);
    void Reset();
    const std::vector<RageTarget>& targets() const { return targets_; }
    const RageShot& last_shot() const { return last_shot_; }

private:
    bool SelectTargets(sdk::CUserCmd* cmd);
    bool FindBestTarget(RageTarget& out);
    bool ComputeAim(const RageTarget& target, QAngle& angle);
    bool ShouldFire(const RageTarget& target);
    void ApplyShot(sdk::CUserCmd* cmd, const RageTarget& target);
    void RunAutoScope(sdk::CUserCmd* cmd, const RageTarget& target);
    void RunAutoStop(sdk::CUserCmd* cmd, const RageTarget& target);
    void RunForceShot(sdk::CUserCmd* cmd, const RageTarget& target);
    void RunDoubleTap(sdk::CUserCmd* cmd);
    void RunDuckPeek(sdk::CUserCmd* cmd);
    void RunLimiters(sdk::CUserCmd* cmd);
    void RunPrepareRevolver(sdk::CUserCmd* cmd);
    void RunRemoveSpread(sdk::CUserCmd* cmd);
    void RunRefineShot(sdk::CUserCmd* cmd, const RageTarget& target);

    std::vector<RageTarget> targets_;
    RageShot last_shot_;
    int last_target_ = -1;
    int last_shot_tick_ = 0;
    int shot_count_ = 0;
};

} // namespace nl::features
