#include "movement/bunnyhop.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

Bunnyhop& Bunnyhop::Instance() {
    static Bunnyhop bhop;
    return bhop;
}

bool Bunnyhop::Run(sdk::CUserCmd* cmd) {
    if (!cmd || !Config::Instance().GetBool(cfg::keys::kMovementBunnyhop, false)) return false;
    if (!Globals::Frame().on_ground) return false;
    cmd->buttons |= 1 << 1;
    ++jumps_;
    return true;
}

} // namespace nl::features
