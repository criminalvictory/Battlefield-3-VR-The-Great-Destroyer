// A gun's magazine and lever worked by the left hand (src/handmag.cpp) on scripted frames at 72 Hz, with the AN-94's numbers and the hold fitted to it: what goes home by itself and from where, what takes the
// seated magazine and what is left for the front grip, what it takes to knock an old one out, and the lever. Then free hands: what the hand has when the gun leaves the hands (Frame::dropHeld, m1-m4), and the
// squeeze the regrip leaves alone (Claims, m6, on the KH2002 and against Update itself). Prints PASS or FAIL per check; the exit code is the failures.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

#include "../src/handmag.h"
#include "../src/handpose.h"

#include "../src/pouch.h"

// Every gun's fitted hands (src/magposes.h), and the Saiga 12K's, the AS Val's, the F2000's, the SG 553's, the G36C's and the P90's rows as skin.cpp has
// them (no copy: src/saiga12krows.h, src/asvalrows.h, src/f2000rows.h, src/sg553rows.h, src/g36crows.h and src/p90rows.h themselves; the street guns'
// fitted hands come with their headers).
#include "../src/magposes.h"
#include "../src/saiga12krows.h"
#include "../src/asvalrows.h"
#include "../src/f2000rows.h"
#include "../src/sg553rows.h"
#include "../src/g36crows.h"
#include "../src/p90rows.h"
// And the rows skin.cpp ships with no base table, for g12 (the base grip, with "magbase 1" on, never reaches them): the SCAR-H's, the MP7's and
// the belt boxes' (the street guns' above).
#include "../src/scarhrows.h"
#include "../src/mp7rows.h"
#include "../src/m249rows.h"
#include "../src/pkprows.h"

namespace {

constexpr float kDt = 1.0f / 72.0f;
constexpr float kPi = 3.14159265f;
constexpr float kHandInGlove[3] = {0.5363f, 1.0976f, 0.2092f};
const handmag::Gun kGun{{0.0f, 0.033f, 0.386f}, {0.0f, -0.075f, 0.410f}, {0.0f, -0.012f, 0.340f}, {0.0f, 0.005f, 0.424f}, -0.05f, {-0.034f, 0.068f, 0.495f}, 0.113f, 25.0f * kPi / 180.0f, {0.0f, -0.008f, 0.010f}, magposes::kAn94Hold, magposes::kAn94Fingers, false, false, {{0.023f, 0.348f}, {-0.065f, 0.365f}, {-0.152f, 0.404f}}, magposes::kAn94LeverHold, magposes::kAn94LeverFingers};
const handmag::Gun kM4{{0.0f, 0.016f, 0.451f}, {0.0f, -0.133f, 0.461f}, {0.0f, -0.029f, 0.407f}, {0.0f, -0.012f, 0.487f}, -0.077f, {0.0f, 0.05f, 0.292f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kM4a1Hold, magposes::kM4a1Fingers, true, false, {}, magposes::kM4a1LeverHold, magposes::kM4a1LeverFingers, true, {0.03f, -0.015f, 0.406f}};
const handmag::BeltGun kBelt{{0.068f, 0.568f}, 103.0f * kPi / 180.0f, {0.048f, 0.087f, 0.335f}, magposes::kM240LidHold, magposes::kM240LidFingers, magposes::kM240BeltHanging, magposes::kM240BeltLaid, {0.4884f, 1.0245f, 0.2538f}, magposes::kBeltPinchFingers, {0.012f, 0.0535f, 0.519f}, {0.085f, -0.035f, 0.52f},
    {{-0.001f, -0.0445f, 0.025f, -0.0445f}, {0.0f, -0.0625f, 0.027f, -0.0625f}, {0.0f, -0.0765f, 0.024f, -0.0765f}, {0.005f, -0.079f, 0.005f, -0.105f}, {-0.003f, -0.088f, -0.003f, -0.143f}}, 0.308f};
const handmag::Gun kM240{{0.0f, -0.022f, 0.508f}, {0.095f, -0.09f, 0.50f}, {0.0f, -0.067f, 0.438f}, {0.0f, -0.05f, 0.57f}, -0.05f, {-0.062f, -0.002f, 0.442f}, 0.129f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kM240Hold, magposes::kM240Fingers, false, true, {}, nullptr, nullptr, false, {}, 0.0f, {}, 0.0f, &kBelt};
constexpr float kFrontGrip[3] = {0.002f, -0.018f, 0.561f};
// The gun's frame in the view's space: anywhere, turned a little; a test doesn't care which.
const float kGunPose[12] = {0.9848f, 0.0f, 0.1736f, 0.05f, 0.0f, 1.0f, 0.0f, -0.2f, -0.1736f, 0.0f, 0.9848f, -0.6f};

int g_failures = 0;
void Check(bool ok, const char* what) {
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok)
        ++g_failures;
}

void Compose(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        out[i * 4 + 3] += a[i * 4 + 3];
    }
}

void Identity(float* m) {
    const float id[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    std::memcpy(m, id, sizeof(id));
}

// The glove as it would hold a magazine with its top moved by this on the gun from seated, turned by this about x.
void GloveWithMagazine(const float* off, float tilt, float* glove) {
    const float c = std::cos(tilt), s = std::sin(tilt);
    float mag[12] = {1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0};
    // Its top where it's wanted.
    const float* top = kGun.top;
    const float turned[3] = {top[0], c * top[1] + s * top[2], -s * top[1] + c * top[2]};
    for (int i = 0; i < 3; ++i)
        mag[i * 4 + 3] = top[i] + off[i] - turned[i];
    float inView[12];
    Compose(kGunPose, mag, inView);
    handmag::GloveFor(kGun, inView, glove);
}

// The glove with its hand's middle at this place on the gun, its palm up as on a handguard (the game's own: palm (-0.17 0.88 -0.44), fingers (-0.45 0.33 0.83)), or sideways as on a magazine.
void GloveAt(const float* place, bool palmUp, float* glove) {
    // The gloves' bind space into the gun's: rows from the game's hold on the handguard, and from the fitted hold on the magazine.
    float inGun[12];
    if (palmUp) {
        constexpr float along[3] = {0.437f, -0.544f, 0.716f}, across[3] = {0.633f, -0.380f, -0.675f}, palm[3] = {-0.639f, -0.748f, -0.179f};
        constexpr float wantAlong[3] = {-0.45f, 0.33f, 0.83f}, wantPalm[3] = {-0.17f, 0.88f, -0.44f}, wantAcross[3] = {-0.88f, -0.34f, -0.34f};
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                inGun[i * 4 + j] = wantAlong[i] * along[j] + wantPalm[i] * palm[j] + wantAcross[i] * across[j];
    } else {
        Identity(inGun);
        float hold[12];
        handmag::HoldFor(kGun, hold);
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                inGun[i * 4 + j] = hold[j * 4 + i];
    }
    float at[3];
    for (int i = 0; i < 3; ++i)
        at[i] = inGun[i * 4] * kHandInGlove[0] + inGun[i * 4 + 1] * kHandInGlove[1] + inGun[i * 4 + 2] * kHandInGlove[2];
    for (int i = 0; i < 3; ++i)
        inGun[i * 4 + 3] = place[i] - at[i];
    Compose(kGunPose, inGun, glove);
}

handmag::Frame Base() {
    handmag::Frame f;
    f.dt = kDt;
    f.gun = &kGun;
    f.gunTracked = true;
    std::memcpy(f.gunPose, kGunPose, sizeof(f.gunPose));
    std::memcpy(f.frontGrip, kFrontGrip, sizeof(f.frontGrip));
    f.left = true;
    f.spare = true;
    return f;
}

// Everything let go of, and the gun gone a frame: nothing carries over from the last check.
void Reset() {
    handmag::Clear();
    handmag::Frame f = Base();
    f.gun = nullptr;
    handmag::Update(f);
    f = Base();
    handmag::Update(f);
}

// A fresh magazine taken with the hand here.
handmag::Result Take(float* glove, bool wellEmpty) {
    handmag::Frame f = Base();
    f.wellEmpty = wellEmpty;
    std::memcpy(f.glove, glove, sizeof(f.glove));
    f.squeeze = 0.0f;
    handmag::Update(f);
    f.squeeze = 1.0f;
    f.shoulder = true;
    return handmag::Update(f);
}

// ---- For free hands' checks ----

// The KH2002 (skin.cpp's kKh2002Mag): a bullpup with a button, its magazine behind the pistol grip. Where the game's left palm holds it at the front, and its
// right palm on the pistol grip mirrored: the left's pistol grip, 9.6 cm from the magazine's middle.
const handmag::Gun kKh2002{{0.0f, -0.010f, 0.159f}, {0.0f, -0.060f, 0.150f}, {0.0f, -0.055f, 0.123f}, {0.0f, -0.038f, 0.187f}, -0.05f, {0.0f, 0.058f, 0.392f}, 0.085f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kKh2002Hold, magposes::kKh2002Fingers, true, false, {}, magposes::kKh2002LeverHold, magposes::kKh2002LeverFingers};
constexpr float kKhFrontGrip[3] = {0.016f, -0.059f, 0.447f};
constexpr float kKhLeftPistolGrip[3] = {0.025f, -0.099f, 0.234f};
// The other guns' front grips (the game's left palms, skin.cpp kHeldKinds).
constexpr float kM4FrontGrip[3] = {0.012f, -0.041f, 0.612f};
constexpr float kM240FrontGrip[3] = {0.018f, -0.065f, 0.678f};
// hands.cpp's grip point on the left glove (g_leftAnchor): the palm it passes Claims.
constexpr float kLeftAnchor[3] = {0.502f, 1.146f, 0.144f};

void Palm(const float* glove, float* palm) {
    for (int i = 0; i < 3; ++i)
        palm[i] = glove[i * 4] * kLeftAnchor[0] + glove[i * 4 + 1] * kLeftAnchor[1] + glove[i * 4 + 2] * kLeftAnchor[2] + glove[i * 4 + 3];
}

// The gloves' bind space into the gun's frame as this gun's fitted hold has the hand on its seated magazine (the palm on its side).
void HoldTurn(const handmag::Gun& gun, float* turn) {
    float hold[12];
    handmag::HoldFor(gun, hold);
    Identity(turn);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            turn[i * 4 + j] = hold[j * 4 + i];
}

// The glove turned by "turn" (the gloves' bind space into the gun's frame), its hand's middle at this place on the gun.
void GloveTurned(const float* turn, const float* place, float* glove) {
    float inGun[12];
    std::memcpy(inGun, turn, sizeof(inGun));
    for (int i = 0; i < 3; ++i)
        inGun[i * 4 + 3] = place[i] - (turn[i * 4] * kHandInGlove[0] + turn[i * 4 + 1] * kHandInGlove[1] + turn[i * 4 + 2] * kHandInGlove[2]);
    Compose(kGunPose, inGun, glove);
}

// A frame of this gun with its own front grip.
handmag::Frame BaseOf(const handmag::Gun& gun, const float* frontGrip) {
    handmag::Frame f = Base();
    f.gun = &gun;
    std::memcpy(f.frontGrip, frontGrip, sizeof(f.frontGrip));
    return f;
}

// The M240's lid's back end with the lid turned up by this much, on the frame.
void LidAt(float angle, float* out) {
    const float c = std::cos(angle), s = std::sin(angle), y = kBelt.lidGrab[1] - kBelt.lidHinge[0], z = kBelt.lidGrab[2] - kBelt.lidHinge[1];
    out[0] = kBelt.lidGrab[0];
    out[1] = kBelt.lidHinge[0] + c * y - s * z;
    out[2] = kBelt.lidHinge[1] + s * y + c * z;
}

// The glove with the M240's belt pinch (its thumb and pointer) at this place on the frame, as its fitted hold on the box is turned.
void GloveWithPinch(float x, float y, float z, float* out) {
    float hold[12], inGun[12], p[3];
    handmag::HoldFor(kM240, hold);
    for (int a = 0; a < 3; ++a)
        for (int c = 0; c < 3; ++c)
            inGun[a * 4 + c] = hold[c * 4 + a];
    for (int a = 0; a < 3; ++a)
        inGun[a * 4 + 3] = -(inGun[a * 4] * hold[3] + inGun[a * 4 + 1] * hold[7] + inGun[a * 4 + 2] * hold[11]);
    for (int a = 0; a < 3; ++a)
        p[a] = inGun[a * 4] * kBelt.pinch[0] + inGun[a * 4 + 1] * kBelt.pinch[1] + inGun[a * 4 + 2] * kBelt.pinch[2] + inGun[a * 4 + 3];
    inGun[3] += x - p[0], inGun[7] += y - p[1], inGun[11] += z - p[2];
    Compose(kGunPose, inGun, out);
}

// The M240 with its lid up: taken at its back end and lifted till it goes on by itself, then let go of. The frame left with the M240's front grip.
bool M240LidUp(handmag::Frame& f) {
    Reset();
    handmag::BeltReset();
    f = BaseOf(kM240, kM240FrontGrip);
    handmag::Update(f);  // the change of gun
    float at[3];
    LidAt(0.0f, at);
    GloveAt(at, false, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool taken = handmag::Update(f).lidTaken;
    bool up = false;
    for (int i = 1; i < 60 && !up; ++i) {
        LidAt(std::min(0.02f * i, 0.8f), at);
        GloveAt(at, false, f.glove);
        up = handmag::Update(f).lidUp;
    }
    f.squeeze = 0.0f;
    handmag::Update(f);
    return taken && up;
}

// ... then its box off by the hand and a new one in (as the magnet puts one in): its belt hanging out of the box, to be laid by hand.
bool M240BeltHanging(handmag::Frame& f) {
    if (!M240LidUp(f))
        return false;
    const float onBox[3] = {0.13f, -0.09f, 0.50f};
    GloveAt(onBox, false, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    const bool grabbed = handmag::Update(f).grabbed;
    bool out = false;
    for (int i = 1; i < 40 && !out; ++i) {
        const float down[3] = {onBox[0], onBox[1] - 0.004f * i, onBox[2]};
        GloveAt(down, false, f.glove);
        out = handmag::Update(f).pulledOut;
    }
    f.wellEmpty = true;  // (the game told: the box is out)
    f.squeeze = 0.0f;
    handmag::Update(f);  // let go of: it falls
    f.wellEmpty = false;  // a new one in
    const handmag::Result r = handmag::Update(f);
    return grabbed && out && r.beltDrawn && !r.beltReady;
}

// A small fixed sequence of numbers 0-1 (the same each run).
struct Rng {
    uint32_t s;
    float Next() {
        s = s * 1664525u + 1013904223u;
        return static_cast<float>(s >> 8) * (1.0f / 16777216.0f);
    }
};

// A turn every way alike (a unit quaternion from the unit ball), as a 3x4 with no translation.
void RandomTurn(Rng& g, float* m) {
    float q[4], n = 0.0f;
    do {
        for (float& v : q)
            v = g.Next() * 2.0f - 1.0f;
        n = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
    } while (n > 1.0f || n < 1e-4f);
    n = std::sqrt(n);
    const float x = q[0] / n, y = q[1] / n, z = q[2] / n, w = q[3] / n;
    const float r[12] = {1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w), 0.0f, 2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w), 0.0f,
                         2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y), 0.0f};
    std::memcpy(m, r, sizeof(r));
}

// Semper Fidelis's two (skin.cpp's kAks74uMag and kUmp45Mag, copied): the AKS-74u, an AK: no button, its magazine rocked off by hand, a fresh one can knock it out, its bolt's handle on
// its right; the UMP-45: no button, its magazine straight down a deep well, its cocking handle on its left with a notch to hold the bolt open. Their front grips: the game's left palms.
const handmag::Gun kAks74u{{0.0f, 0.011f, 0.410f}, {0.0f, -0.092f, 0.430f}, {0.0f, -0.034f, 0.365f}, {0.0f, -0.017f, 0.447f}, -0.05f, {-0.037f, 0.036f, 0.4715f}, 0.094f, 25.0f * kPi / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kAks74uHold, magposes::kAks74uFingers, false, false, {{0.001f, 0.378f}, {-0.084f, 0.390f}, {-0.169f, 0.428f}}, magposes::kAks74uLeverHold, magposes::kAks74uLeverFingers, false, {}, 0.0f, {}, 0.0f, nullptr, magposes::kAks74uLeverUnderHold, magposes::kAks74uLeverUnderFingers};
const handmag::Gun kUmp45{{0.0f, 0.027f, 0.436f}, {0.0f, -0.120f, 0.461f}, {0.0f, -0.018f, 0.408f}, {0.0f, -0.001f, 0.456f}, -0.054f, {0.026f, 0.061f, 0.5715f}, 0.083f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kUmp45Hold, magposes::kUmp45Fingers, false, true, {}, magposes::kUmp45LeverHold, magposes::kUmp45LeverFingers, false, {}, 0.0f, {}, 0.0f, nullptr, nullptr, nullptr, true, 51.8f * kPi / 180.0f, {0.0f, 0.0564f}, 0.0655f};
constexpr float kAksFrontGrip[3] = {0.003f, -0.035f, 0.517f};
constexpr float kUmpFrontGrip[3] = {0.004f, -0.026f, 0.538f};
// Operation Swordbreaker's Mk11 (skin.cpp's kMk11Mag, copied): an AR-10: a magazine button, its short magazine straight down a shallow well (3.2 cm of it inside), the T handle,
// a bolt that locks back and is sent home at the catch on the receiver's left. Its front grip: the game's left palm.
const handmag::Gun kMk11{{0.0f, -0.026f, 0.450f}, {0.0f, -0.090f, 0.450f}, {0.0f, -0.071f, 0.400f}, {0.0f, -0.054f, 0.492f}, -0.032f, {0.0f, 0.051f, 0.274f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kMk11Hold, magposes::kMk11Fingers, true, false, {}, magposes::kMk11LeverHold, magposes::kMk11LeverFingers, true, {0.024f, 0.005f, 0.401f}};
constexpr float kMk11FrontGrip[3] = {0.012f, -0.041f, 0.612f};
// The UMP-45's knob as it rests in its notch: turned 51.8 degrees up about z through (0, 0.0564), 6.55 cm back.
constexpr float kUmpNotchKnob[3] = {0.0125f, 0.0797f, 0.506f};

// The eleven guns of skin.cpp with the base grip (the owner, 2026-12-09: the magazine standing on the palm by its floor plate; weapon.txt "magbase",
// "magbase 1"; off without the line again since 0.1.23), their rows as skin.cpp has them (copied: the base grip's checks run on the rows shipped), and the Saiga 12K's and the AS Val's
// (saiga12krows::kMag and asvalrows::kMag themselves). With their own front grips and the left's pistol grips (skin.cpp kHeldKinds: the game's left
// palms, and its right palms mirrored).
namespace shipped {
constexpr handmag::Gun kAn94Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.033f, 0.386f}, {0.0f, -0.075f, 0.410f}, {0.0f, -0.012f, 0.340f}, {0.0f, 0.005f, 0.424f}, -0.05f, {-0.034f, 0.068f, 0.495f}, 0.113f, 25.0f * 3.14159265f / 180.0f, {0.0f, -0.008f, 0.010f}, magposes::kAn94Hold, magposes::kAn94Fingers, false, false, {{0.023f, 0.348f}, {-0.065f, 0.365f}, {-0.152f, 0.404f}}, magposes::kAn94LeverHold, magposes::kAn94LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAn94LeverUnderHold, magposes::kAn94LeverUnderFingers}, magposes::kAn94BaseHold, magposes::kAn94BaseFingers, magposes::kAn94BasePlate);
constexpr handmag::Gun kRpkMag = handmag::WithBase(handmag::Gun{{0.0f, 0.013f, 0.414f}, {0.0f, -0.10f, 0.46f}, {0.0f, -0.03f, 0.36f}, {0.0f, -0.01f, 0.45f}, -0.05f, {-0.05f, 0.04f, 0.48f}, 0.10f, 25.0f * 3.14159265f / 180.0f, {0.0f, -0.015f, 0.06f}, magposes::kRpkHold, magposes::kRpkFingers, false, false, {{0.001f, 0.378f}, {-0.102f, 0.414f}, {-0.205f, 0.524f}}, magposes::kRpkLeverOverHold, magposes::kRpkLeverOverFingers, false, {},0.0f, {}, 0.08f, nullptr, magposes::kRpkLeverUnderHold, magposes::kRpkLeverUnderFingers}, magposes::kRpkBaseHold, magposes::kRpkBaseFingers, magposes::kRpkBasePlate);
constexpr handmag::Gun kAek971Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.014f, 0.415f}, {0.0f, -0.088f, 0.436f}, {0.0f, -0.031f, 0.370f}, {0.0f, -0.014f, 0.453f}, -0.05f, {-0.031f, 0.054f, 0.451f}, 0.092f, 25.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kAek971Hold, magposes::kAek971Fingers, false, false, {{0.005f, 0.378f}, {-0.082f, 0.395f}, {-0.169f, 0.433f}}, magposes::kAek971LeverHold, magposes::kAek971LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAek971LeverUnderHold, magposes::kAek971LeverUnderFingers}, magposes::kAek971BaseHold, magposes::kAek971BaseFingers, magposes::kAek971BasePlate);
constexpr handmag::Gun kAk74Mag = handmag::WithBase(handmag::Gun{{0.0f, -0.002f, 0.417f}, {0.0f, -0.102f, 0.438f}, {0.0f, -0.047f, 0.372f}, {0.0f, -0.030f, 0.455f}, -0.05f, {-0.037f, 0.036f, 0.497f}, 0.099f, 25.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kAk74Hold, magposes::kAk74Fingers, false, false, {{-0.012f, 0.380f}, {-0.099f, 0.396f}, {-0.187f, 0.435f}}, magposes::kAk74LeverHold, magposes::kAk74LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAk74LeverUnderHold, magposes::kAk74LeverUnderFingers}, magposes::kAk74BaseHold, magposes::kAk74BaseFingers, magposes::kAk74BasePlate);
constexpr handmag::Gun kG3Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.033f, 0.481f}, {0.0f, -0.055f, 0.450f}, {0.0f, -0.012f, 0.429f}, {0.0f, 0.005f, 0.525f}, -0.05f, {0.022f, 0.078f, 0.770f}, 0.17f, 10.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kG3a3Hold, magposes::kG3a3Fingers, false, false, {{0.026f, 0.438f}, {-0.045f, 0.441f}, {-0.115f, 0.460f}}, magposes::kG3a3LeverHold, magposes::kG3a3LeverFingers, false, {},53.0f * 3.14159265f / 180.0f, {0.001f, 0.738f}}, magposes::kG3a3BaseHold, magposes::kG3a3BaseFingers, magposes::kG3a3BasePlate);
constexpr handmag::Gun kKh2002Mag = handmag::WithBase(handmag::Gun{{0.0f, -0.010f, 0.159f}, {0.0f, -0.060f, 0.150f}, {0.0f, -0.055f, 0.123f}, {0.0f, -0.038f, 0.187f}, -0.05f, {0.0f, 0.058f, 0.392f}, 0.085f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kKh2002Hold, magposes::kKh2002Fingers, true, false, {}, magposes::kKh2002LeverHold, magposes::kKh2002LeverFingers}, magposes::kKh2002BaseHold, magposes::kKh2002BaseFingers, magposes::kKh2002BasePlate);
constexpr handmag::Gun kM16Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.016f, 0.451f}, {0.0f, -0.136f, 0.464f}, {0.0f, -0.029f, 0.407f}, {0.0f, -0.012f, 0.487f}, -0.075f, {0.0f, 0.05f, 0.292f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kM16a4Hold, magposes::kM16a4Fingers, true, false, {}, magposes::kM16a4LeverHold, magposes::kM16a4LeverFingers, true, {0.03f, -0.015f, 0.406f}}, magposes::kM16a4BaseHold, magposes::kM16a4BaseFingers, magposes::kM16a4BasePlate);
constexpr handmag::Gun kM4Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.016f, 0.451f}, {0.0f, -0.133f, 0.461f}, {0.0f, -0.029f, 0.407f}, {0.0f, -0.012f, 0.487f}, -0.077f, {0.0f, 0.05f, 0.292f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kM4a1Hold, magposes::kM4a1Fingers, true, false, {}, magposes::kM4a1LeverHold, magposes::kM4a1LeverFingers, true, {0.03f, -0.015f, 0.406f}}, magposes::kM4a1BaseHold, magposes::kM4a1BaseFingers, magposes::kM4a1BasePlate);
constexpr handmag::Gun kAks74uMag = handmag::WithBase(handmag::Gun{{0.0f, 0.011f, 0.410f}, {0.0f, -0.092f, 0.430f}, {0.0f, -0.034f, 0.365f}, {0.0f, -0.017f, 0.447f}, -0.05f, {-0.037f, 0.036f, 0.4715f}, 0.094f, 25.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kAks74uHold, magposes::kAks74uFingers, false, false, {{0.001f, 0.378f}, {-0.084f, 0.390f}, {-0.169f, 0.428f}}, magposes::kAks74uLeverHold, magposes::kAks74uLeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAks74uLeverUnderHold, magposes::kAks74uLeverUnderFingers}, magposes::kAks74uBaseHold, magposes::kAks74uBaseFingers, magposes::kAks74uBasePlate);
constexpr handmag::Gun kUmp45Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.027f, 0.436f}, {0.0f, -0.120f, 0.461f}, {0.0f, -0.018f, 0.408f}, {0.0f, -0.001f, 0.456f}, -0.054f, {0.026f, 0.061f, 0.5715f}, 0.083f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kUmp45Hold, magposes::kUmp45Fingers, false, true, {}, magposes::kUmp45LeverHold, magposes::kUmp45LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, nullptr, nullptr, true, 51.8f * 3.14159265f / 180.0f, {0.0f, 0.0564f}, 0.0655f}, magposes::kUmp45BaseHold, magposes::kUmp45BaseFingers, magposes::kUmp45BasePlate);
constexpr handmag::Gun kMk11Mag = handmag::WithBase(handmag::Gun{{0.0f, -0.026f, 0.450f}, {0.0f, -0.090f, 0.450f}, {0.0f, -0.071f, 0.400f}, {0.0f, -0.054f, 0.492f}, -0.032f, {0.0f, 0.051f, 0.274f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kMk11Hold, magposes::kMk11Fingers, true, false, {}, magposes::kMk11LeverHold, magposes::kMk11LeverFingers, true, {0.024f, 0.005f, 0.401f}}, magposes::kMk11BaseHold, magposes::kMk11BaseFingers, magposes::kMk11BasePlate);
}  // namespace shipped
struct BaseRow {
    const char* name;
    const handmag::Gun* gun;
    float frontGrip[3], pistolGrip[3];
};
const BaseRow kBaseRows[] = {
    {"AK-74M", &shipped::kAk74Mag, {0.001f, -0.031f, 0.548f}, {0.032f, -0.080f, 0.193f}},
    {"AEK-971", &shipped::kAek971Mag, {0.004f, -0.031f, 0.551f}, {0.024f, -0.079f, 0.208f}},
    {"AN-94", &shipped::kAn94Mag, {0.002f, -0.018f, 0.561f}, {0.023f, -0.059f, 0.192f}},
    {"RPK-74M", &shipped::kRpkMag, {-0.001f, -0.029f, 0.585f}, {0.032f, -0.080f, 0.192f}},
    {"AKS-74u", &shipped::kAks74uMag, {0.003f, -0.035f, 0.517f}, {0.031f, -0.080f, 0.193f}},
    {"G3A3", &shipped::kG3Mag, {0.020f, -0.007f, 0.616f}, {0.034f, -0.082f, 0.241f}},
    {"KH2002", &shipped::kKh2002Mag, {0.016f, -0.059f, 0.447f}, {0.025f, -0.099f, 0.234f}},
    {"M16A4", &shipped::kM16Mag, {0.014f, -0.041f, 0.636f}, {0.054f, -0.123f, 0.256f}},
    {"M4A1", &shipped::kM4Mag, {0.012f, -0.041f, 0.612f}, {0.054f, -0.114f, 0.255f}},
    {"UMP-45", &shipped::kUmp45Mag, {0.004f, -0.026f, 0.538f}, {0.053f, -0.066f, 0.223f}},
    {"Mk11", &shipped::kMk11Mag, {0.012f, -0.041f, 0.612f}, {0.054f, -0.114f, 0.254f}},
    {"Saiga 12K", &saiga12krows::kMag, {saiga12krows::kLeftPalm[0], saiga12krows::kLeftPalm[1], saiga12krows::kLeftPalm[2]},
     {-saiga12krows::kRightPalm[0], saiga12krows::kRightPalm[1], saiga12krows::kRightPalm[2]}},
    {"AS Val", &asvalrows::kMag, {asvalrows::kLeftPalm[0], asvalrows::kLeftPalm[1], asvalrows::kLeftPalm[2]},
     {-asvalrows::kRightPalm[0], asvalrows::kRightPalm[1], asvalrows::kRightPalm[2]}},
};

