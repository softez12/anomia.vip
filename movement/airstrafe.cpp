#include "movement/airstrafe.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include <cmath>

namespace nl::features {

AirStrafe& AirStrafe::Instance() {
    static AirStrafe strafe;
    return strafe;
}

void AirStrafe::Run(sdk::CUserCmd* cmd) {
    if (!cmd || !Config::Instance().GetBool(cfg::keys::kMovementAirstrafe, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) return;
    const float yaw = cmd->view_angles.yaw * 3.14159265f / 180.f;
    const float speed = frame.velocity;
    turn_ = speed > 0.f ? 30.f / speed : 0.f;
    cmd->forward_move = Vec3{std::cos(yaw), std::sin(yaw), 0.f};
    cmd->left_move = Vec3{-std::sin(yaw), std::cos(yaw), 0.f};
}

} // namespace nl::features
