// The MP7's rows (Weapons/MP7/MP7: the PLR's from Comrades' parking deck on; Kaffarov's, The Great Destroyer's, SP_New_York's and Night Shift's;
// lane-streetguns-1209, docs/research/street-guns.md), in one place: skin.cpp draws the gun by them (its kHeldKinds, HeldMagBones, kHeldParts and
// kHeldEyes rows), and tools/mp7test.cpp holds these very rows to the gun's own mesh, its recordings, its zoomed eye and its data, so an edit here is an
// edit the test sees.
//
// MEASURED IN THE GAME ON 2026-12-09 (Comrades' first checkpoint, nobody in the headset, the gun swapped in for the AS Val in Dima's hands: the main
// session's recordings build\survey\MP7_partial.bin, a burst then a tactical reload, MP7_empty.bin, fired dry, reloaded, two rounds, then a second
// reload, and MP7_zoom.txt, its draws scanned zoomed): the game's own hands at rest on it in Dima's arms (his gloves 9684/6759), its zoomed eye, its
// counts. Its draws and its mesh from the game's own files (tools\gamesounds.cpp --mesh weapons/mp7/mp7_1p_mesh, written into build\gamemesh\; the
// "skeleton" lines name each palette entry), its blueprint (gamesounds --dump weapons/mp7/: its firing data, its gun sway, its magazines' sockets).
// NOT MEASURED: its reload by hand. The swap carried the AS Val's unlock, so the game drew none of its magazines (its socket meshes come with its own
// unlocks): the game's own hands on its magazine, its way out of the grip and back, and its bolt release are not recorded (the runbook's Z2). Till they
// are, its magazine, handle and bolt by hand are refused (kReloadMeasured false: HeldKind::reloadUnfitted, its line naming kReloadDoc), and its reload is
// the game's own; its handle's travel and its release below are the mesh's alone (the critic's 9th: never in play on a guess).
//
// The game's own by default till its runbook passes (kOnByDefault below, false: with no "mp7" line in weapon.txt the game's own MP7, drawn flat at the
// view, as before this work; "mp7 1" gives the mod's, "mp7 0" the game's own again). The review of 2026-12-09: nothing of it had run in the game, and a
// default on would have put it in every player's hands in a build cut before its runbook (docs/research/street-guns.md 1.2).
//
// Places are on the gun's frame bone (palette entry 3, the skeleton's Wep_Root: receiver, grip, barrel): x to its left, y up, z to the muzzle, metres.
// The colour draw's palette (24186/0, vertices 48 bytes): 0 the T handle (Wep_Slide: the charging handle at the back of the receiver, its bar across
// at z 0.186 to 0.193), 1 the stock (Wep_Extra: the folding stock, its bone turned 90 degrees about x at rest), 2 the trigger, 3 the frame. The depth
// pass (24294/24294) has the same four in the same order. Its irons' two dots are a draw of their own after the body, 108/24186, on the frame (its
// palette's one entry). One buffer: 97176 index bytes (48588 indices: 24186 + 108 of colour, then 24294 of depth), 474528 vertex bytes
// (shaperecipes.h's row). No other held row has 24186 or 24294.

#pragma once

#include <cstddef>

#include "handmag.h"

