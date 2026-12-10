// The hands' stretch check (src/stretch.h) as hands.cpp runs it at every stage that makes a hand's bones, without the game:
//   s1  the spread (SpreadOf) of known matrices: a turn, a scale, the glove's widened palm, a shear, a mirror, a flattened one, numbers not finite
//   s2  the quick bounds (QuickInside) never call a matrix inside that the exact spread puts outside (200 000 made-up matrices, each limit), and take most
//       of the gloves' own bones without the exact spread
//   s3  every hand the mod has is clean: handpose::Pose over 3000 hands at every width and slimming, the right glove's (PoseRight), on skin (SkinTable),
//       bent further (BendFurther), PoseJoints; every fitted table shipped (magposes with the PKP's, the Saiga 12K's and the Stinger aerial's lift,
//       rocketposes, shellposes, pistolposes, m320carry), on skin and flipped onto the right glove; each blended onto the controller's own relaxed and
//       closed hands (hands.cpp's BlendAbout, copied) at every share; every hold shipped that a glove's place is put on a turn
//   s4  a blend between two hands a half turn apart (the Mk11's palm-up take onto its over-the-top hold, done bone by bone): a finger's joint off by more
//       than 5 cm found, the bone and its parent named, from where it starts (found at each share exactly where a joint is more than 5 cm off: from
//       share 0.35 with the lever's fingers as fitted on the old glove, from between 0.35 and 0.5 since they were fitted again for the new hand,
//       2026-12-09), none at shares 0 and 0.05; a quarter turn's stays under
//   s5  the rods' leads named: a finger bone moved 6 cm off its joint (a joint), one drawn twice its length (a stretch), heldtest 4's scripted glove as
//       it was (its palm vector's x the wrong way: not a turn, 0.76 to 1.19) found at its place, heldtest 3's and the corrected 4's clean; d: heldtest.h's
//       LeverWrist, the glove hands.cpp gives heldtest 3 and 4 now, clean at its place over and under, either side's handle
//   s6  the right glove: its bones found by their own numbers (23-44) and their twins' words
//   s7  the arm (CheckArm): armik::Solve's frames clean (both arms, the cuff widened as the glove at 1.15 and 1.5); a frame moved 6 cm, the upper arm off
//       its elbow, a frame scaled: each found at its frame
//   s8  a frame's findings (Note, FirstStage) and the line (StepSay, LineText): each stage's first kept, the stage that made it, once a second at most
//       with the frames counted, the words
//   s9  the time: each check well under the frame (microseconds a call)
// Usage: stretchtest
// The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <limits>
#include <random>

#include "../src/armik.h"
#include "../src/handpose.h"
#include "../src/heldtest.h"
#include "../src/m320carry.h"
#include "../src/magposes.h"
#include "../src/f2000rows.h"  // (the F2000's fitted tables come with its header: the street guns' lane)
#include "../src/sg553rows.h"  // (the SG 553's too)
#include "../src/g36crows.h"   // (the G36C's too)
#include "../src/p90rows.h"    // (the P90's too)
#include "../src/pistolposes.h"
#include "../src/reload.h"
#include "../src/rocketposes.h"
#include "../src/shellposes.h"
#include "../src/stretch.h"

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

constexpr float kPi = 3.14159265f;
constexpr float kNaN = std::numeric_limits<float>::quiet_NaN();
using Table = float[handpose::kBones][12];
using RightTable = float[handpose::kRightBones][12];

// ---- hands.cpp's own matrix helpers, copied (its BlendAbout: each matrix's turn blended as a quaternion, the rest of it straight, about a point) ----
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
void Transform(const float* m, const float* p, float* out) {
    for (int i = 0; i < 3; ++i)
        out[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
}
void Compose(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        out[i * 4 + 3] += a[i * 4 + 3];
    }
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
    Transform(a, p, pa);
    Transform(b, p, pb);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[i * 3 + j];
        out[i * 4 + 3] = pa[i] + (pb[i] - pa[i]) * s - (m[i * 3] * p[0] + m[i * 3 + 1] * p[1] + m[i * 3 + 2] * p[2]);
    }
}
// A whole table blended onto another, each bone about its own joint (hands.cpp's way with every fitted table).
void BlendTable(const Table a, const float (*b)[12], float s, Table out) {
    for (int k = 0; k < handpose::kBones; ++k) {
        float pivot[3];
        handpose::Pivot(k, pivot);
        BlendAbout(a[k], b[k], s, pivot, out[k]);
    }
}

// A turn about a unit axis through a point, as a 3x4.
void TurnAbout(const float* axis, float radians, const float* at, float* out) {
    const float c = std::cos(radians), s = std::sin(radians), t = 1.0f - c, x = axis[0], y = axis[1], z = axis[2];
    const float r[9] = {t * x * x + c, t * x * y - s * z, t * x * z + s * y, t * x * y + s * z, t * y * y + c, t * y * z - s * x,
                        t * x * z - s * y, t * y * z + s * x, t * z * z + c};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = r[i * 3 + j];
        out[i * 4 + 3] = at[i] - (r[i * 3] * at[0] + r[i * 3 + 1] * at[1] + r[i * 3 + 2] * at[2]);
    }
}
void Euler(float ax, float ay, float az, float* out) {  // degrees, about x then y then z, no move
    const float zero[3] = {0, 0, 0}, X[3] = {1, 0, 0}, Y[3] = {0, 1, 0}, Z[3] = {0, 0, 1};
    float a[12], b[12], c[12], t[12];
    TurnAbout(X, ax * kPi / 180.0f, zero, a);
    TurnAbout(Y, ay * kPi / 180.0f, zero, b);
    TurnAbout(Z, az * kPi / 180.0f, zero, c);
    Compose(b, a, t);
    Compose(c, t, out);
}

bool Near(float a, float b, float within) {
    return std::fabs(a - b) <= within;
}

