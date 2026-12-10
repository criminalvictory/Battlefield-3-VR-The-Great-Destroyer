#pragma once
// The knife in the hand (THE KNIFE: docs/research/knife.md section 4; the owner's rules: the game's own hold first, never a guessed hand, either hand).
// What Uprising's run measured on 2026-12-02 (drawscan 90 and allrec 14 with the knife up, build\handover\UPRISING_RUN_2026-12-02.md): the game draws its
// knife as 4380 indices from 0 (stride 48, stencil 32, the player's own 60-bone palette, the knife on bone 0), its depth pass 6000 from 6300 (stride
// 16, the knife and its tags, bone 0 the knife's frame too), the dog tags 1620 from 4380 and their chain 300 from 6000; where its own (hidden) hand would
// hold it, 0.42 m ahead, 0.12 m right and 0.12 m below the game's eye, head-locked, its slash sweeping it 0.6 m across the view. With the knife up free
// hands sleep and the mod moves no arm draw (skin.cpp's DrawArms leaves the gloves alone without the M416 drawn lately, DrawLauncherRig without a held
// gun), so what the player saw in the run's pictures (p2_knife_down70.png) is the game's own right fist on the knife, both head-locked.
//
// The design: the game's own right hand and its knife, as the game draws them, moved together onto the player's hand. The knife's frame is taken
// relative to the game's right PALM (the gloves' bone 32: kAnchor below) of the same frame (a pair), and every bone of the knife's draws of a frame
// placed by one pair, the frame before's, the one the glove's fingers are drawn with too ("One place a frame" below), on the glove the mod draws at the
// knife's controller:
//   - the right hand: placed = hand * inverse(palm) * bone, hand the free right glove's pose (hands.cpp's g_rightFree: the left glove's line-up
//     mirrored, the place the player's right hand is drawn at when free); the glove itself drawn with the game's own right hand relative to that palm
//     (hands.cpp's rightFingers = inverse(palm) * each of 23-44: the palm's own entry the identity), so the palm is where the free glove's palm is, the
//     fingers are the game's own on the knife, bone for bone, and the knife sits in them exactly as the game has it at rest (since 2026-12-02 evening
//     held there through the game's own attack: the Hold below; "knifehand path" brings back its slash's in-hand moves frame by frame, kSlashPath);
//   - the left hand: the same hold mirrored onto the left glove (its bind space the right's mirror image across x = 0: handpose.h's Mirror), placed =
//     hand * S * inverse(palm) * bone * Z, hand the left glove's pose, S = diag(-1, 1, 1) the gloves' mirror, Z = diag(1, 1, -1) the knife's own flat
//     plane (its mesh is symmetric in its thickness: z -0.016..0.017, kniferows.h), so the knife drawn is the mirror image of the right hand's, a proper
//     turn (determinant +1, its faces as they were), its edge where the mirrored grip puts it; the left glove drawn with the right hand's table
//     mirrored (handpose::RightToLeft: the left palm, bone 1, the identity too).
// Why the palm, not the wrist (the second session, 2026-12-02, build\survey\s2_knife_allrec14.bin frame-paired): on the glove's root, the wrist bone 37,
// the knife sways 2.2 degrees and 2.9 mm at idle and turns up to 55 degrees through a slash, because the game bends its wrist bone against the hand; on
// the palm 32 (and on the fingers with it) the knife is still within 0.07 mm and 0.001 degrees at idle. Taken on the wrist, the drawn palm turned with
// the game's wrist, away from the controller the player holds; taken on the palm, the palm stays on the controller and the player's own wrist is the
// wrist (the glove's cuff rides the arm solved from the hand, as every glove's).
// Nothing of the hold is a number of the mod's: the game's own animation gives it. ON BY DEFAULT since the owner's look in the headset (2026-12-02 ~17:30,
// Uprising's start, "knifehand test" written live: "the placement looks good"): kniferows.h's hold row measured, its path recorded and approved
// (HoldReady), so no line, or "knifehand 1", draws the knife in the hand that holds it; "knifehand 0" the old way (the player's own empty hands, the
// knife not drawn: emptyhands.h, which is also the fallback whenever the knife can't be drawn in a hand: its hand unseen, the game's hand not read
// yet, ...); "knifehand test" (and "test left") runs it for the measuring sessions whatever the row says. Pure, header only: tools/knifehandtest.cpp
// runs it as skin.cpp and hands.cpp do.
// Dima's machete (Comrades: his kit's slot 7, his knife there; docs/research/knife.md section 9) the same way, by its own rows: its draws measured in
// Comrades on 2026-12-09 (kDraws: the machete's frame on bone 0, as the knife's), its rest on the game's palm, its slash, its idle hand and its grip
// fitted on Dima's own hand (kniferows.h kMacheteHold, kMacheteSlashPath, kMacheteHoldHand, kMacheteGrip): placed by the same Place, the left hand's
// the same mirror (its mesh symmetric in its thickness too: z -0.0197..0.0197). It has its own switch (MacheteOn): not in the hand for players till
// the owner approves its pictures (kniferows.h kMacheteApproval, the one constant); weapon.txt "machetehand 1" draws it in the hand for the films.

#include <cmath>
#include <cstdint>
#include <cstring>

#include "handpose.h"
#include "kniferows.h"

