#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::features {

struct SkySettings {
    bool enabled = false;
    int mode = 0;
    std::string texture;
    std::string shader;
    Color sky_color{};
    Color sun_color{};
    Color cloud_color{};
    float brightness = 1.f;
    float exposure = 1.f;
    float resolution = 512.f;
    float update_rate = 1.f;
    bool supersample = false;
};

class Skybox {
public:
    static Skybox& Instance();
    void Run();
    void OnFrameStage(int stage);
    SkySettings Settings() const;
    void Apply(const SkySettings& settings);
    void Reset();

private:
    void* sky_entity_ = nullptr;
    bool applied_ = false;
};

} // namespace nl::features
