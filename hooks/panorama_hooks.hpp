#pragma once

namespace nl::hooks {

class PanoramaHooks {
public:
    static PanoramaHooks& Instance();
    bool Install();
    void Remove();
    bool installed() const { return installed_; }

private:
    bool installed_ = false;
};

} // namespace nl::hooks
