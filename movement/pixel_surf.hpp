#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class PixelSurf {
public:
    static PixelSurf& Instance();
    void Run(sdk::CUserCmd* cmd);
    int ticks() const { return ticks_; }

private:
    int ticks_ = 0;
};

} // namespace nl::features
