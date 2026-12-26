#include "legit/triggerbot.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

Triggerbot& Triggerbot::Instance() {
    static Triggerbot trigger;
    return trigger;
}

void Triggerbot::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kTriggerbotEnabled, false);
    if (!active_) return;
    const auto& frame = Globals::Frame();
    if (frame.tick - last_shot_ < 2) return;
    cmd->buttons |= 1;
    last_shot_ = frame.tick;
}

} // namespace nl::features
