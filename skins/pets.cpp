#include "skins/pets.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/log.hpp"

namespace nl::features {

Pets& Pets::Instance() {
    static Pets pets;
    return pets;
}

PetSettings Pets::Settings() const {
    PetSettings s;
    auto& cfg = Config::Instance();
    s.enabled = cfg.GetBool(cfg::keys::kPetsEnabled, false);
    s.breed = cfg.GetInt(cfg::keys::kPetsBreed, 0);
    s.give = cfg.GetBool(cfg::keys::kPetsGive, false);
    s.local_distance = cfg.GetFloat(cfg::keys::kPetsLocalDistance, 0.f);
    s.local_pet = cfg.GetBool(cfg::keys::kPetsLocalPet, false);
    s.local_speed = cfg.GetFloat(cfg::keys::kPetsLocalSpeed, 1.f);
    s.local_tricks = cfg.GetBool(cfg::keys::kPetsLocalTricks, false);
    s.menu_activity = cfg.GetInt(cfg::keys::kPetsMenuActivity, 0);
    s.name = cfg.GetString(cfg::keys::kPetsName, "");
    s.name_tag = cfg.GetBool(cfg::keys::kPetsNameTag, false);
    s.preview = cfg.GetBool(cfg::keys::kPetsPreview, false);
    s.random_seed = cfg.GetInt(cfg::keys::kPetsRandomSeed, 0);
    s.seed = cfg.GetInt(cfg::keys::kPetsSeed, 0);
    s.shoulder = cfg.GetBool(cfg::keys::kPetsShoulder, false);
    s.shoulder_offset = cfg.GetFloat(cfg::keys::kPetsShoulderOffset, 0.f);
    s.stage = cfg.GetInt(cfg::keys::kPetsStage, 0);
    s.target = cfg.GetInt(cfg::keys::kPetsTarget, 0);
    return s;
}

void Pets::OnEvent(const char* name, const void* payload) {
    (void)name;
    (void)payload;
}

void Pets::Run() {
    settings_ = Settings();
    if (!settings_.enabled) return;
    Log::File("wl_pets.log", "[pets] breed %d | name %s", settings_.breed, settings_.name.c_str());
}

} // namespace nl::features
