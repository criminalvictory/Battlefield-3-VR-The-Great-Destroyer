// Empty hands and the hand-over's jumps, without the game (docs/research/knife.md, "Hands with the knife only (2026-12-02)").
//
// The owner in the headset at Uprising's start, 2026-12-02 (the knife alone in the kit): "I don't have the VR motion of my hand. It's like I'm playing a
// flat screen game where my hand is there, but ... I can't twist and turn my hand." Their log (build\logs\bf3vr_1202owner_1356.log, mod b01a563) and the
// code say why: with the knife the game's weapon and no gun drawn, skin.cpp's DrawArms gave every arms' draw back to the game (the game's own
// first-person arm and knife, drawn where the game holds them in front of the eye, in both eyes alike); and SteamVR's menu, opened 13 times, made the
// game's look yaw jump 38-166 degrees each time, read as a scripted moment, which turned the hands off 3 s more after each.
//
//   E1-E9 the gate (src/emptyhands.h, header only, as hands.cpp runs it): the owner's moment on; each refusal in order; a gun in hand or drawn lately
//         never on, nor with the knife's own draws not seen lately, whatever else (the "nothing changes once a gun is in hand" proof); the knife going
//         away (kept only while its draws go on); a read of the game's weapon missing a moment; the knife hidden only while free hands are drawn on a
//         gun drawn lately, never through the bridge after (the game's arm keeps its knife); the finished missions' kits; a gun the mod doesn't stamp
//         never shown without hands either way; the M416's sleeping mechanics held off with the knife up and no gun (GunAsleep).
//   D1    the arms' draw choice with the knife only (skin.cpp's DrawArms gate, the expression it has, the old one beside it).
//   A1-A7 the jumps (src/aimrules.h JudgeJump, as aim.cpp runs it): the owner's 117.9 and 166.5 degree misreads replayed from the log's own sequence
//         (and the other five), the old rule's verdicts beside (scripted moments, as the log said), every one put back by the session's focus alone
//         (a source switch, aim::Reset, no hand-over); the game's real scripted turns still seen (a scene without a gun at once, with one after four
//         frames running, the train's curves never, a session never focused as before, a jump 1.6 s after a hand-over, a menu up past its limit,
//         "scripted 0"); the player's stick turn and a recenter never a jump; each kind of hand-over alone, and a source switch, a recenter and the
//         window's front in a session never focused none.
//   C1-C2 the bare hands' calm (src/aimrules.h CalmStep, as xr_runtime.cpp runs it): the log's eight "Bare hands: allowed" times reproduced from its
//         scripted moments and its cutscene; with the new rule the menus never take the hands away, the real cutscene still does, and after the menu
//         the hands are back the frame the controllers are.
//   S1-S4 the wiring no test compiles, read from src\skin.cpp, hands.cpp, aim.cpp, xr_runtime.cpp, input.cpp beside the build folder this program was
//         built in (its own sources), else the working folder's.
//   G1-G6 carried gear the hands don't know (emptyhands.h kGear, 2026-12-02 night: the M224 mortar at Guillotine's start, the run's "Start, run 2"):
//         its name and draws told; the carry moment on with the gear hidden (never the knife's); each refusal; a gun in hand, the gear's draws not seen,
//         another weapon never on, the gear hidden only while on; the rifle's sleeping mechanics held off with it; a read missing a moment.
//   S5    its wiring: hands.cpp's reads (weapon.txt "emptygear", ON by default since the owner's play of 2026-12-03; "emptygear 0" off) and its
//         HandTargets::hideGear, skin.cpp's SetHands and the draw's GearPart (the player's own palette, the first-person stencil, then drawn in the
//         hands carrying it or left out: m224carrytest c8), the hands handed or not.

#include <windows.h>

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>

#include "../src/aimrules.h"
#include "../src/emptyhands.h"
#include "../src/slotkeys.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[2048];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

constexpr float kDeg = 3.14159265f / 180.0f;
// A clock time of the owner's log (hh:mm:ss.mmm) in milliseconds of the day.
constexpr uint64_t At(int h, int m, int s, int ms) {
    return ((static_cast<uint64_t>(h) * 60 + m) * 60 + s) * 1000 + ms;
}
constexpr double kFrameMs = 1000.0 / 72.0;

using emptyhands::Why;

// The owner's moment: Uprising's start, the knife alone in slot 0 and drawn by the game every frame, never a gun drawn, the controllers seen, no scene
// for a while, the Marines' gloves.
emptyhands::In Owner(uint64_t now) {
    emptyhands::In in;
    in.nowMs = now;
    in.handsOn = true;
    in.weaponKnown = true;
    in.knife = true;
    in.gunProfile = false;
    in.gunFramesAgo = -1;
    in.knifeFramesAgo = 0;
    in.knifeInHand = false;
    in.scripted = false;
    in.calm = true;
    in.bareArms = false;
    in.gloves = true;
    in.measuring = false;
    return in;
}