namespace knifehand {

// ---- The draws ----
struct Draw {
    uint32_t count, start;
    bool frame;     // its own palette's bone 0 is the knife's frame (the colour pass and the depth pass); else it rides the knife (the tags, their chain)
    bool measured;  // seen so in the game: the knife's in Uprising (2026-12-02), the machete's in Comrades (2026-12-09, build\survey\Machete_draws.txt)
    bool machete;   // Dima's machete's: placed only with the machete in the hand on (MacheteOn) and on his levels (skin.cpp's DrawKnifePart)
    const char* what;
};
inline constexpr Draw kDraws[] = {
    {4380, 0, true, true, false, "the knife"},
    {6000, 6300, true, true, false, "the knife's depth pass (the knife and its tags)"},
    {1620, 4380, false, true, false, "its dog tags"},
    {300, 6000, false, true, false, "the tags' chain"},
    {3990, 0, true, true, true, "the machete"},
    {3990, 3990, true, true, true, "the machete's depth pass"},
};
constexpr int kDrawCount = static_cast<int>(sizeof(kDraws) / sizeof(kDraws[0]));
// Which of them a draw is (its base vertex 0, as all of them), -1 none.
constexpr int DrawOf(uint32_t count, uint32_t start, int32_t base) {
    if (base != 0)
        return -1;
    for (int i = 0; i < kDrawCount; ++i)
        if (kDraws[i].count == count && kDraws[i].start == start)
            return i;
    return -1;
}

// ---- The game's right hand (the gloves' draws, skin.cpp's kArmDraws[0] and [1]) ----
constexpr uint32_t kGlovesCount = 13755, kGlovesStart = 15051;            // the colour draw: its palette numbers the gloves' bones (23-44 the right)
constexpr uint32_t kGlovesDepthCount = 7617, kGlovesDepthStart = 49995;   // their depth pass, numbered its own way (handpose.h kGloveDepthRight)
constexpr int kWrist = 37;       // the right glove's root, its wrist (the left's 0 mirrored: handpose.h kRightOfLeft)
constexpr int kDepthWrist = 17;  // ... in the depth pass (handpose.h kGloveDepthRight[17] == 37)
constexpr int kFirst = 23, kBones = 22;
constexpr int kPalm = 32;        // the right palm bone (the left's 1 mirrored)
// The bone the hold is taken on (the knife's place, the hand's table): the palm (above, "Why the palm").
constexpr int kAnchor = kPalm;
inline constexpr float kRightPalm[3] = {-0.505f, 1.129f, 0.150f};  // the right palm's middle in the gloves' bind space (skin.cpp's), through the palm
inline constexpr float kTip[3] = {0.0f, -0.2449f, 0.0f};          // the knife's tip in its own mesh (kniferows.h kKnife)
inline constexpr float kPommel[3] = {0.0f, 0.0870f, 0.0f};        // ... its pommel
inline constexpr float kGripMiddle[3] = {0.0f, 0.0211f, 0.0f};    // ... its grip's middle (y -0.0449 to +0.0870: kniferows.h kKnife's grip)

// ---- 3x4 matrices, rows: rotation | translation (as skin.cpp's palettes) ----
inline void Compose(const float* a, const float* b, float* out) {
    float r[12];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        r[i * 4 + 3] = a[i * 4] * b[3] + a[i * 4 + 1] * b[7] + a[i * 4 + 2] * b[11] + a[i * 4 + 3];
    }
    std::memcpy(out, r, sizeof(r));
}
inline float Det(const float* m) {
    return m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
}
// Any 3x4 whose 3x3 isn't singular (the game's bones are rigid, a hidden one scaled to 1e-4: still invertible); false otherwise or not finite.
inline bool Invert(const float* m, float* out) {
    const float det = Det(m);
    if (!std::isfinite(det) || std::fabs(det) < 1e-12f)
        return false;
    const float k = 1.0f / det;
    float r[12];
    r[0] = (m[5] * m[10] - m[6] * m[9]) * k, r[1] = (m[2] * m[9] - m[1] * m[10]) * k, r[2] = (m[1] * m[6] - m[2] * m[5]) * k;
    r[4] = (m[6] * m[8] - m[4] * m[10]) * k, r[5] = (m[0] * m[10] - m[2] * m[8]) * k, r[6] = (m[2] * m[4] - m[0] * m[6]) * k;
    r[8] = (m[4] * m[9] - m[5] * m[8]) * k, r[9] = (m[1] * m[8] - m[0] * m[9]) * k, r[10] = (m[0] * m[5] - m[1] * m[4]) * k;
    for (int i = 0; i < 3; ++i)
        r[i * 4 + 3] = -(r[i * 4] * m[3] + r[i * 4 + 1] * m[7] + r[i * 4 + 2] * m[11]);
    for (float v : r)
        if (!std::isfinite(v))
            return false;
    std::memcpy(out, r, sizeof(r));
    return true;
}
inline void Transform(const float* m, const float* p, float* out) {
    const float r[3] = {m[0] * p[0] + m[1] * p[1] + m[2] * p[2] + m[3], m[4] * p[0] + m[5] * p[1] + m[6] * p[2] + m[7],
                        m[8] * p[0] + m[9] * p[1] + m[10] * p[2] + m[11]};
    out[0] = r[0], out[1] = r[1], out[2] = r[2];
}
inline bool Finite(const float* m, int n) {
    for (int i = 0; i < n; ++i)
        if (!std::isfinite(m[i]))
            return false;
    return true;
}
// A bone as the game moves a rigid part: each row's length within 5% of 1 and no mirror (the game hides a part by scaling it to 1e-4: such a bone is
// never taken for the knife's frame, so what the game hides stays hidden, drawn as the game draws it).
inline bool IsRigid(const float* m) {
    if (!Finite(m, 12))
        return false;
    for (int i = 0; i < 3; ++i) {
        const float l = std::sqrt(m[i * 4] * m[i * 4] + m[i * 4 + 1] * m[i * 4 + 1] + m[i * 4 + 2] * m[i * 4 + 2]);
        if (!(l > 0.95f && l < 1.05f))
            return false;
    }
    return Det(m) > 0.0f;
}
// The gloves' mirror: S m S with S = diag(-1, 1, 1) (handpose.h's Mirror, the same elements negated: 1, 2, 3, 4 and 8). Also a glove's place mirrored
// across the head's middle (the view's x = 0, M on the left, the gloves' S on the right: the same elements): the right glove's place in the view's space
// gives the left glove's at the mirror image of it, a proper pose of the left's bind space (hands.cpp's stand-in left while the knife is up).
inline void Mirror(const float* in, float* out) {
    float r[12];
    std::memcpy(r, in, sizeof(r));
    r[1] = -r[1], r[2] = -r[2], r[3] = -r[3], r[4] = -r[4], r[8] = -r[8];
    std::memcpy(out, r, sizeof(r));
}

