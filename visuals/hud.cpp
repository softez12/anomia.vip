#include "visuals/hud.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "render/draw.hpp"
#include "menu/binds.hpp"
#include "imgui.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace nl::features {

Hud& Hud::Instance() {
    static Hud hud;
    return hud;
}

HitmarkerSettings Hud::Hitmarker() const {
    HitmarkerSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kHitmarkerEnabled, false);
    s.color = cfg.GetColor(cfg::keys::kHitmarkerColor, Color{});
    s.kill_color = cfg.GetColor(cfg::keys::kHitmarkerKillColor, Color{});
    s.size = cfg.GetFloat(cfg::keys::kHitmarkerSize, 10.f);
    s.thickness = cfg.GetFloat(cfg::keys::kHitmarkerThickness, 2.f);
    s.gap = cfg.GetFloat(cfg::keys::kHitmarkerGap, 4.f);
    s.duration = cfg.GetFloat(cfg::keys::kHitmarkerDuration, 0.5f);
    s.rotation = cfg.GetFloat(cfg::keys::kHitmarkerRotation, 0.f);
    s.glow = cfg.GetBool(cfg::keys::kHitmarkerGlow, false);
    s.glow_strength = cfg.GetFloat(cfg::keys::kHitmarkerGlowStrength, 0.f);
    s.glow_size = cfg.GetFloat(cfg::keys::kHitmarkerGlowSize, 0.f);
    s.outline = cfg.GetBool(cfg::keys::kHitmarkerOutline, false);
    s.outline_color = cfg.GetColor(cfg::keys::kHitmarkerOutlineColor, Color{});
    s.outline_size = cfg.GetFloat(cfg::keys::kHitmarkerOutlineSize, 0.f);
    s.converge = cfg.GetBool(cfg::keys::kHitmarkerConverge, false);
    s.converge_time = cfg.GetFloat(cfg::keys::kHitmarkerConvergeTime, 0.f);
    s.drift = cfg.GetFloat(cfg::keys::kHitmarkerDrift, 0.f);
    s.lines = cfg.GetInt(cfg::keys::kHitmarkerLines, 4);
    s.fade_inner = cfg.GetFloat(cfg::keys::kHitmarkerFadeInner, 0.f);
    s.fade_outer = cfg.GetFloat(cfg::keys::kHitmarkerFadeOuter, 0.f);
    return s;
}

HitSoundSettings Hud::HitSounds() const {
    HitSoundSettings s;
    auto& cfg = Config::Instance();
    s.hit_enabled = cfg.GetBool(cfg::keys::kHitsoundsHitEnabled, false);
    s.hit_sound = cfg.GetInt(cfg::keys::kHitsoundsHitSound, 0);
    s.hit_volume = cfg.GetFloat(cfg::keys::kHitsoundsHitVolume, 1.f);
    s.kill_enabled = cfg.GetBool(cfg::keys::kHitsoundsKillEnabled, false);
    s.kill_sound = cfg.GetInt(cfg::keys::kHitsoundsKillSound, 0);
    s.kill_volume = cfg.GetFloat(cfg::keys::kHitsoundsKillVolume, 1.f);
    return s;
}

KillEffectSettings Hud::KillEffect() const {
    KillEffectSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kKillEffectEnabled, false);
    s.type = cfg.GetInt(cfg::keys::kKillEffectType, 0);
    s.color = cfg.GetColor(cfg::keys::kKillEffectColor, Color{});
    s.count = cfg.GetInt(cfg::keys::kKillEffectCount, 1);
    s.lifetime = cfg.GetFloat(cfg::keys::kKillEffectLifetime, 1.f);
    s.speed = cfg.GetFloat(cfg::keys::kKillEffectSpeed, 1.f);
    s.spread = cfg.GetFloat(cfg::keys::kKillEffectSpread, 1.f);
    s.strength = cfg.GetFloat(cfg::keys::kKillEffectStrength, 1.f);
    s.glow = cfg.GetBool(cfg::keys::kKillEffectGlow, false);
    return s;
}

HitEffectSettings Hud::HitEffect() const {
    HitEffectSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kHitEffectEnabled, false);
    s.duration = cfg.GetFloat(cfg::keys::kHitEffectDuration, 0.5f);
    s.strength = cfg.GetFloat(cfg::keys::kHitEffectStrength, 1.f);
    return s;
}