// ---- s1 ----
void RowSpread() {
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    float turn[12];
    Euler(30, 40, 50, turn);
    turn[3] = 0.3f, turn[7] = -2.0f, turn[11] = 7.0f;  // (a move changes nothing)
    const float scaled[12] = {0.5f, 0, 0, 1, 0, 1, 0, 2, 0, 0, 2.0f, 3};
    Table posed;
    handpose::Pose(handpose::Fingers{}, 1.15f, posed);  // (its palm, bone 1: widened 1.15 across the hand)
    const float mirror[12] = {-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    const float flat[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0};
    const float notFinite[12] = {kNaN, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    const stretch::Spread a = stretch::SpreadOf(identity), b = stretch::SpreadOf(turn), c = stretch::SpreadOf(scaled), d = stretch::SpreadOf(posed[1]),
                          e = stretch::SpreadOf(mirror), f = stretch::SpreadOf(flat), g = stretch::SpreadOf(notFinite);
    // heldtest 4's scripted glove as hands.cpp builds it: the bind space's own axes onto its along, palm and across (along.palm 0.42: not a turn).
    const float along[3] = {-0.976f, 0.217f, 0.0f}, palm[3] = {-0.217f, 0.976f, 0.0f};
    const float across[3] = {along[1] * palm[2] - along[2] * palm[1], along[2] * palm[0] - along[0] * palm[2], along[0] * palm[1] - along[1] * palm[0]};
    constexpr float kBindAlong[3] = {0.437f, -0.544f, 0.716f}, kBindPalm[3] = {-0.639f, -0.748f, -0.179f}, kBindAcross[3] = {0.633f, -0.380f, -0.675f};
    float shear[12] = {};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            shear[i * 4 + j] = along[i] * kBindAlong[j] + palm[i] * kBindPalm[j] + across[i] * kBindAcross[j];
    const stretch::Spread h = stretch::SpreadOf(shear);
    Report("s1a", "the spread of a turn, a scale and the glove's widened palm", Near(a.least, 1, 1e-5f) && Near(a.most, 1, 1e-5f) && !a.flipped &&
                                                                                 Near(b.least, 1, 1e-5f) && Near(b.most, 1, 1e-5f) && !b.flipped &&
                                                                                 Near(c.least, 0.5f, 1e-5f) && Near(c.most, 2.0f, 1e-5f) &&
                                                                                 Near(d.least, 1, 2e-3f) && Near(d.most, 1.15f, 2e-3f),
           "identity %.5f to %.5f; a turn %.5f to %.5f; diag(0.5, 1, 2) %.5f to %.5f; the palm at width 1.15 %.4f to %.4f", a.least, a.most, b.least, b.most,
           c.least, c.most, d.least, d.most);
    Report("s1b", "a mirror and a flattened one turned inside out; numbers not finite none of this check's",
           e.flipped && f.flipped && Near(f.least, 0, 1e-6f) && !g.finite && stretch::Score(g, stretch::kBone) == 0.0f && stretch::Score(e, stretch::kBone) > 1.0f,
           "mirror flipped %d; flat flipped %d (least %.6f); not finite: finite %d, score %.1f", e.flipped, f.flipped, f.least, g.finite,
           stretch::Score(g, stretch::kBone));
    Report("s1c", "heldtest 4's scripted glove: not a turn (0.76 to 1.19)", Near(h.least, 0.759f, 0.005f) && Near(h.most, 1.193f, 0.005f) && !h.flipped,
           "%.4f to %.4f, flipped %d", h.least, h.most, h.flipped);
}

// ---- s2 ----
void RowQuick() {
    std::mt19937 rng(1125);
    std::uniform_real_distribution<float> angle(-180.0f, 180.0f), scale(0.3f, 2.2f), shear(-0.6f, 0.6f), coin(0.0f, 1.0f);
    const stretch::Limits limits[3] = {stretch::kPlace, stretch::kBone, stretch::kFrame};
    int wrong = 0, insideQuick = 0, insideExact = 0;
    for (int n = 0; n < 200000; ++n) {
        float turn[12], m[12];
        Euler(angle(rng), angle(rng), angle(rng), turn);
        // A scale and a shear (most near 1: the gloves' own), then the turn.
        const bool near1 = coin(rng) < 0.5f;
        const float sx = near1 ? 1.0f + (scale(rng) - 1.25f) * 0.2f : scale(rng), sy = near1 ? 1.0f + (scale(rng) - 1.25f) * 0.2f : scale(rng),
                    sz = near1 ? 1.0f + (scale(rng) - 1.25f) * 0.2f : scale(rng);
        const float k = coin(rng) < 0.5f ? 0.0f : shear(rng) * (near1 ? 0.2f : 1.0f);
        const float s[12] = {sx, k, 0, 0, 0, sy, 0, 0, 0, 0, sz, 0};
        Compose(turn, s, m);
        if (coin(rng) < 0.05f)
            m[0] = -m[0], m[4] = -m[4], m[8] = -m[8];  // (a mirror)
        for (const stretch::Limits& l : limits) {
            const bool quick = stretch::QuickInside(m, l);
            const bool exact = stretch::Score(stretch::SpreadOf(m), l) <= 1.0f;
            wrong += quick && !exact;
            insideQuick += quick;
            insideExact += exact;
        }
    }
    // The gloves' own bones (Pose at every width): how many the quick bounds take alone.
    int bones = 0, quickBones = 0;
    for (float width : {0.8f, 1.0f, 1.15f, 1.3f, 1.5f})
        for (float curl : {0.0f, 0.5f, 1.0f}) {
            handpose::Fingers f;
            f.curl[0] = f.curl[1] = f.curl[2] = f.curl[3] = curl;
            f.thumb = curl;
            Table t;
            handpose::Pose(f, width, t);
            for (int b = 0; b < handpose::kBones; ++b, ++bones)
                quickBones += stretch::QuickInside(t[b], stretch::kBone);
        }
    Report("s2", "the quick bounds never call inside what the exact spread puts outside, and take most of the gloves' own bones", wrong == 0 && quickBones * 10 >= bones * 9,
           "wrong %d of 600000 (inside: quick %d, exact %d); the gloves' own bones taken by the bounds alone %d of %d", wrong, insideQuick, insideExact, quickBones,
           bones);
}

// ---- s3 ----
struct Named {
    const char* name;
    const float (*table)[12];
};
static_assert(magposes::kFim92LiftKeys == 7, "the Stinger's aerial lift: one kShipped entry and one hold a key");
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
    // (Operation Swordbreaker's PKP and Saiga 12K, and the Stinger's aerial lifted by the hand: merged after this check was written, the review of 2026-11-25.)
    {"magposes::kPkpFingers", magposes::kPkpFingers}, {"magposes::kPkpLidFingers", magposes::kPkpLidFingers},
    {"magposes::kPkpLeverOverFingers", magposes::kPkpLeverOverFingers}, {"magposes::kPkpLeverUnderFingers", magposes::kPkpLeverUnderFingers},
    {"magposes::kSaiga12kFingers", magposes::kSaiga12kFingers}, {"magposes::kSaiga12kLeverFingers", magposes::kSaiga12kLeverFingers},
    {"magposes::kSaiga12kLeverUnderFingers", magposes::kSaiga12kLeverUnderFingers},
    // (Comrades' AS Val, fitted from its own recorded reloads, 2026-12-09: src/asvalrows.h.)
    {"magposes::kAsValFingers", magposes::kAsValFingers}, {"magposes::kAsValLeverFingers", magposes::kAsValLeverFingers},
    {"magposes::kAsValLeverUnderFingers", magposes::kAsValLeverUnderFingers},
    // (Comrades' F2000, fitted from its own recorded reloads at the glove's own width, fingers whole, 2026-12-09: src/f2000rows.h, the street guns' lane.)
    {"magposes::kF2000Fingers", magposes::kF2000Fingers}, {"magposes::kF2000LeverFingers", magposes::kF2000LeverFingers},
    {"magposes::kF2000LeverUnderFingers", magposes::kF2000LeverUnderFingers},
    // (Comrades' SG 553, fitted from its own recorded reloads at the glove's own width, fingers whole, 2026-12-09: src/sg553rows.h, the street guns' lane.)
    {"magposes::kSg553Fingers", magposes::kSg553Fingers}, {"magposes::kSg553LeverFingers", magposes::kSg553LeverFingers},
    {"magposes::kSg553LeverUnderFingers", magposes::kSg553LeverUnderFingers},
    // (Comrades' G36C and P90, fitted at the glove's own width, fingers whole, 2026-12-09: src/g36crows.h and src/p90rows.h, the street guns' lane.)
    {"magposes::kG36cFingers", magposes::kG36cFingers}, {"magposes::kG36cLeverFingers", magposes::kG36cLeverFingers},
    {"magposes::kP90Fingers", magposes::kP90Fingers}, {"magposes::kP90LeverFingers", magposes::kP90LeverFingers},
    {"magposes::kFim92LiftFingers[0]", magposes::kFim92LiftFingers[0]}, {"magposes::kFim92LiftFingers[1]", magposes::kFim92LiftFingers[1]},
    {"magposes::kFim92LiftFingers[2]", magposes::kFim92LiftFingers[2]}, {"magposes::kFim92LiftFingers[3]", magposes::kFim92LiftFingers[3]},
    {"magposes::kFim92LiftFingers[4]", magposes::kFim92LiftFingers[4]}, {"magposes::kFim92LiftFingers[5]", magposes::kFim92LiftFingers[5]},
    {"magposes::kFim92LiftFingers[6]", magposes::kFim92LiftFingers[6]},
    {"rocketposes::kFingers", rocketposes::kFingers}, {"shellposes::kFingers", shellposes::kFingers}, {"m320carry::kFingers", m320carry::kFingers},
    {"pistolposes::kCarry", pistolposes::kCarry}, {"pistolposes::kFlat", pistolposes::kFlat}, {"pistolposes::kSeated", pistolposes::kSeated},
    {"pistolposes::kGamePinch", pistolposes::kGamePinch}, {"pistolposes::kCarryG2", pistolposes::kCarryG2}, {"pistolposes::kSlide", pistolposes::kSlide},
    {"pistolposes::kSlideLeft", pistolposes::kSlideLeft}, {"pistolposes::kSlidePinch", pistolposes::kSlidePinch},
    // (The base grip's, 2026-12-09: the magazine standing on the palm by its floor plate, fitted again that evening; tools/magfit.cpp base.)
    {"magposes::kAn94BaseFingers", magposes::kAn94BaseFingers}, {"magposes::kRpkBaseFingers", magposes::kRpkBaseFingers},
    {"magposes::kAek971BaseFingers", magposes::kAek971BaseFingers}, {"magposes::kAk74BaseFingers", magposes::kAk74BaseFingers},
    {"magposes::kG3a3BaseFingers", magposes::kG3a3BaseFingers}, {"magposes::kKh2002BaseFingers", magposes::kKh2002BaseFingers},
    {"magposes::kM16a4BaseFingers", magposes::kM16a4BaseFingers}, {"magposes::kM4a1BaseFingers", magposes::kM4a1BaseFingers},
    {"magposes::kAks74uBaseFingers", magposes::kAks74uBaseFingers}, {"magposes::kUmp45BaseFingers", magposes::kUmp45BaseFingers},
    {"magposes::kMk11BaseFingers", magposes::kMk11BaseFingers}, {"magposes::kSaiga12kBaseFingers", magposes::kSaiga12kBaseFingers},
    {"magposes::kAsValBaseFingers", magposes::kAsValBaseFingers},  // (the AS Val's, lane-asvalmag-1209)
};

// The most a table's joints are off their rigid places (each bone's own step off its parent's carry, added out along the finger, as CheckTable has it) and
// its worst spread score, found or not (for the lines).
void Measure(const float (*t)[12], float& jointMost, float& scoreMost, int* jointBone = nullptr) {
    const stretch::PivotTable& pivots = stretch::Pivots();
    float off[handpose::kBones][3] = {};
    for (int b = 0; b < handpose::kBones; ++b)
        scoreMost = std::fmax(scoreMost, stretch::Score(stretch::SpreadOf(t[b]), stretch::kBone));
    for (int depth = 1; depth <= 3; ++depth)
        for (int b = 0; b < handpose::kBones; ++b) {
            const int p = stretch::ParentOf(b);
            if (stretch::DepthOf(b) != depth || p < 0)
                continue;
            float at[3], carried[3];
            stretch::Apply(t[b], pivots.at[b], at);
            stretch::Apply(t[p], pivots.at[b], carried);
            for (int i = 0; i < 3; ++i)
                off[b][i] = off[p][i] + at[i] - carried[i];
            const float zero[3] = {0, 0, 0};
            const float d = stretch::Apart(off[b], zero);
            if (d > jointMost) {
                jointMost = d;
                if (jointBone)
                    *jointBone = b;
            }
        }
}

void RowClean() {
    std::mt19937 rng(20261125);
    std::uniform_real_distribution<float> u(0.0f, 1.0f);
    int found = 0, hands = 0;
    float jointMost = 0.0f, scoreMost = 0.0f;
    char first[512] = "";
    auto check = [&](const char* what, const float (*t)[12], bool right = false, const float (*rt)[12] = nullptr) {
        ++hands;
        const stretch::Finding f = right ? stretch::CheckRight(nullptr, rt) : stretch::CheckTable(nullptr, t);
        if (!right)
            Measure(t, jointMost, scoreMost);
        if (f.bad) {
            if (!found) {
                char words[256];
                stretch::FindingWords(f, words, sizeof(words));
                std::snprintf(first, sizeof(first), "%s: %s", what, words);
            }
            ++found;
        }
    };
    // a: the controller's own hands.
    for (int n = 0; n < 3000; ++n) {
        handpose::Fingers f;
        for (int i = 0; i < 4; ++i)
            f.curl[i] = u(rng), f.apart[i] = (u(rng) - 0.5f) * 20.0f;
        f.thumb = u(rng), f.spread = u(rng), f.thumbOut = u(rng) < 0.3f ? u(rng) * 60.0f : 0.0f, f.thumbRoll = u(rng) < 0.3f ? u(rng) * 40.0f : 0.0f;
        f.slim = u(rng) < 0.3f ? 0.5f + u(rng) : 0.0f;
        const float width = 0.8f + u(rng) * 0.7f;
        Table t, skin, bent;
        handpose::Pose(f, width, t);
        check("Pose", t);
        handpose::SkinTable(t, skin);
        check("SkinTable", skin);
        std::memcpy(bent, t, sizeof(bent));
        const float bend[5] = {(u(rng) - 0.5f) * 80.0f, (u(rng) - 0.5f) * 80.0f, (u(rng) - 0.5f) * 80.0f, (u(rng) - 0.5f) * 80.0f, (u(rng) - 0.5f) * 80.0f};
        handpose::BendFurther(bent, bend);
        check("BendFurther", bent);
        RightTable r;
        handpose::PoseRight(f, width, r);
        check("PoseRight", nullptr, true, r);
        handpose::JointPose jp;
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 3; ++j)
                jp.finger[i][j] = u(rng) * 100.0f;
        jp.thumbSpread = u(rng) * 30.0f, jp.thumbOut = u(rng) * 60.0f, jp.thumbRoll = u(rng) * 40.0f, jp.thumbKnuckle = u(rng) * 40.0f, jp.thumbLast = u(rng) * 40.0f;
        Table joints;
        handpose::PoseJoints(jp, 1.15f, joints);
        check("PoseJoints", joints);
    }
    const int ownFound = found;
    const float ownJoint = jointMost, ownScore = scoreMost;
    // b: every fitted table shipped, as it is, on skin and flipped onto the right glove; blended onto the controller's own relaxed and closed hands.
    jointMost = scoreMost = 0.0f;
    Table relaxed, closed;
    handpose::Pose(handpose::Fingers{}, 1.15f, relaxed);
    {
        handpose::Fingers f;
        f.curl[0] = f.curl[1] = f.curl[2] = f.curl[3] = 1.0f;
        f.thumb = 1.0f;
        handpose::Pose(f, 1.15f, closed);
    }
    float blendJoint = 0.0f;
    const char* worstTable = "";
    float worstTableJoint = 0.0f;
    int worstTableBone = -1;
    for (const Named& n : kShipped) {
        {
            float j = 0.0f, sc = 0.0f;
            int bone = -1;
            Measure(n.table, j, sc, &bone);
            if (j > worstTableJoint)
                worstTableJoint = j, worstTable = n.name, worstTableBone = bone;
        }
        check(n.name, n.table);
        Table skin;
        handpose::SkinTable(n.table, skin);
        check(n.name, skin);
        RightTable r;
        handpose::LeftToRight(n.table, r);
        check(n.name, nullptr, true, r);
        for (const Table* from : {&relaxed, &closed})
            for (float s : {0.1f, 0.25f, 0.35f, 0.5f, 0.65f, 0.75f, 0.9f}) {
                Table blended;
                BlendTable(*from, n.table, s, blended);
                check(n.name, blended);
                float j = 0.0f, sc = 0.0f;
                Measure(blended, j, sc);
                blendJoint = std::fmax(blendJoint, j);
            }
    }
    Report("s3a", "every hand of the controller's own is clean (Pose, SkinTable, BendFurther, PoseRight, PoseJoints)", ownFound == 0,
           "%d hands, %d found%s%s; the most a joint was off %.2f cm, the worst spread score %.3f", 5 * 3000, ownFound, ownFound ? ": the first " : "",
           ownFound ? first : "", ownJoint * 100.0f, ownScore);
    // c: every hold shipped that a glove's place is put on (handmag's GloveFor and the like invert them): a turn, so the fit stage's place check is quiet.
    struct Place {
        const char* name;
        const float* m;
    };
    const Place holds[] = {
        {"kAek971Hold", magposes::kAek971Hold}, {"kAek971LeverHold", magposes::kAek971LeverHold}, {"kAek971LeverUnderHold", magposes::kAek971LeverUnderHold},
        {"kAk74Hold", magposes::kAk74Hold}, {"kAk74LeverHold", magposes::kAk74LeverHold}, {"kAk74LeverUnderHold", magposes::kAk74LeverUnderHold},
        {"kAks74uHold", magposes::kAks74uHold}, {"kAks74uLeverHold", magposes::kAks74uLeverHold}, {"kAks74uLeverUnderHold", magposes::kAks74uLeverUnderHold},
        {"kAn94Hold", magposes::kAn94Hold}, {"kAn94LeverHold", magposes::kAn94LeverHold}, {"kAn94LeverUnderHold", magposes::kAn94LeverUnderHold},
        {"kBeltPinchHold", magposes::kBeltPinchHold}, {"kG3a3Hold", magposes::kG3a3Hold}, {"kG3a3LeverHold", magposes::kG3a3LeverHold},
        {"kKh2002Hold", magposes::kKh2002Hold}, {"kKh2002LeverHold", magposes::kKh2002LeverHold}, {"kM16a4Hold", magposes::kM16a4Hold},
        {"kM16a4LeverHold", magposes::kM16a4LeverHold}, {"kM240Hold", magposes::kM240Hold}, {"kM240LeverOverHold", magposes::kM240LeverOverHold},
        {"kM240LeverUnderHold", magposes::kM240LeverUnderHold}, {"kM240LidHold", magposes::kM240LidHold}, {"kM249Hold", magposes::kM249Hold},
        {"kM249LeverOverHold", magposes::kM249LeverOverHold}, {"kM249LeverUnderHold", magposes::kM249LeverUnderHold}, {"kM249LidHold", magposes::kM249LidHold},
        {"kM4a1Hold", magposes::kM4a1Hold}, {"kM4a1LeverHold", magposes::kM4a1LeverHold}, {"kMk11Hold", magposes::kMk11Hold},
        {"kMk11LeverHold", magposes::kMk11LeverHold}, {"kRpkHold", magposes::kRpkHold}, {"kRpkLeverOverHold", magposes::kRpkLeverOverHold},
        {"kRpkLeverUnderHold", magposes::kRpkLeverUnderHold}, {"kUmp45Hold", magposes::kUmp45Hold}, {"kUmp45LeverHold", magposes::kUmp45LeverHold},
        {"kPkpHold", magposes::kPkpHold}, {"kPkpLidHold", magposes::kPkpLidHold}, {"kPkpLeverOverHold", magposes::kPkpLeverOverHold},
        {"kPkpLeverUnderHold", magposes::kPkpLeverUnderHold}, {"kSaiga12kHold", magposes::kSaiga12kHold}, {"kSaiga12kLeverHold", magposes::kSaiga12kLeverHold},
        {"kSaiga12kLeverUnderHold", magposes::kSaiga12kLeverUnderHold}, {"kAsValHold", magposes::kAsValHold},
        {"kAsValLeverHold", magposes::kAsValLeverHold}, {"kAsValLeverUnderHold", magposes::kAsValLeverUnderHold},
        {"kF2000Hold", magposes::kF2000Hold}, {"kF2000LeverHold", magposes::kF2000LeverHold}, {"kF2000LeverUnderHold", magposes::kF2000LeverUnderHold},
        {"kSg553Hold", magposes::kSg553Hold}, {"kSg553LeverHold", magposes::kSg553LeverHold}, {"kSg553LeverUnderHold", magposes::kSg553LeverUnderHold},
        {"kG36cHold", magposes::kG36cHold}, {"kG36cLeverHold", magposes::kG36cLeverHold}, {"kP90Hold", magposes::kP90Hold},
        {"kP90LeverHold", magposes::kP90LeverHold},
        {"kFim92LiftGlove[0]", magposes::kFim92LiftGlove[0]},
        {"kFim92LiftGlove[1]", magposes::kFim92LiftGlove[1]}, {"kFim92LiftGlove[2]", magposes::kFim92LiftGlove[2]},
        {"kFim92LiftGlove[3]", magposes::kFim92LiftGlove[3]}, {"kFim92LiftGlove[4]", magposes::kFim92LiftGlove[4]},
        {"kFim92LiftGlove[5]", magposes::kFim92LiftGlove[5]}, {"kFim92LiftGlove[6]", magposes::kFim92LiftGlove[6]},
        {"reload::kOnLever", reload::kOnLever}, {"rocketposes::kCaseInHand", rocketposes::kCaseInHand}, {"shellposes::kShellInGlove", shellposes::kShellInGlove},
        {"m320carry::kRoundInGlove", m320carry::kRoundInGlove}, {"pistolposes::kOnPalmFlat", pistolposes::kOnPalmFlat},
        {"pistolposes::kOnPalmSeated", pistolposes::kOnPalmSeated}, {"pistolposes::kOnPalmGamePinch", pistolposes::kOnPalmGamePinch},
        {"pistolposes::kOnPalmG2", pistolposes::kOnPalmG2}, {"pistolposes::kSlidePalm", pistolposes::kSlidePalm},
        {"pistolposes::kSlideLeftPalm", pistolposes::kSlideLeftPalm}, {"pistolposes::kSlidePinchPalm", pistolposes::kSlidePinchPalm},
    };
    int holdsFound = 0;
    float holdWorst = 0.0f;
    const char* holdWorstName = "";
    for (const Place& p : holds) {
        holdsFound += stretch::CheckPlace(p.m).bad;
        const float s = stretch::Score(stretch::SpreadOf(p.m), stretch::kPlace);
        if (s > holdWorst)
            holdWorst = s, holdWorstName = p.name;
    }
    Report("s3c", "every hold shipped a glove's place is put on is a turn: the fit stage's place check quiet on them", holdsFound == 0,
           "%d holds, %d found; the worst spread score %.3f (%s)", static_cast<int>(std::size(holds)), holdsFound, holdWorst, holdWorstName);
    Report("s3b", "every fitted table shipped is clean, on skin, flipped, and blended onto the hand's own at every share",
           found == ownFound && jointMost < stretch::kJointMost && blendJoint < stretch::kJointMost,
           "%d tables (%d checks), %d found%s%s; the most a joint was off %.2f cm as shipped (%s, bone %d), %.2f cm blended; the worst spread score %.3f",
           static_cast<int>(std::size(kShipped)), hands - 5 * 3000, found - ownFound, found > ownFound ? ": the first " : "", found > ownFound ? first : "",
           jointMost * 100.0f, worstTable, worstTableBone, blendJoint * 100.0f, scoreMost);
}

