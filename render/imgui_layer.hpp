#pragma once
#include "core/types.hpp"

namespace nl::render {

class ImGuiLayer {
public:
    static ImGuiLayer& Instance();
    bool Init(void* hwnd, void* device, void* context);
    void Shutdown();
    void BeginFrame();
    void Render();
    void EndFrame();
    void OnWndProc(void* hwnd, unsigned int msg, uintptr_t wparam, intptr_t lparam);
    bool visible() const { return visible_; }
    void Toggle();

private:
    bool initialized_ = false;
    bool visible_ = true;
    void* hwnd_ = nullptr;
};

} // namespace nl::render
