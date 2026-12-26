#pragma once
#include <string>
#include <unordered_map>

namespace nl::render {

struct ShaderProgram {
    std::string name;
    std::string vertex_source;
    std::string pixel_source;
    void* vertex_shader = nullptr;
    void* pixel_shader = nullptr;
};

class Shaders {
public:
    static Shaders& Instance();
    bool Init();
    void Shutdown();
    bool Compile(const std::string& name, const std::string& hlsl, const char* entry, const char* profile);
    ShaderProgram* Get(const std::string& name);
    const std::unordered_map<std::string, ShaderProgram>& programs() const { return programs_; }

private:
    std::unordered_map<std::string, ShaderProgram> programs_;
};

} // namespace nl::render
