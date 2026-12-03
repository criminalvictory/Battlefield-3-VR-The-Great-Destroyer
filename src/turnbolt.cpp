// A turn bolt worked by hand: turnbolt.h says what it does. Pure: no game calls and no logs.
#include "turnbolt.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace turnbolt {

namespace {

constexpr float kTake = 0.6f, kLet = 0.35f;      // a grip or trigger past this takes the knob (freshly pressed); both under this let it go
constexpr float kHome = 0.004f;                  // m: the bolt this near home is home (the last bit by itself)
constexpr float kUpSlack = 0.0873f;              // radians (5 degrees) short of the whole lift still counts as turned up: free to come back
constexpr float kLockedLift = 0.0873f;           // ... and within 5 degrees of down, home, it's locked
constexpr float kBlockPull = 0.015f;             // m the hand pulls back on a bolt not turned up before it's said to be blocked

// The bolt as it is, kept through frames and through the hand letting go (a turn bolt stays where it's left).
float g_lift = 0.0f, g_back = 0.0f;
Chamber g_chamber = Chamber::kEmpty;
bool g_roundUp = false;
// The hand on it.
bool g_held = false;
int g_side = 0;
float g_liftRef = 0.0f;  // the hand's lift less the bolt's when taken
float g_zRef = 0.0f;     // the bolt's back plus the hand's z when taken: back = this less the hand's z
bool g_pressed[2] = {};  // each hand's grip or trigger pressed last frame (a take needs a fresh press)
bool g_blockedSaid = false;

void ToFrame(const float* pose, const float* inView, float* onFrame) {
    const float d[3] = {inView[0] - pose[3], inView[1] - pose[7], inView[2] - pose[11]};
    for (int a = 0; a < 3; ++a)
        onFrame[a] = pose[a] * d[0] + pose[4 + a] * d[1] + pose[8 + a] * d[2];
}
float Wrap(float a) {
    while (a > 3.14159265f)
        a -= 6.2831853f;
    while (a < -3.14159265f)
        a += 6.2831853f;
    return a;
}
bool RightSide(const Gun& gun) {
    return gun.knob[0] < gun.axis[0];  // (+x is the gun's left: a knob at a smaller x stands out of its right side)
}
Result State(const Gun* gun) {
    Result r;
    r.side = g_side;
    r.held = g_held;
    r.lift = g_lift;
    r.back = g_back;
    if (gun)
        KnobAt(*gun, g_lift, g_back, r.knob);
    r.chamber = g_chamber;
    r.roundUp = g_roundUp;
    r.locked = g_back <= 0.0f && g_lift <= kLockedLift;
    r.canFire = r.locked && g_chamber == Chamber::kLive;
    return r;
}

}  // namespace

float LiftOf(const Gun& gun, const float* p) {
    const float at = std::atan2(p[1] - gun.axis[1], p[0] - gun.axis[0]);
    const float rest = std::atan2(gun.knob[1] - gun.axis[1], gun.knob[0] - gun.axis[0]);
    return RightSide(gun) ? Wrap(rest - at) : Wrap(at - rest);
}

void BoltMove(const Gun& gun, float lift, float back, float* m) {
    const float a = RightSide(gun) ? -lift : lift;
    const float c = std::cos(a), s = std::sin(a);
    const float ax = gun.axis[0], ay = gun.axis[1];
    const float out[12] = {c, -s, 0.0f, ax - (c * ax - s * ay), s, c, 0.0f, ay - (s * ax + c * ay), 0.0f, 0.0f, 1.0f, -back};
    std::memcpy(m, out, sizeof(out));
}

void KnobAt(const Gun& gun, float lift, float back, float* out) {
    float m[12];
    BoltMove(gun, lift, back, m);
    for (int i = 0; i < 3; ++i)
        out[i] = m[i * 4] * gun.knob[0] + m[i * 4 + 1] * gun.knob[1] + m[i * 4 + 2] * gun.knob[2] + m[i * 4 + 3];
}

