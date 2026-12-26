#pragma once

namespace nl::hooks {

class RemovalsHooks {
public:
    static RemovalsHooks& Instance();
    bool Install();
    void Remove();
    bool installed() const { return installed_; }

private:
    bool installed_ = false;
};

} // namespace nl::hooks
