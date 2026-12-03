// The knife's prompts on the game's Fire (src/knifeprompt.h), B's slot keys for the knife and the claymore (src/slotkeys.h), the knife at the hip
// (src/knifehip.h) and its swing (src/knifeswing.h), header only, run here as input.cpp and hands.cpp run them, on scripted frames at 72 Hz, with a
// made-up game whose input shows the mod's Fire a frame after it goes down.
//   K1  the names: the knife's and the machete's blueprints (and the guns' table's rows of them, from the game's data), whatever their case or slashes;
//       a gun, the knife's unlock, nothing read
//   K2  which prompts the grips may answer: Uprising's stab (1.5 m, 180 degrees, once) and Night Shift's stealth kill (5.0 m) as the game's data has them;
//       Semper Fidelis's Fire prompt with the pistol up (a gun: never), the jet's cannon (300 m), a flag, a hold, used up, off, a radius not a number; the
//       AT4's reload prompt and a door's interact prompt are no prompts on Fire
//   K3  the stab by the right grip: one tap of Fire, its 120 ms, seen by the game a frame on; held 2 s no second tap; let go and squeezed: a second
//   K4  the left grip alike; both grips the same frame: one tap
//   K5  a grip held from before the prompt came: one tap 0.15 s after it came, taken as it was held, and no second; let go and squeezed: another at once
//   K6  a squeeze the very frame the prompt comes: at once; one begun 0.2 s before it, still held: taken as held, 0.15 s on
//   K7  a gun up (the AKS-74u, the M9 at Semper Fidelis's prompt): nothing, said; the weapon not known: nothing, said
//   K8  a quick-time key awaited, a fist fight, a squeeze a quick-time event took: nothing, each said
//   K9  the trigger's own press: said once a prompt, and a squeeze over it presses nothing; "knifeprompt 0": nothing
//   K10 bf3 out of front mid-tap: up at once, and back with the grip still held: taken as held again; the prompt going mid-tap (its use made): the
//       tap runs its 120 ms; Stop: up at once, the grip still held taken as held 0.15 s on
//   K11 the game's input: never showing the Fire (not seen, said), never read (said); a Fire already down as the tap begins
//   K12 a grip not read, or not a number: nothing; read again while held: taken as held, one tap; the clock going back: no key stuck down
//   K13 the test's grip ("knifetest"): one tap at a prompt; "held": one tap 0.15 s after a prompt that comes after it, and no second
//   K14 Uprising's door to the stab replayed (the knife kit, the prompt at 1.5 m, its 4 s window): the grip's tap inside it, the prompt used and gone;
//       Night Shift's stairs guard (the knife forced 0.5 s before the prompt: a squeeze with the M40A5 up nothing, held on as the knife comes: the tap)
//   S1  a slot's kind by its name: the knife, the machete, the claymore, a gun, a carried slot whose name wasn't read, an empty one, the cuffs
//   S2  the keys: slot 0 key 1, 1 key 2, 4 key 3, 5 key 4, 7 key 6, as the game's data and the owner's settings bind them
//   S3  Uprising after the stab: B tapped the knife (key 6), tapped again the AKS-74u back (key 1); before the stab (the knife kit): nothing to go back to
//   S4  Night Shift's mall defence: the claymore by B held (key 3) and back; the knife by B tapped from the claymore; the gun the knife came from back
//   S5  Rock and a Hard Place (the M320 in slot 2): no claymore; a claymore beside a gadget in slot 2 or 3: key 3 refused; The Great Destroyer's cuffs
//   S6  refusals: a scripted moment, a fight, a pick's key still down, the gun on the ground, the game's weapon not known, "slotkeys 0"
//   S7  the tap and the hold: let go before 0.7 s a tap, at 0.7 s held (once), let go after a hold no tap; B not read mid-press; a clock going back
//   S8  the gun before: from slot 1 the knife and back to slot 1; a gun the keys don't reach (slot 6's grenade) falls back to slot 0
//   S9  B on every controller: input.cpp binds the right hand's B to its crouch's action (B's own mapping) on the Index, Touch and Frame profiles, and
//       nothing else to it (the controllers' rule: every control on the Quest 3 and 2 too)
//   S10 the claymore's key unmeasured (the default): B held sends nothing either way, said; B tapped still the knife (S3-S8 run B held's rules as they'll
//       be once it's measured)
//   S11 the gun the hip brings back is the one B brings back, for six kits
//   W1  the swing's speed: a seated stab at 3.0 m/s one swing (2.0 m/s and 8 cm in 0.12 s), 1.6 m/s none (its move said slower), 2.08 one and 1.92
//       none, "knifeswing 2 2.4", the speed's bounds
//   W2  one press a swing: a long stab, a stab and its return, a slash and straight back: one each; two stabs with a quiet moment: two; 0.26 s apart: the
//       second too soon (the knife's pace)
//   W3  the tracking: a frame's 6 m/s with the hand still, a 40 cm jump, a frame unseen mid-stab: none
//   W4  a stab 0.2 s after the knife came up presses nothing (its deploy), one 0.6 s on does; W8 the draw out of the hip as the knife comes up: nothing
//   W5  "knifeswing 0", the knife not up, the knife's hand changed mid-stab: nothing; W6 a fast pull back toward the body: none (a stab's return)
//   W9  the reach that puts the knife back into the hip at 2.5 m/s (the left hand, the right across): none, said; with the hip off a swing; a backhand
//       slash in front and a downward stab at the left side: swings
//   K17 a swing at Uprising's stab with "knifeswing 1": one tap of Fire, seen; a swing over the tap nothing; counted at the prompt's going
//   K18 no prompt: "knifeswing 1" nothing, "knifeswing 2" the knife's own attack; a gun up, the weapon not known, a fight, a quick-time key, a scripted
//       moment, off foot, the trigger, out of front, "knifeswing 0": nothing, each said
//   K19 a gun come up mid-tap (the stab's kit): the tap's Fire up that very frame, said; the weapon not known alike
//   K20 "knifeprompt 0" at the stab: "knifeswing 1" nothing (its why), "knifeswing 2" the knife's own attack; K21 a grip and a swing together: one press
//   K22 the trigger's press point through a tap (knifeprompt::TriggerDown as input.cpp's fire mapping runs it): resting at 0.45 Fire up after the tap
//       (the old rule held it on), the trigger's own press and hysteresis as ever, mid-tap too; the stab's kit: no Fire into the gun
//   H1  the hip's place: the reach test's hands in it, the belly, the shoulders, the chest, the right hip, the lap, a rifle's front out of it; "launcher
//       rib" a point of both the rib's; "mirror 1" the right hip; a 1 cm grid of four settings: none of it a chest's, the belly's own zone or a gun's
//       place, the belly's grown margin beside it the hip's; H1f the reach test's cross reach carried down to the hip in it from 40 to 57 cm down
//   H2  Uprising after the stab, the AKS-74u on its shoulder: the left hand's squeeze at the hip key 6, the draw's sound, the squeeze the knife's; the
//       knife in the left hand; let go at once at the hip: it stays; out, back, let go: key 1, the put-away's sound; the gun back: away
//   H3  the right hand across: drawn and put back; H3b across in front of the belly's side (the reach test's cross reach at the hip's height) alike
//   H4  eleven refusals, each said, quiet with a gun or a magazine in a hand; nothing at all with "knifehip 0", a module's squeeze, a hand guessed; the
//       weapon not known said
//   H5  a squeeze carried into the hip, squeezed 0.15 s before reaching it, a grip read again squeezed there: nothing; 0.04 s before: drawn
//   H6  put back refused, the knife staying: the knife alone (nothing to go back to), a prompt on Fire up, a scripted moment
//   H7  the knife up by B: the left hand's squeeze at the hip takes it (no key); out, back, let go: put back
//   H8  the game not switching: the key again at 0.6 s once, given up at 1.5 s (the draw: away; the put-back: the knife stays)
//   H9  B's switch away with the knife up: away, no key; the weapon unread 0.1 s still up, 0.6 s away
//   H10 Kaffarov's machete drawn as the knife; H11 one owner: the drawing hand's squeeze alone the knife's, while held
//   H12 Night Shift's forced knife: the right's; put back: the M40A5's key, not taken by the game: the knife stays
//   H13 a gun on the ground within the hand's reach at the hip (the magnet's column): the squeeze the take's, nothing drawn, said or claimed
//   H14 a squeeze in the hip's egg where it's cut away, or by a hand guessed there: said with where (once a second); quiet with a gun in a hand
//   C1-C8 the wiring no test compiles, read from hands.cpp, input.cpp, skin.cpp and xr_runtime.cpp beside the build folder: the hip after holsters'
//       Update and before a prompt's use and the grasp; the grasp and the use leave the knife's squeeze and the hip alone; the asleep hand is the
//       knife's; the swing into the knife's step through the trigger's own button, let go with everything; weapon.txt's words and their defaults (B off
//       unless "slotkeys 1"); the trigger's press point by TriggerDown, a test's button handed over as the session comes back, the moves not said told;
//       the quick-time step's empty hand by the knife's, a gun on the ground into the hip's step, the hip's middle for the swing; the left controller's
//       aim with the knife in the left hand
//   K15 the knife in the hand's numbers (src/kniferows.h) measured again from the game's own meshes: the knife's, the machete's, the claymore's
//       sections, vertices, box, guard and grip, from their dumps in build\knife, build\machete, build\claymore (gamesounds --mesh; skipped without them)
//   K16 kniferows.h itself: a blade's tip, guard and grip in order; the draws, the frame bone and the slash measured (Uprising's run, 2026-12-02), the
//       body's place decided (the left hip), each row with where it comes from; the game's own hand on its grip (the hold row: knifehandtest) and the
//       swing's speed owed as they stand, shipped or filled in (Missing the hand's row while owed, then the swing's; Ready with none), and input.cpp's
//       line naming the hold row and the mode
//   T   the time: each step of the prompt and B's well under a microsecond, the swing's under 2 us, the hip's under 5
// Usage: knifetest (from the project's folder: K15 reads build\knife and the rest there; S9, K16 and C1-C8 read src\input.cpp, src\xrprofiles.h,
// src\hands.cpp, src\skin.cpp and src\xr_runtime.cpp beside the build folder the test was built in, the source it was compiled from, else the working
// folder's). The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#include "../src/knifehip.h"
#include "../src/knifeprompt.h"
#include "../src/kniferows.h"
#include "../src/knifeswing.h"
#include "../src/recoilguns.h"
#include "../src/slotkeys.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[1536];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

bool SlurpFile(const std::string& path, std::string& out);

// A source file of the mod's ("src\\input.cpp"), read beside the build folder this test was built in (the worktree or the project it was built from:
// the source it was compiled with, whatever the working folder), else from the working folder.
bool SlurpSource(const char* relative, std::string& out) {
    char self[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::string dir(self, n);
        const size_t exe = dir.find_last_of("\\/");
        if (exe != std::string::npos) {
            dir.resize(exe);  // (its build folder)
            const size_t up = dir.find_last_of("\\/");
            if (up != std::string::npos && SlurpFile(dir.substr(0, up + 1) + relative, out))
                return true;
        }
    }
    return SlurpFile(relative, out);
}

constexpr float kNaN = std::numeric_limits<float>::quiet_NaN();
constexpr unsigned long long kStepMs = 14;  // (a frame at 72 Hz, about)
using knifeprompt::Bar;
using knifeprompt::Melee;

// The game's prompts as its data has them (docs/research/knife.md section 1).
knifeprompt::Prompt Stab() {  // Uprising, Bazaar_LOG.txt:3312: ID_H_INT_SP_EARTHQUAKE2_STAB
    knifeprompt::Prompt p;
    p.targeted = true, p.entity = 0x2E41A0C0, p.action = 7, p.kind = 0, p.hold = 0.0f, p.radius = 1.5f, p.enabled = true, p.uses = 0, p.maxUses = 1;
    return p;
}
knifeprompt::Prompt StealthKill() {  // Night Shift, RocketApartment_Logic.txt:1891: ID_H_INT_SP_SNIPER_STEALTH_KILL
    knifeprompt::Prompt p = Stab();
    p.entity = 0x2F00D140, p.radius = 5.0f;
    return p;
}
knifeprompt::Prompt TrainFire() {  // Semper Fidelis, TrainRide_LOG.txt:5259: ID_H_INT_SP_FINALE_FIRE (the train's pistol up)
    knifeprompt::Prompt p = Stab();
    p.entity = 0x2D113380, p.radius = 4.0f;
    return p;
}

// ---- K: a run of frames through knifeprompt::Step, with a made-up game: its input shows the mod's Fire `lag` frames after it goes down ----
struct Run {
    knifeprompt::State s;
    knifeprompt::In in;
    unsigned long long now = 2000000;
    std::vector<bool> sent;  // the mod's Fire each frame
    int lag = 1;             // frames the game's input is behind
    bool gameShows = true;   // the game's input shows the mod's Fire at all
    bool readable = true;    // ... and can be read
    bool realFire = false;   // a Fire down from elsewhere (a real mouse), shown by the game's input
    // Counted over the run (Reset clears them).
    int frames = 0, fireFrames = 0, taps = 0, began[2] = {}, seen = 0, unseen = 0, unread = 0, byHold = 0, byTrigger = 0, came = 0, went = 0, bars = 0;
    int bySwing = 0, slashes = 0, swingBars = 0, cuts = 0;  // (the swing's: its taps, those that were the knife's own attack, a swing barred, a tap cut)
    unsigned long long firstTapAt = 0, lastTapAt = 0;  // the first tap's frame and the last's (0 none)
    Bar lastBar = Bar::kNone, lastSwingBar = Bar::kNone;
    unsigned long long tapFrom = 0, tapTo = 0, seenMs = 0;  // the last tap's down time (first and last frame), when the game showed it
    bool fireWas = false;
    knifeprompt::Out last, cameOut, wentOut;
    Run() {
        in.front = true;
        in.on = true;
        in.melee = Melee::kKnife;
        in.read[0] = in.read[1] = true;
    }
    void Reset() {
        frames = fireFrames = taps = began[0] = began[1] = seen = unseen = unread = byHold = byTrigger = came = went = bars = 0;
        firstTapAt = 0;
        lastBar = Bar::kNone;
    }
    knifeprompt::Out Step(unsigned long long dt = kStepMs) {
        now += dt;
        in.nowMs = now;
        const size_t n = sent.size();
        const bool shown = gameShows && n >= static_cast<size_t>(lag) && sent[n - static_cast<size_t>(lag)];
        in.fireRead = readable;
        in.fireSeen = readable && (shown || realFire);
        const knifeprompt::Out o = knifeprompt::Step(s, in);
        sent.push_back(o.fire);
        ++frames;
        if (o.fire) {
            ++fireFrames;
            if (!fireWas)
                tapFrom = now;
            tapTo = now;
        }
        fireWas = o.fire;
        taps += o.began;
        if (o.began && (o.hand == 0 || o.hand == 1))
            ++began[o.hand];
        seen += o.seen, unseen += o.unseen, unread += o.unread, byHold += o.began && o.byHold, byTrigger += o.byTrigger, came += o.came, went += o.went;
        if (o.began && !firstTapAt)
            firstTapAt = now;
        if (o.began)
            lastTapAt = now;
        if (o.seen)
            seenMs = o.seenMs;
        if (o.bar != Bar::kNone)
            ++bars, lastBar = o.bar;
        bySwing += o.began && o.bySwing, slashes += o.began && o.slash, cuts += o.cut;
        if (o.swingBar != Bar::kNone)
            ++swingBars, lastSwingBar = o.swingBar;
        if (o.came)
            cameOut = o;
        if (o.went)
            wentOut = o;
        last = o;
        return o;
    }
    void For(unsigned long long ms) {
        const unsigned long long until = now + ms;
        while (now + kStepMs <= until)
            Step();
    }
    void Grip(int h, float v) { in.squeeze[h] = v; }
    // A swing of that hand this frame (knifeswing.h's, nothing of its own barring it), as input.cpp's KnifeStep gives it.
    knifeprompt::Out Swing(int hand = 1, float speed = 2.8f) {
        in.swing = true, in.swingHand = hand, in.swingSpeed = speed;
        const knifeprompt::Out o = Step();
        in.swing = false;
        return o;
    }
};

unsigned long long TapLength(const Run& r) {
    return r.tapTo >= r.tapFrom ? r.tapTo - r.tapFrom + kStepMs : 0;  // (its frames' span, the last frame's own length with it)
}

void RowNames() {
    Report("K1a", "the knife's blueprint", knifeprompt::MeleeOf("Weapons/Knife/Knife") == Melee::kKnife, "Weapons/Knife/Knife");
    Report("K1b", "... whatever its case, its slashes", knifeprompt::MeleeOf("weapons/knife/knife") == Melee::kKnife &&
               knifeprompt::MeleeOf("WEAPONS\\KNIFE\\KNIFE") == Melee::kKnife, "weapons/knife/knife, WEAPONS\\KNIFE\\KNIFE");
    Report("K1c", "the machete's", knifeprompt::MeleeOf("Weapons/Machete/Machete") == Melee::kMachete, "Weapons/Machete/Machete");
    Report("K1d", "a gun, the knife's unlock, a longer name: no melee weapon",
           knifeprompt::MeleeOf("Weapons/AKS74u/AKS74u") == Melee::kNone && knifeprompt::MeleeOf("Weapons/Knife/U_Knife") == Melee::kNone &&
               knifeprompt::MeleeOf("Weapons/Knife/Knife_S") == Melee::kNone && knifeprompt::MeleeOf("Weapons/Knife") == Melee::kNone,
           "AKS74u, U_Knife, Knife_S, Weapons/Knife");
    Report("K1e", "no name read: not known", knifeprompt::MeleeOf("") == Melee::kUnknown && knifeprompt::MeleeOf(nullptr) == Melee::kUnknown, "\"\", null");
    // The guns' table (the game's data, tools/recoil/guns.tsv): its rows of the two are the same blueprints, and no recoil (kind kNone).
    const recoilguns::Row* knife = recoilguns::ByName("Weapons/Knife/Knife");
    const recoilguns::Row* machete = recoilguns::ByName("Weapons/Machete/Machete");
    Report("K1f", "the guns' table's rows of the knife and the machete are these blueprints, with no recoil",
           knife && machete && knifeprompt::MeleeOf(knife->blueprint) == Melee::kKnife && knifeprompt::MeleeOf(machete->blueprint) == Melee::kMachete &&
               knife->kind == recoil::Kind::kNone && machete->kind == recoil::Kind::kNone,
           "%s %s, %s %s", knife ? knife->name : "none", knife ? knife->blueprint : "", machete ? machete->name : "none", machete ? machete->blueprint : "");
}

