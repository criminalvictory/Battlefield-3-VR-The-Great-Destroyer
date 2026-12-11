// Grenades by hand (src/grenade.h, header only, as src/grenades.cpp runs it) without the game: scripted frames at 72 Hz, a seated body (its neck point
// 1.2 m up, facing the room's -z), each hand's grip pose, squeeze, trigger and the runtime's own speed and turn.
//   p1-p4   build\grenades.txt: every default with no file (grenades off, steer off; the timings from Uprising's probe, the hands through the game's
//           throw), each word, the refusals, comments, a BOM and CR LF
//   t1-t12  the take at the left chest: either hand (the right across), never the right chest or the belly, the refusals (none left, the count not read,
//           a throw with the game, the next not ready, the hand not empty, asleep, scripted, off), a squeeze held into the chest, a hand not seen, not
//           read or the stand-in's, a squeeze held as grenades come on, both at once
//   n1-n12  the pin by the other hand's trigger: hooked near, pulled out by either hand moving, let go first (it stays), a trigger held from firing,
//           its claim on the trigger (near, hooked, none once out), the teeth (off by default; on: bitten and yanked; swept past), a pin hand not seen,
//           a pin hand lost a moment (its claim kept, a pull then hooks), lost past lostMost (no claim unless hooked)
//   r1-r10  the let-go: the pin in (back), a throw, a drop, the look-back past a hand that slowed, the steps between places with no sensors, a wrist
//           flick's spin, a one-frame dip, an unread grip, where it left the hand, the right hand throwing with the left's pin
//   v1-v5   the release velocity's look-back itself: steady, slowing, nothing after the let-go, nothing older than the look-back, by places
//   s1-s8   the safety rules: tracking lost (back after lostMost, not before), the grip opening unseen (steer 1: back past 50 ms, thrown from the last
//           seen place within it; steer 0: thrown), asleep, scripted, none left, off; nothing busy after; one throw at a time; numbers not finite
//   m1-m13  the launch in the game's shot frame: the basis (ShotStart's), there and back, the game's own throw, strength, the cap, a drop, the ratio,
//           the start pulled in, the aim turned (the room's axes never the shot frame's), broken numbers, the start's reach (start game, the default:
//           the game's own start's; start hand: startmost)
//   f1-f5   the flying copy written each frame: at the let-go, a moment on, past the guard, its start kept within the launch's reach (the copy past
//           it, a reach of 0)
//   d1-d9   the game's throw timed: the key let go as the game shows it, at its most without, the grenade out and the data back after, given up
//           (counted from the key's release as if let go at its least), a dud's back, one at a time, since the last, nothing written with steer off,
//           the key held its most (keyfull 1)
//   d10-d17 Uprising's second session (2026-12-02 11:11-11:16: the M67 the weapon 0.069-1.167 s, out at 0.971 s with the game's delays and 0.330 s with
//           both 0, the gun back at 1.222 s and 0.582 s) replayed: steer 0's key, give-up, bridge and next take; the timings from it (a key never
//           taken held 2.14 s, not 3.6); steer 1's data kept the game's SpawnDelay with its delays kept; a grenade out just before the give-up keeping
//           its data's whole stay; both delays 0; the first run's 2.40 s (its picture burst's 1.47 s stall) replayed and explained; keyfull 1 with a
//           1.5 s key and a throw waiting for its release (the give-up and the hide counted from the release); hide 0 hides nothing
//   h1      the game's short switch to its grenade kept from the hands and holsters (ShownSlot)
//   e1      what's seen through the game's throw (grenades.txt "throwview"): the game's own grenade in first person by its draws (7065 from 0 and from
//           7065); the rule leaving it out (grenade::draws::LeaveOut: only while the mod drew the arms this frame or the last); src\skin.cpp holding the
//           arms on the gun through the mod's throw (a rig only with launcher on, no game arm left as sent) and stamping the arms it drew,
//           src\grenades.cpp's gate, the probe's summary past its own 4 s
//   e2-e6   the hands' view through the throw (grenade::ViewHeld): held till the throw's over and the gun's drawn again (91-93 frames, 45-47 with both
//           delays 0), a late gun waited for, never past hide; the second session's pictures 06-08 (the held gun's grip 14.5 cm off at +0.71 s) and
//           src\skin.cpp's latch of the gun through the hold (HeldNow, ThrowHoldsLauncher), src\grenades.cpp's view held and its hide from the key's
//           release; the SMAW kept the gun in hand for the hands through the hold (src\hands.cpp's smawKept: the left glove's owner, its arm, its
//           grips), its rockets and reload by the draw
//   w1-w9   the probe's look for the grenade's flight (grenade.h's watch, src\grenadewalk.h): the regions read, the memory round a place, the second
//           session's C2 replayed (the first 64 by address miss it), the walk on this program's own memory (read-write found, write-combined and
//           read-only never read, its own buffers and stack never taken, each place's window inside its region, before and after, its cap, a slow
//           piece's places never taken), src\grenades.cpp's look, the samples' wipe word by word and the sampling's window
//           (w9 runs after w6 on the same pages; w8 after w7)
//   l1      src\skin.cpp's ShotStart and src\grenade.h's ShotBasis: the basis's lines word for word (the tree this program was built from: its
//           src\ beside its build\; else the working folder's)
//   l2, l3  the review's fixes of 2026-12-02 that only the game runs, read from the same tree: src\grenades.cpp (a drop only steered, a test's dud
//           made or no throw, the dud put back only where the M67's data still names it, no throw mid-way through the launcher's shot or a reload,
//           the hands stale by frames, the probe's written numbers and gravity) and src\hands.cpp (every module leaves a grenade's hand alone)
//   g1      every offset of the game's data grenade.h writes or reads, against bf3_mem.exe's own reflection (build\bf3_mem.exe; SKIP without it);
//           g1b the same against the 2026-12-10 update's (build\bf3_mem_20261210_update.exe): the offsets one for both builds
// The grenade in the hand and the instant throw (src/grenadedraw.h, grenaderows.h, m67rows.h; docs/research/grenade-hand.md):
//   p5-p8   grenades.txt's words for it: their defaults, none of them doing anything with grenades 0, each read, the refusals, instant by steer (and
//           refused with steer 0), the hands' view forced only by a throw's own copy drawn, late and lead, visual and deploy only with the instant copy
//   q1-q3   the body in a hand: the hold a turn, the left's S H Z a turn with either mirror, the hold drawn only once measured (HoldReady), a palm's
//           widening taken off (Rigid along its own axes; HandBone the glove's as handpose puts it on: the old left's 1.15 palm about the hand's
//           middle, either hand), the left body the right's mirror image across the room, never drawn wider
//   q4      the fingers closed onto it in the right hand: the left's grip posed at the right glove's own width and slim (the fingers whole, every bone
//           rigid, the fit's own hand), never the old 0.88; PoseJoints with no slim the new hand (whole, since 2026-12-09)
//   q5      the left's M67 turned over (Z2, "lefthold inverted") only with a finger fit for it (none yet: Z1, the word refused)
//   i1-i5   the pin and ring: with the body, slid out along the pin, onto the index over 3 frames (the left's a turn too; an index slimmed to the old
//           0.88 as handpose slims it: on the finger as drawn, HandBone), falling (the trigger, a grip, 1.0 s), loose, gone
//   i6      the right on the gun's pistol grip pulls the left's pin as before (and either hand, and the teeth); the ring kept at the pin's place on
//           the body, never on an index not drawn
//   k1, k2  the palettes (the pin in one draw, out two), once a frame, eye, pass and view (FirstWins)
//   a1-a5   the copy: from the body as drawn, its flight against a step-by-step one and its spin, a bounce and a rest, broken numbers, the converge
//   o1-o8   the write a lead ahead (proven clear, no answer, a wall, a short line, a line along another way, the guards), the hiding (handed over, the
//           count a frame on, late, stale, blocked), the game's grenade near the copy
//   o9      the path's sweeps tile the copy's flight from the hand whatever the frame's time (72 Hz, 60 Hz, a hitch, a bounce answered late)
//   o10     a grenade already in the world (one dropped at the feet, one by the wall thrown at) never taken for this throw's: handed over by its own
//   l4, l5  src\skin.cpp's draws of it (after the arms' draws, once a pass, Layer 1; the game's own M67 draw taken only for the body or the copy; the
//           copy gone from the game's grenade's first draw near it; a world draw placed only by its own palette; the palm and the ring's index taken
//           without the glove's widening, HandBone) and src\grenades.cpp's copy from the body as drawn (a player's own throw only with the body drawn:
//           else as before; a test's from the hand's point; the hands' view forced only by a throw's own copy drawn; its place watched from its start;
//           its path swept with no gap), read from the tree this program was built from
//   l6      src\hands.cpp's RightGlove: the M67's grip in the right hand posed at the right glove's own width and slim (q4's), read from the same tree
//   l7      src\grenades.cpp's latch (q5's rule, its refusal said) and src\skin.cpp's ring (i6's RingShown), read from the same tree
// Usage: grenadetest   (from the project folder: build\bf3_mem.exe there)
// The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/grenade.h"
#include "../src/grenadedraw.h"
#include "../src/grenaderows.h"
#include "../src/leftlike.h"
#include "../src/grenadewalk.h"
#include "../src/m67rows.h"

namespace {

int g_failed = 0, g_counted = 0, g_skipped = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

void Skip(const char* id, const char* what) {
    std::printf("%-4s SKIP  %s\n", id, what);
    ++g_skipped;
}

bool Near(float a, float b, float tol) { return std::fabs(a - b) <= tol; }
bool Near3(const float* a, const float* b, float tol) { return Near(a[0], b[0], tol) && Near(a[1], b[1], tol) && Near(a[2], b[2], tol); }
float Len(const float* v) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }

constexpr float kDt = 1.0f / 72.0f;
constexpr float kNeck[3] = {0.0f, 1.2f, 0.0f};
// The left chest's middle in the room (the egg's (-0.08, -0.18, 0.12) from the neck, the body facing -z), the right chest's, the belly's.
constexpr float kLeftChest[3] = {-0.08f, 1.02f, -0.12f};
constexpr float kRightChest[3] = {0.08f, 1.02f, -0.12f};
constexpr float kBellyAt[3] = {0.0f, 0.77f, -0.13f};

using namespace grenade;

// Two hands and the body, stepped at 72 Hz.
struct Rig {
    Settings s;
    State st;
    Frame f;
    Rig() {
        s.on = true;
        f.dt = kDt;
        f.awake = true;
        f.body = true;
        std::memcpy(f.neck, kNeck, sizeof(kNeck));
        f.yaw = 0.0f;
        f.count = 3;
        f.sinceThrow = 1e9f;
        for (int k = 0; k < 2; ++k) {
            Hand& h = f.hand[k];
            h.tracked = h.read = h.own = h.empty = true;
            const float at[3] = {k == 0 ? -0.25f : 0.25f, 0.9f, -0.35f};  // resting in front, low
            Place(k, at);
            h.pose[0] = h.pose[5] = h.pose[10] = 1.0f;
        }
        Step();  // (a first frame: every grip read open, so a squeeze after is fresh)
    }
    void Place(int k, const float at[3]) { f.hand[k].pose[3] = at[0], f.hand[k].pose[7] = at[1], f.hand[k].pose[11] = at[2]; }
    const float* At(int k) const { return &f.hand[k].pose[0]; }
    float X(int k) const { return f.hand[k].pose[3]; }
    float Y(int k) const { return f.hand[k].pose[7]; }
    float Z(int k) const { return f.hand[k].pose[11]; }
    Result Step() { return Update(s, f, st); }
    // That hand squeezed (0.95), the frame it crosses kTake.
    Result Squeeze(int k) {
        f.hand[k].squeeze = 0.95f;
        return Step();
    }
    Result Open(int k, int frames = 3) {
        f.hand[k].squeeze = 0.0f;
        Result last, any;
        for (int i = 0; i < frames; ++i) {
            last = Step();
            if (last.event != Event::kNone)
                any = last;
        }
        return any.event != Event::kNone ? any : last;
    }
    // A hand moved in a straight line over seconds (72 Hz: Steps frames), its sensed velocity the line's; the events seen on the way, the last
    // result. keep: its velocity left as the line's after (a swing let go of moving), else 0 (the hand stopped); velocity: the line's.
    static int Steps(float seconds) { return std::max(1, static_cast<int>(seconds * 72.0f + 0.5f)); }
    Result Move(int k, const float to[3], float seconds, Event* seen = nullptr, bool sensed = true, bool keep = false, float* velocity = nullptr) {
        const float from[3] = {X(k), Y(k), Z(k)};
        const int steps = Steps(seconds);
        Result r;
        float v[3];
        for (int a = 0; a < 3; ++a)
            v[a] = (to[a] - from[a]) / (static_cast<float>(steps) * kDt);
        for (int i = 1; i <= steps; ++i) {
            const float u = static_cast<float>(i) / static_cast<float>(steps);
            const float at[3] = {from[0] + (to[0] - from[0]) * u, from[1] + (to[1] - from[1]) * u, from[2] + (to[2] - from[2]) * u};
            Place(k, at);
            f.hand[k].sensed = sensed;
            std::memcpy(f.hand[k].velocity, v, sizeof(v));
            r = Step();
            if (seen && r.event != Event::kNone)
                *seen = r.event;
        }
        if (velocity)
            std::memcpy(velocity, v, sizeof(v));
        if (!keep)
            for (float& c : f.hand[k].velocity)
                c = 0.0f;
        return r;
    }
    // The left (or right) takes one at the left chest: there, squeezed. True if taken.
    bool Take(int k) {
        Place(k, kLeftChest);
        Step();
        return Squeeze(k).event == Event::kTaken;
    }
    // Holding in k: the other hand's grip point brought to `gap` metres from the grenade (along x), its trigger pulled, then pulled `away` more.
    Result PinOut(int k, float gap = 0.05f, float away = 0.07f) {
        const int o = 1 - k;
        float point[3], lever[3];
        GrenadePoint(f.hand[k], k, s.offset, point, lever);
        const float sign = k == 0 ? 1.0f : -1.0f;  // (the pin hand on the grenade's far side from the holder)
        const float at[3] = {point[0] + sign * gap, point[1], point[2]};
        Place(o, at);
        f.hand[o].trigger = 0.0f;
        Step();
        f.hand[o].trigger = 0.9f;
        Step();
        const float to[3] = {at[0] + sign * away, at[1], at[2]};
        Event seen = Event::kNone;
        Result r = Move(o, to, 0.1f, &seen);
        f.hand[o].trigger = 0.0f;
        Step();
        r.event = seen;
        return r;
    }
};

const char* Ev(Event e) { return EventName(e); }

// ---- p: grenades.txt ----
void RowsParse() {
    {
        ParseReport rep;
        const Settings s = Parse(nullptr, 0, &rep);
        Report("p1", "no grenades.txt: every default (grenades off, steer off, delays zero, camera the game's, the start the game's reach, 1.8 m/s, "
                     "strength 1.5, cap 18.25 m/s)",
               !s.on && !s.steer && s.zeroDelay && s.camera && s.fly && !s.startHand && s.throwSpeed == 1.8f && s.strength == 1.5f && s.ratio == 1.0f &&
                   s.most == 18.25f && s.teeth && s.pinReach == 0.12f && s.pinPull == 0.05f && s.lookBack == 0.15f && s.window == 0.08f && rep.lines == 0,
               "on %d steer %d delays %s camera %s start %s throwspeed %.2f strength %.2f ratio %.2f most %.2f teeth %d", s.on, s.steer,
               s.zeroDelay ? "zero" : "game", s.camera ? "game" : "off", s.startHand ? "hand" : "game", s.throwSpeed, s.strength, s.ratio, s.most, s.teeth);
        // The timings from Uprising's second session (2026-12-02, grenade.h's probe::): the key held at least its 0.16 s, given up 2.0 s after the key (its
        // grenade out at 0.94-0.97 s with the game's delays), the switch kept from the hands 2.0 s (it lasts to 1.17 s, the gun back at 1.22 s); through
        // the game's throw the game's own view (throwview game) till a session's pictures pass with "throwview hands" (its pictures of 2026-12-02 failed).
        Report("p1", "no grenades.txt: the timings from Uprising's second session (the key at least its 0.16 s, given up at 2.0 s, a second past the measured "
                     "0.97 s; the switch kept from the hands 2.0 s, past its 1.17 s and the gun's 1.22 s; the data back 0.3 s after the grenade's out) and "
                     "the game's own view through its throw (throwview game: the hands' failed the session's pictures)",
               s.keyLeast == probe::kTap && s.keyMost == 0.30f && s.spawnMost == 2.0f && s.hideFor == 2.0f && s.restoreAfter == 0.30f && !s.throwHands &&
                   s.spawnMost >= probe::kOut + 1.0f && s.hideFor >= probe::kGunBack + 0.5f && s.readyAfter == 1.0f,
               "key %.2f-%.2f s, given up %.1f s, hide %.1f s, restore %.2f s, ready %.1f s, throwview %s", s.keyLeast, s.keyMost, s.spawnMost, s.hideFor,
               s.restoreAfter, s.readyAfter, s.throwHands ? "hands" : "game");
    }
    {
        const char text[] =
            "grenades 1\nsteer on\ndelays game\ncamera off\nfly 0\nthrowspeed 2.2\nstrength 1.2\nratio 0.83\nmost 22\nchest 0.05\npin 0.1 0.06\nteeth 1\n"
            "mouth 0.12 0.2 0.2\nlookback 0.2 0.1\noffset 0.04\nlost 0.3\nletgo 3\nready 0.8\nstartmost 0.7\nguard 4\nspawn 3\nkey 0.06 0.4\nrestore 0.5\n"
            "hide 2\nbuzz 0.5\nlog 1\nkeyfull 1\nstart hand\nthrowview game\n";
        ParseReport rep;
        const Settings s = Parse(text, sizeof(text) - 1, &rep);
        const bool ok = s.on && s.steer && !s.zeroDelay && !s.camera && !s.fly && s.throwSpeed == 2.2f && s.strength == 1.2f && s.ratio == 0.83f &&
                        s.most == 22.0f && s.chestMore == 0.05f && s.pinReach == 0.1f && s.pinPull == 0.06f && s.teeth && s.mouthReach == 0.12f &&
                        s.biteSeconds == 0.2f && s.mouthPull == 0.2f && s.lookBack == 0.2f && s.window == 0.1f && s.offset == 0.04f && s.lostMost == 0.3f &&
                        s.letGoFrames == 3 && s.readyAfter == 0.8f && s.startMost == 0.7f && s.guard == 4.0f && s.spawnMost == 3.0f && s.keyLeast == 0.06f &&
                        s.keyMost == 0.4f && s.restoreAfter == 0.5f && s.hideFor == 2.0f && s.buzz == 0.5f && s.log && s.keyFull && s.startHand && !s.throwHands;
        const char back[] = "start hand\nstart game\nthrowview game\nthrowview hands\n";
        const Settings g = Parse(back, sizeof(back) - 1);
        Report("p2", "every word read as written (and \"start game\" after \"start hand\", \"throwview hands\" after \"game\": each the later)",
               ok && rep.read == 29 && rep.refused == 0 && !g.startHand && g.throwHands, "%d lines, %d read, %d refused; start game after hand: %s; throwview: %s",
               rep.lines, rep.read, rep.refused, g.startHand ? "hand" : "game", g.throwHands ? "hands" : "game");
    }
    {
        const char text[] = "grenades maybe\nthrowspeed 9\nstrength\nwings 1\npin 0.5 0.01\nlookback 0.05 0.1\nletgo 1.5\nsteer 1\n";
        ParseReport rep;
        const Settings s = Parse(text, sizeof(text) - 1, &rep);
        Report("p3", "words refused (a switch not 0/1, out of range, a number missing, unknown, a window longer than its look-back, frames not whole): "
                     "each as it was, the good line read",
               rep.refused == 7 && rep.read == 1 && s.steer && !s.on && s.throwSpeed == 1.8f && s.strength == 1.5f && s.pinReach == 0.12f && s.letGoFrames == 2,
               "%d refused, %d read; first: %s", rep.refused, rep.read, rep.why[0]);
    }
    {
        const char text[] = "\xEF\xBB\xBF# grenades by hand\r\n\r\ngrenades 1   # on\r\n   steer 0\r\n";
        ParseReport rep;
        const Settings s = Parse(text, sizeof(text) - 1, &rep);
        Report("p4", "a BOM, comments, blank lines and CR LF", s.on && !s.steer && rep.read == 2 && rep.refused == 0, "%d lines, %d read, %d refused", rep.lines,
               rep.read, rep.refused);
    }
}

// ---- t: the take ----
void RowsTake() {
    {
        Rig g;
        g.Place(0, kLeftChest);
        const Result before = g.Step();
        const Result r = g.Squeeze(0);
        Report("t1", "the left hand's fresh squeeze at the left chest takes one; the chest is that hand's before the squeeze (no prompt's use takes it)",
               before.atChest[0] && r.event == Event::kTaken && r.side == 0 && r.holding && r.busy[0] && !r.busy[1] && g.st.holding,
               "before: at the chest %d (Size %.2f); the squeeze: %s, side %d, busy %d %d", before.atChest[0], before.chestSize[0], Ev(r.event), r.side,
               r.busy[0], r.busy[1]);
    }
    {
        Rig g;
        const bool took = g.Take(1);
        Report("t2", "the right hand reaching across takes one at the left chest (either hand)", took && g.st.side == 1, "taken %d, side %d", took, g.st.side);
    }
    {
        Rig g;
        g.Place(0, kRightChest);
        g.Step();
        const Result r = g.Squeeze(0);
        Rig h;
        h.Place(0, kBellyAt);
        h.Step();
        const Result b = h.Squeeze(0);
        Report("t3", "never at the right chest (C4 and claymores) nor at the belly (the magazines)", r.event == Event::kNone && b.event == Event::kNone &&
                                                                                                        !r.atChest[0] && !b.atChest[0],
               "right chest: %s (Size %.2f); belly: %s (Size %.2f)", Ev(r.event), r.chestSize[0], Ev(b.event), b.chestSize[0]);
    }
    {
        // Between the chest and the belly: the chest's grown egg reaches 3 cm under its own, the belly's zone starts lower: the nearer by Size has it.
        // 6.5 cm under the chest's middle (the reach test's squeezes there were 5-6 cm under it).
        Rig g;
        const float low[3] = {-0.08f, kNeck[1] - 0.245f, -0.12f};
        g.Place(0, low);
        g.Step();
        const Result r = g.Squeeze(0);
        float fromNeck[3];
        FromNeck(low, kNeck, 0.0f, fromNeck);
        float size = 0.0f;
        const bool chest = AtChest(fromNeck, 0.03f, &size);
        Report("t4", "6.5 cm under the chest's middle (the reach test's squeezes were 5-6 cm under it): the grown chest's, not the belly's",
               chest && r.event == Event::kTaken && size < ammozone::Size(fromNeck), "chest Size %.2f, belly Size %.2f: %s", size, ammozone::Size(fromNeck),
               Ev(r.event));
    }
    {
        struct Case {
            const char* name;
            int count;
            bool pending;
            float since;
            Why want;
        };
        const Case cases[] = {{"none left", 0, false, 1e9f, Why::kNoGrenades},
                              {"the count not read", -1, false, 1e9f, Why::kCountUnread},
                              {"a throw with the game", 2, true, 1e9f, Why::kPending},
                              {"the next not ready (0.5 s after a throw)", 2, false, 0.5f, Why::kNotReady}};
        int wrong = 0;
        std::string list;
        for (const Case& c : cases) {
            Rig g;
            g.f.count = c.count;
            g.f.throwPending = c.pending;
            g.f.sinceThrow = c.since;
            g.Place(0, kLeftChest);
            const Result before = g.Step();
            const Result r = g.Squeeze(0);
            const bool ok = r.event == Event::kNone && r.refusedSide == 0 && r.refused == c.want && !before.atChest[0] && !r.busy[0];
            wrong += !ok;
            list += std::string(list.empty() ? "" : "; ") + c.name + ": " + (ok ? "refused" : "WRONG") + " (" + WhyWords(r.refused) + ")";
        }
        Report("t5", "refused, said why, the chest no prompt's then: none left, the count not read, a throw with the game, the next not ready", wrong == 0, "%s",
               list.c_str());
    }
    {
        Rig g;
        g.f.hand[0].squeeze = 0.95f;  // squeezed out in front ...
        g.Step();
        Event seen = Event::kNone;
        g.Move(0, kLeftChest, 0.3f, &seen);  // ... and brought into the chest held
        const Result r = g.Step();
        Report("t6", "a squeeze held into the chest takes nothing (only a fresh one there)", seen == Event::kNone && r.event == Event::kNone && !g.st.holding,
               "on the way: %s; there: %s", Ev(seen), Ev(r.event));
    }
    {
        Rig g;
        g.f.hand[0].empty = false;  // (the gun's front in it, a magazine, a quick-time key's squeeze)
        g.Place(0, kLeftChest);
        const Result before = g.Step();
        const Result r = g.Squeeze(0);
        Report("t7", "a hand that holds something (or whose squeeze is another's) takes nothing", r.event == Event::kNone && r.refused == Why::kNotEmpty &&
                                                                                                  !before.atChest[0],
               "%s (%s)", Ev(r.event), WhyWords(r.refused));
    }
    {
        int took = 0;
        const char* names[3] = {"not seen", "not read", "the stand-in's"};
        for (int c = 0; c < 3; ++c) {
            Rig g;
            g.Place(0, kLeftChest);
            g.Step();
            if (c == 0)
                g.f.hand[0].tracked = false;
            if (c == 1)
                g.f.hand[0].read = false;
            if (c == 2)
                g.f.hand[0].own = false;
            const Result r = g.Squeeze(0);
            took += r.event == Event::kTaken || r.atChest[0];
        }
        Report("t8", "a hand not seen, not read, or the stand-in's takes nothing (and has no chest)", took == 0, "%d of 3 took (%s, %s, %s)", took, names[0],
               names[1], names[2]);
    }
    {
        Rig g, h;
        g.f.awake = false;
        h.f.frozen = true;
        g.Place(0, kLeftChest);
        h.Place(0, kLeftChest);
        g.Step(), h.Step();
        const Result a = g.Squeeze(0), b = h.Squeeze(0);
        Report("t9", "free hands asleep, a scripted moment: nothing taken, said why", a.event == Event::kNone && a.refused == Why::kAsleep &&
                                                                                      b.event == Event::kNone && b.refused == Why::kScripted,
               "asleep: %s; scripted: %s", WhyWords(a.refused), WhyWords(b.refused));
    }
    {
        Rig g;
        g.s.on = false;
        g.Place(0, kLeftChest);
        const Result before = g.Step();
        const Result r = g.Squeeze(0);
        Report("t10", "grenades off: nothing at all (no take, no chest, nothing busy)", r.event == Event::kNone && !before.atChest[0] && !r.busy[0] &&
                                                                                       r.refusedSide < 0,
               "%s", Ev(r.event));
    }
    {
        // Grenades coming on with the left already squeezing at the chest: no take until it opens and closes again.
        Settings s;
        s.on = true;
        State st;
        Frame f;
        f.dt = kDt, f.awake = true, f.body = true, f.count = 3;
        std::memcpy(f.neck, kNeck, sizeof(kNeck));
        Hand& h = f.hand[0];
        h.tracked = h.read = h.own = h.empty = true;
        h.pose[0] = h.pose[5] = h.pose[10] = 1.0f;
        h.pose[3] = kLeftChest[0], h.pose[7] = kLeftChest[1], h.pose[11] = kLeftChest[2];
        h.squeeze = 0.95f;
        const Result first = Update(s, f, st);
        const Result second = Update(s, f, st);
        h.squeeze = 0.1f;
        Update(s, f, st);
        h.squeeze = 0.95f;
        const Result again = Update(s, f, st);
        Report("t11", "a squeeze held as grenades come on takes nothing till it opens and closes again", first.event == Event::kNone &&
                                                                                                         second.event == Event::kNone &&
                                                                                                         again.event == Event::kTaken,
               "first %s, second %s, after opening %s", Ev(first.event), Ev(second.event), Ev(again.event));
    }
    {
        Rig g;
        g.Place(0, kLeftChest);
        const float right[3] = {kLeftChest[0] + 0.03f, kLeftChest[1], kLeftChest[2]};
        g.Place(1, right);
        g.Step();
        g.f.hand[0].squeeze = g.f.hand[1].squeeze = 0.95f;
        const Result r = g.Step();
        Report("t12", "both hands squeezing at the chest in one frame: one grenade, the left's", r.event == Event::kTaken && r.side == 0 && r.busy[0] &&
                                                                                                 !r.busy[1],
               "%s by %d", Ev(r.event), r.side);
    }
}

