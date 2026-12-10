// The G36C's rows (Weapons/G36C/G36C: Comrades' street, the police's drops; lane-streetguns-1209, docs/research/street-guns.md), in one place:
// skin.cpp draws and works the gun by them (its kHeldKinds, HeldMagBones, handmag::Gun, kHeldParts and kHeldEyes rows), and tools/g36ctest.cpp holds
// these very rows to the gun's own mesh, its recordings, its zoomed scan and its data, so an edit here is an edit the test sees.
//
// MEASURED IN THE GAME ON 2026-12-09 (Comrades' first checkpoint, nobody in the headset, the gun swapped in for the AS Val in Dima's hands: the main
// session's recordings build\survey\G36C_partial.bin, a tactical reload after 7 rounds, and G36C_empty.bin, fired dry, reloaded, then a second, tactical
// reload; and its zoomed scan build\survey\G36C_zoom2.txt, 11:54, the game's FOV 40): the game's own hands on it in Dima's arms (his gloves 9684/6759:
// the palms at rest, the magazine rocked out and a fresh one rocked in, the left hand on the folding charging handle), its first round's kick and its
// held fire, its counts, the game's zoomed eye on it. Its draws and its mesh from the game's own files (tools\gamesounds.cpp --mesh
// weapons/g36c/g36c_1p_mesh, written into build\gamemesh\; the "skeleton" lines name each palette entry), its blueprint (gamesounds --dump
// weapons/g36c/: its firing data, its shell effect, its gun sway) and its reload waves (gamesounds --wav g36c_reload).
//
// The game's own by default till its runbook passes (kOnByDefault below, false: with no "g36c" line in weapon.txt the game's own G36C, drawn flat at
// the view, as before this work; "g36c 1" gives the mod's, "g36c 0" the game's own again). The review of 2026-12-09: nothing of it had run in the game,
// and a default on would have put it in every player's hands in a build cut before its runbook (docs/research/street-guns.md 1.2).
//
// Places are on the gun's frame bone (palette entry 0, the skeleton's Wep_Root: receiver, carry handle, stock, grip, barrel): x to its left, y up, z to
// the muzzle, metres. The colour draw's palette (21105/0, vertices 48 bytes): 0 the frame, 1 the trigger (Wep_Trigger), 2 the charging handle (a handle
// that folds along the receiver's top under the carry handle and swings out to the gun's LEFT on a hinge, its bone riding the bolt carrier), 3 the bolt
// carrier (seen in the port), 4 the magazine (Wep_Mag). The depth pass (21525/21525, vertices 16 bytes) has the same five in the same order, then 5 the
// rounds (Wep_Mag_Ammo). The rounds are a draw of their own, 312/21213, on their own palette's bone 0; the irons' dots another, 108/21105 (on its own
// palette's bone 0, the frame's place). One buffer: 86100 index bytes (21105 + 108 + 312 of colour, then 21525 of depth), 456384 vertex bytes
// (shaperecipes.h's row). No other held row has 21105 or 21525.

#pragma once

#include <cstddef>

#include "handmag.h"
#include "handpose.h"

// Its fitted hands (tools/magfit.cpp at the glove's own width with its fingers whole, the left-hand lane's rule), included here, not through magposes.h
// (lane-magbase-1209's file): once that lane lands they may move there, and must then leave here.
namespace magposes {
#include "magposes/g36c.h"
#include "magposes/g36c_lever.h"
}  // namespace magposes

