#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "misc/misc.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "misc/auto_buy.hpp"
#include "misc/auto_pistol.hpp"
#include "misc/chat_filter.hpp"
#include "misc/clan_tag.hpp"
#include "misc/fake_ping.hpp"
#include "misc/hit_sound.hpp"
#include "misc/knife_bot.hpp"
#include "misc/purchase.hpp"
#include "misc/quick_switch.hpp"
#include "misc/transparency.hpp"
#include "misc/vote_reveal.hpp"

namespace nl::features {

Misc& Misc::Instance() {
    static Misc misc;
    return misc;
}

void Misc::RunAutoBuy(sdk::CUserCmd* cmd) { AutoBuy::Instance().Run(cmd); }
void Misc::RunAutoPistol(sdk::CUserCmd* cmd) { AutoPistol::Instance().Run(cmd); }
void Misc::RunClanTag(sdk::CUserCmd* cmd) { ClanTag::Instance().Run(cmd); }
void Misc::RunChatFilter() { ChatFilter::Instance().Run(); }
void Misc::RunKnifeBot(sdk::CUserCmd* cmd) { KnifeBot::Instance().Run(cmd); }
void Misc::RunQuickSwitch(sdk::CUserCmd* cmd) { QuickSwitch::Instance().Run(cmd); }
void Misc::RunFakePing(sdk::CUserCmd* cmd) { FakePing::Instance().Run(cmd); }
void Misc::RunTransparency() { Transparency::Instance().Run(); }
void Misc::RunVoteReveal() { VoteReveal::Instance().Run(); }
void Misc::RunAntiAfk(sdk::CUserCmd* cmd) {
    (void)cmd;
    (void)Config::Instance().GetBool(cfg::keys::kMiscAntiAfk, false);
}
void Misc::RunAutoAccept() {}
void Misc::RunCancelMatch() {}
void Misc::RunForceCrosshair() {}
void Misc::RunPreserveKillfeed() {}
void Misc::RunRevealMoney() {}
void Misc::RunRevealRadar() {}
void Misc::RunHitSound() { HitSound::Instance().Run(); }
void Misc::RunPurchase() { Purchase::Instance().Run(); }

void Misc::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    RunAutoBuy(cmd);
    RunAutoPistol(cmd);
    RunClanTag(cmd);
    RunChatFilter();
    RunKnifeBot(cmd);
    RunQuickSwitch(cmd);
    RunFakePing(cmd);
    RunTransparency();
    RunVoteReveal();
    RunAntiAfk(cmd);
    RunAutoAccept();
    RunCancelMatch();
    RunForceCrosshair();
    RunPreserveKillfeed();
    RunRevealMoney();
    RunRevealRadar();
    RunHitSound();
    RunPurchase();
}

void Misc::OnTick() {
    RunTransparency();
    RunVoteReveal();
}

void Misc::OnEvent(const char* name, const void* payload) {
    (void)name;
    (void)payload;
}

} // namespace nl::features
