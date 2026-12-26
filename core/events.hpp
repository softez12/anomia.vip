#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace nl {

class EventBus {
public:
    using Handler = std::function<void(const void* payload)>;

    static EventBus& Instance();
    uint64_t Subscribe(const std::string& name, Handler handler);
    void Unsubscribe(const std::string& name, uint64_t id);
    void Emit(const std::string& name, const void* payload = nullptr);
    void Clear();

private:
    struct Entry {
        uint64_t id;
        Handler handler;
    };
    std::unordered_map<std::string, std::vector<Entry>> handlers_;
    uint64_t next_id_ = 1;
};

} // namespace nl
