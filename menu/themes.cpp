#include "menu/themes.hpp"

namespace nl::menu {

Themes& Themes::Instance() {
    static Themes themes;
    return themes;
}

void Themes::Init() {
    Theme dark;
    dark.name = "dark";
    dark.accent = {120, 90, 255, 255};
    dark.accent_hovered = {150, 120, 255, 255};
    dark.background = {18, 18, 22, 255};
    dark.text = {240, 240, 245, 255};
    dark.text_dim = {150, 150, 160, 255};
    dark.border = {40, 40, 48, 255};
    themes_.push_back(dark);
    current_ = dark;
}

void Themes::Set(const std::string& name) {
    for (const auto& theme : themes_) {
        if (theme.name == name) {
            current_ = theme;
            return;
        }
    }
}

} // namespace nl::menu
