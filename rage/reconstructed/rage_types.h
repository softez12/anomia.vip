#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace nl::rage {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct QAngle {
    float pitch = 0.0f;
    float yaw = 0.0f;
    float roll = 0.0f;
};

// Packed tick + fractional tick, as produced by 0x180474460.
struct TickStamp {
    int32_t tick = 0;
    float fraction = 0.0f;
};

enum class Hitbox : int32_t {
    Head = 0,
    Neck = 1,
    Chest = 2,
    Stomach = 3,
    Pelvis = 4,
    LeftArm = 5,
    RightArm = 6,
    LeftLeg = 7,
    RightLeg = 8,
    Feet = 9,
};

enum class ShotStatus : int32_t {
    None = 0,
    Pending = 1,
    Resolved = 2,
    Missed = 3,
    Hit = 4,
    DamageRejected = 5,
    Occluded = 6,
    Extrapolated = 7,
    OutOfRange = 8,
    TooOld = 9,
    Unknown = 10,
};

enum class RageExitReason : int32_t {
    None = 0,
    NotReady,
    NoAttack,
    NoTarget,
    LowDamage,
    LowHitchance,
    KillDelay,
    ReactionTime,
    AimFov,
    DelayShot,
    ReselectEmpty,
    TargetSlot,
    SeededMiss,
    SolveFailed,
    Shot,
    NoRecord,
    Flags0x20,
    NoWeapon,
};

// One entry of the 150-entry player history ring (stride 0x7d0).
struct PlayerHistoryRecord {
    int32_t tick = 0;                 // +0x00
    int32_t state = 0;                // +0x04
    uint8_t pad_08[0x70] = {};
    uint32_t flags = 0;               // +0x78 (m_fFlags; & 0x20 is skipped)
    uint8_t pad_7c[0x44] = {};
    int32_t tickbase = 0;             // +0x120
    uint8_t pad_124[0x34] = {};
    uint32_t shot_flags = 0;          // +0x158
    int32_t sim_tick = 0;             // +0x15c
    float sim_time = 0.0f;            // +0x164
    float sim_time_frac = 0.0f;       // +0x168
    uint8_t pad_16c[0x118] = {};
    int32_t last_shot_tick = -1;      // +0x284
    uint8_t pad_288[0x03] = {};
    uint8_t hit_flag = 0;             // +0x28b
    uint8_t pad_28c[0xd0] = {};
    int32_t limit_a = 0;              // +0x35c
    float limit_b = 0.0f;             // +0x360
    uint8_t pad_364[0x42c] = {};
    int32_t weapon_handle = 0;        // +0x790
    uint8_t pad_794[0x1c] = {};
    void* weapon = nullptr;           // +0x7b0
    uint16_t weapon_type = 0;         // +0x7b8
    uint8_t pad_7ba[0x16] = {};
};

// One entry of the lag compensation ring (stride 0xfd0).
struct LagCompRecord {
    void* player = nullptr;           // +0x00
    uint8_t pad_08[0x08] = {};
    int32_t tick = 0;                 // +0x10
    uint8_t pad_14[0xefc] = {};
    int32_t filter_value = 0;         // +0xf10
};

// One shot record (stride 0x200).
struct ShotRecord {
    int32_t record_tick = 0;          // +0x00
    uint8_t pad_04[0x0c] = {};
    uint8_t resolved = 0;             // +0x10
    uint8_t pad_11[0x03] = {};
    Vec3 origin = {};                 // +0x14
    uint8_t pad_20[0x100] = {};
    float hitchance = 0.0f;           // +0x120
    uint8_t pad_124[0x04] = {};
    uint8_t flag_128 = 0;             // +0x128
    uint8_t pad_129[0x03] = {};
    float hitchance_used = 0.0f;      // +0x12c
    float damage = 0.0f;              // +0x130
    float required_damage = 0.0f;     // +0x134
    int32_t status = 0;               // +0x138
    uint8_t pad_13c = 0;
    uint8_t collided = 0;             // +0x13d
    uint8_t lagcomp_misprediction = 0; // +0x13e
    uint8_t lagcomp_failure = 0;      // +0x13f
    uint8_t flag_140 = 0;             // +0x140
    uint8_t flag_141 = 0;             // +0x141
    uint8_t pad_142[0x02] = {};
    int32_t hitgroup = 0;             // +0x144
    Vec3 impact = {};                 // +0x148
    int32_t point_index = -1;         // +0x154
    uint32_t flags = 0;               // +0x158
    int32_t tick = 0;                 // +0x15c
    uint8_t pad_160[0x20] = {};
    Vec3 points[10] = {};             // +0x180 (10 * 12 bytes)
    int32_t point_count = 0;          // +0x1f8
};

