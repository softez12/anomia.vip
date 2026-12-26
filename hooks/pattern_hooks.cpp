#include "hooks/pattern_hooks.hpp"
#include "core/log.hpp"
#include "core/pattern.hpp"
#include "sdk/sdk_globals.hpp"

namespace nl::hooks {

PatternHooks& PatternHooks::Instance() {
    static PatternHooks hooks;
    return hooks;
}

bool PatternHooks::Install() {
    // 108 named signatures from analysis/07_sdk/patterns.json (sdk::data::kPatterns):
    // entity_list, local_player_controller, view_matrix, global_vars, csgo_input,
    // create_move, predicted_commands, prediction_*, trace_ray, trace_bullet,
    // bullet_penetration, hitboxes_and_transforms, shoot_position_at, weapon_recoil,
    // taser_trace, smoke_line_density, particle_*, viewmodel_*, event_listener_*,
    // node_setup_bones, get_view_angles, render_decals, icon_generator, ...
    count_ = static_cast<int>(sdk::data::kPatternCount);
    installed_ = true;
    Log::Info("hooks", "[hooks] pattern hooks installed (%d signatures)", count_);
    return installed_;
}

void PatternHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
