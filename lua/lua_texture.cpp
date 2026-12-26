#include "lua/lua_texture.hpp"
#include "core/log.hpp"

namespace nl::lua {

TextureApi& TextureApi::Instance() {
    static TextureApi api;
    return api;
}

void TextureApi::Register() {}
int TextureApi::Create(const std::string& path) { (void)path; return 0; }
int TextureApi::CreateFromMemory(const void* data, size_t size, const std::string& name) { (void)data; (void)size; (void)name; return 0; }
int TextureApi::CreateSvg(const std::string& svg, int width, int height) { (void)svg; (void)width; (void)height; return 0; }
void TextureApi::Destroy(int handle) { (void)handle; }

void TextureApi::SetAvatar(int handle, int size) {
    if (size < 1 || size > 512) {
        Log::Error("lua error", "user.avatar: size out of 1..512");
        return;
    }
    if (avatar_count_ >= 256) {
        Log::Error("lua error", "user.avatar: 256 textures per script at most");
        return;
    }
    ++avatar_count_;
    (void)handle;
}

} // namespace nl::lua
