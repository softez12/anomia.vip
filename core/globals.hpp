#pragma once
#include "core/types.hpp"
#include <cstdint>

namespace nl {

struct FrameData {
    int tick = 0;
    int cmd_number = 0;
    float curtime = 0.f;
    float frametime = 0.f;
    float realtime = 0.f;
    Vec3 local_origin{};
    Vec3 local_eye{};
    QAngle view_angles{};
    QAngle aim_punch{};
    bool in_game = false;
    bool connected = false;
    bool alive = false;
    int local_index = -1;
    int local_team = 0;
    int local_health = 0;
    int local_armor = 0;
    bool scoped = false;
    bool on_ground = false;
    int flags = 0;
    float velocity = 0.f;
    float velocity_z = 0.f;      // vertical velocity (jumpbug / fall detection)
    int crosshair_index = -1;    // entity index under the crosshair, -1 = none
    int weapon_id = 0;
    int weapon_def_index = 0;
    float weapon_range = 0.f;
    float weapon_range_modifier = 0.f;
    float weapon_penetration = 0.f;
    int weapon_damage = 0;
    float weapon_cycle_time = 0.f;
    float accuracy_penalty = 0.f;
    float spread = 0.f;
    float inaccuracy = 0.f;
    int ping = 0;
    int fps = 0;
    int choke = 0;
    int choked_commands = 0;
    bool send_packet = true;
    bool fake_duck = false;
    bool ducking = false;
    float duck_amount = 0.f;
    int tick_base = 0;
    int tick_count = 0;
    int max_clients = 0;
    int highest_entity_index = 0;
};

struct Globals {
    static FrameData& Frame();
    static bool& Shutdown();
};

} // namespace nl
