#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <cstdint>
#include <cstring>
#include <windows.h>

namespace nl::mem {

template <typename T>
inline T Read(const void* address) {
    T value{};
    std::memcpy(&value, address, sizeof(T));
    return value;
}

template <typename T>
inline bool Write(void* address, const T& value) {
    std::memcpy(address, &value, sizeof(T));
    return true;
}

inline bool IsReadable(const void* address, size_t size) {
    if (!address) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(address, &mbi, sizeof(mbi))) {
        return false;
    }
    if (mbi.State != MEM_COMMIT) {
        return false;
    }
    const DWORD protect = mbi.Protect & 0xff;
    if (protect == PAGE_NOACCESS || protect == PAGE_GUARD) {
        return false;
    }
    const uintptr_t offset = reinterpret_cast<uintptr_t>(address) - reinterpret_cast<uintptr_t>(mbi.BaseAddress);
    return offset + size <= mbi.RegionSize;
}

inline bool IsExecutable(const void* address) {
    if (!address) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(address, &mbi, sizeof(mbi))) return false;
    if (mbi.State != MEM_COMMIT) return false;
    const DWORD protect = mbi.Protect & 0xff;
    return protect == PAGE_EXECUTE || protect == PAGE_EXECUTE_READ ||
           protect == PAGE_EXECUTE_READWRITE || protect == PAGE_EXECUTE_WRITECOPY;
}

template <typename T>
inline bool TryRead(const void* address, T& out) {
    if (!IsReadable(address, sizeof(T))) return false;
    std::memcpy(&out, address, sizeof(T));
    return true;
}

template <typename T>
inline T ReadSafe(const void* address, T fallback = T{}) {
    T value{};
    return TryRead(address, value) ? value : fallback;
}

inline void* ResolveRipRelative(const uint8_t* instruction, size_t displacement_offset, size_t instruction_length) {
    const int32_t disp = Read<int32_t>(instruction + displacement_offset);
    return const_cast<uint8_t*>(instruction + instruction_length + disp);
}

inline void* VTableEntry(void* object, size_t index) {
    auto** vtable = *reinterpret_cast<void***>(object);
    return vtable[index];
}

} // namespace nl::mem
