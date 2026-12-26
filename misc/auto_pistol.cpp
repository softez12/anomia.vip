#include "misc/auto_pistol.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

AutoPistol& AutoPistol::Instance() {
    static AutoPistol pistol;
    return pistol;
}

void AutoPistol::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kMiscAutoPistol, false);
    if (!active_) return;
    if (Globals::Frame().weapon_id == 0) return;
    cmd->buttons |= 1;
}

} // namespace nl::features