// ---- s4 ----
void RowHalfTurn() {
    // The over-the-top hold as fitted (the Mk11's lever fingers), and the same hand turned a half turn about the palm's normal through the hand's middle:
    // the palm-up take, as a table in the bind space. Blended bone by bone, each about its own joint.
    const float (*over)[12] = magposes::kMk11LeverFingers;
    Table under;
    const float middle[3] = {0.537f, 1.098f, 0.207f};
    float axis[3] = {-0.639f, -0.748f, -0.179f};
    const float n = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    for (float& a : axis)
        a /= n;
    auto turned = [&](float degrees, Table out) {
        float turn[12];
        TurnAbout(axis, degrees * kPi / 180.0f, middle, turn);
        for (int b = 0; b < handpose::kBones; ++b)
            Compose(turn, over[b], out[b]);
    };
    turned(180.0f, under);
    float worst[6] = {}, quarterWorst = 0.0f;
    stretch::Finding at[6];
    const float shares[6] = {0.0f, 0.05f, 0.2f, 0.35f, 0.5f, 0.65f};
    for (int k = 0; k < 6; ++k) {
        Table blended;
        BlendTable(under, over, shares[k], blended);
        at[k] = stretch::CheckTable(nullptr, blended);
        float sc = 0.0f;
        Measure(blended, worst[k], sc);
    }
    for (float s : {0.25f, 0.5f, 0.75f}) {
        Table quarter, blended;
        turned(90.0f, quarter);
        BlendTable(quarter, over, s, blended);
        float sc = 0.0f;
        Measure(blended, quarterWorst, sc);
    }
    char words[256] = "";
    if (at[4].bad)
        stretch::FindingWords(at[4], words, sizeof(words));
    const bool named = at[4].bad && at[4].joint && at[4].bone >= 0 && at[4].parent == stretch::ParentOf(at[4].bone);
    bool fromWhereItStarts = true;  // found at each share exactly where a joint is over the bound
    for (int k = 0; k < 6; ++k)
        fromWhereItStarts = fromWhereItStarts && at[k].bad == (worst[k] > stretch::kJointMost);
    Report("s4", "a blend of two hands a half turn apart: a joint off by more than 5 cm found and named; a quarter turn's stays under",
           !at[0].bad && !at[1].bad && fromWhereItStarts && named && quarterWorst < stretch::kJointMost,
           "the most a joint is off at shares 0, 0.05, 0.2, 0.35, 0.5, 0.65: %.1f %.1f %.1f %.1f %.1f %.1f cm (found %d %d %d %d %d %d); at 0.5: %s; a quarter "
           "turn's blends at most %.1f cm",
           worst[0] * 100, worst[1] * 100, worst[2] * 100, worst[3] * 100, worst[4] * 100, worst[5] * 100, at[0].bad, at[1].bad, at[2].bad, at[3].bad, at[4].bad,
           at[5].bad, words, quarterWorst * 100.0f);
}

