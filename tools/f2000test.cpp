// The F2000 (Comrades' street, the PLR's from the parking deck on; Kaffarov's and The Great Destroyer's) as a held gun, without the game: its rows
// (src/f2000rows.h) against the game's own hands, reloads and kick in its recordings, its own mesh and sight, its magazine and handle by either hand
// through the very module hands.cpp runs (src/handmag.cpp), and the places in the sources that carry it (docs/research/street-guns.md). The street
// guns' template: tools/streetrec.h's reader and checks, the gun one GunSpec. Each check prints PASS or FAIL, SKIP with the command that makes what it
// reads, or UNPROVEN (what only the game in play proves); then the totals. The exit code is the number failed. Reads only (but --rest).
//   T1  every fitted table of the gun (its magazine's hold and fingers, its handle's over and under, its way's rows): each turn's determinant within
//       0.001 of 1 (bareholdtest h9a's rule), the holds and the way's rows rigid
//   T2  the rows themselves: its magazine's block every named place, a bullpup's (a button, nothing knocks it out, no bolt catch, its own way, not
//       rocked, no kick of its lever), its way in order from the seat to home, its sights along z at the muzzle's distance, what's measured (palms,
//       kick, reload) and what isn't (the zoomed eye), its waves' clips in order inside the long wave, its handle's moments in order and in its clips,
//       its spread row after the AS Val's, 600 m/s, "f2000", its draws' sizes
//   R1  the palms: Dima's gloves (entry 4 the left palm, 7 the right hand's root, skin.cpp's palm points) on the frame entry, the median of the still
//       frames before the first shot in both recordings (build\survey\F2000_partial.bin, F2000_empty.bin): spread 0.5 mm or less, the rows' within
//       1 mm; the same read on every other entry of the body more than 5 mm off (a wrong frame bone or palm fails)
//   R2  the frame rigid, the moving parts in their windows: every entry's rest on the frame (the still frames' medians) the rows' to 0.1 mm and 0.01
//       degrees, the rounds' too; every entry still (1 mm, 0.2 degrees) but in its own windows, Wep_Physic2 (moved by physics) free and the trigger
//       while firing: the magazine 4.906-6.234 s (45.2 cm at its furthest, at 5.156) in the part-used reload, 4.219-5.594 (54.1 cm) and 8.422-9.735
//       (45.2 cm) in the empty one's two, the handle 6.375-6.610 (its travel, 14.16 cm, at 6.454), each within 50 ms and 5 mm; the handle drawn
//       straight back (x and y within 0.2 mm, turned under 0.1 degrees)
//   R3  the kick: the first round on the frame (F2000_partial: against the frame before the count drops, cut at the second round's count, 62 ms on)
//       the rows' (kick.tsv's) 1.85 cm at 31 ms and 1.88 degrees at 47 ms, to 0.05 and 16 ms; held fire in F2000_empty 2.39 cm to 0.05, its own first
//       round the rows' to 0.1 and 16 ms, its 31 rounds; recoilguns.h's row from kick.tsv's (its body, shape, magazine, kick and held share)
//   R4  the counts: the part-used reload full again at 31 (recoilguns.h's magazine) at 6.234 s; the empty one 30 (no round chambered by the game's
//       count) at 6.313, then 31 after the second reload at 9.735; each within 16 ms, nothing else rising
//   M1  the draws: the "skeleton" lines of the game's files' dumps (build\gamemesh\f2000_1p_mesh\: the body 3 4 7 10 1, the depth pass the body's five
//       and the rounds', the rounds 8), the frame entry the one with the most of the body's vertices, the buffers' sizes the rows', its sight's three
//       draws (f2000_sight_1p_mesh\); in both recordings the depth pass's entries the body's and the rounds' every frame (its frame entry the body's)
//   D1  tools/dimagloves.h's converter on both recordings (build\survey\F2000_*_gloves.bin, dimagloves.exe): every record kept byte for byte, one
//       Marines' gloves' record (13755/15051) after each of Dima's gloves' records (none missing), its entries 1 and 37 Dima's 4 and 7 bit for bit,
//       and the palms read from the Marines' records R1's to 0.01 mm: the Marines' arms take the gun as Dima's do
//   M2  the mesh posed at the rows' rests: the magazine's own box the rows' to 1 mm, its top and grab on it; the muzzle the frame's furthest (to 1 mm),
//       its height the flash hider's middle; the port inside the frame's outline, on its right; the knob inside the handle's paddle out of the gun's
//       left, that box sidehandles.h's F2000 row's
//   M3  its sights' line: its own sight's rear ring and front dot (the sight's mesh, on the frame) give the rows' line (to 1.5 mm and 0.1 degrees), or
//       it's UNPROVEN, never a failure; the game's zoomed eye on it UNPROVEN till the runbook's Z1 (kEyeMeasured false: no kHeldEyes row)
//   B1  either hand: the seated magazine taken by its fitted hold and drawn along its own reload's way (the module's BoxWay), the magazine drawn on the
//       way, free once its grab point has come the way's free length past the dead pull, never before; drawn straight down too, it comes free
//   B2  either hand: X (the magazine button, the gun's) drops it from under a hand on it: the hand lets go, nothing pulled out (input.cpp's X: S2)
//   B3  either hand: a fresh one from the belly, brought up under the empty well, caught and seated along its way in
//   B4  either hand: a fresh one swept into the seated one at 2 and at 4 m/s never knocks it out (noKnock: the stock's deep well)
//   B5  either hand: the handle by the trigger at its knob on the gun's left: taken, drawn its whole travel (14.16 cm), let go: a round chambered, the
//       handle home; drawn 6 cm (under half) and let go: none; drawn 8 cm (past half): one
//   B6  the right's hold on the magazine the left's mirrored about its middle
//   U1  the fitted hand on the handle from below (magfit "under ... palm 7") against the gun's mesh at its rows' rests (build\mesh_18720_0_*, f2000test
//       --rest) and the gloves' dump (build\mesh_13755_15051_*), as asvaltest A10 measures the AS Val's (tools/streetunder.h: the gun less its handle's
//       bone with what lies between its sides counted as in it, and the handle's bone alone; 2 mm cells): its palm -2 to 8 mm off the gun or its knob,
//       the index's tip on the knob (3 mm off at most, within 2 cm of its middle), no part more than 4 mm in (the review of 2026-12-09: the first fit's
//       palm stood 34.9 mm off, a fist that never reached the knob)
//   S1  skin.cpp: the row of its header's constants, its HeldMagBones, the word's nine sites (the flag, its reset with no weapon.txt and a read with no
//       line all f2000rows::kOnByDefault and none a bare true, false, 1 or 0, its reader, its change line saying "the default" by it, its opt-in number,
//       KindOn's case, the row's opt-in, kStreetGuns' row), StreetRow and StreetRowsOneEach, OptInRowsOneEach's exemption (beside the Javelin's, since
//       the merge into int-1209), kHeldParts' three sight rows, its scatter row and both asserts, IsBulletSpeed's 430 and 390 and never 420, the
//       bullets' start's two writes by shotplace.h's rule (the P90's and the SCAR-H's rows passed at the held one), the knob's sidehandles assert, the
//       well by its shape
//   S2  the other tables: gunprofile's name (after the AS Val's), shaperecipes::Find("f2000") (its counts the buffer's), gunbodies::For("f2000"),
//       loose.cpp's and casings.cpp's rows, magsound (metal), kick.tsv's line, gamesounds' alias, wave and four cuts at f2000rows.h's times, holdpic's
//       and gunbodyfit's rows, sidehandles' text, bulletspeedtest's 430 and 390, input.cpp's X for a button gun
// The heldmagtest, otherhandtest, leverfingerstest, stretchtest and magseattest rows run its magazine and handle through the module too; seatresttest
// replays its recordings' seats; loosetest drops its magazine; learntest and profiletest hold its palms; dimaarmstest keeps its draws out of Dima's.
// Usage: f2000test [build folder [src folder]]   (the recordings' and dumps' folder: build by default; the sources: this program's ..\src by default)
//        f2000test --rest <folder>               (writes the F2000 dumps' palettes at its rows' rests: gamesounds --mesh writes each bone as the identity)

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

#include "../src/asvalrows.h"
#include "../src/f2000rows.h"
#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/handmag.h"
#include "../src/magsound.h"
#include "../src/recoilguns.h"
#include "../src/shaperecipes.h"
#include "../src/sidehandles.h"
#include "streetrec.h"
#include "streetunder.h"

