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
#if __has_include("sdk/dump_offsets.hpp")
#include "sdk/dump_offsets.hpp"
#endif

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
#if __has_include("sdk/dump_offsets.hpp")
namespace rva = ::sdk::dump;
#else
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
#endif

// Sanity-check a candidate CGameEntitySystem pointer: header fields must
// look plausible, otherwise the source (stale RVA / wrong pattern match)
// is rejected instead of poisoning every later read.
bool LooksLikeEntitySystem(void* es) {
    // Deliberately loose: the highest-index field offset moves between
    // builds, so it must NOT gate acceptance (a too-strict check here
    // silently discarded a correct resolution). Downstream reads are
    // all range-checked and the pawn scan self-validates with
    // health/team/origin, which is the real correctness test.
    if (!es || !nl::mem::IsReadable(es, 0x100)) return false;
    const uintptr_t chunk0 = nl::mem::ReadSafe<uintptr_t>(static_cast<const uint8_t*>(es) + 16, 0);
    const uintptr_t chunk1 = nl::mem::ReadSafe<uintptr_t>(static_cast<const uint8_t*>(es) + 24, 0);
    auto chunk_ok = [](uintptr_t c) {
        return c == 0 || nl::mem::IsReadable(reinterpret_cast<const void*>(c), 120);
    };
    return chunk_ok(chunk0) && chunk_ok(chunk1);
}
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

namespace {
bool ValidateEntityGlobal(void* global_addr) {
    void* es = nl::mem::ReadSafe<void*>(global_addr);
    return LooksLikeEntitySystem(es);
}
bool ValidateReadablePtrGlobal(void* global_addr) {
    void* ptr = nl::mem::ReadSafe<void*>(global_addr);
    return ptr != nullptr && nl::mem::IsReadable(ptr, 0x40);
}
bool ValidateMatrixGlobal(void* global_addr) {
    return nl::mem::IsReadable(global_addr, 64);
}
} // namespace

bool Runtime::ResolvePatternGroup(const char* anchor_name, void** out_global_addr,
                                  bool (*validate)(void*)) {
    *out_global_addr = nullptr;
    uint32_t group_rva = 0;
    bool have_anchor = false;
    for (unsigned i = 0; i < data::kPatternCount; ++i) {
        if (std::strcmp(data::kPatterns[i].name, anchor_name) == 0) {
            group_rva = data::kPatterns[i].global_rva;
            have_anchor = true;
            break;
        }
    }
    if (!have_anchor) return false;
    const nl::ModuleInfo module = nl::FindModule("client.dll");
    if (!module.valid()) return false;
    for (unsigned i = 0; i < data::kPatternCount; ++i) {
        const auto& entry = data::kPatterns[i];
        if (entry.global_rva != group_rva || std::strcmp(entry.module, "client.dll") != 0) continue;
        void* match = nl::PatternScanner::Find(module.base, module.size, entry.pattern);
        if (!match) continue;
        const auto* bytes = static_cast<const uint8_t*>(match);
        void* global = nullptr;
        if (entry.rip_offset != 0) {
            const int32_t disp = nl::mem::ReadSafe<int32_t>(bytes + entry.rip_offset, 0);
            global = const_cast<uint8_t*>(bytes + entry.rip_offset + 4 + disp);
        } else {
            global = match;
        }
        if (global && validate && validate(global)) {
            *out_global_addr = global;
            return true;
        }
    }
    return false;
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
        const uint32_t hp = Schema::Instance().Offset("C_BaseEntity", "m_iHealth", 0);
        const uint32_t fl = Schema::Instance().Offset("C_BaseEntity", "m_fFlags", 0);
        const bool sane = hp != 0 && fl != 0 && hp < 0x20000 && fl < 0x20000;
        Log::Info("runtime", "[runtime] schema resolved | health=+0x%x flags=+0x%x %s",
                  hp, fl, sane ? "OK" : "SUSPECT (fallbacks in use)");
#ifdef NL_HAVE_DUMP_OFFSETS
        // Cross-check schema offsets against the CI dump. A walker with a
        // wrong struct layout returns plausible-but-wrong offsets that
        // silently override correct fallbacks (hp/flags read as 0) - that
        // must be detected, not trusted.
        struct Probe {
            const char* cls;
            const char* field;
            uint32_t dump;
        };
        static constexpr Probe kProbes[] = {
            {"C_BaseEntity", "m_iHealth", dumpfb::kHealth},
            {"C_BaseEntity", "m_fFlags", dumpfb::kFlags},
            {"C_BaseEntity", "m_iTeamNum", dumpfb::kTeamNum},
            {"C_CSPlayerPawn", "m_ArmorValue", dumpfb::kArmor},
            {"CCSPlayerController", "m_hPlayerPawn", dumpfb::kPlayerPawnHandle},
        };
        int matches = 0;
        for (const Probe& probe : kProbes) {
            if (Schema::Instance().Offset(probe.cls, probe.field, 0xFFFFFFFFu) == probe.dump) ++matches;
        }
        Log::Info("runtime", "[runtime] schema probe: %d/%zu offsets match dump", matches,
                  sizeof(kProbes) / sizeof(kProbes[0]));
        if (matches < 3) {
            Schema::Instance().SetTrusted(false);
            Log::Error("error", "schema distrusted (probe mismatch) - using dump fallbacks");
        }
#endif
    }
}

