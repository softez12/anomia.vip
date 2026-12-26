#include "misc/fake_ping.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

FakePing& FakePing::Instance() {
    static FakePing ping;
    return ping;
}

void FakePing::Run(sdk::CUserCmd* cmd) {
    (void)cmd;
    auto& cfg = Config::Instance();
    active_ = cfg.GetBool(cfg::keys::kMiscFakePing, false);
    value_ = cfg.GetInt(cfg::keys::kMiscFakePingValue, 0);
}

} // namespace nl::features
