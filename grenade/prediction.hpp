#pragma once
#include "grenade/grenade.hpp"

namespace nl::features {

class GrenadePrediction {
public:
    static GrenadePrediction& Instance();
    void Run();
    const std::vector<GrenadeTrajectory>& trajectories() const { return trajectories_; }

private:
    std::vector<GrenadeTrajectory> trajectories_;
};

} // namespace nl::features
