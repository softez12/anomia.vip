#pragma once

namespace nl::hooks {

class ViewHooks {
public:
    static ViewHooks& Instance();
    bool Install();
    void Remove();
    bool installed() const { return installed_; }

private:
    bool installed_ = false;
};

} // namespace nl::hooks
