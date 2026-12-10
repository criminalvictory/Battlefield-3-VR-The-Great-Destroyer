// The G36C (Comrades' street, the police's drop; Kaffarov's too) as a held gun, without the game: its rows (src/g36crows.h) against the game's own
// hands, reloads and kick in its recordings, its own mesh and irons, its magazine and its folding charging handle by either hand through the very module
// hands.cpp runs (src/handmag.cpp), and the places in the sources that carry it (docs/research/street-guns.md). The street guns' template
// (tools/sg553test.cpp, tools/streetrec.h), the gun one GunSpec. Each check prints PASS or FAIL, SKIP with the command that makes what it reads, or
// UNPROVEN (what only the game in play proves); then the totals. The exit code is the number failed. Reads only (but --rest).
//   T1  every fitted table of the gun (its magazine's hold and fingers, its handle's): each turn's determinant within 0.001 of 1 (bareholdtest h9a's
//       rule), the holds rigid
//   T2  the rows themselves: its magazine's block every named place, its back edges in order, its own fitted hands; the AK family's block without a
//       bolt catch (no button, a fresh one knocks it out, rocked in its 22 degrees, not straight, no way, no kick of its lever); its handle folded
//       forward of its hinge, swung 90 degrees out to the left about it; its sights its irons' dots' line at the muzzle's distance, its zoomed eye
//       behind its rear (kRearZ); what's measured (palms, the eye, kick, reload); its waves' clips in order inside the long wave, the recording's
//       moments in them (the magazine off, its hook, the handle drawn to its stop, let go); its spread row after the MP7's, 500 m/s, "g36c", its draws
//   R1  the palms: Dima's gloves (entry 4 the left palm, 7 the right hand's root, skin.cpp's palm points) on the frame entry, the median of the still
//       frames before the first shot in both recordings (build\survey\G36C_partial.bin, G36C_empty.bin): spread 0.5 mm or less, the rows' within
//       1 mm; the same read on every other entry of the body more than 5 mm off
//   R2  the frame rigid, the magazine, the handle and the carrier in their windows: every entry's rest on the frame (the still frames' medians) the
//       rows' to 0.1 mm and 0.01 degrees, the rounds' too; every entry still (1 mm, 0.2 degrees) but in its own windows, and the trigger, the handle
//       and the carrier while firing (the game cycles them each round): the magazine in the part-used reload and in both of the empty one's (the
//       critic's 7th: its second, tactical reload), furthest at the rows' kOutFar and kEmptyOutFar; the handle's 2 cm flick in each tactical reload;
//       the handle and the carrier from the empty reload's start to the bolt home, each within 50 ms and 5 mm
//   R3  the kick: the first round on the frame (G36C_partial: against the frame before the count drops, cut at the second round's count, 78 ms on)
//       the rows' (kick.tsv's) 1.78 cm at 62 ms and 1.88 degrees at 62 ms, to 0.05 and 16 ms; held fire in G36C_empty 2.58 cm to 0.05, its own
//       first round 1.78 cm at 47 ms and 1.96 degrees at 47 ms (the critic's 6th) to 0.05 and 16 ms, its 31 rounds
//   R4  the counts: the part-used reload full again at 31 (recoilguns.h's magazine) at 5.594 s; the empty one 30 (none chambered by the game's count)
//       at 6.172, then 31 after the second reload at 9.359; each within 16 ms, nothing else rising
//   R5  the handle in the empty reload (the critic's 2nd): run dry at kDryAt, the handle and the carrier 93.8 mm back from kHeldBackFrom (the game's own
//       look), unturned; the handle swung out to the left by the rows' 90 degrees (2 wanted) from kSwingFrom to kSwingTo about the rows' hinge (x 0,
//       z 0.5008 at rest: 0.4070 with the carrier back; 2 mm); drawn to the rows' travel (2 mm) by kPullTo (50 ms), the carrier with it; let go at
//       kLetGo: the carrier home within 50 ms; folded and home again by kFolded
//   M1  the draws: the "skeleton" lines of the game's files' dumps (build\gamemesh\g36c_1p_mesh\: the body 1 3 2 4 7, the depth pass the body's five
//       and the rounds' 8, the rounds 8, the dots 1: the frame's), the frame entry the one with the most of the body's vertices, the buffers' sizes the
//       rows'; in both recordings the depth pass's entries the body's and the rounds' every frame
//   D1  tools/dimagloves.h's converter on both recordings (build\survey\G36C_*_gloves.bin): every record kept byte for byte, one Marines' gloves'
//       record after each of Dima's, its entries 1 and 37 Dima's 4 and 7 bit for bit, the palms read from them R1's to 0.01 mm
//   M2  the mesh posed at the rows' rests: the magazine's own box the rows' to 1 mm, its top and grab on it, its back edges its slices' (to 2 mm), its
//       hook at its front face (no more than 1 cm ahead of it: the G36's catch below the lips, the critic's 1st; the fixed point of its own reloads' rock
//       lies 6.7 mm ahead); the muzzle the frame's furthest (to 1 mm), its height and side the flash hider's middle; the port inside the frame's
//       outline, within 7 mm of its right side; the handle's tip the middle of its front centimetre (1 mm), its hinge inside the handle; the paddle's
//       bottom edge the frame's nearest vertex to the place (at its z, within 6 mm), behind the magazine's back edge, under the well's lip
//   M3  its irons' line: the dots' draw (108/21105, on the frame): the rear pair's middle and the front dot give the rows' line (1 mm, 0.1 degrees);
//       the game's zoomed eye (build\survey\G36C_zoom2.txt, FOV 40) on that line at its own z within 1.5 mm, the rows' copy of the scan, the same eye
//       in the other bones through their rests; kRearZ the first of the posed gun within 1 cm of the line forward of the eye (1 mm)
//   B1  either hand: the seated magazine taken by its fitted hold, rocked off its hook, free a little over 5 cm down
//   B2  either hand: a fresh one from the belly near the empty well goes home by itself
//   B3  either hand: a fresh one swept into the seated one at 2 m/s knocks it out (the Afghan flick); at 0.4 m/s it only touches
//   B4  either hand: X does nothing to it (no button: the game's own reload, held); its back edges what a fresh one strikes
//   B5  either hand: the handle on top taken (over the top: no hand from below), swung out by the rows' 90 degrees within 0.1 s, drawn its whole
//       travel (10.5 cm), let go: a round chambered, swung home; drawn 3.6 cm (under half): none; 6.0 cm (past half): one
//   B7  the right's hold on the magazine the left's mirrored about its middle
//   S1  skin.cpp: the row of its header's constants (its reload's note), its HeldMagBones with the carrier drawn with the handle from their rests, the
//       word's nine sites (its default g36crows::kOnByDefault in the flag, its reset and a read with no line, never a bare true, false, 1 or 0; its change
//       line saying "the default" by it), kStreetGuns' row, kHeldParts' dots row, kHeldEyes' row, its scatter row and both asserts (the chain after the
//       MP7's), DrawHeldPart's second bone, IsBulletSpeed's 500 untouched (the G3A3's) and never 420
//   S2  the other tables: gunprofile's name (after the MP7's), shaperecipes::Find("g36c"), gunbodies::For("g36c"), loose.cpp's and casings.cpp's rows,
//       magsound (polymer), kick.tsv's line and recoilguns.h's row, gamesounds' alias and four cuts at g36crows.h's times (its own lever clip), holdpic's
//       and gunbodyfit's rows, input.cpp's X (the button guns' only)
// The heldmagtest, otherhandtest, leverfingerstest, stretchtest and magseattest rows run its magazine and handle through the module too; seatresttest
// replays its recordings' seats; loosetest drops its magazine; learntest and profiletest hold its palms; dimaarmstest keeps its draws out of Dima's.
// Usage: g36ctest [build folder [src folder]]   (the recordings' and dumps' folder: build by default; the sources: this program's ..\src by default)
//        g36ctest --rest <folder>               (writes the G36C dumps' palettes at its rows' rests: gamesounds --mesh writes each bone as the identity)

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "../src/g36crows.h"
#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/handmag.h"
#include "../src/magsound.h"
#include "../src/mp7rows.h"
#include "../src/recoilguns.h"
#include "../src/shaperecipes.h"
#include "streetrec.h"

