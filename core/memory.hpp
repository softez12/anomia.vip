#pragma once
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
    return size <= mbi.RegionSize;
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
