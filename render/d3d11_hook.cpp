#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>

#include "render/d3d11_hook.hpp"
#include "core/log.hpp"
#include "core/module.hpp"
#include "render/imgui_layer.hpp"
#include "render/renderer.hpp"

namespace nl::render {

namespace {
void** g_swapchain_vtable = nullptr;
void* g_present_original = nullptr;
void* g_resize_original = nullptr;
bool PatchSlot(void** slot, void* detour) {
    DWORD old_protect = 0;
    if (!VirtualProtect(slot, sizeof(void*), PAGE_EXECUTE_READWRITE, &old_protect)) return false;
    *slot = detour;
    VirtualProtect(slot, sizeof(void*), old_protect, &old_protect);
    return true;
}
} // namespace

D3D11Hook& D3D11Hook::Instance() {
    static D3D11Hook hook;
    return hook;
}

bool D3D11Hook::Install() {
    if (installed_) return true;

    // Throwaway device + window to learn the IDXGISwapChain vtable.
    HWND dummy_window = CreateWindowExA(0, "STATIC", "anomia-dummy", 0, 0, 0, 1, 1, nullptr, nullptr, nullptr, nullptr);
    IDXGIFactory* factory = nullptr;
    if (FAILED(CreateDXGIFactory(IID_PPV_ARGS(&factory))) || !factory) {
        if (dummy_window) DestroyWindow(dummy_window);
        Log::Error("hooks", "D3D11 hook: CreateDXGIFactory failed");
        return false;
    }

    DXGI_SWAP_CHAIN_DESC desc{};
    desc.BufferCount = 1;
    desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BufferDesc.RefreshRate.Numerator = 60;
    desc.BufferDesc.RefreshRate.Denominator = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.OutputWindow = dummy_window;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Windowed = TRUE;

    ID3D11Device* device = nullptr;
    ID3D11DeviceContext* context = nullptr;
    IDXGISwapChain* chain = nullptr;
    const HRESULT hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
                                                     D3D11_SDK_VERSION, &desc, &chain, &device, nullptr, &context);
    if (FAILED(hr) || !chain) {
        if (chain) chain->Release();
        if (device) device->Release();
        if (context) context->Release();
        factory->Release();
        if (dummy_window) DestroyWindow(dummy_window);
        Log::Error("hooks", "D3D11 hook: dummy swapchain failed (0x%08lx)", static_cast<long>(hr));
        return false;
    }

    g_swapchain_vtable = *reinterpret_cast<void***>(chain);
    g_present_original = g_swapchain_vtable[8];   // IDXGISwapChain::Present
    g_resize_original = g_swapchain_vtable[13];   // IDXGISwapChain::ResizeBuffers
    present_original_ = g_present_original;
    resize_original_ = g_resize_original;

    const bool ok_present = PatchSlot(&g_swapchain_vtable[8], reinterpret_cast<void*>(&D3D11Hook::PresentHook));
    const bool ok_resize = PatchSlot(&g_swapchain_vtable[13], reinterpret_cast<void*>(&D3D11Hook::ResizeBuffersHook));

    chain->Release();
    device->Release();
    context->Release();
    factory->Release();
    if (dummy_window) DestroyWindow(dummy_window);
    (void)factory;

    installed_ = ok_present && ok_resize;
    if (installed_) {
        Log::Info("hooks", "D3D11 Present hook installed");
    } else {
        Log::Error("hooks", "D3D11 hook: vtable patch failed");
    }
    return installed_;
}

void D3D11Hook::Remove() {
    if (!installed_ || !g_swapchain_vtable) return;
    PatchSlot(&g_swapchain_vtable[8], g_present_original);
    PatchSlot(&g_swapchain_vtable[13], g_resize_original);
    installed_ = false;
}

long long __stdcall D3D11Hook::PresentHook(void* swap_chain, unsigned int sync_interval, unsigned int flags) {
    using PresentFn = long long(__stdcall*)(void*, unsigned int, unsigned int);
    auto original = reinterpret_cast<PresentFn>(Instance().present_original_);

    static thread_local bool in_hook = false;
    if (!in_hook && swap_chain) {
        in_hook = true;
        auto& layer = ImGuiLayer::Instance();
        if (!layer.initialized()) {
            auto* chain = static_cast<IDXGISwapChain*>(swap_chain);
            ID3D11Device* device = nullptr;
            if (SUCCEEDED(chain->GetDevice(IID_PPV_ARGS(&device))) && device) {
                ID3D11DeviceContext* context = nullptr;
                device->GetImmediateContext(&context);
                DXGI_SWAP_CHAIN_DESC chain_desc{};
                HWND hwnd = nullptr;
                if (SUCCEEDED(chain->GetDesc(&chain_desc))) {
                    hwnd = chain_desc.OutputWindow;
                }
                if (context && hwnd) {
                    layer.Init(hwnd, device, context);
                }
                if (context) context->Release();
                device->Release();
            }
        }
        if (layer.initialized()) {
            layer.BeginFrame();
            layer.Render();
            layer.EndFrame();
            layer.RenderDrawData(swap_chain);
        }
        in_hook = false;
    }
    return original ? original(swap_chain, sync_interval, flags) : 0;
}

long long __stdcall D3D11Hook::ResizeBuffersHook(void* swap_chain, unsigned int buffer_count,
                                                 unsigned int width, unsigned int height,
                                                 unsigned int new_format, unsigned int flags) {
    using ResizeFn = long long(__stdcall*)(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    auto original = reinterpret_cast<ResizeFn>(Instance().resize_original_);
    Renderer::Instance().Resize(static_cast<int>(width), static_cast<int>(height));
    return original ? original(swap_chain, buffer_count, width, height, new_format, flags) : 0;
}

} // namespace nl::render
