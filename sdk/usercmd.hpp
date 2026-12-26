#pragma once
#include "core/types.hpp"
#include <cstdint>

namespace sdk {

struct CInButtonState {
    uint64_t buttons = 0;
    uint64_t buttons_changed = 0;
    uint64_t buttons_scroll = 0;
};

struct SubtickMove {
    int button = 0;
    float pressed = 0.f;
    float when = 0.f;
    bool analog = false;
};

struct CUserCmd {
    int command_number = 0;
    int tick_count = 0;
    QAngle view_angles{};
    Vec3 forward_move{};
    Vec3 left_move{};
    Vec3 up_move{};
    int impulse = 0;
    int buttons = 0;
    int random_seed = 0;
    int mouse_dx = 0;
    int mouse_dy = 0;
    bool has_been_predicted = false;
    float subtick_moves_when[64]{};
    SubtickMove subtick_moves[64]{};
    int subtick_move_count = 0;
    CInButtonState button_state{};
};

struct CBaseUserCmdPB {
    void* pb = nullptr;
};

} // namespace sdk
