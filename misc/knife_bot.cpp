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
    // Only swing while actually holding a knife (def. index 42/59 = default
    // knife, 500/503-526 = knife variants). Unknown weapon -> don't fire.
    const int def = Globals::Frame().weapon_def_index;
    const bool is_knife = def == 42 || def == 59 || (def >= 500 && def <= 526);
    if (!is_knife) return;
    cmd->buttons |= 1;
}

} // namespace nl::features
