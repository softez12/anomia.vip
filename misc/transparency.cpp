#include "misc/transparency.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

Transparency& Transparency::Instance() {
    static Transparency transparency;
    return transparency;
}

void Transparency::Run() {
    auto& cfg = Config::Instance();
    wall_ = cfg.GetBool(cfg::keys::kMiscTransparencyWall, false);
    teammates_ = cfg.GetBool(cfg::keys::kMiscTransparencyTeammates, false);
    scoped_ = cfg.GetBool(cfg::keys::kMiscTransparencyScoped, false);
    grenade_ = cfg.GetBool(cfg::keys::kMiscTransparencyGrenade, false);
    value_ = cfg.GetFloat(cfg::keys::kMiscTransparencyValue, 0.f);
}

} // namespace nl::features
