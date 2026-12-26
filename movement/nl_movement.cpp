#include "movement/nl_movement.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include <cmath>

namespace nl::features {

NlMovement& NlMovement::Instance() {
    static NlMovement movement;
    return movement;
}

void NlMovement::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    active_ = cfg.GetBool(cfg::keys::kNlMovementAirStrafe, false);
    if (!active_) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) return;
    const float yaw = cmd->view_angles.yaw * 3.14159265f / 180.f;
    cmd->forward_move = Vec3{std::cos(yaw), std::sin(yaw), 0.f};
    cmd->left_move = Vec3{-std::sin(yaw), std::cos(yaw), 0.f};
}

} // namespace nl::features
