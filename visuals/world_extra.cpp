#include "visuals/world_extra.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include <algorithm>
#include <string>

namespace nl::features {

WorldExtra& WorldExtra::Instance() {
    static WorldExtra extra;
    return extra;
}

TracerSettings WorldExtra::Tracers() const {
    TracerSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kTracersEnabled, false);
    s.color = cfg.GetColor(cfg::keys::kTracersColor, Color{});
    s.duration = cfg.GetFloat(cfg::keys::kTracersDuration, 1.f);
    s.thickness = cfg.GetFloat(cfg::keys::kTracersThickness, 1.f);
    return s;
}

TrailSettings WorldExtra::Trail() const {
    TrailSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kTrailEnabled, false);
    s.color = cfg.GetColor(cfg::keys::kTrailColor, Color{});
    s.duration = cfg.GetFloat(cfg::keys::kTrailDuration, 1.f);
    s.thickness = cfg.GetFloat(cfg::keys::kTrailThickness, 1.f);
    return s;
}

ImpactsSettings WorldExtra::Impacts() const {
    ImpactsSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kImpactsEnabled, false);
    s.client = cfg.GetBool(cfg::keys::kImpactsClient, false);
    s.server = cfg.GetBool(cfg::keys::kImpactsServer, false);
    s.client_color = cfg.GetColor(cfg::keys::kImpactsClientColor, Color{});
    s.server_color = cfg.GetColor(cfg::keys::kImpactsServerColor, Color{});
    s.duration = cfg.GetFloat(cfg::keys::kImpactsDuration, 1.f);
    s.size = cfg.GetFloat(cfg::keys::kImpactsSize, 4.f);
    s.thickness = cfg.GetFloat(cfg::keys::kImpactsThickness, 1.f);
    s.filled = cfg.GetBool(cfg::keys::kImpactsFilled, false);
    return s;
}

RadiusSettings WorldExtra::InfernoRadius() const {
    RadiusSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kInfernoRadiusEnabled, false);
    s.color = cfg.GetColor(cfg::keys::kInfernoRadiusColor, Color{});
    s.outline_color = cfg.GetColor(cfg::keys::kInfernoRadiusOutlineColor, Color{});
    s.shadow_color = cfg.GetColor(cfg::keys::kInfernoRadiusShadowColor, Color{});
    s.outline = cfg.GetBool(cfg::keys::kInfernoRadiusOutline, false);
    s.shadow = cfg.GetBool(cfg::keys::kInfernoRadiusShadow, false);
    s.timer = cfg.GetBool(cfg::keys::kInfernoRadiusTimer, false);
    s.fade_time = cfg.GetFloat(cfg::keys::kInfernoRadiusFadeTime, 1.f);
    s.shadow_intensity = cfg.GetFloat(cfg::keys::kInfernoRadiusShadowIntensity, 1.f);
    s.style = cfg.GetInt(cfg::keys::kInfernoRadiusStyle, 0);
    return s;
}

RadiusSettings WorldExtra::SmokeRadius() const {
    RadiusSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kSmokeRadiusEnabled, false);
    s.color = cfg.GetColor(cfg::keys::kSmokeRadiusColor, Color{});
    s.outline_color = cfg.GetColor(cfg::keys::kSmokeRadiusOutlineColor, Color{});
    s.shadow_color = cfg.GetColor(cfg::keys::kSmokeRadiusShadowColor, Color{});
    s.outline = cfg.GetBool(cfg::keys::kSmokeRadiusOutline, false);
    s.shadow = cfg.GetBool(cfg::keys::kSmokeRadiusShadow, false);
    s.timer = cfg.GetBool(cfg::keys::kSmokeRadiusTimer, false);
    s.fade_time = cfg.GetFloat(cfg::keys::kSmokeRadiusFadeTime, 1.f);
    s.shadow_intensity = cfg.GetFloat(cfg::keys::kSmokeRadiusShadowIntensity, 1.f);
    s.style = cfg.GetInt(cfg::keys::kSmokeRadiusStyle, 0);
    return s;
}

GrenadeEspSettings WorldExtra::GrenadeEsp() const {
    GrenadeEspSettings s;
    auto& cfg = Config::Instance();
    s.in_air = cfg.GetBool(cfg::keys::kGrenadeEspInAir, false);
    s.landing = cfg.GetBool(cfg::keys::kGrenadeEspLanding, false);
    return s;
}

AutopeekSettings WorldExtra::Autopeek() const {
    AutopeekSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kAutopeekEnabled, false);
    s.allow_movement = cfg.GetBool(cfg::keys::kAutopeekAllowMovement, false);
    s.jump_on_retreat = cfg.GetBool(cfg::keys::kAutopeekJumpOnRetreat, false);
    s.marker = cfg.GetBool(cfg::keys::kAutopeekMarker, false);
    s.color = cfg.GetColor(cfg::keys::kAutopeekColor, Color{});
    s.nl_color = cfg.GetColor(cfg::keys::kAutopeekNlColor, Color{});
    s.retrack_color = cfg.GetColor(cfg::keys::kAutopeekRetrackColor, Color{});
    s.height = cfg.GetFloat(cfg::keys::kAutopeekHeight, 0.f);
    s.max_distance = cfg.GetFloat(cfg::keys::kAutopeekMaxDistance, 0.f);
    s.retreat_mode = cfg.GetInt(cfg::keys::kAutopeekRetreatMode, 0);
    return s;
}

