#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class DuckPeek {
public:
    static DuckPeek& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }

private:
    bool active_ = false;
    int state_ = 0;
};

} // namespace nl::features