void RowPrompts() {
    Report("K2a", "Uprising's stab: a prompt on Fire the grips answer", knifeprompt::OnFire(Stab()) && knifeprompt::Answerable(Stab()),
           "action %d, %.1f m, %u of %u", Stab().action, Stab().radius, Stab().uses, Stab().maxUses);
    Report("K2b", "Night Shift's stealth kill (5.0 m) too", knifeprompt::Answerable(StealthKill()), "%.1f m (kMostRadius %.1f)", StealthKill().radius,
           knifeprompt::kMostRadius);
    knifeprompt::Prompt jet = Stab();
    jet.radius = 300.0f;  // (SP_Jet/Logic.txt:249)
    knifeprompt::Prompt flag = Stab(), hold = Stab(), used = Stab(), off = Stab(), nan = Stab(), none = Stab();
    flag.kind = 3, hold.hold = 0.5f, used.uses = 1, off.enabled = false, nan.radius = kNaN, none.targeted = false;
    Report("K2c", "the jet's cannon, a flag, a hold, used up, off, a radius not a number: not answered",
           !knifeprompt::Answerable(jet) && !knifeprompt::Answerable(flag) && !knifeprompt::Answerable(hold) && !knifeprompt::Answerable(used) &&
               !knifeprompt::Answerable(off) && !knifeprompt::Answerable(nan) && !knifeprompt::Answerable(none),
           "300 m, kind 3, 0.5 s, 1 of 1, off, NaN, none targeted");
    knifeprompt::Prompt at4 = Stab(), door = Stab();
    at4.action = 15, door.action = 35;  // (EIAReload: the AT4's hand-over; EIAInteract: a door)
    Report("K2d", "the AT4's prompt on the reload key and a door's on interact are no prompts on Fire", !knifeprompt::OnFire(at4) && !knifeprompt::OnFire(door),
           "actions 15, 35");
    // Semper Fidelis's prompt on Fire comes with the train's pistol up: a gun, never the grips'.
    knifeprompt::In in;
    in.on = in.front = true;
    in.prompt = TrainFire();
    in.melee = Melee::kNone;
    Report("K2e", "Semper Fidelis's prompt on Fire with the pistol up: the grips don't answer it (a gun)",
           knifeprompt::Answerable(TrainFire()) && knifeprompt::Why(in) == Bar::kGun && !knifeprompt::Live(in), "why %s", knifeprompt::BarWord(knifeprompt::Why(in)));
}

void RowStab() {
    {
        // K3: the prompt comes with the knife up; the right grip, let go, squeezed 0.5 s later: one tap of 120 ms, seen a frame on.
        Run r;
        r.in.prompt = Stab();
        r.Step();
        const bool cameRight = r.came == 1 && r.cameOut.answerable && r.cameOut.cameEntity == Stab().entity;
        r.For(500);
        const int before = r.fireFrames;
        r.Grip(1, 1.0f);
        r.For(2000);  // (held 2 s)
        const unsigned long long length = TapLength(r);
        Report("K3a", "the prompt's coming said, answerable", cameRight, "came %d, answerable %d", r.came, r.cameOut.answerable);
        Report("K3b", "the right grip squeezed: one tap of Fire, 120 ms (its frames), nothing before it", before == 0 && r.taps == 1 && r.began[1] == 1 &&
                   length >= knifeprompt::kTapMs && length <= knifeprompt::kTapMs + 2 * kStepMs,
               "taps %d (right %d), Fire down %llu ms, frames before %d", r.taps, r.began[1], length, before);
        Report("K3c", "seen by the game a frame on", r.seen == 1 && r.seenMs <= 2 * kStepMs && !r.unseen, "seen %d after %llu ms, unseen %d", r.seen,
               r.seenMs, r.unseen);
        Report("K3d", "held 2 s: no second tap (a fresh squeeze's, not taken as held)", r.taps == 1 && r.byHold == 0, "taps %d, by a held grip %d", r.taps,
               r.byHold);
        r.Grip(1, 0.0f);
        r.For(200);
        r.Grip(1, 1.0f);
        r.For(300);
        Report("K3e", "let go and squeezed again: a second tap", r.taps == 2, "taps %d", r.taps);
        r.in.prompt.targeted = false;
        r.Step();
        Report("K3f", "its going said, with the grips' taps", r.went == 1 && r.wentOut.wentEntity == Stab().entity && r.wentOut.wentTaps == 2 &&
                   r.wentOut.upMs > 2900, "went %d, taps %u, up %llu ms", r.went, r.wentOut.wentTaps, r.wentOut.upMs);
    }
    {
        // K4: the left grip alike; both grips the same frame: one tap.
        Run r;
        r.in.prompt = Stab();
        r.For(300);
        r.Grip(0, 0.9f);
        r.For(400);
        const bool left = r.taps == 1 && r.began[0] == 1;
        Run b;
        b.in.prompt = Stab();
        b.For(300);
        b.Grip(0, 1.0f), b.Grip(1, 1.0f);
        b.For(600);
        Report("K4a", "the left grip: the tap", left, "taps %d (left %d)", r.taps, r.began[0]);
        Report("K4b", "both grips squeezed the same frame: one tap", b.taps == 1, "taps %d", b.taps);
    }
}

void RowHeld() {
    {
        // K5: held 2 s before the prompt comes (the owner's way, 2026-11-19: a grip already held answers): one tap 0.15 s after it came, taken as it was
        // held; held on 1.5 s: no second; let go and squeezed: another, at once.
        Run r;
        r.Grip(1, 1.0f);
        r.For(2000);
        r.in.prompt = Stab();
        r.Step();
        const unsigned long long cameAt = r.now;
        r.For(1500);
        const unsigned long long after = r.firstTapAt >= cameAt ? r.firstTapAt - cameAt : 0;
        Report("K5a", "a grip held from before the prompt came: one tap 0.15 s after it came, taken as it was held", r.taps == 1 && r.byHold == 1 &&
                   after >= knifeprompt::kHeldSettleMs && after <= knifeprompt::kHeldSettleMs + 2 * kStepMs,
               "taps %d (held %d), %llu ms after it came", r.taps, r.byHold, after);
        Report("K5b", "... held on 1.5 s: no second tap", r.taps == 1, "taps %d", r.taps);
        r.Grip(1, 0.1f);
        r.For(100);
        const int before = r.taps;
        r.Grip(1, 1.0f);
        r.Step();
        Report("K5c", "let go and squeezed: another tap, at once (a fresh squeeze, not held)", before == 1 && r.taps == 2 && r.last.began && !r.last.byHold,
               "taps %d", r.taps);
        Run b;
        b.Grip(0, 1.0f), b.Grip(1, 1.0f);
        b.For(1000);
        b.in.prompt = Stab();
        b.For(1500);
        Report("K5d", "both grips held as the prompt comes: one tap", b.taps == 1 && b.byHold == 1, "taps %d", b.taps);
    }
    {
        // K6: a squeeze the very frame the prompt comes: at once; one begun 0.2 s before it, still held: taken as held, 0.15 s on.
        Run r;
        r.For(100);
        r.in.prompt = Stab();
        r.Grip(1, 1.0f);
        r.Step();
        Report("K6a", "a squeeze the very frame the prompt comes: its press at once", r.taps == 1 && r.last.fire && !r.last.byHold, "taps %d, Fire now %d",
               r.taps, r.last.fire);
        Run q;
        q.For(100);
        q.Grip(1, 1.0f);
        q.For(200);
        q.in.prompt = Stab();
        q.Step();
        const unsigned long long cameAt = q.now;
        const bool notYet = q.taps == 0;
        q.For(300);
        const unsigned long long after = q.firstTapAt >= cameAt ? q.firstTapAt - cameAt : 0;
        Report("K6b", "... a squeeze begun 0.2 s before it came, still held: taken as held, 0.15 s on", notYet && q.taps == 1 && q.byHold == 1 &&
                   after >= knifeprompt::kHeldSettleMs && after <= knifeprompt::kHeldSettleMs + 2 * kStepMs,
               "taps %d (held %d), %llu ms after it came", q.taps, q.byHold, after);
    }
}

void RowBars() {
    // K7: a gun up, and the weapon not known.
    {
        Run r;
        r.in.prompt = Stab();
        r.in.melee = Melee::kNone;
        r.For(300);
        r.Grip(1, 1.0f);
        r.For(500);
        Report("K7a", "the AKS-74u up: no tap, said (a squeeze never fires a gun)", r.taps == 0 && r.fireFrames == 0 && r.lastBar == Bar::kGun &&
                   r.came == 1 && !r.cameOut.answerable && r.cameOut.why == Bar::kGun,
               "taps %d, bar %s", r.taps, knifeprompt::BarWord(r.lastBar));
        Run t;
        t.in.prompt = TrainFire();
        t.in.melee = Melee::kNone;
        t.For(300);
        t.Grip(0, 1.0f);
        t.For(500);
        Report("K7b", "Semper Fidelis's prompt with the pistol up: no tap", t.taps == 0 && t.fireFrames == 0 && t.lastBar == Bar::kGun, "taps %d", t.taps);
        Run u;
        u.in.prompt = Stab();
        u.in.melee = Melee::kUnknown;
        u.For(300);
        u.Grip(1, 1.0f);
        u.For(500);
        Report("K7c", "the weapon not known: no tap, said", u.taps == 0 && u.lastBar == Bar::kUnknown, "taps %d, bar %s", u.taps,
               knifeprompt::BarWord(u.lastBar));
    }
    // K8: a quick-time key awaited, a fight, a squeeze a quick-time event took.
    {
        Run r;
        r.in.prompt = Stab();
        r.in.quickTime = true;
        r.For(300);
        r.Grip(1, 1.0f);
        r.For(300);
        const bool qt = r.taps == 0 && r.lastBar == Bar::kQuickTime;
        Run f;
        f.in.prompt = Stab();
        f.in.fight = true;
        f.For(300);
        f.Grip(0, 1.0f);
        f.For(300);
        Run o;
        o.in.prompt = Stab();
        o.For(300);
        o.Grip(1, 1.0f);
        o.in.owned[1] = true;
        o.For(300);
        Report("K8a", "a quick-time key awaited: no tap, said", qt, "taps %d, bar %s", r.taps, knifeprompt::BarWord(r.lastBar));
        Report("K8b", "a fist fight: no tap, said", f.taps == 0 && f.lastBar == Bar::kFight, "taps %d, bar %s", f.taps, knifeprompt::BarWord(f.lastBar));
        Report("K8c", "a squeeze a quick-time event took: no tap, said", o.taps == 0 && o.lastBar == Bar::kOwned, "taps %d, bar %s", o.taps,
               knifeprompt::BarWord(o.lastBar));
        o.in.owned[1] = false;
        o.For(300);
        Report("K8d", "... that squeeze stays spent once the event lets it be (let go first)", o.taps == 0, "taps %d", o.taps);
    }
    // K9: the trigger's own press; "knifeprompt 0".
    {
        Run r;
        r.in.prompt = Stab();
        r.For(300);
        r.in.triggerDown = true;
        r.Step();
        r.Grip(1, 1.0f);
        r.For(300);
        Report("K9a", "the trigger's own press at the prompt: said once; a squeeze over it presses nothing (the game has its Fire)",
               r.byTrigger == 1 && r.taps == 0 && r.lastBar == Bar::kTrigger, "trigger lines %d, taps %d, bar %s", r.byTrigger, r.taps,
               knifeprompt::BarWord(r.lastBar));
        r.in.triggerDown = false;
        r.For(100);
        r.in.triggerDown = true;
        r.For(100);
        Report("K9b", "... its next press at the same prompt not said again", r.byTrigger == 1, "trigger lines %d", r.byTrigger);
        Run off;
        off.in.prompt = Stab();
        off.in.on = false;
        off.For(300);
        off.Grip(1, 1.0f);
        off.For(300);
        Report("K9c", "\"knifeprompt 0\": no tap, said", off.taps == 0 && off.lastBar == Bar::kOff && !off.cameOut.answerable, "taps %d, bar %s", off.taps,
               knifeprompt::BarWord(off.lastBar));
    }
}

void RowEnds() {
    // K10: bf3 out of front mid-tap: up at once; the prompt going mid-tap: the tap runs its 120 ms; Stop.
    {
        Run r;
        r.in.prompt = Stab();
        r.For(300);
        r.Grip(1, 1.0f);
        r.Step();
        const bool down = r.last.fire;
        r.Step();
        r.in.front = false;
        r.Step();
        const bool upAtOnce = !r.last.fire;
        r.For(500);
        Report("K10a", "bf3 out of front mid-tap: up the same frame, nothing pressed while out", down && upAtOnce && r.fireFrames == 2 && r.taps == 1,
               "Fire frames %d, taps %d", r.fireFrames, r.taps);
        r.in.front = true;
        r.For(300);
        Report("K10b", "... back in front with the grip still held, the prompt still up: taken as held, one more tap (the first was cut short)",
               r.taps == 2 && r.byHold == 1 && r.came == 2, "taps %d (held %d), came %d", r.taps, r.byHold, r.came);
    }
    {
        Run r;
        r.in.prompt = Stab();
        r.For(300);
        r.Grip(1, 1.0f);
        r.Step();
        r.in.prompt.uses = 1;  // (its use made: used up, then gone)
        r.Step();
        r.in.prompt.targeted = false;
        r.For(300);
        Report("K10c", "the prompt used and gone mid-tap: the tap runs its 120 ms", r.taps == 1 && TapLength(r) >= knifeprompt::kTapMs &&
                   TapLength(r) <= knifeprompt::kTapMs + 2 * kStepMs && r.went == 1,
               "Fire down %llu ms, went %d", TapLength(r), r.went);
    }
    {
        Run r;
        r.in.prompt = Stab();
        r.For(300);
        r.Grip(1, 1.0f);
        r.Step();
        knifeprompt::Stop(r.s, r.now);
        const unsigned long long stopAt = r.now;
        r.Step();
        const bool up = !r.last.fire;
        r.For(300);
        const unsigned long long after = r.lastTapAt >= stopAt ? r.lastTapAt - stopAt : 0;
        Report("K10d", "Stop: the tap up at once; the grip still held after it taken as held, 0.15 s on, once",
               up && r.taps == 2 && r.byHold == 1 && after >= knifeprompt::kHeldSettleMs && after <= knifeprompt::kHeldSettleMs + 3 * kStepMs,
               "Fire after Stop %d, taps %d (held %d), the second %llu ms after Stop", up ? 0 : 1, r.taps, r.byHold, after);
    }
}

void RowInput() {
    // K11: the game's input never showing the Fire; never read; a Fire already down as the tap begins.
    {
        Run r;
        r.gameShows = false;
        r.in.prompt = Stab();
        r.For(300);
        r.Grip(1, 1.0f);
        r.For(800);
        Report("K11a", "the game's input never shows the tap's Fire: not seen, said once after 0.5 s", r.taps == 1 && r.unseen == 1 && r.seen == 0,
               "unseen %d, seen %d", r.unseen, r.seen);
        Run q;
        q.readable = false;
        q.in.prompt = Stab();
        q.For(300);
        q.Grip(1, 1.0f);
        q.For(800);
        Report("K11b", "the game's input never read: said so (no telling)", q.taps == 1 && q.unread == 1 && q.unseen == 0, "unread %d, unseen %d", q.unread,
               q.unseen);
        Run d;
        d.realFire = true;  // (a real mouse's Fire held: shown as the tap begins, and after)
        d.in.prompt = Stab();
        d.For(300);
        d.Grip(1, 1.0f);
        d.Step();
        d.realFire = false;
        d.For(800);
        Report("K11c", "a Fire already down as the tap begins: not taken for the tap's (no telling: not seen)", d.taps == 1 && d.seen == 0 && d.unseen == 1,
               "seen %d, unseen %d", d.seen, d.unseen);
        Run l;
        l.lag = 3;
        l.in.prompt = Stab();
        l.For(300);
        l.Grip(1, 1.0f);
        l.For(600);
        Report("K11d", "the game's input three frames behind: seen, its delay said", l.seen == 1 && l.seenMs >= 2 * kStepMs && l.seenMs <= 4 * kStepMs,
               "seen after %llu ms", l.seenMs);
    }
}

void RowRead() {
    // K12: a grip not read or not a number; read again while held; the clock going back.
    {
        Run r;
        r.in.prompt = Stab();
        r.For(300);
        r.in.read[1] = false;
        r.Grip(1, 1.0f);
        r.For(300);
        const bool none = r.taps == 0;
        r.in.read[1] = true;  // (read again, still held: as held)
        r.For(300);
        const bool asHeld = r.taps == 1 && r.byHold == 1;
        r.Grip(1, 0.0f);
        r.For(100);
        r.Grip(1, 1.0f);
        r.For(300);
        Report("K12a", "a grip not read: nothing; read again while held: taken as held, one tap; let go and squeezed: another", none && asHeld && r.taps == 2,
               "taps %d (held %d)", r.taps, r.byHold);
        Run n;
        n.in.prompt = Stab();
        n.For(300);
        n.Grip(1, kNaN);
        n.For(300);
        Report("K12b", "a grip not a number: nothing", n.taps == 0 && n.fireFrames == 0, "taps %d", n.taps);
        Run c;
        c.in.prompt = Stab();
        c.For(300);
        c.Grip(1, 1.0f);
        c.Step();
        c.now -= 5000;  // (the clock goes back mid-tap)
        c.Step();
        c.For(300);
        Report("K12c", "the clock going back mid-tap: the key up at once, never stuck down", !c.sent.empty() && !c.sent.back() && c.fireFrames <= 2,
               "Fire frames %d", c.fireFrames);
    }
}

