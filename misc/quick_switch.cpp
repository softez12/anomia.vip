#include "misc/quick_switch.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

QuickSwitch& QuickSwitch::Instance() {
    static QuickSwitch sw;
    return sw;
}

void QuickSwitch::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kFeaturesQuickSwitch, false);
    if (!active_) return;
    cmd->buttons |= 1 << 11;
}

} // namespace nl::features