// ---- n: the pin ----
void RowsPin() {
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        g.Place(1, at);
        const Result close = g.Step();
        g.f.hand[1].trigger = 0.9f;
        const Result hooked = g.Step();
        Report("n1", "the other hand's trigger pulled 5 cm from the grenade hooks the ring; its trigger the ring's (it fires nothing)",
               close.triggerTaken[1] && hooked.event == Event::kHooked && hooked.hooked && hooked.triggerTaken[1] && !hooked.triggerTaken[0] && !hooked.armed,
               "near: the trigger the ring's %d; pulled: %s, hooked %d", close.triggerTaken[1], Ev(hooked.event), hooked.hooked);
        const float away[3] = {at[0] + 0.07f, at[1], at[2]};
        Event seen = Event::kNone;
        const Result out = g.Move(1, away, 0.1f, &seen);
        Report("n2", "pulled 7 cm further with the trigger held: the pin is out; the trigger no longer the ring's", seen == Event::kPinPulled && out.armed &&
                                                                                                                       !out.triggerTaken[1] && !out.hooked,
               "%s, armed %d, the trigger the ring's %d", Ev(seen), out.armed, out.triggerTaken[1]);
    }
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at[3] = {point[0] + 0.04f, point[1], point[2]};
        g.Place(1, at);
        g.Step();
        g.f.hand[1].trigger = 0.9f;
        g.Step();
        // The grenade yanked away from a still pin hand.
        const float to[3] = {g.X(0) - 0.08f, g.Y(0), g.Z(0)};
        Event seen = Event::kNone;
        const Result r = g.Move(0, to, 0.1f, &seen);
        Report("n3", "the grenade hand yanked away from a still finger: out as well", seen == Event::kPinPulled && r.armed, "%s", Ev(seen));
    }
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        g.Place(1, at);
        g.Step();
        g.f.hand[1].trigger = 0.9f;
        g.Step();
        g.f.hand[1].trigger = 0.1f;
        const Result let = g.Step();
        const float away[3] = {at[0] + 0.1f, at[1], at[2]};
        g.Move(1, away, 0.1f);
        const Result r = g.Step();
        Report("n4", "the trigger let go before the pull: the ring let go, the pin stays in", let.event == Event::kUnhooked && !r.armed && !r.hooked,
               "%s; after pulling away: armed %d", Ev(let.event), r.armed);
    }
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float away40[3] = {point[0] + 0.40f, point[1], point[2]};
        g.Place(1, away40);
        g.Step();
        g.f.hand[1].trigger = 0.9f;  // firing the gun, 40 cm away
        g.Step();
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        Event seen = Event::kNone;
        g.Move(1, at, 0.2f, &seen);  // brought near with the trigger still held
        const Result held = g.Step();
        g.f.hand[1].trigger = 0.1f;
        g.Step();
        g.f.hand[1].trigger = 0.9f;
        const Result again = g.Step();
        Report("n5", "a trigger held from firing, brought to the grenade, hooks nothing; let go and pulled again there, it hooks",
               seen == Event::kNone && !held.hooked && again.event == Event::kHooked, "brought near: %s, hooked %d; pulled again: %s", Ev(seen), held.hooked,
               Ev(again.event));
    }
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at20[3] = {point[0] + 0.20f, point[1], point[2]};
        const float at15[3] = {point[0] + 0.15f, point[1], point[2]};
        const float at10[3] = {point[0] + 0.10f, point[1], point[2]};
        g.Place(1, at20);
        const Result r20 = g.Step();
        g.Place(1, at15);
        const Result r15 = g.Step();
        g.f.hand[1].trigger = 0.9f;  // pulled at 15 cm: claimed, not hooked yet
        const Result p15 = g.Step();
        g.Place(1, at10);  // brought in with it held: hooked there
        const Result r10 = g.Step();
        Report("n6", "the trigger's claim: none at 20 cm, the ring's at 15 cm (pinReach + 5 cm); a pull begun there hooks as it comes within 12 cm",
               !r20.triggerTaken[1] && r15.triggerTaken[1] && p15.triggerTaken[1] && !p15.hooked && r10.event == Event::kHooked,
               "20 cm: %d; 15 cm: %d, pulled: hooked %d; 10 cm: %s", r20.triggerTaken[1], r15.triggerTaken[1], p15.hooked, Ev(r10.event));
    }
    {
        Rig g;
        g.Take(0);
        // The head: eyes at (0, 1.3, 0) looking along -z (identity), the mouth 8 cm below and 9 cm ahead.
        g.f.head = true;
        g.f.headPose[0] = g.f.headPose[5] = g.f.headPose[10] = 1.0f;
        g.f.headPose[3] = 0.0f, g.f.headPose[7] = 1.3f, g.f.headPose[11] = 0.0f;
        const float mouth[3] = {-g.s.offset, 1.22f, -0.09f};  // (the grip so the grenade's middle is at the mouth)
        g.Move(0, mouth, 0.2f);
        g.s.teeth = false;  // (on by default since 2026-12-09: n7 checks that "teeth 0" turns it off)
        Result r;
        for (int i = 0; i < 36; ++i)
            r = g.Step();
        Report("n7", "teeth 0: the grenade at the mouth half a second does nothing", !r.bitten && !r.armed, "bitten %d, armed %d", r.bitten,
               r.armed);
        g.s.teeth = true;
        Event seen = Event::kNone;
        for (int i = 0; i < 18; ++i) {
            r = g.Step();
            if (r.event != Event::kNone)
                seen = r.event;
        }
        const Event bite = seen;
        const float away[3] = {-0.25f, 1.0f, -0.35f};
        seen = Event::kNone;
        r = g.Move(0, away, 0.15f, &seen);
        Report("n8", "teeth 1: held at the mouth 0.15 s the pin is in the teeth; yanked away 18 cm, it's out (by the teeth)", bite == Event::kBitten &&
                                                                                                                                  seen == Event::kPinPulled && r.armed,
               "%s, then %s", Ev(bite), Ev(seen));
    }
    {
        Rig g;
        g.s.teeth = true;
        g.Take(0);
        g.f.head = true;
        g.f.headPose[0] = g.f.headPose[5] = g.f.headPose[10] = 1.0f;
        g.f.headPose[7] = 1.3f;
        const float mouth[3] = {-g.s.offset, 1.22f, -0.09f};
        const float past[3] = {-g.s.offset + 0.3f, 1.22f, -0.09f};
        g.Move(0, mouth, 0.05f);
        const Result r = g.Move(0, past, 0.05f);
        Report("n9", "teeth 1: swept past the mouth quickly, nothing bitten", !r.bitten && !r.armed, "bitten %d", r.bitten);
    }
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        g.Place(1, at);
        g.f.hand[1].tracked = false;
        g.Step();
        g.f.hand[1].trigger = 0.9f;
        const Result r = g.Step();
        Report("n10", "a pin hand not seen since the take (lost as it came near) hooks nothing and claims no trigger", !r.hooked && !r.triggerTaken[1],
               "hooked %d, the trigger the ring's %d", r.hooked, r.triggerTaken[1]);
    }
    {
        // Controllers held together lose their cameras' sight for a frame or more (inside-out tracking): the claim and a pull go by the places last seen.
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        g.Place(1, at);
        const Result seen = g.Step();
        g.f.hand[1].tracked = false;
        const Result lost = g.Step();
        g.f.hand[1].trigger = 0.9f;  // pulled while it's lost
        const Result pulled = g.Step();
        g.f.hand[0].tracked = false;  // the holder lost a frame too
        const Result both = g.Step();
        g.f.hand[0].tracked = g.f.hand[1].tracked = true;
        const float away[3] = {at[0] + 0.07f, at[1], at[2]};
        Event out = Event::kNone;
        g.Move(1, away, 0.1f, &out);
        Report("n11", "a pin hand seen near, then lost (controllers held together): its trigger still the ring's (no stray round), a pull begun then "
                      "hooks, the holder lost a frame too keeps it; the pin out once both are seen and pulled apart",
               seen.triggerTaken[1] && lost.triggerTaken[1] && pulled.event == Event::kHooked && pulled.triggerTaken[1] && both.hooked &&
                   both.triggerTaken[1] && !both.armed && out == Event::kPinPulled,
               "seen %d; lost %d; pulled: %s (the ring's %d); the holder lost too: hooked %d, the ring's %d, out %d; apart: %s", seen.triggerTaken[1],
               lost.triggerTaken[1], Ev(pulled.event), pulled.triggerTaken[1], both.hooked, both.triggerTaken[1], both.armed, Ev(out));
    }
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        g.Place(1, at);
        g.Step();
        g.f.hand[1].tracked = false;
        Result r, at20;
        for (int i = 0; i < 22; ++i) {  // 0.31 s lost, past lostMost (0.25 s)
            r = g.Step();
            if (i == 13)
                at20 = r;  // 0.19 s
        }
        g.f.hand[1].trigger = 0.9f;
        const Result late = g.Step();
        // Hooked, then lost past lostMost with the trigger held: still the ring's (a hooked trigger is the ring's till it's let go).
        Rig h;
        h.Take(0);
        GrenadePoint(h.f.hand[0], 0, h.s.offset, point, lever);
        const float at2[3] = {point[0] + 0.05f, point[1], point[2]};
        h.Place(1, at2);
        h.Step();
        h.f.hand[1].trigger = 0.9f;
        const Result hooked = h.Step();
        h.f.hand[1].tracked = false;
        Result held;
        for (int i = 0; i < 22; ++i)
            held = h.Step();
        Report("n12", "lost past lostMost (0.31 s) unhooked: no claim, a pull hooks nothing (its place too old); hooked and lost as long: still the ring's",
               at20.triggerTaken[1] && !r.triggerTaken[1] && !late.hooked && !late.triggerTaken[1] && hooked.event == Event::kHooked && held.hooked &&
                   held.triggerTaken[1],
               "0.19 s: the ring's %d; 0.31 s: %d; pulled then: hooked %d; hooked and lost: hooked %d, the ring's %d", at20.triggerTaken[1],
               r.triggerTaken[1], late.hooked, held.hooked, held.triggerTaken[1]);
    }
}

// ---- r: the let-go ----
void RowsRelease() {
    {
        Rig g;
        g.Take(0);
        const float to[3] = {-0.3f, 1.1f, -0.5f};
        g.Move(0, to, 0.3f);
        const Result r = g.Open(0);
        Report("r1", "the pin in, let go anywhere: back to the chest (never a throw)", r.event == Event::kPutBack && r.why == Why::kPinIn && !g.st.holding,
               "%s (%s)", Ev(r.event), WhyWords(r.why));
    }
    {
        Rig g;
        g.Take(0);
        g.PinOut(0);
        // 0.5 m forward and up in 0.1 s (about 5 m/s), let go moving.
        const float to[3] = {g.X(0), g.Y(0) + 0.2f, g.Z(0) - 0.46f};
        float want[3];
        g.Move(0, to, 0.1f, nullptr, true, true, want);
        const Result r = g.Open(0);
        Report("r2", "the pin out, let go mid-swing at 5 m/s: thrown, at the hand's own sensed velocity", r.event == Event::kThrown && r.sensedVelocity &&
                                                                                                             Near3(r.velocity, want, 0.2f) && r.side == 0,
               "%s at %.2f m/s (%.2f %.2f %.2f), wanted %.2f (%.2f %.2f %.2f)", Ev(r.event), r.speed, r.velocity[0], r.velocity[1], r.velocity[2], Len(want),
               want[0], want[1], want[2]);
    }
    {
        Rig g;
        g.Take(0);
        g.PinOut(0);
        const float to[3] = {g.X(0), g.Y(0), g.Z(0) - 0.08f};
        g.Move(0, to, 0.1f, nullptr, true, true);  // 0.8 m/s, let go moving
        const Result r = g.Open(0);
        Report("r3", "the pin out, let go slowly (0.8 m/s, under 1.8): dropped at the hand", r.event == Event::kDropped && r.speed < 1.8f, "%s at %.2f m/s",
               Ev(r.event), r.speed);
    }
    {
        // 6 m/s for 0.1 s, then the hand slows to 1 m/s over the last 3 frames as the fingers open.
        Rig g;
        g.Take(0);
        g.PinOut(0);
        for (int i = 0; i < 7; ++i) {
            const float at[3] = {g.X(0), g.Y(0), g.Z(0) - 6.0f * kDt};
            g.Place(0, at);
            g.f.hand[0].sensed = true;
            g.f.hand[0].velocity[2] = -6.0f;
            g.Step();
        }
        for (int i = 0; i < 3; ++i) {
            const float at[3] = {g.X(0), g.Y(0), g.Z(0) - 1.0f * kDt};
            g.Place(0, at);
            g.f.hand[0].velocity[2] = -1.0f;
            g.Step();
        }
        const Result r = g.Open(0);
        Report("r4", "the look-back: a 6 m/s swing that slows to 1 m/s in its last 3 frames is thrown at 6 m/s (the fastest 80 ms of the last 150)",
               r.event == Event::kThrown && Near(r.speed, 6.0f, 0.3f), "%s at %.2f m/s", Ev(r.event), r.speed);
    }
    {
        Rig g;
        g.Take(0);
        g.PinOut(0);
        const float to[3] = {g.X(0), g.Y(0), g.Z(0) - 0.4f};
        g.Move(0, to, 0.1f, nullptr, false);  // no sensors: 0.4 m in 7 frames (the hand stops as it lets go)
        g.f.hand[0].sensed = false;
        const Result r = g.Open(0);
        const float want = 0.4f / (static_cast<float>(Rig::Steps(0.1f)) * kDt);
        Report("r5", "no sensors (the runtime gives no speed): the steps between the places", r.event == Event::kThrown && !r.sensedVelocity &&
                                                                                                   Near(r.speed, want, 0.3f),
               "%s at %.2f m/s, wanted %.2f", Ev(r.event), r.speed, want);
    }
    {
        // A wrist flick: the controller still, turning 20 rad/s about its up: the grenade 3.5 cm out of the left palm moves 0.7 m/s.
        Rig g;
        g.Take(0);
        g.PinOut(0);
        for (int i = 0; i < 8; ++i) {
            g.f.hand[0].sensed = true;
            g.f.hand[0].velocity[0] = g.f.hand[0].velocity[1] = g.f.hand[0].velocity[2] = 0.0f;
            g.f.hand[0].spin[0] = 0.0f, g.f.hand[0].spin[1] = 20.0f, g.f.hand[0].spin[2] = 0.0f;
            g.Step();
        }
        const Result r = g.Open(0);
        const float want[3] = {0.0f, 0.0f, -20.0f * g.s.offset};
        Report("r6", "a wrist flick counts: the hand's spin times the grenade's offset from the controller", Near3(r.velocity, want, 0.02f),
               "(%.3f %.3f %.3f) m/s, wanted (%.3f %.3f %.3f)", r.velocity[0], r.velocity[1], r.velocity[2], want[0], want[1], want[2]);
    }
    {
        Rig g;
        g.Take(0);
        g.f.hand[0].squeeze = 0.2f;
        const Result dip = g.Step();
        g.f.hand[0].squeeze = 0.9f;
        g.Step();
        const bool still = g.st.holding;
        const Result r = g.Open(0, 2);
        Report("r7", "a one-frame dip of the grip is no let-go; two frames are", dip.event == Event::kNone && still && r.event == Event::kPutBack,
               "the dip: %s, still holding %d; two frames: %s", Ev(dip.event), still, Ev(r.event));
    }
    {
        Rig g;
        g.Take(0);
        g.f.hand[0].read = false;
        g.f.hand[0].squeeze = 0.0f;
        Result r;
        for (int i = 0; i < 6; ++i)
            r = g.Step();
        Report("r8", "an unread grip is never a let-go (the headset's session not focused)", r.event == Event::kNone && g.st.holding, "%s, holding %d",
               Ev(r.event), g.st.holding);
    }
    {
        Rig g;
        g.Take(0);
        g.PinOut(0);
        const float to[3] = {g.X(0), g.Y(0) + 0.1f, g.Z(0) - 0.4f};
        g.Move(0, to, 0.1f);
        float at[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, at, lever);
        g.f.hand[0].velocity[2] = -5.0f;
        g.f.hand[0].squeeze = 0.0f;
        g.Step();  // the first open frame: here
        const float later[3] = {g.X(0), g.Y(0), g.Z(0) - 0.1f};
        g.Place(0, later);
        const Result r = g.Step();  // the let-go, a frame on
        Report("r9", "where it left the hand: its place as the grip opened, not a frame later", r.event == Event::kThrown && Near3(r.point, at, 1e-4f),
               "(%.3f %.3f %.3f), opened at (%.3f %.3f %.3f)", r.point[0], r.point[1], r.point[2], at[0], at[1], at[2]);
    }
    {
        Rig g;
        g.Take(1);
        const Result pin = g.PinOut(1);
        const float to[3] = {g.X(1), g.Y(1) + 0.2f, g.Z(1) - 0.5f};
        g.Move(1, to, 0.1f);
        g.f.hand[1].velocity[2] = -5.0f;
        const Result r = g.Open(1);
        Report("r10", "either hand: the right takes, the left's trigger pulls the pin, the right throws", pin.event == Event::kPinPulled &&
                                                                                                             r.event == Event::kThrown && r.side == 1,
               "pin: %s; let go: %s by %d", Ev(pin.event), Ev(r.event), r.side);
    }
}

// ---- v: the look-back itself ----
void RowsLookback() {
    Sample ring[kSamples];
    const auto fill = [&](int n, float speedAt(int), bool sensed, int& next) {
        next = 0;
        for (int i = 0; i < n; ++i) {
            Sample& s = ring[next];
            s = Sample{};
            s.t = static_cast<float>(i) * kDt;
            s.sensed = sensed;
            s.velocity[2] = -speedAt(i);
            s.point[2] = i == 0 ? 0.0f : ring[(next - 1 + kSamples) % kSamples].point[2] - speedAt(i) * kDt;
            next = (next + 1) % kSamples;
        }
    };
    int next = 0;
    fill(30, [](int) { return 4.0f; }, true, next);
    const float at = 29 * kDt;
    const Release a = ReleaseVelocity(ring, 30, next, at, 0.15f, 0.08f);
    Report("v1", "steady 4 m/s: 4 m/s", a.ok && a.sensed && Near(a.speed, 4.0f, 1e-3f), "%.3f m/s from %d samples", a.speed, a.used);
    fill(30, [](int i) { return i < 25 ? 7.0f : 1.0f; }, true, next);
    const Release b = ReleaseVelocity(ring, 30, next, at, 0.15f, 0.08f);
    Report("v2", "7 m/s then 1 m/s in the last 5 frames: the fastest window (7 m/s, ending before the slowing)", b.ok && Near(b.speed, 7.0f, 1e-3f) &&
                                                                                                                  b.endsAgo > 4 * kDt - 1e-3f,
           "%.3f m/s, its window ending %.3f s before", b.speed, b.endsAgo);
    fill(30, [](int i) { return i < 25 ? 2.0f : 9.0f; }, true, next);
    const Release c = ReleaseVelocity(ring, 30, next, 24 * kDt, 0.15f, 0.08f);
    Report("v3", "nothing after the let-go counts (9 m/s after it, 2 before: 2)", c.ok && Near(c.speed, 2.0f, 1e-3f), "%.3f m/s", c.speed);
    fill(30, [](int i) { return i < 10 ? 9.0f : 2.0f; }, true, next);
    const Release d = ReleaseVelocity(ring, 30, next, at, 0.15f, 0.08f);
    Report("v4", "nothing older than the look-back counts (9 m/s 0.27 s before the let-go, 2 since: 2)", d.ok && Near(d.speed, 2.0f, 1e-3f), "%.3f m/s",
           d.speed);
    fill(30, [](int) { return 5.0f; }, false, next);
    const Release e = ReleaseVelocity(ring, 30, next, at, 0.15f, 0.08f);
    Report("v5", "no sensors: the step over the window by the places (5 m/s)", e.ok && !e.sensed && Near(e.speed, 5.0f, 1e-2f), "%.3f m/s", e.speed);
}

// ---- s: the safety rules ----
void RowsSafety() {
    {
        Rig g;
        g.Take(0);
        g.PinOut(0);
        g.f.hand[0].tracked = false;
        Result r;
        bool heldAt20 = false;
        for (int i = 0; i < 20; ++i) {
            r = g.Step();
            if (i == 13)  // 0.19 s unseen: still held
                heldAt20 = g.st.holding;
            if (r.event != Event::kNone)
                break;
        }
        Report("s1", "the holding hand not seen: still held at 0.19 s, back to the chest past 0.25 s, never thrown (the pin out too)",
               heldAt20 && r.event == Event::kPutBack && r.why == Why::kUnseen, "%s (%s)", Ev(r.event), WhyWords(r.why));
    }
    {
        Rig g;
        g.s.steer = true;
        g.Take(0);
        g.PinOut(0);
        const float to[3] = {g.X(0), g.Y(0) + 0.2f, g.Z(0) - 0.5f};
        g.Move(0, to, 0.1f);
        g.f.hand[0].velocity[2] = -6.0f;
        g.f.hand[0].tracked = false;  // lost behind the shoulder ...
        for (int i = 0; i < 4; ++i)   // ... 56 ms before the fingers open
            g.Step();
        const Result r = g.Open(0);
        Report("s2", "steer 1: the grip opening with the hand lost 56 ms (past kSeenAtLetGo's 50 ms: its place is the start): back, never thrown from "
                     "a stale place (the pin out, a fast swing)",
               r.event == Event::kPutBack && r.why == Why::kOpenedUnseen, "%s (%s)", Ev(r.event), WhyWords(r.why));
    }
    {
        Rig g;
        g.s.steer = true;
        g.Take(0);
        g.PinOut(0);
        const float to[3] = {g.X(0), g.Y(0) + 0.2f, g.Z(0) - 0.46f};
        g.Move(0, to, 0.1f, nullptr, true, true);
        float last[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, last, lever);
        g.f.hand[0].tracked = false;  // the throw's speed blurs the cameras as the fingers open
        const Result r = g.Open(0, 2);
        Report("s7", "steer 1: lost for the let-go's 2 frames (28 ms, within 50 ms): thrown, from its last seen place", r.event == Event::kThrown &&
                                                                                                                           Near3(r.point, last, 1e-4f),
               "%s at %.2f m/s from (%.3f %.3f %.3f), last seen (%.3f %.3f %.3f)", Ev(r.event), r.speed, r.point[0], r.point[1], r.point[2], last[0], last[1],
               last[2]);
    }
    {
        Rig g;  // (steer 0, the default)
        g.Take(0);
        g.PinOut(0);
        const float to[3] = {g.X(0), g.Y(0) + 0.2f, g.Z(0) - 0.46f};
        g.Move(0, to, 0.1f, nullptr, true, true);
        g.f.hand[0].tracked = false;
        for (int i = 0; i < 3; ++i)  // lost 42 ms before the fingers open, and through the let-go
            g.Step();
        const Result r = g.Open(0, 2);
        Report("s8", "steer 0: lost 70 ms through the let-go (under lostMost): thrown (the game throws from its own eye: the hand's place unused)",
               r.event == Event::kThrown && r.speed >= g.s.throwSpeed, "%s at %.2f m/s", Ev(r.event), r.speed);
    }
    {
        struct Case {
            const char* name;
            Why want;
        };
        const Case cases[] = {{"asleep", Why::kAsleep}, {"scripted", Why::kScripted}, {"none left", Why::kNoneLeft}, {"off", Why::kOff}};
        int wrong = 0;
        std::string list;
        for (int c = 0; c < 4; ++c) {
            Rig g;
            g.Take(0);
            g.PinOut(0);
            if (c == 0)
                g.f.awake = false;
            if (c == 1)
                g.f.frozen = true;
            if (c == 2)
                g.f.count = 0;
            if (c == 3)
                g.s.on = false;
            const Result r = g.Step();
            const bool ok = r.event == Event::kPutBack && r.why == cases[c].want && !g.st.holding;
            wrong += !ok;
            list += std::string(list.empty() ? "" : "; ") + cases[c].name + ": " + (ok ? "back" : "WRONG");
        }
        Report("s3", "free hands asleep, a scripted moment, none left, grenades off: back to the chest at once, never thrown", wrong == 0, "%s", list.c_str());
    }
    {
        Rig g;
        g.Take(0);
        float point[3], lever[3];
        GrenadePoint(g.f.hand[0], 0, g.s.offset, point, lever);
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        g.Place(1, at);
        g.Step();
        const Result r = g.Open(0);
        const Result after = g.Step();
        Report("s4", "after it's back: neither hand busy, no trigger the ring's", r.event == Event::kPutBack && !after.busy[0] && !after.busy[1] &&
                                                                                     !after.triggerTaken[0] && !after.triggerTaken[1],
               "%s; busy %d %d, triggers %d %d", Ev(r.event), after.busy[0], after.busy[1], after.triggerTaken[0], after.triggerTaken[1]);
    }
    {
        Rig g;
        g.f.throwPending = true;
        g.Place(0, kLeftChest);
        g.Step();
        const Result pending = g.Squeeze(0);
        g.Open(0);
        g.f.throwPending = false;
        g.f.sinceThrow = 0.2f;
        const Result early = g.Squeeze(0);
        g.Open(0);
        g.f.sinceThrow = 1.1f;
        const Result ready = g.Squeeze(0);
        Report("s5", "one throw at a time: none taken while one is with the game, nor within 1 s of it; then taken", pending.event == Event::kNone &&
                                                                                                                     early.event == Event::kNone &&
                                                                                                                     ready.event == Event::kTaken,
               "pending %s, 0.2 s after %s, 1.1 s after %s", Ev(pending.event), Ev(early.event), Ev(ready.event));
    }
    {
        Rig g;
        g.Place(0, kLeftChest);
        g.f.hand[0].pose[3] = std::nanf("");
        g.Step();
        const Result r = g.Squeeze(0);
        Rig h;
        h.f.neck[1] = std::nanf("");
        h.Place(0, kLeftChest);
        h.Step();
        const Result b = h.Squeeze(0);
        Report("s6", "a hand's place or the neck not a number: nothing taken, nothing at the chest", r.event == Event::kNone && b.event == Event::kNone &&
                                                                                                        !r.atChest[0] && !b.atChest[0],
               "%s, %s", Ev(r.event), Ev(b.event));
    }
}

// ---- m: the launch ----
void RowsLaunch() {
    constexpr float kDeg = 3.14159265f / 180.0f;
    {
        int bad = 0;
        float worst = 0.0f;
        for (int y = -180; y <= 180; y += 30)
            for (int p = -80; p <= 80; p += 20) {
                Basis b;
                if (!ShotBasis(y * kDeg, p * kDeg, b)) {
                    ++bad;
                    continue;
                }
                float c[3];
                detail::Cross(b.left, b.up, c);
                const float e = std::fmax(std::fmax(std::fabs(Len(b.left) - 1.0f), std::fabs(Len(b.up) - 1.0f)),
                                          std::fmax(std::fmax(std::fabs(detail::Dot(b.left, b.up)), std::fabs(detail::Dot(b.up, b.forward))),
                                                    std::fmax(std::fabs(detail::Dot(b.left, b.forward)),
                                                              std::fmax(std::fabs(c[0] - b.forward[0]),
                                                                        std::fmax(std::fabs(c[1] - b.forward[1]), std::fabs(c[2] - b.forward[2]))))));
                worst = std::fmax(worst, e);
            }
        Basis z;
        ShotBasis(0.0f, 0.0f, z);
        const float f0[3] = {0, 0, 1}, l0[3] = {1, 0, 0}, u0[3] = {0, 1, 0};
        Report("m1", "the shot frame (ShotStart's): unit, square, left x up = along the aim, every yaw and pitch; at 0, 0: z forward, x left, y up",
               bad == 0 && worst < 1e-5f && Near3(z.forward, f0, 1e-6f) && Near3(z.left, l0, 1e-6f) && Near3(z.up, u0, 1e-6f), "%d not made, worst %.2e", bad,
               worst);
    }
    {
        Basis b;
        ShotBasis(37 * kDeg, -12 * kDeg, b);
        const float v[3] = {1.5f, -2.0f, 7.0f};
        float s[3], back[3];
        ToShot(b, v, s);
        FromShot(b, s, back);
        Report("m2", "into the shot frame and back", Near3(back, v, 1e-5f), "(%.4f %.4f %.4f)", back[0], back[1], back[2]);
    }
    {
        // The game's own throw (0, 3, 18) at aim yaw 30, pitch 20: up from the aim by atan(3/18) = 9.46 degrees, 18.25 m/s.
        Basis b;
        ShotBasis(30 * kDeg, 20 * kDeg, b);
        const float game[3] = {0.0f, 3.0f, 18.0f};
        float world[3];
        FromShot(b, game, world);
        const float elevation = std::asin(world[1] / Len(world)) / kDeg;
        Report("m3", "the game's own throw (0, 3, 18) in the world: 18.25 m/s, 9.46 degrees over a 20-degree aim", Near(Len(world), 18.248f, 0.01f) &&
                                                                                                                       Near(elevation, 29.46f, 0.05f),
               "%.3f m/s at %.2f degrees", Len(world), elevation);
    }
    Settings s;
    s.startHand = true;  // (m4-m10: the hand's own start, up to startmost; "start game", the default, in m11-m13)
    LaunchIn in;
    in.eye[0] = 10.0f, in.eye[1] = 1.6f, in.eye[2] = -4.0f;
    in.yaw = 0.0f, in.pitch = 0.0f;
    in.point[0] = in.eye[0] - 0.2f, in.point[1] = in.eye[1] - 0.3f, in.point[2] = in.eye[2] + 0.3f;  // 20 cm right (x left is -), 30 low, 30 ahead
    {
        LaunchIn a = in;
        a.velocity[2] = 8.0f;  // along the aim (z forward at yaw 0)
        const Launch l = MakeLaunch(s, a);
        const float want[3] = {0.0f, 0.0f, 12.0f};
        const float start[3] = {-0.2f, -0.3f, 0.3f};
        Report("m4", "a throw of 8 m/s along the aim: (0, 0, 12) written (strength 1.5), direction (0, 0, 1), its start in the shot frame",
               l.ok && Near3(l.speed, want, 1e-4f) && Near3(l.start, start, 1e-5f) && l.direction[2] == 1.0f && !l.capped && !l.pulledIn,
               "speed (%.3f %.3f %.3f), start (%.3f %.3f %.3f)", l.speed[0], l.speed[1], l.speed[2], l.start[0], l.start[1], l.start[2]);
    }
    {
        LaunchIn a = in;
        a.velocity[1] = 6.0f, a.velocity[2] = 13.0f;  // 14.3 m/s, x1.5 = 21.5
        const Launch l = MakeLaunch(s, a);
        Report("m5", "never past the game's own 18.25 m/s (21.5 asked)", l.ok && l.capped && Near(l.written, 18.25f, 1e-3f) && Near(l.asked, 21.47f, 0.02f),
               "asked %.2f, written %.2f", l.asked, l.written);
    }
    {
        LaunchIn a = in;
        a.velocity[2] = 1.0f;
        a.thrown = false;
        const Launch l = MakeLaunch(s, a);
        Report("m6", "a drop goes as slow as the hand (no strength)", l.ok && Near(l.written, 1.0f, 1e-4f), "%.3f m/s", l.written);
    }
    {
        Settings r = s;
        r.ratio = 0.83f;
        LaunchIn a = in;
        a.velocity[2] = 8.0f;
        const Launch l = MakeLaunch(r, a);
        Report("m7", "ratio 0.83 (the game launching at 83 % of the written): 8 x 1.5 / 0.83 = 14.46 written", Near(l.written, 14.458f, 0.01f), "%.3f m/s",
               l.written);
    }
    {
        LaunchIn a = in;
        a.point[2] = in.eye[2] + 1.2f;
        a.point[0] = in.eye[0], a.point[1] = in.eye[1];
        a.velocity[2] = 5.0f;
        const Launch l = MakeLaunch(s, a);
        Report("m8", "a start 1.2 m from the eye is pulled in to 0.8 m (an arm's length)", l.ok && l.pulledIn && Near(l.metres, 0.8f, 1e-4f) &&
                                                                                              Near(l.start[2], 0.8f, 1e-4f),
               "%.3f m, start z %.3f", l.metres, l.start[2]);
    }
    {
        // The same throw in the world (to the world's +x) with the game's aim at yaw 0 and at yaw 90 (left: the aim along -x... forward (-1, 0, 0)):
        // the shot frame's numbers differ, the world velocity they make is the throw's.
        LaunchIn a = in, b = in;
        a.velocity[0] = 6.0f;
        b.velocity[0] = 6.0f;
        b.yaw = 90 * kDeg;
        const Launch la = MakeLaunch(s, a), lb = MakeLaunch(s, b);
        Basis ba, bb;
        ShotBasis(a.yaw, a.pitch, ba);
        ShotBasis(b.yaw, b.pitch, bb);
        float wa[3], wb[3];
        FromShot(ba, la.speed, wa);
        FromShot(bb, lb.speed, wb);
        const float want[3] = {9.0f, 0.0f, 0.0f};
        Report("m9", "the aim turned 90 degrees: other shot-frame numbers, the same world throw (never the room's axes taken for the shot frame's)",
               Near3(wa, want, 1e-4f) && Near3(wb, want, 1e-4f) && !Near3(la.speed, lb.speed, 1.0f),
               "aim 0: written (%.2f %.2f %.2f); aim 90: (%.2f %.2f %.2f); both in the world (%.2f %.2f %.2f) and (%.2f %.2f %.2f)", la.speed[0], la.speed[1],
               la.speed[2], lb.speed[0], lb.speed[1], lb.speed[2], wa[0], wa[1], wa[2], wb[0], wb[1], wb[2]);
    }
    {
        LaunchIn a = in;
        a.velocity[0] = std::nanf("");
        LaunchIn b = in;
        b.pitch = std::nanf("");
        const Launch la = MakeLaunch(s, a), lb = MakeLaunch(s, b);
        Report("m10", "a number not finite, the aim not known: no launch, said", !la.ok && !lb.ok && la.why[0] && lb.why[0], "\"%s\", \"%s\"", la.why, lb.why);
    }
    {
        // "start game" (the default): no wall check exists yet, so never further out than the game's own throw starts.
        Settings g = s;
        g.startHand = false;
        LaunchIn a = in;
        a.velocity[2] = 8.0f;
        a.gameStart = 0.35f;
        const Launch l = MakeLaunch(g, a);
        const float d0[3] = {-0.2f, -0.3f, 0.3f};  // (the hand's, 0.47 m out: 20 cm right, 30 low, 30 ahead)
        const float k = 0.35f / Len(d0);
        const float want[3] = {d0[0] * k, d0[1] * k, d0[2] * k};
        const float speed[3] = {0.0f, 0.0f, 12.0f};
        Report("m11", "start game: the start toward the hand, no further from the eye than the game's own start (0.35 m: the hand's 0.47 m pulled in "
                      "along its line), the speed the hand's as with start hand",
               l.ok && l.pulledIn && Near(l.reach, 0.35f, 1e-5f) && Near(l.metres, 0.35f, 1e-4f) && Near3(l.start, want, 1e-4f) && Near3(l.speed, speed, 1e-4f),
               "start (%.3f %.3f %.3f) %.3f m (reach %.2f), wanted (%.3f %.3f %.3f); speed z %.2f", l.start[0], l.start[1], l.start[2], l.metres, l.reach,
               want[0], want[1], want[2], l.speed[2]);
    }
    {
        Settings g = s;
        g.startHand = false;
        LaunchIn a = in;
        a.velocity[2] = 8.0f;  // (gameStart -1: the game's data not read)
        const Launch l = MakeLaunch(g, a);
        LaunchIn b = in;
        b.gameStart = std::nanf("");
        const Launch lb = MakeLaunch(g, b);
        Report("m12", "start game with the game's own start not read (or not a number): no launch, said (the game's own throw then; a drop goes back)",
               !l.ok && !lb.ok && l.why[0], "\"%s\"", l.why);
    }
    {
        Settings g = s;
        g.startHand = false;
        LaunchIn a = in;
        a.point[0] = in.eye[0] - 0.1f, a.point[1] = in.eye[1] - 0.1f, a.point[2] = in.eye[2] + 0.1f;  // 0.17 m out
        a.gameStart = 0.35f;
        const Launch inside = MakeLaunch(g, a);
        Report("m13", "the start's reach: start game the game's own within startmost (1.5 m: 0.8), start hand startmost; a start nearer than the reach "
                      "stays where the hand let go",
               Near(StartReach(g, 1.5f), 0.8f, 1e-6f) && Near(StartReach(g, 0.3f), 0.3f, 1e-6f) && StartReach(g, -1.0f) < 0.0f &&
                   Near(StartReach(s, -1.0f), 0.8f, 1e-6f) && inside.ok && !inside.pulledIn && Near(inside.metres, 0.1732f, 1e-3f),
               "game 1.5: %.2f; game 0.3: %.2f; game unread: %.2f; hand: %.2f; a start 0.17 m out: pulled in %d", StartReach(g, 1.5f), StartReach(g, 0.3f),
               StartReach(g, -1.0f), StartReach(s, -1.0f), inside.pulledIn);
    }
}

