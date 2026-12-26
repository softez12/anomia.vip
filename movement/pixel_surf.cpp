#include "movement/pixel_surf.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

PixelSurf& PixelSurf::Instance() {
    static PixelSurf surf;
    return surf;
}

void PixelSurf::Run(sdk::CUserCmd* cmd) {
    if (!cmd || !Config::Instance().GetBool(cfg::keys::kMovementPixelSurf, false)) return;
    if (Globals::Frame().on_ground) {
        ticks_ = 0;
        return;
    }
    ++ticks_;
    cmd->buttons |= 1 << 2;
}

} // namespace nl::features
