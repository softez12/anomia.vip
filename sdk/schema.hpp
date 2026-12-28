#pragma once
#include "core/types.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>

namespace sdk {

// Layout reconstructed in analysis/07_sdk/SDK_REPORT.md §4.2.
struct SchemaClassField {
    std::string name;   // +0x00 (SSO 0x20)
    uint32_t offset;    // +0x20
};

struct SchemaClassInfo {
    uint8_t pad[0x24];
    uint16_t field_count;        // +0x24
    uint8_t pad2[0x0a];
    SchemaClassField* fields;    // +0x30
};

struct SchemaField {
    std::string name;
    std::string type;
    uint32_t offset = 0;
};

struct SchemaClass {
    std::string name;
    uint32_t size = 0;
    std::unordered_map<std::string, SchemaField> fields;
};

class Schema {
public:
    static Schema& Instance();
    bool Resolve();
    const SchemaClass* FindClass(const char* name);
    const SchemaField* FindField(const char* class_name, const char* field_name);
    uint32_t Offset(const char* class_name, const char* field_name, uint32_t fallback = 0);
    // Schema trust: cleared when probed offsets disagree with the dump
    // (walker layout mismatch) - Offset() then returns fallbacks only.
    void SetTrusted(bool trusted);
    bool trusted() const { return trusted_; }
    // Install a calibrated offset (wins over cache and fallbacks).
    void ForceOffset(const char* class_name, const char* field_name, uint32_t offset);
    bool Dump(const char* path) const;
    static uint64_t Fnv1a(const char* text);

private:
    void* system_ = nullptr;   // SchemaSystem_001 (schemasystem.dll, global 0x11089f0)
    void* type_scope_ = nullptr;
    bool faulted_ = false;     // a raw vtable call faulted: layout mismatch, stop trying
    bool trusted_ = true;      // probed offsets agree with the dump
    std::unordered_map<std::string, SchemaClass> classes_;
    std::unordered_map<uint64_t, uint32_t> cache_;
};

} // namespace sdk
