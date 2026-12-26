#include "hooks/create_move.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "antiaim/antiaim.hpp"
#include "legit/legitbot.hpp"
#include "misc/misc.hpp"
#include "movement/movement.hpp"
#include "rage/ragebot.hpp"
#include "visuals/visuals.hpp"

namespace nl::hooks {

CreateMoveHook& CreateMoveHook::Instance() {
    static CreateMoveHook hook;
    return hook;
}

bool CreateMoveHook::Install() {
    installed_ = true;
    Log::Info("hooks", "[hooks] CreateMove installed");
    return installed_;
}

void CreateMoveHook::Remove() {
    installed_ = false;
}

void CreateMoveHook::OnCreateMove(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& frame = Globals::Frame();
    frame.cmd_number = cmd->command_number;
    frame.tick = cmd->tick_count;
    frame.view_angles = cmd->view_angles;

    features::Ragebot::Instance().Run(cmd);
    features::Legitbot::Instance().Run(cmd);
    features::Antiaim::Instance().Run(cmd);
    features::Movement::Instance().Run(cmd);
    features::Misc::Instance().Run(cmd);
}

} // namespace nl::hooks
