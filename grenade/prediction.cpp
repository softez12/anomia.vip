#include "grenade/prediction.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "sdk/entity.hpp"

namespace nl::features {

GrenadePrediction& GrenadePrediction::Instance() {
    static GrenadePrediction prediction;
    return prediction;
}

void GrenadePrediction::Run() {
    trajectories_.clear();
    if (!Config::Instance().GetBool(cfg::keys::kGrenadePredictionEnabled, false)) return;
    const sdk::Entity local = sdk::EntityList::Instance().LocalPlayer();
    if (!local.valid()) return;
    const bool super_toss = Config::Instance().GetBool(cfg::keys::kGrenadePredictionSuperToss, false);
    trajectories_.push_back(Grenade::Instance().Predict(local.eye_position(), local.velocity(),
                                                         Globals::Frame().weapon_id, super_toss ? 3.0f : 1.5f));
}

} // namespace nl::features
