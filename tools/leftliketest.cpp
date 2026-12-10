// The left glove posed as the right one is (src/leftlike.h; weapon.txt "leftlikeright", on by default: hands.cpp poses the left glove by it), without the
// game. The owner, 2026-12-09, in the headset: his right hand's look, "the thickness and everything else", on his left. The game's two gloves are one
// model mirrored in x (the left adds a watch); since 2026-10-30 the left was posed wider than the right (its palm 1.15 across, its fingers 0.88 of their
// width, its cuff and forearm 1.075), the right at the glove's own proportions. With the word on the left is posed as the right: checked here, that the
// left so posed is the right's mirror image, that nothing of it is turned inside out, that every fitted hand keeps its shape, and that the word off is
// the old left's own posing exactly, with today's tables as they are (l13: those fitted again for the new hand drawn whole, at the wrist the old look's
// own). Matrices: three rows, rotation | translation. Since 2026-12-09 the new hand is every glove's (the owner: "Well this new hand has to be the
// default now"): handpose's own unspecified slim is all of it, the old 0.88 given outright (leftlike::kOldSlim) where the word is off, and the right
// glove's fitted tables drawn whole with the word too (at its own proportions, freehands.txt rightwidth 1 1).
//   l1 word off   leftlike's numbers with the word off are the old left's: Width(false, w) w, Slim(false, s) s (none: kOldSlim, 0.88), SkinTables(false,
//                 b) b, Skinned(false, t) t itself; the right's tables whole with the word at rightwidth 1 1 only; Pose at them bit for bit Pose as the old
//                 left was posed (grip.txt's 1.15, handpose's own slim then 0.88, pinned through Tune) for 3000 hands, and handpose's own unspecified slim
//                 now bit for bit 1; the cuff on the forearm (CuffWiden at PlaceForearms' width) bit for bit the old one at every share of the handguard,
//                 and the identity exactly with the word on
//   l2 mirror     3000 random hands, finite and not: the right glove as drawn (PoseRight at its own width and slim, 1 and 1) brought into the left's
//                 layout (RightToLeft) bit for bit the left posed with the word on (Pose at Width(true, ...) and Slim(true, ...); PoseSafe for a hand
//                 not finite) on all 23 bones, 5 too: both cuff bones the identity
//   l3 winding    every bone the left draws with the word on rigid, determinant 1 within 1e-3 and orthonormal within 1e-3: the 3000 hands, every shipped
//                 table through SkinTable and blended half way onto a relaxed hand about its joints (as hands.cpp blends them), the grenade launcher's
//                 tables rebased as hands.cpp rebases them: nothing mirrored, no face turned inside out, nothing for the culling
//   l4 surface    the gloves' mesh dump (mesh_13755_15051_vb0.bin and _ib.bin in the dump folder, read only; skipped without it), both gloves: the left
//                 (its watch, colour alpha 0, aside) skinned with the word's bones against the right skinned with PoseRight's and mirrored in x; each
//                 left vertex's distance to the right's surface: median <= 1.2 mm, 90% <= 3.0 mm, the most <= 8 mm, relaxed, pointing, half closed and
//                 a fist; today's (1.15, slim 0.88) beside, and the meshes as made
//   l5 tables     SkinTable over every shipped table the left draws (magposes, shellposes, rocketposes, m320carry, m224hold, the grenade launcher's
//                 recorded holds read from src\m320.cpp, the knife's and the machete's hands mirrored): a rigid one back bit for bit; a widened one
//                 rigid, each bone's turn against its parent's kept within 0.05 degrees, each knuckle moved by the widening's own shift within 0.1 mm;
//                 each fingertip's move printed, so the films know which grips moved most
//   l6 M320       the grenade launcher (src/m320.cpp itself linked): hands.cpp's rebase on the skinned carry the identity within 1e-4 (the carry drawn as
//                 fitted, without its widening); the recorded holds' rebase the same with and without SkinTable, bit for bit; the module's own reach
//                 for the carry (DrawnGloveFor, the palms as hands.cpp gives them) within 0.5 mm of the hand's middle as hands.cpp draws it in either
//                 hand, with the word (its table whole) and without (the left's old, the right's as made)
//   l7 wiring     src (run from the project folder or the worktree; skipped without it): hands.cpp reads the word once a frame and poses the left by it
//                 everywhere (grip.txt's width only where the word is off, and the old 0.88 given outright there; the M67's grip, joint by joint, at
//                 LeftWidth()), the left's V and magazine hold by leftlike.h's numbers with it, the right's magazine too at its own proportions, its V by
//                 hands.cpp's numbers; the right glove's fitted tables (held gun, shell, grenade launcher) whole with the word at rightwidth 1 1, as before
//                 without it; the bare left's shell pinch whole with the word; skin.cpp's reader takes "leftlikeright" and says it, skin.h declares it;
//                 hands.cpp's own numbers for the V and the magazine hold the ones l10 measures
//   l8 time       SkinTable of a widened table and Pose each under 20 microseconds (the best of 20 runs of 1000)
//   l9 listed     src\magposes (skipped without it): every hand table declared there in this test's list (so l3 and l5 check it); the widened ones
//                 (made on the widened glove, drawn through SkinTable with the word) only the 13 of that day's 25 that sink 1 mm or less drawn
//                 whole (tools/wholefit.cpp): a table fitted since is to be fitted at the glove's own width with the fingers whole (each fitter's
//                 default since 2026-12-09; handpose's own slim is all of it): rigid, drawn as fitted; each one fitted since named on a line of its
//                 own. The 12 of the 25 that sank more, and the 13 the merged lanes fitted on the old glove that day (the AS Val's lever from below,
//                 the twelve magazines held by their base), were fitted again so the same day (tools/refit.h: each by its own fitter's refit, from
//                 the table as fitted): rigid now. The street guns' ten (lane-streetguns-1209, merged after the refit: the F2000's, the SG 553's,
//                 the G36C's and the P90's, in src\magposes but included by their rows' headers) were fitted so on their lane: rigid as fitted,
//                 listed. Outside src\magposes (src\*.h and src\*.cpp): every hand table declared
//                 there one this test knows, the knife's and the machete's hands (kniferows.h) and the mortar's right hand rigid, drawn as recorded
//                 with the new hand; none in the Javelin's src\javelin.h or the AS Val's src\asvalrows.h (both read, so a missing file fails it, not
//                 passes). A lane's table not on this branch (src\scarhhook.h): read as text if it's here, every 3x4 in it rigid within 1e-3 or l9
//                 fails till it's fitted again (wanted); if it isn't: a note, not a failure
//   l10 holds     the M416's mesh dump and the gloves' (gun_vb0.bin, mesh_13755_15051_vb0.bin in the dump folder, read only; skipped without them):
//                 the two holds made of finger numbers rather than a table, on the meshes: the V on the charging handle (tools/leverv.h, the bounds
//                 of the fit of 2026-10-31) and the belly magazine (no vertex more than 1.5 mm in, magfit's limit), with the word (leftlike.h's
//                 numbers at its posing) and without it (today's); today's numbers at the word's posing beside, for the record
//   l11 paths     every way hands.cpp poses a glove or hands it a table, both hands, with the word (the default) and the right at rightwidth 1 1: the
//                 free fingers, the stand-in, the V and the magazine, the M67's grip (and flipped), every fitted table through SkinTable (and flipped),
//                 the grenade launcher's rebased on either palm, the bare left's shell pinch on its own palm, the pistol's bare holds, the knife's
//                 and the machete's holds (either hand), KeepOutOfGun's and the fallback's: every bone's determinant 1 within 1e-3, orthonormal
//                 within 1e-3
//   l12 word off  the old left bit for bit on every path that poses it (the free fingers, KeepOutOfGun, the fallback, the stand-in, the M67's grip
//                 at grip.txt's width and on bare skin) against the old calls with handpose's own slim pinned at the 0.88 it was
//   l13 word off  on the holds fitted again for the new hand (tools/refit.h, 2026-12-09): what the word off gives since, the old left's own posing
//                 with today's tables as they are: the 25 rigid, their wrist bones the identity, drawn as they are with the word off and the same
//                 with it on, as the old look draws the 21 holds rigid since before the word; on the gloves' mesh (skipped without it), the wrist
//                 straight, the cuff on the forearm at CuffWiden of the word's width: no crack (no two vertices of the left glove at one place in
//                 the mesh apart) and the wrist's step (across each edge of the wrist band, how far apart its ends are moved by being moved
//                 differently) with the word off on each the same within 0.05 mm as on those rigid holds, on the old look's free hand and on the
//                 13 still widened; with the word on 0.05 mm at most
// Usage: leftliketest [dump folder]   (where the gloves' and the M416's mesh dumps are, read only; the folder leftliketest.exe is in otherwise)
// The exit code is the number of failed checks.

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <limits>
#include <random>
#include <string>
#include <vector>

#include "../src/f2000rows.h"  // (the street guns' fitted tables come with their headers, not through magposes.h: lane-streetguns-1209)
#include "../src/g36crows.h"
#include "../src/grenaderows.h"
#include "../src/handpose.h"
#include "../src/kniferows.h"
#include "../src/leftlike.h"
#include "../src/m224hold.h"
#include "../src/m320.h"
#include "../src/m320carry.h"
#include "../src/magposes.h"
#include "../src/p90rows.h"
#include "../src/pistolposes.h"
#include "../src/rocketposes.h"
#include "../src/sg553rows.h"
#include "../src/shellposes.h"
#include "meshdump.h"
#include "leverv.h"

namespace {

constexpr int kBones = handpose::kBones, kRightBones = handpose::kRightBones, kRightFirst = handpose::kRightFirst;
constexpr float kNaN = std::numeric_limits<float>::quiet_NaN(), kInfinity = std::numeric_limits<float>::infinity();
constexpr float kFileWidth = 1.15f;  // grip.txt's leftwidth: the left glove's palm before the word (hands.cpp's g_leftWidth)
constexpr float kSpread = 0.7f;      // grip.txt's spread (hands.cpp's g_spread): the relaxed fingers apart
constexpr float kRigid = 1e-3f;      // SkinTable's own: a bone within this of determinant 1 is rigid (the tables are written to five places)
// hands.cpp's own numbers for the two holds made of finger numbers (fitted 2026-10-31 at the palm width 1.15 with the fingers slimmed; drawn so with the
// word off and on the right glove; l7 checks hands.cpp has them): the V on the M416's charging handle (FingersOnLever) and the belly magazine
// (FingersOnMagazine, then the thumb pressed on by kOnMagPress degrees times the hold's share).
constexpr float kLeverCurlToday[4] = {0.292f, 0.288f, 0.90f, 0.90f}, kLeverApartToday[4] = {16.4f, -15.6f, -14.4f, -16.8f};
constexpr float kLeverThumb = 0.30f, kLeverSpread = 0.4f;
constexpr float kOnMagToday[4] = {0.306f, 0.281f, 0.219f, 0.156f}, kOnMagThumb = 0.905f, kOnMagSpread = 0.314f;
constexpr float kOnMagThumbOut = 45.63f, kOnMagThumbRoll = 52.72f, kOnMagPress = -15.49f;
// The fitted hand tables made on the widened glove (the palm 1.15 across, the fingers slimmed) when the word came, 2026-12-09, that are still so: drawn
// through SkinTable with it, none sinking more than 1 mm drawn whole (tools/wholefit.cpp). The other 12 of that day's 25 sank more and were fitted again
// at the glove's own width with the fingers whole that day (rigid now: kKh2002Fingers, kM16a4Fingers, kM4a1Fingers, the M16A4's, the M4A1's and the
// Mk11's levers, the M240's, the PKP's and the RPK's levers from above, the shell's pinch, the launcher case's hold, the 40 mm round's carry). One
// fitted since is to be fitted at the glove's own width with the fingers whole (l9).
const char* const kWidenedToday[] = {
    "magposes::kAek971LeverUnderFingers", "magposes::kAk74LeverUnderFingers", "magposes::kAks74uLeverUnderFingers", "magposes::kAn94LeverUnderFingers",
    "magposes::kG3a3Fingers", "magposes::kKh2002LeverFingers", "magposes::kBeltPinchFingers", "magposes::kM240LeverUnderFingers",
    "magposes::kM249LeverOverFingers", "magposes::kM249LeverUnderFingers", "magposes::kPkpLeverUnderFingers", "magposes::kRpkLeverUnderFingers",
    "magposes::kSaiga12kLeverUnderFingers",
};
// Each left bone's finger (0 the thumb ... 4 the little finger, -1 the wrist and palm) and joints from the palm (handpose.cpp's own, as twintest has them).
constexpr int8_t kLeftFinger[kBones] = {-1, -1, 0, 4, -1, -1, 2, 2, 1, 1, 3, 3, 3, 4, 4, 1, 4, 0, 0, 1, 3, 2, 2};
constexpr int8_t kLeftDepth[kBones] = {0, 0, 3, 3, 0, 0, 0, 1, 0, 1, 3, 1, 0, 1, 0, 3, 2, 2, 1, 2, 2, 2, 3};
const char* const kFingerName[5] = {"thumb", "index", "middle", "ring", "little"};
// The gloves' draw in the mesh dump (tools/meshdump.h's numbers): its first index, its count, its vertices' offset and size.
constexpr int kGloveFirst = 15051, kGloveCount = 13755, kGloveOffset = 186288, kStride = 48;

using Table = float[kBones][12];
using RightTable = float[kRightBones][12];

int g_failed = 0, g_checks = 0;

void Check(bool ok, const char* format, ...) {
    ++g_checks;
    if (!ok)
        ++g_failed;
    char text[2048];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    std::printf("%s %s\n", ok ? "ok  " : "FAIL", text);
}

void Skip(const char* format, ...) {
    char text[600];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    std::printf("skip %s\n", text);
}

// ---- Matrices: three rows, rotation | translation ----
const float kIdentity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};

// a after b (hands.cpp's; out may be either).
void Compose(const float* a, const float* b, float* out) {
    float r[12];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        r[i * 4 + 3] += a[i * 4 + 3];
    }
    std::memcpy(out, r, sizeof(r));
}

void Apply(const float* m, const float* p, float* out) {
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
    std::memcpy(out, r, sizeof(r));
}

float Det(const float* m) {
    return m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
}

// How far a turn is from orthonormal: the largest element of R Rt - I.
float OffOrthonormal(const float* m) {
    float worst = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            const float dot = m[i * 4] * m[j * 4] + m[i * 4 + 1] * m[j * 4 + 1] + m[i * 4 + 2] * m[j * 4 + 2];
            worst = std::max(worst, std::fabs(dot - (i == j ? 1.0f : 0.0f)));
        }
    return worst;
}

bool Finite(const float* v, size_t n) {
    for (size_t i = 0; i < n; ++i)
        if (!std::isfinite(v[i]))
            return false;
    return true;
}

float MostApart(const float* a, const float* b, size_t n) {
    float worst = 0.0f;
    for (size_t i = 0; i < n; ++i)
        worst = std::max(worst, std::fabs(a[i] - b[i]));
    return worst;
}

float Distance(const float* a, const float* b) {
    const float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    return std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}

// Any 3x4's inverse (hands.cpp's: a glove's palm may be widened). False if it has none.
bool Invert(const float* m, float* out) {
    const float a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g = m[8], h = m[9], k = m[10];
    const float det = a * (e * k - f * h) - b * (d * k - f * g) + c * (d * h - e * g);
    if (!(std::fabs(det) > 1e-8f))
        return false;
    const float r[9] = {(e * k - f * h) / det, (c * h - b * k) / det, (b * f - c * e) / det, (f * g - d * k) / det, (a * k - c * g) / det,
                        (c * d - a * f) / det, (d * h - e * g) / det, (b * g - a * h) / det, (a * e - b * d) / det};
    for (int i = 0; i < 3; ++i) {
        out[i * 4] = r[i * 3], out[i * 4 + 1] = r[i * 3 + 1], out[i * 4 + 2] = r[i * 3 + 2];
        out[i * 4 + 3] = -(r[i * 3] * m[3] + r[i * 3 + 1] * m[7] + r[i * 3 + 2] * m[11]);
    }
    return true;
}

