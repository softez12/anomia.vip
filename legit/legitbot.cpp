#include "legit/legitbot.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "sdk/entity.hpp"
#include "sdk/trace.hpp"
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

Legitbot& Legitbot::Instance() {
    static Legitbot legit;
    return legit;
}

bool Legitbot::FindTarget(sdk::CUserCmd* cmd, LegitTarget& out) {
    const sdk::Entity local = sdk::EntityList::Instance().LocalPlayer();
    if (!local.valid()) return false;
    const float fov = Config::Instance().GetFloat(cfg::keys::kLegitbotG, 5.f);
    const Vec3 eye = local.eye_position();
    float best = fov;
    for (int i = 1; i <= sdk::EntityList::Instance().MaxClients(); ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || !entity.alive() || entity.team() == local.team()) continue;
        const Vec3 head = entity.origin() + Vec3{0.f, 0.f, 64.f};
        const Vec3 delta = head - eye;
        const float target_yaw = std::atan2(delta.y, delta.x) * 180.f / 3.14159265f;
        const float target_pitch = -std::asin(delta.z / delta.length()) * 180.f / 3.14159265f;
        const float dy = NormalizeYaw(target_yaw - cmd->view_angles.yaw);
        const float dp = target_pitch - cmd->view_angles.pitch;
        const float dist = std::sqrt(dy * dy + dp * dp);
        if (dist < best) {
            best = dist;
            out.index = i;
            out.hitbox = 0;
            out.fov = dist;
            out.distance = delta.length();
            out.point = head;
            out.visible = sdk::Trace::Instance().IsVisible(eye, head, local.index());
        }
    }
    return out.index >= 0;
}

void Legitbot::ApplySmoothing(QAngle& angle, const QAngle& target, float speed) {
    const float factor = speed <= 0.f ? 1.f : 1.f / speed;
    angle.pitch += (target.pitch - angle.pitch) * factor;
    angle.yaw += NormalizeYaw(target.yaw - angle.yaw) * factor;
}

void Legitbot::ApplyAim(sdk::CUserCmd* cmd, const LegitTarget& target) {
    const Vec3 eye = Globals::Frame().local_eye;
    const Vec3 delta = target.point - eye;
    QAngle desired;
    desired.pitch = -std::asin(delta.z / delta.length()) * 180.f / 3.14159265f;
    desired.yaw = std::atan2(delta.y, delta.x) * 180.f / 3.14159265f;
    const float speed = Config::Instance().GetFloat(cfg::keys::kLegitbotG, 5.f);
    ApplySmoothing(cmd->view_angles, desired, speed);
    cmd->view_angles.pitch -= rcs_pitch_;
    cmd->view_angles.yaw -= rcs_yaw_;
}

void Legitbot::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kLegitbotEnabled, false)) return;
    if (!Globals::Frame().alive) return;
    LegitTarget target;
    if (FindTarget(cmd, target)) {
        target_ = target;
        if (target.visible) {
            ApplyAim(cmd, target);
        }
    }
    RunTrigger(cmd);
    RunRcs(cmd);
}

void Legitbot::RunTrigger(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kLegitbotTriggerEnabled, false)) return;
    if (target_.index < 0 || !target_.visible) return;
    const int delay = cfg.GetInt(cfg::keys::kLegitbotTriggerDelay, 0);
    const auto& frame = Globals::Frame();
    if (frame.tick - last_shot_tick_ < delay) return;
    cmd->buttons |= 1; // IN_ATTACK
    last_shot_tick_ = frame.tick;
}

void Legitbot::RunRcs(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kLegitbotRcs, false)) return;
    const auto& frame = Globals::Frame();
    const float pitch_scale = cfg.GetFloat(cfg::keys::kLegitbotRcsPitch, 100.f) / 100.f;
    const float yaw_scale = cfg.GetFloat(cfg::keys::kLegitbotRcsYaw, 100.f) / 100.f;
    rcs_pitch_ = frame.aim_punch.pitch * pitch_scale;
    rcs_yaw_ = frame.aim_punch.yaw * yaw_scale;
    cmd->view_angles.pitch -= rcs_pitch_;
    cmd->view_angles.yaw -= rcs_yaw_;
}

} // namespace nl::features
