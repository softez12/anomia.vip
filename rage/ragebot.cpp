#include "rage/ragebot.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "rage/auto_stop.hpp"
#include "rage/backtrack.hpp"
#include "rage/damage.hpp"
#include "rage/double_tap.hpp"
#include "rage/duck_peek.hpp"
#include "rage/hitchance.hpp"
#include "rage/limiters.hpp"
#include "rage/penetration.hpp"
#include "rage/resolver.hpp"
#include "rage/weapon_presets.hpp"
#include "sdk/entity.hpp"
#include "sdk/trace.hpp"
#include "sdk/view.hpp"
#include <algorithm>
#include <cmath>

namespace nl::features {

namespace {
constexpr float kPi = 3.14159265358979323846f;

float NormalizeYaw(float yaw) {
    while (yaw > 180.f) yaw -= 360.f;
    while (yaw < -180.f) yaw += 360.f;
    return yaw;
}

float AngleDelta(float a, float b) {
    return NormalizeYaw(a - b);
}

float FovTo(const QAngle& view, const Vec3& from, const Vec3& to) {
    const Vec3 dir = (to - from).normalized();
    const float target_yaw = std::atan2(dir.y, dir.x) * 180.f / kPi;
    const float target_pitch = -std::asin(dir.z) * 180.f / kPi;
    const float dy = AngleDelta(target_yaw, view.yaw);
    const float dp = target_pitch - view.pitch;
    return std::sqrt(dy * dy + dp * dp);
}

int HitboxForGroup(int group) {
    switch (group) {
        case 0: return 0; // head
        case 1: return 1; // neck
        case 2: return 2; // chest
        case 3: return 3; // stomach
        case 4: return 4; // pelvis
        case 5: return 5; // arms
        case 6: return 6; // legs
        default: return 0;
    }
}
} // namespace

Ragebot& Ragebot::Instance() {
    static Ragebot ragebot;
    return ragebot;
}

void Ragebot::Reset() {
    targets_.clear();
    last_target_ = -1;
    last_shot_ = {};
}

void Ragebot::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kRagebotEnabled, false)) {
        Reset();
        return;
    }
    if (!Globals::Frame().alive) return;

    RunDoubleTap(cmd);
    RunDuckPeek(cmd);
    RunLimiters(cmd);
    RunPrepareRevolver(cmd);
    RunRemoveSpread(cmd);

    if (!SelectTargets(cmd)) {
        return;
    }
    RageTarget target;
    if (!FindBestTarget(target)) {
        return;
    }
    RunAutoScope(cmd, target);
    RunAutoStop(cmd, target);
    RunForceShot(cmd, target);

    QAngle angle;
    if (!ComputeAim(target, angle)) {
        return;
    }
    RunRefineShot(cmd, target);
    if (ShouldFire(target)) {
        ApplyShot(cmd, target);
    }
}

bool Ragebot::SelectTargets(sdk::CUserCmd* cmd) {
    targets_.clear();
    auto& cfg = Config::Instance();
    const auto& frame = Globals::Frame();
    const sdk::Entity local = sdk::EntityList::Instance().LocalPlayer();
    if (!local.valid()) return false;

    const float max_fov = cfg.GetFloat(cfg::keys::kRagebotMaxFov, 180.f);
    const float max_distance = cfg.GetFloat(cfg::keys::kRagebotLimitersAimFov, 180.f);
    (void)max_distance;
    const QAngle view = cmd->view_angles;
    const Vec3 eye = local.eye_position();

    for (int i = 1; i <= sdk::EntityList::Instance().MaxClients(); ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || entity.dormant() || !entity.alive()) continue;
        if (entity.team() == local.team()) continue;
        if (entity.index() == local.index()) continue;

        const Vec3 origin = entity.origin();
        const Vec3 head = origin + Vec3{0.f, 0.f, 64.f};
        const float fov = FovTo(view, eye, head);
        if (fov > max_fov) continue;

        RageTarget target;
        target.entity = entity;
        target.index = i;
        target.distance = (origin - frame.local_origin).length();
        target.fov = fov;
        target.visible = sdk::Trace::Instance().IsVisible(eye, head, local.index());
        target.hitbox = HitboxForGroup(0);
        target.hit_group = 0;
        target.aim_point = head;
        target.damage = Damage::Instance().Expected(target.entity, target.hit_group, target.hitbox);
        target.hitchance = Hitchance::Instance().Evaluate(target.entity, target.hit_group, target.hitbox);
        target.lethal = target.damage >= static_cast<float>(entity.health());
        targets_.push_back(target);
    }
    return !targets_.empty();
}

