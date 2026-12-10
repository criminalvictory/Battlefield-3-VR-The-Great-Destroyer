// The SG 553's rows (Weapons/SG553LB/SG553LB: Comrades' street, the police's and the GIGN's drops; The Great Destroyer's forced kit, SP_Finale;
// lane-streetguns-1209, docs/research/street-guns.md), in one place: skin.cpp draws and works the gun by them (its kHeldKinds, HeldMagBones,
// handmag::Gun and kHeldParts rows; no kHeldEyes row till its zoomed eye is measured), and tools/sg553test.cpp holds these very rows to the gun's own
// mesh, its recordings and its data, so an edit here is an edit the test sees.
//
// MEASURED IN THE GAME ON 2026-12-09 (Comrades' first checkpoint, nobody in the headset, the gun swapped in for the AS Val in Dima's hands: the main
// session's recordings build\survey\SG553LB_partial.bin, a tactical reload after 7 rounds, and SG553LB_empty.bin, fired dry, reloaded, then a second,
// tactical reload): the game's own hands on it in Dima's arms (his gloves 9684/6759: the palms at rest, the magazine rocked out and a fresh one rocked
// in, the left palm on the bolt release), its first round's kick and its held fire, its counts. Its draws and its mesh from the game's own files
// (tools\gamesounds.cpp --mesh weapons/sg553lb/sg553lb_1p_mesh and weapons/sg553lb/sg553lb_sights_1p_mesh, written into build\gamemesh\; the
// "skeleton" lines name each palette entry), its blueprint (gamesounds --dump weapons/sg553lb/: its firing data, its shell effect, its gun sway) and its
// reload waves (gamesounds --wav ssg553_reload).
// UNPROVEN until the in-game runbook's Z1: the game's zoomed eye on it (the swap carried the AS Val's Kobra unlock, so its own irons weren't drawn, and
// its draw scan was taken in the car ride, unzoomed). Its sights' line is its irons' mesh's, level. Its charging handle's travel is its mesh's alone: the
// game's own reloads never draw it (its empty reload sends the bolt home at the release: measured), so the knob by hand is FLAGGED (its line says so).
//
// The game's own by default till its runbook passes (kOnByDefault below, false: with no "sg553" line in weapon.txt the game's own SG 553, drawn flat at
// the view, as before this work; "sg553 1" gives the mod's, "sg553 0" the game's own again). The review of 2026-12-09: nothing of it had run in the
// game, and a default on would have put it in every player's hands in a build cut before its runbook (docs/research/street-guns.md 1.2).
//
// Places are on the gun's frame bone (palette entry 3, the skeleton's Wep_Root: receiver, stock, grip, barrel): x to its left, y up, z to the muzzle,
// metres. Its bore lies 2.4 mm to the right of the frame's x 0 (x -0.0024: the muzzle's ring and the irons both). The colour draw's palette (17937/0,
// vertices 48 bytes): 0 the charging handle (Wep_Slide: a plate along the receiver's right side, its knob out of the gun's RIGHT), 1 the magazine
// (Wep_Mag), 2 the trigger (Wep_Trigger), 3 the frame. The depth pass (18249/18249, as many indices in as it has, vertices 16 bytes) has the same four in
// the same order, then 4 the rounds (Wep_Mag_Ammo). The rounds are a draw of their own, 312/17937, on their own palette's bone 0 (Wep_Mag_Ammo). One
// buffer: 72996 index bytes (36498 indices: 17937 + 312 of colour, then 18249 of depth), 369488 vertex bytes (shaperecipes.h's row). No other held
// row has 17937 or 18249.

#pragma once

#include <cstddef>

#include "handmag.h"
#include "handpose.h"

// Its fitted hands (tools/magfit.cpp at the glove's own width with its fingers whole, the left-hand lane's rule), included here, not through magposes.h
// (lane-magbase-1209's file): once that lane lands they may move there, and must then leave here.
namespace magposes {
#include "magposes/sg553.h"
#include "magposes/sg553_lever.h"
#include "magposes/sg553_lever_under.h"
}  // namespace magposes

