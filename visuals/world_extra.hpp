#pragma once
#include "core/types.hpp"
#include <vector>

namespace nl::features {

struct TracerSettings {
    bool enabled = false;
    Color color{};
    float duration = 1.f;
    float thickness = 1.f;
};

struct TrailSettings {
    bool enabled = false;
    Color color{};
    float duration = 1.f;
    float thickness = 1.f;
};

struct ImpactsSettings {
    bool enabled = false;
    bool client = false;
    bool server = false;
    Color client_color{};
    Color server_color{};
    float duration = 1.f;
    float size = 4.f;
    float thickness = 1.f;
    bool filled = false;
};

struct RadiusSettings {
    bool enabled = false;
    Color color{};
    Color outline_color{};
    Color shadow_color{};
    bool outline = false;
    bool shadow = false;
    bool timer = false;
    float fade_time = 1.f;
    float shadow_intensity = 1.f;
    int style = 0;
};

struct GrenadeEspSettings {
    bool in_air = false;
    bool landing = false;
};

struct AutopeekSettings {
    bool enabled = false;
    bool allow_movement = false;
    bool jump_on_retreat = false;
    bool marker = false;
    Color color{};
    Color nl_color{};
    Color retrack_color{};
    float height = 0.f;
    float max_distance = 0.f;
    int retreat_mode = 0;
};

struct PenCrosshairSettings {
    bool enabled = false;
    bool blocked_outline = false;
    bool can_outline = false;
    bool glow = false;
    float glow_strength = 0.f;
    int mode = 0;
    float size = 4.f;
};

struct SpreadCircleSettings {
    bool enabled = false;
    bool glow = false;
    bool gradient = false;
    Color color{};
    float glow_strength = 0.f;
    float gradient_alpha = 1.f;
    float smoothing = 1.f;
    float thickness = 1.f;
};

struct ScopeSettings {
    bool enabled = false;
    bool glow = false;
    float gap = 0.f;
    float glow_strength = 0.f;
    float inner = 0.f;
    float length = 0.f;
    float outer = 0.f;
    float speed = 1.f;
    float spread_scale = 1.f;
    float thickness = 1.f;
};

struct FovSettings {
    bool enabled = false;
    bool sensitivity_fix = false;
    float value = 90.f;
    float zoom_first = 0.f;
    float zoom_second = 0.f;
};

struct ViewmodelSettings {
    bool enabled = false;
    float fov = 68.f;
    float offset_x = 0.f;
    float offset_y = 0.f;
    float offset_z = 0.f;
    float pitch = 0.f;
    float roll = 0.f;
    float yaw = 0.f;
};

struct ThirdPersonSettings {
    bool enabled = false;
    float distance = 120.f;
    int key = 0;
};

class WorldExtra {
public:
    static WorldExtra& Instance();
    void Run();
    void Render();
    void OnEvent(const char* name, const void* payload);

    TracerSettings Tracers() const;
    TrailSettings Trail() const;
    ImpactsSettings Impacts() const;
    RadiusSettings InfernoRadius() const;
    RadiusSettings SmokeRadius() const;
    GrenadeEspSettings GrenadeEsp() const;
    AutopeekSettings Autopeek() const;
    PenCrosshairSettings PenCrosshair() const;
    SpreadCircleSettings SpreadCircle() const;
    ScopeSettings Scope() const;
    FovSettings Fov() const;
    ViewmodelSettings Viewmodel() const;
    ThirdPersonSettings ThirdPerson() const;

private:
    struct Tracer {
        Vec3 from{};
        Vec3 to{};
        float time = 0.f;
        bool client = false;
    };
    std::vector<Tracer> tracers_;
};

} // namespace nl::features
