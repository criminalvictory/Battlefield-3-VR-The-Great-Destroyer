#pragma once
// The left stick's walk turned to where the head looks (xr_runtime.cpp feeds input::SetMoveTurn by it each frame; tools/walkgaptest.cpp replays the
// logs' gaps through it). Header only, no game.
//
// The game walks along its own facing; input.cpp turns the stick by the turn given (inputrules::GameMove: positive to the left, OpenXR's way), so the
// walk goes along the game's facing less it (BF3's yaw, growing turning right). The head looks along the picture's body less the head's yaw (camera.cpp:
// shown = body - head). So the walk goes where the head looks with turn = head - (body - facing).
//
// With the look angles written (aim.cpp found them and writes them each frame, or a gun's seat), the game's facing is the yaw written, which is the body
// less the hand's yaw the picture takes out: turn = head - hand, as it has always been (the owner's walk, kept bit for bit).
//
// Without them (mouse aim steering the game's view toward the gun until the look is found again, a scripted moment, a scene) the walk went by the yaw the
// mod meant the game to face: mouse aim's (head - hand) or the yaw the picture held out of the game's camera (head - held). Where the game didn't face it,
// the walk was turned by the difference: a player on Semper Fidelis's train (release 0.1.18, a Quest 3 through VDXR, 2026-12-03) walked about 90 degrees
// off for the 1 min 45 s after the climb-out scene until the look was found again ("only by standing sideways can i move"). Now the game's own facing is
// read there: the weapon camera as the game wrote it (camera::GameWeaponAngles, fresh within 200 ms), the camera the look angles build, so whatever the
// game did (mouse aim not followed, a scene's facing left behind, a hold for the search's nudges) the walk goes where the head looks. Not readable, or
// no picture body yet: as before.

#include <cmath>

namespace walkturn {

constexpr float kTwoPi = 6.28318530717958647692f;

// What one frame's walk turn is made from. Yaws in radians: head and hand OpenXR's (left positive), body and the game's facing BF3's (right positive).
struct Frame {
    float head = 0.0f;      // the head's yaw (xr_runtime.cpp's LookAngles of the facing pose)
    bool look = false;      // a look yaw this frame (aim::LookYaw: written, or mouse aim's; a gun's seat)
    bool written = false;   // ... the look angles themselves written (aim::LookWritten), or a gun's seat
    float hand = 0.0f;      // the hand's yaw the picture takes out with a look yaw (s_facingYaw: held through a nudge)
    float held = 0.0f;      // the yaw the picture holds out of the game's camera while it follows it (s_heldYaw)
    bool haveBody = false;  // the picture's body known this frame (s_haveBody, and with no look yaw a fresh picture)
    float body = 0.0f;      // ... the game yaw the room's straight ahead shows (s_body)
    bool haveGame = false;  // the game's own facing read: the weapon camera as the game wrote it, fresh (camera::GameWeaponAngles)
    float game = 0.0f;      // ... its yaw
};

// The walk's turn as it was before 2026-12-03 (every frame, look written or not).
inline float Before(const Frame& f) {
    return std::remainder(f.head - (f.look ? f.hand : f.held), kTwoPi);
}

// Whether this frame's walk goes by the game's own facing: mouse aim's yaw (a look yaw, not written), the facing and the picture's body known and
// finite. A scripted moment, a scene or a seat with no look yaw keep the old turn (head - held) bit for bit: there the shown camera may not be the
// weapon camera, and the look may still be known.
inline bool ByGame(const Frame& f) {
    return f.look && !f.written && f.haveBody && f.haveGame && std::isfinite(f.body) && std::isfinite(f.game) && std::isfinite(f.head);
}

// The walk's turn (radians, left positive) for input::SetMoveTurn.
inline float Turn(const Frame& f) {
    if (!ByGame(f))
        return Before(f);
    return std::remainder(f.head - (f.body - f.game), kTwoPi);
}

// Where the walk goes in the game (BF3's yaw) for a turn, the game facing `facing` (the real one: tools/walkgaptest.cpp's), and where the head looks.
inline float WalkLine(float facing, float turn) {
    return facing - turn;
}
inline float HeadLine(float body, float head) {
    return body - head;
}
// Radians between two of BF3's yaws, 0 to pi.
inline float Apart(float a, float b) {
    return std::fabs(std::remainder(a - b, kTwoPi));
}

}  // namespace walkturn
