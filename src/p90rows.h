// The P90's rows (Weapons/P90/P90: Comrades' street, the police's drops; lane-streetguns-1209, docs/research/street-guns.md), in one place: skin.cpp
// draws and works the gun by them (its kHeldKinds, HeldMagBones, handmag::Gun, kHeldParts and kHeldEyes rows), and tools/p90test.cpp holds these very
// rows to the gun's own mesh, its recordings, its zoomed scan and its data, so an edit here is an edit the test sees.
//
// MEASURED IN THE GAME ON 2026-12-09 (Comrades' first checkpoint, nobody in the headset, the gun swapped in for the AS Val in Dima's hands: the main
// session's recordings build\survey\P90_partial.bin, a burst then a tactical reload, and P90_empty.bin, fired dry, reloaded, then a second, tactical
// reload; and its zoomed scan build\survey\P90_zoom.txt, 08:05, the game's FOV 40): the game's own hands on it in Dima's arms (his gloves 9684/6759: the
// palms at rest, the magazine lifted off the top and a fresh one laid on and slid home, the left hand on the cocking knobs), its first round's kick and
// its held fire, its counts, the game's zoomed eye on it. Its draws and its mesh from the game's own files (tools\gamesounds.cpp --mesh
// weapons/p90/p90_1p_mesh, and its irons' general_back_sight_1p_mesh and general_front_sight_1p_mesh, written into build\gamemesh\; the "skeleton" lines
// name each palette entry), its blueprint (gamesounds --dump weapons/p90/: its firing data, its shell effect, its gun sway) and its reload waves
// (gamesounds --wav p90_reload).
//
// The game's own by default till its runbook passes (kOnByDefault below, false: with no "p90" line in weapon.txt the game's own P90, drawn flat at the
// view, as before this work; "p90 1" gives the mod's, "p90 0" the game's own again). The review of 2026-12-09: nothing of it had run in the game, and a
// default on would have put it in every player's hands in a build cut before its runbook (docs/research/street-guns.md 1.2).
//
// Places are on the gun's frame bone (palette entry 3, the skeleton's Wep_Root: the whole bullpup shell, grip and thumbhole, barrel): x to its left, y
// up, z to the muzzle, metres. The colour draw's palette (16398/0, vertices 48 bytes): 0 the magazine (Wep_Mag: the 50-round box along the top, its rounds
// part of it, no draw of their own), 1 the cocking knobs (a slide with a knob out of each side, ahead of the thumbhole), 2 the trigger, 3 the frame. The
// depth pass (16398/16398, vertices 16 bytes) has the same four in the same order. One buffer: 65592 index bytes (16398 of colour, then 16398 of depth),
// 330976 vertex bytes (shaperecipes.h's row). Its irons are draws of the shared sights (Weapons/Common: the back sight 3198/0, its two dots 48/3198, its
// depth pass 3246/3246; the front sight 576/0, its dot 24/576, its depth pass 600/600), drawn when the kit carries no optic of another's (NoOptics: the
// runbook's L step). No other held row has 16398.

#pragma once

#include <cstddef>

#include "handmag.h"
#include "handpose.h"

// Its fitted hands and its magazine's way (tools/magfit.cpp at the glove's own width with its fingers whole, the left-hand lane's rule; tools/boxway.cpp),
// included here, not through magposes.h (lane-magbase-1209's file): once that lane lands they may move there, and must then leave here.
namespace magposes {
#include "magposes/p90.h"
#include "magposes/p90_lever.h"
#include "magposes/p90_way.h"
}  // namespace magposes

