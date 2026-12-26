#pragma once
#include "core/types.hpp"

namespace nl::features {

struct ModelSettings {
    bool enemy_player = false;
    bool enemy_behind_walls = false;
    bool enemy_history = false;
    bool enemy_on_shot = false;
    bool enemy_ragdolls = false;
    bool team_player = false;
    bool team_behind_walls = false;
    bool local_player = false;
    bool local_arms = false;
    bool local_gloves = false;
    bool local_weapon = false;
    bool local_skeleton = false;
    bool local_stattrak_weapon = false;
    bool local_stattrak_knife = false;
    bool local_colorize_stattrak = false;
};

class Model {
public:
    static Model& Instance();
    void Run();
    ModelSettings Settings() const;
    void Apply(const ModelSettings& settings);

private:
    ModelSettings settings_;
};

} // namespace nl::features
