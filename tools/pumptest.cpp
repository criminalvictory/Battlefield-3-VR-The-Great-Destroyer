// The 870 MCS's pump by hand without the game: the count's pump rules (src/shotgunammo.h, State::pump), the hand's fore-end (src/pump.h/.cpp), the two
// together with a stand-in for the game's count as ammo.cpp runs it (shotgunammotest's), the 870's shells up its own loading port (src/shellload.cpp on
// src/r870rows.h's places), the rows against the gun's own mesh as the game's files have it (build\mesh_12246_0_*, mesh_450_12246_*, mesh_24_12696_*:
// written by gamesounds --mesh; their checks are skipped, and the command named, where they aren't made), and the rows against the game's own recordings
// of it (build\survey\R870_rest.bin, R870_dry.bin, R870_partial.bin, R870_empty.bin: the Uprising run of 2026-12-02; each check skipped, naming them,
// unless every recording it counts on is there).
// Each check prints PASS or FAIL (or SKIP), then the totals; the exit code is the number failed.
//   P1  met: a full gun (5: one chambered, 4 in the tube), its action home, the hammer cocked: locked; met empty: home, a pull clicks once
//   P2  a shot leaves the hull chambered and the hammer down, feeds nothing: firing again without pumping is refused (kNeedsPump), and nothing clicks
//   P3  the stroke back: the hull thrown out (no shell of the count), one shell let onto the carrier, the action open: the trigger does nothing
//   P4  home: the carrier's shell chambered, the action closed and locked: it fires
//   P5  a double pump: a live shell thrown out (lost to the count, as the M1014's rack's) and the next chambered
//   P6  the empty tube: the stroke lets nothing out, home on an empty chamber clicks once; a shell laid into the ejection port with the action open is
//       chambered at home; the port refused with the action closed, with a shell on the carrier, with one there already, with none at the belly
//   P7  the tube by the loading port with the action closed or open; may a hand take a shell (the port free with the tube full)
//   P8  the game's count (See): the hidden round on top; shots by the trigger and the mouse (the carrier's shell, then the tube's); the double pump's
//       lost shell settled; the game's own reload asked for from an empty gun with the action open: chambered, the action closed
//   P9  Adopt with a shell on the carrier: the tube first, then the carrier, the chamber last
//   P10 the M1014's rules untouched by the pump's (pump false: FromCount, Fire, PortLoad, CanTake, OnPull as before)
//   H1  the hand's full stroke (the left on the fore-end, the right on the pistol grip): out of battery past 1.2 cm, the stroke made at 7.1 cm, home
//   H2  a short stroke (5 cm and back): nothing made, out of battery while out
//   H3  locked: the fore-end stays home under a quick pull short of 4.5 cm (one knock) and under a slow one however far; a quick pull past it opens
//       it, the hand's whole way taken up, and then it follows the hand (a double pump)
//   H4  either hand: the lefty (the gun in the left, the right on the fore-end); the hand on the pistol grip never works it
//   H5  held by its front alone (no hand on the pistol grip): nothing to work it against, it stays
//   H6  let go of part way: it stays (out of battery); taken again it goes on from there
//   H7  drawn past its stop the extra goes nowhere (the next move forward moves it at once); pushed 3 cm past home and the hand settling back, it
//       stays home (the detent's rest), and a stroke from there is made
//   H8  the game's own reload: the hand works nothing; the count closing the action brings the fore-end home
//   H9  its last bit home by itself as drawn (0.5 m/s); the rows' numbers in order (the stop the game's own open, its pump's stroke past the made point
//       and short of it); the palms the game's: the right on the pistol grip, the left on the fore-end; either hand mirrored by the gun's profile
//   H10 the two hands' steer through a stroke (pump.h Slide with steer.h, as hands.cpp's LauncherSupport feeds it): the hand on the fore-end off the
//       gun's line as a hand on a controller is, drawn along the gun: with the hold point fixed (a rifle's) the gun turned by the stroke (hands 16 cm
//       apart: 24 degrees; 35 cm: 2), slid under 0.05; drawn back 9 cm and 3 cm across, the gun turns with the hand (20 degrees) till the hand is on
//       its place on the fore-end again, fully steered (kept as before, it turned none)
//   H11 taken again with the action open (as the owner did at 02:20:23) and pushed home: steered fully a quarter second on (it was kept at 28% for 5 s),
//       the push home turning nothing (fixed, more than 10 degrees)
//   H12 Slide: at the take nothing moves; nearer, the hold point at the hand's distance along the gun, its offset across kept; the least along it; a
//       number not finite, a hold point behind the grip, the hands 0 or 2 m apart: untouched; 100000 random holds and distances
//   H13 the steer through the game's own reload (the fore-end held back, X held, its empty reload closing the action, the hand home after): 24 degrees
//       with the hold point fixed, under 0.05 slid
//   H14 the steer while the hand pulls against the locked action, then quickly past it, a double pump's stroke and home: under 0.05 degrees slid
//       (fixed, about 2 at 25 cm apart: turned by each pull)
//   H15 the pump only when meant (the owner's first try, 2026-12-03): home it stays home under a drift (7 cm, its last 3 at 0.06 m/s), a push home's
//       overshoot settling back, the hand settling 12 cm on a take (free and locked), and the hand's bounce 14 cm back at 1 m/s within 0.3 s of a
//       push home on the locked action (02:20:29's live shell); a deliberate yank still opens the lock; a deliberate stroke made by 7.3 cm, not 6.9
//   H16 the review of 2026-12-03: closed and cocked, the hand pushed home and on 6 cm, kept there 0.3 s and back where it was at home at 0.4 m/s; the
//       02:20:29 bounce (6 cm on, 14 back at 1 m/s) begun 0 to 0.5 s after home; long after home 5 cm forward, kept 0.3 s, back at 0.4 m/s: home, nothing
//       opened, and a deliberate yank still opens it after each. A grab that pushes the open action home at once closes it; a hand resting on the
//       fore-end that takes it and strokes at once makes the stroke (the first 0.25 s after a take held both)
//   S1  the hand and the count together, as hands.cpp runs them (the module's events into the count, the count's locked and open back): five shots
//       with a stroke between each, a hull out each time, never a shot without a stroke; empty: the port load and home; firing again
//   S2  the 870's shells up its own loading port (shellload on r870rows.h): from the belly, up the way in, home in the tube; the ejection port with
//       the action open (its places), the handle and the release none
//   S3  two tube shotguns carried (the 870 and the M1014), as ammo.cpp keeps them: one counted at a time, the other put away as it is; the M1014's shell
//       its own, the 870's hull still chambered when drawn again; no shell made or lost (a model of ammo.cpp's flow: its memory isn't run offline)
//   S4  the sources (this program's own ..\src): the 870's shells by hand refused in play till its own hand on a shell is fitted (kShellHoldFitted,
//       HeldTube::holdUnfitted, TubeHoldsFitted, TubeShellsRefused but for "unfitted 1"; hands.cpp's shells off for it, its fore-end still by hand); the
//       port's shell laid in and drawn by the bolt's face (B1)
//   S5  the sources (the session of 2026-12-02's two faults and its state line): input.cpp's FireButton holds the pump's pull that fired off without a
//       word in its TubeDry branch too (inputrules::TubeDrySaid), X held on a full pump tube asks for nothing (ammo::TubePumpFull), and asked all the
//       same (a dropped gun, a prompt, pickups off) its line says why; ammo.cpp publishes both, hands.cpp's state line says a fired hull is chambered
//   S6  the sources: hands.cpp's LauncherSupport slides the 870's hold point (pump::Slide) and never keeps the steer for the fore-end (no SteerFor, no
//       coast of its own: the owner's "resistance to my aim", 2026-12-03)
//   S7  the sources: weapon.txt "pumpbyhand" on without its line (the owner tried it, 2026-12-03); "pumpbyhand 0" turns it off; the 870's row reads it
//   T1  the 870's trigger through a shot at 72 Hz, as FireButton's tube branches read the flags (the count's TubeDry this frame's, the hands' TubeNeedsPump
//       a frame old): a film's pull fires once and is never refused aloud while it's held (as the old rule did, the session's 11:28:04.902); let go, a
//       fresh pull refused aloud once; a film's pull dropped mid-pull, then the next: refused aloud once with a pull's beginning a fresh one or the drop's
//       frame let go, pressing and saying nothing with neither (the session's 11:28:08.568)
//   T2  X held on a full pump tube (shotgunammo::PumpTubeFull): the tube full asks the game for nothing, whatever the chamber holds (a live shell, the hull,
//       nothing); one short of full (a shell on the carrier, or 3 in the tube) asks as before; the M1014's never
//   B1  the bolt's face (pump::BoltFace) home the mesh's; the port takes a shell at the stop, not at the made point (7.10 cm back and on); the shell as
//       drawn never in the bolt from the stop to home, inside the port's hole till it's chambered, its nose then in the chamber
//   R1  6000 random sessions of the pump as ammo.cpp is to run it (the stand-in game: its count, its own reload asked for or begun by itself, the
//       mouse): no shell made or lost, the counts agree, the pump's states never out of order, the game's count never at 0 with nobody asking
//   R2  6000 random runs of the hand's module with the count: every stroke made is one back and one home, never two backs in one stroke
//   M1  the rows against the mesh: its draws and their places (the fore-end's rear face, the receiver's front, the bolt's face, the carrier's shell, the
//       stroke's back, the game's stop short of the receiver), the mesh's own sights' line, the muzzle, the port's hole, the shell on its bone, the way in's
//       mouth (at the carrier's plate), its keys onward, its end level on the tube's axis
//   E1  the game's zoomed line (r870rows.h kZoomedEye) against the mesh: the row's up and sights, across the tops of the rear sight and the front post; the
//       eye row (kHeldEyes): its eye's z and the first of the gun within 1 cm of the line ahead of it
//   W1  the palms at rest: every frame of R870_rest.bin, and the other recordings' first frames, within 0.5 and 1 mm of the rows
//   W2  the game's own pump after each of its eight shots with a round after them: its stroke, its pace, its settling against the rows; the game's left palm
//       riding the fore-end within 1 mm; the two empty reloads' open (the stop) and how long it's held; never drawn past the stop; its hull's flight against
//       the row's start velocity under gravity
//   W3  the shell's way in: the game's seven shells up the loading port, every frame from the mouth on within 1.5 mm and 1.5 degrees of the keys' way, the
//       last shown at the last key; the empty reloads' shell laid into the ejection port: at portBase, brought in past portAt
//   K1  the kick: R870_empty.bin's five shots against kick.tsv's recorded row (its first), their first frame's step the data's climb, R870_dry.bin's step
//       twice it, the clip's own turn above the step alike in both; the recoil table's row (src/recoilguns.h) recorded with the row's back
// Usage: pumptest [build folder [src folder]]   (the mesh dumps' folder: build by default; the sources: this program's ..\src by default)

#include <windows.h>
#undef far   // (windows.h's old pointer words: names of this program's own)
#undef near

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "../src/gunprofile.h"
#include "../src/inputrules.h"
#include "../src/pump.h"
#include "../src/r870rows.h"
#include "../src/recoilguns.h"
#include "../src/shaperecipes.h"
#include "../src/shellload.h"
#include "../src/shotgunammo.h"
#include "../src/steer.h"