namespace {

using namespace streetrec;
using namespace g36crows;

const char* const kEntryNames[] = {"the frame", "the trigger", "the handle", "the carrier", "the magazine"};
// Its empty recording's own first round (the critic's 6th: G36C_empty.bin, against the frame before its count first drops, cut at its second round's
// count): not the rows' (the part-used reload's), held to its own.
constexpr float kEmptyBackCm = 1.78f, kEmptyRiseDeg = 1.96f;
constexpr int kEmptyBackMs = 47, kEmptyRiseMs = 47;
constexpr int kSecondRoundMs = 78;  // G36C_partial.bin: the second round's count this long after the first's (750 a minute, at 64 frames a second)
// The bolt carrier and the handle as the game's own empty reload holds them (G36C_empty.bin, 4.078 to 6.047 s): 93.8 mm back.
constexpr float kLookBack = 0.0938f;
const float (&kKnob)[3] = kHandleTip;  // (the knob the module's lever is taken by: the handle's tip)
// The gun as its recordings show it (2026-12-09, Comrades' street, nobody in the headset; g36crows.h's moments where it has them): the magazine's,
// the handle's and the carrier's windows and furthest, and the count's rises.
GunSpec Spec() {
    GunSpec g{};
    g.name = "G36C";
    g.recordings[0] = "G36C_partial", g.recordings[1] = "G36C_empty";
    g.body = kBody, g.bodyStart = kBodyStart, g.bodyEntries = 5, g.frame = kFrameBone;
    g.depth = kDepth, g.depthEntries = 6;
    g.rounds = kRoundsCount, g.roundsStart = kRoundsStart, g.depthRounds = kDepthRounds;
    g.entryNames = kEntryNames;
    g.physics = {};
    g.trigger = kTriggerBone;
    g.windows = {{0, kMagBone, 4438, 6157, 0.2909f},
                 {0, kHandleBone, 5891, 6235, 0.0205f},
                 {1, kMagBone, 4297, 6922, 0.2909f},
                 {1, kMagBone, kSecondFromMs, 9922, 0.2909f},
                 {1, kHandleBone, 4078, 7093, 0.2289f},  // (its bone's origin, 19 cm behind its hinge: swung out 90 degrees and drawn 10.5 cm)
                 {1, kHandleBone, 9656, kSecondToMs, 0.0205f},
                 {1, kCarrierBone, 4078, 6531, 0.1052f}};
    g.rises = {{0, 31, 5594}, {1, 30, 6172}, {1, 31, 9359}};
    return g;
}
const char* kMakeRecordings = "the main session's allrec over the G36C's reloads in Comrades, 2026-12-09: copy build\\survey\\G36C_partial.bin and "
                              "G36C_empty.bin from the main checkout's build\\survey (docs/research/street-guns.md)";
const recoilguns::Row* RecoilRow() {
    for (const recoilguns::Row& r : recoilguns::kRows)
        if (std::strcmp(r.name, "G36C") == 0)
            return &r;
    return nullptr;
}
// Its bones' rests on the frame as 3x4s, by palette entry (the depth pass's: the rounds 6th), every one unturned.
void Rests(float out[6][12]) {
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int e = 0; e < 6; ++e)
        std::memcpy(out[e], identity, sizeof(identity));
    const std::pair<int, const float*> places[] = {
        {kTriggerBone, kTriggerRest}, {kHandleBone, kHandleRest}, {kCarrierBone, kCarrierRest}, {kMagBone, kMagRest}, {kDepthRounds, kRoundsRest}};
    for (const auto& [e, at] : places)
        out[e][3] = at[0], out[e][7] = at[1], out[e][11] = at[2];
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
        {"kG36cHold", magposes::kG36cHold, 1, true},
        {"kG36cLeverHold", magposes::kG36cLeverHold, 1, true},
        {"kG36cFingers", magposes::kG36cFingers[0], handpose::kBones, false},
        {"kG36cLeverFingers", magposes::kG36cLeverFingers[0], handpose::kBones, false},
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
    char what[300];
    std::snprintf(what, sizeof(what), "%d turns of its fitted tables: each determinant within %.1e of 1 (1e-3 wanted; the worst: %s), the holds rigid (%.1e)", turns,
                  worstDet, worstName, worstTurn);
    Check(worstDet <= 1e-3f && worstTurn <= 1e-3f, "T1", what);
}

void T2() {
    const handmag::Gun& g = kMag;
    auto same = [](const float* a, const float* b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; };
    const bool places = same(g.top, kTop) && same(g.grab, kGrab) && same(g.paddle, kRelease) && same(g.hook, kHook) && same(g.lever, kHandleTip) &&
                        g.leverTravel == kHandleTravel && g.mouth == kMouth && g.handOffset[0] == 0.0f && g.handOffset[1] == 0.0f &&
                        g.handOffset[2] == 0.0f && kGrab[1] < kTop[1] && kHook[1] < kTop[1] && kHook[2] > kTop[2] && kRelease[2] < kTop[2] &&
                        kRelease[1] < kLowestLip && kLowestLip < kTop[1] && kBase[1] < kGrab[1];
    bool back = true;
    for (int i = 0; i < 3; ++i)
        back = back && g.back[i][0] == kBack[i][0] && g.back[i][1] == kBack[i][1];
    back = back && kBack[0][0] > kBack[1][0] && kBack[1][0] > kBack[2][0] && kBack[0][0] == kLowestLip && kBase[1] == kBack[2][0] &&
           std::fabs(kBase[2] - kBack[2][1]) < 0.001f && kBase[0] == kTop[0] && kRelease[2] < kBack[0][1];
    const bool hands = g.hold == magposes::kG36cHold && g.fingers == magposes::kG36cFingers && g.leverHold == magposes::kG36cLeverHold &&
                       g.leverFingers == magposes::kG36cLeverFingers && g.leverUnderHold == nullptr && g.leverUnderFingers == nullptr && kReloadMeasured;
    const bool ak = !g.button && !g.noKnock && !g.boltCatch && !g.straight && std::fabs(g.rockIn - kRockInDegrees * kDegree) < 1e-6f && g.kickLever == 0.0f &&
                    g.belt == nullptr && g.leverNotch == 0.0f && !g.wide && g.way == nullptr;
    // Its handle: folded forward of its hinge (its tip 4 cm ahead of it), swung 90 degrees out to the gun's left (+x) about it.
    const bool handle = g.leverSwing == kHandleSwing && Near(kHandleSwing, 90.0f * kDegree, 1e-5f) && g.leverPivot[0] == kHandlePivot[0] &&
                        g.leverPivot[1] == kHandlePivot[1] && kHandleTip[2] > kHandlePivot[1] && Near(kHandleTip[2] - kHandlePivot[1], 0.040f, 0.002f) &&
                        kHandlePivot[1] > kHandleRest[2] && kHandleTravel > kLookBack;
    // Its sights: its dots' line at the muzzle's distance and side, its rear dots then the front dot behind the muzzle; its zoomed eye behind kRearZ.
    const bool sights = kUp == -0.06f && kRight == 0.0f && kSights[0] == kMuzzle[0] && kSights[2] == kMuzzle[2] && kRearDotZ < kFrontDotZ &&
                        kFrontDotZ < kMuzzle[2] && kEyeZ < kRearZ && kRearZ < kRearDotZ && kDataFlash[2] < kMuzzle[2] && Near(kDataFlash[1], kMuzzle[1], 0.001f);
    const bool measured = kPalmsMeasured && kEyeMeasured && kKickMeasured && kReloadMeasured && kEyeZ > 0.0f;
    const bool waves = kMagOutFrom > 0.0 && kMagOutFrom < kMagOutTo && kMagOutTo < kMagInFrom && kMagInFrom < kMagInTo && kMagInTo < kLeverFrom &&
                       kLeverFrom < kLeverTo && kLeverTo < kBoltFrom && kBoltFrom < kBoltTo && kBoltTo < kLongWave && kShortWave < kLongWave;
    // The empty recording's moments in the long wave's clips (the wave kReloadStart ahead of the bones): the magazine rocked off in the magazine's, its
    // hook in the fresh one's (the wave's click is the hook's: the rock home is quiet), the handle at its stop in the lever's, let go in the bolt's.
    const double out = kEmptyOutFrom - kReloadStart, hooked = kEmptyHooked - kReloadStart, stop = kPullTo - kReloadStart, let = kLetGo - kReloadStart;
    const bool moments = out >= kMagOutFrom - 0.05 && out <= kMagOutTo && hooked >= kMagInFrom - 0.05 && hooked <= kMagInTo + 0.05 && stop >= kLeverFrom &&
                         stop <= kLeverTo + 0.05 && let >= kBoltFrom - 0.05 && let <= kBoltTo && kDryAt < kHeldBackFrom && kHeldBackFrom < kEmptyOutFrom &&
                         kEmptyOutFrom < kEmptyOutFar && kEmptyOutFar < kEmptyHooked && kEmptyHooked < kEmptyHome && kEmptyHome < kSwingFrom &&
                         kSwingFrom < kSwingTo && kSwingTo < kPullTo && kPullTo < kLetGo && kLetGo < kFolded && kSecondFromMs < kSecondToMs;
    const bool reload = kOutFrom < kOutFar && kOutFar < kHookedFrom && kHookedFrom < kInHome;
    const bool rows = kSpreadRow == mp7rows::kSpreadRow + 1 && kSpeed == 500.0f && std::strcmp(kShape, "g36c") == 0 && kBody == 21105 && kDepth == 21525 &&
                      kDotsStart == kBody && kRoundsStart == kBody + kDotsCount && kIndexBytes == 2 * (kBody + kDotsCount + kRoundsCount + kDepth) &&
                      kFrameBone == 0 && kTriggerBone == 1 && kHandleBone == 2 && kCarrierBone == 3 && kMagBone == 4 && kDepthRounds == 5;
    char what[900];
    std::snprintf(what, sizeof(what), "its magazine's block every named place %d, its back edges in order %d, its own fitted hands (none from below) %d, the AK family's "
                                      "block without a bolt catch (no button, knocked out, rocked in %.1f degrees, no way, no kick of its lever) %d; its handle "
                                      "folded ahead of its hinge, swung 90 degrees out to the left %d; its sights its dots' line at the muzzle, its eye behind kRearZ "
                                      "%d; palms, eye, kick and reload measured %d; the clips in order in the %.3f s wave %d, the empty reload's moments in them %d; "
                                      "the reload's %d; its draws, bones, spread row %zu (the MP7's + 1), 500 m/s, \"g36c\" %d",
                  places, back, hands, kRockInDegrees, ak, handle, sights, measured, kLongWave, waves, moments, reload, kSpreadRow, rows);
    Check(places && back && hands && ak && handle && sights && measured && waves && moments && reload && rows, "T2", what);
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
    // Every entry still but in its windows; the trigger, the handle and the carrier while firing too (the game cycles the bolt each round).
    const int fireFrom = shots.empty() ? 0 : frames[body[shots.front()]].ms - 50, fireTo = shots.empty() ? 0 : frames[body[shots.back()]].ms + 150;
    std::vector<bool> matched(g.windows.size(), false);
    int stray = 0;
    std::string seen;
    int magFurthestMs = 0;
    for (int e = 0; e < g.bodyEntries; ++e) {
        if (e == g.frame)
            continue;
        const auto exempt = [&](int ms) { return (e == g.trigger || e == kHandleBone || e == kCarrierBone) && ms >= fireFrom && ms <= fireTo; };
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
                    if (e == kMagBone && !magFurthestMs)
                        magFurthestMs = s.furthestMs;
                }
            }
            stray += !found;
        }
    }
    int missing = 0;
    for (size_t w = 0; w < g.windows.size(); ++w)
        missing += g.windows[w].recording == rec && !matched[w];
    const int farMs = static_cast<int>((rec == 0 ? kOutFar : kEmptyOutFar) * 1000 + 0.5);
    const bool moments = std::abs(magFurthestMs - farMs) <= 16;
    char what[1400];
    std::snprintf(what, sizeof(what), "%s: every entry's rest on the frame the rows' (and the rounds') to %.3f mm and %.4f degrees (0.1, 0.01 wanted; the furthest: "
                                      "%s); the moves off it: %s; none outside its windows (%d), none of its windows missing (%d); the magazine furthest at the rows' "
                                      "%s (%d ms, seen %d)",
                  g.recordings[rec], restOff * 1000.0f, restTurn / kDegree, worst, seen.empty() ? "none" : seen.c_str(), stray, missing,
                  rec == 0 ? "kOutFar" : "kEmptyOutFar", farMs, magFurthestMs);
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
        ok = ok && Near(held, kHeldBackCm, 0.05f) && Near(back, kEmptyBackCm, 0.05f) && std::abs(k.backMs - kEmptyBackMs) <= 16 &&
             Near(rise, kEmptyRiseDeg, 0.05f) && std::abs(k.riseMs - kEmptyRiseMs) <= 16 && row && k.rounds == row->magazine;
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
    // The chamber rule: a reload with rounds left is full (the magazine and the one chambered: recoilguns.h's 31); the empty one gives no chambered round.
    if (row && ok)
        ok = rec == 0 ? rises[0].to == row->magazine && rises[0].from > 0
                      : rises[0].from == 0 && rises[0].to == row->magazine - 1 && rises[1].to == row->magazine;
    char what[400];
    std::snprintf(what, sizeof(what), "%s: the count's rises %s (wanted %s); recoilguns.h's magazine %d", g.recordings[rec], seen.empty() ? "none" : seen.c_str(),
                  rec == 0 ? "to 31 at 5.594 s, full" : "to 30 at 6.172 s, none chambered, then to 31 at 9.359", row ? row->magazine : -1);
    Check(ok, "R4", what);
}