// A bone relative to the hold's anchor of the same frame (the game's right palm, kAnchor): inverse(anchor) * bone. False with the anchor singular or a
// number not finite.
inline bool Rel(const float* anchor, const float* bone, float* rel) {
    float inverse[12];
    if (!Invert(anchor, inverse) || !Finite(bone, 12))
        return false;
    Compose(inverse, bone, rel);
    return Finite(rel, 12);
}
// That bone placed in the knife's hand (side 0 the left, 1 the right): the right, hand * rel; the left, hand * S * rel * Z (the right's hold mirrored
// onto the left glove, the knife's mesh mirrored in its own flat plane: a proper turn, its faces as they were). hand: the glove's own pose there (the
// gloves' bind space into the draw's: the glove's palm drawn at it, its table's palm the identity), as the glove is drawn with the same hand.
inline void Place(int side, const float* hand, const float* rel, float* out) {
    if (side != 0) {
        Compose(hand, rel, out);
        return;
    }
    float m[12];
    std::memcpy(m, rel, sizeof(m));
    // S * rel: rows 0 negated (x out); * Z: column 2 negated (the knife's own z).
    for (int j = 0; j < 4; ++j)
        m[j] = -m[j];
    m[2] = -m[2], m[6] = -m[6], m[10] = -m[10];
    Compose(hand, m, out);
}
// The game's right hand as a table relative to the hold's anchor (each of the gloves' bones 23-44 as inverse(anchor) * bone, [bone - 23]; the anchor's
// own entry the identity), from the anchor and those 22 bones as the gloves' colour draw sent them: what hands.cpp draws the knife's hand with (the
// right's rightFingers; the left's leftFingers through handpose::RightToLeft). False with the anchor singular or a number not finite.
inline bool HandTableOf(const float* anchor, const float (*hand)[12], float table[kBones][12]) {
    float inverse[12];
    if (!Invert(anchor, inverse))
        return false;
    for (int r = 0; r < kBones; ++r) {
        Compose(inverse, hand[r], table[r]);
        if (!Finite(table[r], 12))
            return false;
    }
    return true;
}
// ... from the colour draw's whole palette (the anchor its bone 32, the hand 23-44).
inline bool HandTable(const float* palette, float table[kBones][12]) {
    return HandTableOf(palette + kAnchor * 12, reinterpret_cast<const float(*)[12]>(palette + kFirst * 12), table);
}
// The game's own hand on the knife made firmer (kniferows.h kGrip: the owner's "have the fingers really grip the grip of the knife", 2026-12-02): each
// finger of the hand's table turned at its three joints about the right glove's own joints and axes (handpose::BendRightJoints), from the game's table
// into firm, never into the game's own (hands.cpp makes it afresh each frame from the game's: turned twice it would close twice). The palm (32), the
// wrist (37) and the cuff (44) as they were; every bone stays rigid. The left hand's is this mirrored (handpose::RightToLeft), as the game's is.
// The machete's (machete true) by its own grip, kniferows.h kMacheteGrip, fitted on Dima's hand and its thicker handle.
inline void FirmHand(const float game[kBones][12], float firm[kBones][12], bool machete = false) {
    float palette[handpose::kRightFirst + handpose::kRightBones][12] = {};
    for (int b = 0; b < kBones; ++b)
        std::memcpy(palette[handpose::kRightFirst + b], game[b], sizeof(palette[0]));
    for (int f = 0; f < 5; ++f)
        handpose::BendRightJoints(palette, f, kniferows::GripOf(machete).bend[f]);
    for (int b = 0; b < kBones; ++b)
        std::memcpy(firm[b], palette[handpose::kRightFirst + b], sizeof(palette[0]));
}

