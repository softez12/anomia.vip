#include "protection/fixups.hpp"
#include "core/log.hpp"
#include "core/module.hpp"
#include "protection/sections.hpp"
#include <string>

namespace nl::protection {

Fixups& Fixups::Instance() {
    static Fixups fixups;
    return fixups;
}

bool Fixups::Init() {
    // Fixup sections: .fixdata, .inFix, .ghfix, .lpcfix, .ncfix, .uifix.
    // The protector stores relocation/import/VM-entry patches there and applies
    // them at load time. The reconstructed tree verifies the sections exist.
    const nl::ModuleInfo self = nl::FindModuleByAddress(reinterpret_cast<const void*>(&Fixups::Instance));
    if (!self.valid()) {
        error_ = "module not found";
        return false;
    }
    count_ = 0;
    for (const auto& section : kSections) {
        const std::string name = section.name;
        if (name == ".fixdata" || name == ".inFix" || name == ".ghfix" ||
            name == ".lpcfix" || name == ".ncfix" || name == ".uifix") {
            ++count_;
        }
    }
    return count_ > 0;
}

bool Fixups::Apply() {
    return count_ > 0;
}

} // namespace nl::protection