// ---- s5 ----
void HeldTestGlove(int test, bool fixed, float* out) {
    // hands.cpp's heldtest 3 and 4 (a lever on the gun's right): the bind space's own axes onto its along, palm and across, in the gun's axes.
    constexpr float kBindAlong[3] = {0.437f, -0.544f, 0.716f}, kBindPalm[3] = {-0.639f, -0.748f, -0.179f}, kBindAcross[3] = {0.633f, -0.380f, -0.675f};
    const float along[3] = {test == 3 ? -0.954f : -0.976f, test == 3 ? 0.0f : 0.217f, test == 3 ? 0.3f : 0.0f};
    const float palmFaces[3] = {test == 3 ? 0.0f : fixed ? 0.217f : -0.217f, test == 3 ? -1.0f : 0.976f, 0.0f};
    const float across[3] = {along[1] * palmFaces[2] - along[2] * palmFaces[1], along[2] * palmFaces[0] - along[0] * palmFaces[2],
                             along[0] * palmFaces[1] - along[1] * palmFaces[0]};
    std::memset(out, 0, 12 * sizeof(float));
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = along[i] * kBindAlong[j] + palmFaces[i] * kBindPalm[j] + across[i] * kBindAcross[j];
}

void RowLeads() {
    Table t;
    handpose::Pose(handpose::Fingers{}, 1.15f, t);
    // a: bone 19 (the index's middle bone) moved 6 cm off: its joint off where bone 9 carries it (and its own child, 15, carried along with it, fine).
    Table moved;
    std::memcpy(moved, t, sizeof(moved));
    moved[19][3] += 0.06f;
    moved[15][3] += 0.06f;
    const stretch::Finding a = stretch::CheckTable(nullptr, moved);
    char wa[256] = "";
    stretch::FindingWords(a, wa, sizeof(wa));
    // b: bone 15 (the index's last) drawn twice its length along the finger, from its joint.
    Table rod;
    std::memcpy(rod, t, sizeof(rod));
    {
        float pivot[3];
        handpose::Pivot(15, pivot);
        const float dir[3] = {0.4764f, -0.6044f, 0.6385f};  // (the index's own line, handpose.cpp's kDirection)
        float s[12];
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j)
                s[i * 4 + j] = (i == j ? 1.0f : 0.0f) + dir[i] * dir[j];  // (doubled along it)
            s[i * 4 + 3] = pivot[i] - (s[i * 4] * pivot[0] + s[i * 4 + 1] * pivot[1] + s[i * 4 + 2] * pivot[2]);
        }
        Compose(t[15], s, rod[15]);
    }
    const stretch::Finding b = stretch::CheckTable(nullptr, rod);
    char wb[256] = "";
    stretch::FindingWords(b, wb, sizeof(wb));
    // c: heldtest 4's scripted glove (the place), against heldtest 3's and 4's with its palm's x the right way.
    float g4[12], g3[12], g4fixed[12];
    HeldTestGlove(4, false, g4);
    HeldTestGlove(3, false, g3);
    HeldTestGlove(4, true, g4fixed);
    const stretch::Finding c4 = stretch::CheckPlace(g4), c3 = stretch::CheckPlace(g3), c4f = stretch::CheckPlace(g4fixed);
    char wc[256] = "";
    stretch::FindingWords(c4, wc, sizeof(wc));
    // ... and composed with a posed hand, as the palette has it: the composed bones' joints stay where their parents carry them (a shear moves the
    // whole hand alike), so it's the place's own check that finds it.
    const stretch::Finding palette4 = stretch::CheckTable(g4, t);
    Report("s5a", "a finger bone moved 6 cm off its joint: found, named by where most of it is (its bone and its parent)",
           a.bad && a.joint && (a.bone == 19 || a.bone == 15) && a.stepBone == 19 && a.stepParent == 9 && Near(a.off, 0.06f, 0.001f) && Near(a.step, 0.06f, 0.001f),
           "%s", wa);
    Report("s5b", "a finger bone drawn twice its length: a stretch, named", b.bad && !b.joint && b.bone == 15 && Near(b.spread.most, 2.0f, 0.03f), "%s", wb);
    Report("s5c", "heldtest 4's scripted glove found at its place; heldtest 3's and the corrected 4's clean", c4.bad && c4.bone == -1 && !c3.bad && !c4f.bad,
           "4: %s; 3: %s; 4 with its palm's x the right way: %s; the palette's composed bones on it found %d (its place's check finds it)", wc,
           c3.bad ? "found" : "clean", c4f.bad ? "found" : "clean", palette4.bad);
    // d: heldtest.h's LeverWrist, the glove's turn hands.cpp gives heldtest 3 and 4 since the wrist was made square (f47c3a9, after this check was written;
    // c's 4 is the glove from before it): clean at its place over the top and from under, a handle on the gun's right and on its left. So on the Mk11 in
    // the game heldtest 4's glove shows nothing at the fit stage any more: what is left to look for there is the blend's (lead b of the proof check, a
    // palm-up hand blended onto the over-the-top lever hold).
    int wristsFound = 0;
    float wristWorst = 0.0f;
    for (int left = 0; left < 2; ++left)
        for (int below = 0; below < 2; ++below) {
            float w[9], place[12] = {};
            heldtest::LeverWrist(left == 1, below == 1, w);
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    place[i * 4 + j] = w[i * 3 + j];
            wristsFound += stretch::CheckPlace(place).bad;
            wristWorst = std::fmax(wristWorst, stretch::Score(stretch::SpreadOf(place), stretch::kPlace));
        }
    Report("s5d", "heldtest.h's LeverWrist (heldtest 3's and 4's glove as hands.cpp has it now): clean at its place, over and under, either side's handle",
           wristsFound == 0, "4 wrists, %d found; the worst spread score %.3f", wristsFound, wristWorst);
}