// ---- E: the gate ----
void RowsGate() {
    {
        emptyhands::State s;
        const emptyhands::Out o = emptyhands::Step(s, Owner(1000));
        // The kit's knife read as the game names it (Uprising's "Ammo: the soldier's slots: 0 Knife"): slotkeys' knife, never the machete.
        const bool kinds = slotkeys::KindOf(true, "Weapons/Knife/Knife") == slotkeys::Kind::kKnife &&
                           slotkeys::KindOf(true, "Weapons/Machete/Machete") == slotkeys::Kind::kMachete &&
                           slotkeys::KindOf(true, "Weapons/AKS74u/AKS74u") == slotkeys::Kind::kOther && slotkeys::KindOf(false, "") == slotkeys::Kind::kNone;
        Report("E1", "the owner's moment (Uprising's start: the knife alone, never a gun drawn, no scene, the Marines' gloves): empty hands on by default, "
                     "the knife hidden; the kit's knife read as the knife, never the machete",
               emptyhands::kDefault == emptyhands::Mode::kOn && o.on && o.hideKnife && o.why == Why::kNone && !o.going && kinds,
               "default %d, on %d, knife hidden %d, why %d, going %d, kinds %d", static_cast<int>(emptyhands::kDefault), o.on, o.hideKnife,
               static_cast<int>(o.why), o.going, kinds);
    }
    {
        // Each refusal, alone, against the owner's moment; in order where two come together.
        struct Case {
            const char* what;
            void (*set)(emptyhands::In&);
            Why want;
        };
        const Case cases[] = {
            {"emptyhands 0", [](emptyhands::In& in) { in.mode = emptyhands::Mode::kOff; }, Why::kOff},
            {"the mod's hands off", [](emptyhands::In& in) { in.handsOn = false; }, Why::kHandsOff},
            {"a scene (the stab's own: the game's arms)", [](emptyhands::In& in) { in.scripted = true; }, Why::kScripted},
            {"the calm after one", [](emptyhands::In& in) { in.calm = false; }, Why::kCalm},
            {"a bare-armed level", [](emptyhands::In& in) { in.bareArms = true; }, Why::kBareArms},
            {"another level's arm mesh (Dima's)", [](emptyhands::In& in) { in.gloves = false; }, Why::kNoGloves},
            {"knifehold measuring", [](emptyhands::In& in) { in.measuring = true; }, Why::kMeasuring},
            {"the knife drawn in a hand (knifehand)", [](emptyhands::In& in) { in.knifeInHand = true; }, Why::kKnifeInHand},
            {"a gun the game's weapon", [](emptyhands::In& in) { in.knife = false; }, Why::kNotKnife},
            {"free hands on a gun (a bridge)", [](emptyhands::In& in) { in.gunProfile = true; }, Why::kGun},
            {"a gun drawn this frame", [](emptyhands::In& in) { in.gunFramesAgo = 0; }, Why::kGun},
            {"a gun drawn 30 frames ago", [](emptyhands::In& in) { in.gunFramesAgo = 30; }, Why::kGun},
            {"a scene and a gun (the scene first)", [](emptyhands::In& in) { in.scripted = true, in.gunFramesAgo = 0; }, Why::kScripted},
            {"emptyhands 0 and a bare-armed level (off first)", [](emptyhands::In& in) { in.mode = emptyhands::Mode::kOff, in.bareArms = true; }, Why::kOff},
            {"the knife the weapon, its draws never seen (the gun before it still going down)", [](emptyhands::In& in) { in.knifeFramesAgo = -1; },
             Why::kKnifeNotDrawn},
            {"the knife's draws last seen 7 frames ago", [](emptyhands::In& in) { in.knifeFramesAgo = 7; }, Why::kKnifeNotDrawn},
            {"a gun drawn and the knife not drawn (the gun first)", [](emptyhands::In& in) { in.gunFramesAgo = 2, in.knifeFramesAgo = -1; }, Why::kGun},
        };
        int right = 0;
        std::string wrong;
        for (const Case& c : cases) {
            emptyhands::State s;
            emptyhands::In in = Owner(1000);
            c.set(in);
            const emptyhands::Out o = emptyhands::Step(s, in);
            const bool ok = !o.on && !o.hideKnife && o.why == c.want && emptyhands::WhyWords(o.why)[0] != 0;
            right += ok;
            if (!ok)
                wrong += std::string("; ") + c.what;
        }
        emptyhands::State s31;
        emptyhands::In in31 = Owner(1000);
        in31.gunFramesAgo = 31;
        const bool past = emptyhands::Step(s31, in31).on;
        emptyhands::State s3;
        emptyhands::In in3 = Owner(1000);
        in3.knifeFramesAgo = emptyhands::kKnifeFrames;
        const bool knife3 = emptyhands::Step(s3, in3).on;
        Report("E2", "each refusal (emptyhands 0, hands off, a scene, the calm after one, a bare-armed level, another arm mesh, knifehold, the knife in a "
                     "hand, a gun the weapon, free hands on a gun, a gun drawn 0 to 30 frames ago, the knife's own draws not seen in the last 6 frames) off "
                     "and said; a gun 31 frames ago on, the knife's draws 6 frames ago on",
               right == static_cast<int>(std::size(cases)) && past && knife3, "%d of %d%s; a gun 31 frames ago %d; the knife 6 frames ago %d", right,
               static_cast<int>(std::size(cases)), wrong.c_str(), past, knife3);
    }
    {
        // Nothing changes once a gun is in hand: 200000 random frames, every input at random; with a gun in hand (free hands' profile, or one drawn in
        // the last 30 frames) never on; with another weapon the game's (not the knife), not going, never on and the knife never hidden; with the knife's
        // own draws not seen in the last 6 frames never on (whatever the game draws then, a gun the mod doesn't stamp too, it's the game's arms that hold
        // it); through a switch's bridge (free hands on a gun none drawn for over 30 frames) the knife never hidden.
        std::mt19937 rng(20261202);
        std::uniform_int_distribution<int> coin(0, 1), ago(-1, 60), knifeAgo(-1, 12);
        int gunFrames = 0, gunOn = 0, otherFrames = 0, otherTouched = 0, undrawnFrames = 0, undrawnOn = 0, bridgeFrames = 0, bridgeHidden = 0;
        emptyhands::State s;
        uint64_t now = 1000;
        for (int i = 0; i < 200000; ++i) {
            now += 14;
            emptyhands::In in;
            in.mode = coin(rng) ? emptyhands::Mode::kOn : emptyhands::Mode::kOff;
            in.nowMs = now;
            in.handsOn = coin(rng), in.weaponKnown = coin(rng) || coin(rng), in.knife = coin(rng), in.gunProfile = coin(rng) && coin(rng);
            in.gunFramesAgo = ago(rng);
            in.knifeFramesAgo = knifeAgo(rng);
            in.knifeInHand = coin(rng) && coin(rng), in.scripted = coin(rng) && coin(rng), in.calm = coin(rng) || coin(rng);
            in.bareArms = coin(rng) && coin(rng), in.gloves = coin(rng) || coin(rng), in.measuring = coin(rng) && coin(rng) && coin(rng);
            const bool freeOn = coin(rng);
            const emptyhands::Out o = emptyhands::Step(s, in, freeOn);
            if (in.gunProfile || (in.gunFramesAgo >= 0 && in.gunFramesAgo <= emptyhands::kGunFrames)) {
                ++gunFrames;
                gunOn += o.on;
            }
            if (in.weaponKnown && !in.knife && !o.going) {
                ++otherFrames;
                otherTouched += o.on || o.hideKnife;
            }
            if (!(in.knifeFramesAgo >= 0 && in.knifeFramesAgo <= emptyhands::kKnifeFrames)) {
                ++undrawnFrames;
                undrawnOn += o.on;
            }
            if (in.gunProfile && in.gunFramesAgo > emptyhands::kGunFrames) {
                ++bridgeFrames;
                bridgeHidden += o.hideKnife;
            }
        }
        Report("E3", "a gun in hand changes nothing: 200000 random frames, every input at random: with a gun held or drawn in the last 30 frames never on; "
                     "with another weapon the game's (not going away from the knife) never on and the knife never hidden; with the knife's own draws not "
                     "seen in the last 6 frames never on; through a switch's bridge the knife never hidden (the game's arm keeps it)",
               gunFrames > 10000 && gunOn == 0 && otherFrames > 10000 && otherTouched == 0 && undrawnFrames > 10000 && undrawnOn == 0 && bridgeFrames > 1000 &&
                   bridgeHidden == 0,
               "gun frames %d, on in %d; another weapon's %d, touched in %d; the knife not drawn %d, on in %d; a bridge %d, the knife hidden in %d",
               gunFrames, gunOn, otherFrames, otherTouched, undrawnFrames, undrawnOn, bridgeFrames, bridgeHidden);
    }
    {
        // The knife going away (B, the hip's put-back, a kit): the game's weapon a gun at the key, the knife drawn 0.7 s more as the game lowers it, the
        // gun drawn 0.9 s on: the hands the player's and the knife hidden from the key while the knife's draws go on, off within 6 frames of its last
        // (the game's arms between), off for the gun.
        emptyhands::State s;
        uint64_t now = 1000;
        emptyhands::Step(s, Owner(now));
        int goingFrames = 0, lastGoingAt = 0, lastKnifeAt = 0, knifeAgo = 0;
        bool offAtGun = false, startedGoing = false;
        Why between = Why::kNone;
        for (int f = 1; f <= 200; ++f) {
            now = 1000 + static_cast<uint64_t>(f * kFrameMs);
            emptyhands::In in = Owner(now);
            in.knife = false;  // the gun's key: the game's weapon another
            if (now < 1700) {  // the knife drawn as the game lowers it
                knifeAgo = 0;
                lastKnifeAt = static_cast<int>(now - 1000);
            } else {
                ++knifeAgo;
            }
            in.knifeFramesAgo = knifeAgo;
            in.gunFramesAgo = now >= 1900 ? 0 : -1;  // its first draw 0.9 s on
            const emptyhands::Out o = emptyhands::Step(s, in);
            if (o.going) {
                ++goingFrames, lastGoingAt = static_cast<int>(now - 1000);
                startedGoing = startedGoing || f == 1;
            } else if (now < 1900 && between == Why::kNone) {
                between = o.why;
            }
            if (now >= 1900 && !offAtGun)
                offAtGun = !o.on && !o.hideKnife;
        }
        // The knife's draws going on with no gun drawn at all: kept kGoingMs, then off (the knife isn't the weapon).
        emptyhands::State t;
        emptyhands::Step(t, Owner(1000));
        int keptMs = 0;
        Why after = Why::kNone;
        for (int f = 1; f <= 200; ++f) {
            now = 1000 + static_cast<uint64_t>(f * kFrameMs);
            emptyhands::In in = Owner(now);
            in.knife = false;
            const emptyhands::Out o = emptyhands::Step(t, in);
            if (o.on)
                keptMs = static_cast<int>(now - 1000);
            else if (after == Why::kNone)
                after = o.why;
        }
        // Never from off: a gun up first, the knife not the weapon; nothing kept.
        emptyhands::State u;
        emptyhands::In first = Owner(1000);
        first.knife = false;
        const bool fromOff = !emptyhands::Step(u, first).on && !emptyhands::Step(u, first).going;
        const bool lastRight = lastGoingAt > lastKnifeAt && lastGoingAt <= lastKnifeAt + static_cast<int>((emptyhands::kKnifeFrames + 1) * kFrameMs);
        Report("E4", "the knife going away to a gun: the hands kept the player's and the knife hidden from the key while the knife's own draws go on (0.7 s), "
                     "off within 6 frames of its last draw (the game's arms till the gun), off for the gun; its draws going on with no gun drawn kept 1.5 s "
                     "at most; never from off",
               startedGoing && lastRight && between == Why::kNotKnife && offAtGun && keptMs <= static_cast<int>(emptyhands::kGoingMs) &&
                   keptMs > static_cast<int>(emptyhands::kGoingMs) - 20 && after == Why::kNotKnife && fromOff,
               "going from the first frame %d, the knife's last draw at +%d ms, the last going at +%d ms (%d frames), then %s; off for the gun %d; with no gun "
               "kept %d ms then %s; from off %d",
               startedGoing, lastKnifeAt, lastGoingAt, goingFrames, emptyhands::WhyWords(between), offAtGun, keptMs, emptyhands::WhyWords(after), fromOff);
    }
    {
        // The game's weapon not read for a moment (a frame's gap, a load's first frames): the last answer kept 0.3 s, then off.
        emptyhands::State s;
        emptyhands::Step(s, Owner(1000));
        emptyhands::In gap = Owner(1014);
        gap.weaponKnown = false, gap.knife = false;
        const bool oneFrame = emptyhands::Step(s, gap).on;
        gap.nowMs = 1014 + 290;
        const bool held = emptyhands::Step(s, gap).on;
        gap.nowMs = 1014 + 300;
        const emptyhands::Out gone = emptyhands::Step(s, gap);
        emptyhands::Out back = emptyhands::Step(s, Owner(1400));
        Report("E5", "the game's weapon not read a moment: the hands kept 0.3 s (a frame's gap is no switch), then off; back with the read",
               oneFrame && held && !gone.on && gone.why == Why::kNotKnife && back.on, "a frame %d, 290 ms %d, 300 ms %d (%s), back %d", oneFrame, held,
               gone.on, emptyhands::WhyWords(gone.why), back.on);
    }
    {
        // A switch to the knife (the knife already the game's weapon, raised and drawn). Its first 30 frames after the gun's last draw: free hands drawn on
        // the gun (DrawArms and DrawLauncherRig place the arms with a gun drawn lately), so the knife hidden, never the game's knife at the view beside the
        // mod's hands. The bridge after (free hands keep the gun 0.5 s with none drawn for over 30 frames): the arms are the game's again (neither draw
        // places them), so the game's arm keeps its knife: nothing hidden (the review of 2026-12-02: hidden there, the game's arm raised no knife).
        // Without free hands on, a gun up, or a scene: nothing hidden.
        emptyhands::State s;
        emptyhands::In in = Owner(1000);
        in.gunProfile = true, in.gunFramesAgo = 10;
        const emptyhands::Out early = emptyhands::Step(s, in, true);
        emptyhands::State b;
        in.gunFramesAgo = 40;
        const emptyhands::Out bridged = emptyhands::Step(b, in, true);
        emptyhands::State t;
        in.gunFramesAgo = 10;
        const emptyhands::Out notFree = emptyhands::Step(t, in, false);
        emptyhands::State u;
        in.knife = false;
        const emptyhands::Out gunUp = emptyhands::Step(u, in, true);
        emptyhands::State v;
        emptyhands::In scene = Owner(1000);
        scene.gunProfile = true, scene.gunFramesAgo = 10, scene.scripted = true;
        const emptyhands::Out inScene = emptyhands::Step(v, scene, true);
        Report("E6", "a switch to the knife: in the gun's 30 frames after its last draw (free hands drawn on it) the knife hidden; through the bridge after (the "
                     "arms the game's again) the game's arm keeps its knife, nothing hidden; free hands off, a gun up, or a scene: nothing hidden",
               !early.on && early.hideKnife && !bridged.on && !bridged.hideKnife && !notFree.hideKnife && !gunUp.hideKnife && !inScene.hideKnife,
               "30 frames: on %d hidden %d; the bridge: on %d hidden %d; free hands off: hidden %d; a gun up: hidden %d; a scene: hidden %d", early.on,
               early.hideKnife, bridged.on, bridged.hideKnife, notFree.hideKnife, gunUp.hideKnife, inScene.hideKnife);
    }
    {
        // The finished missions with their kits, as played in VR by default (B "slotkeys 0"; the knife's holster at the rib cage only by a hand's squeeze
        // there, none in these kits' play; S4 reads them): the game's weapon is a gun (slotkeys' "other") or the level's arms are bare. Semper Fidelis and
        // The Great Destroyer: bare arms (their knife fight and interrogation scripted besides); Operation Swordbreaker: the M4A1; Rock and a Hard Place:
        // the M416, the SMAW, the Stinger.
        struct Kit {
            const char* level;
            const char* weapon;
            bool bare;
        };
        const Kit kits[] = {{"Semper Fidelis", "Weapons/M1911/M1911", true},      {"Semper Fidelis (its fight)", "Weapons/Knife/Knife", true},
                            {"Operation Swordbreaker", "Weapons/M4A1/M4A1", false}, {"Rock and a Hard Place", "Weapons/M416/M416", false},
                            {"Rock and a Hard Place", "Weapons/SMAW/SMAW", false},  {"The Great Destroyer", "Weapons/Handcuffs/Handcuff", true},
                            {"The Great Destroyer", "Weapons/M9/M9", true}};
        int off = 0;
        std::string wrong;
        for (const Kit& k : kits) {
            emptyhands::State s;
            emptyhands::In in = Owner(1000);
            in.knife = slotkeys::KindOf(true, k.weapon) == slotkeys::Kind::kKnife;
            in.bareArms = k.bare;
            in.gloves = !k.bare;
            const emptyhands::Out o = emptyhands::Step(s, in);
            off += !o.on && !o.hideKnife;
            if (o.on || o.hideKnife)
                wrong += std::string("; ") + k.level + " " + k.weapon;
        }
        Report("E7", "the finished missions' kits as played in VR (Semper Fidelis, Swordbreaker, Rock and a Hard Place, The Great Destroyer): never on, "
                     "nothing hidden",
               off == static_cast<int>(std::size(kits)), "%d of %d off%s", off, static_cast<int>(std::size(kits)), wrong.c_str());
    }
    {
        // A gun the mod doesn't stamp (no row, or an opt-in row without its word: the 870 without "pumpbyhand"): never "a gun drawn" to the gate, free
        // hands asleep on it. (a) Gun to knife: the game's weapon the knife at the key while the game lowers that gun 0.7 s (the knife's draws not yet),
        // then the knife's draws: off and nothing hidden till the knife's first draw (the game's arms with its gun), on from it. (b) Knife to that gun: on
        // while the knife's draws go on as it's lowered (0.5 s), off within 6 frames of its last, never on while that gun alone is drawn (2 s). By the
        // weapon alone (the knife's own draws not asked, as the review found the rule): on from the key all through that gun's 0.7 s, and kept 1.5 s as
        // that gun came up with no hand on it.
        auto run = [](bool byDraws, int& onA, bool& onAtKnife, int& onB, int& lastOnB) {
            emptyhands::State s;
            onA = 0, onAtKnife = false, onB = 0, lastOnB = 0;
            for (int f = 1; f <= 80; ++f) {  // (a): frames 1-50 that gun lowered, the knife's draws from frame 51
                emptyhands::In in = Owner(1000 + static_cast<uint64_t>(f * kFrameMs));
                in.knifeFramesAgo = byDraws && f <= 50 ? -1 : 0;
                const emptyhands::Out o = emptyhands::Step(s, in);
                if (f <= 50)
                    onA += o.on || o.hideKnife;
                if (f == 52)
                    onAtKnife = o.on;
            }
            int knifeAgo = 0;
            for (int f = 81; f <= 260; ++f) {  // (b): frames 81-116 the knife lowered, then that gun alone
                emptyhands::In in = Owner(1000 + static_cast<uint64_t>(f * kFrameMs));
                in.knife = false;
                knifeAgo = f <= 116 ? 0 : knifeAgo + 1;
                in.knifeFramesAgo = byDraws ? knifeAgo : 0;
                const emptyhands::Out o = emptyhands::Step(s, in);
                if (o.on)
                    lastOnB = f;
                if (f > 116 + emptyhands::kKnifeFrames)
                    onB += o.on || o.hideKnife;
            }
        };
        int nowA = 0, nowB = 0, nowLast = 0, oldA = 0, oldB = 0, oldLast = 0;
        bool nowAtKnife = false, oldAtKnife = false;
        run(true, nowA, nowAtKnife, nowB, nowLast);
        run(false, oldA, oldAtKnife, oldB, oldLast);
        Report("E8", "a gun the mod doesn't stamp (the 870 without pumpbyhand): to the knife, off and nothing hidden while the game lowers that gun, on from "
                     "the knife's first draw; to that gun, on only while the knife's draws go on, never while that gun alone is drawn; by the weapon alone "
                     "(the rule before) the hands were the player's with that gun at the view, no hand on it, both ways",
               nowA == 0 && nowAtKnife && nowB == 0 && nowLast >= 116 && nowLast <= 116 + emptyhands::kKnifeFrames && oldA == 50 && oldB > 60,
               "now: on in %d of that gun's 50 frames going down, on at the knife %d, on in %d frames of that gun alone, the last at frame %d (the knife's "
               "last 116); the weapon alone: %d of 50, %d frames of that gun alone",
               nowA, nowAtKnife, nowB, nowLast, oldA, oldB);
    }
    {
        // The M416's sleeping mechanics held off with the knife up and no gun in hand (emptyhands::GunAsleep, hands.cpp's gunAsleep: Support's handguard and
        // the steer and blend that come of it, the pistol grip's blend, the charging handle, the shape's push): the owner's moment, so a left squeeze where
        // a rifle's handguard would be (15 cm above, 25-47 cm ahead of the right hand) takes nothing; a scene or the calm after one with the knife up (the
        // game's arms drawn: nothing seen changes); the knife going away while its draws go on; the game's weapon not read a moment. Not (as before): a
        // gun's profile, a gun drawn 0 to 30 frames ago, another weapon, the knife not drawn, "emptyhands 0", the hands off, a bare-armed level.
        int right = 0;
        std::string wrong;
        auto expect = [&](const char* what, bool got, bool want) {
            right += got == want;
            if (got != want)
                wrong += std::string("; ") + what;
        };
        emptyhands::State s;
        expect("the owner's moment", emptyhands::GunAsleep(s, Owner(1000)), true);
        {
            emptyhands::In in = Owner(1000);
            in.scripted = true;
            expect("a scene", emptyhands::GunAsleep(s, in), true);
            in = Owner(1000), in.calm = false;
            expect("the calm after one", emptyhands::GunAsleep(s, in), true);
            in = Owner(1000), in.gunProfile = true;
            expect("a gun's profile", emptyhands::GunAsleep(s, in), false);
            in = Owner(1000), in.gunFramesAgo = 0;
            expect("a gun drawn now", emptyhands::GunAsleep(s, in), false);
            in = Owner(1000), in.gunFramesAgo = 30;
            expect("a gun drawn 30 frames ago", emptyhands::GunAsleep(s, in), false);
            in = Owner(1000), in.gunFramesAgo = 31;
            expect("a gun drawn 31 frames ago", emptyhands::GunAsleep(s, in), true);
            in = Owner(1000), in.knife = false;
            expect("another weapon", emptyhands::GunAsleep(s, in), false);
            in = Owner(1000), in.knifeFramesAgo = -1;
            expect("the knife not drawn", emptyhands::GunAsleep(s, in), false);
            in = Owner(1000), in.mode = emptyhands::Mode::kOff;
            expect("emptyhands 0", emptyhands::GunAsleep(s, in), false);
            in = Owner(1000), in.handsOn = false;
            expect("the hands off", emptyhands::GunAsleep(s, in), false);
            in = Owner(1000), in.bareArms = true;
            expect("a bare-armed level", emptyhands::GunAsleep(s, in), false);
        }
        {
            emptyhands::State g;
            emptyhands::Step(g, Owner(1000));
            emptyhands::In away = Owner(1014);
            away.knife = false;  // the gun's key, the knife still drawn as it's lowered
            emptyhands::Step(g, away);
            away.nowMs = 1028;
            expect("the knife going away, its draws on", emptyhands::GunAsleep(g, away), true);
            away.knifeFramesAgo = emptyhands::kKnifeFrames + 1;
            emptyhands::Step(g, away);
            expect("the knife gone (its draws 7 frames ago)", emptyhands::GunAsleep(g, away), false);
            emptyhands::State r;
            emptyhands::Step(r, Owner(1000));
            emptyhands::In unread = Owner(1014);
            unread.weaponKnown = false, unread.knife = false;
            expect("the game's weapon not read a moment", emptyhands::GunAsleep(r, unread), true);
        }
        Report("E9", "the rifle's sleeping mechanics (its handguard, pistol grip, charging handle, shape) held off with the knife up and no gun in hand: the "
                     "owner's moment, a scene, the calm, the knife going away, a read missing; never with a gun held or drawn 0-30 frames ago, another weapon, "
                     "the knife not drawn, emptyhands 0, the hands off, a bare-armed level",
               right == 15, "%d of 15%s", right, wrong.c_str());
    }
}