namespace {

using namespace shotgunammo;

int g_failed = 0, g_counted = 0, g_skipped = 0;

void Check(bool ok, const char* row, const char* what) {
    ++g_counted;
    if (!ok)
        ++g_failed;
    std::printf("%s %s %s\n", ok ? "PASS" : "FAIL", row, what);
}
void Skip(const char* row, const char* what) {
    ++g_skipped;
    std::printf("SKIP %s %s\n", row, what);
}

// ---- The game's count and the mod's look at it (shotgunammotest's stand-in, for a pump) ----
struct Game {
    int loaded = 5, spare = 32, fired = 0, size = 5;
    bool reloading = false;
    int loops = 0, wait = 0;
    bool Shoot() {
        if (loaded < 1)
            return false;
        --loaded;
        ++fired;
        reloading = false;
        return true;
    }
    bool Start() {
        if (reloading || loaded >= size || spare < 1)
            return false;
        reloading = true;
        wait = loaded == 0 ? 8 : 5;
        return true;
    }
    bool Loop() {
        if (!reloading && loaded == 0)
            Start();
        if (!reloading)
            return false;
        if (loaded >= size || spare < 1) {
            reloading = false;
            return false;
        }
        ++loaded;
        --spare;
        ++loops;
        if (loaded >= size || spare < 1)
            reloading = false;
        return true;
    }
    bool Tick() {
        if (!reloading && loaded == 0)
            Start();
        if (!reloading || --wait > 0)
            return false;
        wait = 4;
        return Loop();
    }
};

constexpr unsigned long long kLong = 1000000;
struct Mod {
    State s;
    int capacity = 4;
    int last = -1, hidden = 0, putBacks = 0, lost = 0;
    unsigned long long sinceRise = kLong;
    bool wasAsked = false, fromEmpty = false;
    int thrown = 0, adopted = 0, hulls = 0;
};

CountIn In(const Mod& m, const Game& g, bool asked) {
    CountIn in;
    in.last = m.last, in.raw = g.loaded, in.spare = g.spare, in.hidden = m.hidden, in.asked = asked, in.putBacks = m.putBacks, in.lost = m.lost;
    in.capacity = m.capacity;
    in.fromEmpty = m.fromEmpty;
    in.sinceRise = m.sinceRise;
    return in;
}

CountOut Step(Mod& m, Game& g, bool asked = false, bool canWrite = true) {
    if (asked && !m.wasAsked)
        m.fromEmpty = Total(m.s) == 0;
    const CountOut out = See(m.s, In(m, g, asked));
    const bool wrote = out.write && canWrite;
    if (wrote) {
        g.loaded = out.loaded;
        g.spare = out.spare;
        if (out.putBack)
            ++m.putBacks;
    }
    if (wrote || !out.write)
        m.hidden = out.hidden, m.lost = out.lost;
    if (out.adopted)
        ++m.adopted;
    if (out.rose)
        m.sinceRise = 0;
    m.wasAsked = asked && !out.shot;
    if (!m.wasAsked && m.hidden)
        m.fromEmpty = false;
    m.last = g.loaded;
    if (g.loaded >= 2)
        m.putBacks = 0;
    return out;
}

void Meet(Mod& m, Game& g, int capacity = 4) {
    m = Mod{};
    m.capacity = capacity;
    m.s = FromCountPump(g.loaded);
    Step(m, g);
}
int BellyOf(const Mod& m, const Game& g) {
    return shotgunammo::Belly(m.s, In(m, g, false));
}
int Sum(const Mod& m, const Game& g) {
    return Total(m.s) + g.spare + g.fired + m.thrown;
}
// The hands as ammo.cpp runs them: a look, the move, a look.
Bolt Back(Mod& m, Game& g) {
    Step(m, g);
    const Bolt b = PumpBack(m.s);
    if (b.threw)
        ++m.lost, ++m.thrown;
    if (b.threwHull)
        ++m.hulls;
    Step(m, g);
    return b;
}
Bolt Home(Mod& m, Game& g) {
    Step(m, g);
    const Bolt b = PumpHome(m.s);
    Step(m, g);
    return b;
}
Load Port(Mod& m, Game& g) {
    Step(m, g);
    const Load l = PortLoad(m.s, BellyOf(m, g));
    Step(m, g);
    return l;
}
Load Tube(Mod& m, Game& g) {
    Step(m, g);
    const Load l = LoadTube(m.s, m.capacity, BellyOf(m, g));
    Step(m, g);
    return l;
}
// The trigger through the mod's stop (outOfBattery: the fore-end off home): a shot of the game's only on kFires.
Pull Trigger(Mod& m, Game& g, bool outOfBattery = false) {
    const Pull p = Pulled(m.s, outOfBattery);
    if (p == Pull::kFires) {
        g.Shoot();
        Step(m, g);
    }
    return p;
}

bool PumpStatesOk(const State& s) {
    return s.pump && !s.locked && (!s.open || s.chamber == Chamber::kNone) && (!s.lifted || s.open) &&
           (!s.port || (s.open && s.chamber == Chamber::kNone && !s.lifted)) && !(s.chamber == Chamber::kLive && s.down) && s.tube >= 0;
}

// ---- P: the count's pump rules ----
void P1() {
    State s = FromCountPump(5);
    const bool full = s.pump && s.chamber == Chamber::kLive && s.tube == 4 && !s.open && !s.lifted && !s.down && !s.locked && ActionLocked(s) && Total(s) == 5 &&
                      OnPull(s, false) == Pull::kFires;
    State e = FromCountPump(0);
    const Pull first = Pulled(e, false), second = Pulled(e, false);
    const bool empty = e.chamber == Chamber::kNone && e.tube == 0 && !e.open && !e.locked && first == Pull::kClick && second == Pull::kNothing && !ActionLocked(e);
    Check(full && empty, "P1", "met full: one chambered, 4 in the tube, home and cocked (locked), it fires; met empty: home, never held open, a pull clicks once");
}

void P2() {
    State s = FromCountPump(5);
    const int fired = Fire(s, 1);
    const bool hull = fired == 1 && s.chamber == Chamber::kSpent && s.down && s.tube == 4 && !s.lifted && Total(s) == 4 && !ActionLocked(s);
    const Pull again = Pulled(s, false), third = Pulled(s, false);
    const int twice = Fire(s, 1);  // (the game shooting again with nothing live chambered: no shell of the gun's)
    Check(hull && again == Pull::kNeedsPump && third == Pull::kNeedsPump && twice == 0 && s.chamber == Chamber::kSpent,
          "P2", "a shot: the hull chambered, the hammer down, nothing fed (4 left in the tube); firing again without pumping refused (kNeedsPump), no click");
}

void P3() {
    State s = FromCountPump(5);
    Fire(s, 1);
    const Bolt b = PumpBack(s);
    const bool back = b.moved && b.threwHull && !b.threw && b.lifted && s.open && s.lifted && s.tube == 3 && s.chamber == Chamber::kNone && !s.down && Total(s) == 4;
    const Bolt twice = PumpBack(s);  // (no stroke home since: nothing)
    Check(back && !twice.moved && s.tube == 3 && OnPull(s, false) == Pull::kNothing && OnPull(s, true) == Pull::kNothing && !ActionLocked(s), "P3",
          "the stroke back: the hull thrown out (no shell of the count), one onto the carrier (3 left in the tube), the action open: the trigger does nothing; "
          "back again with no stroke home: nothing");
}

void P4() {
    State s = FromCountPump(5);
    Fire(s, 1);
    PumpBack(s);
    const Bolt h = PumpHome(s);
    const bool home = h.moved && h.fromTube && !h.fromPort && !s.open && !s.lifted && s.chamber == Chamber::kLive && !s.down && s.tube == 3 && Total(s) == 4 &&
                      ActionLocked(s);
    const Bolt twice = PumpHome(s);
    Check(home && !twice.moved && OnPull(s, false) == Pull::kFires && OnPull(s, true) == Pull::kNothing, "P4",
          "home: the carrier's shell chambered, the action closed and locked, it fires (not off home); home again: nothing");
}

void P5() {
    State s = FromCountPump(3);  // one chambered, 2 in the tube
    const Bolt b = PumpBack(s);
    const bool out = b.threw && !b.threwHull && b.lifted && s.tube == 1 && s.chamber == Chamber::kNone && Total(s) == 2;
    PumpHome(s);
    Check(out && s.chamber == Chamber::kLive && s.tube == 1 && Total(s) == 2 && ActionLocked(s), "P5",
          "a double pump: the live shell thrown out (the count's lost one: 3 to 2), the next onto the carrier and chambered at home");
}

void P6() {
    State s = FromCountPump(1);  // one chambered, nothing in the tube
    Fire(s, 1);
    const Bolt b = PumpBack(s);
    const bool noLift = b.threwHull && !b.lifted && s.open && !s.lifted && s.tube == 0;
    // The port: closed refused; open with nothing on the carrier: in (not counted: still a spare one); one there already: taken; none at the belly.
    State closed = FromCountPump(2);
    const Load home = PortLoad(closed, 5);
    State none = s;
    const Load noShell = PortLoad(none, 0);
    const Load in = PortLoad(s, 5);
    const Load again = PortLoad(s, 5);
    const bool portIn = in == Load::kIn && s.port && Total(s) == 0 && again == Load::kTaken;
    State carried = FromCountPump(3);
    PumpBack(carried);  // (a live one thrown out, one onto the carrier)
    const Load onCarrier = PortLoad(carried, 5);
    const Bolt h = PumpHome(s);
    const bool chambered = h.fromPort && !h.fromTube && s.chamber == Chamber::kLive && !s.port && Total(s) == 1;
    // Home on nothing: the chamber empty, cocked: one click.
    State dry = FromCountPump(1);
    Fire(dry, 1);
    PumpBack(dry);
    PumpHome(dry);
    const Pull click = Pulled(dry, false), then = Pulled(dry, false);
    Check(noLift && home == Load::kBoltHome && noShell == Load::kNoShell && portIn && onCarrier == Load::kTaken && chambered && dry.chamber == Chamber::kNone &&
              click == Pull::kClick && then == Pull::kNothing,
          "P6", "the empty tube: the stroke lets nothing out; a shell laid in the open port lies there (not counted) and is chambered at home; the port refused "
          "closed, over the carrier's shell, over another, with none at the belly; home on nothing: one click, then nothing");
}

void P7() {
    State s = FromCountPump(5);  // tube 4 of 4
    const Take full = CanTake(s, 4, 10, 0);
    const Load refused = LoadTube(s, 4, 10);
    Fire(s, 1);
    PumpBack(s);  // (one onto the carrier: tube 3)
    const Load open = LoadTube(s, 4, 10);
    const Take openFull = CanTake(s, 4, 10, 0);  // tube 4 again, the carrier holds one: the port isn't free
    PumpHome(s);
    State e = FromCountPump(1);
    Fire(e, 1);
    PumpBack(e);  // empty tube: the port is free
    State e2 = e;
    e2.tube = 4;
    const Take portFree = CanTake(e2, 4, 10, 0);
    const Load closedLoad = LoadTube(s, 4, 10);  // (closed, tube 4: full)
    Check(full == Take::kFull && refused == Load::kFull && open == Load::kIn && openFull == Take::kFull && portFree == Take::kYes && closedLoad == Load::kFull &&
              s.tube == 4 && s.chamber == Chamber::kLive,
          "P7", "the loading port with the action closed or open (full: refused); a hand may take a shell for the port with the tube full only while it's free");
}

void P8() {
    // The hidden round, a cycle, the trigger's shots, the mouse's, a double pump's lost shell, the game's own empty reload with the action open.
    Game g;
    Mod m;
    Meet(m, g);
    const bool met = g.loaded == 6 && m.hidden == 1;
    const Pull p = Trigger(m, g);
    const bool shot = p == Pull::kFires && g.loaded == 5 && m.s.chamber == Chamber::kSpent && Total(m.s) == 4;
    const Pull refused = Trigger(m, g);
    const bool noShot = refused == Pull::kNeedsPump && g.loaded == 5 && g.fired == 1;
    Back(m, g);
    Home(m, g);
    const bool cycled = m.s.chamber == Chamber::kLive && m.s.tube == 3 && g.loaded == 5;
    // A double pump: a live shell out, lost: the game's count one less, the spare ones as they were.
    const int spareBefore = g.spare;
    Back(m, g);
    Home(m, g);
    const bool lost = m.thrown == 1 && g.loaded == 4 && g.spare == spareBefore && m.lost == 0 && Total(m.s) == 3;
    // The mouse (no stop) with the hull chambered and a shell on the carrier: the carrier's shell, then the tube's.
    Trigger(m, g);  // (a hull)
    Back(m, g);     // (open, one on the carrier, tube 1)
    g.Shoot();      // the mouse
    const CountOut mouse = Step(m, g);
    const bool carrier = mouse.firedTube == 1 && !m.s.lifted && m.s.tube == 1 && m.s.open;
    Home(m, g);
    // Fired to empty by the trigger and the strokes, then X with the action open: the game's own empty reload chambers and closes it.
    while (Total(m.s) > 0) {
        if (Trigger(m, g) != Pull::kFires) {
            Back(m, g);
            Home(m, g);
        }
    }
    Trigger(m, g);
    Back(m, g);  // (the last hull out, the action open, nothing on the carrier)
    const bool openEmpty = m.s.open && Total(m.s) == 0 && g.loaded == 1;
    Step(m, g, true);  // X held: the hidden round out
    g.Start();
    int shells = 0;
    while (shells < 20 && g.Loop()) {
        ++shells;
        Step(m, g, true);
    }
    Step(m, g, false);
    const bool reloaded = !m.s.open && m.s.chamber == Chamber::kLive && m.s.tube == 4 && g.loaded == 6 && m.hidden == 1 && PumpStatesOk(m.s);
    char what[400];
    std::snprintf(what, sizeof(what), "the game's count: met (6), a shot (5, the hull in), refused (no shot), a cycle, a double pump (one lost: %d, spare kept), "
                                      "the mouse takes the carrier's shell, fired dry, X with the action open: %d shells, chambered and closed (%d %d %d %d %d %d %d)",
                  m.thrown, shells, met, shot, noShot, cycled, lost, carrier, openEmpty);
    Check(met && shot && noShot && cycled && lost && carrier && openEmpty && reloaded, "P8", what);
}

void P9() {
    State s = FromCountPump(5);
    Fire(s, 1);
    PumpBack(s);  // hull out, carrier 1, tube 3: Total 4
    State a = s, b = s, c = s;
    Adopt(a, 3);  // the tube first
    Adopt(b, 1);  // the tube gone, the carrier kept
    Adopt(c, 0);  // the carrier gone too
    State live = FromCountPump(2);
    Adopt(live, 0);
    Check(a.tube == 2 && a.lifted && b.tube == 0 && b.lifted && Total(b) == 1 && c.tube == 0 && !c.lifted && Total(c) == 0 && c.open &&
              live.chamber == Chamber::kNone && !live.locked && !live.down && PumpStatesOk(a) && PumpStatesOk(b) && PumpStatesOk(c) && PumpStatesOk(live),
          "P9", "Adopt with a shell on the carrier: the tube first, then the carrier, the chamber last; never held open");
}

void P10() {
    // The M1014 (pump false) as shotgunammotest has it: fed by each shot, held open by the last; the port only held open; the pump's moves do nothing.
    State s = FromCount(2);
    Fire(s, 1);
    const bool fed = s.chamber == Chamber::kLive && s.tube == 0 && !s.locked;
    Fire(s, 1);
    const bool open = s.locked && s.chamber == Chamber::kNone && OnPull(s, false) == Pull::kNothing;
    const Bolt back = PumpBack(s), home = PumpHome(s);
    const Load port = PortLoad(s, 3);
    State m = FromCount(0);
    const bool emptyHeld = m.locked && !m.pump && !ActionLocked(m) && !ActionLocked(s);
    Check(fed && open && !back.moved && !home.moved && port == Load::kIn && s.port && emptyHeld && CanTake(FromCount(5), 4, 9, 0) == Take::kFull, "P10",
          "the M1014's rules untouched: each shot feeds, the last holds it open, the port only held open, the pump's moves do nothing to it");
}

// ---- H: the hand's fore-end (pump.cpp) ----
// A frame with the pistol grip at the origin and the fore-end's hand `dist` from it (the view's space: along -z), the hand at work `side`.
pump::Frame HandFrame(int side, float dist, bool locked = false, bool open = false, bool grip = true) {
    pump::Frame f;
    f.dt = 1.0f / 72.0f;
    f.active = true;
    f.gun = &r870rows::kSlide;
    f.gripHeld = grip;
    f.gunHand = side == 0 ? 1 : 0;
    f.hand[side].on = true;
    f.hand[side].tracked = true;
    f.hand[side].palm[0] = 0.02f, f.hand[side].palm[1] = -0.03f, f.hand[side].palm[2] = -dist;
    // (the hand on the pistol grip, seen too, never working it)
    f.hand[1 - side].on = true;
    f.hand[1 - side].tracked = true;
    f.locked = locked;
    f.open = open;
    return f;
}

struct Seen {
    int taken = 0, back = 0, home = 0, shortStroke = 0, forced = 0, knocks = 0, started = 0, letGo = 0;
    bool outWhileOut = true;  // out of battery whenever it was more than home off
    float most = 0.0f;
    void Add(const pump::Result& r, const pump::Gun& gun) {
        taken += r.taken, back += r.back, home += r.home, shortStroke += r.shortStroke, forced += r.forced, knocks += r.againstLock, started += r.started;
        letGo += r.letGo;
        if (r.pump > gun.home + 1e-4f && !r.outOfBattery)
            outWhileOut = false;
        most = std::fmax(most, r.pump);
    }
};

// The count's action as the hands' moves leave it (as hands.cpp tells ammo.cpp: open from the stroke back, closed from home), for the H rows.
bool g_countOpen = false;
pump::Result Step1(int side, float d, bool locked, bool grip) {
    const pump::Result r = pump::Update(HandFrame(side, d, locked, g_countOpen, grip));
    if (r.back)
        g_countOpen = true;
    if (r.home || r.closedByCount)
        g_countOpen = false;
    return r;
}
// Moves the hand from `from` to `to` (its distance from the grip) over `frames`; the last result.
pump::Result Move(Seen& seen, int side, float from, float to, int frames, bool locked = false, bool grip = true) {
    pump::Result r;
    for (int i = 1; i <= frames; ++i) {
        const float d = from + (to - from) * static_cast<float>(i) / static_cast<float>(frames);
        r = Step1(side, d, locked, grip);
        seen.Add(r, r870rows::kSlide);
    }
    return r;
}
void Fresh() {
    pump::Clear();
    g_countOpen = false;
}
// Taken `d` from the grip and held still while the hand settles on the fore-end (pump.cpp's first 0.25 s of a hold: nothing the hand does moves it), as
// a hand takes it; the take's frame.
pump::Result TakeHold(int side, float d, bool locked, bool grip) {
    const pump::Result first = Step1(side, d, locked, grip);
    for (int i = 0; i < 20; ++i)
        Step1(side, d, locked, grip);
    return first;
}

void H1() {
    Fresh();
    Seen seen;
    const pump::Result first = TakeHold(0, 0.45f, false, true);
    seen.Add(first, r870rows::kSlide);
    const pump::Result back = Move(seen, 0, 0.45f, 0.45f - 0.075f, 12);  // 7.5 cm: past backAt (7.1)
    const bool atBack = seen.back == 1 && back.pump > 0.074f && back.outOfBattery && seen.started == 1;
    const pump::Result home = Move(seen, 0, 0.45f - 0.075f, 0.45f, 12);
    char what[300];
    std::snprintf(what, sizeof(what), "the left hand's full stroke (%d taken): out of battery past 1.2 cm, the stroke made once at 7.1 cm (%d), home once (%d), "
                                      "out of battery whenever off home (%d), drawn home %.4f", seen.taken, seen.back, seen.home, seen.outWhileOut, home.pump);
    Check(first.taken && first.side == 0 && atBack && seen.home == 1 && seen.shortStroke == 0 && seen.outWhileOut && !home.outOfBattery && home.side == 0, "H1", what);
}

void H2() {
    Fresh();
    Seen seen;
    TakeHold(0, 0.45f, false, true);
    Move(seen, 0, 0.45f, 0.40f, 10);
    const pump::Result r = Move(seen, 0, 0.40f, 0.45f, 10);
    Check(seen.back == 0 && seen.home == 0 && seen.shortStroke == 1 && seen.started == 1 && seen.outWhileOut && !r.outOfBattery && seen.most > 0.049f, "H2",
          "a short stroke (5 cm and back): no stroke made, out of battery while out, home again as a short stroke");
}

void H3() {
    Fresh();
    Seen seen;
    TakeHold(0, 0.45f, true, true);
    const pump::Result held = Move(seen, 0, 0.45f, 0.45f - 0.04f, 8, true);  // 4 cm at 0.36 m/s: short of the lock's 4.5
    const bool stays = held.pump == 0.0f && !held.outOfBattery && seen.knocks == 1 && seen.forced == 0;
    Move(seen, 0, 0.41f, 0.45f, 6, true);  // back to rest
    for (int i = 0; i < 36; ++i)
        Step1(0, 0.45f, true, true);
    const pump::Result slow = Move(seen, 0, 0.45f, 0.45f - 0.07f, 72, true);  // 7 cm over a second (0.07 m/s): a drift, however far
    const bool drift = slow.pump == 0.0f && !slow.outOfBattery && seen.forced == 0;
    Move(seen, 0, 0.38f, 0.45f, 20, true);
    for (int i = 0; i < 72; ++i)
        Step1(0, 0.45f, true, true);
    const pump::Result pulled = Move(seen, 0, 0.45f, 0.45f - 0.06f, 6, true);  // 6 cm at 0.72 m/s: a yank past it
    const bool opened = seen.forced == 1 && pulled.pump > 0.05f;  // (the hand's whole way taken up, not its last 1.5 cm)
    // Then the fore-end follows the hand: a stroke from there (the count still closed and cocked till its stroke back).
    const pump::Result back = Move(seen, 0, 0.39f, 0.45f - 0.075f, 4, true);
    const pump::Result home = Move(seen, 0, 0.375f, 0.45f, 12, false);
    char what[360];
    std::snprintf(what, sizeof(what), "locked: home under a quick 4 cm pull (one knock: %d), and under a slow 7 cm one (%d); opened by a quick 6 cm pull (%d, drawn "
                                      "%.3f: the hand's whole way), then the double pump's stroke (%d back, %d home, drawn %.3f at its back)",
                  seen.knocks, drift, seen.forced, pulled.pump, seen.back, seen.home, back.pump);
    Check(stays && drift && opened && seen.back == 1 && seen.home == 1 && back.pump > 0.07f && !home.outOfBattery, "H3", what);
}

void H4() {
    Fresh();
    Seen seen;
    // The lefty: the gun in the left hand (gunHand 0), the right on the fore-end.
    const pump::Result first = TakeHold(1, 0.45f, false, true);
    seen.Add(first, r870rows::kSlide);
    Move(seen, 1, 0.45f, 0.375f, 12);
    const pump::Result home = Move(seen, 1, 0.375f, 0.45f, 12);
    const bool lefty = first.taken && first.side == 1 && seen.back == 1 && seen.home == 1 && home.side == 1;
    // The hand on the pistol grip moving does nothing: the left holds the pistol grip ("on" the gun), the right holds nothing.
    Fresh();
    pump::Frame f = HandFrame(0, 0.45f);
    f.gunHand = 0;
    f.hand[1].on = false;
    pump::Result none = pump::Update(f);
    for (int i = 0; i < 10; ++i) {
        f.hand[0].palm[2] += 0.01f;
        none = pump::Update(f);
    }
    Check(lefty && none.side < 0 && none.pump == 0.0f, "H4", "either hand: the lefty's right works it (a full stroke); the hand on the pistol grip never does");
}

void H5() {
    Fresh();
    Seen seen;
    TakeHold(0, 0.45f, false, false);
    const pump::Result r = Move(seen, 0, 0.45f, 0.35f, 12, false, false);
    Check(r.pump == 0.0f && seen.back == 0 && r.side == 0, "H5", "held by its front alone (no hand on the pistol grip): nothing to work it against, it stays home");
}

void H6() {
    Fresh();
    Seen seen;
    TakeHold(0, 0.45f, false, true);
    Move(seen, 0, 0.45f, 0.41f, 8);  // 4 cm back
    pump::Frame f = HandFrame(0, 0.30f);
    f.hand[0].on = false;  // let go of (the hand goes elsewhere)
    const pump::Result left = pump::Update(f);
    // Taken again 20 cm from the grip: it goes on from 4 cm.
    TakeHold(0, 0.20f, false, true);
    const pump::Result on = Move(seen, 0, 0.20f, 0.20f - 0.035f, 8);
    Check(left.letGo && left.side < 0 && std::fabs(left.pump - 0.04f) < 1e-3f && left.outOfBattery && seen.back == 1 && std::fabs(on.pump - 0.075f) < 1e-3f, "H6",
          "let go of 4 cm back: it stays there, out of battery; taken again elsewhere, it goes on from there (to 7.5 cm: the stroke made)");
}

void H7() {
    Fresh();
    Seen seen;
    TakeHold(0, 0.45f, false, true);
    const pump::Result stop = Move(seen, 0, 0.45f, 0.33f, 12);  // 12 cm: past its 7.54 stop
    const pump::Result fwd = Move(seen, 0, 0.33f, 0.34f, 4);    // 1 cm forward: 1 cm off the stop at once
    Fresh();
    TakeHold(0, 0.45f, false, true);
    Seen past;
    Move(past, 0, 0.45f, 0.48f, 6);                               // pushed 3 cm past home
    const pump::Result back = Move(past, 0, 0.48f, 0.45f, 6);     // the hand settling 3 cm back (0.36 m/s): still home (before: out 3 cm at once)
    const pump::Result stroke = Move(past, 0, 0.45f, 0.375f, 12); // then a stroke from there: made
    char what[300];
    std::snprintf(what, sizeof(what), "the stop at %.4f, 1 cm forward from past it: %.4f; pushed 3 cm past home and the hand settling 3 cm back: %.4f (home), "
                                      "a stroke from there made (%d)",
                  stop.pump, fwd.pump, back.pump, past.back);
    Check(std::fabs(stop.pump - r870rows::kSlide.travel) < 1e-4f && std::fabs(fwd.pump - (r870rows::kSlide.travel - 0.01f)) < 1e-3f && back.pump == 0.0f &&
              !back.outOfBattery && past.back == 1 && stroke.pump > 0.07f,
          "H7", what);
}

void H8() {
    Fresh();
    Seen seen;
    TakeHold(0, 0.45f, false, true);
    Move(seen, 0, 0.45f, 0.37f, 10);  // the stroke made (the count open from it)
    // The game's own reload: the hand works nothing; then the count closes the action by itself (its own empty reload).
    pump::Frame f = HandFrame(0, 0.37f, false, true);
    pump::Update(f), pump::Update(f), pump::Update(f);
    f.gameReload = true;
    const pump::Result asked = pump::Update(f);
    f.open = false;
    const pump::Result closed = pump::Update(f);
    Check(seen.back == 1 && asked.side < 0 && closed.closedByCount && closed.pump == 0.0f && !closed.outOfBattery, "H8",
          "the game's own reload asked for: the hand works nothing; the count closing the action (its own empty reload) brings the fore-end home");
}

void H9() {
    Fresh();
    Seen seen;
    TakeHold(0, 0.45f, false, true);
    Move(seen, 0, 0.45f, 0.375f, 10);                         // 7.5 cm: the stroke made, short of the 7.54 stop
    Move(seen, 0, 0.375f, 0.4375f, 10);                       // to 1.25 cm off home: still out
    const pump::Result r = Step1(0, 0.4385f, false, true);    // within 1.2: home, drawn easing in
    const pump::Result next = Step1(0, 0.4385f, false, true);
    const pump::Gun& k = r870rows::kSlide;
    // (The stop the game's own furthest, its empty reload's open; its pump's stroke short of it and past the made point.)
    const bool order = k.travel > k.backAt && k.backAt > k.unlock && k.unlock > k.home && k.home > 0.0f && k.travel == r870rows::kGameOpen &&
                       r870rows::kGameStroke > k.backAt && r870rows::kGameStroke < k.travel;
    // The palms, the game's at rest on it (R870_rest.bin; W1 holds them to the recordings): the right on the pistol grip (under the receiver, behind the
    // trigger), the left on the fore-end (inside its length, within its width). Either hand: gunprofile's profile of it mirrors both across x = 0 (the left
    // hand on the grip from its left side, the right on the fore-end), each the game's own place on the gun.
    const float* right = r870rows::kRightPalm;
    const float* left = r870rows::kLeftPalm;
    const bool onGrip = right[2] > 0.22f && right[2] < 0.32f && right[1] < 0.0f && right[1] > -0.06f && right[2] > r870rows::kTriggerRest[2] && right[0] < 0.0f;
    const bool onFore = left[2] > r870rows::kFrontFrom + 0.02f && left[2] < r870rows::kFrontTo - 0.02f && std::fabs(left[0]) < 0.0234f;
    static const loose::Spec kSpec{"r870"};
    gunprofile::In in;
    in.held = true;
    in.heldId = r870rows::kBody;
    in.heldShape = r870rows::kShape;
    std::memcpy(in.launcherGrip, right, sizeof(in.launcherGrip));
    std::memcpy(in.launcherFront, left, sizeof(in.launcherFront));
    in.launcherUp = r870rows::kUp;
    in.body = &kSpec;
    in.bodyMin[0] = in.bodyMin[1] = in.bodyMin[2] = -0.1f;
    in.bodyMax[0] = in.bodyMax[1] = in.bodyMax[2] = 1.0f;
    const gunprofile::Profile p = gunprofile::Make(in);
    bool either = p.pose == gunprofile::Pose::kLauncher && p.id == r870rows::kBody && std::strcmp(p.name, "870 MCS") == 0 && p.up == r870rows::kUp;
    for (int i = 0; i < 3; ++i)
        either = either && p.anchor[1][i] == right[i] && p.support[0][i] == left[i] && p.anchor[0][i] == (i == 0 ? -right[i] : right[i]) &&
                 p.support[1][i] == (i == 0 ? -left[i] : left[i]);
    char what[400];
    std::snprintf(what, sizeof(what), "its last bit home by itself as drawn (0.5 m/s: 1.2 cm in 24 ms), in battery at once; travel (the game's stop %.4f) > the game's stroke "
                                      "%.4f > backAt > unlock > home > 0 (%d); the palms the game's: the right on the grip at z %.3f (%d), the left on the fore-end at z "
                                      "%.3f (%d); either hand mirrored by the profile (%d)",
                  k.travel, r870rows::kGameStroke, order, right[2], onGrip, left[2], onFore, either);
    Check(r.home && r.pump > 0.0f && r.pump < 0.0121f && next.pump < r.pump && !r.outOfBattery && order && onGrip && onFore && either, "H9", what);
}

// ---- H10-H14: the two hands' steer with the hand on the fore-end (pump.h Slide, as hands.cpp's LauncherSupport and GiveSteer feed steer.h) ----
// The gun as the pistol grip's hand alone holds it: its model space is the view's here (that hand's own turn none), the grip and that hand's palm at
// the origin, the gun along +z. The hand on the fore-end at p; its hold point h, where its palm was on the gun when it took hold (a hand on a controller
// is off the gun's line by a few centimetres: the glove goes onto the game's own hold, the hand stays where it is). Each frame as hands.cpp runs it:
// the pump's module on the hands' distance (TubeByHand), then the steer's input as GiveSteer makes it (from the grip to the hold point, slid to the
// hand's distance by Slide, or fixed as a rifle's; to the real hand) and steer.h's Update (the body's hands-together distance, 3 cm). Never kept (no
// coast): the steer is the hands' all the while.
float Len3(const float* v) {
    return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}
struct SteerRun {
    bool slide = true;        // the hold point slid by pump::Slide (hands.cpp now); false: fixed where the palm took hold, as a rifle's
    bool gameReload = false;  // the game's own reload running (pump::Frame's)
    bool lockedRun = false;   // the count closed and cocked whenever its action is closed (a shot or a click would uncock it: none here)
    steer::State state;
    float h[3] = {};
    bool countOpen = false;
    steer::Quat start;
    float most = 0.0f, end = 0.0f;  // degrees: the turn's furthest from start, and at the last frame
    float weight = 0.0f;            // the steer's weight at the last frame
    float off = 0.0f;               // degrees: the hold point as the steer turns it, from the hand's line, at the last frame (0: the hand on its place)
    int backs = 0, homes = 0, forced = 0, closed = 0;
    pump::Result Frame(const float* p, bool on = true, bool taken = false) {
        pump::Frame f;
        f.dt = 1.0f / 72.0f;
        f.active = true;
        f.gun = &r870rows::kSlide;
        f.gripHeld = true;
        f.gunHand = 1;
        f.hand[0].on = on;
        f.hand[0].tracked = true;
        std::memcpy(f.hand[0].palm, p, sizeof(f.hand[0].palm));
        f.hand[1].on = f.hand[1].tracked = true;
        f.open = countOpen;
        f.locked = lockedRun && !countOpen;
        f.gameReload = gameReload;
        const pump::Result r = pump::Update(f);
        backs += r.back, homes += r.home, forced += r.forced, closed += r.closedByCount;
        if (r.back)
            countOpen = true;
        if (r.home || r.closedByCount)
            countOpen = false;
        if (!on) {
            state = steer::State{};  // (let go of: no steer; the next take eases in from none)
            return r;
        }
        if (taken)
            std::memcpy(h, p, sizeof(h));
        float model[3] = {h[0], h[1], h[2]};
        if (slide)
            pump::Slide(model, Len3(p));
        steer::Input in;
        in.holding = true;
        in.dt = 1.0f / 72.0f;
        in.together = 0.03f;
        in.apart = Len3(p);
        const float lm = Len3(model);
        in.lineOk = lm > 0.05f && in.apart > 0.001f;
        for (int i = 0; i < 3; ++i)
            in.from[i] = model[i] / lm, in.to[i] = p[i] / in.apart;
        const steer::Output out = steer::Update(in, state);
        end = steer::AngleOf(steer::Mul(steer::Conjugate(start), out.turn)) / steer::kDegree;
        most = std::fmax(most, end);
        weight = out.weight;
        // (The hold point's line turned by the steer: q v q*.)
        const steer::Quat v{in.from[0], in.from[1], in.from[2], 0.0f};
        const steer::Quat turned = steer::Mul(steer::Mul(out.turn, v), steer::Conjugate(out.turn));
        const float t[3] = {turned.x, turned.y, turned.z};
        off = Between(t, in.to);
        return r;
    }
    // The angle (degrees) between two lines from the grip.
    static float Between(const float* a, const float* b) {
        const float c = (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) / (Len3(a) * Len3(b));
        return std::acos(std::fmax(-1.0f, std::fmin(1.0f, c))) / steer::kDegree;
    }
    // The hand still at p for n frames, then the turn there is the start.
    void Settle(const float* p, int n) {
        for (int i = 0; i < n; ++i)
            Frame(p);
        start = steer::Slerp(steer::Quat{}, state.steer, state.weight);
        most = end = 0.0f;
    }
    // From the hold point back along the gun's line `back` metres over 0.4 s, held 0.1 s, home over 0.3 s, then 0.3 s still.
    void Stroke(float back) {
        float p[3];
        auto at = [&](float s) { p[0] = h[0], p[1] = h[1], p[2] = h[2] - s; };
        for (int i = 1; i <= 29; ++i)
            at(back * static_cast<float>(i) / 29.0f), Frame(p);
        for (int i = 0; i < 7; ++i)
            Frame(p);
        for (int i = 1; i <= 22; ++i)
            at(back * (1.0f - static_cast<float>(i) / 22.0f)), Frame(p);
        for (int i = 0; i < 22; ++i)
            Frame(p);
    }
};
SteerRun SteerStroke(const float* hold, float back, bool slide) {
    pump::Clear();
    SteerRun run;
    run.slide = slide;
    run.Frame(hold, true, true);
    run.Settle(hold, 30);
    run.Stroke(back);
    return run;
}
void H10() {
    // A hold as the owner's on the M416 (hands 9 to 11 cm apart in his gun pose: steer.h's notes), a little longer for the shotgun: 16.4 cm, 6.7 cm off
    // the gun's line; and a long one (35 cm, 4.5 cm off). Each stroke drawn along the gun's line, its place by the hands' distance (the stroke made).
    const float close[3] = {0.03f, -0.06f, 0.15f}, far[3] = {0.02f, -0.04f, 0.35f};
    const SteerRun closeOld = SteerStroke(close, 0.09f, false), closeNew = SteerStroke(close, 0.09f, true);
    const SteerRun farOld = SteerStroke(far, 0.075f, false), farNew = SteerStroke(far, 0.075f, true);
    const bool strokes = closeOld.backs == 1 && closeOld.homes == 1 && closeNew.backs == 1 && closeNew.homes == 1 && farOld.backs == 1 && farNew.backs == 1 &&
                         farNew.homes == 1;
    // The hand steering it through a stroke: drawn back 9 cm, then 3 cm across the gun: the gun turns with it till the hand is on its place on the
    // fore-end again (its offset across the gun at its distance along it), fully steered (the first round kept the steer as it was all the while the
    // fore-end was off home: the gun turned none, the hand 20 degrees off its place).
    pump::Clear();
    SteerRun aim;
    aim.Frame(close, true, true);
    aim.Settle(close, 30);
    float p[3] = {close[0], close[1], close[2]};
    for (int i = 1; i <= 29; ++i)
        p[2] = close[2] - 0.09f * static_cast<float>(i) / 29.0f, aim.Frame(p);
    aim.Settle(p, 4);
    for (int i = 1; i <= 10; ++i)
        p[0] = close[0] + 0.03f * static_cast<float>(i) / 10.0f, aim.Frame(p);
    for (int i = 0; i < 10; ++i)
        aim.Frame(p);
    const bool follows = aim.end > 15.0f && aim.off < 0.05f && aim.weight > 0.99f && aim.backs == 1;
    char what[500];
    std::snprintf(what, sizeof(what), "the steer through a full stroke, the hands 16 cm apart: the gun turned %.1f degrees with the hold point fixed (%.2f at its "
                                      "end), %.3f with it slid (%.3f at its end); 35 cm apart: %.1f fixed, %.3f slid (each stroke made once and home: %d); "
                                      "drawn back 9 cm, the hand 3 cm across: the gun turned %.1f degrees with it, the hand %.3f off its place (steered at %.2f)",
                  closeOld.most, closeOld.end, closeNew.most, closeNew.end, farOld.most, farNew.most, strokes, aim.end, aim.off, aim.weight);
    Check(strokes && closeOld.most > 15.0f && farOld.most > 1.0f && closeNew.most < 0.05f && closeNew.end < 0.01f && farNew.most < 0.05f &&
              farNew.end < 0.01f && follows,
          "H10", what);
}

void H11() {
    // The action left open (a stroke back, let go of 9 cm back), then taken again where the hand is (as the owner did at 02:20:23, on a fore-end left
    // 57 mm back) and pushed home: the steer eases in to all of it as on any take (it was kept at its first frame's 28% for 5 s), the hand's aim across
    // the gun followed, and the push home turns nothing.
    auto run = [](bool slide) {
        pump::Clear();
        SteerRun r;
        r.slide = slide;
        const float first[3] = {0.03f, -0.06f, 0.15f};
        r.Frame(first, true, true);
        for (int i = 0; i < 20; ++i)
            r.Frame(first);  // (the hand settling on it: pump.cpp's first 0.25 s of a hold)
        float p[3] = {first[0], first[1], first[2]};
        for (int i = 1; i <= 29; ++i)
            p[2] = first[2] - 0.09f * static_cast<float>(i) / 29.0f, r.Frame(p);
        for (int i = 0; i < 10; ++i)
            r.Frame(p, false);  // let go of: the fore-end stays back, the action open
        const float left = pump::Drawn();
        r.Frame(p, true, true);  // taken again there
        float eased = 0.0f;
        for (int i = 0; i < 18; ++i)
            r.Frame(p), eased = r.weight;
        r.start = steer::Slerp(steer::Quat{}, r.state.steer, r.state.weight);
        r.most = r.end = 0.0f;
        const float from = p[2];
        for (int i = 1; i <= 40 && r.homes == 0; ++i)
            p[2] = from + 0.12f * static_cast<float>(i) / 40.0f, r.Frame(p);
        for (int i = 0; i < 30; ++i)
            r.Frame(p);  // still, at home
        return std::make_tuple(r, left, eased);
    };
    const auto [before, leftBefore, easedBefore] = run(false);
    const auto [after, leftAfter, easedAfter] = run(true);
    char what[300];
    std::snprintf(what, sizeof(what), "taken again with the action open (%.1f cm back): steered at %.2f a quarter second on; pushed home, the gun turned %.1f "
                                      "degrees with the hold point fixed, %.3f slid",
                  leftAfter * 100.0f, easedAfter, before.end, after.end);
    Check(before.backs == 1 && before.homes == 1 && after.backs == 1 && after.homes == 1 && leftBefore == leftAfter && leftAfter > r870rows::kSlide.backAt &&
              easedAfter > 0.99f && before.end > 10.0f && after.most < 0.05f,
          "H11", what);
}

void H12() {
    // Slide's arithmetic: at the take nothing moves; the hand nearer the grip, the hold point at its distance along the gun, its offset across kept (bit
    // for bit); a hand nearer than its offset keeps kSlideLeast along; a number not finite, a hold point not ahead of the grip, the hands 2 m apart or
    // more or none: nothing, bit for bit.
    const float hold[3] = {0.03f, -0.06f, 0.15f};
    float atTake[3] = {hold[0], hold[1], hold[2]};
    pump::Slide(atTake, Len3(hold));
    float nearer[3] = {hold[0], hold[1], hold[2]};
    pump::Slide(nearer, 0.10f);  // 6.4 cm nearer
    const float wantZ = std::sqrt(0.10f * 0.10f - hold[0] * hold[0] - hold[1] * hold[1]);
    float tight[3] = {hold[0], hold[1], hold[2]};
    pump::Slide(tight, 0.05f);  // nearer than its 6.7 cm across
    float bad[6][3];
    const float apart[6] = {std::nanf(""), 0.0f, -0.1f, 2.0f, 0.3f, 0.3f};
    for (int k = 0; k < 6; ++k)
        std::memcpy(bad[k], hold, sizeof(hold));
    bad[4][2] = -0.05f;          // a hold point behind the grip
    bad[5][0] = std::nanf("");   // a hold point not finite
    bool untouched = true;
    for (int k = 0; k < 6; ++k) {
        float before[3];
        std::memcpy(before, bad[k], sizeof(before));
        pump::Slide(bad[k], apart[k]);
        untouched = untouched && std::memcmp(before, bad[k], sizeof(before)) == 0;
    }
    bool exact = true;
    uint32_t seed = 12345;
    auto rnd = [&]() {
        seed = seed * 1664525u + 1013904223u;
        return static_cast<float>(seed >> 8) / 16777216.0f;
    };
    for (int i = 0; i < 100000; ++i) {
        float m[3] = {(rnd() - 0.5f) * 0.2f, (rnd() - 0.5f) * 0.2f, 0.05f + rnd() * 0.5f};
        const float x = m[0], y = m[1], d = 0.03f + rnd() * 0.6f;
        pump::Slide(m, d);
        const float across = std::sqrt(x * x + y * y);
        exact = exact && m[0] == x && m[1] == y && (d * d - across * across < pump::kSlideLeast * pump::kSlideLeast ? m[2] == pump::kSlideLeast
                                                                                                                 : std::fabs(Len3(m) - d) < 2e-6f);
    }
    char what[400];
    std::snprintf(what, sizeof(what), "Slide: at the take the hold point moves %.2g m; 6.4 cm nearer its z %.4f (want %.4f), its offset across kept; nearer than "
                                      "its offset across: z %.3f; a number not finite, a hold point behind the grip, the hands 0, under 0 or 2 m apart: "
                                      "untouched (%d); 100000 random holds and distances: the hold point at the hand's distance, its offset kept (%d)",
                  std::fabs(atTake[2] - hold[2]), nearer[2], wantZ, tight[2], untouched, exact);
    Check(std::fabs(atTake[2] - hold[2]) < 1e-6f && atTake[0] == hold[0] && atTake[1] == hold[1] && std::fabs(nearer[2] - wantZ) < 1e-6f &&
              nearer[0] == hold[0] && tight[2] == pump::kSlideLeast && untouched && exact,
          "H12", what);
}

// H13: the steer through the game's own reload (X held), in hands.cpp's order: the hand draws the fore-end back on an empty gun (the hull out, the tube
// empty), holds it there, X is held (the game's reload runs: the module stands the hand aside), the game's own empty reload closes the action (the count's
// open goes, the fore-end home by itself), X let go, the hand comes home. The hold point fixed turned the gun 24 degrees through it; slid, nothing.
SteerRun ReloadRun(bool slide) {
    pump::Clear();
    SteerRun run;
    run.slide = slide;
    const float close[3] = {0.03f, -0.06f, 0.15f};
    run.Frame(close, true, true);
    run.Settle(close, 30);
    float p[3] = {close[0], close[1], close[2]};
    for (int i = 1; i <= 29; ++i)
        p[2] = close[2] - 0.09f * static_cast<float>(i) / 29.0f, run.Frame(p);
    for (int i = 0; i < 14; ++i)
        run.Frame(p);  // held back
    run.gameReload = true;
    for (int i = 0; i < 144; ++i)
        run.Frame(p);  // 2 s of its reload, the hand still
    run.countOpen = false;  // (its empty reload closes the action)
    for (int i = 0; i < 72; ++i)
        run.Frame(p);  // 1 s more
    run.gameReload = false;
    for (int i = 0; i < 14; ++i)
        run.Frame(p);
    for (int i = 1; i <= 22; ++i)
        p[2] = close[2] - 0.09f * (1.0f - static_cast<float>(i) / 22.0f), run.Frame(p);  // the hand home over 0.3 s
    for (int i = 0; i < 30; ++i)
        run.Frame(p);
    return run;
}
void H13() {
    const SteerRun fixed = ReloadRun(false), slid = ReloadRun(true);
    char what[300];
    std::snprintf(what, sizeof(what), "the fore-end held back through the game's own reload, its empty reload closing the action, the hand home after: the gun "
                                      "turned %.1f degrees with the hold point fixed, %.3f slid (%.3f at the end; the action closed by the count: %d)",
                  fixed.most, slid.most, slid.end, slid.closed);
    Check(fixed.backs == 1 && slid.backs == 1 && slid.closed == 1 && fixed.closed == 1 && fixed.most > 15.0f && slid.most < 0.05f && slid.end < 0.01f, "H13",
          what);
}

// H14: the steer while the hand pulls against the locked action (a hand on a controller off the gun's line; the hands 25 cm apart, room for the lock's
// 4.5 cm and a whole stroke after it): a pull short of the lock and back, then a quick one past it and a double pump's stroke, home, and the hand back
// where it rested. Fixed, the gun turned with each pull; slid, nothing.
SteerRun LockRun(bool slide) {
    pump::Clear();
    SteerRun run;
    run.slide = slide;
    run.lockedRun = true;
    const float hold[3] = {0.03f, -0.06f, 0.24f};
    run.Frame(hold, true, true);
    run.Settle(hold, 30);
    float p[3] = {hold[0], hold[1], hold[2]};
    auto to = [&](float back, int frames) {
        const float from = hold[2] - p[2];
        for (int i = 1; i <= frames; ++i)
            p[2] = hold[2] - (from + (back - from) * static_cast<float>(i) / static_cast<float>(frames)), run.Frame(p);
    };
    to(0.03f, 10), to(0.0f, 10);   // 3 cm against the lock, back to rest
    to(0.12f, 20), to(0.0f, 30);   // past the lock (0.43 m/s) and a whole stroke (the double pump), home, the hand back to rest
    for (int i = 0; i < 30; ++i)
        run.Frame(p);
    return run;
}
void H14() {
    const SteerRun fixed = LockRun(false), slid = LockRun(true);
    char what[300];
    std::snprintf(what, sizeof(what), "a pull against the lock and back, then one past it, a double pump's stroke and home: the gun turned %.2f degrees with the "
                                      "hold point fixed, %.3f slid (%.3f at the end); opened by the pull %d, the stroke made %d and home %d",
                  fixed.most, slid.most, slid.end, slid.forced, slid.backs, slid.homes);
    Check(fixed.forced == 1 && slid.forced == 1 && slid.backs == 1 && slid.homes == 1 && fixed.most > 1.5f && slid.most < 0.05f && slid.end < 0.01f, "H14",
          what);
}

// H15: the pump only when meant (the owner's first try, 2026-12-03: "it pumps when it's not intentional"; a live shell thrown out at 02:20:29): the
// detent holds the fore-end home against a drift, a push home's overshoot settling back, the hand settling on a take, and the hand's bounce off a push
// home on the locked action; a deliberate stroke is as long as before.
void H15() {
    // (a) The action free (after a shot): the hand drifting 4 cm toward the grip over 2 s, then 3 cm more over half a second (0.06 m/s: its pull past
    // the break's 3 cm, too slow for one): home, in battery.
    Fresh();
    Seen a;
    TakeHold(0, 0.45f, false, true);
    Move(a, 0, 0.45f, 0.41f, 144);
    const pump::Result drift = Move(a, 0, 0.41f, 0.38f, 36);
    const bool drifted = drift.pump == 0.0f && !drift.outOfBattery && a.started == 0;
    // (b) A push home's overshoot: a stroke back, pushed home (closed and cocked from there, as the count has it) and 7 cm on at 0.6 m/s, the hand
    // settling back 6 cm at 0.4 m/s and resting: home once, never off again (before: the lock's 2.5 cm and the rest of it a stroke).
    Fresh();
    Seen b, b2;
    TakeHold(0, 0.45f, false, true);
    Move(b, 0, 0.45f, 0.375f, 12);
    Move(b, 0, 0.375f, 0.44f, 8);
    Move(b2, 0, 0.44f, 0.51f, 8, true);
    Move(b2, 0, 0.51f, 0.45f, 11, true);
    const pump::Result rested = Move(b2, 0, 0.45f, 0.45f, 36, true);
    const bool overshoot = b.back == 1 && b.home == 1 && b2.started == 0 && b2.forced == 0 && rested.pump == 0.0f && !rested.outOfBattery;
    // (c) The locked action, as at 02:20:29: a stroke home (closed and cocked from there), the hand on 6 cm past home, then back 14 cm at 1 m/s within
    // 0.3 s of home: home, nothing opened (before: the lock pulled open by its first 2.5 cm and a whole stroke, a live shell thrown out). Half a second
    // later a deliberate yank (9 cm at 0.7 m/s) opens it: the double pump's stroke made.
    Fresh();
    Seen c, bounce, yank;
    TakeHold(0, 0.45f, false, true);
    Move(c, 0, 0.45f, 0.375f, 12);
    Move(c, 0, 0.375f, 0.44f, 8);
    Move(bounce, 0, 0.44f, 0.50f, 5, true);
    const pump::Result bounced = Move(bounce, 0, 0.50f, 0.36f, 10, true);
    for (int i = 0; i < 36; ++i)
        Step1(0, 0.36f, true, true);
    Move(yank, 0, 0.36f, 0.27f, 9, true);
    const bool locked = c.back == 1 && c.home == 1 && bounce.started == 0 && bounce.forced == 0 && bounced.pump == 0.0f && yank.forced == 1 && yank.back == 1;
    // (d) The hand settling on a take: taken 12 cm further out than it comes to rest and brought in at 0.6 m/s (0.2 s), the action free and locked:
    // home, nothing moved.
    bool takes[2] = {};
    for (int l = 0; l < 2; ++l) {
        Fresh();
        Seen d;
        d.Add(Step1(0, 0.57f, l == 1, true), r870rows::kSlide);
        Move(d, 0, 0.57f, 0.45f, 14, l == 1);
        const pump::Result r = Move(d, 0, 0.45f, 0.45f, 36, l == 1);
        takes[l] = d.started == 0 && d.forced == 0 && r.pump == 0.0f;
    }
    // (e) A deliberate stroke as long as before: from rest at 0.45 m/s, not made with the hand 6.9 cm nearer, made by 7.3 (the break's 3 cm taken up:
    // the stroke at the mesh's 7.06 and the rest's millimetre of follow).
    Fresh();
    Seen e;
    TakeHold(0, 0.45f, false, true);
    const pump::Result at69 = Move(e, 0, 0.45f, 0.45f - 0.069f, 11);
    const bool notYet = e.back == 0 && at69.place > 0.065f;
    Move(e, 0, 0.45f - 0.069f, 0.45f - 0.073f, 1);
    char what[500];
    std::snprintf(what, sizeof(what), "held home: a drift of 7 cm, its last 3 at 0.06 m/s (%d); a push home 6 cm past and the hand settling back (%d); the locked "
                                      "action and the hand's bounce 14 cm back at 1 m/s within 0.3 s of home, then a deliberate yank opens it (%d); the hand "
                                      "settling 12 cm on a take, free (%d) and locked (%d); a deliberate stroke not made at 6.9 cm (%d, the fore-end at %.4f), "
                                      "made by 7.3 (%d)",
                  drifted, overshoot, locked, takes[0], takes[1], notYet, at69.place, e.back);
    Check(drifted && overshoot && locked && takes[0] && takes[1] && notYet && e.back == 1, "H15", what);
}

// H16: the review of 2026-12-03. The locked action's rest never goes past the hand's place on the fore-end home, and a hand gone on past it has its way
// back taken by the rest till it's still on its place again; a take settles only a hand still coming onto the fore-end, and lets it close the action.
void H16() {
    // Pushed home after a stroke (closed and cocked from the home frame on, as the count has it), the hand going on `on` m past at 0.6 m/s, kept there
    // `kept` s, then back `back` m at `speed`, then still half a second: whether it stayed home (nothing started, nothing opened), then whether a
    // deliberate yank (9 cm at 0.7 m/s) from there opens it and makes the double pump's stroke.
    auto bounce = [](float on, float kept, float back, float speed, bool& yanked) {
        Fresh();
        Seen s, after, yank;
        TakeHold(0, 0.45f, false, true);
        Move(s, 0, 0.45f, 0.375f, 12);
        Move(s, 0, 0.375f, 0.44f, 8);  // home at the last frame (its place: 0.45)
        const int onFrames = std::max(1, static_cast<int>(std::lround(on / 0.6f * 72.0f)));
        Move(after, 0, 0.44f, 0.44f + on, onFrames, true);
        Move(after, 0, 0.44f + on, 0.44f + on, static_cast<int>(std::lround(kept * 72.0f)), true);
        const int backFrames = std::max(1, static_cast<int>(std::lround(back / speed * 72.0f)));
        const float end = 0.44f + on - back;
        Move(after, 0, 0.44f + on, end, backFrames, true);
        const pump::Result rested = Move(after, 0, end, end, 36, true);
        Move(yank, 0, end, end - 0.09f, 9, true);
        yanked = yank.forced == 1 && yank.back == 1;
        if (!yanked || after.started || after.forced)
            std::printf("  H16 bounce %.3f on, kept %.2f s, %.3f back at %.1f m/s: started %d forced %d, rested at %.4f; the yank: forced %d back %d\n", on,
                        kept, back, speed, after.started, after.forced, rested.pump, yank.forced, yank.back);
        return s.back == 1 && s.home == 1 && after.started == 0 && after.forced == 0 && rested.pump == 0.0f && !rested.outOfBattery;
    };
    bool yanked[7] = {};
    const bool kept = bounce(0.06f, 0.3f, 0.06f, 0.4f, yanked[0]) && bounce(0.075f, 0.3f, 0.075f, 0.5f, yanked[1]);
    const float pauses[5] = {0.0f, 0.15f, 0.25f, 0.30f, 0.50f};
    bool bounces = true;
    for (int k = 0; k < 5; ++k)
        bounces = bounce(0.06f, pauses[k], 0.14f, 1.0f, yanked[2 + k]) && bounces;
    // Long after home (settled 1 s), the hand 5 cm forward at 0.5 m/s, kept 0.3 s, back where it rested at 0.4 m/s: home.
    Fresh();
    Seen l, l2, ly;
    TakeHold(0, 0.45f, false, true);
    Move(l, 0, 0.45f, 0.375f, 12);
    Move(l, 0, 0.375f, 0.44f, 8);
    Move(l2, 0, 0.44f, 0.44f, 72, true);
    Move(l2, 0, 0.44f, 0.49f, 7, true);
    Move(l2, 0, 0.49f, 0.49f, 22, true);
    Move(l2, 0, 0.49f, 0.44f, 9, true);
    const pump::Result longRest = Move(l2, 0, 0.44f, 0.44f, 36, true);
    Move(ly, 0, 0.44f, 0.35f, 9, true);
    const bool longAfter = l2.started == 0 && l2.forced == 0 && longRest.pump == 0.0f && ly.forced == 1 && ly.back == 1;
    // A grab that closes the open action: a stroke back, let go of there (a shell laid into the ejection port), the hand coming back onto it at 0.4 m/s,
    // taking it on its way and pushing it home in the same move: home, the stroke's home made.
    Fresh();
    Seen g1, g2;
    TakeHold(0, 0.45f, false, true);
    Move(g1, 0, 0.45f, 0.375f, 12);
    auto off = [](float d) {
        pump::Frame f = HandFrame(0, d, false, g_countOpen);
        f.hand[0].on = false;
        return pump::Update(f);
    };
    const pump::Result letGo = off(0.375f);
    for (int i = 0; i < 30; ++i)
        off(0.30f);
    for (int i = 1; i <= 14; ++i)
        off(0.30f + 0.075f * static_cast<float>(i) / 14.0f);
    const pump::Result grab = Step1(0, 0.3804f, false, true);
    g2.Add(grab, r870rows::kSlide);
    Move(g2, 0, 0.3804f, 0.45f, 13);
    const pump::Result closed = Move(g2, 0, 0.45f, 0.45f, 6);
    const bool grabClose = g1.back == 1 && letGo.letGo && grab.taken && grab.pump > 0.07f && g2.home == 1 && closed.pump == 0.0f && !closed.outOfBattery;
    // A hand resting on the fore-end (not holding it yet), then taking it and stroking at once at 0.4 m/s, the action free (after a shot): the stroke.
    Fresh();
    Seen h;
    for (int i = 0; i < 20; ++i) {
        pump::Frame f = HandFrame(0, 0.45f);
        f.hand[0].on = false;
        pump::Update(f);
    }
    const pump::Result take = Step1(0, 0.45f, false, true);
    h.Add(take, r870rows::kSlide);
    const pump::Result drawn = Move(h, 0, 0.45f, 0.375f, 13);
    const bool grabStroke = take.taken && h.back == 1 && drawn.pump > 0.07f;
    bool yanks = true;
    for (bool y : yanked)
        yanks = yanks && y;
    char what[600];
    std::snprintf(what, sizeof(what), "closed and cocked: pushed home and on 6 cm, kept 0.3 s, back where it was at home at 0.4 m/s, and 7.5 cm at 0.5: home (%d); the "
                                      "02:20:29 bounce (6 cm on, 14 back at 1 m/s) begun 0.07, 0.22, 0.32, 0.37 and 0.57 s after home: home (%d); long after "
                                      "home 5 cm forward, kept 0.3 s, back at 0.4 m/s: home (%d); a deliberate yank opens it after each (%d); a grab that pushes "
                                      "the open action home at once closes it (%d); a hand resting on it that takes it and strokes at once at 0.4 m/s makes the "
                                      "stroke (%d)",
                  kept, bounces, longAfter, yanks, grabClose, grabStroke);
    Check(kept && bounces && longAfter && yanks && grabClose && grabStroke, "H16", what);
}

// ---- S: the hand and the count together ----
struct Run {
    Game g;
    Mod m;
    int hulls = 0, lifted = 0, chambered = 0, shots = 0, refused = 0;
    float dist = 0.45f;
    // A frame: the module, its events into the count (a look, the move, a look), the trigger if asked.
    pump::Result Frame(float d, bool pull = false) {
        dist = d;
        pump::Frame f = HandFrame(0, d, ActionLocked(m.s), m.s.open);
        const pump::Result r = pump::Update(f);
        if (r.back) {
            const Bolt b = Back(m, g);
            hulls += b.threwHull;
            lifted += b.lifted;
        }
        if (r.home)
            chambered += Home(m, g).fromTube;
        if (pull) {
            const Pull p = Trigger(m, g, r.outOfBattery);
            shots += p == Pull::kFires;
            refused += p == Pull::kNeedsPump;
        }
        return r;
    }
    void Stroke() {
        for (int i = 1; i <= 10; ++i)
            Frame(0.45f - 0.075f * static_cast<float>(i) / 10.0f);
        for (int i = 1; i <= 10; ++i)
            Frame(0.375f + 0.075f * static_cast<float>(i) / 10.0f);
    }
};

void S1() {
    pump::Clear();
    Run run;
    Meet(run.m, run.g);
    for (int i = 0; i < 21; ++i)
        run.Frame(0.45f);  // (taken, the hand settling on it: pump.cpp's first 0.25 s of a hold)
    bool order = true;
    for (int k = 0; k < 5; ++k) {
        run.Frame(0.45f, true);           // a shot
        run.Frame(0.45f, true);           // again: refused
        order = order && run.shots == k + 1;
        run.Stroke();
    }
    const bool fiveShots = run.shots == 5 && run.refused == 5 && run.hulls == 5 && run.lifted == 4 && run.chambered == 4 && Total(run.m.s) == 0 &&
                           run.g.loaded == 1 && run.g.fired == 5;
    // Empty: the stroke left the action home on an empty chamber; one click, then the port: back, a shell laid in, home, fire.
    run.Frame(0.45f, true);
    for (int i = 1; i <= 10; ++i)
        run.Frame(0.45f - 0.075f * static_cast<float>(i) / 10.0f);
    const Load port = Port(run.m, run.g);
    for (int i = 1; i <= 10; ++i)
        run.Frame(0.375f + 0.075f * static_cast<float>(i) / 10.0f);
    const bool loaded = port == Load::kIn && run.m.s.chamber == Chamber::kLive && !run.m.s.open;
    run.Frame(0.45f, true);
    char what[300];
    std::snprintf(what, sizeof(what), "five shots with a stroke between each (%d shots, %d refused, %d hulls out, %d onto the carrier, %d chambered), never a shot "
                                      "without one; empty: the port and home, a sixth shot (%d)", run.shots, run.refused, run.hulls, run.lifted, run.chambered,
                  run.shots);
    Check(order && fiveShots && loaded && run.shots == 6 && PumpStatesOk(run.m.s) && run.m.adopted == 0, "S1", what);
}

// The 870's shells up its own loading port, by shellload on its places (as shellloadtest does the M1014's).
void S2() {
    using namespace shellload;
    const Gun& gun = r870rows::kShells;
    shellload::Clear();
    Frame f;
    f.dt = 1.0f / 72.0f;
    f.active = true;
    f.gun = &gun;
    const float ident[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    std::memcpy(f.gunPose, ident, sizeof(f.gunPose));
    std::memcpy(f.headPose, ident, sizeof(f.headPose));
    std::memcpy(f.hand[0].glove, ident, sizeof(f.hand[0].glove));
    f.gunHand = 1;
    f.haveBody = true;
    f.take = shellload::Take::kYes;
    f.canLoad = true;
    f.hand[0].tracked = true;
    f.hand[0].forceBelly = true;
    // (One frame with nothing squeezed: the hold is made for the 870's shell from here on.)
    Update(f);
    // The glove placed so its shell is at `on` (the gun's frame is the view's here).
    auto place = [&](const float* onGun) {
        float glove[12];
        GloveFor(0, onGun, glove);
        std::memcpy(f.hand[0].glove, glove, sizeof(glove));
    };
    float start[12];
    ShellOnPath(gun, 0.0f, start);
    // At the belly: squeezed (a shell taken).
    place(start);
    f.hand[0].squeeze = 0.0f;
    Update(f);
    f.hand[0].squeeze = 1.0f;
    Result r = Update(f);
    const bool took = r.took;
    f.hand[0].forceBelly = false;
    // Up the way in, the hand pushing it.
    const float length = PathLength(gun);
    bool entered = false, loaded = false;
    for (int i = 0; i <= 60 && !loaded; ++i) {
        float on[12];
        ShellOnPath(gun, length * static_cast<float>(i) / 60.0f, on);
        place(on);
        r = Update(f);
        entered = entered || r.entered;
        loaded = loaded || r.loaded;
    }
    for (int i = 0; i < 20 && !loaded; ++i)
        loaded = Update(f).loaded;
    // The ejection port with the action open: brought to its hole, nose forward.
    shellload::Clear();
    f.portOpen = true;
    f.hand[0].forceBelly = true;
    f.hand[0].squeeze = 0.0f;
    float port[12];
    ShellInPort(gun, port);
    place(port);
    Update(f);
    f.hand[0].squeeze = 1.0f;
    Update(f);
    f.hand[0].forceBelly = false;
    // Brought to the port's hole, nose forward: its middle at portAt.
    float at[12];
    std::memcpy(at, ident, sizeof(at));
    for (int i = 0; i < 3; ++i)
        at[i * 4 + 3] = gun.portAt[i] - (gun.baseOnBone[i] + gun.noseOnBone[i]) * 0.5f;
    place(at);
    const Result p = Update(f);
    // No handle, no release on it: a fresh squeeze with the hand's middle at the M1014's knob takes nothing, nor at its release.
    shellload::Clear();
    f.portOpen = false;
    f.locked = true;  // (as an M1014's held open: still nothing on the 870)
    auto handAt = [&](float x, float y, float z) {
        std::memcpy(f.hand[0].glove, ident, sizeof(ident));
        f.hand[0].glove[3] = x - kHandInGlove[0], f.hand[0].glove[7] = y - kHandInGlove[1], f.hand[0].glove[11] = z - kHandInGlove[2];
        f.hand[0].touches = 0;
    };
    handAt(-0.030f, 0.1045f, 0.492f);
    f.hand[0].squeeze = 0.0f;
    Update(f);
    f.hand[0].squeeze = 1.0f;
    Result h = Update(f);
    const bool handleTaken = h.handleTaken || h.holding;
    f.hand[0].squeeze = 0.0f;
    handAt(-0.019f - 0.06f, 0.084f, 0.4915f);
    bool released = false;
    for (int i = 0; i < 8; ++i) {
        f.hand[0].glove[3] += 0.0075f;  // (arriving on the M1014's release at 0.54 m/s)
        released = released || Update(f).released;
    }
    char what[260];
    std::snprintf(what, sizeof(what), "the 870's shell from the belly (%d), up its own way in (%d), home in the tube (%d); laid into its open ejection port (%d); "
                                      "no handle taken (%d), no release (%d)", took, entered, loaded, p.portDrop, handleTaken, released);
    Check(took && entered && loaded && p.portDrop && !handleTaken && !released, "S2", what);
}

// S3: two tube shotguns carried (Operation Guillotine's 870 in the kit's slot 1, the M1014 off the bank's floor in slot 0), as ammo.cpp's UpdateTube
// keeps them: one counted at a time, the other put away as it is with its hidden round in the game's count of it, taken up again as it was. Shells
// pushed into the M1014 are the M1014's; the 870's hull is still chambered when it's drawn again (its trigger refused till a stroke); neither game
// count ever at 0 with nobody asking (neither reloads by itself); no shell made or lost. (Before: the second was worked on the first one's count:
// the M1014's shell went into the 870's tube, and its trigger was refused for the 870's hull.) A model of ammo.cpp's flow on shotgunammo.h's rules:
// ammo.cpp itself reads and writes the game's memory, which no offline test runs.
void S3() {
    Game g870, g1014;
    g1014.loaded = 3, g1014.spare = 20, g1014.size = 5;
    Mod m870, m1014;
    Meet(m870, g870);                                  // the 870 drawn first: counted
    const Pull shot = Trigger(m870, g870);             // a shot: its hull chambered
    const State away870 = m870.s;
    // The M1014 drawn: the 870 put away as it is (nothing of it changes, its count keeps its hidden round); the M1014 met.
    m1014 = Mod{};
    m1014.s = FromCount(g1014.loaded);
    Step(m1014, g1014);
    const int m1014Before = Total(m1014.s), g870Before = g870.loaded;
    const Load in = Tube(m1014, g1014);                // a shell up the M1014's loading port
    const Pull fires = OnPull(m1014.s, false);          // its trigger: its own state's
    const bool m1014Own = in == Load::kIn && Total(m1014.s) == m1014Before + 1 && g1014.loaded == Total(m1014.s) + 1 && fires == Pull::kFires &&
                          !m1014.s.pump && g870.loaded == g870Before;
    // The 870 drawn again: taken up as it was put away: its hull still there, the trigger refused, a stroke and it fires.
    const bool sameState = m870.s.chamber == away870.chamber && m870.s.tube == away870.tube && m870.s.down == away870.down && m870.s.pump;
    Step(m870, g870);
    const Pull refused = Trigger(m870, g870);
    Back(m870, g870);
    Home(m870, g870);
    const Pull again = Trigger(m870, g870);
    const bool neverEmpty = g870.loaded >= 1 && g1014.loaded >= 1 && !g870.reloading && !g1014.reloading;
    const bool kept = Sum(m870, g870) == 5 + 32 && Total(m1014.s) + g1014.spare + g1014.fired == 3 + 20;
    // As before this round: the M1014's shell pushed in on the 870's count (it was the one counted) went into the 870's tube, and the M1014's trigger
    // was refused for the 870's hull.
    Mod wrong;
    Game gWrong;
    Meet(wrong, gWrong);
    Trigger(wrong, gWrong);
    Back(wrong, gWrong);                                 // (a stroke: one on the carrier, room in the tube)
    const int tubeBefore = wrong.s.tube;
    Tube(wrong, gWrong);
    const bool wrongWay = wrong.s.tube == tubeBefore + 1;
    char what[400];
    std::snprintf(what, sizeof(what), "the 870 and the M1014 carried: a shell pushed into the M1014 is its own (%d), its trigger its own (%d); the 870 drawn again "
                                      "as it was put away (%d): its hull refused (%d), a stroke and it fires (%d); neither count ever 0 (%d), no shell made or "
                                      "lost (%d); worked on one count as before, the M1014's shell went into the 870's tube (%d)",
                  m1014Own, fires == Pull::kFires, sameState, refused == Pull::kNeedsPump, again == Pull::kFires, neverEmpty, kept, wrongWay);
    Check(shot == Pull::kFires && m1014Own && sameState && refused == Pull::kNeedsPump && again == Pull::kFires && neverEmpty && kept && wrongWay, "S3", what);
}

// ---- R: random sessions ----
void R1() {
    std::srand(870);
    constexpr unsigned long long kFrame = 125;
    int bad = 0, kind = 0, sessions = 0, events = 0, cycles = 0, doubles = 0, portLoads = 0, gameShells = 0, refusals = 0, askedShots = 0;
    for (; sessions < 6000 && !bad; ++sessions) {
        const int sizes[2][2] = {{5, 4}, {7, 6}};
        const int* size = sizes[std::rand() % 2];
        Game g;
        g.size = size[0];
        g.loaded = std::rand() % (g.size + 1);
        g.spare = std::rand() % 4 == 0 ? std::rand() % 6 : 8 + std::rand() % 40;
        const int shells = g.loaded + g.spare;
        Mod m;
        Meet(m, g, size[1]);
        int xHeld = 0;
        unsigned long long sinceX = kLong, sinceShell = kLong;
        bool shotSinceX = true;
        int waited = 0, reloading = 0;
        const auto asking = [&] { return Asked(xHeld > 0 ? 0 : sinceX, sinceShell); };
        const auto look = [&]() {
            const bool asked = asking();
            const CountOut out = Step(m, g, asked, true);
            if (out.shot) {
                if (asked)
                    ++askedShots;
                xHeld = 0;
                sinceX = sinceShell = kLong;
            }
            if (out.gameLoaded > 0)
                sinceShell = 0, gameShells += out.gameLoaded;
            return out;
        };
        for (int e = 0; e < 200 && !bad; ++e, ++events) {
            if (xHeld > 0) {
                if (--xHeld == 0)
                    sinceX = 0;
            } else {
                sinceX += kFrame;
            }
            sinceShell += kFrame;
            m.sinceRise += kFrame;
            const int what = std::rand() % 20;
            const bool press = what == 13 && std::rand() % 2 == 0;
            if (press) {
                xHeld = 1 + std::rand() % 6;
                shotSinceX = false;
            }
            look();
            if (press)
                g.Start();
            const bool gameAsked = asking() && !shotSinceX;
            if (what < 5) {
                const Pull p = Pulled(m.s, false);
                if (p == Pull::kFires && g.Shoot())
                    shotSinceX = true;
                refusals += p == Pull::kNeedsPump;
            } else if (what == 5) {
                if (g.Shoot())
                    shotSinceX = true;  // the mouse
            } else if (what < 8) {
                LoadTube(m.s, m.capacity, BellyOf(m, g));
            } else if (what == 8) {
                if (PortLoad(m.s, BellyOf(m, g)) == Load::kIn)
                    ++portLoads;
            } else if (what < 11 && !gameAsked) {
                const Bolt b = PumpBack(m.s);
                if (b.threw)
                    ++m.lost, ++m.thrown, ++doubles;
            } else if (what < 13 && !gameAsked) {
                if (PumpHome(m.s).moved)
                    ++cycles;
            } else if (what == 14) {
                g.Start();
            } else if (what == 15) {
                Pulled(m.s, true);  // (off home: nothing)
            }
            look();
            g.Tick();
            const CountOut out = look();
            const bool settled = true;
            const int owed = m.hidden && g.loaded == 0 && Total(m.s) == 0 ? 1 : 0;
            const int over = out.waiting ? g.loaded - m.hidden - Total(m.s) - m.lost : 0;
            const bool wanted = asking() && !shotSinceX;
            waited = out.waiting && !g.reloading ? waited + 1 : 0;
            reloading = g.reloading ? reloading + 1 : 0;
            int now = 0;
            if (settled && !owed && !out.waiting && g.loaded != m.hidden + Total(m.s))
                now = 1;
            else if (settled && Sum(m, g) + over != shells + owed)
                now = 2;
            else if (g.loaded < 0 || g.spare < 0 || m.s.tube < 0 || m.s.tube > m.capacity || over < 0)
                now = 3;
            else if (!PumpStatesOk(m.s))
                now = 4;
            else if (m.s.port && g.spare < 1)
                now = 5;
            else if (m.adopted)
                now = 6;
            else if (!out.waiting && m.lost != 0)
                now = 7;
            else if (g.loaded == 0 && !owed && !wanted)
                now = 8;
            else if (waited > 13 || reloading > 80)
                now = 9;
            if (now)
                ++bad, kind = now;
        }
    }
    char what[400];
    std::snprintf(what, sizeof(what), "%d random sessions of the pump, %d frames (%d strokes home, %d live shells thrown out by a second stroke, %d port loads, %d shells "
                                      "of the game's own reload kept, %d pulls refused for a hull, %d shots that ended an asking): no shell made or lost, the "
                                      "counts agree, the pump's states in order (%d wrong, check %d)",
                  sessions, events, cycles, doubles, portLoads, gameShells, refusals, askedShots, bad, kind);
    Check(bad == 0 && sessions == 6000 && cycles > 1000 && doubles > 100 && portLoads > 100 && gameShells > 100 && refusals > 1000 && askedShots > 50, "R1", what);
}

void R2() {
    std::srand(1870);
    int bad = 0, runs = 0, strokes = 0, shorts = 0, forced = 0;
    for (; runs < 6000 && !bad; ++runs) {
        pump::Clear();
        State s = FromCountPump(1 + std::rand() % 5);
        int backs = 0, homes = 0;
        float d = 0.40f + 0.1f * static_cast<float>(std::rand() % 100) / 100.0f;
        bool onFront = true;
        for (int e = 0; e < 300 && !bad; ++e) {
            if (std::rand() % 40 == 0)
                onFront = !onFront;
            d += (static_cast<float>(std::rand() % 200) - 100.0f) * 0.0002f * (std::rand() % 8 == 0 ? 10.0f : 1.0f);
            d = std::fmin(std::fmax(d, 0.15f), 0.70f);
            pump::Frame f = HandFrame(0, d, ActionLocked(s), s.open);
            f.hand[0].on = onFront;
            const pump::Result r = pump::Update(f);
            if (r.back) {
                ++backs;
                if (!PumpBack(s).moved)
                    bad = 1;  // (a stroke made with the count already open)
            }
            if (r.home) {
                ++homes;
                if (!PumpHome(s).moved)
                    bad = 2;
            }
            shorts += r.shortStroke;
            forced += r.forced;
            if (r.pump < 0.0f || r.pump > r870rows::kSlide.travel + 1e-5f)
                bad = 3;
            if (backs - homes < 0 || backs - homes > 1)
                bad = 4;
            if (s.open != (backs > homes))
                bad = 5;
            if (std::rand() % 6 == 0 && Pulled(s, r.outOfBattery) == Pull::kFires) {
                if (r.outOfBattery || s.open)
                    bad = 6;  // (a shot with the fore-end off home or the action open)
                Fire(s, 1);   // (a shot: the hammer down, the action free)
            }
            if (!PumpStatesOk(s))
                bad = 7;
        }
        strokes += homes;
    }
    char what[300];
    std::snprintf(what, sizeof(what), "%d random runs of the hand with the count (%d strokes home, %d short strokes, %d locks pulled open): every stroke one back "
                                      "and one home, the count open exactly between them, the fore-end within its travel (%d wrong)",
                  runs, strokes, shorts, forced, bad);
    Check(bad == 0 && runs == 6000 && strokes > 1000 && shorts > 1000 && forced > 20, "R2", what);
}

// ---- M: the rows against the gun's own mesh (gamesounds --mesh weapons/remington870/remington870mcs_1p_mesh --out build) ----
float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}
std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
struct Vertex {
    float p[3];
    int bone;
};
// A draw's vertices as its triangles use them: their own bone's space, and the bone with the most weight.
bool LoadDraw(const std::string& dir, unsigned count, unsigned start, std::vector<Vertex>& out, std::vector<int>* tris = nullptr) {
    const std::string base = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
    const std::vector<uint8_t> vb = ReadAll(base + "vb0.bin"), ib = ReadAll(base + "ib.bin");
    std::ifstream text(base + "dump.txt");
    std::string word;
    unsigned stride = 0, offset = 0;
    while (text >> word)
        if (word == "vb") {
            int slot = 0;
            std::string w1, w2;
            text >> slot >> w1 >> stride >> w2 >> offset;
            break;
        }
    if (vb.empty() || ib.size() < (start + count) * 2u || stride != 48)
        return false;
    out.clear();
    std::vector<int> seen(vb.size() / stride, -1);
    for (unsigned i = 0; i < count; ++i) {
        uint16_t v;
        std::memcpy(&v, &ib[(start + i) * 2u], 2);
        const size_t at = offset + static_cast<size_t>(v) * stride;
        if (at + stride > vb.size())
            return false;
        if (seen[v] < 0) {
            uint16_t h[3];
            std::memcpy(h, &vb[at], 6);
            Vertex x{{Half(h[0]), Half(h[1]), Half(h[2])}, 0};
            int most = -1;
            for (int k = 0; k < 4; ++k)
                if (vb[at + 12 + k] > most)
                    most = vb[at + 12 + k], x.bone = vb[at + 8 + k];
            seen[v] = static_cast<int>(out.size());
            out.push_back(x);
        }
        if (tris)
            tris->push_back(seen[v]);
    }
    return true;
}

void M1(const std::string& dir) {
    std::vector<Vertex> body, shell, dots;
    if (!LoadDraw(dir, r870rows::kBody, r870rows::kBodyStart, body) || !LoadDraw(dir, r870rows::kShellCount, r870rows::kShellStart, shell) ||
        !LoadDraw(dir, r870rows::kDotsCount, r870rows::kDotsStart, dots)) {
        Skip("M1", "the 870's mesh dumps aren't in that folder (made from the game's own files, from the project's folder: build\\gamesounds.exe --mesh "
                   "weapons/remington870/remington870mcs_1p_mesh --out build)");
        return;
    }
    // On the frame: each bone's vertices moved by its rest (the slide's, the carrier's, the trigger's; the frame's own as the blueprint has them).
    auto onFrame = [&](const Vertex& v, float* p) {
        const float* at = v.bone == r870rows::kSlideBone ? r870rows::kSlideRest : v.bone == r870rows::kLifterBone ? r870rows::kLifterRest
                          : v.bone == r870rows::kTriggerBone                  ? r870rows::kTriggerRest
                                                                               : nullptr;
        for (int i = 0; i < 3; ++i)
            p[i] = v.p[i] + (at ? at[i] : 0.0f);
    };
    float frontFrom = 9, boltFace = -9, receiverFront = -9, muzzle = -9, notch = 9;
    int bones[4] = {};
    for (const Vertex& v : body) {
        float p[3];
        onFrame(v, p);
        if (v.bone >= 0 && v.bone < 4)
            ++bones[v.bone];
        if (v.bone == r870rows::kSlideBone && p[2] > 0.55f)
            frontFrom = std::fmin(frontFrom, p[2]);  // the fore-end's rear face
        if (v.bone == r870rows::kSlideBone && p[2] < 0.55f)
            boltFace = std::fmax(boltFace, p[2]);  // the bolt's face
        if (v.bone == r870rows::kFrameBone && std::fabs(p[0]) > 0.0165f && p[2] < 0.6f)
            receiverFront = std::fmax(receiverFront, p[2]);  // the receiver's walls' front
        if (v.bone == r870rows::kFrameBone)
            muzzle = std::fmax(muzzle, p[2]);
        if (v.bone == r870rows::kFrameBone && std::fabs(p[0] + 0.0004f) < 0.0012f && p[2] > 0.6243f && p[2] < 0.6267f && p[1] > 0.1300f)
            notch = std::fmin(notch, p[1]);  // the rear notch's floor
    }
    float shellZ[2] = {9, -9}, shellY[2] = {9, -9}, shellX[2] = {9, -9};
    for (const Vertex& v : shell) {
        shellZ[0] = std::fmin(shellZ[0], v.p[2]), shellZ[1] = std::fmax(shellZ[1], v.p[2]);
        shellY[0] = std::fmin(shellY[0], v.p[1]), shellY[1] = std::fmax(shellY[1], v.p[1]);
        shellX[0] = std::fmin(shellX[0], v.p[0]), shellX[1] = std::fmax(shellX[1], v.p[0]);
    }
    float dot = -9, dotZ = 0;
    for (const Vertex& v : dots)
        if (v.p[2] > 0.9f)
            dot = std::fmax(dot, v.p[1]), dotZ = v.p[2];
    const float carrierBase = r870rows::kShellRest[2] + shellZ[0];
    // The fore-end's whole way to the receiver (the mesh): the game's stop (its own furthest draw, the row's travel) leaves it 7 mm short of touching.
    const float touch = frontFrom - receiverFront, backAt = boltFace - carrierBase;
    const float up = std::atan2(notch - (dot - 0.0004f), dotZ - 0.6255f) * 57.2958f;  // (the dot's middle 0.4 mm under its top)
    const bool places = std::fabs(frontFrom - r870rows::kFrontFrom) < 5e-4f && std::fabs(receiverFront - r870rows::kReceiverFront) < 5e-4f &&
                        std::fabs(boltFace - r870rows::kBoltFace) < 5e-4f && std::fabs(touch - 0.0825f) < 1e-3f && r870rows::kSlide.travel < touch - 0.005f &&
                        std::fabs(backAt - r870rows::kSlide.backAt) < 1.5e-3f && std::fabs(muzzle - r870rows::kMuzzle[2]) < 5e-4f;
    const float shellLine[2] = {(shellX[0] + shellX[1]) * 0.5f, (shellY[0] + shellY[1]) * 0.5f};
    const bool shellRow = std::fabs(shellLine[1] - r870rows::kShells.baseOnBone[1]) < 5e-4f && std::fabs(shellZ[0] - r870rows::kShells.baseOnBone[2]) < 6e-4f &&
                          std::fabs(shellZ[1] - r870rows::kShells.noseOnBone[2]) < 6e-4f;
    // (The notch's floor to the front dot: 0.19 degrees, the mesh's own line; the row's is the game's zoomed line across the sights' tops: E1.)
    const bool sights = std::fabs(up - 0.19f) < 0.03f && std::fabs(notch - 0.1306f) < 3e-4f;
    // The way in: its first key's nose at the loading port's opening (z 0.421 to 0.4865) at the carrier's plate (y 0.061 to 0.068); its keys onward and
    // levelling out; its last on the tube's axis at the receiver's front (0.073), its nose in the tube past the receiver's front.
    const shellload::Gun& g = r870rows::kShells;
    const float span = g.noseOnBone[2] - g.baseOnBone[2], t0 = g.keyTilt[0] * 3.14159265f / 180.0f;
    const float mouth[2] = {g.keyBase[0][1] + span * std::sin(t0), g.keyBase[0][2] + span * std::cos(t0)};
    const int last = g.keys - 1;
    bool onward = g.keys >= 2 && g.keys <= 8;
    for (int k = 1; k < g.keys; ++k)
        onward = onward && g.keyBase[k][2] > g.keyBase[k - 1][2] && g.keyBase[k][1] >= g.keyBase[k - 1][1] && g.keyTilt[k] <= g.keyTilt[k - 1];
    const bool way = mouth[0] > 0.059f && mouth[0] < 0.069f && mouth[1] > 0.421f && mouth[1] < 0.4865f && onward && g.keyTilt[last] == 0.0f &&
                     std::fabs(g.keyBase[last][1] - 0.073f) < 1e-3f && g.keyBase[last][2] + span > r870rows::kReceiverFront;
    char what[600];
    std::snprintf(what, sizeof(what), "the mesh (bones' vertices %d %d %d %d): the fore-end's rear %.4f, the receiver's front %.4f: %.4f apart (the stop %.4f short of "
                                      "it); the bolt's face %.4f, the carrier's shell's base %.4f: back at %.4f (row %.4f); the muzzle %.4f; the notch %.4f and the front "
                                      "dot %.4f: %.3f degrees; the shell %.4f..%.4f on its line y %.4f; the way's mouth (%.4f %.4f), its end (%.4f %.4f) level, its nose at %.4f",
                  bones[0], bones[1], bones[2], bones[3], frontFrom, receiverFront, touch, r870rows::kSlide.travel, boltFace, carrierBase, backAt, r870rows::kSlide.backAt,
                  muzzle, notch, dot - 0.0004f, up, shellZ[0], shellZ[1], shellLine[1], mouth[0], mouth[1], g.keyBase[last][1], g.keyBase[last][2],
                  g.keyBase[last][2] + span);
    Check(places && shellRow && sights && way && bones[0] > 0 && bones[1] > 0 && bones[2] > 0 && bones[3] > 0, "M1", what);
}

// ---- E1: the eye row and the sights' line against the mesh (the game's own zoomed line, r870rows.h kZoomedEye) ----
void E1(const std::string& dir) {
    std::vector<Vertex> body;
    if (!LoadDraw(dir, r870rows::kBody, r870rows::kBodyStart, body)) {
        Skip("E1", "the 870's mesh dumps aren't in that folder (as M1's)");
        return;
    }
    const float* e = r870rows::kZoomedEye;
    const float* f = r870rows::kZoomedForward;
    auto lineAt = [&](float z, float* xy) {
        const float t = (z - e[2]) / f[2];
        xy[0] = e[0] + f[0] * t, xy[1] = e[1] + f[1] * t;
    };
    float muzzle[2];
    lineAt(r870rows::kSights[2], muzzle);
    const float down = std::atan2(-f[1], f[2]) * 57.2958f;
    // The tops of the rear sight and the front post near the line (within 2.5 mm of its x), and the first of the gun (not the carrier) within 1 cm of it
    // ahead of the eye.
    float rearTop = -9, rearZ = 0, postTop = -9, postZ = 0, first = 9;
    for (const Vertex& v : body) {
        float p[3];
        const float* at = v.bone == r870rows::kSlideBone ? r870rows::kSlideRest : v.bone == r870rows::kLifterBone ? r870rows::kLifterRest
                          : v.bone == r870rows::kTriggerBone                  ? r870rows::kTriggerRest
                                                                               : nullptr;
        for (int i = 0; i < 3; ++i)
            p[i] = v.p[i] + (at ? at[i] : 0.0f);
        float xy[2];
        lineAt(p[2], xy);
        if (v.bone == r870rows::kFrameBone && std::fabs(p[0] - xy[0]) < 0.0025f) {
            if (p[2] > 0.59f && p[2] < 0.635f && p[1] > rearTop)
                rearTop = p[1], rearZ = p[2];
            if (p[2] > 0.92f && p[2] < 0.95f && p[1] > postTop)
                postTop = p[1], postZ = p[2];
        }
        if (v.bone != r870rows::kLifterBone && p[2] > e[2] + 0.005f && std::hypot(p[0] - xy[0], p[1] - xy[1]) < 0.01f)
            first = std::fmin(first, p[2]);
    }
    float atRear[2], atPost[2];
    lineAt(rearZ, atRear);
    lineAt(postZ, atPost);
    const float overRear = (atRear[1] - rearTop) * 1000.0f, overPost = (atPost[1] - postTop) * 1000.0f;
    const bool eyeRow = std::fabs(r870rows::kEyeZ - e[2]) < 1e-4f && std::fabs(first - r870rows::kRearZ) < 0.001f && r870rows::kEyeMeasured;
    char what[500];
    std::snprintf(what, sizeof(what), "the game's zoomed line (FOV %.0f): %.3f degrees down (the row's %.2f), at the muzzle (%.4f %.4f) (the row's (%.4f %.4f)); %.1f mm over the "
                                      "rear sight's top (z %.4f) and %.1f over the front post's (z %.4f); the eye row's z %.4f, the first of the gun within 1 cm of the line "
                                      "ahead of it at z %.4f (the row's %.3f)",
                  r870rows::kZoomFov, down, r870rows::kUp, muzzle[0], muzzle[1], r870rows::kSights[0], r870rows::kSights[1], overRear, rearZ, overPost, postZ, e[2], first,
                  r870rows::kRearZ);
    Check(std::fabs(down - r870rows::kUp) < 0.01f && std::fabs(muzzle[0] - r870rows::kSights[0]) < 2e-4f && std::fabs(muzzle[1] - r870rows::kSights[1]) < 2e-4f &&
              overRear > 0.3f && overRear < 1.2f && overPost > 0.3f && overPost < 1.2f && eyeRow && r870rows::kZoomFov == 25.0f,
          "E1", what);
}

// ---- The game's own recordings of it (weapon.txt "allrec", build\survey\R870_*.bin; the Uprising run of 2026-12-02): every frame's records of 8 ints (the
// draw's count, the frame's serial, the eye, its start, two counts, ms, the bones), then its bones. Each frame: the body's bones, the shell's bone 0, the
// gloves' left palm bone (1) and right root (37). 13.886 ms a frame (the serials one apart in every recording). ----
constexpr float kFrameMs = 13.886f;
constexpr float kRightPalmPoint[3] = {-0.505f, 1.129f, 0.150f}, kLeftPalmPoint[3] = {0.537f, 1.098f, 0.207f};  // skin.cpp's kRightPalm, kLeftPalm
constexpr float kShellGrav = 9.8f;
struct RecFrame {
    float ms = 0.0f;
    bool body = false, shell = false, gloves = false;
    float bone[4][12] = {};          // the body's: 0 the trigger, 1 the carrier, 2 the slide, 3 the frame
    float shellBone[12] = {};
    float left[12] = {}, right[12] = {};
};
void Compose3x4(const float* a, const float* b, float* out) {
    float r[12];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        r[i * 4 + 3] = a[i * 4] * b[3] + a[i * 4 + 1] * b[7] + a[i * 4 + 2] * b[11] + a[i * 4 + 3];
    }
    std::memcpy(out, r, sizeof(r));
}
void Invert3x4(const float* m, float* out) {  // rigid, possibly scaled: each axis over its length squared
    float r[12];
    for (int i = 0; i < 3; ++i) {
        const float l2 = m[i] * m[i] + m[4 + i] * m[4 + i] + m[8 + i] * m[8 + i];
        for (int j = 0; j < 3; ++j)
            r[i * 4 + j] = l2 > 0.0f ? m[j * 4 + i] / l2 : 0.0f;
    }
    for (int i = 0; i < 3; ++i)
        r[i * 4 + 3] = -(r[i * 4] * m[3] + r[i * 4 + 1] * m[7] + r[i * 4 + 2] * m[11]);
    std::memcpy(out, r, sizeof(r));
}
void Apply3x4(const float* m, const float* p, float* out) {
    const float r[3] = {m[0] * p[0] + m[1] * p[1] + m[2] * p[2] + m[3], m[4] * p[0] + m[5] * p[1] + m[6] * p[2] + m[7], m[8] * p[0] + m[9] * p[1] + m[10] * p[2] + m[11]};
    std::memcpy(out, r, sizeof(r));
}
float Dist3(const float* a, const float* b) {
    return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}
