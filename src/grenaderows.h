#pragma once
// The M67 held in a hand: the numbers tools/grenadefit.cpp writes (docs/research/grenade-hand.md section 3), a header of its own as kniferows.h is for
// the knife. Every number says where it comes from; a number not yet measured is OWED (kOwed below), and nothing runs from one: grenadedraw.h's hold is
// drawn only with every row it needs measured (HoldReady), the fingers closed onto the body only with the fit's rows (GripReady), the ring on the finger
// only with its own (RingReady). Until then grenades by hand play as before (the hands empty while a grenade is held, its sounds and its throw).
//
// What measures them (the order of work, grenade-hand.md section 10):
//   0. the M67's own mesh, its first LOD as gamesounds --mesh writes it, into the build's m67 folder (with the game NOT running):
//        build\gamesounds.exe --mesh weapons/m67/m67_1p_mesh --out build\m67      (and m67_3p_mesh; --dump weapons/m67/ for the projectile)
//      gives the body's middle and radius, the spoon's line, the pin's axis and length and the ring's hole (kMesh, kOwed[0]);
//   M. the game's own hold: weapon.txt "grenadeprobe 3" and "grenadethrow 0 50 14" (a dud with the game's delays, nobody in the headset): the M67's bone 0
//      and the gloves' palm (bone 32) from the same frames, +0.45 to +0.90 s after the key, into build\m67\record.txt (kOwed[1]);
//   then tools\grenadefit.exe on both meshes and the record: the hold seated by the owner's photos (build\designs\grenade_grip_photos\ball_01..04.jpg),
//   every finger and the thumb closed onto the body, the left hand's mirror chosen by its ring check, written here with --rows (kOwed[2] to [4]).

#include "handpose.h"

