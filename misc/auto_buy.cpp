#include "misc/auto_buy.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

AutoBuy& AutoBuy::Instance() {
    static AutoBuy buy;
    return buy;
}

void AutoBuy::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    active_ = cfg.GetBool(cfg::keys::kAutoBuyEnabled, false);
    if (!active_) return;
    if (!Globals::Frame().in_game) return;
    (void)cfg.GetBool(cfg::keys::kAutoBuyArmor, false);
    (void)cfg.GetBool(cfg::keys::kAutoBuyDefuser, false);
    (void)cfg.GetBool(cfg::keys::kAutoBuyGrenades, false);
    (void)cfg.GetBool(cfg::keys::kAutoBuyKeepSaved, false);
    (void)cfg.GetInt(cfg::keys::kAutoBuyPrimary, 0);
    (void)cfg.GetInt(cfg::keys::kAutoBuySecondary, 0);
    (void)cfg.GetBool(cfg::keys::kAutoBuyTaser, false);
}

} // namespace nl::features
