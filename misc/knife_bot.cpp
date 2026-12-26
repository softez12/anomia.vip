#include "misc/knife_bot.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

KnifeBot& KnifeBot::Instance() {
    static KnifeBot bot;
    return bot;
}

void KnifeBot::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    active_ = cfg.GetBool(cfg::keys::kFeaturesKnifeBot, false);
    if (!active_) return;
    const int method = cfg.GetInt(cfg::keys::kFeaturesKnifeMethod, 0);
    (void)method;
    cmd->buttons |= 1;
}

} // namespace nl::features
