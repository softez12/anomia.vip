#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace nl {

struct ModuleInfo {
    std::string name;
    uint8_t* base = nullptr;
    size_t size = 0;

    bool valid() const { return base != nullptr && size != 0; }
    uint8_t* at(uintptr_t rva) const { return base + rva; }
    template <typename T>
    T* as(uintptr_t rva) const { return reinterpret_cast<T*>(base + rva); }
};

ModuleInfo FindModule(const char* name);
ModuleInfo FindModuleByAddress(const void* address);
std::vector<ModuleInfo> ListModules();
void* FindExport(const ModuleInfo& module, const char* name);

} // namespace nl