// ---- G: carried gear the hands don't know (the M224 mortar) ----
// Guillotine's start after the trench scene: the M224 alone in slot 0, its draws (13155/0, 696/13155, 13851/13851) every frame, never a gun drawn, no
// scene, the Marines' gloves (GUILLOTINE_RUN_2026-12-02.md, "Start, run 2").
emptyhands::In Carry(uint64_t now) {
    emptyhands::In in = Owner(now);
    in.knife = false;
    in.knifeFramesAgo = -1;
    in.gear = emptyhands::GearOf("Weapons/Gadgets/M224/M224_SPOnly");
    in.gearFramesAgo = 0;
    return in;
}
void RowsGear() {
    {
        const bool names = emptyhands::GearOf("Weapons/Gadgets/M224/M224_SPOnly") == 0 && emptyhands::GearOf("weapons/gadgets/m224/m224_sponly") == 0 &&
                           emptyhands::GearOf("Weapons/Knife/Knife") < 0 && emptyhands::GearOf("Weapons/SCAR-H/SCAR-H") < 0 &&
                           emptyhands::GearOf("Weapons/Gadgets/M224/M224") < 0 && emptyhands::GearOf(nullptr) < 0 && emptyhands::GearOf("") < 0;
        const bool draws = emptyhands::GearDrawOf(13155, 0) == 0 && emptyhands::GearDrawOf(696, 13155) == 0 && emptyhands::GearDrawOf(13851, 13851) == 0 &&
                           emptyhands::GearDrawOf(13155, 1) < 0 && emptyhands::GearDrawOf(13755, 15051) < 0 && emptyhands::GearDrawOf(15030, 0) < 0;
        Report("G1", "carried gear told: the M224 mortar's blueprint in any case, never the knife, a gun or another M224; its three draws (body, round, depth), "
                     "never the gloves' or a gun's",
               names && draws && emptyhands::kGearCount == 1, "names %d, draws %d, %d gear", names, draws, emptyhands::kGearCount);
    }
    {
        emptyhands::State s;
        const emptyhands::Out o = emptyhands::Step(s, Carry(1000));
        Report("G2", "the mortar carry (the M224 up and drawn, no gun, no scene, the Marines' gloves): your own hands at the controllers, the mortar's draws "
                     "left out, the knife's not touched",
               o.on && o.hideGear && o.gear == 0 && !o.hideKnife && o.why == Why::kNone && !o.going, "on %d, gear hidden %d (%d), knife hidden %d, why %d",
               o.on, o.hideGear, o.gear, o.hideKnife, static_cast<int>(o.why));
    }
    {
        struct Case {
            const char* what;
            void (*set)(emptyhands::In&);
            Why want;
        };
        const Case cases[] = {
            {"emptyhands 0", [](emptyhands::In& in) { in.mode = emptyhands::Mode::kOff; }, Why::kOff},
            {"the mod's hands off", [](emptyhands::In& in) { in.handsOn = false; }, Why::kHandsOff},
            {"its scene (DeployMortar: the player an actor)", [](emptyhands::In& in) { in.scripted = true; }, Why::kScripted},
            {"the calm after the trench scene", [](emptyhands::In& in) { in.calm = false; }, Why::kCalm},
            {"a bare-armed level", [](emptyhands::In& in) { in.bareArms = true; }, Why::kBareArms},
            {"another level's arm mesh", [](emptyhands::In& in) { in.gloves = false; }, Why::kNoGloves},
            {"free hands on a gun (a bridge)", [](emptyhands::In& in) { in.gunProfile = true; }, Why::kGun},
            {"a gun drawn 10 frames ago", [](emptyhands::In& in) { in.gunFramesAgo = 10; }, Why::kGun},
            {"its draws never seen (the scene's kit still going down)", [](emptyhands::In& in) { in.gearFramesAgo = -1; }, Why::kGearNotDrawn},
            {"its draws last seen 7 frames ago", [](emptyhands::In& in) { in.gearFramesAgo = 7; }, Why::kGearNotDrawn},
            {"another weapon (the SCAR-H after the scene)", [](emptyhands::In& in) { in.gear = -1; }, Why::kNotKnife},
        };
        int right = 0;
        std::string wrong;
        for (const Case& c : cases) {
            emptyhands::State st;
            emptyhands::In in = Carry(1000);
            c.set(in);
            const emptyhands::Out o = emptyhands::Step(st, in);
            const bool ok = !o.on && !o.hideGear && !o.hideKnife && o.gear < 0 && o.why == c.want && emptyhands::WhyWords(o.why)[0] != 0;
            right += ok;
            if (!ok)
                wrong += std::string("; ") + c.what;
        }
        // The knife's own refusals aren't the gear's: knifehold measuring and the knife-in-the-hand's word don't keep the hands from it.
        emptyhands::State a, b;
        emptyhands::In measuring = Carry(1000), inHand = Carry(1000);
        measuring.measuring = true, inHand.knifeInHand = true;
        const bool notKnifes = emptyhands::Step(a, measuring).on && emptyhands::Step(b, inHand).on;
        Report("G3", "each refusal with the mortar up (emptyhands 0, hands off, its scene, the calm, a bare-armed level, another arm mesh, a gun held or drawn, "
                     "its draws not seen, another weapon): off, nothing hidden; the knife's own (knifehold, the knife in a hand) never the gear's",
               right == 11 && notKnifes, "%d of 11%s; the knife's refusals not the gear's %d", right, wrong.c_str(), notKnifes);
    }
    {
        std::mt19937 rng(20261202);
        std::uniform_int_distribution<int> coin(0, 1), ago(-1, 40), gearAgo(-1, 9), gearPick(-1, 0);
        int gunFrames = 0, gunOn = 0, undrawn = 0, undrawnGearOn = 0, hiddenOff = 0, otherFrames = 0, otherTouched = 0, frames = 0, gearOn = 0;
        emptyhands::State st;
        uint64_t now = 1000;
        for (int i = 0; i < 200000; ++i) {
            now += 14;
            emptyhands::In in;
            in.mode = coin(rng) || coin(rng) ? emptyhands::Mode::kOn : emptyhands::Mode::kOff;
            in.nowMs = now;
            in.handsOn = coin(rng) || coin(rng), in.weaponKnown = coin(rng) || coin(rng), in.knife = coin(rng) && coin(rng);
            in.gunProfile = coin(rng) && coin(rng), in.gunFramesAgo = ago(rng), in.knifeFramesAgo = gearAgo(rng);
            in.scripted = coin(rng) && coin(rng), in.calm = coin(rng) || coin(rng), in.bareArms = coin(rng) && coin(rng) && coin(rng);
            in.gloves = coin(rng) || coin(rng), in.gear = gearPick(rng), in.gearFramesAgo = gearAgo(rng);
            const emptyhands::Out o = emptyhands::Step(st, in, coin(rng));
            ++frames;
            gearOn += o.on && o.gear >= 0;
            if (in.gunProfile || (in.gunFramesAgo >= 0 && in.gunFramesAgo <= emptyhands::kGunFrames)) {
                ++gunFrames;
                gunOn += o.on;
            }
            if (in.weaponKnown && !in.knife && in.gear >= 0 && !(in.gearFramesAgo >= 0 && in.gearFramesAgo <= emptyhands::kKnifeFrames)) {
                ++undrawn;
                undrawnGearOn += o.on && o.gear >= 0;
            }
            hiddenOff += o.hideGear && !o.on;
            if (in.weaponKnown && !in.knife && in.gear < 0 && !o.going) {
                ++otherFrames;
                otherTouched += o.hideGear || (o.on && o.gear >= 0);
            }
        }
        Report("G4", "200000 random frames with the mortar or not: with a gun held or drawn in the last 30 frames never on; the mortar up but its draws not "
                     "seen lately never on for it; its draws hidden only while on; another weapon never the gear's",
               gunFrames > 10000 && gunOn == 0 && undrawn > 1000 && undrawnGearOn == 0 && hiddenOff == 0 && otherFrames > 1000 && otherTouched == 0 && gearOn > 100,
               "%d frames (on for the gear in %d); a gun %d, on in %d; the mortar not drawn %d, on in %d; hidden while off %d; another weapon %d, touched %d",
               frames, gearOn, gunFrames, gunOn, undrawn, undrawnGearOn, hiddenOff, otherFrames, otherTouched);
    }
    {
        emptyhands::State st;
        emptyhands::Step(st, Carry(1000));
        emptyhands::In carry = Carry(1014), drawnGun = Carry(1014), notDrawn = Carry(1014), off = Carry(1014), unread = Carry(1014);
        drawnGun.gunFramesAgo = 3, notDrawn.gearFramesAgo = 8, off.mode = emptyhands::Mode::kOff;
        unread.weaponKnown = false, unread.gear = -1;
        const bool asleep = emptyhands::GunAsleep(st, carry) && !emptyhands::GunAsleep(st, drawnGun) && !emptyhands::GunAsleep(st, notDrawn) &&
                            !emptyhands::GunAsleep(st, off) && emptyhands::GunAsleep(st, unread);
        // Its line names what is up (hands.cpp: "Hands: %s up, no gun in hand"; the review of lane-next-1202, its second finding): the mortar, through the
        // read missing too; the knife with the knife up.
        emptyhands::State knifeSt;
        emptyhands::Step(knifeSt, Owner(1000));
        const std::string carried = emptyhands::UpName(st, carry), missed = emptyhands::UpName(st, unread), knife = emptyhands::UpName(knifeSt, Owner(1014));
        const bool named = carried == "the M224 mortar" && missed == "the M224 mortar" && knife == "the knife";
        Report("G5", "the rifle's sleeping mechanics held off with the mortar up and drawn (and through a read missing a moment); not with a gun drawn, the "
                     "mortar not drawn, emptyhands 0; the line names what is up (the mortar, through the missed read too; the knife)",
               asleep && named, "asleep %d; named \"%s\", \"%s\" missed, \"%s\" with the knife", asleep, carried.c_str(), missed.c_str(), knife.c_str());
    }
    {
        emptyhands::State st;
        const bool first = emptyhands::Step(st, Carry(1000)).on;
        emptyhands::In gap = Carry(1100);
        gap.weaponKnown = false, gap.gear = -1;
        const emptyhands::Out kept = emptyhands::Step(st, gap);
        gap.nowMs = 1450;
        const emptyhands::Out gone = emptyhands::Step(st, gap);
        const emptyhands::Out back = emptyhands::Step(st, Carry(1470));
        Report("G6", "the game's weapon not read a moment with the mortar up: the hands kept, the mortar hidden, 0.3 s; then off; back with the read",
               first && kept.on && kept.hideGear && !gone.on && !gone.hideGear && back.on && back.hideGear, "first %d, kept %d (hidden %d), gone %d, back %d",
               first, kept.on, kept.hideGear, gone.on, back.on);
    }
}