// ---- s6 ----
void RowRight() {
    Table t;
    handpose::Pose(handpose::Fingers{}, 1.0f, t);
    RightTable r;
    handpose::LeftToRight(t, r);
    const stretch::Finding clean = stretch::CheckRight(nullptr, r);
    // The right's index finger: 24 in the palm, then 26, 38 and 31 out to the tip (handpose.h); 38 moved 6 cm off.
    r[38 - handpose::kRightFirst][3] -= 0.06f;
    r[31 - handpose::kRightFirst][3] -= 0.06f;
    const stretch::Finding f = stretch::CheckRight(nullptr, r);
    char words[256] = "";
    stretch::FindingWords(f, words, sizeof(words));
    // ... and with a place composed (the palette's): the same, its place a turn and a move.
    float place[12];
    Euler(10, 70, -30, place);
    place[3] = 0.2f, place[7] = 1.4f, place[11] = -0.3f;
    const stretch::Finding g = stretch::CheckRight(place, r);
    Report("s6", "the right glove: clean as flipped; a joint off found by its own numbers (23-44) and its twin's words",
           !clean.bad && f.bad && f.joint && (f.bone == 38 || f.bone == 31) && f.stepBone == 38 && f.stepParent == 26 && std::strstr(words, "index finger") != nullptr &&
               g.bad && g.stepBone == 38 && g.stepParent == 26,
           "flipped from a posed left: %s; moved: %s; with a place: bone %d, most of it at %d's joint with %d", clean.bad ? "found" : "clean", words, g.bone,
           g.stepBone, g.stepParent);
}

