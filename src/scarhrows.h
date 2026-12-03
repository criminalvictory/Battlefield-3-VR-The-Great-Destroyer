// The SCAR-H's rows (Weapons/SCAR-H/SCAR-H: Operation Guillotine's kit primary from the first wall to the end of the bridge, U_SCAR-H with U_SCAR-H_Acog;
// Kaffarov's basement pickup and drops; docs/research/scar-h.md), in one place: skin.cpp draws and works the gun by them (its kHeldKinds, HeldMagBones,
// handmag::Gun and kHeldParts rows), and tools/scarhtest.cpp holds these very rows to the gun's own mesh and data as the game's files have them, so an
// edit here is an edit the test sees.
//
// MEASURED IN THE GAME SINCE THE GUILLOTINE RUN OF 2026-12-02 (build\handover\GUILLOTINE_RUN_2026-12-02.md part 2 and its critic's file): the game's palms
// on it at rest, its zoomed eye through the kit's ACOG, and its handle's travel in its fire (kPalmsMeasured, kEyeMeasured, kHandleTravel below, each with
// its line). Its kick (that recording's pulls fired two rounds each: no one-round row), its reload's hands and its bolt release are still not measured.
// The rest was read from the game's own files, offline,
// 2026-12-02: its first-person mesh (weapons/scar-h/scar-h_1p_mesh, its first LOD as the mod's dumps: tools\gamesounds.cpp --mesh), its MeshSet's sections
// (each its index count, start and bone list: the palette's order of the weapon skeleton's bones, Animations/Skeletons/Weapon/WeaponSke01: 1 Wep_Root,
// 3 Wep_Trigger, 4 Wep_Slide, 7 Wep_Mag, 8 Wep_Mag_Ammo), its iron sights' mesh (weapons/scar-h/scar_h_sight_1p_mesh, drawn only with no optic on it:
// the socket of Weapons/Common/NoOptics), its blueprint (gamesounds --dump weapons/scar-h/: its firing data, its sockets, its gun sway, its
// WeaponStateData's Mesh3pTransforms, the skeleton's bones at rest on the frame) and its reload waves (gamesounds --wav scar-h). What only the game in
// play gives is marked UNMEASURED with what will measure it. Every row here is the mod's with weapon.txt "scarh" on, the DEFAULT since 2026-12-03 (the
// owner played it in the headset: "the scope is nice. Yeah, it works. And the handling is good too"; skin.cpp's KindOn; "scarh 0" gives the game's own
// SCAR-H, as before this work). With it: the palms are the game's own measured rest
// (since 2026-12-02; the M4A1's measured rest was the stand-in before), the zoomed eye the measured one (recoil's eye), the kick is design 6's physics placeholder (kick.tsv, as every gun
// not yet recorded), and since 2026-12-03 its reload by hand is ON for players on the best fit there is (kStandInReload below: the owner's ask after his
// play of it, "I expected to be able to reload it myself manually. And I want these levers to work too"), though its own reload's hands are not fitted
// yet (kReloadMeasured false). Of its handmag row below: from the game, the handle's travel (its fire's recording) and the palms the hands hold it by;
// from its mesh, the magazine's box, grab, well and mouth, the knob, the bolt release's place (where the real gun has it: the mesh has no part of its
// own for it); stand-ins, the hand on the magazine (the M416's hold moved onto this one's grab) and a fist on the knob. Each stand-in is replaced from
// docs/research/scar-h.md section 10.2's recordings, and kReloadMeasured set, once they are made.
//
// Places are on the gun's frame bone (3): x to its left, y up, z to the muzzle, metres. The skeleton's bones in its palettes (colour 15030/0 and depth
// 15342/15342, the first four in the same order): 0 the trigger (Wep_Trigger), 1 the magazine (Wep_Mag), 2 the slide (Wep_Slide: the bolt carrier's
// side seen through the ejection port and the charging handle's knob on the left, one bone, as the real gun's handle rides the carrier), 3 the frame
// (Wep_Root: receiver, barrel, stock, grip, rail); the depth pass's 4 the rounds (Wep_Mag_Ammo). The rounds are a draw of their own, 312/15030 (on its
// bone 0, Wep_Mag_Ammo). This is the KH2002's layout (its 15237/0: trigger, magazine, hook, frame; rounds 312/15237; depth seats 1 and 4).