// Accuracy state passed to 0x18047d770 / 0x18047da70.
struct AccuracyState {
    Vec3 base = {};                   // +0x00
    uint32_t flags = 0;               // +0x0c
    uint8_t weapon_type = 0;          // +0x10
    uint8_t flag_11 = 0;              // +0x11
    uint8_t flag_12 = 0;              // +0x12
    uint8_t pad_13 = 0;
    int32_t tick = 0;                 // +0x14
    float field_18 = 0.0f;            // +0x18
    float field_1c = 0.0f;            // +0x1c
    float field_20 = 0.0f;            // +0x20
    int32_t field_24 = 0;             // +0x24
    float field_28 = 0.0f;            // +0x28
    float field_2c = 0.0f;            // +0x2c
    float inaccuracy = 0.0f;          // +0x30
    float field_34 = 0.0f;            // +0x34
    int32_t zoom_level = 0;           // +0x38
    uint8_t flag_3c = 0;              // +0x3c
    float recovery = 0.0f;            // +0x40
    float spread = 0.0f;              // +0x44
    uint8_t flag_48 = 0;              // +0x48
    uint8_t pad_49[0x0f] = {};
    void* weapon_vdata = nullptr;     // +0x58
    uint16_t weapon_type16 = 0;       // +0x60
};

struct AccuracyResult {
    float inaccuracy = 0.0f;          // +0x00
    float spread = 0.0f;              // +0x04
    float cone = 0.0f;                // +0x08
    uint8_t valid = 0;                // +0x0c
};

// Minimal view of the large rage context (offsets observed in 0x1804378b0 etc.).
struct RageContext {
    uint8_t pad_00[0x51] = {};
    uint8_t flag_51 = 0;              // +0x51
    uint8_t flag_52 = 0;              // +0x52
    uint8_t flag_53 = 0;              // +0x53
    uint8_t flag_54 = 0;              // +0x54
    uint8_t pad_55[0x0b] = {};
    int32_t weapon_type = 0;          // +0x60
    uint8_t pad_64[0x0f] = {};
    uint8_t flag_73 = 0;              // +0x73
    uint8_t flag_74 = 0;              // +0x74
    uint8_t pad_75 = 0;
    uint8_t flag_76 = 0;              // +0x76
    uint8_t flag_77 = 0;              // +0x77
    uint8_t pad_78[0x48] = {};
    uint8_t pad_c0[0x04] = {};
    uint8_t flag_c4 = 0;              // +0xc4
    uint8_t pad_c5[0x0b] = {};
    uint8_t flag_d0 = 0;              // +0xd0
    uint8_t pad_d1[0x0f] = {};
    uint8_t sub_e0[0x40] = {};        // +0xe0
    uint8_t pad_120[0x28] = {};
    uint32_t flags_148 = 0;           // +0x148
    uint8_t pad_14c[0x04] = {};
    uint8_t flag_150 = 0;             // +0x150
    uint8_t pad_151 = 0;
    uint8_t flag_152 = 0;             // +0x152
    uint8_t pad_153[0x37] = {};
    uint8_t flag_18a = 0;             // +0x18a
    uint8_t pad_18b[0xb1] = {};
    int32_t tick = 0;                 // +0x23c
    uint8_t pad_240[0x04] = {};
    float field_244 = 0.0f;           // +0x244
    uint8_t pad_248[0x16c] = {};
    int32_t field_3b4 = 0;            // +0x3b4
    uint8_t pad_3b8[0x84] = {};
    int32_t field_43c = 0;            // +0x43c
    int32_t field_440 = 0;            // +0x440
    uint8_t pad_444[0x3f4] = {};
    AccuracyState accuracy = {};      // +0x838
    uint8_t pad_8a0[0x80] = {};
    uint8_t sub_920[0x50] = {};       // +0x920
    uint8_t sub_970[0x38] = {};       // +0x970
    uint8_t sub_9a8[0x158] = {};      // +0x9a8
    uint8_t pad_b00[0x04] = {};
    int32_t tickbase = 0;             // +0xb04
    uint8_t pad_b08[0x08] = {};
    float field_b10 = 0.0f;           // +0xb10
    uint8_t pad_b14[0x650] = {};
    uint16_t weapon_id = 0;           // +0x1160
    uint8_t pad_1162[0x0e] = {};
    void* weapon_a = nullptr;         // +0x1170
    void* weapon_b = nullptr;         // +0x1178
    uint64_t flags_1188 = 0;          // +0x1188
    uint8_t pad_1190[0x1b0] = {};
    uint8_t sub_2138[0x80] = {};      // +0x2138
    void* callback_21b8 = nullptr;    // +0x21b8
};

