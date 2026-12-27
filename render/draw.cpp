#include "render/draw.hpp"
#include "imgui.h"

namespace nl::render {

namespace {
ImDrawList* List(Draw& self) {
    (void)self;
    if (ImGui::GetCurrentContext()) {
        return ImGui::GetForegroundDrawList();
    }
    return nullptr;
}
ImU32 U32(Color c) {
    return IM_COL32(c.r, c.g, c.b, c.a);
}
} // namespace

Draw& Draw::Instance() {
    static Draw draw;
    return draw;
}

void Draw::Rect(const Vec2& min, const Vec2& max, Color color, float thickness) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    dl->AddRect(ImVec2(min.x, min.y), ImVec2(max.x, max.y), U32(color), 0.f, 0, thickness);
}

void Draw::RectFilled(const Vec2& min, const Vec2& max, Color color) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    dl->AddRectFilled(ImVec2(min.x, min.y), ImVec2(max.x, max.y), U32(color));
}

void Draw::RectGradient(const Vec2& min, const Vec2& max, Color top, Color bottom) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    constexpr int kSteps = 16;
    const float h = (max.y - min.y) / static_cast<float>(kSteps);
    for (int i = 0; i < kSteps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(kSteps - 1);
        Color c{static_cast<uint8_t>(top.r + (bottom.r - top.r) * t),
                static_cast<uint8_t>(top.g + (bottom.g - top.g) * t),
                static_cast<uint8_t>(top.b + (bottom.b - top.b) * t), top.a};
        const float y0 = min.y + h * static_cast<float>(i);
        dl->AddRectFilled(ImVec2(min.x, y0), ImVec2(max.x, y0 + h + 1.f), U32(c));
    }
}

void Draw::Line(const Vec2& from, const Vec2& to, Color color, float thickness) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    dl->AddLine(ImVec2(from.x, from.y), ImVec2(to.x, to.y), U32(color), thickness);
}

void Draw::Circle(const Vec2& center, float radius, Color color, float thickness) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    dl->AddCircle(ImVec2(center.x, center.y), radius, U32(color), 32, thickness);
}

void Draw::CircleFilled(const Vec2& center, float radius, Color color) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    dl->AddCircleFilled(ImVec2(center.x, center.y), radius, U32(color), 32);
}

void Draw::Triangle(const Vec2& a, const Vec2& b, const Vec2& c, Color color, float thickness) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    dl->AddTriangle(ImVec2(a.x, a.y), ImVec2(b.x, b.y), ImVec2(c.x, c.y), U32(color), thickness);
}

void Draw::Text(const Vec2& pos, Color color, const char* text, float size, int flags) {
    (void)flags;
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl || !text) return;
    if (size > 0.f) {
        dl->AddText(ImGui::GetFont(), size, ImVec2(pos.x, pos.y), U32(color), text);
    } else {
        dl->AddText(ImVec2(pos.x, pos.y), U32(color), text);
    }
}

void Draw::TextShadow(const Vec2& pos, Color color, const char* text, float size) {
    Text(Vec2{pos.x + 1.f, pos.y + 1.f}, Color{0, 0, 0, 180}, text, size);
    Text(pos, color, text, size);
}

void Draw::Glow(const Vec2& min, const Vec2& max, Color color, float strength, float size) {
    ImDrawList* dl = draw_list_ ? static_cast<ImDrawList*>(draw_list_) : List(*this);
    if (!dl) return;
    const int layers = 3;
    for (int i = layers; i >= 1; --i) {
        Color faded = color;
        faded.a = static_cast<uint8_t>(color.a * 0.12f * strength);
        const float grow = size * static_cast<float>(i);
        dl->AddRect(ImVec2(min.x - grow, min.y - grow), ImVec2(max.x + grow, max.y + grow), U32(faded), 2.f, 0, 2.f);
    }
}

void Draw::Image(void* texture, const Vec2& min, const Vec2& max, Color tint) {
    (void)texture;
    (void)min;
    (void)max;
    (void)tint;
}

Vec2 Draw::MeasureText(const char* text, float size) {
    if (!text || !ImGui::GetCurrentContext()) return {};
    const ImVec2 s = size > 0.f ? ImGui::CalcTextSize(text, nullptr, false, -1.f)
                                  : ImGui::CalcTextSize(text);
    (void)size;
    return {s.x, s.y};
}

} // namespace nl::render
