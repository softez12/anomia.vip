#include "grenade/grenade.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "sdk/entity.hpp"
#include "sdk/trace.hpp"
#include <cmath>

namespace nl::features {

namespace {
constexpr float kGravity = 800.f;
constexpr float kTick = 1.f / 64.f;
} // namespace

Grenade& Grenade::Instance() {
    static Grenade grenade;
    return grenade;
}

GrenadeTrajectory Grenade::Predict(const Vec3& origin, const Vec3& velocity, int type, float fuse_time) {
    GrenadeTrajectory result;
    result.type = type;
    Vec3 pos = origin;
    Vec3 vel = velocity;
    const int steps = static_cast<int>(fuse_time / kTick);
    result.points.reserve(static_cast<size_t>(steps));
    for (int i = 0; i < steps; ++i) {
        vel.z -= kGravity * kTick;
        const Vec3 next = pos + vel * kTick;
        sdk::TraceResult trace = sdk::Trace::Instance().Line(pos, next);
        if (trace.hit) {
            result.detonation = trace.end_pos;
            result.valid = true;
            return result;
        }
        pos = next;
        result.points.push_back(pos);
    }
    result.detonation = pos;
    result.valid = true;
    return result;
}

bool Grenade::ShouldRelease(const Vec3& origin, const Vec3& velocity, int type) {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kGrenadeReleaseEnabled, false)) return false;
    const float min_damage = cfg.GetFloat(cfg::keys::kGrenadeReleaseMinDamage, 25.f);
    const GrenadeTrajectory trajectory = Predict(origin, velocity, type, 1.5f);
    return trajectory.damage >= min_damage;
}

void Grenade::OnTick() {
    trajectories_.clear();
    if (!Config::Instance().GetBool(cfg::keys::kGrenadePredictionEnabled, false)) return;
    const auto& frame = Globals::Frame();
    if (!frame.alive) return;
    const sdk::Entity local = sdk::EntityList::Instance().LocalPlayer();
    if (!local.valid()) return;
    const Vec3 origin = local.eye_position();
    const Vec3 velocity = local.velocity();
    trajectories_.push_back(Predict(origin, velocity, frame.weapon_id, 1.5f));
}

void Grenade::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kGrenadeReleaseEnabled, false)) return;
    const auto& frame = Globals::Frame();
    if (!frame.alive) return;
    const sdk::Entity local = sdk::EntityList::Instance().LocalPlayer();
    if (!local.valid()) return;
    release_ = ShouldRelease(local.eye_position(), local.velocity(), frame.weapon_id);
    if (release_) {
        cmd->buttons |= 1;
        Log::File("wl_grenade.log", "[grenade] release | cmd %d | weapon %d", cmd->command_number, frame.weapon_id);
    }
}

} // namespace nl::features