// ---- s7 ----
void RowArm() {
    // A hand at the left's and the right's side in front of the shoulder, as hands.cpp's ArmHand gives it (a rigid placement: the bind space into the view's).
    int found = 0, solves = 0;
    float worstClean = 0.0f;
    stretch::Finding moved, upper, scaled;
    for (int side = 0; side < 2; ++side)
        for (float yaw : {-40.0f, 0.0f, 35.0f})
            for (float pitch : {-30.0f, 0.0f, 25.0f})
                for (float width : {1.0f, 1.15f, 1.5f}) {
                    float hand[12];
                    Euler(pitch, yaw, side ? 10.0f : -10.0f, hand);
                    // Its wrist 35 cm in front of the eye, low, to its side; the shoulder estimated where PlaceForearms has it.
                    const float sx = side ? -1.0f : 1.0f;
                    const float wristBind[3] = {armik::kWrist[0] * sx, armik::kWrist[1], armik::kWrist[2]};
                    float at[3];
                    Transform(hand, wristBind, at);
                    const float want[3] = {-0.15f * sx, -0.25f, -0.35f};
                    for (int i = 0; i < 3; ++i)
                        hand[i * 4 + 3] += want[i] - at[i];
                    const float shoulder[3] = {0.164f * sx, -0.16f, 0.02f}, out[3] = {sx, 0, 0}, up[3] = {0, 1, 0}, back[3] = {0, 0, 1};
                    armik::State state;
                    armik::Result r;
                    armik::Solve(hand, shoulder, out, up, back, side == 1, armik::Params{}, state, r);
                    float forearm[5][12];
                    float cuff[12];
                    handpose::CuffWiden(side == 0 ? width : 1.0f, cuff);
                    for (int k = 0; k < 3; ++k)
                        if (side == 0)
                            Compose(r.frame[k], cuff, forearm[k]);
                        else
                            std::memcpy(forearm[k], r.frame[k], sizeof(forearm[k]));
                    std::memcpy(forearm[3], r.upper, sizeof(forearm[3]));
                    std::memset(forearm[4], 0, sizeof(forearm[4]));  // (the collar drawn in: not looked at)
                    const stretch::Finding f = stretch::CheckArm(forearm, hand, side == 1);
                    ++solves;
                    found += f.bad;
                    worstClean = std::fmax(worstClean, f.score);
                    if (side == 0 && yaw == 0.0f && pitch == 0.0f && width == 1.15f) {
                        float bad[5][12];
                        std::memcpy(bad, forearm, sizeof(bad));
                        bad[2][7] += 0.06f;  // twist bone B moved 6 cm
                        moved = stretch::CheckArm(bad, hand, false);
                        std::memcpy(bad, forearm, sizeof(bad));
                        bad[3][3] += 0.07f;  // the upper arm off its elbow
                        upper = stretch::CheckArm(bad, hand, false);
                        std::memcpy(bad, forearm, sizeof(bad));
                        {
                            // Twist bone A stretched 1.8 along the bind space's y about the wrist joint (so its wrist stays on the hand's).
                            const float W[3] = {armik::kWrist[0], armik::kWrist[1], armik::kWrist[2]};
                            const float s[12] = {1, 0, 0, 0, 0, 1.8f, 0, W[1] - 1.8f * W[1], 0, 0, 1, 0};
                            Compose(forearm[1], s, bad[1]);
                        }
                        scaled = stretch::CheckArm(bad, hand, false);
                    }
                }
    char wm[256] = "", wu[256] = "", ws[256] = "";
    stretch::FindingWords(moved, wm, sizeof(wm));
    stretch::FindingWords(upper, wu, sizeof(wu));
    stretch::FindingWords(scaled, ws, sizeof(ws));
    Report("s7", "the arm: every solve clean (the cuff widened as the glove's); a frame moved, the upper arm off its elbow, a frame scaled: each found at its frame",
           found == 0 && moved.bad && moved.joint && moved.frame == 2 && upper.bad && upper.joint && upper.frame == 3 && scaled.bad && !scaled.joint && scaled.frame == 1,
           "%d solves, %d found (the worst score %.2f); moved: %s; the upper arm: %s; scaled: %s", solves, found, worstClean, wm, wu, ws);
}

