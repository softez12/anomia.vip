#include "lua/lua_bindings.hpp"

namespace nl::lua {

Bindings& Bindings::Instance() {
    static Bindings bindings;
    return bindings;
}

void Bindings::RegisterRender() {}
void Bindings::RegisterUtils() {}
void Bindings::RegisterUser() {}
void Bindings::RegisterGlobals() {}
void Bindings::RegisterInput() {}
void Bindings::RegisterFile() {}
void Bindings::RegisterJson() {}
void Bindings::RegisterBase64() {}
void Bindings::RegisterBit() {}
void Bindings::RegisterOs() {}
void Bindings::RegisterIo() {}
void Bindings::RegisterDebug() {}
void Bindings::RegisterPackage() {}
void Bindings::RegisterCoroutine() {}
void Bindings::RegisterString() {}
void Bindings::RegisterTable() {}

} // namespace nl::lua