// ---- D: the arms' draw choice ----
// skin.cpp's DrawArms gate as it stands (S1 reads it there word for word): the arms' draw is left to the game (false) only with none of the mod's reasons
// to draw it: a part of the gun, the M416 drawn lately, the knife in a hand, the grenade throw's hold, empty hands.
bool ArmsTheMods(bool gunPart, bool rifleLately, int knifeHandsNow, bool throwHold, bool emptyHands) {
    return !(!gunPart && !rifleLately && knifeHandsNow < 0 && !throwHold && !emptyHands);
}
bool ArmsTheModsBefore(bool gunPart, bool rifleLately, int knifeHandsNow, bool throwHold) {
    return !(!gunPart && !rifleLately && knifeHandsNow < 0 && !throwHold);
}
void RowsDraw() {
    // The owner's frame: the knife only (no M416 drawn, no knife in a hand, no throw): before, the game's own arm (every arms' draw as the game sent it,
    // the knife at the view); now the mod's, empty hands on. With a gun's frames or another reason, both the same.
    const bool before = ArmsTheModsBefore(false, false, -1, false), now = ArmsTheMods(false, false, -1, false, true);
    int same = 0, cases = 0;
    for (int part = 0; part < 2; ++part)
        for (int rifle = 0; rifle < 2; ++rifle)
            for (int knife = -1; knife < 2; ++knife)
                for (int hold = 0; hold < 2; ++hold) {
                    ++cases;
                    same += ArmsTheMods(part, rifle, knife, hold, false) == ArmsTheModsBefore(part, rifle, knife, hold);
                }
    Report("D1", "the arms' draw with the knife only: before, left to the game (its arm and knife at the view, head-locked, both eyes); now the mod's "
                 "(empty hands); without empty hands every case as before",
           !before && now && same == cases, "before: the mod's %d; now %d; without empty hands %d of %d as before", before, now, same, cases);
}

// ---- A: the jumps ----
// The owner's session as its log has it, at 72 frames a second: the VR session's focus (state 5 focused, 4 out of focus), the aim's source switches
// (aim::Reset), the game's window coming back to the front ("bf3 back in front"), and the seven jumps read as scripted moments.
struct Event {
    uint64_t at;
    enum Kind { kFocus, kUnfocus, kReset, kFrontBack, kFrontGone, kJump } kind;
    float degrees;  // a jump's
};
// From build\logs\bf3vr_1202owner_1356.log (the window's leaving the front is not in the log: taken at the menu's opening, which only adds a hand-over).
const Event kOwner[] = {
    {At(13, 48, 52, 446), Event::kFocus, 0},     {At(13, 48, 52, 460), Event::kReset, 0},  // Aiming with the right controller
    {At(13, 49, 6, 849), Event::kUnfocus, 0},    {At(13, 49, 6, 850), Event::kReset, 0},
    {At(13, 49, 27, 712), Event::kFocus, 0},     {At(13, 49, 27, 713), Event::kReset, 0},
    {At(13, 49, 29, 800), Event::kUnfocus, 0},   {At(13, 49, 29, 800), Event::kReset, 0},
    {At(13, 50, 8, 627), Event::kFocus, 0},      {At(13, 50, 8, 628), Event::kReset, 0},
    {At(13, 50, 9, 620), Event::kReset, 0},      {At(13, 50, 9, 628), Event::kUnfocus, 0},
    {At(13, 50, 11, 99), Event::kFocus, 0},      {At(13, 50, 11, 99), Event::kReset, 0},
    {At(13, 50, 12, 659), Event::kUnfocus, 0},   {At(13, 50, 12, 659), Event::kReset, 0},   {At(13, 50, 12, 659), Event::kFrontGone, 0},
    {At(13, 50, 14, 164), Event::kFrontBack, 0}, {At(13, 50, 14, 182), Event::kJump, 114.3f},
    {At(13, 50, 15, 217), Event::kFocus, 0},     {At(13, 50, 15, 218), Event::kReset, 0},
    {At(13, 50, 51, 837), Event::kReset, 0},     {At(13, 50, 51, 844), Event::kUnfocus, 0}, {At(13, 50, 51, 976), Event::kJump, 147.3f},
    {At(13, 51, 37, 850), Event::kFocus, 0},     {At(13, 51, 37, 853), Event::kReset, 0},
    {At(13, 51, 40, 466), Event::kUnfocus, 0},   {At(13, 51, 40, 467), Event::kReset, 0},   {At(13, 51, 40, 467), Event::kFrontGone, 0},
    {At(13, 51, 45, 519), Event::kFrontBack, 0}, {At(13, 51, 45, 572), Event::kJump, 76.6f},
    {At(13, 51, 46, 296), Event::kFocus, 0},     {At(13, 51, 46, 296), Event::kReset, 0},
    {At(13, 51, 54, 304), Event::kUnfocus, 0},   {At(13, 51, 54, 305), Event::kReset, 0},   {At(13, 51, 54, 399), Event::kJump, 116.2f},
    {At(13, 52, 20, 318), Event::kFocus, 0},     {At(13, 52, 20, 320), Event::kReset, 0},
    {At(13, 52, 20, 977), Event::kUnfocus, 0},   {At(13, 52, 20, 977), Event::kReset, 0},
    {At(13, 52, 22, 553), Event::kFocus, 0},     {At(13, 52, 22, 554), Event::kReset, 0},
    {At(13, 53, 13, 149), Event::kUnfocus, 0},   {At(13, 53, 13, 150), Event::kReset, 0},
    {At(13, 53, 20, 526), Event::kFocus, 0},     {At(13, 53, 20, 527), Event::kReset, 0},
    {At(13, 53, 32, 818), Event::kReset, 0},     {At(13, 53, 32, 818), Event::kFrontGone, 0}, {At(13, 53, 32, 828), Event::kUnfocus, 0},
    {At(13, 53, 32, 929), Event::kJump, 117.9f},
    {At(13, 53, 44, 646), Event::kFrontBack, 0}, {At(13, 53, 44, 693), Event::kJump, 166.5f},
    {At(13, 53, 46, 935), Event::kJump, 77.8f},  // ("the game moved the look yaw itself in 1 frames (by up to 77.82 degrees)", the menu still up)
    {At(13, 53, 47, 421), Event::kFocus, 0},     {At(13, 53, 47, 422), Event::kReset, 0},
    {At(13, 54, 50, 437), Event::kReset, 0},     {At(13, 54, 50, 442), Event::kUnfocus, 0},
    {At(13, 54, 56, 214), Event::kFocus, 0},     {At(13, 54, 56, 224), Event::kReset, 0},   {At(13, 54, 56, 492), Event::kReset, 0},  // (the runtime's recenter)
    {At(13, 55, 11, 559), Event::kReset, 0},     {At(13, 55, 11, 581), Event::kUnfocus, 0}, {At(13, 55, 11, 594), Event::kJump, 37.9f},
};

