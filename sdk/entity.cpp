#include "sdk/entity.hpp"
#if __has_include("sdk/dump_offsets.hpp")
#include "sdk/dump_offsets.hpp"
#endif
#include "core/memory.hpp"
#include "sdk/runtime.hpp"
#include "sdk/schema.hpp"
#include "sdk/view.hpp"
#include <cmath>
#include <cstring>
#include <initializer_list>

namespace sdk {

namespace {

// Fallback offsets captured from the cs2-dumper schema dump (Dec 2026).
// Schema resolution takes precedence at runtime; these are only used when
// the SchemaSystem walk fails.
#if __has_include("sdk/dump_offsets.hpp")
namespace fb = ::sdk::dumpfb;
#else
namespace fb {
inline constexpr uint32_t kHealth = 0x34C;              // C_BaseEntity::m_iHealth
inline constexpr uint32_t kTeamNum = 0x3E7;             // C_BaseEntity::m_iTeamNum (uint8)
inline constexpr uint32_t kLifeState = 0x354;           // C_BaseEntity::m_lifeState (uint8)
inline constexpr uint32_t kFlags = 0x3F4;               // C_BaseEntity::m_fFlags
inline constexpr uint32_t kVelocity = 0x430;            // C_BaseEntity::m_vecVelocity
inline constexpr uint32_t kViewOffset = 0xF60;          // C_BaseModelEntity::m_vecViewOffset
inline constexpr uint32_t kSceneNode = 0x330;           // C_BaseEntity::m_pGameSceneNode
inline constexpr uint32_t kCollision = 0x340;           // C_BaseEntity::m_pCollision
inline constexpr uint32_t kRenderComp = 0xAF8;          // C_BaseModelEntity::m_CRenderComponent
inline constexpr uint32_t kOwner = 0x520;               // C_BaseEntity::m_hOwnerEntity
inline constexpr uint32_t kScoped = 0x1ED0;             // C_CSPlayerPawn::m_bIsScoped
inline constexpr uint32_t kArmor = 0x1F00;              // C_CSPlayerPawn::m_ArmorValue
inline constexpr uint32_t kEyeAngles = 0x3630;          // C_CSPlayerPawn::m_angEyeAngles
inline constexpr uint32_t kFlashDuration = 0x1510;      // C_CSPlayerPawnBase::m_flFlashDuration
inline constexpr uint32_t kWeaponServices = 0x12F0;     // C_BasePlayerPawn::m_pWeaponServices
inline constexpr uint32_t kItemServices = 0x12F8;       // C_BasePlayerPawn::m_pItemServices
inline constexpr uint32_t kObserverServices = 0x1308;   // C_BasePlayerPawn::m_pObserverServices
inline constexpr uint32_t kCameraServices = 0x1328;     // C_BasePlayerPawn::m_pCameraServices
inline constexpr uint32_t kMovementServices = 0x1330;   // C_BasePlayerPawn::m_pMovementServices
inline constexpr uint32_t kOldOrigin = 0x14A4;          // C_BasePlayerPawn::m_vOldOrigin
inline constexpr uint32_t kAbsOrigin = 0xC8;            // CGameSceneNode::m_vecAbsOrigin
inline constexpr uint32_t kPlayerName = 0x6FC;          // CBasePlayerController::m_iszPlayerName
inline constexpr uint32_t kSteamId = 0x788;             // CBasePlayerController::m_steamID
inline constexpr uint32_t kActiveWeapon = 0x60;         // CPlayer_WeaponServices::m_hActiveWeapon
inline constexpr uint32_t kHasHelmet = 0x49;            // CCSPlayer_ItemServices::m_bHasHelmet
inline constexpr uint32_t kHasDefuser = 0x48;           // CCSPlayer_ItemServices::m_bHasDefuser
inline constexpr uint32_t kDuckAmount = 0x40C;          // CCSPlayer_MovementServices::m_flDuckAmount
} // namespace fb
#endif

uint32_t ResolveOff(std::initializer_list<const char*> classes, const char* field) {
    for (const char* cls : classes) {
        const uint32_t off = Schema::Instance().Offset(cls, field, 0);
        if (off != 0) return off;
    }
    return 0;
}

uint32_t OffOr(std::initializer_list<const char*> classes, const char* field, uint32_t fallback) {
    const uint32_t schema_off = ResolveOff(classes, field);
    return schema_off != 0 ? schema_off : fallback;
}

template <typename T>
T Rd(const void* base, uint32_t off, T fallback = T{}) {
    if (!base) return fallback;
    return nl::mem::ReadSafe<T>(static_cast<const uint8_t*>(base) + off, fallback);
}

bool SaneVec(const Vec3& v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z) &&
           std::fabs(v.x) < 50000.f && std::fabs(v.y) < 50000.f && std::fabs(v.z) < 50000.f &&
           (v.x != 0.f || v.y != 0.f || v.z != 0.f);
}

std::string ReadInlineString(const void* base, uint32_t off, size_t max_len = 128) {
    if (!base) return {};
    const auto* p = static_cast<const uint8_t*>(base) + off;
    if (!nl::mem::IsReadable(p, max_len)) return {};
    char buf[129]{};
    std::memcpy(buf, p, max_len);
    buf[max_len] = '\0';
    return std::string(buf);
}

std::string DesignerName(const void* entity) {
    if (!entity) return {};
    void* identity = Rd<void*>(entity, 0x10, nullptr);
    if (!identity || !nl::mem::IsReadable(identity, 0x28)) return {};
    const char* name = Rd<const char*>(identity, 0x20, nullptr);
    if (!name || !nl::mem::IsReadable(name, 64)) return {};
    char buf[65]{};
    std::memcpy(buf, name, 64);
    buf[64] = '\0';
    return std::string(buf);
}

} // namespace

