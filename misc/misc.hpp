#pragma once
#include "sdk/usercmd.hpp"

namespace nl::features {

class Misc {
public:
    static Misc& Instance();
    void Run(sdk::CUserCmd* cmd);
    void OnTick();
    void OnEvent(const char* name, const void* payload);

private:
    void RunAutoBuy(sdk::CUserCmd* cmd);
    void RunAutoPistol(sdk::CUserCmd* cmd);
    void RunClanTag(sdk::CUserCmd* cmd);
    void RunChatFilter();
    void RunKnifeBot(sdk::CUserCmd* cmd);
    void RunQuickSwitch(sdk::CUserCmd* cmd);
    void RunFakePing(sdk::CUserCmd* cmd);
    void RunTransparency();
    void RunVoteReveal();
    void RunAntiAfk(sdk::CUserCmd* cmd);
    void RunAutoAccept();
    void RunCancelMatch();
    void RunForceCrosshair();
    void RunPreserveKillfeed();
    void RunRevealMoney();
    void RunRevealRadar();
    void RunHitSound();
    void RunPurchase();
};

} // namespace nl::features
