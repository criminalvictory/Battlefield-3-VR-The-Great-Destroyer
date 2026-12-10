// The P90 (Comrades' street, the police's drops; Kaffarov's and The Great Destroyer's too) as a held gun, without the game: its rows (src/p90rows.h)
// against the game's own hands, reloads and kick in its recordings, its own mesh and its irons (the shared sights at its blueprint's sockets), the game's
// zoomed eye on them, its magazine off its top and on along its own reload's way and its cocking knobs by either hand through the very module hands.cpp
// runs (src/handmag.cpp), and the places in the sources that carry it (docs/research/street-guns.md). The street guns' template (tools/f2000test.cpp,
// tools/mp7test.cpp, tools/streetrec.h), the gun one GunSpec. Each check prints PASS or FAIL, SKIP with the command that makes what it reads, or UNPROVEN
// (what only the game in play proves); then the totals. The exit code is the number failed. Reads only (but --rest).
//   T1  every fitted table of the gun (its magazine's hold and fingers, its knobs', its way's rows): each turn's determinant within 0.001 of 1 (bareholdtest
//       h9a's rule), the holds and the way's rows rigid
//   T2  the rows themselves: its magazine's block every named place (the top its underside's middle, the hook its front edge, the grab the game's palm
//       over its rear out over the left edge, a wide box to its mirror over the right, its middle the gun's, the release its rear end); a box on top's block
//       (no button, nothing knocks it off, no bolt catch, its own way, not rocked, no kick of its knobs, no hand from below); its way in order from the seat to home; its knobs' place the two
//       knobs' middle on the gun's middle (the right's hold the left's mirrored onto the right knob); its sights its irons' dots' line at the muzzle, its
//       eye behind kRearZ; palms, eye, kick and reload measured; its waves' clips in order inside the long wave, the empty reload's moments in them; its
//       spread row after the G36C's, 420 m/s (shotplace.h's kP90Speed), "p90"; its draws (one buffer, both passes 16398; its irons' six)
//   R1  the palms: Dima's gloves (entry 4 the left palm, 7 the right hand's root, skin.cpp's palm points) on the frame entry, the median of the still
//       frames before the first shot in both recordings (build\survey\P90_partial.bin, P90_empty.bin): spread 0.5 mm or less, the rows' within 1 mm;
//       the same read on every other entry of the body more than 5 mm off
//   R2  the frame rigid, the magazine and the knobs in their windows: every entry's rest on the frame (the still frames' medians) the rows' to 0.1 mm and
//       0.01 degrees, the magazine's turn (5.97 degrees) and all; every entry still (1 mm, 0.2 degrees) but in its own windows, and the trigger while
//       firing: the magazine in the part-used reload (5.000 to 6.297 s, at its furthest at the rows' kOutFar) and in both of the empty one's (the
//       critic's: its second, tactical reload 8.656 to 9.937 s), the knobs in the empty one (from their creep with the fresh magazine to home), each
//       within 50 ms and 5 mm; the knobs drawn straight back (x and y within 0.2 mm, turned under 0.1 degrees), furthest at kPullTo
//   R3  the kick: the first round on the frame (P90_partial: against the frame before the count drops, cut at the second round's count, 62 ms on) the
//       rows' (kick.tsv's) 1.81 cm at 47 ms and 1.78 degrees at 47 ms, to 0.05 and 16 ms; held fire in P90_empty 2.36 cm to 0.05, its own first round
//       1.81 cm at 47 ms and 1.92 degrees at 47 ms (the critic's 6th) to 0.05 and 16 ms, its 51 rounds
//   R4  the counts: the part-used reload full again at 51 (recoilguns.h's magazine) at 6.297 s; the empty one 50 (none chambered by the game's count) at
//       7.281, then 51 after the second reload at 9.937; each within 16 ms, nothing else rising
//   R5  the knobs in the empty reload (the critic's): at rest through the dry fire; crept 14 mm forward with the fresh magazine from kCreepFrom and home
//       again by kPullFrom; drawn straight back the rows' 10.1 cm (2 mm) by kPullTo (16 ms), held till kLetGo, home by kHome (50 ms); never turned or
//       moved sideways (0.1 mm, 0.1 degrees)
//   M1  the draws: the "skeleton" lines of the game's files' dumps (build\gamemesh\p90_1p_mesh\: the body 7 4 3 1, the depth pass the same), the frame
//       entry the one with the most of the body's vertices, the buffers' sizes the rows'; its irons' six draws (general_back_sight_1p_mesh\,
//       general_front_sight_1p_mesh\: rigid, their index buffers their counts'); in both recordings the depth pass's entries the body's every frame, and
//       none of its irons' draws (the swap carried the AS Val's unlock: the runbook's L step and Z1 look again with them)
//   D1  tools/dimagloves.h's converter on both recordings (build\survey\P90_*_gloves.bin): every record kept byte for byte, one Marines' gloves' record
//       after each of Dima's, its entries 1 and 37 Dima's 4 and 7 bit for bit, the palms read from them R1's to 0.01 mm
//   M2  the mesh posed at the rows' rests: the magazine's own box the rows' to 1 mm; seated, its underside's middle the top, its underside's front edge
//       the hook, its rear end's top the release, its middle (1 mm); the grab the game's palm over its rear, out over its left edge, its far end the mirror;
//       the muzzle the frame's furthest (1 mm), its height and side its last centimetre's middle; the port under the receiver, inside the frame's outline
//       there; the knobs' front parts out of each side, the left's the rows' kLeftKnob (2 mm), the right's its mirror, their middle the rows' knob
//   M3  its irons' line: the shared sights' dots at the blueprint's sockets (build\gamesounds\ebx\weapons_p90_p90.txt's where it's there): the rear pair's
//       middle and the front dot give the rows' line (1 mm, 0.1 degrees); the game's zoomed eye (build\survey\P90_zoom.txt, FOV 40, its frame's bone 3)
//       on that line at its own z within 1.5 mm, the rows' copy of the scan; the same eye in the magazine's (turned), the knobs' and the trigger's bones
//       through their rests; kRearZ where the surface of the gun and its irons first comes within 1 cm of the line forward of the eye (1 mm)
//   B1  either hand: the seated magazine taken by its fitted hold and drawn along its own reload's way (lifted at the rear, slid back off), free once its
//       grab point has come the way's free length past the dead pull, never before; pushed straight down into the gun instead: never out, let go of
//       once 8 cm off its way
//   B2  either hand: X does nothing to it (no button: the game's own reload, held), the hand still on it
//   B3  either hand: a fresh one from the belly brought to where its way on starts (12 cm behind its seat, a little up): caught, seated along its way
//   B4  either hand: a fresh one swept along the top into the seated one's rear at 2 and at 4 m/s never knocks it off (noKnock)
//   B5  either hand: the knobs by the trigger at its own side's knob (the left at the left one, the right at the right one): taken, the glove on that
//       knob, drawn the whole travel (10.1 cm), let go: a round chambered, the knobs home; drawn 4.8 cm (under half): none; 5.6 cm (past half): one
//   B6  the right's hold on the magazine the left's mirrored about its middle (the gun's), and its hand on the knobs the left's mirrored onto the right
//       knob
//   B7  weapon.txt "heldtest 1"'s scripted pull (hands.cpp's keys, the left's): its way leaves the gun upward (its grab point above its seat at the
//       way's middle row), so the hand goes through the place each of the way's rows puts the grab point, over 0.7 s (each row's time by how far
//       along it is, eased between keys as hands.cpp eases them), untilted: the magazine comes free by 2.0 s (drawn straight to the way's end it
//       would stay in); then its fresh one from the belly to heldtest 1's key under (a way's: its way on's start 3 cm out and 4 cm under, tilted
//       0.4): caught and home along its way by 5.9 s; the F2000's way leaves downward (its pull 16 cm down, every other gun's as before);
//       hands.cpp's branch is there
//   S1  skin.cpp: the row of its header's constants (its reload's note), its HeldMagBones, the word's nine sites (its default p90rows::kOnByDefault in the
//       flag, its reset and a read with no line, never a bare true, false, 1 or 0; its change line saying "the default" by it), kStreetGuns' row,
//       kHeldParts' six irons' rows and its kHeldEyes row, its scatter row and both asserts (the chain's last), shotplace.h's 420 asserted its own,
//       IsBulletSpeed never 420 (the SCAR-H stays as on main), the bullets' start's write passing the P90's row in hand
//   S2  the other tables: gunprofile's name (after the G36C's), shaperecipes::Find("p90"), gunbodies::For("p90") (its irons' points too), loose.cpp's
//       and casings.cpp's rows, magsound (polymer), kick.tsv's line and recoilguns.h's row, gamesounds' alias, wave and four cuts at p90rows.h's times,
//       holdpic's and gunbodyfit's rows (its irons' two), bulletspeedtest's b7, input.cpp's X (the button guns' only)
// The heldmagtest, otherhandtest, leverfingerstest, stretchtest and magseattest rows run its magazine and knobs through the module too; seatresttest
// replays its recordings' seats; loosetest drops its magazine; learntest and profiletest hold its palms; dimaarmstest keeps its draws out of Dima's.
// Usage: p90test [build folder [src folder]]   (the recordings' and dumps' folder: build by default; the sources: this program's ..\src by default)
//        p90test --rest <folder>               (writes the P90 dumps' palettes at its rows' rests: gamesounds --mesh writes each bone as the identity)

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "../src/f2000rows.h"
#include "../src/g36crows.h"
#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/handmag.h"
#include "../src/heldtest.h"
#include "../src/magsound.h"
#include "../src/p90rows.h"
#include "../src/recoilguns.h"
#include "../src/shaperecipes.h"
#include "../src/shotplace.h"
#include "streetrec.h"

namespace {

using namespace streetrec;
using namespace p90rows;

const char* const kEntryNames[] = {"the magazine", "the knobs", "the trigger", "the frame"};
// Its empty recording's own first round (the critic's 6th: P90_empty.bin, against the frame before its count first drops, cut at its second round's
// count): not the rows' (the part-used reload's), held to its own.
constexpr float kEmptyBackCm = 1.81f, kEmptyRiseDeg = 1.92f;
constexpr int kEmptyBackMs = 47, kEmptyRiseMs = 47;
constexpr int kSecondRoundMs = 62;  // P90_partial.bin: the second round's count this long after the first's (900 a minute, at 64 frames a second)
// Its irons' places on the frame: its blueprint's sockets (Weapons/P90/P90's WeaponRegularSocketObjectData for the shared back and front sights:
// gamesounds --dump weapons/p90/, build\gamesounds\ebx\weapons_p90_p90.txt).
constexpr float kBackSocket[3] = {0.0f, 0.0864607f, 0.370869f}, kFrontSocket[3] = {0.0f, 0.0864607f, 0.483198f};
// The knobs' creep with the fresh magazine in its empty reload (P90_empty.bin, from kCreepFrom): this far forward.
constexpr float kCreep = 0.014f;
// The gun as its recordings show it (2026-12-09, Comrades' first checkpoint, nobody in the headset; p90rows.h's moments where it has them): the
// magazine's windows and furthest, the knobs', and the count's rises.
GunSpec Spec() {
    GunSpec g{};
    g.name = "P90";
    g.recordings[0] = "P90_partial", g.recordings[1] = "P90_empty";
    g.body = kBody, g.bodyStart = kBodyStart, g.bodyEntries = 4, g.frame = kFrameBone;
    g.depth = kDepth, g.depthEntries = 4;
    g.rounds = 0, g.roundsStart = 0, g.depthRounds = -1;  // (its rounds part of its magazine: no draw of their own)
    g.entryNames = kEntryNames;
    g.physics = {};
    g.trigger = kTriggerBone;
    g.windows = {{0, kMagBone, static_cast<int>(kOutFrom * 1000 + 0.5), 6297, 0.543f},
                 {1, kMagBone, static_cast<int>(kEmptyOutFrom * 1000 + 0.5), 6906, 0.4691f},  // (the empty one thrown less far: 46.9 cm at 6.344 s)
                 {1, kMagBone, kSecondFromMs, kSecondToMs, 0.543f},
                 {1, kKnobsBone, 5953, static_cast<int>(kHome * 1000 + 0.5), 0.1012f}};
    g.rises = {{0, 51, 6297}, {1, 50, 7281}, {1, 51, kSecondToMs}};
    return g;
}
const char* kMakeRecordings = "the main session's allrec over the P90's reloads in Comrades, 2026-12-09: copy build\\survey\\P90_partial.bin and "
                              "P90_empty.bin from the main checkout's build\\survey (docs/research/street-guns.md)";
const recoilguns::Row* RecoilRow() {
    for (const recoilguns::Row& r : recoilguns::kRows)
        if (std::strcmp(r.name, "P90") == 0)
            return &r;
    return nullptr;
}
// Its bones' rests on the frame as 3x4s, by palette entry (the depth pass's the same four): the magazine turned, the knobs and the trigger moved.
void Rests(float out[4][12]) {
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int e = 0; e < 4; ++e)
        std::memcpy(out[e], identity, sizeof(identity));
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[kMagBone][i * 4 + j] = kMagTurn[i][j];
    out[kMagBone][3] = kMagRest[0], out[kMagBone][7] = kMagRest[1], out[kMagBone][11] = kMagRest[2];
    out[kKnobsBone][3] = kKnobsRest[0], out[kKnobsBone][7] = kKnobsRest[1], out[kKnobsBone][11] = kKnobsRest[2];
    out[kTriggerBone][3] = kTriggerRest[0], out[kTriggerBone][7] = kTriggerRest[1], out[kTriggerBone][11] = kTriggerRest[2];
}

