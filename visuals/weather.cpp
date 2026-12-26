#include "visuals/weather.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

Weather& Weather::Instance() {
    static Weather weather;
    return weather;
}

WeatherSettings Weather::Settings() const {
    WeatherSettings settings;
    auto& cfg = Config::Instance();
    settings.enabled = cfg.GetBool(cfg::keys::kWeatherEnabled, false);
    settings.type = cfg.GetInt(cfg::keys::kWeatherType, 0);
    settings.color = cfg.GetColor(cfg::keys::kWeatherColor, Color{});
    settings.density = cfg.GetFloat(cfg::keys::kWeatherDensity, 1.f);
    settings.gravity = cfg.GetFloat(cfg::keys::kWeatherGravity, 1.f);
    settings.glow = cfg.GetFloat(cfg::keys::kWeatherGlow, 0.f);
    settings.rain_mist = cfg.GetBool(cfg::keys::kWeatherRainMist, false);
    settings.rain_ripples = cfg.GetBool(cfg::keys::kWeatherRainRipples, false);
    return settings;
}

void Weather::Run() {
    settings_ = Settings();
}

void Weather::Render() {
    if (!settings_.enabled) return;
}

} // namespace nl::features
