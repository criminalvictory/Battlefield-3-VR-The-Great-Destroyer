// Each hand its own side, offline: the standing test of the hands check of 2026-12-09 (docs/research/hands-check.md). The two gloves are drawn by two sets of
// bones (the left's 0-22, the right's 23-44) that are each other's mirror image across the bind space's x = 0, and every hold, table and place a hand is
// given goes onto one of them as that side's own or as the other side's mirrored (handpose::Mirror, S m S, which keeps a turn a turn). A slip anywhere (a
// table flipped onto the wrong glove, a twin map off by one, a mirror composed on one side only, a module reading the other hand's input) draws a left
// hand where a right one should be: inside out, a right hand on the left arm, or one hand moving with the other's trigger. None of that can be seen
// without the headset; these rows hold what can be held without the game, from the drawn points themselves, never by assuming the mirror the code under
// test uses. What needs the game (the palettes and culling bound per draw, which controller the runtime calls left, the meshes and recordings, the look)
// is the in-game sheet's (hands-check.md section 4).
//
// The thumb-side sign s of a posed hand, from its drawn points: s = sign((thumb base - middle knuckle) . (a x n)), a from the hand's middle to its middle
// finger's knuckle, n the palm bone's turn on that glove's own bind palm normal (the left's handpose::PalmNormal, checked in A2 against its own curl; the
// right's from its own joints and the axis its middle finger bends about, RightAxes). (The check's plan had a run from the knuckle to the fingertip, which in
// a fist turns back past the palm's normal and flips s with no mirror anywhere; the knuckle's line from the hand's middle lies in the palm in every
// finger state.) Every row compares against the two signs A2 finds; which of them is "left" on the screen is the in-game sheet's picture P0.
//   A1  the twin maps one to one, each the other's inverse (the palm 1 and 32, the index's last 15 and 31, the wrist 0 and 37; the cuff's 4 and 5 both 44)
//   A2  s of each glove's own bind joints: opposite, each well defined; each bind palm normal on the side its own middle finger starts to curl to
//   A3  the right's joints the left's mirrored: within 10 mm (its own mesh's, handpose.cpp's "within 9 mm"; not the plan's 3.5 mm, which is its
//       bones' vertices', not its joints'), each nearer its own twin than any other
//   B1  the free left (Pose) at 1/1 and at the old 1.15/0.88 over 12 finger states: every bone's determinant above 0, s the left's
//   B2  the free right (PoseRight) at 1 and 1.15: LeftToRight(Pose) bit for bit, every determinant above 0, s the right's
//   B3  every left-layout table, as made and through leftlike::Skinned, on the left, and its LeftToRight on the right; the M67's grip (grenaderows.h
//       kHandLeft through PoseJoints) too; the SCAR-H's hook fingers once scarhhook.h is here (lane-scarhlever-1209: a note while it isn't)
//   B4  every right-layout table (the knife's hold and its firm grip, Dima's machete's hold and its firm grip, the M224's right hand): as made on the
//       right, RightToLeft on the left
//   B5  RightToLeft(LeftToRight(T)) is T bit for bit (the cuff's 5 comes back as 4, its one twin); the M67's pin hook bends only the index's last two
//       bones (31 and 38 on the right, 15 and 19 on the left)
//   B6  the bare arms (barehold::kBareGlove): no bone paired across sides, each glove bone once, the two sides' glove bones each other's twins
//   B7  Dima's gloves (dimaarms::kMarineGloves): his left 47-74 for entries 0-22, his right 121-147 for 23-44
//   B8  every finger table and magazine, lever, lid or base hold in src\magposes.h, src\magposes\*.h, src\*rows.h and the other pose headers is one of
//       B3's, B4's or C4's (a wider l9: a table added there fails this until it's added here; the AS Val's, the twelve base grips', the machete's
//       and the street guns' are, merged into int-1209 on 2026-12-09); a lane's file not on this branch is a note
//   C1  knifehand::Place either side: a turn (determinant 1 within 1e-3), the left's tip and edge the right's mirrored
//   C2  the M67 in a hand (BodyInHand, Z1 and Z2): its middle on the drawn palm's middle within 0.5 mm, palms posed at 1.15/0.88 and 1/1, either hand
//   C3  the ring on the drawn index's tip within 0.5 mm (RingPose on 15 and 31), the fingers at 0.88 and 1
//   C4  every held gun's magazine (held by its middle and, where the gun has the base grip, by its base: HoldFor's base), lever and lid, both hands
//       (the AS Val's and the street guns' too): the right's hold the left's mirrored about the part's middle (MirrorHold), the gloves on it each
//       other's mirror image and a turn each; a lever off the gun's middle never a mirrored table (the right's a fist with its real wrist)
//   C5  the M416's magazine (pouch), C6 the grenade launcher's holds (GloveFor, DrawnGloveFor), C7 a shell's pinch (shellload): each hand's glove the
//       other's mirror image, a turn
//   C8  the SCAR-H's hooks (scarhhook.h: a note while it isn't here)
//   C9  the knife's stand-in left (knifehand::Mirror of the right's place) a turn; C10 the right glove's line-up (the left's, S offset S) a turn
//   D1  grasp.h over freetest's rounds 1, 12 and 14 at 72 Hz: the hand-overs in the round's order, and on every frame its outputs the holding side's
//       (fireHand, armed, spent, the events), never the side that let go
//   D2  handmag::Update with the hand at work changed while the last one has something (the AN-94's magazine): the old side's let-go on the switch
//       frame, the new side's from the next, its held grip taking nothing till it opens; the base grip (lane-magbase-1209, the AN-94 with its base
//       tables as skin.cpp has it, "magbase 1" on, as 0.1.22's default was): a fresh one from the belly and the seated one taken low are held by
//       their base in the old hand (Result::byBase, BaseHeld), dropped at the switch (BaseHeld false from the switch frame, no byBase on the new
//       side's frames) and the new hand's own take its own: by the middle where it closes at the middle grip's place, by the base where it closes
//       at the base grip's
//   D3  knifehand::Step: the knife drawn by the other hand is in the new hand that frame, or nowhere (the new hand unseen), never the old
//   D4  grenade::Update: a take by either hand sets side and pinSide = 1 - side, every frame while held; the other hand's squeeze changes nothing
//   D5  m320::Update and shellload::Update: the hand at work the one not holding the gun, on the very frame the gun changes hands
//   D6  no cross-talk: one hand's input changed, the other's outputs bit for bit (grasp, grenade, m320)
//   E1-E6 the source read as text (brittle by design: a change there is looked at with these rows): input.cpp's hand paths left then right;
//       hands.cpp's gloves each from its own controller (the right's line-up the left's mirrored) and side 0's inputs only into the left's fingers;
//       skin.cpp's gloves' roles 23 'L' then 22 'R'; DrawArms and DrawLauncherRig (by PlaceOnRig), 'L' only left data and 'R' only right; DrawKnifePart and
//       M67PartsNow by their side's own glove or nowhere; MirroredFaces only for the port cover's two draws and KeepOutOfGunRight's mirrored glove
//       never in a palette (a new draw with a determinant of -1 goes into E6 with its culling flip).
// Run from the worktree's root (B8 and the E rows read src\). Prints PASS or FAIL per row and a note for each thing not on this branch; the exit code
// is the failures.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <windows.h>

#include "../src/ammozone.h"
#include "../src/asvalrows.h"
#include "../src/barehold.h"
#include "../src/dimaarms.h"
#include "../src/f2000rows.h"
#include "../src/freetest.h"
#include "../src/g36crows.h"
#include "../src/grasp.h"
#include "../src/grenade.h"
#include "../src/grenadedraw.h"
#include "../src/grenaderows.h"
#include "../src/gunprofile.h"
#include "../src/handmag.h"
#include "../src/handpose.h"
#include "../src/knifehand.h"
#include "../src/kniferows.h"
#include "../src/leftlike.h"
#include "../src/m224hold.h"
#include "../src/m249rows.h"
#include "../src/m320.h"
#include "../src/m320carry.h"
#include "../src/magposes.h"
#include "../src/p90rows.h"
#include "../src/pistolposes.h"
#include "../src/pkprows.h"
#include "../src/pouch.h"
#include "../src/r870rows.h"
#include "../src/rocketposes.h"
#include "../src/saiga12krows.h"
#include "../src/scarhrows.h"
#include "../src/sg553rows.h"
#include "../src/shellload.h"
#include "../src/shellposes.h"

