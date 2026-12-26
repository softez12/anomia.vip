#pragma once
#include "sdk/usercmd.hpp"

namespace nl::hooks {

class CreateMoveHook {
public:
    static CreateMoveHook& Instance();
    bool Install();
    void Remove();
    void OnCreateMove(sdk::CUserCmd* cmd);
    bool installed() const { return installed_; }

private:
    bool installed_ = false;
};

} // namespace nl::hooks
