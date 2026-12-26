#pragma once
#include <string>

namespace nl::features {

class Preview {
public:
    static Preview& Instance();
    void Run();
    bool ShowAgent(int team, int agent);
    bool ShowWeapon(int def_index, int paint_kit);
    void Close();

private:
    bool open_ = false;
};

} // namespace nl::features