// ---- One place a frame (skin.cpp's DrawKnifePart and KnifeGameHand) ----
// The knife's colour draw pairs its frame with the gloves' colour draw of the same frame (Rel on the anchor): the pair, with that frame's anchor and
// right hand. Every draw of the knife in a frame (both views, the depth pass that comes before the colour pass, the tags and their chain) is placed by ONE
// pair: the one standing at the frame's first knife draw, the frame before's, which is also the pair whose hand the glove holding it is drawn with that
// frame (hands.cpp reads it between frames: PairHand). A colour pass by this frame's own pairing beside a depth pass by the last's would disagree wherever
// the hold moves between frames (a black or doubled knife), and differ between the eyes, and lead the fingers by a frame (the review of 2026-12-02).
struct Pair {
    bool have = false;
    uint32_t frame = 0;              // the frame it was taken in
    float rel[12] = {};              // the knife's frame on the game's right palm (the anchor)
    float anchor[12] = {};           // the gloves' bone 32 in that frame
    float hand[kBones][12] = {};     // ... and their 23-44, as sent
};
struct Keep {
    Pair pair;                       // the latest pair
    bool drawSet = false;
    uint32_t drawFrame = 0;          // the frame whose draws' place is latched
    bool drawHave = false;           // ... a pair of the last two frames stood then
    float drawRel[12] = {};          // ... its rel: every draw of that frame's place
};
constexpr uint32_t kPairFrames = 2;  // a pair older than this many frames is none (the knife not drawn lately)
// At each of the knife's draws, before its own pairing: the frame's place latched at its first draw.
inline void BeginDraw(Keep& k, uint32_t frame) {
    if (k.drawSet && k.drawFrame == frame)
        return;
    k.drawSet = true;
    k.drawFrame = frame;
    k.drawHave = k.pair.have && frame - k.pair.frame <= kPairFrames;
    if (k.drawHave)
        std::memcpy(k.drawRel, k.pair.rel, sizeof(k.drawRel));
}
// A pair taken: the knife's colour draw with the gloves' of its frame (only a knife the game shows and its rel rigid: the caller's IsRigid and Rel).
inline void Take(Keep& k, uint32_t frame, const float* rel, const float* anchor, const float (*hand)[12]) {
    k.pair.have = true;
    k.pair.frame = frame;
    std::memcpy(k.pair.rel, rel, sizeof(k.pair.rel));
    std::memcpy(k.pair.anchor, anchor, sizeof(k.pair.anchor));
    std::memcpy(k.pair.hand, hand, sizeof(k.pair.hand));
}
// The place this frame's draws use (BeginDraw's latch): false with none (no pair in the two frames before it).
inline bool DrawRel(const Keep& k, uint32_t frame, float* rel) {
    if (!k.drawSet || k.drawFrame != frame || !k.drawHave)
        return false;
    std::memcpy(rel, k.drawRel, sizeof(k.drawRel));
    return true;
}
// A pair of the last two frames before this one (the knife's draws pairing with the game's hand lately).
inline bool Paired(const Pair& p, uint32_t frame) {
    return p.have && frame - p.frame <= kPairFrames;
}
// The glove's fingers for the next frame (hands.cpp's Update, between frames; frame: the one about to be drawn): the latest pair's own hand on its
// anchor (k.pair), the very pair that frame's knife draws will latch. False with no pair in the last two frames.
inline bool PairHand(const Pair& p, uint32_t frame, float table[kBones][12]) {
    if (!Paired(p, frame))
        return false;
    return HandTableOf(p.anchor, p.hand, table);
}
// The knife shown with no pair standing (skin.cpp's DrawKnifePart, at each of its colour draws whose frame is rigid: a knife the game shows, after its
// own pairing): counted from the first such frame, for Hide's limit on the wait for a first pair (kFirstPairFrames below). A pair standing (taken this
// frame or the two before) ends it; the knife not shown for more than kUnpairedGapFrames frames (about 0.4 s: put away and up again) starts it afresh, a
// shorter stretch (the game hiding it a few frames) doesn't, so a wait given up stays given up. In Uprising every shown frame paired (the second session:
// 2878 of 2878); this is the fallback for a level whose draws never pair (the review of fd7d996: there the knife was hidden for as long as it was up).
constexpr uint32_t kUnpairedGapFrames = 30;
struct Unpaired {
    uint32_t since = 0;  // the first shown frame with no pair standing (0: none)
    uint32_t shown = 0;  // the frame the knife was last shown in
};
inline void NoteShown(Unpaired& u, const Pair& p, uint32_t frame) {
    if (Paired(p, frame))
        u.since = 0;
    else if (!u.since || frame - u.shown > kUnpairedGapFrames)
        u.since = frame ? frame : 1;
    u.shown = frame;
}
// How many frames since the knife was first shown with no pair standing, at frame (hands.cpp's Update, between frames: the one about to be drawn); 0
// with a pair standing, never shown so, or not shown for more than kUnpairedGapFrames.
inline int UnpairedFrames(const Unpaired& u, const Pair& p, uint32_t frame) {
    if (!u.since || Paired(p, frame) || frame - u.shown > kUnpairedGapFrames)
        return 0;
    const uint32_t n = frame - u.since;
    return n > 1000000u ? 1000000 : static_cast<int>(n);
}

// ---- The knife held still in the hand (the owner, 2026-12-02 ~17:35, the knife in his right hand in the headset) ----
// "You need to press the right trigger to do a swing ... I kind of do see like the knife moving out of my hand when that happens. I kind of don't like
// that. I want my knife to be in my hand no matter what." The game's own slash moves its knife in its fingers (kniferows.h kSlashPath: 12-14 cm off the
// palm for a frame or two at the strike and at the recovery, then a 7 cm drift turning 24 degrees for 0.6 s), and the hand followed it frame by frame.
// Now every draw of the knife is put at its rest on the palm (kniferows.h kHold.rel) and the glove holding it drawn with the game's idle hand
// (kniferows.h kHoldHand), made firmer (FirmHand): the knife stays where it rests in the hand, the fingers round it, whatever the game's attack does,
// and the hand itself stays at the controller. The game's own attack is untouched (its Fire, its hit along the aim 0.3 s in, its sound): only what's
// drawn in the hand stays put. weapon.txt "knifehand path" (with 1 or test) brings back the game's own path in the fingers (the 2026-12-02 test's way),
// for a comparison film. The live pairs still say when the knife may be in a hand (the gate, Hide) and what "knifehold" measures.
enum class Hold : uint8_t { kSteady, kPath };
constexpr Hold kHoldDefault = Hold::kSteady;
// The place every draw of the knife is put by this frame (rel, on the palm), from the pair's own (DrawRel's, as the game has it this frame): steady,
// kHold's rest (the machete's draws, machete true: kMacheteHold's); the path, the pair's own.
inline void HeldRel(Hold hold, const float* pairRel, float* rel, bool machete = false) {
    std::memmove(rel, hold == Hold::kSteady ? kniferows::HoldOf(machete).rel : pairRel, 12 * sizeof(float));  // (rel may be pairRel)
}
// The hand the knife's glove is drawn with (before FirmHand): steady, the game's idle hand (kHoldHand; the machete's kMacheteHoldHand); the path, the
// latest pair's own.
inline const float (*HeldHand(Hold hold, const float (*pairHand)[12], bool machete = false))[12] {
    return hold == Hold::kSteady ? kniferows::HandOf(machete) : pairHand;
}
// The glove's hand this frame, made afresh into out: held still (the default), the game's idle hand made firmer (FirmHand: kGrip, fitted on that idle
// hold alone), or with "knifehand loose" that hand as the game has it (the comparison picture, and a way back if a finger looks wrong in the headset);
// "knifehand path" the latest pair's own hand as the game has it, never bent (its slash's frames move the knife 12-14 cm in the fingers: kGrip was never
// measured there).
// The machete in the hand (machete true): its own idle hand and grip.
inline void GloveHand(Hold hold, bool firm, const float (*pairHand)[12], float out[kBones][12], bool machete = false) {
    const float (*hand)[12] = HeldHand(hold, pairHand, machete);
    if (hold == Hold::kSteady && firm)
        FirmHand(hand, out, machete);
    else
        std::memmove(out, hand, sizeof(float) * kBones * 12);
}