// ---- f: the flying copy ----
void RowsFlight() {
    Settings s;
    s.startHand = true;  // (the hand's own start, up to startmost: 0.8 m)
    LaunchIn in;
    in.eye[0] = 0.0f, in.eye[1] = 1.6f, in.eye[2] = 0.0f;
    in.yaw = 0.3f, in.pitch = 0.1f;
    in.point[0] = 0.1f, in.point[1] = 1.4f, in.point[2] = 0.4f;
    in.velocity[0] = 1.0f, in.velocity[1] = 3.0f, in.velocity[2] = 7.0f;
    const Launch l = MakeLaunch(s, in);
    Flight fl;
    std::memcpy(fl.point, l.startWorld, sizeof(fl.point));
    std::memcpy(fl.velocity, l.speedWorld, sizeof(fl.velocity));
    fl.reach = l.reach;
    float start[3], speed[3];
    const bool at0 = Rewrite(s, fl, 0.0f, in.eye, in.yaw, in.pitch, start, speed);
    Report("f1", "the copy at the let-go: the launch itself", at0 && Near3(start, l.start, 1e-5f) && Near3(speed, l.speed, 1e-4f), "start (%.3f %.3f %.3f)",
           start[0], start[1], start[2]);
    Basis b;
    ShotBasis(in.yaw, in.pitch, b);
    // The copy's own place from the eye t seconds on (the world).
    const auto flown = [&](float t, float* p) {
        p[0] = l.startWorld[0] + l.speedWorld[0] * t - in.eye[0];
        p[1] = l.startWorld[1] + l.speedWorld[1] * t + 0.5f * kGravity * t * t - in.eye[1];
        p[2] = l.startWorld[2] + l.speedWorld[2] * t - in.eye[2];
    };
    {
        const float t = 0.03f;  // (0.73 m from the eye: within its 0.8)
        bool pulled = true;
        const bool on = Rewrite(s, fl, t, in.eye, in.yaw, in.pitch, start, speed, nullptr, nullptr, nullptr, &pulled);
        float world[3], vw[3], want[3];
        FromShot(b, start, world);
        FromShot(b, speed, vw);
        flown(t, want);
        Report("f2", "0.03 s on (0.73 m from the eye, within its 0.8): flown along its speed, fallen by its gravity, its speed fallen too",
               on && !pulled && Near3(world, want, 1e-4f) && Near(vw[1], l.speedWorld[1] + kGravity * t, 1e-4f), "(%.3f %.3f %.3f) %.3f m, wanted (%.3f %.3f %.3f)",
               world[0], world[1], world[2], Len(world), want[0], want[1], want[2]);
    }
    {
        float metres = 0.0f;
        const bool written = Rewrite(s, fl, 1.0f, in.eye, in.yaw, in.pitch, start, speed, &metres);
        Report("f3", "past the guard (5 m from the eye): not written again", !written && metres > s.guard, "%.2f m", metres);
    }
    {
        // The review's case: a throw at 11.5 m/s, the grenade out 0.12 s after the let-go, the copy 1.7 m from the eye (through a wall 1 m ahead, or
        // under the floor with a hard throw down): its start written at the launch's reach on the line from the eye to it, its speed the copy's own.
        const float t = 0.12f;
        bool pulled = false;
        float metres = 0.0f, startWorld[3], speedWorld[3];
        const bool on = Rewrite(s, fl, t, in.eye, in.yaw, in.pitch, start, speed, &metres, startWorld, speedWorld, &pulled);
        float copy[3], world[3], vw[3];
        flown(t, copy);
        FromShot(b, start, world);
        FromShot(b, speed, vw);
        const float k = l.reach / Len(copy);
        const float want[3] = {copy[0] * k, copy[1] * k, copy[2] * k};
        const float wantWorld[3] = {in.eye[0] + want[0], in.eye[1] + want[1], in.eye[2] + want[2]};
        Report("f4", "the copy 1.7 m out 0.12 s on: its start written at the launch's reach (0.8 m) on the line to it, never past; its speed the copy's "
                     "own; the world numbers given (the probe's)",
               on && pulled && Near(metres, Len(copy), 1e-4f) && Near(Len(world), l.reach, 1e-4f) && Near3(world, want, 1e-4f) &&
                   Near3(startWorld, wantWorld, 1e-4f) && Near(vw[1], l.speedWorld[1] + kGravity * t, 1e-4f) && Near3(speedWorld, vw, 1e-4f),
               "the copy %.2f m out; written %.3f m out at (%.3f %.3f %.3f), wanted (%.3f %.3f %.3f)", metres, Len(world), world[0], world[1], world[2],
               want[0], want[1], want[2]);
    }
    {
        // "start game" with the game's own start at its eye (reach 0): the start stays at the eye, the speed is still the copy's.
        Flight at = fl;
        at.reach = 0.0f;
        bool pulled = false;
        const bool on = Rewrite(s, at, 0.05f, in.eye, in.yaw, in.pitch, start, speed, nullptr, nullptr, nullptr, &pulled);
        float vw[3];
        FromShot(b, speed, vw);
        Report("f5", "a reach of 0 (the game's own start at its eye): the start written at the eye, the speed the copy's", on && pulled && Len(start) < 1e-5f &&
                                                                                                                             Near(vw[1], l.speedWorld[1] + kGravity * 0.05f, 1e-4f),
               "start (%.4f %.4f %.4f)", start[0], start[1], start[2]);
    }
}

// ---- d: the driver ----
void RowsDriver() {
    Settings s;
    const auto run = [&](Driver& d, float seconds, int countAt, float countDownAt, int slotFrom, float slotAt, float slotTo, std::vector<DriverOut>* outs,
                         float* keyUpAt, float* restoreAt, float* rewriteLast) {
        int frames = static_cast<int>(seconds * 72.0f + 0.5f);
        for (int i = 1; i <= frames; ++i) {
            const float t = static_cast<float>(i) * kDt;
            DriverIn in;
            in.dt = kDt;
            in.count = countDownAt >= 0.0f && t >= countDownAt ? countAt - 1 : countAt;
            in.grenadeSlot = 6;
            in.rawSlot = slotAt >= 0.0f && t >= slotAt && t < slotTo ? 6 : slotFrom;
            const DriverOut o = Step(s, in, d);
            if (outs)
                outs->push_back(o);
            if (o.keyUp && keyUpAt && *keyUpAt < 0.0f)
                *keyUpAt = t;
            if (o.restore && restoreAt && *restoreAt < 0.0f)
                *restoreAt = t;
            if (o.rewrite && rewriteLast)
                *rewriteLast = t;
        }
    };
    {
        Driver d;
        const bool began = Begin(d, 3, true, false);
        float keyUp = -1.0f, restore = -1.0f, rewrite = -1.0f;
        run(d, 1.0f, 3, 0.12f, 0, 0.08f, 0.45f, nullptr, &keyUp, &restore, &rewrite);
        Report("d1", "the key let go once the game shows its grenade (the slot at 0.08 s) and the probe's proven tap is held (0.16 s)", began &&
                                                                                                                                         Near(keyUp, 0.167f, 0.01f),
               "let go at %.3f s", keyUp);
        Report("d3", "the grenade out (its count down at 0.12 s): the copy written each frame till then, the data back 0.3 s after", d.spawned &&
                                                                                                                                        Near(d.spawnAt, 0.125f, 0.01f) &&
                                                                                                                                        Near(rewrite, 0.111f, 0.01f) &&
                                                                                                                                        Near(restore, 0.43f, 0.02f) &&
                                                                                                                                        d.phase == Phase::kIdle,
               "out at %.3f s, last written at %.3f, back at %.3f", d.spawnAt, rewrite, restore);
    }
    {
        Driver d;
        Begin(d, 3, true, false);
        float keyUp = -1.0f;
        run(d, 0.6f, 3, 0.5f, 0, -1.0f, 0.0f, nullptr, &keyUp, nullptr, nullptr);
        Report("d2", "the game shows nothing: the key let go at its most (0.3 s)", Near(keyUp, 0.306f, 0.015f), "let go at %.3f s", keyUp);
    }
    {
        Driver d;
        Begin(d, 3, true, false);
        float keyUp = -1.0f, restore = -1.0f;
        std::vector<DriverOut> outs;
        run(d, 4.0f, 3, -1.0f, 0, -1.0f, 0.0f, &outs, &keyUp, &restore, nullptr);
        bool gave = false;
        for (const DriverOut& o : outs)
            gave = gave || o.gaveUpNow;
        // (The game never shows its grenade here: the key up at its most, 0.30 s; the give-up 2.0 s counted from its release as if it were let go at
        // 0.16 s: 2.14 s.)
        const float want = s.spawnMost + (keyUp - s.keyLeast);
        Report("d4", "no grenade out by 2.0 s after the key (the second session's came at 0.94-0.97 s), counted from its release as if let go at 0.16 s (this "
                     "key, never taken, let go at its most 0.30 s: 2.14 s): given up, the data back, said",
               gave && d.gaveUp && Near(keyUp, 0.306f, 0.015f) && Near(restore, want, kDt + 0.001f) && d.phase == Phase::kIdle,
               "key up %.3f s, back at %.3f s (the give-up %.3f s), gave up %d", keyUp, restore, want, d.gaveUp);
    }
    {
        Driver d;
        Begin(d, 3, true, true);
        std::vector<DriverOut> outs;
        run(d, 7.0f, 3, 0.12f, 0, 0.08f, 0.45f, &outs, nullptr, nullptr, nullptr);
        float dudAt = -1.0f;
        for (size_t i = 0; i < outs.size(); ++i)
            if (outs[i].dudBack && dudAt < 0.0f)
                dudAt = static_cast<float>(i + 1) * kDt;
        Report("d5", "a test's dud: its going off put back 6 s after the throw ended (the fuse is 3.6 s)", Near(dudAt, 0.43f + kDudFor, 0.03f) &&
                                                                                                             d.phase == Phase::kIdle,
               "back at %.3f s", dudAt);
    }
    {
        Driver d;
        const bool first = Begin(d, 3, true, false);
        const bool second = Begin(d, 3, true, false);
        run(d, 1.0f, 3, 0.12f, 0, -1.0f, 0.0f, nullptr, nullptr, nullptr, nullptr);
        const bool third = Begin(d, 2, true, false);
        Report("d6", "one throw at a time: a second refused while one is with the game, taken once it's done", first && !second && third, "%d %d %d", first,
               second, third);
    }
    {
        Driver d;
        Begin(d, 3, true, false);
        run(d, 1.5f, 3, 0.12f, 0, -1.0f, 0.0f, nullptr, nullptr, nullptr, nullptr);
        Report("d7", "since the last throw ended: counted from its data going back", Near(d.sinceDone, 1.5f - 0.43f, 0.03f) && Busy(d) == false, "%.3f s",
               d.sinceDone);
    }
    {
        Settings full = s;
        full.keyFull = true;
        Driver d;
        Begin(d, 3, true, false);
        float keyUp = -1.0f;
        for (int i = 1; i <= 72; ++i) {
            DriverIn in;
            in.dt = kDt;
            in.count = 3;
            in.grenadeSlot = 6;
            in.rawSlot = i * kDt >= 0.08f ? 6 : 0;
            if (Step(full, in, d).keyUp && keyUp < 0.0f)
                keyUp = static_cast<float>(i) * kDt;
        }
        Report("d9", "keyfull 1: the key held its most (0.3 s) though the game showed its grenade at 0.08 s", Near(keyUp, 0.306f, 0.015f), "let go at %.3f s",
               keyUp);
    }
    {
        Driver d;
        Begin(d, 3, false, false);
        float restore = -1.0f, rewrite = -1.0f;
        run(d, 1.0f, 3, 0.12f, 0, 0.08f, 0.45f, nullptr, nullptr, &restore, &rewrite);
        Report("d8", "steer 0 (nothing written): nothing to write each frame, nothing to put back", restore < 0.0f && rewrite < 0.0f && d.phase == Phase::kIdle,
               "restore %.3f, rewrite %.3f", restore, rewrite);
    }
}

// ---- d10-d15: the game's own throw as Uprising's second session measured it (grenade.h's probe::, 2026-12-02 11:11-11:16: the mod's own key) ----
// A throw's timeline in the game's own time (s from the key): the M67 the game's weapon, its count down, the gun not drawn; a stall of the frames
// (stillAt: the game's time it began, stillFor: s by the clock it lasted, one frame's) as the first run's picture burst made.
struct Throw {
    float weaponFrom = 0.0f, weaponTo = 0.0f, out = 0.0f, gunGone = 0.0f, gunBack = 0.0f;
    float stillAt = -1.0f, stillFor = 0.0f;
};
constexpr Throw kGameDelays{probe::kWeaponFrom, probe::kWeaponTo, probe::kOut, probe::kGunGone, probe::kGunBack};
constexpr Throw kZeroDelays{probe::kWeaponFrom, probe::kWeaponToZero, probe::kOutZero, probe::kGunGone, probe::kGunBackZero};
struct Replay {
    float keyUp = -1.0f, out = -1.0f, gaveUp = -1.0f, restore = -1.0f, idle = -1.0f;  // s by the frames' clock
    float outSince = -1.0f;   // the driver's own clock at the out
    float bridgeEnd = -1.0f;  // the last moment grenades.cpp's bridge (the switch kept from the hands) was on: not idle and within hideFor of the key
    float readyAt = -1.0f;    // the first moment the chest gives the next (idle, readyAfter since the throw ended)
    float viewEnd = -1.0f;    // the last moment the hands' view was held (grenade::ViewHeld, as grenades.cpp's OnFrame has it)
    int viewFrames = 0;       // ... its frames
};
Replay ReplayThrow(const Settings& s, bool written, float keepAfterOut, const Throw& th) {
    Replay r;
    Driver d;
    Begin(d, 3, written, false, keepAfterOut);
    bool view = true;  // (set with the key, as BeginThrow does)
    float clock = 0.0f, game = 0.0f;
    bool stood = false;
    for (int i = 1; i <= 72 * 6; ++i) {
        float dt = kDt, step = kDt;
        if (!stood && th.stillAt >= 0.0f && game + kDt > th.stillAt) {
            // (The frame after the stall: the clock's whole stall and the frame; the game's own step, as the driver's, at most 0.1 s: the first run's
            // grenade came out on that frame.)
            dt = th.stillFor + kDt;
            step = std::fmin(dt, 0.1f);
            stood = true;
        }
        clock += dt;
        game += step;
        DriverIn in;
        in.dt = dt;
        in.grenadeSlot = 6;
        in.rawSlot = game >= th.weaponFrom && game < th.weaponTo ? 6 : 0;
        in.count = game >= th.out ? 2 : 3;
        const bool wasIdle = d.phase == Phase::kIdle;
        const DriverOut o = Step(s, in, d);
        if (o.keyUp && r.keyUp < 0.0f)
            r.keyUp = clock;
        if (o.spawnedNow)
            r.out = clock, r.outSince = d.spawnAt;
        if (o.gaveUpNow)
            r.gaveUp = clock;
        if (o.restore && r.restore < 0.0f)
            r.restore = clock;
        if (!wasIdle && d.phase == Phase::kIdle && r.idle < 0.0f)
            r.idle = clock;
        // (As grenades.cpp's OnFrame: the bridge and the view by "hide" on by the key's lateness, HideFor.)
        if (d.phase != Phase::kIdle && d.since <= HideFor(s, d))
            r.bridgeEnd = clock;
        if (d.phase == Phase::kIdle && d.sinceDone >= s.readyAfter && r.readyAt < 0.0f)
            r.readyAt = clock;
        const bool underway = Busy(d) || (in.rawSlot == in.grenadeSlot && d.phase != Phase::kIdle);
        const bool gunDrawn = game < th.gunGone || game >= th.gunBack;
        view = ViewHeld(view, underway, gunDrawn, clock, HideFor(s, d));
        if (view) {
            r.viewEnd = clock;
            ++r.viewFrames;
        }
    }
    return r;
}
void RowsProbeTimeline() {
    const Settings s;  // (the defaults)
    {
        const Replay r = ReplayThrow(s, false, 0.0f, kGameDelays);
        const bool ok = r.keyUp >= probe::kTap && r.keyUp < probe::kTap + 0.02f && r.keyUp > probe::kWeaponFrom && r.gaveUp < 0.0f &&
                        Near(r.out, probe::kOut, kDt) && Near(r.idle, probe::kOut + s.restoreAfter, 2 * kDt) && r.bridgeEnd >= probe::kWeaponTo &&
                        r.readyAt >= probe::kNextReady;
        Report("d10", "steer 0 on the second session's timeline (the game's delays: the M67 the weapon 0.069-1.167 s, out at 0.971 s, the gun back at 1.222 s): "
                      "the key held its 0.16 s and let go after the switch; never given up; the switch kept from the hands to its end; the next grenade only "
                      "once the game readied its own (about 1.87 s)",
               ok, "key up %.3f s; out %.3f s, gave up %.3f, over %.3f; the hands' bridge to %.3f s (the switch ends %.3f); the next from %.3f s (the game's "
                   "at %.2f)",
               r.keyUp, r.out, r.gaveUp, r.idle, r.bridgeEnd, probe::kWeaponTo, r.readyAt, probe::kNextReady);
    }
    {
        // The timings set from the measured times: given up a second past the slowest out, the switch and the hands' view kept past the gun's return; the
        // first run's 3.5 s and 3.0 s (set from its 2.40 s, 1.47 s of it the game held still) held a key the game never takes for 3.6 s (the triggers
        // held off, the hands' view held), now 2.14 s (2.0 s counted from its release at its most, 0.30 s, as if let go at 0.16 s).
        Throw never = kGameDelays;
        never.weaponFrom = never.weaponTo = never.out = 99.0f;
        Settings old;
        old.spawnMost = 3.5f, old.hideFor = 3.0f;
        const Replay now = ReplayThrow(s, false, 0.0f, never), was = ReplayThrow(old, false, 0.0f, never);
        const float late = now.keyUp - s.keyLeast;
        const bool ok = s.spawnMost >= probe::kOut + 1.0f && s.hideFor >= probe::kGunBack + 0.5f && Near(now.keyUp, s.keyMost, 2 * kDt) &&
                        Near(now.gaveUp, s.spawnMost + late, kDt + 0.001f) && Near(was.gaveUp, old.spawnMost + late, kDt + 0.001f) &&
                        Near(now.viewEnd, now.gaveUp, kDt + 0.001f) && now.viewEnd <= HideMost(s) + 2 * kDt && was.viewEnd > 3.0f;
        Report("d11", "the timings from the measured: given up 2.0 s after the key (the slowest out 0.971 s and a second) counted from its release as if let "
                      "go at 0.16 s, the switch kept from the hands 2.0 s (the gun back at 1.222 s); a key the game never takes (let go at its most, 0.30 s) "
                      "holds the triggers off and the hands' view 2.14 s, not the first run's 3.6 s",
               ok, "a key never taken: up at %.3f s, given up at %.3f s, the view held to %.3f s (the first run's numbers: %.3f s, %.3f s)", now.keyUp,
               now.gaveUp, now.viewEnd, was.gaveUp, was.viewEnd);
    }
    {
        // Steered with the game's delays kept: the data stays its SpawnDelay and 0.1 s after the count goes down (0.17 s here: 0.27 s, under the 0.3 s),
        // and a longer SpawnDelay longer (0.5 s: 0.6 s); with both delays written 0 (the default), 0.3 s.
        const Replay kept = ReplayThrow(s, true, 0.5f + 0.1f, kGameDelays);
        const Replay own = ReplayThrow(s, true, 0.17f + 0.1f, kGameDelays);
        const Replay zero = ReplayThrow(s, true, 0.0f, kZeroDelays);
        Report("d12", "steer 1 with the game's delays kept: its data back its SpawnDelay and 0.1 s after the count goes down, at least 0.3 s (the M67's 0.17 s: "
                      "0.3 s; a 0.5 s one: 0.6 s); with both delays 0, 0.3 s after",
               Near(kept.restore - kept.out, 0.6f, kDt) && Near(own.restore - own.out, 0.3f, kDt) && Near(zero.restore - zero.out, 0.3f, kDt) &&
                   kept.gaveUp < 0.0f,
               "a 0.5 s SpawnDelay: back %.3f s after out; the M67's 0.17 s: %.3f s; zero: %.3f s", kept.restore - kept.out, own.restore - own.out,
               zero.restore - zero.out);
    }
    {
        // A grenade out just before the give-up keeps its data its whole stay (before, the give-up's moment cut it short).
        Throw late = kGameDelays;
        late.out = s.spawnMost - 0.1f;
        late.weaponTo = late.out + 0.19f;
        const Replay r = ReplayThrow(s, true, 0.0f, late);
        Report("d13", "a grenade out 0.1 s before the give-up: its data kept its whole stay (0.3 s), never cut at the give-up's moment, nothing given up",
               r.gaveUp < 0.0f && Near(r.restore - r.out, 0.3f, kDt) && r.restore > s.spawnMost, "out %.3f s, back %.3f s (give-up %.1f s), gave up %.3f", r.out,
               r.restore, s.spawnMost, r.gaveUp);
    }
    {
        // Both delays written 0 (steer 1's default): out at 0.330 s, the switch back at 0.538 s, the gun at 0.582 s: the data back 0.3 s after, the
        // switch kept from the hands to its end, never given up.
        const Replay r = ReplayThrow(s, true, 0.0f, kZeroDelays);
        Report("d14", "steer 1 with both delays 0 on the second session's timeline (out at 0.330 s, the switch back at 0.538 s, the gun at 0.582 s): the data "
                      "back 0.3 s after the out, the switch kept from the hands to its end, never given up",
               Near(r.out, probe::kOutZero, kDt) && Near(r.restore, probe::kOutZero + s.restoreAfter, 2 * kDt) && r.bridgeEnd >= probe::kWeaponToZero &&
                   r.gaveUp < 0.0f,
               "out %.3f s, back %.3f s, the bridge to %.3f s (the switch ends %.3f), gave up %.3f", r.out, r.restore, r.bridgeEnd, probe::kWeaponToZero,
               r.gaveUp);
    }
    {
        // The first run's 2.40 s (07:14, its picture burst's 16 writes holding the game's frames still 1.47 s from 0.917 s after the key), replayed: by
        // the clock the grenade's out on the first frame after, 0.917 + 1.47 s and a frame (its log: 2.402 s); the driver takes that frame as 0.1 s
        // (Step's most), so its clock says about 1.03 s: never given up at 2.0 s, nor would the first run's throw have been.
        Throw first = kGameDelays;
        first.stillAt = probe::kFirstRunCaptureEnd;
        first.stillFor = probe::kFirstRunStill;
        const Replay r = ReplayThrow(s, false, 0.0f, first);
        const float sum = probe::kFirstRunCaptureEnd + probe::kFirstRunStill + kDt;
        Report("d15", "the first run's 2.40 s explained: 0.917 s of the game's time, 1.47 s held still by its picture burst's writes and a frame (2.401 s, its "
                      "log's 2.402 s); replayed, the grenade out on the first frame after the stall, the driver's clock about 1.03 s (a stall counts 0.1 s), "
                      "never given up at 2.0 s",
               Near(sum, probe::kFirstRunOut, 0.01f) && Near(r.out, sum, kDt + 0.001f) && r.outSince < 1.1f && r.gaveUp < 0.0f && r.idle > r.out,
               "0.917 + 1.47 + a frame = %.3f s (the log %.3f s); replayed out at %.3f s by the clock, %.3f s by the driver; over at %.3f s; gave up %.3f",
               sum, probe::kFirstRunOut, r.out, r.outSince, r.idle, r.gaveUp);
    }
    {
        // keyfull 1 with "key 0.16 1.5" (both taken by grenades.txt): the key held 1.5 s. Should the game wait for its release (the M67's fire logic is
        // hold-and-release; unmeasured), its throw comes 1.34 s later than the measured tap's: out at 2.31 s, the switch back at 2.51 s, the gun at
        // 2.56 s. Counted from the key, the give-up at 2.0 s put the steered data back before the grenade was out (the review of 2026-12-02); counted
        // from the release (as if let go at 0.16 s): never given up, the data its whole stay, the switch kept from the hands and holsters to its end,
        // the view held till the throw's over.
        Settings full = s;
        full.keyFull = true;
        full.keyMost = 1.5f;
        const float late = full.keyMost - full.keyLeast;
        Throw slow = kGameDelays;
        slow.out += late, slow.weaponTo += late, slow.gunBack += late;
        const Replay r = ReplayThrow(full, true, 0.0f, slow);
        const float overAt = std::fmax(slow.out + full.restoreAfter, slow.gunBack);
        Report("d16", "keyfull 1 with a 1.5 s key, the game's throw waiting for its release (out at 2.31 s): the give-up and the hide counted from the release "
                      "as if let go at 0.16 s (3.34 s), never given up before the grenade's out (counted from the key: at 2.0 s, before it), its data its "
                      "whole stay, the switch kept from the hands and holsters to its end (2.51 s), the view held till the throw's over",
               r.gaveUp < 0.0f && Near(r.keyUp, full.keyMost, 2 * kDt) && Near(r.out, slow.out, kDt + 0.001f) && r.out > full.spawnMost &&
                   Near(r.restore - r.out, full.restoreAfter, kDt + 0.001f) && r.bridgeEnd >= slow.weaponTo && HideMost(full) >= slow.weaponTo &&
                   Near(r.viewEnd, overAt, 2 * kDt),
               "key up %.3f s; out %.3f s (counted from the key the give-up %.1f s), back %.3f s, gave up %.3f; the bridge to %.3f s (the switch ends %.3f, "
               "the holsters' hide %.2f s); the view to %.3f s (over at %.3f)",
               r.keyUp, r.out, full.spawnMost, r.restore, r.gaveUp, r.bridgeEnd, slow.weaponTo, HideMost(full), r.viewEnd, overAt);
    }
    {
        // "hide 0": none, whatever the key (its lateness never makes one); the defaults: the holsters' hide set at the key 2.14 s, the hands' 2.0 s
        // with no key's lateness.
        Settings none = s;
        none.hideFor = 0.0f;
        Settings full = none;
        full.keyFull = true, full.keyMost = 1.5f;
        Driver d;
        Begin(d, 3, false, false);
        DriverIn in;
        in.dt = kDt, in.count = 3, in.grenadeSlot = 6, in.rawSlot = 6;
        for (int i = 0; i < 30; ++i)
            Step(full, in, d);  // (the key still down at 0.42 s: its lateness 0.26 s so far)
        const bool ok = HideMost(none) == 0.0f && HideMost(full) == 0.0f && HideFor(full, d) == 0.0f && d.keyDown && KeyLate(full, d) > 0.2f &&
                        Near(HideMost(s), 2.14f, 1e-5f) && HideFor(s, Driver{}) == s.hideFor;
        Report("d17", "hide 0 hides nothing whatever the key; the defaults: the holsters' hide set at the key for the key's longest (2.14 s), the hands' "
                      "2.0 s with no lateness",
               ok, "hide 0: at the key %.2f s, a key 0.42 s down %.2f s (its lateness %.2f s); the defaults %.2f s and %.2f s", HideMost(none),
               HideFor(full, d), KeyLate(full, d), HideMost(s), HideFor(s, Driver{}));
    }
}

// ---- e2, e3: the hands' view through the mod's throw (grenades.txt "throwview hands"): grenade::ViewHeld, as grenades.cpp's OnFrame has it ----
void RowsThrowViewTimes() {
    const Settings s;
    {
        // From the key till the throw is over (the data back 0.3 s after the out) and the gun's drawn again: the game's delays 1.271 s (the session's 91
        // frames), both 0 0.630 s.
        const Replay game = ReplayThrow(s, false, 0.0f, kGameDelays), zero = ReplayThrow(s, true, 0.0f, kZeroDelays);
        const float gameEnd = std::fmax(probe::kOut + s.restoreAfter, probe::kGunBack), zeroEnd = std::fmax(probe::kOutZero + s.restoreAfter, probe::kGunBackZero);
        Report("e2", "the hands' view held from the key till the throw is over and the gun is drawn again: the game's delays to 1.27 s (91-92 frames at 72 a "
                     "second: the second session's 91), both 0 to 0.63 s (45-46)",
               Near(game.viewEnd, gameEnd, 2 * kDt) && game.viewFrames >= 90 && game.viewFrames <= 93 && Near(zero.viewEnd, zeroEnd, 2 * kDt) &&
                   zero.viewFrames >= 44 && zero.viewFrames <= 47,
               "the game's delays: to %.3f s, %d frames; both 0: to %.3f s, %d frames", game.viewEnd, game.viewFrames, zero.viewEnd, zero.viewFrames);
    }
    {
        // A gun back 0.25 s later than the session's: the view waits for it (never a frame of the game's own arms with no gun drawn); one never back:
        // let go at hide (2.0 s); let go, never held again.
        Throw late = kGameDelays;
        late.gunBack = probe::kGunBack + 0.25f;
        Throw never = kGameDelays;
        never.gunBack = 99.0f;
        const Replay l = ReplayThrow(s, false, 0.0f, late), n = ReplayThrow(s, false, 0.0f, never);
        const bool again = !ViewHeld(false, false, false, 0.5f, s.hideFor) && ViewHeld(false, true, false, 0.5f, s.hideFor) &&
                           !ViewHeld(true, false, true, 0.5f, s.hideFor) && !ViewHeld(true, false, false, s.hideFor + 0.01f, s.hideFor) &&
                           !ViewHeld(true, false, false, std::nanf(""), s.hideFor);
        Report("e3", "a gun drawn again 0.25 s late: the view held till it is (1.47 s); a gun never back: let go at hide (2.0 s); let go, never held again; "
                     "a time not finite never holds it",
               Near(l.viewEnd, late.gunBack, 2 * kDt) && Near(n.viewEnd, s.hideFor, 2 * kDt) && again, "late: to %.3f s (its gun at %.3f); never back: to %.3f s; "
               "the rule's cases %d",
               l.viewEnd, late.gunBack, n.viewEnd, again);
    }
}

