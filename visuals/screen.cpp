#include "visuals/screen.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

Screen& Screen::Instance() {
    static Screen screen;
    return screen;
}

ScreenSettings Screen::Settings() const {
    ScreenSettings settings;
    auto& cfg = Config::Instance();
    settings.chromatic = cfg.GetBool(cfg::keys::kScreenChromatic, false);
    settings.chromatic_amount = cfg.GetFloat(cfg::keys::kScreenChromaticAmount, 0.f);
    settings.rain = cfg.GetBool(cfg::keys::kScreenRain, false);
    settings.rain_amount = cfg.GetFloat(cfg::keys::kScreenRainAmount, 0.f);
    settings.rain_blur = cfg.GetFloat(cfg::keys::kScreenRainBlur, 0.f);
    settings.rain_fog = cfg.GetFloat(cfg::keys::kScreenRainFog, 0.f);
    settings.rain_size = cfg.GetFloat(cfg::keys::kScreenRainSize, 1.f);
    settings.rain_speed = cfg.GetFloat(cfg::keys::kScreenRainSpeed, 1.f);
    settings.vignette = cfg.GetBool(cfg::keys::kScreenVignette, false);
    settings.vignette_amount = cfg.GetFloat(cfg::keys::kScreenVignetteAmount, 0.f);
    return settings;
}

void Screen::Run() {
    settings_ = Settings();
}

void Screen::Render() {
    if (!settings_.chromatic && !settings_.rain && !settings_.vignette) return;
}

} // namespace nl::features