// ---- The machete's own switch (weapon.txt "machetehand"; kniferows.h kMacheteApproval) ----
// The word: no line (kMacheteFollow, the default), the one constant decides (MacheteHoldReady: its rows measured and approved); 0, never; 1, in the
// hand for its films whatever the approval (its rows measured, as they are). The knife's own mode ("knifehand") still governs both: "knifehand 0" puts
// neither in the hand.
constexpr int kMacheteFollow = -1;
constexpr bool MacheteOn(int word) {
    return word == 1 ? kniferows::kMacheteHold.measured && kniferows::kMacheteHold.path : word == 0 ? false : kniferows::MacheteHoldReady();
}

// ---- When: weapon.txt "knifehand" and the moment ----
enum class Mode : uint8_t { kOff, kOn, kTest };
// With no "knifehand" line: on (the owner's approval of 2026-12-02 ~17:30: kniferows.h kHold.approval).
constexpr Mode kDefault = Mode::kOn;
enum class Why : uint8_t {
    kNone,
    kOff,          // weapon.txt "knifehand 0" (the old way: the player's own empty hands, the knife not drawn)
    kNotUp,        // the knife (or the machete) isn't the game's weapon
    kMacheteOff,   // Dima's machete is up and its own switch is off (MacheteOn: not approved yet, "machetehand 0"): the game's own ways, as before
    kUnmeasuredDraws,  // its draws aren't measured in play (the machete's)
    kUnmeasured,   // "knifehand 1": the game's hold on it not measured yet (kniferows.h's hold row: its rest and its slash's path)
    kUnapproved,   // "knifehand 1": measured, not approved (kniferows.h's hold row: approved since the owner's look of 2026-12-02)
    kHandsOff,     // the mod's hands off
    kScripted,     // a scripted moment, a cutscene, a fight: the game's own arms
    kFreeHands,    // free hands awake with a gun, or a gun drawn in the last two frames (a switch: the gun's hands for its last moments)
    kBareArms,     // a level of bare arms (no gloves' draw to take the hand from)
    kHandUnseen,   // the knife's hand's controller not seen (nor the stand-in's)
    kNoGameHand,   // the game's own right hand not read lately (the gloves' draw not met with the knife yet)
};
inline const char* WhyWords(Why w) {
    switch (w) {
    case Why::kOff: return "weapon.txt \"knifehand 0\" (the old way: your own empty hands, the knife not drawn)";
    case Why::kNotUp: return "the knife isn't the game's weapon";
    case Why::kMacheteOff: return "the machete in the hand is off (not approved yet: kniferows.h kMacheteApproval; weapon.txt machetehand 1 films it)";
    case Why::kUnmeasuredDraws: return "its draws aren't measured in play yet (a drawscan with it up)";
    case Why::kUnmeasured: return "the game's own hold on it isn't measured yet (kniferows.h's hold row, its rest and its slash's path: weapon.txt knifehold, docs/research/knife.md)";
    case Why::kUnapproved: return "its hold isn't approved (kniferows.h's hold row)";
    case Why::kHandsOff: return "the mod's hands are off";
    case Why::kScripted: return "a scripted moment (the game's own arms)";
    case Why::kFreeHands: return "free hands hold a gun, or a gun is drawn (a switch)";
    case Why::kBareArms: return "a level of bare arms (no gloves)";
    case Why::kHandUnseen: return "the knife's hand's controller isn't seen";
    case Why::kNoGameHand: return "the game's own right hand not read with the knife yet";
    default: return "";
    }
}
struct In {
    Mode mode = Mode::kOff;
    bool forceLeft = false;     // "knifehand test left": the knife in the left hand for the pictures (the stand-in's left)
    bool measured = false;      // kniferows.h's hold row measured (its rest and its slash's path) ...
    bool approved = false;      // ... and approved (the owner's look of 2026-12-02)
    bool knifeUp = false;       // the knife or the machete is the game's weapon (knifehip's read of the game's slot)
    bool drawsMeasured = false; // ... and its draws are measured in play (the knife's; not the machete's yet)
    int hand = -1;              // the knife's hand (knifehip: the hand that drew or took it at the rib cage, else the right)
    bool handsOn = false;
    bool scripted = false;
    bool freeHands = false;
    bool bareArms = false;
    bool seen[2] = {};          // each hand's controller seen (or the stand-in's)
    bool gameHand = false;      // the game's own right hand on the knife read lately (a pair of the last two frames: PairHand)
    int lastHand = -1;          // the hand the knife was drawn in last frame (the gate's), -1 none: kept while the knife goes away (Step)
    bool gloves = false;        // the Marines' gloves' colour draw (13755 from 15051) read in the last two frames: a pair can come (Hide)
    int unpaired = 0;           // frames the knife has been shown with no pair standing (skin::KnifeUnpairedFrames: UnpairedFrames): Hide's limit
    bool machete = false;       // the blade is Dima's machete (up now, or the one going away): its own rows (kniferows::HoldOf) and switch
    bool macheteOn = false;     // ... its switch on (MacheteOn: weapon.txt "machetehand 1", or no line and its rows approved)
};
struct Gate {
    Why why = Why::kOff;
    int hand = -1;  // the knife's hand while on (why kNone)
    bool on() const { return why == Why::kNone; }
};
inline Gate Step(const In& in) {
    Gate g;
    const auto no = [&](Why w) {
        g.why = w;
        g.hand = -1;
        return g;
    };
    if (in.mode == Mode::kOff)
        return no(Why::kOff);
    // The knife going away: the game's weapon another already (a switch's key: B, the hip's put-back, a kit), its put-away still drawing the knife (the
    // game goes on drawing the weapon it lowers after the switch's key: Uprising's probe saw its gun drawn till +0.72 s, the switch at +0.076 s). Kept in
    // the hand it was drawn in last frame while its own draws still pair with the game's hand (gameHand: in the last two frames) and no gun is drawn yet
    // (freeHands, below), so the hands go from the knife in the hand to the gun, never through the game's own put-away at the view (the review of
    // 2026-12-02: the game's current weapon changes at the key).
    const bool going = !in.knifeUp && in.lastHand >= 0 && in.gameHand;
    if (!in.knifeUp && !going)
        return no(Why::kNotUp);
    // Dima's machete: in the hand only with its own switch on; else the game's own ways, as before (going: it was in the hand last frame, kept).
    if (in.machete && !in.macheteOn && !going)
        return no(Why::kMacheteOff);
    if (!in.drawsMeasured && !going)  // (going: it was drawn in the hand last frame, its draws measured; the game's slot is the next weapon's now)
        return no(Why::kUnmeasuredDraws);
    if (in.mode == Mode::kOn && !in.measured)
        return no(Why::kUnmeasured);
    if (in.mode == Mode::kOn && !in.approved)
        return no(Why::kUnapproved);
    if (!in.handsOn)
        return no(Why::kHandsOff);
    if (in.scripted)
        return no(Why::kScripted);
    if (in.freeHands)
        return no(Why::kFreeHands);
    if (in.bareArms)
        return no(Why::kBareArms);
    const int hand = going ? (in.lastHand == 0 ? 0 : 1) : in.mode == Mode::kTest && in.forceLeft ? 0 : in.hand == 0 ? 0 : 1;
    if (!in.seen[hand])
        return no(Why::kHandUnseen);
    if (!in.gameHand)
        return no(Why::kNoGameHand);
    g.why = Why::kNone;
    g.hand = hand;
    return g;
}

