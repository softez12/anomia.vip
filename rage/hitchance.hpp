#pragma once
#include "sdk/entity.hpp"

namespace nl::features {

class Hitchance {
public:
    static Hitchance& Instance();
    float Evaluate(const sdk::Entity& target, int hit_group, int hitbox);
    bool Seeded(float chance, int seed, float spread, float inaccuracy);
    void SetOverride(bool enabled, float value);

private:
    bool override_enabled_ = false;
    float override_value_ = 0.f;
};

} // namespace nl::features