namespace mp7rows {

// Whose MP7 it is with no "mp7" line in weapon.txt: true the mod's ("mp7 0" gives the game's own back), false the game's ("mp7 1" gives the mod's). The
// ONE place it is set (as asvalrows::kOnByDefault, the AS Val's review of 2026-12-09): skin.cpp's g_mp7 starts from it, its reset with no weapon.txt
// goes back to it, a read with no "mp7" line takes it, and its change line says "the default" by it (tools/mp7test.cpp S1 holds all four to it and
// fails on any of them written as a bare true, false, 1 or 0). False till its runbook's steps pass in the game (docs/research/street-guns.md 7): its L
// steps (its hold, its dots' line aimed, the films in both eyes of its hold and its fire) and the street pickups; its magazine by hand waits for Z2
// besides (kReloadMeasured); then true, in this one line. A release made before then is built with it false (the owner's own build may carry it true
// meanwhile, or his weapon.txt "mp7 1").
inline constexpr bool kOnByDefault = false;

// Its draws (index count, start) and their bones.
inline constexpr unsigned kBody = 24186, kBodyStart = 0, kDepth = 24294;
inline constexpr unsigned kDotsCount = 108, kDotsStart = 24186;
inline constexpr unsigned kIndexBytes = 97176, kVertexBytes = 474528;
inline constexpr int kHandleBone = 0, kStockBone = 1, kTriggerBone = 2, kFrameBone = 3;
// The skeleton's bones at rest on the frame (MEASURED: the recordings' still frames, every bone the same in both to 0.1 mm and 0.01 degrees; nothing of
// the gun moves in either recording but the trigger as it fires). The stock's bone turned 90 degrees about x (its rows 1 0 0 / 0 0 -1 / 0 1 0: the
// blueprint's own turn of Wep_Extra); the others only moved. mp7test --rest writes them into the dumps' palettes.
inline constexpr float kHandleRest[3] = {0.0f, -0.044864f, -0.204140f};
inline constexpr float kStockRest[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.201388f, 0.0f, 1.0f, 0.0f, 0.050112f};
inline constexpr float kTriggerRest[3] = {0.0f, 0.044840f, 0.174685f};

// Its magazines: sockets of their own (each its own buffer; their bones Wep_Mag and Wep_Mag_Ammo, which the body's palette doesn't have), from its
// unlocks (the blueprint's Mesh3pTransforms seat them inside the grip, raked 13.9 degrees, flush with its heel). The regular one (20 rounds;
// weapons/mp7/mp7_regularmag_1p_mesh: drawn with Weapons/Common/NoSecondaryAccessory, U_MP7_Silencer or U_MP7_Flash_Suppressor): its rounds 468/0
// (their palette Wep_Mag_Ammo, Wep_Mag: the rounds 0), the magazine 576/468 (Wep_Mag, Wep_Mag_Ammo: the magazine 0), its depth pass 1044/1044 (the
// rounds 0, the magazine 1); 4176 index bytes, 22944 vertex bytes. The extended one (40 rounds; U_MP7_ExtendedMag: Night Shift's kit, with the
// silencer, and the Kaffarov MERC's): the magazine 816/0 (the magazine 0), its rounds 468/816 (the rounds 0), its depth pass 1284/1284 (the magazine 0,
// the rounds 1); 5136 and 28384 bytes. skin.cpp's HeldMagBones: the regular one's draws its part, rounds and part depth; the extended one's its alt
// draws on the same bones (partRequired: the hand works only the regular one, and only once its draws come).
inline constexpr unsigned kRoundsCount = 468, kRoundsStart = 0, kMagCount = 576, kMagStart = 468, kMagDepthCount = 1044, kMagDepthStart = 1044;
inline constexpr unsigned kMagIndexBytes = 4176, kMagVertexBytes = 22944;
inline constexpr int kMagBone = 0, kRoundsBone = 0, kDepthMagBone = 1, kDepthRoundsBone = 0;
inline constexpr unsigned kExtMagCount = 816, kExtMagStart = 0, kExtRoundsCount = 468, kExtRoundsStart = 816, kExtDepthCount = 1284, kExtDepthStart = 1284;
inline constexpr unsigned kExtIndexBytes = 5136, kExtVertexBytes = 28384;
inline constexpr int kExtMagBone = 0, kExtRoundsBone = 0, kExtDepthMagBone = 0, kExtDepthRoundsBone = 1;
// Their seats on the frame (the blueprint's Wep_Mag and Wep_Mag_Ammo: turned 13.9 degrees about x, bottom back, as the grip is raked), and the
// magazines in their own vertices' space (the regular one 8.5 cm of it, the extended one 15.9).
inline constexpr float kMagRest[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.97058f, 0.240777f, 0.0375726f, 0.0f, -0.240777f, 0.97058f, 0.183243f};
inline constexpr float kRoundsRest[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.97058f, 0.240777f, 0.0809291f, 0.0f, -0.240777f, 0.97058f, 0.169557f};
inline constexpr float kBoxMin[3] = {-0.0117f, -0.1785f, 0.0754f}, kBoxMax[3] = {0.0117f, -0.0936f, 0.1313f};
inline constexpr float kExtBoxMin[3] = {-0.0117f, -0.2527f, 0.0725f}, kExtBoxMax[3] = {0.0117f, -0.0936f, 0.1313f};

// Its row in ClearRifleSpread's table (its own GunSwayData: standing base 1 to 7, moving 1.5, jumping 7, sprinting 3, both vaults 2.5, 0.06 a shot
// each; its recoil 10, 0.12 a shot, -0.45 to 0.45 sideways, 10, 20; zoomed 0.5 to 3 both; crouched and prone 1 and 1.25: tools/recoil/stances.tsv),
// its collision shape's name (shaperecipes.h) and its bullets' speed (its ShotConfigData's InitialSpeed: 390 m/s, no other gun's: bulletspeed.h's 4.6x30
// row). 21 rounds as the game counts them (20 and one).
inline constexpr size_t kSpreadRow = 23;  // after the SG 553's (22): skin.cpp's street chain asserts it is sg553rows::kSpreadRow + 1
inline constexpr const char* kShape = "mp7";
inline constexpr float kSpeed = 390.0f;

// Its sights: its irons' two dots' line (its body's own dots draw, 108/24186 on the frame: the front post's dot, 13 vertices about (-0.0001 0.0556) at
// z 0.4434, the rear sight's two, 13 each about x -0.0031 and 0.0031 at y 0.0556, z 0.2266: their middle (0 0.0556): level, centred: up 0, right 0), at
// the muzzle's distance: where its bullets start. MEASURED: the game's zoomed eye on it (MP7_zoom.txt: "the view in its bone 3: eye (0.000 0.056 0.074),
// forward (-0.0018 0.0007 1.0000)", one sample, its 0.10 degrees left and 0.04 up inside the sway, as the AS Val's single sample was taken along z) lies
// 0.4 mm off that line: the critic's 11th, an eye on the two dots within 1.5 mm (mp7test M3). The scan was taken with the AS Val's unlock carried, but
// the MP7's irons are its body's own mesh (no socket of theirs), drawn whatever sight the kit carries: the eye looked through these very dots.
// kEyeZ: the eye's z on the frame; kRearZ: the first of the gun within 1 cm of the line forward of the eye, its rear sight's ears (its mesh).
inline constexpr float kUp = 0.0f;
inline constexpr float kRight = 0.0f;
inline constexpr float kSights[3] = {0.0f, 0.0556f, 0.5576f};
inline constexpr float kRearDotZ = 0.2266f, kFrontDotZ = 0.4434f, kRearDotX = 0.0031f;
inline constexpr bool kEyeMeasured = true;
inline constexpr float kEyeZ = 0.074f, kRearZ = 0.2085f;
inline constexpr float kScanEye[3] = {0.0f, 0.056f, 0.074f}, kScanForward[3] = {-0.0018f, 0.0007f, 1.0f};  // MP7_zoom.txt's line, bone 3
// Its muzzle: the barrel's front (the mesh: the frame's furthest vertices, z 0.5576, its last centimetre's middle (0 -0.0009)). Its data's 1p flash
// (at (0 -0.0003 0.5214), 3.6 cm inside it).
inline constexpr float kMuzzle[3] = {0.0f, -0.0009f, 0.5576f};
inline constexpr float kDataFlash[3] = {0.0f, -0.0003f, 0.5214f};
// Its ejection port: its 1p shell effect's place (at (-0.0112 -0.0017 0.3087), unturned, turned 9 degrees about y zoomed), on the receiver's right
// above the grip. Its brass the 9 mm's (casings.h's nearest of its four kinds to the 4.6x30: FLAGGED in casings.cpp's row).
inline constexpr float kPort[3] = {-0.0112f, -0.0017f, 0.3087f};
inline constexpr float kPortTurn[3] = {0.0f, 0.0f, 0.0f};
inline constexpr float kPortZoomTurn[3] = {0.0f, 9.0f, 0.0f};

// MEASURED: where the game's palms rest on it, on its frame: Dima's gloves' right hand's root (its entry 7) and left palm (its entry 4) with skin.cpp's
// palm points, the median of the still frames before the first shot in both recordings (spread 0.1 mm; mp7test R1): the right on its grip, the left
// on the receiver's front under the barrel (the vertical fore grip folded away). The hands take the gun by them at once (palmsLearned false).
inline constexpr bool kPalmsMeasured = true;
inline constexpr float kRightPalm[3] = {-0.0463f, -0.0852f, 0.2509f}, kLeftPalm[3] = {0.0452f, -0.0627f, 0.4783f};

// Its kick: kick.tsv's physics row (0.5 cm back, 0.5 degrees up) as before: its recordings' first round is cut by the second's count 31 ms on
// (MP7_partial.bin) and 16 ms on (MP7_empty.bin: two rounds counted 16 ms apart), so no first round of its own is there to read (0.48 cm and 0.41 degrees
// at 16 ms, already the second's). The runbook's Z3 records a single shot. Its held fire is its recordings' (2.78 cm in MP7_partial.bin), not used.
inline constexpr bool kKickMeasured = false;
inline constexpr int kKickCutMs = 31;

// Its magazine by hand (handmag.h), the mesh's places: a magazine button (the paddle at the grip's heel: X drops it, as the F2000's), a magazine deep in
// the grip that nothing knocks out, a bolt that holds open on an empty one (the release on the receiver's left above the grip). Seated: its top's middle,
// where the hand takes it (its base, out of the heel), its top's front corner, how far its top goes down the grip to clear the heel (along its own rake:
// skin.cpp's well by shape, X's drop), the T handle's bar's middle and its travel, the release. NOT IN PLAY: its hands aren't fitted (no hold: the
// M416's would stand in, which UnfittedRowsRefused never lets a player have), its way out of the grip isn't recorded (no BoxWay: the runbook's Z2), the
// handle's travel and the release are the mesh's (DERIVED: the T bar's slot in the receiver's back, 6 cm; the release where the real gun has it).
inline constexpr float kTop[3] = {0.0f, -0.0304f, 0.3108f};
inline constexpr float kGrab[3] = {0.0f, -0.104f, 0.319f};
inline constexpr float kHeel[3] = {0.0f, -0.110f, 0.293f};
inline constexpr float kHook[3] = {0.0f, -0.0217f, 0.3332f};
inline constexpr float kMouth = -0.078f;
inline constexpr float kLever[3] = {0.0f, 0.0313f, 0.1893f};
inline constexpr float kLeverTravel = 0.06f;
inline constexpr float kBoltRelease[3] = {0.0188f, -0.008f, 0.310f};
inline constexpr handmag::Gun kMag{.top = {kTop[0], kTop[1], kTop[2]}, .grab = {kGrab[0], kGrab[1], kGrab[2]}, .paddle = {kHeel[0], kHeel[1], kHeel[2]},
                                   .hook = {kHook[0], kHook[1], kHook[2]}, .mouth = kMouth, .lever = {kLever[0], kLever[1], kLever[2]},
                                   .leverTravel = kLeverTravel, .rockIn = 0.0f, .handOffset = {0.0f, 0.0f, 0.0f}, .hold = nullptr, .fingers = nullptr,
                                   .button = true, .noKnock = true, .back = {}, .leverHold = nullptr, .leverFingers = nullptr, .boltCatch = true,
                                   .release = {kBoltRelease[0], kBoltRelease[1], kBoltRelease[2]}};
// Its reload by hand waits for its own recorded reload (Z2): never true while its hold, its way, its handle or its release are guesses (the critic's
// 9th). False: skin.cpp's row refuses it (reloadUnfitted), its line naming kReloadDoc (kMp7Bones' reloadDoc).
inline constexpr bool kReloadMeasured = false;
inline constexpr const char* kReloadDoc = "docs/research/street-guns.md, the MP7: the runbook's Z2 records it";
static_assert(!kReloadMeasured || (kMag.hold != nullptr && kMag.fingers != nullptr && kMag.way != nullptr),
              "the MP7's reload measured only with its own fitted hold and its own way (Z2's recordings)");

// Its counts (MEASURED, the recordings): MP7_partial.bin 21 down to 13 by 2.188 s, full again (21) at 6.719 s; MP7_empty.bin 21 down to 0 by 4.0 s, 20
// at 4.891 s (none chambered by the game's count), two rounds at 5.516 and 5.594 s (20 to 18), then the second reload's 21 at 10.172 s.
inline constexpr int kPartialFullMs = 6719, kEmptyReloadMs = 4891, kSecondReloadMs = 10172;

// Its reloads' waves (gamesounds --wav mp7_reload: mp7/mp7_reload_short_wave, 3.367 s, and _long_wave, 3.567 s): no cuts till its reload by hand is in.

}  // namespace mp7rows