namespace {

int g_checks = 0, g_failed = 0, g_notes = 0;

void Check(const char* id, bool ok, const char* format, ...) {
    char text[4096];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    ++g_checks;
    g_failed += !ok;
    std::printf("%-4s %s  %s\n", id, ok ? "PASS" : "FAIL", text);
}

void Note(const char* id, const char* format, ...) {
    char text[2048];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    ++g_notes;
    std::printf("%-4s note  %s\n", id, text);
}

constexpr float kDt = 1.0f / 72.0f;

// ---- Poses: 3x4, three rows rotation | translation ----
using M = std::array<float, 12>;
using LeftTable = float[handpose::kBones][12];
using RightTable = float[handpose::kRightBones][12];

M Id() { return M{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0}; }
M Mul(const M& a, const M& b) {
    M o{};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            o[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j] + (j == 3 ? a[i * 4 + 3] : 0.0f);
    return o;
}
M Inv(const M& m) {  // rigid
    M o{};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            o[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        o[i * 4 + 3] = -(o[i * 4] * m[3] + o[i * 4 + 1] * m[7] + o[i * 4 + 2] * m[11]);
    return o;
}
M Load(const float* p) {
    M m;
    std::memcpy(m.data(), p, sizeof(float) * 12);
    return m;
}
std::array<float, 3> Apply(const M& m, const float* p) {
    return {m[0] * p[0] + m[1] * p[1] + m[2] * p[2] + m[3], m[4] * p[0] + m[5] * p[1] + m[6] * p[2] + m[7], m[8] * p[0] + m[9] * p[1] + m[10] * p[2] + m[11]};
}
M Moved(M m, const float* by) {
    m[3] += by[0], m[7] += by[1], m[11] += by[2];
    return m;
}
float Det(const float* m) {
    return m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
}
float MaxDiff(const float* a, const float* b) {
    float d = 0.0f;
    for (int i = 0; i < 12; ++i)
        d = std::max(d, std::fabs(a[i] - b[i]));
    return d;
}
float MaxDiff(const M& a, const M& b) { return MaxDiff(a.data(), b.data()); }
float Dist(const float* a, const float* b) {
    const float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    return std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}
const M kS{-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};  // the mirror across x = 0 (the gloves' bind spaces, a gun's middle plane, the view's middle)
M SmS(const M& m) { return Mul(kS, Mul(m, kS)); }
// The mirror across the plane x = middle of a part's own frame (handmag::MirrorHold's Mc).
M MirrorAbout(float middle) { return M{-1, 0, 0, 2.0f * middle, 0, 1, 0, 0, 0, 0, 1, 0}; }
// A turn by angle (radians) about an axis, at a place.
M Turned(const float* axis, float angle, float x, float y, float z) {
    const float l = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    const float a = axis[0] / l, b = axis[1] / l, c = axis[2] / l, co = std::cos(angle), si = std::sin(angle), t = 1.0f - co;
    return M{t * a * a + co,     t * a * b - si * c, t * a * c + si * b, x, t * a * b + si * c, t * b * b + co,     t * b * c - si * a, y,
             t * a * c - si * b, t * b * c + si * a, t * c * c + co,     z};
}
void Sub3(const float* a, const float* b, float* o) { o[0] = a[0] - b[0], o[1] = a[1] - b[1], o[2] = a[2] - b[2]; }
float Dot3(const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
void Cross3(const float* a, const float* b, float* o) { o[0] = a[1] * b[2] - a[2] * b[1], o[1] = a[2] * b[0] - a[0] * b[2], o[2] = a[0] * b[1] - a[1] * b[0]; }
float Len3(const float* v) { return std::sqrt(Dot3(v, v)); }
void ApplyF(const float* m, const float* p, float* o) {
    for (int i = 0; i < 3; ++i)
        o[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
}
void TurnF(const float* m, const float* v, float* o) {
    for (int i = 0; i < 3; ++i)
        o[i] = m[i * 4] * v[0] + m[i * 4 + 1] * v[1] + m[i * 4 + 2] * v[2];
}

// ---- The thumb-side sign (A2) ----
struct Anchor {
    int palm = -1, knuckle = -1, thumb = -1;  // the bones carrying the points, in a table's own numbering (the left's 0-22, the right's bone - 23)
    float middle[3] = {}, knuckleAt[3] = {}, thumbAt[3] = {}, normal[3] = {};
};
Anchor g_anchor[2];
float g_sign[2] = {};  // A2's s of each glove's own bind joints

int Bones(int side) { return side == 0 ? handpose::kBones : handpose::kRightBones; }
int FingerOfSide(int side, int b) { return side == 0 ? handpose::FingerOf(b) : handpose::kRightFinger[b]; }
void PivotOfSide(int side, int b, float* out) {
    if (side == 0)
        handpose::Pivot(b, out);
    else
        handpose::PivotRight(b + handpose::kRightFirst, out);
}
// The bone of that glove's finger turning about the point nearest p (the joint nearer the palm of the bone that carries what's past it), and how far.
int BoneAbout(int side, int finger, const float* p, float* off) {
    int best = -1;
    float bestD = 1e9f;
    for (int b = 0; b < Bones(side); ++b) {
        if (FingerOfSide(side, b) != finger)
            continue;
        float pivot[3];
        PivotOfSide(side, b, pivot);
        const float d = Dist(pivot, p);
        if (d < bestD)
            best = b, bestD = d;
    }
    *off = bestD;
    return best;
}
// s of a table of one glove's bone moves, as a cosine: the thumb's offset from the knuckle against a x n.
float SideOf(int side, const float (*bones)[12]) {
    const Anchor& a = g_anchor[side];
    float mid[3], kn[3], th[3], n[3], along[3], across[3], toThumb[3];
    ApplyF(bones[a.palm], a.middle, mid);
    ApplyF(bones[a.knuckle], a.knuckleAt, kn);
    ApplyF(bones[a.thumb], a.thumbAt, th);
    TurnF(bones[a.palm], a.normal, n);
    Sub3(kn, mid, along);
    Cross3(along, n, across);
    Sub3(th, kn, toThumb);
    const float l = Len3(across) * Len3(toThumb);
    return l > 0.0f ? Dot3(toThumb, across) / l : 0.0f;
}
// A table drawn on its side: every bone's determinant above 0, and s that side's (well defined: at least 0.1 of the way).
struct SideCheck {
    bool ok = true;
    float leastDet = 1e9f, leastS = 1e9f;
    std::string first;
};
void OnSide(SideCheck& c, int side, const float (*bones)[12], const char* what) {
    bool ok = true;
    for (int b = 0; b < Bones(side); ++b) {
        const float d = Det(bones[b]);
        c.leastDet = std::min(c.leastDet, d);
        ok = ok && std::isfinite(d) && d > 0.0f;
    }
    const float s = SideOf(side, bones);
    const float along = s * (g_sign[side] > 0.0f ? 1.0f : -1.0f);
    c.leastS = std::min(c.leastS, along);
    ok = ok && along > 0.1f;
    if (!ok && c.ok)
        c.first = what;
    c.ok = c.ok && ok;
}

// ---- Every hand's table (B3, B4, B8) ----
struct Named {
    const char* file;  // its header, as B8's scan names it
    const char* name;  // its name there (a table of keys: name[key])
    const float (*table)[12];
};
// The left glove's layout (bones 0-22).
const Named kLeftTables[] = {
    {"src/magposes/aek971.h", "kAek971Fingers", magposes::kAek971Fingers},
    {"src/magposes/aek971_lever.h", "kAek971LeverFingers", magposes::kAek971LeverFingers},
    {"src/magposes/aek971_lever_under.h", "kAek971LeverUnderFingers", magposes::kAek971LeverUnderFingers},
    {"src/magposes/ak74.h", "kAk74Fingers", magposes::kAk74Fingers},
    {"src/magposes/ak74_lever.h", "kAk74LeverFingers", magposes::kAk74LeverFingers},
    {"src/magposes/ak74_lever_under.h", "kAk74LeverUnderFingers", magposes::kAk74LeverUnderFingers},
    {"src/magposes/aks74u.h", "kAks74uFingers", magposes::kAks74uFingers},
    {"src/magposes/aks74u_lever.h", "kAks74uLeverFingers", magposes::kAks74uLeverFingers},
    {"src/magposes/aks74u_lever_under.h", "kAks74uLeverUnderFingers", magposes::kAks74uLeverUnderFingers},
    {"src/magposes/an94.h", "kAn94Fingers", magposes::kAn94Fingers},
    {"src/magposes/an94_lever.h", "kAn94LeverFingers", magposes::kAn94LeverFingers},
    {"src/magposes/an94_lever_under.h", "kAn94LeverUnderFingers", magposes::kAn94LeverUnderFingers},
    {"src/magposes/g3a3.h", "kG3a3Fingers", magposes::kG3a3Fingers},
    {"src/magposes/g3a3_lever.h", "kG3a3LeverFingers", magposes::kG3a3LeverFingers},
    {"src/magposes/kh2002.h", "kKh2002Fingers", magposes::kKh2002Fingers},
    {"src/magposes/kh2002_lever.h", "kKh2002LeverFingers", magposes::kKh2002LeverFingers},
    {"src/magposes/m16a4.h", "kM16a4Fingers", magposes::kM16a4Fingers},
    {"src/magposes/m16a4_lever.h", "kM16a4LeverFingers", magposes::kM16a4LeverFingers},
    {"src/magposes/m240.h", "kM240Fingers", magposes::kM240Fingers},
    {"src/magposes/m240_belt.h", "kBeltPinchFingers", magposes::kBeltPinchFingers},
    {"src/magposes/m240_lever_over.h", "kM240LeverOverFingers", magposes::kM240LeverOverFingers},
    {"src/magposes/m240_lever_under.h", "kM240LeverUnderFingers", magposes::kM240LeverUnderFingers},
    {"src/magposes/m240_lid.h", "kM240LidFingers", magposes::kM240LidFingers},
    {"src/magposes/m249.h", "kM249Fingers", magposes::kM249Fingers},
    {"src/magposes/m249_lever_over.h", "kM249LeverOverFingers", magposes::kM249LeverOverFingers},
    {"src/magposes/m249_lever_under.h", "kM249LeverUnderFingers", magposes::kM249LeverUnderFingers},
    {"src/magposes/m249_lid.h", "kM249LidFingers", magposes::kM249LidFingers},
    {"src/magposes/m4a1.h", "kM4a1Fingers", magposes::kM4a1Fingers},
    {"src/magposes/m4a1_lever.h", "kM4a1LeverFingers", magposes::kM4a1LeverFingers},
    {"src/magposes/mk11.h", "kMk11Fingers", magposes::kMk11Fingers},
    {"src/magposes/mk11_lever.h", "kMk11LeverFingers", magposes::kMk11LeverFingers},
    {"src/magposes/pkp.h", "kPkpFingers", magposes::kPkpFingers},
    {"src/magposes/pkp_lever_over.h", "kPkpLeverOverFingers", magposes::kPkpLeverOverFingers},
    {"src/magposes/pkp_lever_under.h", "kPkpLeverUnderFingers", magposes::kPkpLeverUnderFingers},
    {"src/magposes/pkp_lid.h", "kPkpLidFingers", magposes::kPkpLidFingers},
    {"src/magposes/rpk.h", "kRpkFingers", magposes::kRpkFingers},
    {"src/magposes/rpk_lever_over.h", "kRpkLeverOverFingers", magposes::kRpkLeverOverFingers},
    {"src/magposes/rpk_lever_under.h", "kRpkLeverUnderFingers", magposes::kRpkLeverUnderFingers},
    {"src/magposes/saiga12k.h", "kSaiga12kFingers", magposes::kSaiga12kFingers},
    {"src/magposes/saiga12k_lever.h", "kSaiga12kLeverFingers", magposes::kSaiga12kLeverFingers},
    {"src/magposes/saiga12k_lever_under.h", "kSaiga12kLeverUnderFingers", magposes::kSaiga12kLeverUnderFingers},
    {"src/magposes/ump45.h", "kUmp45Fingers", magposes::kUmp45Fingers},
    {"src/magposes/ump45_lever.h", "kUmp45LeverFingers", magposes::kUmp45LeverFingers},
    {"src/magposes/fim92_flap.h", "kFim92LiftFingers[0]", magposes::kFim92LiftFingers[0]},
    {"src/magposes/fim92_flap.h", "kFim92LiftFingers[1]", magposes::kFim92LiftFingers[1]},
    {"src/magposes/fim92_flap.h", "kFim92LiftFingers[2]", magposes::kFim92LiftFingers[2]},
    {"src/magposes/fim92_flap.h", "kFim92LiftFingers[3]", magposes::kFim92LiftFingers[3]},
    {"src/magposes/fim92_flap.h", "kFim92LiftFingers[4]", magposes::kFim92LiftFingers[4]},
    {"src/magposes/fim92_flap.h", "kFim92LiftFingers[5]", magposes::kFim92LiftFingers[5]},
    {"src/magposes/fim92_flap.h", "kFim92LiftFingers[6]", magposes::kFim92LiftFingers[6]},
    {"src/shellposes.h", "kFingers", shellposes::kFingers},
    {"src/rocketposes.h", "kFingers", rocketposes::kFingers},
    {"src/m320carry.h", "kFingers", m320carry::kFingers},
    {"src/pistolposes.h", "kCarry", pistolposes::kCarry},
    {"src/pistolposes.h", "kFlat", pistolposes::kFlat},
    {"src/pistolposes.h", "kSeated", pistolposes::kSeated},
    {"src/pistolposes.h", "kGamePinch", pistolposes::kGamePinch},
    {"src/pistolposes.h", "kCarryG2", pistolposes::kCarryG2},
    {"src/pistolposes.h", "kSlide", pistolposes::kSlide},
    {"src/pistolposes.h", "kSlideLeft", pistolposes::kSlideLeft},
    {"src/pistolposes.h", "kSlidePinch", pistolposes::kSlidePinch},
    {"src/m224hold.h", "kLeftHand", m224hold::kLeftHand},
    // Merged into int-1209 on 2026-12-09: the AS Val's magazine and levers (lane-asval-1209) and every gun's magazine held by its base (lane-magbase-1209).
    {"src/magposes/asval.h", "kAsValFingers", magposes::kAsValFingers},
    {"src/magposes/asval_lever.h", "kAsValLeverFingers", magposes::kAsValLeverFingers},
    {"src/magposes/asval_lever_under.h", "kAsValLeverUnderFingers", magposes::kAsValLeverUnderFingers},
    {"src/magposes/aek971_base.h", "kAek971BaseFingers", magposes::kAek971BaseFingers},
    {"src/magposes/ak74_base.h", "kAk74BaseFingers", magposes::kAk74BaseFingers},
    {"src/magposes/aks74u_base.h", "kAks74uBaseFingers", magposes::kAks74uBaseFingers},
    {"src/magposes/an94_base.h", "kAn94BaseFingers", magposes::kAn94BaseFingers},
    {"src/magposes/g3a3_base.h", "kG3a3BaseFingers", magposes::kG3a3BaseFingers},
    {"src/magposes/kh2002_base.h", "kKh2002BaseFingers", magposes::kKh2002BaseFingers},
    {"src/magposes/m16a4_base.h", "kM16a4BaseFingers", magposes::kM16a4BaseFingers},
    {"src/magposes/m4a1_base.h", "kM4a1BaseFingers", magposes::kM4a1BaseFingers},
    {"src/magposes/mk11_base.h", "kMk11BaseFingers", magposes::kMk11BaseFingers},
    {"src/magposes/rpk_base.h", "kRpkBaseFingers", magposes::kRpkBaseFingers},
    {"src/magposes/saiga12k_base.h", "kSaiga12kBaseFingers", magposes::kSaiga12kBaseFingers},
    {"src/magposes/ump45_base.h", "kUmp45BaseFingers", magposes::kUmp45BaseFingers},
    // The AS Val's held by its base (lane-asvalmag-1209, 2026-12-09 evening, fitted with the twelve's refit: the magazine standing on the palm).
    {"src/magposes/asval_base.h", "kAsValBaseFingers", magposes::kAsValBaseFingers},
    // Merged into int-1209 on 2026-12-09 too: Comrades' street guns' magazines and levers (lane-streetguns-1209: the F2000's, the SG 553's, the
    // G36C's and the P90's; the MP7 has none while its reload by hand waits, mp7rows.h kReloadMeasured).
    {"src/magposes/f2000.h", "kF2000Fingers", magposes::kF2000Fingers},
    {"src/magposes/f2000_lever.h", "kF2000LeverFingers", magposes::kF2000LeverFingers},
    {"src/magposes/f2000_lever_under.h", "kF2000LeverUnderFingers", magposes::kF2000LeverUnderFingers},
    {"src/magposes/sg553.h", "kSg553Fingers", magposes::kSg553Fingers},
    {"src/magposes/sg553_lever.h", "kSg553LeverFingers", magposes::kSg553LeverFingers},
    {"src/magposes/sg553_lever_under.h", "kSg553LeverUnderFingers", magposes::kSg553LeverUnderFingers},
    {"src/magposes/g36c.h", "kG36cFingers", magposes::kG36cFingers},
    {"src/magposes/g36c_lever.h", "kG36cLeverFingers", magposes::kG36cLeverFingers},
    {"src/magposes/p90.h", "kP90Fingers", magposes::kP90Fingers},
    {"src/magposes/p90_lever.h", "kP90LeverFingers", magposes::kP90LeverFingers},
};
// The right glove's layout (bones 23-44, [bone - 23]).
const Named kRightTables[] = {
    {"src/kniferows.h", "kHoldHand", kniferows::kHoldHand},
    {"src/kniferows.h", "kMacheteHoldHand", kniferows::kMacheteHoldHand},  // (Dima's machete, lane-machete-1209)
    {"src/m224hold.h", "kRightHand", m224hold::kRightHand},
};
// The holds a glove's place is put on (C4 reaches them through each gun; B8 checks each is one of these).
struct NamedHold {
    const char* file;
    const char* name;
    const float* hold;
};
const NamedHold kHolds[] = {
    {"src/magposes/aek971.h", "kAek971Hold", magposes::kAek971Hold},
    {"src/magposes/aek971_lever.h", "kAek971LeverHold", magposes::kAek971LeverHold},
    {"src/magposes/aek971_lever_under.h", "kAek971LeverUnderHold", magposes::kAek971LeverUnderHold},
    {"src/magposes/ak74.h", "kAk74Hold", magposes::kAk74Hold},
    {"src/magposes/ak74_lever.h", "kAk74LeverHold", magposes::kAk74LeverHold},
    {"src/magposes/ak74_lever_under.h", "kAk74LeverUnderHold", magposes::kAk74LeverUnderHold},
    {"src/magposes/aks74u.h", "kAks74uHold", magposes::kAks74uHold},
    {"src/magposes/aks74u_lever.h", "kAks74uLeverHold", magposes::kAks74uLeverHold},
    {"src/magposes/aks74u_lever_under.h", "kAks74uLeverUnderHold", magposes::kAks74uLeverUnderHold},
    {"src/magposes/an94.h", "kAn94Hold", magposes::kAn94Hold},
    {"src/magposes/an94_lever.h", "kAn94LeverHold", magposes::kAn94LeverHold},
    {"src/magposes/an94_lever_under.h", "kAn94LeverUnderHold", magposes::kAn94LeverUnderHold},
    {"src/magposes/g3a3.h", "kG3a3Hold", magposes::kG3a3Hold},
    {"src/magposes/g3a3_lever.h", "kG3a3LeverHold", magposes::kG3a3LeverHold},
    {"src/magposes/kh2002.h", "kKh2002Hold", magposes::kKh2002Hold},
    {"src/magposes/kh2002_lever.h", "kKh2002LeverHold", magposes::kKh2002LeverHold},
    {"src/magposes/m16a4.h", "kM16a4Hold", magposes::kM16a4Hold},
    {"src/magposes/m16a4_lever.h", "kM16a4LeverHold", magposes::kM16a4LeverHold},
    {"src/magposes/m240.h", "kM240Hold", magposes::kM240Hold},
    {"src/magposes/m240_belt.h", "kBeltPinchHold", magposes::kBeltPinchHold},
    {"src/magposes/m240_lever_over.h", "kM240LeverOverHold", magposes::kM240LeverOverHold},
    {"src/magposes/m240_lever_under.h", "kM240LeverUnderHold", magposes::kM240LeverUnderHold},
    {"src/magposes/m240_lid.h", "kM240LidHold", magposes::kM240LidHold},
    {"src/magposes/m249.h", "kM249Hold", magposes::kM249Hold},
    {"src/magposes/m249_lever_over.h", "kM249LeverOverHold", magposes::kM249LeverOverHold},
    {"src/magposes/m249_lever_under.h", "kM249LeverUnderHold", magposes::kM249LeverUnderHold},
    {"src/magposes/m249_lid.h", "kM249LidHold", magposes::kM249LidHold},
    {"src/magposes/m4a1.h", "kM4a1Hold", magposes::kM4a1Hold},
    {"src/magposes/m4a1_lever.h", "kM4a1LeverHold", magposes::kM4a1LeverHold},
    {"src/magposes/mk11.h", "kMk11Hold", magposes::kMk11Hold},
    {"src/magposes/mk11_lever.h", "kMk11LeverHold", magposes::kMk11LeverHold},
    {"src/magposes/pkp.h", "kPkpHold", magposes::kPkpHold},
    {"src/magposes/pkp_lever_over.h", "kPkpLeverOverHold", magposes::kPkpLeverOverHold},
    {"src/magposes/pkp_lever_under.h", "kPkpLeverUnderHold", magposes::kPkpLeverUnderHold},
    {"src/magposes/pkp_lid.h", "kPkpLidHold", magposes::kPkpLidHold},
    {"src/magposes/rpk.h", "kRpkHold", magposes::kRpkHold},
    {"src/magposes/rpk_lever_over.h", "kRpkLeverOverHold", magposes::kRpkLeverOverHold},
    {"src/magposes/rpk_lever_under.h", "kRpkLeverUnderHold", magposes::kRpkLeverUnderHold},
    {"src/magposes/saiga12k.h", "kSaiga12kHold", magposes::kSaiga12kHold},
    {"src/magposes/saiga12k_lever.h", "kSaiga12kLeverHold", magposes::kSaiga12kLeverHold},
    {"src/magposes/saiga12k_lever_under.h", "kSaiga12kLeverUnderHold", magposes::kSaiga12kLeverUnderHold},
    {"src/magposes/ump45.h", "kUmp45Hold", magposes::kUmp45Hold},
    {"src/magposes/ump45_lever.h", "kUmp45LeverHold", magposes::kUmp45LeverHold},
    {"src/magposes/asval.h", "kAsValHold", magposes::kAsValHold},
    {"src/magposes/asval_lever.h", "kAsValLeverHold", magposes::kAsValLeverHold},
    {"src/magposes/asval_lever_under.h", "kAsValLeverUnderHold", magposes::kAsValLeverUnderHold},
    {"src/magposes/aek971_base.h", "kAek971BaseHold", magposes::kAek971BaseHold},
    {"src/magposes/ak74_base.h", "kAk74BaseHold", magposes::kAk74BaseHold},
    {"src/magposes/aks74u_base.h", "kAks74uBaseHold", magposes::kAks74uBaseHold},
    {"src/magposes/an94_base.h", "kAn94BaseHold", magposes::kAn94BaseHold},
    {"src/magposes/g3a3_base.h", "kG3a3BaseHold", magposes::kG3a3BaseHold},
    {"src/magposes/kh2002_base.h", "kKh2002BaseHold", magposes::kKh2002BaseHold},
    {"src/magposes/m16a4_base.h", "kM16a4BaseHold", magposes::kM16a4BaseHold},
    {"src/magposes/m4a1_base.h", "kM4a1BaseHold", magposes::kM4a1BaseHold},
    {"src/magposes/mk11_base.h", "kMk11BaseHold", magposes::kMk11BaseHold},
    {"src/magposes/rpk_base.h", "kRpkBaseHold", magposes::kRpkBaseHold},
    {"src/magposes/saiga12k_base.h", "kSaiga12kBaseHold", magposes::kSaiga12kBaseHold},
    {"src/magposes/ump45_base.h", "kUmp45BaseHold", magposes::kUmp45BaseHold},
    {"src/magposes/asval_base.h", "kAsValBaseHold", magposes::kAsValBaseHold},
    {"src/magposes/f2000.h", "kF2000Hold", magposes::kF2000Hold},
    {"src/magposes/f2000_lever.h", "kF2000LeverHold", magposes::kF2000LeverHold},
    {"src/magposes/f2000_lever_under.h", "kF2000LeverUnderHold", magposes::kF2000LeverUnderHold},
    {"src/magposes/sg553.h", "kSg553Hold", magposes::kSg553Hold},
    {"src/magposes/sg553_lever.h", "kSg553LeverHold", magposes::kSg553LeverHold},
    {"src/magposes/sg553_lever_under.h", "kSg553LeverUnderHold", magposes::kSg553LeverUnderHold},
    {"src/magposes/g36c.h", "kG36cHold", magposes::kG36cHold},
    {"src/magposes/g36c_lever.h", "kG36cLeverHold", magposes::kG36cLeverHold},
    {"src/magposes/p90.h", "kP90Hold", magposes::kP90Hold},
    {"src/magposes/p90_lever.h", "kP90LeverHold", magposes::kP90LeverHold},
};

// ---- skin.cpp's held guns (copied, as otherhandtest's and heldmagtest's are, with their base grips since lane-magbase-1209's merge; the M249's, the
// Saiga 12K's, the PKP's, the SCAR-H's, the AS Val's and the street guns' their headers') ----
constexpr handmag::Gun kAn94Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.033f, 0.386f}, {0.0f, -0.075f, 0.410f}, {0.0f, -0.012f, 0.340f}, {0.0f, 0.005f, 0.424f}, -0.05f, {-0.034f, 0.068f, 0.495f}, 0.113f, 25.0f * 3.14159265f / 180.0f, {0.0f, -0.008f, 0.010f}, magposes::kAn94Hold, magposes::kAn94Fingers, false, false, {{0.023f, 0.348f}, {-0.065f, 0.365f}, {-0.152f, 0.404f}}, magposes::kAn94LeverHold, magposes::kAn94LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAn94LeverUnderHold, magposes::kAn94LeverUnderFingers}, magposes::kAn94BaseHold, magposes::kAn94BaseFingers, magposes::kAn94BasePlate);
constexpr handmag::Gun kRpkMag = handmag::WithBase(handmag::Gun{{0.0f, 0.013f, 0.414f}, {0.0f, -0.10f, 0.46f}, {0.0f, -0.03f, 0.36f}, {0.0f, -0.01f, 0.45f}, -0.05f, {-0.05f, 0.04f, 0.48f}, 0.10f, 25.0f * 3.14159265f / 180.0f, {0.0f, -0.015f, 0.06f}, magposes::kRpkHold, magposes::kRpkFingers, false, false, {{0.001f, 0.378f}, {-0.102f, 0.414f}, {-0.205f, 0.524f}}, magposes::kRpkLeverOverHold, magposes::kRpkLeverOverFingers, false, {},0.0f, {}, 0.08f, nullptr, magposes::kRpkLeverUnderHold, magposes::kRpkLeverUnderFingers}, magposes::kRpkBaseHold, magposes::kRpkBaseFingers, magposes::kRpkBasePlate);
constexpr handmag::Gun kAek971Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.014f, 0.415f}, {0.0f, -0.088f, 0.436f}, {0.0f, -0.031f, 0.370f}, {0.0f, -0.014f, 0.453f}, -0.05f, {-0.031f, 0.054f, 0.451f}, 0.092f, 25.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kAek971Hold, magposes::kAek971Fingers, false, false, {{0.005f, 0.378f}, {-0.082f, 0.395f}, {-0.169f, 0.433f}}, magposes::kAek971LeverHold, magposes::kAek971LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAek971LeverUnderHold, magposes::kAek971LeverUnderFingers}, magposes::kAek971BaseHold, magposes::kAek971BaseFingers, magposes::kAek971BasePlate);
constexpr handmag::Gun kAk74Mag = handmag::WithBase(handmag::Gun{{0.0f, -0.002f, 0.417f}, {0.0f, -0.102f, 0.438f}, {0.0f, -0.047f, 0.372f}, {0.0f, -0.030f, 0.455f}, -0.05f, {-0.037f, 0.036f, 0.497f}, 0.099f, 25.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kAk74Hold, magposes::kAk74Fingers, false, false, {{-0.012f, 0.380f}, {-0.099f, 0.396f}, {-0.187f, 0.435f}}, magposes::kAk74LeverHold, magposes::kAk74LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAk74LeverUnderHold, magposes::kAk74LeverUnderFingers}, magposes::kAk74BaseHold, magposes::kAk74BaseFingers, magposes::kAk74BasePlate);
constexpr handmag::Gun kG3Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.033f, 0.481f}, {0.0f, -0.055f, 0.450f}, {0.0f, -0.012f, 0.429f}, {0.0f, 0.005f, 0.525f}, -0.05f, {0.022f, 0.078f, 0.770f}, 0.17f, 10.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kG3a3Hold, magposes::kG3a3Fingers, false, false, {{0.026f, 0.438f}, {-0.045f, 0.441f}, {-0.115f, 0.460f}}, magposes::kG3a3LeverHold, magposes::kG3a3LeverFingers, false, {},53.0f * 3.14159265f / 180.0f, {0.001f, 0.738f}}, magposes::kG3a3BaseHold, magposes::kG3a3BaseFingers, magposes::kG3a3BasePlate);
constexpr handmag::Gun kKh2002Mag = handmag::WithBase(handmag::Gun{{0.0f, -0.010f, 0.159f}, {0.0f, -0.060f, 0.150f}, {0.0f, -0.055f, 0.123f}, {0.0f, -0.038f, 0.187f}, -0.05f, {0.0f, 0.058f, 0.392f}, 0.085f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kKh2002Hold, magposes::kKh2002Fingers, true, false, {}, magposes::kKh2002LeverHold, magposes::kKh2002LeverFingers}, magposes::kKh2002BaseHold, magposes::kKh2002BaseFingers, magposes::kKh2002BasePlate);
constexpr handmag::Gun kM16Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.016f, 0.451f}, {0.0f, -0.136f, 0.464f}, {0.0f, -0.029f, 0.407f}, {0.0f, -0.012f, 0.487f}, -0.075f, {0.0f, 0.05f, 0.292f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kM16a4Hold, magposes::kM16a4Fingers, true, false, {}, magposes::kM16a4LeverHold, magposes::kM16a4LeverFingers, true, {0.03f, -0.015f, 0.406f}}, magposes::kM16a4BaseHold, magposes::kM16a4BaseFingers, magposes::kM16a4BasePlate);
constexpr handmag::Gun kM4Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.016f, 0.451f}, {0.0f, -0.133f, 0.461f}, {0.0f, -0.029f, 0.407f}, {0.0f, -0.012f, 0.487f}, -0.077f, {0.0f, 0.05f, 0.292f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kM4a1Hold, magposes::kM4a1Fingers, true, false, {}, magposes::kM4a1LeverHold, magposes::kM4a1LeverFingers, true, {0.03f, -0.015f, 0.406f}}, magposes::kM4a1BaseHold, magposes::kM4a1BaseFingers, magposes::kM4a1BasePlate);
constexpr handmag::BeltGun kM240Belt{{0.068f, 0.568f}, 103.0f * 3.14159265f / 180.0f, {0.048f, 0.087f, 0.335f}, magposes::kM240LidHold, magposes::kM240LidFingers, magposes::kM240BeltHanging, magposes::kM240BeltLaid, {0.4884f, 1.0245f, 0.2538f}, magposes::kBeltPinchFingers, {0.012f, 0.0535f, 0.519f}, {0.085f, -0.035f, 0.52f},
    {{-0.001f, -0.0445f, 0.025f, -0.0445f}, {0.0f, -0.0625f, 0.027f, -0.0625f}, {0.0f, -0.0765f, 0.024f, -0.0765f}, {0.005f, -0.079f, 0.005f, -0.105f}, {-0.003f, -0.088f, -0.003f, -0.143f}}, 0.308f,
    {0.197f, -0.05f, 0.514f}};  // (heldtest 7's pinch, as filmed)