void RowShown() {
    const bool ok = ShownSlot(true, 6, 6, 0) == 0 && ShownSlot(false, 6, 6, 0) == 6 && ShownSlot(true, 0, 6, 0) == 0 && ShownSlot(true, 6, 6, 6) == 6 &&
                    ShownSlot(true, 6, 6, -1) == 6 && ShownSlot(true, 1, 6, 0) == 1 && ShownSlot(true, 6, -1, 0) == 6;
    Report("h1", "the game's short switch to its grenade kept from the hands and holsters through a throw's window, nothing else", ok,
           "window 6 after 0: %d; no window: %d; window 0: %d; after 6: %d; after none: %d; window 1: %d; no grenade slot: %d", ShownSlot(true, 6, 6, 0),
           ShownSlot(false, 6, 6, 0), ShownSlot(true, 0, 6, 0), ShownSlot(true, 6, 6, 6), ShownSlot(true, 6, 6, -1), ShownSlot(true, 1, 6, 0),
           ShownSlot(true, 6, -1, 0));
}

// ---- l1: the basis's lines, word for word ----
// The source tree this program was built from: the folder above its own (build\grenadetest.exe -> the tree's src\), with a trailing slash; "" not known.
std::string OwnTree() {
    char path[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (n == 0 || n >= MAX_PATH)
        return {};
    std::string p(path, n);
    for (int up = 0; up < 2; ++up) {
        const size_t slash = p.find_last_of("\\/");
        if (slash == std::string::npos)
            return {};
        p.resize(slash);
    }
    return p + "\\";
}
std::string ReadText(const char* path) {
    std::string text;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return text;
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        text.append(buffer, n);
    std::fclose(f);
    std::string out;
    out.reserve(text.size());
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}
// The body of the function whose head is `head`, to its closing brace at the start of a line.
std::string BodyOf(const std::string& code, const char* head) {
    const size_t at = code.find(head);
    if (at == std::string::npos)
        return {};
    const size_t end = code.find("\n}\n", at);
    return end == std::string::npos ? std::string() : code.substr(at, end - at);
}
void RowSource() {
    // The tree this program was built from (its src\, beside its build\), else the working folder's.
    const std::string tree = OwnTree();
    std::string skin = tree.empty() ? std::string() : ReadText((tree + "src\\skin.cpp").c_str());
    std::string mine = tree.empty() ? std::string() : ReadText((tree + "src\\grenade.h").c_str());
    if (skin.empty() || mine.empty()) {
        skin = ReadText("src\\skin.cpp");
        mine = ReadText("src\\grenade.h");
    }
    if (skin.empty() || mine.empty()) {
        Report("l1", "the sources read (the tree this program was built from, or the project folder)", false, "src\\skin.cpp %s, src\\grenade.h %s",
               skin.empty() ? "not read" : "read", mine.empty() ? "not read" : "read");
        return;
    }
    const std::string shot = BodyOf(skin, "bool ShotStart(const skin::HandTargets& t, const float* seen, const float* point, float* start) {");
    const std::string basis = BodyOf(mine, "inline bool ShotBasis(float yaw, float pitch, Basis& b) {");
    const char* const lines[] = {
        "const float cp = std::cos(pitch);",
        "const float f[3] = {-std::sin(yaw) * cp, std::sin(pitch), std::cos(yaw) * cp};",
        "float left[3] = {f[2], 0.0f, -f[0]};",
        "const float up[3] = {f[1] * left[2] - f[2] * left[1], f[2] * left[0] - f[0] * left[2], f[0] * left[1] - f[1] * left[0]};",
    };
    int inShot = 0, inMine = 0;
    for (const char* l : lines) {
        inShot += shot.find(l) != std::string::npos;
        inMine += basis.find(l) != std::string::npos;
    }
    const bool start = shot.find("start[0] = d[0] * left[0] + d[1] * left[1] + d[2] * left[2];") != std::string::npos &&
                       shot.find("start[2] = d[0] * f[0] + d[1] * f[1] + d[2] * f[2];") != std::string::npos;
    Report("l1", "src\\skin.cpp's ShotStart and src\\grenade.h's ShotBasis: the shot frame's lines word for word (x left, y up, z along the aim)",
           !shot.empty() && !basis.empty() && inShot == 4 && inMine == 4 && start, "ShotStart %s, its lines %d of 4, its start along them %s; ShotBasis %s, %d of 4",
           shot.empty() ? "not found" : "found", inShot, start ? "yes" : "NO", basis.empty() ? "not found" : "found", inMine);
}

// ---- l2, l3: the review's fixes (2026-12-02) that only the game runs, read from the tree this program was built from ----
std::string Squash(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s)
        if (c != ' ' && c != '\t' && c != '\n')
            out += c;
    return out;
}
// The statement from anchor to its first ';', squashed; "" not found.
std::string Statement(const std::string& code, const char* anchor) {
    const size_t at = code.find(anchor);
    if (at == std::string::npos)
        return {};
    const size_t end = code.find(';', at);
    return end == std::string::npos ? std::string() : Squash(code.substr(at, end - at + 1));
}
void RowSourceFixes() {
    const std::string tree = OwnTree();
    std::string g = tree.empty() ? std::string() : ReadText((tree + "src\\grenades.cpp").c_str());
    std::string h = tree.empty() ? std::string() : ReadText((tree + "src\\hands.cpp").c_str());
    if (g.empty() || h.empty()) {
        g = ReadText("src\\grenades.cpp");
        h = ReadText("src\\hands.cpp");
    }
    if (g.empty() || h.empty()) {
        Report("l2", "the sources read (the tree this program was built from, or the project folder)", false, "src\\grenades.cpp %s, src\\hands.cpp %s",
               g.empty() ? "not read" : "read", h.empty() ? "not read" : "read");
        return;
    }
    const std::string all = Squash(g);
    const std::string begin = Squash(BodyOf(g, "bool BeginThrow(const Plan& p) {"));
    const std::string hand = Squash(BodyOf(g, "void ThrowFromHand(const grenade::Result& r, bool thrown, bool dud = false, const float* spinRoom = nullptr,"));
    const std::string dud = Squash(BodyOf(g, "void PutBackDud() {"));
    const std::string frame = Squash(BodyOf(g, "void OnFrame() {"));
    const std::string hands = Squash(BodyOf(g, "void Hands(const HandsIn& in, HandsOut& out) {"));
    const std::string watch = Squash(BodyOf(g, "void StepWatch() {"));
    const auto has = [](const std::string& body, const char* code) { return !body.empty() && body.find(Squash(code)) != std::string::npos; };
    struct Check {
        const char* what;
        bool ok;
    };
    const Check checks[] = {
        {"a drop thrown only steered (finding 3)", has(begin, "if (p.mustSteer && !(p.steer && data)) {") && has(hand, "p.mustSteer = !thrown;")},
        {"a test's dud made or no throw (finding 5)",
         has(begin, "if (!w.projectile || !Read(w.projectile + gd::kDetonateOnTimeout, &w.detonate, 1) || !Write(w.projectile + gd::kDetonateOnTimeout, &off, 1)) {") &&
             all.find("aLIVEgrenade") == std::string::npos},
        {"no throw while a dud waits to be put back", has(begin, "if (g_written.dud) {") && has(hands, "f.throwPending = g_driver.phase != Phase::kIdle || g_written.dud;")},
        {"the dud put back only where the M67's data still names it, else kept (finding 10)",
         has(dud, "if (!gr.firing) {") && has(dud, "if (ReadPointer(gr.firing + gd::kProjectile) != w.projectile) {") &&
             has(frame, "g_watch.on || g_written.dud ? FindGrenades() : Grenades{};")},
        {"no throw mid-way through the launcher's shot, its reload or the gun's (finding 11)",
         has(hand, "input::M320ShotUnderway()") && has(hand, "input::M320GameReloading()") && has(hand, "input::GameReloadSince() < 2500")},
        {"the hands stale by frames without them, not one long frame (finding 4)",
         has(frame, "g_framesWithoutHands >= kHandsStaleFrames && GetTickCount64() - g_handsAt > kHandsStaleMs") && has(hands, "g_framesWithoutHands = 0;")},
        {"the probe compares with the start and speed written last (finding 14)", has(frame, "std::memcpy(g_watch.written, startWorld, sizeof(g_watch.written));")},
        {"the probe's fall matched against the M67's own gravity (finding 6)", has(watch, "const float score = std::fabs(ay - w.gravity);")},
        {"the flying copy's reach from its launch (findings 1, 12)", has(hand, "p.flight.reach = l.reach;") && has(hand, "in.gameStart = Length3(d.f(gd::kStart));")},
    };
    int right = 0;
    std::string wrong;
    for (const Check& c : checks) {
        if (c.ok)
            ++right;
        else
            wrong += std::string(wrong.empty() ? "" : "; ") + c.what;
    }
    const int n = static_cast<int>(sizeof(checks) / sizeof(checks[0]));
    Report("l2", "src\\grenades.cpp: the review's fixes in place (a drop only steered, a test's dud or no throw, the dud put back where the M67 names it, "
                 "no throw mid-sequence, the hands stale by frames, the probe's written numbers and gravity, the copy's reach)",
           right == n, "%d of %d%s%s", right, n, wrong.empty() ? "" : ": missing ", wrong.c_str());
    // Every module that takes a squeeze leaves a grenade's hand alone (one owner per squeeze: finding 2).
    struct Module {
        const char* name;
        const char* anchor;
    };
    const Module modules[] = {
        {"the grenade launcher's left", "left.busy = pouch::HoldingSide() == 0 || reload::HandleSide() == 0"},
        {"the grenade launcher's right", "right.busy = pouch::HoldingSide() == 1 || reload::HandleSide() == 1"},
        {"the shotgun's shells, left", "left.busy = pouch::HoldingSide() == 0 || g_onLauncherBy[0]"},
        {"the shotgun's shells, right", "right.busy = pouch::HoldingSide() == 1 || g_onLauncherBy[1]"},
        {"the pouch", "f.handFree = f.handFree && !QteHand(side)"},
        {"a held gun's magazine, right", "hf.handFree = !g_onLauncherBy[1]"},
        {"a held gun's magazine, left", "hf.handFree = !g_onLauncher && !g_lining"},
        {"the Stinger's flap", "ff.handFree = !g_onLauncher && !g_lining"},
        {"the rocket", "rf.handFree = !g_leftOnGrip"},
    };
    int told = 0;
    std::string missing;
    for (const Module& m : modules) {
        const std::string st = Statement(h, m.anchor);
        if (!st.empty() && st.find("grenades::Holding(") != std::string::npos)
            ++told;
        else
            missing += std::string(missing.empty() ? "" : "; ") + m.name + (st.empty() ? " (not found)" : "");
    }
    const int nm = static_cast<int>(sizeof(modules) / sizeof(modules[0]));
    Report("l3", "src\\hands.cpp: every module that takes a squeeze leaves a grenade's hand alone (the launcher's, the shells', the pouch, a held gun's "
                 "magazine, the Stinger's flap, the rocket)",
           told == nm, "%d of %d told%s%s", told, nm, missing.empty() ? "" : ": not ", missing.c_str());
}

// ---- g1: the game's own reflection ----
struct ImageFile {
    std::vector<uint8_t> bytes;
    static constexpr uint32_t kBase = 0x400000;
    bool U32(uint32_t va, uint32_t& out) const {
        if (va < kBase || va - kBase + 4 > bytes.size())
            return false;
        std::memcpy(&out, &bytes[va - kBase], 4);
        return true;
    }
    bool U8(uint32_t va, uint8_t& out) const {
        if (va < kBase || va - kBase >= bytes.size())
            return false;
        out = bytes[va - kBase];
        return true;
    }
    std::string Text(uint32_t va) const {
        if (va < kBase || va - kBase >= bytes.size())
            return {};
        std::string s;
        for (size_t i = va - kBase; i < bytes.size() && bytes[i] && s.size() < 96; ++i) {
            if (bytes[i] < 32 || bytes[i] > 126)
                return {};
            s += static_cast<char>(bytes[i]);
        }
        return s;
    }
};
// A type's fields by name: (offset). Class data: fields at +0x18; a value type's: at +0x14; the count at +0x0D.
struct Field {
    std::string name;
    uint32_t offset = 0, type = 0;
};
std::vector<Field> FieldsAt(const ImageFile& m, uint32_t data, uint32_t fieldsAt) {
    std::vector<Field> out;
    uint32_t fields = 0;
    uint8_t count = 0;
    if (!m.U32(data + fieldsAt, fields) || !m.U8(data + 0x0D, count))
        return out;
    for (int i = 0; i < count; ++i) {
        uint32_t r[3];
        if (!m.U32(fields + 12 * i, r[0]) || !m.U32(fields + 12 * i + 4, r[1]) || !m.U32(fields + 12 * i + 8, r[2]))
            return {};
        Field f;
        f.name = m.Text(r[0]);
        f.offset = r[1] >> 16;
        f.type = r[2];
        if (f.name.empty())
            return {};
        out.push_back(f);
    }
    return out;
}
std::string TypeName(const ImageFile& m, uint32_t type) {
    uint32_t data = 0, name = 0;
    return m.U32(type, data) && m.U32(data, name) ? m.Text(name) : std::string();
}
// A class's data by its name: a pointer to the name whose +0x18 holds that many named fields.
uint32_t ClassData(const ImageFile& m, const char* name) {
    const std::string needle = std::string(1, '\0') + name + '\0';
    const auto* b = m.bytes.data();
    const size_t n = m.bytes.size();
    for (size_t at = 0; at + needle.size() <= n;) {
        const void* hit = std::search(b + at, b + n, needle.begin(), needle.end());
        const size_t i = static_cast<const uint8_t*>(hit) - b;
        if (i + needle.size() > n)
            break;
        const uint32_t va = ImageFile::kBase + static_cast<uint32_t>(i) + 1;
        for (size_t k = 0; k + 4 <= n; k += 4) {
            uint32_t v;
            std::memcpy(&v, b + k, 4);
            if (v != va)
                continue;
            const uint32_t data = ImageFile::kBase + static_cast<uint32_t>(k);
            if (!FieldsAt(m, data, 0x18).empty())
                return data;
        }
        at = i + 1;
    }
    return 0;
}
int Offset(const std::vector<Field>& fields, const char* name, uint32_t* type = nullptr) {
    for (const Field& f : fields)
        if (f.name == name) {
            if (type)
                *type = f.type;
            return static_cast<int>(f.offset);
        }
    return -1;
}
void RowReflection(const char* file, const char* id) {
    ImageFile m;
    char path[128];
    std::snprintf(path, sizeof(path), "build\\%s", file);
    {
        FILE* f = nullptr;
        if (fopen_s(&f, path, "rb") == 0 && f) {
            std::fseek(f, 0, SEEK_END);
            const long size = std::ftell(f);
            std::fseek(f, 0, SEEK_SET);
            if (size > 0) {
                m.bytes.resize(static_cast<size_t>(size));
                if (std::fread(m.bytes.data(), 1, m.bytes.size(), f) != m.bytes.size())
                    m.bytes.clear();
            }
            std::fclose(f);
        }
    }
    if (m.bytes.size() < 0x2000000) {
        char why[200];
        std::snprintf(why, sizeof(why), "no %s (a bf3.exe decrypted) from the project folder: the offsets against the game's own reflection not checked", path);
        Skip(id, why);
        return;
    }
    using namespace grenade::data;
    const uint32_t firing = ClassData(m, "FiringFunctionData"), projectile = ClassData(m, "ProjectileEntityData"),
                   grenadeData = ClassData(m, "GrenadeEntityData");
    const std::vector<Field> ff = firing ? FieldsAt(m, firing, 0x18) : std::vector<Field>{};
    uint32_t shotType = 0, logicType = 0;
    const int shot = Offset(ff, "Shot", &shotType), logic = Offset(ff, "FireLogic", &logicType);
    uint32_t shotData = 0, logicData = 0;
    m.U32(shotType, shotData);
    m.U32(logicType, logicData);
    const std::vector<Field> sc = shotData ? FieldsAt(m, shotData, 0x14) : std::vector<Field>{};
    const std::vector<Field> fl = logicData ? FieldsAt(m, logicData, 0x14) : std::vector<Field>{};
    uint32_t holdType = 0, holdData = 0;
    const int hold = Offset(fl, "HoldAndRelease", &holdType);
    m.U32(holdType, holdData);
    const std::vector<Field> hr = holdData ? FieldsAt(m, holdData, 0x14) : std::vector<Field>{};
    // A class's own fields and its bases' (each base's data at +0x10's info's first word).
    const auto withBases = [&](uint32_t data) {
        std::vector<Field> all;
        for (int depth = 0; data && depth < 12; ++depth) {
            const std::vector<Field> own = FieldsAt(m, data, 0x18);
            all.insert(all.end(), own.begin(), own.end());
            uint32_t base = 0, next = 0;
            if (!m.U32(data + 0x10, base) || !base || !m.U32(base, next) || next == data)
                break;
            data = next;
        }
        return all;
    };
    const std::vector<Field> pe = withBases(projectile), ge = withBases(grenadeData);
    const uint32_t weaponFiring = ClassData(m, "WeaponFiringData");
    const std::vector<Field> wf = withBases(weaponFiring);
    struct Want {
        const char* what;
        int got;
        uint32_t want;
    };
    const Want wants[] = {
        {"FiringFunctionData.Shot.InitialPosition", shot + Offset(sc, "InitialPosition"), kStart},
        {"... InitialDirection", shot + Offset(sc, "InitialDirection"), kDirection},
        {"... InitialSpeed", shot + Offset(sc, "InitialSpeed"), kSpeed},
        {"... InheritWeaponSpeedAmount", shot + Offset(sc, "InheritWeaponSpeedAmount"), kInherit},
        {"... ProjectileData", shot + Offset(sc, "ProjectileData"), kProjectile},
        {"... SpawnDelay", shot + Offset(sc, "SpawnDelay"), kSpawnDelay},
        {"... ForceSpawnToCamera", shot + Offset(sc, "ForceSpawnToCamera"), kToCamera},
        {"... ActiveForceSpawnToCamera", shot + Offset(sc, "ActiveForceSpawnToCamera"), kActiveToCamera},
        {"... SpawnVisualAtWeaponBone", shot + Offset(sc, "SpawnVisualAtWeaponBone"), kVisualAtBone},
        {"FiringFunctionData.FireLogic.HoldAndRelease.MaxHoldTime", logic + hold + Offset(hr, "MaxHoldTime"), kHoldMost},
        {"... MinPowerModifier", logic + hold + Offset(hr, "MinPowerModifier"), kPowerLeast},
        {"... MaxPowerModifier", logic + hold + Offset(hr, "MaxPowerModifier"), kPowerMost},
        {"... PowerIncreasePerSecond", logic + hold + Offset(hr, "PowerIncreasePerSecond"), kPowerRate},
        {"... Delay", logic + hold + Offset(hr, "Delay"), kHoldDelay},
        {"ProjectileEntityData.TimeToLive", Offset(pe, "TimeToLive"), kTimeToLive},
        {"ProjectileEntityData.DetonateOnTimeout", Offset(pe, "DetonateOnTimeout"), kDetonateOnTimeout},
        {"GrenadeEntityData.Gravity", Offset(ge, "Gravity"), kGravityAt},
        {"... CollisionSpeedMultiplier", Offset(ge, "CollisionSpeedMultiplier"), kBounceAt},
        {"... MinBounceSpeed", Offset(ge, "MinBounceSpeed"), kRestBelowAt},
        {"WeaponFiringData.PrimaryFire", Offset(wf, "PrimaryFire"), kPrimaryFire},
        {"... DeployTime", Offset(wf, "DeployTime"), kDeployTime},
    };
    int right = 0;
    std::string wrong;
    for (const Want& w : wants) {
        if (w.got == static_cast<int>(w.want))
            ++right;
        else {
            char one[128];
            std::snprintf(one, sizeof(one), "%s%s at +0x%X (grenade.h +0x%X)", wrong.empty() ? "" : "; ", w.what, w.got, w.want);
            wrong += one;
        }
    }
    const int n = static_cast<int>(sizeof(wants) / sizeof(wants[0]));
    const bool types = TypeName(m, shotType) == "ShotConfigData" && TypeName(m, logicType) == "FireLogicData" && TypeName(m, holdType) == "HoldAndReleaseData";
    char what[300];
    std::snprintf(what, sizeof(what), "every offset of the game's data grenade.h writes or reads, against %s's own reflection (FiringFunctionData's Shot and "
                  "FireLogic, HoldAndRelease, the projectile's data, the grenade's, WeaponFiringData's)", file);
    Report(id, what,
           right == n && types && firing && projectile && grenadeData && weaponFiring,
           "%d of %d as grenade.h has them%s%s; Shot at +0x%X (%s), FireLogic at +0x%X (%s), HoldAndRelease at +0x%X (%s)", right, n, wrong.empty() ? "" : ": ",
           wrong.c_str(), shot, TypeName(m, shotType).c_str(), logic, TypeName(m, logicType).c_str(), hold, TypeName(m, holdType).c_str());
}

