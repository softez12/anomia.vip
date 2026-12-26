#pragma once
#include <string>
#include <vector>

namespace nl::features {

struct EconIcon {
    int def_index = 0;
    int paint_kit = 0;
    std::string path;
    int width = 0;
    int height = 0;
};

class Icons {
public:
    static Icons& Instance();
    bool Resolve();
    bool OpenVpk(const std::string& path);
    bool LoadItemsGame(const std::string& path);
    bool Generate(int def_index, int paint_kit);
    const std::vector<EconIcon>& icons() const { return icons_; }

private:
    std::vector<EconIcon> icons_;
    bool vpk_open_ = false;
};

} // namespace nl::features
