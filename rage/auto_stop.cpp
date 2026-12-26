#include "rage/auto_stop.hpp"
#include "core/globals.hpp"

namespace nl::features {

AutoStop& AutoStop::Instance() {
    static AutoStop stop;
    return stop;
}

void AutoStop::Run(sdk::CUserCmd* cmd, const RageTarget& target) {
    if (!cmd) return;
    const auto& frame = Globals::Frame();
    if (frame.velocity < 1.f) return;
    // Counter-strafe against the current velocity vector.
    const Vec3 velocity = target.entity.velocity();
    const float speed = velocity.length_2d();
    if (speed < 1.f) return;
    cmd->forward_move = Vec3{-velocity.x / speed, -velocity.y / speed, 0.f};
    cmd->left_move = Vec3{};
    cmd->up_move = Vec3{};
}

} // namespace nl::features