// ---- s8 ----
void RowLine() {
    stretch::Frame fr;
    stretch::Finding place;
    place.bad = true, place.score = 1.5f, place.spread = {0.76f, 1.19f, false, true}, place.limits = stretch::kPlace;
    stretch::Finding joint;
    joint.bad = joint.joint = true, joint.bone = 9, joint.parent = 8, joint.off = 0.061f, joint.step = 0.043f, joint.stepBone = 9, joint.stepParent = 8,
    joint.score = 1.22f;
    stretch::Finding later = joint;
    later.bone = 15;
    // The left: its place at a fit, then a blend's joint, then that blend stage's second (not kept). The right: a blend's first, then a fit checked
    // after it (the fingers posed after the place was blended carry the blend's along): made by the blend, as the frame went.
    stretch::Note(fr, 0, stretch::Stage::kFit, stretch::Kind::kPlace, "weapon.txt heldtest's scripted hand on the gun", place);
    stretch::Note(fr, 0, stretch::Stage::kBlend, stretch::Kind::kBones, "a gun's own fingers", joint);
    stretch::Note(fr, 0, stretch::Stage::kBlend, stretch::Kind::kBones, "the shotgun shell's fingers", later);  // (the stage's second: not kept)
    stretch::Note(fr, 1, stretch::Stage::kBlend, stretch::Kind::kBones, "the right glove's own pose and its holds", joint);
    stretch::Note(fr, 1, stretch::Stage::kFit, stretch::Kind::kBones, "a held gun's fitted hand (the left's table, for the right glove)", joint);
    stretch::Note(fr, 2, stretch::Stage::kFit, stretch::Kind::kBones, "no hand", joint);  // (not a hand: nothing)
    stretch::Finding none;
    stretch::Note(fr, 1, stretch::Stage::kPalette, stretch::Kind::kBones, "nothing found", none);
    const bool kept = fr.at[0][1][1].have && fr.at[0][1][1].f.bone == 9 && fr.at[0][0][0].have && fr.at[1][0][1].have && !fr.at[1][4][1].have && fr.any;
    const int firstLeft = stretch::FirstStage(fr, 0), firstRight = stretch::FirstStage(fr, 1);
    char line[2048];
    stretch::LineText(fr, "Mk11 Mod 0", 37, line, sizeof(line));
    const char* rightPart = std::strstr(line, "the right hand");
    const char* rightBlend = rightPart ? std::strstr(rightPart, "| blend, the right glove's own pose") : nullptr;
    const char* rightFit = rightPart ? std::strstr(rightPart, "| fit, a held gun's fitted hand") : nullptr;
    const bool words = std::strstr(line, "the left hand, Mk11 Mod 0 in hand: made by the fit stage") && std::strstr(line, "the right hand, Mk11 Mod 0 in hand: made by the blend stage") &&
                       rightBlend && rightFit && rightBlend < rightFit &&
                       std::strstr(line, "fit, weapon.txt heldtest's scripted hand on the gun: its place scaled 0.76 to 1.19, not a turn") &&
                       std::strstr(line, "blend, a gun's own fingers: bone 9 (the index finger's, 1 joint out)'s joint 6.1 cm off where the bones nearer the palm carry it "
                                         "(4.3 cm of it at its joint with bone 8 (the index finger's, in the palm))") &&
                       !std::strstr(line, "shotgun") && std::strstr(line, "37 frames with one since the last line") && std::strstr(line, "nothing drawn is changed");
    // Once a second at most: 72 frames a second, each with a finding, for 3 s; then 2 s without; then one more.
    stretch::Say say;
    int lines = 0, framesSaid = 0, quietLines = 0;
    unsigned long long now = 100000;
    for (int k = 0; k < 216; ++k, now += 14) {
        int frames = 0;
        if (stretch::StepSay(say, fr, now, frames))
            ++lines, framesSaid += frames;
    }
    stretch::Frame empty;
    for (int k = 0; k < 144; ++k, now += 14) {
        int frames = 0;
        quietLines += stretch::StepSay(say, empty, now, frames);
    }
    int frames = 0;
    const bool after = stretch::StepSay(say, fr, now, frames);
    int back = 0;
    const bool clockBack = stretch::StepSay(say, fr, now - 50000, back);
    Report("s8a", "each stage's first finding kept by hand and kind; the stage that made it the first found as the frame went", kept && firstLeft == 0 && firstRight == 1,
           "kept %d; the left's first stage %d (fit), the right's %d (blend, before the fit checked after it)", kept, firstLeft, firstRight);
    Report("s8b", "the line's words: each hand, the gun, the stage that made it, each stage's first finding, the frames counted", words != false, "%s", line);
    // (3 s of frames 14 ms apart: lines at 0, 1.008 and 2.016 s, 1 + 72 + 72 frames in them; the 71 after the last counted into the next line said.)
    Report("s8c", "once a second at most, the frames with one counted in; none without a finding; the clock going back says at once",
           lines == 3 && framesSaid == 145 && quietLines == 0 && after && frames == 72 && clockBack,
           "%d lines in 3 s of 72 frames a second (%d frames in them); %d lines in 2 s without; the next frame with one said %d (%d frame); the clock back %d", lines,
           framesSaid, quietLines, after, frames, clockBack);
}

