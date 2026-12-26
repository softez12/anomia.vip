#pragma once
#include "core/types.hpp"
#include <string>
#include <unordered_map>

namespace nl::render {

struct Texture {
    int width = 0;
    int height = 0;
    void* srv = nullptr;
    std::string path;
};

class Textures {
public:
    static Textures& Instance();
    bool Init();
    void Shutdown();
    Texture* Load(const std::string& path);
    Texture* LoadFromMemory(const void* data, size_t size, const char* name);
    Texture* LoadSvg(const std::string& svg, int width, int height);
    Texture* Get(const std::string& name);
    void Release(const std::string& name);

private:
    std::unordered_map<std::string, Texture> textures_;
};

} // namespace nl::render
