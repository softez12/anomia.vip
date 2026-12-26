#include "antiaim/antiaim.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "antiaim/fast_weapon_switch.hpp"
#include "antiaim/hide_shots.hpp"
#include "antiaim/leg_movement.hpp"
#include "sdk/entity.hpp"
#include "sdk/view.hpp"
#include <cmath>

namespace nl::features {

namespace {
float NormalizeYaw(float yaw) {
    while (yaw > 180.f) yaw -= 360.f;
    while (yaw < -180.f) yaw += 360.f;
    return yaw;
}
} // namespace

Antiaim& Antiaim::Instance() {
    static Antiaim antiaim;
    return antiaim;
}

void Antiaim::Reset() {
    state_ = {};
    spin_angle_ = 0.f;
}

void Antiaim::SetManual(int side) {
    state_.manual_side = side;
    state_.manual = side != 0;
}

bool Antiaim::ShouldDisable(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    const auto& frame = Globals::Frame();
    if (cfg.GetBool(cfg::keys::kAntiaimDisableOnUse, false) && (cmd->buttons & 1)) return true;
    if (frame.weapon_id == 64 || frame.weapon_id == 61) return true; // revolver / taser
    if (frame.ducking && cfg.GetBool(cfg::keys::kAntiaimJitterDisableAir, false) && !frame.on_ground) return true;
    return false;
}

float Antiaim::ResolvePitch(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    const int mode = cfg.GetInt(cfg::keys::kAntiaimPitch, 0);
    switch (mode) {
        case 0: return cmd->view_angles.pitch;
        case 1: return 89.f;   // down
        case 2: return -89.f;  // up
        case 3: return 0.f;    // zero
        case 4: return cfg.GetFloat(cfg::keys::kAntiaimPitchCustom, 0.f);
        case 5: return 89.f;   // fake down
        case 6: return -89.f;  // fake up
        default: return cmd->view_angles.pitch;
    }
}

float Antiaim::ResolveJitter(float yaw) {
    auto& cfg = Config::Instance();
    const int type = cfg.GetInt(cfg::keys::kAntiaimJitterType, 0);
    const float range = cfg.GetFloat(cfg::keys::kAntiaimJitterRange, 30.f);
    ++jitter_tick_;
    switch (type) {
        case 0: return yaw + ((jitter_tick_ & 1) ? range : -range);
        case 1: return yaw + ((jitter_tick_ & 1) ? range * 0.5f : -range * 0.5f);
        case 2: return yaw + static_cast<float>((jitter_tick_ * 37) % 61 - 30) * (range / 30.f);
        default: return yaw + ((jitter_tick_ & 1) ? range : -range);
    }
}

float Antiaim::ResolveSpin(float yaw) {
    auto& cfg = Config::Instance();
    const float speed = cfg.GetFloat(cfg::keys::kAntiaimSpinSpeed, 10.f);
    const float range = cfg.GetFloat(cfg::keys::kAntiaimSpinRange, 180.f);
    spin_angle_ += speed;
    if (spin_angle_ > range) spin_angle_ = -range;
    return yaw + spin_angle_;
}

float Antiaim::ResolveManual(float yaw) {
    if (!state_.manual) return yaw;
    switch (state_.manual_side) {
        case 1: return yaw + 90.f;   // left
        case 2: return yaw - 90.f;   // right
        case 3: return yaw + 180.f;  // back
        default: return yaw;
    }
}

float Antiaim::ResolveAtTargets(float yaw) {
    const sdk::Entity local = sdk::EntityList::Instance().LocalPlayer();
    if (!local.valid()) return yaw;
    const Vec3 eye = local.eye_position();
    float best = yaw;
    float best_dist = 1e9f;
    for (int i = 1; i <= sdk::EntityList::Instance().MaxClients(); ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || !entity.alive() || entity.team() == local.team()) continue;
        const Vec3 delta = entity.origin() - eye;
        const float dist = delta.length();
        if (dist < best_dist) {
            best_dist = dist;
            best = std::atan2(delta.y, delta.x) * 180.f / 3.14159265f + 180.f;
        }
    }
    return best;
}

float Antiaim::ResolveMouseOverride(float yaw) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kAntiaimMouseOverride, false)) return yaw;
    const float sensitivity = cfg.GetFloat(cfg::keys::kAntiaimMouseOverrideSensitivity, 1.f);
    const float deadzone = cfg.GetFloat(cfg::keys::kAntiaimMouseOverrideDeadzone, 0.05f);
    const float dx = static_cast<float>(Globals::Frame().cmd_number % 7 - 3) * 0.01f;
    if (std::fabs(dx) < deadzone) return yaw;
    return yaw + dx * sensitivity * 90.f;
}

float Antiaim::ResolveYaw(sdk::CUserCmd* cmd, float base_yaw) {
    auto& cfg = Config::Instance();
    const int mode = cfg.GetInt(cfg::keys::kAntiaimYaw, 0);
    float yaw = base_yaw;
    switch (mode) {
        case 0: yaw = base_yaw; break;
        case 1: yaw = base_yaw + 180.f; break;
        case 2: yaw = base_yaw + 90.f; break;
        case 3: yaw = base_yaw - 90.f; break;
        case 4: yaw = ResolveSpin(base_yaw); break;
        case 5: yaw = ResolveJitter(base_yaw); break;
        case 6: yaw = base_yaw + cfg.GetFloat(cfg::keys::kAntiaimYawCustom, 0.f); break;
        case 7: yaw = ResolveAtTargets(base_yaw); break;
        case 8: yaw = ResolveMouseOverride(base_yaw); break;
        default: break;
    }
    if (cfg.GetBool(cfg::keys::kAntiaimJitter, false) && mode != 5) {
        yaw = ResolveJitter(yaw);
    }
    yaw = ResolveManual(yaw);
    yaw += cfg.GetFloat(cfg::keys::kAntiaimYawOffset, 0.f);
    return NormalizeYaw(yaw);
}

void Antiaim::ApplyLegMovement(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kAntiaimLegMovement, false)) return;
    LegMovement::Instance().Run(cmd);
}

void Antiaim::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    state_.active = false;
    if (!cfg.GetBool(cfg::keys::kAntiaimEnabled, false)) {
        return;
    }
    if (!Globals::Frame().alive) return;
    if (ShouldDisable(cmd)) {
        Log::File("wl_antiaim.log", "skip | cmd %d | disabled", cmd->command_number);
        return;
    }

    FastWeaponSwitch::Instance().Run(cmd);
    HideShots::Instance().Run(cmd);

    const float base_yaw = cmd->view_angles.yaw;
    state_.base_yaw = base_yaw;
    state_.pitch = ResolvePitch(cmd);
    state_.yaw = ResolveYaw(cmd, base_yaw);
    state_.active = true;
    state_.hide_shots = HideShots::Instance().active();

    cmd->view_angles.pitch = state_.pitch;
    cmd->view_angles.yaw = state_.yaw;
    ApplyLegMovement(cmd);

    Log::File("wl_antiaim.log", "aa | cmd %d | pitch %.2f yaw %.2f (base %.2f)",
              cmd->command_number, state_.pitch, state_.yaw, base_yaw);
}

} // namespace nl::features