bool Ragebot::FindBestTarget(RageTarget& out) {
    if (targets_.empty()) return false;
    auto& cfg = Config::Instance();
    const bool prefer_lethal = cfg.GetBool(cfg::keys::kRagebotLethal, true);
    auto best = targets_.begin();
    for (auto it = targets_.begin(); it != targets_.end(); ++it) {
        if (prefer_lethal && it->lethal != best->lethal) {
            if (it->lethal) best = it;
            continue;
        }
        if (it->fov < best->fov) best = it;
    }
    out = *best;
    return true;
}

bool Ragebot::ComputeAim(const RageTarget& target, QAngle& angle) {
    const auto& frame = Globals::Frame();
    const Vec3 eye = frame.local_eye;
    const Vec3 delta = target.aim_point - eye;
    const float len = delta.length();
    if (len < 1e-3f) return false;
    angle.pitch = -std::asin(delta.z / len) * 180.f / kPi;
    angle.yaw = std::atan2(delta.y, delta.x) * 180.f / kPi;
    angle.roll = 0.f;
    return true;
}

bool Ragebot::ShouldFire(const RageTarget& target) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kRagebotAutomaticFire, true)) return false;
    const float min_damage = cfg.GetFloat(cfg::keys::kRagebotMinDamage, 1.f);
    const float hitchance = cfg.GetFloat(cfg::keys::kRagebotHitchance, 50.f);
    if (target.damage < min_damage) return false;
    if (target.hitchance < hitchance) return false;
    return true;
}

void Ragebot::ApplyShot(sdk::CUserCmd* cmd, const RageTarget& target) {
    QAngle angle;
    if (!ComputeAim(target, angle)) return;
    cmd->view_angles = angle;
    cmd->buttons |= 1; // IN_ATTACK: actually fire (was angles-only, never shot)
    last_target_ = target.index;
    last_shot_tick_ = Globals::Frame().tick;
    ++shot_count_;
    last_shot_ = {target.index, target.hitbox, target.hit_group, target.damage, target.hitchance,
                  target.aim_point, angle, Globals::Frame().tick};
    Log::File("wl_shots.log", "F cmd %d target %d hitbox %d dmg %.1f hc %.1f",
              cmd->command_number, target.index, target.hitbox, target.damage, target.hitchance);
}

void Ragebot::RunAutoScope(sdk::CUserCmd* cmd, const RageTarget& target) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kRagebotAutoScope, false)) return;
    if (!Globals::Frame().scoped) {
        cmd->buttons |= 1 << 11; // IN_ATTACK2
    }
    (void)target;
}

void Ragebot::RunAutoStop(sdk::CUserCmd* cmd, const RageTarget& target) {
    if (!Config::Instance().GetBool(cfg::keys::kRagebotAutoStop, false)) return;
    AutoStop::Instance().Run(cmd, target);
}

void Ragebot::RunForceShot(sdk::CUserCmd* cmd, const RageTarget& target) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kRagebotForceShot, false)) return;
    const float force_hc = cfg.GetFloat(cfg::keys::kRagebotForceShotHitchance, 0.f);
    if (target.hitchance >= force_hc) {
        cmd->buttons |= 1; // IN_ATTACK
    }
}

void Ragebot::RunDoubleTap(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kRagebotDoubleTap, false)) return;
    DoubleTap::Instance().Run(cmd);
}

void Ragebot::RunDuckPeek(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kRagebotDuckPeekAssist, false)) return;
    DuckPeek::Instance().Run(cmd);
}

void Ragebot::RunLimiters(sdk::CUserCmd* cmd) {
    Limiters::Instance().Run(cmd);
}

void Ragebot::RunPrepareRevolver(sdk::CUserCmd* cmd) {
    if (!Config::Instance().GetBool(cfg::keys::kRagebotPrepareRevolver, false)) return;
    if (Globals::Frame().weapon_id == 64) { // weapon_revolver
        cmd->buttons |= 1 << 11;
    }
}

void Ragebot::RunRemoveSpread(sdk::CUserCmd* cmd) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kRagebotRemoveSpread, false)) return;
    const int mode = cfg.GetInt(cfg::keys::kRagebotRemoveSpreadMode, 0);
    (void)mode;
    cmd->random_seed = 0;
}

void Ragebot::RunRefineShot(sdk::CUserCmd* cmd, const RageTarget& target) {
    if (!Config::Instance().GetBool(cfg::keys::kRagebotRefineShot, false)) return;
    (void)cmd;
    (void)target;
}

} // namespace nl::features
