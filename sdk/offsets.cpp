#include "sdk/offsets.hpp"
#include "core/log.hpp"
#include "core/memory.hpp"
#include "core/module.hpp"
#include "core/pattern.hpp"

namespace sdk {

Offsets& Offsets::Instance() {
    static Offsets offsets;
    return offsets;
}

bool Offsets::Resolve() {
    entries_.clear();
    entries_.push_back({"NLUpdateProfile", kUpdateProfileRva, nullptr});
    entries_.push_back({"EntryPoint", kEntryPointRva, nullptr});
    entries_.push_back({"Init", kInitRva, nullptr});
    entries_.push_back({"Unload", kUnloadRva, nullptr});

    // 108 named signatures from analysis/07_sdk/patterns.json. Each entry carries
    // the module, the byte pattern, the RIP-relative displacement offset and the
    // global RVA the original code stores the resolved address into.
    for (unsigned i = 0; i < data::kPatternCount; ++i) {
        const auto& p = data::kPatterns[i];
        entries_.push_back({p.name, p.global_rva, p.pattern});
        const nl::ModuleInfo module = nl::FindModule(p.module);
        if (!module.valid()) continue;
        void* match = nl::PatternScanner::Find(module.base, module.size, p.pattern);
        if (!match) {
            nl::Log::Error("error", "pattern not found | %s:%s | %s", p.module, p.name, p.pattern);
            continue;
        }
        if (p.rip_offset != 0) {
            const auto* bytes = static_cast<const uint8_t*>(match);
            const int32_t disp = nl::mem::Read<int32_t>(bytes + p.rip_offset);
            void* global = const_cast<uint8_t*>(bytes + p.rip_offset + 4 + disp);
            nl::Log::Info("patterns", "[patterns] %s -> %p (global 0x%x)", p.name, global, p.global_rva);
        }
    }
    resolved_ = true;
    return true;
}

uintptr_t Offsets::Get(const char* name) const {
    for (const auto& e : entries_) {
        if (e.name && std::string(e.name) == name) {
            return e.rva;
        }
    }
    return 0;
}

void* Offsets::Address(const char* name) const {
    const uintptr_t rva = Get(name);
    if (!rva) return nullptr;
    const auto self = nl::FindModuleByAddress(reinterpret_cast<const void*>(&Offsets::Instance));
    return self.valid() ? self.at(rva) : nullptr;
}

void* Offsets::Global(const char* name) const {
    for (unsigned i = 0; i < data::kPatternCount; ++i) {
        if (std::string(data::kPatterns[i].name) == name) {
            const nl::ModuleInfo module = nl::FindModule(data::kPatterns[i].module);
            if (!module.valid()) return nullptr;
            return module.at(data::kPatterns[i].global_rva);
        }
    }
    return nullptr;
}

} // namespace sdk
