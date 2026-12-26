#include "visuals/skybox.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/log.hpp"

namespace nl::features {

Skybox& Skybox::Instance() {
    static Skybox skybox;
    return skybox;
}

SkySettings Skybox::Settings() const {
    SkySettings settings;
    auto& cfg = Config::Instance();
    settings.enabled = cfg.GetBool(cfg::keys::kSkyMode, false);
    settings.mode = cfg.GetInt(cfg::keys::kSkyMode, 0);
    settings.texture = cfg.GetString(cfg::keys::kSkyTexture, "");
    settings.shader = cfg.GetString(cfg::keys::kSkyShader, "");
    settings.sky_color = cfg.GetColor(cfg::keys::kSkySkyColor, Color{});
    settings.sun_color = cfg.GetColor(cfg::keys::kSkySunColor, Color{});
    settings.cloud_color = cfg.GetColor(cfg::keys::kSkyCloudColor, Color{});
    settings.brightness = cfg.GetFloat(cfg::keys::kSkyBrightness, 1.f);
    settings.exposure = cfg.GetFloat(cfg::keys::kSkyExposure, 1.f);
    settings.resolution = cfg.GetFloat(cfg::keys::kSkyResolution, 512.f);
    settings.update_rate = cfg.GetFloat(cfg::keys::kSkyUpdateRate, 1.f);
    settings.supersample = cfg.GetBool(cfg::keys::kSkySupersample, false);
    return settings;
}

void Skybox::Apply(const SkySettings& settings) {
    (void)settings;
    applied_ = true;
}

void Skybox::Reset() {
    applied_ = false;
    sky_entity_ = nullptr;
}

void Skybox::Run() {
    const SkySettings settings = Settings();
    if (!settings.enabled) {
        if (applied_) Reset();
        return;
    }
    Apply(settings);
}

void Skybox::OnFrameStage(int stage) {
    if (stage == 5) Run();
}

} // namespace nl::features