// ---------------------------------------------------------------- T: the tables and the rows

void T1() {
    struct Table {
        const char* name;
        const float* bones;
        int count;
        bool rigid;
    };
    const Table tables[] = {
        {"kP90Hold", magposes::kP90Hold, 1, true},
        {"kP90LeverHold", magposes::kP90LeverHold, 1, true},
        {"kP90Fingers", magposes::kP90Fingers[0], handpose::kBones, false},
        {"kP90LeverFingers", magposes::kP90LeverFingers[0], handpose::kBones, false},
    };
    float worstDet = 0.0f, worstTurn = 0.0f;
    const char* worstName = "none";
    int turns = 0;
    for (const Table& t : tables)
        for (int b = 0; b < t.count; ++b) {
            const float* m = t.bones + static_cast<size_t>(b) * 12;
            const float off = std::fabs(Determinant(m) - 1.0f);
            if (off > worstDet)
                worstDet = off, worstName = t.name;
            if (t.rigid)
                worstTurn = std::max(worstTurn, OffTurn(m));
            ++turns;
        }
    // Its way's rows: each a turn and a place (from the seat).
    const auto wayRows = [&](const float (*rows)[13], int count) {
        for (int i = 0; i < count; ++i) {
            const float off = std::fabs(Determinant(rows[i] + 1) - 1.0f);
            if (off > worstDet)
                worstDet = off, worstName = "its way's rows";
            worstTurn = std::max(worstTurn, OffTurn(rows[i] + 1));
            ++turns;
        }
    };
    wayRows(magposes::kP90WayOff, static_cast<int>(std::size(magposes::kP90WayOff)));
    wayRows(magposes::kP90WayOn, static_cast<int>(std::size(magposes::kP90WayOn)));
    char what[300];
    std::snprintf(what, sizeof(what), "%d turns of its fitted tables and its way's rows: each determinant within %.1e of 1 (1e-3 wanted; the worst: %s), the "
                                      "holds and the way's rows rigid (%.1e)",
                  turns, worstDet, worstName, worstTurn);
    Check(worstDet <= 1e-3f && worstTurn <= 1e-3f, "T1", what);
}

void T2() {
    const handmag::Gun& g = kMag;
    auto same = [](const float* a, const float* b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; };
    // Its magazine on top of the receiver: the top its underside (what lies on the receiver), the hook its underside's front, the release its rear end's top,
    // the grab the game's own palm laid on its rear, out over its left edge, a wide box to its mirror over the right edge (its middle the gun's).
    const bool places = same(g.top, kTop) && same(g.grab, kGrab) && same(g.paddle, kRelease) && same(g.hook, kHook) && same(g.lever, kKnob) &&
                        g.leverTravel == kKnobTravel && g.mouth == -magposes::kP90WayFree && g.handOffset[0] == 0.0f && g.handOffset[1] == 0.0f &&
                        g.handOffset[2] == 0.0f && kTop[1] == kHook[1] && kHook[2] > kTop[2] && kRelease[2] < kTop[2] && kRelease[1] > kTop[1] &&
                        kMiddle[1] > kTop[1] && kMiddle[1] < kRelease[1] && kMiddle[2] == kTop[2] && kGrab[0] > kBoxMax[0] && kGrab[1] > kRelease[1] &&
                        kGrab[2] > kRelease[2] && kGrab[2] < kTop[2] && g.grabTo == kGrabTo && kGrabTo == -kGrab[0] && handmag::PartMiddle(g) == 0.0f &&
                        !handmag::OffMiddle(handmag::PartMiddle(g));
    bool back = true;
    for (int i = 0; i < 3; ++i)
        back = back && g.back[i][0] == kBack[i][0] && g.back[i][1] == kBack[i][1];
    back = back && kBack[0][0] > kBack[1][0] && kBack[1][0] > kBack[2][0] && kBack[0][0] == kRelease[1] && kBack[2][0] == kTop[1];
    const bool hands = g.hold == magposes::kP90Hold && g.fingers == magposes::kP90Fingers && g.leverHold == magposes::kP90LeverHold &&
                       g.leverFingers == magposes::kP90LeverFingers && g.leverUnderHold == nullptr && g.leverUnderFingers == nullptr && kReloadMeasured;
    const bool box = !g.button && g.noKnock && !g.boltCatch && !g.straight && g.rockIn == 0.0f && g.kickLever == 0.0f && g.belt == nullptr &&
                     g.leverNotch == 0.0f && g.leverSwing == 0.0f && g.wide && g.way == &kWay;
    // Its way: off along increasing lengths from the seat (no turn, no move), free inside it; on in increasing times to home (no turn, no move).
    bool way = kWay.offCount == static_cast<int>(std::size(magposes::kP90WayOff)) && kWay.onCount == static_cast<int>(std::size(magposes::kP90WayOn)) &&
               kWay.free == magposes::kP90WayFree && kWay.free > magposes::kP90WayOff[0][0] && kWay.free < magposes::kP90WayOff[kWay.offCount - 1][0];
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int i = 1; i < kWay.offCount; ++i)
        way = way && magposes::kP90WayOff[i][0] > magposes::kP90WayOff[i - 1][0];
    for (int i = 1; i < kWay.onCount; ++i)
        way = way && magposes::kP90WayOn[i][0] > magposes::kP90WayOn[i - 1][0];
    float offSeat = 0.0f, onHome = 0.0f;
    for (int j = 0; j < 12; ++j) {
        offSeat = std::max(offSeat, std::fabs(magposes::kP90WayOff[0][1 + j] - identity[j]));
        onHome = std::max(onHome, std::fabs(magposes::kP90WayOn[kWay.onCount - 1][1 + j] - identity[j]));
    }
    // (The way on's first place: behind its seat and above it, as the game's fresh one is laid on: 12.3 cm back, 4.3 up.)
    const float* onFirst = magposes::kP90WayOn[0] + 1;
    way = way && offSeat < 1e-4f && onHome < 2e-3f && onFirst[11] < -0.10f && onFirst[7] > 0.0f;
    // Its knobs: their middle on the gun's middle (handmag mirrors the left's fitted hold onto the right knob), the left knob 2 cm out to its left.
    const bool knobs = kKnob[0] == 0.0f && !handmag::OffMiddle(kKnob[0]) && kKnob[1] == kLeftKnob[1] && kKnob[2] == kLeftKnob[2] && kLeftKnob[0] > 0.02f &&
                       kKnobTravel > 0.10f && kKnobTravel < 0.102f;
    // Its sights: its dots' line at the muzzle's distance, falling 0.80 degrees to the front dot; its rear dots then the front dot behind the muzzle; its
    // zoomed eye behind kRearZ.
    const bool sights = kUp == 0.80f && kRight == 0.0f && kSights[0] == kMuzzle[0] && kSights[2] == kMuzzle[2] && kRearDotZ < kFrontDotZ && kFrontDotZ < kMuzzle[2] &&
                        kEyeZ < kRearZ && kRearZ < kRearDotZ && kDataFlash[2] < kMuzzle[2] && Near(kDataFlash[1], kMuzzle[1], 0.001f) && kRearDotX > 0.0f;
    const bool measured = kPalmsMeasured && kEyeMeasured && kKickMeasured && kReloadMeasured && kEyeZ > 0.0f;
    const bool waves = kMagOutFrom > 0.0 && kMagOutFrom < kMagOutTo && kMagOutTo < kMagInFrom && kMagInFrom < kMagInTo && kMagInTo < kLeverFrom &&
                       kLeverFrom < kLeverTo && kLeverTo < kBoltFrom && kBoltFrom < kBoltTo && kBoltTo < kLongWave && kShortWave < kLongWave;
    // The empty recording's moments in the long wave's clips (the wave kReloadStart ahead of the bones): the magazine lifted off in the magazine's, the
    // fresh one snapped home in the fresh one's, the knobs drawn in the lever's, let go in the bolt's.
    const double out = kEmptyOutFrom - kReloadStart, home = kEmptyHome - kReloadStart, drawn = kPullTo - kReloadStart, let = kLetGo - kReloadStart;
    const bool moments = out >= kMagOutFrom - 0.05 && out <= kMagOutTo && home >= kMagInFrom - 0.05 && home <= kMagInTo + 0.05 &&
                         drawn >= kLeverFrom && drawn <= kLeverTo + 0.05 && let >= kBoltFrom - 0.05 && let <= kBoltTo && kEmptyOutFrom < kCreepFrom &&
                         kCreepFrom < kEmptyHome && kEmptyHome < kPullFrom && kPullFrom < kPullTo && kPullTo < kLetGo && kLetGo < kHome &&
                         kSecondFromMs < kSecondToMs && kHome * 1000 < kSecondFromMs;
    const bool reload = kOutFrom < kOutFar && kOutFar < kInFrom && kInFrom < kInHome;
    const bool rows = kSpreadRow == g36crows::kSpreadRow + 1 && kSpeed == 420.0f && kSpeed == shotplace::kP90Speed && std::strcmp(kShape, "p90") == 0 &&
                      kBody == 16398 && kDepth == kBody && kIndexBytes == 2 * (kBody + kDepth) && kFrameBone == 3 && kMagBone == 0 && kKnobsBone == 1 &&
                      kTriggerBone == 2 && kBackDotsStart == kBackSightCount && kBackSightDepth == kBackSightCount + kBackDotsCount && kBackSightStart == 0 &&
                      kFrontDotStart == kFrontSightCount && kFrontSightDepth == kFrontSightCount + kFrontDotCount && kFrontSightStart == 0;
    char what[1000];
    std::snprintf(what, sizeof(what), "its magazine's block every named place (the grab the palm's, its middle the gun's: PartMiddle %.4f) %d, its rear edge's rows %d, its own fitted "
                                      "hands (none from below) %d, a box on top's block (no button, noKnock, no bolt catch, its way, not rocked, no kick of its knobs) "
                                      "%d (wide), its way in order from the seat to home %d (%.1e, %.1e); its knobs' middle on the gun's middle %d; its sights its dots' line "
                                      "at the muzzle, its eye behind kRearZ %d; palms, eye, kick and reload measured %d; the clips in order in the %.3f s wave %d, the "
                                      "empty reload's moments in them %d; the reload's %d; its draws, bones, spread row %zu (the G36C's + 1), 420 m/s (shotplace.h's), "
                                      "\"p90\" %d",
                  handmag::PartMiddle(g), places, back, hands, box, way, offSeat, onHome, knobs, sights, measured, kLongWave, waves, moments, reload, kSpreadRow,
                  rows);
    Check(places && back && hands && box && way && knobs && sights && measured && waves && moments && reload && rows, "T2", what);
}

// ---------------------------------------------------------------- R, and M1's recordings: the game's own hands, reloads and kick

Palms g_dimaPalms[2];  // R1's, for D1
bool g_haveDima[2] = {};

void R1(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& still, const GunSpec& g, int rec) {
    Palms p;
    const bool have = RestPalms(frames, body, still, g, kDima, g.frame, p);
    const float rOff = Distance(p.right, kRightPalm), lOff = Distance(p.left, kLeftPalm);
    float nearest = 1e9f;
    int nearestEntry = -1;
    for (int e = 0; e < g.bodyEntries; ++e) {
        if (e == g.frame)
            continue;
        Palms q;
        if (!RestPalms(frames, body, still, g, kDima, e, q))
            continue;
        const float off = std::min(Distance(q.right, kRightPalm), Distance(q.left, kLeftPalm));
        if (off < nearest)
            nearest = off, nearestEntry = e;
    }
    g_dimaPalms[rec] = p, g_haveDima[rec] = have;
    char what[600];
    std::snprintf(what, sizeof(what), "%s: Dima's palms on the frame over %d still frames before the first shot: right (%.4f %.4f %.4f), %.2f mm off the row's; left "
                                      "(%.4f %.4f %.4f), %.2f mm off; spread %.2f mm (0.5 at most); read on another entry the nearest %.1f mm off (%s; over 5 mm wanted)",
                  g.recordings[rec], p.frames, p.right[0], p.right[1], p.right[2], rOff * 1000.0f, p.left[0], p.left[1], p.left[2], lOff * 1000.0f,
                  p.spread * 1000.0f, nearest * 1000.0f, nearestEntry >= 0 ? g.entryNames[nearestEntry] : "none");
    Check(have && p.frames >= 20 && p.spread <= 0.0005f && rOff <= 0.001f && lOff <= 0.001f && nearest > 0.005f && nearestEntry >= 0, "R1", what);
}

