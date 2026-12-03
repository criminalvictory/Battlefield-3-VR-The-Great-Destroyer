// The M98B's rows (Weapons/Model98B/Model_98B: Operation Guillotine's bank, a pickup in the atrium, U_M98B with its ballistic scope, flash suppressor and
// bipod; docs/research/m98b.md), in one place: skin.cpp draws the gun by them (its kHeldKinds and kHeldSights rows), the bolt by hand would work it by
// them (turnbolt.h: not wired into play yet), and tools/m98btest.cpp holds these very rows to the gun's own mesh and data as the game's files have them,
// so an edit here is an edit the test sees.
//
// NOT MEASURED IN THE GAME: the M98B was never in the hands with the mod running. Everything below was read from the game's own files, offline,
// 2026-12-02: its first-person mesh (weapons/model98b/model_98b_1p_mesh, its first LOD as the mod's dumps: tools\gamesounds.cpp --mesh), its MeshSet's
// sections (each its index count, start and bone list, the palette's order of the weapon skeleton's bones, Animations/Skeletons/Weapon/WeaponSke01:
// 1 Wep_Root, 3 Wep_Trigger, 4 Wep_Slide, 7 Wep_Mag, 8 Wep_Mag_Ammo, 9 Wep_Physic1, 17 to 19 Wep_Bipod1 to 3), its attachments' meshes (the ballistic
// scope's, the flash suppressor's, the bipod's, the general sights'), its blueprint (gamesounds --dump weapons/model98b/: its firing data, its
// sockets, its gun sway, its WeaponStateData's Mesh3pTransforms, the skeleton's bones at rest on the frame), its zoom level (12_0xZoom), its
// animation package (Animations/AntAnimations/model98b: its clips' names; their curves are compressed, DctAnimationAsset, not decoded) and its reload
// waves (gamesounds --wav m98b_reload). What only the game in play gives is marked UNMEASURED with what will measure it. None of it is a player's:
// every row here is the mod's only with weapon.txt "m98b 1" (skin.cpp's KindOn; off without the line, the M98B then the game's own, as before this
// work). With it: the palms are learned in play (the M4A1's measured rest a stand-in till then), the zoomed eye is refused (no eye to recoil, and the
// ballistic scope's lens refused: its marks need it), the kick is design 6's physics placeholder (kick.tsv), and its bolt and its reload are the game's
// own: the bolt by hand (turnbolt.h) is built and tested offline but not wired into play, its lift and travel DERIVED from the mesh till a recording
// of the game's own bolt cycle measures them (kBoltMeasured), and its magazine by hand is not built (it goes in with the bolt: the bolt is what
// chambers a round after a magazine).
//
// Places are on the gun's frame bone (3): x to its left, y up, z to the muzzle, metres. The skeleton's bones in its palettes (colour 17274/0 and depth
// 17826/17826, the first four in the same order): 0 the magazine (Wep_Mag), 1 the trigger (Wep_Trigger), 2 the bolt (Wep_Slide: the bolt's top seen
// in the port, its rear and its handle out of the receiver's right, one bone, as the real handle turns and travels with the bolt), 3 the frame
// (Wep_Root: receiver, barrel with its muzzle brake, stock, grip); the depth pass's 4 the rounds (Wep_Mag_Ammo), 5 Wep_Physic1. The rounds are a draw
// of their own, 552/17274: its bone 0 the magazine's top round (Wep_Mag_Ammo), its bone 1 a round on Wep_Physic1 (the round the game's animation feeds
// and throws: the M40A5's and the SV-98's rounds' draws are the same two bones, turnbolts.h).

#pragma once

#include <cstddef>

#include "turnbolt.h"
#include "turnbolts.h"

