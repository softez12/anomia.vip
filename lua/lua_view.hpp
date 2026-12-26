#pragma once
#include "core/types.hpp"

namespace nl::lua {

class ViewApi {
public:
    static ViewApi& Instance();
    void Register();
    QAngle GetAngles();
    void SetAngles(const QAngle& angles);
    Vec3 GetOrigin();
    Vec3 GetEye();
    float GetFov();
    void SetFov(float fov);
    bool IsThirdPerson();
    void SetThirdPerson(bool enabled, float distance);
    void OverrideView(void* view);
};

} // namespace nl::lua
