#pragma once
#include "core/types.hpp"

namespace nl::features {

class World {
public:
    static World& Instance();
    void Run();
    void OnFrameStage(int stage);
    void ApplyFog();
    void ApplyBloom();
    void ApplyDof();
    void ApplyGamma();
    void ApplyModulation();
    void ApplyWetness();
    void ApplyWind();

private:
    void* fog_entity_ = nullptr;
    void* sky_entity_ = nullptr;
};

} // namespace nl::features
