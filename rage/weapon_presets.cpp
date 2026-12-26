#include "rage/weapon_presets.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

WeaponPresets& WeaponPresets::Instance() {
    static WeaponPresets presets;
    return presets;
}

void WeaponPresets::LoadDefaults() {
    const char* groups[] = {"global", "rifles", "snipers", "awp", "ssg08", "deagle", "revolver", "pistols",
                            "smgs", "shotguns", "machineguns", "autosnipers", "taser"};
    for (const char* group : groups) {
        WeaponPreset preset;
        preset.group = group;
        preset.name = group;
        preset.hitchance = Config::Instance().GetFloat(cfg::keys::kRagebotHitchance, 50.f);
        preset.min_damage = Config::Instance().GetFloat(cfg::keys::kRagebotMinDamage, 1.f);
        preset.max_fov = Config::Instance().GetFloat(cfg::keys::kRagebotMaxFov, 180.f);
        Add(preset);
    }
}

void WeaponPresets::Add(const WeaponPreset& preset) {
    by_group_[preset.group] = presets_.size();
    presets_.push_back(preset);
}

const WeaponPreset* WeaponPresets::Find(const std::string& group) const {
    auto it = by_group_.find(group);
    return it == by_group_.end() ? nullptr : &presets_[it->second];
}

} // namespace nl::features
