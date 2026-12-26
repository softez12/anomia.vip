#pragma once

#include "rage_types.h"

namespace nl::rage {

// rage_accuracy.cpp
void resolve_accuracy_schema();
float calc_inaccuracy(AccuracyState& s);
void calc_spread(AccuracyState& s);
float calc_spread_extra(AccuracyState& s, int32_t* zoom_out);
AccuracyResult calc_accuracy(AccuracyState& s, int32_t mode, bool use_extra);

// rage_target.cpp
TickStamp pack_tick_stamp(int32_t tick, float fraction);
QAngle vector_to_angles(const Vec3& v);
bool find_history_tick(const RageContext& ctx, int32_t tick, TickStamp* out);
bool can_shoot_at_tick(const RageContext& ctx, int32_t tick, bool allow_zoom);
float find_angle_table(float angle);
QAngle calc_aim_angles(const RageContext& ctx, const Vec3& eye, const Vec3& target);
Vec3 calc_aim_vector(const Vec3& from, const Vec3& to);
bool build_shot_stage_a(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target);
bool build_shot_stage_b(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target);
bool build_shot_stage_c(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target);
bool build_shot_stage_d(RageContext& ctx, const RageConfig& cfg);
bool build_shot_safe_mode(RageContext& ctx, const RageConfig& cfg, const Vec3& eye, const Vec3& target);

// rage_penetration.cpp
struct TraceResult;
struct PenetrationParams;
bool trace_bullet_penetration(RageContext& ctx, const Vec3& origin, const Vec3& direction,
                              const PenetrationParams& params, TraceResult* out);
bool trace_bullet_penetration_alt(RageContext& ctx, const Vec3& origin, const Vec3& direction,
                                  const PenetrationParams& params, TraceResult* out);
bool validate_shot_record(ShotRecord& shot, int32_t current_tick, int32_t record_tick,
                          const Vec3& eye);
void resolve_shot_result(ShotRecord& shot, int32_t cmd, int32_t target, int32_t code,
                         const char* reason, int32_t aimed_hitgroup, int32_t hurt_hitgroup,
                         float hitchance, float damage, bool hurt, bool partial);
void on_shot_event(ShotRecord& shot, int32_t event_type, int32_t cmd, int32_t target,
                   int32_t current_tick);
void on_shot_event_alt(ShotRecord& shot, int32_t cmd, int32_t target, int32_t current_tick);
bool lagcomp_filter_record(RageContext& ctx, int32_t player_index, int32_t tick,
                           LagCompRecord* out);

// rage_main.cpp
void* resolve_tier0_thread_pool();
void build_angle_table();
QAngle prepare_angles(const QAngle& in);
Vec3 prepare_shoot_position(const RageContext& ctx, const Vec3& eye);
bool prepare_shot_data(RageContext& ctx, const RageConfig& cfg);
bool finalize_aim(RageContext& ctx, const RageConfig& cfg);
bool double_tap_step(RageContext& ctx, const RageConfig& cfg);
bool safe_mode_step(RageContext& ctx, const RageConfig& cfg);
RageExitReason rage_tick(RageContext& ctx, const RageConfig& cfg, int32_t cmd_tick,
                         bool attack, bool safe_mode);

// legitbot.cpp
struct LegitState;
struct LegitTarget;
LegitState resolve_legit_state(const RageContext& ctx);
float legit_damage_penetration(const RageContext& ctx, const Vec3& origin, const Vec3& target,
                               int32_t hitgroup);
LegitTarget legit_select_target(const RageContext& ctx, const LegitState& state,
                                const QAngle& view_angles);
QAngle legit_aimbot_tick(const RageContext& ctx, const LegitState& state,
                         const LegitTarget& target, const QAngle& view_angles,
                         const QAngle& punch, float sensitivity);
void legit_movement(RageContext& ctx, const LegitState& state, bool attack);
float legit_weapon_data(const RageContext& ctx, int32_t hitgroup);
bool legit_triggerbot(const RageContext& ctx, const LegitState& state, const LegitTarget& target);

} // namespace nl::rage
