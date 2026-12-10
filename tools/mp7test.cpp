// The MP7 (Comrades' PLR from the parking deck on; Kaffarov's, The Great Destroyer's, SP_New_York's and Night Shift's) as a held gun, without the game:
// its rows (src/mp7rows.h) against the game's own hands and counts in its recordings, its zoomed eye on its irons, its own mesh and its magazines'
// sockets, its magazine by hand refused till its own recorded reload (the runbook's Z2), and the places in the sources that carry it
// (docs/research/street-guns.md). The street guns' template (tools/f2000test.cpp, tools/streetrec.h), the gun one GunSpec. Each check prints PASS or
// FAIL, SKIP with the command that makes what it reads, or UNPROVEN (what only the game in play proves); then the totals. The exit code is the number
// failed. Reads only (but --rest).
//   T1  the rows themselves: its draws and bones, its rests (the stock turned 90 degrees about x, a turn; the others moved), its magazines' draws and
//       seats (raked 13.9 degrees), its sights along z at the muzzle's distance, what's measured (palms, eye) and what isn't (the kick, the reload), a
//       magazine button gun's block with no fitted hand (no hold, no fingers, no way: refused), its spread row after the SG 553's, 390 m/s, "mp7"
//   R1  the palms: Dima's gloves (entry 4 the left palm, 7 the right hand's root, skin.cpp's palm points) on the frame entry, the median of the still
//       frames before the first shot in both recordings (build\survey\MP7_partial.bin, MP7_empty.bin): spread 0.5 mm or less, the rows' within 1 mm;
//       the same read on every other entry of the body more than 5 mm off
//   R2  the frame rigid: every entry's rest on the frame (the still frames' medians) the rows' to 0.1 mm and 0.01 degrees, the stock's turn and all;
//       nothing of the gun off its rest (1 mm, 0.2 degrees) in either recording but the trigger while firing: its reloads move no part of its body (its
//       magazine a socket of its own, not drawn in the swap), the T handle never
//   R3  the kick: the first round on the frame against the frame before the count drops is cut by the second round's count 31 ms on in MP7_partial
//       (mp7rows.h kKickCutMs) and 16 ms on in MP7_empty: no first round of its own to read (kKickMeasured false), so kick.tsv's physics row is kept
//       (recoilguns.h: 1.1 cm, 1.2 degrees, as before this lane), now on its body and shape (the profile's id)
//   R4  the counts: the part-used reload full again at 21 (recoilguns.h's magazine) at 6.719 s; the empty one 20 (none chambered by the game's count) at
//       4.891 s, then 21 after its second reload at 10.172 s; each within 16 ms, nothing else rising
//   M1  the draws: the "skeleton" lines of the game's files' dumps (build\gamemesh\mp7_1p_mesh\: the body 4 2 3 1, the depth pass the same, its dots 1;
//       the regular magazine's three and the extended one's three, Wep_Mag 7 and Wep_Mag_Ammo 8 where the rows have them), the buffers' sizes the rows',
//       the frame entry the one with the most of the body's vertices; in both recordings the depth pass's entries the body's every frame, and none of
//       its magazines' draws (nor anything else with their counts and starts)
//   D1  tools/dimagloves.h's converter on both recordings (build\survey\MP7_*_gloves.bin): every record kept byte for byte, one Marines' gloves' record
//       after each of Dima's, its entries 1 and 37 Dima's 4 and 7 bit for bit, the palms read from them R1's to 0.01 mm
//   M2  the mesh posed at the rows' rests: the muzzle the frame's furthest (to 1 mm), its height and side its last centimetre's middle; the port inside
//       the frame's outline, on its right; the T handle's bar's middle (its ears out of both sides); the rear sight's ears the first of it within 1 cm of
//       the line ahead of the eye; the magazines' own boxes the rows'; the regular one seated by its rest: its top, its grab at its base, its hook (its
//       box's top front corner), its heel, its mouth (its top down its rake to the grip's lowest), its rounds inside it; the extended one's top the
//       regular's, longer; the release on the receiver's left side
//   M3  its irons' two dots' line from the mesh (the front dot, the rear pair's middle: level, centred) the rows'; the game's zoomed eye
//       (build\survey\MP7_zoom.txt, its frame's line) on it within 1.5 mm (the critic's 11th: kEyeMeasured true); the same eye in the handle's, the
//       stock's (turned) and the trigger's bones the frame's through their rests (the stock's turn read as the palette has it)
//   B1  its magazine, handle and bolt by hand refused: no fitted hand (UnfittedRowsRefused), its row's reloadUnfitted, HeldMagGun's line naming its
//       reloadDoc (the runbook's Z2); X's drop (a button gun's) not reached while refused: X held the game's reload
//   B2  the regular magazine required once it's in (partRequired, skin.cpp's rule, its text pinned in S1): never worked by hand with none of its own
//       drawn in the last 2 s, nor within 2 s of a draw of the extended one's (816/0, 468/816, 1284/1284); its rounds' and depth pass's draws note nothing
//   S1  skin.cpp: the row of its header's constants (its reload's note), its HeldMagBones (partRequired and the alt draws), the guard and the noting of
//       the draws, the word's nine sites (its default mp7rows::kOnByDefault in the flag, its reset and a read with no line, never a bare true, false, 1 or
//       0; its change line saying "the default" by it), kStreetGuns' row, kHeldParts' dots row and its kHeldEyes row, its scatter row and asserts (the
//       chain's last), IsBulletSpeed's 390 and never 420, the well's line
//   S2  the other tables: gunprofile's name (after the SG 553's), shaperecipes::Find("mp7") (its stock kept turned), gunbodies::For("mp7"), loose.cpp's
//       and casings.cpp's rows, magsound (polymer), kick.tsv's line and recoilguns.h's row, no gamesounds clip of its own, holdpic's and gunbodyfit's
//       rows, bulletspeedtest's 390, input.cpp's X (the button guns' only)
// The otherhandtest, profiletest, learntest, stretchtest and dimaarmstest rows hold its palms; loosetest drops its magazine.
// Usage: mp7test [build folder [src folder]]   (the recordings' and dumps' folder: build by default; the sources: this program's ..\src by default)
//        mp7test --rest <folder>               (writes the MP7 dumps' palettes at its rows' rests: gamesounds --mesh writes each bone as the identity)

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

#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/magsound.h"
#include "../src/mp7rows.h"
#include "../src/recoilguns.h"
#include "../src/sg553rows.h"
#include "../src/shaperecipes.h"
#include "streetrec.h"

