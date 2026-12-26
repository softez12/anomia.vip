#pragma once
#include "core/types.hpp"

namespace nl::features {

struct WeatherSettings {
    bool enabled = false;
    int type = 0;
    Color color{};
    float density = 1.f;
    float gravity = 1.f;
    float glow = 0.f;
    bool rain_mist = false;
    bool rain_ripples = false;
};

class Weather {
public:
    static Weather& Instance();
    void Run();
    WeatherSettings Settings() const;
    void Render();

private:
    WeatherSettings settings_;
};

} // namespace nl::features