// ---- e1: what's seen through the game's throw (grenades.txt "throwview"; skin.cpp's GrenadeFirstPerson and the arms held) ----
void RowThrowView() {
    using grenade::draws::IsM67;
    const bool keys = IsM67(7065, 0, 0) && IsM67(7065, 7065, 0) && !IsM67(7065, 0, 1) && !IsM67(7065, 100, 0) && !IsM67(4380, 0, 0) && !IsM67(13755, 15051, 0);
    Report("e1", "the game's own grenade in first person by its draws as the probe found them (7065 from 0, its depth 7065 from 7065), nothing else", keys,
           "%d", keys);
    const std::string tree = OwnTree();
    std::string skin = tree.empty() ? std::string() : ReadText((tree + "src\\skin.cpp").c_str());
    std::string g = tree.empty() ? std::string() : ReadText((tree + "src\\grenades.cpp").c_str());
    if (skin.empty() || g.empty()) {
        skin = ReadText("src\\skin.cpp");
        g = ReadText("src\\grenades.cpp");
    }
    const std::string first = BodyOf(skin, "bool GrenadeFirstPerson(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
    const std::string draw = BodyOf(skin, "void DrawIndexed(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
    const std::string arms = BodyOf(skin, "bool DrawArms(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {");
    const std::string rig = BodyOf(skin, "bool DrawLauncherRig(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {");
    const std::string update = BodyOf(skin, "void Update() {");
    const std::string view = BodyOf(g, "bool ThrowViewHands() {");
    const std::string begin = BodyOf(g, "bool BeginThrow(const Plan& p) {");
    const std::string bare = BodyOf(skin, "bool DrawBareArms(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, bool cuff,");
    const std::string summary = BodyOf(g, "void OnFrame() {");
    const bool hidden = first.find("if (!grenade::draws::LeaveOut(grenades::ThrowViewHands(), g_throwHold.load(std::memory_order_relaxed), "
                                   "g_throwArmsFrame.load(std::memory_order_relaxed),") != std::string::npos &&
                        first.find("if (stencil != kFirstPersonStencil)") != std::string::npos &&
                        draw.find("if (GrenadeFirstPerson(which, ctx, count, start, base))\n                return;") != std::string::npos &&
                        skin.find("g_glovesSeenFrame") == std::string::npos;
    // The arms' draw stamped only when the mod drew it through the throw: the gloves' colour draw by DrawLauncherRig or DrawArms, the bare arms on a rig.
    const bool stamped = draw.find("if (moved && arms == &kArmDraws[0] && g_throwHold.load(std::memory_order_relaxed))\n                    g_throwArmsFrame.store(") !=
                             std::string::npos &&
                         bare.find("if (rigArms && g_throwHold.load(std::memory_order_relaxed))\n            g_throwArmsFrame.store(") != std::string::npos &&
                         bare.find("rigArms = true;") != std::string::npos;
    // DrawArms through the throw: let in by the hold (the rifle's, or a rig DrawLauncherRig can't place), no game arm left as sent (the right glove the
    // game's folded away as a hidden one, the left unseen too).
    const bool held = arms.find("const bool throwHold = g_throwHold.load(std::memory_order_relaxed);") != std::string::npos &&
                      arms.find("g_knifeHandsNow.load(std::memory_order_relaxed) < 0 && !throwHold && !emptyHands)\n        return false;") != std::string::npos &&
                      arms.find("const bool rightFolds = t.rightGlove == skin::kRightHidden || (throwHold && t.rightGlove == skin::kRightGame);") != std::string::npos &&
                      arms.find("const bool leftFolds = t.gunLying || t.stowed || t.knifeHand >= 0 || throwHold || t.emptyHands;") != std::string::npos &&
                      arms.find("default:  // kRightGame: as the game sent it (through the mod's grenade throw folded away: rightFolds)\n                    if (rightFolds)\n                        Collapse(bone, fold[1]);") !=
                          std::string::npos &&
                      arms.find("else if (t.rightGlove != skin::kRightGame || rightFolds)\n                    Collapse(bone, fold[1]);") != std::string::npos &&
                      rig.find("!(g_throwHold.load(std::memory_order_relaxed) && g_throwHoldRig.load(std::memory_order_relaxed))") != std::string::npos &&
                      update.find("if (grenades::ThrowViewHands()) {") != std::string::npos &&
                      update.find("const bool rig = g_launcherOn.load(std::memory_order_relaxed) && (LauncherDrawnLast() || HeldDrawnLast());") != std::string::npos &&
                      update.find("g_rigThisFrame.store(LauncherDrawnLast() || HeldDrawnLast() || (g_throwHold.load(std::memory_order_relaxed) && "
                                  "g_throwHoldRig.load(std::memory_order_relaxed)),") != std::string::npos;
    // (The view held from the key, g_viewHold, till the throw's over and the gun's drawn again: grenade::ViewHeld in OnFrame, e5; "throwview hands", or
    // forced for a throw by its own copy drawn, g_copyView: l5.)
    const bool gated = Squash(view).find(Squash("return g_on.load(std::memory_order_relaxed) && (g_throwHands.load(std::memory_order_relaxed) || "
                                                "g_copyView.load(std::memory_order_relaxed)) && g_viewHold.load(std::memory_order_relaxed);")) != std::string::npos &&
                       begin.find("grenade::Begin(g_driver, gr.count(), w.on, w.dud, keepAfterOut);") != std::string::npos;
    // The probe's summary: past its own window (kProbeSeconds), never the first 3 s.
    const bool past = summary.find("std::snprintf(past, sizeof(past), \"past %.0f\", static_cast<double>(kProbeSeconds));") != std::string::npos &&
                      summary.find("\"past 3 s\"") == std::string::npos;
    Report("e1", "src\\skin.cpp: through the mod's throw (grenades on, throwview hands) the game's own grenade left out of first person only while the mod "
                 "drew the arms (this frame or the last: the gloves by the rig or DrawArms, the bare arms on a rig); the arms held on the gun the hands held "
                 "as it began (the rifle's, or a rig's only with launcher on), no game arm left as sent; src\\grenades.cpp: only with grenades on, "
                 "throwview hands and a throw with the game; its stay after the grenade's out from the game's SpawnDelay; the probe's summary past its 4 s",
           hidden && stamped && held && gated && past, "hidden %d, stamped %d, held %d, gated %d, past %d (sources %s)", hidden, stamped, held, gated, past,
           skin.empty() || g.empty() ? "NOT READ" : "read");
    // The rule itself (grenade::draws::LeaveOut): left out with throwview hands, the hold and the arms drawn by the mod this frame or the last; kept
    // whole with the arms the game's (never drawn by the mod, or 2 frames ago and more: Dima's levels, a hand it can't place), no hold, throwview game.
    using grenade::draws::LeaveOut;
    const bool rule = LeaveOut(true, true, 100, 100) && LeaveOut(true, true, 99, 100) && !LeaveOut(true, true, 98, 100) && !LeaveOut(true, true, 0, 100) &&
                      !LeaveOut(true, false, 100, 100) && !LeaveOut(false, true, 100, 100) && LeaveOut(true, true, 0xFFFFFFFFu, 0u);
    Report("e1", "the rule: the game's grenade left out only with throwview hands, the arms held and drawn by the mod this frame or the last (its draw may "
                 "come before theirs); kept with its arm otherwise (never an empty game arm)",
           rule, "%d", rule);
}

// ---- e4, e5: the hands' view through the throw, the second session's pictures 06-08 and what holds the gun now ----
void RowsThrowViewHold() {
    const std::string tree = OwnTree();
    std::string skin = tree.empty() ? std::string() : ReadText((tree + "src\\skin.cpp").c_str());
    std::string h = tree.empty() ? std::string() : ReadText((tree + "src\\hands.cpp").c_str());
    std::string g = tree.empty() ? std::string() : ReadText((tree + "src\\grenades.cpp").c_str());
    if (skin.empty() || h.empty() || g.empty()) {
        skin = ReadText("src\\skin.cpp");
        h = ReadText("src\\hands.cpp");
        g = ReadText("src\\grenades.cpp");
    }
    // The cause: 30 frames after the gun's last draw (+0.71 s; its grenade out at +0.97 s) HeldDrawnLast went false mid-throw, hands.cpp's HeldNow said
    // no held gun, and the gun was placed by the launcher's own grip: the AKS-74u's right palm (the session's "Free hands: the AKS-74u in hand: by its
    // pistol grip at (-0.031 -0.080 0.193)") against hands.cpp's launcher grip, the gun's frame moved by their difference along its own axes.
    const float aks[3] = {-0.031f, -0.080f, 0.193f};
    float launcher[3] = {};
    const std::string grip = Squash(Statement(h, "float launcherGrip[3] = {"));
    const bool read = std::sscanf(grip.c_str(), "floatlauncherGrip[3]={%ff,%ff,%ff};", &launcher[0], &launcher[1], &launcher[2]) == 3;
    const float d[3] = {aks[0] - launcher[0], aks[1] - launcher[1], aks[2] - launcher[2]};
    const float jump = Len(d);
    const std::string heldNow = Squash(BodyOf(skin, "void HeldNow(HeldNowOut& out) {"));
    const std::string update = Squash(BodyOf(skin, "void Update() {"));
    const auto has = [](const std::string& body, const char* code) { return !body.empty() && body.find(Squash(code)) != std::string::npos; };
    const bool kept = has(heldNow, "if (!out.held && g_throwHeldLatched && g_throwHold.load(std::memory_order_relaxed) && g_throwHoldRig.load(std::memory_order_relaxed) &&") &&
                      has(heldNow, "g_throwHeldNow.id == indices)") && has(heldNow, "out = g_throwHeldNow;") &&
                      has(update, "const bool heldLatch = rig && HeldDrawnLast();") && has(update, "HeldNow(heldNow);") &&
                      has(update, "g_throwHeldLatched = heldLatch && heldNow.held;") &&
                      has(update, "g_throwHoldLauncher.store(rig && !heldLatch && LauncherDrawnLast(), std::memory_order_relaxed);") &&
                      has(update, "g_throwHeldLatched = false;") && has(Squash(skin), "bool ThrowHoldsLauncher() {");
    // hands.cpp takes the held gun from HeldNow alone (its grip, its raise, the rig's left arm by it).
    const std::string hs = Squash(h);
    const auto inHands = [&](const char* code) { return hs.find(Squash(code)) != std::string::npos; };
    const bool hands = inHands("const bool heldGun = held.held;") && inHands("std::memcpy(launcherGrip, held.rightPalm, sizeof(launcherGrip));") &&
                       inHands("SightsTurn(heldGun ? held.up : skin::LauncherUp(), heldGun ? held.right : 0.0f, raise);");
    Report("e4", "the second session's pictures 06-08 (a bare forearm with no upper arm, an arm from the lower right): 30 frames after the gun's last draw "
                 "the held gun was taken for none mid-throw, the gun placed on the launcher's grip (14.5 cm out); now src\\skin.cpp's HeldNow keeps the gun "
                 "latched at the key through the hold (the same gun), src\\hands.cpp's grip, raise and left arm by it",
           read && jump > 0.14f && jump < 0.15f && kept && hands, "the grip's jump %.1f cm (%s); the latch %s; hands.cpp %s", jump * 100.0f,
           read ? "hands.cpp's launcher grip read" : "NOT READ", kept ? "in place" : "MISSING", hands ? "as it should" : "NOT");
    // The SMAW alike (the review of 2026-12-02: only its left arm was kept, so 30 frames after its last draw launcherHands went false, the left glove's
    // owner with it, and a tracked left glove went from its controller onto the SMAW's front grip till it was drawn again): ThrowHoldsLauncher keeps it
    // the gun in hand for the hands (smawKept: its profile, launcherHeld and launcherHands, the left glove's owner, the left arm, its shape and recoil's
    // gun), while its rockets, its rounds by hand and its reload go by what the game draws (smawHeld, smawHands).
    const size_t keptAt = hs.find(Squash("const bool smawKept = skin::LauncherInHand() || skin::ThrowHoldsLauncher();"));
    const size_t heldAt = hs.find(Squash("const bool launcherHeld = smawKept || heldGun;"));
    const bool smaw = keptAt != std::string::npos && heldAt != std::string::npos && keptAt < heldAt && inHands("in.launcher = smawKept && skin::LauncherHands();") &&
                      inHands("const bool smawHeld = skin::LauncherInHand();") && inHands("const bool launcherHands = launcherHeld && skin::LauncherHands();") &&
                      inHands("const bool smawHands = smawHeld && skin::LauncherHands();") && inHands("ammo::SetLauncherByHand(smawHands);") &&
                      inHands("rf.launcher = smawHands;") && inHands("const bool smawDrawn = launcherHands && smawKept && !heldGun;") &&
                      inHands("const char* shape = pistolHeld ? nullptr : heldGun ? held.shape : smawKept ? \"smaw\" : \"m416\";") &&
                      // (the left glove's owner by launcherHands and the tracked left: in one line, or by gameleft.h's LeftFree from the same, since the
                      // owner's-fixes lane of 2026-12-02)
                      (inHands("t.launcherLeftFree = launcherHands && (trackedLeft || rocketTesting || heldTesting) &&") ||
                       (inHands("lf.launcherHands = launcherHands;") && inHands("lf.trackedLeft = trackedLeft;") &&
                        inHands("lf.testLeft = rocketTesting || heldTesting;") && inHands("t.launcherLeftFree = gameleft::LeftFree(lf);"))) &&
                      inHands("if (launcherHeld && t.gun && t.rightOnPistol && !(t.launcherLeftFree && t.left) && skin::LeftHandOnRig(t.launcherGameHands, t.rigLeftHand)) {") &&
                      !inHands("launcherHeld || skin::ThrowHoldsLauncher()") && has(Squash(skin), "bool ThrowHoldsLauncher() {");
    Report("e6", "a throw with the SMAW in hand (throwview hands): kept the gun in hand for the hands through the hold (src\\hands.cpp's smawKept: its "
                 "profile, its grips, the left glove's owner, never the game's left hand on its front grip for a tracked left, its left arm, its shape), its "
                 "rockets, rounds by hand and reload by what the game draws (smawHeld, smawHands)",
           smaw, "%s", smaw ? "in place" : "MISSING");
    // grenades.cpp: the view held from the key (with the throw), on in OnFrame by ViewHeld till the gun's drawn again, read by ThrowViewHands; the bridge
    // and the view by "hide" on by the key's lateness (HideFor), the holsters' hide set at the key for its longest (HideMost).
    const std::string begin = Squash(BodyOf(g, "bool BeginThrow(const Plan& p) {"));
    const std::string frame = Squash(BodyOf(g, "void OnFrame() {"));
    const bool view = has(begin, "g_underway = true;\n    g_viewHold = true;") && has(frame, "const int gunAgo = skin::GunDrawnFramesAgo();") &&
                      has(frame, "g_viewHold = grenade::ViewHeld(g_viewHold.load(std::memory_order_relaxed), g_underway.load(std::memory_order_relaxed), gunAgo >= 0 && gunAgo <= 2,") &&
                      has(frame, "SinceKey(), hideFor);") && has(frame, "const float hideFor = grenade::HideFor(g_set, g_driver);") &&
                      has(frame, "g_bridge = g_driver.phase != Phase::kIdle && g_driver.since <= hideFor;") &&
                      has(begin, "ammo::HideGameSlot(gr.slot, static_cast<unsigned>(grenade::HideMost(g_set) * 1000.0f));") &&
                      has(Squash(g), "g_bridgeMs = static_cast<unsigned>(grenade::HideMost(s) * 1000.0f);") && Squash(g).find("g_set.hideFor") == std::string::npos;
    Report("e5", "src\\grenades.cpp: the hands' view held from the key with the throw, then by grenade::ViewHeld each frame (the gun drawn in the last 2 "
                 "frames, the clock, hide); the bridge and the view by hide counted from the key's release (HideFor), the holsters' hide and the bridge's "
                 "longest set for the key's most (HideMost)",
           view, "%s", view ? "in place" : "MISSING");
}

// ---- w1-w7: the probe's look for the grenade's own flight (grenade.h's watch rules; src\grenadewalk.h's walk on this program's own memory) ----
void RowsWatch() {
    namespace w = grenade::watch;
    {
        const bool ok = w::Reads(0x1000, 0x04) && !w::Reads(0x1000, 0x404) && !w::Reads(0x1000, 0x204) && !w::Reads(0x1000, 0x104) && !w::Reads(0x1000, 0x02) &&
                        !w::Reads(0x1000, 0x40) && !w::Reads(0x1000, 0x08) && !w::Reads(0x2000, 0x04) && !w::Reads(0x10000, 0x04) &&
                        w::Slow(w::kSlowCycles + 1) && !w::Slow(320000) && !w::Slow(w::kSlowCycles);
        Report("w1", "a look reads committed read-write pages with no modifier alone (never write-combined, uncached, a guard page, read-only, executable, "
                     "copy-on-write, reserved or free); a 256 KB piece over 8,000,000 of its thread's own cycles is slow (plain RAM about 320,000)",
               ok, "%d", ok);
    }
    {
        uint8_t a[64] = {}, b[64] = {};
        b[63] = 1;
        const float f[12] = {std::nanf(""), 0.0f, 0.0f, 10.0f, 20.0f, 30.0f, -79.5f, 64.4f, -69.5f, INFINITY, 1.0f, 2.0f};
        const float eye[3] = {-79.66f, 64.51f, -69.61f};
        const float d = w::Nearest(f, 12, eye), none = w::Nearest(f, 2, eye);
        const bool ok = w::Hash(a, 64) == w::Hash(a, 64) && w::Hash(a, 64) != w::Hash(b, 64) && Near(d, 0.223f, 0.002f) && std::isinf(none);
        Report("w2", "the memory round a place as one number (one byte changed, another); the nearest three numbers in a row to the eye (none not finite)", ok,
               "nearest %.3f m, of two numbers %f", d, none);
    }
    {
        // The second session's C2 (2026-12-02 11:13:23): 64 places and more before the grenade's own in the order of their addresses. 300 of the level's at
        // lower addresses, unchanged since the look from the key and far from the eye; the grenade's own at C1's EA88F614, new, 1.2 m from the eye; an
        // earlier grenade's place reused by this one (the same place, its memory changed) and an old dud's lying still (unchanged).
        std::vector<w::Hit> before, after;
        for (uint32_t k = 0; k < 300; ++k) {
            w::Hit hit;
            hit.place = 0x20000000u + k * 0x40u;
            hit.hash = 1000u + k;
            before.push_back(hit);
            hit.toEye = 80.0f + static_cast<float>(k);
            after.push_back(hit);
        }
        w::Hit reused, dud, own;
        reused.place = 0xE0000040u, reused.hash = 7, reused.toEye = 4.0f;
        dud.place = 0xE0000080u, dud.hash = 8, dud.toEye = 14.0f;
        before.push_back(reused), before.push_back(dud);
        reused.hash = 9;
        after.push_back(reused), after.push_back(dud);
        own.place = 0xEA88F614u, own.hash = 42, own.toEye = 1.2f;
        after.push_back(own);
        std::vector<w::Hit> byAddress = after;
        std::sort(byAddress.begin(), byAddress.end(), [](const w::Hit& x, const w::Hit& y) { return x.place < y.place; });
        bool oldFinds = false;
        for (size_t k = 0; k < byAddress.size() && k < 64; ++k)
            oldFinds = oldFinds || byAddress[k].place == own.place;
        const w::Choice c = w::Choose(before, true, after);
        const w::Choice alone = w::Choose({}, false, after);
        const bool ok = !oldFinds && c.same == 301 && c.candidates == 2 && c.places.size() == 2 && c.places[0] == own.place && c.places[1] == reused.place &&
                        !c.capped && Near(c.nearest, 1.2f, 1e-4f) && c.nearCount == 2 && alone.candidates == 303 && alone.capped &&
                        alone.places.size() == static_cast<size_t>(w::kWatchMost) && alone.places[0] == own.place;
        Report("w3", "the second session's C2 replayed: the old first 64 by address miss the grenade; now the 300 places unchanged since the key and an old dud "
                     "lying still left out, the grenade's own and a place it reused sampled, the nearest first; with no look from the key the nearest of all "
                     "first and the sampling's cap of 128 said",
               ok, "the old rule finds it %d; left out %d, kept %d (first %08X, %.1f m), capped %d; alone: %d kept of %d, capped %d, first %08X", oldFinds,
               c.same, c.candidates, c.places.empty() ? 0u : c.places[0], c.nearest, c.capped, static_cast<int>(alone.places.size()), alone.candidates,
               alone.capped, alone.places.empty() ? 0u : alone.places[0]);
    }
    // The walk itself on this program's own memory: a value of its own (made now, in no file), planted in pages of each kind.
    LARGE_INTEGER t0;
    QueryPerformanceCounter(&t0);
    const uint32_t target = 0x81000003u ^ (static_cast<uint32_t>(t0.QuadPart) & 0x00FFFFF0u) ^ (GetCurrentProcessId() << 8);
    const float eye[3] = {-79.66f, 64.51f, -69.61f};
    auto* rw = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x40000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    auto* wc = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE | PAGE_WRITECOMBINE));
    auto* ro = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!rw || !wc || !ro) {
        Report("w4", "the walk's test pages made", false, "VirtualAlloc %p %p %p", rw, wc, ro);
    } else {
        const auto put = [](uint8_t* at, uint32_t v) { std::memcpy(at, &v, sizeof(v)); };
        const auto putEye = [&](uint8_t* at, float off) {
            const float p[3] = {eye[0] + off, eye[1] + off, eye[2] + off};
            std::memcpy(at, p, sizeof(p));
        };
        // rw: four places (the level's three, far, one 64 bytes into its region; a grenade's 0.17 m from the eye, its place +396 bytes as C1's was); wc
        // and ro: one each.
        put(rw + 0x40, target), put(rw + 0x1000, target), put(rw + 0x2000, target), put(rw + 0x8000, target);
        putEye(rw + 0x8000 + 396, 0.1f);
        put(wc + 0x100, target);
        put(ro + 0x100, target);
        DWORD was = 0;
        const bool locked = VirtualProtect(ro, 0x10000, PAGE_READONLY, &was) != FALSE;
        grenadewalk::Result first;
        grenadewalk::Walk(target, 0, eye, t0, first);
        const auto at = [&](const grenadewalk::Result& r, uintptr_t place) -> const w::Hit* {
            for (const w::Hit& hit : r.hits)
                if (hit.place == static_cast<uint32_t>(place))
                    return &hit;
            return nullptr;
        };
        const auto u32 = [](const uint8_t* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); };
        const w::Hit* grenadeHit = at(first, reinterpret_cast<uintptr_t>(rw + 0x8000));
        const w::Hit* edgeHit = at(first, reinterpret_cast<uintptr_t>(rw + 0x40));
        const bool exact = first.hits.size() == 4 && edgeHit && at(first, reinterpret_cast<uintptr_t>(rw + 0x1000)) &&
                           at(first, reinterpret_cast<uintptr_t>(rw + 0x2000)) && grenadeHit && !at(first, reinterpret_cast<uintptr_t>(wc + 0x100)) &&
                           !at(first, reinterpret_cast<uintptr_t>(ro + 0x100));
        // Each place's window, what the sampling may read: its whole round inside its region, clipped at the region's start (rw's first page: never the
        // memory before it, which may be another's, the card's).
        const bool windows = grenadeHit && edgeHit && grenadeHit->lo == u32(rw + 0x8000 - w::kBefore) && grenadeHit->hi == u32(rw + 0x8000 + w::kAfter) &&
                             edgeHit->lo == u32(rw) && edgeHit->hi == u32(rw + 0x40 + w::kAfter);
        Report("w4", "the walk on this program's own memory: the four places in read-write pages found, none in a write-combined or read-only page, none of "
                     "its own (its piece, its buffer, the thread's stack); the grenade's 0.17 m from the eye by the numbers round it; each place's window "
                     "inside its region (one 64 bytes into it clipped there)",
               locked && exact && windows && !first.capped && !first.timedOut && grenadeHit && Near(grenadeHit->toEye, 0.173f, 0.002f),
               "%d places (%d regions in %.3f s), the grenade's %.3f m from the eye; windows %d; read-only made %d", static_cast<int>(first.hits.size()),
               first.regions, first.seconds, grenadeHit ? grenadeHit->toEye : -1.0f, windows, locked);
        // Before and after: the grenade moves (a flying thing: the numbers round its place change), a new one is made; the level's three stay as they
        // were.
        grenadewalk::Result before, after;
        grenadewalk::Walk(target, 0, nullptr, t0, before);
        putEye(rw + 0x8000 + 396, 0.6f);
        put(rw + 0x30000, target);
        putEye(rw + 0x30000 + 572, 2.0f);
        grenadewalk::Walk(target, reinterpret_cast<uintptr_t>(rw + 0x2000), eye, t0, after);
        const w::Choice c = w::Choose(before.hits, true, after.hits);
        const bool diff = after.hits.size() == 4 && c.same == 2 && c.candidates == 2 && c.places.size() == 2 && c.lo.size() == 2 && c.hi.size() == 2 &&
                          c.places[0] == u32(rw + 0x8000) && c.places[1] == u32(rw + 0x30000) && c.lo[0] == u32(rw + 0x8000 - w::kBefore) &&
                          c.hi[1] == u32(rw + 0x30000 + w::kAfter);
        Report("w5", "the walk before and after: the places unchanged since left out, the one skipped not taken, the moved grenade and the new one sampled "
                     "(the nearer first), each with its window",
               diff, "after %d places, left out %d, kept %d", static_cast<int>(after.hits.size()), c.same, c.candidates);
        // The walk's cap: kScanMost and 50 more places: it stops at kScanMost, says so.
        for (int k = 0; k < w::kScanMost + 50; ++k)
            put(rw + 0x10000 + static_cast<size_t>(k) * 8, target);
        grenadewalk::Result capped;
        grenadewalk::Walk(target, 0, nullptr, t0, capped);
        Report("w6", "the walk's cap: 16,434 places planted, 16,384 taken (grenade::watch::kScanMost), the cap said", capped.capped &&
                                                                                                                   capped.hits.size() == static_cast<size_t>(w::kScanMost),
               "%d taken, capped %d", static_cast<int>(capped.hits.size()), capped.capped);
        // A slow piece (here every piece: its thread's cycles over 0): the rest of its region left and none of its own places taken (the review of
        // 2026-12-02: they were kept, and the sampling read round them on the frame's thread 24 frames); each such region said.
        grenadewalk::Result slow;
        grenadewalk::Walk(target, 0, nullptr, t0, slow, 0);
        Report("w9", "a slow piece of a region (over its thread's cycles for one): none of its places taken, the rest of its region left, each said", slow.hits.empty() &&
                                                                                                                                                   slow.slow > 0 &&
                                                                                                                                                   slow.slow <= slow.regions &&
                                                                                                                                                   !slow.capped,
               "%d places taken, %d regions left part read of %d read", static_cast<int>(slow.hits.size()), slow.slow, slow.regions);
        SecureZeroMemory(rw, 0x40000);
        VirtualFree(rw, 0, MEM_RELEASE);
        VirtualFree(wc, 0, MEM_RELEASE);
        VirtualFree(ro, 0, MEM_RELEASE);
    }
    // The source: grenades.cpp's look as the rules want it.
    const std::string tree = OwnTree();
    std::string g = tree.empty() ? std::string() : ReadText((tree + "src\\grenades.cpp").c_str());
    std::string walk = tree.empty() ? std::string() : ReadText((tree + "src\\grenadewalk.h").c_str());
    if (g.empty() || walk.empty()) {
        g = ReadText("src\\grenades.cpp");
        walk = ReadText("src\\grenadewalk.h");
    }
    const auto has = [](const std::string& body, const char* code) { return !body.empty() && body.find(Squash(code)) != std::string::npos; };
    const std::string all = Squash(g), begin = Squash(BodyOf(g, "bool BeginThrow(const Plan& p) {")), frame = Squash(BodyOf(g, "void OnFrame() {"));
    const std::string look = Squash(BodyOf(g, "DWORD WINAPI LookForGrenade(LPVOID p) {")), say = Squash(BodyOf(g, "void SayLook(const LookFound& f) {"));
    const std::string step = Squash(BodyOf(g, "void StepWatch() {")), walker = Squash(walk);
    struct Check {
        const char* what;
        bool ok;
    };
    const size_t eyeAt = frame.find(Squash("g_lookEye[i] = eye[i];")), outAt = frame.find(Squash("g_lookOut = true;"));
    const size_t freeAt = look.find(Squash("scanning.Foreground();")), lockAt = look.find(Squash("std::lock_guard lock(g_watchMutex);"));
    const std::string letGo = Squash(BodyOf(g, "void LetSamplesGo(Watch& w) {"));
    // (The slow check before the piece's places are looked at: none of a slow piece's taken.)
    const size_t slowAt = walker.find(Squash("if (cycles && QueryThreadCycleTime(thread, &after) != FALSE && w::Slow(after - before, slowCycles)) {"));
    const size_t scanAt = walker.find(Squash("for (size_t i = 0; i < got / 4; ++i) {"));
    const Check checks[] = {
        {"no cap of 64", all.find(Squash("constexpr int kWatchMost = 64;")) == std::string::npos},
        {"the look from the key", has(begin, "StartLook(static_cast<uint32_t>(d.projectile()), gr.firing + gd::kProjectile, true);")},
        {"the look from the out, its eye written before the out's word", eyeAt != std::string::npos && outAt != std::string::npos && eyeAt < outAt},
        {"a throw given up ends the look", has(frame, "g_lookOff = true;")},
        {"the out's moment by the clock", has(frame, "g_watch.spawnAt = outAt;")},
        {"both walks and the choice", has(look, "grenadewalk::Walk(args.target, args.skip, nullptr, args.key, found.before);") &&
                                          has(look, "found.choice = grenade::watch::Choose(found.before.hits, args.fromKey, found.after.hits);")},
        {"its thread at the lowest priority, back before the lock", has(look, "ScanThread scanning(g_scansRunning);") && freeAt != std::string::npos &&
                                                                        lockAt != std::string::npos && freeAt < lockAt},
        {"its copy of the address wiped", has(look, "SecureZeroMemory(p, sizeof(LookArgs));")},
        {"every cap said", has(say, "reached its cap of %d places (grenade::watch::kScanMost)") && has(say, "stopped at its %.0f s (grenade::watch::kLookMostSeconds)") &&
                               has(say, "left %d regions part read") && has(say, "the sampling's cap reached")},
        {"the samples wiped word by word and freed, made on the look's thread",
         has(step, "LetSamplesGo(w);") && has(letGo, "grenade::watch::WipeAddress(w.samples.data(), w.samples.size() * sizeof(float), w.target);") &&
             has(letGo, "std::vector<float>().swap(w.samples);") && all.find(Squash("SecureZeroMemory(w.samples.data()")) == std::string::npos &&
             all.find(Squash("w.samples = {};")) == std::string::npos && has(look, "found.samples.assign(") && has(step, "w.samples = std::move(f.samples);")},
        {"the sampling only inside each place's window", has(step, "gw::ReadWindow(place, w.lo[h], w.hi[h], from, to)") &&
                                                             has(step, "Read(from, row + h * kFloats + (from - (place - gw::kBefore)) / 4, to - from);") &&
                                                             step.find(Squash("Read(w.hits[h] - gw::kBefore")) == std::string::npos},
        {"the walk: the regions' rule, the slow pieces (before their places), every stack, its buffers wiped, each place's window",
         has(walker, "if (w::Reads(info.State, info.Protect) && !aStack(reinterpret_cast<uintptr_t>(info.AllocationBase))) {") &&
             slowAt != std::string::npos && scanAt != std::string::npos && slowAt < scanAt && has(walker, "aimmemory::AddThreadStacks(stacks);") &&
             has(walker, "SecureZeroMemory(piece.data(), static_cast<SIZE_T>(pieceBytes));") && has(walker, "h.lo = static_cast<uint32_t>(lo);")},
    };
    int right = 0;
    std::string wrong;
    for (const Check& c : checks) {
        if (c.ok)
            ++right;
        else
            wrong += std::string(wrong.empty() ? "" : "; ") + c.what;
    }
    const int n = static_cast<int>(sizeof(checks) / sizeof(checks[0]));
    Report("w7", "src\\grenades.cpp's look: no cap of 64; from the key and from the out (its eye first); given up, over; the out by the clock; both walks "
                 "chosen from; its thread at the lowest priority; its copies wiped (the samples word by word, then freed); every cap said; the sampling "
                 "inside each place's window; src\\grenadewalk.h's rules (a slow piece's places never taken)",
           right == n, "%d of %d%s%s", right, n, wrong.empty() ? "" : ": missing ", wrong.c_str());
    // The wipe and the window themselves.
    {
        // A look's samples (here 24 frames x 3 places x 384 numbers): its address planted at 5 words (each place's own, a frame's), a near number and the
        // address split across two words left; after: none of the 5 left, the rest as they were, the buffer freed.
        const uint32_t address = 0x2B4C1D30u;
        std::vector<float> samples(24u * 3u * w::kFloats, 1.5f);
        const auto putWord = [&](size_t word, uint32_t v) { std::memcpy(&samples[word], &v, 4); };
        const size_t planted[5] = {w::kBefore / 4, w::kFloats + w::kBefore / 4, 2 * w::kFloats + 7, 17 * 3 * w::kFloats + 100, samples.size() - 1};
        for (size_t k : planted)
            putWord(k, address);
        putWord(300, address ^ 1u);
        uint8_t* bytes = reinterpret_cast<uint8_t*>(samples.data());
        std::memcpy(bytes + 4 * 400 + 2, &address, 4);  // (across words 400 and 401: no aligned copy, no place of a look's)
        std::vector<float> was = samples;
        const size_t wiped = w::WipeAddress(samples.data(), samples.size() * sizeof(float), address);
        size_t left = 0, changed = 0;
        for (size_t k = 0; k < samples.size(); ++k) {
            uint32_t v, before;
            std::memcpy(&v, &samples[k], 4);
            std::memcpy(&before, &was[k], 4);
            left += v == address ? 1 : 0;
            const bool plantedHere = std::find(std::begin(planted), std::end(planted), k) != std::end(planted);
            changed += !plantedHere && v != before ? 1 : 0;
        }
        std::vector<float>().swap(samples);
        // The window: a place in the middle of its region (its whole round), 64 bytes into it (clipped at its start), 0x100 before its end (clipped
        // there), none known (nothing read), one below kBefore (no wrap).
        uint32_t from = 0, to = 0;
        const bool middle = w::ReadWindow(0x20008000u, 0x20000000u, 0x20040000u, from, to) && from == 0x20007E00u && to == 0x20008400u;
        const bool start = w::ReadWindow(0x20000040u, 0x20000000u, 0x20040000u, from, to) && from == 0x20000000u && to == 0x20000440u;
        const bool end = w::ReadWindow(0x2003FF00u, 0x20000000u, 0x20040000u, from, to) && from == 0x2003FD00u && to == 0x20040000u;
        const bool none = !w::ReadWindow(0x20008000u, 0u, 0u, from, to) && !w::ReadWindow(0x20008000u, 0x30000000u, 0x30001000u, from, to);
        const bool low = w::ReadWindow(0x100u, 0u, 0x10000u, from, to) && from == 0u && to == 0x500u;
        Report("w8", "a look's samples let go: each copy of the address wiped word by word (5 of 5; a near number and one split across words left, nothing "
                     "else touched), the buffer freed; the sampling's window: the whole round inside its region, clipped at its start and its end, nothing "
                     "without one",
               wiped == 5 && left == 0 && changed == 0 && samples.capacity() == 0 && middle && start && end && none && low,
               "wiped %d, left %d, others changed %d, kept %d bytes; windows: middle %d, start %d, end %d, none %d, low %d", static_cast<int>(wiped),
               static_cast<int>(left), static_cast<int>(changed), static_cast<int>(samples.capacity() * sizeof(float)), middle, start, end, none, low);
    }
}

}  // namespace

// ---- The grenade in the hand and the instant throw (src/grenadedraw.h, grenaderows.h, m67rows.h; docs/research/grenade-hand.md) ----
namespace gdr = grenadedraw;

// A pose: a turn of angle radians about axis (made unit), at (x, y, z).
void PoseAbout(float* m, const float* axis, float angle, float x, float y, float z) {
    const float l = Len(axis);
    const float w[3] = {axis[0] / l * angle, axis[1] / l * angle, axis[2] / l * angle};
    gdr::SpinTurn(w, 1.0f, m);
    m[3] = x, m[7] = y, m[11] = z;
}
float Diff12(const float* a, const float* b) {
    float worst = 0.0f;
    for (int i = 0; i < 12; ++i)
        worst = std::max(worst, std::fabs(a[i] - b[i]));
    return worst;
}
float TurnDiff(const float* a, const float* b) {
    float worst = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            worst = std::max(worst, std::fabs(a[i * 4 + j] - b[i * 4 + j]));
    return worst;
}
float PlaceDiff(const float* m, const float* p) {
    const float d[3] = {m[3] - p[0], m[7] - p[1], m[11] - p[2]};
    return Len(d);
}
float Apart(const float* a, const float* b) {
    const float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    return Len(d);
}

// ---- p5-p8: the hand's words in grenades.txt ----
void RowsHandSettings() {
    {
        ParseReport rep;
        const Settings s = Parse(nullptr, 0, &rep);
        const bool defaults = s.show && s.first && s.instant == -1 && s.visualCopy == -1 && s.deployZero == -1 && s.walls && s.converge && s.ring &&
                              s.late == -1.0f && s.lead == -1.0f && s.leftHold == -1 && !s.gripGame;
        const bool none = !ShowOn(s) && !FirstOn(s) && !InstantOn(s) && !InstantRefused(s) && !VisualCopyOn(s, true) && !DeployZeroOn(s, true) &&
                          !ThrowHands(s, true) && !ThrowHands(s, false);
        Settings said = s;  // (steer and every word of the hand's said, grenades still 0)
        said.steer = true;
        said.instant = 1;
        said.visualCopy = 1;
        said.deployZero = 1;
        const bool offWins = !InstantOn(said) && !InstantRefused(said) && !VisualCopyOn(said, true) && !DeployZeroOn(said, true) && !ThrowHands(said, true) &&
                             !ShowOn(said) && !FirstOn(said);
        Report("p5", "no grenades.txt: the hand's words at their defaults (show 1, first 1, instant by steer, visual and deploy the record's, walls 1, converge "
                     "1, ring 1, late by the delays, lead the record's, lefthold the fitter's, grip photos), and none of them does anything with grenades 0 "
                     "(nothing drawn, no copy, nothing written, the view the game's), even with steer, instant, visual and deploy said",
               defaults && none && offWins, "defaults %d, nothing with grenades 0 %d, nor with the words said %d", defaults, none, offWins);
    }
    {
        const char text[] = "grenades 1\nsteer 1\nshow 0\nfirst 0\ninstant 0\nvisual copy\ndeploy 0\nwalls 0\nconverge 0\nring 0\nlate 0.6\nlead 0.02\n"
                            "lefthold inverted\ngrip game\n";
        ParseReport rep;
        const Settings s = Parse(text, sizeof(text) - 1, &rep);
        const bool ok = s.on && s.steer && !s.show && !s.first && s.instant == 0 && s.visualCopy == 1 && s.deployZero == 1 && !s.walls && !s.converge &&
                        !s.ring && s.late == 0.6f && s.lead == 0.02f && s.leftHold == 1 && s.gripGame;
        const char back[] = "instant 1\nvisual game\ndeploy game\nlefthold mirror\ngrip photos\nshow on\nfirst on\nwalls on\nconverge on\nring on\nlate 0.2\n"
                            "lead -0.05\n";
        ParseReport rb;
        const Settings g = Parse(back, sizeof(back) - 1, &rb);
        const bool other = g.instant == 1 && g.visualCopy == 0 && g.deployZero == 0 && g.leftHold == 0 && !g.gripGame && g.show && g.first && g.walls &&
                           g.converge && g.ring && g.late == 0.2f && g.lead == -0.05f;
        const char edges[] = "late 2\nlead 0.10\n";
        const Settings e = Parse(edges, sizeof(edges) - 1);
        Report("p6", "the hand's words read as written (each switch both ways, the two-word ones each word, late and lead at their range's ends)",
               ok && rep.read == 14 && rep.refused == 0 && other && rb.read == 12 && rb.refused == 0 && e.late == 2.0f && e.lead == 0.10f,
               "%d read, %d refused; the other words %d read, %d refused; late %.2f, lead %.3f at the ends", rep.read, rep.refused, rb.read, rb.refused, e.late,
               e.lead);
    }
    {
        const char text[] = "grenades 1\nsteer 1\nlate 0.1\nlate 3\nlead 0.2\nlead -0.1\nvisual maybe\ndeploy 1\nlefthold left\ngrip both\ninstant 2\n"
                            "show maybe\nlate\n";
        ParseReport rep;
        const Settings s = Parse(text, sizeof(text) - 1, &rep);
        Report("p7", "the hand's words refused (late and lead out of range or missing, visual, deploy, lefthold and grip not one of their words, a switch "
                     "not 0/1): each as it was, the good lines read",
               rep.refused == 11 && rep.read == 2 && s.on && s.steer && s.late == -1.0f && s.lead == -1.0f && s.visualCopy == -1 && s.deployZero == -1 &&
                   s.leftHold == -1 && !s.gripGame && s.instant == -1 && s.show,
               "%d refused, %d read; first: %s", rep.refused, rep.read, rep.why[0]);
    }
    {
        Settings s;
        s.on = true;
        s.steer = true;
        const bool byDefault = InstantOn(s) && !InstantRefused(s);
        s.instant = 0;
        const bool saidOff = !InstantOn(s) && !InstantRefused(s);
        Settings n;
        n.on = true;
        const bool steerOff = !InstantOn(n) && !InstantRefused(n);
        n.instant = 1;
        const bool refused = !InstantOn(n) && InstantRefused(n);
        Report("p8", "instant: on with steer 1 and no word, off with \"instant 0\"; with steer 0 off, and \"instant 1\" refused (said: the game's own throw "
                     "starts from its eye)",
               byDefault && saidOff && steerOff && refused, "by default %d, said off %d, steer 0 %d, refused %d", byDefault, saidOff, steerOff, refused);
        Settings v;
        v.on = true;
        v.steer = true;
        const bool forced = !ThrowHands(v, false) && ThrowHands(v, true);
        v.throwHands = true;
        const bool saidHands = ThrowHands(v, false);
        v.throwHands = false;
        v.instant = 0;
        const bool noInstant = !ThrowHands(v, true);
        Report("p8", "the hands' view through a throw: forced by its own instant copy drawn (a throw with none: as said); \"throwview hands\" as said; "
                     "the game's otherwise (its throw arm and grenade as before: never a throw with no grenade seen, never a second grenade)",
               forced && saidHands && noInstant, "forced once drawn %d, said %d, no instant %d", forced, saidHands, noInstant);
        Settings t;
        t.on = true;
        const float zeroLate = LateFor(t);
        t.zeroDelay = false;
        const float gameLate = LateFor(t);
        t.late = 0.7f;
        const float saidLate = LateFor(t);
        Settings l;
        l.on = true;
        const float frameLead = LeadFor(l, false, 0.03f), recordLead = LeadFor(l, true, 0.03f), brokenRecord = LeadFor(l, true, std::nanf(""));
        l.lead = -0.02f;
        const float saidLead = LeadFor(l, true, 0.03f);
        Report("p8", "late: 0.45 s with both delays 0, 1.10 s with the game's, the word's over both; lead: a frame (1/72 s) till recorded (a record not "
                     "finite: a frame), the record's, the word's over it",
               zeroLate == 0.45f && gameLate == 1.10f && saidLate == 0.7f && frameLead == 1.0f / 72.0f && recordLead == 0.03f && brokenRecord == 1.0f / 72.0f &&
                   saidLead == -0.02f,
               "late %.2f %.2f %.2f s; lead %.4f %.4f %.4f %.4f s", zeroLate, gameLate, saidLate, frameLead, recordLead, brokenRecord, saidLead);
        Settings w;
        w.on = true;
        w.steer = true;
        const bool recDefault = VisualCopyOn(w, true) && !VisualCopyOn(w, false) && DeployZeroOn(w, true) && !DeployZeroOn(w, false);
        w.visualCopy = 1;
        w.deployZero = 1;
        const bool saidOn = VisualCopyOn(w, false) && DeployZeroOn(w, false);
        w.visualCopy = 0;
        w.deployZero = 0;
        const bool saidGame = !VisualCopyOn(w, true) && !DeployZeroOn(w, true);
        w.visualCopy = 1;
        w.deployZero = 1;
        w.instant = 0;
        const bool notInstant = !VisualCopyOn(w, true) && !DeployZeroOn(w, true);
        Report("p8", "visual and deploy written at the key only with the instant copy: the record's default (the game's own while owed, m67rows.h), the "
                     "word's over it",
               recDefault && saidOn && saidGame && notInstant && !m67rows::kVisualCopy && !m67rows::kDeployZero,
               "the record's default %d, said copy and 0 %d, said game %d, no instant %d; m67rows.h: visual %s, deploy %s", recDefault, saidOn, saidGame,
               notInstant, m67rows::kVisualCopy ? "copy" : "game", m67rows::kDeployZero ? "0" : "game");
    }
}