// The handle and the carrier through the game's own empty reload (G36C_empty.bin), on the frame: how far back each is (its rest's z less its z), the
// handle's turn about y (its tip out to the gun's left: +), and the hinge it turns about (the fixed point of its swing, in x and z, moved back with the
// carrier), against the rows' handle.
void R5(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g) {
    const int dry = static_cast<int>(kDryAt * 1000 + 0.5), held = static_cast<int>(kHeldBackFrom * 1000 + 0.5), swingFrom = static_cast<int>(kSwingFrom * 1000 + 0.5),
              swingTo = static_cast<int>(kSwingTo * 1000 + 0.5), pullTo = static_cast<int>(kPullTo * 1000 + 0.5), letGo = static_cast<int>(kLetGo * 1000 + 0.5),
              folded = static_cast<int>(kFolded * 1000 + 0.5);
    float heldWorst = 0.0f, heldTurn = 0.0f, most = 0.0f, mostBack = 0.0f, pivotX = 0.0f, pivotZ = 0.0f, pivotBack = 0.0f, foldedWorst = 0.0f;
    int heldFrames = 0, mostMs = 0, mostBackMs = 0, homeMs = 0, pivotFrames = 0, foldedFrames = 0;
    float pivotSumX = 0.0f, pivotSumZ = 0.0f;
    for (size_t k : body) {
        const Frame& f = frames[k];
        const Record* b = Find(f, g.body, g.bodyStart, g.bodyEntries);
        float handle[12], carrier[12];
        Relative(Entry(*b, g.frame), Entry(*b, kHandleBone), handle);
        Relative(Entry(*b, g.frame), Entry(*b, kCarrierBone), carrier);
        const float back = kCarrierRest[2] - carrier[11], handleBack = kHandleRest[2] - handle[11];
        const float turn = std::atan2(handle[2], handle[0]);
        if (f.ms >= held + 50 && f.ms <= swingFrom - 50) {  // held back by the game's own look, unturned
            heldWorst = std::max({heldWorst, std::fabs(back - kLookBack), std::fabs(handleBack - kLookBack)});
            heldTurn = std::max(heldTurn, std::fabs(turn));
            ++heldFrames;
        }
        if (f.ms >= swingFrom && f.ms <= letGo && turn > most)
            most = turn, mostMs = f.ms;
        if (f.ms >= swingFrom && f.ms <= letGo + 50 && back > mostBack)
            mostBack = back, mostBackMs = f.ms;
        if (f.ms > pullTo && !homeMs && std::fabs(back) < 0.001f)
            homeMs = f.ms;
        // Its hinge: swung (85 degrees and more) and not yet drawn on (within 2 mm of the look's 93.8 back): the fixed point of rest-to-now in x and z.
        if (f.ms >= swingFrom && f.ms <= pullTo && turn > 85.0f * kDegree && std::fabs(back - kLookBack) < 0.002f) {
            const float c = handle[0], s = handle[2];
            // now = R (rest moved back) + t: the fixed point P solves (I - R) P = t - R r, R's x row (c, s), z row (-s, c), r the rest moved back.
            const float rx = kHandleRest[0], rz = kHandleRest[2] - back;
            const float bx = handle[3] - (c * rx + s * rz), bz = handle[11] - (-s * rx + c * rz);
            const float a11 = 1.0f - c, a12 = -s, a21 = s, a22 = 1.0f - c, det = a11 * a22 - a12 * a21;
            if (std::fabs(det) > 1e-4f) {
                pivotSumX += (bx * a22 - a12 * bz) / det, pivotSumZ += (a11 * bz - a21 * bx) / det;
                pivotBack += back;
                ++pivotFrames;
            }
        }
        if (f.ms >= folded + 50 && f.ms < kSecondFromMs) {  // folded and home, till the tactical reload
            foldedWorst = std::max({foldedWorst, std::fabs(back), std::fabs(handleBack), std::fabs(turn) * 0.04f});
            ++foldedFrames;
        }
    }
    if (pivotFrames)
        pivotX = pivotSumX / pivotFrames, pivotZ = pivotSumZ / pivotFrames, pivotBack /= pivotFrames;
    const bool lookOk = heldFrames > 20 && heldWorst <= 0.0015f && heldTurn <= 1.0f * kDegree && dry < held;
    const bool swingOk = Near(most, kHandleSwing, 2.0f * kDegree) && mostMs >= swingTo - 50 && mostMs <= letGo;
    const bool hingeOk = pivotFrames >= 3 && Near(pivotX, kHandlePivot[0], 0.002f) && Near(pivotZ + pivotBack, kHandlePivot[1], 0.002f);
    const bool pullOk = Near(mostBack, kHandleTravel, 0.002f) && std::abs(mostBackMs - pullTo) <= 50;
    const bool homeOk = homeMs && std::abs(homeMs - letGo) <= 50;
    const bool foldedOk = foldedFrames > 20 && foldedWorst <= 0.001f;
    char what[900];
    std::snprintf(what, sizeof(what), "%s: run dry at %d ms; the handle and the carrier back by the game's look from %d (%d frames: %.1f mm off its 93.8, turned %.2f "
                                      "degrees) %d; the handle swung out to %.2f degrees at %d ms (the rows' %.1f) %d; its hinge (%.4f, z %.4f with the carrier %.1f mm "
                                      "back: %.4f at rest; %d frames; the rows' x %.4f z %.4f) %d; drawn %.1f mm at %d ms (the rows' %.1f by %d) %d; home at %d ms (let "
                                      "go %d) %d; folded and home after %d ms (%d frames, %.2f mm) %d",
                  g.recordings[1], dry, held, heldFrames, heldWorst * 1000.0f, heldTurn / kDegree, lookOk, most / kDegree, mostMs, kHandleSwing / kDegree,
                  swingOk, pivotX, pivotZ, pivotBack * 1000.0f, pivotZ + pivotBack, pivotFrames, kHandlePivot[0], kHandlePivot[1], hingeOk,
                  mostBack * 1000.0f, mostBackMs, kHandleTravel * 1000.0f, pullTo, pullOk, homeMs, letGo, homeOk, folded + 50, foldedFrames,
                  foldedWorst * 1000.0f, foldedOk);
    Check(lookOk && swingOk && hingeOk && pullOk && homeOk && foldedOk, "R5", what);
}