void RowTest() {
    // K13: the test's grip (input.cpp's KnifeTestGrip): TestSqueezed and TestHeld through Step.
    {
        Run r;
        knifeprompt::TestGrip t;
        const unsigned long long until = r.now + 60000;
        r.in.prompt.targeted = false;
        for (int i = 0; i < 40; ++i) {  // (no prompt: let go)
            r.in.nowMs = r.now + kStepMs;
            r.in.squeeze[0] = knifeprompt::TestSqueezed(t, knifeprompt::Live(r.in), r.in.nowMs, until) ? 1.0f : 0.0f;
            r.Step();
        }
        r.in.prompt = Stab();
        for (int i = 0; i < 100; ++i) {
            r.in.nowMs = r.now + kStepMs;
            r.in.squeeze[0] = knifeprompt::TestSqueezed(t, knifeprompt::Live(r.in), r.in.nowMs, until) ? 1.0f : 0.0f;
            r.Step();
        }
        Report("K13a", "\"knifetest\": the test grip let go 0.3 s after the prompt, then squeezed: one tap", r.taps == 1 && r.began[0] == 1, "taps %d", r.taps);
        Run h;
        const unsigned long long from = h.now + 300, end = h.now + 60000;
        for (int i = 0; i < 100; ++i) {  // (held from 0.3 s on, no prompt yet)
            h.in.squeeze[0] = knifeprompt::TestHeld(h.now + kStepMs, from, end) ? 1.0f : 0.0f;
            h.Step();
        }
        h.in.prompt = Stab();
        for (int i = 0; i < 100; ++i) {
            h.in.squeeze[0] = knifeprompt::TestHeld(h.now + kStepMs, from, end) ? 1.0f : 0.0f;
            h.Step();
        }
        Report("K13b", "\"knifetest held\": a prompt that comes after it: one tap 0.15 s on, taken as held, and no second", h.taps == 1 && h.byHold == 1,
               "taps %d (held %d)", h.taps, h.byHold);
    }
}

void RowStories() {
    {
        // K14a: Uprising: the knife kit (slot 0, the knife), the bazaar door's prompt (E) is no prompt on Fire; the stab's prompt comes at 1.5 m as the
        // player walks up behind the guard (the zone's 4 s running from its edge), the grip squeezed 1.2 s in: the tap, the game's use (1 of 1), the prompt
        // gone with the scene's first frames.
        Run r;
        r.in.prompt = Stab();
        r.in.prompt.action = 35;  // (the door's prompt on interact, first)
        r.For(1000);
        const bool doorNothing = r.came == 0 && r.taps == 0;
        r.in.prompt.targeted = false;
        r.For(3000);  // (the door's scene, then walking in)
        r.in.prompt = Stab();
        r.For(1200);
        r.Grip(1, 1.0f);
        r.For(50);
        r.in.prompt.uses = 1;
        r.Step();
        r.in.prompt.targeted = false;
        r.For(500);
        Report("K14a", "Uprising's door, then the stab by the grip 1.2 s into its window: one tap, its use made, the prompt gone", doorNothing &&
                   r.taps == 1 && r.seen == 1 && r.went == 1 && r.wentOut.wentTaps == 1 && r.wentOut.upMs < 4000,
               "door said %d, taps %d, seen %d, up %llu ms", doorNothing ? 0 : 1, r.taps, r.seen, r.wentOut.upMs);
    }
    {
        // K14b: Night Shift: the M40A5 up, the stealth kill's prompt opening as the knife is forced 0.5 s after (the trigger 0.5 s before: here the
        // prompt first with the gun, as a frame order might give it): a squeeze with the M40A5 up presses nothing; held on as the knife comes up: taken as
        // held, the tap 0.15 s on; let go and squeezed: another.
        Run r;
        r.in.melee = Melee::kNone;
        r.in.prompt = StealthKill();
        r.For(200);
        r.Grip(1, 1.0f);
        r.For(200);
        const bool gunNothing = r.taps == 0 && r.lastBar == Bar::kGun;
        r.in.melee = Melee::kKnife;
        r.Step();
        const unsigned long long knifeAt = r.now;
        r.For(300);
        const unsigned long long after = r.firstTapAt >= knifeAt ? r.firstTapAt - knifeAt : 0;
        const bool heldTap = r.taps == 1 && r.byHold == 1 && after >= knifeprompt::kHeldSettleMs && after <= knifeprompt::kHeldSettleMs + 2 * kStepMs;
        r.Grip(1, 0.0f);
        r.For(100);
        r.Grip(1, 1.0f);
        r.For(300);
        Report("K14b", "Night Shift: a squeeze with the M40A5 up nothing; held on as the knife comes: the tap 0.15 s on; let go and squeezed: another",
               gunNothing && heldTap && r.taps == 2, "taps %d (held %d), %llu ms after the knife, bar before %s", r.taps, r.byHold, after,
               gunNothing ? "the gun's" : "other");
    }
}

// ---- S: B's slot keys ----
struct Kit {
    slotkeys::Kind kind[slotkeys::kSlots] = {};
};
Kit KitOf(std::initializer_list<std::pair<int, const char*>> slots) {
    Kit k;
    for (const auto& s : slots)
        k.kind[s.first] = slotkeys::KindOf(true, s.second);
    return k;
}
struct Bee {
    slotkeys::State s;
    slotkeys::In in;
    unsigned long long now = 5000000;
    // (B held's claymore rules as they'll be once its key is measured: S3-S8 run them so; S10 the default, unmeasured, sends nothing.)
    Bee(const Kit& k, int gameSlot, bool claymoreMeasured = true) {
        in.on = true, in.read = true;
        for (int i = 0; i < slotkeys::kSlots; ++i)
            in.kind[i] = k.kind[i];
        in.gameSlot = gameSlot;
        in.claymoreMeasured = claymoreMeasured;
    }
    slotkeys::Out Frame(bool b, unsigned long long dt = kStepMs) {
        now += dt;
        in.nowMs = now;
        in.b = b;
        return slotkeys::Step(s, in);
    }
    // A press of B held ms, then let go: what it gave (the frame's Out with a tap or a hold).
    slotkeys::Out Press(unsigned long long ms) {
        slotkeys::Out got;
        int acts = 0;
        const unsigned long long until = now + ms;
        while (now + kStepMs <= until) {
            const slotkeys::Out o = Frame(true);
            if (o.tap || o.hold)
                got = o, ++acts;
        }
        for (int i = 0; i < 3; ++i) {
            const slotkeys::Out o = Frame(false);
            if (o.tap || o.hold)
                got = o, ++acts;
        }
        actions = acts;
        return got;
    }
    int actions = 0;
};

void RowSlotNames() {
    using slotkeys::Kind;
    Report("S1a", "the knife, the machete, the claymore by their blueprints", slotkeys::KindOf(true, "Weapons/Knife/Knife") == Kind::kKnife &&
               slotkeys::KindOf(true, "Weapons/Machete/Machete") == Kind::kMachete &&
               slotkeys::KindOf(true, "Weapons/Gadgets/Claymore/Claymore") == Kind::kClaymore,
           "Knife, Machete, Claymore");
    Report("S1b", "a gun, the cuffs, a carried slot whose name wasn't read: another; an empty slot: nothing",
           slotkeys::KindOf(true, "Weapons/AKS74u/AKS74u") == Kind::kOther && slotkeys::KindOf(true, "Weapons/Handcuffs/Handcuff") == Kind::kOther &&
               slotkeys::KindOf(true, "") == Kind::kOther && slotkeys::KindOf(false, "Weapons/Knife/Knife") == Kind::kNone,
           "AKS-74u, Handcuff, \"\", not carried");
    const recoilguns::Row* claymore = recoilguns::ByName("Weapons/Gadgets/Claymore/Claymore");
    Report("S1c", "the guns' table's claymore row is that blueprint (the game's data)",
           claymore && slotkeys::KindOf(true, claymore->blueprint) == Kind::kClaymore && claymore->kind == recoil::Kind::kNone, "%s %s",
           claymore ? claymore->name : "none", claymore ? claymore->blueprint : "");
}

void RowSlotKeys() {
    Report("S2a", "slot 0 key 1 (scan 0x02), 1 key 2 (0x03), 4 key 3 (0x04), 5 key 4 (0x05), 7 key 6 (0x07)",
           slotkeys::KeyOfSlot(0) == 1 && slotkeys::KeyOfSlot(1) == 2 && slotkeys::KeyOfSlot(4) == 3 && slotkeys::KeyOfSlot(5) == 4 &&
               slotkeys::KeyOfSlot(7) == 6 && slotkeys::ScanOfKey(1) == 0x02 && slotkeys::ScanOfKey(2) == 0x03 && slotkeys::ScanOfKey(3) == 0x04 &&
               slotkeys::ScanOfKey(4) == 0x05 && slotkeys::ScanOfKey(6) == 0x07,
           "keys %d %d %d %d %d", slotkeys::KeyOfSlot(0), slotkeys::KeyOfSlot(1), slotkeys::KeyOfSlot(4), slotkeys::KeyOfSlot(5), slotkeys::KeyOfSlot(7));
    Report("S2b", "no key for slots 2, 3, 6, 8, 9 (the M320's, the grenades': theirs are other ways)",
           !slotkeys::KeyOfSlot(2) && !slotkeys::KeyOfSlot(3) && !slotkeys::KeyOfSlot(6) && !slotkeys::KeyOfSlot(8) && !slotkeys::KeyOfSlot(9) &&
               !slotkeys::ScanOfKey(5) && !slotkeys::ScanOfKey(0),
           "none");
}

void RowSlotStories() {
    using slotkeys::Kind;
    using slotkeys::Why;
    {
        // S3: Uprising after the stab (UsHumanSpSoldier_SP_Earthquake2_Silenced: 0 AKS-74u, 6 M67, 7 knife), the AKS-74u up.
        const Kit kit = KitOf({{0, "Weapons/AKS74u/AKS74u"}, {6, "Weapons/M67/M67"}, {7, "Weapons/Knife/Knife"}});
        Bee b(kit, 0);
        b.Frame(false);
        const slotkeys::Out out = b.Press(150);
        Report("S3a", "Uprising after the stab: B tapped, the knife (slot 7, key 6)", b.actions == 1 && out.tap && out.key == 6 && out.slot == 7 &&
                   out.kind == Kind::kKnife && !out.toGun,
               "key %d, slot %d", out.key, out.slot);
        b.in.gameSlot = 7;
        b.Frame(false);
        const slotkeys::Out back = b.Press(150);
        Report("S3b", "... tapped again with the knife up: the AKS-74u back (slot 0, key 1)", back.tap && back.toGun && back.key == 1 && back.slot == 0 &&
                   back.from == Kind::kKnife,
               "key %d, slot %d, toGun %d", back.key, back.slot, back.toGun);
        // Before the stab (UsHumanSpSoldier_SP_Earthquake2_Knife, PlayerUnarmed: the knife alone, in slot 0).
        const Kit knifeKit = KitOf({{0, "Weapons/Knife/Knife"}});
        Bee k(knifeKit, 0);
        k.Frame(false);
        const slotkeys::Out none = k.Press(150);
        Report("S3c", "before the stab (the knife alone in slot 0): B tapped, nothing to go back to, said", none.tap && none.key == 0 &&
                   none.why == Why::kNothingBack,
               "why %s", slotkeys::WhyWord(none.why));
        const slotkeys::Out noClay = k.Press(800);
        Report("S3d", "... B held: no claymore, said", noClay.hold && noClay.key == 0 && noClay.why == Why::kNoClaymore, "why %s",
               slotkeys::WhyWord(noClay.why));
    }
    {
        // S4: Night Shift (0 M40A5, 1 MP7, 7 knife; the mall defence's kit adds the claymore in slot 4 and selects it).
        Kit kit = KitOf({{0, "Weapons/M40A5/M40A5"}, {1, "Weapons/MP7/MP7"}, {7, "Weapons/Knife/Knife"}});
        Bee b(kit, 0);
        b.Frame(false);  // (the M40A5 up: the gun before)
        b.in.kind[4] = Kind::kClaymore;
        b.in.gameSlot = 4;  // (the kit selects it)
        b.Frame(false);
        const slotkeys::Out back = b.Press(800);
        Report("S4a", "the claymore up: B held 0.7 s, the M40A5 back (slot 0, key 1)", back.hold && back.toGun && back.slot == 0 && back.key == 1 &&
                   back.from == Kind::kClaymore,
               "key %d, slot %d", back.key, back.slot);
        b.in.gameSlot = 0;
        b.Frame(false);
        const slotkeys::Out clay = b.Press(800);
        Report("S4b", "... B held again: the claymore (slot 4, key 3)", clay.hold && clay.key == 3 && clay.slot == 4 && clay.kind == Kind::kClaymore,
               "key %d, slot %d", clay.key, clay.slot);
        b.in.gameSlot = 4;
        b.Frame(false);
        const slotkeys::Out knife = b.Press(150);
        Report("S4c", "... the claymore up, B tapped: the knife (key 6)", knife.tap && knife.key == 6 && knife.slot == 7, "key %d", knife.key);
        b.in.gameSlot = 7;
        b.Frame(false);
        const slotkeys::Out gun = b.Press(150);
        Report("S4d", "... the knife up, B tapped: the M40A5 the claymore came from (slot 0, key 1)", gun.tap && gun.toGun && gun.slot == 0 && gun.key == 1,
               "key %d, slot %d", gun.key, gun.slot);
    }
    {
        // S5: Rock and a Hard Place (0 M416, 2 M320, 5 SMAW, 6 M67, 7 knife); a claymore beside a gadget in slot 2 or 3; the cuffs in slot 7.
        const Kit rock = KitOf({{0, "Weapons/M416/M416"}, {2, "Weapons/Gadgets/M320/M320"}, {5, "Weapons/SMAW/SMAW"}, {6, "Weapons/M67/M67"},
                                {7, "Weapons/Knife/Knife"}});
        Bee b(rock, 0);
        b.Frame(false);
        const slotkeys::Out clay = b.Press(800);
        const slotkeys::Out knife = b.Press(150);
        Report("S5a", "Rock and a Hard Place: B held no claymore; B tapped the knife", clay.why == Why::kNoClaymore && knife.key == 6, "held %s, tapped key %d",
               slotkeys::WhyWord(clay.why), knife.key);
        Kit both = rock;
        both.kind[4] = Kind::kClaymore;
        Bee c(both, 0);
        c.Frame(false);
        const slotkeys::Out too = c.Press(800);
        Kit three = KitOf({{0, "Weapons/M416/M416"}, {3, "Weapons/Gadgets/M26MASS/M26MASS"}, {4, "Weapons/Gadgets/Claymore/Claymore"}});
        Bee d(three, 0);
        d.Frame(false);
        const slotkeys::Out too3 = d.Press(800);
        Report("S5b", "a claymore beside a gadget in slot 2 or 3: key 3 refused (it raises the static gadget too)", too.key == 0 && too.why == Why::kGadgetToo &&
                   too3.key == 0 && too3.why == Why::kGadgetToo,
               "%s; %s", slotkeys::WhyWord(too.why), slotkeys::WhyWord(too3.why));
        const Kit finale = KitOf({{0, "Weapons/AKS74u/AKS74u"}, {7, "Weapons/Handcuffs/Handcuff"}});
        Bee e(finale, 0);
        e.Frame(false);
        const slotkeys::Out cuffs = e.Press(150);
        Report("S5c", "The Great Destroyer's cuffs in slot 7: B tapped, no key (no knife)", cuffs.key == 0 && cuffs.why == Why::kNoKnife, "why %s",
               slotkeys::WhyWord(cuffs.why));
    }
}

void RowSlotRefusals() {
    using slotkeys::Why;
    const Kit kit = KitOf({{0, "Weapons/AKS74u/AKS74u"}, {7, "Weapons/Knife/Knife"}});
    struct Case {
        const char* what;
        void (*set)(slotkeys::In&);
        Why why;
    };
    const Case cases[] = {
        {"a scripted moment", [](slotkeys::In& in) { in.scripted = true; }, Why::kScripted},
        {"a fist fight", [](slotkeys::In& in) { in.fight = true; }, Why::kFight},
        {"a pick's key still down", [](slotkeys::In& in) { in.busy = true; }, Why::kBusy},
        {"the gun on the ground", [](slotkeys::In& in) { in.rifleLies = true; }, Why::kRifleLies},
        {"the game's weapon not known", [](slotkeys::In& in) { in.gameSlot = -1; }, Why::kUnknown},
        {"\"slotkeys 0\"", [](slotkeys::In& in) { in.on = false; }, Why::kOff},
    };
    int good = 0;
    char said[512] = "";
    size_t at = 0;
    for (const Case& c : cases) {
        Bee b(kit, 0);
        c.set(b.in);
        const slotkeys::Out tap = b.Press(150);
        const slotkeys::Out hold = b.Press(800);
        const bool ok = tap.tap && tap.key == 0 && tap.why == c.why && hold.hold && hold.key == 0 && hold.why == c.why;
        good += ok;
        at += static_cast<size_t>(std::snprintf(said + at, sizeof(said) - at, "%s%s %s", at ? "; " : "", c.what, ok ? "ok" : "WRONG"));
        if (at >= sizeof(said))
            at = sizeof(said) - 1;
    }
    Report("S6", "nothing sent in a scripted moment, a fight, a pick's key still down, the gun on the ground, the weapon not known, \"slotkeys 0\"",
           good == static_cast<int>(sizeof(cases) / sizeof(cases[0])), "%s", said);
}

void RowSlotTiming() {
    const Kit kit = KitOf({{0, "Weapons/AKS74u/AKS74u"}, {4, "Weapons/Gadgets/Claymore/Claymore"}, {7, "Weapons/Knife/Knife"}});
    {
        Bee b(kit, 0);
        b.Frame(false);
        const slotkeys::Out t = b.Press(650);  // (let go before 0.7 s: a tap)
        const int tapActs = b.actions;
        const slotkeys::Out h = b.Press(1500);  // (held 1.5 s: one hold, at 0.7 s, and no tap on its let-go)
        Report("S7a", "let go at 0.65 s: a tap; held 1.5 s: one hold, no tap at its let-go", t.tap && tapActs == 1 && h.hold && b.actions == 1,
               "tap %d (%d), hold %d (%d actions)", t.tap, tapActs, h.hold, b.actions);
        // The hold's moment: at 0.7 s while still down.
        Bee c(kit, 0);
        c.Frame(false);
        unsigned long long heldAt = 0;
        const unsigned long long from = c.now;
        c.Frame(true);
        for (int i = 0; i < 100; ++i)
            if (c.Frame(true).hold) {
                heldAt = c.now - from;
                break;
            }
        Report("S7b", "the hold at 0.7 s while B is still down", heldAt >= slotkeys::kHoldMs && heldAt <= slotkeys::kHoldMs + 2 * kStepMs, "at %llu ms", heldAt);
    }
    {
        Bee b(kit, 0);
        b.Frame(false);
        b.Frame(true);
        b.Frame(true);
        b.in.read = false;  // (the controller asleep mid-press)
        const slotkeys::Out lost = b.Frame(false);
        b.in.read = true;
        const slotkeys::Out after = b.Frame(false);
        Report("S7c", "B not read mid-press: no tap (a press not seen ending)", !lost.tap && !lost.hold && !after.tap, "tap %d %d", lost.tap, after.tap);
        b.Frame(true);
        b.now -= 10000;  // (the clock goes back mid-press)
        int acts = 0;
        for (int i = 0; i < 20; ++i) {
            const slotkeys::Out o = b.Frame(true);
            acts += o.tap || o.hold;
        }
        Report("S7d", "a clock going back mid-press: counted from then, no hold before 0.7 s", acts == 0, "actions %d", acts);
    }
}

