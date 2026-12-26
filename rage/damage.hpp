#pragma once
#include "sdk/entity.hpp"

namespace nl::features {

class Damage {
public:
    static Damage& Instance();
    float Expected(const sdk::Entity& target, int hit_group, int hitbox);
    float Minimum();
    bool Lethal(const sdk::Entity& target, float damage);
    float ScaleForHitbox(int hit_group, int hitbox);

private:
    float last_damage_ = 0.f;
};

} // namespace nl::features
