#pragma once
#include <string>
#include <unordered_map>
#include <vector>

namespace nl::features {

struct WeaponPreset {
    std::string group;
    std::string name;
    float hitchance = 50.f;
    float min_damage = 1.f;
    float max_fov = 180.f;
    int hitboxes = 0;
    bool auto_fire = true;
    bool auto_scope = false;
    bool auto_stop = false;
};

class WeaponPresets {
public:
    static WeaponPresets& Instance();
    void LoadDefaults();
    const WeaponPreset* Find(const std::string& group) const;
    const std::vector<WeaponPreset>& presets() const { return presets_; }
    void Add(const WeaponPreset& preset);

private:
    std::vector<WeaponPreset> presets_;
    std::unordered_map<std::string, size_t> by_group_;
};

} // namespace nl::features
