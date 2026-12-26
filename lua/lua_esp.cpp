#include "lua/lua_esp.hpp"

namespace nl::lua {

EspApi& EspApi::Instance() {
    static EspApi api;
    return api;
}

void EspApi::Register() {}
int EspApi::AddElement(const std::string& name, const std::string& callback) { (void)name; (void)callback; return 0; }
bool EspApi::RemoveElement(int id) { (void)id; return true; }
void EspApi::SetPosition(int id, const Vec2& position) { (void)id; (void)position; }
void EspApi::SetSize(int id, const Vec2& size) { (void)id; (void)size; }
void EspApi::SetVisible(int id, bool visible) { (void)id; (void)visible; }
void EspApi::SetColor(int id, Color color) { (void)id; (void)color; }

} // namespace nl::lua