int Entity::index() const {
    if (!ptr_) return -1;
    return Rd<int>(ptr_, 0x10, -1);
}

int Entity::health() const {
    return Rd<int>(ptr_, OffOr({"C_BaseEntity"}, "m_iHealth", fb::kHealth), 0);
}

int Entity::team() const {
    return Rd<uint8_t>(ptr_, OffOr({"C_BaseEntity"}, "m_iTeamNum", fb::kTeamNum), 0);
}

int Entity::life_state() const {
    return Rd<uint8_t>(ptr_, OffOr({"C_BaseEntity"}, "m_lifeState", fb::kLifeState), 0);
}

bool Entity::alive() const {
    return valid() && nl::mem::IsReadable(ptr_, 0x100) && life_state() == 0 && health() > 0;
}

bool Entity::dormant() const {
    return !valid();
}

bool Entity::is_player() const {
    return valid();
}

bool Entity::is_enemy() const {
    void* local = Runtime::Instance().local_pawn();
    if (!valid() || !local || local == ptr_) return false;
    return team() != Entity(local).team();
}

bool Entity::is_visible() const {
    return valid() && !dormant();
}

bool Entity::is_scoped() const {
    return ptr_ && Rd<bool>(ptr_, OffOr({"C_CSPlayerPawn"}, "m_bIsScoped", fb::kScoped), false);
}

bool Entity::has_helmet() const {
    void* services = item_services();
    if (!services) return false;
    return Rd<bool>(services, OffOr({"CCSPlayer_ItemServices"}, "m_bHasHelmet", fb::kHasHelmet), false);
}

bool Entity::has_defuser() const {
    void* services = item_services();
    if (!services) return false;
    return Rd<bool>(services, OffOr({"CCSPlayer_ItemServices"}, "m_bHasDefuser", fb::kHasDefuser), false);
}

