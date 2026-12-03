// The SCAR-H (Operation Guillotine's kit primary) as a held gun, without the game: its rows (src/scarhrows.h) and the side handle family's (src/sidehandles.h)
// against the gun's own mesh as the game's files have it, its magazine and handle by hand on the very module hands.cpp runs (src/handmag.cpp), and the
// places in the sources that make it the mod's only with weapon.txt "scarh 1". Each check prints PASS or FAIL (or SKIP), then the totals; the exit code
// is the number failed.
//   T1  the rows in order: the magazine's top, grab, hook and mouth on its box at rest; the hand's offset from the M416's grab; the knob on the family's
//       SCAR-H knob; the handle's travel (measured: 14.1 cm, the knob still in its channel); the sights' line at the muzzle; the stand-in palms the
//       M4A1's; the palms and the zoomed eye measured (the Guillotine run's held lines), the kick and the reload's hands not
//   T2  the family's table: four guns, each knob out of the side(s) it says; the SCAR-H's alone rides its carrier and holds open, its own reloads never
//       pulling it; the others' empty reloads pull theirs, inside their waves
//   (The B rows run the block itself, as hands.cpp runs it: in play for players since 2026-12-03 on its stand-ins, kStandInReload: S3.)
//   B1  its magazine by the hand (the M416's hold moved onto it): taken at its middle below the well, drawn straight down, free once its top clears the
//       mouth's back (6.0 cm), never sideways; X's button is the gun's (button true)
//   B2  a fresh one at the empty well goes home by itself (the magnet), seated
//   B3  the handle by the left's trigger at the knob (a fist with the real wrist): taken, drawn back as far as it goes (14.1 cm), let go: a round chambered;
//       drawn 3 cm and let go: none
//   B4  either hand: the right takes the knob on the gun's left (a fist with the real wrist; the lever is off the gun's middle) and draws it as far; the
//       right takes the magazine, its hold the left's mirrored about the magazine's middle
//   S1  the sources (beside this program's build: ..\src, or the folder given): its kHeldKinds row opt-in by its own word (kOptInScarh, KindOn), the word
//       read where it stands alone (WordAt "scarh") and said when it changes; the magazine by hand only once the palms are learned (HeldMagGun); its
//       spread row (18, the M98B's 19 after it), its irons in kHeldParts, its casings, its loose magazine, its name, its recoil row (body 15030, shape scarh),
//       its shape recipe and body; its clips in gamesounds' cuts at scarhrows.h's times
//   S2  with its word off, an opt-in held gun (the SCAR-H's, the 870's) is one free hands, holsters, pickups and the hands' slot don't know: skin's
//       HeldBodyOn (KindOn of the opt-in row with that body) asked by hands.cpp's ProfileIdOfRow, every reader of a row's knownness through it, and
//       by ammo.cpp's hand gun bit each frame; their recoil rows carry their held bodies
//   S3  its reload by hand in play on its stand-ins since the owner's ask of 2026-12-03 (scarhrows::kStandInReload), its own reload's hands still not
//       fitted (kReloadMeasured false): its row's reloadUnfitted and standInReload (the SCAR-H's alone: a static_assert), every other row with an
//       unfitted magazine refused (a static_assert), HeldMagGun refusing an unfitted gun only without standInReload, its line once a gun saying what is
//       the game's, what its mesh's, what a stand-in; the test word "unfitted 1" read where it stands alone and off without its line
//   M1  the rows against the mesh (build\mesh_15030_0_*, mesh_312_15030_*, mesh_15342_15342_*: gamesounds --mesh, then scarhtest --rest): its draws and
//       their bones, the magazine's box at rest, the trigger, the knob and the carrier's plate, the flash hider's end, the well's mouth
//   M2  the irons (build\gamemesh\scar_h_sight_1p_mesh\): the aperture's hole, the front post's dot: the line's fall and its height at the muzzle
//   M3  the grip and the handguard against the M4A1's in-game dump (build\mesh_22194_312_*): where the stand-in palms lie on the SCAR-H
//   F1  the family's knobs against their own meshes (build\gamemesh\f2000_1p_mesh\, magpulpdr_1p_mesh\, usas-12_1p_mesh\: gamesounds --mesh)
//   M4  the zoomed eye's row (kHeldEyes) against the mesh: nothing of the gun within 1 cm of the game's zoomed line ahead of the eye, its rearZ the
//       rear of its rail (a flat top, as the M16A4's and the M4A1's rows)
//   S4  skin.cpp's SCAR-H row on its measured palms, its kHeldEyes row tied to kEyeMeasured by a static_assert
//   R1  its own recording (build\survey\SCARH_dry.bin, the Guillotine run's allrec while firing): the game's palms at rest before the first shot
//       within 1.5 mm of the rows; the slide's deepest travel each round, the most within 1 mm of the handle's travel
// The mesh checks are skipped, each with the command that makes its files, where those aren't there.
// Usage: scarhtest [build folder [src folder]]   (the mesh dumps' folder: build by default; the sources: this program's ..\src by default)
//        scarhtest --rest <folder>               (writes the SCAR-H dumps' palettes at rest: gamesounds --mesh writes each bone as the identity)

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

#include "../src/handmag.h"
#include "../src/pouch.h"
#include "../src/scarhrows.h"
#include "../src/sidehandles.h"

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

// ---------------------------------------------------------------- T: the rows