void RowSlotBack() {
    using slotkeys::Kind;
    {
        // S8a: from slot 1 (the MP7) the knife, then back to slot 1, not 0.
        const Kit kit = KitOf({{0, "Weapons/M40A5/M40A5"}, {1, "Weapons/MP7/MP7"}, {7, "Weapons/Knife/Knife"}});
        Bee b(kit, 1);
        b.Frame(false);
        const slotkeys::Out k = b.Press(150);
        b.in.gameSlot = 7;
        b.Frame(false);
        const slotkeys::Out back = b.Press(150);
        Report("S8a", "from the MP7 (slot 1) the knife, and back to the MP7 (key 2)", k.key == 6 && back.toGun && back.slot == 1 && back.key == 2,
               "back slot %d, key %d", back.slot, back.key);
    }
    {
        // S8b: from the grenade in the hand (slot 6: no key) the knife, back to slot 0.
        const Kit kit = KitOf({{0, "Weapons/M416/M416"}, {6, "Weapons/M67/M67"}, {7, "Weapons/Knife/Knife"}});
        Bee b(kit, 6);
        b.Frame(false);
        b.Press(150);
        b.in.gameSlot = 7;
        b.Frame(false);
        const slotkeys::Out back = b.Press(150);
        Report("S8b", "from a grenade (slot 6, no key) the knife, back to the M416 (slot 0)", back.toGun && back.slot == 0 && back.key == 1, "back slot %d",
               back.slot);
    }
}

// S9: input.cpp binds the right hand's B to the crouch's action (B's own mapping, slotkeys' press) in each controller's profile, and nothing else.
void RowBindings() {
    std::string text;
    if (!SlurpSource("src\\input.cpp", text)) {
        Report("S9", "B bound on every controller (src\\input.cpp)", false, "src\\input.cpp not found beside the build folder nor in the working folder");
        return;
    }
    int crouch = 0, other = 0;
    const char* const kB = "\"/user/hand/right/input/b/click\"";
    for (size_t at = text.find(kB); at != std::string::npos; at = text.find(kB, at + 1)) {
        const size_t open = text.rfind('{', at);
        const std::string binding = open != std::string::npos ? text.substr(open, at - open) : std::string();
        if (binding.find("g_crouch") != std::string::npos)
            ++crouch;
        else
            ++other;
    }
    const bool index = text.find("valve/index_controller") != std::string::npos, touch = text.find("oculus/touch_controller") != std::string::npos,
               frame = text.find("valve/frame_controller") != std::string::npos;
    const bool read = text.find("SlotKeysStep(down)") != std::string::npos;
    // The other controllers with A/B on the right (src/xrprofiles.h: the HP Reverb G2, the Vive Cosmos and Focus 3, the Pico 4) take the Touch's layout,
    // B the crouch's action too; the Vive's wands and Windows Mixed Reality's have no B (no knife or claymore key there: their few buttons).
    std::string profiles;
    SlurpSource("src\\xrprofiles.h", profiles);
    const size_t layout = profiles.find("#define XRPROFILES_TOUCH_LAYOUT");
    const size_t layoutEnd = layout != std::string::npos ? profiles.find("constexpr Profile kProfiles[]", layout) : std::string::npos;
    const bool others = layoutEnd != std::string::npos &&
                        profiles.substr(layout, layoutEnd - layout).find("{kCrouch, \"/user/hand/right/input/b/click\"}") != std::string::npos;
    Report("S9", "B (the right hand's) bound to its own mapping on the Index, Touch (Quest 3 and 2) and Frame profiles and the Touch's layout of the "
                 "other controllers, read for the slot keys",
           crouch == 3 && other == 0 && index && touch && frame && read && others, "bindings %d (other actions %d), profiles %d %d %d, the others' layout %d, "
           "read %d", crouch, other, index, touch, frame, others, read);
}

// ---- K15, K16: the knife in the hand's numbers (src/kniferows.h) ----
int g_skipped = 0;

float HalfOf(uint16_t h) {
    const int sign = (h >> 15) & 1, exponent = (h >> 10) & 0x1F, mantissa = h & 0x3FF;
    const float v = exponent == 0 ? std::ldexp(static_cast<float>(mantissa) / 1024.0f, -14)
                                  : std::ldexp(1.0f + static_cast<float>(mantissa) / 1024.0f, exponent - 15);
    return sign ? -v : v;
}

bool SlurpFile(const std::string& path, std::string& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    out.clear();
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        out.append(buffer, n);
    std::fclose(f);
    return true;
}

// A dump's section (gamesounds --mesh, as weapon.txt "dump" writes one): its draw line's numbers and the vertices its indices use, positions as three
// halves at +0 of each vertex (as tools\meshdump.h reads them).
struct Section {
    bool read = false;
    int count = -1, start = -1, stride = 0, offset = 0;
    std::vector<std::array<float, 3>> points;
};

Section ReadSection(const char* folder, int count, int start) {
    Section s;
    const std::string base = std::string("build\\") + folder + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
    std::string text, vb, ib;
    if (!SlurpFile(base + "dump.txt", text) || !SlurpFile(base + "vb0.bin", vb) || !SlurpFile(base + "ib.bin", ib))
        return s;
    int baseVertex = 0;
    if (std::sscanf(text.c_str(), "draw %d %d %d", &s.count, &s.start, &baseVertex) != 3)
        return s;
    const size_t vbLine = text.find("vb 0 stride ");
    if (vbLine == std::string::npos || std::sscanf(text.c_str() + vbLine, "vb 0 stride %d offset %d", &s.stride, &s.offset) != 2 || s.stride < 6)
        return s;
    std::vector<bool> used;
    for (int i = 0; i < s.count; ++i) {
        const size_t at = 2 * static_cast<size_t>(s.start + i);
        if (at + 2 > ib.size())
            return s;
        const int v = static_cast<int>(static_cast<uint8_t>(ib[at]) | (static_cast<uint8_t>(ib[at + 1]) << 8)) + baseVertex;
        if (v < 0)
            return s;
        if (static_cast<size_t>(v) >= used.size())
            used.resize(static_cast<size_t>(v) + 1, false);
        used[static_cast<size_t>(v)] = true;
    }
    for (size_t v = 0; v < used.size(); ++v) {
        if (!used[v])
            continue;
        const size_t at = static_cast<size_t>(s.offset) + v * static_cast<size_t>(s.stride);
        if (at + 6 > vb.size())
            return s;
        std::array<float, 3> p;
        for (int k = 0; k < 3; ++k)
            p[k] = HalfOf(static_cast<uint16_t>(static_cast<uint8_t>(vb[at + 2 * k]) | (static_cast<uint8_t>(vb[at + 2 * k + 1]) << 8)));
        s.points.push_back(p);
    }
    s.read = true;
    return s;
}

// K15: every number of kniferows.h's meshes measured again from the dumps in build\knife, build\machete, build\claymore (made by gamesounds --mesh, as
// the header says); without them each mesh's check is skipped, never passed.
void RowMeshes() {
    constexpr float kClose = 0.0005f;  // m: the header's numbers are the dumps' to 0.1 mm, the halves' own steps under 0.25 mm here
    for (const kniferows::Mesh* m : kniferows::kMeshes) {
        const Section colour = ReadSection(m->folder, m->colourCount, m->colourStart);
        const Section depth = ReadSection(m->folder, m->depthCount, m->depthStart);
        char what[160];
        std::snprintf(what, sizeof(what), "%s against its dumps (build\\%s)", m->name, m->folder);
        if (!colour.read || !depth.read) {
            ++g_skipped;
            std::printf("K15  SKIP %s | no dumps: build\\gamesounds.exe --mesh %s --out build\\%s\n", what, m->name, m->folder);
            continue;
        }
        float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f}, guardLo = 1e9f, guardHi = -1e9f;
        for (const auto& p : colour.points) {
            for (int k = 0; k < 3; ++k)
                lo[k] = std::min(lo[k], p[k]), hi[k] = std::max(hi[k], p[k]);
            if (m->guardAxis >= 0 && std::fabs(p[static_cast<size_t>(m->guardAxis)]) > m->guardBeyond)
                guardLo = std::min(guardLo, p[1]), guardHi = std::max(guardHi, p[1]);
        }
        bool box = true;
        for (int k = 0; k < 3; ++k)
            box = box && std::fabs(lo[k] - m->lo[k]) < kClose && std::fabs(hi[k] - m->hi[k]) < kClose;
        const bool guard = !m->blade || (std::fabs(guardLo - m->guard[0]) < kClose && std::fabs(guardHi - m->guard[1]) < kClose);
        const bool counts = colour.count == m->colourCount && colour.start == m->colourStart && depth.count == m->depthCount &&
                            depth.start == m->depthStart && static_cast<int>(colour.points.size()) == m->colourVertices &&
                            static_cast<int>(depth.points.size()) == m->depthVertices && colour.stride == 48 && depth.stride == 16;
        bool tags = true;  // (the knife's dog tags and their chain: two more sections of its own)
        if (m == &kniferows::kKnife)
            tags = ReadSection(m->folder, 1620, 4380).points.size() == 398 && ReadSection(m->folder, 300, 6000).points.size() == 104;
        Report("K15", what, box && guard && counts && tags,
               "sections %d from %d (%zu vertices of %d bytes) and %d from %d (%zu of %d); box x %.4f..%.4f y %.4f..%.4f z %.4f..%.4f; guard y %.4f..%.4f "
               "(beyond %.3f m on %c); tags %d",
               colour.count, colour.start, colour.points.size(), colour.stride, depth.count, depth.start, depth.points.size(), depth.stride, lo[0], hi[0],
               lo[1], hi[1], lo[2], hi[2], m->guardAxis >= 0 ? guardLo : 0.0f, m->guardAxis >= 0 ? guardHi : 0.0f, m->guardBeyond,
               m->guardAxis == 0 ? 'x' : m->guardAxis == 2 ? 'z' : '-', tags);
    }
}

// K16: the header itself: a blade's tip, guard, grip and pommel in their order along y, the grip from the guard's back to the pommel; every row with
// where it comes from; the draws, the frame bone and the slash measured (Uprising's run, 2026-12-02), the body's place decided (the owner, 2026-11-30: the
// left hip); the game's own hand on its grip (tied to kniferows.h's hold row) and the swing's speed owed till their sessions fill them in. It holds as
// shipped AND after those fill-ins (the review of 2026-12-02: pinned to the shipped state, the measuring session's own rebuild failed it): the rows owed
// counted as they stand, Missing() the hand's row while owed, then the swing's, Ready() only with none. input.cpp's line as the knife first comes up
// names the row that gates the knife in the hand (the hold row) and the mode, never Missing()'s first row.
void RowOwed() {
    using kniferows::kOwed;
    bool order = true;
    for (const kniferows::Mesh* m : kniferows::kMeshes) {
        if (!m->blade)
            continue;
        order = order && m->lo[1] < m->guard[0] && m->guard[0] < m->guard[1] && m->grip[0] == m->guard[1] && m->grip[1] == m->hi[1] &&
                m->guard[1] - m->lo[1] > 0.15f && m->grip[1] - m->grip[0] > 0.10f;  // (a blade longer than 15 cm, a grip longer than 10 cm)
    }
    int unmeasured = 0, sourced = 0;
    for (const kniferows::Owed& o : kOwed) {
        unmeasured += !o.measured;
        sourced += o.what && o.what[0] && o.from && o.from[0];
    }
    const bool place = kOwed[kniferows::kOwedPlace].measured && std::strstr(kOwed[kniferows::kOwedPlace].from, "left hip") != nullptr;
    const bool swing = std::strstr(kOwed[kniferows::kOwedSwing].what, "swing") != nullptr;
    const bool handOwed = !(kniferows::kHold.measured && kniferows::kHold.path), swingOwed = !kOwed[kniferows::kOwedSwing].measured;
    // (The game's own hand on the grip is kniferows.h's hold row: measured once kHold's rest is measured and its slash's path recorded.)
    const bool hand = kOwed[kniferows::kOwedHand].measured == !handOwed && kOwed[0].measured && kOwed[1].measured && kOwed[3].measured;
    const kniferows::Owed* first = handOwed ? &kOwed[kniferows::kOwedHand] : swingOwed ? &kOwed[kniferows::kOwedSwing] : nullptr;
    const bool rows = unmeasured == (handOwed ? 1 : 0) + (swingOwed ? 1 : 0) && kniferows::Missing() == first && kniferows::Ready() == (first == nullptr);
    std::string input;
    const bool read = SlurpSource("src\\input.cpp", input);
    input.erase(std::remove(input.begin(), input.end(), '\r'), input.end());  // (CR LF in a working tree: the function's end is "\n}\n")
    const size_t sayAt = input.find("void KnifeSay(const knifeprompt::Out& o, const knifeprompt::In& in) {");
    const size_t sayEnd = sayAt == std::string::npos ? std::string::npos : input.find("\n}\n", sayAt);
    const std::string say = sayEnd == std::string::npos ? std::string() : input.substr(sayAt, sayEnd - sayAt);
    const bool said = read && say.find("kniferows::kOwed[kniferows::kOwedHand]") != std::string::npos && say.find("kniferows::HoldReady()") != std::string::npos &&
                      say.find("skin::KnifeHandMode()") != std::string::npos && say.find("kniferows::Missing()") == std::string::npos;
    Report("K16", "the knife's rows: a blade's tip, guard, grip in order; the draws, frame bone and slash measured (Uprising, 2026-12-02), the body's place "
                  "decided (the left hip), every row sourced; the game's hand on its grip (the hold row) and the swing's speed owed as they stand (shipped "
                  "or filled in), Missing() the hand's row while owed then the swing's, Ready() with none; input.cpp's line names the hold row and the mode",
           order && place && swing && hand && sourced == kniferows::kOwedCount && rows && said,
           "order %d; %d of %d rows unmeasured (the hand's owed %d, the swing's %d), %d sourced, the place decided %d, the swing's row %d, the hand's row %d; "
           "Missing %s, Ready %d; input.cpp %s",
           order, unmeasured, kniferows::kOwedCount, handOwed, swingOwed, sourced, place, swing, hand,
           kniferows::Missing() ? kniferows::Missing()->what : "none", kniferows::Ready(),
           !read ? "not found (beside the build folder nor in the working folder)" : said ? "names the hold row and the mode" : "doesn't name them");
}

// ---- S10, S11: B held while the claymore's key is unmeasured; the hip's gun back is B's ----
void RowSlotUnmeasured() {
    using slotkeys::Why;
    const Kit kit = KitOf({{0, "Weapons/M40A5/M40A5"}, {4, "Weapons/Gadgets/Claymore/Claymore"}, {7, "Weapons/Knife/Knife"}});
    Bee b(kit, 0, false);
    b.Frame(false);
    const slotkeys::Out hold = b.Press(800);
    b.in.gameSlot = 4;
    b.Frame(false);
    const slotkeys::Out back = b.Press(800);
    b.in.gameSlot = 0;
    b.Frame(false);
    const slotkeys::Out tap = b.Press(150);
    Report("S10", "the claymore's key unmeasured (the default, kClaymoreKey): B held sends nothing either way, said; B tapped still the knife",
           !slotkeys::kClaymoreKey.measured && hold.hold && hold.key == 0 && hold.why == Why::kUnmeasured && back.hold && back.key == 0 &&
               back.why == Why::kUnmeasured && tap.tap && tap.key == 6,
           "held: %s; held with it up: %s; tapped: key %d", slotkeys::WhyWord(hold.why), slotkeys::WhyWord(back.why), tap.key);
}

void RowHipBackIsB() {
    // The gun the hip brings back (knifehip::BackSlot) is the one B brings back (slotkeys::BackSlot) for every kit and gun before tried.
    struct Case {
        Kit kit;
        int before;
    };
    const Case cases[] = {
        {KitOf({{0, "Weapons/AKS74u/AKS74u"}, {6, "Weapons/M67/M67"}, {7, "Weapons/Knife/Knife"}}), 0},
        {KitOf({{0, "Weapons/M40A5/M40A5"}, {1, "Weapons/MP7/MP7"}, {7, "Weapons/Knife/Knife"}}), 1},
        {KitOf({{0, "Weapons/M416/M416"}, {2, "Weapons/Gadgets/M320/M320"}, {5, "Weapons/SMAW/SMAW"}, {7, "Weapons/Knife/Knife"}}), 5},
        {KitOf({{0, "Weapons/M416/M416"}, {6, "Weapons/M67/M67"}, {7, "Weapons/Knife/Knife"}}), 6},
        {KitOf({{0, "Weapons/Knife/Knife"}}), 0},
        {KitOf({{1, "Weapons/M9/M9"}, {7, "Weapons/Knife/Knife"}}), 7},
    };
    int same = 0;
    char said[256] = "";
    size_t at = 0;
    for (const Case& c : cases) {
        Bee b(c.kit, c.before);
        b.Frame(false);
        knifehip::State s;
        knifehip::In in;
        for (int i = 0; i < slotkeys::kSlots; ++i)
            in.kind[i] = c.kit.kind[i];
        in.gameSlot = c.before;
        in.nowMs = 1000;
        knifehip::Step(s, in);
        const int hip = knifehip::BackSlot(s, in);
        const int bee = slotkeys::BackSlot(b.s, b.in);
        same += hip == bee;
        at += static_cast<size_t>(std::snprintf(said + at, sizeof(said) - at, "%s%d/%d", at ? " " : "", hip, bee));
        if (at >= sizeof(said))
            at = sizeof(said) - 1;
    }
    Report("S11", "the hip's gun back is B's (the gun the knife came out from, else the first in slot 0, 1, 5; none with the knife alone)",
           same == static_cast<int>(sizeof(cases) / sizeof(cases[0])), "hip/B: %s", said);
}

