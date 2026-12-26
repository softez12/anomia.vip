#include "skins/skins.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/log.hpp"
#include "sdk/econ.hpp"
#include "sdk/entity.hpp"

namespace nl::features {

Skins& Skins::Instance() {
    static Skins skins;
    return skins;
}

SkinSettings Skins::Settings() const {
    SkinSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kSkinsEnabled, false);
    s.agent_ct = cfg.GetInt(cfg::keys::kSkinsAgentCt, 0);
    s.agent_t = cfg.GetInt(cfg::keys::kSkinsAgentT, 0);
    s.agent_custom_ct = cfg.GetInt(cfg::keys::kSkinsAgentCustomCt, 0);
    s.agent_custom_t = cfg.GetInt(cfg::keys::kSkinsAgentCustomT, 0);
    s.glove = cfg.GetInt(cfg::keys::kSkinsGlove, 0);
    s.glove_t = cfg.GetInt(cfg::keys::kSkinsGloveT, 0);
    s.knife = cfg.GetInt(cfg::keys::kSkinsKnife, 0);
    s.knife_t = cfg.GetInt(cfg::keys::kSkinsKnifeT, 0);
    s.medal = cfg.GetInt(cfg::keys::kSkinsMedal, 0);
    s.music_kit = cfg.GetInt(cfg::keys::kSkinsMusicKit, 0);
    s.patch_ct = cfg.GetInt(cfg::keys::kSkinsPatchCt, 0);
    s.patch_t = cfg.GetInt(cfg::keys::kSkinsPatchT, 0);
    s.pickups = cfg.GetBool(cfg::keys::kSkinsPickups, false);
    s.inventory = cfg.GetBool(cfg::keys::kSkinsInventory, false);
    s.item = cfg.GetInt(cfg::keys::kSkinsItem, 0);
    return s;
}

bool Skins::ApplyAgent(int team, int agent) {
    (void)team;
    (void)agent;
    return true;
}

bool Skins::ApplyGlove(int team, int glove) {
    (void)team;
    (void)glove;
    return true;
}

bool Skins::ApplyKnife(int team, int knife) {
    (void)team;
    (void)knife;
    return true;
}

bool Skins::ApplyMusicKit(int kit) {
    (void)kit;
    return true;
}

bool Skins::ApplyMedal(int medal) {
    (void)medal;
    return true;
}

bool Skins::ApplyPatch(int team, int patch) {
    (void)team;
    (void)patch;
    return true;
}

void Skins::ApplyPickups(bool enabled) {
    (void)enabled;
}

void Skins::Run() {
    settings_ = Settings();
    if (!settings_.enabled) return;
    ApplyAgent(2, settings_.agent_ct);
    ApplyAgent(3, settings_.agent_t);
    ApplyGlove(2, settings_.glove);
    ApplyGlove(3, settings_.glove_t);
    ApplyKnife(2, settings_.knife);
    ApplyKnife(3, settings_.knife_t);
    ApplyMusicKit(settings_.music_kit);
    ApplyMedal(settings_.medal);
    ApplyPatch(2, settings_.patch_ct);
    ApplyPatch(3, settings_.patch_t);
    ApplyPickups(settings_.pickups);
}

void Skins::OnFrameStage(int stage) {
    if (stage == 5) Run();
}

} // namespace nl::features