namespace {

using namespace streetrec;
using namespace f2000rows;

const char* const kEntryNames[] = {"the trigger", "the handle", "the magazine", "Wep_Physic2", "the frame"};
// The gun as its recordings show it (2026-12-09, Comrades' first checkpoint, nobody in the headset; f2000rows.h's moments where it has them): the
// magazine's windows and furthest, the handle's, and the count's rises.
GunSpec Spec() {
    GunSpec g{};
    g.name = "F2000";
    g.recordings[0] = "F2000_partial", g.recordings[1] = "F2000_empty";
    g.body = kBody, g.bodyStart = kBodyStart, g.bodyEntries = 5, g.frame = kFrameBone;
    g.depth = kDepth, g.depthEntries = 6;
    g.rounds = kRoundsCount, g.roundsStart = kRoundsStart, g.depthRounds = kDepthRounds;
    g.entryNames = kEntryNames;
    g.physics = {kPhysic2Bone};
    g.trigger = kTriggerBone;
    g.windows = {{0, kMagBone, static_cast<int>(kOutFrom * 1000 + 0.5), static_cast<int>(kInHome * 1000 + 0.5), 0.452f},
                 {1, kMagBone, 4219, 5594, 0.541f},
                 {1, kMagBone, 8422, 9735, 0.452f},
                 {1, kHandleBone, static_cast<int>(kPullFrom * 1000 + 0.5), static_cast<int>(kHome * 1000 + 0.5), kHandleTravel}};
    g.rises = {{0, 31, static_cast<int>(kInHome * 1000 + 0.5)}, {1, 30, 6313}, {1, 31, 9735}};
    return g;
}
const char* kMakeRecordings = "the main session's allrec over the F2000's reloads in Comrades, 2026-12-09: copy build\\survey\\F2000_partial.bin and "
                              "F2000_empty.bin from the main checkout's build\\survey (docs/research/street-guns.md)";
const recoilguns::Row* RecoilRow() {
    for (const recoilguns::Row& r : recoilguns::kRows)
        if (std::strcmp(r.name, "F2000") == 0)
            return &r;
    return nullptr;
}
// Its bones' rests on the frame as 3x4s, by palette entry (the depth pass's: the rounds 5th).
void Rests(float out[6][12]) {
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int e = 0; e < 6; ++e)
        std::memcpy(out[e], identity, sizeof(identity));
    out[kTriggerBone][3] = kTriggerRest[0], out[kTriggerBone][7] = kTriggerRest[1], out[kTriggerBone][11] = kTriggerRest[2];
    out[kHandleBone][3] = kHandleRest[0], out[kHandleBone][7] = kHandleRest[1], out[kHandleBone][11] = kHandleRest[2];
    std::memcpy(out[kMagBone], kMagRest, sizeof(kMagRest));
    std::memcpy(out[kPhysic2Bone], kPhysic2Rest, sizeof(kPhysic2Rest));
    std::memcpy(out[kDepthRounds], kRoundsRest, sizeof(kRoundsRest));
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
        {"kF2000Hold", magposes::kF2000Hold, 1, true},
        {"kF2000LeverHold", magposes::kF2000LeverHold, 1, true},
        {"kF2000LeverUnderHold", magposes::kF2000LeverUnderHold, 1, true},
        {"kF2000Fingers", magposes::kF2000Fingers[0], handpose::kBones, false},
        {"kF2000LeverFingers", magposes::kF2000LeverFingers[0], handpose::kBones, false},
        {"kF2000LeverUnderFingers", magposes::kF2000LeverUnderFingers[0], handpose::kBones, false},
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
    for (const auto* rows : {&magposes::kF2000WayOff, &magposes::kF2000WayOn})
        for (const auto& row : *rows) {
            const float off = std::fabs(Determinant(row + 1) - 1.0f);
            if (off > worstDet)
                worstDet = off, worstName = "its way's rows";
            worstTurn = std::max(worstTurn, OffTurn(row + 1));
            ++turns;
        }
    char what[300];
    std::snprintf(what, sizeof(what), "%d turns of its fitted tables and its way's rows: each determinant within %.1e of 1 (1e-3 wanted; the worst: %s), the "
                                      "holds and the way's rows rigid (%.1e)",
                  turns, worstDet, worstName, worstTurn);
    Check(worstDet <= 1e-3f && worstTurn <= 1e-3f, "T1", what);
}

