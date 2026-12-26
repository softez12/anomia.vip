#include "lua/lua_gear.hpp"
#include "core/globals.hpp"

namespace nl::lua {

GearApi& GearApi::Instance() {
    static GearApi api;
    return api;
}

void GearApi::Register() {}
int GearApi::GetWeaponId() { return Globals::Frame().weapon_id; }
int GearApi::GetWeaponDefIndex() { return Globals::Frame().weapon_def_index; }
int GearApi::GetAmmo() { return 0; }
bool GearApi::IsReloading() { return false; }
bool GearApi::IsScoped() { return Globals::Frame().scoped; }
bool GearApi::HasDefuser() { return false; }
bool GearApi::HasHelmet() { return false; }
bool GearApi::HasArmor() { return Globals::Frame().local_armor > 0; }
std::string GearApi::GetWeaponName() { return {}; }

} // namespace nl::lua
