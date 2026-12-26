#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::features {

struct SkinSettings {
    bool enabled = false;
    int agent_ct = 0;
    int agent_t = 0;
    int agent_custom_ct = 0;
    int agent_custom_t = 0;
    int glove = 0;
    int glove_t = 0;
    int knife = 0;
    int knife_t = 0;
    int medal = 0;
    int music_kit = 0;
    int patch_ct = 0;
    int patch_t = 0;
    bool pickups = false;
    bool inventory = false;
    int item = 0;
};

class Skins {
public:
    static Skins& Instance();
    void Run();
    void OnFrameStage(int stage);
    SkinSettings Settings() const;
    bool ApplyAgent(int team, int agent);
    bool ApplyGlove(int team, int glove);
    bool ApplyKnife(int team, int knife);
    bool ApplyMusicKit(int kit);
    bool ApplyMedal(int medal);
    bool ApplyPatch(int team, int patch);
    void ApplyPickups(bool enabled);

private:
    SkinSettings settings_;
};

} // namespace nl::features
