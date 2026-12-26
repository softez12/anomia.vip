#include "antiaim/manual.hpp"

namespace nl::features {

Manual& Manual::Instance() {
    static Manual manual;
    return manual;
}

void Manual::OnKey(int key, bool down) {
    if (!down) return;
    if (key == 1) side_ = 1;      // left
    else if (key == 2) side_ = 2; // right
    else if (key == 3) side_ = 3; // back
    else side_ = 0;
}

float Manual::Apply(float yaw) const {
    switch (side_) {
        case 1: return yaw + 90.f;
        case 2: return yaw - 90.f;
        case 3: return yaw + 180.f;
        default: return yaw;
    }
}

} // namespace nl::features
