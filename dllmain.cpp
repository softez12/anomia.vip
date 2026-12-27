#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "config/config.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "hooks/create_move.hpp"
#include "menu/binds.hpp"
#include "menu/menu.hpp"
#include "render/renderer.hpp"

// anomia.vip — local/offline build. Intended for local games and video
// recording only; not for use on official game servers.

static HMODULE g_module = nullptr;
static HANDLE g_init_thread = nullptr;

static DWORD WINAPI InitThread(LPVOID) {
    // Give the game a moment after LoadLibrary / ManualMap.
    Sleep(1000);

    nl::Log::Init(nullptr);
    nl::Config::Instance().LoadDefaults();
    // Restore the last saved profile if one exists.
    nl::Config::Instance().LoadProfile("default");

    nl::menu::Menu::Instance().Init();

    // Installs the DX11 Present hook. The ImGui layer (context, fonts,
    // WndProc hook) initializes itself on the first real Present call,
    // when a real device/context/window are available.
    if (!nl::render::Renderer::Instance().Init(nullptr)) {
        nl::Log::Error("error", "dllmain | renderer init failed");
        return 1;
    }

    nl::Log::Info("dllmain", "[dllmain] initialized, press INSERT for menu");
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID reserved) {
    (void)reserved;
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        g_module = hModule;
        DisableThreadLibraryCalls(hModule);

        // No heavy work under the loader lock — init on its own thread.
        g_init_thread = CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
        if (!g_init_thread) {
            return FALSE;
        }
        break;

    case DLL_PROCESS_DETACH:
        nl::Globals::Shutdown() = true;
        if (g_init_thread) {
            WaitForSingleObject(g_init_thread, 1000);
            CloseHandle(g_init_thread);
            g_init_thread = nullptr;
            nl::render::Renderer::Instance().Shutdown();
        }
        break;
    default:
        break;
    }
    return TRUE;
}
