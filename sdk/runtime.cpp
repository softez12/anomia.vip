#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "sdk/runtime.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "core/memory.hpp"
#include "core/module.hpp"
#include "core/pattern.hpp"
#include "sdk/entity.hpp"
#include "sdk/interfaces.hpp"
#include "sdk/schema.hpp"
#include "sdk/sdk_globals.hpp"

#include <cmath>
#include <cstring>
#include <initializer_list>

namespace sdk {

namespace {
unsigned long NowMs() {
    return static_cast<unsigned long>(GetTickCount());
}

// Try a schema field on several candidate classes (fields are declared on
// base classes, FindDeclaredClass only sees the declaring class).
uint32_t SchemaOff(std::initializer_list<const char*> classes, const char* field, uint32_t fallback) {
    for (const char* cls : classes) {
        const uint32_t off = Schema::Instance().Offset(cls, field, 0);
        if (off != 0) return off;
    }
    return fallback;
}

// client.dll global RVAs from the cs2-dumper output (regenerated daily;
// values below captured from the Dec 2026 dump). The game updates move
// these, hence the signature-scan fallback in ResolvePattern().
namespace rva {
inline constexpr uintptr_t kEntityList = 0x27145B0;
inline constexpr uintptr_t kLocalPlayerController = 0x2536300;
inline constexpr uintptr_t kLocalPlayerPawn = 0x255EAB8;
inline constexpr uintptr_t kViewMatrix = 0x25643D0;
inline constexpr uintptr_t kViewAngles = 0x2574BE8;
inline constexpr uintptr_t kCsgoInput = 0x2574560;
inline constexpr uintptr_t kGlobalVars = 0x222AAD0;
inline constexpr uint32_t kHighestEntityIndex = 0x2120; // inside CGameEntitySystem
} // namespace rva
} // namespace

Runtime& Runtime::Instance() {
    static Runtime runtime;
    return runtime;
}

bool Runtime::ResolvePattern(const char* name, void** out_global_addr) {
    *out_global_addr = nullptr;
    const data::PatternEntry* entry = nullptr;
    for (unsigned i = 0; i < data::kPatternCount; ++i) {
        if (std::strcmp(data::kPatterns[i].name, name) == 0) {
            entry = &data::kPatterns[i];
            break;
        }
    }
    if (!entry) return false;
    const nl::ModuleInfo module = nl::FindModule(entry->module);
    if (!module.valid()) return false;
    void* match = nl::PatternScanner::Find(module.base, module.size, entry->pattern);
    if (!match) return false;
    if (entry->rip_offset != 0) {
        const auto* bytes = static_cast<const uint8_t*>(match);
        const int32_t disp = nl::mem::ReadSafe<int32_t>(bytes + entry->rip_offset, 0);
        *out_global_addr = const_cast<uint8_t*>(bytes + entry->rip_offset + 4 + disp);
    } else {
        *out_global_addr = match;
    }
    return *out_global_addr != nullptr;
}

bool Runtime::ResolveViaRva() {
    const nl::ModuleInfo module = nl::FindModule("client.dll");
    if (!module.valid()) return false;
    const auto* base = static_cast<const uint8_t*>(module.base);
    entity_global_ = const_cast<uint8_t*>(base + rva::kEntityList);
    controller_global_ = const_cast<uint8_t*>(base + rva::kLocalPlayerController);
    pawn_global_ = const_cast<uint8_t*>(base + rva::kLocalPlayerPawn);
    view_matrix_global_ = const_cast<uint8_t*>(base + rva::kViewMatrix);
    view_angles_global_ = const_cast<uint8_t*>(base + rva::kViewAngles);
    input_global_ = const_cast<uint8_t*>(base + rva::kCsgoInput);
    global_vars_global_ = const_cast<uint8_t*>(base + rva::kGlobalVars);

    entity_system_ = nl::mem::ReadSafe<void*>(entity_global_);
    local_controller_ = nl::mem::ReadSafe<void*>(controller_global_);
    csgo_input_ = nl::mem::ReadSafe<void*>(input_global_);
    global_vars_ = nl::mem::ReadSafe<void*>(global_vars_global_);
    return entity_system_ != nullptr && nl::mem::IsReadable(entity_system_, 0x100);
}

void Runtime::ResolveSchema() {
    if (schema_tried_) return;
    if (NowMs() - last_schema_try_ms_ < 5000) return;
    last_schema_try_ms_ = NowMs();
    if (Schema::Instance().Resolve()) {
        schema_tried_ = true;
        Log::Info("runtime", "[runtime] schema system resolved");
    }
}

bool Runtime::Resolve() {
    if (resolved_) return true;
    if (last_resolve_try_ms_ != 0 && NowMs() - last_resolve_try_ms_ < 1000) return resolved_;
    last_resolve_try_ms_ = NowMs();

    bool ok = ResolveViaRva();
    if (!ok) {
        // Fallback: signature scan (legacy patterns may still match).
        ok = ResolvePattern("entity_list", &entity_global_);
        ok = ResolvePattern("local_player_controller", &controller_global_) && ok;
        ResolvePattern("view_matrix", &view_matrix_global_);
        ResolvePattern("csgo_input", &input_global_);
        ResolvePattern("global_vars", &global_vars_global_);
        if (entity_global_) entity_system_ = nl::mem::ReadSafe<void*>(entity_global_);
        if (controller_global_) local_controller_ = nl::mem::ReadSafe<void*>(controller_global_);
        if (input_global_) csgo_input_ = nl::mem::ReadSafe<void*>(input_global_);
        if (global_vars_global_) global_vars_ = nl::mem::ReadSafe<void*>(global_vars_global_);
        ok = ok && entity_system_ != nullptr;
    }

    resolved_ = ok;
    if (resolved_) {
        Log::Info("runtime", "[runtime] globals resolved | entity=%p controller=%p input=%p viewmtx=%p",
                  entity_system_, local_controller_, csgo_input_, view_matrix_global_);
    }
    return resolved_;
}

void* Runtime::global_addr(const char* name) const {
    if (std::strcmp(name, "entity_list") == 0) return entity_global_;
    if (std::strcmp(name, "local_player_controller") == 0) return controller_global_;
    if (std::strcmp(name, "local_player_pawn") == 0) return pawn_global_;
    if (std::strcmp(name, "view_matrix") == 0) return view_matrix_global_;
    if (std::strcmp(name, "view_angles") == 0) return view_angles_global_;
    if (std::strcmp(name, "csgo_input") == 0) return input_global_;
    if (std::strcmp(name, "global_vars") == 0) return global_vars_global_;
    return nullptr;
}

VMatrix Runtime::view_matrix() const {
    VMatrix vm{};
    if (view_matrix_global_) {
        nl::mem::TryRead(view_matrix_global_, vm);
    }
    return vm;
}

QAngle Runtime::view_angles() const {
    if (view_angles_global_) {
        return nl::mem::ReadSafe<QAngle>(view_angles_global_);
    }
    if (local_pawn_) {
        const uint32_t off = SchemaOff({"C_CSPlayerPawn"}, "m_angEyeAngles", 0x3630);
        return nl::mem::ReadSafe<QAngle>(static_cast<uint8_t*>(local_pawn_) + off);
    }
    return {};
}

void* Runtime::GetEntityByIndex(int index) const {
    if (!entity_system_ || index < 0) return nullptr;
    const uint8_t* system = static_cast<const uint8_t*>(entity_system_);
    const uintptr_t entry = nl::mem::ReadSafe<uintptr_t>(system + 8 * (index >> 9) + 16, 0);
    if (!entry) return nullptr;
    const uint8_t* slot = reinterpret_cast<const uint8_t*>(entry) + 120 * (index & 0x1FF);
    return nl::mem::ReadSafe<void*>(slot, nullptr);
}

void* Runtime::GetController(int index) const {
    return GetEntityByIndex(index);
}

void* Runtime::GetPawnFromController(void* controller) const {
    if (!controller || !nl::mem::IsReadable(controller, 0x100)) return nullptr;
    const uint32_t off = SchemaOff({"CCSPlayerController"}, "m_hPlayerPawn", 0x92C);
    const uint32_t handle = nl::mem::ReadSafe<uint32_t>(static_cast<uint8_t*>(controller) + off, 0);
    if (!handle) return nullptr;
    return GetEntityByIndex(static_cast<int>(handle & 0x7FFF));
}

void Runtime::RefreshLocal() {
    if (!resolved_) return;
    if (controller_global_) {
        local_controller_ = nl::mem::ReadSafe<void*>(controller_global_, local_controller_);
    }
    if (input_global_) {
        csgo_input_ = nl::mem::ReadSafe<void*>(input_global_, csgo_input_);
    }
    if (global_vars_global_) {
        global_vars_ = nl::mem::ReadSafe<void*>(global_vars_global_, global_vars_);
    }
    if (entity_global_) {
        entity_system_ = nl::mem::ReadSafe<void*>(entity_global_, entity_system_);
    }
    if (entity_system_) {
        const int highest = nl::mem::ReadSafe<int>(
            static_cast<const uint8_t*>(entity_system_) + rva::kHighestEntityIndex, 64);
        if (highest >= 64 && highest <= 4096) highest_entity_index_ = highest;
    }

    void* pawn = GetPawnFromController(local_controller_);
    if (!pawn && pawn_global_) {
        pawn = nl::mem::ReadSafe<void*>(pawn_global_, nullptr);
        if (pawn && !nl::mem::IsReadable(pawn, 0x100)) pawn = nullptr;
    }
    local_pawn_ = pawn;
}

bool Runtime::UpdateFrame() {
    Resolve();
    ResolveSchema();
    if (!resolved_) {
        nl::Globals::Frame().in_game = false;
        return false;
    }
    RefreshLocal();

    auto& frame = nl::Globals::Frame();
    frame.tick += 1;
    // Monotonic clock for HUD/hitmarker timing (engine global-vars layout
    // is build-specific; GetTickCount64 is stable and good enough here).
    frame.curtime = static_cast<float>(GetTickCount64()) / 1000.f;

    Entity local(local_pawn_);
    frame.in_game = local.valid() && nl::mem::IsReadable(local_pawn_, 0x100);
    frame.alive = frame.in_game && local.alive();
    frame.local_health = local.health();
    frame.local_team = local.team();
    frame.local_armor = static_cast<int>(local.armor());
    frame.local_origin = local.origin();
    frame.local_eye = local.eye_position();
    frame.flags = local.flags();
    frame.on_ground = (frame.flags & 1) != 0;
    const Vec3 vel = local.velocity();
    frame.velocity = vel.length_2d();
    frame.velocity_z = vel.z;
    frame.view_angles = view_angles();
    frame.duck_amount = local.duck_amount();
    frame.ducking = frame.duck_amount > 0.1f;
    frame.scoped = local.is_scoped();
    frame.max_clients = 64;
    frame.highest_entity_index = highest_entity_index_;

    // Crosshair target (schema-only: the field was removed from current
    // builds, so it stays -1 unless the resolver finds it again).
    const uint32_t xf_off = SchemaOff({"C_CSPlayerPawn"}, "m_iIDEntByCrosshair", 0);
    frame.crosshair_index = (xf_off != 0 && local_pawn_)
        ? static_cast<int>(nl::mem::ReadSafe<uint32_t>(static_cast<uint8_t*>(local_pawn_) + xf_off, 0) & 0x7FFF)
        : -1;

    // Aim punch for RCS (schema-only, same reasoning as above).
    const uint32_t ap_off = SchemaOff({"C_CSPlayerPawn"}, "m_aimPunchAngle", 0);
    if (ap_off != 0 && local_pawn_) {
        frame.aim_punch = nl::mem::ReadSafe<QAngle>(static_cast<uint8_t*>(local_pawn_) + ap_off);
    } else {
        frame.aim_punch = {};
    }

    // Active weapon def index (auto-pistol / grenade gates).
    frame.weapon_id = 0;
    frame.weapon_def_index = 0;
    if (local_pawn_ && local.active_weapon()) {
        frame.weapon_def_index = local.weapon_def_index();
        frame.weapon_id = frame.weapon_def_index != 0 ? frame.weapon_def_index : 1;
    }
    return frame.in_game;
}

} // namespace sdk
