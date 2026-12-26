#include "misc/clan_tag.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"

namespace nl::features {

ClanTag& ClanTag::Instance() {
    static ClanTag tag;
    return tag;
}

std::string ClanTag::CurrentTag() const {
    return Config::Instance().GetString(cfg::keys::kMiscClanTag, "");
}

void ClanTag::Run(sdk::CUserCmd* cmd) {
    (void)cmd;
    auto& cfg = Config::Instance();
    active_ = cfg.GetBool(cfg::keys::kMiscClanTag, false);
    style_ = cfg.GetInt(cfg::keys::kMiscClanTagStyle, 0);
}

} // namespace nl::features
