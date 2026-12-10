#pragma once
// The M67 drawn in the hand, its pin and ring, and the copy that leaves the hand at the let-go (docs/research/grenade-hand.md): the pure part, as
// tools/grenadetest.cpp runs it (its q, i, a, o and k rows). No game calls and no logs. grenades.cpp steps it (the copy's clock, the write ahead, the
// hiding), skin.cpp draws with it (DrawGrenade, GrenadeFirstPerson), hands.cpp gives it the hands.
//   - The body in a hand (BodyInHand): the game's own first-person M67 draw moved by the mod's palette, its bone 0 (the body with its spoon) at the palm
//     by the hold (grenaderows.h kHoldRel: the M67 on the right palm, bone 32, as the game's own hand holds it). The left hand is the right's mirror: the
//     gloves' bind spaces are each other's mirror across x (S), and the M67 is mirrored across its own plane (Z), so the determinant stays +1 and no
//     face is drawn inside out (the knife's way, knifehand.h Place). The palm, and the index the ring goes on, as the glove draws them without its
//     widening and slimming (HandBone: handpose::RigidBone).
//   - The pin and ring (RingPose), the M67's bone 1: with the body while the pin is in; slid out along the pin's axis as the other hand pulls; on that
//     hand's index finger once out (a blend of kRingFrames frames); falling and lying as a loose body.
//   - The palettes (Palettes): the pin in, one draw [B, B, 0 ...]; the pin out, two: [B, 0 ...] (the body) and [0, R1, 0 ...] (the pin and ring), each
//     with its own near cut (only what is in a hand is drawn with none).
//   - The copy (Copy, StartCopy, CopyAt, Bounce, Converge): from where the body was drawn in the hand at the let-go, at the launch's speed, under the
//     game's gravity, turning at the hand's spin (at most kSpinMost); bounced off what its path's sweeps hit; slid onto the game's own path when the
//     game doesn't honour the start written (no jump in place or speed at the out).
//   - The path's sweeps (PathStretches): the stretches of its flight asked each frame tile it from the hand (and from each bounce), whatever the frame's
//     time.
//   - The write ahead (WriteAhead): the copy's place and speed a lead ahead of now written as the game's start and speed (grenade.h's shot frame), the
//     start never further out than the eye's own sweep proved clear.
//   - The hiding (HideNow; the game's grenade drawn near the copy taken as its own only where none was drawn before: PrintPlaces) and the first draw
//     of each frame, eye and pass (FirstWins).
// The DanInDev credit for the throw itself stays in grenade.h; nothing here is his.

#include <cmath>
#include <cstdint>
#include <cstring>

#include "grenade.h"
#include "handpose.h"

