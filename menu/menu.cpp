#include "menu/menu.hpp"
#include "config/config.hpp"
#include "core/log.hpp"
#include "menu/binds.hpp"
#include "menu/inventory_scene.hpp"
#include "menu/localization.hpp"
#include "menu/themes.hpp"
#include "menu/widgets.hpp"

namespace nl::menu {

Menu& Menu::Instance() {
    static Menu menu;
    return menu;
}

void Menu::Init() {
    Localization::Instance().Init();
    Themes::Instance().Init();
    InventoryScene::Instance().Init();
    Log::Info("menu", "[menu] initialized");
}

void Menu::Shutdown() {}

void Menu::Toggle() {
    visible_ = !visible_;
}

void Menu::DrawSidebar() {}

void Menu::DrawTopbar() {}

void Menu::DrawSearch() {}

void Menu::DrawContent() {
    switch (tab_) {
        case 0: break; // Rage
        case 1: break; // Anti-aim
        case 2: break; // Legit
        case 3: break; // Movement
        case 4: break; // Visuals
        case 5: break; // Skins
        case 6: break; // Misc
        case 7: break; // Lua
        case 8: break; // Config
        default: break;
    }
}

void Menu::Render() {
    if (!visible_) return;
    DrawSidebar();
    DrawTopbar();
    DrawSearch();
    DrawContent();
}

} // namespace nl::menu
