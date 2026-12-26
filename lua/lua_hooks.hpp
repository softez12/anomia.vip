#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace nl::lua {

struct LuaHook {
    uint64_t id = 0;
    std::string target;
    std::string callback;
    bool enabled = true;
};

class Hooks {
public:
    static Hooks& Instance();
    void Register();
    uint64_t Add(const std::string& target, const std::string& callback);
    bool Remove(uint64_t id);
    void Dispatch(const std::string& target);
    const std::vector<LuaHook>& hooks() const { return hooks_; }

private:
    std::vector<LuaHook> hooks_;
    uint64_t next_id_ = 1;
};

} // namespace nl::lua