constexpr handmag::Gun kM240Mag{{0.0f, -0.022f, 0.508f}, {0.095f, -0.09f, 0.50f}, {0.0f, -0.067f, 0.438f}, {0.0f, -0.05f, 0.57f}, -0.05f, {-0.062f, -0.002f, 0.442f}, 0.129f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kM240Hold, magposes::kM240Fingers, false, true, {}, magposes::kM240LeverOverHold, magposes::kM240LeverOverFingers, false, {},0.0f, {}, 0.0f, &kM240Belt, magposes::kM240LeverUnderHold, magposes::kM240LeverUnderFingers};
constexpr handmag::Gun kAks74uMag = handmag::WithBase(handmag::Gun{{0.0f, 0.011f, 0.410f}, {0.0f, -0.092f, 0.430f}, {0.0f, -0.034f, 0.365f}, {0.0f, -0.017f, 0.447f}, -0.05f, {-0.037f, 0.036f, 0.4715f}, 0.094f, 25.0f * 3.14159265f / 180.0f, {0.0f, 0.0f, 0.0f}, magposes::kAks74uHold, magposes::kAks74uFingers, false, false, {{0.001f, 0.378f}, {-0.084f, 0.390f}, {-0.169f, 0.428f}}, magposes::kAks74uLeverHold, magposes::kAks74uLeverFingers, false, {},0.0f, {}, 0.0f, nullptr, magposes::kAks74uLeverUnderHold, magposes::kAks74uLeverUnderFingers}, magposes::kAks74uBaseHold, magposes::kAks74uBaseFingers, magposes::kAks74uBasePlate);
constexpr handmag::Gun kUmp45Mag = handmag::WithBase(handmag::Gun{{0.0f, 0.027f, 0.436f}, {0.0f, -0.120f, 0.461f}, {0.0f, -0.018f, 0.408f}, {0.0f, -0.001f, 0.456f}, -0.054f, {0.026f, 0.061f, 0.5715f}, 0.083f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kUmp45Hold, magposes::kUmp45Fingers, false, true, {}, magposes::kUmp45LeverHold, magposes::kUmp45LeverFingers, false, {},0.0f, {}, 0.0f, nullptr, nullptr, nullptr, true, 51.8f * 3.14159265f / 180.0f, {0.0f, 0.0564f}, 0.0655f}, magposes::kUmp45BaseHold, magposes::kUmp45BaseFingers, magposes::kUmp45BasePlate);
constexpr handmag::Gun kMk11Mag = handmag::WithBase(handmag::Gun{{0.0f, -0.026f, 0.450f}, {0.0f, -0.090f, 0.450f}, {0.0f, -0.071f, 0.400f}, {0.0f, -0.054f, 0.492f}, -0.032f, {0.0f, 0.051f, 0.274f}, 0.08f, 0.0f, {0.0f, 0.0f, 0.0f}, magposes::kMk11Hold, magposes::kMk11Fingers, true, false, {}, magposes::kMk11LeverHold, magposes::kMk11LeverFingers, true, {0.024f, 0.005f, 0.401f}}, magposes::kMk11BaseHold, magposes::kMk11BaseFingers, magposes::kMk11BasePlate);
struct GunRow {
    const char* name;
    const handmag::Gun* gun;
};
const GunRow kGuns[] = {
    {"AN-94", &kAn94Mag},   {"RPK", &kRpkMag},     {"AEK-971", &kAek971Mag},        {"AK-74M", &kAk74Mag},        {"G3A3", &kG3Mag},
    {"KH2002", &kKh2002Mag}, {"M16A4", &kM16Mag},  {"M4A1", &kM4Mag},               {"M240", &kM240Mag},          {"AKS-74u", &kAks74uMag},
    {"UMP-45", &kUmp45Mag}, {"Mk11", &kMk11Mag},   {"M249", &m249rows::kMag},       {"Saiga 12K", &saiga12krows::kMag},
    {"PKP", &pkprows::kMag}, {"SCAR-H", &scarhrows::kMag}, {"AS Val", &asvalrows::kMag},
    {"F2000", &f2000rows::kMag}, {"SG 553", &sg553rows::kMag}, {"G36C", &g36crows::kMag}, {"P90", &p90rows::kMag},  // (the street guns: their headers')
};

// The gun's frame in the view's space (anywhere, turned: heldmagtest's).
const M kGunPose{0.9848f, 0.0f, 0.1736f, 0.05f, 0.0f, 1.0f, 0.0f, -0.2f, -0.1736f, 0.0f, 0.9848f, -0.6f};

// ---- Text (B8, E rows) ----
std::string ReadText(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in)
        return std::string();
    std::stringstream s;
    s << in.rdbuf();
    std::string text = s.str();
    text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());
    return text;
}
bool Exists(const std::string& path) { return GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES; }
std::vector<std::string> FilesLike(const std::string& folder, const std::string& pattern) {
    std::vector<std::string> out;
    WIN32_FIND_DATAA found;
    const HANDLE h = FindFirstFileA((folder + "\\" + pattern).c_str(), &found);
    if (h == INVALID_HANDLE_VALUE)
        return out;
    do
        out.push_back(found.cFileName);
    while (FindNextFileA(h, &found));
    FindClose(h);
    std::sort(out.begin(), out.end());
    return out;
}
// A function's body: from its head to the first line holding "}" alone after it.
std::string BodyOf(const std::string& text, const std::string& head) {
    const size_t a = text.find(head);
    if (a == std::string::npos)
        return std::string();
    const size_t b = text.find("\n}\n", a);
    return text.substr(a, b == std::string::npos ? std::string::npos : b - a + 3);
}
// Every piece found, each after the one before it; the first one missing in missing.
bool InOrder(const std::string& text, std::initializer_list<const char*> pieces, std::string* missing = nullptr) {
    size_t at = 0;
    for (const char* p : pieces) {
        const size_t f = text.find(p, at);
        if (f == std::string::npos) {
            if (missing && missing->empty())
                *missing = p;
            return false;
        }
        at = f + std::strlen(p);
    }
    return true;
}
int CountOf(const std::string& text, const std::string& piece) {
    int n = 0;
    for (size_t at = text.find(piece); at != std::string::npos; at = text.find(piece, at + piece.size()))
        ++n;
    return n;
}

