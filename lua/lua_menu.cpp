#include "lua/lua_menu.hpp"
#include "menu/menu.hpp"

namespace nl::lua {

MenuApi& MenuApi::Instance() {
    static MenuApi api;
    return api;
}

void MenuApi::Register() {}
bool MenuApi::IsOpen() { return menu::Menu::Instance().visible(); }
void MenuApi::SetOpen(bool open) { (void)open; }
int MenuApi::GetTab() { return menu::Menu::Instance().tab(); }
void MenuApi::SetTab(int tab) { menu::Menu::Instance().SetTab(tab); }
std::string MenuApi::GetLanguage() { return menu::Menu::Instance().language(); }
void MenuApi::SetLanguage(const std::string& language) { menu::Menu::Instance().SetLanguage(language); }
bool MenuApi::IsControlActive() { return false; }
void MenuApi::SetControlActive(bool active) { (void)active; }

} // namespace nl::lua
