#include "movement/fast_ladder.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

FastLadder& FastLadder::Instance() {
    static FastLadder ladder;
    return ladder;
}

void FastLadder::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kMovementFastLadder, false);
    if (!active_) return;
    cmd->buttons |= 1 << 3;
}

} // namespace nl::features
