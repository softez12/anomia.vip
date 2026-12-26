#include "rage/damage.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "rage/penetration.hpp"
#include "sdk/trace.hpp"

namespace nl::features {

Damage& Damage::Instance() {
    static Damage damage;
    return damage;
}

float Damage::ScaleForHitbox(int hit_group, int hitbox) {
    switch (hit_group) {
        case 0: return 4.0f; // head
        case 1: return 1.0f; // neck
        case 2: return 1.0f; // chest
        case 3: return 1.25f; // stomach
        case 4: return 1.0f; // pelvis
        case 5: return 0.75f; // arms
        case 6: return 0.75f; // legs
        default: return 1.0f;
    }
}

float Damage::Expected(const sdk::Entity& target, int hit_group, int hitbox) {
    const auto& frame = Globals::Frame();
    const Vec3 start = frame.local_eye;
    const Vec3 end = target.origin() + Vec3{0.f, 0.f, 64.f};
    const auto pen = Penetration::Instance().Trace(start, end, target, hit_group, hitbox);
    float damage = pen.damage * ScaleForHitbox(hit_group, hitbox);
    if (target.has_helmet() && hit_group == 0) {
        damage *= 0.5f;
    }
    last_damage_ = damage;
    return damage;
}

float Damage::Minimum() {
    auto& cfg = Config::Instance();
    if (cfg.GetBool(cfg::keys::kRagebotMinDamageOverride, false)) {
        return cfg.GetFloat(cfg::keys::kRagebotMinDamageOverrideValue, 1.f);
    }
    return cfg.GetFloat(cfg::keys::kRagebotMinDamage, 1.f);
}

bool Damage::Lethal(const sdk::Entity& target, float damage) {
    return damage >= static_cast<float>(target.health());
}

} // namespace nl::features