// ======================================================================== A
void RowsA() {
    {
        bool one = true;
        int bad = -1;
        for (int b = 0; b < handpose::kBones; ++b) {
            const int r = handpose::kRightOfLeft[b];
            const bool back = r >= handpose::kRightFirst && r < handpose::kRightFirst + handpose::kRightBones &&
                              handpose::kLeftOfRight[r - handpose::kRightFirst] == (b == 5 ? 4 : b);
            if (!back && one)
                bad = b;
            one = one && back;
        }
        for (int r = 0; r < handpose::kRightBones; ++r) {
            const int b = handpose::kLeftOfRight[r];
            const bool back = b >= 0 && b < handpose::kBones && handpose::kRightOfLeft[b] == r + handpose::kRightFirst;
            if (!back && one)
                bad = 100 + r;
            one = one && back;
        }
        // Each right bone the twin of exactly one left bone, but 44 (the cuff's 4 and the forearm's own 5).
        int twice = 0, never = 0;
        for (int r = 0; r < handpose::kRightBones; ++r) {
            int n = 0;
            for (int b = 0; b < handpose::kBones; ++b)
                n += handpose::kRightOfLeft[b] == r + handpose::kRightFirst;
            twice += n == 2 && r + handpose::kRightFirst != 44;
            never += n == 0;
        }
        const bool named = handpose::kRightOfLeft[1] == 32 && handpose::kRightOfLeft[15] == 31 && handpose::kRightOfLeft[0] == 37 &&
                           handpose::kLeftOfRight[32 - 23] == 1 && handpose::kLeftOfRight[31 - 23] == 15 && handpose::kLeftOfRight[37 - 23] == 0 &&
                           handpose::kRightOfLeft[4] == 44 && handpose::kRightOfLeft[5] == 44 && handpose::kLeftOfRight[44 - 23] == 4;
        Check("A1", one && twice == 0 && never == 0 && named,
              "the twin maps one to one, each the other's inverse (the cuff's 4 and the forearm's 5 both on 44, 44 back on 4): %s; every right bone "
              "some left bone's twin, none twice but 44 (%d twice, %d never); 1-32, 15-31, 0-37 %d",
              one ? "yes" : "no", twice, never, named);
        if (!one)
            std::printf("     A1 first off: %s %d\n", bad >= 100 ? "right" : "left", bad >= 100 ? bad - 100 + 23 : bad);
    }
    {
        float j[5][4][3], rj[5][4][3], axes[5][3];
        handpose::Joints(j);
        handpose::RightJoints(rj);
        handpose::RightAxes(axes);
        float offs[2][2] = {};
        for (int side = 0; side < 2; ++side) {
            Anchor& a = g_anchor[side];
            const float(*jj)[4][3] = side == 0 ? j : rj;
            a.palm = side == 0 ? 1 : 32 - handpose::kRightFirst;
            PivotOfSide(side, a.palm, a.middle);
            std::memcpy(a.knuckleAt, jj[2][0], sizeof(a.knuckleAt));
            std::memcpy(a.thumbAt, jj[0][0], sizeof(a.thumbAt));
            a.knuckle = BoneAbout(side, 2, jj[2][0], &offs[side][0]);
            a.thumb = BoneAbout(side, 0, jj[0][0], &offs[side][1]);
            if (side == 0) {
                handpose::PalmNormal(a.normal);
            } else {
                float along[3];
                Sub3(rj[2][3], rj[2][0], along);
                Cross3(axes[2], along, a.normal);  // (the tip's way as the finger turns positively about its axis: curling, towards the palm)
                const float l = Len3(a.normal);
                for (float& v : a.normal)
                    v /= l;
            }
        }
        // Each bind normal on the side its own middle finger curls to: its tip's first move as it starts to curl (relaxed to 0.15). (A whole fist's tip
        // ends back by the palm's heel, nearer the palm's plane than the relaxed finger's tip was: the whole curl's move says nothing of the side.)
        float curl[2] = {};
        for (int side = 0; side < 2; ++side) {
            handpose::Fingers open, closed;
            open.slim = closed.slim = 1.0f;
            closed.curl[1] = 0.15f;
            float off = 0.0f;
            const float(*jj)[4][3] = side == 0 ? j : rj;
            const int last = BoneAbout(side, 2, jj[2][2], &off);
            float a[3], b[3], d[3];
            if (side == 0) {
                LeftTable p, q;
                handpose::Pose(open, 1.0f, p);
                handpose::Pose(closed, 1.0f, q);
                ApplyF(p[last], jj[2][3], a);
                ApplyF(q[last], jj[2][3], b);
            } else {
                RightTable p, q;
                handpose::PoseRight(open, 1.0f, p);
                handpose::PoseRight(closed, 1.0f, q);
                ApplyF(p[last], jj[2][3], a);
                ApplyF(q[last], jj[2][3], b);
            }
            Sub3(b, a, d);
            curl[side] = Len3(d) > 0.001f ? Dot3(d, g_anchor[side].normal) / Len3(d) : 0.0f;
        }
        float bind[2][handpose::kBones][12] = {};
        for (int side = 0; side < 2; ++side)
            for (int b = 0; b < handpose::kBones; ++b)
                std::memcpy(bind[side][b], Id().data(), sizeof(bind[side][b]));
        g_sign[0] = SideOf(0, bind[0]);
        g_sign[1] = SideOf(1, bind[1]);
        // (The left's bones turn about its joints themselves; the right's about the left's mirrored (PivotRight), its own joints found from its own mesh
        // within 9 mm of those: A3.)
        const bool found = g_anchor[0].knuckle >= 0 && g_anchor[0].thumb >= 0 && g_anchor[1].knuckle >= 0 && g_anchor[1].thumb >= 0 &&
                           offs[0][0] < 0.001f && offs[0][1] < 0.001f && offs[1][0] < 0.010f && offs[1][1] < 0.010f;
        Check("A2", found && curl[0] > 0.3f && curl[1] > 0.3f && g_sign[0] * g_sign[1] < 0.0f && std::fabs(g_sign[0]) > 0.3f && std::fabs(g_sign[1]) > 0.3f,
              "the thumb-side sign of the bind joints: the left's %+.3f, the right's %+.3f (opposite, each well defined); the knuckle's and the thumb "
              "base's bones %d %d and %d %d (their pivots %.2f %.2f and %.2f %.2f mm off the joints); each bind palm normal the way its own middle "
              "finger curls: the left's (PalmNormal) %.2f, the right's (RightAxes) %.2f",
              g_sign[0], g_sign[1], g_anchor[0].knuckle, g_anchor[0].thumb, g_anchor[1].knuckle + 23, g_anchor[1].thumb + 23, offs[0][0] * 1000.0f,
              offs[0][1] * 1000.0f, offs[1][0] * 1000.0f, offs[1][1] * 1000.0f, curl[0], curl[1]);
        // The right's joints are its own mesh's (handpose.cpp: where its bones' weights blend, on the lines its game grip bends about), "within 9 mm" of
        // the left's mirrored, the middle finger's knuckle the most (the check's plan's 3.5 mm was not what the code has: the right's bones' vertices are the
        // left's mirrored within 3 mm, their joints aren't). So each held to within 10 mm of its own twin, and nearer it than to any other mirrored
        // joint (a finger's joints are 20 mm or more from any other's): the set mirrored, every finger and joint its own.
        float most = 0.0f, margin = 1e9f;
        int mostAt = -1;
        bool own = true;
        for (int f = 0; f < 5; ++f)
            for (int k = 0; k < 4; ++k) {
                const float mirrored[3] = {-j[f][k][0], j[f][k][1], j[f][k][2]};
                const float d = Dist(rj[f][k], mirrored);
                if (d > most)
                    most = d, mostAt = f * 4 + k;
                for (int g = 0; g < 5; ++g)
                    for (int m = 0; m < 4; ++m) {
                        if (g == f && m == k)
                            continue;
                        const float other[3] = {-j[g][m][0], j[g][m][1], j[g][m][2]};
                        const float e = Dist(rj[f][k], other);
                        margin = std::min(margin, e - d);
                        own = own && e > d;
                    }
            }
        Check("A3", most <= 0.010f && own, "the right's joints the left's mirrored: the most off %.2f mm (finger %d's joint %d; within 10 mm), each nearer its "
                                          "own twin than any other mirrored joint by %.1f mm at the least",
              most * 1000.0f, mostAt / 4, mostAt % 4, margin * 1000.0f);
    }
}

// ======================================================================== B
std::vector<handpose::Fingers> FingerStates() {
    std::vector<handpose::Fingers> s(12);
    for (int i = 0; i < 4; ++i) {
        s[1].curl[i] = 1.0f;
        s[6].curl[i] = 0.5f;
        s[7].curl[i] = leftlike::kLeverCurl[i];
        s[7].apart[i] = leftlike::kLeverApart[i];
        s[8].curl[i] = leftlike::kOnMag[i];
        s[9].curl[i] = 0.25f * static_cast<float>(i + 1);
        s[10].curl[i] = 1.0f - 0.25f * static_cast<float>(i);
        s[11].curl[i] = 1.0f;
    }
    s[1].thumb = 1.0f;
    s[2].curl[0] = 1.0f;
    s[3].curl[1] = s[3].curl[2] = s[3].curl[3] = 1.0f;
    s[4].thumb = 1.0f;
    s[5].spread = 1.0f;
    s[6].thumb = s[6].spread = 0.5f;
    s[8].thumbOut = 30.0f, s[8].thumbRoll = 20.0f;
    s[10].thumb = s[10].spread = 0.3f;
    s[11].spread = 1.0f, s[11].thumbOut = -20.0f, s[11].thumbRoll = -15.0f;
    return s;
}

void RowsB() {
    const std::vector<handpose::Fingers> states = FingerStates();
    const float sizes[2][2] = {{1.0f, 1.0f}, {1.15f, leftlike::kOldSlim}};
    {
        SideCheck c;
        for (const auto& size : sizes)
            for (size_t i = 0; i < states.size(); ++i) {
                handpose::Fingers f = states[i];
                f.slim = size[1];
                LeftTable t;
                handpose::Pose(f, size[0], t);
                char what[96];
                std::snprintf(what, sizeof(what), "state %zu at %.2f/%.2f", i, size[0], size[1]);
                OnSide(c, 0, t, what);
            }
        Check("B1", c.ok, "the free left (Pose) at 1/1 and 1.15/0.88 over %zu finger states: every determinant above 0 (the least %.3f), s the left's "
                          "(the least %.3f of the way)%s%s",
              states.size(), c.leastDet, c.leastS, c.ok ? "" : "; the first off: ", c.first.c_str());
    }
    {
        SideCheck c;
        bool same = true;
        for (const auto& size : sizes)
            for (size_t i = 0; i < states.size(); ++i) {
                handpose::Fingers f = states[i];
                f.slim = size[1];
                LeftTable t;
                RightTable r, flipped;
                handpose::Pose(f, size[0], t);
                handpose::PoseRight(f, size[0], r);
                handpose::LeftToRight(t, flipped);
                same = same && std::memcmp(r, flipped, sizeof(r)) == 0;
                char what[96];
                std::snprintf(what, sizeof(what), "state %zu at %.2f/%.2f", i, size[0], size[1]);
                OnSide(c, 1, r, what);
            }
        Check("B2", c.ok && same, "the free right (PoseRight) at 1 and 1.15: LeftToRight(Pose) bit for bit %d; every determinant above 0 (the least %.3f), "
                                  "s the right's (the least %.3f)%s%s",
              same, c.leastDet, c.leastS, c.ok ? "" : "; the first off: ", c.first.c_str());
    }
    {
        // Every left-layout table, as made and on skin, on the left; flipped onto the right.
        SideCheck c;
        int n = 0;
        const auto one = [&](const char* name, const float (*t)[12]) {
            LeftTable skin;
            RightTable r, rs;
            const leftlike::Table skinned = leftlike::Skinned(true, t, skin);
            handpose::LeftToRight(t, r);
            handpose::LeftToRight(skinned, rs);
            std::string what = std::string(name);
            OnSide(c, 0, t, (what + " as made").c_str());
            OnSide(c, 0, skinned, (what + " on skin").c_str());
            OnSide(c, 1, r, (what + " flipped onto the right").c_str());
            OnSide(c, 1, rs, (what + " on skin, flipped").c_str());
            ++n;
        };
        for (const Named& t : kLeftTables)
            one(t.name, t.table);
        // The M67's grip, posed from its joints as hands.cpp poses it (at the glove's own width with the fingers whole, and on the old glove).
        for (const auto& size : sizes) {
            LeftTable grip;
            handpose::PoseJoints(grenaderows::kHandLeft, size[0], grip, size[1]);
            one(size[0] == 1.0f ? "grenaderows::kHandLeft at 1/1" : "grenaderows::kHandLeft at 1.15/0.88", grip);
        }
        Check("B3", c.ok, "%d left-layout tables (magposes', the Stinger's lift, a shell's pinch, the launcher case's, the M320's carry, the pistol's, the "
                          "M224's left; the M67's grip from its joints): as made and on skin s the left's, flipped onto the right s the right's, every "
                          "determinant above 0 (the least %.3f; s the least %.3f of the way)%s%s",
              n, c.leastDet, c.leastS, c.ok ? "" : "; the first off: ", c.first.c_str());
        if (Exists("src\\scarhhook.h"))
            Check("B3", false, "src\\scarhhook.h is on this branch: its hook fingers need their row here (the left's as made and on skin, flipped onto the right)");
        else
            Note("B3", "src\\scarhhook.h is not on this branch (lane-scarhlever-1209 not merged): the SCAR-H's hook fingers skipped, not failed");
    }
    {
        // Every right-layout table: as made on the right, RightToLeft on the left.
        SideCheck c;
        int n = 0;
        const auto one = [&](const std::string& name, const float (*r)[12]) {
            LeftTable l;
            handpose::RightToLeft(r, l);
            OnSide(c, 1, r, (name + " as made").c_str());
            OnSide(c, 0, l, (name + " onto the left").c_str());
            ++n;
        };
        for (const Named& t : kRightTables)
            one(t.name, t.table);
        RightTable firm, macheteFirm;
        knifehand::FirmHand(kniferows::kHoldHand, firm);
        one("the knife's hold made firm (knifehand::FirmHand)", firm);
        knifehand::FirmHand(kniferows::kMacheteHoldHand, macheteFirm, true);
        one("the machete's hold made firm (knifehand::FirmHand, its own grip)", macheteFirm);
        Check("B4", c.ok, "%d right-layout tables (the knife's hold and its firm grip, Dima's machete's and its firm grip, the M224's right hand): as made "
                          "s the right's, onto the left s the left's, every determinant above 0 (the least %.3f; s the least %.3f)%s%s",
              n, c.leastDet, c.leastS, c.ok ? "" : "; the first off: ", c.first.c_str());
    }
    {
        // There and back, bit for bit; the pin hook's bones.
        bool back = true;
        for (const auto& size : sizes)
            for (const handpose::Fingers& s : states) {
                handpose::Fingers f = s;
                f.slim = size[1];
                LeftTable t, again;
                RightTable r, rAgain;
                handpose::Pose(f, size[0], t);
                handpose::LeftToRight(t, r);
                handpose::RightToLeft(r, again);
                for (int b = 0; b < handpose::kBones; ++b)
                    back = back && std::memcmp(again[b], t[b == 5 ? 4 : b], sizeof(again[b])) == 0;
                handpose::LeftToRight(again, rAgain);
                back = back && std::memcmp(rAgain, r, sizeof(r)) == 0;
            }
        handpose::Fingers f;
        f.slim = 1.0f;
        f.curl[0] = 0.4f;
        LeftTable left, bent;
        handpose::Pose(f, 1.0f, left);
        std::memcpy(bent, left, sizeof(bent));
        handpose::BendFingerJoints(bent, 1, grenaderows::kPinHook);
        std::vector<int> movedLeft, movedRight;
        for (int b = 0; b < handpose::kBones; ++b)
            if (std::memcmp(bent[b], left[b], sizeof(bent[b])) != 0)
                movedLeft.push_back(b);
        float palette[handpose::kRightFirst + handpose::kRightBones][12] = {};
        RightTable right;
        handpose::LeftToRight(left, right);
        std::memcpy(palette[handpose::kRightFirst], right, sizeof(right));
        handpose::BendRightJoints(palette, 1, grenaderows::kPinHook);
        for (int r = 0; r < handpose::kRightBones; ++r)
            if (std::memcmp(palette[handpose::kRightFirst + r], right[r], sizeof(right[r])) != 0)
                movedRight.push_back(r + handpose::kRightFirst);
        const bool hookLeft = movedLeft == std::vector<int>{15, 19};
        const bool hookRight = movedRight == std::vector<int>{31, 38};
        const bool twins = handpose::kRightOfLeft[15] == 31 && handpose::kRightOfLeft[19] == 38;
        std::string l, r;
        for (int b : movedLeft)
            l += " " + std::to_string(b);
        for (int b : movedRight)
            r += " " + std::to_string(b);
        Check("B5", back && hookLeft && hookRight && twins,
              "RightToLeft(LeftToRight(T)) is T bit for bit over 24 poses (the forearm's 5 back as the cuff's 4) and the right's way round too: %d; the "
              "M67's pin hook (%.0f %.0f %.0f degrees) moves the left's bones%s (want 15 19) and the right's%s (want 31 38), twins %d",
              back, grenaderows::kPinHook[0], grenaderows::kPinHook[1], grenaderows::kPinHook[2], l.c_str(), r.c_str(), twins);
    }
    {
        // The bare arms (barehold.h): a bare left bone (26-51) only on a left glove bone (0-22), a bare right one (0-25) only on a right glove bone
        // (23-44); each glove bone once at most; the palms 41 and 15 on 1 and 32; and the two sides' glove bones each other's twins as sets (the bare
        // mesh's left and right arms number their bones in different orders, so the twins aren't at the same place in the two ranges). The gloves'
        // cuffs (4 and 5, and their twin 44) are the bare forearms' own.
        bool sides = true, once = true;
        int crossed = -1;
        std::set<int> used, onLeft, onRight;
        for (int b = 0; b < barehold::kBareBones; ++b) {
            const int g = barehold::kBareGlove[b];
            if (g < 0)
                continue;
            const int side = b >= barehold::kBareSide[0][0] && b <= barehold::kBareSide[0][1] ? 0 : 1;
            const bool ok = g < barehold::kGloveBones && (g < handpose::kBones ? 0 : 1) == side;
            if (!ok && sides)
                crossed = b;
            sides = sides && ok;
            once = once && used.insert(g).second;
            (side == 0 ? onLeft : onRight).insert(g);
        }
        std::set<int> twinsOfLeft;
        for (const int g : onLeft)
            if (g < handpose::kBones)
                twinsOfLeft.insert(handpose::kRightOfLeft[g]);
        const bool twins = twinsOfLeft == onRight && onLeft.size() == onRight.size();
        std::string notOn;
        for (int g = 0; g < barehold::kGloveBones; ++g)
            if (!used.count(g))
                notOn += " " + std::to_string(g);
        const bool palms = barehold::kBareGlove[barehold::kBarePalm[0]] == 1 && barehold::kBareGlove[barehold::kBarePalm[1]] == 32;
        Check("B6", sides && once && twins && palms,
              "the bare arms' bones: none on the other side's glove bone %d%s; each glove bone once at most %d; the left's %zu glove bones' twins the "
              "right's %zu exactly %d; the palms on 1 and 32 %d (glove bones with no bare bone:%s, the cuffs)",
              sides, sides ? "" : (" (bare bone " + std::to_string(crossed) + ")").c_str(), once, onLeft.size(), onRight.size(), twins, palms, notOn.c_str());
    }
    {
        bool left = true, right = true;
        for (int e = 0; e < 45; ++e) {
            const int b = dimaarms::kMarineGloves[e];
            if (e < handpose::kBones)
                left = left && b >= 47 && b <= 74;
            else
                right = right && b >= 121 && b <= 147;
        }
        Check("B7", left && right, "Dima's gloves: entries 0-22 his left arm's bones 47-74 %d, entries 23-44 his right's 121-147 %d", left, right);
    }
}

