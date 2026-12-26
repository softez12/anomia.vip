#include "visuals/model.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

Model& Model::Instance() {
    static Model model;
    return model;
}

ModelSettings Model::Settings() const {
    ModelSettings settings;
    auto& cfg = Config::Instance();
    settings.enemy_player = cfg.GetBool(cfg::keys::kModelEnemyPlayer, false);
    settings.enemy_behind_walls = cfg.GetBool(cfg::keys::kModelEnemyBehindWalls, false);
    settings.enemy_history = cfg.GetBool(cfg::keys::kModelEnemyHistory, false);
    settings.enemy_on_shot = cfg.GetBool(cfg::keys::kModelEnemyOnShot, false);
    settings.enemy_ragdolls = cfg.GetBool(cfg::keys::kModelEnemyRagdolls, false);
    settings.team_player = cfg.GetBool(cfg::keys::kModelTeamPlayer, false);
    settings.team_behind_walls = cfg.GetBool(cfg::keys::kModelTeamBehindWalls, false);
    settings.local_player = cfg.GetBool(cfg::keys::kModelLocalPlayer, false);
    settings.local_arms = cfg.GetBool(cfg::keys::kModelLocalArms, false);
    settings.local_gloves = cfg.GetBool(cfg::keys::kModelLocalGloves, false);
    settings.local_weapon = cfg.GetBool(cfg::keys::kModelLocalWeapon, false);
    settings.local_skeleton = cfg.GetBool(cfg::keys::kModelLocalSkeleton, false);
    settings.local_stattrak_weapon = cfg.GetBool(cfg::keys::kModelLocalStattrakWeapon, false);
    settings.local_stattrak_knife = cfg.GetBool(cfg::keys::kModelLocalStattrakKnife, false);
    settings.local_colorize_stattrak = cfg.GetBool(cfg::keys::kModelLocalColorizeStattrak, false);
    return settings;
}

void Model::Apply(const ModelSettings& settings) {
    settings_ = settings;
}

void Model::Run() {
    Apply(Settings());
}

} // namespace nl::features
