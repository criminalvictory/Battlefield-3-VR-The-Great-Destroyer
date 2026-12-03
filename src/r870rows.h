// The 870 MCS's rows (Weapons/Remington870/Remington870MCS: Uprising's Takavar drop in the Parking Lot, Guillotine's kit secondary, Comrades, Night Shift;
// docs/research/r870.md), in one place: skin.cpp draws and works the gun by them (its kHeldKinds, kHeldEyes, kHeldTubes and kHeldParts rows), shellload
// and pump take its places, and tools/pumptest.cpp holds these very rows to the gun's own mesh and to the game's own recordings of it, so an edit here is
// an edit the test sees.
//
// Read from the game's own files offline on 2026-11-25 (its first-person mesh weapons/remington870/remington870mcs_1p_Mesh as the mod's dumps:
// tools\gamesounds.cpp --mesh, the same bytes the game binds, as the run's own dump of it proved on 2026-12-02; its MeshSet's sections; its blueprint's
// firing data and Mesh3pTransforms, the skeleton at rest), then MEASURED from the game's own animation on 2026-12-02 (the Uprising run, the Parking Lot,
// the 870 taken from the Takavar shotgunner and drawn by the game, the mod not holding it; build\handover\UPRISING_RUN_2026-12-02.md Part 3):
//   build\survey\R870_rest.bin     3 s at rest: the game's palms on it
//   build\survey\R870_dry.bin      five shots, each with the game's own pump, the last its empty reload (a shell into the ejection port, the tube)
//   build\survey\R870_partial.bin  its top-up: three shells up the loading port
//   build\survey\R870_empty.bin    five shots again and the empty reload: the port's shell, then four up the loading port
//   the run's draw scan held zoomed: its zoomed eye and the first person's zoomed FOV
// (each an "allrec": every draw's bones each frame, 13.886 ms a frame). Every row here is the mod's with weapon.txt "pumpbyhand" on (skin.cpp's KindOn;
// on without the line since the owner's first try, 2026-12-03; "pumpbyhand 0" the game's own 870). What is still the mod's own, not the game's: the
// release lever's stand-in (a quick 4.5 cm pull), the detent at home (pump.cpp), home within 1.2 cm, the loading port's catch, the ejection port's
// reach, and the fingers on a shell (the M1014's fitted pinch: the game's own hand holds a shell otherwise, r870.md section 3; so its shells by hand
// are refused in play till its own is fitted: kShellHoldFitted, below).
//
// Places are on the gun's frame bone (3): x to its left, y up, z to the muzzle, metres. The skeleton's bones in its palettes (colour 12246/0 and depth
// 12720/12720, in the same order): 0 the trigger (skeleton 3), 1 the carrier, the shell's lifter under the receiver (skeleton 2), 2 the slide: the fore-end
// with the bolt it works (skeleton 4; the bolt is seen through the ejection port), 3 the frame (skeleton 1: receiver, barrel, tube, stock and grip); the
// depth pass's 4 the shell (skeleton 8). The shell is a draw of its own, 450/12246 (on its bone 0), and so is the front and rear sights' dots, 24/12696 (on
// the frame). The far LODs of its third-person mesh keep the slide as its one moving bone (skeleton 4 with the frame): the bone the game pumps.

#pragma once

#include <cstddef>

#include "pump.h"
#include "shellload.h"