// ---- W: the swing (knifeswing.h) on scripted hand paths at 72 Hz, in the room (y up, -z forward): a seated player's neck point 1.05 m up, the knife's
// hand 35 cm in front of it, 20 cm right of it and 20 cm under it ----
struct Swinger {
    knifeswing::State s;
    knifeswing::In in;
    unsigned long long now = 9000000;
    float at[3] = {0.20f, 0.85f, -0.35f};
    int swings = 0, pressed = 0, barred = 0, moves = 0;
    knifeswing::Why lastWhy = knifeswing::Why::kNone;
    knifeswing::Out lastSwing, lastMove;
    explicit Swinger(int mode = knifeswing::kModeAll) {
        in.mode = mode;
        in.on = knifeswing::kOnDefault;
        in.hand = 1;
        in.knifeUp = true;
        in.seen = true;
        in.body = true;
        in.forward[0] = 0.0f, in.forward[1] = 0.0f, in.forward[2] = -1.0f;  // (the body facing -z)
    }
    knifeswing::Out Frame(const float v[3], bool moveIt = true, unsigned long long dt = kStepMs) {
        now += dt;
        if (moveIt)
            for (int k = 0; k < 3; ++k)
                at[k] += v[k] * static_cast<float>(dt) / 1000.0f;
        in.nowMs = now;
        for (int k = 0; k < 3; ++k)
            in.at[k] = at[k], in.velocity[k] = v[k];
        const knifeswing::Out o = knifeswing::Step(s, in);
        if (o.swing) {
            ++swings;
            lastSwing = o;
            if (o.why == knifeswing::Why::kNone)
                ++pressed;
            else
                ++barred, lastWhy = o.why;
        }
        if (o.moveEnded)
            ++moves, lastMove = o;
        return o;
    }
    void Still(unsigned long long ms) {
        const float z[3] = {};
        for (unsigned long long t = kStepMs; t <= ms; t += kStepMs)
            Frame(z);
    }
    // A move along (dx, dy, dz) whose speed rises and falls as sin squared, peaking at peak (m/s), ms long (its path: peak times ms over 2).
    void Move(float dx, float dy, float dz, float peak, unsigned long long ms) {
        const float n = std::sqrt(dx * dx + dy * dy + dz * dz);
        for (unsigned long long t = kStepMs; t <= ms; t += kStepMs) {
            const float sn = std::sin(3.14159265f * static_cast<float>(t) / static_cast<float>(ms));
            const float sp = peak * sn * sn;
            const float v[3] = {dx / n * sp, dy / n * sp, dz / n * sp};
            Frame(v);
        }
    }
};

void RowSwing() {
    using knifeswing::Short;
    using knifeswing::Why;
    {
        // W1: the speed. A seated forearm stab (3.0 m/s, 25 cm forward and a little down): one swing, past 2.0 m/s and 8 cm in 0.12 s, its move said a
        // swing; a hand moved about (1.6 m/s): none, its move said slower; a slash just over 2.0 m/s and just under; "knifeswing 2 2.4".
        Swinger a;
        a.Still(700);
        a.Move(0.0f, -0.2f, -1.0f, 3.0f, 250);
        a.Still(300);
        Report("W1a", "a seated stab peaking 3.0 m/s: one swing (past 2.0 m/s, its grip 8 cm or more in 0.12 s), its move said a swing",
               a.pressed == 1 && a.barred == 0 && a.lastSwing.speed >= knifeswing::kOnDefault && a.lastSwing.travel >= knifeswing::kTravel &&
                   a.moves == 1 && a.lastMove.moveSwung && a.lastMove.movePeak > 2.9f,
               "swings %d (pressed %d), %.2f m/s, %.0f cm; moves %d, peak %.2f m/s, swung %d", a.swings, a.pressed,
               static_cast<double>(a.lastSwing.speed), static_cast<double>(a.lastSwing.travel) * 100.0, a.moves,
               static_cast<double>(a.lastMove.movePeak), a.lastMove.moveSwung);
        Swinger b;
        b.Still(700);
        b.Move(0.0f, 0.0f, -1.0f, 1.6f, 300);
        b.Still(300);
        Report("W1b", "a hand moved about (1.6 m/s): no swing, its move said slower than a swing", b.swings == 0 && b.moves == 1 && !b.lastMove.moveSwung &&
                   b.lastMove.moveShort == Short::kSlow && std::fabs(b.lastMove.movePeak - 1.6f) < 0.1f,
               "swings %d; moves %d, peak %.2f m/s, %s", b.swings, b.moves, static_cast<double>(b.lastMove.movePeak),
               knifeswing::ShortWord(b.lastMove.moveShort));
        Swinger c, d;
        c.Still(700), d.Still(700);
        c.Move(1.0f, 0.0f, 0.0f, 2.08f, 250);  // (a slash to the right, just over)
        d.Move(1.0f, 0.0f, 0.0f, 1.92f, 250);  // (just under)
        c.Still(300), d.Still(300);
        Report("W1c", "a slash peaking 2.08 m/s: one swing; 1.92 m/s: none", c.pressed == 1 && d.swings == 0, "over %d, under %d", c.pressed, d.swings);
        Swinger e, g;
        e.in.on = g.in.on = 2.4f;  // ("knifeswing 2 2.4")
        e.Still(700), g.Still(700);
        e.Move(0.0f, 0.0f, -1.0f, 2.2f, 250);
        g.Move(0.0f, 0.0f, -1.0f, 2.6f, 250);
        e.Still(300), g.Still(300);
        Report("W1d", "\"knifeswing 2 2.4\": a 2.2 m/s stab none, a 2.6 m/s one; set past its bounds: 1.2 and 5.0 (a number not: 2.0)",
               e.swings == 0 && g.pressed == 1 && knifeswing::ClampOn(0.5f) == knifeswing::kOnLeast && knifeswing::ClampOn(9.0f) == knifeswing::kOnMost &&
                   knifeswing::ClampOn(kNaN) == knifeswing::kOnDefault,
               "2.2: %d, 2.6: %d; 0.5 -> %.1f, 9 -> %.1f", e.swings, g.pressed, static_cast<double>(knifeswing::ClampOn(0.5f)),
               static_cast<double>(knifeswing::ClampOn(9.0f)));
    }
    {
        // W2: one press a swing. A long fast stab (0.4 s, past 2 m/s for 0.2 s): one; a stab and its return toward the body: one; a slash and back the
        // other way with no quiet moment: one; two stabs with a quiet moment and 0.6 s apart: two; two 0.26 s apart: one pressed, the second too soon.
        Swinger a;
        a.Still(700);
        a.Move(0.0f, 0.0f, -1.0f, 3.0f, 400);
        a.Still(300);
        Swinger b;
        b.Still(700);
        b.Move(0.0f, 0.0f, -1.0f, 3.0f, 200);
        b.Move(0.0f, 0.0f, 1.0f, 3.0f, 200);
        b.Still(300);
        Swinger c;
        c.Still(700);
        c.Move(1.0f, 0.0f, 0.0f, 3.0f, 200);
        c.Move(-1.0f, 0.0f, 0.0f, 3.0f, 200);
        c.Still(300);
        Report("W2a", "a long fast stab: one swing; a stab and its return: one; a slash and straight back: one", a.pressed == 1 && a.swings == 1 &&
                   b.pressed == 1 && b.swings == 1 && c.pressed == 1 && c.swings == 1,
               "long %d, stab and return %d, slash and back %d", a.swings, b.swings, c.swings);
        Swinger d;
        d.Still(700);
        d.Move(0.0f, 0.0f, -1.0f, 3.0f, 200);
        d.Move(0.0f, 0.0f, 1.0f, 0.8f, 400);  // (a slow return)
        d.Still(200);
        d.Move(0.0f, 0.0f, -1.0f, 3.0f, 200);
        d.Still(300);
        Swinger e;
        e.Still(700);
        e.Move(0.0f, 0.0f, -1.0f, 3.0f, 150);
        e.Still(110);  // (quiet again: armed, but within 0.35 s of the first's press)
        e.Move(0.0f, 0.0f, -1.0f, 3.0f, 150);
        e.Still(300);
        Report("W2b", "two stabs with a quiet moment, 0.8 s apart: two; two 0.26 s apart: the first pressed, the second too soon (the knife's pace)",
               d.pressed == 2 && e.pressed == 1 && e.barred == 1 && e.lastWhy == Why::kSoon, "apart %d; close: pressed %d, barred %d (%s)", d.pressed,
               e.pressed, e.barred, knifeswing::WhyWord(e.lastWhy));
    }
    {
        // W3: the tracking's jolts. A frame's speed of 6 m/s with the hand not moving: none (its move said so); a jump of 40 cm in a frame with 3 m/s:
        // none; a frame not seen in the middle of a stab: none (no swing across a gap; quiet again first).
        Swinger a;
        a.Still(700);
        const float spike[3] = {0.0f, 0.0f, -6.0f};
        a.Frame(spike, false);
        a.Still(300);
        Swinger b;
        b.Still(700);
        b.at[2] -= 0.40f;
        const float fast[3] = {0.0f, 0.0f, -3.0f};
        for (int i = 0; i < 5; ++i)
            b.Frame(fast);
        b.Still(300);
        Swinger c;
        c.Still(700);
        for (unsigned long long t = kStepMs; t <= 250; t += kStepMs) {
            const float sn = std::sin(3.14159265f * static_cast<float>(t) / 250.0f);
            const float v[3] = {0.0f, 0.0f, -3.0f * sn * sn};
            c.in.seen = t != 56;  // (one frame not seen, its speed still under 2 m/s)
            c.Frame(v);
        }
        c.in.seen = true;
        c.Still(300);
        Report("W3", "a frame's 6 m/s with the hand still: none (said: moved too little); a 40 cm jump at 3 m/s: none; a frame unseen mid-stab: none",
               a.swings == 0 && a.moves == 1 && a.lastMove.moveShort == Short::kTravel && b.swings == 0 && c.swings == 0,
               "spike %d (%s), jump %d, unseen %d", a.swings, knifeswing::ShortWord(a.lastMove.moveShort), b.swings, c.swings);
    }
    {
        // W4: the knife's deploy. A stab 0.2 s after the knife came up: a swing that presses nothing (still coming up); 0.6 s on: pressed. W8: the draw out
        // of the hip at 2.6 m/s as the knife comes up: nothing pressed.
        Swinger a;
        a.in.knifeUp = false;
        a.Still(700);
        a.in.knifeUp = true;
        a.Still(110);
        a.Move(0.0f, 0.0f, -1.0f, 3.0f, 200);
        const int early = a.pressed;
        const Why why = a.lastWhy;
        a.Still(600);
        a.Move(0.0f, 0.0f, -1.0f, 3.0f, 200);
        a.Still(300);
        Report("W4", "a stab 0.2 s after the knife came up presses nothing (still coming up, said); one 0.6 s later presses",
               early == 0 && why == Why::kSettling && a.pressed == 1, "early %d (%s), later %d", early, knifeswing::WhyWord(why), a.pressed);
        Swinger d;
        d.at[0] = -0.26f, d.at[1] = 1.05f - 0.48f, d.at[2] = 0.01f;  // (the left hip, in the room)
        d.in.hand = 0;
        d.in.knifeUp = false;
        d.Still(300);
        d.in.knifeUp = true;
        d.Move(0.5f, 1.0f, -1.0f, 2.6f, 300);  // (out of the hip, up and forward)
        d.Still(300);
        Report("W8", "the draw out of the hip at 2.6 m/s as the knife comes up: nothing pressed", d.pressed == 0, "pressed %d, swings %d", d.pressed,
               d.swings);
    }
    {
        // W5: off, the knife not up, the hand changed mid-stab. W6: back toward the body.
        Swinger a(knifeswing::kModeOff);
        a.Still(700);
        a.Move(0.0f, 0.0f, -1.0f, 3.0f, 250);
        a.Still(300);
        Swinger b;
        b.in.knifeUp = false;
        b.Still(700);
        b.Move(0.0f, 0.0f, -1.0f, 3.0f, 250);
        b.Still(300);
        Swinger c;
        c.Still(700);
        for (unsigned long long t = kStepMs; t <= 250; t += kStepMs) {
            const float sn = std::sin(3.14159265f * static_cast<float>(t) / 250.0f);
            const float v[3] = {0.0f, 0.0f, -3.0f * sn * sn};
            if (t == 70)
                c.in.hand = 0;  // (the knife into the other hand: its path afresh, quiet before a swing)
            c.Frame(v);
        }
        c.Still(300);
        Report("W5", "\"knifeswing 0\": nothing, no move said; the knife not up: nothing; the knife's hand changed mid-stab: none",
               a.swings == 0 && a.moves == 0 && b.swings == 0 && b.moves == 0 && c.swings == 0, "off %d (moves %d), not up %d, changed %d", a.swings,
               a.moves, b.swings, c.swings);
        Swinger d;
        d.at[2] = -0.55f;  // (the arm out)
        d.Still(700);
        d.Move(0.0f, 0.0f, 1.0f, 3.0f, 250);  // (pulled back toward the chest)
        d.Still(300);
        Report("W6", "a fast pull back toward the body: no swing (said: a stab's return)", d.swings == 0 && d.lastMove.moveShort == Short::kBack,
               "swings %d, %s", d.swings, knifeswing::ShortWord(d.lastMove.moveShort));
        // W7: no step for 0.3 s (a gun's seat, a film's frames: the fire mapping's other ways) and the hand 30 cm on, moving fast: no swing over the gap.
        Swinger g;
        g.Still(700);
        g.now += 300;
        g.at[2] -= 0.30f;
        const float fast[3] = {0.0f, 0.0f, -3.0f};
        for (int i = 0; i < 4; ++i)
            g.Frame(fast);
        g.Still(300);
        Report("W7", "no step for 0.3 s, then the hand 30 cm on and moving fast: no swing across the gap (quiet first)", g.swings == 0, "swings %d",
               g.swings);
    }
    {
        // W9: putting the knife back (weapon.txt "knifehip 1"): the left hand from 30 cm in front of and 20 cm under the neck point, 10 cm left, down and
        // back into the left hip at 2.5 m/s (about 45 degrees down and back: no "back" by the body's heading): no swing, said "into the hip"; the same reach
        // with the hip off: a swing (the review of 1863003); the right hand's reach across into it alike; a backhand slash in front of the body (the right
        // hand moving left at 3 m/s, 60 cm from the hip) and a downward stab at the left side with the hip on: swings.
        const float hip[3] = {-0.26f, 1.05f - 0.48f, 0.01f};  // (the left hip's middle in the room: the neck point 1.05 m up, the body facing -z)
        const auto reach = [&](bool hipOn, int hand, const float from[3], float peak) {
            Swinger s;
            s.in.hand = hand;
            s.in.hip = hipOn;
            for (int k = 0; k < 3; ++k)
                s.at[k] = from[k], s.in.hipAt[k] = hip[k];
            s.Still(700);
            const float d[3] = {hip[0] - from[0], hip[1] - from[1], hip[2] - from[2]};
            const float n = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            s.Move(d[0], d[1], d[2], peak, static_cast<unsigned long long>(2000.0f * n / peak));  // (its path: the whole way to the hip's middle)
            s.Still(300);
            return s;
        };
        const float leftFront[3] = {-0.10f, 0.85f, -0.30f}, rightFront[3] = {0.20f, 0.85f, -0.30f};
        const Swinger in = reach(true, 0, leftFront, 2.5f), off = reach(false, 0, leftFront, 2.5f), across = reach(true, 1, rightFront, 2.8f);
        Swinger slash;
        slash.in.hip = true;
        for (int k = 0; k < 3; ++k)
            slash.in.hipAt[k] = hip[k];
        slash.at[0] = 0.25f, slash.at[1] = 0.85f, slash.at[2] = -0.40f;
        slash.Still(700);
        slash.Move(-1.0f, -0.2f, 0.0f, 3.0f, 200);
        slash.Still(300);
        Swinger stab;
        stab.in.hand = 0;
        stab.in.hip = true;
        for (int k = 0; k < 3; ++k)
            stab.in.hipAt[k] = hip[k];
        stab.at[0] = -0.20f, stab.at[1] = 1.0f, stab.at[2] = -0.30f;
        stab.Still(700);
        stab.Move(0.0f, -1.0f, 0.0f, 3.0f, 200);
        stab.Still(300);
        Report("W9", "the reach that puts the knife back into the hip at 2.5 m/s: no swing (said: into the hip), with the hip off a swing; the right hand's "
                     "across alike; a backhand slash in front and a downward stab at the left side: swings",
               in.swings == 0 && in.lastMove.moveShort == Short::kHip && off.pressed == 1 && across.swings == 0 && slash.pressed == 1 && stab.pressed == 1,
               "into the hip %d (%s), hip off %d, across %d (%s), slash %d, stab %d", in.swings, knifeswing::ShortWord(in.lastMove.moveShort), off.pressed,
               across.swings, knifeswing::ShortWord(across.lastMove.moveShort), slash.pressed, stab.pressed);
    }
}

// ---- K22: the trigger's press point through a tap (knifeprompt::TriggerDown, as input.cpp's fire mapping runs it with the knife up) ----
// Sync's fire mapping: the right trigger's own press by TriggerDown on the mapping's press last frame and whether the knife's tap alone held it (FireButton
// passes it through with the knife up: the right's, nothing holding it off), then the tap ORed in. oldRule: the press point by the mapping's press alone,
// as before the review of 1863003 (a tap lowered it to 0.4).
struct FireMap {
    bool down = false, tapAlone = false, oldRule = false;
    bool Step(Run& r, float pull) {
        const bool trigger = knifeprompt::TriggerDown(pull, down, oldRule ? false : tapAlone);
        r.in.triggerDown = trigger;
        const knifeprompt::Out o = r.Step();
        const bool knife = o.fire && !trigger;
        down = trigger || knife;
        tapAlone = knife;
        return down;
    }
    int For(Run& r, float pull, int frames) {
        int n = 0;
        for (int i = 0; i < frames; ++i)
            n += Step(r, pull);
        return n;
    }
};