// The inverse of a rotation | translation (m320.cpp's, for its FillHold).
void InvertRigid(const float* m, float* out) {
    float r[12];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            r[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        r[i * 4 + 3] = -(r[i * 4] * m[3] + r[i * 4 + 1] * m[7] + r[i * 4 + 2] * m[11]);
    std::memcpy(out, r, sizeof(r));
}

// ---- hands.cpp's BlendAbout, copied (each matrix's turn blended as a quaternion, the rest of it straight, about a point) ----
struct Quat {
    float x, y, z, w;
};
Quat MatrixToQuat(const float* m) {
    Quat q;
    const float trace = m[0] + m[4] + m[8];
    if (trace > 0.0f) {
        const float s = std::sqrt(trace + 1.0f) * 2.0f;
        q = {(m[7] - m[5]) / s, (m[2] - m[6]) / s, (m[3] - m[1]) / s, 0.25f * s};
    } else if (m[0] > m[4] && m[0] > m[8]) {
        const float s = std::sqrt(1.0f + m[0] - m[4] - m[8]) * 2.0f;
        q = {0.25f * s, (m[1] + m[3]) / s, (m[2] + m[6]) / s, (m[7] - m[5]) / s};
    } else if (m[4] > m[8]) {
        const float s = std::sqrt(1.0f + m[4] - m[0] - m[8]) * 2.0f;
        q = {(m[1] + m[3]) / s, 0.25f * s, (m[5] + m[7]) / s, (m[2] - m[6]) / s};
    } else {
        const float s = std::sqrt(1.0f + m[8] - m[0] - m[4]) * 2.0f;
        q = {(m[2] + m[6]) / s, (m[5] + m[7]) / s, 0.25f * s, (m[3] - m[1]) / s};
    }
    return q;
}
void QuatToMatrix(const Quat& q, float* m) {
    const float x = q.x, y = q.y, z = q.z, w = q.w;
    m[0] = 1 - 2 * (y * y + z * z), m[1] = 2 * (x * y - z * w), m[2] = 2 * (x * z + y * w);
    m[3] = 2 * (x * y + z * w), m[4] = 1 - 2 * (x * x + z * z), m[5] = 2 * (y * z - x * w);
    m[6] = 2 * (x * z - y * w), m[7] = 2 * (y * z + x * w), m[8] = 1 - 2 * (x * x + y * y);
}
void Mul3(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 3 + j] = a[i * 3] * b[j] + a[i * 3 + 1] * b[3 + j] + a[i * 3 + 2] * b[6 + j];
}
void Transpose3(const float* a, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 3 + j] = a[j * 3 + i];
}
void BlendAbout(const float* a, const float* b, float s, const float* p, float* out) {
    float ma[9], mb[9];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            ma[i * 3 + j] = a[i * 4 + j], mb[i * 3 + j] = b[i * 4 + j];
    auto unit = [](Quat q) {
        const float n = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
        return n > 0.0f ? Quat{q.x / n, q.y / n, q.z / n, q.w / n} : Quat{0, 0, 0, 1};
    };
    Quat qa = unit(MatrixToQuat(ma)), qb = unit(MatrixToQuat(mb));
    if (qa.x * qb.x + qa.y * qb.y + qa.z * qb.z + qa.w * qb.w < 0)
        qb = {-qb.x, -qb.y, -qb.z, -qb.w};
    const Quat q = unit({qa.x + (qb.x - qa.x) * s, qa.y + (qb.y - qa.y) * s, qa.z + (qb.z - qa.z) * s, qa.w + (qb.w - qa.w) * s});
    float turnA[9], turnB[9], turn[9], back[9], restA[9], restB[9], rest[9], m[9];
    QuatToMatrix(qa, turnA), QuatToMatrix(qb, turnB), QuatToMatrix(q, turn);
    Transpose3(turnA, back), Mul3(back, ma, restA);
    Transpose3(turnB, back), Mul3(back, mb, restB);
    for (int i = 0; i < 9; ++i)
        rest[i] = restA[i] + (restB[i] - restA[i]) * s;
    Mul3(turn, rest, m);
    float pa[3], pb[3];
    Apply(a, p, pa);
    Apply(b, p, pb);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[i * 3 + j];
        out[i * 4 + 3] = pa[i] + (pb[i] - pa[i]) * s - (m[i * 3] * p[0] + m[i * 3 + 1] * p[1] + m[i * 3 + 2] * p[2]);
    }
}

// A matrix's turn: its polar part (the nearest rotation, R = (R + R^-T) / 2 till it settles), in doubles. A widened palm (R times a scale along one axis) and a
// slimmed finger give their R exactly.
void TurnOf(const float* m, double r[9]) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            r[i * 3 + j] = m[i * 4 + j];
    for (int it = 0; it < 40; ++it) {
        const double cof[9] = {r[4] * r[8] - r[5] * r[7], r[5] * r[6] - r[3] * r[8], r[3] * r[7] - r[4] * r[6],
                               r[2] * r[7] - r[1] * r[8], r[0] * r[8] - r[2] * r[6], r[1] * r[6] - r[0] * r[7],
                               r[1] * r[5] - r[2] * r[4], r[2] * r[3] - r[0] * r[5], r[0] * r[4] - r[1] * r[3]};
        const double det = r[0] * cof[0] + r[1] * cof[1] + r[2] * cof[2];
        if (!(std::fabs(det) > 1e-12))
            return;
        double most = 0.0;
        for (int k = 0; k < 9; ++k) {
            const double next = 0.5 * (r[k] + cof[k] / det);  // (R^-T is the cofactors over the determinant)
            most = std::max(most, std::fabs(next - r[k]));
            r[k] = next;
        }
        if (most < 1e-15)
            return;
    }
}

// The angle between two turns (degrees): of a^T b, by its sine and cosine.
double AngleBetween(const double a[9], const double b[9]) {
    double m[9];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            m[i * 3 + j] = a[0 * 3 + i] * b[0 * 3 + j] + a[1 * 3 + i] * b[1 * 3 + j] + a[2 * 3 + i] * b[2 * 3 + j];
    const double s = 0.5 * std::sqrt((m[7] - m[5]) * (m[7] - m[5]) + (m[2] - m[6]) * (m[2] - m[6]) + (m[3] - m[1]) * (m[3] - m[1]));
    const double c = 0.5 * (m[0] + m[4] + m[8] - 1.0);
    return std::atan2(s, c) * 180.0 / 3.14159265358979323846;
}

// A bone's turn against its parent's: Rparent^T R.
void TurnAgainst(const float* parent, const float* bone, double out[9]) {
    double p[9], b[9];
    TurnOf(parent, p);
    TurnOf(bone, b);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 3 + j] = p[0 * 3 + i] * b[0 * 3 + j] + p[1 * 3 + i] * b[1 * 3 + j] + p[2 * 3 + i] * b[2 * 3 + j];
}

// The bone of a finger at so many joints from the palm (-1: none).
int BoneOf(int finger, int depth) {
    for (int b = 0; b < kBones; ++b)
        if (kLeftFinger[b] == finger && kLeftDepth[b] == depth)
            return b;
    return -1;
}

// A bone's parent: the same finger's bone one joint nearer the palm (its bone in the palm, or the palm), the palm (1) for the wrist's and the palm's bones.
int ParentOf(int b) {
    if (b == 1)
        return -1;
    const int f = kLeftFinger[b], d = kLeftDepth[b];
    if (f < 0 || d == 0)
        return 1;
    const int nearer = BoneOf(f, d - 1);
    return nearer >= 0 ? nearer : 1;
}

// The most a table's bones are off rigid: their determinants' distance from 1 and their turns' from orthonormal.
void Rigidity(const float (*t)[12], int count, float& detMost, float& orthoMost) {
    for (int b = 0; b < count; ++b) {
        detMost = std::max(detMost, std::fabs(Det(t[b]) - 1.0f));
        orthoMost = std::max(orthoMost, OffOrthonormal(t[b]));
    }
}

bool TableRigid(const float (*t)[12]) {
    for (int b = 0; b < kBones; ++b)
        if (handpose::OffRigid(t[b]) > kRigid)
            return false;
    return true;
}

std::mt19937 g_random(20261209);

float Uniform(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(g_random); }

// A hand as hands.cpp poses the left one: each number in its range and a little past, the lever's V some of the time, the thumb opposed some of the time
// (a magazine held across), slim as hands.cpp gives it (0: handpose's own; 1). broken: one to three of the controller's numbers not finite (NaN, either
// infinity), as a glitch gives them.
handpose::Fingers RandomHand(bool broken) {
    handpose::Fingers f;
    for (float& c : f.curl)
        c = Uniform(-0.1f, 1.1f);
    f.thumb = Uniform(-0.1f, 1.1f);
    f.spread = Uniform(0.0f, 1.0f);
    if (Uniform(0.0f, 1.0f) < 0.3f)
        for (float& a : f.apart)
            a = Uniform(-10.0f, 25.0f);
    if (Uniform(0.0f, 1.0f) < 0.3f)
        f.thumbOut = Uniform(-20.0f, 60.0f), f.thumbRoll = Uniform(-40.0f, 40.0f);
    f.slim = Uniform(0.0f, 1.0f) < 0.5f ? 0.0f : 1.0f;
    if (broken) {
        float* numbers[] = {&f.curl[0], &f.curl[1], &f.curl[2], &f.curl[3], &f.thumb,     &f.spread,    &f.apart[0],
                            &f.apart[1], &f.apart[2], &f.apart[3], &f.thumbOut, &f.thumbRoll};
        const int count = static_cast<int>(std::size(numbers));
        const int n = 1 + static_cast<int>(g_random() % 3);
        for (int k = 0; k < n; ++k) {
            const unsigned kind = g_random() % 3;
            *numbers[g_random() % count] = kind == 0 ? kNaN : kind == 1 ? kInfinity : -kInfinity;
        }
    }
    return f;
}

bool AllFinite(const handpose::Fingers& f) {
    return Finite(f.curl, 4) && std::isfinite(f.thumb) && std::isfinite(f.spread) && Finite(f.apart, 4) && std::isfinite(f.thumbOut) &&
           std::isfinite(f.thumbRoll) && std::isfinite(f.slim);
}

std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}

std::string ReadText(const char* path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}

// Every innermost {...} of exactly twelve numbers in a header's text (its // comments left out): the 3x4s a table of bones is written as, wherever
// it stands (a magposes table, a hold inside a struct's braces). For l9's tables not compiled in here (a lane's header not on this branch yet).
std::vector<std::vector<float>> TwelveGroups(const std::string& text) {
    std::string code;
    code.reserve(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '/' && i + 1 < text.size() && text[i + 1] == '/') {
            while (i < text.size() && text[i] != '\n')
                ++i;
        }
        if (i < text.size())
            code += text[i];
    }
    std::vector<std::vector<float>> groups;
    for (size_t open = code.find('{'); open != std::string::npos; open = code.find('{', open + 1)) {
        const size_t close = code.find('}', open + 1), inner = code.find('{', open + 1);
        if (close == std::string::npos || (inner != std::string::npos && inner < close))
            continue;
        std::vector<float> numbers;
        bool ok = true;
        size_t at = open + 1;
        while (ok && at < close) {
            const size_t comma = std::min(code.find(',', at), close);
            std::string item = code.substr(at, comma - at);
            item.erase(0, item.find_first_not_of(" \t\r\n"));
            const size_t last = item.find_last_not_of(" \t\r\n");
            item.erase(last == std::string::npos ? 0 : last + 1);
            if (!item.empty()) {
                char* end = nullptr;
                const float v = std::strtof(item.c_str(), &end);
                ok = end && end != item.c_str() && (*end == '\0' || ((*end == 'f' || *end == 'F') && end[1] == '\0'));
                numbers.push_back(v);
            }
            at = comma + 1;
        }
        if (ok && numbers.size() == 12)
            groups.push_back(numbers);
    }
    return groups;
}

size_t CountOf(const std::string& text, const char* what) {
    size_t n = 0;
    for (size_t at = text.find(what); at != std::string::npos; at = text.find(what, at + 1))
        ++n;
    return n;
}

std::string FolderOfExe() {
    char path[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, path, MAX_PATH);
    const std::string s(path, n);
    const size_t slash = s.find_last_of("\\/");
    return slash == std::string::npos ? std::string(".") : s.substr(0, slash);
}

float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}

// ---- The gloves' mesh (both hands, from the dump) ----
struct Glove {
    struct Vertex {
        float p[3];
        int bone[4];
        float weight[4];
        bool watch;  // the left glove's watch: its vertex colour's alpha 0 (every one of the left's other vertices and all of the right's 255)
    };
    std::vector<Vertex> verts;
    std::vector<int> left, right;  // each hand's own triangles: three corners each (into verts), every corner weighted to that hand's bones only
    std::vector<int> leftKept;     // the left's corners but the watch's, each once
    int watchTriangles = 0;
};

// Which hand a vertex is on: 0 the left (bones 0-22), 1 the right (23-44), -1 both or neither.
int SideOf(const Glove::Vertex& x) {
    bool left = false, right = false, other = false;
    for (int s = 0; s < 4; ++s) {
        if (x.weight[s] <= 0.0f)
            continue;
        if (x.bone[s] < kBones)
            left = true;
        else if (x.bone[s] < kRightFirst + kRightBones)
            right = true;
        else
            other = true;
    }
    return other || left == right ? -1 : left ? 0 : 1;
}

bool LoadGloves(const std::string& dir, Glove& g) {
    const auto vb = ReadAll(dir + "\\mesh_13755_15051_vb0.bin"), ib = ReadAll(dir + "\\mesh_13755_15051_ib.bin");
    if (ib.size() < (kGloveFirst + kGloveCount) * 2u || vb.size() < static_cast<size_t>(kGloveOffset) + kStride)
        return false;
    std::vector<int> local(65536, -1);
    for (int j = kGloveFirst; j + 2 < kGloveFirst + kGloveCount; j += 3) {
        int corner[3];
        bool whole = true;
        for (int c = 0; c < 3; ++c) {
            uint16_t v;
            std::memcpy(&v, &ib[2 * static_cast<size_t>(j + c)], 2);
            if (local[v] < 0) {
                const size_t at = kGloveOffset + v * static_cast<size_t>(kStride);
                if (at + kStride > vb.size()) {
                    whole = false;
                    break;
                }
                const uint8_t* o = &vb[at];
                Glove::Vertex x{};
                uint16_t h[3];
                std::memcpy(h, o, 6);
                for (int k = 0; k < 3; ++k)
                    x.p[k] = Half(h[k]);
                for (int s = 0; s < 4; ++s)
                    x.bone[s] = o[8 + s], x.weight[s] = o[12 + s] / 255.0f;
                x.watch = o[19] == 0;
                local[v] = static_cast<int>(g.verts.size());
                g.verts.push_back(x);
            }
            corner[c] = local[v];
        }
        if (!whole)
            continue;
        const int a = SideOf(g.verts[corner[0]]), b = SideOf(g.verts[corner[1]]), c = SideOf(g.verts[corner[2]]);
        if (a != b || b != c || a < 0)
            continue;
        std::vector<int>& to = a == 0 ? g.left : g.right;
        to.insert(to.end(), corner, corner + 3);
        if (a == 0 && g.verts[corner[0]].watch && g.verts[corner[1]].watch && g.verts[corner[2]].watch)
            ++g.watchTriangles;
    }
    std::vector<char> taken(g.verts.size(), 0);
    for (int i : g.left)
        if (!taken[i] && !g.verts[i].watch)
            taken[i] = 1, g.leftKept.push_back(i);
    return !g.left.empty() && !g.right.empty();
}

// A vertex skinned: its bones' moves by their weights (the left's bones from left, the right's from right, [bone - kRightFirst]).
void SkinVertex(const Glove::Vertex& x, const float (*left)[12], const float (*right)[12], double* out) {
    double sum = 0.0;
    out[0] = out[1] = out[2] = 0.0;
    for (int s = 0; s < 4; ++s) {
        if (x.weight[s] <= 0.0f)
            continue;
        const int b = x.bone[s];
        const float* m = b < kBones ? left[b] : right[b - kRightFirst];
        float p[3];
        Apply(m, x.p, p);
        for (int k = 0; k < 3; ++k)
            out[k] += x.weight[s] * static_cast<double>(p[k]);
        sum += x.weight[s];
    }
    if (sum > 0.0)
        for (int k = 0; k < 3; ++k)
            out[k] /= sum;
}

