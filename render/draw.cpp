#include "render/draw.hpp"

namespace nl::render {

Draw& Draw::Instance() {
    static Draw draw;
    return draw;
}

void Draw::Rect(const Vec2& min, const Vec2& max, Color color, float thickness) {
    (void)min; (void)max; (void)color; (void)thickness;
}

void Draw::RectFilled(const Vec2& min, const Vec2& max, Color color) {
    (void)min; (void)max; (void)color;
}

void Draw::RectGradient(const Vec2& min, const Vec2& max, Color top, Color bottom) {
    (void)min; (void)max; (void)top; (void)bottom;
}

void Draw::Line(const Vec2& from, const Vec2& to, Color color, float thickness) {
    (void)from; (void)to; (void)color; (void)thickness;
}

void Draw::Circle(const Vec2& center, float radius, Color color, float thickness) {
    (void)center; (void)radius; (void)color; (void)thickness;
}

void Draw::CircleFilled(const Vec2& center, float radius, Color color) {
    (void)center; (void)radius; (void)color;
}

void Draw::Triangle(const Vec2& a, const Vec2& b, const Vec2& c, Color color, float thickness) {
    (void)a; (void)b; (void)c; (void)color; (void)thickness;
}

void Draw::Text(const Vec2& pos, Color color, const char* text, float size, int flags) {
    (void)pos; (void)color; (void)text; (void)size; (void)flags;
}

void Draw::TextShadow(const Vec2& pos, Color color, const char* text, float size) {
    (void)pos; (void)color; (void)text; (void)size;
}

void Draw::Glow(const Vec2& min, const Vec2& max, Color color, float strength, float size) {
    (void)min; (void)max; (void)color; (void)strength; (void)size;
}

void Draw::Image(void* texture, const Vec2& min, const Vec2& max, Color tint) {
    (void)texture; (void)min; (void)max; (void)tint;
}

Vec2 Draw::MeasureText(const char* text, float size) {
    (void)text; (void)size;
    return {};
}

} // namespace nl::render
