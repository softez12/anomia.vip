#pragma once

namespace nl::hooks {

class SoundHooks {
public:
    static SoundHooks& Instance();
    bool Install();
    void Remove();
    bool installed() const { return installed_; }

private:
    bool installed_ = false;
};

} // namespace nl::hooks
