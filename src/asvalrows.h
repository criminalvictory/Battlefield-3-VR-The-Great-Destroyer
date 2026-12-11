// The AS Val's rows (Weapons/ASVal/ASVal: Comrades' starting gun, Dima's slot 0 with its Kobra, U_ASVal_Kobra_SP_Paris; docs/research/as-val.md), in
// one place: skin.cpp draws and works the gun by them (its kHeldKinds, HeldMagBones, handmag::Gun, kHeldParts and kHeldEyes rows), and
// tools/asvaltest.cpp holds these very rows to the gun's own mesh, its recordings and its data, so an edit here is an edit the test sees.
//
// MEASURED IN THE GAME ON 2026-12-09 (Comrades' parking deck, nobody in the headset: the main session's recordings, build\survey\ASVal_*): its draws and
// its body's mesh (build\mesh_15012_0_*, weapon.txt "dump 15012 0"), its zoomed eye through its Kobra (ASVal_zoom_all.txt, "drawscan 40" zoomed), and
// the game's own hands on it in Dima's arms (ASVal_partial.bin, a tactical reload; ASVal_empty.bin, the gun fired dry and reloaded, then a second,
// tactical reload): the palms at rest, the magazine's way out and in, the bolt handle drawn. Its other draws read from the game's own files
// (tools\gamesounds.cpp --mesh weapons/asval/asval_1p_mesh: the rounds, the irons' dots, the depth pass), its blueprint (gamesounds --dump
// weapons/asval/: its firing data, sockets, gun sway, the skeleton at rest) and its reload waves (gamesounds --wav asval_reload). Its kick in the hands
// is UNMEASURED (no recording of its fire): kick.tsv's physics placeholder, as every gun not yet recorded.
//
// The game's own by default for now (kOnByDefault below: weapon.txt "asval", off without the line; "asval 1" gives the mod's, "asval 0" the game's own
// AS Val, drawn flat at the view, as before this work): without the mod's Comrades plays flat, the game drawing its own arms and gun at the head (the
// owner, 2026-12-09: "I can't play Comrades because it's not in VR ... It's a 3DOF in terms of my gun and stuff"). Dima's arms draw by the Marines'
// rows with any held gun (dimaarms.h; seen working with the AKS-74u in Comrades on 2026-12-09): with this row, with the AS Val too.
//
// Places are on the gun's frame bone (1): x to its left, y up, z to the muzzle, metres. The skeleton's bones in its palettes (colour 15012/0, the depth
// pass 15450/15450, the first four in the same order): 0 the slide (Wep_Slide: the bolt carrier's side and the bolt handle's knob on the RIGHT, one
// bone, as the real gun's handle rides the carrier), 1 the frame (Wep_Root: receiver, built-in suppressor, stock, grip), 2 the trigger (Wep_Trigger),
// 3 the magazine (Wep_Mag); the depth pass's 4 the rounds (Wep_Mag_Ammo). The rounds are a draw of their own, 312/15012 (on its bone 0, Wep_Mag_Ammo),
// as are its irons' three dots, 126/15324 (on the frame). The depth pass's bones are the colour's in every frame of its recordings (1152 of 1152).

#pragma once

#include <cstddef>

#include "handmag.h"
#include "magposes.h"

