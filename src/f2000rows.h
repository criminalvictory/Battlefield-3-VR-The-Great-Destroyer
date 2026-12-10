// The F2000's rows (Weapons/F2000/F2000: Comrades' garage and the street's drops, Kaffarov's; lane-streetguns-1209, docs/research/street-guns.md), in
// one place: skin.cpp draws and works the gun by them (its kHeldKinds, HeldMagBones, handmag::Gun and kHeldParts rows; no kHeldEyes row till its
// zoomed eye is measured), and tools/f2000test.cpp holds these very rows to the gun's own mesh, its recordings and its data, so an edit here is an
// edit the test sees.
//
// MEASURED IN THE GAME ON 2026-12-09 (Comrades' first checkpoint, nobody in the headset, the gun swapped in for the AS Val in Dima's hands: the main
// session's recordings build\survey\F2000_partial.bin, a tactical reload after 8 rounds, and F2000_empty.bin, fired dry, reloaded, then a second,
// tactical reload): the game's own hands on it in Dima's arms (his gloves 9684/6759: the palms at rest, the magazine's way out and in, the handle
// drawn), its first round's kick and its held fire, its counts. Its draws and its mesh from the game's own files (tools\gamesounds.cpp --mesh
// weapons/f2000/f2000_1p_mesh and weapons/f2000/f2000_sight_1p_mesh, written into build\gamemesh\; the "skeleton" lines name each palette entry),
// its blueprint (gamesounds --dump weapons/f2000/: its firing data, sockets, gun sway, the skeleton at rest) and its reload waves (gamesounds --wav).
// UNPROVEN until the in-game runbook's Z1: the game's zoomed eye on it (the swap carried the AS Val's Kobra unlock, so its own sight wasn't drawn and its
// zoomed scan read nothing: F2000_zoom.txt is empty). Its sights' line is its own sight mesh's, level.
//
// The game's own by default till its runbook passes (kOnByDefault below, false: with no "f2000" line in weapon.txt the game's own F2000, drawn flat at
// the view, as before this work; "f2000 1" gives the mod's, "f2000 0" the game's own again). The review of 2026-12-09: nothing of it had run in the
// game, and a default on would have put it in every player's hands in a build cut before its runbook (docs/research/street-guns.md 1.2).
//
// Places are on the gun's frame bone (palette entry 4, the skeleton's Wep_Root: receiver, stock, grip, barrel): x to its left, y up, z to the muzzle,
// metres. The colour draw's palette (18720/0, vertices 48 bytes): 0 the trigger (Wep_Trigger), 1 the charging handle (Wep_Slide: a paddle out of the
// gun's LEFT, forward on its top, a part of its own: no carrier on it), 2 the magazine (Wep_Mag), 3 Wep_Physic2 (a part the game moves by physics: it
// never moved in either recording), 4 the frame. The depth pass (19032/19032, as many indices in as it has, vertices 16 bytes) has the same five in
// the same order, then 5 the rounds (Wep_Mag_Ammo). The rounds are a draw of their own, 312/18720, on their own palette's bone 0 (Wep_Mag_Ammo). One
// buffer: 76128 index bytes (38064 indices: 18720 + 312 of colour, then 19032 of depth), 377392 vertex bytes (shaperecipes.h's row). No other held
// row has 18720 or 19032.

#pragma once

#include <cstddef>
#include <iterator>

#include "handmag.h"
#include "handpose.h"

// Its fitted hands and its magazine's way (tools/magfit.cpp at the glove's own width with its fingers whole, the left-hand lane's rule; tools/boxway.cpp),
// included here, not through magposes.h (lane-magbase-1209's file): once that lane lands they may move there, and must then leave here.
namespace magposes {
#include "magposes/f2000.h"
#include "magposes/f2000_lever.h"
#include "magposes/f2000_lever_under.h"
#include "magposes/f2000_way.h"
}  // namespace magposes

