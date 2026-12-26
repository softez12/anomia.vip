#include "grenade/release.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

GrenadeRelease& GrenadeRelease::Instance() {
    static GrenadeRelease release;
    return release;
}

void GrenadeRelease::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kGrenadeReleaseEnabled, false);
    if (!active_) return;
    if (Globals::Frame().alive) cmd->buttons |= 1;
}

} // namespace nl::features
