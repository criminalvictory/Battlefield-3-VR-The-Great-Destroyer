// A gun's first draw in a launch, before its arms' rest is kept (skin.cpp's g_rigFrozen, 2.25 s on the Mk11): are the game's hands still on it yet?
// As a gun comes into the game's hands it plays its raise, its hands moving over the gun for most of a second. The owner's Mk11 (Operation Swordbreaker,
// 2026-12-03, the right hand drawing it from the left shoulder): "It only ever bugs the first time": with nothing kept for it yet, the right glove waited
// as a fist for 4 frames, then jumped onto the game's grip in one, and it and the left glove on the front grip rode the raise till the rest was kept.
// Now the gloves stay the player's own till the game's hands are on the gun, then ease onto them as on any later draw:
//   at its grips: both of the game's palms within kHome of where they rest on it (a measured gun's row, a rest learned in play: heldpalms.h, the
//   launcher's usual hold; skin.cpp's RigSettleRest) for kHomeFor, paused or not (its raise is over: what's left of it is under kHome);
//   or, with no rest known for it or the palms away from it, both within kStill of one place on the gun's frame for kStillFor (not a paused game's).
// The owner's Mk11 again (Operation Swordbreaker, 2026-12-03 22:53:28, build\bf3vr.log): "His hand kind of hovers on the MK11 when I drawed it for the
// first time." Its palms were within a centimetre of one place 0.57 s after the draw (heldpalms.h took them as its rest 1 s later, 1 mm from its row's),
// but not within 5 mm of one place for 300 ms till 3.9 s after it: walking and turning sway the game's hands on the gun by more. Its row's rest was known
// all along: at its grips for kHomeFor is enough.
// Settled stays so for that gun (RigFor: Forget); still is this frame's.
// Header only, no game memory and no Windows calls, so the tools run it as skin.cpp does (tools\rigsettletest.cpp).
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>

namespace rigsettle {

constexpr float kStill = 0.005f;     // m: each hand within this of where it stayed
constexpr uint64_t kStillFor = 300;  // ms
constexpr float kHome = 0.015f;      // m: each palm within this of where it rests on the gun
constexpr uint64_t kHomeFor = 100;   // ms

struct State {
    float at[2][3] = {};    // where the game's right palm and left palm have stayed since `since`, on the gun's frame
    uint64_t since = 0;     // ms; 0: no stay begun
    uint64_t homeSince = 0; // ms; 0: not both at the rest now
    uint64_t begun = 0;     // ms: the first frame seen of this gun's hands (Forget)
    bool still = false;     // this frame: at its grips for kHomeFor, or stayed for kStillFor
    bool settled = false;   // still once since this gun came into the hands
    bool byHome = false;    // settled at its grips (kHomeFor), not by a stay of kStillFor
};

inline float Apart(const float* a, const float* b) {
    const float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return std::sqrt(x * x + y * y + z * z);
}

// This frame's right palm and left palm (points on the gun's frame), now in ms, whether the game's paused (drawn bit for bit the same: no stay counts),
// and where the palms rest on the gun, right and left (null: none known). True while settled.
inline bool Note(State& s, const float* right, const float* left, uint64_t now, bool paused, const float* restRight = nullptr,
                 const float* restLeft = nullptr) {
    if (!std::isfinite(right[0] + right[1] + right[2] + left[0] + left[1] + left[2])) {
        s.still = false;
        s.since = 0;
        s.homeSince = 0;
        return s.settled;
    }
    const uint64_t stamp = now ? now : 1;
    if (!s.begun)
        s.begun = stamp;
    // At its grips: both palms within kHome of their rest, for kHomeFor.
    const bool home = restRight && restLeft && std::isfinite(restRight[0] + restRight[1] + restRight[2] + restLeft[0] + restLeft[1] + restLeft[2]) &&
                      Apart(right, restRight) <= kHome && Apart(left, restLeft) <= kHome;
    s.homeSince = !home ? 0 : s.homeSince ? s.homeSince : stamp;
    const bool atGrips = home && now - s.homeSince >= kHomeFor;
    bool stayed = false;
    if (paused || !s.since || Apart(right, s.at[0]) > kStill || Apart(left, s.at[1]) > kStill) {
        std::memcpy(s.at[0], right, sizeof(s.at[0]));
        std::memcpy(s.at[1], left, sizeof(s.at[1]));
        s.since = paused ? 0 : stamp;
    } else {
        stayed = now - s.since >= kStillFor;
    }
    s.still = stayed || atGrips;
    if (s.still && !s.settled)
        s.byHome = !stayed;
    s.settled = s.settled || s.still;
    return s.settled;
}

// The palms' distance from their rest (mm, right and left; -1 with none known), for the log.
inline void FromRest(const float* right, const float* left, const float* restRight, const float* restLeft, float* mm) {
    mm[0] = restRight ? Apart(right, restRight) * 1000.0f : -1.0f;
    mm[1] = restLeft ? Apart(left, restLeft) * 1000.0f : -1.0f;
}

// Another gun in hand: nothing seen of it yet.
inline void Forget(State& s) {
    s = State{};
}

}  // namespace rigsettle
