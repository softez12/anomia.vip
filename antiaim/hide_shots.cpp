#include "antiaim/hide_shots.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

HideShots& HideShots::Instance() {
    static HideShots hide;
    return hide;
}

void HideShots::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kAntiaimHideShots, false);
    if (!active_) {
        choke_ticks_ = 0;
        return;
    }
    const auto& frame = Globals::Frame();
    choke_ticks_ = frame.choked_commands;
    if (choke_ticks_ < 2) {
        cmd->buttons &= ~1; // hold fire until the choke window closes
    }
}

} // namespace nl::features
