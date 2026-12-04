// input.cpp's and ammo.cpp's rules that need no game (src/inputrules.h) and the controllers' tracking record with the reach test's lines
// (src/tracking.h), header only, run here as they are, without the game.
//   1  a lone release (StepRelease): owed at a new soldier, as bf3 comes back to the front and after a release of the mod's own Windows refused, sent
//      once bf3 is in front with the mod's own button up and no other button held, each button on its own, and again 0.25, 0.5, 1, 2 and 4 s after;
//      never while bf3 isn't in front, never one the mod holds (a trigger, a film's press, the grenade launcher's shot, the zoom held); those due while
//      it waited made one, afresh as bf3 comes back; the first step's front no coming back; the clock going back; Operation Swordbreaker's roof replayed
//      (a death with the trigger held, the headset off, the new soldier 17 s later: the release at the new soldier's frame, and again to 4 s after)
//   2  the fire button's sends said (StepSay): two lines a second with bf3 in front, four with it not, every send said or counted into the next line said,
//      a long fight's taps at most six lines a second, a clock going back
//   3  a film round's real rounds (RoundFireRefused): none without the word, with one hand, or the head under 45 degrees down (or not a number); the
//      self-test's round (test 1: no word, the left hand alone, the head 55 down) refused for the word
//   4  X held waiting for the game's reload (StepPress): Rock and a Hard Place's count up 1.39 s after the hold (loaded then, never before), Operation
//      Swordbreaker's six refused holds (never a magazine drawn: the old rule drew six), a rise of three rounds, another gun, the 8 s, a clock going back;
//      a magazine pushed home by hand in the wait (StillAsked, with pickrules' SeeCount): the game's reload landing on it undone; the rise's own steps
//      (DrawAtRise: the M416's bolt, a held gun's chamber)
//   5  the tracking record (Step): seen, guessed, no place and each change's line and numbers; the headset off and on no loss; the first watch and
//      "again"; the speed by the sensors or by two places; a turn not valid or a place not finite; the caps (six in ten seconds, the rest in line 7
//      once a state has held two seconds, or as the watch ends)
//   6  the grip (Squeeze): armed under 0.4, a squeeze past 0.6 once; a seen hand's said only within 0.55 m of the neck point; four a second, the rest
//      counted; an unread grip held is no squeeze; a grip not a number
//   7  the holsters' places and their words: each place's middle at it, no point of a 1 cm grid inside two places, "by", "in front", "low",
//      "elsewhere", the body's axes as the pouch's (yaw 0 and a quarter turn), a place not finite
//   8  the time: each rule well under a microsecond a call
//   9  Page Up and Page Down (StepViewKey, xr_runtime.cpp's ViewKeyStep): a step of the player's view, kept for good in bf3vr.player.ini, only from
//      the key held half a second with the game's window in front and the headset on (the VR session focused) all through the hold, one step a hold:
//      a tap, the knocked keyboard of 2026-11-18 replayed with the headset off and with it on (no step either way; d32a39b's rule, a press with the
//      game in front, shown stepping it five times), a key lying down 30 s (one step at most), a hold begun with the headset off, the headset taken off
//      during one, another window in front, a hold that already stepped, the clock going back, both keys at once; and the developer's keys' words in
//      what ships (release\settings\bf3vr.ini's line the mod's own default's, it and tools\drawhunt.ps1's developer list naming no Page Up / Page
//      Down: read from the project's folder); the session focused only while frames are still begun (SessionFocused: SteamVR gone in play, the
//      state left at focused, steps nothing), a gap in the frames counting a hold afresh (two knocks seen across a load's stall are no hold), both
//      keys stepping at one frame moving nothing (ViewKeysStep)
//  10  the right stick's click (StepClick, input.cpp's Sync; the owner, 2026-11-26: "zero latency or delay", "preferably one" second to recenter): a
//      quick click standing jumps the frame it goes down (0 ms; the rule before, copied below: on its let-go, 168 ms after the press), as A's did;
//      held, the recenter at 1 s (was 1.5), once a hold, and standing in play one jump at its press; in a cutscene's camera held no jump, a quick
//      click a jump as it's let go (as before: a prompt's Space); a slip of the thumb in the hold no second jump and no new wait, a let-go over 0.2 s a
//      fresh click; the stick pushed over (a turn, a crouch held), coming back, or swinging out through the click (a flick) no jump, a click's own
//      wobble a jump, a push not a number none; a click held at the first read no jump; two clicks 0.1 s apart one jump; the Vive's trackpad clicked
//      at its edge no jump and no recenter, in its middle both (xrprofiles.h); the review of 32b5f2a: crouched or prone a click held to recenter sends
//      nothing (it stood the soldier up), a quick one jumps as it's let go (the time before), a long or pushed one not at all; an accidental click as
//      a slow push begins (0.06 to 0.24 a frame) no jump, as before (32b5f2a jumped at 0.06 and 0.1); a click's own wobble of 0.1 to 0.4 in its frame
//      a jump within kJumpWatchMs (32b5f2a: none from 0.26); at 120 Hz the stillness by the frame's length (the slow push no jump, a still click at
//      once); pushed over while a let-go's jump waits out its 50 ms, none
//  11  the use key tapped for a free hand's click (UseTapRefused, input.cpp's TapInteract: the grip as the interact button, the owner at Swordbreaker's
//      truck, 2026-11-26): with bf3 in front, on foot, a key for use, nothing holding it: tapped kUseTapMs; never with bf3 behind, in a gun's seat, no key,
//      Y holding it, or the last tap held or let go under kUseTapGapMs; each refusal's words; input.cpp's TapInteract by this rule, word for word
// The prompts' lane (2026-11-25):
//  12  the left stick into the game (GameMove): in play bit for bit the code it replaced; a climb on the stick (the game reads its Throttle): forward
//      whole whatever way the head looks (play's turn would climb nothing aside, down looking back), the head walking nothing, half, back, the dead
//      zone; not a number
//  13  the prompts a hand doesn't use (usepoint.h): each kind of the campaign's answered by name (jump, right trigger, the stick's prone and crouch with
//      Left Ctrl, zoom's tips, console prompts, holds and far prompts on E); a prompt on the crouch-and-hold up or not; the game's numbers
// The recheck of 76a4ba2 (2026-11-25), each failing without its fix:
//  14  the VR session lost for good by its calls' results (XrLost, NoteResult): XR_ERROR_SESSION_LOST and XR_ERROR_INSTANCE_LOST lost, every other
//      result able to come back; once lost, for good; xr_runtime.cpp's RenderFrame and input.cpp's Sync keep the results, every let-go told so (word
//      for word, run from the project's folder)
//  15  every key the mod has down, let go as bf3 ends or crashes (src/heldkeys.h): the record of SendKey's sends by the key that went, a player's
//      own (refused presses and releases, two of the mod's keys on one key, an extended key); a crash's let-go of every key down with a player's keys,
//      each once (the old one let go of the default Left Ctrl and X or Z alone); a kill's let-go the injector's, the cleared file as it is (its ten
//      keys, Left Ctrl again for a minute), nothing of the mod's record shared with it (no page made, opened or named); input.cpp's SendKey and
//      LetGoAtExit, dllmain.cpp's crash filter (after the guards' skips, before any hand-on) and the injector's (word for word)
// The check of d4ec848 (2026-11-26), each failing without its fix:
//      13d hands.cpp's line for a prompt that isn't a hand's holds the longest answer whole (the Clutch's was cut short at 256)
//      14d the session stopped (a runtime that stops it as the headset comes off), then the VR runtime dead with no event: xrPollEvent's
//      XR_ERROR_INSTANCE_LOST, the one call left, lets the crouch-and-hold go (thrown away, Left Ctrl stayed down with bf3 in front); PollEvents'
//      and OnPresent's lines
//      15d LetGoAtExit shuts the mod's presses first (a crash's other threads pressing again), the crash filter hands on by HandOn alone (the keys back
//      for a crash the game plays on from)
//      15e a key's release Windows refused (Task Manager in front) sent again alone once a second till it goes, never while the mod holds the key
//      again (Left Ctrl stayed down in every window till bf3's end); KeepKeysUp's lines
//      (finding C's injector half, a page of the mod's keys the injector made and let go of after a kill, is taken out: the injector stays the
//      cleared file, 15c)
// The tests with nobody in the headset (the proof check of 2026-11-25) and their review's findings:
//  16  weapon.txt filmtrigger's guard (FilmPullHeldOff): on the look written, what the rounds follow, not the stand-in's head (its gun 33.6 degrees above
//      it: the proof check of 2026-11-25): the head 45 and 70 down (the look 11 and 36 down) refused, as the old guard by the head let them through, the
//      AT4's sky shots (+50) refused, the look 45 down and lower taken; no look written, the stand-in off, a look not a number refused, each with its words;
//      16d a free hands round's real rounds (FilmRoundRefused, either session state): both guards, the head's and the look's: of the review's twelve heads
//      and guns above them, rounds only where the look is 45 down too (none where filmtrigger's would be refused), and never where RoundFireRefused refused;
//      16e input.cpp's FilmFireDown asking both (filmtrigger's pulls the look's again), never the head's alone
//  17  a film's pulls with the session focused (FilmPullFocused, FilmPullFocusedOff): only given, with the stand-in on and holding the gun, neither
//      controller tracked (the right's grip and aim, the left's grip), weapon.txt forceheadless 1 and the game in front (one of the 256 ways), each other
//      way with its words; anyone holding a controller: the right trigger's own; 17b Sync's gate asked so, its fire mapping through FilmFireDown only
//  18  weapon.txt xhold (StartXHold, StepXHold) at 72 Hz: X held from its first frame for its seconds, one press, said as it begins and ends; refused at
//      its first frame (the stand-in off, a controller tracked, the game not in front); cut short mid-hold (a controller tracked, "xhold 0", the clock
//      going back) with how long it held; a read while it holds leaves its end, one after it holds again; its seconds kept to 0.05-30; 18f its let-go
//      (XHoldDrops, with input.cpp's X tap modelled): a real X tap let go on the frame a refused hold is cut kept, a test's own hold cut short dropped
//      with nothing tapped, a real X still down never dropped, a hold over before a frame took it never down; 18g input.cpp dropping it so in both
//      branches, hands.cpp's stretch check while the stand-in holds the gun
//  19  weapon.txt "zoom 1" with nobody in the headset (ZoomAlone; Uprising's run of 2026-12-02: the word logged "held" and the FOV stayed 55): the right
//      mouse button held by the mod itself only with the word, the stand-in on and the game in front (one of the 8 ways); 19b input.cpp asks it so in
//      Sync's not-focused branch, lets it go in ReleaseAll, hands it to the zoom's mapping as the session focuses again (HandAloneButtons)
//  20  the session of 2026-12-02 (the 870 by hand): FireButton's TubeDry branch holds the pump's pull that fired off without a word (TubeDrySaid: refused
//      aloud in the shot's own millisecond before), a fresh pull said, the M1014's as before; a film's pull begins on its first frame held
//      (FilmPullBegins); 20c input.cpp lets FireButton's latches go as a film's pull begins while its pulls are the fire button's, and gives a film
//      dropped mid-pull one frame let go (the next film's pull pressed nothing before)
// The owner, 2026-12-03 evening ("The jump button's only the joystick"):
//  21  A never jumps: the jump mapping's down (ejectkey::JumpMappingDown) the right stick's click's timed press alone, never in a seat, no A to read;
//      21b input.cpp: A read through the jump action goes to AAsX alone (no value back), the mapping's down then false and set from the stick's
//      press by JumpMappingDown before the stance's belief reads it; no AJumps anywhere; the actions' names kept ("jump", "recenter") and their
//      names on SteamVR's screen saying what they do now; no profile's words calling A or a trackpad's click a jump
// Usage: inputrulestest (from the project's folder, for rows 9k, 11c, 13d, 14c, 14d, 15c, 15d, 15e, 16e, 17b, 18g, 19b, 20c, 21b)
// The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>
#include <type_traits>

#include "../src/ejectkey.h"
#include "../src/heldkeys.h"
#include "../src/inputrules.h"
#include "../src/keybind.h"
#include "../src/pickrules.h"
#include "../src/stance.h"
#include "../src/tracking.h"
#include "../src/usepoint.h"
#include "../src/xrprofiles.h"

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

constexpr float kPi = 3.14159265f;
constexpr float kNaN = std::numeric_limits<float>::quiet_NaN();

// ---- 1: the lone release ----
constexpr unsigned long long kStepMs = 14;  // (a frame at 72 Hz, about)
struct Frames {
    inputrules::ReleaseState s;
    unsigned long long now = 1000000;  // ms
    int sent[2] = {}, firsts[2] = {}, lasts[2] = {}, sentAway = 0, sentHeld = 0, sentOther = 0;
    unsigned long long sentAt[2][64] = {};  // each send's time (the first 64)
    // One step at ms: counts each release sent (the firsts and the lasts of their sends after), and any sent while bf3 wasn't in front, while the mod held
    // it or another button was held (all three wrong).
    inputrules::ReleaseOut At(unsigned long long ms, unsigned soldier, bool front, bool holdLeft = false, bool holdRight = false, bool other = false,
                              bool refusedLeft = false) {
        now = ms;
        inputrules::ReleaseIn in;
        in.nowMs = ms, in.soldier = soldier, in.front = front, in.modHolds[0] = holdLeft, in.modHolds[1] = holdRight, in.otherHeld = other;
        in.refused[0] = refusedLeft;
        const inputrules::ReleaseOut out = inputrules::StepRelease(s, in);
        for (int b = 0; b < 2; ++b) {
            if (!out.send[b])
                continue;
            if (sent[b] < 64)
                sentAt[b][sent[b]] = ms;
            ++sent[b];
            firsts[b] += !out.again[b];
            lasts[b] += out.last[b];
            sentAway += !front;
            sentHeld += in.modHolds[b];
            sentOther += other;
        }
        return out;
    }
    // ... a frame on.
    inputrules::ReleaseOut Step(unsigned soldier, bool front, bool holdLeft = false, bool holdRight = false, bool other = false, bool refusedLeft = false) {
        return At(now + kStepMs, soldier, front, holdLeft, holdRight, other, refusedLeft);
    }
    // ... frames on for ms.
    void Run(unsigned long long ms, unsigned soldier, bool front, bool holdLeft = false, bool holdRight = false) {
        const unsigned long long until = now + ms;
        while (now + kStepMs <= until)
            Step(soldier, front, holdLeft, holdRight);
    }
    bool Clean() const { return sentAway == 0 && sentHeld == 0 && sentOther == 0; }
};
using Why = inputrules::Why;

void RowRelease() {
    {
        // 1a: the game starts with bf3 in front and no soldier: nothing; the first soldier: both at once, for the soldier, then again 0.25, 0.5, 1, 2 and
        // 4 s after (each within a frame of its time; the last marked), and nothing more.
        Frames f;
        f.Step(0, true);
        const int before = f.sent[0] + f.sent[1];
        const inputrules::ReleaseOut first = f.Step(1, true);
        const unsigned long long t0 = f.now;
        f.Run(7000, 1, true);
        bool onTime = f.sent[0] == 1 + inputrules::kAgainCount && f.sent[1] == 1 + inputrules::kAgainCount;
        double worst = 0.0;
        for (int b = 0; b < 2 && onTime; ++b)
            for (int k = 0; k < inputrules::kAgainCount; ++k) {
                const double late = static_cast<double>(f.sentAt[b][k + 1]) - static_cast<double>(t0 + inputrules::kAgainMs[k]);
                worst = std::max(worst, std::fabs(late));
                onTime = onTime && late >= 0.0 && late < static_cast<double>(kStepMs);
            }
        Report("1a", "a new soldier: each button's release at once and again 0.25 to 4 s after, bf3 in front",
               before == 0 && first.send[0] && first.send[1] && first.why[0] == Why::kSoldier && first.why[1] == Why::kSoldier && !first.again[0] &&
                   first.newSoldier && onTime && f.firsts[0] == 1 && f.lasts[0] == 1 && f.lasts[1] == 1 && f.Clean(),
               "before the soldier %d; at it left %d right %d (for the soldier %d %d); in 7 s: left %d (%d first, %d last), right %d; the sends after the first "
               "at most %.0f ms off their times",
               before, first.send[0], first.send[1], first.why[0] == Why::kSoldier, first.why[1] == Why::kSoldier, f.sent[0], f.firsts[0], f.lasts[0], f.sent[1],
               worst);
    }
    {
        // 1b: a new soldier while another window is in front: nothing till bf3 is back in front; then its first, owed for the soldier, and its sends after.
        Frames f;
        f.Step(0, true);
        f.Step(0, false);
        f.Step(1, false);
        int away = 0;
        for (int k = 0; k < 300; ++k)
            away += f.Step(1, false).send[0];
        const inputrules::ReleaseOut back = f.Step(1, true);
        f.Run(5000, 1, true);
        Report("1b", "a new soldier with bf3 not in front: sent as it comes back", away == 0 && back.send[0] && back.send[1] && back.why[0] == Why::kSoldier &&
                                                                                     back.backInFront && f.firsts[0] == 1 && f.sent[0] == 1 + inputrules::kAgainCount && f.Clean(),
               "sent while away %d; back in front: left %d right %d, for the soldier %d; in all %d (%d first)", away, back.send[0], back.send[1],
               back.why[0] == Why::kSoldier, f.sent[0], f.firsts[0]);
    }
    {
        // 1c: bf3 out of the front and back (no new soldier): a first each coming back, owed for the coming back; out and back again: one more.
        Frames f;
        f.Step(3, true);
        f.Step(3, true);
        const int start = f.firsts[0];
        f.Step(3, false);
        const inputrules::ReleaseOut back = f.Step(3, true);
        f.Step(3, true);
        f.Step(3, false);
        f.Step(3, false);
        f.Step(3, true);
        Report("1c", "bf3 back in front: a first each coming back", start == 1 && back.send[0] && back.send[1] && back.why[0] == Why::kFront && back.backInFront &&
                                                                         f.firsts[0] == 3 && f.firsts[1] == 3 && f.sent[0] == 3 && f.Clean(),
               "the first soldier's %d; the first coming back left %d right %d (for coming back %d); firsts %d %d, sends %d", start, back.send[0], back.send[1],
               back.why[0] == Why::kFront, f.firsts[0], f.firsts[1], f.sent[0]);
    }
    {
        // 1d: the mod holds the fire button (a trigger, a film's press, the grenade launcher's shot): the left waits, the right goes; let go: the left.
        Frames f;
        f.Step(0, true);
        const inputrules::ReleaseOut at = f.Step(1, true, true, false);
        int held = 0;
        for (int k = 0; k < 200; ++k)
            held += f.Step(1, true, true, false).send[0];
        const inputrules::ReleaseOut letGo = f.Step(1, true, false, false);
        Report("1d", "the mod's own fire held: its release waits for it", !at.send[0] && at.send[1] && held == 0 && letGo.send[0] && !letGo.again[0] &&
                                                                                letGo.why[0] == Why::kSoldier && f.sent[0] == 1 && f.Clean(),
               "at the soldier: left %d right %d; while held %d; let go: left %d (its first %d, for the soldier %d); the right's sends meanwhile %d", at.send[0],
               at.send[1], held, letGo.send[0], !letGo.again[0], letGo.why[0] == Why::kSoldier, f.sent[1]);
    }
    {
        // 1e: weapon.txt "zoom 1" holds the right a long time: never sent while held, its first after; the left goes at once, a first for each soldier.
        Frames f;
        f.Step(0, true);
        int right = 0;
        for (int k = 0; k < 2000; ++k)
            right += f.Step(k < 1000 ? 1 : 2, true, false, true).send[1];
        const int leftFirsts = f.firsts[0];
        const inputrules::ReleaseOut off = f.Step(2, true, false, false);
        Report("1e", "the zoom held: the right's release never while it's held", right == 0 && leftFirsts == 2 && off.send[1] && !off.again[1] && f.firsts[1] == 1 && f.Clean(),
               "while held: right %d, the left's firsts %d (two soldiers); let go: right %d (its first %d)", right, leftFirsts, off.send[1], !off.again[1]);
    }
    {
        // 1f: a mouse button held that the mod isn't holding (a real click to bring bf3 to the front): nothing till it's let go.
        Frames f;
        f.Step(5, true);
        f.Step(5, true);
        f.Step(5, false);
        int clicked = 0;
        for (int k = 0; k < 20; ++k)
            clicked += f.Step(5, true, false, false, true).send[0];
        const inputrules::ReleaseOut after = f.Step(5, true);
        Report("1f", "a real button held: the release after it", clicked == 0 && after.send[0] && after.send[1] && f.sentOther == 0,
               "while held %d; let go: left %d right %d", clicked, after.send[0], after.send[1]);
    }
    {
        // 1g: the first step's front isn't a coming back; a first step away then in front is.
        Frames a, b;
        const inputrules::ReleaseOut first = a.Step(0, true);
        b.Step(0, false);
        const inputrules::ReleaseOut in = b.Step(0, true);
        Report("1g", "the first step: no coming back; away, then in front: one", !first.send[0] && !first.send[1] && in.send[0] && in.send[1] && in.backInFront,
               "first in front: %d %d; away then in front: %d %d", first.send[0], first.send[1], in.send[0], in.send[1]);
    }
    {
        // 1h: in front, the same soldier, its sends done, then 100000 frames: nothing. Flapping every frame for 1000 frames: a first each coming back (500)
        // and none of the sends after (each coming back starts them again), never away.
        Frames f;
        f.Step(1, true);
        f.Run(5000, 1, true);
        const int start = f.sent[0];
        for (int k = 0; k < 100000; ++k)
            f.Step(1, true);
        const int still = f.sent[0] - start;
        const int firstsBefore = f.firsts[0];
        for (int k = 0; k < 1000; ++k)
            f.Step(1, (k & 1) != 0);
        const int flaps = f.sent[0] - start - still, flapFirsts = f.firsts[0] - firstsBefore;
        Report("1h", "nothing while nothing changes; a first a coming back when it flaps", start == 1 + inputrules::kAgainCount && still == 0 && flaps == 500 &&
                                                                                                flapFirsts == 500 && f.Clean(),
               "the first soldier's %d sends; still: %d in 100000 frames; flapping: %d sends (%d firsts) of 500 returns, %d away", start, still, flaps, flapFirsts,
               f.sentAway);
    }
    {
        // 1i: Operation Swordbreaker's roof (13:22): the trigger held at the death (13:22:29.9), the headset off (13:22:33.6: the mod's buttons let go, bf3
        // in front throughout), the checkpoint's new soldier at 13:22:46.7: the fire release at that frame and again 0.25 to 4 s after, none while the
        // trigger was held (the old: none at all).
        Frames f;
        f.At(10000, 1, true);  // (the soldier who died: its own release at its start, long before)
        f.Run(5000, 1, true);
        const int before = f.sent[0];
        const double kFrame = 1.0 / 72.0;
        double first = -1.0, last = -1.0;
        int frames = 0;
        for (double t = 29.0; t < 70.0; t += kFrame, ++frames) {
            const bool trigger = t >= 29.9 && t < 33.6;
            const unsigned soldier = t >= 46.7 ? 2 : 1;
            const inputrules::ReleaseOut o = f.At(static_cast<unsigned long long>(t * 1000.0), soldier, true, trigger, false);
            if (o.send[0] && first < 0.0)
                first = t;
            if (o.send[0])
                last = t;
        }
        Report("1i", "Swordbreaker's roof replayed: the release at the new soldier, and again", f.sent[0] - before == 1 + inputrules::kAgainCount && first >= 46.7 - 1e-9 &&
                                                                                                    first < 46.7 + 2 * kFrame && last >= 50.7 - 1e-9 && last < 50.7 + 2 * kFrame && f.Clean(),
               "fire releases from the death on %d, the first at %.3f s (the new soldier at 46.700), the last at %.3f (50.700 wanted)", f.sent[0] - before, first, last);
    }
    {
        // 1j: the mod presses the fire button 0.1 s after the first and holds it to 1.7 s: nothing while held; at its let-go one send for the three due
        // (0.25, 0.5, 1 s: not made up for), then 2 and 4 s.
        Frames f;
        f.At(20000, 0, true);
        f.At(20014, 1, true);
        const int firstSends = f.sent[0];
        int held = 0;
        for (unsigned long long t = 20100; t < 21700; t += kStepMs)
            held += f.At(t, 1, true, true, false).send[0];
        const inputrules::ReleaseOut letGo = f.At(21700, 1, true);
        f.Run(4000, 1, true);
        Report("1j", "the sends after the first wait while the mod holds it, the ones due made one", firstSends == 1 && held == 0 && letGo.send[0] && letGo.again[0] &&
                                                                                                         f.sent[0] == 4 && f.lasts[0] == 1 && f.Clean(),
               "the first %d; while held %d; at the let-go %d; in all %d (4 wanted), the last marked %d", firstSends, held, letGo.send[0], f.sent[0], f.lasts[0]);
    }
    {
        // 1k: bf3 out of the front after the 0.25 s send, back at 3 s: nothing away; back: a first afresh for coming back, then its own sends after.
        Frames f;
        f.At(30000, 0, true);
        f.At(30014, 1, true);
        f.Run(300, 1, true);
        const int beforeAway = f.sent[0];
        int away = 0;
        for (unsigned long long t = f.now + kStepMs; t < 33014; t += kStepMs)
            away += f.At(t, 1, false).send[0];
        const inputrules::ReleaseOut back = f.At(33014, 1, true);
        f.Run(5000, 1, true);
        Report("1k", "out of the front between the sends: none away, afresh as it comes back", beforeAway == 2 && away == 0 && back.send[0] && !back.again[0] &&
                                                                                                    back.why[0] == Why::kFront && f.sent[0] == 2 + 1 + inputrules::kAgainCount &&
                                                                                                    f.firsts[0] == 2 && f.Clean(),
               "before going %d; away %d; back: %d (a first %d, for coming back %d); in all %d (%d firsts)", beforeAway, away, back.send[0], !back.again[0],
               back.why[0] == Why::kFront, f.sent[0], f.firsts[0]);
    }
    {
        // 1l: a release of the mod's own refused by Windows (input.cpp: that button's down then is its own, not a real one held): owed; not while bf3 is out
        // of the front, nor while the mod holds it again; sent as soon as neither, for the refusal.
        Frames f;
        f.At(40000, 7, true);
        f.Run(5000, 7, true);
        const int start = f.sent[0];
        int away = 0, held = 0;
        for (int k = 0; k < 50; ++k)
            away += f.Step(7, false, false, false, false, true).send[0];
        f.Step(7, true, true, false, false, true);  // (back in front with the mod holding it: a first owed for coming back too, waiting)
        for (int k = 0; k < 50; ++k)
            held += f.Step(7, true, true, false, false, true).send[0];
        const inputrules::ReleaseOut sent = f.Step(7, true, false, false, false, true);
        // ... and in front all along, nothing else owed: the refusal alone owes it.
        Frames g;
        g.At(50000, 7, true);
        g.Run(5000, 7, true);
        const inputrules::ReleaseOut alone = g.Step(7, true, false, false, false, true);
        Report("1l", "a release Windows refused: owed, sent once bf3 is in front and the mod lets go", start == 1 + inputrules::kAgainCount && away == 0 && held == 0 &&
                                                                                                         sent.send[0] && alone.send[0] && alone.why[0] == Why::kRefused &&
                                                                                                         !alone.send[1] && f.Clean() && g.Clean(),
               "away %d; held %d; then sent %d; in front all along: sent %d, for the refusal %d, the right %d", away, held, sent.send[0], alone.send[0],
               alone.why[0] == Why::kRefused, alone.send[1]);
    }
    {
        // 1m: the clock going back between the sends: the rest dropped, never a flood.
        Frames f;
        f.At(60000, 0, true);
        f.At(60014, 1, true);
        f.At(60300, 1, true);
        const int before = f.sent[0];
        f.At(50000, 1, true);
        for (int k = 0; k < 1000; ++k)
            f.Step(1, true);
        Report("1m", "the clock going back: the sends after it dropped", before == 2 && f.sent[0] == 2 && f.Clean(), "before %d, after %d", before, f.sent[0]);
    }
}

