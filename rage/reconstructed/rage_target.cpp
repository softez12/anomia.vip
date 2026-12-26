// Reconstructed target selection / FOV / hitbox / angle helpers.
// Addresses:
//   0x180474460  pack_tick_stamp
//   0x1804744f0  vector_to_angles
//   0x180474680  find_history_tick
//   0x180474850  can_shoot_at_tick
//   0x1804749e0  find_angle_table
//   0x180475f60  calc_aim_angles
//   0x1804768c0  calc_aim_vector
//   0x1804378b0  build_shot_stage_a
//   0x180438770  build_shot_stage_b
//   0x180439250  build_shot_stage_c
//   0x180439c80  build_shot_stage_d
//   0x180433ad0  build_shot_safe_mode

#include "rage_internal.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace nl::rage {

namespace {

constexpr float kRadToDeg = 57.29577951308232f;
constexpr float kDegToRad = 0.017453292519943295f;

float normalize_angle(float a) {
    a = std::fmod(a, 360.0f);
    if (a < 0.0f) a += 360.0f;
    return a;
}

float clamp_pitch(float p) {
    return std::clamp(p, -89.0f, 89.0f);
}

} // namespace

// 0x180474460: pack integer tick and fractional tick into a 64-bit value.
TickStamp pack_tick_stamp(int32_t tick, float fraction) {
    TickStamp out{};
    if (fraction >= 0.0f && fraction < 1.0f) {
        out.tick = tick;
        out.fraction = fraction;
        return out;
    }
    float int_part = 0.0f;
    const float frac = std::modf(fraction, &int_part);
    out.tick = tick + static_cast<int32_t>(int_part);
    out.fraction = frac;
    return out;
}

// 0x1804744f0: CS2 VectorToAngles (atan2/asin), degrees, normalized.
QAngle vector_to_angles(const Vec3& v) {
    QAngle out{};
    if (v.x == 0.0f && v.y == 0.0f) {
        out.pitch = (v.z > 0.0f) ? -90.0f : 90.0f;
        out.yaw = 0.0f;
        return out;
    }
    out.yaw = std::atan2(v.y, v.x) * kRadToDeg;
    const float len_xy = std::sqrt(v.x * v.x + v.y * v.y);
    out.pitch = std::atan2(-v.z, len_xy) * kRadToDeg;
    out.yaw = normalize_angle(out.yaw);
    out.pitch = clamp_pitch(out.pitch);
    return out;
}

// 0x180474680: interpolate tick/fraction from the 32-entry history ring
// (context +0x630, stride 8; count +0x72c, head +0x730).
bool find_history_tick(const RageContext& ctx, int32_t tick, TickStamp* out) {
    (void)ctx;
    (void)tick;
    (void)out;
    return false;
}

// 0x180474850: checks weapon/zoom and whether the next shot can happen at the
// requested tick; uses 0x1804741f0 (cycle time) and 0x180474680.
bool can_shoot_at_tick(const RageContext& ctx, int32_t tick, bool allow_zoom) {
    (void)ctx;
    (void)tick;
    (void)allow_zoom;
    return false;
}

// 0x1804749e0: binary search in the precomputed angle table (0x180473cf0).
float find_angle_table(float angle) {
    // The table is a sorted vector of floats built by 0x180473cf0; the original
    // binary-searches for the closest entry.  The table is global and lazily
    // initialized on first use.
    (void)angle;
    return angle;
}

// 0x180475f60: compute aim angles from local eye position to a target point.
// The original takes a context, a target position, a target record and a
// result struct; it handles quick scope, FOV and pitch/yaw clamping.
QAngle calc_aim_angles(const RageContext& ctx, const Vec3& eye, const Vec3& target) {
    (void)ctx;
    Vec3 delta{target.x - eye.x, target.y - eye.y, target.z - eye.z};
    return vector_to_angles(delta);
}

// 0x1804768c0: vector math for aim direction (normalize, cross, angle).
Vec3 calc_aim_vector(const Vec3& from, const Vec3& to) {
    Vec3 d{to.x - from.x, to.y - from.y, to.z - from.z};
    const float len = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (len <= 0.0f) return Vec3{};
    return Vec3{d.x / len, d.y / len, d.z / len};
}

// 0x1804378b0: stage A.  Checks weapon type/zoom, computes spread, calls
// 0x18045d020 (trace/penetration) and logs the F line via 0x18046ea40.
bool build_shot_stage_a(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target) {
    (void)cfg;
    if (ctx.weapon_type == 2 && ctx.weapon_id == 0x40) {
        // Special-case weapon (revolver/knife?) handled by the original.
    }
    if (!ctx.weapon_a || !ctx.weapon_b) return false;

    const QAngle aim = calc_aim_angles(ctx, eye, target);
    (void)aim;

    // The original calls 0x18045d020 with the trace/penetration parameters and
    // then 0x18046ea40 to write the F line.
    return true;
}

// 0x180438770: stage B.  Checks conditions (velocity/flags/zoom), calls
// 0x18045d020 and 0x18045bbe0 (damage application).
bool build_shot_stage_b(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target) {
    (void)cfg;
    if (!ctx.flag_51) return false;
    if (ctx.weapon_id == 0x1f) return false;

    const float speed = std::sqrt(ctx.accuracy.base.x * ctx.accuracy.base.x +
                                  ctx.accuracy.base.y * ctx.accuracy.base.y);
    if (speed > 0.0f && !ctx.flag_54) return false;

    const QAngle aim = calc_aim_angles(ctx, eye, target);
    (void)aim;
    return true;
}

// 0x180439250: stage C.  Checks velocity/zoom/weapon, calls 0x18045d020.
bool build_shot_stage_c(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target) {
    (void)cfg;
    if (!ctx.flag_51 || ctx.weapon_id == 0x1f) return false;
    if (ctx.accuracy.field_2c > 0.0f && ctx.accuracy.field_2c <= ctx.accuracy.field_18) {
        // Velocity check.
    }
    const QAngle aim = calc_aim_angles(ctx, eye, target);
    (void)aim;
    return true;
}

// 0x180439c80: stage D.  Final check / quick stop.
bool build_shot_stage_d(RageContext& ctx, const RageConfig& cfg) {
    (void)ctx;
    (void)cfg;
    return false;
}

// 0x180433ad0: safe mode / alternative aim path.  Calls 0x180475f60 and
// 0x1804768c0, then 0x180432bf0 / 0x1804326e0 / 0x1804323f0.
bool build_shot_safe_mode(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target) {
    (void)cfg;
    const QAngle aim = calc_aim_angles(ctx, eye, target);
    const Vec3 dir = calc_aim_vector(eye, target);
    (void)aim;
    (void)dir;
    return true;
}

} // namespace nl::rage
