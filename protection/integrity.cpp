#include "protection/integrity.hpp"
#include "core/log.hpp"
#include "core/module.hpp"
#include "protection/sections.hpp"
#include <string>

namespace nl::protection {

Integrity& Integrity::Instance() {
    static Integrity integrity;
    return integrity;
}

bool Integrity::Init() {
    initialized_ = true;
    return true;
}

uint32_t Integrity::Checksum(const void* data, size_t size) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < size; ++i) {
        hash ^= bytes[i];
        hash *= 16777619u;
    }
    return hash;
}

bool Integrity::VerifySection(const char* name) {
    const nl::ModuleInfo self = nl::FindModuleByAddress(reinterpret_cast<const void*>(&Integrity::Instance));
    if (!self.valid() || !name) return false;
    for (const auto& section : kSections) {
        if (std::string(section.name) == name) {
            return self.at(section.rva) != nullptr;
        }
    }
    return false;
}

IntegrityReport Integrity::Verify() {
    IntegrityReport report;
    for (const auto& section : kSections) {
        ++report.checked;
        if (!VerifySection(section.name)) {
            ++report.failed;
            report.ok = false;
        }
    }
    return report;
}

} // namespace nl::protection
