#include "rage/limiters.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

Limiters& Limiters::Instance() {
    static Limiters limiters;
    return limiters;
}

bool Limiters::CanShoot() const {
    const auto& frame = Globals::Frame();
    const int kill_delay = Config::Instance().GetInt(cfg::keys::kRagebotLimitersKillDelay, 0);
    return kill_delay <= 0 || (frame.tick - last_shot_tick_) >= kill_delay;
}

void Limiters::NotifyShot() {
    last_shot_tick_ = Globals::Frame().tick;
    ++shots_in_window_;
}

void Limiters::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    const auto& frame = Globals::Frame();
    if (frame.tick - last_shot_tick_ > 64) {
        shots_in_window_ = 0;
    }
}

} // namespace nl::features