// ---- s9 ----
void RowTime() {
    LARGE_INTEGER f, t0, t1;
    QueryPerformanceFrequency(&f);
    Table t;
    handpose::Pose(handpose::Fingers{}, 1.15f, t);
    RightTable r;
    handpose::LeftToRight(t, r);
    float place[12];
    Euler(10, 70, -30, place);
    volatile float sink = 0.0f;
    auto time = [&](auto&& body) {
        double best = 1e30;
        for (int run = 0; run < 3; ++run) {
            QueryPerformanceCounter(&t0);
            for (int k = 0; k < 20000; ++k)
                body(k);
            QueryPerformanceCounter(&t1);
            best = std::min(best, static_cast<double>(t1.QuadPart - t0.QuadPart) / f.QuadPart * 1e6 / 20000.0);
        }
        return best;
    };
    const double table = time([&](int k) { sink = sink + stretch::CheckTable(nullptr, t).score + static_cast<float>(k & 1); });
    const double palette = time([&](int k) { sink = sink + stretch::CheckTable(place, t).score + static_cast<float>(k & 1); });
    const double right = time([&](int k) { sink = sink + stretch::CheckRight(place, r).score + static_cast<float>(k & 1); });
    const double one = time([&](int k) { sink = sink + stretch::CheckPlace(place).score + static_cast<float>(k & 1); });
    // A frame's worth as hands.cpp has it in a busy frame: about 12 tables and 12 places.
    const double frame = 12.0 * (table + one);
    Report("s9", "the time: each check microseconds a call, a busy frame's under 0.1 ms", table < 10.0 && palette < 12.0 && right < 15.0 && one < 1.0 && frame < 100.0,
           "a table %.2f us, composed with its place %.2f, the right glove's %.2f, a place %.3f; a busy frame's (12 of each) %.1f us", table, palette, right, one,
           frame);
}

}  // namespace

int main() {
    RowSpread();
    RowQuick();
    RowClean();
    RowHalfTurn();
    RowLeads();
    RowRight();
    RowArm();
    RowLine();
    RowTime();
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