// The UMP-45's handle into its notch: taken by the trigger at its knob, drawn back 8 cm, the hand then lifted 3 cm (as the game's own turns it up). The frame left with the trigger let go
// and the hand 30 cm above the gun, out of every reach.
bool UmpNotched(handmag::Frame& f) {
    Reset();
    f = BaseOf(kUmp45, kUmpFrontGrip);
    handmag::Update(f);  // the change of gun
    float turn[12];
    HoldTurn(kUmp45, turn);
    GloveTurned(turn, kUmp45.lever, f.glove);
    handmag::Update(f);
    f.trigger = 1.0f;
    const bool taken = handmag::Update(f).leverTaken;
    bool notched = false;
    for (int i = 1; i <= 20 && !notched; ++i) {
        const float back[3] = {kUmp45.lever[0], kUmp45.lever[1], kUmp45.lever[2] - 0.004f * i};
        GloveTurned(turn, back, f.glove);
        notched = handmag::Update(f).notched;  // (never by the pull alone)
    }
    const bool byPullAlone = notched;
    for (int i = 1; i <= 10 && !notched; ++i) {
        const float up[3] = {kUmp45.lever[0], kUmp45.lever[1] + 0.003f * i, kUmp45.lever[2] - 0.08f};
        GloveTurned(turn, up, f.glove);
        notched = handmag::Update(f).notched;
    }
    f.trigger = 0.0f;
    const float away[3] = {0.0f, 0.30f, 0.45f};
    GloveTurned(turn, away, f.glove);
    handmag::Update(f);
    return taken && notched && !byPullAlone;
}

// Something of the gun taken by a squeeze this frame (not a fresh one from over the shoulder); a handle knocked out of its notch by one too.
bool TookOnGun(const handmag::Result& r) {
    return r.grabbed || r.leverTaken || r.lidTaken || r.beltTaken || r.knocked;
}

// Two frames' results the same, every field, bit for bit (the arrays by their bytes; the note by its pointer, each a literal of handmag.cpp's).
bool SameResult(const handmag::Result& x, const handmag::Result& y) {
    const auto bytes = [](const void* a, const void* b, size_t n) { return std::memcmp(a, b, n) == 0; };
    return x.side == y.side && x.mag == y.mag && bytes(x.magPose, y.magPose, sizeof(x.magPose)) && x.hideSeated == y.hideSeated && bytes(x.glove, y.glove, sizeof(x.glove)) &&
           bytes(&x.gloveBlend, &y.gloveBlend, sizeof(float)) && x.holding == y.holding && x.fist == y.fist && x.leverFingers == y.leverFingers &&
           bytes(&x.leverBack, &y.leverBack, sizeof(float)) && bytes(&x.leverSwing, &y.leverSwing, sizeof(float)) && x.spentSqueeze == y.spentSqueeze &&
           x.oldRocked == y.oldRocked && bytes(x.oldRock, y.oldRock, sizeof(x.oldRock)) && x.took == y.took && x.grabbed == y.grabbed && x.toGrip == y.toGrip &&
           x.pulledOut == y.pulledOut && x.touched == y.touched && x.flicked == y.flicked && bytes(&x.hitSpeed, &y.hitSpeed, sizeof(float)) &&
           bytes(x.flickVelocity, y.flickVelocity, sizeof(x.flickVelocity)) && x.caught == y.caught && x.seated == y.seated && x.letGo == y.letGo &&
           bytes(x.dropVelocity, y.dropVelocity, sizeof(x.dropVelocity)) && x.putBack == y.putBack && x.cancelled == y.cancelled && x.leverTaken == y.leverTaken &&
           x.leverMoving == y.leverMoving && x.charged == y.charged && bytes(&x.leverPulled, &y.leverPulled, sizeof(float)) && x.leverLet == y.leverLet &&
           bytes(&x.leverNotch, &y.leverNotch, sizeof(float)) && x.leverHeld == y.leverHeld && x.notched == y.notched && x.knocked == y.knocked && x.note == y.note &&
           x.leftForGrip == y.leftForGrip && bytes(x.squeezeFrom, y.squeezeFrom, sizeof(x.squeezeFrom)) && bytes(&x.palmUp, &y.palmUp, sizeof(float)) &&
           bytes(&x.lid, &y.lid, sizeof(float)) && x.beltDrawn == y.beltDrawn && bytes(x.beltBones, y.beltBones, sizeof(x.beltBones)) && x.beltReady == y.beltReady &&
           x.lidTaken == y.lidTaken && x.lidUp == y.lidUp && x.lidShut == y.lidShut && x.beltTaken == y.beltTaken && x.beltLaid == y.beltLaid &&
           x.beltLet == y.beltLet && x.byBase == y.byBase && bytes(&x.baseShare, &y.baseShare, sizeof(float)) &&
           bytes(&x.basePalmOff, &y.basePalmOff, sizeof(float)) && bytes(&x.baseHeadingOff, &y.baseHeadingOff, sizeof(float)) &&
           bytes(&x.baseApart, &y.baseApart, sizeof(float));
}

}  // namespace

