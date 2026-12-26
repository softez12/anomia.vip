#pragma once
#include "core/types.hpp"

namespace sdk {

class View {
public:
    static View& Instance();
    bool Resolve();
    QAngle GetViewAngles();
    void SetViewAngles(const QAngle& angles);
    VMatrix GetViewMatrix();
    VMatrix GetWorldToScreenMatrix();
    Vec2 WorldToScreen(const Vec3& world, bool* on_screen = nullptr);
    Vec3 GetCameraPosition();
    float GetFov();
    void SetFov(float fov);
    bool IsThirdPerson();
    void SetThirdPerson(bool enabled, float distance = 120.f);
    void OverrideView(void* view_setup);

private:
    void* input_ = nullptr;
    void* render_ = nullptr;
    void* camera_ = nullptr;
};

} // namespace sdk
