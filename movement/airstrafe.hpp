#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class AirStrafe {
public:
    static AirStrafe& Instance();
    void Run(sdk::CUserCmd* cmd);
    float turn() const { return turn_; }

private:
    float turn_ = 0.f;
};

} // namespace nl::features