namespace {

using namespace streetrec;
using namespace mp7rows;

const char* const kEntryNames[] = {"the T handle", "the stock", "the trigger", "the frame"};
constexpr int kEmptyCutMs = 16;  // MP7_empty.bin: its first two rounds counted 16 ms apart
GunSpec Spec() {
    GunSpec g{};
    g.name = "MP7";
    g.recordings[0] = "MP7_partial", g.recordings[1] = "MP7_empty";
    g.body = kBody, g.bodyStart = kBodyStart, g.bodyEntries = 4, g.frame = kFrameBone;
    g.depth = kDepth, g.depthEntries = 4;
    g.rounds = 0, g.roundsStart = 0, g.depthRounds = -1;  // (no rounds of its body: its magazine's are its own socket's, not drawn in the swap)
    g.entryNames = kEntryNames;
    g.physics = {};
    g.trigger = kTriggerBone;
    g.windows = {};  // (nothing of its body moves in its reloads)
    g.rises = {{0, 21, kPartialFullMs}, {1, 20, kEmptyReloadMs}, {1, 21, kSecondReloadMs}};
    return g;
}
const char* kMakeRecordings = "the main session's allrec over the MP7's reloads in Comrades, 2026-12-09: copy build\\survey\\MP7_partial.bin and "
                              "MP7_empty.bin from the main checkout's build\\survey (docs/research/street-guns.md)";
const char* kMakeMesh = "build\\gamesounds.exe --mesh weapons/mp7/mp7_1p_mesh --out build\\gamemesh\\mp7_1p_mesh";
const char* kMakeMags = "build\\gamesounds.exe --mesh weapons/mp7/mp7_regularmag_1p_mesh --out build\\gamemesh\\mp7_1p_mesh, and "
                        "weapons/mp7/mp7_extendedmag_1p_mesh the same";
const recoilguns::Row* RecoilRow() {
    for (const recoilguns::Row& r : recoilguns::kRows)
        if (std::strcmp(r.name, "MP7") == 0)
            return &r;
    return nullptr;
}
// Its body's bones' rests on the frame as 3x4s, by palette entry (the depth pass's the same four).
void Rests(float out[4][12]) {
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int e = 0; e < 4; ++e)
        std::memcpy(out[e], identity, sizeof(identity));
    out[kHandleBone][3] = kHandleRest[0], out[kHandleBone][7] = kHandleRest[1], out[kHandleBone][11] = kHandleRest[2];
    std::memcpy(out[kStockBone], kStockRest, sizeof(kStockRest));
    out[kTriggerBone][3] = kTriggerRest[0], out[kTriggerBone][7] = kTriggerRest[1], out[kTriggerBone][11] = kTriggerRest[2];
}

// ---------------------------------------------------------------- T: the rows

void T1() {
    const handmag::Gun& g = kMag;
    auto same = [](const float* a, const float* b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; };
    const bool draws = kBody == 24186 && kBodyStart == 0 && kDepth == 24294 && kDotsCount == 108 && kDotsStart == kBody &&
                       kIndexBytes == 2 * (kBody + kDotsCount + kDepth) && kHandleBone == 0 && kStockBone == 1 && kTriggerBone == 2 && kFrameBone == 3;
    // The stock's rest a turn (determinant 1, rigid) of 90 degrees about x; its magazine's and its rounds' seats the same turn of 13.9 degrees about x.
    const float stockTurn = std::acos(std::clamp((kStockRest[0] + kStockRest[5] + kStockRest[10] - 1.0f) * 0.5f, -1.0f, 1.0f)) / kDegree;
    const float magTurn = std::acos(std::clamp((kMagRest[0] + kMagRest[5] + kMagRest[10] - 1.0f) * 0.5f, -1.0f, 1.0f)) / kDegree;
    bool seats = std::fabs(Determinant(kStockRest) - 1.0f) < 1e-4f && OffTurn(kStockRest) < 1e-4f && Near(stockTurn, 90.0f, 0.01f) &&
                 std::fabs(Determinant(kMagRest) - 1.0f) < 1e-4f && OffTurn(kMagRest) < 1e-4f && Near(magTurn, 13.93f, 0.02f) &&
                 kMagRest[6] > 0.0f && kMagRest[9] < 0.0f;  // (bottom back, as the grip is raked)
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            seats = seats && kRoundsRest[i * 4 + j] == kMagRest[i * 4 + j];
    const bool mags = kMagIndexBytes == 2 * (kRoundsCount + kMagCount + kMagDepthCount) && kMagStart == kRoundsStart + kRoundsCount &&
                      kMagDepthStart == kMagDepthCount && kMagDepthCount == kRoundsCount + kMagCount && kExtIndexBytes == 2 * (kExtMagCount + kExtRoundsCount + kExtDepthCount) &&
                      kExtRoundsStart == kExtMagStart + kExtMagCount && kExtDepthStart == kExtDepthCount && kExtDepthCount == kExtMagCount + kExtRoundsCount &&
                      kMagBone == 0 && kRoundsBone == 0 && kDepthMagBone == 1 && kDepthRoundsBone == 0 && kExtMagBone == 0 && kExtRoundsBone == 0 &&
                      kExtDepthMagBone == 0 && kExtDepthRoundsBone == 1 && kExtBoxMax[1] == kBoxMax[1] && kExtBoxMin[1] < kBoxMin[1];
    const bool sights = kUp == 0.0f && kRight == 0.0f && kSights[0] == kMuzzle[0] && kSights[2] == kMuzzle[2] && kRearDotZ < kFrontDotZ &&
                        kFrontDotZ < kMuzzle[2] && kEyeZ < kRearDotZ && kRearZ > kEyeZ && kRearZ < kRearDotZ && kDataFlash[2] < kMuzzle[2] &&
                        kScanForward[2] == 1.0f;
    const bool measured = kPalmsMeasured && kEyeMeasured && !kKickMeasured && !kReloadMeasured && kKickCutMs == 31;
    const bool block = g.button && g.noKnock && g.boltCatch && !g.straight && g.rockIn == 0.0f && g.kickLever == 0.0f && g.belt == nullptr &&
                       g.hold == nullptr && g.fingers == nullptr && g.leverHold == nullptr && g.leverFingers == nullptr && g.leverUnderHold == nullptr &&
                       g.way == nullptr && same(g.top, kTop) && same(g.grab, kGrab) && same(g.paddle, kHeel) && same(g.hook, kHook) && same(g.lever, kLever) &&
                       g.leverTravel == kLeverTravel && g.mouth == kMouth && same(g.release, kBoltRelease) && kBoltRelease[0] > 0.0f &&
                       kGrab[1] < kTop[1] && kHook[2] > kTop[2] && kHeel[2] < kGrab[2] && kMouth < 0.0f && std::strstr(kReloadDoc, "Z2") != nullptr;
    const bool rows = kSpreadRow == sg553rows::kSpreadRow + 1 && kSpeed == 390.0f && std::strcmp(kShape, "mp7") == 0;
    const bool counts = kPartialFullMs > 0 && kEmptyReloadMs < kSecondReloadMs;
    char what[900];
    std::snprintf(what, sizeof(what), "its draws and bones %d; its rests: the stock turned %.2f degrees about x, its magazine's and its rounds' seats %.2f, rigid %d; "
                                      "its magazines' draws (the regular one's three, the extended one's three, their bones) %d; its sights along z at the muzzle, the "
                                      "eye behind the rear sight %d; palms and eye measured, the kick (cut at %d ms) and the reload not %d; a button gun's block with no "
                                      "fitted hand, refused till Z2 %d; its spread row %zu (the SG 553's + 1), 390 m/s, \"mp7\" %d; its counts' moments %d",
                  draws, stockTurn, magTurn, seats, mags, sights, kKickCutMs, measured, block, kSpreadRow, rows, counts);
    Check(draws && seats && mags && sights && measured && block && rows && counts, "T1", what);
}

