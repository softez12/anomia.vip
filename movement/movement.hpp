#pragma once
#include "core/types.hpp"
#include "sdk/usercmd.hpp"

namespace nl::features {

struct MovementState {
    bool bunnyhop = false;
    bool airstrafe = false;
    bool edge_jump = false;
    bool jumpbug = false;
    bool long_jump = false;
    bool mini_jump = false;
    bool null_strafe = false;
    bool pixel_surf = false;
    bool fast_ladder = false;
    bool fireman = false;
    bool ladder_jump = false;
    bool mouse_limiter = false;
    bool quick_stop = false;
    bool slide_walk = false;
    bool strafe_assist = false;
    bool texture_bug = false;
    bool nl_movement = false;
};

class Movement {
public:
    static Movement& Instance();
    void Run(sdk::CUserCmd* cmd);
    void Reset();
    const MovementState& state() const { return state_; }

private:
    void RunBunnyhop(sdk::CUserCmd* cmd);
    void RunAirstrafe(sdk::CUserCmd* cmd);
    void RunEdgeJump(sdk::CUserCmd* cmd);
    void RunJumpbug(sdk::CUserCmd* cmd);
    void RunLongJump(sdk::CUserCmd* cmd);
    void RunMiniJump(sdk::CUserCmd* cmd);
    void RunNullStrafe(sdk::CUserCmd* cmd);
    void RunPixelSurf(sdk::CUserCmd* cmd);
    void RunFastLadder(sdk::CUserCmd* cmd);
    void RunFireman(sdk::CUserCmd* cmd);
    void RunLadderJump(sdk::CUserCmd* cmd);
    void RunMouseLimiter(sdk::CUserCmd* cmd);
    void RunQuickStop(sdk::CUserCmd* cmd);
    void RunSlideWalk(sdk::CUserCmd* cmd);
    void RunStrafeAssist(sdk::CUserCmd* cmd);
    void RunTextureBug(sdk::CUserCmd* cmd);
    void RunNlMovement(sdk::CUserCmd* cmd);

    MovementState state_;
    int jump_ticks_ = 0;
    int edge_ticks_ = 0;
    int pixel_surf_ticks_ = 0;
    int texture_bug_ticks_ = 0;
};

} // namespace nl::features
