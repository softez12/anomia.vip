#include "misc/hit_sound.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

HitSound& HitSound::Instance() {
    static HitSound sound;
    return sound;
}

void HitSound::Run() {
    auto& cfg = Config::Instance();
    enabled_ = cfg.GetBool(cfg::keys::kFeaturesHitSound, false);
    sound_id_ = cfg.GetInt(cfg::keys::kFeaturesHitSoundId, 0);
    volume_ = cfg.GetFloat(cfg::keys::kFeaturesHitSoundVolume, 1.f);
}

} // namespace nl::features