void RowTrigger() {
    // K22a: Uprising's stab by the right grip, the index finger resting on the trigger at 0.45 (a fist on the grip): the tap's 120 ms, then Fire up at
    // once and never again while the finger rests there, no "the trigger pressed Fire" said; by the old rule Fire stayed held after the tap.
    int tapFrames[2] = {}, heldAfter[2] = {}, byTrigger[2] = {};
    for (int rule = 0; rule < 2; ++rule) {
        Run r;
        FireMap m;
        m.oldRule = rule == 1;
        r.in.prompt = Stab();
        m.For(r, 0.45f, 20);
        r.Grip(1, 1.0f);
        tapFrames[rule] = m.For(r, 0.45f, 12);
        heldAfter[rule] = m.For(r, 0.45f, 60);
        byTrigger[rule] = r.byTrigger;
    }
    Report("K22a", "a tap at the stab with the trigger resting at 0.45: Fire its 120 ms, then up and never again (by the old rule held on after it)",
           tapFrames[0] >= 8 && tapFrames[0] <= 10 && heldAfter[0] == 0 && byTrigger[0] == 0 && heldAfter[1] == 60 && byTrigger[1] == 1,
           "now: %d frames down, %d after, the trigger's press said %d; old rule: %d after, said %d", tapFrames[0], heldAfter[0], byTrigger[0],
           heldAfter[1], byTrigger[1]);
    // K22b: the trigger's own press keeps its hysteresis: resting at 0.45 nothing; past 0.6 down; eased to 0.5 still down; under 0.4 up. Pulled past 0.6
    // in the middle of a tap: its own press from then (eased to 0.5 still down, under 0.4 up).
    {
        Run r;
        FireMap m;
        const int rest = m.For(r, 0.45f, 10), pulled = m.For(r, 0.65f, 5), eased = m.For(r, 0.5f, 10), letGo = m.For(r, 0.35f, 5);
        Run t;
        FireMap n;
        t.in.prompt = Stab();
        n.For(t, 0.45f, 20);
        t.Grip(1, 1.0f);
        n.For(t, 0.45f, 3);  // (the tap under way)
        const int during = n.For(t, 0.65f, 3), after = n.For(t, 0.5f, 20), up = n.For(t, 0.35f, 5);
        Report("K22b", "the trigger's own press as ever: 0.45 nothing, past 0.6 down, 0.5 still down, under 0.4 up; pulled past 0.6 mid-tap: its own "
                       "press from then",
               rest == 0 && pulled == 5 && eased == 10 && letGo == 0 && during == 3 && after == 20 && up == 0,
               "rest %d, pulled %d, eased %d, let go %d; mid-tap %d, after %d, let go %d", rest, pulled, eased, letGo, during, after, up);
    }
    // K22c: the stab's kit: the AKS-74u up just after the tap, the finger still resting at 0.45: no Fire into the gun (by the old rule: held into it).
    int intoGun[2] = {};
    for (int rule = 0; rule < 2; ++rule) {
        Run r;
        FireMap m;
        m.oldRule = rule == 1;
        r.in.prompt = Stab();
        m.For(r, 0.45f, 20);
        r.Grip(1, 1.0f);
        m.For(r, 0.45f, 9);
        r.in.melee = Melee::kNone;  // (the kit's AKS-74u: a gun up)
        r.in.prompt = knifeprompt::Prompt{};
        intoGun[rule] = m.For(r, 0.45f, 30);
    }
    Report("K22c", "the stab's kit (the AKS-74u up after the tap), the finger still at 0.45: no Fire into the gun (the old rule: held into it)",
           intoGun[0] == 0 && intoGun[1] == 30, "now %d frames, old rule %d", intoGun[0], intoGun[1]);
}

// ---- K17-K21: a swing's press (knifeprompt.h) ----
void RowSwingPress() {
    {
        // K17: at the stab's prompt with "knifeswing 1": a swing taps Fire once (120 ms), seen a frame on; a second swing over the tap presses nothing
        // (the same press), said; the prompt's going counts it.
        Run r;
        r.in.swingMode = knifeprompt::kSwingPrompts;
        r.in.prompt = Stab();
        r.For(300);
        const knifeprompt::Out o = r.Swing(1);
        r.Step();
        r.Swing(1);
        r.For(400);
        r.in.prompt.targeted = false;
        r.Step();
        Report("K17", "at Uprising's stab with \"knifeswing 1\": a swing taps Fire once, 120 ms, seen; a swing over the tap nothing (said); counted at its "
                      "going",
               o.began && o.bySwing && !o.slash && o.hand == 1 && r.taps == 1 && r.bySwing == 1 && r.seen == 1 && r.swingBars == 1 &&
                   r.lastSwingBar == Bar::kTapping && TapLength(r) >= knifeprompt::kTapMs && TapLength(r) <= knifeprompt::kTapMs + 2 * kStepMs &&
                   r.wentOut.wentTaps == 1,
               "taps %d (by a swing %d), seen %d, bar %s, Fire %llu ms, taps at its going %u", r.taps, r.bySwing, r.seen,
               knifeprompt::BarWord(r.lastSwingBar), TapLength(r), r.wentOut.wentTaps);
    }
    {
        // K18: with no prompt: "knifeswing 1" nothing (said); "knifeswing 2" the knife's own attack, its tap, seen; then each moment barring it, said.
        Run a;
        a.in.swingMode = knifeprompt::kSwingPrompts;
        a.For(100);
        a.Swing(1);
        a.For(300);
        Run b;
        b.in.swingMode = knifeprompt::kSwingAll;
        b.For(100);
        const knifeprompt::Out o = b.Swing(0);
        b.For(300);
        Report("K18a", "no prompt: \"knifeswing 1\" presses nothing (said); \"knifeswing 2\": the knife's own attack, one tap of Fire, seen",
               a.taps == 0 && a.lastSwingBar == Bar::kSwingOff && o.began && o.slash && o.bySwing && o.hand == 0 && b.taps == 1 && b.slashes == 1 &&
                   b.seen == 1,
               "1: taps %d (%s); 2: taps %d (slashes %d), seen %d", a.taps, knifeprompt::BarWord(a.lastSwingBar), b.taps, b.slashes, b.seen);
        struct Case {
            const char* what;
            void (*set)(knifeprompt::In&);
            Bar bar;
        };
        const Case cases[] = {
            {"a gun up", [](knifeprompt::In& in) { in.melee = Melee::kNone; }, Bar::kGun},
            {"the weapon not known", [](knifeprompt::In& in) { in.melee = Melee::kUnknown; }, Bar::kUnknown},
            {"a fight", [](knifeprompt::In& in) { in.fight = true; }, Bar::kFight},
            {"a quick-time key", [](knifeprompt::In& in) { in.quickTime = true; }, Bar::kQuickTime},
            {"a scripted moment", [](knifeprompt::In& in) { in.scripted = true; }, Bar::kScripted},
            {"not on foot (a seat, a menu)", [](knifeprompt::In& in) { in.onFoot = false; }, Bar::kNotOnFoot},
            {"the trigger's own press", [](knifeprompt::In& in) { in.triggerDown = true; }, Bar::kTrigger},
            {"bf3 not in front", [](knifeprompt::In& in) { in.front = false; }, Bar::kFront},
            {"\"knifeswing 0\"", [](knifeprompt::In& in) { in.swingMode = 0; }, Bar::kSwingOff},
        };
        int good = 0;
        char said[640] = "";
        size_t at = 0;
        for (const Case& c : cases) {
            Run r;
            r.in.swingMode = knifeprompt::kSwingAll;
            c.set(r.in);
            r.For(100);
            r.Swing(1);
            r.For(200);
            const bool ok = r.taps == 0 && r.fireFrames == 0 && r.lastSwingBar == c.bar;
            good += ok;
            at += static_cast<size_t>(std::snprintf(said + at, sizeof(said) - at, "%s%s %s", at ? "; " : "", c.what, ok ? "ok" : "WRONG"));
            if (at >= sizeof(said))
                at = sizeof(said) - 1;
        }
        Report("K18b", "the knife's own attack never with a gun up or not known, in a fight, over a quick-time key, in a scripted moment, off foot, over the "
                       "trigger, out of front, with \"knifeswing 0\": each said",
               good == static_cast<int>(sizeof(cases) / sizeof(cases[0])), "%s", said);
    }
    {
        // K19: a tap under way and a gun come up (the stab's kit gives the AKS-74u a frame or two in): its key up that frame, said; not known alike.
        Run r;
        r.in.swingMode = knifeprompt::kSwingPrompts;
        r.in.prompt = Stab();
        r.For(300);
        r.Swing(1);
        r.Step();
        r.in.prompt.uses = 1;
        r.in.melee = Melee::kNone;  // (the kit's AKS-74u, two frames in)
        r.Step();
        const bool upNow = !r.last.fire && r.last.cut && r.last.cutMs <= 3 * kStepMs;
        r.For(300);
        Run u;
        u.in.swingMode = knifeprompt::kSwingAll;
        u.For(100);
        u.Swing(1);
        u.in.melee = Melee::kUnknown;
        u.Step();
        u.For(200);
        Report("K19", "a gun come up mid-tap: the tap's Fire up that very frame (said), never on into the gun; the weapon not known mid-tap alike",
               upNow && r.cuts == 1 && r.fireFrames <= 3 && u.cuts == 1 && u.fireFrames == 1, "stab: up %d after %llu ms (Fire frames %d); slash: cut %d "
               "(Fire frames %d)", upNow, r.last.cutMs, r.fireFrames, u.cuts, u.fireFrames);
    }
    {
        // K20: a swing at a prompt the grips may not answer: "knifeprompt 0" with "knifeswing 1": its why; with "knifeswing 2": the knife's own attack (the
        // game's Fire there: the game decides). K21: a grip's tap and a swing the same frame: one press.
        Run a;
        a.in.on = false;
        a.in.swingMode = knifeprompt::kSwingPrompts;
        a.in.prompt = Stab();
        a.For(300);
        a.Swing(1);
        a.For(200);
        Run b;
        b.in.on = false;
        b.in.swingMode = knifeprompt::kSwingAll;
        b.in.prompt = Stab();
        b.For(300);
        b.Swing(1);
        b.For(200);
        Report("K20", "\"knifeprompt 0\" at the stab: \"knifeswing 1\" presses nothing (its why said); \"knifeswing 2\" the knife's own attack",
               a.taps == 0 && a.lastSwingBar == Bar::kOff && b.taps == 1 && b.slashes == 1, "1: taps %d (%s); 2: taps %d (slashes %d)", a.taps,
               knifeprompt::BarWord(a.lastSwingBar), b.taps, b.slashes);
        Run c;
        c.in.swingMode = knifeprompt::kSwingPrompts;
        c.in.prompt = Stab();
        c.For(300);
        c.Grip(0, 1.0f);
        c.Swing(1);
        c.For(400);
        Report("K21", "a grip's squeeze and a swing the same frame: one press (the swing's said as the same press)", c.taps == 1 && c.bySwing == 0 &&
                   c.lastSwingBar == Bar::kTapping,
               "taps %d (by a swing %d), %s", c.taps, c.bySwing, knifeprompt::BarWord(c.lastSwingBar));
    }
}

// ---- H: the knife at the hip (knifehip.h), from the neck point in the body's axes (right, up, forward), on scripted frames at 72 Hz ----
constexpr float kLeftReach[3] = {-0.24f, -0.45f, 0.03f};   // the reach test's left hand at the left side (2026-11-13)
constexpr float kAcross[3] = {-0.22f, -0.50f, -0.06f};     // the right hand across to the left hip, behind the belly
// The reach test's right hand across the body (2026-11-13: to the left rib, 20 cm left, 30-38 cm down, 5 cm in front of the neck point) carried down
// to the hip's height: in front of the belly's side, where a right hand reaching across comes (the review of 1863003: once all but cut away).
constexpr float kAcrossFront[3] = {-0.20f, -0.50f, 0.05f};
constexpr float kLapLeft[3] = {-0.15f, -0.62f, 0.28f};     // the hands on the lap, seated
constexpr float kLapRight[3] = {0.15f, -0.62f, 0.28f};
constexpr float kOutFront[3] = {-0.05f, -0.20f, 0.40f};    // out in front (a swing's place)

struct Hip {
    knifehip::State s;
    knifehip::In in;
    holster::Settings set;
    unsigned long long now = 7000000;
    int keys = 0, refusals = 0, clicks = 0, doubles = 0, draws = 0, stows = 0, misses = 0;
    std::vector<knifehip::Event> events;
    knifehip::Out last, lastKey, lastRefusal, lastMiss;
    Hip(const Kit& kit, int gameSlot) {
        in.on = true;
        in.body = true;
        in.set = &set;
        in.gameSlot = gameSlot;
        for (int i = 0; i < slotkeys::kSlots; ++i)
            in.kind[i] = kit.kind[i];
        for (int h = 0; h < 2; ++h) {
            in.hand[h].seen = holster::Seen::kSeen;
            in.hand[h].own = in.hand[h].read = true;
        }
        Place(0, kLapLeft);
        Place(1, kLapRight);
    }
    void Place(int h, const float p[3]) {
        for (int k = 0; k < 3; ++k)
            in.hand[h].at[k] = p[k];
    }
    void Grip(int h, float v) { in.hand[h].squeeze = v; }
    knifehip::Out Frame(unsigned long long dt = kStepMs) {
        now += dt;
        in.nowMs = now;
        const knifehip::Out o = knifehip::Step(s, in);
        if (o.event != knifehip::Event::kNone)
            events.push_back(o.event);
        if (o.key)
            ++keys, lastKey = o;
        if (o.event == knifehip::Event::kRefused)
            ++refusals, lastRefusal = o;
        if (o.miss)
            ++misses, lastMiss = o;
        clicks += o.click, doubles += o.doubleClick;
        draws += o.sound == knifehip::Sound::kDraw, stows += o.sound == knifehip::Sound::kStow;
        last = o;
        return o;
    }
    void For(unsigned long long ms) {
        const unsigned long long until = now + ms;
        while (now + kStepMs <= until)
            Frame();
    }
    bool Saw(knifehip::Event e) const {
        for (knifehip::Event x : events)
            if (x == e)
                return true;
        return false;
    }
};

Kit UprisingSilenced() {  // UsHumanSpSoldier_SP_Earthquake2_Silenced: the stab's kit
    return KitOf({{0, "Weapons/AKS74u/AKS74u"}, {6, "Weapons/M67/M67"}, {7, "Weapons/Knife/Knife"}});
}

void RowHipPlace() {
    using holster::Place;
    holster::Settings def;
    const auto in = [](const float p[3], const holster::Settings& s) { return knifehip::SizeAt(p, s) <= 1.0f; };
    const float hanging[3] = {-0.30f, -0.58f, 0.0f};
    Report("H1a", "the left hip has the reach test's left hand at its side, the right hand across behind the belly, the left hand hanging by the seat",
           in(kLeftReach, def) && in(kAcross, def) && in(hanging, def), "Sizes %.2f, %.2f, %.2f", static_cast<double>(knifehip::SizeAt(kLeftReach, def)),
           static_cast<double>(knifehip::SizeAt(kAcross, def)), static_cast<double>(knifehip::SizeAt(hanging, def)));
    const float belly[3] = {0.0f, -0.43f, 0.13f}, shoulder[3] = {-0.21f, -0.01f, -0.02f}, chest[3] = {-0.08f, -0.18f, 0.12f},
                rightHip[3] = {0.26f, -0.48f, -0.01f}, rifleFront[3] = {-0.05f, -0.25f, 0.40f};
    Report("H1b", "not the hip: the belly, the left shoulder, the left chest, the right hip, the hands on the lap, a rifle's front held out",
           !in(belly, def) && !in(shoulder, def) && !in(chest, def) && !in(rightHip, def) && !in(kLapLeft, def) && !in(kLapRight, def) &&
               !in(rifleFront, def),
           "none of them");
    holster::Settings rib = def;
    rib.launcher = holster::Launcher::kRib;
    const float both[3] = {-0.20f, -0.38f, -0.02f};  // (inside the rib's egg and the hip's)
    Report("H1c", "with \"launcher rib\" a point of both eggs is the rib's (a gun's place wins), with the default the hip's",
           holster::PlaceAt(both, rib) == Place::kLeftRib && !in(both, rib) && in(both, def), "rib %s, hip %d / %d", holster::Name(holster::PlaceAt(both, rib)),
           in(both, rib), in(both, def));
    holster::Settings mirror = def;
    mirror.mirror = true;
    const float rightReach[3] = {0.24f, -0.45f, 0.03f};
    Report("H1d", "\"mirror 1\": the right hip, not the left", in(rightReach, mirror) && !in(kLeftReach, mirror), "right %d, left %d", in(rightReach, mirror),
           in(kLeftReach, mirror));
    // H1e: a 1 cm grid over the body, each settings: no point of the hip in a chest's egg grown by keepOut, the belly's own zone (where its takes are)
    // or a gun's place; its size; how much of it is the belly's grown margin (holster::KeptOut's put-back and keepOut: the hip's since the review of
    // 1863003, nothing taking an empty hand's squeeze there).
    const holster::Settings* sets[4] = {&def, &rib, &mirror, nullptr};
    holster::Settings neck = def;
    neck.launcher = holster::Launcher::kNeck;
    sets[3] = &neck;
    int bad = 0;
    long points[4] = {}, margin = 0;
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (int k = 0; k < 4; ++k) {
        const holster::Settings& s = *sets[k];
        const float more = s.keepOut;
        for (int x = -60; x <= 60; ++x)
            for (int y = -90; y <= 30; ++y)
                for (int z = -40; z <= 50; ++z) {
                    const float p[3] = {x * 0.01f, y * 0.01f, z * 0.01f};
                    if (!in(p, s))
                        continue;
                    ++points[k];
                    bad += holster::Size(holster::kLeftChestEgg, p, more) <= 1.0f || holster::Size(holster::Mirrored(holster::kLeftChestEgg), p, more) <= 1.0f ||
                           ammozone::Inside(p) || holster::PlaceAt(p, s) != Place::kNone;
                    if (k == 0) {
                        margin += holster::KeptOut(p, s);
                        for (int i = 0; i < 3; ++i)
                            lo[i] = std::min(lo[i], p[i]), hi[i] = std::max(hi[i], p[i]);
                    }
                }
    }
    Report("H1e", "a 1 cm grid: no point of the hip in a chest's egg, the belly's own zone or a gun's place (default, \"launcher rib\", \"mirror 1\", "
                  "\"launcher neck\"); the hip at least 4 litres, the belly's grown margin beside it part of it",
           bad == 0 && points[0] >= 4000 && points[1] > 0 && points[2] == points[0] && points[3] == points[0] && margin > 0,
           "%d bad; %ld, %ld, %ld, %ld cm3, %ld cm3 of it the belly's margin; x %.2f..%.2f y %.2f..%.2f z %.2f..%.2f m", bad, points[0], points[1],
           points[2], points[3], margin, static_cast<double>(lo[0]), static_cast<double>(hi[0]), static_cast<double>(lo[1]), static_cast<double>(hi[1]),
           static_cast<double>(lo[2]), static_cast<double>(hi[2]));
    // H1f: the reach test's right hand across the body (20 cm left, 5 cm in front of the neck point) carried down to the hip: in the hip from 40 to 57 cm
    // down (the review of 1863003: from 53 to 57 cm alone before); 8 cm in front, and 18 cm left, at 48 cm down too; the hands on the lap still not.
    int across = 0, acrossOf = 0;
    float first = 0.0f, lastIn = 0.0f;
    for (int y = 40; y <= 57; ++y) {
        const float p[3] = {-0.20f, -y * 0.01f, 0.05f};
        ++acrossOf;
        if (in(p, def)) {
            if (!across)
                first = p[1];
            lastIn = p[1];
            ++across;
        }
    }
    const float front8[3] = {-0.20f, -0.48f, 0.08f}, left18[3] = {-0.18f, -0.48f, 0.05f};
    Report("H1f", "the reach test's cross reach (20 cm left, 5 cm in front) carried down: the hip's from 40 to 57 cm down; 8 cm in front and 18 cm left too",
           across == acrossOf && in(front8, def) && in(left18, def) && in(kAcrossFront, def) && !in(kLapLeft, def),
           "%d of %d cm in (%.2f..%.2f m), 8 cm in front %d, 18 cm left %d, Size %.2f at (-0.20, -0.50, 0.05)", across, acrossOf,
           static_cast<double>(first), static_cast<double>(lastIn), in(front8, def), in(left18, def),
           static_cast<double>(knifehip::SizeAt(kAcrossFront, def)));
}