Vec3 Entity::origin() const {
    if (!ptr_) return {};
    void* node = game_scene_node();
    if (node && nl::mem::IsReadable(node, 0x100)) {
        // m_vecAbsOrigin is a plain VectorWS; m_vecOrigin is quantized and
        // must not be read as a raw Vec3.
        const uint32_t abs_off = OffOr({"CGameSceneNode"}, "m_vecAbsOrigin", fb::kAbsOrigin);
        const Vec3 v = Rd<Vec3>(node, abs_off);
        if (SaneVec(v)) return v;
    }
    const Vec3 old_origin = Rd<Vec3>(ptr_, OffOr({"C_BasePlayerPawn"}, "m_vOldOrigin", fb::kOldOrigin));
    return SaneVec(old_origin) ? old_origin : Vec3{};
}

Vec3 Entity::eye_position() const {
    if (!ptr_) return {};
    const Vec3 origin = this->origin();
    const uint32_t off = OffOr({"C_BaseModelEntity"}, "m_vecViewOffset", fb::kViewOffset);
    const Vec3 view_offset = Rd<Vec3>(ptr_, off);
    if (!SaneVec(view_offset) && view_offset.length() < 0.01f) return origin + Vec3{0.f, 0.f, 64.f};
    return origin + view_offset;
}

Vec3 Entity::velocity() const {
    return Rd<Vec3>(ptr_, OffOr({"C_BaseEntity"}, "m_vecVelocity", fb::kVelocity));
}

QAngle Entity::eye_angles() const {
    return Rd<QAngle>(ptr_, OffOr({"C_CSPlayerPawn"}, "m_angEyeAngles", fb::kEyeAngles));
}

float Entity::duck_amount() const {
    void* services = movement_services();
    if (!services) return 0.f;
    return Rd<float>(services, OffOr({"CCSPlayer_MovementServices"}, "m_flDuckAmount", fb::kDuckAmount), 0.f);
}

int Entity::flags() const {
    return Rd<int>(ptr_, OffOr({"C_BaseEntity"}, "m_fFlags", fb::kFlags), 0);
}

bool Entity::on_ground() const {
    return (flags() & 1) != 0;
}

float Entity::flash_time() const {
    return Rd<float>(ptr_, OffOr({"C_CSPlayerPawnBase"}, "m_flFlashDuration", fb::kFlashDuration), 0.f);
}

float Entity::armor() const {
    return static_cast<float>(Rd<int>(ptr_, OffOr({"C_CSPlayerPawn"}, "m_ArmorValue", fb::kArmor), 0));
}

int Entity::money() const {
    return 0;
}

std::string Entity::name() const {
    if (!ptr_) return {};
    // m_iszPlayerName lives on the controller, not the pawn. This accessor
    // is meaningful for controller entities; ESP reads the controller
    // directly. Schema resolution decides; no bogus pawn fallback.
    const uint32_t off = ResolveOff({"CBasePlayerController", "CCSPlayerController"}, "m_iszPlayerName");
    if (off != 0) {
        std::string name = ReadInlineString(ptr_, off);
        if (!name.empty()) return name;
    }
    return {};
}

std::string Entity::class_name() const {
    return DesignerName(ptr_);
}

std::string Entity::weapon_name() const {
    void* weapon = active_weapon();
    return weapon ? DesignerName(weapon) : std::string{};
}

int Entity::weapon_def_index() const {
    void* weapon = active_weapon();
    if (!weapon || !nl::mem::IsReadable(weapon, 0x100)) return 0;
    const uint32_t attr_off = ResolveOff({"C_EconEntity"}, "m_AttributeManager");
    if (attr_off != 0) {
        const uint32_t item_off = ResolveOff({"C_AttributeContainer"}, "m_Item");
        const uint32_t def_off = ResolveOff({"C_EconItemView"}, "m_iItemDefinitionIndex");
        if (item_off != 0 && def_off != 0) {
            const auto* item = static_cast<const uint8_t*>(weapon) + attr_off + item_off;
            return Rd<uint16_t>(item, def_off, 0);
        }
    }
    return Rd<int>(weapon, 0x1C0, 0);
}

int Entity::item_def_index() const {
    return weapon_def_index();
}

uint64_t Entity::steam_id() const {
    return Rd<uint64_t>(ptr_, OffOr({"CBasePlayerController"}, "m_steamID", fb::kSteamId), 0);
}