IndicatorsSettings Hud::Indicators() const {
    IndicatorsSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kIndicatorsEnabled, false);
    s.bomb_indicator = cfg.GetBool(cfg::keys::kIndicatorsBombIndicator, false);
    s.defuse_indicator = cfg.GetBool(cfg::keys::kIndicatorsDefuseIndicator, false);
    s.rescue_indicator = cfg.GetBool(cfg::keys::kIndicatorsRescueIndicator, false);
    s.double_tap_hide_if_restricted = cfg.GetBool(cfg::keys::kIndicatorsDoubleTapHideIfRestricted, false);
    s.jump_bug_only_on_fail = cfg.GetBool(cfg::keys::kIndicatorsJumpBugOnlyOnFail, false);
    s.color_normal = cfg.GetColor(cfg::keys::kIndicatorsColorNormal, Color{});
    s.color_success = cfg.GetColor(cfg::keys::kIndicatorsColorSuccess, Color{});
    s.color_fail = cfg.GetColor(cfg::keys::kIndicatorsColorFail, Color{});
    s.rescue_color = cfg.GetColor(cfg::keys::kIndicatorsRescueColor, Color{});
    s.background_opacity = cfg.GetFloat(cfg::keys::kIndicatorsBackgroundOpacity, 1.f);
    s.line_opacity = cfg.GetFloat(cfg::keys::kIndicatorsLineOpacity, 1.f);
    s.min_damage_display_value = cfg.GetFloat(cfg::keys::kIndicatorsMinDamageDisplayValue, 0.f);
    s.defuse_in_time = cfg.GetBool(cfg::keys::kIndicatorsDefuseInTime, false);
    s.defuse_too_late = cfg.GetBool(cfg::keys::kIndicatorsDefuseTooLate, false);
    return s;
}

WatermarkSettings Hud::Watermark() const {
    WatermarkSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kWatermarkEnabled, false);
    s.anchor = cfg.GetInt(cfg::keys::kWatermarkAnchor, 0);
    s.position = cfg.GetInt(cfg::keys::kWatermarkPosition, 0);
    s.density = cfg.GetInt(cfg::keys::kWatermarkDensity, 0);
    s.brand = cfg.GetBool(cfg::keys::kWatermarkBrand, false);
    s.avatar = cfg.GetBool(cfg::keys::kWatermarkAvatar, false);
    s.display_avatar = cfg.GetBool(cfg::keys::kWatermarkDisplayAvatar, false);
    s.fps_statistics = cfg.GetBool(cfg::keys::kWatermarkFpsStatistics, false);
    s.fps_instability = cfg.GetBool(cfg::keys::kWatermarkFpsInstability, false);
    s.ram_details = cfg.GetBool(cfg::keys::kWatermarkRamDetails, false);
    s.move_hud = cfg.GetBool(cfg::keys::kWatermarkMoveHud, false);
    s.prediction_units = cfg.GetBool(cfg::keys::kWatermarkPredictionUnits, false);
    s.max_cpu_load = cfg.GetFloat(cfg::keys::kWatermarkMaxCpuLoad, 0.f);
    s.max_cpu_frequency = cfg.GetFloat(cfg::keys::kWatermarkMaxCpuFrequency, 0.f);
    s.color_warning = cfg.GetColor(cfg::keys::kWatermarkColorWarning, Color{});
    s.color_critical = cfg.GetColor(cfg::keys::kWatermarkColorCritical, Color{});
    return s;
}

HotkeyListSettings Hud::HotkeyList() const {
    HotkeyListSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kHotkeyListEnabled, true); // shown by default like NL
    s.dynamic_header = cfg.GetBool(cfg::keys::kHotkeyListDynamicHeader, false);
    s.right_aligned = cfg.GetBool(cfg::keys::kHotkeyListRightAligned, false);
    s.style = cfg.GetInt(cfg::keys::kHotkeyListStyle, 0);
    s.x = cfg.GetFloat(cfg::keys::kHotkeyListX, 0.f);
    s.y = cfg.GetFloat(cfg::keys::kHotkeyListY, 0.f);
    return s;
}

SpectatorsSettings Hud::Spectators() const {
    SpectatorsSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kSpectatorsEnabled, false);
    s.side = cfg.GetInt(cfg::keys::kSpectatorsSide, 0);
    return s;
}

