#pragma once
#include <string>

namespace nl::lua {

class MenuApi {
public:
    static MenuApi& Instance();
    void Register();
    bool IsOpen();
    void SetOpen(bool open);
    int GetTab();
    void SetTab(int tab);
    std::string GetLanguage();
    void SetLanguage(const std::string& language);
    bool IsControlActive();
    void SetControlActive(bool active);
};

} // namespace nl::lua
