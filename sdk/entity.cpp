#include "sdk/entity.hpp"
#include "core/log.hpp"
#include "core/memory.hpp"
#include "sdk/interfaces.hpp"
#include "sdk/schema.hpp"

namespace sdk {

namespace {
constexpr uint32_t kHealthOffset = 0x344;
constexpr uint32_t kTeamOffset = 0x3e3;
constexpr uint32_t kLifeStateOffset = 0x338;
constexpr uint32_t kFlagsOffset = 0x3f8;
constexpr uint32_t kDormantOffset = 0xed;
constexpr uint32_t kOriginOffset = 0xcc8;
constexpr uint32_t kVelocityOffset = 0x3f8;
constexpr uint32_t kEyeAnglesOffset = 0x4a4;
constexpr uint32_t kDuckAmountOffset = 0x3c8;
constexpr uint32_t kFlashTimeOffset = 0x13f0;
constexpr uint32_t kArmorOffset = 0x3ec;
constexpr uint32_t kScopedOffset = 0x1c30;
constexpr uint32_t kHelmetOffset = 0x3ed;
constexpr uint32_t kDefuserOffset = 0x3ee;
constexpr uint32_t kMoneyOffset = 0x3f0;
constexpr uint32_t kSteamIdOffset = 0x78;
} // namespace

int Entity::index() const {
    if (!ptr_) return -1;
    return mem::Read<int>(static_cast<uint8_t*>(ptr_) + 0x10);
}

int Entity::health() const {
    return ptr_ ? mem::Read<int>(static_cast<uint8_t*>(ptr_) + kHealthOffset) : 0;
}

int Entity::team() const {
    return ptr_ ? mem::Read<int>(static_cast<uint8_t*>(ptr_) + kTeamOffset) : 0;
}

int Entity::life_state() const {
    return ptr_ ? mem::Read<int>(static_cast<uint8_t*>(ptr_) + kLifeStateOffset) : 0;
}

bool Entity::alive() const {
    return valid() && life_state() == 0 && health() > 0;
}

bool Entity::dormant() const {
    return !ptr_ || mem::Read<bool>(static_cast<uint8_t*>(ptr_) + kDormantOffset);
}

bool Entity::is_player() const {
    return valid() && class_name().find("C_CSPlayerPawn") != std::string::npos;
}

bool Entity::is_enemy() const {
    const Entity local = EntityList::Instance().LocalPlayer();
    return valid() && local.valid() && team() != local.team();
}

bool Entity::is_visible() const {
    return valid() && !dormant();
}

bool Entity::is_scoped() const {
    return ptr_ && mem::Read<bool>(static_cast<uint8_t*>(ptr_) + kScopedOffset);
}

bool Entity::has_helmet() const {
    return ptr_ && mem::Read<bool>(static_cast<uint8_t*>(ptr_) + kHelmetOffset);
}

bool Entity::has_defuser() const {
    return ptr_ && mem::Read<bool>(static_cast<uint8_t*>(ptr_) + kDefuserOffset);
}

Vec3 Entity::origin() const {
    return ptr_ ? mem::Read<Vec3>(static_cast<uint8_t*>(ptr_) + kOriginOffset) : Vec3{};
}

Vec3 Entity::eye_position() const {
    if (!ptr_) return {};
    Vec3 origin = this->origin();
    const Vec3 view_offset = mem::Read<Vec3>(static_cast<uint8_t*>(ptr_) + 0xcc0);
    return origin + view_offset;
}

Vec3 Entity::velocity() const {
    return ptr_ ? mem::Read<Vec3>(static_cast<uint8_t*>(ptr_) + kVelocityOffset) : Vec3{};
}

QAngle Entity::eye_angles() const {
    return ptr_ ? mem::Read<QAngle>(static_cast<uint8_t*>(ptr_) + kEyeAnglesOffset) : QAngle{};
}

float Entity::duck_amount() const {
    return ptr_ ? mem::Read<float>(static_cast<uint8_t*>(ptr_) + kDuckAmountOffset) : 0.f;
}

int Entity::flags() const {
    return ptr_ ? mem::Read<int>(static_cast<uint8_t*>(ptr_) + kFlagsOffset) : 0;
}

bool Entity::on_ground() const {
    return (flags() & 1) != 0;
}

float Entity::flash_time() const {
    return ptr_ ? mem::Read<float>(static_cast<uint8_t*>(ptr_) + kFlashTimeOffset) : 0.f;
}

float Entity::armor() const {
    return ptr_ ? mem::Read<float>(static_cast<uint8_t*>(ptr_) + kArmorOffset) : 0.f;
}

int Entity::money() const {
    return ptr_ ? mem::Read<int>(static_cast<uint8_t*>(ptr_) + kMoneyOffset) : 0;
}

std::string Entity::name() const {
    if (!ptr_) return {};
    const char* str = mem::Read<const char*>(static_cast<uint8_t*>(ptr_) + 0x610);
    return str ? std::string(str) : std::string();
}

std::string Entity::class_name() const {
    if (!ptr_) return {};
    void* identity = entity_identity();
    if (!identity) return {};
    const char* name = mem::Read<const char*>(static_cast<uint8_t*>(identity) + 0x20);
    return name ? std::string(name) : std::string();
}

std::string Entity::weapon_name() const {
    void* weapon = active_weapon();
    if (!weapon) return {};
    const char* name = mem::Read<const char*>(static_cast<uint8_t*>(weapon) + 0x610);
    return name ? std::string(name) : std::string();
}

int Entity::weapon_def_index() const {
    void* weapon = active_weapon();
    return weapon ? mem::Read<int>(static_cast<uint8_t*>(weapon) + 0x1c0) : 0;
}

int Entity::item_def_index() const {
    return ptr_ ? mem::Read<int>(static_cast<uint8_t*>(ptr_) + 0x1c0) : 0;
}

uint64_t Entity::steam_id() const {
    return ptr_ ? mem::Read<uint64_t>(static_cast<uint8_t*>(ptr_) + kSteamIdOffset) : 0;
}

void* Entity::weapon_services() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x11a0) : nullptr;
}