std::vector<RecFrame> ReadRecording(const std::string& path) {
    std::vector<RecFrame> out;
    FILE* file = nullptr;
    if (fopen_s(&file, path.c_str(), "rb") || !file)
        return out;
    int head[8], first = -1, serial = 0;
    bool have = false;
    std::vector<float> bones;
    while (std::fread(head, 4, 8, file) == 8) {
        const int n = head[7];
        if (n <= 0 || n > 4096)
            break;
        bones.resize(static_cast<size_t>(n) * 12);
        if (std::fread(bones.data(), 48, static_cast<size_t>(n), file) != static_cast<size_t>(n))
            break;
        if (first < 0)
            first = head[1];
        if (!have || head[1] != serial) {
            out.emplace_back();
            out.back().ms = static_cast<float>(head[1] - first) * kFrameMs;
            serial = head[1];
            have = true;
        }
        RecFrame& fr = out.back();
        if (head[0] == static_cast<int>(r870rows::kBody) && head[3] == static_cast<int>(r870rows::kBodyStart) && n >= 4 && !fr.body) {
            std::memcpy(fr.bone, bones.data(), sizeof(fr.bone));
            fr.body = true;
        } else if (head[0] == static_cast<int>(r870rows::kShellCount) && head[3] == static_cast<int>(r870rows::kShellStart) && !fr.shell) {
            std::memcpy(fr.shellBone, bones.data(), sizeof(fr.shellBone));
            fr.shell = true;
        } else if (head[0] == 13755 && head[3] == 15051 && n > 37 && !fr.gloves) {
            std::memcpy(fr.left, &bones[12], sizeof(fr.left));
            std::memcpy(fr.right, &bones[37 * 12], sizeof(fr.right));
            fr.gloves = true;
        }
    }
    std::fclose(file);
    return out;
}
// A frame's bone on its gun's frame.
void OnGun(const RecFrame& fr, const float* m, float* out) {
    float inverse[12];
    Invert3x4(fr.bone[r870rows::kFrameBone], inverse);
    Compose3x4(inverse, m, out);
}
void Palms(const RecFrame& fr, float* right, float* left) {
    float r[12], l[12];
    OnGun(fr, fr.right, r);
    OnGun(fr, fr.left, l);
    Apply3x4(r, kRightPalmPoint, right);
    Apply3x4(l, kLeftPalmPoint, left);
}
float SlideBack(const RecFrame& fr) {
    float s[12];
    OnGun(fr, fr.bone[r870rows::kSlideBone], s);
    return r870rows::kSlideRest[2] - s[11];
}
// The shell's base and nose on the gun, and whether it's drawn (its bone not scaled to nothing: the game hides it so).
bool ShellOnGun(const RecFrame& fr, float* base, float* nose) {
    float s[12];
    OnGun(fr, fr.shellBone, s);
    Apply3x4(s, r870rows::kShells.baseOnBone, base);
    Apply3x4(s, r870rows::kShells.noseOnBone, nose);
    return s[0] * s[0] + s[4] * s[4] + s[8] * s[8] > 0.25f;
}
float Tilt(const float* base, const float* nose) {
    return std::atan2(nose[1] - base[1], nose[2] - base[2]) * 57.2958f;
}
// The frame's z against its z the frame before: degrees.
float Turned(const RecFrame& a, const RecFrame& b) {
    const float* m = a.bone[r870rows::kFrameBone];
    const float* n = b.bone[r870rows::kFrameBone];
    float d = 0.0f, la = 0.0f, lb = 0.0f;
    for (int i = 0; i < 3; ++i)
        d += m[i * 4 + 2] * n[i * 4 + 2], la += m[i * 4 + 2] * m[i * 4 + 2], lb += n[i * 4 + 2] * n[i * 4 + 2];
    return std::acos(std::fmax(-1.0f, std::fmin(1.0f, d / std::sqrt(la * lb)))) * 57.2958f;
}
// The shots: the first frame each turns the gun more than half a degree after a still one, the slide home (indices into the frames).
std::vector<size_t> Shots(const std::vector<RecFrame>& r) {
    std::vector<size_t> shots;
    for (size_t i = 2; i < r.size(); ++i)
        if (r[i].body && r[i - 1].body && r[i - 2].body && Turned(r[i], r[i - 1]) > 0.5f && Turned(r[i - 1], r[i - 2]) < 0.05f &&
            std::fabs(SlideBack(r[i - 1])) < 0.002f && (shots.empty() || r[i].ms - r[shots.back()].ms > 450.0f))
            shots.push_back(i);
    return shots;
}