namespace grenadedraw {

constexpr int kBones = 60;               // a palette's bones (the gloves' per-draw block: skin.cpp's kPaletteBones)
constexpr float kSpinMost = 20.0f;       // rad/s: the copy's spin at most (the hand's sensed spin at the let-go, capped)
constexpr float kBounce = 0.3f;          // the game's CollisionSpeedMultiplier (GrenadeEntityData +0xC0), when it isn't read
constexpr float kRestBelow = 0.5f;       // m/s: its MinBounceSpeed (+0xCC): a bounce slower than this rests
constexpr int kRingFrames = 3;           // frames the ring takes from the pin's place onto the finger
constexpr float kRingFallsAfter = 1.0f;  // s after the out the ring falls from the finger whatever the trigger does
constexpr float kClearMore = 0.1f;       // m: a start is written only this far inside the eye's clear line
constexpr float kClearCone = 3.0f;       // degrees: the clear line counts within this of the start's own line
constexpr float kGuardProven = 10.0f;    // m: the guard of a start proven clear (an unproven one keeps grenades.txt's guard, 5 m)
constexpr float kSweepLost = 0.4f;       // s: a sweep unanswered this long is lost
constexpr float kSweepFrame = 1.0f / 72.0f;          // s: a frame of the headset's
constexpr float kSweepAhead = 3.0f * kSweepFrame;    // s: the path's sweeps reach this far past the copy's clock (answered a frame or two late)
constexpr float kSweepPiece = 3.0f * kSweepFrame;    // s: one path sweep's stretch at most (its chord about 2 mm off the arc under gravity)
constexpr int kSweepPieces = 3;                      // path sweeps asked in one frame at most
constexpr float kHandoverNear = 1.5f;    // m: the game's grenade first drawn within this of the copy is the copy's own, handed over
constexpr float kLeadDefault = 1.0f / 72.0f;  // s: the write's lead until the record calibrates it

// ---------------------------------------------------------------- 3x4 rows (rotation | translation), as skin.cpp's

inline bool Finite(const float* m, int n) {
    for (int i = 0; i < n; ++i)
        if (!std::isfinite(m[i]))
            return false;
    return true;
}
inline void Identity(float* m) {
    std::memset(m, 0, 12 * sizeof(float));
    m[0] = m[5] = m[10] = 1.0f;
}
// out = a b (out may be either).
inline void Compose(const float* a, const float* b, float* out) {
    float o[12];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            o[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        o[i * 4 + 3] += a[i * 4 + 3];
    }
    std::memcpy(out, o, sizeof(o));
}
inline float Det3(const float* m) {
    return m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
}
// Any affine one (by its cofactors): false for one that can't be (flat, numbers not finite).
inline bool Invert(const float* m, float* out) {
    const float a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g = m[8], h = m[9], k = m[10];
    const float A = e * k - f * h, B = f * g - d * k, C = d * h - e * g;
    const float det = a * A + b * B + c * C;
    if (!std::isfinite(det) || std::fabs(det) < 1e-12f)
        return false;
    const float s = 1.0f / det;
    const float r[9] = {A * s, (c * h - b * k) * s, (b * f - c * e) * s, B * s, (a * k - c * g) * s, (c * d - a * f) * s, C * s, (b * g - a * h) * s, (a * e - b * d) * s};
    float o[12];
    for (int i = 0; i < 3; ++i) {
        o[i * 4] = r[i * 3], o[i * 4 + 1] = r[i * 3 + 1], o[i * 4 + 2] = r[i * 3 + 2];
        o[i * 4 + 3] = -(r[i * 3] * m[3] + r[i * 3 + 1] * m[7] + r[i * 3 + 2] * m[11]);
    }
    if (!Finite(o, 12))
        return false;
    std::memcpy(out, o, sizeof(o));
    return true;
}
inline void Transform(const float* m, const float* p, float* out) {
    const float o[3] = {m[0] * p[0] + m[1] * p[1] + m[2] * p[2] + m[3], m[4] * p[0] + m[5] * p[1] + m[6] * p[2] + m[7],
                        m[8] * p[0] + m[9] * p[1] + m[10] * p[2] + m[11]};
    out[0] = o[0], out[1] = o[1], out[2] = o[2];
}
// Its turn alone on a vector.
inline void Turn(const float* m, const float* v, float* out) {
    const float o[3] = {m[0] * v[0] + m[1] * v[1] + m[2] * v[2], m[4] * v[0] + m[5] * v[1] + m[6] * v[2], m[8] * v[0] + m[9] * v[1] + m[10] * v[2]};
    out[0] = o[0], out[1] = o[1], out[2] = o[2];
}
inline float Dot3(const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline float Length3(const float* v) { return std::sqrt(Dot3(v, v)); }
// A turn and a place: its rows unit and square to each other, its determinant +1 (within tol).
inline bool IsRigid(const float* m, float tol = 2e-3f) {
    if (!Finite(m, 12))
        return false;
    for (int i = 0; i < 3; ++i)
        for (int j = i; j < 3; ++j) {
            const float d = m[i * 4] * m[j * 4] + m[i * 4 + 1] * m[j * 4 + 1] + m[i * 4 + 2] * m[j * 4 + 2];
            if (std::fabs(d - (i == j ? 1.0f : 0.0f)) > tol)
                return false;
        }
    return std::fabs(Det3(m) - 1.0f) <= 3.0f * tol;
}
// A turn made exact: its columns made unit and square (Gram-Schmidt from the first, the third on the side the bone's own is), its place kept. That takes
// off only a scale along the bone's own axes about its own origin (each column the turn's own column scaled) and a float's drift; the glove's widening
// and slimming are neither (handpose's: across the hand about its middle, a finger about its knuckle, 1.24 m from the bind space's origin), so a hand's
// bone comes through HandBone first, which takes them off (Rigid of the old left's 1.15 palm alone kept a turn of 4.4 degrees and a place that only fit
// the widening: the hold 83 mm off at the hand's middle; the index slimmed to 0.88, the ring 67 mm off its tip). False for a flat or broken one (out
// the identity at its place).
inline bool Rigid(const float* m, float* out) {
    float c0[3] = {m[0], m[4], m[8]}, c1[3] = {m[1], m[5], m[9]};
    const float place[3] = {m[3], m[7], m[11]};
    const float l0 = std::sqrt(c0[0] * c0[0] + c0[1] * c0[1] + c0[2] * c0[2]);
    bool ok = std::isfinite(l0) && l0 > 1e-6f;
    if (ok)
        for (float& v : c0)
            v /= l0;
    const float d = c1[0] * c0[0] + c1[1] * c0[1] + c1[2] * c0[2];
    for (int i = 0; i < 3; ++i)
        c1[i] -= d * c0[i];
    const float l1 = std::sqrt(c1[0] * c1[0] + c1[1] * c1[1] + c1[2] * c1[2]);
    ok = ok && std::isfinite(l1) && l1 > 1e-6f;
    if (ok)
        for (float& v : c1)
            v /= l1;
    float c2[3] = {c0[1] * c1[2] - c0[2] * c1[1], c0[2] * c1[0] - c0[0] * c1[2], c0[0] * c1[1] - c0[1] * c1[0]};
    if (c2[0] * m[2] + c2[1] * m[6] + c2[2] * m[10] < 0.0f)
        for (float& v : c2)
            v = -v;  // (its handedness kept: a mirrored one stays mirrored)
    float o[12];
    if (ok) {
        for (int i = 0; i < 3; ++i)
            o[i * 4] = c0[i], o[i * 4 + 1] = c1[i], o[i * 4 + 2] = c2[i], o[i * 4 + 3] = place[i];
    } else {
        Identity(o);
        o[3] = place[0], o[7] = place[1], o[11] = place[2];
    }
    std::memcpy(out, o, sizeof(o));
    return ok;
}
// Z: the mirror across the plane through c with normal n (made unit here): [I - 2 n n^T | 2 (c . n) n]. False: n has no length.
inline bool MirrorAcross(const float n[3], const float c[3], float out[12]) {
    const float l = Length3(n);
    if (!std::isfinite(l) || l < 1e-6f)
        return false;
    const float u[3] = {n[0] / l, n[1] / l, n[2] / l};
    const float k = 2.0f * Dot3(c, u);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = (i == j ? 1.0f : 0.0f) - 2.0f * u[i] * u[j];
        out[i * 4 + 3] = k * u[i];
    }
    return true;
}
// S m: the right glove's bind space into the left's (x the other way: handpose.h's Mirror), on the left of m: its row 0 negated.
inline void SideMirror(const float* in, float* out) {
    float o[12];
    std::memcpy(o, in, sizeof(o));
    for (int j = 0; j < 4; ++j)
        o[j] = -o[j];
    std::memcpy(out, o, sizeof(o));
}

// ---------------------------------------------------------------- turns: quaternions, the spin

// A rigid turn's quaternion (w, x, y, z) from its 3x3 (rows; m a 3x4).
inline void ToQuat(const float* m, float q[4]) {
    const float r00 = m[0], r01 = m[1], r02 = m[2], r10 = m[4], r11 = m[5], r12 = m[6], r20 = m[8], r21 = m[9], r22 = m[10];
    const float tr = r00 + r11 + r22;
    if (tr > 0.0f) {
        const float s = std::sqrt(tr + 1.0f) * 2.0f;
        q[0] = 0.25f * s, q[1] = (r21 - r12) / s, q[2] = (r02 - r20) / s, q[3] = (r10 - r01) / s;
    } else if (r00 > r11 && r00 > r22) {
        const float s = std::sqrt(1.0f + r00 - r11 - r22) * 2.0f;
        q[0] = (r21 - r12) / s, q[1] = 0.25f * s, q[2] = (r01 + r10) / s, q[3] = (r02 + r20) / s;
    } else if (r11 > r22) {
        const float s = std::sqrt(1.0f + r11 - r00 - r22) * 2.0f;
        q[0] = (r02 - r20) / s, q[1] = (r01 + r10) / s, q[2] = 0.25f * s, q[3] = (r12 + r21) / s;
    } else {
        const float s = std::sqrt(1.0f + r22 - r00 - r11) * 2.0f;
        q[0] = (r10 - r01) / s, q[1] = (r02 + r20) / s, q[2] = (r12 + r21) / s, q[3] = 0.25f * s;
    }
    const float n = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    if (n > 0.0f)
        for (int i = 0; i < 4; ++i)
            q[i] /= n;
}
// Its 3x3 into m (a 3x4: the place left as it is).
inline void FromQuat(const float q[4], float* m) {
    const float w = q[0], x = q[1], y = q[2], z = q[3];
    m[0] = 1 - 2 * (y * y + z * z), m[1] = 2 * (x * y - w * z), m[2] = 2 * (x * z + w * y);
    m[4] = 2 * (x * y + w * z), m[5] = 1 - 2 * (x * x + z * z), m[6] = 2 * (y * z - w * x);
    m[8] = 2 * (x * z - w * y), m[9] = 2 * (y * z + w * x), m[10] = 1 - 2 * (x * x + y * y);
}
// Two rigid poses blended: the turn by the shorter way (slerp), the place along the line. u 0: a, 1: b.
inline void Blend(const float* a, const float* b, float u, float* out) {
    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    float qa[4], qb[4];
    ToQuat(a, qa);
    ToQuat(b, qb);
    float d = qa[0] * qb[0] + qa[1] * qb[1] + qa[2] * qb[2] + qa[3] * qb[3];
    if (d < 0.0f) {
        for (float& c : qb)
            c = -c;
        d = -d;
    }
    float wa = 1.0f - u, wb = u;
    if (d < 0.9995f) {
        const float th = std::acos(d < 1.0f ? d : 1.0f), s = std::sin(th);
        wa = std::sin((1.0f - u) * th) / s;
        wb = std::sin(u * th) / s;
    }
    float q[4];
    for (int i = 0; i < 4; ++i)
        q[i] = wa * qa[i] + wb * qb[i];
    const float n = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    for (float& c : q)
        c /= n > 0.0f ? n : 1.0f;
    float o[12];
    FromQuat(q, o);
    o[3] = a[3] + (b[3] - a[3]) * u, o[7] = a[7] + (b[7] - a[7]) * u, o[11] = a[11] + (b[11] - a[11]) * u;
    std::memcpy(out, o, sizeof(o));
}
// exp([w]x t): the turn by |w| t about w (rows, a 3x3 into the 3x4 out, its place 0). Rodrigues.
inline void SpinTurn(const float w[3], float t, float* out) {
    Identity(out);
    const float speed = Length3(w);
    const float angle = speed * t;
    if (!std::isfinite(angle) || std::fabs(angle) < 1e-9f)
        return;
    const float k[3] = {w[0] / speed, w[1] / speed, w[2] / speed};
    const float c = std::cos(angle), s = std::sin(angle), v = 1.0f - c;
    out[0] = c + k[0] * k[0] * v, out[1] = k[0] * k[1] * v - k[2] * s, out[2] = k[0] * k[2] * v + k[1] * s;
    out[4] = k[1] * k[0] * v + k[2] * s, out[5] = c + k[1] * k[1] * v, out[6] = k[1] * k[2] * v - k[0] * s;
    out[8] = k[2] * k[0] * v - k[1] * s, out[9] = k[2] * k[1] * v + k[0] * s, out[10] = c + k[2] * k[2] * v;
}

// ---------------------------------------------------------------- the body in a hand

// A hand's bone as the glove draws it, without the glove's widening and slimming (what's held on it is never drawn wider with it): place, the glove's
// placement in the draw's space (leftPose, rightGlovePose), times the bone's move in the gloves' bind space (leftFingers, rightFingers) with handpose's
// own widening and slimming taken off (handpose::RigidBone: a palm narrowed back about the hand's middle, a finger unslimmed about its own knuckle where
// the widened palm put it). bone: the gloves' own number (the left's 0-22, the right's 23-44). With the left posed as the right one is (weapon.txt
// leftlikeright, on by default) and the right at its own width, every bone is rigid already and comes through as it is; with "leftlikeright 0" the old
// left's 1.15 palm and fingers at 0.88 are taken off exactly (grenadetest q2, i2).
inline void HandBone(const float* place, int bone, const float* move, float* out) {
    float rigid[12];
    handpose::RigidBone(bone, move, rigid);
    Compose(place, rigid, out);
}

// The M67's bone 0 (its mesh into the space the palm is in) in a hand. side 1, the right: palm its bone 32 as drawn (HandBone of rightGlovePose and
// rightFingers[9]), B = P32 H. side 0, the left: palm its bone 1 (HandBone of leftPose and leftFingers[1]), B = P1 S H Z. hold: grenaderows.h kHoldRel
// (the M67 on the right palm, the game's own hold, seated by the photos); mirror: the M67's own (grenaderows.h kMirror: Z1 across its fuze-and-spoon
// plane, Z2 across its equator). The palm comes without the glove's widening (HandBone), its turn made exact here (Rigid): the grenade is never drawn
// wider with the glove's palm.
inline void BodyInHand(int side, const float* palm, const float* hold, const float* mirror, float* out) {
    float p[12];
    Rigid(palm, p);
    if (side == 1) {
        Compose(p, hold, out);
        return;
    }
    float m[12];
    SideMirror(hold, m);       // S H
    Compose(m, mirror, m);     // S H Z
    Compose(p, m, out);        // P1 S H Z
}

// ---------------------------------------------------------------- the pin and ring (the M67's bone 1)

enum class Ring : uint8_t { kIn, kHooked, kOnFinger, kLoose, kGone };
inline const char* RingName(Ring r) {
    return r == Ring::kIn ? "in" : r == Ring::kHooked ? "hooked" : r == Ring::kOnFinger ? "on the finger" : r == Ring::kLoose ? "loose" : "gone";
}
struct RingIn {
    Ring mode = Ring::kIn;
    const float* body = nullptr;        // B: the M67's mesh into the draw's space (kIn, kHooked; kOnFinger's blend starts from the pin pulled out of it)
    float slide = 0.0f;                 // kHooked: min(apart / pinPull, 1), how far along its length the pin has come out
    float pinAxis[3] = {0.0f, 1.0f, 0.0f};  // the pin's axis in the M67's mesh space (unit, out of the fuze)
    float pinLength = 0.0f;             // m, its straight length
    const float* finger = nullptr;      // kOnFinger: the pin hand's index, its last segment as drawn, unslimmed (HandBone: the right's 31, the left's 15)
    int fingerSide = 1;                 // 1 the right (F K); 0 the left (F S K Zring)
    const float* onIndex = nullptr;     // K: the M67's mesh on the right index's last segment, its ring on the finger (grenaderows.h kRingOnIndex)
    const float* ringMirror = nullptr;  // Zring: the M67 mirrored across the ring's own plane (the left's)
    float blend = 1.0f;                 // kOnFinger: 0 at the out (the pin's last place on the body), 1 on the finger
    const float* loose = nullptr;       // kLoose: its mesh into the draw's space (loose's pose times the ring's frame back, through FrameInDraw)
};
// R1, the M67's bone 1 (its pin and ring) into the draw's space. False: none to draw (kGone, or what its mode needs not given).
inline bool RingPose(const RingIn& in, float* out) {
    switch (in.mode) {
    case Ring::kIn:
        if (!in.body)
            return false;
        std::memcpy(out, in.body, 12 * sizeof(float));
        return true;
    case Ring::kHooked:
    case Ring::kOnFinger: {
        // B T(s Lpin upin): the pin slid out along its own axis (all of it once out).
        const float s = in.mode == Ring::kOnFinger ? 1.0f : (in.slide < 0.0f ? 0.0f : in.slide > 1.0f ? 1.0f : in.slide);
        float pulled[12];
        if (in.body) {
            float t[12];
            Identity(t);
            for (int i = 0; i < 3; ++i)
                t[i * 4 + 3] = s * in.pinLength * in.pinAxis[i];
            Compose(in.body, t, pulled);
        }
        if (in.mode == Ring::kHooked) {
            if (!in.body)
                return false;
            std::memcpy(out, pulled, sizeof(pulled));
            return true;
        }
        if (!in.finger || !in.onIndex || (!in.body && in.blend < 1.0f))
            return false;  // (its blend from the pin's last place needs the body; on the finger alone it doesn't: after the throw)
        float k[12];
        if (in.fingerSide == 1) {
            std::memcpy(k, in.onIndex, sizeof(k));
        } else {
            if (!in.ringMirror)
                return false;
            SideMirror(in.onIndex, k);       // S K
            Compose(k, in.ringMirror, k);    // S K Zring
        }
        float finger[12], on[12];
        Rigid(in.finger, finger);  // (its turn made exact: the finger's slimming taken off before, HandBone)
        Compose(finger, k, on);
        // (The blend between two rigid poses of the same mirroring: a left hand's both carry its mirror, det +1 each.)
        if (in.blend >= 1.0f)
            std::memcpy(out, on, sizeof(on));
        else
            Blend(pulled, on, in.blend, out);
        return true;
    }
    case Ring::kLoose:
        if (!in.loose)
            return false;
        std::memcpy(out, in.loose, 12 * sizeof(float));
        return true;
    default:
        return false;
    }
}
// The ring's mode as drawn this frame. The pin hand's trigger hooks the ring and pulls the pin (grenade.h: the other hand's trigger, the owner's finger
// in the ring, by either hand, the gun kept in it), but the ring goes onto that hand's index only where the player's own glove is drawn there: the left
// tracked, or the right by its own pose (skin::kRightOwn). The right on the gun's pistol grip is the game's own hand there (skin::kRightOnGrip:
// hands.cpp's RightGlove leaves its fingers the game's, no index hooked into the ring), so with its pull the ring stays at the pin's place on the body,
// hooked or out (kIn: drawn with the body, where the pin sits), rather than sliding out with no finger in it and then gone with no hand to carry it (the
// hands check of int-1209, D4). Nothing of the pull changes: the pin comes out as before, the teeth too. fingerDrawn: the ring hand's own glove drawn.
inline Ring RingShown(Ring mode, bool fingerDrawn) {
    return (mode == Ring::kHooked || mode == Ring::kOnFinger) && !fingerDrawn ? Ring::kIn : mode;
}
// The ring's place on the finger kRingFrames frames from the out: 0 then, 1 from there on.
inline float RingBlend(int framesSinceOut) {
    return framesSinceOut <= 0 ? 0.0f : framesSinceOut >= kRingFrames ? 1.0f : static_cast<float>(framesSinceOut) / static_cast<float>(kRingFrames);
}
// The ring on the finger falls: the trigger let go (under grenade::kTrigOff), that hand gripping something, or kRingFallsAfter s after the out.
inline bool RingFalls(float trigger, bool gripping, float sinceOut) {
    return !(trigger >= grenade::kTrigOff) || gripping || !(sinceOut < kRingFallsAfter);
}

// ---------------------------------------------------------------- the palettes

// The bones of this frame's draws of the M67's own mesh (60, 12 floats each; the rest of the per-draw block stays the game's): the pin in, one draw
// [B, B, 0 ...]; the pin out, two: [B, 0 ...] (the body) and [0, R1, 0 ...] (the pin and ring), each with its own near cut. body null: no body; ring null:
// no ring (gone, or not drawn this frame). Returns how many (0-2); part[k]: 0 the body (with the pin in: both), 1 the ring.
inline int Palettes(bool pinIn, const float* body, const float* ring, float out[2][kBones * 12], int part[2]) {
    int n = 0;
    if (pinIn) {
        if (!body)
            return 0;
        std::memset(out[0], 0, sizeof(float) * kBones * 12);
        std::memcpy(out[0], body, 12 * sizeof(float));
        std::memcpy(out[0] + 12, ring ? ring : body, 12 * sizeof(float));
        part[0] = 0;
        return 1;
    }
    if (body) {
        std::memset(out[n], 0, sizeof(float) * kBones * 12);
        std::memcpy(out[n], body, 12 * sizeof(float));
        part[n++] = 0;
    }
    if (ring) {
        std::memset(out[n], 0, sizeof(float) * kBones * 12);
        std::memcpy(out[n] + 12, ring, 12 * sizeof(float));
        part[n++] = 1;
    }
    return n;
}

// ---------------------------------------------------------------- the copy

struct Copy {
    bool on = false;
    grenade::Flight flight;   // the body's middle and its speed in the world (the game's), from flight.since; its turn and spin
    float centre[3] = {};     // c: the body's middle in the M67's mesh space (grenaderows.h kCentre)
    float radius = 0.032f;    // m (grenaderows.h kRadius)
};
// Started from the body as drawn (bodyWorld: its mesh into the world, rigid), at the launch's speed (velocity: the world, m/s), spinning at spin (the
// world's axes, rad/s, capped at kSpinMost), under gravity (the world's y), its start's reach for the write (the launch's). False, and off, for a number
// not finite or a body that isn't rigid.
inline bool StartCopy(Copy& c, const float* bodyWorld, const float centre[3], float radius, const float velocity[3], const float spin[3], float gravity,
                      float reach) {
    c = Copy{};
    if (!bodyWorld || !IsRigid(bodyWorld, 5e-3f) || !Finite(centre, 3) || !Finite(velocity, 3) || !Finite(spin, 3) || !std::isfinite(gravity) ||
        !std::isfinite(radius) || radius <= 0.0f)
        return false;
    std::memcpy(c.centre, centre, sizeof(c.centre));
    c.radius = radius;
    grenade::Flight& f = c.flight;
    Transform(bodyWorld, centre, f.point);
    std::memcpy(f.velocity, velocity, sizeof(f.velocity));
    f.gravity = gravity;
    f.reach = std::isfinite(reach) && reach >= 0.0f ? reach : 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            f.rotation[i * 3 + j] = bodyWorld[i * 4 + j];
    const float s = Length3(spin);
    for (int i = 0; i < 3; ++i)
        f.spin[i] = s > kSpinMost ? spin[i] * (kSpinMost / s) : spin[i];
    f.since = 0.0f;
    c.on = true;
    return true;
}
// Where it is t s after the let-go: pose (its mesh into the world: [Rs(tau) R0 | p(tau) - Rs(tau) R0 c]), its middle p and speed v (any may be null).
inline void CopyAt(const Copy& c, float t, float* pose, float p[3], float v[3]) {
    float at[3], speed[3];
    grenade::FlightAt(c.flight, t, at, speed);
    if (p)
        std::memcpy(p, at, sizeof(at));
    if (v)
        std::memcpy(v, speed, sizeof(speed));
    if (!pose)
        return;
    const grenade::Flight& f = c.flight;
    float tau = t - f.since;
    if (!(tau > 0.0f) || f.resting)
        tau = 0.0f;
    float spin[12], r0[12] = {}, r[12];
    SpinTurn(f.spin, tau, spin);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            r0[i * 4 + j] = f.rotation[i * 3 + j];
    Compose(spin, r0, r);
    float rc[3];
    Turn(r, c.centre, rc);
    for (int i = 0; i < 3; ++i)
        r[i * 4 + 3] = at[i] - rc[i];
    std::memcpy(pose, r, sizeof(r));
}
// A path sweep's hit at h (normal n) found at t: it starts again there, its radius off the surface, bounced (v' = k (v - 2 (v.n) n)), its spin cut by k,
// resting where the bounce is slower than minSpeed. False (nothing changed) for numbers not finite or a hit it moves away from (v.n >= 0).
inline bool Bounce(Copy& c, float t, const float h[3], const float n[3], float k, float minSpeed) {
    if (!c.on || !Finite(h, 3) || !Finite(n, 3) || !std::isfinite(t) || !std::isfinite(k))
        return false;
    const float l = Length3(n);
    if (!(l > 1e-6f))
        return false;
    const float u[3] = {n[0] / l, n[1] / l, n[2] / l};
    float pose[12], v[3];
    CopyAt(c, t, pose, nullptr, v);
    const float into = Dot3(v, u);
    if (into >= 0.0f)
        return false;
    grenade::Flight& f = c.flight;
    for (int i = 0; i < 3; ++i) {
        f.point[i] = h[i] + u[i] * c.radius;
        f.velocity[i] = k * (v[i] - 2.0f * into * u[i]);
    }
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            f.rotation[i * 3 + j] = pose[i * 4 + j];
    for (float& s : f.spin)
        s *= k;
    f.since = t;
    ++f.bounces;
    if (Length3(f.velocity) < minSpeed) {
        f.resting = true;
        f.velocity[0] = f.velocity[1] = f.velocity[2] = 0.0f;
        f.spin[0] = f.spin[1] = f.spin[2] = 0.0f;
    }
    return true;
}
// Sliding onto the game's own path (its start not honoured, or not proven clear: "converge 1"): drawn at pc(t) + gap s(u), s(u) = 3u^2 - 2u^3, u from t0
// (the let-go) to tHat (the out expected): at tHat the game's place and speed exactly (gap: its start rule's place less the copy's at tHat; with the
// copy's own speed written, it stays the same from there on).
inline float Smooth(float u) {
    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    return u * u * (3.0f - 2.0f * u);
}
inline void Converge(const float pc[3], const float gap[3], float t, float t0, float tHat, float out[3]) {
    const float span = tHat - t0;
    const float u = span > 1e-4f ? (t - t0) / span : 1.0f;
    const float s = Smooth(u);
    for (int i = 0; i < 3; ++i)
        out[i] = pc[i] + gap[i] * s;
}
// ... its extra pull at most: 6 |gap| / (tHat - t0)^2 (s'' at u 0 and 1).
inline float ConvergeAccelMost(const float gap[3], float t0, float tHat) {
    const float span = tHat - t0;
    return span > 1e-4f ? 6.0f * Length3(gap) / (span * span) : 1e30f;
}

// ---------------------------------------------------------------- the path's sweeps

// The stretches of the copy's clock its path sweeps ask this frame: from where the last asked left off (sweptTo: 0 at the let-go, a bounce's time after
// it) to kSweepAhead past its clock now, so that they tile its whole flight whatever the frame's time (a 60 Hz frame, a hitch, its first frame from the
// hand, a bounce answered late): no stretch of it is never swept, so no wall face is crossed unasked. In as few pieces as keep each within kSweepPiece,
// at most `most` (the free asks, and kSweepPieces): longer pieces then, never a gap. Returns how many (0: nothing new to ask, or none free); at[0] is
// sweptTo, at[k + 1] the end of piece k, at[n] the new sweptTo.
inline int PathStretches(float sweptTo, float now, int most, float at[kSweepPieces + 1]) {
    const float end = now + kSweepAhead;
    if (!std::isfinite(sweptTo) || !std::isfinite(end) || most <= 0 || !(end > sweptTo))
        return 0;
    const float span = end - sweptTo;
    int n = static_cast<int>(std::ceil(span / kSweepPiece - 1e-3f));
    n = n < 1 ? 1 : n;
    n = n > kSweepPieces ? kSweepPieces : n;
    n = n > most ? most : n;
    for (int k = 0; k < n; ++k)
        at[k] = sweptTo + span * static_cast<float>(k) / static_cast<float>(n);
    at[n] = end;
    return n;
}

// ---------------------------------------------------------------- the write ahead

// The newest answered sweep from the game's eye (ground::Sweep, flags 0x95: soldiers stop it too): along dir (unit), clear out to metres, or hit at
// metres. have: an answer within kSweepLost; none: the sweeps unavailable or lost.
struct EyeLine {
    bool have = false;
    bool hit = false;
    float metres = 0.0f;
    float dir[3] = {};
};
struct Ahead {
    bool ok = false;
    const char* why = "";
    float start[3] = {}, speed[3] = {};            // the shot frame: InitialPosition, InitialSpeed
    float startWorld[3] = {}, speedWorld[3] = {};  // the same in the world
    float metres = 0.0f;                           // the copy's place a lead ahead, from the eye
    float reach = 0.0f;                            // the start's farthest from the eye this frame
    float guard = 0.0f;
    bool proven = false, pulledIn = false;
};
// What's written now: the copy's state lead s ahead of t (its bounces as they are); its start along the line from the eye, no further than the eye's
// sweep proved clear less kClearMore (proven: clear past it by kClearMore, within kClearCone of its line: all of it); unproven (walls 0, or no answer):
// within the launch's reach, as before (Rewrite's); a line answered along another way (past kClearCone) proves nothing here: the launch's reach, and
// never past a hit it found. Its guard: kGuardProven proven, grenades.txt's (5 m) else. Not ok: past the guard, numbers not finite.
inline Ahead WriteAhead(const grenade::Settings& s, const Copy& c, float t, float lead, const float eye[3], float yaw, float pitch, const EyeLine& line,
                        bool walls) {
    Ahead out;
    grenade::Basis b;
    if (!c.on || !std::isfinite(t) || !std::isfinite(lead) || !grenade::detail::Finite3(eye) || !grenade::ShotBasis(yaw, pitch, b)) {
        out.why = "a number not finite, no copy, or the aim not known";
        return out;
    }
    float p[3], v[3];
    grenade::FlightAt(c.flight, t + lead, p, v);
    float d[3] = {p[0] - eye[0], p[1] - eye[1], p[2] - eye[2]};
    const float m = Length3(d);
    out.metres = m;
    float reach = c.flight.reach;
    if (walls && line.have && std::isfinite(line.metres)) {
        const float ld = Length3(line.dir);
        const float cosine = ld > 1e-6f && m > 1e-6f ? Dot3(line.dir, d) / (ld * m) : -1.0f;
        const bool along = cosine >= std::cos(kClearCone * 3.14159265f / 180.0f);
        const float clear = line.metres - kClearMore > 0.0f ? line.metres - kClearMore : 0.0f;
        if (along && !line.hit && line.metres >= m + kClearMore) {
            reach = m;
            out.proven = true;
        } else if (along) {
            reach = clear;  // (proven clear this far along it: a hit's distance, or a clear line that ends before the copy's place, less kClearMore)
        } else if (line.hit && clear < reach) {
            reach = clear;  // (a line along another way proves nothing here: the launch's reach, never past a hit seen near it)
        }
    }
    out.reach = reach;
    out.guard = out.proven ? (s.guard > kGuardProven ? s.guard : kGuardProven) : s.guard;
    if (!(m <= out.guard)) {
        out.why = "past the guard";
        return out;
    }
    if (m > reach && m > 0.0f) {
        for (float& k : d)
            k *= reach / m;
        out.pulledIn = true;
    }
    grenade::ToShot(b, d, out.start);
    grenade::ToShot(b, v, out.speed);
    for (int i = 0; i < 3; ++i)
        out.startWorld[i] = eye[i] + d[i], out.speedWorld[i] = v[i];
    out.ok = grenade::detail::Finite3(out.start) && grenade::detail::Finite3(out.speed);
    if (!out.ok)
        out.why = "a number not finite";
    return out;
}

// ---------------------------------------------------------------- the hiding

enum class Hide : uint8_t { kShown, kNoCopy, kHandedOver, kOutByCount, kLate, kStale, kBlocked };
inline const char* HideName(Hide h) {
    switch (h) {
    case Hide::kShown: return "shown";
    case Hide::kNoCopy: return "no copy";
    case Hide::kHandedOver: return "handed over (the game's grenade drawn near it)";
    case Hide::kOutByCount: return "the game's grenade out by its count (a frame on)";
    case Hide::kLate: return "no grenade out by the late cut-off";
    case Hide::kStale: return "a death, a load or the hands stale";
    case Hide::kBlocked: return "its line from the eye blocked this frame";
    }
    return "";
}
struct HideIn {
    bool copy = false;            // the copy flying (or lying) at all
    uint32_t frame = 0;           // this frame
    bool gameDrawn = false;       // the game's own grenade seen drawn in the world near it (NoteGameGrenadeDrawn) ...
    uint32_t gameDrawnFrame = 0;  // ... first in this frame
    bool worldFirst = false;      // the world's draws come before the first person's within a frame: hidden from that same frame
    bool countDropped = false;    // the game's count went down (the out) ...
    uint32_t countFrame = 0;      // ... in this frame
    bool keySent = false;         // the game's key pressed for it
    float sinceKey = 0.0f;        // s
    float late = 0.45f;           // s: the late cut-off
    bool stale = false;           // a death, a level's end or load, the hands stale
    bool blocked = false;         // this frame's line from the eye to it answered blocked
};
// Whether the copy is drawn this frame, and why not. Hidden for good: handed over, out by the count (a frame on: never a frame with neither), late (no out
// by then: nothing misleading lies anywhere), stale; for this frame only: blocked (never seen through a wall).
inline Hide HideNow(const HideIn& in) {
    if (!in.copy)
        return Hide::kNoCopy;
    if (in.stale)
        return Hide::kStale;
    if (in.gameDrawn && in.frame - in.gameDrawnFrame >= (in.worldFirst ? 0u : 1u) && in.frame >= in.gameDrawnFrame)
        return Hide::kHandedOver;
    if (in.countDropped && in.frame >= in.countFrame + 1u)
        return Hide::kOutByCount;
    if (in.keySent && !in.gameDrawn && !in.countDropped && in.sinceKey >= in.late)
        return Hide::kLate;
    if (in.blocked)
        return Hide::kBlocked;
    return Hide::kShown;
}
// For good (the copy ends): every reason but kBlocked and kShown.
inline bool HideEnds(Hide h) { return h != Hide::kShown && h != Hide::kBlocked; }

// The game's grenade drawn in the world is the copy's own when it's first seen within kHandoverNear of the copy's place then.
inline bool NearCopy(const float game[3], const float copy[3]) {
    const float d[3] = {game[0] - copy[0], game[1] - copy[1], game[2] - copy[2]};
    return Finite(game, 3) && Finite(copy, 3) && Length3(d) <= kHandoverNear;
}
// ... and only a grenade new to the world: the game's grenades already in it aren't this throw's (an earlier throw's lying where this one leaves the
// hand or passes: one dropped at the seated player's feet, one at the foot of a near wall the next is thrown at). Every draw with the fingerprint is
// noted, near the copy or not (PrintPlaces); one counts for the handover only where none was drawn (within kLyingNear) before, each place followed as it
// moves on slowly (a grenade rolling to rest), and none in the copy's first kLearnFrames frames (nothing of this throw's is out by then: the game's
// grenade is out 0.30 s after the key at the soonest, grenade.h kOutZero). This throw's own grenade is first drawn where none was, and moves on fast.
constexpr float kLyingNear = 0.05f;       // m: a draw this near a place one was drawn at is that one (3.6 m/s at 72 Hz; a thrown grenade flies 14 m/s)
constexpr uint32_t kLearnFrames = 3;      // frames of the copy's whose draws are only noted
struct PrintPlaces {
    static constexpr int kKept = 32;      // places followed at most (the least lately drawn given up for a new one)
    uint32_t start = 0;                   // the frame count at the copy's start (its draws' frames from it)
    int count = 0;
    float at[kKept][3] = {};
    uint32_t seen[kKept] = {};            // the frame each was last drawn in
    void Reset(uint32_t startFrame) {
        start = startFrame;
        count = 0;
    }
    // A draw with the fingerprint at p (the game's world) in frame f: noted; true when it counts as this throw's grenade: past the first frames, and
    // none drawn within kLyingNear of it before (the same one again in this frame, the other eye or another pass: not counted again).
    bool Note(uint32_t f, const float p[3]) {
        if (!Finite(p, 3))
            return false;
        int oldest = 0;
        for (int k = 0; k < count; ++k) {
            const float d[3] = {p[0] - at[k][0], p[1] - at[k][1], p[2] - at[k][2]};
            if (Length3(d) <= kLyingNear) {
                std::memcpy(at[k], p, sizeof(at[k]));  // (one drawn there before: lying, rolling on slowly, or this frame's again; followed)
                seen[k] = f;
                return false;
            }
            oldest = seen[k] < seen[oldest] ? k : oldest;
        }
        const int k = count < kKept ? count++ : oldest;
        std::memcpy(at[k], p, sizeof(at[k]));
        seen[k] = f;
        return f >= start && f - start >= kLearnFrames;
    }
};

// ---------------------------------------------------------------- once a frame, an eye and a pass

// Ours drawn exactly once in each frame, eye and pass: by the host after the arms' draws, or by the game's own M67 draw redrawn at our bones when it
// comes first there. Claim: true the first time (and noted), false again in the same frame, eye and pass.
struct FirstWins {
    struct Key {
        uint32_t frame = 0;
        int eye = -2;
        uint32_t pass = 0;
        uintptr_t view = 0;
    };
    static constexpr int kKept = 24;
    Key seen[kKept] = {};
    int next = 0;
    bool Claim(uint32_t frame, int eye, uint32_t pass, uintptr_t view = 0) {
        const uint32_t p = pass ? pass : 1u;  // (0 kept as 1, as Claimed reads it)
        for (const Key& k : seen)
            if (k.pass && k.frame == frame && k.eye == eye && k.pass == p && k.view == view)
                return false;
        seen[next] = Key{frame, eye, p, view};
        next = (next + 1) % kKept;
        return true;
    }
    bool Claimed(uint32_t frame, int eye, uint32_t pass, uintptr_t view = 0) const {
        for (const Key& k : seen)
            if (k.pass && k.frame == frame && k.eye == eye && k.pass == (pass ? pass : 1u) && k.view == view)
                return true;
        return false;
    }
};

// ---------------------------------------------------------------- the state drawn this frame

// grenades.cpp latches it once a frame (at Present, after the hands): both eyes, both passes and the fingers draw the same. Poses in the world are the
// M67's mesh into the arms' space with origin (whole metres), as loose's are.
struct Latched {
    uint32_t frame = 0;
    bool any = false;            // anything of the M67's to draw this frame
    int hand = -1;               // the hand holding it (-1 none)
    bool leftInverted = false;   // the left hand's hold mirrored across the M67's equator (Z2, "lefthold inverted"), else across its own plane (Z1)
    bool pinIn = true;           // its pin in (one draw), else the body and the ring apart
    Ring ring = Ring::kIn;
    int ringHand = -1;           // kHooked, kOnFinger: the pin hand
    float ringSlide = 0.0f;      // kHooked
    float ringBlend = 1.0f;      // kOnFinger
    bool ringLoose = false;      // kLoose: ringWorld (its mesh into the arms' space with origin ringOrigin)
    float ringWorld[12] = {};
    int ringOrigin[3] = {};
    bool copy = false;           // the copy drawn this frame: copyWorld with copyOrigin
    float copyWorld[12] = {};
    int copyOrigin[3] = {};
    Hide copyHide = Hide::kNoCopy;
};

}  // namespace grenadedraw