// ---- 2: the fire button's sends said ----
void RowSay() {
    {
        // 2a: 100 sends in one second with bf3 in front: two said; the next second's first says the 98.
        inputrules::SayState s;
        int said = 0;
        for (int k = 0; k < 100; ++k)
            said += inputrules::StepSay(s, 10000 + k * 9, true).say;
        const inputrules::SayOut next = inputrules::StepSay(s, 11000, true);
        Report("2a", "two lines a second in front, the rest told next", said == 2 && next.say && next.quiet == 98 && next.quietAway == 0,
               "said %d of 100; the next second's first: said %d, %d before it (%d away)", said, next.say, next.quiet, next.quietAway);
    }
    {
        // 2b: away sends: four a second, apart from the in-front ones' two.
        inputrules::SayState s;
        int said = 0;
        for (int k = 0; k < 10; ++k)
            said += inputrules::StepSay(s, 5000 + k, false).say;
        int inFront = 0;
        for (int k = 0; k < 10; ++k)
            inFront += inputrules::StepSay(s, 5100 + k, true).say;
        Report("2b", "four lines a second with bf3 not in front, two in front", said == 4 && inFront == 2, "away %d of 10, in front %d of 10", said, inFront);
    }
    {
        // 2c: a long fight: a tap every 5 frames for 60 s, a send each down and up (some stretches away): every send said or counted; at most six lines
        // in a second of the rule's own, twelve in any 1000 ms.
        inputrules::SayState s;
        int sends = 0, said = 0, counted = 0, worst = 0, inWindow = 0, slidingWorst = 0;
        unsigned long long windowFrom = 0, lines[64] = {};
        for (int frame = 0; frame < 72 * 60; ++frame) {
            const unsigned long long now = 100000 + static_cast<unsigned long long>(frame * 1000.0 / 72.0);
            if (frame % 5 > 1)
                continue;
            if (windowFrom == 0 || now - windowFrom >= 1000)
                windowFrom = now, inWindow = 0;
            const bool front = (frame / 360) % 7 != 3;  // (a stretch of every seven with bf3 not in front)
            const inputrules::SayOut o = inputrules::StepSay(s, now, front);
            ++sends;
            if (o.say) {
                lines[said % 64] = now;
                int recent = 0;
                for (int k = 0; k < 64 && k <= said; ++k)
                    recent += now - lines[(said - k) % 64] < 1000;
                slidingWorst = std::max(slidingWorst, recent);
                ++said;
                counted += o.quiet;
                worst = std::max(worst, ++inWindow);
            }
        }
        const int left = s.quiet;
        Report("2c", "a minute's fight: every send said or counted, six lines a second", said + counted + left == sends && worst <= 6 && slidingWorst <= 12,
               "%d sends: %d said, %d told in later lines, %d still to tell; the most lines in a second of the rule's %d, in any 1000 ms %d", sends, said, counted,
               left, worst, slidingWorst);
    }
    {
        // 2d: the clock going back: a fresh second, not a long silence.
        inputrules::SayState s;
        inputrules::StepSay(s, 50000, true);
        inputrules::StepSay(s, 50001, true);
        const bool third = inputrules::StepSay(s, 50002, true).say;
        const bool back = inputrules::StepSay(s, 40000, true).say;
        Report("2d", "the clock going back starts a second afresh", !third && back, "the third in a second %d; after the clock went back %d", third, back);
    }
}

// ---- 3: a film round's real rounds ----
void RowRoundFire() {
    const float d45 = -45.0f * kPi / 180.0f, d55 = -55.0f * kPi / 180.0f, d30 = -30.0f * kPi / 180.0f;
    const char* noWord = inputrules::RoundFireRefused(false, true, d55);
    const char* oneHand = inputrules::RoundFireRefused(true, false, d55);
    const char* up = inputrules::RoundFireRefused(true, true, d30);
    const char* nan = inputrules::RoundFireRefused(true, true, kNaN);
    const char* at45 = inputrules::RoundFireRefused(true, true, d45);
    const char* at55 = inputrules::RoundFireRefused(true, true, d55);
    const char* selfTest = inputrules::RoundFireRefused(false, false, d55);
    Report("3", "a round's pull fires only with the word, two hands and the head down",
           noWord && std::strstr(noWord, "fire 1") && oneHand && std::strstr(oneHand, "one hand") && up && std::strstr(up, "45 degrees") && nan && !at45 && !at55 &&
               selfTest && std::strstr(selfTest, "fire 1"),
           "no word: %s; one hand: %s; 30 down: %s; NaN: %s; 45 down: %s; 55 down: %s; the self-test's (test 1): %s", noWord ? noWord : "fires",
           oneHand ? oneHand : "fires", up ? up : "fires", nan ? nan : "fires", at45 ? at45 : "fires", at55 ? at55 : "fires", selfTest ? selfTest : "fires");
}

// ---- 4: X held waiting for the game's reload ----
// A frame's order as ammo.cpp has it: the game's count (raw) read, its rise looked at, the wait stepped; the hold comes from input's Sync later in the
// frame. The picture's magazine: the old rule put it in at the hold, the new at the step's kLoaded (and the game's own reload's kept insert).
struct Gun {
    int raw = 2;          // the game's count (1 kept in the chamber, 1 hidden)
    int last = 2;         // as last seen
    bool magOut = true;   // the picture (new rule)
    bool oldMagOut = true;  // the picture (old rule)
    int wrongFrames = 0, oldWrongFrames = 0;  // frames a magazine was drawn in a gun the game hadn't loaded (raw 2 or less)
    int loadedAt = -1;    // the frame the new rule drew it
};
void RowPress() {
    constexpr double kFrame = 1000.0 / 72.0;
    {
        // 4a, 4b: Rock and a Hard Place's F11: the magazine ejected, X held at 6.6 s, the game's count up 1.39 s after the hold.
        inputrules::PressWait w;
        Gun g;
        int seenLoaded = 0, before = 0;
        const unsigned long long t0 = 1000000;
        const bool none = inputrules::StepPress(w, t0, 7, false) == inputrules::PressSeen::kNone;
        for (int frame = 0; frame < 72 * 12; ++frame) {
            const unsigned long long now = t0 + static_cast<unsigned long long>(frame * kFrame);
            const double t = frame / 72.0;
            if (t >= 6.6 + 1.39 && g.raw == 2)
                g.raw = 32;  // (the game's 31 and the hidden round back on top)
            const bool rose = g.raw > g.last;
            g.last = g.raw;
            const inputrules::PressSeen s = inputrules::StepPress(w, now, 7, rose);
            if (s == inputrules::PressSeen::kLoaded) {
                ++seenLoaded;
                g.magOut = false;
                g.loadedAt = frame;
            }
            if (!g.magOut && g.raw <= 2)
                ++g.wrongFrames;
            if (!g.oldMagOut && g.raw <= 2)
                ++g.oldWrongFrames;
            if (t >= 6.6 && !w.at && g.loadedAt < 0 && seenLoaded == 0) {  // the hold, once
                w.at = now, w.gun = 7, w.loaded = 1;
                g.oldMagOut = false;
                before = frame;
            }
        }
        const double after = (g.loadedAt - before) / 72.0;
        Report("4a", "no wait: nothing", none, "kNone %d", none);
        Report("4b", "Rock and a Hard Place: the magazine drawn when the count rose", seenLoaded == 1 && !g.magOut && g.wrongFrames == 0 && after > 1.38 && after < 1.42,
               "loaded %d time(s), %.2f s after the hold; frames with a magazine the game hadn't loaded: %d (the old rule: %d, the hold to the rise)", seenLoaded,
               after, g.wrongFrames, g.oldWrongFrames);
    }
    {
        // 4c: Operation Swordbreaker's opening: six holds 4 s apart, the game refusing every one. The old rule drew a magazine at each; the new never.
        inputrules::PressWait w;
        Gun g;
        int loaded = 0, gaveUp = 0, waits = 0;
        const unsigned long long t0 = 2000000;
        for (int frame = 0; frame < 72 * 40; ++frame) {
            const unsigned long long now = t0 + static_cast<unsigned long long>(frame * kFrame);
            const inputrules::PressSeen s = inputrules::StepPress(w, now, 9, false);
            loaded += s == inputrules::PressSeen::kLoaded;
            gaveUp += s == inputrules::PressSeen::kGaveUp;
            if (!g.magOut && g.raw <= 2)
                ++g.wrongFrames;
            if (!g.oldMagOut && g.raw <= 2)
                ++g.oldWrongFrames;
            if (frame % (72 * 4) == 36 && frame < 72 * 24) {
                w.at = now, w.gun = 9, w.loaded = 1;  // (a hold while a wait runs starts it again)
                ++waits;
                g.oldMagOut = false;  // (the old rule's insert at the hold; the next tap's eject took it out again)
            }
            if (frame % (72 * 4) == 36 + 72 * 3)
                g.oldMagOut = true;
        }
        Report("4c", "Swordbreaker's six refused holds: never a magazine drawn", loaded == 0 && g.magOut && g.wrongFrames == 0 && g.oldWrongFrames > 0 && gaveUp == 1,
               "%d holds: loaded %d, gave up %d (the last, 8 s on); frames with a magazine drawn the game hadn't loaded: %d (the old rule %d)", waits, loaded,
               gaveUp, g.wrongFrames, g.oldWrongFrames);
    }
    {
        // 4d: the 8 s; a rise of three rounds (the last spare ones) loads; another gun ends it; the clock going back ends it.
        inputrules::PressWait w;
        w.at = 100000, w.gun = 3, w.loaded = 1;
        const bool waiting = inputrules::StepPress(w, 100000 + 7999, 3, false) == inputrules::PressSeen::kWaiting;
        const bool gave = inputrules::StepPress(w, 100000 + 8000, 3, false) == inputrules::PressSeen::kGaveUp && !w.at;
        w.at = 100000, w.gun = 3;
        const bool three = inputrules::StepPress(w, 100500, 3, true) == inputrules::PressSeen::kLoaded && !w.at;
        w.at = 100000, w.gun = 3;
        const bool other = inputrules::StepPress(w, 100500, 4, true) == inputrules::PressSeen::kOtherGun && !w.at;
        w.at = 100000, w.gun = 3;
        const bool newAtSame = inputrules::StepPress(w, 100500, 0, false) == inputrules::PressSeen::kOtherGun;
        w.at = 100000, w.gun = 3;
        const bool back = inputrules::StepPress(w, 99000, 3, false) == inputrules::PressSeen::kGaveUp;
        const bool after = inputrules::StepPress(w, 99000, 3, true) == inputrules::PressSeen::kNone;
        Report("4d", "the wait's end: 8 s, any rise, another gun, the clock", waiting && gave && three && other && newAtSame && back && after,
               "7.999 s waiting %d; 8 s gave up %d; three rounds loaded %d; another gun %d; a new gun at the same address %d; the clock back %d; then nothing %d",
               waiting, gave, three, other, newAtSame, back, after);
    }
    {
        // 4e: a magazine pushed home by hand during the wait (StillAsked): the game's reload of that hold not asked for from then, R down or let go, up to
        // 7.999 s after its let-go; asked again 8 s on, at a new press of R after it was let go, with another gun; never asked when it wasn't anyway.
        inputrules::HandOver h;
        const bool plain = inputrules::StillAsked(h, true, 5, 300) && !inputrules::StillAsked(h, false, 5, 300);
        h.gun = 5;
        const bool down = !inputrules::StillAsked(h, true, 5, 0);
        const bool up1 = !inputrules::StillAsked(h, true, 5, 1000);
        const bool up79 = !inputrules::StillAsked(h, true, 5, 7999);
        const bool out8 = inputrules::StillAsked(h, true, 5, 8000) && h.gun == 0;
        h = inputrules::HandOver{};
        h.gun = 5;
        inputrules::StillAsked(h, true, 5, 0);
        inputrules::StillAsked(h, true, 5, 500);
        const bool again = inputrules::StillAsked(h, true, 5, 0) && h.gun == 0;
        h = inputrules::HandOver{};
        h.gun = 5;
        const bool other = inputrules::StillAsked(h, true, 6, 100) && h.gun == 0;
        h = inputrules::HandOver{};
        h.gun = 5;
        const bool notAsked = !inputrules::StillAsked(h, false, 5, 100);
        Report("4e", "a magazine pushed home by hand in the wait: that hold's reload not asked for after it", plain && down && up1 && up79 && out8 && again && other && notAsked,
               "none: as asked %d; R down %d, 1 s %d, 7.999 s %d not asked; 8 s asked again %d; R pressed again %d; another gun %d; not asked anyway %d", plain, down,
               up1, up79, out8, again, other, notAsked);
    }
    {
        // 4f: Rock and a Hard Place's F11 with a hand quicker than the game: the magazine out (1 loaded and the hidden round: 2), X held, a fresh one
        // pushed home by hand 0.4 s after the hold (2 -> 32, 341 spare), then the game's reload landing on it 1.39 s after the hold, as on 2026-10-30 (its
        // 29 on top: 61, 312 spare). As ammo.cpp works it: undone to the hand's 32 and 341 (the old: kept, and 60 learned as the magazine's size). With
        // no hand first, the game's rise from 2 to 32 is kept as before.
        inputrules::HandOver h;
        h.gun = 7;
        pickrules::CountIn in;
        in.last = 32, in.raw = 61, in.spare = 312, in.hidden = 1, in.byHand = true;
        const bool askedByR = 1390 - 800 < pickrules::kReloadAskedMs;  // (R let go 0.8 s after X went down, 0.2 s after the hold)
        in.asked = inputrules::StillAsked(h, askedByR, 7, 1390 - 200);
        const pickrules::CountOut now = pickrules::SeeCount(in);
        pickrules::CountIn old = in;
        old.asked = askedByR;
        const pickrules::CountOut before = pickrules::SeeCount(old);
        pickrules::CountIn plainIn;
        plainIn.last = 2, plainIn.raw = 32, plainIn.spare = 341, plainIn.hidden = 1, plainIn.byHand = true;
        inputrules::HandOver none;
        plainIn.asked = inputrules::StillAsked(none, askedByR, 7, 1390 - 200);
        const pickrules::CountOut plain = pickrules::SeeCount(plainIn);
        Report("4f", "the game's reload landing on a hand's magazine: undone; with no hand first: kept",
               now.what == pickrules::CountSeen::kUndone && now.loaded == 32 && now.spare == 341 && before.what == pickrules::CountSeen::kKept &&
                   plain.what == pickrules::CountSeen::kKept,
               "now %d (%d loaded as the game counts them, %d spare); the old rule %d (kept, %d learned); no hand first %d", static_cast<int>(now.what), now.loaded,
               now.spare, static_cast<int>(before.what), in.raw - 1, static_cast<int>(plain.what));
    }
    {
        // 4g: what the rise draws: the magazine for both; the bolt for the M416 alone, the chamber for a held gun alone (a held gun's reload leaves the
        // M416's bolt as it was in its slot, and the other way round).
        const inputrules::PressDraw rifle = inputrules::DrawAtRise(inputrules::kPressRifle), held = inputrules::DrawAtRise(inputrules::kPressHeld);
        Report("4g", "the rise draws each gun's own: the M416's bolt, a held gun's chamber", rifle.magazine && rifle.bolt && !rifle.chamber && held.magazine && !held.bolt &&
                                                                                               held.chamber,
               "the M416: magazine %d, bolt %d, chamber %d; a held gun: magazine %d, bolt %d, chamber %d", rifle.magazine, rifle.bolt, rifle.chamber, held.magazine,
               held.bolt, held.chamber);
    }
}

// ---- 5: the tracking record ----
tracking::Frame Seen(double t, float x, float y, float z, bool sensed = false, float vx = 0, float vy = 0, float vz = 0) {
    tracking::Frame f;
    f.t = t, f.watched = true, f.positionValid = f.positionTracked = f.orientationValid = true;
    f.place[0] = x, f.place[1] = y, f.place[2] = z;
    f.sensed = sensed, f.speed[0] = vx, f.speed[1] = vy, f.speed[2] = vz;
    return f;
}
tracking::Frame Guessed(double t, float x, float y, float z) {
    tracking::Frame f = Seen(t, x, y, z);
    f.positionTracked = false;
    return f;
}
tracking::Frame NoPlace(double t) {
    tracking::Frame f;
    f.t = t, f.watched = true;
    return f;
}
tracking::Frame Off(double t) {
    tracking::Frame f;
    f.t = t;
    return f;
}

void RowTracking() {
    const double dt = 1.0 / 72.0;
    {
        // 5a-5f: seen, lost with a guess, the guess stopped, guessed again, seen again; seen again from none.
        tracking::Record r;
        const tracking::Out first = tracking::Step(r, Seen(10.0, 0.1f, 1.0f, 0.2f, true, 0.3f, 0.0f, -0.4f));
        tracking::Out still = tracking::Step(r, Seen(10.0 + dt, 0.1f, 1.0f, 0.19f, true, 0.3f, 0.0f, -0.4f));
        const bool a = first.watchedNow && first.firstWatch && first.change == tracking::Change::kNone && still.change == tracking::Change::kNone && r.haveSeen &&
                       r.speedKnown && r.speedSensed && std::fabs(r.seenSpeed[2] + 0.4f) < 1e-6f && std::fabs(r.seenAt[2] - 0.19f) < 1e-6f;
        const float seenZ = r.seenAt[2], speedZ = r.seenSpeed[2];
        const bool sensedThen = r.speedSensed;
        const tracking::Out lost = tracking::Step(r, Guessed(10.0 + 2 * dt, 0.12f, 1.0f, 0.15f));
        const bool b = lost.change == tracking::Change::kLost && lost.guessed && r.state == tracking::State::kGuessed && r.haveGuess &&
                       std::fabs(r.seenAt[2] - 0.19f) < 1e-6f;
        tracking::Step(r, Guessed(10.5, 0.15f, 1.0f, 0.10f));
        const tracking::Out stopped = tracking::Step(r, NoPlace(10.84 + 2 * dt));
        const bool c = stopped.change == tracking::Change::kGuessStopped && std::fabs(stopped.after - (10.84 + 2 * dt - (10.0 + 2 * dt))) < 1e-9 &&
                       std::fabs(stopped.guessOff - std::sqrt(0.05f * 0.05f + 0.09f * 0.09f)) < 1e-4f;
        const tracking::Out again = tracking::Step(r, Guessed(11.14 + 2 * dt, 0.0f, 1.2f, 0.0f));
        const bool d = again.change == tracking::Change::kGuessedAgain && std::fabs(again.after - 0.30) < 1e-6;
        const tracking::Out seen = tracking::Step(r, Seen(11.5, 0.0f, 1.26f, 0.08f));
        const bool e = seen.change == tracking::Change::kSeenAgain && seen.guessBefore && std::fabs(seen.guessOff - 0.1f) < 1e-4f &&
                       std::fabs(seen.after - (11.5 - (10.0 + dt))) < 1e-9 && r.state == tracking::State::kSeen;
        tracking::Step(r, NoPlace(12.0));
        const tracking::Out fromNone = tracking::Step(r, Seen(12.5, 0.0f, 1.0f, 0.0f));
        const bool f = fromNone.change == tracking::Change::kSeenAgain && !fromNone.guessBefore && std::fabs(fromNone.after - 1.0) < 1e-9;
        Report("5a", "seen: the record follows it, its own speed", a, "first watch %d, its place z %.3f, speed by the sensors %d (z %.2f m/s)", first.firstWatch, seenZ,
               sensedThen, speedZ);
        Report("5b", "lost, the runtime guessing: line 2", b, "change %d, guessed %d, last seen kept %d", static_cast<int>(lost.change), lost.guessed, b);
        Report("5c", "the guess stopped: line 3 with its time and its last guess's distance", c, "after %.3f s, the guess %.1f cm from the last seen place",
               stopped.after, stopped.guessOff * 100.0f);
        Report("5d", "guessed again after none: line 4", d, "after %.3f s", again.after);
        Report("5e", "seen again after a guess: line 5 with the guess's error", e, "after %.3f s, the guess %.1f cm off", seen.after, seen.guessOff * 100.0f);
        Report("5f", "seen again from no place: no guess just before", f, "after %.3f s, guess before %d", fromNone.after, fromNone.guessBefore);
    }
    {
        // 5g, 5h: the headset off (not watched) and on again: no loss and no regain said, "again" said; the first watch is no "again".
        tracking::Record r;
        tracking::Step(r, Seen(1.0, 0, 1, 0));
        tracking::Step(r, Seen(1.0 + dt, 0, 1, 0));
        const tracking::Out off = tracking::Step(r, Off(2.0));
        int lines = off.change != tracking::Change::kNone;
        for (int k = 1; k < 500; ++k)
            lines += tracking::Step(r, Off(2.0 + k * dt)).change != tracking::Change::kNone;
        const tracking::Out on = tracking::Step(r, NoPlace(30.0));
        const tracking::Out seen = tracking::Step(r, Seen(30.5, 0, 1, 0));
        const bool g = lines == 0 && !off.summary && r.everWatched && on.watchedNow && !on.firstWatch && on.change == tracking::Change::kNone &&
                       seen.change == tracking::Change::kSeenAgain && std::fabs(seen.after - 0.5) < 1e-9;
        Report("5g", "the headset off and on: no loss said, the watch afresh", g, "changes while off %d; on again: watched %d, again %d; then seen after %.2f s (from the watch's start)",
               lines, on.watchedNow, !on.firstWatch, seen.after);
    }
    {
        // 5h: a turn not valid with the place tracked is guessed; a place not finite is none.
        tracking::Record r;
        tracking::Frame noTurn = Seen(1.0, 0, 1, 0);
        noTurn.orientationValid = false;
        tracking::Step(r, noTurn);
        const bool guessed = r.state == tracking::State::kGuessed;
        tracking::Frame bad = Seen(1.1, kNaN, 1, 0);
        tracking::Step(r, bad);
        const bool none = r.state == tracking::State::kNone;
        Report("5h", "a turn not valid: guessed; a place not finite: no place", guessed && none, "guessed %d, none %d", guessed, none);
    }
    {
        // 5i: the speed by two seen places 1/72 s apart; not after a gap of 0.3 s; the sensors' when given.
        tracking::Record r;
        tracking::Step(r, Seen(5.0, 0.0f, 1.0f, 0.0f));
        tracking::Step(r, Seen(5.0 + dt, 0.01f, 1.0f, 0.0f));
        const bool step = r.speedKnown && !r.speedSensed && std::fabs(r.seenSpeed[0] - 0.72f) < 1e-3f;
        const float stepSpeed = r.seenSpeed[0];
        tracking::Step(r, Seen(5.3 + dt, 0.02f, 1.0f, 0.0f));
        const bool gap = !r.speedKnown;
        tracking::Step(r, Seen(5.3 + 2 * dt, 0.03f, 1.0f, 0.0f, true, 0.0f, 0.5f, 0.0f));
        const bool sensed = r.speedKnown && r.speedSensed && std::fabs(r.seenSpeed[1] - 0.5f) < 1e-6f;
        Report("5i", "the speed: by two places, not over a gap, its sensors' when given", step && gap && sensed, "two places %d (%.3f m/s), a 0.3 s gap not known %d, sensed %d",
               step, stepSpeed, gap, sensed);
    }
    {
        // 5j: a flicker every frame for a second: six changes said, the rest counted; seen 2 s: line 7 with them, their span and where.
        tracking::Record r;
        double t = 50.0;
        tracking::Step(r, Seen(t, 0.1f, 1.0f, -0.1f));
        int said = 0;
        for (int k = 1; k <= 72; ++k) {
            t += dt;
            const tracking::Out o = (k & 1) ? tracking::Step(r, NoPlace(t)) : tracking::Step(r, Seen(t, 0.1f, 1.0f, -0.1f));
            said += o.change != tracking::Change::kNone;
        }
        const int counted = r.unsaid;
        const double spanWanted = (72 - 7) * dt;  // (the seventh change, k 7, to the last, k 72)
        tracking::Out summary;
        int summaries = 0;
        for (int k = 1; k <= 72 * 3; ++k) {
            t += dt;
            const tracking::Out o = tracking::Step(r, Seen(t, 0.1f, 1.0f, -0.1f));
            if (o.summary && summaries++ == 0)
                summary = o;
        }
        const bool j = said == tracking::kChangesSaid && counted == 72 - tracking::kChangesSaid && summaries == 1 && summary.summaryCount == counted &&
                       std::fabs(summary.summarySpan - spanWanted) < 1e-6 && std::fabs(summary.summaryAt[0] - 0.1f) < 1e-5f && std::fabs(summary.summaryAt[2] + 0.1f) < 1e-5f;
        Report("5j", "a flicker: six said in ten seconds, the rest in one line once it holds 2 s", j,
               "said %d, counted %d; line 7 %d time(s): %d changes in %.3f s (%.3f wanted), about (%.2f %.2f %.2f)", said, counted, summaries, summary.summaryCount,
               summary.summarySpan, spanWanted, summary.summaryAt[0], summary.summaryAt[1], summary.summaryAt[2]);
        // ... and ten seconds on: twelve changes 1.1 s apart, six said at once, the next four within ten seconds of the first counted, the last two said as
        // the first two age out.
        int again = 0;
        t += 10.0;
        const int owedBefore = r.unsaid;
        for (int k = 1; k <= 12; ++k) {
            t += 1.1;
            again += ((k & 1) ? tracking::Step(r, NoPlace(t)) : tracking::Step(r, Seen(t, 0.1f, 1.0f, -0.1f))).change != tracking::Change::kNone;
        }
        Report("5k", "ten seconds on: six in any ten seconds again", again == 8 && owedBefore == 0 && r.unsaid == 4,
               "said %d of 12 changes 1.1 s apart (8 wanted), %d counted", again, r.unsaid);
        // ... counted ones owed as the headset comes off: said then.
        for (int k = 0; k < 20; ++k) {
            t += dt;
            (k & 1) ? tracking::Step(r, NoPlace(t)) : tracking::Step(r, Seen(t, 0.1f, 1.0f, -0.1f));
        }
        const int owed = r.unsaid;
        const tracking::Out off = tracking::Step(r, Off(t + dt));
        Report("5l", "changes counted when the headset comes off: said then", owed > 0 && off.summary && off.summaryUnwatched && off.summaryCount == owed && r.unsaid == 0,
               "owed %d; as it came off: line 7 %d (%d changes, not watched %d)", owed, off.summary, off.summaryCount, off.summaryUnwatched);
    }
}