// The recordings a check counts on, each there; else the check is skipped, naming those missing: one of them without the others gives fewer shots,
// pumps, pushes or drops than the check counts, a FAIL that wouldn't be the rows'. (One there but unreadable still fails: it is there.)
bool HaveRecordings(const std::string& survey, std::initializer_list<const char*> names, const char* row, const char* what) {
    std::string missing;
    int lacking = 0;
    for (const char* name : names)
        if (!std::ifstream(survey + "\\" + name, std::ios::binary))
            missing += std::string(lacking++ ? ", " : "") + name;
    if (!lacking)
        return true;
    Skip(row, ("build\\survey lacks " + missing + " (" + what + ": it counts on every one of them)").c_str());
    return false;
}

// W1: the palms at rest, every frame of R870_rest.bin (and the other three's first frames, before anything moves) against the rows.
void W1(const std::string& survey) {
    if (!HaveRecordings(survey, {"R870_rest.bin", "R870_dry.bin", "R870_partial.bin", "R870_empty.bin"}, "W1",
                        "the Uprising run's recordings: at rest, and the other three's first frames"))
        return;
    const std::vector<RecFrame> rest = ReadRecording(survey + "\\R870_rest.bin");
    int frames = 0, others = 0;
    float worst = 0.0f, worstOther = 0.0f;
    for (const RecFrame& fr : rest)
        if (fr.body && fr.gloves) {
            float right[3], left[3];
            Palms(fr, right, left);
            worst = std::fmax(worst, std::fmax(Dist3(right, r870rows::kRightPalm), Dist3(left, r870rows::kLeftPalm)));
            ++frames;
        }
    for (const char* name : {"R870_dry.bin", "R870_partial.bin", "R870_empty.bin"}) {
        const std::vector<RecFrame> r = ReadRecording(survey + "\\" + name);
        const std::vector<size_t> shots = Shots(r);
        const size_t still = shots.empty() ? r.size() : shots[0];  // (before its first shot's first frame: nothing has moved)
        for (size_t i = 0; i < r.size() && i < 10 && i < still; ++i)
            if (r[i].body && r[i].gloves) {
                float right[3], left[3];
                Palms(r[i], right, left);
                worstOther = std::fmax(worstOther, std::fmax(Dist3(right, r870rows::kRightPalm), Dist3(left, r870rows::kLeftPalm)));
                ++others;
            }
    }
    char what[300];
    std::snprintf(what, sizeof(what), "the game's palms at rest: %d frames of R870_rest.bin, each within %.2f mm of the rows' right (%.4f %.4f %.4f) and left (%.4f %.4f %.4f); "
                                      "the other recordings' first frames (%d) within %.2f mm",
                  frames, worst * 1000.0f, r870rows::kRightPalm[0], r870rows::kRightPalm[1], r870rows::kRightPalm[2], r870rows::kLeftPalm[0], r870rows::kLeftPalm[1],
                  r870rows::kLeftPalm[2], others, worstOther * 1000.0f);
    Check(frames > 200 && worst < 0.0005f && others >= 12 && worstOther < 0.001f && r870rows::kPalmsMeasured, "W1", what);
}

