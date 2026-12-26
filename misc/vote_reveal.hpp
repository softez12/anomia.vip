#pragma once

namespace nl::features {

class VoteReveal {
public:
    static VoteReveal& Instance();
    void Run();
    bool active() const { return active_; }

private:
    bool active_ = false;
};

} // namespace nl::features
