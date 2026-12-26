#include "misc/chat_filter.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

ChatFilter& ChatFilter::Instance() {
    static ChatFilter filter;
    return filter;
}

void ChatFilter::Run() {
    auto& cfg = Config::Instance();
    filter_chat_ = cfg.GetBool(cfg::keys::kFeaturesFilterChat, false);
    filter_console_ = cfg.GetBool(cfg::keys::kFeaturesFilterConsoleOutput, false);
    reveal_enemy_chat_ = cfg.GetBool(cfg::keys::kFeaturesRevealEnemyChat, false);
    disable_profanity_filter_ = cfg.GetBool(cfg::keys::kFeaturesDisableProfanityFilter, false);
}

} // namespace nl::features
