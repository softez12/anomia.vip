#pragma once
#include "core/types.hpp"
#include <string>
#include <vector>

namespace nl::features {

struct HitmarkerSettings {
    bool enabled = false;
    Color color{};
    Color kill_color{};
    float size = 10.f;
    float thickness = 2.f;
    float gap = 4.f;
    float duration = 0.5f;
    float rotation = 0.f;
    bool glow = false;
    float glow_strength = 0.f;
    float glow_size = 0.f;
    bool outline = false;
    Color outline_color{};
    float outline_size = 0.f;
    bool converge = false;
    float converge_time = 0.f;
    float drift = 0.f;
    int lines = 4;
    float fade_inner = 0.f;
    float fade_outer = 0.f;
};

struct HitSoundSettings {
    bool hit_enabled = false;
    int hit_sound = 0;
    float hit_volume = 1.f;
    bool kill_enabled = false;
    int kill_sound = 0;
    float kill_volume = 1.f;
};

struct KillEffectSettings {
    bool enabled = false;
    int type = 0;
    Color color{};
    int count = 1;
    float lifetime = 1.f;
    float speed = 1.f;
    float spread = 1.f;
    float strength = 1.f;
    bool glow = false;
};

struct HitEffectSettings {
    bool enabled = false;
    float duration = 0.5f;
    float strength = 1.f;
};

struct IndicatorsSettings {
    bool enabled = false;
    bool bomb_indicator = false;
    bool defuse_indicator = false;
    bool rescue_indicator = false;
    bool double_tap_hide_if_restricted = false;
    bool jump_bug_only_on_fail = false;
    Color color_normal{};
    Color color_success{};
    Color color_fail{};
    Color rescue_color{};
    float background_opacity = 1.f;
    float line_opacity = 1.f;
    float min_damage_display_value = 0.f;
    bool defuse_in_time = false;
    bool defuse_too_late = false;
    std::vector<std::string> items;
};

struct WatermarkSettings {
    bool enabled = false;
    int anchor = 0;
    int position = 0;
    int density = 0;
    bool brand = false;
    bool avatar = false;
    bool display_avatar = false;
    bool fps_statistics = false;
    bool fps_instability = false;
    bool ram_details = false;
    bool move_hud = false;
    bool prediction_units = false;
    float max_cpu_load = 0.f;
    float max_cpu_frequency = 0.f;
    Color color_warning{};
    Color color_critical{};
    std::vector<std::string> elements;
};

struct HotkeyListSettings {
    bool enabled = false;
    bool dynamic_header = false;
    bool right_aligned = false;
    int style = 0;
    float x = 0.f;
    float y = 0.f;
};

struct SpectatorsSettings {
    bool enabled = false;
    int side = 0;
};

struct BombTextSettings {
    bool enabled = false;
    std::string text;
    Color color{};
};

struct EventLogSettings {
    bool enabled = false;
    bool background = false;
    Color bg_color{};
    Color text_color{};
    Color shadow_color{};
    bool hide_icons = false;
    bool icons = false;
    bool reduce_motion = false;
    float line_opacity = 1.f;
    float scale = 1.f;
    float x = 0.f;
    float y = 0.f;
};

struct LogSettings {
    bool enabled = false;
    int output = 0;
    bool who = false;
};

struct MediaSettings {
    bool enabled = false;
    bool hide_idle = false;
    bool spin_cover = false;
    float x = 0.f;
    float y = 0.f;
};

class Hud {
public:
    static Hud& Instance();
    void Run();
    void Render();
    void OnEvent(const char* name, const void* payload);
    void OnHit(int damage, bool lethal);
    void OnKill();
    void OnDamageTaken(int damage, int attacker);

    HitmarkerSettings Hitmarker() const;
    HitSoundSettings HitSounds() const;
    KillEffectSettings KillEffect() const;
    HitEffectSettings HitEffect() const;
    IndicatorsSettings Indicators() const;
    WatermarkSettings Watermark() const;
    HotkeyListSettings HotkeyList() const;
    SpectatorsSettings Spectators() const;
    BombTextSettings BombText() const;
    EventLogSettings EventLog() const;
    LogSettings BuyLog() const;
    LogSettings HitLog() const;
    LogSettings HurtLog() const;
    MediaSettings Media() const;

private:
    struct HitEntry {
        int damage = 0;
        bool lethal = false;
        float time = 0.f;
    };
    std::vector<HitEntry> hits_;
    float last_hit_time_ = 0.f;
};

} // namespace nl::features
