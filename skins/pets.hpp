#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::features {

struct PetSettings {
    bool enabled = false;
    int breed = 0;
    bool give = false;
    float local_distance = 0.f;
    bool local_pet = false;
    float local_speed = 1.f;
    bool local_tricks = false;
    int menu_activity = 0;
    std::string name;
    bool name_tag = false;
    bool preview = false;
    int random_seed = 0;
    int seed = 0;
    bool shoulder = false;
    float shoulder_offset = 0.f;
    int stage = 0;
    int target = 0;
};

class Pets {
public:
    static Pets& Instance();
    void Run();
    PetSettings Settings() const;
    void OnEvent(const char* name, const void* payload);

private:
    PetSettings settings_;
};

} // namespace nl::features