void R2(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& still, const std::vector<size_t>& shots, const GunSpec& g,
        int rec) {
    float rows[4][12];
    Rests(rows);
    float restOff = 0.0f, restTurn = 0.0f;
    const char* worst = "none";
    float rest[4][12];
    for (int e = 0; e < g.bodyEntries; ++e) {
        RestOn(frames, body, still, g, e, rest[e]);
        const float off = PlaceApart(rest[e], rows[e]), turn = TurnBetween(rest[e], rows[e]);
        if (off * 100.0f + turn / kDegree > restOff * 100.0f + restTurn / kDegree)
            worst = g.entryNames[e];
        restOff = std::max(restOff, off), restTurn = std::max(restTurn, turn);
    }
    // Every entry still but in its windows; the trigger while firing.
    const int fireFrom = shots.empty() ? 0 : frames[body[shots.front()]].ms - 50, fireTo = shots.empty() ? 0 : frames[body[shots.back()]].ms + 150;
    std::vector<bool> matched(g.windows.size(), false);
    int stray = 0;
    std::string seen;
    float knobsSide = 0.0f, knobsTurn = 0.0f;
    int knobsFurthestMs = 0, magFurthestMs = 0;
    for (int e = 0; e < g.bodyEntries; ++e) {
        if (e == g.frame)
            continue;
        const auto exempt = [&](int ms) { return e == g.trigger && ms >= fireFrom && ms <= fireTo; };
        for (const Stretch& s : Moves(frames, body, g, e, rest[e], exempt)) {
            char one[160];
            std::snprintf(one, sizeof(one), "%s%s %d-%d ms (%.1f mm at %d)", seen.empty() ? "" : "; ", g.entryNames[e], s.fromMs, s.toMs, s.furthest * 1000.0f,
                          s.furthestMs);
            seen += one;
            bool found = false;
            for (size_t w = 0; w < g.windows.size(); ++w) {
                const Window& win = g.windows[w];
                if (win.recording == rec && win.entry == e && !matched[w] && std::abs(s.fromMs - win.fromMs) <= 50 && std::abs(s.toMs - win.toMs) <= 50 &&
                    std::fabs(s.furthest - win.travel) <= 0.005f) {
                    matched[w] = found = true;
                    if (e == kKnobsBone)
                        knobsFurthestMs = s.furthestMs;
                    if (e == kMagBone && !magFurthestMs)
                        magFurthestMs = s.furthestMs;
                }
            }
            stray += !found;
            // The knobs drawn straight back: their side and height and their turn over their stretch.
            if (e == kKnobsBone)
                for (size_t k : body) {
                    const Frame& f = frames[k];
                    if (f.ms < s.fromMs || f.ms > s.toMs)
                        continue;
                    float on[12];
                    OnFrame(*Find(f, g.body, g.bodyStart, g.bodyEntries), g.frame, e, on);
                    knobsSide = std::max({knobsSide, std::fabs(on[3] - rest[e][3]), std::fabs(on[7] - rest[e][7])});
                    knobsTurn = std::max(knobsTurn, TurnBetween(on, rest[e]));
                }
        }
    }
    int missing = 0;
    for (size_t w = 0; w < g.windows.size(); ++w)
        missing += g.windows[w].recording == rec && !matched[w];
    const int farMs = static_cast<int>(kOutFar * 1000 + 0.5), pullMs = static_cast<int>(kPullTo * 1000 + 0.5);
    const bool moments = rec == 0 ? std::abs(magFurthestMs - farMs) <= 16
                                  : std::abs(knobsFurthestMs - pullMs) <= 16 && knobsSide <= 0.0002f && knobsTurn <= 0.1f * kDegree;
    char what[1400];
    std::snprintf(what, sizeof(what), "%s: every entry's rest on the frame the rows' (the magazine turned) to %.3f mm and %.4f degrees (0.1, 0.01 wanted; the furthest: "
                                      "%s); the moves off it: %s; none outside its windows (%d), none of its windows missing (%d); %s (%d ms, seen %d)",
                  g.recordings[rec], restOff * 1000.0f, restTurn / kDegree, worst, seen.empty() ? "none" : seen.c_str(), stray, missing,
                  rec == 0 ? "the magazine furthest at the rows' kOutFar" : "the knobs furthest at kPullTo, drawn straight back", rec == 0 ? farMs : pullMs,
                  rec == 0 ? magFurthestMs : knobsFurthestMs);
    Check(restOff <= 0.0001f && restTurn <= 0.01f * kDegree && stray == 0 && missing == 0 && moments, "R2", what);
}

void R3(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& shots, const GunSpec& g, int rec) {
    const Kick k = KickOf(frames, body, shots, g);
    const float back = k.back * 100.0f, rise = k.rise / kDegree, held = k.held * 100.0f;
    char what[600];
    bool ok = k.ok;
    if (rec == 0) {
        ok = ok && Near(back, kKickBackCm, 0.05f) && std::abs(k.backMs - kKickBackMs) <= 16 && Near(rise, kKickRiseDeg, 0.05f) &&
             std::abs(k.riseMs - kKickRiseMs) <= 16 && std::abs(k.secondMs - k.firstMs - kSecondRoundMs) <= 1;
        std::snprintf(what, sizeof(what), "%s: the first round (at %d ms, the second's count %d ms on) %.3f cm back at %d ms, %.3f degrees up at %d ms: the rows' "
                                          "(kick.tsv's) %.2f at %d, %.2f at %d to 0.05 and 16 ms",
                      g.recordings[rec], k.firstMs, k.secondMs - k.firstMs, back, k.backMs, rise, k.riseMs, kKickBackCm, kKickBackMs, kKickRiseDeg, kKickRiseMs);
    } else {
        const recoilguns::Row* row = RecoilRow();
        ok = ok && Near(held, kHeldBackCm, 0.05f) && Near(back, kEmptyBackCm, 0.05f) && std::abs(k.backMs - kEmptyBackMs) <= 16 && Near(rise, kEmptyRiseDeg, 0.05f) &&
             std::abs(k.riseMs - kEmptyRiseMs) <= 16 && row && k.rounds == row->magazine;
        std::snprintf(what, sizeof(what), "%s: fired dry, %d rounds (%d its magazine); held fire %.3f cm back on average over %d frames (the rows' %.2f to 0.05); its "
                                          "own first round %.3f cm at %d ms, %.3f degrees at %d ms (%.2f at %d, %.2f at %d to 0.05 and 16 ms: the critic's 6th)",
                      g.recordings[rec], k.rounds, row ? row->magazine : -1, held, k.heldFrames, kHeldBackCm, back, k.backMs, rise, k.riseMs, kEmptyBackCm,
                      kEmptyBackMs, kEmptyRiseDeg, kEmptyRiseMs);
    }
    Check(ok, "R3", what);
}

void R4(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g, int rec) {
    const recoilguns::Row* row = RecoilRow();
    const std::vector<CountRise> rises = Rises(frames, body, g);
    std::vector<Rise> want;
    for (const Rise& r : g.rises)
        if (r.recording == rec)
            want.push_back(r);
    bool ok = row && rises.size() == want.size();
    std::string seen;
    for (size_t i = 0; i < rises.size(); ++i) {
        char one[80];
        std::snprintf(one, sizeof(one), "%s%d to %d at %d ms", seen.empty() ? "" : ", ", rises[i].from, rises[i].to, rises[i].ms);
        seen += one;
        if (i < want.size())
            ok = ok && rises[i].to == want[i].to && std::abs(rises[i].ms - want[i].atMs) <= 16;
    }
    // The chamber rule: a reload with rounds left is full (the magazine and the one chambered: recoilguns.h's 51); the empty one gives no chambered round.
    if (row && ok)
        ok = rec == 0 ? rises[0].to == row->magazine && rises[0].from > 0
                      : rises[0].from == 0 && rises[0].to == row->magazine - 1 && rises[1].to == row->magazine;
    char what[400];
    std::snprintf(what, sizeof(what), "%s: the count's rises %s (wanted %s); recoilguns.h's magazine %d", g.recordings[rec], seen.empty() ? "none" : seen.c_str(),
                  rec == 0 ? "to 51 at 6.297 s, full" : "to 50 at 7.281 s, none chambered, then to 51 at 9.937", row ? row->magazine : -1);
    Check(ok, "R4", what);
}

// The knobs through the game's own empty reload (P90_empty.bin), on the frame: how far forward of their rest (z: + forward), how far off it across and
// up, their turn.
void R5(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& shots, const GunSpec& g) {
    const int creep = static_cast<int>(kCreepFrom * 1000 + 0.5), pullFrom = static_cast<int>(kPullFrom * 1000 + 0.5),
              pullTo = static_cast<int>(kPullTo * 1000 + 0.5), letGo = static_cast<int>(kLetGo * 1000 + 0.5), home = static_cast<int>(kHome * 1000 + 0.5),
              outFrom = static_cast<int>(kEmptyOutFrom * 1000 + 0.5);
    const int firstShot = shots.empty() ? 0 : frames[body[shots.front()]].ms;
    float fireMost = 0.0f, creepMost = 0.0f, beforePull = 1.0f, mostBack = 0.0f, heldLeast = 1.0f, side = 0.0f, turn = 0.0f;
    int fireFrames = 0, creepMs = 0, mostBackMs = 0, homeMs = 0;
    for (size_t k : body) {
        const Frame& f = frames[k];
        float on[12];
        OnFrame(*Find(f, g.body, g.bodyStart, g.bodyEntries), g.frame, kKnobsBone, on);
        const float ahead = on[11] - kKnobsRest[2], off = std::max(std::fabs(on[3] - kKnobsRest[0]), std::fabs(on[7] - kKnobsRest[1]));
        float rest[12] = {1, 0, 0, kKnobsRest[0], 0, 1, 0, kKnobsRest[1], 0, 0, 1, kKnobsRest[2]};
        const float turned = TurnBetween(on, rest);
        if (!shots.empty() && f.ms >= firstShot && f.ms < outFrom) {  // the dry fire and after: at rest
            fireMost = std::max(fireMost, PlaceApart(on, rest));
            ++fireFrames;
        }
        if (f.ms >= creep - 50 && f.ms < pullFrom && ahead > creepMost)
            creepMost = ahead, creepMs = f.ms;
        if (f.ms >= pullFrom - 50 && f.ms <= pullFrom)
            beforePull = std::min(beforePull, std::fabs(ahead));
        if (f.ms >= pullFrom && f.ms <= letGo + 100 && -ahead > mostBack)
            mostBack = -ahead, mostBackMs = f.ms;
        if (f.ms >= pullTo && f.ms <= letGo)
            heldLeast = std::min(heldLeast, -ahead);
        if (f.ms > letGo && !homeMs && PlaceApart(on, rest) < 0.0005f)
            homeMs = f.ms;
        if (f.ms >= creep - 50 && f.ms <= home + 50)
            side = std::max(side, off), turn = std::max(turn, turned);
    }
    const bool still = fireFrames > 20 && fireMost <= 0.0005f;
    const bool crept = Near(creepMost, kCreep, 0.001f) && beforePull <= 0.0005f;
    const bool drawn = Near(mostBack, kKnobTravel, 0.002f) && std::abs(mostBackMs - pullTo) <= 16 && heldLeast >= mostBack - 0.002f;
    const bool back = homeMs && std::abs(homeMs - home) <= 50;
    const bool straight = side <= 0.0001f && turn <= 0.1f * kDegree;
    char what[900];
    std::snprintf(what, sizeof(what), "%s: at rest through the dry fire (%d frames from %d ms, %.2f mm at most) %d; crept %.1f mm forward at %d ms (the rows' %.0f from %d), "
                                      "home again by %d (%.2f mm) %d; drawn back %.1f mm at %d ms (the rows' %.1f by %d), held to %.1f mm till %d %d; home at %d ms (the "
                                      "rows' %d) %d; across and up at most %.3f mm, turned %.3f degrees %d",
                  g.recordings[1], fireFrames, firstShot, fireMost * 1000.0f, still, creepMost * 1000.0f, creepMs, kCreep * 1000.0f, creep, pullFrom,
                  beforePull * 1000.0f, crept, mostBack * 1000.0f, mostBackMs, kKnobTravel * 1000.0f, pullTo, heldLeast * 1000.0f, letGo, drawn, homeMs,
                  home, back, side * 1000.0f, turn / kDegree, straight);
    Check(still && crept && drawn && back && straight, "R5", what);
}

// The depth pass's entries the body's every frame; none of its irons' draws (the swap carried the AS Val's unlock).
void M1Recording(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g, int rec) {
    long depthFrames = 0, ironDraws = 0;
    float worst = 0.0f;
    const unsigned irons[6][2] = {{kBackSightCount, kBackSightStart}, {kBackDotsCount, kBackDotsStart},   {kBackSightDepth, kBackSightDepth},
                                  {kFrontSightCount, kFrontSightStart}, {kFrontDotCount, kFrontDotStart}, {kFrontSightDepth, kFrontSightDepth}};
    for (const Frame& f : frames)
        for (const Record& r : f.records)
            for (const auto& d : irons)
                ironDraws += r.head[0] == static_cast<int32_t>(d[0]) && r.head[3] == static_cast<int32_t>(d[1]);
    for (size_t k : body) {
        const Frame& f = frames[k];
        const Record* b = Find(f, g.body, g.bodyStart, g.bodyEntries);
        const Record* d = Find(f, g.depth, g.depth, g.depthEntries);
        if (!d)
            continue;
        ++depthFrames;
        for (int e = 0; e < g.bodyEntries; ++e)
            for (int i = 0; i < 12; ++i)
                worst = std::max(worst, std::fabs(Entry(*d, e)[i] - Entry(*b, e)[i]));
    }
    char what[300];
    std::snprintf(what, sizeof(what), "%s: %zu frames with the body; the depth pass in %ld, its four entries the body's to %.1e; draws with its irons' counts and starts: "
                                      "%ld (none: the swap carried the AS Val's unlock)",
                  g.recordings[rec], body.size(), depthFrames, worst, ironDraws);
    Check(body.size() > 500 && depthFrames == static_cast<long>(body.size()) && worst <= 1e-5f && ironDraws == 0, "M1", what);
}

