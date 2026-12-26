#pragma once
#include <string>

namespace nl::features {

struct RemovalSettings {
    bool flash = false;
    bool fog = false;
    bool smoke = false;
    bool decals = false;
    bool shadows = false;
    bool skybox_2d = false;
    bool skybox_3d = false;
    bool skybox_fog = false;
    bool recoil = false;
    bool scope = false;
    bool scoped_hands = false;
    bool legs = false;
    bool damage_indicator = false;
    bool hud_gradient = false;
};

class Removals {
public:
    static Removals& Instance();
    void Run();
    void OnFrameStage(int stage);
    RemovalSettings Settings() const;
    void Apply(const RemovalSettings& settings);
    void HookVTable(const char* name, void* object, size_t slot, void* detour);

private:
    RemovalSettings settings_;
};

} // namespace nl::features
