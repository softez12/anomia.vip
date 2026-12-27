#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "sdk/view.hpp"
#include "core/log.hpp"
#include "core/memory.hpp"
#include "sdk/entity.hpp"
#include "sdk/runtime.hpp"
#include "imgui.h"

#include <cmath>

namespace sdk {

View& View::Instance() {
    static View view;
    return view;
}

bool View::Resolve() {
    Runtime::Instance().Resolve();
    input_ = Runtime::Instance().csgo_input();
    render_ = input_;
    return input_ != nullptr;
}

QAngle View::GetViewAngles() {
    return Runtime::Instance().view_angles();
}

void View::SetViewAngles(const QAngle& angles) {
    // Local build: rotate the view with relative mouse motion.
    const QAngle current = GetViewAngles();
    float dyaw = angles.yaw - current.yaw;
    while (dyaw > 180.f) dyaw -= 360.f;
    while (dyaw < -180.f) dyaw += 360.f;
    const float dpitch = angles.pitch - current.pitch;
    const float deg_per_px = 0.022f; // m_yaw/m_pitch at sensitivity 1.0 (approx)
    const long dx = std::lround(dyaw / deg_per_px);
    const long dy = std::lround(dpitch / deg_per_px);
    if (dx == 0 && dy == 0) return;
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dx = dx;
    in.mi.dy = dy;
    in.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &in, sizeof(in));
}

VMatrix View::GetViewMatrix() {
    return Runtime::Instance().view_matrix();
}

VMatrix View::GetWorldToScreenMatrix() {
    return GetViewMatrix();
}

Vec2 View::WorldToScreen(const Vec3& world, bool* on_screen) {
    const VMatrix vm = GetViewMatrix();
    const float w = vm.m[3][0] * world.x + vm.m[3][1] * world.y + vm.m[3][2] * world.z + vm.m[3][3];
    if (w < 0.01f) {
        if (on_screen) *on_screen = false;
        return {};
    }
    const float x = vm.m[0][0] * world.x + vm.m[0][1] * world.y + vm.m[0][2] * world.z + vm.m[0][3];
    const float y = vm.m[1][0] * world.x + vm.m[1][1] * world.y + vm.m[1][2] * world.z + vm.m[1][3];
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    const float sw = display.x > 0.f ? display.x : 1920.f;
    const float sh = display.y > 0.f ? display.y : 1080.f;
    const float nx = x / w;
    const float ny = y / w;
    if (on_screen) {
        *on_screen = nx >= -1.f && nx <= 1.f && ny >= -1.f && ny <= 1.f;
    }
    return {(nx + 1.f) * 0.5f * sw, (1.f - ny) * 0.5f * sh};
}

Vec3 View::GetCameraPosition() {
    void* pawn = Runtime::Instance().local_pawn();
    return pawn ? Entity(pawn).eye_position() : Vec3{};
}

float View::GetFov() {
    return 90.f;
}

void View::SetFov(float fov) {
    (void)fov;
}

bool View::IsThirdPerson() {
    return false;
}

void View::SetThirdPerson(bool enabled, float distance) {
    (void)enabled;
    (void)distance;
}

void View::OverrideView(void* view_setup) {
    (void)view_setup;
}

} // namespace sdk
