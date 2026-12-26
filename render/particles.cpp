#include "render/particles.hpp"
#include <algorithm>

namespace nl::render {

Particles& Particles::Instance() {
    static Particles particles;
    return particles;
}

void Particles::Update(float dt) {
    for (auto& p : particles_) {
        p.life -= dt;
        p.position = p.position + p.velocity * dt;
    }
    particles_.erase(std::remove_if(particles_.begin(), particles_.end(),
                                    [](const Particle& p) { return p.life <= 0.f; }),
                     particles_.end());
}

void Particles::Render() {}

void Particles::Emit(const Vec2& position, int count, Color color, float speed, float life) {
    for (int i = 0; i < count; ++i) {
        Particle p;
        p.position = position;
        p.velocity = {static_cast<float>((i * 37) % 21 - 10) * 0.1f * speed,
                      static_cast<float>((i * 53) % 21 - 10) * 0.1f * speed};
        p.life = life;
        p.max_life = life;
        p.color = color;
        particles_.push_back(p);
    }
}

void Particles::Clear() {
    particles_.clear();
}

} // namespace nl::render
