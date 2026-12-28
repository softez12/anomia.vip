#include "movement/nl_movement.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include <cmath>

namespace nl::features {

namespace {
constexpr int kInDuck = 1 << 2;
} // namespace

NlMovement& NlMovement::Instance() {
    static NlMovement movement;
    return movement;
}

void NlMovement::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    const auto& frame = Globals::Frame();
    active_ = false;

    if (cfg.GetBool(cfg::keys::kNlMovementCrouchInAir, false) && !frame.on_ground) {
        cmd->buttons |= kInDuck;
        active_ = true;
    }
    if (!cfg.GetBool(cfg::keys::kNlMovementAirStrafe, false)) return;
    if (frame.on_ground) return;
    const float yaw = cmd->view_angles.yaw * 3.14159265f / 180.f;
    cmd->forward_move = Vec3{std::cos(yaw), std::sin(yaw), 0.f};
    cmd->left_move = Vec3{-std::sin(yaw), std::cos(yaw), 0.f};
    active_ = true;
}

} // namespace nl::features