struct Span {
    uint64_t from, to;
};
// The log's scripted moments ("the game turned the look yaw itself" to "the game left the look yaw alone") and its cutscene (a scene of its own: "the game
// draws from a scripted camera" to "the head's turn is in the game's camera again"), and its "Bare hands: allowed" after each.
const Span kScripted[] = {{At(13, 50, 14, 182), At(13, 50, 19, 533)}, {At(13, 50, 51, 976), At(13, 50, 54, 204)}, {At(13, 51, 45, 572), At(13, 51, 50, 2)},
                          {At(13, 51, 54, 399), At(13, 51, 56, 608)}, {At(13, 53, 32, 929), At(13, 53, 35, 314)}, {At(13, 53, 44, 693), At(13, 53, 49, 726)},
                          {At(13, 55, 11, 594), At(13, 55, 13, 785)}};
const Span kCutscene = {At(13, 52, 51, 24), At(13, 53, 3, 525)};
const uint64_t kAllowedAt[] = {At(13, 50, 22, 545), At(13, 50, 57, 225), At(13, 51, 53, 16), At(13, 51, 59, 645), At(13, 53, 4, 32),
                               At(13, 53, 38, 335), At(13, 53, 52, 740), At(13, 55, 16, 795)};
// (After the frame of its own jump: the jump that begins a moment is judged; those after it, till the game leaves the look alone, aren't.)
bool InOldScripted(uint64_t ms) {
    for (const Span& s : kScripted)
        if (ms > s.from + 15 && ms < s.to)
            return true;
    return false;
}

struct Replay {
    std::vector<std::pair<float, aimrules::Jump>> newWay, oldWay;  // each jump judged: its degrees and the verdict
    int oldInside = 0;  // jumps the old way met inside a scripted moment it was already in (not judged: aim.cpp doesn't while scripted)
};
Replay RunOwner() {
    Replay r;
    aimrules::JumpWatch now, before;  // before: no hand-over, focus or front ever told (aim.cpp as it was)
    size_t next = 0;
    const uint64_t start = At(13, 48, 50, 0), end = At(13, 55, 20, 0);
    bool focused = false, front = true;
    for (double t = static_cast<double>(start); t < static_cast<double>(end); t += kFrameMs) {
        const uint64_t ms = static_cast<uint64_t>(t);
        float jump = 0.0f;
        while (next < std::size(kOwner) && kOwner[next].at <= ms) {
            const Event& e = kOwner[next++];
            switch (e.kind) {
            case Event::kFocus: focused = true; break;
            case Event::kUnfocus: focused = false; break;
            case Event::kReset: break;  // (aim::Reset: no hand-over since the review of 2026-12-02; the focus alone puts every menu jump back)
            case Event::kFrontBack: front = true; break;
            case Event::kFrontGone: front = false; break;
            case Event::kJump: jump = e.degrees; break;
            }
        }
        aimrules::NoteFocus(now, focused, ms);  // (xr_runtime.cpp, each frame)
        aimrules::NoteFront(now, front, ms);    // (aim.cpp's Update, each frame)
        const aimrules::Jump v = aimrules::JudgeJump(now, jump * kDeg, false, true, ms);  // (the knife up: no gun in hand)
        if (jump != 0.0f)
            r.newWay.push_back({jump, v});
        if (InOldScripted(ms)) {
            r.oldInside += jump != 0.0f;
        } else {
            const aimrules::Jump w = aimrules::JudgeJump(before, jump * kDeg, false, true, ms);
            if (jump != 0.0f)
                r.oldWay.push_back({jump, w});
        }
    }
    return r;
}

const char* JumpName(aimrules::Jump j) {
    switch (j) {
    case aimrules::Jump::kNone: return "none";
    case aimrules::Jump::kHandOver: return "put back (a hand-over)";
    case aimrules::Jump::kLone: return "put back (lone)";
    case aimrules::Jump::kScripted: return "a scripted moment";
    default: return "written over";
    }
}

void RowsJumps() {
    const Replay r = RunOwner();
    // A1: the 117.9 degrees, 0.10 s after "Aiming with the head" and 0.10 s after the session went out of focus (SteamVR's menu).
    auto find = [&](const std::vector<std::pair<float, aimrules::Jump>>& v, float d) {
        for (const auto& p : v)
            if (std::fabs(p.first - d) < 0.05f)
                return p.second;
        return aimrules::Jump::kNone;
    };
    Report("A1", "the owner's 117.9 degrees (13:53:32.929, 0.11 s after \"Aiming with the head\" and the menu's opening) replayed from the log: the old rule "
                 "a scripted moment (as the log said), now put back",
           find(r.oldWay, 117.9f) == aimrules::Jump::kScripted && find(r.newWay, 117.9f) == aimrules::Jump::kHandOver, "old: %s; now: %s",
           JumpName(find(r.oldWay, 117.9f)), JumpName(find(r.newWay, 117.9f)));
    Report("A2", "the owner's 166.5 degrees (13:53:44.693, 47 ms after bf3 came back to the front, the menu up 11.9 s) replayed: the old rule a scripted "
                 "moment, now put back; and the 77.8 degrees after it (13:53:46.935, the menu still up)",
           find(r.oldWay, 166.5f) == aimrules::Jump::kScripted && find(r.newWay, 166.5f) == aimrules::Jump::kHandOver &&
               find(r.newWay, 77.8f) == aimrules::Jump::kHandOver,
           "old: %s; now: %s; the 77.8: %s", JumpName(find(r.oldWay, 166.5f)), JumpName(find(r.newWay, 166.5f)), JumpName(find(r.newWay, 77.8f)));
    {
        int oldScripted = 0, newBack = 0;
        std::string list;
        for (const auto& j : r.oldWay)
            oldScripted += j.second == aimrules::Jump::kScripted;
        for (size_t i = 0; i < r.newWay.size(); ++i) {
            newBack += r.newWay[i].second == aimrules::Jump::kHandOver;
            char one[64];
            std::snprintf(one, sizeof(one), "%s%.1f %s", i ? ", " : "", r.newWay[i].first, r.newWay[i].second == aimrules::Jump::kHandOver ? "back" : "SCRIPTED");
            list += one;
        }
        Report("A3", "all the session's menu jumps replayed: the seven the log read as scripted moments (114.3, 147.3, 76.6, 116.2, 117.9, 166.5, 37.9 "
                     "degrees) scripted moments by the old rule too, and the 77.8 inside the 166.5's; now all eight put back",
               r.oldWay.size() == 7 && oldScripted == 7 && r.oldInside == 1 && r.newWay.size() == 8 && newBack == 8,
               "old: %d of %zu scripted, %d inside one; now: %d of %zu put back (%s)", oldScripted, r.oldWay.size(), r.oldInside, newBack, r.newWay.size(),
               list.c_str());
    }
    {
        // The game's own scripted turns still seen: the session focused for minutes, the window in front, no hand-over for a while.
        const uint64_t t0 = 10'000'000;
        auto settled = [&](bool focusedEver) {
            aimrules::JumpWatch w;
            for (uint64_t ms = t0 - 120'000; ms < t0; ms += 14) {
                aimrules::NoteFocus(w, focusedEver, ms);
                aimrules::NoteFront(w, true, ms);
                aimrules::JudgeJump(w, 0.001f, false, true, ms);
            }
            return w;
        };
        aimrules::JumpWatch a = settled(true);
        const aimrules::Jump scene = aimrules::JudgeJump(a, 150.0f * kDeg, false, true, t0);  // (The Great Destroyer: Kovac walks in)
        aimrules::JumpWatch b = settled(true);
        aimrules::Jump ride[4];
        for (int f = 0; f < 4; ++f)  // (Rock and a Hard Place's car, the M416 in hand: four frames running)
            ride[f] = aimrules::JudgeJump(b, 25.0f * kDeg, true, true, t0 + f * 14);
        aimrules::JumpWatch c = settled(true);
        int curves = 0;
        for (int f = 0; f < 720; ++f)  // (the moving train's curves, 2 degrees a frame for 10 s)
            curves += aimrules::JudgeJump(c, 2.0f * kDeg, false, true, t0 + f * 14) != aimrules::Jump::kNone;
        aimrules::JumpWatch d = settled(false);  // (a session never focused: nobody in the headset, the stand-in's films)
        const aimrules::Jump headless = aimrules::JudgeJump(d, 120.0f * kDeg, false, true, t0);
        aimrules::JumpWatch e = settled(true);
        aimrules::NoteFocus(e, false, t0 - 5000);  // (the menu up 5 s, closed at t0: the hand-over of its closing)
        aimrules::NoteFocus(e, true, t0);
        const aimrules::Jump within = aimrules::JudgeJump(e, 120.0f * kDeg, false, true, t0 + 1490);
        aimrules::JumpWatch e2 = settled(true);
        aimrules::NoteFocus(e2, false, t0 - 5000);
        aimrules::NoteFocus(e2, true, t0);
        const aimrules::Jump after = aimrules::JudgeJump(e2, 120.0f * kDeg, false, true, t0 + 1600);
        aimrules::JumpWatch g = settled(true);
        aimrules::NoteFocus(g, false, t0);  // (the menu, or the headset off, past its limit)
        const aimrules::Jump longMenu = aimrules::JudgeJump(g, 120.0f * kDeg, false, true, t0 + aimrules::kMenuMostMs + 10);
        const aimrules::Jump inMenu = aimrules::JudgeJump(g, 120.0f * kDeg, false, true, t0 + aimrules::kMenuMostMs - 10);
        aimrules::JumpWatch h = settled(true);
        const aimrules::Jump off = aimrules::JudgeJump(h, 120.0f * kDeg, false, false, t0);
        const bool rideOk = ride[0] == aimrules::Jump::kLone && ride[1] == aimrules::Jump::kLone && ride[2] == aimrules::Jump::kLone &&
                            ride[3] == aimrules::Jump::kScripted;
        Report("A4", "the game's real scripted turns still seen: a scene without a gun at once; with one after four frames running (three put back); the train's "
                     "curves never; a session never focused (the stand-in's films) as before; 1.6 s after a hand-over (the menu closing) yes, 1.49 s no; the "
                     "menu up past its 120 s yes; \"scripted 0\" written over",
               scene == aimrules::Jump::kScripted && rideOk && curves == 0 && headless == aimrules::Jump::kScripted && within == aimrules::Jump::kHandOver &&
                   after == aimrules::Jump::kScripted && longMenu == aimrules::Jump::kScripted && inMenu == aimrules::Jump::kHandOver &&
                   off == aimrules::Jump::kWritten,
               "scene %s; ride %s, %s, %s, %s; curves %d jumps; never focused %s; 1.49 s %s, 1.6 s %s; menu 119.99 s %s, 120.01 s %s; scripted 0 %s",
               JumpName(scene), JumpName(ride[0]), JumpName(ride[1]), JumpName(ride[2]), JumpName(ride[3]), curves, JumpName(headless), JumpName(within),
               JumpName(after), JumpName(inMenu), JumpName(longMenu), JumpName(off));
    }
    {
        // The player's own stick turn and a recenter: the mod writes the yaw with the turn in it (aim.cpp: base + head + the stick's turn) and the game leaves
        // it so; the jump is measured from the yaw written, so neither is ever one. A smooth turn at 240 degrees a second, a 45 degree step in one frame (a
        // test's "turnby"), and the runtime's recenter (the head's yaw 46 degrees round in a frame, the yaw written with it), a gun in hand or not.
        aimrules::JumpWatch w;
        int jumps = 0, frames = 0;
        float written = 1.0f, head = 0.0f, stick = 0.0f;
        for (int f = 0; f < 1440; ++f) {
            const uint64_t ms = 20'000'000 + f * 14;
            const float readBack = written;  // (the game left last frame's write as it was)
            const float moved = std::remainder(readBack - written, 2.0f * 3.14159265f);
            jumps += aimrules::JudgeJump(w, moved, f % 2 == 0, true, ms) != aimrules::Jump::kNone;
            ++frames;
            stick += 240.0f * kDeg / 72.0f;
            if (f == 400)
                stick += 45.0f * kDeg;
            if (f == 900)
                head += 46.0f * kDeg;
            written = 1.0f + head + stick;  // (this frame's write)
        }
        Report("A5", "the player's own stick turn (240 degrees a second, a 45 degree step) and a recenter (46 degrees in a frame): never a jump of the game's, "
                     "never a scripted moment",
               jumps == 0 && frames == 1440, "%d jumps in %d frames", jumps, frames);
    }
    {
        // While the menu is up the game's look keeps moving with the desktop's pointer (the log: 6 more frames up to 57.6 degrees in the second after
        // the 117.9): each put back, none a scripted moment; the hand-over's window ends 1.5 s on, the menu's when the session is focused again.
        aimrules::JumpWatch w;
        const uint64_t t0 = At(13, 53, 20, 526);
        for (uint64_t ms = t0; ms < At(13, 53, 32, 818); ms += 14) {
            aimrules::NoteFocus(w, true, ms);
            aimrules::NoteFront(w, true, ms);
        }
        // ("Aiming with the head" at 13:53:32.818 is no hand-over since the review of 2026-12-02: the focus lost 10 ms on is.)
        aimrules::NoteFocus(w, false, At(13, 53, 32, 828));
        int back = 0;
        const float moves[] = {117.9f, 57.6f, 30.0f, 12.0f, 57.6f, 20.0f, 11.0f};
        for (int i = 0; i < 7; ++i)
            back += aimrules::JudgeJump(w, moves[i] * kDeg, false, true, At(13, 53, 32, 929) + i * 140) == aimrules::Jump::kHandOver;
        aimrules::NoteFocus(w, true, At(13, 53, 47, 421));
        const aimrules::Jump justAfter = aimrules::JudgeJump(w, 30.0f * kDeg, false, true, At(13, 53, 48, 0));
        const aimrules::Jump later = aimrules::JudgeJump(w, 30.0f * kDeg, false, true, At(13, 53, 49, 0));
        Report("A6", "the menu up: the game's look moved by the desktop's pointer frame after frame, each put back; 0.6 s after the menu closes still a "
                     "hand-over's, 1.6 s after a jump is a scene's again",
               back == 7 && justAfter == aimrules::Jump::kHandOver && later == aimrules::Jump::kScripted, "%d of 7 put back; +0.6 s %s; +1.6 s %s", back,
               JumpName(justAfter), JumpName(later));
    }
    {
        // Each hand-over alone, the session focused all along before it: the focus lost (the menu opening) then 117.9 degrees 0.10 s on; got back (the
        // menu closing, 5 s up) then a jump 0.3 s on, and with a gun in hand six jumps running; bf3's window back in front then 166.5 degrees 47 ms on:
        // each put back. No hand-over since the review of 2026-12-02 (aim::Reset tells none: a scripted turn just after one is a scene's, as before the
        // branch): the aim's source switched alone (a controller lost a moment in a fight) then 117.9 degrees 0.11 s on, a recenter then a jump 0.3 s on:
        // scripted moments, at once without a gun; with a gun in hand four jumps running (the knife's left, a source switch): three put back as lone
        // jumps, the fourth a scripted moment, as before. In a session never focused this launch (the stand-in's films), the window back in front (an
        // agent's step) then a jump 47 ms on: a scripted moment, as before.
        const uint64_t t0 = 30'000'000;
        auto focusedFront = [&]() {
            aimrules::JumpWatch w;
            for (uint64_t ms = t0 - 10'000; ms < t0; ms += 14) {
                aimrules::NoteFocus(w, true, ms);
                aimrules::NoteFront(w, true, ms);
            }
            return w;
        };
        aimrules::JumpWatch a = focusedFront();
        aimrules::NoteFocus(a, false, t0);
        const aimrules::Jump lost = aimrules::JudgeJump(a, 117.9f * kDeg, false, true, t0 + 101);
        aimrules::JumpWatch a2 = focusedFront();
        aimrules::NoteFocus(a2, false, t0 - 5000);
        aimrules::NoteFocus(a2, true, t0);
        const aimrules::Jump back = aimrules::JudgeJump(a2, 30.0f * kDeg, false, true, t0 + 300);
        int armedBack = 0;
        for (int f = 0; f < 6; ++f)
            armedBack += aimrules::JudgeJump(a2, 30.0f * kDeg, true, true, t0 + 400 + f * 14) == aimrules::Jump::kHandOver;
        aimrules::JumpWatch b = focusedFront();
        aimrules::NoteFront(b, false, t0 - 3000);
        aimrules::NoteFront(b, true, t0);
        const aimrules::Jump front = aimrules::JudgeJump(b, 166.5f * kDeg, false, true, t0 + 47);
        aimrules::JumpWatch c = focusedFront();  // (a source switch at t0, aim::Reset: nothing told)
        const aimrules::Jump source = aimrules::JudgeJump(c, 117.9f * kDeg, false, true, t0 + 111);
        aimrules::JumpWatch c2 = focusedFront();  // (a recenter at t0: nothing told)
        const aimrules::Jump recenter = aimrules::JudgeJump(c2, 46.0f * kDeg, false, true, t0 + 300);
        aimrules::JumpWatch d = focusedFront();  // (the knife's left at t0, a gun in hand: nothing told)
        aimrules::Jump armed[4];
        for (int f = 0; f < 4; ++f)
            armed[f] = aimrules::JudgeJump(d, 30.0f * kDeg, true, true, t0 + 100 + f * 14);
        const bool armedAsBefore = armed[0] == aimrules::Jump::kLone && armed[1] == aimrules::Jump::kLone && armed[2] == aimrules::Jump::kLone &&
                                   armed[3] == aimrules::Jump::kScripted;
        aimrules::JumpWatch g;  // never focused: the stand-in's films
        for (uint64_t ms = t0 - 10'000; ms < t0 - 3000; ms += 14) {
            aimrules::NoteFocus(g, false, ms);
            aimrules::NoteFront(g, true, ms);
        }
        aimrules::NoteFront(g, false, t0 - 3000);
        aimrules::NoteFront(g, true, t0);
        const aimrules::Jump film = aimrules::JudgeJump(g, 166.5f * kDeg, false, true, t0 + 47);
        Report("A7", "each hand-over alone, the session focused before it: the focus lost then 117.9 degrees 0.10 s on, got back then a jump 0.3 s on and six "
                     "with a gun in hand, the window back in front then 166.5 degrees 47 ms on: all put back. No hand-over (as before the branch): a source "
                     "switch then 117.9 degrees 0.11 s on and a recenter then a jump 0.3 s on scripted moments, with a gun four running the fourth one; the "
                     "window back in front in a session never focused (the stand-in's films) then a jump: a scripted moment",
               lost == aimrules::Jump::kHandOver && back == aimrules::Jump::kHandOver && armedBack == 6 && front == aimrules::Jump::kHandOver &&
                   source == aimrules::Jump::kScripted && recenter == aimrules::Jump::kScripted && armedAsBefore && film == aimrules::Jump::kScripted,
               "focus lost %s; got back %s, with a gun %d of 6 put back; window %s; source switch %s; recenter %s; with a gun %s, %s, %s, %s; never focused, "
               "the window %s",
               JumpName(lost), JumpName(back), armedBack, JumpName(front), JumpName(source), JumpName(recenter), JumpName(armed[0]), JumpName(armed[1]),
               JumpName(armed[2]), JumpName(armed[3]), JumpName(film));
    }
}

