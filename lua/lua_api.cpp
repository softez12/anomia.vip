#include "lua/lua_api.hpp"
#include "core/log.hpp"
#include "lua/lua_bindings.hpp"
#include "lua/lua_cmd.hpp"
#include "lua/lua_config.hpp"
#include "lua/lua_cvar.hpp"
#include "lua/lua_db.hpp"
#include "lua/lua_engine.hpp"
#include "lua/lua_entity.hpp"
#include "lua/lua_esp.hpp"
#include "lua/lua_events.hpp"
#include "lua/lua_ffi.hpp"
#include "lua/lua_font.hpp"
#include "lua/lua_gear.hpp"
#include "lua/lua_hooks.hpp"
#include "lua/lua_http.hpp"
#include "lua/lua_mathlib.hpp"
#include "lua/lua_menu.hpp"
#include "lua/lua_multi_picker.hpp"
#include "lua/lua_particle.hpp"
#include "lua/lua_prediction.hpp"
#include "lua/lua_texture.hpp"
#include "lua/lua_trace.hpp"
#include "lua/lua_ui.hpp"
#include "lua/lua_view.hpp"

namespace nl::lua {

Api& Api::Instance() {
    static Api api;
    return api;
}

void Api::RegisterAll() {
    RegisterUi();
    RegisterRender();
    RegisterEntity();
    RegisterEngine();
    RegisterConfig();
    RegisterUtils();
    RegisterDb();
    RegisterUser();
    RegisterHooks();
    RegisterEvents();
    RegisterCvar();
    RegisterTrace();
    RegisterGlobals();
    RegisterMath();
    RegisterMenu();
    RegisterInput();
    RegisterFile();
    RegisterHttp();
    RegisterJson();
    RegisterBase64();
    RegisterFfi();
    RegisterBit();
    RegisterOs();
    RegisterIo();
    RegisterDebug();
    RegisterPackage();
    RegisterCoroutine();
    RegisterString();
    RegisterTable();
    RegisterWl();
    Log::Info("lua", "[lua] api registered");
}

void Api::RegisterUi() { Ui::Instance().Register(); }
void Api::RegisterRender() { Bindings::Instance().RegisterRender(); }
void Api::RegisterEntity() { EntityApi::Instance().Register(); }
void Api::RegisterEngine() { EngineApi::Instance().Register(); }
void Api::RegisterConfig() { ConfigApi::Instance().Register(); }
void Api::RegisterUtils() { Bindings::Instance().RegisterUtils(); }
void Api::RegisterDb() { Db::Instance().Register(); }
void Api::RegisterUser() { Bindings::Instance().RegisterUser(); }
void Api::RegisterHooks() { Hooks::Instance().Register(); }
void Api::RegisterEvents() { Events::Instance().Register(); }
void Api::RegisterCvar() { CvarApi::Instance().Register(); }
void Api::RegisterTrace() { TraceApi::Instance().Register(); }
void Api::RegisterGlobals() { Bindings::Instance().RegisterGlobals(); }
void Api::RegisterMath() { MathLib::Instance().Register(); }
void Api::RegisterMenu() { MenuApi::Instance().Register(); }
void Api::RegisterInput() { Bindings::Instance().RegisterInput(); }
void Api::RegisterFile() { Bindings::Instance().RegisterFile(); }
void Api::RegisterHttp() { Http::Instance().Register(); }
void Api::RegisterJson() { Bindings::Instance().RegisterJson(); }
void Api::RegisterBase64() { Bindings::Instance().RegisterBase64(); }
void Api::RegisterFfi() { Ffi::Instance().Register(); }
void Api::RegisterBit() { Bindings::Instance().RegisterBit(); }
void Api::RegisterOs() { Bindings::Instance().RegisterOs(); }
void Api::RegisterIo() { Bindings::Instance().RegisterIo(); }
void Api::RegisterDebug() { Bindings::Instance().RegisterDebug(); }
void Api::RegisterPackage() { Bindings::Instance().RegisterPackage(); }
void Api::RegisterCoroutine() { Bindings::Instance().RegisterCoroutine(); }
void Api::RegisterString() { Bindings::Instance().RegisterString(); }
void Api::RegisterTable() { Bindings::Instance().RegisterTable(); }
void Api::RegisterWl() {
    ViewApi::Instance().Register();
    CmdApi::Instance().Register();
    CvarApi::Instance().Register();
    GearApi::Instance().Register();
    ParticleApi::Instance().Register();
    TextureApi::Instance().Register();
    FontApi::Instance().Register();
    EspApi::Instance().Register();
    MultiPickerApi::Instance().Register();
    MenuApi::Instance().Register();
    PredictionApi::Instance().Register();
}

} // namespace nl::lua