struct TraceResult {
    Vec3 end = {};
    Vec3 normal = {};
    float fraction = 0.0f;
    int32_t hitgroup = 0;
    int32_t hit_entity = -1;
    int32_t contents = 0;
    bool hit = false;
};

struct PenetrationParams {
    int32_t max_walls = 0;
    float damage = 0.0f;
    float penetration = 0.0f;
    float range = 0.0f;
    float range_modifier = 0.0f;
    int32_t hitgroup = 0;
};

struct LegitState {
    bool enabled = false;
    bool aimbot_enabled = false;
    bool triggerbot_enabled = false;
    int32_t group = 0;
    int32_t weapon_def = 0;
    int32_t activation = 0; // 0 = always on, 1 = on attack, 2 = assisted
    float fov = 0.0f;
    int32_t smoothing = 0;
    int32_t reaction_ms = 0;
    int32_t hitboxes = 0;
    int32_t trigger_hitchance = 0;
    int32_t trigger_min_damage = 0;
    int32_t trigger_reaction_ms = 0;
    int32_t trigger_hitboxes = 0;
    bool randomize = false;
};

struct LegitTarget {
    int32_t index = -1;
    Vec3 point = {};
    float distance = 0.0f;
    float fov = 0.0f;
    int32_t hitbox = 0;
    bool visible = false;
};

struct RageConfig {
    bool enabled = false;             // ragebot.enabled
    bool silent = false;              // ragebot.silent
    bool body_aim = false;            // ragebot.body_aim
    bool lethal = false;              // ragebot.lethal
    bool automatic_fire = false;      // ragebot.automatic_fire
    bool force_shot = false;          // ragebot.force_shot
    bool auto_stop = false;           // ragebot.auto_stop
    bool auto_scope = false;          // ragebot.auto_scope
    bool stop_between_shots = false;  // ragebot.stop_between_shots
    bool stop_in_air = false;         // ragebot.stop_in_air
    bool stop_on_land = false;        // ragebot.stop_on_land
    bool stop_early = false;          // ragebot.stop_early
    bool stop_early_lead = false;     // ragebot.stop_early_lead
    bool prepare_revolver = false;    // ragebot.prepare_revolver
    bool refine_shot = false;         // ragebot.refine_shot
    bool duck_peek_assist = false;    // ragebot.duck_peek_assist
    bool double_tap = false;          // ragebot.double_tap
    bool remove_spread = false;       // ragebot.remove_spread
    int32_t remove_spread_mode = 0;   // ragebot.remove_spread_mode
    int32_t history = 0;              // ragebot.history
    int32_t extrapolation = 0;        // ragebot.extrapolation
    int32_t extrapolate_ticks = 0;    // ragebot.extrapolate_ticks
    int32_t future_ticks = 0;         // ragebot.future_ticks
    int32_t delay_shot = 0;           // ragebot.delay_shot
    int32_t hitboxes = 0;             // ragebot.hitboxes
    int32_t point_scale = 0;          // ragebot.point_scale
    int32_t auto_point_scale = 0;     // ragebot.auto_point_scale
    int32_t force_shot_hitchance = 0; // ragebot.force_shot_hitchance
    int32_t hitchance = 0;            // ragebot.hitchance
    int32_t min_damage = 0;           // ragebot.min_damage
    int32_t hitchance_override = 0;   // ragebot.hitchance_override
    int32_t hitchance_override_value = 0;
    int32_t min_damage_override = 0;
    int32_t min_damage_override_value = 0;
    float field_of_view = 0.0f;       // ragebot.field_of_view
    float max_fov = 0.0f;             // ragebot.max_fov
    int32_t aim_speed = 0;            // ragebot.limiters.aim_speed
    int32_t reaction_time = 0;        // ragebot.limiters.reaction_time
    int32_t aim_fov = 0;              // ragebot.limiters.aim_fov
    int32_t kill_delay = 0;           // ragebot.limiters.kill_delay
    int32_t backtrack = 0;            // ragebot.limiters.backtrack
    int32_t selftrack = 0;            // ragebot.limiters.selftrack
    int32_t max_walls = 0;            // ragebot.limiters.max_walls
};

} // namespace nl::rage
