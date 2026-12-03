#include "pump.h"

#include <algorithm>
#include <cmath>

namespace pump {

namespace {

constexpr float kFinish = 0.5f;     // m/s: the fore-end's last bit home by itself, as drawn (a shell's finish up the loading port: shellload.cpp's)
constexpr float kKnockAt = 0.4f;    // of `unlock`: pulled this far against the lock, a knock (once a pull)
constexpr float kKnockAgain = 0.2f; // ... and back under this, the next pull knocks again; a hand's pull under it is a hand resting on the fore-end
                                    // (Result::pull leaves it out), and a lock pulled open comes back on with the hand back within it
constexpr int kStrokeFrames = 2;    // frames after the stroke back before the count's closed action is taken as its own (it hears of the stroke a frame on)

struct State {
    float pump = 0.0f;          // where the fore-end is (m back from home)
    float drawn = 0.0f;         // ... as drawn (its finish home eased)
    int side = -1;              // the hand working it
    bool anchored = false;      // the hand's distance and the fore-end's place when it began following it
    float anchorDist = 0.0f, anchorPump = 0.0f;
    bool stroked = false;       // drawn to backAt and not home since
    int strokeFrames = 0;
    bool forcedOpen = false;    // the lock pulled past: the fore-end free till it's home again, or the hand back where its pull began (lockDist)
    float lockDist = 0.0f;      // the hands' distance at which the hand on the locked action pulls nothing: where its pull began
    bool knocked = false;       // a knock given for this pull against the lock
    float pulled = 0.0f;        // this stroke's furthest back
};
State g;

bool Finite3(const float* v) {
    return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}

float Distance(const float* a, const float* b) {
    const float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return std::sqrt(x * x + y * y + z * z);
}

}  // namespace

void Clear() {
    g = State{};
}

float Drawn() {
    return g.drawn;
}

void SetDrawn(float pump) {
    const float at = std::isfinite(pump) && pump > 0.0f ? pump : 0.0f;
    g = State{};
    g.pump = g.drawn = at;
}

Result Update(const Frame& f) {
    Result r;
    const float dt = std::isfinite(f.dt) && f.dt > 0.0f ? std::min(f.dt, 0.1f) : 0.0f;
    if (!f.active || !f.gun) {
        // Out of use (put away, let go of, the gun forgotten): the fore-end stays where it is, nothing holds it. (A lock pulled open with the fore-end
        // still home: on again.)
        if (g.side >= 0)
            r.letGo = true, r.side = g.side;
        g.side = -1;
        g.anchored = false;
        if (f.gun && g.pump <= f.gun->home)
            g.forcedOpen = false;
        r.pump = g.drawn;
        r.place = g.pump;
        r.outOfBattery = f.gun && g.pump > f.gun->home;
        r.pulled = g.pulled;
        r.state = "not in use";
        return r;
    }
    const Gun& gun = *f.gun;
    r.active = true;
    const float home = std::max(gun.home, 0.0f), travel = std::max(gun.travel, home + 0.001f);
    // The count's action against this one's: open with no stroke known here (the count met it so): the next time home closes it; closed by the count
    // a while after a stroke here (the game's own empty reload brings it home): home.
    if (f.open && !g.stroked) {
        g.stroked = true;
        g.strokeFrames = kStrokeFrames;
        if (g.pump <= home) {  // (an open action is never drawn home: back as its stroke left it)
            g.pump = g.drawn = gun.backAt;
            g.anchored = false;
            r.jumped = true;
        }
    }
    if (g.stroked && g.strokeFrames < kStrokeFrames)
        ++g.strokeFrames;
    bool closedByCount = false;
    if (!f.open && g.stroked && g.strokeFrames >= kStrokeFrames) {
        g.stroked = false;
        g.forcedOpen = false;
        r.jumped = g.pump != 0.0f;
        g.pump = 0.0f;
        g.anchored = false;
        closedByCount = true;
    }
    // The hand on the front: whichever holds it, not the one on the pistol grip (holder). It works the fore-end unless the game's own reload runs.
    int holder = -1;
    for (int s = 0; s < 2; ++s)
        if (s != f.gunHand && f.hand[s].on && f.hand[s].tracked && Finite3(f.hand[s].palm))
            holder = s;
    const int side = f.gameReload ? -1 : holder;
    if (side != g.side) {
        if (g.side >= 0)
            r.letGo = true;
        if (side >= 0)
            r.taken = true;
        g.side = side;
        g.anchored = false;
        g.knocked = false;
        if (side < 0 && g.pump <= home)
            g.forcedOpen = false;  // (let go of, or stood aside, with the fore-end still home: a lock pulled open is on again)
    }
    r.side = side;
    r.holder = holder;
    // (Its distance from the pistol grip's hand: the steer's through the game's own reload too.)
    if (holder >= 0 && f.gripHeld && Finite3(f.gripAt))
        r.apart = Distance(f.hand[holder].palm, f.gripAt);
    float next = g.pump;
    const float rest = kKnockAgain * gun.unlock;  // (a pull short of it: a hand resting on the fore-end)
    const bool reference = side >= 0 && f.gripHeld && Finite3(f.gripAt);
    if (!reference) {
        g.anchored = false;
    } else {
        const float dist = Distance(f.hand[side].palm, f.gripAt);
        if (!g.anchored) {
            g.anchorDist = dist;
            g.anchorPump = g.pump;
            g.anchored = true;
        }
        const float raw = g.anchorPump + (g.anchorDist - dist);
        const bool locked = f.locked && !g.forcedOpen && g.pump <= home;
        if (locked) {
            next = 0.0f;
            if (raw > gun.unlock) {
                // Pulled past the lock: open, following the hand from home. (Where its pull began is kept: back there, it locks again.)
                g.lockDist = g.anchorDist + g.anchorPump;
                g.forcedOpen = true;
                g.anchorDist = dist;
                g.anchorPump = 0.0f;
                r.forced = true;
                r.pull = raw - rest;
            } else {
                if (raw < 0.0f)
                    g.anchorDist = dist, g.anchorPump = 0.0f;  // (pushed on further: the next pull begins from here)
                g.lockDist = g.anchorDist + g.anchorPump;
                if (raw >= kKnockAt * gun.unlock && !g.knocked) {
                    g.knocked = true;
                    r.againstLock = true;
                } else if (raw < kKnockAgain * gun.unlock) {
                    g.knocked = false;
                }
                r.pull = std::max(raw - rest, 0.0f);
            }
        } else {
            next = std::clamp(raw, 0.0f, travel);
            if (raw < 0.0f || raw > travel)
                g.anchorDist = dist, g.anchorPump = next;  // (the hand's extra past home or the stop goes nowhere)
            if (g.forcedOpen) {
                // The lock pulled open: the hand's way from where its pull began, behind the fore-end. Never drawn off home and the hand back within
                // `rest` of where its pull began: locked again (a hand resting on it after such a pull doesn't put the gun out of battery).
                const float from = g.lockDist - dist;
                if (g.pump <= home && next <= home && from < rest) {
                    g.forcedOpen = false;
                    g.knocked = false;
                } else {
                    r.pull = std::max(from - next - rest, 0.0f);
                }
            }
        }
    }
    // Its stroke: left home, drawn to backAt (once a stroke), home again.
    const bool wasOut = g.pump > home, nowOut = next > home;
    if (!wasOut && nowOut) {
        r.started = true;
        g.pulled = 0.0f;
    }
    if (nowOut)
        g.pulled = std::max(g.pulled, next);
    if (nowOut && next >= gun.backAt && !g.stroked) {
        r.back = true;
        g.stroked = true;
        g.strokeFrames = 0;
    }
    if (wasOut && !nowOut) {
        if (g.stroked) {
            r.home = true;
            g.stroked = false;
        } else {
            r.shortStroke = true;
        }
        g.forcedOpen = false;
        g.knocked = false;
        r.pull = 0.0f;  // (a pull that opened the lock is over with the stroke: the hand's way home is the steer's last bit, SteerFor)
        // Home: the fore-end at home, the hand's next pull from here.
        if (reference) {
            g.anchorDist = Distance(f.hand[side].palm, f.gripAt);
            g.anchorPump = 0.0f;
        }
        next = 0.0f;
    }
    r.pulled = g.pulled;
    g.pump = next;
    // As drawn: where it is, but home by itself at kFinish (no jump of its last centimetre).
    if (g.pump < g.drawn)
        g.drawn = std::max(g.pump, g.drawn - kFinish * dt);
    else
        g.drawn = g.pump;
    if (closedByCount) {
        g.drawn = 0.0f;
        r.closedByCount = true;
    }
    r.pump = g.drawn;
    r.place = g.pump;
    r.outOfBattery = g.pump > home;
    r.state = side < 0 && holder >= 0 ? "held, the game's own reload running: the hand works nothing"
              : side < 0 ? (g.pump > home ? "let go of off home" : "home, nothing on it")
              : !reference ? "held by its front alone: nothing to work it against"
              : f.locked && !g.forcedOpen && g.pump <= home ? "home and locked"
              : g.stroked ? (g.pump > home ? "drawn back, the action open" : "the action open")
              : g.pump > home ? "on its way back" : "home";
    return r;
}

}  // namespace pump
