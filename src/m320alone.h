#pragma once
// The standalone M320 (Operation Guillotine's pickup past the first wall, Weapons/Gadgets/M320/M320 with its HE unlock, 8 rounds: slot 0, else 1; the
// mod's M320 under the M416 is another mesh on another rifle's slot 2) held in the hands, from the game's own files: its mesh (gamesounds --mesh
// weapons/gadgets/m320/m320_1p_mesh), its MeshSet's section bone lists, and its blueprint's skeleton at rest (Venice-EBX's Mesh3pTransforms, which
// for the M1014 matched its palette in play to 0.1 mm). Nothing here was measured in play: docs/research/javelin.md's M320 section says what the
// Guillotine run measures first. Pure, header only: skin.cpp's row, tools/m320alonetest.cpp (and its --rest, which writes the dumps' palettes at rest
// for gunbodyfit and bodytest, as pumptest --rest does the 870's).
//
// Its mesh (first LOD): the body 12450/0 on four skeleton bones {1, 4, 7, 9}, the round 1440/12450 on {8} (the very mesh of the underbarrel's round,
// 1440/7848: 441 vertices each), the depth pass 13890/13890 on {1, 4, 7, 9, 8}. Each bone's vertices are in its own space: drawn at rest, each goes
// where its skeleton bone's rest puts it (kRest). Posed so, on the frame (palette 0, skeleton 1, the identity at rest: x to its left, y up, z forward):
//   - palette 0, the frame: the receiver, the pistol grip, the trigger guard, the folding stock's rod and butt (back to z -0.014), the sight's bracket
//     on the receiver's LEFT (up to y 0.168);
//   - palette 1 (skeleton 4): the piece under the barrel's front half (z 0.369 to 0.487, y -0.031 to 0.003), where a support hand holds it;
//   - palette 2 (skeleton 7): the barrel, 6.6 cm across, from z 0.257 (its breech) to 0.537 (its muzzle); its bore's line at x 0.0153, y 0.0389 along
//     z (least-squares rings at z 0.26, 0.30 and the muzzle's within 0.1 mm of it), 4 cm across: it lies 1.5 cm LEFT of the grip's middle (x 0);
//   - palette 3 (skeleton 9): the leaf sight, folded flat on the left (x 0.028 to 0.051, y 0.131 to 0.143, z 0.322 to 0.447): the game raises it
//     only zoomed (its ZoomRenderFov 35);
//   - the round (skeleton 8): in the chamber on the bore's line, its base at z 0.273, its nose at 0.392.
// Its data (Venice-EBX, M320 and 40mm_HE_Firing): one round, ReloadTime 2.9 s, AlwaysAutoReload (the game reloads it by itself after each round),
// RateOfFire 250; its shot from the game's eye (-0.1 -0.3 0.86) at (0 1.5 45) m/s (ForceSpawnToCamera, not rewritten: as the underbarrel's, the
// grenade starts there along the aim the held gun's line gives); its sway 40mm_GunSway (the launchers' one entry, ClearLauncherSpread's).
// UNMEASURED (only the game in play gives them; refused, never guessed):
//   - the palms at rest: learned in play (HeldKind::palmsLearned); the row's are a stand-in from the mesh (the pistol grip's middle, the piece under
//     the barrel), where it's drawn in the right hand until then, the game's own arms on it;
//   - its zoomed eye and the leaf sight's raise: no kHeldEyes row, the sights' line the bore's (eyeUnmeasured);
//   - its own reload's way (the barrel's hinge, its angle, the round's path: its 3.17 s clip, never recorded): so no break-open by hand yet, the
//     reload the game's own (by itself after each round, and X held); docs/research/javelin.md says what to record and how the underbarrel's module
//     (m320.h) takes it then;
//   - its kick in the hands: its own recoil row's (kick.tsv's "M320", by its body and shape), a placeholder: design 6's own for it, 4 cm and 6
//     degrees, till its fire clip is recorded; the M320 under the M416 has its own row by name ("M320 (under the M416)", its recording, as before),
//     so the standalone's measured kick never changes Rock and a Hard Place's.
#include <cstdint>