void T2() {
    const handmag::Gun& g = kMag;
    auto same = [](const float* a, const float* b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; };
    const bool places = same(g.top, kTop) && same(g.grab, kGrab) && same(g.paddle, kRelease) && same(g.hook, kHook) && same(g.lever, kKnob) &&
                        g.leverTravel == kHandleTravel && g.mouth == -magposes::kF2000WayFree && g.handOffset[0] == 0.0f && g.handOffset[1] == 0.0f &&
                        g.handOffset[2] == 0.0f && kGrab[1] < kTop[1] && kMiddle[1] < kTop[1] && kMiddle[1] > kGrab[1];
    bool back = true;
    for (int i = 0; i < 3; ++i)
        back = back && g.back[i][0] == kBack[i][0] && g.back[i][1] == kBack[i][1];
    back = back && kBack[0][0] > kBack[1][0] && kBack[1][0] > kBack[2][0];
    const bool hands = g.hold == magposes::kF2000Hold && g.fingers == magposes::kF2000Fingers && g.leverHold == magposes::kF2000LeverHold &&
                       g.leverFingers == magposes::kF2000LeverFingers && g.leverUnderHold == magposes::kF2000LeverUnderHold &&
                       g.leverUnderFingers == magposes::kF2000LeverUnderFingers && kReloadMeasured;
    const bool bullpup = g.button && g.noKnock && !g.boltCatch && !g.straight && g.rockIn == 0.0f && g.kickLever == 0.0f && g.belt == nullptr &&
                         g.leverNotch == 0.0f && g.leverSwing == 0.0f && !g.wide && g.way == &kWay;
    // Its way: off along increasing lengths from the seat (no turn, no move), free inside it; on in increasing times to home (no turn, no move).
    bool way = kWay.offCount == static_cast<int>(std::size(magposes::kF2000WayOff)) && kWay.onCount == static_cast<int>(std::size(magposes::kF2000WayOn)) &&
               kWay.free == magposes::kF2000WayFree && kWay.free > magposes::kF2000WayOff[0][0] && kWay.free < magposes::kF2000WayOff[kWay.offCount - 1][0];
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int i = 1; i < kWay.offCount; ++i)
        way = way && magposes::kF2000WayOff[i][0] > magposes::kF2000WayOff[i - 1][0];
    for (int i = 1; i < kWay.onCount; ++i)
        way = way && magposes::kF2000WayOn[i][0] > magposes::kF2000WayOn[i - 1][0];
    float offSeat = 0.0f, onHome = 0.0f;
    for (int j = 0; j < 12; ++j) {
        offSeat = std::max(offSeat, std::fabs(magposes::kF2000WayOff[0][1 + j] - identity[j]));
        onHome = std::max(onHome, std::fabs(magposes::kF2000WayOn[kWay.onCount - 1][1 + j] - identity[j]));
    }
    way = way && offSeat < 1e-4f && onHome < 2e-3f;
    // Its sights: along z (level: up 0, right 0), at the muzzle's distance; the rear ring and the front dot in order behind the muzzle.
    const bool sights = kUp == 0.0f && kRight == 0.0f && kSights[0] == 0.0f && kSights[2] == kMuzzle[2] && kRearRingZ < kFrontDotZ &&
                        kFrontDotZ < kMuzzle[2] && kRearZ == kRearRingZ && kDataFlash[2] < kMuzzle[2];
    const bool measured = kPalmsMeasured && !kEyeMeasured && kKickMeasured && kReloadMeasured && kEyeZ == 0.0f;
    const bool waves = kMagOutFrom > 0.0 && kMagOutFrom < kMagOutTo && kMagOutTo < kMagInFrom && kMagInFrom < kMagInTo && kMagInTo < kLeverFrom &&
                       kLeverFrom < kLeverTo && kLeverTo <= kBoltFrom && kBoltFrom < kBoltTo && kBoltTo < kLongWave && kShortWave < kLongWave;
    // The handle's moments in order, and inside the long wave's clips (the wave kReloadStart ahead of the bones): drawn in the lever's, home in the bolt's.
    const bool handle = kPullFrom < kPullTo && kPullTo < kLetGo && kLetGo < kHome && kPullFrom - kReloadStart >= kLeverFrom - 0.05 &&
                        kPullTo - kReloadStart <= kLeverTo + 0.05 && kHome - kReloadStart >= kBoltFrom - 0.05 && kHome - kReloadStart <= kBoltTo + 0.05;
    const bool reload = kOutFrom < kOutFar && kOutFar < kInFrom && kInFrom < kInHome;
    const bool rows = kSpreadRow == asvalrows::kSpreadRow + 1 && kSpeed == 600.0f && std::strcmp(kShape, "f2000") == 0 && kBody == 18720 && kDepth == 19032 &&
                      kRoundsStart == kBody && kIndexBytes == 2 * (kBody + kRoundsCount + kDepth) && kFrameBone == 4 && kMagBone == 2 &&
                      kHandleBone == 1 && kTriggerBone == 0 && kPhysic2Bone == 3 && kDepthRounds == 5 && kSightStart == 0 &&
                      kSightDotStart == kSightCount && kSightDepth == kSightCount + kSightDotCount;
    char what[800];
    std::snprintf(what, sizeof(what), "its magazine's block every named place %d, its back edges in order %d, its own fitted hands %d, a bullpup's block (a button, "
                                      "noKnock, no bolt catch, its way, not rocked) %d, its way in order from the seat to home %d (%.1e, %.1e); its sights along z "
                                      "at the muzzle %d; palms, kick and reload measured, the eye not %d; the clips in order in the %.3f s wave %d; the handle's "
                                      "moments in order, in its clips %d; the reload's %d; its draws, bones, spread row %zu (the AS Val's + 1), 600 m/s, \"f2000\" %d",
                  places, back, hands, bullpup, way, offSeat, onHome, sights, measured, kLongWave, waves, handle, reload, kSpreadRow, rows);
    Check(places && back && hands && bullpup && way && sights && measured && waves && handle && reload && rows, "T2", what);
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
    // Each entry's rest on the frame against the rows'; the rounds' on the frame too.
    float rows[6][12];
    Rests(rows);
    float restOff = 0.0f, restTurn = 0.0f;
    const char* worst = "none";
    float rest[5][12];
    for (int e = 0; e < g.bodyEntries; ++e) {
        RestOn(frames, body, still, g, e, rest[e]);
        const float off = PlaceApart(rest[e], rows[e]), turn = TurnBetween(rest[e], rows[e]);
        if (off * 100.0f + turn / kDegree > restOff * 100.0f + restTurn / kDegree)
            worst = g.entryNames[e];
        restOff = std::max(restOff, off), restTurn = std::max(restTurn, turn);
    }
    std::vector<float> rv[12];
    for (size_t k : still) {
        const Frame& f = frames[body[k]];
        const Record* r = Find(f, g.rounds, g.roundsStart, 1);
        if (!r)
            continue;
        float on[12];
        Relative(Entry(*Find(f, g.body, g.bodyStart, g.bodyEntries), g.frame), Entry(*r, 0), on);
        for (int i = 0; i < 12; ++i)
            rv[i].push_back(on[i]);
    }
    float rounds[12];
    for (int i = 0; i < 12; ++i)
        rounds[i] = Median(rv[i]);
    const bool roundsSeen = !rv[0].empty();
    const float roundsOff = roundsSeen ? PlaceApart(rounds, rows[kDepthRounds]) : 1.0f, roundsTurn = roundsSeen ? TurnBetween(rounds, rows[kDepthRounds]) : 1.0f;
    if (roundsOff * 100.0f + roundsTurn / kDegree > restOff * 100.0f + restTurn / kDegree)
        worst = "the rounds";
    restOff = std::max(restOff, roundsOff), restTurn = std::max(restTurn, roundsTurn);
    // Every entry still but in its windows.
    const int fireFrom = shots.empty() ? 0 : frames[body[shots.front()]].ms - 50, fireTo = shots.empty() ? 0 : frames[body[shots.back()]].ms + 150;
    std::vector<bool> matched(g.windows.size(), false);
    int stray = 0;
    std::string seen;
    float handleSide = 0.0f, handleTurn = 0.0f;
    int handleFurthestMs = 0, magFurthestMs = 0;
    for (int e = 0; e < g.bodyEntries; ++e) {
        if (e == g.frame || std::find(g.physics.begin(), g.physics.end(), e) != g.physics.end())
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
                    if (e == kHandleBone)
                        handleFurthestMs = s.furthestMs;
                    if (e == kMagBone && rec == 0)
                        magFurthestMs = s.furthestMs;
                }
            }
            stray += !found;
            // The handle drawn straight back: its side and height and its turn over its stretch.
            if (e == kHandleBone)
                for (size_t k : body) {
                    const Frame& f = frames[k];
                    if (f.ms < s.fromMs || f.ms > s.toMs)
                        continue;
                    float on[12];
                    OnFrame(*Find(f, g.body, g.bodyStart, g.bodyEntries), g.frame, e, on);
                    handleSide = std::max({handleSide, std::fabs(on[3] - rest[e][3]), std::fabs(on[7] - rest[e][7])});
                    handleTurn = std::max(handleTurn, TurnBetween(on, rest[e]));
                }
        }
    }
    int missing = 0;
    for (size_t w = 0; w < g.windows.size(); ++w)
        missing += g.windows[w].recording == rec && !matched[w];
    const bool moments = rec == 0 ? std::abs(magFurthestMs - static_cast<int>(kOutFar * 1000 + 0.5)) <= 16
                                  : std::abs(handleFurthestMs - static_cast<int>(kPullTo * 1000 + 0.5)) <= 16 && handleSide <= 0.0002f &&
                                        handleTurn <= 0.1f * kDegree;
    char what[1200];
    std::snprintf(what, sizeof(what), "%s: every entry's rest on the frame the rows' (and the rounds') to %.3f mm and %.4f degrees (0.1, 0.01 wanted; the furthest: "
                                      "%s); the moves off it: %s; none outside its windows (%d), none of its windows missing (%d); %s",
                  g.recordings[rec], restOff * 1000.0f, restTurn / kDegree, worst, seen.empty() ? "none" : seen.c_str(), stray, missing,
                  rec == 0 ? "the magazine furthest at the rows' kOutFar" : "the handle furthest at kPullTo, drawn straight back");
    Check(restOff <= 0.0001f && restTurn <= 0.01f * kDegree && stray == 0 && missing == 0 && moments, "R2", what);
}