// B8: every table in the pose headers is one of the lists above.
void RowB8() {
    std::vector<std::string> files = {"src/magposes.h", "src/shellposes.h", "src/rocketposes.h", "src/m320carry.h", "src/pistolposes.h", "src/m224hold.h"};
    for (const std::string& f : FilesLike("src\\magposes", "*.h"))
        files.push_back("src/magposes/" + f);
    for (const std::string& f : FilesLike("src", "*rows.h"))
        files.push_back("src/" + f);
    // The lanes' files not on int-1209 yet: a note each while they aren't here (here, their tables fail this row till they have their rows above). The
    // AS Val's (src/asvalrows.h, src/magposes/asval*.h), the base grip's (src/magposes/<gun>_base.h), the machete's (src/kniferows.h) and the street
    // guns' (src/f2000rows.h, sg553rows.h, mp7rows.h, g36crows.h, p90rows.h, src/magposes/<gun>*.h) are, merged on 2026-12-09: scanned with the
    // rest, their tables and holds in the lists above.
    const char* lanes[][2] = {{"src/scarhhook.h", "lane-scarhlever-1209"}, {"src/leverhook.h", "lane-scarhlever-1209"}};
    for (const auto& lane : lanes) {
        if (Exists(lane[0])) {
            if (std::find(files.begin(), files.end(), lane[0]) == files.end())
                files.push_back(lane[0]);
        } else {
            Note("B8", "%s is not on this branch (%s not merged): skipped, not failed", lane[0], lane[1]);
        }
    }
    const std::set<std::string> handDims = {"23", "22", "handpose::kBones", "handpose::kRightBones", "kBones", "kRightBones"};
    std::set<std::pair<std::string, std::string>> known;
    const auto base = [](const char* name) {
        std::string s(name);
        const size_t b = s.find('[');
        return b == std::string::npos ? s : s.substr(0, b);
    };
    for (const Named& t : kLeftTables)
        known.insert({t.file, base(t.name)});
    for (const Named& t : kRightTables)
        known.insert({t.file, base(t.name)});
    for (const NamedHold& h : kHolds)
        known.insert({h.file, h.name});
    const std::regex declared(R"(float\s+(k\w+)\s*((?:\[[^\[\]]+\])+)\s*=)");
    int hands = 0, holds = 0;
    std::string unknown;
    for (const std::string& file : files) {
        const std::string text = ReadText(file);
        for (std::sregex_iterator it(text.begin(), text.end(), declared), end; it != end; ++it) {
            const std::string name = (*it)[1].str(), dims = (*it)[2].str();
            std::vector<std::string> d;
            for (size_t a = dims.find('['); a != std::string::npos; a = dims.find('[', a + 1))
                d.push_back(dims.substr(a + 1, dims.find(']', a) - a - 1));
            const bool hand = d.size() >= 2 && d.back() == "12" && handDims.count(d[d.size() - 2]);
            const bool hold = d.size() == 1 && d[0] == "12" && name.size() > 4 && name.compare(name.size() - 4, 4, "Hold") == 0;
            if (!hand && !hold)
                continue;
            (hand ? hands : holds) += 1;
            if (!known.count({file, name}))
                unknown += " " + file + ":" + name;
        }
    }
    Check("B8", unknown.empty() && hands > 0 && holds > 0,
          "%zu files scanned (src\\magposes.h, src\\magposes\\*.h, src\\*rows.h, the shell's, the case's, the carry's, the pistol's and the M224's): "
          "%d hand tables and %d holds, every one of them in this test's lists%s%s",
          files.size(), hands, holds, unknown.empty() ? "" : "; not in them:", unknown.c_str());
}

// ======================================================================== C
void RowsC(std::set<const float*>& reached) {
    const float axisA[3] = {0.3f, -0.8f, 0.5f}, axisB[3] = {-0.6f, 0.2f, 0.7f};
    {
        // The knife in either hand: the left's hand the right's mirrored across the view's middle; its tip and an edge point (both in the knife's flat
        // plane, z 0) the right's mirrored; each a turn.
        const M right = Turned(axisA, 1.1f, 0.28f, -0.25f, -0.45f), left = SmS(right);
        const M rel = Turned(axisB, 0.7f, 0.012f, -0.021f, 0.034f);
        M outR, outL;
        knifehand::Place(1, right.data(), rel.data(), outR.data());
        knifehand::Place(0, left.data(), rel.data(), outL.data());
        const float edge[3] = {0.011f, -0.15f, 0.0f};
        float most = 0.0f;
        for (const float* p : {knifehand::kTip, edge, knifehand::kPommel}) {
            const std::array<float, 3> r = Apply(outR, p), l = Apply(outL, p);
            const float mirrored[3] = {-r[0], r[1], r[2]};
            most = std::max(most, Dist(l.data(), mirrored));
        }
        const bool turns = std::fabs(Det(outR.data()) - 1.0f) < 1e-3f && std::fabs(Det(outL.data()) - 1.0f) < 1e-3f && knifehand::IsRigid(outL.data());
        Check("C1", turns && most < 1e-5f, "knifehand::Place: either side a turn (determinants %.6f %.6f); the left's tip, edge and pommel the right's "
                                           "mirrored, the most off %.1e m",
              Det(outR.data()), Det(outL.data()), most);
    }
    {
        // The M67 in a hand: its mesh's origin put at the hand's middle (S H's place there, the right's H's), drawn on a palm posed at 1.15/0.88 and at
        // 1/1; it must sit where that drawn palm's middle is, either hand, Z1 and Z2.
        float middle[3];
        handpose::Pivot(1, middle);
        const M place = Turned(axisA, 0.8f, 0.3f, -1.1f, 0.6f);
        const M hold = Turned(axisB, -0.4f, -middle[0], middle[1], middle[2]);
        const float origin[3] = {0.0f, 0.0f, 0.0f};
        float most = 0.0f;
        bool turns = true;
        const float sizes[2][2] = {{1.15f, leftlike::kOldSlim}, {1.0f, 1.0f}};
        for (const auto& size : sizes) {
            handpose::Fingers f;
            f.slim = size[1];
            f.curl[0] = f.curl[1] = 0.3f;
            LeftTable t;
            handpose::Pose(f, size[0], t);
            for (int side = 0; side < 2; ++side) {
                M move = Load(t[1]);
                float at[3] = {middle[0], middle[1], middle[2]};
                if (side == 1)
                    move = SmS(move), at[0] = -at[0];
                const std::array<float, 3> drawn = Apply(Mul(place, move), at);  // (the widening is about the hand's middle: drawn there exactly)
                float palm[12];
                grenadedraw::HandBone(place.data(), side == 0 ? 1 : 32, move.data(), palm);
                for (const float* mirror : {grenaderows::kMirror, grenaderows::kMirrorInverted}) {
                    float body[12], p[3];
                    grenadedraw::BodyInHand(side, palm, hold.data(), mirror, body);
                    grenadedraw::Transform(body, origin, p);
                    most = std::max(most, Dist(p, drawn.data()));
                    turns = turns && grenadedraw::IsRigid(body, 1e-4f) && Det(body) > 0.0f;
                }
            }
        }
        Check("C2", most < 0.0005f && turns, "the M67 on the drawn palm (BodyInHand on HandBone, Z1 and Z2, either hand, palms at 1.15/0.88 and 1/1): its "
                                             "middle %.3f mm from the drawn palm's middle at most; a turn every time %d",
              most * 1000.0f, turns);
    }
    {
        // The ring on the pin hand's index: K the M67's origin at that side's index tip; drawn on the last segment (15, 31) at 0.88 and at 1.
        float j[5][4][3];
        handpose::Joints(j);
        const float* tip = j[1][3];
        const M place = Turned(axisB, -0.7f, 0.4f, 0.9f, -0.3f);
        const M onIndex = Turned(axisA, 0.3f, -tip[0], tip[1], tip[2]);
        const float origin[3] = {0.0f, 0.0f, 0.0f};
        float most = 0.0f;
        const float sizes[2][2] = {{1.15f, leftlike::kOldSlim}, {1.0f, 1.0f}};
        for (const auto& size : sizes) {
            handpose::Fingers f;
            f.slim = size[1];
            f.curl[0] = 0.5f;
            LeftTable t;
            handpose::Pose(f, size[0], t);
            for (int side = 0; side < 2; ++side) {
                M move = Load(t[15]);
                float at[3] = {tip[0], tip[1], tip[2]};
                if (side == 1)
                    move = SmS(move), at[0] = -at[0];
                const std::array<float, 3> drawn = Apply(Mul(place, move), at);  // (slimmed about the knuckle across: the middle line's tip as drawn)
                float finger[12], ring[12], p[3];
                grenadedraw::HandBone(place.data(), side == 0 ? 15 : 31, move.data(), finger);
                grenadedraw::RingIn in;
                in.mode = grenadedraw::Ring::kOnFinger;
                in.finger = finger;
                in.fingerSide = side;
                in.onIndex = onIndex.data();
                in.ringMirror = grenaderows::kRingMirror;
                in.blend = 1.0f;
                if (!grenadedraw::RingPose(in, ring)) {
                    most = 1.0f;
                    continue;
                }
                grenadedraw::Transform(ring, origin, p);
                most = std::max(most, Dist(p, drawn.data()));
            }
        }
        Check("C3", most < 0.0005f, "the ring on the drawn index (RingPose on 15 and 31, the fingers at 0.88 on a 1.15 palm and at 1): %.3f mm from the "
                                    "drawn tip at most",
              most * 1000.0f);
    }
    {
        // Every held gun: its magazine's hold (by its middle, and by its base where it has the base grip), its lever's (over and from below) and its
        // lid's, both hands.
        int guns = 0, mags = 0, bases = 0, levers = 0, offMiddle = 0, lids = 0;
        bool magsOk = true, basesOk = true, leversOk = true, lidsOk = true;
        float most = 0.0f, leastDet = 1e9f;
        std::string first;
        const auto mirrorGloves = [&](const M& part, const float* h0, const float* h1, float middle, const char* what) {
            // The gloves on the part held so: the right's the left's mirror image across the part's middle plane, R g0 S (R = P Mc P^-1), a turn each.
            const M g0 = Mul(part, Inv(Load(h0))), g1 = Mul(part, Inv(Load(h1)));
            const M want = Mul(Mul(Mul(part, Mul(MirrorAbout(middle), Inv(part))), g0), kS);
            const float d = MaxDiff(g1, want);
            most = std::max(most, d);
            leastDet = std::min({leastDet, Det(g0.data()), Det(g1.data())});
            const bool ok = d < 1e-4f && std::fabs(Det(g0.data()) - 1.0f) < 2e-3f && std::fabs(Det(g1.data()) - 1.0f) < 2e-3f;
            if (!ok && first.empty())
                first = what;
            return ok;
        };
        for (const GunRow& row : kGuns) {
            const handmag::Gun& gun = *row.gun;
            ++guns;
            const M part = Mul(kGunPose, Turned(axisB, 0.25f, 0.004f, -0.12f, 0.43f));
            {
                float h0[12], h1[12], want[12];
                handmag::HoldFor(gun, h0, 0);
                handmag::HoldFor(gun, h1, 1);
                const float middle = handmag::PartMiddle(gun);
                handmag::MirrorHold(h0, middle, want);
                float g0[12], g1[12];
                handmag::GloveFor(gun, part.data(), g0, 0);
                handmag::GloveFor(gun, part.data(), g1, 1);
                const bool same = std::memcmp(h1, want, sizeof(h1)) == 0 && MaxDiff(g0, Mul(part, Inv(Load(h0))).data()) < 1e-6f &&
                                  MaxDiff(g1, Mul(part, Inv(Load(h1))).data()) < 1e-6f;
                std::string what = std::string(row.name) + "'s magazine";
                magsOk = magsOk && same && mirrorGloves(part, h0, h1, middle, what.c_str());
                if (!same && first.empty())
                    first = what;
                ++mags;
                if (gun.hold)
                    reached.insert(gun.hold);
            }
            if (gun.baseHold) {
                // Held by its base (lane-magbase-1209, Gun::baseHold): the left's its own fitted table as it is, the right's it mirrored about the same
                // middle (HoldFor's base, as the middle grip's), never the middle grip's; the gloves each other's mirror image, a turn each.
                float h0[12], h1[12], want[12], middleHold[12];
                handmag::HoldFor(gun, h0, 0, true);
                handmag::HoldFor(gun, h1, 1, true);
                handmag::HoldFor(gun, middleHold, 0);
                const float middle = handmag::PartMiddle(gun);
                handmag::MirrorHold(h0, middle, want);
                float g0[12], g1[12];
                handmag::GloveFor(gun, part.data(), g0, 0, true);
                handmag::GloveFor(gun, part.data(), g1, 1, true);
                const bool same = std::memcmp(h0, gun.baseHold, sizeof(h0)) == 0 && std::memcmp(h0, middleHold, sizeof(h0)) != 0 &&
                                  std::memcmp(h1, want, sizeof(h1)) == 0 && MaxDiff(g0, Mul(part, Inv(Load(h0))).data()) < 1e-6f &&
                                  MaxDiff(g1, Mul(part, Inv(Load(h1))).data()) < 1e-6f;
                std::string what = std::string(row.name) + "'s magazine by its base";
                basesOk = basesOk && same && mirrorGloves(part, h0, h1, middle, what.c_str());
                if (!same && first.empty())
                    first = what;
                ++bases;
                reached.insert(gun.baseHold);
            }
            for (const bool under : {false, true}) {
                if (!gun.leverHold || (under && !gun.leverUnderHold))
                    continue;
                float b0[12], b1[12];
                const float (*f0)[12] = nullptr, (*f1)[12] = nullptr;
                const float* t0 = handmag::LeverHoldFor(gun, 0, under, b0, &f0);
                const float* t1 = handmag::LeverHoldFor(gun, 1, under, b1, &f1);
                const float* table = under ? gun.leverUnderHold : gun.leverHold;
                reached.insert(table);
                bool ok = t0 == table && f0 == (under ? gun.leverUnderFingers : gun.leverFingers);
                std::string what = std::string(row.name) + (under ? "'s lever from below" : "'s lever over the top");
                if (handmag::OffMiddle(gun.lever[0])) {
                    ok = ok && t1 == nullptr && f1 == nullptr;  // (never a mirrored table: a fist with the real wrist)
                    ++offMiddle;
                } else {
                    float want[12];
                    handmag::MirrorHold(t0, 0.0f, want);
                    ok = ok && t1 == b1 && std::memcmp(b1, want, sizeof(want)) == 0 && f1 == f0;
                    const M lever = Mul(kGunPose, Turned(axisA, 0.4f, gun.lever[0], gun.lever[1], gun.lever[2]));
                    ok = ok && t1 && mirrorGloves(lever, t0, t1, 0.0f, what.c_str());
                }
                if (!ok && first.empty())
                    first = what;
                leversOk = leversOk && ok;
                ++levers;
            }
            if (gun.belt && gun.belt->lidHold) {
                // (handmag.cpp's LidHoldFor, not exported: the left's fitted table, the right's it mirrored about the gun's middle; the same rule here.)
                float want[12];
                handmag::MirrorHold(gun.belt->lidHold, 0.0f, want);
                const M lid = Mul(kGunPose, Turned(axisB, -0.3f, 0.0f, 0.05f, 0.3f));
                std::string what = std::string(row.name) + "'s lid";
                lidsOk = lidsOk && mirrorGloves(lid, gun.belt->lidHold, want, 0.0f, what.c_str());
                reached.insert(gun.belt->lidHold);
                ++lids;
            }
        }
        Check("C4", magsOk && basesOk && leversOk && lidsOk && bases > 0,
              "%d held guns, both hands: %d magazines and %d held by their base (the right's hold MirrorHold of the left's about the part's middle, bit for "
              "bit; the base's the gun's own base table, not the middle's), %d levers (%d off the gun's middle: the right's never a mirrored table), %d "
              "lids: the gloves each other's mirror image across the part's middle (R g0 S, the most off %.1e), a turn each (the least determinant %.5f)%s%s",
              guns, mags, bases, levers, offMiddle, lids, most, leastDet, first.empty() ? "" : "; the first off: ", first.c_str());
    }
    {
        // The M416's magazine (pouch.cpp): its hold, the right's the left's mirrored about the magazine's own middle.
        const M mag = Mul(kGunPose, Turned(axisA, -0.5f, 0.0f, -0.15f, 0.42f));
        float g0[12], g1[12], g1m[12];
        pouch::GloveFor(mag.data(), g0, 0);
        pouch::GloveFor(mag.data(), g1, 1);
        pouch::GloveFor(SmS(mag).data(), g1m, 1);
        const M want = Mul(Mul(Mul(mag, Mul(kS, Inv(mag))), Load(g0)), kS);
        const float a = MaxDiff(g1, want.data()), b = MaxDiff(g1m, SmS(Load(g0)).data());
        const bool turns = std::fabs(Det(g0) - 1.0f) < 2e-3f && std::fabs(Det(g1) - 1.0f) < 2e-3f;
        Check("C5", a < 1e-4f && b < 1e-4f && turns, "the pouch's magazine, either hand: the right's glove the left's mirror image across the magazine's "
                                                     "middle (%.1e off) and across the view's for a magazine mirrored there (%.1e); determinants %.5f %.5f",
              a, b, Det(g0), Det(g1));
    }
    {
        // The grenade launcher's holds: as the game's left hand has them, the right's mirrored; drawn on palms as hands.cpp gives them.
        m320::Clear();
        m320::SetHold(m320::Hold::kCarry, m320carry::kRoundInGlove, m320carry::kFingers);
        m320::Frame f;
        f.dt = kDt;
        LeftTable palm;
        handpose::Fingers fingers;
        fingers.slim = 1.0f;
        handpose::Pose(fingers, 1.0f, palm);
        for (int side = 0; side < 2; ++side) {
            f.havePalm[side] = true;
            std::memcpy(f.palm[side], palm[1], sizeof(f.palm[side]));
        }
        m320::Update(f);
        const M view = Turned(axisB, 0.9f, 0.05f, -0.2f, -0.5f);
        float most = 0.0f, mostDrawn = 0.0f, leastDet = 1e9f;
        for (const m320::Hold h : {m320::Hold::kPinch, m320::Hold::kPush, m320::Hold::kBarrel, m320::Hold::kCarry}) {
            float g0[12], g1[12], d0[12], d1[12];
            m320::GloveFor(h, 0, view.data(), g0);
            m320::GloveFor(h, 1, SmS(view).data(), g1);
            m320::DrawnGloveFor(h, 0, view.data(), d0);
            m320::DrawnGloveFor(h, 1, SmS(view).data(), d1);
            most = std::max(most, MaxDiff(g1, SmS(Load(g0)).data()));
            mostDrawn = std::max(mostDrawn, MaxDiff(d1, SmS(Load(d0)).data()));
            leastDet = std::min({leastDet, Det(g0), Det(g1), Det(d0), Det(d1)});
        }
        m320::Clear();
        Check("C6", most < 2e-5f && mostDrawn < 2e-5f && leastDet > 0.99f,
              "the grenade launcher's pinch, push, barrel and carry holds: the right's glove the left's mirrored (S g S) as held %.1e and as drawn on the "
              "palms (DrawnGloveFor) %.1e; the least determinant %.5f",
              most, mostDrawn, leastDet);
    }
    {
        shellload::Clear();
        shellload::SetHold(shellposes::kShellInGlove, shellposes::kFingers);
        const M shell = Turned(axisA, 0.6f, 0.1f, -0.1f, -0.4f);
        float g0[12], g1[12];
        shellload::GloveFor(0, shell.data(), g0);
        shellload::GloveFor(1, SmS(shell).data(), g1);
        const float d = MaxDiff(g1, SmS(Load(g0)).data());
        Check("C7", d < 2e-5f && Det(g0) > 0.99f && Det(g1) > 0.99f,
              "a shell's pinch (shellload), either hand: the right's glove the left's mirrored %.1e; determinants %.5f %.5f", d, Det(g0), Det(g1));
    }
    if (Exists("src\\scarhhook.h"))
        Check("C8", false, "src\\scarhhook.h is on this branch: the SCAR-H's hooks need their row here (each a turn, the right's never MirrorHold of the left's, "
                           "its crook on its own glove's side)");
    else
        Note("C8", "src\\scarhhook.h is not on this branch (lane-scarhlever-1209 not merged): the SCAR-H's hooks skipped, not failed");
    {
        const M right = Turned(axisB, 2.1f, 0.21f, -0.3f, -0.4f);
        M left;
        knifehand::Mirror(right.data(), left.data());
        float most = 0.0f;
        const float points[2][3] = {{-0.5f, 1.1f, 0.2f}, {-0.45f, 1.2f, 0.15f}};
        for (const auto& p : points) {
            const float twin[3] = {-p[0], p[1], p[2]};
            const std::array<float, 3> r = Apply(right, p), l = Apply(left, twin);
            const float mirrored[3] = {-r[0], r[1], r[2]};
            most = std::max(most, Dist(l.data(), mirrored));
        }
        Check("C9", std::fabs(Det(left.data()) - 1.0f) < 1e-4f && most < 1e-5f,
              "the knife's stand-in left (knifehand::Mirror of the right glove's place): a turn (%.6f), the right's points mirrored on the left's twins "
              "(%.1e)",
              Det(left.data()), most);
    }
    {
        // The right glove's line-up: the left's mirrored, S offset S (hands.cpp; E2 reads it there). The left's built in (pouch.txt's, otherhandtest's).
        const M lineUp{-0.65114f, -0.68371f, -0.32949f, 1.15898f, -0.54118f, 0.72265f, -0.43004f, -0.39106f, 0.53211f, -0.10169f, -0.84054f, 0.02741f};
        M mirrored = lineUp;
        for (const int i : {1, 2, 3, 4, 8})
            mirrored[i] = -mirrored[i];
        Check("C10", std::fabs(Det(mirrored.data()) - 1.0f) < 1e-3f && MaxDiff(mirrored, SmS(lineUp)) == 0.0f,
              "the right glove's line-up (the left's with elements 1 2 3 4 8 negated, S offset S): a turn (%.5f; the left's %.5f)", Det(mirrored.data()),
              Det(lineUp.data()));
    }
}

