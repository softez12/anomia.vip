#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class DoubleTap {
public:
    static DoubleTap& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }
    int recharge_ticks() const { return recharge_ticks_; }

private:
    bool active_ = false;
    int recharge_ticks_ = 0;
};

} // namespace nl::features