void T1() {
    using namespace scarhrows;
    // The magazine's box at rest on the frame: its own vertices' space moved by its bone's rest.
    const float lo[3] = {kBoxMin[0] + kMagRest[0], kBoxMin[1] + kMagRest[1], kBoxMin[2] + kMagRest[2]};
    const float hi[3] = {kBoxMax[0] + kMagRest[0], kBoxMax[1] + kMagRest[1], kBoxMax[2] + kMagRest[2]};
    const bool top = Near(kTop[1], hi[1], 0.0005f) && kTop[2] > lo[2] && kTop[2] < hi[2] && Near(kTop[2], (lo[2] + hi[2]) * 0.5f, 0.001f);
    const bool grab = kGrab[1] < kTop[1] + kMouth && kGrab[1] > lo[1] && Near(kGrab[2], kTop[2], 1e-6f);
    const bool hook = Near(kHook[2], hi[2], 0.0005f) && kHook[1] < kTop[1] && kHook[1] > kTop[1] - 0.005f;
    const bool mouth = kMouth < -0.055f && kMouth > -0.065f;
    const bool offset = Near(kHandOffset[0], kGrab[0] - kM416Grab[0], 1e-6f) && Near(kHandOffset[1], kGrab[1] - kM416Grab[1], 1e-6f) &&
                        Near(kHandOffset[2], kGrab[2] - kM416Grab[2], 1e-6f);
    const sidehandles::Handle* h = sidehandles::For("SCAR-H");
    const bool knob = h && kKnob[0] >= h->knobMin[0] && kKnob[0] <= h->knobMax[0] && kKnob[1] >= h->knobMin[1] && kKnob[1] <= h->knobMax[1] &&
                      kKnob[2] >= h->knobMin[2] && kKnob[2] <= h->knobMax[2] && kKnob[0] > 0.02f;  // on the knob's outer half, on the gun's LEFT
    // The handle's travel, measured (its fire's recording: R1): 14.1 cm, the knob's rear face (4.8 mm behind its middle) still ahead of its channel's end
    // (0.407) at full travel; more than the stroke that only opens the port (the stand-in before).
    const bool travel = Near(kHandleTravel, 0.141f, 0.0005f) && kKnob[2] - 0.0048f - kHandleTravel > 0.407f && kHandleTravel > kCarrierFront - kPortRear;
    const float fall = (kSights[1] - 0.1034f) / (kSights[2] - 0.7334f);
    const bool sights = Near(kSights[2], kMuzzle[2], 1e-6f) && Near(std::atan(-fall) * 57.29578f, kUp, 0.02f) && kSights[1] > kMuzzle[1];
    const bool palms = std::memcmp(kStandInRightPalm, kM4a1RightPalm, sizeof(kM4a1RightPalm)) == 0 &&
                       std::memcmp(kStandInLeftPalm, kM4a1LeftPalm, sizeof(kM4a1LeftPalm)) == 0;
    const bool row = kMag.button && kMag.boltCatch && !kMag.noKnock && kMag.hold == nullptr && kMag.leverHold == nullptr && kMag.rockIn == 0.0f &&
                     !kMag.straight && kMag.leverNotch == 0.0f && kMag.leverSwing == 0.0f && kMag.kickLever == 0.0f && kMag.way == nullptr &&
                     !kMag.belt && kMag.leverTravel == kHandleTravel && kMag.mouth == kMouth;
    // Measured since the Guillotine run (2026-12-02): the palms and the zoomed eye (both: skin.cpp's OptInRowsOneEach), each as its held line read; the
    // kick (a two-round pull) and the reload's hands still not.
    const bool unmeasured = kPalmsMeasured && kEyeMeasured && !kKickMeasured && !kReloadMeasured && Near(kRightPalm[0], -0.054f, 1e-6f) &&
                            Near(kRightPalm[1], -0.105f, 1e-6f) && Near(kRightPalm[2], 0.260f, 1e-6f) && Near(kLeftPalm[0], 0.004f, 1e-6f) &&
                            Near(kLeftPalm[1], -0.035f, 1e-6f) && Near(kLeftPalm[2], 0.591f, 1e-6f) && Near(kZoomedEye[2], kEyeZ, 1e-6f) &&
                            Near(kZoomedEye[1], 0.107f, 1e-6f) && Near(kEyeZ, 0.139f, 1e-6f) && kRearZ > kEyeZ;
    char what[700];
    std::snprintf(what, sizeof(what), "the magazine's box at rest y %.4f..%.4f z %.4f..%.4f: top %d, grab %d, hook %d, mouth %.3f %d; the hand's offset %d; the knob (%.4f "
                                      "%.4f %.4f) on the family's %d; travel %.4f %d; the sights' line %.3f degrees, %d; the stand-in palms the M4A1's %d; the row a button "
                                      "gun with a bolt catch, no fitted hands, nothing else %d; the palms and the eye measured, the kick and the reload's hands not %d",
                  lo[1], hi[1], lo[2], hi[2], top, grab, hook, kMouth, mouth, offset, kKnob[0], kKnob[1], kKnob[2], knob, kHandleTravel, travel,
                  std::atan(-fall) * 57.29578f, sights, palms, row, unmeasured);
    Check(top && grab && hook && mouth && offset && knob && travel && sights && palms && row && unmeasured, "T1", what);
}

void T2() {
    bool ok = std::size(sidehandles::kHandles) == 4;
    int rides = 0, holds = 0;
    for (const sidehandles::Handle& h : sidehandles::kHandles) {
        const bool sides = (h.left == (h.knobMax[0] > 0.02f)) && (h.right == (h.knobMin[0] < -0.02f)) && (h.left || h.right);
        const bool waves = h.pullFrom == 0.0 ? h.pullTo == 0.0 : (h.pullFrom > 0.0 && h.pullTo > h.pullFrom && h.pullTo < h.longWave);
        const bool scar = std::strcmp(h.gun, "SCAR-H") == 0;
        // (The SCAR-H's alone: one bone with its carrier, held open, never pulled by its own reloads; the others pulled in their empty reloads.)
        const bool kind = scar ? (h.ridesCarrier && h.holdOpen && h.pullFrom == 0.0) : (!h.ridesCarrier && !h.holdOpen && h.pullFrom > 0.0);
        rides += h.ridesCarrier, holds += h.holdOpen;
        ok = ok && sides && waves && kind && sidehandles::For(h.gun) == &h && h.body > 0 && h.slideBone >= 0;
        std::printf("    %-8s body %5u slide bone %d, knob x %.4f..%.4f y %.4f..%.4f z %.4f..%.4f, %s%s, %s, %s; %s\n", h.gun, h.body, h.slideBone,
                    h.knobMin[0], h.knobMax[0], h.knobMin[1], h.knobMax[1], h.knobMin[2], h.knobMax[2], h.left ? "left" : "", h.right ? " right" : "",
                    h.ridesCarrier ? "rides its carrier" : "a part of its own", h.holdOpen ? "held open when empty" : "racked after every empty magazine",
                    h.built);
    }
    ok = ok && rides == 1 && holds == 1 && sidehandles::For(nullptr) == nullptr && sidehandles::For("SCAR") == nullptr;
    Check(ok, "T2", "the family: four guns, each knob out of its own side(s); the SCAR-H's alone rides its carrier and holds open (its own reloads never pull "
                    "it); the F2000's, the PDW-R's and the USAS-12's pulled in their empty reloads, inside their waves");
}

// ---------------------------------------------------------------- B: by hand (handmag.cpp, as hands.cpp feeds it)

constexpr float kDt = 1.0f / 72.0f;
constexpr float kHandInGlove[2][3] = {{0.5363f, 1.0976f, 0.2092f}, {-0.5363f, 1.0976f, 0.2092f}};  // handmag.cpp's
// The gun's frame in the view's space: anywhere, turned a little.
const float kGunPose[12] = {0.9848f, 0.0f, 0.1736f, 0.05f, 0.0f, 1.0f, 0.0f, -0.2f, -0.1736f, 0.0f, 0.9848f, -0.6f};
// Where the game's left palm holds its front (the stand-in: the M4A1's).
const float* const kFront = scarhrows::kLeftPalm;  // (measured since 2026-12-02; the M4A1's stand-in before)

void Compose(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        out[i * 4 + 3] += a[i * 4 + 3];
    }
}
void ToGun(const float* inView, float* onGun) {
    const float d[3] = {inView[0] - kGunPose[3], inView[1] - kGunPose[7], inView[2] - kGunPose[11]};
    for (int a = 0; a < 3; ++a)
        onGun[a] = kGunPose[a] * d[0] + kGunPose[4 + a] * d[1] + kGunPose[8 + a] * d[2];
}

