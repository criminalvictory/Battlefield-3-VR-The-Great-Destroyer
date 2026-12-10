// The M98B (Operation Guillotine's bank, a pickup) as a held gun, and the turn bolt by hand, without the game: its rows (src/m98brows.h) and the turn
// bolt family's (src/turnbolts.h) against the guns' own meshes as the game's files have them, the bolt by hand on its own module (src/turnbolt.cpp: not
// wired into play yet), and the places in the sources that make the M98B the mod's only with weapon.txt "m98b 1". Each check prints PASS or FAIL (or
// SKIP), then the totals; the exit code is the number failed.
//   T1  the rows in order: the knob in the family's box; the bolt's derived numbers (a case out before a live round, both before the next round rises at
//       the bolt's face behind the top round's base, that before the stop); its sights the ballistic scope's line at the muzzle's distance, up 0; its
//       muzzle the flash suppressor's front; the scope's power the game's zoom (tan 27.5 / tan 2.9); the stand-in palms the M4A1's (the left raised to
//       its fore-end); every row it can't know yet unmeasured
//   T2  the family's table: three guns, each its own body, its handle out of the right, the game's own bolt cycle after a shot and its empty reload in
//       order in their waves, the feed's travel; the M98B's row the rows' own
//   B1  the bolt by the right hand on its knob: turned up (unlocked once), drawn back (the fired case thrown at the case's length, the next round up at
//       the feed), its stop; home (chambered), turned down (locked): it fires once, then not
//   B2  the same by the left hand reaching over the top (either hand), its fist's middle off the knob's
//   B3  pulled back still turned down: it stays home (blocked, said once)
//   B4  a short stroke (5 cm and home): nothing thrown or fed, the fired case still in, no shot
//   B5  a live round cycled: thrown live only past the whole round's length, the next one fed and chambered
//   B6  an empty magazine: the case out, nothing up, home on an empty chamber: no shot
//   B7  turned down off home: it won't (blocked), the lift kept
//   B8  let go of part way: it stays; taken again, it goes on; the other hand can't take it while one has it
//   B9  the geometry: the bolt's move at rest the identity; the knob through it its KnobAt; turned up it rises about the bore at its own distance; the lift
//       read back from its place
//   S1  the sources (beside this program's build: ..\src, or the folder given): its kHeldKinds row opt-in by its own word (kOptInM98b 5, after the
//       launchers' kOptInJavelin 3 and kOptInM320Alone 4; KindOn), the word read where it stands alone and said, off without the line; one opt-in row
//       each of the five; no magazine row; its spread row (19, the table's last); the ballistic scope's sight row refused till the eye (BallisticWhyNot),
//       its name, and it and its points in gunbodies::kAttach taken only with the M98B in hand (HeldSight::onlyOn: every place that takes a sight's
//       draw or an attachment asks SightOn or AttachOn, so with m98b off the scope is no gun's, as before its rows); its flash suppressor, bipod and
//       rounds' draw in kHeldParts; its name (gunprofile.h's row 22, after the SCAR-H's 19, the Javelin's 20
//       and the standalone M320's 21), its recoil row (body 17274, shape m98b), its kick row, its shape recipe, its body and gunbodyfit's row; its clips
//       in gamesounds' cuts at m98brows.h's times; the bolt module called by nothing in play (hands.cpp and skin.cpp never call turnbolt::Update) and
//       refused by m98brows.h's static_assert
//   M1  the rows against its mesh (build\mesh_17274_0_*, mesh_552_17274_*, mesh_17826_17826_*: gamesounds --mesh, then m98btest --rest): its draws and
//       their bones, its magazine's box, its trigger, its knob, its bolt's front, the bore, the muzzle brake's front, the port's opening, its rounds
//   M2  its attachments' own meshes (build\gamemesh\<mesh>\: the ballistic scope's glass, the flash suppressor's length, the bipod's bones and legs, the
//       general sights' line)
//   M3  the grip and the fore-end against the M4A1's in-game dump (build\mesh_22194_312_*): where the stand-in palms lie on the M98B
//   F1  the family's rows against the M40A5's and the SV-98's meshes (build\gamemesh\m40a5_1p_mesh\, sv98_1p_mesh\): the knob, the bolt's front, the bore,
//       and the magazine's top round (its base and tip: its vertices on the rounds' bone 0 plus that bone's rest, the row's roundsRest), as M1 the M98B's
// The mesh checks are skipped, each with the command that makes its files, where those aren't there.
// Usage: m98btest [build folder [src folder]]   (the dumps' folder: build by default; the sources: this program's ..\src by default)
//        m98btest --rest <folder>               (writes the M98B dumps' palettes at rest: gamesounds --mesh writes each bone as the identity)

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "../src/gunprofile.h"
#include "../src/m98brows.h"
#include "../src/turnbolt.h"
#include "../src/turnbolts.h"

