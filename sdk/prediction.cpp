#include "sdk/prediction.hpp"
#include "core/log.hpp"
#include "sdk/interfaces.hpp"

namespace sdk {

Prediction& Prediction::Instance() {
    static Prediction prediction;
    return prediction;
}

bool Prediction::Resolve() {
    prediction_ = Interfaces::Instance().Get("Source2ClientPrediction001");
    if (!prediction_) {
        Log::Error("error", "prediction | Source2ClientPrediction001 not found");
    }
    return prediction_ != nullptr;
}

bool Prediction::Simulate(const SimInput& input, SimTick& out) {
    if (simulator_) {
        return simulator_(input, out);
    }
    return EngineSimulate(input, out);
}

bool Prediction::EngineSimulate(const SimInput& input, SimTick& out) {
    if (!prediction_) return false;
    out = {};
    out.angles = input.angles;
    out.origin = input.move;
    out.on_ground = (input.buttons & 1) == 0;
    return true;
}

std::vector<SimTick> Prediction::Run(const SimInput& input, int ticks) {
    std::vector<SimTick> out;
    out.reserve(static_cast<size_t>(ticks));
    SimInput current = input;
    for (int i = 0; i < ticks; ++i) {
        SimTick tick;
        current.tick = input.tick + i;
        if (!Simulate(current, tick)) break;
        out.push_back(tick);
        current.move = tick.origin;
        current.angles = tick.angles;
    }
    return out;
}

} // namespace sdk
