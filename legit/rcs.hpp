#pragma once
#include "core/types.hpp"

namespace nl::features {

class Rcs {
public:
    static Rcs& Instance();
    QAngle Compensate(const QAngle& punch, float pitch_scale, float yaw_scale);
    void Reset();

private:
    QAngle last_{};
};

} // namespace nl::features