// ======================================================================== D
// D1: freetest's rounds through grasp.h, the hands placed simply (the takes the rounds force are taken wherever the hand is; a pistol grip's
// regrip at that side's grip point; the support where the round puts the hand on the gun's front with its grip closed, as hands.cpp's Support has it).
char Holding(const grasp::Result& r) {
    if (r.holder == grasp::Holder::kHeld || r.holder == grasp::Holder::kGlide)
        return r.trigger == 0 ? 'L' : r.trigger == 1 ? 'R' : '?';
    if (r.holder == grasp::Holder::kBarrel)
        return r.barrel == 0 ? 'l' : r.barrel == 1 ? 'r' : '?';
    return '-';
}
struct GraspRun {
    std::string order;
    int frames = 0, bad = 0;
    std::string firstBad;
};
GraspRun RunGrasp(int test) {
    GraspRun run;
    grasp::State s;
    grasp::Clear(s);
    grasp::Frame f;
    f.enabled = true;
    f.dt = kDt;
    const float gunAt[12] = {1, 0, 0, 0.0f, 0, 1, 0, 1.1f, 0, 0, 1, -0.45f};
    const float floorAt[12] = {1, 0, 0, 0.4f, 0, 1, 0, 0.05f, 0, 0, 1, -0.7f};
    const float grip[2][3] = {{0.03f, -0.09f, 0.20f}, {-0.03f, -0.09f, 0.20f}};
    std::memcpy(f.gripPoint, grip, sizeof(grip));
    const float lo[3] = {-0.04f, -0.25f, -0.05f}, hi[3] = {0.04f, 0.12f, 0.95f};
    std::memcpy(f.boxMin, lo, sizeof(lo));
    std::memcpy(f.boxMax, hi, sizeof(hi));
    std::memcpy(f.lyingRoom, floorAt, sizeof(floorAt));
    float at[2][3] = {{-0.25f, 1.0f, -0.35f}, {0.25f, 1.0f, -0.35f}};
    grasp::Result last;
    last.holder = grasp::Holder::kHeld, last.trigger = 1, last.barrel = -1;
    run.order = "R";
    double releasedAt = -1.0;
    const double lieAfter = test >= 4 ? 0.0 : 0.6;  // (grasptest's: rounds 4 on lying from the frame after the release)
    const int count = static_cast<int>(std::lround(freetest::kRound[test] * 72.0f));
    for (int n = 0; n < count; ++n) {
        const float t = static_cast<float>(n) / 72.0f;
        freetest::Step step[2];
        freetest::At(test, t, step);
        for (int k = 0; k < 2; ++k) {
            grasp::HandIn& h = f.hand[k];
            h.tracked = h.own = h.read = true;
            h.squeeze = step[k].squeeze;
            h.trigger = step[k].trigger;
            h.forceTake = step[k].forceTake;
            const freetest::Where w = step[k].where;
            const float guard[3] = {k == 0 ? 0.02f : -0.02f, -0.03f, 0.55f}, lever[3] = {0.0f, 0.06f, 0.45f};
            const float* onGun = w == freetest::Where::kGrip    ? grip[k]
                                 : w == freetest::Where::kGuard ? guard
                                 : w == freetest::Where::kLeverOver || w == freetest::Where::kLeverUnder ? lever
                                                                                                       : nullptr;
            if (onGun) {
                const std::array<float, 3> p = Apply(Load(gunAt), onGun);
                std::memcpy(at[k], p.data(), sizeof(at[k]));
            } else if (w == freetest::Where::kStandIn || w == freetest::Where::kMirror) {
                const float p[3] = {w == freetest::Where::kStandIn ? 0.25f : -0.25f, 1.0f, -0.35f};
                std::memcpy(at[k], p, sizeof(p));
            } else if (w == freetest::Where::kFront) {
                const float p[3] = {k == 0 ? -0.37f : 0.37f, 0.95f, -0.3f};
                std::memcpy(at[k], p, sizeof(p));
            }
            const float pose[12] = {1, 0, 0, at[k][0], 0, 1, 0, at[k][1], 0, 0, 1, at[k][2]};
            std::memcpy(h.pose, pose, sizeof(pose));
            const bool heldByOther = (last.holder == grasp::Holder::kHeld || last.holder == grasp::Holder::kGlide) && last.trigger == 1 - k;
            const bool barrelHere = last.holder == grasp::Holder::kBarrel && last.barrel == k;
            h.onSupport = w == freetest::Where::kGuard && step[k].squeeze >= 0.5f && (heldByOther || barrelHere);
            h.claimed = w == freetest::Where::kLeverOver || w == freetest::Where::kLeverUnder;
        }
        const bool held = last.holder != grasp::Holder::kLoose && last.holder != grasp::Holder::kStowed;
        f.haveGun = held;
        std::memcpy(f.gunRoom, gunAt, sizeof(gunAt));
        f.lying = !held && releasedAt >= 0.0 && t - releasedAt >= lieAfter - 1e-6;
        const grasp::Result r = grasp::Update(f, s);
        ++run.frames;
        // Every frame: the hold in order, its outputs the holding side's, the events the side that did them.
        const bool inHand = r.holder == grasp::Holder::kHeld || r.holder == grasp::Holder::kGlide;
        bool ok = (r.holder == grasp::Holder::kHeld && (r.trigger == 0 || r.trigger == 1) && r.barrel == -1) ||
                  (r.holder == grasp::Holder::kGlide && (r.trigger == 0 || r.trigger == 1) && (r.barrel == -1 || r.barrel == 1 - r.trigger)) ||
                  (r.holder == grasp::Holder::kBarrel && r.trigger == -1 && (r.barrel == 0 || r.barrel == 1)) ||
                  ((r.holder == grasp::Holder::kLoose || r.holder == grasp::Holder::kStowed) && r.trigger == -1 && r.barrel == -1);
        ok = ok && (r.fireHand == -1 || (inHand && r.fireHand == r.trigger));
        for (int k = 0; k < 2; ++k) {
            ok = ok && (!r.armed[k] || k == r.trigger || k == r.barrel);
            ok = ok && (!r.spent[k] || k == r.trigger);
        }
        const auto byHolder = [&](int e) { return e == -1 || e == r.trigger; };
        const auto byLast = [&](int e) { return e == -1 || e == last.trigger || e == last.barrel; };
        ok = ok && byHolder(r.pickedUp) && byHolder(r.regrip) && byHolder(r.arrived) && byHolder(r.drawn) && (r.toBarrel == -1 || r.toBarrel == r.barrel) &&
             byLast(r.letGo) && byLast(r.released) && byLast(r.stowed);
        if (!ok) {
            if (run.firstBad.empty()) {
                char what[256];
                std::snprintf(what, sizeof(what), "round %d at %.2f s: holder %d trigger %d barrel %d fireHand %d armed %d %d spent %d %d picked %d regrip %d "
                                                  "arrived %d letGo %d released %d toBarrel %d",
                              test, t, static_cast<int>(r.holder), r.trigger, r.barrel, r.fireHand, r.armed[0], r.armed[1], r.spent[0], r.spent[1], r.pickedUp,
                              r.regrip, r.arrived, r.letGo, r.released, r.toBarrel);
                run.firstBad = what;
            }
            ++run.bad;
        }
        if (r.released >= 0)
            releasedAt = t;
        const char c = Holding(r);
        if (c != run.order.back())
            run.order += c;
        last = r;
    }
    return run;
}

