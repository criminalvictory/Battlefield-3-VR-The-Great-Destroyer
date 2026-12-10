#pragma once
// The left glove's fingers, bent joint by joint. Found 2026-10-30 in the gloves' mesh dump: four
// bones a finger (one in the palm, three outwards) and three for the thumb, with their joints where
// the bones' weights blend. tools/handview.cpp draws these poses without the game.

#include <cstddef>
#include <cstdint>

namespace handpose {

constexpr int kBones = 23;  // the left hand's bones in the gloves' draw (0-22)

// How the hand is held, each 0-1.
struct Fingers {
    float curl[4] = {};   // index, middle, ring, little: 0 relaxed (a little bent), 1 rolled into a fist
    float thumb = 0.0f;   // 0 relaxed at the side, 1 folded across the fingers
    float spread = 0.0f;  // 0 side by side, 1 wide apart (less as they curl)
    float apart[4] = {};  // more degrees each turns towards the thumb at its knuckle (the lever's V)
    // The thumb opposed (a magazine held across its thickness: hands.cpp), degrees, 0 unless asked
    // for: thumbOut swings it out in front of the palm at its base, thumbRoll turns it about its own
    // length (positive: its pad towards the fingers), so it reaches round to the far side of what the
    // fingers hold.
    float thumbOut = 0.0f, thumbRoll = 0.0f;
    // How much of their width the fingers keep (1: all). 0, unspecified: all of it, the new hand (Tune's "slim", 1 unless a
    // tool sets it). The owner, 2026-12-09, of the right glove's look (the glove's own width with the fingers whole), which
    // the left took that day with weapon.txt leftlikeright: "Well this new hand has to be the default now". From 2026-10-30
    // (79422a6, "it looked skinny") to then an unspecified slim was 0.88: that old left's fingers are leftlike::kOldSlim,
    // passed by hands.cpp only where "leftlikeright 0" asks for the old left, and by the fitters that remake the tables
    // fitted on that glove. The bare hands of The Great Destroyer keep all of it, as the game draws them.
    float slim = 0.0f;
};

// Each bone's move in the gloves' bind space (3x4, rows: rotation | translation), the palm widened
// by width (1: as the mesh is) with the fingers moved apart on it. The glove is drawn with its
// placement composed with these.
void Pose(const Fingers& fingers, float width, float out[kBones][12]);

// A hand shaped joint by joint round something thick (tools/rocketfit.cpp): degrees towards the palm at each finger's knuckle, middle and last joint (index
// ... little), and its turn towards the thumb at the knuckle. The thumb, at its base: thumbSpread away from the fingers in the palm's plane, thumbOut out
// in front of the palm, thumbRoll about its own length, thumbBase towards the palm; then its knuckle and last joint. Widened and slimmed as Pose does.
struct JointPose {
    float finger[4][3] = {};
    float fingerApart[4] = {};
    float thumbSpread = 0.0f, thumbOut = 0.0f, thumbRoll = 0.0f, thumbBase = 0.0f, thumbKnuckle = 0.0f, thumbLast = 0.0f;
};
// slim: how much of their width the fingers keep, as Fingers::slim (1: all); 0, the default, unspecified: all of it, the new hand (Tune's "slim", 1
// unless a tool sets it; 0.88 before 2026-12-09, leftlike::kOldSlim now, passed only for the old left of weapon.txt "leftlikeright 0"). (hands.cpp's
// RightGlove poses the M67's grip with the right glove's own slim, freehands.txt rightwidth's: at 0.88 the right's fingers thinned as it closed onto
// the grenade, the review of int-1209.)
void PoseJoints(const JointPose& pose, float width, float out[kBones][12], float slim = 0.0f);

// The wrist's cuff (bones 0, 4 and 5) widened as Pose widens it for a palm width wide: half as much,
// across the hand about its middle (3x4, rows: rotation | translation, in the bind space). hands.cpp
// draws the solved forearm's frames composed with it (armik.h), so the cuff on the forearm is as wide
// as on the hand.
void CuffWiden(float width, float out[12]);

// A hand's table made for the glove (Pose's or PoseJoints' at a palm width, the fingers slimmed, bent on by BendFurther and the like, as a whole anywhere) as
// the same hand on bare skin: the palm and cuff their own width, each finger back on its own knuckle with all of its width, every joint bent as it was. Every bone
// of the result is rigid. The width is read off the table's palm (bone 1), each finger's slimming off its own bones; a table already rigid (the game's own hand
// recorded, a fit made at width 1) comes back as it is, bit for bit. in may be out. (hands.cpp: the bare hands of Semper Fidelis and The Great Destroyer drawn by the
// gloves' fitted hands; blended whole onto skin the palm jumped 15% wider, the review 2026-11-18.)
void SkinTable(const float in[kBones][12], float out[kBones][12]);
// How far a bone's move is from rigid: its determinant's distance from 1 (a widened palm 0.15, a slimmed finger 0.12).
float OffRigid(const float bone[12]);
// One bone's move of a posed hand (Pose's or PoseJoints' at a palm width, the fingers slimmed, bent on and blended as a whole anywhere) without the glove's
// widening and slimming, for what's held on it (the M67 on the palm, its ring on the index: grenadedraw.h HandBone): a palm or cuff bone narrowed back
// about the hand's middle along the hand's across axis, its width read off its own determinant as SkinTable reads the palm's; a finger's unslimmed about
// its own knuckle along the axis it bends about (1 / its determinant), where the widened palm put it (SkinTable moves it back onto its own knuckle too:
// the hand on skin; here the finger stays where it's drawn, its middle line exactly). Taking the columns' scale off alone (Gram-Schmidt) keeps a turn and
// a place that only fit with the scale: for the old left's 1.15 palm, widened about a point 1.24 m from the bind space's origin, the hand's middle 83 mm
// off; for its index slimmed to 0.88, the tip 67 mm off (the review of int-1209, 2026-12-09). Rigid within float error; a bone already rigid (within
// SkinTable's 0.001) comes back bit for bit. bone: the left glove's (0-22), or the right's (23-44) by its twin, its move mirrored there and back
// (Mirror). in may be out.
void RigidBone(int bone, const float in[12], float out[12]);

// Bends each finger of an already posed hand further (degrees; negative opens it): bend[0] the
// thumb ... bend[4] the little finger, spread over its three joints (the middle one most), about
// where those joints are in that pose. bones: from the gloves' bind space into anything, as the
// glove is drawn with them; changed in place. (The game's own grip on the gun, its fingers moved a
// little with the controller's: hands.cpp.)
void BendFurther(float bones[kBones][12], const float bend[5]);
// One finger (0 the thumb ... 4 the little finger) of a posed hand bent by its own amount at each of its three joints, from the palm out (tools/magfit.cpp).
void BendFingerJoints(float bones[kBones][12], int finger, const float degrees[3]);
// One finger of a posed hand swung sideways at its knuckle (degrees, about the palm's normal): the left index onto the grenade launcher's trigger (hands.cpp).
void SwingFinger(float bones[kBones][12], int finger, float degrees);

// For tools/handview.cpp's checks: each finger's joints in the bind space, from the palm out (the
// thumb's base, knuckle and last joint; the others' knuckle, middle and last joint), then its tip.
void Joints(float out[5][4][3]);
// The point a left glove bone turns about, in the bind space: its finger's joint nearer the palm, or
// the hand's middle for the palm and the wrist (hands.cpp blends a bone's moves about it).
void Pivot(int bone, float out[3]);
// For tools/handview.cpp's tuning, in degrees: "thumb" the folded thumb (across in front of the
// palm, then bent at its base, knuckle and last joint), "fist1".."fist4" a curled finger (index ...
// little: at its knuckle, middle and last joint), "curlspread" the curled fingers' turn towards the
// thumb (index ... little); "slim" how much of their width the fingers keep (1: all) wherever a slim is left
// unspecified (0): 1 unless set (a fitter remaking a table fitted on the old left sets leftlike::kOldSlim).
void Tune(const char* name, const float* values, int count);

// For the tests' hand checks (tools/handednesstest.cpp), read only: the palm's normal in the gloves' bind space (out of
// the palm, the left glove's), and each left bone's finger (0 the thumb ... 4 the little finger; -1 the wrist and palm)
// and how many of its joints lie between it and the palm (0: a bone of the palm itself), -1 and 0 for a bone not 0-22.
void PalmNormal(float out[3]);
int FingerOf(int bone);
int DepthOf(int bone);

// The right glove: bones 23-44 of the gloves' draw (its root 37), the left's mirror image in x to
// within 3 mm but numbered apart. Found 2026-10-31 in the same mesh dump, each bone by its vertices'
// centre against the left's mirrored; its joints and the axes its fingers bend about, from the
// game's own grip on the gun (handpose.cpp).
constexpr int kRightFirst = 23, kRightBones = 22;
// Each of its bones' finger (0 the thumb ... 4 the little finger; -1 the wrist and palm) and how
// many joints lie between it and the palm (0: a bone of the palm), from bone 23 on. The index
// finger (the trigger finger): 24 in the palm, then 26, 38 and 31 out to the tip.
inline constexpr int8_t kRightFinger[kRightBones] = {2, 1, 2, 1, 3, 3, 4, 4, 1, -1, 4,
                                                     4, 0, 0, -1, 1, 0, 3, 3, 2, 2, -1};
inline constexpr int8_t kRightDepth[kRightBones] = {0, 0, 1, 1, 1, 0, 1, 0, 3, 0, 3, 2, 1, 2, 0, 2, 3, 3, 2, 2, 3, 0};
// Each left bone's twin on the right glove, and back ([bone - kRightFirst]): the bone of the same
// finger with as many joints between it and the palm (the left's in handpose.cpp against the two
// tables above, all nineteen one to one), the palm's 1 on 32, the wrist's 0 on 37 and the cuff's 4
// on 44 (each pair on the same twist bone of its forearm: skin.cpp's kGlovesForearm). The left's 5,
// the forearm's own bone, has no twin of its own: 44, as tools/rocketgrip.cpp takes it.
inline constexpr int8_t kRightOfLeft[kBones] = {37, 32, 39, 33, 44, 44, 23, 25, 24, 26, 40, 27, 28, 29, 30, 31, 34, 36, 35, 38, 41, 42, 43};
inline constexpr int8_t kLeftOfRight[kRightBones] = {6, 8, 7, 9, 11, 12, 13, 14, 15, 1, 3, 16, 18, 17, 0, 19, 2, 10, 20, 21, 22, 4};  // [bone - kRightFirst]

// Bends the right glove's fingers further, as BendFurther the left's: bend[0] the thumb ... bend[4]
// the little finger, degrees towards the palm (negative opens it), spread over its three joints
// about where they are in its pose. palette: the gloves' draw's bones by their numbers there
// (0-59), each from the bind space to wherever the glove is drawn (3x4, rows: rotation |
// translation); changed in place, only the bent fingers' bones. A draw whose palette is numbered
// its own way (a depth pass) gives map: for each of its entries, the gloves' bone it is (-1 none),
// as kGloveDepthRight and kBodyDepthRight below; bones it hasn't are left out (and a finger without
// its first bone isn't bent).
void BendRight(float palette[][12], const float bend[5], const int8_t* map = nullptr, size_t count = 0);
// Its index finger alone: the trigger pulled (degrees towards the palm, from the game's grip).
void BendRightIndex(float palette[][12], float degrees, const int8_t* map = nullptr, size_t count = 0);
// One finger of the right glove (0 the thumb ... 4 the little finger) bent by its own amount at each of its three joints, from the palm out (degrees
// towards the palm about the finger's own axis, negative opens it), as BendFingerJoints bends the left's: about where those joints are in the pose the
// palette has (the knife's grip made firmer: kniferows.h kGrip, tools/knifegrip.cpp). palette and map as BendRight's.
void BendRightJoints(float palette[][12], int finger, const float degrees[3], const int8_t* map = nullptr, size_t count = 0);

// The mirror between the two gloves. Their bind spaces are each other's mirror image across x = 0,
// as the gun's model is about its middle plane, so a move of one glove's bone is its twin's
// mirrored: S m S with S = diag(-1, 1, 1), which negates elements 1, 2, 3, 4 and 8 of a 3x4 (rows:
// rotation | translation). The turn stays a turn (its determinant is kept), so no face is turned
// inside out. in may be out. A turn's axis comes through mirrored as a pseudo-vector, so a table
// mirrored from the left's is bent in the left's layout with the left's functions and then
// mirrored; bent about the right's own axes (BendRight's, 10 degrees off the left's mirrored) it
// would no longer be the left's mirror image. (The game's own right grip is bent about those, as
// before.)
void Mirror(const float in[12], float out[12]);
// A whole hand's table onto the other glove, filled in place: right[r] = Mirror(left[kLeftOfRight[r]])
// ([bone - kRightFirst]) and left[b] = Mirror(right[kRightOfLeft[b] - kRightFirst]).
void LeftToRight(const float left[kBones][12], float right[kRightBones][12]);
void RightToLeft(const float right[kRightBones][12], float left[kBones][12]);
// The right glove posed as Pose poses the left, then flipped: every right pose is the left's own,
// mirrored, never fitted again ([bone - kRightFirst]).
void PoseRight(const Fingers& fingers, float width, float out[kRightBones][12]);
// Pose with PoseRight's guard: every Fingers number not finite taken as relaxed (0), a width not finite or not above 0 as 1 (the right glove in the left's layout).
void PoseSafe(const Fingers& fingers, float width, float out[kBones][12]);
// The point a right glove bone (23-44) turns about: Pivot of its twin, x negated (another bone: the
// right hand's middle).
void PivotRight(int bone, float out[3]);

// For tools/handview.cpp's checks: the right glove's joints, as Joints the left's, and the axis
// each finger bends about (in the bind space; positive turns curl it towards the palm).
void RightJoints(float out[5][4][3]);
void RightAxes(float out[5][3]);

// The right hand in the two depth passes that draw it with palettes of their own, so a bent finger
// bends there too (or the depth pass shows it unbent): for each of their palette entries (as many as
// their roles in skin.cpp's kArmDraws), the gloves' bone it is (-1: none, or not the right hand's),
// matched by vertices at the same place in the mesh dumps (the matching that gives kGloveDepthLeft
// and kBodyDepthLeft again). The gloves' depth pass (7617 indices from 49995) has every bone of the
// right hand; the body's (21189 from 28806) only some of the middle and ring fingers (and a vertex
// a little on the little finger's), four of its vertices weighted a little to the index finger's
// first bone (26).
inline constexpr int8_t kGloveDepthRight[] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                              -1, -1, -1, 44, 37, 32, 23, 25, 42, 43, 28, 27, 41,
                                              40, 30, 29, 34, 33, 24, 26, 38, 31, 35, 36, 39, -1};
inline constexpr int8_t kBodyDepthRight[] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                             -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                             -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                             -1, -1, -1, -1, -1, 23, 25, 42, 28, 27, 29, 26, -1};

}