// A point's distance to a triangle (the closest point on it: its corners, edges or face).
double PointTriangle(const double* p, const double* a, const double* b, const double* c) {
    double ab[3], ac[3], ap[3], bp[3], cp[3], q[3];
    for (int k = 0; k < 3; ++k)
        ab[k] = b[k] - a[k], ac[k] = c[k] - a[k], ap[k] = p[k] - a[k], bp[k] = p[k] - b[k], cp[k] = p[k] - c[k];
    auto dot = [](const double* u, const double* v) { return u[0] * v[0] + u[1] * v[1] + u[2] * v[2]; };
    auto at = [&](const double* base, const double* along, double t) {
        for (int k = 0; k < 3; ++k)
            q[k] = base[k] + along[k] * t;
    };
    const double d1 = dot(ab, ap), d2 = dot(ac, ap), d3 = dot(ab, bp), d4 = dot(ac, bp), d5 = dot(ab, cp), d6 = dot(ac, cp);
    const double vc = d1 * d4 - d3 * d2, vb = d5 * d2 - d1 * d6, va = d3 * d6 - d5 * d4;
    if (d1 <= 0 && d2 <= 0) {
        std::memcpy(q, a, sizeof(q));
    } else if (d3 >= 0 && d4 <= d3) {
        std::memcpy(q, b, sizeof(q));
    } else if (vc <= 0 && d1 >= 0 && d3 <= 0) {
        at(a, ab, d1 / (d1 - d3));
    } else if (d6 >= 0 && d5 <= d6) {
        std::memcpy(q, c, sizeof(q));
    } else if (vb <= 0 && d2 >= 0 && d6 <= 0) {
        at(a, ac, d2 / (d2 - d6));
    } else if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) {
        const double bc[3] = {c[0] - b[0], c[1] - b[1], c[2] - b[2]};
        at(b, bc, (d4 - d3) / ((d4 - d3) + (d5 - d6)));
    } else {
        const double denom = 1.0 / (va + vb + vc), v = vb * denom, w = vc * denom;
        for (int k = 0; k < 3; ++k)
            q[k] = a[k] + ab[k] * v + ac[k] * w;
    }
    const double d[3] = {p[0] - q[0], p[1] - q[1], p[2] - q[2]};
    return std::sqrt(dot(d, d));
}

struct Apart {
    float median = 0.0f, p90 = 0.0f, most = 0.0f;  // mm
};

// The left glove skinned with left (its watch aside), the right with right and mirrored in x: each left vertex's distance to the right's surface.
Apart SurfaceApart(const Glove& g, const float (*left)[12], const float (*right)[12]) {
    std::vector<double> posed(g.verts.size() * 3, 0.0);
    std::vector<char> used(g.verts.size(), 0);
    for (int i : g.leftKept)
        used[i] = 1;
    for (int i : g.right)
        used[i] = 2;
    for (size_t i = 0; i < g.verts.size(); ++i) {
        if (!used[i])
            continue;
        SkinVertex(g.verts[i], left, right, &posed[i * 3]);
        if (used[i] == 2)
            posed[i * 3] = -posed[i * 3];  // (the right glove seen in a mirror across x)
    }
    // Each right triangle's middle and how far its corners reach from it, to pass most of them by.
    const size_t triangles = g.right.size() / 3;
    std::vector<double> middle(triangles * 3), reach(triangles);
    for (size_t t = 0; t < triangles; ++t) {
        const double *a = &posed[g.right[t * 3] * 3], *b = &posed[g.right[t * 3 + 1] * 3], *c = &posed[g.right[t * 3 + 2] * 3];
        double r = 0.0;
        for (int k = 0; k < 3; ++k)
            middle[t * 3 + k] = (a[k] + b[k] + c[k]) / 3.0;
        for (const double* corner : {a, b, c}) {
            const double d[3] = {corner[0] - middle[t * 3], corner[1] - middle[t * 3 + 1], corner[2] - middle[t * 3 + 2]};
            r = std::max(r, std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
        }
        reach[t] = r;
    }
    std::vector<float> mm;
    mm.reserve(g.leftKept.size());
    for (int i : g.leftKept) {
        const double* p = &posed[i * 3];
        double best = 1e9;
        for (size_t t = 0; t < g.right.size(); ++t) {  // (the nearest corner first: the surface is no farther)
            const double* q = &posed[g.right[t] * 3];
            const double d[3] = {p[0] - q[0], p[1] - q[1], p[2] - q[2]};
            best = std::min(best, std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
        }
        for (size_t t = 0; t < triangles; ++t) {
            const double d[3] = {p[0] - middle[t * 3], p[1] - middle[t * 3 + 1], p[2] - middle[t * 3 + 2]};
            if (std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) - reach[t] >= best)
                continue;
            best = std::min(best, PointTriangle(p, &posed[g.right[t * 3] * 3], &posed[g.right[t * 3 + 1] * 3], &posed[g.right[t * 3 + 2] * 3]));
        }
        mm.push_back(static_cast<float>(best * 1000.0));
    }
    std::sort(mm.begin(), mm.end());
    Apart out;
    if (!mm.empty()) {
        out.median = mm[mm.size() / 2];
        out.p90 = mm[(mm.size() * 9) / 10];
        out.most = mm.back();
    }
    return out;
}

// ---- The grenade launcher's recorded holds (src\m320.cpp's kBones7350, kBones7433, kBones7469: the glove's bones into the object's) ----
bool ReadTable(const std::string& code, const char* name, Table out) {
    const std::string head = std::string("constexpr float ") + name + "[handpose::kBones][12] = {";
    size_t at = code.find(head);
    if (at == std::string::npos)
        return false;
    at += head.size();
    int n = 0;
    while (n < kBones * 12 && at < code.size()) {
        const char c = code[at];
        if (c == '/' && at + 1 < code.size() && code[at + 1] == '/') {  // (a comment to the line's end)
            at = code.find('\n', at);
            if (at == std::string::npos)
                break;
            continue;
        }
        if (c == '}' && at + 1 < code.size() && code[at + 1] == ';')  // (the table's end before all of its numbers)
            return false;
        if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.') {
            char* end = nullptr;
            const float v = std::strtof(code.c_str() + at, &end);
            if (end == code.c_str() + at)
                return false;
            out[n / 12][n % 12] = v;
            ++n;
            at = static_cast<size_t>(end - code.c_str());
            continue;
        }
        ++at;
    }
    return n == kBones * 12;
}

// A recorded hold's fingers as m320.cpp's FillHold makes them: each bone relative to the glove (bone 0's place undone).
void OwnOf(const Table bones, Table own) {
    float inGlove[12];
    InvertRigid(bones[0], inGlove);
    for (int b = 0; b < kBones; ++b)
        Compose(inGlove, bones[b], own[b]);
}

struct Named {
    const char* name;
    const float (*table)[12];
};
// Every fitted table the left glove draws through hands.cpp's onSkin or the grenade launcher's path (and the M224's carry, the game's own), as stretchtest's
// kShipped has the magazines' and levers' (src/magposes.h).
const Named kShipped[] = {
    {"magposes::kAek971Fingers", magposes::kAek971Fingers}, {"magposes::kAek971LeverFingers", magposes::kAek971LeverFingers},
    {"magposes::kAek971LeverUnderFingers", magposes::kAek971LeverUnderFingers}, {"magposes::kAk74Fingers", magposes::kAk74Fingers},
    {"magposes::kAk74LeverFingers", magposes::kAk74LeverFingers}, {"magposes::kAk74LeverUnderFingers", magposes::kAk74LeverUnderFingers},
    {"magposes::kAks74uFingers", magposes::kAks74uFingers}, {"magposes::kAks74uLeverFingers", magposes::kAks74uLeverFingers},
    {"magposes::kAks74uLeverUnderFingers", magposes::kAks74uLeverUnderFingers}, {"magposes::kAn94Fingers", magposes::kAn94Fingers},
    {"magposes::kAn94LeverFingers", magposes::kAn94LeverFingers}, {"magposes::kAn94LeverUnderFingers", magposes::kAn94LeverUnderFingers},
    {"magposes::kBeltPinchFingers", magposes::kBeltPinchFingers}, {"magposes::kG3a3Fingers", magposes::kG3a3Fingers},
    {"magposes::kG3a3LeverFingers", magposes::kG3a3LeverFingers}, {"magposes::kKh2002Fingers", magposes::kKh2002Fingers},
    {"magposes::kKh2002LeverFingers", magposes::kKh2002LeverFingers}, {"magposes::kM16a4Fingers", magposes::kM16a4Fingers},
    {"magposes::kM16a4LeverFingers", magposes::kM16a4LeverFingers}, {"magposes::kM240Fingers", magposes::kM240Fingers},
    {"magposes::kM240LeverOverFingers", magposes::kM240LeverOverFingers}, {"magposes::kM240LeverUnderFingers", magposes::kM240LeverUnderFingers},
    {"magposes::kM240LidFingers", magposes::kM240LidFingers}, {"magposes::kM249Fingers", magposes::kM249Fingers},
    {"magposes::kM249LeverOverFingers", magposes::kM249LeverOverFingers}, {"magposes::kM249LeverUnderFingers", magposes::kM249LeverUnderFingers},
    {"magposes::kM249LidFingers", magposes::kM249LidFingers}, {"magposes::kM4a1Fingers", magposes::kM4a1Fingers},
    {"magposes::kM4a1LeverFingers", magposes::kM4a1LeverFingers}, {"magposes::kMk11Fingers", magposes::kMk11Fingers},
    {"magposes::kMk11LeverFingers", magposes::kMk11LeverFingers}, {"magposes::kRpkFingers", magposes::kRpkFingers},
    {"magposes::kRpkLeverOverFingers", magposes::kRpkLeverOverFingers}, {"magposes::kRpkLeverUnderFingers", magposes::kRpkLeverUnderFingers},
    {"magposes::kUmp45Fingers", magposes::kUmp45Fingers}, {"magposes::kUmp45LeverFingers", magposes::kUmp45LeverFingers},
    {"magposes::kPkpFingers", magposes::kPkpFingers}, {"magposes::kPkpLidFingers", magposes::kPkpLidFingers},
    {"magposes::kPkpLeverOverFingers", magposes::kPkpLeverOverFingers}, {"magposes::kPkpLeverUnderFingers", magposes::kPkpLeverUnderFingers},
    {"magposes::kSaiga12kFingers", magposes::kSaiga12kFingers}, {"magposes::kSaiga12kLeverFingers", magposes::kSaiga12kLeverFingers},
    {"magposes::kSaiga12kLeverUnderFingers", magposes::kSaiga12kLeverUnderFingers},
    {"magposes::kFim92LiftFingers[0]", magposes::kFim92LiftFingers[0]}, {"magposes::kFim92LiftFingers[1]", magposes::kFim92LiftFingers[1]},
    {"magposes::kFim92LiftFingers[2]", magposes::kFim92LiftFingers[2]}, {"magposes::kFim92LiftFingers[3]", magposes::kFim92LiftFingers[3]},
    {"magposes::kFim92LiftFingers[4]", magposes::kFim92LiftFingers[4]}, {"magposes::kFim92LiftFingers[5]", magposes::kFim92LiftFingers[5]},
    {"magposes::kFim92LiftFingers[6]", magposes::kFim92LiftFingers[6]},
    {"shellposes::kFingers", shellposes::kFingers}, {"rocketposes::kFingers", rocketposes::kFingers}, {"m320carry::kFingers", m320carry::kFingers},
    {"m224hold::kLeftHand", m224hold::kLeftHand},
    // Merged into int-1209 on 2026-12-09, fitted on the old glove that day (the palm 1.15 across, the fingers at 0.88): the AS Val's magazine and
    // its two levers (lane-asval-1209: the magazine and the lever over the top rigid, the lever from below widened) and every gun's magazine held by
    // its base (lane-magbase-1209, all twelve widened). The widened ones fitted again at the glove's own width the same day (rigid now; l9).
    {"magposes::kAsValFingers", magposes::kAsValFingers}, {"magposes::kAsValLeverFingers", magposes::kAsValLeverFingers},
    {"magposes::kAsValLeverUnderFingers", magposes::kAsValLeverUnderFingers},
    {"magposes::kAek971BaseFingers", magposes::kAek971BaseFingers}, {"magposes::kAk74BaseFingers", magposes::kAk74BaseFingers},
    {"magposes::kAks74uBaseFingers", magposes::kAks74uBaseFingers}, {"magposes::kAn94BaseFingers", magposes::kAn94BaseFingers},
    {"magposes::kG3a3BaseFingers", magposes::kG3a3BaseFingers}, {"magposes::kKh2002BaseFingers", magposes::kKh2002BaseFingers},
    {"magposes::kM16a4BaseFingers", magposes::kM16a4BaseFingers}, {"magposes::kM4a1BaseFingers", magposes::kM4a1BaseFingers},
    {"magposes::kMk11BaseFingers", magposes::kMk11BaseFingers}, {"magposes::kRpkBaseFingers", magposes::kRpkBaseFingers},
    {"magposes::kSaiga12kBaseFingers", magposes::kSaiga12kBaseFingers}, {"magposes::kUmp45BaseFingers", magposes::kUmp45BaseFingers},
    // The AS Val's held by its base (lane-asvalmag-1209, 2026-12-09 evening): fitted with the twelve's refit (the magazine standing on the palm) at the
    // glove's own width with the fingers whole, so rigid as fitted.
    {"magposes::kAsValBaseFingers", magposes::kAsValBaseFingers},
    // Merged into int-1209 on 2026-12-09 after the refit, Comrades' street guns (lane-streetguns-1209): the F2000's, the SG 553's, the G36C's and the
    // P90's magazines and levers, fitted on their lane at the glove's own width with the fingers whole (tools/magfit.cpp with its width 1 and its slim
    // at 1, docs/research/street-guns.md 2.6), so rigid: drawn as fitted with the word or without, nothing to fit again (l9; tools/wholefit.cpp measures
    // them on their guns). Their rows' headers include them (src/f2000rows.h, sg553rows.h, g36crows.h, p90rows.h), not magposes.h. The MP7 has none:
    // its reload by hand waits for its own recorded reload (mp7rows.h kReloadMeasured).
    {"magposes::kF2000Fingers", magposes::kF2000Fingers}, {"magposes::kF2000LeverFingers", magposes::kF2000LeverFingers},
    {"magposes::kF2000LeverUnderFingers", magposes::kF2000LeverUnderFingers}, {"magposes::kSg553Fingers", magposes::kSg553Fingers},
    {"magposes::kSg553LeverFingers", magposes::kSg553LeverFingers}, {"magposes::kSg553LeverUnderFingers", magposes::kSg553LeverUnderFingers},
    {"magposes::kG36cFingers", magposes::kG36cFingers}, {"magposes::kG36cLeverFingers", magposes::kG36cLeverFingers},
    {"magposes::kP90Fingers", magposes::kP90Fingers}, {"magposes::kP90LeverFingers", magposes::kP90LeverFingers},
};
static_assert(magposes::kFim92LiftKeys == 7, "the Stinger's aerial lift: one kShipped entry a key");

// Each finger's joints in the bind space (handpose::Joints: the knuckle first, the tip last).
float g_joints[5][4][3];
// kAcross's length squared (0.04% off a unit's): the palm posed at width 2 is I + a a^T, its trace 3 plus that.
float g_across2 = 1.0f;