int main() {
    // ---- The magnet ----
    {
        struct Case {
            const char* name;
            float off[3], tilt;
            bool home;
        };
        const Case cases[] = {
            {"from below, near the mouth", {0.0f, -0.12f, 0.0f}, 0.0f, true},
            {"from below and behind, turned", {0.0f, -0.09f, -0.05f}, 0.5f, true},
            {"from the side, level with the receiver's underside", {0.08f, -0.05f, 0.0f}, 0.3f, true},
            {"from the far side", {-0.08f, -0.05f, 0.0f}, -0.3f, true},
            {"up inside the receiver (was a clip through)", {0.0f, 0.02f, 0.0f}, 0.2f, true},
            {"from above the mouth, in the gun's way", {0.0f, -0.02f, 0.03f}, 0.9f, true},
            {"turned a long way", {0.0f, -0.08f, 0.0f}, 1.9f, true},
            {"too far off yet", {0.0f, -0.20f, 0.0f}, 0.0f, false},
            {"too far to the side yet", {0.14f, -0.05f, 0.0f}, 0.0f, false},
        };
        for (const Case& c : cases) {
            Reset();
            float glove[12];
            GloveWithMagazine(c.off, c.tilt, glove);
            handmag::Frame f = Base();
            f.wellEmpty = true;
            std::memcpy(f.glove, glove, sizeof(f.glove));
            f.squeeze = 1.0f;
            f.shoulder = true;
            handmag::Update(f);
            f.shoulder = false;
            int frames = 0;
            bool seated = false, caught = false;
            for (; frames < 30 && !seated; ++frames) {
                const handmag::Result r = handmag::Update(f);
                caught = caught || r.caught;
                seated = seated || r.seated;
                if (r.seated)
                    break;
            }
            char what[160];
            std::snprintf(what, sizeof(what), "magnet: %s: %s (%d frames)", c.name, seated ? "home" : "stays in the hand", frames);
            Check(seated == c.home, what);
            if (c.home)
                Check(frames <= 13, "  ... going home in 13 frames at most");
        }
        // Let go of on the way: it still goes home.
        Reset();
        float glove[12];
        const float off[3] = {0.0f, -0.12f, 0.0f};
        GloveWithMagazine(off, 0.0f, glove);
        handmag::Frame f = Base();
        f.wellEmpty = true;
        std::memcpy(f.glove, glove, sizeof(f.glove));
        f.squeeze = 1.0f;
        f.shoulder = true;
        handmag::Update(f);
        f.shoulder = false;
        handmag::Update(f);
        handmag::Update(f);
        f.squeeze = 0.0f;
        bool seated = false;
        for (int i = 0; i < 20 && !seated; ++i)
            seated = handmag::Update(f).seated;
        Check(seated, "magnet: let go of on its way, it still goes home");
    }
    // ---- The gun or the magazine ----
    {
        struct Case {
            const char* name;
            float at[3];
            bool palmUp, takes;
        };
        const Case cases[] = {
            {"the fitted hold's place, palm on it", {0.050f, -0.088f, 0.391f}, false, true},
            {"on its other side, palm on it", {-0.050f, -0.088f, 0.400f}, false, true},
            {"low on it, palm up", {0.020f, -0.120f, 0.410f}, true, true},
            {"the game's own hold on the handguard", {0.002f, -0.016f, 0.562f}, true, false},
            {"the handguard's back end, palm up", {0.010f, -0.040f, 0.490f}, true, false},
            {"just forward of the magazine, palm sideways", {0.030f, -0.050f, 0.480f}, false, false},
            {"up at the well, palm up", {0.020f, -0.040f, 0.420f}, true, false},
            {"under the handguard, well forward", {0.020f, -0.070f, 0.540f}, true, false},
        };
        for (const Case& c : cases) {
            Reset();
            float glove[12];
            GloveAt(c.at, c.palmUp, glove);
            handmag::Frame f = Base();
            std::memcpy(f.glove, glove, sizeof(f.glove));
            handmag::Update(f);
            f.squeeze = 1.0f;
            const handmag::Result r = handmag::Update(f);
            char what[160];
            std::snprintf(what, sizeof(what), "squeeze: %s: %s", c.name, r.grabbed ? "takes the magazine" : "left for the gun");
            Check(r.grabbed == c.takes, what);
        }
        // Taken, then the hand goes along the gun to the handguard: it's not pulled out, and the squeeze goes on to the front grip.
        Reset();
        const float at[3] = {0.050f, -0.088f, 0.391f};
        float glove[12];
        GloveAt(at, false, glove);
        handmag::Frame f = Base();
        std::memcpy(f.glove, glove, sizeof(f.glove));
        handmag::Update(f);
        f.squeeze = 1.0f;
        handmag::Update(f);
        bool out = false, toGrip = false;
        for (int i = 0; i < 40 && !toGrip; ++i) {
            const float along[3] = {at[0], at[1], at[2] + 0.004f * i};
            GloveAt(along, false, f.glove);
            const handmag::Result r = handmag::Update(f);
            out = out || r.pulledOut;
            toGrip = toGrip || r.toGrip;
        }
        Check(!out && toGrip, "taken, the hand on along the gun: stays in, the squeeze goes to the front grip");
        // Taken, then up: the same.
        Reset();
        GloveAt(at, false, glove);
        std::memcpy(f.glove, glove, sizeof(f.glove));
        f.squeeze = 0.0f;
        handmag::Update(f);
        f.squeeze = 1.0f;
        handmag::Update(f);
        out = toGrip = false;
        for (int i = 0; i < 30 && !toGrip; ++i) {
            const float up[3] = {at[0], at[1] + 0.003f * i, at[2]};
            GloveAt(up, false, f.glove);
            const handmag::Result r = handmag::Update(f);
            out = out || r.pulledOut;
            toGrip = toGrip || r.toGrip;
        }
        Check(!out && toGrip, "taken, the hand on up: stays in, the squeeze goes to the front grip");
        // Taken, then sideways, a little: nothing yet. Then down: out.
        Reset();
        GloveAt(at, false, glove);
        std::memcpy(f.glove, glove, sizeof(f.glove));
        f.squeeze = 0.0f;
        handmag::Update(f);
        f.squeeze = 1.0f;
        handmag::Update(f);
        out = false;
        for (int i = 0; i < 20; ++i) {
            const float side[3] = {at[0] + 0.004f * i, at[1], at[2]};
            GloveAt(side, false, f.glove);
            out = out || handmag::Update(f).pulledOut;
        }
        Check(!out, "taken, the hand 8 cm to the side: not pulled out");
        int downFrames = 0;
        for (int i = 0; i < 40 && !out; ++i, ++downFrames) {
            const float down[3] = {at[0] + 0.076f, at[1] - 0.004f * i, at[2]};
            GloveAt(down, false, f.glove);
            out = handmag::Update(f).pulledOut;
        }
        Check(out, "... then pulled down: out");
    }
    // ---- The knock ----
    {
        // The fresh one's front corner sweeping forward along the gun at this speed, from 12 cm behind the old one's back edge at the height where it touches.
        struct Sweep {
            bool flicked = false, touched = false;
            float at = 0.0f;
            float drawnPast = 0.0f;
        };
        auto sweep = [](float across, float height, float speed, float tilt, float hold) {
            Reset();
            float glove[12];
            // The front corner is hook's place on the magazine; the top moved by "off" moves it the same with no tilt.
            float off[3] = {across, height, -0.14f};
            GloveWithMagazine(off, tilt, glove);
            Take(glove, false);
            handmag::Frame f = Base();
            f.squeeze = 1.0f;
            std::memcpy(f.glove, glove, sizeof(f.glove));
            for (int i = 0; i < 12; ++i)  // brought here from the shoulder first
                handmag::Update(f);
            Sweep s;
            for (int i = 0; i < 400; ++i) {
                off[2] += speed * kDt;
                if (off[2] > 0.12f + hold)
                    break;
                GloveWithMagazine(off, tilt, f.glove);
                const handmag::Result r = handmag::Update(f);
                if (r.flicked) {
                    s.flicked = true;
                    s.at = off[2];
                    break;
                }
                if (r.touched)
                    s.touched = true;
                if (r.mag) {
                    // How far the drawn magazine is behind where the hand has it.
                    float wanted[12], back[12];
                    float inView[12];
                    (void)wanted, (void)back, (void)inView;
                    const float d = (f.glove[3] - r.glove[3]) * (r.gloveBlend > 0.5f ? 1.0f : 0.0f);
                    s.drawnPast = std::fabs(d) > s.drawnPast ? std::fabs(d) : s.drawnPast;
                }
            }
            return s;
        };
        char what[160];
        for (float speed : {0.2f, 0.5f, 0.8f, 1.1f}) {
            const Sweep s = sweep(0.0f, -0.06f, speed, 0.0f, 0.0f);
            std::snprintf(what, sizeof(what), "knock: touching it at %.1f m/s: no flick, stops against it", speed);
            Check(!s.flicked && s.touched, what);
        }
        for (float speed : {1.6f, 2.2f, 3.0f}) {
            const Sweep s = sweep(0.0f, -0.06f, speed, 0.0f, 0.0f);
            std::snprintf(what, sizeof(what), "knock: at %.1f m/s, touching: knocked out", speed);
            Check(s.flicked, what);
        }
        // Coming up from under it as it goes forward: its way crosses the back edge between two frames.
        {
            Reset();
            float glove[12];
            float off[3] = {0.0f, -0.22f, -0.20f};
            GloveWithMagazine(off, 0.0f, glove);
            Take(glove, false);
            handmag::Frame f = Base();
            f.squeeze = 1.0f;
            std::memcpy(f.glove, glove, sizeof(f.glove));
            for (int i = 0; i < 12; ++i)
                handmag::Update(f);
            bool flicked = false;
            for (int i = 0; i < 30 && !flicked; ++i) {
                off[1] += 2.5f * kDt;
                off[2] += 2.5f * kDt;
                GloveWithMagazine(off, 0.0f, f.glove);
                flicked = handmag::Update(f).flicked;
            }
            Check(flicked, "knock: swung up and forward at 3.5 m/s: knocked out, however it came");
        }
        // Not touching it: past its side, at any speed.
        for (float speed : {0.5f, 2.0f, 4.0f}) {
            const Sweep s = sweep(0.06f, -0.06f, speed, 0.0f, 0.0f);
            std::snprintf(what, sizeof(what), "knock: past its side at %.1f m/s, not touching: nothing", speed);
            Check(!s.flicked && !s.touched, what);
        }
        // Under its bottom.
        {
            const Sweep s = sweep(0.0f, -0.25f, 2.5f, 0.0f, 0.0f);
            Check(!s.flicked && !s.touched, "knock: under its bottom at 2.5 m/s: nothing");
        }
        // Waved near it: fast, but not forward into it.
        {
            Reset();
            float glove[12];
            float off[3] = {0.08f, -0.06f, -0.05f};
            GloveWithMagazine(off, 0.0f, glove);
            Take(glove, false);
            handmag::Frame f = Base();
            f.squeeze = 1.0f;
            bool flicked = false;
            for (int i = 0; i < 40; ++i) {
                off[0] = 0.08f - 0.0417f * (i % 4);  // across, 3 m/s
                off[1] = -0.06f + 0.02f * (i % 3);
                GloveWithMagazine(off, 0.0f, f.glove);
                flicked = flicked || handmag::Update(f).flicked;
            }
            Check(!flicked, "knock: waved across behind it, fast: nothing");
        }
        // Coming from in front of it, back into it: nothing.
        {
            const float speed = -2.0f;
            Reset();
            float glove[12];
            float off[3] = {0.0f, -0.06f, 0.20f};
            GloveWithMagazine(off, 0.0f, glove);
            Take(glove, false);
            handmag::Frame f = Base();
            f.squeeze = 1.0f;
            bool flicked = false;
            for (int i = 0; i < 40; ++i) {
                off[2] += speed * kDt;
                GloveWithMagazine(off, 0.0f, f.glove);
                flicked = flicked || handmag::Update(f).flicked;
            }
            Check(!flicked, "knock: from in front of it, back through it: nothing");
        }
        // After a real knock it goes home by itself.
        {
            Reset();
            float glove[12];
            float off[3] = {0.0f, -0.06f, -0.14f};
            GloveWithMagazine(off, 0.0f, glove);
            Take(glove, false);
            handmag::Frame f = Base();
            f.squeeze = 1.0f;
            bool flicked = false, seated = false;
            int after = 0;
            for (int i = 0; i < 100 && !seated; ++i) {
                if (!flicked) {
                    off[2] += 2.0f * kDt;
                    GloveWithMagazine(off, 0.0f, f.glove);
                } else {
                    ++after;
                }
                f.wellEmpty = flicked;
                const handmag::Result r = handmag::Update(f);
                flicked = flicked || r.flicked;
                seated = seated || r.seated;
            }
            Check(flicked && seated && after < 20, "knock: then home by itself, snappy");
        }
        // A tracking gap isn't a speed.
        {
            Reset();
            float glove[12];
            float off[3] = {0.0f, -0.06f, -0.06f};
            GloveWithMagazine(off, 0.0f, glove);
            Take(glove, false);
            handmag::Frame f = Base();
            f.squeeze = 1.0f;
            for (int i = 0; i < 8; ++i) {
                GloveWithMagazine(off, 0.0f, f.glove);
                handmag::Update(f);
            }
            f.left = false;
            handmag::Update(f);
            handmag::Update(f);
            f.left = true;
            off[2] = 0.02f;
            GloveWithMagazine(off, 0.0f, f.glove);
            bool flicked = handmag::Update(f).flicked;
            for (int i = 0; i < 4; ++i)
                flicked = flicked || handmag::Update(f).flicked;
            Check(!flicked, "knock: a tracking gap, the hand further on: no flick");
        }
    }
    // ---- The lever ----
    {
        Reset();
        const float at[3] = {-0.075f, 0.09f, 0.54f};
        float glove[12];
        GloveAt(at, false, glove);
        handmag::Frame f = Base();
        std::memcpy(f.glove, glove, sizeof(f.glove));
        handmag::Update(f);
        f.trigger = 1.0f;
        handmag::Result r = handmag::Update(f);
        Check(r.leverTaken, "lever: the trigger near it takes it");
        Check(r.spentSqueeze == false, "lever: the grip isn't spent");
        r = handmag::Update(f);
        Check(r.fist && r.leverFingers == magposes::kAn94LeverFingers, "lever: the fingers as the game's hand has them");
        // Drawn back with the hand.
        float last = 0.0f;
        for (int i = 0; i < 30; ++i) {
            const float back[3] = {at[0], at[1], at[2] - 0.004f * i};
            GloveAt(back, false, f.glove);
            r = handmag::Update(f);
            last = r.leverBack;
        }
        Check(std::fabs(last - 0.113f) < 0.002f, "lever: back as far as it goes");
        f.trigger = 0.0f;
        r = handmag::Update(f);
        Check(r.leverLet && r.charged, "lever: let go of, a round chambered");
        // The grip takes it as well (the user, 2026-11-05), held by it, let go of by letting go of both.
        Reset();
        GloveAt(at, false, glove);
        std::memcpy(f.glove, glove, sizeof(f.glove));
        f.trigger = 0.0f;
        f.squeeze = 0.0f;
        handmag::Update(f);
        f.squeeze = 1.0f;
        r = handmag::Update(f);
        Check(r.leverTaken, "lever: the grip takes it too");
        f.trigger = 1.0f;
        f.squeeze = 0.0f;
        r = handmag::Update(f);
        Check(!r.leverLet, "lever: from the grip to the trigger: still held");
        f.trigger = 0.0f;
        r = handmag::Update(f);
        Check(r.leverLet, "lever: both let go of: let go");
        // But on the handguard, near the lever, the grip is the front grip's; the trigger there reaches the lever.
        Reset();
        const float onGuard[3] = {kFrontGrip[0], kFrontGrip[1] + 0.02f, kFrontGrip[2] - 0.02f};
        GloveAt(onGuard, true, glove);
        std::memcpy(f.glove, glove, sizeof(f.glove));
        f.squeeze = 0.0f;
        handmag::Update(f);
        f.squeeze = 1.0f;
        r = handmag::Update(f);
        Check(!r.leverTaken && !r.grabbed, "lever: the grip on the handguard stays the front grip's");
    }
    // ---- A magazine by the trigger too ----
    {
        Reset();
        const float at[3] = {0.050f, -0.088f, 0.391f};
        float glove[12];
        GloveAt(at, false, glove);
        handmag::Frame f = Base();
        std::memcpy(f.glove, glove, sizeof(f.glove));
        handmag::Update(f);
        f.trigger = 1.0f;
        const handmag::Result r = handmag::Update(f);
        Check(r.grabbed, "magazine: the trigger takes it too");
        Reset();
        const float off[3] = {0.0f, -0.3f, 0.0f};
        GloveWithMagazine(off, 0.0f, glove);
        f = Base();
        f.wellEmpty = true;
        std::memcpy(f.glove, glove, sizeof(f.glove));
        handmag::Update(f);
        f.trigger = 1.0f;
        f.shoulder = true;
        bool took = handmag::Update(f).took;
        Check(took, "magazine: a fresh one over the shoulder by the trigger");
        f.shoulder = false;
        handmag::Result held = handmag::Update(f);
        Check(held.holding, "magazine: held by the trigger");
        f.trigger = 0.0f;
        held = handmag::Update(f);
        Check(held.letGo, "magazine: the trigger let go of: it falls");
    }
    // ---- A gun with a button: its magazine by the hand as well, straight down the well ----
    {
        Reset();
        // The hand's middle on the M4's magazine as its hold has it.
        float hold[12];
        handmag::HoldFor(kM4, hold);
        float toGunTurn[12];
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j)
                toGunTurn[i * 4 + j] = hold[j * 4 + i];
        }
        for (int i = 0; i < 3; ++i)
            toGunTurn[i * 4 + 3] = -(toGunTurn[i * 4] * hold[3] + toGunTurn[i * 4 + 1] * hold[7] + toGunTurn[i * 4 + 2] * hold[11]);
        handmag::Frame f = Base();
        f.gun = &kM4;
        auto gloveDown = [&](float down, float* out) {
            float at[12];
            std::memcpy(at, toGunTurn, sizeof(at));
            at[7] -= down;
            Compose(kGunPose, at, out);
        };
        handmag::Update(f);  // the change of gun
        gloveDown(0.0f, f.glove);
        handmag::Update(f);
        f.squeeze = 1.0f;
        handmag::Result r = handmag::Update(f);
        Check(r.grabbed, "button: the hand takes the seated magazine");
        bool out = false, straight = true;
        for (int i = 1; i < 60 && !out; ++i) {
            const float down = 0.003f * i;
            gloveDown(down, f.glove);
            r = handmag::Update(f);
            out = r.pulledOut;
            if (!out && r.mag) {
                // It only ever comes straight down: its top on the well's line.
                float inverse[12];
                for (int a = 0; a < 3; ++a)
                    for (int b = 0; b < 3; ++b)
                        inverse[a * 4 + b] = kGunPose[b * 4 + a];
                float rel[3];
                for (int a = 0; a < 3; ++a) {
                    const float d[3] = {r.magPose[3] - kGunPose[3], r.magPose[7] - kGunPose[7], r.magPose[11] - kGunPose[11]};
                    rel[a] = inverse[a * 4] * d[0] + inverse[a * 4 + 1] * d[1] + inverse[a * 4 + 2] * d[2];
                }
                if (std::fabs(rel[0]) > 1e-3f || std::fabs(rel[2]) > 1e-3f)
                    straight = false;
            }
            if (out)
                Check(down >= 0.077f && down < 0.095f, "button: free when its top is out of the well");
        }
        Check(out && straight, "button: drawn straight down and out");
        // Back in: the magnet, as any other.
        f.wellEmpty = true;
        gloveDown(0.25f, f.glove);
        handmag::Update(f);
        gloveDown(0.12f, f.glove);
        bool seated = false;
        for (int i = 0; i < 30 && !seated; ++i)
            seated = handmag::Update(f).seated;
        Check(seated, "button: a magazine near the well goes home");
    }
    // ---- A belt fed gun: lid, box, belt, lid ----
    {
        Reset();
        handmag::BeltReset();
        handmag::Frame f = Base();
        f.gun = &kM240;
        handmag::Update(f);  // the change of gun
        auto lidAt = [&](float angle, float* out) {
            const float c = std::cos(angle), s = std::sin(angle), y = kBelt.lidGrab[1] - kBelt.lidHinge[0], z = kBelt.lidGrab[2] - kBelt.lidHinge[1];
            out[0] = kBelt.lidGrab[0];
            out[1] = kBelt.lidHinge[0] + c * y - s * z;
            out[2] = kBelt.lidHinge[1] + s * y + c * z;
        };
        // The box isn't to be had with the lid shut.
        const float onBox[3] = {0.13f, -0.09f, 0.50f};
        GloveAt(onBox, false, f.glove);
        handmag::Update(f);
        f.trigger = 1.0f;
        handmag::Result r = handmag::Update(f);
        Check(!r.grabbed, "belt fed: with the lid shut the box stays");
        f.trigger = 0.0f;
        handmag::Update(f);
        // The lid: taken at its back end, up with the hand; a little of the way, and it goes the rest by itself.
        float at[3];
        lidAt(0.0f, at);
        GloveAt(at, false, f.glove);
        handmag::Update(f);
        f.squeeze = 1.0f;
        r = handmag::Update(f);
        Check(r.lidTaken, "belt fed: the hand takes the lid");
        Check(!r.beltReady || r.lid == 0.0f, "belt fed: it's a lid, not a box");
        bool up = false, flown = false;
        for (int i = 1; i < 60 && !up; ++i) {
            lidAt(std::min(0.02f * i, 0.8f), at);
            GloveAt(at, false, f.glove);
            r = handmag::Update(f);
            flown = flown || (r.lid > 0.5f * kBelt.lidOpen);
            up = r.lidUp;
        }
        Check(up && flown, "belt fed: lifted a third of the way the lid goes up by itself, and stays");
        Check(!r.beltReady, "belt fed: with the lid up it won't fire");
        f.squeeze = 0.0f;
        handmag::Update(f);
        // The box off, with the lid up.
        GloveAt(onBox, false, f.glove);
        handmag::Update(f);
        f.squeeze = 1.0f;
        r = handmag::Update(f);
        Check(r.grabbed, "belt fed: with the lid up the box comes off");
        bool out = false;
        for (int i = 1; i < 40 && !out; ++i) {
            const float down[3] = {onBox[0], onBox[1] - 0.004f * i, onBox[2]};
            GloveAt(down, false, f.glove);
            out = handmag::Update(f).pulledOut;
        }
        Check(out, "belt fed: pulled off");
        f.wellEmpty = true;
        f.squeeze = 0.0f;
        r = handmag::Update(f);
        Check(!r.beltDrawn && !r.beltReady, "belt fed: no box, no belt");
        // A new one home by itself: its belt hanging.
        float hold[12], toGun[12];
        handmag::HoldFor(kM240, hold);
        for (int a = 0; a < 3; ++a) {
            for (int c = 0; c < 3; ++c)
                toGun[a * 4 + c] = hold[c * 4 + a];
            toGun[a * 4 + 3] = 0.0f;
        }
        for (int a = 0; a < 3; ++a)
            toGun[a * 4 + 3] = -(toGun[a * 4] * hold[3] + toGun[a * 4 + 1] * hold[7] + toGun[a * 4 + 2] * hold[11]);
        float faraway[12], under[12];
        std::memcpy(faraway, toGun, sizeof(faraway));
        faraway[7] -= 0.4f;
        std::memcpy(under, toGun, sizeof(under));
        under[7] += kM240.mouth - 0.05f;
        Compose(kGunPose, faraway, f.glove);
        f.squeeze = 1.0f;
        f.shoulder = true;
        handmag::Update(f);
        f.shoulder = false;
        for (int i = 0; i < 4; ++i)
            handmag::Update(f);
        Compose(kGunPose, under, f.glove);
        bool seated = false;
        for (int i = 0; i < 30 && !seated; ++i)
            seated = handmag::Update(f).seated;
        Check(seated, "belt fed: a new box goes home by itself");
        f.wellEmpty = false;
        f.squeeze = 0.0f;
        r = handmag::Update(f);
        Check(r.beltDrawn && !r.beltReady, "belt fed: its belt hanging, not in the feed: it won't fire");
        // The belt by the thumb and the pointer: its end where the hand has it, freely.
        auto gloveWithPinch = [&](float x, float y, float z, float* out) {
            float inGun[12], p[3];
            std::memcpy(inGun, toGun, sizeof(inGun));
            for (int a = 0; a < 3; ++a)
                p[a] = inGun[a * 4] * kBelt.pinch[0] + inGun[a * 4 + 1] * kBelt.pinch[1] + inGun[a * 4 + 2] * kBelt.pinch[2] + inGun[a * 4 + 3];
            inGun[3] += x - p[0], inGun[7] += y - p[1], inGun[11] += z - p[2];
            Compose(kGunPose, inGun, out);
        };
        gloveWithPinch(0.197f, -0.05f, 0.514f, f.glove);
        handmag::Update(f);
        f.trigger = 1.0f;
        r = handmag::Update(f);
        Check(r.beltTaken, "belt fed: the pinch takes the belt where it hangs");
        Check(r.leverFingers == nullptr || r.leverFingers == magposes::kBeltPinchFingers, "belt fed: as a pinch");
        // Off to the side, away from the feed: it's in the hand, the hand's where it is, it isn't in the feed.
        for (int i = 0; i < 8; ++i) {
            gloveWithPinch(0.22f, 0.06f + 0.01f * i, 0.46f, f.glove);
            r = handmag::Update(f);
        }
        Check(r.beltDrawn && !r.beltLaid && r.gloveBlend == 0.0f && r.leverFingers == magposes::kBeltPinchFingers, "belt fed: held anywhere, the hand free, the fingers pinching");
        // Its end is where the pinch is: the first piece's near end on the frame.
        const float near0[3] = {kBelt.pieces[0][0], kBelt.pieces[0][1], kBelt.pieceZ};
        float tip[3];
        for (int a = 0; a < 3; ++a)
            tip[a] = r.beltBones[0][a * 4] * near0[0] + r.beltBones[0][a * 4 + 1] * near0[1] + r.beltBones[0][a * 4 + 2] * near0[2] + r.beltBones[0][a * 4 + 3];
        const float want[3] = {0.22f, 0.13f, 0.46f};
        Check(std::hypot(tip[0] - want[0], tip[1] - want[1], tip[2] - want[2]) < 0.02f || std::hypot(tip[0] - kBelt.anchor[0], tip[1] - kBelt.anchor[1]) > 0.15f, "belt fed: the belt's end where the hand has it, or as far as it goes");
        // Let go of: back to hanging.
        f.trigger = 0.0f;
        r = handmag::Update(f);
        Check(r.beltLet, "belt fed: let go of, it hangs again");
        // Near the feed the feed takes it from the hand.
        gloveWithPinch(0.197f, -0.05f, 0.514f, f.glove);
        handmag::Update(f);
        f.trigger = 1.0f;
        handmag::Update(f);
        bool laid = false;
        int frames = 0;
        for (int i = 1; i < 60 && !laid; ++i, ++frames) {
            const float s = std::min(i / 20.0f, 1.0f);
            gloveWithPinch(0.197f + (0.05f - 0.197f) * s, -0.05f + (0.06f + 0.05f) * s, 0.514f, f.glove);
            laid = handmag::Update(f).beltLaid;
        }
        Check(laid, "belt fed: near the feed it goes in by itself");
        f.trigger = 0.0f;
        r = handmag::Update(f);
        Check(!r.beltDrawn && !r.beltReady, "belt fed: lying as the game has it; the lid's still up");
        // The lid shut: taken up there, brought down a little of the way, it goes the rest.
        lidAt(kBelt.lidOpen, at);
        GloveAt(at, false, f.glove);
        handmag::Update(f);
        f.squeeze = 1.0f;
        r = handmag::Update(f);
        Check(r.lidTaken, "belt fed: the hand takes the lid up there");
        bool shut = false;
        for (int i = 1; i < 60 && !shut; ++i) {
            lidAt(kBelt.lidOpen - std::min(0.03f * i, 0.9f), at);
            GloveAt(at, false, f.glove);
            shut = handmag::Update(f).lidShut;
        }
        Check(shut, "belt fed: brought down it shuts by itself");
        f.squeeze = 0.0f;
        r = handmag::Update(f);
        Check(r.beltReady, "belt fed: belt in, lid shut: it can fire");
        handmag::BeltReset();
    }
    // ---- The M416 (pouch.cpp): its magazine by the hand as well ----
    {
        pouch::Clear();
        // The seated magazine's hold, the hand where it is with it home.
        float seated[12], gunPose[12];
        std::memcpy(gunPose, kGunPose, sizeof(gunPose));
        pouch::GloveFor(gunPose, seated);
        pouch::Frame f;
        f.dt = kDt;
        f.left = true;
        f.gun = true;
        f.gunTracked = true;
        std::memcpy(f.gunPose, gunPose, sizeof(f.gunPose));
        f.head.orientation.w = 1.0f;
        f.leftGrip = {0.0f, -2.0f, 0.0f};  // far from the shoulder
        f.spare = true;
        auto gloveDown = [&](float down) {
            std::memcpy(f.glove, seated, sizeof(f.glove));
            for (int i = 0; i < 3; ++i)
                f.glove[i * 4 + 3] -= gunPose[i * 4 + 1] * down;
        };
        // Lower the hand to the magazine's middle: the hold has it there.
        gloveDown(0.0f);
        f.squeeze = 0.0f;
        pouch::Update(f);
        f.squeeze = 1.0f;
        pouch::Result r = pouch::Update(f);
        Check(r.grabbed, "M416: the hand takes the seated magazine");
        gloveDown(0.04f);
        r = pouch::Update(f);
        Check(r.hideSeated && r.mag && !r.pulledOut, "M416: part way down the well: the one in the hand drawn, the gun's own not");
        gloveDown(0.10f);
        r = pouch::Update(f);
        Check(r.pulledOut, "M416: out of the well: free");
        // Not caught again at once.
        f.wellEmpty = true;
        bool caught = false;
        for (int i = 0; i < 5; ++i)
            caught = caught || pouch::Update(f).caught;
        Check(!caught, "M416: not caught again straight away");
        // Let go of before it's out: it stays in.
        pouch::Clear();
        f.wellEmpty = false;
        f.squeeze = 0.0f;
        gloveDown(0.0f);
        pouch::Update(f);
        f.squeeze = 1.0f;
        pouch::Update(f);
        f.squeeze = 0.0f;
        r = pouch::Update(f);
        Check(!r.pulledOut && !r.letGo && !r.hideSeated, "M416: let go of before it's out: it stays in");
        // Going up instead: the handguard's.
        pouch::Clear();
        gloveDown(0.0f);
        pouch::Update(f);
        f.squeeze = 1.0f;
        pouch::Update(f);
        gloveDown(-0.04f);
        r = pouch::Update(f);
        Check(r.toGrip, "M416: the hand goes on up: the squeeze goes to the handguard");
        pouch::Clear();
    }
    // ---- Free hands: the gun leaves the hands with something in the left (Frame::dropHeld: loose has it, or it flies into a hand from the ground; the gun not
    // seen then, as hands.cpp feeds it). Every check above has dropHeld false: today's paths (m5). ----
    {
        char what[200];
        const auto finite3 = [](const float* v) { return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]); };
        const float away[3] = {0.0f, -0.3f, 0.0f};
        // A fresh one taken over the shoulder and held a few frames, the hand carried across the room at 1 m/s.
        const auto carry = [&](handmag::Frame& f, int frames) {
            Reset();
            f = Base();
            GloveWithMagazine(away, 0.0f, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            f.shoulder = true;
            bool held = handmag::Update(f).took;
            f.shoulder = false;
            for (int i = 0; i < frames; ++i) {
                f.gripRoom[0] += kDt;
                held = held && handmag::Update(f).holding;
            }
            return held;
        };
        // m1: let go of at the hand's own speed over its last three frames, this one's included (carried at 1 m/s, then 4 m/s this frame: 2 m/s), never
        // cancelled; then nothing for 3 s while the gun lies, a fresh squeeze over the shoulder included.
        handmag::Frame f;
        bool held = carry(f, 6);
        f.gripRoom[0] += 4.0f * kDt;
        f.dropHeld = true;
        f.gunTracked = false;
        handmag::Result r = handmag::Update(f);
        Check(held && r.letGo && !r.putBack && !r.cancelled && !r.holding && !r.mag && !handmag::Holding(), "m1: a fresh one in the hand, the gun let go of and loose has it: let go of, never cancelled");
        std::snprintf(what, sizeof(what), "m1: ... falling at the hand's own speed (%.3f %.3f %.3f m/s; its last three frames 1, 1 and 4 m/s across)", r.dropVelocity[0], r.dropVelocity[1], r.dropVelocity[2]);
        Check(std::fabs(r.dropVelocity[0] - 2.0f) < 1e-3f && std::fabs(r.dropVelocity[1]) < 1e-3f && std::fabs(r.dropVelocity[2]) < 1e-3f, what);
        bool quiet = true;
        for (int i = 0; i < 216; ++i) {
            f.gripRoom[0] += kDt;
            f.squeeze = i == 100 ? 0.0f : 1.0f;  // opened, and squeezed again over the shoulder
            f.shoulder = i > 100;
            const handmag::Result q = handmag::Update(f);
            quiet = quiet && !q.letGo && !q.putBack && !q.cancelled && !q.mag && !q.holding && !q.took && !q.grabbed && !q.seated && !q.leverTaken && *q.note == '\0';
        }
        Check(quiet && !handmag::Holding(), "m1: then 3 s with the gun lying: nothing more, nothing taken (a fresh squeeze over the shoulder included)");
        // The gun back in a hand with that squeeze still held and the hand now on the seated magazine: it was spent while the gun lay (the shoulder's
        // "reached" came and went), so it takes nothing.
        const float onSeated[3] = {0.050f, -0.088f, 0.391f};
        GloveAt(onSeated, false, f.glove);
        f.shoulder = false;
        f.dropHeld = false;
        f.gunTracked = true;
        r = handmag::Update(f);
        Check(!r.grabbed && !r.took && !handmag::Holding(), "m1: ... the gun back in a hand, that squeeze still held, the hand on the seated one: spent while the gun lay, nothing taken");
        // With the release frame between (the gun not seen yet, loose not had it a frame): held through it, then let go of, never cancelled.
        held = carry(f, 6);
        f.gunTracked = false;
        f.gripRoom[0] += kDt;
        const handmag::Result release = handmag::Update(f);
        f.dropHeld = true;
        f.gripRoom[0] += kDt;
        r = handmag::Update(f);
        Check(held && release.holding && !release.letGo && !release.cancelled && r.letGo && !r.cancelled && finite3(r.dropVelocity), "m1: with the release frame between: held through it, then let go of, never cancelled");
        // At the shoulder: back there.
        held = carry(f, 3);
        f.atShoulder = true;
        f.dropHeld = true;
        f.gunTracked = false;
        r = handmag::Update(f);
        Check(held && r.putBack && !r.letGo && !r.cancelled && !handmag::Holding(), "m1: the hand at the shoulder: put back there, never cancelled");
        // The hand not seen that frame: let go of all the same.
        held = carry(f, 3);
        f.left = false;
        f.dropHeld = true;
        f.gunTracked = false;
        r = handmag::Update(f);
        Check(held && r.letGo && !r.cancelled && finite3(r.dropVelocity) && !handmag::Holding(), "m1: the hand not seen that frame: let go of all the same, never cancelled");
        // m1b: the frame KeepTheRifle undoes (loose had no room: the gun back in the hand, dropHeld never comes): a frame with the gun not seen, then seen
        // again: held all along, never let go of or cancelled, drawn in the glove's hold again. Undone before handmag hears of it: simply held.
        held = carry(f, 3);
        f.gunTracked = false;
        const handmag::Result undone = handmag::Update(f);
        f.gunTracked = true;
        r = handmag::Update(f);
        float hold[12], want[12];
        handmag::HoldFor(kGun, hold);
        Compose(f.glove, hold, want);
        float most = 0.0f;
        for (int i = 0; i < 12; ++i)
            most = std::max(most, std::fabs(r.magPose[i] - want[i]));
        Check(held && undone.holding && !undone.letGo && !undone.cancelled && r.holding && r.mag && !r.letGo && !r.cancelled && most < 1e-5f,
              "m1b: the release undone (the gun not seen a frame, then back in the hand): held all along, drawn in the hand again");
        bool same = true;
        for (int i = 0; i < 10; ++i) {
            r = handmag::Update(f);
            same = same && r.holding && r.mag && !r.letGo && !r.cancelled && !r.putBack;
        }
        Check(same, "m1b: ... undone within the frame (the gun seen all along): just held");

        // m2: the seated one taken and rocking out: it stays in (no pull out, nothing cancelled, the gun's own drawn again), the glove straight back at the hand
        // (the gun not seen); the hand going on down takes nothing out. With the gun seen that frame, the glove eases off it instead.
        for (int seen = 0; seen < 2; ++seen) {
            Reset();
            const float at[3] = {0.050f, -0.088f, 0.391f};
            f = Base();
            GloveAt(at, false, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            const bool grabbed = handmag::Update(f).grabbed;
            bool rocking = false;
            for (int i = 1; i <= 5; ++i) {
                const float down[3] = {at[0], at[1] - 0.004f * i, at[2]};
                GloveAt(down, false, f.glove);
                const handmag::Result q = handmag::Update(f);
                rocking = q.hideSeated && q.mag && !q.pulledOut;
            }
            f.dropHeld = true;
            f.gunTracked = seen == 1;
            r = handmag::Update(f);
            const bool stays = grabbed && rocking && !r.pulledOut && !r.cancelled && !r.hideSeated && !r.mag && !r.letGo && !r.holding && !handmag::Holding();
            // (Not seen that frame: nothing left to ease from either, should the gun be seen the next.)
            bool stale = false;
            if (seen == 0) {
                f.gunTracked = true;
                stale = handmag::Update(f).gloveBlend > 0.0f;
                f.gunTracked = false;
            }
            bool out = stale;
            for (int i = 6; i < 40; ++i) {
                const float down[3] = {at[0], at[1] - 0.004f * i, at[2]};
                GloveAt(down, false, f.glove);
                const handmag::Result q = handmag::Update(f);
                out = out || q.pulledOut || q.cancelled || q.mag || q.hideSeated || q.grabbed || q.flicked;
            }
            if (seen == 0)
                Check(stays && r.gloveBlend == 0.0f && !out, "m2: the seated one rocking out as the gun's let go of: it stays in, nothing cancelled, the glove back at the hand; the hand on down takes nothing");
            else
                Check(stays && r.gloveBlend > 0.5f && !out, "m2: ... the gun seen that frame: the glove eases off the magazine from where it was drawn");
        }

        // m3: the lever drawn all the way, the gun let go of: let go of, it springs home and chambers a round, nothing cancelled, the fist open. Drawn 2 cm: home
        // without one.
        for (int far = 1; far >= 0; --far) {
            Reset();
            const float at[3] = {-0.075f, 0.09f, 0.54f};
            f = Base();
            GloveAt(at, false, f.glove);
            handmag::Update(f);
            f.trigger = 1.0f;
            const bool taken = handmag::Update(f).leverTaken;
            for (int i = 0; i < (far ? 30 : 6); ++i) {
                const float back[3] = {at[0], at[1], at[2] - 0.004f * i};
                GloveAt(back, false, f.glove);
                r = handmag::Update(f);
            }
            const float drawn = r.leverBack;
            f.dropHeld = true;
            f.gunTracked = false;
            r = handmag::Update(f);
            const bool let = taken && r.leverLet && !r.cancelled && !r.fist && std::fabs(r.leverBack - drawn) < 1e-6f && r.charged == (far == 1) && r.gloveBlend == 0.0f;
            float back = r.leverBack;
            bool falling = true, home = false, again = false, springs = false;
            for (int i = 0; i < 10; ++i) {
                const handmag::Result q = handmag::Update(f);
                if (i == 0)
                    springs = q.leverBack > 0.0f && q.leverBack < drawn;  // (on its way home, not there at once)
                falling = falling && q.leverBack <= back;
                back = q.leverBack;
                home = home || q.leverBack == 0.0f;
                again = again || q.leverLet || q.leverTaken || q.fist || q.cancelled;
            }
            std::snprintf(what, sizeof(what), "m3: the lever drawn %.0f mm as the gun's let go of: let go of, %s, nothing cancelled; it springs home", drawn * 1000.0f,
                          far ? "a round chambered" : "no round");
            Check(let && drawn > 0.01f && springs && falling && home && !again, what);
        }

        // m4: a magazine going home by itself as the gun's let go of: let go of where it's drawn, with no speed of its own (the hand moving), never seated,
        // nothing cancelled. With the gun seen that frame, the glove eases off it instead of jumping back. The hand at the shoulder then: back there.
        for (int seen = 0; seen < 3; ++seen) {
            Reset();
            const float near[3] = {0.0f, -0.12f, 0.0f};
            f = Base();
            f.wellEmpty = true;
            GloveWithMagazine(near, 0.0f, f.glove);
            f.squeeze = 1.0f;
            f.shoulder = true;
            handmag::Update(f);
            f.shoulder = false;
            bool caught = false;
            for (int i = 0; i < 10 && !caught; ++i) {
                f.gripRoom[0] += kDt;
                caught = handmag::Update(f).caught;
            }
            f.gripRoom[0] += kDt;
            f.dropHeld = true;
            f.gunTracked = seen == 1;
            f.atShoulder = seen == 2;
            r = handmag::Update(f);
            bool seated = r.seated;
            for (int i = 0; i < 30; ++i) {
                const handmag::Result q = handmag::Update(f);
                seated = seated || q.seated || q.mag || q.cancelled || q.caught || q.letGo || q.putBack;
            }
            const bool still = r.dropVelocity[0] == 0.0f && r.dropVelocity[1] == 0.0f && r.dropVelocity[2] == 0.0f;
            if (seen == 0)
                Check(caught && r.letGo && !r.putBack && !r.cancelled && still && !seated && r.gloveBlend == 0.0f && !handmag::Holding(), "m4: on its way home as the gun's let go of: let go of, no speed of its own, never seated, nothing cancelled");
            else if (seen == 1)
                Check(caught && r.letGo && !r.cancelled && still && !seated && r.gloveBlend > 0.5f, "m4: ... the gun seen that frame: the glove eases off it");
            else
                Check(caught && r.putBack && !r.letGo && !r.cancelled && !seated && !handmag::Holding(), "m4: ... the hand at the shoulder then: put back there, never seated, nothing cancelled");
        }

        // The M240's lid lifted part way as the gun's let go of: it goes back down by itself, as when let go of; nothing cancelled, the fist open.
        {
            Reset();
            handmag::BeltReset();
            f = BaseOf(kM240, kM240FrontGrip);
            handmag::Update(f);
            float at[3];
            LidAt(0.0f, at);
            GloveAt(at, false, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            const bool taken = handmag::Update(f).lidTaken;
            for (int i = 1; i <= 8; ++i) {
                LidAt(0.03f * i, at);
                GloveAt(at, false, f.glove);
                r = handmag::Update(f);
            }
            const float lifted = r.lid;
            f.dropHeld = true;
            f.gunTracked = false;
            r = handmag::Update(f);
            const bool let = taken && lifted > 0.2f && !r.cancelled && !r.lidUp && !r.fist && !handmag::Holding();
            bool shut = false, up = false;
            for (int i = 0; i < 20; ++i) {
                const handmag::Result q = handmag::Update(f);
                shut = shut || q.lidShut;
                up = up || q.lidUp || q.lidTaken || q.cancelled;
            }
            r = handmag::Update(f);
            std::snprintf(what, sizeof(what), "m3: the M240's lid lifted %.2f rad as the gun's let go of: back down by itself, nothing cancelled", lifted);
            Check(let && shut && !up && r.lid == 0.0f, what);
            handmag::BeltReset();
        }
        // The M240's belt in the hand as the gun's let go of: let go of, it hangs from its box again; brought to the feed with the trigger held, it's never laid.
        {
            const bool hanging = M240BeltHanging(f);
            GloveWithPinch(0.197f, -0.05f, 0.514f, f.glove);
            handmag::Update(f);
            f.trigger = 1.0f;
            const bool taken = handmag::Update(f).beltTaken;
            for (int i = 0; i < 8; ++i) {
                GloveWithPinch(0.22f, 0.06f + 0.01f * i, 0.46f, f.glove);
                r = handmag::Update(f);
            }
            const bool inHand = r.beltDrawn && r.leverFingers == magposes::kBeltPinchFingers;
            f.dropHeld = true;
            f.gunTracked = false;
            r = handmag::Update(f);
            bool asHanging = r.beltDrawn;
            for (int k = 0; k < 5; ++k)
                for (int j = 0; j < 12; ++j)
                    asHanging = asHanging && r.beltBones[k][j] == kBelt.hanging[k][j];
            const bool let = r.beltLet && !r.beltLaid && !r.cancelled && r.leverFingers == nullptr && !handmag::Holding();
            bool laid = false;
            for (int i = 1; i < 40; ++i) {
                const float s = std::min(i / 20.0f, 1.0f);
                GloveWithPinch(0.197f + (0.05f - 0.197f) * s, -0.05f + (0.06f + 0.05f) * s, 0.514f, f.glove);
                const handmag::Result q = handmag::Update(f);
                laid = laid || q.beltLaid || q.beltTaken || !q.beltDrawn || q.cancelled;
            }
            Check(hanging && taken && inHand && let && asHanging && !laid, "m3: the M240's belt in the hand as the gun's let go of: let go of, hanging from its box again, never laid");
            handmag::BeltReset();
        }
    }
    // ---- The AKS-74u and the UMP-45 (Semper Fidelis, measured 2026-11-18) ----
    {
        char what[320];
        // The magazine of this gun moved by this on the gun from its seat, in the view; the glove holding it as its fitted hold has it (by its base while
        // the hand holds it so: a fresh one from the belly on a gun with the base grip, the Saiga 12K's row).
        const auto gloveWithMag = [](const handmag::Gun& gun, float x, float y, float z, float* glove) {
            const float off[12] = {1, 0, 0, x, 0, 1, 0, y, 0, 0, 1, z};
            float inView[12];
            Compose(kGunPose, off, inView);
            handmag::GloveFor(gun, inView, glove, 0, handmag::BaseHeld());
        };
        // A drawn magazine's place on the gun from its seat, and how far it leans from upright there.
        const auto onGun = [](const handmag::Result& r, float* rel, float& lean) {
            float yy = 0.0f;
            for (int k = 0; k < 3; ++k)
                yy += kGunPose[k * 4 + 1] * r.magPose[k * 4 + 1];
            const float d[3] = {r.magPose[3] - kGunPose[3], r.magPose[7] - kGunPose[7], r.magPose[11] - kGunPose[11]};
            for (int a = 0; a < 3; ++a)
                rel[a] = kGunPose[a] * d[0] + kGunPose[4 + a] * d[1] + kGunPose[8 + a] * d[2];
            lean = std::acos(std::clamp(yy, -1.0f, 1.0f));
        };
        // The seated one by the hand: taken as its hold has the hand on it, drawn down 3 mm a frame.
        struct Pull {
            bool grabbed = false, out = false, straight = true, rocked = false;
            float freeAt = 0.0f;
        };
        const auto pull = [&](const handmag::Gun& gun, const float* front) {
            Reset();
            handmag::Frame f = BaseOf(gun, front);
            handmag::Update(f);  // the change of gun
            gloveWithMag(gun, 0.0f, 0.0f, 0.0f, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            Pull p;
            p.grabbed = handmag::Update(f).grabbed;
            for (int i = 1; i < 60 && !p.out; ++i) {
                gloveWithMag(gun, 0.0f, -0.003f * i, 0.0f, f.glove);
                const handmag::Result r = handmag::Update(f);
                p.out = r.pulledOut;
                if (p.out)
                    p.freeAt = 0.003f * i;
                else if (r.mag) {
                    float rel[3], lean = 0.0f;
                    onGun(r, rel, lean);
                    if (std::fabs(rel[0]) > 1e-3f || std::fabs(rel[2]) > 1e-3f || lean > 0.01f)
                        p.straight = false;
                    if (lean > 5.0f * kPi / 180.0f)
                        p.rocked = true;
                }
            }
            return p;
        };
        // A fresh one home by the magnet: taken 25 cm under the well, then held 10 cm under its mouth.
        const auto home = [&](const handmag::Gun& gun, const float* front) {
            Reset();
            handmag::Frame f = BaseOf(gun, front);
            f.wellEmpty = true;
            handmag::Update(f);
            gloveWithMag(gun, 0.0f, -0.25f, 0.0f, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            f.shoulder = true;
            const bool took = handmag::Update(f).took;
            f.shoulder = false;
            for (int i = 0; i < 4; ++i)
                handmag::Update(f);
            gloveWithMag(gun, 0.0f, -0.07f + gun.mouth, 0.0f, f.glove);
            bool seated = false;
            for (int i = 0; i < 40 && !seated; ++i)
                seated = handmag::Update(f).seated;
            return took && seated;
        };
        // A fresh one's front corner swept forward into the seated one's back at this speed, from 12 cm behind it, 6 cm under the well's mouth.
        struct Knock {
            bool flicked = false, touched = false;
        };
        const auto knock = [&](const handmag::Gun& gun, const float* front, float speed) {
            Reset();
            handmag::Frame f = BaseOf(gun, front);
            handmag::Update(f);
            float z = -0.12f - (gun.hook[2] - (gun.noKnock ? gun.paddle[2] : gun.back[1][1]));
            const float y = gun.mouth - 0.06f - (gun.hook[1] - gun.top[1]);
            gloveWithMag(gun, 0.0f, y, z, f.glove);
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
                gloveWithMag(gun, 0.0f, y, z, f.glove);
                const handmag::Result r = handmag::Update(f);
                k.flicked = r.flicked;
                k.touched = k.touched || r.touched;
            }
            return k;
        };
        // The lever by the trigger at its knob, drawn back 4 mm a frame as far as it goes, let go of.
        struct Rack {
            bool taken = false, fingers = false, let = false, charged = false, notched = false, held = false;
            float back = 0.0f;
        };
        const auto rack = [&](const handmag::Gun& gun, const float* front, const float (*fingers)[12]) {
            Reset();
            handmag::Frame f = BaseOf(gun, front);
            handmag::Update(f);
            float turn[12];
            HoldTurn(gun, turn);
            GloveTurned(turn, gun.lever, f.glove);
            handmag::Update(f);
            f.trigger = 1.0f;
            Rack k;
            handmag::Result r = handmag::Update(f);
            k.taken = r.leverTaken;
            r = handmag::Update(f);
            k.fingers = r.fist && r.leverFingers == fingers;
            for (int i = 1; i <= 30; ++i) {
                const float back[3] = {gun.lever[0], gun.lever[1], gun.lever[2] - 0.004f * i};
                GloveTurned(turn, back, f.glove);
                r = handmag::Update(f);
                k.back = r.leverBack;
                k.notched = k.notched || r.notched;
            }
            f.trigger = 0.0f;
            r = handmag::Update(f);
            k.let = r.leverLet, k.charged = r.charged, k.held = r.leverHeld;
            return k;
        };

        // The AKS-74u: an AK.
        Pull p = pull(kAks74u, kAksFrontGrip);
        std::snprintf(what, sizeof(what), "AKS-74u: the seated magazine by the hand: taken %d, rocked off its hook %d, free %.0f mm down (a little over 5 cm)", p.grabbed, p.rocked, p.freeAt * 1000.0f);
        Check(p.grabbed && p.out && p.rocked && p.freeAt >= 0.05f && p.freeAt < 0.07f, what);
        Check(home(kAks74u, kAksFrontGrip), "AKS-74u: a fresh one near the empty well goes home by itself");
        Knock k = knock(kAks74u, kAksFrontGrip, 2.0f);
        Check(k.flicked, "AKS-74u: a fresh one swept into the seated one at 2 m/s knocks it out (the tactical reload)");
        k = knock(kAks74u, kAksFrontGrip, 0.4f);
        Check(!k.flicked && k.touched, "AKS-74u: ... at 0.4 m/s it only touches: the old one stays in");
        Rack c = rack(kAks74u, kAksFrontGrip, magposes::kAks74uLeverFingers);
        std::snprintf(what, sizeof(what), "AKS-74u: its bolt's handle by the trigger: taken %d, the game's own hand on it %d, back %.1f cm (9.4: the bolt's own travel), let go %d, a round chambered %d", c.taken,
                      c.fingers, c.back * 100.0f, c.let, c.charged);
        Check(c.taken && c.fingers && std::fabs(c.back - 0.094f) < 0.002f && c.let && c.charged && !c.notched && !c.held, what);

        // The Saiga 12K (Operation Swordbreaker, measured 2026-11-18): an AK on its own numbers (saiga12krows.h itself): its box magazine rocked off its
        // front edge by the hand, a fresh one home by itself, a fresh one swept into it knocking it out, its bolt's handle on the right drawn its 10 cm.
        const handmag::Gun& saiga = saiga12krows::kMag;
        p = pull(saiga, saiga12krows::kLeftPalm);
        std::snprintf(what, sizeof(what), "Saiga 12K: the seated magazine by the hand: taken %d, rocked off its front edge %d, free %.0f mm down (a little over 5 cm)", p.grabbed, p.rocked,
                      p.freeAt * 1000.0f);
        Check(p.grabbed && p.out && p.rocked && p.freeAt >= 0.05f && p.freeAt < 0.07f, what);
        Check(home(saiga, saiga12krows::kLeftPalm), "Saiga 12K: a fresh one near the empty well goes home by itself");
        k = knock(saiga, saiga12krows::kLeftPalm, 2.0f);
        Check(k.flicked, "Saiga 12K: a fresh one swept into the seated one at 2 m/s knocks it out (the tactical reload)");
        k = knock(saiga, saiga12krows::kLeftPalm, 0.4f);
        Check(!k.flicked && k.touched, "Saiga 12K: ... at 0.4 m/s it only touches: the old one stays in");
        c = rack(saiga, saiga12krows::kLeftPalm, magposes::kSaiga12kLeverFingers);
        std::snprintf(what, sizeof(what), "Saiga 12K: its bolt's handle by the trigger: taken %d, the game's own hand on it %d, back %.1f cm (10.0: the game's own pull), let go %d, a round chambered %d",
                      c.taken, c.fingers, c.back * 100.0f, c.let, c.charged);
        Check(c.taken && c.fingers && std::fabs(c.back - 0.100f) < 0.002f && c.let && c.charged && !c.notched && !c.held, what);

        // The AS Val (Comrades, measured 2026-12-09): the AK family's block on its own numbers (asvalrows.h itself), the AKS-74u's checks: its curved
        // magazine rocked off its hook by the hand, a fresh one home by itself, a fresh one swept into it knocking it out, its bolt handle on the right
        // drawn its 10 cm, the left palm at its own measured rest on the handguard.
        const handmag::Gun& asval = asvalrows::kMag;
        p = pull(asval, asvalrows::kLeftPalm);
        std::snprintf(what, sizeof(what), "AS Val: the seated magazine by the hand: taken %d, rocked off its hook %d, free %.0f mm down (a little over 5 cm)", p.grabbed, p.rocked,
                      p.freeAt * 1000.0f);
        Check(p.grabbed && p.out && p.rocked && p.freeAt >= 0.05f && p.freeAt < 0.07f, what);
        Check(!asval.button && !asval.noKnock && !asval.boltCatch && !asval.straight && asval.rockIn > 0.5f,
              "AS Val: no magazine button (the hand or X held), a fresh one knocks the old one out, no bolt catch, rocked in");
        Check(home(asval, asvalrows::kLeftPalm), "AS Val: a fresh one near the empty well goes home by itself");
        k = knock(asval, asvalrows::kLeftPalm, 2.0f);
        Check(k.flicked, "AS Val: a fresh one swept into the seated one at 2 m/s knocks it out (the Afghan flick)");
        k = knock(asval, asvalrows::kLeftPalm, 0.4f);
        Check(!k.flicked && k.touched, "AS Val: ... at 0.4 m/s it only touches: the old one stays in");
        c = rack(asval, asvalrows::kLeftPalm, magposes::kAsValLeverFingers);
        std::snprintf(what, sizeof(what), "AS Val: its bolt handle by the trigger: taken %d, the game's own hand on it %d, back %.2f cm (9.96: its own empty reload's pull), let go %d, a round chambered %d",
                      c.taken, c.fingers, c.back * 100.0f, c.let, c.charged);
        Check(c.taken && c.fingers && std::fabs(c.back - asvalrows::kHandleTravel) < 0.002f && c.let && c.charged && !c.notched && !c.held, what);

        // The F2000 (Comrades' street, measured 2026-12-09; f2000rows.h itself, the street guns' lane): a bullpup's magazine behind the grip, its button
        // (X drops it), drawn by the hand along its own reload's way out of the stock (handmag::BoxWay: free once its grab point has come the way's
        // free length, the dead pull before it), a fresh one home by itself along its way in, never knocked out by a fresh one (its deep well). Its handle
        // (14.2 cm, past this test's 12 cm rack) is drawn its whole way in tools/f2000test.cpp's B checks.
        const handmag::Gun& f2000 = f2000rows::kMag;
        p = pull(f2000, f2000rows::kLeftPalm);
        std::snprintf(what, sizeof(what), "F2000: the seated magazine by the hand along its own way: taken %d, out %d, free %.0f mm down (its way's free %.0f mm and the dead pull)",
                      p.grabbed, p.out, p.freeAt * 1000.0f, magposes::kF2000WayFree * 1000.0f);
        Check(p.grabbed && p.out && p.freeAt >= magposes::kF2000WayFree && p.freeAt < magposes::kF2000WayFree + 0.02f, what);
        Check(f2000.button && f2000.noKnock && !f2000.boltCatch && f2000.way == &f2000rows::kWay && f2000.hold == magposes::kF2000Hold &&
                  f2000.leverHold == magposes::kF2000LeverHold && f2000.leverUnderHold == magposes::kF2000LeverUnderHold,
              "F2000: its magazine button (X drops it), nothing knocks it out, no bolt catch, its own way, its own fitted holds");
        Check(home(f2000, f2000rows::kLeftPalm), "F2000: a fresh one near the empty well goes home by itself along its way in");
        k = knock(f2000, f2000rows::kLeftPalm, 2.0f);
        Check(!k.flicked, "F2000: a fresh one swept at the seated one at 2 m/s never knocks it out (noKnock: its deep well in the stock)");

        // The SG 553 (Comrades' street, measured 2026-12-09; sg553rows.h itself, the street guns' lane): the AK family's block with a bolt catch, its
        // curved magazine rocked off its hook by the hand, a fresh one home by itself, a fresh one swept into it knocking it out (no button: the Afghan
        // flick), its knob on the right drawn its 8 cm (the mesh's, flagged: the game never moves it), its release slapped in tools/sg553test.cpp's B5.
        const handmag::Gun& sg553 = sg553rows::kMag;
        p = pull(sg553, sg553rows::kLeftPalm);
        std::snprintf(what, sizeof(what), "SG 553: the seated magazine by the hand: taken %d, rocked off its hook %d, free %.0f mm down (a little over 5 cm)", p.grabbed, p.rocked,
                      p.freeAt * 1000.0f);
        Check(p.grabbed && p.out && p.rocked && p.freeAt >= 0.05f && p.freeAt < 0.07f, what);
        Check(!sg553.button && !sg553.noKnock && sg553.boltCatch && !sg553.straight && sg553.rockIn > 0.5f && sg553.kickLever == 0.0f &&
                  sg553.hold == magposes::kSg553Hold && sg553.leverHold == magposes::kSg553LeverHold && sg553.leverUnderHold == magposes::kSg553LeverUnderHold,
              "SG 553: no magazine button (the hand or X held), a fresh one knocks the old one out, a bolt catch (its release), rocked in, no kick of its knob, its own fitted holds");
        Check(home(sg553, sg553rows::kLeftPalm), "SG 553: a fresh one near the empty well goes home by itself");
        k = knock(sg553, sg553rows::kLeftPalm, 2.0f);
        Check(k.flicked, "SG 553: a fresh one swept into the seated one at 2 m/s knocks it out (the Afghan flick)");
        k = knock(sg553, sg553rows::kLeftPalm, 0.4f);
        Check(!k.flicked && k.touched, "SG 553: ... at 0.4 m/s it only touches: the old one stays in");
        c = rack(sg553, sg553rows::kLeftPalm, magposes::kSg553LeverFingers);
        std::snprintf(what, sizeof(what), "SG 553: its knob by the trigger: taken %d, the fitted hand on it %d, back %.1f cm (8.0: the mesh's, flagged), let go %d, a round chambered %d",
                      c.taken, c.fingers, c.back * 100.0f, c.let, c.charged);
        Check(c.taken && c.fingers && std::fabs(c.back - sg553rows::kHandleTravel) < 0.002f && c.let && c.charged && !c.notched, what);

        // The G36C (Comrades' police, measured 2026-12-09; g36crows.h itself, the street guns' lane): its curved magazine rocked off its hook by the hand
        // (no button: the hand or X held the game's reload), a fresh one home by itself, a fresh one swept into it knocking it out; no bolt catch; its
        // folding handle under the carry handle swung out 90 degrees as it's taken and drawn its 10.5 cm (both hands, and the swing's frames, in
        // tools/g36ctest.cpp's B5).
        const handmag::Gun& g36c = g36crows::kMag;
        p = pull(g36c, g36crows::kLeftPalm);
        std::snprintf(what, sizeof(what), "G36C: the seated magazine by the hand: taken %d, rocked off its hook %d, free %.0f mm down (a little over 5 cm)", p.grabbed, p.rocked,
                      p.freeAt * 1000.0f);
        Check(p.grabbed && p.out && p.rocked && p.freeAt >= 0.05f && p.freeAt < 0.07f, what);
        Check(!g36c.button && !g36c.noKnock && !g36c.boltCatch && !g36c.straight && g36c.rockIn > 0.3f && g36c.kickLever == 0.0f && g36c.leverSwing > 1.5f &&
                  g36c.hold == magposes::kG36cHold && g36c.leverHold == magposes::kG36cLeverHold && g36c.leverUnderHold == nullptr,
              "G36C: no magazine button (the hand or X held), a fresh one knocks the old one out, no bolt catch, rocked in, its handle swung out to be drawn, its own fitted holds");
        Check(home(g36c, g36crows::kLeftPalm), "G36C: a fresh one near the empty well goes home by itself");
        k = knock(g36c, g36crows::kLeftPalm, 2.0f);
        Check(k.flicked, "G36C: a fresh one swept into the seated one at 2 m/s knocks it out (the Afghan flick)");
        k = knock(g36c, g36crows::kLeftPalm, 0.4f);
        Check(!k.flicked && k.touched, "G36C: ... at 0.4 m/s it only touches: the old one stays in");
        c = rack(g36c, g36crows::kLeftPalm, magposes::kG36cLeverFingers);
        std::snprintf(what, sizeof(what), "G36C: its folding handle by the trigger: taken %d, the fitted hand on it %d, back %.1f cm (10.5: its own empty reload's draw), let go %d, a round chambered %d",
                      c.taken, c.fingers, c.back * 100.0f, c.let, c.charged);
        Check(c.taken && c.fingers && std::fabs(c.back - g36crows::kHandleTravel) < 0.002f && c.let && c.charged && !c.notched && !c.held, what);

        // The P90 (Comrades' police, measured 2026-12-09; p90rows.h itself, the street guns' lane): its magazine on top, no button (the hand or X held the
        // game's reload), lifted at the rear and slid back off by the hand along its own reload's way (handmag::BoxWay: free once its grab point has come
        // the way's free length, the dead pull before it), a fresh one brought to where its way in starts going home by itself along it, nothing knocking it
        // off the top (noKnock); its knobs drawn their 10.1 cm. (Its way with the magazine turned, both hands, a fresh one swept along the top and each
        // hand's knob: tools/p90test.cpp's B checks.)
        const handmag::Gun& p90 = p90rows::kMag;
        // Its grab point's own move along the way off at this far along it (the rows' blend; the glove carried with it, not turned).
        const auto p90Way = [](float at, float* move) {
            const auto& rows = magposes::kP90WayOff;
            const int n = static_cast<int>(std::size(rows));
            int i = 0;
            while (i + 2 < n && rows[i + 1][0] < at)
                ++i;
            const float span = rows[i + 1][0] - rows[i][0], s = std::clamp(span > 1e-6f ? (at - rows[i][0]) / span : 1.0f, 0.0f, 1.0f);
            for (int k = 0; k < 3; ++k) {
                float ends[2];
                for (int e = 0; e < 2; ++e) {
                    const float* r = rows[i + e] + 1;
                    ends[e] = r[k * 4] * p90rows::kGrab[0] + r[k * 4 + 1] * p90rows::kGrab[1] + r[k * 4 + 2] * p90rows::kGrab[2] + r[k * 4 + 3] - p90rows::kGrab[k];
                }
                move[k] = ends[0] + (ends[1] - ends[0]) * s;
            }
        };
        {
            Reset();
            handmag::Frame f = BaseOf(p90, p90rows::kLeftPalm);
            handmag::Update(f);  // the change of gun
            gloveWithMag(p90, 0.0f, 0.0f, 0.0f, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            const bool grabbed = handmag::Update(f).grabbed;
            bool out = false;
            float freeAt = 0.0f;
            for (int i = 1; i <= 60 && !out; ++i) {
                float move[3];
                p90Way(0.004f * i, move);
                gloveWithMag(p90, move[0], move[1], move[2], f.glove);
                out = handmag::Update(f).pulledOut;
                if (out)
                    freeAt = 0.004f * i;
            }
            std::snprintf(what, sizeof(what), "P90: the seated magazine by the hand along its own way off the top: taken %d, out %d, free %.0f mm along (its way's free %.0f mm and the dead pull)",
                          grabbed, out, freeAt * 1000.0f, magposes::kP90WayFree * 1000.0f);
            Check(grabbed && out && freeAt >= magposes::kP90WayFree && freeAt < magposes::kP90WayFree + 0.02f, what);
        }
        Check(!p90.button && p90.noKnock && !p90.boltCatch && p90.way == &p90rows::kWay && p90.wide && p90.hold == magposes::kP90Hold &&
                  p90.leverHold == magposes::kP90LeverHold && p90.leverUnderHold == nullptr,
              "P90: no magazine button (the hand or X held), nothing knocks it off the top, no bolt catch, its own way, taken anywhere across its top, its own fitted holds");
        {
            // A fresh one from the belly (25 cm under its seat), then held 4 cm over where its way in starts (12 cm behind its seat, a little up).
            Reset();
            handmag::Frame f = BaseOf(p90, p90rows::kLeftPalm);
            f.wellEmpty = true;
            handmag::Update(f);
            gloveWithMag(p90, 0.0f, -0.25f, 0.0f, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            f.shoulder = true;
            const bool took = handmag::Update(f).took;
            f.shoulder = false;
            for (int i = 0; i < 4; ++i)
                handmag::Update(f);
            const float* on = magposes::kP90WayOn[0] + 1;
            gloveWithMag(p90, on[3], on[7] + 0.04f, on[11], f.glove);
            bool seated = false;
            for (int i = 0; i < 60 && !seated; ++i)
                seated = handmag::Update(f).seated;
            Check(took && seated, "P90: a fresh one held over where its way in starts goes home by itself along its way");
        }
        c = rack(p90, p90rows::kLeftPalm, magposes::kP90LeverFingers);
        std::snprintf(what, sizeof(what), "P90: its knobs by the trigger: taken %d, the fitted hand on them %d, back %.1f cm (10.1: its own empty reload's draw), let go %d, a round chambered %d",
                      c.taken, c.fingers, c.back * 100.0f, c.let, c.charged);
        Check(c.taken && c.fingers && std::fabs(c.back - p90rows::kKnobTravel) < 0.002f && c.let && c.charged && !c.notched && !c.held, what);

        // The Mk11: the M16 family's block on its own numbers. Its magazine by the hand: straight down, free once its top is out of its shallow well.
        p = pull(kMk11, kMk11FrontGrip);
        std::snprintf(what, sizeof(what), "Mk11: the seated magazine by the hand: taken %d, straight down the well %d (never rocked %d), free %.0f mm down (its top out of the well: 3.2 cm and the slack)", p.grabbed,
                      p.straight, !p.rocked, p.freeAt * 1000.0f);
        Check(p.grabbed && p.out && p.straight && !p.rocked && p.freeAt >= 0.032f && p.freeAt < 0.05f, what);
        Check(kMk11.button && !kMk11.straight && kMk11.boltCatch && kMk11.rockIn == 0.0f, "Mk11: a magazine button (X drops it), straight in, a bolt catch");
        Check(home(kMk11, kMk11FrontGrip), "Mk11: a fresh one under the empty well goes home by itself");
        k = knock(kMk11, kMk11FrontGrip, 2.0f);
        Check(!k.flicked, "Mk11: a fresh one swept at the seated one at 2 m/s strikes nothing out (a button magazine: X or the hand)");
        c = rack(kMk11, kMk11FrontGrip, magposes::kMk11LeverFingers);
        std::snprintf(what, sizeof(what), "Mk11: its T handle by the trigger: taken %d, the two-finger pull on it %d, back %.1f cm (8), let go %d, a round chambered %d", c.taken, c.fingers,
                      c.back * 100.0f, c.let, c.charged);
        Check(c.taken && c.fingers && std::fabs(c.back - 0.08f) < 0.002f && c.let && c.charged && !c.notched && !c.held, what);
        {
            // The hand's tables on its own places: the fitted hold has the hand's middle within 6 cm of the magazine's middle below the well, and the T handle's hold
            // has it within 12 cm of the handle (the M4A1's own distance from its handle, to the millimetre: the same hand, moved).
            // A hold: the gun's frame into the gloves' bind space; the hand's middle there back on the frame.
            const auto handOn = [](const float* hold, float* out) {
                const float d[3] = {kHandInGlove[0] - hold[3], kHandInGlove[1] - hold[7], kHandInGlove[2] - hold[11]};
                for (int a = 0; a < 3; ++a)
                    out[a] = hold[a] * d[0] + hold[4 + a] * d[1] + hold[8 + a] * d[2];
            };
            float mag[3], onLever[3], onM4[3];
            handOn(magposes::kMk11Hold, mag);
            const float toGrab = std::sqrt((mag[0] - kMk11.grab[0]) * (mag[0] - kMk11.grab[0]) + (mag[1] - kMk11.grab[1]) * (mag[1] - kMk11.grab[1]) + (mag[2] - kMk11.grab[2]) * (mag[2] - kMk11.grab[2]));
            handOn(magposes::kMk11LeverHold, onLever);
            handOn(magposes::kM4a1LeverHold, onM4);
            const float mk[3] = {onLever[0] - kMk11.lever[0], onLever[1] - kMk11.lever[1], onLever[2] - kMk11.lever[2]};
            const float m4[3] = {onM4[0] - kM4.lever[0], onM4[1] - kM4.lever[1], onM4[2] - kM4.lever[2]};
            const float apart = std::sqrt((mk[0] - m4[0]) * (mk[0] - m4[0]) + (mk[1] - m4[1]) * (mk[1] - m4[1]) + (mk[2] - m4[2]) * (mk[2] - m4[2]));
            std::snprintf(what, sizeof(what), "Mk11: the fitted hand's middle %.1f cm from the magazine's middle below the well; on the T handle as the M4A1's hand is on its own, %.1f mm apart",
                          toGrab * 100.0f, apart * 1000.0f);
            Check(toGrab < 0.06f && apart < 0.002f, what);
        }

        // The UMP-45: straight down its well by the hand, no button.
        p = pull(kUmp45, kUmpFrontGrip);
        std::snprintf(what, sizeof(what), "UMP-45: the seated magazine by the hand: taken %d, straight down the well %d (never rocked %d), free %.0f mm down (its top out of the well: 5.4 cm and the slack)", p.grabbed,
                      p.straight, !p.rocked, p.freeAt * 1000.0f);
        Check(p.grabbed && p.out && p.straight && !p.rocked && p.freeAt >= 0.054f && p.freeAt < 0.07f, what);
        Check(!kUmp45.button && kUmp45.straight, "UMP-45: no button (X does nothing to it): its magazine comes out by the hand alone");
        Check(home(kUmp45, kUmpFrontGrip), "UMP-45: a fresh one under the empty well goes home by itself");
        k = knock(kUmp45, kUmpFrontGrip, 2.0f);
        Check(!k.flicked && !k.touched && kUmp45.noKnock, "UMP-45: a fresh one swept at the seated one at 2 m/s strikes nothing out (no knock on this gun: the hand takes it)");
        // Its handle: drawn back and let go of, with no lift: it springs home and chambers, as any lever.
        c = rack(kUmp45, kUmpFrontGrip, magposes::kUmp45LeverFingers);
        std::snprintf(what, sizeof(what), "UMP-45: its handle drawn straight back %.1f cm (8.3) and let go of: home, a round chambered %d, never in its notch %d", c.back * 100.0f, c.charged, !c.notched && !c.held);
        Check(c.taken && c.fingers && std::fabs(c.back - 0.083f) < 0.002f && c.let && c.charged && !c.notched && !c.held, what);
        // A pull that rises as it goes isn't a lift (the review's probes): drawn back 12 cm (past its travel's end) rising 10 and 15 degrees all the way, or taken 4 cm under its knob and
        // drawn back rising to the knob's own height: it chambers, never in its notch. A real lift at the back after such a pull notches it; so does the game's own hand's path (0.5 cm up
        // during the pull, 3.3 cm after it: UMP45_empty_track.txt 547-657 ms).
        struct Rise {
            bool taken = false, notched = false, let = false, charged = false, held = false;
            float liftAt = -1.0f;  // how far the hand had risen at the back when it went in
        };
        const auto rising = [&](float under, float slope, float liftAfter) {
            Reset();
            handmag::Frame g = BaseOf(kUmp45, kUmpFrontGrip);
            handmag::Update(g);
            float turn[12];
            HoldTurn(kUmp45, turn);
            const float from[3] = {kUmp45.lever[0], kUmp45.lever[1] - under, kUmp45.lever[2]};
            GloveTurned(turn, from, g.glove);
            handmag::Update(g);
            g.trigger = 1.0f;
            Rise k;
            k.taken = handmag::Update(g).leverTaken;
            float at[3] = {from[0], from[1], from[2]};
            for (int i = 1; i <= 60 && !k.notched; ++i) {  // 2 mm a frame, 12 cm back
                at[1] = from[1] + 0.002f * i * slope, at[2] = from[2] - 0.002f * i;
                GloveTurned(turn, at, g.glove);
                k.notched = handmag::Update(g).notched;
            }
            const float backY = at[1];
            for (int i = 1; i * 0.002f <= liftAfter + 1e-6f && !k.notched; ++i) {  // then straight up, 2 mm a frame
                at[1] = backY + 0.002f * i;
                GloveTurned(turn, at, g.glove);
                k.notched = handmag::Update(g).notched;
                if (k.notched)
                    k.liftAt = at[1] - backY;
            }
            g.trigger = 0.0f;
            const handmag::Result r = handmag::Update(g);
            k.let = r.leverLet, k.charged = r.charged, k.held = r.leverHeld;
            return k;
        };
        for (float degrees : {10.0f, 15.0f}) {
            const Rise k = rising(0.0f, std::tan(degrees * kPi / 180.0f), 0.0f);
            std::snprintf(what, sizeof(what), "UMP-45: its handle drawn back 12 cm rising %.0f degrees all the way (%.1f cm up) and let go of: a round chambered %d, never in its notch %d", degrees,
                          12.0f * std::tan(degrees * kPi / 180.0f), k.charged, !k.notched && !k.held);
            Check(k.taken && k.let && k.charged && !k.notched && !k.held, what);
        }
        {
            Rise k = rising(0.04f, 0.0f, 0.0f);
            Check(k.taken && k.let && k.charged && !k.notched && !k.held, "UMP-45: its handle taken 4 cm under its knob and drawn straight back: a round chambered, never in its notch");
            k = rising(0.04f, 0.04f / 0.12f, 0.0f);  // (18 degrees)
            Check(k.taken && k.let && k.charged && !k.notched && !k.held, "UMP-45: ... taken 4 cm under its knob, the hand rising to the knob's own height by the end of a 12 cm pull: chambered, never in its notch");
            k = rising(0.0f, std::tan(15.0f * kPi / 180.0f), 0.03f);
            std::snprintf(what, sizeof(what), "UMP-45: drawn back rising 15 degrees, then lifted at the back: into its notch %d, once the hand's %.1f cm up from there (2.0)", k.notched, k.liftAt * 100.0f);
            Check(k.taken && k.notched && k.held && !k.let && std::fabs(k.liftAt - 0.02f) < 0.0021f, what);
            k = rising(0.0f, 0.005f / 0.083f, 0.033f);
            std::snprintf(what, sizeof(what), "UMP-45: the game's own hand's way (0.5 cm up during the pull, 3.3 cm after it): into its notch %d, %.1f cm up at the back", k.notched, k.liftAt * 100.0f);
            Check(k.taken && k.notched && k.held && k.liftAt > 0.0f && k.liftAt <= 0.033f, what);
        }
        // Drawn back and lifted: into its notch, out of the hand, and it stays there.
        handmag::Frame f;
        const bool notched = UmpNotched(f);
        handmag::Result r;
        bool stays = true;
        for (int i = 0; i < 144; ++i) {  // two seconds, the hand away
            r = handmag::Update(f);
            stays = stays && r.leverHeld && !r.knocked && !r.leverLet;
        }
        std::snprintf(what, sizeof(what), "UMP-45: drawn back and lifted, its handle goes into its notch and stays: %d, held 2 s %d, %.2f cm back (6.55), turned %.1f degrees up (51.8)", notched, stays,
                      r.leverBack * 100.0f, r.leverNotch * 180.0f / kPi);
        Check(notched && stays && std::fabs(r.leverBack - 0.0655f) < 1e-4f && std::fabs(r.leverNotch - kUmp45.leverNotch) < 1e-4f, what);
        // A hand lying still by it, or going up past it, doesn't knock it; one coming down on it does: the bolt goes home.
        float turn[12];
        HoldTurn(kUmp45, turn);
        const float beside[3] = {kUmpNotchKnob[0] + 0.03f, kUmpNotchKnob[1] + 0.02f, kUmpNotchKnob[2]};
        GloveTurned(turn, beside, f.glove);
        bool still = true;
        for (int i = 0; i < 20; ++i)
            still = still && !handmag::Update(f).knocked;
        bool upwards = true;
        f.left = false;  // (the hand not seen a frame: brought under the handle with no speed of its own)
        handmag::Update(f);
        f.left = true;
        for (int i = 0; i < 12; ++i) {
            const float rising[3] = {beside[0], kUmpNotchKnob[1] - 0.06f + 0.012f * i, beside[2]};
            GloveTurned(turn, rising, f.glove);
            upwards = upwards && !handmag::Update(f).knocked;
        }
        Check(still && upwards, "UMP-45: in its notch: a hand lying still by it, or going up past it at 0.9 m/s, leaves it there");
        bool knockedDown = false, chambers = false;
        float from = 0.0f;
        for (int i = 0; i < 20 && !knockedDown; ++i) {
            from = 0.15f - 0.012f * i;
            const float falling[3] = {kUmpNotchKnob[0] + 0.01f, kUmpNotchKnob[1] + from, kUmpNotchKnob[2]};
            GloveTurned(turn, falling, f.glove);
            r = handmag::Update(f);
            knockedDown = r.knocked, chambers = r.charged;
        }
        bool home2 = false;
        for (int i = 0; i < 12; ++i) {
            r = handmag::Update(f);
            home2 = !r.leverHeld && r.leverBack < 1e-4f && r.leverNotch < 1e-4f;
        }
        std::snprintf(what, sizeof(what), "UMP-45: a hand coming down on it at 0.9 m/s knocks it out of its notch (%.0f mm above it): %d, a round can chamber %d, the handle home and down again %d", from * 1000.0f,
                      knockedDown, chambers, home2);
        Check(knockedDown && chambers && from < 0.08f && home2, what);
        // The hand that put it there, going straight down past it to the magazine, doesn't knock it out; nor does a hand coming up from under it and down again below it.
        {
            Reset();
            handmag::Frame g = BaseOf(kUmp45, kUmpFrontGrip);
            handmag::Update(g);
            GloveTurned(turn, kUmp45.lever, g.glove);
            handmag::Update(g);
            g.trigger = 1.0f;
            handmag::Update(g);
            bool in = false;
            for (int i = 1; i <= 20; ++i) {
                const float at[3] = {kUmp45.lever[0], kUmp45.lever[1], kUmp45.lever[2] - 0.004f * i};
                GloveTurned(turn, at, g.glove);
                handmag::Update(g);
            }
            float y = kUmp45.lever[1];
            for (int i = 1; i <= 10 && !in; ++i) {
                y = kUmp45.lever[1] + 0.003f * i;
                const float at[3] = {kUmp45.lever[0], y, kUmp45.lever[2] - 0.08f};
                GloveTurned(turn, at, g.glove);
                in = handmag::Update(g).notched;
            }
            g.trigger = 0.0f;
            bool kept = in;
            for (int i = 1; i <= 25; ++i) {  // straight down to the magazine's height at 0.7 m/s
                const float at[3] = {kUmp45.lever[0], y - 0.01f * i, kUmp45.lever[2] - 0.08f};
                GloveTurned(turn, at, g.glove);
                const handmag::Result d = handmag::Update(g);
                kept = kept && d.leverHeld && !d.knocked;
            }
            Check(kept, "UMP-45: the hand that turned it up, going straight down past it to the magazine at 0.7 m/s, leaves it in its notch");
        }
        // A fresh squeeze by it knocks it down too; a lift before it's back far enough puts it in no notch; the game's own reload (or a new life) sends it home.
        bool again = UmpNotched(f);
        GloveTurned(turn, beside, f.glove);
        handmag::Update(f);
        f.squeeze = 1.0f;
        r = handmag::Update(f);
        Check(again && r.knocked && r.spentSqueeze && !r.leverTaken, "UMP-45: in its notch: a fresh squeeze by it knocks it down (and is spent: not the front grip's)");
        Reset();
        f = BaseOf(kUmp45, kUmpFrontGrip);
        handmag::Update(f);
        GloveTurned(turn, kUmp45.lever, f.glove);
        handmag::Update(f);
        f.trigger = 1.0f;
        handmag::Update(f);
        bool early = false;
        for (int i = 1; i <= 12; ++i) {
            const float at[3] = {kUmp45.lever[0], kUmp45.lever[1] + 0.004f * i, kUmp45.lever[2] - 0.004f * i};  // 4.8 cm back, 4.8 cm up: not far enough back
            GloveTurned(turn, at, f.glove);
            early = early || handmag::Update(f).notched;
        }
        f.trigger = 0.0f;
        r = handmag::Update(f);
        Check(!early && r.leverLet && !r.leverHeld, "UMP-45: lifted before it's 7 cm back: no notch, it springs home");
        again = UmpNotched(f);
        handmag::BeltReset();
        r = handmag::Update(f);
        const bool reset = !r.leverHeld;
        again = again && UmpNotched(f);
        f = BaseOf(kGun, kFrontGrip);  // another gun in hand
        GloveTurned(turn, beside, f.glove);
        r = handmag::Update(f);
        handmag::Frame back = BaseOf(kUmp45, kUmpFrontGrip);
        GloveTurned(turn, beside, back.glove);
        const handmag::Result r2 = handmag::Update(back);
        Check(again && reset && !r.leverHeld && r.leverNotch == 0.0f && !r2.leverHeld, "UMP-45: the game's own reload or a new life (BeltReset) sends its handle home; another gun in hand has none of it, nor has it when it comes back");
        // The guns before have no notch and no straight well: nothing of this reaches them.
        c = rack(kGun, kFrontGrip, magposes::kAn94LeverFingers);
        Check(c.taken && c.let && c.charged && !c.notched && !c.held && !kGun.straight && kGun.leverNotch == 0.0f && !kM4.straight && !kKh2002.straight,
              "the guns before: no notch, no straight well: a lever drawn and let go of chambers as it did");
        Reset();
    }
    // ---- m6: the claim (handmag::Claims, for FreeHands): a fresh squeeze of the left that the regrip leaves alone, exactly where Update would take something ----
    {
        char what[200];
        float turn[12], glove[12], palm[3];
        HoldTurn(kKh2002, turn);
        // The KH2002, held by the right's front grip alone: the left on its seated magazine is 9.6 cm from the left's pistol grip, inside the regrip's reach.
        Reset();
        handmag::Frame f = BaseOf(kKh2002, kKhFrontGrip);
        GloveTurned(turn, kKh2002.grab, f.glove);
        handmag::Update(f);  // (fed it, its well in)
        Palm(f.glove, palm);
        Check(handmag::Claims(kKh2002, f.gunPose, f.glove, palm), "m6: the KH2002, the hand's middle at its seated magazine's grab point: claimed");
        float seated[12];
        handmag::GloveFor(kKh2002, kGunPose, seated);
        Palm(seated, palm);
        Check(handmag::Claims(kKh2002, f.gunPose, seated, palm), "m6: ... the hand as its fitted hold has it on the seated one: claimed");
        const float ways[6][3] = {{0.2f, 0.0f, 0.0f}, {-0.2f, 0.0f, 0.0f}, {0.0f, 0.2f, 0.0f}, {0.0f, -0.2f, 0.0f}, {0.0f, 0.0f, 0.2f}, {0.0f, 0.0f, -0.2f}};
        int claimedOff = 0;
        for (const auto& w : ways) {
            const float at[3] = {kKh2002.grab[0] + w[0], kKh2002.grab[1] + w[1], kKh2002.grab[2] + w[2]};
            GloveTurned(turn, at, glove);
            Palm(glove, palm);
            claimedOff += handmag::Claims(kKh2002, f.gunPose, glove, palm) ? 1 : 0;
        }
        Check(claimedOff == 0, "m6: ... 20 cm off it, any of six ways: not claimed");
        GloveTurned(turn, kKhLeftPistolGrip, glove);
        Palm(glove, palm);
        bool atGrip = handmag::Claims(kKh2002, f.gunPose, glove, palm);
        GloveAt(kKhLeftPistolGrip, true, glove);
        Palm(glove, palm);
        atGrip = atGrip || handmag::Claims(kKh2002, f.gunPose, glove, palm);
        Check(!atGrip, "m6: ... the hand's middle at the left's pistol grip, palm on its side or up: not claimed (the regrip's)");
        f.wellEmpty = true;
        handmag::Update(f);
        Palm(f.glove, palm);
        Check(!handmag::Claims(kKh2002, f.gunPose, f.glove, palm), "m6: ... the well empty: not claimed");
        f.wellEmpty = false;
        handmag::Update(f);  // (one in again)
        // A squeeze there: Update takes it, as claimed. While the hand has it the squeeze is the module's, wherever the glove is; let go of, it stays in.
        const bool claimed = handmag::Claims(kKh2002, f.gunPose, f.glove, palm);
        f.squeeze = 1.0f;
        handmag::Result r = handmag::Update(f);
        const float farAway[3] = {kKh2002.grab[0] + 0.3f, kKh2002.grab[1], kKh2002.grab[2]};
        GloveTurned(turn, farAway, glove);
        Palm(glove, palm);
        const bool busy = handmag::Claims(kKh2002, f.gunPose, glove, palm);
        Check(claimed && r.grabbed && busy, "m6: ... a squeeze there: Update takes the seated one; while held the squeeze stays the module's");
        f.squeeze = 0.0f;
        r = handmag::Update(f);
        Check(!r.pulledOut && !handmag::Holding() && !handmag::Claims(kKh2002, f.gunPose, glove, palm), "m6: ... let go of: it stays in, nothing claimed 30 cm off");
        // Only for the gun Update was fed: the AN-94's magazine isn't claimed with the KH2002 fed; fed the AN-94, it is.
        float an94Turn[12], an94Glove[12];
        HoldTurn(kGun, an94Turn);
        GloveTurned(an94Turn, kGun.grab, an94Glove);
        Palm(an94Glove, palm);
        const bool otherGun = handmag::Claims(kGun, kGunPose, an94Glove, palm);
        handmag::Frame a = Base();
        std::memcpy(a.glove, an94Glove, sizeof(a.glove));
        handmag::Update(a);
        const bool fedNow = handmag::Claims(kGun, kGunPose, an94Glove, palm);
        a.gun = nullptr;
        handmag::Update(a);
        const bool noGun = handmag::Claims(kGun, kGunPose, an94Glove, palm);
        Check(!otherGun && fedNow && !noGun, "m6: only for the gun Update was last fed: another gun, or none fed, not claimed");
        // Numbers that aren't: not claimed; no palm given: as with one.
        Reset();
        f = BaseOf(kKh2002, kKhFrontGrip);
        GloveTurned(turn, kKh2002.grab, f.glove);
        handmag::Update(f);
        Palm(f.glove, palm);
        const float nan = std::numeric_limits<float>::quiet_NaN(), inf = std::numeric_limits<float>::infinity();
        float badPose[12], badGlove[12];
        std::memcpy(badPose, f.gunPose, sizeof(badPose));
        std::memcpy(badGlove, f.glove, sizeof(badGlove));
        badPose[5] = nan;
        badGlove[7] = inf;
        const float badPalm[3] = {palm[0], nan, palm[2]};
        Check(handmag::Claims(kKh2002, f.gunPose, f.glove, palm) && handmag::Claims(kKh2002, f.gunPose, f.glove, nullptr) && !handmag::Claims(kKh2002, badPose, f.glove, palm) &&
                  !handmag::Claims(kKh2002, f.gunPose, badGlove, palm) && !handmag::Claims(kKh2002, f.gunPose, f.glove, badPalm) && !handmag::Claims(kKh2002, nullptr, f.glove, palm) &&
                  !handmag::Claims(kKh2002, f.gunPose, nullptr, palm),
              "m6: a pose, glove or palm with a number not finite (or none): not claimed; no palm given: as with one");
        // Pure: a take, a pull out, a let go, a fresh one over the shoulder and its way home, frame for frame the same with Claims asked before every frame.
        const auto run = [&](bool ask, std::vector<handmag::Result>& out) {
            Reset();
            handmag::Frame g = BaseOf(kKh2002, kKhFrontGrip);
            for (int i = 0; i < 72; ++i) {
                const float d = i < 2 ? 0.0f : i < 32 ? 0.004f * (i - 2) : i < 36 ? 0.12f : i < 41 ? 0.3f : std::max(0.3f - 0.01f * (i - 41), 0.1f);
                const float off[12] = {1, 0, 0, 0, 0, 1, 0, -d, 0, 0, 1, 0};
                float inView[12];
                Compose(kGunPose, off, inView);
                handmag::GloveFor(kKh2002, inView, g.glove);
                g.squeeze = (i >= 2 && i < 35) || i >= 40 ? 1.0f : 0.0f;
                g.wellEmpty = i >= 32;
                g.shoulder = i == 40;
                g.gripRoom[1] = -d;
                if (ask) {
                    float p[3];
                    Palm(g.glove, p);
                    (void)handmag::Claims(kKh2002, g.gunPose, g.glove, p);
                    (void)handmag::Claims(kGun, g.gunPose, g.glove, p);
                }
                out.push_back(handmag::Update(g));
            }
        };
        std::vector<handmag::Result> plain, asked;
        run(false, plain);
        run(true, asked);
        int differ = 0, events = 0;
        for (size_t i = 0; i < plain.size(); ++i) {
            const handmag::Result &x = plain[i], &y = asked[i];
            const bool flags = x.mag == y.mag && x.hideSeated == y.hideSeated && x.holding == y.holding && x.grabbed == y.grabbed && x.pulledOut == y.pulledOut &&
                               x.took == y.took && x.caught == y.caught && x.seated == y.seated && x.letGo == y.letGo && x.putBack == y.putBack && x.cancelled == y.cancelled &&
                               x.spentSqueeze == y.spentSqueeze && x.toGrip == y.toGrip;
            const bool numbers = std::memcmp(x.magPose, y.magPose, sizeof(x.magPose)) == 0 && std::memcmp(x.glove, y.glove, sizeof(x.glove)) == 0 &&
                                 x.gloveBlend == y.gloveBlend && std::memcmp(x.dropVelocity, y.dropVelocity, sizeof(x.dropVelocity)) == 0;
            differ += flags && numbers ? 0 : 1;
            events += x.grabbed + x.pulledOut + x.letGo + x.took + x.caught + x.seated;
        }
        std::snprintf(what, sizeof(what), "m6: pure: %zu frames (%d events: taken, out, let go, a fresh one, caught, home) the same with Claims asked every frame: %d differ", plain.size(), events, differ);
        Check(differ == 0 && events == 6, what);
        // Against Update itself: gloves turned every way, the hand's middle anywhere within 15 cm of what can be taken, on four guns (the M240 with its lid
        // shut, its lid up, its belt hanging), the well in and out: claimed exactly where a fresh squeeze of the grip takes something.
        const auto agree = [&](const char* name, const handmag::Gun& gun, const float* front, int m240, int samples, uint32_t seed) {
            Rng g{seed};
            int wrong = 0, takes = 0, tried = 0;
            for (int empty = 0; empty < 2; ++empty)
                for (int n = 0; n < samples; ++n) {
                    handmag::Frame s;
                    bool ready = true;
                    if (m240 == 2)
                        ready = M240LidUp(s);
                    else if (m240 == 3)
                        ready = M240BeltHanging(s);
                    else if (m240 == 4)  // (the UMP-45, its handle in its notch)
                        ready = UmpNotched(s);
                    else {
                        Reset();
                        if (m240 == 1)
                            handmag::BeltReset();
                        s = BaseOf(gun, front);
                    }
                    float centres[6][3];
                    int count = 0;
                    if (m240 == 4)
                        std::memcpy(centres[count++], kUmpNotchKnob, sizeof(centres[0]));
                    std::memcpy(centres[count++], gun.grab, sizeof(centres[0]));
                    std::memcpy(centres[count++], gun.lever, sizeof(centres[0]));
                    std::memcpy(centres[count++], front, sizeof(centres[0]));
                    if (gun.basePlate)  // (the base grip's: its own take reaches round where it has the hand, under the floor plate)
                        std::memcpy(centres[count++], gun.basePlate, sizeof(centres[0]));
                    if (gun.belt) {
                        LidAt(m240 >= 2 ? kBelt.lidOpen : 0.0f, centres[count++]);
                        const float tip[3] = {0.197f, -0.05f, 0.514f};
                        std::memcpy(centres[count++], tip, sizeof(centres[0]));
                    }
                    const float* c = centres[std::min(static_cast<int>(g.Next() * count), count - 1)];
                    float at[3], t[12];
                    for (int i = 0; i < 3; ++i)
                        at[i] = c[i] + (g.Next() * 2.0f - 1.0f) * 0.15f;
                    RandomTurn(g, t);
                    GloveTurned(t, at, s.glove);
                    std::memcpy(s.frontGrip, front, sizeof(s.frontGrip));
                    s.wellEmpty = empty == 1;
                    s.squeeze = 0.0f, s.trigger = 0.0f;
                    s.shoulder = false, s.atShoulder = false;
                    handmag::Update(s);
                    float p[3];
                    Palm(s.glove, p);
                    const bool says = handmag::Claims(gun, s.gunPose, s.glove, p);
                    s.squeeze = 1.0f;
                    const handmag::Result taken = handmag::Update(s);
                    const bool took = TookOnGun(taken);
                    ++tried;
                    takes += took ? 1 : 0;
                    if (!ready || says != took) {
                        if (wrong < 3)
                            std::printf("  %s: the hand at (%.3f %.3f %.3f), the well %s: Claims %d, Update took %d (magazine %d, lever %d, lid %d, belt %d)%s\n", name, at[0], at[1], at[2],
                                        empty ? "empty" : "in", says, took, taken.grabbed, taken.leverTaken, taken.lidTaken, taken.beltTaken, ready ? "" : " (not set up)");
                        ++wrong;
                    }
                }
            std::snprintf(what, sizeof(what), "m6: Claims against Update on the %s: %d gloves, %d of them taking something: %d disagree", name, tried, takes, wrong);
            Check(wrong == 0 && takes * 20 >= tried, what);
        };
        agree("KH2002", kKh2002, kKhFrontGrip, 0, 2000, 11u);
        agree("AN-94", kGun, kFrontGrip, 0, 2000, 12u);
        agree("M4A1", kM4, kM4FrontGrip, 0, 2000, 13u);
        agree("M240, its lid shut", kM240, kM240FrontGrip, 1, 1000, 14u);
        agree("M240, its lid up", kM240, kM240FrontGrip, 2, 400, 15u);
        agree("M240, its belt hanging", kM240, kM240FrontGrip, 3, 400, 16u);
        agree("AKS-74u", kAks74u, kAksFrontGrip, 0, 2000, 17u);
        agree("UMP-45", kUmp45, kUmpFrontGrip, 0, 2000, 18u);
        agree("UMP-45, its handle in its notch", kUmp45, kUmpFrontGrip, 4, 600, 19u);
        agree("Mk11", kMk11, kMk11FrontGrip, 0, 2000, 20u);
        agree("Saiga 12K", saiga12krows::kMag, saiga12krows::kLeftPalm, 0, 2000, 21u);
        agree("AS Val", asvalrows::kMag, asvalrows::kLeftPalm, 0, 2000, 22u);
        agree("F2000", f2000rows::kMag, f2000rows::kLeftPalm, 0, 2000, 23u);
        agree("SG 553", sg553rows::kMag, sg553rows::kLeftPalm, 0, 2000, 24u);
        agree("G36C", g36crows::kMag, g36crows::kLeftPalm, 0, 2000, 25u);
        agree("P90", p90rows::kMag, p90rows::kLeftPalm, 0, 2000, 26u);
        // The guns with the base grip as shipped, on (weapon.txt "magbase 1"; off without the line again since 0.1.23; the guns above ran with it off,
        // handmag's own start, as "magbase 0"): its own take, round where it has the hand under the floor plate, as Claims has it too.
        handmag::SetBaseGrip(true);
        for (const BaseRow& row : kBaseRows) {
            char name[64];
            std::snprintf(name, sizeof(name), "%s with its base grip (magbase 1)", row.name);
            agree(name, *row.gun, row.frontGrip, 0, 1500, 22u + static_cast<uint32_t>(&row - kBaseRows));
        }
        handmag::SetBaseGrip(false);
        handmag::BeltReset();
        Reset();
    }

    // ---- The base grip (the owner, 2026-12-09: the magazine standing on the palm by its floor plate; Gun::baseHold, handmag::SetBaseGrip: on
    // with "magbase 1" in weapon.txt, off without the line again since 0.1.23; handmag's own start off, the checks above with it off; here it's
    // switched on and off as each check says) ----
    {
        char what[1600];
        // The AN-94's row (kGun) with its base tables, as skin.cpp's kAn94Mag has them; kGun itself has none.
        const handmag::Gun an94 = handmag::WithBase(kGun, magposes::kAn94BaseHold, magposes::kAn94BaseFingers, magposes::kAn94BasePlate);
        const auto invert = [](const float* m, float* out) {
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    out[i * 4 + j] = m[j * 4 + i];
            for (int i = 0; i < 3; ++i)
                out[i * 4 + 3] = -(out[i * 4] * m[3] + out[i * 4 + 1] * m[7] + out[i * 4 + 2] * m[11]);
        };
        const auto apply = [](const float* m, const float* p, float* out) {
            for (int i = 0; i < 3; ++i)
                out[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
        };
        const auto most = [](const float* a, const float* b, int n) {
            float d = 0.0f;
            for (int i = 0; i < n; ++i)
                d = std::max(d, std::fabs(a[i] - b[i]));
            return d;
        };
        const auto apart = [](const float* a, const float* b) {
            return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
        };
        float gunInverse[12];
        invert(kGunPose, gunInverse);
        // That side's hand's middle on the gun's frame as a grip holds the seated magazine (the base's or the middle's).
        const auto handAt = [&](const handmag::Gun& gun, int side, bool base, float* out) {
            float hold[12], toGun[12];
            handmag::HoldFor(gun, hold, side, base);
            invert(hold, toGun);
            const float middle[3] = {side == 1 ? -kHandInGlove[0] : kHandInGlove[0], kHandInGlove[1], kHandInGlove[2]};
            apply(toGun, middle, out);
        };
        // That side's glove holding the seated magazine in a grip, moved on the gun by this (the magazine with it).
        const auto gloveHolding = [&](const handmag::Gun& gun, int side, bool base, const float* move, float* glove) {
            const float off[12] = {1, 0, 0, move[0], 0, 1, 0, move[1], 0, 0, 1, move[2]};
            float inView[12];
            Compose(kGunPose, off, inView);
            handmag::GloveFor(gun, inView, glove, side, base);
        };
        // That side's glove turned as a grip has it on the seated magazine, its hand's middle at this place on the gun.
        const auto glovePlaced = [&](const handmag::Gun& gun, int side, bool base, const float* place, float* glove) {
            float at[3];
            handAt(gun, side, base, at);
            const float move[3] = {place[0] - at[0], place[1] - at[1], place[2] - at[2]};
            gloveHolding(gun, side, base, move, glove);
        };
        const float zero[3] = {};
        const auto frame = [&](const handmag::Gun& gun, int side) {
            handmag::Frame f = BaseOf(gun, kFrontGrip);
            f.side = side;
            if (side == 1)
                f.frontGrip[0] = -kFrontGrip[0];
            return f;
        };
        // A frame of one of the twelve with its own front grip (the right's: mirrored).
        const auto frameOf = [&](const BaseRow& row, int side) {
            handmag::Frame f = BaseOf(*row.gun, row.frontGrip);
            f.side = side;
            if (side == 1)
                f.frontGrip[0] = -row.frontGrip[0];
            return f;
        };
        // The seated one squeezed with that glove on this frame: the take's result.
        const auto takeWith = [&](handmag::Frame f, const float* glove) {
            Reset();
            handmag::Update(f);
            std::memcpy(f.glove, glove, sizeof(f.glove));
            handmag::Update(f);
            handmag::Update(f);
            f.squeeze = 1.0f;
            return handmag::Update(f);
        };
        const auto takeSeated = [&](const handmag::Gun& gun, int side, const float* glove) { return takeWith(frame(gun, side), glove); };
        // A fresh one from the belly with that side's hand, the well empty or not.
        const auto takeFresh = [&](const handmag::Gun& gun, int side, bool wellEmpty) {
            Reset();
            handmag::Frame f = frame(gun, side);
            f.wellEmpty = wellEmpty;
            handmag::Update(f);
            const float low[3] = {0.0f, -0.25f, 0.0f};
            gloveHolding(gun, side, false, low, f.glove);
            handmag::Update(f);
            f.squeeze = 1.0f;
            f.shoulder = true;
            return handmag::Update(f);
        };
        // That side's glove turned as the middle grip has it on the seated magazine, its hand's middle t of the way from the middle grip's place to
        // the base grip's (the middle grip slid straight down the magazine, under its plate).
        const auto gloveMiddleTo = [&](const handmag::Gun& gun, int side, float t, float* glove) {
            float middle[3], base[3];
            handAt(gun, side, false, middle);
            handAt(gun, side, true, base);
            const float move[3] = {(base[0] - middle[0]) * t, (base[1] - middle[1]) * t, (base[2] - middle[2]) * t};
            gloveHolding(gun, side, false, move, glove);
        };
        // That side's glove at the base grip's place (its hand's middle where the base grip has it), turned t of the way from the base grip's turn (0)
        // to the middle grip's (1) about the one axis between them: the hand turning from one grip to the other.
        const auto gloveTurning = [&](const handmag::Gun& gun, int side, float t, float* glove) {
            float turns[2][9];
            for (int base = 0; base < 2; ++base) {
                float hold[12];
                handmag::HoldFor(gun, hold, side, base == 1);
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        turns[base][i * 3 + j] = hold[j * 4 + i];  // (the glove's turn on the gun: the hold's, transposed)
            }
            const float* b = turns[1];
            const float* m = turns[0];
            float rel[9];  // (the base grip's turn's transpose times the middle grip's: from the one to the other, in the base grip's glove)
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    rel[i * 3 + j] = b[i] * m[j] + b[3 + i] * m[3 + j] + b[6 + i] * m[6 + j];
            const float angle = std::acos(std::clamp((rel[0] + rel[4] + rel[8] - 1.0f) / 2.0f, -1.0f, 1.0f));
            float axis[3] = {rel[7] - rel[5], rel[2] - rel[6], rel[3] - rel[1]};
            const float length = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
            for (float& v : axis)
                v = length > 1e-9f ? v / length : 0.0f;
            const float c = std::cos(angle * t), sn = std::sin(angle * t), k = 1.0f - c;
            const float step[9] = {c + k * axis[0] * axis[0],           k * axis[0] * axis[1] - sn * axis[2], k * axis[0] * axis[2] + sn * axis[1],
                                   k * axis[1] * axis[0] + sn * axis[2], c + k * axis[1] * axis[1],           k * axis[1] * axis[2] - sn * axis[0],
                                   k * axis[2] * axis[0] - sn * axis[1], k * axis[2] * axis[1] + sn * axis[0], c + k * axis[2] * axis[2]};
            float inGun[12] = {};
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    inGun[i * 4 + j] = b[i * 3] * step[j] + b[i * 3 + 1] * step[3 + j] + b[i * 3 + 2] * step[6 + j];
            float at[3];
            handAt(gun, side, true, at);
            const float hand[3] = {side == 1 ? -kHandInGlove[0] : kHandInGlove[0], kHandInGlove[1], kHandInGlove[2]};
            for (int i = 0; i < 3; ++i)
                inGun[i * 4 + 3] = at[i] - (inGun[i * 4] * hand[0] + inGun[i * 4 + 1] * hand[1] + inGun[i * 4 + 2] * hand[2]);
            Compose(kGunPose, inGun, glove);
        };
        // The glove as hands.cpp draws it from a frame's result (BlendAbout: the turn blended by the result's gloveBlend from the real glove's to the
        // result's, the palm point going straight between where each puts it; the gloves rigid here, nothing else to blend), about that side's palm
        // point (g_leftAnchor as shipped, the right's x negated: handmag's when the frame gives no palm), and the magazine it holds by that grip's table.
        const auto drawnMagazine = [&](const handmag::Gun& gun, int side, bool base, const float* real, const handmag::Result& r, const float* anchor, float* out) {
            float glove[12];
            std::memcpy(glove, real, sizeof(glove));
            if (r.gloveBlend > 0.0f) {
                const auto quat = [](const float* m, float* q) {
                    const float trace = m[0] + m[5] + m[10];
                    if (trace > 0.0f) {
                        const float k = std::sqrt(trace + 1.0f) * 2.0f;
                        q[0] = (m[9] - m[6]) / k, q[1] = (m[2] - m[8]) / k, q[2] = (m[4] - m[1]) / k, q[3] = 0.25f * k;
                    } else if (m[0] > m[5] && m[0] > m[10]) {
                        const float k = std::sqrt(1.0f + m[0] - m[5] - m[10]) * 2.0f;
                        q[0] = 0.25f * k, q[1] = (m[1] + m[4]) / k, q[2] = (m[2] + m[8]) / k, q[3] = (m[9] - m[6]) / k;
                    } else if (m[5] > m[10]) {
                        const float k = std::sqrt(1.0f + m[5] - m[0] - m[10]) * 2.0f;
                        q[0] = (m[1] + m[4]) / k, q[1] = 0.25f * k, q[2] = (m[6] + m[9]) / k, q[3] = (m[2] - m[8]) / k;
                    } else {
                        const float k = std::sqrt(1.0f + m[10] - m[0] - m[5]) * 2.0f;
                        q[0] = (m[2] + m[8]) / k, q[1] = (m[6] + m[9]) / k, q[2] = 0.25f * k, q[3] = (m[4] - m[1]) / k;
                    }
                };
                float qa[4], qb[4], q[4];
                quat(real, qa);
                quat(r.glove, qb);
                if (qa[0] * qb[0] + qa[1] * qb[1] + qa[2] * qb[2] + qa[3] * qb[3] < 0.0f)
                    for (float& v : qb)
                        v = -v;
                for (int i = 0; i < 4; ++i)
                    q[i] = qa[i] + (qb[i] - qa[i]) * r.gloveBlend;
                const float n = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
                const float x = q[0] / n, y = q[1] / n, z = q[2] / n, w = q[3] / n;
                const float turn[9] = {1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w), 2 * (x * y + z * w), 1 - 2 * (x * x + z * z),
                                       2 * (y * z - x * w), 2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)};
                float pa[3], pb[3];
                apply(real, anchor, pa);
                apply(r.glove, anchor, pb);
                for (int i = 0; i < 3; ++i) {
                    for (int j = 0; j < 3; ++j)
                        glove[i * 4 + j] = turn[i * 3 + j];
                    glove[i * 4 + 3] = pa[i] + (pb[i] - pa[i]) * r.gloveBlend - (turn[i * 3] * anchor[0] + turn[i * 3 + 1] * anchor[1] + turn[i * 3 + 2] * anchor[2]);
                }
            }
            float hold[12];
            handmag::HoldFor(gun, hold, side, base);
            Compose(glove, hold, out);
        };
        // That side's palm point (hands.cpp's g_leftAnchor as shipped; the right's x negated).
        const auto palmPoint = [](int side, float* out) {
            out[0] = side == 1 ? -0.502f : 0.502f, out[1] = 1.146f, out[2] = 0.144f;
        };
        // A whole pull from that glove: the hand there, the squeeze, drawn down 4 mm a frame on the gun till it's out (40 at most), carried off five
        // frames, let go of; every frame's result. off: out of the gun, how far its pose is from the glove's as that grip's table has it (base: the
        // base grip's), the glove as it's drawn (by its base it eases into the hand with the glove, the review of 46d93e4: drawnMagazine; by its
        // middle the real glove, as it always was). inHand: by its base, from the frame the glove's back on the hand, how far from the real glove's.
        const auto wholePull = [&](const BaseRow& row, int side, const float* start, bool base, float* off, float* inHand = nullptr) {
            std::vector<handmag::Result> frames;
            Reset();
            handmag::Frame f = frameOf(row, side);
            frames.push_back(handmag::Update(f));
            std::memcpy(f.glove, start, sizeof(f.glove));
            frames.push_back(handmag::Update(f));
            frames.push_back(handmag::Update(f));
            f.squeeze = 1.0f;
            frames.push_back(handmag::Update(f));
            float hold[12], startOnGun[12];
            handmag::HoldFor(*row.gun, hold, side, base);
            Compose(gunInverse, start, startOnGun);
            // (The start glove moved on the gun's frame by this.)
            const auto moved = [&](const float* move) {
                float on[12];
                std::memcpy(on, startOnGun, sizeof(on));
                for (int i = 0; i < 3; ++i)
                    on[i * 4 + 3] += move[i];
                Compose(kGunPose, on, f.glove);
            };
            bool out = false;
            for (int i = 1; i <= 40 && !out; ++i) {
                const float down[3] = {0.0f, -0.004f * i, 0.0f};
                moved(down);
                frames.push_back(handmag::Update(f));
                out = frames.back().pulledOut;
            }
            float anchor[3];
            palmPoint(side, anchor);
            for (int i = 0; i < 5; ++i) {
                const float away[3] = {0.0f, -0.25f, 0.05f};
                moved(away);
                frames.push_back(handmag::Update(f));
                float expect[12];
                if (out && off) {
                    if (base)
                        drawnMagazine(*row.gun, side, true, f.glove, frames.back(), anchor, expect);
                    else
                        Compose(f.glove, hold, expect);
                    *off = std::max(*off, most(frames.back().magPose, expect, 12));
                }
                if (out && inHand && base && frames.back().gloveBlend == 0.0f) {
                    Compose(f.glove, hold, expect);
                    *inHand = std::max(*inHand, most(frames.back().magPose, expect, 12));
                }
            }
            f.squeeze = 0.0f;
            frames.push_back(handmag::Update(f));
            frames.push_back(handmag::Update(f));
            return frames;
        };
        // A take or a pull with magbase on against the same with it off, the share the take reads and its measures apart (-1 with magbase 0: read only
        // with the grip on).
        const auto asOff = [&](const handmag::Result& on, const handmag::Result& off) {
            handmag::Result o = off;
            if (on.grabbed && off.grabbed && off.baseShare == -1.0f)
                o.baseShare = on.baseShare, o.basePalmOff = on.basePalmOff, o.baseHeadingOff = on.baseHeadingOff, o.baseApart = on.baseApart;
            return SameResult(on, o);
        };

        // g1: off
        // g1: off ("magbase 0"), a gun with its base tables does exactly what it did before them, and on, a gun with none does too: every frame's
        // result the same, field by field, through a scripted run (the seated one taken by its middle and pulled out, let go of; a squeeze with the hand
        // round the base, by the base grip's own turn and by the middle's there; a fresh one at the belly brought under the empty well, home by itself;
        // the old one swept out): the AN-94, the KH2002 and the Mk11.
        {
            struct Run {
                std::vector<handmag::Result> frames;
            };
            const auto script = [&](const handmag::Gun& gun, const handmag::Gun& withBase) {
                Run run;
                Reset();
                const auto step = [&](handmag::Frame& f) { run.frames.push_back(handmag::Update(f)); };
                handmag::Frame f = BaseOf(gun, kFrontGrip);
                step(f);
                // By the middle, pulled out, let go of.
                gloveHolding(gun, 0, false, zero, f.glove);
                step(f);
                f.squeeze = 1.0f;
                step(f);
                for (int i = 1; i <= 30; ++i) {
                    const float down[3] = {0.0f, -0.004f * i, 0.0f};
                    gloveHolding(gun, 0, false, down, f.glove);
                    step(f);
                }
                f.squeeze = 0.0f;
                f.wellEmpty = true;
                step(f);
                // The hand round the base: the base grip's own turn, then the middle's turn there.
                for (int turn = 0; turn < 2; ++turn) {
                    float mc[3], mb[3];
                    handAt(withBase, 0, false, mc);
                    handAt(withBase, 0, true, mb);
                    const float move[3] = {mb[0] - mc[0], mb[1] - mc[1], mb[2] - mc[2]};
                    if (turn == 0)
                        handmag::GloveFor(withBase, kGunPose, f.glove, 0, true);
                    else
                        gloveHolding(gun, 0, false, move, f.glove);
                    f.wellEmpty = false;
                    step(f);
                    f.squeeze = 1.0f;
                    step(f);
                    step(f);
                    f.squeeze = 0.0f;
                    step(f);
                }
                // A fresh one at the belly, under the empty well: home.
                f.wellEmpty = true;
                const float low[3] = {0.0f, -0.25f, 0.0f};
                gloveHolding(gun, 0, false, low, f.glove);
                step(f);
                f.squeeze = 1.0f;
                f.shoulder = true;
                step(f);
                f.shoulder = false;
                const float under[3] = {0.0f, gun.mouth - 0.04f, 0.0f};
                gloveHolding(gun, 0, false, under, f.glove);
                for (int i = 0; i < 40; ++i)
                    step(f);
                f.squeeze = 0.0f;
                f.wellEmpty = false;
                step(f);
                return run;
            };
            const auto same = [&](const Run& a, const Run& b, std::string& where) {
                if (a.frames.size() != b.frames.size()) {
                    where = "a different number of frames";
                    return false;
                }
                for (size_t i = 0; i < a.frames.size(); ++i) {
                    const handmag::Result& x = a.frames[i];
                    const handmag::Result& y = b.frames[i];
                    const bool equal = x.mag == y.mag && std::memcmp(x.magPose, y.magPose, sizeof(x.magPose)) == 0 && x.hideSeated == y.hideSeated &&
                                       std::memcmp(x.glove, y.glove, sizeof(x.glove)) == 0 && x.gloveBlend == y.gloveBlend && x.holding == y.holding &&
                                       x.took == y.took && x.grabbed == y.grabbed && x.toGrip == y.toGrip && x.pulledOut == y.pulledOut && x.caught == y.caught &&
                                       x.seated == y.seated && x.letGo == y.letGo && x.cancelled == y.cancelled && x.flicked == y.flicked && x.touched == y.touched &&
                                       x.spentSqueeze == y.spentSqueeze && x.leftForGrip == y.leftForGrip && x.note == y.note && x.byBase == y.byBase &&
                                       x.baseShare == y.baseShare && x.basePalmOff == y.basePalmOff && x.baseHeadingOff == y.baseHeadingOff &&
                                       x.baseApart == y.baseApart && x.palmUp == y.palmUp && std::memcmp(x.squeezeFrom, y.squeezeFrom, sizeof(x.squeezeFrom)) == 0 &&
                                       std::memcmp(x.dropVelocity, y.dropVelocity, sizeof(x.dropVelocity)) == 0;
                    if (!equal) {
                        where = "frame " + std::to_string(i);
                        return false;
                    }
                }
                return true;
            };
            struct Pair {
                const char* name;
                const handmag::Gun* without;
                handmag::Gun with;
            } const pairs[] = {
                {"AN-94", &kGun, an94},
                {"KH2002", &kKh2002, handmag::WithBase(kKh2002, magposes::kKh2002BaseHold, magposes::kKh2002BaseFingers, magposes::kKh2002BasePlate)},
                {"Mk11", &kMk11, handmag::WithBase(kMk11, magposes::kMk11BaseHold, magposes::kMk11BaseFingers, magposes::kMk11BasePlate)},
            };
            for (const Pair& p : pairs) {
                handmag::SetBaseGrip(false);
                const Run offWith = script(p.with, p.with), offWithout = script(*p.without, p.with);
                handmag::SetBaseGrip(true);
                const Run onWithout = script(*p.without, p.with);
                std::string where1 = "", where2 = "";
                const bool sameOff = same(offWith, offWithout, where1), sameOn = same(onWithout, offWithout, where2);
                int took = 0, seated = 0, out = 0;
                for (const handmag::Result& r : offWith.frames)
                    took += r.took, seated += r.seated, out += r.pulledOut;
                std::snprintf(what, sizeof(what), "g1: the %s: magbase 0 with its base tables, frame by frame as without them: %s%s; magbase on with none, as off: %s%s (%d frames: %d pulled out, %d taken at the belly, %d home)",
                              p.name, sameOff ? "the same" : "DIFFERENT at ", where1.c_str(), sameOn ? "the same" : "DIFFERENT at ", where2.c_str(), static_cast<int>(offWith.frames.size()), out,
                              took, seated);
                Check(sameOff && sameOn && out == 1 && took == 1 && seated == 1, what);
            }
            // g12: the base grip on ("magbase 1"; on by default in 0.1.22 only): a gun whose row has no base table holds its magazines exactly as
            // with the grip off. The rows skin.cpp ships with none: the SCAR-H's, the Comrades street guns' (each the mod's only with its word), the
            // belt boxes' (the M240's as this test has it). Never offered it, with the grip on: BaseFromBelly and BaseOnPull false, BaseShare -1 at the
            // middle grip's own turn and at a palm up under the magazine, BaseTakes false there; and g1's scripted run (the seated one taken and
            // pulled out, let go of, squeezes round its bottom, a fresh one from the belly brought under the empty well) every frame the same with
            // the grip on as off, field by field. (The M416's magazine is pouch.cpp's, the pistols', the shells' and the launchers' rounds their own
            // modules': none of them is handmag's. The AS Val with "asval 0" is the game's own, no row of the mod's.)
            {
                struct Plain {
                    const char* name;
                    const handmag::Gun* gun;
                } const plain[] = {
                    {"SCAR-H", &scarhrows::kMag}, {"F2000", &f2000rows::kMag}, {"SG 553", &sg553rows::kMag}, {"MP7", &mp7rows::kMag},
                    {"G36C", &g36crows::kMag},    {"P90", &p90rows::kMag},     {"M249", &m249rows::kMag},   {"PKP", &pkprows::kMag},
                    {"M240", &kM240},
                };
                for (const Plain& p : plain) {
                    handmag::SetBaseGrip(true);
                    float middle[12], palmUp[12];
                    gloveHolding(*p.gun, 0, false, zero, middle);
                    const float under[3] = {p.gun->grab[0], p.gun->grab[1] - 0.05f, p.gun->grab[2]};
                    GloveAt(under, true, palmUp);
                    // (A share of 1 and a hand right at its place: BaseTakes still says no without a base table.)
                    const bool notOffered = p.gun->baseHold == nullptr && !handmag::BaseFromBelly(*p.gun) && !handmag::BaseOnPull(*p.gun) &&
                                            handmag::BaseShare(*p.gun, gunInverse, middle, 0) == -1.0f && handmag::BaseShare(*p.gun, gunInverse, palmUp, 0) == -1.0f &&
                                            handmag::BaseShare(*p.gun, gunInverse, palmUp, 1) == -1.0f && !handmag::BaseTakes(*p.gun, under, 1.0f, 0, nullptr) &&
                                            !handmag::BaseTakes(*p.gun, p.gun->grab, 1.0f, 1, nullptr);
                    handmag::BeltReset();  // (each run from the same start: a belt box's lid shut and its belt laid)
                    const Run on = script(*p.gun, *p.gun);
                    handmag::SetBaseGrip(false);
                    handmag::BeltReset();
                    const Run off = script(*p.gun, *p.gun);
                    std::string where = "";
                    const bool sameOn = same(on, off, where);
                    int took = 0, grabbed = 0, out = 0, seated = 0, byBase = 0;
                    for (const handmag::Result& r : off.frames)
                        took += r.took, grabbed += r.grabbed, out += r.pulledOut, seated += r.seated;
                    for (const handmag::Result& r : on.frames)
                        byBase += r.byBase;
                    std::snprintf(what, sizeof(what), "g12: the %s (no base table): never offered the base grip with it on %d; magbase on, as off: %s%s (%d frames: %d taken at the belly, %d takes of the seated one, %d pulled out, %d home; by its base %d)",
                                  p.name, notOffered, sameOn ? "the same" : "DIFFERENT at ", where.c_str(), static_cast<int>(off.frames.size()), took, grabbed, out, seated, byBase);
                    Check(notOffered && sameOn && took == 1 && byBase == 0, what);
                }
                // (Left as g1 leaves it for the checks below: the grip on, the split as shipped.)
                handmag::BeltReset();
                Reset();
                handmag::SetBaseGrip(true);
            }
        }

        // g2: a fresh one from the belly, either hand: by its base (byBase, baseShare -1, BaseHeld), the magazine in the glove as the base table has it
        // (the right's the left's mirrored about the magazine's middle), the base grip's fingers the hand's table (EaseFingers as hands.cpp feeds it).
        for (int side = 0; side < 2; ++side) {
            const handmag::Result r = takeFresh(an94, side, true);
            float hold[12], expect[12], mirrored[12];
            handmag::HoldFor(an94, hold, side, true);
            handmag::MirrorHold(magposes::kAn94BaseHold, handmag::PartMiddle(an94), mirrored);
            handmag::Frame f = frame(an94, side);
            const float low[3] = {0.0f, -0.25f, 0.0f};
            gloveHolding(an94, side, false, low, f.glove);
            Compose(f.glove, hold, expect);
            handmag::FittedFingers h;
            handmag::EaseFingers(h, r, true, r.byBase && an94.baseFingers ? an94.baseFingers : an94.fingers, nullptr);
            const float off = most(r.magPose, expect, 12), mirror = side == 1 ? most(hold, mirrored, 12) : 0.0f;
            std::snprintf(what, sizeof(what), "g2: a fresh one from the belly by the %s hand: taken %d, by its base %d (share %.0f), held so %d; in the glove as the base table has it, off by %.1e%s; the fingers' table the base grip's %d",
                          side ? "right" : "left", r.took, r.byBase, r.baseShare, handmag::BaseHeld(), off, side ? (std::string(", the hold the left's mirrored, off by ") + std::to_string(mirror)).c_str() : "",
                          h.table == magposes::kAn94BaseFingers);
            Check(r.took && r.byBase && r.baseShare == -1.0f && handmag::BaseHeld() && off < 1e-5f && mirror < 1e-6f && h.table == magposes::kAn94BaseFingers, what);
        }

        // g3: the seated one taken by the grip the hand is turned as (the owner, 2026-12-09 evening: the base grip the magazine standing on the palm;
        // handmag::BaseShare measures the hand's turn against the base grip's, BaseTakes wants it at or past the split and the hand's middle within 6 cm
        // of where the base grip has it), each of the thirteen guns as shipped, either hand:
        //   own      the middle grip's own place and turn: by its middle, its share under the split by 0.15 or more (0 on every gun as fitted)
        //   slid     the middle grip's turn slid straight down from its own place to where the base grip has the hand (11 steps): never by its base,
        //            the share its own all the way, every take as with magbase 0 (taken just where it was, by its middle) but for the share it reads
        //   turning  at the base grip's place, the hand turned from the base grip's turn to the middle grip's about the one axis between them (11
        //            steps): the share 1 at the start, never rising as it turns, 0 at the end; by its base just where it's at or past the split, every
        //            one of those taken, the take's share BaseShare's own measure of the glove
        //   base     the base grip's own place and turn: by its base, the share 1
        //   raised   the base grip's turn with the hand's middle where the middle grip has it: by its base only within 6 cm of the base grip's place
        //            (else as with magbase 0)
        for (const BaseRow& row : kBaseRows) {
            const handmag::Gun& gun = *row.gun;
            for (int side = 0; side < 2; ++side) {
                const auto offTake = [&](const float* g) {
                    handmag::SetBaseGrip(false);
                    const handmag::Result off = takeWith(frameOf(row, side), g);
                    handmag::SetBaseGrip(true);
                    return off;
                };
                float glove[12];
                gloveHolding(gun, side, false, zero, glove);
                const handmag::Result own = takeWith(frameOf(row, side), glove);
                const float ownShare = handmag::BaseShare(gun, gunInverse, glove, side);
                const bool ownRight = own.grabbed && !own.byBase && ownShare >= 0.0f && ownShare <= 0.5f - 0.15f && std::fabs(own.baseShare - ownShare) < 1e-5f;
                int slidTaken = 0, slidByBase = 0, slidAsOff = 0, slidShare = 0;
                for (int k = 0; k <= 10; ++k) {
                    gloveMiddleTo(gun, side, 0.1f * k, glove);
                    const handmag::Result r = takeWith(frameOf(row, side), glove);
                    slidTaken += r.grabbed;
                    slidByBase += r.byBase;
                    slidAsOff += asOff(r, offTake(glove));
                    slidShare += std::fabs(handmag::BaseShare(gun, gunInverse, glove, side) - ownShare) <= 1e-4f;
                }
                bool fell = true, splitRight = true, allTaken = true, shareRead = true;
                float startShare = -1.0f, endShare = -1.0f, last = 2.0f;
                int turnBase = 0;
                for (int k = 0; k <= 10; ++k) {
                    gloveTurning(gun, side, 0.1f * k, glove);
                    const float share = handmag::BaseShare(gun, gunInverse, glove, side);
                    const handmag::Result r = takeWith(frameOf(row, side), glove);
                    if (k == 0)
                        startShare = share;
                    endShare = share;
                    fell = fell && share <= last + 1e-4f;
                    last = share;
                    if (share >= 0.5f)
                        allTaken = allTaken && r.grabbed;
                    if (r.grabbed) {
                        splitRight = splitRight && r.byBase == (share >= 0.5f);
                        shareRead = shareRead && std::fabs(r.baseShare - share) < 1e-5f;
                    }
                    turnBase += r.byBase;
                }
                gloveHolding(gun, side, true, zero, glove);
                const handmag::Result base = takeWith(frameOf(row, side), glove);
                float middleHand[3], baseHand[3];
                handAt(gun, side, false, middleHand);
                handAt(gun, side, true, baseHand);
                const float rise[3] = {middleHand[0] - baseHand[0], middleHand[1] - baseHand[1], middleHand[2] - baseHand[2]};
                gloveHolding(gun, side, true, rise, glove);
                const handmag::Result raised = takeWith(frameOf(row, side), glove);
                const float risen = apart(middleHand, baseHand);
                const bool raisedRight = risen <= 0.06f ? raised.grabbed && raised.byBase : !raised.byBase && asOff(raised, offTake(glove));
                std::snprintf(what, sizeof(what),
                              "g3: the %s, the %s hand: the middle grip's own place taken %d by its %s (the share %.2f); its turn slid down to the base grip's place: taken %d of 11, by its base %d, as with magbase 0 %d, its share all the way %d; at the base grip's place turned to the middle grip's turn: the share %.2f to %.2f, never rising %d, by its base %d of 11, just at or past the split %d, all those taken %d, the share read as measured %d; the base grip's own place taken %d by its %s (%.2f); its turn where the middle grip has the hand (%.1f cm off) taken %d by its %s, as it should be %d",
                              row.name, side ? "right" : "left", own.grabbed, own.byBase ? "base" : "middle", ownShare, slidTaken, slidByBase, slidAsOff, slidShare, startShare,
                              endShare, fell, turnBase, splitRight, allTaken, shareRead, base.grabbed, base.byBase ? "base" : "middle", base.baseShare, risen * 100.0f,
                              raised.grabbed, raised.byBase ? "base" : "middle", raisedRight);
                Check(ownRight && slidByBase == 0 && slidAsOff == 11 && slidShare == 11 && startShare >= 0.999f && endShare <= 0.001f && fell && splitRight && allTaken &&
                          shareRead && turnBase >= 1 && base.grabbed && base.byBase && base.baseShare >= 0.999f && raisedRight,
                      what);

                // g3c: whole pulls just either side of the split, the hand at the base grip's place turned toward the middle grip's (in hundredths of
                // the way): the last turn by its base and the first past it, each taken, drawn down till it's out and carried off. What's drawn is one
                // grip or the other, never between: every frame by the grip it was taken by, and out of the gun the magazine in the glove exactly as
                // that grip's table has it (the first past the split by its middle, or not taken where the middle grip's own measure doesn't reach): by
                // its base the glove as drawn, easing back to the hand (the review of 46d93e4), then the real one; by its middle the real one, as before.
                int lastBase = -1;
                for (int k = 0; k <= 100; ++k) {
                    gloveTurning(gun, side, 0.01f * k, glove);
                    if (handmag::BaseShare(gun, gunInverse, glove, side) < 0.5f)
                        break;
                    lastBase = k;
                }
                bool pulledRight[2] = {false, false};
                char said[2][320] = {};
                for (int which = 0; which < 2 && lastBase >= 0 && lastBase < 100; ++which) {
                    gloveTurning(gun, side, 0.01f * (lastBase + which), glove);
                    const float share = handmag::BaseShare(gun, gunInverse, glove, side);
                    float off = 0.0f, inHand = 0.0f;
                    const std::vector<handmag::Result> frames = wholePull(row, side, glove, which == 0, &off, &inHand);
                    bool taken = false, chosen = false, latched = true, out = false;
                    for (const handmag::Result& r : frames) {
                        if (r.grabbed) {
                            taken = true;
                            chosen = r.byBase;
                        }
                        if (taken && (r.grabbed || r.holding))
                            latched = latched && r.byBase == chosen;
                        out = out || r.pulledOut;
                    }
                    pulledRight[which] = which == 0 ? taken && chosen && latched && out && off < 1e-5f && inHand < 1e-5f : !taken || (!chosen && latched && out && off < 1e-5f);
                    char inHandSaid[80] = "";
                    if (chosen)
                        std::snprintf(inHandSaid, sizeof(inHandSaid), ", in the real glove once that's back on the hand (off %.1e)", inHand);
                    if (taken)
                        std::snprintf(said[which], sizeof(said[which]), "turned %.2f of the way (the share %.2f): taken by its %s, the same every frame %d, out %d, in the glove as drawn as its table has it %d (off %.1e)%s",
                                      0.01f * (lastBase + which), share, chosen ? "base" : "middle", latched, out, off < 1e-5f, off, inHandSaid);
                    else
                        std::snprintf(said[which], sizeof(said[which]), "turned %.2f of the way (the share %.2f): not taken (the middle grip's own measure doesn't reach there), the seated one left",
                                      0.01f * (lastBase + which), share);
                }
                std::snprintf(what, sizeof(what), "g3c: the %s, the %s hand, whole pulls either side of the split: %s; %s", row.name, side ? "right" : "left", said[0], said[1]);
                Check(lastBase >= 0 && lastBase < 100 && pulledRight[0] && pulledRight[1], what);
            }
        }

        // g3b: taken at the base grip's place, either hand, its own turn, then pulled down and out: held by its base every frame, its glove on it as the
        // base table has it, the glove as drawn as it eases back to the hand (the review of 46d93e4), then the real one (the AN-94).
        for (int side = 0; side < 2; ++side) {
            handmag::Frame f = frame(an94, side);
            gloveHolding(an94, side, true, zero, f.glove);
            const handmag::Result taken = takeSeated(an94, side, f.glove);
            f.squeeze = 1.0f;
            bool out = false, heldByBase = true;
            float off = 0.0f;
            for (int i = 1; i <= 40 && !out; ++i) {
                const float down[3] = {0.0f, -0.004f * i, 0.0f};
                gloveHolding(an94, side, true, down, f.glove);
                const handmag::Result r = handmag::Update(f);
                out = r.pulledOut;
                heldByBase = heldByBase && r.byBase;
            }
            float anchor[3], inHand = 0.0f;
            int eased = 0;
            palmPoint(side, anchor);
            for (int i = 0; i < 5; ++i) {
                const float away[3] = {0.0f, -0.25f, 0.05f};
                gloveHolding(an94, side, true, away, f.glove);
                const handmag::Result r = handmag::Update(f);
                float hold[12], expect[12];
                drawnMagazine(an94, side, true, f.glove, r, anchor, expect);
                off = std::max(off, most(r.magPose, expect, 12));
                eased += r.gloveBlend > 0.0f;
                if (r.gloveBlend == 0.0f) {
                    handmag::HoldFor(an94, hold, side, true);
                    Compose(f.glove, hold, expect);
                    inHand = std::max(inHand, most(r.magPose, expect, 12));
                }
                heldByBase = heldByBase && r.byBase && r.holding;
            }
            std::snprintf(what, sizeof(what), "g3b: the AN-94's by the %s hand at the base grip's place: taken %d by its base %d (%.2f), pulled out %d, held by its base every frame %d, in the glove as drawn as the base table has it (off %.1e; %d frames easing back to the hand), then in the real glove (off %.1e)",
                          side ? "right" : "left", taken.grabbed, taken.byBase, taken.baseShare, out, heldByBase, off, eased, inHand);
            Check(taken.grabbed && taken.byBase && out && heldByBase && off < 1e-5f && eased >= 1 && eased <= 3 && inHand < 1e-5f, what);
        }

        // g4: the magnet from the base grip: a fresh one by its base brought with its top 4 cm under the empty well's mouth, either hand: caught, home by
        // itself; on its way the glove on it as the base table has it.
        for (int side = 0; side < 2; ++side) {
            takeFresh(an94, side, true);
            handmag::Frame f = frame(an94, side);
            f.wellEmpty = true;
            f.squeeze = 1.0f;
            const float under[3] = {0.0f, an94.mouth - 0.04f, 0.0f};
            gloveHolding(an94, side, true, under, f.glove);
            bool caught = false, seated = false, flewByBase = true;
            for (int i = 0; i < 60 && !seated; ++i) {
                const handmag::Result r = handmag::Update(f);
                caught = caught || r.caught;
                seated = r.seated;
                if (r.holding)
                    flewByBase = flewByBase && r.byBase;
            }
            std::snprintf(what, sizeof(what), "g4: the magnet from the base grip, the %s hand: a fresh one by its base 4 cm under the empty well: caught %d, home %d, by its base all the way %d",
                          side ? "right" : "left", caught, seated, flewByBase);
            Check(caught && seated && flewByBase, what);
        }

        // g5: the right's base grip is the left's mirror image: each of the thirteen guns' tables, the right's hold the left's mirrored about the magazine's
        // middle; its hand's middle there the left's mirrored across x = middle (to a micrometre).
        {
            float worst = 0.0f;
            std::string wrong;
            for (const BaseRow& row : kBaseRows) {
                const handmag::Gun& gun = *row.gun;
                const float middle = handmag::PartMiddle(gun);
                float left[3], right[3];
                handAt(gun, 0, true, left);
                handAt(gun, 1, true, right);
                const float d = std::max({std::fabs(right[0] - (2.0f * middle - left[0])), std::fabs(right[1] - left[1]), std::fabs(right[2] - left[2])});
                if (d > 1e-6f)
                    wrong += std::string(wrong.empty() ? "" : ", ") + row.name;
                worst = std::max(worst, d);
            }
            std::snprintf(what, sizeof(what), "g5: the right's base grip the left's mirror image, the thirteen guns: its hand's middle the left's mirrored, at worst %.1e m off%s%s", worst,
                          wrong.empty() ? "" : "; off: ", wrong.c_str());
            Check(wrong.empty(), what);
        }

        // g6: the split from weapon.txt ("magbase 1 0.8"): the AN-94's hand at the base grip's place turned toward the middle grip's till its share
        // reads under 0.7 is the middle grip's now (taken or not as with magbase 0), till it reads under 0.95 still the base grip's; "magbase 1" again:
        // 0.5.
        {
            float glove[12], six[12] = {}, nine[12] = {}, sixShare = -1.0f, nineShare = -1.0f;
            for (int k = 0; k <= 100; ++k) {
                gloveTurning(an94, 0, 0.01f * k, glove);
                const float s = handmag::BaseShare(an94, gunInverse, glove, 0);
                if (nineShare < 0.0f && s < 0.95f) {
                    std::memcpy(nine, glove, sizeof(nine));
                    nineShare = s;
                }
                if (sixShare < 0.0f && s < 0.7f) {
                    std::memcpy(six, glove, sizeof(six));
                    sixShare = s;
                }
            }
            handmag::SetBaseGrip(false);
            const handmag::Result offSix = takeSeated(an94, 0, six);
            handmag::SetBaseGrip(true, 0.8f);
            const handmag::Result a = takeSeated(an94, 0, six);
            const handmag::Result b = takeSeated(an94, 0, nine);
            const float split = handmag::BaseGripSplit();
            handmag::SetBaseGrip(true);
            std::snprintf(what, sizeof(what), "g6: the split 0.8 (it reads %.2f): the share %.2f taken %d by its base %d (with magbase 0 taken %d); %.2f taken %d by its base %d; back to %.2f", split,
                          sixShare, a.grabbed, a.byBase, offSix.grabbed, nineShare, b.grabbed, b.byBase, handmag::BaseGripSplit());
            Check(sixShare >= 0.6f && nineShare >= 0.85f && std::fabs(split - 0.8f) < 1e-6f && !a.byBase && a.grabbed == offSix.grabbed && b.grabbed && b.byBase &&
                      handmag::BaseGripSplit() == 0.5f,
                  what);
        }

        // g7: what's latched goes with it: let go of (it falls), the gun changed, a hand-over, switched off: nothing held by its base after; a take after
        // "magbase 0" by the middle; a box (the M240, a belt: BaseFromBelly) never by its base, a base table on it or not.
        {
            takeFresh(an94, 0, true);
            const bool wasBase = handmag::BaseHeld();
            handmag::Frame f = frame(an94, 0);
            f.wellEmpty = true;
            f.squeeze = 0.0f;
            const float low[3] = {0.0f, -0.25f, 0.0f};
            gloveHolding(an94, 0, true, low, f.glove);
            const handmag::Result let = handmag::Update(f);
            const bool afterLet = handmag::BaseHeld();
            takeFresh(an94, 0, true);
            handmag::Frame other = frame(kGun, 0);
            const handmag::Result changed = handmag::Update(other);
            const bool afterChange = handmag::BaseHeld();
            takeFresh(an94, 0, true);
            handmag::Frame right = frame(an94, 1);
            right.wellEmpty = true;
            const handmag::Result over = handmag::Update(right);
            const bool afterOver = handmag::BaseHeld();
            handmag::SetBaseGrip(false);
            const handmag::Result offTake = takeFresh(an94, 0, true);
            const bool offHeld = handmag::BaseHeld();
            handmag::SetBaseGrip(true);
            const handmag::Gun boxWithTable = handmag::WithBase(kM240, magposes::kAn94BaseHold, magposes::kAn94BaseFingers, magposes::kAn94BasePlate);
            Reset();
            handmag::Frame box = BaseOf(boxWithTable, kM240FrontGrip);
            box.wellEmpty = true;
            handmag::Update(box);
            box.squeeze = 1.0f;
            box.shoulder = true;
            const handmag::Result boxTake = handmag::Update(box);
            std::snprintf(what, sizeof(what), "g7: by its base %d; let go of %d: after %d; the gun changed (cancelled %d): after %d; the other hand fed (let go of %d): after %d; magbase 0: taken %d by its base %d (held so %d); a belt-fed box with a base table: taken %d by its base %d (BaseFromBelly %d)",
                          wasBase, let.letGo, afterLet, changed.cancelled, afterChange, over.letGo, afterOver, offTake.took, offTake.byBase, offHeld, boxTake.took, boxTake.byBase,
                          handmag::BaseFromBelly(boxWithTable));
            Check(wasBase && let.letGo && !afterLet && changed.cancelled && !afterChange && over.letGo && !afterOver && offTake.took && !offTake.byBase && !offHeld &&
                      boxTake.took && !boxTake.byBase && !handmag::BaseFromBelly(boxWithTable),
                  what);
            handmag::BeltReset();
            Reset();
        }

        // g8: the gun or the magazine with the base grip on (the review of a9975e5: its take had been widened to the base grip's place, out in front of the
        // magazine, front grip squeezes taken): the eight squeezes of "the gun or the magazine" above on the AN-94, the Mk11 and the G3A3 as shipped (each
        // moved from the AN-94's by the gun's own grab, or its own front grip for the handguard's; the palm on the magazine turned as the gun's own middle
        // grip), the same with magbase on as off; and a palm up (the game's own hold on a handguard) every centimetre over the magazine and the handguard:
        // taken just where it was with magbase off, but where the base grip's own take has it (the hand's middle within 6 cm of where the base grip has
        // it, under the floor plate, the palm turned within the split of the base grip's), never within 6 cm of the front grip.
        {
            struct Case {
                const char* name;
                float at[3];
                bool palmUp, byFront;
            };
            const Case cases[] = {
                {"the fitted hold's place, palm on it", {0.050f, -0.088f, 0.391f}, false, false},
                {"on its other side, palm on it", {-0.050f, -0.088f, 0.400f}, false, false},
                {"low on it, palm up", {0.020f, -0.120f, 0.410f}, true, false},
                {"the game's own hold on the handguard", {0.002f, -0.016f, 0.562f}, true, true},
                {"the handguard's back end, palm up", {0.010f, -0.040f, 0.490f}, true, true},
                {"just forward of the magazine, palm sideways", {0.030f, -0.050f, 0.480f}, false, false},
                {"up at the well, palm up", {0.020f, -0.040f, 0.420f}, true, false},
                {"under the handguard, well forward", {0.020f, -0.070f, 0.540f}, true, false},
            };
            const BaseRow* const rows[] = {&kBaseRows[2], &kBaseRows[10], &kBaseRows[5]};
            for (const BaseRow* row : rows) {
                const handmag::Gun& gun = *row->gun;
                std::string differ, results;
                for (const Case& c : cases) {
                    const float* from = c.byFront ? kFrontGrip : kGun.grab;
                    const float* to = c.byFront ? row->frontGrip : gun.grab;
                    const float at[3] = {c.at[0] - from[0] + to[0], c.at[1] - from[1] + to[1], c.at[2] - from[2] + to[2]};
                    float glove[12];
                    if (c.palmUp)
                        GloveAt(at, true, glove);
                    else
                        glovePlaced(gun, 0, false, at, glove);
                    bool takes[2] = {};
                    for (int on = 0; on < 2; ++on) {
                        handmag::SetBaseGrip(on == 1);
                        takes[on] = takeWith(frameOf(*row, 0), glove).grabbed;
                    }
                    results += std::string(results.empty() ? "" : ", ") + (takes[1] ? "taken" : "left");
                    if (takes[0] != takes[1])
                        differ += std::string(differ.empty() ? "" : "; ") + c.name;
                }
                handmag::SetBaseGrip(true);
                std::snprintf(what, sizeof(what), "g8: the %s with its base grip, the eight squeezes of the gun or the magazine with magbase on as off: %s (%s)%s%s", row->name,
                              differ.empty() ? "the same" : "DIFFERENT", results.c_str(), differ.empty() ? "" : ": ", differ.c_str());
                Check(differ.empty(), what);

                // The palm up every centimetre.
                float baseHand[3];
                handAt(gun, 0, true, baseHand);
                int tried = 0, takenOff = 0, takenOn = 0, onlyOn = 0, lost = 0, outside = 0, nearFront = 0;
                const float zLow = std::min(gun.grab[2], gun.basePlate[2]) - 0.05f, zHigh = row->frontGrip[2] + 0.04f;
                for (float x = -0.03f; x < 0.035f; x += 0.02f)
                    for (float y = gun.basePlate[1] - 0.04f; y < gun.top[1] + 0.005f; y += 0.01f)
                        for (float z = zLow; z < zHigh + 0.005f; z += 0.01f) {
                            const float at[3] = {x, y, z};
                            float glove[12];
                            GloveAt(at, true, glove);
                            bool takes[2] = {};
                            for (int on = 0; on < 2; ++on) {
                                handmag::SetBaseGrip(on == 1);
                                takes[on] = takeWith(frameOf(*row, 0), glove).grabbed;
                            }
                            ++tried;
                            takenOff += takes[0], takenOn += takes[1];
                            lost += takes[0] && !takes[1];
                            if (takes[1] && !takes[0]) {
                                ++onlyOn;
                                // (0.1 mm over the 6 cm: the module measures the hand's middle through the glove and the gun's pose, this the place
                                // itself. The G3A3's base table fitted with no finger into another, 2026-12-09 night, put a place of this centimetre
                                // grid 6.000 cm from its base grip's place, 0.06000 m to handmag and 0.06001 here: within reach, read past 1e-5.)
                                outside += !(apart(at, baseHand) <= 0.06f + 1e-4f && handmag::BaseShare(gun, gunInverse, glove, 0) >= 0.5f);
                                nearFront += apart(at, row->frontGrip) < 0.06f;
                            }
                        }
                handmag::SetBaseGrip(true);
                std::snprintf(what, sizeof(what), "g8: the %s, a palm up every cm over the magazine and the handguard (%d places): taken with magbase off %d, on %d; only on %d (elsewhere than within 6 cm of the base grip's place turned as it has it %d, within 6 cm of the front grip %d); taken off but not on %d",
                              row->name, tried, takenOff, takenOn, onlyOn, outside, nearFront, lost);
                Check(lost == 0 && outside == 0 && nearFront == 0, what);
            }
            Reset();
        }

        // g9: the regrip's squeeze left alone (Claims, for FreeHands) on each of the thirteen with its base grip on, either hand: the hand's middle at
        // that hand's pistol grip (the game's right palm, mirrored for the left), turned as the middle grip or the base grip has it, or (the left) palm
        // up: not claimed and nothing taken there; the base grip's own place and turn: claimed, and taken by its base (Claims and Update agree on every
        // glove).
        {
            // (Fed first with the hand there and no squeeze; then Claims; then a fresh squeeze.)
            const auto squeezeAt = [&](const BaseRow& row, int side, const float* glove, const float* palm, bool& claimed) {
                Reset();
                handmag::Frame f = frameOf(row, side);
                handmag::Update(f);
                std::memcpy(f.glove, glove, sizeof(f.glove));
                handmag::Update(f);
                handmag::Update(f);
                claimed = handmag::Claims(*row.gun, f.gunPose, glove, palm, side);
                f.squeeze = 1.0f;
                return handmag::Update(f);
            };
            std::string wrong;
            for (const BaseRow& row : kBaseRows) {
                if (row.pistolGrip[2] == 0.0f)
                    continue;
                const handmag::Gun& gun = *row.gun;
                for (int side = 0; side < 2; ++side) {
                    const float grip[3] = {side == 1 ? -row.pistolGrip[0] : row.pistolGrip[0], row.pistolGrip[1], row.pistolGrip[2]};
                    const float anchor[3] = {side == 1 ? -kLeftAnchor[0] : kLeftAnchor[0], kLeftAnchor[1], kLeftAnchor[2]};
                    for (int turn = 0; turn < 4; ++turn) {
                        if (turn == 2 && side == 1)
                            continue;
                        float glove[12], palm[3];
                        if (turn == 0)
                            glovePlaced(gun, side, false, grip, glove);
                        else if (turn == 1)
                            glovePlaced(gun, side, true, grip, glove);
                        else if (turn == 2)
                            GloveAt(grip, true, glove);
                        else
                            gloveHolding(gun, side, true, zero, glove);
                        apply(glove, anchor, palm);
                        bool claimed = false;
                        const handmag::Result r = squeezeAt(row, side, glove, palm, claimed);
                        const bool took = TookOnGun(r);
                        const bool ok = turn == 3 ? claimed && r.grabbed && r.byBase : !claimed && !took;
                        if (!ok || claimed != took) {
                            char one[200];
                            std::snprintf(one, sizeof(one), "%s%s %s %s: claimed %d, taken %d (by its base %d)", wrong.empty() ? "" : "; ", row.name, side ? "right" : "left",
                                          turn == 0 ? "at its pistol grip turned as the middle grip" : turn == 1 ? "at its pistol grip turned as the base grip" : turn == 2 ? "at its pistol grip palm up" : "at the base grip's place", claimed,
                                          took, r.byBase);
                            wrong += one;
                        }
                    }
                }
            }
            std::snprintf(what, sizeof(what), "g9: the pistol grips left to the regrip on the thirteen, either hand, turned as either grip (the left palm up too); the base grip's own place claimed and taken by its base: %s%s",
                          wrong.empty() ? "as it should be" : "WRONG: ", wrong.c_str());
            Check(wrong.empty(), what);
            Reset();
        }

        // g10: the grip as it was is kept (the owner's rule, 2026-12-09: the base grip is a second grip, the one he always had stays). Which guns offer
        // the seated one by its base (handmag::BaseOnPull): all thirteen as fitted, the middle grip's own turn's share 0 on each (its palm on the
        // magazine's side, the base grip's under the plate), the same with the split at 0.2 and 0.8, none with magbase 0. On each, either hand, a whole
        // pull from the middle grip's own place (taken, drawn down till it's out, carried off, let go of): every frame as with magbase 0 but for the
        // share the take reads (0 there, -1 with magbase 0), out of the gun in the glove as the middle grip's table has it. And a gun whose base grip
        // isn't told apart from its middle grip by the turn (the AN-94 with its middle hold as its base hold too: BaseOnPull false): whole pulls from the
        // middle grip's own place and slid 2, 4 and 6 cm down the magazine every frame as with magbase 0, the share -1; a fresh one from the belly still
        // by its base.
        {
            {
                std::string offered;
                int right = 0, sameWithSplits = 0;
                for (const BaseRow& row : kBaseRows) {
                    float glove[12];
                    gloveHolding(*row.gun, 0, false, zero, glove);
                    const float own = handmag::BaseShare(*row.gun, gunInverse, glove, 0);
                    const bool onPull = handmag::BaseOnPull(*row.gun);
                    handmag::SetBaseGrip(true, 0.2f);
                    const bool low = handmag::BaseOnPull(*row.gun);
                    handmag::SetBaseGrip(true, 0.8f);
                    const bool high = handmag::BaseOnPull(*row.gun);
                    handmag::SetBaseGrip(false);
                    const bool off = handmag::BaseOnPull(*row.gun);
                    handmag::SetBaseGrip(true);
                    sameWithSplits += low == onPull && high == onPull && !off;
                    right += onPull && own >= 0.0f && own <= 0.5f - 0.15f;
                    char one[64];
                    std::snprintf(one, sizeof(one), "%s%s %d (%.2f)", offered.empty() ? "" : ", ", row.name, onPull, own);
                    offered += one;
                }
                std::snprintf(what, sizeof(what), "g10: the seated one offered by its base (BaseOnPull), the middle grip's own turn's share beside: %s; %d of 13 as they should be; the same with the split at 0.2 and 0.8, none with magbase 0: %d of 13",
                              offered.c_str(), right, sameWithSplits);
                Check(right == 13 && sameWithSplits == 13, what);
            }

            // Each: a whole pull from the middle grip's own place, as with magbase 0.
            for (const BaseRow& row : kBaseRows) {
                for (int side = 0; side < 2; ++side) {
                    float glove[12], off = 0.0f;
                    gloveHolding(*row.gun, side, false, zero, glove);
                    handmag::SetBaseGrip(true);
                    const std::vector<handmag::Result> on = wholePull(row, side, glove, false, &off);
                    handmag::SetBaseGrip(false);
                    const std::vector<handmag::Result> was = wholePull(row, side, glove, false, nullptr);
                    handmag::SetBaseGrip(true);
                    bool alike = on.size() == was.size(), taken = false, middle = true, out = false;
                    for (size_t i = 0; alike && i < on.size(); ++i)
                        alike = asOff(on[i], was[i]);
                    for (const handmag::Result& r : on) {
                        taken = taken || r.grabbed;
                        middle = middle && !r.byBase;
                        out = out || r.pulledOut;
                    }
                    std::snprintf(what, sizeof(what), "g10: the %s, the %s hand: a whole pull from the middle grip's own place (%d frames): as with magbase 0 but for the share read %d, taken %d, by its middle every frame %d, out %d, out of the gun in the glove as the middle grip's table has it (off %.1e)",
                                  row.name, side ? "right" : "left", static_cast<int>(on.size()), alike, taken, middle, out, off);
                    Check(alike && taken && middle && out && off < 1e-5f, what);
                }
            }

            // A gun fitted otherwise: the AN-94 with its middle hold as its base hold too.
            {
                const handmag::Gun same = handmag::WithBase(shipped::kAn94Mag, shipped::kAn94Mag.hold, shipped::kAn94Mag.fingers, shipped::kAn94Mag.basePlate);
                const BaseRow sameRow{"AN-94, its middle hold its base hold too", &same, {kBaseRows[2].frontGrip[0], kBaseRows[2].frontGrip[1], kBaseRows[2].frontGrip[2]},
                                      {kBaseRows[2].pistolGrip[0], kBaseRows[2].pistolGrip[1], kBaseRows[2].pistolGrip[2]}};
                const bool onPull = handmag::BaseOnPull(same);
                int alikeAll = 0, pulls = 0, takenAll = 0, minusOne = 0;
                for (int side = 0; side < 2; ++side)
                    for (int k = 0; k <= 3; ++k) {
                        float glove[12];
                        const float down[3] = {0.0f, -0.02f * k, 0.0f};
                        gloveHolding(same, side, false, down, glove);
                        handmag::SetBaseGrip(true);
                        const std::vector<handmag::Result> on = wholePull(sameRow, side, glove, false, nullptr);
                        handmag::SetBaseGrip(false);
                        const std::vector<handmag::Result> was = wholePull(sameRow, side, glove, false, nullptr);
                        handmag::SetBaseGrip(true);
                        bool alike = on.size() == was.size(), taken = false, share = true;
                        for (size_t i = 0; alike && i < on.size(); ++i)
                            alike = SameResult(on[i], was[i]);
                        for (const handmag::Result& r : on)
                            if (r.grabbed) {
                                taken = true;
                                share = share && r.baseShare == -1.0f && !r.byBase;
                            }
                        ++pulls;
                        alikeAll += alike;
                        takenAll += taken;
                        minusOne += share;
                    }
                const handmag::Result fresh = takeFresh(same, 0, true);
                const bool freshBase = fresh.took && fresh.byBase && fresh.baseShare == -1.0f && handmag::BaseHeld();
                std::snprintf(what, sizeof(what), "g10: the AN-94 with its middle hold as its base hold too: offered by its base %d; whole pulls from the middle grip's place and slid 2, 4 and 6 cm down, either hand: as with magbase 0 frame by frame %d of %d (taken %d), by its middle with the share -1 %d; a fresh one from the belly by its base %d",
                              onPull, alikeAll, pulls, takenAll, minusOne, freshBase);
                Check(!onPull && alikeAll == pulls && takenAll >= 2 && minusOne == pulls && freshBase, what);
            }
            Reset();
        }

        // g11: the hand's heading (the review of 46d93e4: the base grip's take measured only the way the palm faced, so a palm up under the plate was
        // taken by its base at any heading, the forearm from the muzzle's side too; the glove was drawn at the base grip's heading on the gun, and as
        // the magazine came free it went into the real hand in one frame, turned by all of the difference about nearly its own length). Each of the
        // thirteen, either hand, the base grip's own glove at its place turned about its palm's normal through the hand's middle:
        //   turned 40 degrees either way: taken by its base, drawn down 4 mm a frame till it's out and carried off: from the frame it came free on, the
        //            magazine in the glove as drawn (easing back to the hand about its palm point) every frame, to 1e-5, then in the real glove; the
        //            most it turns between two frames from where it was last drawn on the gun at most 0.4 of the whole turn to where the real hand
        //            has it (it had been all of it in one frame); and with Frame::palm given at another point of the glove (the hand's middle), the
        //            same about that point
        //   the forearm from the muzzle's side (the review's reckoning: 110 to 155 degrees off on the thirteen): turned 110, 130, 155 and 180 degrees
        //            either way, never taken by its base by Update, at the split 0.5, 0.2 or 0
        {
            // The base grip's glove at its place, turned so (radians) about its palm's normal through its hand's middle (the view's space).
            const auto baseTurned = [&](const handmag::Gun& gun, int side, float angle, float* glove) {
                float base[12];
                gloveHolding(gun, side, true, zero, base);
                const float palmIn[3] = {side == 1 ? 0.639f : -0.639f, -0.748f, -0.179f};
                const float middleIn[3] = {side == 1 ? -kHandInGlove[0] : kHandInGlove[0], kHandInGlove[1], kHandInGlove[2]};
                float n[3], p[3];
                for (int i = 0; i < 3; ++i)
                    n[i] = base[i * 4] * palmIn[0] + base[i * 4 + 1] * palmIn[1] + base[i * 4 + 2] * palmIn[2];
                const float length = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
                for (float& v : n)
                    v /= length;
                apply(base, middleIn, p);
                const float c = std::cos(angle), sn = std::sin(angle), k = 1.0f - c;
                float turn[12] = {c + k * n[0] * n[0],        k * n[0] * n[1] - sn * n[2], k * n[0] * n[2] + sn * n[1], 0,
                                  k * n[1] * n[0] + sn * n[2], c + k * n[1] * n[1],        k * n[1] * n[2] - sn * n[0], 0,
                                  k * n[2] * n[0] - sn * n[1], k * n[2] * n[1] + sn * n[0], c + k * n[2] * n[2],        0};
                for (int i = 0; i < 3; ++i)
                    turn[i * 4 + 3] = p[i] - (turn[i * 4] * p[0] + turn[i * 4 + 1] * p[1] + turn[i * 4 + 2] * p[2]);
                Compose(turn, base, glove);
            };
            const auto turnOf = [](const float* a, const float* b) {
                float trace = 0.0f;
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        trace += a[i * 4 + j] * b[i * 4 + j];
                return std::acos(std::clamp((trace - 1.0f) * 0.5f, -1.0f, 1.0f)) * 180.0f / kPi;
            };
            int pulls = 0, pullsRight = 0, muzzleTried = 0, muzzleByBase = 0;
            float worstOff = 0.0f, worstInHand = 0.0f, worstRatio = 0.0f, leastWhole = 1e9f, mostWhole = 0.0f;
            std::string wrong;
            for (const BaseRow& row : kBaseRows) {
                const handmag::Gun& gun = *row.gun;
                for (int side = 0; side < 2; ++side) {
                    for (int way = 0; way < 4; ++way) {
                        const float angle = (way % 2 ? -40.0f : 40.0f) * kPi / 180.0f;
                        const bool givePalm = way >= 2;
                        float start[12], anchor[3], hold[12];
                        baseTurned(gun, side, angle, start);
                        if (givePalm)
                            anchor[0] = side == 1 ? -kHandInGlove[0] : kHandInGlove[0], anchor[1] = kHandInGlove[1], anchor[2] = kHandInGlove[2];
                        else
                            palmPoint(side, anchor);
                        handmag::HoldFor(gun, hold, side, true);
                        Reset();
                        handmag::Frame f = frameOf(row, side);
                        const auto feed = [&](const float* glove) {
                            std::memcpy(f.glove, glove, sizeof(f.glove));
                            f.havePalm = givePalm;
                            if (givePalm)
                                apply(f.glove, anchor, f.palm);
                            return handmag::Update(f);
                        };
                        feed(start);
                        feed(start);
                        f.squeeze = 1.0f;
                        const handmag::Result taken = feed(start);
                        float startOnGun[12];
                        Compose(gunInverse, start, startOnGun);
                        const auto movedBy = [&](const float* move, float* glove) {
                            float on[12];
                            std::memcpy(on, startOnGun, sizeof(on));
                            for (int i = 0; i < 3; ++i)
                                on[i * 4 + 3] += move[i];
                            Compose(kGunPose, on, glove);
                        };
                        float lastOnGun[12] = {}, previous[12] = {}, glove[12];
                        bool out = false, byBase = taken.byBase, haveLast = false;
                        float off = 0.0f, inHand = 0.0f, step = 0.0f;
                        std::memcpy(lastOnGun, taken.magPose, sizeof(lastOnGun));
                        haveLast = taken.mag;
                        for (int i = 1; i <= 40 && !out; ++i) {
                            const float down[3] = {0.0f, -0.004f * i, 0.0f};
                            movedBy(down, glove);
                            const handmag::Result r = feed(glove);
                            byBase = byBase && r.byBase;
                            out = r.pulledOut;
                            if (!out && r.mag) {
                                std::memcpy(lastOnGun, r.magPose, sizeof(lastOnGun));
                                haveLast = true;
                            }
                            if (out) {
                                float expect[12];
                                drawnMagazine(gun, side, true, f.glove, r, anchor, expect);
                                off = std::max(off, most(r.magPose, expect, 12));
                                step = std::max(step, turnOf(lastOnGun, r.magPose));
                                std::memcpy(previous, r.magPose, sizeof(previous));
                            }
                        }
                        float realHeld[12] = {};
                        for (int i = 0; i < 6 && out; ++i) {
                            const float away[3] = {0.0f, -0.25f, 0.05f};
                            movedBy(away, glove);
                            const handmag::Result r = feed(glove);
                            byBase = byBase && r.byBase && r.holding;
                            float expect[12];
                            drawnMagazine(gun, side, true, f.glove, r, anchor, expect);
                            off = std::max(off, most(r.magPose, expect, 12));
                            step = std::max(step, turnOf(previous, r.magPose));
                            std::memcpy(previous, r.magPose, sizeof(previous));
                            Compose(f.glove, hold, realHeld);
                            if (r.gloveBlend == 0.0f)
                                inHand = std::max(inHand, most(r.magPose, realHeld, 12));
                        }
                        f.squeeze = 0.0f;
                        feed(glove);
                        const float whole = haveLast && out ? turnOf(lastOnGun, realHeld) : 0.0f;
                        const float ratio = whole > 0.0f ? step / whole : 1.0f;
                        const bool right = taken.grabbed && taken.byBase && byBase && out && off < 1e-5f && inHand < 1e-5f && ratio <= 0.4f;
                        ++pulls;
                        pullsRight += right;
                        worstOff = std::max(worstOff, off), worstInHand = std::max(worstInHand, inHand), worstRatio = std::max(worstRatio, ratio);
                        leastWhole = std::min(leastWhole, whole), mostWhole = std::max(mostWhole, whole);
                        if (!right && wrong.size() < 600) {
                            char one[260];
                            std::snprintf(one, sizeof(one), "%s%s %s turned %+.0f%s: taken %d by its base %d (share %.2f), out %d, by its base throughout %d, off as drawn %.1e, in the hand %.1e, the most a frame %.1f of %.1f degrees",
                                          wrong.empty() ? "" : "; ", row.name, side ? "right" : "left", angle * 180.0f / kPi, givePalm ? " (palm given)" : "", taken.grabbed, taken.byBase,
                                          taken.baseShare, out, byBase, off, inHand, step, whole);
                            wrong += one;
                        }
                    }
                    // The forearm from the muzzle's side.
                    const float splits[3] = {0.5f, 0.2f, 0.0f};
                    for (float split : splits) {
                        handmag::SetBaseGrip(true, split);
                        for (float degrees : {110.0f, 130.0f, 155.0f, 180.0f})
                            for (int sign = -1; sign <= 1; sign += 2) {
                                float glove[12];
                                baseTurned(gun, side, sign * degrees * kPi / 180.0f, glove);
                                const handmag::Result r = takeWith(frameOf(row, side), glove);
                                ++muzzleTried;
                                muzzleByBase += r.byBase || handmag::BaseHeld();
                            }
                    }
                    handmag::SetBaseGrip(true);
                }
            }
            std::snprintf(what, sizeof(what), "g11: the base grip's glove turned 40 degrees either way about its palm's normal, the thirteen, either hand, the palm point handmag's own or given (%d pulls): as they should be %d (taken by its base, out, the magazine in the glove as drawn to %.1e, then in the real one to %.1e, the most it turns a frame at worst %.2f of the whole turn, %.0f to %.0f degrees)%s%s; the forearm from the muzzle's side (110 to 180 degrees either way, the split 0.5, 0.2 and 0): by its base %d of %d",
                          pulls, pullsRight, worstOff, worstInHand, worstRatio, leastWhole, mostWhole, wrong.empty() ? "" : "; WRONG: ", wrong.c_str(), muzzleByBase, muzzleTried);
            Check(pullsRight == pulls && pulls == 13 * 2 * 4 && muzzleByBase == 0 && muzzleTried == 13 * 2 * 3 * 8, what);
            handmag::SetBaseGrip(false);
            Reset();
        }
    }
    std::printf("%d failures\n", g_failures);
    return g_failures;
}
