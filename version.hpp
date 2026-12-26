#pragma once
#include <cstdint>

namespace nl::version {

inline constexpr const char* kDllName = "NLRelease.dll";
inline constexpr const char* kExportName = "NLUpdateProfile";
inline constexpr uint64_t kImageBase = 0x180000000ull;
inline constexpr uint32_t kEntryPointRva = 0x4ed880;
inline constexpr uint32_t kSizeOfImage = 0x16ae000;
inline constexpr uint32_t kSectionCount = 68;
inline constexpr const char* kSha256 =
    "d8129af884bfb0658c17836623b9efc3499c913e5a465b381244b7436836fcd0";

// NLUpdateProfile ABI (see protection/profile.cpp): magic "NLUPD01", version 1,
// flags bit0 = name, bit1 = blob (<= 0x8000 bytes), bit2 = avatar.
inline constexpr uint64_t kProfileMagic = 0x31304450554c4eull; // "NLUPD01"
inline constexpr uint32_t kProfileVersion = 1;
inline constexpr uint32_t kProfileMaxBlob = 0x8000;
inline constexpr uint32_t kProfileMaxName = 0x100;

// Export stub at RVA 0x11c2000 returns 0x57 (87) when the profile API is disabled.
inline constexpr uint32_t kProfileDisabled = 0x57;
inline constexpr uint32_t kProfileBusy = 0xaa;

} // namespace nl::version
