#pragma once
#include <cstdint>
#include <string>

namespace nl::protection {

enum class VmKind { None, Lua, Spu, Rt5, Kb5, Help, B3, GrTx, E, Q, N, L, GhFix };

struct VmRegion {
    VmKind kind = VmKind::None;
    const char* name = "";
    uint32_t rva = 0;
    uint32_t size = 0;
};

class Vm {
public:
    static Vm& Instance();
    bool Init();
    VmKind Classify(uint32_t rva) const;
    const char* Name(VmKind kind) const;
    bool IsVirtualized(uint32_t rva) const;
    uint32_t Count() const;

private:
    VmRegion regions_[64]{};
    uint32_t count_ = 0;
};

} // namespace nl::protection
