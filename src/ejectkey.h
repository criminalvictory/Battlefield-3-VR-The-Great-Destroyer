#pragma once
// The Steam Frame's left D-pad right as X (input.cpp), for the rifle held by the left hand on its pistol grip: the magazine
// button under the thumb of the hand on the trigger (the user, 2026-11-12: "the best way to eject would probably be right
// d-pad"). Whether a press counts is judged on the frame it goes down and kept until it's let go, so the gun changing hands
// during a press never starts or cuts one. Pure, header only (tools/grasptest.cpp checks it).
// The same for the right A on the controllers whose right hand has only A and B (the Touch family: Quest 2, 3 and Pro; the Valve Index):
// with the gun in the right hand by its pistol grip, A is the magazine button under its thumb (the owner, 2026-12-03, on a Quest Pro) (StepA).
// A never jumps, on any controller, in any state (the owner, 2026-12-03 evening: "The jump button's only the joystick"): every other press of A
// does nothing. The jump is the right stick's click alone (inputrules::StepClick; on the Vive's wands the right trackpad's middle, the same click),
// and the grips' quick-time presses of Space: JumpMappingDown, which has no A to read.

namespace ejectkey {

// build\freehands.txt "dpadeject N": 0 the D-pad's right does nothing; 1 (the default, and any other number) X's job with the
// gun in the left hand by its pistol grip; 2 X's job whoever holds the gun (also with it lying: X's pickup hold).
constexpr int kOff = 0, kLeftGrip = 1, kAnyHold = 2;

struct State {
    bool down = false;    // the D-pad's right held last frame
    bool counts = false;  // ... and that press counts as X
};

struct Out {
    bool press = false;   // held this frame and counting: OR-ed into X
    bool edge = false;    // went down this frame (judged now)
    bool counts = false;  // the press under way (or just let go) counts
    bool letGo = false;   // let go this frame (counts: whether the press that ended counted)
};

// dpad: the D-pad's right held this frame (the controller's, or a test round's); mode: "dpadeject"; gripHand: the hand on the
// gun's pistol grip (hands::GripHand: 0 the left, 1 the right, -1 nobody: lying, gliding into a hand, held by a handguard alone).
inline Out Step(State& s, bool dpad, int mode, int gripHand) {
    Out o;
    if (dpad && !s.down) {
        o.edge = true;
        s.counts = mode == kAnyHold || (mode != kOff && gripHand == 0);
    }
    o.letGo = !dpad && s.down;
    o.counts = s.counts;
    o.press = dpad && s.counts;
    if (!dpad)
        s.counts = false;
    s.down = dpad;
    return o;
}

// The right A as X (input.cpp): on the Touch family and the Index (abProfile: the right hand's profile in use), with build\freehands.txt's "aeject"
// on (the default; "aeject 0" off), free hands awake (a profiled gun in hand: hands::GripHandAwake, -1 while dormant), and the gun in the right hand by its pistol grip (gripHand 1), a press of A going down with no
// quick-time prompt up (qte: a key awaited, a fist fight's guard) and the player on foot (elsewhere: a gun's or a vehicle's seat) is X's: its press
// each frame it's held (OR-ed into X). Any other A does nothing. Judged as it goes down and kept until it's let go, as Step.
// The hand on the pistol grip as A takes it (hands::GripHandAwake): gripHand only while free hands are awake this frame (fresh: a profiled gun in hand)
// and the gun is not put away; otherwise -1, so A does nothing (dormant free hands report 1 for the game's own right trigger: empty hands, the knife, a
// gun with no profile, a launcher, the train pistol).
inline int AGripHand(bool awake, bool stowed, int gripHand) {
    return awake && !stowed ? gripHand : -1;
}

inline bool ACounts(bool on, bool abProfile, int gripHand, bool qte, bool elsewhere) {
    return on && abProfile && gripHand == 1 && !qte && !elsewhere;
}

inline Out StepA(State& s, bool a, bool on, bool abProfile, int gripHand, bool qte, bool elsewhere) {
    Out o;
    if (a && !s.down) {
        o.edge = true;
        s.counts = ACounts(on, abProfile, gripHand, qte, elsewhere);
    }
    o.letGo = !a && s.down;
    o.counts = s.counts;
    o.press = a && s.counts;
    if (!a)
        s.counts = false;
    s.down = a;
    return o;
}

// The jump mapping's own down this frame (input.cpp's Sync; Space, or the player's jump key through keybind.h), before the grips' quick-time presses
// of Space (QteButton, past every rule of play): the right stick's short click's timed press (stickJump: g_stickJumpUntil not yet reached), never in a
// gun's seat (mountseat's quiet list). A is no input here: whatever A does (StepA), it can't press the jump.
inline bool JumpMappingDown(bool stickJump, bool seated) {
    return stickJump && !seated;
}

}  // namespace ejectkey