namespace f2000rows {

// Whose F2000 it is with no "f2000" line in weapon.txt: true the mod's ("f2000 0" gives the game's own back), false the game's ("f2000 1" gives the
// mod's). The ONE place it is set (as asvalrows::kOnByDefault, the AS Val's review of 2026-12-09): skin.cpp's g_f2000 starts from it, its reset with no
// weapon.txt goes back to it, a read with no "f2000" line takes it, and its change line says "the default" by it (tools/f2000test.cpp S1 holds all four
// to it and fails on any of them written as a bare true, false, 1 or 0). False till its runbook's steps pass in the game (docs/research/street-guns.md
// 7): Z1's zoomed eye taken into its rows, the NoOptics step (its own sight's three draws and its reticle's marks, 90/2004, drawn unzoomed on the held
// gun in both eyes) and the street pickups (L), the L steps' films in both eyes of its hold, its magazine down its way and its handle (over and from
// below); then true, in this one line. A release made before then is built with it false (the owner's own build may carry it true meanwhile, or his
// weapon.txt "f2000 1").
inline constexpr bool kOnByDefault = false;

// Its draws (index count, start) and their bones.
inline constexpr unsigned kBody = 18720, kBodyStart = 0, kDepth = 19032;
inline constexpr unsigned kRoundsCount = 312, kRoundsStart = 18720;
inline constexpr unsigned kIndexBytes = 76128, kVertexBytes = 377392;
inline constexpr int kTriggerBone = 0, kHandleBone = 1, kMagBone = 2, kPhysic2Bone = 3, kFrameBone = 4, kDepthRounds = 5;
// The skeleton's bones at rest on the frame (MEASURED: the recordings' first still frames, every bone the same in both to 0.1 mm and 0.01 degrees;
// the blueprint's own rests for the handle: sidehandles.h's slideRest): a vertex of a bone is its bone's matrix on its own vertex. The trigger and
// the handle unturned; the magazine and its rounds turned 5.97 degrees about x (their bottom forward: the magazine leans back in its well), Wep_Physic2
// 4.67 degrees. As 3x4s (rows: turn | place), what tools that pose a dump by its palette need (f2000test --rest writes them into the dumps' palettes).
inline constexpr float kTriggerRest[3] = {0.0f, 0.055341f, 0.248529f};
inline constexpr float kHandleRest[3] = {0.0f, -0.027130f, 0.104793f};
inline constexpr float kMagRest[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.994569f, 0.104077f, 0.102336f, 0.0f, -0.104077f, 0.994569f, 0.100847f};
inline constexpr float kPhysic2Rest[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.996682f, 0.081395f, -0.153741f, 0.0f, -0.081395f, 0.996682f, -0.059663f};
inline constexpr float kRoundsRest[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.994569f, 0.104077f, 0.132920f, 0.0f, -0.104077f, 0.994569f, 0.102101f};

// Its own sight (weapons/f2000/f2000_sight_1p_mesh: a buffer of its own, vertices 32 bytes, rigid on its palette's bone 0): the body 2004/0, its dot
// 90/2004, the depth pass 2094/2094. The game draws it only when the kit carries no optic of another's (Weapons/Common/NoOptics: the critic's runbook
// L step); with the AS Val's unlock carried in the swap it wasn't drawn, so these are the dump's draws, not seen in play yet. It is the F2000's own 1x
// optic (its ZoomRenderFov 30 is the weapon pass's field of view; zoomed, the world's is 40: the RX01's pattern, src/rx01.h): no magnified sight row
// (kHeldSights' cap of 10 stays as it is), drawn with the gun as its other parts are (kHeldParts).
inline constexpr unsigned kSightCount = 2004, kSightStart = 0, kSightDotCount = 90, kSightDotStart = 2004, kSightDepth = 2094;

// Its row in ClearRifleSpread's table (its own GunSwayData, the blueprint's #4: standing base 2 to 7, moving 2.5, jumping 7, sprinting 4, both vaults
// 2.5, 0.1 a shot each; its recoil 10, 0.26 a shot, -0.4 to 0.5 sideways, 10, 18; zoomed 0.4 to 3 and 0.7 to 3; crouched 1.5 and 2; prone 1 and 1.5:
// tools/recoil/stances.tsv), its collision shape's name (shaperecipes.h) and its bullets' speed (its ShotConfigData's InitialSpeed: 5.56 at 600 m/s,
// the M416's and the AN-94's too: the scan tells their rows apart by their sway numbers). 31 rounds as the game counts them (30 and one).
inline constexpr size_t kSpreadRow = 21;  // after the AS Val's (20): skin.cpp's street chain asserts it is asvalrows::kSpreadRow + 1
inline constexpr const char* kShape = "f2000";
inline constexpr float kSpeed = 600.0f;

// Its sights: its own sight's line (f2000_sight_1p_mesh at its socket, the frame's own place: its rear ring's middle at z 0.2871 and its front dot's at
// z 0.592 both at y 0.1107, so level: up 0, right 0), at the muzzle's distance: where its bullets start. UNPROVEN as the game's zoomed eye till Z1
// (kEyeMeasured false: no kHeldEyes row, and recoil gets no eye, its once-a-gun line). kRearZ: its rear ring, what stands first on the line ahead of
// the eye (for the kHeldEyes row once the eye is measured).
inline constexpr float kUp = 0.0f;
inline constexpr float kRight = 0.0f;
inline constexpr float kSights[3] = {0.0f, 0.1107f, 0.744f};
inline constexpr float kRearRingZ = 0.2871f, kFrontDotZ = 0.592f;
inline constexpr bool kEyeMeasured = false;
inline constexpr float kEyeZ = 0.0f, kRearZ = kRearRingZ;  // (kEyeZ: none till measured)
// Its muzzle: the flash hider's front ring (the mesh: the frame's furthest vertices, z 0.744, round y 0.039). Its data's 1p flash
// (fx_muzz_generic_rifle_1p at (0 0.03 0.70), 4.4 cm inside it: the SCAR-H's way, the mesh's front and the data's flash behind it).
inline constexpr float kMuzzle[3] = {0.0f, 0.039f, 0.744f};
inline constexpr float kDataFlash[3] = {0.0f, 0.03f, 0.70f};
// Its ejection port: its 1p shell effect's place (fx_shellejection_m, the M416's own effect, at (-0.01 0.055 0.56), turned (0 9 35), not again zoomed:
// UseZoomRotation false), the mouth of the forward ejection tube on its right.
inline constexpr float kPort[3] = {-0.010f, 0.055f, 0.560f};
inline constexpr float kPortTurn[3] = {0.0f, 9.0f, 35.0f};

// MEASURED: where the game's palms rest on it, on its frame: Dima's gloves (9684/6759) right hand's root 122 (its entry 7) and left palm 50 (its entry
// 4), the Marines' gloves' entries 37 and 1 (dimaarms.h), with skin.cpp's palm points, the median of the still frames before the first shot in both
// recordings (spread 0.2 mm or less; f2000test R1). The hands take the gun by them at once (HeldKind::palmsLearned false).
inline constexpr bool kPalmsMeasured = true;
inline constexpr float kRightPalm[3] = {-0.0242f, -0.0693f, 0.2944f}, kLeftPalm[3] = {0.0053f, -0.0799f, 0.4885f};

// MEASURED: its kick (tools/recoil/kick.tsv's row, recoilguns.h written from it): the first round on its frame against the frame before the count first
// drops, cut at the second round's count (F2000_partial.bin: 62 ms on): 1.85 cm back at 31 ms, 1.88 degrees up at 47 ms; held fire 2.39 cm back on
// average over the 31 rounds of F2000_empty.bin. Its climb, sideways and spring the camera's from its data, as every recorded gun's.
inline constexpr bool kKickMeasured = true;
inline constexpr float kKickBackCm = 1.85f, kKickRiseDeg = 1.88f, kHeldBackCm = 2.39f;
inline constexpr int kKickBackMs = 31, kKickRiseMs = 47;

// Its magazine (the body's bone 2, Wep_Mag; 30 rounds of 5.56, a STANAG: metal to magsound.h, as the M416's) seated, behind the pistol grip in
// the stock (a bullpup): on the frame 19.2 cm tall (its top y 0.0271 over z 0.190 to 0.219, its bottom -0.1653), its back edge z 0.1846 at its top, 0.1800 at its middle, 0.1977 at its
// bottom (curved forward), its front reaching z 0.265 at the bottom, 2.8 cm across (x -0.0142 to 0.0140). In its own vertices' space (its rest not
// applied), as HeldMagBones::boxMin and boxMax keep it.
inline constexpr float kBoxMin[3] = {-0.0142f, -0.2769f, 0.0605f}, kBoxMax[3] = {0.0140f, -0.0842f, 0.1401f};
// Its top's middle; where the hand takes it (the middle of what hangs below the stock's well, y -0.085 to -0.165: magfit's "middle below the well", as
// boxway measured its way from); its middle (boxway's); its front, the top's front corner; its release (DERIVED from the mesh: behind its back edge in the
// stock; a button: X drops it, so no hand is fitted to it, and as nothing knocks it out its back edges and release are never used by the module).
inline constexpr float kTop[3] = {0.0f, 0.0271f, 0.2043f};
inline constexpr float kGrab[3] = {0.0f, -0.127f, 0.224f};
inline constexpr float kMiddle[3] = {0.0f, -0.0691f, 0.2226f};
inline constexpr float kHook[3] = {0.0f, 0.0f, 0.250f};
inline constexpr float kRelease[3] = {0.0f, -0.030f, 0.175f};
inline constexpr float kBack[3][2] = {{0.020f, 0.1846f}, {-0.060f, 0.1800f}, {-0.160f, 0.1977f}};
inline constexpr float kWellLip = -0.0865f;  // the stock's well's lowest lip under the magazine (the frame's slices, y -0.085 to -0.088)

// How the game's own reloads move it (MEASURED, its recordings; the tactical one, F2000_partial.bin): the old one drawn down out of the stock from 4.906 s,
// 13.6 cm down and about 6 degrees forward by 4.97 s, then away (45.2 cm from its seat at 5.156); the fresh one from the left at 5.86, under the well at
// 5.969 (14.6 cm under its seat, 2.3 cm to its right, turned 14.8 degrees), pushed up home by 6.219 (seated, the count 31 at 6.234). The empty reload
// (F2000_empty.bin) likewise from 4.219 to 5.594 (home), the second, tactical one 8.422 to 9.735. Its way (src/magposes/f2000_way.h, tools/boxway.cpp on
// F2000_partial.bin from 4.891, the last still frame, to 5.156, and on from 5.969 to 6.234): free once its grab point has come 11.8 cm along it, its top
// then 3 mm under the well's lip.
inline constexpr double kOutFrom = 4.906, kOutFar = 5.156, kInFrom = 5.969, kInHome = 6.234;  // F2000_partial.bin's ms / 1000
inline constexpr handmag::BoxWay kWay{magposes::kF2000WayOff, static_cast<int>(std::size(magposes::kF2000WayOff)), magposes::kF2000WayFree,
                                      magposes::kF2000WayOn, static_cast<int>(std::size(magposes::kF2000WayOn))};

// Its charging handle (the handle bone's paddle out of the gun's LEFT, forward on its top: sidehandles.h's F2000 row's knob box (0.0267 0.0380 0.4979)
// to (0.0567 0.0617 0.5801), its middle). MEASURED: the game's own empty reload (F2000_empty.bin) draws it straight back 14.16 cm (z, x and y within
// 0.01 mm, never turned) from 6.375 s to 6.454, holds it creeping 0.5 cm forward till 6.547 and lets go: it springs home by 6.610 (the mod's spring:
// handmag.cpp's kLeverSpring). After the magazine is home (5.594): racked after every empty magazine, no bolt catch (it stays at rest through the dry
// fire, handmag::Gun::boltCatch false). Firing never moves it (the bones: never off its rest in the recordings' fire): no kick of its lever. The game's
// count after its empty reload is 30 (no round chambered by its count's rule: 31 again after a tactical reload, 9.735 s).
inline constexpr float kKnob[3] = {0.0417f, 0.0498f, 0.539f};
inline constexpr float kHandleTravel = 0.1416f;
inline constexpr double kPullFrom = 6.375, kPullTo = 6.454, kLetGo = 6.547, kHome = 6.610;  // F2000_empty.bin's ms / 1000

// Its magazine and handle by hand (handmag.h), every place above: its own reload's way out of the stock and in (way), its magazine button (X drops it:
// its release behind the magazine; the hand can take it too, along its way), nothing knocks it out (a bullpup's deep well: noKnock), the handle on the
// left drawn straight back by either free hand, over the top as its own reload has it or from below (by the hand's approach), no bolt catch. Its hands
// FITTED from its own recordings (tools/magfit.cpp at width 1 with the fingers whole, given the Marines' gloves' records by tools/dimagloves.cpp): on the
// magazine its tactical reload's hand on the seated one before its pull (grip, F2000_partial_gloves.bin 4.700 to 4.891 s: the hand pushing the fresh one
// home from below, 5.969 to 6.219, is under a moving magazine, no hold on a seated one), on the handle its empty reload's (vanilla, F2000_empty_gloves.bin
// 6.313 to 6.454, steadiest at 6.344), a fist from below (under, at the knob). mouth: its way's free, the top's drop out of the well (unused by a way).
inline constexpr handmag::Gun kMag{.top = {kTop[0], kTop[1], kTop[2]}, .grab = {kGrab[0], kGrab[1], kGrab[2]}, .paddle = {kRelease[0], kRelease[1], kRelease[2]},
                                   .hook = {kHook[0], kHook[1], kHook[2]}, .mouth = -magposes::kF2000WayFree, .lever = {kKnob[0], kKnob[1], kKnob[2]},
                                   .leverTravel = kHandleTravel, .rockIn = 0.0f, .handOffset = {0.0f, 0.0f, 0.0f},
                                   .hold = magposes::kF2000Hold, .fingers = magposes::kF2000Fingers, .button = true, .noKnock = true,
                                   .back = {{kBack[0][0], kBack[0][1]}, {kBack[1][0], kBack[1][1]}, {kBack[2][0], kBack[2][1]}},
                                   .leverHold = magposes::kF2000LeverHold, .leverFingers = magposes::kF2000LeverFingers, .boltCatch = false,
                                   .leverUnderHold = magposes::kF2000LeverUnderHold, .leverUnderFingers = magposes::kF2000LeverUnderFingers, .way = &kWay};
// Its reload's hands are its own, fitted from its own recorded reloads: the magazine, the handle and the fresh one by hand are in play for every player
// (HeldKind::reloadUnfitted false). Never true without the fitted holds: skin.cpp's UnfittedRowsRefused refuses any magazine without one whatever this
// says.
inline constexpr bool kReloadMeasured = true;
static_assert(kReloadMeasured == (kMag.hold != nullptr && kMag.fingers != nullptr && kMag.leverHold != nullptr && kMag.leverUnderHold != nullptr),
              "the F2000's reload measured exactly when its hands are its own fitted holds (tools/magfit.cpp on F2000_partial / F2000_empty)");

// Its reloads, by its own waves (gamesounds --wav f2000_reload; 10 ms levels, not heard): the long one, 4.100 s (empty; ReloadTime 3.5): the release's
// click at 0.36 (-17.1 dB), the magazine drawn out 0.62 to 0.74 (-10.4 dB at 0.63), the fresh one pushed home 1.95 to 2.05 (-10.6 dB at 2.04), the
// handle drawn back 2.74 to 2.86 (-11.0 dB at 2.85), let go at 2.91, the bolt home 2.93 to 3.07 (-9.6 dB at 2.97, the wave's loudest, peak 0.0). Its
// recording's bones (F2000_empty.bin, the reload from 3.651 s, 57 ms after it ran dry at 3.594) have the same moments within 0.08 s: out from 4.219
// (wave 0.57), home 5.594 to 5.610 (1.94 to 1.96), the handle drawn 6.375 to 6.454 (2.72 to 2.80), let go 6.547 (2.90), home 6.610 (2.96): the handle
// home 2.96 s into the wave, not at sidehandles.h's 3.07 (the critic's 11th: that row's 3.07 is the bolt's last sound). The short one, 3.167 s (a
// magazine with rounds left; ReloadTimeBulletsLeft 2.5), has the magazine's alone. The mod's clips (tools\gamesounds.cpp g_cuts), each its own, all
// from the long wave: mag_out_f2000, mag_in_f2000, lever_f2000, bolt_f2000.
inline constexpr double kShortWave = 3.167, kLongWave = 4.100;
inline constexpr double kReloadStart = 3.651;                     // F2000_empty.bin: the wave's 0 in its recording's time
inline constexpr double kMagOutFrom = 0.605, kMagOutTo = 0.785;  // the magazine drawn out of the stock (the release's click at 0.36 left out)
inline constexpr double kMagInFrom = 1.935, kMagInTo = 2.105;    // the fresh one pushed home
inline constexpr double kLeverFrom = 2.735, kLeverTo = 2.895;    // the handle drawn back
inline constexpr double kBoltFrom = 2.905, kBoltTo = 3.085;      // let go: the bolt home

}  // namespace f2000rows
