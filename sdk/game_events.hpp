#pragma once
#include "core/types.hpp"
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace sdk {

struct GameEvent {
    std::string name;
    std::unordered_map<std::string, std::string> values;
    const char* GetString(const char* key) const;
    int GetInt(const char* key, int fallback = 0) const;
    float GetFloat(const char* key, float fallback = 0.f) const;
    bool GetBool(const char* key, bool fallback = false) const;
};

class GameEvents {
public:
    using Handler = std::function<void(const GameEvent&)>;
    static GameEvents& Instance();
    bool Resolve();
    uint64_t AddListener(const std::string& event, Handler handler);
    void RemoveListener(const std::string& event, uint64_t id);
    void Dispatch(const GameEvent& event);

private:
    struct Entry {
        uint64_t id;
        Handler handler;
    };
    std::unordered_map<std::string, std::vector<Entry>> listeners_;
    uint64_t next_id_ = 1;
    void* manager_ = nullptr;
};

} // namespace sdk
