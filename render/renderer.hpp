#pragma once
#include "core/types.hpp"
#include <cstdint>

namespace nl::render {

class Renderer {
public:
    static Renderer& Instance();
    bool Init(void* hwnd);
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    void Resize(int width, int height);
    bool ready() const { return ready_; }
    int width() const { return width_; }
    int height() const { return height_; }
    void* device() const { return device_; }
    void* context() const { return context_; }
    void* swap_chain() const { return swap_chain_; }

private:
    void* hwnd_ = nullptr;
    void* device_ = nullptr;
    void* context_ = nullptr;
    void* swap_chain_ = nullptr;
    void* rtv_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    bool ready_ = false;
};

} // namespace nl::render