void Recordings(const std::string& dir, const GunSpec& g) {
    for (int rec = 0; rec < 2; ++rec) {
        const std::string path = dir + "\\survey\\" + g.recordings[rec] + ".bin";
        std::vector<Frame> frames;
        if (!Load(path, frames)) {
            const std::string why = "no " + path + " (" + kMakeRecordings + ")";
            for (const char* row : {"R1", "R2", "R3", "R4", "M1"})
                Skip(row, why);
            if (rec == 1)
                Skip("R5", why);
            continue;
        }
        const std::vector<size_t> body = WithBody(frames, g);
        const std::vector<size_t> shots = Shots(frames, body, g);
        const std::vector<size_t> still = Still(frames, body, shots);
        R1(frames, body, still, g, rec);
        R2(frames, body, still, shots, g, rec);
        R3(frames, body, shots, g, rec);
        R4(frames, body, g, rec);
        if (rec == 1)
            R5(frames, body, shots, g);
        M1Recording(frames, body, g, rec);
    }
}

// ---------------------------------------------------------------- D1: Dima's recordings given the Marines' gloves

void D1(const std::string& dir, const GunSpec& g) {
    for (int rec = 0; rec < 2; ++rec) {
        const std::string in = dir + "\\survey\\" + g.recordings[rec] + ".bin", out = dir + "\\survey\\" + g.recordings[rec] + "_gloves.bin";
        FILE* a = nullptr;
        FILE* b = nullptr;
        if (fopen_s(&a, in.c_str(), "rb") || !a) {
            Skip("D1", "no " + in + " (" + kMakeRecordings + ")");
            continue;
        }
        if (fopen_s(&b, out.c_str(), "rb") || !b) {
            std::fclose(a);
            Skip("D1", "no " + out + " (build\\dimagloves.exe " + in + " " + out + ")");
            continue;
        }
        // Every record of the recording in the converted one, in order, byte for byte; after each of Dima's gloves' records, one Marines' record.
        long kept = 0, added = 0, dima = 0, differ = 0, stray = 0, entriesOff = 0;
        Record r, s;
        bool cut = false;
        while (dimagloves::Read(a, r)) {
            if (!dimagloves::Read(b, s)) {
                cut = true;
                break;
            }
            if (std::memcmp(r.head, s.head, sizeof(r.head)) != 0 || r.bones != s.bones) {
                ++differ;
                continue;
            }
            ++kept;
            if (!dimagloves::Is(r, dimagloves::kDimaGloves))
                continue;
            ++dima;
            const long at = std::ftell(b);
            Record m;
            if (!dimagloves::Read(b, m) || m.head[0] != dimagloves::kMarineCount || m.head[3] != dimagloves::kMarineStart) {
                std::fseek(b, at, SEEK_SET);  // (none made for it: its fingers' record wasn't there)
                continue;
            }
            ++added;
            stray += m.head[1] != r.head[1] || m.head[2] != r.head[2] || m.head[6] != r.head[6] || m.head[4] != r.head[4] || m.head[5] != r.head[5];
            entriesOff += std::memcmp(Entry(m, kMarines.left), Entry(r, kDima.left), 48) != 0 || std::memcmp(Entry(m, kMarines.right), Entry(r, kDima.right), 48) != 0;
        }
        Record extra;
        const bool tail = !cut && !dimagloves::Read(b, extra);
        std::fclose(a);
        std::fclose(b);
        // The palms read from the Marines' records, as R1 reads Dima's.
        Palms marines;
        bool palms = false;
        float apart = 1.0f;
        std::vector<Frame> frames;
        if (Load(out, frames)) {
            const std::vector<size_t> body = WithBody(frames, g);
            const std::vector<size_t> still = Still(frames, body, Shots(frames, body, g));
            palms = RestPalms(frames, body, still, g, kMarines, g.frame, marines) && g_haveDima[rec];
            if (palms)
                apart = std::max(Distance(marines.right, g_dimaPalms[rec].right), Distance(marines.left, g_dimaPalms[rec].left));
        }
        char what[600];
        std::snprintf(what, sizeof(what), "%s: %ld records kept byte for byte (%ld differ, the end %s); %ld Marines' gloves' records added after %ld of Dima's (a frame "
                                          "with his fingers each), each its frame, eye, time and counts %s, its entries 1 and 37 his 4 and 7 bit for bit (%ld not); the "
                                          "palms read from them R1's to %.4f mm (0.01 wanted)",
                      out.c_str(), kept, differ, tail ? "as the recording's" : "NOT", added, dima, stray ? "NOT" : "", entriesOff, apart * 1000.0f);
        Check(kept > 1000 && differ == 0 && tail && added > 500 && added >= dima - dima / 50 && stray == 0 && entriesOff == 0 && palms && apart <= 1e-5f, "D1", what);
    }
}

// ---------------------------------------------------------------- M: the mesh

const char* kMakeMesh = "build\\gamesounds.exe --mesh weapons/p90/p90_1p_mesh --out build\\gamemesh\\p90_1p_mesh";
const char* kMakeIrons = "build\\gamesounds.exe --mesh weapons/accessories/general_sight/general_back_sight_1p_mesh --out "
                         "build\\gamemesh\\general_back_sight_1p_mesh, and general_front_sight_1p_mesh the same";

