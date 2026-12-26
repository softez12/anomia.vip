#pragma once
#include "core/types.hpp"
#include "sdk/usercmd.hpp"

namespace nl::features {

enum class PitchMode { None, Down, Up, Zero, Custom, FakeDown, FakeUp };
enum class YawMode { None, Forward, Backward, Left, Right, Spin, Jitter, Custom, AtTargets, MouseOverride };
enum class JitterMode { Offset, Center, Random, Range };

struct AntiaimState {
    float pitch = 0.f;
    float yaw = 0.f;
    float base_yaw = 0.f;
    bool active = false;
    bool hide_shots = false;
    bool manual = false;
    int manual_side = 0;
};

class Antiaim {
public:
    static Antiaim& Instance();
    void Run(sdk::CUserCmd* cmd);
    void Reset();
    const AntiaimState& state() const { return state_; }
    void SetManual(int side);
    int manual_side() const { return state_.manual_side; }

private:
    float ResolvePitch(sdk::CUserCmd* cmd);
    float ResolveYaw(sdk::CUserCmd* cmd, float base_yaw);
    float ResolveJitter(float yaw);
    float ResolveSpin(float yaw);
    float ResolveManual(float yaw);
    float ResolveAtTargets(float yaw);
    float ResolveMouseOverride(float yaw);
    bool ShouldDisable(sdk::CUserCmd* cmd);
    void ApplyLegMovement(sdk::CUserCmd* cmd);

    AntiaimState state_;
    float spin_angle_ = 0.f;
    int jitter_tick_ = 0;
};

} // namespace nl::features
