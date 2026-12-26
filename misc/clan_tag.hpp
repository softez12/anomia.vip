#pragma once
#include "sdk/usercmd.hpp"
#include <string>

namespace nl::features {

class ClanTag {
public:
    static ClanTag& Instance();
    void Run(sdk::CUserCmd* cmd);
    std::string CurrentTag() const;
    bool active() const { return active_; }

private:
    bool active_ = false;
    int style_ = 0;
};

} // namespace nl::features