// W2: the game's own pump after each shot (R870_dry.bin and R870_empty.bin): its stroke, its pace, the left palm riding the fore-end, its stop; the last
// round's open. And the hull it throws out: its flight against the row's (hullFly from hullOut, under gravity).
void W2(const std::string& survey) {
    if (!HaveRecordings(survey, {"R870_dry.bin", "R870_empty.bin"}, "W2", "the Uprising run's recordings of its shots"))
        return;
    int pumps = 0, empties = 0, past = 0;
    float strokeLo = 9, strokeHi = 0, startLo = 1e9f, startHi = 0, homeLo = 1e9f, homeHi = 0, settledHi = 0, rideWorst = 0, openLo = 9, openHi = 0, heldLo = 1e9f,
          furthest = 0, hullWorst = 0;
    int flights = 0;
    for (const char* name : {"R870_dry.bin", "R870_empty.bin"}) {
        const std::vector<RecFrame> r = ReadRecording(survey + "\\" + name);
        const std::vector<size_t> shots = Shots(r);
        for (size_t k = 0; k < shots.size(); ++k) {
            const size_t s = shots[k];
            const size_t end = k + 1 < shots.size() ? shots[k + 1] - 1 : r.size();
            const bool last = k + 1 == shots.size();
            float most = 0.0f;
            size_t mostAt = s;
            for (size_t i = s; i < end; ++i)
                if (r[i].body) {
                    const float b = SlideBack(r[i]);
                    furthest = std::fmax(furthest, b);
                    if (b > most)
                        most = b, mostAt = i;
                }
            // From the shot's first frame: the slide 1 mm off home, within 1 mm of its back, leaving it, home within 1 mm, settled within 0.5 mm.
            size_t start = 0, back = 0, leave = 0, home = 0, settled = 0;
            for (size_t i = s; i < end && !start; ++i)
                if (r[i].body && SlideBack(r[i]) > 0.001f)
                    start = i;
            for (size_t i = start; start && i < end && !back; ++i)
                if (SlideBack(r[i]) > most - 0.001f)
                    back = i;
            for (size_t i = back; back && i < end; ++i)
                if (SlideBack(r[i]) > most - 0.001f)
                    leave = i;
            for (size_t i = leave; leave && i < end && !home; ++i)
                if (SlideBack(r[i]) < 0.001f)
                    home = i;
            for (size_t i = home; home && i < end; ++i) {
                bool stays = true;
                for (size_t j = i; j < end && stays; ++j)
                    stays = std::fabs(SlideBack(r[j])) < 0.0005f;
                if (stays) {
                    settled = i;
                    break;
                }
            }
            if (!start || !back || !leave || !home)
                continue;
            const float at = r[s].ms;
            if (last) {
                // The empty reload: drawn to its open and held while the port's shell goes in.
                ++empties;
                openLo = std::fmin(openLo, most), openHi = std::fmax(openHi, most);
                heldLo = std::fmin(heldLo, r[leave].ms - r[back].ms);
                continue;
            }
            ++pumps;
            strokeLo = std::fmin(strokeLo, most), strokeHi = std::fmax(strokeHi, most);
            startLo = std::fmin(startLo, r[start].ms - at), startHi = std::fmax(startHi, r[start].ms - at);
            homeLo = std::fmin(homeLo, r[home].ms - at), homeHi = std::fmax(homeHi, r[home].ms - at);
            settledHi = std::fmax(settledHi, settled ? r[settled].ms - at : 1e9f);
            past += most > r870rows::kSlide.backAt;
            // The left palm on the slide, every frame it's off home: the game's hand rides the fore-end.
            for (size_t i = start; i < home; ++i)
                if (r[i].gloves) {
                    float right[3], left[3], slide[12];
                    Palms(r[i], right, left);
                    OnGun(r[i], r[i].bone[r870rows::kSlideBone], slide);
                    const float onSlide[3] = {left[0] - slide[3], left[1] - slide[7], left[2] - slide[11]};
                    rideWorst = std::fmax(rideWorst, Dist3(onSlide, r870rows::kLeftOnSlide));
                }
            // The hull: the shell's draw out of the port to the right from the frame the slide is back, against the row's flight from the same start.
            size_t from = 0;
            for (size_t i = back; i < home && !from; ++i) {
                float base[3], nose[3];
                if (r[i].shell && ShellOnGun(r[i], base, nose) && base[1] > 0.1f)
                    from = i;
            }
            if (from) {
                float b0[3], n0[3];
                ShellOnGun(r[from], b0, n0);
                const float* v = r870rows::kSlide.hullFly;
                for (size_t i = from + 1; i < end; ++i) {
                    float base[3], nose[3];
                    if (!r[i].shell || !ShellOnGun(r[i], base, nose))
                        break;
                    const float t = (r[i].ms - r[from].ms) / 1000.0f;
                    const float model[3] = {b0[0] + v[0] * t, b0[1] + v[1] * t - 0.5f * kShellGrav * t * t, b0[2] + v[2] * t};
                    hullWorst = std::fmax(hullWorst, Dist3(base, model));
                }
                ++flights;
            }
        }
    }
    const pump::Gun& k = r870rows::kSlide;
    char what[700];
    std::snprintf(what, sizeof(what), "the game's own pump, %d shots with a round after them: its stroke %.4f..%.4f (the row's %.4f; past the made point %.4f in %d), back from "
                                      "%.0f..%.0f ms, home %.0f..%.0f ms, settled by %.0f ms (the rows' %.0f, %.0f, %.0f); the left palm on the fore-end within %.2f mm of the "
                                      "row's; %d empty reloads open %.4f..%.4f held %.0f ms at least (the stop %.4f), never further (%.4f); its hull's flight in %d pumps within "
                                      "%.1f cm of the row's",
                  pumps, strokeLo, strokeHi, r870rows::kGameStroke, k.backAt, past, startLo, startHi, homeLo, homeHi, settledHi, r870rows::kGamePumpStart * 1000.0f,
                  r870rows::kGamePumpHome * 1000.0f, r870rows::kGamePumpSettled * 1000.0f, rideWorst * 1000.0f, empties, openLo, openHi, heldLo, k.travel, furthest,
                  flights, hullWorst * 100.0f);
    Check(pumps == 8 && past == pumps && std::fabs(strokeLo - r870rows::kGameStroke) < 0.001f && std::fabs(strokeHi - r870rows::kGameStroke) < 0.001f &&
              std::fabs(startLo - r870rows::kGamePumpStart * 1000.0f) < 2 * kFrameMs && std::fabs(startHi - r870rows::kGamePumpStart * 1000.0f) < 2 * kFrameMs &&
              std::fabs(homeLo - r870rows::kGamePumpHome * 1000.0f) < 2 * kFrameMs && std::fabs(homeHi - r870rows::kGamePumpHome * 1000.0f) < 2 * kFrameMs &&
              settledHi <= r870rows::kGamePumpSettled * 1000.0f + 1.0f && rideWorst < 0.001f && empties == 2 && std::fabs(openLo - k.travel) < 0.001f &&
              std::fabs(openHi - k.travel) < 0.001f && heldLo > 1300.0f && furthest < k.travel + 0.0005f && flights == 8 && hullWorst < 0.025f,
          "W2", what);
}