void* Entity::weapon_services() const {
    return Rd<void*>(ptr_, OffOr({"C_BasePlayerPawn"}, "m_pWeaponServices", fb::kWeaponServices), nullptr);
}

void* Entity::movement_services() const {
    void* services = Rd<void*>(ptr_, OffOr({"C_BasePlayerPawn"}, "m_pMovementServices", fb::kMovementServices), nullptr);
    if (services && nl::mem::IsReadable(services, 0x100)) return services;
    return nullptr;
}

void* Entity::camera_services() const {
    return Rd<void*>(ptr_, OffOr({"C_BasePlayerPawn"}, "m_pCameraServices", fb::kCameraServices), nullptr);
}

void* Entity::observer_services() const {
    return Rd<void*>(ptr_, OffOr({"C_BasePlayerPawn"}, "m_pObserverServices", fb::kObserverServices), nullptr);
}

void* Entity::item_services() const {
    void* services = Rd<void*>(ptr_, OffOr({"C_BasePlayerPawn"}, "m_pItemServices", fb::kItemServices), nullptr);
    if (services && nl::mem::IsReadable(services, 0x60)) return services;
    return nullptr;
}

void* Entity::aim_punch_services() const {
    return nullptr; // field removed from current builds
}

void* Entity::game_scene_node() const {
    return Rd<void*>(ptr_, OffOr({"C_BaseEntity"}, "m_pGameSceneNode", fb::kSceneNode), nullptr);
}

void* Entity::collision() const {
    return Rd<void*>(ptr_, OffOr({"C_BaseEntity"}, "m_pCollision", fb::kCollision), nullptr);
}

void* Entity::render_component() const {
    return Rd<void*>(ptr_, OffOr({"C_BaseModelEntity"}, "m_CRenderComponent", fb::kRenderComp), nullptr);
}

void* Entity::light_component() const {
    return nullptr;
}

void* Entity::entity_identity() const {
    return Rd<void*>(ptr_, 0x10, nullptr);
}

void* Entity::owner() const {
    return Rd<void*>(ptr_, OffOr({"C_BaseEntity"}, "m_hOwnerEntity", fb::kOwner), nullptr);
}

void* Entity::active_weapon() const {
    void* services = weapon_services();
    if (!services || !nl::mem::IsReadable(services, 0x100)) return nullptr;
    const uint32_t off = OffOr({"CPlayer_WeaponServices"}, "m_hActiveWeapon", fb::kActiveWeapon);
    const uint32_t handle = Rd<uint32_t>(services, off, 0);
    if (handle && handle != 0xFFFFFFFFu) {
        if (void* weapon = Runtime::Instance().GetEntityByIndex(static_cast<int>(handle & 0x7FFF))) {
            return weapon;
        }
    }
    return nullptr;
}

void* Entity::world_to_screen(const Vec3& world, Vec2& screen) const {
    bool on_screen = false;
    screen = View::Instance().WorldToScreen(world, &on_screen);
    return on_screen ? ptr_ : nullptr;
}

EntityList& EntityList::Instance() {
    static EntityList list;
    return list;
}

bool EntityList::Resolve() {
    const bool ok = Runtime::Instance().Resolve();
    list_ = Runtime::Instance().entity_system();
    game_entity_system_ = list_;
    return ok;
}

Entity EntityList::Get(int index) const {
    return Entity{Runtime::Instance().GetEntityByIndex(index)};
}

Entity EntityList::LocalPlayer() const {
    return Entity{Runtime::Instance().local_pawn()};
}

Entity EntityList::LocalController() const {
    return Entity{Runtime::Instance().local_controller()};
}

int EntityList::HighestIndex() const {
    return Runtime::Instance().highest_entity_index();
}

int EntityList::MaxClients() const {
    return 64;
}

int EntityList::Count() const {
    int count = 0;
    for (int i = 1; i <= 64; ++i) {
        if (Runtime::Instance().GetEntityByIndex(i)) ++count;
    }
    return count;
}

} // namespace sdk
