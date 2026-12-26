#pragma once
#include <cstdint>

namespace nl::protection {

struct FixupEntry {
    uint32_t rva = 0;
    uint32_t size = 0;
    uint32_t target = 0;
};

class Fixups {
public:
    static Fixups& Instance();
    bool Init();
    bool Apply();
    uint32_t Count() const { return count_; }
    const char* LastError() const { return error_; }

private:
    uint32_t count_ = 0;
    const char* error_ = "";
};

} // namespace nl::protection