// W3: the shell's way in through the loading port, the game's seven (R870_partial.bin's three, R870_empty.bin's four): every frame from the mouth on
// within 1.5 mm and 1.5 degrees of the keys' way; the game's hiding it at the end of it. And the ejection port: the empty reload's shell lying in it on the
// bore's line (the row's portBase), brought in through the port's hole past portAt.
void W3(const std::string& survey) {
    if (!HaveRecordings(survey, {"R870_partial.bin", "R870_empty.bin", "R870_dry.bin"}, "W3", "the Uprising run's recordings of its reloads"))
        return;
    const shellload::Gun& g = r870rows::kShells;
    int pushes = 0, frames = 0, drops = 0;
    float worstOff = 0, worstTilt = 0, worstEnd = 0, worstPort = 0, nearestAt = 9;
    for (const char* name : {"R870_partial.bin", "R870_empty.bin", "R870_dry.bin"}) {
        const std::vector<RecFrame> r = ReadRecording(survey + "\\" + name);
        const bool dry = std::strcmp(name, "R870_dry.bin") == 0;
        bool in = false, port = false;
        float lastBase[3] = {};
        for (const RecFrame& fr : r) {
            if (!fr.body || !fr.shell)
                continue;
            float base[3], nose[3];
            const bool shown = ShellOnGun(fr, base, nose);
            const float tilt = Tilt(base, nose);
            // Up the loading port (R870_dry.bin's left out: its recording ends during its empty reload's tube): shown, under the receiver, from the mouth on.
            const bool loading = !dry && shown && std::fabs(base[0]) < 0.035f && base[1] < 0.0735f && base[2] > 0.36f && base[2] < 0.50f && nose[1] >= 0.0605f &&
                                 (in || tilt > 20.0f);
            if (loading) {
                if (!in)
                    ++pushes;
                in = true;
                // The keys' way nearest this base, and the tilt there.
                float bestOff = 9, bestTilt = 0;
                for (int k = 0; k + 1 < g.keys; ++k) {
                    const float* a = g.keyBase[k];
                    const float* b = g.keyBase[k + 1];
                    const float ab[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
                    const float l2 = ab[0] * ab[0] + ab[1] * ab[1] + ab[2] * ab[2];
                    float t = ((base[0] - a[0]) * ab[0] + (base[1] - a[1]) * ab[1] + (base[2] - a[2]) * ab[2]) / l2;
                    t = std::fmax(0.0f, std::fmin(1.0f, t));
                    const float q[3] = {a[0] + ab[0] * t, a[1] + ab[1] * t, a[2] + ab[2] * t};
                    if (const float d = Dist3(base, q); d < bestOff)
                        bestOff = d, bestTilt = g.keyTilt[k] + (g.keyTilt[k + 1] - g.keyTilt[k]) * t;
                }
                worstOff = std::fmax(worstOff, bestOff);
                worstTilt = std::fmax(worstTilt, std::fabs(tilt - bestTilt));
                std::memcpy(lastBase, base, sizeof(lastBase));
                ++frames;
            } else if (in) {
                in = false;
                worstEnd = std::fmax(worstEnd, Dist3(lastBase, g.keyBase[g.keys - 1]));
            }
            // In the ejection port: shown on the bore's line, the action open (the slide back), still (its base within 1 mm of the frame before's).
            const bool inPort = shown && base[1] > 0.1f && base[1] < 0.106f && std::fabs(base[2] - g.portBase[2]) < 0.003f && base[0] > -0.006f && SlideBack(fr) > 0.07f;
            if (shown && SlideBack(fr) > 0.07f && base[1] > 0.09f) {
                const float middle[3] = {(base[0] + nose[0]) * 0.5f, (base[1] + nose[1]) * 0.5f, (base[2] + nose[2]) * 0.5f};
                nearestAt = std::fmin(nearestAt, Dist3(middle, g.portAt));
            }
            if (inPort) {
                if (!port)
                    ++drops;
                port = true;
                worstPort = std::fmax(worstPort, Dist3(base, g.portBase));
            } else if (SlideBack(fr) < 0.07f) {
                port = false;
            }
        }
    }
    char what[500];
    std::snprintf(what, sizeof(what), "the game's shells up the loading port: %d pushes, %d frames from the mouth on, each within %.2f mm and %.2f degrees of the keys' way, "
                                      "each last shown within %.2f mm of the last key; its empty reloads' shells laid into the ejection port: %d, lying within %.2f mm of "
                                      "portBase, their middle %.1f mm from portAt on the way in",
                  pushes, frames, worstOff * 1000.0f, worstTilt, worstEnd * 1000.0f, drops, worstPort * 1000.0f, nearestAt * 1000.0f);
    Check(pushes == 7 && frames > 60 && worstOff < 0.0015f && worstTilt < 1.5f && worstEnd < 0.002f && drops == 2 && worstPort < 0.003f && nearestAt < 0.005f,
          "W3", what);
}

// K1: the kick, the game's fire clip: R870_empty.bin's shots on their frame against its pose the frame before each shot's first move (the row's: its first),
// R870_dry.bin's alike above their first frame's step; and the recoil table's row (src/recoilguns.h, from tools/recoil/kick.tsv: recorded) with them.
void K1(const std::string& survey) {
    struct Shot {
        float rise = 0, riseAt = 0, back = 0, backAt = 0, step = 0;
    };
    auto shotsOf = [&](const std::vector<RecFrame>& r) {
        std::vector<Shot> out;
        for (size_t s : Shots(r)) {
            Shot shot;
            float inverse[12];
            Invert3x4(r[s - 1].bone[r870rows::kFrameBone], inverse);
            for (size_t i = s; i < r.size() && r[i].ms - r[s].ms <= 300.0f; ++i) {
                if (!r[i].body)
                    continue;
                float d[12];
                Compose3x4(inverse, r[i].bone[r870rows::kFrameBone], d);
                const float rise = std::atan2(d[6], d[10]) * 57.2958f, back = -d[11] * 100.0f, t = r[i].ms - r[s].ms;
                if (i == s)
                    shot.step = rise;
                if (rise > shot.rise)
                    shot.rise = rise, shot.riseAt = t;
                if (back > shot.back)
                    shot.back = back, shot.backAt = t;
            }
            out.push_back(shot);
        }
        return out;
    };
    const std::vector<RecFrame> empty = ReadRecording(survey + "\\R870_empty.bin"), dry = ReadRecording(survey + "\\R870_dry.bin");
    const recoilguns::Row* row = recoilguns::ByName("870 MCS");
    const bool rowOk = row && row->body == r870rows::kBody && std::strcmp(row->shape, r870rows::kShape) == 0 && std::fabs(row->kick.back.peak - r870rows::kKickBack / 100.0f) < 1e-5f &&
                       row->kick.rise.peak > 0.0f && row->kick.rise.peak < r870rows::kKickRise && r870rows::kKickMeasured;
    if (empty.empty() || dry.empty()) {
        Skip("K1", "build\\survey\\R870_empty.bin and R870_dry.bin aren't there (the Uprising run's recordings of its shots)");
        char what[200];
        std::snprintf(what, sizeof(what), "the recoil table's row: recorded, its back the row's %.2f cm, its rise sized under the recording's %.2f degrees (%d)", r870rows::kKickBack,
                      r870rows::kKickRise, rowOk);
        Check(rowOk, "K1", what);
        return;
    }
    const std::vector<Shot> e = shotsOf(empty), d = shotsOf(dry);
    float riseLo = 9, riseHi = 0, clipLo = 9, clipHi = 0, stepLo = 9, stepHi = 0, dryStepLo = 9, dryStepHi = 0, backLo = 9, backHi = 0;
    for (size_t i = 0; i < e.size(); ++i) {
        riseLo = std::fmin(riseLo, e[i].rise), riseHi = std::fmax(riseHi, e[i].rise);
        stepLo = std::fmin(stepLo, e[i].step), stepHi = std::fmax(stepHi, e[i].step);
        clipLo = std::fmin(clipLo, e[i].rise - e[i].step), clipHi = std::fmax(clipHi, e[i].rise - e[i].step);
        if (i + 1 < e.size())
            backLo = std::fmin(backLo, e[i].back), backHi = std::fmax(backHi, e[i].back);
    }
    for (const Shot& s : d) {
        dryStepLo = std::fmin(dryStepLo, s.step), dryStepHi = std::fmax(dryStepHi, s.step);
        clipLo = std::fmin(clipLo, s.rise - s.step), clipHi = std::fmax(clipHi, s.rise - s.step);
    }
    const bool first = !e.empty() && std::fabs(e[0].rise - r870rows::kKickRise) < 0.05f && std::fabs(e[0].riseAt - r870rows::kKickRiseMs) < 15.0f &&
                       std::fabs(e[0].back - r870rows::kKickBack) < 0.05f && std::fabs(e[0].backAt - r870rows::kKickBackMs) < 15.0f;
    char what[600];
    std::snprintf(what, sizeof(what), "R870_empty.bin's %d shots up %.2f..%.2f degrees (its first %.2f at %.0f ms, %.2f cm back at %.0f ms: the row's %.2f, %.0f, %.2f, %.0f), "
                                      "back %.2f..%.2f cm on the four with a pump after them, their first frame's step %.2f..%.2f (the data's climb); R870_dry.bin's %d "
                                      "steps %.2f..%.2f; the clip's own turn above the step %.2f..%.2f in both; the table's row recorded (%d)",
                  static_cast<int>(e.size()), riseLo, riseHi, e.empty() ? 0.0f : e[0].rise, e.empty() ? 0.0f : e[0].riseAt, e.empty() ? 0.0f : e[0].back,
                  e.empty() ? 0.0f : e[0].backAt, r870rows::kKickRise, r870rows::kKickRiseMs, r870rows::kKickBack, r870rows::kKickBackMs, backLo, backHi, stepLo, stepHi,
                  static_cast<int>(d.size()), dryStepLo, dryStepHi, clipLo, clipHi, rowOk);
    Check(e.size() == 5 && d.size() == 5 && first && riseLo > 6.1f && riseHi < 6.6f && backLo > 1.3f && backHi < 1.8f && stepLo > 0.85f && stepHi < 1.05f &&
              dryStepLo > 1.8f && clipLo > 5.0f && clipHi < 5.8f && rowOk,
          "K1", what);
}

// B1: the bolt's face and the ejection port's shell (pump::BoltFace; hands.cpp lays a shell into the port only with the face behind where it lies, and
// draws it pushed on by the face as the action closes). Home the face is the mesh's (0.4928: hullOut and backAt agree with it); at the stop (7.54 cm)
// it lies behind the port's shell's base (portBase, the game's: on the bore's line in front of the open bolt), so the port takes one there as the game
// lays it; at the made point (7.06 cm) still in front of it, the port taking none (the bolt in its way: the fore-end let go of part way); the shell as
// drawn never in the bolt from the stop to home, its base inside the port's hole till it's chambered (home within 1.2 cm: hidden), its nose then past
// the receiver's front, in the chamber.
void B1() {
    const pump::Gun& k = r870rows::kSlide;
    const shellload::Gun& s = r870rows::kShells;
    const float home = pump::BoltFace(k, 0.0f), stop = pump::BoltFace(k, k.travel), made = pump::BoltFace(k, k.backAt);
    const float takes = home - s.portBase[2];  // drawn this far back the port takes a shell
    const float length = s.noseOnBone[2] - s.baseOnBone[2];
    float least = 1.0f, baseMost = 0.0f;
    for (int i = 0; i <= 1000; ++i) {
        const float drawn = k.travel - (k.travel - k.home) * static_cast<float>(i) / 1000.0f;  // the stop to where it's chambered and hidden
        const float face = pump::BoltFace(k, drawn), base = std::fmax(s.portBase[2], face);   // (hands.cpp's draw)
        least = std::fmin(least, base - face);
        baseMost = std::fmax(baseMost, base);
    }
    const float hiddenNose = pump::BoltFace(k, k.home) + length;
    char what[400];
    std::snprintf(what, sizeof(what), "the bolt's face home %.4f (the mesh's %.4f), at the stop %.4f, at the made point %.4f; the port's shell at %.4f: taken from %.1f mm "
                                      "back (the stop %.1f, the made point %.1f); drawn from the stop to home its base never behind the face (least %.2f mm), at most %.4f "
                                      "(the port's hole to 0.491), its nose %.4f as it's hidden (the receiver's front %.4f)",
                  home, r870rows::kBoltFace, stop, made, s.portBase[2], takes * 1000.0f, k.travel * 1000.0f, k.backAt * 1000.0f, least * 1000.0f, baseMost,
                  hiddenNose, r870rows::kReceiverFront);
    Check(std::fabs(home - r870rows::kBoltFace) < 1e-5f && stop <= s.portBase[2] && made > s.portBase[2] && takes > k.backAt && takes < k.travel &&
              least >= 0.0f && baseMost < 0.491f && hiddenNose > r870rows::kReceiverFront,
          "B1", what);
}

// ---- T1: the 870's trigger through a shot, as input.cpp's FireButton reads it ----
// Its tube shotgun's branches in their order (the hull's: the hands' TubeNeedsPump, a frame old as hands.cpp publishes it after FireButton; the count's
// TubeDry, this frame's: ammo.cpp's look comes first in the frame), its two latches (held off, sent: let go below a pull of 0.4), the game firing a press with
// a live shell chambered and the count seeing it 6 frames later (the session: the press at 11:28:04.819, "Shotgun: 1 fired" at .902). With nobody in the
// headset FireButton runs only on frames a film's pull is given (FireAlone); a film dropped mid-pull gives none after (as before), or one let go (now), and
// the next film's first frame may let the latches go as a fresh pull (FilmPullFresh, inputrules::FilmPullBegins).
struct TriggerRun {
    State s = FromCountPump(5);  // full: 4 in the tube, one chambered
    bool handsNeedsPump = false, heldOff = false, sent = false, buttonDown = false;
    int fireIn = -1;             // frames till the count sees the game's shot (-1 none on its way)
    int shots = 0, said = 0, presses = 0;
};
// One frame: the count's look, then FireButton (pull < 0: not called this frame), then the hands' word for the next. newRule: inputrules::TubeDrySaid.
void TriggerFrame(TriggerRun& r, float pull, bool newRule) {
    if (r.fireIn > 0 && --r.fireIn == 0) {
        r.shots += Fire(r.s, 1);
        r.fireIn = -1;
    }
    const bool countDry = OnPull(r.s, false) != Pull::kFires;
    if (pull >= 0.0f) {
        bool down = pull >= 0.6f;
        if (pull < 0.4f)
            r.heldOff = r.sent = false;
        if (down && !r.heldOff && r.handsNeedsPump) {
            r.heldOff = true;
            r.said += r.sent ? 0 : 1;
        } else if (down && !r.heldOff && countDry) {
            r.heldOff = true;
            r.said += (newRule ? inputrules::TubeDrySaid(r.sent, r.s.pump) : true) ? 1 : 0;
        }
        if (r.heldOff)
            down = false;
        if (down)
            r.sent = true;
        if (down && !r.buttonDown) {
            ++r.presses;
            if (!countDry && r.fireIn < 0)
                r.fireIn = 6;
        }
        r.buttonDown = down;
    }
    r.handsNeedsPump = OnPull(r.s, false) == Pull::kNeedsPump;
}
void T1() {
    // (a) a film's pull of 11 frames (0.15 s) from a full gun, then let go 40 frames, then a fresh pull of 11.
    auto pullThenFresh = [](bool newRule, int& saidFiring, int& saidFresh, int& shots, int& presses) {
        TriggerRun r;
        for (int f = 0; f < 3; ++f)
            TriggerFrame(r, 0.0f, newRule);
        for (int f = 0; f < 11; ++f)
            TriggerFrame(r, 1.0f, newRule);
        saidFiring = r.said;
        for (int f = 0; f < 40; ++f)
            TriggerFrame(r, 0.0f, newRule);
        const int before = r.said;
        for (int f = 0; f < 11; ++f)
            TriggerFrame(r, 1.0f, newRule);
        saidFresh = r.said - before;
        shots = r.shots, presses = r.presses;
    };
    int saidFiring = 0, saidFresh = 0, shots = 0, presses = 0, oldFiring = 0, oldFresh = 0, oldShots = 0, oldPresses = 0;
    pullThenFresh(true, saidFiring, saidFresh, shots, presses);
    pullThenFresh(false, oldFiring, oldFresh, oldShots, oldPresses);
    // (b) the film's pull dropped 8 frames in (after its shot: the look guard), FireButton then not called (no film's pull given); 50 frames on the next
    // film's pull of 11. letGo: the drop gives one frame let go; fresh: the next film's first frame lets the latches go.
    auto dropThenNext = [](bool letGo, bool fresh, int& saidNext, int& pressesNext) {
        TriggerRun r;
        for (int f = 0; f < 3; ++f)
            TriggerFrame(r, 0.0f, true);
        for (int f = 0; f < 8; ++f)
            TriggerFrame(r, 1.0f, true);
        TriggerFrame(r, letGo ? 0.0f : -1.0f, true);
        for (int f = 0; f < 50; ++f)
            TriggerFrame(r, -1.0f, true);
        const int said = r.said, presses = r.presses;
        for (int f = 0; f < 11; ++f) {
            if (f == 0 && fresh)
                r.heldOff = r.sent = false;  // (FilmPullFresh)
            TriggerFrame(r, 1.0f, true);
        }
        saidNext = r.said - said, pressesNext = r.presses - presses;
    };
    int bothSaid = 0, bothPresses = 0, letGoSaid = 0, letGoPresses = 0, freshSaid = 0, freshPresses = 0, neitherSaid = 0, neitherPresses = 0;
    dropThenNext(true, true, bothSaid, bothPresses);
    dropThenNext(true, false, letGoSaid, letGoPresses);
    dropThenNext(false, true, freshSaid, freshPresses);
    dropThenNext(false, false, neitherSaid, neitherPresses);
    char what[600];
    std::snprintf(what, sizeof(what),
                  "a film's pull from full: %d shot, %d press, refused aloud %d times while it's held (the old rule %d: the session's 11:28:04.902); let go, a fresh "
                  "pull refused aloud %d time, %d shot more (the old rule %d); dropped mid-pull, the next film's pull refused aloud %d time with both, %d with the "
                  "drop's frame let go, %d with its beginning fresh, %d with neither (pressing %d: the session's 11:28:08.568)",
                  shots, presses, saidFiring, oldFiring, saidFresh, shots - 1, oldFresh, bothSaid, letGoSaid, freshSaid, neitherSaid, neitherPresses);
    Check(shots == 1 && presses == 1 && saidFiring == 0 && oldFiring >= 1 && saidFresh == 1 && oldShots == 1 && bothSaid == 1 && letGoSaid == 1 &&
              freshSaid == 1 && neitherSaid == 0 && neitherPresses == 0 && bothPresses == 0 && letGoPresses == 0 && freshPresses == 0,
          "T1", what);
}

// ---- T2: X held on a full pump tube asks the game for nothing (shotgunammo::PumpTubeFull) ----
void T2() {
    State full = FromCountPump(5);  // 4 + 1
    State hull = full;
    Fire(hull, 1);  // a shot from full: the tube still 4, the hull chambered
    State empty = FromCountPump(0);
    empty.tube = 4;  // four pushed up an empty gun by hand: the chamber empty, the action closed
    State lifted = full;
    PumpBack(lifted);  // a stroke back: the live shell thrown out, one onto the carrier (3 in the tube)
    State three = FromCountPump(4);
    State m1014 = FromCount(5);  // the M1014 full
    const bool fullAsks = !PumpTubeFull(full, 4), hullAsks = !PumpTubeFull(hull, 4), emptyAsks = !PumpTubeFull(empty, 4);
    const bool liftedAsks = !PumpTubeFull(lifted, 4), threeAsks = !PumpTubeFull(three, 4), m1014Asks = !PumpTubeFull(m1014, 4);
    char what[400];
    std::snprintf(what, sizeof(what),
                  "X held asks the game's own reload (1) or nothing (0) with the 870's tube full: a live shell chambered %d, its hull %d (the tube %d), the "
                  "chamber empty %d; one short (a shell on the carrier, %d in the tube) %d, 3 in the tube %d; the M1014 full %d (as before)",
                  fullAsks, hullAsks, hull.tube, emptyAsks, lifted.tube, liftedAsks, threeAsks, m1014Asks);
    Check(!fullAsks && !hullAsks && hull.tube == 4 && hull.chamber == Chamber::kSpent && !emptyAsks && lifted.tube == 3 && lifted.lifted && liftedAsks &&
              threeAsks && m1014Asks,
          "T2", what);
}

// ---- The sources as this program's own tree has them (its ..\src: the worktree's when it's a worktree's build, wherever it's run from) ----
std::string OwnSources() {
    char self[MAX_PATH] = {};
    GetModuleFileNameA(nullptr, self, MAX_PATH);
    std::string path = self;
    for (int up = 0; up < 2; ++up) {
        const size_t slash = path.find_last_of("\\/");
        if (slash == std::string::npos)
            return "src";
        path.resize(slash);
    }
    return path + "\\src";
}
std::string ReadSource(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());
    return text;
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}

