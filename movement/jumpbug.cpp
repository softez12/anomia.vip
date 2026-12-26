#include "movement/jumpbug.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

Jumpbug& Jumpbug::Instance() {
    static Jumpbug bug;
    return bug;
}

bool Jumpbug::Run(sdk::CUserCmd* cmd) {
    if (!cmd || !Config::Instance().GetBool(cfg::keys::kMovementJumpbug, false)) return false;
    const auto& frame = Globals::Frame();
    active_ = !frame.on_ground && frame.velocity < 0.f;
    if (active_) cmd->buttons |= 1 << 2;
    return active_;
}

} // namespace nl::features