handmag::Frame Base(int side) {
    handmag::Frame f;
    f.dt = kDt;
    f.gun = &scarhrows::kMag;
    f.gunTracked = true;
    std::memcpy(f.gunPose, kGunPose, sizeof(f.gunPose));
    std::memcpy(f.frontGrip, kFront, sizeof(f.frontGrip));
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

// The glove of that side as its hold has the hand on the seated magazine, moved down the well's line by this much (on the gun).
void GloveOnMagazine(int side, float down, float* glove) {
    float hold[12];
    handmag::HoldFor(scarhrows::kMag, hold, side);
    float toGun[12];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            toGun[i * 4 + j] = hold[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        toGun[i * 4 + 3] = -(toGun[i * 4] * hold[3] + toGun[i * 4 + 1] * hold[7] + toGun[i * 4 + 2] * hold[11]);
    toGun[7] -= down;
    Compose(kGunPose, toGun, glove);
}

// The glove of that side as a fist on the knob from above (the back of the hand up), its hand's middle at this place on the gun: the left's palm facing
// the gun's left side from above it, the right's reaching over the top to the gun's left (a fist with the real wrist: the turn doesn't matter to the
// take, only the hand's middle and the palm's way).
void GloveAtKnob(int side, const float* place, float* glove) {
    // The gloves' bind space: x across the hand, y along the fingers, z the back of the hand. Laid with the fingers down the gun's left, the palm in.
    const float sx = side == 1 ? -1.0f : 1.0f;
    float inGun[12] = {0.0f, 0.0f, sx, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f};
    float at[3];
    for (int i = 0; i < 3; ++i)
        at[i] = inGun[i * 4] * kHandInGlove[side][0] + inGun[i * 4 + 1] * kHandInGlove[side][1] + inGun[i * 4 + 2] * kHandInGlove[side][2];
    for (int i = 0; i < 3; ++i)
        inGun[i * 4 + 3] = place[i] - at[i];
    Compose(kGunPose, inGun, glove);
}

// The magazine's top on the gun, where the module draws it now.
void TopOnGun(const handmag::Result& r, float* onGun) {
    float top[3];
    for (int i = 0; i < 3; ++i)
        top[i] = r.magPose[i * 4] * scarhrows::kTop[0] + r.magPose[i * 4 + 1] * scarhrows::kTop[1] + r.magPose[i * 4 + 2] * scarhrows::kTop[2] + r.magPose[i * 4 + 3];
    ToGun(top, onGun);
}

void B1B2(int side, const char* rowOut, const char* rowIn) {
    Reset(side);
    handmag::Frame f = Base(side);
    GloveOnMagazine(side, 0.0f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    handmag::Result r = handmag::Update(f);
    const bool grabbed = r.grabbed;
    bool out = false, straight = true;
    float outAt = 0.0f;
    for (int i = 1; i < 60 && !out; ++i) {
        const float down = 0.0025f * i;
        GloveOnMagazine(side, down, f.glove);
        r = handmag::Update(f);
        out = r.pulledOut;
        if (out)
            outAt = down;
        if (r.mag && !out) {
            float top[3];
            TopOnGun(r, top);
            straight = straight && Near(top[0], scarhrows::kTop[0], 1e-3f) && Near(top[2], scarhrows::kTop[2], 1e-3f);
        }
    }
    char what[300];
    std::snprintf(what, sizeof(what), "the %s hand on the seated magazine: taken %d, drawn straight down %d, free %d at %.3f m (its mouth %.3f)", side ? "right" : "left",
                  grabbed, straight, out, outAt, -scarhrows::kMouth);
    Check(grabbed && straight && out && outAt >= -scarhrows::kMouth - 0.001f && outAt < -scarhrows::kMouth + 0.02f, rowOut, what);
    // Let go of away from the gun: it falls. Then a fresh one near the empty well: home by itself.
    f.squeeze = 0.0f;
    handmag::Update(f);
    Reset(side);
    f = Base(side);
    f.wellEmpty = true;
    GloveOnMagazine(side, 0.25f, f.glove);
    handmag::Update(f);
    f.squeeze = 1.0f;
    f.shoulder = true;
    r = handmag::Update(f);
    const bool took = r.took;
    f.shoulder = false;
    bool seated = false, caught = false;
    for (int i = 0; i < 90 && !seated; ++i) {
        const float down = std::max(0.25f - 0.01f * i, 0.0f);
        GloveOnMagazine(side, down, f.glove);
        r = handmag::Update(f);
        caught = caught || r.caught;
        seated = r.seated;
    }
    std::snprintf(what, sizeof(what), "a fresh one (%s hand) at the belly, brought up under the empty well: taken %d, caught %d, seated %d", side ? "right" : "left",
                  took, caught, seated);
    Check(took && caught && seated, rowIn, what);
}

void B3B4(int side, const char* row) {
    Reset(side);
    handmag::Frame f = Base(side);
    // The hand's middle just out from the knob's cap, on the gun's left.
    const float at[3] = {scarhrows::kKnob[0] + 0.03f, scarhrows::kKnob[1], scarhrows::kKnob[2]};
    GloveAtKnob(side, at, f.glove);
    handmag::Update(f);
    f.trigger = 1.0f;
    handmag::Result r = handmag::Update(f);
    const bool taken = r.leverTaken;
    r = handmag::Update(f);
    const bool fist = r.fist;
    float last = 0.0f;
    for (int i = 0; i < 40; ++i) {
        const float back[3] = {at[0], at[1], at[2] - 0.004f * i};
        GloveAtKnob(side, back, f.glove);
        r = handmag::Update(f);
        last = r.leverBack;
    }
    f.trigger = 0.0f;
    r = handmag::Update(f);
    const bool charged = r.leverLet && r.charged;
    // Drawn 3 cm and let go: no round.
    Reset(side);
    f = Base(side);
    GloveAtKnob(side, at, f.glove);
    handmag::Update(f);
    f.trigger = 1.0f;
    handmag::Update(f);
    for (int i = 0; i < 8; ++i) {
        const float back[3] = {at[0], at[1], at[2] - 0.004f * i};
        GloveAtKnob(side, back, f.glove);
        handmag::Update(f);
    }
    f.trigger = 0.0f;
    r = handmag::Update(f);
    const bool short3 = r.leverLet && !r.charged;
    char what[300];
    std::snprintf(what, sizeof(what), "the %s hand's trigger at the knob on the gun's left: taken %d (a fist %d), drawn %.4f m (its travel %.3f), let go: a round "
                                      "chambered %d; drawn 3 cm and let go: none %d", side ? "right" : "left", taken, fist, last, scarhrows::kHandleTravel, charged, short3);
    Check(taken && fist && Near(last, scarhrows::kHandleTravel, 0.002f) && charged && short3, row, what);
}

void B4Mirror() {
    // The right's hold on the magazine is the left's mirrored about its middle (x 0): the glove's place mirrored.
    float left[12], right[12];
    handmag::HoldFor(scarhrows::kMag, left, 0);
    handmag::HoldFor(scarhrows::kMag, right, 1);
    float leftTo[12], rightTo[12];
    GloveOnMagazine(0, 0.0f, leftTo);
    GloveOnMagazine(1, 0.0f, rightTo);
    float lp[3], rp[3], lg[3], rg[3];
    for (int i = 0; i < 3; ++i) {
        lp[i] = leftTo[i * 4] * kHandInGlove[0][0] + leftTo[i * 4 + 1] * kHandInGlove[0][1] + leftTo[i * 4 + 2] * kHandInGlove[0][2] + leftTo[i * 4 + 3];
        rp[i] = rightTo[i * 4] * kHandInGlove[1][0] + rightTo[i * 4 + 1] * kHandInGlove[1][1] + rightTo[i * 4 + 2] * kHandInGlove[1][2] + rightTo[i * 4 + 3];
    }
    ToGun(lp, lg);
    ToGun(rp, rg);
    char what[300];
    std::snprintf(what, sizeof(what), "the hands' middles on the magazine: left (%.4f %.4f %.4f), right (%.4f %.4f %.4f): mirrored about its middle x %.4f",
                  lg[0], lg[1], lg[2], rg[0], rg[1], rg[2], handmag::PartMiddle(scarhrows::kMag));
    Check(Near(lg[0], -rg[0], 0.002f) && Near(lg[1], rg[1], 0.002f) && Near(lg[2], rg[2], 0.002f), "B4", what);
}

// ---------------------------------------------------------------- S: the sources

std::string ReadText(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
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
    const bool row = Has(skin, "scarhrows::kShape, scarhrows::kBodyStart, -1, 0, 0.0f, !scarhrows::kPalmsMeasured, !scarhrows::kEyeMeasured, kOptInScarh, "
                               "!scarhrows::kReloadMeasured,\n     scarhrows::kStandInReload},") ||
                     Has(skin, "scarhrows::kShape, scarhrows::kBodyStart, -1, 0, 0.0f, !scarhrows::kPalmsMeasured, !scarhrows::kEyeMeasured, kOptInScarh, "
                               "!scarhrows::kReloadMeasured,\r\n     scarhrows::kStandInReload},");
    const bool kindOn = Has(skin, "case kOptInScarh:\r\n        return g_scarh.load") || Has(skin, "case kOptInScarh:\n        return g_scarh.load");
    const bool word = Has(skin, "weaponwords::WordAt(line, \"scarh\")") && Has(skin, "if (g_scarh.exchange(scarh != 0) != (scarh != 0))");
    // (On by default since 2026-12-03, the owner's play of it: no line or the weapon.txt gone, the mod's; "scarh 0" the game's own.)
    const bool off = Has(skin, "std::atomic<bool> g_scarh{true};") && Has(skin, "int scarh = 1;") &&
                     Has(skin, "        g_scarh.store(true, std::memory_order_relaxed);");
    const bool gate = Has(skin, "if (kind.palmsLearned && !g_heldPalmsKnown.load(std::memory_order_relaxed))");
    const bool spread = Has(skin, "scarhrows::kSpeed},  // the SCAR-H (scarhrows::kSpreadRow)") &&
                        Has(skin, "scarhrows::kSpreadRow + 1 == m98brows::kSpreadRow");  // (the M98B's row after it since 2026-12-02)
    const bool parts = Has(skin, "{scarhrows::kBody, scarhrows::kIronsCount, scarhrows::kIronsStart},") &&
                       Has(skin, "{scarhrows::kBody, scarhrows::kIronsDepth, scarhrows::kIronsDepth},");
    const bool mag = Has(skin, "constexpr HeldMagBones kScarhBones{.gun = &scarhrows::kMag");
    const bool well = Has(skin, "std::strcmp(shape, \"scarh\") == 0  ? -scarhrows::kMouth");
    const std::string casings = ReadText(src + "\\casings.cpp"), loose = ReadText(src + "\\loose.cpp"), profile = ReadText(src + "\\gunprofile.h"),
                      recoil = ReadText(src + "\\recoilguns.h"), recipes = ReadText(src + "\\shaperecipes.h"), bodies = ReadText(src + "\\gunbodies.h"),
                      sounds = ReadText(tools + "\\gamesounds.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv");
    const bool others = Has(casings, "{\"scarh\", casings::k762, {-0.0175f, 0.0283f, 0.4445f}") &&
                        Has(loose, "{\"scarh\", {-0.0126f, -0.2321f, 0.0651f}, {0.0128f, -0.0864f, 0.1447f}") && Has(profile, "{\"scarh\", \"SCAR-H\"}") &&
                        Has(recoil, "{\"SCAR-H\", \"weapons/scar-h/scar-h\", \"scarh\", recoil::Kind::kRifle, 15030,") &&
                        Has(kick, "SCAR-H\tweapons/scar-h/scar-h\trifle\t15030\tscarh\tphysics") && Has(recipes, "{\"scarh\",") &&
                        Has(bodies, "\"scarh\"");
    // Its clips: gamesounds' cuts at scarhrows.h's own times.
    char cut[4][200];
    std::snprintf(cut[0], sizeof(cut[0]), "{\"mag_out\", \"scarh\", kScarHShort, %.3f, %.3f,", scarhrows::kMagOutFrom, scarhrows::kMagOutTo);
    std::snprintf(cut[1], sizeof(cut[1]), "{\"mag_in\", \"scarh\", kScarHShort, %.3f, %.3f,", scarhrows::kMagInFrom, scarhrows::kMagInTo);
    std::snprintf(cut[2], sizeof(cut[2]), "{\"bolt\", \"scarh\", kScarHLong, %.3f, %.3f,", scarhrows::kBoltFrom, scarhrows::kBoltTo);
    std::snprintf(cut[3], sizeof(cut[3]), "{\"lever\", \"scarh\", kScarLLong, %.3f, %.2f, \"BORROWED\"", scarhrows::kLeverFrom, scarhrows::kLeverTo);
    const bool clips = Has(sounds, cut[0]) && Has(sounds, cut[1]) && Has(sounds, cut[2]) && Has(sounds, cut[3]) &&
                       Has(sounds, "kScarHShort = \"scar-h/scar-h_reload_short_wave\"") && Has(sounds, "kScarHLong = \"scar-h/scar-h_reload_long_wave\"");
    char what[600];
    std::snprintf(what, sizeof(what), "%s: the row opt-in %d, KindOn by its own word %d, the word read alone and said %d, on without the line (scarh 0 off) %d, the magazine by "
                                      "hand only once the palms are learned %d, its spread row 18 (the M98B's after it) %d, its irons with it %d, its magazine's bones %d, "
                                      "its well %d; its casings, loose magazine, name, recoil row, kick row, shape recipe and body %d; its four clips at its times %d",
                  src.c_str(), row, kindOn, word, off, gate, spread, parts, mag, well, others, clips);
    Check(row && kindOn && word && off && gate && spread && parts && mag && well && others && clips, "S1", what);
}

// A source's text with its CRs out (the lines as the compiler reads them), and one function's text in it: from its line to its closing brace's line.
std::string NoCr(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}
std::string Function(const std::string& text, const char* head) {
    const size_t at = text.find(head);
    if (at == std::string::npos)
        return std::string();
    const size_t end = text.find("\n}\n", at);
    return end == std::string::npos ? std::string() : text.substr(at, end + 3 - at);
}
// Where what comes in text after from (npos: not there).
size_t After(const std::string& text, const char* from, const char* what) {
    const size_t a = text.find(from);
    return a == std::string::npos ? std::string::npos : text.find(what, a);
}

// S2: with its word off, an opt-in held gun (the SCAR-H's "scarh", the 870's "pumpbyhand") is one free hands, holsters, pickups and the hands' slot
// don't know, as before its row was added (the review of 2026-12-02: its recoil row's body and its gunbodies.h body made ProfileIdOfRow give its body
// whatever the word said, so a hand's take of a SCAR-H with "scarh" off landed as a known gun's, a squeeze at its shoulder pressed its key, and ammo.cpp
// counted it among the guns whose magazine the hands work). Every way in goes through ProfileIdOfRow (holsters' slots, a take's swap, the switch's
// other gun) or ammo's hand gun bit, and both ask skin::HeldBodyOn, which is KindOn of the opt-in row with that body.
void S2(const std::string& src) {
    const std::string skin = NoCr(ReadText(src + "\\skin.cpp")), hands = NoCr(ReadText(src + "\\hands.cpp")), ammo = NoCr(ReadText(src + "\\ammo.cpp")),
                      recoil = NoCr(ReadText(src + "\\recoilguns.h")), r870 = NoCr(ReadText(src + "\\r870rows.h"));
    if (skin.empty() || hands.empty() || ammo.empty()) {
        Skip("S2", ("no skin.cpp, hands.cpp or ammo.cpp in " + src).c_str());
        return;
    }
    const std::string bodyOn = Function(skin, "bool HeldBodyOn(uint32_t body) {");
    const bool asks = Has(bodyOn, "if (kind.optIn && kind.bodyIndices == body)\n            return KindOn(kind);\n    return true;") &&
                      Has(skin, "static_assert(OptInBodiesOwn(), ");
    const std::string profile = Function(hands, "uint32_t ProfileIdOfRow(const recoilguns::Row* row) {");
    const bool guard = Has(profile, "return body && body->spec && skin::HeldBodyOn(row->body) ? row->body : 0;") &&
                       !Has(profile, "return body && body->spec ? row->body : 0;");
    // (Every reader of a row's knownness: holsters' slots, a take's swap by its name, the switch's other gun, the slot a draw left. Holsters' slots
    // since the launchers' merge: through ProfileIdOfRow, and never Rock and a Hard Place's underbarrel M320 in slot 2, UnderbarrelSlot.)
    const std::string byName = Function(hands, "uint32_t ProfileIdFor(const char* blueprint, bool* noRow = nullptr) {");
    const bool paths = Has(byName, "return ProfileIdOfRow(row);") &&
                       Has(hands, "out[k].known = out[k].carried && ProfileIdOfRow(row) != 0 && !UnderbarrelSlot(k, row);") &&
                       Has(hands, "s.knownId = freetune::On() ? ProfileIdFor(swap.taken.name, &s.noRow) : 0;");
    const bool slot = Has(ammo, "if (g_slotNames[s].handGun && skin::HeldBodyOn(g_slotNames[s].row->body))") &&
                      !Has(ammo, "if (g_slotNames[s].handGun)\n");
    // The two opt-in rows' bodies are their recoil rows' (so HeldBodyOn finds them by the row's body).
    char scarRow[160];
    std::snprintf(scarRow, sizeof(scarRow), "{\"SCAR-H\", \"weapons/scar-h/scar-h\", \"scarh\", recoil::Kind::kRifle, %u,", scarhrows::kBody);
    const bool bodies = Has(recoil, scarRow) && Has(recoil, "{\"870 MCS\", \"weapons/remington870/remington870mcs\", \"r870\", recoil::Kind::kShotgun, 12246,") &&
                        Has(r870, "inline constexpr unsigned kBody = 12246,");
    char what[500];
    std::snprintf(what, sizeof(what), "%s: HeldBodyOn is KindOn of the opt-in row with that body, true for every other %d; ProfileIdOfRow gives 0 for it "
                                      "with its word off %d; holsters' slots, a take's swap and its name all through ProfileIdOfRow %d; ammo's hand gun bit "
                                      "asks it each frame %d; the SCAR-H's and the 870's recoil rows carry their held bodies %d",
                  src.c_str(), asks, guard, paths, slot, bodies);
    Check(asks && guard && paths && slot && bodies, "S2", what);
}

// S3: its reload by hand refused in play till its own reload's hands are fitted (scarhrows::kReloadMeasured; the owner's rule of 2026-12-02: hands from
// the game's own animation, never guessed; the review of 2026-12-02: the M416's hold moved onto its magazine, its release's place and its handle's travel
// derived, were live with "scarh 1"): its row reloadUnfitted, every row with an unfitted magazine refused (UnfittedRowsRefused), HeldMagGun giving none
// for it (so neither X's drop, the hands' take, the handle, the bolt catch nor the mod's count with its hidden round: HeldByHand is HeldMagGun's) but for
// the test word "unfitted 1", read where it stands alone and off without its line.
void S3(const std::string& src) {
    const std::string skin = NoCr(ReadText(src + "\\skin.cpp")), rows = NoCr(ReadText(src + "\\scarhrows.h"));
    if (skin.empty()) {
        Skip("S3", ("no " + src + "\\skin.cpp").c_str());
        return;
    }
    const bool field = Has(skin, "    bool reloadUnfitted = false;\n    bool standInReload = false;\n};") &&
                       Has(skin, "const bool unfitted = k.mag && k.mag->gun && !k.mag->gun->hold;") &&
                       Has(skin, "static_assert(UnfittedRowsRefused(), ") && Has(skin, "static_assert(StandInReloadScarhOnly(), ");
    const std::string magGun = Function(skin, "const handmag::Gun* HeldMagGun() {");
    const size_t refuse = magGun.find("if (kind.reloadUnfitted && !kind.standInReload && !g_unfitted.load(std::memory_order_relaxed)) {");
    // (Its line once a gun: what of it is the game's, what its mesh's, what a stand-in.)
    const bool line = magGun.find("if (kind.reloadUnfitted && kind.standInReload) {") != std::string::npos &&
                      magGun.find("From the \"\n                \"game: its palms at rest and its handle's travel") != std::string::npos &&
                      magGun.find("From its mesh: its magazine's box") != std::string::npos && magGun.find("Stand-ins \"") != std::string::npos;
    const size_t give = magGun.find("return mag ? mag->gun : nullptr;");
    const bool gate = refuse != std::string::npos && give != std::string::npos && refuse < give &&
                      magGun.find("return nullptr;", refuse) < give && Has(skin, "bool HeldByHand() {\n    return HeldMagGun() != nullptr;");
    const bool word = Has(skin, "std::atomic<bool> g_unfitted{false};") && Has(skin, "int unfitted = 0;") &&
                      Has(skin, "weaponwords::WordAt(line, \"unfitted\")") && Has(skin, "if (g_unfitted.exchange(unfitted != 0) != (unfitted != 0))") &&
                      After(skin, "void ReadWeaponSelection()", "WordAt(line, \"unfitted\")") != std::string::npos;
    const bool measured = !scarhrows::kReloadMeasured && scarhrows::kMag.hold == nullptr && scarhrows::kStandInReload &&
                          Has(rows, "static_assert(!kReloadMeasured || (kMag.hold != nullptr");
    char what[800];
    std::snprintf(what, sizeof(what), "%s: its row's reloadUnfitted, every unfitted magazine's row refused but its own on stand-ins (standInReload, the "
                                      "SCAR-H's alone) %d; HeldMagGun refuses an unfitted gun without it before giving its magazine, and HeldByHand is "
                                      "HeldMagGun's %d; its line says the game's, the mesh's and the stand-ins %d; \"unfitted\" read alone, off without its "
                                      "line, said when it changes %d; its reload not measured, its magazine's hand not fitted, on for players on its "
                                      "stand-ins (kStandInReload) %d",
                  src.c_str(), field, gate, line, word, measured);
    Check(field && gate && line && word && measured, "S3", what);
}

// ---------------------------------------------------------------- M: the mesh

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
// A dump's vertices as its draw's triangles use them (each by its heaviest bone, stride 48 or 32), moved by its bones' rest (rest[b], may be null).
bool LoadDraw(const std::string& dir, unsigned count, unsigned start, const float (*rest)[3], int restCount, std::vector<Vertex>& out) {
    const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
    const std::string vb = ReadText(stem + "vb0.bin"), ib = ReadText(stem + "ib.bin"), dump = ReadText(stem + "dump.txt");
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
        if (stride == 48 || stride == 16) {  // (four bone bytes at 8, their weights at 12: the colour passes' and the depth passes'; 32 a rigid draw's)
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

void M1(const std::string& dir) {
    using namespace scarhrows;
    // Its palette at rest, as the dump's vertices go: 0 the trigger, 1 the magazine, 2 the slide, 3 the frame.
    const float body[4][3] = {{kTriggerRest[0], kTriggerRest[1], kTriggerRest[2]}, {kMagRest[0], kMagRest[1], kMagRest[2]},
                              {kSlideRest[0], kSlideRest[1], kSlideRest[2]}, {0, 0, 0}};
    std::vector<Vertex> vs, rounds, depth;
    if (!LoadDraw(dir, kBody, kBodyStart, body, 4, vs) || !LoadDraw(dir, kRoundsCount, kRoundsStart, &kRoundsRest, 1, rounds) ||
        !LoadDraw(dir, kDepth, kDepth, nullptr, 0, depth)) {
        Skip("M1", ("no SCAR-H dumps in " + dir + " (gamesounds --mesh weapons/scar-h/scar-h_1p_mesh --out " + dir + ", then scarhtest --rest " + dir + ")").c_str());
        return;
    }
    int bones[5] = {};
    for (const Vertex& v : vs)
        if (v.bone >= 0 && v.bone < 4)
            ++bones[v.bone];
    for (const Vertex& v : depth)
        if (v.bone == kDepthRounds)
            ++bones[4];
    // The magazine in its own space (the box as HeldMagBones keeps it) and at rest.
    const Box magOwn = BoxOf(vs, [](const Vertex& v) { return v.bone == kMagBone; });
    float ownLo[3], ownHi[3];
    for (int i = 0; i < 3; ++i)
        ownLo[i] = magOwn.lo[i] - kMagRest[i], ownHi[i] = magOwn.hi[i] - kMagRest[i];
    bool magBox = magOwn.n > 0;
    for (int i = 0; i < 3; ++i)
        magBox = magBox && Near(ownLo[i], kBoxMin[i], 0.0006f) && Near(ownHi[i], kBoxMax[i], 0.0006f);
    const Box trigger = BoxOf(vs, [](const Vertex& v) { return v.bone == kTriggerBone; });
    const bool triggerOk = trigger.n > 0 && trigger.hi[0] - trigger.lo[0] < 0.006f && trigger.lo[2] > 0.34f && trigger.hi[2] < 0.39f;
    // The knob: the slide bone's part out of the receiver's left; the carrier's plate: its part on the right, in the port.
    const sidehandles::Handle* h = sidehandles::For("SCAR-H");
    const Box knob = BoxOf(vs, [](const Vertex& v) { return v.bone == kSlideBone && v.p[0] > 0.005f; });
    const Box plate = BoxOf(vs, [](const Vertex& v) { return v.bone == kSlideBone && v.p[0] < 0.0f; });
    const bool knobOk = h && BoxNear(knob, h->knobMin, h->knobMax, 0.0006f);
    const bool plateOk = plate.n > 0 && Near(plate.hi[2], kCarrierFront, 0.0006f) && plate.lo[2] < kPortRear && Near(plate.lo[0], kPort[0], 0.001f);
    // The flash hider's end: the frame's furthest forward, round the bore.
    const Box hider = BoxOf(vs, [](const Vertex& v) { return v.bone == kFrameBone && v.p[2] > 0.812f; });
    const bool muzzleOk = hider.n > 0 && Near(hider.hi[2], kMuzzle[2], 0.0006f) && Near((hider.lo[1] + hider.hi[1]) * 0.5f, kMuzzle[1], 0.0006f);
    // The well's mouth: the inner walls' lowest vertices (x +-0.0131) at its back and its front; the magazine's top's back clears it after kMouth.
    float backY = 1e9f, frontY = 1e9f, backZ = 0.0f, frontZ = 0.0f;
    for (const Vertex& v : vs) {
        if (v.bone != kFrameBone || !Near(std::fabs(v.p[0]), 0.0131f, 0.0004f) || v.p[1] > -0.04f || v.p[1] < -0.07f)
            continue;
        if (v.p[2] < 0.43f && v.p[1] < backY)
            backY = v.p[1], backZ = v.p[2];
        if (v.p[2] > 0.49f && v.p[2] < 0.51f && v.p[1] < frontY)
            frontY = v.p[1], frontZ = v.p[2];
    }
    const float magTopBack = kBoxMax[1] + kMagRest[1] - 0.0027f;  // its body's top at its back (y -0.0053), under its feed lips
    const bool mouthOk = Near(backY, -0.0654f, 0.0006f) && Near(frontY, -0.0537f, 0.0006f) && Near(backY - magTopBack, kMouth, 0.001f);
    // The rounds at the magazine's top, under its lips.
    const Box r = BoxOf(rounds, [](const Vertex&) { return true; });
    const bool roundsOk = r.n > 0 && r.hi[1] < kTop[1] && r.hi[1] > kTop[1] - 0.003f && r.lo[2] > kBoxMin[2] + kMagRest[2];
    char what[900];
    std::snprintf(what, sizeof(what), "its draws (bones' vertices %d %d %d %d, the depth pass's rounds %d); the magazine's own box (%.4f %.4f %.4f)..(%.4f %.4f %.4f) "
                                      "%d; the trigger %d; the knob (%.4f %.4f %.4f)..(%.4f %.4f %.4f) %d; the carrier's plate z %.4f..%.4f x %.4f %d; the flash "
                                      "hider's end z %.4f round y %.4f %d; the well's mouth y %.4f at z %.4f to %.4f at z %.4f, the top's back %.4f under it %d; "
                                      "the rounds' top y %.4f %d",
                  bones[0], bones[1], bones[2], bones[3], bones[4], ownLo[0], ownLo[1], ownLo[2], ownHi[0], ownHi[1], ownHi[2], magBox, triggerOk,
                  knob.lo[0], knob.lo[1], knob.lo[2], knob.hi[0], knob.hi[1], knob.hi[2], knobOk, plate.lo[2], plate.hi[2], plate.lo[0], plateOk,
                  hider.hi[2], (hider.lo[1] + hider.hi[1]) * 0.5f, muzzleOk, backY, backZ, frontY, frontZ, backY - magTopBack, mouthOk, r.hi[1], roundsOk);
    Check(bones[0] > 0 && bones[1] > 0 && bones[2] > 0 && bones[3] > 0 && bones[4] > 0 && magBox && triggerOk && knobOk && plateOk && muzzleOk && mouthOk &&
              roundsOk,
          "M1", what);
}

void M2(const std::string& dir) {
    using namespace scarhrows;
    const std::string irons = dir + "\\gamemesh\\scar_h_sight_1p_mesh";
    std::vector<Vertex> sights, dot;
    if (!LoadDraw(irons, kIronsCount, kIronsStart, nullptr, 0, sights) || !LoadDraw(irons, kIronsDotCount, kIronsDotStart, nullptr, 0, dot)) {
        Skip("M2", ("no irons' dumps in " + irons + " (gamesounds --mesh weapons/scar-h/scar_h_sight_1p_mesh --out " + irons + ")").c_str());
        return;
    }
    // The aperture: the plate's front face (z 0.2830), its hole the vertices within 3 mm of x 0 and 0.1038 up.
    Box hole;
    for (const Vertex& v : sights)
        if (Near(v.p[2], 0.2830f, 0.0003f) && std::fabs(v.p[0]) < 0.0025f && v.p[1] > 0.101f && v.p[1] < 0.106f)
            hole.Add(v.p);
    const Box d = BoxOf(dot, [](const Vertex&) { return true; });
    const float holeY = (hole.lo[1] + hole.hi[1]) * 0.5f, holeZ = 0.28605f, dotY = (d.lo[1] + d.hi[1]) * 0.5f, dotZ = (d.lo[2] + d.hi[2]) * 0.5f;
    const float fall = std::atan((holeY - dotY) / (dotZ - holeZ)) * 57.29578f;
    const float atMuzzle = dotY - (kSights[2] - dotZ) * (holeY - dotY) / (dotZ - holeZ);
    char what[300];
    std::snprintf(what, sizeof(what), "the aperture's hole round y %.4f (%d vertices), the front post's dot (%.4f %.4f): the line %.3f degrees below z (row %.2f), "
                                      "y %.4f at the muzzle (row %.4f)", holeY, hole.n, dotY, dotZ, fall, kUp, atMuzzle, kSights[1]);
    Check(hole.n >= 8 && d.n > 0 && Near(fall, kUp, 0.02f) && Near(atMuzzle, kSights[1], 0.0003f), "M2", what);
}

void M3(const std::string& dir) {
    using namespace scarhrows;
    // The M4A1's own dump (Operation Swordbreaker, 22194/312: frame bone 2, its own vertices on it).
    const float m4Rest[4][3] = {{0.0f, -0.0281f, -0.0296f}, {-0.0176f, -0.0958f, 0.4148f}, {0, 0, 0}, {0.0f, 0.1087f, 0.3382f}};
    const float body[4][3] = {{kTriggerRest[0], kTriggerRest[1], kTriggerRest[2]}, {kMagRest[0], kMagRest[1], kMagRest[2]},
                              {kSlideRest[0], kSlideRest[1], kSlideRest[2]}, {0, 0, 0}};
    std::vector<Vertex> m4, scar;
    if (!LoadDraw(dir, 22194, 312, m4Rest, 4, m4) || !LoadDraw(dir, kBody, kBodyStart, body, 4, scar)) {
        Skip("M3", ("no M4A1 dump (mesh_22194_312_*, the project's own) or SCAR-H dump in " + dir).c_str());
        return;
    }
    // The grips' sections where the right palm lies (y -0.114 +- 4 mm), and the handguards' bottoms.
    const Box gm = BoxOf(m4, [](const Vertex& v) { return v.bone == 2 && std::fabs(v.p[1] + 0.114f) < 0.004f && v.p[2] > 0.18f && v.p[2] < 0.40f && std::fabs(v.p[0]) < 0.02f; });
    const Box gs = BoxOf(scar, [](const Vertex& v) { return v.bone == kFrameBone && std::fabs(v.p[1] + 0.114f) < 0.004f && v.p[2] > 0.18f && v.p[2] < 0.40f && std::fabs(v.p[0]) < 0.02f; });
    // (The M4A1's handguard from behind its rear ring, z 0.4836 to 0.4888, which hangs lower: from z 0.49.)
    const Box hm = BoxOf(m4, [](const Vertex& v) { return v.bone == 2 && v.p[2] > 0.49f && v.p[2] < 0.73f && v.p[1] < 0.0f && v.p[1] > -0.02f && std::fabs(v.p[0]) < 0.02f; });
    const Box hs = BoxOf(scar, [](const Vertex& v) { return v.bone == kFrameBone && v.p[2] > 0.53f && v.p[2] < 0.72f && v.p[1] < 0.0f && v.p[1] > -0.02f && std::fabs(v.p[0]) < 0.02f; });
    const float under = hs.lo[1] - kStandInLeftPalm[1], underM4 = hm.lo[1] - kM4a1LeftPalm[1];
    char what[400];
    std::snprintf(what, sizeof(what), "the grips at the right palm's height: the SCAR-H's z %.4f..%.4f, the M4A1's %.4f..%.4f; the handguards' bottoms y %.4f (z to "
                                      "%.3f) and %.4f: the stand-in left palm %.4f under the SCAR-H's (%.4f under the M4A1's), its z %.3f on the handguard",
                  gs.lo[2], gs.hi[2], gm.lo[2], gm.hi[2], hs.lo[1], hs.hi[2], hm.lo[1], under, underM4, kStandInLeftPalm[2]);
    Check(gs.n > 0 && gm.n > 0 && Near(gs.lo[2], gm.lo[2], 0.001f) && Near(gs.hi[2], gm.hi[2], 0.001f) && under > 0.025f && under < 0.04f &&
              Near(under, underM4, 0.005f) && kStandInLeftPalm[2] > hs.lo[2] && kStandInLeftPalm[2] < hs.hi[2],
          "M3", what);
}

void F1(const std::string& dir) {
    struct Mesh {
        const char* gun;
        const char* folder;
        const char* name;
    };
    const Mesh kMeshes[] = {{"F2000", "f2000_1p_mesh", "weapons/f2000/f2000_1p_mesh"}, {"PDW-R", "magpulpdr_1p_mesh", "weapons/magpulpdr/magpulpdr_1p_mesh"},
                            {"USAS-12", "usas-12_1p_mesh", "weapons/usas-12/usas-12_1p_mesh"}};
    for (const Mesh& m : kMeshes) {
        const sidehandles::Handle* h = sidehandles::For(m.gun);
        const std::string folder = dir + "\\gamemesh\\" + m.folder;
        std::vector<Vertex> vs;
        if (!h || !LoadDraw(folder, h->body, 0, nullptr, 0, vs)) {
            Skip("F1", (std::string("no ") + m.gun + " dump in " + folder + " (gamesounds --mesh " + m.name + " --out " + folder + ")").c_str());
            continue;
        }
        const Box knob = BoxOf(vs, [&](const Vertex& v) { return v.bone == h->slideBone; });
        float lo[3], hi[3];
        for (int i = 0; i < 3; ++i)
            lo[i] = knob.lo[i] + h->slideRest[i], hi[i] = knob.hi[i] + h->slideRest[i];
        char what[300];
        std::snprintf(what, sizeof(what), "the %s's slide bone %d at rest (%.4f %.4f %.4f)..(%.4f %.4f %.4f), %d vertices: its row's knob", m.gun, h->slideBone, lo[0], lo[1],
                      lo[2], hi[0], hi[1], hi[2], knob.n);
        bool ok = knob.n > 0;
        for (int i = 0; i < 3; ++i)
            ok = ok && Near(lo[i], h->knobMin[i], 0.0006f) && Near(hi[i], h->knobMax[i], 0.0006f);
        Check(ok, "F1", what);
    }
}

// --rest <folder>: the SCAR-H's dumps' palettes at rest (the blueprint's skeleton, scarhrows.h), so tools that pose a dump by its palette (gunbodyfit,
// gunshape) have the gun as the game draws it at rest: gamesounds --mesh writes each bone as the identity. The body's bones (0 the trigger, 1 the
// magazine, 2 the slide, 3 the frame at the identity), the depth pass's the same with 4 the rounds, the rounds' own draw's bone 0.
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
            std::printf("scarhtest --rest: no dump %u/%u in %s (gamesounds --mesh weapons/scar-h/scar-h_1p_mesh --out %s first)\n", count, start, dir.c_str(),
                        dir.c_str());
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("scarhtest --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    using namespace scarhrows;
    const float* none = nullptr;
    const std::vector<const float*> body = {kTriggerRest, kMagRest, kSlideRest, none};
    std::vector<const float*> depth = body;
    depth.push_back(kRoundsRest);
    const bool ok = put(kBody, kBodyStart, body) && put(kDepth, kDepth, depth) && put(kRoundsCount, kRoundsStart, {kRoundsRest});
    return ok ? 0 : 1;
}

// This program's own folder's parent's src: the sources it was built from.
// ---------------------------------------------------------------- R: its own recording (the Guillotine run, 2026-12-02)

// build\survey\SCARH_dry.bin (weapon.txt "allrec" while firing): every frame's records of 8 ints (the draw's count, the frame's serial, the eye, its
// start, two counts, ms, the bones), then its bones. The body's (15030/0: 0 the trigger, 1 the magazine, 2 the slide, 3 the frame) and the gloves'
// (13755/15051: the left palm bone 1, the right root 37) each frame. Before the first shot: the game's palms on the frame at rest (the palms' points
// skin.cpp's kRightPalm and kLeftPalm); through the shots: the slide's deepest travel back, each round.
void R1(const std::string& dir) {
    const std::string path = dir + "\\survey\\SCARH_dry.bin";
    FILE* file = nullptr;
    if (fopen_s(&file, path.c_str(), "rb") || !file) {
        Skip("R1", ("no " + path + " (the Guillotine run's recording, build\\survey: run from the project's folder)").c_str());
        return;
    }
    const float kRightPoint[3] = {-0.505f, 1.129f, 0.150f}, kLeftPoint[3] = {0.537f, 1.098f, 0.207f};  // skin.cpp's kRightPalm, kLeftPalm
    auto invert = [](const float* m, float* r) {
        for (int i = 0; i < 3; ++i) {
            const float l2 = m[i] * m[i] + m[4 + i] * m[4 + i] + m[8 + i] * m[8 + i];
            for (int j = 0; j < 3; ++j)
                r[i * 4 + j] = l2 > 0.0f ? m[j * 4 + i] / l2 : 0.0f;
        }
        for (int i = 0; i < 3; ++i)
            r[i * 4 + 3] = -(r[i * 4] * m[3] + r[i * 4 + 1] * m[7] + r[i * 4 + 2] * m[11]);
    };
    auto compose = [](const float* a, const float* b, float* r) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j)
                r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
            r[i * 4 + 3] = a[i * 4] * b[3] + a[i * 4 + 1] * b[7] + a[i * 4 + 2] * b[11] + a[i * 4 + 3];
        }
    };
    auto apply = [](const float* m, const float* q, float* out) {
        for (int i = 0; i < 3; ++i)
            out[i] = m[i * 4] * q[0] + m[i * 4 + 1] * q[1] + m[i * 4 + 2] * q[2] + m[i * 4 + 3];
    };
    // Frame by frame (the serial in the second int), the first 64 MB at most: its first shots are in its first second (8 rounds in 60 MB).
    int head[8], serial = -1;
    bool haveBody = false, haveGloves = false;
    float body[4][12] = {}, left[12] = {}, right[12] = {};
    std::vector<float> bones;
    size_t read = 0;
    bool shot = false, inShot = false;
    float deepest = 0.0f, most = 0.0f, least = 1.0f;
    int shots = 0, restFrames = 0;
    float lastRest[8][2][3] = {};
    auto frameDone = [&] {
        if (!haveBody)
            return;
        float inv[12], s[12];
        invert(body[3], inv);
        compose(inv, body[2], s);
        const float back = scarhrows::kSlideRest[2] - s[11];
        if (back > 0.02f) {
            shot = true;
            inShot = true;
            deepest = std::max(deepest, back);
        } else if (inShot) {
            inShot = false;
            ++shots;
            most = std::max(most, deepest), least = std::min(least, deepest);
            deepest = 0.0f;
        }
        if (!shot && haveGloves) {
            float r[12], l[12];
            compose(inv, right, r);
            compose(inv, left, l);
            float pr[3], pl[3];
            apply(r, kRightPoint, pr);
            apply(l, kLeftPoint, pl);
            std::memmove(lastRest[1], lastRest[0], sizeof(lastRest) - sizeof(lastRest[0]));
            std::memcpy(lastRest[0][0], pr, sizeof(pr));
            std::memcpy(lastRest[0][1], pl, sizeof(pl));
            ++restFrames;
        }
    };
    while (read < (64u << 20) && std::fread(head, 4, 8, file) == 8) {
        const int n = head[7];
        if (n <= 0 || n > 4096)
            break;
        bones.resize(static_cast<size_t>(n) * 12);
        if (std::fread(bones.data(), 48, static_cast<size_t>(n), file) != static_cast<size_t>(n))
            break;
        read += 32 + 48u * static_cast<size_t>(n);
        if (head[1] != serial) {
            frameDone();
            serial = head[1];
            haveBody = haveGloves = false;
        }
        if (head[0] == static_cast<int>(scarhrows::kBody) && head[3] == static_cast<int>(scarhrows::kBodyStart) && n >= 4 && !haveBody) {
            std::memcpy(body, bones.data(), sizeof(body));
            haveBody = true;
        } else if (head[0] == 13755 && head[3] == 15051 && n > 37 && !haveGloves) {
            std::memcpy(left, &bones[12], sizeof(left));
            std::memcpy(right, &bones[37 * 12], sizeof(right));
            haveGloves = true;
        }
    }
    frameDone();
    std::fclose(file);
    const int kept = std::min(restFrames, 8);
    float rest[2][3] = {}, spread = 0.0f, off = 0.0f;
    for (int k = 0; k < kept; ++k)
        for (int h = 0; h < 2; ++h)
            for (int i = 0; i < 3; ++i)
                rest[h][i] += lastRest[k][h][i] / static_cast<float>(kept);
    for (int k = 0; k < kept; ++k)
        for (int h = 0; h < 2; ++h)
            for (int i = 0; i < 3; ++i)
                spread = std::max(spread, std::fabs(lastRest[k][h][i] - rest[h][i]));
    for (int i = 0; i < 3; ++i)
        off = std::max({off, std::fabs(rest[0][i] - scarhrows::kRightPalm[i]), std::fabs(rest[1][i] - scarhrows::kLeftPalm[i])});
    char what[500];
    std::snprintf(what, sizeof(what), "its recording (%zu MB read): the game's palms at rest before the first shot (its last %d frames) right (%.4f %.4f %.4f), left "
                                      "(%.4f %.4f %.4f), %.1f mm still, %.1f mm off the rows; %d rounds, the slide back %.4f to %.4f m each (the row's travel %.3f)",
                  read >> 20, kept, rest[0][0], rest[0][1], rest[0][2], rest[1][0], rest[1][1], rest[1][2], spread * 1000.0f, off * 1000.0f, shots, least, most,
                  scarhrows::kHandleTravel);
    Check(kept >= 3 && spread < 0.001f && off < 0.0015f && shots >= 3 && Near(most, scarhrows::kHandleTravel, 0.001f) && least > 0.12f, "R1", what);
}

// The zoomed eye's row (kHeldEyes): nothing of the gun (not the slide: what its shape keeps) within 1 cm of the game's zoomed line ahead of the eye, so
// its rearZ is the rear of its rail (its top, y 0.074 and up), as the flat tops' rows (the M16A4's, the M4A1's).
void M4(const std::string& dir) {
    using namespace scarhrows;
    const float body[4][3] = {{kTriggerRest[0], kTriggerRest[1], kTriggerRest[2]}, {kMagRest[0], kMagRest[1], kMagRest[2]},
                              {kSlideRest[0], kSlideRest[1], kSlideRest[2]}, {0, 0, 0}};
    std::vector<Vertex> vs;
    if (!LoadDraw(dir, kBody, kBodyStart, body, 4, vs)) {
        Skip("M4", ("no SCAR-H dump (mesh_15030_0_*) in " + dir).c_str());
        return;
    }
    float nearest = 1.0f, nearestZ = 0.0f, railRear = 1.0f;
    int within = 0;
    for (const Vertex& v : vs) {
        if (v.bone == kSlideBone)
            continue;
        const float t = (v.p[2] - kZoomedEye[2]) / kZoomedForward[2];
        const float lx = kZoomedEye[0] + kZoomedForward[0] * t, ly = kZoomedEye[1] + kZoomedForward[1] * t;
        const float d = std::hypot(v.p[0] - lx, v.p[1] - ly);
        if (v.p[2] > kZoomedEye[2] + 0.005f) {
            within += d < 0.01f;
            if (d < nearest)
                nearest = d, nearestZ = v.p[2];
        }
        if (v.bone == kFrameBone && v.p[1] > 0.074f && std::fabs(v.p[0]) < 0.02f)
            railRear = std::min(railRear, v.p[2]);
    }
    char what[300];
    std::snprintf(what, sizeof(what), "the game's zoomed line from (%.3f %.3f %.3f): %d vertices of the gun within 1 cm ahead of the eye, the nearest %.1f mm off (z "
                                      "%.4f); the rail's rear (its top) at z %.4f, the row's rearZ %.3f",
                  kZoomedEye[0], kZoomedEye[1], kZoomedEye[2], within, nearest * 1000.0f, nearestZ, railRear, kRearZ);
    Check(within == 0 && nearest > 0.025f && Near(railRear, kRearZ, 0.001f), "M4", what);
}

// skin.cpp holds the measured rows: the SCAR-H's kHeldKinds row on its measured palms, its kHeldEyes row, the static_assert tying that row to
// kEyeMeasured. (Against skin.cpp from before 2026-12-02's measures: skipped.)
void S4(const std::string& src) {
    const std::string skin = ReadText(src + "\\skin.cpp");
    if (skin.empty()) {
        Skip("S4", ("no " + src + "\\skin.cpp").c_str());
        return;
    }
    if (!Has(skin, "scarhrows::kEyeZ")) {
        Skip("S4", "skin.cpp from before the SCAR-H's measured rows (2026-12-02's Guillotine run)");
        return;
    }
    const bool palms = Has(skin, "{scarhrows::kRightPalm[0], scarhrows::kRightPalm[1], scarhrows::kRightPalm[2]},") &&
                       Has(skin, "{scarhrows::kLeftPalm[0], scarhrows::kLeftPalm[1], scarhrows::kLeftPalm[2]}, &kScarhBones,") &&
                       !Has(skin, "{scarhrows::kStandInRightPalm[0]");
    const bool eye = Has(skin, "{scarhrows::kBody, scarhrows::kEyeZ, scarhrows::kRearZ},") && Has(skin, "static_assert(ScarhEyeRow(),");
    char what[200];
    std::snprintf(what, sizeof(what), "%s\\skin.cpp: the SCAR-H's held row on its measured palms %d; its eye row, tied to kEyeMeasured %d", src.c_str(), palms, eye);
    Check(palms && eye, "S4", what);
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
    T1(), T2();
    B1B2(0, "B1", "B2");
    B3B4(0, "B3");
    B1B2(1, "B4", "B4");
    B3B4(1, "B4");
    B4Mirror();
    S1(src), S2(src), S3(src), S4(src);
    M1(dir), M2(dir), M3(dir), M4(dir), F1(dir);
    R1(dir);
    std::printf("scarhtest: %d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