// D2's handmag frames (otherhandtest's): the AN-94, the module fed one hand.
constexpr float kHandIn[2][3] = {{0.5363f, 1.0976f, 0.2092f}, {-0.5363f, 1.0976f, 0.2092f}};
constexpr float kAnchorIn[2][3] = {{0.502f, 1.146f, 0.144f}, {-0.502f, 1.146f, 0.144f}};
M GloveTurn(int side, const float* fingersIn, const float* palmIn) {
    float bAlong[3] = {side == 1 ? -0.437f : 0.437f, -0.544f, 0.716f}, bPalm[3] = {side == 1 ? 0.639f : -0.639f, -0.748f, -0.179f};
    const auto norm = [](float* v) {
        const float n = Len3(v);
        for (int i = 0; i < 3; ++i)
            v[i] /= n;
    };
    const auto square = [&](float* a, float* p, float* c) {
        norm(a);
        const float d = Dot3(a, p);
        for (int i = 0; i < 3; ++i)
            p[i] -= d * a[i];
        norm(p);
        Cross3(a, p, c);
    };
    float bAcross[3], along[3] = {fingersIn[0], fingersIn[1], fingersIn[2]}, palm[3] = {palmIn[0], palmIn[1], palmIn[2]}, across[3];
    square(bAlong, bPalm, bAcross);
    square(along, palm, across);
    M m{};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            m[i * 4 + j] = along[i] * bAlong[j] + palm[i] * bPalm[j] + across[i] * bAcross[j];
    return m;
}
M GloveOn(const M& gun, const M& turn, const float* bind, const float* place) {
    M local = turn;
    local[3] = local[7] = local[11] = 0.0f;
    const std::array<float, 3> p = Apply(local, bind);
    local[3] = place[0] - p[0], local[7] = place[1] - p[1], local[11] = place[2] - p[2];
    return Mul(gun, local);
}
M LeverTurn(int side) {
    const float fingers[3] = {side == 1 ? 0.954f : -0.954f, 0.0f, 0.3f}, palm[3] = {0.0f, -1.0f, 0.0f};
    return GloveTurn(side, fingers, palm);
}
M GloveHolding(const M& gun, const float* hold, const M& part) { return Mul(Mul(gun, part), Inv(Load(hold))); }
handmag::Frame HandFrame(const handmag::Gun& gun, int side) {
    handmag::Frame f;
    f.dt = kDt;
    f.gun = &gun;
    f.gunTracked = true;
    std::memcpy(f.gunPose, kGunPose.data(), sizeof(f.gunPose));
    const float front[3] = {side == 1 ? -0.002f : 0.002f, -0.018f, 0.561f};  // (the AN-94's front: the game's left palm there, the right's mirrored)
    std::memcpy(f.frontGrip, front, sizeof(f.frontGrip));
    f.side = side;
    f.left = true;
    f.spare = true;
    f.handFree = true;
    return f;
}
void SetGlove(handmag::Frame& f, const M& glove) {
    std::memcpy(f.glove, glove.data(), sizeof(f.glove));
    const std::array<float, 3> palm = Apply(glove, kAnchorIn[f.side == 1 ? 1 : 0]);
    std::memcpy(f.palm, palm.data(), sizeof(f.palm));
    f.havePalm = true;
}
void Settle(const handmag::Gun& gun, int side) {
    handmag::Clear();
    handmag::Frame f = HandFrame(gun, side);
    f.gun = nullptr;
    handmag::Update(f);
    handmag::BeltReset();
    f = HandFrame(gun, side);
    SetGlove(f, GloveOn(kGunPose, LeverTurn(side), kHandIn[side], gun.top));
    handmag::Update(f);
}
// One way of D2: `from` has something (a fresh magazine taken at the shoulder: 0, the seated one held: 1) when the module is fed the other hand, its grip
// held on the seated magazine. The switch frame the old side's let-go only, the next 20 frames the new side's with nothing taken, then its fresh squeeze
// takes the seated one. The base grip (the AN-94 has it, as skin.cpp's row): fromBase, the seated one taken at the base grip's place (its fist's bottom
// at the floor plate), else at the middle grip's; a fresh one is held by its base as the gun has the grip (BaseFromBelly). Held by its base in the old
// hand (the take's byBase, BaseHeld) till the switch, dropped there (BaseHeld false from the switch frame, no byBase on any of the new side's frames
// before its own take), and the new hand's own take by its base only where it closes at the base grip's place (toBase), by its middle at the middle's.
bool HandOver(int from, bool fresh, bool fromBase, bool toBase, std::string& said) {
    const handmag::Gun& gun = kAn94Mag;
    const int to = 1 - from;
    Settle(gun, from);
    handmag::Frame f = HandFrame(gun, from);
    float hold[12];
    handmag::HoldFor(gun, hold, from, !fresh && fromBase);
    bool had = false, takeByBase = false;
    if (fresh) {
        const float down[3] = {0.0f, -0.3f, 0.0f};
        SetGlove(f, GloveHolding(kGunPose, hold, Moved(Id(), down)));
        handmag::Update(f);
        f.squeeze = 1.0f;
        f.shoulder = true;
        const handmag::Result t = handmag::Update(f);
        had = t.took, takeByBase = t.byBase;
        f.shoulder = false;
    } else {
        SetGlove(f, GloveHolding(kGunPose, hold, Id()));
        handmag::Update(f);
        f.squeeze = 1.0f;
        const handmag::Result t = handmag::Update(f);
        had = t.grabbed, takeByBase = t.byBase;
    }
    for (int i = 0; i < 6; ++i)
        handmag::Update(f);
    const int busy = handmag::BusySide();
    const bool wantBase = fresh ? handmag::BaseFromBelly(gun) : fromBase;
    const bool heldByBase = handmag::BaseHeld();
    handmag::Frame g = HandFrame(gun, to);
    float toHold[12];
    handmag::HoldFor(gun, toHold, to, toBase);
    SetGlove(g, GloveHolding(kGunPose, toHold, Id()));
    g.squeeze = 1.0f;
    const handmag::Result r = handmag::Update(g);
    const bool switchFrame = r.side == from && !r.grabbed && !r.took && !r.leverTaken && handmag::BusySide() == -1;
    bool dropped = !r.byBase && !handmag::BaseHeld();
    bool after = true;
    for (int i = 0; i < 20; ++i) {
        const handmag::Result q = handmag::Update(g);
        after = after && q.side == to && !q.grabbed && !q.took && !q.leverTaken && !q.letGo && q.gloveBlend == 0.0f;
        dropped = dropped && !q.byBase && !handmag::BaseHeld();
    }
    g.squeeze = 0.0f;
    handmag::Update(g);
    g.squeeze = 1.0f;
    const handmag::Result q = handmag::Update(g);
    const bool takes = q.grabbed && q.side == to && handmag::BusySide() == to;
    const bool ownGrip = q.byBase == toBase && handmag::BaseHeld() == toBase;
    char text[480];
    std::snprintf(text, sizeof(text), "the %s with %s %d (busy %d; by its base %d, BaseHeld %d, want %d) fed the %s: the switch frame the %s's let-go only %d "
                                      "(letGo %d), the next 20 the %s's taking nothing %d, the base grip dropped %d, its fresh squeeze at its %s grip's place "
                                      "takes the seated one %d, by its base %d (want %d)",
                  from == 1 ? "right" : "left", fresh ? "a fresh magazine" : fromBase ? "the seated one held low" : "the seated one held", had, busy,
                  takeByBase, heldByBase, wantBase, to == 1 ? "right" : "left", from == 1 ? "right" : "left", switchFrame, r.letGo,
                  to == 1 ? "right" : "left", after, dropped, toBase ? "base" : "middle", takes, q.byBase, toBase);
    said += said.empty() ? text : std::string("; ") + text;
    return had && busy == from && takeByBase == wantBase && heldByBase == wantBase && switchFrame && after && dropped && takes && ownGrip;
}

// D4 and D6's grenade hands (grenadetest's Rig, the parts these rows use).
constexpr float kNeck[3] = {0.0f, 1.2f, 0.0f};
constexpr float kLeftChest[3] = {-0.08f, 1.02f, -0.12f};
struct GrenadeRig {
    grenade::Settings s;
    grenade::State st;
    grenade::Frame f;
    GrenadeRig() {
        s.on = true;
        f.dt = kDt;
        f.awake = true;
        f.body = true;
        std::memcpy(f.neck, kNeck, sizeof(kNeck));
        f.count = 3;
        f.sinceThrow = 1e9f;
        for (int k = 0; k < 2; ++k) {
            grenade::Hand& h = f.hand[k];
            h.tracked = h.read = h.own = h.empty = true;
            const float at[3] = {k == 0 ? -0.25f : 0.25f, 0.9f, -0.35f};
            Place(k, at);
            h.pose[0] = h.pose[5] = h.pose[10] = 1.0f;
        }
        Step();
    }
    void Place(int k, const float* at) { f.hand[k].pose[3] = at[0], f.hand[k].pose[7] = at[1], f.hand[k].pose[11] = at[2]; }
    grenade::Result Step() { return grenade::Update(s, f, st); }
};

void RowsD() {
    {
        const struct {
            int test;
            const char* want;
        } rounds[] = {{1, "R-LrL-RlR"}, {12, "R-L-R"}, {14, "RlR-LrL-R"}};
        for (const auto& round : rounds) {
            const GraspRun run = RunGrasp(round.test);
            Check("D1", run.bad == 0 && run.order == round.want,
                  "grasp over freetest's round %d (%d frames at 72 Hz): the holds in order %s (want %s: R and L the pistol grip's hand, r and l the front's "
                  "alone, - none); every frame's fireHand, armed, spent and events the holding side's: %d frames off%s%s",
                  round.test, run.frames, run.order.c_str(), round.want, run.bad, run.firstBad.empty() ? "" : "; the first: ", run.firstBad.c_str());
        }
    }
    {
        std::string said;
        // (The base grip on, as a player with "magbase 1" has it: off by default again since 0.1.23, on in 0.1.22; handmag's own start is off.)
        handmag::SetBaseGrip(true);
        const bool a = HandOver(1, true, false, false, said), b = HandOver(0, false, false, false, said);
        const bool c = HandOver(0, false, true, false, said), d = HandOver(1, false, true, true, said), e = HandOver(0, true, false, true, said);
        handmag::Clear();
        Check("D2", a && b && c && d && e && kAn94Mag.baseHold != nullptr,
              "handmag::Update, the hand at work changed with something in the last one (the AN-94, its base grip as skin.cpp has it): %s", said.c_str());
    }
    {
        knifehand::In in;
        in.mode = knifehand::Mode::kOn;
        in.measured = in.approved = in.knifeUp = in.drawsMeasured = in.handsOn = in.gameHand = in.gloves = true;
        in.seen[0] = in.seen[1] = true;
        const int hands[] = {1, 1, 1, 0, 0, 0, 1, 1, 0, 0};
        int last = -1, wrong = 0, switches = 0;
        for (const int h : hands) {
            in.hand = h;
            in.lastHand = last;
            const knifehand::Gate g = knifehand::Step(in);
            switches += last >= 0 && h != last;
            wrong += g.hand != h;
            last = g.hand;
        }
        // The new hand unseen on the switch frame: nowhere, never the old.
        in.hand = 0, in.lastHand = 1, in.seen[0] = false;
        const knifehand::Gate unseen = knifehand::Step(in);
        in.seen[0] = true;
        // The test's left (knifehand test left) the same.
        in.mode = knifehand::Mode::kTest, in.forceLeft = true, in.hand = 1, in.lastHand = 1;
        const knifehand::Gate forced = knifehand::Step(in);
        Check("D3", wrong == 0 && switches == 3 && unseen.hand == -1 && forced.hand == 0,
              "knifehand::Step: the knife drawn by the other hand in that hand on the switch frame (%d switches, %d frames in another hand); the new hand "
              "unseen then: nowhere (%d), never the old; the test's left: the left (%d)",
              switches, wrong, unseen.hand, forced.hand);
    }
    {
        // A take by either hand: side and pinSide the other, every frame it's held; the other hand's squeeze at the chest changes nothing.
        bool ok = true;
        std::string said;
        for (const int k : {0, 1}) {
            GrenadeRig g;
            g.Place(k, kLeftChest);
            g.Step();
            g.f.hand[k].squeeze = 0.95f;
            const grenade::Result take = g.Step();
            bool every = take.event == grenade::Event::kTaken && take.side == k && take.pinSide == 1 - k;
            for (int i = 0; i < 40; ++i) {
                if (i == 10)
                    g.Place(1 - k, kLeftChest);
                g.f.hand[1 - k].squeeze = i >= 12 && i < 30 ? 0.95f : 0.0f;
                const grenade::Result r = g.Step();
                every = every && r.holding && r.side == k && r.pinSide == 1 - k && r.busy[k] && r.event != grenade::Event::kTaken;
            }
            char text[160];
            std::snprintf(text, sizeof(text), "the %s takes: side %d pinSide %d on the take frame and every one of 40 after, the other's squeeze at the chest "
                                              "taking nothing %d",
                          k == 0 ? "left" : "right", take.side, take.pinSide, every);
            said += said.empty() ? text : std::string("; ") + text;
            ok = ok && every;
        }
        Check("D4", ok, "grenade::Update: %s", said.c_str());
    }
    {
        // The hand at work never the gun's: the grenade launcher's and a shell's, the gun changing hands every 10 frames, nothing in either hand.
        m320::Clear();
        shellload::Clear();
        shellload::SetHold(shellposes::kShellInGlove, shellposes::kFingers);
        m320::Frame mf;
        mf.dt = kDt;
        mf.active = true;
        mf.gunTracked = true;
        std::memcpy(mf.gunPose, kGunPose.data(), sizeof(mf.gunPose));
        std::memcpy(mf.headPose, Id().data(), sizeof(mf.headPose));
        mf.loaded = true, mf.spare = true;
        shellload::Frame sf;
        sf.dt = kDt;
        sf.active = true;
        sf.gun = &r870rows::kShells;
        sf.gunTracked = true;
        std::memcpy(sf.gunPose, kGunPose.data(), sizeof(sf.gunPose));
        std::memcpy(sf.headPose, Id().data(), sizeof(sf.headPose));
        for (int k = 0; k < 2; ++k) {
            const float at[3] = {k == 0 ? -0.3f : 0.3f, -0.4f, -0.2f};
            const M glove = Moved(Id(), at);
            mf.hand[k].tracked = sf.hand[k].tracked = true;
            std::memcpy(mf.hand[k].glove, glove.data(), sizeof(mf.hand[k].glove));
            std::memcpy(sf.hand[k].glove, glove.data(), sizeof(sf.hand[k].glove));
        }
        int wrongM = 0, wrongS = 0, frames = 0;
        for (int n = 0; n < 60; ++n) {
            mf.gunHand = sf.gunHand = (n / 10) % 2 == 0 ? 1 : 0;
            const m320::Result mr = m320::Update(mf);
            const shellload::Result sr = shellload::Update(sf);
            wrongM += mr.side != 1 - mf.gunHand;
            wrongS += sr.side != 1 - sf.gunHand;
            ++frames;
        }
        m320::Clear();
        shellload::Clear();
        Check("D5", wrongM == 0 && wrongS == 0,
              "the hand at work the one not holding the gun, the gun changing hands every 10 frames (%d frames, the switch frames too): the grenade "
              "launcher's %d frames off, a shell's %d",
              frames, wrongM, wrongS);
    }
    {
        // No cross-talk. grasp: held by the right, the left's grip and trigger worked far from anything; the right lets go, takes it back.
        grasp::State a, b;
        grasp::Clear(a);
        grasp::Clear(b);
        grasp::Frame f;
        f.enabled = true;
        f.dt = kDt;
        const float gunAt[12] = {1, 0, 0, 0.0f, 0, 1, 0, 1.1f, 0, 0, 1, -0.45f};
        const float floorAt[12] = {1, 0, 0, 0.4f, 0, 1, 0, 0.05f, 0, 0, 1, -0.7f};
        const float grip[2][3] = {{0.03f, -0.09f, 0.20f}, {-0.03f, -0.09f, 0.20f}};
        std::memcpy(f.gripPoint, grip, sizeof(grip));
        const float lo[3] = {-0.04f, -0.25f, -0.05f}, hi[3] = {0.04f, 0.12f, 0.95f};
        std::memcpy(f.boxMin, lo, sizeof(lo));
        std::memcpy(f.boxMax, hi, sizeof(hi));
        std::memcpy(f.gunRoom, gunAt, sizeof(gunAt));
        std::memcpy(f.lyingRoom, floorAt, sizeof(floorAt));
        for (int k = 0; k < 2; ++k) {
            grasp::HandIn& h = f.hand[k];
            h.tracked = h.own = h.read = true;
            const float pose[12] = {1, 0, 0, k == 0 ? -1.5f : 0.25f, 0, 1, 0, 1.0f, 0, 0, 1, k == 0 ? 1.5f : -0.35f};
            std::memcpy(h.pose, pose, sizeof(pose));
        }
        int differ = 0;
        bool lying = false;
        std::string order = "-";
        for (int n = 0; n < 300; ++n) {
            grasp::Frame fa = f, fb = f;
            const float right = n < 100 ? 1.0f : n < 140 ? 0.0f : 1.0f;
            fa.hand[1].squeeze = fb.hand[1].squeeze = right;
            fa.hand[1].trigger = fb.hand[1].trigger = (n / 7) % 2 ? 0.9f : 0.0f;
            fa.hand[1].forceTake = fb.hand[1].forceTake = n == 140;
            fb.hand[0].squeeze = (n / 5) % 2 ? 1.0f : 0.0f;
            fb.hand[0].trigger = (n / 3) % 2 ? 1.0f : 0.0f;
            fa.haveGun = fb.haveGun = !lying;
            fa.lying = fb.lying = lying;
            const grasp::Result ra = grasp::Update(fa, a), rb = grasp::Update(fb, b);
            differ += ra.holder != rb.holder || ra.trigger != rb.trigger || ra.barrel != rb.barrel || ra.fireHand != rb.fireHand ||
                      ra.armed[1] != rb.armed[1] || ra.spent[1] != rb.spent[1] || ra.letGo != rb.letGo || ra.released != rb.released ||
                      ra.pickedUp != rb.pickedUp || ra.arrived != rb.arrived || std::memcmp(&ra.glide, &rb.glide, sizeof(float)) != 0;
            lying = ra.holder == grasp::Holder::kLoose;
            if (Holding(ra) != order.back())
                order += Holding(ra);
        }
        // grenade: held by the right, the left's grip and trigger worked away from the grenade and the chest.
        GrenadeRig ga, gb;
        for (GrenadeRig* g : {&ga, &gb}) {
            g->Place(1, kLeftChest);
            g->Step();
            g->f.hand[1].squeeze = 0.95f;
            g->Step();
            const float away[3] = {-0.6f, 0.7f, -0.6f};
            g->Place(0, away);
        }
        int differG = 0;
        for (int n = 0; n < 120; ++n) {
            gb.f.hand[0].squeeze = (n / 5) % 2 ? 0.95f : 0.0f;
            gb.f.hand[0].trigger = (n / 3) % 2 ? 0.9f : 0.0f;
            const grenade::Result ra = ga.Step(), rb = gb.Step();
            differG += ra.side != rb.side || ra.holding != rb.holding || std::memcmp(ra.point, rb.point, sizeof(ra.point)) != 0 || ra.busy[1] != rb.busy[1] ||
                       ra.event != rb.event;
        }
        const bool heldG = ga.st.holding && ga.st.side == 1;
        // m320: the rifle in the right; the left, at work, opens the fired launcher by its release on the launcher's grip, comes off it, takes a 40mm at
        // the belly and holds it (m320test's own steps: its Base, Open and TakeAtBelly); in one run the rifle hand's grip and trigger are worked all along.
        const auto runM320 = [&](bool work, int* took, int* released) {
            std::vector<float> out;
            m320::Clear();
            m320::Frame mf;
            mf.dt = kDt;
            mf.active = true;
            M head = Id();
            head[7] = 1.2f;
            std::memcpy(mf.headPose, head.data(), sizeof(mf.headPose));
            const M level{-1, 0, 0, 0.15f, 0, 1, 0, -0.25f, 0, 0, -1, -0.20f};  // (m320test's kGunLevel: ahead, 15 cm right, 25 cm down)
            std::memcpy(mf.gunPose, level.data(), sizeof(mf.gunPose));
            const M room = Mul(head, level);
            std::memcpy(mf.gunRoom, room.data(), sizeof(mf.gunRoom));
            mf.haveGunRoom = mf.gunTracked = true;
            mf.gunHand = 1;
            mf.neck[0] = 0.0f, mf.neck[1] = 1.2f - 0.075f, mf.neck[2] = 0.08f;
            mf.haveBody = true;
            mf.loaded = false;  // (fired)
            mf.spare = true;
            const float mid[3] = {0.5363f, 1.0976f, 0.2092f};
            const auto inView = [&](int side, const float* view) {
                M g = Id();
                const float at[3] = {side == 1 ? -mid[0] : mid[0], mid[1], mid[2]};
                g[3] = view[0] - at[0], g[7] = view[1] - at[1], g[11] = view[2] - at[2];
                std::memcpy(mf.hand[side].glove, g.data(), sizeof(mf.hand[side].glove));
                const std::array<float, 3> r = Apply(head, view);
                std::memcpy(mf.hand[side].gripRoom, r.data(), sizeof(mf.hand[side].gripRoom));
            };
            const auto onGun = [&](int side, const float* p) { inView(side, Apply(level, p).data()); };
            for (int k = 0; k < 2; ++k)
                mf.hand[k].tracked = true;
            const float away[3] = {0.30f, -0.25f, 0.20f}, rifleGrip[3] = {0.0f, -0.08f, 0.22f};
            onGun(0, away);
            onGun(1, rifleGrip);
            float gripB[3];
            m320::GripMiddle(gripB);
            const float bellyRoom[3] = {mf.neck[0] + ammozone::kBelly[0], mf.neck[1] + ammozone::kBelly[1], mf.neck[2] - ammozone::kBelly[2]};
            const std::array<float, 3> belly = Apply(Inv(head), bellyRoom);
            *took = *released = 0;
            for (int n = 0; n < 120; ++n) {
                // 0-1 nothing; 2 on the launcher's grip; 4 its release; 30 off it; 32 at the belly, open; 33 squeezed; 60 let go.
                if (n == 2) {
                    mf.hand[0].onGripB = true, mf.hand[0].squeeze = 1.0f;
                    onGun(0, gripB);
                }
                mf.releasePress = n == 4;
                mf.hand[0].trigger = n == 4 ? 1.0f : 0.0f;
                if (n == 30) {
                    mf.hand[0].onGripB = false, mf.hand[0].squeeze = 0.0f;
                    onGun(0, away);
                }
                if (n == 32)
                    inView(0, belly.data());
                if (n == 33)
                    mf.hand[0].squeeze = 1.0f;
                if (n == 60)
                    mf.hand[0].squeeze = 0.0f;
                if (work) {
                    mf.hand[1].squeeze = (n / 4) % 2 ? 1.0f : 0.0f;
                    mf.hand[1].trigger = (n / 3) % 2 ? 1.0f : 0.0f;
                }
                const m320::Result r = m320::Update(mf);
                *took += r.took, *released += r.released;
                out.push_back(static_cast<float>(r.side));
                out.push_back(r.gloveBlend);
                out.push_back(static_cast<float>(r.hold));
                out.push_back(r.handRound ? 1.0f : 0.0f);
                out.push_back(static_cast<float>(r.handSide));
                out.push_back(r.took ? 1.0f : 0.0f);
                out.push_back(r.released ? 1.0f : 0.0f);
                out.push_back(r.putBack ? 1.0f : 0.0f);
                out.insert(out.end(), r.gloveOnGun, r.gloveOnGun + 12);
                out.insert(out.end(), r.roundInGlove, r.roundInGlove + 12);
            }
            m320::Clear();
            return out;
        };
        int tookQuiet = 0, releasedQuiet = 0, tookWorked = 0, releasedWorked = 0;
        const std::vector<float> quiet = runM320(false, &tookQuiet, &releasedQuiet), worked = runM320(true, &tookWorked, &releasedWorked);
        const bool sameM = quiet.size() == worked.size() && std::memcmp(quiet.data(), worked.data(), quiet.size() * sizeof(float)) == 0;
        Check("D6", differ == 0 && differG == 0 && heldG && sameM && order == "-R-R" && tookQuiet == 1 && releasedQuiet == 1,
              "no cross-talk: grasp, the right holding, letting go and taking it back (%s) while the left's grip and trigger are worked far off: the "
              "right's and the hold's outputs bit for bit (%d frames differ of 300); grenade, held by the right %d while the left's are worked away: %d "
              "of 120 differ; the grenade launcher's hand at work (the left: its release %d, a 40mm from the belly %d) while the rifle hand's grip and "
              "trigger are worked: bit for bit %d",
              order.c_str(), differ, heldG, differG, releasedQuiet, tookQuiet, sameM);
    }
}