// ---- C: the bare hands' calm ----
void RowsCalm() {
    // Old: the scripted moments as the log had them; new: none (A3: every one put back), the cutscene as before.
    auto run = [](bool withScripted, std::vector<uint64_t>& allowedAt, double& offSeconds, double& offInMenus) {
        aimrules::CalmGate g;
        bool was = true;
        offSeconds = offInMenus = 0.0;
        for (double t = static_cast<double>(At(13, 49, 0, 0)); t < static_cast<double>(At(13, 55, 30, 0)); t += kFrameMs) {
            const uint64_t ms = static_cast<uint64_t>(t);
            const bool counted = ms >= At(13, 50, 0, 0);  // (the gate warmed up a minute first: its first half second isn't a moment of the log's)
            bool scripted = false;
            for (const Span& s : kScripted)
                scripted = scripted || (withScripted && ms >= s.from && ms < s.to);
            const bool cutscene = ms >= kCutscene.from && ms < kCutscene.to;
            const bool allowed = aimrules::CalmStep(g, cutscene, scripted, ms);
            if (allowed && !was && counted)
                allowedAt.push_back(ms);
            if (!allowed && counted) {
                offSeconds += kFrameMs / 1000.0;
                if (!(ms >= kCutscene.from && ms < kCutscene.to + aimrules::kCalmAfterCutsceneMs + 20))
                    offInMenus += kFrameMs / 1000.0;
            }
            was = allowed;
        }
    };
    std::vector<uint64_t> oldAt, newAt;
    double oldOff = 0, oldMenus = 0, newOff = 0, newMenus = 0;
    run(true, oldAt, oldOff, oldMenus);
    run(false, newAt, newOff, newMenus);
    int matched = 0;
    std::string worst;
    for (uint64_t want : kAllowedAt)
        for (uint64_t got : oldAt)
            if (got + 30 >= want && got <= want + 30) {  // (within two frames of the log's line)
                ++matched;
                break;
            }
    Report("C1", "the log's eight \"Bare hands: allowed\" times reproduced from its scripted moments and its cutscene (the bare hands' gate as "
                 "xr_runtime.cpp runs it, within two frames); the hands off 3 s past each menu's scripted moment",
           matched == 8 && oldAt.size() == 8, "%d of 8 matched (%zu allowed in the replay); off %.1f s in all, %.1f s of it for the menus", matched,
           oldAt.size(), oldOff, oldMenus);
    // New: only the real cutscene turns the hands off (and its 0.5 s); after it allowed at the log's time; the menus never.
    const bool cutsceneKept = newAt.size() == 1 && newAt[0] + 30 >= At(13, 53, 4, 32) && newAt[0] <= At(13, 53, 4, 32) + 30;
    // And after a menu: the hands back the frame the controllers are (the gate on through it; the hands folded while unseen, DrawArms). The menu of
    // 13:53:32.8 to 13:53:47.4: with the new rule the empty hands' gate is on the frame the session is focused again.
    emptyhands::State s;
    aimrules::CalmGate g;
    bool onAtReturn = false, onThroughMenu = true;
    for (double t = static_cast<double>(At(13, 53, 30, 0)); t < static_cast<double>(At(13, 53, 48, 0)); t += kFrameMs) {
        const uint64_t ms = static_cast<uint64_t>(t);
        emptyhands::In in = Owner(ms);
        in.calm = aimrules::CalmStep(g, false, false, ms);
        const emptyhands::Out o = emptyhands::Step(s, in);
        if (ms >= At(13, 53, 32, 818) && ms < At(13, 53, 47, 421))
            onThroughMenu = onThroughMenu && o.on;
        if (ms >= At(13, 53, 47, 421) && ms < At(13, 53, 47, 421) + 15)
            onAtReturn = o.on;
    }
    Report("C2", "with the menus put back the hands are never taken away by a menu (off only through the real cutscene and its 0.5 s, back at the log's "
                 "13:53:04.032); after the menu of 13:53:32 to 13:53:47 the empty hands' gate on all through it, so the hands are back the frame the "
                 "controllers are (13:53:47.421; the log's old way: 13:53:52.740, 5.3 s later)",
           newMenus < 0.001 && cutsceneKept && onThroughMenu && onAtReturn, "off %.2f s for menus (was %.1f s), %.1f s in all; the cutscene's allowed at %s; "
           "on through the menu %d, at the controllers' return %d",
           newMenus, oldMenus, newOff, cutsceneKept ? "13:53:04.03" : "ANOTHER TIME", onThroughMenu, onAtReturn);
}

