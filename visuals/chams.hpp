#pragma once
#include "core/types.hpp"

namespace nl::features {

enum class ChamsMaterial { Flat, Textured, Glow, Metallic, Glass, Wireframe };

struct ChamsSettings {
    bool enabled = false;
    ChamsMaterial material = ChamsMaterial::Flat;
    Color visible{};
    Color occluded{};
    bool overlay = false;
    bool behind_walls = false;
    bool history = false;
    bool on_shot = false;
    bool ragdolls = false;
};

class Chams {
public:
    static Chams& Instance();
    void Run();
    void OnFrameStage(int stage);
    ChamsSettings SettingsFor(const char* target) const;
    void ApplyOverride(void* entity, const ChamsSettings& settings);

private:
    void ApplyEnemy();
    void ApplyTeam();
    void ApplyLocal();
    void ApplyRagdolls();
};

} // namespace nl::features
