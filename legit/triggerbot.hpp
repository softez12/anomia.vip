#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class Triggerbot {
public:
    static Triggerbot& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }

private:
    bool active_ = false;
    int last_shot_ = 0;
};

} // namespace nl::features