// ---------------------------------------------------------------- R, and M1's recordings: the game's own hands, counts and kick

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
    const int fireFrom = shots.empty() ? 0 : frames[body[shots.front()]].ms - 50, fireTo = shots.empty() ? 0 : frames[body[shots.back()]].ms + 150;
    int stray = 0;
    std::string seen;
    for (int e = 0; e < g.bodyEntries; ++e) {
        if (e == g.frame)
            continue;
        const auto exempt = [&](int ms) { return e == g.trigger && ms >= fireFrom && ms <= fireTo; };
        for (const Stretch& s : Moves(frames, body, g, e, rest[e], exempt)) {
            char one[160];
            std::snprintf(one, sizeof(one), "%s%s %d-%d ms (%.1f mm at %d)", seen.empty() ? "" : "; ", g.entryNames[e], s.fromMs, s.toMs, s.furthest * 1000.0f,
                          s.furthestMs);
            seen += one;
            ++stray;
        }
    }
    char what[900];
    std::snprintf(what, sizeof(what), "%s: every entry's rest on the frame the rows' (the stock turned) to %.3f mm and %.4f degrees (0.1, 0.01 wanted; the furthest: %s); "
                                      "off its rest but the trigger while firing: %s",
                  g.recordings[rec], restOff * 1000.0f, restTurn / kDegree, worst, seen.empty() ? "nothing" : seen.c_str());
    Check(restOff <= 0.0001f && restTurn <= 0.01f * kDegree && stray == 0, "R2", what);
}

void R3(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& shots, const GunSpec& g, int rec) {
    const Kick k = KickOf(frames, body, shots, g);
    const recoilguns::Row* row = RecoilRow();
    const int cut = k.secondMs - k.firstMs, wanted = rec == 0 ? kKickCutMs : kEmptyCutMs;
    // Cut before a rifle's first round peaks (the recorded guns' 31 to 78 ms): no first round of its own; the physics placeholder kept, on its body.
    const bool placeholder = row && row->body == kBody && row->shape && std::strcmp(row->shape, kShape) == 0 && row->kind == recoil::Kind::kSmg &&
                             row->speed == kSpeed && Near(row->kick.back.peak, 0.011f, 1e-6f) && Near(row->kick.rise.peak, 1.2f, 1e-6f) &&
                             row->kick.heldShare == recoil::Kick{}.heldShare;
    char what[600];
    std::snprintf(what, sizeof(what), "%s: the second round counted %d ms after the first (%d wanted): its first round's kick cut at %.3f cm back (at %d ms), %.3f "
                                      "degrees up (at %d ms), no first round of its own (kKickMeasured false); recoilguns.h's row the physics placeholder (1.1 cm, 1.2 "
                                      "degrees, held fire recoil.h's default), on its body %u and shape \"mp7\" %d",
                  g.recordings[rec], cut, wanted, k.back * 100.0f, k.backMs, k.rise / kDegree, k.riseMs, row ? row->body : 0u, placeholder);
    Check(k.ok && std::abs(cut - wanted) <= 1 && cut < 47 && k.backMs <= cut && k.riseMs <= cut && !kKickMeasured && placeholder, "R3", what);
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
    if (row && ok)
        ok = rec == 0 ? rises[0].to == row->magazine && rises[0].from > 0
                      : rises[0].from == 0 && rises[0].to == row->magazine - 1 && rises[1].to == row->magazine;
    char what[400];
    std::snprintf(what, sizeof(what), "%s: the count's rises %s (wanted %s); recoilguns.h's magazine %d", g.recordings[rec], seen.empty() ? "none" : seen.c_str(),
                  rec == 0 ? "to 21 at 6.719 s, full" : "to 20 at 4.891 s, none chambered, then to 21 at 10.172", row ? row->magazine : -1);
    Check(ok, "R4", what);
}

// The depth pass's entries the body's every frame; none of its magazines' draws (nor anything else with their counts and starts).
void M1Recording(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g, int rec) {
    long depthFrames = 0, magDraws = 0;
    float worst = 0.0f;
    const unsigned mags[6][2] = {{kRoundsCount, kRoundsStart}, {kMagCount, kMagStart}, {kMagDepthCount, kMagDepthStart},
                                 {kExtMagCount, kExtMagStart}, {kExtRoundsCount, kExtRoundsStart}, {kExtDepthCount, kExtDepthStart}};
    for (const Frame& f : frames)
        for (const Record& r : f.records)
            for (const auto& m : mags)
                magDraws += r.head[0] == static_cast<int32_t>(m[0]) && r.head[3] == static_cast<int32_t>(m[1]);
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
    std::snprintf(what, sizeof(what), "%s: %zu frames with the body; the depth pass in %ld, its four entries the body's to %.1e; draws with its magazines' counts and "
                                      "starts: %ld (none: the swap carried the AS Val's unlock)",
                  g.recordings[rec], body.size(), depthFrames, worst, magDraws);
    Check(body.size() > 500 && depthFrames == static_cast<long>(body.size()) && worst <= 1e-5f && magDraws == 0, "M1", what);
}

