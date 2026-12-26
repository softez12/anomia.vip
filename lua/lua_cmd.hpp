#pragma once
#include "core/types.hpp"

namespace nl::lua {

class CmdApi {
public:
    static CmdApi& Instance();
    void Register();
    int GetCommandNumber();
    int GetTickCount();
    QAngle GetViewAngles();
    void SetViewAngles(const QAngle& angles);
    Vec3 GetForwardMove();
    void SetForwardMove(const Vec3& move);
    Vec3 GetLeftMove();
    void SetLeftMove(const Vec3& move);
    int GetButtons();
    void SetButtons(int buttons);
    void AddButton(int button);
    void RemoveButton(int button);
};

} // namespace nl::lua
