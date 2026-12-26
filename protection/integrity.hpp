#pragma once
#include <cstdint>

namespace nl::protection {

struct IntegrityReport {
    bool ok = true;
    uint32_t checked = 0;
    uint32_t failed = 0;
};

class Integrity {
public:
    static Integrity& Instance();
    bool Init();
    IntegrityReport Verify();
    uint32_t Checksum(const void* data, size_t size);
    bool VerifySection(const char* name);

private:
    bool initialized_ = false;
};

} // namespace nl::protection