void Recordings(const std::string& dir, const GunSpec& g) {
    for (int rec = 0; rec < 2; ++rec) {
        const std::string path = dir + "\\survey\\" + g.recordings[rec] + ".bin";
        std::vector<Frame> frames;
        if (!Load(path, frames)) {
            for (const char* row : {"R1", "R2", "R3", "R4", "M1"})
                Skip(row, "no " + path + " (" + kMakeRecordings + ")");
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

void M1(const std::string& dir) {
    const std::string files = dir + "\\gamemesh\\mp7_1p_mesh\\";
    const std::string bodyDump = ReadFile(files + "mesh_24186_0_dump.txt"), depthDump = ReadFile(files + "mesh_24294_24294_dump.txt"),
                      dotsDump = ReadFile(files + "mesh_108_24186_dump.txt");
    if (bodyDump.empty() || depthDump.empty() || dotsDump.empty()) {
        Skip("M1", "no MP7 dumps in " + files + " (" + kMakeMesh + ")");
        return;
    }
    const std::vector<int> body = Skeleton(bodyDump), depth = Skeleton(depthDump), dots = Skeleton(dotsDump);
    const bool lines = body == std::vector<int>{4, 2, 3, 1} && depth == body && dots == std::vector<int>{1} && dots[0] == body[kFrameBone];
    const bool sizes = SizeOf(bodyDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(bodyDump, "vb 0") == static_cast<long>(kVertexBytes) &&
                       SizeOf(depthDump, "ib") == static_cast<long>(kIndexBytes) && SizeOf(dotsDump, "vb 0") == static_cast<long>(kVertexBytes);
    const Mesh m = LoadMesh(files + "mesh_24186_0_", kBody, kBodyStart);
    int per[8] = {};
    for (int b : m.bone)
        if (b >= 0 && b < 8)
            ++per[b];
    const int most = static_cast<int>(std::max_element(per, per + 4) - per);
    // Its magazines (sockets of their own: their buffers' sizes, their palettes Wep_Mag 7 and Wep_Mag_Ammo 8 where the rows have them).
    struct MagDraw {
        unsigned count, start;
        int magEntry, roundsEntry;
        unsigned ib, vb;
    };
    const MagDraw magDraws[] = {{kRoundsCount, kRoundsStart, -1, kRoundsBone, kMagIndexBytes, kMagVertexBytes},
                                {kMagCount, kMagStart, kMagBone, -1, kMagIndexBytes, kMagVertexBytes},
                                {kMagDepthCount, kMagDepthStart, kDepthMagBone, kDepthRoundsBone, kMagIndexBytes, kMagVertexBytes},
                                {kExtMagCount, kExtMagStart, kExtMagBone, -1, kExtIndexBytes, kExtVertexBytes},
                                {kExtRoundsCount, kExtRoundsStart, -1, kExtRoundsBone, kExtIndexBytes, kExtVertexBytes},
                                {kExtDepthCount, kExtDepthStart, kExtDepthMagBone, kExtDepthRoundsBone, kExtIndexBytes, kExtVertexBytes}};
    int magsThere = 0, magsRight = 0;
    for (const MagDraw& d : magDraws) {
        const std::string dump = ReadFile(files + "mesh_" + std::to_string(d.count) + "_" + std::to_string(d.start) + "_dump.txt");
        if (dump.empty())
            continue;
        ++magsThere;
        const std::vector<int> s = Skeleton(dump);
        magsRight += s.size() == 2 && (d.magEntry < 0 || s[d.magEntry] == 7) && (d.roundsEntry < 0 || s[d.roundsEntry] == 8) &&
                     SizeOf(dump, "ib") == static_cast<long>(d.ib) && SizeOf(dump, "vb 0") == static_cast<long>(d.vb);
    }
    char what[700];
    std::snprintf(what, sizeof(what), "the skeleton lines (the body %d %d %d %d: Wep_Slide, Wep_Extra, Wep_Trigger, Wep_Root; the depth pass the same, its dots %d) %d; the "
                                      "buffers %u and %u bytes %d; the body's vertices by entry %d %d %d %d, the most the frame's (%d) %d; its magazines' six draws: %d "
                                      "there, %d with Wep_Mag and Wep_Mag_Ammo where the rows have them and their buffers' sizes",
                  body.size() > 3 ? body[0] : -1, body.size() > 3 ? body[1] : -1, body.size() > 3 ? body[2] : -1, body.size() > 3 ? body[3] : -1,
                  dots.empty() ? -1 : dots[0], lines, kIndexBytes, kVertexBytes, sizes, per[0], per[1], per[2], per[3], kFrameBone, m.ok && most == kFrameBone,
                  magsThere, magsRight);
    if (magsThere < 6)
        Skip("M1", "not all of the MP7's magazines' dumps in " + files + " (" + kMakeMags + ")");
    Check(lines && sizes && m.ok && most == kFrameBone && magsRight == magsThere, "M1", what);
}

void M2(const std::string& dir) {
    const std::string files = dir + "\\gamemesh\\mp7_1p_mesh\\";
    float rests[4][12];
    Rests(rests);
    const float* restOf[4] = {rests[0], rests[1], rests[2], rests[3]};
    const Mesh m = LoadMesh(files + "mesh_24186_0_", kBody, kBodyStart, restOf, 4);
    if (!m.ok) {
        Skip("M2", "no MP7 body dump " + files + "mesh_24186_0_* (" + kMakeMesh + ")");
        return;
    }
    // The muzzle: the frame's furthest forward, and the middle of its last centimetre.
    const Box frame = BoxOf(m, [](const float*, int b) { return b == kFrameBone; });
    const Box ring = BoxOf(m, [&](const float* q, int b) { return b == kFrameBone && q[2] > frame.hi[2] - 0.010f; });
    const float ringX = (ring.lo[0] + ring.hi[0]) * 0.5f, ringY = (ring.lo[1] + ring.hi[1]) * 0.5f;
    const bool muzzle = Near(frame.hi[2], kMuzzle[2], 0.001f) && Near(ringX, kMuzzle[0], 0.001f) && Near(ringY, kMuzzle[1], 0.001f);
    // The port: inside the frame's outline at its place, on the gun's right.
    const Box outline = BoxOf(m, [](const float* q, int b) { return b == kFrameBone && std::fabs(q[2] - kPort[2]) < 0.01f && std::fabs(q[1] - kPort[1]) < 0.01f; });
    const bool port = outline.n > 0 && kPort[0] > outline.lo[0] && kPort[0] < outline.hi[0] && kPort[0] < 0.0f;
    // The T handle's bar: its ears out of both sides (past 1 cm), their middle.
    const Box ears = BoxOf(m, [](const float* q, int b) { return b == kHandleBone && std::fabs(q[0]) > 0.01f; });
    const float bar[3] = {(ears.lo[0] + ears.hi[0]) * 0.5f, (ears.lo[1] + ears.hi[1]) * 0.5f, (ears.lo[2] + ears.hi[2]) * 0.5f};
    const bool handle = ears.n > 20 && Distance(bar, kLever) <= 0.001f;
    // The rear sight's ears: the first of the gun within 1 cm of its sights' line ahead of the eye.
    float first = 9.0f;
    for (size_t v = 0; v < m.bone.size(); ++v) {
        const float* q = m.At(v);
        if (q[2] > kEyeZ && std::fabs(q[0] - kSights[0]) < 0.01f && std::fabs(q[1] - kSights[1]) < 0.01f)
            first = std::min(first, q[2]);
    }
    const bool rear = Near(first, kRearZ, 0.001f);
    // The release: on the receiver's left side there (the frame's vertices within 1 cm of its height and length: their furthest left).
    const Box side = BoxOf(m, [](const float* q, int b) {
        return b == kFrameBone && std::fabs(q[2] - kBoltRelease[2]) < 0.01f && std::fabs(q[1] - kBoltRelease[1]) < 0.01f;
    });
    const bool release = side.n > 0 && Near(side.hi[0], kBoltRelease[0], 0.001f);
    // The magazines: in their own vertices' space, and the regular one seated by its rest (its rounds by theirs), with the grip.
    const float* magRests[2] = {kMagRest, kRoundsRest};     // (576/468 and 816/0: the magazine its entry 0)
    const float* roundsRests[2] = {kRoundsRest, kMagRest};  // (468/0: the rounds its entry 0)
    const Mesh magOwn = LoadMesh(files + "mesh_576_468_", kMagCount, kMagStart), extOwn = LoadMesh(files + "mesh_816_0_", kExtMagCount, kExtMagStart);
    const Mesh mag = LoadMesh(files + "mesh_576_468_", kMagCount, kMagStart, magRests, 2), ext = LoadMesh(files + "mesh_816_0_", kExtMagCount, kExtMagStart, magRests, 2);
    const Mesh rounds = LoadMesh(files + "mesh_468_0_", kRoundsCount, kRoundsStart, roundsRests, 2);
    if (!magOwn.ok || !extOwn.ok || !rounds.ok) {
        Skip("M2", "no MP7 magazine dumps in " + files + " (" + kMakeMags + ")");
        char what[600];
        std::snprintf(what, sizeof(what), "the frame's furthest z %.4f, its last centimetre's middle (%.4f %.4f): the muzzle %d; the port inside the frame on its right %d; "
                                          "the T handle's bar (%.4f %.4f %.4f) %d; the rear ears at z %.4f (the rows' %.4f) %d; the release on the left side (x %.4f) %d",
                      frame.hi[2], ringX, ringY, muzzle, port, bar[0], bar[1], bar[2], handle, first, kRearZ, rear, side.hi[0], release);
        Check(muzzle && port && handle && rear && release, "M2", what);
        return;
    }
    const Box own = BoxOf(magOwn, [](const float*, int b) { return b == kMagBone; }), extBox = BoxOf(extOwn, [](const float*, int b) { return b == kExtMagBone; });
    float boxOff = 0.0f;
    for (int i = 0; i < 3; ++i)
        boxOff = std::max({boxOff, std::fabs(own.lo[i] - kBoxMin[i]), std::fabs(own.hi[i] - kBoxMax[i]), std::fabs(extBox.lo[i] - kExtBoxMin[i]),
                           std::fabs(extBox.hi[i] - kExtBoxMax[i])});
    const Box seated = BoxOf(mag, [](const float*, int b) { return b == kMagBone; });
    const Box tops = BoxOf(mag, [&](const float* q, int b) { return b == kMagBone && q[1] > seated.hi[1] - 0.004f; });
    const Box base = BoxOf(mag, [&](const float* q, int b) { return b == kMagBone && q[1] < seated.lo[1] + 0.01f; });
    const float topMiddle[3] = {(tops.lo[0] + tops.hi[0]) * 0.5f, seated.hi[1], (tops.lo[2] + tops.hi[2]) * 0.5f};
    const float grab[3] = {(base.lo[0] + base.hi[0]) * 0.5f, (base.lo[1] + base.hi[1]) * 0.5f, (base.lo[2] + base.hi[2]) * 0.5f};
    const float corner[3] = {0.0f, kBoxMax[1], kBoxMax[2]};
    float hook[3];
    Apply(kMagRest, corner, hook);
    const float heelCorner[3] = {0.0f, seated.lo[1], seated.lo[2]};
    // Its mouth: its top drawn down its own rake (the seat's y axis) this far clears the grip's lowest (the frame's vertices under the receiver there).
    const Box grip = BoxOf(m, [&](const float* q, int b) { return b == kFrameBone && q[2] > seated.lo[2] - 0.01f && q[2] < seated.hi[2] + 0.01f && q[1] < -0.05f; });
    const float cleared = kTop[1] + kMouth * kMagRest[5];
    const Box roundsBox = BoxOf(rounds, [](const float*, int b) { return b == kRoundsBone; });
    const Box extSeated = BoxOf(ext, [](const float*, int b) { return b == kExtMagBone; });
    const bool magOk = boxOff <= 0.001f && Distance(topMiddle, kTop) <= 0.001f && Distance(grab, kGrab) <= 0.001f && Distance(hook, kHook) <= 0.001f &&
                       Distance(heelCorner, kHeel) <= 0.005f && grip.n > 0 && Near(cleared, grip.lo[1], 0.001f) && seated.Holds(roundsBox.lo, 0.0005f) &&
                       seated.Holds(roundsBox.hi, 0.0005f) && Near(extSeated.hi[1], seated.hi[1], 0.001f) && extSeated.lo[1] < seated.lo[1] - 0.05f;
    char what[1500];
    std::snprintf(what, sizeof(what), "the frame's furthest z %.4f, its last centimetre's middle (%.4f %.4f): the muzzle %d; the port inside the frame on its right %d; "
                                      "the T handle's bar (%.4f %.4f %.4f) %d; the rear ears at z %.4f (the rows' %.4f) %d; the release on the left side (x %.4f) %d; the "
                                      "magazines' own boxes the rows' to %.2f mm; seated: its top (%.4f %.4f %.4f), its grab at its base (%.4f %.4f %.4f), its hook "
                                      "(%.4f %.4f %.4f), its heel %.1f mm from its back bottom corner, its top drawn %.0f mm down its rake at y %.4f, the grip's lowest "
                                      "%.4f; its rounds inside it; the extended one's top %.4f, its bottom %.4f (the regular's %.4f): %d",
                  frame.hi[2], ringX, ringY, muzzle, port, bar[0], bar[1], bar[2], handle, first, kRearZ, rear, side.hi[0], release, boxOff * 1000.0f,
                  topMiddle[0], topMiddle[1], topMiddle[2], grab[0], grab[1], grab[2], hook[0], hook[1], hook[2], Distance(heelCorner, kHeel) * 1000.0f,
                  -kMouth * 1000.0f, cleared, grip.lo[1], extSeated.hi[1], extSeated.lo[1], seated.lo[1], magOk);
    Check(muzzle && port && handle && rear && release && magOk, "M2", what);
}

// "24186: the view in its bone <b>: eye (x y z), forward (x y z), the game's FOV f" from the zoomed scan.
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
    const std::string files = dir + "\\gamemesh\\mp7_1p_mesh\\";
    const Mesh dots = LoadMesh(files + "mesh_108_24186_", kDotsCount, kDotsStart);  // (on the frame, at rest the identity)
    const std::string scan = ReadFile(dir + "\\survey\\MP7_zoom.txt");
    float eye[3] = {}, forward[3] = {}, fov = 0.0f;
    const bool haveScan = !scan.empty() && ViewLine(scan, kFrameBone, eye, forward, fov);
    if (!dots.ok)
        Skip("M3", "no MP7 dots dump " + files + "mesh_108_24186_* (" + kMakeMesh + ")");
    if (!haveScan)
        Skip("M3", "no zoomed line in " + dir + "\\survey\\MP7_zoom.txt (the main session's drawscan 40, zoomed, in Comrades)");
    if (!dots.ok || !haveScan)
        return;
    // Its dots: the front one (its 13 vertices forward), the rear pair (either side): their middles.
    const Box front = BoxOf(dots, [](const float* q, int) { return q[2] > 0.3f; });
    const Box left = BoxOf(dots, [](const float* q, int) { return q[2] < 0.3f && q[0] > 0.0f; }), right = BoxOf(dots, [](const float* q, int) { return q[2] < 0.3f && q[0] < 0.0f; });
    const float fx = (front.lo[0] + front.hi[0]) * 0.5f, fy = (front.lo[1] + front.hi[1]) * 0.5f, fz = (front.lo[2] + front.hi[2]) * 0.5f;
    const float lx = (left.lo[0] + left.hi[0]) * 0.5f, rx = (right.lo[0] + right.hi[0]) * 0.5f;
    const float ry = (left.lo[1] + left.hi[1] + right.lo[1] + right.hi[1]) * 0.25f, rz = (left.lo[2] + left.hi[2] + right.lo[2] + right.hi[2]) * 0.25f;
    const float rearX = (lx + rx) * 0.5f;
    const float up = std::atan((ry - fy) / (fz - rz)) / kDegree, sideways = std::atan((rearX - fx) / (fz - rz)) / kDegree;
    const bool line = front.n == 13 && left.n == 13 && right.n == 13 && Near(fy, kSights[1], 0.001f) && Near(ry, kSights[1], 0.001f) && Near(fx, kSights[0], 0.001f) &&
                      Near(rearX, kSights[0], 0.001f) && Near(fz, kFrontDotZ, 0.001f) && Near(rz, kRearDotZ, 0.001f) && Near(lx, kRearDotX, 0.001f) &&
                      Near(-rx, kRearDotX, 0.001f) && std::fabs(up - kUp) <= 0.1f && std::fabs(sideways - kRight) <= 0.2f;
    // The eye on that line: its distance from it at its own z (the line level: its height and side), and the rows' own copy of the scan's line.
    const float lineY = fy + (ry - fy) * (fz - eye[2]) / (fz - rz), lineX = fx + (rearX - fx) * (fz - eye[2]) / (fz - rz);
    const float off = std::sqrt((eye[0] - lineX) * (eye[0] - lineX) + (eye[1] - lineY) * (eye[1] - lineY));
    bool rows = Near(fov, 40.0f, 0.01f) && Near(eye[2], kEyeZ, 0.0005f);
    for (int i = 0; i < 3; ++i)
        rows = rows && Near(eye[i], kScanEye[i], 0.0005f) && Near(forward[i], kScanForward[i], 0.0005f);
    // The same eye in its other bones: the frame's through each one's rest (the stock's a turn: read as the palette has it, rows).
    float rests[4][12];
    Rests(rests);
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
    char what[900];
    std::snprintf(what, sizeof(what), "its irons' two dots: the front (%.4f %.4f %.4f), the rear pair at x %.4f and %.4f, (%.4f %.4f %.4f) their middle: %.3f degrees up, "
                                      "%.3f sideways; the rows' line %d; the game's zoomed eye (%.3f %.3f %.3f), forward (%.4f %.4f %.4f), FOV %.2f: the rows' scan %d, "
                                      "%.2f mm off the dots' line (1.5 wanted: kEyeMeasured, its kHeldEyes row); in the handle's, the stock's and the trigger's bones "
                                      "the frame's through their rests to %.2f mm and %.4f %d",
                  fx, fy, fz, lx, rx, rearX, ry, rz, up, sideways, line, eye[0], eye[1], eye[2], forward[0], forward[1], forward[2], fov, rows, off * 1000.0f,
                  worstEye * 1000.0f, worstForward, others && worstEye <= 0.0015f && worstForward <= 0.002f);
    Check(line && rows && off <= 0.0015f && kEyeMeasured && others && worstEye <= 0.0015f && worstForward <= 0.002f, "M3", what);
}

// ---------------------------------------------------------------- B: its magazine by hand refused (skin.cpp's rules; their text pinned in S1)

void B1() {
    // HeldMagGun: a row with reloadUnfitted and no standInReload gives no magazine (its reload the game's own) but for "unfitted 1"; UnfittedRowsRefused:
    // every row whose magazine has no fitted hold is one. So input.cpp's X (a button gun's drop, only through HeldMagGun) isn't reached: X held is the
    // game's reload.
    const bool noHand = kMag.hold == nullptr && kMag.fingers == nullptr && kMag.way == nullptr && kMag.leverHold == nullptr && kMag.leverUnderHold == nullptr;
    const bool reloadUnfitted = !kReloadMeasured, standInReload = false;
    const auto heldMagGun = [&](bool unfitted) { return reloadUnfitted && !standInReload && !unfitted ? nullptr : &kMag; };
    const bool refused = heldMagGun(false) == nullptr && heldMagGun(true) == &kMag;
    char what[400];
    std::snprintf(what, sizeof(what), "no fitted hand on its magazine, handle or bolt %d; its row reloadUnfitted (kReloadMeasured false) %d: HeldMagGun gives none %d (but "
                                      "for a scripted test's unfitted 1), its line naming \"%s\"; X held the game's reload",
                  noHand, reloadUnfitted, refused, kReloadDoc);
    Check(noHand && reloadUnfitted && refused, "B1", what);
}

void B2() {
    // skin.cpp's NoteMagDraws and the guard of HeldMagGun for a row with partRequired (kMp7Bones), as they are there: a clock in ms.
    struct Bones {
        unsigned partCount, partStart, partDepthCount, partDepthStart, roundsCount, roundsStart;
        unsigned altPartCount, altPartStart, altRoundsCount, altRoundsStart, altPartDepthCount, altPartDepthStart;
    };
    const Bones mag{kMagCount, kMagStart, kMagDepthCount, kMagDepthStart, kRoundsCount, kRoundsStart,
                    kExtMagCount, kExtMagStart, kExtRoundsCount, kExtRoundsStart, kExtDepthCount, kExtDepthStart};
    const auto isAlt = [&](unsigned count, unsigned start) {
        return (mag.altPartCount && count == mag.altPartCount && start == mag.altPartStart) ||
               (mag.altRoundsCount && count == mag.altRoundsCount && start == mag.altRoundsStart) ||
               (mag.altPartDepthCount && count == mag.altPartDepthCount && start == mag.altPartDepthStart);
    };
    unsigned long long part = 0, alt = 0;
    const auto note = [&](unsigned count, unsigned start, unsigned long long now) {
        if (mag.partCount && count == mag.partCount && start == mag.partStart)
            part = now;
        else if (isAlt(count, start))
            alt = now;
    };
    const auto refuses = [&](unsigned long long now) { return !part || now - part > 2000 || (alt && now - alt <= 2000); };
    // None drawn: refused. Its rounds and its depth pass alone: still refused (they note nothing).
    bool ok = refuses(10000);
    note(kRoundsCount, kRoundsStart, 10000), note(kMagDepthCount, kMagDepthStart, 10000);
    ok = ok && refuses(10000) && part == 0 && alt == 0;
    // Its own magazine drawn: worked; 2 s on, still; 2.001 s on, refused.
    note(kMagCount, kMagStart, 10000);
    ok = ok && !refuses(10000) && !refuses(12000) && refuses(12001);
    // Drawn again, then the extended one's (each of its three draws): refused for 2 s from that draw, worked after.
    bool eachAlt = true;
    const unsigned alts[3][2] = {{kExtMagCount, kExtMagStart}, {kExtRoundsCount, kExtRoundsStart}, {kExtDepthCount, kExtDepthStart}};
    unsigned long long t = 20000;
    for (const auto& a : alts) {
        part = alt = 0;
        note(kMagCount, kMagStart, t);
        note(a[0], a[1], t + 100);
        eachAlt = eachAlt && refuses(t + 200) && refuses(t + 2100);
        note(kMagCount, kMagStart, t + 2150);
        eachAlt = eachAlt && !refuses(t + 2200);
        t += 10000;
    }
    // The regular rounds (468/0) and the extended rounds (468/816): the same count, told apart by their starts.
    part = alt = 0;
    note(kRoundsCount, kRoundsStart, 50000);
    const bool apart = alt == 0 && part == 0 && kRoundsCount == kExtRoundsCount && kRoundsStart != kExtRoundsStart;
    char what[400];
    std::snprintf(what, sizeof(what), "its magazine by hand (once in) only with its own drawn in the last 2 s: none, its rounds or its depth pass alone refused, its own "
                                      "drawn worked till 2 s on %d; each of the extended one's three draws refuses it for 2 s %d; the two rounds' draws (468) told apart by "
                                      "their starts %d",
                  ok, eachAlt, apart);
    Check(ok && eachAlt && apart, "B2", what);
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
    const bool row = Has(skin, "#include \"mp7rows.h\"") &&
                     Has(skin, "{mp7rows::kBody, mp7rows::kFrameBone, mp7rows::kUp, {mp7rows::kSights[0], mp7rows::kSights[1], mp7rows::kSights[2]},") &&
                     Has(skin, "{mp7rows::kMuzzle[0], mp7rows::kMuzzle[1], mp7rows::kMuzzle[2]}, {mp7rows::kPort[0], mp7rows::kPort[1], mp7rows::kPort[2]},") &&
                     Has(skin, "{mp7rows::kRightPalm[0], mp7rows::kRightPalm[1], mp7rows::kRightPalm[2]},") &&
                     Has(skin, "{mp7rows::kLeftPalm[0], mp7rows::kLeftPalm[1], mp7rows::kLeftPalm[2]}, &kMp7Bones, mp7rows::kDepth, mp7rows::kSpreadRow,") &&
                     Has(skin, "mp7rows::kShape, mp7rows::kBodyStart, -1, 0, mp7rows::kRight, !mp7rows::kPalmsMeasured, !mp7rows::kEyeMeasured, kOptInMp7,") &&
                     Has(skin, "     !mp7rows::kReloadMeasured},");
    const bool bones = Has(skin, "constexpr HeldMagBones kMp7Bones{.gun = &mp7rows::kMag, .colour = -1, .spareColour = -1, .roundsCount = mp7rows::kRoundsCount,") &&
                       Has(skin, ".roundsStart = mp7rows::kRoundsStart, .rounds = mp7rows::kRoundsBone, .depth = {-1, -1}, .spareDepth = -1,") &&
                       Has(skin, ".partCount = mp7rows::kMagCount,") && Has(skin, ".partStart = mp7rows::kMagStart, .partBone = mp7rows::kMagBone, .partDepthCount = mp7rows::kMagDepthCount,") &&
                       Has(skin, ".partDepthStart = mp7rows::kMagDepthStart, .partDepth = {mp7rows::kDepthMagBone, mp7rows::kDepthRoundsBone},") &&
                       Has(skin, ".partRequired = true, .altPartCount = mp7rows::kExtMagCount, .altPartStart = mp7rows::kExtMagStart,") &&
                       Has(skin, ".altRoundsCount = mp7rows::kExtRoundsCount, .altRoundsStart = mp7rows::kExtRoundsStart,") &&
                       Has(skin, ".altPartDepthCount = mp7rows::kExtDepthCount, .altPartDepthStart = mp7rows::kExtDepthStart,") &&
                       Has(skin, ".altPartDepth = {mp7rows::kExtDepthMagBone, mp7rows::kExtDepthRoundsBone}, .reloadDoc = mp7rows::kReloadDoc};");
    // The rules B1 and B2 run: their text as skin.cpp has it.
    const bool rules = Has(skin, "    return (mag.altPartCount && count == mag.altPartCount && start == mag.altPartStart) ||\n"
                                 "           (mag.altRoundsCount && count == mag.altRoundsCount && start == mag.altRoundsStart) ||\n"
                                 "           (mag.altPartDepthCount && count == mag.altPartDepthCount && start == mag.altPartDepthStart);") &&
                       Has(skin, "    if (!mag.partRequired)\n        return;\n    if (mag.partCount && count == mag.partCount && start == mag.partStart)\n"
                                 "        g_magPartSeenAt.store(now, std::memory_order_relaxed);\n    else if (IsAltMagDraw(mag, count, start))\n"
                                 "        g_magAltSeenAt.store(now, std::memory_order_relaxed);") &&
                       Has(skin, "            NoteMagDraws(*mag, count, start, now);") && Has(skin, "    if (mag && mag->partRequired) {") &&
                       Has(skin, "        if (!part || now - part > 2000 || (alt && now - alt <= 2000)) {") &&
                       Has(skin, "    if (kind.reloadUnfitted && !kind.standInReload && !g_unfitted.load(std::memory_order_relaxed)) {") &&
                       Has(skin, "kind.mag && kind.mag->reloadDoc ? kind.mag->reloadDoc : \"docs/research/scar-h.md 10.2\"") &&
                       Has(skin, "static_assert(UnfittedRowsRefused(), ") && Has(skin, "           IsAltMagDraw(mag, count, start);");
    const bool sites[9] = {
        // Its default in one place (the review of 2026-12-09, as asvaltest A7 holds the AS Val's): mp7rows::kOnByDefault where g_mp7 starts, where it goes
        // back with no weapon.txt and what a read with no line takes, none of them a bare true, false, 1 or 0.
        Has(skin, "std::atomic<bool> g_mp7{mp7rows::kOnByDefault};") && !Has(skin, "g_mp7{true}") && !Has(skin, "g_mp7{false}"),
        Has(skin, "g_mp7.store(mp7rows::kOnByDefault, std::memory_order_relaxed);") && !Has(skin, "g_mp7.store(true") && !Has(skin, "g_mp7.store(false"),
        Has(skin, "    int mp7 = mp7rows::kOnByDefault ? 1 : 0;") && !Has(skin, "int mp7 = 1;") && !Has(skin, "int mp7 = 0;"),
        Has(skin, "if (const char* mw = weaponwords::WordAt(line, \"mp7\")) {"),
        Has(skin, "if (g_mp7.exchange(mp7 != 0) != (mp7 != 0)) {") &&
            Has(skin, "(mp7 != 0) == mp7rows::kOnByDefault ? (mp7 ? \", the default\" : \", or no line: the default\") : \"\";") &&
            Has(skin, "Log(\"Held gun: the MP7 the game's own, as before it (its hold and its reload: weapon.txt mp7 0%s)\", byDefault);") &&
            Has(skin, "Log(\"Held gun: the MP7 held and worked by the mod (weapon.txt mp7 1%s: its hold,") &&
            Has(skin, "Log(\"Held gun: the MP7 held by the mod (weapon.txt mp7 1%s: its hold,") && !Has(skin, "weapon.txt mp7 1, the default"),
        Has(skin, "constexpr int kOptInF2000 = kOptInAsVal + 1, kOptInG36c = kOptInF2000 + 1, kOptInSg553 = kOptInG36c + 1, kOptInMp7 = kOptInSg553 + 1,"),
        Has(skin, "case kOptInMp7:\n        return g_mp7.load(std::memory_order_relaxed);"),
        Has(skin, "!mp7rows::kEyeMeasured, kOptInMp7,"),
        Has(skin, "{kOptInMp7, mp7rows::kBody, mp7rows::kEyeMeasured, mp7rows::kReloadMeasured},"),
    };
    int site = 0;
    for (bool s : sites)
        site += s;
    const bool parts = Has(skin, "{mp7rows::kBody, mp7rows::kDotsCount, mp7rows::kDotsStart},") && Has(skin, "{mp7rows::kBody, mp7rows::kEyeZ, mp7rows::kRearZ},");
    const bool spread = Has(skin, "mp7rows::kSpeed},  // the MP7 (mp7rows::kSpreadRow)") && Has(skin, "\"mp7rows.h's spread row is the MP7's\"") &&
                        Has(skin, "sg553rows::kSpreadRow + 1 == mp7rows::kSpreadRow && ") &&
                        (Has(skin, "std::size(kGuns) == mp7rows::kSpreadRow + 1,") || Has(skin, "mp7rows::kSpreadRow + 1 == "));  // (the table's last, or a row after it)
    const std::string speeds = Function(skin, "bool IsBulletSpeed(float v) {");
    const bool listed = Has(speeds, "if (v == 430.0f || v == 390.0f)") && !Has(speeds, "420.0f");
    const bool well = Has(skin, ": std::strcmp(shape, \"mp7\") == 0    ? -mp7rows::kMag.mouth");
    char what[700];
    std::snprintf(what, sizeof(what), "skin.cpp: its kHeldKinds row of its header's constants (reloadUnfitted, its reload's own note) %d, its HeldMagBones (its "
                                      "magazine's socket, partRequired, the extended one's draws) %d, the rules B1 and B2 run, as there %d, the word's nine sites (its "
                                      "default mp7rows::kOnByDefault, %s, in the flag, its reset and a read with no line, never a bare value; its change line's \"the "
                                      "default\" by it) %d of 9, kHeldParts' dots row and its kHeldEyes row %d, its scatter row and asserts (the chain's last) %d, "
                                      "IsBulletSpeed's 390 and never 420 %d, the well's line %d",
                  row, bones, rules, mp7rows::kOnByDefault ? "on" : "off", site, parts, spread, listed, well);
    Check(row && bones && rules && site == 9 && parts && spread && listed && well, "S1", what);
}

void S2(const std::string& src) {
    const std::string tools = src + "\\..\\tools";
    const bool name = std::strcmp(gunprofile::NameOf("mp7"), "MP7") == 0 && gunprofile::RowOf("mp7") == gunprofile::RowOf("sg553") + 1;
    // Its shape: the frame with its T handle left out, its stock kept turned as it rests (the critic's 10th), its trigger at rest.
    const shaperecipes::Recipe* recipe = shaperecipes::Find("mp7");
    bool shape = recipe && recipe->frameBone == kFrameBone && std::strcmp(recipe->leaveOut, "0") == 0 && recipe->drawCount == 1 &&
                 recipe->draws[0].count == kBody && recipe->draws[0].start == kBodyStart && recipe->draws[0].ibBytes == kIndexBytes &&
                 recipe->draws[0].vbBytes == kVertexBytes && recipe->draws[0].bones == 4 && recipe->draws[0].restCount == 2;
    if (shape) {
        const shaperecipes::Rest& stock = recipe->draws[0].rest[0];
        const shaperecipes::Rest& trigger = recipe->draws[0].rest[1];
        shape = stock.bone == kStockBone && stock.turned && stock.at[0] == kStockRest[3] && stock.at[1] == kStockRest[7] && stock.at[2] == kStockRest[11] &&
                trigger.bone == kTriggerBone && !trigger.turned && trigger.at[0] == kTriggerRest[0] && trigger.at[1] == kTriggerRest[1] &&
                trigger.at[2] == kTriggerRest[2];
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                shape = shape && stock.turn[i * 3 + j] == kStockRest[i * 4 + j];
    }
    const gunbodies::Body* body = gunbodies::For("mp7");
    const bool fitted = body && body->spec && body->spec->capacity == 20 && body->spec->massRound == 0.0064f && body->spec->massEmpty == 1.9f &&
                        Near(body->hullMax[2], kMuzzle[2], 0.001f) && body->spec->hullPoints > 8;
    const bool sound = magsound::Of("mp7") == magsound::Stuff::kPlastic;
    const recoilguns::Row* r = RecoilRow();
    const bool recoil = r && r->body == kBody && r->shape && std::strcmp(r->shape, "mp7") == 0 && r->kind == recoil::Kind::kSmg && r->magazine == 21 &&
                        r->speed == kSpeed;
    const std::string loose = ReadText(src + "\\loose.cpp"), casings = ReadText(src + "\\casings.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv"),
                      sounds = ReadText(tools + "\\gamesounds.cpp"), holdpic = ReadText(tools + "\\holdpic.cpp"), fit = ReadText(tools + "\\gunbodyfit.cpp"),
                      speeds = ReadText(tools + "\\bulletspeedtest.cpp"), input = ReadText(src + "\\input.cpp");
    if (loose.empty() || casings.empty() || kick.empty() || sounds.empty() || holdpic.empty() || fit.empty() || speeds.empty() || input.empty()) {
        Skip("S2", "the sources not all there (" + src + ", " + tools + ")");
        return;
    }
    char want[400];
    std::snprintf(want, sizeof(want), "{\"mp7\", {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, 0.0f, 0.0f, 0.05f, 0.0064f, 20, 1.15f},", kBoxMin[0], kBoxMin[1],
                  kBoxMin[2], kBoxMax[0], kBoxMax[1], kBoxMax[2]);
    const bool looseRow = Has(loose, want);
    std::snprintf(want, sizeof(want), "{\"mp7\", casings::k9, {%.3ff, %.3ff, %.3ff}, {%.1ff, %.1ff, %.1ff}, {%.1ff, %.1ff, %.1ff},", kPort[0], kPort[1], kPort[2],
                  kPortTurn[0], kPortTurn[1], kPortTurn[2], kPortZoomTurn[0], kPortZoomTurn[1], kPortZoomTurn[2]);
    const bool casing = Has(casings, want);
    std::snprintf(want, sizeof(want), "MP7\tweapons/mp7/mp7\tsmg\t%u\tmp7\tphysics\t0.5\t-\t0.5\t-\t-\t0\tauto\t0.9\t0.25\t0.1\t1\t0\t-\t-\t", kBody);
    const bool kickLine = Has(kick, want);
    // No clip of its own till its reload by hand is in (its waves read, no cuts: mp7rows.h).
    const bool clips = !Has(sounds, "\"mp7\", kMp7") && !Has(sounds, "{\"mag_out\", \"mp7\"") && !Has(sounds, "{\"bolt\", \"mp7\"");
    std::snprintf(want, sizeof(want), "{\"mp7\", \"MP7_partial_gloves.bin\", %u, %u, \"mesh_24186_0_\", %d, {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, false},", kBody,
                  kBodyStart, kFrameBone, kRightPalm[0], kRightPalm[1], kRightPalm[2], kLeftPalm[0], kLeftPalm[1], kLeftPalm[2]);
    const bool hold = Has(holdpic, want);
    const bool fitRow = Has(fit, "{\"mp7\", \"MP7\", \"Mp7\", 24186, 0, 3, 3, 1u << 0, 1.9f, 0.0064f, 20, 1.0f, kPolymer, false, {}, {}, {}},");
    const bool bullets = Has(speeds, "constexpr float kStreetSpeeds[] = {430, 390};");
    const bool x = Has(input, "if (const handmag::Gun* gun = skin::HeldMagGun(); gun && gun->button) {");
    char what[800];
    std::snprintf(what, sizeof(what), "gunprofile's name after the SG 553's %d; its shape's recipe (frame 3, its T handle left out, its stock kept turned as it rests, its "
                                      "trigger) %d; its loose body (20 of 6.4 g, 1.9 kg, the hull to its muzzle) %d; its magazine polymer %d; recoilguns.h's row (its body, "
                                      "its shape, 21, 390 m/s) %d; loose.cpp's row %d, casings.cpp's (9 mm brass, flagged) %d, kick.tsv's physics line on its body %d; no "
                                      "clip of its own %d; holdpic's row %d, gunbodyfit's %d; bulletspeedtest's 390 %d; input.cpp's X for button guns, through HeldMagGun %d",
                  name, shape, fitted, sound, recoil, looseRow, casing, kickLine, clips, hold, fitRow, bullets, x);
    Check(name && shape && fitted && sound && recoil && looseRow && casing && kickLine && clips && hold && fitRow && bullets && x, "S2", what);
}

// ---------------------------------------------------------------- --rest

int WriteRest(const std::string& dir) {
    float rests[4][12];
    Rests(rests);
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    auto put = [&](unsigned count, unsigned start, std::initializer_list<const float*> entries) {
        // gamesounds --mesh's palette file: 1024 floats, each entry a 3x4 (the identity past the draw's own), its last 4 floats 0.
        std::vector<float> palette(1024, 0.0f);
        for (size_t b = 0; b < palette.size() / 12; ++b)
            std::memcpy(&palette[b * 12], identity, sizeof(identity));
        size_t b = 0;
        for (const float* e : entries)
            std::memcpy(&palette[b++ * 12], e, 12 * sizeof(float));
        const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
        if (!Exists(stem + "vb0.bin")) {
            std::printf("mp7test --rest: no dump %u/%u in %s (%s, %s, then copy them there)\n", count, start, dir.c_str(), kMakeMesh, kMakeMags);
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("mp7test --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    const bool ok = put(kBody, kBodyStart, {rests[0], rests[1], rests[2], rests[3]}) && put(kDepth, kDepth, {rests[0], rests[1], rests[2], rests[3]}) &&
                    put(kDotsCount, kDotsStart, {identity}) && put(kRoundsCount, kRoundsStart, {kRoundsRest, kMagRest}) &&
                    put(kMagCount, kMagStart, {kMagRest, kRoundsRest}) && put(kMagDepthCount, kMagDepthStart, {kRoundsRest, kMagRest}) &&
                    put(kExtMagCount, kExtMagStart, {kMagRest, kRoundsRest}) && put(kExtRoundsCount, kExtRoundsStart, {kRoundsRest, kMagRest}) &&
                    put(kExtDepthCount, kExtDepthStart, {kMagRest, kRoundsRest});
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
    std::printf("The MP7 as a held gun (offline): the recordings and dumps in %s, the sources in %s\n", dir.c_str(), src.c_str());
    const GunSpec g = Spec();
    T1();
    Recordings(dir, g);
    D1(dir, g);
    M1(dir);
    M2(dir);
    M3(dir);
    B1();
    B2();
    S1(src);
    S2(src);
    return Totals("mp7test");
}
