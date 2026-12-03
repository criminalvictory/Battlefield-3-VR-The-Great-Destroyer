#include "pump.h"

#include <algorithm>
#include <cmath>

namespace pump {

namespace {

constexpr float kFinish = 0.5f;     // m/s: the fore-end's last bit home by itself, as drawn (a shell's finish up the loading port: shellload.cpp's)
constexpr float kCatchUp = 1.5f;    // m/s: ... and the hand's way before a break taken up as drawn (3 cm in two frames), never a jump off home
constexpr float kKnockAt = 0.4f;    // of the locked action's pull (Gun::unlock): pulled this far against it, a knock (once a pull)
constexpr float kKnockAgain = 0.2f; // ... and back under this, the next pull knocks again; a pull under it is a hand resting on the fore-end (Result::pull
                                    // leaves it out)
constexpr int kStrokeFrames = 2;    // frames after the stroke back before the count's closed action is taken as its own (it hears of the stroke a frame on)
// The detent: home, the fore-end stays home till the hand pulls it off on purpose (the owner's first try, 2026-12-03: "it easily cocks back when I'm not
// even trying to ... create a little resistance"). The hand's pull is how much nearer the pistol grip's hand it has come than its rest (the hands'
// distance where it rests on the fore-end: along the gun, as the hand steering it has it, so turning, aiming and walking with both hands never pull);
// the rest follows a slow hand, so only a quick pull of a few centimetres breaks the fore-end off home. Once off it follows the hand, the hand's whole
// way from its rest taken up (a stroke as long as before), till it's home again.
constexpr float kBreak = 0.03f;        // m: the free action's break (after a shot, or on an empty chamber): a pull this long ...
constexpr float kBreakSpeed = 0.10f;   // m/s: ... the hand coming nearer at least this fast as it gets there (a drift is slower)
constexpr float kUnlockSpeed = 0.25f;  // m/s: the locked action's (closed and cocked: Gun::unlock of pull), at least this fast: a yank
constexpr float kTakeSettle = 0.25f;   // s: a hand that takes the fore-end still coming onto it settles on it up to this long (as the steer's hold point
                                       // does: hands.cpp's kHoldSettle), or till it's still (kStillFor): nothing it does draws the fore-end back, its rest
                                       // and its anchor follow it; off home, its way home is taken (a grab that pushes the open action home closes it). A
                                       // hand already still when it takes it has nothing to settle: its stroke at once is a stroke.
constexpr float kHomeSettle = 0.4f;    // s: just after the fore-end came home, while the action is locked, the hand's way back is no pull (the hand's bounce
                                       // off a push home: the owner's unmeant stroke at 02:20:29 came 0.26 s after one, the lock pulled open and a live
                                       // shell thrown out; a shot frees the action, and a stroke right after it is meant)
constexpr float kStillSpeed = 0.05f;   // m/s: the hand coming nearer the pistol grip's hand, or going from it, slower than this ...
constexpr float kStillFor = 0.1f;      // s: ... this long: still (resting on the fore-end, or on it before it takes it)
constexpr float kAway = 0.015f;        // m: the locked action: the hand this far on past its place on the fore-end home (homeAt) has gone on past it (the
                                       // fore-end can go no further home): its way back is no pull till it's still on its place again
constexpr float kRegrip = 2.0f;        // s: ... held still further on, its place moves on to it this slowly (a hand slid along the fore-end and kept there)
constexpr float kPushSettle = 0.1f;    // s: a hand pushed past its rest takes the rest along this quickly (most of a quick push's overshoot settling back
                                       // is no pull; a hand that stays forward is its rest again within 0.3 s, so a stroke from there loses nothing)
constexpr float kDriftSettle = 1.0f;   // s: a hand behind its rest, short of a break and slower than one, takes it along this slowly (a drift never adds
                                       // up to a break; a pull at a break's speed keeps its rest, so a stroke loses none of its way to it)
constexpr float kSpeedEase = 0.03f;    // s: the hand's speed toward the pistol grip's hand, eased (about two frames)

struct State {
    float pump = 0.0f;          // where the fore-end is (m back from home)
    float drawn = 0.0f;         // ... as drawn (its finish home eased, a break's jump taken up)
    float lag = 0.0f;           // ... the break's jump not drawn yet
    int side = -1;              // the hand working it
    bool anchored = false;      // the hand's distance and the fore-end's place when it began following it
    float anchorDist = 0.0f, anchorPump = 0.0f;
    bool free = false;          // following the hand (off home, or broken off it); else held home by the detent
    float rest = 0.0f;          // the detent's: the hands' distance the hand's pull is measured from
    float homeAt = 0.0f;        // ... the hands' distance with the hand at its place on the fore-end home: the locked action's rest never past it
    bool away = false;          // the locked action: the hand gone on past homeAt: its way back is no pull till it's still on its place again
    bool rebase = true;         // a new hold (a take, or the count's own close): the detent's rest and place from the hand's next distance
    bool takeSettling = false;  // the hand that took it still coming onto it (kTakeSettle)
    int candidate = -1;         // the hand whose distance is kept: the one not on the pistol grip, before it takes the fore-end too
    float lastDist = 0.0f;      // the hands' distance last frame, and the hand's speed toward the grip since (eased)
    bool haveLast = false;
    float speed = 0.0f;
    int speedFrames = 0;        // frames the speed has been measured over (up to a few)
    float still = 0.0f;         // s the hand has been still (kStillSpeed)
    float sinceTaken = 1e9f;    // s since a hand took it
    float sinceHome = 1e9f;     // s since it came home (by the hand, or the count closing it)
    bool stroked = false;       // drawn to backAt and not home since
    int strokeFrames = 0;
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
    g.sinceTaken += dt, g.sinceHome += dt;
    if (!f.active || !f.gun) {
        // Out of use (put away, let go of, the gun forgotten): the fore-end stays where it is, nothing holds it.
        if (g.side >= 0)
            r.letGo = true, r.side = g.side;
        g.side = -1;
        g.anchored = false;
        g.haveLast = false;
        g.speedFrames = 0;
        g.still = 0.0f;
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
            g.lag = 0.0f;
            g.anchored = false;
            r.jumped = true;
        }
    }
    if (g.stroked && g.strokeFrames < kStrokeFrames)
        ++g.strokeFrames;
    bool closedByCount = false;
    if (!f.open && g.stroked && g.strokeFrames >= kStrokeFrames) {
        g.stroked = false;
        r.jumped = g.pump != 0.0f;
        g.pump = 0.0f;
        g.anchored = false;
        g.rebase = true;
        g.sinceHome = 0.0f;
        closedByCount = true;
    }
    // The hand that may hold the front (not the one on the pistol grip): its distance from the pistol grip's hand and its speed toward it, kept before it
    // takes the fore-end too (so a hand already still on it when it takes it is known to be).
    const int cand = f.gunHand == 0 ? 1 : 0;
    if (cand != g.candidate) {
        g.candidate = cand;
        g.haveLast = false;
    }
    const bool known = f.gripHeld && Finite3(f.gripAt) && f.hand[cand].tracked && Finite3(f.hand[cand].palm);
    float dist = 0.0f;
    if (known) {
        dist = Distance(f.hand[cand].palm, f.gripAt);
        if (!g.haveLast) {
            g.speed = 0.0f;
            g.speedFrames = 0;
        } else if (dt > 0.0f) {
            g.speed += ((g.lastDist - dist) / dt - g.speed) * (1.0f - std::exp(-dt / kSpeedEase));
            g.speedFrames = std::min(g.speedFrames + 1, 8);
        }
        g.lastDist = dist;
        g.haveLast = true;
        g.still = g.speedFrames >= 2 && std::fabs(g.speed) < kStillSpeed ? g.still + dt : 0.0f;
    } else {
        g.haveLast = false;
        g.speedFrames = 0;
        g.still = 0.0f;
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
        if (side >= 0) {
            r.taken = true;
            g.sinceTaken = 0.0f;
            g.rebase = true;
            g.takeSettling = g.still < kStillFor;
        }
        g.side = side;
        g.anchored = false;
        g.knocked = false;
    }
    r.side = side;
    r.holder = holder;
    // (Its distance from the pistol grip's hand, through the game's own reload too: the log's.)
    if (holder >= 0 && f.gripHeld && Finite3(f.gripAt))
        r.apart = Distance(f.hand[holder].palm, f.gripAt);
    float next = g.pump;
    const bool reference = side >= 0 && side == cand && known;
    if (g.takeSettling && (g.sinceTaken >= kTakeSettle || g.still >= kStillFor))
        g.takeSettling = false;
    if (!reference) {
        g.anchored = false;
    } else {
        if (!g.anchored) {
            // Taken (or met again: the pistol grip's hand seen again, its place on the fore-end kept): from here. Off home it follows the hand from
            // where it is; home, the detent holds it, the hand at rest here.
            g.anchored = true;
            g.free = g.pump > home;
            g.anchorDist = dist;
            g.anchorPump = g.pump;
            if (g.rebase) {
                g.rest = g.homeAt = dist;
                g.away = false;
                g.rebase = false;
            }
        } else if (g.takeSettling) {
            // The hand still coming onto it after a take: nothing it does draws it back (its rest and its place go with it); off home, its way home is
            // taken (pushed home at once, it closes).
            if (g.free)
                next = std::clamp(std::min(g.anchorPump + (g.anchorDist - dist), g.pump), 0.0f, travel);
            g.anchorDist = g.rest = g.homeAt = dist;
            g.anchorPump = next;
        } else if (!g.free) {
            // Held home. Broken off by a pull of kBreak at kBreakSpeed (the action free), or of `unlock` at kUnlockSpeed (closed and cocked: a real
            // 870's action bar lock, the release lever's stand-in): the fore-end takes up the hand's whole way from its rest, then follows it.
            const bool locked = f.locked;
            const float need = locked ? std::max(gun.unlock, kBreak) : kBreak, speedNeed = locked ? kUnlockSpeed : kBreakSpeed;
            if (locked && dist > g.homeAt + kAway)
                g.away = true;
            const float pull = g.rest - dist;
            if (locked && (g.away || g.sinceHome < kHomeSettle)) {
                // Closed and cocked, settling: just pushed home, or the hand gone on past its place on the fore-end. The rest goes with the hand, never
                // past that place: its way back is no pull (a bounce, a hand coming back from past home after up to about 2 s there), its way on past
                // the place is nothing (the fore-end goes no further home). Till it has been still on its place a moment; held still further on for
                // seconds (kRegrip: 6 cm on, about 2.9 s), that's its place.
                g.rest = std::min(dist, g.homeAt);
                if (g.away && g.still >= kStillFor && dist > g.homeAt && dt > 0.0f)
                    g.homeAt += (dist - g.homeAt) * (1.0f - std::exp(-dt / kRegrip));
                if (g.away && g.sinceHome >= kHomeSettle && g.still >= kStillFor && dist <= g.homeAt + kAway)
                    g.away = false;
            } else if (pull >= need && g.speed >= speedNeed) {
                g.free = true;
                next = std::min(pull, travel);
                g.lag = std::max(next - g.drawn, 0.0f);
                g.anchorDist = dist;
                g.anchorPump = next;
                r.forced = locked;
            } else {
                // The rest follows the hand: one pushed past it quickly, one behind it slowly while it's slower than a break (a drift never adds up
                // to a break; a pull at a break's speed keeps it). Closed and cocked, never past the hand's place on the fore-end home: the hand coming
                // back to that place is no pull, however long it was further on.
                if (dt > 0.0f && (pull < 0.0f || g.speed < speedNeed))
                    g.rest += (dist - g.rest) * (1.0f - std::exp(-dt / (pull < 0.0f ? kPushSettle : kDriftSettle)));
                if (locked)
                    g.rest = std::min(g.rest, g.homeAt);
                if (locked && pull >= kKnockAt * need && !g.knocked) {
                    g.knocked = true;
                    r.againstLock = true;
                } else if (pull < kKnockAgain * need) {
                    g.knocked = false;
                }
                r.pull = std::max(pull - kKnockAgain * need, 0.0f);
            }
        } else {
            const float raw = g.anchorPump + (g.anchorDist - dist);
            next = std::clamp(raw, 0.0f, travel);
            if (raw > travel)
                g.anchorDist = dist, g.anchorPump = next;  // (drawn past its stop the hand's extra goes nowhere: the first move back moves it)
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
        g.knocked = false;
        g.free = false;
        g.sinceHome = 0.0f;
        r.pull = 0.0f;
        // Home: the detent holds it again, the hand at rest where it is and settling for kHomeSettle; its place on the fore-end home (homeAt) the
        // hands' distance that has it exactly home (pushed on past it, that's no pull when it comes back: the rest stays there, and goes with it back).
        if (reference) {
            g.homeAt = g.anchorDist + g.anchorPump;
            g.rest = std::min(dist, g.homeAt);
            g.anchorDist = dist;
            g.anchorPump = 0.0f;
            g.away = false;
        }
        next = 0.0f;
    }
    r.pulled = g.pulled;
    g.pump = next;
    // As drawn: where it is, but home by itself at kFinish (no jump of its last centimetre), and a break's jump off home taken up at kCatchUp.
    g.lag = std::max(g.lag - kCatchUp * dt, 0.0f);
    const float want = std::max(g.pump - g.lag, 0.0f);
    if (want < g.drawn)
        g.drawn = std::max(want, g.drawn - kFinish * dt);
    else
        g.drawn = want;
    if (closedByCount) {
        g.drawn = 0.0f;
        g.lag = 0.0f;
        r.closedByCount = true;
    }
    r.pump = g.drawn;
    r.place = g.pump;
    r.outOfBattery = g.pump > home;
    r.state = side < 0 && holder >= 0 ? "held, the game's own reload running: the hand works nothing"
              : side < 0 ? (g.pump > home ? "let go of off home" : "home, nothing on it")
              : !reference ? "held by its front alone: nothing to work it against"
              : f.locked && g.pump <= home ? "home and locked"
              : g.stroked ? (g.pump > home ? "drawn back, the action open" : "the action open")
              : g.pump > home ? "on its way back" : "home";
    return r;
}

}  // namespace pump