void RowHipStories() {
    using knifehip::Event;
    {
        // H2: Uprising after the stab, the AKS-74u put away at its shoulder (both hands empty): the left hand at its side squeezes: key 6 (slot 7), the
        // draw's sound and click, its squeeze the knife's while held; the game raises the knife: in the left hand; let go at the hip at once: nothing (it
        // hasn't left); out to swing, back, squeezed and let go there: key 1 (the AKS-74u, slot 0), the put-away's sound; the game switches: the gun back.
        Hip h(UprisingSilenced(), 0);
        h.For(200);
        h.Place(0, kLeftReach);
        h.For(100);
        h.Grip(0, 1.0f);
        const knifehip::Out drew = h.Frame();
        const bool claimed = drew.busy[0] && !drew.busy[1] && drew.at[0];
        h.For(300);
        const bool waiting = h.keys == 1 && h.s.phase == knifehip::Phase::kDrawing && h.last.busy[0];
        h.in.gameSlot = 7;  // (the game's deploy)
        h.Frame();
        const bool inHand = h.last.event == Event::kInHand && h.last.knifeHand == 0;
        h.Grip(0, 0.0f);
        h.For(150);
        const bool stays = h.keys == 1 && h.last.knifeHand == 0 && h.s.phase == knifehip::Phase::kUp;
        const bool whereSaid = drew.where[0] == kLeftReach[0] && drew.where[1] == kLeftReach[1] && drew.where[2] == kLeftReach[2];
        Report("H2a", "the left hand's squeeze at the left hip with both hands empty: key 6 (slot 7), the draw's sound and a click, the squeeze the knife's, "
                      "where it was said",
               drew.event == Event::kDrawn && drew.key == 6 && drew.slot == 7 && drew.toKnife && drew.hand == 0 && drew.sound == knifehip::Sound::kDraw &&
                   drew.click && claimed && whereSaid,
               "event %s, key %d, slot %d, claimed %d, at %.2f %.2f %.2f", knifehip::EventWord(drew.event), drew.key, drew.slot, claimed,
               static_cast<double>(drew.where[0]), static_cast<double>(drew.where[1]), static_cast<double>(drew.where[2]));
        Report("H2b", "... its key once while the game deploys; the knife up: in the left hand; let go at the hip at once: it stays (not left yet)",
               waiting && inHand && stays, "waiting %d, in hand %d, stays %d", waiting, inHand, stays);
        h.Place(0, kOutFront);
        h.For(300);
        h.Place(0, kLeftReach);
        h.For(100);
        h.Grip(0, 1.0f);
        h.For(100);
        const bool itsSqueeze = h.last.busy[0];
        h.Grip(0, 0.0f);
        h.For(100);
        const knifehip::Out back = h.lastKey;
        h.in.gameSlot = 0;
        h.Frame();
        Report("H2c", "out and back to the hip, squeezed (the knife's) and let go: key 1 for the AKS-74u (slot 0), the put-away's sound; the gun back: away",
               itsSqueeze && h.keys == 2 && back.event == Event::kBack && back.key == 1 && back.slot == 0 && !back.toKnife && h.stows == 1 &&
                   h.last.event == Event::kGunBack && h.last.knifeHand == -1 && h.s.phase == knifehip::Phase::kAway,
               "squeeze the knife's %d, keys %d, back key %d slot %d, then %s", itsSqueeze, h.keys, back.key, back.slot, knifehip::EventWord(h.last.event));
    }
    {
        // H3: the right hand across to the left hip draws it too, and puts it back.
        Hip h(UprisingSilenced(), 0);
        h.For(200);
        h.Place(1, kAcross);
        h.For(100);
        h.Grip(1, 0.9f);
        const knifehip::Out drew = h.Frame();
        h.in.gameSlot = 7;
        h.For(200);
        const int hand = h.last.knifeHand;
        h.Grip(1, 0.0f);
        h.Place(1, kOutFront);
        h.For(300);
        h.Place(1, kAcross);
        h.For(100);
        h.Grip(1, 1.0f);
        h.For(100);
        h.Grip(1, 0.0f);
        h.For(100);
        Report("H3", "the right hand across to the left hip: drawn (key 6), in the right hand, put back (key 1)", drew.event == Event::kDrawn &&
                   drew.hand == 1 && hand == 1 && h.lastKey.event == Event::kBack && h.lastKey.key == 1,
               "drawn %s by %d, hand %d, then %s key %d", knifehip::EventWord(drew.event), drew.hand, hand, knifehip::EventWord(h.lastKey.event),
               h.lastKey.key);
        // H3b: the right hand reaching across in front of the belly's side (the reach test's cross reach at the hip's height): drawn and put back there.
        Hip f(UprisingSilenced(), 0);
        f.For(200);
        f.Place(1, kAcrossFront);
        f.For(100);
        f.Grip(1, 0.9f);
        const knifehip::Out frontDrew = f.Frame();
        f.in.gameSlot = 7;
        f.For(200);
        f.Grip(1, 0.0f);
        f.Place(1, kOutFront);
        f.For(300);
        f.Place(1, kAcrossFront);
        f.For(100);
        f.Grip(1, 1.0f);
        f.For(100);
        f.Grip(1, 0.0f);
        f.For(100);
        Report("H3b", "the right hand across in front of the belly's side (20 cm left, 50 cm down, 5 cm in front): drawn (key 6) and put back (key 1)",
               frontDrew.event == Event::kDrawn && frontDrew.hand == 1 && f.lastKey.event == Event::kBack && f.lastKey.key == 1 && f.misses == 0,
               "drawn %s by %d, then %s key %d, misses %d", knifehip::EventWord(frontDrew.event), frontDrew.hand, knifehip::EventWord(f.lastKey.event),
               f.lastKey.key, f.misses);
    }
    {
        // H4: a draw refused: each why, said, no key; quiet (no double click) with a gun in a hand; nothing at all with "knifehip 0", a module's squeeze,
        // or a hand not seen.
        struct Case {
            const char* what;
            void (*set)(knifehip::In&);
            knifehip::Why why;
            bool quiet;
        };
        using knifehip::Why;
        const Case cases[] = {
            {"the right hand holds the gun", [](knifehip::In& in) { in.hand[1].holds = true; }, Why::kGunInHand, true},
            {"the left hand holds a magazine", [](knifehip::In& in) { in.hand[0].holds = true; }, Why::kGunInHand, true},
            {"the gun on the ground", [](knifehip::In& in) { in.gunLies = true; }, Why::kGunLies, false},
            {"a take under way", [](knifehip::In& in) { in.take = true; }, Why::kTake, false},
            {"a scripted moment", [](knifehip::In& in) { in.scripted = true; }, Why::kScripted, false},
            {"a fight", [](knifehip::In& in) { in.fight = true; }, Why::kFight, false},
            {"a quick-time key", [](knifehip::In& in) { in.quickTime = true; }, Why::kQuickTime, false},
            {"a seat", [](knifehip::In& in) { in.seat = true; }, Why::kSeat, false},
            {"a pick's key down", [](knifehip::In& in) { in.pick = true; }, Why::kPick, false},
            {"the cuffs in slot 7", [](knifehip::In& in) { in.kind[7] = slotkeys::KindOf(true, "Weapons/Handcuffs/Handcuff"); }, Why::kNoKnife, false},
            {"the stand-in's hand", [](knifehip::In& in) { in.hand[0].own = false; }, Why::kNotOwn, false},
        };
        int good = 0;
        char said[1024] = "";
        size_t at = 0;
        for (const Case& c : cases) {
            Hip h(UprisingSilenced(), 0);
            c.set(h.in);
            h.For(200);
            h.Place(0, kLeftReach);
            h.For(100);
            h.Grip(0, 1.0f);
            h.For(300);
            const bool ok = h.keys == 0 && h.refusals == 1 && h.lastRefusal.why == c.why && h.lastRefusal.quiet == c.quiet &&
                            h.doubles == (c.quiet ? 0 : 1) && !h.last.busy[0];
            good += ok;
            at += static_cast<size_t>(std::snprintf(said + at, sizeof(said) - at, "%s%s %s", at ? "; " : "", c.what, ok ? "ok" : "WRONG"));
            if (at >= sizeof(said))
                at = sizeof(said) - 1;
        }
        Report("H4a", "a draw refused, each said, no key: a gun or a magazine in a hand (quiet), the gun on the ground, a take, a scripted moment, a fight, a "
                      "quick-time key, a seat, a pick's key, the cuffs in slot 7, the stand-in's hand",
               good == static_cast<int>(sizeof(cases) / sizeof(cases[0])), "%s", said);
        Hip off(UprisingSilenced(), 0);
        off.in.on = false;
        Hip busy(UprisingSilenced(), 0);
        busy.in.hand[0].busy = true;
        Hip guessed(UprisingSilenced(), 0);
        guessed.in.hand[0].seen = holster::Seen::kGuessed;
        Hip unknown(UprisingSilenced(), -1);
        for (Hip* h : {&off, &busy, &guessed, &unknown}) {
            h->For(700);
            h->Place(0, kLeftReach);
            h->For(100);
            h->Grip(0, 1.0f);
            h->For(300);
        }
        Report("H4b", "nothing at all with \"knifehip 0\" (not even the hip claimed), a squeeze a module has, a hand guessed; the weapon not known: said",
               off.keys == 0 && off.events.empty() && !off.last.at[0] && !off.last.live && busy.keys == 0 && busy.refusals == 0 && guessed.keys == 0 &&
                   guessed.refusals == 0 && unknown.keys == 0 && unknown.lastRefusal.why == knifehip::Why::kUnknown,
               "off: keys %d events %zu; busy %d/%d; guessed %d/%d; unknown %s", off.keys, off.events.size(), busy.keys, busy.refusals, guessed.keys,
               guessed.refusals, knifehip::WhyWord(unknown.lastRefusal.why));
    }
    {
        // H5: a squeeze held from before the hand came to the hip: nothing; one 50 ms before it came: a draw (its window); one 150 ms before: nothing.
        Hip a(UprisingSilenced(), 0);
        a.For(200);
        a.Grip(0, 1.0f);
        a.For(200);
        a.Place(0, kLeftReach);
        a.For(300);
        Hip b(UprisingSilenced(), 0);
        b.For(200);
        b.Grip(0, 1.0f);
        b.For(42);
        b.Place(0, kLeftReach);
        b.For(100);
        Hip c(UprisingSilenced(), 0);
        c.For(200);
        c.Grip(0, 1.0f);
        c.For(154);
        c.Place(0, kLeftReach);
        c.For(100);
        // (A grip not read (its controller asleep), read again squeezed at the hip: never seen let go, no fresh squeeze: nothing.)
        Hip d(UprisingSilenced(), 0);
        d.For(200);
        d.Place(0, kLeftReach);
        d.in.hand[0].read = false;
        d.Grip(0, 1.0f);
        d.For(100);
        d.in.hand[0].read = true;
        d.For(200);
        Report("H5", "a squeeze carried into the hip: nothing; squeezed 0.04 s before reaching it: drawn; 0.15 s before: nothing; a grip read again "
                     "squeezed there (never seen let go): nothing",
               a.keys == 0 && b.keys == 1 && c.keys == 0 && d.keys == 0, "held %d, 0.04 s %d, 0.15 s %d, read again %d", a.keys, b.keys, c.keys, d.keys);
    }
    {
        // H6: put back refused, the knife stays: Uprising's knife alone (nothing to go back to: said, a double click); a prompt on Fire up (the stab); a
        // scripted moment.
        Hip a(KitOf({{0, "Weapons/Knife/Knife"}}), 0);
        a.Frame();
        const bool byGame = a.last.event == Event::kUpByGame && a.last.knifeHand == 1;
        a.Place(1, kOutFront);
        a.For(200);
        a.Place(1, kAcross);
        a.For(100);
        a.Grip(1, 1.0f);
        a.For(100);
        a.Grip(1, 0.0f);
        a.For(100);
        const bool nothingBack = a.keys == 0 && a.lastRefusal.why == knifehip::Why::kNothingBack && a.lastRefusal.letGo && a.doubles == 1 &&
                                 a.s.phase == knifehip::Phase::kUp;
        Hip b(UprisingSilenced(), 7);
        b.in.prompt = true;
        Hip c(UprisingSilenced(), 7);
        for (Hip* h : {&b, &c}) {
            h->Frame();
            h->Place(1, kOutFront);
            h->For(200);
            h->Place(1, kAcross);
            h->For(100);
            h->Grip(1, 1.0f);
            h->For(100);
            if (h == &c)
                h->in.scripted = true;
            h->Grip(1, 0.0f);
            h->For(100);
        }
        Report("H6", "put back refused, the knife stays: the knife alone (nothing to go back to: said, a double click), a prompt on Fire up, a scripted moment",
               byGame && nothingBack && b.keys == 0 && b.lastRefusal.why == knifehip::Why::kPrompt && c.keys == 0 &&
                   c.lastRefusal.why == knifehip::Why::kScripted,
               "up by the game %d; alone: %s; prompt: %s; scripted: %s", byGame, knifehip::WhyWord(a.lastRefusal.why), knifehip::WhyWord(b.lastRefusal.why),
               knifehip::WhyWord(c.lastRefusal.why));
    }
    {
        // H7: the knife up by B (the right's, the game's): the left's squeeze at the hip takes it (its swing the left's), its squeeze the knife's; out,
        // back, let go: put back.
        Hip h(UprisingSilenced(), 7);
        h.Frame();
        h.Place(0, kLeftReach);
        h.For(100);
        h.Grip(0, 1.0f);
        h.Frame();
        const bool taken = h.last.event == Event::kTaken && h.last.hand == 0 && h.last.knifeHand == 0 && h.last.busy[0] && h.keys == 0;
        h.Place(0, kOutFront);
        h.For(300);
        h.Place(0, kLeftReach);
        h.For(100);
        h.Grip(0, 0.0f);
        h.For(100);
        Report("H7", "the knife up by B: the left hand's squeeze at the hip takes it into the left hand (no key); out, back, let go: put back (key 1)",
               taken && h.lastKey.event == Event::kBack && h.lastKey.hand == 0 && h.lastKey.key == 1, "taken %d, then %s by %d key %d", taken,
               knifehip::EventWord(h.lastKey.event), h.lastKey.hand, h.lastKey.key);
    }
    {
        // H8: the game not switching: the knife's key again at 0.6 s (once), given up at 1.5 s (said); the gun's alike, the knife staying.
        Hip a(UprisingSilenced(), 0);
        a.For(200);
        a.Place(0, kLeftReach);
        a.For(100);
        a.Grip(0, 1.0f);
        a.For(1600);
        Hip b(UprisingSilenced(), 7);
        b.Frame();
        b.Place(1, kOutFront);
        b.For(200);
        b.Place(1, kAcross);
        b.For(100);
        b.Grip(1, 1.0f);
        b.For(100);
        b.Grip(1, 0.0f);
        b.For(1700);
        Report("H8", "the game not raising the knife: its key again at 0.6 s, once, given up at 1.5 s; not switching back: the gun's key again, the knife stays",
               a.keys == 2 && a.Saw(Event::kDrawAgain) && a.Saw(Event::kDrawFailed) && a.s.phase == knifehip::Phase::kAway && b.keys == 2 &&
                   b.Saw(Event::kBackAgain) && b.Saw(Event::kBackFailed) && b.s.phase == knifehip::Phase::kUp && b.last.knifeHand == 1,
               "draw: keys %d, phase %d; back: keys %d, phase %d", a.keys, static_cast<int>(a.s.phase), b.keys, static_cast<int>(b.s.phase));
    }
    {
        // H9: the game switching away (B) with the knife up: away, no key; a weapon unread a few frames keeps it, 0.6 s unread: away.
        Hip a(UprisingSilenced(), 7);
        a.For(100);
        a.in.gameSlot = 0;
        a.Frame();
        const bool gone = a.last.event == Event::kGone && a.keys == 0 && a.last.knifeHand == -1;
        Hip b(UprisingSilenced(), 7);
        b.For(100);
        b.in.gameSlot = -1;
        b.For(100);
        const bool kept = b.last.knifeHand == 1 && !b.Saw(Event::kGone);
        b.For(500);
        Report("H9", "the game's switch away (B): the knife away, no key; its weapon unread 0.1 s: still up; 0.6 s: away", gone && kept && b.Saw(Event::kGone),
               "gone %d, kept %d, then away %d", gone, kept, b.Saw(Event::kGone));
    }
    {
        // H10: Kaffarov's machete in slot 7: drawn as the knife (key 6). H11: one owner: the claim only the drawing hand's, only while it's held; the other
        // hand's squeeze elsewhere never.
        Hip h(KitOf({{0, "Weapons/AK74M/AK74M"}, {7, "Weapons/Machete/Machete"}}), 0);
        h.For(200);
        h.Place(0, kLeftReach);
        h.For(100);
        h.Grip(0, 1.0f);
        h.Grip(1, 1.0f);  // (the right squeezed on the lap the same frame)
        const knifehip::Out o = h.Frame();
        h.For(100);
        const bool held = h.last.busy[0] && !h.last.busy[1];
        h.Grip(0, 0.0f);
        h.For(100);
        Report("H10", "Kaffarov's machete in slot 7: drawn as the knife (key 6)", o.key == 6 && o.event == Event::kDrawn, "key %d", o.key);
        Report("H11", "one owner: the drawing hand's squeeze alone is the knife's, while held; the other hand's on the lap never; let go: none",
               o.busy[0] && !o.busy[1] && !o.at[1] && held && !h.last.busy[0], "draw frame %d/%d, held %d, after %d", o.busy[0], o.busy[1], held,
               h.last.busy[0]);
    }
    {
        // H12: Night Shift's forced knife (the M40A5 in the right hand, the game forcing slot 7): up by the game, the right's; put back at the hip: the
        // M40A5's key, the game holding the weapon (input restricted): given up, the knife stays.
        Hip h(KitOf({{0, "Weapons/M40A5/M40A5"}, {1, "Weapons/MP7/MP7"}, {7, "Weapons/Knife/Knife"}}), 0);
        h.in.hand[1].holds = true;
        h.For(200);
        h.in.gameSlot = 7;
        h.in.hand[1].holds = false;  // (free hands asleep with the knife: the right holds no gun of the mod's)
        h.Frame();
        const bool byGame = h.last.event == Event::kUpByGame && h.last.knifeHand == 1;
        h.Place(1, kOutFront);
        h.For(200);
        h.Place(1, kAcross);
        h.For(100);
        h.Grip(1, 1.0f);
        h.For(100);
        h.Grip(1, 0.0f);
        h.For(1700);
        Report("H12", "Night Shift's forced knife: up by the game in the right hand; put back: the M40A5's key (slot 0), not taken by the game: the knife stays",
               byGame && h.Saw(Event::kBack) && h.Saw(Event::kBackFailed) && h.s.phase == knifehip::Phase::kUp && h.lastKey.slot == 0,
               "by the game %d, back %d, failed %d", byGame, h.Saw(Event::kBack), h.Saw(Event::kBackFailed));
    }
    {
        // H13: a gun on the ground within the left hand's reach (hands.cpp's FloorTakeNear: the magnet's column under the hand hanging by the seat, 58 cm
        // down, inside the hip): the squeeze is the take's: no key, no refusal said, nothing claimed, no miss said; with no gun there the same squeeze
        // draws the knife (the review of 1863003: it drew the knife where the gun on the floor was wanted).
        const float hanging[3] = {-0.30f, -0.58f, 0.0f};
        Hip a(UprisingSilenced(), 0);
        a.in.hand[0].floor = true;
        Hip b(UprisingSilenced(), 0);
        for (Hip* h : {&a, &b}) {
            h->For(200);
            h->Place(0, hanging);
            h->For(100);
            h->Grip(0, 1.0f);
            h->For(300);
        }
        Report("H13", "a gun on the ground within the hand's reach at the hip (the magnet's column): the squeeze the take's, nothing drawn, said or claimed; "
                      "no gun there: drawn",
               a.keys == 0 && a.refusals == 0 && a.misses == 0 && a.events.empty() && !a.last.busy[0] && b.keys == 1 && b.lastKey.event == Event::kDrawn,
               "with the gun: keys %d, refusals %d, events %zu, claimed %d; without: keys %d", a.keys, a.refusals, a.events.size(), a.last.busy[0], b.keys);
    }
    {
        // H14: a squeeze inside the hip's own egg where the hip is cut away ("launcher rib": the rib's place there) is said with where it was, once a second
        // (a second squeeze 0.3 s on not said, one 1.2 s on said again), no key; a hand the runtime only guesses at the hip alike (said as not seen); with a
        // gun in a hand (the hip quiet) nothing said.
        const float both[3] = {-0.20f, -0.38f, -0.02f};  // (inside the rib's egg and the hip's)
        Hip a(UprisingSilenced(), 0);
        a.set.launcher = holster::Launcher::kRib;
        a.For(200);
        a.Place(0, both);
        a.For(100);
        a.Grip(0, 1.0f);
        a.For(100);
        const int first = a.misses;
        const knifehip::Out m = a.lastMiss;
        a.Grip(0, 0.0f);
        a.For(100);
        a.Grip(0, 1.0f);
        a.For(100);
        const int soon = a.misses;
        a.Grip(0, 0.0f);
        a.For(900);
        a.Grip(0, 1.0f);
        a.For(100);
        const bool atBoth = m.missAt[0] == both[0] && m.missAt[1] == both[1] && m.missAt[2] == both[2];
        Hip g(UprisingSilenced(), 0);
        g.in.hand[0].seen = holster::Seen::kGuessed;
        Hip q(UprisingSilenced(), 0);
        q.set.launcher = holster::Launcher::kRib;
        q.in.hand[1].holds = true;
        for (Hip* h : {&g, &q}) {
            h->For(200);
            h->Place(0, h == &g ? kLeftReach : both);
            h->For(100);
            h->Grip(0, 1.0f);
            h->For(100);
        }
        Report("H14", "a squeeze in the hip's egg where it's cut away: said with where (once a second), no key; a hand guessed there: said as not seen; a "
                      "gun in a hand: nothing said",
               first == 1 && m.miss && m.missHand == 0 && m.missSeen && atBoth && soon == 1 && a.misses == 2 && a.keys == 0 && g.misses == 1 &&
                   !g.lastMiss.missSeen && g.keys == 0 && q.misses == 0,
               "first %d (seen %d, at %.2f %.2f %.2f), 0.3 s on %d, 1.2 s on %d, keys %d; guessed %d (seen %d); a gun in a hand %d", first, m.missSeen,
               static_cast<double>(m.missAt[0]), static_cast<double>(m.missAt[1]), static_cast<double>(m.missAt[2]), soon, a.misses, a.keys, g.misses,
               g.lastMiss.missSeen, q.misses);
    }
}

