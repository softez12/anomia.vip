#pragma once
#include "core/types.hpp"
#include <vector>

namespace nl::render {

struct Particle {
    Vec2 position{};
    Vec2 velocity{};
    float life = 0.f;
    float max_life = 1.f;
    float size = 1.f;
    Color color{};
};

class Particles {
public:
    static Particles& Instance();
    void Update(float dt);
    void Render();
    void Emit(const Vec2& position, int count, Color color, float speed, float life);
    void Clear();
    const std::vector<Particle>& particles() const { return particles_; }

private:
    std::vector<Particle> particles_;
};

} // namespace nl::render
