#pragma once
#include <string>

namespace nl::lua {

class GearApi {
public:
    static GearApi& Instance();
    void Register();
    int GetWeaponId();
    int GetWeaponDefIndex();
    int GetAmmo();
    bool IsReloading();
    bool IsScoped();
    bool HasDefuser();
    bool HasHelmet();
    bool HasArmor();
    std::string GetWeaponName();
};

} // namespace nl::lua
