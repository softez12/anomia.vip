#include "protection/vm.hpp"
#include "protection/sections.hpp"
#include <string>

namespace nl::protection {

Vm& Vm::Instance() {
    static Vm vm;
    return vm;
}

bool Vm::Init() {
    count_ = 0;
    for (const auto& section : kSections) {
        const std::string name = section.name;
        if (name.rfind(".lua", 0) == 0) regions_[count_++] = {VmKind::Lua, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".spu", 0) == 0) regions_[count_++] = {VmKind::Spu, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".rt5", 0) == 0) regions_[count_++] = {VmKind::Rt5, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".kb5", 0) == 0) regions_[count_++] = {VmKind::Kb5, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".help", 0) == 0) regions_[count_++] = {VmKind::Help, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".b3", 0) == 0) regions_[count_++] = {VmKind::B3, section.name, section.rva, section.virtual_size};
        else if (name == ".grTx") regions_[count_++] = {VmKind::GrTx, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".e", 0) == 0) regions_[count_++] = {VmKind::E, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".q", 0) == 0) regions_[count_++] = {VmKind::Q, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".n", 0) == 0) regions_[count_++] = {VmKind::N, section.name, section.rva, section.virtual_size};
        else if (name.rfind(".l", 0) == 0) regions_[count_++] = {VmKind::L, section.name, section.rva, section.virtual_size};
        else if (name == ".ghfix") regions_[count_++] = {VmKind::GhFix, section.name, section.rva, section.virtual_size};
    }
    return count_ > 0;
}

VmKind Vm::Classify(uint32_t rva) const {
    for (uint32_t i = 0; i < count_; ++i) {
        if (rva >= regions_[i].rva && rva < regions_[i].rva + regions_[i].size) return regions_[i].kind;
    }
    return VmKind::None;
}

const char* Vm::Name(VmKind kind) const {
    switch (kind) {
        case VmKind::Lua: return "lua";
        case VmKind::Spu: return "spu";
        case VmKind::Rt5: return "rt5";
        case VmKind::Kb5: return "kb5";
        case VmKind::Help: return "help";
        case VmKind::B3: return "b3";
        case VmKind::GrTx: return "grTx";
        case VmKind::E: return "e";
        case VmKind::Q: return "q";
        case VmKind::N: return "n";
        case VmKind::L: return "l";
        case VmKind::GhFix: return "ghfix";
        default: return "none";
    }
}

bool Vm::IsVirtualized(uint32_t rva) const {
    return Classify(rva) != VmKind::None;
}

uint32_t Vm::Count() const {
    return count_;
}

} // namespace nl::protection
