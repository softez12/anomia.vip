#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::render {

class Draw {
public:
    static Draw& Instance();
    void SetDrawList(void* draw_list) { draw_list_ = draw_list; }
    void Rect(const Vec2& min, const Vec2& max, Color color, float thickness = 1.f);
    void RectFilled(const Vec2& min, const Vec2& max, Color color);
    void RectGradient(const Vec2& min, const Vec2& max, Color top, Color bottom);
    void Line(const Vec2& from, const Vec2& to, Color color, float thickness = 1.f);
    void Circle(const Vec2& center, float radius, Color color, float thickness = 1.f);
    void CircleFilled(const Vec2& center, float radius, Color color);
    void Triangle(const Vec2& a, const Vec2& b, const Vec2& c, Color color, float thickness = 1.f);
    void Text(const Vec2& pos, Color color, const char* text, float size = 0.f, int flags = 0);
    void TextShadow(const Vec2& pos, Color color, const char* text, float size = 0.f);
    void Glow(const Vec2& min, const Vec2& max, Color color, float strength, float size);
    void Image(void* texture, const Vec2& min, const Vec2& max, Color tint = {});
    Vec2 MeasureText(const char* text, float size = 0.f);

private:
    void* draw_list_ = nullptr;
};

} // namespace nl::render