namespace asvalrows {

// Whose AS Val it is with no "asval" line in weapon.txt: true the mod's ("asval 0" gives the game's own back), false the game's ("asval 1" gives the
// mod's). The ONE place it is set: skin.cpp's g_asVal starts from it, its reset with no weapon.txt goes back to it, a read with no "asval" line takes
// it, and its change line says "the default" by it (tools/asvaltest.cpp A7 holds all four to it and fails on any of them written as a bare true,
// false, 1 or 0: the review of 2026-12-09, where the way back named two of the three and a weapon.txt with no line turned the gun on again).
// On from 2026-12-09's morning (without it Comrades plays flat) till that evening: the owner's first try in the headset (Comrades, the Steam Frame)
// found its magazine held wrong, so it's off, the 0.1.21 download with it, till the runbook's R1 to R7 pass (docs/research/as-val.md section 9,
// "On by default": no release carries it on before then).
inline constexpr bool kOnByDefault = false;

// Its draws (index count, start) and their bones (the MeshSet's first LOD: the body, the rounds, the irons' dots, the depth pass; vertices 48 bytes,
// the depth pass's 16). One buffer: 61800 index bytes (30900 indices: 15012 + 312 + 126 of colour, then 15450 of depth), 302896 vertex bytes
// (shaperecipes.h's row). No other held row has 15012 or 15450.
inline constexpr unsigned kBody = 15012, kBodyStart = 0, kDepth = 15450;
inline constexpr unsigned kRoundsCount = 312, kRoundsStart = 15012;
inline constexpr unsigned kIndexBytes = 61800, kVertexBytes = 302896;
inline constexpr int kSlideBone = 0, kFrameBone = 1, kTriggerBone = 2, kMagBone = 3, kDepthRounds = 4;
// The skeleton's bones at rest on the frame (the in-game dump's palette, the recordings' every still frame; all unturned): a vertex of a bone is its
// own bone's place plus these. The rounds' bone rests on the magazine's (Wep_Mag_Ammo at Wep_Mag's place) but in the game's own reloads, when it sinks
// into the magazine up to 2.4 cm (ASVal_partial 4.33 to 5.3 s; ASVal_empty 3.0 to 3.75 and 7.0 to 7.7 s): the mod's reload by hand draws them at the
// seat (HeldMagBones' rounds seat, taken with the magazine seated and still).
inline constexpr float kSlideRest[3] = {-0.018937f, -0.051174f, 0.032413f};
inline constexpr float kTriggerRest[3] = {0.0f, 0.054977f, 0.153949f};
inline constexpr float kMagRest[3] = {0.0f, 0.112314f, 0.331722f};
inline constexpr float kRoundsRest[3] = {kMagRest[0], kMagRest[1], kMagRest[2]};
// Its irons' three dots (126/15324, on the frame, a 1.6 mm strip of light on top of the suppressor: the rear pair at z 0.554 x -0.0055 to 0.0060, the
// front one at 0.886, all at y 0.0568 to 0.0584), drawn with the gun as the AKS-74u's strip is (kHeldParts). Its sight rail (sightrail_1p_mesh, the
// AN-94's own rail: 4689/0, its depth pass 4689/4689, a buffer of its own) at its socket on the frame, and its Kobra (6492/210, the glass 210/0, the
// marks 18/0, the depth pass 6492/6702: kHeldSights' Kobra row, on any gun) on the rail at its own socket (the blueprint's #77 and #82; its reticle's
// socket #102 and #108).
inline constexpr unsigned kIronsCount = 126, kIronsStart = 15324;
inline constexpr unsigned kRailCount = 4689, kRailStart = 0, kRailDepth = 4689;
inline constexpr float kRailSocket[3] = {0.0f, 0.0636479f, 0.389244f};
inline constexpr float kKobraSocket[3] = {0.0f, 0.0635325f, 0.391742f};
inline constexpr float kReticleSocket[3] = {0.0f, 0.0635325f, 0.737971f};
// Its row in ClearRifleSpread's table (its own GunSwayData, the blueprint's #5: standing 2.5 to 7 degrees, 0.1 a shot, 15 a second; moving 3, jumping
// 7, sprinting 4, both vaults 2.5; its recoil 10, 0.4 a shot, -0.3 to 0.2 sideways, 10, 18; zoomed 0 to 3 and 1.5 to 3; crouched 2 and 2.5 to 7;
// prone 1.5 and 2 to 7: tools/recoil/stances.tsv, no other gun's), and its collision shape's name (shaperecipes.h).
inline constexpr size_t kSpreadRow = 20;  // after the M98B's (19)
inline constexpr const char* kShape = "asval";
inline constexpr float kSpeed = 333.0f;   // its ShotConfigData's InitialSpeed (9x39, subsonic: bulletspeed.h's 295 real, the game's faster, left alone);
                                          // 21 rounds as the game counts them (20 and one)

// Its sights: the Kobra on its rail, the game's zoomed eye through it (MEASURED: ASVal_zoom_all.txt [07:22:28.650] "15012: the view in its bone 1: eye
// (0.000 0.104 0.153), forward (-0.0019 -0.0003 1.0000), the game's FOV 40.00"). One sample: its forward's 0.11 degrees right and 0.017 down are inside
// the sway's (the AKS-74u's samples wander 0.1 degrees), so the line is taken along z, up 0 and right 0, till the runbook's R3 gives a steady
// stretch's mean (docs/research/as-val.md). The Kobra's glass (210/0 at its socket: z 0.4555 to 0.4560, y 0.091 to 0.116, its middle 0.1036) is on the
// eye's line within 0.4 mm. Its line at the muzzle's distance: where its bullets start.
inline constexpr float kUp = 0.0f;
inline constexpr float kRight = 0.0f;
inline constexpr float kSights[3] = {0.0f, 0.104f, 0.905f};
inline constexpr float kKobraGlassZ = 0.4557f, kKobraGlassY = 0.1036f;
// Its muzzle: the built-in suppressor's front face (z 0.9023 to 0.9053, y 0.0036 to 0.0443 round 0.024: the mesh's). (Its data's 1p flash,
// fx_muzz_generic_silencer_1p, at (0 0.024 0.86), 4.5 cm inside it: the SCAR-H's way, the mesh's front and the data's flash behind it, moved with the
// gun rigidly.) No suppressors.h row: its suppressor is its body's own mesh, never a part screwed on.
inline constexpr float kMuzzle[3] = {0.0f, 0.024f, 0.905f};
inline constexpr float kDataFlash[3] = {0.0f, 0.024f, 0.86f};
// Its ejection port: its 1p shell effect's place (fx_shellejection_m_russian, the AK-74M's own effect, at (-0.008 0.028 0.40), unturned, turned 9
// degrees about y zoomed: UseZoomRotation), on the carrier's side (the slide bone's vertices z 0.357 to 0.444).
inline constexpr float kPort[3] = {-0.008f, 0.028f, 0.40f};

// MEASURED: where the game's palms rest on it, on its frame: Dima's gloves (9684/6759) right hand's root 122 (its entry 7) and left palm 50 (its entry
// 4), the Marines' gloves' entries 37 and 1 (dimaarms.h), with skin.cpp's palm points, over the still stretches of its two reload recordings
// (ASVal_partial 15 to 1700 and 6500 to 11000 ms, ASVal_empty 0 to 1700 and 9250 to 15984 ms): each stretch's mean within 0.25 mm of these (asvaltest
// A4). The hands take the gun by them at once (HeldKind::palmsLearned false).
inline constexpr bool kPalmsMeasured = true;
inline constexpr float kRightPalm[3] = {-0.0316f, -0.0795f, 0.1909f}, kLeftPalm[3] = {0.0027f, -0.0349f, 0.5175f};
// MEASURED (above): the game's zoomed eye on its frame. Its kHeldEyes row: the eye's z, and the first of the gun on the line ahead of it: none of its
// own mesh comes within 4 cm of the line (its top, y 0.0603, the nearest), so the rear of its sight rail (z -0.0734 in the rail's own space, at its
// socket: 0.3158), where whatever sits on the line stands, as the flat tops' rows. With the Kobra seen, skin::Sight takes its glass instead.
inline constexpr bool kEyeMeasured = true;
inline constexpr float kZoomedEye[3] = {0.000f, 0.104f, 0.153f};
inline constexpr float kZoomedForward[3] = {-0.0019f, -0.0003f, 1.0f};
inline constexpr float kEyeZ = 0.153f, kRearZ = 0.316f;
// UNMEASURED: its kick in the hands (a recording of its fire: the runbook's R4). Till then tools/recoil/kick.tsv's row is design 6's physics
// placeholder (its numbers 1.0 and 1.4, an SMG's: 1.5 cm back and 1.9 degrees up a shot in recoilguns.h), its climb, sideways and spring the
// camera's from its data, its buzz its data's.
inline constexpr bool kKickMeasured = false;

// Its magazine (the body's bone 3, Wep_Mag; 20 rounds of 9x39, steel), seated, on the frame: 18.8 cm tall (its top y 0.0261 over z 0.370 to 0.414, the
// receiver's underside at -0.006, its bottom -0.1616), curved forward (its back edge at the underside z 0.3724, at its middle 0.3877, at the bottom
// 0.4053), 2.9 cm across (x -0.0142 to 0.0147). In its own vertices' space (the bone's place not added), as HeldMagBones::boxMin and boxMax keep it.
inline constexpr float kBoxMin[3] = {-0.0142f, -0.2739f, 0.0377f}, kBoxMax[3] = {0.0147f, -0.0862f, 0.1484f};
// Its top's middle; where the hand takes it (the middle of what hangs under the receiver, y -0.006 to -0.1616, its depth's middle at that height: a
// slice of its triangles, z 0.3876 to 0.4602); its release, the paddle behind the well (2.8 cm wide, y -0.030 to -0.0555, its front face z 0.3748,
// 3 mm behind the magazine's back edge); its front hook, what it rocks about (MEASURED: the fixed point of its own reload's rock, ASVal_empty 4.15 to
// 4.40 s, the mesh's top front corner (0 0.020 0.438) 3 mm from it); its mouth, the top's drop to clear the well's lowest lip (y -0.0233 at z 0.45:
// the top at 0.0261 clears it 4.9 cm down).
inline constexpr float kTop[3] = {0.0f, 0.0261f, 0.392f};
inline constexpr float kGrab[3] = {0.0f, -0.084f, 0.424f};
inline constexpr float kRelease[3] = {0.0f, -0.045f, 0.375f};
inline constexpr float kHook[3] = {0.0f, 0.021f, 0.441f};
inline constexpr float kMouth = -0.05f;
inline constexpr float kLowestLip = -0.0233f;
// Its back edge, {y, z} at the receiver's underside, its middle and its bottom (what a fresh one's knocks against, the Afghan flick: noKnock false), and
// the bottom of the magazine's back.
inline constexpr float kBack[3][2] = {{-0.006f, 0.3724f}, {-0.084f, 0.3877f}, {-0.158f, 0.4053f}};
inline constexpr float kBase[3] = {0.0f, -0.158f, 0.405f};
// How the game's own reloads move it (MEASURED, its recordings): the old one rocked off its hook by 18 degrees in 110 ms (ASVal_partial 4.59 to 4.70 s;
// ASVal_empty 3.31 to 3.42), then away; a fresh one brought in turned 31 degrees, bottom forward (30.6 hooked at its seat in the empty reload, 4.16 to
// 4.23 s; 30.2 to 31.6 in the tactical, 5.34 to 5.41, its hook 3 cm under its seat there), rocked home (seated 4.41 s and 5.64 s).
inline constexpr float kRockInDegrees = 31.0f;

// Its bolt handle (the slide bone's knob on the RIGHT, x -0.0307 to -0.0261, y 0.0218 to 0.0296, z 0.4318 to 0.4392: its vertices' middle). MEASURED:
// the game's own empty reload (ASVal_empty) draws it straight back 9.96 cm (z 0.0324 to -0.0672 of the slide bone, x and y within 0.03 mm, turned no
// more than 0.07 degrees) from 5.031 to 5.156 s, its left hand reaching over the top of the gun, holds it till 5.266 s and lets go: it springs home on
// its own by 5.406 s (the mod's spring: handmag.cpp's kLeverSpring, 0.06 s). No bolt catch: it stays at rest through the dry fire before that reload, the
// magazine changed with the bolt closed (handmag::Gun::boltCatch false), as every AK's.
inline constexpr float kKnob[3] = {-0.0284f, 0.0255f, 0.4355f};
inline constexpr float kHandleTravel = 0.0996f;
inline constexpr double kPullFrom = 5.031, kPullTo = 5.156, kLetGo = 5.266, kHome = 5.406;  // ASVal_empty.bin's ms / 1000

// Its magazine and handle by hand (handmag.h), every place above: no magazine button (X does the game's own reload, held; the owner's list of 2026-11-05
// names the AS Val among the guns whose magazine comes out by hand), so the AK family's block: the hand takes it and rocks it off
// its hook, a fresh one from the belly is drawn to the mouth turned 31 degrees and rocked home about the hook, or a fresh one's back edge knocks the old
// one's paddle and the old one flies out (the Afghan flick); its handle a knob on the right, drawn straight back, over the top as its own reload has it
// or from below (by the hand's approach). Its hands FITTED from its own recordings (tools/magfit.cpp on them, given the Marines' gloves' records by
// tools/dimagloves.cpp): on the magazine its tactical reload's hand while still seated (grip, 4.56 to 5.55 s), on the knob its empty reload's (vanilla,
// 5.03 to 5.27 s), a fist from below (under).
// Its base grip (Gun::baseHold, with the base grip on as every gun's: weapon.txt "magbase 1", off without the line again since 0.1.23; only while this row is the
// mod's, "asval 1"): the magazine standing on the palm by its floor plate, fitted on its own shape by tools/magfit.cpp base (src/magposes/asval_base.h,
// 2026-12-09 evening).
inline constexpr handmag::Gun kMag{.top = {kTop[0], kTop[1], kTop[2]}, .grab = {kGrab[0], kGrab[1], kGrab[2]}, .paddle = {kRelease[0], kRelease[1], kRelease[2]},
                                   .hook = {kHook[0], kHook[1], kHook[2]}, .mouth = kMouth, .lever = {kKnob[0], kKnob[1], kKnob[2]},
                                   .leverTravel = kHandleTravel, .rockIn = kRockInDegrees * 3.14159265f / 180.0f, .handOffset = {0.0f, 0.0f, 0.0f},
                                   .hold = magposes::kAsValHold, .fingers = magposes::kAsValFingers, .button = false, .noKnock = false,
                                   .back = {{kBack[0][0], kBack[0][1]}, {kBack[1][0], kBack[1][1]}, {kBack[2][0], kBack[2][1]}},
                                   .leverHold = magposes::kAsValLeverHold, .leverFingers = magposes::kAsValLeverFingers, .boltCatch = false,
                                   .leverUnderHold = magposes::kAsValLeverUnderHold, .leverUnderFingers = magposes::kAsValLeverUnderFingers,
                                   .baseHold = magposes::kAsValBaseHold, .baseFingers = magposes::kAsValBaseFingers, .basePlate = magposes::kAsValBasePlate};
// Its reload's hands are its own, fitted from its own recorded reloads: the magazine, the handle and the fresh one by hand are in play for every player
// (HeldKind::reloadUnfitted false). Never true without the fitted hold: skin.cpp's UnfittedRowsRefused refuses any magazine without one whatever this
// says.
inline constexpr bool kReloadMeasured = true;
static_assert(kReloadMeasured == (kMag.hold != nullptr && kMag.fingers != nullptr && kMag.leverHold != nullptr && kMag.leverUnderHold != nullptr),
              "the AS Val's reload measured exactly when its hands are its own fitted holds (tools/magfit.cpp on ASVal_partial / ASVal_empty)");

// Its reloads, by its own waves (gamesounds --wav asval_reload; 10 ms levels, not heard): the long one, 3.367 s (empty; ReloadTime 2.85): the magazine
// rocked off and pulled 0.32 to 0.53 (-21 dB at 0.37 and 0.47), the fresh one hooked 1.18 to 1.29, rocked home 1.38 to 1.49 (-11.1 dB at 1.46, peak
// -0.2), the handle drawn 2.11 to 2.23 (-10.3 dB at 2.20, the wave's loudest, peak 0.0), let go and the bolt home 2.29 to 2.43 (-12.0 dB at 2.37, peak
// -0.3). Its recording's bones (ASVal_empty, the reload from 2.93 s) have the same moments 0.0 to 0.06 s later: out 3.31 to 3.60, home 4.23 to 4.41,
// drawn 5.03 to 5.16, home 5.27 to 5.41. The short one, 2.100 s (a magazine with rounds left; ReloadTimeBulletsLeft 1.7), has the magazine's alone.
// The mod's clips (tools\gamesounds.cpp g_cuts), each its own, all from the long wave as the AKS-74u's: mag_out_asval, mag_in_asval, lever_asval,
// bolt_asval.
inline constexpr double kShortWave = 2.100, kLongWave = 3.367;
inline constexpr double kMagOutFrom = 0.315, kMagOutTo = 0.545;  // the magazine rocked off and pulled out
inline constexpr double kMagInFrom = 1.375, kMagInTo = 1.525;    // the fresh one rocked home
inline constexpr double kLeverFrom = 2.095, kLeverTo = 2.235;    // the handle drawn back
inline constexpr double kBoltFrom = 2.285, kBoltTo = 2.455;      // let go: the bolt home

}  // namespace asvalrows
