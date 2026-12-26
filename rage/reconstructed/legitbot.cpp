// Reconstructed legitbot (aimbot + triggerbot + RCS).
// Addresses:
//   0x18029b410  resolve_legit_state
//   0x18029c4f0  legit_damage_penetration
//   0x18029d320  legit_select_target
//   0x1802a0f90  legit_aimbot_tick
//   0x1802a2680  legit_debug_log
//   0x1802a2da0  legit_movement
//   0x1802a93d0  legit_weapon_data
//   0x1802a96b0  legit_seed_log
//   0x1802a98f0  legit_triggerbot

#include "rage_internal.h"

#include <algorithm>
#include <cmath>

namespace nl::rage {

// 0x18029b410: resolve legitbot config/state for the current weapon group.
LegitState resolve_legit_state(const RageContext& ctx) {
    (void)ctx;
    return LegitState{};
}

// 0x18029c4f0: damage/penetration for legitbot.
float legit_damage_penetration(const RageContext& ctx, const Vec3& origin, const Vec3& target,
                               int32_t hitgroup) {
    (void)ctx;
    (void)origin;
    (void)target;
    (void)hitgroup;
    return 0.0f;
}

// 0x18029d320: select the best legitbot target.  Logs reasons:
// `no enemies`, `none visible`, `reaction time`, `outside fov`,
// `min damage / switch delay`, `not able to shoot`, `in air`, `flashed`.
LegitTarget legit_select_target(const RageContext& ctx, const LegitState& state,
                                const QAngle& view_angles) {
    (void)ctx;
    (void)state;
    (void)view_angles;
    return LegitTarget{};
}

// 0x1802a0f90: legitbot aimbot tick.  Handles sensitivity/m_yaw/m_pitch,
// activation modes, smoothing, easing out, curve factor, quick stop,
// target switch delay and mouse override.
QAngle legit_aimbot_tick(const RageContext& ctx, const LegitState& state,
                         const LegitTarget& target, const QAngle& view_angles,
                         const QAngle& punch, float sensitivity) {
    (void)ctx;
    (void)state;
    (void)target;
    (void)punch;
    (void)sensitivity;
    return view_angles;
}

// 0x1802a2da0: legitbot movement (quick stop, bunnyhop, air strafe, edge jump).
void legit_movement(RageContext& ctx, const LegitState& state, bool attack) {
    (void)ctx;
    (void)state;
    (void)attack;
}

// 0x1802a93d0: weapon data/damage for legitbot.
float legit_weapon_data(const RageContext& ctx, int32_t hitgroup) {
    (void)ctx;
    (void)hitgroup;
    return 0.0f;
}

// 0x1802a98f0: triggerbot / hitchance.
bool legit_triggerbot(const RageContext& ctx, const LegitState& state, const LegitTarget& target) {
    (void)ctx;
    (void)state;
    (void)target;
    return false;
}

} // namespace nl::rage
