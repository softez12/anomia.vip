#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class Jumpbug {
public:
    static Jumpbug& Instance();
    bool Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }

private:
    bool active_ = false;
};

} // namespace nl::features
