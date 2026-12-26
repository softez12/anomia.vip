#pragma once
#include "core/types.hpp"

namespace nl::features {

class Jitter {
public:
    static Jitter& Instance();
    float Apply(float yaw, int type, float range, int tick);
    void Reset();

private:
    int last_tick_ = 0;
};

} // namespace nl::features