// S4: the 870's shells by hand refused in play till its own hand on a shell is fitted (r870rows.h kShellHoldFitted false; skin.cpp's HeldTube::holdUnfitted
// on its row and TubeHoldsFitted's static_assert; TubeShellsRefused refusing it but for "unfitted 1"; hands.cpp's shells by hand off for it, its fore-end
// still by hand): the owner's rule of 2026-12-02, never a hand he finds wrong (the game's own holds the 870's shell 3.2 cm and 64 to 75 degrees off the
// pinch). And the port's shell by the bolt's face (B1's, in hands.cpp): laid in only with the face behind it, drawn pushed on by it.
void S4(const std::string& src) {
    const std::string hands = ReadSource(src + "\\hands.cpp"), skin = ReadSource(src + "\\skin.cpp");
    if (hands.empty() || skin.empty()) {
        Skip("S4", ("no " + src + "\\hands.cpp or skin.cpp").c_str());
        return;
    }
    const bool rows = !r870rows::kShellHoldFitted && Has(skin, "    bool holdUnfitted = false;\n};") && Has(skin, "!r870rows::kShellHoldFitted},") &&
                      Has(skin, "if (tube.gun != &shellload::kM1014 && !tube.holdUnfitted)") && Has(skin, "static_assert(TubeHoldsFitted(), ");
    const size_t at = skin.find("bool TubeShellsRefused() {");
    const size_t unfitted = skin.find("if (g_unfitted.load(std::memory_order_relaxed)) {", at), refused = skin.find("return true;", at);
    const bool refuse = at != std::string::npos && unfitted != std::string::npos && refused != std::string::npos && unfitted < refused &&
                        skin.find("if (!tube || !tube->holdUnfitted)", at) < unfitted;
    const bool off = Has(hands, "const bool shellsRefused = live && skin::TubeShellsRefused();") &&
                     Has(hands, "sf.active = live && t.gun && !gunLeftHands && !shellsRefused;") &&
                     Has(hands, "pf.active = pumpGun && live && t.gun && !gunLeftHands && ammo::TubePump();");
    const bool port = Has(hands, "pump::BoltFace(*portPump, g_pumpDrawn) <= gun->portBase[2]") &&
                      Has(hands, "port[11] += std::fmax(pump::BoltFace(*pumpNow, g_pumpDrawn) - tubeGun->portBase[2], 0.0f);");
    char what[400];
    std::snprintf(what, sizeof(what), "%s: its hand on a shell not fitted, its row refusing its shells by hand and every tube row but the M1014's held so %d; "
                                      "refused but for \"unfitted 1\" %d; hands.cpp's shells by hand off for it, its fore-end still by hand %d; the port's shell by "
                                      "the bolt's face %d",
                  src.c_str(), rows, refuse, off, port);
    Check(rows && refuse && off && port, "S4", what);
}

