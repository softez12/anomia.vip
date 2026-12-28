#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "hooks/create_move.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "core/memory.hpp"
#include "antiaim/antiaim.hpp"
#include "menu/binds.hpp"
#include "misc/misc.hpp"
#include "movement/movement.hpp"
#include "rage/ragebot.hpp"
#include "sdk/runtime.hpp"
#include "sdk/view.hpp"
#include "visuals/visuals.hpp"
#include <algorithm>
#include <cmath>

namespace nl::hooks {

namespace {

using CreateMoveFn = void(__fastcall*)(void*, int, bool);

CreateMoveFn g_original = nullptr;
CreateMoveHook* g_hook = nullptr;
sdk::Runtime* g_runtime = nullptr;

// Usercmd button bits as used by the feature modules.
constexpr int kInAttack = 1 << 0;
constexpr int kInJump = 1 << 1;
constexpr int kInDuck = 1 << 2;
constexpr int kInForward = 1 << 3;
constexpr int kInBack = 1 << 4;
constexpr int kInUse = 1 << 5;
constexpr int kInMoveLeft = 1 << 9;
constexpr int kInMoveRight = 1 << 10;
constexpr int kInReload = 1 << 11;

bool KeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

// Buttons the player is physically holding right now.
int SeedButtons() {
    int buttons = 0;
    if (KeyDown(VK_LBUTTON)) buttons |= kInAttack;
    if (KeyDown(VK_SPACE)) buttons |= kInJump;
    if (KeyDown(VK_LCONTROL) || KeyDown(VK_RCONTROL)) buttons |= kInDuck;
    if (KeyDown('W')) buttons |= kInForward;
    if (KeyDown('S')) buttons |= kInBack;
    if (KeyDown('E')) buttons |= kInUse;
    if (KeyDown('A')) buttons |= kInMoveLeft;
    if (KeyDown('D')) buttons |= kInMoveRight;
    if (KeyDown('R')) buttons |= kInReload;
    return buttons;
}

void SendKey(WORD vk, bool down) {
    INPUT in{};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    in.ki.dwFlags = down ? 0 : KEYEVENTF_KEYUP;
    SendInput(1, &in, sizeof(in));
}

void SendMouseLeft(bool down) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = down ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP;
    SendInput(1, &in, sizeof(in));
}

// Tracked space state for bunnyhop: press-and-hold (not a same-tick pulse,
// which polling-style input sampling can miss entirely) and only release
// what WE pressed - never the player's own physical space hold.
bool g_we_hold_space = false;
volatile long g_tick_faults = 0;
void SetSpaceHeld(bool held) {
    if (held && !g_we_hold_space && !KeyDown(VK_SPACE)) {
        SendKey(VK_SPACE, true);
        g_we_hold_space = true;
    } else if (!held && g_we_hold_space) {
        SendKey(VK_SPACE, false);
        g_we_hold_space = false;
    }
}

// Apply the feature-modified mirror back to real input. Buttons are synced
// against the physically-held state; jump is pulsed (edge-triggered in the
// engine). Movement vectors written by features have no build-independent
// channel to the engine command, so only buttons + view angles are applied.
void ApplyButtons(int desired, int physical) {
    auto sync_key = [&](int bit, WORD vk) {
        const bool want = (desired & bit) != 0;
        const bool have = (physical & bit) != 0;
        if (want != have) SendKey(vk, want);
    };
    sync_key(kInDuck, VK_CONTROL);
    sync_key(kInForward, 'W');
    sync_key(kInBack, 'S');
    sync_key(kInUse, 'E');
    sync_key(kInMoveLeft, 'A');
    sync_key(kInMoveRight, 'D');
    sync_key(kInReload, 'R');

    const bool want_attack = (desired & kInAttack) != 0;
    const bool have_attack = (physical & kInAttack) != 0;
    if (want_attack != have_attack) SendMouseLeft(want_attack);

    // Jump: tracked hold while the feature wants it (grounded frames),
    // released when airborne. A down+up pulse within one tick can be
    // missed by polling input sampling - a held key cannot.
    (void)physical;
    SetSpaceHeld((desired & kInJump) != 0);
}

float NormalizeYaw(float yaw) {
    while (yaw > 180.f) yaw -= 360.f;
    while (yaw < -180.f) yaw += 360.f;
    return yaw;
}

void __fastcall HookedCreateMove(void* input, int slot, bool active) {
    // The engine must run its own CreateMove first (creates the command).
    if (g_original) g_original(input, slot, active);
    RunFeatureTick();
}

} // namespace

