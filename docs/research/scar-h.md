# SCAR-H: a held gun, its magazine and its side handle by hand (Operation Guillotine)

Built 2026-12-02 offline, from the game's own files. **The SCAR-H has never been in the hands with the mod running, and nothing of this has
run in the game.** Every number below says where it comes from. Numbers only the game in play can give are marked UNMEASURED (section 3 says
what the code does with each). The rows are in `src\scarhrows.h` and `src\sidehandles.h`; `tools\scarhtest.cpp` holds them to the gun's own
mesh, and `tools\otherhandtest.cpp` runs its handle and magazine by either hand.

**On by default since 2026-12-03 (section 12).** The owner played it in the headset with `scarh 1` and approved its hold, handling and scope.
With no line (or `scarh 1`) it is the mod's; with `scarh 0` in `build\weapon.txt` the SCAR-H is a gun the mod doesn't know, exactly as before
this work: the game draws it, fires it and reloads it, and free hands, holsters, pickups and the hands' slot take it for a gun they don't know
(`skin::HeldBodyOn`, section 2; the 870 with `pumpbyhand 0` the same).

**Its reload by hand is the player's since 2026-12-03 (section 12.2), on the best fit there is.** Its own reload is still not recorded, so
`scarhrows::kReloadMeasured` stays false; `scarhrows::kStandInReload` (the owner's ask) lets its magazine, handle and bolt by hand run in play all
the same: from the game, its palms and its handle's travel (0.141 m); from its mesh, the magazine's box, grab, well and mouth, the knob and the
release's place; stand-ins, the hand on the magazine (the M416's hold moved onto it) and a fist on the knob. The 870's shells are as they were
(refused in play, `unfitted 1` for a test).

Where it is in the campaign: **Operation Guillotine** gives it in the kit's slot 0 (`UsHumanSpSoldier_SP_Bank`: `U_SCAR-H` + `U_SCAR-H_Acog`)
11 s after the mortar prompt, and at every start point after it, until the bridge's rift (the fade gives the M4A1 with its ACOG). **Kaffarov**
has the basement's pickup (RX01, foregrip, light) and drops. The kit's SCAR-H always carries the ACOG, so in Guillotine its iron sights are never
drawn.

In short:

- The SCAR-H is a held gun with the KH2002's layout of bones (trigger, magazine, slide, frame; its rounds a draw of their own), its magazine a
  straight box with a button (X drops it, the hand takes it straight down), its bolt held open on an empty magazine, and its charging handle a knob
  on the **left**, forward, riding the bolt carrier (one bone). The magazine, the bolt and the handle by hand are built and tested offline, but
  refused in play until its own reload's hands are fitted (above).
- **The side handle family** (the plan's "one side handle for the SCAR-H, F2000, PDW-R and USAS-12") shares only the handle by hand: each one's
  handle is its Wep_Slide bone, drawn straight back. **None of the three shares the SCAR-H's reload**: their own empty reloads pull their handles
  (no hold-open), the SCAR-H's closes the bolt with the release; and their magazines are other blocks. So only the SCAR-H is built; the other
  three's handle numbers are in `sidehandles.h`, each to be built with its own level (section 4). **The family is not whole yet:** the
  F2000's and the USAS-12's single knobs fit handmag's lever block as it is, but the PDW-R's bar stands out of both sides, and the block has one
  knob (`handmag::Gun::lever`). Taking each end by the hand on its side is not built (section 4: an open item).
- **The ACOG on the held SCAR-H and on the held M4A1 is already covered**: both guns' ACOG sockets name the M416's own two ACOG meshes with the
  same 4x zoom and ZoomRenderFov 15, so `kHeldSights`' ACOG row (`src\acog.h`) is their row, drawn on whichever held gun is drawn last
  (section 5). Recoil's eye at the sight stays refused on the SCAR-H till its zoomed eye is measured.
- **The 870's laser** (`U_870_Target_Pointer`): its module, side rail and beam are meshes on the gun's root (they ride a held 870 as its torch
  does); its dot is a spot light the game places on the game's own first-person gun, on the irons' line 1 m out. Moving the dot onto the held
  gun means moving a game entity each frame: not small, not built (section 6).

## 1. What the game's files give

Places are on the gun's frame bone (3, `Wep_Root`): x to its left, y up, z to the muzzle, in metres. Sources:

- **mesh**: `weapons/scar-h/scar-h_1p_mesh`, the first LOD of its MeshSet and its chunk, written as the mod's own dumps by `gamesounds --mesh`
  (`mesh_15030_0_*`, `mesh_312_15030_*`, `mesh_15342_15342_*`). Each vertex is on its bone's own place: the skeleton at rest added (`scarhtest --rest`
  writes those palettes).
- **sections**: each section's index count, start and bone list, read from the MeshSet (a scratch build of `gamesounds` that writes the MeshSet's
  bytes; the reader is the 870's lane's). The bone list is the palette's order of the weapon skeleton's bones.
- **skeleton**: `Animations/Skeletons/Weapon/WeaponSke01` (the game's own EBX, `gamesounds --dump skeleton`): its 25 bones' names, 1 `Wep_Root`,
  2 `Wep_Extra1`, 3 `Wep_Trigger`, 4 `Wep_Slide`, 7 `Wep_Mag`, 8 `Wep_Mag_Ammo` (a child of `Wep_Mag`), 9 to 11 `Wep_Physic1-3`, 20 and 21 the IK
  joints, 24 `Wep_Aim`.
- **bp**: the blueprint `Weapons/SCAR-H/SCAR-H` from the game's own files (`gamesounds --dump weapons/scar-h/`): its firing data, its sockets, its
  gun sway, its WeaponStateData's `Mesh3pTransforms` (the skeleton at rest), its zoom and offset modifiers.
- **waves**: its reload waves, decoded from the game's files by `gamesounds --wav scar-h/scar-h_reload`, levels in 10 ms windows (not heard).
- **anim**: its animation package `Animations/AntAnimations/SCAR_H` (a chunk of 84128 bytes): its clips' names only (the DCT data isn't decoded).

