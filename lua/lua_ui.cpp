#include "lua/lua_ui.hpp"

namespace nl::lua {

Ui& Ui::Instance() {
    static Ui ui;
    return ui;
}

void Ui::Register() {}
float Ui::GetAlpha() { return 1.f; }
Vec2 Ui::GetPosition() { return {}; }
Vec2 Ui::GetSize() { return {}; }
Vec2 Ui::GetCursorPosition() { return {}; }
bool Ui::IsHovered() { return false; }
bool Ui::IsActive() { return false; }
void Ui::SetActive(bool active) { (void)active; }
void Ui::SetVisible(bool visible) { (void)visible; }
void Ui::SetEnabled(bool enabled) { (void)enabled; }
void Ui::SetTooltip(const std::string& tooltip) { (void)tooltip; }
void Ui::SetCallback(const std::string& callback) { (void)callback; }
void Ui::SetColor(const std::string& key, Color color) { (void)key; (void)color; }
Color Ui::GetColor(const std::string& key) { (void)key; return {}; }
void Ui::SetHotkey(int key, int mode) { (void)key; (void)mode; }
int Ui::GetHotkey() { return 0; }

} // namespace nl::lua
