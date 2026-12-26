#pragma once

namespace nl::features {

class Purchase {
public:
    static Purchase& Instance();
    void Run();
    bool active() const { return active_; }

private:
    bool active_ = false;
};

} // namespace nl::features
