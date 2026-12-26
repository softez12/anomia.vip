#pragma once

namespace nl::lua {

class Bindings {
public:
    static Bindings& Instance();
    void RegisterRender();
    void RegisterUtils();
    void RegisterUser();
    void RegisterGlobals();
    void RegisterInput();
    void RegisterFile();
    void RegisterJson();
    void RegisterBase64();
    void RegisterBit();
    void RegisterOs();
    void RegisterIo();
    void RegisterDebug();
    void RegisterPackage();
    void RegisterCoroutine();
    void RegisterString();
    void RegisterTable();
};

} // namespace nl::lua