// ---- q1-q3: the body in a hand ----
void RowsHold() {
    {
        const float* h = grenaderows::kHoldRel;
        float sh[12], shz1[12], shz2[12], zz1[12], zz2[12], id[12];
        gdr::SideMirror(h, sh);
        gdr::Compose(sh, grenaderows::kMirror, shz1);
        gdr::Compose(sh, grenaderows::kMirrorInverted, shz2);
        gdr::Compose(grenaderows::kMirror, grenaderows::kMirror, zz1);
        gdr::Compose(grenaderows::kMirrorInverted, grenaderows::kMirrorInverted, zz2);
        gdr::Identity(id);
        const bool rigid = gdr::IsRigid(h);
        const float d1 = gdr::Det3(shz1), d2 = gdr::Det3(shz2);
        const bool mirrors = Near(gdr::Det3(grenaderows::kMirror), -1.0f, 1e-6f) && Near(gdr::Det3(grenaderows::kMirrorInverted), -1.0f, 1e-6f) &&
                             Diff12(zz1, id) < 1e-6f && Diff12(zz2, id) < 1e-6f && grenaderows::kRingMirror == grenaderows::kMirror;
        Report("q1", "the hold (grenaderows.h kHoldRel) a turn and a place; the left's S H Z a turn too with either mirror (Z1 across the M67's own plane, "
                     "Z2 across its equator: each a mirror, twice none): no face drawn inside out",
               rigid && Near(d1, 1.0f, 1e-5f) && Near(d2, 1.0f, 1e-5f) && mirrors, "H rigid %d; det(S H Z1) %.6f, det(S H Z2) %.6f; the mirrors %d", rigid, d1,
               d2, mirrors);
        const grenaderows::Owed* owed = grenaderows::Missing();
        const bool gated = grenaderows::HoldReady() == (owed == nullptr || (grenaderows::kOwed[0].measured && grenaderows::kOwed[1].measured &&
                                                                            grenaderows::kOwed[2].measured)) &&
                           (!grenaderows::RingReady() || grenaderows::HoldReady()) && (!grenaderows::GripReady() || grenaderows::HoldReady());
        Report("q1", "the hold drawn only with the M67's mesh, the game's hold and the photos' seat measured (HoldReady), the ring on the finger only with "
                     "its own rows too (RingReady); nothing posed from a start value",
               gated, "hold %s, grip %s, ring %s; first owed: %s", grenaderows::HoldReady() ? "measured" : "OWED", grenaderows::GripReady() ? "measured" : "OWED",
               grenaderows::RingReady() ? "measured" : "OWED", owed ? owed->what : "none");
    }
    {
        const float axis[3] = {0.3f, -0.5f, 0.8f};
        float r[12], wide[12], back[12];
        PoseAbout(r, axis, 1.1f, 0.12f, -0.4f, 1.3f);
        const float scale[3] = {1.08f, 0.93f, 1.15f};  // (a palm drawn wider, a finger slimmed: the bind space scaled along its own axes)
        std::memcpy(wide, r, sizeof(wide));
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                wide[i * 4 + j] = r[i * 4 + j] * scale[j];
        const bool ok = gdr::Rigid(wide, back);
        const float off = Diff12(back, r);
        float mirrored[12], mback[12];
        std::memcpy(mirrored, wide, sizeof(mirrored));
        for (int i = 0; i < 3; ++i)
            mirrored[i * 4 + 2] = -mirrored[i * 4 + 2];
        gdr::Rigid(mirrored, mback);
        const float mdet = gdr::Det3(mback);
        float flat[12] = {0, 0, 1, 0.5f, 0, 0, 0, 0.25f, 0, 0, 0, 0.125f}, fback[12];
        const bool flatOk = gdr::Rigid(flat, fback);
        const bool flatId = fback[0] == 1.0f && fback[5] == 1.0f && fback[10] == 1.0f && fback[1] == 0.0f && fback[3] == 0.5f && fback[7] == 0.25f &&
                            fback[11] == 0.125f;
        Report("q2", "a palm drawn wider (its bind space scaled 1.08, 0.93, 1.15 along its own axes) taken without its widening (Rigid): its turn and place "
                     "back; a mirrored one stays mirrored; a flat one: the identity at its place",
               ok && off < 2e-6f && Near(mdet, -1.0f, 1e-5f) && !flatOk && flatId, "%.1e off; the mirrored one's det %.6f; flat: %s", off, mdet,
               !flatOk && flatId ? "the identity at its place" : "NOT");
    }
    {
        // The glove as handpose widens it, not along the bind space's own axes about its origin as above: across the hand about its middle (1.24 m from
        // the origin), the fingers slimmed about their own knuckles. The old left (weapon.txt leftlikeright 0: grip.txt's 1.15, the fingers at handpose's
        // own 0.88) against the same hand at the glove's own width, whose palm the hold is on (the review of int-1209: Rigid alone kept a turn and a place
        // that only fit the widening). (The old left's 0.88 passed: since 2026-12-09 handpose's own unspecified slim is all of it, the new hand.)
        handpose::Fingers old, whole;
        old.slim = leftlike::kOldSlim;
        whole.slim = 1.0f;
        float wide[handpose::kBones][12], own[handpose::kBones][12];
        handpose::Pose(old, 1.15f, wide);
        handpose::Pose(whole, 1.0f, own);
        const float axis[3] = {0.2f, 0.7f, -0.5f};
        float place[12], hold[12], middle[3];
        PoseAbout(place, axis, 0.8f, 0.3f, -1.1f, 0.6f);  // (the glove's placement in the draw's space)
        handpose::Pivot(1, middle);                       // (the hand's middle, the palm's pivot)
        PoseAbout(hold, axis, -0.4f, -middle[0], middle[1], middle[2]);  // (the M67's mesh origin at the hand's middle: S H's place there, the right's H's)
        const float origin[3] = {0.0f, 0.0f, 0.0f};
        float worst = 0.0f, oldApart = 0.0f, oldTurn = 0.0f;
        for (int side = 0; side < 2; ++side) {
            float wideBone[12], ownBone[12];
            if (side == 0) {
                std::memcpy(wideBone, wide[1], sizeof(wideBone));
                std::memcpy(ownBone, own[1], sizeof(ownBone));
            } else {
                handpose::Mirror(wide[1], wideBone);  // (the right glove's palm, bone 32: its twin's move mirrored)
                handpose::Mirror(own[1], ownBone);
            }
            const int bone = side == 0 ? 1 : 32;
            float palm[12], want[12], before[12], body[12], bodyWant[12], bodyOld[12];
            gdr::HandBone(place, bone, wideBone, palm);
            gdr::Compose(place, ownBone, want);
            gdr::Compose(place, wideBone, before);  // (as drawn before: the glove's placement times the widened palm)
            gdr::BodyInHand(side, palm, hold, grenaderows::kMirror, body);
            gdr::BodyInHand(side, want, hold, grenaderows::kMirror, bodyWant);
            gdr::BodyInHand(side, before, hold, grenaderows::kMirror, bodyOld);
            worst = std::max(worst, Diff12(body, bodyWant));
            float at[3], atWant[3];
            gdr::Transform(bodyOld, origin, at);
            gdr::Transform(bodyWant, origin, atWant);
            oldApart = std::max(oldApart, Apart(at, atWant));
            float tr = 0.0f;
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    tr += bodyOld[i * 4 + j] * bodyWant[i * 4 + j];
            oldTurn = std::max(oldTurn, std::acos(std::min(1.0f, std::max(-1.0f, 0.5f * (tr - 1.0f)))) * 57.29578f);
        }
        // Every bone of the old left taken to a turn and a place (the cuff half as wide, each finger unslimmed), and a rigid one (the left posed as the
        // right one is, either glove) given back bit for bit.
        bool allRigid = true, sameBits = true;
        for (int b = 0; b < handpose::kBones; ++b) {
            float r[12], m[12], rm[12];
            handpose::RigidBone(b, wide[b], r);
            allRigid = allRigid && gdr::IsRigid(r, 1e-4f);
            handpose::RigidBone(b, own[b], r);
            sameBits = sameBits && std::memcmp(r, own[b], sizeof(r)) == 0;
            handpose::Mirror(own[b], m);
            handpose::RigidBone(handpose::kRightOfLeft[b], m, rm);
            sameBits = sameBits && std::memcmp(rm, m, sizeof(rm)) == 0;
        }
        Report("q2", "a palm drawn wider as handpose widens the glove (the old left's 1.15 across about the hand's middle: leftlikeright 0) taken off by "
                     "HandBone (handpose::RigidBone): the body where the palm at the glove's own width puts it, either hand; every bone of that hand a turn "
                     "and a place; a rigid bone (the word on) back bit for bit (Rigid alone left it far off: the case)",
               worst < 1e-5f && allRigid && sameBits && oldApart > 0.01f,
               "%.1e off (either hand); every bone rigid %d; rigid ones back bit for bit %d; the old way (Rigid alone) %.1f mm off at the hand's middle, "
               "turned %.2f degrees",
               worst, allRigid, sameBits, oldApart * 1000.0f, oldTurn);
    }
    {
        const float axis[3] = {-0.2f, 0.9f, 0.4f};
        float right[12], left[12], mx[12], s[12], t[12];
        PoseAbout(right, axis, 0.7f, 0.25f, 1.1f, -0.35f);
        gdr::Identity(mx);
        mx[0] = -1.0f;
        gdr::Identity(s);
        s[0] = -1.0f;
        gdr::Compose(mx, right, t);
        gdr::Compose(t, s, left);  // (the left palm: the right's mirror across the room's x = 0, its bind space the right's mirrored: Mx P S, a turn)
        float hold[12];
        PoseAbout(hold, axis, -0.4f, 0.01f, -0.03f, 0.08f);  // (a hold off the identity, as the fit's will be)
        const float mesh[4][3] = {{0.0f, 0.0f, 0.0f}, {0.03f, 0.0f, 0.0f}, {0.0f, 0.05f, 0.01f}, {-0.02f, 0.01f, 0.04f}};
        float bodyRight[12], expectRight[12];
        gdr::BodyInHand(1, right, hold, grenaderows::kMirror, bodyRight);
        gdr::Compose(right, hold, expectRight);
        const float rightOff = Diff12(bodyRight, expectRight);
        float worst[2] = {}, dets[3] = {gdr::Det3(bodyRight), 0.0f, 0.0f};
        for (int z = 0; z < 2; ++z) {
            const float* mirror = z == 0 ? grenaderows::kMirror : grenaderows::kMirrorInverted;
            float bodyLeft[12];
            gdr::BodyInHand(0, left, hold, mirror, bodyLeft);
            dets[1 + z] = gdr::Det3(bodyLeft);
            for (const auto& x : mesh) {
                // B_left x = Mx B_right (Z x): each point of the left's mesh where the right's mirror puts its mirrored point.
                float zx[3], rzx[3], got[3];
                gdr::Transform(mirror, x, zx);
                gdr::Transform(bodyRight, zx, rzx);
                const float want[3] = {-rzx[0], rzx[1], rzx[2]};
                gdr::Transform(bodyLeft, x, got);
                worst[z] = std::max(worst[z], Apart(got, want));
            }
        }
        float wide[12], bodyWide[12];
        std::memcpy(wide, right, sizeof(wide));
        for (int i = 0; i < 3; ++i)
            wide[i * 4] *= 1.1f;
        gdr::BodyInHand(1, wide, hold, grenaderows::kMirror, bodyWide);
        const float wideOff = Diff12(bodyWide, bodyRight);
        Report("q3", "the body in a hand (BodyInHand): the right's B = P32 H; the left's B = P1 S H Z the right's mirror image across the room (a hand "
                     "mirrored: each point of its mesh where the right's mirror puts it), with either Z; det +1 all three; never drawn wider with the palm",
               rightOff < 2e-6f && worst[0] < 2e-6f && worst[1] < 2e-6f && Near(dets[0], 1.0f, 1e-5f) && Near(dets[1], 1.0f, 1e-5f) &&
                   Near(dets[2], 1.0f, 1e-5f) && wideOff < 2e-6f,
               "the right %.1e off; the left %.1e (Z1), %.1e (Z2) off the mirror image; det %.6f %.6f %.6f; a palm 10%% wider: %.1e off", rightOff, worst[0],
               worst[1], dets[0], dets[1], dets[2], wideOff);
    }
    {
        // The fingers closed onto it in the right hand (hands.cpp RightGlove): the left's grip (kHandLeft's joint numbers) posed at the right glove's own
        // width and slim (freehands.txt rightwidth, 1 1 by default), then flipped onto it. With the fingers whole every bone is rigid, the fit's own hand
        // (made at width 1 with the fingers whole: SkinTable of the 0.88 pose gives it back), every finger as wide as the right glove's own; posed with
        // the old 0.88 (PoseJoints with no slim before the review of int-1209, handpose's own unspecified slim then; leftlike::kOldSlim now) its fingers
        // were 88% as wide: the case. No slim: the new hand since 2026-12-09, the fingers whole, bit for bit slim 1.
        float grip[handpose::kBones][12], thin[handpose::kBones][12], skinned[handpose::kBones][12], again[handpose::kBones][12],
            stated[handpose::kBones][12];
        handpose::PoseJoints(grenaderows::kHandLeft, 1.0f, grip, 1.0f);
        handpose::PoseJoints(grenaderows::kHandLeft, 1.0f, thin, leftlike::kOldSlim);
        handpose::SkinTable(thin, skinned);
        handpose::PoseJoints(grenaderows::kHandLeft, 1.0f, again, 0.0f);
        handpose::PoseJoints(grenaderows::kHandLeft, 1.0f, stated, 0.88f);
        float flipped[handpose::kRightBones][12], own[handpose::kRightBones][12];
        handpose::LeftToRight(grip, flipped);
        handpose::Fingers whole;
        whole.slim = 1.0f;
        handpose::PoseRight(whole, 1.0f, own);
        float offRigid = 0.0f, offFit = 0.0f, thinnest = 1.0f, flippedLeast = 2.0f, ownLeast = 2.0f;
        for (int b = 0; b < handpose::kBones; ++b) {
            offRigid = std::max(offRigid, handpose::OffRigid(grip[b]));
            offFit = std::max(offFit, Diff12(grip[b], skinned[b]));
            thinnest = std::min(thinnest, gdr::Det3(thin[b]));
        }
        for (int r = 0; r < handpose::kRightBones; ++r) {
            flippedLeast = std::min(flippedLeast, gdr::Det3(flipped[r]));
            ownLeast = std::min(ownLeast, gdr::Det3(own[r]));
        }
        const bool asBefore = std::memcmp(again, grip, sizeof(grip)) == 0 && std::memcmp(stated, thin, sizeof(thin)) == 0;
        Report("q4", "the fingers closed onto it in the right hand: the left's grip posed at the right glove's own width and slim (1 1: the fingers "
                     "whole), every bone rigid, the fit's own hand (made at width 1 with the fingers whole), as wide as the right glove's own fingers "
                     "once flipped (the old 0.88 thinned them: the case); PoseJoints with no slim the new hand (whole), bit for bit slim 1",
               offRigid < 1e-4f && offFit < 1e-5f && Near(flippedLeast, ownLeast, 1e-4f) && thinnest < 0.9f && asBefore,
               "every bone %.1e off rigid; %.1e off SkinTable of the 0.88 pose; the narrowest bone flipped %.4f, the right glove's own %.4f; at 0.88 "
               "%.4f; no slim whole, 0.88 stated the old %d",
               offRigid, offFit, flippedLeast, ownLeast, thinnest, asBefore);
    }
    // q5 (the hands check of int-1209, D3): the left's M67 turned over (Z2, grenades.txt "lefthold inverted") only with a finger fit for it; the one fit
    // closes round the body as Z1 places it, so asked for without one it's Z1 and refused (grenades.cpp says so as grenades.txt is read).
    {
        const bool noFit = !grenaderows::kInvertedFitted;
        const bool z1 = !grenaderows::LeftInverted(-1) && !grenaderows::LeftInverted(0) && !grenaderows::LeftInverted(1);
        const bool refused = grenaderows::InvertedRefused(1) && !grenaderows::InvertedRefused(0) &&
                             grenaderows::InvertedRefused(-1) == grenaderows::kLeftInverted;
        // With a fit the word would be honoured: the rule itself, with kInvertedFitted taken as true.
        const auto rule = [](int want, bool fitted) { return (want < 0 ? grenaderows::kLeftInverted : want == 1) && fitted; };
        const bool honoured = rule(1, true) && !rule(0, true) && rule(-1, true) == grenaderows::kLeftInverted;
        Report("q5", "the left's M67 turned over (Z2, \"lefthold inverted\") only with a finger fit for it: none yet (the one fit closes round Z1's body, "
                     "the right's grip its mirror), so Z1 drawn and the word refused; with a fit it would be honoured",
               noFit && z1 && refused && honoured, "fitted %d; drawn Z2 for no line, mirror, inverted: %d %d %d; refused %d; honoured with a fit %d",
               grenaderows::kInvertedFitted, grenaderows::LeftInverted(-1), grenaderows::LeftInverted(0), grenaderows::LeftInverted(1), refused, honoured);
    }
}

// ---- i1-i6: the pin and ring ----
void RowsRing() {
    const float axis[3] = {0.4f, 0.2f, -0.9f};
    float body[12], r[12], pulled[12];
    PoseAbout(body, axis, 0.9f, 0.3f, 1.0f, -0.4f);
    gdr::RingIn in;
    in.body = body;
    in.pinAxis[0] = 1.0f, in.pinAxis[1] = 0.0f, in.pinAxis[2] = 0.0f;
    in.pinLength = 0.03f;
    {
        in.mode = gdr::Ring::kIn;
        const bool inOk = gdr::RingPose(in, r) && Diff12(r, body) == 0.0f;
        in.mode = gdr::Ring::kHooked;
        float none[12], half[12], over[12], under[12];
        in.slide = 0.0f;
        const bool a = gdr::RingPose(in, none);
        in.slide = 0.5f;
        const bool b = gdr::RingPose(in, half);
        in.slide = 1.0f;
        const bool c = gdr::RingPose(in, pulled);
        in.slide = 3.0f;
        const bool d = gdr::RingPose(in, over);
        in.slide = -1.0f;
        const bool e = gdr::RingPose(in, under);
        float wantHalf[3], wantAll[3];
        for (int i = 0; i < 3; ++i) {
            wantHalf[i] = body[i * 4 + 3] + body[i * 4] * 0.015f;  // (the pin's axis the mesh's x: B's first column)
            wantAll[i] = body[i * 4 + 3] + body[i * 4] * 0.03f;
        }
        const float bodyAt[3] = {body[3], body[7], body[11]};
        const bool slid = a && b && c && d && e && PlaceDiff(none, bodyAt) < 1e-6f && PlaceDiff(half, wantHalf) < 1e-6f && PlaceDiff(pulled, wantAll) < 1e-6f &&
                          Diff12(over, pulled) < 1e-7f && Diff12(under, none) < 1e-7f && TurnDiff(half, body) < 1e-6f;
        gdr::RingIn noBody = in;
        noBody.body = nullptr;
        const bool needsBody = !gdr::RingPose(noBody, r);
        noBody.mode = gdr::Ring::kIn;
        const bool needsBodyIn = !gdr::RingPose(noBody, r);
        Report("i1", "the pin and ring (the M67's bone 1): with the body while the pin's in; hooked, slid out along the pin's own axis as the body turns it "
                     "(none, half, all of its 3 cm; more than all: all, less than none: none), its turn the body's; nothing without the body",
               inOk && slid && needsBody && needsBodyIn, "in %d; slid %d (half-way %.3f mm off, all of it %.3f mm off); nothing without the body %d %d", inOk,
               slid, PlaceDiff(half, wantHalf) * 1000.0f, PlaceDiff(pulled, wantAll) * 1000.0f, needsBody, needsBodyIn);
    }
    {
        float finger[12], onIndex[12], want[12];
        PoseAbout(finger, axis, -0.6f, 0.35f, 1.05f, -0.5f);
        PoseAbout(onIndex, axis, 0.3f, 0.0f, 0.01f, -0.02f);  // (the ring on the finger off the identity, as the fit's will be)
        gdr::Compose(finger, onIndex, want);
        gdr::RingIn on = in;
        on.mode = gdr::Ring::kOnFinger;
        on.finger = finger;
        on.fingerSide = 1;
        on.onIndex = onIndex;
        on.ringMirror = grenaderows::kRingMirror;
        float at1[12], at0[12], atHalf[12];
        on.blend = 1.0f;
        const bool ok1 = gdr::RingPose(on, at1);
        on.blend = 0.0f;
        const bool ok0 = gdr::RingPose(on, at0);
        on.blend = 0.5f;
        const bool okHalf = gdr::RingPose(on, atHalf);
        const float mid[3] = {0.5f * (pulled[3] + want[3]), 0.5f * (pulled[7] + want[7]), 0.5f * (pulled[11] + want[11])};
        const bool right = ok1 && ok0 && okHalf && Diff12(at1, want) < 1e-6f && Diff12(at0, pulled) < 1e-5f && PlaceDiff(atHalf, mid) < 1e-6f &&
                           gdr::IsRigid(atHalf, 1e-4f);
        gdr::RingIn left = on;
        left.fingerSide = 0;
        left.blend = 1.0f;
        float atLeft[12];
        const bool okLeft = gdr::RingPose(left, atLeft);
        const float detLeft = gdr::Det3(atLeft);
        gdr::RingIn noMirror = left;
        noMirror.ringMirror = nullptr;
        const bool needsMirror = !gdr::RingPose(noMirror, r);
        gdr::RingIn after = on;
        after.body = nullptr;
        after.blend = 1.0f;
        const bool afterThrow = gdr::RingPose(after, r) && Diff12(r, want) < 1e-6f;
        after.blend = 0.5f;
        const bool blendNeedsBody = !gdr::RingPose(after, r);
        gdr::RingIn noFinger = on;
        noFinger.finger = nullptr;
        const bool needsFinger = !gdr::RingPose(noFinger, r);
        float slim[12];
        std::memcpy(slim, finger, sizeof(slim));
        for (int i = 0; i < 3; ++i)
            slim[i * 4 + 1] *= 0.8f;
        gdr::RingIn slimmed = on;
        slimmed.finger = slim;
        slimmed.blend = 1.0f;
        const bool slimSame = gdr::RingPose(slimmed, r) && Diff12(r, want) < 2e-6f;
        Report("i2", "the ring on the pin hand's index once out (F K; the left's F S K Zring a turn too): from the pin's last place on the body onto the "
                     "finger by its blend (0: the pin pulled out, 1: on the finger, half-way between); on the finger alone after the throw; never without "
                     "the finger, the left's mirror, or the body for a blend; a finger drawn slimmer: the same",
               right && okLeft && Near(detLeft, 1.0f, 1e-5f) && needsMirror && afterThrow && blendNeedsBody && needsFinger && slimSame,
               "the right %d (at 0 %.1e off the pin pulled out, at 1 %.1e off F K); the left's det %.6f; needs its mirror %d, the body for a blend %d, the "
               "finger %d; after the throw %d; slimmer %d",
               right, Diff12(at0, pulled), Diff12(at1, want), detLeft, needsMirror, blendNeedsBody, needsFinger, afterThrow, slimSame);
    }
    {
        // The index slimmed as handpose slims it (about its own knuckle, on the old left's 1.15 palm: leftlikeright 0), its last segment (the left's
        // bone 15, the right's 31) through HandBone: the ring where the same finger unslimmed is drawn (its middle line, the tip), either hand; the old
        // way (Rigid alone) the case. (The old left's 0.88 passed: since 2026-12-09 handpose's own unspecified slim is all of it, the new hand.)
        handpose::Fingers old, whole;
        old.slim = leftlike::kOldSlim;
        whole.slim = 1.0f;
        float slimmed[handpose::kBones][12], unslimmed[handpose::kBones][12], joints[5][4][3];
        handpose::Pose(old, 1.15f, slimmed);
        handpose::Pose(whole, 1.15f, unslimmed);  // (the fingers whole where the widened palm puts them)
        handpose::Joints(joints);
        const float* tip = joints[1][3];
        float place[12];
        PoseAbout(place, axis, -0.7f, 0.4f, 0.9f, -0.3f);
        float worst = 0.0f, oldApart = 0.0f;
        for (int side = 0; side < 2; ++side) {
            float slimBone[12], wholeBone[12], onIndex[12];
            if (side == 0) {
                std::memcpy(slimBone, slimmed[15], sizeof(slimBone));
                std::memcpy(wholeBone, unslimmed[15], sizeof(wholeBone));
            } else {
                handpose::Mirror(slimmed[15], slimBone);
                handpose::Mirror(unslimmed[15], wholeBone);
            }
            // (K: the M67's mesh origin, its ring, at the right index's tip; the left's F S K Zring puts it at the left's.)
            PoseAbout(onIndex, axis, 0.3f, -tip[0], tip[1], tip[2]);
            float finger[12], want[12], before[12];
            gdr::HandBone(place, side == 0 ? 15 : 31, slimBone, finger);
            gdr::Compose(place, wholeBone, want);
            gdr::Compose(place, slimBone, before);
            gdr::RingIn on;
            on.mode = gdr::Ring::kOnFinger;
            on.fingerSide = side;
            on.onIndex = onIndex;
            on.ringMirror = grenaderows::kRingMirror;
            on.blend = 1.0f;
            float ring[12], ringWant[12], ringOld[12];
            on.finger = finger;
            const bool a = gdr::RingPose(on, ring);
            on.finger = want;
            const bool b = gdr::RingPose(on, ringWant);
            on.finger = before;
            const bool c = gdr::RingPose(on, ringOld);
            worst = std::max(worst, a && b && c ? Diff12(ring, ringWant) : 1.0f);
            const float origin[3] = {0.0f, 0.0f, 0.0f};
            float at[3], atWant[3];
            gdr::Transform(ringOld, origin, at);
            gdr::Transform(ringWant, origin, atWant);
            oldApart = std::max(oldApart, Apart(at, atWant));
        }
        Report("i2", "the ring on an index slimmed as handpose slims it (to 0.88 about its own knuckle, on the old left's 1.15 palm: leftlikeright 0) "
                     "through HandBone: where the same finger unslimmed is drawn, either hand (Rigid alone left it far off at the tip: the case)",
               worst < 1e-5f && oldApart > 0.01f, "%.1e off (either hand); the old way (Rigid alone) %.1f mm off at the index's tip", worst,
               oldApart * 1000.0f);
    }
    {
        const bool frames = gdr::RingBlend(-2) == 0.0f && gdr::RingBlend(0) == 0.0f && Near(gdr::RingBlend(1), 1.0f / 3.0f, 1e-6f) &&
                            Near(gdr::RingBlend(2), 2.0f / 3.0f, 1e-6f) && gdr::RingBlend(3) == 1.0f && gdr::RingBlend(40) == 1.0f;
        Report("i3", "the ring onto the finger over 3 frames from the out (0, a third, two thirds, on)", frames && gdr::kRingFrames == 3,
               "%.3f %.3f %.3f %.3f", gdr::RingBlend(0), gdr::RingBlend(1), gdr::RingBlend(2), gdr::RingBlend(3));
        const bool held = !gdr::RingFalls(0.9f, false, 0.5f);
        const bool letGo = gdr::RingFalls(kTrigOff - 0.01f, false, 0.2f) && !gdr::RingFalls(kTrigOff, false, 0.2f);
        const bool gripping = gdr::RingFalls(0.9f, true, 0.2f);
        const bool late = gdr::RingFalls(0.9f, false, 1.0f) && !gdr::RingFalls(0.9f, false, 0.99f);
        const bool broken = gdr::RingFalls(std::nanf(""), false, 0.2f) && gdr::RingFalls(0.9f, false, std::nanf(""));
        Report("i4", "the ring on the finger falls when the trigger's let go (under 0.35), that hand grips something, or 1.0 s after the out; held, it "
                     "stays; a number not finite: it falls",
               held && letGo && gripping && late && broken, "held %d, let go %d, gripping %d, at 1.0 s %d, broken %d", held, letGo, gripping, late, broken);
        float loose[12];
        PoseAbout(loose, axis, 2.0f, 4.0f, 0.1f, -2.0f);
        gdr::RingIn l;
        l.mode = gdr::Ring::kLoose;
        l.loose = loose;
        const bool looseOk = gdr::RingPose(l, r) && Diff12(r, loose) == 0.0f;
        l.loose = nullptr;
        const bool looseNeeds = !gdr::RingPose(l, r);
        gdr::RingIn gone;
        gone.mode = gdr::Ring::kGone;
        gone.body = body;
        const bool goneNone = !gdr::RingPose(gone, r);
        Report("i5", "the ring loose: drawn where loose has it (its pose as given); gone (\"ring 0\", its 30 s over): nothing",
               looseOk && looseNeeds && goneNone, "loose %d, without its pose nothing %d, gone %d", looseOk, looseNeeds, goneNone);
    }
    // i6 (the hands check of int-1209, D4): the left holding, the right on the gun's pistol grip (not empty: the game's own hand there, skin::kRightOnGrip)
    // pulls the pin with its trigger, as the owner's pull by the other hand (the gun kept in it) has it; the ring isn't put on an index that isn't drawn:
    // it stays at the pin's place on the body (RingShown), hooked or out. Either hand's pull and the teeth unchanged.
    {
        Rig onGrip;
        onGrip.Take(0);
        onGrip.f.hand[1].empty = false;  // (its hand on the gun's pistol grip)
        float point[3], lever[3];
        GrenadePoint(onGrip.f.hand[0], 0, onGrip.s.offset, point, lever);
        const float at[3] = {point[0] + 0.05f, point[1], point[2]};
        onGrip.Place(1, at);
        onGrip.Step();
        onGrip.f.hand[1].trigger = 0.9f;
        const Result hooked = onGrip.Step();
        const float away[3] = {at[0] + 0.07f, at[1], at[2]};
        Event seen = Event::kNone;
        const Result out = onGrip.Move(1, away, 0.1f, &seen);
        const bool gripPulls = hooked.event == Event::kHooked && hooked.triggerTaken[1] && seen == Event::kPinPulled && out.armed;
        Rig right;
        right.Take(1);
        const Result byLeft = right.PinOut(1);
        Rig left;
        left.Take(0);
        const Result byRight = left.PinOut(0);
        Rig teeth;
        teeth.Take(0);
        teeth.f.head = true;
        teeth.f.headPose[0] = teeth.f.headPose[5] = teeth.f.headPose[10] = 1.0f;
        teeth.f.headPose[7] = 1.3f;
        const float mouth[3] = {-teeth.s.offset, 1.22f, -0.09f};
        teeth.Move(0, mouth, 0.2f);
        Event bite = Event::kNone;
        for (int i = 0; i < 18; ++i)
            if (const Result r = teeth.Step(); r.event != Event::kNone)
                bite = r.event;
        const float yank[3] = {-0.25f, 1.0f, -0.35f};
        Event yanked = Event::kNone;
        const Result bitten = teeth.Move(0, yank, 0.15f, &yanked);
        const bool pulls = gripPulls && byLeft.event == Event::kPinPulled && byLeft.armed && byRight.event == Event::kPinPulled && byRight.armed &&
                           teeth.s.teeth && bite == Event::kBitten && yanked == Event::kPinPulled && bitten.armed;
        // Drawn: hooked or out with no index of the player's own drawn on the ring hand, at the pin's place on the body (the body's own pose, bone 1 as
        // bone 0); with one drawn, as before; the other modes as they are either way.
        const float axis[3] = {0.4f, 0.2f, -0.9f};
        float body[12], ring[12], finger[12];
        PoseAbout(body, axis, 0.9f, 0.3f, 1.0f, -0.4f);
        PoseAbout(finger, axis, 0.2f, 0.35f, 1.05f, -0.38f);
        gdr::RingIn in;
        in.body = body;
        in.pinAxis[0] = 1.0f, in.pinAxis[1] = 0.0f, in.pinAxis[2] = 0.0f;
        in.pinLength = 0.03f;
        in.slide = 0.6f;
        in.onIndex = grenaderows::kRingOnIndex;
        in.ringMirror = grenaderows::kRingMirror;
        in.fingerSide = 1;
        in.blend = 1.0f;
        in.mode = gdr::RingShown(gdr::Ring::kOnFinger, false);
        const bool outKept = in.mode == gdr::Ring::kIn && gdr::RingPose(in, ring) && Diff12(ring, body) == 0.0f;
        in.mode = gdr::RingShown(gdr::Ring::kHooked, false);
        const bool hookKept = in.mode == gdr::Ring::kIn && gdr::RingPose(in, ring) && Diff12(ring, body) == 0.0f;
        in.mode = gdr::RingShown(gdr::Ring::kOnFinger, true);
        in.finger = finger;
        float onFinger[12], want[12];
        gdr::Rigid(finger, want);
        gdr::Compose(want, grenaderows::kRingOnIndex, want);
        const bool ownFinger = in.mode == gdr::Ring::kOnFinger && gdr::RingPose(in, onFinger) && Diff12(onFinger, want) < 1e-6f;
        const bool ownHook = gdr::RingShown(gdr::Ring::kHooked, true) == gdr::Ring::kHooked;
        bool others = true;
        for (const gdr::Ring m : {gdr::Ring::kIn, gdr::Ring::kLoose, gdr::Ring::kGone})
            others = others && gdr::RingShown(m, false) == m && gdr::RingShown(m, true) == m;
        Report("i6", "the right on the gun's pistol grip (the game's own hand there) pulls the left's pin with its trigger as before, and either hand's pull "
                     "and the teeth as before; the ring then kept at the pin's place on the body, hooked or out, never on an index not drawn (D4); with "
                     "the hand's own glove drawn, on its index as before",
               pulls && outKept && hookKept && ownFinger && ownHook && others,
               "the hand on the grip: %s then %s, armed %d; the left's pull %s, the right's %s; the teeth %s then %s; drawn with no index: out %s, "
               "hooked %s; with its own: on the finger %d, hooked %d; in, loose, gone as they are %d",
               Ev(hooked.event), Ev(seen), out.armed, Ev(byLeft.event), Ev(byRight.event), Ev(bite), Ev(yanked), outKept ? "at the pin's place" : "NOT",
               hookKept ? "at the pin's place" : "NOT", ownFinger, ownHook, others);
    }
}