// ---- 6: the grip ----
void RowSqueeze() {
    const float neck[3] = {0.0f, 1.0f, 0.0f};
    {
        // 6a: armed under 0.4, a squeeze past 0.6 once; held: once; let go and again: again.
        tracking::Record r;
        tracking::Step(r, Seen(1.0, 0.1f, 1.0f, -0.1f));
        int squeezes = 0, said = 0;
        const float grips[] = {0.0f, 0.3f, 0.5f, 0.7f, 0.9f, 1.0f, 0.8f, 0.5f, 0.45f, 0.65f, 0.3f, 0.65f, 0.0f};
        double t = 1.0;
        for (float g : grips) {
            t += 0.3;
            const tracking::SqueezeOut s = tracking::Squeeze(r, t, true, g, true, neck);
            squeezes += s.squeezed, said += s.say;
        }
        Report("6a", "a squeeze: past 0.6 from under 0.4, once a press", squeezes == 2 && said == 2, "squeezes %d, said %d (two wanted: 0.45 doesn't arm)", squeezes, said);
    }
    {
        // 6b: a seen hand 0.3 m from the neck point said, 0.8 m out front (the handguard) not; a hand not seen anywhere said; no body: not said for a seen hand.
        tracking::Record close, out, lost, nobody;
        tracking::Step(close, Seen(1.0, 0.2f, 0.9f, -0.2f));
        tracking::Step(out, Seen(1.0, 0.1f, 0.8f, -0.8f));
        tracking::Step(lost, Seen(1.0, 0.1f, 0.8f, -0.8f));
        tracking::Step(lost, NoPlace(1.1));
        tracking::Step(nobody, Seen(1.0, 0.2f, 0.9f, -0.2f));
        auto squeeze = [&](tracking::Record& r, bool body) {
            tracking::Squeeze(r, 2.0, true, 0.0f, body, neck);
            return tracking::Squeeze(r, 2.1, true, 1.0f, body, neck);
        };
        const tracking::SqueezeOut a = squeeze(close, true), b = squeeze(out, true), c = squeeze(lost, true), d = squeeze(nobody, false);
        Report("6b", "said near the neck point or not seen; not out front", a.say && b.squeezed && !b.say && c.say && d.squeezed && !d.say,
               "0.3 m: %d; 0.8 m out front: %d (squeezed %d); not seen: %d; no body placed: %d", a.say, b.say, b.squeezed, c.say, d.say);
    }
    {
        // 6c: ten squeezes in a second: four said, the fifth on counted, the next said a second on tells them.
        tracking::Record r;
        tracking::Step(r, Seen(1.0, 0.1f, 1.0f, -0.1f));
        int said = 0;
        double t = 3.0;
        for (int k = 0; k < 10; ++k) {
            tracking::Squeeze(r, t, true, 0.0f, true, neck);
            t += 0.05;
            said += tracking::Squeeze(r, t, true, 1.0f, true, neck).say;
        }
        tracking::Squeeze(r, 5.0, true, 0.0f, true, neck);
        const tracking::SqueezeOut next = tracking::Squeeze(r, 5.05, true, 1.0f, true, neck);
        Report("6c", "four squeezes a second said, the rest told next", said == 4 && next.say && next.unsaidBefore == 6, "said %d of 10; the next: said %d, %d before it",
               said, next.say, next.unsaidBefore);
    }
    {
        // 6d: a grip held while it isn't read (the controller asleep, the headset off) is no squeeze when it's read again; a grip not a number: nothing.
        tracking::Record r;
        tracking::Step(r, Seen(1.0, 0.1f, 1.0f, -0.1f));
        tracking::Squeeze(r, 1.0, true, 0.0f, true, neck);
        tracking::Squeeze(r, 1.1, false, 1.0f, true, neck);
        const tracking::SqueezeOut held = tracking::Squeeze(r, 1.2, true, 1.0f, true, neck);
        const tracking::SqueezeOut nan = tracking::Squeeze(r, 1.3, true, kNaN, true, neck);
        tracking::Squeeze(r, 1.4, true, 0.0f, true, neck);
        const tracking::SqueezeOut fresh = tracking::Squeeze(r, 1.5, true, 1.0f, true, neck);
        Report("6d", "a grip held through not being read: no squeeze; NaN: nothing", !held.squeezed && !nan.squeezed && fresh.squeezed,
               "held through %d, NaN %d, fresh after %d", held.squeezed, nan.squeezed, fresh.squeezed);
    }
}

// ---- 7: the places ----
void RowPlaces() {
    {
        // 7a: each place's middle is at it.
        int right = 0;
        for (int k = 0; k < tracking::kPlaceCount; ++k)
            right += std::strcmp(tracking::Word(tracking::kPlaces[k].middle), tracking::kPlaces[k].at) == 0;
        Report("7a", "each place's middle: at it", right == tracking::kPlaceCount, "%d of %d", right, tracking::kPlaceCount);
    }
    {
        // 7b: no point of a 1 cm grid inside two places (the belly too).
        int two = 0, points = 0;
        for (int x = -40; x <= 40; ++x)
            for (int y = -70; y <= 20; ++y)
                for (int z = -35; z <= 45; ++z) {
                    const float p[3] = {x * 0.01f, y * 0.01f, z * 0.01f};
                    int inside = 0;
                    for (int k = 0; k < tracking::kPlaceCount; ++k)
                        inside += tracking::SizeIn(p, tracking::kPlaces[k]) <= 1.0f;
                    two += inside > 1;
                    ++points;
                }
        Report("7b", "no point of a 1 cm grid in two places", two == 0, "%d of %d points in two", two, points);
    }
    {
        // 7c: "by", "in front", "low", "elsewhere", not finite.
        const float by[3] = {0.17f + 0.08f * 1.3f, -0.09f, 0.04f};  // 1.3 of the right shoulder's size out to its right
        const float front[3] = {0.0f, -0.2f, 0.5f}, low[3] = {0.0f, -0.75f, 0.0f}, behind[3] = {0.0f, 0.3f, -0.5f}, bad[3] = {kNaN, 0.0f, 0.0f};
        const char* w[5] = {tracking::Word(by), tracking::Word(front), tracking::Word(low), tracking::Word(behind), tracking::Word(bad)};
        Report("7c", "the words outside the places", std::strcmp(w[0], "by the right shoulder") == 0 && std::strcmp(w[1], "in front") == 0 && std::strcmp(w[2], "low") == 0 &&
                                                        std::strcmp(w[3], "elsewhere") == 0 && std::strcmp(w[4], "elsewhere") == 0,
               "%s; %s; %s; %s; %s", w[0], w[1], w[2], w[3], w[4]);
    }
    {
        // 7d: the body's axes as the pouch's: heading 0, right is +x and forward -z; a quarter turn left, right is -z and forward -x.
        const float neck[3] = {1.0f, 1.0f, 1.0f};
        const float a[3] = {1.2f, 0.9f, 0.7f};  // 20 cm right, 10 down, 30 forward at heading 0
        float p[3], q[3];
        tracking::FromNeck(a, neck, 0.0f, p);
        const float b[3] = {0.7f, 0.9f, 0.8f};  // at heading 90 degrees: 20 cm right (-z), 10 down, 30 forward (-x)
        tracking::FromNeck(b, neck, kPi / 2.0f, q);
        const bool ok = std::fabs(p[0] - 0.2f) < 1e-5f && std::fabs(p[1] + 0.1f) < 1e-5f && std::fabs(p[2] - 0.3f) < 1e-5f && std::fabs(q[0] - 0.2f) < 1e-5f &&
                        std::fabs(q[1] + 0.1f) < 1e-5f && std::fabs(q[2] - 0.3f) < 1e-5f;
        Report("7d", "the body's axes: right, up, forward at two headings", ok, "heading 0 (%.3f %.3f %.3f); 90 degrees (%.3f %.3f %.3f)", p[0], p[1], p[2], q[0], q[1], q[2]);
    }
}

// ---- 8: the time ----
void RowTime() {
    LARGE_INTEGER f, t0, t1;
    QueryPerformanceFrequency(&f);
    volatile int sink = 0;
    double worst = 0.0;
    const char* worstName = "";
    auto time = [&](const char* name, auto&& body) {
        double best = 1e30;
        for (int run = 0; run < 3; ++run) {
            QueryPerformanceCounter(&t0);
            for (int k = 0; k < 200000; ++k)
                body(k);
            QueryPerformanceCounter(&t1);
            best = std::min(best, static_cast<double>(t1.QuadPart - t0.QuadPart) / f.QuadPart * 1e6 / 200000.0);
        }
        if (best > worst)
            worst = best, worstName = name;
    };
    inputrules::ReleaseState rs;
    inputrules::SayState ss;
    inputrules::PressWait pw;
    tracking::Record tr;
    const float neck[3] = {0.0f, 1.0f, 0.0f};
    time("StepRelease", [&](int k) {
        inputrules::ReleaseIn in;
        in.nowMs = 1000 + static_cast<unsigned long long>(k) * kStepMs;
        in.soldier = static_cast<unsigned>(k >> 10), in.front = (k & 3) != 0;
        sink = sink + inputrules::StepRelease(rs, in).send[0];
    });
    time("StepSay", [&](int k) { sink = sink + inputrules::StepSay(ss, 1000 + k, (k & 7) != 0).say; });
    time("StepPress", [&](int k) {
        if (!pw.at)
            pw.at = 1000 + k, pw.gun = 5;
        sink = sink + static_cast<int>(inputrules::StepPress(pw, 1000 + k, 5, (k & 255) == 0));
    });
    time("tracking::Step", [&](int k) {
        const tracking::Frame fr = (k & 15) ? Seen(k * 0.0139, 0.1f, 1.0f, -0.1f) : NoPlace(k * 0.0139);
        sink = sink + static_cast<int>(tracking::Step(tr, fr).change);
    });
    time("tracking::Squeeze", [&](int k) { sink = sink + tracking::Squeeze(tr, k * 0.0139, true, (k & 1) ? 1.0f : 0.0f, true, neck).say; });
    time("tracking::Word", [&](int k) {
        const float p[3] = {(k % 80 - 40) * 0.01f, (k % 90 - 70) * 0.01f, (k % 80 - 35) * 0.01f};
        sink = sink + tracking::Word(p)[3];
    });
    time("FilmPullHeldOff", [&](int k) { sink = sink + (inputrules::FilmPullHeldOff(true, (k & 3) != 0, -0.01f * (k % 157)) != nullptr); });
    time("FilmPullFocused", [&](int k) { sink = sink + inputrules::FilmPullFocused(k & 1, k & 2, k & 4, k & 8, k & 16, k & 32, k & 64, k & 128); });
    time("FilmRoundRefused", [&](int k) {
        sink = sink + (inputrules::FilmRoundRefused(true, (k & 1) != 0, -0.01f * (k % 157), true, (k & 2) != 0, -0.01f * (k % 131)) != nullptr);
    });
    inputrules::XHold xh;
    time("StepXHold", [&](int k) {
        if (!xh.until)
            inputrules::StartXHold(xh, 1000 + static_cast<unsigned long long>(k) * kStepMs, 2.0f);
        sink = sink + inputrules::StepXHold(xh, 1000 + static_cast<unsigned long long>(k) * kStepMs, true, false, (k & 1023) == 0, true).down;
    });
    inputrules::ViewKeyState vk;
    time("StepViewKey", [&](int k) {
        sink = sink + inputrules::StepViewKey(vk, 1000 + static_cast<unsigned long long>(k) * kStepMs, (k & 63) < 50, true, (k & 255) != 7).step;
    });
    inputrules::ClickState cs;
    time("StepClick", [&](int k) {
        inputrules::ClickIn in;
        in.nowMs = 1000 + static_cast<unsigned long long>(k) * kStepMs;
        in.held = (k & 127) < 30;
        in.push = (k & 7) * 0.05f;
        in.forRecenter = in.held;
        sink = sink + inputrules::StepClick(cs, in).jump;
    });
    time("GameMove", [&](int k) { sink = sink + inputrules::GameMove(0.3f, 0.9f, (k % 360) * 0.0174f, (k & 64) != 0).player; });
    Report("8", "the time", worst < 1.0, "the slowest %s %.4f us a call", worstName, worst);
}

// ---- 10: the right stick's click ----
// The rule before 2026-11-26 (input.cpp at f1552ad), for the times before and after: the recenter held 1.5 s (a slip of 0.2 s kept), the jump as a click
// let go within 0.3 s, the stick under half pushed all through it (the push as last read: the frame before's), once it had stayed let go 50 ms.
struct OldClick {
    unsigned long long clickAt = 0, letGoAt = 0, since = 0, heldAt = 0;
    float most = 0.0f, lastPush = 0.0f;
    bool wasHeld = false, waiting = false, done = false;
    int Step(unsigned long long now, bool held, float push) {  // bit 0 a jump, bit 1 a recenter
        int out = 0;
        if (held)
            heldAt = now;
        if (!held && now - heldAt > 200) {
            since = 0;
            done = false;
        } else if (held && !since) {
            since = now;
        } else if (held && since && !done && now - since >= 1500) {
            done = true;
            out |= 2;
        }
        if (held && !wasHeld) {
            clickAt = now;
            most = lastPush;
            waiting = false;
        } else if (held) {
            most = std::max(most, lastPush);
        } else if (wasHeld) {
            letGoAt = now;
            waiting = now - clickAt < 300 && most < 0.5f && !done;
        }
        if (waiting && !held && now - letGoAt >= 50) {
            waiting = false;
            out |= 1;
        }
        wasHeld = held;
        lastPush = push;
        return out;
    }
};
// A thumb on the click, a frame every kStepMs: the new rule and the old side by side, the jumps, recenters and refusals counted, and when.
struct Clicks {
    inputrules::ClickState s;
    OldClick old;
    unsigned long long now = 1000000, pressAt = 0;
    unsigned long long step = kStepMs;  // the frames' length (ms), and what the rule is told of it (0: nothing, its 72 Hz frame)
    float frameMs = 0.0f;
    float push = 0.0f;
    bool cutscene = false, pad = false, standing = true;
    int jumps = 0, recenters = 0, oldJumps = 0, oldRecenters = 0, pushed = 0, slips = 0, heldFrom = 0;
    unsigned long long jumpAt = 0, recenterAt = 0, oldJumpAt = 0, oldRecenterAt = 0;
    inputrules::ClickWhy jumpLate = inputrules::ClickWhy::kNone;  // the first jump's: decided after the press, why
    float refusedAt = 0.0f;
    bool last = false;
    void Frame(bool held) {
        if (held && !last && !pressAt)
            pressAt = now;
        inputrules::ClickIn in;
        in.nowMs = now;
        in.held = held;
        // (On the Vive's trackpad its place only while it's clicked away from its middle, as input.cpp reads it.)
        float x = push, y = 0.0f;
        if (pad) {
            const xrprofiles::Pad p = xrprofiles::PadTurn(push, 0.0f, held, inputrules::kJumpStickMost);
            x = p.x, y = p.y;
        }
        in.push = std::sqrt(x * x + y * y);
        if (!(push == push))
            in.push = push;  // (a push not a number, as read)
        in.forRecenter = xrprofiles::HeldForRecenter(held, pad, in.push, inputrules::kJumpStickMost);
        in.cutscene = cutscene;
        in.standing = standing;
        in.frameMs = frameMs;
        const inputrules::ClickOut o = inputrules::StepClick(s, in);
        if (o.jump && !jumps++) {
            jumpAt = now;
            jumpLate = o.late;
        }
        if (o.recenter && !recenters++)
            recenterAt = now;
        pushed += o.no == inputrules::ClickNo::kPushed;
        slips += o.no == inputrules::ClickNo::kSlip;
        heldFrom += o.no == inputrules::ClickNo::kHeldFrom;
        if (o.no == inputrules::ClickNo::kPushed)
            refusedAt = o.push;
        const int before = old.Step(now, held, in.push);
        if ((before & 1) && !oldJumps++)
            oldJumpAt = now;
        if ((before & 2) && !oldRecenters++)
            oldRecenterAt = now;
        last = held;
        now += step;
    }
    void Hold(bool held, unsigned long long ms) {
        const unsigned long long until = now + ms;
        while (now < until)
            Frame(held);
    }
    long long Since(unsigned long long at) const { return at ? static_cast<long long>(at - pressAt) : -1; }
};

