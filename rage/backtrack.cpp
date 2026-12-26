#include "rage/backtrack.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "sdk/entity.hpp"

namespace nl::features {

Backtrack& Backtrack::Instance() {
    static Backtrack backtrack;
    return backtrack;
}

void Backtrack::Clear() {
    for (auto& list : records_) list.clear();
}

void Backtrack::OnTick() {
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kRagebotHistory, false)) return;
    const int max_clients = sdk::EntityList::Instance().MaxClients();
    if (static_cast<int>(records_.size()) <= max_clients) records_.resize(max_clients + 1);
    const auto& frame = Globals::Frame();
    for (int i = 1; i <= max_clients; ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || !entity.alive()) continue;
        BacktrackRecord record;
        record.tick = frame.tick;
        record.cmd = frame.cmd_number;
        record.origin = entity.origin();
        record.angles = entity.eye_angles();
        record.simtime = frame.curtime;
        record.valid = true;
        auto& list = records_[i];
        list.push_back(record);
        while (list.size() > 64) list.pop_front();
    }
}

void Backtrack::Run(sdk::CUserCmd* cmd) {
    (void)cmd;
}

bool Backtrack::FindRecord(int target_index, int tick, BacktrackRecord& out) {
    if (target_index < 0 || target_index >= static_cast<int>(records_.size())) return false;
    for (const auto& record : records_[target_index]) {
        if (record.tick == tick && record.valid) {
            out = record;
            return true;
        }
    }
    return false;
}

const std::deque<BacktrackRecord>& Backtrack::records(int target_index) const {
    static const std::deque<BacktrackRecord> empty;
    if (target_index < 0 || target_index >= static_cast<int>(records_.size())) return empty;
    return records_[target_index];
}

} // namespace nl::features