namespace sg553rows {

// Whose SG 553 it is with no "sg553" line in weapon.txt: true the mod's ("sg553 0" gives the game's own back), false the game's ("sg553 1" gives the
// mod's). The ONE place it is set (as asvalrows::kOnByDefault, the AS Val's review of 2026-12-09): skin.cpp's g_sg553 starts from it, its reset with no
// weapon.txt goes back to it, a read with no "sg553" line takes it, and its change line says "the default" by it (tools/sg553test.cpp S1 holds all four
// to it and fails on any of them written as a bare true, false, 1 or 0). False till its runbook's steps pass in the game (docs/research/street-guns.md
// 7): Z1's zoomed eye on its irons settled (2.2 mm off at the rear notch), the NoOptics step (its irons' three draws unzoomed on the held gun in both
// eyes) and the street pickups (L), the L steps' films in both eyes of its hold, its magazine rocked out and in, its release slapped and its knob (over
// and from below); then true, in this one line. A release made before then is built with it false (the owner's own build may carry it true meanwhile,
// or his weapon.txt "sg553 1").
inline constexpr bool kOnByDefault = false;

// Its draws (index count, start) and their bones.
inline constexpr unsigned kBody = 17937, kBodyStart = 0, kDepth = 18249;
inline constexpr unsigned kRoundsCount = 312, kRoundsStart = 17937;
inline constexpr unsigned kIndexBytes = 72996, kVertexBytes = 369488;
inline constexpr int kHandleBone = 0, kMagBone = 1, kTriggerBone = 2, kFrameBone = 3, kDepthRounds = 4;
// The skeleton's bones at rest on the frame (MEASURED: the recordings' still frames, every bone the same in both to 0.1 mm and 0.01 degrees): every
// one unturned (the magazine and its rounds too: an AK's straight seat), only moved. sg553test --rest writes them into the dumps' palettes.
inline constexpr float kHandleRest[3] = {0.0f, -0.056089f, 0.078761f};
inline constexpr float kMagRest[3] = {0.0f, 0.061297f, 0.365658f};
inline constexpr float kTriggerRest[3] = {0.0f, 0.023676f, 0.202407f};
inline constexpr float kRoundsRest[3] = {0.0f, 0.061297f, 0.365658f};

// Its irons (weapons/sg553lb/sg553lb_sights_1p_mesh: a buffer of its own, vertices 32 bytes, rigid on its palette's bone 0 at the frame's own place):
// the body 5616/0 (the rear sight's U notch and the hooded front post), its front dot 18/5616 (a hexagon on the post), the depth pass 5634/5634. The
// game draws them only when the kit carries no optic of another's (Weapons/Common/NoOptics: the runbook's L step); with the AS Val's unlock carried in
// the swap they weren't drawn, so these are the dump's draws, not seen in play yet. Drawn with the gun as its other parts are (kHeldParts); no
// magnified sight row (kHeldSights' cap of 10 stays as it is).
inline constexpr unsigned kSightCount = 5616, kSightStart = 0, kSightDotCount = 18, kSightDotStart = 5616, kSightDepth = 5634;
inline constexpr unsigned kSightIndexBytes = 22536, kSightVertexBytes = 81024;

// Its row in ClearRifleSpread's table (its own GunSwayData, the blueprint's #4: standing base 2 to 7, moving 2.5, jumping 7, sprinting 3, both vaults
// 2.5, 0.1 a shot each; its recoil 10, 0.25 a shot, -0.4 to 0.2 sideways, 10, 18; zoomed 0.4 to 3 and 0.8 to 3; crouched 1.5 and 2; prone 1 and 1.5:
// tools/recoil/stances.tsv), its collision shape's name (shaperecipes.h) and its bullets' speed (its ShotConfigData's InitialSpeed: 5.56 from its short
// barrel at 430 m/s, the PDW-R's too, which no level the SG 553 is on loads: bulletspeed.h). 31 rounds as the game counts them (30 and one).
inline constexpr size_t kSpreadRow = 22;  // after the F2000's (21): skin.cpp's street chain asserts it is f2000rows::kSpreadRow + 1
inline constexpr const char* kShape = "sg553";
inline constexpr float kSpeed = 430.0f;

// Its sights: its irons' line (sg553lb_sights_1p_mesh at the frame's own place: the front dot's hexagon centred at (-0.0024 0.0645) at z 0.6851, the
// rear U notch at z 0.315 to 0.320, its bottom y 0.0620 and its walls' tops 0.0667 about x -0.0024: its middle 0.0645, so level: up 0, right 0), at
// the muzzle's distance: where its bullets start. UNPROVEN as the game's zoomed eye till Z1 (kEyeMeasured false: no kHeldEyes row, and recoil gets no
// eye, its once-a-gun line). kRearZ: its rear notch, what stands first on the line ahead of the eye (for the kHeldEyes row once the eye is measured).
inline constexpr float kUp = 0.0f;
inline constexpr float kRight = 0.0f;
inline constexpr float kSights[3] = {-0.0024f, 0.0645f, 0.7969f};
inline constexpr float kRearNotchZ = 0.315f, kFrontDotZ = 0.6851f;
inline constexpr bool kEyeMeasured = false;
inline constexpr float kEyeZ = 0.0f, kRearZ = kRearNotchZ;  // (kEyeZ: none till measured)
// Its muzzle: the flash hider's front (the mesh: the frame's furthest vertices, z 0.7969, its last centimetre's middle (-0.0024 0.0024)). Its data's 1p
// flash (fx_muzz_generic_rifle_1p at (-0.0024 0.0024 0.7196), 7.7 cm inside it, at the flash hider's root: the SCAR-H's way, the mesh's front and the
// data's flash behind it).
inline constexpr float kMuzzle[3] = {-0.0024f, 0.0024f, 0.7969f};
inline constexpr float kDataFlash[3] = {-0.0024f, 0.0024f, 0.7196f};
// Its ejection port: its 1p shell effect's place (fx_shellejection_m, the M416's own effect, at (-0.0151 0.0289 0.4712), unturned, turned 9 degrees
// about y zoomed: UseZoomRotation), on the receiver's right behind the knob.
inline constexpr float kPort[3] = {-0.0151f, 0.0289f, 0.4712f};
inline constexpr float kPortTurn[3] = {0.0f, 0.0f, 0.0f};
inline constexpr float kPortZoomTurn[3] = {0.0f, 9.0f, 0.0f};

// MEASURED: where the game's palms rest on it, on its frame: Dima's gloves (9684/6759) right hand's root 122 (its entry 7) and left palm 50 (its entry
// 4), the Marines' gloves' entries 37 and 1 (dimaarms.h), with skin.cpp's palm points, the median of the still frames before the first shot in both
// recordings (spread 0.1 mm; sg553test R1). The hands take the gun by them at once (HeldKind::palmsLearned false).
inline constexpr bool kPalmsMeasured = true;
inline constexpr float kRightPalm[3] = {-0.0553f, -0.1062f, 0.2591f}, kLeftPalm[3] = {0.0060f, -0.0483f, 0.6109f};

// MEASURED: its kick (tools/recoil/kick.tsv's row, recoilguns.h written from it): the first round on its frame against the frame before the count first
// drops, cut at the second round's count (SG553LB_partial.bin: 78 ms on): 1.73 cm back at 62 ms, 1.82 degrees up at 62 ms; held fire 3.02 cm back on
// average over the 31 rounds of SG553LB_empty.bin (its own first round 1.84 cm at 47 ms, 1.98 degrees at 63 ms). Its climb, sideways and spring the
// camera's from its data, as every recorded gun's.
inline constexpr bool kKickMeasured = true;
inline constexpr float kKickBackCm = 1.73f, kKickRiseDeg = 1.82f, kHeldBackCm = 3.02f;
inline constexpr int kKickBackMs = 62, kKickRiseMs = 62;

// Its magazine (the body's bone 1, Wep_Mag; 30 rounds of 5.56 in a see-through polymer box: polymer to magsound.h) seated, on the frame: 15.5 cm tall (its
// top y -0.0219 over z 0.4287 to 0.4670, the receiver's underside round its well at -0.0328, its bottom -0.1771), curved forward (its back edge at the
// underside z 0.4220, at its middle 0.4338, near its bottom 0.4518), 3.1 cm across (x -0.0175 to 0.0130). In its own vertices' space (its rest not
// applied), as HeldMagBones::boxMin and boxMax keep it.
inline constexpr float kBoxMin[3] = {-0.0175f, -0.2384f, 0.0557f}, kBoxMax[3] = {0.0130f, -0.0832f, 0.1564f};
// Its top's middle; where the hand takes it (the middle of what hangs under the receiver, y -0.0328 to -0.1771, its slice's middle there, z 0.4337 to
// 0.5059); its release, the paddle behind the well (its vertices z 0.405 to 0.415, y -0.0698 to -0.0306, x -0.0097 to 0.0047: its front face 7 mm behind
// the magazine's back edge); its front hook, what it rocks about (MEASURED: the fixed point in y and z of its own reloads' rock home, least squares over
// 13 frames each, SG553LB_empty 5.594 to 5.766 s 1.7 mm off it on average, SG553LB_partial 5.656 to 5.812 and SG553LB_empty 9.360 to 9.532 2.0 mm,
// their fixed points within 1.1 cm of each other; the mesh's top front corner (-0.0023 -0.0265 0.4905) 1.4 cm from it); its mouth: none (its own reload
// hooks the fresh one AT its seat's height, its top front corner within 2.3 mm of where Rock about the hook puts it at 33.7 degrees: SG553LB_partial
// 5.578 to 5.641 s), and the well's lowest lip round it -0.0328.
inline constexpr float kTop[3] = {-0.0023f, -0.0219f, 0.448f};
inline constexpr float kGrab[3] = {-0.0023f, -0.105f, 0.470f};
inline constexpr float kRelease[3] = {-0.0025f, -0.050f, 0.415f};
inline constexpr float kHook[3] = {-0.0023f, -0.036f, 0.480f};
inline constexpr float kMouth = 0.0f;
inline constexpr float kLowestLip = -0.0328f;
// Its back edge, {y, z} at the receiver's underside, its middle and near its bottom (what a fresh one's knocks against, the Afghan flick: noKnock
// false), and the bottom of the magazine's back (for the base grip of lane-magbase-1209: the magazine held by its base in the fist).
inline constexpr float kBack[3][2] = {{-0.0328f, 0.4220f}, {-0.105f, 0.4338f}, {-0.172f, 0.4518f}};
inline constexpr float kBase[3] = {-0.0023f, -0.172f, 0.452f};
// How the game's own reloads move it (MEASURED, its recordings): the old one rocked off by 20 degrees in 140 ms (SG553LB_partial 4.531 to 4.672 s;
// SG553LB_empty 4.594 to 4.76 to 21 degrees), then away (50 cm from its seat at 4.969); a fresh one brought in turned 33.7 degrees, bottom forward, hooked
// at its seat (5.578 to 5.641 s; 34.9 in the empty reload, 5.500 to 5.578; 33.7 in the second, 9.313 to 9.344), rocked home (seated 5.828, 5.766 and
// 9.547 s). The partial reload's count is full (31) at 5.766 s; the empty one's 30 at 6.203 (no round chambered by the count's rule), 31 after the second
// reload at 9.485.
inline constexpr float kRockInDegrees = 33.0f;
inline constexpr double kOutFrom = 4.516, kOutFar = 4.969, kHookedFrom = 5.578, kInHome = 5.828;  // SG553LB_partial.bin's ms / 1000

// Its bolt catch: the bolt holds open on an empty magazine and its own empty reload sends it home at the release on the receiver's LEFT, above the back
// of the magazine well (MEASURED: SG553LB_empty.bin, the fresh magazine home at 5.766 s, the game's left palm on it 6.391 to 6.453 s at (0.038 to 0.046,
// 0.0331 to 0.0333, 0.419 to 0.421): its middle). Never above the trigger guard: the trigger is at z 0.20, 22 cm behind it.
inline constexpr float kBoltRelease[3] = {0.0435f, 0.033f, 0.420f};
inline constexpr double kSlapFrom = 6.391, kSlapTo = 6.453;  // SG553LB_empty.bin's ms / 1000

// Its charging handle (the slide bone's knob out of the gun's RIGHT, x -0.0331 to -0.0260, y 0.0327 to 0.0391, z 0.5001 to 0.5077: its vertices'
// middle; the handle a plate along the receiver's right, z 0.427 to 0.516). NEVER MOVED by the game: not in its reloads (its empty one sends the bolt
// home at the release), not as it fires (the slide bone still to 0.1 mm through both recordings' fire: no kick of its lever, kickLever 0, and no bolt
// held open drawn on it). Its travel is the mesh's alone (UNPROVEN, FLAGGED: the plate's 8.9 cm, less the knob, about 8 cm; the critic's 9th): drawn by
// hand, over the top or from below (by the hand's approach), half of it chambers a round, as every lever's.
inline constexpr float kKnob[3] = {-0.0296f, 0.0359f, 0.5039f};
inline constexpr float kHandleTravel = 0.08f;
inline constexpr bool kHandleTravelMeasured = false;

// Its magazine and handle by hand (handmag.h), every place above: no magazine button (X does the game's own reload, held; out by hand),
// so the AK family's block: the hand takes it and rocks it off its hook, a fresh one from the belly is drawn to its seat turned 33 degrees and rocked home
// about the hook, or a fresh one's back edge knocks the old one's paddle and the old one flies out (the Afghan flick); the bolt held open on an empty
// magazine (boltCatch), sent home by a slap on the release (its own empty reload's way) or the knob drawn back; the knob on the right drawn straight
// back. Its hands FITTED (tools/magfit.cpp at width 1 with the fingers whole, given the Marines' gloves' records by tools/dimagloves.cpp): on the
// magazine its tactical reload's hand on the seated one before its rock (grip, SG553LB_partial_gloves.bin 4.500 to 4.562 s); on the knob a fist over the
// top and one from below (magfit over and under at the knob: the game's own reload never takes it, so no recorded hand there).
inline constexpr handmag::Gun kMag{.top = {kTop[0], kTop[1], kTop[2]}, .grab = {kGrab[0], kGrab[1], kGrab[2]}, .paddle = {kRelease[0], kRelease[1], kRelease[2]},
                                   .hook = {kHook[0], kHook[1], kHook[2]}, .mouth = kMouth, .lever = {kKnob[0], kKnob[1], kKnob[2]},
                                   .leverTravel = kHandleTravel, .rockIn = kRockInDegrees * 3.14159265f / 180.0f, .handOffset = {0.0f, 0.0f, 0.0f},
                                   .hold = magposes::kSg553Hold, .fingers = magposes::kSg553Fingers, .button = false, .noKnock = false,
                                   .back = {{kBack[0][0], kBack[0][1]}, {kBack[1][0], kBack[1][1]}, {kBack[2][0], kBack[2][1]}},
                                   .leverHold = magposes::kSg553LeverHold, .leverFingers = magposes::kSg553LeverFingers, .boltCatch = true,
                                   .release = {kBoltRelease[0], kBoltRelease[1], kBoltRelease[2]}, .kickLever = 0.0f,
                                   .leverUnderHold = magposes::kSg553LeverUnderHold, .leverUnderFingers = magposes::kSg553LeverUnderFingers};
// Its reload's hands are fitted, the magazine's from its own recorded reload and its release where its own empty reload slaps it: the magazine, the
// release and the fresh one by hand are in play for every player (HeldKind::reloadUnfitted false), the knob too, its travel flagged (its log line says
// it's the mesh's). Never true without the fitted holds: skin.cpp's UnfittedRowsRefused refuses any magazine without one whatever this says.
inline constexpr bool kReloadMeasured = true;
inline constexpr const char* kReloadDoc = "docs/research/street-guns.md, the SG 553";  // (HeldMagBones::reloadDoc: the note a refused reload's line names)
static_assert(kReloadMeasured == (kMag.hold != nullptr && kMag.fingers != nullptr && kMag.leverHold != nullptr && kMag.leverUnderHold != nullptr),
              "the SG 553's reload measured exactly when its hands are its fitted holds (tools/magfit.cpp on SG553LB_partial, at its knob)");

// Its reloads, by its own waves (gamesounds --wav ssg553_reload: sg553/ssg553_reload_short_wave and _long_wave; 10 ms levels, not heard). Its long
// reload (3.133 s, from empty): a touch at 0.23 (-35 dB), the magazine rocked off and pulled 0.46 to 0.55 (-18 dB at 0.52), a rattle 0.93 to 1.07 (-22
// at 1.04: the fresh one brought), its hook 1.33 to 1.37 (-20 at 1.35), rocked home 1.55 to 1.66 (-9 dB at 1.61, the magazine's loudest), the release
// slapped at 2.18 (-10 at 2.19) and the bolt home 2.24 to 2.30 (-10 at 2.27; the wave's peak, -0.4 dB at 2.258), the hand back at 2.67. Its recording's
// bones (SG553LB_empty.bin, the wave's 0 at 4.180 s) have each 4.16 to 4.21 s later: the rock off from 4.594, home at 5.766, the slap 6.391 to 6.453.
// Its short reload (2.700 s) has the magazine's alone. Neither draws the handle: the knob by hand has no lever clip of its own (hands.cpp's
// PlayGunsOwn falls back to the shared "lever"), its let go the bolt's.
inline constexpr double kShortWave = 2.700, kLongWave = 3.133;
inline constexpr double kReloadStart = 4.180;                  // SG553LB_empty.bin: the wave's 0 in its recording's time
inline constexpr double kMagOutFrom = 0.455, kMagOutTo = 0.575;  // the magazine rocked off and pulled out
inline constexpr double kMagInFrom = 1.545, kMagInTo = 1.695;    // the fresh one rocked home (its hook at 1.33 left out)
inline constexpr double kBoltFrom = 2.175, kBoltTo = 2.395;      // the release slapped: the bolt home
// The empty recording's own moments (SG553LB_empty.bin's ms / 1000): the old one rocked off, furthest, the fresh one home; its second, tactical
// reload's window.
inline constexpr double kEmptyOutFrom = 4.594, kEmptyOutFar = 4.953, kEmptyHome = 5.766;
inline constexpr int kSecondFromMs = 8219, kSecondToMs = 9547;

}  // namespace sg553rows
