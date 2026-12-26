#pragma once
#include "core/types.hpp"
#include <string>
#include <vector>

namespace nl::menu {

struct Theme {
    std::string name;
    Color accent{};
    Color accent_hovered{};
    Color background{};
    Color text{};
    Color text_dim{};
    Color border{};
    float rounding = 4.f;
};

class Themes {
public:
    static Themes& Instance();
    void Init();
    const Theme& Current() const { return current_; }
    void Set(const std::string& name);
    const std::vector<Theme>& themes() const { return themes_; }

private:
    std::vector<Theme> themes_;
    Theme current_;
};

} // namespace nl::menu
