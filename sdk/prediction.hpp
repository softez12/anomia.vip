#pragma once
#include "core/types.hpp"
#include <functional>
#include <vector>

namespace sdk {

struct SimInput {
    Vec3 move{};
    QAngle angles{};
    int buttons = 0;
    int tick = 0;
    float frametime = 1.f / 64.f;
};

struct SimTick {
    Vec3 origin{};
    Vec3 velocity{};
    QAngle angles{};
    int flags = 0;
    float duck = 0.f;
    bool on_ground = false;
};

class Prediction {
public:
    using SimulateFn = std::function<bool(const SimInput&, SimTick&)>;
    static Prediction& Instance();
    bool Resolve();
    bool Simulate(const SimInput& input, SimTick& out);
    bool EngineSimulate(const SimInput& input, SimTick& out);
    std::vector<SimTick> Run(const SimInput& input, int ticks);
    void SetSimulator(SimulateFn fn) { simulator_ = std::move(fn); }

private:
    void* prediction_ = nullptr;
    SimulateFn simulator_;
};

} // namespace sdk
