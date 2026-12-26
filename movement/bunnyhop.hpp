#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class Bunnyhop {
public:
    static Bunnyhop& Instance();
    bool Run(sdk::CUserCmd* cmd);
    int jumps() const { return jumps_; }

private:
    int jumps_ = 0;
};

} // namespace nl::features