// ---- C: the wiring (hands.cpp, input.cpp, skin.cpp read beside the build folder): what no test compiles ----
void RowWiring() {
    std::string hands, input, skin, runtime;
    const bool read = SlurpSource("src\\hands.cpp", hands) && SlurpSource("src\\input.cpp", input) && SlurpSource("src\\skin.cpp", skin) &&
                      SlurpSource("src\\xr_runtime.cpp", runtime);
    if (!read) {
        Report("C", "hands.cpp, input.cpp, skin.cpp, xr_runtime.cpp", false, "not found beside the build folder nor in the working folder");
        return;
    }
    const size_t update = hands.find("holster::Update(g_holsterSet, hf, g_holster, hr);");
    const size_t step = hands.find("KnifeHipStep(hf, f, enabled, seatedNow);");
    const size_t use = hands.find("UseFrame(f, hr, enabled, uo);");
    const size_t grasp = hands.find("grasp::Update(f, g_grasp);");
    Report("C1", "hands.cpp: the hip's step after holsters' Update, before a prompt's use and the grasp", update != std::string::npos &&
               step != std::string::npos && use != std::string::npos && grasp != std::string::npos && update < step && step < use && use < grasp,
           "at %zu, %zu, %zu, %zu", update, step, use, grasp);
    size_t claims = 0;
    for (size_t at = hands.find("if (g_knifeAt[side] || g_knifeBusy[side])"); at != std::string::npos;
         at = hands.find("if (g_knifeAt[side] || g_knifeBusy[side])", at + 1))
        ++claims;
    Report("C2", "hands.cpp: the grasp takes nothing with the knife's squeeze; a prompt's use (and the use key's tap) yields at the hip and keeps clear of it",
           hands.find("giftWay || g_knifeBusy[s]") != std::string::npos && claims == 2 &&
               hands.find("knifehip::SizeAt(fromNeck, g_holsterSet, kUseClearMore)") != std::string::npos,
           "the grasp's %d, the use's %zu of 2, clear %d", hands.find("giftWay || g_knifeBusy[s]") != std::string::npos, claims,
           hands.find("knifehip::SizeAt(fromNeck, g_holsterSet, kUseClearMore)") != std::string::npos);
    Report("C3", "hands.cpp: with free hands asleep the game's weapon's hand for a prompt's use is the knife's (the right otherwise)",
           hands.find("(s == (knifeHand == 0 ? 0 : 1) && !enabled)") != std::string::npos, "%d",
           hands.find("(s == (knifeHand == 0 ? 0 : 1) && !enabled)") != std::string::npos);
    const bool release = input.find("knifeswing::Stop(g_knifeSwing);") != std::string::npos;
    const bool swing = input.find("in.swing = sw.swing && sw.why == knifeswing::Why::kNone;") != std::string::npos;
    const bool button = input.find("knifeDown = KnifeStep(down) && !down;") != std::string::npos;
    Report("C4", "input.cpp: the swing into the knife's step, its tap through the trigger's own button, everything let go lets the swing's path go",
           release && swing && button, "let go %d, swing %d, the trigger's button %d", release, swing, button);
    const bool words = skin.find("weaponwords::WordAt(line, \"knifehip\")") != std::string::npos &&
                       skin.find("weaponwords::WordAt(line, \"knifeswing\")") != std::string::npos;
    const bool defaults = skin.find("hands::SetKnifeHip(false);") != std::string::npos && skin.find("input::SetKnifeSwing(0, 2.0f);") != std::string::npos;
    // (B off by default: never tried in the game, the owner's way to the knife the hip; the review of 1863003.)
    const bool bOff = skin.find("input::SetSlotKeys(false);") != std::string::npos && skin.find("input::SetSlotKeys(true);") == std::string::npos &&
                      input.find("std::atomic<bool> g_slotKeysOn{false};") != std::string::npos;
    Report("C5", "skin.cpp: weapon.txt's \"knifehip\" and \"knifeswing\" read as whole words, each off again when its line is taken away; B off unless "
                 "\"slotkeys 1\" (input.cpp's start and skin.cpp's default)",
           words && defaults && bOff, "words %d, defaults %d, B off %d", words, defaults, bOff);
    // C6: input.cpp's fire mapping: the trigger's press point by knifeprompt::TriggerDown at its own read, FireButton's left trigger and a film's, the
    // knife's tap alone kept apart from the trigger's press (set from the frame's knifeDown and quick-time press); a test's button still down as the session
    // comes back handed to its mapping; the moves the log held back said with their fastest.
    size_t triggerReads = 0;
    for (size_t at = input.find("knifeprompt::TriggerDown("); at != std::string::npos; at = input.find("knifeprompt::TriggerDown(", at + 1))
        ++triggerReads;
    const bool oldRead = input.find("leftPull > (m.down ? 0.4f : 0.6f)") != std::string::npos || input.find("right > (m.down ? 0.4f : 0.6f)") != std::string::npos;
    const bool tapAlone = input.find("g_fireTapAlone = knifeDown && !qteDown;") != std::string::npos;
    const size_t focused = input.find("    g_focused = true;\r\n    HandAloneButtons();") != std::string::npos ? 1
                           : input.find("    g_focused = true;\n    HandAloneButtons();") != std::string::npos ? 1 : 0;
    const bool unsaid = input.find("moves of the knife's hand not said") != std::string::npos && input.find("g_knifeMovesUnsaidPeak = std::max(") != std::string::npos;
    Report("C6", "input.cpp: the trigger's press point by TriggerDown at the fire mapping, FireButton and a film's (a tap alone never lowers it); a test's "
                 "button handed to its mapping as the session comes back; the moves not said told with their fastest",
           triggerReads == 3 && !oldRead && tapAlone && focused == 1 && unsaid, "TriggerDown %zu of 3, old reads %d, tap alone %d, hand-over %zu, unsaid %d",
           triggerReads, oldRead, tapAlone, focused, unsaid);
    // C7: hands.cpp: the quick-time step's empty hand and its holds by the knife's hand and its claim; a gun on the ground within reach into the hip's
    // step; the hip's middle for the swing (input.cpp asks it).
    const bool carry = hands.find("c.item = g_busyWasBy[s] || g_knifeBusy[s];") != std::string::npos &&
                       hands.find("!(s == gameHand && !g_freeOn)") != std::string::npos && hands.find("!(s == 1 && !g_freeOn)") == std::string::npos;
    const bool floor = hands.find("k.floor = FloorTakeNear(f, f.hand[s]);") != std::string::npos;
    const bool hipMiddle = hands.find("bool KnifeHipMiddle(float body[3])") != std::string::npos && input.find("hands::KnifeHipMiddle(hipBody)") != std::string::npos;
    Report("C7", "hands.cpp: a quick-time key's empty hand and holds by the knife's hand and its claim at the hip; a gun on the ground within reach into the "
                 "hip's step; the hip's middle for the swing",
           carry && floor && hipMiddle, "carry %d, floor %d, the hip's middle %d", carry, floor, hipMiddle);
    // C8: the knife in the left hand aims the game with the left controller (xr_runtime.cpp's source, input.cpp's KnifeAimPose only while hands' knife hand
    // is the left), the source's switch reset as ever.
    const bool aimSource = runtime.find("const bool knifeLeft = !fromHands && config::Get().controllerAim && input::KnifeAimPose(hand);") != std::string::npos &&
                           runtime.find("useHand != g_aimingWithHand || knifeLeft != s_knifeLeftWas") != std::string::npos;
    const bool aimPose = input.find("if (!g_leftAimTracked || hands::KnifeHand() != 0)") != std::string::npos &&
                         input.find("if (hands::KnifeHand() == 0) {") != std::string::npos;
    Report("C8", "xr_runtime.cpp: with the knife in the left hand the game aims with the left controller (input.cpp's KnifeAimPose, only then), the switch "
                 "reset as the others",
           aimSource && aimPose, "source %d, pose %d", aimSource, aimPose);
}

void RowTime() {
    Run r;
    r.in.prompt = Stab();
    LARGE_INTEGER f, a, b;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&a);
    constexpr int kSteps = 200000;
    knifeprompt::State s;
    knifeprompt::In in = r.in;
    unsigned taps = 0;
    for (int i = 0; i < kSteps; ++i) {
        in.nowMs = 1000000 + static_cast<unsigned long long>(i) * kStepMs;
        in.squeeze[1] = (i / 30) % 2 ? 1.0f : 0.0f;
        taps += knifeprompt::Step(s, in).began;
    }
    QueryPerformanceCounter(&b);
    const double knifeUs = static_cast<double>(b.QuadPart - a.QuadPart) * 1e6 / static_cast<double>(f.QuadPart) / kSteps;
    const Kit kit = KitOf({{0, "Weapons/AKS74u/AKS74u"}, {7, "Weapons/Knife/Knife"}});
    Bee bee(kit, 0);
    QueryPerformanceCounter(&a);
    unsigned acts = 0;
    for (int i = 0; i < kSteps; ++i) {
        const slotkeys::Out o = bee.Frame((i / 20) % 2 != 0);
        acts += o.tap || o.hold;
    }
    QueryPerformanceCounter(&b);
    const double slotUs = static_cast<double>(b.QuadPart - a.QuadPart) * 1e6 / static_cast<double>(f.QuadPart) / kSteps;
    // The swing (a stab every 0.6 s) and the hip (a hand going in and out of it, squeezing).
    Swinger w;
    QueryPerformanceCounter(&a);
    for (int i = 0; i < kSteps; ++i) {
        const int phase = i % 43;
        const float sp = phase < 18 ? 3.0f * std::sin(3.14159265f * static_cast<float>(phase) / 18.0f) : 0.0f;
        const float v[3] = {0.0f, 0.0f, (i / 43) % 2 ? sp : -sp};
        w.Frame(v);
    }
    QueryPerformanceCounter(&b);
    const double swingUs = static_cast<double>(b.QuadPart - a.QuadPart) * 1e6 / static_cast<double>(f.QuadPart) / kSteps;
    Hip h(UprisingSilenced(), 0);
    QueryPerformanceCounter(&a);
    for (int i = 0; i < kSteps; ++i) {
        h.Place(0, (i / 40) % 2 ? kLeftReach : kOutFront);
        h.Grip(0, (i / 13) % 2 ? 1.0f : 0.0f);
        h.in.gameSlot = (i / 160) % 2 ? 7 : 0;
        h.Frame();
    }
    QueryPerformanceCounter(&b);
    const double hipUs = static_cast<double>(b.QuadPart - a.QuadPart) * 1e6 / static_cast<double>(f.QuadPart) / kSteps;
    Report("T", "each step well under a microsecond (the knife's prompt, B's keys), the swing's under 2 us and the hip's under 5 (a frame is 8-14 ms)",
           knifeUs < 1.0 && slotUs < 1.0 && swingUs < 2.0 && hipUs < 5.0 && taps > 0 && acts > 0 && w.pressed > 0 && h.keys > 0,
           "%.3f us, %.3f us, %.3f us, %.3f us a step (%u taps, %u actions, %d swings, %d keys)", knifeUs, slotUs, swingUs, hipUs, taps, acts, w.pressed,
           h.keys);
}

}  // namespace

int main() {
    RowNames();
    RowPrompts();
    RowStab();
    RowHeld();
    RowBars();
    RowEnds();
    RowInput();
    RowRead();
    RowTest();
    RowStories();
    RowSlotNames();
    RowSlotKeys();
    RowSlotStories();
    RowSlotRefusals();
    RowSlotTiming();
    RowSlotBack();
    RowBindings();
    RowSlotUnmeasured();
    RowHipBackIsB();
    RowSwing();
    RowSwingPress();
    RowTrigger();
    RowHipPlace();
    RowHipStories();
    RowWiring();
    RowMeshes();
    RowOwed();
    RowTime();
    if (g_skipped)
        std::printf("%d of %d checks failed, %d mesh checks skipped (no dumps)\n", g_failed, g_counted, g_skipped);
    else
        std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
