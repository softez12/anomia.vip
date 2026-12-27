#include "sdk/schema.hpp"
#include "core/log.hpp"
#include "core/memory.hpp"
#include "sdk/interfaces.hpp"
#include "sdk/netvars_data.hpp"
#include <cstdio>

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace sdk {

namespace {
// Raw schema vtable calls are isolated: if the vtable layout guess is
// wrong for this build, the call faults here instead of taking down the
// whole feature tick. nullptr + faulted=true means "stop using schema".
void* CallFindScope(void* fn, void* self, const char* module, int arg, bool& faulted) {
    using Fn = void* (*)(void*, const char*, int);
    __try {
        return reinterpret_cast<Fn>(fn)(self, module, arg);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        faulted = true;
        return nullptr;
    }
}

void* CallFindClass(void* fn, void* self, const char* name, void** out, bool& faulted) {
    using Fn = void* (*)(void*, const char*, void**);
    __try {
        return reinterpret_cast<Fn>(fn)(self, name, out);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        faulted = true;
        return nullptr;
    }
}
} // namespace

Schema& Schema::Instance() {
    static Schema schema;
    return schema;
}

uint64_t Schema::Fnv1a(const char* text) {
    uint64_t hash = 0xcbf29ce484222325ull;
    if (!text) return hash;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p; ++p) {
        hash ^= *p;
        hash *= 0x100000001b3ull;
    }
    return hash;
}

bool Schema::Resolve() {
    if (faulted_) return false;
    system_ = Interfaces::Instance().Get("SchemaSystem_001");
    if (!system_) {
        Log::Error("error", "schema | SchemaSystem_001 not loaded");
        return false;
    }
    // SchemaSystem_001 vtable slot 13 (+0x68) = FindTypeScopeForModule("client.dll", 0).
    // TypeScope vtable slot 2 (+0x10) = FindDeclaredClass(name, &out).
    // CSchemaClassInfo: +0x24 field_count, +0x30 CSchemaClassField* (0x20 bytes each,
    // name std::string at +0x00, offset at +0x20). See SDK_REPORT.md §4.1.
    if (!nl::mem::IsReadable(system_, sizeof(void*))) {
        Log::Error("error", "schema | SchemaSystem_001 vtable unreadable");
        return false;
    }
    using FindScopeFn = void* (*)(void*, const char*, int);
    auto** system_vtable = *reinterpret_cast<void***>(system_);
    if (!system_vtable || !nl::mem::IsReadable(system_vtable, 14 * sizeof(void*)) ||
        !nl::mem::IsExecutable(system_vtable[13])) {
        Log::Error("error", "schema | FindTypeScopeForModule slot invalid (vtable layout mismatch)");
        return false;
    }
    bool call_faulted = false;
    type_scope_ = CallFindScope(system_vtable[13], system_, "client.dll", 0, call_faulted);
    if (call_faulted) {
        faulted_ = true;
        Log::Error("error", "schema | FindTypeScopeForModule faulted - schema disabled, using fallbacks");
        return false;
    }
    if (type_scope_ && !nl::mem::IsReadable(type_scope_, sizeof(void*))) {
        type_scope_ = nullptr;
    }
    if (!type_scope_) {
        Log::Error("error", "schema | FindTypeScopeForModule(client.dll) failed");
        return false;
    }
    return true;
}

const SchemaClass* Schema::FindClass(const char* name) {
    auto it = classes_.find(name ? name : "");
    return it == classes_.end() ? nullptr : &it->second;
}

const SchemaField* Schema::FindField(const char* class_name, const char* field_name) {
    const SchemaClass* cls = FindClass(class_name);
    if (!cls || !field_name) return nullptr;
    auto it = cls->fields.find(field_name);
    return it == cls->fields.end() ? nullptr : &it->second;
}

uint32_t Schema::Offset(const char* class_name, const char* field_name, uint32_t fallback) {
    if (!class_name || !field_name) return fallback;
    const std::string key = std::string(class_name) + "::" + field_name;
    const uint64_t hash = Fnv1a(key.c_str());
    auto cached = cache_.find(hash);
    if (cached != cache_.end()) return cached->second;

    uint32_t offset = fallback;
    if (!trusted_) return fallback; // schema distrusted: fallbacks only (cache already checked above)
    if (type_scope_) {
        using FindClassFn = void* (*)(void*, const char*, void**);
        auto** scope_vtable = nl::mem::IsReadable(type_scope_, sizeof(void*))
                                  ? *reinterpret_cast<void***>(type_scope_)
                                  : nullptr;
        auto find_class = (scope_vtable && nl::mem::IsReadable(scope_vtable, 3 * sizeof(void*)) &&
                           nl::mem::IsExecutable(scope_vtable[2]))
                              ? reinterpret_cast<FindClassFn>(scope_vtable[2])
                              : nullptr;
        if (!find_class || faulted_) {
            type_scope_ = nullptr; // layout mismatch: stop trying
        }
        void* class_info = nullptr;
        bool call_faulted = false;
        void* found = find_class ? CallFindClass(reinterpret_cast<void*>(find_class), type_scope_,
                                                 class_name, &class_info, call_faulted)
                                 : nullptr;
        if (call_faulted) {
            faulted_ = true;
            type_scope_ = nullptr;
            cache_[hash] = fallback;
            return fallback;
        }
        if (found && class_info && nl::mem::IsReadable(class_info, 0x38)) {
            const auto* info = static_cast<const SchemaClassInfo*>(class_info);
            for (uint16_t i = 0; i < info->field_count && info->fields; ++i) {
                if (info->fields[i].name == field_name) {
                    offset = info->fields[i].offset;
                    break;
                }
            }
        }
    }
    cache_[hash] = offset;
    return offset;
}

void Schema::SetTrusted(bool trusted) {
    if (trusted_ == trusted) return;
    trusted_ = trusted;
    if (!trusted_) cache_.clear(); // drop possibly-garbage schema reads
}

void Schema::ForceOffset(const char* class_name, const char* field_name, uint32_t offset) {
    if (!class_name || !field_name) return;
    const std::string key = std::string(class_name) + "::" + field_name;
    cache_[Fnv1a(key.c_str())] = offset;
}

bool Schema::Dump(const char* path) const {
    FILE* file = fopen(path, "w");
    if (!file) return false;
    for (const auto& [name, cls] : classes_) {
        fprintf(file, "class %s size=0x%x\n", name.c_str(), cls.size);
        for (const auto& [fname, field] : cls.fields) {
            fprintf(file, "  %s %s +0x%x\n", field.type.c_str(), fname.c_str(), field.offset);
        }
    }
    fclose(file);
    return true;
}

} // namespace sdk