// ======================================================================== E
void RowsE() {
    const std::string input = ReadText("src/input.cpp"), hands = ReadText("src/hands.cpp"), skin = ReadText("src/skin.cpp");
    if (input.empty() || hands.empty() || skin.empty()) {
        Check("E1", false, "src\\input.cpp, src\\hands.cpp or src\\skin.cpp not read (run from the worktree's root)");
        return;
    }
    {
        std::string missing;
        const bool ok = InOrder(input, {"g_handPaths[0] = Path(\"/user/hand/left\");", "g_handPaths[1] = Path(\"/user/hand/right\");"}, &missing);
        Check("E1", ok, "input.cpp: the hand paths the left's [0], then the right's [1]%s%s", ok ? "" : "; missing: ", missing.c_str());
    }
    {
        std::string missing;
        const bool left = InOrder(hands, {"if (input::HandPose(0, grip)) {", "Compose(controller, g_leftOffset, glove);",
                                          "Compose(fromHead, g_lining ? g_heldLeft : glove, t.leftPose);",
                                          "float index = fixed ? fixed[0] : input::LeftTrigger(), grip = fixed ? fixed[1] : input::LeftSqueeze(),",
                                          "thumb = fixed ? fixed[2] : input::LeftThumbOnStick() ? 1.0f : 0.0f;", "fingers.curl[0] = g_index;"},
                                  &missing);
        const bool right = InOrder(hands, {"input::AimPose(aim) && HandPoseOf(1, grip)", "mirrored[1] = -mirrored[1], mirrored[2] = -mirrored[2], mirrored[3] = -mirrored[3];",
                                           "mirrored[4] = -mirrored[4], mirrored[8] = -mirrored[8];", "Compose(controller, mirrored, hand);",
                                           "Compose(fromHead, hand, t.rightPose);"},
                                   &missing);
        const bool rightFingers = hands.find("g_indexBy[1] += (TriggerOf(1) - g_indexBy[1]) * 0.35f;") != std::string::npos &&
                                  hands.find("g_gripBy[1] += (SqueezeOf(1) - g_gripBy[1]) * 0.35f;") != std::string::npos;
        int crossed = 0;
        for (const char* p : {"(TriggerOf(0) - g_indexBy[1])", "(SqueezeOf(0) - g_gripBy[1])", "(ThumbOf(0) ? 1.0f : 0.0f) - g_thumbBy[1]",
                              "(TriggerOf(1) - g_indexBy[0])", "(SqueezeOf(1) - g_gripBy[0])", "(ThumbOf(1) ? 1.0f : 0.0f) - g_thumbBy[0]",
                              "input::LeftTrigger() - g_indexBy[1]", "input::LeftSqueeze() - g_gripBy[1]"})
            crossed += CountOf(hands, p);
        Check("E2", left && right && rightFingers && crossed == 0,
              "hands.cpp: the left glove from the left controller (input::HandPose(0)) through its line-up, its fingers from the left's trigger, grip and "
              "thumb %d; the right from HandPoseOf(1) through the line-up mirrored (elements 1 2 3 4 8 negated) %d; the right's fingers from side 1's "
              "own %d; one side's input into the other's fingers %d times%s%s",
              left, right, rightFingers, crossed, missing.empty() ? "" : "; missing: ", missing.c_str());
    }
    {
        const size_t table = skin.find("constexpr ArmDraw kArmDraws[] = {");
        const size_t a = table == std::string::npos ? table : skin.find('"', table);
        const size_t b = a == std::string::npos ? a : skin.find('"', a + 1);
        const std::string roles = a == std::string::npos || b == std::string::npos ? std::string() : skin.substr(a + 1, b - a - 1);
        const bool ok = roles == std::string(23, 'L') + std::string(22, 'R');
        Check("E3", ok, "skin.cpp: the gloves' draw's roles 23 'L' (the left's 0-22) then 22 'R' (the right's 23-44): \"%s\"", roles.c_str());
    }
    {
        // Each role's case: 'L' and 'l' read only the left's, 'R' and 'r' only the right's.
        const char* leftData[] = {"leftPose", "leftFingers", "forearm[0]", "fold[0]", "rigLeftForearm", "leftFree", "gameLeft", "t.left", "arm[0]", "leftFolds",
                                  "leftArm", "wholeLeft"};
        const char* rightData[] = {"rightGlovePose", "rightFingers", "forearm[1]", "fold[1]", "rightGunPose", "rightLauncherPose", "deltaRight", "rightGlove",
                                   "rightOnGrip", "rightHere", "arm[1]", "rightFolds"};
        int cases = 0;
        std::string wrong;
        // DrawLauncherRig places its palette by PlaceOnRig (the bare arms' with a gun in hand too): its role cases are there.
        const std::string launcher = BodyOf(skin, "bool DrawLauncherRig(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {");
        const bool byRig = launcher.find("if (!PlaceOnRig(t, draw, bones, now, !t_noLearn))") != std::string::npos && launcher.find("case '") == std::string::npos;
        for (const char* head : {"bool DrawArms(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {",
                                 "bool PlaceOnRig(const skin::HandTargets& t, const ArmDraw& draw, float* bones, ULONGLONG now, bool learn, const float* forearmsDraw, "
                                 "RigPlaced* placedOut) {"}) {
            const std::string body = BodyOf(skin, head);
            for (const char role : {'L', 'R', 'l', 'r'}) {
                const std::string label = std::string("case '") + role + "':";
                for (size_t at = body.find(label); at != std::string::npos; at = body.find(label, at + label.size())) {
                    const size_t end = body.find("case '", at + label.size());
                    const std::string piece = body.substr(at, end == std::string::npos ? std::string::npos : end - at);
                    ++cases;
                    const bool isLeft = role == 'L' || role == 'l';
                    for (const char* other : isLeft ? rightData : leftData)
                        if (piece.find(other) != std::string::npos)
                            wrong += std::string(" ") + (std::strstr(head, "DrawArms") ? "DrawArms" : "PlaceOnRig") + " '" + role + "' reads " + other;
                }
            }
        }
        Check("E4", byRig && cases == 8 && wrong.empty(),
              "skin.cpp's DrawArms and DrawLauncherRig (its palette placed by PlaceOnRig %d): %d role cases ('L', 'R', 'l', 'r' each), each reading only "
              "its own side's data%s%s",
              byRig, cases, wrong.empty() ? "" : ":", wrong.c_str());
    }
    {
        std::string missing;
        const std::string knife = BodyOf(skin, "bool DrawKnifePart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, int d) {");
        const bool k = InOrder(knife, {"if (side < 0)", "if (side == 1) {", "if (t.rightGlove != skin::kRightOwn)", "std::memcpy(hand, t.rightGlovePose, sizeof(hand));",
                                       "} else {", "if (!t.left)", "std::memcpy(hand, t.leftPose, sizeof(hand));"},
                               &missing);
        const std::string m67 = BodyOf(skin, "bool M67PartsNow(ID3D11DeviceContext* ctx, const grenadedraw::Latched& d, M67Parts& out) {");
        const bool body = InOrder(m67, {"if (d.hand == 1 && t.rightGlove == skin::kRightOwn) {", "grenadedraw::HandBone(t.rightGlovePose, 32,",
                                        "} else if (d.hand == 0 && t.left) {", "grenadedraw::HandBone(t.leftPose, 1,"},
                                  &missing);
        const bool ring = InOrder(m67, {"const bool fingerDrawn = d.ringHand == 1 ? t.rightGlove == skin::kRightOwn : d.ringHand == 0 && t.left;",
                                        "if (d.ringHand == 1 && t.rightGlove == skin::kRightOwn) {", "grenadedraw::HandBone(t.rightGlovePose, 31,",
                                        "} else if (d.ringHand == 0 && t.left) {", "grenadedraw::HandBone(t.leftPose, 15,"},
                                  &missing);
        const int sides = CountOf(m67, "d.hand == "), ringSides = CountOf(m67, "d.ringHand == ");
        Check("E5", k && body && ring && sides == 2 && ringSides == 4,
              "skin.cpp: DrawKnifePart's side 1 only with the right glove its own (kRightOwn), side 0 only with the left tracked, no side nowhere %d; "
              "M67PartsNow's body the same %d, its ring on the index the same %d (%d and %d side tests: nothing else)%s%s",
              k, body, ring, sides, ringSides, missing.empty() ? "" : "; missing: ", missing.c_str());
    }
    {
        const std::string held = BodyOf(skin, "bool DrawHeldPart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
        const int all = CountOf(skin, "MirroredFaces mirrored(ctx);"), inHeld = CountOf(held, "MirroredFaces mirrored(ctx);");
        bool covers = true;
        for (size_t at = held.find("MirroredFaces mirrored(ctx);"); at != std::string::npos; at = held.find("MirroredFaces mirrored(ctx);", at + 1)) {
            const size_t from = at > 700 ? at - 700 : 0;
            covers = covers && held.substr(from, at - from).find("other side") != std::string::npos;
        }
        const std::string keep = BodyOf(hands, "bool KeepOutOfGunRight(const float* gunPose, const float* glove, const handpose::Fingers& fingers, float width, float* shiftView, float* touch) {");
        int strays = 0;
        std::istringstream lines(keep);
        for (std::string line; std::getline(lines, line);) {
            if (line.find("mirrored") == std::string::npos)
                continue;
            const bool known = line.find("float bones[handpose::kBones][12], inverse[12], mirrored[12], toGun[12], shift[3];") != std::string::npos ||
                               line.find("std::memcpy(mirrored, glove, sizeof(mirrored));") != std::string::npos ||
                               line.find("mirrored[0] = -mirrored[0], mirrored[4] = -mirrored[4], mirrored[8] = -mirrored[8];") != std::string::npos ||
                               line.find("Compose(inverse, mirrored, toGun);") != std::string::npos;
            strays += !known;
        }
        const bool keepOk = !keep.empty() && strays == 0 && keep.find("palette") == std::string::npos && keep.find("Draw") == std::string::npos;
        Check("E6", all == 2 && inHeld == 2 && covers && keepOk,
              "skin.cpp: MirroredFaces (a draw turned inside out, its culling flipped) %d times, %d of them DrawHeldPart's cover's other side %d; "
              "hands.cpp's KeepOutOfGunRight: its mirrored glove (determinant -1) only into the collision's measure, never a palette %d (%d other "
              "uses). A new draw with a determinant of -1 comes into this row with its culling flip",
              all, inHeld, covers, keepOk, strays);
    }
}

}  // namespace

int main() {
    RowsA();
    RowsB();
    RowB8();
    std::set<const float*> reached;
    RowsC(reached);
    {
        // B8's other half: every hold of the lists reached by C4 through its gun, or read by no code of the game's at all (said).
        std::string unreached;
        int unread = 0;
        for (const NamedHold& h : kHolds) {
            if (reached.count(h.hold))
                continue;
            if (std::strcmp(h.name, "kBeltPinchHold") == 0) {
                ++unread;
                continue;
            }
            unreached += std::string(" ") + h.name;
        }
        Check("B8", unreached.empty(), "every listed hold reached by C4 through its gun (%zu of %zu; %d read by no code of the game's, the M240's belt pinch: "
                                       "tools\\stretchtest's only)%s%s",
              reached.size(), std::size(kHolds), unread, unreached.empty() ? "" : "; not reached:", unreached.c_str());
    }
    RowsD();
    RowsE();
    std::printf("handednesstest: %d of %d checks failed, %d notes (things not on this branch)\n", g_failed, g_checks, g_notes);
    return g_failed;
}