void RowClick() {
    {
        Clicks c;
        c.push = 0.05f;
        c.Hold(false, 500);
        c.Hold(true, 100);  // a quick click
        c.Hold(false, 1000);
        Report("10a", "a quick click: the jump the frame it goes down, as A's (the rule before: on its let-go)", c.jumps == 1 && c.Since(c.jumpAt) == 0 &&
               c.oldJumps == 1 && c.Since(c.oldJumpAt) > 100 && c.recenters == 0, "the jump %lld ms after the press (the rule before: %lld ms); recenters %d",
               c.Since(c.jumpAt), c.Since(c.oldJumpAt), c.recenters);
    }
    for (int scene = 0; scene < 2; ++scene) {
        Clicks c;
        c.cutscene = scene != 0;
        c.Hold(false, 500);
        c.Hold(true, 2500);  // held to recenter
        c.Hold(false, 500);
        const long long at = c.Since(c.recenterAt);
        if (!scene)
            Report("10b", "held: the recenter at 1 s (was 1.5), once a hold; in play one jump, at its press", c.recenters == 1 && at >= 1000 && at < 1000 + kStepMs &&
                   c.jumps == 1 && c.Since(c.jumpAt) == 0 && c.oldRecenters == 1 && c.Since(c.oldRecenterAt) >= 1500 && c.oldJumps == 0,
                   "the recenter %lld ms after the press (the rule before: %lld, no jump); jumps %d, %lld ms after the press", at, c.Since(c.oldRecenterAt), c.jumps,
                   c.Since(c.jumpAt));
        else {
            // (A quick click in one: a jump as it's let go, as before 2026-11-26, a prompt's Space answered: the cellar fight's JumpClimb, the
            // interrogation's first prompt. The review of 32b5f2a: it refused every click there.)
            Clicks q;
            q.cutscene = true;
            q.Hold(false, 500);
            q.Hold(true, 100);
            q.Hold(false, 500);
            Report("10c", "... in a cutscene's camera: held no jump, the recenter at 1 s; a quick click a jump as it's let go, as before (a prompt's Space)",
                   c.recenters == 1 && at >= 1000 && at < 1000 + kStepMs && c.jumps == 0 && q.jumps == 1 && q.oldJumps == 1 &&
                       q.Since(q.jumpAt) == q.Since(q.oldJumpAt) && q.jumpLate == inputrules::ClickWhy::kCutscene && q.recenters == 0,
                   "held: the recenter %lld ms after the press, jumps %d; a quick click: jumps %d, %lld ms after the press (the rule before: %lld), said as a "
                   "cutscene's %d",
                   at, c.jumps, q.jumps, q.Since(q.jumpAt), q.Since(q.oldJumpAt), q.jumpLate == inputrules::ClickWhy::kCutscene ? 1 : 0);
        }
    }
    {
        // A slip of the thumb in the hold (70 ms let go at 0.5 s): the same hold. A let-go of 300 ms: the hold over, the next press a fresh click.
        Clicks c;
        c.Hold(false, 500);
        c.Hold(true, 500);
        c.Hold(false, 70);
        c.Hold(true, 1500);
        const long long slipAt = c.Since(c.recenterAt);
        const int slipJumps = c.jumps, slipRecenters = c.recenters;
        c.Hold(false, 500);
        Clicks d;
        d.Hold(false, 500);
        d.Hold(true, 500);
        d.Hold(false, 300);
        const unsigned long long rePress = d.now;
        d.Hold(true, 1500);
        const long long longAt = d.recenterAt ? static_cast<long long>(d.recenterAt - rePress) : -1;
        Report("10d", "a slip of the thumb in the hold: no second jump, the recenter still 1 s from the press; let go 0.3 s: a fresh click, jumped, its own 1 s",
               slipJumps == 1 && c.slips == 1 && slipRecenters == 1 && slipAt >= 1000 && slipAt < 1000 + kStepMs && d.jumps == 2 && d.recenters == 1 &&
                   longAt >= 1000 && longAt < 1000 + kStepMs,
               "the slip: jumps %d (refused as a slip %d), the recenter %lld ms after the press; the long let-go: jumps %d, the recenter %lld ms after the re-press",
               slipJumps, c.slips, slipAt, d.jumps, longAt);
    }
    {
        // The stick: pushed over at the click (a turn, a crouch or prone held), coming back from over, swinging out through the click (a flick: 0.35
        // at its frame, all the way the next), a click's own wobble, a push not a number.
        struct Case {
            const char* what;
            float before, at, then;
            bool jumps;
        };
        const Case cases[] = {
            {"pushed over", 0.6f, 0.6f, 0.6f, false},
            {"held down for prone", 1.0f, 1.0f, 1.0f, false},
            {"coming back from over", 0.7f, 0.3f, 0.3f, false},
            {"a flick swinging out", 0.05f, 0.35f, 1.0f, false},
            {"a click's own wobble", 0.05f, 0.15f, 0.15f, true},
            {"resting still", 0.02f, 0.02f, 0.02f, true},
            {"just under half, still", 0.45f, 0.48f, 0.48f, true},
        };
        int right = 0;
        char wrong[512] = "";
        for (const Case& k : cases) {
            Clicks c;
            c.push = k.before;
            c.Hold(false, 300);
            c.push = k.at;
            c.Frame(true);
            c.push = k.then;
            c.Hold(true, 86);
            c.push = 0.0f;
            c.Hold(false, 300);
            if ((c.jumps == 1) == k.jumps && (k.jumps || c.pushed == 1))
                ++right;
            else
                std::snprintf(wrong + std::strlen(wrong), sizeof(wrong) - std::strlen(wrong), " [%s: jumps %d, refused %d]", k.what, c.jumps, c.pushed);
        }
        Clicks n;
        n.Hold(false, 300);
        n.push = std::numeric_limits<float>::quiet_NaN();
        n.Hold(true, 100);
        Report("10e", "the stick: pushed over, held for prone, coming back, swinging out (a flick) no jump (said); a click's own wobble, resting, just under "
               "half a jump; not a number none",
               right == static_cast<int>(sizeof(cases) / sizeof(cases[0])) && n.jumps == 0 && n.pushed == 1, "%d of %zu right%s; a push not a number: jumps %d",
               right, sizeof(cases) / sizeof(cases[0]), wrong, n.jumps);
    }
    {
        // A click held at the very first read (held as the mod starts): no press, no jump. Two clicks 0.1 s apart: one jump; 0.25 s apart: two.
        Clicks c;
        c.Hold(true, 300);
        c.Hold(false, 300);
        Clicks d;
        d.Hold(false, 300);
        d.Hold(true, 56);
        d.Hold(false, 98);
        d.Hold(true, 56);
        d.Hold(false, 500);
        Clicks e;
        e.Hold(false, 300);
        e.Hold(true, 56);
        e.Hold(false, 252);
        e.Hold(true, 56);
        e.Hold(false, 500);
        Report("10f", "a click held at the first read: no jump; two clicks 0.1 s apart: one jump; 0.25 s apart: two", c.jumps == 0 && c.heldFrom == 1 &&
               d.jumps == 1 && d.slips == 1 && e.jumps == 2, "held from the first read: jumps %d; 0.1 s apart %d (a slip %d); 0.25 s apart %d", c.jumps, d.jumps, d.slips,
               e.jumps);
    }
    {
        // The Vive's wands (xrprofiles.h: the right trackpad turns, clicked at its edge): at its edge no jump and no recenter; in its middle both.
        Clicks edge;
        edge.pad = true;
        edge.push = 0.8f;
        edge.Hold(false, 300);
        edge.Hold(true, 2000);
        Clicks middle;
        middle.pad = true;
        middle.push = 0.1f;
        middle.Hold(false, 300);
        middle.Hold(true, 2000);
        Report("10g", "the Vive's trackpad: clicked at its edge (a turn) no jump and no recenter; in its middle a jump at once, the recenter at 1 s",
               edge.jumps == 0 && edge.recenters == 0 && edge.pushed == 1 && middle.jumps == 1 && middle.Since(middle.jumpAt) == 0 && middle.recenters == 1 &&
                   middle.Since(middle.recenterAt) >= 1000 && middle.Since(middle.recenterAt) < 1000 + kStepMs,
               "the edge: jumps %d, recenters %d; the middle: the jump %lld ms, the recenter %lld ms after the press", edge.jumps, edge.recenters,
               middle.Since(middle.jumpAt), middle.Since(middle.recenterAt));
    }
    {
        // The review of 32b5f2a, finding 1: crouched or prone (stance::Standing false) the game's jump stands the soldier up, and 32b5f2a's jump at the
        // press stood him up at every recenter ("stood up 0 ms after the press"). Held 1.1 s: no jump, the recenter at 1 s (the user's design of
        // 2026-11-05: "held = recenter, with no jump"); a quick click: a jump as it's let go, at the rule before's time; let go after 0.35 s, or
        // pushed over while held: none (said).
        Clicks held;
        held.standing = false;
        held.Hold(false, 500);
        held.Hold(true, 1100);
        held.Hold(false, 500);
        Clicks quick;
        quick.standing = false;
        quick.Hold(false, 500);
        quick.Hold(true, 100);
        quick.Hold(false, 500);
        Clicks slow;
        slow.standing = false;
        slow.Hold(false, 500);
        slow.Hold(true, 350);
        slow.Hold(false, 500);
        Clicks pushedOver;
        pushedOver.standing = false;
        pushedOver.Hold(false, 500);
        pushedOver.Hold(true, 42);
        pushedOver.push = 0.9f;  // (a flick down to go prone, the click still down)
        pushedOver.Hold(true, 56);
        pushedOver.push = 0.0f;
        pushedOver.Hold(false, 500);
        const long long heldAt = held.Since(held.recenterAt);
        Report("10h", "crouched or prone: held 1.1 s no jump, the recenter at 1 s; a quick click a jump as it's let go (the time before); 0.35 s or pushed over none",
               held.jumps == 0 && held.recenters == 1 && heldAt >= 1000 && heldAt < 1000 + kStepMs && quick.jumps == 1 && quick.oldJumps == 1 &&
                   quick.Since(quick.jumpAt) == quick.Since(quick.oldJumpAt) && quick.jumpLate == inputrules::ClickWhy::kNotStanding && slow.jumps == 0 &&
                   slow.oldJumps == 0 && pushedOver.jumps == 0 && pushedOver.pushed == 1 && pushedOver.oldJumps == 0,
               "held: jumps %d, the recenter %lld ms after the press; quick: jumps %d, %lld ms after the press (the rule before: %lld); 0.35 s: jumps %d; pushed "
               "over: jumps %d (said %d)",
               held.jumps, heldAt, quick.jumps, quick.Since(quick.jumpAt), quick.Since(quick.oldJumpAt), slow.jumps, pushedOver.jumps, pushedOver.pushed);
    }
    {
        // Finding 4: an accidental click as a slow push down begins (the review's probe: 0.06 to 0.24 a frame, clicked two frames in, the stick on to
        // all the way, then let go): no jump at any, as the rule before (32b5f2a jumped at 0.06 and 0.1, a crouch after it).
        int jumps = 0, oldJumps = 0;
        char said[256] = "";
        for (float rate : {0.06f, 0.1f, 0.15f, 0.2f, 0.24f}) {
            Clicks c;
            c.Hold(false, 300);
            float p = 0.0f;
            for (int i = 0; i < 2; ++i) {
                p = std::fmin(1.0f, p + rate);
                c.push = p;
                c.Frame(false);
            }
            for (int i = 0; i < 12; ++i) {
                p = std::fmin(1.0f, p + rate);
                c.push = p;
                c.Frame(true);
            }
            c.push = 1.0f;
            c.Hold(false, 560);
            jumps += c.jumps;
            oldJumps += c.oldJumps;
            std::snprintf(said + std::strlen(said), sizeof(said) - std::strlen(said), " %.2f: %d", rate, c.jumps);
        }
        Report("10i", "an accidental click as a slow push down begins (0.06 to 0.24 a frame): no jump, as the rule before", jumps == 0 && oldJumps == 0,
               "jumps by the push's rate:%s; the rule before %d", said, oldJumps);
    }
    {
        // Finding 4 and the review's note: a click whose press moves the stick 0.1 to 0.4 in its own frame, back to 0.1 after: a jump within
        // kJumpWatchMs, the stick still again (32b5f2a refused it from 0.26; the rule before jumped as it was let go).
        int within = 0, cases = 0;
        char said[256] = "";
        for (float d : {0.1f, 0.2f, 0.26f, 0.3f, 0.4f}) {
            Clicks c;
            c.Hold(false, 300);
            c.push = d;
            c.Frame(true);
            c.push = 0.1f;
            c.Hold(true, 70);
            c.push = 0.0f;
            c.Hold(false, 400);
            ++cases;
            within += c.jumps == 1 && c.Since(c.jumpAt) >= 0 && c.Since(c.jumpAt) <= static_cast<long long>(inputrules::kJumpWatchMs) &&
                      c.jumpLate == inputrules::ClickWhy::kNone && c.oldJumps == 1;
            std::snprintf(said + std::strlen(said), sizeof(said) - std::strlen(said), " %.2f: %d at %lld ms", d, c.jumps, c.Since(c.jumpAt));
        }
        Report("10j", "a click's own wobble of 0.1 to 0.4 in its frame: a jump within kJumpWatchMs, still again", within == cases, "%d of %d;%s", within, cases, said);
    }
    {
        // The stillness by the frame's length: at 120 Hz (8 ms frames) the slow push of 4.3 a second (0.036 a frame, clicked at 0.18) is no jump, told
        // the frame's length; judged by a 72 Hz frame's 0.05 it would be one at the press. A still click at 120 Hz: at once.
        auto slowPush = [](float frameMs) {
            Clicks c;
            c.step = 8;
            c.frameMs = frameMs;
            c.Hold(false, 304);
            float p = 0.0f;
            for (int i = 0; i < 4; ++i) {
                p += 0.036f;
                c.push = p;
                c.Frame(false);
            }
            for (int i = 0; i < 20; ++i) {
                p = std::fmin(1.0f, p + 0.036f);
                c.push = p;
                c.Frame(true);
            }
            c.Hold(false, 400);
            return c;
        };
        const Clicks told = slowPush(8.3f), untold = slowPush(0.0f);
        Clicks still;
        still.step = 8;
        still.frameMs = 8.3f;
        still.push = 0.03f;
        still.Hold(false, 304);
        still.Hold(true, 96);
        still.Hold(false, 400);
        Report("10k", "at 120 Hz: the slow push's click no jump (the frame's length told; at a 72 Hz frame's it would jump at once); a still click at once",
               told.jumps == 0 && untold.jumps == 1 && untold.Since(untold.jumpAt) == 0 && still.jumps == 1 && still.Since(still.jumpAt) == 0,
               "told 8.3 ms: jumps %d; not told: %d (%lld ms after the press); a still click: %d, %lld ms after the press", told.jumps, untold.jumps,
               untold.Since(untold.jumpAt), still.jumps, still.Since(still.jumpAt));
    }
    {
        // Crouched, a quick click let go, then the stick pushed over within its 50 ms (a flick down right after): no jump (said); and a let-go
        // jump's own wait of 50 ms (the rule before's), a fresh press in it no jump (the same hold), its own let-go deciding again.
        Clicks c;
        c.standing = false;
        c.Hold(false, 500);
        c.Hold(true, 70);
        c.push = 0.9f;
        c.Hold(false, 300);
        Clicks d;
        d.standing = false;
        d.Hold(false, 500);
        d.Hold(true, 56);
        d.Hold(false, 28);  // (let go 28 ms: under its 50)
        d.Hold(true, 56);
        d.Hold(false, 500);
        Report("10l", "a let-go jump's 50 ms: the stick pushed over in them no jump (said); pressed again in them, decided at that let-go, one jump",
               c.jumps == 0 && c.pushed == 1 && d.jumps == 1 && d.slips == 1 && d.oldJumps == 1,
               "pushed over: jumps %d (said %d); pressed again: jumps %d (a slip %d; the rule before %d)", c.jumps, c.pushed, d.jumps, d.slips, d.oldJumps);
    }
}

