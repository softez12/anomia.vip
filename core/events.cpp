#include "core/events.hpp"
#include <algorithm>

namespace nl {

EventBus& EventBus::Instance() {
    static EventBus bus;
    return bus;
}

uint64_t EventBus::Subscribe(const std::string& name, Handler handler) {
    const uint64_t id = next_id_++;
    handlers_[name].push_back({id, std::move(handler)});
    return id;
}

void EventBus::Unsubscribe(const std::string& name, uint64_t id) {
    auto it = handlers_.find(name);
    if (it == handlers_.end()) return;
    auto& list = it->second;
    list.erase(std::remove_if(list.begin(), list.end(), [id](const Entry& e) { return e.id == id; }), list.end());
}

void EventBus::Emit(const std::string& name, const void* payload) {
    auto it = handlers_.find(name);
    if (it == handlers_.end()) return;
    const auto copy = it->second;
    for (const auto& entry : copy) {
        if (entry.handler) entry.handler(payload);
    }
}

void EventBus::Clear() {
    handlers_.clear();
}

} // namespace nl
