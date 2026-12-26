#include "hooks/event_listeners.hpp"
#include "core/log.hpp"
#include "visuals/hud.hpp"
#include "visuals/world_extra.hpp"
#include "sdk/game_events.hpp"

namespace nl::hooks {

EventListeners& EventListeners::Instance() {
    static EventListeners listeners;
    return listeners;
}

bool EventListeners::Install() {
    // Events observed in the binary: bullet_impact, player_hurt, player_death,
    // round_start, round_end, bomb_planted, bomb_defused, weapon_fire, item_purchase,
    // player_spawn, player_team, cs_win_panel_match, cs_round_start_beep.
    sdk::GameEvents::Instance().AddListener("bullet_impact", [](const sdk::GameEvent& event) {
        EventListeners::Instance().OnEvent("bullet_impact", &event);
    });
    sdk::GameEvents::Instance().AddListener("player_hurt", [](const sdk::GameEvent& event) {
        EventListeners::Instance().OnEvent("player_hurt", &event);
    });
    sdk::GameEvents::Instance().AddListener("player_death", [](const sdk::GameEvent& event) {
        EventListeners::Instance().OnEvent("player_death", &event);
    });
    installed_ = true;
    Log::Info("hooks", "[hooks] event listeners installed");
    return installed_;
}

void EventListeners::Remove() {
    installed_ = false;
}

void EventListeners::OnEvent(const char* name, const void* payload) {
    features::Hud::Instance().OnEvent(name, payload);
    features::WorldExtra::Instance().OnEvent(name, payload);
}

} // namespace nl::hooks
