#include "movement/movement.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "sdk/entity.hpp"
#include "sdk/prediction.hpp"
#include "sdk/view.hpp"
#include <cmath>

namespace nl::features {

namespace {
constexpr int kInJump = 1 << 1;
constexpr int kInDuck = 1 << 2;
constexpr int kInForward = 1 << 3;
constexpr int kInBack = 1 << 4;
constexpr int kInMoveLeft = 1 << 9;
constexpr int kInMoveRight = 1 << 10;
} // namespace

Movement& Movement::Instance() {
    static Movement movement;
    return movement;
}

void Movement::Reset() {
    state_ = {};
    jump_ticks_ = edge_ticks_ = pixel_surf_ticks_ = texture_bug_ticks_ = 0;
}

void Movement::RunBunnyhop(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementBunnyhop, false)) return;
    const auto& frame = Globals::Frame();
    if (!frame.on_ground) return;
    cmd->buttons |= kInJump;
    state_.bunnyhop = true;
}

void Movement::RunAirstrafe(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementAirstrafe, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) return;
    const float yaw = cmd->view_angles.yaw;
    const float speed = frame.velocity;
    if (speed < 1.f) return;
    const float dir = (cmd->buttons & kInMoveLeft) ? -1.f : 1.f;
    cmd->forward_move = Vec3{std::cos(yaw * 3.14159265f / 180.f), std::sin(yaw * 3.14159265f / 180.f), 0.f};
    cmd->left_move = Vec3{-std::sin(yaw * 3.14159265f / 180.f) * dir, std::cos(yaw * 3.14159265f / 180.f) * dir, 0.f};
    state_.airstrafe = true;
}

void Movement::RunEdgeJump(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementEdgeJump, false)) return;
    const auto& frame = Globals::Frame();
    if (!frame.on_ground) return;
    if (frame.velocity > 1.f) {
        cmd->buttons |= kInJump;
        state_.edge_jump = true;
    }
}

void Movement::RunJumpbug(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementJumpbug, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) return;
    if (frame.velocity < 0.f) {
        cmd->buttons |= kInDuck;
        state_.jumpbug = true;
    }
}

void Movement::RunLongJump(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementLongJump, false)) return;
    const auto& frame = Globals::Frame();
    if (!frame.on_ground) return;
    cmd->buttons |= kInJump | kInDuck;
    state_.long_jump = true;
}

void Movement::RunMiniJump(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementMiniJump, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) cmd->buttons |= kInJump;
    state_.mini_jump = true;
}

void Movement::RunNullStrafe(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementNullStrafe, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) return;
    cmd->forward_move = Vec3{};
    cmd->left_move = Vec3{};
    state_.null_strafe = true;
}

void Movement::RunPixelSurf(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementPixelSurf, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) {
        pixel_surf_ticks_ = 0;
        return;
    }
    ++pixel_surf_ticks_;
    const int max_ticks = cfg.GetInt(cfg::keys::kMovementPixelSurfMaxTicks, 8);
    if (pixel_surf_ticks_ > max_ticks) return;
    cmd->buttons |= kInDuck;
    state_.pixel_surf = true;
}

void Movement::RunFastLadder(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementFastLadder, false)) return;
    cmd->buttons |= kInForward;
    state_.fast_ladder = true;
}

void Movement::RunFireman(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementFireman, false)) return;
    cmd->buttons |= kInJump;
    state_.fireman = true;
}

void Movement::RunLadderJump(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementLadderJump, false)) return;
    cmd->buttons |= kInJump;
    state_.ladder_jump = true;
}

void Movement::RunMouseLimiter(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementMouseLimiter, false)) return;
    const float divisor = cfg.GetFloat(cfg::keys::kMovementMouseLimiterDivisor, 2.f);
    if (divisor > 0.f) {
        cmd->mouse_dx = static_cast<int>(cmd->mouse_dx / divisor);
        cmd->mouse_dy = static_cast<int>(cmd->mouse_dy / divisor);
    }
    state_.mouse_limiter = true;
}

void Movement::RunQuickStop(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementQuickStop, false)) return;
    const auto& frame = Globals::Frame();
    if (!frame.on_ground || frame.velocity < 1.f) return;
    cmd->forward_move = Vec3{};
    cmd->left_move = Vec3{};
    state_.quick_stop = true;
}

void Movement::RunSlideWalk(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementSlideWalk, false)) return;
    cmd->buttons |= kInDuck;
    state_.slide_walk = true;
}

void Movement::RunStrafeAssist(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kMovementStrafeAssist, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) return;
    const float yaw = cmd->view_angles.yaw;
    cmd->left_move = Vec3{-std::sin(yaw * 3.14159265f / 180.f), std::cos(yaw * 3.14159265f / 180.f), 0.f};
    state_.strafe_assist = true;
}

void Movement::RunTextureBug(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kMovementTextureBug, false)) return;
    const int ticks = cfg.GetInt(cfg::keys::kMovementTextureBugTicks, 4);
    if (texture_bug_ticks_++ >= ticks) return;
    cmd->buttons |= kInDuck;
    state_.texture_bug = true;
}

void Movement::RunNlMovement(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kNlMovementAirStrafe, false)) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground) return;
    const float yaw = cmd->view_angles.yaw;
    cmd->forward_move = Vec3{std::cos(yaw * 3.14159265f / 180.f), std::sin(yaw * 3.14159265f / 180.f), 0.f};
    state_.nl_movement = true;
}

void Movement::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    state_ = {};
    if (!Globals::Frame().alive) return;
    RunBunnyhop(cmd);
    RunAirstrafe(cmd);
    RunEdgeJump(cmd);
    RunJumpbug(cmd);
    RunLongJump(cmd);
    RunMiniJump(cmd);
    RunNullStrafe(cmd);
    RunPixelSurf(cmd);
    RunFastLadder(cmd);
    RunFireman(cmd);
    RunLadderJump(cmd);
    RunMouseLimiter(cmd);
    RunQuickStop(cmd);
    RunSlideWalk(cmd);
    RunStrafeAssist(cmd);
    RunTextureBug(cmd);
    RunNlMovement(cmd);
}

} // namespace nl::features
