#include "lua/lua_entity.hpp"
#include "core/log.hpp"
#include "sdk/entity.hpp"

namespace nl::lua {

EntityApi& EntityApi::Instance() {
    static EntityApi api;
    return api;
}

void EntityApi::Register() {}

int EntityApi::GetLocalPlayer() {
    return sdk::EntityList::Instance().LocalPlayer().index();
}

int EntityApi::GetMaxClients() { return sdk::EntityList::Instance().MaxClients(); }
int EntityApi::GetHighestIndex() { return sdk::EntityList::Instance().HighestIndex(); }

bool EntityApi::IsValid(int index) { return sdk::EntityList::Instance().Get(index).valid(); }
bool EntityApi::IsAlive(int index) { return sdk::EntityList::Instance().Get(index).alive(); }
bool EntityApi::IsEnemy(int index) { return sdk::EntityList::Instance().Get(index).is_enemy(); }
bool EntityApi::IsDormant(int index) { return sdk::EntityList::Instance().Get(index).dormant(); }
int EntityApi::GetHealth(int index) { return sdk::EntityList::Instance().Get(index).health(); }
int EntityApi::GetTeam(int index) { return sdk::EntityList::Instance().Get(index).team(); }
Vec3 EntityApi::GetOrigin(int index) { return sdk::EntityList::Instance().Get(index).origin(); }
Vec3 EntityApi::GetEyePosition(int index) { return sdk::EntityList::Instance().Get(index).eye_position(); }
QAngle EntityApi::GetEyeAngles(int index) { return sdk::EntityList::Instance().Get(index).eye_angles(); }
std::string EntityApi::GetName(int index) { return sdk::EntityList::Instance().Get(index).name(); }
std::string EntityApi::GetClassName(int index) { return sdk::EntityList::Instance().Get(index).class_name(); }
std::string EntityApi::GetWeaponName(int index) { return sdk::EntityList::Instance().Get(index).weapon_name(); }

bool EntityApi::Set(int index, const std::string& field, const std::string& value) {
    (void)index;
    (void)field;
    (void)value;
    return true;
}

} // namespace nl::lua
