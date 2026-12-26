#include "misc/purchase.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

Purchase& Purchase::Instance() {
    static Purchase purchase;
    return purchase;
}

void Purchase::Run() {
    auto& cfg = Config::Instance();
    active_ = cfg.GetBool(cfg::keys::kFeaturesPurchaseItems, false);
    (void)cfg.GetInt(cfg::keys::kFeaturesPurchasePrimary, 0);
    (void)cfg.GetInt(cfg::keys::kFeaturesPurchaseSecondary, 0);
}

} // namespace nl::features
