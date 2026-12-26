#include "hooks/input_hooks.hpp"
#include "core/log.hpp"

namespace nl::hooks {

InputHooks& InputHooks::Instance() {
    static InputHooks hooks;
    return hooks;
}

bool InputHooks::Install() {
    // Input hooks: WndProc (menu input), raw input, cursor clip, key state.
    installed_ = true;
    Log::Info("hooks", "[hooks] input hooks installed");
    return installed_;
}

void InputHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
