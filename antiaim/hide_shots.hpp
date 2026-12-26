#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class HideShots {
public:
    static HideShots& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }
    int choke_ticks() const { return choke_ticks_; }

private:
    bool active_ = false;
    int choke_ticks_ = 0;
};

} // namespace nl::features
