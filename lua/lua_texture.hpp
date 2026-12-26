#pragma once
#include <string>

namespace nl::lua {

class TextureApi {
public:
    static TextureApi& Instance();
    void Register();
    int Create(const std::string& path);
    int CreateFromMemory(const void* data, size_t size, const std::string& name);
    int CreateSvg(const std::string& svg, int width, int height);
    void Destroy(int handle);
    void SetAvatar(int handle, int size);
    int avatar_count() const { return avatar_count_; }

private:
    int avatar_count_ = 0;
};

} // namespace nl::lua
