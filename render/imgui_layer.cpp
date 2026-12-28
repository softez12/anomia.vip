#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>

#include "render/imgui_layer.hpp"
#include "core/log.hpp"
#include "hooks/create_move.hpp"
#include "core/globals.hpp"
#include "sdk/runtime.hpp"
#include "sdk/schema.hpp"
#include <cstdio>
#include "visuals/visuals.hpp"
#include "menu/binds.hpp"
#include "menu/menu.hpp"
#include "imgui.h"
#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace nl::render {

namespace {
bool g_insert_was_down = false;
}

ImGuiLayer& ImGuiLayer::Instance() {
    static ImGuiLayer layer;
    return layer;
}

long long __stdcall ImGuiLayer::WndProcHook(void* hwnd, unsigned int msg, uintptr_t wparam, intptr_t lparam) {
    auto& layer = Instance();
    LRESULT result = 0;
    bool handled = false;
    if (layer.initialized_) {
        result = ImGui_ImplWin32_WndProcHandler(static_cast<HWND>(hwnd), msg, wparam, lparam);
        handled = result != 0;
    }
    // While the menu is open, swallow game input so clicks/keys drive the UI.
    if (layer.initialized_ && menu::Menu::Instance().visible()) {
        const bool is_input = (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) ||
                              (msg >= WM_KEYFIRST && msg <= WM_KEYLAST) ||
                              msg == WM_CHAR || msg == WM_SETCURSOR || msg == WM_MOUSEACTIVATE;
        if (is_input) return 0;
    }
    (void)handled;
    auto original = reinterpret_cast<WNDPROC>(layer.wndproc_original_);
    return original ? original(static_cast<HWND>(hwnd), msg, wparam, lparam) : 0;
}

bool ImGuiLayer::Init(void* hwnd, void* device, void* context) {
    if (initialized_) return true;
    if (!hwnd || !device || !context) return false;

    hwnd_ = hwnd;
    device_ = device;
    context_ = context;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    io.MouseDrawCursor = false;

    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.WindowRounding = 0.f;
    style.ChildRounding = 0.f;
    style.FrameRounding = 2.f;
    style.PopupRounding = 3.f;
    style.GrabRounding = 2.f;
    style.WindowBorderSize = 1.f;
    style.FrameBorderSize = 1.f;
    style.WindowPadding = ImVec2(0, 0);
    style.ItemSpacing = ImVec2(8, 4);
    style.Colors[ImGuiCol_WindowBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(20, 20, 20, 255));
    style.Colors[ImGuiCol_ChildBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(20, 20, 20, 255));
    style.Colors[ImGuiCol_PopupBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(24, 24, 24, 255));
    style.Colors[ImGuiCol_Border] = ImGui::ColorConvertU32ToFloat4(IM_COL32(42, 42, 42, 255));
    style.Colors[ImGuiCol_FrameBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(32, 32, 32, 255));
    style.Colors[ImGuiCol_FrameBgHovered] = ImGui::ColorConvertU32ToFloat4(IM_COL32(40, 40, 40, 255));
    style.Colors[ImGuiCol_FrameBgActive] = ImGui::ColorConvertU32ToFloat4(IM_COL32(40, 40, 40, 255));
    style.Colors[ImGuiCol_Text] = ImGui::ColorConvertU32ToFloat4(IM_COL32(228, 228, 228, 255));
    style.Colors[ImGuiCol_CheckMark] = ImGui::ColorConvertU32ToFloat4(IM_COL32(115, 195, 35, 255));
    style.Colors[ImGuiCol_SliderGrab] = ImGui::ColorConvertU32ToFloat4(IM_COL32(235, 235, 235, 255));
    style.Colors[ImGuiCol_Header] = ImGui::ColorConvertU32ToFloat4(IM_COL32(52, 52, 52, 255));
    style.Colors[ImGuiCol_HeaderHovered] = ImGui::ColorConvertU32ToFloat4(IM_COL32(64, 64, 64, 255));

    ImFont* font = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\segoeui.ttf", 13.f);
    if (!font) font = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\verdana.ttf", 12.f);
    if (!font) io.Fonts->AddFontDefault();

    if (!ImGui_ImplWin32_Init(static_cast<HWND>(hwnd))) return false;
    if (!ImGui_ImplDX11_Init(static_cast<ID3D11Device*>(device), static_cast<ID3D11DeviceContext*>(context))) {
        ImGui_ImplWin32_Shutdown();
        return false;
    }

    wndproc_original_ = reinterpret_cast<void*>(
        SetWindowLongPtrW(static_cast<HWND>(hwnd), GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&ImGuiLayer::WndProcHook)));

    initialized_ = true;
    visible_ = menu::Menu::Instance().visible();
    Log::Info("render", "[render] ImGui initialized");
    return true;
}

