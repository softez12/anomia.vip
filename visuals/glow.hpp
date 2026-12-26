#pragma once
#include "core/types.hpp"
#include "sdk/entity.hpp"

namespace nl::features {

struct GlowSettings {
    bool enabled = false;
    Color color{};
    float strength = 1.f;
    bool enemy = true;
    bool team = false;
    bool local = false;
    bool ragdolls = false;
};

class Glow {
public:
    static Glow& Instance();
    void Run();
    GlowSettings Settings() const;

private:
    void Apply(const sdk::Entity& entity, const GlowSettings& settings);
};

} // namespace nl::features