namespace r870rows {

// Its draws (index count, start) and their bones (the MeshSet's first LOD: MCS870_Base, MCS870_Bullets, Aimingdot, the depth pass).
inline constexpr unsigned kBody = 12246, kBodyStart = 0, kDepth = 12720;
inline constexpr unsigned kShellCount = 450, kShellStart = 12246;
inline constexpr unsigned kDotsCount = 24, kDotsStart = 12696;
inline constexpr int kTriggerBone = 0, kLifterBone = 1, kSlideBone = 2, kFrameBone = 3, kDepthShell = 4;
// The skeleton's bones at rest on the frame (the blueprint's Mesh3pTransforms, all unturned): the slide's (the fore-end home), the carrier's, the shell's
// (lying on the carrier), the trigger's. (The recordings at rest hold every one of them to 0.1 mm.)
inline constexpr float kSlideRest[3] = {0.0f, 0.0f, 0.2656f};
inline constexpr float kTriggerRest[3] = {0.0f, 0.1208f, 0.1778f};
inline constexpr float kLifterRest[3] = {0.0012f, -0.0808f, 0.2292f};
inline constexpr float kShellRest[3] = {0.0f, 0.1782f, 0.3795f};
// Its row in ClearRifleSpread's table (its own GunSwayData, Venice-EBX Weapons/Remington870/870_GunSway: the M1014's but its recoil's climb a shot 1.0
// (1.2), its decrease 10 (15) and its zoomed least angle 0.1 (0.4)), and its collision shape's name (shaperecipes.h).
inline constexpr size_t kSpreadRow = 17;  // after the Saiga 12K's (15) and the PKP's (16)
inline constexpr const char* kShape = "r870";

// Its sights, as the game aims along them. The mesh: a rear sight on the barrel at z 0.60 to 0.627, a V notch in its top (its floor (-0.0004 0.1306) at z
// 0.6245 to 0.6265, 3 mm across, its sides to y 0.1322) and a triangular dot under it; the front post at z 0.934 to 0.945, its top y 0.1302, its round dot
// (the Aimingdot draw's disc, its middle (-0.0004 0.1296) on the post's back face, z 0.9336). The whole gun lies 0.4 mm right of the frame's x 0.
// The game's own zoomed eye on the frame (the run's draw scan held zoomed, the right mouse button: "Glass 24/12696: the view in its bone 0", the dots'
// bone 0 the frame): (-0.0002 0.1358 0.1766) looking along (-0.0005 -0.0061 1.0000), the first person's zoomed projection 4.511 (a FOV of 25 degrees;
// unzoomed 55). That line lies 0.35 degrees below z and 0.03 right of it: across the tops of both sights (0.7 mm over the rear sight's top at z 0.6265,
// 0.9 mm over the front post's top at z 0.9341, the post's top level with the rear sight's), y 0.1310 at the muzzle. The notch's floor to the front dot,
// the line read from the mesh alone before it was measured, lies 0.19 degrees below z, 1.5 mm under the game's at the muzzle: not the game's.
inline constexpr float kZoomedEye[3] = {-0.0002f, 0.1358f, 0.1766f};
inline constexpr float kZoomedForward[3] = {-0.0005f, -0.0061f, 1.0f};
inline constexpr float kZoomFov = 25.0f;
inline constexpr float kUp = 0.35f;
inline constexpr float kSights[3] = {-0.0006f, 0.1310f, 0.9658f};
// Its eye row (kHeldEyes): the game's zoomed eye's z on the frame, and the first of the gun (what its shape keeps: not the carrier) within 1 cm of the line
// ahead of it: the rear sight's block (its back at z 0.619).
inline constexpr float kEyeZ = 0.1766f, kRearZ = 0.619f;
inline constexpr bool kEyeMeasured = true;
// Its muzzle: the barrel's end (z 0.9658), its axis (-0.0004 0.102) (radius 1.2 cm). (Its data's flash: (0 0.1 1.0) from the weapon's root.)
inline constexpr float kMuzzle[3] = {-0.0004f, 0.102f, 0.9658f};
// Its ejection port: the hole in the receiver's right wall (x -0.018), z 0.419 to 0.491, y 0.095 to 0.113: its middle. (No shell effect in its data: the
// game throws its hull with the shell's own draw in its pump, below.)
inline constexpr float kPort[3] = {-0.018f, 0.104f, 0.455f};

// The game's palms at rest on it (R870_rest.bin: its 215 frames, each within 0.1 mm of these; the gloves' draw 13755/15051, the right palm's point on its
// root bone 37 and the left's on its bone 1, as skin.cpp's LearnRig takes them): the right on the pistol grip (z 0.24 to 0.32 under the receiver), the left on
// the fore-end with it home. Either hand: gunprofile.h mirrors both across x = 0 (the left hand on the grip, the right on the fore-end). They hold in the
// other recordings at rest too (R870_partial.bin, R870_dry.bin, R870_empty.bin before their first move: within 0.4 mm).
inline constexpr float kRightPalm[3] = {-0.0400f, -0.0236f, 0.2422f}, kLeftPalm[3] = {-0.0166f, 0.0197f, 0.6595f};
inline constexpr bool kPalmsMeasured = true;

// Its kick, the game's own fire clip (tools/recoil/kick.tsv's "recorded" row, recoilgen's way): each shot's frame against its pose the frame before the
// shot's first move. R870_empty.bin's five: the muzzle up 6.23 to 6.50 degrees at 153 ms; its frame's origin (the butt's end) 1.35 to 1.73 cm back at
// 292 ms as it settles (the fifth 0.87 at 264 ms: its empty reload's pull already begun). Its first, the row's: 6.24 degrees at 153 ms, 1.35 cm at 292 ms.
// Each shot's first frame is a step of the whole rig about
// the eye (the camera's climb, the game's 1.0 degree a shot: 0.92 to 0.99 here), then the clip's own turn up about the hand, 5.2 to 5.6 degrees more.
// R870_dry.bin's five read 7.13 to 7.53 degrees: the same clip (5.2 to 5.6 above the step), its step 1.89 to 1.94 degrees, twice the data's climb (cause
// not found); the table's drift is the data's (recoilgen sizes the kick with it), so the row is R870_empty.bin's. Not in the row (the table's kick is a
// push back and a rise): the clip first moves the gun 1.9 to 2.5 cm toward the muzzle at the grip (56 to 69 ms), as the M1014's (0.9) and the Saiga's (0.8)
// clips do, left out of their rows too.
inline constexpr bool kKickMeasured = true;
inline constexpr float kKickRise = 6.24f, kKickRiseMs = 153.0f, kKickBack = 1.35f, kKickBackMs = 292.0f;  // degrees, ms, cm, ms

// Its slide by hand (pump.h). The mesh: the fore-end's rear face home at z 0.5932 and the receiver's walls' front at z 0.5107 (8.25 cm apart); the bolt rides
// the slide (the same bone), its face home at z 0.4928; the carrier's shell lies from its base's rim at z 0.4222: drawn 7.06 cm back the bolt's face is
// behind that rim, the hull out of the port (the port's hole from z 0.419) and the next shell free to rise: the stroke made (backAt).
// The game's own pump (R870_dry.bin and R870_empty.bin, the eight shots with a round after them, all alike): the slide starts back 375 ms after the shot's
// first frame, is drawn 7.36 to 7.39 cm (kGameStroke: its bolt's face 3 mm behind the made point) 55 to 69 ms later, held 83 to 97 ms, home 111 ms after
// leaving its back (639 ms), past home 7.4 to 8.6 mm (680 ms), settled within 0.5 mm by 694 to 708 ms. On the last round (its empty reload) it is drawn
// back from 208 to 236 ms to 7.54 cm (kGameOpen) and held open 1.44 to 1.46 s while a shell is laid into the ejection port, then home in 70 ms with no
// overshoot. The game draws it no further than that: its stop (travel). The game's left palm rides the fore-end through every pump within 0.9 mm of its
// rest on it (kLeftPalm on the slide's bone: kLeftOnSlide), its palm's bone within 0.1 degrees; its thumb's last joint turns up to 21 degrees and its
// fingers' outer joints 2.5 to 7.5 as it pulls (the mod's glove keeps the rest's fingers, riding the slide). In the empty reload the left hand leaves the
// fore-end and comes back to push it home from higher on its left side ((0.028 0.040) against its rest's (-0.017 0.020)).
// Home within 1.2 cm (the mod's own finish); the locked action opens to a quick pull of 4.5 cm (the mod's stand-in for the release lever: 2.5 cm
// till the owner's first try, 2026-12-03, when it opened unmeant; pump.cpp's detent holds the free action home short of 3 cm). Its data's
// BoltActionTime is 0.48 s (0.55 with frag rounds): the game fires again only after it; its hands are back at rest 0.71 s after a shot.
// What the stroke throws out leaves the port from the bolt's face at the stroke's back, on the bore's line: its base at (-0.0004 0.102 0.4222). The game's
// own hull (the shell's draw in each of the eight pumps): up from the carrier onto the bore as the slide comes back, then out of the port to the right, 21
// to 22 cm in 167 to 181 ms, up 3.7 cm at most (at 111 ms), 4.5 cm forward; then hidden. As a loose body under gravity (the gun level), a start of 1.2 m/s
// to its right, 0.94 up and 0.22 forward follows all eight within 2.0 cm (hullFly; the M1014 rack's 1.6 right, 0.6 up, 0.2 back, used before, 11.6 cm).
inline constexpr float kBoltActionSeconds = 0.48f;  // FireLogic.BoltAction.BoltActionTime (buckshot, flechette, slug; frag 0.55): the game fires again only after it
inline constexpr float kGameStroke = 0.0739f, kGameOpen = 0.0754f;   // m: its own pump's stroke, its empty reload's open (its stop)
inline constexpr float kGamePumpStart = 0.375f, kGamePumpHome = 0.639f, kGamePumpSettled = 0.708f;  // s after the shot's first frame
inline constexpr float kLeftOnSlide[3] = {kLeftPalm[0] - kSlideRest[0], kLeftPalm[1] - kSlideRest[1], kLeftPalm[2] - kSlideRest[2]};
inline constexpr pump::Gun kSlide{kGameOpen, 0.0706f, 0.012f, 0.045f, {-0.0004f, 0.102f, 0.4222f}, kBoltActionSeconds, {-1.2f, 0.94f, 0.22f}};
inline constexpr float kFrontFrom = 0.5932f, kFrontTo = 0.7383f;  // the fore-end along z, home
inline constexpr float kReceiverFront = 0.5107f, kBoltFace = 0.4928f;

// Its shells by hand (shellload.h), on its own places. The shell: its own draw is the M1014's shell mesh 6.7 mm further back on its bone (every vertex, to the
// half float): its line at x -0.0013, y -0.1026, its base at z 0.0423, its nose at 0.1063 (6.4 cm long, 2.1 cm across) on its bone. The loading port: the
// opening in the receiver's underside (y 0.06), x -0.0115 to 0.0111, z 0.421 to 0.4865, the carrier's plate in it at y 0.061 to 0.068; the tube's axis y
// 0.0756 at the receiver, 0.073 at its front.
// The way in: the game's own (its seven shells up the loading port: R870_partial.bin's three, R870_empty.bin's four, all within 1 mm and 1.2 degrees of one
// another). The hand brings the shell up from under the gun, nose up 40 to 45 degrees, from the gun's left (x +0.03); its nose reaches the carrier's plate
// (the mouth, the first key) with the shell 28 degrees up, its base at (0.0011 0.0307 0.4173); pushed on up and forward it levels out as it goes, level
// at base z 0.479 on the tube's line (y 0.0723), and the game hides it at base z 0.4874 to 0.4893 (the last key: in the tube, its nose 4 cm past the
// receiver's front). The latch's last 1.5 cm by itself is the mod's own finish.
// The ejection port: the game's own empty reload (R870_dry.bin, R870_empty.bin) holds the action open, brings a shell to the port from the gun's right and
// lays it straight in, on the bore's line in front of the open bolt (its base (-0.0018 0.1027 0.4218): seen in the port's hole), closes the action on it,
// then fills the tube by the loading port. By hand: with the action open and nothing on the carrier, a shell brought to the port (portAt: the game's shell's
// middle 8 mm inside the wall) lies there (portBase) and is chambered at home. Only with the bolt's face behind where it lies (pump::BoltFace: the fore-end
// 7.10 cm back or more, its stop 7.54), as the game lays it with the action all its way open; drawn pushed on by the face as the action closes, never in the
// bolt (hands.cpp). No bolt release, no handle: the slide works it (handleReach and releaseReach 0: shellload takes neither).
// Its catch at the loading port, its own (shellload.h Gun::enterReach), after the owner's first try (Guillotine, 2026-12-03 02:19:40 to 02:20:58,
// build\logs\bf3vr_1203owner_guillotine.log: "a little hard getting [the shells] in", "make the reloading a bit more reactive"). With the M1014's catch (the
// nose within 3 cm of the mouth, the shell within 60 degrees of the way, pushed by where its base lies to 1.5 cm short of the way's end, home at 0.5 m/s)
// his 16 shells took 0.28 to 1.75 s from the belly to the port (the median 0.79 s; the hand's own way there 0.28 to 0.31 s, the rest looking for the
// catch), one let fall there after 0.75 s, and 0.03 to 0.40 s more to push home (the median 0.25); a shell every 1.6 s. The game's own: one every 0.6 s,
// its push 0.12 to 0.13 s from the mouth (8.4 cm: 0.66 m/s). Now: the nose within 5 cm, the shell within 75 degrees of the way (a shell held straight
// up, 62 off it, goes in) and 50 of the gun's line to its side, its nose never more than 1.5 cm over the way (so never a shell lying at the ejection port,
// its nose 4.4 cm from the mouth); caught at the mouth (up the way only with its nose in the port, never within 1 cm of the catch: so never from beside
// the receiver's walls or under the front of the port, and never home without a push; with the action open on an empty chamber, never from the
// ejection port's side) and pushed on by the hand's way up the port's line whatever its angle in the hand; 2 cm in (its nose past the lifter), home by
// itself at the game's own 0.66 m/s (0.1 s more). From the mouth along the way at 0.3 m/s: home in 0.18 s (0.26 before).
inline constexpr shellload::Gun kShells = {
    {-0.0013f, -0.1026f, 0.0423f},
    {-0.0013f, -0.1026f, 0.1063f},
    8,
    {{0.0011f, 0.0307f, 0.4173f}, {0.0018f, 0.0372f, 0.4265f}, {0.0011f, 0.0451f, 0.4365f}, {-0.0004f, 0.0532f, 0.4470f}, {-0.0015f, 0.0605f, 0.4575f},
     {-0.0019f, 0.0667f, 0.4680f}, {-0.0019f, 0.0715f, 0.4790f}, {-0.0019f, 0.0723f, 0.4890f}},
    {28.1f, 24.8f, 21.1f, 16.8f, 11.6f, 6.0f, 1.0f, 0.0f},
    0.015f,
    {-0.0018f, 0.1027f, 0.4218f},
    {-0.010f, 0.102f, 0.454f},
    0.045f,
    {0.0f, 0.0f, 0.0f},
    0.0f,
    {0.0f, 0.0f, 0.0f},
    0.0f,
    0.0f,
    0.05f,   // its catch: the nose within 5 cm
    0.26f,   // ... the shell within 75 degrees of the way
    0.02f,   // ... 2 cm in, home by itself
    0.66f,   // ... at the game's own pace (m/s)
};
// The hand on a shell: NOT FITTED. shellload holds every gun's shell in the M1014's fitted pinch (shellposes.h: fitted on the meshes, thumb under, index and
// middle on top of its base), moved the 6.7 mm the 870's lies further back on its bone; the game's own left hand holds the 870's otherwise (in its palm's
// bone the shell's base 3.2 cm from the pinch's, its axis 64 to 75 degrees off it: R870_partial.bin, r870.md 8.5). So its shells by hand are refused in
// play (skin.cpp's HeldTube::holdUnfitted, TubeShellsRefused: no shells by hand, its reload the game's own by X held, its fore-end still by hand), but for a
// measuring session's scripted test (weapon.txt "unfitted 1"), till a hand of its own is fitted from the game's frames (R870_partial.bin 2.70 to 2.75 s:
// the hand still on the shell, as magfit does magazines), given to shellload for this gun, and r870.md 7.2's shell pair matches. Set true only then:
// skin.cpp's TubeHoldsFitted refuses any tube row but the M1014's that takes shells by hand till that hand is there to tell.
inline constexpr bool kShellHoldFitted = false;

}  // namespace r870rows