void ImGuiLayer::Shutdown() {
    if (!initialized_) return;
    if (hwnd_ && wndproc_original_) {
        HWND hwnd = static_cast<HWND>(hwnd_);
        if (reinterpret_cast<void*>(GetWindowLongPtrW(hwnd, GWLP_WNDPROC)) == reinterpret_cast<void*>(&ImGuiLayer::WndProcHook)) {
            SetWindowLongPtrW(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(wndproc_original_));
        }
    }
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    initialized_ = false;
}

void ImGuiLayer::BeginFrame() {
    if (!initialized_) return;
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
}

void ImGuiLayer::Render() {
    if (!initialized_) return;

    // INSERT toggles the menu (also handled via WndProc when messages flow).
    const bool insert_down = (GetAsyncKeyState(VK_INSERT) & 0x8000) != 0;
    if (insert_down && !g_insert_was_down) {
        menu::Menu::Instance().Toggle();
        visible_ = menu::Menu::Instance().visible();
    }
    g_insert_was_down = insert_down;
    ImGui::GetIO().MouseDrawCursor = menu::Menu::Instance().visible();

    // Keep keybind states fresh even when CreateMove is not ticking
    // (main menu, loading screens). Idempotent with the per-tick update.
    menu::Binds::Instance().Update();

    // Fallback feature driver: when the CreateMove game hook could not be
    // installed, run the same feature tick from the render thread so the
    // cheat still works instead of silently doing nothing.
    if (!hooks::CreateMoveHook::Instance().installed()) {
        hooks::RunFeatureTick();
    }

    menu::Menu::Instance().Render();
    features::Visuals::Instance().OnRender();

    // Live runtime status: shown while the menu is open, and also during
    // gameplay whenever the runtime is not fully working - so a dead
    // feature set is diagnosable from any screenshot. Hidden when healthy
    // (in a match with a valid pawn) to stay out of recordings.
    {
        auto& rt = sdk::Runtime::Instance();
        const auto& fr = Globals::Frame();
        const bool healthy = rt.resolved() && fr.in_game;
        if (menu::Menu::Instance().visible() || !healthy) {
            char buf[320];
            ImDrawList* fg = ImGui::GetForegroundDrawList();
            const bool ok = rt.resolved() && fr.in_game && fr.local_health > 0;
            std::snprintf(buf, sizeof(buf), "RUNTIME %s (src=%s schema=%s) pawn=%p", ok ? "OK" : "FAIL",
                          rt.source_name(), sdk::Schema::Instance().trusted() ? "OK" : "BAD", rt.local_pawn());
            fg->AddText(ImVec2(12.f, 44.f), ok ? IM_COL32(126, 211, 33, 255) : IM_COL32(255, 70, 60, 255), buf);
            std::snprintf(buf, sizeof(buf), "ctrl=%p in_game=%d alive=%d hp=%d team=%d flags=0x%x tick=%d faults=%ld",
                          rt.local_controller(), fr.in_game ? 1 : 0, fr.alive ? 1 : 0,
                          fr.local_health, fr.local_team, fr.flags, fr.tick, hooks::FeatureTickFaults());
            fg->AddText(ImVec2(12.f, 62.f), IM_COL32(255, 210, 50, 255), buf);
        }
    }
}

void ImGuiLayer::EndFrame() {
    if (!initialized_) return;
    ImGui::Render();
}

void ImGuiLayer::RenderDrawData(void* swap_chain) {
    if (!initialized_ || !swap_chain) return;
    auto* chain = static_cast<IDXGISwapChain*>(swap_chain);
    ID3D11Device* device = static_cast<ID3D11Device*>(device_);
    if (!device) return;

    ID3D11RenderTargetView* rtv = nullptr;
    ID3D11Texture2D* back_buffer = nullptr;
    if (SUCCEEDED(chain->GetBuffer(0, IID_PPV_ARGS(&back_buffer))) && back_buffer) {
        device->CreateRenderTargetView(back_buffer, nullptr, &rtv);
        back_buffer->Release();
    }
    if (!rtv) return;

    ID3D11RenderTargetView* old_rtv = nullptr;
    ID3D11DepthStencilView* old_dsv = nullptr;
    if (context_) {
        static_cast<ID3D11DeviceContext*>(context_)->OMGetRenderTargets(1, &old_rtv, &old_dsv);
        static_cast<ID3D11DeviceContext*>(context_)->OMSetRenderTargets(1, &rtv, nullptr);
    }
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    if (context_) {
        static_cast<ID3D11DeviceContext*>(context_)->OMSetRenderTargets(1, &old_rtv, old_dsv);
        if (old_rtv) old_rtv->Release();
        if (old_dsv) old_dsv->Release();
    }
    rtv->Release();
}

void ImGuiLayer::OnWndProc(void* hwnd, unsigned int msg, uintptr_t wparam, intptr_t lparam) {
    (void)hwnd;
    (void)msg;
    (void)wparam;
    (void)lparam;
}

void ImGuiLayer::Toggle() {
    menu::Menu::Instance().Toggle();
    visible_ = menu::Menu::Instance().visible();
}

} // namespace nl::render
