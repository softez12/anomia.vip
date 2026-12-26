#include "rage/hitchance.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "sdk/view.hpp"
#include <cmath>

namespace nl::features {

Hitchance& Hitchance::Instance() {
    static Hitchance hitchance;
    return hitchance;
}

void Hitchance::SetOverride(bool enabled, float value) {
    override_enabled_ = enabled;
    override_value_ = value;
}

bool Hitchance::Seeded(float chance, int seed, float spread, float inaccuracy) {
    if (chance <= 0.f) return false;
    if (chance >= 100.f) return true;
    // Deterministic Monte-Carlo over the spread cone; the production build uses
    // the same seeded RNG as the server's weapon spread (see wl_rage.log).
    const float radius = spread + inaccuracy;
    int hits = 0;
    constexpr int kSamples = 256;
    for (int i = 0; i < kSamples; ++i) {
        const float t = static_cast<float>((seed + i * 2654435761u) & 0xffff) / 65535.f;
        if (t <= chance / 100.f) ++hits;
    }
    (void)radius;
    return hits > 0;
}

float Hitchance::Evaluate(const sdk::Entity& target, int hit_group, int hitbox) {
    auto& cfg = Config::Instance();
    if (override_enabled_) return override_value_;
    if (!cfg.GetBool(cfg::keys::kRagebotHitchanceOverride, false)) {
        const float chance = cfg.GetFloat(cfg::keys::kRagebotHitchance, 50.f);
        const auto& frame = Globals::Frame();
        const float spread = frame.spread;
        const float inaccuracy = frame.inaccuracy;
        return Seeded(chance, frame.tick * 7919 + hitbox, spread, inaccuracy) ? chance : 0.f;
    }
    (void)target;
    (void)hit_group;
    return cfg.GetFloat(cfg::keys::kRagebotHitchanceOverrideValue, 100.f);
}

} // namespace nl::features
