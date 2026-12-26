#pragma once
#include "core/types.hpp"
#include "sdk/usercmd.hpp"
#include <deque>
#include <vector>

namespace nl::features {

struct BacktrackRecord {
    int tick = 0;
    int cmd = 0;
    Vec3 origin{};
    QAngle angles{};
    float simtime = 0.f;
    bool valid = false;
};

class Backtrack {
public:
    static Backtrack& Instance();
    void OnTick();
    void Run(sdk::CUserCmd* cmd);
    bool FindRecord(int target_index, int tick, BacktrackRecord& out);
    const std::deque<BacktrackRecord>& records(int target_index) const;
    void Clear();

private:
    std::vector<std::deque<BacktrackRecord>> records_;
};

} // namespace nl::features
