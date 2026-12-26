// Reconstructed trace / penetration / damage / shot resolution.
// Addresses:
//   0x18045d020  trace_bullet_penetration
//   0x180430a40  trace_bullet_penetration_alt
//   0x18047b190  validate_shot_record
//   0x18047b4a0  resolve_shot_result
//   0x18047c520  on_shot_event
//   0x18047c962  on_shot_event_alt
//   0x18047a980  lagcomp_filter_record
//   0x18047d090  resolve_accuracy_schema (see rage_accuracy.cpp)

#include "rage_internal.h"

#include <algorithm>
#include <cmath>

namespace nl::rage {

// 0x18045d020: trace bullet through walls.  The original loops over
// penetration count, calls 0x180435ca0 (shoot position), 0x18045ad20 (trace
// ray), 0x18045bbe0 (damage application) and 0x18045aa90 (record comparison).
bool trace_bullet_penetration(RageContext& ctx, const Vec3& origin, const Vec3& direction,
                              const PenetrationParams& params, TraceResult* out) {
    if (params.max_walls <= 0) {
        if (out) out->hit = false;
        return false;
    }

    float damage = params.damage;
    Vec3 current = origin;
    for (int32_t wall = 0; wall < params.max_walls; ++wall) {
        TraceResult tr{};
        // 0x18045ad20: trace ray from current along direction.
        // 0x18045aa90: compare against the current record.
        // 0x18045bbe0: apply damage to the hit entity.
        if (!tr.hit) break;
        damage *= params.range_modifier;
        if (damage <= 0.0f) break;
        current = tr.end;
        if (out) *out = tr;
    }
    return out && out->hit;
}

// 0x180430a40: alternative trace/penetration path used by the safe-mode /
// double-tap stages.  It maintains a vector of 0x48-byte trace entries and
// calls 0x180431870, 0x18045bbe0, 0x18045ad20, 0x18047d090/0x18047d4f0.
bool trace_bullet_penetration_alt(RageContext& ctx, const Vec3& origin, const Vec3& direction,
                                  const PenetrationParams& params, TraceResult* out) {
    (void)ctx;
    (void)origin;
    (void)direction;
    (void)params;
    if (out) out->hit = false;
    return false;
}

// 0x18047b190: validate a shot record.  Returns true if the record is still
// valid for resolution; sets status 8 (event timeout), 9 (unregistered shot),
// 10 (damage rejection) or 2 (resolved).
bool validate_shot_record(ShotRecord& shot, int32_t current_tick, int32_t record_tick,
                          const Vec3& eye) {
    (void)eye;
    const int32_t diff = std::abs(shot.tick - current_tick);
    if (diff > 0x95) {
        shot.status = 8;
        return true;
    }
    if (shot.status != 0) return true;

    if (shot.point_count < 1 && shot.tick == -1) {
        if (shot.tick + 3 < current_tick) {
            shot.status = 9;
            return true;
        }
        return false;
    }
    if (shot.resolved) return true;

    // Copy the shot origin into the impact field.
    shot.impact = shot.origin;

    // Extrapolation: if there are at least two points, the original calls
    // 0x1811cca00 with the delta between the last point and the origin.
    if (shot.point_count > 1) {
        const Vec3& last = shot.points[shot.point_count - 1];
        Vec3 delta{last.x - shot.origin.x, last.y - shot.origin.y, last.z - shot.origin.z};
        (void)delta;
        return true;
    }

    int32_t point_index = shot.point_index;
    if (point_index == -1) {
        // Search the global point vector (DAT_181114250..DAT_181114258) for
        // the first point matching the shot origin.
        point_index = 0;
    }
    if (point_index == 0) {
        shot.status = 10;
        return true;
    }
    if (static_cast<float>(point_index) < shot.required_damage &&
        (point_index < 1 || shot.flags > 0)) {
        // 0x18047a980: lagcomp filter.
        return true;
    }
    if (shot.tick != -1) {
        shot.status = 2;
    }
    return true;
}

// 0x47b4a0: resolve shot result and log the `shot cmd=...` line.
void resolve_shot_result(ShotRecord& shot, int32_t cmd, int32_t target, int32_t code,
                         const char* reason, int32_t aimed_hitgroup, int32_t hurt_hitgroup,
                         float hitchance, float damage, bool hurt, bool partial) {
    shot.status = code;
    // 0x180470370: shot cmd=%d target=%d code=%d reason="%s" hg=%d/%d hc=%.3f dmg=%.1f hurt=%d partial=%d
    (void)cmd;
    (void)target;
    (void)reason;
    (void)aimed_hitgroup;
    (void)hurt_hitgroup;
    (void)hitchance;
    (void)damage;
    (void)hurt;
    (void)partial;
}

// 0x18047c520: on-shot event dispatcher.  Status 1/2/3 update the shot record
// and call 0x18047b4a0; it also resolves CHitBox / m_flPenetration / m_nDamage.
void on_shot_event(ShotRecord& shot, int32_t event_type, int32_t cmd, int32_t target,
                   int32_t current_tick) {
    switch (event_type) {
    case 1:
        // Update the record's impact point and hitgroup.
        break;
    case 2:
        // Resolve via 0x180479fb0.
        break;
    case 3:
        // Resolve via 0x18047b4a0.
        resolve_shot_result(shot, cmd, target, shot.status, "unknown", shot.hitgroup,
                            shot.hitgroup, 0.0f, 0.0f, false, false);
        break;
    default:
        break;
    }
    (void)current_tick;
}

// 0x18047c962: second on-shot resolver.
void on_shot_event_alt(ShotRecord& shot, int32_t cmd, int32_t target, int32_t current_tick) {
    on_shot_event(shot, 3, cmd, target, current_tick);
}

// 0x18047a980: lag compensation filter.  Reads sv_lagcomp_filterbyviewangle,
// finds the lagcomp record for the player/tick and checks the view-angle
// filter.  The original uses the engine2 pattern
// `8B B1 ? ? ? ? 48 8B DA 8B 52 40`.
bool lagcomp_filter_record(RageContext& ctx, int32_t player_index, int32_t tick,
                           LagCompRecord* out) {
    (void)ctx;
    (void)player_index;
    (void)tick;
    if (out) *out = LagCompRecord{};
    return false;
}

} // namespace nl::rage