namespace grenaderows {

struct Owed {
    const char* what;
    const char* from;
    bool measured;
};
constexpr Owed kOwed[] = {
    {"the M67's mesh: its body's middle and radius, the spoon's line, the pin's axis and straight length, the ring's hole (kMesh)",
     "gamesounds --mesh weapons/m67/m67_1p_mesh --out build\\m67 (step 0: only with the game not running)", false},
    {"the game's own hold: the M67's bone 0 on the game's right palm, bone 32 (kHoldRel's turn), at least 10 frame-paired frames",
     "step M: weapon.txt grenadeprobe 3 and grenadethrow 0 50 14 (build\\m67\\record.txt), then tools\\grenadefit --rows", false},
    {"the seat by the owner's photos and every finger and the thumb closed onto the body (kHoldRel's place, kHandLeft, kHandRight, kContact)",
     "tools\\grenadefit on both meshes and the record (build\\mesh_13755_15051_* the gloves', build\\m67 the M67's)", false},
    {"the ring on the pin hand's index, its last segment (kRingOnIndex)", "tools\\grenadefit", false},
    {"the left hand's mirror: Z1 across the fuze-and-spoon plane, Z2 across the equator (kMirror, kLeftInverted)", "tools\\grenadefit's ring check", false},
};
constexpr int kOwedCount = static_cast<int>(sizeof(kOwed) / sizeof(kOwed[0]));
// The first row owed (nullptr: none).
constexpr const Owed* Missing() {
    for (const Owed& o : kOwed)
        if (!o.measured)
            return &o;
    return nullptr;
}
constexpr bool kMeshMeasured = kOwed[0].measured;
constexpr bool kHoldMeasured = kOwed[0].measured && kOwed[1].measured && kOwed[2].measured;
constexpr bool kRingMeasured = kOwed[3].measured && kOwed[4].measured;
// The hold drawn at all (the M67's mesh and the game's hold seated by the photos).
constexpr bool HoldReady() { return kHoldMeasured; }
// The fingers closed onto it (the fit's own rows: no finger closed from a start value).
constexpr bool GripReady() { return kHoldMeasured; }
// The ring on the finger, falling and lying (else it's drawn with the body while the pin is in, and gone once it's out).
constexpr bool RingReady() { return kHoldMeasured && kRingMeasured; }

// ---- The mesh (kOwed[0]): the M67's first-person mesh in its own space (metres). OWED: the numbers below are its published size (a body 6.4 cm across)
// at the mesh's origin, never drawn from: HoldReady is false till gamesounds' dump measures them.
struct Mesh {
    float centre[3];     // the body's middle
    float radius;        // its body's (the sphere it's taken as for the copy's bounces and the seat)
    float spoonFrom[3];  // the spoon's centre line, from its hinge at the fuze ...
    float spoonTo[3];    // ... to its end along the body
    float pinAxis[3];    // the pin's axis, out of the fuze (unit)
    float pinLength;     // its straight length (m): how far it slides out before it's free
    float ringCentre[3]; // the ring's hole's middle
    float ringNormal[3]; // ... its normal (unit): the ring's own frame for its loose body
    float fuzeAxis[3];   // the fuze's axis (unit), out of the body's top
};
constexpr Mesh kMesh = {{0.0f, 0.0f, 0.0f}, 0.032f, {0.0f, 0.03f, 0.0f}, {0.0f, -0.03f, 0.03f}, {1.0f, 0.0f, 0.0f}, 0.03f,
                        {0.03f, 0.04f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}};

// ---- The hold (kOwed[1], [2]): the M67's bone 0 (its mesh) on the right glove's palm, bone 32 (its bind space): H = inverse(P32) B, its turn the mean of
// the game's own over the steadiest frames of its throw (+0.45 to +0.90 s after the key), seated by the photos (the palm's skin 4 mm off the body, its
// middle 1.0 to 2.0 cm towards the wrist from the knuckles' line, half-way across). OWED: the identity, never drawn from (HoldReady).
// Evidence so far (build\survey\s2_1202\scratch_p4\gthrow_A_111143.txt, gthrow_B1_111211.txt): the game's right palm's middle at (9.5 -3.7 -1.8) cm and
// (10.2 -3.2 -1.7) cm in the M67's mesh space at +0.25 s and +0.5 s of two throws: its mesh's origin about 10.3 cm from the palm (its turn not logged then).
constexpr float kHoldRel[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};
// The roll the photos allowed about the fuze's axis (degrees: the spoon's line into the palm, made only when the game's had it more than 30 off). OWED.
constexpr float kSpoonRoll = 0.0f;

// ---- Either hand (kOwed[4]): the M67's own mirror for the left hand (B = P1 S H Z). Z1, the default: across the plane through its fuze's axis and the
// spoon's centre line (the body and spoon exactly mirrored, the ring on the other end of the pin); Z2 (kLeftInverted): across the body's equator (the
// real left-handed grip, the grenade upside down, the spoon still under the hand, the ring towards the free hand). OWED: Z1 taken across x = 0.
constexpr bool kLeftInverted = false;
constexpr float kMirror[12] = {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};
constexpr float kMirrorInverted[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};
// The ring's own mirror for a ring on the left index (F S K Zring): the same plane as kMirror's while it's Z1.
constexpr const float* kRingMirror = kMirror;
// Whether the fingers have a fit for the inverted hold (Z2): the left's round the body turned over, and the right's own round its upright body (P32 H). The
// one fit there is (kHandLeft, below) closes round the body as Z1 places it, and the right's grip is that fit mirrored (handpose::LeftToRight), which wraps
// the right's own body only while the left's is Z1: with Z2 the left's fingers would pass through a body turned over, and the right's grip would no
// longer match its body (the hands check of int-1209, D3). False: Z2 is never drawn (LeftInverted below), whatever grenades.txt asks.
constexpr bool kInvertedFitted = false;
// The left hand's mirror as drawn: Z2 (kMirrorInverted) only when it's asked for (grenades.txt "lefthold inverted"; with no lefthold line the fitter's
// choice, kLeftInverted) and fitted (kInvertedFitted); else Z1 (kMirror). want: grenade::Settings::leftHold (-1 no line, 0 mirror, 1 inverted).
constexpr bool LeftInverted(int want) { return (want < 0 ? kLeftInverted : want == 1) && kInvertedFitted; }
// Asked for but not fitted: grenades.cpp says why once, as grenades.txt is read.
constexpr bool InvertedRefused(int want) { return (want < 0 ? kLeftInverted : want == 1) && !kInvertedFitted; }

// ---- The fingers (kOwed[2]): the left hand's (the hand in the photos), as handpose::JointPose: each finger's knuckle, middle and last joint towards the
// palm and its turn at the knuckle towards the thumb (degrees); the thumb's spread, out, roll, base, knuckle and last. START VALUES from the photos
// (ball_01..04: the index over the top, the middle and ring round the far side, the little finger under, the thumb's pad on the near side at the body's
// middle height), cross-checked on a sphere of radius 3.2 cm with fingers 0.9 cm thick (segments 4.5, 2.5, 2.0 cm: 51 degrees at the middle joint, 32 at
// the last); the fitter moves each joint from here, 0.25 degrees at a time, at most 25 (the turn 8). OWED: never posed from (GripReady).
// The fit is made on the left glove as it is drawn by default: at the glove's own width with its fingers whole (weapon.txt leftlikeright, leftlike.h:
// PoseJoints at width 1 with its slim 1, or after handpose::Tune("slim", &one, 1)), never on the old 1.15 palm with the fingers at 0.88, as
// lane-lefthand-1209's l9 asks of every hand fitted since. hands.cpp poses these numbers at LeftWidth() and draws them through onSkin, so with
// leftlikeright 0 they go on the old glove.
constexpr handpose::JointPose kHandLeft = {{{35.0f, 55.0f, 35.0f}, {45.0f, 60.0f, 35.0f}, {50.0f, 60.0f, 35.0f}, {55.0f, 60.0f, 35.0f}},
                                           {5.0f, 0.0f, -5.0f, -10.0f},
                                           30.0f,
                                           50.0f,
                                           35.0f,
                                           10.0f,
                                           15.0f,
                                           15.0f};
// The right hand's: always the left's mirrored (handpose::LeftToRight), which wraps the right's own upright body while the left's mirror is Z1, the only
// one drawn till an inverted fit exists (kInvertedFitted: that fit is to bring the right's own with it). Posed for the right glove at its own width and
// slim (hands.cpp RightGlove: freehands.txt rightwidth, 1 1 by default, the fingers whole as fitted and as the right glove's own pose), never at the old
// 0.88 (handpose's own unspecified slim before 2026-12-09; grenadetest q4, l6). (A kHandRightOwn word stood here for the right's own fit with Z2; no
// code read it: taken out with the hands check of int-1209, D3.)

// ---- The ring on the pin hand's index (kOwed[3]): the M67's mesh on the right glove's index, its last segment (bone 31), so the ring's hole sits on the
// finger past its last joint. OWED: the identity, never drawn from (RingReady).
constexpr float kRingOnIndex[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};

// ---- The pin hand's index hooked in the ring (hands.cpp: while it's hooked, sliding the pin out, and while the ring is on it): degrees more at its
// knuckle, middle and last joint than the controller's own curl gives it, about the finger's own axis (handpose::BendFingerJoints, BendRightJoints).
// START VALUES (the design's "about 70 and 40"), bent only while the hold is drawn (HoldReady): pictures pass 2 (H3) tunes them.
constexpr float kPinHook[3] = {0.0f, 70.0f, 40.0f};

// ---- The contact (kOwed[2]): each finger's middle and last segment and the thumb's pad from the body's surface (mm; + outside, - inside), at the start
// values (before) and fitted (after), and the palm's skin off the body. The fit holds when every one is within 1.5 mm, none deeper than 1.5 mm, and the
// palm 2 to 6 mm off (GripTouches). OWED: zeros (the assert below holds them vacuously till the fit is made).
struct Contact {
    float before[5][2];  // [0 the thumb ... 4 the little finger][0 the middle segment (the thumb: its pad), 1 the last]
    float after[5][2];
    float palmBefore, palmAfter;
};
constexpr Contact kContact = {{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}, {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}, 0.0f, 4.0f};
constexpr bool GripTouches() {
    if (!kHoldMeasured)
        return true;  // (owed: nothing posed from it)
    for (int f = 0; f < 5; ++f)
        for (int s = 0; s < 2; ++s)
            if (kContact.after[f][s] > 1.5f || kContact.after[f][s] < -1.5f)
                return false;
    return kContact.palmAfter >= 2.0f && kContact.palmAfter <= 6.0f;
}
static_assert(GripTouches(), "kContact: every finger's middle and last segment and the thumb's pad on the body, the palm 2-6 mm off");

}  // namespace grenaderows
