#pragma once
#include <string>

namespace nl::auth {

class Hwid {
public:
    static Hwid& Instance();
    std::string Compute();
    std::string MachineGuid();
    std::string VolumeSerial();
    std::string SmbiosUuid();
    std::string CpuId();
    std::string MacAddress();
    bool IsSpoofed() const { return spoofed_; }

private:
    bool spoofed_ = false;
};

} // namespace nl::auth