// The depth pass's entries the body's and the rounds' every frame.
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
            R5(frames, body, g);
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
                std::fseek(b, at, SEEK_SET);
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

const char* kMakeMesh = "build\\gamesounds.exe --mesh weapons/g36c/g36c_1p_mesh --out build\\gamemesh\\g36c_1p_mesh";

void M1(const std::string& dir) {
    const std::string files = dir + "\\gamemesh\\g36c_1p_mesh\\";
    const std::string bodyDump = ReadFile(files + "mesh_21105_0_dump.txt"), depthDump = ReadFile(files + "mesh_21525_21525_dump.txt"),
                      roundsDump = ReadFile(files + "mesh_312_21213_dump.txt"), dotsDump = ReadFile(files + "mesh_108_21105_dump.txt");
    if (bodyDump.empty() || depthDump.empty() || roundsDump.empty() || dotsDump.empty()) {
        Skip("M1", "no G36C dumps in " + files + " (" + kMakeMesh + ")");
        return;
    }
    const std::vector<int> body = Skeleton(bodyDump), depth = Skeleton(depthDump), rounds = Skeleton(roundsDump), dots = Skeleton(dotsDump);
    const bool lines = body == std::vector<int>{1, 3, 2, 4, 7} && depth.size() == 6 && std::equal(body.begin(), body.end(), depth.begin()) &&
                       rounds == std::vector<int>{8} && depth[kDepthRounds] == rounds[0] && dots.size() == 1 && dots[0] == body[kFrameBone];
    const bool sizes = SizeOf(bodyDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(bodyDump, "vb 0") == static_cast<long>(kVertexBytes) &&
                       SizeOf(depthDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(roundsDump, "vb 0") == static_cast<long>(kVertexBytes) &&
                       SizeOf(dotsDump, "ib") == static_cast<long>(kIndexBytes);
    const Mesh m = LoadMesh(files + "mesh_21105_0_", kBody, kBodyStart);
    int per[8] = {};
    for (int b : m.bone)
        if (b >= 0 && b < 8)
            ++per[b];
    const int most = static_cast<int>(std::max_element(per, per + 5) - per);
    char what[700];
    std::snprintf(what, sizeof(what), "the skeleton lines (the body %d %d %d %d %d: Wep_Root, Wep_Trigger, its handle, Wep_Slide (its carrier), Wep_Mag; the depth pass "
                                      "the body's and the rounds' %d; the dots on the frame's %d) %d; the buffers %u and %u bytes %d; the body's vertices by entry %d %d "
                                      "%d %d %d, the most the frame's (%d) %d",
                  body.size() > 4 ? body[0] : -1, body.size() > 4 ? body[1] : -1, body.size() > 4 ? body[2] : -1, body.size() > 4 ? body[3] : -1,
                  body.size() > 4 ? body[4] : -1, rounds.empty() ? -1 : rounds[0], dots.empty() ? -1 : dots[0], lines, kIndexBytes, kVertexBytes, sizes,
                  per[0], per[1], per[2], per[3], per[4], kFrameBone, m.ok && most == kFrameBone);
    Check(lines && sizes && m.ok && most == kFrameBone, "M1", what);
}

void M2(const std::string& dir) {
    const std::string stem = dir + "\\gamemesh\\g36c_1p_mesh\\mesh_21105_0_";
    float rests[6][12];
    Rests(rests);
    const float* restOf[5] = {rests[0], rests[1], rests[2], rests[3], rests[4]};
    const Mesh own = LoadMesh(stem, kBody, kBodyStart), m = LoadMesh(stem, kBody, kBodyStart, restOf, 5);
    if (!own.ok || !m.ok) {
        Skip("M2", "no G36C body dump " + stem + "* (" + kMakeMesh + ")");
        return;
    }
    // The magazine in its own vertices' space (HeldMagBones' box), and seated.
    const Box box = BoxOf(own, [](const float*, int b) { return b == kMagBone; });
    float boxOff = 0.0f;
    for (int i = 0; i < 3; ++i)
        boxOff = std::max({boxOff, std::fabs(box.lo[i] - kBoxMin[i]), std::fabs(box.hi[i] - kBoxMax[i])});
    const Box seated = BoxOf(m, [](const float*, int b) { return b == kMagBone; });
    const Box tops = BoxOf(m, [&](const float* q, int b) { return b == kMagBone && q[1] > seated.hi[1] - 0.005f; });  // (its lips' top 5 mm)
    const bool top = Near(kTop[1], seated.hi[1], 0.001f) && kTop[2] >= tops.lo[2] - 0.002f && kTop[2] <= tops.hi[2] + 0.002f && seated.Holds(kGrab);
    // Its back edges: where the seated magazine's skin crosses each edge's height, its hindmost there about its middle (the slices' points).
    const float middleX = (seated.lo[0] + seated.hi[0]) * 0.5f;
    float backOff = 0.0f;
    std::string backs;
    for (int i = 0; i < 3; ++i) {
        float hind = 1e9f;
        for (const std::vector<float>& q : Slice(m, 1, kBack[i][0], [](int b) { return b == kMagBone; }))
            if (std::fabs(q[0] - middleX) < 0.004f)
                hind = std::min(hind, q[2]);
        backOff = std::max(backOff, std::fabs(hind - kBack[i][1]));
        char one[64];
        std::snprintf(one, sizeof(one), "%s%.4f at y %.4f", i ? ", " : "", hind, kBack[i][0]);
        backs += one;
    }
    // Its hook at its front face: the foremost of the seated magazine about its middle at the hook's height (the G36's catch below the lips: the rock's
    // fixed point lies up to 1 cm ahead of the face, where the well's front catch takes it).
    float face = -1e9f;
    for (const std::vector<float>& q : Slice(m, 1, kHook[1], [](int b) { return b == kMagBone; }))
        if (std::fabs(q[0] - middleX) < 0.004f)
            face = std::max(face, q[2]);
    const bool hookOk = kHook[2] >= face && kHook[2] - face <= 0.010f && std::fabs(kHook[0] - middleX) < 0.001f;
    // The muzzle: the frame's furthest forward, and the middle of the flash hider there (its last centimetre).
    const Box frame = BoxOf(m, [](const float*, int b) { return b == kFrameBone; });
    const Box ring = BoxOf(m, [&](const float* q, int b) { return b == kFrameBone && q[2] > frame.hi[2] - 0.010f && std::fabs(q[0]) < 0.03f; });
    const float ringY = (ring.lo[1] + ring.hi[1]) * 0.5f, ringX = (ring.lo[0] + ring.hi[0]) * 0.5f;
    const bool muzzle = Near(frame.hi[2], kMuzzle[2], 0.001f) && Near(ringY, kMuzzle[1], 0.001f) && Near(ringX, kMuzzle[0], 0.001f);
    // The receiver's sides at a place: where the frame's skin crosses the plane across the gun there, within 5 mm of its height (its slices' points).
    const auto sides = [&](const float* at, float& right, float& left) {
        right = 1e9f, left = -1e9f;
        for (const std::vector<float>& q : Slice(m, 2, at[2], [](int b) { return b == kFrameBone; }))
            if (std::fabs(q[1] - at[1]) < 0.005f)
                right = std::min(right, q[0]), left = std::max(left, q[0]);
        return left > right;
    };
    // The port: inside the receiver there, within 5 mm of its right side.
    float portRight = 0.0f, portLeft = 0.0f;
    const bool port = sides(kPort, portRight, portLeft) && kPort[0] > portRight && kPort[0] < portLeft && kPort[0] - portRight < 0.007f && kPort[0] < 0.0f;
    // The handle's tip: the middle of its front centimetre, folded; its hinge behind the tip, inside the handle's length.
    const Box handle = BoxOf(m, [](const float*, int b) { return b == kHandleBone; });
    const Box tip = BoxOf(m, [&](const float* q, int b) { return b == kHandleBone && q[2] > handle.hi[2] - 0.010f; });
    const float tipMiddle[3] = {(tip.lo[0] + tip.hi[0]) * 0.5f, (tip.lo[1] + tip.hi[1]) * 0.5f, (tip.lo[2] + tip.hi[2]) * 0.5f};
    const bool tipOk = tip.n > 10 && Distance(tipMiddle, kHandleTip) <= 0.001f && kHandlePivot[1] > handle.lo[2] && kHandlePivot[1] < handle.hi[2];
    // The paddle: the frame's nearest vertex to it its bottom edge, at its z (2 mm), no more than 6 mm above it; behind the magazine's back edge, under
    // the well's lip (BackAt: a fresh one's corner strikes its face from this height up).
    float nearest = 1e9f, nearAt[3] = {};
    for (size_t v = 0; v < m.bone.size(); ++v)
        if (m.bone[v] == kFrameBone && Distance(m.At(v), kRelease) < nearest)
            nearest = Distance(m.At(v), kRelease), std::memcpy(nearAt, m.At(v), sizeof(nearAt));
    const bool paddle = nearest <= 0.006f && Near(nearAt[2], kRelease[2], 0.002f) && nearAt[1] >= kRelease[1] && kRelease[2] < kBack[0][1] &&
                        kRelease[1] < kLowestLip;
    char what[1500];
    std::snprintf(what, sizeof(what), "the magazine's own box the rows' to %.2f mm (1 wanted); seated, its top y %.4f (the rows' %.4f) over z %.4f..%.4f (%.4f), its "
                                      "grab on it %d; its back edges %s: the rows' to %.1f mm (2 wanted); its front face at the hook's height z %.4f (the rows' hook "
                                      "%.4f, up to 1 cm ahead of it: the well's catch) %d; the frame's furthest z %.4f, the ring's middle (%.4f %.4f): the muzzle (%.4f %.4f %.4f) %d; the port (%.4f %.4f "
                                      "%.4f) inside the receiver's sides there (x %.4f..%.4f), near its right (7 mm) %d; the handle z %.4f..%.4f, its tip's middle (%.4f %.4f "
                                      "%.4f), the rows' (%.4f %.4f %.4f), its hinge z %.4f inside it %d; the paddle %.1f mm from the frame's nearest vertex (%.4f %.4f "
                                      "%.4f) %d",
                  boxOff * 1000.0f, seated.hi[1], kTop[1], tops.lo[2], tops.hi[2], kTop[2], top, backs.c_str(), backOff * 1000.0f, face, kHook[2], hookOk,
                  frame.hi[2], ringX, ringY, kMuzzle[0], kMuzzle[1], kMuzzle[2], muzzle, kPort[0], kPort[1], kPort[2], portRight, portLeft, port,
                  handle.lo[2], handle.hi[2], tipMiddle[0], tipMiddle[1], tipMiddle[2], kHandleTip[0], kHandleTip[1], kHandleTip[2], kHandlePivot[1], tipOk,
                  nearest * 1000.0f, nearAt[0], nearAt[1], nearAt[2], paddle);
    Check(box.n > 100 && boxOff <= 0.001f && top && backOff <= 0.002f && hookOk && muzzle && port && tipOk && paddle, "M2", what);
}

// "21105: the view in its bone <b>: eye (x y z), forward (x y z), the game's FOV f" from the zoomed scan (lines prefixed by the log's time: found where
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

void M3(const std::string& dir) {
    const std::string files = dir + "\\gamemesh\\g36c_1p_mesh\\";
    const Mesh dots = LoadMesh(files + "mesh_108_21105_", kDotsCount, kDotsStart);  // (on the frame, at rest the identity)
    const std::string scan = ReadFile(dir + "\\survey\\G36C_zoom2.txt");
    float eye[3] = {}, forward[3] = {}, fov = 0.0f;
    const bool haveScan = !scan.empty() && ViewLine(scan, kFrameBone, eye, forward, fov);
    float rests[6][12];
    Rests(rests);
    const float* restOf[5] = {rests[0], rests[1], rests[2], rests[3], rests[4]};
    const Mesh posed = LoadMesh(files + "mesh_21105_0_", kBody, kBodyStart, restOf, 5);
    if (!dots.ok || !posed.ok)
        Skip("M3", "no G36C dots or body dump in " + files + " (" + kMakeMesh + ")");
    if (!haveScan)
        Skip("M3", "no zoomed line in " + dir + "\\survey\\G36C_zoom2.txt (the main session's drawscan 40, zoomed after \"FOV: source 40.0\", in Comrades)");
    if (!dots.ok || !posed.ok || !haveScan)
        return;
    // Its dots: the front one (forward of the carry handle's middle), the rear pair (either side of the middle): their middles.
    const Box front = BoxOf(dots, [](const float* q, int) { return q[2] > 0.45f; });
    const Box rear = BoxOf(dots, [](const float* q, int) { return q[2] < 0.45f; });
    const float rearMid = (rear.lo[0] + rear.hi[0]) * 0.5f;
    const Box left = BoxOf(dots, [&](const float* q, int) { return q[2] < 0.45f && q[0] > rearMid; }),
              right = BoxOf(dots, [&](const float* q, int) { return q[2] < 0.45f && q[0] < rearMid; });
    const float fx = (front.lo[0] + front.hi[0]) * 0.5f, fy = (front.lo[1] + front.hi[1]) * 0.5f, fz = (front.lo[2] + front.hi[2]) * 0.5f;
    const float lx = (left.lo[0] + left.hi[0]) * 0.5f, rx = (right.lo[0] + right.hi[0]) * 0.5f;
    const float ry = (left.lo[1] + left.hi[1] + right.lo[1] + right.hi[1]) * 0.25f, rz = (left.lo[2] + left.hi[2] + right.lo[2] + right.hi[2]) * 0.25f;
    const float rearX = (lx + rx) * 0.5f;
    const float up = std::atan((ry - fy) / (fz - rz)) / kDegree, sideways = std::atan((rearX - fx) / (fz - rz)) / kDegree;
    // The rows' line at the muzzle: the dots' carried on to kSights' z.
    const float muzzleY = fy + (fy - ry) * (kSights[2] - fz) / (fz - rz);
    const bool line = front.n > 3 && left.n > 3 && right.n > 3 && Near(fx, kSights[0], 0.001f) && Near(rearX, kSights[0], 0.001f) && Near(muzzleY, kSights[1], 0.001f) &&
                      Near(fz, kFrontDotZ, 0.001f) && Near(rz, kRearDotZ, 0.001f) && std::fabs(up - kUp) <= 0.1f && std::fabs(sideways - kRight) <= 0.2f;
    // The eye on that line: its distance from it at its own z, and the rows' own copy of the scan's line.
    const float lineY = fy + (ry - fy) * (fz - eye[2]) / (fz - rz), lineX = fx + (rearX - fx) * (fz - eye[2]) / (fz - rz);
    const float off = std::sqrt((eye[0] - lineX) * (eye[0] - lineX) + (eye[1] - lineY) * (eye[1] - lineY));
    bool rows = Near(fov, 40.0f, 0.01f) && Near(eye[2], kEyeZ, 0.0005f);
    for (int i = 0; i < 3; ++i)
        rows = rows && Near(eye[i], kScanEye[i], 0.0005f) && Near(forward[i], kScanForward[i], 0.0005f);
    // The same eye in its other bones: the frame's through each one's rest.
    float worstEye = 0.0f, worstForward = 0.0f;
    bool others = true;
    for (int b = 1; b < 5; ++b) {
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
    // kRearZ: the first of the posed gun within 1 cm of the dots' line forward of the eye.
    float first = 1e9f;
    for (size_t v = 0; v < posed.bone.size(); ++v) {
        const float* q = posed.At(v);
        if (q[2] <= eye[2])
            continue;
        const float y = fy + (ry - fy) * (fz - q[2]) / (fz - rz), x = fx + (rearX - fx) * (fz - q[2]) / (fz - rz);
        if (std::sqrt((q[0] - x) * (q[0] - x) + (q[1] - y) * (q[1] - y)) < 0.01f)
            first = std::min(first, q[2]);
    }
    const bool rearOk = Near(first, kRearZ, 0.001f);
    char what[1000];
    std::snprintf(what, sizeof(what), "its irons' dots: the front (%.4f %.4f %.4f), the rear pair at x %.4f and %.4f, (%.4f %.4f %.4f) their middle: %.3f degrees up, "
                                      "%.3f sideways, at the muzzle y %.4f; the rows' line %d; the game's zoomed eye (%.3f %.3f %.3f), forward (%.4f %.4f %.4f), FOV "
                                      "%.2f: the rows' scan %d, %.2f mm off the dots' line (1.5 wanted: kEyeMeasured, its kHeldEyes row); in the trigger's, the handle's, "
                                      "the carrier's and the magazine's bones the frame's through their rests to %.2f mm and %.4f %d; the first of the gun within 1 cm "
                                      "of the line forward of the eye at z %.4f (kRearZ %.4f) %d",
                  fx, fy, fz, lx, rx, rearX, ry, rz, up, sideways, muzzleY, line, eye[0], eye[1], eye[2], forward[0], forward[1], forward[2], fov, rows,
                  off * 1000.0f, worstEye * 1000.0f, worstForward, others && worstEye <= 0.0015f && worstForward <= 0.002f, first, kRearZ, rearOk);
    Check(line && rows && off <= 0.0015f && kEyeMeasured && others && worstEye <= 0.0015f && worstForward <= 0.002f && rearOk, "M3", what);
}

// ---------------------------------------------------------------- B: by hand (handmag.cpp, as hands.cpp feeds it)

constexpr float kDt = 1.0f / 72.0f;
constexpr float kHandInGlove[2][3] = {{0.5363f, 1.0976f, 0.2092f}, {-0.5363f, 1.0976f, 0.2092f}};  // handmag.cpp's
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
// That side's glove holding the magazine moved from its seat by this much (on the gun).
void GloveMoved(int side, float x, float y, float z, float* glove) {
    const float off[12] = {1, 0, 0, x, 0, 1, 0, y, 0, 0, 1, z};
    float inView[12];
    Compose(kGunPose, off, inView);
    handmag::GloveFor(kMag, inView, glove, side);
}
// The glove of that side as a fist on the knob (the back of the hand up), its hand's middle at this place on the gun (f2000test's: the take needs only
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
float Lean(const handmag::Result& r) {
    float yy = 0.0f;
    for (int k = 0; k < 3; ++k)
        yy += kGunPose[k * 4 + 1] * r.magPose[k * 4 + 1];
    return std::acos(std::clamp(yy, -1.0f, 1.0f));
}

void B1(int side) {
    Reset(side);
    handmag::Frame f = Base(side);
    GloveMoved(side, 0.0f, 0.0f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool grabbed = handmag::Update(f).grabbed;
    bool out = false, rocked = false;
    float freeAt = 0.0f, most = 0.0f;
    for (int i = 1; i < 60 && !out; ++i) {
        GloveMoved(side, 0.0f, -0.003f * i, 0.0f, f.glove);
        const handmag::Result r = handmag::Update(f);
        out = r.pulledOut;
        if (out)
            freeAt = 0.003f * i;
        else if (r.mag) {
            most = std::max(most, Lean(r));
            rocked = rocked || Lean(r) > 5.0f * kDegree;
        }
    }
    char what[300];
    std::snprintf(what, sizeof(what), "the %s hand on the seated magazine: taken %d, rocked off its hook %d (%.1f degrees at most), free %.0f mm down (a little over 5 "
                                      "cm, as every AK's)",
                  kSide[side], grabbed, rocked, most / kDegree, freeAt * 1000.0f);
    Check(grabbed && out && rocked && freeAt >= 0.05f && freeAt < 0.07f, "B1", what);
}

void B2(int side) {
    Reset(side);
    handmag::Frame f = Base(side);
    f.wellEmpty = true;
    handmag::Update(f);
    GloveMoved(side, 0.0f, -0.25f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    f.shoulder = true;
    const bool took = handmag::Update(f).took;
    f.shoulder = false;
    for (int i = 0; i < 4; ++i)
        handmag::Update(f);
    GloveMoved(side, 0.0f, -0.07f + kMag.mouth, 0.0f, f.glove);
    bool seated = false;
    for (int i = 0; i < 40 && !seated; ++i)
        seated = handmag::Update(f).seated;
    char what[300];
    std::snprintf(what, sizeof(what), "a fresh one (%s hand) from the belly, held 7 cm under the empty well: taken %d, home by itself (hooked, rocked in) %d", kSide[side],
                  took, seated);
    Check(took && seated, "B2", what);
}

struct Knock {
    bool flicked = false, touched = false;
};
Knock Sweep(int side, float speed) {
    Reset(side);
    handmag::Frame f = Base(side);
    handmag::Update(f);
    float z = -0.12f - (kMag.hook[2] - kMag.back[1][1]);
    const float y = kMag.mouth - 0.06f - (kMag.hook[1] - kMag.top[1]);
    GloveMoved(side, 0.0f, y, z, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    f.shoulder = true;
    handmag::Update(f);
    f.shoulder = false;
    for (int i = 0; i < 12; ++i)
        handmag::Update(f);
    Knock k;
    for (int i = 0; i < 400 && z < 0.10f && !k.flicked; ++i) {
        z += speed * kDt;
        GloveMoved(side, 0.0f, y, z, f.glove);
        const handmag::Result r = handmag::Update(f);
        k.flicked = r.flicked;
        k.touched = k.touched || r.touched;
    }
    return k;
}
void B3(int side) {
    const Knock fast = Sweep(side, 2.0f), slow = Sweep(side, 0.4f);
    char what[300];
    std::snprintf(what, sizeof(what), "a fresh one (%s hand) swept into the seated one: at 2 m/s knocked out %d (the Afghan flick: no button); at 0.4 m/s only touched %d, "
                                      "stays in %d",
                  kSide[side], fast.flicked, slow.touched, !slow.flicked);
    Check(fast.flicked && slow.touched && !slow.flicked && !kMag.noKnock, "B3", what);
}

void B4(int side) {
    // X (input.cpp: a button gun's magazine dropped only where HeldMagGun's gun has a button): this one has none, so X is the game's own reload, held.
    Reset(side);
    handmag::Frame f = Base(side);
    GloveMoved(side, 0.0f, 0.0f, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool grabbed = handmag::Update(f).grabbed;
    for (int i = 1; i <= 4; ++i) {
        GloveMoved(side, 0.0f, -0.003f * i, 0.0f, f.glove);
        handmag::Update(f);
    }
    const bool holding = handmag::BusySide() == side;
    char what[300];
    std::snprintf(what, sizeof(what), "the %s hand drawing the seated magazine (taken %d, on it %d): no magazine button %d (X: the game's own reload, held), its back edge "
                                      "what a fresh one strikes (noKnock %d)",
                  kSide[side], grabbed, holding, !kMag.button, kMag.noKnock);
    Check(grabbed && holding && !kMag.button && !kMag.noKnock, "B4", what);
}

struct Rack {
    bool taken = false, let = false, charged = false, home = false;
    float back = 0.0f, swing = 0.0f, swungIn = 0.0f;
    int swungAt = -1;
};
// The handle on top taken over the top (the hand's middle 3 cm out to the gun's left of its tip, a fist, the back of the hand up), drawn straight back
// 4 mm a frame, let go.
Rack DrawHandle(int side, int frames) {
    Reset(side);
    handmag::Frame f = Base(side);
    const float at[3] = {kKnob[0] + 0.03f, kKnob[1], kKnob[2]};
    GloveAtKnob(side, at, f.glove);
    handmag::Update(f);
    f.trigger = 1.0f;
    Rack k;
    handmag::Result r = handmag::Update(f);
    k.taken = r.leverTaken;
    k.swing = r.leverSwing;
    if (k.swing >= kHandleSwing - 1e-4f)
        k.swungAt = 0;
    for (int i = 1; i <= frames; ++i) {
        const float back[3] = {at[0], at[1], at[2] - 0.004f * i};
        GloveAtKnob(side, back, f.glove);
        r = handmag::Update(f);
        k.back = r.leverBack;
        k.swing = std::max(k.swing, r.leverSwing);
        if (k.swungAt < 0 && r.leverSwing >= kHandleSwing - 1e-4f)
            k.swungAt = i;
    }
    f.trigger = 0.0f;
    r = handmag::Update(f);
    k.let = r.leverLet, k.charged = r.charged;
    float last = r.leverBack, swing = r.leverSwing;
    for (int i = 0; i < 24; ++i) {
        const handmag::Result h = handmag::Update(f);
        last = h.leverBack, swing = h.leverSwing;
    }
    k.home = last == 0.0f;
    k.swungIn = swing;
    return k;
}
void B5(int side) {
    const Rack all = DrawHandle(side, 30), short9 = DrawHandle(side, 9), past15 = DrawHandle(side, 15);
    char what[500];
    std::snprintf(what, sizeof(what), "the %s hand's trigger at the handle's tip on top: taken %d, swung out %.1f degrees (the rows' %.0f) by frame %d (0.1 s: 7 wanted), "
                                      "drawn %.1f mm (its travel %.1f), let go: a round chambered %d, the handle home %d and swung in (%.1f degrees) %d; drawn %.0f mm: "
                                      "none %d; drawn %.0f mm (past half): one %d",
                  kSide[side], all.taken, all.swing / kDegree, kHandleSwing / kDegree, all.swungAt, all.back * 1000.0f, kHandleTravel * 1000.0f,
                  all.let && all.charged, all.home, all.swungIn / kDegree, all.swungIn <= 0.01f, short9.back * 1000.0f, short9.let && !short9.charged,
                  past15.back * 1000.0f, past15.let && past15.charged);
    Check(all.taken && Near(all.swing, kHandleSwing, 1e-4f) && all.swungAt >= 0 && all.swungAt <= 7 && Near(all.back, kHandleTravel, 0.002f) && all.let &&
              all.charged && all.home && all.swungIn <= 0.01f && short9.taken && short9.let && !short9.charged && past15.taken && past15.let && past15.charged &&
              short9.back < kHandleTravel * 0.5f && past15.back > kHandleTravel * 0.5f,
          "B5", what);
}

void B7() {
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
    Check(Near(lg[0] - middle, middle - rg[0], 0.002f) && Near(lg[1], rg[1], 0.002f) && Near(lg[2], rg[2], 0.002f), "B7", what);
}

// ---------------------------------------------------------------- S: the sources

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
    const bool row = Has(skin, "#include \"g36crows.h\"") &&
                     Has(skin, "{g36crows::kBody, g36crows::kFrameBone, g36crows::kUp, {g36crows::kSights[0], g36crows::kSights[1], g36crows::kSights[2]},") &&
                     Has(skin, "{g36crows::kMuzzle[0], g36crows::kMuzzle[1], g36crows::kMuzzle[2]}, {g36crows::kPort[0], g36crows::kPort[1], g36crows::kPort[2]},") &&
                     Has(skin, "{g36crows::kRightPalm[0], g36crows::kRightPalm[1], g36crows::kRightPalm[2]},") &&
                     Has(skin, "{g36crows::kLeftPalm[0], g36crows::kLeftPalm[1], g36crows::kLeftPalm[2]}, &kG36cBones, g36crows::kDepth, g36crows::kSpreadRow,") &&
                     Has(skin, "g36crows::kShape, g36crows::kBodyStart, -1, 0, g36crows::kRight, !g36crows::kPalmsMeasured, !g36crows::kEyeMeasured, kOptInG36c,") &&
                     Has(skin, "     !g36crows::kReloadMeasured},");
    const bool bones = Has(skin, "constexpr HeldMagBones kG36cBones{.gun = &g36crows::kMag, .colour = g36crows::kMagBone, .spareColour = -1,") &&
                       Has(skin, ".rounds = 0, .depth = {g36crows::kMagBone, g36crows::kDepthRounds},") &&
                       Has(skin, ".spareDepth = -1, .lever = g36crows::kHandleBone,") &&
                       Has(skin, ".boxMax = {g36crows::kBoxMax[0], g36crows::kBoxMax[1], g36crows::kBoxMax[2]}, .reloadDoc = g36crows::kReloadDoc,") &&
                       Has(skin, ".leverAlso = g36crows::kCarrierBone, .leverFromRest = true,") &&
                       Has(skin, ".leverRest = {g36crows::kHandleRest[0], g36crows::kHandleRest[1], g36crows::kHandleRest[2]},") &&
                       Has(skin, ".leverAlsoRest = {g36crows::kCarrierRest[0], g36crows::kCarrierRest[1], g36crows::kCarrierRest[2]}};");
    // DrawHeldPart: the carrier drawn back with the handle (never swung), both from their rests on the pass's frame bone, only where a row asks.
    const bool also = Has(skin, "    int leverAlso = -1, leverAlsoDepth = -1;") && Has(skin, "    bool leverFromRest = false;") &&
                      Has(skin, "const int also = mag->leverAlso < 0 ? -1 : depth && mag->leverAlsoDepth >= 0 ? mag->leverAlsoDepth : mag->leverAlso;") &&
                      Has(skin, "if (mag->leverFromRest) {") &&
                      Has(skin, "PullLever(bones + also * 12, *mag->gun, 0.0f, 0.0f, t.heldLeverBack, t.launcherPose);");
    const bool sites[9] = {
        // Its default in one place (the review of 2026-12-09, as asvaltest A7 holds the AS Val's): g36crows::kOnByDefault where g_g36c starts, where it goes
        // back with no weapon.txt and what a read with no line takes, none of them a bare true, false, 1 or 0.
        Has(skin, "std::atomic<bool> g_g36c{g36crows::kOnByDefault};") && !Has(skin, "g_g36c{true}") && !Has(skin, "g_g36c{false}"),
        Has(skin, "g_g36c.store(g36crows::kOnByDefault, std::memory_order_relaxed);") && !Has(skin, "g_g36c.store(true") && !Has(skin, "g_g36c.store(false"),
        Has(skin, "    int g36c = g36crows::kOnByDefault ? 1 : 0;") && !Has(skin, "int g36c = 1;") && !Has(skin, "int g36c = 0;"),
        Has(skin, "if (const char* gw = weaponwords::WordAt(line, \"g36c\")) {"),
        Has(skin, "if (g_g36c.exchange(g36c != 0) != (g36c != 0)) {") &&
            Has(skin, "(g36c != 0) == g36crows::kOnByDefault ? (g36c ? \", the default\" : \", or no line: the default\") : \"\";") &&
            Has(skin, "Log(\"Held gun: the G36C held and worked by the mod (weapon.txt g36c 1%s: its hold,") &&
            Has(skin, "Log(\"Held gun: the G36C the game's own, as before it (its hold and its reload: weapon.txt g36c 0%s)\", byDefault);") &&
            !Has(skin, "weapon.txt g36c 1, the default"),
        Has(skin, "constexpr int kOptInF2000 = kOptInAsVal + 1, kOptInG36c = kOptInF2000 + 1, kOptInSg553 = kOptInG36c + 1, kOptInMp7 = kOptInSg553 + 1,"),
        Has(skin, "case kOptInG36c:\n        return g_g36c.load(std::memory_order_relaxed);"),
        Has(skin, "!g36crows::kEyeMeasured, kOptInG36c,"),
        Has(skin, "{kOptInG36c, g36crows::kBody, g36crows::kEyeMeasured, g36crows::kReloadMeasured},"),
    };
    int site = 0;
    for (bool s : sites)
        site += s;
    const bool parts = Has(skin, "{g36crows::kBody, g36crows::kDotsCount, g36crows::kDotsStart},") && Has(skin, "{g36crows::kBody, g36crows::kEyeZ, g36crows::kRearZ},");
    const bool spread = Has(skin, "g36crows::kSpeed},  // the G36C (g36crows::kSpreadRow)") && Has(skin, "\"g36crows.h's spread row is the G36C's\"") &&
                        Has(skin, "sg553rows::kSpreadRow + 1 == mp7rows::kSpreadRow && mp7rows::kSpreadRow + 1 == g36crows::kSpreadRow &&");
    const std::string speeds = Function(skin, "bool IsBulletSpeed(float v) {");
    const bool listed = Has(speeds, "500.0f") && !Has(speeds, "420.0f");
    char what[700];
    std::snprintf(what, sizeof(what), "skin.cpp: its kHeldKinds row of its header's constants %d, its HeldMagBones with the carrier drawn with the handle from their "
                                      "rests %d, DrawHeldPart's second bone %d, the word's nine sites (its default g36crows::kOnByDefault, %s, in the flag, its reset "
                                      "and a read with no line, never a bare value; its change line's \"the default\" by it) %d of 9, kHeldParts' dots row and its "
                                      "kHeldEyes row %d, its scatter row and both asserts (the chain after the MP7's) %d, IsBulletSpeed's 500 (the G3A3's) and never "
                                      "420 %d",
                  row, bones, also, g36crows::kOnByDefault ? "on" : "off", site, parts, spread, listed);
    Check(row && bones && also && site == 9 && parts && spread && listed, "S1", what);
}

void S2(const std::string& src) {
    const std::string tools = src + "\\..\\tools";
    const bool name = std::strcmp(gunprofile::NameOf("g36c"), "G36C") == 0 && gunprofile::RowOf("g36c") == gunprofile::RowOf("mp7") + 1;
    const shaperecipes::Recipe* recipe = shaperecipes::Find("g36c");
    const bool shape = recipe && recipe->frameBone == kFrameBone && std::strcmp(recipe->leaveOut, "2,3,4") == 0 && recipe->drawCount == 1 &&
                       recipe->draws[0].count == kBody && recipe->draws[0].start == kBodyStart && recipe->draws[0].ibBytes == kIndexBytes &&
                       recipe->draws[0].vbBytes == kVertexBytes && recipe->draws[0].bones == 5 && recipe->draws[0].restCount == 1 &&
                       recipe->draws[0].rest[0].bone == kTriggerBone && recipe->draws[0].rest[0].at[0] == kTriggerRest[0] &&
                       recipe->draws[0].rest[0].at[1] == kTriggerRest[1] && recipe->draws[0].rest[0].at[2] == kTriggerRest[2];
    const gunbodies::Body* body = gunbodies::For("g36c");
    const bool fitted = body && body->spec && body->spec->capacity == 30 && body->spec->massRound == 0.0123f && body->spec->massEmpty == 2.8f &&
                        Near(body->hullMax[2], kMuzzle[2], 0.001f) && body->spec->hullPoints > 8;
    const bool sound = magsound::Of("g36c") == magsound::Stuff::kPlastic;
    const recoilguns::Row* r = RecoilRow();
    const bool recoil = r && r->body == kBody && r->shape && std::strcmp(r->shape, "g36c") == 0 && r->kind == recoil::Kind::kRifle && r->magazine == 31 &&
                        r->speed == kSpeed && Near(r->kick.back.peak, kKickBackCm / 100.0f, 1e-6f) && Near(r->kick.heldShare, kHeldBackCm / kKickBackCm, 0.01f);
    const std::string loose = ReadText(src + "\\loose.cpp"), casings = ReadText(src + "\\casings.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv"),
                      sounds = ReadText(tools + "\\gamesounds.cpp"), holdpic = ReadText(tools + "\\holdpic.cpp"), fit = ReadText(tools + "\\gunbodyfit.cpp"),
                      input = ReadText(src + "\\input.cpp");
    if (loose.empty() || casings.empty() || kick.empty() || sounds.empty() || holdpic.empty() || fit.empty() || input.empty()) {
        Skip("S2", "the sources not all there (" + src + ", " + tools + ")");
        return;
    }
    char want[400];
    std::snprintf(want, sizeof(want), "{\"g36c\", {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, 0.026f, 0.0095f, 0.127f, 0.0123f, 30, 1.15f},", kBoxMin[0], kBoxMin[1],
                  kBoxMin[2], kBoxMax[0], kBoxMax[1], kBoxMax[2]);
    const bool looseRow = Has(loose, want);
    std::snprintf(want, sizeof(want), "{\"g36c\", casings::k556, {%.3ff, %.3ff, %.3ff}, {%.1ff, %.1ff, %.1ff}, {%.1ff, %.1ff, %.1ff},", kPort[0], kPort[1], kPort[2],
                  kPortTurn[0], kPortTurn[1], kPortTurn[2], kPortZoomTurn[0], kPortZoomTurn[1], kPortZoomTurn[2]);
    const bool casing = Has(casings, want);
    std::snprintf(want, sizeof(want), "G36C\tweapons/g36c/g36c\trifle\t%u\tg36c\trecorded\t%.2f\t%d\t%.2f\t%d\t-\t0\tauto\t0.9\t0.25\t0.1\t1\t0\t%.2f\t-\t", kBody,
                  kKickBackCm, kKickBackMs, kKickRiseDeg, kKickRiseMs, kHeldBackCm);
    const bool kickLine = Has(kick, want);
    // gamesounds: its alias, its four cuts at g36crows.h's times on the wave the other guns borrow their lever from.
    bool cuts = Has(sounds, "{\"G36C\", {\"g36c\"}},") && Has(sounds, "static const char* const kG36Long = \"g36c/g36c_reload_long_wave\";");
    const struct {
        const char* clip;
        double from, to;
    } clips[] = {{"mag_out", kMagOutFrom, kMagOutTo}, {"mag_in", kMagInFrom, kMagInTo}, {"lever", kLeverFrom, kLeverTo}, {"bolt", kBoltFrom, kBoltTo}};
    for (const auto& c : clips) {
        std::snprintf(want, sizeof(want), "{\"%s\", \"g36c\", kG36Long, %.3f, %.3f, ", c.clip, c.from, c.to);
        cuts = cuts && Has(sounds, want);
    }
    std::snprintf(want, sizeof(want), "{\"g36c\", \"G36C_partial_gloves.bin\", %u, %u, \"mesh_21105_0_\", %d, {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, false},",
                  kBody, kBodyStart, kFrameBone, kRightPalm[0], kRightPalm[1], kRightPalm[2], kLeftPalm[0], kLeftPalm[1], kLeftPalm[2]);
    const bool hold = Has(holdpic, want);
    const bool fitRows = Has(fit, "{\"g36c\", \"G36C\", \"G36c\", 21105, 0, 0, 0, 1u << 2 | 1u << 3 | 1u << 4, 2.8f, 0.0123f, 30, 1.0f, kPolymer, false, {}, {}, {}},");
    const bool x = Has(input, "if (const handmag::Gun* gun = skin::HeldMagGun(); gun && gun->button) {");
    char what[800];
    std::snprintf(what, sizeof(what), "gunprofile's name after the MP7's %d; its shape's recipe (frame 0, 2 3 4 left out, the buffer's counts, its trigger's rest) %d; its "
                                      "loose body (30 of 12.3 g, 2.8 kg, the hull to its muzzle) %d; its magazine polymer %d; recoilguns.h's row %d; loose.cpp's row %d, "
                                      "casings.cpp's %d, kick.tsv's line %d; gamesounds' alias and four cuts %d; holdpic's row %d, gunbodyfit's %d; input.cpp's X for "
                                      "button guns alone %d",
                  name, shape, fitted, sound, recoil, looseRow, casing, kickLine, cuts, hold, fitRows, x);
    Check(name && shape && fitted && sound && recoil && looseRow && casing && kickLine && cuts && hold && fitRows && x, "S2", what);
}

// ---------------------------------------------------------------- --rest

int WriteRest(const std::string& dir) {
    float rests[6][12];
    Rests(rests);
    auto put = [&](unsigned count, unsigned start, std::initializer_list<int> entries) {
        // gamesounds --mesh's palette file: 1024 floats, each entry a 3x4 (the identity past the draw's own).
        std::vector<float> palette(1024, 0.0f);
        const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        for (size_t b = 0; b < palette.size() / 12; ++b)
            std::memcpy(&palette[b * 12], identity, sizeof(identity));
        size_t b = 0;
        for (int e : entries)
            std::memcpy(&palette[b++ * 12], rests[e], sizeof(rests[e]));
        const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
        if (!Exists(stem + "vb0.bin")) {
            std::printf("g36ctest --rest: no dump %u/%u in %s (%s, then copy it there)\n", count, start, dir.c_str(), kMakeMesh);
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("g36ctest --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    const bool ok = put(kBody, kBodyStart, {kFrameBone, kTriggerBone, kHandleBone, kCarrierBone, kMagBone}) &&
                    put(kDepth, kDepth, {kFrameBone, kTriggerBone, kHandleBone, kCarrierBone, kMagBone, kDepthRounds}) &&
                    put(kRoundsCount, kRoundsStart, {kDepthRounds}) && put(kDotsCount, kDotsStart, {kFrameBone});
    return ok ? 0 : 1;
}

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
    std::printf("The G36C as a held gun (offline): the recordings and dumps in %s, the sources in %s\n", dir.c_str(), src.c_str());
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
    B7();
    S1(src);
    S2(src);
    return Totals("g36ctest");
}
