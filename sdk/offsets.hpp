#pragma once
#include "core/types.hpp"
#include "sdk/sdk_globals.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace sdk {

struct OffsetEntry {
    const char* name;
    uintptr_t rva;
    const char* pattern;
};

// RVAs observed in neverlose.cs2.dll (sha256 d8129af8...). They are build-specific:
// resolve every entry through PatternScanner at load time and fall back to the RVA
// only when the module identity matches.
inline constexpr uint32_t kEntryPointRva = 0x4ed880;
inline constexpr uint32_t kUpdateProfileRva = 0x11c2000;
inline constexpr uint32_t kUpdateProfileBodyRva = 0x11c2006;

// Init / unload entry points reconstructed in analysis/07_sdk/SDK_REPORT.md.
inline constexpr uint32_t kInitRva = 0x3c93f0;
inline constexpr uint32_t kUnloadRva = 0x1d07d0;
inline constexpr uint32_t kHookTableRva = 0x1cf6d0;
inline constexpr uint32_t kResolvePatternsRva = 0x3ca5d0;
inline constexpr uint32_t kResolveOffsetsRva = 0x3ca8d0;
inline constexpr uint32_t kSchemaOffsetRva = 0x38eaf0;
inline constexpr uint32_t kFindVTableRva = 0x1d1f10;
inline constexpr uint32_t kFindObjectRva = 0x2e180;
inline constexpr uint32_t kPatternScanRva = 0x1d1e00;

// Globals resolved by the 108 named signatures (see sdk_globals.hpp).
inline constexpr uint32_t kEntityListGlobal = 0x9619d0;
inline constexpr uint32_t kLocalControllerGlobal = 0x9619d8;
inline constexpr uint32_t kViewMatrixGlobal = 0x9619e0;
inline constexpr uint32_t kCsgoInputGlobal = 0x961a38;
inline constexpr uint32_t kGlobalVarsGlobal = 0x961a50;
inline constexpr uint32_t kCreateMoveGlobal = 0x961a28;
inline constexpr uint32_t kPredictedCommandsGlobal = 0x961fd8;

inline constexpr const char* kClientDll = "client.dll";
inline constexpr const char* kEngineDll = "engine2.dll";
inline constexpr const char* kSchemaDll = "schemasystem.dll";
inline constexpr const char* kTier0Dll = "tier0.dll";
inline constexpr const char* kPanoramaDll = "panorama.dll";
inline constexpr const char* kMaterialDll = "materialsystem2.dll";
inline constexpr const char* kRenderDll = "rendersystemdx11.dll";
inline constexpr const char* kSceneDll = "scenesystem.dll";
inline constexpr const char* kMeshDll = "meshsystem.dll";
inline constexpr const char* kParticlesDll = "particles.dll";
inline constexpr const char* kSoundDll = "soundsystem.dll";
inline constexpr const char* kLocalizeDll = "localize.dll";
inline constexpr const char* kNetworkDll = "networksystem.dll";
inline constexpr const char* kResourcesDll = "resourcesystem.dll";
inline constexpr const char* kWorldDll = "worldrenderer.dll";
inline constexpr const char* kFileSystemDll = "filesystem_stdio.dll";

class Offsets {
public:
    static Offsets& Instance();
    bool Resolve();
    bool Resolved() const { return resolved_; }
    uintptr_t Get(const char* name) const;
    void* Address(const char* name) const;
    void* Global(const char* name) const;
    const std::vector<OffsetEntry>& entries() const { return entries_; }

private:
    std::vector<OffsetEntry> entries_;
    bool resolved_ = false;
};

} // namespace sdk
