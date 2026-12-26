#include "core/module.hpp"
#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>

namespace nl {

ModuleInfo FindModule(const char* name) {
    ModuleInfo info;
    info.name = name;
    HMODULE handle = GetModuleHandleA(name);
    if (!handle) {
        return info;
    }
    MODULEINFO mi{};
    if (GetModuleInformation(GetCurrentProcess(), handle, &mi, sizeof(mi))) {
        info.base = reinterpret_cast<uint8_t*>(mi.lpBaseOfDll);
        info.size = mi.SizeOfImage;
    }
    return info;
}

ModuleInfo FindModuleByAddress(const void* address) {
    ModuleInfo info;
    HMODULE handle = nullptr;
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCSTR>(address), &handle)) {
        return info;
    }
    char path[MAX_PATH]{};
    GetModuleFileNameA(handle, path, MAX_PATH);
    info.name = path;
    MODULEINFO mi{};
    if (GetModuleInformation(GetCurrentProcess(), handle, &mi, sizeof(mi))) {
        info.base = reinterpret_cast<uint8_t*>(mi.lpBaseOfDll);
        info.size = mi.SizeOfImage;
    }
    return info;
}

std::vector<ModuleInfo> ListModules() {
    std::vector<ModuleInfo> out;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
    if (snap == INVALID_HANDLE_VALUE) {
        return out;
    }
    MODULEENTRY32 entry{};
    entry.dwSize = sizeof(entry);
    if (Module32First(snap, &entry)) {
        do {
            ModuleInfo info;
            info.name = entry.szModule;
            info.base = entry.modBaseAddr;
            info.size = entry.modBaseSize;
            out.push_back(std::move(info));
        } while (Module32Next(snap, &entry));
    }
    CloseHandle(snap);
    return out;
}

void* FindExport(const ModuleInfo& module, const char* name) {
    if (!module.valid()) {
        return nullptr;
    }
    return reinterpret_cast<void*>(GetProcAddress(reinterpret_cast<HMODULE>(module.base), name));
}

} // namespace nl
