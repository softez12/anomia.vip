#pragma once
#include <string>

namespace nl::lua {

class Ffi {
public:
    static Ffi& Instance();
    void Register();
    bool LoadCompatShim();
    const std::string& shim_source() const { return shim_source_; }
    void SetShimSource(const std::string& source) { shim_source_ = source; }

private:
    std::string shim_source_;
};

} // namespace nl::lua
