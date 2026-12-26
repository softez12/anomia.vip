#include "core/pattern.hpp"
#include "core/module.hpp"
#include <cctype>
#include <cstring>

namespace nl {

namespace {

struct BytePattern {
    std::vector<uint8_t> bytes;
    std::vector<uint8_t> mask;

    explicit BytePattern(const char* text) {
        const char* p = text;
        while (*p) {
            while (*p == ' ') ++p;
            if (!*p) break;
            if (*p == '?') {
                bytes.push_back(0);
                mask.push_back(0);
                ++p;
                if (*p == '?') ++p;
            } else {
                auto hex = [](char c) -> int {
                    if (c >= '0' && c <= '9') return c - '0';
                    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
                    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
                    return -1;
                };
                const int hi = hex(*p++);
                const int lo = hex(*p++);
                if (hi < 0 || lo < 0) break;
                bytes.push_back(static_cast<uint8_t>((hi << 4) | lo));
                mask.push_back(0xff);
            }
        }
    }

    bool matches(const uint8_t* at) const {
        for (size_t i = 0; i < bytes.size(); ++i) {
            if (mask[i] && at[i] != bytes[i]) return false;
        }
        return true;
    }
};

} // namespace

void* PatternScanner::Find(const uint8_t* base, size_t size, const char* signature) {
    BytePattern pattern(signature);
    if (pattern.bytes.empty() || size < pattern.bytes.size()) {
        return nullptr;
    }
    const size_t limit = size - pattern.bytes.size();
    for (size_t i = 0; i <= limit; ++i) {
        if (pattern.matches(base + i)) {
            return const_cast<uint8_t*>(base + i);
        }
    }
    return nullptr;
}

void* PatternScanner::FindInModule(const char* module_name, const char* signature) {
    const ModuleInfo module = FindModule(module_name);
    if (!module.valid()) {
        return nullptr;
    }
    return Find(module.base, module.size, signature);
}

std::vector<void*> PatternScanner::FindAll(const uint8_t* base, size_t size, const char* signature) {
    std::vector<void*> out;
    BytePattern pattern(signature);
    if (pattern.bytes.empty() || size < pattern.bytes.size()) {
        return out;
    }
    const size_t limit = size - pattern.bytes.size();
    for (size_t i = 0; i <= limit; ++i) {
        if (pattern.matches(base + i)) {
            out.push_back(const_cast<uint8_t*>(base + i));
        }
    }
    return out;
}

bool PatternScanner::Verify(const void* address, const char* signature) {
    if (!address) return false;
    BytePattern pattern(signature);
    return !pattern.bytes.empty() && pattern.matches(static_cast<const uint8_t*>(address));
}

} // namespace nl
