#pragma once
#include "core/types.hpp"
#include "sdk/entity.hpp"
#include <vector>

namespace nl::features {

struct PenetrationResult {
    bool can_penetrate = false;
    float damage = 0.f;
    int walls = 0;
    Vec3 end_pos{};
};

class Penetration {
public:
    static Penetration& Instance();
    PenetrationResult Trace(const Vec3& start, const Vec3& end, const sdk::Entity& target, int hit_group, int hitbox);
    float DamageAfterWalls(float damage, float range_modifier, int walls, float distance);
    int MaxWalls();

private:
    float weapon_penetration_ = 1.f;
    float weapon_range_ = 8192.f;
    float weapon_range_modifier_ = 0.98f;
};

} // namespace nl::features
