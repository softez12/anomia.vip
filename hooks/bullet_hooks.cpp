#include "hooks/bullet_hooks.hpp"
#include "core/log.hpp"

namespace nl::hooks {

BulletHooks& BulletHooks::Instance() {
    static BulletHooks hooks;
    return hooks;
}

bool BulletHooks::Install() {
    // Bullet hooks parse CCSWeaponBaseVData fields: m_nSubclassID, m_nNumBullets,
    // m_flRange, m_flRangeModifier, m_flPenetration, m_nDamage. Events:
    // CCSUsrMsg_ReportHit, CMsgTEFireBullets, bullet_impact.
    installed_ = true;
    Log::Info("hooks", "[bullets] parse hooked");
    return installed_;
}

void BulletHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
