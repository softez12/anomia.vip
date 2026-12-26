#include "auth/hwid.hpp"
#include <windows.h>

namespace nl::auth {

Hwid& Hwid::Instance() {
    static Hwid hwid;
    return hwid;
}

std::string Hwid::MachineGuid() {
    HKEY key = nullptr;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ, &key) != ERROR_SUCCESS) {
        return {};
    }
    char value[128]{};
    DWORD size = sizeof(value);
    RegQueryValueExA(key, "MachineGuid", nullptr, nullptr, reinterpret_cast<LPBYTE>(value), &size);
    RegCloseKey(key);
    return value;
}

std::string Hwid::VolumeSerial() {
    char path[MAX_PATH]{};
    GetSystemDirectoryA(path, MAX_PATH);
    DWORD serial = 0;
    GetVolumeInformationA(path, nullptr, 0, &serial, nullptr, nullptr, nullptr, 0);
    return std::to_string(serial);
}

std::string Hwid::SmbiosUuid() { return {}; }
std::string Hwid::CpuId() { return {}; }
std::string Hwid::MacAddress() { return {}; }

std::string Hwid::Compute() {
    return MachineGuid() + ":" + VolumeSerial();
}

} // namespace nl::auth
