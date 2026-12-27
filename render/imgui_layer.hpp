#pragma once
#include "core/types.hpp"

struct HWND__;

namespace nl::render {

class ImGuiLayer {
public:
    static ImGuiLayer& Instance();
    bool Init(void* hwnd, void* device, void* context);
    void Shutdown();
    void BeginFrame();
    void Render();
    void EndFrame();
    void RenderDrawData(void* swap_chain);
    void OnWndProc(void* hwnd, unsigned int msg, uintptr_t wparam, intptr_t lparam);
    bool initialized() const { return initialized_; }
    bool visible() const { return visible_; }
    void Toggle();

private:
    static long long __stdcall WndProcHook(void* hwnd, unsigned int msg, uintptr_t wparam, intptr_t lparam);

    bool initialized_ = false;
    bool visible_ = true;
    void* hwnd_ = nullptr;
    void* device_ = nullptr;
    void* context_ = nullptr;
    void* wndproc_original_ = nullptr;
};

} // namespace nl::render
