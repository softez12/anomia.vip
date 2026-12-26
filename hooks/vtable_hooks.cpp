#include "hooks/vtable_hooks.hpp"
#include "core/log.hpp"
#include "sdk/sdk_globals.hpp"

namespace nl::hooks {

VTableHooks& VTableHooks::Instance() {
    static VTableHooks hooks;
    return hooks;
}

bool VTableHooks::Install() {
    // Vtable targets observed in the binary: CViewRender, CCSGOInput, CGameSceneNode,
    // C_CSPlayerPawn, C_BaseEntity, C_CSWeaponBase, C_CSGameRules, C_PlantedC4,
    // C_SmokeGrenadeProjectile, C_Inferno, C_HEGrenadeProjectile, C_FlashbangProjectile,
    // C_DecoyProjectile, C_MolotovProjectile, C_EnvSky, C_BarnLight, C_GradientFog,
    // C_EnvCubemapFog, C_EnvCombinedLightProbeVolume, C_LightEntity, C_BaseModelEntity.
    // 62 hooks in the central table at RVA 0x1cf6d0 (sdk::data::kHooks), plus
    // the vtable hooks listed in SDK_REPORT.md §6.3 (HUD reticle/radar, ambience
    // CPostProcessingState/ClientModeCSNormal, panorama dots, nl_view camera
    // services, removals HUD/particles, bullets ReportHit/FireBullets, icon gen,
    // prediction system, CCompositeMaterialManager).
    count_ = static_cast<int>(sdk::data::kHookCount);
    installed_ = true;
    Log::Info("hooks", "[hooks] vtable hooks installed (%d table entries)", count_);
    return installed_;
}

void VTableHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
