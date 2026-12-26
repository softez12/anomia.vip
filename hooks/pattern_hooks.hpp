#pragma once
#include <string>

namespace nl::hooks {

class PatternHooks {
public:
    static PatternHooks& Instance();
    bool Install();
    void Remove();
    bool installed() const { return installed_; }
    int count() const { return count_; }

private:
    bool installed_ = false;
    int count_ = 0;
};

} // namespace nl::hooks