void* Entity::movement_services() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x11b0) : nullptr;
}

void* Entity::camera_services() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x11b8) : nullptr;
}

void* Entity::observer_services() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x11c0) : nullptr;
}

void* Entity::item_services() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x11a8) : nullptr;
}

void* Entity::aim_punch_services() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x11c8) : nullptr;
}

void* Entity::game_scene_node() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x328) : nullptr;
}

void* Entity::collision() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x330) : nullptr;
}

void* Entity::render_component() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x338) : nullptr;
}

void* Entity::light_component() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x340) : nullptr;
}

void* Entity::entity_identity() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x10) : nullptr;
}

void* Entity::owner() const {
    return ptr_ ? mem::Read<void*>(static_cast<uint8_t*>(ptr_) + 0x11d0) : nullptr;
}

void* Entity::active_weapon() const {
    void* services = weapon_services();
    return services ? mem::Read<void*>(static_cast<uint8_t*>(services) + 0x60) : nullptr;
}

void* Entity::world_to_screen(const Vec3& world, Vec2& screen) const {
    (void)world;
    (void)screen;
    return nullptr;
}

EntityList& EntityList::Instance() {
    static EntityList list;
    return list;
}

bool EntityList::Resolve() {
    game_entity_system_ = Interfaces::Instance().Get("Source2ClientEntitySystem001");
    list_ = Interfaces::Instance().Get("Source2ClientEntityList001");
    if (!list_) {
        Log::Error("error", "entity list interface not found");
    }
    return list_ != nullptr;
}

Entity EntityList::Get(int index) const {
    if (!list_ || index < 0) return Entity{};
    using GetFn = void* (*)(void*, int);
    auto** vtable = *reinterpret_cast<void***>(list_);
    auto fn = reinterpret_cast<GetFn>(vtable[0]);
    return Entity{fn ? fn(list_, index) : nullptr};
}

Entity EntityList::LocalPlayer() const {
    if (!list_) return Entity{};
    using LocalFn = void* (*)(void*);
    auto** vtable = *reinterpret_cast<void***>(list_);
    auto fn = reinterpret_cast<LocalFn>(vtable[1]);
    return Entity{fn ? fn(list_) : nullptr};
}

Entity EntityList::LocalController() const {
    if (!list_) return Entity{};
    using LocalFn = void* (*)(void*);
    auto** vtable = *reinterpret_cast<void***>(list_);
    auto fn = reinterpret_cast<LocalFn>(vtable[2]);
    return Entity{fn ? fn(list_) : nullptr};
}

int EntityList::HighestIndex() const {
    if (!list_) return 0;
    return mem::Read<int>(static_cast<uint8_t*>(list_) + 0x10);
}

int EntityList::MaxClients() const {
    return 64;
}

int EntityList::Count() const {
    int count = 0;
    for (int i = 0; i < MaxClients(); ++i) {
        if (Get(i).valid()) ++count;
    }
    return count;
}

} // namespace sdk
