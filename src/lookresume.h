// The look angles kept through a cutscene and taken up again at its end (aim.cpp's ResumeFrame): the check that decides it. Header only, no game memory
// and no Windows calls, so the tools run it as aim.cpp does (tools\lookresumetest.cpp).
//
// After every cutscene the look angles were forgotten (aim::Forget: written through The Great Destroyer's train jump, the game crashed) and looked for
// again from nothing: in the owner's Uprising and Swordbreaker of 2026-12-03 each scene's end was followed by 1.9 to 2.3 s of the game's view steered by
// the mouse, quick tries refused while the head and the stick moved, before the 0.49 s proof could run ("make it instant").
// Now the address written and matching the game's camera up to the scene is kept through it (the same soldier), and from the third picture after it,
// once the game has built a camera of its own since, the hand's look is written there again (that address's yaw and pitch alone, each over the value
// just read), mouse aim sending nothing and the stick taken directly, so the game's view moves by those writes alone. It counts as found once the game's
// camera has followed them: kFollowed builds on one of the last writes (the yaw within kStrict, the pitch within kPitchNear: the gun's raise after a
// scene), one of them kPower or more in yaw from where the scene left it (a copy of the slot, rebuilt by the game each tick, or one it no longer reads,
// passes every test of shape but never moves the camera), with at most one build off the writes and one write not kept. Otherwise undone where the
// last write still stands, within kCheckMost, and looked for as before. With the hand's yaw already within kPower of the scene's view there is nothing to
// tell the slot by: not tried (the quick try, the camera still and the pitch matching, proves it as before).
#pragma once

#include <cmath>
#include <cstdint>

namespace lookresume {

constexpr int kCalmPictures = 3;      // pictures in a row without a scene's evidence before the first write: its end known (2), the mod's last mouse moves landed
constexpr uint64_t kKeptFresh = 300;  // ms: the address kept at a scene only if written and matching the camera this lately
constexpr uint64_t kReadyMost = 150;  // ms after the scene's end to have made the first write, or as before
constexpr uint64_t kCheckMost = 400;  // ms from the first write to found, or undone (a proof alone takes 485)
constexpr uint64_t kNotYet = 100;     // ms after the first write: a build still at the scene's view is the game's tick not come yet, not a stray
constexpr float kPower = 0.02f;       // rad: the camera moved by the writes at least this far in yaw from where the scene left it (1.1 degrees)
constexpr float kKept = 0.009f;       // rad: the slot still holds the last write (the proof's: 0.3 of its nudge)
constexpr float kStrict = 0.01f;      // rad: a camera build on a write, in yaw (aimrules::kStrict)
constexpr float kPitchNear = 0.05f;   // rad: ... in pitch (aimrules::kNear: the gun's raise after a scene moves the camera's pitch by itself)
constexpr int kFollowed = 3;          // builds on the writes to count as found
constexpr int kWrites = 4;            // the last writes a build may come from (the game a tick or two behind)

inline float YawApart(float a, float b) {
    constexpr float kTwoPi = 6.28318531f;
    return std::fabs(std::remainder(a - b, kTwoPi));
}

// Worth trying: the hand's look this far in yaw from where the scene left the game's view.
inline bool HasPower(float yaw, float cameraYaw) {
    return std::isfinite(yaw + cameraYaw) && YawApart(yaw, cameraYaw) >= kPower;
}

struct Check {
    float camera0[2] = {};         // the camera as the scene left it (the newest build before the first write)
    float wrote[kWrites][2] = {};  // the last writes, newest first
    int writes = 0;
    uint64_t firstAt = 0;  // ms
    int followed = 0, strays = 0, misses = 0;
    bool power = false;
    float moved = 0.0f;  // the most a followed build moved from camera0 in yaw (rad, for the log)
};

enum class Step { kGoingOn, kFound, kFailed };

inline void Begin(Check& c, float cameraYaw, float cameraPitch, uint64_t now) {
    c = Check{};
    c.camera0[0] = cameraYaw, c.camera0[1] = cameraPitch;
    c.firstAt = now;
}

// A write made: the newest.
inline void Wrote(Check& c, float yaw, float pitch) {
    for (int k = kWrites - 1; k > 0; --k)
        c.wrote[k][0] = c.wrote[k - 1][0], c.wrote[k][1] = c.wrote[k - 1][1];
    c.wrote[0][0] = yaw, c.wrote[0][1] = pitch;
    c.writes = c.writes < kWrites ? c.writes + 1 : kWrites;
}

// A frame after a write: the slot as read before this frame's write, a new camera build if one came since the last frame (build), whether a round can
// fly, now (ms). why: the reason when it fails.
inline Step Note(Check& c, float slotYaw, float slotPitch, bool build, float cameraYaw, float cameraPitch, bool firing, uint64_t now, const char** why) {
    const auto fail = [why](const char* reason) {
        if (why)
            *why = reason;
        return Step::kFailed;
    };
    if (firing)
        return fail("firing");
    if (!c.writes)
        return fail("nothing written");
    if (!std::isfinite(slotYaw + slotPitch))
        return fail("the slot unreadable");
    // Kept: the slot still holds the last write. A copy is rebuilt by the game at its tick (30 a second): a second miss and it's one.
    if ((YawApart(slotYaw, c.wrote[0][0]) > kKept || std::fabs(slotPitch - c.wrote[0][1]) > kKept) && ++c.misses > 1)
        return fail("the writes not kept (a copy the game rebuilds, or its own turn)");
    if (build && std::isfinite(cameraYaw + cameraPitch)) {
        bool on = false;
        for (int k = 0; k < c.writes && !on; ++k)
            on = YawApart(cameraYaw, c.wrote[k][0]) <= kStrict && std::fabs(cameraPitch - c.wrote[k][1]) <= kPitchNear;
        if (on) {
            ++c.followed;
            const float moved = YawApart(cameraYaw, c.camera0[0]);
            c.moved = std::fmax(c.moved, moved);
            c.power = c.power || moved >= kPower;
        } else if (!(now - c.firstAt <= kNotYet && YawApart(cameraYaw, c.camera0[0]) <= kStrict) && ++c.strays > 1) {
            return fail("the game's view not on the writes");
        }
    }
    if (c.power && c.followed >= kFollowed)
        return Step::kFound;
    if (now - c.firstAt > kCheckMost)
        return fail("not followed in time");
    return Step::kGoingOn;
}

}  // namespace lookresume
