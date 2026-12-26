#pragma once
#include <string>

namespace nl::features {

class Charms {
public:
    static Charms& Instance();
    void Run();
    bool Apply(int def_index, int charm_id, int pattern, float wear);
    void Clear();

private:
    int last_def_index_ = 0;
};

} // namespace nl::features
