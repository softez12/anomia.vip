#pragma once
#include <string>

namespace nl::lua {

class Api {
public:
    static Api& Instance();
    void RegisterAll();
    void RegisterUi();
    void RegisterRender();
    void RegisterEntity();
    void RegisterEngine();
    void RegisterConfig();
    void RegisterUtils();
    void RegisterDb();
    void RegisterUser();
    void RegisterHooks();
    void RegisterEvents();
    void RegisterCvar();
    void RegisterTrace();
    void RegisterGlobals();
    void RegisterMath();
    void RegisterMenu();
    void RegisterInput();
    void RegisterFile();
    void RegisterHttp();
    void RegisterJson();
    void RegisterBase64();
    void RegisterFfi();
    void RegisterBit();
    void RegisterOs();
    void RegisterIo();
    void RegisterDebug();
    void RegisterPackage();
    void RegisterCoroutine();
    void RegisterString();
    void RegisterTable();
    void RegisterWl();
};

} // namespace nl::lua
