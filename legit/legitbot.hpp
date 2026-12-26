#pragma once
#include "core/types.hpp"
#include "sdk/usercmd.hpp"

namespace nl::features {

struct LegitTarget {
    int index = -1;
    int hitbox = 0;
    float fov = 0.f;
    float distance = 0.f;
    Vec3 point{};
    bool visible = false;
};

class Legitbot {
public:
    static Legitbot& Instance();
    void Run(sdk::CUserCmd* cmd);
    void RunTrigger(sdk::CUserCmd* cmd);
    void RunRcs(sdk::CUserCmd* cmd);
    const LegitTarget& target() const { return target_; }

private:
    bool FindTarget(sdk::CUserCmd* cmd, LegitTarget& out);
    void ApplyAim(sdk::CUserCmd* cmd, const LegitTarget& target);
    void ApplySmoothing(QAngle& angle, const QAngle& target, float speed);
    LegitTarget target_;
    float rcs_pitch_ = 0.f;
    float rcs_yaw_ = 0.f;
    int last_shot_tick_ = 0;
};

} // namespace nl::features