namespace m98brows {

// Its draws (index count, start) and their bones (the MeshSet's first LOD; vertices 48 bytes, the depth pass's 16). Its buffers: 71304 index bytes,
// 354016 vertex bytes (shaperecipes.h's row).
inline constexpr unsigned kBody = 17274, kBodyStart = 0, kDepth = 17826;
inline constexpr unsigned kRoundsCount = 552, kRoundsStart = 17274;
inline constexpr unsigned kIndexBytes = 71304, kVertexBytes = 354016;
inline constexpr int kMagBone = 0, kTriggerBone = 1, kBoltBone = 2, kFrameBone = 3, kDepthRounds = 4, kDepthPhysic = 5;
// The skeleton's bones at rest on the frame (the blueprint's Mesh3pTransforms, all unturned; a vertex of a bone is its own bone's place plus these).
inline constexpr float kMagRest[3] = {0.0f, 0.142233f, 0.478877f};
inline constexpr float kTriggerRest[3] = {0.0f, 0.0715573f, 0.238062f};
inline constexpr float kBoltRest[3] = {0.000940968f, -0.00386873f, 0.0314523f};
inline constexpr float kRoundsRest[3] = {0.0f, 0.17797f, 0.423608f};
inline constexpr float kPhysicRest[3] = {0.000284742f, -0.0320686f, 0.502489f};
// Its row in ClearRifleSpread's table (its own GunSwayData, the blueprint's #3: standing 5 to 7 degrees, 1.2 a shot, 15 a second; moving 6, jumping 7,
// sprinting 7, both vaults 5; its recoil 10, 2 a shot, none sideways, 10, 15; zoomed 0 to 2, none a shot, moving 1.5 to 7; crouched 4 and 5 to 7;
// prone 3 and 4 to 7; tools/recoil/stances.tsv, no other gun's: its zoomed rows are the SV-98's, its unzoomed its own), and its collision shape.
inline constexpr size_t kSpreadRow = 19;  // after the SCAR-H's (18)
inline constexpr const char* kShape = "m98b";
inline constexpr float kSpeed = 650.0f;   // its ShotConfigData's InitialSpeed (338Magnum); 6 rounds as the game counts them (5 and one), 7 magazines

// Its sights: the campaign's only M98B carries the ballistic scope (Guillotine's U_M98B with U_M98B_Ballistic_Scope), mounted on Wep_Root at (0 0.105045
// 0.4768) unturned: its line along the gun's z at y 0.1398 (the eyepiece's middle, 0.0348 up in the scope's bone), so the bullets start on it there and
// fly along z (aimrules::HeldShotLine through its glass). Up 0: the scope is the gun's sights. (Its bare irons, the general sights the game draws only
// with no optic, Weapons/Common/NoOptics, never in the campaign: the rear's two dots (+-0.0034 0.1302 0.3385), the front's dot (0 0.1284 0.8575), a
// line 0.19 degrees below z.)
inline constexpr float kUp = 0.0f;
inline constexpr float kScopeSocket[3] = {0.0f, 0.105045f, 0.4768f};
// Its muzzle: the flash suppressor's front (its socket on Wep_Root at (0 0.0722414 1.44632), unturned; its mesh, weapons/accessories/flashsuppressor/
// flashsuppressor_1p_mesh 2304/0 rigid, depth 2304/2304, from z -0.0043 to 0.0758 round y 0.00045 in its bone), 7.6 cm past the muzzle brake's
// front (the body's, z 1.4453, round y 0.0731). The game's own flash: its data's 1p effect at (0 0.0728403 1.37515), with the flash suppressor the
// silencer's single shot (its FiringEffects modifier, the same place).
inline constexpr float kFlashSocket[3] = {0.0f, 0.0722414f, 1.44632f};
inline constexpr float kFlashLength = 0.0758f;
inline constexpr unsigned kFlashDraw[2] = {2304, 0}, kFlashDepth[2] = {2304, 2304};
inline constexpr float kMuzzle[3] = {0.0f, 0.0727f, 1.5221f};
inline constexpr float kBareMuzzle[3] = {0.0f, 0.0731f, 1.4453f};
inline constexpr float kSights[3] = {0.0f, 0.1398f, kMuzzle[2]};
// Its ejection port: the opening in the receiver's right wall (x -0.0218) from z 0.4800 to 0.5825, y 0.0739 to 0.0921, where the bolt's top shows: its
// middle. (Its firing data has no shell effect: the case is the bolt's, thrown as it comes back, not at the shot. So no casings.cpp row.)
inline constexpr float kPort[3] = {-0.0218f, 0.0830f, 0.5313f};
inline constexpr float kPortRear = 0.4800f, kPortFront = 0.5825f;

// UNMEASURED: where the game's palms rest on it (a recording at rest: allrec, or the free hands' rest learned in play). skin.cpp takes the game's own
// rest as heldpalms.h learns it from the gloves' draws at the start of each hold (a second at rest), and the hands take the gun only then.
inline constexpr bool kPalmsMeasured = false;
// Till then (the first second of its first draw in a launch: the learned rest is kept through switches) it is drawn in the right hand on a stand-in
// grip, the game's own hands on it: the M4A1's measured rest (skin.cpp's kHeldKinds row, Operation Swordbreaker 2026-11-13, held equal to these).
// The M98B's pistol grip's back lies where the M4A1's does to a centimetre (its sections: y -0.06, z 0.2988 to 0.3684 on the M98B, 0.2910 to 0.3723 on
// the M4A1; y -0.08, 0.2935 to 0.3542 and 0.2839 to 0.3306, the M4A1's front there 4 vertices: m98btest M3). Its fore-end is short (from the magazine's front, z 0.594, to 0.65, then the
// bare barrel) and higher than the M4A1's handguard: its bottom y 0.0191 at z 0.59 to 0.61 against the M4A1's -0.0063 (its handguard's bottom from z 0.49
// to 0.73 in its in-game dump, as scarhtest M3 reads it), so the stand-in left palm is the M4A1's raised by the difference (2.54 cm), 3.47 cm under
// that bottom as the M4A1's is under its own. Never its rest: no hand takes the gun by it.
inline constexpr float kM4a1RightPalm[3] = {-0.054f, -0.114f, 0.255f}, kM4a1LeftPalm[3] = {0.012f, -0.041f, 0.612f};
inline constexpr float kForeEndBottom = 0.0191f, kM4a1HandguardBottom = -0.0063f;
inline constexpr float kStandInRightPalm[3] = {kM4a1RightPalm[0], kM4a1RightPalm[1], kM4a1RightPalm[2]};
inline constexpr float kStandInLeftPalm[3] = {kM4a1LeftPalm[0], kM4a1LeftPalm[1] + (kForeEndBottom - kM4a1HandguardBottom), kM4a1LeftPalm[2]};
// UNMEASURED: the game's zoomed eye on its frame through the ballistic scope (a draw scan held zoomed: weapon.txt drawscan with zoom 1, and glassdump).
// No kHeldEyes row: skin::Sight gives recoil no eye for it (HeldKind::eyeUnmeasured), and the ballistic scope's marks, baked from the zoomed model as
// seen from that eye, are refused (kHeldSights' row: its lens drawn as the game draws it till then). (Its data's zoomed weapon offsets are no eye.)
inline constexpr bool kEyeMeasured = false;
// UNMEASURED: its kick in the hands (a recording of its fire clip: allrec while firing, build\survey\M98B_dry.bin). Till then tools/recoil/kick.tsv's
// row is design 6's physics placeholder (2.0 cm and 2.5 degrees: 2.1 cm back and 2.6 degrees up a shot in the hands), its climb, sideways and spring
// the camera's from its data (its GunSwayData: 2 a shot unzoomed, 0.5 zoomed, none sideways; spring 250, 0.35), its buzz its data's (Rumble 1, 1, 0.25).
inline constexpr bool kKickMeasured = false;

// Its magazine (the body's bone 0, Wep_Mag; five rounds of .338 Lapua Magnum), seated, on the frame: a straight box 11.6 cm tall from y 0.0496 (inside
// the receiver) to -0.0665, 4.0 cm across (x -0.0200 to 0.0202), z 0.4757 to 0.5941, ahead of the trigger (z 0.3999 to 0.4116); its top round (the
// rounds' bone 0) y 0.0382 to 0.0540, z 0.4821 (its base) to 0.5816. In its own vertices' space (the bone's place not added), as HeldMagBones keeps a
// box. NOT BUILT by hand: the magazine by hand goes in with the bolt by hand (docs/research/m98b.md section 2); till then its reload is the game's.
inline constexpr float kBoxMin[3] = {-0.0200f, -0.2087f, -0.0032f}, kBoxMax[3] = {0.0202f, -0.0927f, 0.1152f};
inline constexpr bool kMagByHand = false;

// Its bolt (turnbolts.h's M98B row; turnbolt.h works it): the bore's line (x 0, y 0.0730: its barrel's middle at z 0.66, 0.85 and 1.38, and its
// firing data's muzzle effect at 0.0728); the handle out of the receiver's right, its knob a ball 2.1 cm across, the hand's fist closes on its middle
// (-0.0620 0.0482 0.4362), 6.6 cm from the bore and 22 degrees below its level; the bolt's front (its face) home at z 0.5891; the magazine's top round's
// base at 0.4821; the round on Wep_Physic1 0.1017 long, the top round 0.0995.
inline constexpr float kBore[2] = {0.0f, 0.0730f};
inline constexpr float kKnob[3] = {-0.0620f, 0.0482f, 0.4362f};
inline constexpr float kBoltFront = 0.5891f, kTopRoundBase = 0.4821f, kRoundLength = 0.0995f;
// DERIVED, refused in play (kBoltMeasured): how far the handle turns up (60 degrees: the real Barrett 98B's three rows of lugs; the game's own turn is in
// its BoltAction clip, not decoded), how far the bolt comes back (its face behind the top round's base, 10.7 cm, and 5 mm on to its stop: 11.2 cm),
// where a fired case is out of the chamber (the real .338 Lapua Magnum's case is 0.740 of its round: 7.36 cm of the mesh's round) and a live round
// (the whole round, 9.95 cm), and where the next round rises (the face behind its base: 10.7 cm). A recording of the game's own bolt cycle (allrec of a
// shot and its bolt: bone 2's turn and z against the frame) measures them: docs/research/m98b.md, the runbook's step 4.
inline constexpr float kLiftDegrees = 60.0f;
inline constexpr float kFeedFrom = kBoltFront - kTopRoundBase;   // 0.1070
inline constexpr float kTravel = kFeedFrom + 0.005f;             // 0.1120
inline constexpr float kCaseOut = kRoundLength * 0.740f;         // 0.0736
inline constexpr float kRoundOut = kRoundLength;                 // 0.0995
inline constexpr float kKnobReach = 0.08f;                       // the fist's middle this near the knob takes it (the mod's own, forgiving)
inline constexpr turnbolt::Gun kBolt{{kBore[0], kBore[1]}, {kKnob[0], kKnob[1], kKnob[2]}, kLiftDegrees * 3.14159265f / 180.0f, kTravel, kCaseOut,
                                     kRoundOut, kFeedFrom, kKnobReach};
// The bolt by hand is refused in play till a recording measures its lift and travel and the hand on it is fitted from the game's own (its BoltAction
// clip): set true only with those rows in, and the wiring into hands.cpp with it (docs/research/m98b.md section 3).
inline constexpr bool kBoltMeasured = false;
static_assert(!kBoltMeasured, "the M98B's bolt by hand isn't wired into play: its lift and travel are derived (docs/research/m98b.md, the runbook)");
static_assert(kCaseOut < kRoundOut && kRoundOut <= kFeedFrom && kFeedFrom < kTravel,
              "a case is out before a live round, both before the next round rises, and that before the bolt's stop");

// The ballistic scope (weapons/accessories/ballistic_scope: the campaign's on the M98B alone), on its socket: its body 10077/0 (rigid), its glass 84/10077
// (both lenses: the eyepiece flat at z -0.1271, 2.05 cm round (0.0001 0.0348) in its bone, 17 vertices; the objective at z 0.1825 to 0.1877, 2.16 cm),
// its depth pass 10077/10161. Its zoom: Aim_Slow_12x, the zoom level 12_0xZoom, FOV 5.8 against the unzoomed 55: tan(27.5) / tan(2.9) = 10.28 times
// (the owner's rule: the game's own magnification, not the name's 12); its marks' projection ZoomRenderFov 15 (the first person's 7.596), the world's at
// FOV 5.8 (19.74). Zoomed the game swaps in its own model (ballisticscope_zoom_1p_mesh: 552/0 its tube's inside, 480/552 dark lines multiplied in,
// shader scope_hud; 282/1032 its marks in their colour, scope_hud_preset; depth 552/1314), every mark drawn from the sheet of every sight's markings.
// UNMEASURED: the zoomed eye in its bone (glassdump zoomed), so its marks aren't baked and its lens is refused (skin.cpp's kHeldSights row, its
// unmeasuredOn); the glint's point (an empty socket object) at (0.0000448 0.139835 0.664544) on the frame, on its line at the objective.
inline constexpr unsigned kScopeBody[2] = {10077, 0}, kScopeDepth[2] = {10077, 10161}, kScopeGlass[2] = {84, 10077};
inline constexpr float kScopeEyepiece[3] = {0.0001f, 0.0348f, -0.1271f};
inline constexpr float kScopeRadius = 0.0205f;
inline constexpr float kScopeFov = 5.8f, kScopePower = 10.28f, kScopeWeapon = 7.596f, kScopeWorld = 19.74f;
inline constexpr unsigned kScopeMarksDark[2] = {480, 552}, kScopeMarksBright[2] = {282, 1032};
inline constexpr bool kScopeEyeMeasured = kEyeMeasured;

// The bipod (U_M98B_Bipod, on Guillotine's pickup): the shared bipod mesh (weapons/accessories/bipod/bipod_1p_mesh 2952/0, the RPK's very mesh, skinned:
// its bones Wep_Bipod1, Wep_Bipod3, Wep_Bipod2), drawn on the gun by the game with the gun's palette; its legs 21.2 cm long. Deployed (supported
// shooting, prone or at a ledge, 0.4 s: SupportDelayStand/Prone) its GunSwayModifier M98B_Bipod (OnlyInSupportedShooting) takes the recoil to 0.2 and
// the scatter's least angle to 0.085 to 0.3; its clips BiPod_Deploy, BiPod_Pose, BiPod_ZoomPose, BiPod_UnDeploy. Studied, not built (m98b.md section 6).
inline constexpr unsigned kBipodDraw[2] = {2952, 0}, kBipodDepth[2] = {2952, 2952};
inline constexpr float kBipodBaseRest[3] = {0.0f, 0.0492639f, 0.0629427f};

// Its own waves (gamesounds --wav m98b_reload; 10 ms levels, not heard; the bones' times aren't known: never recorded):
//   its bolt after a shot, 1.733 s (sound/m98b_reload_bolt_wave): a touch at 0.32, the handle up 0.36 to 0.42 (peak -0.8 dB at 0.40), back to its stop
//   0.48 to 0.71 (0.59, -0.2 dB), forward 0.83 to 0.93 (0.90, 0.0 dB: the loudest, a round stripped), down 1.08 to 1.12 (1.11, -0.8 dB).
//   short, 3.333 s (a magazine with rounds left; ReloadTimeBulletsLeft 2.9): the latch 0.74, the magazine out 0.84 to 0.98 (-0.3 dB at 0.95), the fresh
//   one brought up 1.45 to 1.71, seated 2.21 to 2.34 (-0.5 dB at 2.26).
//   long, 5.300 s (empty; ReloadTime 4.7): the bolt opened 0.41 to 0.65 (-0.4 dB), the latch 1.50, out 1.63 to 1.75, the fresh one up 2.29 to 2.43,
//   seated 2.83 to 2.96 (2.89), the bolt forward 3.95 to 4.08 (4.03, -0.1 dB), down 4.17 to 4.28 (4.26).
// The mod's clips (tools\gamesounds.cpp g_cuts), each its own: bolt_up_m98b, bolt_back_m98b, bolt_fwd_m98b, bolt_down_m98b (the bolt wave), mag_out_m98b,
// mag_in_m98b (the short wave). Played by nothing yet (the bolt and the magazine by hand aren't wired): made ready, as the game's own.
inline constexpr double kBoltWave = 1.733, kShortWave = 3.333, kLongWave = 5.300;
inline constexpr double kBoltUpFrom = 0.355, kBoltUpTo = 0.445;
inline constexpr double kBoltBackFrom = 0.475, kBoltBackTo = 0.735;
inline constexpr double kBoltFwdFrom = 0.825, kBoltFwdTo = 1.015;
inline constexpr double kBoltDownFrom = 1.075, kBoltDownTo = 1.145;
inline constexpr double kMagOutFrom = 0.735, kMagOutTo = 0.995;
inline constexpr double kMagInFrom = 2.205, kMagInTo = 2.355;

// Its row in the turn bolt family (turnbolts.h) is this: the same draws and bones, the knob inside its box, the bore, the bolt's front, the feed.
constexpr bool FamilyRowIsThis() {
    const turnbolts::Bolt& b = turnbolts::kBolts[0];
    return b.body == kBody && b.frameBone == kFrameBone && b.slideBone == kBoltBone && b.magBone == kMagBone && b.triggerBone == kTriggerBone &&
           b.depth == kDepth && b.rounds == kRoundsCount && b.roundsStart == kRoundsStart && b.slideRest[0] == kBoltRest[0] &&
           b.slideRest[1] == kBoltRest[1] && b.slideRest[2] == kBoltRest[2] && kKnob[0] >= b.knobMin[0] && kKnob[0] <= b.knobMax[0] &&
           kKnob[1] >= b.knobMin[1] && kKnob[1] <= b.knobMax[1] && kKnob[2] >= b.knobMin[2] && kKnob[2] <= b.knobMax[2] && b.boltFront == kBoltFront &&
           b.bore[0] == kBore[0] && b.bore[1] == kBore[1] && b.topRound[0] == kTopRoundBase && b.roundsRest[0] == kRoundsRest[0] &&
           b.roundsRest[1] == kRoundsRest[1] && b.roundsRest[2] == kRoundsRest[2] && b.speed == kSpeed && b.capacity == 6;
}
static_assert(FamilyRowIsThis(), "the turn bolt family's M98B row (turnbolts.h) is m98brows.h's");

}  // namespace m98brows
