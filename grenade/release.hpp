#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class GrenadeRelease {
public:
    static GrenadeRelease& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }

private:
    bool active_ = false;
};

} // namespace nl::features
