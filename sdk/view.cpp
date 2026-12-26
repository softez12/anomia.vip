#include "sdk/view.hpp"
#include "core/log.hpp"
#include "core/memory.hpp"
#include "sdk/interfaces.hpp"

namespace sdk {

View& View::Instance() {
    static View view;
    return view;
}

bool View::Resolve() {
    input_ = Interfaces::Instance().Get("Source2ClientInput001");
    render_ = Interfaces::Instance().Get("Source2ClientRender001");
    camera_ = Interfaces::Instance().Get("Source2ClientCamera001");
    if (!input_) Log::Error("nl_view", "CCSGOInput not found");
    if (!render_) Log::Error("nl_view", "CViewRender not found");
    return input_ != nullptr;
}

QAngle View::GetViewAngles() {
    if (!input_) return {};
    return mem::Read<QAngle>(static_cast<uint8_t*>(input_) + 0x3f8);
}

void View::SetViewAngles(const QAngle& angles) {
    if (!input_) return;
    mem::Write(static_cast<uint8_t*>(input_) + 0x3f8, angles);
}

VMatrix View::GetViewMatrix() {
    if (!render_) return {};
    return mem::Read<VMatrix>(static_cast<uint8_t*>(render_) + 0x4a0);
}

VMatrix View::GetWorldToScreenMatrix() {
    return GetViewMatrix();
}

Vec2 View::WorldToScreen(const Vec3& world, bool* on_screen) {
    const VMatrix vm = GetWorldToScreenMatrix();
    const float w = vm.m[3][0] * world.x + vm.m[3][1] * world.y + vm.m[3][2] * world.z + vm.m[3][3];
    if (w < 0.01f) {
        if (on_screen) *on_screen = false;
        return {};
    }
    const float x = vm.m[0][0] * world.x + vm.m[0][1] * world.y + vm.m[0][2] * world.z + vm.m[0][3];
    const float y = vm.m[1][0] * world.x + vm.m[1][1] * world.y + vm.m[1][2] * world.z + vm.m[1][3];
    if (on_screen) *on_screen = true;
    return {x / w, y / w};
}

Vec3 View::GetCameraPosition() {
    if (!camera_) return {};
    return mem::Read<Vec3>(static_cast<uint8_t*>(camera_) + 0x10);
}

float View::GetFov() {
    return render_ ? mem::Read<float>(static_cast<uint8_t*>(render_) + 0x4f0) : 90.f;
}

void View::SetFov(float fov) {
    if (render_) mem::Write(static_cast<uint8_t*>(render_) + 0x4f0, fov);
}

bool View::IsThirdPerson() {
    return render_ && mem::Read<bool>(static_cast<uint8_t*>(render_) + 0x4f4);
}

void View::SetThirdPerson(bool enabled, float distance) {
    if (!render_) return;
    mem::Write(static_cast<uint8_t*>(render_) + 0x4f4, enabled);
    mem::Write(static_cast<uint8_t*>(render_) + 0x4f8, distance);
}

void View::OverrideView(void* view_setup) {
    (void)view_setup;
}

} // namespace sdk
