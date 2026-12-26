#include "auth/http.hpp"
#include "auth/loader.hpp"
#include "auth/profile.hpp"
#include "auth/steam.hpp"
#include "config/config.hpp"
#include "core/convars.hpp"
#include "core/globals.hpp"
#include "core/hooks.hpp"
#include "core/log.hpp"
#include "core/module.hpp"
#include "antiaim/antiaim.hpp"
#include "grenade/grenade.hpp"
#include "legit/legitbot.hpp"
#include "misc/misc.hpp"
#include "movement/movement.hpp"
#include "rage/ragebot.hpp"
#include "skins/skins.hpp"
#include "visuals/visuals.hpp"
#include "hooks/bullet_hooks.hpp"
#include "hooks/create_move.hpp"
#include "hooks/econ_hooks.hpp"
#include "hooks/event_listeners.hpp"
#include "hooks/frame_stage.hpp"
#include "hooks/input_hooks.hpp"
#include "hooks/panorama_hooks.hpp"
#include "hooks/pattern_hooks.hpp"
#include "hooks/present.hpp"
#include "hooks/removals_hooks.hpp"
#include "hooks/sound_hooks.hpp"
#include "hooks/view_hooks.hpp"
#include "hooks/vtable_hooks.hpp"
#include "lua/lua_runtime.hpp"
#include "menu/menu.hpp"
#include "protection/anti_debug.hpp"
#include "protection/fixups.hpp"
#include "protection/integrity.hpp"
#include "protection/vm.hpp"
#include "protection/wingless_helper.hpp"
#include "render/renderer.hpp"
#include "sdk/econ.hpp"
#include "sdk/entity.hpp"
#include "sdk/game_events.hpp"
#include "sdk/interfaces.hpp"
#include "sdk/offsets.hpp"
#include "sdk/prediction.hpp"
#include "sdk/schema.hpp"
#include "sdk/trace.hpp"
#include "sdk/view.hpp"
#include "version.hpp"
#include <windows.h>

namespace {

bool WaitForGameModules() {
    // "client.dll / engine2.dll / schemasystem.dll not loaded after 60s"
    for (int i = 0; i < 600; ++i) {
        if (nl::FindModule("client.dll").valid() && nl::FindModule("engine2.dll").valid() &&
            nl::FindModule("schemasystem.dll").valid()) {
            return true;
        }
        Sleep(100);
    }
    nl::Log::Error("error", "client.dll / engine2.dll / schemasystem.dll not loaded after 60s");
    return false;
}

bool Initialize() {
    nl::Log::Init(".");
    nl::Log::Info("neverwin", "[neverwin] %s init", nl::version::kDllName);
    if (!WaitForGameModules()) return false;

    nl::protection::AntiDebug::Instance().Init();
    nl::protection::Vm::Instance().Init();
    nl::protection::Fixups::Instance().Init();
    nl::protection::Integrity::Instance().Init();
    nl::protection::WinglessHelper::Instance().Init();

    nl::Config::Instance().LoadDefaults();
    nl::auth::Loader::Instance().Init();
    nl::auth::HttpClient::Instance().Init();
    nl::auth::Steam::Instance().Init();

    sdk::Offsets::Instance().Resolve();
    sdk::Interfaces::Instance().Resolve();
    sdk::Schema::Instance().Resolve();
    sdk::EntityList::Instance().Resolve();
    sdk::View::Instance().Resolve();
    sdk::Trace::Instance().Resolve();
    sdk::Prediction::Instance().Resolve();
    sdk::GameEvents::Instance().Resolve();
    sdk::Econ::Instance().Resolve();
    nl::ConVars::Instance().Resolve();

    nl::render::Renderer::Instance().Init(nullptr);
    nl::menu::Menu::Instance().Init();
    nl::lua::LuaRuntime::Instance().Init();

    nl::hooks::PresentHook::Instance().Install();
    nl::hooks::CreateMoveHook::Instance().Install();
    nl::hooks::FrameStageHook::Instance().Install();
    nl::hooks::EventListeners::Instance().Install();
    nl::hooks::VTableHooks::Instance().Install();
    nl::hooks::PatternHooks::Instance().Install();
    nl::hooks::RemovalsHooks::Instance().Install();
    nl::hooks::BulletHooks::Instance().Install();
    nl::hooks::ViewHooks::Instance().Install();
    nl::hooks::InputHooks::Instance().Install();
    nl::hooks::PanoramaHooks::Instance().Install();
    nl::hooks::SoundHooks::Instance().Install();
    nl::hooks::EconHooks::Instance().Install();

    nl::Log::Info("neverwin", "[neverwin] initialized");
    return true;
}

void Shutdown() {
    nl::Globals::Shutdown() = true;
    nl::lua::LuaRuntime::Instance().Shutdown();
    nl::render::Renderer::Instance().Shutdown();
    nl::HookManager::Instance().RemoveAll();
    nl::auth::HttpClient::Instance().Shutdown();
    nl::Log::Shutdown();
}

DWORD WINAPI InitThread(LPVOID) {
    if (Initialize()) {
        while (!nl::Globals::Shutdown()) {
            nl::lua::LuaRuntime::Instance().Tick();
            nl::features::Ragebot::Instance().Run(nullptr);
            nl::features::Grenade::Instance().OnTick();
            nl::features::Visuals::Instance().Run();
            nl::features::Skins::Instance().Run();
            nl::features::Misc::Instance().OnTick();
            Sleep(1);
        }
    }
    return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        HANDLE thread = CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
        if (thread) CloseHandle(thread);
    } else if (reason == DLL_PROCESS_DETACH) {
        Shutdown();
    }
    return TRUE;
}

extern "C" __declspec(dllexport) uint32_t NLUpdateProfile(const void* data) {
    return nl::auth::Profile::Instance().Update(data);
}