void R3(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& shots, const GunSpec& g, int rec) {
    const Kick k = KickOf(frames, body, shots, g);
    const float back = k.back * 100.0f, rise = k.rise / kDegree, held = k.held * 100.0f;
    char what[600];
    bool ok = k.ok;
    if (rec == 0) {
        ok = ok && Near(back, kKickBackCm, 0.05f) && std::abs(k.backMs - kKickBackMs) <= 16 && Near(rise, kKickRiseDeg, 0.05f) &&
             std::abs(k.riseMs - kKickRiseMs) <= 16 && std::abs(k.secondMs - k.firstMs - 62) <= 1;
        std::snprintf(what, sizeof(what), "%s: the first round (at %d ms, the second's count %d ms on) %.3f cm back at %d ms, %.3f degrees up at %d ms: the rows' "
                                          "(kick.tsv's) %.2f at %d, %.2f at %d to 0.05 and 16 ms",
                      g.recordings[rec], k.firstMs, k.secondMs - k.firstMs, back, k.backMs, rise, k.riseMs, kKickBackCm, kKickBackMs, kKickRiseDeg, kKickRiseMs);
    } else {
        const recoilguns::Row* row = RecoilRow();
        ok = ok && Near(held, kHeldBackCm, 0.05f) && Near(back, kKickBackCm, 0.1f) && std::abs(k.backMs - kKickBackMs) <= 16 && Near(rise, kKickRiseDeg, 0.1f) &&
             std::abs(k.riseMs - kKickRiseMs) <= 16 && row && k.rounds == row->magazine;
        std::snprintf(what, sizeof(what), "%s: fired dry, %d rounds (%d its magazine); held fire %.3f cm back on average over %d frames (the rows' %.2f to 0.05); its "
                                          "first round %.3f cm at %d ms, %.3f degrees at %d ms (the rows' to 0.1 and 16 ms)",
                      g.recordings[rec], k.rounds, row ? row->magazine : -1, held, k.heldFrames, kHeldBackCm, back, k.backMs, rise, k.riseMs);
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
    // The chamber rule: a reload with rounds left is full (the magazine and the one chambered: recoilguns.h's 31); the empty one gives no chambered round.
    if (row && ok)
        ok = rec == 0 ? rises[0].to == row->magazine && rises[0].from > 0
                      : rises[0].from == 0 && rises[0].to == row->magazine - 1 && rises[1].to == row->magazine;
    char what[400];
    std::snprintf(what, sizeof(what), "%s: the count's rises %s (wanted %s); recoilguns.h's magazine %d", g.recordings[rec], seen.empty() ? "none" : seen.c_str(),
                  rec == 0 ? "to 31 at 6.234 s, full" : "to 30 at 6.313 s, none chambered, then to 31 at 9.735", row ? row->magazine : -1);
    Check(ok, "R4", what);
}

// The depth pass's entries the body's and the rounds' every frame (its frame entry the body's: depthFrame -1).
void M1Recording(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g, int rec) {
    long depthFrames = 0, roundsFrames = 0;
    float worst = 0.0f;
    for (size_t k : body) {
        const Frame& f = frames[k];
        const Record* b = Find(f, g.body, g.bodyStart, g.bodyEntries);
        const Record* d = Find(f, g.depth, g.depth, g.depthEntries);
        const Record* r = Find(f, g.rounds, g.roundsStart, 1);
        if (!d)
            continue;
        ++depthFrames;
        for (int e = 0; e < g.bodyEntries; ++e)
            for (int i = 0; i < 12; ++i)
                worst = std::max(worst, std::fabs(Entry(*d, e)[i] - Entry(*b, e)[i]));
        if (r) {
            ++roundsFrames;
            for (int i = 0; i < 12; ++i)
                worst = std::max(worst, std::fabs(Entry(*d, g.depthRounds)[i] - Entry(*r, 0)[i]));
        }
    }
    char what[300];
    std::snprintf(what, sizeof(what), "%s: %zu frames with the body; the depth pass in %ld, its five entries the body's and its 6th the rounds' (%ld frames with them) "
                                      "to %.1e",
                  g.recordings[rec], body.size(), depthFrames, roundsFrames, worst);
    Check(body.size() > 500 && depthFrames == static_cast<long>(body.size()) && roundsFrames == depthFrames && worst <= 1e-5f, "M1", what);
}

void Recordings(const std::string& dir, const GunSpec& g) {
    for (int rec = 0; rec < 2; ++rec) {
        const std::string path = dir + "\\survey\\" + g.recordings[rec] + ".bin";
        std::vector<Frame> frames;
        if (!Load(path, frames)) {
            const std::string why = "no " + path + " (" + kMakeRecordings + ")";
            for (const char* row : {"R1", "R2", "R3", "R4", "M1"})
                Skip(row, why);
            continue;
        }
        const std::vector<size_t> body = WithBody(frames, g);
        const std::vector<size_t> shots = Shots(frames, body, g);
        const std::vector<size_t> still = Still(frames, body, shots);
        R1(frames, body, still, g, rec);
        R2(frames, body, still, shots, g, rec);
        R3(frames, body, shots, g, rec);
        R4(frames, body, g, rec);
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

const char* kMakeMesh = "build\\gamesounds.exe --mesh weapons/f2000/f2000_1p_mesh --out build\\gamemesh\\f2000_1p_mesh";
const char* kMakeSight = "build\\gamesounds.exe --mesh weapons/f2000/f2000_sight_1p_mesh --out build\\gamemesh\\f2000_sight_1p_mesh";

void M1(const std::string& dir) {
    const std::string files = dir + "\\gamemesh\\f2000_1p_mesh\\", sight = dir + "\\gamemesh\\f2000_sight_1p_mesh\\";
    const std::string bodyDump = ReadFile(files + "mesh_18720_0_dump.txt"), depthDump = ReadFile(files + "mesh_19032_19032_dump.txt"),
                      roundsDump = ReadFile(files + "mesh_312_18720_dump.txt");
    if (bodyDump.empty() || depthDump.empty() || roundsDump.empty()) {
        Skip("M1", "no F2000 dumps in " + files + " (" + kMakeMesh + ")");
        return;
    }
    const std::vector<int> body = Skeleton(bodyDump), depth = Skeleton(depthDump), rounds = Skeleton(roundsDump);
    const bool lines = body == std::vector<int>{3, 4, 7, 10, 1} && depth.size() == 6 && std::equal(body.begin(), body.end(), depth.begin()) &&
                       rounds.size() == 1 && depth[kDepthRounds] == rounds[0] && depth[kFrameBone] == body[kFrameBone];
    const bool sizes = SizeOf(bodyDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(bodyDump, "vb 0") == static_cast<long>(kVertexBytes) &&
                       SizeOf(depthDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(roundsDump, "vb 0") == static_cast<long>(kVertexBytes);
    const Mesh m = LoadMesh(files + "mesh_18720_0_", kBody, kBodyStart);
    int per[8] = {};
    for (int b : m.bone)
        if (b >= 0 && b < 8)
            ++per[b];
    const int most = static_cast<int>(std::max_element(per, per + 5) - per);
    const std::string sightBody = ReadFile(sight + "mesh_2004_0_dump.txt"), sightDot = ReadFile(sight + "mesh_90_2004_dump.txt"),
                      sightDepth = ReadFile(sight + "mesh_2094_2094_dump.txt");
    const bool sightOk = !sightBody.empty() && !sightDot.empty() && !sightDepth.empty() &&
                         SizeOf(sightBody, "ib") == 2L * (kSightCount + kSightDotCount + kSightDepth);
    char what[700];
    std::snprintf(what, sizeof(what), "the skeleton lines (the body %d %d %d %d %d: Wep_Trigger, Wep_Slide, Wep_Mag, Wep_Physic2, Wep_Root; the depth pass the body's "
                                      "and the rounds' %d) %d; the buffers %u and %u bytes %d; the body's vertices by entry %d %d %d %d %d, the most the frame's (%d) %d; "
                                      "its sight's three draws (%u/%u, %u/%u, %u/%u) %d",
                  body.size() > 4 ? body[0] : -1, body.size() > 4 ? body[1] : -1, body.size() > 4 ? body[2] : -1, body.size() > 4 ? body[3] : -1,
                  body.size() > 4 ? body[4] : -1, rounds.empty() ? -1 : rounds[0], lines, kIndexBytes, kVertexBytes, sizes, per[0], per[1], per[2], per[3],
                  per[4], kFrameBone, m.ok && most == kFrameBone, kSightCount, kSightStart, kSightDotCount, kSightDotStart, kSightDepth, kSightDepth, sightOk);
    if (sightBody.empty())
        Skip("M1", std::string("no F2000 sight dumps in ") + sight + " (" + kMakeSight + ")");
    Check(lines && sizes && m.ok && most == kFrameBone && (sightOk || sightBody.empty()), "M1", what);
}

void M2(const std::string& dir) {
    const std::string stem = dir + "\\gamemesh\\f2000_1p_mesh\\mesh_18720_0_";
    float rests[6][12];
    Rests(rests);
    const float* restOf[5] = {rests[0], rests[1], rests[2], rests[3], rests[4]};
    const Mesh own = LoadMesh(stem, kBody, kBodyStart), m = LoadMesh(stem, kBody, kBodyStart, restOf, 5);
    if (!own.ok || !m.ok) {
        Skip("M2", "no F2000 body dump " + stem + "* (" + kMakeMesh + ")");
        return;
    }
    // The magazine in its own vertices' space (HeldMagBones' box), and seated.
    const Box box = BoxOf(own, [](const float*, int b) { return b == kMagBone; });
    float boxOff = 0.0f;
    for (int i = 0; i < 3; ++i)
        boxOff = std::max({boxOff, std::fabs(box.lo[i] - kBoxMin[i]), std::fabs(box.hi[i] - kBoxMax[i])});
    const Box seated = BoxOf(m, [](const float*, int b) { return b == kMagBone; });
    const Box tops = BoxOf(m, [&](const float* q, int b) { return b == kMagBone && q[1] > seated.hi[1] - 0.002f; });
    const bool top = Near(kTop[1], seated.hi[1], 0.001f) && kTop[2] >= tops.lo[2] - 0.002f && kTop[2] <= tops.hi[2] + 0.002f && seated.Holds(kGrab) &&
                     seated.Holds(kMiddle);
    // The muzzle: the frame's furthest forward, and the middle of the flash hider there (its last centimetre, near the bore: its front face alone is a
    // lower lip, y 0.027 to 0.033; its ring whole, y 0.027 to 0.051, from 6 mm behind it).
    const Box frame = BoxOf(m, [](const float*, int b) { return b == kFrameBone; });
    const Box ring = BoxOf(m, [&](const float* q, int b) { return b == kFrameBone && q[2] > frame.hi[2] - 0.010f && std::fabs(q[0]) < 0.03f; });
    const float ringY = (ring.lo[1] + ring.hi[1]) * 0.5f, ringX = (ring.lo[0] + ring.hi[0]) * 0.5f;
    const bool muzzle = Near(frame.hi[2], kMuzzle[2], 0.001f) && Near(ringY, kMuzzle[1], 0.001f) && Near(ringX, kMuzzle[0], 0.001f);
    // The port: inside the frame's outline at its place (the frame's vertices within 1 cm of its height and length), on the gun's right.
    const Box outline = BoxOf(m, [](const float* q, int b) {
        return b == kFrameBone && std::fabs(q[2] - kPort[2]) < 0.01f && std::fabs(q[1] - kPort[1]) < 0.01f;
    });
    const bool port = outline.n > 0 && kPort[0] > outline.lo[0] && kPort[0] < outline.hi[0] && kPort[0] < 0.0f;
    // The knob: the handle's paddle out of the gun's left (its vertices past 2 cm left), sidehandles.h's F2000 row's box.
    const Box knob = BoxOf(m, [](const float* q, int b) { return b == kHandleBone && q[0] > 0.02f; });
    const sidehandles::Handle& h = sidehandles::kHandles[1];
    float knobOff = 0.0f;
    for (int i = 0; i < 3; ++i)
        knobOff = std::max({knobOff, std::fabs(knob.lo[i] - h.knobMin[i]), std::fabs(knob.hi[i] - h.knobMax[i])});
    const bool knobOk = std::strcmp(h.gun, "F2000") == 0 && knob.Holds(kKnob) && knobOff <= 0.0006f && h.left && !h.right;
    char what[1000];
    std::snprintf(what, sizeof(what), "the magazine's own box the rows' to %.2f mm (1 wanted); seated, its top y %.4f (the rows' %.4f) over z %.4f..%.4f (%.4f), its "
                                      "grab and middle on it %d; the frame's furthest z %.4f, the ring's middle (%.4f %.4f): the muzzle (%.3f %.3f %.3f) %d; the port "
                                      "(%.3f %.3f %.3f) inside the frame's x %.4f..%.4f there, on the right %d; the knob (%.4f %.4f %.4f) in the paddle (%.4f %.4f %.4f) "
                                      "to (%.4f %.4f %.4f), sidehandles' box to %.2f mm %d",
                  boxOff * 1000.0f, seated.hi[1], kTop[1], tops.lo[2], tops.hi[2], kTop[2], top, frame.hi[2], ringX, ringY, kMuzzle[0], kMuzzle[1], kMuzzle[2],
                  muzzle, kPort[0], kPort[1], kPort[2], outline.lo[0], outline.hi[0], port, kKnob[0], kKnob[1], kKnob[2], knob.lo[0], knob.lo[1], knob.lo[2],
                  knob.hi[0], knob.hi[1], knob.hi[2], knobOff * 1000.0f, knobOk);
    Check(box.n > 100 && boxOff <= 0.001f && top && muzzle && port && knobOk, "M2", what);
}

void M3(const std::string& dir) {
    const std::string sight = dir + "\\gamemesh\\f2000_sight_1p_mesh\\";
    const Mesh dot = LoadMesh(sight + "mesh_90_2004_", kSightDotCount, kSightDotStart);
    if (!dot.ok) {
        Skip("M3", std::string("no F2000 sight dumps in ") + sight + " (" + kMakeSight + ")");
    } else {
        // Its reticle's draw (90/2004) is both marks: the rear ring (a ring 1.3 to 1.4 cm across, its 26 vertices at z 0.2871) and the front dot (7 at z
        // 0.592). Their middles: the line through them.
        const Box all = BoxOf(dot, [](const float*, int) { return true; });
        const float split = (all.lo[2] + all.hi[2]) * 0.5f;
        const Box rear = BoxOf(dot, [&](const float* q, int) { return q[2] < split; }), front = BoxOf(dot, [&](const float* q, int) { return q[2] >= split; });
        float r[3], d[3];
        for (int i = 0; i < 3; ++i)
            r[i] = (rear.lo[i] + rear.hi[i]) * 0.5f, d[i] = (front.lo[i] + front.hi[i]) * 0.5f;
        const float fall = (r[1] - d[1]) / (d[2] - r[2]);  // down toward the muzzle, a metre along
        const float side = (r[0] - d[0]) / (d[2] - r[2]);
        const float up = -std::atan(fall) / kDegree, right = -std::atan(side) / kDegree, atMuzzle = d[1] - fall * (kSights[2] - d[2]),
                    xAtMuzzle = d[0] - side * (kSights[2] - d[2]);
        char what[600];
        std::snprintf(what, sizeof(what), "its own sight's line: the rear ring's middle (%.4f %.4f %.4f, %d vertices), the front dot's (%.4f %.4f %.4f, %d): %.3f degrees "
                                          "up, %.3f right, at the muzzle's distance (z %.3f) x %.4f, y %.4f; the rows' up %.1f, right %.1f, (%.4f %.4f), the ring at z "
                                          "%.4f and the dot at %.4f (1.5 mm, 0.1 degrees; the marks' places 1 and 3 mm)",
                      r[0], r[1], r[2], rear.n, d[0], d[1], d[2], front.n, up, right, kSights[2], xAtMuzzle, atMuzzle, kUp, kRight, kSights[0], kSights[1],
                      kRearRingZ, kFrontDotZ);
        if (rear.n > 8 && front.n > 0 && Near(atMuzzle, kSights[1], 0.0015f) && Near(xAtMuzzle, kSights[0], 0.0015f) && Near(up, kUp, 0.1f) &&
            Near(right, kRight, 0.1f) && Near(r[2], kRearRingZ, 0.001f) && Near(d[2], kFrontDotZ, 0.003f))
            Check(true, "M3", what);
        else
            Unproven("M3", what);
    }
    // The game's zoomed eye on that line: the runbook's Z1 (its zoomed scan at the next launch, the sight drawn with Weapons/Common/NoOptics).
    if (kEyeMeasured)
        Check(false, "M3", "kEyeMeasured is true: set it, with its kHeldEyes row, only once Z1's zoomed eye lies on the sight's line, and hold it to that scan here");
    else
        Unproven("M3", "the game's zoomed eye on its sight's line: kEyeMeasured false, no kHeldEyes row, recoil gives it no eye; Z1 (drawscan while zoomed, "
                       "\"FOV: source 40.0\", first person 30.0, the view's projection 3.732) proves it");
}

// ---------------------------------------------------------------- B: by hand (handmag.cpp, as hands.cpp feeds it)

constexpr float kDt = 1.0f / 72.0f;
constexpr float kPullDead = 0.006f;  // handmag.cpp's: the pull that does nothing yet
constexpr float kHandInGlove[2][3] = {{0.5363f, 1.0976f, 0.2092f}, {-0.5363f, 1.0976f, 0.2092f}};  // handmag.cpp's
// The gun's frame in the view's space: anywhere, turned a little.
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
    const auto& rows = magposes::kF2000WayOff;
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
// The glove of that side as a fist on the knob (the back of the hand up), its hand's middle at this place on the gun: the left's palm facing the gun's
// left side from above it, the right's reaching over the top to the gun's left (scarhtest's: the take needs only the hand's middle and the palm's way).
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
    const float wanted = magposes::kF2000WayFree + kPullDead;
    // Straight down, 3 mm a frame: it comes free too (the way mostly down: the hand within the module's reach of it).
    Reset(side);
    f = Base(side);
    GloveMoved(side, 0.0f, 0.0f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool grabbedDown = handmag::Update(f).grabbed;
    float downAt = -1.0f;
    for (int i = 1; i <= 70 && downAt < 0.0f; ++i) {
        GloveMoved(side, 0.0f, -0.003f * i, 0.0f, f.glove);
        if (handmag::Update(f).pulledOut)
            downAt = 0.003f * i;
    }
    char what[400];
    std::snprintf(what, sizeof(what), "the %s hand on the seated magazine: taken %d, drawn along its way %d frames (its top at most %.1f mm off the way's path), free "
                                      "at %.0f mm along (its way's free %.0f and the dead pull %.0f: %.0f); drawn straight down: taken %d, free at %.0f mm",
                  kSide[side], grabbed, drawn, offWay * 1000.0f, freeAt * 1000.0f, magposes::kF2000WayFree * 1000.0f, kPullDead * 1000.0f, wanted * 1000.0f,
                  grabbedDown, downAt * 1000.0f);
    Check(grabbed && drawn > 20 && offWay <= 0.005f && freeAt >= wanted - 0.004f && freeAt <= wanted + 0.012f && grabbedDown && downAt >= magposes::kF2000WayFree &&
              downAt <= magposes::kF2000WayFree + 0.03f,
          "B1", what);
}

void B2(int side) {
    Reset(side);
    handmag::Frame f = Base(side);
    GloveMoved(side, 0.0f, 0.0f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool grabbed = handmag::Update(f).grabbed;
    float way[12];
    WayOff(0.03f, way);
    for (int i = 0; i < 4; ++i) {
        GloveWithMag(side, way, f.glove);
        handmag::Update(f);
    }
    const bool holding = handmag::BusySide() == side;
    // X: the button drops it from under the hand (input.cpp: skin::EjectMagazine; the well empty from this frame).
    f.wellEmpty = true;
    const handmag::Result r = handmag::Update(f);
    const bool let = !r.pulledOut && !r.holding && !handmag::Holding();
    char what[300];
    std::snprintf(what, sizeof(what), "the %s hand drawing the seated magazine (taken %d, on it %d), X's button drops it from under the hand: let go of, nothing "
                                      "pulled out %d; its button %d",
                  kSide[side], grabbed, holding, let, kMag.button);
    Check(grabbed && holding && let && kMag.button, "B2", what);
}

void B3(int side) {
    Reset(side);
    handmag::Frame f = Base(side);
    f.wellEmpty = true;
    GloveMoved(side, 0.0f, -0.25f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    f.shoulder = true;
    handmag::Result r = handmag::Update(f);
    const bool took = r.took;
    f.shoulder = false;
    bool seated = false, caught = false;
    for (int i = 0; i < 120 && !seated; ++i) {
        const float down = std::max(0.25f - 0.01f * i, 0.0f);
        GloveMoved(side, 0.0f, -down, 0.0f, f.glove);
        r = handmag::Update(f);
        caught = caught || r.caught;
        seated = r.seated;
    }
    char what[300];
    std::snprintf(what, sizeof(what), "a fresh one (%s hand) from the belly, brought up under the empty well: taken %d, caught %d, seated along its way in %d", kSide[side],
                  took, caught, seated);
    Check(took && caught && seated, "B3", what);
}

void B4(int side) {
    bool flicked = false, touchedAny = false;
    for (const float speed : {2.0f, 4.0f}) {
        Reset(side);
        handmag::Frame f = Base(side);
        handmag::Update(f);
        // A fresh one's front corner swept forward into the seated one's back, from 12 cm behind it, 6 cm under the well's mouth.
        float z = -0.12f - (kMag.hook[2] - kMag.paddle[2]);
        const float y = kMag.mouth - 0.06f - (kMag.hook[1] - kMag.top[1]);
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
    std::snprintf(what, sizeof(what), "a fresh one (%s hand) swept into the seated one at 2 and at 4 m/s: never knocked out %d (noKnock %d)", kSide[side], !flicked,
                  kMag.noKnock);
    Check(!flicked && kMag.noKnock, "B4", what);
}

struct Rack {
    bool taken = false, let = false, charged = false, home = false;
    float back = 0.0f;
};
Rack DrawHandle(int side, int frames) {
    Reset(side);
    handmag::Frame f = Base(side);
    const float at[3] = {kKnob[0] + 0.03f, kKnob[1], kKnob[2]};  // the hand's middle just out from the paddle, on the gun's left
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
    const Rack all = DrawHandle(side, 40), six = DrawHandle(side, 15), eight = DrawHandle(side, 21);
    char what[400];
    std::snprintf(what, sizeof(what), "the %s hand's trigger at the knob on the gun's left: taken %d, drawn %.1f mm (its travel %.1f), let go: a round chambered %d, "
                                      "the handle home %d; drawn %.0f mm: none %d; drawn %.0f mm (past half): one %d",
                  kSide[side], all.taken, all.back * 1000.0f, kHandleTravel * 1000.0f, all.let && all.charged, all.home, six.back * 1000.0f,
                  six.let && !six.charged, eight.back * 1000.0f, eight.let && eight.charged);
    Check(all.taken && Near(all.back, kHandleTravel, 0.002f) && all.let && all.charged && all.home && six.taken && six.let && !six.charged &&
              eight.taken && eight.let && eight.charged && six.back < kHandleTravel * 0.5f && eight.back > kHandleTravel * 0.5f,
          "B5", what);
}

void B6() {
    float left[12], right[12];
    GloveMoved(0, 0.0f, 0.0f, 0.0f, left);
    GloveMoved(1, 0.0f, 0.0f, 0.0f, right);
    float lp[3], rp[3], lg[3], rg[3];
    Apply(left, kHandInGlove[0], lp);
    Apply(right, kHandInGlove[1], rp);
    ToGun(lp, lg);
    ToGun(rp, rg);
    const float middle = handmag::PartMiddle(kMag);
    char what[300];
    std::snprintf(what, sizeof(what), "the hands' middles on the seated magazine: left (%.4f %.4f %.4f), right (%.4f %.4f %.4f): mirrored about its middle x %.4f",
                  lg[0], lg[1], lg[2], rg[0], rg[1], rg[2], middle);
    Check(Near(lg[0] - middle, middle - rg[0], 0.002f) && Near(lg[1], rg[1], 0.002f) && Near(lg[2], rg[2], 0.002f), "B6", what);
}

// ---------------------------------------------------------------- U1: the fitted hand on the handle from below, against the gun

// The review of 2026-12-09: the first fit from below (magfit under, no bound on the palm) was a fist hovering by the gun, its palm 34.9 mm off and the
// index's tip 12.5 mm from the knob, which no check saw (T1 holds its turns, B6 the two hands' mirror). Refitted with the palm kept within 7 mm
// (magfit under ... palm 7, at the glove's own width with its fingers whole, as lane-asval-1209's review refitted the AS Val's), and measured here as
// asvaltest A10 measures that one (tools/streetunder.h): the gloves' dump posed by the table, against the gun's mesh at its rows' rests.
void U1(const std::string& dir) {
    const streetunder::Fit fit = streetunder::Measure(dir, static_cast<int>(kBody), static_cast<int>(kBodyStart), kFrameBone, kHandleBone, kKnob,
                                                      magposes::kF2000LeverUnderHold, magposes::kF2000LeverUnderFingers);
    if (!fit.read) {
        Skip("U1", fit.missing + "; the body's dump: " + kMakeMesh + ", copied into the build folder, then f2000test --rest there");
        return;
    }
    const std::string what = "the hand on the handle from below (magfit under ... palm 7), against the gun at its rests and its knob (2 mm cells): " +
                             streetunder::Said(fit);
    Check(streetunder::OnTheGun(fit), "U1", what.c_str());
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
size_t Times(const std::string& text, const char* what) {
    size_t n = 0;
    for (size_t at = text.find(what); at != std::string::npos; at = text.find(what, at + 1))
        ++n;
    return n;
}

void S1(const std::string& src) {
    const std::string skin = ReadText(src + "\\skin.cpp");
    if (skin.empty()) {
        Skip("S1", "no " + src + "\\skin.cpp");
        return;
    }
    const bool row = Has(skin, "#include \"f2000rows.h\"") &&
                     Has(skin, "{f2000rows::kBody, f2000rows::kFrameBone, f2000rows::kUp, {f2000rows::kSights[0], f2000rows::kSights[1], f2000rows::kSights[2]},") &&
                     Has(skin, "{f2000rows::kMuzzle[0], f2000rows::kMuzzle[1], f2000rows::kMuzzle[2]}, {f2000rows::kPort[0], f2000rows::kPort[1], f2000rows::kPort[2]},") &&
                     Has(skin, "{f2000rows::kRightPalm[0], f2000rows::kRightPalm[1], f2000rows::kRightPalm[2]},") &&
                     Has(skin, "{f2000rows::kLeftPalm[0], f2000rows::kLeftPalm[1], f2000rows::kLeftPalm[2]}, &kF2000Bones, f2000rows::kDepth, f2000rows::kSpreadRow,") &&
                     Has(skin, "f2000rows::kShape, f2000rows::kBodyStart, -1, 0, f2000rows::kRight, !f2000rows::kPalmsMeasured, !f2000rows::kEyeMeasured, kOptInF2000,") &&
                     Has(skin, "     !f2000rows::kReloadMeasured},");
    const bool bones = Has(skin, "constexpr HeldMagBones kF2000Bones{.gun = &f2000rows::kMag, .colour = f2000rows::kMagBone, .spareColour = -1,") &&
                       Has(skin, ".rounds = 0, .depth = {f2000rows::kMagBone, f2000rows::kDepthRounds},") &&
                       Has(skin, ".spareDepth = -1, .lever = f2000rows::kHandleBone,") &&
                       Has(skin, ".boxMin = {f2000rows::kBoxMin[0], f2000rows::kBoxMin[1], f2000rows::kBoxMin[2]},");
    // The word's nine sites.
    const bool sites[9] = {
        // Its default in one place (the review of 2026-12-09, as asvaltest A7 holds the AS Val's): f2000rows::kOnByDefault where g_f2000 starts, where it goes
        // back with no weapon.txt and what a read with no line takes, none of them a bare true, false, 1 or 0.
        Has(skin, "std::atomic<bool> g_f2000{f2000rows::kOnByDefault};") && !Has(skin, "g_f2000{true}") && !Has(skin, "g_f2000{false}"),
        Has(skin, "g_f2000.store(f2000rows::kOnByDefault, std::memory_order_relaxed);") && !Has(skin, "g_f2000.store(true") && !Has(skin, "g_f2000.store(false"),
        Has(skin, "    int f2000 = f2000rows::kOnByDefault ? 1 : 0;") && !Has(skin, "int f2000 = 1;") && !Has(skin, "int f2000 = 0;"),
        Has(skin, "if (const char* fw = weaponwords::WordAt(line, \"f2000\")) {"),
        Has(skin, "if (g_f2000.exchange(f2000 != 0) != (f2000 != 0)) {") &&
            Has(skin, "(f2000 != 0) == f2000rows::kOnByDefault ? (f2000 ? \", the default\" : \", or no line: the default\") : \"\";") &&
            Has(skin, "Log(\"Held gun: the F2000 held and worked by the mod (weapon.txt f2000 1%s: its hold,") &&
            Has(skin, "Log(\"Held gun: the F2000 the game's own, as before it (its hold and its reload: weapon.txt f2000 0%s)\", byDefault);") &&
            !Has(skin, "weapon.txt f2000 1, the default"),
        Has(skin, "constexpr int kOptInF2000 = kOptInAsVal + 1, kOptInG36c = kOptInF2000 + 1, kOptInSg553 = kOptInG36c + 1, kOptInMp7 = kOptInSg553 + 1,"),
        Has(skin, "case kOptInF2000:\n        return g_f2000.load(std::memory_order_relaxed);"),
        Has(skin, "!f2000rows::kEyeMeasured, kOptInF2000,"),
        Has(skin, "{kOptInF2000, f2000rows::kBody, f2000rows::kEyeMeasured, f2000rows::kReloadMeasured},"),
    };
    int site = 0;
    for (bool s : sites)
        site += s;
    const bool street = Has(skin, "constexpr bool StreetRow(int optIn) { return optIn >= kOptInF2000 && optIn <= kOptInP90; }") &&
                        Has(skin, "static_assert(StreetRowsOneEach(),") &&
                        // (OptInRowsOneEach's condition as merged into int-1209 on 2026-12-09: the Javelin's exemption, its eye never used, and the
                        // street rows', side by side.)
                        Has(skin, "if (k.optIn && k.optIn != kOptInJavelin && !StreetRow(k.optIn) && k.palmsLearned != k.eyeUnmeasured)") &&
                        Has(skin, "return pump == 1 && scarh == 1 && javelin == 1 && m320 == 1 && m98b == 1;");
    const bool parts = Has(skin, "{f2000rows::kBody, f2000rows::kSightCount, f2000rows::kSightStart},") &&
                       Has(skin, "{f2000rows::kBody, f2000rows::kSightDotCount, f2000rows::kSightDotStart},") &&
                       Has(skin, "{f2000rows::kBody, f2000rows::kSightDepth, f2000rows::kSightDepth},");
    const bool spread = Has(skin, "f2000rows::kSpeed},  // the F2000 (f2000rows::kSpreadRow)") && Has(skin, "\"f2000rows.h's spread row is the F2000's\"") &&
                        Has(skin, "static_assert(asvalrows::kSpreadRow + 1 == f2000rows::kSpreadRow && ");  // (the chain goes on: the SG 553's and the MP7's rows after it since 2026-12-09)
    const std::string speeds = Function(skin, "bool IsBulletSpeed(float v) {");
    const bool listed = Has(speeds, "if (v == 430.0f || v == 390.0f)") && !Has(speeds, "420.0f") && Has(speeds, "v == asvalrows::kSpeed;");
    const bool writes = Times(skin, "const shotplace::Take take = shotplace::TakeOf(shaped, startNone, shaped && IsBulletSpeed(there[10]),") == 2 &&
                        Has(skin, "shaped ? bulletspeed::Game(there[10]) : 0.0f, false, false);") &&
                        Has(skin, "shaped ? bulletspeed::Game(there[10]) : 0.0f, kind.optIn == kOptInP90,") &&
                        Has(skin, "kind.optIn == kOptInScarh);") && Has(skin, "Log(\"Held gun: its bullets' start at %p isn't there any more: not written\"") &&
                        Has(skin, "Log(\"Rifle: its bullets' start at %p isn't there any more: not written\"");
    const bool knob = Has(skin, "\"the F2000's lever knob is on its side handle row's knob (sidehandles.h), its handle's rest that row's\"");
    const bool well = Has(skin, ": std::strcmp(shape, \"f2000\") == 0  ? -f2000rows::kMag.mouth");
    const bool palms = Has(skin, "constexpr float kRightPalm[3] = {-0.505f, 1.129f, 0.150f};") && Has(skin, "constexpr float kLeftPalm[3] = {0.537f, 1.098f, 0.207f};");
    char what[700];
    std::snprintf(what, sizeof(what), "skin.cpp: its kHeldKinds row of its header's constants %d, its HeldMagBones %d, the word's nine sites (its default "
                                      "f2000rows::kOnByDefault, %s, in the flag, its reset and a read with no line, never a bare value; its change line's \"the "
                                      "default\" by it) %d of 9, StreetRow, StreetRowsOneEach and OptInRowsOneEach's exemption (its return line as it was) %d, "
                                      "kHeldParts' three sight rows %d, its scatter row and both asserts %d, IsBulletSpeed's 430 and 390 and never 420 %d, the bullets' "
                                      "start's two writes by shotplace.h's rule %d, the knob's assert %d, the well by its shape %d, the palm points R1 reads with %d",
                  row, bones, f2000rows::kOnByDefault ? "on" : "off", site, street, parts, spread, listed, writes, knob, well, palms);
    Check(row && bones && site == 9 && street && parts && spread && listed && writes && knob && well && palms, "S1", what);
}

void S2(const std::string& src) {
    const std::string tools = src + "\\..\\tools";
    const bool name = std::strcmp(gunprofile::NameOf("f2000"), "F2000") == 0 && gunprofile::RowOf("f2000") == gunprofile::RowOf("asval") + 1;
    const shaperecipes::Recipe* recipe = shaperecipes::Find("f2000");
    const bool shape = recipe && recipe->frameBone == kFrameBone && std::strcmp(recipe->leaveOut, "1,2,3") == 0 && recipe->drawCount == 1 &&
                       recipe->draws[0].count == kBody && recipe->draws[0].start == kBodyStart && recipe->draws[0].ibBytes == kIndexBytes &&
                       recipe->draws[0].vbBytes == kVertexBytes && recipe->draws[0].bones == 5 && recipe->draws[0].restCount == 1 &&
                       recipe->draws[0].rest[0].bone == kTriggerBone && recipe->draws[0].rest[0].at[0] == kTriggerRest[0] &&
                       recipe->draws[0].rest[0].at[1] == kTriggerRest[1] && recipe->draws[0].rest[0].at[2] == kTriggerRest[2];
    const gunbodies::Body* body = gunbodies::For("f2000");
    const bool fitted = body && body->spec && body->spec->capacity == 30 && body->spec->massRound == 0.0123f && body->spec->massEmpty == 3.6f &&
                        Near(body->hullMax[2], kMuzzle[2], 0.001f) && body->spec->hullPoints > 8 && gunbodies::AttachFor(kSightCount, kSightStart, 0) != nullptr;
    const bool sound = magsound::Of("f2000") == magsound::Stuff::kMetal;
    const recoilguns::Row* r = RecoilRow();
    const bool recoil = r && r->body == kBody && r->shape && std::strcmp(r->shape, "f2000") == 0 && r->kind == recoil::Kind::kRifle && r->magazine == 31 &&
                        r->speed == kSpeed && Near(r->kick.back.peak, kKickBackCm / 100.0f, 1e-6f) && Near(r->kick.heldShare, kHeldBackCm / kKickBackCm, 0.01f);
    const std::string loose = ReadText(src + "\\loose.cpp"), casings = ReadText(src + "\\casings.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv"),
                      sounds = ReadText(tools + "\\gamesounds.cpp"), holdpic = ReadText(tools + "\\holdpic.cpp"), fit = ReadText(tools + "\\gunbodyfit.cpp"),
                      speeds = ReadText(tools + "\\bulletspeedtest.cpp"), input = ReadText(src + "\\input.cpp"), sides = ReadText(src + "\\sidehandles.h");
    if (loose.empty() || casings.empty() || kick.empty() || sounds.empty() || holdpic.empty() || fit.empty() || speeds.empty() || input.empty() || sides.empty()) {
        Skip("S2", "the sources not all there (" + src + ", " + tools + ")");
        return;
    }
    char want[400];
    std::snprintf(want, sizeof(want), "{\"f2000\", {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, 0.0136f, 0.0f, 0.12f, 0.0123f, 30, 1.0f},", kBoxMin[0], kBoxMin[1],
                  kBoxMin[2], kBoxMax[0], kBoxMax[1], kBoxMax[2]);
    const bool looseRow = Has(loose, want);
    std::snprintf(want, sizeof(want), "{\"f2000\", casings::k556, {%.3ff, %.3ff, %.3ff}, {%.1ff, %.1ff, %.1ff}, {%.1ff, %.1ff, %.1ff},", kPort[0], kPort[1], kPort[2],
                  kPortTurn[0], kPortTurn[1], kPortTurn[2], kPortTurn[0], kPortTurn[1], kPortTurn[2]);
    const bool casing = Has(casings, want);
    std::snprintf(want, sizeof(want), "F2000\tweapons/f2000/f2000\trifle\t%u\tf2000\trecorded\t%.2f\t%d\t%.2f\t%d\t-\t0\tauto\t0.9\t0.25\t0.1\t1\t0\t%.2f\t-\t", kBody,
                  kKickBackCm, kKickBackMs, kKickRiseDeg, kKickRiseMs, kHeldBackCm);
    const bool kickLine = Has(kick, want);
    // gamesounds: its alias, its wave, its four cuts at f2000rows.h's times.
    bool cuts = Has(sounds, "{\"F2000\", {\"f2000\"}},") && Has(sounds, "static const char* const kF2000Long = \"f2000/f2000_reload_long_wave\";");
    const struct {
        const char* clip;
        double from, to;
    } clips[] = {{"mag_out", kMagOutFrom, kMagOutTo}, {"mag_in", kMagInFrom, kMagInTo}, {"lever", kLeverFrom, kLeverTo}, {"bolt", kBoltFrom, kBoltTo}};
    for (const auto& c : clips) {
        std::snprintf(want, sizeof(want), "{\"%s\", \"f2000\", kF2000Long, %.3f, %.3f, ", c.clip, c.from, c.to);
        cuts = cuts && Has(sounds, want);
    }
    std::snprintf(want, sizeof(want), "{\"f2000\", \"F2000_partial_gloves.bin\", %u, %u, \"mesh_18720_0_\", %d, {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, false},", kBody,
                  kBodyStart, kFrameBone, kRightPalm[0], kRightPalm[1], kRightPalm[2], kLeftPalm[0], kLeftPalm[1], kLeftPalm[2]);
    const bool hold = Has(holdpic, want);
    const bool fitRows = Has(fit, "{\"f2000\", \"F2000\", \"F2000\", 18720, 0, 4, 4, 1u << 1 | 1u << 2 | 1u << 3, 3.6f, 0.0123f, 30, 1.0f, kMetal, false, {}, {}, {}},") &&
                         Has(fit, "{2004, 0, 0, \"the F2000's sight\", \"gamemesh\\\\f2000_sight_1p_mesh\\\\mesh_2004_0_\",");
    const bool sideText = Has(sides, "\"built: f2000rows.h, weapon.txt f2000 1 (off by default till its runbook passes, f2000rows::kOnByDefault; "
                                     "lane-streetguns-1209)") && !Has(sides, "weapon.txt f2000 (on by default");
    const bool bullets = Has(speeds, "constexpr float kStreetSpeeds[] = {430, 390};") && Has(speeds, ", 333};  // (333 the AS Val's: asvalrows.h)") &&
                         Has(speeds, "// ---- b7: the bullets' start's places by the gun in hand");
    const bool x = Has(input, "if (const handmag::Gun* gun = skin::HeldMagGun(); gun && gun->button) {") && Has(input, "else if (skin::EjectMagazine()) {");
    char what[800];
    std::snprintf(what, sizeof(what), "gunprofile's name after the AS Val's %d; its shape's recipe (frame 4, 1 2 3 left out, the buffer's counts) %d; its loose body "
                                      "(30 of 12.3 g, 3.6 kg, the hull to its muzzle, its sight's points) %d; its magazine metal %d; recoilguns.h's row %d; loose.cpp's "
                                      "row %d, casings.cpp's %d, kick.tsv's line %d; gamesounds' alias, wave and four cuts %d; holdpic's row %d, gunbodyfit's %d; "
                                      "sidehandles' text %d; bulletspeedtest's 430, 390 and b7 %d; input.cpp's X for a button gun %d",
                  name, shape, fitted, sound, recoil, looseRow, casing, kickLine, cuts, hold, fitRows, sideText, bullets, x);
    Check(name && shape && fitted && sound && recoil && looseRow && casing && kickLine && cuts && hold && fitRows && sideText && bullets && x, "S2", what);
}

// ---------------------------------------------------------------- --rest

int WriteRest(const std::string& dir) {
    float rests[6][12];
    Rests(rests);
    auto put = [&](unsigned count, unsigned start, std::initializer_list<int> entries) {
        // gamesounds --mesh's palette file: 1024 floats, each entry a 3x4 (the identity past the draw's own), its last 4 floats 0.
        std::vector<float> palette(1024, 0.0f);
        const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        for (size_t b = 0; b < palette.size() / 12; ++b)
            std::memcpy(&palette[b * 12], identity, sizeof(identity));
        size_t b = 0;
        for (int e : entries)
            std::memcpy(&palette[b++ * 12], rests[e], sizeof(rests[e]));
        const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
        if (!Exists(stem + "vb0.bin")) {
            std::printf("f2000test --rest: no dump %u/%u in %s (%s, then copy it there)\n", count, start, dir.c_str(), kMakeMesh);
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("f2000test --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    const bool ok = put(kBody, kBodyStart, {kTriggerBone, kHandleBone, kMagBone, kPhysic2Bone, kFrameBone}) &&
                    put(kDepth, kDepth, {kTriggerBone, kHandleBone, kMagBone, kPhysic2Bone, kFrameBone, kDepthRounds}) &&
                    put(kRoundsCount, kRoundsStart, {kDepthRounds});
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
    std::printf("The F2000 as a held gun (offline): the recordings and dumps in %s, the sources in %s\n", dir.c_str(), src.c_str());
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
    U1(dir);
    S1(src);
    S2(src);
    return Totals("f2000test");
}
