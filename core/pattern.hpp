#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace nl {

struct Pattern {
    std::string name;
    std::string signature;
    uintptr_t rva = 0;
    bool resolved = false;
};

class PatternScanner {
public:
    static void* Find(const uint8_t* base, size_t size, const char* signature);
    static void* FindInModule(const char* module_name, const char* signature);
    static std::vector<void*> FindAll(const uint8_t* base, size_t size, const char* signature);
    static bool Verify(const void* address, const char* signature);
};

} // namespace nl
