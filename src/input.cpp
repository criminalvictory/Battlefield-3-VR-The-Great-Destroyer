// Motion controllers through OpenXR actions. The right controller's aim pose steers the
// player's look angles (see aim.cpp); its buttons and sticks are injected into BF3 as the
// keyboard and mouse input the game already understands.

#include "input.h"
#include "launchreport.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#include "aim.h"
#include "ammo.h"
#include "camera.h"
#include "config.h"
#include "ejectkey.h"
#include "freetune.h"
#include "gamebuild.h"
#include "god.h"
#include "grenades.h"
#include "hands.h"
#include "heldkeys.h"
#include "inputrules.h"
#include "keybindfile.h"
#include "knifeprompt.h"
#include "kniferows.h"
#include "knifeswing.h"
#include "m320.h"
#include "headmove.h"
#include "log.h"
#include "mountseat.h"
#include "pad.h"
#include "pausemenu.h"
#include "pickups.h"
#include "poseread.h"
#include "pouch.h"
#include "qte.h"
#include "qtefight.h"
#include "qtewatch.h"
#include "recoilguns.h"
#include "reload.h"
#include "skin.h"
#include "slotkeys.h"
#include "sounds.h"
#include "stance.h"
#include "tracking.h"
#include "usepoint.h"
#include "window.h"
#include "xr_runtime.h"
#include "xrprofiles.h"

namespace {

XrInstance g_instance = XR_NULL_HANDLE;
XrActionSet g_set = XR_NULL_HANDLE;
XrAction g_aim = XR_NULL_HANDLE;
XrAction g_fire = XR_NULL_HANDLE;
XrAction g_ads = XR_NULL_HANDLE;
// The game's grenade (G). Not bound to anything for now: it was on the right grip, which threw a
// grenade when squeezed while holding the gun; the right grip is for holding the gun (user,
// 2026-10-31). A grenade gets its own gesture later.
XrAction g_grenade = XR_NULL_HANDLE;
XrAction g_move = XR_NULL_HANDLE;
XrAction g_turn = XR_NULL_HANDLE;
XrAction g_jump = XR_NULL_HANDLE;
XrAction g_crouch = XR_NULL_HANDLE;
XrAction g_reload = XR_NULL_HANDLE;
XrAction g_selectLauncher = XR_NULL_HANDLE;  // key 4: the launcher (slot 5) on the rifle mission
XrAction g_selectRifle = XR_NULL_HANDLE;     // key 1: the primary
XrAction g_selectSwap = XR_NULL_HANDLE;      // Touch has one free button: it goes between the two
// The Frame's left D-pad right: X with the gun in the left hand by its pistol grip (ejectkey.h). Bound only on the Frame (a try that
// takes it: g_ejectBound); anywhere else it reads false.
XrAction g_ejectLeft = XR_NULL_HANDLE;
bool g_ejectBound = false;
XrAction g_use = XR_NULL_HANDLE;
XrAction g_sprint = XR_NULL_HANDLE;
XrSpace g_aimSpace = XR_NULL_HANDLE;
// Both hands' grip poses (left 0, right 1), for drawing the hands where the controllers are.
XrAction g_hand = XR_NULL_HANDLE;
// Both hands' aim poses (the other controllers' profiles bind it: xrprofiles.h), for a grip the runtime doesn't give while it gives that
// controller's aim: the grip's place from the aim (Sync; the right hand's from g_aim on every profile). Null if the runtime wouldn't make it.
XrAction g_aimHand = XR_NULL_HANDLE;
XrSpace g_aimHandSpaces[2] = {};
// Each hand's grip this frame came from its aim (not learned from, LearnAimToGrip); said once a run each.
bool g_gripFromAim[2] = {};
bool g_gripFromAimSaid[2] = {};
// The right hand's aim as located this frame (Sync), its flags 0 when it wasn't.
XrSpaceLocationFlags g_aimFlags = 0;
// The left grip, squeezed: the left glove's middle, ring and little fingers curl (its trigger, aim
// down sights, curls the index finger). The Steam Frame's left View button: lines the left glove
// up with the hand.
XrAction g_squeeze = XR_NULL_HANDLE;
XrAction g_calibrate = XR_NULL_HANDLE;
// The left thumb resting on the stick: the glove's thumb folds in.
XrAction g_thumbTouch = XR_NULL_HANDLE;
// Free hands: the right grip, squeezed, holds the gun (let go, the gun stays only in a hand on its handguard, else it falls), and with
// the right thumb on its stick they move the free right glove's fingers, as the left's do the left's. Actions of their own: g_squeeze
// stays the left's alone (one action on both hands, read without a hand, would give the left the right's squeeze). Null if a runtime
// wouldn't make them: then nothing's bound to them and the gun never leaves the right hand.
XrAction g_squeezeRight = XR_NULL_HANDLE;
XrAction g_thumbTouchRight = XR_NULL_HANDLE;
// The buzz in each hand (Buzz: recoil's pulse a shot): an output action for each, bound to that hand's haptic in every profile that takes
// it (Suggest tries each profile with them first, then as it always was without). Null if the runtime wouldn't make them: nothing buzzes.
// The session they go through (Init); the profiles whose bindings took them; whether each hand's profile in use (Sync) is one of them;
// and whether the last sync worked (the session focused: no buzz otherwise).
XrAction g_hapticLeft = XR_NULL_HANDLE, g_hapticRight = XR_NULL_HANDLE;
XrSession g_session = XR_NULL_HANDLE;
constexpr int kBuzzProfilesMost = 8;
XrPath g_buzzProfiles[kBuzzProfilesMost] = {};
int g_buzzProfileCount = 0;
bool g_buzzBound[2] = {};
bool g_focused = false;
// The right stick's click held recenters the view, as F9 does (the user, 2026-11-01: "if we click it down and hold it ... 2 or 3 seconds, that should
// recenter the frame"). 2.5 s felt "way too long" (the user, 2026-11-04: "maybe 2 seconds"); 1.5 s still "a little too long" (the owner, 2026-11-26:
// "maybe like 1 second or 2 seconds, preferably one"): 1 s now (inputrules::kRecenterHoldMs), a moment's slip of the thumb off the click not starting
// the wait again.
XrAction g_recenter = XR_NULL_HANDLE;
std::atomic<bool> g_recenterWanted{false};
// A click of the same is a jump (the user, 2026-11-05: "let's also make the right controller analog stick when you click it down. Let that be the jump
// button"), with the stick near its middle (pushing it down to crouch or go prone, or turning, is no jump). It jumped as the click was let go, so a held
// click never did, 0.1 to 0.2 s after the press; the owner wants it the moment it's pressed, as A's was then (2026-11-26: "zero latency or delay"): with the
// soldier standing and the stick still it goes the frame the click goes down now, so a click held to recenter there hops once as it goes down; crouched
// or prone (the game's jump would stand him up) and in a cutscene's camera it goes as a quick click is let go, as before, and held it sends nothing
// (inputrules::StepClick says the rest). The game's jump is held a moment through g_jump's own mapping (Space). It's the only jump: A never jumps,
// on any controller (the owner, 2026-12-03 evening: "The jump button's only the joystick"; ejectkey::JumpMappingDown).
inputrules::ClickState g_click;
XrTime g_clickFrameAt = 0;  // (the last frame's display time: the frame's length for the stick's stillness)
constexpr float kJumpStickMost = inputrules::kJumpStickMost;  // (a turning trackpad's middle too: xrprofiles::PadTurn, HeldForRecenter)
ULONGLONG g_stickJumpUntil = 0;
// The right hand's controller turns on a trackpad (xrprofiles.h's padTurn: the Vive's wands), whose place counts only while it's clicked away from
// its middle (xrprofiles::PadTurn); and that click (g_recenter's) as read this frame.
bool g_turnOnPad = false;
bool g_rightClickNow = false;
float g_leftSqueeze = 0.0f, g_leftTrigger = 0.0f;
bool g_leftThumb = false;
// The right's alike (free hands), read before the focus check as the left's are: its grip, its thumb on the stick, and its trigger's
// pull (g_fire's; g_rightTrigger below is only refreshed with the game in front). Whether each grip was read this frame ([0] left,
// [1] right): the sync worked and its action is active (bound, the controller awake). Its action inactive, its value is 0; the sync
// failed (the headset off), the last one read stays: either way unread, so never a let-go.
float g_rightSqueeze = 0.0f, g_rightTriggerNow = 0.0f;
bool g_rightThumb = false;
bool g_squeezeRead[2] = {};
bool g_calibrateDown = false, g_calibratePressed = false;
XrPath g_handPaths[2] = {};
XrSpace g_handSpaces[2] = {};
XrPosef g_handPoses[2] = {};
bool g_handTracked[2] = {};
// Each controller's own speed and turn as the runtime gives them (from its motion sensors as well as the cameras: XrSpaceVelocity), in the room: m/s, rad/s. Whether each was given.
XrVector3f g_handLinear[2] = {}, g_handAngular[2] = {};
bool g_handLinearValid[2] = {}, g_handAngularValid[2] = {};
// The runtime's own flags of each grip this frame (0 when it wasn't located), and the place it gave when its position is valid, both raw (before
// SteadyHand's hold of a hand lost for a moment): the controllers' tracking record (tracking.h, NoteTracking), which the reach test's lines say.
XrSpaceLocationFlags g_handFlags[2] = {};
XrVector3f g_handRaw[2] = {};
tracking::Record g_track[2];

bool g_ready = false;
bool g_aimTracked = false;
XrPosef g_aimPose{};
// The left controller's aim, located only while the knife is the left hand's (KnifeAimPose): its own aim pose, else from its grip (AimFromGrip).
bool g_leftAimTracked = false;
XrPosef g_leftAimPose{};

// The stand-in hand (weapon.txt "standin 1"): while the right controller isn't tracked (nobody in
// the headset, the controllers asleep), a right hand holds the rifle out in front, aiming where the
// head looks, so the drawn gun, its effects and the aim can be tested without the user. Its grip
// pose sits from its aim pose as the real controller's do: learned whenever the right controller
// is tracked and kept in build\standin.txt for the next run.
std::atomic<bool> g_standIn{false};
std::atomic<bool> g_forceHand{false};  // weapon.txt "forcehand 1": the stand-in holds the gun with the real controller awake too: a film with the controllers lying about
std::atomic<float> g_standInPitch{0.0f};  // radians: the headless head tilted up (to fire at the sky)
std::atomic<float> g_standInUp{0.0f};     // radians: the gun raised from the head (weapon.txt "raisehand 15")
std::atomic<float> g_standInYaw{0.0f};    // radians, left positive: the gun turned from the head (to see its side)
bool g_standingIn = false;  // holding the gun this frame
XrPosef g_standInLeft{};     // its left hand under the handguard, drawn only (StandInLeftPose)
bool g_haveStandInLeft = false;
XrPosef g_aimToGrip{{0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}};  // the grip in the aim pose's frame
bool g_haveAimToGrip = false;
ULONGLONG g_aimToGripSavedAt = 0;
// Where it aims from in the head's frame (x right, y up, z back; metres): low and out, the rifle at
// the hip. (Shouldered, 10 cm down and 30 cm out, its stock came a few cm in front of the right eye,
// which then saw it end-on while the left saw it from the side: it looked like a per-eye bug.)
constexpr XrVector3f kStandInAim{0.08f, -0.25f, -0.45f};
// "standin 1 45 0 -0.25 -0.15 0": the hold moved that far (right, up, back; metres), so the drawn
// gun is clearly apart from where the game holds its own (to tell what follows which).
std::atomic<float> g_standInShift[3] = {0.0f, 0.0f, 0.0f};

XrQuaternionf Mul(const XrQuaternionf& a, const XrQuaternionf& b) {
    return {a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
            a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
}

XrQuaternionf Conjugate(const XrQuaternionf& q) {
    return {-q.x, -q.y, -q.z, q.w};
}

XrVector3f Rotate(const XrQuaternionf& q, const XrVector3f& v) {
    const XrQuaternionf r = Mul(Mul(q, {v.x, v.y, v.z, 0.0f}), Conjugate(q));
    return {r.x, r.y, r.z};
}

std::wstring StandInPath() {
    wchar_t path[MAX_PATH];
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&StandInPath), &self);
    GetModuleFileNameW(self, path, MAX_PATH);
    if (wchar_t* slash = wcsrchr(path, L'\\'))
        wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - path), L"standin.txt");
    return path;
}

// A tracking jump (the log's "Hands: the gun jumped 30 to 75 degrees and 10 to 35 cm in a frame; the right controller itself turned as much", with the eye close behind a scope, the controller close under the headset): a real hand can't
// go from what it was doing to that in one frame. Such a frame isn't believed: the controller's reading from then on is taken with what it jumped by taken off, fading out over a moment, so the gun goes on from where it was and comes to
// the new place gently; a jump straight back cancels. A hand really moving that fast was already moving nearly that fast the frame before, and isn't touched; nothing's added to any ordinary frame. Off: weapon.txt "steadyhands 0".
std::atomic<bool> g_steadyHands{true};
constexpr float kJumpTurn = 900.0f * 3.14159265f / 180.0f, kJumpMove = 4.5f;  // radians and metres a second: more than this in one frame...
constexpr float kJumpOverLast = 3.0f;                                         // ...and this many times what it did in the frames before
constexpr float kJumpFade = 0.25f;                                            // s: what's left of it each this long, a little over a third
constexpr float kHoldLost = 0.5f;                                             // s with no reading it's held
constexpr float kGapTurn = 8.0f * 3.14159265f / 180.0f, kGapMove = 0.04f;     // back after a gap: further off than this, eased; nearer, simply there
// A hand really moving that fast says so itself: its controller's own motion sensors (the runtime's speed and turn) read at least this share of the step. A hard throw (the user,
// 2026-11-05: the magazine "sometimes locks itself behind my shoulder") read 37-49 degrees and 13-16 cm in its last frame before the let-go: taken out as a jump, the glove and
// the magazine were held back where the hand had been, and it left from behind the shoulder with next to no speed. A tracking jump has no such speed behind it.
constexpr float kJumpBelieved = 0.4f;
// ... and the sensors' reading trails the places by about a frame: a throw's first fast frame was still taken out (its sensors at a third of its step), the next believed, and
// the glove and the magazine held back by that first step through the let-go (the user's next throws, the same day: "not perfect"). Within this many frames after a jump, the
// sensors reading the jump's own speed after all make it a real move: what was taken out is put straight back.
constexpr int kJumpConfirmFrames = 3;
struct SteadyState {
    bool have = false, gap = false;
    XrPosef lastRaw{}, lastOut{}, lastAim{};
    XrTime lastTime = 0;
    float usualTurn = 0.0f, usualMove = 0.0f;  // radians, metres a second, of its last frames that were believed
    XrQuaternionf offTurn{0.0f, 0.0f, 0.0f, 1.0f};
    XrVector3f offMove{0.0f, 0.0f, 0.0f};
    bool off = false;
    int sinceJump = 1000;                    // frames since the last jump taken out
    float jumpMove = 0.0f, jumpTurn = 0.0f;  // its speed then (m/s, rad/s)
    XrVector3f jumpDir{0.0f, 0.0f, 0.0f};    // its step's way (unit, the room)
    // What was taken out before this chain of jumps began (faded as the offset is): a confirmed jump puts back only its own part, not an earlier glitch's.
    XrQuaternionf preTurn{0.0f, 0.0f, 0.0f, 1.0f};
    XrVector3f preMove{0.0f, 0.0f, 0.0f};
    // The aim pose on the grip, as the runtime gives both when the aim is really tracked (the same controller: fixed), to carry a held aim on the steadied grip.
    XrQuaternionf aimTurnOnGrip{0.0f, 0.0f, 0.0f, 1.0f};
    XrVector3f aimAtOnGrip{0.0f, 0.0f, 0.0f};
    bool haveAimOnGrip = false;
};
SteadyState g_steady[2];

float TurnBetween(const XrQuaternionf& a, const XrQuaternionf& b) {
    return 2.0f * std::acos(std::fmin(std::fabs(a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w), 1.0f));
}

void SteadyHand(int side, bool tracked, XrTime time) {
    SteadyState& s = g_steady[side];
    if (!g_steadyHands.load(std::memory_order_relaxed)) {
        s = SteadyState{};
        return;
    }
    if (!tracked) {
        // A moment with no reading (the controller close under the headset, out of its cameras' sight): it stays where it was, as a hand does; it isn't let go of. Longer, it's gone.
        if (s.have && static_cast<float>(time - s.lastTime) * 1e-9f < kHoldLost) {
            g_handPoses[side] = s.lastOut;
            g_handTracked[side] = true;
            if (side == 1) {
                g_aimPose = s.lastAim;
                g_aimTracked = true;
            }
            s.gap = true;
            return;
        }
        s.have = false;  // back after a long gap it starts afresh: where it is is where it is
        s.off = false;
        s.gap = false;
        return;
    }
    XrPosef& grip = g_handPoses[side];
    const XrPosef raw = grip;
    const float dt = s.have ? static_cast<float>(time - s.lastTime) * 1e-9f : 0.0f;
    // The aim pose on the grip, learned whenever the runtime gives the aim itself; a moment it doesn't (its bit off, the grip still read), the aim rides the steadied grip
    // by that, rather than last frame's aim (which compounded with an offset, froze while the grip moved and snapped back after: the review, 2026-11-05).
    const bool aimReal = side == 1 && g_aimTracked;
    if (aimReal) {
        const XrQuaternionf inverse = Conjugate(raw.orientation);
        s.aimTurnOnGrip = Mul(inverse, g_aimPose.orientation);
        s.aimAtOnGrip = Rotate(inverse, {g_aimPose.position.x - raw.position.x, g_aimPose.position.y - raw.position.y, g_aimPose.position.z - raw.position.z});
        s.haveAimOnGrip = true;
    }
    const bool aimHeld = side == 1 && !g_aimTracked && s.have && dt < kHoldLost && s.haveAimOnGrip;
    auto placeAim = [&] {
        const XrVector3f there = Rotate(grip.orientation, s.aimAtOnGrip);
        g_aimPose.orientation = Mul(grip.orientation, s.aimTurnOnGrip);
        g_aimPose.position = {grip.position.x + there.x, grip.position.y + there.y, grip.position.z + there.z};
    };
    if (aimHeld)
        g_aimTracked = true;
    // The same moment asked for again: nothing new and no step to judge, but what's taken out still is (it handed out the raw, jumped pose for that call: the review).
    const bool again = s.have && dt <= 0.0005f && !s.gap;
    if (!again && s.have && (s.gap || dt < 0.1f)) {
        const float frameTime = std::fmax(dt, 0.0005f);
        const float turned = TurnBetween(s.lastRaw.orientation, raw.orientation) / frameTime;
        const XrVector3f d{raw.position.x - s.lastRaw.position.x, raw.position.y - s.lastRaw.position.y, raw.position.z - s.lastRaw.position.z};
        const float step = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z), moved = step / frameTime;
        const XrVector3f dir = step > 1e-6f ? XrVector3f{d.x / step, d.y / step, d.z / step} : XrVector3f{0.0f, 0.0f, 0.0f};
        // Back after a gap, it's taken from where it was held, however far it's come: that's the one jump there's no telling from a real move by its speed.
        // A move believed by the sensors' speed ALONG the step (any speed at all once counted, whichever way the hand went: a sudden real move with a sideways glitch in it
        // passed as real, the review); a turn by the sensors' speed of turning.
        const XrVector3f& lv = g_handLinear[side];
        const XrVector3f& av = g_handAngular[side];
        const float sensedAlong = lv.x * dir.x + lv.y * dir.y + lv.z * dir.z, sensedTurn = std::sqrt(av.x * av.x + av.y * av.y + av.z * av.z);
        const bool moveJump = moved > kJumpMove && moved > s.usualMove * kJumpOverLast, turnJump = turned > kJumpTurn && turned > s.usualTurn * kJumpOverLast;
        const bool moveReal = g_handLinearValid[side] && sensedAlong >= kJumpBelieved * moved, turnReal = g_handAngularValid[side] && sensedTurn >= kJumpBelieved * turned;
        const bool jumped = s.gap ? TurnBetween(s.lastRaw.orientation, raw.orientation) > kGapTurn || step > kGapMove
                                  : (turnJump && !turnReal) || (moveJump && !moveReal);
        if (!s.gap && (moveJump || turnJump) && !jumped) {
            static ULONGLONG s_saidReal = 0;
            if (GetTickCount64() - s_saidReal > 250) {
                s_saidReal = GetTickCount64();
                Log("Hands: the %s controller moved %.0f degrees and %.0f cm in a frame, its own sensors %.1f m/s along it and %.0f degrees a second: a real move, kept",
                    side ? "right" : "left", turned * dt * 57.29578f, moved * dt * 100.0f, sensedAlong, sensedTurn * 57.29578f);
            }
        }
        // A jump taken out a frame or two ago, read by the controller's own sensors after all (its move's speed along the jump's own step, its turn's speed): a real move
        // (a throw's first fast frame). Each part put back on its own, to what was taken out before this jump (an earlier glitch's part stays, fading).
        if (!jumped && s.off && s.sinceJump < kJumpConfirmFrames) {
            const bool moveBack = s.jumpMove > 0.0f && g_handLinearValid[side] && lv.x * s.jumpDir.x + lv.y * s.jumpDir.y + lv.z * s.jumpDir.z >= kJumpBelieved * s.jumpMove;
            const bool turnBack = s.jumpTurn > 0.0f && g_handAngularValid[side] && sensedTurn >= kJumpBelieved * s.jumpTurn;
            if (moveBack) {
                s.offMove = s.preMove;
                s.jumpMove = 0.0f;
            }
            if (turnBack) {
                s.offTurn = s.preTurn;
                s.jumpTurn = 0.0f;
            }
            if (moveBack || turnBack) {
                static ULONGLONG s_saidBack = 0;
                if (GetTickCount64() - s_saidBack > 250) {
                    s_saidBack = GetTickCount64();
                    Log("Hands: the %s controller's jump %d frame%s ago read by its own sensors after all (%.1f m/s along it, %.0f degrees a second): a real move, its %s put back",
                        side ? "right" : "left", s.sinceJump + 1, s.sinceJump ? "s" : "", lv.x * s.jumpDir.x + lv.y * s.jumpDir.y + lv.z * s.jumpDir.z, sensedTurn * 57.29578f,
                        moveBack && turnBack ? "move and turn" : moveBack ? "move" : "turn");
                }
            }
        }
        ++s.sinceJump;
        s.gap = false;
        if (jumped) {
            if (s.sinceJump > kJumpConfirmFrames) {  // a new chain: what was taken out before it, kept to put back to
                s.preTurn = s.off ? s.offTurn : XrQuaternionf{0.0f, 0.0f, 0.0f, 1.0f};
                s.preMove = s.off ? s.offMove : XrVector3f{0.0f, 0.0f, 0.0f};
            }
            s.offTurn = Mul(s.lastOut.orientation, Conjugate(raw.orientation));
            s.offMove = {s.lastOut.position.x - raw.position.x, s.lastOut.position.y - raw.position.y, s.lastOut.position.z - raw.position.z};
            s.off = true;
            s.sinceJump = 0;
            s.jumpMove = moveJump ? moved : 0.0f;
            s.jumpTurn = turnJump ? turned : 0.0f;
            s.jumpDir = dir;
            static ULONGLONG s_said = 0;
            if (GetTickCount64() - s_said > 250) {
                s_said = GetTickCount64();
                Log("Hands: the %s controller jumped %.0f degrees and %.0f cm in a frame (its own sensors %s%.1f m/s along it and %.0f degrees a second): taken out",
                    side ? "right" : "left", turned * dt * 57.29578f, moved * dt * 100.0f, g_handLinearValid[side] ? "" : "not given, ", sensedAlong, sensedTurn * 57.29578f);
            }
        } else {
            s.usualTurn += (turned - s.usualTurn) * 0.5f;
            s.usualMove += (moved - s.usualMove) * 0.5f;
        }
        // Fading (what's kept to put back to as well).
        if (s.off && !jumped) {
            const float keep = std::exp(-dt / kJumpFade);
            auto fadeTurn = [keep](XrQuaternionf& q) {
                const float angle = TurnBetween(q, {0.0f, 0.0f, 0.0f, 1.0f});
                if (angle > 1e-5f) {  // towards none, the short way, by what's kept of the angle
                    const float sign = q.w < 0.0f ? -1.0f : 1.0f;
                    const float half = angle * 0.5f, scale = std::sin(half * keep) / std::sin(half);
                    q = {q.x * sign * scale, q.y * sign * scale, q.z * sign * scale, std::cos(half * keep)};
                }
            };
            s.offMove.x *= keep, s.offMove.y *= keep, s.offMove.z *= keep;
            s.preMove.x *= keep, s.preMove.y *= keep, s.preMove.z *= keep;
            fadeTurn(s.preTurn);
            const float angle = TurnBetween(s.offTurn, {0.0f, 0.0f, 0.0f, 1.0f});
            if (angle < 0.002f && std::fabs(s.offMove.x) + std::fabs(s.offMove.y) + std::fabs(s.offMove.z) < 0.0005f)
                s.off = false;
            else
                fadeTurn(s.offTurn);
        }
    }
    if (s.off) {
        grip.orientation = Mul(s.offTurn, raw.orientation);
        grip.position = {raw.position.x + s.offMove.x, raw.position.y + s.offMove.y, raw.position.z + s.offMove.z};
    }
    // The right controller's aim pose is the same controller: carried on the grip as it is on it (held, or taken out with the grip).
    if (aimHeld || (aimReal && s.off))
        placeAim();
    if (again)
        return;  // (nothing new to keep: the last frame's stays the one judged against)
    s.lastRaw = raw;
    s.lastOut = grip;
    if (side == 1)
        s.lastAim = g_aimPose;
    s.lastTime = time;
    s.have = true;
}

// A controller's grip from its aim (Sync, for a grip the runtime doesn't give): the aim-to-grip as learned from the right controller, the left's its
// mirror image across x (q (x, -y, -z, w), p (-x, y, z)) as AimFromGrip has it. False before it's learned, or with numbers that aren't.
bool GripFromAim(int hand, const XrPosef& aim, XrPosef& grip) {
    if (hand < 0 || hand > 1 || !g_haveAimToGrip)
        return false;
    XrPosef a = g_aimToGrip;
    if (hand == 0) {
        a.orientation.y = -a.orientation.y, a.orientation.z = -a.orientation.z;
        a.position.x = -a.position.x;
    }
    XrQuaternionf q = Mul(aim.orientation, a.orientation);
    const float length = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    if (!std::isfinite(length) || length < 1e-6f)
        return false;
    q = {q.x / length, q.y / length, q.z / length, q.w / length};
    const XrVector3f out = Rotate(aim.orientation, a.position);
    const XrVector3f p{aim.position.x + out.x, aim.position.y + out.y, aim.position.z + out.z};
    if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))
        return false;
    grip.orientation = q;
    grip.position = p;
    return true;
}

// The real controller's grip seen from its aim pose, each frame both are tracked; saved once a
// minute (and the first time). Never from a grip placed from the aim (g_gripFromAim).
void LearnAimToGrip() {
    if (!g_aimTracked || !g_handTracked[1] || g_gripFromAim[1])
        return;
    const XrQuaternionf inverse = Conjugate(g_aimPose.orientation);
    const XrPosef& grip = g_handPoses[1];
    g_aimToGrip.orientation = Mul(inverse, grip.orientation);
    g_aimToGrip.position = Rotate(inverse, {grip.position.x - g_aimPose.position.x,
                                            grip.position.y - g_aimPose.position.y,
                                            grip.position.z - g_aimPose.position.z});
    g_haveAimToGrip = true;
    const ULONGLONG now = GetTickCount64();
    if (g_aimToGripSavedAt && now - g_aimToGripSavedAt < 60000)
        return;
    g_aimToGripSavedAt = now;
    FILE* f = nullptr;
    if (_wfopen_s(&f, StandInPath().c_str(), L"w") == 0 && f) {
        const XrPosef& p = g_aimToGrip;
        fprintf(f, "%f %f %f %f %f %f %f\n", p.orientation.x, p.orientation.y, p.orientation.z, p.orientation.w,
                p.position.x, p.position.y, p.position.z);
        fclose(f);
    }
}

void LoadAimToGrip() {
    FILE* f = nullptr;
    if (_wfopen_s(&f, StandInPath().c_str(), L"r") != 0 || !f)
        return;
    XrPosef p{};
    if (fscanf_s(f, "%f %f %f %f %f %f %f", &p.orientation.x, &p.orientation.y, &p.orientation.z, &p.orientation.w,
                 &p.position.x, &p.position.y, &p.position.z) == 7) {
        g_aimToGrip = p;
        g_haveAimToGrip = true;
        Log("Stand-in hand: the controller's grip from its aim as last seen (build\\standin.txt)");
    }
    fclose(f);
}

// The smooth turn. Through the mouse it stuttered: BF3 reads the mouse on a rhythm of its own, and
// one move a frame landed on both sides of a read about 6 times a second, so a frame barely turned
// and the next turned double (logged 2026-10-30). In stereo the stick's turn now goes into the look
// yaw the mod writes each frame (aim.cpp), which the picture follows, so it's drawn in step with
// the frames. Otherwise (theater mode, no [aim] yaw) a thread moves the mouse a little every
// millisecond. The stick (or F17 test), the mouse thread's speed (counts a second), the direct
// turn's stick and when it was last taken, and when the turn started and was last asked for (ms,
// QueryPerformanceCounter).
float g_stickTurn = 0.0f;
float g_moveTurn = 0.0f;  // the head's angle from the game's facing (SetMoveTurn)
int g_turnTestFrames = 0;
std::atomic<float> g_turnRate{0.0f};
bool g_turnThread = false;
float g_directTurn = 0.0f;
std::atomic<float> g_turnBy{0.0f};  // weapon.txt "turnby": degrees still to turn at once, right positive
double g_lastTake = 0.0;
std::atomic<double> g_turnSince{0.0}, g_turnLast{0.0};

// DirectInput scan codes, which BF3 reads: the game's default keys. Each is the mod's name for the game's action it stands for; SendKey sends the
// key the player has that action on (keybind.h: the game's settings, read only; these are the fallback).
constexpr WORD kScanW = 0x11, kScanA = 0x1E, kScanS = 0x1F, kScanD = 0x20;
constexpr WORD kScanSpace = 0x39, kScanCtrl = 0x1D, kScanR = 0x13, kScanE = 0x12;
constexpr WORD kScanShift = 0x2A, kScanG = 0x22, kScan1 = 0x02, kScan2 = 0x03, kScan4 = 0x05;
constexpr WORD kScan3 = 0x04, kScan6 = 0x07;  // (B's: the claymore's slot 4 and the knife's slot 7, slotkeys.h's ScanOfKey)
static_assert(slotkeys::ScanOfKey(1) == kScan1 && slotkeys::ScanOfKey(2) == kScan2 && slotkeys::ScanOfKey(3) == kScan3 &&
                  slotkeys::ScanOfKey(4) == kScan4 && slotkeys::ScanOfKey(6) == kScan6,
              "B's keys are the mod's own names for the game's actions (BindingOf: the player's keys for them)");
constexpr WORD kScanF = 0x21;  // (with Z, the game's quick-time events' other keys: qte.h)
constexpr WORD kScanX = 0x2D, kScanZ = 0x2C;  // (the game's crouch toggle and its prone toggle, the stick's: UpdateStance)
// The grips' presses of the quick-time actions proper (qte.h: InteractDrag's E, JumpClimb's Space, CrouchDuck's Z) are names of their own: the game
// binds them apart from play's use, jump and prone, on its own default keys (keybind.h), the same keys unless a player moved play's.
constexpr WORD kLogQteE = 0x100 | kScanE, kLogQteSpace = 0x100 | kScanSpace, kLogQteZ = 0x100 | kScanZ;

enum class Output { Key, LeftMouse, RightMouse };

// One controller input mapped to one key or mouse button, sent only when it changes.
struct Mapping {
    XrAction* action;
    bool analog;  // float action pressed past a threshold, rather than a button
    Output output;
    WORD scan;
    bool down;
};

Mapping g_buttons[] = {
    {&g_fire, true, Output::LeftMouse, 0, false},  {&g_ads, true, Output::RightMouse, 0, false},
    {&g_grenade, true, Output::Key, kScanG, false}, {&g_jump, false, Output::Key, kScanSpace, false},
    {&g_crouch, false, Output::Key, kScanCtrl, false}, {&g_use, false, Output::Key, kScanE, false},
    {&g_sprint, false, Output::Key, kScanShift, false},
    {&g_selectLauncher, false, Output::Key, kScan4, false}, {&g_selectRifle, false, Output::Key, kScan1, false},
    {&g_selectSwap, false, Output::Key, kScan4, false},
};

// X (g_reload): a tap ejects the magazine, which drops to the floor, or with it out puts a new
// one in. Held for 0.6 s it's the game's own reload (R), as is a tap with a gun the mod doesn't
// know the magazine of.
constexpr ULONGLONG kHoldForReload = 600;
bool g_xDown = false, g_xHeld = false;
ULONGLONG g_xSince = 0;
// The D-pad's right as X (freehands.txt "dpadeject"): whether its press counts, judged as it goes down; when it went down (its log).
ejectkey::State g_eject;
ULONGLONG g_ejectSince = 0;
// The right A as X on the Touch family and the Index (freehands.txt "aeject", ejectkey::StepA): whether its press counts, judged as it goes down; this
// frame's press while it counts (A read through the jump action, OR-ed into X after; any other press of A does nothing, never a jump); the right
// hand's profile in use is one with only A and B there (Sync).
ejectkey::State g_aEject;
bool g_aPressNow = false;
bool g_aProfile = false;
ULONGLONG g_aSince = 0;
// A test round's D-pad press under way with nobody in the headset (Sync's not-focused branch works X for it, as FireAlone the trigger).
bool g_scriptX = false;
bool g_rDown = false;
ULONGLONG g_rUntil = 0;  // a tapped R is let go then
bool g_rForPickup = false;  // R held by X held while nobody holds the rifle: the game's own pickup, none of the reload's side effects
bool g_rForPrompt = false;  // R tapped for a hand's use of a prompt on the reload key (TapPromptKey): held till g_rUntil, no pick of the user's

// Left stick to W/A/S/D, each pressed past half deflection.
struct StickKey {
    WORD scan;
    bool down;
};
StickKey g_moveKeys[4] = {{kScanW, false}, {kScanS, false}, {kScanA, false}, {kScanD, false}};

bool Check(XrResult result, const char* what) {
    if (XR_SUCCEEDED(result))
        return true;
    char name[XR_MAX_RESULT_STRING_SIZE] = "?";
    xrResultToString(g_instance, result, name);
    Log("Controllers: %s failed: %s", what, name);
    return false;
}

XrPath Path(const char* text) {
    XrPath path = XR_NULL_PATH;
    xrStringToPath(g_instance, text, &path);
    return path;
}

bool MakeAction(XrActionType type, const char* name, const char* label, XrAction& out) {
    XrActionCreateInfo ci{XR_TYPE_ACTION_CREATE_INFO};
    ci.actionType = type;
    strcpy_s(ci.actionName, name);
    strcpy_s(ci.localizedActionName, label);
    return Check(xrCreateAction(g_set, &ci, &out), name);
}

// The right grip's two actions were made (free hands).
bool RightGripMade() {
    return g_squeezeRight != XR_NULL_HANDLE && g_thumbTouchRight != XR_NULL_HANDLE;
}

// Both buzzes were made (Init).
bool HapticsMade() {
    return g_hapticLeft != XR_NULL_HANDLE && g_hapticRight != XR_NULL_HANDLE;
}

// A profile's bindings taken with the buzzes or without them (a profile keeps the last suggestion it took).
void NoteBuzzTaken(XrPath profile, bool took) {
    int kept = 0;
    for (int i = 0; i < g_buzzProfileCount; ++i)
        if (g_buzzProfiles[i] != profile)
            g_buzzProfiles[kept++] = g_buzzProfiles[i];
    g_buzzProfileCount = kept;
    if (took && g_buzzProfileCount < kBuzzProfilesMost)
        g_buzzProfiles[g_buzzProfileCount++] = profile;
}

bool BuzzTaken(XrPath profile) {
    for (int i = 0; i < g_buzzProfileCount; ++i)
        if (profile != XR_NULL_PATH && g_buzzProfiles[i] == profile)
            return true;
    return false;
}

// Where a profile's grips and thumbs are (xrprofiles.h's Grips): the Index's, the Touch's and the Frame's own by default (a squeeze's value, a thumb
// on the stick); the other controllers' may be buttons (0 or 1 into the same float actions) or sense no thumb (nullptr: left out).
constexpr xrprofiles::Grips kStickGrips = {"/user/hand/left/input/squeeze/value", "/user/hand/right/input/squeeze/value",
                                           "/user/hand/left/input/thumbstick/touch", "/user/hand/right/input/thumbstick/touch"};

// One suggestion of a profile's bindings (Suggest's tries). A runtime may not know every profile; that profile is skipped and the
// others still apply. Every profile also gets both hands' grip poses, and all but the simple one the left grip's squeeze.
// rightGrip (free hands): the right grip's squeeze and the right thumb's touch as well, tried first. One path a runtime doesn't
// know refuses the whole suggestion, so refused, the same is tried again without them: the left's are never lost for the right's
// (without them the gun simply never leaves the right hand). withoutRight: this is such a retry (the Frame's tries), said so.
// haptics: the bindings end with the two buzzes (Suggest put them there). Taken, the line says so after the count it always gave
// (the two are in the count in all); refused, it's said as a try, since Suggest then makes the same suggestion again without them.
// grips: where the squeezes and the thumbs' touches are (kStickGrips: as they always were).
bool SuggestOnce(const char* profile, const std::vector<std::pair<XrAction, const char*>>& bindings, bool leftSqueeze, bool rightGrip,
                 bool withoutRight, bool haptics, const xrprofiles::Grips& grips = kStickGrips) {
    std::vector<XrActionSuggestedBinding> suggested;
    for (const auto& b : bindings)
        suggested.push_back({b.first, Path(b.second)});
    suggested.push_back({g_hand, Path("/user/hand/left/input/grip/pose")});
    suggested.push_back({g_hand, Path("/user/hand/right/input/grip/pose")});
    if (leftSqueeze) {
        suggested.push_back({g_squeeze, Path(grips.leftSqueeze)});
        if (grips.leftTouch)
            suggested.push_back({g_thumbTouch, Path(grips.leftTouch)});
    }
    XrInteractionProfileSuggestedBinding info{XR_TYPE_INTERACTION_PROFILE_SUGGESTED_BINDING};
    info.interactionProfile = Path(profile);
    auto accepted = [&](size_t count, bool withoutTheRight) {
        NoteBuzzTaken(info.interactionProfile, haptics);
        const char* without = withoutTheRight ? " without the right grip" : "";
        if (haptics)
            Log("Controllers: bindings for %s accepted%s (%zu) with the haptics (%zu in all)", profile, without, count - 2, count);
        else
            Log("Controllers: bindings for %s accepted%s (%zu)", profile, without, count);
    };
    if (leftSqueeze && rightGrip) {
        if (RightGripMade()) {
            std::vector<XrActionSuggestedBinding> withRight = suggested;
            withRight.push_back({g_squeezeRight, Path(grips.rightSqueeze)});
            if (grips.rightTouch)
                withRight.push_back({g_thumbTouchRight, Path(grips.rightTouch)});
            info.countSuggestedBindings = static_cast<uint32_t>(withRight.size());
            info.suggestedBindings = withRight.data();
            if (XR_SUCCEEDED(xrSuggestInteractionProfileBindings(g_instance, &info))) {
                accepted(withRight.size(), false);
                return true;
            }
        }
        withoutRight = true;
    }
    info.countSuggestedBindings = static_cast<uint32_t>(suggested.size());
    info.suggestedBindings = suggested.data();
    if (XR_SUCCEEDED(xrSuggestInteractionProfileBindings(g_instance, &info))) {
        accepted(suggested.size(), withoutRight);
        return true;
    }
    if (haptics)
        Log("Controllers: %s refused the bindings with its haptics added (%zu tried): tried again without them", profile, suggested.size());
    else
        Log("Controllers: no bindings for %s on this runtime (%zu tried)", profile, suggested.size());
    return false;
}

// Each profile's bindings with the buzz in both hands added first; refused (one path it doesn't know refuses the whole suggestion), the
// same as they always were: nothing is ever lost for the haptics. The Frame's tries come through here too, each with them first.
bool Suggest(const char* profile, const std::vector<std::pair<XrAction, const char*>>& bindings,
             bool leftSqueeze = true, bool rightGrip = false, bool withoutRight = false, const xrprofiles::Grips& grips = kStickGrips) {
    if (HapticsMade()) {
        auto withHaptics = bindings;
        withHaptics.push_back({g_hapticLeft, "/user/hand/left/output/haptic"});
        withHaptics.push_back({g_hapticRight, "/user/hand/right/output/haptic"});
        if (SuggestOnce(profile, withHaptics, leftSqueeze, rightGrip, withoutRight, true, grips))
            return true;
    }
    return SuggestOnce(profile, bindings, leftSqueeze, rightGrip, withoutRight, false, grips);
}

// The mod's action for one of xrprofiles.h's (null where the runtime wouldn't make it: left out of the suggestion).
XrAction ActionOf(xrprofiles::Action a) {
    switch (a) {
    case xrprofiles::kAim: return g_aim;
    case xrprofiles::kFire: return g_fire;
    case xrprofiles::kAds: return g_ads;
    case xrprofiles::kMove: return g_move;
    case xrprofiles::kTurn: return g_turn;
    case xrprofiles::kJump: return g_jump;
    case xrprofiles::kCrouch: return g_crouch;
    case xrprofiles::kReload: return g_reload;
    case xrprofiles::kUse: return g_use;
    case xrprofiles::kSelectSwap: return g_selectSwap;
    case xrprofiles::kSprint: return g_sprint;
    case xrprofiles::kRecenter: return g_recenter;
    default: return XR_NULL_HANDLE;
    }
}

// The other controllers (xrprofiles.h: the HP Reverb G2, Windows Mixed Reality, HTC Vive's wands, the Vive Cosmos, the Vive Focus 3, the Pico 4),
// each mapped as the Touch is, with the hands' aim poses for a grip the runtime doesn't give (Sync). One whose extension this runtime didn't offer
// is left out; each of its grips' ways tried in turn, every one as Suggest tries a profile (the buzzes and the right grip first).
unsigned g_profileExtensions = 0;  // xrprofiles' extensions the instance enabled (bits: SetProfileExtensions)
void SuggestOthers() {
    if (!config::Get().otherControllers) {
        Log("Controllers: the other controllers' own mappings left out ([controllers] other_controllers=0 in bf3vr.ini): the Touch's, the Index's "
            "and the Frame's alone");
        return;
    }
    char without[512] = "";
    for (int i = 0; i < xrprofiles::kProfileCount; ++i) {
        const xrprofiles::Profile& p = xrprofiles::kProfiles[i];
        if (!xrprofiles::Usable(p, g_profileExtensions)) {
            snprintf(without + std::strlen(without), sizeof(without) - std::strlen(without), "%s%s", without[0] ? ", " : "", p.name);
            continue;
        }
        std::vector<std::pair<XrAction, const char*>> b;
        for (int k = 0; k < p.count; ++k)
            if (const XrAction a = ActionOf(p.binding[k].action))
                b.push_back({a, p.binding[k].path});
        if (g_aimHand != XR_NULL_HANDLE)
            for (const char* aim : xrprofiles::kAimPose)
                b.push_back({g_aimHand, aim});
        bool took = false;
        for (const xrprofiles::Grips& g : p.grips) {
            if (!g.leftSqueeze || took)
                break;
            took = Suggest(p.path, b, true, true, false, g);
        }
        if (took)
            Log("Controllers: the %s's controls mapped: %s", p.name, p.layout);
    }
    if (without[0])
        Log("Controllers: not offered by this runtime (their extensions): %s", without);
}

void SuggestBindings() {
    // Valve Index: A/B on both hands.
    Suggest("/interaction_profiles/valve/index_controller",
            {{g_aim, "/user/hand/right/input/aim/pose"},
             {g_fire, "/user/hand/right/input/trigger/value"},
             {g_ads, "/user/hand/left/input/trigger/value"},
             {g_move, "/user/hand/left/input/thumbstick"},
             {g_turn, "/user/hand/right/input/thumbstick"},
             {g_jump, "/user/hand/right/input/a/click"},
             {g_crouch, "/user/hand/right/input/b/click"},
             {g_reload, "/user/hand/left/input/a/click"},
             {g_use, "/user/hand/left/input/b/click"},
             {g_selectLauncher, "/user/hand/left/input/trackpad/force"},
             {g_selectRifle, "/user/hand/right/input/trackpad/force"},
             {g_sprint, "/user/hand/left/input/thumbstick/click"},
             {g_recenter, "/user/hand/right/input/thumbstick/click"}},
            true, true);
    // Quest / Touch style: A/B right, X/Y left. SteamVR also uses this for many other controllers.
    Suggest("/interaction_profiles/oculus/touch_controller",
            {{g_aim, "/user/hand/right/input/aim/pose"},
             {g_fire, "/user/hand/right/input/trigger/value"},
             {g_ads, "/user/hand/left/input/trigger/value"},
             {g_move, "/user/hand/left/input/thumbstick"},
             {g_turn, "/user/hand/right/input/thumbstick"},
             {g_jump, "/user/hand/right/input/a/click"},
             {g_crouch, "/user/hand/right/input/b/click"},
             {g_reload, "/user/hand/left/input/x/click"},
             {g_use, "/user/hand/left/input/y/click"},
             {g_selectSwap, "/user/hand/left/input/menu/click"},
             {g_sprint, "/user/hand/left/input/thumbstick/click"},
             {g_recenter, "/user/hand/right/input/thumbstick/click"}},
            true, true);
    // Steam Frame (when the runtime offers its extension): A/B/X/Y all on the right hand, a D-pad
    // on the left. X is the magazine. Its grip's name isn't documented: squeeze, else grip.
    std::vector<std::pair<XrAction, const char*>> frame = {
        {g_aim, "/user/hand/right/input/aim/pose"},
        {g_fire, "/user/hand/right/input/trigger/value"},
        {g_ads, "/user/hand/left/input/trigger/value"},
        {g_move, "/user/hand/left/input/thumbstick"},
        {g_turn, "/user/hand/right/input/thumbstick"},
        {g_jump, "/user/hand/right/input/a/click"},
        {g_crouch, "/user/hand/right/input/b/click"},
        {g_reload, "/user/hand/right/input/x/click"},
        {g_use, "/user/hand/right/input/y/click"},
        {g_sprint, "/user/hand/left/input/thumbstick/click"},
        {g_recenter, "/user/hand/right/input/thumbstick/click"}};
    const char* kFrame = "/interaction_profiles/valve/frame_controller";
    // Its grips are squeeze or grip; the View button may not be offered: each try leaves out more.
    // The D-pad picks the weapon: up the launcher (key 4), down the rifle (key 1).
    // right (free hands): the right grip by the same name as the left's, and with the View button the right thumb's touch too.
    // eject: with the D-pad, its right as X for the gun in the left hand (g_ejectLeft).
    auto with = [&](bool squeeze, bool grip, bool view, bool dpad = false, bool right = false, bool eject = false) {
        auto b = frame;
        if (dpad) {
            b.push_back({g_selectLauncher, "/user/hand/left/input/dpad_up/click"});
            b.push_back({g_selectRifle, "/user/hand/left/input/dpad_down/click"});
            if (eject)
                b.push_back({g_ejectLeft, "/user/hand/left/input/dpad_right/click"});
        }
        if (squeeze) {
            b.push_back({g_squeeze, "/user/hand/left/input/squeeze/value"});
            if (right)
                b.push_back({g_squeezeRight, "/user/hand/right/input/squeeze/value"});
        } else if (grip) {
            b.push_back({g_squeeze, "/user/hand/left/input/grip/value"});
            if (right)
                b.push_back({g_squeezeRight, "/user/hand/right/input/grip/value"});
        }
        if (view) {
            b.push_back({g_calibrate, "/user/hand/left/input/view/click"});
            b.push_back({g_thumbTouch, "/user/hand/left/input/thumbstick/touch"});
            if (right)
                b.push_back({g_thumbTouchRight, "/user/hand/right/input/thumbstick/touch"});
        }
        return b;
    };
    // Each try first with the right's added; refused (one path it doesn't know refuses the whole suggestion), the same try as it was,
    // and only then the next, which leaves out more: whichever try the runtime takes, the left's grip, D-pad and View are what they
    // were, with the right's added when it takes them too.
    auto tryWithRight = [&](bool squeeze, bool grip, bool view, bool dpad = false, bool eject = false) {
        return (RightGripMade() && Suggest(kFrame, with(squeeze, grip, view, dpad, true, eject), false)) ||
               Suggest(kFrame, with(squeeze, grip, view, dpad, false, eject), false, false, true);
    };
    // The D-pad's right first, as two tries of their own before all the others (its path not known refuses the whole try): refused, the
    // tries below are exactly as they were.
    g_ejectBound = g_ejectLeft != XR_NULL_HANDLE && (tryWithRight(true, false, true, true, true) || tryWithRight(false, true, true, true, true));
    if (g_ejectBound)
        Log("Controllers: the Frame's D-pad right bound: X's job with the gun in the left hand");
    else if (g_ejectLeft != XR_NULL_HANDLE)
        Log("Controllers: the Frame's D-pad right not taken: X alone ejects (the bindings as before)");
    if (!g_ejectBound && !tryWithRight(true, false, true, true) && !tryWithRight(false, true, true, true) &&
        !tryWithRight(true, false, true) && !tryWithRight(false, true, true) &&
        !tryWithRight(true, false, false) && !tryWithRight(false, true, false))
        Suggest(kFrame, with(false, false, false), false);
    // The HP Reverb G2, Windows Mixed Reality, HTC Vive's wands, the Vive Cosmos, the Vive Focus 3 and the Pico 4 (xrprofiles.h).
    SuggestOthers();
    // Anything else: at least aim and fire.
    Suggest("/interaction_profiles/khr/simple_controller",
            {{g_aim, "/user/hand/right/input/aim/pose"}, {g_fire, "/user/hand/right/input/select/click"}});
}

// The fist fights' guard (qtefight.h's Guard; build\designs\qte_fights.md 3.5): while a fight's prompt is up, a key-down of E, Space, F, Z or either
// mouse button that isn't its answer never reaches the game, whatever sends it (a wrong quick-time key fails the fight): the right trigger's fire, the
// left's aim, the jump (the right stick's click) and the use button, the stick's prone, the grenade launcher's shot. Releases always go; a key already down as the prompt opens
// makes no new press; outside prompts nothing is held up (a never-stopped fight's triggers live on in free play with their gates shut). Set each
// frame by QteStep (version 2's step, the render thread, as every send here); it lapses 0.25 s after it isn't set again (the headset off).
qtefight::Guard g_fightGuard;
const char* g_sender = nullptr;  // what sends the key or button now, for the guard's line (null: the mod)
struct Sender {
    const char* was;
    explicit Sender(const char* who) : was(g_sender) { g_sender = who; }
    ~Sender() { g_sender = was; }
    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;
};

// The game's action each of the mod's keys stands for (keybind.h), its key the player's; -1 for none (sent as it is).
int BindingOf(WORD scan) {
    switch (scan) {
    case kScanW: return keybind::kForward;
    case kScanS: return keybind::kBack;
    case kScanA: return keybind::kLeft;
    case kScanD: return keybind::kRight;
    case kScanSpace: return keybind::kJump;
    case kScanCtrl: return keybind::kCrouchHold;
    case kScanX: return keybind::kCrouch;
    case kScanZ: return keybind::kProne;
    case kScanE: return keybind::kInteract;
    case kScanR: return keybind::kReload;
    case kScanShift: return keybind::kSprint;
    case kScanG: return keybind::kGrenade;
    case kScan1: return keybind::kSlot1;
    case kScan2: return keybind::kSlot2;
    case kScan4: return keybind::kSlot5;
    case kScan3: return keybind::kSlot4;
    case kScan6: return keybind::kSlot7;
    case kScanF: return keybind::kQteFastMelee;
    case kLogQteE: return keybind::kQteInteractDrag;
    case kLogQteSpace: return keybind::kQteJumpClimb;
    case kLogQteZ: return keybind::kQteCrouchDuck;
    default: return -1;
    }
}

// The key one of the mod's keys goes down as now: the player's for its action (today's without the settings read).
keybind::Out KeyNow(WORD scan) {
    const int binding = BindingOf(scan);
    if (binding < 0) {
        keybind::Out o;
        o.dik = static_cast<uint8_t>(scan & 0xFF);
        return o;
    }
    return keybind::Current()->key[binding];
}

// Two of the mod's keys on one key now.
bool SameKey(WORD a, WORD b) {
    if (a == b)
        return true;
    const keybind::Out ka = KeyNow(a), kb = KeyNow(b);
    return ka.dik && ka.dik == kb.dik;
}

// The quick-time keys (qte::Key bits) a key itself is to the game now: the quick-time actions proper on it (keybind.h's QuickTimeOn; E, F, Space
// and Z with the game's default keys), whichever of the mod's keys it goes down as. The fights' guard asks by these alone (a wrong quick-time key
// fails a fight): with use moved onto F, Y's press is FastMelee's F to a fight (held up at an E prompt), never use's E (the review of 2026-11-25).
// With the game's default keys every key's are as they always were (E, Space, F and Z their own; the rest none).
unsigned QteKeyOfPhysical(uint8_t dik) {
    return qtefight::KeysOfQuickTime(keybind::QuickTimeOn(*keybind::Current(), dik));
}

// Each of the mod's keys' last press as it went: its release goes to the same key, whatever the settings say by then (the file can change).
struct SentAs {
    bool down = false;
    keybind::Out as;
};
SentAs g_sentAs[0x200];

// A key of the mod's with nothing to press (its action with no key the mod can send in the player's settings: keybind.h): said once a key.
void SayNoKey(int binding) {
    static bool s_said[keybind::kKeyCount] = {};
    if (binding < 0 || binding >= keybind::kKeyCount || s_said[binding])
        return;
    s_said[binding] = true;
    char name[40];
    Log("Input: %s not pressed: the game's controls have no key for it the mod can press (it was %s; bind a key to it in the game's controls)",
        keybind::kKeys[binding].action, keybind::KeyName(keybind::kKeys[binding].dik, name, sizeof(name)));
}

// The game's grenade throw held down for grenades by hand (GrenadeKey): when it was pressed, for its 2 s at most.
bool g_grenadeKey = false;
ULONGLONG g_grenadeKeyAt = 0;
constexpr ULONGLONG kGrenadeKeyMost = 2000;

// A key-down the guard holds up now: said once a prompt and key.
bool HeldUp(unsigned key, bool down) {
    const qtefight::Pass p = qtefight::GuardKey(g_fightGuard, key, down, GetTickCount64());
    if (p.say) {
        const char* name = qte::KeyName(key);
        if (std::strncmp(name, "the ", 4) == 0)
            name += 4;
        if (g_fightGuard.answer)
            Log("QTE fight: %s's %s held up (%s awaited)", g_sender ? g_sender : "the mod", name, qtefight::ActionOfKey(g_fightGuard.answer));
        else
            Log("QTE fight: %s's %s held up (a fight's prompt is up with nothing safe to press: two prompts, or a wrong gate open)", g_sender ? g_sender : "the mod",
                name);
    }
    return p.drop;
}

// Every key the mod has down for the game (heldkeys.h), by the key that went (the player's for its action: keybind.h's key code, extended keys
// over 0x80): each of SendKey's sends that went noted, so LetGoAtExit lets go of whatever is still down as bf3 ends or crashes, whoever held it;
// a release Windows refused owed, and sent again alone (KeepKeysUp).
heldkeys::Down g_keysDown;
// Once LetGoAtExit has let go of everything (a crash handed on, bf3's end), nothing goes down again: a crash's other threads run on till the process
// ends, and a key pressed again then stayed down (the check of d4ec848, finding C). KeysBack opens them again, for a crash the game's own filter took
// and played on from (it never has: every crash in the logs is its log's last lines).
std::atomic<bool> g_keysClosed{false};

// One of SendKey's sends noted as it went (heldkeys::Note: the mod's own record, shared with nothing: the injector stays the cleared file, its let-go
// after a kill its own ten keys); a release Windows refused said once, till it goes (since when, for KeepKeysUp's line).
ULONGLONG g_owedSince[256] = {};
void NoteKey(uint8_t dik, bool down, bool went) {
    const bool owedWas = dik && g_keysDown.owed[dik];
    const ULONGLONG now = GetTickCount64();
    heldkeys::Note(g_keysDown, dik, down, went, now);
    if (dik && g_keysDown.owed[dik] && !owedWas) {
        g_owedSince[dik] = now;
        char name[40];
        Log("Input: %s's release refused by Windows (SendInput took nothing: a window of higher rights or the secure desktop in front): still down for "
            "every window, sent again alone once a second till it goes",
            keybind::KeyName(dik, name, sizeof(name)));
    }
}

// One of the mod's keys (kScan*, kLogQte*: the game's action it stands for) down or up, as the key the player has that action on (keybind.h; the
// game's default key without the settings read, as before). A release goes to the key its press went to. The fights' guard looks at the key that
// goes, by what it is to the game (QteKeyOfPhysical), never by the mod's name for it: a key moved onto a quick-time action's key is held up as
// that key, and a quick-time action's own key as its action.
void SendKey(WORD scan, bool down) {
    if (down && g_keysClosed.load(std::memory_order_relaxed))
        return;  // (everything let go for the process's end: LetGoAtExit)
    SentAs& sent = g_sentAs[scan & 0x1FF];
    const keybind::Out key = !down && sent.down ? sent.as : KeyNow(scan);
    const int binding = BindingOf(scan);
    if (HeldUp(QteKeyOfPhysical(key.dik), down))
        return;
    sent.down = down;
    if (down)
        sent.as = key;
    if (!key.dik) {
        if (down)
            SayNoKey(binding);
        return;
    }
    INPUT in{};
    in.type = INPUT_KEYBOARD;
    in.ki.wScan = keybind::ScanOf(key.dik);
    in.ki.dwFlags = KEYEVENTF_SCANCODE | (keybind::Extended(key.dik) ? KEYEVENTF_EXTENDEDKEY : 0) | (down ? 0 : KEYEVENTF_KEYUP);
    NoteKey(key.dik, down, SendInput(1, &in, sizeof(in)) == 1);
}

// One of the mod's keys down on that key by its own record (SendKey's last send of it a press: g_sentAs), whatever Windows did with it.
bool ModHoldsKey(uint8_t dik) {
    for (const SentAs& s : g_sentAs)
        if (s.down && s.as.dik == dik)
            return true;
    return false;
}

// The owed releases (heldkeys::SendOwed): each key whose release Windows refused, still down in its state for every window, sent again alone once a
// second, whatever window is in front, while the mod doesn't hold it again itself, till Windows takes it; then said, with how long it took. Sync's
// first step each frame, and LetGo's while Sync doesn't run, as the mouse buttons' lone releases (KeepButtonsUp). Before (the check of d4ec848,
// finding B) a refused release was never sent again while bf3 ran: Left Ctrl held by the stick with the headset off, Task Manager opened (its Shift
// and Esc then Ctrl, Shift and Esc), and Ctrl stayed down in every window, the soldier stuck crouched back in the game (it takes no X with it down).
void KeepKeysUp() {
    const ULONGLONG now = GetTickCount64();
    bool went[256] = {};
    const auto send = [&went](uint8_t dik) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wScan = keybind::ScanOf(dik);
        in.ki.dwFlags = KEYEVENTF_SCANCODE | (keybind::Extended(dik) ? KEYEVENTF_EXTENDEDKEY : 0) | KEYEVENTF_KEYUP;
        went[dik] = SendInput(1, &in, sizeof(in)) == 1;
        return went[dik];
    };
    if (!heldkeys::SendOwed(g_keysDown, now, ModHoldsKey, send))
        return;
    for (unsigned dik = 1; dik < 256; ++dik) {
        if (!went[dik])
            continue;
        char name[40];
        Log("Input: %s's lone release taken by Windows %.1f s after its release was refused (up for every window now)",
            keybind::KeyName(dik, name, sizeof(name)), static_cast<double>(now >= g_owedSince[dik] ? now - g_owedSince[dik] : 0) / 1000.0);
    }
}

// A click reaches the game and also the window under the pointer, so a press only goes with the
// pointer on BF3's window (window.cpp): on the taskbar's "Show desktop" corner, every shot
// minimised the game (2026-10-30). A release always goes, so a button never sticks down.
std::atomic<bool> g_holdZoom{false};  // weapon.txt "zoom 1": the game's zoom (right mouse) held
std::atomic<ULONGLONG> g_sprintAt{0};  // when sprint (the left stick's click) was last held
std::atomic<float> g_rightTrigger{0.0f};  // how far the right trigger is pulled (0-1)
bool g_mouseDown[2] = {};  // left, right: as the game was last sent them
// The mod's own last release of each button refused by Windows (SendInput took nothing: a window of higher rights or the secure desktop in front), not
// sent since: Windows then has the button down as well, from the mod's press (KeepButtonsUp sends a lone one, and reads that hold as the mod's own).
bool g_upRefused[2] = {};

bool GameHasFocus();

// The fire button's sends said in the log with whether bf3 had the focus (inputrules.h's StepSay: a few a second at most, the rest counted into the next
// line): a release that went while another window was in front may never reach the game, which then fires by itself (KeepButtonsUp). went: SendInput
// took it.
inputrules::SayState g_fireSay;
void SayFireSend(bool down, bool went) {
    const bool front = GameHasFocus();
    const inputrules::SayOut say = inputrules::StepSay(g_fireSay, GetTickCount64(), front);
    if (!say.say)
        return;
    char where[112] = "bf3 in front";
    if (!front) {
        char name[64] = "";
        const HWND window = GetForegroundWindow();
        if (!window || !GetClassNameA(window, name, sizeof(name)))
            strcpy_s(name, "none");
        snprintf(where, sizeof(where), "bf3 not in front: the window in front of class %s; the game may not see it", name);
    }
    char quiet[96] = "";
    if (say.quiet > 0)
        snprintf(quiet, sizeof(quiet), "; %d sends not said before it, %d of them with bf3 not in front", say.quiet, say.quietAway);
    Log("Input: the fire button %s %s (%s%s)", down ? "down" : "up", went ? "sent" : "refused by Windows (SendInput took nothing)", where, quiet);
}

void SendMouseButton(bool left, bool down) {
    bool& sent = g_mouseDown[left ? 0 : 1];
    if (down == sent)
        return;
    if (down && g_keysClosed.load(std::memory_order_relaxed))
        return;  // (everything let go for the process's end: LetGoAtExit)
    if (HeldUp(left ? qte::kKeyLeftMouse : qte::kKeyRightMouse, down))
        return;  // (a fight's prompt: left up, so its release goes nowhere and a later press may go)
    if (!window::PointerOnGame() && down) {
        static ULONGLONG lastLog = 0;
        if (GetTickCount64() - lastLog > 1000) {
            lastLog = GetTickCount64();
            Log("Input: a %s click held back; the mouse pointer couldn't be put on the game's window",
                left ? "fire" : "right");
        }
        return;
    }
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = left ? (down ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP)
                         : (down ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_RIGHTUP);
    const bool went = SendInput(1, &in, sizeof(in)) == 1;
    sent = down;
    g_upRefused[left ? 0 : 1] = !down && !went;  // (a press of its own after it: its release to come)
    if (left)
        SayFireSend(down, went);
}

// One button's release alone, past SendMouseButton's own record (it's up there already: KeepButtonsUp sends this only while the mod holds the button
// nowhere), so a release the game never saw reaches it. g_mouseDown is left as it is. False when SendInput took nothing.
bool SendLoneRelease(bool left) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = left ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_RIGHTUP;
    return SendInput(1, &in, sizeof(in)) == 1;
}

void SendMouseMove(int dx) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dx = dx;
    in.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &in, sizeof(in));
}

double NowMs() {
    static LARGE_INTEGER frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return 1000.0 * static_cast<double>(now.QuadPart) / static_cast<double>(frequency.QuadPart);
}

// Injected input goes to whichever window has focus; never type into anything but BF3.
bool GameHasFocus() {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}

// Moves the mouse at g_turnRate, carrying the fractions over. It stops on its own when the frames
// stop asking (a loading screen, a stalled game) or BF3 loses focus.
DWORD WINAPI TurnThread(LPVOID) {
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    double carry = 0.0, last = NowMs();
    for (;;) {
        LARGE_INTEGER due;
        due.QuadPart = -10000;  // 1 ms
        if (timer && SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE))
            WaitForSingleObject(timer, INFINITE);
        else
            Sleep(1);
        const double now = NowMs(), elapsed = std::min(now - last, 20.0);
        last = now;
        const float rate = g_turnRate.load();
        if (rate == 0.0f || now - g_turnLast.load() > 50.0 || !GameHasFocus()) {
            carry = 0.0;
            continue;
        }
        carry += rate * elapsed / 1000.0;
        if (int dx = static_cast<int>(carry)) {  // toward zero, the rest carried
            carry -= dx;
            SendMouseMove(dx);
        }
    }
}

// How far the stick at x (-1 to 1) is past its dead zone (0 to 1). (mountgun.h's, where the seat's routing test runs it.)
float TurnAmount(float x) {
    return mountgun::StickAmount(x);
}

void NoteTurning() {
    const double now = NowMs();
    if (now - g_turnLast.load() > 40.0)
        g_turnSince.store(now);
    g_turnLast.store(now);
}

// The mouse thread's speed for the stick at x (inside the dead zone: none). turn_speed is the
// mouse counts of a 72nd of a second at full deflection.
void SetMouseTurn(float x) {
    const float amount = TurnAmount(x);
    if (amount == 0.0f) {
        g_turnRate.store(0.0f);
        return;
    }
    if (!g_turnThread) {
        g_turnThread = true;
        if (HANDLE t = CreateThread(nullptr, 0, TurnThread, nullptr, 0, nullptr))
            CloseHandle(t);
    }
    NoteTurning();
    g_turnRate.store(mountgun::MouseTurnRate(x, config::Get().turnSpeed));  // (amount * turn_speed * 72, the stick's sign)
}

// The stick turn seen from frame to frame while it turns steadily: 0 = the game's own camera as
// built (views.cpp), 1 = what is shown (the look yaw written this frame against the controller's,
// xr_runtime.cpp). Even steps are a smooth turn; a frame without a step and then a double one is a
// stutter. Logged once a second while turning.
struct TurnSteps {
    const char* name;
    float lastYaw = 0.0f;
    bool haveLast = false;
    std::vector<float> steps;  // degrees
    float net = 0.0f;          // the steps with their signs (degrees): which way it turned
    ULONGLONG lastLog = 0;
};
TurnSteps g_turnSteps[2] = {{"the game's camera"}, {"shown"}};

bool TurningSteadily() {
    const double now = NowMs();
    return now - g_turnLast.load() < 40.0 && now - g_turnSince.load() > 100.0;
}

// A mapping's own name, for the fights' guard's line.
const char* MappingWho(const Mapping& m) {
    return m.action == &g_fire     ? "the right trigger"
           : m.action == &g_ads    ? "the left trigger"
           : m.action == &g_jump   ? "the right stick's click"
           : m.action == &g_use    ? "the use button"
           : m.action == &g_crouch ? "the crouch"
                                   : "a button";
}

void Press(const Mapping& m, bool down) {
    const Sender who(g_sender ? g_sender : MappingWho(m));
    if (m.output == Output::Key)
        SendKey(m.scan, down);
    else
        SendMouseButton(m.output == Output::LeftMouse, down);
}

ULONGLONG g_rLetGoAt = 0;  // when R was last let go here (0 never): the game's reload just done (GameReloadSince)
ULONGLONG g_pickupRLetGoAt = 0;  // ... when it was last let go after X held's pickup held it (0 never: PickupRSince)
ULONGLONG g_promptRAt = 0;  // when X held last pressed R for a scripted prompt on the reload key (0 never: PromptRSince; the roof's AT4)
// X held with a tube shotgun whose shells go in by hand: when R is to go down (0: not waiting), a moment after ammo::TubeAsk.
ULONGLONG g_tubeRAt = 0;
constexpr ULONGLONG kTubeRDelay = 60;

void PressR(bool down) {
    if (down != g_rDown) {
        SendKey(kScanR, down);
        g_rDown = down;
        if (!down)
            g_rLetGoAt = GetTickCount64();
    }
    if (!down) {
        if (g_rForPickup)
            g_pickupRLetGoAt = GetTickCount64();
        g_rForPickup = g_rForPrompt = false;
    }
}

// Y (use) held 0.7 s goes between the launcher and the rifle, for when the left controller isn't there (its D-pad is the
// plain way; the user's left controller slept through the first try, 2026-11-02). Each pick is a key held 0.3 s: a tap of
// 0.1 s through the game's keyboard read didn't always take.
constexpr ULONGLONG kHoldToSwap = 700, kSelectPress = 300;
ULONGLONG g_useSince = 0, g_selectUntil = 0;
// The use button's E held till then for a hand's use of a prompt on the interact key, the game's own use not as read (TapPromptKey; 0 none), or for a
// free hand's click with no prompt the mod sees (TapInteract: byClick, the grip as the use key).
ULONGLONG g_useTapUntil = 0;
bool g_useTapByClick = false;
bool g_useSwapped = false, g_toLauncher = true;
WORD g_selectScan = 0;

// When the mod last held the knife's key (6, as the player's bindings have it): B's, the rib's draw (knifehip's In::knifeKeyAt: a knife come up just
// after it came by the mod's own key, never the game's own forced knife).
std::atomic<ULONGLONG> g_knifeKeyAt{0};

void HoldSelect(WORD scan) {
    if (scan && scan == slotkeys::ScanOfKey(6))
        g_knifeKeyAt.store(GetTickCount64(), std::memory_order_relaxed);
    if (g_selectScan && g_selectScan != scan)
        SendKey(g_selectScan, false);
    if (g_selectScan != scan)
        SendKey(scan, true);
    g_selectScan = scan;
    g_selectUntil = GetTickCount64() + kSelectPress;
    ammo::Picked(scan == kScan1 ? 0 : scan == kScan2 ? 1 : -1);  // (the slot told to come up: two guns of one kind told apart by it)
}

// A slot's key: 0 key 1 (the rifle), 1 key 2 (the Stinger, or whatever the game keeps in slot 1), 5 key 4 (the launcher); 0 for a slot no key reaches.
int KeyOfSlot(int slot) {
    return slot == 0 ? 1 : slot == 1 ? 2 : slot == 5 ? 4 : 0;
}

WORD ScanOfSlot(int slot) {
    return slot == 0 ? kScan1 : slot == 1 ? kScan2 : slot == 5 ? kScan4 : WORD{0};
}

// The user's last pick (LastPickAt: holsters put the gun the game gives after it into the right hand): when (GetTickCount64, 0 none), its slot (-1 X
// held's pickup), and how many in all (two frames can share one tick). Never holsters' own keys (SelectSlot). Sync's own, the render thread.
ULONGLONG g_pickAt = 0;
int g_pickSlot = -1;
unsigned g_picks = 0;

void NotePick(int slot) {
    g_pickAt = GetTickCount64();
    g_pickSlot = slot;
    ++g_picks;
}

// The gun put away and its place, for input's lines: "the M416 at the right shoulder" (hands::StowedWhere), else "the gun put away".
void StowedWords(char* out, size_t size) {
    const char* where = hands::StowedWhere();
    snprintf(out, size, "%s", where && where[0] ? where : "the gun put away");
}

// A slot's gun in the picks' lines, as ammo read the slots this frame (nothing read of the game here): its name in the guns' table ("the Javelin"),
// else its blueprint's last part ("the FGM148_SP"), else none (""): false.
bool SlotGunName(int slot, char* out, size_t size) {
    out[0] = 0;
    if (slot < 0)
        return false;
    if (const recoilguns::Row* row = ammo::RowInSlot(slot)) {
        snprintf(out, size, "the %s", row->name);
        return true;
    }
    const char* name = ammo::NameInSlot(slot);
    if (!name || !name[0])
        return false;
    const char* last = std::strrchr(name, '/');
    snprintf(out, size, "the %s", last ? last + 1 : name);
    return true;
}

// The launcher pick's slot (slotkeys::LauncherPickSlot: slot 5 where slot 5's gun is a launcher and slot 1's is known to be none, else slot 1 whenever it
// holds a weapon, else slot 5), from this frame's state as ammo read it; why: the words of its reason for its line ("a launcher in slot 5, slot 1's 870
// MCS not one").
int LauncherSlot(char* why = nullptr, size_t whySize = 0) {
    const bool carried1 = ammo::SecondaryCarried(), known1 = ammo::RowInSlot(1) != nullptr, launcher1 = ammo::LauncherInSlot(1),
               launcher5 = ammo::LauncherInSlot(5);
    const int slot = slotkeys::LauncherPickSlot(carried1, known1, launcher1, launcher5);
    if (why && whySize) {
        char one[96];
        if (!SlotGunName(1, one, sizeof(one)))
            snprintf(one, sizeof(one), "its gun");
        if (!carried1)
            snprintf(why, whySize, "%s", ammo::SlotCarried(5) ? "nothing in slot 1" : "nothing in slot 1 either");
        else if (launcher1)
            snprintf(why, whySize, "a launcher in slot 1");
        else if (!known1)
            snprintf(why, whySize, "slot 1's %s not known to the guns' table, slot 1 as before", one + (std::strncmp(one, "the ", 4) == 0 ? 4 : 0));
        else if (!launcher5)
            snprintf(why, whySize, "no launcher in slot 5, slot 1's gun as before");
        else
            snprintf(why, whySize, "a launcher in slot 5, slot 1's %s not one", one + (std::strncmp(one, "the ", 4) == 0 ? 4 : 0));
    }
    return slot;
}

// A pick of the user's (the D-pad, Touch's menu button, Y held: lead "Y held: "; what: "the launcher", "the rifle" or "the second gun"; why: its reason's
// words, or null):
// recorded (LastPickAt), then its key held (HoldSelect). Its line names the slot's gun ("the Javelin (slot 5, key 4)"), and says when the slot is the
// game's weapon already. One that would raise the gun put away at its place (hands::PickIsOwnSlot: the game's weapon already, and the game ignores its own
// weapon's key) sends no key: holsters draw that gun into the right hand at the next hands::Update. Another slot's, with the gun put away, goes as ever:
// the game's switch, its gun into the right hand (holster.h's Arrive goes by the pick's time).
void Pick(int slot, const char* lead, const char* what, const char* why) {
    NotePick(slot);
    const int key = KeyOfSlot(slot);
    char gun[128], name[96];
    if (SlotGunName(slot, name, sizeof(name)))
        snprintf(gun, sizeof(gun), "%s (slot %d, key %d)", name, slot, key);
    else
        snprintf(gun, sizeof(gun), "slot %d (key %d), %s", slot, key, ammo::SlotCarried(slot) ? "its gun's name not read" : "empty");
    const char* const already = ammo::GameSlot() == slot ? " (already the game's weapon)" : "";
    const char* const colon = why && why[0] ? ": " : "";
    why = why ? why : "";
    char where[128];
    if (hands::PickIsOwnSlot(slot)) {
        StowedWords(where, sizeof(where));
        Log("Input: %s%s picked: %s, the key not sent (%s is the game's weapon already): holsters are to draw it from its place into the right hand%s%s",
            lead, what, gun, where, colon, why);
        return;
    }
    const bool stowed = hands::GunStowed();
    HoldSelect(ScanOfSlot(slot));
    if (stowed) {
        StowedWords(where, sizeof(where));
        Log("Input: %s%s picked: %s with nothing in the hands (%s): the game's switch, into the right hand%s%s%s", lead, what, gun, where, colon, why,
            already);
    } else {
        Log("Input: %s%s picked: %s%s%s%s", lead, what, gun, colon, why, already);
    }
}

// The picks the user asks for (the D-pad's or the trackpads' launcher and rifle picks, Touch's menu button between the two, Y held; weapon.txt pickpress
// through the same, PickPressStep).
enum class PickAsk : int { kNone = 0, kLauncher = 1, kRifle = 2, kSwap = 3, kY = 4 };

// The rifle pick's last press with the rifle up in a hand that raised it (slotkeys::RifleUpPress; GetTickCount64, 0 none): a second within
// slotkeys::kRifleTwiceMs raises slot 1 where three guns are carried (RiflePickSlot). Any other pick, or a press that raised slot 1, clears it.
ULONGLONG g_rifleUpPressAt = 0;

// A pick asked for, at its press (Y held at its hold): refused while the game's gun lies on the ground or flies into a hand (free hands draw it there only
// while it's the game's weapon: no pick till a hand has it; put away at its place, holsters, it may be picked), said naming it. Otherwise its slot by
// slotkeys.h's rules: the launcher pick's LauncherSlot; the rifle's RiflePickSlot (slot 0, or slot 1 pressed twice with the rifle up in a hand where three
// guns are carried); Touch's button and Y held by SwapSlot (with three guns the three in turn, the rifle, the launcher, slot 1's gun; else toward the
// launcher from slot 0, toward the rifle from the launcher pick's slot, otherwise the toggle as before), the toggle kept for the next. Its line (Pick)
// says why.
void PickAsked(PickAsk ask) {
    const char* const lead = ask == PickAsk::kY ? "Y held: " : "";
    const int gameSlot = ammo::GameSlot();
    if (!hands::HoldsGun() && !hands::GunStowed()) {
        g_rifleUpPressAt = 0;
        char gun[96];
        if (!SlotGunName(gameSlot, gun, sizeof(gun)))
            snprintf(gun, sizeof(gun), "the gun");
        Log("Input: %sno weapon picked: %s is on the ground", lead, gun);
        return;
    }
    char why[256], launcherWhy[160];
    const int launcherSlot = LauncherSlot(launcherWhy, sizeof(launcherWhy));
    const bool carried1 = ammo::SecondaryCarried();
    const bool three = slotkeys::ThreeGuns(launcherSlot, carried1);
    const bool swap = ask == PickAsk::kSwap || ask == PickAsk::kY;
    const ULONGLONG now = GetTickCount64();
    // The rifle up in a hand: not put away at its place (its pick draws it there) nor lying (refused above).
    const bool rifleInHand = hands::HoldsGun() && !hands::GunStowed();
    const int slot = swap                         ? slotkeys::SwapSlot(gameSlot, launcherSlot, carried1, g_toLauncher)
                     : ask == PickAsk::kLauncher ? launcherSlot
                                                 : slotkeys::RiflePickSlot(launcherSlot, carried1, gameSlot, rifleInHand,
                                                                           g_rifleUpPressAt ? now - g_rifleUpPressAt : ~0ull);
    g_rifleUpPressAt = ask == PickAsk::kRifle && slotkeys::RifleUpPress(gameSlot, rifleInHand, slot) ? (now ? now : 1) : 0;
    g_toLauncher = slot == 0;  // (as holsters' SelectSlot: the toggle's next from this gun)
    char way[128] = "";
    if (swap) {
        const char* const next = slot == 5 ? "the launcher" : slot == 1 ? "slot 1's gun" : "the rifle";
        if (three && (gameSlot == 0 || gameSlot == 5 || gameSlot == 1))
            snprintf(way, sizeof(way), "the three in turn: the game's weapon in slot %d, %s next", gameSlot, next);
        else if (gameSlot == 0)
            snprintf(way, sizeof(way), "toward the launcher: the game's weapon in slot 0");
        else if (gameSlot >= 0 && gameSlot == launcherSlot)
            snprintf(way, sizeof(way), "toward the rifle: the game's weapon in slot %d, the launcher pick's", gameSlot);
        else if (gameSlot >= 0)
            snprintf(way, sizeof(way), "the toggle: the game's weapon in slot %d", gameSlot);
        else
            snprintf(way, sizeof(way), "the toggle: the game's weapon not read");
    }
    if (slot == launcherSlot) {  // (the launcher pick's slot is 1 or 5, never the rifle's; the rifle pick raises slot 1 only with three guns, slot 5 the launcher's)
        snprintf(why, sizeof(why), "%s%s%s%s", launcherWhy, way[0] ? " (" : "", way, way[0] ? ")" : "");
        Pick(launcherSlot, lead, "the launcher", why);
        return;
    }
    if (slot == 1) {
        char five[96];
        if (!SlotGunName(5, five, sizeof(five)))
            snprintf(five, sizeof(five), "slot 5's gun");
        if (swap)
            snprintf(why, sizeof(why), "%s (the launcher pick raises %s)", way, five);
        else
            snprintf(why, sizeof(why), "the rifle's pick pressed twice with the rifle up (the launcher pick raises %s)", five);
        Pick(1, lead, "the second gun", why);
        return;
    }
    snprintf(why, sizeof(why), "%s", way);
    Pick(slot, lead, "the rifle", why);
}

// weapon.txt "pickpress launcher|rifle|swap|y" (StartPickPress, the reader's thread; Sync's either branch takes it, PickPressStep): one press of that
// pick through PickAsked, as the buttons' (its refusals too: none in a gun's seat, none while the gun lies on the ground), for the in-game runbook with
// nobody in the headset (docs/research/javelin.md): only with the stand-in on, neither controller tracked and the game in front (xhold's rules), refused
// and said otherwise. Written once and taken out (a read with the line in it presses again).
std::atomic<int> g_pickPress{0};

void PickPressStep(bool leftTracked, bool rightTracked, bool seated) {
    const int ask = g_pickPress.exchange(0, std::memory_order_relaxed);
    if (!ask)
        return;
    const char* const name = ask == 1 ? "launcher" : ask == 2 ? "rifle" : ask == 3 ? "swap" : "y";
    const char* const off = !g_standIn.load(std::memory_order_relaxed) ? "the stand-in is off (weapon.txt standin 1 first)"
                            : leftTracked || rightTracked             ? "a controller is tracked (a player's own buttons pick)"
                            : !GameHasFocus()                         ? "the game isn't in front"
                                                                      : nullptr;
    if (off) {
        Log("Input: weapon.txt pickpress %s: no press: %s", name, off);
        return;
    }
    Log("Input: a test's press of %s (weapon.txt pickpress %s)",
        ask == 1 ? "the launcher pick" : ask == 2 ? "the rifle pick" : ask == 3 ? "the swap button (Touch's menu button)" : "Y held", name);
    if (seated) {
        Log("Input: no weapon picked: in a gun's seat the picks are quiet (as the buttons)");
        return;
    }
    PickAsked(static_cast<PickAsk>(ask));
}

// The grenade launcher under the rifle, with a hand on its grip (hands::M320HeldBy, either hand): the rifle stays in the game's hand and the trigger of the hand on the
// rifle's pistol grip fires it (the user, 2026-11-05: "I want to be able to shoot at the same time ... the right trigger to work. That has to work"); a pull of the
// trigger of the hand on the launcher's grip is a grenade: the launcher picked by the game's own "switch to the grenade launcher" (the pad's D-pad left: its profile has
// it there only), fired, and the same toggle again back to the rifle. Both switches instant (ammo.cpp: AltDeployTime 0). Key 1 doesn't do for the way back: after a
// shot, empty, the game ignored it (six presses in 2.5 s), and pressed as it fired it kept the game from reloading it. Empty, the game's own reload instead (picked, R
// held a moment, back once its round's in): the user wants "the original reload that the game has" kept; X held with a hand on its grip does it too. (Its reload by
// hand: m320.h.)
enum class M320Shot { kIdle, kSelecting, kFiring, kReloading, kBack };
M320Shot g_m320Shot = M320Shot::kIdle;
ULONGLONG g_m320ShotAt = 0, g_m320IdleUpSince = 0, g_m320BackPressAt = 0, g_m320PickPressAt = 0;
int g_m320LoadedAtShot = 0;
bool g_m320JustReload = false;
// Each trigger's press for the launcher, [0] the left, [1] the right (past 0.6, let go under 0.4), followed every call whichever hand is on its grip; and the hand on
// its grip as last logged (-1 none).
bool g_m320Pulled[2] = {};
int g_m320GripWas = -1;
// R for its reload, held kM320ReloadPress, with the game in front (let go by UpdateM320 or on losing it: ReleaseAll).
WORD g_m320Key = 0;
ULONGLONG g_m320KeyUntil = 0;
constexpr ULONGLONG kM320ReloadPress = 300, kM320Toggle = 200, kM320ToggleAgain = 450;
constexpr unsigned short kPadLauncher = 0x0004;  // the D-pad's left

// weapon.txt "m320shot": as a pull of the trigger of the hand on its grip (a test, nobody in the headset: arms.txt "test m320" for the hand)
std::atomic<bool> g_m320TestShot{false};
// One more each time its round left (kFiring's "fired"): recoil's kick for it (M320Fired).
std::atomic<unsigned> g_m320Fired{0};

// A film round's triggers (SetFilmTrigger: build\freehands.txt "test N", hands.cpp's scripted hands), [0] left, [1] right: the pull last given,
// and whether it was given since the last Sync (not given: let go).
std::atomic<float> g_filmTrigger[2] = {0.0f, 0.0f};
std::atomic<bool> g_filmTriggerGiven[2] = {false, false};
// ... and whether each was given since the launcher's trigger last looked, and when it last found one (GetTickCount64, 0 never). The launcher's
// trigger (UpdateM320Shot, once a frame before Sync; the scripted hands give theirs later in the frame) goes by a hand's film pull while it keeps
// coming, for kFilmPullFor after the last it found, else by that hand's controller: a scripted hand on its grip works it as a real hand does. Timed
// from its own look, not the giving: a slow frame between the two (a still written, a hitch) never hands a held pull to the sleeping controller for
// a call, which let go of it and made the next frame's a second press (a dry pull).
std::atomic<bool> g_filmTriggerNew[2] = {false, false};
ULONGLONG g_filmTriggerSeenAt[2] = {0, 0};
constexpr ULONGLONG kFilmPullFor = 250;  // ms

// weapon.txt "filmtrigger" (StartFilmPull): a film's pulls of one trigger, given at the top of Sync as a scripted hand's are (SetFilmTrigger), so they go
// through FireAlone and FireButton as any pull does (FireBlocked, the kept-back round, the trigger's stop); with the session focused too, while the stand-in
// holds the gun with neither controller tracked and forceheadless on (Sync: inputrules::FilmPullFocusedOff). The hand (-1 none under way), each pull's
// hold, how many, when the first began; the pull last said (its number twice, plus 1 held), and whether it's been said held off. Sync's own but for the
// settings, set by the reader before the hand.
std::atomic<int> g_filmPullHand{-1};
std::atomic<int> g_filmPullCount{0};
std::atomic<ULONGLONG> g_filmPullHold{0}, g_filmPullFrom{0}, g_filmPullAsked{0};
std::atomic<int> g_filmPullSaid{-1};
bool g_filmPullHeldSaid = false;
constexpr ULONGLONG kFilmPullGap = 600;            // ms let go between two pulls (past the trigger's own let-go, below 0.4)
constexpr ULONGLONG kFilmPullWaitMost = 10000;     // ms held off since it was asked for: dropped (a film gone before its pulls)

// True on the frame one of its pulls begins (first said held: inputrules::FilmPullBegins), so Sync lets FireButton's latches go for it as a fresh pull.
bool FilmPullStep() {
    const int hand = g_filmPullHand.load(std::memory_order_acquire);
    if (hand < 0)
        return false;
    const int pulls = g_filmPullCount.load(std::memory_order_relaxed);
    const ULONGLONG hold = g_filmPullHold.load(std::memory_order_relaxed), period = hold + kFilmPullGap;
    const ULONGLONG now = GetTickCount64(), since = now - g_filmPullFrom.load(std::memory_order_relaxed);
    const char* name = hand == 0 ? "left" : "right";
    // Real rounds: only into the ground, the stand-in standing in (as every film's real round): the look last written at least 45 degrees down (what the
    // rounds follow: inputrules::FilmPullHeldOff; the stand-in's head says nothing of it, its gun sits higher). Held off, it waits (said once), giving no
    // trigger (a frame without one is let go; one given would stand in for the launcher's trigger too: UpdateM320Shot). Dropped once its pulls had begun
    // (looked at each frame: the look coming up mid-pull ends them), or held off kFilmPullWaitMost since it was asked for: no pulls left over for later.
    float lookYaw = 0.0f, lookPitch = 0.0f;
    const bool written = aim::LastWritten(lookYaw, lookPitch);
    if (const char* why = inputrules::FilmPullHeldOff(g_standIn.load(std::memory_order_relaxed), written, lookPitch)) {
        const bool begun = g_filmPullSaid.load(std::memory_order_relaxed) >= 0;
        char look[64] = "";
        if (written)
            snprintf(look, sizeof(look), " (the look written %+.0f degrees)", lookPitch * 57.29578f);
        if (begun || now - g_filmPullAsked.load(std::memory_order_relaxed) > kFilmPullWaitMost) {
            int was = hand;
            if (g_filmPullHand.compare_exchange_strong(was, -1)) {
                g_filmPullSaid = -1;
                g_filmPullHeldSaid = false;
                if (begun) {
                    input::SetFilmTrigger(hand, 0.0f);  // (a last frame let go, as one that ends: FireButton sees the trigger let go, FireAlone says it)
                    Log("Input: a film's pull of the %s trigger dropped during its pulls: %s%s", name, why, look);
                } else {
                    Log("Input: a film's pull of the %s trigger dropped: held off 10 s since it was asked for (%s%s)", name, why, look);
                }
            }
            return false;
        }
        if (!g_filmPullHeldSaid)
            Log("Input: a film's pull of the %s trigger held off: %s%s; it waits for 10 s from the ask", name, why, look);
        g_filmPullHeldSaid = true;
        g_filmPullFrom.store(now, std::memory_order_relaxed);  // (its pulls from when it may)
        return false;
    }
    g_filmPullHeldSaid = false;
    const int pull = static_cast<int>(since / period);
    if (pull >= pulls) {
        input::SetFilmTrigger(hand, 0.0f);  // (a last frame let go: FireAlone says it)
        g_filmPullHand.store(-1, std::memory_order_relaxed);
        g_filmPullSaid = -1;
        int loaded = 0, spare = 0;
        ammo::Get(loaded, spare);
        Log("Input: a film's pull of the %s trigger: done, %d pull%s (%d rounds loaded, %d spare)", name, pulls, pulls == 1 ? "" : "s", loaded, spare);
        return false;
    }
    const bool held = since % period < hold;
    input::SetFilmTrigger(hand, held ? 1.0f : 0.0f);
    const int said = pull * 2 + (held ? 1 : 0);
    const bool begins = inputrules::FilmPullBegins(g_filmPullSaid.load(std::memory_order_relaxed), said);
    if (said != g_filmPullSaid) {
        g_filmPullSaid = said;
        int loaded = 0, spare = 0;
        ammo::Get(loaded, spare);
        if (held)
            Log("Input: a film's pull of the %s trigger, %d of %d, held %.1f s (%d rounds loaded, %d spare; the look written %+.0f degrees)", name, pull + 1,
                pulls, hold / 1000.0, loaded, spare, lookPitch * 57.29578f);
        else
            Log("Input: a film's pull of the %s trigger, %d of %d, let go (%d rounds loaded, %d spare)", name, pull + 1, pulls, loaded, spare);
    }
    return begins;
}

void M320Back(const char* why) {
    if (g_m320Shot == M320Shot::kFiring)
        SendMouseButton(true, false);
    const bool now = ammo::M320Up() && ammo::M320State() != 5;  // (firing: kBack toggles as soon as it's done)
    if (now)
        pad::PressButtons(kPadLauncher, kM320Toggle);
    g_m320Shot = M320Shot::kBack;
    g_m320ShotAt = GetTickCount64();
    g_m320BackPressAt = now ? g_m320ShotAt : 0;
    Log("Input: the grenade launcher %s: back to the rifle (its own toggle); %d loaded, %d spare", why, ammo::M320Loaded(), ammo::M320Spare());
}

void StartM320(bool reloadOnly) {
    g_m320JustReload = reloadOnly;
    g_m320PickPressAt = 0;
    if (!ammo::M320Up()) {
        pad::PressButtons(kPadLauncher, kM320Toggle);
        g_m320PickPressAt = GetTickCount64();
    }
    g_m320Shot = M320Shot::kSelecting;
    g_m320ShotAt = GetTickCount64();
    Log("Input: the grenade launcher picked to %s (%d loaded, %d spare)", reloadOnly ? "be reloaded by the game" : "fire", ammo::M320Loaded(), ammo::M320Spare());
}

void UpdateM320Shot() {
    const ULONGLONG now = GetTickCount64();
    if (g_m320Key && now >= g_m320KeyUntil) {
        SendKey(g_m320Key, false);
        g_m320Key = 0;
    }
    // Each hand's own trigger, each with its own press: a film round's pull for a hand it moves (one found within kFilmPullFor), else that controller's.
    // Both followed every call, so a trigger already held as its hand takes the grip doesn't fire.
    const float controller[2] = {g_leftTrigger, g_rightTriggerNow};
    bool fresh[2] = {};
    for (int side = 0; side < 2; ++side) {
        if (g_filmTriggerNew[side].exchange(false, std::memory_order_relaxed))
            g_filmTriggerSeenAt[side] = now;
        const ULONGLONG seenAt = g_filmTriggerSeenAt[side];
        const float pull = seenAt && now < seenAt + kFilmPullFor ? g_filmTrigger[side].load(std::memory_order_relaxed) : controller[side];
        const bool pulled = pull > (g_m320Pulled[side] ? 0.4f : 0.6f);
        fresh[side] = pulled && !g_m320Pulled[side];
        g_m320Pulled[side] = pulled;
    }
    // The hand on its grip (hands::M320HeldBy, a frame old as every hands:: flag here), read once: a fresh pull of its trigger is the launcher's. The test's
    // pull (weapon.txt m320shot) is taken in a call without one; with no hand on its grip, in a call without a fresh pull of the left's, as before (neither
    // is used then).
    const int heldBy = hands::M320HeldBy();
    const int onGrip = heldBy == 0 || heldBy == 1 ? heldBy : -1;
    if (onGrip != g_m320GripWas) {
        g_m320GripWas = onGrip;
        if (onGrip >= 0)
            Log("Input: the grenade launcher's trigger is the %s hand's now (on its grip)", onGrip == 0 ? "left" : "right");
        else
            Log("Input: no hand on the grenade launcher's grip now");
    }
    const bool freshPull = fresh[onGrip >= 0 ? onGrip : 0] || g_m320TestShot.exchange(false);
    switch (g_m320Shot) {
    case M320Shot::kIdle:
        if (freshPull && onGrip >= 0 && ammo::M320Carried()) {
            // Its reload by hand (m320.h): fired, open or swinging shut, the pull is the index on the barrel's release instead (a dry pull, open); ready, a shot as before.
            // Off ("m320byhand 0") or not in use, FireReady is true: as before, the game's own reload on an empty pull.
            if (m320::ByHand() && !m320::FireReady())
                m320::PressRelease();
            else if (ammo::M320Loaded() >= 1) {
                // Free hands: no hand on the rifle's pistol grip (held by its handguard alone), nothing fires, the grenade neither.
                if (hands::FireHand() >= 0)
                    StartM320(false);
                else
                    Log("Input: no hand on the rifle's pistol grip: the grenade doesn't fire");
            } else if (ammo::M320Spare() >= 1)
                StartM320(true);
            else
                Log("Input: the grenade launcher's empty, no rounds left");
        }
        // In the game's hand with nothing asked of it (a pick cut short): the rifle back after 3 s.
        if (g_m320Shot == M320Shot::kIdle && ammo::M320Up()) {
            if (!g_m320IdleUpSince)
                g_m320IdleUpSince = now;
            else if (now - g_m320IdleUpSince > 3000) {
                g_m320IdleUpSince = 0;
                M320Back("in hand with nothing asked of it");
            }
        } else {
            g_m320IdleUpSince = 0;
        }
        break;
    case M320Shot::kSelecting:
        if (ammo::M320Up()) {
            g_m320ShotAt = now;
            if (g_m320JustReload) {
                // Its count left at 0 for the game (it's kept at 1 otherwise: ammo.cpp), and R held a moment.
                if (!ammo::M320GameReload()) {
                    M320Back("couldn't be left empty for the game's reload");
                    break;
                }
                g_m320Shot = M320Shot::kReloading;
                if (!g_m320Key) {
                    SendKey(kScanR, true);
                    g_m320Key = kScanR;
                    g_m320KeyUntil = now + kM320ReloadPress;
                }
            } else {
                g_m320LoadedAtShot = ammo::M320Loaded();
                g_m320Shot = M320Shot::kFiring;
                const Sender who("the grenade launcher's shot");
                SendMouseButton(true, true);  // (the fire mapping holds it too while the headset's on: the same button, sent once)
            }
        } else if (now - g_m320ShotAt > 1500) {
            M320Back("didn't come into hand in 1.5 s");
        } else if (g_m320PickPressAt && now - g_m320PickPressAt > kM320ToggleAgain && (ammo::M320State() == 0 || ammo::M320State() == 3)) {
            // Its pick dropped: pulled just as the game was still switching back to the rifle after its own reload (0.13 s after, 2026-11-05: "didn't come into hand"),
            // the toggle went nowhere. Pressed again, as the way back is.
            pad::PressButtons(kPadLauncher, kM320Toggle);
            g_m320PickPressAt = now;
            Log("Input: the grenade launcher's pick pressed again (it hadn't come into hand: its state %d)", ammo::M320State());
        }
        break;
    case M320Shot::kFiring:
        if (ammo::M320Loaded() < g_m320LoadedAtShot) {
            g_m320Fired.fetch_add(1, std::memory_order_relaxed);
            M320Back("fired");
        } else if (now - g_m320ShotAt > 600)
            M320Back("didn't fire in 0.6 s");
        break;
    case M320Shot::kReloading: {
        // Back once it's ready (state 2): a toggle as its reload ends (11, 12) was dropped, and the next took it round again (2026-11-05).
        static ULONGLONG s_loadedAt = 0;
        if (ammo::M320Loaded() >= 1) {
            if (!s_loadedAt)
                s_loadedAt = now;
            if (ammo::M320State() == 2 || now - s_loadedAt > 800) {
                s_loadedAt = 0;
                M320Back("reloaded by the game");
            }
        } else if (now - g_m320ShotAt > 4500) {
            s_loadedAt = 0;
            M320Back("not reloaded in 4.5 s");
        }
        break;
    }
    case M320Shot::kBack:
        // The toggle again while it's still in hand and not firing (it fires for a frame or two: a toggle then may be dropped), every 0.45 s, for up to 2.5 s. (Toggled
        // away while it reloads, its reload's called off: rlWeaponSwitchCancelsUnfinishedReload.)
        if (!ammo::M320Up()) {
            g_m320Shot = M320Shot::kIdle;
        } else if (now - g_m320ShotAt > 2500) {
            g_m320Shot = M320Shot::kIdle;
            Log("Input: the grenade launcher still in hand 2.5 s after it was toggled back to the rifle (its state %d)", ammo::M320State());
        } else if (ammo::M320State() != 5 && now - g_m320BackPressAt > kM320ToggleAgain) {
            pad::PressButtons(kPadLauncher, kM320Toggle);
            g_m320BackPressAt = now;
            Log("Input: toggled back to the rifle again: the grenade launcher's state %d", ammo::M320State());
        }
        break;
    }
}

// Crouch and prone on the right stick (the user, 2026-11-05; B's crouch taken off): "the right analog stick flicked down" crouches, "flicked downwards and held" goes prone, both
// stay ("they're also toggled"), and "to get up from crouching or proning ... flick the analog stick up" (stance.h: the gestures, the keys, the rules; from standing the
// crouch goes the moment the stick crosses down, the stand the moment it crosses up, prone held on from the crouch: the owner's "zero latency", 2026-11-26). On the game's own pose
// (poseread.h, the owner's "if I flick up, I crouch", 2026-11-19): read each frame, the headset on or not (WatchPose, from xr_runtime.cpp's frame), the stick's one key a change
// pressed from it and its taking watched; without the read, the mod's belief by the same rules. The game's own keys for them (its profile): X its crouch toggle, Z its prone
// toggle, each held 0.3 s (a tap of 0.1 s through its keyboard read didn't always take).
stance::State g_stanceState;
std::atomic<bool> g_stanceProne{false};
std::atomic<ULONGLONG> g_stanceChangedAt{0};
// A prompt on the game's crouch-and-hold (Left Ctrl: usepoint::ClutchPrompt) the game targets now, for the stick's crouch (stance.h's Frame::clutch),
// its words and hold kept for the lines; and their lines: the game's input showing Left Ctrl held (its Clutch, qtewatch's Frame::clutchSeen, set by
// QteStep) once the stick's crouch-and-hold is down, said once a hold; the prompt it was taken at, and whether it's still the game's target.
pickups::UsePoint g_clutchPrompt;
bool g_clutchPromptUp = false;
bool g_clutchSeen = false, g_clutchSeenRead = false;
bool g_clutchSeenSaid = false, g_clutchPromptSaid = false;
uint32_t g_clutchEntity = 0;
// The game's pose as last read (WatchPose), the soldier it was read from, and the reader's own state.
poseread::Pose g_pose;
uint32_t g_poseBase = 0;
enum class PoseProved { kNotYet, kYes, kNo };
PoseProved g_poseProved = PoseProved::kNotYet;
bool g_poseMissSaid[8] = {};
bool g_poseSeated = false;  // this frame the player sits in a vehicle's seat (mountseat::InVehicle): nothing read from its +0x3D8 (WatchPoseFrame)
// The player's soldier on foot as the last read had it (OnFoot): 1 yes, 0 another object (a seat), -1 not known. Any thread.
std::atomic<int> g_onFootNow{-1};
// The player's own character's physics as the last read had it (PlayerPhysics: proved by its vtable, its poses read or not), 0 none. Any thread.
std::atomic<uint32_t> g_playerPhysics{0};
int g_poseLines = 0;
constexpr int kMostPoseLines = 3000;  // (a run's: a few changes a minute)
poseread::Said g_poseSaid;            // the target last said, and whether the soldier's pose has been it since (poseread.h's SaidNext)
// This frame's jump and sprint as the buttons sent them (Sync's mapping loop), and the forward the game was given (the left stick, or W): the belief's
// stand-ups (stance.h).
bool g_jumpDownNow = false, g_sprintDownNow = false, g_headCrouchDown = false;
float g_forwardNow = 0.0f;
// The crouch mapping's Left Ctrl down for the stick's crouch-and-hold last frame, and when it was last let go of for it (the head's own begins after).
bool g_crouchForClutch = false;
ULONGLONG g_clutchUpAt = 0;
// The VR session lost for good by xrSyncActions' result (XR_ERROR_SESSION_LOST or XR_ERROR_INSTANCE_LOST: SteamVR crashed or the link gone with no
// loss event, xr_runtime.cpp's g_failed false): the stick's crouch-and-hold never kept down from then (stance::KeepClutch; Sync's frames out of focus,
// LetGo). Never cleared: no session is made again this run.
inputrules::SessionLoss g_xrLoss;

// A climb on the stick (QteStep, from the game's live triggers: one reads the game's Throttle, qtelist::Climb): Sync's left stick goes in unturned by the
// head, and the head walks nothing (inputrules::GameMove). The game's Throttle as its input state shows it, for the climb's lines.
bool g_climbNow = false;
float g_throttleSeen = 0.0f;
bool g_throttleRead = false;
// The climb's lines: as it begins (how far the head would have turned the stick), the game's Throttle as it first shows the push (the stick reaching the
// climb), or not 0.5 s into a push, and as it ends (the time pushed, the most the game showed).
struct ClimbLog {
    bool on = false;
    ULONGLONG since = 0, lastAt = 0;
    float pushedFor = 0.0f, most = 0.0f;
    bool mostRead = false, seenSaid = false, notSeenSaid = false;
};
ClimbLog g_climbLog;

void NoteClimb(const inputrules::MoveOut& mo, float gameY, bool analog, float turn) {
    const ULONGLONG now = GetTickCount64();
    ClimbLog& c = g_climbLog;
    if (g_climbNow && !c.on) {
        c = ClimbLog{};
        c.on = true;
        c.since = c.lastAt = now;
        Log("Input: a climb on the left stick (the game reads its Throttle): the stick's own forward goes in, not turned by the head (it would have been "
            "turned %.0f degrees now), and the head walks the soldier nowhere meanwhile",
            turn * 57.29578f);
    } else if (!g_climbNow && c.on) {
        Log("Input: the climb on the left stick over after %.1f s: the stick pushed forward %.1f s of it; the game's Throttle seen at most %.2f%s",
            static_cast<double>(now - c.since) / 1000.0, static_cast<double>(c.pushedFor), static_cast<double>(c.most),
            c.mostRead ? "" : " (its input never read)");
        c.on = false;
    }
    if (!c.on)
        return;
    const float dt = static_cast<float>(now - c.lastAt) / 1000.0f;
    c.lastAt = now;
    const bool pushed = mo.player && gameY > 0.0f;
    if (pushed)
        c.pushedFor += dt;
    if (g_throttleRead) {
        c.mostRead = true;
        c.most = std::fmax(c.most, g_throttleSeen);
    }
    if (!c.seenSaid && pushed && g_throttleRead && g_throttleSeen > 0.1f) {
        c.seenSaid = true;
        Log("Input: the climb: the game's Throttle %.2f with the left stick %.2f forward (%s): the stick reaches the climb", static_cast<double>(g_throttleSeen),
            static_cast<double>(mo.y), analog ? "through the pad's left stick" : "through W");
    } else if (!c.seenSaid && !c.notSeenSaid && c.pushedFor >= 0.5f) {
        c.notSeenSaid = true;
        Log("Input: the climb: the left stick pushed forward %.1f s and the game's Throttle %s (%s)", static_cast<double>(c.pushedFor),
            g_throttleRead ? "still shows no push" : "not read", analog ? "the pad's left stick" : "W");
    }
}

// Every read of the game's memory for the pose: guarded (camera::SafeRead), never the first 64 KB.
struct PoseReader {
    bool operator()(uint32_t address, void* out, size_t size) const {
        return address >= 0x10000 && address <= 0xFFFFFFFFu - static_cast<uint32_t>(size) && camera::SafeRead(address, out, size);
    }
};

bool PoseLine() {
    if (g_poseLines == kMostPoseLines)
        Log("Stance: more of the game's pose changes aren't logged (%d so far)", g_poseLines);
    return g_poseLines++ < kMostPoseLines;
}

stance::Read StanceRead(const poseread::Pose& p) {
    stance::Read r;
    r.ok = p.ok;
    r.current = p.current;
    r.target = p.target;
    r.timer = p.timer;
    for (int i = 0; i < 3; ++i)
        r.allowed[i] = p.allowed[i];
    r.changeInTransition = p.changeInTransition;
    return r;
}

void NoteStance(const stance::State& s) {
    g_stanceProne.store(s.pose == stance::kProne || (g_pose.ok && g_pose.current == stance::kProne), std::memory_order_relaxed);
    g_stanceChangedAt.store(s.changedAt, std::memory_order_relaxed);
}

void TapStance(int key) {
    if (key != stance::kKeyX && key != stance::kKeyZ)  // (Left Ctrl is never pressed by a stance key: the stick's crouch-and-hold is the crouch mapping's)
        return;
    const Sender who("the right stick's stance");
    SendKey(key == stance::kKeyX ? kScanX : kScanZ, true);
}

// Any stance change of the stick's (X crouches, Z goes prone or out of it) while a fist fight's prompt is up: left undone, whatever the prompt awaits
// (qtefight::GuardStance: a scripted fight has no stance, CrouchDuck's Z is the grips' to press, and X may set CrouchDuck too, unmeasured), so the
// mod's stance stays the game's. Said once a prompt.
void SayStanceHeldUp() {
    const qtefight::Pass p = qtefight::GuardStance(g_fightGuard, GetTickCount64());
    if (p.say)
        Log("QTE fight: the right stick's stance change left undone (a fist fight's prompt is up%s%s)", g_fightGuard.answer ? ": " : "",
            g_fightGuard.answer ? qtefight::ActionOfKey(g_fightGuard.answer) : "");
}

const char* GestureWords(int g) {
    return g == stance::kFlickDown ? "flicked down" : g == stance::kHeldDown ? "held down" : "flicked up";
}

void SayStanceEvents(const stance::Out& o) {
    for (int i = 0; i < o.events; ++i) {
        const stance::Event& e = o.event[i];
        const char* source = e.read ? "the game's pose" : "as the mod last put it: the game's pose not read";
        switch (e.what) {
        case stance::Ev::kGesture:
            Log("Input: the right stick %s: %s, from %s (%s)", GestureWords(e.a), stance::PoseName(e.c), stance::PoseName(e.b), source);
            break;
        case stance::Ev::kAlready:
            if (e.c)  // (the head's real crouch: the stick takes the soldier as standing while it holds the game's crouch-and-hold)
                Log("Input: the right stick %s: nothing pressed: the head's real crouch holds the game's crouch-and-hold (Left Ctrl), or has just let it go, "
                    "and the soldier stands as the head comes up (%s%s)",
                    GestureWords(e.a), e.read ? "the game's pose " : "the game's pose not read", e.read ? stance::PoseName(e.d) : "");
            else
                Log("Input: the right stick %s: already %s (%s), nothing pressed", GestureWords(e.a), stance::PoseName(e.b), source);
            break;
        case stance::Ev::kPress:
            if (e.a == stance::kKeyCtrl)  // (the stick's crouch-and-hold: its let-go is the stand)
                Log("Input: Left Ctrl let go for %s (the right stick's crouch at a prompt on the game's crouch-and-hold: let go, the game stands the soldier; "
                    "%s %s)",
                    stance::PoseName(e.c), e.read ? "the game's pose" : "the game's pose not read, as the mod last put it:", stance::PoseName(e.b));
            else if (e.read)
                Log("Input: %s pressed for %s (the game's pose %s%s)", stance::KeyName(e.a), stance::PoseName(e.c), stance::PoseName(e.b),
                    e.d > 1 ? ", again" : "");
            else
                Log("Input: %s pressed for %s, from %s as the mod last put it", stance::KeyName(e.a), stance::PoseName(e.c), stance::PoseName(e.b));
            break;
        case stance::Ev::kTaken:
            Log("Input: the game took it: %s in %.2f s (%d press%s)", stance::PoseName(e.a), static_cast<double>(e.ms) / 1000.0, e.d, e.d == 1 ? "" : "es");
            break;
        case stance::Ev::kNotTaken:
            Log("Input: %s%s for %s not taken by the game in %.1f s (it stays %s: no room, deep water, in the air, or a scripted lock?)%s", stance::KeyName(e.a),
                e.a == stance::kKeyCtrl ? "'s let-go" : "", stance::PoseName(e.c), stance::kTakeMs / 1000.0, stance::PoseName(e.b),
                e.d == 2   ? ": given up (a scripted moment, the game turning the look itself: never pressed twice then)"
                : e.d == 3 ? ": given up (a fist fight's prompt is up)"
                : e.d == 4 ? ": given up (a cutscene's camera)"
                : e.d      ? ": given up"
                           : ": pressed again");
            break;
        case stance::Ev::kNotAllowed:
            Log("Input: the game doesn't allow %s now (its pose constraints, a scripted moment's): nothing pressed, it stays %s", stance::PoseName(e.a),
                stance::PoseName(e.b));
            break;
        case stance::Ev::kGaveUp:
            Log("Input: %s not reached in %.1f s: given up, the game's pose %s", stance::PoseName(e.a), static_cast<double>(e.ms) / 1000.0, stance::PoseName(e.b));
            break;
        case stance::Ev::kScripted:
            Log("Input: the right stick's stance change left undone: %s (the game's own pose stays)",
                e.a      ? "a cutscene's camera"
                : e.read ? "a scripted moment (the game turns the look itself) after its press wasn't taken: never pressed twice then"
                         : "a scripted moment (the game turns the look itself) with the game's pose not read");
            break;
        case stance::Ev::kStood:
            Log("Input: the stance taken as standing (was %s): %s (the game's pose not read)", stance::PoseName(e.b),
                e.a == 0   ? "a new soldier"
                : e.a == 1 ? "the sprint held with the left stick forward (the game stands the soldier to sprint)"
                           : "a jump");
            break;
        case stance::Ev::kNewSoldier:
            Log("Input: a new soldier: the stance change under way (%s) dropped", stance::PoseName(e.a));
            break;
        case stance::Ev::kNoSoldier:
            Log("Input: the right stick %s: no soldier of the player's (a menu, a load, a death): nothing pressed", GestureWords(e.a));
            break;
        case stance::Ev::kClutch:
            if (e.a)
                Log("Input: the soldier crouched at the prompt %s on the game's crouch-and-hold (Left Ctrl, held %.1f s answers it): Left Ctrl held for the "
                    "crouch from now, the prompt's hold the crouch itself (a flick up lets it go: the game stands the soldier; held down: Z, prone, then let go)",
                    g_clutchPrompt.sid[0] ? g_clutchPrompt.sid : "(no name)", static_cast<double>(g_clutchPrompt.hold));
            else
                Log("Input: Left Ctrl let go after %.1f s (the right stick's crouch-and-hold): %s; the game's pose %s%s", static_cast<double>(e.ms) / 1000.0,
                    e.b == 0   ? "a flick up (its let-go the stand)"
                    : e.b == 1 ? "prone taken (Z with it down)"
                    : e.b == 2 ? "the soldier no longer crouched by the game's own change (a sprint, a jump, a scripted pose)"
                    : e.b == 3 ? "a new soldier"
                    : e.b == 4 ? "no soldier (a death, a load)"
                               : "the game's pose not read any more",
                    stance::PoseName(e.c), e.read ? "" : " (as the mod last put it)");
            break;
        }
    }
}

// The game's pose, each frame (xr_runtime.cpp's frame, the headset on or not): its reader's constants borne out once, in a level (the game's code
// decrypted by then for sure); the read; its changes said (the in-game check of the read: X on the keyboard with the game in front says
// "Stance: the game's pose: crouched (was standing)").
void WatchPoseFrame() {
    const ULONGLONG now = GetTickCount64();
    const uint32_t soldier = static_cast<uint32_t>(god::PlayerClientSoldier());
    if (g_poseProved == PoseProved::kNotYet && soldier) {
        g_poseBase = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)));
        const poseread::Proofs p = poseread::Prove(PoseReader(), g_poseBase);
        g_poseProved = p.ok ? PoseProved::kYes : PoseProved::kNo;
        if (p.ok)
            Log("Stance: the soldier's pose is read from the game (ClientSoldierEntity %08X +0x%X -> CharacterPhysicsEntity %08X: +0x%X the pose its toggles act on, "
                "+0x%X the pose it's in, +0x%X the poses allowed; %d constants borne out by its code and type names): the right stick's crouch and prone act on it",
                g_poseBase + poseread::kSoldierVtable, poseread::kSoldierPhysics, g_poseBase + poseread::kPhysicsVtable, poseread::kTarget, poseread::kCurrent,
                poseread::kAllowed, poseread::kProofs);
        else
            Log("Stance: %s isn't as this bf3.exe has it (%s; looked for at %08X): the soldier's pose isn't read this run; the right stick's crouch and "
                "prone go by the mod's belief (a sprint forward, a jump and a new soldier stand it)",
                poseread::ProofName(p.failed), gamebuild::Name(gamebuild::Current()), p.at);
    }
    if (g_poseProved != PoseProved::kYes) {
        g_pose = poseread::Pose{};
        g_pose.soldier = soldier;
        g_poseSeated = false;
        stance::Observe(g_stanceState, StanceRead(g_pose), now);
        NoteStance(g_stanceState);
        return;
    }
    // In a vehicle's seat the player controls (mountseat::InVehicle, by seatfix: the Humvee's seat by default; his +0x3D0 holds a vehicle and his +0x3D8 is that
    // vehicle; a ride where he keeps his own soldier is read as on foot) the player's +0x3D8 is the vehicle, not the soldier (Uprising's run,
    // 2026-12-02, R3: "the player's soldier pointer isn't a ClientSoldierEntity" in the Humvee's seat, the truck's on 2026-11-26): nothing of it is read as
    // a soldier's. The pose isn't known there (a seat's own, the levels lock it), the right stick's crouch and prone press nothing (UpdateStance's caller:
    // X is a vehicle's countermeasures), and the soldier the stance goes by stays the one last read on foot (no new soldier at each seat and back). Said
    // once a seat. With the seat's reader not borne out, as before.
    static uint32_t s_footSoldier = 0;
    static bool s_seatSaid = false;
    g_poseSeated = mountseat::InVehicle();
    if (g_poseSeated) {
        if (!s_seatSaid) {
            s_seatSaid = true;
            Log("Stance: in a vehicle's seat: the game's pose isn't read there (the player's +0x3D8 is the vehicle, not the soldier); the right stick's crouch "
                "and prone press nothing till the seat is left");
        }
        g_pose = poseread::Pose{};
        g_pose.soldier = s_footSoldier;
        g_pose.miss = poseread::Miss::kSoldierType;  // (the soldier not on foot: OnFootOf's seat)
        stance::Observe(g_stanceState, StanceRead(g_pose), now);
        NoteStance(g_stanceState);
        return;
    }
    s_seatSaid = false;
    static uint32_t s_saidPhysics = 0;
    static bool s_saidAllowed[3] = {true, true, true};
    const uint32_t physicsWas = g_pose.ok ? g_pose.physics : 0;
    g_pose = poseread::Read(PoseReader(), g_poseBase, soldier);
    if (g_pose.ok)
        s_footSoldier = g_pose.soldier;
    if (!g_pose.ok) {
        const int m = static_cast<int>(g_pose.miss);
        if (g_pose.miss != poseread::Miss::kNoSoldier && m >= 0 && m < 8 && !g_poseMissSaid[m]) {
            g_poseMissSaid[m] = true;
            Log("Stance: the game's pose not read: %s (soldier %08X; said once a run): the right stick's stance goes by the mod's belief meanwhile",
                poseread::MissName(g_pose.miss), soldier);
        }
    } else {
        if (g_pose.physics != s_saidPhysics) {
            if (PoseLine())
                Log("Stance: the game's pose: %s, a soldier's first read (its physics %08X; a change during a change %s; allowed: standing %s, crouched %s, prone %s)",
                    poseread::PoseName(g_pose.target), g_pose.physics, g_pose.changeInTransition ? "taken" : "not taken: one at a time",
                    g_pose.allowed[0] ? "yes" : "no", g_pose.allowed[1] ? "yes" : "no", g_pose.allowed[2] ? "yes" : "no");
            s_saidPhysics = g_pose.physics;
            poseread::SaidFirst(g_poseSaid, g_pose.current, g_pose.target);
        } else if (const poseread::Change c = poseread::SaidNext(g_poseSaid, g_pose.current, g_pose.target); c.say && PoseLine()) {
            // ("never reached" only for a target the soldier's own pose never was in any read: not by this read's pose, which a change made at once has
            // already set to the new one; tools/stancetest.cpp row 16.)
            Log("Stance: the game's pose: %s (was %s%s%s)", poseread::PoseName(c.target), poseread::PoseName(c.was), c.neverReached ? ", never reached: the soldier stayed " : "",
                c.neverReached ? poseread::PoseName(c.stayed) : "");
        }
        if (physicsWas == g_pose.physics &&
            (g_pose.allowed[0] != s_saidAllowed[0] || g_pose.allowed[1] != s_saidAllowed[1] || g_pose.allowed[2] != s_saidAllowed[2]) && PoseLine())
            Log("Stance: the game allows now: standing %s, crouched %s, prone %s (its pose constraints)", g_pose.allowed[0] ? "yes" : "no",
                g_pose.allowed[1] ? "yes" : "no", g_pose.allowed[2] ? "yes" : "no");
        for (int i = 0; i < 3; ++i)
            s_saidAllowed[i] = g_pose.allowed[i];
    }
    stance::Observe(g_stanceState, StanceRead(g_pose), now);
    NoteStance(g_stanceState);
}

void UpdateStance(XrVector2f stick, bool cutscene, bool turn) {
    const ULONGLONG now = GetTickCount64();
    stance::Frame f;
    f.now = now;
    f.stickX = stick.x;
    f.stickY = stick.y;
    f.read = StanceRead(g_pose);
    f.soldier = g_pose.soldier;
    f.noSoldier = g_poseProved == PoseProved::kYes && !g_pose.soldier;  // (a menu, a load, a death: no keys into them)
    f.serial = god::SoldierSerial();
    f.sprint = g_sprintDownNow;
    f.forward = g_forwardNow;
    f.jump = g_jumpDownNow;
    f.cutscene = cutscene;
    f.turn = turn;
    f.fightGuard = qtefight::GuardOn(g_fightGuard, now);
    f.headHold = g_headCrouchDown;
    // A prompt on the game's crouch-and-hold up (Uprising's CROUCH: Left Ctrl held 1.0 s): the soldier crouched there, the stick holds Left Ctrl for its
    // crouch (the crouch mapping in Sync holds the key while stance::ClutchHeld).
    pickups::UsePoint up;
    g_clutchPromptUp = pickups::UseTarget(up) && usepoint::ClutchPrompt(up.action, up.kind, up.enabled, up.maxUses, up.uses);
    if (g_clutchPromptUp)
        g_clutchPrompt = up;
    f.clutch = g_clutchPromptUp;
    const bool clutchWas = stance::ClutchHeld(g_stanceState);
    const stance::Out o = stance::Step(g_stanceState, f);
    if (o.release && (o.release == stance::kKeyX || o.release == stance::kKeyZ)) {
        const Sender who("the right stick's stance");
        SendKey(o.release == stance::kKeyX ? kScanX : kScanZ, false);
    }
    TapStance(o.press);
    if (o.heldUp)
        SayStanceHeldUp();
    SayStanceEvents(o);
    NoteStance(g_stanceState);
    // The stick's crouch-and-hold's lines: the game's input showing Left Ctrl held (its Clutch, action 0x2A) 0.3 s on, once; the prompt it was taken at
    // no longer the game's target (answered: used, or gone out of its reach), once.
    if (stance::ClutchHeld(g_stanceState)) {
        if (!clutchWas) {
            g_clutchSeenSaid = g_clutchPromptSaid = false;
            g_clutchEntity = g_clutchPromptUp ? g_clutchPrompt.entity : 0;
        }
        const ULONGLONG held = now - g_stanceState.clutchAt;
        if (!g_clutchSeenSaid && held >= 300) {
            g_clutchSeenSaid = true;
            Log("Input: the game's input %s (its crouch-and-hold, action 0x2A) %.1f s after the stick's Left Ctrl went down",
                !g_clutchSeenRead ? "wasn't read: Left Ctrl not seen there or not" : g_clutchSeen ? "shows Left Ctrl held" : "does NOT show Left Ctrl held",
                static_cast<double>(held) / 1000.0);
        }
        if (!g_clutchPromptSaid && g_clutchEntity && (!g_clutchPromptUp || g_clutchPrompt.entity != g_clutchEntity)) {
            g_clutchPromptSaid = true;
            pickups::UsePoint still;
            const bool targeted = pickups::UseTarget(still) && still.entity == g_clutchEntity;
            Log("Input: the prompt %s on the game's crouch-and-hold %s after Left Ctrl held %.1f s (the crouch goes on held: a flick up lets it go)",
                g_clutchPrompt.sid[0] ? g_clutchPrompt.sid : "(no name)",
                targeted ? "used up" : "no longer the game's target (answered, or left behind)", static_cast<double>(held) / 1000.0);
        }
    }
}

// The stick's crouch-and-hold kept while the controllers aren't read (stance::KeepClutch: bf3 in front, the VR session able to come back; Sync's
// frames out of focus and LetGo, after their ReleaseAll): its own ends still watched on the game's reads (stance::Watch: no soldier 0.25 s on, another
// soldier, the game's own change of pose, the pose unread 1.5 s), so a death, a load or the level left for the menu with the headset off lets it go
// (its key with the next ReleaseAll, kept no more). Nothing while it isn't held.
void WatchClutch() {
    if (!stance::ClutchHeld(g_stanceState))
        return;
    stance::Frame f;
    f.now = GetTickCount64();
    f.read = StanceRead(g_pose);  // (WatchPose's, every frame the headset on or not)
    f.soldier = g_pose.soldier;
    f.noSoldier = g_poseProved == PoseProved::kYes && !g_pose.soldier;
    f.serial = god::SoldierSerial();
    f.headHold = g_headCrouchDown;
    const stance::Out o = stance::Watch(g_stanceState, f);
    if (o.release == stance::kKeyX || o.release == stance::kKeyZ) {  // (none after a ReleaseAll; never a key left down)
        const Sender who("the right stick's stance");
        SendKey(o.release == stance::kKeyX ? kScanX : kScanZ, false);
    }
    SayStanceEvents(o);
    NoteStance(g_stanceState);
}

// The game's fighting quick-time events on the grips (qte.h; the user, 2026-11-18): in a scripted moment (xr_runtime.cpp tells it each frame: a
// cutscene's camera, the game turning the look itself) a fresh squeeze of either grip holds down every input the game's prompts name, E, Space and
// the two mouse buttons (and Left Ctrl) through their own mappings in Sync (QteButton), F and Z here (QteKeys), until it's let go or the moment is over. Outside
// one, nothing. That is version 1 (weapon.txt "qte 1"): the train's playthrough (2026-11-18) showed a climb wants Space tapped again and again, not
// held, and a wrong key may fail a QTE. Version 2 (weapon.txt "qte 2", THE DEFAULT) presses only what the game awaits: qtewatch.cpp reads the game's
// list of live input triggers each frame (the awaited keys, each tapped or held), and a fresh squeeze of either grip while a key is awaited presses
// exactly those: a tapped one 70 ms and again every 130 ms while the grip stays squeezed ("qtemash 0": once a squeeze), a held one while it's
// squeezed; all let go the frame nothing is awaited. Left Ctrl is no key of version 2 (it sets none of the game's quick-time actions). "qte 0": off.
// The fist fights (qtefight.h; weapon.txt "qtefight 1", the default): all six quick-time triggers live the whole fight and a wrong key fails it, so a
// fight's prompt is read from its prefab's gates: the one key it awaits is pressed alone (a press one tap a squeeze, a mash every 130 ms while the
// grip stays squeezed), nothing between its prompts, and every other quick-time key the mod would send is held up while one is open (the guard
// in SendKey and SendMouseButton). "qtefight 0": a fight's six triggers press nothing (as when the reader's constants aren't borne out).
// A grip squeezed already answers too (the owner's cellar fight, 2026-11-19: no grip press ever began): a fight's prompt at once as it opens, a
// press prompt once whatever the grips do after; a single quick-time event's in a scripted moment 0.1 s after its key came (a quick-time action's
// proper: play's own Fire, Jump and Interact, and a single beside a fight, want a fresh squeeze); in play only a fresh squeeze, as before. While keys
// are awaited the grips are logged ("QTE grips:", qte::WatchStep), so a prompt left unanswered says why. The review of that: a held grip's press
// ends as its moment does (never on into play); a prompt's tap keeps its 70 ms over a frame not read clearly; a press prompt's one press is one the
// game's input showed (a tap it never showed leaves the prompt to a fresh squeeze); qtewatch.cpp says every other quick-time key the game's input
// shows going down while a fight's prompt is up (a wrong key fails it, and the mod's own are held up by the guard).
std::atomic<int> g_qteVersion{2};
std::atomic<bool> g_qteMash{true}, g_qteCutscene{false}, g_qteTurn{false}, g_qteTurnArmed{false};
std::atomic<bool> g_qteFight{true};
// weapon.txt "qtegrips 1" (qte.h's rules of 2026-12-02 from Uprising's run, OFF by default till the game proves them: docs/research/qte-grips.md):
// play's own keys riding along in a scripted moment never pressed by the grips (qtewatch::Update's ride: the van's fire check); a grip the quick-time
// event owns set free once its hand has gone unseen a second, or half a second with the event over, counted frame by frame (qte::OwnerStepLost), the
// event's again if its hand comes back still squeezed, stepped with the headset out of focus too, and the trigger list's reader run on there
// (QteOwnAlone: the school gate's 2250 s); hands.cpp says a prompt's squeeze refused for being the event's. "qtegrips 0": as before, bit for bit.
std::atomic<bool> g_qteGrips{false};
qte::State g_qte;    // version 1's
qte::State2 g_qte2;  // version 2's
// One owner per squeeze (the audit of 2026-11-19, qte.h): version 2's squeezes that are the quick-time event's (OwnerStep), published for hands.cpp,
// which runs after Sync the same frame and takes nothing with them; a fist fight's run (FightStep): both grips, every hold held still (xr_runtime.cpp);
// a key awaited in play (a single trigger, no scripted moment, no fight's prompt): no let-go drops a gun meanwhile (hands.cpp, grasp.h).
qte::Owner g_qteOwner;
qte::FightLive g_qteFightRun;
qte::KeyAge g_qteKeyAge;  // (how long a key has been awaited in play: the gun kept in the hand 10 s of it at most)
std::atomic<bool> g_qteOwnsNow[2] = {}, g_qteKeyInPlayNow{false}, g_qteFightNow{false};
// A quick-time key awaited this frame (version 2's frame: a live trigger's key or a fight's prompt up; version 1: its scripted moment): the knife's
// prompt (KnifeStep) leaves the grips to it.
bool g_qteAwaitedNow = false;
// Any quick-time trigger live, a key awaited however long (in play or in a scripted moment), a fight's prompt or run, or a frame the fights couldn't be
// read (QteAnyLive): the grip's tap of the use key waits (usepoint.h's TapBar::kQuickTime; the review of 01a5132, finding 7), as B's pause (PauseStep)
// and the right A as X (AAsX) do. But a fist fight's six left live in play with nothing else 10 s (a fight its level never stopped: Comrades' corridor,
// Uprising's rat) count no more till anything else is live or a scripted moment comes (qte::LeftoverStep, QteOwnStep).
std::atomic<bool> g_qteAnyLiveNow{false};
bool g_qteFightOutsideSaid = false;  // (a fight run outside a scripted moment: said once a fight)
// The keys QteKeys holds down, each bit's (E, F, Space, Z, Left Ctrl) as the mod's key it went down as (0 none) till it's let go: F and Z always,
// E, Space and Left Ctrl when their key wasn't their mapping's own (QteMerged).
constexpr int kQteOwnBits = 5;
constexpr unsigned kQteOwnBit[kQteOwnBits] = {qte::kKeyF, qte::kKeyZ, qte::kKeyE, qte::kKeySpace, qte::kKeyCtrl};
WORD g_qteHeld[kQteOwnBits] = {};
// Of the keys QteStep gave, those a quick-time action proper awaits (a fight's prompt's, or a single's, a fight's triggers live beside it or not:
// qtewatch's proper), as against play's own Interact and Jump awaited in a scripted moment: E and Space go as the quick-time actions' keys or as
// play's (QteLogical). Left as it was over a frame the fights couldn't be read (as the fights' guard is).
unsigned g_qteProper = 0;
unsigned g_qteMapKeys = 0;   // the keys Sync's mappings were last given (E, Space, Left Ctrl when their key is the mapping's own; the mouse buttons)
// weapon.txt "qtetest 1.5": a test's squeeze of the left grip, let go 0.3 s and then held that long, by the same rules (only in a scripted moment),
// with nobody in the headset too (no buttons are read then: QteAlone sends the keys itself, with the stand-in on and the game in front). With
// version 2 the test's grip does as a player would for that long: let go, and squeezed from 0.3 s after the game awaits a key until it awaits none;
// "qtetest 600 held": held the whole time instead, through every prompt and between them (the owner's way of squeezing: qte::TestHeld).
std::atomic<ULONGLONG> g_qteTestFrom{0}, g_qteTestUntil{0};
std::atomic<bool> g_qteTestHeld{false};
qte::TestGrip g_qteTestGrip;  // since when the game awaits what it does (version 2's test: qte::TestSqueezed)
unsigned g_qteAloneDown = 0;  // E, Space, Left Ctrl and the mouse buttons as QteAlone last sent them
// Version 2's grips while keys are awaited, for the log (qte::WatchStep): a line as they come, every 0.5 s while they last (4 at most), one as they go.
qte::Watch2 g_qteWatch;
int g_qteWatchLines = 0;
constexpr int kMostQteWatchLines = 1500;  // (a run's: about five a prompt)

// The mod's key a quick-time press's bit goes down as (keybind.h): F, and Z's CrouchDuck, the quick-time actions' own; E and Space theirs when a
// quick-time action proper awaits them (g_qteProper), else play's Interact and Jump (awaited alone in a scripted moment: the player's keys for
// them); Left Ctrl (version 1's) the crouch-and-hold.
WORD QteLogical(unsigned bit) {
    switch (bit) {
    case qte::kKeyE: return (g_qteProper & qte::kKeyE) ? kLogQteE : kScanE;
    case qte::kKeySpace: return (g_qteProper & qte::kKeySpace) ? kLogQteSpace : kScanSpace;
    case qte::kKeyF: return kScanF;
    case qte::kKeyZ: return kLogQteZ;
    case qte::kKeyCtrl: return kScanCtrl;
    default: return 0;
    }
}

// The key QteKeys holds a quick-time bit down as, apart from the mappings (0: none).
WORD QteApartAs(unsigned bit) {
    for (int i = 0; i < kQteOwnBits; ++i)
        if (kQteOwnBit[i] == bit)
            return g_qteHeld[i];
    return 0;
}

// Of a frame's quick-time keys, those pressed through the buttons' own mappings (Sync's QteButton): the mouse buttons always, and E, Space and Left
// Ctrl when their key is their mapping's (use, jump, crouch-and-hold) own, as with the game's default keys: one press of that key, as before. One
// down apart as another key stays apart till it's let go (keybind::QuickTimeMapped: never let go and pressed again as play's key on a frame that
// reads otherwise). The rest QteKeys presses apart.
unsigned QteMerged(unsigned keys) {
    unsigned merged = keys & (qte::kKeyLeftMouse | qte::kKeyRightMouse);
    constexpr unsigned kBit[3] = {qte::kKeyE, qte::kKeySpace, qte::kKeyCtrl};
    constexpr WORD kMapping[3] = {kScanE, kScanSpace, kScanCtrl};
    for (int b = 0; b < 3; ++b) {
        const WORD apart = QteApartAs(kBit[b]);
        if (keybind::QuickTimeMapped((keys & kBit[b]) != 0, SameKey(QteLogical(kBit[b]), kMapping[b]), apart != 0, apart && SameKey(apart, kMapping[b])))
            merged |= kBit[b];
    }
    return merged;
}

// The quick-time keys pressed apart from the mappings (F and Z, and those of E, Space and Left Ctrl QteMerged leaves out), each bit down as the key
// it went down as till it's let go (keybind::QuickTimeKeyAs), pressed as the key it is now.
void QteKeys(unsigned keys, const char* who = "the grips' quick-time press") {
    const Sender sender(who);
    for (int i = 0; i < kQteOwnBits; ++i) {
        WORD& held = g_qteHeld[i];
        const WORD want = keybind::QuickTimeKeyAs((keys & kQteOwnBit[i]) != 0, held, QteLogical(kQteOwnBit[i]));
        if (held == want)
            continue;
        if (held)
            SendKey(held, false);
        if (want)
            SendKey(want, true);
        held = want;
    }
}

void QteSay(const qte::Out& o) {
    if (o.ignored)
        Log("QTE: a grip squeezed while the game turns the look itself, which began gun in hand: not taken for a quick-time event (nothing pressed)");
    if (o.began)
        Log("QTE: the %s grip squeezed in a scripted moment (%s): E, F, Space, Z, Left Ctrl and both mouse buttons held down", o.hand == 0 ? "left" : "right",
            o.cutscene ? "a cutscene's camera" : "the game turning the look itself");
    if (o.ended)
        Log("QTE: all of them let go after %.2f s (%s)", static_cast<double>(o.heldMs) / 1000.0, qte::Word(o.why));
}

// Version 2's lines: the squeeze and what it presses, each press as the game's own input shows it (or doesn't), the end.
void QteSay2(const qte::Out& o, bool seenRead) {
    char keys[128], held[128];
    if (o.began)  // (the tapped keys' words true to the press: qte::TapWords, qtetest 29a)
        Log("QTE: the %s grip %s: the game awaits %s%s%s%s", o.hand == 0 ? "left" : "right",
            o.byHold ? "squeezed already (not seen let go since the key came to be awaited)" : "squeezed", qte::KeyNames(o.awaited, keys, sizeof(keys)),
            qte::TapWords(o), o.holds ? "; held down while squeezed: " : "", o.holds ? qte::KeyNames(o.holds, held, sizeof(held)) : "");
    static ULONGLONG s_refusedSaidAt = 0;
    static int s_refusedUnsaid = 0;
    if (o.refused) {  // (at most once a second: a read lost frame after frame in a prompt would refuse a held grip as often)
        const ULONGLONG now = GetTickCount64();
        if (!s_refusedSaidAt || now < s_refusedSaidAt || now - s_refusedSaidAt >= 1000) {
            if (o.refusedHeld)
                Log("QTE: the %s grip, held on through a break in the prompt (a frame it wasn't read clearly, or the headset off a moment), isn't taken for a "
                    "second press: this press prompt's one press is made (the game's input showed it, or couldn't be read)%s",
                    o.refusedHand == 0 ? "left" : "right", s_refusedUnsaid ? " (more such not said)" : "");
            else
                Log("QTE: the %s grip's squeeze presses nothing: this fight's press prompt was pressed already, the game's input showing it (or not read): "
                    "one press a prompt%s",
                    o.refusedHand == 0 ? "left" : "right", s_refusedUnsaid ? " (more such squeezes not said)" : "");
            s_refusedSaidAt = now;
            s_refusedUnsaid = 0;
        } else {
            ++s_refusedUnsaid;
        }
    }
    if (o.tapDone && o.tapSeen)
        Log("QTE: press %u (%s): seen by the game after %llu ms", o.tapNumber, qte::KeyNames(o.tapSeen, keys, sizeof(keys)), o.tapMs);
    else if (o.tapDone && o.tapCut)
        Log("QTE: press %u (%s): let go after %llu ms, too soon for the game's input to show it here (%s)", o.tapNumber,
            qte::KeyNames(o.tapKeys, keys, sizeof(keys)), o.tapMs, qte::Word(o.why));
    else if (o.tapDone)
        Log("QTE: press %u (%s): NOT seen by the game in %llu ms%s", o.tapNumber, qte::KeyNames(o.tapKeys, keys, sizeof(keys)), o.tapMs,
            seenRead ? "" : " (its input state wasn't read)");
    if (o.ended)
        Log("QTE: let go after %.2f s: %u press%s, %u seen by the game (%s)", static_cast<double>(o.heldMs) / 1000.0, o.taps, o.taps == 1 ? "" : "es", o.seenTaps,
            qte::Word(o.why));
}

// Version 2's grips while keys are awaited (qte::WatchStep): each grip's value, read or not, held from before or fresh, and why nothing is down if nothing
// is; and as the keys go, what the grips did while they were awaited. So any prompt the grips didn't answer says why.
bool QteWatchLine() {
    if (g_qteWatchLines == kMostQteWatchLines)
        Log("QTE grips: more lines of the grips aren't logged (%d so far)", g_qteWatchLines);
    return g_qteWatchLines++ < kMostQteWatchLines;
}

void QteWatchSay(const qte::WatchOut& w, const qte::In& in, const qte::Out& o) {
    char text[640];
    if (w.sayEnd && QteWatchLine())
        Log("QTE grips: %s", qte::WatchEndText(w.ended, text, sizeof(text)));
    if (w.say && QteWatchLine())
        Log("QTE grips: %s", qte::WatchText(g_qteWatch, in, g_qte2, o, text, sizeof(text)));
}

bool QteTesting(ULONGLONG now) {
    return now < g_qteTestUntil.load(std::memory_order_relaxed);
}

// One owner per squeeze (qte.h, the audit of 2026-11-19), after version 2's step: which grips' squeezes are the quick-time event's (hands.cpp takes
// nothing with them), whether a fist fight runs (the hands held still: xr_runtime.cpp) and whether a key is awaited in play (no let-go drops a gun
// meanwhile: hands.cpp). Published for the hands, which run after Sync the same frame. A press made in play, and a fight run outside a scripted
// moment (whether all 13 fights run in one is a runbook item), are said.
// weapon.txt "qtegrips 1": a grip the event owned set free for its hand unseen (qte::OwnerStepLost), said (a let-go as ever, unsaid); and such a grip the
// event's again, its hand seen again still squeezed (OwnerOut::again), said.
void SayOwnerFreed(const qte::OwnerOut& f) {
    static int s_lines = 0;
    for (int h = 0; h < 2; ++h) {
        if ((f.freed[h] == qte::Freed::kLost || f.freed[h] == qte::Freed::kOver) && s_lines < 400) {
            ++s_lines;
            Log("QTE: the %s grip's squeeze is the quick-time event's no more: %s (its hand unseen %.2f s; weapon.txt qtegrips 1): the hands may take its "
                "next squeeze",
                h ? "right" : "left", qte::FreedWord(f.freed[h]), static_cast<double>(f.lostMs[h]) / 1000.0);
        }
        if (f.again[h] && s_lines < 400) {
            ++s_lines;
            Log("QTE: the %s grip's squeeze is the quick-time event's again: its hand seen again with the grip still squeezed, never read let go since it "
                "was set free (that squeeze may be the one that pressed): the hands take nothing with it till it's let go (weapon.txt qtegrips 1)",
                h ? "right" : "left");
        }
    }
}

// A fist fight's six left live in play set aside from g_qteAnyLiveNow, or counted again (qte::LeftoverStep): said, 200 lines at most.
void SayLeftover(const qte::LeftoverOut& l, int live) {
    static int s_lines = 0;
    if (l.setAside && s_lines < 200) {
        ++s_lines;
        Log("QTE: a fist fight's quick-time triggers left live: %.0f s of play with only them live (%d bus%s, each read as an attached fist fight; no "
            "prompt, no key awaited, no fight's run, no scripted moment): a fight its level never stopped (Uprising's rat, Comrades' corridor, Kaffarov's "
            "ending) or one left from before a load, set aside: B's pause, A as X and a free grip's click with no prompt no longer wait for them; a prompt, "
            "a key awaited, a scripted moment, a frame not read or another fight's triggers count them again at once",
            static_cast<double>(qte::kLeftoverMs) / 1000.0, live, live == 1 ? "" : "es");
    }
    if (l.back && s_lines < 200) {
        ++s_lines;
        Log("QTE: a fist fight's quick-time triggers left live count again after %.1f s set aside: %s (%d bus%s live, %d before): B's pause, A as X and a "
            "free grip's click with no prompt wait for them again, till %.0f s more of play with only them live",
            static_cast<double>(l.asideMs) / 1000.0, qte::LeftoverWord(l.why), live, live == 1 ? "" : "es", l.liveBefore,
            static_cast<double>(qte::kLeftoverMs) / 1000.0);
    }
}

// tracked: each controller tracked this frame (the test grip's as tracked), for weapon.txt "qtegrips 1"'s owner (qte::OwnerStepLost); with "qtegrips 0"
// the owner as before (qte::OwnerStep), its lost clocks cleared.
void QteOwnStep(const qte::In& in, const qte::Out& o, const qtewatch::Frame* awaited, const bool tracked[2]) {
    const bool fight = awaited && qte::FightStep(g_qteFightRun, awaited->prompt, awaited->unknown, awaited->fights, in.nowMs);
    if (g_qteGrips.load(std::memory_order_relaxed)) {
        // (Over: no press under way or owed, nothing awaited (play's own keys riding along already out of it), no fight's prompt or run, the fights read.)
        const bool over = awaited && !o.held && !g_qte2.on && !g_qte2.owed && !(in.await & qte::kKeysV2) && !awaited->prompt && !awaited->unknown && !fight;
        SayOwnerFreed(qte::OwnerStepLost(g_qteOwner, g_qte2, o, in.read, in.squeeze, tracked, over, in.nowMs));
    } else {
        qte::OwnerStep(g_qteOwner, g_qte2, o, in.read, in.squeeze);
        qte::OwnerLostClear(g_qteOwner);  // (switched on later: counted from then)
    }
    const bool scripted = in.cutscene || (in.turn && !in.turnArmed);
    if (fight && !scripted && !g_qteFightOutsideSaid) {
        g_qteFightOutsideSaid = true;
        Log("QTE fight: a fist fight runs outside a scripted moment (no cutscene camera, no turn of the game's): the hands held still as in one, both "
            "grips the fight's, till %.0f s after its last prompt", static_cast<double>(qte::kFightGap) / 1000.0);
    } else if (!fight) {
        g_qteFightOutsideSaid = false;
    }
    const bool keyInPlay = awaited && in.on && in.front && (in.await & qte::kKeysV2) && qte::InPlay(in) && !fight;
    if (o.began && keyInPlay)
        Log("QTE: the %s grip's squeeze is the quick-time event's (in play): the hands take nothing with it till it's let go, and no let-go drops a gun "
            "while the game awaits the key", o.hand == 0 ? "left" : "right");
    for (int h = 0; h < 2; ++h)
        g_qteOwnsNow[h].store(g_qteOwner.owns[h] || fight, std::memory_order_relaxed);
    // (The gun kept in the hand for 10 s of a key in play at most: a trigger left live in free play never keeps it from being dropped for good.)
    bool passed = false;
    const bool keepsGun = qte::KeyKeepsGun(g_qteKeyAge, keyInPlay, in.nowMs, &passed);
    if (passed)
        Log("QTE: a quick-time key awaited in play %.0f s (a trigger left live in free play?): a let-go drops a gun again, the knife's holster "
            "answers again; a free grip still answers it",
            static_cast<double>(qte::kKeyKeepsGunMost) / 1000.0);
    g_qteKeyInPlayNow.store(keepsGun, std::memory_order_relaxed);
    g_qteFightNow.store(fight, std::memory_order_relaxed);
    // (A fist fight's six left live in play with nothing else 10 s, a fight its level never stopped (Comrades' corridor, Uprising's rat): counted no more,
    // so B's pause, A as X and a free grip's click with no prompt don't wait on them; anything else live, a scripted moment or a frame not read counts
    // them again at once. Nothing that answers a quick-time event reads the flag.)
    static qte::Leftover s_leftover;
    const int live = awaited ? awaited->live : 0;
    const bool alone = awaited && qte::FightsAlone(in, live, awaited->fights, awaited->barred | awaited->ride, fight);
    const qte::LeftoverOut leftover = qte::LeftoverStep(s_leftover, alone, live, awaited && !awaited->unknown, in.nowMs);
    SayLeftover(leftover, live);
    if (!leftover.counts) {
        g_qteAnyLiveNow.store(false, std::memory_order_relaxed);
        return;
    }
    g_qteAnyLiveNow.store(fight || (awaited && (awaited->live > 0 || awaited->await || awaited->barred || awaited->prompt || awaited->unknown)),
                          std::memory_order_relaxed);
}

// The keys the grips never press now, in either version: the left mouse button with a launcher in a hand (the SMAW, the Stinger, the AT4): a
// squeeze would fire it (Operation Swordbreaker's roof awaits Fire 0x07 with the AT4 out); its trigger fires it. Drawn by the mod, or the game's
// own gun in hand one by its kind (a load's fade-in or a scripted camera, where nothing of it is drawn). Version 2 never awaits them
// (qtewatch::Bar, a fist fight's prompt alike: its answer stays the guard's, so the trigger may still give it and nothing else gets through),
// version 1's press leaves them out. The one rule.
unsigned QteBarred() {
    const bool launcher = skin::LauncherInHand() || skin::HeldAerial() != nullptr || skin::At4Held() || ammo::LauncherInSlot(ammo::GameSlot());
    return launcher ? static_cast<unsigned>(qte::kKeyLeftMouse) : 0u;
}

// The scripted moment as QteStep takes it: a cutscene's camera, or the game turning the look with no gun in hand as that began; never in a gun's seat
// (its grips hold the handles: mountgun::Quiet).
bool QteScripted() {
    if (mountseat::Quiet(mountgun::kQuickTimeGrips))
        return false;
    return g_qteCutscene.load(std::memory_order_relaxed) ||
           (g_qteTurn.load(std::memory_order_relaxed) && !g_qteTurnArmed.load(std::memory_order_relaxed));
}

// weapon.txt "qtegrips 1", while QteStep doesn't run (ReleaseAll with no test grip pressing: Sync's not-focused branch, bf3 not in front, the session not
// running): the trigger list's reader run on, so its lines stay true (the run of 2026-12-02: "the game awaits Fire" kept 2250 s with the list reading none
// live, the reader not run with nobody in the headset), and the owner stepped with the grips as they're read now (none with the session out of focus): a
// grip the event owns set free once its hand has gone unseen a second, or half a second with the event over, counted frame by frame (qte::OwnerStepLost:
// the school gate's three squeezes, refused for a grip owned since the van's push); seen again still squeezed (bf3 back in front, the controller read),
// the event's again till it's let go. Nothing else: the grips press nothing here and the hands' flags stay as ReleaseAll leaves them; the fights' guard
// is left to lapse by itself.
void QteOwnAlone() {
    const ULONGLONG now = GetTickCount64();
    const qtewatch::Frame awaited = qtewatch::Update(QteScripted(), g_qteFight.load(std::memory_order_relaxed), QteBarred(), true);
    bool read[2], tracked[2];
    const float squeeze[2] = {g_leftSqueeze, g_rightSqueeze};
    for (int h = 0; h < 2; ++h) {
        read[h] = g_focused && g_squeezeRead[h];  // (the session out of focus: nothing read this frame)
        tracked[h] = g_focused && g_handTracked[h];
    }
    // (Over: nothing awaited, no fight's prompt, the fights read; no press: Stop2 has just ended it, and a fight's run with it.)
    const bool over = !(awaited.await & qte::kKeysV2) && !awaited.prompt && !awaited.unknown;
    SayOwnerFreed(qte::OwnerStepLost(g_qteOwner, g_qte2, qte::Out{}, read, squeeze, tracked, over, now));
}

// Sync's, with the game in front, each frame before the buttons: the keys and buttons to be down (qte::Key bits).
unsigned QteStep() {
    qte::In in;
    in.nowMs = GetTickCount64();
    const int version = g_qteVersion.load(std::memory_order_relaxed);
    in.on = version == 1;
    in.front = true;
    in.cutscene = g_qteCutscene.load(std::memory_order_relaxed);
    in.turn = g_qteTurn.load(std::memory_order_relaxed);
    in.turnArmed = g_qteTurnArmed.load(std::memory_order_relaxed);
    // In a gun's seat the grips hold the handles: never a scripted moment's press (its climb-in is one by the camera), as in play a fist fight's open
    // prompt alone (qtewatch.cpp's scripted false; mountgun::Quiet).
    if (mountseat::Quiet(mountgun::kQuickTimeGrips))
        in.cutscene = in.turn = in.turnArmed = false;
    in.read[0] = g_squeezeRead[0], in.read[1] = g_squeezeRead[1];
    in.squeeze[0] = g_leftSqueeze, in.squeeze[1] = g_rightSqueeze;
    bool tracked[2] = {g_handTracked[0], g_handTracked[1]};  // (weapon.txt "qtegrips 1"'s owner: a hand lost a second set free)
    if (QteTesting(in.nowMs)) {  // (the test's squeeze as the left grip's)
        in.read[0] = true;
        tracked[0] = true;
        in.squeeze[0] = in.nowMs >= g_qteTestFrom.load(std::memory_order_relaxed) && in.nowMs + 200 < g_qteTestUntil.load(std::memory_order_relaxed) ? 1.0f : 0.0f;  // (let go 0.2 s at its end)
    }
    const unsigned barred = QteBarred();
    if (version == 2) {
        if (g_qte.held)  // (switched over with version 1's press under way)
            QteSay(qte::Stop(g_qte, in.nowMs, qte::End::kOff));
        // What the game awaits, read from its list of live input triggers; play's own Fire, Jump and Interact only in version 1's scripted moment. A fist
        // fight's open prompt: its one key alone (qtefight.h), and the guard on for every other quick-time key the mod would send. The barred keys
        // never awaited; with weapon.txt "qtegrips 1" play's own keys riding along in a scripted moment neither (qtewatch::Ride: the van's fire check).
        const qtewatch::Frame awaited = qtewatch::Update(in.cutscene || (in.turn && !in.turnArmed), g_qteFight.load(std::memory_order_relaxed), barred,
                                                         g_qteGrips.load(std::memory_order_relaxed));
        // (Not the grips': a climb on the stick for Sync's left stick, the game's Throttle and Left Ctrl as its input shows them for the lines.)
        g_climbNow = awaited.climb != 0;
        g_throttleSeen = awaited.throttle;
        g_throttleRead = awaited.throttleRead;
        g_clutchSeen = awaited.clutchSeen;
        g_clutchSeenRead = awaited.inputRead;  // (read with the trigger list or without: none yet at Uprising's CROUCH)
        // (A frame the fights couldn't be read: the guard left as it was, a prompt may be up; it lapses by itself 0.25 s on.)
        qtefight::GuardFrame(g_fightGuard, awaited.unknown, awaited.prompt, awaited.answer, in.nowMs);
        // (A fight's prompt is a quick-time action's proper; elsewhere those of its keys a quick-time action proper awaits, a fight's triggers live beside
        // it or not, the rest play's own: the key each goes down as, QteLogical. A frame the fights couldn't be read leaves it as it was: a prompt's tap
        // kept over it goes on as its key, never as play's.)
        if (!awaited.unknown)
            g_qteProper = awaited.prompt ? qte::kKeysV2 : awaited.proper;
        in.on = true;
        in.await = awaited.await;
        in.hold = awaited.hold;
        in.seen = awaited.seen;
        in.seenRead = awaited.seenRead;  // (a fight's press prompt counts a tap pressed once its input shows it, or when it can't be read: qte.h)
        // A fight's press prompt: one tap a squeeze (a press finishes it); its mash: again every 130 ms while the grip stays squeezed ("qtemash 0": once
        // a squeeze everywhere). A fight's prompt: pressed at once by a grip squeezed already as it opens (or since, not seen let go); a press prompt once,
        // never again whatever the grips do; kept over a frame the fights couldn't be read (qte.h's TapRule, qtetest 29a).
        qte::TapRule(g_qteMash.load(std::memory_order_relaxed), awaited.prompt, awaited.mash, in.mash, in.once);
        in.prompt = awaited.prompt;
        in.unknown = awaited.unknown;
        in.gates = awaited.gates;  // (a prompt's tap kept over a frame read unclearly only with no other action's gate open: qte.h)
        in.quick = awaited.quick;  // (a single's keys a grip squeezed already may press in a scripted moment: its quick-time actions', not play's own)
        // (One owner per squeeze: in play a hand holding something never answers, its squeeze the hands'; a hand holding nothing at all may answer E there
        // with a grip held from before, qte.h's HeldMay. Their last frame's word.)
        in.holds[0] = hands::HoldsSomething(0);
        in.holds[1] = hands::HoldsSomething(1);
        in.empty[0] = hands::HandEmpty(0);
        in.empty[1] = hands::HandEmpty(1);
        // (A grip held from before presses E in play for 10 s of E awaited in play at most, as the gun is kept in the hand: an InteractDrag left live in
        // free play never has it pressing E on and on, the game's E using whatever it targets: the review of babecfd, finding 5.)
        static qte::KeyAge s_heldEAge;
        in.heldYoung = qte::KeyKeepsGun(s_heldEAge, (in.await & qte::kKeyE) != 0 && qte::InPlay(in), in.nowMs);
        // (The test's grip: squeezed from 0.3 s after a key is awaited, a fight's next prompt with no frame between too, let go 0.2 s before the test's end;
        // "qtetest 600 held": squeezed the whole test, from 0.3 s on.)
        const bool testSqueezed = qte::TestSqueezed(g_qteTestGrip, awaited.await, in.nowMs, g_qteTestUntil.load(std::memory_order_relaxed));
        if (QteTesting(in.nowMs))
            in.squeeze[0] = (g_qteTestHeld.load(std::memory_order_relaxed)
                                 ? qte::TestHeld(in.nowMs, g_qteTestFrom.load(std::memory_order_relaxed), g_qteTestUntil.load(std::memory_order_relaxed))
                                 : testSqueezed)
                                ? 1.0f
                                : 0.0f;
        const qte::Out o = qte::Step2(g_qte2, in);
        QteSay2(o, awaited.seenRead);
        QteWatchSay(qte::WatchStep(g_qteWatch, in, o), in, o);
        QteOwnStep(in, o, &awaited, tracked);
        // (The knife's prompt yields the grips to a key awaited or a fight's prompt; a frame the fights couldn't be read is the fight's run's to keep:
        // QteFightLive holds through it, and the guard holds up a wrong key whoever sends it.)
        g_qteAwaitedNow = (awaited.await & qte::kKeysV2) != 0 || awaited.prompt;
        return o.keys;
    }
    g_qteAwaitedNow = qte::Moment(in);  // (version 1 holds every key in its scripted moment; "qte 0": none)
    qtefight::SetGuard(g_fightGuard, false, 0, in.nowMs);  // (no fights read: nothing held up)
    g_climbNow = false;  // (the live triggers aren't read but by version 2: no climb known, the stick turned as ever)
    g_throttleRead = g_clutchSeenRead = false;
    g_qteProper = qte::kKeysV1;  // (version 1 holds every quick-time key: the quick-time actions' own)
    if (g_qte2.on || g_qte2.live || g_qte2.owed)  // (switched away from version 2: its press ended, and what it knew of the grips forgotten)
        QteSay2(qte::Stop2(g_qte2, in.nowMs, qte::End::kOff), false);
    g_qteWatch = qte::Watch2{};
    g_qteFightRun = qte::FightLive{};
    QteOwnStep(in, qte::Out{}, nullptr, tracked);  // (a squeeze version 2 owned stays its own till it's let go; nothing else)
    const qte::Out o = qte::Step(g_qte, in);
    QteSay(o);
    if (o.keys & barred) {
        static ULONGLONG s_saidAt = 0;
        if (in.nowMs - s_saidAt > 2000)
            Log("QTE: the left mouse button left out of the grip's press: a launcher is in a hand (its trigger fires it)");
        s_saidAt = in.nowMs;
    }
    return o.keys & ~barred;
}

// The mappings whose key or button a prompt may name: E (use), Space (jump), the left and the right mouse button, and for version 1 Left Ctrl (crouch held;
// it sets none of the game's quick-time actions, so version 2 never asks for it).
unsigned QteKeyOf(const Mapping& m) {
    return m.action == &g_use ? qte::kKeyE : m.action == &g_jump ? qte::kKeySpace : m.action == &g_fire ? qte::kKeyLeftMouse :
           m.action == &g_ads ? qte::kKeyRightMouse : m.action == &g_crouch ? qte::kKeyCtrl : 0u;
}

// ... and whether it is among the keys to be down this frame.
bool QteButton(const Mapping& m, unsigned keys) {
    return (QteKeyOf(m) & keys) != 0;
}

// The test's squeeze with nobody in the headset (Sync's not-focused branch, after its ReleaseAll, which leaves it be meanwhile): the keys sent here.
bool QteAloneOn() {
    return QteTesting(GetTickCount64()) && g_standIn.load(std::memory_order_relaxed) && GameHasFocus();
}

void QteAloneSend(unsigned keys) {
    // (F, Z, E, Space and Left Ctrl all by QteKeys here: no mappings run with nobody in the headset. E, Space and Left Ctrl each as the key it is now.)
    QteKeys(keys, "the test grip's quick-time press");
    const Sender who("the test grip's quick-time press");
    keys &= qte::kKeyLeftMouse | qte::kKeyRightMouse;
    const unsigned changed = keys ^ g_qteAloneDown;
    if (changed & qte::kKeyLeftMouse)
        SendMouseButton(true, (keys & qte::kKeyLeftMouse) != 0);
    if (changed & qte::kKeyRightMouse)
        SendMouseButton(false, (keys & qte::kKeyRightMouse) != 0);
    g_qteAloneDown = keys;
}

void QteAlone() {
    if (QteAloneOn())
        QteAloneSend(QteStep());
}

// weapon.txt "zoom 1" with nobody in the headset (inputrules::ZoomAlone; Uprising's run of 2026-12-02: the word logged "held" and the game's FOV stayed 55,
// no mapping running with the session out of focus): the right mouse button held by the mod itself in Sync's not-focused branch while the word asks for
// it with the stand-in on and bf3 in front; let go as any of them goes (ReleaseAll too: bf3 behind, the session lost), handed to the zoom's mapping as
// the session focuses again (HandAloneButtons). A test grip's quick-time press of the right button (QteAloneSend) has the button meanwhile, ours again
// after it.
bool g_zoomAloneDown = false;

void ZoomAloneUp() {
    if (!g_zoomAloneDown)
        return;
    g_zoomAloneDown = false;
    if (g_qteAloneDown & qte::kKeyRightMouse)
        return;  // (the test grip's press has it: its own end lets it go)
    const Sender who("weapon.txt zoom, nobody in the headset");
    SendMouseButton(false, false);
    Log("Input: the game's zoom let go (weapon.txt zoom with nobody in the headset)");
}

void ZoomAlone() {
    if (!inputrules::ZoomAlone(g_holdZoom.load(std::memory_order_relaxed), g_standIn.load(std::memory_order_relaxed), GameHasFocus())) {
        ZoomAloneUp();
        return;
    }
    if (g_qteAloneDown & qte::kKeyRightMouse) {
        g_zoomAloneDown = false;  // (the test grip's press has it; held again once it's let go)
        return;
    }
    if (g_mouseDown[1])
        return;
    const Sender who("weapon.txt zoom, nobody in the headset");
    SendMouseButton(false, true);
    if (g_mouseDown[1] && !g_zoomAloneDown)
        Log("Input: the game's zoom held by the right mouse button itself (weapon.txt zoom with nobody in the headset: no mapping runs then)");
    g_zoomAloneDown = g_mouseDown[1];
}

// ---- The knife (knifeprompt.h, slotkeys.h; docs/research/knife.md) ----
// A prompt on the game's Fire with the knife up (Uprising's stab at the bazaar door, Night Shift's stairs guard): the trigger answers it as ever, and
// either grip taps the game's Fire once through the trigger's own button (KnifeStep, at the fire mapping): a squeeze after the prompt came at once, a
// grip squeezed already 0.15 s after it came; once a squeeze; never with a gun up, never over a quick-time key or a fight. weapon.txt "knifeprompt 0":
// the trigger alone. "knifetest 60": a test's left grip, let go and squeezed from 0.3 s after the grips may answer such a prompt until they may not,
// with nobody in the headset too (the stand-in on and the game in front: KnifeAlone sends the Fire itself); "knifetest 60 held": held the whole test
// from 0.3 s on (a grip held as the prompt comes: taken as held, its tap 0.15 s on); "knifetest 60 swing": a test swing instead of the grip.
// A swing of the knife's hand (knifeswing.h, KnifeSwingStep): weapon.txt "knifeswing 1" a stab swing answers those prompts as a fresh squeeze does,
// "knifeswing 2" also presses the knife's own attack in play (its Fire, the same tap), "knifeswing 0" (the default) nothing; a second number its speed
// (m/s). The knife's hand is hands.cpp's (knifehip.h: the hand that drew it at the rib cage, else the right).
std::atomic<bool> g_knifeOn{true};
knifeprompt::State g_knife;
std::atomic<ULONGLONG> g_knifeTestFrom{0}, g_knifeTestUntil{0};
std::atomic<bool> g_knifeTestHeld{false}, g_knifeTestSwing{false};
knifeprompt::TestGrip g_knifeTestGrip;
bool g_knifeAloneDown = false;   // the Fire KnifeAlone sent down
pickups::UsePoint g_knifePoint;  // the use point last targeted (the lines' words: its name, reach and place)
ULONGLONG g_knifeBarSaidAt = 0;  // (a squeeze that pressed nothing: said once a second at most)
int g_knifeBarUnsaid = 0;
std::atomic<int> g_knifeSwingMode{0};
std::atomic<float> g_knifeSwingOn{knifeswing::kOnDefault};
knifeswing::State g_knifeSwing;
ULONGLONG g_knifeSwingBarSaidAt = 0, g_knifeMoveSaidAt = 0;  // (a swing that pressed nothing, a move: said at most once a second, three a second)
int g_knifeSwingBarUnsaid = 0, g_knifeMovesUnsaid = 0;
// The moves not said (three a second at most): the fastest's peak and longest path, whether any was a swing, said with the next line or alone once
// 0.33 s have passed (the measuring session's threshold goes between the swings' lowest peak and the handling's highest: none may be lost).
float g_knifeMovesUnsaidPeak = 0.0f, g_knifeMovesUnsaidTravel = 0.0f;
bool g_knifeMovesUnsaidSwung = false;
bool g_knifeTapBySwing = false;  // (the tap under way began by a swing: the sender's words for the fights' guard's line)
// The knife's real-time swings (knifestrike.h): the last strike taken up from the hands (KnifeStrikeNew's serial, one for KnifeStep and KnifeAlone), and
// this frame's tap begun for a strike (KnifeSay's words).
uint32_t g_strikeSeen = 0;
bool g_knifeSayStrike = false;
// The fire mapping down last frame by the knife's tap alone (no trigger's or quick-time event's press with it): the triggers' press point stays 0.6
// over it (knifeprompt::TriggerDown), so a finger resting on the trigger between 0.4 and 0.6 never takes the tap over as its own press. Sync's fire
// mapping sets it each frame; FireAlone's film press and the test's tap handed over (HandAloneButtons) set it as theirs are.
bool g_fireTapAlone = false;

bool KnifeTesting(ULONGLONG now) {
    return now < g_knifeTestUntil.load(std::memory_order_relaxed);
}

// The knife's tap with nobody in the headset (Sync's not-focused branch: KnifeAlone): weapon.txt "knifetest", or the knife's real-time swings' test
// ("knifestrike test": the stand-in's still hand taken as swinging, its strikes pressed there), with the stand-in on and the game in front.
bool KnifeAloneOn() {
    return (KnifeTesting(GetTickCount64()) || (hands::KnifeStrikeMode() != 0 && hands::KnifeStrikeTest())) && g_standIn.load(std::memory_order_relaxed) &&
           GameHasFocus();
}

// This frame's In for the knife's prompt but the grips and the trigger: the use point the game targets (pickups.h), the game's weapon by its name, the
// quick-time events' word on the grips (QteStep ran before), and the game's own Fire as its input shows it (before this frame's sends).
void KnifeFrame(knifeprompt::In& in) {
    in.nowMs = GetTickCount64();
    in.on = g_knifeOn.load(std::memory_order_relaxed);
    in.front = GameHasFocus();
    pickups::UsePoint up;
    if (pickups::UseTarget(up)) {
        in.prompt.targeted = true;
        in.prompt.entity = up.entity;
        in.prompt.action = up.action;
        in.prompt.kind = up.kind;
        in.prompt.hold = up.hold;
        in.prompt.radius = up.radius;
        in.prompt.enabled = up.enabled;
        in.prompt.uses = up.uses;
        in.prompt.maxUses = up.maxUses;
        g_knifePoint = up;
    }
    const int slot = ammo::GameSlot();
    in.melee = slot >= 0 ? knifeprompt::MeleeOf(ammo::NameInSlot(slot)) : knifeprompt::Melee::kUnknown;
    in.quickTime = g_qteAwaitedNow;
    in.fight = g_qteFightNow.load(std::memory_order_relaxed);
    for (int h = 0; h < 2; ++h)
        in.owned[h] = g_qteOwnsNow[h].load(std::memory_order_relaxed);
    // (A swing's moment: weapon.txt "knifeswing", a scripted moment, the soldier on foot.)
    in.swingMode = g_knifeSwingMode.load(std::memory_order_relaxed);
    in.scripted = g_qteCutscene.load(std::memory_order_relaxed) ||
                  (g_qteTurn.load(std::memory_order_relaxed) && !g_qteTurnArmed.load(std::memory_order_relaxed));
    in.onFoot = g_onFootNow.load(std::memory_order_relaxed) == 1;  // (input::OnFoot: no soldier read is a menu, a load or a death)
    // (The game's input only while it tells something: a prompt on Fire up, or a tap's Fire being looked for. Nothing more is read in ordinary play.)
    if (knifeprompt::OnFire(in.prompt) || g_knife.watching)
        in.fireSeen = qtewatch::FireDown(&in.fireRead);
}

// The test's grip ("knifetest"), as the left grip's (Sync's thread alone: a new test, by its start, starts it afresh). "knifetest 60 swing": a test
// swing of the right hand instead (in.swing, 3.0 m/s): 0.3 s after a prompt on Fire may be answered, once a prompt; with the knife up and no such
// prompt, every 1.5 s (the knife's own attack with "knifeswing 2"; with 1, said as pressing nothing).
void KnifeTestGrip(knifeprompt::In& in) {
    if (!KnifeTesting(in.nowMs))
        return;
    static ULONGLONG s_from = 0;
    static bool s_live = false, s_swung = false;
    static ULONGLONG s_liveSince = 0, s_slashAt = 0;
    if (const ULONGLONG from = g_knifeTestFrom.load(std::memory_order_relaxed); from != s_from) {
        s_from = from;
        g_knifeTestGrip = knifeprompt::TestGrip{};
        s_live = s_swung = false;
        s_slashAt = in.nowMs;
    }
    const ULONGLONG until = g_knifeTestUntil.load(std::memory_order_relaxed);
    if (g_knifeTestSwing.load(std::memory_order_relaxed)) {
        if (in.nowMs + knifeprompt::kTestEnd >= until || in.nowMs < g_knifeTestFrom.load(std::memory_order_relaxed))
            return;
        const bool live = knifeprompt::Live(in);
        if (live && !s_live)
            s_liveSince = in.nowMs, s_swung = false;
        s_live = live;
        bool swing = false;
        if (live && !s_swung && in.nowMs >= s_liveSince + knifeprompt::kTestAfter) {
            swing = s_swung = true;
        } else if (!live && knifeprompt::IsMelee(in.melee) && (in.nowMs < s_slashAt || in.nowMs - s_slashAt >= 1500)) {
            swing = true;
        }
        if (swing) {
            s_slashAt = in.nowMs;
            in.swing = true;
            in.swingHand = 1;
            in.swingSpeed = 3.0f;
        }
        return;
    }
    const bool squeezed = g_knifeTestHeld.load(std::memory_order_relaxed)
                              ? knifeprompt::TestHeld(in.nowMs, g_knifeTestFrom.load(std::memory_order_relaxed), until)
                              : knifeprompt::TestSqueezed(g_knifeTestGrip, knifeprompt::Live(in), in.nowMs, until);
    in.read[0] = true;
    in.squeeze[0] = squeezed ? 1.0f : 0.0f;
}

// This frame's swing of the knife's hand (knifeswing.h), from the runtime's own speed and place of its controller as Sync located it (raw: its place
// and turn valid, its speed given; never a grip placed from its aim) and the body's heading (pouch.h). The knife's hand is hands.cpp's; the knife up
// with no word from it (the mod's hands off): the right, the game's.
knifeswing::Out KnifeSwingStep(const knifeprompt::In& kin) {
    knifeswing::In in;
    in.nowMs = kin.nowMs;
    in.mode = g_knifeSwingMode.load(std::memory_order_relaxed);
    // (The knife's real-time swings on, weapon.txt "knifestrike": a stab swing answers the prompts on Fire as "knifeswing 1" has it, whatever the
    // knifeswing line, so a swing at a stealth kill's guard answers its prompt as the grips and the trigger do; the attack in play is the strike's.)
    if (hands::KnifeStrikeMode() != 0)
        in.mode = knifeswing::kModePrompts;
    in.on = g_knifeSwingOn.load(std::memory_order_relaxed);
    in.knifeUp = knifeprompt::IsMelee(kin.melee);
    int hand = hands::KnifeHand();
    if (hand < 0 && in.knifeUp)
        hand = 1;
    in.hand = hand;
    if (hand == 0 || hand == 1) {
        const XrSpaceLocationFlags flags = g_handFlags[hand];
        const bool placed = (flags & XR_SPACE_LOCATION_POSITION_VALID_BIT) && (flags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT) && !g_gripFromAim[hand];
        in.seen = placed && g_handLinearValid[hand];
        in.at[0] = g_handRaw[hand].x, in.at[1] = g_handRaw[hand].y, in.at[2] = g_handRaw[hand].z;
        in.velocity[0] = g_handLinear[hand].x, in.velocity[1] = g_handLinear[hand].y, in.velocity[2] = g_handLinear[hand].z;
        // (A runtime that gives the controller's place but not its speed, 90 frames on end: no swing at all; said once a run, so a player's report tells
        // why.)
        static bool s_noSpeedSaid = false;
        static int s_noSpeedFrames = 0;
        s_noSpeedFrames = placed && !g_handLinearValid[hand] && in.mode != knifeswing::kModeOff && in.knifeUp ? s_noSpeedFrames + 1 : 0;
        if (s_noSpeedFrames >= 90 && !s_noSpeedSaid) {
            s_noSpeedSaid = true;
            Log("Knife: the %s controller's speed isn't given by the VR runtime (only its place): no swing presses anything (the trigger and the grips "
                "as ever)",
                hand == 0 ? "left" : "right");
        }
    }
    float neck[3], yaw = 0.0f;
    in.body = pouch::BodyFrame(neck, yaw) && std::isfinite(yaw);
    in.forward[0] = -std::sin(yaw), in.forward[1] = 0.0f, in.forward[2] = -std::cos(yaw);  // (pouch.h: forward is (-sin, 0, -cos))
    // The knife's place at the rib cage (weapon.txt "knifehip", on by default): its middle in the room (the body's axes: right (cos, 0, -sin), up,
    // forward), so the reach that puts the knife back there is no swing.
    float hipBody[3];
    if (in.body && hands::KnifeHipMiddle(hipBody)) {
        const float c = std::cos(yaw), s = std::sin(yaw);
        in.hip = true;
        in.hipAt[0] = neck[0] + c * hipBody[0] - s * hipBody[2];
        in.hipAt[1] = neck[1] + hipBody[1];
        in.hipAt[2] = neck[2] - s * hipBody[0] - c * hipBody[2];
    }
    return knifeswing::Step(g_knifeSwing, in);
}

// The swing's lines: one that pressed nothing of its own (the knife still coming up, too soon), and each move of the knife's hand as it ends (its peak,
// its path, whether it was a swing) while "knifeswing" isn't 0: the measuring session's numbers (three a second at most, the rest counted).
void KnifeSwingSay(const knifeswing::Out& sw, const knifeprompt::In& in) {
    static const char* const kHand[2] = {"left", "right"};
    const ULONGLONG now = GetTickCount64();
    if (sw.swing && sw.why != knifeswing::Why::kNone) {
        if (!g_knifeSwingBarSaidAt || now < g_knifeSwingBarSaidAt || now - g_knifeSwingBarSaidAt >= 1000) {
            Log("Knife: a swing of the %s hand (%.1f m/s, %.0f cm in 0.12 s) pressed nothing: %s%s", kHand[sw.hand == 0 ? 0 : 1],
                static_cast<double>(sw.speed), static_cast<double>(sw.travel) * 100.0, knifeswing::WhyWord(sw.why),
                g_knifeSwingBarUnsaid ? " (more not said)" : "");
            g_knifeSwingBarSaidAt = now;
            g_knifeSwingBarUnsaid = 0;
        } else {
            ++g_knifeSwingBarUnsaid;
        }
    }
    const bool sayNow = !g_knifeMoveSaidAt || now < g_knifeMoveSaidAt || now - g_knifeMoveSaidAt >= 333;
    char unsaid[160] = "";
    if (g_knifeMovesUnsaid)
        snprintf(unsaid, sizeof(unsaid), " (%d more moves not said: the fastest peaked %.2f m/s, the longest path %.0f cm in 0.12 s%s)", g_knifeMovesUnsaid,
                 static_cast<double>(g_knifeMovesUnsaidPeak), static_cast<double>(g_knifeMovesUnsaidTravel) * 100.0,
                 g_knifeMovesUnsaidSwung ? ", a swing among them" : ", none a swing");
    if (sw.moveEnded && in.swingMode != knifeswing::kModeOff) {
        if (sayNow) {
            Log("Knife: a move of the %s hand with %s up: its peak %.2f m/s, its longest path %.0f cm in 0.12 s, %.2f s long: %s (a swing is %.1f m/s)%s",
                kHand[g_knifeSwing.hand == 0 ? 0 : 1], knifeprompt::MeleeName(in.melee), static_cast<double>(sw.movePeak),
                static_cast<double>(sw.moveTravel) * 100.0, static_cast<double>(sw.moveMs) / 1000.0,
                sw.moveSwung ? "a swing" : knifeswing::ShortWord(sw.moveShort),
                static_cast<double>(knifeswing::ClampOn(g_knifeSwingOn.load(std::memory_order_relaxed))), unsaid);
            g_knifeMoveSaidAt = now;
            g_knifeMovesUnsaid = 0;
            g_knifeMovesUnsaidPeak = g_knifeMovesUnsaidTravel = 0.0f;
            g_knifeMovesUnsaidSwung = false;
        } else {
            ++g_knifeMovesUnsaid;
            g_knifeMovesUnsaidPeak = std::max(g_knifeMovesUnsaidPeak, sw.movePeak);
            g_knifeMovesUnsaidTravel = std::max(g_knifeMovesUnsaidTravel, sw.moveTravel);
            g_knifeMovesUnsaidSwung = g_knifeMovesUnsaidSwung || sw.moveSwung;
        }
    } else if (g_knifeMovesUnsaid && sayNow) {
        // (No move ended this frame: the ones held back said alone, so the fastest of them is never lost.)
        Log("Knife: %d moves of the knife's hand not said: the fastest peaked %.2f m/s, the longest path %.0f cm in 0.12 s, %s", g_knifeMovesUnsaid,
            static_cast<double>(g_knifeMovesUnsaidPeak), static_cast<double>(g_knifeMovesUnsaidTravel) * 100.0,
            g_knifeMovesUnsaidSwung ? "a swing among them" : "none a swing");
        g_knifeMoveSaidAt = now;
        g_knifeMovesUnsaid = 0;
        g_knifeMovesUnsaidPeak = g_knifeMovesUnsaidTravel = 0.0f;
        g_knifeMovesUnsaidSwung = false;
    }
}

void KnifeSay(const knifeprompt::Out& o, const knifeprompt::In& in) {
    static const char* const kHand[2] = {"left", "right"};
    static char s_fireSid[pickups::kName] = "(no name)";  // (the prompt on Fire as it came: its going names it, whatever is targeted by then)
    static bool s_drawSaid = false;
    if (!s_drawSaid && knifeprompt::IsMelee(in.melee)) {  // (once: whether the knife is drawn in the hand as it first comes up, and what that waits for)
        s_drawSaid = true;
        // The knife in the hand's own state (weapon.txt "knifehand", knifehand.h's gate in hands.cpp, whose lines say each time it comes and goes), and
        // only the row that gates it: kniferows.h's hold row (never Missing()'s first row: once the hold is filled in that is the swing's speed, which
        // gates the swing, not the hand; the review of 2026-12-02).
        const int mode = skin::KnifeHandMode();
        const kniferows::Owed& hold = kniferows::kOwed[kniferows::kOwedHand];
        const char* const name = knifeprompt::MeleeName(in.melee);
        if (in.melee == knifeprompt::Melee::kMachete) {
            // (Dima's machete, Comrades: its own rows and its own switch, kniferows.h kMacheteApproval and weapon.txt "machetehand": skin::MacheteInHand.
            // hands.cpp's lines say each time it comes into a hand, and why not.)
            if (skin::MacheteInHand())
                Log("Knife: %s up: in the hand that holds it, the game's own hand on it by its own rows (kniferows.h kMacheteHold, kMacheteGrip)%s; your "
                    "own empty hands meanwhile whenever it can't be (hands.cpp's \"Knife:\" lines say when and why). The trigger is the game's own attack",
                    name, kniferows::MacheteHoldReady() ? "" : " (weapon.txt machetehand 1, for the films: not approved for players yet)");
            else
                Log("Knife: %s up, not in the hand (%s): the game's own ways with it, as before (your own empty hands while they're on)", name,
                    mode == 0                      ? "weapon.txt knifehand 0"
                    : skin::MacheteHandWord() == 0 ? "weapon.txt machetehand 0"
                                                   : "not approved yet: kniferows.h kMacheteApproval; weapon.txt machetehand 1 films it");
        } else if (mode == 2)  // (knifehand::Mode::kTest)
            Log("Knife: %s up, weapon.txt knifehand test: drawn in the hand that holds it for the measuring session (its hold %s; hands.cpp's lines say "
                "when it's in the hand and why not)",
                name, kniferows::HoldReady() ? "approved" : "not approved for players");
        else if (mode == 1 && kniferows::HoldReady())
            Log("Knife: %s up, weapon.txt knifehand 1 (the default since the owner's look of 2026-12-02): in the hand that holds it, the game's own hand "
                "on it, %s, %s; your own empty hands meanwhile whenever it can't be (hands.cpp's \"Knife:\" and \"Empty hands:\" lines say "
                "when and why). The trigger is the game's own knife attack (its hit along that hand's aim, its stab and stealth-kill prompts)",
                name,
                skin::KnifeHandPath()    ? "the fingers as the game has them"
                : skin::KnifeHandLoose() ? "the fingers as the game has them (knifehand loose)"
                                         : "the fingers firm round the handle",
                skin::KnifeHandPath() ? "following the game's slash in the fingers (knifehand path)" : "held still in the hand through the attack");
        else if (mode == 1)
            Log("Knife: %s up: the knife in the hand (weapon.txt knifehand 1, the default) waits for kniferows.h's hold row (%s: measured %s, its slash's "
                "path recorded %s, approved %s; from %s): your own hands at the controllers meanwhile, the knife not drawn",
                name, hold.what, kniferows::kHold.measured ? "yes" : "no", kniferows::kHold.path ? "yes" : "no", kniferows::kHold.approved ? "yes" : "no",
                hold.from);
        else if (skin::EmptyHandsMode())  // (emptyhands.h: the player's own hands, the knife not drawn; "Empty hands:" lines)
            Log("Knife: %s up: your own hands at the controllers, the knife not drawn (weapon.txt knifehand 0: the old way; with no knifehand line the "
                "knife is in the hand that holds it)",
                name);
        else
            Log("Knife: %s up, drawn as the game draws it (weapon.txt knifehand 0 and emptyhands 0: the game's own arm and knife)", name);
    }
    const pickups::UsePoint& up = g_knifePoint;
    if (o.went) {
        const bool scripted = g_qteCutscene.load(std::memory_order_relaxed) ||
                              (g_qteTurn.load(std::memory_order_relaxed) && !g_qteTurnArmed.load(std::memory_order_relaxed));
        Log("Knife: the prompt %s on Fire gone after %.2f s (the grips' and swings' taps at it: %u)%s", s_fireSid, static_cast<double>(o.upMs) / 1000.0,
            o.wentTaps, scripted ? "; a scripted moment is on (its scene?)" : "");
    }
    if (o.came)
        strncpy_s(s_fireSid, up.sid[0] ? up.sid : "(no name)", _TRUNCATE);
    const char* sid = s_fireSid;
    if (o.came) {
        if (o.answerable)
            Log("Knife: the game targets the prompt %s on Fire (%.1f m, %u of %u uses; at (%.2f %.2f %.2f)) with %s up: the trigger answers it, and either "
                "grip taps Fire once (%llu ms; a grip held already, 0.15 s on)%s",
                sid, up.radius, up.uses, up.maxUses, up.world[12], up.world[13], up.world[14], knifeprompt::MeleeName(in.melee), knifeprompt::kTapMs,
                in.swingMode >= knifeprompt::kSwingPrompts ? ", and a stab swing of the knife's hand" : "");
        else
            Log("Knife: the game targets the prompt %s on Fire (%.1f m, hold %.2f s, %u of %u uses, %s; at (%.2f %.2f %.2f)), %s up: the grips don't answer it "
                "(%s); the trigger does",
                sid, up.radius, up.hold, up.uses, up.maxUses, up.enabled ? "on" : "off", up.world[12], up.world[13], up.world[14],
                knifeprompt::MeleeName(in.melee), knifeprompt::BarWord(o.why));
    }
    if (o.byTrigger)
        Log("Knife: the trigger pressed Fire at the prompt %s (the game's own way)", sid);
    if (o.began && o.bySwing && g_knifeSayStrike)
        Log("Knife strike: pressed: the %s hand's swing (%.1f m/s) whose blade met something%s%s: Fire tapped %llu ms (weapon.txt knifestrike)",
            kHand[o.hand == 0 ? 0 : 1], static_cast<double>(o.swingSpeed), o.slash ? ", the knife's own attack" : " at the prompt ", o.slash ? "" : sid,
            knifeprompt::kTapMs);
    else if (o.began && o.bySwing && o.slash)
        Log("Knife: a swing of the %s hand (%.1f m/s): the knife's own attack, its Fire tapped %llu ms (weapon.txt knifeswing 2)", kHand[o.hand == 0 ? 0 : 1],
            static_cast<double>(o.swingSpeed), knifeprompt::kTapMs);
    else if (o.began && o.bySwing)
        Log("Knife: a stab swing of the %s hand (%.1f m/s) at the prompt %s: Fire tapped %llu ms, as the trigger's own press", kHand[o.hand == 0 ? 0 : 1],
            static_cast<double>(o.swingSpeed), sid, knifeprompt::kTapMs);
    else if (o.began)
        Log("Knife: the %s grip %s at the prompt %s: Fire tapped %llu ms, as the trigger's own press", kHand[o.hand == 0 ? 0 : 1],
            o.byHold ? "squeezed already as the grips could answer it (taken as it was held, 0.15 s on)" : "squeezed", sid, knifeprompt::kTapMs);
    if (o.cut)
        Log("Knife: the tap's Fire let up after %llu ms: the game's weapon isn't the knife any more (%s): no Fire of the mod's goes on into a gun", o.cutMs,
            in.melee == knifeprompt::Melee::kUnknown ? "not known now" : "a gun come up: a kit's");
    if (o.seen)
        Log("Knife: the tap's Fire seen by the game after %llu ms", o.seenMs);
    if (o.unseen)
        Log("Knife: the tap's Fire NOT seen by the game in %llu ms (its input read)", knifeprompt::kSeenMs);
    if (o.unread)
        Log("Knife: the tap's Fire: the game's input couldn't be read to tell whether it saw it");
    if (o.bar != knifeprompt::Bar::kNone) {
        const ULONGLONG now = GetTickCount64();
        if (!g_knifeBarSaidAt || now < g_knifeBarSaidAt || now - g_knifeBarSaidAt >= 1000) {
            Log("Knife: the %s grip's squeeze at the prompt %s pressed nothing: %s%s", kHand[o.barHand == 0 ? 0 : 1], sid, knifeprompt::BarWord(o.bar),
                g_knifeBarUnsaid ? " (more such squeezes not said)" : "");
            g_knifeBarSaidAt = now;
            g_knifeBarUnsaid = 0;
        } else {
            ++g_knifeBarUnsaid;
        }
    }
    if (o.swingBar != knifeprompt::Bar::kNone) {
        const ULONGLONG now = GetTickCount64();
        if (!g_knifeSwingBarSaidAt || now < g_knifeSwingBarSaidAt || now - g_knifeSwingBarSaidAt >= 1000) {
            Log("Knife: a swing of the %s hand (%.1f m/s) pressed nothing: %s%s", kHand[o.swingBarHand == 0 ? 0 : 1], static_cast<double>(in.swingSpeed),
                knifeprompt::BarWord(o.swingBar), g_knifeSwingBarUnsaid ? " (more not said)" : "");
            g_knifeSwingBarSaidAt = now;
            g_knifeSwingBarUnsaid = 0;
        } else {
            ++g_knifeSwingBarUnsaid;
        }
    }
}

// The knife's real-time swings (knifestrike.h, weapon.txt "knifestrike"), into this frame's In before knifeprompt's step: the blade's contact at a
// swing's speed presses the knife's attack in play, as a swing's tap (kSwingAll: knifeprompt's own bars, a gun up, the trigger's press, a tap under way,
// a scene, a fight, bf3 not in front). While strikes are on, the speed-only swing (knifeswing) answers the prompts on Fire alone (the stab's and the
// stealth kills': KnifeSwingStep), and away from such a prompt it isn't handed to knifeprompt at all: the attack in play is the blade's contact's (the
// "Knife strike:" lines say what it met), never knifeswing's advice for a swing that pressed nothing. Whether a strike was taken up this frame.
bool KnifeStrikeTake(knifeprompt::In& in) {
    int hand = -1;
    float speed = 0.0f;
    const bool strike = hands::KnifeStrikeNew(g_strikeSeen, hand, speed);  // (kept up with its serial in every mode: none pending when it's turned on)
    if (hands::KnifeStrikeMode() == 0) {
        if (strike)
            hands::KnifeStrikePressed(false, "weapon.txt knifestrike turned off");
        return false;
    }
    in.swingMode = knifeprompt::kSwingPrompts;
    if (in.swing && !(knifeprompt::OnFire(in.prompt) && in.front))
        in.swing = false;
    if (strike) {
        in.swing = true;
        in.swingHand = hand;
        in.swingSpeed = speed;
        in.swingMode = knifeprompt::kSwingAll;
    }
    return strike;
}

// After knifeprompt's step: the hands' word on a strike's tap (pressed: the takedown watched from now; else why not), and one press a swing: a strike's
// tap spends the same swing's speed-only swing (knifeswing), the speed-only swing's tap at a prompt spends the same swing's blade contacts (the review of
// 1c43a51: a long reach at Night Shift's 5 m stealth kill could press Fire twice, more than 0.18 s apart, the second into its lead-in).
void KnifeStrikeAfter(const knifeprompt::Out& o, bool strike) {
    const bool tapped = o.began && o.bySwing;
    if (strike) {
        hands::KnifeStrikePressed(tapped, tapped ? "" : knifeprompt::BarWord(o.swingBar));
        if (tapped)
            knifeswing::Spend(g_knifeSwing);
    } else if (tapped && hands::KnifeStrikeMode() != 0) {
        hands::KnifeStrikeSpend();
    }
    g_knifeSayStrike = strike && tapped;
}

// Sync's, at the fire mapping (bf3 in front, the headset's session focused): triggerDown the trigger's own press as FireButton gave it; whether the
// grips' tap or a swing's holds the game's Fire down this frame.
bool KnifeStep(bool triggerDown) {
    knifeprompt::In in;
    KnifeFrame(in);
    in.triggerDown = triggerDown;
    in.read[0] = g_squeezeRead[0], in.read[1] = g_squeezeRead[1];
    in.squeeze[0] = g_leftSqueeze, in.squeeze[1] = g_rightSqueeze;
    const knifeswing::Out sw = KnifeSwingStep(in);
    in.swing = sw.swing && sw.why == knifeswing::Why::kNone;
    in.swingHand = sw.hand;
    in.swingSpeed = sw.speed;
    // The knife's real-time swings: a strike as a swing's tap in play, the speed-only swing to the prompts alone (KnifeStrikeTake), one press a swing.
    const bool strike = KnifeStrikeTake(in);
    KnifeTestGrip(in);
    const knifeprompt::Out o = knifeprompt::Step(g_knife, in);
    KnifeStrikeAfter(o, strike);
    if (o.began)
        g_knifeTapBySwing = o.bySwing;
    KnifeSay(o, in);
    KnifeSwingSay(sw, in);
    return o.fire;
}

void KnifeAloneSend(bool down) {
    if (down == g_knifeAloneDown)
        return;
    const Sender who("the knife's tap with nobody in the headset (weapon.txt knifetest, or knifestrike test)");
    SendMouseButton(true, down);
    g_knifeAloneDown = down;
}

// The tests with nobody in the headset (Sync's not-focused branch, after its ReleaseAll, which leaves it be meanwhile): the Fire sent here, for the
// test's grip ("knifetest") and for the strikes of the stand-in's swing ("knifestrike test": KnifeStep's own way, the trigger and the grips unread).
void KnifeAlone() {
    if (!KnifeAloneOn()) {
        KnifeAloneSend(false);
        return;
    }
    knifeprompt::In in;
    KnifeFrame(in);
    const bool strike = KnifeStrikeTake(in);
    KnifeTestGrip(in);  // (no controller read: the test's left grip alone; no trigger)
    const knifeprompt::Out o = knifeprompt::Step(g_knife, in);
    KnifeStrikeAfter(o, strike);
    KnifeSay(o, in);
    KnifeAloneSend(o.fire);
}

// The session focused again (the headset woken on its sensor with nobody in it, as in a film) with a mouse button still down that a test sent in
// Sync's not-focused branch (KnifeAlone's tap; QteAlone's press of either button): handed to its mapping (the fire mapping, the zoom's), which lets it
// up the frame its own press ends (the knife's tap goes on through KnifeStep, a quick-time press through QteStep), so it never stays down with nothing
// left to let it go (the review of 1863003: the tap's end, or a gun come up, on the very frame the session came back). Only the test words with the
// stand-in send these: in play nothing is down here.
void HandAloneButtons() {
    const bool fire = g_knifeAloneDown || (g_qteAloneDown & qte::kKeyLeftMouse) != 0;
    const bool zoom = (g_qteAloneDown & qte::kKeyRightMouse) != 0 || g_zoomAloneDown;  // (weapon.txt zoom's own too: ZoomAlone)
    if (!fire && !zoom)
        return;
    for (Mapping& m : g_buttons) {
        if (fire && m.action == &g_fire && !m.down) {
            m.down = true;
            g_fireTapAlone = g_knifeAloneDown && !(g_qteAloneDown & qte::kKeyLeftMouse);  // (a knife's tap: the trigger's press point stays 0.6)
        }
        if (zoom && m.action == &g_ads && !m.down)
            m.down = true;
    }
    Log("Input: the session focused again with %s down from a test with nobody in the headset: its mapping lets it up as its press ends",
        fire && zoom ? "both mouse buttons" : fire ? "the fire button" : "the right mouse button");
    g_knifeAloneDown = false;
    g_qteAloneDown &= ~(qte::kKeyLeftMouse | qte::kKeyRightMouse);
    g_zoomAloneDown = false;
}

// B (slotkeys.h), weapon.txt "slotkeys 1": tapped, the knife (slot 7, key 6); held 0.7 s, the claymore (slot 4, key 3); again with that one up, the gun
// before. Each a key held as a pick's (HoldSelect), never one of the user's picks (NotePick: the holsters keep the hands as they were). "slotkeys 0"
// (the default: B never tried in the game, and the owner's way to the knife is his holster, the left rib cage since 2026-12-09; the review of
// 1863003): B does nothing, as before. Sync's, at B's mapping (the crouch's, whose own press the head's crouch has replaced), with bf3 in front.
std::atomic<bool> g_slotKeysOn{false};
slotkeys::State g_slotKeys;
bool g_bHoldTook = false;  // this hold of B pressed slotkeys' hold key (the claymore): the pause menu's hold yields (pausemenu.h)

// The game's pause menu by B held 1.5 s (pausemenu.h): Escape tapped, sent only with bf3 in front, never in a quick-time event, at a prompt or in a
// scripted scene, nor with a Ctrl, Alt or Windows key down. weapon.txt "pausebutton 0": off. Render thread (Sync; ReleaseAll lets go of Escape).
std::atomic<bool> g_pauseOn{true};
pausemenu::State g_pause;

// A Ctrl, Alt or Windows key down now (pausemenu::Modifier): one the mod holds by its own record (the head's real crouch on Left Ctrl), or one Windows
// has down (the keyboard's; its state has the mod's sends in it too). Escape with it is Windows' own: Ctrl+Esc its Start menu over the game.
bool ModifierDown() {
    for (const SentAs& s : g_sentAs)
        if (s.down && pausemenu::Modifier(s.as.dik))
            return true;
    for (const int vk : {VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN})
        if (GetAsyncKeyState(vk) & 0x8000)
            return true;
    return false;
}

void PauseStep(bool b) {
    pausemenu::In in;
    in.nowMs = GetTickCount64();
    in.on = g_pauseOn.load(std::memory_order_relaxed);
    in.b = b;
    in.front = GameHasFocus();
    in.quickTime = g_qteAnyLiveNow.load(std::memory_order_relaxed) || g_qteAwaitedNow || g_qteFightNow.load(std::memory_order_relaxed) ||
                   g_qteKeyInPlayNow.load(std::memory_order_relaxed);
    pickups::UsePoint point;
    in.prompt = (pickups::UseTarget(point) && point.entity && point.enabled && point.kind == 0 && (!point.maxUses || point.uses < point.maxUses)) ||
                g_knife.live;
    in.scene = g_qteCutscene.load(std::memory_order_relaxed);
    in.taken = g_bHoldTook;
    in.modifier = b && ModifierDown();  // (read only while B is held: the step asks it only then)
    if (!b)
        g_bHoldTook = false;
    const pausemenu::Out o = pausemenu::Step(g_pause, in);
    const Sender who("B held (the pause menu)");
    if (o.release)
        SendKey(pausemenu::kScanEscape, false);
    if (o.press) {
        SendKey(pausemenu::kScanEscape, true);
        Log("Input: B held %.1f s: Escape, the game's pause menu (B held again closes it; weapon.txt pausebutton 0: off)", pausemenu::kHoldMs / 1000.0);
    } else if (o.refused != pausemenu::Why::kNone) {
        Log("Input: B held %.1f s: no pause menu: %s", pausemenu::kHoldMs / 1000.0, pausemenu::WhyWord(o.refused));
    }
}

void SlotKeysStep(bool b) {
    slotkeys::In in;
    in.nowMs = GetTickCount64();
    in.on = g_slotKeysOn.load(std::memory_order_relaxed);
    in.read = true;
    in.b = b;
    in.gameSlot = ammo::GameSlot();
    for (int i = 0; i < slotkeys::kSlots; ++i)
        in.kind[i] = slotkeys::KindOf(ammo::SlotCarried(i), ammo::NameInSlot(i));
    in.scripted = g_qteCutscene.load(std::memory_order_relaxed) ||
                  (g_qteTurn.load(std::memory_order_relaxed) && !g_qteTurnArmed.load(std::memory_order_relaxed));
    in.fight = g_qteFightNow.load(std::memory_order_relaxed);
    in.rifleLies = !hands::HoldsGun() && !hands::GunStowed();
    in.busy = g_selectScan != 0 || g_m320Shot != M320Shot::kIdle;
    const slotkeys::Out o = slotkeys::Step(g_slotKeys, in);
    if (!o.tap && !o.hold)
        return;
    const char* how = o.tap ? "B tapped" : "B held 0.7 s";
    if (o.why != slotkeys::Why::kNone) {
        const int slot = o.tap ? slotkeys::kKnifeSlot : slotkeys::kClaymoreSlot;
        const char* name = ammo::NameInSlot(slot);
        Log("Input: %s (%s): nothing picked: %s (slot %d holds %s; the game's weapon is slot %d)", how, o.tap ? "the knife" : "the claymore",
            slotkeys::WhyWord(o.why), slot, name[0] ? name : "nothing", in.gameSlot);
        return;
    }
    HoldSelect(slotkeys::ScanOfKey(o.key));
    if (o.hold)
        g_bHoldTook = true;  // (this hold of B is the claymore's: no pause menu at its end, pausemenu.h)
    if (o.toGun) {
        g_toLauncher = o.slot == 0;  // (as holsters' SelectSlot: Y held's next toggle from this gun)
        const char* name = ammo::NameInSlot(o.slot);
        Log("Input: %s: %s put away, back to %s (slot %d, key %d)", how, slotkeys::KindName(o.from), name[0] ? name : "the gun", o.slot, o.key);
    } else {
        Log("Input: %s: %s (slot %d, key %d)", how, slotkeys::KindName(o.kind), o.slot, o.key);
    }
}

// keepFire: the fire button left as it is, for a film round's trigger with nobody in the headset (FireAlone works it then). keepX: X's
// press, R and the D-pad's right left as they are, for a test round's D-pad press then (Sync works them). keepCrouch: the crouch mapping's key left
// down, and the stick's crouch-and-hold kept (stance::LetGo's keepClutch): with bf3 in front only (never a key held into another window).
void ReleaseAll(bool keepCrouch = false, bool keepFire = false, bool keepX = false) {
    // A pick keeps its time with the game in front (the headset off, this runs every frame: the grenade launcher's way back, a frame long, was never taken).
    if (g_selectScan && (!GameHasFocus() || GetTickCount64() >= g_selectUntil)) {
        SendKey(g_selectScan, false);
        g_selectScan = 0;
    }
    if (g_m320Key && (!GameHasFocus() || GetTickCount64() >= g_m320KeyUntil)) {
        SendKey(g_m320Key, false);
        g_m320Key = 0;
    }
    if (g_grenadeKey && (!GameHasFocus() || GetTickCount64() - g_grenadeKeyAt >= kGrenadeKeyMost)) {
        SendKey(kScanG, false);  // (grenades by hand: never left down out of bf3's window, nor past its most)
        g_grenadeKey = false;
    }
    if (pausemenu::LetGo(g_pause)) {  // (the pause menu's Escape: never left down; the hold under way forgotten)
        const Sender who("B held (the pause menu)");
        SendKey(pausemenu::kScanEscape, false);
    }
    const bool clutchWas = stance::ClutchHeld(g_stanceState);
    if (const int key = stance::LetGo(g_stanceState, keepCrouch)) {  // (the stick's key let go, its gestures and any change under way dropped)
        const Sender who("the right stick's stance");
        if (key == stance::kKeyX || key == stance::kKeyZ)
            SendKey(key == stance::kKeyX ? kScanX : kScanZ, false);
    }
    if (clutchWas && !stance::ClutchHeld(g_stanceState))  // (kept with bf3 in front unless the session is lost for good: stance::KeepClutch)
        Log("Input: Left Ctrl let go (the right stick's crouch-and-hold): %s; the game stands the soldier when it next reads its keys",
            GameHasFocus() ? "the VR session is lost for good (SteamVR closed or crashed, the headset's link gone): nothing would let it go after this"
                           : "bf3 not in front");
    g_useSince = 0;
    g_useTapUntil = 0;  // (a prompt's E for a hand's use: over with everything else, never pressed again as the game comes back)
    // A quick-time event's press (qte.h): over with everything else (its mapped ones go with the mappings below; with keepFire, a film's, none is down).
    const bool qteWas = (g_qteMapKeys & qte::kKeyLeftMouse) != 0;  // (the fire button down is its own then, not a film's: let go whatever keepFire says)
    g_qteMapKeys = 0;
    if (!QteAloneOn()) {
        QteSay(qte::Stop(g_qte, GetTickCount64(), qte::End::kFront));
        QteSay2(qte::Stop2(g_qte2, GetTickCount64(), qte::End::kFront), false);
        QteAloneSend(0);
        // (Nothing awaited as far as the hands know till the next step reads it again; a squeeze the event owned stays its own till it's let go.)
        g_qteKeyInPlayNow.store(false, std::memory_order_relaxed);
        g_qteFightNow.store(false, std::memory_order_relaxed);
        g_qteAnyLiveNow.store(false, std::memory_order_relaxed);
        g_qteFightRun = qte::FightLive{};
        g_qteAwaitedNow = false;
        if (g_qteGrips.load(std::memory_order_relaxed) && g_qteVersion.load(std::memory_order_relaxed) == 2)
            QteOwnAlone();  // (weapon.txt "qtegrips 1": the reader run on, the owner stepped: a hand unseen a second, its grip set free)
        for (int h = 0; h < 2; ++h)
            g_qteOwnsNow[h].store(g_qteOwner.owns[h], std::memory_order_relaxed);
    }
    // The knife's tap at a prompt on Fire, over with everything else (its own test with nobody in the headset goes on: KnifeAlone), and B's press.
    if (!KnifeAloneOn()) {
        knifeprompt::Stop(g_knife, GetTickCount64());
        KnifeAloneSend(false);
    }
    knifeswing::Stop(g_knifeSwing);  // (the knife's hand's path afresh: no swing across the gap, quiet before the next)
    slotkeys::Stop(g_slotKeys);
    // (weapon.txt zoom's right button held with nobody in the headset, ZoomAlone: let go once it may not be, bf3 behind or the word or the stand-in gone.)
    if (g_zoomAloneDown &&
        !inputrules::ZoomAlone(g_holdZoom.load(std::memory_order_relaxed), g_standIn.load(std::memory_order_relaxed), GameHasFocus()))
        ZoomAloneUp();
    for (Mapping& m : g_buttons)
        if (m.down && !(keepCrouch && m.action == &g_crouch) && !(keepFire && m.action == &g_fire && !qteWas))
            Press(m, false), m.down = false;
    for (StickKey& k : g_moveKeys)
        if (k.down)
            SendKey(k.scan, false), k.down = false;
    if (!keepX) {
        PressR(false);
        g_xDown = g_xHeld = false;
        ammo::TubeAsk(false);  // (the shotgun's asking with it: no let-go of X is seen after this)
        g_tubeRAt = 0;
        g_eject = ejectkey::State{};  // (as X: still held when it comes back, a new press, judged afresh)
        g_aEject = ejectkey::State{};  // (the right A's alike)
        g_aPressNow = false;
    }
    g_stickTurn = 0.0f;
}

// The mod holds that mouse button down: sent down (g_mouseDown), a mapping pressing it (a trigger's, a film round's: FireAlone; the zoom's), the grenade
// launcher's shot; the right also while weapon.txt "zoom 1" or the launcher's zoom test holds it.
bool ModHolds(bool left) {
    if (g_mouseDown[left ? 0 : 1])
        return true;
    for (const Mapping& m : g_buttons)
        if (m.down && m.output == (left ? Output::LeftMouse : Output::RightMouse))
            return true;
    if (left)
        return g_m320Shot == M320Shot::kFiring;
    return g_holdZoom.load(std::memory_order_relaxed) || skin::LauncherZoomWanted();
}

// A lone release of each mouse button owed to the game (inputrules.h's StepRelease): at every new soldier (god::SoldierSerial), whenever bf3 comes back
// to the front, and after a release of the mod's own that Windows refused; sent once bf3 is in front with the mod's own button up and no mouse button
// held by anyone else, and again 0.25, 0.5, 1, 2 and 4 s after it while that holds; never the game brought to the front for it. Sync's first step each
// frame, and LetGo's while Sync doesn't run. Its first and its last said, at most one line a second (bf3 going in and out of the front could repeat
// them), the rest counted into the next; the sends between not said. One Windows refused is tried again a second later.
inputrules::ReleaseState g_release;
ULONGLONG g_releaseSaidAt = 0;
int g_releaseUnsaid = 0;
int g_releaseSends[2] = {};          // each button's sends since its first
ULONGLONG g_refusedAgainAt[2] = {};  // a lone release Windows refused: tried again from then
void KeepButtonsUp() {
    const ULONGLONG now = GetTickCount64();
    inputrules::ReleaseIn in;
    in.nowMs = now;
    in.soldier = god::SoldierSerial();
    in.front = GameHasFocus();
    in.modHolds[inputrules::kLeft] = ModHolds(true);
    in.modHolds[inputrules::kRight] = ModHolds(false);
    // (A button Windows has down from a press of the mod's whose release it refused is the mod's own, not a real one held: its release goes all the same.)
    const bool down[2] = {(GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0, (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0};
    for (int b = 0; b < 2; ++b) {
        in.refused[b] = g_upRefused[b] && now >= g_refusedAgainAt[b];
        in.otherHeld = in.otherHeld || (down[b] && !in.modHolds[b] && !g_upRefused[b]);
    }
    const inputrules::ReleaseOut out = inputrules::StepRelease(g_release, in);
    // (This frame's sends by what they say: [0] a first, [1] the last of the sends after it, [2] one Windows refused; each a line naming its buttons.)
    bool kind[3][2] = {};
    for (int b = 0; b < 2; ++b) {
        if (!out.send[b])
            continue;
        const bool went = SendLoneRelease(b == inputrules::kLeft);
        g_upRefused[b] = !went;
        if (!went)
            g_refusedAgainAt[b] = now + 1000;
        g_releaseSends[b] = out.again[b] ? g_releaseSends[b] + 1 : 1;
        if (!went)
            kind[2][b] = true;
        else if (!out.again[b])
            kind[0][b] = true;
        else if (out.last[b])
            kind[1][b] = true;  // (the sends between the first and the last: not said)
    }
    for (int k = 0; k < 3; ++k) {
        if (!kind[k][0] && !kind[k][1])
            continue;
        if (g_releaseSaidAt && now - g_releaseSaidAt < 1000) {
            ++g_releaseUnsaid;
            continue;
        }
        const int b = kind[k][0] ? inputrules::kLeft : inputrules::kRight;
        const char* buttons = kind[k][0] && kind[k][1] ? "the fire and the right buttons" : kind[k][0] ? "the fire button" : "the right button";
        const char* why = out.why[b] == inputrules::Why::kSoldier   ? "a new soldier"
                          : out.why[b] == inputrules::Why::kRefused ? "the mod's own release refused by Windows"
                                                                     : "bf3 back in front";
        char more[64] = "";
        if (g_releaseUnsaid > 0)
            snprintf(more, sizeof(more), "; %d more since the last said", g_releaseUnsaid);
        g_releaseSaidAt = now;
        g_releaseUnsaid = 0;
        if (k == 0)
            Log("Input: a lone release of %s sent to the game (%s; the mod's own up), and again 0.25 to 4 s after it while that holds%s", buttons, why, more);
        else if (k == 1)
            Log("Input: the lone releases of %s done: %d sent in %.1f s (%s)%s", buttons, g_releaseSends[b],
                static_cast<double>(now - g_release.firstAt[b]) / 1000.0, why, more);
        else
            Log("Input: a lone release of %s refused by Windows (SendInput took nothing; %s): tried again in a second%s", buttons, why, more);
    }
}

// The gun doesn't fire with its magazine out, nor its last round: run dry, the game would reload
// by itself. (Guns loaded a round at a time, like the SMAW, aren't stopped.) Says why, or null.
const char* FireBlocked() {
    // The launcher loaded by hand (rocket.cpp): no rocket in it. The game's count never runs out, so it wouldn't stop it.
    if (hands::LauncherEmpty())
        return "the launcher is empty";
    // The Stinger reloaded by hand (flap.cpp): no missile ready until its aerial's been lifted.
    if (hands::StingerEmpty())
        return "the Stinger: lift its aerial";
    // The AT4 fired: a spent tube, to be thrown away (its hidden round keeps the game's count above none, so the game wouldn't stop it).
    if (hands::At4Spent())
        return "the AT4 is spent: let go of it to throw it away";
    // A tube shotgun with its shells by hand (shellload.h): its bolt handle held back (out of battery), or nothing to fire (no live shell chambered, or
    // its bolt held open). The game's count keeps its hidden round, which must never fire.
    if (hands::TubeBoltHeld())
        return "the shotgun's bolt handle is held back";
    // A pump action (the 870): its fore-end off home, or the hull it fired still chambered.
    if (hands::TubeOutOfBattery())
        return "the shotgun's fore-end is off home";
    if (hands::TubeNeedsPump())
        return "the shotgun's fired hull is still chambered: draw the fore-end back and push it home";
    if (hands::TubeDry())
        return "the shotgun has nothing to fire: a shell in, and the bolt home";
    // A gun with no magazine button: as the rifle, with its own empty chamber.
    if (skin::HeldByHand()) {
        if (skin::MagazineOut())
            return "the magazine is out";
        if (hands::HeldChamberEmpty())
            return "the chamber is empty: pull the lever";
        int loaded = 0, spare = 0;
        if (ammo::Get(loaded, spare) && loaded <= 1)
            return "the magazine is empty";
        return nullptr;
    }
    if (!skin::RifleInHand())
        return nullptr;
    if (skin::MagazineOut())
        return "the magazine is out";
    if (reload::BoltBack())  // charge it first
        return "the bolt is locked back";
    int loaded = 0, spare = 0;
    if (ammo::MagazineSize() >= 5 && ammo::Get(loaded, spare) && loaded <= 1)
        return "the magazine is empty";
    return nullptr;
}
bool g_fireToldWhy = false;  // logged once a pull
// The train pistol's slide held back by the left hand (hands::PistolSlideHeld, build\pistol.txt "slide 1"): the pistol
// is out of battery, so a pull then does nothing, and one held on as the slide's let go still doesn't fire until it's
// let go (below 0.4) and pulled again (a real pistol's trigger has to reset). Its magazine out of the grip in the
// rehearsal (hands::PistolMagazineOut, "mag 1" with "rounds 0": the rounds don't change) holds it off the same way; with
// its rounds by hand an empty chamber does (hands::PistolDry: that pull sends the slide home off its stop, or does
// nothing; the game's count still has its hidden round, which must never fire). Only ever set with the train pistol in
// hand.
bool g_fireHeldOff = false;
// This pull of the trigger went to the game as its fire button (a shot, unless the game refused it), till the trigger's let go: a pump action's pull
// that fired is held off without a word once the count sees the hull it left (every shot of the 870 said two "didn't fire" lines before, and the
// runbook's check of a fresh pull refused read nothing).
bool g_pullSent = false;
// Free hands: whose trigger fired the rifle last frame (hands::FireHand: 0 left, 1 right, -1 none), so a change holds it off the same
// way until the new trigger's let go; and the pull with no hand on the pistol grip, said once.
int g_fireHandWas = 1;
bool g_noFireHandTold = false;

// The game's fire button (g_fire's mapping, m): rightDown as that mapping's own read of the right trigger has it (its hysteresis), leftPull and
// rightPull how far each trigger is pulled (0-1); whether the button's to be down. Sync's buttons give it the controllers' triggers; FireAlone a
// film round's, with nobody in the headset.
bool FireButton(const Mapping& m, bool rightDown, float leftPull, float rightPull) {
    if (g_m320Shot != M320Shot::kIdle) {
        // A grenade on its way (UpdateM320Shot): the game's fire button is the launcher's for that moment, the right trigger waits (its pull fires the rifle as soon as
        // the rifle's back).
        return g_m320Shot == M320Shot::kFiring;
    }
    bool down = rightDown;
    // Free hands (hands::FireHand, a frame old as every hands:: flag here): the trigger of the hand on the rifle's pistol grip
    // fires it, the left's with the same hysteresis and still the game's left mouse button; with no hand on the pistol grip
    // (the rifle on the ground, flying into a hand, held by its handguard alone) no trigger does. A trigger held as its hand
    // becomes the one that fires waits to be let go, as below. Dormant it's the right: all of this then does nothing.
    const int fireHand = hands::FireHand();
    if (fireHand == 0)
        down = knifeprompt::TriggerDown(leftPull, m.down, g_fireTapAlone);  // (0.6 to press, 0.4 to let go; a knife's tap alone never lowers it)
    const float pull = fireHand == 0 ? leftPull : rightPull;
    if (fireHand < 0 && down) {
        if (!g_noFireHandTold)
            Log("Input: no hand on the rifle's pistol grip: the trigger doesn't fire");
        g_noFireHandTold = true;
        down = false;
    } else if (pull < 0.4f) {
        g_noFireHandTold = false;
    }
    if (fireHand != g_fireHandWas) {
        if (pull >= 0.4f)
            g_fireHeldOff = true;
        g_fireHandWas = fireHand;
        if (fireHand < 0)
            Log("Input: no trigger fires the rifle now: no hand on its pistol grip");
        else if (hands::KnifeHand() >= 0)
            Log("Input: the %s trigger attacks with the knife now (the knife in the %s hand)", fireHand == 0 ? "left" : "right",
                hands::KnifeHand() == 0 ? "left" : "right");
        else
            Log("Input: the %s trigger fires the rifle now", fireHand == 0 ? "left" : "right");
    }
    // Held off until the trigger's really let go, by its raw pull: while it's held off the button isn't down,
    // so down is the press past 0.6, and a trigger resting near 0.6 would end it with a dip and fire as it
    // came back over (the shot right after a rack).
    if (pull < 0.4f)
        g_fireHeldOff = false, g_pullSent = false;
    if (down && !g_fireHeldOff && (grenades::TriggerTaken(fireHand) || grenades::ThrowUnderway())) {
        // Grenades by hand (grenades.cpp, a frame old): that hand's trigger is at the grenade's ring (near it with the pin in, or hooking it), or the
        // game's own throw is under way with its grenade selected for it: held off until the trigger's let go, as the pistol's slide.
        g_fireHeldOff = true;
        Log("Input: the trigger didn't fire: %s", grenades::ThrowUnderway() ? "the game's grenade throw is under way" : "it's at the grenade's ring (the pin)");
    } else if (down && !g_fireHeldOff && hands::PistolSlideHeld()) {
        g_fireHeldOff = true;
        Log("Input: the trigger didn't fire: the pistol's slide is held back by the left hand");
    } else if (down && !g_fireHeldOff && hands::PistolMagazineOut()) {
        g_fireHeldOff = true;
        Log("Input: the trigger didn't fire: the pistol's magazine is out (pistol.txt mag 1: a rehearsal, no "
            "rounds change)");
    } else if (down && !g_fireHeldOff && hands::PistolDry()) {
        g_fireHeldOff = true;
        hands::PistolDryPull();
        Log("Input: the trigger didn't fire: nothing in the pistol's chamber (its rounds by hand)");
    } else if (down && !g_fireHeldOff && hands::TubeInHand() && ammo::TubeHiddenOut() && ammo::TubeCount() <= 1 && !hands::TubeDry()) {
        // The shotgun's last shell with its hidden round out of the game's count (its own reload asked for with X): fired so, the game's count hit 0
        // and it began its own reload before the mod's next look. The pull ends the asking and the shot waits, a frame or two, until that round is
        // back in (not held off: it fires as soon as it is, the trigger still pulled).
        static ULONGLONG s_saidAt = 0;
        ammo::TubeEndAsk();
        if (const ULONGLONG at = GetTickCount64(); at - s_saidAt > 1000) {
            s_saidAt = at;
            Log("Input: the trigger waits a frame: the shotgun's last shell with its hidden round out (the game's own reload asked for)");
        }
        down = false;
    } else if (down && !g_fireHeldOff && hands::TubeBoltHeld()) {
        // (Held off until the trigger's let go, as the pistol's slide: a trigger held as the handle's let go doesn't fire.)
        g_fireHeldOff = true;
        Log("Input: the trigger didn't fire: the shotgun's bolt handle is held back");
    } else if (down && !g_fireHeldOff && hands::TubeOutOfBattery()) {
        // A pump action's fore-end off home (pump.h): out of battery, as the handle's (held off till the trigger's let go).
        g_fireHeldOff = true;
        Log("Input: the trigger didn't fire: the shotgun's fore-end is off home (push it home first)");
    } else if (down && !g_fireHeldOff && hands::TubeNeedsPump()) {
        // The hull it fired still chambered: no shot till the fore-end has been drawn back and pushed home (held off till the trigger's let go: a
        // trigger held through the stroke doesn't fire the next shell by itself). The pull that fired it, still held as the count sees the hull: held
        // off without a word; a fresh pull is refused aloud.
        g_fireHeldOff = true;
        if (!g_pullSent) {
            hands::TubeDryPull();
            Log("Input: the trigger didn't fire: the shotgun's fired hull is still chambered (draw the fore-end back and push it home)");
        }
    } else if (const pump::Gun* pumpGun = skin::HeldPumpGun();
               down && !g_fireHeldOff && pumpGun && hands::TubeInHand() && ammo::TubePump() && !hands::TubeDry() &&
               ammo::TubeSinceShot() < static_cast<unsigned long long>(pumpGun->gamePump * 1000.0f)) {
        // A pump action worked by hand faster than the game's own pump after the shot (its data's BoltActionTime): the game fires nothing till that's
        // over, and a press it doesn't take is a shot lost. The shot waits for it (not held off: it goes as soon as it may, the trigger still pulled).
        static ULONGLONG s_saidAt = 0;
        if (const ULONGLONG at = GetTickCount64(); at - s_saidAt > 1000) {
            s_saidAt = at;
            Log("Input: the trigger waits: the game's own pump after the shotgun's last shot isn't over (%.2f s)", static_cast<double>(pumpGun->gamePump));
        }
        down = false;
    } else if (down && !g_fireHeldOff && hands::TubeDry()) {
        // (The pump's pull that fired, still held: the frame after its shot the count's TubeDry is that frame's while the hands' TubeNeedsPump is a frame
        // old, so that frame comes here. Held off without a word, as the hull's branch above holds it: inputrules::TubeDrySaid. The M1014's as before.)
        g_fireHeldOff = true;
        if (inputrules::TubeDrySaid(g_pullSent, ammo::TubePump())) {
            hands::TubeDryPull();
            Log("Input: the trigger didn't fire: nothing to fire in the shotgun (its shells by hand)");
        }
    } else if (down && !g_fireHeldOff && hands::LauncherEmpty()) {
        // Held off until it's let go: held through the reload, the new rocket left as it locked, with no new pull.
        g_fireHeldOff = true;
    } else if (down && !g_fireHeldOff && hands::At4Spent()) {
        // (The spent AT4 alike: a trigger still held from its shot, or pulled again, sends nothing till it's let go and pulled again.)
        g_fireHeldOff = true;
        Log("Input: the trigger didn't fire: the AT4 is spent (let go of it to throw it away)");
    }
    if (g_fireHeldOff)
        down = false;
    const char* why = down ? FireBlocked() : nullptr;
    if (why && !g_fireToldWhy) {
        int loaded = 0, spare = 0;
        ammo::Get(loaded, spare);
        Log("Input: the trigger didn't fire: %s (%d rounds loaded, %d spare)", why, loaded, spare);
    }
    g_fireToldWhy = why != nullptr;
    if (why)
        down = false;
    if (down)
        g_pullSent = true;
    return down;
}

XrVector2f Stick(XrSession session, XrAction action) {
    XrActionStateGetInfo get{XR_TYPE_ACTION_STATE_GET_INFO};
    get.action = action;
    XrActionStateVector2f state{XR_TYPE_ACTION_STATE_VECTOR2F};
    if (XR_FAILED(xrGetActionStateVector2f(session, &get, &state)) || !state.isActive)
        return {0.0f, 0.0f};
    return state.currentState;
}

// The left stick's walk for a frame. The game walks along its own facing, which follows the gun, so the stick is turned by the head's angle from it
// (mx, my: the stick so turned); past its dead zone it's the pad stick's walk (x, y). The player's own stick wins; left alone, it may walk the soldier
// under the head (headmove.h), which is told whether it moved. Sync's, with the game's window in front or behind another (the game reading its pad
// in the background: pad::GlobalInputOn). In a climb on the stick (the game reads its Throttle: QteStep's g_climbNow) its own forward goes in
// unturned, whatever way the head looks, and the head walks nothing (inputrules::GameMove: in play bit for bit the code it replaced; mo, for the
// climb's lines).
struct Walk {
    float mx = 0.0f, my = 0.0f, x = 0.0f, y = 0.0f;
    inputrules::MoveOut mo;
};
Walk WalkStick(XrSession session) {
    XrVector2f move = Stick(session, g_move);
    if (mountseat::Quiet(mountgun::kWalk))
        move = {0.0f, 0.0f};  // (in a gun's seat the left stick and W/A/S/D are the seat's throttle and yaw: nothing, and nothing walked under the head)
    Walk w;
    w.mo = inputrules::GameMove(move.x, move.y, g_moveTurn, g_climbNow);
    w.mx = w.mo.x;
    w.my = w.mo.y;
    headmove::NoteStick(w.mo.stickBusy);
    w.x = w.mo.gameX;
    w.y = w.mo.gameY;
    if (float followX = 0.0f, followY = 0.0f; w.mo.followMay && headmove::FollowStick(followX, followY) && !mountseat::Quiet(mountgun::kWalk))
        w.x = followX, w.y = followY;
    return w;
}

// The stick walking with another window in front, said as it begins and ends.
void SayWalkBehind(bool behind) {
    static bool s_behind = false;
    static int s_said = 0;
    if (behind == s_behind)
        return;
    s_behind = behind;
    if (s_said >= 40)
        return;
    if (++s_said == 40)
        Log("Input: more of the stick's walking behind another window isn't logged");
    else if (behind)
        Log("Input: another window is in front: the left stick walks on through the game's pad (it reads it in the background); the buttons wait for "
            "the game's window");
    else
        Log("Input: the game's window is in front again: every button goes to it");
}

// The buzz (Buzz). One pulse as it's sent: amplitude 0-1, seconds, hertz (0 the runtime's own).
struct Pulse {
    float amplitude = 0.0f, seconds = 0.0f, hertz = 0.0f;
};
constexpr float kBuzzLongest = 1.0f;     // seconds: a number gone wrong never leaves a hand buzzing
constexpr float kBuzzHighest = 1000.0f;  // hertz
// The call's cost (up to 30 a second in automatic fire, on two hands), timed on the render thread for its first kBuzzTimed calls: their
// median over kBuzzSlowMs, or a later call over kBuzzHitchMs kBuzzHitches times, and the pulses go out from a worker from then on.
constexpr int kBuzzTimed = 8, kBuzzHitches = 3;
constexpr double kBuzzSlowMs = 0.1, kBuzzHitchMs = 1.0;
double g_buzzTimes[kBuzzTimed] = {};
int g_buzzTimedCount = 0, g_buzzHitchCount = 0;
bool g_buzzFromWorker = false, g_buzzWorkerFailed = false;
// The worker's mailbox: the latest pulse asked for each hand (a new one replaces one not yet sent, as the runtime's own rule does one
// still going) and the event that wakes it; and the results already said (each kind once). All under the one lock.
SRWLOCK g_buzzLock = SRWLOCK_INIT;
Pulse g_buzzNext[2];
bool g_buzzWaiting[2] = {};
HANDLE g_buzzWake = nullptr;
constexpr int kBuzzSaidMost = 8;
XrResult g_buzzSaid[kBuzzSaidMost] = {};
int g_buzzSaidCount = 0;
// Each hand's pulses asked for (Buzz) and sent on (to the runtime, or to the worker's mailbox), said once a second while any were asked (BuzzCount):
// with nobody in the headset none goes out, and the count shows what a gun asks for all the same. Why the last one asked wasn't sent (-1 all were):
// 0 the controllers not ready, 1 the session not focused, 2 that hand's profile without the haptics, 3 the haptics' actions not made.
std::atomic<unsigned> g_buzzAsked[2] = {}, g_buzzSent[2] = {};
std::atomic<int> g_buzzWhyNot{-1};
std::atomic<ULONGLONG> g_buzzCountFrom{0};

void BuzzCount() {
    const ULONGLONG now = GetTickCount64();
    ULONGLONG from = g_buzzCountFrom.load(std::memory_order_relaxed);
    if (!from) {
        g_buzzCountFrom.compare_exchange_strong(from, now);
        return;
    }
    if (now - from < 1000 || !g_buzzCountFrom.compare_exchange_strong(from, now))
        return;
    unsigned asked[2], sent[2];
    for (int side = 0; side < 2; ++side) {
        asked[side] = g_buzzAsked[side].exchange(0, std::memory_order_relaxed);
        sent[side] = g_buzzSent[side].exchange(0, std::memory_order_relaxed);
    }
    const int why = g_buzzWhyNot.exchange(-1, std::memory_order_relaxed);
    if (asked[0] + asked[1] == 0)
        return;
    static const char* const kWhyNot[] = {"the controllers not ready", "the session not focused: nobody in the headset", "that hand's profile without the haptics",
                                          "the haptics' actions not made"};
    Log("Controllers: buzz pulses in the last %.1f s: the left %u asked for, %u sent; the right %u asked for, %u sent%s%s%s", (now - from) / 1000.0, asked[0], sent[0],
        asked[1], sent[1], why >= 0 && why < 4 ? " (not sent: " : "", why >= 0 && why < 4 ? kWhyNot[why] : "", why >= 0 && why < 4 ? ")" : "");
}

// One pulse into that hand's controller (the render thread's Buzz, or the worker): every kind of result but plain success said the first time.
XrResult SendBuzz(int side, const Pulse& p) {
    XrHapticActionInfo info{XR_TYPE_HAPTIC_ACTION_INFO};
    info.action = side ? g_hapticRight : g_hapticLeft;
    info.subactionPath = XR_NULL_PATH;
    XrHapticVibration vibration{XR_TYPE_HAPTIC_VIBRATION};
    vibration.duration = static_cast<XrDuration>(std::llround(static_cast<double>(p.seconds) * 1e9));  // nanoseconds
    vibration.frequency = p.hertz > 0.0f ? p.hertz : XR_FREQUENCY_UNSPECIFIED;
    vibration.amplitude = p.amplitude;
    const XrResult result = xrApplyHapticFeedback(g_session, &info, reinterpret_cast<const XrHapticBaseHeader*>(&vibration));
    if (result != XR_SUCCESS) {
        bool say = true;
        AcquireSRWLockExclusive(&g_buzzLock);
        for (int i = 0; i < g_buzzSaidCount; ++i)
            if (g_buzzSaid[i] == result)
                say = false;
        if (say && g_buzzSaidCount < kBuzzSaidMost)
            g_buzzSaid[g_buzzSaidCount++] = result;
        else
            say = false;
        ReleaseSRWLockExclusive(&g_buzzLock);
        if (say) {
            char name[XR_MAX_RESULT_STRING_SIZE] = "?";
            xrResultToString(g_instance, result, name);
            Log("Controllers: a buzz in the %s hand gave %s (said once)", side ? "right" : "left", name);
        }
    }
    return result;
}

DWORD WINAPI BuzzThread(LPVOID) {
    for (;;) {
        WaitForSingleObject(g_buzzWake, INFINITE);
        for (int side = 0; side < 2; ++side) {
            AcquireSRWLockExclusive(&g_buzzLock);
            const bool waiting = g_buzzWaiting[side];
            const Pulse p = g_buzzNext[side];
            g_buzzWaiting[side] = false;
            ReleaseSRWLockExclusive(&g_buzzLock);
            if (waiting)
                SendBuzz(side, p);
        }
    }
}

// The pulses moved to the worker (the call found slow; why: how it was found so). Once a run; if the thread can't be started they stay.
void BuzzFromWorker(double ms, const char* why) {
    if (g_buzzFromWorker || g_buzzWorkerFailed)
        return;
    g_buzzWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HANDLE thread = g_buzzWake ? CreateThread(nullptr, 0, BuzzThread, nullptr, 0, nullptr) : nullptr;
    if (!thread) {
        if (g_buzzWake)
            CloseHandle(g_buzzWake);
        g_buzzWake = nullptr;
        g_buzzWorkerFailed = true;
        Log("Controllers: a buzz takes %.3f ms to send (%s), and no thread could be started for them: sent as they're asked for", ms, why);
        return;
    }
    SetThreadPriority(thread, THREAD_PRIORITY_ABOVE_NORMAL);  // (a pulse a time slice late would trail the kick it goes with)
    CloseHandle(thread);
    g_buzzFromWorker = true;
    Log("Controllers: a buzz takes %.3f ms to send (%s): sent from a thread of their own from now on", ms, why);
}

// A hand's profile in use (Sync, as it changes): whether its buzz can work, said with what the runtime bound it to (a binding set by hand
// in SteamVR may leave it out; that's no fault of the game's).
void NoteBuzzProfile(int side, XrPath profile) {
    g_buzzBound[side] = BuzzTaken(profile);
    const XrAction action = side ? g_hapticRight : g_hapticLeft;
    if (profile == XR_NULL_PATH || action == XR_NULL_HANDLE)
        return;
    const char* hand = side ? "right" : "left";
    if (!g_buzzBound[side]) {
        Log("Controllers: no buzz in the %s hand: its profile's bindings didn't take the haptics", hand);
        return;
    }
    XrBoundSourcesForActionEnumerateInfo bound{XR_TYPE_BOUND_SOURCES_FOR_ACTION_ENUMERATE_INFO};
    bound.action = action;
    XrPath sources[8] = {};
    uint32_t count = 0;
    const XrResult result = xrEnumerateBoundSourcesForAction(g_session, &bound, 8, &count, sources);
    if (XR_FAILED(result)) {
        char name[XR_MAX_RESULT_STRING_SIZE] = "?";
        xrResultToString(g_instance, result, name);
        Log("Controllers: the %s hand's buzz: what it's bound to couldn't be read (%s)", hand, name);
    } else if (count == 0) {
        Log("Controllers: the %s hand's buzz is bound to nothing (a binding set in SteamVR without it?)", hand);
        static bool s_said = false;  // (the launch report says it once: the fix is the same for both hands)
        if (!s_said) {
            s_said = true;
            if (launchreport::IsVdxr())
                launchreport::Line("the controllers won't vibrate (no buzz on a shot, at a holster or a reload): Virtual Desktop's runtime (VDXR) "
                                   "gave the vibration no controller. Send this log; Start BF3 VR.bat (SteamVR) is the way meanwhile");
            else
                launchreport::Line("the controllers won't vibrate (no buzz on a shot, at a holster or a reload): SteamVR's controller binding for this "
                                   "game has no vibration in it, often one saved for another mod of this game. In SteamVR's settings, Controllers, "
                                   "Manage Controller Bindings: pick this game and choose its default binding (this mod's own), then start the game again");
        }
    } else {
        char name[XR_MAX_PATH_LENGTH] = "?";
        uint32_t length = 0;
        xrPathToString(g_instance, sources[0], sizeof(name), &length, name);
        Log("Controllers: the %s hand's buzz is bound to %s%s", hand, name, count > 1 ? " and more" : "");
    }
}

// The left hand's profile in use (Sync, as it changes): on the Frame, with the D-pad's right taken, what the runtime bound it to (a binding
// set by hand in SteamVR may leave it out).
void NoteEjectProfile(XrPath profile) {
    static const XrPath frame = Path("/interaction_profiles/valve/frame_controller");
    if (profile == XR_NULL_PATH || profile != frame || !g_ejectBound || g_ejectLeft == XR_NULL_HANDLE)
        return;
    XrBoundSourcesForActionEnumerateInfo bound{XR_TYPE_BOUND_SOURCES_FOR_ACTION_ENUMERATE_INFO};
    bound.action = g_ejectLeft;
    XrPath sources[8] = {};
    uint32_t count = 0;
    const XrResult result = xrEnumerateBoundSourcesForAction(g_session, &bound, 8, &count, sources);
    if (XR_FAILED(result)) {
        char name[XR_MAX_RESULT_STRING_SIZE] = "?";
        xrResultToString(g_instance, result, name);
        Log("Controllers: the D-pad's right: what it's bound to couldn't be read (%s)", name);
    } else if (count == 0) {
        Log("Controllers: the D-pad's right is bound to nothing (a binding set in SteamVR without it?): X alone ejects");
    } else {
        char name[XR_MAX_PATH_LENGTH] = "?";
        uint32_t length = 0;
        xrPathToString(g_instance, sources[0], sizeof(name), &length, name);
        Log("Controllers: the D-pad's right is bound to %s%s", name, count > 1 ? " and more" : "");
    }
}

// ---- The reach test's lines (tracking.h): "Tracking:", each controller's state as the runtime gives it, its changes and its grip's squeezes, a place
// said from the neck point in the body's axes (pouch::BodyFrame, as of the last frame's hands). Sync's own. ----
constexpr const char* kTrackHand[2] = {"left", "right"};

const char* StateWord(tracking::State s) {
    return s == tracking::State::kSeen      ? "seen"
           : s == tracking::State::kGuessed ? "not seen (the runtime guesses its place)"
           : s == tracking::State::kNone    ? "gives no place"
                                            : "not watched (the headset off or out of focus)";
}

// A place in the room as the lines say it: "9 cm right, 2 cm up, 11 cm behind the neck point (at the back of the neck)"; "(the body not placed yet)"
// before the pouch has placed it. False when a number isn't finite: the line isn't said.
bool PlaceText(char* out, size_t size, const float* room) {
    if (!tracking::Finite3(room))
        return false;
    float neck[3] = {}, yaw = 0.0f;
    if (!pouch::BodyFrame(neck, yaw) || !tracking::Finite3(neck) || !std::isfinite(yaw)) {
        snprintf(out, size, "(the body not placed yet)");
        return true;
    }
    float p[3];
    tracking::FromNeck(room, neck, yaw, p);
    if (!tracking::Finite3(p))
        return false;
    snprintf(out, size, "%.0f cm %s, %.0f cm %s, %.0f cm %s the neck point (%s)", std::fabs(p[0]) * 100.0f, p[0] < 0.0f ? "left" : "right",
             std::fabs(p[1]) * 100.0f, p[1] < 0.0f ? "down" : "up", std::fabs(p[2]) * 100.0f, p[2] < 0.0f ? "behind" : "in front of", tracking::Word(p));
    return true;
}

// Its speed when it was last seen: "moving 0.62 m/s (0.10 right, 0.30 up, 0.53 back)", from its own sensors or by its last two places (said so);
// "at a speed not known". False when a number isn't finite.
bool SpeedText(char* out, size_t size, const tracking::Record& r) {
    if (!r.speedKnown) {
        snprintf(out, size, "at a speed not known");
        return true;
    }
    const float* v = r.seenSpeed;
    const float speed = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (!tracking::Finite3(v) || !std::isfinite(speed))
        return false;
    const char* by = r.speedSensed ? "" : ", by its last two places";
    float neck[3] = {}, yaw = 0.0f;
    if (!pouch::BodyFrame(neck, yaw) || !std::isfinite(yaw)) {
        snprintf(out, size, "moving %.2f m/s%s", speed, by);
        return true;
    }
    float b[3];
    tracking::InBody(v, yaw, b);
    snprintf(out, size, "moving %.2f m/s (%.2f %s, %.2f %s, %.2f %s%s)", speed, std::fabs(b[0]), b[0] < 0.0f ? "left" : "right", std::fabs(b[1]),
             b[1] < 0.0f ? "down" : "up", std::fabs(b[2]), b[2] < 0.0f ? "back" : "forward", by);
    return true;
}

// Lines 2-5 and 7 of one controller this frame (tracking::Step's out).
void SayTracking(int side, const tracking::Out& o) {
    const tracking::Record& r = g_track[side];
    const char* hand = kTrackHand[side];
    char at[192], speed[128];
    switch (o.change) {
    case tracking::Change::kLost:
        if (PlaceText(at, sizeof(at), r.seenAt) && SpeedText(speed, sizeof(speed), r))
            Log("Tracking: the %s controller not seen now (%s): last seen %s, %s", hand, o.guessed ? "the runtime guesses its place" : "the runtime gives no place",
                at, speed);
        break;
    case tracking::Change::kGuessStopped:
        if (!std::isfinite(o.after) || !std::isfinite(o.guessOff))
            break;
        if (r.haveSeen) {
            if (PlaceText(at, sizeof(at), r.seenAt))
                Log("Tracking: the %s controller gives no place now (its guess stopped after %.2f s): last seen %s; its last guess %.0f cm from there", hand,
                    o.after, at, o.guessOff * 100.0f);
        } else if (PlaceText(at, sizeof(at), r.guessAt)) {
            Log("Tracking: the %s controller gives no place now (its guess stopped after %.2f s): not seen since it was watched again; its last guess at %s", hand,
                o.after, at);
        }
        break;
    case tracking::Change::kGuessedAgain:
        if (std::isfinite(o.after) && PlaceText(at, sizeof(at), r.guessAt))
            Log("Tracking: the %s controller's place guessed again after %.2f s with none, at %s", hand, o.after, at);
        break;
    case tracking::Change::kSeenAgain:
        if (!std::isfinite(o.after) || !std::isfinite(o.guessOff) || !PlaceText(at, sizeof(at), r.seenAt))
            break;
        if (o.guessBefore)
            Log("Tracking: the %s controller seen again after %.2f s, at %s; the runtime's guess there was %.0f cm off", hand, o.after, at, o.guessOff * 100.0f);
        else
            Log("Tracking: the %s controller seen again after %.2f s, at %s; no guess just before", hand, o.after, at);
        break;
    default:
        break;
    }
    if (o.summary && std::isfinite(o.summarySpan) && PlaceText(at, sizeof(at), o.summaryAt))
        Log("Tracking: the %s controller changed %d times more in %.1f s without a line, about %s; now %s", hand, o.summaryCount, o.summarySpan, at,
            o.summaryUnwatched ? StateWord(tracking::State::kNotWatched) : StateWord(r.state));
}

// Both controllers' records this frame (watched: the controllers read; not: no controllers, the headset off or out of focus, no line but a count
// owed): the raw flags and places of this frame's locate, before SteadyHand holds a hand lost for a moment. Line 1 once for both.
void NoteTracking(double t, bool watched) {
    tracking::Out out[2];
    for (int i = 0; i < 2; ++i) {
        tracking::Frame f;
        f.t = t;
        f.watched = watched;
        if (watched) {
            const XrSpaceLocationFlags flags = g_handFlags[i];
            f.positionValid = (flags & XR_SPACE_LOCATION_POSITION_VALID_BIT) != 0;
            f.positionTracked = (flags & XR_SPACE_LOCATION_POSITION_TRACKED_BIT) != 0;
            f.orientationValid = (flags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT) != 0;
            f.place[0] = g_handRaw[i].x, f.place[1] = g_handRaw[i].y, f.place[2] = g_handRaw[i].z;
            f.sensed = g_handLinearValid[i];
            f.speed[0] = g_handLinear[i].x, f.speed[1] = g_handLinear[i].y, f.speed[2] = g_handLinear[i].z;
        }
        out[i] = tracking::Step(g_track[i], f);
    }
    // (Line 1 at most once in 2 s: a session going in and out of focus every frame would fill the log. The rest counted into the next.)
    static double s_watchSaidAt = -1e30;
    static int s_watchUnsaid = 0;
    if (out[0].watchedNow || out[1].watchedNow) {
        if (t - s_watchSaidAt >= 2.0 || t < s_watchSaidAt) {
            char more[64] = "";
            if (s_watchUnsaid > 0)
                snprintf(more, sizeof(more), " (%d more times since the last said)", s_watchUnsaid);
            Log("Tracking: watching the controllers%s: the left %s, the right %s%s", out[0].firstWatch || out[1].firstWatch ? "" : " again",
                StateWord(g_track[0].state), StateWord(g_track[1].state), more);
            s_watchSaidAt = t;
            s_watchUnsaid = 0;
        } else {
            ++s_watchUnsaid;
        }
    }
    for (int i = 0; i < 2; ++i)
        SayTracking(i, out[i]);
}

// A hand's grip this frame for the reach test (after its read, before the focus check): line 6 for a squeeze of a hand not seen, or seen within 0.55 m
// of the neck point (so a handguard's and a magazine well's squeezes don't fill the log); at most four a second a hand.
void NoteReachSqueeze(int side, double t) {
    float neck[3] = {}, yaw = 0.0f;
    const bool body = pouch::BodyFrame(neck, yaw);
    tracking::Record& r = g_track[side];
    const tracking::SqueezeOut s = tracking::Squeeze(r, t, g_squeezeRead[side], side == 1 ? g_rightSqueeze : g_leftSqueeze, body, neck);
    if (!s.say)
        return;
    const char* hand = kTrackHand[side];
    char more[64] = "";
    if (s.unsaidBefore > 0)
        snprintf(more, sizeof(more), " (%d more squeezes not said before it)", s.unsaidBefore);
    char at[192];
    if (r.state == tracking::State::kSeen) {
        if (PlaceText(at, sizeof(at), r.seenAt))
            Log("Tracking: the %s grip squeezed at %s: seen%s", hand, at, more);
        return;
    }
    const double since = t - (r.haveSeen ? r.seenTime : r.watchSince);
    if (!std::isfinite(since))
        return;
    char last[352] = "not since it was watched again";
    if (r.haveSeen) {
        char where[192], speed[128];
        if (!PlaceText(where, sizeof(where), r.seenAt) || !SpeedText(speed, sizeof(speed), r))
            return;
        snprintf(last, sizeof(last), "%s, %s", where, speed);
    }
    if (r.state == tracking::State::kGuessed) {
        if (PlaceText(at, sizeof(at), r.guessAt))
            Log("Tracking: the %s grip squeezed at %s: not seen for %.2f s, the runtime's guess; last seen %s%s", hand, at, since, last, more);
    } else {
        Log("Tracking: the %s grip squeezed: no place, not seen for %.2f s; last seen %s%s", hand, since, last, more);
    }
}

// The reach test's path of a hand: from a squeeze made within kPathNear of the neck point (or with the hand not seen) until the grip opens again,
// its place every kPathStep, said in one line when the grip opens (and every kPathMost samples of a long hold): where a reach went, not only where it
// squeezed (a hand on its way over a shoulder to the back of the neck meets the shoulder first). Only while no hand holds the gun, so holding the
// rifle by its pistol grip at the cheek never fills the log; at most two lines a second a hand.
struct ReachPath {
    bool on = false;
    double next = 0.0;     // the next sample's time (s)
    double from = 0.0;     // this line's first sample's
    int n = 0;
    short at[40][3] = {};  // cm right, up, forward of the neck point
    char state[40] = {};   // 's' seen, 'g' the runtime's guess, 'n' no place
    double said[2] = {-1e30, -1e30};
    int saidNext = 0;
    int unsaid = 0;
};
ReachPath g_reachPath[2];
constexpr float kPathNear = 0.5f;   // m from the neck point
constexpr double kPathStep = 0.05;  // s between two samples
constexpr int kPathMost = 40;       // samples a line (2 s)

void SayReachPath(int side, ReachPath& p, double t, bool open) {
    if (p.n == 0)
        return;
    const double last = p.said[p.saidNext];
    if (t >= last && t - last < 1.0) {  // (the third line within a second: counted into the next said)
        ++p.unsaid;
        p.n = 0;
        return;
    }
    char line[40 * 20 + 16];
    size_t used = 0;
    line[0] = '\0';
    for (int i = 0; i < p.n && used + 24 < sizeof(line); ++i) {
        const int wrote = p.state[i] == 'n' ? snprintf(line + used, sizeof(line) - used, " (none)")
                                            : snprintf(line + used, sizeof(line) - used, " (%d %d %d%s)", p.at[i][0], p.at[i][1], p.at[i][2],
                                                       p.state[i] == 'g' ? " g" : "");
        if (wrote < 0)
            break;
        used += static_cast<size_t>(wrote);
    }
    char more[64] = "";
    if (p.unsaid > 0)
        snprintf(more, sizeof(more), " (%d more not said before it)", p.unsaid);
    Log("Tracking: the %s hand's path while squeezed%s, every 0.05 s from %.2f s ago, in cm right, up and forward of the neck point (g: the runtime's "
        "guess):%s%s",
        kTrackHand[side], open ? "" : " (still squeezed)", t - p.from, line, more);
    p.said[p.saidNext] = t;
    p.saidNext = (p.saidNext + 1) % 2;
    p.unsaid = 0;
    p.n = 0;
}

void NoteReachPath(int side, double t) {
    ReachPath& p = g_reachPath[side];
    const tracking::Record& r = g_track[side];
    const float grip = side == 1 ? g_rightSqueeze : g_leftSqueeze;
    const bool read = g_squeezeRead[side] && std::isfinite(grip);
    const bool watched = r.state == tracking::State::kSeen || r.state == tracking::State::kGuessed || r.state == tracking::State::kNone;
    float neck[3] = {}, yaw = 0.0f;
    const bool body = pouch::BodyFrame(neck, yaw) && tracking::Finite3(neck) && std::isfinite(yaw);
    const float* at = r.state == tracking::State::kSeen ? r.seenAt : r.state == tracking::State::kGuessed ? r.guessAt : nullptr;
    float rel[3] = {};
    bool placed = false;
    if (body && at && tracking::Finite3(at)) {
        tracking::FromNeck(at, neck, yaw, rel);
        placed = tracking::Finite3(rel);
    }
    const bool close = placed && std::sqrt(rel[0] * rel[0] + rel[1] * rel[1] + rel[2] * rel[2]) <= kPathNear;  // ("near" is a Windows macro)
    if (!p.on) {
        if (!read || !watched || !body || !(grip > tracking::kSqueeze) || hands::HoldsGun() ||
            !(close || r.state == tracking::State::kNone))
            return;
        p.on = true;
        p.n = 0;
        p.next = t;
    }
    if (!read || !watched || !(grip >= tracking::kArm) || hands::HoldsGun()) {  // (the grip open again, the headset off, the gun taken)
        SayReachPath(side, p, t, true);
        p.on = false;
        return;
    }
    if (t < p.next)
        return;
    p.next = t - p.next < kPathStep ? p.next + kPathStep : t + kPathStep;  // (steady steps; after a stall, from now)
    if (p.n == 0)
        p.from = t;
    if (placed) {
        for (int k = 0; k < 3; ++k)
            p.at[p.n][k] = static_cast<short>(std::lround(std::clamp(rel[k] * 100.0f, -999.0f, 999.0f)));
        p.state[p.n] = r.state == tracking::State::kSeen ? 's' : 'g';
    } else {
        p.state[p.n] = 'n';
    }
    if (++p.n >= kPathMost)
        SayReachPath(side, p, t, false);  // (a long hold: said in pieces, followed on)
}

}

namespace input {

bool TapPromptKey(int action, const char* why) {
    // (The interact key's: the use button's own E (Y's: the player's key for use) held kUseTapMs through its mapping, the next Sync; not while it's down
    // already, the player's own press the game's then. A press prompt takes the press, as from Y.)
    constexpr ULONGLONG kUseTapMs = 200;
    if (!why || !*why)
        why = "the game's own use isn't as read";
    if (action == pickups::kUseInteract) {
        if (!GameHasFocus())
            return false;
        for (const Mapping& m : g_buttons)
            if (m.action == &g_use && m.down)
                return false;
        g_useTapUntil = GetTickCount64() + kUseTapMs;
        g_useTapByClick = false;
        Log("Input: E held %llu ms for the prompt on the interact key (a hand's use of it: %s)", static_cast<unsigned long long>(kUseTapMs), why);
        return true;
    }
    // (With no gun in either hand only: R with one is its reload. Held kPromptTapMs, as a slot's pick key: a tap of a frame or two through the game's
    // keyboard read didn't always take, and XButton lets go of any other R at once while nothing is in the hands.)
    constexpr ULONGLONG kPromptTapMs = 300;
    if (action != pickups::kUseReload || !GameHasFocus() || g_rDown || hands::HoldsGun())
        return false;
    PressR(true);
    g_rForPrompt = true;
    g_rUntil = GetTickCount64() + kPromptTapMs;  // (let go by XButton's own, at its end)
    Log("Input: R held %llu ms for the prompt on the reload key (a hand's use of it: %s)", static_cast<unsigned long long>(kPromptTapMs), why);
    return true;
}

bool TapInteract(const char* why, const char** whyNot, char* key, size_t keySize) {
    // (The player's own key for use, as Y presses it: the use button's mapping held inputrules::kUseTapMs at the next Sync, its press the game's to
    // read as any of Y's; inputrules::UseTapRefused's checks first.)
    const ULONGLONG now = GetTickCount64();
    const keybind::Out k = KeyNow(kScanE);
    char name[24] = "E";
    if (k.dik)
        keybind::KeyName(k.dik, name, sizeof(name));
    if (key && keySize)
        strncpy_s(key, keySize, name, _TRUNCATE);
    inputrules::UseTapIn in;
    in.front = GameHasFocus();
    in.seated = mountseat::Seated();
    in.haveKey = k.dik != 0;
    for (const Mapping& m : g_buttons)
        if (m.action == &g_use && m.down)
            in.useDown = true;
    in.nowMs = now;
    in.tapUntilMs = g_useTapUntil;
    const inputrules::UseTapNo no = inputrules::UseTapRefused(in);
    if (whyNot)
        *whyNot = inputrules::UseTapWord(no);
    if (no != inputrules::UseTapNo::kNone)
        return false;
    g_useTapUntil = now + inputrules::kUseTapMs;
    g_useTapByClick = true;
    Log("Input: the use key (%s) held %llu ms for %s", name, static_cast<unsigned long long>(inputrules::kUseTapMs), why && *why ? why : "a free hand's click");
    return true;
}

void SetProfileExtensions(unsigned enabled) {
    g_profileExtensions = enabled;
}

bool Init(XrInstance instance, XrSession session) {
    g_instance = instance;
    g_session = session;
    XrActionSetCreateInfo si{XR_TYPE_ACTION_SET_CREATE_INFO};
    strcpy_s(si.actionSetName, "gameplay");
    strcpy_s(si.localizedActionSetName, "Gameplay");
    if (!Check(xrCreateActionSet(instance, &si, &g_set), "xrCreateActionSet"))
        return false;

    g_handPaths[0] = Path("/user/hand/left");
    g_handPaths[1] = Path("/user/hand/right");
    XrActionCreateInfo hand{XR_TYPE_ACTION_CREATE_INFO};
    hand.actionType = XR_ACTION_TYPE_POSE_INPUT;
    strcpy_s(hand.actionName, "hand");
    strcpy_s(hand.localizedActionName, "Hands");
    hand.countSubactionPaths = 2;
    hand.subactionPaths = g_handPaths;
    if (!Check(xrCreateAction(g_set, &hand, &g_hand), "hand"))
        return false;
    // The hands' aim poses, for a grip not given (the other controllers' profiles bind them): one the runtime won't make leaves the rest as they were.
    // Neither with [controllers] other_controllers=0 (nothing binds them) or grip_from_aim=0 (nothing reads them): the action set as before.
    if (config::Get().otherControllers && config::Get().gripFromAim) {
        XrActionCreateInfo aimHand = hand;
        strcpy_s(aimHand.actionName, "aim_hands");
        strcpy_s(aimHand.localizedActionName, "Hands' aim (where a grip isn't given)");
        if (!Check(xrCreateAction(g_set, &aimHand, &g_aimHand), "aim_hands"))
            g_aimHand = XR_NULL_HANDLE;
    }
    if (!MakeAction(XR_ACTION_TYPE_FLOAT_INPUT, "left_squeeze", "Close the left hand", g_squeeze) ||
        !MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "calibrate_left", "Line up the left hand", g_calibrate) ||
        !MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "left_thumb_touch", "Left thumb on the stick", g_thumbTouch) ||
        !MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "recenter", "Jump (right stick's click; hold: recenter)",
                    g_recenter))
        return false;
    // Free hands' right grip and thumb: nothing else needs them, so one the runtime won't make leaves the rest working (unbound, the
    // gun stays in the right hand).
    if (!MakeAction(XR_ACTION_TYPE_FLOAT_INPUT, "right_squeeze", "Close the right hand (holds the gun)", g_squeezeRight) ||
        !MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "right_thumb_touch", "Right thumb on the stick", g_thumbTouchRight))
        g_squeezeRight = g_thumbTouchRight = XR_NULL_HANDLE;
    // The D-pad's right as X: the same, one not made leaves X alone as the magazine.
    if (!MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "eject_left", "Magazine with the gun in the left hand (D-pad right)", g_ejectLeft))
        g_ejectLeft = XR_NULL_HANDLE;
    bool ok = MakeAction(XR_ACTION_TYPE_POSE_INPUT, "aim", "Aim (right hand)", g_aim) &&
              MakeAction(XR_ACTION_TYPE_FLOAT_INPUT, "fire", "Fire", g_fire) &&
              MakeAction(XR_ACTION_TYPE_FLOAT_INPUT, "aim_down_sights", "Aim down sights", g_ads) &&
              MakeAction(XR_ACTION_TYPE_FLOAT_INPUT, "grenade", "Grenade", g_grenade) &&
              MakeAction(XR_ACTION_TYPE_VECTOR2F_INPUT, "move", "Move", g_move) &&
              MakeAction(XR_ACTION_TYPE_VECTOR2F_INPUT, "turn", "Turn", g_turn) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "jump", "Right A: magazine (gun in the right hand)", g_jump) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "crouch", "Crouch", g_crouch) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "reload", "Magazine (tap: eject / insert, hold: reload)",
                         g_reload) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "use", "Use", g_use) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "select_launcher", "Select the launcher", g_selectLauncher) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "select_rifle", "Select the rifle", g_selectRifle) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "select_swap", "Launcher or rifle", g_selectSwap) &&
              MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, "sprint", "Sprint", g_sprint);
    if (!ok)
        return false;
    // The buzz in each hand (recoil): nothing else needs them, so ones the runtime won't make leave everything else as it was, and
    // nothing buzzes (both or neither).
    {
        XrAction left = XR_NULL_HANDLE, right = XR_NULL_HANDLE;
        const bool leftMade = MakeAction(XR_ACTION_TYPE_VIBRATION_OUTPUT, "haptic_left", "Left hand buzz", left);
        if (leftMade && MakeAction(XR_ACTION_TYPE_VIBRATION_OUTPUT, "haptic_right", "Right hand buzz", right)) {
            g_hapticLeft = left;
            g_hapticRight = right;
        } else if (leftMade) {
            xrDestroyAction(left);
        }
    }
    SuggestBindings();

    XrSessionActionSetsAttachInfo attach{XR_TYPE_SESSION_ACTION_SETS_ATTACH_INFO};
    attach.countActionSets = 1;
    attach.actionSets = &g_set;
    if (!Check(xrAttachSessionActionSets(session, &attach), "xrAttachSessionActionSets"))
        return false;

    XrActionSpaceCreateInfo space{XR_TYPE_ACTION_SPACE_CREATE_INFO};
    space.action = g_aim;
    space.poseInActionSpace.orientation.w = 1.0f;
    if (!Check(xrCreateActionSpace(session, &space, &g_aimSpace), "xrCreateActionSpace"))
        return false;
    for (int i = 0; i < 2; ++i) {
        XrActionSpaceCreateInfo hs{XR_TYPE_ACTION_SPACE_CREATE_INFO};
        hs.action = g_hand;
        hs.subactionPath = g_handPaths[i];
        hs.poseInActionSpace.orientation.w = 1.0f;
        if (!Check(xrCreateActionSpace(session, &hs, &g_handSpaces[i]), "xrCreateActionSpace (hand)"))
            return false;
        if (g_aimHand != XR_NULL_HANDLE) {  // (its spaces optional as it is: none, and the grips are as they were)
            XrActionSpaceCreateInfo as = hs;
            as.action = g_aimHand;
            if (!Check(xrCreateActionSpace(session, &as, &g_aimHandSpaces[i]), "xrCreateActionSpace (hand's aim)"))
                g_aimHandSpaces[i] = XR_NULL_HANDLE;
        }
    }

    g_ready = true;
    Log("Controllers: ready");
    return true;
}

// With the headset off or out of focus no controllers are read: the body's own walk and crouch (headmove.h) still go in
// while the stand-in stands for the player (weapon.txt "standin 1"), for testing with nobody in the headset. The crouch only
// under weapon.txt's "headtest": otherwise the head's last place is all there is, and it would be held for as long as the game's
// in front, Left Ctrl down with it.
void HeadMoveAlone() {
    headmove::NoteStick(false);
    if (!g_standIn.load(std::memory_order_relaxed) || !GameHasFocus())
        return;
    // In a gun's seat neither, as Sync holds them (mountgun::Quiet: Left Ctrl is the seat's "crawl", the left stick its throttle and yaw), so a film with
    // nobody in the headset shows the seat's own rules (the mounted gun's second review).
    const bool crouchQuiet = mountseat::Quiet(mountgun::kCrouchKey), walkQuiet = mountseat::Quiet(mountgun::kWalk);
    for (Mapping& m : g_buttons) {
        if (m.action != &g_crouch)
            continue;
        const bool want = !crouchQuiet && ((headmove::CrouchWanted() && headmove::TestOn()) || stance::ClutchHeld(g_stanceState));
        if (want != m.down) {
            Press(m, want);
            m.down = want;
        }
    }
    float x = 0.0f, y = 0.0f;
    if (!walkQuiet)
        headmove::FollowStick(x, y);
    pad::SetMove(x, y);
}

// So too a film round's triggers (SetFilmTrigger; pull: each given since the last Sync, -1 if not): they alone work the game's fire button, by
// the rules a controller's pull goes by (FireButton: the hand on the rifle's pistol grip fires it), the stand-in on and the game in front (Sync
// checks). Each press and let-go said with the rounds loaded, so a shot between them shows as fewer. A free hands round's pull fires real rounds only
// when they're asked for (freehands.txt "fire 1", or the pickup round's pickups.txt "fire 1"), with two hands on the gun, the head 45 degrees down and
// the look written 45 degrees down (inputrules.h's FilmRoundRefused: what the rounds follow, the stand-in's gun sitting above its head); otherwise it
// presses nothing, said once a pull. weapon.txt "filmtrigger"'s pulls (its own word and its own check of the look written: FilmPullStep's, and here
// again, so a round's pull given beside one held off never fires past it) and the grenade launcher's shot go as before.
bool g_roundRefusedSaid = false;
bool g_seatFilmSaid = false;
// A film's pull begins (FilmPullStep: inputrules::FilmPullBegins) while the film's pulls are the fire button's (Sync: FireAlone's, or FilmPullFocused): a
// fresh pull, as after a real trigger's let-go: FireButton's latches let go, and the words it says once a pull. A film dropped mid-pull (the look guard)
// had left them set, and the next film's pull pressed nothing (the session of 2026-12-02, the 870's second pull at 11:28:08.568).
void FilmPullFresh() {
    g_fireHeldOff = false, g_pullSent = false, g_fireToldWhy = false;
    g_roundRefusedSaid = false, g_seatFilmSaid = false;
}
// The fire button as a film's pulls want it (m: the fire mapping; pull: each trigger's given since the last Sync, -1 not): FireButton's rules, a free hands
// round's real rounds only as asked for and into the ground (FilmRoundRefused, said once a pull), filmtrigger's only into the ground (FilmPullHeldOff);
// in a gun's seat the seat's own rule. FireAlone's (the
// session not focused) and Sync's (focused: the stand-in holding the gun with neither controller tracked and forceheadless on,
// inputrules::FilmPullFocusedOff).
bool FilmFireDown(Mapping& m, const float pull[2]) {
    const float left = std::max(pull[0], 0.0f), right = std::max(pull[1], 0.0f);
    bool down = false;
    if (mountseat::Seated()) {
        // In a gun's seat by the seat's own rule, as Sync's fire mapping (mountgun::FireStep: a trigger fires only with its grip on a handle); a film's
        // grips aren't given here (the seat's scripted hands come with its runtime), so a film's trigger alone fires nothing, said once a pull. Never
        // the held guns' rules (the mounted gun's second review: a film round had fired by them in the seat).
        const float trigger[2] = {left, right}, squeeze[2] = {0.0f, 0.0f};
        down = mountseat::FireDown(trigger, squeeze);
        if (!down && (left >= 0.6f || right >= 0.6f) && !g_seatFilmSaid) {
            Log("Input: a film's trigger in the gun's seat: no grip on a handle, nothing fired (the seat's fire rule)");
            g_seatFilmSaid = true;
        }
        if (left < 0.4f && right < 0.4f)
            g_seatFilmSaid = false;  // (let go: the next pull said again)
    } else {
        down = FireButton(m, knifeprompt::TriggerDown(right, m.down, g_fireTapAlone), left, right);
    }
    if (down && g_m320Shot == M320Shot::kIdle && !mountseat::Seated()) {
        float lookYaw = 0.0f, lookPitch = 0.0f;
        const bool written = aim::LastWritten(lookYaw, lookPitch);  // (what the rounds follow: Sync runs before aim's Update, so the last frame's)
        const bool standIn = g_standIn.load(std::memory_order_relaxed);
        // A free hands round's pull: both guards (FilmRoundRefused). While weapon.txt filmtrigger's pulls are under way, its own guard on the look again
        // (FilmPullStep's): a round's pull given beside one held off (the look not down yet) goes by it too, never past it as no round's.
        const char* why = nullptr;
        if (g_filmPullHand.load(std::memory_order_relaxed) < 0) {
            const bool asked = freetune::RoundsFire() || (freetune::Test() == 10 && pickups::Tuning().testFire);
            why = inputrules::FilmRoundRefused(asked, hands::TwoHands(), g_standInPitch.load(std::memory_order_relaxed), standIn, written, lookPitch);
        } else {
            why = inputrules::FilmPullHeldOff(standIn, written, lookPitch);
        }
        if (why) {
            if (!g_roundRefusedSaid) {
                int loaded = 0, spare = 0;
                ammo::Get(loaded, spare);
                char look[48] = "";
                if (written)
                    snprintf(look, sizeof(look), "; the look written %+.0f degrees", lookPitch * 57.29578f);
                Log("Input: a film round's %s trigger: no real round (%s; %d rounds loaded%s)", hands::FireHand() == 0 ? "left" : "right", why, loaded, look);
            }
            g_roundRefusedSaid = true;
            down = false;
        }
    }
    if (left < 0.4f && right < 0.4f)
        g_roundRefusedSaid = false;  // (let go: the next pull said again)
    return down;
}

// A film's press or let-go of the fire button, said with the rounds loaded (a shot between them shows as fewer). The grenade launcher's shot: its own lines.
void SayFilmFire(bool down) {
    if (g_m320Shot != M320Shot::kIdle)
        return;
    int loaded = 0, spare = 0;
    ammo::Get(loaded, spare);
    if (down)
        Log("Input: a film round's %s trigger: the fire button down (%d rounds loaded)", hands::FireHand() == 0 ? "left" : "right", loaded);
    else
        Log("Input: a film round's trigger let go: the fire button up (%d rounds loaded)", loaded);
}

void FireAlone(const float pull[2]) {
    for (Mapping& m : g_buttons) {
        if (m.action != &g_fire)
            continue;
        const bool down = FilmFireDown(m, pull);
        g_fireTapAlone = false;  // (the button the film's own from here: no knife's tap goes through the mapping with nobody in the headset)
        if (down == m.down)
            continue;
        {
            const Sender who("a film round's trigger");
            Press(m, down);
        }
        m.down = down;
        SayFilmFire(down);
    }
}

// weapon.txt "xhold 2" (StartXHold, the reader's thread; Sync's step): a test's X held that long, with nobody in the headset (inputrules.h's StepXHold).
SRWLOCK g_xHoldLock = SRWLOCK_INIT;
inputrules::XHold g_xHold;

// This frame's step of it (Sync, either branch), said as it begins and ends. leftTracked, rightTracked: the controllers as this frame read them.
inputrules::XHoldOut XHoldStep(bool leftTracked, bool rightTracked) {
    const ULONGLONG now = GetTickCount64();
    AcquireSRWLockExclusive(&g_xHoldLock);
    const ULONGLONG ms = g_xHold.until > g_xHold.from ? g_xHold.until - g_xHold.from : 0;
    const inputrules::XHoldOut o = inputrules::StepXHold(g_xHold, now, g_standIn.load(std::memory_order_relaxed), leftTracked, rightTracked, GameHasFocus());
    ReleaseSRWLockExclusive(&g_xHoldLock);
    if (o.began)
        Log("Input: X held by a test for %.1f s (weapon.txt xhold): the mod's own X-held path as a real X held takes it (the stand-in on, the controllers "
            "untracked)%s",
            static_cast<double>(ms) / 1000.0, ms < kHoldForReload ? "; under 0.6 s it's a tap" : "");
    if (o.end == inputrules::XHoldEnd::kDone && o.wasDown)
        Log("Input: the test's X let go after %.1f s (weapon.txt xhold)", static_cast<double>(o.heldMs) / 1000.0);
    else if (o.end == inputrules::XHoldEnd::kDone)
        Log("Input: weapon.txt xhold: X not held: its %.2f s were over before a frame took it", static_cast<double>(ms) / 1000.0);
    else if (o.end == inputrules::XHoldEnd::kCut && !o.wasDown)
        Log("Input: weapon.txt xhold: X not held: %s", o.why ? o.why : "?");
    else if (o.end == inputrules::XHoldEnd::kCut)
        Log("Input: the test's X let go after %.1f s, cut short: %s (weapon.txt xhold): nothing tapped", static_cast<double>(o.heldMs) / 1000.0,
            o.why ? o.why : "?");
    return o;
}

// A test's X cut short (the stand-in off, a controller tracked, the game not in front, "xhold 0"): let go as ReleaseAll lets X go, nothing tapped,
// nothing held after. Sync's either branch, only as inputrules::XHoldDrops says: the test itself held X at its last step, and no real X is down (a hold
// refused at its first step leaves X to XButton: a real X let go on that frame keeps its tap).
void DropTestX() {
    PressR(false);
    g_xDown = g_xHeld = false;
    ammo::TubeAsk(false);
    g_tubeRAt = 0;
}

// The Frame's left D-pad right held this frame (dpad: the controller's, or a test round's, hands::ScriptEject), X as read (x): X itself
// while it counts (ejectkey.h), so everything in XButton is X's own, tap, hold and let-go alike; pressed with X, the two are one press.
// It counts with the gun in the left hand by its pistol grip as it goes down ("dpadeject 1", the default), whoever holds it ("dpadeject
// 2"), or never ("dpadeject 0"). Gives X as XButton takes it.
bool DpadAsX(bool dpad, bool x, ULONGLONG now) {
    const int mode = freetune::DpadEject();
    const int gripHand = hands::GripHand();
    const ejectkey::Out e = ejectkey::Step(g_eject, dpad, mode, gripHand);
    if (e.edge) {
        g_ejectSince = now;
        if (e.counts)
            Log("Input: D-pad right: X's job (%s)", mode == ejectkey::kAnyHold ? "dpadeject 2: whoever holds the gun" : "the gun in the left hand by its pistol grip");
        else
            Log("Input: D-pad right: nothing (%s)", mode == ejectkey::kOff ? "dpadeject 0"
                                                    : gripHand == 1 ? "the gun is in the right hand"
                                                                    : "nobody holds the gun by its pistol grip");
    }
    if (e.letGo && e.counts)  // (as XButton takes it: its hold made or not; X itself still down, the press goes on)
        Log("Input: D-pad right let go after %llu ms: %s", now - g_ejectSince, x ? "X still held: one press" : g_xHeld ? "held (X's hold)" : "a tap");
    return x || e.press;
}

// The right A as read this frame (a): X's while its press counts (ejectkey::StepA: the Touch family or the Index, "aeject" on, free hands awake (a profiled gun in hand), the gun in
// the right hand by its pistol grip as it went down, no quick-time prompt up, on foot), its press kept in g_aPressNow for X's read after the mappings
// (everything in XButton then X's own, tap, hold and let-go alike). Any other press of A does nothing: nothing is given back to the jump mapping, whose
// down is the right stick's click's alone (ejectkey::JumpMappingDown). On the Frame and every other controller A does nothing at all.
void AAsX(bool a, bool seated) {
    const ULONGLONG now = GetTickCount64();
    const bool qte = g_qteAwaitedNow || g_qteAnyLiveNow.load(std::memory_order_relaxed) || qtefight::GuardOn(g_fightGuard, now);
    const bool elsewhere = seated || mountseat::InVehicle();
    const bool on = freetune::AEject() && hands::On();
    const int gripHand = hands::GripHandAwake();  // (-1 while free hands are dormant: empty hands, the knife, a gun with no profile, a launcher; A does nothing)
    const ejectkey::Out e = ejectkey::StepA(g_aEject, a, on, g_aProfile, gripHand, qte, elsewhere);
    g_aPressNow = e.press;
    if (e.edge) {
        g_aSince = now;
        if (e.counts)
            Log("Input: A: X's job (the gun in the right hand by its pistol grip; Quest/Index)");
        else if (on && g_aProfile && !qte && !elsewhere && hands::HoldsGun() && !hands::GunStowed())  // (only where it explains why nothing happened)
            Log("Input: A: nothing, not X's (%s); the jump is the right stick's click",
                gripHand == 0            ? "the gun is in the left hand"
                : hands::GripHand() == 1 ? "free hands asleep: no profiled gun in the hands"
                                         : "nobody holds the gun by its pistol grip");
    }
    if (e.letGo && e.counts)
        Log("Input: A let go after %llu ms: %s", now - g_aSince, g_xHeld ? "held (X's hold)" : "a tap");
}

// The game's own pickup now (R held by a dropped gun) would take a holstered gun out of its slot for good (hands::TakeWouldSwapHolstered: one that
// goes into the pickup stays on its shoulder, drawn back from there, so that one goes ahead; only a pickup that destroys it, takes every gun, or has
// entries not read): said, and true, so X held sends no R. A holstered gun stays till a hand takes it out and drops it (the user, 2026-11-18).
bool HolsteredSwap() {
    char swap[192] = "";
    if (!hands::TakeWouldSwapHolstered(swap, sizeof(swap)))
        return false;
    Log("Input: X held: R not sent: %s; a holstered gun stays till your hand takes it out and drops it", swap);
    return true;
}

// X held this frame (x, with the D-pad's right in it): its tap, hold and let-go (Sync; and its not-focused branch, for a test round's D-pad press).
void XButton(bool x, ULONGLONG now) {
    if (x && !g_xDown) {
        g_xSince = now;
        g_xHeld = false;
    }
    // Free hands: nobody holds the rifle (on the ground, or flying into a hand): a tap of X does nothing to it, said once a press. R still
    // down for a reload (X held as it left the hand) is let go, and that press counts as held, so letting it go taps nothing either. X held
    // afresh is the game's own pickup alone (R held, its "HOLD [R]": a gun within 2.5 m is taken into the hand and the rifle goes into its
    // place), with none of the reload's side effects (the user, 2026-11-06: an enemy's gun off the floor after throwing their own; with no
    // gun near, the game reloads the rifle where it lies).
    // Holsters: the gun put away at its place (hands::GunStowed) has its own words, so "the rifle is on the ground" still means a lying rifle; and X
    // held sends R only when the game's own target is a dropped gun (GameWouldTake 1): with that not known (-1), R could be the game's reload of a
    // gun drawn nowhere. The pickup is a pick of the user's (LastPickAt, at the end): the gun it brings comes into the right hand.
    if (!hands::HoldsGun()) {
        const bool stowed = hands::GunStowed();
        char where[128] = "";
        if (x && !g_xDown) {
            if (stowed) {
                StowedWords(where, sizeof(where));
                Log("Input: X: nothing in the hands (%s): a tap does nothing; held, the game's own pickup (R) of a gun near", where);
            } else {
                Log("Input: X: the rifle is on the ground: a tap does nothing; held, the game's own pickup (R)");
            }
        }
        if (g_rDown && !g_rForPickup && !g_rForPrompt) {  // (a prompt's R held for a hand's use goes at its own time, below)
            PressR(false);
            if (x)
                g_xHeld = true;
        }
        if (x && !g_xHeld && now - g_xSince >= kHoldForReload) {
            g_xHeld = true;
            // 1: the game's own target is a dropped gun; 2 a scripted prompt on the reload key (the AT4's hand-over: R uses it); -1 not known (pickups
            // off): as before, unless put away. A dropped gun's take that couldn't give a holstered gun back sends nothing (HolsteredSwap); a prompt's
            // gift takes no pickup (its kit keeps a holstered gun at its shoulder till it gives it back: holster.h).
            const int take = pickups::GameWouldTake();
            if (take == 1 && HolsteredSwap()) {
                // (Nothing sent: the game's own pickup would take a holstered gun for good, the user's rule of 2026-11-18.)
            } else if (take == 2 && hands::GunBarsGift(nullptr, 0)) {
                // (Nothing sent: a gun is coming into a hand, flying in or by a take under way, and the prompt's kit would take it from there: the
                // owner's rule of 2026-11-19, the AT4 with no gun in either hand.)
                hands::RefuseGift("X held");
            } else if (stowed ? take == 1 || take == 2 : take != 0) {
                PressR(true);  // until X is let go
                g_rForPickup = true;
                if (take == 2) {
                    g_promptRAt = now;
                    Log("Input: X held with nothing in the hands: R held, the prompt on the reload key used (the scene's point the game targets)");
                } else if (stowed) {
                    StowedWords(where, sizeof(where));
                    Log("Input: X held with nothing in the hands (%s): R held, the game's own pickup of a gun near", where);
                } else {
                    Log("Input: X held with the rifle on the ground: R held, the game's own pickup of a gun near");
                }
            } else if (stowed) {
                StowedWords(where, sizeof(where));
                Log("Input: X held with nothing in the hands (%s): %s: nothing sent (R would be the game's reload of the gun put away)", where,
                    take < 0 ? "what the game would take isn't known (pickups off, not hooked, or its tick stale)" : "nothing the game would take");
            } else {
                Log("Input: X held with the rifle on the ground: nothing the game would take: nothing sent (R would reload the rifle where it lies)");
            }
        }
    }
    if (x && !g_xHeld && now - g_xSince >= kHoldForReload && pickups::GameWouldTake() == 2 && hands::GunBarsGift(nullptr, 0)) {
        // A gun in a hand with the game targeting a scripted prompt on the reload key (Operation Swordbreaker's AT4: R uses it, and its kit would take
        // the gun from the hand): nothing sent, neither the prompt's R nor a reload (R there is the prompt's), the double click and a line; X counts as
        // held, so its let-go taps nothing either. The owner, 2026-11-19: "Better to physically drop the rifle and pick up the AT". (Before the grenade
        // launcher's and the shotgun's: theirs press R too. Free hands dormant or off, or the hands frozen in a scripted moment: as before, R, the game's
        // own use: the prompt is never out of reach.)
        g_xHeld = true;
        hands::RefuseGift("X held");
    } else if (x && !g_xHeld && now - g_xSince >= kHoldForReload && hands::M320Held() && ammo::M320Carried()) {
        // With a hand on the grenade launcher's grip (either: hands::M320Held), X held is its own game reload (the rifle's magazine stays as it is).
        g_xHeld = true;
        if (g_m320Shot == M320Shot::kIdle && ammo::M320Loaded() < 1 && ammo::M320Spare() >= 1)
            StartM320(true);
        else
            Log("Input: X held on the grenade launcher's grip: %s", ammo::M320Loaded() >= 1 ? "it's loaded" : "no rounds left");
    } else if (x && !g_xHeld && now - g_xSince >= kHoldForReload && pickups::GameWouldTake() == 1 && HolsteredSwap()) {
        // R held by a dropped gun is the game's own pickup, not its reload: it would take a holstered gun for good (the user's rule of 2026-11-18). X
        // counts as held, so its let-go taps nothing either. (Before the shotgun's: its R a moment later is the same pickup.)
        g_xHeld = true;
    } else if (x && !g_xHeld && now - g_xSince >= kHoldForReload && hands::TubeInHand() && ammo::TubePumpFull() && pickups::GameWouldTake() == 0) {
        // A pump action (the 870's, weapon.txt pumpbyhand 1) with its tube full: nothing for the game's own reload to put in, so nothing is asked and no R
        // sent; X counts as held, so its let-go taps nothing either (shotgunammo::PumpTubeFull: asked, the game reloaded a full 4 + 1 all the same, the
        // session of 2026-12-02, 11:30:38). The hands keep the fore-end. Only with nothing the game would take (0): R by a dropped gun is the game's own
        // pickup, at a prompt on the reload key its use, and not known (-1, pickups off) it may be either: those as before (the branch below). The
        // M1014's as before.
        g_xHeld = true;
        Log("Input: X held with the shotgun: its tube is full (%d of %d, %s): nothing for the game's own reload to put in, nothing asked", ammo::TubeShells(),
            ammo::TubeCapacity(),
            ammo::TubeChambered()       ? "one in the chamber"
            : ammo::TubeHullChambered() ? "a fired hull in the chamber: work the fore-end"
                                        : "the chamber empty: work the fore-end");
    } else if (x && !g_xHeld && now - g_xSince >= kHoldForReload && hands::TubeInHand()) {
        // A tube shotgun with its shells by hand: the game's own reload asked for (ammo.cpp takes its hidden round out of the game's count at its next
        // look), and R a moment later, held until X is let go: sent at once, a gun one shell short of full still looked full to the game.
        g_xHeld = true;
        ammo::TubeAsk(true);
        g_tubeRAt = now + kTubeRDelay;
        if (ammo::TubePumpFull()) {
            // (A pump's full tube here: the branch above sends nothing only with nothing the game would take. By a dropped gun R is the game's own
            // pickup, at a prompt on the reload key its use, and with that not known (pickups off: bf3vr.ini's [world] pickups is 0 by default and no
            // pickups.txt ships) it may be either, so R goes as before; with no dropped gun and no prompt there the game reloads the full gun for
            // nothing, the shell it has no room for given back (the session of 2026-12-02, 11:30:38). Said, so a log shows why: the review of 2026-12-02.)
            const int take = pickups::GameWouldTake();
            Log("Input: X held with the shotgun: its tube is full (%d of %d), but %s: the game's own reload asked for as before (R in %llu ms)",
                ammo::TubeShells(), ammo::TubeCapacity(),
                take == 1   ? "the game targets a dropped gun (R is its pickup)"
                : take == 2 ? "the game targets a prompt on the reload key (R is its use)"
                : take < 0  ? "what the game would take isn't known (pickups off, not hooked, or its tick stale): R may be its pickup of a gun near, and "
                              "with none near the game reloads the full gun, the shell it has no room for given back"
                            : "the game's target changed as it was read",
                static_cast<unsigned long long>(kTubeRDelay));
        } else {
            Log("Input: X held with the shotgun: the game's own reload asked for (R in %llu ms, once its hidden round is out of the game's count)",
                static_cast<unsigned long long>(kTubeRDelay));
        }
    } else if (x && !g_xHeld && now - g_xSince >= kHoldForReload) {
        g_xHeld = true;
        PressR(true);  // until X is let go
        // (The game targeting a scripted prompt on the reload key with free hands dormant, off or frozen, the gun the game's own: R uses it, as the
        // game's own prompt asks, its kit taking the gun, as before this prompt was a hand's. With a gun in a free hand nothing is sent: above.)
        if (pickups::GameWouldTake() == 2) {
            g_promptRAt = now;
            Log("Input: X held at the prompt on the reload key with free hands dormant, off or frozen: R held, the game's own use of it (its kit takes "
                "the gun the game holds)");
        }
        // The magazine put in, the rifle's bolt home and a held gun's chamber wait for the game's count of that gun to rise (ammo::HeldPress): nothing of
        // the reload is drawn at the hold itself, as the game may refuse it (Operation Swordbreaker's opening: a seated magazine drawn in a gun that held
        // one round).
        ammo::HeldPress();
        // The train pistol's too, with its magazine by hand (build\pistol.txt "mag 1"): in the rehearsal ("rounds 0") its rounds never left the game's
        // count, so its magazine back in the grip shows nothing the game doesn't hold; with its rounds by hand it goes back in once the game's count
        // rises (ammo.cpp's pistol keeps a reload asked for).
        hands::PistolGameReload();
        // The launcher's: the game's own reload, if it's empty (rocket.cpp); its rocket is drawn by the game's own count.
        hands::LauncherGameReload();
        // (Not the AT4's: one rocket, then thrown away, the user's "MEANT to be thrown away"; the roof's scene never waits after a miss, its fire trigger
        // closes at the shot: at4_measured.md, section 7. Its hidden round keeps it full to the game, so R reloads nothing.)
    }
    if (g_tubeRAt && x && g_xHeld && now >= g_tubeRAt) {
        g_tubeRAt = 0;
        PressR(true);  // (the shotgun's: until X is let go)
    }
    if (!x && g_xDown) {
        if (g_xHeld) {
            PressR(false);
        } else {
            input::MagazineTap();
        }
        // (On every let-go, whatever is in the hands by now: let go only with the shotgun there and counted, the flag stayed set for good when a
        // swap or a death took the shotgun away with X held.)
        ammo::TubeAsk(false);
        g_tubeRAt = 0;
    }
    g_xDown = x;
    if (g_rDown && !g_xHeld && now >= g_rUntil)
        PressR(false);
    // X held's R for the game's own pickup: a pick of the user's on every frame it's held (LastPickAt, slot -1), so the gun it brings, however long
    // the game takes, comes into the right hand with the gun put away.
    if (g_rDown && g_rForPickup)
        NotePick(-1);
}

void Sync(XrSession session, XrSpace space, XrTime time) {
    g_aimTracked = false;
    const bool standingInBefore = g_standingIn;  // (the stand-in held the gun last frame: StandIn comes after Sync, in the frame's build; a film's pulls, below)
    KeepButtonsUp();  // (a release the game never saw: a lone one at a new soldier and as bf3 comes back to the front)
    KeepKeysUp();     // (a key's release Windows refused: sent again alone once a second till it goes)
    const bool filmPullBegins = FilmPullStep();  // (weapon.txt "filmtrigger": given as a film round's, below; a pull beginning is a fresh one: FilmPullFresh)
    BuzzCount();     // (the pulses' line once a second, whether or not one comes)
    const double seconds = static_cast<double>(time) * 1e-9;  // (the controllers' tracking record's clock)
    // A film round's triggers given since the last Sync (FireAlone), -1 for none.
    float filmPull[2];
    for (int i = 0; i < 2; ++i)
        filmPull[i] = g_filmTriggerGiven[i].exchange(false, std::memory_order_relaxed) ? g_filmTrigger[i].load(std::memory_order_relaxed) : -1.0f;
    if (!g_ready) {
        // No controllers (Init failed): nothing tracked this frame; the stand-in may hold the gun.
        g_handTracked[0] = g_handTracked[1] = false;
        g_squeezeRead[0] = g_squeezeRead[1] = false;
        g_standingIn = false;
        NoteTracking(seconds, false);  // (not watched: no line)
        return;
    }
    XrActiveActionSet active{g_set, XR_NULL_PATH};
    XrActionsSyncInfo sync{XR_TYPE_ACTIONS_SYNC_INFO};
    sync.countActiveActionSets = 1;
    sync.activeActionSets = &active;
    if (const XrResult synced = xrSyncActions(session, &sync); synced != XR_SUCCESS) {  // also XR_SESSION_NOT_FOCUSED
        // (XR_ERROR_SESSION_LOST or XR_ERROR_INSTANCE_LOST with no loss event, SteamVR crashed or the link gone: lost for good all the same, nothing
        // kept down from here: inputrules::SessionLoss.)
        inputrules::NoteResult(g_xrLoss, static_cast<int>(synced));
        g_focused = false;  // (no buzz meanwhile)
        // (Nobody in the headset, as in every film: the buttons below never run, so a film round's trigger works the fire button here.)
        const bool fireAlone =
            (filmPull[0] >= 0.0f || filmPull[1] >= 0.0f) && g_standIn.load(std::memory_order_relaxed) && GameHasFocus();
        // So too a test round's D-pad press (hands::ScriptEject), from its first frame to the one it's let go on: X's state kept from the
        // frame after it began (its first starts from nothing, whatever a controller held before the session went out of focus). And a test's X held
        // (weapon.txt xhold: nothing is read here, so neither controller is tracked), alike; cut short, let go with nothing tapped.
        const inputrules::XHoldOut testX = XHoldStep(false, false);
        if (inputrules::XHoldDrops(testX, g_xDown, false))
            DropTestX();
        const bool scriptX = g_standIn.load(std::memory_order_relaxed) && GameHasFocus() && (hands::ScriptEject() || testX.down || g_scriptX);
        // (The crouch kept with bf3 in front: the stand-in's head crouch, and the stick's crouch-and-hold at a prompt on it, which let go would stand the
        // soldier with the headset off a moment: stance::KeepClutch, its own ends still watched, WatchClutch; never once a result said the session is
        // lost for good.)
        ReleaseAll((g_standIn.load(std::memory_order_relaxed) && GameHasFocus()) || stance::KeepClutch(g_stanceState, GameHasFocus(), g_xrLoss.lost),
                   fireAlone, scriptX && g_scriptX);
        WatchClutch();
        g_handTracked[0] = g_handTracked[1] = false;  // not seen this frame (the stand-in may hold the gun)
        g_squeezeRead[0] = g_squeezeRead[1] = false;  // nor either grip read: free hands take nothing for a let-go meanwhile
        g_standingIn = false;
        NoteTracking(seconds, false);  // (not watched: the headset off or out of focus is no loss, no line)
        HeadMoveAlone();
        QteAlone();  // (weapon.txt "qtetest": a quick-time event's press with nobody in the headset)
        KnifeAlone();  // (weapon.txt "knifetest": the knife's prompt's tap with nobody in the headset)
        PickPressStep(false, false, mountseat::Seated());  // (weapon.txt "pickpress": a pick's press with nobody in the headset; ReleaseAll lets its key go)
        ZoomAlone();   // (weapon.txt "zoom 1" with nobody in the headset: the right mouse button held itself)
        if (fireAlone && filmPullBegins)
            FilmPullFresh();  // (a film's pull beginning: a fresh pull, whatever a film dropped before it left set)
        if (fireAlone)
            FireAlone(filmPull);
        g_scriptX = false;
        if (scriptX) {
            const ULONGLONG now = GetTickCount64();
            XButton(DpadAsX(hands::ScriptEject(), testX.down, now), now);
            g_scriptX = g_eject.down || g_xDown;  // (let go: the next frame lets go of everything as before)
        }
        return;
    }
    g_focused = true;
    HandAloneButtons();  // (a test's button sent while the session was out of focus: its mapping's to let up from here)
    g_scriptX = false;  // (a press under way goes on below as the D-pad's own)
    // The left hand's too: without it the D-pad, stick and left trigger do nothing.
    {
        static XrPath leftHand = Path("/user/hand/left"), leftProfile = XR_NULL_PATH;
        static bool logged = false;
        XrInteractionProfileState left{XR_TYPE_INTERACTION_PROFILE_STATE};
        if (XR_SUCCEEDED(xrGetCurrentInteractionProfile(session, leftHand, &left)) &&
            (!logged || left.interactionProfile != leftProfile)) {
            logged = true;
            leftProfile = left.interactionProfile;
            char name[XR_MAX_PATH_LENGTH] = "(none: asleep or not connected)";
            uint32_t length = 0;
            if (leftProfile)
                xrPathToString(g_instance, leftProfile, sizeof(name), &length, name);
            Log("Controllers: the left hand's profile is %s", name);
            NoteBuzzProfile(0, leftProfile);
            NoteEjectProfile(leftProfile);
        }
    }
    // Which controller profile the runtime picked (it decides what each button does).
    static XrPath rightHand = Path("/user/hand/right"), profile = XR_NULL_PATH;
    XrInteractionProfileState state{XR_TYPE_INTERACTION_PROFILE_STATE};
    if (XR_SUCCEEDED(xrGetCurrentInteractionProfile(session, rightHand, &state)) &&
        state.interactionProfile != profile) {
        profile = state.interactionProfile;
        char name[XR_MAX_PATH_LENGTH] = "(none)";
        uint32_t length = 0;
        if (profile)
            xrPathToString(g_instance, profile, sizeof(name), &length, name);
        Log("Controllers: the right hand's profile is %s", name);
        NoteBuzzProfile(1, profile);
        static const XrPath touch = Path("/interaction_profiles/oculus/touch_controller"), index = Path("/interaction_profiles/valve/index_controller");
        g_aProfile = profile != XR_NULL_PATH && (profile == touch || profile == index);
        const bool pad = profile && xrprofiles::TurnsOnPad(name);
        if (pad && !g_turnOnPad)
            Log("Controllers: the right trackpad turns, crouches and stands only clicked at its edges (a thumb resting on it does nothing); clicked in "
                "its middle it jumps, held there %.0f s it recenters",
                inputrules::kRecenterHoldMs / 1000.0);
        g_turnOnPad = pad;
    }

    XrSpaceLocation location{XR_TYPE_SPACE_LOCATION};
    g_aimFlags = 0;
    if (XR_SUCCEEDED(xrLocateSpace(g_aimSpace, space, time, &location))) {
        g_aimFlags = location.locationFlags;
        if (location.locationFlags & XR_SPACE_LOCATION_ORIENTATION_TRACKED_BIT) {
            g_aimPose = location.pose;
            g_aimTracked = true;
        }
    }
    const XrPosef aimLocated = location.pose;  // (the right hand's aim as located, for a grip not given: GripFromAim below)
    for (int i = 0; i < 2; ++i) {
        XrSpaceVelocity velocity{XR_TYPE_SPACE_VELOCITY};
        XrSpaceLocation hand{XR_TYPE_SPACE_LOCATION};
        hand.next = &velocity;
        const bool located = XR_SUCCEEDED(xrLocateSpace(g_handSpaces[i], space, time, &hand));
        // (The runtime's own flags and place, raw, for the tracking record alone: g_handTracked and the poses keep their meaning.)
        g_handFlags[i] = located ? hand.locationFlags : 0;
        if (g_handFlags[i] & XR_SPACE_LOCATION_POSITION_VALID_BIT)
            g_handRaw[i] = hand.pose.position;
        g_handTracked[i] = located && (hand.locationFlags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT) &&
                           (hand.locationFlags & XR_SPACE_LOCATION_POSITION_VALID_BIT);
        if (g_handTracked[i])
            g_handPoses[i] = hand.pose;
        g_handLinearValid[i] = g_handTracked[i] && (velocity.velocityFlags & XR_SPACE_VELOCITY_LINEAR_VALID_BIT) && std::isfinite(velocity.linearVelocity.x) &&
                               std::isfinite(velocity.linearVelocity.y) && std::isfinite(velocity.linearVelocity.z);
        g_handAngularValid[i] = g_handTracked[i] && (velocity.velocityFlags & XR_SPACE_VELOCITY_ANGULAR_VALID_BIT) && std::isfinite(velocity.angularVelocity.x) &&
                                std::isfinite(velocity.angularVelocity.y) && std::isfinite(velocity.angularVelocity.z);
        g_handLinear[i] = g_handLinearValid[i] ? velocity.linearVelocity : XrVector3f{};
        g_handAngular[i] = g_handAngularValid[i] ? velocity.angularVelocity : XrVector3f{};
    }
    // A grip not given while its controller's aim is (a runtime or profile giving the aim alone): the grip's place from the aim, by the controller's
    // aim-to-grip as learned (the right's; the left's its mirror image). Not before one's learned (build\standin.txt keeps it). The raw flags, the
    // tracking record and the speeds stay the runtime's (none given). [controllers] grip_from_aim=0: such a hand untracked, as before.
    const bool gripFromAim = config::Get().gripFromAim;
    for (int i = 0; i < 2; ++i) {
        g_gripFromAim[i] = false;
        if (g_handTracked[i] || !gripFromAim)
            continue;
        XrPosef aim{};
        bool aimHere = false;
        if (g_aimHandSpaces[i] != XR_NULL_HANDLE) {
            XrSpaceLocation a{XR_TYPE_SPACE_LOCATION};
            aimHere = XR_SUCCEEDED(xrLocateSpace(g_aimHandSpaces[i], space, time, &a)) && (a.locationFlags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT) &&
                      (a.locationFlags & XR_SPACE_LOCATION_POSITION_VALID_BIT);
            aim = a.pose;
        }
        if (!aimHere && i == 1 && (g_aimFlags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT) && (g_aimFlags & XR_SPACE_LOCATION_POSITION_VALID_BIT)) {
            aim = aimLocated;
            aimHere = true;
        }
        XrPosef grip{};
        if (!aimHere || !GripFromAim(i, aim, grip))
            continue;
        g_handPoses[i] = grip;
        g_handTracked[i] = true;
        g_gripFromAim[i] = true;
        if (!g_gripFromAimSaid[i])
            Log("Controllers: the %s controller's grip isn't given while its aim is: its grip placed from its aim (as learned) meanwhile",
                i ? "right" : "left");
        g_gripFromAimSaid[i] = true;
    }
    // The tracking record of each controller (seen, guessed, no place) and the reach test's lines, from the raw reading, before SteadyHand holds a hand
    // lost for a moment where it was.
    NoteTracking(seconds, true);
    // Tracking's jumps taken out (the right controller close under the headset: the user's "the gun sort of kicks away", 2026-11-05).
    for (int i = 0; i < 2; ++i)
        SteadyHand(i, g_handTracked[i], time);
    LearnAimToGrip();
    // The left controller's aim while the knife is the left hand's (KnifeAimPose: xr_runtime.cpp aims the game with it then, so the knife's own attack goes
    // where that hand points; the review of 1863003): its own aim pose where the runtime binds the hands' aim, tracked; else from its grip as located,
    // by the right's learned aim-to-grip mirrored (AimFromGrip). Nothing located otherwise.
    g_leftAimTracked = false;
    if (hands::KnifeHand() == 0) {
        if (g_aimHandSpaces[0] != XR_NULL_HANDLE) {
            XrSpaceLocation a{XR_TYPE_SPACE_LOCATION};
            if (XR_SUCCEEDED(xrLocateSpace(g_aimHandSpaces[0], space, time, &a)) && (a.locationFlags & XR_SPACE_LOCATION_ORIENTATION_TRACKED_BIT)) {
                g_leftAimPose = a.pose;
                g_leftAimTracked = true;
            }
        }
        XrPosef fromGrip{};
        if (!g_leftAimTracked && g_handTracked[0] && !g_gripFromAim[0] && AimFromGrip(0, g_handPoses[0], fromGrip)) {
            g_leftAimPose = fromGrip;
            g_leftAimTracked = true;
        }
    }
    g_standingIn = false;
    {
        XrActionStateGetInfo get{XR_TYPE_ACTION_STATE_GET_INFO};
        get.action = g_squeeze;
        XrActionStateFloat squeeze{XR_TYPE_ACTION_STATE_FLOAT};
        const bool leftSqueezeRead = XR_SUCCEEDED(xrGetActionStateFloat(session, &get, &squeeze)) && squeeze.isActive;
        g_leftSqueeze = leftSqueezeRead ? squeeze.currentState : 0.0f;
        g_squeezeRead[0] = leftSqueezeRead && std::isfinite(g_leftSqueeze);
        get.action = g_calibrate;
        XrActionStateBoolean view{XR_TYPE_ACTION_STATE_BOOLEAN};
        bool down = XR_SUCCEEDED(xrGetActionStateBoolean(session, &get, &view)) && view.isActive && view.currentState;
        if (down && !g_calibrateDown)
            g_calibratePressed = true;
        g_calibrateDown = down;
        get.action = g_thumbTouch;
        XrActionStateBoolean thumb{XR_TYPE_ACTION_STATE_BOOLEAN};
        g_leftThumb = XR_SUCCEEDED(xrGetActionStateBoolean(session, &get, &thumb)) && thumb.isActive && thumb.currentState;
        // The right stick's click, whether or not BF3 has focus: held, a recenter once a hold; a fresh click with the soldier standing and the stick
        // still at its middle, a jump the moment it goes down; crouched or prone, or in a cutscene's camera, as a quick click is let go
        // (inputrules::StepClick). The stick judged by this frame's push, read here (a turning trackpad's place only while it's clicked away from its
        // middle: xrprofiles::PadTurn), and the frames' before; the stance as the last frame left it (the game's pose as read).
        get.action = g_recenter;
        XrActionStateBoolean click{XR_TYPE_ACTION_STATE_BOOLEAN};
        const bool held =
            XR_SUCCEEDED(xrGetActionStateBoolean(session, &get, &click)) && click.isActive && click.currentState;
        g_rightClickNow = held;
        const ULONGLONG now = GetTickCount64();
        {
            XrVector2f turnNow = Stick(session, g_turn);
            if (g_turnOnPad) {
                const xrprofiles::Pad pad = xrprofiles::PadTurn(turnNow.x, turnNow.y, held, kJumpStickMost);
                turnNow = {pad.x, pad.y};
            }
            inputrules::ClickIn in;
            in.nowMs = now;
            in.held = held;
            in.push = std::sqrt(turnNow.x * turnNow.x + turnNow.y * turnNow.y);
            // (On a turning trackpad only a click held in its middle counts towards the recenter: one held at its edge turns. A stick's, every one.)
            in.forRecenter = xrprofiles::HeldForRecenter(held, g_turnOnPad, in.push, kJumpStickMost);
            in.cutscene = g_qteCutscene.load(std::memory_order_relaxed);
            in.standing = stance::Standing(g_stanceState, StanceRead(g_pose), now);
            in.frameMs = g_clickFrameAt && time > g_clickFrameAt ? static_cast<float>(static_cast<double>(time - g_clickFrameAt) / 1e6) : 0.0f;
            g_clickFrameAt = time;
            const inputrules::ClickOut out = inputrules::StepClick(g_click, in);
            if (out.recenter) {
                g_recenterWanted.store(true, std::memory_order_relaxed);
                Log("Input: the right stick's click held %.1f s: the view recentered", inputrules::kRecenterHoldMs / 1000.0);
            }
            if (out.jump) {
                g_stickJumpUntil = now + inputrules::kJumpPressMs;
                if (out.late == inputrules::ClickWhy::kNone && !out.afterMs)
                    Log("Input: the right stick clicked: a jump");
                else if (out.late == inputrules::ClickWhy::kNone)
                    Log("Input: the right stick clicked: a jump, %llu ms on (the stick was moving as the click went down, still again now)", out.afterMs);
                else
                    Log("Input: the right stick clicked: a jump as it was let go, %llu ms after the press (%s: held, it recenters with no jump)", out.afterMs,
                        out.late == inputrules::ClickWhy::kNotStanding ? "crouched or prone: the game's jump stands the soldier up"
                        : out.late == inputrules::ClickWhy::kCutscene  ? "a cutscene's camera"
                                                                       : "the stick moving as the click went down");
            } else if (out.no == inputrules::ClickNo::kPushed) {
                Log("Input: the right stick clicked while pushed %.0f%% over (half or more: a crouch, prone or a turn): no jump", out.push * 100.0f);
            }
        }
        get.action = g_ads;  // the left trigger
        XrActionStateFloat trigger{XR_TYPE_ACTION_STATE_FLOAT};
        g_leftTrigger = XR_SUCCEEDED(xrGetActionStateFloat(session, &get, &trigger)) && trigger.isActive
                            ? trigger.currentState
                            : 0.0f;
        // Free hands: the right grip (it holds the gun), the right thumb on its stick and the right trigger's pull, whether or not BF3
        // has focus, as the left's are (the fire mapping below reads the same pull again, from this same sync).
        if (RightGripMade()) {
            get.action = g_squeezeRight;
            XrActionStateFloat rightSqueeze{XR_TYPE_ACTION_STATE_FLOAT};
            g_squeezeRead[1] = XR_SUCCEEDED(xrGetActionStateFloat(session, &get, &rightSqueeze)) && rightSqueeze.isActive &&
                               std::isfinite(rightSqueeze.currentState);
            g_rightSqueeze = g_squeezeRead[1] ? rightSqueeze.currentState : 0.0f;
            get.action = g_thumbTouchRight;
            XrActionStateBoolean rightThumb{XR_TYPE_ACTION_STATE_BOOLEAN};
            g_rightThumb = XR_SUCCEEDED(xrGetActionStateBoolean(session, &get, &rightThumb)) && rightThumb.isActive && rightThumb.currentState;
        } else {
            g_squeezeRead[1] = false;
            g_rightSqueeze = 0.0f;
            g_rightThumb = false;
        }
        get.action = g_fire;
        XrActionStateFloat rightTrigger{XR_TYPE_ACTION_STATE_FLOAT};
        g_rightTriggerNow = XR_SUCCEEDED(xrGetActionStateFloat(session, &get, &rightTrigger)) && rightTrigger.isActive &&
                                    std::isfinite(rightTrigger.currentState)
                                ? rightTrigger.currentState
                                : 0.0f;
        // The reach test's squeezes (line 6) and paths, each grip as just read.
        NoteReachSqueeze(0, seconds);
        NoteReachSqueeze(1, seconds);
        NoteReachPath(0, seconds);
        NoteReachPath(1, seconds);
    }

    if (!GameHasFocus()) {
        XHoldStep(g_handTracked[0], g_handTracked[1] || g_aimTracked);  // (a test's X held is cut short: ReleaseAll lets X go, nothing tapped)
        PickPressStep(g_handTracked[0], g_handTracked[1] || g_aimTracked, false);  // (a test's pick refused, said: the game isn't in front)
        ReleaseAll();
        // The game reads its pad with its window behind another (pad::GlobalInputOn: its UseGlobalGamePadInput set): the left stick walks on through
        // the pad's stick. The buttons wait for the game's window (keys and clicks go to the window in front).
        const bool behind = pad::GlobalInputOn() && config::Get().analogMove;
        if (behind) {
            const Walk walk = WalkStick(session);
            pad::SetMove(walk.x, walk.y);
        } else {
            headmove::NoteStick(false);
        }
        SayWalkBehind(behind);
        return;
    }
    SayWalkBehind(false);

    // A quick-time event's press (qte.h): a fresh squeeze of either grip presses the keys and buttons the game awaits (version 1: every prompt's, in a
    // scripted moment).
    const unsigned qteKeys = QteStep();
    // (E, Space and Left Ctrl through their mappings while their key is the mapping's own, as always with the game's default keys; on a key of
    // their own, a player's who moved use or jump, apart: QteMerged.)
    const unsigned qteMerged = QteMerged(qteKeys);
    QteKeys(qteKeys & ~qteMerged);
    g_qteMapKeys = qteMerged;
    // In a gun's seat (mountseat.h, mountgun::Quiet; only with weapon.txt "mountgun 1"): every mapping but the fire and the use button held up (the seat's quiet list: G, the
    // jump and the stick's click, the head's crouch, the sprint, the picks, the zoom), the fire by the seat's own rule.
    const bool seated = mountseat::Seated();
    // A film's pulls (weapon.txt filmtrigger, a free hands round's) work the fire button here too, by FireAlone's rules, while the stand-in holds the gun
    // with neither controller tracked and weapon.txt forceheadless 1 (the headset awake on its sensor with nobody in it, and nothing handed to it:
    // inputrules::FilmPullFocusedOff); anyone holding a controller, the right trigger's own as ever. Said as it begins and ends (once a second at most).
    const char* filmFireOff = inputrules::FilmPullFocusedOff(filmPull[0] >= 0.0f || filmPull[1] >= 0.0f, g_standIn.load(std::memory_order_relaxed),
                                                             standingInBefore, g_handTracked[1], g_aimTracked, g_handTracked[0], vr::ForceHeadless(), GameHasFocus());
    const bool filmFire = !filmFireOff;
    if (filmFire && filmPullBegins)
        FilmPullFresh();  // (a film's pull beginning, the film's pulls the fire button's: a fresh pull, as with nobody in the headset)
    {
        static bool s_filmFireWas = false;
        static ULONGLONG s_filmFireSaidAt = 0, s_shutSaidAt = 0;
        static const char* s_shutSaid = nullptr;
        const ULONGLONG at = GetTickCount64();
        if (filmFire != s_filmFireWas && (!s_filmFireSaidAt || at - s_filmFireSaidAt >= 1000)) {
            s_filmFireWas = filmFire;
            s_filmFireSaidAt = at;
            if (filmFire)
                Log("Input: a film's pulls work the fire button with the session focused (the stand-in holds the gun, neither controller tracked, "
                    "forceheadless on)");
            else
                Log("Input: the fire button the right trigger's again (a film's pulls with the session focused: %s)", filmFireOff);
        }
        // A film's trigger pulled here that works nothing (the way shut for another reason than no pull): said once a reason, again after 10 s of it, so a
        // film that forgot forceheadless 1 says so.
        if (filmFireOff && (filmPull[0] >= 0.6f || filmPull[1] >= 0.6f) && (filmFireOff != s_shutSaid || at - s_shutSaidAt >= 10000)) {
            s_shutSaid = filmFireOff;
            s_shutSaidAt = at;
            Log("Input: a film's trigger pulled with the session focused works nothing: %s", filmFireOff);
        }
    }
    bool bAsRead = false;  // B (the crouch mapping's own button) as read this frame, before any rule's use of it: the pause menu's (pausemenu.h)
    for (Mapping& m : g_buttons) {
        XrActionStateGetInfo get{XR_TYPE_ACTION_STATE_GET_INFO};
        get.action = *m.action;
        bool down = false;
        if (m.analog) {
            // A little hysteresis so a trigger resting near the threshold doesn't chatter.
            XrActionStateFloat state{XR_TYPE_ACTION_STATE_FLOAT};
            const bool active = XR_SUCCEEDED(xrGetActionStateFloat(session, &get, &state)) && state.isActive;
            // (The fire mapping's by its own press with the knife's tap left out: a tap never makes a trigger resting under 0.6 its own press.)
            if (active)
                down = m.action == &g_fire ? knifeprompt::TriggerDown(state.currentState, m.down, g_fireTapAlone)
                                           : state.currentState > (m.down ? 0.4f : 0.6f);
            if (m.action == &g_fire)  // the glove's trigger finger follows it (skin.cpp)
                g_rightTrigger.store(active ? state.currentState : 0.0f, std::memory_order_relaxed);
        } else {
            XrActionStateBoolean state{XR_TYPE_ACTION_STATE_BOOLEAN};
            down = XR_SUCCEEDED(xrGetActionStateBoolean(session, &get, &state)) && state.isActive &&
                   state.currentState;
        }
        if (m.action == &g_crouch)
            bAsRead = down;
        if (m.action == &g_jump) {
            AAsX(down, seated);  // (the right A, read through the jump action: X's with the gun in the right hand by its pistol grip on the Touch and the
            down = false;        // Index, otherwise nothing; never the jump's: the jump mapping's down is set below from the right stick's click alone)
        }
        bool knifeDown = false;
        if (m.action == &g_fire && filmFire) {
            // (A film's pulls with the session focused: FireAlone's rules, in a gun's seat the seat's own: FilmFireDown. The knife's tap waits meanwhile:
            // the stand-in holds a gun.)
            down = FilmFireDown(m, filmPull);
        } else if (m.action == &g_fire && seated) {
            // (Either trigger, its grip squeezed: mountgun::FireStep. Nothing of the held guns' rules applies to the seat's gun, nor the knife's: no
            // knife is up in a seat.)
            const float trigger[2] = {g_leftTrigger, g_rightTrigger.load(std::memory_order_relaxed)}, squeeze[2] = {g_leftSqueeze, g_rightSqueeze};
            down = mountseat::FireDown(trigger, squeeze);
        } else if (m.action == &g_fire) {  // (the grenade launcher's shot, the hand on the rifle's pistol grip, what holds it off or stops it)
            down = FireButton(m, down, g_leftTrigger, g_rightTrigger.load(std::memory_order_relaxed));
            // A prompt on the game's Fire with the knife up (knifeprompt.h): the trigger's own press as it is, and either grip's squeeze taps the same
            // button.
            knifeDown = KnifeStep(down) && !down;
            if (knifeDown)
                down = true;
        }
        // The left trigger is aim down sights, unless the grip is held with it: a fist. With free
        // hands the scope is looked through by holding the gun up to the eye, and the trigger
        // works the charging handle (reload.cpp) and curls the glove's index finger (user,
        // 2026-10-30).
        if (down && m.action == &g_ads && (hands::On() || g_leftSqueeze > 0.5f))
            down = false;
        // weapon.txt "zoom 1": the game's zoom held (the Stinger locks only zoomed; a test before
        // raising the tube to the eye does it, 2026-10-31).
        if (m.action == &g_ads && (g_holdZoom.load(std::memory_order_relaxed) || skin::LauncherZoomWanted()))
            down = true;
        if (seated && m.action != &g_fire && m.action != &g_use)
            down = false;
        if (m.action == &g_sprint && down)
            g_sprintAt = GetTickCount64();
        if (m.action == &g_sprint)
            g_sprintDownNow = down;  // (the stance's belief: the game stands the soldier only for a sprint with the stick forward, stance.h)
        // B crouches no more (the user, 2026-11-05: the right stick does, UpdateStance); a real crouch still holds the game's crouch-and-hold (Left Ctrl,
        // headmove.h), begun only from standing (not over the stick's: a bow when prone would bring the soldier up to a crouch) and only while the stick asks
        // for nothing (with it down the game takes no X); once held, held on whatever the game's pose shows (it's this key's own crouch). The stick's own
        // crouch holds it too at a prompt on it (stance::ClutchHeld: Uprising's CROUCH, held 1.0 s); the head's begins only 0.1 s after that let go (a new
        // press the game sees, not the stick's key carried on). In a gun's seat neither (Left Ctrl is the seat's: mountgun::Quiet, held up as above).
        bool clutchKey = false;
        if (m.action == &g_crouch) {
            // (B itself, as read: the knife's and the claymore's slots, slotkeys.h. In a gun's seat B is quiet as the other weapon keys are,
            // mountgun::kWeaponKeys: a press there let go, never a tap; B's own press is held up above by then.)
            if (mountseat::Quiet(mountgun::kWeaponKeys))
                slotkeys::Stop(g_slotKeys);
            else
                SlotKeysStep(down);
            clutchKey = !seated && stance::ClutchHeld(g_stanceState);
            const ULONGLONG at = GetTickCount64();
            // (Held on only if the head's own key was down last frame: the mapping's key as last left, m.down, which everything let go lets go too
            // (ReleaseAll), and not the stick's. Picked by g_headCrouchDown, which only this loop writes, a let-go left it down: the controllers back
            // with the head still low, a soldier the game had laid prone meanwhile was brought up to a crouch at once (the recheck of 76a4ba2).)
            const bool headWas = m.down && !g_crouchForClutch;
            if (!clutchKey && g_crouchForClutch)
                g_clutchUpAt = at;
            g_crouchForClutch = clutchKey;
            const bool head = !seated && headmove::CrouchWanted() && (headWas ? stance::HeadMayHold(g_stanceState)
                                                                              : stance::HeadMayStart(g_stanceState) && at - g_clutchUpAt >= 100);
            down = head || clutchKey;
            // (Not pressed while the pause menu's Escape is down, 0.1 s at most, when the crouch key is Ctrl or Alt: going down with it, it made Ctrl+Esc,
            // Windows' Start menu over the game. Down already, no Escape is sent: pausemenu.h's Modifier.)
            if (down && !m.down && pausemenu::EscapeDown(g_pause) && pausemenu::Modifier(KeyNow(kScanCtrl).dik))
                down = false;
        }
        if (m.action == &g_jump)
            down = ejectkey::JumpMappingDown(GetTickCount64() < g_stickJumpUntil, seated);  // (the right stick's short click, never in a seat; A never)
        if (m.action == &g_jump)
            g_jumpDownNow = down;  // (the stance's belief: a jump stands the soldier up, stance.h)
        // The weapon's pick, at its press (PickAsked: a press long enough to take, the way back known for Y and Touch's button; none while the gun lies
        // on the ground or flies into a hand, the left's too: free hands draw it there only while it's the game's weapon, and put away at its place,
        // holsters' hands::GunStowed, it may be picked: a pick then goes into the right hand, Pick). Its slot by slotkeys.h's rules (LauncherSlot).
        if (m.action == &g_selectLauncher || m.action == &g_selectRifle || m.action == &g_selectSwap) {
            if (down && !m.down)
                PickAsked(m.action == &g_selectLauncher ? PickAsk::kLauncher : m.action == &g_selectRifle ? PickAsk::kRifle : PickAsk::kSwap);
            m.down = down;
            continue;
        }
        if (m.action == &g_use) {
            const ULONGLONG since = GetTickCount64();
            if (!down) {
                g_useSince = 0;
                g_useSwapped = false;
            } else if (!g_useSince) {
                g_useSince = since;
            } else if (!g_useSwapped && since - g_useSince >= kHoldToSwap && seated) {
                g_useSwapped = true;  // (once a hold: in a gun's seat Y held picks nothing, the keys would select the vehicle's weapons)
            } else if (!g_useSwapped && since - g_useSince >= kHoldToSwap) {
                g_useSwapped = true;  // (once a hold; the gun on the ground refused there, as the picks above)
                PickAsked(PickAsk::kY);
            }
        }
        // (A hand's use of a prompt on the interact key where the game's own use isn't as read: the use button's own E held a moment, the player's key
        // for use: TapPromptKey. After Y held's rule above, which never sees it.)
        const bool useTap = m.action == &g_use && GetTickCount64() < g_useTapUntil;
        const char* const useWho = g_useTapByClick ? "a free hand's click (the grip as the use key)" : "a hand's use of a prompt";
        if (useTap)
            down = true;
        const bool qteDown = QteButton(m, qteMerged);
        if (qteDown)  // (past every rule of play above: the moment is the game's, and it's let go the frame the press ends)
            down = true;
        if (down != m.down) {
            const bool film = filmFire && m.action == &g_fire && !qteDown;
            const Sender who(qteDown ? "the grips' quick-time press"
                             : film  ? "a film round's trigger"
                             : knifeDown ? (g_knifeTapBySwing ? "a swing of the knife's hand" : "the grips' tap at the knife's prompt")
                             : useTap    ? useWho
                                         : MappingWho(m));
            Press(m, down);
            m.down = down;
            if (film)
                SayFilmFire(down);  // (as FireAlone says its own)
        }
        if (m.action == &g_fire)
            g_fireTapAlone = knifeDown && !qteDown;  // (down by the knife's tap alone: the trigger's press point stays 0.6 next frame)
        if (m.action == &g_crouch)
            g_headCrouchDown = m.down && !clutchKey;  // (the head's crouch-and-hold down: the stick's change waits for it to be let go, stance.h; not the
                                                      // stick's own, which stance.h keeps itself)
    }
    // weapon.txt "pickpress": a test's pick through the buttons' own (PickAsked), only with neither controller tracked (this frame's own read).
    PickPressStep(g_handTracked[0], g_handTracked[1] || g_aimTracked, seated);

    if (g_selectScan && GetTickCount64() >= g_selectUntil) {
        SendKey(g_selectScan, false);
        g_selectScan = 0;
    }
    PauseStep(bAsRead);  // (B held 1.5 s: the game's pause menu)

    XrActionStateGetInfo getX{XR_TYPE_ACTION_STATE_GET_INFO};
    getX.action = g_reload;
    XrActionStateBoolean xState{XR_TYPE_ACTION_STATE_BOOLEAN};
    bool x = (XR_SUCCEEDED(xrGetActionStateBoolean(session, &getX, &xState)) && xState.isActive &&
              xState.currentState) ||
             g_aPressNow;  // (the right A while it's X's: AAsX, A read through the jump action above; a real X as X itself is)
    ULONGLONG now = GetTickCount64();
    // A test's X held (weapon.txt xhold): X as read, only with neither controller tracked (this frame's own read: the stand-in's hand comes after Sync).
    // Cut short after it held X, with no real X down: let go with nothing tapped (inputrules::XHoldDrops; refused at its first step, X is XButton's).
    const inputrules::XHoldOut testX = XHoldStep(g_handTracked[0], g_handTracked[1] || g_aimTracked);
    if (inputrules::XHoldDrops(testX, g_xDown, x))
        DropTestX();
    x = x || testX.down;
    // The Frame's left D-pad right (or a test round's): X itself while it counts (DpadAsX), then X's own tap, hold and let-go (XButton).
    {
        bool dpad = false;
        if (g_ejectLeft != XR_NULL_HANDLE) {
            XrActionStateGetInfo getE{XR_TYPE_ACTION_STATE_GET_INFO};
            getE.action = g_ejectLeft;
            XrActionStateBoolean eState{XR_TYPE_ACTION_STATE_BOOLEAN};
            dpad = XR_SUCCEEDED(xrGetActionStateBoolean(session, &getE, &eState)) && eState.isActive && eState.currentState;
        }
        // (In a gun's seat neither: no magazine out, no R. mountgun::Quiet's reload key.)
        const bool quiet = mountseat::Quiet(mountgun::kReloadKey);
        x = DpadAsX(!quiet && (dpad || hands::ScriptEject()), !quiet && x, now);
    }
    XButton(x, now);
    if (testX.down)
        g_scriptX = g_xDown;  // (the session out of focus mid-hold: its branch keeps X's state, as a test round's D-pad press)

    // The left stick walks where the head faces (user, 2026-10-30: not where the gun points), into the game as a controller's left stick (pad.cpp),
    // or as W/A/S/D. In a climb on the stick (the game reads its Throttle: QteStep's g_climbNow) its own forward goes in unturned, and the head walks
    // nothing (WalkStick: inputrules::GameMove).
    const Walk walk = WalkStick(session);
    const inputrules::MoveOut& mo = walk.mo;
    const float gameX = walk.x, gameY = walk.y;
    // The keys when the game isn't reading the stick (pad.cpp); none with another window in front, which they'd
    // type into (any held one is let go).
    const bool focus = GameHasFocus();
    const bool analog = config::Get().analogMove && focus && pad::SetMove(gameX, gameY);
    const bool keys = focus && !analog;
    bool want[4] = {keys && mo.y > 0.5f, keys && mo.y < -0.5f, keys && mo.x < -0.5f, keys && mo.x > 0.5f};
    NoteClimb(mo, gameY, analog, g_moveTurn);
    for (int i = 0; i < 4; ++i) {
        if (want[i] != g_moveKeys[i].down) {
            SendKey(g_moveKeys[i].scan, want[i]);
            g_moveKeys[i].down = want[i];
        }
    }
    // The forward the game's given (its throttle: the sprint stands the soldier only with it over half): the stick's, or W's whole.
    g_forwardNow = analog ? gameY : want[0] ? 1.0f : want[1] ? -1.0f : 0.0f;

    XrVector2f rightStick = Stick(session, g_turn);
    if (g_turnOnPad) {  // (a trackpad's place only while it's clicked away from its middle: xrprofiles::PadTurn)
        const xrprofiles::Pad pad = xrprofiles::PadTurn(rightStick.x, rightStick.y, g_rightClickNow, kJumpStickMost);
        rightStick = {pad.x, pad.y};
    }
    g_stickTurn = rightStick.x;  // turned in UpdateTurn
    // In a gun's seat the stick's down and up do nothing (the level locks the stance, and X is the seat's countermeasures): taken as a cutscene's, a change
    // under way given up, nothing pressed. In a vehicle's seat the player controls the same (mountseat::InVehicle, by seatfix: the Humvee's seat by default; the stance
    // isn't read there, and X is a vehicle's countermeasures: the jet's, a tank's).
    const bool stanceQuiet = mountseat::Quiet(mountgun::kStance) || mountseat::InVehicle();
    UpdateStance(stanceQuiet ? XrVector2f{0.0f, 0.0f} : rightStick, g_qteCutscene.load(std::memory_order_relaxed) || stanceQuiet,
                 g_qteTurn.load(std::memory_order_relaxed));
}

// The player's soldier on foot as this frame's pose read has it (input::OnFoot): 1 its object a ClientSoldierEntity (its pose read, or its vtable as read
// with its physics or data not), 0 another object or not readable (a vehicle's or a gun's seat: "the player's soldier pointer isn't a
// ClientSoldierEntity", Swordbreaker's truck at its climb-in, 2026-11-26 03:30:48), -1 not known (the pose's code not as read this run, not looked at yet,
// no soldier: a menu, a load, a death).
int OnFootOf() {
    if (g_poseProved == PoseProved::kYes && g_poseSeated)
        return 0;  // (a vehicle's seat, by the seat's reader: WatchPoseFrame)
    if (g_poseProved != PoseProved::kYes || !g_pose.soldier)
        return -1;
    if (g_pose.ok)
        return 1;
    switch (g_pose.miss) {
    case poseread::Miss::kSoldierType: return 0;
    case poseread::Miss::kNoSoldier: return -1;
    default: return 1;
    }
}

void WatchPose() {
    WatchPoseFrame();
    g_onFootNow.store(OnFootOf(), std::memory_order_relaxed);
    // (The player's own character whenever its physics was read and proved by its vtable, its poses read or not (Miss::kValues, kData): the knife's
    // real swing passes it by; 0 with no soldier or no physics, and the swing then strikes no character: knifestrike.h's kSelfUnknown.)
    g_playerPhysics.store(g_pose.physics, std::memory_order_relaxed);
}

int OnFoot() {
    return g_onFootNow.load(std::memory_order_relaxed);
}

uint32_t PlayerPhysics() {
    return g_playerPhysics.load(std::memory_order_relaxed);
}

float KnifeSwingSpeed() {
    return knifeswing::ClampOn(g_knifeSwingOn.load(std::memory_order_relaxed));
}

void SetScripted(bool cutscene, bool turn, bool turnArmed) {
    g_qteCutscene.store(cutscene, std::memory_order_relaxed);
    g_qteTurn.store(turn, std::memory_order_relaxed);
    g_qteTurnArmed.store(turnArmed, std::memory_order_relaxed);
}

bool QteOwns(int hand) {
    return (hand == 0 || hand == 1) && g_qteOwnsNow[hand].load(std::memory_order_relaxed);
}

bool QteKeyInPlay() {
    return g_qteKeyInPlayNow.load(std::memory_order_relaxed);
}

bool QteFightLive() {
    return g_qteFightNow.load(std::memory_order_relaxed);
}

bool QteAnyLive() {
    return g_qteAnyLiveNow.load(std::memory_order_relaxed);
}

bool InCutscene() {
    return g_qteCutscene.load(std::memory_order_relaxed);
}

void SetQte(int version) {
    version = version < 0 ? 0 : version > 2 ? 2 : version;
    if (g_qteVersion.exchange(version) != version)
        Log("QTE: %s", version == 2   ? "a fresh squeeze of either grip presses exactly what the game's quick-time events await (weapon.txt qte 2, the default)"
                       : version == 1 ? "in a scripted moment a fresh squeeze of either grip holds down every key a quick-time event may name (weapon.txt qte 1)"
                                      : "the grips answer no quick-time events (weapon.txt qte 0)");
}

void SetQteMash(bool on) {
    if (g_qteMash.exchange(on) != on)
        Log("QTE: a tapped key is %s (weapon.txt qtemash %d)", on ? "tapped again every 130 ms while the grip stays squeezed" : "tapped once a squeeze", on ? 1 : 0);
}

void SetQteGrips(bool on) {
    if (g_qteGrips.exchange(on) != on)
        Log("QTE: %s", on ? "the quick-time grips' rules of 2026-12-02 on (weapon.txt qtegrips 1): play's own keys riding along in a scripted moment (a fire "
                            "check's Fire) never pressed by the grips, a grip held from before pressing the event's own key; a grip the event owns set free "
                            "once its hand has been lost a second, or while lost with the event over; the trigger list read on with the headset out of "
                            "focus; a prompt's squeeze refused for being the event's said"
                          : "the quick-time grips' rules as before 2026-12-02 (weapon.txt qtegrips 0, the default)");
}

bool QteGrips() {
    return g_qteGrips.load(std::memory_order_relaxed);
}

void SetQteFight(bool on) {
    if (g_qteFight.exchange(on) != on)
        Log("QTE: %s", on ? "a fist fight's open prompt is read from its gates and its one key pressed (weapon.txt qtefight 1, the default)"
                          : "the fights' prompts not read (weapon.txt qtefight 0): a fist fight's six quick-time triggers press nothing");
}

void SetKnifePrompt(bool on) {
    if (g_knifeOn.exchange(on) != on)
        Log("Knife: %s", on ? "a prompt on the game's Fire with the knife up: the trigger, or either grip (weapon.txt knifeprompt 1, the default)"
                            : "a prompt on the game's Fire: the trigger alone (weapon.txt knifeprompt 0)");
}

void StartKnifeTest(float seconds, bool heldThroughout, bool bySwing) {
    if (!(seconds > 0.0f)) {
        g_knifeTestUntil.store(0, std::memory_order_relaxed);
        g_knifeTestHeld.store(false, std::memory_order_relaxed);
        g_knifeTestSwing.store(false, std::memory_order_relaxed);
        return;
    }
    if (bySwing)
        heldThroughout = false;
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG held = static_cast<ULONGLONG>(std::fmin(seconds, 900.0f) * 1000.0f);
    // (A test going on in the same way stays as it is through weapon.txt's next reads, each of which comes here: only its end moves on. A held grip let
    // go 0.3 s at a read would be a fresh squeeze for a prompt then up, and prove nothing of a grip held.)
    const bool goingOn = now < g_knifeTestUntil.load(std::memory_order_relaxed) &&
                         g_knifeTestHeld.load(std::memory_order_relaxed) == heldThroughout && g_knifeTestSwing.load(std::memory_order_relaxed) == bySwing;
    g_knifeTestHeld.store(heldThroughout, std::memory_order_relaxed);
    g_knifeTestSwing.store(bySwing, std::memory_order_relaxed);
    if (!goingOn)
        g_knifeTestFrom.store(now + knifeprompt::kTestAfter, std::memory_order_relaxed);  // (a new test: KnifeTestGrip starts its grip afresh)
    g_knifeTestUntil.store(now + knifeprompt::kTestAfter + held + knifeprompt::kTestEnd, std::memory_order_relaxed);
    if (goingOn)
        return;
    if (bySwing)
        Log("Knife test: for %.1f s a test swing of the right hand (3.0 m/s) instead of a grip: 0.3 s after a prompt on Fire may be answered (once a "
            "prompt), and every 1.5 s with the knife up and no such prompt (weapon.txt knifeswing %d)",
            static_cast<double>(held) / 1000.0, g_knifeSwingMode.load(std::memory_order_relaxed));
    else if (heldThroughout)
        Log("Knife test: for %.1f s the left grip held throughout from 0.3 s on, as a player holding it (a prompt on Fire that comes up after: taken as "
            "held, its tap 0.15 s on, once)",
            static_cast<double>(held) / 1000.0);
    else
        Log("Knife test: for %.1f s the left grip as let go, and squeezed from 0.3 s after the grips may answer a prompt on Fire until they may not",
            static_cast<double>(held) / 1000.0);
}

void SetSlotKeys(bool on) {
    if (g_slotKeysOn.exchange(on) != on)
        Log("Input: B %s", on ? "tapped takes the knife out, held 0.7 s the claymore; again, the gun back (weapon.txt slotkeys 1)"
                              : "does nothing (weapon.txt slotkeys 0, the default)");
}

void SetPauseButton(bool on) {
    if (g_pauseOn.exchange(on) != on)
        Log("Input: B held %.1f s %s", pausemenu::kHoldMs / 1000.0,
            on ? "opens the game's pause menu (Escape; held again, closes it), never in a quick-time event, at a prompt, in a scripted scene or with Ctrl "
                 "down, the real crouch's (weapon.txt pausebutton 1, the default)"
               : "does nothing (weapon.txt pausebutton 0): Escape on the keyboard opens the game's pause menu");
}

void SetKnifeSwing(int mode, float metresPerSecond) {
    mode = mode < knifeswing::kModeOff ? knifeswing::kModeOff : mode > knifeswing::kModeAll ? knifeswing::kModeAll : mode;
    const float on = knifeswing::ClampOn(metresPerSecond);
    const int modeWas = g_knifeSwingMode.exchange(mode);
    const float onWas = g_knifeSwingOn.exchange(on);
    if (modeWas == mode && onWas == on)
        return;
    if (mode == knifeswing::kModeOff)
        Log("Knife: a swing presses nothing (weapon.txt knifeswing 0, the default): the trigger and the grips as ever");
    else
        Log("Knife: a swing of the knife's hand past %.1f m/s (the controller's own speed, a straight path of 8 cm in 0.12 s, once a swing, the knife up "
            "0.5 s first) %s (weapon.txt knifeswing %d); each move of that hand said as it ends",
            static_cast<double>(on),
            mode == knifeswing::kModePrompts ? "answers the prompts on Fire as a grip's squeeze does"
                                             : "answers the prompts on Fire, and presses the knife's own attack (its Fire) in play",
            mode);
}

bool KnifeKey(int key, int slot, bool toKnife, const char* what) {
    const WORD scan = slotkeys::ScanOfKey(key);
    const char* why = !scan                              ? "no key for it"
                      : !GameHasFocus()                  ? "bf3 isn't in front"
                      : g_m320Shot != M320Shot::kIdle    ? "the grenade launcher's shot is under way"
                                                         : nullptr;
    if (!what)
        what = toKnife ? "the knife at its holster" : "the knife's put-back";
    if (why) {
        Log("Input: key %d for %s (slot %d) not sent: %s", key, what, slot, why);
        return false;
    }
    HoldSelect(scan);
    if (!toKnife)
        g_toLauncher = slot == 0;  // (as holsters' SelectSlot: Y held's next toggle from this gun)
    Log("Input: key %d held for %s (slot %d: %s, the game's own switch)", key, what, slot, toKnife ? "the knife" : "the gun");
    return true;
}

unsigned long long KnifeKeyAt() {
    return g_knifeKeyAt.load(std::memory_order_relaxed);
}

bool KnifePromptLive() {
    return g_knife.live;
}

bool PickBusy() {
    return g_selectScan != 0 || g_m320Shot != M320Shot::kIdle;
}

bool QteKeyAwaited() {
    return g_qteAwaitedNow;
}

void StartQteTest(float seconds, bool heldThroughout) {
    if (!(seconds > 0.0f)) {
        g_qteTestUntil.store(0, std::memory_order_relaxed);
        g_qteTestHeld.store(false, std::memory_order_relaxed);
        return;
    }
    const ULONGLONG now = GetTickCount64();
    const bool second = g_qteVersion.load(std::memory_order_relaxed) == 2;  // (its test only squeezes while a key is awaited: a whole level's worth allowed)
    const ULONGLONG held = static_cast<ULONGLONG>(std::fmin(seconds, second ? 900.0f : 30.0f) * 1000.0f);
    // (A held test going on stays held through weapon.txt's next reads, each of which comes here: only its end moves on. Let go 0.3 s at every read,
    // it would be a fresh squeeze again for any prompt then opening, and prove nothing of a grip held.)
    const bool goingOn = heldThroughout && g_qteTestHeld.load(std::memory_order_relaxed) && now < g_qteTestUntil.load(std::memory_order_relaxed);
    g_qteTestHeld.store(heldThroughout, std::memory_order_relaxed);  // (version 2's alone: version 1's test grip is held throughout anyway)
    if (!goingOn)
        g_qteTestFrom.store(now + 300, std::memory_order_relaxed);
    g_qteTestUntil.store(now + 300 + held + 200, std::memory_order_relaxed);
    if (goingOn)
        return;
    if (second && heldThroughout)
        Log("QTE test: for %.1f s the left grip held throughout from 0.3 s on, whatever the game awaits and between its prompts too, as a player holding it "
            "(version 2: a grip squeezed already presses a fight's prompt at once, a single quick-time event's in a scripted moment 0.1 s on)",
            static_cast<double>(held) / 1000.0);
    else if (second)
        Log("QTE test: for %.1f s the left grip as let go, and squeezed from 0.3 s after the game awaits a key until it awaits none (version 2)",
            static_cast<double>(held) / 1000.0);
    else
        Log("QTE test: the left grip as let go for 0.3 s, then squeezed %.1f s (it presses only in a scripted moment)", static_cast<double>(held) / 1000.0);
}

void LetGo(bool lost) {
    // (The stick's crouch-and-hold kept with bf3 in front while the session can come back: let go, the soldier stands. Never once it's lost for good:
    // Sync never runs again, and Left Ctrl stayed down for the rest of the run, every key Ctrl's, and after bf3's end: stance::KeepClutch. Lost for
    // good by its event (g_failed, the caller's lost) or by a call's result with none (xrSyncActions' here; xrWaitFrame's, xrBeginFrame's and, with
    // the session stopped, xrPollEvent's in xr_runtime.cpp's lost). Kept, its own ends still watched: WatchClutch.)
    ReleaseAll(stance::KeepClutch(g_stanceState, GameHasFocus(), lost || g_xrLoss.lost));
    WatchClutch();
    g_focused = false;  // (Sync isn't running: no buzz)
    KeepButtonsUp();    // (as Sync would: its lone releases go on while it doesn't run)
    KeepKeysUp();
}

void LetGoAtExit() {
    // Every key and mouse button the mod has down for the game let go as bf3's process ends (dllmain.cpp's DLL_PROCESS_DETACH; no teardown otherwise)
    // or crashes (dllmain.cpp's crash filter, before the crash is handed on: Windows' report and a kill run no DLL_PROCESS_DETACH; a kill's, the
    // injector's once bf3 is gone): Windows keeps an injected key down after the process is gone, and the crouch mapping's Left Ctrl may be held for
    // minutes (the stick's crouch-and-hold kept with the headset off). The keys from SendKey's own record (heldkeys.h: every key it sent down and not up,
    // as it went, the player's own for its action: the mappings', the walking keys, reload, the picks, the grenade launcher's reload, the stick's crouch
    // and prone, the quick-time keys; before, the crouch mapping's Left Ctrl and the stick's X or Z alone), each with its extended flag as it went down;
    // each mouse button SendMouseButton has down or whose release Windows refused. Only what is down; plain SendInput (no lines, no guard, no record
    // changed: the process is ending). From here nothing of the mod's goes down again (g_keysClosed: SendKey's and SendMouseButton's presses), so a
    // crash's other threads, running on till the process ends, leave nothing pressed after it; KeysBack for a crash the game played on from.
    g_keysClosed.store(true, std::memory_order_relaxed);
    heldkeys::ForEachDown(g_keysDown, [](uint8_t dik) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wScan = keybind::ScanOf(dik);
        in.ki.dwFlags = KEYEVENTF_SCANCODE | (keybind::Extended(dik) ? KEYEVENTF_EXTENDEDKEY : 0) | KEYEVENTF_KEYUP;
        SendInput(1, &in, sizeof(in));
    });
    for (int b = 0; b < 2; ++b) {
        if (!g_mouseDown[b] && !g_upRefused[b])
            continue;
        INPUT in{};
        in.type = INPUT_MOUSE;
        in.mi.dwFlags = b == 0 ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_RIGHTUP;
        SendInput(1, &in, sizeof(in));
    }
}

void KeysBack() {
    g_keysClosed.store(false, std::memory_order_relaxed);
}

void StartTurnTest() {
    g_turnTestFrames = 216;  // 3 s at 72 Hz
    Log("Turn test: 3 s of the stick held right");
}

void UpdateTurn(bool direct) {
    float x = GameHasFocus() ? g_stickTurn : 0.0f;
    if (g_turnTestFrames > 0 && GameHasFocus()) {
        --g_turnTestFrames;
        x = 1.0f;
    }
    // The seat's rule on today's (mountgun::RouteStick, tested in tools/mountguntest.cpp q3): in a gun's seat the stick is always taken directly, never
    // sent as mouse X by the turn thread, since the mouse's X turns the ring there (the mounted gun's review: with the look's writes quiet, today's rule
    // alone would have sent it to the mouse). On foot and in every other seat exactly today's.
    const mountgun::StickRoute route = mountgun::RouteStick(mountseat::State(), direct, x);
    SetMouseTurn(route.mouse);
    g_directTurn = route.turn;
    if (route.direct && TurnAmount(x) > 0.0f)
        NoteTurning();
}

void SetMoveTurn(float radians) {
    g_moveTurn = radians;
}

bool TakeRecenter() {
    return g_recenterWanted.exchange(false, std::memory_order_relaxed);
}

float TakeTurn() {
    const double now = NowMs();
    double elapsed = now - g_lastTake;
    g_lastTake = now;
    if (elapsed < 0.0 || elapsed > 50.0)
        elapsed = 1000.0 / 72.0;  // after a pause, one frame's worth
    const float once = -g_turnBy.exchange(0.0f) * 0.01745329f;  // weapon.txt "turnby", on top of the stick's
    const float amount = TurnAmount(g_directTurn);
    if (amount == 0.0f)
        return once;
    // Left is positive; the stick to the right turns right.
    const float radians = amount * config::Get().turnDegrees * 0.01745329f * static_cast<float>(elapsed / 1000.0);
    return (g_directTurn > 0.0f ? -radians : radians) + once;
}

void TurnBy(float degrees) {
    g_turnBy.store(degrees);
    Log("Turn test: the view turned %.0f degrees %s at once", std::fabs(degrees), degrees < 0.0f ? "left" : "right");
}

void NoteTurnStep(int which, float yaw) {
    constexpr float kPi = 3.14159265f;
    if (which < 0 || which > 1)
        return;
    TurnSteps& t = g_turnSteps[which];
    if (t.haveLast && TurningSteadily()) {
        float step = yaw - t.lastYaw;
        if (step > kPi)
            step -= 2.0f * kPi;
        else if (step < -kPi)
            step += 2.0f * kPi;
        t.steps.push_back(std::fabs(step) * 57.29578f);
        t.net += step * 57.29578f;
    }
    t.lastYaw = yaw;
    t.haveLast = true;
    ULONGLONG now = GetTickCount64();
    if (now - t.lastLog < 1000)
        return;
    t.lastLog = now;
    if (t.steps.empty())
        return;
    std::vector<float> sorted = t.steps;
    std::sort(sorted.begin(), sorted.end());
    const float median = sorted[sorted.size() / 2];
    int none = 0, doubled = 0;
    for (float s : t.steps) {
        none += s < 0.25f * median;
        doubled += s > 1.75f * median;
    }
    Log("Turn (%s): %zu frames turning; the yaw moved %.3f degrees a frame (median), %.3f to %.3f; %d frames "
        "without a step, %d with a double one; net %+.1f degrees",
        t.name, t.steps.size(), median, sorted.front(), sorted.back(), none, doubled, t.net);
    if (none || doubled || sorted.back() > 1.25f * median || sorted.front() < 0.75f * median) {
        char text[512];
        int used = 0;
        for (size_t i = 0; i < t.steps.size() && i < 48 && used < 480; ++i)
            used += snprintf(text + used, sizeof(text) - used, " %.2f", t.steps[i]);
        Log("Turn (%s): steps%s", t.name, text);
    }
    t.steps.clear();
    t.net = 0.0f;
}

bool AimPose(XrPosef& out) {
    if (!g_aimTracked)
        return false;
    out = g_aimPose;
    return true;
}

bool KnifeAimPose(XrPosef& out) {
    if (!g_leftAimTracked || hands::KnifeHand() != 0)
        return false;
    out = g_leftAimPose;
    return true;
}

float LeftSqueeze() {
    return g_leftSqueeze;
}

float LeftTrigger() {
    return g_leftTrigger;
}

bool LeftThumbOnStick() {
    return g_leftThumb;
}

float Squeeze(int hand) {
    return hand == 0 ? g_leftSqueeze : hand == 1 ? g_rightSqueeze : 0.0f;
}

bool SqueezeRead(int hand) {
    return hand >= 0 && hand < 2 && g_squeezeRead[hand];
}

float Trigger(int hand) {
    return hand == 0 ? g_leftTrigger : hand == 1 ? g_rightTriggerNow : 0.0f;
}

bool ThumbOnStick(int hand) {
    return hand == 0 ? g_leftThumb : hand == 1 && g_rightThumb;
}

bool AimFromGrip(int hand, const XrPosef& grip, XrPosef& aim) {
    if (hand < 0 || hand > 1 || !g_haveAimToGrip)
        return false;
    // The grip in the aim's frame, the right controller's as learned; the left's its mirror image across x (q (x, -y, -z, w),
    // p (-x, y, z)), exact for mirror-image controllers. Then aim = grip with that taken back off.
    XrPosef a = g_aimToGrip;
    if (hand == 0) {
        a.orientation.y = -a.orientation.y, a.orientation.z = -a.orientation.z;
        a.position.x = -a.position.x;
    }
    XrQuaternionf q = Mul(grip.orientation, Conjugate(a.orientation));
    const float length = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    if (!std::isfinite(length) || length < 1e-6f)
        return false;
    q = {q.x / length, q.y / length, q.z / length, q.w / length};
    const XrVector3f back = Rotate(q, a.position);
    const XrVector3f p{grip.position.x - back.x, grip.position.y - back.y, grip.position.z - back.z};
    if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))
        return false;
    aim.orientation = q;
    aim.position = p;
    return true;
}

unsigned long long GameReloadSince() {
    if (g_rDown)
        return 0;
    return g_rLetGoAt ? GetTickCount64() - g_rLetGoAt : ~0ULL;
}

unsigned long long PickupRSince() {
    if (g_rDown && g_rForPickup)
        return 0;
    return g_pickupRLetGoAt ? GetTickCount64() - g_pickupRLetGoAt : ~0ULL;
}

unsigned long long PromptRSince() {
    return g_promptRAt ? GetTickCount64() - g_promptRAt : ~0ULL;
}

bool TakeCalibratePress() {
    bool pressed = g_calibratePressed;
    g_calibratePressed = false;
    return pressed;
}

bool HandSettled(int hand) {
    if (hand < 0 || hand > 1 || !g_handTracked[hand])
        return false;
    if (!g_steadyHands.load(std::memory_order_relaxed))
        return true;
    const SteadyState& s = g_steady[hand];
    // (A jump taken out counts for its first kJumpConfirmFrames, while it may still be put back as a real move; its fade after, which takes over a
    // second to end from 10 cm, follows the hand's own reading the whole way and doesn't.)
    return s.have && !s.gap && !(s.off && s.sinceJump < kJumpConfirmFrames);
}

bool HandPose(int hand, XrPosef& out) {
    if (hand < 0 || hand > 1 || !g_handTracked[hand])
        return false;
    out = g_handPoses[hand];
    return true;
}

bool TrackingOf(int hand, tracking::Record& out) {
    if (hand < 0 || hand > 1)
        return false;
    out = g_track[hand];
    return true;
}

// Holsters' key (hands.cpp, a draw from another slot's place and its key again): held as a pick's is (HoldSelect: 0.3 s, ammo::Picked told), let go
// by Sync (or ReleaseAll, UpdateM320) as a pick's is. Not a pick of the user's: LastPickAt doesn't move. Never into another window than bf3's (the
// keys go to whichever is in front), nor during the grenade launcher's shot (its own toggles; holster.h asks none then either): false, said at most
// once a second. Y held and Touch's menu button go between the two guns, so the other one is theirs next, as after a pick of this slot.
bool SelectSlot(int slot) {
    const WORD scan = ScanOfSlot(slot);
    if (!scan)
        return false;
    const char* why = !GameHasFocus() ? "bf3 isn't in front" : g_m320Shot != M320Shot::kIdle ? "the grenade launcher's shot is under way" : nullptr;
    if (why) {
        static ULONGLONG s_saidAt = 0;
        const ULONGLONG now = GetTickCount64();
        if (!s_saidAt || now - s_saidAt >= 1000) {
            s_saidAt = now;
            Log("Input: holsters' key %d (slot %d) not sent: %s", KeyOfSlot(slot), slot, why);
        }
        return false;
    }
    HoldSelect(scan);
    g_toLauncher = slot == 0;
    Log("Input: key %d held for holsters (slot %d: the game's own switch)", KeyOfSlot(slot), slot);
    return true;
}

bool GrenadeKey(bool down, const char* by) {
    if (!down) {
        if (g_grenadeKey) {
            SendKey(kScanG, false);
            g_grenadeKey = false;
        }
        return true;
    }
    const char* why = !GameHasFocus() ? "bf3 isn't in front" : !KeyNow(kScanG).dik ? "no key for it in the game's controls" : nullptr;
    if (why) {
        Log("Input: the game's grenade throw not pressed for %s: %s", by ? by : "grenades by hand", why);
        return false;
    }
    if (!g_grenadeKey) {
        const Sender who(by ? by : "a grenade by hand");
        SendKey(kScanG, true);
    }
    g_grenadeKey = true;
    g_grenadeKeyAt = GetTickCount64();
    return true;
}

unsigned long long LastPickAt(int* slot, unsigned* picks) {
    if (slot)
        *slot = g_pickSlot;
    if (picks)
        *picks = g_picks;
    return g_pickAt;
}

bool M320GameReloading() {
    return g_m320Shot == M320Shot::kReloading || (g_m320Shot == M320Shot::kSelecting && g_m320JustReload);
}

bool M320ShotUnderway() {
    return g_m320Shot != M320Shot::kIdle;
}

unsigned M320Fired() {
    return g_m320Fired.load(std::memory_order_relaxed);
}

bool HandVelocity(int hand, float* linear, float* angular) {
    if (hand < 0 || hand > 1 || !g_handTracked[hand] || !g_handLinearValid[hand])
        return false;
    linear[0] = g_handLinear[hand].x, linear[1] = g_handLinear[hand].y, linear[2] = g_handLinear[hand].z;
    angular[0] = g_handAngular[hand].x, angular[1] = g_handAngular[hand].y, angular[2] = g_handAngular[hand].z;  // (0 if not given)
    return true;
}

void Buzz(int side, float amplitude, float seconds, float hertz) {
    if (side < 0 || side > 1 || !std::isfinite(amplitude) || !std::isfinite(seconds) || amplitude <= 0.0f || seconds <= 0.0f)
        return;
    g_buzzAsked[side].fetch_add(1, std::memory_order_relaxed);
    BuzzCount();
    if (!g_ready || !g_focused || !g_buzzBound[side] || !HapticsMade()) {
        g_buzzWhyNot.store(!g_ready ? 0 : !g_focused ? 1 : !g_buzzBound[side] ? 2 : 3, std::memory_order_relaxed);
        return;
    }
    g_buzzSent[side].fetch_add(1, std::memory_order_relaxed);
    Pulse p;
    p.amplitude = std::fmin(amplitude, 1.0f);
    p.seconds = std::fmin(seconds, kBuzzLongest);
    p.hertz = std::isfinite(hertz) && hertz > 0.0f ? std::fmin(hertz, kBuzzHighest) : 0.0f;
    if (g_buzzFromWorker) {
        AcquireSRWLockExclusive(&g_buzzLock);
        g_buzzNext[side] = p;
        g_buzzWaiting[side] = true;
        ReleaseSRWLockExclusive(&g_buzzLock);
        SetEvent(g_buzzWake);
        return;
    }
    const double start = NowMs();
    SendBuzz(side, p);
    const double took = NowMs() - start;
    if (g_buzzTimedCount == 0)
        Log("Controllers: the first buzz: the %s hand, %.2f for %.0f ms at %s: %.3f ms to send", side ? "right" : "left", p.amplitude,
            p.seconds * 1000.0f, p.hertz > 0.0f ? "the hertz asked for" : "the runtime's own hertz", took);
    if (g_buzzTimedCount < kBuzzTimed) {
        g_buzzTimes[g_buzzTimedCount++] = took;
        if (g_buzzTimedCount == kBuzzTimed) {
            double sorted[kBuzzTimed];
            std::copy(g_buzzTimes, g_buzzTimes + kBuzzTimed, sorted);
            std::sort(sorted, sorted + kBuzzTimed);
            const double median = 0.5 * (sorted[kBuzzTimed / 2 - 1] + sorted[kBuzzTimed / 2]);
            char why[64];
            snprintf(why, sizeof(why), "the median of its first %d, the slowest %.3f", kBuzzTimed, sorted[kBuzzTimed - 1]);
            if (median > kBuzzSlowMs)
                BuzzFromWorker(median, why);
            else
                Log("Controllers: a buzz takes %.3f ms to send (%s): sent as they're asked for", median, why);
        }
    } else if (took > kBuzzHitchMs && ++g_buzzHitchCount >= kBuzzHitches) {
        char why[64];
        snprintf(why, sizeof(why), "%d calls over %.1f ms", kBuzzHitches, kBuzzHitchMs);
        BuzzFromWorker(took, why);
    }
}

void SetStandIn(bool on, float pitchDegrees, float yawDegrees, const float* shift) {
    for (int i = 0; i < 3; ++i)
        g_standInShift[i].store(shift ? shift[i] : 0.0f, std::memory_order_relaxed);
    if (g_standIn.exchange(on) != on)
        Log("Stand-in hand: %s", on ? "on (holds the rifle while the right controller isn't tracked)" : "off");
    const float pitch = pitchDegrees * 3.14159265f / 180.0f;
    if (g_standInPitch.exchange(pitch) != pitch)
        Log("Stand-in hand: the headless head looks %.0f degrees up", pitchDegrees);
    const float yaw = -yawDegrees * 3.14159265f / 180.0f;  // given right positive
    if (g_standInYaw.exchange(yaw) != yaw)
        Log("Stand-in hand: aiming %.0f degrees right of the head", yawDegrees);
}

std::atomic<float> g_triggerTest{0.0f};  // weapon.txt "fingertest 1": the finger as if pulled, not firing

float RightTrigger() {
    return std::max(g_rightTrigger.load(std::memory_order_relaxed), g_triggerTest.load(std::memory_order_relaxed));
}

void SetTriggerTest(float pull) {
    if (g_triggerTest.exchange(pull) != pull && pull > 0.0f)
        Log("Input: the glove's trigger finger drawn %.0f%% pulled (weapon.txt fingertest)", pull * 100.0f);
}

void SetFilmTrigger(int hand, float pull) {
    if (hand < 0 || hand > 1)
        return;
    g_filmTrigger[hand].store(std::isfinite(pull) ? std::clamp(pull, 0.0f, 1.0f) : 0.0f, std::memory_order_relaxed);
    g_filmTriggerGiven[hand].store(true, std::memory_order_relaxed);
    g_filmTriggerNew[hand].store(true, std::memory_order_relaxed);  // (the launcher's trigger goes by it a while: UpdateM320Shot)
}

void StartFilmPull(float seconds, int hand, int pulls) {
    if (!(seconds > 0.0f) || !std::isfinite(seconds)) {
        if (g_filmPullHand.exchange(-1) >= 0)
            Log("Input: a film's pull stopped (weapon.txt filmtrigger 0)");
        return;
    }
    hand = hand == 0 ? 0 : 1;
    pulls = std::clamp(pulls, 1, 100);
    g_filmPullHand.store(-1, std::memory_order_relaxed);
    g_filmPullSaid.store(-1, std::memory_order_relaxed);
    g_filmPullCount.store(pulls, std::memory_order_relaxed);
    g_filmPullHold.store(static_cast<ULONGLONG>(std::fmin(seconds, 60.0f) * 1000.0f), std::memory_order_relaxed);
    g_filmPullFrom.store(GetTickCount64(), std::memory_order_relaxed);
    g_filmPullAsked.store(GetTickCount64(), std::memory_order_relaxed);
    g_filmPullHand.store(hand, std::memory_order_release);
    Log("Input: a film's pull of the %s trigger asked for: %d pull%s of %.1f s, %.1f s apart (weapon.txt filmtrigger; real rounds, only with the look written "
        "45 degrees down or more)",
        hand == 0 ? "left" : "right", pulls, pulls == 1 ? "" : "s", std::fmin(seconds, 60.0f), kFilmPullGap / 1000.0);
}

void StartXHold(float seconds) {
    AcquireSRWLockExclusive(&g_xHoldLock);
    const inputrules::XHoldStart s = inputrules::StartXHold(g_xHold, GetTickCount64(), seconds);
    const ULONGLONG ms = g_xHold.until > g_xHold.from ? g_xHold.until - g_xHold.from : 0;
    ReleaseSRWLockExclusive(&g_xHoldLock);
    if (s == inputrules::XHoldStart::kStarted)
        Log("Input: a test's X held for %.1f s asked for (weapon.txt xhold): only with the stand-in on, neither controller tracked and the game in front",
            static_cast<double>(ms) / 1000.0);
    else if (s == inputrules::XHoldStart::kStopped)
        Log("Input: the test's X hold stopped (weapon.txt xhold 0): let go at the next frame, nothing tapped");
}

void StartPickPress(const char* word) {
    while (word && (*word == ' ' || *word == '\t'))
        ++word;
    const auto is = [word](const char* name) {
        const size_t n = std::strlen(name);
        return word && _strnicmp(word, name, n) == 0 && (word[n] == 0 || word[n] == ' ' || word[n] == '\t' || word[n] == '\r' || word[n] == '\n');
    };
    const int ask = is("launcher") ? 1 : is("rifle") ? 2 : is("swap") ? 3 : is("y") ? 4 : 0;
    if (!ask) {
        Log("Input: weapon.txt pickpress: no press: not one of launcher, rifle, swap or y");
        return;
    }
    g_pickPress.store(ask, std::memory_order_relaxed);
}

int StanceIndex() {
    const int pose = g_stanceState.pose;  // (the game's, read; else the mod's belief)
    return pose == stance::kProne ? 2 : pose == stance::kCrouch || headmove::CrouchWanted() ? 1 : 0;
}

int BodyPose() {
    if (!g_pose.ok || g_pose.current != g_pose.target || g_pose.timer > 0.001f || g_pose.current < 0 || g_pose.current > 2)
        return -1;
    return g_pose.current;
}

float StanceEyeHeight() {
    // The game's own (its soldier physics data: the eye 1.6 m above the feet standing, 1.0 crouched, 0.3 prone), in the game's pose (as the mod last put it
    // when that isn't read); a real crouch holds its crouch.
    const int pose = g_stanceState.pose;
    if (pose == stance::kProne)
        return 0.3f;
    return pose == stance::kCrouch || headmove::CrouchWanted() ? 1.0f : 1.6f;
}

void UpdateM320() {
    if (!GameHasFocus())
        return;  // (its keys would go to whatever's in front)
    if (g_selectScan && GetTickCount64() >= g_selectUntil) {  // (as Update lets go of a pick: Update doesn't run with the headset off)
        SendKey(g_selectScan, false);
        g_selectScan = 0;
    }
    UpdateM320Shot();
}

void TestM320Shot() {
    g_m320TestShot = true;
    Log("Input: a left trigger pull for the grenade launcher (weapon.txt m320shot)");
}

bool Sprinting() {
    // A second after letting go too: the game's sprint takes that long to blend back. Prone, and a second and a half after the stick changes the stance, the game's hands move on its
    // gun just as much (its prone and its transitions, 0.3-1.05 s in its data): nothing's learned from them either (the stance study, 2026-11-05).
    return inputrules::HandsMovedByStance(GetTickCount64(), g_sprintAt.load(std::memory_order_relaxed), g_stanceProne.load(std::memory_order_relaxed),
                                          g_stanceChangedAt.load(std::memory_order_relaxed));
}

void SetSteadyHands(bool on) {
    g_steadyHands = on;
}

void SetForceHand(bool on) {
    g_forceHand = on;
}

void SetZoomHold(bool on) {
    if (g_holdZoom.exchange(on) != on)
        Log("Input: the game's zoom %s (weapon.txt zoom)", on ? "held" : "let go");
}

void SetStandInUp(float degrees) {
    g_standInUp = degrees * 3.14159265f / 180.0f;
}

float StandInPitch() {
    return g_standInPitch.load(std::memory_order_relaxed);
}

void StandIn(const XrPosef& head) {
    static bool loaded = false;
    if (!loaded) {
        loaded = true;
        LoadAimToGrip();
    }
    g_haveStandInLeft = false;
    if (!g_standIn.load(std::memory_order_relaxed) || (!g_forceHand.load(std::memory_order_relaxed) && (g_aimTracked || g_handTracked[1]))) {
        g_standingIn = false;
        return;
    }
    // Aiming where the head looks, level (no roll), from the shouldered rifle's place.
    float yaw = 0.0f, pitch = 0.0f;
    {
        const XrQuaternionf& q = head.orientation;
        const float fx = -2.0f * (q.x * q.z + q.w * q.y);
        const float fy = -2.0f * (q.y * q.z - q.w * q.x);
        const float fz = -(1.0f - 2.0f * (q.x * q.x + q.y * q.y));
        yaw = std::atan2(-fx, -fz);
        pitch = std::asin(std::clamp(fy, -1.0f, 1.0f));
    }
    yaw += g_standInYaw.load(std::memory_order_relaxed);
    pitch += g_standInUp.load(std::memory_order_relaxed);
    const XrQuaternionf turn{0.0f, std::sin(yaw / 2), 0.0f, std::cos(yaw / 2)};
    const XrQuaternionf tilt{std::sin(pitch / 2), 0.0f, 0.0f, std::cos(pitch / 2)};
    const XrQuaternionf level = Mul(turn, tilt);
    const XrVector3f hold{kStandInAim.x + g_standInShift[0].load(std::memory_order_relaxed),
                          kStandInAim.y + g_standInShift[1].load(std::memory_order_relaxed),
                          kStandInAim.z + g_standInShift[2].load(std::memory_order_relaxed)};
    const XrVector3f at = Rotate(level, hold);
    g_aimPose.orientation = level;
    g_aimPose.position = {head.position.x + at.x, head.position.y + at.y, head.position.z + at.z};
    g_aimTracked = true;
    const XrVector3f grip = Rotate(level, g_aimToGrip.position);
    g_handPoses[1].orientation = Mul(level, g_aimToGrip.orientation);
    g_handPoses[1].position = {g_aimPose.position.x + grip.x, g_aimPose.position.y + grip.y,
                               g_aimPose.position.z + grip.z};
    g_handTracked[1] = true;
    // A left hand too while that controller sleeps: under the handguard, palm up (a quarter turn
    // about the forward axis), to see the left glove and forearm with nobody in the headset. Only
    // drawn (StandInLeftPose): holds, reloads and touches never see it (the review, 2026-10-31: it
    // took holds and chambered rounds with the controllers' last buttons while the headset was off).
    if (!g_handTracked[0]) {
        const XrVector3f under = Rotate(level, {-0.04f, -0.07f, -0.30f});
        const float half = -0.7853982f;
        g_standInLeft.orientation = Mul(level, XrQuaternionf{0.0f, 0.0f, std::sin(half), std::cos(half)});
        g_standInLeft.position = {g_aimPose.position.x + under.x, g_aimPose.position.y + under.y,
                                  g_aimPose.position.z + under.z};
        g_haveStandInLeft = true;
    }
    if (!g_standingIn) {
        static ULONGLONG told = 0;
        if (GetTickCount64() - told > 10000) {
            told = GetTickCount64();
            Log("Stand-in hand: holding the rifle (the right controller isn't tracked)%s",
                g_haveAimToGrip ? "" : "; its grip is placed at its aim, never having seen the controller");
        }
    }
    g_standingIn = true;
}

bool StandingIn() {
    return g_standingIn;
}

bool StandInLeftPose(XrPosef& out) {
    if (!g_haveStandInLeft)
        return false;
    out = g_standInLeft;
    return true;
}

bool StandInOn() {
    return g_standIn.load(std::memory_order_relaxed);
}

std::atomic<bool> g_tapInsert{false};  // the user, 2026-11-05: off, a magazine comes from over the shoulder by hand or the game's own reload

void SetTapInsert(bool on) {
    g_tapInsert = on;
}

void MagazineTap(bool fromScript) {
    // Free hands: nobody holds the rifle (on the ground, or flying into a hand): no magazine out or in, nor the game's reload (F16, the
    // pouch's reach; X's own press stops before it gets here). Put away at its place (holsters) the same, in words of its own.
    if (!hands::HoldsGun()) {
        if (hands::GunStowed()) {
            char where[128];
            StowedWords(where, sizeof(where));
            Log("Input: a magazine tap%s: nothing in the hands (%s): take it from its place first", fromScript ? " (a script's: F16 or a test)" : "", where);
        } else {
            Log("Input: a magazine tap%s: the rifle is on the ground: take it up first", fromScript ? " (a script's: F16 or a test)" : "");
        }
        return;
    }
    // No button on this gun (the user, 2026-11-05): the hand takes its magazine out. X held is still the game's own reload.
    if (skin::HeldByHand()) {
        // One with a button drops it, as the M416's.
        if (const handmag::Gun* gun = skin::HeldMagGun(); gun && gun->button) {
            if (skin::MagazineOut())
                Log("Input: X with the magazine out: take one at the belly");
            else if (skin::EjectMagazine()) {
                ammo::Eject();
                hands::PlayGunsOwn("mag_out", "mag_out");
            }
            return;
        }
        Log("Input: X: this gun has no magazine button: take it out by hand, or knock it out with a fresh one");
        return;
    }
    // A tube shotgun with its shells by hand: nothing to drop. (A tap sent R before: the game's own reload, with its hidden round still in.)
    if (hands::TubeInHand()) {
        Log("Input: X: the shotgun has no magazine: its shells from the belly, up the loading port; held, the game's own reload");
        return;
    }
    if (!skin::RifleInHand()) {
        // The train pistol with its magazine by hand (build\pistol.txt "mag 1"): X is its magazine release (hands.cpp).
        if (hands::PistolMagazineTap(fromScript))
            return;
        // (R there would use a scripted prompt on the reload key, its kit taking the gun from the hand: never with a gun in a free hand, as X held.)
        if (pickups::GameWouldTake() == 2 && hands::GunBarsGift(nullptr, 0)) {
            hands::RefuseGift(fromScript ? "a magazine tap (a script's)" : "X");
            return;
        }
        PressR(true);
        g_rUntil = GetTickCount64() + 150;  // the game reads the keys once a frame
        return;
    }
    if (skin::MagazineOut()) {
        if (!fromScript && !g_tapInsert.load(std::memory_order_relaxed)) {
            Log("Input: X with the magazine out: take one at the belly (pouch.txt xinsert 1 brings "
                "the tap back)");
            return;
        }
        ammo::Insert();
        skin::InsertMagazine();
        sounds::Play("mag_in");
    } else if (skin::EjectMagazine()) {
        ammo::Eject();
        sounds::Play("mag_out");
    }
}

}
