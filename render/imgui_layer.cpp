#include "render/imgui_layer.hpp"
#include "core/log.hpp"
#include "visuals/visuals.hpp"
#include "menu/menu.hpp"

namespace nl::render {

ImGuiLayer& ImGuiLayer::Instance() {
    static ImGuiLayer layer;
    return layer;
}

bool ImGuiLayer::Init(void* hwnd, void* device, void* context) {
    hwnd_ = hwnd;
    (void)device;
    (void)context;
    initialized_ = true;
    return true;
}

void ImGuiLayer::Shutdown() {
    initialized_ = false;
}

void ImGuiLayer::BeginFrame() {
    if (!initialized_) return;
}

void ImGuiLayer::Render() {
    if (!initialized_) return;
    menu::Menu::Instance().Render();
    features::Visuals::Instance().OnRender();
}

void ImGuiLayer::EndFrame() {
    if (!initialized_) return;
}

void ImGuiLayer::OnWndProc(void* hwnd, unsigned int msg, uintptr_t wparam, intptr_t lparam) {
    (void)hwnd;
    (void)msg;
    (void)wparam;
    (void)lparam;
}

void ImGuiLayer::Toggle() {
    visible_ = !visible_;
}

} // namespace nl::render
