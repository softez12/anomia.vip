#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class Limiters {
public:
    static Limiters& Instance();
    void Run(sdk::CUserCmd* cmd);
    bool CanShoot() const;
    void NotifyShot();

private:
    int last_shot_tick_ = 0;
    int shots_in_window_ = 0;
};

} // namespace nl::features
