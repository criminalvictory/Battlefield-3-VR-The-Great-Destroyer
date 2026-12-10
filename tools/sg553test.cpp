// The SG 553 (Comrades' street, the police's and the GIGN's drops; The Great Destroyer's forced kit) as a held gun, without the game: its rows
// (src/sg553rows.h) against the game's own hands, reloads and kick in its recordings, its own mesh and irons, its magazine, its bolt release and its
// handle by either hand through the very modules hands.cpp runs (src/handmag.cpp, src/reload.cpp's Slapped), and the places in the sources that carry it
// (docs/research/street-guns.md). The street guns' template (tools/f2000test.cpp, tools/streetrec.h), the gun one GunSpec. Each check prints PASS or
// FAIL, SKIP with the command that makes what it reads, or UNPROVEN (what only the game in play proves); then the totals. The exit code is the number
// failed. Reads only (but --rest).
//   T1  every fitted table of the gun (its magazine's hold and fingers, its knob's over and under): each turn's determinant within 0.001 of 1
//       (bareholdtest h9a's rule), the holds rigid
//   T2  the rows themselves: its magazine's block every named place, its back edges in order, its own fitted hands; the AK family's block with a bolt
//       catch (no button, a fresh one knocks it out, rocked in its 33 degrees, not straight, no way, no kick of its lever: the game never moves its
//       handle), its release on the gun's left above the back of the well (not above the trigger); its sights along z at the muzzle's distance; what's
//       measured (palms, kick, reload) and what isn't (the zoomed eye, the handle's travel); its waves' clips in order inside the long wave, the
//       recording's moments in them; its spread row after the F2000's, 430 m/s, "sg553", its draws' sizes
//   R1  the palms: Dima's gloves (entry 4 the left palm, 7 the right hand's root, skin.cpp's palm points) on the frame entry, the median of the still
//       frames before the first shot in both recordings (build\survey\SG553LB_partial.bin, SG553LB_empty.bin): spread 0.5 mm or less, the rows' within
//       1 mm; the same read on every other entry of the body more than 5 mm off
//   R2  the frame rigid, the magazine in its windows: every entry's rest on the frame (the still frames' medians) the rows' to 0.1 mm and 0.01 degrees,
//       the rounds' too; every entry still (1 mm, 0.2 degrees) but in its own windows and the trigger while firing: the magazine 4.516-5.828 s (50.0 cm
//       at its furthest, at 4.969) in the part-used reload, 4.594-5.828 (50.3 cm, at 4.953) and 8.219-9.547 (50.0 cm) in the empty one's two (the
//       critic's 7th: its second, tactical reload), each within 50 ms and 5 mm; the handle NEVER off its rest (the critic's 9th)
//   R3  the kick: the first round on the frame (SG553LB_partial: against the frame before the count drops, cut at the second round's count, 78 ms on)
//       the rows' (kick.tsv's) 1.73 cm at 62 ms and 1.82 degrees at 62 ms, to 0.05 and 16 ms; held fire in SG553LB_empty 3.02 cm to 0.05, its own
//       first round 1.84 cm at 47 ms and 1.98 degrees at 63 ms (the critic's 6th) to 0.05 and 16 ms, its 31 rounds
//   R4  the counts: the part-used reload full again at 31 (recoilguns.h's magazine) at 5.766 s; the empty one 30 (none chambered by the game's count)
//       at 6.203, then 31 after the second reload at 9.485; each within 16 ms, nothing else rising
//   R5  the release: the game's own left palm in SG553LB_empty.bin as its empty reload slaps it (6.391 to 6.453 s) at the rows' release, to 5 mm
//   M1  the draws: the "skeleton" lines of the game's files' dumps (build\gamemesh\sg553lb_1p_mesh\: the body 4 7 3 1, the depth pass the body's four
//       and the rounds' 8, the rounds 8), the frame entry the one with the most of the body's vertices, the buffers' sizes the rows', its irons' three
//       draws (sg553lb_sights_1p_mesh\); in both recordings the depth pass's entries the body's and the rounds' every frame
//   D1  tools/dimagloves.h's converter on both recordings (build\survey\SG553LB_*_gloves.bin): every record kept byte for byte, one Marines' gloves'
//       record after each of Dima's, its entries 1 and 37 Dima's 4 and 7 bit for bit, the palms read from them R1's to 0.01 mm
//   M2  the mesh posed at the rows' rests: the magazine's own box the rows' to 1 mm, its top and grab on it, its back edges its slices' (to 2 mm), its
//       hook within 2 cm of its top's front corner; the muzzle the frame's furthest (to 1 mm), its height and side the flash hider's middle; the port
//       inside the frame's outline, on its right; the knob the middle of the handle's vertices out of the gun's right (to 1 mm); the release 1 to 3.5
//       cm out from the receiver's left side there (a palm on it)
//   M3  its irons' line: the front dot's hexagon and the rear U notch's middle height give the rows' line (to 1 mm), or it's UNPROVEN, never a
//       failure; the game's zoomed eye on it UNPROVEN till the runbook's Z1 (kEyeMeasured false: no kHeldEyes row)
//   B1  either hand: the seated magazine taken by its fitted hold, rocked off its hook, free a little over 5 cm down
//   B2  either hand: a fresh one from the belly near the empty well goes home by itself
//   B3  either hand: a fresh one swept into the seated one at 2 m/s knocks it out (the Afghan flick); at 0.4 m/s it only touches
//   B4  either hand: X does nothing to it (no button: the game's own reload, held); its back edges what a fresh one strikes
//   B5  the release by either hand (reload.cpp's Slapped, as hands.cpp calls it with the gun's release): a glove arriving on it, on the gun's left,
//       slaps it; the same glove staying there doesn't again; a touch on the gun's right, or a hand hovering by it with the shape loaded, doesn't;
//       without the shape a quick hand by it does, a slow one doesn't
//   B6  either hand: the knob on the gun's right by the trigger: taken, drawn its whole travel (8 cm, the mesh's: flagged), let go: a round chambered;
//       drawn 3.6 cm (under half): none; 4.8 cm (past half): one
//   B7  the right's hold on the magazine the left's mirrored about its middle
//   U1  the fitted hand on the knob from below (magfit "under ... palm 7") against the gun's mesh at its rows' rests (build\mesh_17937_0_*, sg553test
//       --rest) and the gloves' dump (build\mesh_13755_15051_*), as asvaltest A10 measures the AS Val's (tools/streetunder.h: the gun less its
//       handle's bone with what lies between its sides counted as in it, and the handle's bone alone; 2 mm cells): its palm -2 to 8 mm off the gun or
//       its knob, the index's tip on the knob (3 mm off at most, within 2 cm of its middle), no part more than 4 mm in (the review of 2026-12-09: the
//       first fit's palm stood 18.4 mm off)
//   S1  skin.cpp: the row of its header's constants (its reload's note), its HeldMagBones, the word's nine sites (its default sg553rows::kOnByDefault
//       in the flag, its reset with no weapon.txt and a read with no line, none a bare true, false, 1 or 0, and its change line saying "the default"
//       by it), kStreetGuns' row, kHeldParts' three irons rows, no kHeldEyes row, its scatter row and both asserts (the chain after the F2000's),
//       IsBulletSpeed's 430 and never 420
//   S2  the other tables: gunprofile's name (after the F2000's), shaperecipes::Find("sg553"), gunbodies::For("sg553") and its irons, loose.cpp's and
//       casings.cpp's rows, magsound (polymer), kick.tsv's line and recoilguns.h's row, gamesounds' alias, wave and three cuts at sg553rows.h's times
//       (no lever clip), holdpic's and gunbodyfit's rows, bulletspeedtest's 430, input.cpp's X (the button guns' only)
// The heldmagtest, otherhandtest, leverfingerstest, stretchtest and magseattest rows run its magazine and handle through the module too; seatresttest
// replays its recordings' seats; loosetest drops its magazine; learntest and profiletest hold its palms; dimaarmstest keeps its draws out of Dima's.
// Usage: sg553test [build folder [src folder]]   (the recordings' and dumps' folder: build by default; the sources: this program's ..\src by default)
//        sg553test --rest <folder>               (writes the SG 553 dumps' palettes at its rows' rests: gamesounds --mesh writes each bone as the identity)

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

