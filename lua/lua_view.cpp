#include "lua/lua_view.hpp"
#include "core/globals.hpp"
#include "sdk/view.hpp"

namespace nl::lua {

ViewApi& ViewApi::Instance() {
    static ViewApi api;
    return api;
}

void ViewApi::Register() {}
QAngle ViewApi::GetAngles() { return sdk::View::Instance().GetViewAngles(); }
void ViewApi::SetAngles(const QAngle& angles) { sdk::View::Instance().SetViewAngles(angles); }
Vec3 ViewApi::GetOrigin() { return Globals::Frame().local_origin; }
Vec3 ViewApi::GetEye() { return Globals::Frame().local_eye; }
float ViewApi::GetFov() { return sdk::View::Instance().GetFov(); }
void ViewApi::SetFov(float fov) { sdk::View::Instance().SetFov(fov); }
bool ViewApi::IsThirdPerson() { return sdk::View::Instance().IsThirdPerson(); }
void ViewApi::SetThirdPerson(bool enabled, float distance) { sdk::View::Instance().SetThirdPerson(enabled, distance); }
void ViewApi::OverrideView(void* view) { sdk::View::Instance().OverrideView(view); }

} // namespace nl::lua
