#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::lua {

class EntityApi {
public:
    static EntityApi& Instance();
    void Register();
    int GetLocalPlayer();
    int GetMaxClients();
    int GetHighestIndex();
    bool IsValid(int index);
    bool IsAlive(int index);
    bool IsEnemy(int index);
    bool IsDormant(int index);
    int GetHealth(int index);
    int GetTeam(int index);
    Vec3 GetOrigin(int index);
    Vec3 GetEyePosition(int index);
    QAngle GetEyeAngles(int index);
    std::string GetName(int index);
    std::string GetClassName(int index);
    std::string GetWeaponName(int index);
    bool Set(int index, const std::string& field, const std::string& value);
};

} // namespace nl::lua
