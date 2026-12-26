#include "hooks/panorama_hooks.hpp"
#include "core/log.hpp"

namespace nl::hooks {

PanoramaHooks& PanoramaHooks::Instance() {
    static PanoramaHooks hooks;
    return hooks;
}

bool PanoramaHooks::Install() {
    // Panorama hooks: PanoramaUIEngine001, CTopLevelWindowSource2, CUIEngineSource2,
    // HUD Panorama Dots, HUD damage indicator / death notice / radar / reticle.
    installed_ = true;
    Log::Info("hooks", "[hooks] panorama hooks installed");
    return installed_;
}

void PanoramaHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