| What | Value | From |
| --- | --- | --- |
| Colour body | 15030 / 0 (5931 vertices, 48 bytes), palette `[3,7,4,1]`: bone 0 the trigger, 1 the magazine, 2 the slide, 3 the frame | sections |
| Rounds | 312 / 15030 (105 vertices), palette `[8]`: the top rounds under the feed lips (y -0.0168 to -0.0033) | sections, mesh |
| Depth pass | 15342 / 15342 (16 bytes), palette `[3,7,4,1,8]`: 0-3 as the colour's, 4 the rounds | sections |
| Buffers | 61368 index bytes, 339488 vertex bytes | MeshSet |
| Bones at rest | trigger (0, 0.0346368, 0.202407), magazine (0, 0.0838564, 0.358792), slide (0, -0.0189412, 0.152467), rounds (0, 0.111055, 0.358792), frame identity | bp |
| The gun | z 0.0136 (butt) to 0.8164 (the flash hider's end), x +-0.029 | mesh |
| Trigger | z 0.352 to 0.383, 5 mm thick | mesh |
| Magazine | a straight box: x -0.0126 to 0.0128, top y -0.0026 (lips), body's top y -0.0053 (z 0.4239 to 0.5035), bottom y -0.148 at its back, -0.130 at its front; 20 rounds | mesh, bp (MagazineCapacity 21) |
| Well's mouth | the inner walls (x +-0.0131) from y -0.0654 at z 0.4214 to -0.0537 at z 0.5054: straight down, the magazine's top clears it after 6.0 cm | mesh |
| Magazine release | a ring on the left above the trigger guard's front, (0.0216 -0.0079 0.3946) | mesh |
| Fire selector | a lever on the left, (0.02 -0.007 0.345) | mesh |
| Slide | a plate on the right, the carrier's side seen in the port (x -0.0178 to -0.0158, y 0.022 to 0.035, z 0.3844 to 0.5062), and the **charging handle's knob** on the left: a post 9.6 mm across (y 0.0534 to 0.0630, z 0.5504 to 0.5599) from x 0.0114 to its cap at 0.0296; one bone, so the handle rides the carrier | mesh |
| Handle's channel | a recess along the receiver's left (x 0.0076 to 0.0101, y 0.054 to 0.062) from z 0.407 forward | mesh |
| Ejection port | its shell effect `FX_ShellEjection_762` at (-0.0175323, 0.0283356, 0.444523), turned 9 degrees about y zoomed; the hole z 0.396 to 0.504, y 0.023 to 0.035 | bp, mesh |
| Muzzle | the flash hider z 0.770 to 0.8164 round (0 0.0263); its data's 1p flash (0, 0.0262, 0.7685), the fill-out flash (0, 0.027, 0.821) | mesh, bp |
| Iron sights | a mesh of their own (`scar_h_sight_1p_mesh`: 3228 / 0, the aiming dot 18 / 3228, depth 3246 / 3246), drawn only with no optic (the `NoOptics` socket); the rear aperture's hole (-0.0002 0.1038) in a plate at z 0.2830 to 0.2891, the front post's dot (0 0.1034 0.7334) in a ring hood: the line 0.05 degrees below z, y 0.1033 at the muzzle | mesh, bp |
| ACOG | its socket on `Wep_Root` at (0, 0.075571, 0.387195): `acog_scope_1p_mesh` 58FB1314 and `acog_zoom_1p_mesh` 818A3272 (the M416's own), `Aim_Default_4x`, ZoomRenderFov 15, ZoomedKickbackFactor 0.75 | bp |
| Firing | 600 rpm, auto, 21 (20 and one), 6 magazines, 420 m/s (`762x51mmNATO_Carbine`); ReloadTime 2.75 s, ReloadTimeBulletsLeft 2.1 s | bp |
| Gun sway | standing 2.5 to 7 degrees, 0.12 a shot (moving 3, jumping 7, sprinting 4, both vaults 2.5); recoil 10, 0.5 a shot, -0.2 to 0.2, 10, 13; zoomed 0.3 / 1.2 to 3; crouched 2 / 2.5; prone 1.5 / 2. No other gun's numbers are these | bp, `tools\recoil\stances.tsv` |
| Weight | 3.5 kg (the Mk 17 CQC's public figure; only the free hands' physics uses it) | public |
| Its clips | `DeltaFireLoop`, `ReloadClipFull`, `ReloadClipEmpty`, `Deploy`, `Undeploy`, `IdlePose`, `ZoomPose`, `ZoomOut`, `zoomInOut`, `SprintPose`, `FG_IdlePose` (twice), `BiPod_Pose`, `BiPod_ZoomPose`, `BiPod_Deploy`, `BiPod_UnDeploy` | anim |

**Its reloads**, by its own waves (its bones were never recorded, so no bones to time them by):

| Reload | Wave | What is heard |
| --- | --- | --- |
| Short (rounds left; 2.1 s in its data) | `scar-h_reload_short_wave`, 2.500 s | the button 0.27 (-12.9 dB), the magazine out 0.35 to 0.47 (-8.4), the fresh one's rattle 0.84 to 1.01, seated 1.52 to 1.65 (-0.4, the loudest), the hand back 2.14 |
| Long (empty; 2.75 s) | `scar-h_reload_long_wave`, 3.167 s | the button 0.35, out 0.44 to 0.62 (-3.3), the fresh one 0.90 to 1.07, seated 1.57 to 1.70 (-0.2), two clicks 2.05 and 2.12, **the bolt home 2.18 to 2.30** (0.0 dB at 2.26, the loudest), the hand back 2.58 to 2.69 |

No handle is heard in either: a handle's pull is two loud sounds, back and home (the F2000's long reload: 2.74 to 2.87 and 2.91 to 3.07; the
PDW-R's: 2.63 to 2.75 and 2.82 to 2.93; the SCAR-L's own, the same rifle's family: 1.84 to 1.98 and 2.39 to 2.55). The SCAR-H's empty reload
closes its bolt with the release (the catalogue's IMFDB note: the left thumb on it, not quite reaching it).

**The mod's clips** (`tools\gamesounds.cpp` g_cuts; cut and written from the game's files on 2026-12-02, `--sounds`: 4 of 4):

| Clip | Wave | Cut | Why |
| --- | --- | --- | --- |
| `mag_out_scarh` | short | 0.255-0.500 | the button and the magazine out |
| `mag_in_scarh` | short | 1.505-1.700 | the fresh one seated |
| `bolt_scarh` | long | 2.165-2.355 | the bolt release and the bolt home |
| `lever_scarh` | the SCAR-L's long (`xp2_scar_l/scar-l_reload_long_wave`) | 1.835-2.000 | BORROWED: its own reloads never pull its handle; the SCAR-L's own side handle drawn back (the cut the mod already makes as `lever_scar_l`) |

## 2. What the VR version does

**Held** (with `scarh 1`). The SCAR-H is held like every other gun in `kHeldKinds`, but its row is opt-in (`HeldKind::optIn = kOptInScarh`,
`skin.cpp`'s `KindOn`): without the word, `HeldKindNow` and `DrawHeldPart` pass it by and it is the game's own. Its palms are learned in play (a
second of the game's own hands at rest on it, kept through switches for the rest of the launch). Until then:

- It is drawn in the right hand on a stand-in grip, the game's own hands on it: the M4A1's measured rest (`scarhrows::kStandInRightPalm`,
  `kStandInLeftPalm`, held to the M4A1's row by a `static_assert`). Its pistol grip lies where the M4A1's does to the half millimetre at the palm's
  height (z 0.2585 to 0.3210 against 0.3215), and the M4A1's left palm lands 3.2 cm under its handguard (3.0 under the M4A1's own): scarhtest M3.
- The hands don't take it, and **its magazine isn't by hand nor counted by the mod**: `HeldMagGun` gives no gun for a row whose palms are learned
  until they are (new, `g_heldPalmsKnown`; every other gun bit for bit as before), so its trigger and its reload are the game's and no hidden round
  goes into its count meanwhile.

Once the palms are learned the hands take it (its trigger, its kick, its casings, its spread), but **its reload by hand stays refused** while its
row's `reloadUnfitted` is set (`!scarhrows::kReloadMeasured`): `HeldMagGun` gives no gun for it, so X sends the game's own reload, no hand takes
its magazine or its handle, the bolt isn't held open by the mod, and the mod doesn't count it (no hidden round). Said once in the log: "Held gun:
the SCAR-H's magazine, handle and bolt by hand wait for its own reload's hands ...". A `static_assert` (`UnfittedRowsRefused`) holds every held
row whose magazine has no fitted hand (`handmag::Gun::hold` null) to this refusal, so a guessed hand can't come into play by any row; another in
`scarhrows.h` lets `kReloadMeasured` be true only with a fitted hold. weapon.txt `unfitted 1` (a test word, logged when it changes) works the
block anyway, on the stand-in hands below, for the measuring session's scripted tests with nobody in the headset. (The same word lifts the 870
MCS's refused shells by hand, its hand on a shell not fitted either: `r870.md` section 2.)

**With `scarh` off** it is a gun the hands don't know everywhere, not only in skin: `skin::HeldBodyOn(body)` is false for an opt-in row whose
word is off, and `hands.cpp`'s `ProfileIdOfRow` (holsters' slots, a take's swap, the switch's other gun) and `ammo.cpp`'s hand gun bit (the
hands' slot when nothing is drawn) ask it. Without that, the SCAR-H's recoil row (body 15030, shape `scarh`) and its `gunbodies.h` body made it a
known gun there while skin never drew it as one: a hand's take of a SCAR-H landed as a known gun's and waited 1.5 s for an arrival that never
came (its slot's key pressed if the game didn't raise it), and a squeeze at its shoulder pressed key 1 where "the hands don't know it yet" was
said before. The 870 had the same gap with `pumpbyhand 0` since its merge; it is closed with this. (scarhtest S2.)

The tables:

- `kHeldKinds`, built from the rows, and `kScarhBones` (its magazine's bones: colour 1, rounds 312/15030 on their bone 0, depth seats 1 and 4, the
  lever bone 2, its box).
- `scarhrows::kMag` (handmag's row): top, grab, release, front corner, mouth 6.0 cm, the knob on the left, its travel 11.0 cm, a button gun with a
  bolt catch and its release, no fitted hands yet (the M416's magazine hold moved onto its grab, a fist with the real wrist on the knob): refused
  in play till fitted (above), run by `unfitted 1` and by the offline tests.
- `kHeldParts`: its irons' three draws (with a bare SCAR-H they ride it from its first draw).
- ClearRifleSpread row 18 (`scarhrows::kSpreadRow`, after the 870's 17): its own gun sway, its hip scatter made its zoomed one, only while it's the
  mod's held gun (its numbers are no other gun's).
- The well's slide for a magazine let go of in it (`-scarhrows::kMouth`).
- `gunprofile.h`'s name, `casings.cpp`'s row (7.62 brass at its port, the G3A3's throw), `loose.cpp`'s magazine (0.25 kg empty, 24 g a round, 20),
  `gunbodies.h`'s body (gunbodyfit: 3.5 kg, 22 hull points, its knob's cap one of them), `shaperecipes.h`'s collision shape (`scarh`: the magazine
  and the slide left out, the trigger kept at rest; 53 x 104 x 301 cells), `recoilguns.h`'s row (kick.tsv: body 15030, shape `scarh`).
- `gamesounds.cpp`'s four clips (above).

What follows (the magazine, the bolt, the handle) is the block as the offline tests run it, and as the game runs it with `unfitted 1` now, or
once its own reload's hands are fitted (`kReloadMeasured`):

**The magazine** (handmag.cpp's button block, as the M4A1's):

- X drops it (the gun's button). The hand takes the seated one at its middle below the well (either hand: the right's hold the left's mirrored
  about the magazine's middle) and draws it straight down; it's free once its top clears the mouth's back: 6.0 cm (scarhtest B1: free at 6.7 cm of
  the hand's draw).
- A fresh one from the belly goes home by itself near the empty well (the magnet), straight up (B2).
- Nothing knocks it out (a button gun).

**The bolt** (handmag's `boltCatch`, reload.cpp's release, as the M4A1's): run dry, the bolt holds open and the trigger fires nothing ("Held
magazine: it's run dry: a new magazine, then the lever"); the glove on the release on the receiver's left sends it home ("the bolt release
slapped: a round chambered"), or the handle drawn back past half its travel and let go does.

**The handle** (handmag's lever block): the knob on the gun's left at (0.025 0.0582 0.5552), taken by the trigger or the grip of the hand not on
the pistol grip, over the top or from below (a fist with the real wrist: no fitted hand yet), drawn straight back up to 11.0 cm, let go: it
springs home and chambers a round past 5.5 cm (B3: either hand; otherhandtest h1, h5, h7, h9, h10: the right and the left, over and under, the
gun held by its front alone, the front's own take never taken for the handle, the regrip's contest). Drawn by the game (its fire clip, if it
cycles the slide) the knob moves as the game moves it; drawn by the hand, `PullLever` moves the slide bone (the carrier's plate in the port
with it).

**Either hand.** Every part of it by either hand (above). The lefty case is the generic one: the gun in the left, the right works the magazine
and the handle.

**The holster.** Nothing new: the kit gives it 11 s after the mortar prompt on no shoulder ("kitguns none", as the owner played the kits); put
away at the right shoulder by a hand, it's the primary there from then on (`holster.h`).

**The ACOG on it**: section 5.

## 3. What isn't measured, and what the code does instead

All of it is in use only with `scarh 1` (off by default: the game's own SCAR-H). The reload's derived stand-ins (the handle's travel, the
release's place, the hand on the magazine and on the knob) are **refused in code** even then: they run only under the test word `unfitted 1`,
for the measuring session to set beside the game's own (section 10.2), and are replaced from those recordings, with `kReloadMeasured` set,
before the owner's own try (10.4). The kick is the one stand-in in play with `scarh 1`: design 6's physics placeholder, as for every gun not yet
recorded (the owner's rule: every gun its own kick, never none).

| Row | UNMEASURED because | What the code does | What measures it |
| --- | --- | --- | --- |
| Palms at rest | only the game's hands in play show them | Learned in play (`HeldKind::palmsLearned`); the hands take the gun, and its magazine is by hand and counted, only then. Till then drawn on the M4A1's measured rest ("Held gun: the SCAR-H's palms aren't measured ... (the M4A1's measured rest) ...") | the log line "Held gun: the game's palms rest on it at right (...), left (...)" |
| Zoomed eye | the game's zoomed camera on the gun (its ZoomPose clip and offsets) | No `kHeldEyes` row (`HeldKind::eyeUnmeasured`): `skin::Sight` gives recoil no eye ("Recoil: the SCAR-H's zoomed eye isn't measured"), with the ACOG on it too | a drawscan held zoomed (the ACOG's 17.2 FOV) |
| Kick in the hands | its fire clip, in play | kick.tsv size `physics` (2.1 cm, 2.5 degrees: 2.2 cm back and 2.6 degrees up a shot), its climb and sideways its data's | allrec while firing: `SCARH_dry.bin`, then `recorded` |
| Its reload's hands, together | none of its reloads recorded | REFUSED in play (`reloadUnfitted`, `HeldMagGun`): its reload the game's own, uncounted by the mod; the rows below run only under `unfitted 1` | 10.2 steps 4 and 5, then `kReloadMeasured` true |
| The handle's travel | its own reloads never pull it; its fire clip may cycle it | DERIVED (`unfitted 1` only): 11.0 cm, the carrier's front from home (0.5062) past the port's rear (0.396); a round chambered past 5.5 cm | the same recording: bone 2's z per shot |
| Whether the game cycles the handle at each shot | `DeltaFireLoop`'s channels aren't decoded | `kickLever` 0: drawn as the game draws it | the same recording; if bone 2 never moves, `kickLever` = the travel (the RPK's way) |
| The bolt release's place | the mesh has no part for it; its empty reload's thumb | DERIVED (`unfitted 1` only): the receiver's left at the well's back wall, 1.8 cm over the magazine release: (0.021 0.010 0.400) | allrec of its empty reload (10.2 step 5): the left thumb at 2.05-2.25 s |
| The hand on the magazine | its own reload's hand never recorded | DERIVED (`unfitted 1` only): the M416's hold moved onto its grab (`handOffset` 0, 0.010, 0.0337); it doesn't fit this magazine (scarhtest B4: the hand's middle at z 0.417, 6.6 mm behind the magazine's back face at 0.424, and 2.1 cm out from its side) | the same recordings, `tools\magfit.cpp` (`kMag`'s `hold` and `fingers`) |
| The hand on the knob | never pulled by the game | a fist with the real wrist (`leverHold` null), the generic table-less hand (`unfitted 1` only) | **open**: no game animation pulls the SCAR-H's handle; its hand is the owner's say (the fist, or a fitted hand from another gun's side-handle pull) before `kReloadMeasured` |
| Its magazine's way out and in | never recorded | straight down and up (button block; `unfitted 1` only) | the recordings: bone 1's path |
| The handle held back with the bolt | whether the game shows the knob back when empty (its own empty reload begins with the bolt open) | not drawn back: the knob home while the bolt is held open (the release, or a pull and let go, sends it home) | the empty reload's recording: bone 2 at its start |

**Not done:**

- The handle isn't drawn back while the bolt is held open (above): a reciprocating handle would be. Drawing it back needs the hand's take at its
  drawn place too (handmag takes a knob at its home place): a change to the module, left till the recording shows the game's own.
- Its hip scatter: ClearRifleSpread's row is its own, but the data is shared with enemies carrying a SCAR-H (Kaffarov) while it's the held gun,
  as every gun's is (the catalogue's open decision).
- The game's own fire clip and its own reload sounds play as the game plays them.
- Its kick is a placeholder till it is recorded.
- A checkpoint can make a magazine's rounds (as every gun's).
- Turned off while counted (`scarh 0`, or `unfitted 0` before `kReloadMeasured`, with it in hand and counted by the mod), its hidden round stays
  in the game's count: one round more till the next magazine. While its reload is refused the mod never counts it, so a `scarh` change then
  leaves nothing behind.

## 4. The side handle family: which guns really share the SCAR-H's handle and reload

Read from each gun's own mesh, blueprint and reload waves (`src\sidehandles.h`, held to the meshes by scarhtest F1 and T2):

| Gun | Handle (its Wep_Slide) at rest | Rides the carrier | Its own empty reload | Its magazine | Verdict |
| --- | --- | --- | --- | --- | --- |
| SCAR-H | a knob on the left, x 0.0114-0.0296, y 0.053-0.063, z 0.550-0.560 | yes (one bone with the carrier's side in the port) | the bolt release (2.18-2.30 s), the handle never pulled | straight box ahead of the grip, its own bone, a button both sides (block C) | **built** (its reload by hand refused in play till fitted: section 2) |
| F2000 | a paddle on the left, forward on top, x 0.027-0.057, y 0.038-0.062, z 0.498-0.580 | no (a part of its own) | the handle back 2.74-2.87, home 2.91-3.07 | behind the grip (bullpup), its own bone, released in the grip, pulled out by hand (block B) | not yet: Comrades, Kaffarov |
| PDW-R | a bar across the front top, out of both sides, x -0.031-0.030, y 0.019-0.036, z 0.509-0.528 | no | the handle back 2.63-2.75, home 2.82-2.93 | behind the grip, a mesh of its own (a socket's, 20 or 30), a button (block B) | not yet: Kaffarov |
| USAS-12 | a knob 5.4 cm out of the forearm's left, far forward, x 0.004-0.054, y 0.028-0.043, z 0.734-0.748 | no | the knob back 2.48-2.66, home 2.97-3.11 (its short reload: a pat at 2.43, no pull) | ahead of the grip, a mesh of its own with its shells (as the Saiga 12K's), a button (block C) | not yet: Kaffarov |

What they share is the handle by hand: a handle forward on the side, drawn straight back and let go: handmag's lever block as it is (the knob,
its travel, the over or under fist, either hand: otherhandtest h1 runs every gun's). For three of the four nothing new is needed in the block:
the SCAR-H's, the F2000's and the USAS-12's handles are single knobs on the left, as the G3A3's and the UMP-45's are. Each needs its own numbers
(in `sidehandles.h`) and its travel recorded (the F2000's, the PDW-R's and the USAS-12's from their own empty reloads).

**The PDW-R's handle is the exception, and it is not built.** Its bar stands out of both sides of the gun (3 cm each way), and either end can be
pulled. `handmag::Gun` has one knob (`lever`): a right hand working the handle would have to reach across the gun to the bar's left end, as a
fist with its real wrist (handmag's rule for the right on a knob off the gun's middle). It needs a second knob, the hand on each side taking the
end on its side (each end the other's mirror about the gun's middle). That is a change to handmag.cpp's lever take, which every gun with a lever runs, made for a gun that has
no held row yet. So it was left for the PDW-R's own build (Kaffarov), with its numbers already in `sidehandles.h` (`left` and `right` both set,
the bar's ends at x -0.0305 and 0.0301). **Open item for the main session or the owner**: build the two-sided knob now, ahead of the PDW-R, or
with it. Until then the family is whole for its single-knob guns, not for the PDW-R.

What they don't share is the reload: the SCAR-H holds its bolt open and its own empty reload closes it with the release; the other three are
racked after every empty magazine (no hold-open), their own reloads pulling the handle. Their magazines are other blocks too (the F2000's pulled
out behind the grip, not drop-free; the PDW-R's and the USAS-12's meshes of their own). None of the three is in Guillotine. By the owner's rule
(a mechanic family built whole the first time one of its guns is needed) the family's shared part is its handle. That block exists for the
single knobs; the PDW-R's two-sided bar is the open item above. Each gun's row waits for its own level, with its magazine block, its palms and
its recordings.

(The SCAR-L, Close Quarters' rifle, not in the campaign: its own empty reload pulls its side handle, 1.84 s. The SCAR-H's lever clip borrows it.)

## 5. The ACOG on the held SCAR-H and on the held M4A1

| | SCAR-H (kit) | M4A1 (after the bridge) | The ACOG row (`acog.h`, the M416's, the M249's and the G3A3's) |
| --- | --- | --- | --- |
| Meshes | `acog_scope_1p_mesh` 58FB1314, `acog_zoom_1p_mesh` 818A3272 | the same | the same (its six draws 9273/12, 9273/9594, 72/9285, 12/0, 129/9357, 108/9486) |
| Zoom | `Aim_Default_4x`: FOV 17.2, 3.44x | the same | 3.44 |
| Its marks' projection | ZoomRenderFov 15 | 15 | `scopemarks::kAcog` baked at 15 |
| Socket on Wep_Root | (0, 0.075571, 0.387195) | (0, 0.0549536, 0.395113), and the M16 front sight mesh (`m16_sight_1p_mesh`) at (0, 0.0572774, 0.736933) with it | where the game puts it on the gun |
| Its glass on the gun | (0.0001 0.1073 0.3199), 3.5 mm over where the irons' line would be there (the irons aren't drawn with it) | (0.0001 0.0866 0.3278) | its eyepiece (0.0001 0.0317 -0.0673) in its bone |
| Its line | falls with the SCAR-H's 0.05 degrees (`gunsLine`) | the M4A1's 0 | along the gun's sights' line |
| Recoil's eye at the sight | refused: the SCAR-H's zoomed eye isn't measured | the M4A1's measured eye (kHeldEyes 0.134) with the glass's z as the guard | `skin::Sight` |

So nothing is missing for either: the ACOG's six draws go to the held gun drawn last (`acog::ToHeldSight`), its lens is the second renderer's
3.44x picture with the game's own marks, its bullets go through its glass along the gun's line. The M4A1's front sight that comes with its ACOG is a
draw of its own on its root bone: it rides the gun as any attachment once seen still on it (half a second). What only the game shows (runbook
10.3, step 3): the ACOG on each gun in the hand, its lens, and the SCAR-H's zoomed eye (10.2, step 3).

## 6. The 870's laser (`U_870_Target_Pointer`): studied, not built

Read from `Weapons/Remington870/Remington870MCS` (the game's own files), the kit's 870 in Guillotine:

- Socket on `Wep_Root` (hidden by the zoom's change, **not** by the light key, on by default): the laser module `pistol_laser_1p_mesh` (1158/0, its
  glow 144/1158, depth 1158/1302) at (0.0146, 0.1013, 0.8351) on the barrel's left by the muzzle; an empty point at (0.0269, 0.1013, 0.8657), the
  emitter; the side rail `siderail_1p_mesh` (714/0, depth 714/714) at (0.0146, 0.1013, 0.8044); and the `ANPEQ2` prefab at (0, 0.1298, 1.0).
- A second socket (hidden by the zoom's change **and** by the light key, on by default): the beam `laserbeam_1p_mesh` (12/0, depth 12/12: two
  crossed quads 1 mm across, 1.40 m long from the emitter forward) at the emitter's point.
- `ANPEQ2` is a `SpotLightEntityData`: a frustum spot, cone 0.1 degrees, 500 m, intensity 100, projecting the `LaserProjection` texture: **the
  dot**. It stands on the irons' line (y 0.1298 at z 1.0: the 870's line is y 0.1295 at its muzzle), so in the flat game the dot is where the
  sights point.

What the mod does with it today, with `pumpbyhand 1` (the 870 held): the module, the rail and the beam are draws in the first-person pass on the
gun's root, so `DrawHeldPart` moves them with the gun in the hand (as the torch's body and rail, `r870.md` section 2): the beam points along the
held gun. The dot is the game's: a light on the game's own first-person gun, in front of the eyes, along the aim the mod writes. So the dot falls
on the aim's line from where the game holds its gun, parallel to the held gun's line, 30 to 50 cm above it: it doesn't meet the held gun's beam.
Moving it onto the held gun's line would mean writing that light entity's transform each frame (finding it in the game's memory first): not
small, not safe offline, **not built**. A note for the 870's in-game session (r870.md 7.3 step 3): look at the beam riding the gun, the dot's
place against it, and whether the light key hides the beam (its socket says it does) and not the module.

(One thing to watch: the beam's draw key, 12/0, is also the ACOG's chevron's. The chevron is taken as the ACOG's only while an ACOG's body was drawn
in the last two frames (`SightOwnRow`); no gun in the campaign carries both, Kaffarov's drops aside.)

## 7. What is forgiving (the mod's own choices, not the game's)

All of these are in play only under the test word `unfitted 1` until `kReloadMeasured` (section 2):

- The handle's travel and its half-travel chamber (11.0 cm, 5.5 cm).
- The magazine's straight way down and up.
- The release's place.
- The table-less hands (the M416's magazine hold moved, the fist on the knob).

## 8. Tables touched

**New files:** `src\scarhrows.h`, `src\sidehandles.h`, `tools\scarhtest.cpp`, this note.

**Edited:**

- `src\skin.cpp`: weapon.txt `scarh` (`g_scarh`, read where the word stands alone, said when it changes); `HeldKind::optIn` an int (`kOptInPump`
  the 870's, `kOptInScarh` the SCAR-H's) and `KindOn` by each row's own word, a `static_assert` that each opt-in row is one gun with palms learned
  and eye refused (since the 870's palms and eye were measured, the same day: `OptInRowsOneEach`, each opt-in row's palms and eye both measured or
  both not known, r870.md section 5); `kScarhBones` and the SCAR-H's `kHeldKinds` row (its stand-in palms held to the M4A1's row); its irons in `kHeldParts`;
  ClearRifleSpread's row 18; the well's slide; `HeldMagGun` waits for the palms of a learned row (`g_heldPalmsKnown`); the stand-in grip's log line
  names the gun it came from. After the review: `HeldKind::reloadUnfitted` (the SCAR-H's row: `!scarhrows::kReloadMeasured`) and `HeldMagGun`'s
  refusal for it, said once; weapon.txt `unfitted` (`g_unfitted`, read where it stands alone, said when it changes); the `static_assert`s
  `UnfittedRowsRefused` (every row with an unfitted magazine refuses it) and `OptInBodiesOwn`; `skin::HeldBodyOn` (`src\skin.h`).
- `src\hands.cpp`: `ProfileIdOfRow` asks `skin::HeldBodyOn`, so with its word off an opt-in gun (the SCAR-H, the 870) is unknown to free hands,
  holsters and pickups. `src\ammo.cpp`: the hands' slot's hand gun bit asks it too, each frame.
- `src\scarhrows.h`: `kReloadMeasured` and its `static_assert` (true only with a fitted hold).
- `src\gunprofile.h`, `src\casings.cpp`, `src\loose.cpp`, `src\gunbodies.h` (gunbodyfit), `src\shaperecipes.h`, `src\recoilguns.h` (recoilgen).
- `tools\recoil\kick.tsv` (the SCAR-H's row: body 15030, shape scarh), `tools\gamesounds.cpp` (the four cuts, the SCAR-H in the guns' names),
  `tools\gunbodyfit.cpp` (its row), `tools\otherhandtest.cpp` (the SCAR-H's rig; a gun with no fitted hand on its handle: the fist for either
  hand), `tools\scarhtest.cpp` (S2 and S3 after the review), `CMakeLists.txt`, `tools\selftest.ps1`.
- `docs\research\missions\guillotine.md` (section 8 and the kit table), `docs\research\r870.md` (the 870 unknown to free hands, holsters and
  pickups with `pumpbyhand 0`).

## 9. After a merge into main, in the project's folder: the data steps

The SCAR-H's dumps aren't in the repository, and a merge never brings `build\`. Made from the game's own files, read only from the game's folder,
once main with this merge is built. **Run them as part of the merge itself, before its test gate:** until steps 1 to 6 are done, `bodytest` run
from the project's folder fails by one ("NONE for scarh": `src\gunbodies.h` has the SCAR-H's body, the project's `build\bodytest_points.bin`
doesn't), a failure the merge brings, not a lane's regression; say so in the merge commit. From the project's folder in a Command Prompt,
`build` the project's own (the merged main built into it):

```
build\gamesounds.exe --mesh weapons/scar-h/scar-h_1p_mesh --out build
build\scarhtest.exe --rest build
copy /y src\gunbodies.h %TEMP%\gunbodies_scarh.h
build\gunbodyfit.exe build %TEMP%\gunbodies_scarh.h
build\gunbodyfit.exe build src\gunbodies.h --check
build\bodytest.exe
build\gamesounds.exe --mesh weapons/scar-h/scar_h_sight_1p_mesh --out build\gamemesh\scar_h_sight_1p_mesh
build\gamesounds.exe --mesh weapons/f2000/f2000_1p_mesh --out build\gamemesh\f2000_1p_mesh
build\gamesounds.exe --mesh weapons/magpulpdr/magpulpdr_1p_mesh --out build\gamemesh\magpulpdr_1p_mesh
build\gamesounds.exe --mesh weapons/usas-12/usas-12_1p_mesh --out build\gamemesh\usas-12_1p_mesh
build\scarhtest.exe
build\gamesounds.exe --missing
build\gunshape.exe build build\guns\scarh.bin 0.003 15030 3 1,2
```

What each does, and what it says when it's right:

1. `gamesounds --mesh`: the three draws of the SCAR-H's first-person mesh as the mod's own dumps, 12 files in `build\`: `mesh_15030_0_*` (the
   body), `mesh_312_15030_*` (the rounds), `mesh_15342_15342_*` (the depth pass). It says "15030 indices from 0, 5931 vertices of 48 bytes from 0,
   4 bones" first. (None of these names is another gun's: no dump in `build\` has them.)
2. `scarhtest --rest`: their three `_bones.bin` written again with the skeleton at rest: three "scarhtest --rest:" lines. It must come after step
   1, which writes those files with every bone the identity.
3. and 4. `gunbodyfit` into a copy of the header: writes `build\bodytest_points.bin` with the SCAR-H in it ("wrote ...bodytest_points.bin"; its
   line "scarh (SCAR-H): 15030@0, frame bone 3 (derived 3: PASS), core bone 3 (5338 of 5931 vertices; expected 3: PASS)"). The copy keeps the
   checkout clean (it comes out the same as `src\gunbodies.h`, line ends aside).
5. `gunbodyfit --check`: "0 numbers (of 2264) off by more than 1 mm". Run before step 1 it says "scarh (SCAR-H): NOT FITTED" and numbers off.
6. `bodytest`: "200 checks, 0 failed". Before steps 3 and 4 its one failure is "NONE for scarh".
7. to 10. Optional, for scarhtest's M2 and F1 (they skip without them, naming these commands): the irons' mesh and the family's three meshes,
   each in a folder of its own under `build\gamemesh\` (their names never meet `build\`'s dumps).
11. `scarhtest`: "18 checks, 0 failed, 0 skipped" (with steps 7 to 10; without them "14 checks, 0 failed, 4 skipped", each skip naming its
    command; before step 1, "12 checks, 0 failed, 6 skipped", as the merge's own test gate finds it).
12. The four clips: the DLL makes at each start the clips that `build\gamesounds.exe --list` names and `build\sounds` lacks; this merge's
    names 184 (main before it: 180). `--missing` makes them now ("4 of the 184 clips the mod plays aren't there yet", then "4 clips made"), or the
    next start does.
13. `gunshape`, optional: the SCAR-H's collision shape now ("53 x 104 x 301 cells of 3 mm"), in place of the one a player's PC makes from the gun
    held at rest.

Run on 2026-12-02 against a copy (the project's 461 dumps and these, in a scratch folder; nothing written into the project's `build\`), with this
branch's tools: steps 1 and 2 as said; step 4's header is `src\gunbodies.h` (line ends aside); step 5 "0 numbers (of 2264) off"; step 6 "200 checks,
0 failed"; step 11 (this worktree's `build\` with the same dumps and the M4A1's) "16 checks, 0 failed, 0 skipped" (18 since the review's S2 and
S3); step 12's four clips written ("--sounds: 4 asked for, 0 failed"); step 13 "53 x 104 x 301 cells".

## 10. In the game: the runbook (Operation Guillotine)

### 10.0 Before

- Section 9 done, and the merged DLL in `build\` (the one it replaces kept as `bf3vr.HHMM.dll`).
- The PC quiet (no compiles), nobody in the headset for 10.2 and the films of 10.3 (the films' guard: the log's last `Session state` not 5, `Head
  rough` under 0.06 mm).
- Back up the owner's save first (`build\saves\user_live_<date>_<time>`, with `SHA256.txt`), and put it back at the end, hashes equal.
- weapon.txt only through `tools\weaponkeep.ps1` (`WkStart "build\weapon.txt" -HandOver -Name scarh`, `WkPut`, and
  `WkBack` at the end whatever happens). The mod reads the file every 300 ms: give each write 1 s.
- God mode on (`bf3vr.ini` `[god] enabled=1`).
- Fire through `filmtrigger`, never the mouse. Real rounds only with the look written 45 degrees down or more: `standin 1 -80` and `forceheadless 1`.
- `scarh 1` from the end of 10.2's step 1 to the end of 10.3, but for 10.2's step 5 (without it the SCAR-H is the game's own: no palms line, no
  magazine by hand).
- Its reload by hand is refused in code until `scarhrows::kReloadMeasured` is true in the build (section 2). `unfitted 1` lifts that for the
  scripted tests of 10.3 that work its magazine and handle (steps 2, 4, 5) while it isn't: their hands are then stand-ins (the M416's magazine
  hold moved, a fist on the knob), so those films show the block's moves, never the gun's hands, and are never shown to the owner as hands.
- At the end, `build\weapon.txt` back to its hand-over state (`standin 0`, `forceheadless 0`; no `filmtrigger`, `xhold`, `heldtest`, `heldlog`,
  `zoom`, `drawscan`, `glassdump`, `dumpown`, `allrec`, `empty`, `unfitted` or `launcherhands` lines). `scarh` goes too, unless the owner's own try
  comes next (10.4) and the main session has decided he should have it: then `scarh 1` stays, and he is told the SCAR-H is on. `unfitted` never
  stays.

### 10.1 Where the SCAR-H is

- **Getting there.** Operation Guillotine (`SP_Bank`) follows Uprising: finishing Uprising opens it (no Guillotine save exists in `build\saves`
  on 2026-12-02). Its first start plays the interrogation movie (skippable), then the trench: the kit is the mortar alone (`StartKitMortar`).
- **The SCAR-H's kit.** At the wall the prompt `ID_H_INT_SP_BANK_MOUNT_MORTAR` (E, the use button) starts the mortar's scene; **11 s later the
  kit `UsHumanSpSoldier_SP_Bank` gives the SCAR-H with its ACOG in slot 0 and the 870 with its laser in slot 1** (`Intro_SCM.txt:53`), the M67 in
  6, the knife in 7. Then the climb over the wall (E).
- **Its checkpoints, in order:** `SaveBeforeIntro` (twice: the mortar kit still), **`SaveAfterWall`** (the first with the SCAR-H: the assault down
  the hill), `CanalEnd`, `SaveInHouse`, `AmbushStartSave` (after the first Humvee ride), `BRIDGEHUTSAVE`, `POSTBRIDGESAVE`. Copy each as it comes,
  the four files, as `build\saves\og_<checkpoint>_<date>`: `og_SaveAfterWall_<date>` is the one every step below starts from (a load of it gives
  the SCAR-H kit again).
- **The M4A1 with its ACOG**: at the bridge's rift (the prompt on Jump after `POSTBRIDGESAVE`), the fade gives `UsHumanSpSoldier_SP_005`: slot 0
  becomes the M4A1 with its ACOG; the 870 stays. Its first checkpoint: `PassageMiddleSave` (copy it as `og_PassageMiddleSave_<date>`).
- Nothing on the way forces a hand: the assault is a free fight under mortar fire (god mode keeps the player up; the out-of-bounds warning gives
  5 s).

### 10.2 Measure first (nobody in the headset; `og_SaveAfterWall` loaded, the SCAR-H drawn)

The base lines every step starts from: `standin 1 0 0 -0.03 0.05 0.33`, `forcehand 1`, `forceheadless 1`, `heldlog 1`, `streamview 0`.

1. **Its draws.** `drawscan 60` with the SCAR-H drawn and `scarh` not yet in weapon.txt (the game's own SCAR-H: the mod draws nothing of it). Expect
   a body 15030/0 with 4 bones, its rounds 312/15030, a depth pass 15342/15342, frame bone 3, and the ACOG's six draws (9273/12 ...). Then move
   section 9's `build\mesh_15030_0_*` aside, `dumpown 15030 0`, and compare the new `_vb0.bin` and `_ib.bin` with the moved ones (`fc /b`): the
   same bytes. From the new dump's `_bones.bin` (the game's own palette at rest in the hands): the trigger's, the magazine's and the slide's bones
   against the frame bone (3) at the blueprint's rest to 0.1 mm, as the M1014's were (`scarhrows.h`'s `k*Rest`); and `build\shapemaketest.exe build
   rest` prints the shape's row from it (`kRest_scarh`: the trigger within 1 mm of `shaperecipes.h`'s `kRestScarh`, or the player's PC never makes
   its collision shape). Put section 9's four files back (their `_bones.bin` is the rest's, the dump's is the game's of that frame). Then the
   `drawscan` and `dumpown` lines out, and `scarh 1` in.
2. **Its palms at rest.** "Held gun: the SCAR-H held by the mod (weapon.txt scarh 1: its hold, its trigger, its kick ...); its reload the game's
   own till its own reload's hands are fitted ...", then "Held gun: the SCAR-H's palms aren't measured ... (the M4A1's measured rest) ...", and
   after a second at rest "Held gun: the game's palms rest on it at right (x y z), left (x y z)", then once "Held gun: the SCAR-H's magazine,
   handle and bolt by hand wait for its own reload's hands ...".
   These are the row's palms (`scarhrows.h`: `kPalmsMeasured` true and the row's palms filled; the stand-in rows go). Expect the right within about
   a centimetre of (-0.054 -0.114 0.255) (its grip is the M4A1's).
3. **Its zoomed eye, through the ACOG.** `zoom 1` with `drawscan 60` and `glassdump`: the eye on the frame (the log's `FOV: source 17.2` while it
   holds), the ACOG's glass on the frame. A `kHeldEyes` row (then `kEyeMeasured` true). Expect the eye on the line through the glass's middle (0.0001
   0.1073 0.3199) falling 0.05 degrees, about 20 cm behind the glass (the ACOG's own eye relief on the M416 and the M249: its zoomed eye at z -0.2674
   in its bone, the glass at -0.0673): z near 0.12. **Then take the `zoom`, `drawscan` and `glassdump` lines out** before step 4.
4. **Its kick, and its handle at each shot.** `standin 1 -80`, `forceheadless 1`, then `allrec 8` and `filmtrigger 0.15 1 5` (five pulls, 0.6 s
   let go between). Copy `build\reloadrec.bin` to `build\survey\SCARH_dry.bin`; read the frame bone's rise and push back as `KH2002_partial.bin`
   was read and put them in `kick.tsv` as `recorded`. From the same recording, bone 2's z against the frame after each shot: if it moves (the real
   gun's handle rides the bolt), its stroke is the handle's travel (`kHandleTravel`, now 11.0 cm derived); if it never moves, set `kickLever` to the
   travel (drawn back and home with each shot, as the RPK's lever).
5. **Its own reloads.** `scarh 0` for this step: the game's own SCAR-H, untouched by the mod, as every gun's reloads were recorded so far (the
   AKS-74u's, the UMP-45's, the Mk11's). Its count is the game's own and stays so: with its reload refused (section 2) the mod never counted it,
   so no hidden round is in it and none is left behind. (`unfitted` has no place in 10.2: with it the mod would count the gun, and `scarh 0` would
   then leave its hidden round in the game's count, one round more till the next magazine.) Keep step 4's `standin 1 -80` and `forceheadless 1`.
   - The short: fire two pulls (`filmtrigger 0.15 1 2`), then `allrec 12` and `xhold 6` (X held: the game's own reload): copy
     `build\reloadrec.bin` to `build\survey\SCARH_partial.bin`.
   - The empty, the 870's way (r870.md 7.2 step 6): the game begins its empty reload by itself as the gun runs dry (the M1014's 0.4 s after its
     last shell in `M1014_dry.bin`), before a line written after the last shot would be read, so the recording starts first: `allrec 12`, then
     one pull held 3 s, `filmtrigger 3 1 1` (at 600 rounds a minute even a full magazine, 21 at most as the game counts it, is out in about
     2.1 s). No X and no
     `empty` line (`empty` empties the gun again at every read of the file while its line is there). Copy `reloadrec.bin` to
     `build\survey\SCARH_empty.bin`. If that pull fired a single round (the gun on single fire: the recording's frame bone kicks once), fire it
     dry one pull a round instead: switch to the 870 and back (key 2, key 1) for the log's "Ammo: the gun in hand has N rounds loaded", then
     `allrec 12` and `filmtrigger 0.15 1 N`.
   - From these: the magazine's way out and in (bone 1), the left hand's gloves on the magazine (`tools\magfit.cpp`: the SCAR-H's fitted hold,
     then `hold` and `fingers` in `scarhrows::kMag`), **the left thumb at the bolt release** at 2.05-2.25 s (its place: `kBoltRelease`), and
     **bone 2 at the empty reload's start** (the knob back with the bolt held open, or home: section 3's last row). `scarh 1` again after.
6. **Sounds against the bones.** Time `mag_out_scarh`, `mag_in_scarh` and `bolt_scarh` against these recordings' bones.
7. **Before the owner's own try** (10.4): the rows these give go into `scarhrows.h` and `kick.tsv` (a build, scarhtest and otherhandtest), and
   the side-by-side pictures of the game's own hand and ours (hold, magazine out and in, the release, the handle) are made and checked finger by
   finger, as for every held thing. With the fitted hold and fingers, the release's place and the handle's travel in `kMag`, `kReloadMeasured`
   goes true (its `static_assert` wants the fitted hold; scarhtest T1 and S3 say "unmeasured" and "refused" today and change with it), and the
   refusal lifts for everyone. The hand on the knob has no game animation to come from (its own reloads never pull it): the fist, or another
   gun's fitted side-handle hand, is the owner's call before that (section 3).

### 10.3 Then the test (`scarh 1`, `heldlog 1` throughout; the lines to expect in `build\bf3vr.log`)

With `kReloadMeasured` true in the build (10.2 step 7 done), steps 2, 4 and 5 run as written. Before that, add `unfitted 1` for them ("Held gun:
a gun whose reload's hands aren't fitted ... has its magazine, handle and bolt by hand all the same, on stand-in hands ..."): their films then
show the block's moves on stand-in hands, never the gun's own hands. Take `unfitted` out after them; it never goes to the owner.

1. **Held.** (First 11.1's moving-head check: the hold on the measured palms and the eye, both eyes, the head moving.)
   - "Free hands: awake (the SCAR-H in hand)" at once (its palms are measured since lane-next-1202, section 11: the hands take it on them, nothing
     learned first); "Recoil: the SCAR-H set up from slot 0 (pose N, body 15030): its body ...".
   - Without `unfitted 1` and before `kReloadMeasured`: "Held gun: the SCAR-H's magazine, handle and bolt by hand wait for its own reload's
     hands ..." once; X gives the game's own reload, the magazine moves as the game moves it, and no "Held magazine:" line comes.
   - "Bullets: the SCAR-H's from 420 to 630 m/s (its round's real 790; bulletspeed 1.50)".
   - Film both eyes: the right hand on the pistol grip, the left on the handguard after a squeeze there; the ACOG on the gun in the hand.
   - Switch to the 870 and back (key 2, key 1): the hands take it at once (on its measured rest, as every measured gun's).
2. **The magazine.** `heldtest 6` (X instead of the hand: "a gun with a button"): the magazine drops ("Held magazine: ..." and the clip
   `mag_out_scarh`), a fresh one up the well ("near the well: going home by itself", "rocked home", `mag_in_scarh`). `heldtest 1`: pulled out by
   hand straight down ("Held magazine: pulled out by hand"), free at about 6 cm. Look at its way: straight down, never through the receiver.
3. **The ACOG.** Its lens on the held SCAR-H (the second renderer's 3.44x picture, the game's chevron and marks), its line on the bullets' (a
   target at 50 m: the chevron's tip on the hits). Then at `og_PassageMiddleSave`: the same on the held M4A1, its front sight post riding the gun.
4. **Run dry, the bolt.** Fire the magazine out (`filmtrigger 0.15 1 25`): "Held magazine: it's run dry: a new magazine, then the lever", the
   trigger dead. A fresh magazine in, then the release: the scripted left can't slap it; by hand in the headset only (10.4), or the handle:
   `heldtest 3` (over the top) and `heldtest 4` (from below): "Held magazine: the fist closed on the lever", "the lever let go of, drawn N mm",
   "a round chambered", the clips `lever_scarh` and `bolt_scarh`. Film the knob drawn back along its channel and the carrier's plate in the port
   with it.
5. **The lefty.** The gun in the left hand (a pick-up off the floor with the left, or the left on its pistol grip), the right works the
   magazine and the handle: "Held magazine: the right hand works the SCAR-H's magazine, lever and the rest now".
6. **The holster.** To the right shoulder and back: its count and its magazine as they were.
7. **Never-break.** The M4A1 at `og_PassageMiddleSave`: its magazine, T handle, bolt catch and port cover as before (its row is untouched). The
   870 in slot 1 with and without `pumpbyhand 1`. Then the self-test.
8. **Off is off.** With `scarh 0` (and `pumpbyhand 0`), wherever free hands, holsters or pickups meet the SCAR-H (or the 870) the log names it as
   a gun the hands don't know: a squeeze at a shoulder it's on (with a known gun in the other slot drawn) "Holster: ... not drawn: the hands don't
   know it yet (the D-pad or Y gives it the game's way)"; a hand's take of one lying on the ground "Pickups: the SCAR-H came as the game holds it:
   free hands don't know it yet", never "isn't in the ... hand 1.5 s on" (section 2, `skin::HeldBodyOn`).

### 10.4 What only the owner can say (in the headset)

Only after 10.2's step 7 and 11.1: its palms, eye and handle's travel are in since lane-next-1202 (section 11); its kick, release and
its hand on the magazine from its own recordings, `kReloadMeasured` true in the build he plays, and the side-by-side pictures checked. Then `scarh 1` in his weapon.txt (never `unfitted`), and he
is told the SCAR-H is on (and how to turn it off: the line out). (With `scarh 1` and a build where `kReloadMeasured` is still false, he would
have the SCAR-H held by the mod with the game's own reload: no guessed hand, but not the magazine by hand either.)

- The release by the thumb or a slap at its place; the handle's 14.1 cm (its recording's, section 11; 11 cm before) and its half-way chamber.
- The magazine's hand and its way.
- The ACOG's picture and its eye on the SCAR-H.
- The kick: its own once 10.2's step 4 is in `kick.tsv` (till then the physics placeholder, 2.6 degrees up a shot).

## 11. The rows the Guillotine run measured (2026-12-02 night, lane-next-1202)

The Guillotine run (build\handover\GUILLOTINE_RUN_2026-12-02.md part 2, the SCAR-H drawn at SaveAfterWall) and its critic's file
(GUILLOTINE_RUN_CRITIC_2026-12-02.md, section 1) name three rows as measured, each with its line. They are in `src\scarhrows.h`
now, and `scarhtest` holds them (21 checks: T1, M4, S4, R1 new or changed):

| Row | Was | Now | From |
|---|---|---|---|
| the game's palms at rest (`kPalmsMeasured`, `kRightPalm`, `kLeftPalm`) | not known: the M4A1's measured rest a stand-in, the hands taking the gun only once learned in play | **right (-0.054 -0.105 0.260), left (0.004 -0.035 0.591)** on its frame; the hands take it at once | `[14:46:02.108] Held gun: the game's palms rest on it at right (-0.054 -0.105 0.260), left (0.004 -0.035 0.591)` (bf3vr_1202og_opening.log), again at 18:04:13.564 and 19:13:12.297 on another DLL, within 1 mm; its recording at rest before the first shot (build\survey\SCARH_dry.bin: (-0.0540 -0.1057 0.2601), (0.0039 -0.0354 0.5905), 0.1 mm still: scarhtest R1) |
| the zoomed eye (`kEyeMeasured`, `kZoomedEye`, `kEyeZ`, `kRearZ`; skin.cpp's kHeldEyes row) | not known: no eye for recoil | **eye (0.000 0.107 0.139), forward (0.0008 -0.0002 1.0000)** through the kit's ACOG; its kHeldEyes row {15030, 0.139, 0.260} | `[14:46:21.733] Held gun: 15030: the view on its frame: eye (0.000 0.107 0.139), forward (0.0008 -0.0002 1.0000), ... FOV source 17.2`; the ACOG glass's own view a second later, 18.1 cm of eye relief both. rearZ from the mesh: nothing of the gun within 1 cm of that line (the nearest, the rail's top at y 0.0784, 28.6 mm under it), so the rear of its rail, z 0.2598 (scarhtest M4) |
| the handle's travel (`kHandleTravel`) | 0.110 (derived: the stroke that opens the port) | **0.141** | its fire's recording (SCARH_dry.bin): bone 2 back 12.6 to 14.08 cm with each round (z 0.1525 to 0.0117 at the deepest, +32 to +79 ms), held 14.1 cm back in the empty reload from the last shot to 2.17-2.20 s after it; at full travel the knob's rear face stands 2.4 mm ahead of its channel's end (scarhtest T1, R1) |

Both the palms and the eye are in (skin.cpp's `OptInRowsOneEach` wants both or neither), so with `scarh 1` the SCAR-H is
held at once on the game's own grip and gives recoil its eye. **Still not measured, so still not in**: its kick (the
recording's pulls fired two rounds each at 600 a minute: 11.1-12.5 degrees with the second round in it, against 6.16 for
one; `kick.tsv` takes one round from rest: a one-round recording or a "pair" row is the next step), the hand fitted on its
magazine and the left thumb on its bolt release (`kReloadMeasured` false: its reload stays the game's), and the knob drawn
14.1 cm back while the bolt is held open on an empty magazine (the critic's section 4: code, not a row). `scarh` stays off
by default: the run's films of the held SCAR-H were unreadable (the right hand out of frame or black, the critic's FAIL),
and only the owner can judge the hold.

### 11.1 The moving-head check of `scarh 1` (the next game session; nobody in the headset), before 10.3 and before the owner

The measured palms and eye change what `scarh 1` does (the review of lane-next-1202, its seventh finding): the hands take the SCAR-H
at once on the game's own grip (no rest learned first) and recoil turns about its eye (its kHeldEyes row). Hands and arms, so the
owner's rule holds: checked with the head MOVING like a player's, in both eyes, before anyone is told it works. `scarh` stays off by
default meanwhile.

1. Guillotine from `build\saves\og_SaveAfterWall_2026-12-02` (the owner's save backed up and put back, 4 of 4 SHA256), the SCAR-H
   drawn (key 1). weapon.txt: the hand-over lines with `forceheadless 1`, `standin 1 0 0`, `viewlog 20`, `heldlog 1` and **`scarh 1`**.
2. **The log**: `Free hands: awake (the SCAR-H in hand)` within 1 s of the draw, with nothing learned first; `Held gun: the game's
   palms rest on it at right (-0.054 -0.105 0.260), left (0.004 -0.035 0.591)` within 1 mm (section 11's row); the `Recoil: the
   SCAR-H set up ...` line with its eye row (body 15030, eye z 0.139, rear 0.260).
3. **The head moving**: `build\headtest.txt` the shake file (`shake both 40 15 0.8`, `noise 0.02 0.2`, `noisefast 0.26 60 180`,
   `seconds 25`, `log 2`), then the burst file (`burst yaw 60 250 400`, `seconds 15`, `log 2`) (mounted_gun.md 16.5's two files),
   written once the game runs; `burstnow 4 9` twice in each (both eyes' pictures), and one burst with the head still before.
4. **Pass**, in every burst picture where they are seen: the right fist on the pistol grip and the left hand on the handguard at
   the gun's own depth (`tools\disparity.ps1` on each pair, patches drawn on the left eye's picture: `grip` the pistol grip, `fist`
   the right glove's knuckles, `guard` the handguard by the left hand, `hand` the left glove; `-Against grip -Judge fist` and
   `-Against guard -Judge hand`, `-Range 300`: each within 24 px), never 0 px (nothing flat at the view); the forearms never 0 px;
   no hand stretched off the gun (the `heldlog` lines: each palm within 2 cm of its place on the gun every second); the gun not
   riding the head (its shift against the far wall changing as the head turns, as the hands hold it); 72 frames a second in the
   quiet seconds; no `Hands: ... learned` line.
5. **The eye**: through the ACOG, 10.3 step 3 with the head still and then with the shake file: the chevron's tip on the hits at
   50 m (fired only with the look 45 degrees down or more, 10.0: `standin 1 -80`, `filmtrigger 0.15 1 5`), the ACOG's picture
   steady on the gun as the head turns.
6. **Then** 10.3 as written. If any of it fails, the rows stay in but `scarh` stays off, and the failing picture and line go into
   this section.

## 12. On for players (2026-12-03)

### 12.1 The SCAR-H held by default (`scarh`, lane-scarhmortar-1203)

**Why.** The owner played Operation Guillotine on 2026-12-03 (~02:15, main 461f153 with `scarh 1`): "the scope is nice. Yeah, it works. And the
handling is good too." So the SCAR-H is the mod's with no line: its hold on the game's measured palms (section 11), its trigger, its kick (design 6's
placeholder till its one-round recording), its ACOG's picture and eye. `scarh 0` gives the game's own SCAR-H back (the line taken away, on again at
the next read; the weapon.txt gone, on).

**What changes for a player.** Guillotine's kit SCAR-H from the mortar's scene on, and Kaffarov's pickups, are held by the mod in both hands as the
M416 is: free hands, holsters (the primary on the right shoulder), pickups and the hands' slot know it (`skin::HeldBodyOn` true). Its reload is as
scarhrows.h's `kReloadMeasured` says (the game's own till its reload's hands are fitted, or by hand on its stand-ins with section 12.2).

**Tests.** `scarhtest` S1: the word on without its line (`g_scarh{true}`, `int scarh = 1;`, the file-gone reset on), read alone, said as it changes.

**The check in the game (the owner in the headset; no `scarh` line in weapon.txt):**
1. Guillotine past the mortar's scene (or `og_SaveAfterWall`): the SCAR-H comes into the hands (the log: `Free hands: awake (the SCAR-H in hand)`,
   `Held gun: the game's palms rest on it at right (-0.054 -0.105 0.260), left (0.004 -0.035 0.591)` within 1 mm; no `Held gun: the SCAR-H the
   game's own` line).
2. The right hand on its pistol grip, the left on its handguard by the left grip, the ACOG's picture through the scope as before; a burst kicks it
   (`Recoil: ... rounds` every second), the controllers buzz.
3. `scarh 0` in weapon.txt: within a second `Held gun: the SCAR-H the game's own, as before it ...`, the game's SCAR-H back (its own reload by X);
   the line taken away: held again.

**NOT RUN: Kaffarov's SCAR-H** (the review of 2026-12-03). The default reaches every SCAR-H, not only Guillotine's kit: Kaffarov's basement pickup
(an RX01, a foregrip and a light) and its enemies' drops are held by the mod too, and with 12.2 reloaded by hand on its stand-ins. None of that has
run in the game: the zoomed eye was measured through Guillotine's ACOG only (without it the row's z is used), the SCAR-H has no RX01 row, and its
palms were measured without a foregrip. Before a release, or the first time a player reaches it: Kaffarov's basement SCAR-H taken, held with both
hands (the left on the handguard, not through the foregrip), aimed through the RX01 (the dot where the rounds land), the magazine out and a fresh
one in by hand, the bolt release slapped. If any of it is wrong there, `scarh 0` gives that level the game's own SCAR-H back.

### 12.2 Its magazine, handle and bolt by hand for players (`kStandInReload`, its own commit)

**Why.** The owner, in the headset on 2026-12-03 with `scarh 1`, angry: the SCAR-H "still has like a manual reload animation, and I can't even
pull the lever ... I remember specifically saying, study the gun's reloads so you can implement it in VR ... I expected to be able to reload it
myself manually. And I want these levers to work too." Its reload by hand had been refused in code till its own reload's hands were fitted
(section 3); those recordings (10.2 step 5) are still not made. So it runs now on the best fit there is, the main session having switched
`unfitted 1` on live at 02:17 for him to try the same stand-ins first (this commit is dropped if that try fails).

**What is fitted from where** (the line `Held gun: the SCAR-H's magazine, handle and bolt by hand are yours ...` says the same, once a gun):

| Part | From | Where |
| --- | --- | --- |
| Its palms at rest (the hands' hold) | the game (the Guillotine run's held line and its recording) | scarhrows.h `kRightPalm`, `kLeftPalm` |
| The handle's travel, 14.1 cm | the game (its fire's recording: bone 2 back 12.6 to 14.08 cm a round, held 14.1 cm back in its empty reload) | `kHandleTravel` |
| The magazine's box, its grab below the well, the 6.0 cm to clear the well's mouth, the button (X) | its mesh | `kBoxMin`, `kBoxMax`, `kGrab`, `kMouth`, `kMag.button` |
| The knob on the receiver's left, riding the carrier | its mesh | `kKnob` |
| The bolt release's place | its mesh, where the real gun has it (the mesh has no part of its own for it) | `kBoltRelease` |
| The hand on the magazine | STAND-IN: the M416's hold moved onto this magazine's grab | `kHandOffset` |
| The hand on the knob | STAND-IN: a fist with the real wrist | `kMag.leverHold` null |

**What a player has.** No reload by itself (the mod's hidden round stops the trigger at empty, as on every held gun); X drops the magazine, or
the hand takes it straight down the well; a fresh one from the belly goes up into the well (the magnet seats it); the bolt holds open on an empty
magazine and the left hand's slap on the release (or the right's), or the handle drawn all the way back and let go, sends it home with a round;
either hand works the knob on the gun's left. **Not built:** the knob drawn back while the bolt is held open (the critic's section 4: the game
draws it home then, the mod's count holding the bolt open by its own logic), and its own reload's hands (10.2 step 5's recordings).

**Tests.** `scarhtest` S3 (the row's `standInReload`, `StandInReloadScarhOnly`, HeldMagGun refusing an unfitted gun only without it, its line),
S1 (the row with it), B1-B4 (the magazine, the handle by either hand, the bolt: as `unfitted 1` ran them), `pumptest` (the 870's shells still
refused).

**The check in the game (the owner in the headset; no `scarh` or `unfitted` line in weapon.txt):**
1. Guillotine with the SCAR-H in the hands: the log says `Held gun: the SCAR-H's magazine, handle and bolt by hand are yours (scarhrows.h
   kStandInReload ...)` once, and no `... wait for its own reload's hands` line.
2. Fire the magazine empty: the trigger stops at empty, no reload animation by itself, the bolt held open by the mod (it won't fire; its knob
   stays forward: not built).
3. X: the magazine drops (`Held magazine:` lines); or take it with the left hand straight down. A fresh one from the belly into the well: seated.
4. Slap the release on the receiver's left above the magazine release with the left palm: `Held magazine: the bolt release slapped: a round
   chambered`. Or, another time, draw the knob on the left all the way back (14 cm) and let go: `Held magazine: the lever let go of, drawn 141 mm`
   and `a round chambered`. Fire: it fires.
5. The same with the right hand on the knob (the left holding the gun).
6. Say: the hand on the magazine and on the knob (stand-ins), and whether the knob should show back while the bolt is held open.