BombTextSettings Hud::BombText() const {
    BombTextSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kBombTextEnabled, false);
    s.text = cfg.GetString(cfg::keys::kBombTextText, "");
    s.color = cfg.GetColor(cfg::keys::kBombTextColor, Color{});
    return s;
}

EventLogSettings Hud::EventLog() const {
    EventLogSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kMiscEventLog, false);
    s.background = cfg.GetBool(cfg::keys::kMiscEventLogBackground, false);
    s.bg_color = cfg.GetColor(cfg::keys::kMiscEventLogBgColor, Color{});
    s.text_color = cfg.GetColor(cfg::keys::kMiscEventLogTextColor, Color{});
    s.shadow_color = cfg.GetColor(cfg::keys::kMiscEventLogShadowColor, Color{});
    s.hide_icons = cfg.GetBool(cfg::keys::kMiscEventLogHideIcons, false);
    s.icons = cfg.GetBool(cfg::keys::kMiscEventLogIcons, false);
    s.reduce_motion = cfg.GetBool(cfg::keys::kMiscEventLogReduceMotion, false);
    s.line_opacity = cfg.GetFloat(cfg::keys::kMiscEventLogLineOpacity, 1.f);
    s.scale = cfg.GetFloat(cfg::keys::kMiscEventLogScale, 1.f);
    s.x = cfg.GetFloat(cfg::keys::kMiscEventLogX, 0.f);
    s.y = cfg.GetFloat(cfg::keys::kMiscEventLogY, 0.f);
    return s;
}

LogSettings Hud::BuyLog() const {
    LogSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kMiscBuyLog, false);
    s.output = cfg.GetInt(cfg::keys::kMiscBuyLogOutput, 0);
    s.who = cfg.GetBool(cfg::keys::kMiscBuyLogWho, false);
    return s;
}

LogSettings Hud::HitLog() const {
    LogSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kMiscHitLog, false);
    s.output = cfg.GetInt(cfg::keys::kMiscHitLogOutput, 0);
    return s;
}

LogSettings Hud::HurtLog() const {
    LogSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kMiscHurtLog, false);
    s.output = cfg.GetInt(cfg::keys::kMiscHurtLogOutput, 0);
    return s;
}

MediaSettings Hud::Media() const {
    MediaSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kMediaEnabled, false);
    s.hide_idle = cfg.GetBool(cfg::keys::kMediaHideIdle, false);
    s.spin_cover = cfg.GetBool(cfg::keys::kMediaSpinCover, false);
    s.x = cfg.GetFloat(cfg::keys::kMediaX, 0.f);
    s.y = cfg.GetFloat(cfg::keys::kMediaY, 0.f);
    return s;
}

void Hud::OnHit(int damage, bool lethal) {
    hits_.push_back({damage, lethal, Globals::Frame().curtime});
    last_hit_time_ = Globals::Frame().curtime;
}

void Hud::OnKill() {
    OnHit(0, true);
}

void Hud::OnDamageTaken(int damage, int attacker) {
    (void)damage;
    (void)attacker;
}

void Hud::OnEvent(const char* name, const void* payload) {
    (void)name;
    (void)payload;
}

void Hud::Run() {
    const float now = Globals::Frame().curtime;
    hits_.erase(std::remove_if(hits_.begin(), hits_.end(), [now](const HitEntry& e) {
        return now - e.time > 2.f;
    }), hits_.end());
}

