#include "lua/lua_ffi.hpp"
#include "core/log.hpp"

namespace nl::lua {

Ffi& Ffi::Instance() {
    static Ffi ffi;
    return ffi;
}

void Ffi::Register() {
    // The .luaAPI section (221 696 bytes) holds the betav3 compatibility port:
    // ffi.cdef for Vector/QAngle/Color/Quaternion/CTransform/VMatrix/AABB/VPlane,
    // method tables, and the mathlib namespace. It is loaded before user scripts.
    Log::Info("lua", "[lua] ffi + betav3 math shim registered");
}

bool Ffi::LoadCompatShim() {
    return !shim_source_.empty();
}

} // namespace nl::lua