bool Runtime::Resolve() {
    if (resolved_) return true;
    if (last_resolve_try_ms_ != 0 && NowMs() - last_resolve_try_ms_ < 1000) return resolved_;
    last_resolve_try_ms_ = NowMs();

    const char* source = "rva";
    bool ok = ResolveViaRva() && LooksLikeEntitySystem(entity_system_);
    if (!ok) {
        source = "pattern";
        // Drop possibly-garbage values from the failed RVA attempt.
        entity_system_ = nullptr;
        local_controller_ = nullptr;
        csgo_input_ = nullptr;
        global_vars_ = nullptr;
        pawn_global_ = nullptr;
        view_angles_global_ = nullptr;
        // Fallback: signature scan. Every signature that referenced the
        // same global in the dump build gets a chance (validated).
        ok = ResolvePatternGroup("entity_list", &entity_global_, &ValidateEntityGlobal);
        if (!ok) ok = ResolvePattern("entity_list", &entity_global_);
        ResolvePatternGroup("local_player_controller", &controller_global_, &ValidateReadablePtrGlobal);
        ResolvePatternGroup("view_matrix", &view_matrix_global_, &ValidateMatrixGlobal);
        ResolvePatternGroup("csgo_input", &input_global_, &ValidateReadablePtrGlobal);
        ResolvePatternGroup("global_vars", &global_vars_global_, &ValidateReadablePtrGlobal);
        if (entity_global_) entity_system_ = nl::mem::ReadSafe<void*>(entity_global_);
        if (controller_global_) {
            local_controller_ = nl::mem::ReadSafe<void*>(controller_global_);
            if (local_controller_ && !nl::mem::IsReadable(local_controller_, 0x100)) local_controller_ = nullptr;
        }
        if (input_global_) {
            csgo_input_ = nl::mem::ReadSafe<void*>(input_global_);
            if (csgo_input_ && !nl::mem::IsReadable(csgo_input_, 0x100)) csgo_input_ = nullptr;
        }
        if (global_vars_global_) global_vars_ = nl::mem::ReadSafe<void*>(global_vars_global_);
        ok = ok && LooksLikeEntitySystem(entity_system_);
    }

    resolved_ = ok;
    source_ = ok ? source : "none";
    if (resolved_) {
        Log::Info("runtime", "[runtime] globals resolved via %s | entity=%p controller=%p input=%p viewmtx=%p",
                  source, entity_system_, local_controller_, csgo_input_, view_matrix_global_);
    } else {
        Log::Info("runtime", "[runtime] globals unresolved (rva=%p pattern-entity=%p) - retrying", entity_global_, entity_system_);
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
#ifdef NL_HAVE_DUMP_OFFSETS
    const uint32_t off = SchemaOff({"CCSPlayerController"}, "m_hPlayerPawn", dumpfb::kPlayerPawnHandle);
#else
    const uint32_t off = SchemaOff({"CCSPlayerController"}, "m_hPlayerPawn", 0x92C);
#endif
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
    if (!pawn && local_controller_) {
        // Last resort when offsets are stale: scan the controller for a
        // plausible pawn handle (index 1..64 -> readable entity with sane
        // health/team/origin). Self-validating, runs until first hit.
        static int s_pawn_handle_off = -1;
        auto try_handle = [&](uint32_t off) -> void* {
            const uint32_t handle = nl::mem::ReadSafe<uint32_t>(
                static_cast<const uint8_t*>(local_controller_) + off, 0);
            if (!handle || handle == 0xFFFFFFFFu) return nullptr;
            const int idx = static_cast<int>(handle & 0x7FFF);
            if (idx < 1 || idx > 64) return nullptr;
            void* ent = GetEntityByIndex(idx);
            if (!ent || !nl::mem::IsReadable(ent, 0x100)) return nullptr;
            Entity candidate(ent);
            const int hp = candidate.health();
            const int team = candidate.team();
            const Vec3 org = candidate.origin();
            const bool sane_org = std::isfinite(org.x) && std::isfinite(org.y) && std::isfinite(org.z) &&
                                  std::fabs(org.x) < 50000.f && std::fabs(org.y) < 50000.f &&
                                  std::fabs(org.z) < 50000.f && org.length() > 0.01f;
            if (hp >= 1 && hp <= 100 && (team == 2 || team == 3) && sane_org) return ent;
            return nullptr;
        };
        if (s_pawn_handle_off >= 0) pawn = try_handle(static_cast<uint32_t>(s_pawn_handle_off));
        static unsigned long s_last_pawn_scan_ms = 0;
        const unsigned long scan_now = static_cast<unsigned long>(GetTickCount());
        if (!pawn && scan_now - s_last_pawn_scan_ms >= 250) {
            s_last_pawn_scan_ms = scan_now;
            for (uint32_t off = 0x400; off <= 0x1400 && !pawn; off += 4) {
                if (void* hit = try_handle(off)) {
                    s_pawn_handle_off = static_cast<int>(off);
                    pawn = hit;
                }
            }
        }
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
    const Vec3 prev_origin = frame.local_origin; // for ground heuristic below
    frame.local_origin = local.origin();
    frame.local_eye = local.eye_position();
    frame.flags = local.flags();
    frame.on_ground = (frame.flags & 1) != 0;
    if (frame.flags == 0 && frame.in_game) {
        // Flags offset likely wrong on this build. Fallback heuristic:
        // alive + no vertical velocity + barely moving origin = on ground.
        // (Velocity is filled just below; use previous frame's values.)
        const bool still = std::fabs(frame.velocity_z) < 8.f &&
                           (frame.local_origin - prev_origin).length() < 0.5f;
        frame.on_ground = frame.alive && still;
    }
    const Vec3 vel = local.velocity();
    frame.velocity = vel.length_2d();
    frame.velocity_z = vel.z;
    frame.view_angles = view_angles();
    frame.duck_amount = local.duck_amount();
    frame.ducking = frame.duck_amount > 0.1f;
    frame.scoped = local.is_scoped();
    frame.max_clients = 64;
    frame.highest_entity_index = highest_entity_index_;

    // Health/flags reading as 0 while a pawn exists almost always means a
    // wrong field offset (distrusted schema or stale dump). Calibrate the
    // health offset directly on the live pawn: an int in [1,100] whose
    // dump-relative neighbours look like life_state==0 and team in {2,3}.
    if (frame.in_game && frame.local_health == 0 && local_pawn_) {
        static unsigned long s_last_calib_ms = 0;
        static int s_calib_attempts = 0;
        const unsigned long now_ms = static_cast<unsigned long>(GetTickCount());
        const unsigned long calib_interval = s_calib_attempts < 20 ? 1000UL : 10000UL;
        if (now_ms - s_last_calib_ms >= calib_interval) {
            s_last_calib_ms = now_ms;
            ++s_calib_attempts;
#ifdef NL_HAVE_DUMP_OFFSETS
            constexpr uint32_t kDeltaLife = dumpfb::kLifeState - dumpfb::kHealth;
            constexpr uint32_t kDeltaTeam = dumpfb::kTeamNum - dumpfb::kHealth;
#else
            constexpr uint32_t kDeltaLife = 8;
            constexpr uint32_t kDeltaTeam = 0x9B;
#endif
            const auto* pawn = static_cast<const uint8_t*>(local_pawn_);
            for (uint32_t off = 0x100; off <= 0x1000; off += 4) {
                const int hp = nl::mem::ReadSafe<int>(pawn + off, 0);
                if (hp != 100) continue; // full-hp only: dead players read 0 everywhere
                const uint8_t life = nl::mem::ReadSafe<uint8_t>(pawn + off + kDeltaLife, 0xFF);
                const uint8_t team = nl::mem::ReadSafe<uint8_t>(pawn + off + kDeltaTeam, 0);
                if (life == 0 && (team == 2 || team == 3)) {
                    Schema::Instance().ForceOffset("C_BaseEntity", "m_iHealth", off);
                    Schema::Instance().ForceOffset("C_BaseEntity", "m_iTeamNum", off + kDeltaTeam);
                    Schema::Instance().ForceOffset("C_BaseEntity", "m_lifeState", off + kDeltaLife);
                    Log::Info("runtime", "[runtime] calibrated health offset +0x%x (hp=%d team=%d)",
                              off, hp, team);
                    frame.local_health = local.health();
                    frame.local_team = local.team();
                    frame.alive = frame.local_health > 0;
                    break;
                }
            }
        }
    }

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
    frame.weapon_damage = 0.f;
    frame.weapon_range = 8192.f;
    frame.weapon_range_modifier = 0.98f;
    frame.weapon_penetration = 1.f;
    frame.spread = 0.008f;
    frame.inaccuracy = 0.01f;
    if (local_pawn_ && local.active_weapon()) {
        frame.weapon_def_index = local.weapon_def_index();
        frame.weapon_id = frame.weapon_def_index != 0 ? frame.weapon_def_index : 1;
        // Built-in weapon stats (CS2): damage/range/range-modifier/armor-pen.
        // Rage damage gates read frame.weapon_damage - it MUST be filled
        // or nothing ever passes the minimum-damage check.
        struct WP {
            int def;
            float dmg, range, mod, pen;
        };
        static constexpr WP kWeapons[] = {
            {1, 53, 4096, 0.81f, 0.5f},   {2, 26, 4096, 0.95f, 1.5f},  {3, 35, 8192, 0.98f, 1.f},
            {4, 25, 4096, 0.90f, 1.f},    {7, 36, 8192, 0.98f, 1.f},   {8, 33, 8192, 0.98f, 1.f},
            {9, 115, 8192, 0.99f, 1.f},   {10, 25, 8192, 0.98f, 1.f},  {11, 80, 8192, 0.99f, 1.f},
            {13, 33, 8192, 0.98f, 1.f},   {14, 32, 8192, 0.98f, 1.f},  {16, 33, 8192, 0.98f, 1.f},
            {17, 27, 4096, 0.95f, 0.85f}, {19, 26, 4096, 0.95f, 0.85f}, {23, 26, 4096, 0.95f, 0.85f},
            {24, 35, 4096, 0.95f, 0.85f}, {26, 27, 4096, 0.95f, 0.85f}, {28, 26, 4096, 0.95f, 0.85f},
            {29, 38, 4096, 0.90f, 1.f},   {30, 33, 8192, 0.98f, 1.f},  {31, 88, 8192, 0.94f, 1.f},
            {32, 80, 8192, 0.99f, 1.f},   {36, 33, 4096, 0.90f, 1.f},  {38, 35, 4096, 0.90f, 1.f},
            {39, 35, 4096, 0.90f, 1.f},   {40, 33, 8192, 0.98f, 1.f},  {42, 55, 160, 0.99f, 1.f},
            {43, 0, 0, 0.98f, 0.f},       {44, 0, 0, 0.98f, 0.f},     {45, 0, 0, 0.98f, 0.f},
            {46, 0, 0, 0.98f, 0.f},       {47, 0, 0, 0.98f, 0.f},     {48, 0, 0, 0.98f, 0.f},
            {49, 0, 0, 0.98f, 0.f},       {57, 29, 4096, 0.95f, 0.85f}, {59, 55, 160, 0.99f, 1.f},
            {61, 35, 4096, 0.90f, 1.f},   {63, 31, 4096, 0.90f, 1.f},  {64, 86, 4096, 0.90f, 1.f},
            {500, 55, 160, 0.99f, 1.f},
        };
        float dmg = 30.f, range = 8192.f, mod = 0.98f, pen = 1.f; // unknown weapon: permissive
        for (const WP& w : kWeapons) {
            if (w.def == frame.weapon_def_index) {
                dmg = w.dmg;
                range = w.range;
                mod = w.mod;
                pen = w.pen;
                break;
            }
        }
        if (frame.weapon_def_index >= 500 && frame.weapon_def_index <= 526) {
            dmg = 55.f;
            range = 160.f;
        }
        frame.weapon_damage = dmg;
        frame.weapon_range = range;
        frame.weapon_range_modifier = mod;
        frame.weapon_penetration = pen;
    }
    return frame.in_game;
}

} // namespace sdk