void M1(const std::string& dir) {
    const std::string files = dir + "\\gamemesh\\p90_1p_mesh\\";
    const std::string bodyDump = ReadFile(files + "mesh_16398_0_dump.txt"), depthDump = ReadFile(files + "mesh_16398_16398_dump.txt");
    if (bodyDump.empty() || depthDump.empty()) {
        Skip("M1", "no P90 dumps in " + files + " (" + kMakeMesh + ")");
        return;
    }
    const std::vector<int> body = Skeleton(bodyDump), depth = Skeleton(depthDump);
    const bool lines = body == std::vector<int>{7, 4, 3, 1} && depth == body;
    const bool sizes = SizeOf(bodyDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(bodyDump, "vb 0") == static_cast<long>(kVertexBytes) &&
                       SizeOf(depthDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(depthDump, "vb 0") == static_cast<long>(kVertexBytes);
    const Mesh m = LoadMesh(files + "mesh_16398_0_", kBody, kBodyStart);
    int per[8] = {};
    for (int b : m.bone)
        if (b >= 0 && b < 8)
            ++per[b];
    const int most = static_cast<int>(std::max_element(per, per + 4) - per);
    // Its irons: the shared sights' three draws each, rigid (no skeleton line: their palettes' one bone), one buffer each of their counts.
    struct Draw {
        const char* folder;
        unsigned count, start;
        long ib;
    };
    const long backIb = 2L * (kBackSightCount + kBackDotsCount + kBackSightDepth), frontIb = 2L * (kFrontSightCount + kFrontDotCount + kFrontSightDepth);
    const Draw irons[] = {{"general_back_sight_1p_mesh", kBackSightCount, kBackSightStart, backIb},
                          {"general_back_sight_1p_mesh", kBackDotsCount, kBackDotsStart, backIb},
                          {"general_back_sight_1p_mesh", kBackSightDepth, kBackSightDepth, backIb},
                          {"general_front_sight_1p_mesh", kFrontSightCount, kFrontSightStart, frontIb},
                          {"general_front_sight_1p_mesh", kFrontDotCount, kFrontDotStart, frontIb},
                          {"general_front_sight_1p_mesh", kFrontSightDepth, kFrontSightDepth, frontIb}};
    int ironsThere = 0, ironsRight = 0;
    for (const Draw& d : irons) {
        const std::string dump =
            ReadFile(dir + "\\gamemesh\\" + d.folder + "\\mesh_" + std::to_string(d.count) + "_" + std::to_string(d.start) + "_dump.txt");
        if (dump.empty())
            continue;
        ++ironsThere;
        ironsRight += Skeleton(dump).empty() && SizeOf(dump, "ib") == d.ib;
    }
    char what[700];
    std::snprintf(what, sizeof(what), "the skeleton lines (the body %d %d %d %d: Wep_Mag, its knobs' slide, Wep_Trigger, Wep_Root; the depth pass the same) %d; the "
                                      "buffers %u and %u bytes %d; the body's vertices by entry %d %d %d %d, the most the frame's (%d) %d; its irons' six draws: %d "
                                      "there, %d rigid with their buffers' sizes (%ld and %ld index bytes)",
                  body.size() > 3 ? body[0] : -1, body.size() > 3 ? body[1] : -1, body.size() > 3 ? body[2] : -1, body.size() > 3 ? body[3] : -1, lines,
                  kIndexBytes, kVertexBytes, sizes, per[0], per[1], per[2], per[3], kFrameBone, m.ok && most == kFrameBone, ironsThere, ironsRight, backIb,
                  frontIb);
    if (ironsThere < 6)
        Skip("M1", "not all of the P90's irons' dumps in " + dir + "\\gamemesh\\ (" + kMakeIrons + ")");
    Check(lines && sizes && m.ok && most == kFrameBone && ironsRight == ironsThere, "M1", what);
}

void M2(const std::string& dir) {
    const std::string stem = dir + "\\gamemesh\\p90_1p_mesh\\mesh_16398_0_";
    float rests[4][12];
    Rests(rests);
    const float* restOf[4] = {rests[0], rests[1], rests[2], rests[3]};
    const Mesh own = LoadMesh(stem, kBody, kBodyStart), m = LoadMesh(stem, kBody, kBodyStart, restOf, 4);
    if (!own.ok || !m.ok) {
        Skip("M2", "no P90 body dump " + stem + "* (" + kMakeMesh + ")");
        return;
    }
    // The magazine in its own vertices' space (HeldMagBones' box), and seated (turned by its rest).
    const Box box = BoxOf(own, [](const float*, int b) { return b == kMagBone; });
    float boxOff = 0.0f;
    for (int i = 0; i < 3; ++i)
        boxOff = std::max({boxOff, std::fabs(box.lo[i] - kBoxMin[i]), std::fabs(box.hi[i] - kBoxMax[i])});
    const Box seated = BoxOf(m, [](const float*, int b) { return b == kMagBone; });
    const float middleX = (seated.lo[0] + seated.hi[0]) * 0.5f, middleZ = (seated.lo[2] + seated.hi[2]) * 0.5f;
    const float top[3] = {middleX, seated.lo[1], middleZ}, hook[3] = {middleX, seated.lo[1], seated.hi[2]}, rear[3] = {middleX, seated.hi[1], seated.lo[2]};
    const float middle[3] = {middleX, (seated.lo[1] + seated.hi[1]) * 0.5f, middleZ};
    const bool places = Distance(top, kTop) <= 0.001f && Distance(hook, kHook) <= 0.001f && Distance(rear, kRelease) <= 0.001f && Distance(middle, kMiddle) <= 0.001f;
    // The grab: the game's palm over its rear (within 3 cm above it, behind its middle), out over its left edge (within 1 cm of it); its far end over the
    // right edge as far out, its middle the magazine's.
    const bool grab = kGrab[0] > seated.hi[0] && kGrab[0] - seated.hi[0] < 0.01f && kGrabTo < seated.lo[0] && seated.lo[0] - kGrabTo < 0.01f &&
                      Near((kGrab[0] + kGrabTo) * 0.5f, middleX, 0.001f) && kGrab[1] > seated.hi[1] && kGrab[1] - seated.hi[1] < 0.03f &&
                      kGrab[2] > seated.lo[2] && kGrab[2] < middleZ;
    // The muzzle: the frame's furthest forward, and the middle of its last centimetre about the bore.
    const Box frame = BoxOf(m, [](const float*, int b) { return b == kFrameBone; });
    const Box ring = BoxOf(m, [&](const float* q, int b) { return b == kFrameBone && q[2] > frame.hi[2] - 0.010f && std::fabs(q[0]) < 0.03f; });
    const float ringX = (ring.lo[0] + ring.hi[0]) * 0.5f, ringY = (ring.lo[1] + ring.hi[1]) * 0.5f;
    const bool muzzle = Near(frame.hi[2], kMuzzle[2], 0.001f) && Near(ringX, kMuzzle[0], 0.001f) && Near(ringY, kMuzzle[1], 0.001f);
    // The port: under the receiver behind the grip, inside the frame's outline there (its vertices within 1 cm of its length and 1 cm of the middle).
    const Box outline = BoxOf(m, [](const float* q, int b) { return b == kFrameBone && std::fabs(q[2] - kPort[2]) < 0.01f && std::fabs(q[0] - kPort[0]) < 0.01f; });
    const bool port = outline.n > 0 && kPort[1] > outline.lo[1] && kPort[1] < outline.hi[1] && kPort[1] < 0.0f;
    // The knobs: their front parts (z from 0.470, where the knobs stand out of the slide) out of each side, at rest.
    const Box left = BoxOf(m, [](const float* q, int b) { return b == kKnobsBone && q[0] > 0.012f && q[2] >= 0.470f; });
    const Box right = BoxOf(m, [](const float* q, int b) { return b == kKnobsBone && q[0] < -0.012f && q[2] >= 0.470f; });
    const float l[3] = {(left.lo[0] + left.hi[0]) * 0.5f, (left.lo[1] + left.hi[1]) * 0.5f, (left.lo[2] + left.hi[2]) * 0.5f};
    const float r[3] = {(right.lo[0] + right.hi[0]) * 0.5f, (right.lo[1] + right.hi[1]) * 0.5f, (right.lo[2] + right.hi[2]) * 0.5f};
    const float between[3] = {(l[0] + r[0]) * 0.5f, (l[1] + r[1]) * 0.5f, (l[2] + r[2]) * 0.5f};
    const bool knobs = left.n > 10 && right.n > 10 && Distance(l, kLeftKnob) <= 0.002f && Near(r[0], -l[0], 0.001f) && Near(r[1], l[1], 0.001f) &&
                       Near(r[2], l[2], 0.001f) && Distance(between, kKnob) <= 0.002f;
    char what[1500];
    std::snprintf(what, sizeof(what), "the magazine's own box the rows' to %.2f mm (1 wanted); seated (x %.4f..%.4f, y %.4f..%.4f, z %.4f..%.4f): its underside's middle, "
                                      "front edge, rear end's top and middle the rows' top, hook, release and middle (1 mm) %d; the grab the game's palm over its rear, "
                                      "out over its left edge (x %.4f), its far end over the right (%.4f) %d; the frame's furthest z %.4f, its last centimetre's middle (%.4f %.4f): the muzzle "
                                      "(%.4f %.4f %.4f) %d; the port (%.4f %.4f %.4f) inside the frame's outline there (y %.4f..%.4f) %d; the knobs' front parts: the "
                                      "left (%.4f %.4f %.4f; x %.4f..%.4f, z %.4f..%.4f), the rows' (%.4f %.4f %.4f), the right (%.4f %.4f %.4f), their middle (%.4f %.4f %.4f), the rows' knob "
                                      "(%.4f %.4f %.4f) %d",
                  boxOff * 1000.0f, seated.lo[0], seated.hi[0], seated.lo[1], seated.hi[1], seated.lo[2], seated.hi[2], places, kGrab[0], kGrabTo, grab,
                  frame.hi[2], ringX, ringY, kMuzzle[0], kMuzzle[1], kMuzzle[2], muzzle, kPort[0], kPort[1], kPort[2], outline.lo[1], outline.hi[1], port,
                  l[0], l[1], l[2], left.lo[0], left.hi[0], left.lo[2], left.hi[2], kLeftKnob[0], kLeftKnob[1], kLeftKnob[2], r[0], r[1], r[2], between[0], between[1], between[2], kKnob[0], kKnob[1],
                  kKnob[2], knobs);
    Check(box.n > 100 && boxOff <= 0.001f && places && grab && muzzle && port && knobs, "M2", what);
}

// "16398: the view in its bone <b>: eye (x y z), forward (x y z), the game's FOV f" from the zoomed scan (lines prefixed by the log's time: found where
// they stand).
bool ViewLine(const std::string& text, int bone, float* eye, float* forward, float& fov) {
    char head[64];
    std::snprintf(head, sizeof(head), "%u: the view in its bone %d: eye (", kBody, bone);
    const size_t at = text.find(head);
    if (at == std::string::npos)
        return false;
    return std::sscanf(text.c_str() + at + std::strlen(head), "%f %f %f), forward (%f %f %f), the game's FOV %f", &eye[0], &eye[1], &eye[2], &forward[0],
                       &forward[1], &forward[2], &fov) == 7;
}
// A socket's place in the blueprint's dump: the first "trans" after the socket naming this asset as its 1p mesh.
bool SocketOf(const std::string& text, const char* asset, float* out) {
    const size_t at = text.find(std::string("Asset1p: -> ") + asset + " ");
    if (at == std::string::npos)
        return false;
    const size_t trans = text.find("trans: Vec3", at);
    return trans != std::string::npos && std::sscanf(text.c_str() + trans, "trans: Vec3 x: %f y: %f z: %f", &out[0], &out[1], &out[2]) == 3;
}

void M3(const std::string& dir) {
    const std::string back = dir + "\\gamemesh\\general_back_sight_1p_mesh\\", front = dir + "\\gamemesh\\general_front_sight_1p_mesh\\";
    const float backAt[12] = {1, 0, 0, kBackSocket[0], 0, 1, 0, kBackSocket[1], 0, 0, 1, kBackSocket[2]};
    const float frontAt[12] = {1, 0, 0, kFrontSocket[0], 0, 1, 0, kFrontSocket[1], 0, 0, 1, kFrontSocket[2]};
    const float* backRest[1] = {backAt};
    const float* frontRest[1] = {frontAt};
    const Mesh backDots = LoadMesh(back + "mesh_48_3198_", kBackDotsCount, kBackDotsStart, backRest, 1);
    const Mesh backBody = LoadMesh(back + "mesh_3198_0_", kBackSightCount, kBackSightStart, backRest, 1);
    const Mesh frontDot = LoadMesh(front + "mesh_24_576_", kFrontDotCount, kFrontDotStart, frontRest, 1);
    const Mesh frontBody = LoadMesh(front + "mesh_576_0_", kFrontSightCount, kFrontSightStart, frontRest, 1);
    // The sockets as the blueprint has them, where its dump is there.
    const std::string blueprint = ReadFile(dir + "\\gamesounds\\ebx\\weapons_p90_p90.txt");
    float bs[3] = {}, fs[3] = {};
    const bool haveBlueprint = !blueprint.empty();
    const bool sockets = !haveBlueprint || (SocketOf(blueprint, "weapons/accessories/general_sight/general_back_sight_1p_mesh", bs) &&
                                            SocketOf(blueprint, "weapons/accessories/general_sight/general_front_sight_1p_mesh", fs) &&
                                            Distance(bs, kBackSocket) < 1e-6f && Distance(fs, kFrontSocket) < 1e-6f);
    const std::string scan = ReadFile(dir + "\\survey\\P90_zoom.txt");
    float eye[3] = {}, forward[3] = {}, fov = 0.0f;
    const bool haveScan = !scan.empty() && ViewLine(scan, kFrameBone, eye, forward, fov);
    float rests[4][12];
    Rests(rests);
    const float* restOf[4] = {rests[0], rests[1], rests[2], rests[3]};
    const Mesh posed = LoadMesh(dir + "\\gamemesh\\p90_1p_mesh\\mesh_16398_0_", kBody, kBodyStart, restOf, 4);
    if (!backDots.ok || !backBody.ok || !frontDot.ok || !frontBody.ok || !posed.ok)
        Skip("M3", "no P90 or irons' dumps in " + dir + "\\gamemesh\\ (" + kMakeMesh + "; " + kMakeIrons + ")");
    if (!haveScan)
        Skip("M3", "no zoomed line in " + dir + "\\survey\\P90_zoom.txt (the main session's drawscan 40, zoomed after \"FOV: source 40.0\", in Comrades)");
    if (!backDots.ok || !backBody.ok || !frontDot.ok || !frontBody.ok || !posed.ok || !haveScan)
        return;
    // Its dots: the back sight's pair (either side of the middle), the front sight's one: their middles.
    const Box frontBox = BoxOf(frontDot, [](const float*, int) { return true; });
    const Box left = BoxOf(backDots, [](const float* q, int) { return q[0] > 0.0f; }), right = BoxOf(backDots, [](const float* q, int) { return q[0] < 0.0f; });
    const float fx = (frontBox.lo[0] + frontBox.hi[0]) * 0.5f, fy = (frontBox.lo[1] + frontBox.hi[1]) * 0.5f, fz = (frontBox.lo[2] + frontBox.hi[2]) * 0.5f;
    const float lx = (left.lo[0] + left.hi[0]) * 0.5f, rx = (right.lo[0] + right.hi[0]) * 0.5f;
    const float ry = (left.lo[1] + left.hi[1] + right.lo[1] + right.hi[1]) * 0.25f, rz = (left.lo[2] + left.hi[2] + right.lo[2] + right.hi[2]) * 0.25f;
    const float rearX = (lx + rx) * 0.5f;
    const float up = std::atan((ry - fy) / (fz - rz)) / kDegree, sideways = std::atan((rearX - fx) / (fz - rz)) / kDegree;
    // The rows' line at the muzzle: the dots' carried on to kSights' z.
    const float muzzleY = fy + (fy - ry) * (kSights[2] - fz) / (fz - rz);
    const bool line = frontBox.n > 3 && left.n > 3 && right.n > 3 && Near(fx, kSights[0], 0.001f) && Near(rearX, kSights[0], 0.001f) && Near(muzzleY, kSights[1], 0.001f) &&
                      Near(fz, kFrontDotZ, 0.001f) && Near(rz, kRearDotZ, 0.001f) && Near(lx, kRearDotX, 0.0005f) && Near(-rx, kRearDotX, 0.0005f) &&
                      std::fabs(up - kUp) <= 0.1f && std::fabs(sideways - kRight) <= 0.2f;
    // The eye on that line: its distance from it at its own z, and the rows' own copy of the scan's line.
    const float lineY = fy + (ry - fy) * (fz - eye[2]) / (fz - rz), lineX = fx + (rearX - fx) * (fz - eye[2]) / (fz - rz);
    const float off = std::sqrt((eye[0] - lineX) * (eye[0] - lineX) + (eye[1] - lineY) * (eye[1] - lineY));
    bool rows = Near(fov, 40.0f, 0.01f) && Near(eye[2], kEyeZ, 0.0005f);
    for (int i = 0; i < 3; ++i)
        rows = rows && Near(eye[i], kScanEye[i], 0.0005f) && Near(forward[i], kScanForward[i], 0.0005f);
    // The same eye in its other bones: the frame's through each one's rest (the magazine's a turn).
    float worstEye = 0.0f, worstForward = 0.0f;
    bool others = true;
    for (int b = 0; b < 3; ++b) {
        float e[3], f[3], v = 0.0f, inverse[12], want[3], wantForward[3];
        others = others && ViewLine(scan, b, e, f, v);
        if (!others)
            break;
        Invert(rests[b], inverse);
        Apply(inverse, eye, want);
        for (int i = 0; i < 3; ++i)
            wantForward[i] = inverse[i * 4] * forward[0] + inverse[i * 4 + 1] * forward[1] + inverse[i * 4 + 2] * forward[2];
        worstEye = std::max(worstEye, Distance(e, want));
        for (int i = 0; i < 3; ++i)
            worstForward = std::max(worstForward, std::fabs(f[i] - wantForward[i]));
    }
    // kRearZ: where the surface of the gun and its irons first comes within 1 cm of the dots' line going forward from the eye (skin.cpp's kHeldEyes: its
    // triangles, each looked at on a 24 by 24 grid; its vertices' first printed too).
    const auto within = [&](const float* q) {
        if (q[2] <= eye[2])
            return false;
        const float y = fy + (ry - fy) * (fz - q[2]) / (fz - rz), x = fx + (rearX - fx) * (fz - q[2]) / (fz - rz);
        return std::sqrt((q[0] - x) * (q[0] - x) + (q[1] - y) * (q[1] - y)) < 0.01f;
    };
    float first = 1e9f, firstVertex = 1e9f;
    for (const Mesh* mesh : {&posed, &backBody, &frontBody}) {
        for (size_t v = 0; v < mesh->bone.size(); ++v)
            if (within(mesh->At(v)))
                firstVertex = std::min(firstVertex, mesh->At(v)[2]);
        for (size_t t = 0; t + 2 < mesh->tri.size(); t += 3) {
            const float* a = mesh->At(mesh->tri[t]);
            const float* b = mesh->At(mesh->tri[t + 1]);
            const float* c = mesh->At(mesh->tri[t + 2]);
            constexpr int kGrid = 24;
            for (int i = 0; i <= kGrid; ++i)
                for (int j = 0; i + j <= kGrid; ++j) {
                    const float u = static_cast<float>(i) / kGrid, w = static_cast<float>(j) / kGrid;
                    const float q[3] = {a[0] + (b[0] - a[0]) * u + (c[0] - a[0]) * w, a[1] + (b[1] - a[1]) * u + (c[1] - a[1]) * w,
                                        a[2] + (b[2] - a[2]) * u + (c[2] - a[2]) * w};
                    if (q[2] < first && within(q))
                        first = q[2];
                }
        }
    }
    const bool rearOk = Near(first, kRearZ, 0.001f);
    char what[1100];
    std::snprintf(what, sizeof(what), "its irons at the blueprint's sockets (%s) %d: the front dot (%.4f %.4f %.4f), the rear pair at x %.4f and %.4f, (%.4f %.4f %.4f) "
                                      "their middle: %.3f degrees up, %.3f sideways, at the muzzle y %.4f; the rows' line %d; the game's zoomed eye (%.3f %.3f %.3f), "
                                      "forward (%.4f %.4f %.4f), FOV %.2f: the rows' scan %d, %.2f mm off the dots' line (1.5 wanted: kEyeMeasured, its kHeldEyes row); "
                                      "in the magazine's (turned), the knobs' and the trigger's bones the frame's through their rests to %.2f mm and %.4f %d; the first "
                                      "of the gun's and its irons' surface within 1 cm of the line forward of the eye at z %.4f (kRearZ %.4f; their vertices' first %.4f) %d",
                  haveBlueprint ? "read" : "the test's copy", sockets, fx, fy, fz, lx, rx, rearX, ry, rz, up, sideways, muzzleY, line, eye[0], eye[1], eye[2],
                  forward[0], forward[1], forward[2], fov, rows, off * 1000.0f, worstEye * 1000.0f, worstForward,
                  others && worstEye <= 0.0015f && worstForward <= 0.002f, first, kRearZ, firstVertex, rearOk);
    Check(sockets && line && rows && off <= 0.0015f && kEyeMeasured && others && worstEye <= 0.0015f && worstForward <= 0.002f && rearOk, "M3", what);
}

// ---------------------------------------------------------------- B: by hand (handmag.cpp, as hands.cpp feeds it)

constexpr float kDt = 1.0f / 72.0f;
constexpr float kPullDead = 0.006f;  // handmag.cpp's: the pull that does nothing yet
constexpr float kWayOffReach = 0.08f;  // handmag.cpp's kWayOff: the hand this far off the way leaves it in
constexpr float kHandInGlove[2][3] = {{0.5363f, 1.0976f, 0.2092f}, {-0.5363f, 1.0976f, 0.2092f}};  // handmag.cpp's
// The gun in the view: 10 degrees yawed, out in front, as the other street guns' tests have it.
const float kGunPose[12] = {0.9848f, 0.0f, 0.1736f, 0.05f, 0.0f, 1.0f, 0.0f, -0.2f, -0.1736f, 0.0f, 0.9848f, -0.6f};
const char* const kSide[2] = {"left", "right"};

handmag::Frame Base(int side) {
    handmag::Frame f;
    f.dt = kDt;
    f.gun = &kMag;
    f.gunTracked = true;
    std::memcpy(f.gunPose, kGunPose, sizeof(f.gunPose));
    std::memcpy(f.frontGrip, kLeftPalm, sizeof(f.frontGrip));
    f.side = side;
    f.left = true;
    f.spare = true;
    return f;
}
void Reset(int side) {
    handmag::Clear();
    handmag::Frame f = Base(side);
    f.gun = nullptr;
    handmag::Update(f);
    f = Base(side);
    handmag::Update(f);
}
void ToGun(const float* inView, float* onGun) {
    const float d[3] = {inView[0] - kGunPose[3], inView[1] - kGunPose[7], inView[2] - kGunPose[11]};
    for (int a = 0; a < 3; ++a)
        onGun[a] = kGunPose[a] * d[0] + kGunPose[4 + a] * d[1] + kGunPose[8 + a] * d[2];
}
// Its way off at this far along it (its rows' lengths): between the two rows about it, blended and made a turn again.
void WayOff(float at, float* out) {
    const auto& rows = magposes::kP90WayOff;
    const int n = static_cast<int>(std::size(rows));
    int i = 0;
    while (i + 2 < n && rows[i + 1][0] < at)
        ++i;
    const float span = rows[i + 1][0] - rows[i][0], s = std::clamp(span > 1e-6f ? (at - rows[i][0]) / span : 1.0f, 0.0f, 1.0f);
    for (int j = 0; j < 12; ++j)
        out[j] = rows[i][1 + j] + (rows[i + 1][1 + j] - rows[i][1 + j]) * s;
    float* r0 = out;
    float* r1 = out + 4;
    float* r2 = out + 8;
    const float l0 = std::sqrt(r0[0] * r0[0] + r0[1] * r0[1] + r0[2] * r0[2]);
    for (int k = 0; k < 3; ++k)
        r0[k] /= l0;
    const float d = r1[0] * r0[0] + r1[1] * r0[1] + r1[2] * r0[2];
    for (int k = 0; k < 3; ++k)
        r1[k] -= d * r0[k];
    const float l1 = std::sqrt(r1[0] * r1[0] + r1[1] * r1[1] + r1[2] * r1[2]);
    for (int k = 0; k < 3; ++k)
        r1[k] /= l1;
    r2[0] = r0[1] * r1[2] - r0[2] * r1[1], r2[1] = r0[2] * r1[0] - r0[0] * r1[2], r2[2] = r0[0] * r1[1] - r0[1] * r1[0];
}
// That side's glove holding the magazine moved from its seat by this (on the gun).
void GloveWithMag(int side, const float* onGun, float* glove) {
    float inView[12];
    Compose(kGunPose, onGun, inView);
    handmag::GloveFor(kMag, inView, glove, side);
}
void GloveMoved(int side, float x, float y, float z, float* glove) {
    const float off[12] = {1, 0, 0, x, 0, 1, 0, y, 0, 0, 1, z};
    GloveWithMag(side, off, glove);
}
// The glove of that side as a fist on a knob (the back of the hand up), its hand's middle at this place on the gun (scarhtest's: the take needs only
// the hand's middle and the palm's way).
void GloveAtKnob(int side, const float* place, float* glove) {
    const float sx = side == 1 ? -1.0f : 1.0f;
    float inGun[12] = {0.0f, 0.0f, sx, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f};
    float at[3];
    for (int i = 0; i < 3; ++i)
        at[i] = inGun[i * 4] * kHandInGlove[side][0] + inGun[i * 4 + 1] * kHandInGlove[side][1] + inGun[i * 4 + 2] * kHandInGlove[side][2];
    for (int i = 0; i < 3; ++i)
        inGun[i * 4 + 3] = place[i] - at[i];
    Compose(kGunPose, inGun, glove);
}
// The magazine's top on the gun where the module draws it now.
void TopOnGun(const handmag::Result& r, float* onGun) {
    float top[3];
    Apply(r.magPose, kTop, top);
    ToGun(top, onGun);
}
// A glove's hand's middle on the gun.
void MiddleOnGun(const float* glove, int side, float* onGun) {
    float at[3];
    Apply(glove, kHandInGlove[side], at);
    ToGun(at, onGun);
}

void B1(int side) {
    // Along its way: the glove carried with the magazine as the way moves it, 4 mm along a frame.
    Reset(side);
    handmag::Frame f = Base(side);
    const float seat[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    GloveWithMag(side, seat, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    handmag::Result r = handmag::Update(f);
    const bool grabbed = r.grabbed;
    float freeAt = -1.0f, offWay = 0.0f;
    int drawn = 0;
    for (int i = 1; i <= 60 && freeAt < 0.0f; ++i) {
        const float at = 0.004f * i;
        float way[12];
        WayOff(at, way);
        GloveWithMag(side, way, f.glove);
        r = handmag::Update(f);
        if (r.pulledOut) {
            freeAt = at;
            break;
        }
        if (r.mag) {
            // The drawn top on the way's path (its nearest point of the path, 1 mm steps).
            float top[3], nearest = 1e9f;
            TopOnGun(r, top);
            for (int k = 0; k <= 200; ++k) {
                float w[12], p[3];
                WayOff(0.001f * k, w);
                Apply(w, kTop, p);
                nearest = std::min(nearest, Distance(p, top));
            }
            offWay = std::max(offWay, nearest);
            ++drawn;
        }
    }
    const float wanted = magposes::kP90WayFree + kPullDead;
    // Pushed straight down into the gun instead, 3 mm a frame: never out; let go of once the hand's 8 cm off its way (it starts up and back).
    Reset(side);
    f = Base(side);
    GloveMoved(side, 0.0f, 0.0f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool grabbedDown = handmag::Update(f).grabbed;
    float letAt = -1.0f;
    bool outDown = false;
    for (int i = 1; i <= 50 && letAt < 0.0f; ++i) {
        GloveMoved(side, 0.0f, -0.003f * i, 0.0f, f.glove);
        const handmag::Result d = handmag::Update(f);
        outDown = outDown || d.pulledOut;
        if (!handmag::Holding())
            letAt = 0.003f * i;
    }
    char what[500];
    std::snprintf(what, sizeof(what), "the %s hand on the seated magazine: taken %d, drawn along its way %d frames (its top at most %.1f mm off the way's path), free "
                                      "at %.0f mm along (its way's free %.0f and the dead pull %.0f: %.0f); pushed straight down into the gun: taken %d, never out %d, "
                                      "let go of at %.0f mm (8 cm off its way: %.0f)",
                  kSide[side], grabbed, drawn, offWay * 1000.0f, freeAt * 1000.0f, magposes::kP90WayFree * 1000.0f, kPullDead * 1000.0f, wanted * 1000.0f,
                  grabbedDown, !outDown, letAt * 1000.0f, kWayOffReach * 1000.0f);
    Check(grabbed && drawn > 20 && offWay <= 0.005f && freeAt >= wanted - 0.004f && freeAt <= wanted + 0.012f && grabbedDown && !outDown &&
              letAt >= kWayOffReach - 0.003f && letAt <= kWayOffReach + 0.012f,
          "B1", what);
}

void B2(int side) {
    // X (input.cpp: a button gun's magazine dropped only where HeldMagGun's gun has a button): this one has none, so X is the game's own reload, held.
    Reset(side);
    handmag::Frame f = Base(side);
    GloveMoved(side, 0.0f, 0.0f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool grabbed = handmag::Update(f).grabbed;
    for (int i = 1; i <= 8; ++i) {
        float way[12];
        WayOff(0.004f * i, way);
        GloveWithMag(side, way, f.glove);
        handmag::Update(f);
    }
    const bool holding = handmag::BusySide() == side && handmag::Holding();
    char what[300];
    std::snprintf(what, sizeof(what), "the %s hand drawing the seated magazine 3 cm along its way (taken %d, on it %d): no magazine button %d (X: the game's own "
                                      "reload, held), nothing knocks it off (noKnock %d)",
                  kSide[side], grabbed, holding, !kMag.button, kMag.noKnock);
    Check(grabbed && holding && !kMag.button && kMag.noKnock, "B2", what);
}

void B3(int side) {
    Reset(side);
    handmag::Frame f = Base(side);
    f.wellEmpty = true;
    GloveMoved(side, 0.0f, -0.25f, 0.0f, f.glove);  // (from the belly: 25 cm under its seat)
    handmag::Update(f);
    f.squeeze = 1.0f;
    f.shoulder = true;
    handmag::Result r = handmag::Update(f);
    const bool took = r.took;
    f.shoulder = false;
    for (int i = 0; i < 4; ++i)
        handmag::Update(f);
    // Brought up to where its way on starts, turned as the game's fresh one comes in, 4 cm above it: 1 cm a frame, then held there.
    float start[12];
    std::memcpy(start, magposes::kP90WayOn[0] + 1, sizeof(start));
    const float to[3] = {start[3], start[7] + 0.04f, start[11]};
    bool caught = false, seated = false;
    int seatedAt = -1;
    for (int i = 0; i < 160 && !seated; ++i) {
        const float s = std::min(1.0f, i / 30.0f);
        float at[12];
        std::memcpy(at, start, sizeof(at));
        at[3] = to[0] * s, at[7] = -0.25f + (to[1] + 0.25f) * s, at[11] = to[2] * s;
        GloveWithMag(side, at, f.glove);
        r = handmag::Update(f);
        caught = caught || r.caught;
        if (r.seated)
            seated = true, seatedAt = i;
    }
    char what[300];
    std::snprintf(what, sizeof(what), "a fresh one (%s hand) from the belly, brought to where its way on starts (%.0f mm behind its seat, %.0f up): taken %d, caught %d, "
                                      "seated along its way %d (frame %d)",
                  kSide[side], -start[11] * 1000.0f, start[7] * 1000.0f, took, caught, seated, seatedAt);
    Check(took && caught && seated, "B3", what);
}

void B4(int side) {
    bool flicked = false, touchedAny = false;
    for (const float speed : {2.0f, 4.0f}) {
        Reset(side);
        handmag::Frame f = Base(side);
        handmag::Update(f);
        // A fresh one swept forward along the top into the seated one's rear end, from 20 cm behind its seat, 5 mm above it.
        float z = -0.20f;
        const float y = 0.005f;
        GloveMoved(side, 0.0f, y, z, f.glove);
        handmag::Update(f);
        f.squeeze = 1.0f;
        f.shoulder = true;
        handmag::Update(f);
        f.shoulder = false;
        for (int i = 0; i < 12; ++i)
            handmag::Update(f);
        for (int i = 0; i < 400 && z < 0.10f; ++i) {
            z += speed * kDt;
            GloveMoved(side, 0.0f, y, z, f.glove);
            const handmag::Result r = handmag::Update(f);
            flicked = flicked || r.flicked;
            touchedAny = touchedAny || r.touched;
        }
    }
    char what[300];
    std::snprintf(what, sizeof(what), "a fresh one (%s hand) swept along the top into the seated one's rear at 2 and at 4 m/s: never knocked off %d (noKnock %d)",
                  kSide[side], !flicked, kMag.noKnock);
    Check(!flicked && kMag.noKnock, "B4", what);
}

struct Rack {
    bool taken = false, let = false, charged = false, home = false, fitted = false;
    float back = 0.0f, middle[3] = {};
};
// The knobs by the trigger: the hand's middle 3 cm out from its own side's knob (the left's left of the left knob, the right's right of the right one),
// a fist, drawn back 4 mm a frame, let go.
Rack DrawKnobs(int side, int frames) {
    Reset(side);
    handmag::Frame f = Base(side);
    const float sx = side == 1 ? -1.0f : 1.0f;
    const float at[3] = {sx * (kLeftKnob[0] + 0.03f), kLeftKnob[1], kLeftKnob[2]};
    GloveAtKnob(side, at, f.glove);
    handmag::Update(f);
    f.trigger = 1.0f;
    Rack k;
    handmag::Result r = handmag::Update(f);
    k.taken = r.leverTaken;
    for (int i = 1; i <= frames; ++i) {
        const float back[3] = {at[0], at[1], at[2] - 0.004f * i};
        GloveAtKnob(side, back, f.glove);
        r = handmag::Update(f);
        k.back = r.leverBack;
        if (i == 1) {  // (the glove where the module draws it on the knobs: its hand's middle, back where the knobs are)
            MiddleOnGun(r.glove, side, k.middle);
            k.middle[2] += r.leverBack;
            k.fitted = r.leverFingers == magposes::kP90LeverFingers;
        }
    }
    f.trigger = 0.0f;
    r = handmag::Update(f);
    k.let = r.leverLet, k.charged = r.charged;
    float last = r.leverBack;
    for (int i = 0; i < 12; ++i)
        last = handmag::Update(f).leverBack;
    k.home = last == 0.0f;
    return k;
}
void B5(int side) {
    const Rack all = DrawKnobs(side, 30), under = DrawKnobs(side, 12), past = DrawKnobs(side, 14);
    const float sx = side == 1 ? -1.0f : 1.0f;
    char what[500];
    std::snprintf(what, sizeof(what), "the %s hand's trigger at the %s knob: taken %d, its fitted hand on it %d, the glove's middle at (%.4f %.4f %.4f) (its own side's: "
                                      "x %s 2 cm) %d, drawn %.1f mm (its travel %.1f), let go: a round chambered %d, the knobs home %d; drawn %.0f mm: none %d; drawn %.0f "
                                      "mm (past half): one %d",
                  kSide[side], kSide[side], all.taken, all.fitted, all.middle[0], all.middle[1], all.middle[2], side == 1 ? "under -" : "over", sx * all.middle[0] > 0.02f,
                  all.back * 1000.0f, kKnobTravel * 1000.0f, all.let && all.charged, all.home, under.back * 1000.0f, under.let && !under.charged,
                  past.back * 1000.0f, past.let && past.charged);
    Check(all.taken && all.fitted && sx * all.middle[0] > 0.02f && Near(all.back, kKnobTravel, 0.002f) && all.let && all.charged && all.home && under.taken &&
              under.let && !under.charged && past.taken && past.let && past.charged && under.back < kKnobTravel * 0.5f && past.back > kKnobTravel * 0.5f,
          "B5", what);
}

void B6() {
    float left[12], right[12];
    GloveMoved(0, 0.0f, 0.0f, 0.0f, left);
    GloveMoved(1, 0.0f, 0.0f, 0.0f, right);
    float lg[3], rg[3];
    MiddleOnGun(left, 0, lg);
    MiddleOnGun(right, 1, rg);
    const float middle = handmag::PartMiddle(kMag);
    const bool mag = Near(lg[0] - middle, middle - rg[0], 0.002f) && Near(lg[1], rg[1], 0.002f) && Near(lg[2], rg[2], 0.002f) && lg[0] > 0.02f && rg[0] < -0.02f;
    const Rack l = DrawKnobs(0, 2), r = DrawKnobs(1, 2);
    const bool knobs = Near(l.middle[0], -r.middle[0], 0.002f) && Near(l.middle[1], r.middle[1], 0.002f) && Near(l.middle[2], r.middle[2], 0.002f);
    char what[500];
    std::snprintf(what, sizeof(what), "the hands' middles on the seated magazine: left (%.4f %.4f %.4f), right (%.4f %.4f %.4f): mirrored about its middle x %.4f, each "
                                      "on its own side %d; on the knobs: left (%.4f %.4f %.4f), right (%.4f %.4f %.4f): mirrored about the gun's middle %d",
                  lg[0], lg[1], lg[2], rg[0], rg[1], rg[2], middle, mag, l.middle[0], l.middle[1], l.middle[2], r.middle[0], r.middle[1], r.middle[2], knobs);
    Check(mag && knobs, "B6", what);
}

void B7(const std::string& src) {
    const std::string hands = ReadText(src + "\\hands.cpp");
    if (hands.empty()) {
        Skip("B7", "no " + src + "\\hands.cpp");
        return;
    }
    // hands.cpp's rule: a way whose grab point is above its seat at its middle row leaves the gun upward.
    const auto upward = [](const handmag::Gun& gun) {
        float middle[3];
        Apply(gun.way->off[gun.way->offCount / 2] + 1, gun.grab, middle);
        return middle[1] > gun.grab[1];
    };
    const bool p90Up = upward(kMag), f2000Up = upward(f2000rows::kMag);
    // Its keys as hands.cpp makes them: the seated one's hold at 1.0 and 1.3 s, then the place each of the way's rows puts the grab point at 1.3 s and
    // 0.7 s of how far along it is (the last row's at 2.0 s), eased in and out between keys (heldtest::KeyAt, as hands.cpp eases them); squeezed from
    // 1.1 to 2.2 s; 72 frames a second.
    const handmag::BoxWay& w = *kMag.way;
    const float length = w.off[w.offCount - 1][0];
    std::vector<heldtest::Key> keys = {{1.0f, {0.0f, 0.0f, 0.0f}}, {1.3f, {0.0f, 0.0f, 0.0f}}};
    for (int k = 1; k < w.offCount; ++k) {
        float at[3];
        Apply(w.off[k] + 1, kMag.grab, at);
        keys.push_back({1.3f + 0.7f * w.off[k][0] / length, {at[0] - kMag.grab[0], at[1] - kMag.grab[1], at[2] - kMag.grab[2]}});
    }
    keys.push_back({2.4f, {keys.back().off[0], keys.back().off[1], keys.back().off[2]}});
    const float* pull = keys[keys.size() - 2].off;
    const float straight = std::sqrt(pull[0] * pull[0] + pull[1] * pull[1] + pull[2] * pull[2]);
    // The same pull drawn straight to the way's end instead: its box stays in (why hands.cpp goes through the rows).
    const auto run = [&](bool throughRows, float& freeTime) {
        Reset(0);
        handmag::Frame f = Base(0);
        bool took = false;
        freeTime = -1.0f;
        for (int i = 0; i <= 100 && freeTime < 0.0f; ++i) {
            const float t = 1.0f + i * kDt;
            float off[3];
            if (throughRows) {
                heldtest::KeyAt(keys.data(), static_cast<int>(keys.size()), t, off);
            } else {
                float s = std::clamp((t - 1.3f) / 0.7f, 0.0f, 1.0f);
                s = s * s * (3.0f - 2.0f * s);
                for (int a = 0; a < 3; ++a)
                    off[a] = pull[a] * s;
            }
            GloveMoved(0, off[0], off[1], off[2], f.glove);
            f.squeeze = t >= 1.1f && t < 2.2f ? 1.0f : 0.0f;
            const handmag::Result r = handmag::Update(f);
            took = took || r.grabbed;
            if (r.pulledOut)
                freeTime = t;
        }
        return took;
    };
    float freeTime = -1.0f, straightFree = -1.0f;
    const bool grabbed = run(true, freeTime);
    run(false, straightFree);
    // Then its fresh one (hands.cpp's keys from 3.5 s): taken at the belly (here 25 cm under its seat, B3's), brought by 4.4 s to its key "under" (for a
    // box with a way: where its way on starts puts the grab point, 3 cm further out to the side and 4 cm lower), the magazine tilted 0.4 about its top,
    // held to 4.7 s, back to the seated one's hold by 5.7 s; squeezed till 5.9 s: caught by the magnet and home along its way.
    float under[3];
    Apply(w.on[0] + 1, kMag.grab, under);
    for (int a = 0; a < 3; ++a)
        under[a] -= kMag.grab[a];
    under[0] += under[0] < 0.0f ? -0.03f : 0.03f, under[1] -= 0.04f;
    float seatedGlove[12], handOnMag[3];
    GloveMoved(0, 0.0f, 0.0f, 0.0f, seatedGlove);
    MiddleOnGun(seatedGlove, 0, handOnMag);
    struct Tilted {
        float time, off[3], tilt;
    };
    const Tilted fresh[4] = {{3.5f, {0.0f, -0.25f, 0.0f}, 0.0f}, {4.4f, {under[0], under[1], under[2]}, 0.4f}, {4.7f, {under[0], under[1], under[2]}, 0.4f},
                             {5.7f, {0.0f, 0.0f, 0.0f}, 0.0f}};
    // hands.cpp's glove for a key: the hand holding a magazine turned by the tilt about x, moved so its middle is at the top plus the hand's place on it
    // turned by the tilt, plus the key's place.
    const auto gloveAt = [&](const float* off, float tilt, float* glove) {
        const float c = std::cos(tilt), sn = std::sin(tilt);
        const float tilted[12] = {1, 0, 0, 0, 0, c, sn, 0, 0, -sn, c, 0};
        float place[12], want[3], middle[3], onGun[3];
        Compose(kGunPose, tilted, place);
        handmag::GloveFor(kMag, place, glove, 0);
        const float fromTop[3] = {handOnMag[0] - kTop[0], handOnMag[1] - kTop[1], handOnMag[2] - kTop[2]};
        const float swung[3] = {fromTop[0], c * fromTop[1] + sn * fromTop[2], -sn * fromTop[1] + c * fromTop[2]};
        for (int a = 0; a < 3; ++a)
            onGun[a] = kTop[a] + swung[a] + off[a];
        Apply(kGunPose, onGun, want);
        Apply(glove, kHandInGlove[0], middle);
        for (int a = 0; a < 3; ++a)
            glove[a * 4 + 3] += want[a] - middle[a];
    };
    Reset(0);
    handmag::Frame f = Base(0);
    f.wellEmpty = true;
    gloveAt(fresh[0].off, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    f.shoulder = true;
    bool tookFresh = handmag::Update(f).took, caught = false, seated = false;
    f.shoulder = false;
    float seatedTime = -1.0f;
    for (int i = 1; i <= 200 && !seated; ++i) {
        const float t = 3.5f + i * kDt;
        float off[3] = {fresh[3].off[0], fresh[3].off[1], fresh[3].off[2]}, tilt = fresh[3].tilt;
        for (int k = 0; k + 1 < 4; ++k)
            if (t >= fresh[k].time && t < fresh[k + 1].time) {
                float s = (t - fresh[k].time) / (fresh[k + 1].time - fresh[k].time);
                s = s * s * (3.0f - 2.0f * s);
                for (int a = 0; a < 3; ++a)
                    off[a] = fresh[k].off[a] + (fresh[k + 1].off[a] - fresh[k].off[a]) * s;
                tilt = fresh[k].tilt + (fresh[k + 1].tilt - fresh[k].tilt) * s;
                break;
            }
        gloveAt(off, tilt, f.glove);
        f.squeeze = t < 5.9f ? 1.0f : 0.0f;
        const handmag::Result r = handmag::Update(f);
        caught = caught || r.caught;
        if (r.seated)
            seated = true, seatedTime = t;
    }
    const bool branch = Has(hands, "if (middleRow[1] > magGun->grab[1] && length > 0.0f) {") &&
                        Has(hands, "wayKeys.push_back({1.3f + 0.7f * w.off[k][0] / length, {at[0] - magGun->grab[0], at[1] - magGun->grab[1], at[2] - magGun->grab[2]}, 0.0f});") &&
                        Has(hands, "keys.insert(keys.end(), wayKeys.begin(), wayKeys.end());") &&
                        Has(hands, "keys.insert(keys.end(), {{2.0f, {pull[0], pull[1], pull[2]}, pullTilt}, {2.4f, {pull[0], pull[1], pull[2]}, pullTilt},");
    char what[800];
    std::snprintf(what, sizeof(what), "heldtest 1's scripted pull: its way leaves upward %d (the F2000's downward %d: its pull 16 cm down as before), the hand through "
                                      "its %d rows' places to (%.4f %.4f %.4f), untilted: taken %d, free at %.3f s (drawn from 1.3 to 2.0 s); drawn straight there "
                                      "instead (%.0f mm) it comes free %s; its fresh one to its key under (%.4f %.4f %.4f), tilted 0.4: taken %d, caught %d, home "
                                      "along its way %d (at %.3f s); hands.cpp's branch %d",
                  p90Up, !f2000Up, w.offCount - 1, pull[0], pull[1], pull[2], grabbed, freeTime, straight * 1000.0f,
                  straightFree < 0.0f ? "never (it stays in)" : "too", under[0], under[1], under[2], tookFresh, caught, seated, seatedTime, branch);
    Check(p90Up && !f2000Up && grabbed && freeTime > 1.3f && freeTime <= 2.0f + kDt && tookFresh && caught && seated && seatedTime < 5.9f && branch, "B7",
          what);
}

// ---------------------------------------------------------------- S: the sources

// A function's text, from its first line to the first line that closes it ("}" alone).
std::string Function(const std::string& text, const char* first) {
    const size_t at = text.find(first);
    if (at == std::string::npos)
        return {};
    const size_t end = text.find("\n}\n", at);
    return text.substr(at, end == std::string::npos ? std::string::npos : end - at);
}

void S1(const std::string& src) {
    const std::string skin = ReadText(src + "\\skin.cpp");
    if (skin.empty()) {
        Skip("S1", "no " + src + "\\skin.cpp");
        return;
    }
    const bool row = Has(skin, "#include \"p90rows.h\"") &&
                     Has(skin, "{p90rows::kBody, p90rows::kFrameBone, p90rows::kUp, {p90rows::kSights[0], p90rows::kSights[1], p90rows::kSights[2]},") &&
                     Has(skin, "{p90rows::kMuzzle[0], p90rows::kMuzzle[1], p90rows::kMuzzle[2]}, {p90rows::kPort[0], p90rows::kPort[1], p90rows::kPort[2]},") &&
                     Has(skin, "{p90rows::kRightPalm[0], p90rows::kRightPalm[1], p90rows::kRightPalm[2]},") &&
                     Has(skin, "{p90rows::kLeftPalm[0], p90rows::kLeftPalm[1], p90rows::kLeftPalm[2]}, &kP90Bones, p90rows::kDepth, p90rows::kSpreadRow,") &&
                     Has(skin, "p90rows::kShape, p90rows::kBodyStart, -1, 0, p90rows::kRight, !p90rows::kPalmsMeasured, !p90rows::kEyeMeasured, kOptInP90,") &&
                     Has(skin, "     !p90rows::kReloadMeasured},");
    const bool bones = Has(skin, "constexpr HeldMagBones kP90Bones{.gun = &p90rows::kMag, .colour = p90rows::kMagBone, .spareColour = -1, .roundsCount = 0,") &&
                       Has(skin, ".depth = {p90rows::kMagBone, -1}, .spareDepth = -1, .lever = p90rows::kKnobsBone,") &&
                       Has(skin, ".boxMax = {p90rows::kBoxMax[0], p90rows::kBoxMax[1], p90rows::kBoxMax[2]}, .reloadDoc = p90rows::kReloadDoc};");
    const bool sites[9] = {
        // Its default in one place (the review of 2026-12-09, as asvaltest A7 holds the AS Val's): p90rows::kOnByDefault where g_p90 starts, where it goes
        // back with no weapon.txt and what a read with no line takes, none of them a bare true, false, 1 or 0.
        Has(skin, "std::atomic<bool> g_p90{p90rows::kOnByDefault};") && !Has(skin, "g_p90{true}") && !Has(skin, "g_p90{false}"),
        Has(skin, "g_p90.store(p90rows::kOnByDefault, std::memory_order_relaxed);") && !Has(skin, "g_p90.store(true") && !Has(skin, "g_p90.store(false"),
        Has(skin, "    int p90 = p90rows::kOnByDefault ? 1 : 0;") && !Has(skin, "int p90 = 1;") && !Has(skin, "int p90 = 0;"),
        Has(skin, "if (const char* pw = weaponwords::WordAt(line, \"p90\")) {"),
        Has(skin, "if (g_p90.exchange(p90 != 0) != (p90 != 0)) {") &&
            Has(skin, "(p90 != 0) == p90rows::kOnByDefault ? (p90 ? \", the default\" : \", or no line: the default\") : \"\";") &&
            Has(skin, "Log(\"Held gun: the P90 held and worked by the mod (weapon.txt p90 1%s: its hold,") &&
            Has(skin, "Log(\"Held gun: the P90 the game's own, as before it (its hold and its reload: weapon.txt p90 0%s)\", byDefault);") &&
            !Has(skin, "weapon.txt p90 1, the default"),
        Has(skin, "              kOptInP90 = kOptInMp7 + 1;"),
        Has(skin, "case kOptInP90:\n        return g_p90.load(std::memory_order_relaxed);"),
        Has(skin, "!p90rows::kEyeMeasured, kOptInP90,"),
        Has(skin, "{kOptInP90, p90rows::kBody, p90rows::kEyeMeasured, p90rows::kReloadMeasured},"),
    };
    int site = 0;
    for (bool s : sites)
        site += s;
    const bool parts = Has(skin, "{p90rows::kBody, p90rows::kBackSightCount, p90rows::kBackSightStart},") &&
                       Has(skin, "{p90rows::kBody, p90rows::kBackDotsCount, p90rows::kBackDotsStart},") &&
                       Has(skin, "{p90rows::kBody, p90rows::kBackSightDepth, p90rows::kBackSightDepth},") &&
                       Has(skin, "{p90rows::kBody, p90rows::kFrontSightCount, p90rows::kFrontSightStart},") &&
                       Has(skin, "{p90rows::kBody, p90rows::kFrontDotCount, p90rows::kFrontDotStart},") &&
                       Has(skin, "{p90rows::kBody, p90rows::kFrontSightDepth, p90rows::kFrontSightDepth},") &&
                       Has(skin, "{p90rows::kBody, p90rows::kEyeZ, p90rows::kRearZ},");
    const bool spread = Has(skin, "p90rows::kSpeed},  // the P90 (p90rows::kSpreadRow)") && Has(skin, "\"p90rows.h's spread row is the P90's\"") &&
                        Has(skin, "g36crows::kSpreadRow + 1 == p90rows::kSpreadRow && std::size(kGuns) == p90rows::kSpreadRow + 1,");
    // Its 420: never IsBulletSpeed's (the SCAR-H's start dropped as on main), taken at the held write only with its row in hand, asserted its own.
    const std::string speeds = Function(skin, "bool IsBulletSpeed(float v) {");
    const bool listed = !speeds.empty() && !Has(speeds, "420.0f") && !Has(speeds, "p90rows::kSpeed");
    const bool p90Write = Has(skin, "shaped ? bulletspeed::Game(there[10]) : 0.0f, kind.optIn == kOptInP90,") &&
                          Has(skin, "static_assert(shotplace::kP90Speed == p90rows::kSpeed, \"shotplace.h's 420, taken only with the P90's row in hand, is the "
                                    "P90's own speed\");");
    char what[700];
    std::snprintf(what, sizeof(what), "skin.cpp: its kHeldKinds row of its header's constants %d, its HeldMagBones %d, the word's nine sites (its default "
                                      "p90rows::kOnByDefault, %s, in the flag, its reset and a read with no line, never a bare value; its change line's \"the default\" "
                                      "by it) %d of 9, kHeldParts' six irons' rows and its kHeldEyes row %d, its scatter row and both asserts (the chain's last) %d, "
                                      "IsBulletSpeed never 420 (the SCAR-H as on main) %d, the held write's 420 with its row in hand alone and shotplace.h's 420 "
                                      "asserted its own %d",
                  row, bones, p90rows::kOnByDefault ? "on" : "off", site, parts, spread, listed, p90Write);
    Check(row && bones && site == 9 && parts && spread && listed && p90Write, "S1", what);
}

void S2(const std::string& src) {
    const std::string tools = src + "\\..\\tools";
    const bool name = std::strcmp(gunprofile::NameOf("p90"), "P90") == 0 && gunprofile::RowOf("p90") == gunprofile::RowOf("g36c") + 1;
    const shaperecipes::Recipe* recipe = shaperecipes::Find("p90");
    const bool shape = recipe && recipe->frameBone == kFrameBone && std::strcmp(recipe->leaveOut, "0,1") == 0 && recipe->drawCount == 1 &&
                       recipe->draws[0].count == kBody && recipe->draws[0].start == kBodyStart && recipe->draws[0].ibBytes == kIndexBytes &&
                       recipe->draws[0].vbBytes == kVertexBytes && recipe->draws[0].bones == 4 && recipe->draws[0].restCount == 1 &&
                       recipe->draws[0].rest[0].bone == kTriggerBone && recipe->draws[0].rest[0].at[0] == kTriggerRest[0] &&
                       recipe->draws[0].rest[0].at[1] == kTriggerRest[1] && recipe->draws[0].rest[0].at[2] == kTriggerRest[2];
    const gunbodies::Body* body = gunbodies::For("p90");
    const bool fitted = body && body->spec && body->spec->capacity == 50 && body->spec->massRound == 0.0062f && body->spec->massEmpty == 2.6f &&
                        Near(body->hullMax[2], kMuzzle[2], 0.001f) && body->spec->hullPoints > 8 &&
                        gunbodies::AttachFor(kBackSightCount, kBackSightStart, 0) != nullptr && gunbodies::AttachFor(kFrontSightCount, kFrontSightStart, 0) != nullptr;
    const bool sound = magsound::Of("p90") == magsound::Stuff::kPlastic;
    const recoilguns::Row* r = RecoilRow();
    const bool recoil = r && r->body == kBody && r->shape && std::strcmp(r->shape, "p90") == 0 && r->kind == recoil::Kind::kSmg && r->magazine == 51 &&
                        r->speed == kSpeed && Near(r->kick.back.peak, kKickBackCm / 100.0f, 1e-6f) && Near(r->kick.heldShare, kHeldBackCm / kKickBackCm, 0.01f);
    const std::string loose = ReadText(src + "\\loose.cpp"), casings = ReadText(src + "\\casings.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv"),
                      sounds = ReadText(tools + "\\gamesounds.cpp"), holdpic = ReadText(tools + "\\holdpic.cpp"), fit = ReadText(tools + "\\gunbodyfit.cpp"),
                      speeds = ReadText(tools + "\\bulletspeedtest.cpp"), input = ReadText(src + "\\input.cpp");
    if (loose.empty() || casings.empty() || kick.empty() || sounds.empty() || holdpic.empty() || fit.empty() || speeds.empty() || input.empty()) {
        Skip("S2", "the sources not all there (" + src + ", " + tools + ")");
        return;
    }
    char want[400];
    std::snprintf(want, sizeof(want), "{\"p90\", {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, 0.0f, 0.0f, 0.10f, 0.0062f, 50, 1.15f},", kBoxMin[0], kBoxMin[1],
                  kBoxMin[2], kBoxMax[0], kBoxMax[1], kBoxMax[2]);
    const bool looseRow = Has(loose, want);
    std::snprintf(want, sizeof(want), "{\"p90\", casings::k9, {%.3ff, %.3ff, %.3ff}, {%.1ff, %.1ff, %.1ff}, {%.1ff, %.1ff, %.1ff},", kPort[0], kPort[1], kPort[2],
                  kPortTurn[0], kPortTurn[1], kPortTurn[2], kPortZoomTurn[0], kPortZoomTurn[1], kPortZoomTurn[2]);
    const bool casing = Has(casings, want);
    std::snprintf(want, sizeof(want), "P90\tweapons/p90/p90\tsmg\t%u\tp90\trecorded\t%.2f\t%d\t%.2f\t%d\t-\t0\tauto\t0.9\t0.25\t0.1\t1\t0\t%.2f\t-\t", kBody,
                  kKickBackCm, kKickBackMs, kKickRiseDeg, kKickRiseMs, kHeldBackCm);
    const bool kickLine = Has(kick, want);
    // gamesounds: its alias, its own wave, its four cuts at p90rows.h's times.
    bool cuts = Has(sounds, "{\"P90\", {\"p90\"}},") && Has(sounds, "static const char* const kP90Long = \"p90/p90_reload_1p_long_wave\";");
    const struct {
        const char* clip;
        double from, to;
    } clips[] = {{"mag_out", kMagOutFrom, kMagOutTo}, {"mag_in", kMagInFrom, kMagInTo}, {"lever", kLeverFrom, kLeverTo}, {"bolt", kBoltFrom, kBoltTo}};
    for (const auto& c : clips) {
        std::snprintf(want, sizeof(want), "{\"%s\", \"p90\", kP90Long, %.3f, %.3f, ", c.clip, c.from, c.to);
        cuts = cuts && Has(sounds, want);
    }
    std::snprintf(want, sizeof(want), "{\"p90\", \"P90_partial_gloves.bin\", %u, %u, \"mesh_16398_0_\", %d, {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, false},", kBody,
                  kBodyStart, kFrameBone, kRightPalm[0], kRightPalm[1], kRightPalm[2], kLeftPalm[0], kLeftPalm[1], kLeftPalm[2]);
    const bool hold = Has(holdpic, want);
    const bool fitRows = Has(fit, "{\"p90\", \"P90\", \"P90\", 16398, 0, 3, 3, 1u << 0 | 1u << 1, 2.6f, 0.0062f, 50, 1.0f, kPolymer, false, {}, {}, {}},") &&
                         Has(fit, "{3198, 0, 0, \"the P90's back sight\", \"gamemesh\\\\general_back_sight_1p_mesh\\\\mesh_3198_0_\",") &&
                         Has(fit, "{576, 0, 0, \"the P90's front sight\", \"gamemesh\\\\general_front_sight_1p_mesh\\\\mesh_576_0_\",");
    const bool bullets = Has(speeds, "// ---- b7: the bullets' start's places by the gun in hand") && Has(speeds, "shotplace::kP90Speed == 420.0f");
    const bool x = Has(input, "if (const handmag::Gun* gun = skin::HeldMagGun(); gun && gun->button) {");
    char what[800];
    std::snprintf(what, sizeof(what), "gunprofile's name after the G36C's %d; its shape's recipe (frame 3, 0 1 left out, the buffer's counts, its trigger's rest) %d; its "
                                      "loose body (50 of 6.2 g, 2.6 kg, the hull to its muzzle, its irons' points) %d; its magazine polymer %d; recoilguns.h's row (51, "
                                      "420 m/s) %d; loose.cpp's row %d, casings.cpp's %d, kick.tsv's line %d; gamesounds' alias, wave and four cuts %d; holdpic's row %d, "
                                      "gunbodyfit's three %d; bulletspeedtest's b7 %d; input.cpp's X for button guns alone %d",
                  name, shape, fitted, sound, recoil, looseRow, casing, kickLine, cuts, hold, fitRows, bullets, x);
    Check(name && shape && fitted && sound && recoil && looseRow && casing && kickLine && cuts && hold && fitRows && bullets && x, "S2", what);
}

// ---------------------------------------------------------------- --rest

int WriteRest(const std::string& dir) {
    float rests[4][12];
    Rests(rests);
    auto put = [&](unsigned count, unsigned start) {
        // gamesounds --mesh's palette file: 1024 floats, each entry a 3x4 (the identity past the draw's own).
        std::vector<float> palette(1024, 0.0f);
        const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        for (size_t b = 0; b < palette.size() / 12; ++b)
            std::memcpy(&palette[b * 12], identity, sizeof(identity));
        for (int e = 0; e < 4; ++e)
            std::memcpy(&palette[static_cast<size_t>(e) * 12], rests[e], sizeof(rests[e]));
        const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
        if (!Exists(stem + "vb0.bin")) {
            std::printf("p90test --rest: no dump %u/%u in %s (%s, then copy it there)\n", count, start, dir.c_str(), kMakeMesh);
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("p90test --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    const bool ok = put(kBody, kBodyStart) && put(kDepth, kDepth);  // (both passes the same four bones in order)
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
    std::printf("The P90 as a held gun (offline): the recordings and dumps in %s, the sources in %s\n", dir.c_str(), src.c_str());
    const GunSpec g = Spec();
    T1();
    T2();
    Recordings(dir, g);
    D1(dir, g);
    M1(dir);
    M2(dir);
    M3(dir);
    for (int side = 0; side < 2; ++side) {
        B1(side);
        B2(side);
        B3(side);
        B4(side);
        B5(side);
    }
    B6();
    B7(src);
    S1(src);
    S2(src);
    return Totals("p90test");
}
