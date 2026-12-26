#pragma once
#include <string>

namespace nl::menu {

class Menu {
public:
    static Menu& Instance();
    void Init();
    void Render();
    void Shutdown();
    bool visible() const { return visible_; }
    void Toggle();
    void SetTab(int tab) { tab_ = tab; }
    int tab() const { return tab_; }
    void SetLanguage(const std::string& language) { language_ = language; }
    const std::string& language() const { return language_; }

private:
    void DrawSidebar();
    void DrawTopbar();
    void DrawContent();
    void DrawSearch();
    bool visible_ = false;
    int tab_ = 0;
    std::string language_ = "en";
    std::string search_;
};

} // namespace nl::menu
