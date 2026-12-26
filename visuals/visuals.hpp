#pragma once
#include "core/types.hpp"

namespace nl::features {

class Visuals {
public:
    static Visuals& Instance();
    void Run();
    void OnRender();
    void OnFrameStage(int stage);
    void Reset();

private:
    void RunEsp();
    void RunChams();
    void RunGlow();
    void RunWorld();
    void RunHud();
    void RunWorldExtra();
};

} // namespace nl::features
