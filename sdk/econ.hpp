#pragma once
#include "core/types.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace sdk {

struct EconItem {
    int def_index = 0;
    int paint_kit = 0;
    int rarity = 0;
    int quality = 0;
    int wear = 0;
    int seed = 0;
    int stat_trak = 0;
    int team = 0;
    std::string name;
    std::string type;
    std::string model;
};

class Econ {
public:
    static Econ& Instance();
    bool Resolve();
    bool LoadItemsGame(const std::string& path);
    const EconItem* FindItem(int def_index) const;
    const std::vector<EconItem>& items() const { return items_; }
    bool ApplySkin(int def_index, int paint_kit, int wear, int seed, int stat_trak);

private:
    std::vector<EconItem> items_;
    std::unordered_map<int, size_t> by_def_;
    void* inventory_ = nullptr;
};

} // namespace sdk