// ---- The switches (the second session, 2026-12-02: docs/research/knife.md 4.8) ----
// A gun drawn within this many frames is still the switch's: the gate waits for it (freeHands), the knife's draws are drawn nowhere meanwhile (Hide).
constexpr int kGunFrames = 2;
// Free hands put to sleep for the knife (hands.cpp's FreeHands, as it decides whether they're awake): with the knife in the hand on ("knifehand test",
// or "knifehand 1" with the hold row ready), the knife the game's weapon and its draws measured, the knife's own draws pairing with the game's hand
// lately, no gun drawn in the last kGunFrames frames, the mod's hands on, no scripted moment, gloves (not bare arms). Free hands otherwise stay awake
// kGoneFrames (30, about 0.42 s) after the gun's last draw ("drawn lately"), and the gate refused the knife all that while: the game's own knife at the
// view, beside the free glove (the switch films' "loose knife beside the glove", the 0.6-0.7 s of "as the game draws it" on the way in).
struct TakeIn {
    Mode mode = Mode::kOff;
    bool ready = false;          // "knifehand 1": kniferows.h's hold row ready (HoldReady); not needed by the test
    bool knifeUp = false;
    bool drawsMeasured = false;
    bool paired = false;         // the knife's colour draw paired with the gloves' in the last two frames (Paired)
    int gunAgo = -1;             // frames since a gun was last drawn (skin::GunDrawnFramesAgo), -1 never
    bool handsOn = false;
    bool scripted = false;
    bool bareArms = false;
    bool machete = false;        // the machete is up (its ready: MacheteOn's)
    bool macheteOn = false;      // ... its own switch on (MacheteOn)
};
inline bool TakesHands(const TakeIn& in) {
    if (in.mode == Mode::kOff || (in.mode == Mode::kOn && !in.ready) || (in.machete && !in.macheteOn))
        return false;
    if (!in.knifeUp || !in.drawsMeasured || !in.paired || !in.handsOn || in.scripted || in.bareArms)
        return false;
    return !(in.gunAgo >= 0 && in.gunAgo <= kGunFrames);
}
// The knife's draws drawn nowhere this frame (skin.cpp's DrawKnifePart), never at the view as the game draws them, while the knife in the hand is on and
// the knife is wanted in a hand that can't hold it yet: coming (the knife the game's weapon, its draws measured, refused only because a gun is still
// drawn or free hands still hold one, or because its first pair isn't taken yet) or going (it was in a hand, hadHand, and its own put-away still
// pairs with the game's hand, gameHand, whatever ends the keep: a gun drawn, its hand unseen). Coming, only while the Marines' gloves are read (gloves):
// on a level whose arms are another mesh (Dima's: Comrades, Kaffarov's start) no pair ever comes, and the knife stays the game's, as before; and
// only while the knife hasn't been shown more than kFirstPairFrames frames with no pair (unpaired): its first pair comes in the frame it's first shown
// (Uprising: every shown frame paired), so a knife still without one once it has been shown 11 frames (0.15 s: the first and 10 more) is a level whose
// draws don't pair the way Uprising's do, and from then on it is drawn as the game draws it, as before (the review of fd7d996: hidden for as long as it
// was up, the game's fist empty in front of the eyes).
// Never with "knifehand 0" (the old way), never for "knifehand 1" before its hold row is ready, never with the mod's hands off, in a scripted moment
// (the game's own arms and knife: the stab's scene), or on a level of bare arms; never while the knife is in the hand (the gate on: placed there).
constexpr int kFirstPairFrames = 10;
inline bool HideComing(const In& in, const Gate& g) {
    return in.knifeUp && in.drawsMeasured && in.gloves && (g.why == Why::kFreeHands || g.why == Why::kNoGameHand);
}
inline bool Hide(const In& in, const Gate& g, bool hadHand) {
    if (g.on() || in.mode == Mode::kOff || (in.mode == Mode::kOn && !(in.measured && in.approved)) || (in.machete && !in.macheteOn))
        return false;
    if (!in.handsOn || in.scripted || in.bareArms)
        return false;
    if (in.knifeUp)
        return HideComing(in, g) && in.unpaired <= kFirstPairFrames;
    return hadHand && in.gameHand;
}
// The wait for a first pair given up this frame: Hide would draw the coming knife nowhere but for its limit (said once as it comes: hands.cpp).
inline bool WaitOver(const In& in, const Gate& g, bool hadHand) {
    if (Hide(in, g, hadHand) || g.on() || in.mode == Mode::kOff || (in.mode == Mode::kOn && !(in.measured && in.approved)) || (in.machete && !in.macheteOn))
        return false;
    if (!in.handsOn || in.scripted || in.bareArms)
        return false;
    return HideComing(in, g) && in.unpaired > kFirstPairFrames;
}