void RunFeatureTickBody() {
    auto& runtime = sdk::Runtime::Instance();
    if (!runtime.UpdateFrame()) return;

    auto& frame = Globals::Frame();
    menu::Binds::Instance().Update();

    // Seed the feature mirror from the live state.
    static sdk::CUserCmd mirror;
    const QAngle seed_angles = runtime.view_angles();
    const int seed_buttons = SeedButtons();
    mirror = sdk::CUserCmd{};
    mirror.view_angles = seed_angles;
    mirror.buttons = seed_buttons;
    mirror.tick_count = frame.tick;
    mirror.command_number = frame.tick;

    CreateMoveHook::Instance().OnCreateMove(&mirror);

    // Sanitize feature output before applying anything.
    auto& hook = CreateMoveHook::Instance();
    hook.SanitizeVec(mirror.forward_move, 450.f);
    hook.SanitizeVec(mirror.left_move, 450.f);
    hook.SanitizeVec(mirror.up_move, 450.f);
    mirror.view_angles.pitch = std::clamp(mirror.view_angles.pitch, -89.f, 89.f);
    if (!std::isfinite(mirror.view_angles.yaw)) mirror.view_angles.yaw = seed_angles.yaw;
    mirror.view_angles.yaw = NormalizeYaw(mirror.view_angles.yaw);
    mirror.view_angles.roll = 0.f;

    ApplyButtons(mirror.buttons, seed_buttons);

    // Direct bunnyhop: if the feature is on and we're grounded, pulse jump
    // immediately. Belt-and-suspenders next to Movement::RunBunnyhop so a
    // mirror/button-sync quirk can never silently eat the jump.
    {
        auto& cfg2 = Config::Instance();
        const bool want_bhop = cfg2.GetBool(cfg::keys::kMovementBunnyhop, false) && frame.alive &&
                               frame.on_ground;
        SetSpaceHeld(want_bhop);
    }

    // View angles: apply the aim delta as relative mouse motion. Skipped
    // while antiaim is enabled — its angles are meant to be fake-only and
    // rotating the real view would just spin the camera.
    auto& cfg = Config::Instance();
    if (!cfg.GetBool(cfg::keys::kAntiaimEnabled, false)) {
        const float dyaw = NormalizeYaw(mirror.view_angles.yaw - seed_angles.yaw);
        const float dpitch = mirror.view_angles.pitch - seed_angles.pitch;
        if (std::fabs(dyaw) > 0.01f || std::fabs(dpitch) > 0.01f) {
            sdk::View::Instance().SetViewAngles(mirror.view_angles);
        }
    }
}

// Crash-proof entry point: feature code reads live game memory, so an
// unexpected bad pointer must never take CS2 down with it. One fault
// disables the tick for the rest of the session (and logs it).
long FeatureTickFaults() {
    return g_tick_faults;
}

void RunFeatureTick() {
    static volatile long s_last_ms = 0;
    static volatile long s_skip_until_ms = 0;
    static volatile long& s_faults = g_tick_faults;
    static volatile long s_last_heartbeat_ms = 0;
    const long now = static_cast<long>(GetTickCount());
    if (now < s_skip_until_ms) return; // backing off after a fault
    if (now - s_last_ms < 33) return; // ~30 Hz: heavy entity scans at 125 Hz caused the lag
    s_last_ms = now;
    __try {
        RunFeatureTickBody();
        s_faults = 0; // healthy tick: forgive earlier faults
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++s_faults;
        s_skip_until_ms = now + 2000;
        Log::Error("error", "feature tick faulted (0x%08lx) fault #%ld - retry in 2s",
                   GetExceptionCode(), s_faults);
    }
    // Heartbeat for diagnosis: what the tick actually sees right now.
    if (now - s_last_heartbeat_ms >= 5000) {
        s_last_heartbeat_ms = now;
        auto& runtime = sdk::Runtime::Instance();
        const auto& frame = Globals::Frame();
        Log::Info("runtime",
                  "heartbeat | resolved=%d pawn=%p ctrl=%p in_game=%d alive=%d hp=%d flags=0x%x "
                  "vel=%.1f faults=%ld",
                  runtime.resolved() ? 1 : 0, runtime.local_pawn(), runtime.local_controller(),
                  frame.in_game ? 1 : 0, frame.alive ? 1 : 0, frame.local_health, frame.flags,
                  frame.velocity, s_faults);
    }
}

CreateMoveHook& CreateMoveHook::Instance() {
    static CreateMoveHook hook;
    return hook;
}

bool CreateMoveHook::Install() {
    if (installed_) return true;

    auto& runtime = sdk::Runtime::Instance();
    if (!runtime.Resolve() || !runtime.csgo_input() ||
        !nl::mem::IsReadable(runtime.csgo_input(), sizeof(void*))) {
        Log::Info("hooks", "[hooks] CreateMove deferred — CCSGOInput not ready yet");
        return false;
    }

    g_runtime = &runtime;
    g_hook = this;

    hook_ = std::make_unique<Hook>();
    if (!hook_->InstallVTable(runtime.csgo_input(), kCreateMoveIndex,
                               reinterpret_cast<void*>(&HookedCreateMove), "CreateMove")) {
        Log::Error("hooks", "CreateMove vtable hook failed (index %u)", kCreateMoveIndex);
        hook_.reset();
        return false;
    }
    g_original = reinterpret_cast<CreateMoveFn>(hook_->original());

    installed_ = true;
    Log::Info("hooks", "[hooks] CreateMove installed | input=%p index=%u original=%p",
              runtime.csgo_input(), kCreateMoveIndex, reinterpret_cast<void*>(g_original));
    return true;
}

void CreateMoveHook::Remove() {
    if (hook_) {
        hook_->Remove();
        hook_.reset();
    }
    g_original = nullptr;
    installed_ = false;
}

void CreateMoveHook::OnCreateMove(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& frame = Globals::Frame();
    frame.cmd_number = cmd->command_number;
    frame.tick = cmd->tick_count;
    frame.view_angles = cmd->view_angles;

    features::Ragebot::Instance().Run(cmd);
    features::Antiaim::Instance().Run(cmd);
    features::Movement::Instance().Run(cmd);
    features::Misc::Instance().Run(cmd);
    features::Visuals::Instance().Run();
}

void CreateMoveHook::SanitizeVec(Vec3& v, float max_abs) {
    if (!std::isfinite(v.x)) v.x = 0.f;
    if (!std::isfinite(v.y)) v.y = 0.f;
    if (!std::isfinite(v.z)) v.z = 0.f;
    v.x = std::clamp(v.x, -max_abs, max_abs);
    v.y = std::clamp(v.y, -max_abs, max_abs);
    v.z = std::clamp(v.z, -max_abs, max_abs);
}

} // namespace nl::hooks
