#include "rage/penetration.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "sdk/trace.hpp"
#include <cmath>

namespace nl::features {

Penetration& Penetration::Instance() {
    static Penetration penetration;
    return penetration;
}

float Penetration::DamageAfterWalls(float damage, float range_modifier, int walls, float distance) {
    float result = damage;
    for (int i = 0; i < walls; ++i) {
        result *= 0.5f;
    }
    result *= std::pow(range_modifier, distance / 500.f);
    return result;
}

int Penetration::MaxWalls() {
    return Config::Instance().GetInt(cfg::keys::kRagebotLimitersMaxWalls, 3);
}

PenetrationResult Penetration::Trace(const Vec3& start, const Vec3& end, const sdk::Entity& target, int hit_group, int hitbox) {
    PenetrationResult result;
    const auto& frame = Globals::Frame();
    weapon_penetration_ = frame.weapon_penetration;
    weapon_range_ = frame.weapon_range;
    weapon_range_modifier_ = frame.weapon_range_modifier;
    const int max_walls = MaxWalls();
    const float distance = (end - start).length();
    if (distance > weapon_range_) return result;

    sdk::TraceFilter filter;
    filter.skip_entity = target.index();
    sdk::TraceResult trace = sdk::Trace::Instance().Line(start, end, filter);
    int walls = 0;
    while (trace.hit && walls < max_walls) {
        ++walls;
        const Vec3 dir = (end - start).normalized();
        trace = sdk::Trace::Instance().Line(trace.end_pos + dir * 4.f, end, filter);
    }
    result.walls = walls;
    result.can_penetrate = walls <= max_walls;
    result.damage = DamageAfterWalls(static_cast<float>(frame.weapon_damage), weapon_range_modifier_, walls, distance);
    result.end_pos = trace.end_pos;
    (void)hit_group;
    (void)hitbox;
    return result;
}

} // namespace nl::features
