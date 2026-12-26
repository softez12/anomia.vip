// Reconstructed debug logging for the rage subsystem.
// Addresses:
//   0x18046e7d0  init wl_shots.log
//   0x18046ea40  F line (shot snapshot)
//   0x18046f600  R line (shot result)
//   0x18046fbd0  init wl_rage.log
//   0x18046fd70  why line (exit reason)
//   0x180470370  shot line
//   0x18043de90  tier0 thread pool lookup

#include "rage_types.h"

#include <cstdarg>
#include <cstdio>
#include <string>

namespace nl::rage::log {

constexpr const char* kRageLogName = "wl_rage.log";
constexpr const char* kShotsLogName = "wl_shots.log";
constexpr const char* kLegitLogName = "wl_legit.log";
constexpr std::size_t kLogCap = 2 * 1024 * 1024;

constexpr const char* kRageHeader =
    "# wl_rage.log (new session)\n"
    "# cmd tick v fl tgt2 aa=gnd|user gate=<quick stop pre-pass exit> "
    "P[v dt ready gnd] Pw[z m cone]=<P zoom, weapon mode, inaccuracy+spread> "
    "r3=<R3 best hc/needed dmg=dmg/min> es=<early stop ran> "
    "W0=(fwd,left by=basis yaw vy=view yaw n=steps) W1=(fwd,left by n) "
    "qs=<quick scope exit> Q[v dt] Qw[z m cone] hc=<best/needed> "
    "enc=(fwd,left steps move_steps) wpn=<item def> "
    "L[z=zoom m=mode sc=scoped rz=resume zoom]\n"
    "# shot cmd target code reason hg=<aimed hitgroup>/<hurt hitgroup> hc dmg hurt partial\n"
    "# why <exit> (x<repeats>, a changed exit or every 64th repeat is written) "
    "cmd tb=<tick base+subtick> st=<Selftrack> lim=<Limiters> rp=<forced re-prediction this cmd> "
    "next=<next primary attack> ring=<shoot positions> [<oldest>..<newest>] "
    "off=<W+0x40C ticks> org=<origins> {d=<|origin - snapshot eye|> t=<shot stamp> "
    "src=<1 ring, 0 snapshot eye> p=<permission> h=<history level>} "
    "jobs best dmg=<dmg/required> hc=<hit chance/needed> o=<origin index> xh=<on crosshair>\n"
    "# why exits: not_ready no_attack no_target low_damage low_hitchance kill_delay "
    "reaction_time aim_fov delay_shot reselect_empty target_slot seeded_miss solve_failed shot; "
    "rage: no_record (cmd-1 record missing after the forced re-prediction) "
    "flags_0x20 (record m_fFlags & 0x20, skipped like NL 0x5c546e) no_weapon\n";

constexpr const char* kShotsHeader =
    "# wl_shots.log (one F line per fired rage gun shot, one R line when it is resolved; same cmd)\n"
    "# F cmd | snap rec|pred (record tick, pred = status <= 1 or forced re-prediction of cmd - 1, "
    "live m_nTickBase, |live eye - record eye|, game ran this cmd already) | "
    "tb local tickbase / record tick | stepped tb | T stamp of the origin [perm] | "
    "off W+0x40C s (ticks) | q = T - off (ring query) covered 0 snapshot eye / 1 ring | "
    "ring n [oldest .. newest] (server-equivalent) game n oldest (the client's own ring) | "
    "org origin used | old eye with off 0 (d) | end stepped eye (d) | base command-snapshot eye (d) | "
    "live eye at createmove (d) | snap origin / velocity (stepped) | "
    "hist idx/count player tick+frac render tick+frac attack1/attack2 | tgt record tick hg dmg\n"
    "# R cmd | status | impacts n | proj |proj - origin| moved 0/1 | "
    "perp distance of org / old / end / base / live to the impact line | hurt hg dmg | reason\n";

constexpr const char* kShotLine =
    "shot cmd=%d target=%d code=%d reason=\"%s\" hg=%d/%d hc=%.3f dmg=%.1f hurt=%d partial=%d";

constexpr const char* kWhyLine =
    "cmd=%d tick=%d v=%.1f fl=0x%X tgt2=%.1f aa=%s gate=%s";

constexpr const char* kFLines[] = {
    "F %d | snap %s rec %d live %d dlive %.2f ran %d | tb %d/%d | stepped tb %d | "
    "T %d+%.4f%s | off %.5f s (%.3f t) | q %.3f covered %d | ring %s | "
    "org %.2f %.2f %.2f | old %.2f %.2f %.2f (%.2f) | end %.2f %.2f %.2f (%.2f) | "
    "base %.2f %.2f %.2f (%.2f) | live %.2f %.2f %.2f (%.2f)%s | "
    "snap o %.2f %.2f %.2f v %.1f %.1f %.1f | hist %s | tgt %d rec %d+%.3f hg %d dmg %.0f",
};

constexpr const char* kRLines[] = {
    "R %d | status %d | impacts %d | proj %.2f %.2f %.2f d %.3f moved %d | %s | "
    "hurt hg %d dmg %d | %s",
};

constexpr const char* kMissReasons[] = {
    "unknown",
    "prediction error",
    "shootpos misprediction",
    "hitchance misprediction",
    "spread",
    "lagcomp misprediction",
    "lagcomp failure",
    "occlusion",
    "extrapolation",
    "death",
    "player death",
    "event timeout",
    "unregistered shot",
    "damage rejection",
};

// Gate enum from 0x18046fd70 (DAT_180c8afa5).
const char* gate_name(int32_t gate) {
    switch (gate) {
    case 0: return "none";
    case 1: return "shot";
    case 2: return "off";
    case 3: return "slow_air";
    case 4: return "slow_gnd";
    case 5: return "ducked";
    case 6: return "no_ticks";
    case 7: return "p_fast";
    case 8: return "p_notready";
    case 9: return "air_off";
    case 10: return "land_off";
    case 11: return "no_target";
    case 12: return "delay";
    case 13: return "STOP";
    default: return "?";
    }
}

// Quick-scope enum from 0x18046fd70 (DAT_180c8afe8).
const char* quick_scope_name(int32_t qs) {
    switch (qs) {
    case 0: return "none";
    case 1: return "off";
    case 2: return "not_ready";
    case 3: return "no_target";
    case 4: return "low_hc";
    case 5: return "PRESS";
    default: return "?";
    }
}

const char* exit_reason_name(RageExitReason reason) {
    switch (reason) {
    case RageExitReason::NotReady: return "not_ready";
    case RageExitReason::NoAttack: return "no_attack";
    case RageExitReason::NoTarget: return "no_target";
    case RageExitReason::LowDamage: return "low_damage";
    case RageExitReason::LowHitchance: return "low_hitchance";
    case RageExitReason::KillDelay: return "kill_delay";
    case RageExitReason::ReactionTime: return "reaction_time";
    case RageExitReason::AimFov: return "aim_fov";
    case RageExitReason::DelayShot: return "delay_shot";
    case RageExitReason::ReselectEmpty: return "reselect_empty";
    case RageExitReason::TargetSlot: return "target_slot";
    case RageExitReason::SeededMiss: return "seeded_miss";
    case RageExitReason::SolveFailed: return "solve_failed";
    case RageExitReason::Shot: return "shot";
    case RageExitReason::NoRecord: return "no_record";
    case RageExitReason::Flags0x20: return "flags_0x20";
    case RageExitReason::NoWeapon: return "no_weapon";
    default: return "none";
    }
}

const char* miss_reason_name(int32_t code) {
    if (code < 0 || code >= static_cast<int32_t>(sizeof(kMissReasons) / sizeof(kMissReasons[0]))) {
        return "unknown";
    }
    return kMissReasons[code];
}

} // namespace nl::rage::log
