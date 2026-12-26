#include "grenade/warning.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

GrenadeWarning& GrenadeWarning::Instance() {
    static GrenadeWarning warning;
    return warning;
}

void GrenadeWarning::Run() {
    active_ = Config::Instance().GetBool(cfg::keys::kGrenadeWarningEnabled, false);
}

} // namespace nl::features
