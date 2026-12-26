#include "render/shaders.hpp"
#include "core/log.hpp"
#include <d3dcompiler.h>

namespace nl::render {

Shaders& Shaders::Instance() {
    static Shaders shaders;
    return shaders;
}

bool Shaders::Init() {
    // Shader names observed in the binary: vs_5_0/vs_main, ps_5_0/ps_main,
    // neverwin_nl_tracer, bloom, blur, glow, chromatic, rain, vignette, skybox.
    return true;
}

void Shaders::Shutdown() {
    programs_.clear();
}

bool Shaders::Compile(const std::string& name, const std::string& hlsl, const char* entry, const char* profile) {
    ShaderProgram program;
    program.name = name;
    if (profile && std::string(profile).rfind("vs_", 0) == 0) {
        program.vertex_source = hlsl;
    } else {
        program.pixel_source = hlsl;
    }
    (void)entry;
    programs_[name] = program;
    return true;
}

ShaderProgram* Shaders::Get(const std::string& name) {
    auto it = programs_.find(name);
    return it == programs_.end() ? nullptr : &it->second;
}

} // namespace nl::render