// ---- S: the wiring ----
bool SlurpFile(const std::string& path, std::string& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    out.clear();
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        out.append(buffer, n);
    std::fclose(f);
    std::string clean;
    clean.reserve(out.size());
    for (char c : out)
        if (c != '\r')
            clean += c;
    out.swap(clean);
    return true;
}
// The source tree this program was built from (its build folder's parent), else the working folder's.
bool SlurpSource(const char* relative, std::string& out) {
    char self[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::string dir(self, n);
        const size_t exe = dir.find_last_of("\\/");
        if (exe != std::string::npos) {
            dir.resize(exe);
            const size_t up = dir.find_last_of("\\/");
            if (up != std::string::npos && SlurpFile(dir.substr(0, up + 1) + relative, out))
                return true;
        }
    }
    return SlurpFile(relative, out);
}
std::string BodyOf(const std::string& code, const char* head) {
    const size_t at = code.find(head);
    if (at == std::string::npos)
        return {};
    const size_t end = code.find("\n}\n", at);
    return end == std::string::npos ? std::string() : code.substr(at, end - at);
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}
bool Before(const std::string& text, const char* a, const char* b) {
    const size_t x = text.find(a), y = text.find(b);
    return x != std::string::npos && y != std::string::npos && x < y;
}

void RowsSource() {
    std::string skin, hands, aim, runtime, input;
    const bool read = SlurpSource("src\\skin.cpp", skin) && SlurpSource("src\\hands.cpp", hands) && SlurpSource("src\\aim.cpp", aim) &&
                      SlurpSource("src\\xr_runtime.cpp", runtime) && SlurpSource("src\\input.cpp", input);
    if (!read) {
        Report("S1", "src\\skin.cpp, hands.cpp, aim.cpp, xr_runtime.cpp, input.cpp", false, "not found beside the build folder nor in the working folder");
        return;
    }
    {
        const std::string arms = BodyOf(skin, "bool DrawArms(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {");
        const bool gate = Has(arms, "const bool emptyHands = g_emptyHandsNow.load(std::memory_order_relaxed);") &&
                          Has(arms, "    if (draw.roles[0] != 'G' && !DrawnLately(g_rifleDrawn, g_rifleFrame) && g_knifeHandsNow.load(std::memory_order_relaxed) < 0 && "
                                    "!throwHold && !emptyHands)\n        return false;") &&
                          Has(arms, "const bool leftFolds = t.gunLying || t.stowed || t.knifeHand >= 0 || throwHold || t.emptyHands;") &&
                          Has(arms, "case skin::kRightHidden:\n                    Collapse(bone, fold[1]);");
        const std::string part = BodyOf(skin, "bool DrawKnifePart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, int d) {");
        // (Dima's machete's draws: as before, MacheteOnDima, unless its own switch puts it in the hand on his levels: skin::MacheteInHand.)
        const bool hidden = Before(part, "if (draw.machete && !(skin::MacheteInHand() && skin::DimaArmsLately()))\n        return MacheteOnDima(ctx, draw);",
                                   "if (side < 0 && g_knifeHiddenNow.load(std::memory_order_relaxed)) {") &&
                            Before(part, "if (!u.resource || u.bytes.size() != kGloveUploadSize || !PlayersOwn(u.bytes))", "if (side < 0 && g_knifeHiddenNow.load(std::memory_order_relaxed)) {") &&
                            Before(part, "if (stencil != kFirstPersonStencil)", "if (side < 0 && g_knifeHiddenNow.load(std::memory_order_relaxed)) {") &&
                            Before(part, "knifehand::Take(k.keep, frame, r, h.palm, h.bones);", "if (side < 0 && g_knifeHiddenNow.load(std::memory_order_relaxed)) {") &&
                            Before(part, "if (side < 0 && g_knifeHiddenNow.load(std::memory_order_relaxed)) {",
                                   "if (side < 0)\n        return g_knifeHideNow.load(std::memory_order_relaxed);");
        // The knife's own draws noted before they're left out (DrawKnifePart), and with the mod's hands not handed too (NoteKnifeDrawn, DrawIndexed's own
        // branch), by the same tests: empty hands' gate asks skin::KnifeDrawnFramesAgo.
        const std::string note = BodyOf(skin, "void NoteKnifeDrawn(ID3D11DeviceContext* ctx, int d) {");
        const std::string drawn = BodyOf(skin, "int KnifeDrawnFramesAgo() {");
        const std::string drawIndexed = BodyOf(skin, "void DrawIndexed(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
        const bool knifeSeen = Before(part, "g_knifeSeenFrame.store(frame ? frame : 1, std::memory_order_relaxed);", "if (side < 0 && g_knifeHiddenNow.load(std::memory_order_relaxed)) {") &&
                               Has(note, "if (!draw.frame || (draw.machete && !skin::DimaArmsLately()) || !u.resource || u.bytes.size() != kGloveUploadSize || !PlayersOwn(u.bytes))") &&
                               Has(note, "if (stencil != kFirstPersonStencil)") && Has(note, "g_knifeSeenFrame.store(frame ? frame : 1, std::memory_order_relaxed);") &&
                               Has(drawIndexed, "} else if (const int kd = knifehand::DrawOf(count, start, base); kd >= 0) {\n            NoteKnifeDrawn(ctx, kd);") &&
                               Has(drawn, "const uint32_t at = g_knifeSeenFrame.load(std::memory_order_relaxed);");
        const std::string set = BodyOf(skin, "void SetHands(const HandTargets* targets) {");
        const bool sets = Has(set, "g_emptyHandsNow.store(targets && targets->emptyHands, std::memory_order_relaxed);") &&
                          Has(set, "g_knifeHiddenNow.store(targets && (targets->emptyHands || targets->hideKnife), std::memory_order_relaxed);");
        const std::string readSel = BodyOf(skin, "void ReadWeaponSelection() {");
        const bool word = Has(readSel, "weaponwords::WordAt(line, \"emptyhands\")") && Has(readSel, "if (!sawEmptyHands)\n        SetEmptyHands(static_cast<int>(emptyhands::kDefault));") &&
                          Before(readSel, "if (!GetFileAttributesExW(path, GetFileExInfoStandard, &info)) {", "SetEmptyHands(static_cast<int>(emptyhands::kDefault));  // (empty hands as with no line: on)") &&
                          Has(skin, "std::atomic<int> g_emptyHandsMode{static_cast<int>(emptyhands::kDefault)};") &&
                          Has(readSel, "            SetKnifeHand(mode, mode == static_cast<int>(knifehand::Mode::kTest) && weaponwords::WordAt(rest, \"left\") != nullptr,\n"
                                       "                         weaponwords::WordAt(rest, \"path\") != nullptr, weaponwords::WordAt(rest, \"loose\") != nullptr);");
        const std::string draw = BodyOf(skin, "void DrawIndexed(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
        const bool gloves = Has(draw, "if (key == kArmDraws[0].key && t_upload.resource && t_upload.bytes.size() == kGloveUploadSize && PlayersOwn(t_upload.bytes))") &&
                            Before(draw, "g_marineGlovesFrame.store(", "if (scopeview::Drawing())") == false &&
                            Before(draw, "if (scopeview::Drawing())", "g_marineGlovesFrame.store(") &&
                            Has(skin, "bool MarineGlovesLately() {\n    const uint32_t at = g_marineGlovesFrame.load(std::memory_order_relaxed);\n    return at && "
                                      "g_frameSerial.load(std::memory_order_relaxed) - at <= kGoneFrames;");
        // The bare-armed levels untouched: DrawBareArms's gate as it was.
        const std::string bare = BodyOf(skin, "bool DrawBareArms(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, bool cuff,");
        const bool bareSame = Has(bare, "    if (!g_bareOn.load(std::memory_order_relaxed) || !g_bareAllowed.load(std::memory_order_relaxed) ||\n"
                                        "        GetTickCount64() - g_rifleDrawn.load() < 1000)\n        return false;") &&
                              !Has(bare, "emptyHands") && !Has(bare, "g_emptyHandsNow");
        Report("S1", "skin.cpp: DrawArms lets empty hands in (the arms the mod's, a left not seen folded away, a right not seen folded); the player's own knife "
                     "left out after it's noted and paired, before the knife in the hand; its draws noted for the gate, the hands handed or not; SetHands "
                     "keeps both; \"emptyhands\" on by default, again with its line or the file gone; the Marines' gloves stamped from the game's own draw "
                     "(not the scope's picture); DrawBareArms as it was",
               gate && hidden && knifeSeen && sets && word && gloves && bareSame,
               "DrawArms %d, the knife %d, its draws noted %d, SetHands %d, the word %d, the gloves %d, bare arms as before %d", gate, hidden, knifeSeen, sets,
               word, gloves, bareSame);
    }
    {
        const std::string update = BodyOf(hands, "void Update(const XrPosef& head) {");
        const bool order = Before(update, "KnifeInHandStep(t);", "EmptyHandsStep(t);") && Before(update, "EmptyHandsStep(t);", "RightGlove(t, fromHead, toView, work);") &&
                           Before(update, "FreeHands(t, fromHead, toView, frameSeconds);", "EmptyHandsRead();") &&
                           Before(update, "EmptyHandsRead();", "const bool gunAsleep = emptyhands::GunAsleep(g_emptyHands, g_emptyIn);") &&
                           Before(update, "const bool gunAsleep = emptyhands::GunAsleep(g_emptyHands, g_emptyIn);", "Support(t, 0, ") &&
                           Before(update, "FreeHands(t, fromHead, toView, frameSeconds);", "EmptyHandsStep(t);") &&
                           Before(update, "RightGlove(t, fromHead, toView, work);", "PlaceForearms(t, fromHead, toView,");
        const std::string read = BodyOf(hands, "void EmptyHandsRead() {");
        const std::string step = BodyOf(hands, "void EmptyHandsStep(skin::HandTargets& t) {");
        const bool inputs = Has(read, "const slotkeys::Kind melee = in.weaponKnown ? slotkeys::KindOf(ammo::SlotCarried(slot), ammo::NameInSlot(slot)) : slotkeys::Kind::kNone;") &&
                            Has(read, "in.knife = melee == slotkeys::Kind::kKnife || (melee == slotkeys::Kind::kMachete && skin::DimaArmsLately());") &&
                            Has(read, "in.gunProfile = g_profile.pose != gunprofile::Pose::kNone;") && Has(read, "in.gunFramesAgo = skin::GunDrawnFramesAgo();") &&
                            Has(read, "in.knifeFramesAgo = skin::KnifeDrawnFramesAgo();") &&
                            Has(read, "in.scripted = g_scripted.load(std::memory_order_relaxed) || input::InCutscene() || input::QteFightLive();") &&
                            Has(read, "in.calm = skin::BareHandsAllowedNow();") && Has(read, "in.bareArms = skin::BareArmsLately();") &&
                            Has(read, "in.gloves = skin::MarineGlovesLately();") && Has(read, "in.measuring = skin::KnifeHoldMeasuring();") &&
                            Has(read, "g_emptyIn = in;") && Has(step, "in.knifeInHand = g_knifeInHand >= 0;") &&
                            Has(step, "const emptyhands::Out o = emptyhands::Step(g_emptyHands, in, g_freeOn);") && Has(step, "t.emptyHands = o.on;") &&
                            Has(step, "t.hideKnife = o.hideKnife;");
        const std::string right = BodyOf(hands, "void RightGlove(skin::HandTargets& t, const float* fromHead, const float* toView, const RightWork& work) {");
        const bool branch = Before(right, "if (!g_freeOn && g_knifeInHand >= 0) {", "if (!g_freeOn && t.emptyHands) {") &&
                            Before(right, "if (!g_freeOn && t.emptyHands) {", "if (!g_freeOn) {") && Has(right, "            EmptyRightGlove(t);\n        else\n            t.rightGlove = skin::kRightHidden;");
        const std::string glove = BodyOf(hands, "void EmptyRightGlove(skin::HandTargets& t) {");
        const bool own = Has(glove, "std::memcpy(t.rightGlovePose, g_rightFree, sizeof(t.rightGlovePose));") &&
                         Has(glove, "g_gripBy[1] += (SqueezeOf(1) - g_gripBy[1]) * 0.35f;") && Has(glove, "g_indexBy[1] += (TriggerOf(1) - g_indexBy[1]) * 0.35f;") &&
                         Has(glove, "handpose::PoseRight(RightFreeFingers(slim), width, t.rightFingers);") && Has(glove, "t.rightGlove = skin::kRightOwn;");
        // The right arm solved from the right glove by its own pose, as with any free hand: PlaceForearms' kRightOwn.
        const std::string forearms = BodyOf(hands, "void PlaceForearms(skin::HandTargets& t, const float* fromHead, const float* toView, bool standIn,");
        const bool solved = Has(forearms, "} else if (t.rightGlove == skin::kRightOwn) {\n            ArmHandRight(t, hands[1]);");
        // The rifle's sleeping mechanics held off with the knife up and no gun in hand (gunAsleep): neither hand takes the handguard, a hold taken is let go
        // of, no blend onto the game's hold, no push of its shape, no charging handle; the test guard's stand-in hold neither. And the gate's state let go
        // of with the mod's hands off or a gun's seat (Update's early returns).
        const std::string off = BodyOf(hands, "void EmptyHandsOff(const char* why) {");
        const bool asleep =
            Has(update, "if (supportSide == 0 && t.gun && !gunAsleep && t.left && !g_lining && !busyWithMag && !pistolHeld && !launcherHeld) {") &&
            Has(update, "if (g_supporting && (!t.gun || gunAsleep || g_lining || pistolHeld || launcherHeld)) {") &&
            Has(update, "if (supportSide == 1 && t.gun && !gunAsleep && g_rightSeen && !pistolHeld && !launcherHeld && !busyBy[1]) {") &&
            Has(update, "} else if (!t.gun || gunAsleep || pistolHeld || launcherHeld) {") &&
            Has(update, "const bool haveGame = !gunAsleep && (pistolGrip ? LeftOnPistol(game)") && Has(update, "const bool free = t.gun && !gunAsleep && t.left &&") &&
            Has(update, "reload::UpdateHands(t.gun && !gunAsleep && !pistolHeld && !launcherHeld && !lpBridge ? AsHeld(t, t.gunPose) : nullptr, reloadHands, shapeLoaded);") &&
            Has(update, "g_armTests.guard && t.gun && !gunAsleep && !trackedLeft") && Has(update, "g_armTests.guard && t.gun && !gunAsleep && !pistolHeld");
        const bool resets = Has(update, "        g_knifeInHand = -1;  // (the knife as the game draws it: no glove of the mod's to hold it)\n        EmptyHandsOff(\"the mod's hands are off\");") &&
                            Has(update, "        g_knifeInHand = -1;\n        EmptyHandsOff(\"in a gun's seat (the game's gunner arms)\");") &&
                            Has(off, "g_emptyHands = emptyhands::State{};");
        // The stand-in's left glove (headless films only) at the right one's mirror while empty hands are on, as knifehand has it: both hands in sight and
        // within reach, never the old left hand out of reach dragging its sleeve across the view (knife.md 4.8).
        const bool mirror = Has(update, "const bool emptyMirror = !knifeMirror && g_emptyHands.on && g_rightSeen && Finite(g_rightFree, 12);") &&
                            Has(update, "        if (emptyMirror)\n            knifehand::Mirror(g_rightFree, t.leftPose);\n        if (knifeMirror)\n            knifehand::Mirror(g_rightFree, t.leftPose);") &&
                            Before(update, "const bool emptyMirror", "EmptyHandsStep(t);");
        Report("S2", "hands.cpp: the gate's reads right after free hands, its step after the knife in the hand and before the right glove and the arms; its "
                     "inputs (the knife, the machete only on Dima's levels, and drawn, a gun held or drawn, a scene, the calm, the gloves); the right glove the player's own at "
                     "its controller, the fingers by it, folded away unseen; the right arm solved from it; with the knife up and no gun the rifle's handguard, "
                     "pistol grip, shape and charging handle held off, a hold let go of; the state let go of with the hands off or a gun's seat; the "
                     "stand-in's left glove mirrored while they're on",
               order && inputs && branch && own && solved && asleep && resets && mirror,
               "order %d, inputs %d, the branch %d, the glove %d, the arm %d, the rifle's mechanics held off %d, the state let go of %d, the stand-in's "
               "mirror %d",
               order, inputs, branch, own, solved, asleep, resets, mirror);
    }
    {
        const std::string update = BodyOf(aim, "bool Update(float headYaw, float headPitch, float turn, const float* body) {");
        const bool jumps = Has(update, "const aimrules::Jump jump = aimrules::JudgeJump(g_jumps, moved, armed, g_scriptedOn.load(std::memory_order_relaxed), tick);") &&
                           Has(update, "aimrules::NoteFront(g_jumps, pid == GetCurrentProcessId(), GetTickCount64());") &&
                           Before(update, "aimrules::NoteFront(g_jumps,", "if (!Targets(yawAddress, pitchAddress)) {") &&
                           Has(update, "} else if (jump == aimrules::Jump::kScripted) {\n            g_scripted = true;") &&
                           !Has(aim, "kScriptedFrames = 4") && !Has(aim, "g_scriptedStrikes");
        const std::string reset = BodyOf(aim, "void Reset() {");
        const bool resets = !reset.empty() && !Has(reset, "aimrules::HandOver(") && Has(reset, "g_reanchor = true;") &&
                            Has(aim, "void NoteFocus(bool focused) {\n    aimrules::NoteFocus(g_jumps, focused, GetTickCount64());");
        const bool focus = Before(runtime, "aim::NoteFocus(g_sessionState == XR_SESSION_STATE_FOCUSED);", "if (useHand != g_aimingWithHand || knifeLeft != s_knifeLeftWas) {") &&
                           Has(runtime, "skin::SetBareHandsAllowed(aimrules::CalmStep(s_calm, g_cutscene, aim::Scripted(), GetTickCount64(), skin::SceneSnap(), "
                                        "input::QteFightLive(), g_sceneRaw ? 1 : 0));") &&
                           Has(runtime, "        g_sceneRaw = s_cutsceneRun > 0;") && !Has(runtime, "s_calmSince");
        Report("S3", "aim.cpp: each jump judged by JudgeJump (the window's front noted every frame, before the search), a reset no hand-over, the session's "
                     "focus told; xr_runtime.cpp: the focus told every frame (before a source switch's reset), the bare hands' calm by CalmStep",
               jumps && resets && focus, "aim.cpp's jumps %d, resets and focus %d, xr_runtime.cpp %d", jumps, resets, focus);
    }
    {
        const std::string say = BodyOf(input, "void KnifeSay(const knifeprompt::Out& o, const knifeprompt::In& in) {");
        // (Since the owner's look of 2026-12-02 the knife in the hand is the default, these hands its fallback: the line says the knife in the hand
        // first, your own empty hands meanwhile whenever it can't be, and your own hands with the knife not drawn for "knifehand 0".)
        const bool line = Has(say, "else if (skin::EmptyHandsMode())") && Has(say, "your own hands at the controllers, the knife not drawn") &&
                          Before(say, "else if (mode == 1 && kniferows::HoldReady())", "else if (skin::EmptyHandsMode())") &&
                          Has(say, "your own empty hands meanwhile whenever it can't be") &&
                          Has(say, "const int mode = skin::KnifeHandMode();") && Has(say, "kniferows::kOwed[kniferows::kOwedHand]");
        // B's key off by default ("slotkeys"): the finished missions' knife comes up by a script or by the player's own hand at its holster, the left
        // rib cage ("knifehip", on by default since the owner's 2026-12-09: a hand's squeeze there, never by itself).
        const std::string readSel = BodyOf(skin, "void ReadWeaponSelection() {");
        const bool keysOff = Has(readSel, "if (!sawSlotKeys)\n        input::SetSlotKeys(false);") &&
                             Has(readSel, "if (!sawKnifeHip)\n        hands::SetKnifeHip(true);");
        Report("S4", "input.cpp's line as the knife first comes up says the knife in the hand (the default), your own empty hands meanwhile, and with "
                     "knifehand 0 your own hands and the knife not drawn; B off by default, the knife's holster at the rib cage on (by a hand only)",
               line && keysOff, "the line %d, B off and the rib cage on %d", line, keysOff);
    }
    {
        // S5: carried gear's wiring (2026-12-02 night). Against sources from before it: skipped.
        if (!Has(hands, "emptyhands::GearOf(")) {
            std::printf("S5   SKIP  the sources are from before carried gear (emptyhands::GearOf not in hands.cpp)\n");
        } else {
            const bool reads = Has(hands, "in.gear = skin::EmptyGearOn() && in.weaponKnown && !in.knife && ammo::SlotCarried(slot) ? "
                                          "emptyhands::GearOf(ammo::NameInSlot(slot)) : -1;") &&
                               Has(skin, "std::atomic<bool> g_emptyGear{true};") && Has(skin, "    int emptyGear = 1; ") &&
                               Has(skin, "        if (const char* eg = weaponwords::WordAt(line, \"emptygear\")) {") &&
                               Has(skin, "        g_emptyGear.store(true, std::memory_order_relaxed);") &&
                               Has(hands, "in.gearFramesAgo = skin::GearDrawnFramesAgo();") && Has(hands, "t.hideGear = o.hideGear;");
            const std::string set = BodyOf(skin, "void SetHands(const HandTargets* targets) {");
            const std::string part = BodyOf(skin, "bool GearPart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, bool hideWanted) {");
            const std::string drawIndexed = BodyOf(skin, "void DrawIndexed(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
            const bool sets = Has(set, "g_gearHiddenNow.store(targets && targets->hideGear, std::memory_order_relaxed);");
            const bool own = Before(part, "!PlayersOwn(u.bytes)", "g_gearSeenFrame.store(") && Before(part, "if (stencil != kFirstPersonStencil)", "g_gearSeenFrame.store(") &&
                             Before(part, "g_gearSeenFrame.store(", "if (!hideWanted || !g_gearHiddenNow.load(std::memory_order_relaxed))");
            const bool hook = Has(drawIndexed, "if (emptyhands::GearDrawOf(count, start) >= 0 && GearPart(which, ctx, count, start, base, true))\n                return;") &&
                              Has(drawIndexed, "} else if (emptyhands::GearDrawOf(count, start) >= 0) {\n            GearPart(which, ctx, count, start, base, false);") &&
                              Before(drawIndexed, "GearPart(which, ctx, count, start, base, true)", "const ArmDraw* arms = FindArmDraw(key);");
            Report("S5", "carried gear wired: hands.cpp reads the slot's weapon by its name and the gear's draws seen, with weapon.txt emptygear on (the "
                         "default, no line; emptygear 0 off), hands hideGear on; skin.cpp's SetHands keeps it; the draw's GearPart notes the player's own "
                         "(palette, first-person stencil) before drawing it in the hands or leaving it out, the hands handed or not",
                   reads && sets && own && hook, "reads %d, SetHands %d, GearPart %d, the draw %d", reads, sets, own, hook);
        }
    }
}

}  // namespace

int main() {
    RowsGate();
    RowsGear();
    RowsDraw();
    RowsJumps();
    RowsCalm();
    RowsSource();
    std::printf("\nemptyhandstest: %d checks, %d failed\n", g_counted, g_failed);
    return g_failed;
}
