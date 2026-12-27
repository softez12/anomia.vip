#include "visuals/esp.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/memory.hpp"
#include "render/draw.hpp"
#include "sdk/entity.hpp"
#include "sdk/runtime.hpp"
#include "sdk/schema.hpp"
#include "sdk/trace.hpp"
#include "sdk/view.hpp"
#include <algorithm>
#include <cmath>

namespace nl::features {

namespace {
Color ToColor(const nl::Color& c, uint8_t alpha = 255) {
    return Color{c.r, c.g, c.b, alpha};
}

std::string ControllerName(void* controller) {
    if (!controller) return {};
    auto& schema = sdk::Schema::Instance();
    uint32_t off = schema.Offset("CBasePlayerController", "m_iszPlayerName", 0);
    if (off == 0) off = schema.Offset("CCSPlayerController", "m_iszPlayerName", 0);
    if (off == 0) off = 0x6FC; // CBasePlayerController::m_iszPlayerName fallback
    if (off == 0) return {};
    const auto* p = static_cast<const uint8_t*>(controller) + off;
    if (!nl::mem::IsReadable(p, 128)) return {};
    char buf[129]{};
    std::memcpy(buf, p, 128);
    buf[128] = '\0';
    return std::string(buf);
}
} // namespace

Esp& Esp::Instance() {
    static Esp esp;
    return esp;
}

void Esp::BuildBox(const sdk::Entity& entity, int index) {
    const Vec3 origin = entity.origin();
    if (origin.length() < 0.01f) return;
    const Vec3 head = origin + Vec3{0.f, 0.f, 72.f};
    const Vec3 feet = origin;
    bool on_head = false;
    bool on_feet = false;
    const Vec2 top = sdk::View::Instance().WorldToScreen(head, &on_head);
    const Vec2 bottom = sdk::View::Instance().WorldToScreen(feet, &on_feet);
    if (!on_head || !on_feet) return;

    const float height = std::fabs(bottom.y - top.y);
    if (height < 4.f || height > 4000.f) return;
    const float width = height * 0.38f;
    const float center_x = (top.x + bottom.x) * 0.5f;

    EspBox box;
    box.top_left = {center_x - width * 0.5f, (std::min)(top.y, bottom.y)};
    box.bottom_right = {center_x + width * 0.5f, (std::max)(top.y, bottom.y)};
    box.index = index;
    box.health = entity.health();
    box.armor = static_cast<int>(entity.armor());
    box.team = entity.team();
    box.distance = (origin - Globals::Frame().local_origin).length();
    box.visible = true; // local build: no visibility trace available
    box.enemy = entity.is_enemy();
    // name filled by Esp::Run from the controller (entity.name() would be
    // a wasted schema lookup + string read, immediately overwritten).
    box.weapon = entity.weapon_name();
    boxes_.push_back(box);
}

void Esp::Run() {
    boxes_.clear();
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kBoxEnabled, false)) return;
    auto& runtime = sdk::Runtime::Instance();
    void* local_pawn = runtime.local_pawn();
    if (!local_pawn) return;
    const sdk::Entity local(local_pawn);

    for (int i = 1; i <= 64; ++i) {
        void* controller = runtime.GetController(i);
        if (!controller) continue;
        void* pawn_ptr = runtime.GetPawnFromController(controller);
        if (!pawn_ptr || pawn_ptr == local_pawn) continue;
        sdk::Entity entity(pawn_ptr);
        if (!entity.alive()) continue;
        const size_t before = boxes_.size();
        BuildBox(entity, i);
        if (boxes_.size() > before) {
            std::string name = ControllerName(controller);
            if (!name.empty()) boxes_.back().name = name;
        }
    }
}

void Esp::Render() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kBoxEnabled, false)) return;
    auto& draw = render::Draw::Instance();
    const Color enemy_color = cfg.GetColor(cfg::keys::kModelEnemyPlayer, Color{255, 80, 80, 255});
    const Color team_color = Color{80, 200, 120, 255};

    for (const EspBox& box : boxes_) {
        const Color col = box.enemy ? enemy_color : team_color;
        const Vec2& mn = box.top_left;
        const Vec2& mx = box.bottom_right;

        // Corner-style outline.
        const float len_x = (mx.x - mn.x) * 0.28f;
        const float len_y = (mx.y - mn.y) * 0.16f;
        draw.Line(mn, {mn.x + len_x, mn.y}, col, 1.4f);
        draw.Line(mn, {mn.x, mn.y + len_y}, col, 1.4f);
        draw.Line({mx.x - len_x, mn.y}, {mx.x, mn.y}, col, 1.4f);
        draw.Line({mx.x, mn.y}, {mx.x, mn.y + len_y}, col, 1.4f);
        draw.Line({mn.x, mx.y - len_y}, {mn.x, mx.y}, col, 1.4f);
        draw.Line(mn.x ? Vec2{mn.x, mx.y} : mn, {mn.x + len_x, mx.y}, col, 1.4f);
        draw.Line({mx.x - len_x, mx.y}, {mx.x, mx.y}, col, 1.4f);
        draw.Line({mx.x, mx.y - len_y}, {mx.x, mx.y}, col, 1.4f);

        // Health bar (left side, green -> red).
        const float hp_frac = std::clamp(box.health / 100.f, 0.f, 1.f);
        const float bar_h = mx.y - mn.y;
        const Color hp_col{static_cast<uint8_t>(255 * (1.f - hp_frac)), static_cast<uint8_t>(255 * hp_frac), 40, 255};
        draw.RectFilled({mn.x - 6.f, mn.y}, {mn.x - 3.f, mx.y}, Color{0, 0, 0, 160});
        draw.RectFilled({mn.x - 6.f, mx.y - bar_h * hp_frac}, {mn.x - 3.f, mx.y}, hp_col);

        // Name above the box.
        if (!box.name.empty()) {
            const Vec2 ts = draw.MeasureText(box.name.c_str());
            draw.TextShadow({mn.x + (mx.x - mn.x) * 0.5f - ts.x * 0.5f, mn.y - ts.y - 3.f}, col, box.name.c_str());
        }
        // Weapon + distance below the box.
        char buf[64];
        if (!box.weapon.empty()) {
            const Vec2 ts = draw.MeasureText(box.weapon.c_str());
            draw.TextShadow({mn.x + (mx.x - mn.x) * 0.5f - ts.x * 0.5f, mx.y + 2.f}, ToColor(col, 220), box.weapon.c_str());
        } else {
            std::snprintf(buf, sizeof(buf), "%.0fm", box.distance * 0.0254f);
            const Vec2 ts = draw.MeasureText(buf);
            draw.TextShadow({mn.x + (mx.x - mn.x) * 0.5f - ts.x * 0.5f, mx.y + 2.f}, ToColor(col, 220), buf);
        }
    }
}

} // namespace nl::features
