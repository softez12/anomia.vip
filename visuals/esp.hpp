#pragma once
#include "core/types.hpp"
#include "sdk/entity.hpp"
#include <vector>

namespace nl::features {

struct EspBox {
    Vec2 top_left{};
    Vec2 bottom_right{};
    int index = -1;
    int health = 0;
    int armor = 0;
    int team = 0;
    float distance = 0.f;
    bool visible = false;
    bool enemy = false;
    std::string name;
    std::string weapon;
};

class Esp {
public:
    static Esp& Instance();
    void Run();
    void Render();
    const std::vector<EspBox>& boxes() const { return boxes_; }

private:
    void BuildBox(const sdk::Entity& entity, int index);
    std::vector<EspBox> boxes_;
};

} // namespace nl::features