// ---- The measurement (weapon.txt "knifehold N": the game's own hold, for kniferows.h's hold row) ----
// Each frame the knife's colour draw meets the gloves' draw of the same frame: its frame relative to the game's palm (Rel on the anchor), and from it
// the palm's middle on the knife and the knife's tip in the hand. At rest: the rel within kRestMm and kRestDeg of where it began for kRestMs (on the
// palm the game's idle holds the knife within 0.07 mm: the rest comes after 1 s). Through a slash the knife moves on the palm as the game animates it
// (kniferows.h kSlashPath: up to 148 mm and 25.5 degrees for a frame or two, a 7 cm drift turning 24 degrees for 0.6 s): measured, the farthest kept,
// never a reason to refuse (the hand follows it frame by frame). Idle: the knife itself still (under 5 mm a frame) for kStillFrames frames in a row
// (the slash's own tail settles slowly: at +1.1-1.3 s the knife moves 1-3 mm a frame while it still turns 2-5 degrees back in the fingers). The rest
// holds at idle when the still knife comes back within kHoldsMm and kHoldsDeg of it.
constexpr float kRestMm = 2.0f, kRestDeg = 1.0f, kHoldsMm = 5.0f, kHoldsDeg = 3.0f;
constexpr uint64_t kRestMs = 1000;
constexpr uint32_t kStillFrames = 30;
// How far apart two 3x4s are: their places (m) and their turns (degrees, the angle of a * inverse(b)'s rotation, taken as rigid).
inline void Apart(const float* a, const float* b, float* metres, float* degrees) {
    const float d[3] = {a[3] - b[3], a[7] - b[7], a[11] - b[11]};
    *metres = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    // trace(Ra * Rb^T) = 1 + 2 cos(angle), the rows normalised (a hidden bone's scale is no turn).
    float ra[9], rb[9];
    for (int i = 0; i < 3; ++i) {
        const float la = std::sqrt(a[i * 4] * a[i * 4] + a[i * 4 + 1] * a[i * 4 + 1] + a[i * 4 + 2] * a[i * 4 + 2]);
        const float lb = std::sqrt(b[i * 4] * b[i * 4] + b[i * 4 + 1] * b[i * 4 + 1] + b[i * 4 + 2] * b[i * 4 + 2]);
        for (int j = 0; j < 3; ++j) {
            ra[i * 3 + j] = la > 0.0f ? a[i * 4 + j] / la : 0.0f;
            rb[i * 3 + j] = lb > 0.0f ? b[i * 4 + j] / lb : 0.0f;
        }
    }
    float trace = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            trace += ra[i * 3 + j] * rb[i * 3 + j];
    const float c = std::fmax(-1.0f, std::fmin(1.0f, (trace - 1.0f) * 0.5f));
    *degrees = std::acos(c) * 57.2957795f;
}
// The knife's grip's middle and its tip moved on the hand between two rels (mm): what kniferows.h's kSlashPath records.
inline void GripTipApart(const float* a, const float* b, float* gripMm, float* tipMm) {
    float ga[3], gb[3], ta[3], tb[3];
    Transform(a, kGripMiddle, ga), Transform(b, kGripMiddle, gb), Transform(a, kTip, ta), Transform(b, kTip, tb);
    *gripMm = std::sqrt((ga[0] - gb[0]) * (ga[0] - gb[0]) + (ga[1] - gb[1]) * (ga[1] - gb[1]) + (ga[2] - gb[2]) * (ga[2] - gb[2])) * 1000.0f;
    *tipMm = std::sqrt((ta[0] - tb[0]) * (ta[0] - tb[0]) + (ta[1] - tb[1]) * (ta[1] - tb[1]) + (ta[2] - tb[2]) * (ta[2] - tb[2])) * 1000.0f;
}
struct Meter {
    bool have = false;
    float rest[12] = {};        // the rest's rel (the hold), once taken
    bool rested = false;
    float trying[12] = {};      // where the rel has stayed since tryingSince
    uint64_t tryingSince = 0;
    float knifeWas[12] = {};    // the knife's own place last frame (the arms' space): a slash moves it
    bool haveKnifeWas = false;
    // Since the rest: the farthest the knife went on the palm while it moved or settled (a slash: its grip's middle, its tip, its turn) and while it was
    // still kStillFrames in a row (idle).
    float moveMm = 0.0f, moveDeg = 0.0f, idleMm = 0.0f, idleDeg = 0.0f;
    float moveGripMm = 0.0f, moveTipMm = 0.0f;
    float knifeTravel = 0.0f;   // m the knife moved in the arms' space since the rest (how much of a slash was seen)
    uint32_t stillFrames = 0;   // frames in a row the knife itself moved under 5 mm
    uint32_t frames = 0;
    uint32_t refused = 0;       // frames left out: the knife (or the palm) not rigid, a part the game hides (Note)
};
struct Sample {
    bool rested = false;        // the rest taken this frame
    float rel[12] = {};         // the knife's frame on the game's palm
    float palmOnKnife[3] = {};  // the right palm's middle on the knife's frame
    float tipInHand[3] = {};    // the knife's tip on the palm's frame (the gloves' bind space)
    float stepMm = 0.0f;        // the knife's own move this frame (m -> mm), in the arms' space
};
// One frame's pair: the game's palm (the gloves' bone 32, the anchor) and the knife's frame (its bone 0), both from the same frame. False: nothing of
// them usable. Only the frames the knife in the hand is drawn by (DrawKnifePart pairs only a rigid knife, its rel rigid): a knife the game hides, its
// frame scaled to 1e-4, is no hold, so such a frame is left out (counted: refused), and the knife's own move starts afresh after it (its jump no slash).
// The review of 2026-12-02: a rest taken over a hidden stretch printed a kHold with rows 1e-4 long, and a hide's jump read as the knife moving on the hand.
inline bool Note(Meter& m, const float* anchor, const float* knife, uint64_t nowMs, Sample& out) {
    out = Sample{};
    if (!IsRigid(anchor) || !IsRigid(knife) || !Rel(anchor, knife, out.rel) || !IsRigid(out.rel)) {
        out = Sample{};
        ++m.refused;
        m.haveKnifeWas = false;
        return false;
    }
    float inverse[12], palm[3];
    Transform(anchor, kRightPalm, palm);
    if (Invert(knife, inverse))
        Transform(inverse, palm, out.palmOnKnife);
    Transform(out.rel, kTip, out.tipInHand);
    if (m.haveKnifeWas) {
        const float d[3] = {knife[3] - m.knifeWas[3], knife[7] - m.knifeWas[7], knife[11] - m.knifeWas[11]};
        out.stepMm = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) * 1000.0f;
    }
    std::memcpy(m.knifeWas, knife, sizeof(m.knifeWas));
    m.haveKnifeWas = true;
    ++m.frames;
    float mm = 0.0f, deg = 0.0f;
    if (!m.have || (Apart(out.rel, m.trying, &mm, &deg), mm * 1000.0f > kRestMm || deg > kRestDeg)) {
        std::memcpy(m.trying, out.rel, sizeof(m.trying));
        m.tryingSince = nowMs;
        m.have = true;
    } else if (!m.rested && nowMs - m.tryingSince >= kRestMs) {
        std::memcpy(m.rest, m.trying, sizeof(m.rest));
        m.rested = true;
        out.rested = true;
        m.moveMm = m.moveDeg = m.idleMm = m.idleDeg = m.moveGripMm = m.moveTipMm = m.knifeTravel = 0.0f;
        m.stillFrames = kStillFrames;  // (still a second already)
    }
    if (m.rested) {
        Apart(out.rel, m.rest, &mm, &deg);
        mm *= 1000.0f;
        // (A frame's move of the knife itself over 5 mm is a slash's (its idle sway is about 5 mm in all, the run's); idle once it stayed under that
        // kStillFrames frames in a row; between the two, the slash settling, its path's still.)
        if (out.stepMm > 5.0f) {
            m.stillFrames = 0;
            m.knifeTravel += out.stepMm / 1000.0f;
        } else if (m.stillFrames < kStillFrames) {
            ++m.stillFrames;
        }
        if (m.stillFrames >= kStillFrames) {
            m.idleMm = std::fmax(m.idleMm, mm), m.idleDeg = std::fmax(m.idleDeg, deg);
        } else {
            float grip = 0.0f, tip = 0.0f;
            GripTipApart(out.rel, m.rest, &grip, &tip);
            m.moveMm = std::fmax(m.moveMm, mm), m.moveDeg = std::fmax(m.moveDeg, deg);
            m.moveGripMm = std::fmax(m.moveGripMm, grip), m.moveTipMm = std::fmax(m.moveTipMm, tip);
        }
    }
    return true;
}
// The rest holds at idle (since it was taken the still knife never further than kHoldsMm and kHoldsDeg from it): false with no rest yet.
inline bool RestHolds(const Meter& m) {
    return m.rested && m.idleMm <= kHoldsMm && m.idleDeg <= kHoldsDeg;
}
// A slash seen since the rest (at least 0.3 m of the knife's own travel): its path on the palm measured (moveGripMm, moveTipMm, moveDeg).
inline bool PathSeen(const Meter& m) {
    return m.rested && m.knifeTravel >= 0.3f;
}

}  // namespace knifehand