#pragma once

#include <cstddef>

#include "handmag.h"

namespace scarhrows {

// Its draws (index count, start) and their bones (the MeshSet's first LOD: SCAR_Base, Bullet, the depth pass; vertices 48 bytes, the depth pass's 16).
// Its buffers: 61368 index bytes, 339488 vertex bytes (shaperecipes.h's row).
inline constexpr unsigned kBody = 15030, kBodyStart = 0, kDepth = 15342;
inline constexpr unsigned kRoundsCount = 312, kRoundsStart = 15030;
inline constexpr unsigned kIndexBytes = 61368, kVertexBytes = 339488;
inline constexpr int kTriggerBone = 0, kMagBone = 1, kSlideBone = 2, kFrameBone = 3, kDepthRounds = 4;
// The skeleton's bones at rest on the frame (the blueprint's Mesh3pTransforms, all unturned; a vertex of a bone is its own bone's place plus these).
inline constexpr float kTriggerRest[3] = {0.0f, 0.0346368f, 0.202407f};
inline constexpr float kMagRest[3] = {0.0f, 0.0838564f, 0.358792f};
inline constexpr float kSlideRest[3] = {0.0f, -0.0189412f, 0.152467f};
inline constexpr float kRoundsRest[3] = {0.0f, 0.111055f, 0.358792f};
// Its iron sights: a mesh of their own, drawn on the frame (their socket at its origin, unturned) only with no optic (Weapons/Common/NoOptics; the
// kit's SCAR-H carries the ACOG, so Guillotine never draws them): 3228/0, the front post's aiming dot 18/3228 (10 vertices), the depth pass 3246/3246.
inline constexpr unsigned kIronsCount = 3228, kIronsStart = 0, kIronsDotCount = 18, kIronsDotStart = 3228, kIronsDepth = 3246;
// Its row in ClearRifleSpread's table (its own GunSwayData, the blueprint's #4: standing 2.5 to 7 degrees, 0.12 a shot, 15 a second; moving 3, jumping
// 7, sprinting 4, both vaults 2.5; its recoil 10, 0.5 a shot, -0.2 to 0.2 sideways, 10, 13; zoomed 0.3 and 1.2 to 3; crouched 2 and 2.5 to 7; prone
// 1.5 and 2 to 7), and its collision shape's name (shaperecipes.h).
inline constexpr size_t kSpreadRow = 18;  // after the 870's (17)
inline constexpr const char* kShape = "scarh";
inline constexpr float kSpeed = 420.0f;   // its ShotConfigData's InitialSpeed (762x51mmNATO_Carbine); 21 rounds as the game counts them (20 and one)

// Its iron sights (the irons' mesh): the rear aperture, a plate 6.1 mm thick (z 0.2830 to 0.2891) whose hole, 4 mm across, is round (-0.0002 0.1038);
// the front sight a ring hood (y 0.0898 to 0.1142, 18 mm across) round the post, whose aiming dot is at (0 0.1034 0.7334). The line from the aperture's
// middle to the dot falls 0.4 mm over 44.7 cm: 0.05 degrees below z; at the muzzle's end (z 0.8164) it is at y 0.1033. With the kit's ACOG the irons
// aren't drawn: the ACOG row's line falls with this one (skin.cpp's kHeldSights, gunsLine), through its own glass.
inline constexpr float kUp = 0.05f;
inline constexpr float kSights[3] = {0.0f, 0.10333f, 0.8164f};
// Its muzzle: the flash hider's front end (z 0.770 to 0.8164 round (0 0.0263), 2 cm across). (Its data's 1p flash: (0 0.0262 0.7685), where the
// suppressor's socket is; the fill-out flash (0 0.027 0.821).)
inline constexpr float kMuzzle[3] = {0.0f, 0.0263f, 0.8164f};
// Its ejection port: its 1p shell effect's place (FX_ShellEjection_762, the G3A3's own effect, at (-0.0175323 0.0283356 0.444523), unturned, turned 9
// degrees about y zoomed: UseZoomRotation), the middle of the hole in the receiver's right side (z 0.396 to 0.504, y 0.023 to 0.035), where the carrier's
// side (the slide bone's plate, z 0.3844 to 0.5062 home) shows.
inline constexpr float kPort[3] = {-0.0175f, 0.0283f, 0.4445f};

// MEASURED (the Guillotine run, 2026-12-02): where the game's palms rest on it, on its frame. The run's held line "[14:46:02.108] Held gun: the game's
// palms rest on it at right (-0.054 -0.105 0.260), left (0.004 -0.035 0.591)" (the opening's log, build\logs\bf3vr_1202og_opening.log), read again at
// 18:04:13.564 and 19:13:12.297 on another DLL, all within 1 mm; its own recording at rest before the first shot (build\survey\SCARH_dry.bin, the gloves'
// right root 37 and left palm bone 1 on the frame bone 3, the palms' points skin.cpp's kRightPalm and kLeftPalm) gives (-0.0540 -0.1057 0.2601) and
// (0.0039 -0.0354 0.5905), each 0.1 mm still over its last frames at rest (scarhtest R1). skin.cpp's kHeldKinds row holds these; the hands take the gun at
// once (HeldKind::palmsLearned false), as every measured gun's.
inline constexpr bool kPalmsMeasured = true;
inline constexpr float kRightPalm[3] = {-0.054f, -0.105f, 0.260f}, kLeftPalm[3] = {0.004f, -0.035f, 0.591f};
// Before they were measured it was drawn in the right hand on a stand-in grip, the game's own hands on it: the M4A1's measured rest (skin.cpp's kHeldKinds
// row, Operation Swordbreaker 2026-11-13, which skin.cpp holds equal to these). Kept for the mesh checks (scarhtest M3) and the magazine's tests by hand.
// The SCAR-H's pistol grip lies where the M4A1's does to the half millimetre where the palm is on it (the grip's section at y -0.114: z 0.2585 to
// 0.3210 on the SCAR-H, 3.2 cm wide; 0.2585 to 0.3215 on the M4A1, 2.8 cm), and the M4A1's left palm lands 3.2 cm under the SCAR-H's handguard (its
// bottom rail at y -0.0087 from z 0.54 to 0.69; the M4A1's palm 3.0 cm under its own, -0.0113 from z 0.487 to 0.703): both meshes, scarhtest M3.
// Never its rest: no hand takes the gun by it.
inline constexpr float kM4a1RightPalm[3] = {-0.054f, -0.114f, 0.255f}, kM4a1LeftPalm[3] = {0.012f, -0.041f, 0.612f};
inline constexpr float kStandInRightPalm[3] = {kM4a1RightPalm[0], kM4a1RightPalm[1], kM4a1RightPalm[2]};
inline constexpr float kStandInLeftPalm[3] = {kM4a1LeftPalm[0], kM4a1LeftPalm[1], kM4a1LeftPalm[2]};
// MEASURED (the Guillotine run, 2026-12-02): the game's zoomed eye on its frame through the kit's ACOG. Its line "[14:46:21.733] Held gun: 15030: the view
// on its frame: eye (0.000 0.107 0.139), forward (0.0008 -0.0002 1.0000), the aim on it (0.0000 -0.0001 1.0000), FOV source 17.2" (the opening's log),
// and the ACOG's own glass a second later, "[14:46:22.975] Glass 516/6957: the view in its bone 0: eye (0.0001 0.0318 -0.2482)": both 18.1 cm of eye relief.
// (The runbook's "z near 0.12" was an estimate.) Its kHeldEyes row: the eye's z on the frame, and the first of the gun on the line ahead of it: none of
// the SCAR-H's own mesh comes within 2.9 cm of the line (its rail's top, y 0.0784, the nearest: a flat top with the ACOG on it), so the rear of its
// rail, where whatever sits on the line stands (z 0.2598 at y 0.074 and up; the M16A4's and the M4A1's rows likewise): scarhtest M4 from its mesh.
// Through its irons (no optic: never in Guillotine's kit) the eye isn't measured: Sight takes the ACOG's glass when it's drawn, the row's z else.
// (Its data's zoomed weapon offsets, WeaponOffsetData, are no eye: irons (-0.016 0.006 0.1), the ACOG's (0 -0.042 0.444): where the game moves the
// gun, by its ZoomPose clip.)
inline constexpr bool kEyeMeasured = true;
inline constexpr float kZoomedEye[3] = {0.000f, 0.107f, 0.139f};
inline constexpr float kZoomedForward[3] = {0.0008f, -0.0002f, 1.0f};
inline constexpr float kEyeZ = 0.139f, kRearZ = 0.260f;
// UNMEASURED: its kick in the hands (a recording of its fire clip: allrec while firing, build\survey\SCARH_dry.bin). Till then tools/recoil/kick.tsv's
// row is design 6's physics placeholder (2.1 cm and 2.5 degrees: 2.2 cm back and 2.6 degrees up a shot in the hands), its climb, sideways and spring the
// camera's from its data (SCAR-H's GunSwayData, recoil 0.5 a shot, -0.2 to 0.2), its buzz its data's.
inline constexpr bool kKickMeasured = false;

// Its magazine (the slide-off box of the body's bone 1, Wep_Mag; 20 rounds of 7.62 NATO), seated, on the frame: a straight box 14.6 cm tall (its top y
// -0.0026 at the feed lips, z 0.4433 to 0.4991; its body's top y -0.0053, z 0.4239 to 0.5035; its bottom y -0.1482 at the back, -0.1300 at the front),
// 2.5 cm across (x -0.0126 to 0.0128), its back straight up and down (z 0.4239). In its own vertices' space (the bone's place not added), as
// HeldMagBones::boxMin and boxMax keep it.
inline constexpr float kBoxMin[3] = {-0.0126f, -0.2321f, 0.0651f}, kBoxMax[3] = {0.0128f, -0.0864f, 0.1447f};
// The well: its mouth (the receiver's underside, the inner walls x +-0.0131) slopes from y -0.0654 at its back (z 0.4214) to -0.0537 at its front
// (z 0.5054); straight down, the magazine's top clears the mouth's back after 6.0 cm (its body's top at the back, y -0.0053 at z 0.4239, to the mouth
// there, -0.0651; the feed lips' back, -0.0026 at z 0.4433, to -0.0624): the mouth. Its middle below the well: y -0.100 (from the mouth, -0.0595 at
// z 0.4637, to the bottom's middle, -0.1405), z 0.4637: where the hand takes it (grab).
inline constexpr float kTop[3] = {0.0f, -0.0026f, 0.4637f};
inline constexpr float kGrab[3] = {0.0f, -0.100f, 0.4637f};
inline constexpr float kHook[3] = {0.0f, -0.0053f, 0.5035f};  // its top's front corner
inline constexpr float kMouth = -0.060f;
// Its magazine release: a button on each side above the trigger guard's front (the ring on the left at (0.0216 -0.0079 0.3946)): X drops the magazine
// (handmag::Gun::button), the hand can take it straight down too. On the middle, as every row's: the release's place behind the well.
inline constexpr float kRelease[3] = {0.0f, -0.0079f, 0.3946f};
// The M416's magazine hold (pouch.cpp's, its grab (0 -0.11 0.43)) moved onto this one's grab: DERIVED, a stand-in for the hand fitted round its own
// magazine (tools/magfit.cpp, from its own reload's hand on it: docs/research/scar-h.md 10.2 step 5).
inline constexpr float kM416Grab[3] = {0.0f, -0.11f, 0.43f};
inline constexpr float kHandOffset[3] = {kGrab[0] - kM416Grab[0], kGrab[1] - kM416Grab[1], kGrab[2] - kM416Grab[2]};

// Its charging handle (sidehandles.h's SCAR-H row): the slide's knob on the LEFT, a round post 9.6 mm across (y 0.0534 to 0.0630, z 0.5504 to 0.5599)
// from the receiver's side (x 0.0114) to its cap (0.0296), riding the carrier (the same bone: the real gun's handle reciprocates). The hand closes on its
// outer half: (0.025 0.0582 0.5552), the cap's middle 4.6 mm in. It runs in a channel along the receiver's left (x 0.0076 to 0.0101, y 0.054 to 0.062)
// from z 0.407. MEASURED (the Guillotine run, 2026-12-02): how far the game draws it. Its own reloads never pull it (both end on the bolt release,
// below), but its fire cycles it: in its recording while firing (build\survey\SCARH_dry.bin) bone 2 rides back 12.6 to 14.08 cm with each of 8 rounds (z
// 0.1525 to 0.0117 at the deepest, at +32 to +79 ms, home by +170 ms, x and y unchanged), and its empty reload holds it 14.1 cm back (z 0.0112) from the
// last shot till 2.17-2.20 s after it: its travel 0.141 (the stand-in before, 11.0 cm, was the stroke that opens the port). At full travel the knob's rear
// face (z 0.5504) stands at 0.4094, 2.4 mm ahead of its channel's end (0.407): scarhtest T1, R1.
inline constexpr float kKnob[3] = {0.025f, 0.0582f, 0.5552f};
inline constexpr float kHandleTravel = 0.141f;
inline constexpr float kPortRear = 0.396f, kCarrierFront = 0.5062f;
// Its bolt holds open on an empty magazine (the real gun's, and its own empty reload's: the bolt slammed home at 2.18 to 2.30 s with no handle pulled,
// below): handmag::Gun::boltCatch. UNMEASURED: the bolt release's place, where the game's left thumb goes in its empty reload (2.05 to 2.25 s; the
// catalogue's IMFDB note: the thumb doesn't quite reach it). The mesh has no part of its own for it. DERIVED stand-in where the real gun has it: the
// receiver's left side at the well's back wall (the seam at z 0.4056), above the magazine release, 1.8 cm over the button: (0.021 0.010 0.400).
inline constexpr float kBoltRelease[3] = {0.021f, 0.010f, 0.400f};

// Its magazine and handle by hand (handmag.h), every place above: a button gun (X drops it; the hand takes it straight down the well, 6 cm to clear the
// mouth's back), its bolt held open on an empty magazine (sent home at the release, or by the handle), its handle a knob on the LEFT, forward, on the
// slide bone, drawn straight back. No fitted hands yet: on the magazine the M416's hold moved onto this one's middle below the well (hold null, its
// handOffset), on the knob a fist with the real wrist (leverHold null), either hand (the right's the left's mirrored about the magazine's middle; on the
// knob, off the gun's middle, a fist with the real wrist too). Nothing knocks it out (a button gun: noKnock false, no back edge, as the M4A1's).
inline constexpr handmag::Gun kMag{.top = {kTop[0], kTop[1], kTop[2]}, .grab = {kGrab[0], kGrab[1], kGrab[2]}, .paddle = {kRelease[0], kRelease[1], kRelease[2]},
                                   .hook = {kHook[0], kHook[1], kHook[2]}, .mouth = kMouth, .lever = {kKnob[0], kKnob[1], kKnob[2]},
                                   .leverTravel = kHandleTravel, .rockIn = 0.0f, .handOffset = {kHandOffset[0], kHandOffset[1], kHandOffset[2]},
                                   .button = true, .boltCatch = true, .release = {kBoltRelease[0], kBoltRelease[1], kBoltRelease[2]}};

// UNMEASURED: its reload's hands and places (its own reloads recorded: build\survey\SCARH_partial.bin and SCARH_empty.bin, docs/research/scar-h.md
// 10.2 step 5): the hand fitted round its magazine (tools/magfit.cpp: kMag's hold and fingers), the left thumb at the bolt release (kBoltRelease), the
// magazine's way out and in, and the handle's travel (kHandleTravel, from 10.2 step 4's recording of its fire). Till they are, skin.cpp refuses its
// magazine, handle and bolt by hand (HeldKind::reloadUnfitted) but for kStandInReload below. Set true only with those rows in: the hand on the magazine
// must then be its own fitted hold (below), and skin.cpp's UnfittedRowsRefused refuses any magazine without one whatever this says.
inline constexpr bool kReloadMeasured = false;
// ON FOR PLAYERS since 2026-12-03: its magazine, handle and bolt by hand on the stand-ins above till its own reload is recorded (the owner, after
// playing Guillotine with "scarh 1": "come on, man ... I expected to be able to reload it myself manually. And I want these levers to work too").
// skin.cpp's HeldKind::standInReload (the SCAR-H's row alone, a static_assert) lets HeldMagGun give its magazine in play: X drops it, the hand takes it
// straight down the well and a fresh one goes up into it, the mod counts its rounds (no reload by itself: the hidden round), the bolt holds open on an
// empty magazine and the release or the handle drawn all the way sends it home; its line says what is the game's, what its mesh's, what a stand-in.
// False: its reload the game's own again (as before 2026-12-03; "unfitted 1" still works it for a test).
inline constexpr bool kStandInReload = true;
static_assert(!kReloadMeasured || (kMag.hold != nullptr && kMag.fingers != nullptr),
              "the SCAR-H's reload measured: its magazine's hand is its own fitted hold (tools/magfit.cpp from SCARH_partial.bin / SCARH_empty.bin)");

// Its reloads, by its own waves (gamesounds --wav scar-h/scar-h_reload; 10 ms levels, not heard; the bones' times aren't known: never recorded):
//   short, 2.500 s (a magazine with rounds left; ReloadTimeBulletsLeft 2.1): the button 0.27, the magazine out 0.35 to 0.47 (-8.4 dB), the fresh one's
//   rattle 0.84 to 1.01, seated 1.52 to 1.65 (-0.4 dB, the loudest), the hand back 2.14.
//   long, 3.167 s (empty; ReloadTime 2.75): the button 0.35, out 0.44 to 0.62 (-3.3 dB), the fresh one 0.90 to 1.07, seated 1.57 to 1.70 (-0.2 dB), then
//   two clicks at 2.05 and 2.12 and the bolt home 2.18 to 2.30 (0.0 dB, the loudest): the bolt release, no handle (a handle's pull is two sounds, back
//   and home: the F2000's 2.74 to 2.87 and 2.91 to 3.07, the PDW-R's 2.63 to 2.75 and 2.82 to 2.93, in their long reloads only).
// The mod's clips (tools\gamesounds.cpp g_cuts): mag_out_scarh, mag_in_scarh, bolt_scarh its own; lever_scarh BORROWED: the SCAR-L's own side handle
// drawn back in its long reload (xp2_scar_l/scar-l_reload_long_wave 1.835 to 2.00, the cut the mod already makes as lever_scar_l): the same rifle's
// family, its handle on the same side, the SCAR-H's own reloads never pulling its handle.
inline constexpr double kShortWave = 2.500, kLongWave = 3.167;
inline constexpr double kMagOutFrom = 0.255, kMagOutTo = 0.500;   // short wave: the button and the magazine out
inline constexpr double kMagInFrom = 1.505, kMagInTo = 1.700;     // short wave: the fresh one seated
inline constexpr double kBoltFrom = 2.165, kBoltTo = 2.355;       // long wave: the bolt home
inline constexpr double kLeverFrom = 1.835, kLeverTo = 2.000;     // the SCAR-L's long wave: its handle drawn back

}  // namespace scarhrows
