#include "render/renderer.hpp"
#include "core/log.hpp"
#include "render/d3d11_hook.hpp"
#include "render/imgui_layer.hpp"

namespace nl::render {

Renderer& Renderer::Instance() {
    static Renderer renderer;
    return renderer;
}

bool Renderer::Init(void* hwnd) {
    hwnd_ = hwnd;
    if (!D3D11Hook::Instance().Install()) {
        Log::Error("error", "renderer | D3D11 hook install failed");
        return false;
    }
    ready_ = true;
    return true;
}

void Renderer::Shutdown() {
    D3D11Hook::Instance().Remove();
    ImGuiLayer::Instance().Shutdown();
    ready_ = false;
}

void Renderer::BeginFrame() {
    ImGuiLayer::Instance().BeginFrame();
}

void Renderer::EndFrame() {
    ImGuiLayer::Instance().EndFrame();
}

void Renderer::Resize(int width, int height) {
    width_ = width;
    height_ = height;
}

} // namespace nl::render