Result Update(const Frame& f) {
    if (!f.gun) {
        LetGo();
        return State(nullptr);
    }
    const Gun& gun = *f.gun;
    const int side = f.side ? 1 : 0;
    const bool pressed = f.squeeze > kTake || f.trigger > kTake;
    const bool released = f.squeeze < kLet && f.trigger < kLet;
    const bool fresh = pressed && !g_pressed[side];
    g_pressed[side] = pressed ? true : released ? false : g_pressed[side];
    Result ev;  // this frame's events
    if (!f.gunTracked) {
        Result r = State(f.gun);
        return r;
    }
    float hand[3];
    ToFrame(f.gunPose, f.hand, hand);
    // The other hand while one has it: nothing (the module serves the hand that has the knob till it's let go of).
    if (g_held && side != g_side) {
        Result r = State(f.gun);
        return r;
    }
    if (!g_held) {
        float knob[3];
        KnobAt(gun, g_lift, g_back, knob);
        const float d = std::sqrt((hand[0] - knob[0]) * (hand[0] - knob[0]) + (hand[1] - knob[1]) * (hand[1] - knob[1]) + (hand[2] - knob[2]) * (hand[2] - knob[2]));
        if (fresh && d < gun.reach) {
            g_held = true;
            g_side = side;
            g_liftRef = LiftOf(gun, hand) - g_lift;
            g_zRef = g_back + hand[2];
            g_blockedSaid = false;
            ev.taken = true;
        }
    } else if (released) {
        g_held = false;
        ev.letGo = true;
    }
    if (g_held && !ev.taken) {
        const float wantLift = std::clamp(LiftOf(gun, hand) - g_liftRef, 0.0f, gun.lift);
        const float wantBack = std::clamp(g_zRef - hand[2], 0.0f, gun.travel);
        const float wasLift = g_lift, wasBack = g_back;
        if (g_back > 0.0f) {
            // Off home: it turns no more, it goes back and forward with the hand; within kHome of home it's home.
            g_back = wantBack <= kHome ? 0.0f : wantBack;
            if (wantLift < gun.lift - kUpSlack && !g_blockedSaid) {
                ev.blocked = true;  // (turned down off home: the bolt won't)
                g_blockedSaid = true;
            }
        } else {
            // Home: it turns with the hand; turned up all the way, it comes back with the hand too.
            g_lift = wantLift;
            if (g_lift >= gun.lift - kUpSlack) {
                g_lift = gun.lift;
                g_back = wantBack <= kHome ? 0.0f : wantBack;
            } else if (wantBack > kBlockPull && !g_blockedSaid) {
                ev.blocked = true;  // (pulled back still turned down: the lugs hold it)
                g_blockedSaid = true;
            }
        }
        if (wantBack <= kHome && wantLift >= gun.lift - kUpSlack)
            g_blockedSaid = false;
        // Its events, by where it went from where it was.
        if (wasLift < gun.lift - kUpSlack && g_lift >= gun.lift - kUpSlack)
            ev.unlocked = true;
        const float out = g_chamber == Chamber::kFired ? gun.caseOut : g_chamber == Chamber::kLive ? gun.roundOut : 1e9f;
        if (wasBack < out && g_back >= out) {
            ev.thrown = true;
            ev.thrownWhat = g_chamber;
            g_chamber = Chamber::kEmpty;
        }
        if (wasBack < gun.feedFrom && g_back >= gun.feedFrom && g_chamber == Chamber::kEmpty && !g_roundUp && f.magazine > 0) {
            g_roundUp = true;
            ev.fed = true;
        }
        if (wasBack > 0.0f && g_back <= 0.0f) {
            ev.home = true;
            if (g_roundUp && g_chamber == Chamber::kEmpty) {
                g_chamber = Chamber::kLive;
                g_roundUp = false;
                ev.chambered = true;
            }
        }
        if (g_back <= 0.0f && wasLift > kLockedLift && g_lift <= kLockedLift)
            ev.turnedDown = true;
    }
    Result r = State(f.gun);
    r.taken = ev.taken, r.letGo = ev.letGo, r.unlocked = ev.unlocked, r.thrown = ev.thrown, r.thrownWhat = ev.thrownWhat;
    r.fed = ev.fed, r.home = ev.home, r.chambered = ev.chambered, r.turnedDown = ev.turnedDown, r.blocked = ev.blocked;
    return r;
}

bool Fire() {
    if (g_back <= 0.0f && g_lift <= kLockedLift && g_chamber == Chamber::kLive) {
        g_chamber = Chamber::kFired;
        return true;
    }
    return false;
}

void Reset(Chamber chamber) {
    g_lift = 0.0f, g_back = 0.0f;
    g_chamber = chamber;
    g_roundUp = false;
    g_held = false;
    g_pressed[0] = g_pressed[1] = false;
    g_blockedSaid = false;
}

void LetGo() {
    g_held = false;
}

Result Now() {
    return State(nullptr);
}

}  // namespace turnbolt
