#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class FakePing {
public:
    static FakePing& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool active() const { return active_; }
    int value() const { return value_; }

private:
    bool active_ = false;
    int value_ = 0;
};

} // namespace nl::features