// S5: the session of 2026-12-02's two faults and its state line, where the code has them (T1 and T2 model them): input.cpp's FireButton holds the pump's
// pull that fired off without a word in its TubeDry branch as in its hull's (inputrules::TubeDrySaid round TubeDryPull and its line); XButton's X held on a
// full pump tube (ammo::TubePumpFull) with nothing the game would take (no dropped gun, no prompt: its pickup and the prompt's use as before) asks for
// nothing and sends no R, before the branch that asks, and that branch says why when the tube is full all the same (pickups off: R may be the game's
// pickup, so it goes as before; its old line otherwise); ammo.cpp publishes the hull and the full tube; hands.cpp's state line says "a fired hull
// chambered" where it said "the chamber empty".
void S5(const std::string& src) {
    const std::string input = ReadSource(src + "\\input.cpp"), ammo = ReadSource(src + "\\ammo.cpp"), hands = ReadSource(src + "\\hands.cpp");
    if (input.empty() || ammo.empty() || hands.empty()) {
        Skip("S5", ("no " + src + "\\input.cpp, ammo.cpp or hands.cpp").c_str());
        return;
    }
    const size_t dry = input.find("} else if (down && !g_fireHeldOff && hands::TubeDry()) {");
    const size_t next = dry == std::string::npos ? std::string::npos : input.find("} else if", dry + 10);
    const std::string branch = dry == std::string::npos ? std::string() : input.substr(dry, next == std::string::npos ? std::string::npos : next - dry);
    const size_t gate = branch.find("if (inputrules::TubeDrySaid(g_pullSent, ammo::TubePump())) {"), pull = branch.find("hands::TubeDryPull();"),
                 line = branch.find("nothing to fire in the shotgun (its shells by hand)");
    const bool trigger = !branch.empty() && branch.find("g_fireHeldOff = true;") < gate && gate < pull && pull < line && line != std::string::npos;
    const size_t full = input.find("} else if (x && !g_xHeld && now - g_xSince >= kHoldForReload && hands::TubeInHand() && ammo::TubePumpFull() && "
                                   "pickups::GameWouldTake() == 0) {");
    const size_t asks = input.find("} else if (x && !g_xHeld && now - g_xSince >= kHoldForReload && hands::TubeInHand()) {");
    const std::string fullBranch = full == std::string::npos || asks == std::string::npos || asks < full ? std::string() : input.substr(full, asks - full);
    const bool xFull = !fullBranch.empty() && fullBranch.find("g_xHeld = true;") != std::string::npos && fullBranch.find("TubeAsk") == std::string::npos &&
                       fullBranch.find("PressR") == std::string::npos && fullBranch.find("g_tubeRAt") == std::string::npos;
    // (... and the branch that asks says why when the tube is full all the same: a dropped gun, a prompt, or pickups off, where R may be the game's pickup
    // and goes as before: the review of 2026-12-02, so a session run without pickups.txt sees why the full gun was reloaded.)
    const size_t asksEnd = asks == std::string::npos ? std::string::npos : input.find("} else if", asks + 10);
    const std::string asksBranch = asks == std::string::npos ? std::string() : input.substr(asks, asksEnd == std::string::npos ? std::string::npos : asksEnd - asks);
    const size_t whyFull = asksBranch.find("if (ammo::TubePumpFull()) {"), whyAsk = asksBranch.find("ammo::TubeAsk(true);");
    const bool xWhy = whyFull != std::string::npos && whyAsk != std::string::npos && whyAsk < whyFull &&
                      asksBranch.find("what the game would take isn't known (pickups off", whyFull) != std::string::npos &&
                      asksBranch.find("the game's own reload asked for (R in %llu ms, once its hidden round is out of the game's count)", whyFull) !=
                          std::string::npos;
    const bool published = Has(ammo, "g_tubeHull.store(live && t.state.chamber == shotgunammo::Chamber::kSpent, std::memory_order_relaxed);") &&
                           Has(ammo, "g_tubePumpFull.store(live && shotgunammo::PumpTubeFull(t.state, t.capacity), std::memory_order_relaxed);");
    const bool words = Has(hands, "ammo::TubeChambered() ? \"one chambered\" : ammo::TubeHullChambered() ? \"a fired hull chambered\" : \"the chamber empty\",");
    char what[500];
    std::snprintf(what, sizeof(what), "%s: FireButton's TubeDry branch holds the pump's pull that fired off without a word %d; X held on a full pump tube asks "
                                      "nothing, before the branch that asks %d, which says why when it asks all the same (pickups off: R may be a pickup) %d; "
                                      "ammo.cpp publishes the hull and the full tube %d; hands.cpp's state line says the hull %d",
                  src.c_str(), trigger, xFull, xWhy, published, words);
    Check(trigger && xFull && xWhy && published && words, "S5", what);
}

// S6: the sources (this program's own ..\src, as S4): hands.cpp's LauncherSupport slides the 870's hold point by the hands' distance (pump::Slide, after the
// steer's own reach and before GiveSteer) and never keeps the steer for the fore-end (no SteerFor, no coast of its own: the owner's "resistance to my aim",
// 2026-12-03, 28 of 53 seconds kept); pump.h has no SteerFor left.
void S6(const std::string& src) {
    const std::string hands = ReadSource(src + "\\hands.cpp"), pumpH = ReadSource(src + "\\pump.h");
    if (hands.empty() || pumpH.empty()) {
        Skip("S6", ("no " + src + "\\hands.cpp or pump.h").c_str());
        return;
    }
    const size_t fn = hands.find("void LauncherSupport(skin::HandTargets& t, int side,");
    const size_t fnEnd = fn == std::string::npos ? std::string::npos : hands.find("\n}\n", fn);
    const std::string body = fn == std::string::npos ? std::string() : hands.substr(fn, fnEnd == std::string::npos ? std::string::npos : fnEnd - fn);
    const size_t steering = body.find("if (!steering)"), slide = body.find("if (skin::HeldTubePump())\n        pump::Slide(model, between);"),
                 give = body.find("GiveSteer(model, apart, between, triggerTurn, headTurn);");
    const bool slid = steering != std::string::npos && slide != std::string::npos && give != std::string::npos && steering < slide && slide < give;
    const bool neverKept = body.find("coast") == std::string::npos && hands.find("SteerFor") == std::string::npos && hands.find("g_pumpPlace") == std::string::npos &&
                           pumpH.find("SteerFor") == std::string::npos;
    char what[400];
    std::snprintf(what, sizeof(what), "%s: LauncherSupport slides the 870's hold point (pump::Slide) once it steers, before GiveSteer %d; nothing keeps the steer "
                                      "for the fore-end (no SteerFor, no coast in LauncherSupport, none in pump.h) %d",
                  src.c_str(), slid, neverKept);
    Check(slid && neverKept, "S6", what);
}

// S7: the sources (as S4): weapon.txt "pumpbyhand" on without its line (the owner tried the 870 and wants it, 2026-12-03): skin.cpp's g_pumpByHand starts
// true and the word's default is 1, so no line keeps it on and "pumpbyhand 0" (the number after the word) turns it off; KindOn and PumpByHand read it.
void S7(const std::string& src) {
    const std::string skin = ReadSource(src + "\\skin.cpp");
    if (skin.empty()) {
        Skip("S7", ("no " + src + "\\skin.cpp").c_str());
        return;
    }
    const bool start = Has(skin, "std::atomic<bool> g_pumpByHand{true};") && !Has(skin, "std::atomic<bool> g_pumpByHand{false};");
    const bool word = Has(skin, "    int pumpByHand = 1;") && !Has(skin, "    int pumpByHand = 0;") &&
                      Has(skin, "if (const char* pb = weaponwords::WordAt(line, \"pumpbyhand\")) {\n            pumpByHand = 1;\n            sscanf_s(pb + 10, \"%d\", &pumpByHand);") &&
                      Has(skin, "if (g_pumpByHand.exchange(pumpByHand != 0) != (pumpByHand != 0))");
    const bool read = Has(skin, "    case kOptInPump:\n        return g_pumpByHand.load(std::memory_order_relaxed);") &&
                      Has(skin, "bool PumpByHand() {\n    return g_pumpByHand.load(std::memory_order_relaxed);");
    char what[300];
    std::snprintf(what, sizeof(what), "%s: pumpbyhand on from the start (%d) and without its line, \"pumpbyhand 0\" off (%d); the 870's row and PumpByHand read it (%d)",
                  src.c_str(), start, word, read);
    Check(start && word && read, "S7", what);
}

}  // namespace

// --rest <folder>: the 870's dumps' palettes at rest (the blueprint's skeleton, r870rows.h), so tools that pose a dump by its palette (gunbodyfit, gunshape)
// have the gun as the game draws it at rest: gamesounds --mesh writes each bone as the identity. The body's and its depth pass's bones (0 the trigger, 1
// the carrier, 2 the slide, 3 the frame at the identity; the depth pass's 4 the shell), the shell's own draw's bone 0, the dots' bone 0 (the frame's).
int WriteRest(const std::string& dir) {
    auto put = [&](unsigned count, unsigned start, const std::vector<const float*>& rests) {
        std::vector<float> palette(4096 / sizeof(float), 0.0f);
        for (size_t b = 0; b < palette.size() / 12; ++b) {
            const float* at = b < rests.size() ? rests[b] : nullptr;
            float* m = &palette[b * 12];
            m[0] = m[5] = m[10] = 1.0f;
            if (at)
                m[3] = at[0], m[7] = at[1], m[11] = at[2];
        }
        const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
        if (!std::ifstream(stem + "vb0.bin")) {
            std::printf("pumptest --rest: no dump %u/%u in %s (gamesounds --mesh weapons/remington870/remington870mcs_1p_mesh --out %s first)\n", count, start,
                        dir.c_str(), dir.c_str());
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("pumptest --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    const float* none = nullptr;
    const std::vector<const float*> body = {r870rows::kTriggerRest, r870rows::kLifterRest, r870rows::kSlideRest, none};
    std::vector<const float*> depth = body;
    depth.push_back(r870rows::kShellRest);
    const bool ok = put(r870rows::kBody, r870rows::kBodyStart, body) && put(r870rows::kDepth, r870rows::kDepth, depth) &&
                    put(r870rows::kShellCount, r870rows::kShellStart, {r870rows::kShellRest}) && put(r870rows::kDotsCount, r870rows::kDotsStart, {none});
    return ok ? 0 : 1;
}

int main(int argc, char** argv) {
    if (argc > 2 && std::strcmp(argv[1], "--rest") == 0)
        return WriteRest(argv[2]);
    const std::string dir = argc > 1 ? argv[1] : "build";
    const std::string src = argc > 2 ? argv[2] : OwnSources();
    P1(), P2(), P3(), P4(), P5(), P6(), P7(), P8(), P9(), P10();
    H1(), H2(), H3(), H4(), H5(), H6(), H7(), H8(), H9(), H10(), H11(), H12(), H13(), H14(), H15(), H16();
    S1(), S2(), S3(), S4(src), S5(src), S6(src), S7(src);
    T1(), T2();
    B1();
    R1(), R2();
    M1(dir);
    E1(dir);
    const std::string survey = dir + "\\survey";
    W1(survey), W2(survey), W3(survey), K1(survey);
    std::printf("pumptest: %d of %d passed, %d skipped\n", g_counted - g_failed, g_counted, g_skipped);
    return g_failed;
}
