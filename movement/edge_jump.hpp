#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class EdgeJump {
public:
    static EdgeJump& Instance();
    bool Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }

private:
    bool active_ = false;
};

} // namespace nl::features
