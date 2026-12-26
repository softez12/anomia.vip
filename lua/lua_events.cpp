#include "lua/lua_events.hpp"

namespace nl::lua {

Events& Events::Instance() {
    static Events events;
    return events;
}

void Events::Register() {}

uint64_t Events::Add(const std::string& event, const std::string& callback) {
    const uint64_t id = next_id_++;
    listeners_.push_back({id, event + ":" + callback});
    return id;
}

bool Events::Remove(uint64_t id) {
    for (auto it = listeners_.begin(); it != listeners_.end(); ++it) {
        if (it->first == id) {
            listeners_.erase(it);
            return true;
        }
    }
    return false;
}

void Events::Dispatch(const std::string& event, const void* payload) {
    (void)event;
    (void)payload;
}

} // namespace nl::lua
