#include "sdk/game_events.hpp"
#include "core/log.hpp"
#include "sdk/interfaces.hpp"
#include <cstdlib>

namespace sdk {

const char* GameEvent::GetString(const char* key) const {
    auto it = values.find(key ? key : "");
    return it == values.end() ? "" : it->second.c_str();
}

int GameEvent::GetInt(const char* key, int fallback) const {
    auto it = values.find(key ? key : "");
    return it == values.end() ? fallback : atoi(it->second.c_str());
}

float GameEvent::GetFloat(const char* key, float fallback) const {
    auto it = values.find(key ? key : "");
    return it == values.end() ? fallback : static_cast<float>(atof(it->second.c_str()));
}

bool GameEvent::GetBool(const char* key, bool fallback) const {
    auto it = values.find(key ? key : "");
    return it == values.end() ? fallback : it->second == "1" || it->second == "true";
}

GameEvents& GameEvents::Instance() {
    static GameEvents events;
    return events;
}

bool GameEvents::Resolve() {
    manager_ = Interfaces::Instance().Get("VGameEventManager001");
    if (!manager_) {
        Log::Error("error", "event listeners | VGameEventManager001 not found");
    }
    return manager_ != nullptr;
}

uint64_t GameEvents::AddListener(const std::string& event, Handler handler) {
    const uint64_t id = next_id_++;
    listeners_[event].push_back({id, std::move(handler)});
    return id;
}

void GameEvents::RemoveListener(const std::string& event, uint64_t id) {
    auto it = listeners_.find(event);
    if (it == listeners_.end()) return;
    auto& list = it->second;
    list.erase(std::remove_if(list.begin(), list.end(), [id](const Entry& e) { return e.id == id; }), list.end());
}

void GameEvents::Dispatch(const GameEvent& event) {
    auto it = listeners_.find(event.name);
    if (it == listeners_.end()) return;
    const auto copy = it->second;
    for (const auto& entry : copy) {
        if (entry.handler) entry.handler(event);
    }
}

} // namespace sdk
