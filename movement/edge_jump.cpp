#include "movement/edge_jump.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

EdgeJump& EdgeJump::Instance() {
    static EdgeJump edge;
    return edge;
}

bool EdgeJump::Run(sdk::CUserCmd* cmd) {
    if (!cmd || !Config::Instance().GetBool(cfg::keys::kMovementEdgeJump, false)) return false;
    const auto& frame = Globals::Frame();
    active_ = frame.on_ground && frame.velocity > 1.f;
    if (active_) cmd->buttons |= 1 << 1;
    return active_;
}

} // namespace nl::features