// ---- k1, k2: the palettes, once a frame, eye and pass ----
void RowsPalettes() {
    {
        const float axis[3] = {0.5f, 0.5f, 0.1f};
        float body[12], ring[12];
        PoseAbout(body, axis, 0.5f, 0.1f, 0.2f, 0.3f);
        PoseAbout(ring, axis, 0.6f, 0.11f, 0.21f, 0.31f);
        static float out[2][gdr::kBones * 12];
        int part[2] = {-1, -1};
        const auto junk = [&] {
            for (auto& o : out)
                for (float& f : o)
                    f = 7.0f;
        };
        junk();
        const int nIn = gdr::Palettes(true, body, ring, out, part);
        bool restZero = true;
        for (int k = 24; k < gdr::kBones * 12; ++k)
            restZero = restZero && out[0][k] == 0.0f;
        const bool inOk = nIn == 1 && part[0] == 0 && std::memcmp(out[0], body, 48) == 0 && std::memcmp(out[0] + 12, ring, 48) == 0 && restZero;
        const bool inNoRing = gdr::Palettes(true, body, nullptr, out, part) == 1 && std::memcmp(out[0] + 12, body, 48) == 0;
        junk();
        const int nOut = gdr::Palettes(false, body, ring, out, part);
        bool zero0 = true, zero1 = true;
        for (int k = 12; k < gdr::kBones * 12; ++k)
            zero0 = zero0 && out[0][k] == 0.0f;
        for (int k = 0; k < gdr::kBones * 12; ++k)
            if (k < 12 || k >= 24)
                zero1 = zero1 && out[1][k] == 0.0f;
        const bool outOk = nOut == 2 && part[0] == 0 && part[1] == 1 && std::memcmp(out[0], body, 48) == 0 && std::memcmp(out[1] + 12, ring, 48) == 0 &&
                           zero0 && zero1;
        const bool ringOnly = gdr::Palettes(false, nullptr, ring, out, part) == 1 && part[0] == 1 && std::memcmp(out[0] + 12, ring, 48) == 0;
        const bool none = gdr::Palettes(false, nullptr, nullptr, out, part) == 0 && gdr::Palettes(true, nullptr, ring, out, part) == 0;
        Report("k1", "the palettes: the pin in, one draw [B, R1, 0 ...] (R1 the body's without a ring); the pin out, two: [B, 0 ...] and [0, R1, 0 ...] "
                     "(each its own near cut); the ring alone after the throw; nothing without either",
               inOk && inNoRing && outOk && ringOnly && none, "pin in %d (no ring %d), pin out %d, the ring alone %d, nothing %d", inOk, inNoRing, outOk, ringOnly,
               none);
    }
    {
        gdr::FirstWins w;
        const bool first = w.Claim(10, 0, 77, 5);
        const bool again = !w.Claim(10, 0, 77, 5);
        const bool otherEye = w.Claim(10, 1, 77, 5);
        const bool otherPass = w.Claim(10, 0, 78, 5);
        const bool otherView = w.Claim(10, 0, 77, 6);
        const bool nextFrame = w.Claim(11, 0, 77, 5);
        const bool claimed = w.Claimed(10, 0, 77, 5) && !w.Claimed(12, 0, 77, 5);
        const bool zero = w.Claim(20, 0, 0) && !w.Claim(20, 0, 0) && w.Claimed(20, 0, 0) && !w.Claim(20, 0, 1);
        Report("k2", "ours once in each frame, eye, pass and view (FirstWins: hosted after the arms, or the game's own M67 redrawn at our bones, whichever "
                     "comes first): the first claim wins, the same again doesn't; another eye, pass, view or frame its own; a pass of 0 the same as 1 both ways",
               first && again && otherEye && otherPass && otherView && nextFrame && claimed && zero, "%d %d %d %d %d %d %d %d", first, again, otherEye,
               otherPass, otherView, nextFrame, claimed, zero);
    }
}

// ---- a1-a5: the copy ----
void RowsCopy() {
    const float axis[3] = {0.1f, 0.7f, -0.3f};
    {
        float body[12];
        PoseAbout(body, axis, 0.8f, 1.5f, 1.2f, -3.0f);
        const float centre[3] = {0.002f, -0.01f, 0.004f}, v0[3] = {1.0f, 3.5f, -9.0f}, spin[3] = {0.0f, 30.0f, 0.0f};
        gdr::Copy c;
        const bool ok = gdr::StartCopy(c, body, centre, 0.032f, v0, spin, -9.81f, 0.8f);
        float mid[3];
        gdr::Transform(body, centre, mid);
        bool turn = true;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                turn = turn && c.flight.rotation[i * 3 + j] == body[i * 4 + j];
        const float spinNow = Len(c.flight.spin);
        Report("a1", "the copy started from the body as drawn in the hand: its middle at the body's, its turn the body's, the launch's speed, the hand's "
                     "spin capped at 20 rad/s (30 asked, its axis kept), its clock at 0, the launch's reach",
               ok && c.on && Near3(c.flight.point, mid, 1e-6f) && turn && Near3(c.flight.velocity, v0, 0.0f) && Near(spinNow, gdr::kSpinMost, 1e-4f) &&
                   c.flight.spin[0] == 0.0f && c.flight.spin[2] == 0.0f && c.flight.since == 0.0f && !c.flight.resting && c.flight.reach == 0.8f &&
                   c.flight.gravity == -9.81f,
               "started %d; its middle %.4f mm off; its spin %.2f rad/s", ok, Apart(c.flight.point, mid) * 1000.0f, spinNow);
    }
    {
        float body[12];
        gdr::Identity(body);
        body[3] = 0.3f, body[7] = 1.1f, body[11] = -0.4f;
        const float centre[3] = {0.01f, -0.02f, 0.005f}, v0[3] = {1.0f, 4.0f, -10.0f}, spin[3] = {0.0f, 20.0f, 0.0f};
        gdr::Copy c;
        gdr::StartCopy(c, body, centre, 0.032f, v0, spin, -9.81f, 0.8f);
        // Step by step (1 ms, doubles): the game's gravity alone, so the steps' sum is the curve itself.
        double p[3] = {0.3 + 0.01, 1.1 - 0.02, -0.4 + 0.005}, v[3] = {1.0, 4.0, -10.0};
        const double dt = 0.001;
        for (int k = 0; k < 500; ++k)
            for (int i = 0; i < 3; ++i) {
                const double g = i == 1 ? -9.81 : 0.0;
                p[i] += v[i] * dt + 0.5 * g * dt * dt;
                v[i] += g * dt;
            }
        float at[3], speed[3];
        gdr::CopyAt(c, 0.5f, nullptr, at, speed);
        float worst = 0.0f, worstV = 0.0f;
        for (int i = 0; i < 3; ++i) {
            worst = std::max(worst, std::fabs(at[i] - static_cast<float>(p[i])));
            worstV = std::max(worstV, std::fabs(speed[i] - static_cast<float>(v[i])));
        }
        float pose[12], mid[3], p2[3];
        gdr::CopyAt(c, 0.05f, pose, p2, nullptr);
        gdr::Transform(pose, centre, mid);
        const float cs = std::cos(1.0f), sn = std::sin(1.0f);
        const float ry[12] = {cs, 0.0f, sn, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -sn, 0.0f, cs, 0.0f};
        const float turnOff = TurnDiff(pose, ry);
        Report("a2", "its flight (CopyAt) against a step-by-step one at 1 ms (0.5 s, the game's gravity): within 0.1 mm and 1 mm/s; its turn at its spin "
                     "(20 rad/s about y for 0.05 s: a radian), its middle on its path",
               worst < 1e-4f && worstV < 1e-3f && turnOff < 1e-5f && Near3(mid, p2, 1e-6f), "%.4f mm, %.4f mm/s off; its turn %.1e off; its middle %.1e m off",
               worst * 1000.0f, worstV * 1000.0f, turnOff, Apart(mid, p2));
    }
    {
        float body[12];
        gdr::Identity(body);
        body[7] = 1.0f;
        const float zero[3] = {}, v0[3] = {2.0f, 0.0f, 0.0f}, w0[3] = {0.0f, 0.0f, 10.0f};
        gdr::Copy c;
        gdr::StartCopy(c, body, zero, 0.032f, v0, w0, -9.81f, 0.8f);
        const float t = 0.4f;
        float p[3], v[3];
        gdr::CopyAt(c, t, nullptr, p, v);
        const float h[3] = {p[0], 0.2f, p[2]}, n[3] = {0.0f, 2.0f, 0.0f};  // (its normal not unit: made so)
        const bool b = gdr::Bounce(c, t, h, n, 0.3f, 0.5f);
        const float want[3] = {0.3f * v[0], -0.3f * v[1], 0.3f * v[2]}, at[3] = {h[0], 0.2f + 0.032f, h[2]};
        float atNow[3], later[3];
        gdr::CopyAt(c, t, nullptr, atNow, nullptr);
        gdr::CopyAt(c, t + 0.1f, nullptr, later, nullptr);
        const float wantLater[3] = {at[0] + want[0] * 0.1f, at[1] + want[1] * 0.1f - 0.5f * 9.81f * 0.01f, at[2] + want[2] * 0.1f};
        const bool bounced = b && Near3(c.flight.velocity, want, 1e-5f) && Near3(atNow, at, 1e-6f) && Near3(later, wantLater, 1e-5f) && c.flight.since == t &&
                             c.flight.bounces == 1 && !c.flight.resting && Near(c.flight.spin[2], 3.0f, 1e-5f);
        gdr::Copy s;
        const float slow[3] = {0.3f, -1.0f, 0.0f};
        gdr::StartCopy(s, body, zero, 0.032f, slow, w0, -9.81f, 0.8f);
        const float floor[3] = {0.0f, 0.968f, 0.0f}, up[3] = {0.0f, 1.0f, 0.0f};
        const bool sb = gdr::Bounce(s, 0.0f, floor, up, 0.3f, 0.5f);
        float rest[3], restV[3];
        gdr::CopyAt(s, 2.0f, nullptr, rest, restV);
        const float restAt[3] = {0.0f, 1.0f, 0.0f}, none[3] = {};
        const bool rests = sb && s.flight.resting && Near3(rest, restAt, 1e-6f) && Near3(restV, none, 0.0f) && Len(s.flight.spin) == 0.0f;
        gdr::Copy u;
        const float rising[3] = {0.0f, 3.0f, 0.0f};
        gdr::StartCopy(u, body, zero, 0.032f, rising, w0, -9.81f, 0.8f);
        const float nan3[3] = {std::nanf(""), 1.0f, 0.0f}, nought[3] = {};
        const bool away = !gdr::Bounce(u, 0.0f, floor, up, 0.3f, 0.5f) && !gdr::Bounce(c, t + 0.1f, h, nan3, 0.3f, 0.5f) &&
                          !gdr::Bounce(c, t + 0.1f, h, nought, 0.3f, 0.5f) && u.flight.bounces == 0 && c.flight.bounces == 1;
        Report("a3", "a path's hit: started again its radius off the surface at the hit's time, bounced at the game's 0.3 (v' = k (v - 2 (v.n) n)), its "
                     "spin cut as much; slower than the game's 0.5 m/s: at rest where it met; moving away from it, a normal not finite or of no length: "
                     "no bounce",
               bounced && rests && away, "bounced %d (its speed %.3f %.3f %.3f m/s), at rest %d, none moving away %d", bounced, c.flight.velocity[0],
               c.flight.velocity[1], c.flight.velocity[2], rests, away);
    }
    {
        float body[12], wide[12];
        gdr::Identity(body);
        gdr::Identity(wide);
        wide[0] = 2.0f;
        const float zero[3] = {}, v0[3] = {1.0f, 2.0f, 3.0f}, nanV[3] = {1.0f, std::nanf(""), 3.0f};
        gdr::Copy c;
        const bool nanSpeed = !gdr::StartCopy(c, body, zero, 0.032f, nanV, zero, -9.81f, 0.8f) && !c.on;
        const bool notRigid = !gdr::StartCopy(c, wide, zero, 0.032f, v0, zero, -9.81f, 0.8f) && !c.on;
        const bool noRadius = !gdr::StartCopy(c, body, zero, 0.0f, v0, zero, -9.81f, 0.8f);
        const bool nanGravity = !gdr::StartCopy(c, body, zero, 0.032f, v0, zero, std::nanf(""), 0.8f);
        const bool noBody = !gdr::StartCopy(c, nullptr, zero, 0.032f, v0, zero, -9.81f, 0.8f);
        const bool nanSpin = !gdr::StartCopy(c, body, zero, 0.032f, v0, nanV, -9.81f, 0.8f);
        const bool badReach = gdr::StartCopy(c, body, zero, 0.032f, v0, zero, -9.81f, std::nanf("")) && c.flight.reach == 0.0f;
        Report("a4", "numbers not finite, a body drawn wider than a turn and a place, no radius or no body: no copy (the throw as before); a reach not "
                     "finite: none (its start pulled in to the eye)",
               nanSpeed && notRigid && noRadius && nanGravity && noBody && nanSpin && badReach, "%d %d %d %d %d %d %d", nanSpeed, notRigid, noRadius, nanGravity,
               noBody, nanSpin, badReach);
    }
    {
        const float pc[3] = {1.0f, 2.0f, 3.0f}, gap[3] = {0.3f, 0.0f, 0.0f}, end[3] = {1.3f, 2.0f, 3.0f};
        float at0[3], atEnd[3], atPast[3], before[3];
        gdr::Converge(pc, gap, 0.0f, 0.0f, 0.33f, at0);
        gdr::Converge(pc, gap, 0.33f, 0.0f, 0.33f, atEnd);
        gdr::Converge(pc, gap, 0.5f, 0.0f, 0.33f, atPast);
        gdr::Converge(pc, gap, 0.33f - 0.001f, 0.0f, 0.33f, before);
        const float slope = (atEnd[0] - before[0]) / 0.001f;  // (the gap's own speed at the out: none)
        const float startSlope = (gdr::Smooth(0.001f) - gdr::Smooth(0.0f)) / 0.001f;
        const float pull = gdr::ConvergeAccelMost(gap, 0.0f, 0.33f);
        Report("a5", "the converge (a start not honoured): the copy's own place at the let-go, the game's at the out expected and after (s(u) = 3u^2 - "
                     "2u^3: no jump in place or speed at either end), its pull at most 6 |gap| / span^2 (0.3 m over 0.33 s: 16.5 m/s/s)",
               Near3(at0, pc, 0.0f) && Near3(atEnd, end, 1e-6f) && Near3(atPast, end, 1e-6f) && std::fabs(slope) < 0.02f && std::fabs(startSlope) < 0.01f &&
                   Near(pull, 16.53f, 0.01f) && gdr::Smooth(0.5f) == 0.5f && gdr::Smooth(-1.0f) == 0.0f && gdr::Smooth(2.0f) == 1.0f &&
                   gdr::ConvergeAccelMost(gap, 1.0f, 1.0f) > 1e20f,
               "at the out %.1e m off, the gap's speed there %.4f m/s; its pull at most %.2f m/s/s", std::fabs(atEnd[0] - end[0]), slope, pull);
    }
}

// ---- o1-o8: the write ahead, the hiding ----
void RowsWriteAhead() {
    Settings s;
    s.on = true;
    s.steer = true;
    const float eye[3] = {0.0f, 1.6f, 0.0f};
    const float yaw = 0.0f, pitch = 0.0f;  // (the aim along the world's +z: the shot frame's x left, y up, z ahead)
    float body[12];
    gdr::Identity(body);
    body[3] = 0.1f, body[7] = 1.4f, body[11] = 0.5f;
    const float zero[3] = {}, v0[3] = {0.0f, 3.0f, 10.0f};
    gdr::Copy c;
    gdr::StartCopy(c, body, zero, 0.032f, v0, zero, -9.81f, 0.8f);
    const float t = 0.1f, lead = 1.0f / 72.0f;
    float p[3], v[3];
    gdr::CopyAt(c, t + lead, nullptr, p, v);
    const float d[3] = {p[0] - eye[0], p[1] - eye[1], p[2] - eye[2]};
    const float m = Len(d);
    const float dir[3] = {d[0] / m, d[1] / m, d[2] / m};
    const auto fromEye = [&](const gdr::Ahead& a) { return Apart(a.startWorld, eye); };
    {
        gdr::EyeLine line;
        line.have = true;
        line.hit = false;
        line.metres = m + 0.5f;
        std::memcpy(line.dir, dir, sizeof(dir));
        const gdr::Ahead a = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, line, true);
        Basis b;
        ShotBasis(yaw, pitch, b);
        float back[3], speedBack[3];
        FromShot(b, a.start, back);
        FromShot(b, a.speed, speedBack);
        const float startWorld[3] = {eye[0] + back[0], eye[1] + back[1], eye[2] + back[2]};
        Report("o1", "the write (WriteAhead) with the eye's line proven clear past the copy: the game's start and speed the copy's own a lead (1/72 s) "
                     "ahead, within 1 mm, not pulled in, the guard 10 m",
               a.ok && a.proven && !a.pulledIn && Near3(a.startWorld, p, 1e-3f) && Near3(startWorld, p, 1e-3f) && Near3(a.speedWorld, v, 1e-5f) &&
                   Near3(speedBack, v, 1e-4f) && a.guard == gdr::kGuardProven && Near(a.metres, m, 1e-5f),
               "the copy %.3f m from the eye; the start %.4f mm off it; proven %d, the guard %.0f m", m, Apart(a.startWorld, p) * 1000.0f, a.proven, a.guard);
    }
    {
        const gdr::Ahead a = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, gdr::EyeLine{}, true);
        gdr::EyeLine line;
        line.have = true;
        line.metres = m + 0.5f;
        std::memcpy(line.dir, dir, sizeof(dir));
        const gdr::Ahead off = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, line, false);
        float along[3];
        for (int i = 0; i < 3; ++i)
            along[i] = eye[i] + dir[i] * 0.8f;
        Report("o2", "no line answered (or \"walls 0\" whatever it says): unproven, the start pulled in along the line from the eye to the launch's reach "
                     "(0.8 m), the guard grenades.txt's 5 m; the speed the copy's",
               a.ok && !a.proven && a.pulledIn && Near(fromEye(a), 0.8f, 1e-5f) && Near3(a.startWorld, along, 1e-5f) && a.guard == s.guard &&
                   Near3(a.speedWorld, v, 1e-5f) && off.ok && !off.proven && Near3(off.startWorld, a.startWorld, 0.0f),
               "%.4f m from the eye (the copy %.3f m); walls 0 the same %d", fromEye(a), m, Near3(off.startWorld, a.startWorld, 0.0f));
    }
    {
        gdr::EyeLine wall;
        wall.have = true;
        wall.hit = true;
        wall.metres = 1.2f;
        std::memcpy(wall.dir, dir, sizeof(dir));
        const gdr::Ahead a = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, wall, true);
        Report("o3", "a wall on the line at 1.2 m (the copy past it): the start never past it, pulled in to 1.1 m (kClearMore inside), unproven",
               a.ok && !a.proven && a.pulledIn && Near(fromEye(a), 1.2f - gdr::kClearMore, 1e-5f) && a.guard == s.guard, "%.4f m from the eye", fromEye(a));
        gdr::EyeLine shortLine = wall;
        shortLine.hit = false;
        shortLine.metres = m - 0.2f;
        const gdr::Ahead b = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, shortLine, true);
        gdr::EyeLine past = wall;
        past.metres = m + 0.3f;
        const gdr::Ahead e = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, past, true);
        Report("o4", "a clear line that ends 0.2 m before the copy: pulled in to its end less 0.1 m; a wall 0.3 m past the copy: the start at the copy "
                     "(proven clear to it), unproven (the guard 5 m)",
               b.ok && !b.proven && b.pulledIn && Near(fromEye(b), m - 0.3f, 1e-5f) && e.ok && !e.proven && !e.pulledIn && Near3(e.startWorld, p, 1e-5f) &&
                   e.guard == s.guard,
               "%.4f m (the copy %.4f m); the wall past it: %.4f m", fromEye(b), m, fromEye(e));
    }
    {
        const auto turned = [&](float degrees, float* out) {
            const float a = degrees * 3.14159265f / 180.0f;
            out[0] = dir[0] * std::cos(a) + dir[2] * std::sin(a);
            out[1] = dir[1];
            out[2] = -dir[0] * std::sin(a) + dir[2] * std::cos(a);
        };
        gdr::EyeLine other;
        other.have = true;
        other.hit = false;
        other.metres = m + 2.0f;
        turned(10.0f, other.dir);
        const gdr::Ahead a = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, other, true);
        other.hit = true;
        other.metres = 0.5f;
        const gdr::Ahead b = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, other, true);
        gdr::EyeLine nearby;
        nearby.have = true;
        nearby.metres = m + 2.0f;
        turned(2.0f, nearby.dir);
        const gdr::Ahead n = gdr::WriteAhead(s, c, t, lead, eye, yaw, pitch, nearby, true);
        Report("o5", "a line answered along another way (10 degrees off the copy's): nothing proven, the launch's reach (0.8 m); a hit it found at 0.5 m: "
                     "never past it (0.4 m); 2 degrees off (within 3): proven",
               a.ok && !a.proven && Near(fromEye(a), 0.8f, 1e-5f) && b.ok && !b.proven && Near(fromEye(b), 0.4f, 1e-5f) && n.ok && n.proven && !n.pulledIn,
               "10 degrees: %.4f m, proven %d; its hit at 0.5 m: %.4f m; 2 degrees: proven %d", fromEye(a), a.proven, fromEye(b), n.proven);
    }
    {
        float farBody[12];
        gdr::Identity(farBody);
        farBody[11] = 7.0f;
        farBody[7] = 1.6f;
        const float slow[3] = {0.0f, 0.0f, 1.0f};
        gdr::Copy f;
        gdr::StartCopy(f, farBody, zero, 0.032f, slow, zero, -9.81f, 0.8f);
        float fp[3];
        gdr::CopyAt(f, lead, nullptr, fp, nullptr);
        const float fd[3] = {fp[0] - eye[0], fp[1] - eye[1], fp[2] - eye[2]};
        const float fm = Len(fd);
        gdr::EyeLine clear;
        clear.have = true;
        clear.metres = fm + 1.0f;
        for (int i = 0; i < 3; ++i)
            clear.dir[i] = fd[i] / fm;
        const gdr::Ahead proven = gdr::WriteAhead(s, f, 0.0f, lead, eye, yaw, pitch, clear, true);
        const gdr::Ahead unproven = gdr::WriteAhead(s, f, 0.0f, lead, eye, yaw, pitch, gdr::EyeLine{}, true);
        Settings wide = s;
        wide.guard = 12.0f;
        const gdr::Ahead more = gdr::WriteAhead(wide, f, 0.0f, lead, eye, yaw, pitch, clear, true);
        const gdr::Ahead bad = gdr::WriteAhead(s, f, std::nanf(""), lead, eye, yaw, pitch, clear, true);
        gdr::Copy none;
        const gdr::Ahead noCopy = gdr::WriteAhead(s, none, 0.0f, lead, eye, yaw, pitch, clear, true);
        Report("o6", "the guard: a copy 7 m out written proven clear (10 m), not unproven (grenades.txt's 5 m: the last written stays); grenades.txt's 12 m "
                     "over the 10; a time not finite or no copy: nothing written",
               proven.ok && proven.proven && proven.guard == gdr::kGuardProven && !unproven.ok && std::strcmp(unproven.why, "past the guard") == 0 && more.ok &&
                   more.guard == 12.0f && !bad.ok && !noCopy.ok,
               "%.2f m out: proven %d (the guard %.0f m), unproven %d (%s), the guard 12 m %d", fm, proven.ok, proven.guard, unproven.ok, unproven.why, more.ok);
    }
}
void RowsHide() {
    gdr::HideIn base;
    base.copy = true;
    base.frame = 100;
    base.keySent = true;
    base.sinceKey = 0.2f;
    base.late = 0.45f;
    {
        gdr::HideIn none = base;
        none.copy = false;
        const bool noCopy = gdr::HideNow(none) == gdr::Hide::kNoCopy;
        const bool shown = gdr::HideNow(base) == gdr::Hide::kShown;
        gdr::HideIn drawn = base;
        drawn.gameDrawn = true;
        drawn.gameDrawnFrame = 100;
        drawn.worldFirst = true;
        const bool sameFrame = gdr::HideNow(drawn) == gdr::Hide::kHandedOver;
        drawn.worldFirst = false;
        const bool notYet = gdr::HideNow(drawn) == gdr::Hide::kShown;
        drawn.frame = 101;
        const bool next = gdr::HideNow(drawn) == gdr::Hide::kHandedOver;
        Report("o7", "the copy hidden at the game's grenade's first frame drawn near it (handed over): that same frame when the world's draws come first, "
                     "else the next (never a frame with neither); shown before",
               noCopy && shown && sameFrame && notYet && next, "no copy %d, shown %d, the same frame %d, else not yet %d, the next %d", noCopy, shown, sameFrame,
               notYet, next);
        gdr::HideIn count = base;
        count.countDropped = true;
        count.countFrame = 100;
        const bool countSame = gdr::HideNow(count) == gdr::Hide::kShown;
        count.frame = 101;
        const bool countNext = gdr::HideNow(count) == gdr::Hide::kOutByCount;
        gdr::HideIn late = base;
        late.sinceKey = 0.44f;
        const bool before = gdr::HideNow(late) == gdr::Hide::kShown;
        late.sinceKey = 0.45f;
        const bool atLate = gdr::HideNow(late) == gdr::Hide::kLate;
        late.countDropped = true;
        late.countFrame = 100;
        const bool outNotLate = gdr::HideNow(late) == gdr::Hide::kShown;
        Report("o7", "no fingerprint: hidden at the game's count down a frame on; no grenade out by the late cut-off (0.45 s with both delays 0): hidden, "
                     "nothing misleading left flying (out by then: not late)",
               countSame && countNext && before && atLate && outNotLate, "%d %d %d %d %d", countSame, countNext, before, atLate, outNotLate);
        gdr::HideIn stale = drawn;
        stale.stale = true;
        const bool staleFirst = gdr::HideNow(stale) == gdr::Hide::kStale;
        gdr::HideIn blocked = base;
        blocked.blocked = true;
        const bool blockedNow = gdr::HideNow(blocked) == gdr::Hide::kBlocked;
        const bool ends = gdr::HideEnds(gdr::Hide::kHandedOver) && gdr::HideEnds(gdr::Hide::kOutByCount) && gdr::HideEnds(gdr::Hide::kLate) &&
                          gdr::HideEnds(gdr::Hide::kStale) && gdr::HideEnds(gdr::Hide::kNoCopy) && !gdr::HideEnds(gdr::Hide::kBlocked) &&
                          !gdr::HideEnds(gdr::Hide::kShown);
        Report("o7", "a death, a load or the hands stale: hidden at once (before every other reason); its line from the eye blocked: hidden this frame only "
                     "(never seen through a wall); every other reason for good",
               staleFirst && blockedNow && ends, "stale %d, blocked %d, for good %d", staleFirst, blockedNow, ends);
    }
    {
        const float copy[3] = {1.0f, 1.0f, 1.0f}, nearBy[3] = {2.5f, 1.0f, 1.0f}, farBy[3] = {2.51f, 1.0f, 1.0f}, broken[3] = {std::nanf(""), 1.0f, 1.0f};
        const bool nearOk = gdr::NearCopy(nearBy, copy), farOk = !gdr::NearCopy(farBy, copy), brokenOk = !gdr::NearCopy(broken, copy) && !gdr::NearCopy(copy, broken);
        Report("o8", "the game's grenade drawn within 1.5 m of the copy is its own (handed over); 1.51 m, or a place not finite: not", nearOk && farOk && brokenOk,
               "1.5 m %d, 1.51 m %d, not finite %d", nearOk, farOk, brokenOk);
    }
}

