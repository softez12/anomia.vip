#include "antiaim/leg_movement.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

LegMovement& LegMovement::Instance() {
    static LegMovement leg;
    return leg;
}

void LegMovement::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kAntiaimLegMovement, false);
    if (!active_) return;
    const auto& frame = Globals::Frame();
    if (frame.on_ground && frame.velocity > 1.f) {
        cmd->buttons |= 1 << 2; // IN_DUCK
    }
}

} // namespace nl::features