#include "../src/f2000rows.h"
#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/handmag.h"
#include "../src/magsound.h"
#include "../src/recoilguns.h"
#include "../src/reload.h"
#include "../src/sg553rows.h"
#include "../src/shaperecipes.h"
#include "streetrec.h"
#include "streetunder.h"

// ---- reload.cpp's calls into the game, stubbed (only its Slapped is run here: none of these is reached by it) ----
namespace skin {
bool RifleInHand() {
    return false;
}
bool HeldGunInHand() {
    return true;
}
bool MagazineOut() {
    return false;
}
}  // namespace skin
namespace ammo {
bool Get(int&, int&) {
    return false;
}
}  // namespace ammo
namespace effects {
ULONGLONG LastShot() {
    return 0;
}
}  // namespace effects
namespace sounds {
void Play(const char*, float) {}
}  // namespace sounds
namespace logx {
void Write(const char*, ...) {}
}  // namespace logx

namespace {

using namespace streetrec;
using namespace sg553rows;

const char* const kEntryNames[] = {"the handle", "the magazine", "the trigger", "the frame"};
// Its empty recording's own first round (the critic's 6th: SG553LB_empty.bin, against the frame before its count first drops, cut at its second round's
// count 79 ms on): not the rows' (the part-used reload's), held to its own.
constexpr float kEmptyBackCm = 1.84f, kEmptyRiseDeg = 1.98f;
constexpr int kEmptyBackMs = 47, kEmptyRiseMs = 63;
constexpr int kSecondRoundMs = 78;  // SG553LB_partial.bin: the second round's count this long after the first's (700 a minute, at 64 frames a second)
// The gun as its recordings show it (2026-12-09, Comrades' first checkpoint, nobody in the headset; sg553rows.h's moments where it has them): the
// magazine's windows and furthest, and the count's rises. Its handle has no window: the game never moves it.
GunSpec Spec() {
    GunSpec g{};
    g.name = "SG 553";
    g.recordings[0] = "SG553LB_partial", g.recordings[1] = "SG553LB_empty";
    g.body = kBody, g.bodyStart = kBodyStart, g.bodyEntries = 4, g.frame = kFrameBone;
    g.depth = kDepth, g.depthEntries = 5;
    g.rounds = kRoundsCount, g.roundsStart = kRoundsStart, g.depthRounds = kDepthRounds;
    g.entryNames = kEntryNames;
    g.physics = {};
    g.trigger = kTriggerBone;
    g.windows = {{0, kMagBone, static_cast<int>(kOutFrom * 1000 + 0.5), static_cast<int>(kInHome * 1000 + 0.5), 0.500f},
                 {1, kMagBone, static_cast<int>(kEmptyOutFrom * 1000 + 0.5), 5828, 0.503f},
                 {1, kMagBone, kSecondFromMs, kSecondToMs, 0.500f}};
    g.rises = {{0, 31, 5766}, {1, 30, 6203}, {1, 31, 9485}};
    return g;
}
const char* kMakeRecordings = "the main session's allrec over the SG 553's reloads in Comrades, 2026-12-09: copy build\\survey\\SG553LB_partial.bin and "
                              "SG553LB_empty.bin from the main checkout's build\\survey (docs/research/street-guns.md)";
const recoilguns::Row* RecoilRow() {
    for (const recoilguns::Row& r : recoilguns::kRows)
        if (std::strcmp(r.name, "SG 553") == 0)
            return &r;
    return nullptr;
}
// Its bones' rests on the frame as 3x4s, by palette entry (the depth pass's: the rounds 5th), every one unturned.
void Rests(float out[5][12]) {
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int e = 0; e < 5; ++e)
        std::memcpy(out[e], identity, sizeof(identity));
    const std::pair<int, const float*> places[] = {
        {kHandleBone, kHandleRest}, {kMagBone, kMagRest}, {kTriggerBone, kTriggerRest}, {kDepthRounds, kRoundsRest}};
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
        {"kSg553Hold", magposes::kSg553Hold, 1, true},
        {"kSg553LeverHold", magposes::kSg553LeverHold, 1, true},
        {"kSg553LeverUnderHold", magposes::kSg553LeverUnderHold, 1, true},
        {"kSg553Fingers", magposes::kSg553Fingers[0], handpose::kBones, false},
        {"kSg553LeverFingers", magposes::kSg553LeverFingers[0], handpose::kBones, false},
        {"kSg553LeverUnderFingers", magposes::kSg553LeverUnderFingers[0], handpose::kBones, false},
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
    const bool places = same(g.top, kTop) && same(g.grab, kGrab) && same(g.paddle, kRelease) && same(g.hook, kHook) && same(g.lever, kKnob) &&
                        g.leverTravel == kHandleTravel && g.mouth == kMouth && g.handOffset[0] == 0.0f && g.handOffset[1] == 0.0f &&
                        g.handOffset[2] == 0.0f && kGrab[1] < kTop[1] && kHook[1] < kTop[1] && kHook[2] > kTop[2] && kRelease[2] < kTop[2] &&
                        kLowestLip < kTop[1] && kBase[1] < kGrab[1];
    bool back = true;
    for (int i = 0; i < 3; ++i)
        back = back && g.back[i][0] == kBack[i][0] && g.back[i][1] == kBack[i][1];
    back = back && kBack[0][0] > kBack[1][0] && kBack[1][0] > kBack[2][0] && kBack[0][0] == kLowestLip && kBase[1] == kBack[2][0] &&
           std::fabs(kBase[2] - kBack[2][1]) < 0.001f && kBase[0] == kTop[0];
    const bool hands = g.hold == magposes::kSg553Hold && g.fingers == magposes::kSg553Fingers && g.leverHold == magposes::kSg553LeverHold &&
                       g.leverFingers == magposes::kSg553LeverFingers && g.leverUnderHold == magposes::kSg553LeverUnderHold &&
                       g.leverUnderFingers == magposes::kSg553LeverUnderFingers && kReloadMeasured;
    const bool ak = !g.button && !g.noKnock && g.boltCatch && !g.straight && std::fabs(g.rockIn - kRockInDegrees * kDegree) < 1e-6f && g.kickLever == 0.0f &&
                    g.belt == nullptr && g.leverNotch == 0.0f && g.leverSwing == 0.0f && !g.wide && g.way == nullptr;
    // Its release: the gun's, on its left (reload.cpp's kSlapSide 5 mm), above the back of the well (within 1 cm of the magazine's back edge's z at
    // the receiver's underside, above that underside), 15 cm and more ahead of the trigger (the critic's 9th: never "above the trigger guard").
    const bool release = same(g.release, kBoltRelease) && kBoltRelease[0] > 0.005f && std::fabs(kBoltRelease[2] - kBack[0][1]) < 0.01f &&
                         kBoltRelease[1] > kLowestLip && kBoltRelease[2] - kTriggerRest[2] > 0.15f;
    // Its sights: along z (level: up 0, right 0), at the muzzle's distance and side; the rear notch and the front dot in order behind the muzzle.
    const bool sights = kUp == 0.0f && kRight == 0.0f && kSights[0] == kMuzzle[0] && kSights[2] == kMuzzle[2] && kRearNotchZ < kFrontDotZ &&
                        kFrontDotZ < kMuzzle[2] && kRearZ == kRearNotchZ && kDataFlash[2] < kMuzzle[2] && kDataFlash[1] == kMuzzle[1];
    const bool measured = kPalmsMeasured && !kEyeMeasured && kKickMeasured && kReloadMeasured && kEyeZ == 0.0f && !kHandleTravelMeasured;
    const bool waves = kMagOutFrom > 0.0 && kMagOutFrom < kMagOutTo && kMagOutTo < kMagInFrom && kMagInFrom < kMagInTo && kMagInTo < kBoltFrom &&
                       kBoltFrom < kBoltTo && kBoltTo < kLongWave && kShortWave < kLongWave;
    // The empty recording's moments in the long wave's clips (the wave kReloadStart ahead of the bones): the rock off by the magazine's, home in the
    // fresh one's, the slap in the bolt's (each to 50 ms).
    const double out = kEmptyOutFrom - kReloadStart, home = kEmptyHome - kReloadStart, slapFrom = kSlapFrom - kReloadStart, slapTo = kSlapTo - kReloadStart;
    const bool moments = out >= kMagOutFrom - 0.05 && out <= kMagOutTo && home >= kMagInFrom - 0.05 && home <= kMagInTo + 0.05 &&
                         slapFrom >= kBoltFrom - 0.05 && slapTo <= kBoltTo + 0.05 && kEmptyOutFrom < kEmptyOutFar && kEmptyOutFar < kEmptyHome &&
                         kEmptyHome < kSlapFrom && kSlapFrom < kSlapTo && kSecondFromMs < kSecondToMs;
    const bool reload = kOutFrom < kOutFar && kOutFar < kHookedFrom && kHookedFrom < kInHome;
    const bool rows = kSpreadRow == f2000rows::kSpreadRow + 1 && kSpeed == 430.0f && std::strcmp(kShape, "sg553") == 0 && kBody == 17937 && kDepth == 18249 &&
                      kRoundsStart == kBody && kIndexBytes == 2 * (kBody + kRoundsCount + kDepth) && kFrameBone == 3 && kMagBone == 1 &&
                      kHandleBone == 0 && kTriggerBone == 2 && kDepthRounds == 4 && kSightStart == 0 && kSightDotStart == kSightCount &&
                      kSightDepth == kSightCount + kSightDotCount && kSightIndexBytes == 2 * (kSightCount + kSightDotCount + kSightDepth);
    char what[900];
    std::snprintf(what, sizeof(what), "its magazine's block every named place %d, its back edges in order %d, its own fitted hands %d, the AK family's block with a bolt "
                                      "catch (no button, knocked out, rocked in %.0f degrees, no way, no kick of its lever) %d, its release on the left above the "
                                      "well's back %d; its sights along z at the muzzle %d; palms, kick and reload measured, the eye and the handle's travel not %d; "
                                      "the clips in order in the %.3f s wave %d, the empty reload's moments in them %d; the reload's %d; its draws, bones, spread row "
                                      "%zu (the F2000's + 1), 430 m/s, \"sg553\" %d",
                  places, back, hands, kRockInDegrees, ak, release, sights, measured, kLongWave, waves, moments, reload, kSpreadRow, rows);
    Check(places && back && hands && ak && release && sights && measured && waves && moments && reload && rows, "T2", what);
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
    float rows[5][12];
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
    // Every entry still but in its windows (the handle in none: the game never moves it).
    const int fireFrom = shots.empty() ? 0 : frames[body[shots.front()]].ms - 50, fireTo = shots.empty() ? 0 : frames[body[shots.back()]].ms + 150;
    std::vector<bool> matched(g.windows.size(), false);
    int stray = 0, handleMoves = 0;
    std::string seen;
    int magFurthestMs = 0;
    for (int e = 0; e < g.bodyEntries; ++e) {
        if (e == g.frame)
            continue;
        const auto exempt = [&](int ms) { return e == g.trigger && ms >= fireFrom && ms <= fireTo; };
        for (const Stretch& s : Moves(frames, body, g, e, rest[e], exempt)) {
            char one[160];
            std::snprintf(one, sizeof(one), "%s%s %d-%d ms (%.1f mm at %d)", seen.empty() ? "" : "; ", g.entryNames[e], s.fromMs, s.toMs, s.furthest * 1000.0f,
                          s.furthestMs);
            seen += one;
            handleMoves += e == kHandleBone;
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
    const bool moments = std::abs(magFurthestMs - farMs) <= 16 && handleMoves == 0;
    char what[1200];
    std::snprintf(what, sizeof(what), "%s: every entry's rest on the frame the rows' (and the rounds') to %.3f mm and %.4f degrees (0.1, 0.01 wanted; the furthest: "
                                      "%s); the moves off it: %s; none outside its windows (%d), none of its windows missing (%d); the magazine furthest at the rows' "
                                      "%s (%d ms), the handle never off its rest (%d moves)",
                  g.recordings[rec], restOff * 1000.0f, restTurn / kDegree, worst, seen.empty() ? "none" : seen.c_str(), stray, missing,
                  rec == 0 ? "kOutFar" : "kEmptyOutFar", farMs, handleMoves);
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
                  rec == 0 ? "to 31 at 5.766 s, full" : "to 30 at 6.203 s, none chambered, then to 31 at 9.485", row ? row->magazine : -1);
    Check(ok, "R4", what);
}

// The game's own left palm as its empty reload slaps the release (on the frame, Dima's entry 4 with the palm point), against the rows' release: the palm
// rolls across it as it slaps (8 mm along x), so its stretch's middle is the place, and each frame of it near.
void R5(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g) {
    const int from = static_cast<int>(kSlapFrom * 1000 + 0.5), to = static_cast<int>(kSlapTo * 1000 + 0.5);
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f}, worst = 0.0f;
    int n = 0;
    for (size_t k : body) {
        const Frame& f = frames[k];
        if (f.ms < from || f.ms > to)
            continue;
        float right[3], left[3];
        if (!PalmsOn(f, g, kDima, g.frame, right, left))
            continue;
        for (int i = 0; i < 3; ++i)
            lo[i] = std::min(lo[i], left[i]), hi[i] = std::max(hi[i], left[i]);
        worst = std::max(worst, Distance(left, kBoltRelease));
        ++n;
    }
    const float middle[3] = {(lo[0] + hi[0]) * 0.5f, (lo[1] + hi[1]) * 0.5f, (lo[2] + hi[2]) * 0.5f};
    const float off = Distance(middle, kBoltRelease);
    char what[500];
    std::snprintf(what, sizeof(what), "%s: the game's left palm as its empty reload slaps the release (%d-%d ms, %d frames): x %.4f..%.4f, y %.4f..%.4f, z %.4f..%.4f, its "
                                      "middle (%.4f %.4f %.4f) %.1f mm from the rows' release (%.4f %.4f %.4f; 2 wanted), each frame within %.1f mm (6 wanted), on the "
                                      "gun's left %d",
                  g.recordings[1], from, to, n, lo[0], hi[0], lo[1], hi[1], lo[2], hi[2], middle[0], middle[1], middle[2], off * 1000.0f, kBoltRelease[0],
                  kBoltRelease[1], kBoltRelease[2], worst * 1000.0f, lo[0] > 0.005f);
    Check(n >= 3 && off <= 0.002f && worst <= 0.006f && lo[0] > 0.005f, "R5", what);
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
    std::snprintf(what, sizeof(what), "%s: %zu frames with the body; the depth pass in %ld, its four entries the body's and its 5th the rounds' (%ld frames with them) "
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

const char* kMakeMesh = "build\\gamesounds.exe --mesh weapons/sg553lb/sg553lb_1p_mesh --out build\\gamemesh\\sg553lb_1p_mesh";
const char* kMakeSights = "build\\gamesounds.exe --mesh weapons/sg553lb/sg553lb_sights_1p_mesh --out build\\gamemesh\\sg553lb_sights_1p_mesh";

void M1(const std::string& dir) {
    const std::string files = dir + "\\gamemesh\\sg553lb_1p_mesh\\", sights = dir + "\\gamemesh\\sg553lb_sights_1p_mesh\\";
    const std::string bodyDump = ReadFile(files + "mesh_17937_0_dump.txt"), depthDump = ReadFile(files + "mesh_18249_18249_dump.txt"),
                      roundsDump = ReadFile(files + "mesh_312_17937_dump.txt");
    if (bodyDump.empty() || depthDump.empty() || roundsDump.empty()) {
        Skip("M1", "no SG 553 dumps in " + files + " (" + kMakeMesh + ")");
        return;
    }
    const std::vector<int> body = Skeleton(bodyDump), depth = Skeleton(depthDump), rounds = Skeleton(roundsDump);
    const bool lines = body == std::vector<int>{4, 7, 3, 1} && depth.size() == 5 && std::equal(body.begin(), body.end(), depth.begin()) &&
                       rounds == std::vector<int>{8} && depth[kDepthRounds] == rounds[0] && depth[kFrameBone] == body[kFrameBone];
    const bool sizes = SizeOf(bodyDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(bodyDump, "vb 0") == static_cast<long>(kVertexBytes) &&
                       SizeOf(depthDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(roundsDump, "vb 0") == static_cast<long>(kVertexBytes);
    const Mesh m = LoadMesh(files + "mesh_17937_0_", kBody, kBodyStart);
    int per[8] = {};
    for (int b : m.bone)
        if (b >= 0 && b < 8)
            ++per[b];
    const int most = static_cast<int>(std::max_element(per, per + 4) - per);
    const std::string sightBody = ReadFile(sights + "mesh_5616_0_dump.txt"), sightDot = ReadFile(sights + "mesh_18_5616_dump.txt"),
                      sightDepth = ReadFile(sights + "mesh_5634_5634_dump.txt");
    const bool sightOk = !sightBody.empty() && !sightDot.empty() && !sightDepth.empty() && SizeOf(sightBody, "ib") == static_cast<long>(kSightIndexBytes) &&
                         SizeOf(sightBody, "vb 0") == static_cast<long>(kSightVertexBytes) && SizeOf(sightDot, "ib") == static_cast<long>(kSightIndexBytes);
    char what[700];
    std::snprintf(what, sizeof(what), "the skeleton lines (the body %d %d %d %d: Wep_Slide, Wep_Mag, Wep_Trigger, Wep_Root; the depth pass the body's and the rounds' "
                                      "%d) %d; the buffers %u and %u bytes %d; the body's vertices by entry %d %d %d %d, the most the frame's (%d) %d; its irons' three "
                                      "draws (%u/%u, %u/%u, %u/%u; %u and %u bytes) %d",
                  body.size() > 3 ? body[0] : -1, body.size() > 3 ? body[1] : -1, body.size() > 3 ? body[2] : -1, body.size() > 3 ? body[3] : -1,
                  rounds.empty() ? -1 : rounds[0], lines, kIndexBytes, kVertexBytes, sizes, per[0], per[1], per[2], per[3], kFrameBone, m.ok && most == kFrameBone,
                  kSightCount, kSightStart, kSightDotCount, kSightDotStart, kSightDepth, kSightDepth, kSightIndexBytes, kSightVertexBytes, sightOk);
    if (sightBody.empty())
        Skip("M1", std::string("no SG 553 irons dumps in ") + sights + " (" + kMakeSights + ")");
    Check(lines && sizes && m.ok && most == kFrameBone && (sightOk || sightBody.empty()), "M1", what);
}

void M2(const std::string& dir) {
    const std::string stem = dir + "\\gamemesh\\sg553lb_1p_mesh\\mesh_17937_0_";
    float rests[5][12];
    Rests(rests);
    const float* restOf[4] = {rests[0], rests[1], rests[2], rests[3]};
    const Mesh own = LoadMesh(stem, kBody, kBodyStart), m = LoadMesh(stem, kBody, kBodyStart, restOf, 4);
    if (!own.ok || !m.ok) {
        Skip("M2", "no SG 553 body dump " + stem + "* (" + kMakeMesh + ")");
        return;
    }
    // The magazine in its own vertices' space (HeldMagBones' box), and seated.
    const Box box = BoxOf(own, [](const float*, int b) { return b == kMagBone; });
    float boxOff = 0.0f;
    for (int i = 0; i < 3; ++i)
        boxOff = std::max({boxOff, std::fabs(box.lo[i] - kBoxMin[i]), std::fabs(box.hi[i] - kBoxMax[i])});
    const Box seated = BoxOf(m, [](const float*, int b) { return b == kMagBone; });
    const Box tops = BoxOf(m, [&](const float* q, int b) { return b == kMagBone && q[1] > seated.hi[1] - 0.002f; });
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
    // Its hook within 2 cm of its top's front corner (the foremost of its top 6 mm).
    float corner[3] = {0.0f, 0.0f, -1e9f};
    for (size_t v = 0; v < m.bone.size(); ++v)
        if (m.bone[v] == kMagBone && m.At(v)[1] > seated.hi[1] - 0.006f && m.At(v)[2] > corner[2])
            std::memcpy(corner, m.At(v), sizeof(corner));
    const float hookOff = Distance(corner, kHook);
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
    const bool port = sides(kPort, portRight, portLeft) && kPort[0] > portRight && kPort[0] < portLeft && kPort[0] - portRight < 0.005f && kPort[0] < 0.0f;
    // The knob: the middle of the handle's vertices out of the gun's right (past 2 cm right).
    const Box knob = BoxOf(m, [](const float* q, int b) { return b == kHandleBone && q[0] < -0.02f; });
    const float knobMiddle[3] = {(knob.lo[0] + knob.hi[0]) * 0.5f, (knob.lo[1] + knob.hi[1]) * 0.5f, (knob.lo[2] + knob.hi[2]) * 0.5f};
    const bool knobOk = knob.n > 10 && Distance(knobMiddle, kKnob) <= 0.001f;
    // The release: a palm on the receiver's left there (the game's palm point on the glove, out from the skin): 1 to 3.5 cm out from its side.
    float releaseRight = 0.0f, releaseLeft = 0.0f;
    const bool releaseSides = sides(kBoltRelease, releaseRight, releaseLeft);
    const float outFrom = kBoltRelease[0] - releaseLeft;
    const bool releaseOk = releaseSides && outFrom >= 0.01f && outFrom <= 0.035f;
    char what[1400];
    std::snprintf(what, sizeof(what), "the magazine's own box the rows' to %.2f mm (1 wanted); seated, its top y %.4f (the rows' %.4f) over z %.4f..%.4f (%.4f), its "
                                      "grab on it %d; its back edges %s: the rows' to %.1f mm (2 wanted); its hook %.1f mm from its top's front corner "
                                      "(%.4f %.4f %.4f; 20 at most); the frame's furthest z %.4f, the ring's middle (%.4f %.4f): the muzzle (%.4f %.4f %.4f) %d; the port "
                                      "(%.4f %.4f %.4f) inside the receiver's sides there (x %.4f..%.4f), near its right %d; the knob's vertices' middle (%.4f %.4f %.4f), "
                                      "the rows' (%.4f %.4f %.4f) %d; the release %.1f mm out from the receiver's left side (x %.4f) %d",
                  boxOff * 1000.0f, seated.hi[1], kTop[1], tops.lo[2], tops.hi[2], kTop[2], top, backs.c_str(), backOff * 1000.0f, hookOff * 1000.0f,
                  corner[0], corner[1], corner[2], frame.hi[2], ringX, ringY, kMuzzle[0], kMuzzle[1], kMuzzle[2], muzzle, kPort[0], kPort[1], kPort[2],
                  portRight, portLeft, port, knobMiddle[0], knobMiddle[1], knobMiddle[2], kKnob[0], kKnob[1], kKnob[2], knobOk, outFrom * 1000.0f,
                  releaseLeft, releaseOk);
    Check(box.n > 100 && boxOff <= 0.001f && top && backOff <= 0.002f && hookOff <= 0.02f && muzzle && port && knobOk && releaseOk, "M2", what);
}

void M3(const std::string& dir) {
    const std::string sights = dir + "\\gamemesh\\sg553lb_sights_1p_mesh\\";
    const Mesh dot = LoadMesh(sights + "mesh_18_5616_", kSightDotCount, kSightDotStart), irons = LoadMesh(sights + "mesh_5616_0_", kSightCount, kSightStart);
    if (!dot.ok || !irons.ok) {
        Skip("M3", std::string("no SG 553 irons dumps in ") + sights + " (" + kMakeSights + ")");
    } else {
        // The front dot: its hexagon's middle. The rear U notch (its vertices 3 mm about kRearNotchZ, within 6 mm of the dot's side): its walls' tops (their
        // highest) and its bottom (the highest of what lies between its walls, within 1 mm of the dot's side, under the walls' tops by 2 mm and more).
        const Box d = BoxOf(dot, [](const float*, int) { return true; });
        const float dx = (d.lo[0] + d.hi[0]) * 0.5f, dy = (d.lo[1] + d.hi[1]) * 0.5f, dz = (d.lo[2] + d.hi[2]) * 0.5f;
        const Box rear = BoxOf(irons, [&](const float* q, int) { return std::fabs(q[2] - kRearNotchZ - 0.0025f) < 0.0035f && std::fabs(q[0] - dx) < 0.006f; });
        float bottom = -1e9f;
        for (size_t v = 0; v < irons.bone.size(); ++v) {
            const float* q = irons.At(v);
            if (std::fabs(q[2] - kRearNotchZ - 0.0025f) < 0.0035f && std::fabs(q[0] - dx) < 0.001f && q[1] < rear.hi[1] - 0.002f && q[1] > bottom)
                bottom = q[1];
        }
        const float notch = (bottom + rear.hi[1]) * 0.5f;
        const float up = std::atan((notch - dy) / (dz - kRearNotchZ)) / kDegree;
        char what[600];
        std::snprintf(what, sizeof(what), "its irons' line: the front dot's middle (%.4f %.4f %.4f, %d vertices), the rear notch's walls' tops y %.4f and its bottom %.4f "
                                          "(their middle %.4f) at z %.3f..%.3f: %.3f degrees off level; the rows' line x %.4f y %.4f, up %.1f, right %.1f, the dot at z "
                                          "%.4f, the notch at %.4f (1 mm and 0.1 degrees)",
                      dx, dy, dz, d.n, rear.hi[1], bottom, notch, rear.lo[2], rear.hi[2], up, kSights[0], kSights[1], kUp, kRight, kFrontDotZ, kRearNotchZ);
        if (d.n > 6 && rear.n > 8 && Near(dx, kSights[0], 0.001f) && Near(dy, kSights[1], 0.001f) && Near(notch, kSights[1], 0.001f) && Near(dz, kFrontDotZ, 0.001f) &&
            std::fabs(up - kUp) <= 0.1f && rear.lo[2] >= kRearNotchZ - 0.002f)
            Check(true, "M3", what);
        else
            Unproven("M3", what);
    }
    if (kEyeMeasured)
        Check(false, "M3", "kEyeMeasured is true: set it, with its kHeldEyes row, only once Z1's zoomed eye lies on the irons' line, and hold it to that scan here");
    else
        Unproven("M3", "the game's zoomed eye on its irons' line: kEyeMeasured false, no kHeldEyes row, recoil gives it no eye; Z1 (its irons drawn: "
                       "Weapons/Common/NoOptics; drawscan while zoomed after \"FOV: source 40.0\") proves it");
}

// ---------------------------------------------------------------- B: by hand (handmag.cpp and reload.cpp's Slapped, as hands.cpp feeds them)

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

void B5() {
    // The glove's touch on the gun's left side at the release (the receiver's side there 2.8 cm in from the palm: M2), arriving at 1 m/s; the left
    // hand from the left, the right reaching over the top: reload.cpp reads the palm, its last place and the touch alone, whichever hand.
    const float touchLeft[3] = {0.016f, kBoltRelease[1], kBoltRelease[2]};
    const float touchRight[3] = {-0.016f, kBoltRelease[1], kBoltRelease[2]};
    struct Way {
        const char* who;
        float from[3], to[3];
    } ways[2] = {{"the left hand from the left", {kBoltRelease[0] + 0.014f, kBoltRelease[1], kBoltRelease[2]}, {kBoltRelease[0], kBoltRelease[1], kBoltRelease[2]}},
                 {"the right hand over the top", {kBoltRelease[0] - 0.01f, kBoltRelease[1] + 0.01f, kBoltRelease[2]},
                  {kBoltRelease[0] - 0.002f, kBoltRelease[1] + 0.002f, kBoltRelease[2]}}};
    bool all = true;
    std::string seen;
    for (const Way& w : ways) {
        bool on = false;
        const bool slapped = reload::Slapped(w.to, w.from, kDt, touchLeft, on, kMag.release, true);
        const bool again = reload::Slapped(w.to, w.from, kDt, touchLeft, on, kMag.release, true);  // (still on it: not fresh)
        bool onRight = false;
        const bool right = reload::Slapped(w.to, w.from, kDt, touchRight, onRight, kMag.release, true);
        bool hover = false;
        const bool hovered = reload::Slapped(w.to, w.from, kDt, nullptr, hover, kMag.release, true);
        bool none = false;
        const float quick[3] = {w.to[0] + 0.0139f, w.to[1], w.to[2]}, slow[3] = {w.to[0] + 0.0069f, w.to[1], w.to[2]};
        const bool noShapeQuick = reload::Slapped(w.to, quick, kDt, nullptr, none, kMag.release, false);
        const bool noShapeSlow = reload::Slapped(w.to, slow, kDt, nullptr, none, kMag.release, false);
        const bool ok = slapped && !again && !right && !hovered && noShapeQuick && !noShapeSlow;
        all = all && ok;
        char one[300];
        std::snprintf(one, sizeof(one), "%s%s: arriving on it slaps %d, staying doesn't %d, a touch on the right doesn't %d, a hover doesn't %d; no shape: 1 m/s does %d, "
                                        "0.5 m/s doesn't %d",
                      seen.empty() ? "" : "; ", w.who, slapped, !again, !right, !hovered, noShapeQuick, !noShapeSlow);
        seen += one;
    }
    char what[800];
    std::snprintf(what, sizeof(what), "the release (%.4f %.4f %.4f, the gun's): %s", kMag.release[0], kMag.release[1], kMag.release[2], seen.c_str());
    Check(all && kMag.boltCatch, "B5", what);
}

struct Rack {
    bool taken = false, let = false, charged = false, home = false;
    float back = 0.0f;
};
Rack DrawKnob(int side, int frames) {
    Reset(side);
    handmag::Frame f = Base(side);
    const float at[3] = {kKnob[0] - 0.03f, kKnob[1], kKnob[2]};  // the hand's middle just out from the knob, on the gun's right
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
void B6(int side) {
    const Rack all = DrawKnob(side, 20), short9 = DrawKnob(side, 9), past12 = DrawKnob(side, 12);
    char what[400];
    std::snprintf(what, sizeof(what), "the %s hand's trigger at the knob on the gun's right: taken %d, drawn %.1f mm (its travel %.1f, the mesh's: flagged), let go: a "
                                      "round chambered %d, the handle home %d; drawn %.0f mm: none %d; drawn %.0f mm (past half): one %d",
                  kSide[side], all.taken, all.back * 1000.0f, kHandleTravel * 1000.0f, all.let && all.charged, all.home, short9.back * 1000.0f,
                  short9.let && !short9.charged, past12.back * 1000.0f, past12.let && past12.charged);
    Check(all.taken && Near(all.back, kHandleTravel, 0.002f) && all.let && all.charged && all.home && short9.taken && short9.let && !short9.charged &&
              past12.taken && past12.let && past12.charged && short9.back < kHandleTravel * 0.5f && past12.back > kHandleTravel * 0.5f,
          "B6", what);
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

// ---------------------------------------------------------------- U1: the fitted hand on the knob from below, against the gun

// The review of 2026-12-09: the first fit from below (magfit under, no bound on the palm) stood its palm 18.4 mm off the gun, its index's tip 4.4 mm
// from the knob, which no check saw (T1 holds its turns, B7 the two hands' mirror). Refitted with the palm kept within 7 mm (magfit under ... palm 7,
// at the glove's own width with its fingers whole, as lane-asval-1209's review refitted the AS Val's), and measured here as asvaltest A10 measures
// that one (tools/streetunder.h): the gloves' dump posed by the table, against the gun's mesh at its rows' rests.
void U1(const std::string& dir) {
    const streetunder::Fit fit = streetunder::Measure(dir, static_cast<int>(kBody), static_cast<int>(kBodyStart), kFrameBone, kHandleBone, kKnob,
                                                      magposes::kSg553LeverUnderHold, magposes::kSg553LeverUnderFingers);
    if (!fit.read) {
        Skip("U1", fit.missing + "; the body's dump: " + kMakeMesh + ", copied into the build folder, then sg553test --rest there");
        return;
    }
    const std::string what = "the hand on the knob from below (magfit under ... palm 7), against the gun at its rests and its knob (2 mm cells): " +
                             streetunder::Said(fit);
    Check(streetunder::OnTheGun(fit), "U1", what.c_str());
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
    const bool row = Has(skin, "#include \"sg553rows.h\"") &&
                     Has(skin, "{sg553rows::kBody, sg553rows::kFrameBone, sg553rows::kUp, {sg553rows::kSights[0], sg553rows::kSights[1], sg553rows::kSights[2]},") &&
                     Has(skin, "{sg553rows::kMuzzle[0], sg553rows::kMuzzle[1], sg553rows::kMuzzle[2]}, {sg553rows::kPort[0], sg553rows::kPort[1], sg553rows::kPort[2]},") &&
                     Has(skin, "{sg553rows::kRightPalm[0], sg553rows::kRightPalm[1], sg553rows::kRightPalm[2]},") &&
                     Has(skin, "{sg553rows::kLeftPalm[0], sg553rows::kLeftPalm[1], sg553rows::kLeftPalm[2]}, &kSg553Bones, sg553rows::kDepth, sg553rows::kSpreadRow,") &&
                     Has(skin, "sg553rows::kShape, sg553rows::kBodyStart, -1, 0, sg553rows::kRight, !sg553rows::kPalmsMeasured, !sg553rows::kEyeMeasured, kOptInSg553,") &&
                     Has(skin, "     !sg553rows::kReloadMeasured},") &&
                     Has(skin, "kind.mag && kind.mag->reloadDoc ? kind.mag->reloadDoc : \"docs/research/scar-h.md 10.2\"");
    const bool bones = Has(skin, "constexpr HeldMagBones kSg553Bones{.gun = &sg553rows::kMag, .colour = sg553rows::kMagBone, .spareColour = -1,") &&
                       Has(skin, ".rounds = 0, .depth = {sg553rows::kMagBone, sg553rows::kDepthRounds},") &&
                       Has(skin, ".spareDepth = -1, .lever = sg553rows::kHandleBone,") &&
                       Has(skin, ".boxMin = {sg553rows::kBoxMin[0], sg553rows::kBoxMin[1], sg553rows::kBoxMin[2]},") &&
                       Has(skin, ".boxMax = {sg553rows::kBoxMax[0], sg553rows::kBoxMax[1], sg553rows::kBoxMax[2]}, .reloadDoc = sg553rows::kReloadDoc};");
    const bool sites[9] = {
        // Its default in one place (the review of 2026-12-09, as asvaltest A7 holds the AS Val's): sg553rows::kOnByDefault where g_sg553 starts, where it goes
        // back with no weapon.txt and what a read with no line takes, none of them a bare true, false, 1 or 0.
        Has(skin, "std::atomic<bool> g_sg553{sg553rows::kOnByDefault};") && !Has(skin, "g_sg553{true}") && !Has(skin, "g_sg553{false}"),
        Has(skin, "g_sg553.store(sg553rows::kOnByDefault, std::memory_order_relaxed);") && !Has(skin, "g_sg553.store(true") && !Has(skin, "g_sg553.store(false"),
        Has(skin, "    int sg553 = sg553rows::kOnByDefault ? 1 : 0;") && !Has(skin, "int sg553 = 1;") && !Has(skin, "int sg553 = 0;"),
        Has(skin, "if (const char* sw = weaponwords::WordAt(line, \"sg553\")) {"),
        Has(skin, "if (g_sg553.exchange(sg553 != 0) != (sg553 != 0)) {") &&
            Has(skin, "(sg553 != 0) == sg553rows::kOnByDefault ? (sg553 ? \", the default\" : \", or no line: the default\") : \"\";") &&
            Has(skin, "Log(\"Held gun: the SG 553 held and worked by the mod (weapon.txt sg553 1%s: its hold,") &&
            Has(skin, "Log(\"Held gun: the SG 553 the game's own, as before it (its hold and its reload: weapon.txt sg553 0%s)\", byDefault);") &&
            !Has(skin, "weapon.txt sg553 1, the default"),
        Has(skin, "constexpr int kOptInF2000 = kOptInAsVal + 1, kOptInG36c = kOptInF2000 + 1, kOptInSg553 = kOptInG36c + 1, kOptInMp7 = kOptInSg553 + 1,"),
        Has(skin, "case kOptInSg553:\n        return g_sg553.load(std::memory_order_relaxed);"),
        Has(skin, "!sg553rows::kEyeMeasured, kOptInSg553,"),
        Has(skin, "{kOptInSg553, sg553rows::kBody, sg553rows::kEyeMeasured, sg553rows::kReloadMeasured},"),
    };
    int site = 0;
    for (bool s : sites)
        site += s;
    const bool parts = Has(skin, "{sg553rows::kBody, sg553rows::kSightCount, sg553rows::kSightStart},") &&
                       Has(skin, "{sg553rows::kBody, sg553rows::kSightDotCount, sg553rows::kSightDotStart},") &&
                       Has(skin, "{sg553rows::kBody, sg553rows::kSightDepth, sg553rows::kSightDepth},") && !Has(skin, "{sg553rows::kBody, sg553rows::kEyeZ");
    const bool spread = Has(skin, "sg553rows::kSpeed},  // the SG 553 (sg553rows::kSpreadRow)") && Has(skin, "\"sg553rows.h's spread row is the SG 553's\"") &&
                        Has(skin, "static_assert(asvalrows::kSpreadRow + 1 == f2000rows::kSpreadRow && f2000rows::kSpreadRow + 1 == sg553rows::kSpreadRow &&");
    const std::string speeds = Function(skin, "bool IsBulletSpeed(float v) {");
    const bool listed = Has(speeds, "if (v == 430.0f || v == 390.0f)") && !Has(speeds, "420.0f");
    char what[600];
    std::snprintf(what, sizeof(what), "skin.cpp: its kHeldKinds row of its header's constants (its reload's own note) %d, its HeldMagBones %d, the word's nine sites "
                                      "(its default sg553rows::kOnByDefault, %s, in the flag, its reset and a read with no line, never a bare value; its change line's "
                                      "\"the default\" by it) %d of 9, kHeldParts' three irons rows and no kHeldEyes row %d, its scatter row and both asserts (the "
                                      "chain after the F2000's) %d, IsBulletSpeed's 430 and never 420 %d",
                  row, bones, sg553rows::kOnByDefault ? "on" : "off", site, parts, spread, listed);
    Check(row && bones && site == 9 && parts && spread && listed, "S1", what);
}

void S2(const std::string& src) {
    const std::string tools = src + "\\..\\tools";
    const bool name = std::strcmp(gunprofile::NameOf("sg553"), "SG 553") == 0 && gunprofile::RowOf("sg553") == gunprofile::RowOf("f2000") + 1;
    const shaperecipes::Recipe* recipe = shaperecipes::Find("sg553");
    const bool shape = recipe && recipe->frameBone == kFrameBone && std::strcmp(recipe->leaveOut, "0,1") == 0 && recipe->drawCount == 1 &&
                       recipe->draws[0].count == kBody && recipe->draws[0].start == kBodyStart && recipe->draws[0].ibBytes == kIndexBytes &&
                       recipe->draws[0].vbBytes == kVertexBytes && recipe->draws[0].bones == 4 && recipe->draws[0].restCount == 1 &&
                       recipe->draws[0].rest[0].bone == kTriggerBone && recipe->draws[0].rest[0].at[0] == kTriggerRest[0] &&
                       recipe->draws[0].rest[0].at[1] == kTriggerRest[1] && recipe->draws[0].rest[0].at[2] == kTriggerRest[2];
    const gunbodies::Body* body = gunbodies::For("sg553");
    const bool fitted = body && body->spec && body->spec->capacity == 30 && body->spec->massRound == 0.0123f && body->spec->massEmpty == 3.2f &&
                        Near(body->hullMax[2], kMuzzle[2], 0.001f) && body->spec->hullPoints > 8 && gunbodies::AttachFor(kSightCount, kSightStart, 0) != nullptr;
    const bool sound = magsound::Of("sg553") == magsound::Stuff::kPlastic;
    const recoilguns::Row* r = RecoilRow();
    const bool recoil = r && r->body == kBody && r->shape && std::strcmp(r->shape, "sg553") == 0 && r->kind == recoil::Kind::kRifle && r->magazine == 31 &&
                        r->speed == kSpeed && Near(r->kick.back.peak, kKickBackCm / 100.0f, 1e-6f) && Near(r->kick.heldShare, kHeldBackCm / kKickBackCm, 0.01f);
    const std::string loose = ReadText(src + "\\loose.cpp"), casings = ReadText(src + "\\casings.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv"),
                      sounds = ReadText(tools + "\\gamesounds.cpp"), holdpic = ReadText(tools + "\\holdpic.cpp"), fit = ReadText(tools + "\\gunbodyfit.cpp"),
                      speeds = ReadText(tools + "\\bulletspeedtest.cpp"), input = ReadText(src + "\\input.cpp");
    if (loose.empty() || casings.empty() || kick.empty() || sounds.empty() || holdpic.empty() || fit.empty() || speeds.empty() || input.empty()) {
        Skip("S2", "the sources not all there (" + src + ", " + tools + ")");
        return;
    }
    char want[400];
    std::snprintf(want, sizeof(want), "{\"sg553\", {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, 0.030f, 0.0037f, 0.11f, 0.0123f, 30, 1.15f},", kBoxMin[0], kBoxMin[1],
                  kBoxMin[2], kBoxMax[0], kBoxMax[1], kBoxMax[2]);
    const bool looseRow = Has(loose, want);
    std::snprintf(want, sizeof(want), "{\"sg553\", casings::k556, {%.3ff, %.3ff, %.3ff}, {%.1ff, %.1ff, %.1ff}, {%.1ff, %.1ff, %.1ff},", kPort[0], kPort[1], kPort[2],
                  kPortTurn[0], kPortTurn[1], kPortTurn[2], kPortZoomTurn[0], kPortZoomTurn[1], kPortZoomTurn[2]);
    const bool casing = Has(casings, want);
    std::snprintf(want, sizeof(want), "SG 553\tweapons/sg553lb/sg553lb\trifle\t%u\tsg553\trecorded\t%.2f\t%d\t%.2f\t%d\t-\t0\tauto\t0.9\t0.25\t0.1\t1\t0\t%.2f\t-\t", kBody,
                  kKickBackCm, kKickBackMs, kKickRiseDeg, kKickRiseMs, kHeldBackCm);
    const bool kickLine = Has(kick, want);
    // gamesounds: its alias, its wave, its three cuts at sg553rows.h's times; no lever clip (its waves never draw the handle).
    bool cuts = Has(sounds, "{\"SG 553\", {\"sg553\", \"sg553lb\", \"ssg553\"}},") && Has(sounds, "static const char* const kSg553Long = \"sg553/ssg553_reload_long_wave\";") &&
                !Has(sounds, "{\"lever\", \"sg553\"");
    const struct {
        const char* clip;
        double from, to;
    } clips[] = {{"mag_out", kMagOutFrom, kMagOutTo}, {"mag_in", kMagInFrom, kMagInTo}, {"bolt", kBoltFrom, kBoltTo}};
    for (const auto& c : clips) {
        std::snprintf(want, sizeof(want), "{\"%s\", \"sg553\", kSg553Long, %.3f, %.3f, ", c.clip, c.from, c.to);
        cuts = cuts && Has(sounds, want);
    }
    std::snprintf(want, sizeof(want), "{\"sg553\", \"SG553LB_partial_gloves.bin\", %u, %u, \"mesh_17937_0_\", %d, {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, false},",
                  kBody, kBodyStart, kFrameBone, kRightPalm[0], kRightPalm[1], kRightPalm[2], kLeftPalm[0], kLeftPalm[1], kLeftPalm[2]);
    const bool hold = Has(holdpic, want);
    const bool fitRows = Has(fit, "{\"sg553\", \"SG 553\", \"Sg553\", 17937, 0, 3, 3, 1u << 0 | 1u << 1, 3.2f, 0.0123f, 30, 1.0f, kMetal, false, {}, {}, {}},") &&
                         Has(fit, "{5616, 0, 0, \"the SG 553's irons\", \"gamemesh\\\\sg553lb_sights_1p_mesh\\\\mesh_5616_0_\",");
    const bool bullets = Has(speeds, "constexpr float kStreetSpeeds[] = {430, 390};");
    const bool x = Has(input, "if (const handmag::Gun* gun = skin::HeldMagGun(); gun && gun->button) {");
    char what[800];
    std::snprintf(what, sizeof(what), "gunprofile's name after the F2000's %d; its shape's recipe (frame 3, 0 1 left out, the buffer's counts, its trigger's rest) %d; its "
                                      "loose body (30 of 12.3 g, 3.2 kg, the hull to its muzzle, its irons' points) %d; its magazine polymer %d; recoilguns.h's row %d; "
                                      "loose.cpp's row %d, casings.cpp's %d, kick.tsv's line %d; gamesounds' alias, wave and three cuts, no lever clip %d; holdpic's row "
                                      "%d, gunbodyfit's %d; bulletspeedtest's 430 %d; input.cpp's X for button guns alone %d",
                  name, shape, fitted, sound, recoil, looseRow, casing, kickLine, cuts, hold, fitRows, bullets, x);
    Check(name && shape && fitted && sound && recoil && looseRow && casing && kickLine && cuts && hold && fitRows && bullets && x, "S2", what);
}

// ---------------------------------------------------------------- --rest

int WriteRest(const std::string& dir) {
    float rests[5][12];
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
            std::printf("sg553test --rest: no dump %u/%u in %s (%s, then copy it there)\n", count, start, dir.c_str(), kMakeMesh);
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("sg553test --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    const bool ok = put(kBody, kBodyStart, {kHandleBone, kMagBone, kTriggerBone, kFrameBone}) &&
                    put(kDepth, kDepth, {kHandleBone, kMagBone, kTriggerBone, kFrameBone, kDepthRounds}) && put(kRoundsCount, kRoundsStart, {kDepthRounds});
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
    std::printf("The SG 553 as a held gun (offline): the recordings and dumps in %s, the sources in %s\n", dir.c_str(), src.c_str());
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
        B6(side);
    }
    B5();
    B7();
    U1(dir);
    S1(src);
    S2(src);
    return Totals("sg553test");
}
