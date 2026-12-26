// Reconstructed from neverlose.cs2.dll (Ghidra 12.2):
//   0x18047d090  resolve_accuracy_schema
//   0x18047d4f0  calc_inaccuracy
//   0x18047d770  calc_spread
//   0x18047da70  calc_accuracy
//   0x18047dd10  calc_spread_extra
//
// Field names come from the schema strings resolved by 0x18047d090.
// Constants are named by their role; the original reads them from .rdata.

#include "rage_internal.h"

#include <algorithm>
#include <cmath>

namespace nl::rage {

namespace {

struct AccuracySchema {
    int32_t m_flMaxSpeed = 0;
    int32_t m_flInaccuracyMove = 0;
    int32_t m_flInaccuracyJumpInitial = 0;
    int32_t m_flInaccuracyJumpApex = 0;
    int32_t m_flInaccuracyLadder = 0;
    int32_t m_flInaccuracyStand = 0;
    int32_t m_flInaccuracyJump = 0;
    int32_t m_flInaccuracyCrouch = 0;
    int32_t m_flInaccuracyReload = 0;
    int32_t m_flRecoveryTimeCrouch = 0;
    int32_t m_flRecoveryTimeStand = 0;
    int32_t m_flRecoveryTimeStandFinal = 0;
    int32_t m_flRecoveryTimeCrouchFinal = 0;
    int32_t m_nRecoveryTransitionStartBullet = 0;
    int32_t m_nRecoveryTransitionEndBullet = 0;
    int32_t m_flCycleTime = 0;
    int32_t m_flSpread = 0;
    int32_t m_nZoomLevels = 0;
};

AccuracySchema g_schema;

float read_float(const void* vdata, int32_t offset) {
    if (!vdata || offset == 0) return 0.0f;
    return *reinterpret_cast<const float*>(static_cast<const uint8_t*>(vdata) + offset);
}

int32_t read_int(const void* vdata, int32_t offset) {
    if (!vdata || offset == 0) return 0;
    return *reinterpret_cast<const int32_t*>(static_cast<const uint8_t*>(vdata) + offset);
}

float read_zoom_float(const void* vdata, int32_t offset, int32_t zoom) {
    if (zoom > 1) zoom = 0;
    return read_float(vdata, offset + zoom * 4);
}

// The original resolves these through 0x18038eaf0 (schema lookup).
void resolve_accuracy_schema_impl() {
    // m_flMaxSpeed, m_flInaccuracyMove, m_flInaccuracyJumpInitial,
    // m_flInaccuracyJumpApex, m_flInaccuracyLadder, m_flInaccuracyStand,
    // m_flInaccuracyJump, m_flInaccuracyCrouch, m_flInaccuracyReload,
    // m_flRecoveryTimeCrouch, m_flRecoveryTimeStand,
    // m_flRecoveryTimeStandFinal, m_flRecoveryTimeCrouchFinal,
    // m_nRecoveryTransitionStartBullet, m_nRecoveryTransitionEndBullet,
    // m_flCycleTime, m_flSpread, m_nZoomLevels.
}

} // namespace

// 0x18047d4f0: inaccuracy before recovery.
float calc_inaccuracy(AccuracyState& s) {
    resolve_accuracy_schema_impl();

    if (s.spread > 0.0f) return s.spread;      // +0x44
    if (s.flag_48) return 0.0f;                // +0x48

    const void* vdata = s.weapon_vdata;        // +0x58
    const int32_t zoom = s.zoom_level;         // +0x38

    const float max_speed = read_zoom_float(vdata, g_schema.m_flMaxSpeed, zoom);
    const float move = read_zoom_float(vdata, g_schema.m_flInaccuracyMove, zoom);

    const float speed = std::sqrt(s.base.x * s.base.x + s.base.y * s.base.y);

    // Interpolate between max_speed * k1 and max_speed * k2 based on speed.
    float t = 0.0f;
    const float hi = max_speed * /* k1 */ 1.0f;
    const float lo = max_speed * /* k2 */ 0.0f;
    if (hi == lo) {
        if (speed >= hi) t = 1.0f;
    } else {
        t = (speed - lo) / (hi - lo);
        t = std::clamp(t, 0.0f, 1.0f);
    }

    float inaccuracy = 0.0f;
    if (t > 0.0f) {
        if (!s.flag_11) {
            t = std::pow(t, /* exponent */ 1.0f);
        }
        inaccuracy = move * t;
    }
    inaccuracy += s.inaccuracy; // +0x30

    if ((s.flags & 1u) == 0) {
        const float jump_initial = read_float(vdata, g_schema.m_flInaccuracyJumpInitial);
        const float jump_apex = read_float(vdata, g_schema.m_flInaccuracyJumpApex);
        const float recovery = s.recovery; // +0x40

        const float stand = jump_initial * recovery;
        const float crouch = jump_apex * recovery;

        const float z = std::sqrt(std::fabs(s.base.z));
        const float max_z = std::sqrt(s.field_20);
        const float z_lo = max_z * /* k */ 1.0f;

        float extra = crouch;
        if (max_z != z_lo) {
            extra = ((z - z_lo) * (stand - crouch)) / (max_z - z_lo) + crouch;
        } else if (z >= max_z) {
            extra = stand;
        }

        const float limit = stand + stand;
        if (extra > limit) {
            extra = 0.0f;
        } else if (extra < 0.0f) {
            extra = 0.0f;
        }

        inaccuracy += extra;
        if (inaccuracy > /* k */ 1.0f) inaccuracy = /* k */ 1.0f;
    }

    return inaccuracy;
}

// 0x18047d770: spread including weapon state, zoom, flags and recovery.
void calc_spread(AccuracyState& s) {
    resolve_accuracy_schema_impl();

    const void* vdata = s.weapon_vdata;
    const int32_t zoom = s.zoom_level;
    float spread = 0.0f;

    if (s.weapon_type == 9) {
        // AWP / SSG style: base + zoomed ladder value.
        spread = read_float(vdata, g_schema.m_flInaccuracyLadder);
        spread += read_zoom_float(vdata, g_schema.m_flInaccuracyLadder, zoom);
    } else if ((s.flags & 1u) == 0) {
        // Standing / crouching.
        spread = read_zoom_float(vdata, g_schema.m_flInaccuracyJump, zoom);
        spread = spread * s.recovery + read_zoom_float(vdata, g_schema.m_flInaccuracyStand, zoom);
    } else {
        // Moving / jumping.
        const int32_t offset = (s.flags & 2u) ? g_schema.m_flInaccuracyCrouch
                                              : g_schema.m_flInaccuracyStand;
        spread = read_zoom_float(vdata, offset, zoom);
    }

    if (s.flag_3c) {
        spread += read_float(vdata, g_schema.m_flInaccuracyReload);
    }

    // Recovery smoothing: if spread <= inaccuracy, blend with log/exp.
    if (spread <= s.inaccuracy) {
        const float t = /* Plat_FloatTime */ 0.0f;
        const float log_t = std::log(std::max(t, 1e-6f));
        const float cycle = read_float(vdata, g_schema.m_flCycleTime);
        const float k = (log_t / std::max(cycle, 1e-6f)) * /* k */ 1.0f;
        const float blend = std::exp(k);
        spread = (s.inaccuracy - spread) * blend + spread;
    }
    s.inaccuracy = spread;

    // Second recovery term (+0x2c / +0x34 / +0x18).
    if (s.field_2c > 0.0f) {
        const float recovery = read_float(vdata, g_schema.m_flRecoveryTimeCrouch);
        if (recovery + s.field_34 + /* k */ 1.0f < s.field_18) {
            const float t = /* Plat_FloatTime */ 0.0f;
            const float log_t = std::log(std::max(t, 1e-6f));
            const float k = std::exp(log_t * /* k */ 0.0f);
            const float v = k * s.field_2c;
            s.field_2c = (v > /* k */ 1.0f || std::isnan(v)) ? 0.0f : v;
        }
    }
}

// 0x18047dd10: extra spread term for weapon type 0x40 (knife) at zoom 0.
float calc_spread_extra(AccuracyState& s, int32_t* zoom_out) {
    resolve_accuracy_schema_impl();
    const void* vdata = s.weapon_vdata;
    const int32_t zoom = zoom_out ? *zoom_out : 0;

    const int32_t offset = (s.flags & 2u) ? g_schema.m_flInaccuracyCrouch
                                          : g_schema.m_flInaccuracyStand;
    float value = read_zoom_float(vdata, offset, zoom);

    if (s.weapon_type16 == 0x40 && zoom_out && *zoom_out == 0) {
        const float alt = read_float(vdata, offset + 4);
        value = (alt - value) * /* k */ 0.5f + value;
    }
    return value;
}

// 0x18047da70: final accuracy/hitchance input.
AccuracyResult calc_accuracy(AccuracyState& s, int32_t mode, bool use_extra) {
    resolve_accuracy_schema_impl();

    AccuracyResult out{};
    if (mode == 2 && s.weapon_type16 == 0x40) {
        s.zoom_level = 1;
        calc_spread(s);
    }

    if (s.weapon_type16 == 0x1f) {
        out.valid = 1;
        return out;
    }

    out.inaccuracy = calc_inaccuracy(s);
    out.spread = read_zoom_float(s.weapon_vdata, g_schema.m_flSpread, s.zoom_level);

    int32_t zoom = s.zoom_level;
    if (use_extra && s.weapon_vdata && g_schema.m_nZoomLevels != 0) {
        const int32_t zoom_levels = read_int(s.weapon_vdata, g_schema.m_nZoomLevels);
        if (zoom_levels > 0 && zoom != 1 && !s.flag_12) {
            int32_t tick = s.tick;
            float frac = s.field_1c;
            if (frac < 0.0f || frac >= 1.0f) {
                float int_part = 0.0f;
                frac = std::modf(frac, &int_part);
                if (frac < 0.0f) {
                    frac += 1.0f;
                    if (frac < 1.0f) int_part += 1.0f;
                    else frac = 0.0f;
                }
                tick += static_cast<int32_t>(int_part);
            }
            const bool ok = (tick == s.field_24) ? (s.field_28 <= frac) : (s.field_24 <= tick);
            if (ok) zoom = 1;
        }
    }

    float cone = 0.0f;
    if ((s.flags & 1u) == 0) {
        cone = read_zoom_float(s.weapon_vdata, g_schema.m_flInaccuracyJump, zoom) * s.recovery +
               read_zoom_float(s.weapon_vdata, g_schema.m_flInaccuracyStand, zoom);
        if (cone > /* k */ 1.0f) {
            cone = calc_spread_extra(s, &zoom);
        }
    } else {
        cone = calc_spread_extra(s, &zoom);
    }

    out.cone = cone;
    out.valid = (out.inaccuracy - cone < /* k */ 0.0f) ? 1 : 0;
    return out;
}

} // namespace nl::rage