void Hud::Render() {
    auto& draw = render::Draw::Instance();
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    const Vec2 center{display.x * 0.5f, display.y * 0.5f};
    const float now = Globals::Frame().curtime;

    // Crosshair hitmarkers.
    const HitmarkerSettings hm = Hitmarker();
    if (hm.enabled && !hits_.empty()) {
        const HitEntry& last = hits_.back();
        const float age = now - last.time;
        const float dur = hm.duration > 0.f ? hm.duration : 0.5f;
        if (age >= 0.f && age < dur) {
            const float fade = 1.f - age / dur;
            Color col = last.lethal ? hm.kill_color : hm.color;
            if (col.a == 0) col = Color{255, 255, 255, static_cast<uint8_t>(255 * fade)};
            col.a = static_cast<uint8_t>(col.a * fade);
            const float gap = hm.gap > 0.f ? hm.gap : 4.f;
            const float len = hm.size > 0.f ? hm.size : 10.f;
            const float th = hm.thickness > 0.f ? hm.thickness : 2.f;
            const float rot = hm.rotation * 0.01745329252f;
            const float cs = std::cos(rot);
            const float sn = std::sin(rot);
            const int lines = hm.lines > 0 ? hm.lines : 4;
            static constexpr float kDirs[8][2] = {{1, -1}, {-1, -1}, {1, 1}, {-1, 1},
                                                  {0, -1}, {0, 1}, {-1, 0}, {1, 0}};
            for (int i = 0; i < lines && i < 8; ++i) {
                const float dx = kDirs[i][0];
                const float dy = kDirs[i][1];
                const Vec2 a{center.x + (dx * gap) * cs - (dy * gap) * sn,
                             center.y + (dx * gap) * sn + (dy * gap) * cs};
                const Vec2 b{center.x + (dx * (gap + len)) * cs - (dy * (gap + len)) * sn,
                             center.y + (dx * (gap + len)) * sn + (dy * (gap + len)) * cs};
                draw.Line(a, b, col, th);
            }
        }
    }

    // Hit log / damage numbers near the crosshair.
    if (!hits_.empty()) {
        float y = center.y + 40.f;
        for (auto it = hits_.rbegin(); it != hits_.rend() && y < center.y + 140.f; ++it) {
            if (it->damage <= 0) continue;
            char buf[32];
            std::snprintf(buf, sizeof(buf), "-%d", it->damage);
            const Vec2 ts = draw.MeasureText(buf);
            const Color col = it->lethal ? Color{255, 80, 80, 255} : Color{255, 255, 255, 255};
            draw.TextShadow({center.x - ts.x * 0.5f, y}, col, buf);
            y += ts.y + 2.f;
        }
    }

    // Watermark (top-left).
    const WatermarkSettings wm = Watermark();
    if (wm.enabled) {
        const float fps = ImGui::GetIO().Framerate;
        char buf[96];
        std::snprintf(buf, sizeof(buf), "anomia.vip | %.0f fps", fps);
        Color col = wm.color_warning;
        if (col.a == 0 && col.r == 0 && col.g == 0 && col.b == 0) col = Color{126, 211, 33, 255};
        const Vec2 ts = draw.MeasureText(buf);
        draw.RectFilled({8.f, 8.f}, {8.f + ts.x + 16.f, 8.f + ts.y + 8.f}, Color{12, 12, 16, 200});
        draw.TextShadow({16.f, 12.f}, col, buf);
    }

    // Indicators: speed / velocity under the crosshair.
    const IndicatorsSettings ind = Indicators();
    if (ind.enabled) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "%.0f u/s", Globals::Frame().velocity);
        const Vec2 ts = draw.MeasureText(buf);
        Color col = ind.color_normal;
        if (col.a == 0 && col.r == 0 && col.g == 0 && col.b == 0) col = Color{255, 255, 255, 255};
        draw.TextShadow({center.x - ts.x * 0.5f, center.y + 24.f}, col, buf);
    }

    // Hotkey list (top-right): every assigned bind, NL-style rows.
    const HotkeyListSettings hl = HotkeyList();
    if (hl.enabled) {
        auto& cfg = Config::Instance();
        struct Row {
            std::string tag;   // short label (DT/HC/MD/JB/DUCK) - shown as the row name
            std::string icon;  // single letter drawn in the chip
            std::string name;  // fallback full name for unmapped binds
            std::string value;
            bool on = false;
        };
        std::vector<Row> rows;
        for (const auto& bind : menu::Binds::Instance().binds()) {
            if (bind.keycode <= 0 && bind.mode != 2) continue;
            Row row;
            const std::string& k = bind.key;
            auto humanize = [](const std::string& key) {
                std::string out = key.substr(key.find_last_of('.') + 1);
                for (char& c : out) {
                    if (c == '_') c = ' ';
                    else if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
                }
                return out;
            };
            if (k == cfg::keys::kRagebotDoubleTap) {
                row.tag = "DT"; row.icon = "D"; row.name = "DT";
            } else if (k == cfg::keys::kRagebotHitchanceOverride) {
                row.tag = "HC"; row.icon = "H"; row.name = "HC";
                char b[16]; std::snprintf(b, sizeof(b), "%.0f", cfg.GetFloat(cfg::keys::kRagebotHitchanceOverrideValue, 0.f));
                row.value = b;
            } else if (k == cfg::keys::kRagebotMinDamageOverride) {
                row.tag = "MD"; row.icon = "M"; row.name = "MD";
                char b[16]; std::snprintf(b, sizeof(b), "%.0f", cfg.GetFloat(cfg::keys::kRagebotMinDamageOverrideValue, 0.f));
                row.value = b;
            } else if (k == cfg::keys::kRagebotDuckPeekAssist) {
                row.tag = "DUCK"; row.icon = "D"; row.name = "DUCK";
            } else if (k == cfg::keys::kMovementJumpbug) {
                row.tag = "JB"; row.icon = "J"; row.name = "JB";
            } else if (k == cfg::keys::kAntiaimHideShots) {
                row.tag = "HS"; row.icon = "H"; row.name = "HS";
            } else if (k == cfg::keys::kRagebotEnabled) {
                row.tag = "RAGE"; row.icon = "R"; row.name = "RAGE";
            } else if (k == cfg::keys::kMovementBunnyhop) {
                row.tag = "BH"; row.icon = "B"; row.name = "BH";
            } else {
                row.tag = "*";
                row.name = humanize(k);
                row.icon = row.name.empty() ? "*" : std::string(1, row.name[0]);
            }
            row.on = bind.active && cfg.GetBoolRaw(k, false);
            if (row.value.empty()) row.value = row.on ? ">" : "o";
            rows.push_back(row);
        }

        if (!rows.empty()) {
            ImDrawList* dl = ImGui::GetForegroundDrawList();
            const ImVec2 disp = ImGui::GetIO().DisplaySize;
            const float w = 184.f;
            const float h = 28.f;
            const float gap = 6.f;
            float x = disp.x - w - 12.f;
            float y = 12.f;
            if (hl.x > 0.f) x = hl.x;
            if (hl.y > 0.f) y = hl.y;
            const ImU32 bg_on = IM_COL32(24, 26, 30, 225);
            const ImU32 bg_off = IM_COL32(18, 18, 20, 200);
            const ImU32 accent = IM_COL32(126, 211, 33, 255);
            const ImU32 dim = IM_COL32(140, 140, 148, 255);
            for (const Row& row : rows) {
                const ImVec2 mn(x, y);
                const ImVec2 mx(x + w, y + h);
                dl->AddRectFilled(mn, mx, row.on ? bg_on : bg_off, 6.f);
                dl->AddRect(mn, mx, IM_COL32(255, 255, 255, row.on ? 28 : 14), 6.f);
                // Icon chip: small colored square with a single letter.
                const ImVec2 chip_mn(x + 5.f, y + 4.f);
                const ImVec2 chip_mx(chip_mn.x + 20.f, y + h - 4.f);
                const bool hot = row.tag == "DT";
                const ImU32 chip_col = !row.on ? IM_COL32(52, 54, 60, 255)
                                       : hot ? IM_COL32(232, 92, 40, 255)
                                             : accent;
                dl->AddRectFilled(chip_mn, chip_mx, chip_col, 4.f);
                const ImVec2 tsz = ImGui::CalcTextSize(row.icon.c_str());
                dl->AddText(ImVec2((chip_mn.x + chip_mx.x) * 0.5f - tsz.x * 0.5f,
                                   (chip_mn.y + chip_mx.y) * 0.5f - tsz.y * 0.5f),
                            row.on ? IM_COL32(12, 12, 12, 255) : dim, row.icon.c_str());
                dl->AddText(ImVec2(chip_mx.x + 8.f, y + (h - ImGui::CalcTextSize(row.name.c_str()).y) * 0.5f),
                            row.on ? IM_COL32(240, 240, 244, 255) : dim, row.name.c_str());
                const ImVec2 vsz = ImGui::CalcTextSize(row.value.c_str());
                dl->AddText(ImVec2(mx.x - vsz.x - 10.f, y + (h - vsz.y) * 0.5f),
                            row.on ? accent : dim, row.value.c_str());
                y += h + gap;
            }
        }
    }
}

} // namespace nl::features
