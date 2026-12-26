#include "legit/rcs.hpp"

namespace nl::features {

Rcs& Rcs::Instance() {
    static Rcs rcs;
    return rcs;
}

QAngle Rcs::Compensate(const QAngle& punch, float pitch_scale, float yaw_scale) {
    last_.pitch = punch.pitch * pitch_scale;
    last_.yaw = punch.yaw * yaw_scale;
    return last_;
}

void Rcs::Reset() {
    last_ = {};
}

} // namespace nl::features
