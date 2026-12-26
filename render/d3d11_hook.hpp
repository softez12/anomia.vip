#pragma once
#include <cstdint>

namespace nl::render {

class D3D11Hook {
public:
    static D3D11Hook& Instance();
    bool Install();
    void Remove();
    bool installed() const { return installed_; }
    void* present_original() const { return present_original_; }
    void* resize_original() const { return resize_original_; }

private:
    static long long __stdcall PresentHook(void* swap_chain, unsigned int sync_interval, unsigned int flags);
    static long long __stdcall ResizeBuffersHook(void* swap_chain, unsigned int buffer_count,
                                                 unsigned int width, unsigned int height,
                                                 unsigned int new_format, unsigned int flags);
    bool installed_ = false;
    void* present_original_ = nullptr;
    void* resize_original_ = nullptr;
};

} // namespace nl::render