namespace m320alone {

constexpr uint32_t kBody = 12450, kBodyStart = 0;    // the colour pass
constexpr uint32_t kRoundCount = 1440, kRoundStart = 12450;  // the round (on its own palette)
constexpr uint32_t kDepth = 13890;                   // the depth pass (from 13890)
constexpr int kFrameBone = 0;                        // palette 0: skeleton bone 1, the frame
constexpr int kLatchBone = 1, kBarrelBone = 2, kSightBone = 3;  // palettes 1-3 of the colour pass (skeleton 4, 7, 9)
constexpr int kDepthRoundBone = 4;                   // the round in the depth pass (skeleton 8)
constexpr const char* kShape = "m320alone";
constexpr const char* kBlueprint = "Weapons/Gadgets/M320/M320";
constexpr const char* kMesh = "weapons/gadgets/m320/m320_1p_mesh";

// The sections' skeleton bones (the MeshSet's bone lists), and each skeleton bone's place at rest on the frame (Mesh3pTransforms: all unturned).
constexpr int kBodyBones[4] = {1, 4, 7, 9};
constexpr int kRoundBones[1] = {8};
constexpr int kDepthBones[5] = {1, 4, 7, 9, 8};
struct Rest {
    int skeleton;
    float at[3];
};
constexpr Rest kRest[] = {
    {1, {0.0f, 0.0f, 0.0f}},                                     // the frame
    {4, {-0.009287253022193909f, -0.08481103926897049f, 0.07473340630531311f}},  // the piece under the barrel
    {7, {-0.019366221502423286f, 0.13173384964466095f, 0.4062463939189911f}},    // the barrel
    {9, {0.04252536594867706f, 0.023526199162006378f, 0.31021440029144287f}},    // the leaf sight
    {8, {0.015293652191758156f, 0.17595672607421875f, 0.3658575117588043f}},     // the round
};
inline const float* RestOf(int skeleton) {
    for (const Rest& r : kRest)
        if (r.skeleton == skeleton)
            return r.at;
    return nullptr;
}

// Posed at rest on the frame (from the mesh: m320alonetest a2 holds them to the dump).
constexpr float kBore[2] = {0.0153f, 0.0389f};     // x, y of the bore's line, along z
constexpr float kBoreRadius = 0.020f;
constexpr float kBreechZ = 0.257f, kMuzzleZ = 0.537f;
constexpr float kMuzzle[3] = {0.0153f, 0.0389f, 0.537f};
constexpr float kRoundBase = 0.273f, kRoundNose = 0.392f;  // z, on the bore's line
constexpr float kSights[3] = {0.0153f, 0.0389f, 0.537f};   // the bore's line at its muzzle: the sights' line (the leaf's unmeasured)
constexpr float kUp = 0.0f;
constexpr float kPort[3] = {0.0153f, 0.0389f, 0.257f};     // nothing ejects: its breech's middle
// The stand-in palms (never the hold): the pistol grip's middle, and under the piece below the barrel.
constexpr float kStandInRightPalm[3] = {0.0f, -0.070f, 0.268f};  // the slanted grip's middle (its foot at z 0.26, y -0.10; its top 0.31, -0.045), 1.5 cm behind
constexpr float kStandInLeftPalm[3] = {0.0f, -0.040f, 0.412f};   // 1 cm under the piece below the barrel (its underside's middle (0.0002 -0.0295 0.4124))
constexpr bool kPalmsMeasured = false;
constexpr bool kEyeMeasured = false;
constexpr bool kReloadMeasured = false;  // its own reload's way: never recorded (no break-open by hand till it is)

// A palette at rest for a section (bones: its skeleton bone list), into 12-float rows (rotation | translation), row-major, each the identity turn at
// its rest place: what tools/m320alonetest --rest writes into the mesh dumps' _bones.bin (gamesounds --mesh writes every bone the identity). False when
// a bone has no rest.
inline bool PaletteAtRest(const int* bones, int count, float* out) {
    for (int i = 0; i < count; ++i) {
        const float* at = RestOf(bones[i]);
        if (!at)
            return false;
        float* m = out + i * 12;
        for (int k = 0; k < 12; ++k)
            m[k] = 0.0f;
        m[0] = m[5] = m[10] = 1.0f;
        m[3] = at[0], m[7] = at[1], m[11] = at[2];
    }
    return true;
}

}  // namespace m320alone
