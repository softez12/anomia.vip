#pragma once
#include <string>
#include <vector>

namespace nl::render {

struct SvgIcon {
    std::string name;
    std::string svg;
    int width = 24;
    int height = 24;
};

class SvgIcons {
public:
    static SvgIcons& Instance();
    bool Init();
    const SvgIcon* Find(const std::string& name) const;
    void Add(const SvgIcon& icon);
    const std::vector<SvgIcon>& icons() const { return icons_; }

private:
    std::vector<SvgIcon> icons_;
};

} // namespace nl::render