namespace p90rows {

// Whose P90 it is with no "p90" line in weapon.txt: true the mod's ("p90 0" gives the game's own back), false the game's ("p90 1" gives the mod's). The
// ONE place it is set (as asvalrows::kOnByDefault, the AS Val's review of 2026-12-09): skin.cpp's g_p90 starts from it, its reset with no weapon.txt
// goes back to it, a read with no "p90" line takes it, and its change line says "the default" by it (tools/p90test.cpp S1 holds all four to it and
// fails on any of them written as a bare true, false, 1 or 0). False till its runbook's steps pass in the game (docs/research/street-guns.md 7): the
// NoOptics step (its irons' six draws, never seen drawn yet, unzoomed on the held gun in both eyes, and the zoomed eye with them, Z1's look) and the
// street pickups (L), the L steps' films in both eyes of its hold, its magazine off its top and on along its way, and its knobs; then true, in this one
// line. A release made before then is built with it false (the owner's own build may carry it true meanwhile, or his weapon.txt "p90 1").
inline constexpr bool kOnByDefault = false;

// Its draws (index count, start) and their bones.
inline constexpr unsigned kBody = 16398, kBodyStart = 0, kDepth = 16398;
inline constexpr unsigned kIndexBytes = 65592, kVertexBytes = 330976;
inline constexpr int kMagBone = 0, kKnobsBone = 1, kTriggerBone = 2, kFrameBone = 3;
// The skeleton's bones at rest on the frame (MEASURED: the recordings' still frames, every bone the same in both to 0.1 mm and 0.01 degrees): the
// magazine turned 5.97 degrees about x (its front up: the rows of its turn below), the knobs and the trigger only moved. p90test --rest writes them into
// the dumps' palettes.
inline constexpr float kMagRest[3] = {0.0f, 0.132856f, 0.262159f};
inline constexpr float kMagTurn[3][3] = {{1.0f, 0.0f, 0.0f}, {0.0f, 0.994569f, 0.104077f}, {0.0f, -0.104077f, 0.994569f}};
inline constexpr float kKnobsRest[3] = {0.0f, -0.068335f, 0.075404f};
inline constexpr float kTriggerRest[3] = {0.0f, 0.055341f, 0.248529f};

// Its irons: the shared sights' draws (buffers of their own, rigid on their palettes' bone 0 at the frame's own place: the back sight's two dots at
// z 0.3611, its body from z 0.3528; the front sight's dot at z 0.4825). Drawn with the gun as its other parts are (kHeldParts); no magnified sight row
// (kHeldSights' cap of 10 stays as it is).
inline constexpr unsigned kBackSightCount = 3198, kBackSightStart = 0, kBackDotsCount = 48, kBackDotsStart = 3198, kBackSightDepth = 3246;
inline constexpr unsigned kFrontSightCount = 576, kFrontSightStart = 0, kFrontDotCount = 24, kFrontDotStart = 576, kFrontSightDepth = 600;

// Its row in ClearRifleSpread's table (its own GunSwayData, the blueprint's #4: standing base 1 to 7, moving 1.5, jumping 7, sprinting 3, both vaults
// 2.5, 0.06 a shot each; its recoil 10, 0.18 a shot, -0.4 to 0.4 sideways, 10, 20; zoomed 0.5 to 3 both; crouched 1 and 1.25; prone 1 and 1.25:
// tools/recoil/stances.tsv), its collision shape's name (shaperecipes.h) and its bullets' speed (its ShotConfigData's InitialSpeed: 420 m/s, the
// SCAR-H's too: never added to IsBulletSpeed for every gun (the SCAR-H stays as on main), accepted only while this row is the gun in hand, shotplace.h's
// kP90Speed). 51 rounds as the game counts them (50 and one).
inline constexpr size_t kSpreadRow = 25;  // after the G36C's (24): skin.cpp's street chain asserts it is g36crows::kSpreadRow + 1
inline constexpr const char* kShape = "p90";
inline constexpr float kSpeed = 420.0f;

// Its sights: its irons' line (the shared back sight's two dots, x -0.0031 and 0.0031 at y 0.1116, z 0.3611, their middle (0 0.1116); the front sight's
// dot (0 0.1099) at z 0.4825: falling 0.80 degrees, so up 0.80, right 0), at the muzzle's distance: where its bullets start. MEASURED as the game's
// zoomed eye (P90_zoom.txt, its frame's bone 3: the eye (0 0.113 0.204), forward (-0.0017 -0.0080 1), FOV 40): its own line passes the rear dots 0.3 mm
// and the front dot 0.9 mm from them, the eye 0.8 mm under the dots' line at its own z (1.5 wanted: p90test M3), so kEyeMeasured and its kHeldEyes row.
// The scan was taken with the AS Val's unlock carried (no irons drawn: the runbook's Z1 looks again with NoOptics): the eye's own line falls 0.46 degrees,
// the dots' 0.80; the dots are what the player lines up, so up is theirs. kRearZ: where the surface of the gun and its irons (at its blueprint's sockets)
// first comes within 1 cm of the line going forward from the eye: the back sight's, 2.7 mm ahead of its rear face (p90test M3; its frame's top lies
// 2.4 cm under the line).
inline constexpr float kUp = 0.80f;
inline constexpr float kRight = 0.0f;
inline constexpr float kSights[3] = {0.0f, 0.1088f, 0.5591f};
inline constexpr float kRearDotZ = 0.3611f, kFrontDotZ = 0.4825f, kRearDotX = 0.0031f;
inline constexpr bool kEyeMeasured = true;
inline constexpr float kEyeZ = 0.204f, kRearZ = 0.3555f;
inline constexpr float kScanEye[3] = {0.0f, 0.113f, 0.204f}, kScanForward[3] = {-0.0017f, -0.0080f, 1.0f};  // (P90_zoom.txt's bone 3 line, as read)
// Its muzzle: the barrel's front (the mesh: the frame's furthest vertices, z 0.5591, its last centimetre's middle (0 0.0152)). Its data's 1p flash
// (fx_muzz_generic_smg_1p at (0 0.015 0.52), 3.9 cm inside it).
inline constexpr float kMuzzle[3] = {0.0f, 0.0152f, 0.5591f};
inline constexpr float kDataFlash[3] = {0.0f, 0.015f, 0.52f};
// Its ejection port: its 1p shell effect's place (fx_shellejection_46mm at (0 -0.05 0.2), turned (0 -15 90): down through the bottom behind the grip,
// as the real P90 throws them; not turned again zoomed: UseZoomRotation false).
inline constexpr float kPort[3] = {0.0f, -0.05f, 0.2f};
inline constexpr float kPortTurn[3] = {0.0f, -15.0f, 90.0f};
inline constexpr float kPortZoomTurn[3] = {0.0f, -15.0f, 90.0f};

// MEASURED: where the game's palms rest on it, on its frame: Dima's gloves (9684/6759) right hand's root 122 (its entry 7) and left palm 50 (its entry
// 4), the Marines' gloves' entries 37 and 1 (dimaarms.h), with skin.cpp's palm points, the median of the still frames before the first shot in both
// recordings (spread 0.1 mm; p90test R1): the right on its grip, the left in front of the thumbhole. The hands take the gun by them at once
// (HeldKind::palmsLearned false).
inline constexpr bool kPalmsMeasured = true;
inline constexpr float kRightPalm[3] = {-0.0512f, -0.0925f, 0.2905f}, kLeftPalm[3] = {0.0097f, -0.0706f, 0.4683f};

// MEASURED: its kick (tools/recoil/kick.tsv's row, recoilguns.h written from it): the first round on its frame against the frame before the count first
// drops, cut at the second round's count (P90_partial.bin: 62 ms on): 1.81 cm back at 47 ms, 1.78 degrees up at 47 ms; held fire 2.36 cm back on
// average over the 51 rounds of P90_empty.bin (its own first round 1.81 cm at 47 ms, 1.92 degrees at 47 ms). Its climb, sideways and spring the
// camera's from its data, as every recorded gun's.
inline constexpr bool kKickMeasured = true;
inline constexpr float kKickBackCm = 1.81f, kKickRiseDeg = 1.78f, kHeldBackCm = 2.36f;
inline constexpr int kKickBackMs = 47, kKickRiseMs = 47;

// Its magazine (the body's bone 0, Wep_Mag; 50 rounds of 5.7x28 in a see-through polymer box along the gun's top, the rounds turned across it: polymer to
// magsound.h) seated, on the frame: 27.3 cm long (z 0.2062 to 0.4794), 5.4 cm across (x -0.0272 to 0.0272), 3.2 cm tall (y 0.0248 to 0.0567), turned
// 5.97 degrees (its front up). In its own vertices' space (its rest not applied), as HeldMagBones::boxMin and boxMax keep it.
inline constexpr float kBoxMin[3] = {-0.0272f, -0.1298f, -0.0665f}, kBoxMax[3] = {0.0272f, -0.0755f, 0.2078f};
// Where the hand takes it: the game's own left palm laid on its top's rear before it lifts it, out over its left edge (P90_partial.bin 4.844 to 4.985 s:
// the palm's middle, boxway's grab point, the way's lengths its path's), to its mirror over the right edge (kGrabTo): a wide box (handmag::Gun::wide, the
// M249's and the PKP's rule), taken anywhere across its top. So its middle (handmag::PartMiddle) is the gun's middle and the right's own place and hold are
// the left's mirrored onto the magazine's right edge; and each hand's pull is followed along its own place's path, as the box yaws 27 degrees coming off
// (with grab on the gun's middle and not wide, the left's pull was followed along the middle's path, 3.5 cm from its hand: it came free 2.6 cm late,
// p90test B1; with grab the palm's and not wide, the right's hold was the left's mirrored about the palm itself, the back of the hand to the magazine).
// Its middle (boxway's); its underside's middle (handmag::Gun::top, what lies on the receiver: the magnet's mark, its way's first place on); its front, the
// underside's front edge; its catch behind it (DERIVED, unused: no button, nothing knocks it off the top).
inline constexpr float kGrab[3] = {0.0353f, 0.0816f, 0.2826f};
inline constexpr float kGrabTo = -kGrab[0];
inline constexpr float kMiddle[3] = {0.0f, 0.0408f, 0.3428f};
inline constexpr float kTop[3] = {0.0f, 0.0248f, 0.3428f};
inline constexpr float kHook[3] = {0.0f, 0.0248f, 0.4794f};
inline constexpr float kRelease[3] = {0.0f, 0.0567f, 0.2062f};
inline constexpr float kBack[3][2] = {{0.0567f, 0.2062f}, {0.0408f, 0.2062f}, {0.0248f, 0.2062f}};  // (its rear end: unused, noKnock)

// How the game's own reloads move it (MEASURED, its recordings; the tactical one, P90_partial.bin): the left palm laid on its top's rear 4.844 to 4.985 s,
// the rear lifted from 5.000 (4 cm up by 5.078, turned 18 degrees), slid back off the receiver (13 cm back by 5.219, turned 33), then away (54.3 cm from
// its seat at 5.532); the fresh one laid on 12 cm behind its seat at 5.969 (1.7 cm up, turned 4.9 degrees), slid forward to 2.7 cm above its seat by
// 6.141 and pressed down home at 6.282 (the count 51 at 6.297). The empty reload (P90_empty.bin) likewise from 5.625 to 6.922 (home), the second,
// tactical one 8.656 to 9.937. Its way (src/magposes/p90_way.h, tools/boxway.cpp on P90_partial.bin from 5.000 to 5.219, its slide off, and on from
// 5.969 to 6.282): free once its grab point has come 16 cm along it (the design's: its rear then 2.4 cm above its seat and 12.9 cm back, off the
// receiver's front catch).
inline constexpr double kOutFrom = 5.000, kOutFar = 5.532, kInFrom = 5.969, kInHome = 6.282;  // P90_partial.bin's ms / 1000
inline constexpr handmag::BoxWay kWay{magposes::kP90WayOff, static_cast<int>(std::size(magposes::kP90WayOff)), magposes::kP90WayFree,
                                      magposes::kP90WayOn, static_cast<int>(std::size(magposes::kP90WayOn))};

// Its cocking knobs (the knobs bone: a slide along the gun's sides ahead of the thumbhole, a knob out of each side: the left's grip kLeftKnob, the right's
// its mirror, 4.2 cm apart). The module's lever kKnob is their middle, on the gun's middle line, so either hand's fitted hold is on its own side's knob
// (handmag's LeverHoldFor mirrors a lever on the middle for the right: the left's fitted hold onto the right knob; off the middle, at the left knob's own
// x, the right would get a fist closing on the left knob, across the gun); the left's fitted hand's middle 7.9 cm from it, inside the grip's 10 cm reach and
// nearer than the front grip (11.1 cm). MEASURED: the game's own
// empty reload (P90_empty.bin) creeps them 14 mm forward with the fresh magazine (5.906 to 6.906 s) and back home by 7.437, then draws them straight
// back 10.12 cm (z, x and y within 0.01 mm, never turned) by 7.562, holds them till 7.656 and lets go: home by 7.781. Racked after every empty
// magazine, no bolt catch (still at rest through the dry fire); firing never moves them: no kick of its lever. The game's count after its empty reload is
// 50 (no round chambered by its count's rule: 51 again after a tactical reload, 9.937 s).
inline constexpr float kKnob[3] = {0.0f, 0.0075f, 0.4801f};
inline constexpr float kLeftKnob[3] = {0.0210f, 0.0075f, 0.4801f};  // (the mesh's: the left knob's front part, x 0.0155 to 0.0265, z 0.4726 to 0.4875; p90test M2)
inline constexpr float kKnobTravel = 0.101f;
inline constexpr double kCreepFrom = 5.906, kPullFrom = 7.437, kPullTo = 7.562, kLetGo = 7.656, kHome = 7.781;  // P90_empty.bin's ms / 1000

// Its magazine and knobs by hand (handmag.h), every place above: no magazine button (X does the game's own reload, held), so the hand takes it off the
// top along its own reload's way (lifted at the rear, slid back off) and lays a fresh one on along its way in; nothing knocks it off the top (noKnock);
// the knobs drawn straight back by either free hand, no bolt catch. Its hands FITTED from its own recordings (tools/magfit.cpp at width 1 with the
// fingers whole, given the Marines' gloves' records by tools/dimagloves.cpp): on the magazine its tactical reload's hand pressing the fresh one home
// (vanilla, P90_partial_gloves.bin 5.969 to 6.282, steadiest at 6.188: on the magazine as the hand that lifted the old one, palm 8.1 mm off it), on the
// knob its empty reload's (vanilla, P90_empty_gloves.bin 7.453 to 7.734, steadiest at 7.656). No hand from below on the knob (leverUnderHold none:
// magfit under at the knob sinks the middle and ring fingers 11 mm into the thumbhole's guard under it), so every take is the game's own hold.
// mouth: its way's free (unused by a way).
inline constexpr handmag::Gun kMag{.top = {kTop[0], kTop[1], kTop[2]}, .grab = {kGrab[0], kGrab[1], kGrab[2]}, .paddle = {kRelease[0], kRelease[1], kRelease[2]},
                                   .hook = {kHook[0], kHook[1], kHook[2]}, .mouth = -magposes::kP90WayFree, .lever = {kKnob[0], kKnob[1], kKnob[2]},
                                   .leverTravel = kKnobTravel, .rockIn = 0.0f, .handOffset = {0.0f, 0.0f, 0.0f},
                                   .hold = magposes::kP90Hold, .fingers = magposes::kP90Fingers, .button = false, .noKnock = true,
                                   .back = {{kBack[0][0], kBack[0][1]}, {kBack[1][0], kBack[1][1]}, {kBack[2][0], kBack[2][1]}},
                                   .leverHold = magposes::kP90LeverHold, .leverFingers = magposes::kP90LeverFingers, .boltCatch = false, .kickLever = 0.0f,
                                   .way = &kWay, .wide = true, .grabTo = kGrabTo};
// Its reload's hands are its own, fitted from its own recorded reloads: the magazine, the knobs and the fresh one by hand are in play for every player
// (HeldKind::reloadUnfitted false). Never true without the fitted holds and its way: skin.cpp's UnfittedRowsRefused refuses any magazine without a hold
// whatever this says.
inline constexpr bool kReloadMeasured = true;
inline constexpr const char* kReloadDoc = "docs/research/street-guns.md, the P90";  // (HeldMagBones::reloadDoc: the note a refused reload's line names)
static_assert(kReloadMeasured == (kMag.hold != nullptr && kMag.fingers != nullptr && kMag.leverHold != nullptr && kMag.leverFingers != nullptr &&
                                  kMag.way != nullptr),
              "the P90's reload measured exactly when its hands are its own fitted holds and its way its own (P90_partial / P90_empty)");
static_assert(kMag.leverUnderHold == nullptr && !kMag.boltCatch && !kMag.button && kMag.noKnock,
              "the P90: no hand from below on its knobs, no bolt catch, no button, nothing knocks its magazine off the top");
static_assert(kMag.wide && kMag.grab[0] + kMag.grabTo == 0.0f && kMag.lever[0] == 0.0f,
              "the P90: its magazine's middle and its knobs' on the gun's middle, so the right's holds are the left's mirrored (handmag::PartMiddle)");

// Its reloads, by its own waves (gamesounds --wav p90_reload: p90/p90_reload_1p_short_wave and _long_wave; 10 ms levels, not heard). Its long reload
// (3.167 s, from empty), against its recording's bones (P90_empty.bin, the wave's 0 at 4.95 s: the fresh one home at 6.922 is the wave's 1.96, the knobs
// let go at 7.656 its 2.74): the catch at 0.49 (-13 dB), the old one lifted and slid off 0.58 to 0.72 (-15 dB at 0.67 and 0.71), the fresh one laid on
// and slid 1.06 to 1.38 (-18 at 1.34), 1.73 to 1.90, snapped home 1.95 to 2.02 (-12 dB at 1.96), the knobs taken 2.31 to 2.40, drawn back 2.43 to 2.58
// (-15 dB at 2.46 and 2.52), let go 2.73 to 2.80 (-12 dB at 2.75). Its short reload (2.833 s) has the magazine's alone.
inline constexpr double kShortWave = 2.833, kLongWave = 3.167;
inline constexpr double kReloadStart = 4.95;                     // P90_empty.bin: the wave's 0 in its recording's time
inline constexpr double kMagOutFrom = 0.475, kMagOutTo = 0.735;  // the catch, the magazine lifted and slid off
inline constexpr double kMagInFrom = 1.945, kMagInTo = 2.025;    // the fresh one snapped home (its lay-on and slide before left out)
inline constexpr double kLeverFrom = 2.435, kLeverTo = 2.585;    // the knobs drawn back
inline constexpr double kBoltFrom = 2.725, kBoltTo = 2.815;      // let go: the bolt home
// The empty recording's own moments (P90_empty.bin's ms / 1000): the old one off, the fresh one home; its second, tactical reload's window.
inline constexpr double kEmptyOutFrom = 5.625, kEmptyHome = 6.922;
inline constexpr int kSecondFromMs = 8656, kSecondToMs = 9937;

}  // namespace p90rows