namespace {

int g_failed = 0, g_counted = 0, g_skipped = 0;

void Check(bool ok, const char* row, const char* what) {
    ++g_counted;
    if (!ok)
        ++g_failed;
    std::printf("%s %s %s\n", ok ? "PASS" : "FAIL", row, what);
}
void Skip(const char* row, const char* why) {
    ++g_skipped;
    std::printf("SKIP %s %s\n", row, why);
}
bool Near(float a, float b, float tol) {
    return std::fabs(a - b) <= tol;
}
constexpr float kDegrees = 57.29578f;

// ---------------------------------------------------------------- T: the rows

void T1() {
    using namespace m98brows;
    const turnbolts::Bolt* b = turnbolts::For("M98B");
    const bool knob = b && kKnob[0] >= b->knobMin[0] && kKnob[0] <= b->knobMax[0] && kKnob[1] >= b->knobMin[1] && kKnob[1] <= b->knobMax[1] &&
                      kKnob[2] >= b->knobMin[2] && kKnob[2] <= b->knobMax[2] && kKnob[0] < -0.05f;  // (on the ball, out of the gun's RIGHT)
    const bool order = kCaseOut < kRoundOut && kRoundOut <= kFeedFrom && kFeedFrom < kTravel && Near(kFeedFrom, kBoltFront - kTopRoundBase, 1e-6f) &&
                       Near(kTravel - kFeedFrom, 0.005f, 1e-6f) && Near(kCaseOut, kRoundLength * 0.740f, 1e-6f) && kRoundOut == kRoundLength;
    const bool bolt = kBolt.axis[0] == kBore[0] && kBolt.axis[1] == kBore[1] && kBolt.knob[2] == kKnob[2] && Near(kBolt.lift * kDegrees, 60.0f, 0.01f) &&
                      kBolt.travel == kTravel && kBolt.caseOut == kCaseOut && kBolt.roundOut == kRoundOut && kBolt.feedFrom == kFeedFrom;
    const bool sights = kUp == 0.0f && Near(kSights[1], kScopeSocket[1] + kScopeEyepiece[1], 0.0002f) && kSights[2] == kMuzzle[2];
    const bool muzzle = Near(kMuzzle[2], kFlashSocket[2] + kFlashLength, 0.0002f) && Near(kMuzzle[1], kFlashSocket[1], 0.001f) &&
                        kMuzzle[2] > kBareMuzzle[2] && Near(kBareMuzzle[1], kBore[1], 0.0005f);
    const float power = std::tan(27.5f / kDegrees) / std::tan(kScopeFov * 0.5f / kDegrees);
    const bool scope = Near(kScopePower, power, 0.01f) && Near(kScopeWorld, 1.0f / std::tan(kScopeFov * 0.5f / kDegrees), 0.01f) &&
                       Near(kScopeWeapon, 1.0f / std::tan(7.5f / kDegrees), 0.001f);
    const bool palms = std::memcmp(kStandInRightPalm, kM4a1RightPalm, sizeof(kM4a1RightPalm)) == 0 && kStandInLeftPalm[0] == kM4a1LeftPalm[0] &&
                       kStandInLeftPalm[2] == kM4a1LeftPalm[2] && Near(kStandInLeftPalm[1] - kForeEndBottom, kM4a1LeftPalm[1] - kM4a1HandguardBottom, 1e-6f);
    const bool port = kPort[2] > kPortRear && kPort[2] < kPortFront && Near(kPort[2], (kPortRear + kPortFront) * 0.5f, 0.0005f) && kPort[0] < 0.0f;
    const bool unmeasured = !kPalmsMeasured && !kEyeMeasured && !kKickMeasured && !kBoltMeasured && !kMagByHand && !kScopeEyeMeasured;
    char what[700];
    std::snprintf(what, sizeof(what), "the knob (%.4f %.4f %.4f) on the family's ball %d; a case out at %.4f, a round %.4f, the next up %.4f, the stop %.4f %d; the "
                                      "bolt's row %d; its sights the scope's line y %.4f at z %.4f, up 0 %d; its muzzle the flash suppressor's front %.4f %d; the "
                                      "scope %.2fx (the game's zoom %.3f) %d; the stand-in palms %d; the port %d; unmeasured %d",
                  kKnob[0], kKnob[1], kKnob[2], knob, kCaseOut, kRoundOut, kFeedFrom, kTravel, order, bolt, kSights[1], kSights[2], sights, kMuzzle[2],
                  muzzle, kScopePower, power, scope, palms, port, unmeasured);
    Check(knob && order && bolt && sights && muzzle && scope && palms && port && unmeasured, "T1", what);
}

void T2() {
    bool ok = std::size(turnbolts::kBolts) == 3;
    for (size_t i = 0; i < std::size(turnbolts::kBolts); ++i) {
        const turnbolts::Bolt& b = turnbolts::kBolts[i];
        bool own = true;
        for (size_t j = i + 1; j < std::size(turnbolts::kBolts); ++j)
            own = own && turnbolts::kBolts[j].body != b.body;
        const bool right = b.knobMax[0] < -0.02f && b.knobMin[0] < b.knobMax[0] && b.knobMin[1] < b.knobMax[1] && b.knobMin[2] < b.knobMax[2];
        const bool belowBore = (b.knobMin[1] + b.knobMax[1]) * 0.5f < b.bore[1];
        const bool bones = b.frameBone != b.slideBone && b.slideBone != b.magBone && b.magBone != b.triggerBone && b.frameBone >= 0 && b.frameBone < 4 &&
                           b.slideBone >= 0 && b.slideBone < 4 && b.magBone >= 0 && b.magBone < 4 && b.triggerBone >= 0 && b.triggerBone < 4;
        const bool cycle = !b.boltWave || (b.up > 0.0f && b.up < b.stop && b.stop < b.forward && b.forward < b.down);
        const bool empty = b.emptyWave && b.emptyOpen > 0.0f && b.emptyOpen < b.emptyOut && b.emptyOut < b.emptyIn && b.emptyIn < b.emptyForward &&
                           b.emptyForward < b.emptyDown;
        const bool feed = turnbolts::FeedTravel(b) > 0.05f && turnbolts::FeedTravel(b) < 0.15f && b.topRound[1] > b.topRound[0];
        const bool data = b.boltTime > 1.0f && b.boltTime < 1.4f && b.capacity > 1 && b.speed > 400.0f && turnbolts::For(b.gun) == &b;
        ok = ok && own && right && belowBore && bones && cycle && empty && feed && data;
        std::printf("    %-6s body %5u frame %d bolt %d magazine %d, knob x %.4f..%.4f y %.4f..%.4f z %.4f..%.4f, bore y %.4f, bolt's front %.4f, feed %.4f; "
                    "its bolt %.2f s; %s\n",
                    b.gun, b.body, b.frameBone, b.slideBone, b.magBone, b.knobMin[0], b.knobMax[0], b.knobMin[1], b.knobMax[1], b.knobMin[2], b.knobMax[2],
                    b.bore[1], b.boltFront, turnbolts::FeedTravel(b), b.boltTime, b.built);
    }
    ok = ok && turnbolts::For(nullptr) == nullptr && turnbolts::For("M98") == nullptr && turnbolts::For("M98B") == &turnbolts::kBolts[0];
    Check(ok, "T2", "the family: three guns, each its own body and palette, its handle out of the right below its bore, its bolt cycle (up, stop, forward, down) "
                    "and its empty reload (open, out, in, forward, down) in order in their waves, the feed's travel; the M98B's row the rows' own "
                    "(m98brows.h's static_assert)");
}

// ---------------------------------------------------------------- B: the bolt by hand (turnbolt.cpp)

constexpr float kDt = 1.0f / 72.0f;
// The gun's frame in the view's space: anywhere, turned a little.
const float kGunPose[12] = {0.9848f, 0.0f, 0.1736f, 0.05f, 0.0f, 1.0f, 0.0f, -0.2f, -0.1736f, 0.0f, 0.9848f, -0.6f};

void ToView(const float* onGun, float* inView) {
    for (int i = 0; i < 3; ++i)
        inView[i] = kGunPose[i * 4] * onGun[0] + kGunPose[i * 4 + 1] * onGun[1] + kGunPose[i * 4 + 2] * onGun[2] + kGunPose[i * 4 + 3];
}
// Where the fist's middle is with the bolt at lift and back: a point off the knob's middle by grip (on the frame at rest), carried with the bolt.
void HandAt(const float* grip, float lift, float back, float* inView) {
    float m[12], p[3];
    turnbolt::BoltMove(m98brows::kBolt, lift, back, m);
    const float at[3] = {m98brows::kKnob[0] + grip[0], m98brows::kKnob[1] + grip[1], m98brows::kKnob[2] + grip[2]};
    for (int i = 0; i < 3; ++i)
        p[i] = m[i * 4] * at[0] + m[i * 4 + 1] * at[1] + m[i * 4 + 2] * at[2] + m[i * 4 + 3];
    ToView(p, inView);
}
turnbolt::Frame Base(int side, int magazine) {
    turnbolt::Frame f;
    f.dt = kDt;
    f.gun = &m98brows::kBolt;
    f.gunTracked = true;
    std::memcpy(f.gunPose, kGunPose, sizeof(f.gunPose));
    f.side = side;
    f.magazine = magazine;
    return f;
}

struct Cycle {
    bool taken = false;
    int unlocked = 0, thrown = 0, fed = 0, home = 0, chambered = 0, turnedDown = 0, blocked = 0;
    turnbolt::Chamber thrownWhat = turnbolt::Chamber::kEmpty;
    float thrownAt = 0.0f, fedAt = 0.0f, mostBack = 0.0f, mostLift = 0.0f;
    turnbolt::Result last;
};
void Note(Cycle& c, const turnbolt::Result& r) {
    c.taken = c.taken || r.taken;
    c.unlocked += r.unlocked, c.home += r.home, c.chambered += r.chambered, c.turnedDown += r.turnedDown, c.blocked += r.blocked;
    if (r.thrown) {
        ++c.thrown;
        c.thrownWhat = r.thrownWhat;
        c.thrownAt = r.back;
    }
    if (r.fed) {
        ++c.fed;
        c.fedAt = r.back;
    }
    c.mostBack = std::max(c.mostBack, r.back);
    c.mostLift = std::max(c.mostLift, r.lift);
    c.last = r;
}
// The hand on the knob through a cycle: taken, turned up to lift, drawn back to back, forward, down; by that side, its fist's middle off the knob by
// grip, with magazine rounds in the magazine. Steps of 2 degrees and 1 mm.
Cycle Run(int side, const float* grip, float lift, float back, int magazine, bool forward = true, bool down = true) {
    Cycle c;
    turnbolt::Frame f = Base(side, magazine);
    HandAt(grip, 0.0f, 0.0f, f.hand);
    Note(c, turnbolt::Update(f));
    f.squeeze = 1.0f;
    Note(c, turnbolt::Update(f));
    const float step = 2.0f / kDegrees;
    for (float l = step; l <= lift + 1e-4f; l += step) {
        HandAt(grip, std::min(l, lift), 0.0f, f.hand);
        Note(c, turnbolt::Update(f));
    }
    for (float b = 0.001f; b <= back + 1e-5f; b += 0.001f) {
        HandAt(grip, lift, std::min(b, back), f.hand);
        Note(c, turnbolt::Update(f));
    }
    if (forward)
        for (float b = back; b >= -1e-5f; b -= 0.001f) {
            HandAt(grip, lift, std::max(b, 0.0f), f.hand);
            Note(c, turnbolt::Update(f));
        }
    if (forward && down)
        for (float l = lift; l >= -1e-4f; l -= step) {
            HandAt(grip, std::max(l, 0.0f), 0.0f, f.hand);
            Note(c, turnbolt::Update(f));
        }
    return c;
}
const float kOnKnob[3] = {0.0f, 0.0f, 0.0f};
// The left hand reaching over the top: its fist's middle above the knob and toward the gun (its palm down on the ball).
const float kOverTop[3] = {0.006f, 0.012f, -0.004f};

void B1B2(int side, const float* grip, const char* row) {
    using namespace m98brows;
    turnbolt::Reset(turnbolt::Chamber::kFired);
    const float lift = kBolt.lift;
    Cycle c = Run(side, grip, lift, kTravel, 5);
    const bool fires = c.last.locked && c.last.canFire && turnbolt::Fire() && !turnbolt::Now().canFire && !turnbolt::Fire();
    char what[500];
    std::snprintf(what, sizeof(what), "the %s hand: taken %d, unlocked %d at %.1f degrees, the fired case thrown %d (%d) at %.4f m (its %.4f), the next up %d at "
                                      "%.4f (%.4f), its stop %.4f, home %d chambered %d, turned down %d, locked %d: it fires once %d",
                  side ? "right" : "left", c.taken, c.unlocked, c.mostLift * kDegrees, c.thrown, static_cast<int>(c.thrownWhat), c.thrownAt, kCaseOut, c.fed,
                  c.fedAt, kFeedFrom, c.mostBack, c.home, c.chambered, c.turnedDown, c.last.locked, fires);
    Check(c.taken && c.unlocked == 1 && c.thrown == 1 && c.thrownWhat == turnbolt::Chamber::kFired && Near(c.thrownAt, kCaseOut, 0.0011f) && c.fed == 1 &&
              Near(c.fedAt, kFeedFrom, 0.0011f) && Near(c.mostBack, kTravel, 0.0011f) && c.home == 1 && c.chambered == 1 && c.turnedDown == 1 && c.blocked == 0 &&
              fires,
          row, what);
}

void B3() {
    turnbolt::Reset(turnbolt::Chamber::kFired);
    turnbolt::Frame f = Base(1, 5);
    HandAt(kOnKnob, 0.0f, 0.0f, f.hand);
    turnbolt::Update(f);
    f.squeeze = 1.0f;
    turnbolt::Result r = turnbolt::Update(f);
    const bool taken = r.taken;
    int blocked = 0;
    float most = 0.0f;
    for (int i = 1; i <= 30; ++i) {
        const float onGun[3] = {m98brows::kKnob[0], m98brows::kKnob[1], m98brows::kKnob[2] - 0.001f * i};
        ToView(onGun, f.hand);
        r = turnbolt::Update(f);
        blocked += r.blocked;
        most = std::max(most, r.back);
    }
    char what[200];
    std::snprintf(what, sizeof(what), "the hand pulled 3 cm back on the bolt still down: taken %d, it came back %.4f m, blocked said %d, locked %d", taken, most, blocked,
                  r.locked);
    Check(taken && most == 0.0f && blocked == 1 && r.locked && r.chamber == turnbolt::Chamber::kFired, "B3", what);
}

void B4() {
    turnbolt::Reset(turnbolt::Chamber::kFired);
    Cycle c = Run(1, kOnKnob, m98brows::kBolt.lift, 0.05f, 5);
    char what[200];
    std::snprintf(what, sizeof(what), "a stroke of 5 cm and home: thrown %d, up %d, home %d, the chamber %d (the fired case still in), locked %d, can fire %d", c.thrown,
                  c.fed, c.home, static_cast<int>(c.last.chamber), c.last.locked, c.last.canFire);
    Check(c.thrown == 0 && c.fed == 0 && c.home == 1 && c.last.chamber == turnbolt::Chamber::kFired && c.last.locked && !c.last.canFire && !turnbolt::Fire(),
          "B4", what);
}

void B5() {
    using namespace m98brows;
    turnbolt::Reset(turnbolt::Chamber::kLive);
    Cycle c = Run(1, kOnKnob, kBolt.lift, kTravel, 5);
    char what[300];
    std::snprintf(what, sizeof(what), "a live round cycled: thrown %d (%d, live 1) at %.4f (the round's %.4f, the case's %.4f), the next up %d, chambered %d, can fire %d",
                  c.thrown, static_cast<int>(c.thrownWhat), c.thrownAt, kRoundOut, kCaseOut, c.fed, c.chambered, c.last.canFire);
    Check(c.thrown == 1 && c.thrownWhat == turnbolt::Chamber::kLive && Near(c.thrownAt, kRoundOut, 0.0011f) && c.fed == 1 && c.chambered == 1 && c.last.canFire,
          "B5", what);
}

void B6() {
    using namespace m98brows;
    turnbolt::Reset(turnbolt::Chamber::kFired);
    Cycle c = Run(0, kOverTop, kBolt.lift, kTravel, 0);
    char what[200];
    std::snprintf(what, sizeof(what), "the magazine empty: the case thrown %d, up %d, home %d chambered %d, the chamber %d, locked %d, can fire %d", c.thrown, c.fed,
                  c.home, c.chambered, static_cast<int>(c.last.chamber), c.last.locked, c.last.canFire);
    Check(c.thrown == 1 && c.fed == 0 && c.home == 1 && c.chambered == 0 && c.last.chamber == turnbolt::Chamber::kEmpty && c.last.locked && !c.last.canFire &&
              !turnbolt::Fire(),
          "B6", what);
}

void B7() {
    using namespace m98brows;
    turnbolt::Reset(turnbolt::Chamber::kFired);
    Cycle c = Run(1, kOnKnob, kBolt.lift, 0.03f, 5, false);
    // The hand turned 30 degrees down with the bolt 3 cm back.
    turnbolt::Frame f = Base(1, 5);
    f.squeeze = 1.0f;
    int blocked = 0;
    turnbolt::Result r;
    for (int i = 1; i <= 15; ++i) {
        HandAt(kOnKnob, kBolt.lift - 2.0f * i / kDegrees, 0.03f, f.hand);
        r = turnbolt::Update(f);
        blocked += r.blocked;
    }
    char what[200];
    std::snprintf(what, sizeof(what), "turned down 30 degrees with the bolt %.4f back: blocked said %d, its lift kept %.1f degrees, locked %d", r.back, blocked,
                  r.lift * kDegrees, r.locked);
    Check(c.taken && Near(r.back, 0.03f, 0.0011f) && blocked == 1 && Near(r.lift, kBolt.lift, 1e-4f) && !r.locked, "B7", what);
}

void B8() {
    using namespace m98brows;
    turnbolt::Reset(turnbolt::Chamber::kFired);
    Cycle c = Run(1, kOnKnob, kBolt.lift, 0.06f, 5, false);
    // The other hand at the knob while the right has it: nothing.
    turnbolt::Frame other = Base(0, 5);
    HandAt(kOnKnob, kBolt.lift, 0.06f, other.hand);
    turnbolt::Update(other);
    other.squeeze = 1.0f;
    const turnbolt::Result o = turnbolt::Update(other);
    const bool kept = !o.taken && o.held && o.side == 1;
    // Let go: it stays.
    turnbolt::Frame f = Base(1, 5);
    HandAt(kOnKnob, kBolt.lift, 0.06f, f.hand);
    f.squeeze = 0.0f;
    const turnbolt::Result let = turnbolt::Update(f);
    other.squeeze = 0.0f;
    turnbolt::Update(other);
    const turnbolt::Result after = turnbolt::Now();
    // Taken again by the left (a fresh squeeze there now): it goes on, back to its stop.
    turnbolt::Frame l = Base(0, 5);
    HandAt(kOverTop, kBolt.lift, 0.06f, l.hand);
    turnbolt::Update(l);
    l.squeeze = 1.0f;
    const turnbolt::Result again = turnbolt::Update(l);
    float most = 0.0f;
    bool fed = false;
    for (float b = 0.061f; b <= kTravel + 1e-5f; b += 0.001f) {
        HandAt(kOverTop, kBolt.lift, std::min(b, kTravel), l.hand);
        const turnbolt::Result r = turnbolt::Update(l);
        most = std::max(most, r.back);
        fed = fed || r.fed;
    }
    char what[300];
    std::snprintf(what, sizeof(what), "the other hand's squeeze while the right has it taken nothing %d; let go at %.4f: let go %d, it stays %.4f (lift %.1f degrees); taken "
                                      "again by the left %d, on to %.4f, the next up %d",
                  kept, c.last.back, let.letGo, after.back, after.lift * kDegrees, again.taken, most, fed);
    Check(kept && let.letGo && Near(after.back, 0.06f, 0.0011f) && Near(after.lift, kBolt.lift, 1e-4f) && !after.held && again.taken && again.side == 0 &&
              Near(most, kTravel, 0.0011f) && fed,
          "B8", what);
    turnbolt::Reset(turnbolt::Chamber::kEmpty);
}

void B9() {
    using namespace m98brows;
    float m[12];
    turnbolt::BoltMove(kBolt, 0.0f, 0.0f, m);
    const float id[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    bool identity = true;
    for (int i = 0; i < 12; ++i)
        identity = identity && Near(m[i], id[i], 1e-6f);
    float up[3], back[3], moved[3];
    turnbolt::KnobAt(kBolt, kBolt.lift, 0.0f, up);
    turnbolt::KnobAt(kBolt, kBolt.lift, kTravel, back);
    turnbolt::BoltMove(kBolt, kBolt.lift, kTravel, m);
    for (int i = 0; i < 3; ++i)
        moved[i] = m[i * 4] * kKnob[0] + m[i * 4 + 1] * kKnob[1] + m[i * 4 + 2] * kKnob[2] + m[i * 4 + 3];
    const float r0 = std::hypot(kKnob[0] - kBore[0], kKnob[1] - kBore[1]), r1 = std::hypot(up[0] - kBore[0], up[1] - kBore[1]);
    const float lifted = turnbolt::LiftOf(kBolt, up);
    const bool same = Near(moved[0], back[0], 1e-5f) && Near(moved[1], back[1], 1e-5f) && Near(moved[2], back[2], 1e-5f);
    char what[300];
    std::snprintf(what, sizeof(what), "the move at rest the identity %d; turned up the knob (%.4f %.4f) from (%.4f %.4f): %.4f from the bore (%.4f), its lift read back "
                                      "%.2f degrees; back %.4f along z; the move's knob its KnobAt %d",
                  identity, up[0], up[1], kKnob[0], kKnob[1], r1, r0, lifted * kDegrees, kKnob[2] - back[2], same);
    Check(identity && up[1] > kKnob[1] + 0.03f && Near(r0, r1, 1e-5f) && Near(lifted, kBolt.lift, 1e-4f) && Near(kKnob[2] - back[2], kTravel, 1e-6f) &&
              Near(up[2], kKnob[2], 1e-6f) && same,
          "B9", what);
}

// ---------------------------------------------------------------- S: the sources

std::string ReadText(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    std::string out;
    for (char c : s.str())
        if (c != '\r')
            out += c;
    return out;
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}

void S1(const std::string& src) {
    const std::string skin = ReadText(src + "\\skin.cpp");
    if (skin.empty()) {
        Skip("S1", ("no " + src + "\\skin.cpp").c_str());
        return;
    }
    const std::string tools = src + "\\..\\tools";
    const bool row = Has(skin, "m98brows::kShape, m98brows::kBodyStart, -1, 0, 0.0f, !m98brows::kPalmsMeasured, !m98brows::kEyeMeasured, kOptInM98b},") &&
                     Has(skin, "m98brows::kStandInLeftPalm[2]}, nullptr, m98brows::kDepth, m98brows::kSpreadRow,") &&
                     Has(skin, "static_assert(M98bReloadTheGames(), ");
    const bool kindOn = Has(skin, "case kOptInM98b:\n        return g_m98b.load");
    const bool word = Has(skin, "weaponwords::WordAt(line, \"m98b\")") && Has(skin, "if (g_m98b.exchange(m98b != 0) != (m98b != 0))") &&
                      Has(skin, "std::atomic<bool> g_m98b{false};") && Has(skin, "    int m98b = 0;");
    // (Its opt-in value after the launchers' since their merge: main's kOptInJavelin 3 and kOptInM320Alone 4, the M98B's 5; one row each of the five.)
    const bool counted = Has(skin, "return pump == 1 && scarh == 1 && javelin == 1 && m320 == 1 && m98b == 1;") &&
                         Has(skin, "constexpr int kOptInPump = 1, kOptInScarh = 2, kOptInJavelin = 3, kOptInM320Alone = 4;\nconstexpr int kOptInM98b = 5;");
    const bool spread = Has(skin, "m98brows::kSpeed},  // the M98B (m98brows::kSpreadRow)") &&
                        (Has(skin, "std::size(kGuns) == m98brows::kSpreadRow + 1") ||
                         Has(skin, "m98brows::kSpreadRow + 1 == asvalrows::kSpreadRow")) &&  // (the AS Val's row after it since 2026-12-09)
                        Has(skin, "scarhrows::kSpreadRow + 1 == m98brows::kSpreadRow");
    const bool sight = Has(skin, "m98brows::kScopeRadius, m98brows::kScopePower, nullptr, {}, {}, false, BallisticMarksOn, BallisticWhyNot, m98brows::kBody},") &&
                       Has(skin, "\"ballistic scope\"};") && Has(skin, "constexpr const scopemarks::Marks* BallisticMarksOn(unsigned) {\n    return nullptr;");
    // The ballistic scope's sight row and its points in gunbodies::kAttach only with the M98B the gun in hand, lying or flying (HeldSight::onlyOn, its
    // body): with "m98b" off no gun is, so in a switch's 30 frames from a held gun to the game's own M98B its scope is no sight and no attachment of
    // that gun's, as before its rows (the review of 2026-12-02). Every place that takes a sight's draw or an attachment asks it: the lying gun's own
    // draws, the sight's own draw's row, the see-through pass's draws, the attachments seen, the glass seen for recoil, the lens; no bare AttachFor.
    size_t bare = 0;
    for (size_t at = skin.find("gunbodies::AttachFor("); at != std::string::npos; at = skin.find("gunbodies::AttachFor(", at + 1))
        ++bare;
    const bool onlyOn = Has(skin, "    unsigned onlyOn = 0;\n};") && Has(skin, "    return !s.onlyOn || s.onlyOn == gunBody;") &&
                        Has(skin, "static_assert(SightsOnlyOnHeldGuns(), ") &&
                        Has(skin, "if (!SightOn(s, gunBody) && s.body.indexCount == a->count && s.body.startIndex == a->start && s.body.baseVertex == a->base)") &&
                        bare == 1 && Has(skin, "if (body || AttachOn(key.indexCount, key.startIndex, key.baseVertex, kind.bodyIndices) ||") &&
                        Has(skin, "        if (!SightOn(sight, kind.bodyIndices))\n            continue;  // (a sight only another gun carries: not this one's)") &&
                        Has(skin, "theirs[n] = SightOn(s, gunBody) && (key == s.glass ||") && Has(skin, "if (SightOn(sight, gunBody) && (key == sight.glass ||") &&
                        Has(skin, "if (const gunbodies::Attach* a = AttachOn(count, start, base, kind.bodyIndices)) {") &&
                        Has(skin, "if (!(here == kHeldSights[n].body) || !SightOn(kHeldSights[n], kind.bodyIndices))") &&
                        Has(skin, "const int ownRow = SightOwnRow(here, frameNow, kind.bodyIndices);") &&
                        Has(skin, "                if (!SightOn(sight, kind.bodyIndices))\n                    continue;\n                const bool body = here == sight.body") &&
                        Has(skin, "HeldSightsOwn(thisDraw, frameNow, kind.bodyIndices)");
    // Its parts drawn apart, its own from their first draw: the flash suppressor, the bipod, and its rounds' draw (no magazine row names it: lying or
    // flying, it would be its own only once seen still on it, never after the game's reload carried the top round out; the review of 2026-12-02).
    const bool parts = Has(skin, "{m98brows::kBody, m98brows::kFlashDraw[0], m98brows::kFlashDraw[1]},") &&
                       Has(skin, "{m98brows::kBody, m98brows::kBipodDepth[0], m98brows::kBipodDepth[1]},") &&
                       Has(skin, "{m98brows::kBody, m98brows::kRoundsCount, m98brows::kRoundsStart},");
    const std::string profile = ReadText(src + "\\gunprofile.h"), recoil = ReadText(src + "\\recoilguns.h"), recipes = ReadText(src + "\\shaperecipes.h"),
                      bodies = ReadText(src + "\\gunbodies.h"), sounds = ReadText(tools + "\\gamesounds.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv"),
                      fit = ReadText(tools + "\\gunbodyfit.cpp"), hands = ReadText(src + "\\hands.cpp"), casings = ReadText(src + "\\casings.cpp");
    // (Its name row 22 since the launchers' merge: after the SCAR-H's 19, the Javelin's 20 and the standalone M320's 21, theirs as they were.)
    const bool name = Has(profile, "{\"m98b\", \"M98B\"}") && gunprofile::RowOf("m98b") == 22 && std::strcmp(gunprofile::NameOf("m98b"), "M98B") == 0 &&
                      gunprofile::RowOf("scarh") == 19 && gunprofile::RowOf("javelin") == gunprofile::kJavelinRow && gunprofile::kJavelinRow == 20 &&
                      gunprofile::RowOf("m320alone") == gunprofile::kM320AloneRow && gunprofile::kM320AloneRow == 21;
    const bool others = name && Has(recoil, "{\"M98B\", \"weapons/model98b/model_98b\", \"m98b\", recoil::Kind::kBolt, 17274,") &&
                        Has(kick, "M98B\tweapons/model98b/model_98b\tbolt\t17274\tm98b\tphysics") && Has(recipes, "{\"m98b\",") &&
                        Has(bodies, "\"m98b\"") && Has(fit, "{\"m98b\", \"M98B\",") && Has(fit, "\"the ballistic scope\"") &&
                        !Has(casings, "{\"m98b\"");  // (no casings at the shot: the case is the bolt's)
    char cut[6][200];
    std::snprintf(cut[0], sizeof(cut[0]), "{\"bolt_up\", \"m98b\", kM98bBolt, %.3f, %.3f,", m98brows::kBoltUpFrom, m98brows::kBoltUpTo);
    std::snprintf(cut[1], sizeof(cut[1]), "{\"bolt_back\", \"m98b\", kM98bBolt, %.3f, %.3f,", m98brows::kBoltBackFrom, m98brows::kBoltBackTo);
    std::snprintf(cut[2], sizeof(cut[2]), "{\"bolt_fwd\", \"m98b\", kM98bBolt, %.3f, %.3f,", m98brows::kBoltFwdFrom, m98brows::kBoltFwdTo);
    std::snprintf(cut[3], sizeof(cut[3]), "{\"bolt_down\", \"m98b\", kM98bBolt, %.3f, %.3f,", m98brows::kBoltDownFrom, m98brows::kBoltDownTo);
    std::snprintf(cut[4], sizeof(cut[4]), "{\"mag_out\", \"m98b\", kM98bShort, %.3f, %.3f,", m98brows::kMagOutFrom, m98brows::kMagOutTo);
    std::snprintf(cut[5], sizeof(cut[5]), "{\"mag_in\", \"m98b\", kM98bShort, %.3f, %.3f,", m98brows::kMagInFrom, m98brows::kMagInTo);
    bool clips = Has(sounds, "kM98bBolt = \"sound/m98b_reload_bolt_wave\"") && Has(sounds, "kM98bShort = \"sound/m98b_reload_short_wave\"");
    for (const auto& c : cut)
        clips = clips && Has(sounds, c);
    // The bolt by hand: built, tested here, called by nothing in play (its numbers derived: m98brows::kBoltMeasured and its static_assert).
    const bool unwired = !Has(hands, "turnbolt::") && !Has(skin, "turnbolt::Update") && !Has(skin, "turnbolt::Fire") &&
                         Has(ReadText(src + "\\m98brows.h"), "static_assert(!kBoltMeasured, ");
    char what[800];
    std::snprintf(what, sizeof(what), "%s: the row opt-in, no magazine, its reload the game's %d; KindOn by its own word %d; the word read alone, said, off without the "
                                      "line %d; one opt-in row each of the five, its value 5 %d; its spread row the table's last %d; the ballistic scope's row refused till its "
                                      "eye, its name %d; its rows only with the M98B in hand (no bare AttachFor: %zu) %d; its flash suppressor, bipod and rounds with it "
                                      "%d; its name (row 22: %d), recoil row, kick row, shape recipe, body, gunbodyfit's rows, no casings %d; "
                                      "its six clips at its times %d; the bolt by hand called by nothing in play, refused by its static_assert %d",
                  src.c_str(), row, kindOn, word, counted, spread, sight, bare, onlyOn, parts, name, others, clips, unwired);
    Check(row && kindOn && word && counted && spread && sight && onlyOn && parts && others && clips && unwired, "S1", what);
}

// ---------------------------------------------------------------- M: the meshes

struct Vertex {
    float p[3];
    int bone;
};
float Half(uint16_t h) {
    const uint32_t s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    float v;
    if (e == 0)
        v = std::ldexp(static_cast<float>(m), -24);
    else if (e == 31)
        v = INFINITY;
    else
        v = std::ldexp(static_cast<float>(m | 0x400), static_cast<int>(e) - 25);
    return s ? -v : v;
}
std::string ReadBytes(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
}
// A dump's vertices as its draw's triangles use them (each by its heaviest bone, stride 48 or 16; 32 a rigid draw's, bone 0), moved by its bones' rest.
bool LoadDraw(const std::string& dir, unsigned count, unsigned start, const float (*rest)[3], int restCount, std::vector<Vertex>& out) {
    const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
    const std::string vb = ReadBytes(stem + "vb0.bin"), ib = ReadBytes(stem + "ib.bin"), dump = ReadBytes(stem + "dump.txt");
    if (vb.empty() || ib.empty() || dump.empty())
        return false;
    std::istringstream words(dump);
    std::string w;
    unsigned stride = 0, offset = 0;
    while (words >> w)
        if (w == "stride") {
            words >> stride >> w >> offset;
            break;
        }
    if (!stride)
        return false;
    std::vector<bool> seen(65536, false);
    out.clear();
    for (unsigned k = 0; k < count; ++k) {
        if ((start + k) * 2 + 2 > ib.size())
            return false;
        uint16_t v;
        std::memcpy(&v, ib.data() + (start + k) * 2, 2);
        if (seen[v])
            continue;
        seen[v] = true;
        const size_t at = offset + static_cast<size_t>(v) * stride;
        if (at + stride > vb.size())
            return false;
        uint16_t h[3];
        std::memcpy(h, vb.data() + at, 6);
        Vertex x{{Half(h[0]), Half(h[1]), Half(h[2])}, 0};
        if (stride == 48 || stride == 16) {
            const uint8_t* bi = reinterpret_cast<const uint8_t*>(vb.data() + at + 8);
            const uint8_t* bw = reinterpret_cast<const uint8_t*>(vb.data() + at + 12);
            int best = 0;
            for (int j = 1; j < 4; ++j)
                if (bw[j] > bw[best])
                    best = j;
            x.bone = bi[best];
        }
        if (rest && x.bone < restCount)
            for (int i = 0; i < 3; ++i)
                x.p[i] += rest[x.bone][i];
        out.push_back(x);
    }
    return true;
}
struct Box {
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    int n = 0;
    void Add(const float* p) {
        for (int i = 0; i < 3; ++i)
            lo[i] = std::min(lo[i], p[i]), hi[i] = std::max(hi[i], p[i]);
        ++n;
    }
};
template <class Keep>
Box BoxOf(const std::vector<Vertex>& vs, Keep keep) {
    Box b;
    for (const Vertex& v : vs)
        if (keep(v))
            b.Add(v.p);
    return b;
}
bool BoxNear(const Box& b, const float* lo, const float* hi, float tol) {
    for (int i = 0; i < 3; ++i)
        if (!Near(b.lo[i], lo[i], tol) || !Near(b.hi[i], hi[i], tol))
            return false;
    return b.n > 0;
}
// The middle of the barrel's slice at z (its frame's vertices within 4 mm of z and 2.5 cm of the bore's x): the top's and the bottom's middle.
float BoreAt(const std::vector<Vertex>& vs, int frame, float z) {
    const Box b = BoxOf(vs, [&](const Vertex& v) { return v.bone == frame && std::fabs(v.p[2] - z) < 0.004f && std::fabs(v.p[0]) < 0.025f; });
    return b.n ? (b.lo[1] + b.hi[1]) * 0.5f : -1.0f;
}

void M1(const std::string& dir) {
    using namespace m98brows;
    const float body[4][3] = {{kMagRest[0], kMagRest[1], kMagRest[2]}, {kTriggerRest[0], kTriggerRest[1], kTriggerRest[2]},
                              {kBoltRest[0], kBoltRest[1], kBoltRest[2]}, {0, 0, 0}};
    const float rounds[2][3] = {{kRoundsRest[0], kRoundsRest[1], kRoundsRest[2]}, {kPhysicRest[0], kPhysicRest[1], kPhysicRest[2]}};
    std::vector<Vertex> vs, rs, depth;
    if (!LoadDraw(dir, kBody, kBodyStart, body, 4, vs) || !LoadDraw(dir, kRoundsCount, kRoundsStart, rounds, 2, rs) || !LoadDraw(dir, kDepth, kDepth, nullptr, 0, depth)) {
        Skip("M1", ("no M98B dumps in " + dir + " (gamesounds --mesh weapons/model98b/model_98b_1p_mesh --out " + dir + ", then m98btest --rest " + dir + ")").c_str());
        return;
    }
    int bones[6] = {};
    for (const Vertex& v : vs)
        if (v.bone >= 0 && v.bone < 4)
            ++bones[v.bone];
    for (const Vertex& v : depth)
        if (v.bone == kDepthRounds || v.bone == kDepthPhysic)
            ++bones[v.bone];
    const Box magOwn = BoxOf(vs, [](const Vertex& v) { return v.bone == kMagBone; });
    float ownLo[3], ownHi[3];
    bool magBox = magOwn.n > 0;
    for (int i = 0; i < 3; ++i) {
        ownLo[i] = magOwn.lo[i] - kMagRest[i], ownHi[i] = magOwn.hi[i] - kMagRest[i];
        magBox = magBox && Near(ownLo[i], kBoxMin[i], 0.0006f) && Near(ownHi[i], kBoxMax[i], 0.0006f);
    }
    const Box trigger = BoxOf(vs, [](const Vertex& v) { return v.bone == kTriggerBone; });
    const bool triggerOk = trigger.n > 0 && trigger.hi[0] - trigger.lo[0] < 0.015f && trigger.lo[2] > 0.39f && trigger.hi[2] < 0.42f && trigger.hi[2] < magOwn.lo[2];
    const turnbolts::Bolt* family = turnbolts::For("M98B");
    const Box knob = BoxOf(vs, [](const Vertex& v) { return v.bone == kBoltBone && v.p[0] < -0.03f; });
    const Box bolt = BoxOf(vs, [](const Vertex& v) { return v.bone == kBoltBone; });
    const bool knobOk = family && BoxNear(knob, family->knobMin, family->knobMax, 0.0006f) && Near(bolt.hi[2], kBoltFront, 0.0006f);
    // The bore: the barrel's middle at three places.
    const float bore[3] = {BoreAt(vs, kFrameBone, 0.66f), BoreAt(vs, kFrameBone, 0.85f), BoreAt(vs, kFrameBone, 1.38f)};
    const bool boreOk = Near(bore[0], kBore[1], 0.001f) && Near(bore[1], kBore[1], 0.001f) && Near(bore[2], kBore[1], 0.001f);
    const Box all = BoxOf(vs, [](const Vertex& v) { return v.bone == kFrameBone; });
    const Box brake = BoxOf(vs, [](const Vertex& v) { return v.bone == kFrameBone && v.p[2] > 1.44f; });
    const bool muzzleOk = Near(all.hi[2], kBareMuzzle[2], 0.0006f) && Near((brake.lo[1] + brake.hi[1]) * 0.5f, kBareMuzzle[1], 0.0006f);
    // The port: the right wall's opening, its rear and front edges' vertices on x -0.0218 between y 0.073 and 0.093.
    const Box rear = BoxOf(vs, [](const Vertex& v) { return v.bone == kFrameBone && Near(v.p[2], kPortRear, 0.0004f) && v.p[0] < -0.012f && v.p[1] > 0.072f; });
    const Box front = BoxOf(vs, [](const Vertex& v) { return v.bone == kFrameBone && Near(v.p[2], kPortFront, 0.0004f) && v.p[0] < -0.012f && v.p[1] > 0.072f; });
    const bool portOk = rear.n > 0 && front.n > 0 && Near(rear.lo[0], kPort[0], 0.0005f) && Near(front.lo[0], kPort[0], 0.0005f) && kPort[1] > rear.lo[1] &&
                        kPort[1] < rear.hi[1];
    const Box top = BoxOf(rs, [](const Vertex& v) { return v.bone == 0; });
    const Box fed = BoxOf(rs, [](const Vertex& v) { return v.bone == 1; });
    const bool roundsOk = Near(top.lo[2], kTopRoundBase, 0.0006f) && Near(top.hi[2] - top.lo[2], kRoundLength, 0.0006f) && fed.n > 0 &&
                          top.lo[1] > magOwn.lo[1] && top.hi[1] < kBore[1];
    char what[900];
    std::snprintf(what, sizeof(what), "its draws (bones' vertices %d %d %d %d, the depth pass's rounds %d and Wep_Physic1 %d); the magazine's own box %d; the trigger z "
                                      "%.4f..%.4f %d; the knob (%.4f %.4f %.4f)..(%.4f %.4f %.4f), the bolt's front %.4f %d; the bore y %.4f %.4f %.4f %d; the brake's "
                                      "front z %.4f round y %.4f %d; the port's edges %d; the top round z %.4f..%.4f, the fed one's %d %d",
                  bones[0], bones[1], bones[2], bones[3], bones[4], bones[5], magBox, trigger.lo[2], trigger.hi[2], triggerOk, knob.lo[0], knob.lo[1], knob.lo[2],
                  knob.hi[0], knob.hi[1], knob.hi[2], bolt.hi[2], knobOk, bore[0], bore[1], bore[2], boreOk, all.hi[2], (brake.lo[1] + brake.hi[1]) * 0.5f,
                  muzzleOk, portOk, top.lo[2], top.hi[2], fed.n, roundsOk);
    Check(bones[0] > 0 && bones[1] > 0 && bones[2] > 0 && bones[3] > 0 && bones[4] > 0 && bones[5] > 0 && magBox && triggerOk && knobOk && boreOk && muzzleOk &&
              portOk && roundsOk,
          "M1", what);
}

void M2(const std::string& dir) {
    using namespace m98brows;
    const std::string scope = dir + "\\gamemesh\\ballistic_scope_1p_mesh", flash = dir + "\\gamemesh\\flashsuppressor_1p_mesh",
                      bipod = dir + "\\gamemesh\\bipod_1p_mesh", back = dir + "\\gamemesh\\general_back_sight_1p_mesh",
                      front = dir + "\\gamemesh\\general_front_sight_1p_mesh";
    std::vector<Vertex> glass, fs, bp, bd, fd;
    if (!LoadDraw(scope, kScopeGlass[0], kScopeGlass[1], nullptr, 0, glass) || !LoadDraw(flash, kFlashDraw[0], kFlashDraw[1], nullptr, 0, fs) ||
        !LoadDraw(bipod, kBipodDraw[0], kBipodDraw[1], nullptr, 0, bp) || !LoadDraw(back, 48, 3198, nullptr, 0, bd) || !LoadDraw(front, 24, 576, nullptr, 0, fd)) {
        Skip("M2", ("no attachments' dumps in " + dir + "\\gamemesh (gamesounds --mesh weapons/accessories/<ballistic_scope/ballistic_scope_1p_mesh, "
                    "flashsuppressor/flashsuppressor_1p_mesh, bipod/bipod_1p_mesh, general_sight/general_back_sight_1p_mesh, "
                    "general_sight/general_front_sight_1p_mesh> --out " + dir + "\\gamemesh\\<its name>)").c_str());
        return;
    }
    // The eyepiece: the glass's rearmost flat ring.
    const Box eye = BoxOf(glass, [](const Vertex& v) { return v.p[2] < 0.0f; });
    float most = 0.0f;
    for (const Vertex& v : glass)
        if (v.p[2] < 0.0f)
            most = std::max(most, std::hypot(v.p[0] - kScopeEyepiece[0], v.p[1] - kScopeEyepiece[1]));
    const bool eyeOk = Near(eye.lo[2], kScopeEyepiece[2], 0.0003f) && Near(eye.hi[2], kScopeEyepiece[2], 0.0003f) &&
                       Near((eye.lo[0] + eye.hi[0]) * 0.5f, kScopeEyepiece[0], 0.0005f) && Near((eye.lo[1] + eye.hi[1]) * 0.5f, kScopeEyepiece[1], 0.0005f) &&
                       Near(most, kScopeRadius, 0.0006f);
    const Box f = BoxOf(fs, [](const Vertex&) { return true; });
    const bool flashOk = Near(f.hi[2], kFlashLength, 0.0005f) && Near((f.lo[1] + f.hi[1]) * 0.5f + kFlashSocket[1], kMuzzle[1], 0.0006f);
    const Box base = BoxOf(bp, [](const Vertex& v) { return v.bone == 0; });
    const Box legA = BoxOf(bp, [](const Vertex& v) { return v.bone == 1; });
    const Box legB = BoxOf(bp, [](const Vertex& v) { return v.bone == 2; });
    const float legLength = legA.hi[0] - legA.lo[0];
    const bool bipodOk = base.n > 0 && legA.n > 0 && legB.n > 0 && Near(legLength, 0.2123f, 0.001f) && Near(legB.hi[0] - legB.lo[0], legLength, 0.001f);
    // The irons the game draws with no optic (never in the campaign): the rear dots' and the front dot's height, the line's fall.
    const Box rd = BoxOf(bd, [](const Vertex&) { return true; });
    const Box fdot = BoxOf(fd, [](const Vertex&) { return true; });
    const float rearY = kScopeSocket[1] + (rd.lo[1] + rd.hi[1]) * 0.5f, rearZ = 0.348283f + (rd.lo[2] + rd.hi[2]) * 0.5f;
    const float frontY = kScopeSocket[1] + (fdot.lo[1] + fdot.hi[1]) * 0.5f, frontZ = 0.858186f + (fdot.lo[2] + fdot.hi[2]) * 0.5f;
    const float fall = std::atan((rearY - frontY) / (frontZ - rearZ)) * kDegrees;
    const bool ironsOk = Near(fall, 0.19f, 0.02f) && Near(rearY, 0.1302f, 0.0005f) && Near(frontY, 0.1284f, 0.0005f);
    char what[600];
    std::snprintf(what, sizeof(what), "the scope's eyepiece z %.4f round (%.4f %.4f), %.4f across %d; the flash suppressor %.4f long, its front y %.4f %d; the bipod's legs "
                                      "%.4f long (its base %d vertices) %d; the bare irons' line %.3f degrees below z (rear y %.4f, front %.4f) %d",
                  eye.lo[2], (eye.lo[0] + eye.hi[0]) * 0.5f, (eye.lo[1] + eye.hi[1]) * 0.5f, most, eyeOk, f.hi[2], (f.lo[1] + f.hi[1]) * 0.5f + kFlashSocket[1],
                  flashOk, legLength, base.n, bipodOk, fall, rearY, frontY, ironsOk);
    Check(eyeOk && flashOk && bipodOk && ironsOk, "M2", what);
}

void M3(const std::string& dir) {
    using namespace m98brows;
    const float m4Rest[4][3] = {{0.0f, -0.0281f, -0.0296f}, {-0.0176f, -0.0958f, 0.4148f}, {0, 0, 0}, {0.0f, 0.1087f, 0.3382f}};
    const float body[4][3] = {{kMagRest[0], kMagRest[1], kMagRest[2]}, {kTriggerRest[0], kTriggerRest[1], kTriggerRest[2]},
                              {kBoltRest[0], kBoltRest[1], kBoltRest[2]}, {0, 0, 0}};
    std::vector<Vertex> m4, m98;
    if (!LoadDraw(dir, 22194, 312, m4Rest, 4, m4) || !LoadDraw(dir, kBody, kBodyStart, body, 4, m98)) {
        Skip("M3", ("no M4A1 dump (mesh_22194_312_*, the project's own) or M98B dump in " + dir).c_str());
        return;
    }
    bool grips = true;
    char sections[300] = {};
    int at = 0;
    for (const float y : {-0.06f, -0.08f}) {
        const Box gm = BoxOf(m4, [&](const Vertex& v) { return v.bone == 2 && std::fabs(v.p[1] - y) < 0.004f && v.p[2] > 0.18f && v.p[2] < 0.40f && std::fabs(v.p[0]) < 0.02f; });
        const Box gs = BoxOf(m98, [&](const Vertex& v) { return v.bone == kFrameBone && std::fabs(v.p[1] - y) < 0.004f && v.p[2] > 0.18f && v.p[2] < 0.42f && std::fabs(v.p[0]) < 0.03f; });
        grips = grips && gm.n > 0 && gs.n > 0 && Near(gs.lo[2], gm.lo[2], 0.012f) && Near(gs.hi[2], gm.hi[2], 0.03f);
        at += std::snprintf(sections + at, sizeof(sections) - at, "y %.2f: the M98B's z %.4f..%.4f, the M4A1's %.4f..%.4f; ", y, gs.lo[2], gs.hi[2], gm.lo[2], gm.hi[2]);
    }
    const Box fore = BoxOf(m98, [](const Vertex& v) { return v.bone == kFrameBone && v.p[2] > 0.59f && v.p[2] < 0.61f && std::fabs(v.p[0]) < 0.03f; });
    const Box hand = BoxOf(m4, [](const Vertex& v) { return v.bone == 2 && v.p[2] > 0.49f && v.p[2] < 0.73f && v.p[1] < 0.0f && v.p[1] > -0.02f && std::fabs(v.p[0]) < 0.02f; });
    const bool foreOk = Near(fore.lo[1], kForeEndBottom, 0.0006f) && Near(hand.lo[1], kM4a1HandguardBottom, 0.0006f) &&
                        Near(fore.lo[1] - kStandInLeftPalm[1], hand.lo[1] - kM4a1LeftPalm[1], 0.001f);
    char what[500];
    std::snprintf(what, sizeof(what), "the grips' sections, %sthe fore-end's bottom y %.4f (z 0.59 to 0.61) and the M4A1's handguard's %.4f: the stand-in left palm %.4f "
                                      "under each", sections, fore.lo[1], hand.lo[1], fore.lo[1] - kStandInLeftPalm[1]);
    Check(grips && foreOk, "M3", what);
}

void F1(const std::string& dir) {
    struct Mesh {
        const char* gun;
        const char* folder;
        const char* name;
    };
    const Mesh kMeshes[] = {{"M40A5", "m40a5_1p_mesh", "weapons/m40a5/m40a5_1p_mesh"}, {"SV-98", "sv98_1p_mesh", "weapons/sv98/sv98_1p_mesh"}};
    for (const Mesh& m : kMeshes) {
        const turnbolts::Bolt* b = turnbolts::For(m.gun);
        const std::string folder = dir + "\\gamemesh\\" + m.folder;
        std::vector<Vertex> vs, rs;
        if (!b || !LoadDraw(folder, b->body, 0, nullptr, 0, vs) || !LoadDraw(folder, b->rounds, b->roundsStart, nullptr, 0, rs)) {
            Skip("F1", (std::string("no ") + m.gun + " dump in " + folder + " (gamesounds --mesh " + m.name + " --out " + folder + ")").c_str());
            continue;
        }
        // Its bolt bone's part out of the receiver's right at rest (its rest added), its front; the bore; its magazine's top round (the rounds' draw's bone
        // 0, Wep_Mag_Ammo: its vertices are its own, so that bone's rest on the frame, the row's roundsRest from the blueprint, is added, as M1 adds the
        // M98B's kRoundsRest): its base and tip against the row's topRound, which the feed's travel is measured from (FeedTravel).
        const Box knob = BoxOf(vs, [&](const Vertex& v) { return v.bone == b->slideBone && v.p[0] + b->slideRest[0] < -0.03f; });
        const Box bolt = BoxOf(vs, [&](const Vertex& v) { return v.bone == b->slideBone; });
        float lo[3], hi[3];
        for (int i = 0; i < 3; ++i)
            lo[i] = knob.lo[i] + b->slideRest[i], hi[i] = knob.hi[i] + b->slideRest[i];
        bool ok = knob.n > 0 && Near(bolt.hi[2] + b->slideRest[2], b->boltFront, 0.0006f);
        for (int i = 0; i < 3; ++i)
            ok = ok && Near(lo[i], b->knobMin[i], 0.0006f) && Near(hi[i], b->knobMax[i], 0.0006f);
        const float bore = BoreAt(vs, b->frameBone, b->boreAt);
        ok = ok && Near(bore, b->bore[1], 0.001f);
        const Box top = BoxOf(rs, [](const Vertex& v) { return v.bone == 0; });
        const float base = top.lo[2] + b->roundsRest[2], tip = top.hi[2] + b->roundsRest[2];
        const bool topOk = top.n > 0 && Near(base, b->topRound[0], 0.0006f) && Near(tip, b->topRound[1], 0.0006f);
        ok = ok && topOk;
        char what[600];
        std::snprintf(what, sizeof(what), "the %s's bolt bone %d out of the right (%.4f %.4f %.4f)..(%.4f %.4f %.4f), %d vertices, its front %.4f; the bore y %.4f at "
                                          "z %.2f (row %.4f); its top round z %.4f..%.4f (row %.4f..%.4f, %d vertices) %d, so its feed's travel %.4f: its row's",
                      m.gun, b->slideBone, lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], knob.n, bolt.hi[2] + b->slideRest[2], bore, b->boreAt, b->bore[1], base,
                      tip, b->topRound[0], b->topRound[1], top.n, topOk, b->boltFront - base);
        Check(ok, "F1", what);
    }
}

// --rest <folder>: the M98B's dumps' palettes at rest (the blueprint's skeleton, m98brows.h), so tools that pose a dump by its palette (gunbodyfit,
// gunshape) have the gun as the game draws it at rest: gamesounds --mesh writes each bone as the identity. The body's bones (0 the magazine, 1 the
// trigger, 2 the bolt, 3 the frame at the identity), the depth pass's the same with 4 the rounds and 5 Wep_Physic1, the rounds' own draw's 0 and 1.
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
            std::printf("m98btest --rest: no dump %u/%u in %s (gamesounds --mesh weapons/model98b/model_98b_1p_mesh --out %s first)\n", count, start, dir.c_str(),
                        dir.c_str());
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("m98btest --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    using namespace m98brows;
    const float* none = nullptr;
    const std::vector<const float*> body = {kMagRest, kTriggerRest, kBoltRest, none};
    std::vector<const float*> depth = body;
    depth.push_back(kRoundsRest);
    depth.push_back(kPhysicRest);
    const bool ok = put(kBody, kBodyStart, body) && put(kDepth, kDepth, depth) && put(kRoundsCount, kRoundsStart, {kRoundsRest, kPhysicRest});
    return ok ? 0 : 1;
}

// This program's own folder's parent's src: the sources it was built from.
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

}  // namespace

int main(int argc, char** argv) {
    if (argc > 2 && std::strcmp(argv[1], "--rest") == 0)
        return WriteRest(argv[2]);
    const std::string dir = argc > 1 ? argv[1] : "build";
    const std::string src = argc > 2 ? argv[2] : OwnSources();
    T1(), T2();
    B1B2(1, m98brows::kKnob[0] < 0.0f ? kOnKnob : kOverTop, "B1");
    B1B2(0, kOverTop, "B2");
    B3(), B4(), B5(), B6(), B7(), B8(), B9();
    S1(src);
    M1(dir), M2(dir), M3(dir), F1(dir);
    std::printf("m98btest: %d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
