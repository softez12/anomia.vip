#pragma once
#include <string>

namespace nl::hooks {

class EventListeners {
public:
    static EventListeners& Instance();
    bool Install();
    void Remove();
    void OnEvent(const char* name, const void* payload);
    bool installed() const { return installed_; }

private:
    bool installed_ = false;
};

} // namespace nl::hooks
