#pragma once
#include "sdk/netvars_data.hpp"
#include <cstring>

namespace sdk::netvars {

// Runtime lookup helper over the schema field table (see sdk/schema.cpp).
inline bool IsKnown(const char* name) {
    if (!name) return false;
    for (unsigned i = 0; i < kCount; ++i) {
        if (std::strcmp(kNames[i], name) == 0) return true;
    }
    return false;
}

} // namespace sdk::netvars
