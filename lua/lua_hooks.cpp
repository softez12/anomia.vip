#include "lua/lua_hooks.hpp"
#include "core/log.hpp"

namespace nl::lua {

Hooks& Hooks::Instance() {
    static Hooks hooks;
    return hooks;
}

void Hooks::Register() {
    // The embedded Lua shim wraps hooks.add so scripts can pass a C function
    // pointer string (ffi.cast) and keep the callback alive:
    //   local raw = hooks.add; hooks.add = function(target, a, b) ... end
    Log::Info("lua", "[lua] hooks.add registered");
}

uint64_t Hooks::Add(const std::string& target, const std::string& callback) {
    const uint64_t id = next_id_++;
    hooks_.push_back({id, target, callback, true});
    return id;
}

bool Hooks::Remove(uint64_t id) {
    for (auto it = hooks_.begin(); it != hooks_.end(); ++it) {
        if (it->id == id) {
            hooks_.erase(it);
            return true;
        }
    }
    return false;
}

void Hooks::Dispatch(const std::string& target) {
    for (const auto& hook : hooks_) {
        if (hook.enabled && hook.target == target) {
            // Callback invocation is performed by the Lua VM bridge.
        }
    }
}

} // namespace nl::lua
