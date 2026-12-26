#pragma once
#include <string>
#include <vector>

namespace nl::render {

struct FontFace {
    std::string name;
    std::string file;
    float size = 16.f;
    void* handle = nullptr;
};

class Fonts {
public:
    static Fonts& Instance();
    bool Init();
    void Shutdown();
    void* Get(const char* name);
    void* Load(const char* name, const char* file, float size);
    const std::vector<FontFace>& faces() const { return faces_; }

private:
    std::vector<FontFace> faces_;
};

} // namespace nl::render