// ---- o9: the path's sweeps tile the copy's flight whatever the frame's time (grenadedraw.h PathStretches, as src\grenades.cpp's AskSweeps asks) ----
// Frames of dt from the let-go (the first ask at the Present after it: its clock a frame on), each frame's pieces asked from where the last left off; a
// bounce sets that back to its hit's time. What's checked: every piece starts where the one before ended (the first at the hand, 0; after a bounce at its
// hit), the frame's last reaches kSweepAhead past the clock, none is longer than kSweepPiece where the free asks allow, nothing is swept twice.
struct SweepRun {
    bool tiled = true;     // each piece from where the last ended, the frame's last at its clock + kSweepAhead
    float longest = 0.0f;  // s: the longest piece
    int asks = 0, firstFrame = 0, mostInFrame = 0;
    float sweptTo = 0.0f, clock = 0.0f;
};
SweepRun RunSweeps(const float* dts, int frames, int most, int bounceFrame = -1, float bounceBack = 0.0f) {
    SweepRun r;
    for (int f = 0; f < frames; ++f) {
        r.clock += dts[f];
        if (f == bounceFrame)
            r.sweptTo = r.clock - bounceBack;  // (a hit answered late: the copy bounced back there, its new path swept from it)
        float at[gdr::kSweepPieces + 1];
        const int n = gdr::PathStretches(r.sweptTo, r.clock, most, at);
        if (f == 0)
            r.firstFrame = n;
        r.mostInFrame = std::max(r.mostInFrame, n);
        r.asks += n;
        if (n > 0) {
            r.tiled = r.tiled && at[0] == r.sweptTo && at[n] == r.clock + gdr::kSweepAhead;
            for (int k = 0; k < n; ++k) {
                r.tiled = r.tiled && at[k + 1] > at[k];
                r.longest = std::max(r.longest, at[k + 1] - at[k]);
            }
            r.sweptTo = at[n];
        } else {
            r.tiled = r.tiled && !(r.clock + gdr::kSweepAhead > r.sweptTo);  // (nothing asked only with nothing new to ask)
        }
    }
    return r;
}
void RowsPathSweeps() {
    constexpr int kFrames = 40;
    float at72[kFrames], at60[kFrames], hitch[kFrames];
    for (int f = 0; f < kFrames; ++f) {
        at72[f] = 1.0f / 72.0f;
        at60[f] = 1.0f / 60.0f;
        hitch[f] = f == 12 ? 0.1f : 1.0f / 60.0f;  // (a 100 ms hitch: OnFrame's longest frame)
    }
    const float piece = gdr::kSweepPiece + 1e-6f;
    {
        const SweepRun a = RunSweeps(at72, kFrames, 6);
        Report("o9", "the path swept at 72 Hz from the hand: its first frame from 0 (the stretch from the hand to a couple of frames ahead, in two), then "
                     "one sweep a frame, every stretch from where the last ended (no gap, nothing twice), a couple of frames past the clock",
               a.tiled && a.firstFrame == 2 && a.mostInFrame == 2 && a.asks == kFrames + 1 && a.longest <= piece, "tiled %d, %d asks over %d frames (the "
               "first frame %d), the longest %.1f ms", a.tiled, a.asks, kFrames, a.firstFrame, a.longest * 1000.0f);
    }
    {
        const SweepRun b = RunSweeps(at60, kFrames, 6);
        // (The old fixed stretch, [clock + 2/72, clock + 3/72] each frame and [clock, clock + 2/72] once: at 60 Hz each frame's 1/60 s of flight had only
        // 1/72 s asked, 2.8 ms of it (4-5 cm at 15 m/s) never swept, and the first frame's 1/60 s from the hand never.)
        const float oldGap = (kFrames - 1) * (1.0f / 60.0f - 1.0f / 72.0f) + 1.0f / 60.0f;
        Report("o9", "at 60 Hz (the floor): every frame's whole flight swept, no gap (the old fixed 1/72 s a frame left 2.8 ms of each frame and the "
                     "first frame from the hand unswept)",
               b.tiled && b.longest <= piece && b.asks >= kFrames, "tiled %d, %d asks, the longest %.1f ms; the old way's unswept %.0f ms over these %d frames",
               b.tiled, b.asks, b.longest * 1000.0f, oldGap * 1000.0f, kFrames);
    }
    {
        const SweepRun c = RunSweeps(hitch, kFrames, 6);
        Report("o9", "a 100 ms hitch: its whole stretch swept in pieces of at most 3 frames (3 in that frame), no gap",
               c.tiled && c.longest <= piece && c.mostInFrame == 3, "tiled %d, the longest %.1f ms, at most %d in a frame", c.tiled, c.longest * 1000.0f,
               c.mostInFrame);
    }
    {
        const SweepRun d = RunSweeps(at72, kFrames, 6, 20, 0.3f);
        const SweepRun e = RunSweeps(at72, kFrames, 1, 20, 0.3f);
        float at[gdr::kSweepPieces + 1];
        const bool none = gdr::PathStretches(0.0f, 0.1f, 0, at) == 0 && gdr::PathStretches(std::nanf(""), 0.1f, 6, at) == 0 &&
                          gdr::PathStretches(0.0f, std::nanf(""), 6, at) == 0 && gdr::PathStretches(0.2f + gdr::kSweepAhead, 0.2f, 6, at) == 0;
        Report("o9", "a bounce answered 0.3 s late: its new path swept from the hit on (longer pieces where 3 can't cover it at 3 frames each, never a gap); "
                     "one ask free: one piece; none free, numbers not finite, or nothing new: none asked",
               d.tiled && e.tiled && e.mostInFrame == 1 && none, "tiled %d (the longest %.0f ms), one free %d, none %d", d.tiled, d.longest * 1000.0f,
               e.tiled, none);
    }
}

// ---- o10: a grenade already in the world never taken for this throw's (grenadedraw.h PrintPlaces, as src\grenades.cpp's NoteGameGrenadeDrawn asks) ----
// The copy from the hand (0 0 0) straight on at 14 m/s; the game's own grenade first drawn at frame 23 after the key (0.32 s) 20 cm from it; each draw
// in both eyes. A draw hands the copy over when it's new to the world (Note) and near the copy (NearCopy), as NoteGameGrenadeDrawn does; "before": with
// no PrintPlaces (near the copy alone).
int HandoverFrame(const float lying[3], bool learn, int frames = 40) {
    constexpr uint32_t kStart = 1000;
    gdr::PrintPlaces pp;
    pp.Reset(kStart);
    for (int k = 0; k < frames; ++k) {
        const uint32_t f = kStart + static_cast<uint32_t>(k);
        const float copy[3] = {0.0f, 0.0f, 14.0f * k / 72.0f};
        const float own[3] = {copy[0] + 0.1f, copy[1] + 0.05f, copy[2] - 0.15f};
        for (int eye = 0; eye < 2; ++eye) {
            const float* draws[2] = {lying, k >= 23 ? own : nullptr};
            for (const float* p : draws)
                if (p && (!learn || pp.Note(f, p)) && gdr::NearCopy(p, copy))
                    return k;
        }
    }
    return -1;
}
void RowsLyingGrenades() {
    {
        // (The owner plays seated: one dropped at his feet lies 0.9 m below the hand the next leaves from; one thrown at a near wall lies at its foot, 4 m
        // on, where the next copy passes within 1.5 m of it from frame 15.)
        const float feet[3] = {0.3f, -0.9f, 0.2f}, wall[3] = {0.0f, -1.1f, 3.9f}, none[3] = {50.0f, 0.0f, 50.0f};
        const int feetNow = HandoverFrame(feet, true), wallNow = HandoverFrame(wall, true), clearNow = HandoverFrame(none, true);
        const int feetBefore = HandoverFrame(feet, false), wallBefore = HandoverFrame(wall, false);
        Report("o10", "one lying at the seated player's feet, or at the foot of the wall the next is thrown at: the copy handed over only by this throw's "
                      "own grenade, at its first draw (frame 23: as with none lying); near the copy alone it went at once, or as it passed the wall's",
               feetNow == 23 && wallNow == 23 && clearNow == 23 && feetBefore == 0 && wallBefore >= 0 && wallBefore < 23,
               "handed over at frame %d (the feet), %d (the wall), %d (none lying); near the copy alone %d, %d", feetNow, wallNow, clearNow, feetBefore,
               wallBefore);
    }
    {
        // Each draw alone: the first frames only learnt; one rolling to rest (3 cm a frame, slowing) followed, never new; this throw's own new each frame
        // as it flies (the other eye's draw of it in the same frame not again); a far one's track (40 places, more than are kept) never pushing out
        // those drawn every frame; not finite, or a frame before the start: never.
        constexpr uint32_t kStart = 500;
        gdr::PrintPlaces pp;
        pp.Reset(kStart);
        const float a[3] = {1.0f, 0.0f, 1.0f}, b[3] = {2.0f, 0.0f, 1.0f}, c[3] = {3.0f, 0.0f, 1.0f}, d[3] = {4.0f, 0.0f, 1.0f};
        const bool learnt = !pp.Note(kStart, a) && !pp.Note(kStart + 1, b) && !pp.Note(kStart + 2, c) && pp.Note(kStart + 3, d) &&
                            !pp.Note(kStart + 5, a) && !pp.Note(kStart + 9, b);
        gdr::PrintPlaces q;
        q.Reset(kStart);
        const float feet[3] = {0.3f, -0.9f, 0.2f};
        int lying = 0, rolling = 0, own = 0, ownAgain = 0, passing = 0;
        for (int k = 0; k < 60; ++k) {
            const uint32_t f = kStart + static_cast<uint32_t>(k);
            const float roll[3] = {2.0f + 0.03f * k * (1.0f - k / 120.0f), -0.9f, 1.0f};
            const float past[3] = {-20.0f + 0.5f * k, 3.0f, 15.0f};
            const float mine[3] = {0.194f * (k - 23), 0.1f, 0.5f};
            for (int eye = 0; eye < 2; ++eye) {
                lying += q.Note(f, feet);
                rolling += q.Note(f, roll);
                passing += q.Note(f, past) && eye == 0;
                if (k >= 23) {
                    const bool counted = q.Note(f, mine);
                    own += counted && eye == 0;
                    ownAgain += counted && eye == 1;
                }
            }
        }
        const float nan3[3] = {std::nanf(""), 0.0f, 0.0f}, fresh[3] = {9.0f, 9.0f, 9.0f};
        const bool never = !q.Note(kStart + 70, nan3) && !q.Note(kStart - 1, fresh);
        q.Reset(kStart + 100);
        int again = 0;
        for (int k = 0; k < 10; ++k)
            again += q.Note(kStart + 100 + static_cast<uint32_t>(k), feet);
        Report("o10", "each draw: the first 3 frames only learnt; one lying or rolling to rest never new (followed, kept past a far one's 40 places); this "
                      "throw's own new each frame as it flies, not again in the other eye; not finite or before the start never; each throw learns afresh",
               learnt && lying == 0 && rolling == 0 && own == 37 && ownAgain == 0 && passing == 57 && never && again == 0,
               "learnt %d, lying %d, rolling %d, own %d (again %d), a far one's %d, never %d, the next throw's %d", learnt, lying, rolling, own, ownAgain, passing, never,
               again);
    }
}

// ---- l4, l5: the grenade in the hand where only the game runs it, read from the tree this program was built from ----
void RowSourceHand() {
    const std::string tree = OwnTree();
    std::string skin = tree.empty() ? std::string() : ReadText((tree + "src\\skin.cpp").c_str());
    std::string g = tree.empty() ? std::string() : ReadText((tree + "src\\grenades.cpp").c_str());
    if (skin.empty() || g.empty()) {
        skin = ReadText("src\\skin.cpp");
        g = ReadText("src\\grenades.cpp");
    }
    if (skin.empty() || g.empty()) {
        Report("l4", "the sources read (the tree this program was built from, or the project folder)", false, "src\\skin.cpp %s, src\\grenades.cpp %s",
               skin.empty() ? "not read" : "read", g.empty() ? "not read" : "read");
        return;
    }
    const auto has = [](const std::string& body, const char* code) { return !body.empty() && body.find(Squash(code)) != std::string::npos; };
    struct Check {
        const char* what;
        bool ok;
    };
    const auto tell = [](const Check* checks, int n, std::string& wrong) {
        int right = 0;
        for (int k = 0; k < n; ++k) {
            if (checks[k].ok)
                ++right;
            else
                wrong += std::string(wrong.empty() ? "" : "; ") + checks[k].what;
        }
        return right;
    };
    const std::string draw = Squash(BodyOf(skin, "void DrawIndexed(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {"));
    const std::string host = Squash(BodyOf(skin, "void DrawGrenade(int which, ID3D11DeviceContext* ctx) {"));
    const std::string first = Squash(BodyOf(skin, "bool GrenadeFirstPerson(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {"));
    const std::string parts = Squash(BodyOf(skin, "bool M67PartsNow(ID3D11DeviceContext* ctx, const grenadedraw::Latched& d, M67Parts& out) {"));
    const std::string watch = Squash(BodyOf(skin, "void WatchWorldDraw(ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {"));
    const Check drawing[] = {
        {"hosted right after the gloves' colour and depth and the body's depth (DrawArms, a rig)",
         has(draw, "if (moved && (arms == &kArmDraws[0] || arms == &kArmDraws[1] || arms == &kArmDraws[4]))\nDrawGrenade(which, ctx);")},
        {"after the bare arms", has(draw, "moved = DrawBareArms(which, ctx, count, start, base, bare == barestate::kCuff);") &&
                                    has(draw, "if (moved) {\nDrawGrenade(which, ctx);")},
        {"after Dima's gloves and depth passes",
         has(draw, "if (moved && (dimaDraw == dimaarms::kGloves || dimaDraw == dimaarms::kDrawCount - 1 || dimaDraw == dimaarms::kDrawCount - 2))\n"
                   "DrawGrenade(which, ctx);")},
        {"nothing hosted with the hold not shown, in the scope's view, or before the game drew its M67 once (Layer 1)",
         has(host, "if (!grenades::ShowsHold() || scopeview::Drawing() || !g_handsActive.load(std::memory_order_relaxed))\nreturn;") &&
             has(host, "if (!gunhost::KeptAsDrawn(kM67Kind)) {")},
        {"once a frame, eye and pass: hosted only where the game's own wasn't redrawn first, the game's own left out only where ours is drawn",
         has(host, "if (g_m67Wins.Claimed(key.frame, key.eye, key.pass, key.view))\nreturn;") &&
             has(first, "first = g_m67Wins.Claim(key.frame, key.eye, key.pass, key.view);") && has(first, "bool first = true;") &&
             has(first, "if (d.any && M67PartsNow(ctx, d, parts) && (parts.body || parts.copy)) {")},
        {"the game's own M67 draw taken for ours only with the body or the copy among them (the ring alone never empties the game's throw arm: hosted "
         "after the arms, the game's own as the throw's view says)",
         has(first, "if (d.any && M67PartsNow(ctx, d, parts) && (parts.body || parts.copy)) {") && has(parts, "out.body = out.body || part[k] == 0;") &&
             has(parts, "out.copy = true;") && first.find(Squash("if (d.any && M67PartsNow(ctx, d, parts)) {")) == std::string::npos},
        {"the copy left out from the game's own grenade's first draw near it in the same frame (grenades::CopyHandedOver), kept only for the rest of a "
         "frame it was drawn in already (both eyes alike)",
         has(parts, "const uint32_t frame = g_frameSerial.load(std::memory_order_relaxed);") &&
             has(parts, "if (d.copy && world && out.n < 3 && (!grenades::CopyHandedOver() || g_m67CopyFrame.load(std::memory_order_relaxed) == frame)) {") &&
             has(parts, "g_m67CopyFrame.store(frame, std::memory_order_relaxed);")},
        {"the game's M67 kept as it drew it and pinned only with the hold shown or the record taken",
         has(first, "if ((shows || grenades::ProbeLevel() >= 3) && g_handsActive.load(std::memory_order_relaxed)) {") && has(first, "gunhost::Pin(kM67Kind);")},
        {"the world's draws watched only while a copy flies", has(draw, "if (grenades::WatchingWorld())\nWatchWorldDraw(ctx, count, start, base);")},
        {"the palm and the ring's index as the glove draws them without its widening and slimming (grenadedraw::HandBone), either hand; never a glove's "
         "bone composed as it is",
         has(parts, "grenadedraw::HandBone(t.rightGlovePose, 32, t.rightFingers[32 - handpose::kRightFirst], palm);") &&
             has(parts, "grenadedraw::HandBone(t.leftPose, 1, t.leftFingers[1], palm);") &&
             has(parts, "grenadedraw::HandBone(t.rightGlovePose, 31, t.rightFingers[31 - handpose::kRightFirst], finger);") &&
             has(parts, "grenadedraw::HandBone(t.leftPose, 15, t.leftFingers[15], finger);") &&
             parts.find(Squash("grenadedraw::Compose(t.leftPose, t.leftFingers[")) == std::string::npos &&
             parts.find(Squash("grenadedraw::Compose(t.rightGlovePose, t.rightFingers[")) == std::string::npos},
        {"a world draw placed only by the palette bound for it (BoundSlot: never another draw's bones), asked only of a draw that would count; every "
         "fingerprinted one told, near the copy or not (one lying in the world learnt before the copy passes it), at its place in the world",
         has(watch, "const bool record = search && apart <= 3.0f;") && has(watch, "if ((!print && !record) || BoundSlot(ctx, u.resource) < 0)\nreturn;") &&
             has(watch, "place[i] = apartArms < apartWorld ? at[i] + (world[i] - arms[i]) : at[i];") &&
             has(watch, "grenades::NoteGameGrenadeDrawn(place);") && has(watch, "if (record)\ngrenades::RecordWorldDraw(count, start, base, at, apart);")},
    };
    std::string wrong;
    const int nd = static_cast<int>(sizeof(drawing) / sizeof(drawing[0]));
    const int rd = tell(drawing, nd, wrong);
    Report("l4", "src\\skin.cpp: the M67 in the hand drawn once a frame, eye and pass, right after the arms' own draws (the gloves, the bare arms, Dima's) or "
                 "as the game's own M67 redrawn at our bones (only with the body or the copy); nothing with the hold not shown, in the scope, or before "
                 "the game's first M67; the copy gone from the game's grenade's first draw near it; the world watched only while a copy flies, each "
                 "draw placed only by its own palette; the palm and the ring's index without the glove's widening (HandBone)",
           rd == nd, "%d of %d%s%s", rd, nd, wrong.empty() ? "" : ": missing ", wrong.c_str());
    const std::string hand = Squash(BodyOf(g, "void ThrowFromHand(const grenade::Result& r, bool thrown, bool dud = false, const float* spinRoom = nullptr,"));
    const std::string tuning = Squash(BodyOf(g, "void ReadTuning() {"));
    const std::string whole = Squash(g);
    const std::string begin = Squash(BodyOf(g, "bool BeginThrow(const Plan& p) {"));
    const std::string frame = Squash(BodyOf(g, "void OnFrame() {"));
    const std::string view = Squash(BodyOf(g, "bool ThrowViewHands() {"));
    const std::string ask = Squash(BodyOf(g, "void AskSweeps(const float eye[3], bool haveEye) {"));
    const std::string bounce = Squash(BodyOf(g, "void BounceAt(float t, const float point[3], const float normal[3]) {"));
    const std::string floor = Squash(BodyOf(g, "void FloorCheck() {"));
    const std::string recordDraw = Squash(BodyOf(g, "void RecordWorldDraw(unsigned count, unsigned start, int base, const float* world, float apart) {"));
    const std::string noted = Squash(BodyOf(g, "void NoteGameGrenadeDrawn(const float* world) {"));
    const size_t learnt = begin.find(Squash("g_printPlaces.Reset(g_frame);")), newOnly = noted.find(Squash("if (!g_printPlaces.Note(")),
                 nearCopy = noted.find(Squash("if (grenadedraw::NearCopy(world, copy)) {"));
    // (Where in BeginThrow: the copy's place published before it's flying (watched); this throw's view cleared before it's held, forced only in the
    // copy's start.)
    const size_t published = begin.find(Squash("gdraw::CopyAt(c.copy, 0.0f, nullptr, p0, nullptr);")), flying = begin.find(Squash("g_copyFlying = true;"));
    const size_t viewCleared = begin.find(Squash("g_copyView = false;")), viewHeld = begin.find(Squash("g_viewHold = true;")),
                 viewForced = begin.find(Squash("g_copyView = grenade::ThrowHands(g_set, p.drawable);")),
                 copyStarts = begin.find(Squash("if (p.instant && w.on && w.fly) {"));
    const Check copy[] = {
        {"the copy leaves from the body as drawn in the hand, else the hand's grenade point now (never the launch's pulled-in start)",
         has(hand, "const bool drawn = BodyWorld(r.side, body);") && has(hand, "body[3] = nowWorld[0], body[7] = nowWorld[1], body[11] = nowWorld[2];") &&
             has(hand, "if (gdraw::StartCopy(p.copy, body, drawn ? grenaderows::kMesh.centre : zero,") &&
             hand.find(Squash("StartCopy(p.copy, l.startWorld")) == std::string::npos},
        {"only with the instant copy on (steer 1)", has(hand, "if (grenade::InstantOn(g_set) && p.steer) {")},
        {"a player's own throw only from the body drawn in the hand (else as before: no copy flown unseen); a test's (grenadehand) from the hand's point",
         has(hand, "if (drawn || test) {") && has(hand, "bool deploy = false, bool test = false) {") &&
             has(whole, "args.find(\"deploy0\") != std::string::npos, true);") &&
             has(whole, "ThrowFromHand(r, r.event == Event::kThrown, false, h.sensed ? h.spin : nullptr);")},
        {"the hold drawn only once measured (grenaderows.h HoldReady)", has(tuning, "g_showsHold = grenade::ShowOn(s) && grenaderows::HoldReady();")},
        {"the hands' view forced only for a throw whose own copy left the hand drawn (else grenades.txt's: the game's throw arm and grenade as before), "
         "till that throw's view is let go",
         has(tuning, "g_throwHands = s.throwHands;") && tuning.find(Squash("ThrowHands(")) == std::string::npos &&
             has(view, "return g_on.load(std::memory_order_relaxed) && (g_throwHands.load(std::memory_order_relaxed) || "
                       "g_copyView.load(std::memory_order_relaxed)) && g_viewHold.load(std::memory_order_relaxed);") &&
             viewCleared != std::string::npos && viewHeld != std::string::npos && viewCleared < viewHeld && copyStarts != std::string::npos &&
             viewForced != std::string::npos && viewForced > copyStarts &&
             has(frame, "if (!g_viewHold.load(std::memory_order_relaxed))\ng_copyView = false;")},
        {"the copy's place published as it starts, before the world's draws are watched against it (never the last copy's place, nor the arms' origin)",
         published != std::string::npos && flying != std::string::npos && published < flying &&
             has(begin, "g_copyAt[i].store(p0[i], std::memory_order_relaxed);") &&
             has(begin, "g_copyArms[i].store(p0[i] - static_cast<float>(g_origin[i]), std::memory_order_relaxed);")},
        {"a grenade already in the world (an earlier throw's lying at the feet or by a wall) never taken for this throw's: the places learnt afresh at "
         "each copy's start, before it's watched; only one new to the world compared with the copy",
         learnt != std::string::npos && flying != std::string::npos && learnt < flying && newOnly != std::string::npos && nearCopy != std::string::npos &&
             newOnly < nearCopy && has(noted, "if (!g_printPlaces.Note(g_frameNow.load(std::memory_order_relaxed), world))\nreturn;")},
        {"the path's sweeps tile its flight (from the hand, each frame from where the last left off, a bounce's from its hit, the floor's too); a "
         "stretch not asked counted lost (the floor check then)",
         has(ask, "const int n = gdraw::PathStretches(c.sweptTo, c.t, open, at);") && has(ask, "c.sweptTo = at[n];") &&
             has(ask, "if (!serial) {\n++c.lost;\ncontinue;\n}") && has(ask, "a->t0 = at[k], a->t1 = at[k + 1];") && has(bounce, "c.sweptTo = at;") &&
             has(floor, "BounceAt(c.t, onPlane, h.normal);") && whole.find("firstAsked") == std::string::npos &&
             has(frame, "if (!c.sweeps || !g_set.walls || c.lost > 0)\nFloorCheck();")},
        {"grenadeprobe 3's world draws: each throw's own from its copy's start, each place once a frame, up to its most",
         has(begin, "g_recordDraws = 0;") && has(recordDraw, "g_recordDraws.load(std::memory_order_relaxed) >= kRecordDrawsMost") &&
             has(recordDraw, "return;  // (drawn there already this frame: the other eye, another pass)")},
    };
    std::string missing;
    const int nc = static_cast<int>(sizeof(copy) / sizeof(copy[0]));
    const int rc = tell(copy, nc, missing);
    Report("l5", "src\\grenades.cpp: the instant copy from where the body was drawn in the hand (no jump at the let-go), only with steer and instant, a "
                 "player's own throw only with the body drawn (else as before), a test's from the hand's point; the hold drawn only once measured; the "
                 "hands' view forced only by a throw's own copy drawn; its place watched from its start; its path swept with no gap",
           rc == nc, "%d of %d%s%s", rc, nc, missing.empty() ? "" : ": missing ", missing.c_str());
    // The fingers closed onto it (q4's posing, where only the game runs it): the right's grip at the right glove's own width and slim, read in RightGlove.
    std::string h = tree.empty() ? std::string() : ReadText((tree + "src\\hands.cpp").c_str());
    if (h.empty())
        h = ReadText("src\\hands.cpp");
    const std::string right = Squash(BodyOf(h, "void RightGlove("));
    const bool ownSlim = has(right, "float width = 1.0f, slim = 1.0f;\nfreetune::RightWidth(width, slim);\nfingers.slim = slim;") &&
                         has(right, "handpose::PoseJoints(grenaderows::kHandLeft, width, grip, slim);") &&
                         right.find(Squash("handpose::PoseJoints(grenaderows::kHandLeft, width, grip);")) == std::string::npos;
    Report("l6", "src\\hands.cpp: the M67's grip in the right hand posed at the right glove's own width and slim (RightGlove's freehands.txt rightwidth, "
                 "as its own pose), never the old 0.88",
           ownSlim, "%s", h.empty() ? "src\\hands.cpp not read" : right.empty() ? "RightGlove not found" : ownSlim ? "as it should" : "NOT");
    // The hands check of int-1209, D3 and D4, where only the game runs them: grenades.cpp's latch takes Z2 by grenaderows.h's rule (an inverted fit
    // needed) and says why it refuses one; skin.cpp's parts put the ring on an index only where the ring hand's own glove is drawn (RingShown); the
    // right's own fit word gone (no code read it).
    std::string rows = tree.empty() ? std::string() : ReadText((tree + "src\\grenaderows.h").c_str());
    if (rows.empty())
        rows = ReadText("src\\grenaderows.h");
    const std::string latch = Squash(BodyOf(g, "void Latch() {"));
    const std::string read = Squash(g);
    const bool d3 = has(latch, "d.leftInverted = grenaderows::LeftInverted(g_set.leftHold);") &&
                    latch.find(Squash("g_set.leftHold == 1;")) == std::string::npos && has(read, "if (grenaderows::InvertedRefused(s.leftHold))") &&
                    !rows.empty() && rows.find("constexpr bool kHandRightOwn") == std::string::npos;
    const bool d4 = has(parts, "const bool fingerDrawn = d.ringHand == 1 ? t.rightGlove == skin::kRightOwn : d.ringHand == 0 && t.left;") &&
                    has(parts, "ri.mode = grenadedraw::RingShown(d.ring, fingerDrawn);") && has(parts, "if (ri.mode == grenadedraw::Ring::kOnFinger) {") &&
                    parts.find(Squash("ri.mode = d.ring;")) == std::string::npos;
    Report("l7", "src\\grenades.cpp's latch draws the left's M67 turned over only by grenaderows.h's rule (an inverted fit) and says why it refuses one; "
                 "src\\skin.cpp puts the ring on an index only where the ring hand's own glove is drawn (RingShown); grenaderows.h's kHandRightOwn gone",
           d3 && d4, "D3 %s, D4 %s", d3 ? "as it should" : "NOT", d4 ? "as it should" : "NOT");
}

int main() {
    RowsParse();
    RowsHandSettings();
    RowsTake();
    RowsPin();
    RowsRelease();
    RowsLookback();
    RowsSafety();
    RowsLaunch();
    RowsFlight();
    RowsDriver();
    RowsProbeTimeline();
    RowShown();
    RowThrowView();
    RowsThrowViewTimes();
    RowsThrowViewHold();
    RowsWatch();
    RowsHold();
    RowsRing();
    RowsPalettes();
    RowsCopy();
    RowsWriteAhead();
    RowsHide();
    RowsPathSweeps();
    RowsLyingGrenades();
    RowSource();
    RowSourceFixes();
    RowSourceHand();
    RowReflection("bf3_mem.exe", "g1");
    RowReflection("bf3_mem_20261210_update.exe", "g1b");
    std::printf("%d of %d checks failed%s\n", g_failed, g_counted, g_skipped ? " (some skipped)" : "");
    return g_failed;
}
