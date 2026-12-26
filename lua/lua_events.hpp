#pragma once
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace nl::lua {

class Events {
public:
    static Events& Instance();
    void Register();
    uint64_t Add(const std::string& event, const std::string& callback);
    bool Remove(uint64_t id);
    void Dispatch(const std::string& event, const void* payload);
    const std::vector<std::pair<uint64_t, std::string>>& listeners() const { return listeners_; }

private:
    std::vector<std::pair<uint64_t, std::string>> listeners_;
    uint64_t next_id_ = 1;
};

} // namespace nl::lua