PenCrosshairSettings WorldExtra::PenCrosshair() const {
    PenCrosshairSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kPenCrosshairEnabled, false);
    s.blocked_outline = cfg.GetBool(cfg::keys::kPenCrosshairBlockedOutline, false);
    s.can_outline = cfg.GetBool(cfg::keys::kPenCrosshairCanOutline, false);
    s.glow = cfg.GetBool(cfg::keys::kPenCrosshairGlow, false);
    s.glow_strength = cfg.GetFloat(cfg::keys::kPenCrosshairGlowStrength, 0.f);
    s.mode = cfg.GetInt(cfg::keys::kPenCrosshairMode, 0);
    s.size = cfg.GetFloat(cfg::keys::kPenCrosshairSize, 4.f);
    return s;
}

SpreadCircleSettings WorldExtra::SpreadCircle() const {
    SpreadCircleSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kSpreadCircleEnabled, false);
    s.glow = cfg.GetBool(cfg::keys::kSpreadCircleGlow, false);
    s.gradient = cfg.GetBool(cfg::keys::kSpreadCircleGradient, false);
    s.color = cfg.GetColor(cfg::keys::kSpreadCircleColor, Color{});
    s.glow_strength = cfg.GetFloat(cfg::keys::kSpreadCircleGlowStrength, 0.f);
    s.gradient_alpha = cfg.GetFloat(cfg::keys::kSpreadCircleGradientAlpha, 1.f);
    s.smoothing = cfg.GetFloat(cfg::keys::kSpreadCircleSmoothing, 1.f);
    s.thickness = cfg.GetFloat(cfg::keys::kSpreadCircleThickness, 1.f);
    return s;
}

ScopeSettings WorldExtra::Scope() const {
    ScopeSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kScopeEnabled, false);
    s.glow = cfg.GetBool(cfg::keys::kScopeGlow, false);
    s.gap = cfg.GetFloat(cfg::keys::kScopeGap, 0.f);
    s.glow_strength = cfg.GetFloat(cfg::keys::kScopeGlowStrength, 0.f);
    s.inner = cfg.GetFloat(cfg::keys::kScopeInner, 0.f);
    s.length = cfg.GetFloat(cfg::keys::kScopeLength, 0.f);
    s.outer = cfg.GetFloat(cfg::keys::kScopeOuter, 0.f);
    s.speed = cfg.GetFloat(cfg::keys::kScopeSpeed, 1.f);
    s.spread_scale = cfg.GetFloat(cfg::keys::kScopeSpreadScale, 1.f);
    s.thickness = cfg.GetFloat(cfg::keys::kScopeThickness, 1.f);
    return s;
}

FovSettings WorldExtra::Fov() const {
    FovSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kFovEnabled, false);
    s.sensitivity_fix = cfg.GetBool(cfg::keys::kFovSensitivityFix, false);
    s.value = cfg.GetFloat(cfg::keys::kFovValue, 90.f);
    s.zoom_first = cfg.GetFloat(cfg::keys::kFovZoomFirst, 0.f);
    s.zoom_second = cfg.GetFloat(cfg::keys::kFovZoomSecond, 0.f);
    return s;
}

ViewmodelSettings WorldExtra::Viewmodel() const {
    ViewmodelSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kViewmodelEnabled, false);
    s.fov = cfg.GetFloat(cfg::keys::kViewmodelFov, 68.f);
    s.offset_x = cfg.GetFloat(cfg::keys::kViewmodelOffsetX, 0.f);
    s.offset_y = cfg.GetFloat(cfg::keys::kViewmodelOffsetY, 0.f);
    s.offset_z = cfg.GetFloat(cfg::keys::kViewmodelOffsetZ, 0.f);
    s.pitch = cfg.GetFloat(cfg::keys::kViewmodelPitch, 0.f);
    s.roll = cfg.GetFloat(cfg::keys::kViewmodelRoll, 0.f);
    s.yaw = cfg.GetFloat(cfg::keys::kViewmodelYaw, 0.f);
    return s;
}

ThirdPersonSettings WorldExtra::ThirdPerson() const {
    ThirdPersonSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kThirdPersonEnabled, false);
    s.distance = cfg.GetFloat(cfg::keys::kThirdPersonDistance, 120.f);
    s.key = cfg.GetInt(cfg::keys::kThirdPersonKey, 0);
    return s;
}

void WorldExtra::OnEvent(const char* name, const void* payload) {
    if (!name) return;
    if (std::string(name) == "bullet_impact" && payload) {
        Tracer tracer;
        tracer.time = Globals::Frame().curtime;
        tracer.client = true;
        tracers_.push_back(tracer);
    }
}

void WorldExtra::Run() {
    const float now = Globals::Frame().curtime;
    tracers_.erase(std::remove_if(tracers_.begin(), tracers_.end(), [now](const Tracer& t) {
        return now - t.time > 2.f;
    }), tracers_.end());
}

void WorldExtra::Render() {
    if (tracers_.empty()) return;
}

} // namespace nl::features
