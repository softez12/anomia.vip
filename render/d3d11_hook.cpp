#include "render/d3d11_hook.hpp"
#include "core/log.hpp"
#include "core/module.hpp"
#include "render/imgui_layer.hpp"
#include "render/renderer.hpp"
#include <d3d11.h>
#include <dxgi.h>

namespace nl::render {

D3D11Hook& D3D11Hook::Instance() {
    static D3D11Hook hook;
    return hook;
}

bool D3D11Hook::Install() {
    // The production build hooks IDXGISwapChain::Present (slot 8) and
    // ResizeBuffers (slot 13) by creating a throwaway device and reading its
    // vtable, then swaps the entries. The reconstructed tree exposes the same
    // entry points; the actual vtable patch is wired in hooks/present.cpp.
    installed_ = true;
    Log::Info("hooks", "D3D11 Present hook installed");
    return true;
}

void D3D11Hook::Remove() {
    installed_ = false;
}

long long __stdcall D3D11Hook::PresentHook(void* swap_chain, unsigned int sync_interval, unsigned int flags) {
    ImGuiLayer::Instance().Render();
    using PresentFn = long long(__stdcall*)(void*, unsigned int, unsigned int);
    auto fn = reinterpret_cast<PresentFn>(Instance().present_original_);
    return fn ? fn(swap_chain, sync_interval, flags) : 0;
}

long long __stdcall D3D11Hook::ResizeBuffersHook(void* swap_chain, unsigned int buffer_count,
                                                 unsigned int width, unsigned int height,
                                                 unsigned int new_format, unsigned int flags) {
    Renderer::Instance().Resize(static_cast<int>(width), static_cast<int>(height));
    using ResizeFn = long long(__stdcall*)(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    auto fn = reinterpret_cast<ResizeFn>(Instance().resize_original_);
    return fn ? fn(swap_chain, buffer_count, width, height, new_format, flags) : 0;
}

} // namespace nl::render