// ---- 9: Page Up and Page Down, a step of the player's view ----
// One key's frames, every kStepMs as the hotkeys are polled (once a Present). Counts the steps and each refusal, and when the first step came.
struct ViewKey {
    inputrules::ViewKeyState s;
    int steps = 0;
    int refused[inputrules::kViewKeyNos] = {};
    unsigned long long firstStepAt = 0;
    bool Frame(unsigned long long now, bool down, bool front, bool focused) {
        const inputrules::ViewKeyOut out = inputrules::StepViewKey(s, now, down, front, focused);
        if (out.step && !steps++)
            firstStepAt = now;
        ++refused[static_cast<int>(out.refused)];
        return out.step;
    }
    int Refused() const { return refused[1] + refused[2] + refused[3]; }
};
// The rule of d32a39b, for the replays: a press counted at its first frame down with the game's window in front, nothing else asked.
struct OldViewKey {
    bool was = false;
    int steps = 0;
    void Frame(bool down, bool front) {
        steps += down && !was && front;
        was = down;
    }
};
// A press of `ms` from `now` (down at the frames before now + ms, then a frame up), focused and in front as `at` says at each frame's ms into it.
template <typename At>
void Press(ViewKey& k, OldViewKey& old, unsigned long long& now, unsigned long long ms, At at) {
    const unsigned long long from = now;
    for (; now - from < ms; now += kStepMs) {
        bool front = true, focused = true;
        at(now - from, front, focused);
        k.Frame(now, true, front, focused);
        old.Frame(true, front);
    }
    k.Frame(now, false, true, true);
    old.Frame(false, true);
    now += kStepMs;
}
void Press(ViewKey& k, OldViewKey& old, unsigned long long& now, unsigned long long ms, bool front, bool focused) {
    Press(k, old, now, ms, [&](unsigned long long, bool& f, bool& s) { f = front, s = focused; });
}
// Up for ms (a frame each kStepMs).
void Up(ViewKey& k, OldViewKey& old, unsigned long long& now, unsigned long long ms) {
    for (const unsigned long long from = now; now - from < ms; now += kStepMs) {
        k.Frame(now, false, true, true);
        old.Frame(false, true);
    }
}
// The whole of a text file, or "" if it can't be read (from the project's folder).
std::string ReadText(const char* path) {
    std::string text;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") == 0 && f) {
        char buffer[65536];
        for (size_t got; (got = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
            text.append(buffer, got);
        std::fclose(f);
    }
    return text;
}
// The line holding `what` in text, its end of line taken off ("" when none).
std::string LineWith(const std::string& text, const char* what) {
    const size_t at = text.find(what);
    if (at == std::string::npos)
        return "";
    const size_t from = text.rfind('\n', at) == std::string::npos ? 0 : text.rfind('\n', at) + 1;
    const size_t to = text.find_first_of("\r\n", at);
    return text.substr(from, to == std::string::npos ? std::string::npos : to - from);
}
bool NamesPageKeys(const std::string& s) {
    for (const char* word : {"Page Up", "Page Down", "PgUp", "PgDn", "pageup", "pagedown"})
        if (s.find(word) != std::string::npos)
            return true;
    return false;
}
void RowViewKeys() {
    using inputrules::kViewHoldMs;
    constexpr unsigned long long kT0 = 5000000;
    {
        // 9a: a tap of 120 ms with the headset on: nothing, said once as let go too soon.
        ViewKey k;
        OldViewKey old;
        unsigned long long now = kT0;
        Press(k, old, now, 120, true, true);
        Report("9a", "a quick tap steps nothing", k.steps == 0 && k.refused[3] == 1 && k.Refused() == 1 && old.steps == 1,
               "steps %d (d32a39b's rule: %d); refused as let go too soon %d, in all %d", k.steps, old.steps, k.refused[3], k.Refused());
    }
    {
        // 9b: held 0.6 s with the headset on: one step, at the first frame 0.5 s or more into the hold; none before, none at the let-go; 476 ms: none.
        ViewKey k, shortK;
        OldViewKey old, shortOld;
        unsigned long long now = kT0, from = now;
        Press(k, old, now, 600, true, true);
        unsigned long long now2 = kT0 + 100000;
        Press(shortK, shortOld, now2, 490, true, true);  // (its last frame down 476 ms in)
        const unsigned long long after = k.firstStepAt - from;
        Report("9b", "held half a second: one step, at 0.5 s", k.steps == 1 && after >= kViewHoldMs && after < kViewHoldMs + kStepMs && k.Refused() == 0 &&
                                                               shortK.steps == 0 && shortK.refused[3] == 1,
               "held 600 ms: %d step(s), %llu ms into the hold, %d refused; held 490 ms (its last frame 476): %d steps, let go too soon %d", k.steps, after,
               k.Refused(), shortK.steps, shortK.refused[3]);
    }
    {
        // 9c: the keyboard knocked off the desk on 2026-11-18 (08:15:57.539 to 08:16:00.145, the F11 presses' times: 0, 128, 225, 2383, 2606 ms), here
        // on Page Down, each a knock of 60 ms, the game in front. With the headset just off (the session at 3, as the owner's runtime has it): no step
        // (d32a39b's rule: five, 25 degrees kept in bf3vr.player.ini); with it focused all along (a runtime without a proximity sensor): no step either.
        const unsigned long long knocks[] = {0, 128, 225, 2383, 2606};
        ViewKey off, on;
        OldViewKey oldOff, oldOn;
        for (int run = 0; run < 2; ++run) {
            ViewKey& k = run ? on : off;
            OldViewKey& old = run ? oldOn : oldOff;
            unsigned long long now = kT0 + run * 100000ull;
            const unsigned long long from = now;
            for (unsigned long long at : knocks) {
                Up(k, old, now, from + at > now ? from + at - now : 0);
                Press(k, old, now, 60, true, run == 1);
            }
        }
        Report("9c", "the knocked keyboard of 2026-11-18: no step, headset off or on", off.steps == 0 && on.steps == 0 && off.refused[2] == 5 &&
                                                                                       on.refused[3] == 5 && oldOff.steps == 5 && oldOn.steps == 5,
               "the headset off: %d steps (refused unfocused %d); focused all along: %d steps (let go too soon %d); d32a39b's rule: %d and %d steps",
               off.steps, off.refused[2], on.steps, on.refused[3], oldOff.steps, oldOn.steps);
    }
    {
        // 9d: a keyboard lying on the key 30 s: focused (no proximity sensor), one step and no more; the headset off, none.
        ViewKey on, off;
        OldViewKey oldOn, oldOff;
        unsigned long long now = kT0, now2 = kT0 + 100000;
        const unsigned long long from = now;
        Press(on, oldOn, now, 30000, true, true);
        Press(off, oldOff, now2, 30000, true, false);
        Report("9d", "a key held down 30 s: one step at most", on.steps == 1 && on.firstStepAt - from < kViewHoldMs + kStepMs && off.steps == 0 &&
                                                                     off.refused[2] == 1 && off.Refused() == 1,
               "focused: %d step(s); the headset off: %d steps, refused %d time(s)", on.steps, off.steps, off.Refused());
    }
    {
        // 9e: a hold begun with the headset off and the headset put on 0.3 s into it (2 s in all): nothing; let go and held again: a step.
        ViewKey k;
        OldViewKey old;
        unsigned long long now = kT0;
        Press(k, old, now, 2000, [](unsigned long long ms, bool& front, bool& focused) { front = true, focused = ms >= 300; });
        const int before = k.steps;
        Up(k, old, now, 200);
        Press(k, old, now, 600, true, true);
        Report("9e", "a hold begun with the headset off: nothing, the headset on or not", before == 0 && k.steps == 1 && k.refused[2] == 1 && k.refused[3] == 0,
               "the hold begun off: %d steps (refused unfocused %d, let go too soon %d); the next hold: %d step(s) in all", before, k.refused[2], k.refused[3],
               k.steps);
    }
    {
        // 9f: the headset taken off 0.3 s into a hold of 2 s: nothing, said once; the next hold with it on: a step.
        ViewKey k;
        OldViewKey old;
        unsigned long long now = kT0;
        Press(k, old, now, 2000, [](unsigned long long ms, bool& front, bool& focused) { front = true, focused = ms < 300; });
        const int before = k.steps, refusedBefore = k.Refused();
        Up(k, old, now, 200);
        Press(k, old, now, 600, true, true);
        Report("9f", "the headset off in the middle of a hold: nothing, said once", before == 0 && refusedBefore == 1 && k.refused[2] == 1 && k.steps == 1,
               "the hold: %d steps, refused %d time(s); the next: %d step(s) in all", before, refusedBefore, k.steps);
    }
    {
        // 9g: another window in front 0.2 s into a hold: nothing, even with the game back in front before the half second.
        ViewKey k;
        OldViewKey old;
        unsigned long long now = kT0;
        Press(k, old, now, 1500, [](unsigned long long ms, bool& front, bool& focused) { front = ms < 200 || ms > 400, focused = true; });
        Report("9g", "another window in front during the hold: nothing", k.steps == 0 && k.refused[1] == 1 && k.Refused() == 1,
               "%d steps; refused with another window in front %d, in all %d", k.steps, k.refused[1], k.Refused());
    }
    {
        // 9h: a hold that stepped, then the headset off or another window in front while it's still held: no second step, nothing refused.
        ViewKey k;
        OldViewKey old;
        unsigned long long now = kT0;
        Press(k, old, now, 3000, [](unsigned long long ms, bool& front, bool& focused) { front = ms < 2000, focused = ms < 1000; });
        Report("9h", "after its step, a hold refuses nothing and steps no more", k.steps == 1 && k.Refused() == 0, "%d step(s), %d refused", k.steps, k.Refused());
    }
    {
        // 9i: the clock going back a second 0.3 s into a hold: no step at once; the hold counted from there, a step 0.5 s later, once.
        inputrules::ViewKeyState s;
        int steps = 0;
        unsigned long long now = kT0, stepAt = 0;
        for (; now < kT0 + 300; now += kStepMs)
            steps += inputrules::StepViewKey(s, now, true, true, true).step;
        const unsigned long long back = now - 1000;
        bool stepAtJump = false;
        for (now = back; now < back + 2000; now += kStepMs) {
            const bool step = inputrules::StepViewKey(s, now, true, true, true).step;
            if (step && !steps)
                stepAt = now;
            stepAtJump = stepAtJump || (step && now == back);
            steps += step;
        }
        Report("9i", "the clock going back: the hold counted from there", steps == 1 && !stepAtJump && stepAt - back >= kViewHoldMs && stepAt - back < kViewHoldMs + kStepMs,
               "%d step(s), %llu ms after the clock went back", steps, stepAt - back);
    }
    {
        // 9j: Page Up and Page Down down together, each its own hold: Page Up held 800 ms steps once; Page Down, tapped 100 ms and held again from
        // 126 ms to the end, has its tap refused and its hold stepped once, half a second into that hold (not counted from the tap).
        ViewKey up, down;
        unsigned long long now = kT0;
        for (; now < kT0 + 800; now += kStepMs) {
            up.Frame(now, true, true, true);
            down.Frame(now, now < kT0 + 100 || now >= kT0 + 120, true, true);
        }
        up.Frame(now, false, true, true);
        down.Frame(now, false, true, true);
        Report("9j", "each key its own hold", up.steps == 1 && down.steps == 1 && down.refused[3] == 1 && down.firstStepAt - kT0 >= 126 + kViewHoldMs,
               "Page Up held 800 ms: %d step(s); Page Down tapped then held: %d step(s), %llu ms after the tap began, the tap let go too soon %d", up.steps,
               down.steps, down.firstStepAt - kT0, down.refused[3]);
    }
    {
        // 9k: the developer's keys' words in what ships (the integration review of 2026-11-25, finding 13): the release's bf3vr.ini line for dev_keys
        // is the mod's own default's (src\config.cpp, the file the mod writes when there's none), and neither it nor tools\drawhunt.ps1's developer
        // list and note names Page Up or Page Down: they're the player's, and a player told they need dev_keys=1 turns on F12 (Steam's screenshot
        // key, the skeleton finder's scan) and the rest with it. Read from the project's folder.
        const std::string code = ReadText("src\\config.cpp"), ini = ReadText("release\\settings\\bf3vr.ini"), hunt = ReadText("tools\\drawhunt.ps1");
        std::string codeLine;
        if (const size_t at = code.find("\"; dev_keys=1:"); at != std::string::npos) {
            const size_t end = code.find("\\n\"", at);
            codeLine = end == std::string::npos ? "" : code.substr(at + 1, end - at - 1);
        }
        const std::string iniLine = LineWith(ini, "; dev_keys=1:");
        // drawhunt.ps1's developer keys: from its note ("# The mod's developer keys") to the end of the line that lists them ("$Action -in ...").
        std::string huntDev;
        if (const size_t at = hunt.find("# The mod's developer keys"); at != std::string::npos) {
            const size_t list = hunt.find("$Action -in", at);
            const size_t end = list == std::string::npos ? std::string::npos : hunt.find('\n', list);
            huntDev = hunt.substr(at, end == std::string::npos ? std::string::npos : end - at);
        }
        const bool read = !code.empty() && !ini.empty() && !hunt.empty();
        Report("9k", "the developer's keys' words in what ships name no Page Up / Page Down", read && !codeLine.empty() && iniLine == codeLine && !NamesPageKeys(iniLine) &&
                                                                                                 !huntDev.empty() && huntDev.find("'delete'") != std::string::npos &&
                                                                                                 !NamesPageKeys(huntDev),
               "%s; release\\settings\\bf3vr.ini: \"%s\" (src\\config.cpp's: %s); tools\\drawhunt.ps1's developer list: %s",
               read ? "read from the project's folder" : "src\\config.cpp, release\\settings\\bf3vr.ini or tools\\drawhunt.ps1 not read (run from the project's folder)",
               iniLine.c_str(), codeLine.empty() ? "not found" : iniLine == codeLine ? "the same" : codeLine.c_str(),
               huntDev.empty() ? "not found" : NamesPageKeys(huntDev) ? "NAMES Page Up / Page Down" : "no Page Up / Page Down");
    }
    {
        // 9l: the session focused as the keys ask it (SessionFocused): the state 5, the session running and not lost, a frame begun within a second.
        // SteamVR closed or crashed in play (the review of the keys' lane, 2026-11-25): an instance lost (xr_runtime.cpp's failed flag set, running
        // off, no event read after it: the state left at 5), or a VR runtime gone without a word (the state at 5, still running, xrWaitFrame failing
        // every frame: no frame begun after it); a hold of 0.6 s 2 s later then steps nothing (the state alone, as 1d49750 asked it: a step, kept in
        // bf3vr.player.ini as "held with the headset on"). With frames begun at 72 Hz all along: the hold steps, as before.
        using inputrules::SessionFocused;
        const unsigned long long n = kT0;
        const bool live = SessionFocused(5, true, false, n, n - kStepMs), edgeIn = SessionFocused(5, true, false, n, n - 999),
                   ahead = SessionFocused(5, true, false, n, n + 5);  // (a frame begun after the clock: as just now)
        const bool lost = SessionFocused(5, false, true, n, n - kStepMs), failedAlone = SessionFocused(5, true, true, n, n - kStepMs),
                   stopped = SessionFocused(5, false, false, n, n - kStepMs), silent = SessionFocused(5, true, false, n, n - 1500),
                   edgeOut = SessionFocused(5, true, false, n, n - 1000), never = SessionFocused(5, true, false, n, 0),
                   notFive = SessionFocused(3, true, false, n, n - kStepMs) || SessionFocused(4, true, false, n, n - kStepMs) ||
                             SessionFocused(6, true, false, n, n - kStepMs);
        const bool unit = live && edgeIn && ahead && !lost && !failedAlone && !stopped && !silent && !edgeOut && !never && !notFive;
        // The end to end: frames every kStepMs; up to 1 s in, each a frame begun; then, for "gone" and "lost", none begun (lost: failed, not running).
        ViewKey alive, gone, lostKey, goneOld, lostOld;
        unsigned long long begun[3] = {0, 0, 0};
        for (unsigned long long t = kT0; t < kT0 + 3000; t += kStepMs) {
            const bool down = t >= kT0 + 2000 && t < kT0 + 2600, after = t >= kT0 + 1000;
            for (int run = 0; run < 3; ++run)
                if (run == 0 || !after)
                    begun[run] = t - kStepMs;  // (the frame before this one's Present began)
            alive.Frame(t, down, true, SessionFocused(5, true, false, t, begun[0]));
            gone.Frame(t, down, true, SessionFocused(5, true, false, t, begun[1]));
            lostKey.Frame(t, down, true, SessionFocused(5, !after, after, t, begun[2]));
            goneOld.Frame(t, down, true, true);  // (the state alone: 5 all along)
            lostOld.Frame(t, down, true, true);
        }
        Report("9l", "SteamVR gone in play: the state left at focused steps nothing", unit && alive.steps == 1 && gone.steps == 0 && lostKey.steps == 0 &&
                                                                                        gone.refused[2] == 1 && lostKey.refused[2] == 1 && goneOld.steps == 1 &&
                                                                                        lostOld.steps == 1,
               "the rule: live %d, 999 ms %d, ahead %d; lost %d, failed alone %d, stopped %d, 1.5 s without a frame %d, 1000 ms %d, never begun %d, state "
               "3/4/6 %d; held 0.6 s: frames begun all along %d step(s), the runtime gone silent %d (refused unfocused %d), the instance lost %d (refused "
               "unfocused %d); the state alone (1d49750): %d and %d",
               live, edgeIn, ahead, lost, failedAlone, stopped, silent, edgeOut, never, notFive, alive.steps, gone.steps, gone.refused[2], lostKey.steps,
               lostKey.refused[2], goneOld.steps, lostOld.steps);
    }
    {
        // 9m: a gap in the frames (kViewGapMs: a load's stall, the owner's 11-19 log has seconds of 1-4 frames). The review's case: frames at 72 Hz,
        // then only at 1000 and 1600 ms, then at 72 Hz again; two knocks of 60 ms, each seen by the one frame in its time: no step (1d49750 counted the
        // two frames one hold of 0.6 s: a step, kept for good). The key really held across the stall: one step, half a second after the frame that
        // ended the gap, not at it. A hold that stepped before a stall: none again after it, nothing refused. At 30 frames a second (33 ms apart, no
        // gap): a step at the first frame half a second in, as at 72.
        ViewKey knocks, held, before, slow;
        unsigned long long t = kT0;
        for (; t < kT0 + 1000; t += kStepMs)
            knocks.Frame(t, false, true, true), held.Frame(t, false, true, true);
        knocks.Frame(kT0 + 1000, true, true, true), held.Frame(kT0 + 1000, true, true, true);
        knocks.Frame(kT0 + 1600, true, true, true), held.Frame(kT0 + 1600, true, true, true);
        for (t = kT0 + 1600 + kStepMs; t < kT0 + 2600; t += kStepMs)
            knocks.Frame(t, false, true, true), held.Frame(t, true, true, true);
        held.Frame(t, false, true, true);
        const unsigned long long heldAfter = held.steps ? held.firstStepAt - (kT0 + 1600) : 0;
        for (t = kT0; t < kT0 + 1500; t += kStepMs)
            before.Frame(t, true, true, true);
        for (t += 600; t < kT0 + 3600; t += kStepMs)
            before.Frame(t, true, true, true);
        before.Frame(t, false, true, true);
        for (t = kT0; t < kT0 + 800; t += 33)
            slow.Frame(t, true, true, true);
        slow.Frame(t, false, true, true);
        const unsigned long long slowAfter = slow.steps ? slow.firstStepAt - kT0 : 0;
        Report("9m", "a gap in the frames counts the hold afresh", knocks.steps == 0 && knocks.refused[3] == 1 && held.steps == 1 && heldAfter >= kViewHoldMs &&
                                                                   heldAfter < kViewHoldMs + kStepMs && before.steps == 1 && before.Refused() == 0 &&
                                                                   slow.steps == 1 && slowAfter >= kViewHoldMs && slowAfter < kViewHoldMs + 33,
               "two knocks seen across a 600 ms gap: %d steps (let go too soon %d); held across it: %d step(s), %llu ms after the gap; stepped before a "
               "stall, held through it: %d step(s), %d refused; at 30 frames a second: %d step(s), %llu ms in",
               knocks.steps, knocks.refused[3], held.steps, heldAfter, before.steps, before.Refused(), slow.steps, slowAfter);
    }
    {
        // 9n: both keys' steps of one frame as the view's (ViewKeysStep). Pressed in the same frame and held 1 s: both holds step at the same frame,
        // and the view moves nothing (the old line, Page Down's -5 whenever it stepped: -5 for good with Page Up's hold used up, a keyboard lying on
        // both keys); held on, neither steps again. Each alone: +1, -1. Page Down pressed 0.1 s into Page Up's hold: +1 at Page Up's half second,
        // -1 at Page Down's, each its own frame: back where it was.
        using inputrules::ViewKeysStep;
        const bool alone = ViewKeysStep(true, false) == 1 && ViewKeysStep(false, true) == -1 && ViewKeysStep(false, false) == 0;
        ViewKey up, down, up2, down2;
        int together = 0, togetherFrames = 0, staggered = 0, staggeredFrames = 0;
        unsigned long long t = kT0;
        for (; t < kT0 + 1000; t += kStepMs) {
            const int a = ViewKeysStep(up.Frame(t, true, true, true), down.Frame(t, true, true, true));
            const int b = ViewKeysStep(up2.Frame(t, true, true, true), down2.Frame(t, t >= kT0 + 100, true, true));
            together += a, togetherFrames += a != 0, staggered += b, staggeredFrames += b != 0;
        }
        up.Frame(t, false, true, true), down.Frame(t, false, true, true), up2.Frame(t, false, true, true), down2.Frame(t, false, true, true);
        Report("9n", "both keys stepping at one frame move nothing", alone && together == 0 && togetherFrames == 0 && up.steps == 1 && down.steps == 1 &&
                                                                     staggered == 0 && staggeredFrames == 2 && up2.steps == 1 && down2.steps == 1,
               "each alone %s; pressed together, held 1 s: moved %d in %d frame(s), the holds stepped %d and %d (used up); Page Down 0.1 s later: moved %d "
               "in %d frames",
               alone ? "+1 / -1" : "WRONG", together, togetherFrames, up.steps, down.steps, staggered, staggeredFrames);
    }
}

// 10: the use key tapped for a free hand's click (inputrules::UseTapRefused, input.cpp's TapInteract).
void RowUseTap() {
    using inputrules::UseTapIn;
    using inputrules::UseTapNo;
    using inputrules::UseTapRefused;
    // 11a: each refusal alone; all clear: tapped. The order: bf3 behind first, then a gun's seat, no key, a tap held, Y holding it.
    {
        UseTapIn clear;
        clear.front = true, clear.nowMs = 100000;
        const auto with = [&](auto edit) {
            UseTapIn in = clear;
            edit(in);
            return UseTapRefused(in);
        };
        const bool each = UseTapRefused(clear) == UseTapNo::kNone && with([](UseTapIn& in) { in.front = false, in.seated = true; }) == UseTapNo::kNotInFront &&
                          with([](UseTapIn& in) { in.seated = true, in.haveKey = false; }) == UseTapNo::kSeat &&
                          with([](UseTapIn& in) { in.haveKey = false, in.useDown = true; }) == UseTapNo::kNoKey &&
                          with([](UseTapIn& in) { in.tapUntilMs = in.nowMs + 50, in.useDown = true; }) == UseTapNo::kTapHeld &&
                          with([](UseTapIn& in) { in.useDown = true; }) == UseTapNo::kKeyDown && UseTapRefused(UseTapIn{}) == UseTapNo::kNotInFront;
        bool words = true;
        for (int n = 0; n <= static_cast<int>(UseTapNo::kTapHeld); ++n)
            words = words && std::strlen(inputrules::UseTapWord(static_cast<UseTapNo>(n))) > 0;
        Report("11a", "the use key's tap: each refusal alone and its order; all clear tapped; every refusal's words", each && words, "each %d, words %d", each, words);
    }
    // 11b: one tap a click, a new press each: a tap held 200 ms (kUseTapMs) refuses another till 60 ms after it ends (the game reads its keys at 30 Hz: a
    // press then would be the old one's), then taps; the clock going back before a tap's end: refused till it's past again; no tap yet (0): tapped.
    {
        UseTapIn in;
        in.front = true;
        const unsigned long long t0 = 200000, end = t0 + inputrules::kUseTapMs;
        in.tapUntilMs = end;
        int refusedFrom = -1, tappedAt = -1;
        for (unsigned long long t = t0; t < t0 + 600; t += 14) {
            in.nowMs = t;
            const UseTapNo n = UseTapRefused(in);
            if (n == UseTapNo::kTapHeld && refusedFrom < 0)
                refusedFrom = static_cast<int>(t - t0);
            if (n == UseTapNo::kNone && tappedAt < 0)
                tappedAt = static_cast<int>(t - t0);
        }
        in.nowMs = end + 34;  // (let go a game tick ago, 30 Hz: its press would be no new one)
        const bool oneTick = UseTapRefused(in) == UseTapNo::kTapHeld;
        in.nowMs = t0 - 5000;  // (the clock behind the tap's end)
        const bool back = UseTapRefused(in) == UseTapNo::kTapHeld;
        in.tapUntilMs = 0, in.nowMs = 5;
        const bool first = UseTapRefused(in) == UseTapNo::kNone;
        const int gap = static_cast<int>(inputrules::kUseTapMs + inputrules::kUseTapGapMs);
        Report("11b", "one tap a click: another refused while one's held and 60 ms after (a game tick after its end too), then tapped; the clock going back; "
                      "the first tap",
               refusedFrom == 0 && tappedAt >= gap && tappedAt < gap + 14 && gap >= 260 && oneTick && back && first,
               "refused from %d ms, tapped again at %d ms (%d-%d, 260 at least); a tick after its end refused %d; back %d; first %d", refusedFrom, tappedAt, gap,
               gap + 13, oneTick, back, first);
    }
    // 11c: input.cpp's TapInteract by this rule, word for word (no test compiles input.cpp).
    {
        std::string input = ReadText("src\\input.cpp");
        input.erase(std::remove(input.begin(), input.end(), '\r'), input.end());
        const char* const lines[] = {
            "    in.front = GameHasFocus();\n    in.seated = mountseat::Seated();\n    in.haveKey = k.dik != 0;\n    for (const Mapping& m : g_buttons)\n"
            "        if (m.action == &g_use && m.down)\n            in.useDown = true;\n    in.nowMs = now;\n    in.tapUntilMs = g_useTapUntil;\n"
            "    const inputrules::UseTapNo no = inputrules::UseTapRefused(in);",
            "    g_useTapUntil = now + inputrules::kUseTapMs;\n    g_useTapByClick = true;",
        };
        int found = 0;
        for (const char* l : lines)
            found += input.find(l) != std::string::npos;
        Report("11c", "input.cpp's TapInteract by UseTapRefused, word for word", !input.empty() && found == static_cast<int>(std::size(lines)), "%d of %d lines%s", found,
               static_cast<int>(std::size(lines)), input.empty() ? " (src\\input.cpp not read: run from the project's folder)" : "");
    }
}

// ---- 12: the left stick into the game, a climb on it (GameMove) ----

// input.cpp's Sync as it was before 2026-11-25 (git 85d59d2): the stick turned by the head's angle, its dead zone and scale, the player's stick and W/A/S/D.
struct OldMove {
    float mx = 0.0f, my = 0.0f, gameX = 0.0f, gameY = 0.0f;
    bool playerStick = false;
    OldMove(float x, float y, float turn) {
        const float c = std::cos(turn), s = std::sin(turn);
        mx = x * c - y * s, my = x * s + y * c;
        const float length = std::sqrt(mx * mx + my * my);
        constexpr float kDeadZone = 0.15f;
        const float scale = length > kDeadZone ? (length - kDeadZone) / (1.0f - kDeadZone) / length : 0.0f;
        playerStick = length > kDeadZone;
        gameX = mx * scale, gameY = my * scale;
    }
};

void RowMove() {
    {
        // Play, bit for bit the code it replaced, over a grid of sticks and the head's turns.
        int differ = 0, cases = 0;
        for (int ix = -10; ix <= 10; ++ix)
            for (int iy = -10; iy <= 10; ++iy)
                for (int it = -36; it <= 36; ++it, ++cases) {
                    const float x = ix * 0.1f, y = iy * 0.1f, turn = it * 5.0f * kPi / 180.0f;
                    const OldMove o(x, y, turn);
                    const inputrules::MoveOut n = inputrules::GameMove(x, y, turn, false);
                    differ += o.mx != n.x || o.my != n.y || o.gameX != n.gameX || o.gameY != n.gameY || o.playerStick != n.player || n.stickBusy != n.player ||
                              n.followMay != !n.player;
                }
        Report("12a", "in play GameMove is the code it replaced, bit for bit: the stick turned by the head's angle, its dead zone and scale, the head's walk",
               differ == 0, "%d of %d cases differ", differ, cases);
    }
    {
        // A climb: the stick pushed forward with the head looking 90 degrees left, 90 right, back: forward, the climb's whole push; in play the same
        // push walks left, right and back (the head's way), and the old code there gave the climb's Throttle 0, 0 and -1.
        const float turns[3] = {kPi / 2, -kPi / 2, kPi};
        float climbY[3], playY[3], keysW[3];
        for (int i = 0; i < 3; ++i) {
            const inputrules::MoveOut c = inputrules::GameMove(0.0f, 1.0f, turns[i], true);
            const inputrules::MoveOut p = inputrules::GameMove(0.0f, 1.0f, turns[i], false);
            climbY[i] = c.gameY;
            playY[i] = p.gameY;
            keysW[i] = c.y > 0.5f ? 1.0f : 0.0f;  // (W, when the game isn't reading the pad: input.cpp's want[0])
        }
        Report("12b", "a climb: the stick forward with the head 90 degrees left, right and back goes in forward whole (the pad's stick, and W); in play the same "
                      "push walks where the head faces (forward 0, 0, -1: no climb, or down)",
               climbY[0] == 1.0f && climbY[1] == 1.0f && climbY[2] == 1.0f && keysW[0] == 1.0f && keysW[1] == 1.0f && keysW[2] == 1.0f &&
                   std::fabs(playY[0]) < 1e-6f && std::fabs(playY[1]) < 1e-6f && std::fabs(playY[2] + 1.0f) < 1e-6f,
               "climb %.2f %.2f %.2f, W %.0f %.0f %.0f; play %.2f %.2f %.2f", climbY[0], climbY[1], climbY[2], keysW[0], keysW[1], keysW[2], playY[0], playY[1],
               playY[2]);
    }
    {
        // A climb's stick idle: the head walks nothing (stickBusy, no follow); pushed half: half; back: down; inside the dead zone: nothing.
        const inputrules::MoveOut idle = inputrules::GameMove(0.0f, 0.0f, 1.0f, true), half = inputrules::GameMove(0.0f, 0.575f, 2.0f, true),
                                  back = inputrules::GameMove(0.0f, -1.0f, 0.4f, true), dead = inputrules::GameMove(0.05f, 0.1f, 0.0f, true);
        const inputrules::MoveOut playIdle = inputrules::GameMove(0.0f, 0.0f, 1.0f, false);
        Report("12c", "a climb's stick idle: the head walks nothing; pushed half: half; back: down; in the dead zone: nothing. In play, idle: the head may walk",
               idle.stickBusy && !idle.followMay && !idle.player && idle.gameY == 0.0f && std::fabs(half.gameY - 0.5f) < 1e-6f && back.gameY == -1.0f &&
                   dead.gameX == 0.0f && dead.gameY == 0.0f && !dead.player && !playIdle.stickBusy && playIdle.followMay,
               "idle busy %d follow %d; half %.3f; back %.2f; dead %.2f %.2f; play idle busy %d follow %d", idle.stickBusy, idle.followMay, half.gameY, back.gameY,
               dead.gameX, dead.gameY, playIdle.stickBusy, playIdle.followMay);
    }
    {
        // Not a number: the stick taken as left alone; the turn as none.
        const inputrules::MoveOut a = inputrules::GameMove(kNaN, 0.5f, 0.3f, false), b = inputrules::GameMove(0.0f, 1.0f, kNaN, false);
        Report("12d", "not a number: a stick so is left alone; a turn so is none", !a.player && a.gameX == 0.0f && a.gameY == 0.0f && b.gameY == 1.0f && b.gameX == 0.0f,
               "stick: player %d %.2f %.2f; turn: %.2f %.2f", a.player, a.gameX, a.gameY, b.gameX, b.gameY);
    }
}

// ---- 13: the prompts a hand doesn't use, each kind's answer (usepoint.h's NotHandAnswer, ClutchPrompt) ----

std::string ReadSource(const char* path);

void RowPrompts() {
    // The on-foot campaign's live prompts that aren't a press of E or R (the Venice-EBX dump, docs\research\missions): each kind answered from the
    // controllers, said by its key's own words.
    static const struct {
        const char* prompt;
        int action;
        float hold, radius;
        const char* words;     // what its answer must name
        bool anywhere = true;  // the hands' rule in use (usepoint.h's Frame::anywhere; false: pickups.txt "usereach 1")
    } kLive[] = {
        {"ID_H_INT_SP_BANK_TO_CLIMB (Operation Guillotine, the bridge)", usepoint::kActionJump, 0.0f, 3.0f, "right stick"},
        {"ID_H_INT_SP_BANK_CLIMB_OVER (the plaza's wall)", usepoint::kActionJump, 0.0f, 2.0f, "a short click of the right stick"},
        {"ID_H_INT_SP_BANK_JUMP_IN_WINDOW (the ladder's window)", usepoint::kActionJump, 0.0f, 2.0f, "Space"},
        {"ID_H_INT_SP_FINALE_JUMP_OUT_OF_WINDOW (The Great Destroyer)", usepoint::kActionJump, 0.0f, 2.0f, "jump"},
        {"ID_H_INT_SP_SNIPER_TO_CLIMB_WALL (Night Shift)", usepoint::kActionJump, 0.0f, 3.0f, "jump"},
        {"ID_H_INT_SP_EARTHQUAKE2_STAB (Uprising, the knife alone)", usepoint::kActionFire, 0.0f, 1.5f, "right trigger"},
        {"ID_H_INT_SP_SNIPER_STEALTH_KILL (Night Shift, the knife forced)", usepoint::kActionFire, 0.0f, 5.0f, "nothing in the hands"},
        {"ID_H_INT_SP_EARTHQUAKE2_TO_PRONE (Uprising's pipe)", usepoint::kActionProne, 0.0f, 2.0f, "held down (Z)"},
        {"ID_H_INT_SP_EARTHQUAKE_TO_PRONE (Swordbreaker's crawls)", usepoint::kActionProne, 0.0f, 100.0f, "prone already counts"},
        {"ID_H_INT_SP_EARTHQUAKE2_CROUCH (Uprising, held 1 s)", usepoint::kActionClutch, 1.0f, 2.0f, "Left Ctrl"},
        {"ID_H_INT_SP_FINALE_CROUCH (The Great Destroyer's roof)", usepoint::kActionClutch, 0.0f, 10.0f, "flicked down"},
        {"ID_H_INT_SP_FINALE_IRONSIGHT (Semper Fidelis, never enabled)", usepoint::kActionZoom, 0.0f, 10.0f, "nothing waits on it"},
        {"ID_H_INT_SP_EARTHQUAKE2_CROUCH on a console (ChangePose, held 1 s)", usepoint::kActionChangePose, 1.0f, 2.0f, "console"},
        {"a hold on the interact key", 35, 1.0f, 2.0f, "Y (E) held"},
        {"the jet's 300 m prompt on the interact key (the hands' reach 5 m)", 35, 0.0f, 300.0f, "over 5 m"},
        {"a 4 m prompt on the reload key with \"usereach 1\" (its reach 3 m)", 15, 0.0f, 4.0f, "over 3 m (\"usereach 1\")", false},
    };
    int named = 0;
    char bad[512] = "";
    for (const auto& p : kLive) {
        const char* a = usepoint::NotHandAnswer(p.action, p.hold, p.radius, p.anywhere);
        if (a && std::strstr(a, p.words))
            ++named;
        else if (!bad[0])
            std::snprintf(bad, sizeof(bad), "%s: \"%s\"", p.prompt, a ? a : "(none)");
    }
    const int total = static_cast<int>(sizeof(kLive) / sizeof(kLive[0]));
    Report("13a", "each kind of prompt a hand doesn't use answered from the controllers, its words naming it (the jump, the right trigger, the stick's prone and "
                  "crouch with Left Ctrl, zoom's tips, console prompts, holds and far prompts on E and R past the hands' reach, 5 m or 3 m by \"usereach 1\")",
           named == total && std::strstr(usepoint::NotHandAnswer(99, 0.0f, 1.0f), "no controller") && usepoint::kMostRadius == 5.0f &&
               usepoint::kReachMostRadius == 3.0f,
           "%d of %d%s%s; the reaches %.0f and %.0f m (the words' 5 and 3)", named, total, bad[0] ? "; " : "", bad, usepoint::kMostRadius, usepoint::kReachMostRadius);
    // The crouch-and-hold's prompt as stance.h's Frame::clutch takes it: on, not used up, not a flag, on Clutch alone.
    const bool on = usepoint::ClutchPrompt(usepoint::kActionClutch, 0, true, 1, 0), unlimited = usepoint::ClutchPrompt(usepoint::kActionClutch, 0, true, 0, 5);
    const bool used = usepoint::ClutchPrompt(usepoint::kActionClutch, 0, true, 1, 1), off = usepoint::ClutchPrompt(usepoint::kActionClutch, 0, false, 1, 0);
    const bool flag = usepoint::ClutchPrompt(usepoint::kActionClutch, usepoint::kFlagKind, true, 1, 0);
    const bool others = usepoint::ClutchPrompt(usepoint::kActionChangePose, 0, true, 1, 0) || usepoint::ClutchPrompt(usepoint::kActionProne, 0, true, 1, 0) ||
                        usepoint::ClutchPrompt(usepoint::kActionInteract, 0, true, 1, 0);
    Report("13b", "a prompt on the crouch-and-hold up: on and not used up (or unlimited); used up, off, a flag, another key: not",
           on && unlimited && !used && !off && !flag && !others, "on %d, unlimited %d; used %d, off %d, flag %d, others %d", on, unlimited, used, off, flag, others);
    // The game's own numbers (its type info in build\bf3_mem.exe): the ones the mod's readers already go by agree.
    Report("13c", "the game's numbers for the keys a prompt names agree with the readers' (Throttle 0, Fire 7, Zoom 11, Jump 12, ChangePose 13, Prone 14, "
                  "Reload 15, Interact 35, Clutch 42)",
           usepoint::kActionThrottle == 0 && usepoint::kActionFire == 7 && usepoint::kActionZoom == 11 && usepoint::kActionJump == 12 &&
               usepoint::kActionChangePose == 13 && usepoint::kActionProne == 14 && usepoint::kActionReload == 15 && usepoint::kActionInteract == 35 &&
               usepoint::kActionClutch == 42,
           "%d %d %d %d %d %d %d %d %d", usepoint::kActionThrottle, usepoint::kActionFire, usepoint::kActionZoom, usepoint::kActionJump,
           usepoint::kActionChangePose, usepoint::kActionProne, usepoint::kActionReload, usepoint::kActionInteract, usepoint::kActionClutch);
    // 13d (the check of d4ec848, finding D): hands.cpp's line for a prompt that isn't a hand's holds the longest answer whole: its buffer (notHand)
    // against its words before the answer (the reach's number in them) and the longest of NotHandAnswer's answers, every action, both rules, a hold or
    // none, near or far. The Clutch's, 176 characters, was cut short at 256 ("...lets i"). Read from the project's folder.
    {
        size_t longest = 0;
        for (int action = 0; action < 64; ++action)
            for (bool anywhere : {true, false})
                for (float hold : {0.0f, 1.0f})
                    for (float radius : {1.0f, 300.0f})
                        longest = std::max(longest, std::strlen(usepoint::NotHandAnswer(action, hold, radius, anywhere)));
        const std::string hands = ReadSource("src\\hands.cpp");
        const char* kBuffer = "        char notHand[";
        const char* kFormat = "snprintf(notHand, sizeof(notHand), \"";
        const size_t at = hands.find(kBuffer), format = at == std::string::npos ? at : hands.find(kFormat, at);
        const int size = at == std::string::npos ? 0 : std::atoi(hands.c_str() + at + std::strlen(kBuffer));
        std::string words;
        if (format != std::string::npos) {
            const size_t from = format + std::strlen(kFormat), to = hands.find("%s\"", from);
            words = to == std::string::npos ? std::string() : hands.substr(from, to - from);
            if (const size_t number = words.find("%.0f"); number != std::string::npos)
                words.replace(number, 4, "5");
        }
        Report("13d", "hands.cpp's line for a prompt not a hand's holds the longest answer whole (the Clutch's was cut short at 256)",
               size > 0 && !words.empty() && words.size() + longest + 1 <= static_cast<size_t>(size),
               "%s; the buffer %d, its words before the answer %d and the longest answer %d: %d with the end",
               hands.empty() ? "src\\hands.cpp not read (run from the project's folder)" : "src\\hands.cpp read", size, static_cast<int>(words.size()),
               static_cast<int>(longest), static_cast<int>(words.size() + longest + 1));
    }
}

// A source file as text with its line ends' CRs taken out (empty: not there; run from the project's folder): the rows below match its lines by LF.
std::string ReadSource(const char* path) {
    std::string s;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return s;
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        s.append(buffer, n);
    std::fclose(f);
    s.erase(std::remove(s.begin(), s.end(), '\r'), s.end());
    return s;
}
int Occurrences(const std::string& text, const char* what) {
    int n = 0;
    for (size_t at = text.find(what); at != std::string::npos; at = text.find(what, at + 1))
        ++n;
    return n;
}

// ---- 14: the VR session lost for good by its calls' results (inputrules.h's XrLost, NoteResult), where xr_runtime.cpp and input.cpp take them ----

void RowSessionLoss() {
    // 14a: XR_ERROR_SESSION_LOST (-17) and XR_ERROR_INSTANCE_LOST (-13) are the session lost for good; every other result one able to come back:
    // success, a timeout, the loss pending (its event's), the headset off (XR_SESSION_NOT_FOCUSED), a frame discarded, a validation's or a runtime's
    // failure, a handle not valid, the session running or not running.
    {
        const int lost[] = {-17, -13};
        const int back[] = {0, 1, 3, 4, 7, 8, 9, -1, -2, -12, -14, -16};
        int right = 0, total = 0;
        char wrong[160] = "";
        for (int r : lost) {
            ++total;
            if (inputrules::XrLost(r))
                ++right;
            else
                std::snprintf(wrong + std::strlen(wrong), sizeof(wrong) - std::strlen(wrong), " %d not lost", r);
        }
        for (int r : back) {
            ++total;
            if (!inputrules::XrLost(r))
                ++right;
            else
                std::snprintf(wrong + std::strlen(wrong), sizeof(wrong) - std::strlen(wrong), " %d lost", r);
        }
        Report("14a", "XR_ERROR_SESSION_LOST and XR_ERROR_INSTANCE_LOST: the session lost for good; success, a timeout, the loss pending, the headset off "
                      "(XR_SESSION_NOT_FOCUSED), a frame discarded, a runtime's failure, a handle not valid, the session not running: able to come back",
               right == total && inputrules::kXrSessionLost == -17 && inputrules::kXrInstanceLost == -13, "%d of %d right%s", right, total, wrong);
    }
    // 14b: once a result says so, lost for good: the headset off and success after it leave it lost; the results of a session able to come back before
    // it, not lost; either loss alone.
    {
        inputrules::SessionLoss a;
        const bool before = inputrules::NoteResult(a, 8) || inputrules::NoteResult(a, 0) || inputrules::NoteResult(a, -2) || inputrules::NoteResult(a, 1);
        const bool at = inputrules::NoteResult(a, -17);
        const bool after = inputrules::NoteResult(a, 8) && inputrules::NoteResult(a, 0) && a.lost;
        inputrules::SessionLoss b;
        const bool instance = inputrules::NoteResult(b, -13) && inputrules::NoteResult(b, 0);
        Report("14b", "lost for good once a result says so (the headset off and success after it leave it lost); not before; the instance's loss the same",
               !before && at && after && instance, "before %d (wanted 0), at the loss %d, after it %d, the instance's %d", before, at, after, instance);
    }
    // 14c: where they're taken in (word for word: no test compiles them): xr_runtime.cpp's RenderFrame keeps xrWaitFrame's and xrBeginFrame's results
    // (the begin only after a wait that went, as before), notes a failed one, and every let-go there is told SessionLost() (the loss event or a
    // result), never g_failed alone; openxr.h's numbers checked against inputrules.h's; input.cpp's Sync keeps xrSyncActions' result and notes it,
    // its frames out of focus and LetGo keep the stick's crouch-and-hold only while no result said lost (they passed false, and LetGo g_failed alone).
    {
        const std::string xr = ReadSource("src\\xr_runtime.cpp"), input = ReadSource("src\\input.cpp");
        if (xr.empty() || input.empty()) {
            Report("14c", "xr_runtime.cpp's and input.cpp's lines (run from the project's folder)", false, "src\\xr_runtime.cpp or src\\input.cpp not read");
        } else {
            const bool render = xr.find("    XrResult result = xrWaitFrame(g_session, &waitInfo, &frame);\n"
                                        "    const char* call = \"xrWaitFrame\";\n"
                                        "    bool begun = Check(result, call);\n"
                                        "    if (begun) {\n"
                                        "        call = \"xrBeginFrame\";\n"
                                        "        result = xrBeginFrame(g_session, &beginInfo);\n"
                                        "        begun = Check(result, call);\n"
                                        "    }\n") != std::string::npos &&
                                xr.find("        if (!g_lostByResult.lost && inputrules::NoteResult(g_lostByResult, static_cast<int>(result)))\n") !=
                                    std::string::npos;
            const int toldLost = Occurrences(xr, "input::LetGo(SessionLost());"), toldFailed = Occurrences(xr, "input::LetGo(g_failed");
            const bool lostIs = xr.find("bool SessionLost() {\n    return g_failed || g_lostByResult.lost;\n}\n") != std::string::npos;
            const bool numbers = xr.find("static_assert(inputrules::kXrInstanceLost == XR_ERROR_INSTANCE_LOST && inputrules::kXrSessionLost == "
                                         "XR_ERROR_SESSION_LOST,") != std::string::npos;
            const bool sync = input.find("    if (const XrResult synced = xrSyncActions(session, &sync); synced != XR_SUCCESS) {") != std::string::npos &&
                              input.find("        inputrules::NoteResult(g_xrLoss, static_cast<int>(synced));\n") != std::string::npos;
            const bool away = input.find("stance::KeepClutch(g_stanceState, GameHasFocus(), g_xrLoss.lost)") != std::string::npos &&
                              input.find("    ReleaseAll(stance::KeepClutch(g_stanceState, GameHasFocus(), lost || g_xrLoss.lost));\n") != std::string::npos &&
                              Occurrences(input, "stance::KeepClutch(g_stanceState, GameHasFocus(), false)") == 0;
            Report("14c", "xr_runtime.cpp keeps xrWaitFrame's and xrBeginFrame's results and tells every let-go SessionLost() (never g_failed alone), "
                          "openxr.h's numbers checked; input.cpp keeps xrSyncActions' and keeps the crouch-and-hold only while none said lost",
                   render && toldLost == 3 && toldFailed == 0 && lostIs && numbers && sync && away,
                   "RenderFrame's results kept and noted %d; let-gos told SessionLost() %d (wanted 3), g_failed alone %d (wanted 0); SessionLost() the event "
                   "or a result %d; the numbers checked %d; xrSyncActions' kept and noted %d; the crouch-and-hold kept only while not lost %d",
                   render, toldLost, toldFailed, lostIs, numbers, sync, away);
        }
    }
    // 14d (the check of d4ec848, finding A): the session stopped (a runtime that stops it as the headset comes off: neither RenderFrame nor Sync runs,
    // every frame's let-go is OnPresent's), then the VR runtime dead with no event: xrPollEvent, the one call left, returns XR_ERROR_INSTANCE_LOST every
    // frame. Its result was thrown away (the loop's condition alone), SessionLost() stayed false, and the crouch-and-hold kept Left Ctrl down with bf3 in
    // front. The stopped session's frames as OnPresent runs them (xrPollEvent's result noted, then LetGo(SessionLost()): stance::KeepClutch with bf3 in
    // front): its usual end, XR_EVENT_UNAVAILABLE, keeps it (the headset off, the session able to come back); the instance lost lets it go at once, and
    // for good; the result thrown away (before) kept it all along. Its lines (word for word): PollEvents keeps the loop's last result and notes it after
    // the loop, said once; OnPresent polls before the stopped session's let-go, so that frame's is told.
    {
        constexpr int kXrEventUnavailable = 4;
        stance::State held;
        held.clutch = true;  // (the stick's crouch-and-hold down: Uprising's CROUCH, the headset off)
        inputrules::SessionLoss noted, thrown;
        int keptAlive = 0, keptDeadNoted = 0, keptDeadThrown = 0;
        for (int frame = 0; frame < 400; ++frame) {
            const int polled = frame < 200 ? kXrEventUnavailable : inputrules::kXrInstanceLost;  // (the runtime gone at frame 200, no event)
            inputrules::NoteResult(noted, polled);
            const bool keptNoted = stance::KeepClutch(held, true, noted.lost), keptThrown = stance::KeepClutch(held, true, thrown.lost);
            if (frame < 200)
                keptAlive += keptNoted && keptThrown;
            else
                keptDeadNoted += keptNoted, keptDeadThrown += keptThrown;
        }
        const bool rule = keptAlive == 200 && keptDeadNoted == 0 && keptDeadThrown == 200 && !inputrules::XrLost(kXrEventUnavailable);
        const std::string xr = ReadSource("src\\xr_runtime.cpp");
        bool keeps = false, after = false, once = false, present = false;
        if (!xr.empty()) {
            const size_t poll = xr.find("void PollEvents() {\n");
            const size_t pollEnd = poll == std::string::npos ? std::string::npos : xr.find("\n}\n", poll);
            const std::string body = poll == std::string::npos || pollEnd == std::string::npos ? std::string() : xr.substr(poll, pollEnd - poll);
            keeps = body.find("    XrResult polled = XR_SUCCESS;\n    while ((polled = xrPollEvent(g_instance, &event)) == XR_SUCCESS) {\n") != std::string::npos;
            const size_t loopEnd = body.find("\n    }\n");
            const size_t note = body.find("    if (!g_lostByResult.lost && inputrules::NoteResult(g_lostByResult, static_cast<int>(polled)))\n");
            after = loopEnd != std::string::npos && note != std::string::npos && loopEnd < note;
            once = body.find("Log(\"OpenXR: xrPollEvent says the instance is lost for good, with no loss event", note == std::string::npos ? 0 : note) !=
                   std::string::npos;
            present = xr.find("    PollEvents();\n    if (g_running)\n        RenderFrame(swap);\n    else\n        input::LetGo(SessionLost());\n") !=
                      std::string::npos;
        }
        Report("14d", "the session stopped, then the VR runtime dead with no event: xrPollEvent's XR_ERROR_INSTANCE_LOST lets the crouch-and-hold go at once "
                      "(thrown away, it kept Left Ctrl down); XR_EVENT_UNAVAILABLE keeps it; PollEvents notes the loop's last result, OnPresent before the let-go",
               rule && keeps && after && once && present,
               "%s; kept with the runtime alive %d of 200 (wanted 200), dead: noted %d (wanted 0), thrown away %d (before: 200); PollEvents keeps the result "
               "%d, notes it after the loop %d, says so once %d; OnPresent polls before the stopped session's let-go %d",
               xr.empty() ? "src\\xr_runtime.cpp not read (run from the project's folder)" : "src\\xr_runtime.cpp read", keptAlive, keptDeadNoted,
               keptDeadThrown, keeps, after, once, present);
    }
}

// ---- 15: every key the mod has down, let go as bf3 ends or crashes (heldkeys.h), where input.cpp, dllmain.cpp and the injector do it ----

// The keys a record has down, as their key codes ("1D 9D": Left Ctrl, the right Ctrl).
std::string KeysOf(const heldkeys::Down& d) {
    std::string s;
    heldkeys::ForEachDown(d, [&](uint8_t dik) {
        char one[8];
        std::snprintf(one, sizeof(one), "%s%02X", s.empty() ? "" : " ", dik);
        s += one;
    });
    return s;
}

void RowHeldKeys() {
    // 15a: the record (Note), by the key that went: a press that went is down, one Windows refused isn't; a release that went lets it go, one refused
    // leaves it down (let go again at the end); two of the mod's keys on one key share Windows' one state (one release lets it go); an extended key
    // (the right Ctrl, 0x9D) its own, apart from Left Ctrl (0x1D); no key (0) and a code past 255 change nothing.
    {
        heldkeys::Down d;
        heldkeys::Note(d, 0x11, true, true);    // W
        heldkeys::Note(d, 0x13, true, false);   // R: a press refused
        heldkeys::Note(d, 0x1D, true, true);    // Left Ctrl
        heldkeys::Note(d, 0x1D, false, false);  // ... a release refused: still down
        heldkeys::Note(d, 0x2C, true, true);    // Z: the stick's prone
        heldkeys::Note(d, 0x2C, true, true);    // ... a quick-time Z on top
        heldkeys::Note(d, 0x2C, false, true);   // ... one release: up
        heldkeys::Note(d, 0x9D, true, true);    // the right Ctrl (a player's crouch-and-hold)
        heldkeys::Note(d, 0x21, true, true);    // F
        heldkeys::Note(d, 0x21, false, true);
        heldkeys::Note(d, 0, true, true);
        heldkeys::Note(d, 300, true, true);
        const std::string keys = KeysOf(d);
        Report("15a", "the record by the key that went: a press that went down, one refused not; a release that went up, one refused still down; two of "
                      "the mod's keys on one key one state; the right Ctrl apart from the left; no key and a code past 255 nothing",
               keys == "11 1D 9D", "down: %s (wanted 11 1D 9D: W, Left Ctrl's refused release, the right Ctrl)", keys.c_str());
    }
    // 15b: a crash in Uprising's patrol area with a player's own keys (crouch-and-hold moved to C, prone to the right Ctrl), the record as SendKey leaves
    // it: C for the stick's crouch-and-hold, W walking, R held for the game's reload, the pick's 1, a quick-time F, Left Shift's sprint and the stick's
    // prone on the right Ctrl, each sent down; what LetGoAtExit lets go of: all seven, each once, nothing else, the right Ctrl as an extended key
    // (keybind.h's ScanOf 0x1D with the extended flag). The old LetGoAtExit let go of the crouch mapping's Left Ctrl (by its default key, not the
    // player's C) and the stick's X or Z alone, at a clean exit only: W, R, 1, F, Left Shift, C and the right Ctrl left down on the desktop.
    {
        heldkeys::Down d;
        for (uint8_t dik : {uint8_t{0x2E}, uint8_t{0x11}, uint8_t{0x13}, uint8_t{0x02}, uint8_t{0x21}, uint8_t{0x2A}, uint8_t{0x9D}})
            heldkeys::Note(d, dik, true, true);
        heldkeys::Note(d, 0x1E, true, true);
        heldkeys::Note(d, 0x1E, false, true);  // (A held and let go before: not down)
        int calls = 0, extended = 0;
        heldkeys::ForEachDown(d, [&](uint8_t dik) {
            ++calls;
            extended += keybind::Extended(dik) && keybind::ScanOf(dik) == 0x1D;
        });
        const std::string keys = KeysOf(d);
        Report("15b", "a crash with a player's keys down (C, W, R, the pick's 1, a quick-time F, Left Shift, the right Ctrl): all seven let go, each once, "
                      "the right Ctrl extended (the old LetGoAtExit's: the default Left Ctrl and X alone)",
               keys == "02 11 13 21 2A 2E 9D" && calls == 7 && extended == 1,
               "let go: %s (wanted 02 11 13 21 2A 2E 9D), %d calls (wanted 7), the right Ctrl extended %d (wanted 1)", keys.c_str(), calls, extended);
    }
    // 15c: a kill's let-go (nothing of the mod's runs then) is the injector's, and the injector stays the cleared file (as it is since 86d14c3, the one
    // reported to Microsoft: tools\package.ps1 refuses a changed one), word for word: its ten keys (W, A, S, D, Space, Left Ctrl, R, E, Left Shift, G)
    // and the mouse's two buttons let go once after bf3's end, Left Ctrl again for a minute. Nothing of the mod's record is shared with it: no page made
    // in it, none opened by input.cpp nor named in heldkeys.h, so the mod waits on nothing the cleared injector can't give. The check of d4ec848's
    // finding C had changed the injector (a page of the mod's keys, every default key let go): taken out, never the mod's to change without the owner.
    {
        const std::string injector = ReadSource("injector\\main.cpp"), input = ReadSource("src\\input.cpp"), held = ReadSource("src\\heldkeys.h");
        const bool read = !injector.empty() && !input.empty() && !held.empty();
        const bool cleared =
            read &&
            injector.find("    for (WORD scan : {WORD{0x11}, WORD{0x1E}, WORD{0x1F}, WORD{0x20}, WORD{0x39}, kCtrl, WORD{0x13}, WORD{0x12}, WORD{0x2A}, WORD{0x22}})\n"
                          "        KeyUp(scan);\n") != std::string::npos &&
            injector.find("    for (int i = 0; i < 240 && (GetAsyncKeyState(VK_LCONTROL) & 0x8000); ++i) {\n        Sleep(250);\n        KeyUp(kCtrl);\n") !=
                std::string::npos &&
            injector.find("    WaitForSingleObject(process, INFINITE);\n    CloseHandle(process);\n    LetGo();\n") != std::string::npos;
        const bool apart = read && injector.find("heldkeys") == std::string::npos && injector.find("keybind") == std::string::npos &&
                           injector.find("FileMapping") == std::string::npos && input.find("FileMapping") == std::string::npos &&
                           input.find("bf3vr.keys") == std::string::npos && held.find("FileMapping") == std::string::npos &&
                           held.find("bf3vr.keys") == std::string::npos;
        Report("15c", "a kill's let-go the cleared injector's as it is (its ten keys and the mouse's two buttons once, Left Ctrl again for a minute); nothing "
                      "of the mod's record shared with it (no page made, opened or named)",
               cleared && apart, "the injector's let-go %s; the mod's record %s",
               !read ? "not read (run from the project's folder)" : cleared ? "the cleared file's" : "NOT the cleared file's", apart ? "its own" : "SHARED or not read");
    }
    // 15d: where it's done (word for word): input.cpp's SendKey notes every send in the record by the key that went (NoteKey: the record alone), and
    // the only keyboard sends are SendKey's, the owed releases' (KeepKeysUp) and LetGoAtExit's; LetGoAtExit shuts the
    // presses first (nothing of the mod's goes down after it: a crash's other threads ran on and a key pressed again stayed down), then lets go of every
    // key in the record, each by its scan code and extended flag, and each mouse button down or whose release was refused (not the crouch mapping's and
    // the stick's alone); SendKey and SendMouseButton press nothing once shut, KeysBack opens them; dllmain.cpp's crash filter calls it after the crash
    // guards' skips (they play on) and before it hands any crash on, by HandOn alone, which gives the keys back only for a crash the game's own filter
    // plays on from (it let go at a clean exit alone before 76a4ba2's recheck); DLL_PROCESS_DETACH as before.
    {
        const std::string input = ReadSource("src\\input.cpp"), dll = ReadSource("src\\dllmain.cpp");
        if (input.empty() || dll.empty()) {
            Report("15d", "input.cpp's and dllmain.cpp's lines (run from the project's folder)", false, "a source not read");
        } else {
            const auto body = [](const std::string& text, const char* head) {  // (a function from its head to its closing line's end of line)
                const size_t at = text.find(head);
                const size_t end = at == std::string::npos ? at : text.find("\n}\n", at);
                return at == std::string::npos || end == std::string::npos ? std::string() : text.substr(at, end + 1 - at);
            };
            const std::string sendKey = body(input, "void SendKey(WORD scan, bool down) {"), noteKey = body(input, "void NoteKey(uint8_t dik, bool down, bool went) {"),
                              keepKeys = body(input, "void KeepKeysUp() {"), atExit = body(input, "void LetGoAtExit() {"),
                              mouse = body(input, "void SendMouseButton(bool left, bool down) {"), back = body(input, "void KeysBack() {");
            const bool noted = sendKey.find("    NoteKey(key.dik, down, SendInput(1, &in, sizeof(in)) == 1);\n") != std::string::npos &&
                               noteKey.find("    heldkeys::Note(g_keysDown, dik, down, went, now);\n") != std::string::npos;
            const int keyboard = Occurrences(input, "in.type = INPUT_KEYBOARD;");
            const bool eachOne = Occurrences(sendKey, "in.type = INPUT_KEYBOARD;") == 1 && Occurrences(keepKeys, "in.type = INPUT_KEYBOARD;") == 1 &&
                                 Occurrences(atExit, "in.type = INPUT_KEYBOARD;") == 1;
            const size_t shutAt = atExit.find("    g_keysClosed.store(true, std::memory_order_relaxed);\n"),
                         keysAt = atExit.find("    heldkeys::ForEachDown(g_keysDown, [](uint8_t dik) {\n");
            const bool letsGo = shutAt != std::string::npos && keysAt != std::string::npos && shutAt < keysAt &&
                                atExit.find("        in.ki.wScan = keybind::ScanOf(dik);\n") != std::string::npos &&
                                atExit.find("        in.ki.dwFlags = KEYEVENTF_SCANCODE | (keybind::Extended(dik) ? KEYEVENTF_EXTENDEDKEY : 0) | KEYEVENTF_KEYUP;\n") !=
                                    std::string::npos &&
                                atExit.find("        if (!g_mouseDown[b] && !g_upRefused[b])\n            continue;\n") != std::string::npos &&
                                atExit.find("        in.mi.dwFlags = b == 0 ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_RIGHTUP;\n") != std::string::npos &&
                                atExit.find("m.action == &g_crouch") == std::string::npos;
            const char* kShut = "    if (down && g_keysClosed.load(std::memory_order_relaxed))\n        return;";
            const bool shut = sendKey.find(std::string("void SendKey(WORD scan, bool down) {\n") + kShut) == 0 && mouse.find(kShut) != std::string::npos &&
                              mouse.find(kShut) < mouse.find("INPUT in{};") && back.find("    g_keysClosed.store(false, std::memory_order_relaxed);\n") != std::string::npos;
            const std::string crashFn = body(dll, "LONG WINAPI OnCrash(EXCEPTION_POINTERS* info) {\n"), handOnFn = body(dll, "LONG HandOn(EXCEPTION_POINTERS* info) {\n");
            const size_t skips =
                crashFn.find("    if (SkipTornWalk(info) || SkipFreedNode(info) || SkipEmitterTransform(info))\n        return EXCEPTION_CONTINUE_EXECUTION;\n");
            const size_t call = crashFn.find("    input::LetGoAtExit();\n");
            const size_t firstHandOn = crashFn.find("return HandOn(info);");
            const bool crash = skips != std::string::npos && call != std::string::npos && firstHandOn != std::string::npos && skips < call && call < firstHandOn &&
                               Occurrences(crashFn, "return HandOn(info);") == 2 && crashFn.find("g_previousFilter(info)") == std::string::npos &&
                               handOnFn.find("    const LONG verdict = g_previousFilter ? g_previousFilter(info) : EXCEPTION_CONTINUE_SEARCH;\n"
                                             "    if (verdict == EXCEPTION_CONTINUE_EXECUTION)\n        input::KeysBack();\n    return verdict;\n") != std::string::npos &&
                               dll.find("LONG HandOn(EXCEPTION_POINTERS* info) {\n") < dll.find("LONG WINAPI OnCrash(EXCEPTION_POINTERS* info) {\n");
            const bool detach = dll.find("    if (reason == DLL_PROCESS_DETACH)\n        input::LetGoAtExit();\n") != std::string::npos;
            Report("15d", "input.cpp's SendKey notes every send by the key that went (the keyboard's sends SendKey's, the owed releases' and LetGoAtExit's); LetGoAtExit shuts the presses, then lets go of the record's keys, each extended as it went, and the mouse "
                          "buttons down or refused; the crash filter calls it after the guards' skips and before any hand-on, the keys back only if the game plays on",
                   noted && keyboard == 3 && eachOne && letsGo && shut && crash && detach,
                   "SendKey notes %d; keyboard sends %d (wanted 3), one each %d; LetGoAtExit shut first, then from the record %d; presses shut %d; OnCrash: after "
                   "the skips and before every hand-on, by HandOn %d; DLL_PROCESS_DETACH %d",
                   noted, keyboard, eachOne, letsGo, shut, crash, detach);
        }
    }
    // 15e (the check of d4ec848, finding B): a release Windows refuses, sent again alone (heldkeys::SendOwed, input.cpp's KeepKeysUp). Left Ctrl held by
    // the stick's crouch-and-hold with the headset off; at 1 s Shift and Esc (Ctrl, Shift and Esc then) open Task Manager, elevated, in front 3.5 s:
    // bf3 out of the front, everything let go, Ctrl's release refused; then the desktop. Frames 14 ms apart to 10 s. Before (d4ec848's record, no
    // owed release): Ctrl still down at 10 s, in every window, the soldier stuck crouched back in the game; now up within a second of Task Manager
    // leaving the front, tried once a second meanwhile.
    {
        struct Windows {  // keys' state in Windows; an elevated window in front (every send refused) until refuseUntil
            bool down[256] = {};
            unsigned long long now = 0, refuseUntil = 0;
            bool Send(uint8_t dik, bool press) {
                if (now < refuseUntil)
                    return false;
                down[dik] = press;
                return true;
            }
        };
        const auto never = [](uint8_t) { return false; };
        const auto scenario = [&never](bool retry, int& tries, unsigned long long& upAt) {
            heldkeys::Down d;
            Windows w;
            heldkeys::Note(d, 0x1D, true, w.Send(0x1D, true), w.now);
            tries = 0;
            upAt = 0;
            bool letGo = false;
            for (w.now = 14; w.now <= 10000; w.now += 14) {
                if (!letGo && w.now >= 1000) {  // (bf3 out of the front: ReleaseAll's release of the crouch mapping's Left Ctrl)
                    letGo = true;
                    w.refuseUntil = w.now + 3500;
                    heldkeys::Note(d, 0x1D, false, w.Send(0x1D, false), w.now);
                }
                if (retry)
                    tries += heldkeys::SendOwed(d, w.now, never, [&w](uint8_t dik) { return w.Send(dik, false); });
                if (!upAt && !w.down[0x1D])
                    upAt = w.now;
            }
            return d;
        };
        int tries = 0, triesBefore = 0;
        unsigned long long upAt = 0, upBefore = 0;
        const heldkeys::Down after = scenario(true, tries, upAt);
        scenario(false, triesBefore, upBefore);
        const bool sent = upAt >= 4508 && upAt <= 4508 + heldkeys::kAgainMs && tries == 4 && !after.key[0x1D] && !after.owed[0x1D] && upBefore == 0;
        // The mod holding the key again (a press of its own after the refusal, refused too): nothing sent while it does; its own release that goes ends
        // it. A press of its own that goes: the key its again, nothing owed. A refused release of a key not down: nothing owed. The clock gone back: sent
        // at once. Two keys, each on its own second.
        heldkeys::Down h;
        heldkeys::Note(h, 0x2A, true, true, 0);
        heldkeys::Note(h, 0x2A, false, false, 100);  // (Left Shift's release refused)
        int heldSends = 0;
        bool holding = true;
        for (unsigned long long now = 114; now < 5000; now += 14) {
            if (holding && now >= 3000) {
                holding = false;
                heldkeys::Note(h, 0x2A, false, true, now);  // (its own release, taken)
            }
            heldSends += heldkeys::SendOwed(h, now, [&holding](uint8_t) { return holding; }, [](uint8_t) { return true; });
        }
        const bool whileHeld = heldSends == 0 && !h.key[0x2A] && !h.owed[0x2A];
        heldkeys::Down p;
        heldkeys::Note(p, 0x11, true, true, 0);
        heldkeys::Note(p, 0x11, false, false, 10);
        heldkeys::Note(p, 0x11, true, true, 500);    // (W pressed again, taken)
        heldkeys::Note(p, 0x12, false, false, 600);  // (E's release refused, E never down)
        const int pressSends = heldkeys::SendOwed(p, 5000, never, [](uint8_t) { return true; });
        const bool pressed = pressSends == 0 && p.key[0x11] && !p.owed[0x11] && !p.owed[0x12] && !p.key[0x12];
        heldkeys::Down c;
        heldkeys::Note(c, 0x1D, true, true, 0);
        heldkeys::Note(c, 0x1D, false, false, 50000);
        const int back = heldkeys::SendOwed(c, 40000, never, [](uint8_t) { return true; });  // (the clock behind the refusal)
        heldkeys::Down two;
        heldkeys::Note(two, 0x1D, true, true, 0);
        heldkeys::Note(two, 0x2C, true, true, 0);
        heldkeys::Note(two, 0x1D, false, false, 1000);
        int at2000 = 0, at2600 = 0, elsewhere = 0;
        for (unsigned long long now = 1001; now <= 2700; ++now) {
            if (now == 1600)
                heldkeys::Note(two, 0x2C, false, false, now);  // (Z's release refused 0.6 s after Left Ctrl's)
            const int n = heldkeys::SendOwed(two, now, never, [](uint8_t) { return false; });
            if (now == 2000)
                at2000 = n;
            else if (now == 2600)
                at2600 = n;
            else
                elsewhere += n;
        }
        const std::string input = ReadSource("src\\input.cpp");
        bool wired = false;
        if (!input.empty()) {
            const size_t keep = input.find("void KeepKeysUp() {");
            const size_t keepEnd = keep == std::string::npos ? keep : input.find("\n}\n", keep);
            const std::string fn = keep == std::string::npos || keepEnd == std::string::npos ? std::string() : input.substr(keep, keepEnd - keep);
            wired = fn.find("    if (!heldkeys::SendOwed(g_keysDown, now, ModHoldsKey, send))\n") != std::string::npos &&
                    fn.find("        in.ki.dwFlags = KEYEVENTF_SCANCODE | (keybind::Extended(dik) ? KEYEVENTF_EXTENDEDKEY : 0) | KEYEVENTF_KEYUP;\n") !=
                        std::string::npos &&
                    input.find("    KeepButtonsUp();  // (a release the game never saw: a lone one at a new soldier and as bf3 comes back to the front)\n"
                               "    KeepKeysUp();") != std::string::npos &&
                    input.find("    KeepButtonsUp();    // (as Sync would: its lone releases go on while it doesn't run)\n    KeepKeysUp();\n}\n") !=
                        std::string::npos &&
                    input.find("bool ModHoldsKey(uint8_t dik) {\n    for (const SentAs& s : g_sentAs)\n        if (s.down && s.as.dik == dik)\n") != std::string::npos;
        }
        Report("15e", "a key's release Windows refused, sent again alone: Left Ctrl up within a second of Task Manager leaving the front (before: down at 10 s); "
                      "none while the mod holds it again, nor after a press that went; the clock gone back; two keys each on its own second; Sync's and LetGo's",
               sent && whileHeld && pressed && back == 1 && at2000 == 1 && at2600 == 1 && elsewhere == 0 && wired,
               "Left Ctrl up at %.3f s (wanted 4.508-5.508), %d tries (wanted 4), owed after %d; before: up at %.3f s (0: never, 10 s on); held again: %d sent "
               "(wanted 0); a press that went: %d sent, owed %d; the clock back: %d sent (wanted 1); two keys: at 2.0 s %d, at 2.6 s %d, elsewhere %d (wanted "
               "1 1 0); input.cpp's KeepKeysUp in Sync's first steps and LetGo's %s",
               static_cast<double>(upAt) / 1000.0, tries, after.owed[0x1D], static_cast<double>(upBefore) / 1000.0, heldSends, pressSends, p.owed[0x11], back,
               at2000, at2600, elsewhere, input.empty() ? "not read (run from the project's folder)" : wired ? "as the rule" : "NOT as the rule");
    }
}

// ---- 16: weapon.txt filmtrigger's guard ----
void RowFilmLook() {
    auto rad = [](float degrees) { return degrees * kPi / 180.0f; };
    // The proof check's numbers (2026-11-25): the look the mod wrote was the stand-in's head pitch plus 33.6 degrees at every head from -25 to +16.
    constexpr float kGunAbove = 33.6f;
    const float heads[5] = {-45.0f, -70.0f, -80.0f, 16.0f, -90.0f};
    const char* now[5];
    bool oldLet[5];
    for (int i = 0; i < 5; ++i) {
        const float look = std::fmax(heads[i] + kGunAbove, -89.0f);
        now[i] = inputrules::FilmPullHeldOff(true, true, rad(look));
        oldLet[i] = rad(heads[i]) <= -45.0f * kPi / 180.0f;  // (the old guard: the head 45 degrees down or more)
    }
    const char* at45 = inputrules::FilmPullHeldOff(true, true, inputrules::kFilmLookMost);
    const char* just = inputrules::FilmPullHeldOff(true, true, rad(-44.9f));
    const char* deep = inputrules::FilmPullHeldOff(true, true, rad(-70.0f));
    const char* notWritten = inputrules::FilmPullHeldOff(true, false, rad(-70.0f));
    const char* off = inputrules::FilmPullHeldOff(false, true, rad(-70.0f));
    const char* nan = inputrules::FilmPullHeldOff(true, true, kNaN);
    Report("16a", "the rounds' guard on the look written: the head 45 and 70 down refused (the look 11 and 36 down), the sky refused, 45 down and lower taken",
           now[0] && now[1] && !now[2] && now[3] && !now[4] && !at45 && just && !deep,
           "head -45 (look %+.1f): %s; head -70 (look %+.1f): %s; head -80 (look %+.1f): %s; head +16 (look %+.1f, the AT4's): %s; the look -45: %s; -44.9: %s; "
           "-70: %s",
           heads[0] + kGunAbove, now[0] ? "refused" : "taken", heads[1] + kGunAbove, now[1] ? "refused" : "taken", heads[2] + kGunAbove, now[2] ? "refused" : "taken",
           heads[3] + kGunAbove, now[3] ? "refused" : "taken", at45 ? "refused" : "taken", just ? "refused" : "taken", deep ? "refused" : "taken");
    Report("16b", "the old guard on the head shown going wrong: it let the head 45 and 70 down fire with the look 11 and 36 down (rounds at the squad's feet)",
           oldLet[0] && oldLet[1] && now[0] && now[1], "old: head -45 %s, head -70 %s; new: %s, %s", oldLet[0] ? "fired" : "held", oldLet[1] ? "fired" : "held",
           now[0] ? "held" : "fired", now[1] ? "held" : "fired");
    Report("16c", "no look written, the stand-in off, a look not a number: refused, each with its own words",
           notWritten && std::strstr(notWritten, "no look written") && off && std::strstr(off, "stand-in") && nan && std::strstr(nan, "45 degrees"),
           "no look: %s; stand-in off: %s; NaN: %s", notWritten ? notWritten : "taken", off ? off : "taken", nan ? nan : "taken");
}

// ---- 16d: a free hands round's real rounds (FilmFireDown, either session state) ----
void RowFilmRound() {
    auto rad = [](float degrees) { return degrees * kPi / 180.0f; };
    // The review's twelve (2026-11-25): the stand-in's head 45 to 70 degrees down, its gun 0, 20 and 33.6 degrees above it (the look the head's pitch plus
    // that). The head's guard alone (RoundFireRefused) let all twelve fire; filmtrigger's (FilmPullHeldOff) refused seven.
    const float heads[4] = {-45.0f, -50.0f, -60.0f, -70.0f}, above[3] = {0.0f, 20.0f, 33.6f};
    int fired = 0, headLet = 0, wrongLook = 0, wrongHead = 0;
    char list[512] = "";
    for (float head : heads)
        for (float up : above) {
            const float look = head + up;
            const bool fires = !inputrules::FilmRoundRefused(true, true, rad(head), true, true, rad(look));
            fired += fires;
            headLet += !inputrules::RoundFireRefused(true, true, rad(head));
            wrongLook += fires && inputrules::FilmPullHeldOff(true, true, rad(look)) != nullptr;  // (rounds where filmtrigger's are refused)
            wrongHead += fires && inputrules::RoundFireRefused(true, true, rad(head)) != nullptr;
            const size_t n = std::strlen(list);
            std::snprintf(list + n, sizeof(list) - n, "%s%.0f/%+.1f %s", n ? ", " : "", head, look, fires ? "fire" : "held");
        }
    // A head nearly level with the gun pointed down (the look 50 down): the head's guard still holds it (nothing fires that either refused before).
    const char* level = inputrules::FilmRoundRefused(true, true, rad(-20.0f), true, true, rad(-50.0f));
    const char* notAsked = inputrules::FilmRoundRefused(false, true, rad(-70.0f), true, true, rad(-70.0f));
    const char* oneHand = inputrules::FilmRoundRefused(true, false, rad(-70.0f), true, true, rad(-70.0f));
    const char* noLook = inputrules::FilmRoundRefused(true, true, rad(-70.0f), true, false, rad(-70.0f));
    const char* nanLook = inputrules::FilmRoundRefused(true, true, rad(-70.0f), true, true, kNaN);
    const char* standInOff = inputrules::FilmRoundRefused(true, true, rad(-70.0f), false, true, rad(-70.0f));
    // (The self-test's round, test 1: no word, the left hand alone, the head 55 down: refused for the word first, its PASS line's.)
    const char* selfTest = inputrules::FilmRoundRefused(false, false, rad(-55.0f), true, true, rad(-21.4f));
    Report("16d", "a free hands round's real rounds: both guards, the head's and the look's; of the review's twelve only the five with the look 45 down fire",
           fired == 5 && headLet == 12 && wrongLook == 0 && wrongHead == 0 && level && std::strstr(level, "head") && notAsked && std::strstr(notAsked, "fire 1") &&
               oneHand && std::strstr(oneHand, "one hand") && noLook && std::strstr(noLook, "no look written") && nanLook && std::strstr(nanLook, "45 degrees") &&
               standInOff && std::strstr(standInOff, "stand-in") && selfTest && std::strstr(selfTest, "fire 1"),
           "%d of 12 fire (the head's guard alone: %d), %d where filmtrigger's are refused, %d where the head's guard refused: %s; a level head with the look 50 "
           "down: %s; not asked: %s; one hand: %s; no look: %s; NaN: %s; the stand-in off: %s",
           fired, headLet, wrongLook, wrongHead, list, level ? level : "fire", notAsked ? notAsked : "fire", oneHand ? oneHand : "fire", noLook ? noLook : "fire",
           nanLook ? nanLook : "fire", standInOff ? standInOff : "fire");
}

// ---- 17: a film's pulls with the session focused ----
void RowFilmFocused() {
    int yes = 0, only = -1, disagree = 0;
    for (int k = 0; k < 256; ++k) {
        const bool given = k & 1, standIn = k & 2, holding = k & 4, rightGrip = k & 8, rightAim = k & 16, leftGrip = k & 32, headless = k & 64, front = k & 128;
        const char* off = inputrules::FilmPullFocusedOff(given, standIn, holding, rightGrip, rightAim, leftGrip, headless, front);
        const bool open = inputrules::FilmPullFocused(given, standIn, holding, rightGrip, rightAim, leftGrip, headless, front);
        disagree += open != (off == nullptr);
        if (open) {
            ++yes;
            only = k;
        }
    }
    // given 1, the stand-in on 2 and holding the gun 4, neither the right's grip 8 nor its aim 16 nor the left's grip 32 tracked, forceheadless 64, in
    // front 128: 1 + 2 + 4 + 64 + 128.
    using inputrules::FilmPullFocusedOff;
    const char* rightHeld = FilmPullFocusedOff(true, true, true, true, false, false, true, true);     // (someone holds the right controller, or its 0.5 s hold)
    const char* aimOnly = FilmPullFocusedOff(true, true, true, false, true, false, true, true);       // (its aim seen alone)
    const char* leftHeld = FilmPullFocusedOff(true, true, true, false, false, true, true, true);      // (a wearer with the right off or out of sight: the review's)
    const char* notHeadless = FilmPullFocusedOff(true, true, true, false, false, false, false, true); // (frames to the headset: someone may see them)
    const char* notIn = FilmPullFocusedOff(true, true, false, false, false, false, true, true);       // (the stand-in not holding: forcehand off and the like)
    const char* away = FilmPullFocusedOff(true, true, true, false, false, false, true, false);         // (another window in front)
    const char* none = FilmPullFocusedOff(false, true, true, false, false, false, true, true);         // (no pull given: the real triggers)
    const char* noStandIn = FilmPullFocusedOff(true, false, true, false, false, false, true, true);
    const bool words = rightHeld && std::strstr(rightHeld, "right controller") && aimOnly && std::strstr(aimOnly, "right controller") && leftHeld &&
                       std::strstr(leftHeld, "left controller") && notHeadless && std::strstr(notHeadless, "forceheadless") && notIn &&
                       std::strstr(notIn, "holding") && away && std::strstr(away, "front") && none && std::strstr(none, "no film's pull") && noStandIn &&
                       std::strstr(noStandIn, "stand-in isn't on");
    Report("17", "a film's pulls with the session focused: only the one way of the 256 (given, the stand-in on and holding, neither controller tracked, "
                 "forceheadless, in front), each other way with its words",
           yes == 1 && only == (1 | 2 | 4 | 64 | 128) && disagree == 0 && words,
           "%d ways of 256 (the one %d), %d where the two disagree; right held: %s; its aim seen: %s; the left held: %s; no forceheadless: %s; the stand-in not "
           "holding: %s; not in front: %s; no pull: %s; the stand-in off: %s",
           yes, only, disagree, rightHeld ? rightHeld : "open", aimOnly ? aimOnly : "open", leftHeld ? leftHeld : "open", notHeadless ? notHeadless : "open",
           notIn ? notIn : "open", away ? away : "open", none ? none : "open", noStandIn ? noStandIn : "open");
}

// ---- 18: weapon.txt xhold ----
struct XHoldRun {
    int downFrames = 0, began = 0, done = 0, cut = 0, presses = 0;
    unsigned long long heldMs = 0, firstDownAt = 0, lastDownAt = 0;
    const char* why = nullptr;
    bool wasDown = false;
};
// Frames at 72 Hz from ms for frames, each frame's gate from gate(frame).
template <typename Gate>
XHoldRun RunXHold(inputrules::XHold& h, unsigned long long& ms, int frames, Gate gate) {
    XHoldRun r;
    for (int k = 0; k < frames; ++k, ms += kStepMs) {
        bool standIn = true, left = false, right = false, front = true;
        gate(k, standIn, left, right, front);
        const inputrules::XHoldOut o = inputrules::StepXHold(h, ms, standIn, left, right, front);
        if (o.down) {
            ++r.downFrames;
            if (!r.wasDown)
                ++r.presses, r.firstDownAt = ms;
            r.lastDownAt = ms;
        }
        r.wasDown = o.down;
        r.began += o.began;
        if (o.end == inputrules::XHoldEnd::kDone)
            ++r.done, r.heldMs = o.heldMs;
        if (o.end == inputrules::XHoldEnd::kCut)
            ++r.cut, r.heldMs = o.heldMs, r.why = o.why;
    }
    return r;
}
void RowXHold() {
    const auto clear = [](int, bool&, bool&, bool&, bool&) {};
    // a: a 2 s hold.
    inputrules::XHold h;
    unsigned long long ms = 500000;
    const inputrules::XHoldStart s = inputrules::StartXHold(h, ms, 2.0f);
    const XHoldRun a = RunXHold(h, ms, 300, clear);
    Report("18a", "a 2 s hold at 72 Hz: down from its first frame for 2 s, one press, said as it begins and ends",
           s == inputrules::XHoldStart::kStarted && a.presses == 1 && a.began == 1 && a.done == 1 && a.cut == 0 && a.firstDownAt == 500000 &&
               a.lastDownAt - a.firstDownAt >= 2000 - kStepMs && a.lastDownAt - a.firstDownAt < 2000 && a.heldMs >= 2000 && a.heldMs < 2000 + kStepMs,
           "%d frames down (%llu to %llu ms), %d press, began %d, done %d after %llu ms, cut %d", a.downFrames, a.firstDownAt - 500000, a.lastDownAt - 500000,
           a.presses, a.began, a.done, a.heldMs, a.cut);
    // b: refused at its first frame.
    const char* whys[3] = {};
    bool refused = true;
    for (int g = 0; g < 3; ++g) {
        inputrules::XHold r;
        unsigned long long t = 600000;
        inputrules::StartXHold(r, t, 2.0f);
        const XHoldRun run = RunXHold(r, t, 10, [g](int, bool& standIn, bool& left, bool& right, bool& front) {
            standIn = g != 0;
            right = g == 1;
            front = g != 2;
            (void)left;
        });
        refused = refused && run.downFrames == 0 && run.cut == 1 && run.heldMs == 0 && run.began == 0;
        whys[g] = run.why;
    }
    Report("18b", "refused at its first frame: the stand-in off, a controller tracked, the game not in front; never down",
           refused && whys[0] && std::strstr(whys[0], "stand-in") && whys[1] && std::strstr(whys[1], "tracked") && whys[2] && std::strstr(whys[2], "front"),
           "the stand-in off: %s; the right tracked: %s; not in front: %s", whys[0] ? whys[0] : "-", whys[1] ? whys[1] : "-", whys[2] ? whys[2] : "-");
    // c: cut short mid-hold: the left controller seen at 1 s; "xhold 0" at 1 s; the clock going back.
    inputrules::XHold c1;
    unsigned long long t1 = 700000;
    inputrules::StartXHold(c1, t1, 2.0f);
    const XHoldRun cut1 = RunXHold(c1, t1, 200, [](int k, bool&, bool& left, bool&, bool&) { left = k >= 72; });
    inputrules::XHold c2;
    unsigned long long t2 = 800000;
    inputrules::StartXHold(c2, t2, 2.0f);
    XHoldRun cut2 = RunXHold(c2, t2, 72, clear);
    const inputrules::XHoldStart stop = inputrules::StartXHold(c2, t2, 0.0f);
    const XHoldRun cut2b = RunXHold(c2, t2, 10, clear);
    inputrules::XHold none;
    const inputrules::XHoldStart stopNone = inputrules::StartXHold(none, t2, 0.0f);
    inputrules::XHold c3;
    unsigned long long t3 = 900000;
    inputrules::StartXHold(c3, t3, 2.0f);
    RunXHold(c3, t3, 30, clear);
    const inputrules::XHoldOut back = inputrules::StepXHold(c3, 900000 - 5000, true, false, false, true);
    Report("18c", "cut short mid-hold, with how long it held: a controller seen at 1 s, \"xhold 0\" at 1 s, the clock going back; \"xhold 0\" with none: nothing",
           cut1.cut == 1 && cut1.done == 0 && cut1.downFrames == 72 && cut1.heldMs >= 1000 && cut1.heldMs < 1000 + 2 * kStepMs && cut1.why &&
               std::strstr(cut1.why, "tracked") && cut2.downFrames == 72 && stop == inputrules::XHoldStart::kStopped && cut2b.cut == 1 && cut2b.downFrames == 0 &&
               cut2b.why && std::strstr(cut2b.why, "xhold 0") && cut2b.heldMs >= 1000 && stopNone == inputrules::XHoldStart::kNone &&
               back.end == inputrules::XHoldEnd::kCut && back.why && std::strstr(back.why, "clock"),
           "seen: %d frames down, cut after %llu ms (%s); xhold 0: %d frames down, then cut after %llu ms (%s); with none: %d; the clock back: %s",
           cut1.downFrames, cut1.heldMs, cut1.why ? cut1.why : "-", cut2.downFrames, cut2b.heldMs, cut2b.why ? cut2b.why : "-", static_cast<int>(stopNone),
           back.why ? back.why : "-");
    // d: a read while it holds leaves its end; one after it ended holds again.
    inputrules::XHold d;
    unsigned long long td = 1000000;
    inputrules::StartXHold(d, td, 2.0f);
    XHoldRun d1 = RunXHold(d, td, 100, clear);  // (1.4 s)
    const inputrules::XHoldStart again = inputrules::StartXHold(d, td, 5.0f);
    const XHoldRun d2 = RunXHold(d, td, 100, clear);
    const inputrules::XHoldStart after = inputrules::StartXHold(d, td, 1.0f);
    const XHoldRun d3 = RunXHold(d, td, 100, clear);
    Report("18d", "a read while it holds leaves its end as it was; one after it ended holds again",
           again == inputrules::XHoldStart::kGoingOn && d1.downFrames + d2.downFrames >= 143 && d1.downFrames + d2.downFrames <= 145 && d2.done == 1 &&
               after == inputrules::XHoldStart::kStarted && d3.presses == 1 && d3.done == 1 && d3.heldMs >= 1000 && d3.heldMs < 1000 + kStepMs,
           "re-read at 1.4 s: %d (going on); down %d frames in all (2 s), done %d; read after: %d, down %d frames, done after %llu ms", static_cast<int>(again),
           d1.downFrames + d2.downFrames, d2.done, static_cast<int>(after), d3.downFrames, d3.heldMs);
    // e: its seconds kept to 0.05-30; none for a number that isn't one.
    inputrules::XHold e1, e2, e3, e4;
    inputrules::StartXHold(e1, 0, 0.01f);
    inputrules::StartXHold(e2, 0, 100.0f);
    const inputrules::XHoldStart e3s = inputrules::StartXHold(e3, 0, kNaN), e4s = inputrules::StartXHold(e4, 0, -2.0f);
    Report("18e", "its seconds kept to 0.05-30; a number that isn't one, or not above 0, asks for none",
           e1.until == inputrules::kXHoldLeastMs && e2.until == inputrules::kXHoldMostMs && e3s == inputrules::XHoldStart::kNone && e3.until == 0 &&
               e4s == inputrules::XHoldStart::kNone && e4.until == 0,
           "0.01 s: %llu ms; 100 s: %llu ms; NaN: %d (%llu); -2: %d (%llu)", e1.until, e2.until, static_cast<int>(e3s), e3.until, static_cast<int>(e4s), e4.until);
}

// ---- 18f: the test's X let go (XHoldDrops), with X as input.cpp's XButton takes it (its tap, its hold at 0.6 s, its let-go) ----
struct XButtonModel {
    bool oldRule = false;  // (the drop as the review found it: any cut with X down and no real X, whether or not the test had held X)
    bool xDown = false, held = false;
    unsigned long long since = 0;
    int taps = 0, holdEnds = 0, drops = 0, presses = 0, downFrames = 0;
    // One frame of Sync's focused branch's X lines: the test's step, its drop (DropTestX: X and R let go, nothing tapped), X as read with it, XButton.
    inputrules::XHoldOut Frame(inputrules::XHold& h, unsigned long long now, bool standIn, bool left, bool right, bool realX) {
        const inputrules::XHoldOut o = inputrules::StepXHold(h, now, standIn, left, right, true);
        const bool drop = oldRule ? o.end == inputrules::XHoldEnd::kCut && xDown && !realX : inputrules::XHoldDrops(o, xDown, realX);
        if (drop) {
            xDown = held = false;
            ++drops;
        }
        const bool x = realX || o.down;
        if (x && !xDown) {
            since = now;
            held = false;
            ++presses;
        }
        if (x && !held && now - since >= 600)
            held = true;
        if (!x && xDown)
            ++(held ? holdEnds : taps);
        xDown = x;
        downFrames += x;
        return o;
    }
};
void RowXDrop() {
    using inputrules::XHoldEnd;
    // a: real play, the stand-in off: the player taps X (down 10 frames, 140 ms) and a weapon.txt read with the word ("xhold 1") lands 5 ms before the
    // frame it's let go on: refused at its first step there. The tap stays; the drop as it was lost it.
    auto tapRun = [](bool oldRule, inputrules::XHoldOut& last) {
        XButtonModel m;
        m.oldRule = oldRule;
        inputrules::XHold h;
        unsigned long long t = 2000000;
        for (int k = 0; k < 20; ++k, t += kStepMs) {
            if (k == 10)
                inputrules::StartXHold(h, t - 5, 1.0f);
            const inputrules::XHoldOut o = m.Frame(h, t, false, true, true, k < 10);
            if (o.end != XHoldEnd::kNone)
                last = o;
        }
        return m;
    };
    inputrules::XHoldOut aLast{}, aOldLast{};
    const XButtonModel a = tapRun(false, aLast), aOld = tapRun(true, aOldLast);
    // b: a test's own 2 s hold cut at 1 s by the left controller seen: let go with nothing tapped, neither a tap nor a hold's let-go.
    XButtonModel b;
    inputrules::XHold hb;
    unsigned long long t = 3000000;
    inputrules::StartXHold(hb, t, 2.0f);
    for (int k = 0; k < 200; ++k, t += kStepMs)
        b.Frame(hb, t, true, k >= 72, false, false);
    // c: cut by the right controller seen while a real X is down (someone took it up and pressed X): never dropped, one press all along, its let-go a hold's.
    XButtonModel c;
    inputrules::XHold hc;
    t = 4000000;
    inputrules::StartXHold(hc, t, 2.0f);
    for (int k = 0; k < 200; ++k, t += kStepMs)
        c.Frame(hc, t, true, false, k >= 72, k >= 60 && k < 150);
    // d: a 0.3 s hold run out: X let go as a real X's, a tap, never dropped.
    XButtonModel d;
    inputrules::XHold hd;
    t = 5000000;
    inputrules::StartXHold(hd, t, 0.3f);
    for (int k = 0; k < 60; ++k, t += kStepMs)
        d.Frame(hd, t, true, false, false, false);
    // e: a 0.05 s hold over before a frame took it (its first step 60 ms after the read): never down, nothing tapped, its end said as never held.
    XButtonModel e;
    inputrules::XHold he;
    t = 6000000;
    inputrules::StartXHold(he, t - 60, 0.05f);
    const inputrules::XHoldOut eo = e.Frame(he, t, true, false, false, false);
    Report("18f", "the test's X let go: a real X tap on the frame a refused hold is cut kept; its own hold cut dropped, nothing tapped; a real X down never "
                  "dropped; a run-out hold a tap; one over before a frame never down",
           a.taps == 1 && a.drops == 0 && aLast.end == XHoldEnd::kCut && !aLast.wasDown && aOld.taps == 0 && aOld.drops == 1 && b.drops == 1 && b.taps == 0 &&
               b.holdEnds == 0 && b.presses == 1 && c.drops == 0 && c.presses == 1 && c.taps == 0 && c.holdEnds == 1 && d.drops == 0 && d.taps == 1 &&
               d.presses == 1 && e.downFrames == 0 && e.taps == 0 && e.presses == 0 && eo.end == XHoldEnd::kDone && !eo.wasDown,
           "a refused read at a real tap: %d tap, %d drop (the drop as it was: %d taps, %d drop); cut after 1 s: %d drop, %d taps, %d hold let-gos, %d press; "
           "cut with a real X down: %d drops, %d press, %d taps, %d hold let-go; 0.3 s run out: %d tap, %d drops; over before a frame: %d frames down, said held %d",
           a.taps, a.drops, aOld.taps, aOld.drops, b.drops, b.taps, b.holdEnds, b.presses, c.drops, c.presses, c.taps, c.holdEnds, d.taps, d.drops, e.downFrames,
           eo.wasDown);
}

// ---- 16e, 17b, 18g: where input.cpp and hands.cpp ask these rules (no test compiles them), word for word but for the spaces; from the project's folder ----
std::string Squashed(const std::string& s) {  // (every run of spaces, tabs and line ends one space)
    std::string out;
    bool space = false;
    for (char c : s) {
        const bool white = c == ' ' || c == '\t' || c == '\n';
        if (white && !space)
            out += ' ';
        else if (!white)
            out += c;
        space = white;
    }
    return out;
}
std::string BodyOf(const std::string& code, const char* head) {  // a function's text from its head to its closing brace at a line's start
    const size_t at = code.find(head);
    if (at == std::string::npos)
        return std::string();
    const size_t end = code.find("\n}\n", at);
    return code.substr(at, end == std::string::npos ? std::string::npos : end + 3 - at);
}
void RowFilmWiring() {
    const std::string input = ReadSource("src\\input.cpp"), hands = ReadSource("src\\hands.cpp");
    const std::string fire = Squashed(BodyOf(input, "bool FilmFireDown(Mapping& m, const float pull[2]) {")), sync = Squashed(BodyOf(input, "void Sync(XrSession session"));
    // 16e: a round's real rounds by both guards, filmtrigger's by the look's, the look the mod last wrote; never the head's guard alone, never skipped for
    // filmtrigger's (the review of 2026-11-25: a round's pull with the session focused went by the head alone).
    const char* const guards[] = {
        "if (down && g_m320Shot == M320Shot::kIdle && !mountseat::Seated()) {",
        "const bool written = aim::LastWritten(lookYaw, lookPitch);",
        "if (g_filmPullHand.load(std::memory_order_relaxed) < 0) {",
        "why = inputrules::FilmRoundRefused(asked, hands::TwoHands(), g_standInPitch.load(std::memory_order_relaxed), standIn, written, lookPitch);",
        "why = inputrules::FilmPullHeldOff(standIn, written, lookPitch);",
    };
    int guardsFound = 0;
    for (const char* g : guards)
        guardsFound += fire.find(g) != std::string::npos;
    const bool headAlone = fire.find("RoundFireRefused(") != std::string::npos;
    const bool bothBranches = Occurrences(input, "FilmFireDown(m, filmPull)") == 1 && Occurrences(input, "FilmFireDown(m, pull)") == 1;
    Report("16e", "input.cpp's FilmFireDown, both branches': a round's real rounds by both guards, filmtrigger's by the look's again, never the head's alone",
           !input.empty() && guardsFound == static_cast<int>(std::size(guards)) && !headAlone && bothBranches,
           "%d of %d lines; the head's guard alone %s; asked from FireAlone and Sync's focused branch %s%s", guardsFound, static_cast<int>(std::size(guards)),
           headAlone ? "ASKED" : "never asked", bothBranches ? "yes" : "NO", input.empty() ? " (src\\input.cpp not read: run from the project's folder)" : "");
    // 17b: the focused gate asked with the left controller and forceheadless, its film's pulls only through FilmFireDown.
    const bool gate = sync.find("inputrules::FilmPullFocusedOff(filmPull[0] >= 0.0f || filmPull[1] >= 0.0f, g_standIn.load(std::memory_order_relaxed), "
                                "standingInBefore, g_handTracked[1], g_aimTracked, g_handTracked[0], vr::ForceHeadless(), GameHasFocus());") != std::string::npos;
    const size_t mapAt = sync.find("if (m.action == &g_fire && filmFire) {");
    const size_t downAt = mapAt == std::string::npos ? mapAt : sync.find("down = FilmFireDown(m, filmPull);", mapAt);
    const bool mapped = downAt != std::string::npos && sync.find("} else", mapAt) > downAt;  // (the film's down the branch's first, before any other)
    Report("17b", "Sync's focused gate asked with the left controller and forceheadless; the fire mapping by FilmFireDown only through it",
           !input.empty() && gate && mapped, "the gate %s; the mapping %s", gate ? "as the rule" : "NOT as the rule", mapped ? "as the rule" : "NOT as the rule");
    // 18g: the test's X dropped by XHoldDrops in both branches (never a refused hold's: a real tap kept), the old drop gone; the stretch check by
    // StandingIn (the stand-in holding the gun, not a "standin 1" left on).
    const int drops = Occurrences(input, "if (inputrules::XHoldDrops(testX, g_xDown, ");
    const bool oldDrop = input.find("testX.end == inputrules::XHoldEnd::kCut && g_xDown") != std::string::npos;
    const bool stretchGate = hands.find("g_stretchOn = input::StandingIn() || skin::StretchCheck();") != std::string::npos;
    Report("18g", "input.cpp drops the test's X by XHoldDrops in both branches, the old drop gone; hands.cpp's stretch check while the stand-in holds the gun",
           !input.empty() && !hands.empty() && drops == 2 && !oldDrop && stretchGate, "XHoldDrops asked %d times (wanted 2), the old drop %s; the stretch check %s%s",
           drops, oldDrop ? "STILL THERE" : "gone", stretchGate ? "by StandingIn" : "NOT by StandingIn",
           input.empty() || hands.empty() ? " (src\\input.cpp or src\\hands.cpp not read: run from the project's folder)" : "");
}

// ---- 19: weapon.txt "zoom 1" with nobody in the headset (ZoomAlone) ----
void RowZoomAlone() {
    int held = 0, ways = 0;
    bool onlyAll = true;
    for (int w = 0; w < 8; ++w, ++ways) {
        const bool word = (w & 1) != 0, standIn = (w & 2) != 0, front = (w & 4) != 0;
        const bool on = inputrules::ZoomAlone(word, standIn, front);
        held += on;
        onlyAll = onlyAll && on == (word && standIn && front);
    }
    Report("19a", "weapon.txt zoom with nobody in the headset: the right mouse button held only with the word, the stand-in on and the game in front",
           onlyAll && held == 1, "held in %d of %d ways", held, ways);
    const std::string input = ReadSource("src\\input.cpp");
    if (!input.empty() && input.find("void ZoomAlone() {") == std::string::npos) {
        // (A tree from before ZoomAlone, such as the project's main read from the project's folder while this lane isn't merged: nothing to check there.)
        std::printf("19b  SKIP  src\\input.cpp has no ZoomAlone (a tree from before it): its wiring not checked\n");
        return;
    }
    const std::string sync = Squashed(BodyOf(input, "void Sync(XrSession session")), release = Squashed(BodyOf(input, "void ReleaseAll(")),
                      hand = Squashed(BodyOf(input, "void HandAloneButtons() {")), zoom = Squashed(BodyOf(input, "void ZoomAlone() {"));
    const size_t knife = sync.find("KnifeAlone();");
    const bool asked = knife != std::string::npos && sync.find("ZoomAlone();", knife) != std::string::npos;
    const bool rule = zoom.find("if (!inputrules::ZoomAlone(g_holdZoom.load(std::memory_order_relaxed), g_standIn.load(std::memory_order_relaxed), GameHasFocus())) {") !=
                      std::string::npos;
    const bool letGo = release.find("!inputrules::ZoomAlone(g_holdZoom.load(std::memory_order_relaxed), g_standIn.load(std::memory_order_relaxed), GameHasFocus())) ZoomAloneUp();") !=
                       std::string::npos;
    const bool handed = hand.find("|| g_zoomAloneDown;") != std::string::npos && hand.find("g_zoomAloneDown = false;") != std::string::npos;
    Report("19b", "input.cpp: ZoomAlone in Sync's not-focused branch after the tests' own, by the rule; ReleaseAll lets it go by the rule; HandAloneButtons hands "
                  "it to the zoom's mapping",
           !input.empty() && asked && rule && letGo && handed, "asked %d, by the rule %d, let go %d, handed %d%s", asked, rule, letGo, handed,
           input.empty() ? " (src\\input.cpp not read: run from the project's folder)" : "");
}

// ---- 20: a tube shotgun's pull with nothing to fire (TubeDrySaid) and a film's pull a fresh pull (FilmPullBegins): the session of 2026-12-02 ----
void RowTubeDryFilmFresh() {
    // 20a: the pump's pull that fired, still held, held off without a word; a fresh pull said; the M1014's said whatever the pull (as before).
    int said = 0;
    bool rule = true;
    for (int w = 0; w < 4; ++w) {
        const bool sent = (w & 1) != 0, pump = (w & 2) != 0;
        const bool s = inputrules::TubeDrySaid(sent, pump);
        said += s;
        rule = rule && s == !(sent && pump);
    }
    Report("20a", "FireButton's TubeDry branch: the pump's pull that fired held off without a word (the session's 11:28:04.902: refused aloud in the shot's "
                  "own millisecond), a fresh pull said, the M1014's said whatever the pull",
           rule && said == 3 && !inputrules::TubeDrySaid(true, true) && inputrules::TubeDrySaid(true, false), "said in %d of 4 ways", said);
    // 20b: which frame a film's pull begins, from FilmPullStep's pull last said (its number twice, plus 1 while held; -1 none): the first held frame of
    // each pull, never a held frame after it, a let-go frame or none; a film begun again after one dropped (said back to -1) begins afresh.
    const int saidSeq[] = {-1, 1, 1, 1, 2, 2, 3, 3, 4, -1, -1, 1, 1, -1, 3};
    const bool begins[] = {false, true, false, false, false, false, true, false, false, false, false, true, false, false, true};
    int right = 0, began = 0;
    for (size_t i = 1; i < std::size(saidSeq); ++i) {
        const bool b = inputrules::FilmPullBegins(saidSeq[i - 1], saidSeq[i]);
        right += b == begins[i];
        began += b;
    }
    Report("20b", "a film's pull begins on its first frame held: once a pull, never held on, let go or none; again after a film dropped", right == 14 && began == 4,
           "%d of 14 frames right, %d pulls begun", right, began);
    // 20c: input.cpp: FilmPullStep says the frame a pull begins and gives a begun film dropped mid-pull one frame let go; Sync lets FireButton's latches
    // go (FilmPullFresh) as a pull begins, only while the film's pulls are the fire button's (FireAlone's, with nobody in the headset; FilmPullFocused's,
    // focused), before FireButton runs. (The second of the session's film pulls, at 11:28:08.568, pressed nothing and said nothing: the first's drop at
    // .918 had left the latches set.)
    const std::string input = ReadSource("src\\input.cpp");
    if (!input.empty() && input.find("void FilmPullFresh() {") == std::string::npos) {
        // (A tree from before it, such as the project's main read from the project's folder while this lane isn't merged: nothing to check there.)
        std::printf("20c  SKIP  src\\input.cpp has no FilmPullFresh (a tree from before it): its wiring not checked\n");
        return;
    }
    const std::string step = Squashed(BodyOf(input, "bool FilmPullStep() {")), sync = Squashed(BodyOf(input, "void Sync(XrSession session")),
                      fresh = Squashed(BodyOf(input, "void FilmPullFresh() {"));
    const size_t dropped = step.find("if (begun) {");
    const bool says = step.find("const bool begins = inputrules::FilmPullBegins(g_filmPullSaid.load(std::memory_order_relaxed), said);") != std::string::npos &&
                      step.find("return begins;") != std::string::npos;
    const bool letGo = dropped != std::string::npos && step.find("input::SetFilmTrigger(hand, 0.0f);", dropped) != std::string::npos &&
                       step.find("input::SetFilmTrigger(hand, 0.0f);", dropped) < step.find("dropped during its pulls", dropped);
    const size_t asked = sync.find("const bool filmPullBegins = FilmPullStep();"), alone = sync.find("if (fireAlone && filmPullBegins) FilmPullFresh();"),
                 aloneFire = sync.find("if (fireAlone) FireAlone(filmPull);"), focused = sync.find("if (filmFire && filmPullBegins) FilmPullFresh();"),
                 loop = sync.find("for (Mapping& m : g_buttons) {");
    const bool wired = asked != std::string::npos && alone != std::string::npos && aloneFire != std::string::npos && asked < alone && alone < aloneFire &&
                       focused != std::string::npos && loop != std::string::npos && focused < loop && sync.find("const bool filmFire = !filmFireOff;") < focused;
    const bool latches = fresh.find("g_fireHeldOff = false, g_pullSent = false") != std::string::npos;
    Report("20c", "input.cpp: FilmPullStep says the frame a pull begins and gives a film dropped mid-pull one frame let go; Sync lets FireButton's latches go "
                  "as a pull begins, only while the film's pulls are the fire button's, before it runs",
           !input.empty() && says && letGo && wired && latches, "says %d, let go at a drop %d, wired %d, latches %d%s", says, letGo, wired, latches,
           input.empty() ? " (src\\input.cpp not read: run from the project's folder)" : "");
}

// ---- 21: A never jumps (the owner, 2026-12-03 evening: "The jump button's only the joystick") ----
void RowANeverJumps() {
    // 21a: the jump mapping's down: the right stick's click's timed press, on foot; nothing else, and no A to read (its type).
    static_assert(std::is_same<decltype(&ejectkey::JumpMappingDown), bool (*)(bool, bool)>::value, "the jump mapping's down has no A to read");
    Report("21a", "the jump mapping's down: the right stick's click's press on foot, never in a seat, never without it",
           ejectkey::JumpMappingDown(true, false) && !ejectkey::JumpMappingDown(true, true) && !ejectkey::JumpMappingDown(false, false) &&
               !ejectkey::JumpMappingDown(false, true),
           "%d %d %d %d", ejectkey::JumpMappingDown(true, false), ejectkey::JumpMappingDown(true, true), ejectkey::JumpMappingDown(false, false),
           ejectkey::JumpMappingDown(false, true));
    // 21b: input.cpp's Sync, word for word: A read through the jump action goes to AAsX alone (which gives nothing back), the mapping's down then
    // false; set again only by JumpMappingDown from the stick's press, after every rule of play and before the stance's belief reads it (the grips'
    // quick-time Space after, QteButton). The actions' names kept for players' saved bindings; their names on SteamVR's screen say what they do.
    const std::string input = ReadSource("src\\input.cpp"), eject = ReadSource("src\\ejectkey.h"), profiles = ReadSource("src\\xrprofiles.h");
    if (!input.empty() && input.find("JumpMappingDown") == std::string::npos) {
        // (A tree from before it, such as the project's main read from the project's folder while this lane isn't merged: nothing to check there.)
        std::printf("21b  SKIP  src\\input.cpp has no JumpMappingDown (a tree from before it): its wiring not checked\n");
        return;
    }
    const std::string sync = Squashed(BodyOf(input, "void Sync(XrSession session"));
    const size_t aRead = sync.find("if (m.action == &g_jump) { AAsX(down, seated);"),
                 set = sync.find("if (m.action == &g_jump) down = ejectkey::JumpMappingDown(GetTickCount64() < g_stickJumpUntil, seated);"),
                 belief = sync.find("if (m.action == &g_jump) g_jumpDownNow = down;"), qte = sync.find("const bool qteDown = QteButton(m, qteMerged);");
    const size_t cleared = aRead == std::string::npos ? std::string::npos : sync.find("down = false;", aRead);
    const bool order = aRead != std::string::npos && cleared != std::string::npos && cleared < sync.find('}', aRead) && set != std::string::npos &&
                       belief != std::string::npos && qte != std::string::npos && aRead < set && set < belief && belief < qte;
    const bool once = Occurrences(sync, "AAsX(") == 1 && Occurrences(sync, "JumpMappingDown(") == 1 && Occurrences(sync, "< g_stickJumpUntil") == 1;
    const bool noBack = input.find("void AAsX(bool a, bool seated) {") != std::string::npos && Occurrences(input, "AJumps") == 0 &&
                        Occurrences(eject, "AJumps") == 0;
    const bool names = input.find("MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, \"jump\", \"Right A: magazine (gun in the right hand)\", g_jump)") !=
                           std::string::npos &&
                       input.find("MakeAction(XR_ACTION_TYPE_BOOLEAN_INPUT, \"recenter\", \"Jump (right stick's click; hold: recenter)\",") !=
                           std::string::npos &&
                       Occurrences(input, "\"Jump\", g_jump") == 0;
    const bool words = !profiles.empty() && profiles.find("trackpad's click a jump") == std::string::npos &&
                       profiles.find("kJump,        // A\n") == std::string::npos;
    Report("21b", "input.cpp: A goes to AAsX alone, the jump mapping's down set by JumpMappingDown from the stick's press before the stance and the "
                  "quick-time presses; no AJumps; the actions' names kept, their screen names what they do; no profile calls A a jump",
           !input.empty() && order && once && noBack && names && words, "in order %d, once %d, nothing given back %d, names %d, the profiles' words %d%s",
           order, once, noBack, names, words, input.empty() ? " (src\\input.cpp not read: run from the project's folder)" : "");
}

}  // namespace

int main() {
    RowRelease();
    RowSay();
    RowRoundFire();
    RowPress();
    RowTracking();
    RowSqueeze();
    RowPlaces();
    RowTime();
    RowViewKeys();
    RowClick();
    RowUseTap();
    RowMove();
    RowPrompts();
    RowSessionLoss();
    RowHeldKeys();
    RowFilmLook();
    RowFilmRound();
    RowFilmFocused();
    RowXHold();
    RowXDrop();
    RowFilmWiring();
    RowZoomAlone();
    RowTubeDryFilmFresh();
    RowANeverJumps();
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
