#include "rage/double_tap.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

DoubleTap& DoubleTap::Instance() {
    static DoubleTap dt;
    return dt;
}

void DoubleTap::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kRagebotDoubleTap, false)) {
        active_ = false;
        return;
    }
    const auto& frame = Globals::Frame();
    active_ = frame.choked_commands < 2;
    recharge_ticks_ = active_ ? 0 : 1;
    if (active_) {
        cmd->buttons |= 1; // IN_ATTACK
    }
}

} // namespace nl::features
