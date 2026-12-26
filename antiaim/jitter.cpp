#include "antiaim/jitter.hpp"

namespace nl::features {

Jitter& Jitter::Instance() {
    static Jitter jitter;
    return jitter;
}

void Jitter::Reset() {
    last_tick_ = 0;
}

float Jitter::Apply(float yaw, int type, float range, int tick) {
    last_tick_ = tick;
    const bool flip = (tick & 1) != 0;
    switch (type) {
        case 0: return yaw + (flip ? range : -range);
        case 1: return yaw + (flip ? range * 0.5f : -range * 0.5f);
        case 2: return yaw + static_cast<float>((tick * 37) % 61 - 30) * (range / 30.f);
        default: return yaw + (flip ? range : -range);
    }
}

} // namespace nl::features
