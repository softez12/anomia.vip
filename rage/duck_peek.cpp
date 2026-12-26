#include "rage/duck_peek.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

DuckPeek& DuckPeek::Instance() {
    static DuckPeek peek;
    return peek;
}

void DuckPeek::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    if (!Config::Instance().GetBool(cfg::keys::kRagebotDuckPeekAssist, false)) {
        active_ = false;
        return;
    }
    const auto& frame = Globals::Frame();
    active_ = true;
    if (frame.on_ground) {
        cmd->buttons |= 1 << 2; // IN_DUCK
    }
}

} // namespace nl::features