// The width a table's palm was widened to, read as SkinTable reads it.
float WidthOf(const float* palm) { return 1.0f + (Det(palm) - 1.0f) / g_across2; }

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : FolderOfExe();
    handpose::Joints(g_joints);
    {
        Table two;
        handpose::Pose(handpose::Fingers{}, 2.0f, two);
        g_across2 = two[1][0] + two[1][5] + two[1][10] - 3.0f;
    }
    const float wordWidth = leftlike::Width(true, kFileWidth);  // the width the left is posed at with the word on, whatever grip.txt has

    // ---- l1. The word off: today's numbers exactly ----
    {
        float scratch[kBones][12];
        // (Slim(false, 0): the old left's 0.88 itself, leftlike::kOldSlim, passed where handpose's own unspecified slim was it before the new hand
        // became every glove's, 2026-12-09; handpose's own is all of it now.)
        const bool numbers = leftlike::Width(false, kFileWidth) == kFileWidth && leftlike::Width(false, 0.8f) == 0.8f && leftlike::Width(true, kFileWidth) == 1.0f &&
                             leftlike::Width(true, 0.8f) == 1.0f && leftlike::kOldSlim == 0.88f && leftlike::Slim(false, 0.0f) == leftlike::kOldSlim &&
                             leftlike::Slim(false, 0.5f) == 0.5f && leftlike::Slim(false, 1.0f) == 1.0f && leftlike::Slim(true, 0.0f) == 1.0f &&
                             leftlike::Slim(true, 0.5f) == 1.0f && !leftlike::SkinTables(false, false) && leftlike::SkinTables(false, true) &&
                             leftlike::SkinTables(true, false) && leftlike::SkinTables(true, true);
        // The right glove's fitted tables and belly magazine whole with the word while it's at its own proportions (freehands.txt rightwidth 1 1); a width
        // or slim the player sets, or the word off, as before (its tables through SkinTable on bare skin alone).
        const bool right = leftlike::WholeRight(true, 1.0f, 1.0f) && !leftlike::WholeRight(false, 1.0f, 1.0f) && !leftlike::WholeRight(true, 1.1f, 1.0f) &&
                           !leftlike::WholeRight(true, 1.0f, 0.9f) && leftlike::SkinRightTables(true, false, 1.0f, 1.0f) &&
                           !leftlike::SkinRightTables(false, false, 1.0f, 1.0f) && leftlike::SkinRightTables(false, true, 1.0f, 1.0f) &&
                           !leftlike::SkinRightTables(true, false, 1.2f, 1.0f) && leftlike::SkinRightTables(true, true, 1.2f, 0.8f);
        const bool skinned = leftlike::Skinned(false, magposes::kM4a1Fingers, scratch) == magposes::kM4a1Fingers &&
                             leftlike::Skinned(true, nullptr, scratch) == nullptr && leftlike::Skinned(true, magposes::kM4a1Fingers, scratch) == scratch &&
                             leftlike::Skinned(false, nullptr, scratch) == nullptr;
        Check(numbers && skinned && right,
              "l1 word off: Width(false, w) w, Slim(false, s) s (none: the old 0.88, kOldSlim), SkinTables(false, b) b, Skinned(false, table) the table "
              "itself; with the word: width 1, slim 1, every table through SkinTable (null stays null); the right's tables whole with the word at rightwidth "
              "1 1 only (WholeRight, SkinRightTables), on bare skin either way (%s)",
              right ? "yes" : "NO");
        Check(leftlike::kDefault, "l1 the default: the word on without a line (leftlike::kDefault)");
        // Pose at the word-off numbers against the old left as it was posed before the new hand became every glove's (2026-12-09): grip.txt's width and
        // a Fingers' 0, handpose's own unspecified slim then the 0.88 (pinned here through handpose::Tune "slim", as it was, and put back), and with the
        // 0.88 given outright. And handpose's own unspecified slim now all of it: a Fingers' 0 bit for bit a Fingers' 1.
        int differ = 0, differOwn = 0, differNew = 0;
        const float oldSlim = leftlike::kOldSlim, newSlim = 1.0f;
        for (int i = 0; i < 3000; ++i) {
            const handpose::Fingers f = RandomHand(false);
            handpose::Fingers off = f, old = f, own = f, none = f, whole = f;
            off.slim = leftlike::Slim(false, f.slim);
            own.slim = f.slim == 0.0f ? 0.88f : f.slim;
            none.slim = 0.0f, whole.slim = 1.0f;
            Table now, was, slimmed, unspecified, all;
            handpose::Pose(off, leftlike::Width(false, kFileWidth), now);
            handpose::Tune("slim", &oldSlim, 1);
            handpose::Pose(old, kFileWidth, was);  // (as hands.cpp posed the old left before 2026-12-09: its Fingers' own slim, handpose's 0.88 for none)
            handpose::Tune("slim", &newSlim, 1);
            handpose::Pose(own, kFileWidth, slimmed);
            handpose::Pose(none, kFileWidth, unspecified);
            handpose::Pose(whole, kFileWidth, all);
            differ += std::memcmp(now, was, sizeof(now)) != 0;
            differOwn += std::memcmp(now, slimmed, sizeof(now)) != 0;
            differNew += std::memcmp(unspecified, all, sizeof(all)) != 0;
        }
        Check(differ == 0 && differOwn == 0 && differNew == 0,
              "l1 word off: the left posed bit for bit as before the new hand for 3000 hands (Pose at Width(false, 1.15), Slim(false, its own) against Pose "
              "at 1.15 with handpose's own slim the 0.88 it was: %d differ; the 0.88 given: %d differ); handpose's own slim all of it now (none bit for bit "
              "1: %d differ)",
              differ, differOwn, differNew);
        // The cuff on the solved forearm (PlaceForearms: CuffWiden(1 + (width - 1) (1 - the handguard's share))) at every share: today's with the word off,
        // the identity exactly with it on; on the hand (Pose's cuff bones 0, 4, 5) the same as on the forearm.
        int cuffDiffer = 0, cuffNotIdentity = 0;
        for (const float share : {0.0f, 0.25f, 0.5f, 0.75f, 1.0f}) {
            float off[12], today[12], on[12];
            handpose::CuffWiden(1.0f + (leftlike::Width(false, kFileWidth) - 1.0f) * (1.0f - share), off);
            handpose::CuffWiden(1.0f + (kFileWidth - 1.0f) * (1.0f - share), today);
            handpose::CuffWiden(1.0f + (wordWidth - 1.0f) * (1.0f - share), on);
            cuffDiffer += std::memcmp(off, today, sizeof(off)) != 0;
            cuffNotIdentity += std::memcmp(on, kIdentity, sizeof(on)) != 0;
        }
        Table handOff, handOn;
        handpose::Pose(handpose::Fingers{}, leftlike::Width(false, kFileWidth), handOff);
        handpose::Pose(handpose::Fingers{}, wordWidth, handOn);
        float cuffOff[12], cuffOn[12];
        handpose::CuffWiden(leftlike::Width(false, kFileWidth), cuffOff);
        handpose::CuffWiden(wordWidth, cuffOn);
        bool handCuff = true;
        for (const int b : {0, 4, 5})
            handCuff = handCuff && std::memcmp(handOff[b], cuffOff, sizeof(cuffOff)) == 0 && std::memcmp(handOn[b], cuffOn, sizeof(cuffOn)) == 0;
        const float across = 1.0f + (Det(cuffOff) - 1.0f) / g_across2;
        Check(cuffDiffer == 0 && cuffNotIdentity == 0 && handCuff && std::fabs(across - 1.075f) < 1e-4f,
              "l1 the cuff: on the forearm at every share of the handguard today's with the word off (%d differ; %.4f across with none) and the identity "
              "exactly with it on (%d not); on the hand the same as on the forearm (%s)",
              cuffDiffer, across, cuffNotIdentity, handCuff ? "yes" : "NO");
    }

    // ---- l2. The left posed with the word: the right as drawn, mirrored ----
    std::vector<handpose::Fingers> hands;  // (the finite ones, for l3)
    {
        int differ = 0, broken = 0, cuffOff = 0, worstBone = -1;
        for (int i = 0; i < 3000; ++i) {
            const bool glitch = i % 5 == 4;
            const handpose::Fingers f = RandomHand(glitch);
            broken += !AllFinite(f);
            handpose::Fingers right = f, posed = f;
            right.slim = 1.0f;  // (the right glove's own: freetune's rightwidth 1 1)
            posed.slim = leftlike::Slim(true, f.slim);
            RightTable r;
            Table back, left;
            handpose::PoseRight(right, 1.0f, r);
            handpose::RightToLeft(r, back);
            if (AllFinite(f)) {
                handpose::Pose(posed, wordWidth, left);
                hands.push_back(posed);
            } else {
                handpose::PoseSafe(posed, wordWidth, left);
            }
            for (int b = 0; b < kBones; ++b)
                if (std::memcmp(back[b], left[b], sizeof(left[b])) != 0)
                    ++differ, worstBone = b;
            for (const int b : {0, 4, 5})
                cuffOff += std::memcmp(left[b], kIdentity, sizeof(kIdentity)) != 0;
        }
        Check(differ == 0 && cuffOff == 0 && broken >= 500,
              "l2 mirror: the right glove as drawn (PoseRight, width 1, slim 1) in the left's layout bit for bit the left posed with the word, all 23 bones, for "
              "3000 hands (%d of them with numbers not finite: PoseSafe): %d bones differ (the last %d); the cuff bones 0, 4, 5 the identity (%d not)",
              broken, differ, worstBone, cuffOff);
    }

    // ---- l3, l5 and l6 share these ----
    Table relaxed;
    {
        handpose::Fingers f;
        f.spread = kSpread;
        f.slim = 1.0f;
        handpose::Pose(f, wordWidth, relaxed);
    }
    const std::string m320Code = ReadText("src\\m320.cpp");
    Table recorded[3], recordedOwn[3];
    const char* const recordedName[3] = {"kBones7350", "kBones7433", "kBones7469"};
    const char* const recordedHold[3] = {"the rim's pinch", "the push home", "the barrel"};
    bool haveRecorded = !m320Code.empty();
    for (int h = 0; h < 3 && haveRecorded; ++h) {
        haveRecorded = ReadTable(m320Code, recordedName[h], recorded[h]);
        if (haveRecorded)
            OwnOf(recorded[h], recordedOwn[h]);
    }

    // ---- l3. Winding: every bone the left draws with the word rigid ----
    {
        float detMost = 0.0f, orthoMost = 0.0f;
        for (const handpose::Fingers& f : hands) {
            Table left;
            handpose::Pose(f, wordWidth, left);
            Rigidity(left, kBones, detMost, orthoMost);
        }
        float tableDet = 0.0f, tableOrtho = 0.0f, blendDet = 0.0f, blendOrtho = 0.0f;
        const char* worstTable = "";
        float worstOff = 0.0f;
        auto tableAndBlend = [&](const char* name, const float (*table)[12]) {
            Table skinned, blended;
            handpose::SkinTable(table, skinned);
            float d = 0.0f, o = 0.0f;
            Rigidity(skinned, kBones, d, o);
            if (std::max(d, o) > worstOff)
                worstOff = std::max(d, o), worstTable = name;
            tableDet = std::max(tableDet, d), tableOrtho = std::max(tableOrtho, o);
            for (int b = 0; b < kBones; ++b) {
                float pivot[3];
                handpose::Pivot(b, pivot);
                BlendAbout(relaxed[b], skinned[b], 0.5f, pivot, blended[b]);
            }
            Rigidity(blended, kBones, blendDet, blendOrtho);
        };
        int tables = 0;
        for (const Named& n : kShipped)
            tableAndBlend(n.name, n.table), ++tables;
        if (haveRecorded)
            for (int h = 0; h < 3; ++h)
                tableAndBlend(recordedName[h], recordedOwn[h]), ++tables;
        Table knife, machete;
        handpose::RightToLeft(kniferows::kHoldHand, knife);
        tableAndBlend("kniferows::kHoldHand (mirrored)", knife), ++tables;
        handpose::RightToLeft(kniferows::kMacheteHoldHand, machete);
        tableAndBlend("kniferows::kMacheteHoldHand (mirrored)", machete), ++tables;
        // The grenade launcher's in the left hand at work, as hands.cpp has them with the word on: each through SkinTable, blended (the pinch going over to the
        // carry, half way), rebased on the palm the word poses (palm times the table's palm's inverse, times each bone). (In the right hand its tables are
        // drawn as made, the word or not: l6.)
        float m320Det = 0.0f, m320Ortho = 0.0f;
        int m320Tables = 0;
        auto rebased = [&](const float (*a)[12], const float (*b)[12], float mix) {
            Table skinA, skinB, table, out;
            handpose::SkinTable(a, skinA);
            handpose::SkinTable(b ? b : a, skinB);
            for (int k = 0; k < kBones; ++k) {
                float pivot[3];
                handpose::Pivot(k, pivot);
                if (b)
                    BlendAbout(skinA[k], skinB[k], mix, pivot, table[k]);
                else
                    std::memcpy(table[k], skinA[k], sizeof(table[k]));
            }
            float inverse[12], rebase[12];
            if (!Invert(table[1], inverse))
                return;
            Compose(relaxed[1], inverse, rebase);
            for (int k = 0; k < kBones; ++k)
                Compose(rebase, table[k], out[k]);
            Rigidity(out, kBones, m320Det, m320Ortho);
            ++m320Tables;
        };
        rebased(m320carry::kFingers, nullptr, 0.0f);
        if (haveRecorded) {
            for (int h = 0; h < 3; ++h)
                rebased(recordedOwn[h], nullptr, 0.0f);
            rebased(recordedOwn[0], m320carry::kFingers, 0.5f);  // (the rim's pinch half way over to the carry)
            rebased(recordedOwn[0], recordedOwn[1], 0.5f);       // (the pinch half way to the push home)
        }
        const bool ok = detMost <= 1e-3f && orthoMost <= 1e-3f && tableDet <= 1e-3f && tableOrtho <= 1e-3f && blendDet <= 1e-3f && blendOrtho <= 1e-3f &&
                        m320Det <= 1e-3f && m320Ortho <= 1e-3f && m320Tables == (haveRecorded ? 6 : 1);
        Check(ok,
              "l3 winding: every bone the left draws with the word rigid (determinant 1 within 1e-3, orthonormal within 1e-3): %zu hands (%.1e, %.1e); %d shipped "
              "tables through SkinTable (%.1e, %.1e; most off: %s) and each blended half way onto a relaxed hand (%.1e, %.1e); %d of the grenade launcher's at work "
              "rebased (%.1e, %.1e)%s",
              hands.size(), detMost, orthoMost, tables, tableDet, tableOrtho, worstTable, blendDet, blendOrtho, m320Tables, m320Det, m320Ortho,
              haveRecorded ? "" : " (its recorded holds not read: src\\m320.cpp not found from here)");
    }

    // ---- l4. The surface: the left with the word against the right mirrored, on the gloves' own mesh ----
    {
        Glove g;
        if (!LoadGloves(dir, g)) {
            Skip("l4 surface: the gloves' mesh dump (mesh_13755_15051_vb0.bin, _ib.bin) isn't in %s", dir.c_str());
        } else {
            std::printf("     the gloves' mesh from %s: the left %zu triangles (its watch %d, colour alpha 0), %zu vertices measured; the right %zu triangles\n",
                        dir.c_str(), g.left.size() / 3, g.watchTriangles, g.leftKept.size(), g.right.size() / 3);
            {
                Table left;
                RightTable right;
                for (int b = 0; b < kBones; ++b)
                    std::memcpy(left[b], kIdentity, sizeof(kIdentity));
                for (int r = 0; r < kRightBones; ++r)
                    std::memcpy(right[r], kIdentity, sizeof(kIdentity));
                const Apart made = SurfaceApart(g, left, right);
                std::printf("     as made (no bone moved): median %.2f mm, 90%% %.2f, the most %.2f\n", made.median, made.p90, made.most);
            }
            struct Shape {
                const char* name;
                handpose::Fingers f;
            };
            Shape shapes[4] = {{"relaxed", {}}, {"pointing", {}}, {"half closed", {}}, {"a fist", {}}};
            for (Shape& s : shapes)
                s.f.spread = kSpread;
            shapes[1].f.curl[1] = shapes[1].f.curl[2] = shapes[1].f.curl[3] = 1.0f, shapes[1].f.thumb = 1.0f;
            for (int k = 0; k < 4; ++k)
                shapes[2].f.curl[k] = 0.5f, shapes[3].f.curl[k] = 1.0f;
            shapes[2].f.thumb = 0.5f, shapes[3].f.thumb = 1.0f;
            for (const Shape& s : shapes) {
                handpose::Fingers right = s.f, word = s.f, today = s.f;
                right.slim = 1.0f;
                word.slim = leftlike::Slim(true, s.f.slim);
                today.slim = leftlike::Slim(false, s.f.slim);
                RightTable r;
                Table withWord, old;
                handpose::PoseRight(right, 1.0f, r);
                handpose::Pose(word, wordWidth, withWord);
                handpose::Pose(today, leftlike::Width(false, kFileWidth), old);
                const Apart now = SurfaceApart(g, withWord, r), was = SurfaceApart(g, old, r);
                Check(now.median <= 1.2f && now.p90 <= 3.0f && now.most <= 8.0f,
                      "l4 surface, %s: each left vertex to the right glove's surface mirrored, with the word median %.2f mm, 90%% %.2f, the most %.2f (bounds 1.2, "
                      "3.0, 8); today's (1.15, slim 0.88) %.2f, %.2f, %.2f",
                      s.name, now.median, now.p90, now.most, was.median, was.p90, was.most);
            }
        }
    }

    // ---- l5. Every shipped table through SkinTable ----
    {
        struct Entry {
            std::string name;
            const float (*table)[12];
        };
        std::vector<Entry> all;
        for (const Named& n : kShipped)
            all.push_back({n.name, n.table});
        if (haveRecorded)
            for (int h = 0; h < 3; ++h)
                all.push_back({std::string("m320.cpp ") + recordedName[h] + " (" + recordedHold[h] + ", as FillHold makes it)", recordedOwn[h]});
        Table knife, machete;
        handpose::RightToLeft(kniferows::kHoldHand, knife);
        all.push_back({"kniferows::kHoldHand (the right's, mirrored)", knife});
        handpose::RightToLeft(kniferows::kMacheteHoldHand, machete);
        all.push_back({"kniferows::kMacheteHoldHand (the right's, mirrored)", machete});
        int rigid = 0, rigidBack = 0, widened = 0, widenedRigid = 0;
        double turnMost = 0.0;
        float knuckleMost = 0.0f, tipMost = 0.0f;
        std::string turnWorst, knuckleWorst, tipWorst;
        std::printf("     each table: rigid (back bit for bit) or its width read off its palm, and each fingertip's move (mm) through SkinTable:\n");
        for (const Entry& e : all) {
            Table out;
            handpose::SkinTable(e.table, out);
            if (TableRigid(e.table)) {
                ++rigid;
                const bool back = std::memcmp(out, e.table, sizeof(out)) == 0;
                rigidBack += back;
                std::printf("       %-58s rigid%s\n", e.name.c_str(), back ? ", back bit for bit" : ", CHANGED");
                continue;
            }
            ++widened;
            float d = 0.0f, o = 0.0f;
            Rigidity(out, kBones, d, o);
            widenedRigid += d <= 1e-3f && o <= 1e-3f;
            for (int b = 0; b < kBones; ++b) {
                const int parent = ParentOf(b);
                if (parent < 0)
                    continue;
                double in[9], after[9];
                TurnAgainst(e.table[parent], e.table[b], in);
                TurnAgainst(out[parent], out[b], after);
                const double angle = AngleBetween(in, after);
                if (angle > turnMost)
                    turnMost = angle, turnWorst = e.name + " bone " + std::to_string(b);
            }
            const float width = WidthOf(e.table[1]);
            Table widen;
            handpose::Pose(handpose::Fingers{}, width, widen);  // (its palm bone: the widening itself)
            float tips[5] = {};
            for (int f = 0; f < 5; ++f) {
                const int first = BoneOf(f, 1), last = BoneOf(f, 3);
                float shifted[3], inKnuckle[3], outKnuckle[3], inTip[3], outTip[3];
                Apply(widen[1], g_joints[f][0], shifted);
                Apply(e.table[first], g_joints[f][0], inKnuckle);
                Apply(out[first], g_joints[f][0], outKnuckle);
                const float off = std::fabs(Distance(inKnuckle, outKnuckle) - Distance(shifted, g_joints[f][0]));
                if (off > knuckleMost)
                    knuckleMost = off, knuckleWorst = e.name + " " + kFingerName[f];
                Apply(e.table[last], g_joints[f][3], inTip);
                Apply(out[last], g_joints[f][3], outTip);
                tips[f] = Distance(inTip, outTip);
                if (tips[f] > tipMost)
                    tipMost = tips[f], tipWorst = e.name + " " + kFingerName[f];
            }
            std::printf("       %-58s width %.3f: tips thumb %.1f index %.1f middle %.1f ring %.1f little %.1f\n", e.name.c_str(), width, tips[0] * 1000.0f,
                        tips[1] * 1000.0f, tips[2] * 1000.0f, tips[3] * 1000.0f, tips[4] * 1000.0f);
        }
        Check(rigid == rigidBack && widenedRigid == widened && turnMost <= 0.05 && knuckleMost <= 1e-4f,
              "l5 tables: %zu shipped (the grenade launcher's recorded holds %s): %d rigid, %d of them back bit for bit; %d widened, %d of them rigid after; each "
              "bone's turn against its parent's kept within %.4f degrees (bound 0.05; %s), each knuckle moved by the widening's own shift within %.3f mm (bound 0.1; "
              "%s); the fingertips moved up to %.1f mm (%s)",
              all.size(), haveRecorded ? "read from src\\m320.cpp" : "NOT read: src\\m320.cpp not found from here", rigid, rigidBack, widened, widenedRigid,
              turnMost, turnWorst.c_str(), knuckleMost * 1000.0f, knuckleWorst.c_str(), tipMost * 1000.0f, tipWorst.c_str());
        if (!haveRecorded)
            Skip("l5 the grenade launcher's recorded holds: src\\m320.cpp not found from here (run from the project folder or the worktree)");
    }

    // ---- l6. The grenade launcher: the rebase and the reach ----
    {
        Table skinnedCarry, palmOn, palmOff, rightPalm;
        handpose::SkinTable(m320carry::kFingers, skinnedCarry);
        handpose::Pose(handpose::Fingers{}, wordWidth, palmOn);
        handpose::Pose(handpose::Fingers{}, leftlike::Width(false, kFileWidth), palmOff);
        handpose::PoseSafe(handpose::Fingers{}, 1.0f, rightPalm);  // (the right glove's own width: hands.cpp's RightGloveWidth, freetune's 1)
        float inverse[12], rebase[12];
        const bool inverted = Invert(skinnedCarry[1], inverse);
        Compose(palmOn[1], inverse, rebase);
        const float carryWidth = WidthOf(m320carry::kFingers[1]);
        Check(inverted && MostApart(rebase, kIdentity, 12) <= 1e-4f,
              "l6 the carry: hands.cpp's rebase on it through SkinTable the identity within 1e-4 (%.1e; the carry was fitted at width %.3f): drawn as fitted, "
              "without its widening",
              MostApart(rebase, kIdentity, 12), carryWidth);
        if (haveRecorded) {
            int same = 0;
            for (int h = 0; h < 3; ++h)
                for (const float* palm : {palmOn[1], palmOff[1], rightPalm[1]}) {
                    Table skinned;
                    handpose::SkinTable(recordedOwn[h], skinned);
                    float a[12], b[12], with[12], without[12];
                    const bool ia = Invert(skinned[1], a), ib = Invert(recordedOwn[h][1], b);
                    Compose(palm, a, with);
                    Compose(palm, b, without);
                    same += ia && ib && std::memcmp(with, without, sizeof(with)) == 0;
                }
            Check(same == 9, "l6 the recorded holds (the rim's pinch, the push home, the barrel): their rebase the same with and without SkinTable, bit for bit, "
                             "on either palm (%d of 9)",
                  same);
        } else {
            Skip("l6 the recorded holds' rebase: src\\m320.cpp not found from here (run from the project folder or the worktree)");
        }
        // The module's own reach for the carry against the hand's middle as hands.cpp draws it there (the glove on the round's bone at the identity, every share 1).
        m320::SetHold(m320::Hold::kCarry, m320carry::kRoundInGlove, m320carry::kFingers);
        float apart[2][2] = {};
        for (int word = 1; word >= 0; --word) {
            const float (*palms[2])[12] = {word ? palmOn : palmOff, rightPalm};
            m320::Frame f;
            for (int side = 0; side < 2; ++side) {
                std::memcpy(f.palm[side], palms[side][1], sizeof(f.palm[side]));
                f.havePalm[side] = true;
            }
            m320::Update(f);  // (not in use: the module takes the palms and nothing else)
            for (int side = 0; side < 2; ++side) {
                // (hands.cpp: either hand's skinned with the word, the right's at its own proportions, freehands.txt rightwidth 1 1, the default; as made
                // without it: skinM320)
                const float (*table)[12] = word ? skinnedCarry : m320carry::kFingers;
                const float middle[3] = {side == 1 ? -m320::kHandInGlove[0] : m320::kHandInGlove[0], m320::kHandInGlove[1], m320::kHandInGlove[2]};
                float module[12], reach[3], gloveOnGun[12], sideRebase[12], back[12], hold[12], palm[12], drawn[12], at[3];
                m320::DrawnGloveFor(m320::Hold::kCarry, side, kIdentity, module);
                Apply(module, middle, reach);
                m320::GloveFor(m320::Hold::kCarry, side, kIdentity, gloveOnGun);
                float tableInverse[12];
                if (!Invert(table[1], tableInverse)) {
                    apart[word][side] = 1.0f;
                    continue;
                }
                Compose(palms[side][1], tableInverse, sideRebase);  // (hands.cpp's m320Rebase, in the left's layout)
                if (!Invert(sideRebase, back)) {
                    apart[word][side] = 1.0f;
                    continue;
                }
                if (side == 0) {
                    Compose(gloveOnGun, back, hold);  // (the glove: gloveOnGun times the rebase's inverse)
                    Compose(sideRebase, table[1], palm);  // (its palm bone: the rebase times the table's)
                } else {
                    float mirrored[12], left[12];
                    handpose::Mirror(back, mirrored);  // (RightGlove: the rebase's inverse mirrored into the right glove's)
                    Compose(gloveOnGun, mirrored, hold);
                    Compose(sideRebase, table[1], left);
                    handpose::Mirror(left, palm);  // (the fingers flipped onto the right glove: its palm bone 32 the left's 1 mirrored)
                }
                Compose(hold, palm, drawn);
                Apply(drawn, middle, at);
                apart[word][side] = Distance(reach, at);
            }
        }
        Check(apart[1][0] <= 5e-4f && apart[0][0] <= 5e-4f && apart[1][1] <= 5e-4f && apart[0][1] <= 5e-4f,
              "l6 the module's own reach for the carry (DrawnGloveFor, the palms given as hands.cpp gives them) against the hand's middle as hands.cpp draws "
              "it there: the left within 0.5 mm with the word and without (%.2f mm, %.2f); the right the same, its table whole with the word (the new hand, "
              "2026-12-09) and as made without it (%.2f mm, %.2f)",
              apart[1][0] * 1000.0f, apart[0][0] * 1000.0f, apart[1][1] * 1000.0f, apart[0][1] * 1000.0f);
    }

    // ---- l7. The wiring, read from src ----
    {
        const std::string hands = ReadText("src\\hands.cpp"), skin = ReadText("src\\skin.cpp"), skinH = ReadText("src\\skin.h");
        if (hands.empty() || skin.empty() || skinH.empty()) {
            Skip("l7 wiring: src\\hands.cpp, src\\skin.cpp or src\\skin.h not found from here (run from the project folder or the worktree)");
        } else {
            // hands.cpp: the word read once a frame, the width and slim from it at every place the left glove is posed; grip.txt's own width only where the
            // word is off (the left's fingers' else, the stand-in's unless its fingers are whole). Joint by joint too (PoseJoints): the M67's grip in the left
            // hand (lane-grenadehand-1209, merged with this lane on int-1209) posed at LeftWidth() and drawn through onSkin, never at grip.txt's width.
            size_t oldWidthPoses = 0;
            for (const char* call : {"handpose::Pose(", "handpose::PoseJoints("})
                for (size_t at = hands.find(call); at != std::string::npos; at = hands.find(call, at + 1)) {
                    const size_t end = hands.find(';', at);
                    if (hands.substr(at, end - at).find("g_leftWidth") != std::string::npos)
                        ++oldWidthPoses;
                }
            // Every such pose with the word off gives the old left's slim outright (leftlike::Slim(false, ...), leftlike::kOldSlim: handpose's own
            // unspecified slim is all of it since 2026-12-09), so leftlikeright 0 is the old left bit for bit (l1).
            const bool handsOk = CountOf(hands, "#include \"leftlike.h\"") == 1 && CountOf(hands, "g_leftLike = skin::LeftLikeRight();") == 1 &&
                                 oldWidthPoses == 2 && CountOf(hands, "oldFingers.slim = leftlike::Slim(false, oldFingers.slim);") == 1 &&
                                 CountOf(hands, "handpose::Pose(oldFingers, g_leftWidth, t.leftFingers);") == 1 &&
                                 CountOf(hands, "handpose::PoseJoints(grenaderows::kHandLeft, bareHands ? 1.0f : LeftWidth(), grip, leftlike::Slim(g_leftLike, 0.0f));") == 1 &&
                                 CountOf(hands, "relaxed.slim = wholeStandIn ? 1.0f : leftlike::kOldSlim;") == 1 &&
                                 CountOf(hands, "handpose::Pose(relaxed, wholeStandIn ? 1.0f : g_leftWidth, t.leftFingers);") == 1 &&
                                 CountOf(hands, "const bool wholeStandIn = g_leftLike || (skin::BareHold() && skin::BareArmsLately());") == 1 &&
                                 CountOf(hands, "posed.slim = leftlike::Slim(g_leftLike, posed.slim);") == 1 &&
                                 CountOf(hands, "own.slim = leftlike::Slim(g_leftLike, own.slim);") == 1 &&
                                 CountOf(hands, "const bool skinLook = leftlike::SkinTables(g_leftLike, bareHands);") == 1 &&
                                 CountOf(hands, "(LeftWidth() - 1.0f) * (1.0f - g_gripBlend)") == 1 && CountOf(hands, "g_leftWidth - 1.0f") == 0;
            // The left's V and magazine hold by leftlike.h's numbers with the word (the right glove's calls as before: today's numbers), and hands.cpp's own
            // numbers for both the ones l10 measures.
            const bool holdsOk = CountOf(hands, "void FingersOnLever(handpose::Fingers& fingers, float share, bool whole = false) {") == 1 &&
                                 CountOf(hands, "const float* const curl = whole ? leftlike::kLeverCurl : kLeverCurl;") == 1 &&
                                 CountOf(hands, "const float* const apart = whole ? leftlike::kLeverApart : kLeverApart;") == 1 &&
                                 CountOf(hands, "void FingersOnMagazine(handpose::Fingers& fingers, float share, bool whole = false) {") == 1 &&
                                 CountOf(hands, "const float* const onMag = whole ? leftlike::kOnMag : kOnMag;") == 1 &&
                                 CountOf(hands, "FingersOnLever(fingers, g_lever, g_leftLike);") == 1 &&
                                 CountOf(hands, "FingersOnMagazine(fingers, g_magFingers, g_leftLike);") == 1 &&
                                 CountOf(hands, "FingersOnLever(fingers, g_leverBy[1]);") == 1 &&
                                 CountOf(hands, "FingersOnMagazine(fingers, g_magFingersBy[1], wholeRight);") == 1 &&
                                 CountOf(hands, "FingersOnLever(") == 3 && CountOf(hands, "FingersOnMagazine(") == 3 &&
                                 CountOf(hands, "constexpr float kLeverCurl[4] = {0.292f, 0.288f, 0.90f, 0.90f};") == 1 &&
                                 CountOf(hands, "constexpr float kLeverApart[4] = {16.4f, -15.6f, -14.4f, -16.8f};") == 1 &&
                                 CountOf(hands, "constexpr float kLeverThumb = 0.30f, kLeverSpread = 0.4f;") == 1 &&
                                 CountOf(hands, "constexpr float kOnMag[4] = {0.306f, 0.281f, 0.219f, 0.156f}, kOnMagThumb = 0.905f, kOnMagSpread = 0.314f;") == 1 &&
                                 CountOf(hands, "constexpr float kOnMagThumbOut = 45.63f, kOnMagThumbRoll = 52.72f;") == 1 &&
                                 CountOf(hands, "const float press[5] = {-15.49f * g_magFingers, 0.0f, 0.0f, 0.0f, 0.0f};") == 1;
            // The right glove (the new hand, 2026-12-09): with the word at its own proportions (freehands.txt rightwidth 1 1) its held gun's, shell's and
            // grenade launcher's tables through SkinTable, its belly magazine at leftlike.h's numbers; on bare skin its held gun's and shell's either way;
            // otherwise as made. The bare left's shell pinch (barehold 0) through SkinTable with the word.
            const bool rightOk = CountOf(hands, "const bool wholeRight = leftlike::WholeRight(g_leftLike, width, slim);") == 1 &&
                                 CountOf(hands, "const bool skinRight = leftlike::SkinRightTables(g_leftLike, skin::BareHold() && skin::BareArmsLately(), width, slim);") == 1 &&
                                 CountOf(hands, "const leftlike::Table table = leftlike::Skinned(skinRight, work.heldFingers, skinTable);") == 1 &&
                                 CountOf(hands, "handpose::LeftToRight(leftlike::Skinned(skinRight, work.shell->fingers, skinTable), flipped);") == 1 &&
                                 CountOf(hands, "const bool skinM320 = m320Side == 0 ? g_leftLike : leftlike::WholeRight(g_leftLike, rightWidth, rightSlim);") == 1 &&
                                 CountOf(hands, "leftlike::Skinned(skinM320, m320Out.fingers, ") == 1 && CountOf(hands, "leftlike::Skinned(skinM320, m320Out.fingersAlt, ") == 1 &&
                                 CountOf(hands, "const leftlike::Table pinch = leftlike::Skinned(g_leftLike, shellOut.fingers, skinPinch);") == 1 &&
                                 CountOf(hands, "leftlike::Skinned(") == 6 && CountOf(hands, "const bool bareSkin = skin::BareHold() && skin::BareArmsLately();") == 0;
            const bool skinOk = CountOf(skin, "WordAt(line, \"leftlikeright\")") == 1 && CountOf(skin, "SetLeftLikeRight(leftLikeRight != 0);") == 1 &&
                                CountOf(skin, "SetLeftLikeRight(leftlike::kDefault);") == 1 && CountOf(skin, "bool LeftLikeRight() {") == 1 &&
                                CountOf(skin, "\"leftlikeright 0\"") >= 1;
            Check(handsOk && holdsOk && rightOk && skinOk && CountOf(skinH, "bool LeftLikeRight();") == 1,
                  "l7 wiring: hands.cpp reads the word once a frame and poses the left by it everywhere (grip.txt's width in %zu poses, the two where the word is "
                  "off, the old 0.88 given outright wherever it's off: %s); the left's V and magazine hold by leftlike.h's numbers with it, the right's magazine "
                  "too at its own proportions, its V and hands.cpp's own numbers as l10 has them (%s); the right glove's fitted tables whole with the word at "
                  "rightwidth 1 1, as before without it, the bare left's shell pinch whole with it (%s); skin.cpp's reader takes "
                  "\"leftlikeright\", sets and says it, resets it with no file and lists it (%s); skin.h declares it (%s)",
                  oldWidthPoses, handsOk ? "yes" : "NO", holdsOk ? "yes" : "NO", rightOk ? "yes" : "NO", skinOk ? "yes" : "NO",
                  CountOf(skinH, "bool LeftLikeRight();") == 1 ? "yes" : "NO");
        }
    }

    // ---- l8. Time ----
    {
        volatile float sink = 0.0f;
        auto best = [&](auto&& work) {
            double most = 1e9;
            for (int run = 0; run < 20; ++run) {
                const auto t0 = std::chrono::steady_clock::now();
                for (int i = 0; i < 1000; ++i)
                    work(i);
                const auto t1 = std::chrono::steady_clock::now();
                most = std::min(most, std::chrono::duration<double, std::micro>(t1 - t0).count() / 1000.0);
            }
            return most;
        };
        Table out;
        const double skin = best([&](int) {
            handpose::SkinTable(magposes::kG3a3Fingers, out);  // still widened (the carry's was timed till it was fitted again, 2026-12-09)
            sink = sink + out[3][3];
        });
        handpose::Fingers f;
        f.spread = kSpread;
        f.slim = 1.0f;
        const double pose = best([&](int i) {
            f.curl[0] = static_cast<float>(i % 10) * 0.1f;
            handpose::Pose(f, wordWidth, out);
            sink = sink + out[2][3];
        });
        Check(skin < 20.0 && pose < 20.0,
              "l8 time: SkinTable of a widened table %.2f microseconds, Pose %.2f (bounds 20 each; with the word at most five tables a frame go through SkinTable: "
              "the held gun's, a shell's, the launcher case's and the grenade launcher's two, %.3f ms)",
              skin, pose, 5.0 * skin / 1000.0);
    }

    // ---- l9. Every fitted hand table in the tree listed; the widened ones today's ----
    {
        // The tables declared there: each "float k...Fingers[" line (a key's dimension first or not) of src\magposes.h and src\magposes\*.h.
        std::vector<std::string> files = {"src\\magposes.h"};
        WIN32_FIND_DATAA found{};
        const HANDLE find = FindFirstFileA("src\\magposes\\*.h", &found);
        if (find != INVALID_HANDLE_VALUE) {
            do
                files.push_back(std::string("src\\magposes\\") + found.cFileName);
            while (FindNextFileA(find, &found));
            FindClose(find);
        }
        std::vector<std::string> declared, unlisted, newWidened;
        bool read = files.size() > 1;
        for (const std::string& file : files) {
            const std::string text = ReadText(file.c_str());
            read = read && !text.empty();
            for (size_t at = text.find("constexpr float k"); at != std::string::npos; at = text.find("constexpr float k", at + 1)) {
                const size_t name = at + std::strlen("constexpr float "), bracket = text.find('[', name), line = text.find('\n', name);
                if (bracket == std::string::npos || (line != std::string::npos && bracket > line))
                    continue;
                const std::string n = text.substr(name, bracket - name);
                if (n.size() > 7 && n.compare(n.size() - 7, 7, "Fingers") == 0)
                    declared.push_back(n);
            }
        }
        for (const std::string& n : declared) {
            const std::string full = "magposes::" + n;
            bool listed = false;
            for (const Named& s : kShipped)
                listed = listed || std::strcmp(s.name, full.c_str()) == 0 || (std::strncmp(s.name, full.c_str(), full.size()) == 0 && s.name[full.size()] == '[');
            if (!listed)
                unlisted.push_back(full);
        }
        int widened = 0;
        for (const Named& s : kShipped) {
            if (TableRigid(s.table))
                continue;
            ++widened;
            bool today = false;
            for (const char* w : kWidenedToday)
                today = today || std::strcmp(w, s.name) == 0;
            if (!today)
                newWidened.push_back(s.name);
        }
        auto names = [](const std::vector<std::string>& v) {
            std::string s;
            for (size_t i = 0; i < v.size() && i < 6; ++i)
                s += (i ? ", " : "") + v[i];
            return v.size() > 6 ? s + ", ..." : s.empty() ? std::string("none") : s;
        };
        // (Every one named, not six: each is a table to fit again, tools/wholefit.cpp says how far each sinks drawn whole.)
        for (const std::string& n : newWidened)
            std::printf("     l9 widened, not today's: %s (fitted on the old glove, the palm 1.15 across and the fingers at 0.88: to fit again at the glove's own "
                        "width with the fingers whole)\n", n.c_str());
        if (!read) {
            Skip("l9 listed: src\\magposes.h or src\\magposes\\*.h not found from here (run from the project folder or the worktree)");
        } else {
            Check(unlisted.empty() && newWidened.empty() && !declared.empty(),
                  "l9 listed: every hand table declared in src\\magposes (%zu, in %zu files) in this test's list, so l3 and l5 check it (not listed: %s); of the "
                  "list's %zu, %d widened: today's %zu and %zu fitted since (%s), each to be fitted again at the glove's own width with the fingers whole "
                  "(each fitter's default since 2026-12-09, tools/magfit.cpp's and the rest; \"oldhand\" the old glove): rigid, SkinTable gives it back bit for "
                  "bit, the word draws it as fitted",
                  declared.size(), files.size(), names(unlisted).c_str(), std::size(kShipped), widened, std::size(kWidenedToday), newWidened.size(),
                  names(newWidened).c_str());
        }
        // The hand tables declared outside src\magposes: every "constexpr float k<name>[...][12]" of src\*.h and src\*.cpp whose bones are a glove's (the
        // left's 23, handpose::kBones; the right's 22, kRightBones), each one this test knows. Merged into int-1209 on 2026-12-09: the knife's hand and Dima's
        // machete's (kniferows.h, lane-machete-1209: the game's own right hand on each at idle, recorded, each bone made rigid again by tools/knifegrip.cpp;
        // the left's the same mirrored), rigid within 1e-3 as the mortar's right hand (m224hold.h, the game's own too): drawn as recorded with the new hand,
        // in either glove. The AS Val's (src\asvalrows.h) are its magposes tables above; the Javelin (src\javelin.h, lane-javelin-1209) has none of its own:
        // its hands are the game's own at rest on its two grips, learned in play (skin::RigRestRight, LauncherLeftGrip). A new one fails here till it's
        // listed and posed by l3, l5 and l11.
        struct Outside {
            const char* file;
            const char* name;
        };
        const Outside kOutside[] = {{"kniferows.h", "kHoldHand"},      {"kniferows.h", "kMacheteHoldHand"}, {"m224hold.h", "kRightHand"},
                                    {"m224hold.h", "kLeftHand"},       {"m320carry.h", "kFingers"},         {"pistolposes.h", "kCarry"},
                                    {"pistolposes.h", "kFlat"},        {"pistolposes.h", "kSeated"},        {"pistolposes.h", "kGamePinch"},
                                    {"pistolposes.h", "kCarryG2"},     {"pistolposes.h", "kSlide"},         {"pistolposes.h", "kSlideLeft"},
                                    {"pistolposes.h", "kSlidePinch"},  {"rocketposes.h", "kFingers"},       {"shellposes.h", "kFingers"},
                                    {"m320.cpp", "kBones7350"},        {"m320.cpp", "kBones7433"},          {"m320.cpp", "kBones7469"}};
        std::vector<std::string> outsideFiles;
        for (const char* pattern : {"src\\*.h", "src\\*.cpp"}) {
            WIN32_FIND_DATAA source{};
            const HANDLE findSource = FindFirstFileA(pattern, &source);
            if (findSource == INVALID_HANDLE_VALUE)
                continue;
            do
                outsideFiles.push_back(source.cFileName);
            while (FindNextFileA(findSource, &source));
            FindClose(findSource);
        }
        std::vector<std::string> outsideFound, outsideUnknown, outsideWith;
        for (const std::string& file : outsideFiles) {
            const std::string text = ReadText(("src\\" + file).c_str());
            int here = 0;
            for (size_t at = text.find("constexpr float k"); at != std::string::npos; at = text.find("constexpr float k", at + 1)) {
                const size_t name = at + std::strlen("constexpr float "), line = std::min(text.find('\n', name), text.size());
                const size_t bracket = text.find('[', name), end = std::min({text.find('=', name), text.find('{', name), text.find(';', name), line});
                if (bracket == std::string::npos || bracket > end)
                    continue;
                std::vector<std::string> dims;
                for (size_t open = bracket; open < end && text[open] == '['; ) {
                    const size_t close = text.find(']', open);
                    if (close == std::string::npos || close > end)
                        break;
                    dims.push_back(text.substr(open + 1, close - open - 1));
                    open = close + 1;
                }
                if (dims.size() < 2 || dims.back() != "12")
                    continue;
                const std::string& bones = dims[dims.size() - 2];
                if (bones != "kBones" && bones != "handpose::kBones" && bones != "23" && bones != "kRightBones" && bones != "handpose::kRightBones" &&
                    bones != "22")
                    continue;
                const std::string n = text.substr(name, bracket - name);
                ++here;
                outsideFound.push_back(file + " " + n);
                bool known = false;
                for (const Outside& o : kOutside)
                    known = known || (file == o.file && n == o.name);
                if (!known)
                    outsideUnknown.push_back(file + " " + n);
            }
            if (here > 0)
                outsideWith.push_back(file + " " + std::to_string(here));
        }
        if (outsideFiles.empty()) {
            Skip("l9 outside src\\magposes: src\\*.h not found from here (run from the project folder or the worktree)");
        } else {
            float knifeDet = 0.0f, knifeOrtho = 0.0f;
            for (const float (*hand)[12] : {kniferows::kHoldHand, kniferows::kMacheteHoldHand, m224hold::kRightHand})
                Rigidity(hand, kRightBones, knifeDet, knifeOrtho);
            // (The Javelin's and the AS Val's headers read with the rest: here, and none of the tables found in them.)
            bool noneOwn = !ReadText("src\\javelin.h").empty() && !ReadText("src\\asvalrows.h").empty();
            for (const std::string& found : outsideFound)
                noneOwn = noneOwn && found.rfind("javelin.h ", 0) != 0 && found.rfind("asvalrows.h ", 0) != 0;
            Check(outsideUnknown.empty() && outsideFound.size() == std::size(kOutside) && knifeDet <= kRigid && knifeOrtho <= kRigid && noneOwn,
                  "l9 outside src\\magposes: %zu hand tables declared in src (%s), every one this test knows (%zu; not known: %s), none in src\\javelin.h or "
                  "src\\asvalrows.h (%s); the knife's and the machete's hands (kniferows.h) and the mortar's right hand rigid (each bone's determinant off 1 by "
                  "%.1e at most, orthonormal within %.1e): drawn as recorded with the new hand, either glove",
                  outsideFound.size(), names(outsideWith).c_str(), std::size(kOutside), names(outsideUnknown).c_str(),
                  noneOwn ? "both read, none" : "NOT so: one of them missing or with a table", knifeDet, knifeOrtho);
        }
        // Tables of the lanes of 2026-12-09 not merged into int-1209 that fit a hand outside src\magposes (lane-scarhlever-1209's scarhhook.h, the SCAR-H's
        // hooked index): each that's here is read as text, every 3x4 of twelve numbers in it rigid within 1e-3 (fitted at the glove's own width with the
        // fingers whole: drawn as fitted), else l9 fails till it's fitted again, as wanted. Each that isn't here: a note, no failure. (The AS Val's and the
        // base grip's, read here so till their lanes merged, are listed above now.)
        struct Later {
            std::string path;
            const char* lane;
        };
        const std::vector<Later> later = {{"src\\scarhhook.h", "lane-scarhlever-1209"}};
        std::vector<std::string> widenedLater;
        int present = 0;
        size_t groups = 0;
        for (const Later& l : later) {
            const std::string text = ReadText(l.path.c_str());
            if (text.empty()) {
                std::printf("     l9 note: %s is not on this branch (%s not merged): skipped, not failed\n", l.path.c_str(), l.lane);
                continue;
            }
            ++present;
            int off = 0;
            for (const std::vector<float>& m : TwelveGroups(text)) {
                ++groups;
                off += std::fabs(Det(m.data()) - 1.0f) > 1e-3f;
            }
            if (off > 0)
                widenedLater.push_back(l.path + " (" + std::to_string(off) + " bones off rigid)");
        }
        if (present > 0)
            Check(widenedLater.empty(),
                  "l9 the lanes' tables here (%d of %zu files, %zu 3x4s): every one fitted at the glove's own width with the fingers whole (rigid within "
                  "1e-3), not on the old 1.15 palm with the fingers at 0.88 (to fit again: %s)",
                  present, later.size(), groups, names(widenedLater).c_str());
    }

    // ---- l10. The two holds made of finger numbers, on the game's meshes ----
    {
        meshdump::Mesh gun;
        std::vector<meshdump::GloveVertex> glove;
        std::vector<int> gloveTris;
        if (!meshdump::LoadGun(dir, gun) || !meshdump::LoadGlove(dir, glove, gloveTris)) {
            Skip("l10 the V and the magazine on the meshes: the M416's or the gloves' mesh dump (gun_vb0.bin, mesh_13755_15051_vb0.bin) not in %s",
                 dir.c_str());
        } else {
            // The V on the M416's charging handle: the glove at reload.h's kOnLever, hands.cpp's FingersOnLever at share 1 (the controller's curls, apart,
            // thumb and spread all the V's), measured as tools/leverfit.cpp measures it (leverv.h), against the fit of 2026-10-31's own bounds. (In its own
            // scope: its fields, about 430 MB, gone before the magazine's in this 32-bit process.)
            {
                leverv::Handle handle;
                handle.Build(gun);
                auto onLever = [](const float* curl, const float* apart, float slim) {
                    handpose::Fingers f;
                    for (int i = 0; i < 4; ++i)
                        f.curl[i] = curl[i], f.apart[i] = apart[i];
                    f.thumb = kLeverThumb, f.spread = kLeverSpread, f.slim = slim;
                    return f;
                };
                const leverv::Fit on = handle.Measure(glove, onLever(leftlike::kLeverCurl, leftlike::kLeverApart, leftlike::Slim(true, 0.0f)), wordWidth, true);
                const leverv::Fit off = handle.Measure(glove, onLever(kLeverCurlToday, kLeverApartToday, leftlike::Slim(false, 0.0f)),
                                                       leftlike::Width(false, kFileWidth), true);
                const leverv::Fit old = handle.Measure(glove, onLever(kLeverCurlToday, kLeverApartToday, leftlike::Slim(true, 0.0f)), wordWidth, true);
                const bool found = handle.bar.lo[0] < handle.bar.hi[0] && handle.shaft.lo[0] < handle.shaft.hi[0];
                auto fit = [](const leverv::Fit& m) {
                    char s[256];
                    std::snprintf(s, sizeof(s), "in the gun %.2f mm at most, the index %.2f and the middle %.2f mm from the handle, its neck, shaft and latch %.2f "
                                                "and %.2f clear, the receiver %.2f mm in at most at any pull: %s",
                                  m.sink * 1000.0f, m.touch[0] * 1000.0f, m.touch[1] * 1000.0f, m.clear[0] * 1000.0f, m.clear[1] * 1000.0f,
                                  m.pullSink * 1000.0f, leverv::Holds(m) ? "as fitted" : "NOT as fitted");
                    return std::string(s);
                };
                Check(found && leverv::Holds(on) && leverv::Holds(off),
                      "l10 the V on the M416's charging handle (the glove at reload.h's kOnLever; nothing past 0.25 mm in, the index and middle within 0.5 mm of "
                      "the handle, 1.5 mm or more clear of its neck, shaft and latch, the receiver 0.3 mm in at most): with the word (leftlike.h's numbers) %s; "
                      "without it (today's, at 1.15 with the fingers slimmed) %s (today's numbers at the word's posing, the review's finding: %s)",
                      fit(on).c_str(), fit(off).c_str(), fit(old).c_str());
            }

            // The belly magazine: the glove round it at pouch.cpp's hold (read from src\pouch.cpp, tidied as pouch.cpp tidies it at load), hands.cpp's
            // FingersOnMagazine at share 1 and the thumb's press; each glove vertex's depth in the magazine (0.5 mm voxels), none past magfit's 1.5 mm.
            const std::string pouch = ReadText("src\\pouch.cpp");
            const char* const holdAt = "float g_holdBy[2][12] = {{";
            float hold[12] = {};
            int numbers = 0;
            if (const size_t at = pouch.find(holdAt); at != std::string::npos) {
                const char* p = pouch.c_str() + at + std::strlen(holdAt);
                while (numbers < 12 && *p && *p != '}') {
                    if (*p == '-' || *p == '.' || (*p >= '0' && *p <= '9')) {
                        char* end = nullptr;
                        hold[numbers++] = std::strtof(p, &end);
                        p = end;
                    } else {
                        ++p;
                    }
                }
            }
            if (numbers != 12) {
                Skip("l10 the magazine on the meshes: pouch.cpp's hold (\"%s\") not read from src\\pouch.cpp (run from the project folder or the worktree)",
                     holdAt);
            } else {
                {  // (pouch.cpp's Tidy: the rotation made exactly orthonormal)
                    float* r0 = hold;
                    float* r1 = hold + 4;
                    float* r2 = hold + 8;
                    auto normalize = [](float* v) {
                        const float n = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
                        if (n > 0.0f)
                            v[0] /= n, v[1] /= n, v[2] /= n;
                    };
                    normalize(r0);
                    const float d = r1[0] * r0[0] + r1[1] * r0[1] + r1[2] * r0[2];
                    for (int i = 0; i < 3; ++i)
                        r1[i] -= d * r0[i];
                    normalize(r1);
                    r2[0] = r0[1] * r1[2] - r0[2] * r1[1];
                    r2[1] = r0[2] * r1[0] - r0[0] * r1[2];
                    r2[2] = r0[0] * r1[1] - r0[1] * r1[0];
                }
                // The magazine (the gun's bone 4) in the glove's bind space, as a field.
                meshdump::Mesh magazine;
                std::vector<int> map(gun.part.size(), -1);
                float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
                for (size_t t = 0; t + 2 < gun.tris.size(); t += 3) {
                    if (gun.part[gun.tris[t]] != meshdump::kMagazineBone)
                        continue;
                    for (int c = 0; c < 3; ++c) {
                        const int v = gun.tris[t + c];
                        if (map[v] < 0) {
                            map[v] = static_cast<int>(magazine.part.size());
                            float p[3];
                            meshdump::Apply(hold, &gun.pos[v * 3], p);
                            for (int k = 0; k < 3; ++k)
                                magazine.pos.push_back(p[k]), lo[k] = std::min(lo[k], p[k]), hi[k] = std::max(hi[k], p[k]);
                            magazine.part.push_back(0);
                        }
                        magazine.tris.push_back(map[v]);
                    }
                }
                leverv::Field field;
                for (int k = 0; k < 3; ++k)
                    lo[k] -= 0.01f, hi[k] += 0.01f;  // (a vertex off the grid is far from it: only those in it are measured)
                field.solid.Build(magazine, lo, hi, 0.0005f, -1);
                field.distance = meshdump::DistanceField(field.solid);
                // Each part's deepest (m; negative: in): [0] the palm, [1] the thumb ... [5] the little finger.
                auto depths = [&](const float* curl, float width, float slim, float out[6]) {
                    handpose::Fingers f;
                    for (int i = 0; i < 4; ++i)
                        f.curl[i] = curl[i];
                    f.thumb = kOnMagThumb, f.spread = kOnMagSpread, f.thumbOut = kOnMagThumbOut, f.thumbRoll = kOnMagThumbRoll, f.slim = slim;
                    Table bones;
                    handpose::Pose(f, width, bones);
                    const float press[5] = {kOnMagPress, 0.0f, 0.0f, 0.0f, 0.0f};
                    handpose::BendFurther(bones, press);
                    for (int i = 0; i < 6; ++i)
                        out[i] = 1.0f;
                    for (const meshdump::GloveVertex& v : glove) {
                        if (v.finger < -1 || v.finger > 4)
                            continue;
                        float sum[3] = {};
                        for (int k = 0; k < 4; ++k) {
                            if (v.weight[k] <= 0.0f || v.bone[k] < 0 || v.bone[k] >= kBones)
                                continue;
                            float p[3];
                            meshdump::Apply(bones[v.bone[k]], v.pos, p);
                            for (int c = 0; c < 3; ++c)
                                sum[c] += v.weight[k] * p[c];
                        }
                        out[v.finger + 1] = std::min(out[v.finger + 1], field.At(sum));
                    }
                };
                float magOn[6], magOff[6], magOld[6];
                depths(leftlike::kOnMag, wordWidth, leftlike::Slim(true, 0.0f), magOn);
                depths(kOnMagToday, leftlike::Width(false, kFileWidth), leftlike::Slim(false, 0.0f), magOff);
                depths(kOnMagToday, wordWidth, leftlike::Slim(true, 0.0f), magOld);
                auto within = [](const float* m) { return *std::min_element(m, m + 6) >= -0.0015f - 1e-6f; };
                auto in = [](const float* m) {
                    char s[160];
                    std::snprintf(s, sizeof(s), "the thumb %.2f mm in, the index %.2f, the middle %.2f, the ring %.2f, the little finger %.2f, the palm %.2f",
                                  std::max(0.0f, -m[1]) * 1000.0f, std::max(0.0f, -m[2]) * 1000.0f, std::max(0.0f, -m[3]) * 1000.0f,
                                  std::max(0.0f, -m[4]) * 1000.0f, std::max(0.0f, -m[5]) * 1000.0f, std::max(0.0f, -m[0]) * 1000.0f);
                    return std::string(s);
                };
                Check(within(magOn) && within(magOff) && field.distance.size() > 0,
                      "l10 the belly magazine (pouch.cpp's hold, hands.cpp's FingersOnMagazine at share 1 and the thumb's press; no vertex more than 1.5 mm in, "
                      "magfit's limit): with the word (leftlike.h's curls) %s; without it (today's) %s (today's curls at the word's posing, the review's "
                      "finding: %s: %s)",
                      in(magOn).c_str(), in(magOff).c_str(), in(magOld).c_str(), within(magOld) ? "within" : "past the limit");
            }
        }
    }

    // ---- l11. Every pose path, both hands, with the word: every drawn bone rigid (the new hand, every player's since 2026-12-09) ----
    // Each way hands.cpp poses a glove or hands it a table, as it does with weapon.txt leftlikeright on (the default) and the right glove at its own
    // proportions (freehands.txt rightwidth 1 1, the default): every bone of the left (0-22) and of the right (23-44) drawn with a determinant of 1
    // within 1e-3 (nothing widened, no finger slimmed, nothing mirrored inside out).
    {
        struct Path {
            const char* name;
            float det = 0.0f, ortho = 0.0f;
            int poses = 0;
        };
        Path left[] = {{"the free fingers (Pose at Width(true), Slim(true))"}, {"the stand-in's relaxed hand"},
                       {"round the charging handle and a magazine (leftlike.h's V and curls)"}, {"the M67's grip, joint by joint (PoseJoints, slim 1)"},
                       {"every fitted table through SkinTable (onSkin)"}, {"the grenade launcher's at work, rebased on the palm"},
                       {"the bare left's shell pinch off the rig, on its own palm"}, {"the pistol's holds on the bare hand (pistolposes.h)"},
                       {"the knife's and the machete's holds mirrored onto it (kniferows.h)"}, {"KeepOutOfGun's spheres and the fallback (Pose at LeftWidth())"}};
        Path right[] = {{"the free fingers (PoseRight at rightwidth 1 1)"}, {"round a magazine (leftlike.h's curls) and the V (hands.cpp's)"},
                        {"a held gun's and a shell's fitted tables, skinned and flipped (LeftToRight)"},
                        {"the grenade launcher's at work, skinned, rebased on its palm, flipped"}, {"the M67's grip flipped onto it"},
                        {"the knife's and the machete's holds (kniferows.h, their own bones)"}};
        auto rigid = [](Path& p, const float (*t)[12], int count) {
            Rigidity(t, count, p.det, p.ortho);
            ++p.poses;
        };
        const float width = leftlike::Width(true, kFileWidth);
        for (int i = 0; i < 500; ++i) {
            const handpose::Fingers f = RandomHand(false);
            handpose::Fingers posed = f, own = f;
            posed.slim = leftlike::Slim(true, f.slim);
            own.slim = 1.0f;  // (RightFreeFingers(slim): freehands.txt's slim, 1)
            Table l;
            RightTable r;
            handpose::Pose(posed, width, l);
            rigid(left[0], l, kBones);
            handpose::Pose(posed, leftlike::Width(true, kFileWidth), l);  // (KeepOutOfGun, the fallback: LeftWidth(), Slim(g_leftLike, ...))
            rigid(left[9], l, kBones);
            handpose::PoseRight(own, 1.0f, r);
            rigid(right[0], r, kRightBones);
        }
        {
            handpose::Fingers relaxed;
            relaxed.spread = kSpread;
            relaxed.slim = 1.0f;  // (wholeStandIn: the word)
            Table l;
            handpose::Pose(relaxed, 1.0f, l);
            rigid(left[1], l, kBones);
        }
        // The V and the magazine: hands.cpp's FingersOnLever and FingersOnMagazine with leftlike.h's numbers (the right's V with hands.cpp's own), the share
        // a quarter to all of it, posed as each glove is.
        for (const float share : {0.25f, 0.5f, 1.0f})
            for (const bool lever : {true, false}) {
                handpose::Fingers f;
                f.spread = kSpread;
                f.slim = 1.0f;
                for (int k = 0; k < 4; ++k) {
                    const float curl = lever ? leftlike::kLeverCurl[k] : leftlike::kOnMag[k];
                    f.curl[k] += (curl - f.curl[k]) * share;
                    if (lever)
                        f.apart[k] = leftlike::kLeverApart[k] * share;
                }
                f.thumb = lever ? 0.30f * share : 0.905f * share;
                Table l;
                RightTable r;
                handpose::Pose(f, 1.0f, l);
                rigid(left[2], l, kBones);
                handpose::PoseRight(f, 1.0f, r);
                rigid(right[1], r, kRightBones);
            }
        {
            Table grip;
            RightTable flipped;
            handpose::PoseJoints(grenaderows::kHandLeft, 1.0f, grip, leftlike::Slim(true, 0.0f));
            rigid(left[3], grip, kBones);
            handpose::LeftToRight(grip, flipped);
            rigid(right[4], flipped, kRightBones);
        }
        for (const Named& n : kShipped) {
            Table skinned;
            RightTable flipped;
            handpose::SkinTable(n.table, skinned);
            rigid(left[4], skinned, kBones);
            handpose::LeftToRight(skinned, flipped);
            rigid(right[2], flipped, kRightBones);
        }
        // The grenade launcher's, rebased on each glove's palm as hands.cpp rebases them (the palm times the skinned table's palm's inverse, each bone).
        {
            Table palmOn, rightPalm;
            handpose::Pose(handpose::Fingers{}, width, palmOn);
            handpose::PoseSafe(handpose::Fingers{}, 1.0f, rightPalm);
            std::vector<const float (*)[12]> m320Tables = {m320carry::kFingers};
            if (haveRecorded)
                for (int h = 0; h < 3; ++h)
                    m320Tables.push_back(recordedOwn[h]);
            for (const float (*t)[12] : m320Tables) {
                Table skinned;
                handpose::SkinTable(t, skinned);
                float inverse[12];
                if (!Invert(skinned[1], inverse))
                    continue;
                for (int side = 0; side < 2; ++side) {
                    float rebase[12];
                    Compose(side == 0 ? palmOn[1] : rightPalm[1], inverse, rebase);
                    Table out;
                    for (int b = 0; b < kBones; ++b)
                        Compose(rebase, skinned[b], out[b]);
                    if (side == 0) {
                        rigid(left[5], out, kBones);
                    } else {
                        RightTable flipped;
                        handpose::LeftToRight(out, flipped);
                        rigid(right[3], flipped, kRightBones);
                    }
                }
            }
        }
        // The bare left's shell pinch (hands.cpp, barehold 0): its bones on its own palm (the table's palm's inverse times each), skinned with the word.
        {
            Table skinned, onPalm;
            handpose::SkinTable(shellposes::kFingers, skinned);
            float inverse[12];
            if (Invert(skinned[1], inverse)) {
                for (int b = 0; b < kBones; ++b)
                    Compose(inverse, skinned[b], onPalm[b]);
                rigid(left[6], onPalm, kBones);
            }
        }
        for (const float (*t)[12] : {pistolposes::kCarry, pistolposes::kFlat, pistolposes::kSeated, pistolposes::kGamePinch, pistolposes::kCarryG2,
                                     pistolposes::kSlide, pistolposes::kSlideLeft, pistolposes::kSlidePinch})
            rigid(left[7], t, kBones);
        for (const float (*hand)[12] : {kniferows::kHoldHand, kniferows::kMacheteHoldHand}) {
            Table knife;
            handpose::RightToLeft(hand, knife);
            rigid(left[8], knife, kBones);
            rigid(right[5], hand, kRightBones);
        }
        bool ok = true;
        std::string worst;
        float worstDet = 0.0f;
        for (Path* side : {left, right}) {
            const int n = side == left ? static_cast<int>(std::size(left)) : static_cast<int>(std::size(right));
            for (int i = 0; i < n; ++i) {
                const Path& p = side[i];
                ok = ok && p.poses > 0 && p.det <= 1e-3f && p.ortho <= 1e-3f;
                if (p.det >= worstDet)
                    worstDet = p.det, worst = std::string(side == left ? "the left's " : "the right's ") + p.name;
                Check(p.poses > 0 && p.det <= 1e-3f && p.ortho <= 1e-3f, "l11 %s %s: %d poses, every bone's determinant within %.1e of 1 (bound 1e-3), %.1e off "
                      "orthonormal", side == left ? "left: " : "right:", p.name, p.poses, p.det, p.ortho);
            }
        }
        std::printf("     l11 every pose path of both hands with the word: %s; the most off: %s (%.1e)\n", ok ? "all rigid" : "NOT all rigid", worst.c_str(),
                    worstDet);
    }

    // ---- l12. The word off: the old left bit for bit on every path that poses it (handpose's own slim pinned at the old 0.88 for the old calls) ----
    {
        const float oldSlim = leftlike::kOldSlim, newSlim = 1.0f;
        int differ[4] = {};
        for (int i = 0; i < 500; ++i) {
            handpose::Fingers f = RandomHand(false);
            handpose::Fingers now = f;
            now.slim = leftlike::Slim(false, f.slim);  // (KeepOutOfGun, the free fingers' else, the fallback: Slim(g_leftLike, ...) with it off)
            Table a, b;
            handpose::Pose(now, leftlike::Width(false, kFileWidth), a);
            handpose::Tune("slim", &oldSlim, 1);
            handpose::Pose(f, kFileWidth, b);  // (as before 2026-12-09)
            handpose::Tune("slim", &newSlim, 1);
            differ[0] += std::memcmp(a, b, sizeof(a)) != 0;
        }
        {
            // The stand-in's relaxed hand: today's call (relaxed.slim the old slim, grip.txt's width) against the old (its slim left 0).
            handpose::Fingers now, was;
            now.spread = was.spread = kSpread;
            now.slim = leftlike::kOldSlim;
            Table a, b;
            handpose::Pose(now, kFileWidth, a);
            handpose::Tune("slim", &oldSlim, 1);
            handpose::Pose(was, kFileWidth, b);
            handpose::Tune("slim", &newSlim, 1);
            differ[1] += std::memcmp(a, b, sizeof(a)) != 0;
        }
        {
            // The M67's grip in the left hand: PoseJoints at grip.txt's width with Slim(false, 0) against the old call with no slim.
            Table a, b;
            handpose::PoseJoints(grenaderows::kHandLeft, kFileWidth, a, leftlike::Slim(false, 0.0f));
            handpose::Tune("slim", &oldSlim, 1);
            handpose::PoseJoints(grenaderows::kHandLeft, kFileWidth, b);
            handpose::Tune("slim", &newSlim, 1);
            differ[2] += std::memcmp(a, b, sizeof(a)) != 0;
            // On bare skin (width 1): the same, both through SkinTable as onSkin has them.
            Table c, d, sc, sd;
            handpose::PoseJoints(grenaderows::kHandLeft, 1.0f, c, leftlike::Slim(false, 0.0f));
            handpose::Tune("slim", &oldSlim, 1);
            handpose::PoseJoints(grenaderows::kHandLeft, 1.0f, d);
            handpose::Tune("slim", &newSlim, 1);
            handpose::SkinTable(c, sc);
            handpose::SkinTable(d, sd);
            differ[3] += std::memcmp(sc, sd, sizeof(sc)) != 0;
        }
        Check(differ[0] == 0 && differ[1] == 0 && differ[2] == 0 && differ[3] == 0,
              "l12 the word off: the old left bit for bit on every path that poses it: the free fingers, KeepOutOfGun's spheres and the fallback (500 hands: "
              "%d differ); the stand-in (%d); the M67's grip at grip.txt's width (%d) and on bare skin through SkinTable (%d) (the old calls with handpose's "
              "own slim pinned at 0.88 as it was before 2026-12-09)",
              differ[0], differ[1], differ[2], differ[3]);
    }

    // ---- l13. The word off on the holds fitted again for the new hand (tools/refit.h, 2026-12-09) ----
    // What "leftlikeright 0" gives since the 25 tables fitted on the old glove that day were fitted again at the glove's own width with the fingers whole
    // (docs/research/left-hand-like-right.md section 13): the old left's own posing (l1, l12: its palm grip.txt's 1.15 across, its fingers 0.88, its
    // cuff and forearm CuffWiden(1.15)) with today's holds, each table drawn as it is with the word off. So those 25 are drawn rigid, at the glove's own
    // width with the fingers whole, as the old look has drawn its rigid holds all along (the magazines and levers of kRigidBefore, rigid as fitted
    // since before the word: main before 2026-12-09). Pinned here: the 25 rigid, their wrist bones (the cuff's 0, 4 and 5, the palm's 1) the identity
    // as Pose's at width 1, drawn as they are with the word off and the same with it on; and on the gloves' mesh (skipped without the dump), the wrist
    // straight (the solved forearm's frames the glove's own, the cuff on them CuffWiden at the word's width, as
    // PlaceForearms puts it off the handguard): no crack (no two vertices of the left glove at one place in the mesh, its watch's too, apart), and
    // the wrist's step the old look's own: across each edge of the wrist band (both ends weighted to the wrist's and the palm's bones alone, the
    // palm's share differing), how far apart its two ends are moved by being moved differently (each end's blended move applied to the edge's
    // middle). With the word off on each of the 25 the same as on the holds rigid since before the word, and as on the old look's free hand and its
    // widened holds (the 13 still so, drawn as made: the palm 1.15 against the cuff's 1.075, as the 25 were before the refit, their wrist bones
    // Pose's at 1.15 to the five places written, git 63a44be), the palm now a little narrower than the cuff where it was a little wider; with the word
    // on nothing (the cuff on the forearm the identity).
    {
        static const char* const kRefitted[] = {
            "magposes::kKh2002Fingers",          "magposes::kM16a4Fingers",          "magposes::kM4a1Fingers",          "magposes::kM16a4LeverFingers",
            "magposes::kM4a1LeverFingers",       "magposes::kMk11LeverFingers",      "magposes::kM240LeverOverFingers", "magposes::kPkpLeverOverFingers",
            "magposes::kRpkLeverOverFingers",    "magposes::kAsValLeverUnderFingers", "magposes::kAek971BaseFingers",   "magposes::kAk74BaseFingers",
            "magposes::kAks74uBaseFingers",      "magposes::kAn94BaseFingers",       "magposes::kG3a3BaseFingers",      "magposes::kKh2002BaseFingers",
            "magposes::kM16a4BaseFingers",       "magposes::kM4a1BaseFingers",       "magposes::kMk11BaseFingers",      "magposes::kRpkBaseFingers",
            "magposes::kSaiga12kBaseFingers",    "magposes::kUmp45BaseFingers",      "shellposes::kFingers",            "rocketposes::kFingers",
            "m320carry::kFingers",
        };
        static const char* const kRigidBefore[] = {
            "magposes::kAek971Fingers",  "magposes::kAek971LeverFingers", "magposes::kAk74Fingers",         "magposes::kAk74LeverFingers",
            "magposes::kAks74uFingers",  "magposes::kAks74uLeverFingers", "magposes::kAn94Fingers",         "magposes::kAn94LeverFingers",
            "magposes::kG3a3LeverFingers", "magposes::kM240Fingers",      "magposes::kM240LidFingers",      "magposes::kM249Fingers",
            "magposes::kM249LidFingers", "magposes::kMk11Fingers",        "magposes::kPkpFingers",          "magposes::kPkpLidFingers",
            "magposes::kRpkFingers",     "magposes::kSaiga12kFingers",    "magposes::kSaiga12kLeverFingers", "magposes::kUmp45Fingers",
            "magposes::kUmp45LeverFingers",
        };
        const auto find = [](const char* name) -> const float(*)[12] {
            for (const Named& n : kShipped)
                if (std::strcmp(n.name, name) == 0)
                    return n.table;
            return nullptr;
        };
        const float offWidth = leftlike::Width(false, kFileWidth), onWidth = leftlike::Width(true, kFileWidth);
        int missing = 0, notRigid = 0, notAsMade = 0, notSameOn = 0, beforeNotRigid = 0;
        float wristMost = 0.0f, palmBeforeMost = 0.0f;
        std::vector<const float(*)[12]> refitted, before, widened;
        for (const char* name : kRefitted) {
            const auto t = find(name);
            if (!t) {
                ++missing;
                continue;
            }
            refitted.push_back(t);
            notRigid += !TableRigid(t);
            for (const int b : {0, 1, 4, 5})
                wristMost = std::max(wristMost, MostApart(t[b], kIdentity, 12));
            Table scratch;
            notAsMade += leftlike::Skinned(leftlike::SkinTables(false, false), t, scratch) != t;  // (the word off: the table itself)
            const leftlike::Table on = leftlike::Skinned(leftlike::SkinTables(true, false), t, scratch);
            notSameOn += std::memcmp(on, t, sizeof(Table)) != 0;  // (the word on: through SkinTable, a rigid table back bit for bit)
        }
        for (const char* name : kRigidBefore) {
            const auto t = find(name);
            if (!t) {
                ++missing;
                continue;
            }
            before.push_back(t);
            beforeNotRigid += !TableRigid(t);
            palmBeforeMost = std::max(palmBeforeMost, MostApart(t[1], kIdentity, 12));
        }
        for (const char* name : kWidenedToday)
            if (const auto t = find(name))
                widened.push_back(t);
        Check(missing == 0 && notRigid == 0 && wristMost <= 1e-4f && notAsMade == 0 && notSameOn == 0 && beforeNotRigid == 0 && palmBeforeMost <= 1e-4f &&
                  widened.size() == std::size(kWidenedToday),
              "l13 the word off on the holds fitted again: the %zu tables fitted again for the new hand rigid (%d not), their wrist bones (0, 1, 4, 5) the "
              "identity as Pose's at width 1 (%.1e off at most), each drawn as it is with the word off (%d not) and the same with it on (%d differ): with the "
              "word off at the glove's own width with the fingers whole, as the old look has always drawn the %zu holds rigid since before the word (%d not "
              "rigid, their palms the identity within %.1e); %d named here not shipped",
              refitted.size(), notRigid, wristMost, notAsMade, notSameOn, before.size(), beforeNotRigid, palmBeforeMost, missing);

        Glove g;
        if (!LoadGloves(dir, g)) {
            Skip("l13 the wrist on the gloves' mesh: the gloves' mesh dump (mesh_13755_15051_vb0.bin, _ib.bin) isn't in %s", dir.c_str());
        } else {
            // The left glove's vertices (its watch's too), and those at one place in the mesh (the same position, as the dump has it).
            std::vector<int> verts;
            {
                std::vector<char> seen(g.verts.size(), 0);
                for (const int i : g.left)
                    if (!seen[i])
                        seen[i] = 1, verts.push_back(i);
            }
            std::sort(verts.begin(), verts.end(), [&](int a, int b) {
                const float *p = g.verts[a].p, *q = g.verts[b].p;
                return p[0] != q[0] ? p[0] < q[0] : p[1] != q[1] ? p[1] < q[1] : p[2] < q[2];
            });
            std::vector<std::vector<int>> places;  // two or more vertices at one place
            int weightedApart = 0;                 // of them, places whose vertices are weighted differently
            for (size_t i = 0; i < verts.size();) {
                size_t j = i + 1;
                while (j < verts.size() && std::memcmp(g.verts[verts[j]].p, g.verts[verts[i]].p, sizeof(float) * 3) == 0)
                    ++j;
                if (j - i > 1) {
                    places.emplace_back(verts.begin() + i, verts.begin() + j);
                    bool apart = false;
                    for (size_t k = i + 1; k < j; ++k)
                        apart = apart || std::memcmp(g.verts[verts[k]].bone, g.verts[verts[i]].bone, sizeof(int) * 4) != 0 ||
                                std::memcmp(g.verts[verts[k]].weight, g.verts[verts[i]].weight, sizeof(float) * 4) != 0;
                    weightedApart += apart;
                }
                i = j;
            }
            // The palm's share of a vertex's weights, and whether it's weighted to the wrist's and the palm's bones alone (0, 1, 4, 5).
            const auto palmShare = [&](int v, bool& wristOnly) {
                const Glove::Vertex& x = g.verts[v];
                float palm = 0.0f, sum = 0.0f;
                wristOnly = true;
                for (int s = 0; s < 4; ++s) {
                    if (x.weight[s] <= 0.0f)
                        continue;
                    const int b = x.bone[s];
                    wristOnly = wristOnly && (b == 0 || b == 1 || b == 4 || b == 5);
                    palm += b == 1 ? x.weight[s] : 0.0f;
                    sum += x.weight[s];
                }
                return sum > 0.0f ? palm / sum : 0.0f;
            };
            // The wrist band: each edge of the left's triangles both of whose ends are weighted to those bones alone, the palm's share differing.
            std::vector<std::pair<int, int>> band;
            for (size_t t = 0; t + 2 < g.left.size(); t += 3)
                for (int e = 0; e < 3; ++e) {
                    int a = g.left[t + e], b = g.left[t + (e + 1) % 3];
                    if (a > b)
                        std::swap(a, b);
                    bool wa = false, wb = false;
                    const float sa = palmShare(a, wa), sb = palmShare(b, wb);
                    if (wa && wb && sa != sb)
                        band.emplace_back(a, b);
                }
            std::sort(band.begin(), band.end());
            band.erase(std::unique(band.begin(), band.end()), band.end());
            // A vertex's move as the shader blends it (its bones' moves by its weights), and a point moved by it.
            const auto blendOf = [&](int v, const float(*moves)[12], double* m) {
                const Glove::Vertex& x = g.verts[v];
                double sum = 0.0;
                for (int k = 0; k < 12; ++k)
                    m[k] = 0.0;
                for (int s = 0; s < 4; ++s) {
                    if (x.weight[s] <= 0.0f)
                        continue;
                    for (int k = 0; k < 12; ++k)
                        m[k] += x.weight[s] * static_cast<double>(moves[x.bone[s]][k]);
                    sum += x.weight[s];
                }
                if (sum > 0.0)
                    for (int k = 0; k < 12; ++k)
                        m[k] /= sum;
            };
            const auto moved = [](const double* m, const double* p, double* out) {
                for (int i = 0; i < 3; ++i)
                    out[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
            };
            const auto apartMm = [](const double* a, const double* b) {
                return 1000.0 * std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
            };
            // The bones drawn: the table's (or the free hand's), the cuff's three on the forearm's frames (the glove's own: the wrist straight) widened by
            // CuffWiden at this width.
            const auto drawnWith = [&](const float(*table)[12], float cuffWidth, Table out) {
                std::memcpy(out, table, sizeof(Table));
                float cuff[12];
                handpose::CuffWiden(cuffWidth, cuff);
                for (const int b : {0, 4, 5})
                    std::memcpy(out[b], cuff, sizeof(cuff));
            };
            struct Wrist {
                double crack = 0.0;  // mm: the most apart two vertices at one place in the mesh are drawn
                double step = 0.0;   // mm: the most an edge of the wrist band's two ends are moved apart by being moved differently
                double jump = 0.0;   // that edge's palm share from end to end
                double length = 0.0; // and its length as made, mm
            };
            const auto measure = [&](const float(*bones)[12]) {
                Wrist w;
                for (const std::vector<int>& place : places) {
                    double first[3];
                    SkinVertex(g.verts[place[0]], bones, bones, first);
                    for (size_t k = 1; k < place.size(); ++k) {
                        double p[3];
                        SkinVertex(g.verts[place[k]], bones, bones, p);
                        w.crack = std::max(w.crack, apartMm(p, first));
                    }
                }
                for (const auto& [a, b] : band) {
                    double ma[12], mb[12], middle[3], pa[3], pb[3], ends[2][3];
                    for (int k = 0; k < 3; ++k) {
                        middle[k] = 0.5 * (static_cast<double>(g.verts[a].p[k]) + g.verts[b].p[k]);
                        ends[0][k] = g.verts[a].p[k], ends[1][k] = g.verts[b].p[k];
                    }
                    blendOf(a, bones, ma);
                    blendOf(b, bones, mb);
                    moved(ma, middle, pa);
                    moved(mb, middle, pb);
                    const double d = apartMm(pa, pb);
                    if (d > w.step) {
                        bool wa = false, wb = false;
                        w.step = d;
                        w.jump = std::fabs(palmShare(a, wa) - palmShare(b, wb));
                        w.length = apartMm(ends[0], ends[1]);
                    }
                }
                return w;
            };
            Table drawn;
            // The old look's free hand (relaxed, grip.txt's spread) and the new hand's.
            handpose::Fingers relaxed;
            relaxed.spread = kSpread;
            relaxed.slim = leftlike::Slim(false, 0.0f);
            Table freeHand;
            handpose::Pose(relaxed, offWidth, freeHand);
            drawnWith(freeHand, offWidth, drawn);
            const Wrist freeOff = measure(drawn);
            relaxed.slim = leftlike::Slim(true, 0.0f);
            handpose::Pose(relaxed, onWidth, freeHand);
            drawnWith(freeHand, onWidth, drawn);
            const Wrist freeOn = measure(drawn);
            // Each group's range of steps, and its most crack.
            struct Range {
                double low = 1e9, high = 0.0, crack = 0.0;
                void Add(const Wrist& w) { low = std::min(low, w.step), high = std::max(high, w.step), crack = std::max(crack, w.crack); }
            } refitOff, refitOn, beforeOff, widenedOff;
            for (const auto t : refitted) {
                drawnWith(t, offWidth, drawn);
                refitOff.Add(measure(drawn));
                Table scratch;
                drawnWith(leftlike::Skinned(leftlike::SkinTables(true, false), t, scratch), onWidth, drawn);
                refitOn.Add(measure(drawn));
            }
            for (const auto t : before) {
                drawnWith(t, offWidth, drawn);
                beforeOff.Add(measure(drawn));
            }
            for (const auto t : widened) {
                drawnWith(t, offWidth, drawn);
                widenedOff.Add(measure(drawn));
            }
            const double crackMost = std::max({freeOff.crack, freeOn.crack, refitOff.crack, refitOn.crack, beforeOff.crack, widenedOff.crack});
            // The same step as the old look's rigid holds and as its free hand and widened holds, within 0.05 mm (the tables' five places at 1.2 m from
            // the bind space's origin: 0.012 mm).
            const bool asBefore = refitOff.high - beforeOff.low <= 0.05 && beforeOff.high - refitOff.low <= 0.05;
            const bool asOld = std::fabs(refitOff.high - freeOff.step) <= 0.05 && std::fabs(refitOff.low - freeOff.step) <= 0.05 &&
                               std::fabs(widenedOff.high - freeOff.step) <= 0.05 && std::fabs(widenedOff.low - freeOff.step) <= 0.05;
            Check(crackMost <= 0.001 && asBefore && asOld && refitOn.high <= 0.05 && freeOn.step <= 0.05 && !band.empty(),
                  "l13 the wrist on the gloves' mesh, the wrist straight (the left glove's %zu vertices, %zu places with two or more, %d of them weighted "
                  "differently; the wrist band %zu edges): no crack (the most apart at one place %.4f mm, every hand below); the wrist's step with the word "
                  "off on the %zu holds fitted again %.2f to %.2f mm, on the %zu rigid since before the word %.2f to %.2f, on the old look's free hand %.2f "
                  "(an edge %.1f mm long, its palm share %.2f from end to end), on the %zu still widened %.2f to %.2f: the old look's own; with the word on "
                  "%.3f at most (the free hand %.3f)",
                  verts.size(), places.size(), weightedApart, band.size(), crackMost, refitted.size(), refitOff.low, refitOff.high, before.size(),
                  beforeOff.low, beforeOff.high, freeOff.step, freeOff.length, freeOff.jump, widened.size(), widenedOff.low, widenedOff.high, refitOn.high,
                  freeOn.step);
        }
    }

    std::printf("%d of %d checks failed\n", g_failed, g_checks);
    return g_failed;
}
