#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::lua {

class EngineApi {
public:
    static EngineApi& Instance();
    void Register();
    bool Simulate(const void* input);
    Vec2 GetScreenSize();
    QAngle GetViewAngles();
    void SetViewAngles(const QAngle& angles);
    int GetTickCount();
    float GetCurtime();
    float GetFrametime();
    int GetLocalPlayerIndex();
    std::string GetMapName();
    bool IsInGame();
    bool IsConnected();
};

} // namespace nl::lua
