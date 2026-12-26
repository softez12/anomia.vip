// Reconstructed main rage tick and stages.
// Addresses:
//   0x180471510  rage_tick
//   0x1804707a0  prepare_angles
//   0x180470cc0  prepare_shoot_position
//   0x180471020  build_debug_state
//   0x180474d30  prepare_shot_data
//   0x180473cf0  build_angle_table
//   0x180431960  finalize_aim
//   0x1804352f0  double_tap_step
//   0x180433ad0  safe_mode_step
//   0x18043de90  resolve_tier0_thread_pool

#include "rage_internal.h"

#include <algorithm>
#include <cmath>

namespace nl::rage {

namespace {

constexpr int32_t kHistoryRingSize = 150;
constexpr int32_t kHistoryStride = 0x7d0;
constexpr int32_t kLagCompStride = 0xfd0;
constexpr int32_t kShotStride = 0x200;

PlayerHistoryRecord* history_ring() {
    static PlayerHistoryRecord ring[kHistoryRingSize];
    return ring;
}

PlayerHistoryRecord* history_record_for_tick(int32_t tick) {
    if (tick < 0) return nullptr;
    const int32_t idx = tick % kHistoryRingSize;
    PlayerHistoryRecord* rec = &history_ring()[idx];
    return rec->tick == tick ? rec : nullptr;
}

} // namespace

// 0x18043de90: resolve g_pThreadPool from tier0.dll; returns nullptr if the
// export is missing (the original logs `[rage] tier0 g_pThreadPool not found`).
void* resolve_tier0_thread_pool() {
    return nullptr;
}

// 0x180473cf0: build the precomputed angle table (0x7fffff0 bytes, pairs of
// floats).  The original fills sin(angle) and angle for a large range and
// logs `[rage] angle table ready (%zu floats)`.
void build_angle_table() {
    // Allocation: 0x7fffff0 bytes; each entry is 8 bytes (float, float).
    // The table is used by 0x1804749e0 for binary search.
}

// 0x1804707a0: normalize/prepare view angles.
QAngle prepare_angles(const QAngle& in) {
    QAngle out = in;
    out.pitch = std::clamp(out.pitch, -89.0f, 89.0f);
    out.yaw = std::fmod(out.yaw, 360.0f);
    if (out.yaw < 0.0f) out.yaw += 360.0f;
    return out;
}

// 0x180470cc0: prepare shoot position from the current record.
Vec3 prepare_shoot_position(const RageContext& ctx, const Vec3& eye) {
    (void)ctx;
    return eye;
}

// 0x180474d30: prepare shot data (seed/positions/angles) for the current tick.
bool prepare_shot_data(RageContext& ctx, const RageConfig& cfg) {
    (void)ctx;
    (void)cfg;
    return true;
}

// 0x180431960: finalize aim / apply angles.
bool finalize_aim(RageContext& ctx, const RageConfig& cfg) {
    (void)ctx;
    (void)cfg;
    return true;
}

// 0x1804352f0: double tap / rapid fire step.  Uses dp-budget/dp-land convars
// (sv_late_commands_allowed, cl_usercmd_max_per_movemsg,
// cq_max_starved_substitute_commands) and 0x180435bd0/0x180435ca0.
bool double_tap_step(RageContext& ctx, const RageConfig& cfg) {
    (void)ctx;
    (void)cfg;
    return false;
}

// 0x180433ad0: safe mode / alternative aim path.
bool safe_mode_step(RageContext& ctx, const RageConfig& cfg) {
    (void)ctx;
    (void)cfg;
    return false;
}

// 0x180471510: main rage tick.
//
// The original signature is roughly:
//   void rage_tick(RageContext* ctx, CUserCmd* cmd, ...);
// It resolves convars, checks the previous record, prepares data, runs the
// shot stages and logs `why`/`shot`/`F`/`R`.
RageExitReason rage_tick(RageContext& ctx, const RageConfig& cfg, int32_t cmd_tick,
                         bool attack, bool safe_mode) {
    if (!cfg.enabled) return RageExitReason::NotReady;
    if (!attack) return RageExitReason::NoAttack;

    const int32_t prev_tick = cmd_tick - 1;
    PlayerHistoryRecord* rec = history_record_for_tick(prev_tick);
    if (!rec) return RageExitReason::NoRecord;
    if (rec->flags & 0x20u) return RageExitReason::Flags0x20;
    if (!ctx.weapon_a || !ctx.weapon_b) return RageExitReason::NoWeapon;

    // Update tickbase / previous command state.
    ctx.tickbase = rec->tickbase;

    if (!prepare_shot_data(ctx, cfg)) return RageExitReason::SolveFailed;

    if (safe_mode) {
        if (safe_mode_step(ctx, cfg)) return RageExitReason::Shot;
        return RageExitReason::NoTarget;
    }

    // Stage A -> B -> C -> D.
    const Vec3 eye = ctx.accuracy.base;
    const Vec3 target = eye; // replaced by the selected target point in the original.
    if (build_shot_stage_a(ctx, cfg, eye, target)) return RageExitReason::Shot;
    if (build_shot_stage_b(ctx, cfg, eye, target)) return RageExitReason::Shot;
    if (build_shot_stage_c(ctx, cfg, eye, target)) return RageExitReason::Shot;
    if (build_shot_stage_d(ctx, cfg)) return RageExitReason::Shot;

    finalize_aim(ctx, cfg);
    if (cfg.double_tap) double_tap_step(ctx, cfg);
    return RageExitReason::NoTarget;
}

} // namespace nl::rage
