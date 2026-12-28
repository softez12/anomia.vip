#pragma once
#include "core/types.hpp"
#include <cstdint>

namespace sdk {

// Pattern/RVA-resolved view of the live client.dll globals (entity list,
// local controller/pawn, view matrix, view angles, CCSGOInput). Primary
// resolution uses the cs2-dumper global RVAs (Dec 2026 dump); the legacy
// signature patterns from sdk_globals.hpp remain as a fallback.
class Runtime {
public:
    static Runtime& Instance();
    bool Resolve();
    bool resolved() const { return resolved_; }
    const char* source_name() const { return source_; } // "rva" | "pattern" | "none"

    void* entity_system() const { return entity_system_; }
    void* local_controller() const { return local_controller_; }
    void* local_pawn() const { return local_pawn_; }
    void* csgo_input() const { return csgo_input_; }
    void* global_vars() const { return global_vars_; }
    int highest_entity_index() const { return highest_entity_index_; }
    VMatrix view_matrix() const;
    QAngle view_angles() const;

    void* GetEntityByIndex(int index) const;
    void* GetController(int index) const;
    void* GetPawnFromController(void* controller) const;

    // Refresh cached local pointers and Globals::Frame. Returns true when a
    // local pawn was found (player is in a match/spawned).
    bool UpdateFrame();

private:
    void* global_addr(const char* name) const;
    bool ResolvePattern(const char* name, void** out_global_addr);
    // Try every signature that referenced the same global in the dump
    // build; first candidate passing validate() wins.
    bool ResolvePatternGroup(const char* anchor_name, void** out_global_addr,
                             bool (*validate)(void* global_addr));
    bool ResolveViaRva();
    void ResolveSchema();
    void RefreshLocal();

    void* entity_global_ = nullptr;
    void* controller_global_ = nullptr;
    void* pawn_global_ = nullptr;
    void* view_matrix_global_ = nullptr;
    void* view_angles_global_ = nullptr;
    void* input_global_ = nullptr;
    void* global_vars_global_ = nullptr;

    void* entity_system_ = nullptr;
    void* local_controller_ = nullptr;
    void* local_pawn_ = nullptr;
    void* csgo_input_ = nullptr;
    void* global_vars_ = nullptr;

    bool resolved_ = false;
    const char* source_ = "none";
    bool schema_tried_ = false;
    int highest_entity_index_ = 64;
    unsigned long last_resolve_try_ms_ = 0;
    unsigned long last_schema_try_ms_ = 0;
};

} // namespace sdk
