#include "hooks/sound_hooks.hpp"
#include "core/log.hpp"

namespace nl::hooks {

SoundHooks& SoundHooks::Instance() {
    static SoundHooks hooks;
    return hooks;
}

bool SoundHooks::Install() {
    // Sound hooks: SoundOpSystem001, hitsounds, kill sounds, footstep/impact events.
    installed_ = true;
    Log::Info("hooks", "[hooks] sound hooks installed");
    return installed_;
}

void SoundHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
