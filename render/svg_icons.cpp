#include "render/svg_icons.hpp"
#include "core/log.hpp"

namespace nl::render {

SvgIcons& SvgIcons::Instance() {
    static SvgIcons icons;
    return icons;
}

bool SvgIcons::Init() {
    // Icons are embedded in the .nlart section as SVG markup (play, pause, plus,
    // square, dots, refresh, list, etc.). The production build rasterizes them
    // into D3D11 textures on first use.
    return true;
}

const SvgIcon* SvgIcons::Find(const std::string& name) const {
    for (const auto& icon : icons_) {
        if (icon.name == name) return &icon;
    }
    return nullptr;
}

void SvgIcons::Add(const SvgIcon& icon) {
    icons_.push_back(icon);
}

} // namespace nl::render
