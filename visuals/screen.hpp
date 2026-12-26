#pragma once
#include "core/types.hpp"

namespace nl::features {

struct ScreenSettings {
    bool chromatic = false;
    float chromatic_amount = 0.f;
    bool rain = false;
    float rain_amount = 0.f;
    float rain_blur = 0.f;
    float rain_fog = 0.f;
    float rain_size = 1.f;
    float rain_speed = 1.f;
    bool vignette = false;
    float vignette_amount = 0.f;
};

class Screen {
public:
    static Screen& Instance();
    void Run();
    ScreenSettings Settings() const;
    void Render();

private:
    ScreenSettings settings_;
};

} // namespace nl::features
