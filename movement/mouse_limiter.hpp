#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class MouseLimiter {
public:
    static MouseLimiter& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }

private:
    bool active_ = false;
};

} // namespace nl::features
