#include "render/textures.hpp"
#include "core/log.hpp"

namespace nl::render {

Textures& Textures::Instance() {
    static Textures textures;
    return textures;
}

bool Textures::Init() {
    return true;
}

void Textures::Shutdown() {
    textures_.clear();
}

Texture* Textures::Load(const std::string& path) {
    auto it = textures_.find(path);
    if (it != textures_.end()) return &it->second;
    Texture texture;
    texture.path = path;
    auto [inserted, _] = textures_.emplace(path, texture);
    return &inserted->second;
}

Texture* Textures::LoadFromMemory(const void* data, size_t size, const char* name) {
    (void)data;
    (void)size;
    return Load(name ? name : "");
}

Texture* Textures::LoadSvg(const std::string& svg, int width, int height) {
    (void)svg;
    Texture texture;
    texture.width = width;
    texture.height = height;
    const std::string key = "svg:" + std::to_string(width) + "x" + std::to_string(height);
    auto [inserted, _] = textures_.emplace(key, texture);
    return &inserted->second;
}

Texture* Textures::Get(const std::string& name) {
    auto it = textures_.find(name);
    return it == textures_.end() ? nullptr : &it->second;
}

void Textures::Release(const std::string& name) {
    textures_.erase(name);
}

} // namespace nl::render