namespace g36crows {

// Whose G36C it is with no "g36c" line in weapon.txt: true the mod's ("g36c 0" gives the game's own back), false the game's ("g36c 1" gives the mod's).
// The ONE place it is set (as asvalrows::kOnByDefault, the AS Val's review of 2026-12-09): skin.cpp's g_g36c starts from it, its reset with no
// weapon.txt goes back to it, a read with no "g36c" line takes it, and its change line says "the default" by it (tools/g36ctest.cpp S1 holds all four
// to it and fails on any of them written as a bare true, false, 1 or 0). False till its runbook's steps pass in the game (docs/research/street-guns.md
// 7): its L steps and the street pickups, the films in both eyes of its hold, its magazine rocked out and in, and its handle swung out with the bolt
// carrier drawn back with it (DrawHeldPart's lever block, which no offline test runs); then true, in this one line. A release made before then is built
// with it false (the owner's own build may carry it true meanwhile, or his weapon.txt "g36c 1").
inline constexpr bool kOnByDefault = false;

// Its draws (index count, start) and their bones.
inline constexpr unsigned kBody = 21105, kBodyStart = 0, kDepth = 21525;
inline constexpr unsigned kRoundsCount = 312, kRoundsStart = 21213;
inline constexpr unsigned kDotsCount = 108, kDotsStart = 21105;
inline constexpr unsigned kIndexBytes = 86100, kVertexBytes = 456384;
inline constexpr int kFrameBone = 0, kTriggerBone = 1, kHandleBone = 2, kCarrierBone = 3, kMagBone = 4, kDepthRounds = 5;
// The skeleton's bones at rest on the frame (MEASURED: the recordings' still frames, every bone the same in both to 0.1 mm and 0.01 degrees): every one
// unturned, only moved. g36ctest --rest writes them into the dumps' palettes.
inline constexpr float kTriggerRest[3] = {0.0f, 0.047430f, 0.161812f};
inline constexpr float kHandleRest[3] = {0.0f, -0.083949f, 0.310054f};
inline constexpr float kCarrierRest[3] = {0.0f, -0.012816f, 0.078462f};
inline constexpr float kMagRest[3] = {0.0f, 0.114360f, 0.337458f};
inline constexpr float kRoundsRest[3] = {0.0f, 0.114360f, 0.337458f};

// Its row in ClearRifleSpread's table (its own GunSwayData, the blueprint's #4: standing base 2 to 7, moving 2.5, jumping 7, sprinting 3, both vaults
// 2.5, 0.1 a shot each; its recoil 10, 0.28 a shot, -0.3 to 0.3 sideways, 10, 18; zoomed 0.4 to 3 and 0.8 to 3; crouched 1.5 and 2; prone 1 and 1.5:
// tools/recoil/stances.tsv), its collision shape's name (shaperecipes.h) and its bullets' speed (its ShotConfigData's InitialSpeed: 500 m/s, the
// G3A3's too, which IsBulletSpeed already has: bulletspeed.h). 31 rounds as the game counts them (30 and one).
inline constexpr size_t kSpreadRow = 24;  // after the MP7's (23): skin.cpp's street chain asserts it is mp7rows::kSpreadRow + 1
inline constexpr const char* kShape = "g36c";
inline constexpr float kSpeed = 500.0f;

// Its sights: its irons' line (the carry handle's: its rear sight's dot pair middle (0.0001 0.1054) at z 0.2942, its front post's dot (0.0001 0.1057) at
// z 0.5688, the dots' draw 108/21105: rising 0.06 degrees, so up -0.06, right 0), at the muzzle's distance: where its bullets start. MEASURED as the
// game's zoomed eye (G36C_zoom2.txt, its frame's bone: the eye (0 0.106 0.101), forward (0.0017 -0.0001 1), FOV 40): on the dots' line within 0.6 mm
// at the rear dots and 0.7 mm at the front (1.5 wanted: g36ctest M3), so kEyeMeasured and its kHeldEyes row. kRearZ: the first of the gun within 1 cm
// of the line forward of the eye, the carry handle's rear (its mesh).
inline constexpr float kUp = -0.06f;
inline constexpr float kRight = 0.0f;
inline constexpr float kSights[3] = {0.0001f, 0.1059f, 0.7314f};
inline constexpr float kRearDotZ = 0.2942f, kFrontDotZ = 0.5688f;
inline constexpr bool kEyeMeasured = true;
inline constexpr float kEyeZ = 0.101f, kRearZ = 0.261f;
inline constexpr float kScanEye[3] = {0.0f, 0.106f, 0.101f}, kScanForward[3] = {0.0017f, -0.0001f, 1.0f};  // (G36C_zoom2.txt's bone 0 line, as read)
// Its muzzle: the flash hider's front (the mesh: the frame's furthest vertices, z 0.7314, its last centimetre's middle (0.0001 0.0320)). Its data's 1p
// flash (fx_muzz_generic_rifle_1p at (0 0.0324 0.6946), 3.7 cm inside it, at the flash hider's root: the mesh's front and the data's flash behind it, as
// the SG 553's).
inline constexpr float kMuzzle[3] = {0.0001f, 0.0320f, 0.7314f};
inline constexpr float kDataFlash[3] = {0.0f, 0.0324f, 0.6946f};
// Its ejection port: its 1p shell effect's place (fx_shellejection_m at (-0.0127 0.0256 0.4105), unturned, turned 9 degrees about y zoomed:
// UseZoomRotation), on the receiver's right.
inline constexpr float kPort[3] = {-0.0127f, 0.0256f, 0.4105f};
inline constexpr float kPortTurn[3] = {0.0f, 0.0f, 0.0f};
inline constexpr float kPortZoomTurn[3] = {0.0f, 9.0f, 0.0f};

// MEASURED: where the game's palms rest on it, on its frame: Dima's gloves (9684/6759) right hand's root 122 (its entry 7) and left palm 50 (its entry
// 4), the Marines' gloves' entries 37 and 1 (dimaarms.h), with skin.cpp's palm points, the median of the still frames before the first shot in both
// recordings (spread 0.1 mm; g36ctest R1). The hands take the gun by them at once (HeldKind::palmsLearned false).
inline constexpr bool kPalmsMeasured = true;
inline constexpr float kRightPalm[3] = {-0.0331f, -0.0791f, 0.2139f}, kLeftPalm[3] = {0.0054f, -0.0299f, 0.5380f};

// MEASURED: its kick (tools/recoil/kick.tsv's row, recoilguns.h written from it): the first round on its frame against the frame before the count first
// drops, cut at the second round's count (G36C_partial.bin: 78 ms on): 1.78 cm back at 62 ms, 1.88 degrees up at 62 ms; held fire 2.58 cm back on
// average over the 31 rounds of G36C_empty.bin (its own first round 1.78 cm at 47 ms, 1.96 degrees at 47 ms). Its climb, sideways and spring the
// camera's from its data, as every recorded gun's.
inline constexpr bool kKickMeasured = true;
inline constexpr float kKickBackCm = 1.78f, kKickRiseDeg = 1.88f, kHeldBackCm = 2.58f;
inline constexpr int kKickBackMs = 62, kKickRiseMs = 62;

// Its magazine (the body's bone 4, Wep_Mag; 30 rounds of 5.56 in a see-through polymer box with its own clips: polymer to magsound.h) seated, on the
// frame: 19.2 cm tall over all (its top lips y 0.0215 over z 0.3846 to 0.4331 inside the receiver, its bottom -0.170), the receiver's underside round its
// well at -0.040, curved forward (its back edge at the underside z 0.3857, at its middle 0.3944, near its bottom 0.4106), 3.4 cm across (x -0.0167 to
// 0.0171). In its own vertices' space (its rest not applied), as HeldMagBones::boxMin and boxMax keep it.
inline constexpr float kBoxMin[3] = {-0.0167f, -0.2839f, 0.0428f}, kBoxMax[3] = {0.0171f, -0.0928f, 0.1444f};
// Its top's middle (its lips'); where the hand takes it (the middle of what hangs under the receiver, magfit's "middle below the well": y -0.105, z
// 0.433); its release, the paddle behind the well (the mesh: its front face behind the magazine's back edge, y -0.030 to -0.070); its front hook, what it
// rocks about (MEASURED: the fixed point in y and z of its own reloads' rock home, least squares, G36C_partial 5.625 to 5.704 s and G36C_empty 5.593
// to 5.703; the mesh's top front corner (0.0119 0.0163 0.4331) 4.9 cm above it: the G36's magazine hooks at its front face below the lips, where the well's
// front catch takes it); its mouth: none (its own reloads hook the fresh one AT its seat's height: Rock about the hook by 22.44 degrees puts it within
// 0.2 mm of the recorded place, G36C_empty 5.515 s); the well's lowest lip round it -0.040.
inline constexpr float kTop[3] = {0.0001f, 0.0215f, 0.409f};
inline constexpr float kGrab[3] = {0.0001f, -0.105f, 0.433f};
inline constexpr float kRelease[3] = {0.0001f, -0.050f, 0.374f};
inline constexpr float kHook[3] = {0.0001f, -0.0239f, 0.4607f};
inline constexpr float kMouth = 0.0f;
inline constexpr float kLowestLip = -0.040f;
// Its back edge, {y, z} at the receiver's underside, its middle and near its bottom (what a fresh one's knocks against, the Afghan flick: noKnock
// false), and the bottom of the magazine's back (for the base grip of lane-magbase-1209: the magazine held by its base in the fist).
inline constexpr float kBack[3][2] = {{-0.040f, 0.3857f}, {-0.105f, 0.3944f}, {-0.160f, 0.4106f}};
inline constexpr float kBase[3] = {0.0001f, -0.160f, 0.4106f};
// How the game's own reloads move it (MEASURED, its recordings): the paddle pressed (the magazine drops 2 mm at 4.438 s), the old one rocked forward off
// its hook by 7 degrees and drawn down 7 cm by 4.563 s, then away to the left (29.1 cm from its seat at 4.985); a fresh one brought in turned 22.44
// degrees, bottom forward, hooked at its seat (5.547 s; 5.515 in the empty reload), rocked home (seated 5.704 s, the count 31 at 5.594; 5.703 in the
// empty reload, the count 30 at 6.172: no round chambered by the count's rule till the handle's pulled; 31 after the second, tactical reload at 9.359).
inline constexpr float kRockInDegrees = 22.4f;
inline constexpr double kOutFrom = 4.516, kOutFar = 4.985, kHookedFrom = 5.547, kInHome = 5.704;  // G36C_partial.bin's ms / 1000

// Its charging handle (the handle bone: folded along the receiver's top under the carry handle, its tip forward at (0.0001 0.0619 0.5409), its hinge at
// z 0.5008 (x 0) with the bolt home). MEASURED, the game's own empty reload (G36C_empty.bin): the last round at 3.922 s, the carrier and the handle 93.8
// mm back from 4.078 (the game's own look of its empty reload), the handle swung out to the gun's LEFT 90 degrees about its hinge (y, at z 0.4070 with
// the carrier back: 0.5008 at rest) 6.078 to 6.203 s, drawn on to 105 mm back by 6.453, let go: the bolt home at 6.531, the handle swinging home
// folded by 7.125 (bouncing about its hinge). Firing moves the handle and the carrier itself (the game's own bones, 9.2 to 9.3 cm a round): no kick of
// its lever. No bolt catch: run dry, the mod holds no bolt back (hands.cpp: "Run dry: no bolt held back"); its own empty reload racks the handle after
// every empty magazine (the real G36's release in the trigger guard is the owner's call, not built). The 2 cm flick of the handle in its tactical reloads
// (5.891 to 6.235 s, 9.656 to 10.015) is cosmetic: not reproduced.
inline constexpr float kHandleTip[3] = {0.0001f, 0.0619f, 0.5409f};
inline constexpr float kHandleTravel = 0.105f;
inline constexpr float kHandleSwing = 1.5707963f;  // +90 degrees about y: its tip to x +0.040, the gun's left
inline constexpr float kHandlePivot[2] = {0.0f, 0.5008f};
inline constexpr double kDryAt = 3.922, kHeldBackFrom = 4.078, kSwingFrom = 6.078, kSwingTo = 6.203, kPullTo = 6.453, kLetGo = 6.531,
                        kFolded = 7.125;  // G36C_empty.bin's ms / 1000

// Its magazine and handle by hand (handmag.h), every place above: no magazine button (X does the game's own reload, held: out by hand), so the
// rocked block: the hand takes it and rocks it off its hook, a fresh one from the belly is drawn to its seat turned 22.4 degrees and rocked home about
// the hook, or a fresh one's back edge knocks the old one's paddle and the old one flies out (the Afghan flick: noKnock false, the owner's check); no bolt
// catch; the handle on top taken by either free hand: it swings out to the left as it's taken (leverSwing about leverPivot), is drawn back 10.5 cm and
// let go, the carrier drawn back with it (skin.cpp's HeldMagBones::leverAlso). Its hands FITTED (tools/magfit.cpp at width 1 with the fingers whole,
// given the Marines' gloves' records by tools/dimagloves.cpp): on the handle its own empty reload's hand (vanilla, G36C_empty_gloves.bin 6.187 to 6.500,
// steadiest at 6.234: the handle swung out and drawn back); on the magazine the SG 553's fitted grip moved onto this magazine's middle and turned to its
// lean (magfit gripfrom build/fits/sg553.h.start: the palm 5.0 mm off it, the fingers within 1.5 mm, the index 6.0, the little 5.0), as the game's own
// hand on the seated one (vanilla, G36C_partial_gloves.bin 4.375 to 4.500) sinks the fingers 11.5 mm into this magazine and magfit's grip finds no place
// for it (its thumb lies behind the magazine's back, x 0.008: every place on the wrong side). No hand from below on the handle (leverUnderHold none):
// handmag swings no handle a hand takes from below, and the folded handle lies under the carry handle, so every take is the game's own hold.
inline constexpr handmag::Gun kMag{.top = {kTop[0], kTop[1], kTop[2]}, .grab = {kGrab[0], kGrab[1], kGrab[2]}, .paddle = {kRelease[0], kRelease[1], kRelease[2]},
                                   .hook = {kHook[0], kHook[1], kHook[2]}, .mouth = kMouth, .lever = {kHandleTip[0], kHandleTip[1], kHandleTip[2]},
                                   .leverTravel = kHandleTravel, .rockIn = kRockInDegrees * 3.14159265f / 180.0f, .handOffset = {0.0f, 0.0f, 0.0f},
                                   .hold = magposes::kG36cHold, .fingers = magposes::kG36cFingers, .button = false, .noKnock = false,
                                   .back = {{kBack[0][0], kBack[0][1]}, {kBack[1][0], kBack[1][1]}, {kBack[2][0], kBack[2][1]}},
                                   .leverHold = magposes::kG36cLeverHold, .leverFingers = magposes::kG36cLeverFingers, .boltCatch = false,
                                   .leverSwing = kHandleSwing, .leverPivot = {kHandlePivot[0], kHandlePivot[1]}, .kickLever = 0.0f};
// Its reload's hands are fitted (the handle's from its own recorded reload, the magazine's the SG 553's grip on this magazine): the magazine, the handle
// and the fresh one by hand are in play for every player (HeldKind::reloadUnfitted false). Never true without the fitted holds: skin.cpp's
// UnfittedRowsRefused refuses any magazine without one whatever this says.
inline constexpr bool kReloadMeasured = true;
inline constexpr const char* kReloadDoc = "docs/research/street-guns.md, the G36C";  // (HeldMagBones::reloadDoc: the note a refused reload's line names)
static_assert(kReloadMeasured == (kMag.hold != nullptr && kMag.fingers != nullptr && kMag.leverHold != nullptr && kMag.leverFingers != nullptr),
              "the G36C's reload measured exactly when its hands are its fitted holds (tools/magfit.cpp on G36C_empty's handle, gripfrom on its magazine)");
static_assert(kMag.leverUnderHold == nullptr && !kMag.boltCatch && !kMag.button && !kMag.noKnock && kMag.way == nullptr,
              "the G36C: no hand from below on its handle, no bolt catch, no button, the flick on, no way: a rocked magazine");

// Its reloads, by its own waves (gamesounds --wav g36c_reload: g36c/g36c_reload_short_wave and _long_wave; 10 ms levels, not heard). Its long reload
// (3.200 s, from empty), against its recording's bones (G36C_empty.bin, the wave's 0 at 3.90 s: the bolt home at 6.531 is the wave's loudest at 2.67,
// the handle's last 11 mm to its stop at 6.33 to 6.45 its knock at 2.44): a touch at 0.25 (-28 dB), the paddle and the magazine rocked off and drawn out
// 0.42 to 0.58 (-16 dB at 0.52), a rattle 0.94 to 1.07 (the fresh one brought), its hook and push 1.42 to 1.62 (-10 dB at 1.61), the seat at 1.68 (-16),
// the handle drawn to its stop 2.37 to 2.56 (-18 dB at 2.44), the bolt home 2.63 to 2.84 (-9 dB at 2.67, the wave's loudest), the handle folded 3.01
// to 3.05 (-42). Its short reload (2.552 s) has the magazine's alone.
inline constexpr double kShortWave = 2.552, kLongWave = 3.200;
inline constexpr double kReloadStart = 3.90;                         // G36C_empty.bin: the wave's 0 in its recording's time
inline constexpr double kMagOutFrom = 0.415, kMagOutTo = 0.595;      // the paddle, the magazine rocked off and drawn out
inline constexpr double kMagInFrom = 1.585, kMagInTo = 1.705;        // the fresh one's last push and its seat (its hook at 1.42 left out)
inline constexpr double kLeverFrom = 2.365, kLeverTo = 2.565;        // the handle drawn to its stop
inline constexpr double kBoltFrom = 2.625, kBoltTo = 2.855;          // let go: the bolt home
// The empty recording's own moments (G36C_empty.bin's ms / 1000): the old one off, furthest, the fresh one hooked (the wave's loudest click of the
// magazine's, 1.61: the rock home after it is quiet) and home; its second, tactical reload's window.
inline constexpr double kEmptyOutFrom = 4.297, kEmptyOutFar = 4.906, kEmptyHooked = 5.515, kEmptyHome = 5.703;
inline constexpr int kSecondFromMs = 8187, kSecondToMs = 10015;

}  // namespace g36crows
