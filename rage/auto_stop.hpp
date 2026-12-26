#pragma once
#include "rage/ragebot.hpp"
#include "sdk/usercmd.hpp"

namespace nl::features {

class AutoStop {
public:
    static AutoStop& Instance();
    void Run(sdk::CUserCmd* cmd, const RageTarget& target);
};

} // namespace nl::features
