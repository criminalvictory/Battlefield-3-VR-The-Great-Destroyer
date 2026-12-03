# The G3A3's sights: the ACOG and the RX01 (Uprising), and every held sight's line

Built 2026-11-25 offline, every number from the game's own files (its meshes, its weapon data); **nothing here has run in the game.** On 2026-12-02 the
Uprising run measured R2, R3 and K1 (`build\handover\UPRISING_RUN_2026-12-02.md`, part 3): the RX01's numbers on the G3A3 are in `src\rx01.h` (its lens
drawn only with weapon.txt **`rx01lens 1`** till R5 films it: "R3, done" below) and the Kobra's marks are baked at the game's own 6.314 on every gun ("K1,
done"); the AKS-74u's own Kobra line, its suppressor and its light are in `docs\research\aks74u-attachments.md`. Its reviews, settled the same day:
R1 now says how an agent takes an RX01 G3A3 with nobody in the headset; R5's films expect a sight's marks in the eye on its line only (the right
eye, as `aligneye.ps1` puts it), and its `-Y` is the line's height at the eye's z (the RX01's 0.1333, not the glass's 0.1311).
Uprising's survey item 10 (`docs\research\missions\uprising.md`), PLAN.md B6 / A7. Code: `src\g3a3sights.h`, `src\rx01.h`,
`src\sightmodels.h` (written by `tools\sightmodels.ps1`), `src\lensaxes.h`, `src\sightpick.h`, the RX01's row and the rail's two rows in
`src\skin.cpp`, the RX01's row of `tools\gunbodyfit.cpp` (its corners in `src\gunbodies.h`), `tools\g3a3sighttest.cpp`. The review of the same day
settled (below): every row but the G3A3's sights along the gun's z as before, the RX01 measured per gun, the shared glass by the latest body, the
reflex axes by the sight's kind. Brought up to main f7c8188 on 2026-12-02 and tested offline again (Tests, below). After its merge the project's
folder needs one mesh made from the game's files before `gunbodyfit --check` and the self-test pass again (the data steps below); the in-game
measuring runbook is the last section but one.

## In short

- **The ACOG on the G3A3 is the M416's own ACOG.** The G3A3's socket names the very same two meshes as the M416's (`acog_scope_1p_mesh`
  58FB1314..., `acog_zoom_1p_mesh` 818A3272...), so its six draws are the M416's ACOG's keys (`src\acog.h`), byte for byte the game's dumps of
  it. The ACOG row of `kHeldSights` that the bridge M249 got is therefore the G3A3's row too, with nothing to add: drawn where the game puts it
  on the gun, its lens 3.44x with the second renderer's real picture (the G3A3's own zoom for it is the same 4x level, FOV 17.2), its marks
  `scopemarks::kAcog` (its zoomed model is the same mesh, drawn at the same ZoomRenderFov 15 that kAcog was baked with), its line along the
  G3A3's irons (0.48 degrees), the bullets through its glass. **New for it:** the HK claw rail every optic of the G3A3 sits on is a draw of its
  own (1362/0, depth 1362/1362): registered as the G3A3's own part (`kHeldParts`), so it lies and flies with the gun from its first draw.
- **The RX01** has a row now (`src\rx01.h`): its draws, glass, eyepiece, radius, the ring inside its glass, power 1, and its dot's own triangles
  from the game's zoomed reticle mesh. The game draws its dot **only zoomed** (unzoomed: body, glass and a thin ring, no dot), so the mod must
  draw it on the lens, and for that numbers only the game gives are needed, two of them **the gun's**: the dot sits on a socket of its own at a
  different distance ahead of the RX01 on each gun (the data: the UMP-45's 8.1 cm, the M416's 13.3, the G3A3's 18.1, the AKS-74u's 19.9) and each
  gun zooms it by its own modifier, so the zoomed eye in the dot's bone 0 and the view's forward there are measured **per gun** (`rx01::kOnGuns`,
  a row for the G3A3 today); the dot's colour is the sight's. **Measured on the G3A3 on 2026-12-02 (R3, below): its row and its colour (red) are
  in**, its dot baked with the game's zoomed eye moved across onto the dot's middle (the game's eye sits 5.2 mm right of it: "R3, done"). Its lens is
  drawn only with weapon.txt `rx01lens 1` (off by default, till R5 films it); off, and on every other gun, it's refused and the log says why once a
  launch for each gun. A gun with no row (the UMP-45 of Comrades, the AKS-74u) is refused with its own reason, never given the G3A3's dot. Refused, the
  RX01 is drawn as the game draws it, moved with the gun, and its bullets go through its glass's middle (2.45 cm over the irons' line, which the RX01's
  body hides). Its hull corners are in `src\gunbodies.h` (a dropped gun lies on it).
- **The G3A3's sights' line falls with its gun's** (the ACOG's row and the RX01's say `gunsLine`, as the bridge M249's ACOG did); **every other
  row stays along the gun's z, as before, bit for bit** (`HeldSight::gunsLine` off by default, the review of 2026-11-25). Found here, not yet
  changed: a held gun is raised by its `up` so its sights look along the aim and its bullets fly along the aim, so a reticle drawn along the gun's
  z lies `up` degrees off them (the table below). weapon.txt **`sightsline 1`** puts every row on its gun's line for R5's film (0 or no line: as
  before); the default changes only after that film and a review of its own.
- **The M145** (Montes's M240 in Uprising, the M60E4 in Kaffarov): not built; its numbers are below for its lane (it rides a feed cover).
- **The Kobra's marks were 20% too large** on every gun: K1 measured the game's own projection, 6.314 (FOV 18), and they are baked with it now ("K1,
  done").

## The numbers and where each comes from

| What | Number | Source |
|---|---|---|
| G3A3 sockets, all on `Wep_Root`, unturned | rail (0, 0.0968772, 0.3823951); ACOG (0, 0.0968772, 0.3668924); RX01 (0, 0.0968772, 0.3795017); RX01's dot (0, 0.0968772, 0.5601961) | `Weapons/G3A3/G3A3`: WeaponRegularSocketObjectData F55F429A, 6BAAB539, CF61CFA0, B597CCCC |
| `Wep_Root` is the G3A3's frame (bone 0, model space) | the rail at its socket: 4 of its 796 vertices within 1 mm of the receiver's, 32 within 3 mm, nearest 0.8 mm; the ACOG's and RX01's bases (y 0.0927, 0.0920) clamp the rail (top 0.0996) | the meshes (g3a3sighttest g2); in the game: R2 |
| ACOG's meshes | the M416's own (same GUIDs); six draws 9273/12, 9273/9594, 72/9285, 12/0, 129/9357, 108/9486 | `Weapons/M416/M416`, `acog_scope_1p_mesh`; byte for byte `build\survey\M249ACOG_mesh_*` |
| ACOG zoom on the G3A3 | Aim_Default_4x (modifier 8189FFAD) -> 4_0xZoom FOV 17.2 -> 3.442x (acog::kPower 3.44) | `Weapons/G3A3/G3A3`, `Weapons/Common/AimingControllers/Aim_Default_4x`, `Weapons/Common/ZoomLevels/4_0xZoom` |
| ACOG marks' projection on the G3A3 | ZoomRenderFov 15 (modifier 6F5A355A) -> 7.596, kAcog's bake | `Weapons/G3A3/G3A3`; `tools\recoil\unlocks.tsv` the same |
| Claw rail draws | 1362/0 (stride 32), depth 1362/1362 | `weapons/accessories/hkrail/hkrail_1p_mesh` |
| RX01 draws | body 6642/210, depth 6642/7020, glass 210/0 (Zoom_Glass, 48 vertices), ring 168/6852 (Scope_HUD_Preset, 112 vertices) | `weapons/accessories/rx01/rx_01_1p_mesh` and its materials |
| RX01 glass | two rings: nearest the eye z 0.03906, 8.49 mm round (-0.00018 0.03421); rim z 0.03958, 10.96 mm round (-0.00045 0.03412) | the mesh (g2) |
| RX01 eyepiece, radius | (0, 0.0342, 0.0391), 11.5 mm (the rim 11.42 mm from it at most) | the glass's middle on the dot's line |
| RX01 ring | flat at z 0.04294, 9.40 mm round (-0.00025 0.03411) | the mesh |
| RX01 dot (zoomed only) | 60/0, 21 vertices, a disc 0.67 mm round (0 0.0342), flat; its place on the sheet u 0.0009-0.0358, v 0.9648-0.9995 (the sheet's bottom-left corner) | `weapons/accessories/rx01/rx01_reticule_small_1p_mesh` (the G3A3's socket B597CCCC: Asset1p none, Asset1pzoom this) |
| RX01 power | 1 (no aiming modifier: the gun's own Aim_Default_IronSight, DefaultIronSights FOV 40, as the Kobra) | `Weapons/G3A3/G3A3`, `Aim_Default_IronSight`, `DefaultIronSights` |
| RX01 dot's projections | kWeapon 6.69116 (ZoomRenderFov 17, modifier EA4C9145); kWorld 2.74748 (FOV 40) | the same; `unlocks.tsv` g3a3/u_g3a3_rx01 17 |
| RX01 recoil column | the Kobra's (red dots): the G3A3's eye[1] 1.0 = its data's ZoomedKickbackFactor 1.0 for the RX01 | `src\recoilguns.h`, `unlocks.tsv` |
| RX01 hull corners (kAttach) | box (-0.017 -0.005 -0.054)..(0.022 0.051 0.054), 8 points | gunbodyfit from `rx_01_1p_mesh`'s 6642/210 (`build\gamemesh\rx_01_1p_mesh`) |
| **RX01 zoomed eye in the dot's bone 0, on the G3A3** | **(-0.0052, 0.0373, -0.4026)**: `Glass 60/0: the view in its bone 0` at 07:05:24.404 (glassdump 87), (-0.0053, 0.0373, -0.4027) at 07:05:29.727 (88); on the frame (-0.005, 0.134, 0.158) in all 13 seconds 07:05:22-34. 5.2 mm right of the dot's middle (the bake moves it across: "R3, done") | R3, 2026-12-02 |
| **RX01 zoomed view's forward there, on the G3A3** | **(0.00009, -0.00761, 1)**: the mean of the 13 seconds (the game's sway: x from -0.0019 to 0.0019, y from -0.0085 to -0.0067); 0.436 degrees down, 0.044 off the G3A3's sights' line (0.48); glassdump 87's one sample (0.0005, -0.0069, 1.0000) | R3, 2026-12-02 |
| **RX01 dot colour** | **(1, 0, 0)**: `Glass 87_60_0: its pixel shader's constants 1, c0: 1 0 0 0` (88 the same) | R3, 2026-12-02 |
| RX01 dot's projections on the G3A3 | `Glass 87_60_0: the view's projection 6.691: a FOV of 17.00` (kWeapon) and `FOV: source 40.0` (kWorld), as the data says | R3, 2026-12-02 |
| **RX01 on any other gun** | **NOT MEASURED**, no row: the UMP-45 (Comrades), the AKS-74u, the rest (each its own socket, modifier and eye) | R3 on that gun |
| The parts on the G3A3's frame | the RX01's bone 0 at (-0.0003, 0.0971, 0.3799) unzoomed (R2, 07:05:00) and (0.0002, 0.0967, 0.3799) zoomed, the data's (0, 0.0969, 0.3795); its dot's bone (0.0002, 0.0967, 0.5606), the data's 0.5602: all within 0.5 mm | R2, R3, 2026-12-02 |
| The Kobra's projection (K1) | `Glass 83_18_0: the view's projection 6.314: a FOV of 18.00` (06:32:53, the AKS-74u); kKobra rebaked with it | K1, 2026-12-02 |
| G3A3's zoomed eye through the ACOG | not measured; kAcog uses the M416's (0, 0.0317, -0.2674); on the M249 the game's own was within 4% of it | R4 (a comparison only) |

The ACOG's projection rule is borne out where it was measured: ZoomRenderFov is the first person's zoomed projection (the M4A1's EoTech: data
20, its own draw 5.671 = FOV 20.00; the M249's ACOG: data 15, its own draws 7.596 = FOV 15.00).

### Every held sight's line: the guns a change of the default would move

With `sightsline 1` (and, once R5 is filmed and reviewed, by default) each of these guns' table sights would have its reticle on its bullets' line
instead of `up` off it; today (`sightsline 0`, no line) they are as they always were. `up` from `kHeldKinds` (degrees; the PKP's `pkprows::kUp`):

| Gun | `up` | Reticle off its bullets today | At 50 m | Its sights of the table (as carried in the campaign) |
|---|---|---|---|---|
| KH2002 | -0.47 | 8.2 mrad | 41 cm | Kobra, PK-AS, PK-A, PSO-1 (Uprising's drops: `weapons-catalog.md`) |
| AKS-74u | -0.42 | 7.3 mrad | 37 cm | the Kobra (Uprising's kit, the whole mission) |
| M240 | 0.22 | 3.8 mrad | 19 cm | any of the table on it |
| AEK-971 | 0.21 | 3.7 mrad | 18 cm | any of the table on it |
| PKP | 0.14 | 2.4 mrad | 12 cm | any of the table on it |
| UMP-45 | 0.05 | 0.9 mrad | 4 cm | any of the table on it (its RX01 refused) |
| AK-74M | 0.03 | 0.5 mrad | 3 cm | any of the table on it |
| G3A3 | 0.48 | 8.4 mrad, but its ACOG and RX01 are on the line already | - | ACOG, RX01 (their rows' `gunsLine`) |
| M249 | 0.78 | its ACOG on the line already (its row) | - | ACOG |

Unchanged either way (`up` 0, the same arithmetic): the AN-94, the RPK-74M, the M16A4, the M4A1 (its EoTech), the Mk11 (its rifle scope), the
M1014, the Saiga 12K. The bullets themselves never moved: they fly the sights' line through the glass (`aimrules::HeldShotLine`) either way.

## What the code does

- `src\skin.cpp` `kHeldSights`: row 8, the RX01 (`kHeldSightNames` "RX01"), its marks by the gun it's on: `HeldSight::marksOn` =
  `rx01::MarksOn`, `HeldSight::unmeasuredOn` = `rx01::WhyNot`, both by the gun's colour draw (`HeldKind::bodyIndices`). On a gun where it has no
  marks it gets no lens and no window (`Scope: the RX01 on the G3A3 has no lens yet: ...`, once a launch for each gun and sight), reports power 1
  to recoil, and keeps everything else (its draws its own lying and flying, its glass the bullets' line). A static_assert holds every row to "its
  marks, or its marks by the gun with why not, never both or neither"; another in rx01.h holds every gun to "marks or a reason".
- `HeldSight::gunsLine` defaults to false, as before; the ACOG row and the RX01 row say true. weapon.txt `sightsline 1` (`g_sightsLineAll`)
  sets it for every row, read like `heldshot` (a line taken away is the default again at the next read; a change is logged).
- `src\lensaxes.h` (ScopeLens's axes, one pure function): a reflex sight whose line falls has its y made square to that line, so its glass shows
  what's round it and its reticle's middle lies on its line. Without, the shader's slope on the gun's own y put the reticle's middle on what's
  along the line but shifted the eye's picture in the glass by the fall (7 mrad on the AKS-74u: a step of about 9 pixels at the glass's rim).
  Which is a reflex sight the caller says (`reflex`): a held sight by its row's own power, the game's (`SightReflex`: the Kobra, the EoTech, the
  RX01); the M416's ACOG always a magnified sight's, whatever weapon.txt's `scopepower` (at 1.1 it once would have taken the reflex axes).
  Magnified sights keep the gun's y, as the M416's and the M249's ACOGs always had; with no fall every axis is the gun's, bit for bit. Today only
  the RX01 (refused) is a reflex row on a falling line, so no lens drawn by default takes the new axes; `sightsline 1` gives them to the Kobra.
- Which row a sight's own draw is (`SightOwnRow`, `src\sightpick.h`): of the rows it's a draw of, the one whose body was drawn last within two
  frames (a tie: the first, as before). The Kobra's glass and the RX01's are one key (210/0): at a change from a Kobra's gun to an RX01's the
  first row with its body lately (the Kobra's) used to take it for one or two frames (its lens and dot in the RX01's glass). A static_assert holds
  no sight's own draw to be any row's body or depth pass, so it's taken once a draw.
- `kHeldParts`: the G3A3's rail, colour and depth.
- `g_sightLensOff` 8 -> 12 rows (weapon.txt `sightlens n` for row 8 too).
- `src\recoilrun.cpp` EyeFactor: row 8 the Kobra's column; recoilruntest 23 checks it. `src\skin.h`: the rows' list (9 and 10 free; a row 10
  would need the M416's ACOG moved off 10).
- `tools\gunbodyfit.cpp` `kSights`: the RX01 (6642/210) read from `build\gamemesh\rx_01_1p_mesh\` (`Sight::file`), its command named when it isn't
  there (`Sight::make`); `src\gunbodies.h` gains its kAttach row and nothing else (bodytest's points the same byte for byte).
- When R3's numbers come in: put the gun's eye and forward in its row of `rx01::kOnGuns` and set its `eyeMeasured`, the colour in `rx01::kColour`
  and `kColourMeasured`, build: the dot is baked at compile time by `rx01::BakedAlong` from the view's own forward (along z it is
  `sightmodels::Baked`, which g3a3sighttest g5 holds to scopemarks.ps1: it makes kKobraBright and kAcogDark again to 6e-6). Done for the G3A3 on
  2026-12-02; the bake's eye is `rx01::BakeEye`'s (the measured one moved across onto the dot's middle: "R3, done").
- A lens measured but not yet filmed waits for its weapon.txt word: `skin.cpp`'s `kLensWords` (the RX01's body, `g_rx01Lens`, why), which
  `SightRefused` answers by after the row's own reason. `rx01lens 1` (read like `sightsline`: its line gone, off at the next read) draws the RX01's lens
  where its row is measured; off (the default) the log says `Scope: the RX01 on the G3A3 has no lens yet: its dot is measured on this gun but not yet
  filmed in the game: weapon.txt "rx01lens 1" draws it ...` once a launch.

## Not built, not done

- The RX01's lens by default: measured on the G3A3 (R3, 2026-12-02), drawn with `rx01lens 1` only, till R5's film; on every other gun, R3 on that
  gun first. Without it a G3A3 with an RX01 shows only its thin ring: its body hides the irons and the game draws no dot unzoomed (the owner's EoTech
  complaint of 11-13).
- Every other row on its gun's line (the table above): `sightsline 1` only, till R5's film and its own review.
- The M145 (below). The ACOG on any gun but the G3A3 and the M249 is the same row (by its draws), never looked at on another gun.
- The ACOG's look on the G3A3 in the headset.

## After the merge: the data steps, in the project's folder

A merge brings the code and `src\gunbodies.h`, never `build\`. The RX01's corners in gunbodies.h were fitted from its body's mesh, which the
project's `build\` doesn't have (2026-12-02: no `build\gamemesh`, no `build\gamedata`). Until step 2 is done, `gunbodyfit --check` fails in the
project's folder, and with it the self-test's row "Gun bodies match their meshes" (`tools\selftest.ps1`). None of this has been run in the project's
folder yet. Once the merge is on main, from the project's folder in a Command Prompt, in this order:

1. **Build the merged code**, if the merge's own build hasn't: `start "" /low /b /wait build.bat`. Then `build\gamesounds.exe`,
   `build\gunbodyfit.exe` and `build\g3a3sighttest.exe` are the merged ones (the project's gunbodyfit.exe of 2026-11-25 has no RX01 row).
2. **The RX01's mesh, from the game's own files:**

   ```
   build\gamesounds.exe --mesh weapons/accessories/rx01/rx_01_1p_mesh --out build\gamemesh\rx_01_1p_mesh
   ```

   It finds the game by itself (the registry's Install Dir, then Steam's libraries: on this PC `E:\SteamLibrary\steamapps\common\Battlefield 3\`),
   only reads that folder, at background priority, and writes 16 files into `build\gamemesh\rx_01_1p_mesh\` (made if missing), nothing else. If it
   says the game wasn't found (exit code 3), add `--game "E:\SteamLibrary\steamapps\common\Battlefield 3"`. **Never `--out build`**: the RX01's
   glass is the draw 210/0, and `build\mesh_210_0_*` (an older dump under that key, the one the Kobra's glass row names) would be overwritten.
   Its last four lines, exit code 0:

   ```
   --mesh: weapons/accessories/rx01/rx_01_1p_mesh: 210 indices from 0, 48 vertices of 32 bytes from 0, 0 bones: ...\mesh_210_0_*
   --mesh: weapons/accessories/rx01/rx_01_1p_mesh: 6642 indices from 210, 2002 vertices of 32 bytes from 1536, 0 bones: ...\mesh_6642_210_*
   --mesh: weapons/accessories/rx01/rx_01_1p_mesh: 168 indices from 6852, 112 vertices of 32 bytes from 65600, 0 bones: ...\mesh_168_6852_*
   --mesh: weapons/accessories/rx01/rx_01_1p_mesh: 6642 indices from 7020, 1153 vertices of 16 bytes from 69184, 0 bones: ...\mesh_6642_7020_*
   ```

   Each of the four draws gets `_vb0.bin` (87 632 bytes: the mesh's whole vertex buffer), `_ib.bin` (27 324 bytes: its whole index buffer),
   `_bones.bin` (4 096 bytes: an identity palette) and `_dump.txt` (its draw, stride and offset, as in the lines above). They are the bytes this
   branch's corners and tests came from: every `_vb0.bin`'s SHA-256 begins `E97AA23D51BACED5`, every `_ib.bin`'s `14142437510E9B40`, every
   `_bones.bin`'s `91232DD1CA1D9EF0` (`powershell -NoProfile -Command "Get-FileHash build\gamemesh\rx_01_1p_mesh\* | Format-Table Hash, Path"`).
3. **The check**, which writes nothing:

   ```
   build\gunbodyfit.exe build src\gunbodies.h --check
   ```

   Its last line: `--check: src\gunbodies.h against the meshes: 0 numbers (of 2088) off by more than 1 mm`, exit code 0. Without step 2 (tried
   2026-12-02 against the project's own dumps, read only): `141 numbers (of 2060) off by more than 1 mm; first make what isn't here yet: the
   RX01's: build\gamesounds.exe --mesh weapons/accessories/rx01/rx_01_1p_mesh --out build\gamemesh\rx_01_1p_mesh`, exit code 141. The 448 other
   dumps it reads (`build\mesh_*`, `build\gun_*.bin`) are byte for byte the ones this branch's 0 of 2088 came from. Never without `--check` here:
   nothing in the header needs writing.
4. **Optional: the files g3a3sighttest's g2 (the meshes) and g3 (the game's data) read**; without them those two skip. The meshes, at the same
   prompt (in a .bat file write `%%m` and `%%~nxm`; `%~nxm` is the part after the last slash):

   ```
   for %m in (acog/acog_scope_1p_mesh acog/acog_zoom_1p_mesh hkrail/hkrail_1p_mesh rx01/rx01_reticule_small_1p_mesh) do build\gamesounds.exe --mesh weapons/accessories/%m --out build\gamemesh\%~nxm
   build\gamesounds.exe --mesh weapons/g3a3/g3a3_1p_mesh --out build\gamemesh\g3a3_1p_mesh
   ```

   The data: six files of the public dump of the game's data (Venice-EBX), each copied flat into `build\gamedata\`: `Weapons/G3A3/G3A3.txt`,
   `Weapons/M416/M416.txt`, `Weapons/Common/AimingControllers/Aim_Default_4x.txt` and `Aim_Default_IronSight.txt`,
   `Weapons/Common/ZoomLevels/4_0xZoom.txt` and `DefaultIronSights.txt`. While this branch's worktree is still there, both folders can come from
   it instead (robocopy's exit code 1 means files were copied):

   ```
   robocopy "<the lane's worktree>\build\gamemesh" build\gamemesh /E
   robocopy "<the lane's worktree>\build\gamedata" build\gamedata /E
   ```

5. **The test:** `build\g3a3sighttest.exe` from the project's folder: `41 checks, 0 failed, 0 skipped` with step 4, `22 checks, 0 failed, 2
   skipped` without it (g2 and g3). The self-test's "Gun bodies match their meshes" passes from step 3 on.

`tools\sightmodels.ps1` needs no run: `src\sightmodels.h`, which it writes from `build\gamemesh`, comes with the merge.

## Tests

`build\g3a3sighttest.exe [<build folder> [<src folder> [<unlocks.tsv>]]]` (by default `build`, `src` and `tools\recoil\unlocks.tsv` of the folder it
runs in): 46 checks since 2026-12-02 (g1 tables 8, g2 meshes 11, g3 data 8, g4 the line and the lens's axes 7, g5 the lens by the gun, the G3A3's
measured row, its decision, the lens's word and the bakes 9, g6 the Kobra's projection 1, g7 the shared glass 2). On 2026-12-02 (lane-sights-1202):
46 of 46 with the project's `build` and that branch's `src`; from the project's folder before the merge its g5 lens-word check skips (main's `src`
has no `sightlines.h` yet: not this test's sources), 45 of 45; from the branch's worktree 25 of 25 with 4 skipped (no `build\gamemesh`, `gamedata`,
mesh dumps there).
Before that date: 41 checks. It reads `src\skin.cpp` and `src\gunbodies.h` as well, so before the merge, run from the project's folder, its six
checks of this branch's rows fail on main's sources (2026-12-02: `22 checks, 6 failed, 2 skipped`). This branch's own, from the project's folder:
`<the lane's worktree>\build\g3a3sighttest.exe "<the lane's worktree>\build" "<the lane's worktree>\src"`:
`41 checks, 0 failed, 0 skipped`.

On the merge with main f7c8188 (2026-12-02; built and run at idle priority, never playtest or xrtest): from the project's folder 72 of the 73 test
programs pass, g3a3sighttest as just said; from this worktree's folder, on the merged sources, 71 of 73: m249acogtest a2 and a3 and m249test w4
fail on recordings this worktree's `build\` lacks (36 of the project's 93 `survey\M249ACOG_*`), and both pass from the project's folder (42 of 42,
66 of 66), every check of theirs that reads the sources passing either way. `gunbodyfit --check` 0 of 2088 off (this worktree's dumps),
`recoilgen.ps1 -Check` the tables', selftestrules 5 of 5, the 71 PowerShell tools parse, recoilruntest's row 8 (the RX01's column) passes.

## In-game measuring runbook (nobody in the headset; never while the owner plays)

What it settles: the three numbers the RX01's lens waits for on the G3A3 (R3, the only step that changes code); that the parts sit where the data
says (R2); the ACOG's zoomed eye on the G3A3 against kAcog's (R4, a comparison); the Kobra's projection (K1, on the AKS-74u Uprising gives: no
pick-up); then the films (R5). Every reading is a line of `build\bf3vr.log` written by code already in main (drawscan, glassdump, heldlog and the
camera's once-a-second FOV line): nothing new is needed to measure. The game must run main with this merge in it (the log says `Scope: the RX01 on
the G3A3 has no lens yet: ...` once an RX01 G3A3 is in hand).

### Before every run, and after

- Nobody in the headset: the log's last `Session state -> N` isn't 5, no 5 since the last wake, `Head rough`'s place under 0.06 mm (the films'
  guard). One agent drives the game; builds and test programs at idle priority while it runs.
- God mode on: `bf3vr.ini` `[god] enabled=1` (End toggles it and saves it: put it back on).
- weapon.txt only through `tools\weaponkeep.ps1`, never Git Bash's grep or sed (they strip its CRs): `. ".\tools\weaponkeep.ps1"`,
  once `WkStart "build\weapon.txt" -HandOver -Name g3sights`, for each step `WkPut <that path> @(<the step's lines>)` (its
  lines first, every other line found kept), and at the end, whatever happens, `WkBack <that path>` (the stand-in, forcehand and forceheadless at 0,
  the found bytes back; `WkSame` says it held). The mod reads the file every 300 ms: give each write 1 s.
- Each step's lines are those of the log from its length taken just before the step (the probes' `LogSince`, `build\guntools\sbprobe\wt.ps1`).
- The game's own zoom is the right mouse button held by SendInput with the game in front (the EoTech's probe, `build\designs\sb_eotech_probe.md`).
  `build\guntools\sbprobe\wt.ps1` has the button (`[SbIn.U]::Right($true)`, `($false)`) and the game-in-front check (`GameFront`), but its own
  writer `WtWrite` puts back a weapon.txt of 2026-11-13: never use that part. Zoomed shows in the once-a-second `FOV: source 40.0` (the RX01, the
  Kobra, the irons) or `FOV: source 17.2` (the ACOG), 55.0 unzoomed. The button is let go at the end of every zoomed step, whatever happens.
- The base lines every step starts from (the stand-in holds the gun near the eye, also with a controller still awake; the held gun's line once a
  second; the split picture for stills):

  ```
  standin 1 0 0 -0.03 0.05 0.33
  forcehand 1
  forceheadless 1
  heldlog 1
  streamview 0
  ```

- drawscan says each kind of draw once a launch (its list is never cleared) and glassdump each draw once for each number, so every step below has
  a glassdump number of its own; a draw already scanned earlier in the launch has its `Draw scan:` line earlier in the log.
- `drawscan`, `glassdump` and `heldlog` stay as last written when their lines go (WkBack zeroes only the stand-in's words): every step ends by
  writing the base lines with `drawscan 0` and `glassdump 0`, and the run by writing `heldlog 0` too, 1 s before `WkBack`.

### R1, a G3A3 with each sight in the hands: where Uprising drops one

From the level's data (the public dump's `Levels/SP_Earthquake2` and the kits in `Characters/Soldiers/Customizations`, read 2026-12-02 from the
survey's copies in the scratchpad's `missions\uprising\` and `vebx\`), never seen in the game:

- Two kits carry a G3A3 with a sight: **PLR_Assault** and **PLR_Assault_Flashlight** (the same guns, the second with torches). Each gives its
  soldier one of 23 guns in slot 0: 7 AK-74M, 8 KH2002 and 8 G3A3, of which 6 bare (`Weapons/Common/NoOptics`), **1 with
  `Weapons/G3A3/U_G3A3_ACOG` and 1 with `Weapons/G3A3/U_G3A3_RX01`**. Both drop the gun at death (`DeathPickup`
  `AI/Pickups/DefaultAIDynamicPickup`, `DisableDeathPickup False`). If the game picks one of the 23 evenly (how it picks isn't in the data:
  inferred), a soldier of these kits carries the ACOG G3A3 1 time in 23 (4.3 %), the RX01 G3A3 1 in 23, any G3A3 8 in 23 (35 %).

| Area | Soldiers with those kits | How many | Notes |
|---|---|---|---|
| Parking Lot (a checkpoint on entering) | 2 of the 8 guards, the "AK men" (`ParkingLot_LOG.txt`: spawns BABF93BF and 213EA82D, `Template_PLR_Assault`) | 2, once | spawned with the lot's guards; the way on opens when all 8 are dead |
| Rift (no checkpoint: the garage's is before it) | the 3 AK men (`Rift_LOG.txt`: CB10A8E9, 5D6CA8CD, 3D381562, `Template_PLR_Assault`), given `PLR_Assault_Flashlight` once all three are in (`Rift_SCM.txt`, CustomizeSoldier 3660A8E0) | 3, once | the two extras the quake kills after 6.5 s get the flashlight kit too (CustomizeSoldier 9E3A27B1); whether an extra drops its gun isn't known |
| Staging Area (a checkpoint) | 7 of its 11 respawners (`Prefabs/Logic/Enemy_StagingArea_Respawner`, `Template_PLR_Assault`); the other 4 are given `PLR_Heavy_Support` (PKP, 2) or `PLR_Extremist` (2) as they spawn (`StagingArea_ENEMY.txt`) | one alive at a time each, back 1 to 3 s after a death, while the level keeps them running | the only source that doesn't run out: on average 23 kills of those 7's soldiers for each sight, about 36 kills in all |
| Meat Market | the truck's four (`Prefabs/anim/SP_Earthquake2_ExitTruck`, `Template_PLR_Assault_Flashlight`), the looping extras, the four actors | - | **not a source**: the knife only, and a guard killed raises the alarm (the mission fails 1 s later); the actors (CannedScenarioSoldier) drop nothing |
| Bazaar | the guard the stab kills (`Template_PLR_Assault_Flashlight_MallFloor`, a template of its own) | 1 | its kit not read |

- The Parking Lot and the Rift together are 5 soldiers: an ACOG G3A3 in about 1 run in 5 (1 - (22/23)^5 = 20 %), an RX01 G3A3 the same, either
  sight 37 %.
- Who takes it: **an agent can, with nobody in the headset** (the Uprising run of 2026-12-02 took the RX01 G3A3 so, 07:02-07:05, part 3 of
  `build\handover\UPRISING_RUN_2026-12-02.md`), or the owner, playing. The headless way, as that run did it:
  1. Load the Parking Lot's save, `build\saves\up_OutsideBazaar_2026-12-02` (the checkpoint "Outside Bazaar", written on reaching the second bazaar
     marker; the soldier on the street west of the lot at (-79.7, 63.1, -69.6)): the owner's live save backed up first and put back after (hash check),
     as every session's.
  2. **Re-roll the guards:** every LOAD LAST CHECKPOINT (by keys, each menu step checked on a picture; never RESTART MISSION) gives the lot's two
     PLR_Assault men (spawns BABF93BF and 213EA82D) a new one of the kit's 23 guns each; read who carries what (each soldier's slots and unlocks, read
     only), about 16 s a load, until one has `U_G3A3_RX01` (or `U_G3A3_ACOG`). The run's fourth load gave one.
  3. **The fight:** face him and tap the left mouse button once a 1.0-1.3 s (the game's own fire, past the mod's trigger: a fight, never a test of
     the trigger; one-handed the AKS-74u kicks up 17-20 degrees a tap, so single taps with a pause), from cover; walking down into the lower lot
     unseen has a guard's "spots the player" scene kill the soldier (06:51:49, god mode or not): go down only once the lot is alerted.
  4. **The pick-up:** his drop lasts 180 s; within 1.1 m hold R 1.3 s (the game's own pickup). The log then says `Pickups: the game's own pickup (R
     held): the G3A3 into slot 1`, `Held gun: 23064 indices in hand`, `Recoil: the G3A3 set up from slot 1`.
  The run's scripts for steps 2 and 3 (`reroll.ps1` with `menuload.ps1` and `soldguns.ps1`; `attack.ps1`) are in the session's scratchpad, folder
  `up1202`, which can be cleared: copy them into `build\guntools` (and their folder line) before relying on them. On that run the Rift had three RX01
  G3A3s with torches (one of its three AK men, slot 17, and both its extras): a second source, with no checkpoint of its own (the garage's "SaveHouse",
  `build\saves\up_SaveHouse_2026-12-02`, is the one before it).
  A dropped gun's optic isn't drawn on the ground (pickups `parts` off): take each G3A3 and look. Then, with the area quiet
  (the Parking Lot or the Rift cleared; the Staging Area's respawners don't stop), the controllers down and the headset off, the G3A3 still the gun
  in hand: R2 to R4 in that same run. **No checkpoint load after the pick-up**: a load at the Parking Lot or the School gives the kit again (the
  Silenced kit, every other gun taken).
- The test switch of the held guns is no way here as it stands: `build\guntools\gunswitch7.ps1 -XHalf -Gun G3A3/G3A3` makes the M416's
  blueprint another gun, and Uprising's kit has no M416 (its slot 0 is the AKS-74u). Untried: the AKS-74u's blueprint swapped instead
  (`build\guntools\blueprintswap.ps1 -FromName Weapons/AKS74u/AKS74u -ToName Weapons/G3A3/G3A3`, then LOAD LAST CHECKPOINT at the Parking Lot or
  the School, where the kit is given again), with the kit's `Weapons/AKS74u/U_AKS74u_Kobra` standing in for the G3A3's sight unlock (as
  `build\guntools\attach.ps1` does with the M416's ACOG): a lane of its own, the owner's save backed up first, never RESTART MISSION.

### R2, the draws and where they sit (unzoomed; changes nothing)

Write the base lines and `drawscan 300`, `glassdump 71` (the ACOG G3A3) or `glassdump 72` (the RX01 G3A3); wait 5 s; write the base lines with
`drawscan 0` and `glassdump 0`. Read:

- the G3A3: `Draw scan: 23064 0 0 stride 48 stencil 32: ...` and `Draw scan: 23064: the view in its bone 0: eye (...)`;
- the claw rail (`g3a3sights::kRail`, `kRailDepth`): `Draw scan: 1362 0 0 stride 32 ...` and `Draw scan: 1362 1362 0 stride 16 ...`;
- the ACOG (`acog.h`'s six): `Draw scan: 9273 12 0 ...`, `9273 9594 0`, `72 9285 0`, `12 0 0`, `129 9357 0`, `108 9486 0`;
- the RX01 (`rx01::kBody`, `kDepth`, `kGlass`, `kRing`): `Draw scan: 6642 210 0 stride 32 ...`, `6642 7020 0 stride 16`, `210 0 0 stride 32`,
  `168 6852 0 stride 32`, no `60 0 0` (its dot is drawn only zoomed), and once a launch `Scope: the RX01 on the G3A3 has no lens yet: its zoomed
  eye on this gun and its dot's colour aren't measured yet (glassdump with the RX01 zoomed on it: docs/research/g3a3-sights.md R3)`;
- where a part sits on the gun: its glass's `Glass 72/9285: the view in its bone 0: eye (gx gy gz), forward (...)` (the ACOG) or `Glass 210/0:
  ...` (the RX01; its ring's `Glass 168/6852: ...` is on the same bone) with the held gun's `Held gun: 23064: the view on its frame: eye (ex ey
  ez), forward (...)` of the same second. With the two forwards within 0.5 degree of each other (the part unturned on `Wep_Root`), its bone 0 on
  the gun's frame is (ex - gx, ey - gy, ez - gz): expected the ACOG (0, 0.0969, 0.3669) and the RX01 (0, 0.0969, 0.3795), within 2 mm (the frame's
  line prints whole millimetres, and unzoomed the game's sway moves the gun between the two lines: R3 and R4 take it again zoomed, steadier).

Goes into this doc's numbers table, the row "`Wep_Root` is the G3A3's frame" (its "in the game: R2"): the places measured and the log's time. A
draw missing, or a place off by more than 2 mm or 0.5 degree: stop, change nothing, say so (`g3a3sights.h`'s sockets and all that is placed by
them would be off by that much).

### R3, the RX01's numbers on the G3A3 (zoomed): the step that changes code

With the RX01 G3A3 in hand: the game in front, the right button down; after 2.5 s write the base lines and `drawscan 300`, `glassdump 81`; wait 3 s;
write the base lines with `drawscan 0` and `glassdump 0`; the button up. Then the same again with `glassdump 83`, a second reading.

| The log's line | Expected | Goes into |
|---|---|---|
| `Glass 60/0: the view in its bone 0: eye (x y z), forward (fx fy fz), the game's FOV 40.00` | x 0 and y 0.0342 within 1 mm (the dot's middle); z about -0.41 to -0.43 (the Kobra's -0.42, the EoTech's -0.41; the irons' zoomed eye, about 0.13 m along the frame, less the dot's socket at 0.5602 gives -0.43); the forward within 1 degree of (0, -0.0084, 1.0000), the G3A3's sights' line, 0.48 degrees down | `src\rx01.h`, `kOnGuns`' G3A3 row: `eye` {x, y, z}, `forward` {fx, fy, fz}, `eyeMeasured` true |
| `Glass 81_60_0: its pixel shader's constants 1, c0: r g b a ...` | a red: r near 1, g and b near 0 (the EoTech's was 1 0 0) | `src\rx01.h`: `kColour` {r, g, b}, `kColourMeasured` true |
| `Glass 81_60_0: the view's projection P: a FOV of F` | P 6.691, F 17.00 (its modifier's ZoomRenderFov 17) | a check of `kWeapon` (6.691156) |
| `FOV: source S, ...` (once a second, zoomed) | S 40.0 (DefaultIronSights) | a check of `kWorld` (2.747477, 1 / tan 20 degrees) |
| `Glass 210/0: the view in its bone 0: ...` with `Held gun: 23064: the view on its frame: ...` of the same second | the RX01's bone 0 on the frame (0, 0.0969, 0.3795) within 2 mm | R2's row, zoomed |
| `Draw scan: 60 0 0 ... stencil 32: ...` | there only zoomed | (its dot: `rx01_reticule_small_1p_mesh` 60/0) |

Two readings within 0.5 mm and 0.1 degree of each other: take the first; further apart: a third, and say so. P or S not as expected: put nothing
in (the dot's size hangs on them, and the game's data says 17 and 40): say so, and settle that first (`g3a3sights.h`'s `kRx01WeaponFov` and
`kRx01ZoomFov`, g3a3sighttest's g1 and g3).

The change, in a worktree of main, a change of its own with its review: in `src\rx01.h`

```cpp
    {"G3A3", 23064, kWeapon, kWorld, true, {x, y, z}, {fx, fy, fz}},
...
inline constexpr bool kColourMeasured = true;
inline constexpr float kColour[3] = {r, g, b};
```

then build (the dot is baked at compile time by `rx01::BakedAlong`, along that forward), `build\g3a3sighttest.exe` (g5 then says `G3A3 (its row,
measured): drawn` with the UMP-45 and the AKS-74u still refused, and its row `g5 the RX01's measured forward on the G3A3 N degrees off its gun's
sights' line (up 0.48)` passes under 1 degree), every offline program, R5 with the dot. In this doc the numbers table's three NOT MEASURED rows of
the G3A3's RX01 (the zoomed eye, its forward, the colour) get the numbers, the log's time and "R3". The log's `Scope: the RX01 on the G3A3 has no
lens yet` stops; on any other gun it stays.

#### R3, done (2026-12-02, the Uprising run, 07:05:22-34; the G3A3 taken from the Parking Lot's RX01 man at 07:04:40)

- The readings: the table above (eye, forward, colour, projections; the parts on the frame). P 6.691 and S 40.0 as the data says: nothing misread.
- **Off the runbook's expectation, weighed:** the eye sits 5.2 mm right of the dot's middle and 3.1 mm above it (the runbook expected both within
  1 mm). Up, the game agrees with itself: the view looks 0.436 degrees down (the 13 seconds' mean), so from 3.1 mm above it meets the dot's middle
  within 0.04 mm (0.2 mrad of the world). Across it doesn't: the view looks straight ahead (its x 0.0001 on average) from 5.2 mm right of the middle,
  steady over both readings and 13 s, where the game's eye with the G3A3's irons is on the gun's middle (x 0). In the flat game its dot would show 12.9
  mrad of the first person's slope, **31 mrad (1.8 degrees) of the world's, left of where its bullets go: 1.6 m at 50 m**. That is the game's zoom pose
  for this one sight on this one gun, not the sight: in VR the eye looks through the glass from wherever it is, and a red dot lies on its own sight's
  line, the line the mod's bullets fly (through the glass's middle, along the gun's sights' line).
- **Decided:** the eye is taken as measured along the line (the dot's size: 0.4026 m, the game's own) and up it (its height against the line: the
  game's own, 0.16 mrad), and moved across onto the dot's middle (`rx01::BakeEye`: x -0.00004 for -0.0052). The dot is then 0.48 degrees across
  (reach 0.0042 of slope), its middle 0.16 mrad off the line; kept as measured it would sit 31 mrad off every shot (g3a3sighttest g5 holds both). The
  forward is the 13 seconds' mean: the one sample of glassdump 87 (0.0005 -0.0069 1) would put the dot 1.9 mrad low, the sway's swing.
- `src\rx01.h`: `{"G3A3", 23064, kWeapon, kWorld, true, {-0.0052f, 0.0373f, -0.4026f}, {0.00009f, -0.00761f, 1.0f}}`, `kColourMeasured = true`,
  `kColour {1, 0, 0}`. Its lens waits for `rx01lens 1` (R5 first). The log's `Scope: the RX01 on the G3A3 has no lens yet` now says why that way.
- The G3A3's RX01 line stays the gun's sights' line (0.48 degrees down, its row's `gunsLine`), not the zoomed view's 0.436: 0.77 mrad (4 cm at 50 m),
  and the dot is centred on whichever line it's drawn along.

**Another gun with an RX01** (the UMP-45 of Comrades; the AKS-74u, if a level gives it one) gets its own `kOnGuns` row the same way: its colour
draw's index count (`kHeldKinds`), `weapon` = 1 / tan(ZoomRenderFov / 2) of its RX01 modifier and `world` = 1 / tan(FOV / 2) of its zoom, from the
game's data, and its own eye and forward; never the G3A3's (its dot's socket sits elsewhere: 8.1 cm ahead of the RX01 on the UMP-45, 18.1 on the
G3A3, 19.9 on the AKS-74u; the dot would be the wrong size, by about 20 % between the guns).

### R4, the ACOG on the G3A3 through the game's zoom (a comparison; changes nothing)

With the ACOG G3A3 in hand, as R3 with `glassdump 84` (zoomed: `FOV: source 17.2`). Read:

- `Glass 516/6957: the view in its bone 0: eye (x y z), forward (...)` (the zoomed model's dark lines) against kAcog's eye (0, 0.0317, -0.2674)
  (`tools\scopemarks.ps1`'s ACOG row, the M416's; the M249's own was within 4 % of it): x and y within 1 mm, z within 4 % (-0.257 to -0.278);
- `Glass 84_516_6957: the view's projection 7.596: a FOV of 15.00` (ZoomRenderFov 15, what kAcog was baked with);
- `Glass 516/6957` with `Held gun: 23064: the view on its frame` of the same second: the ACOG's bone 0 on the frame (0, 0.0969, 0.3669) within
  2 mm (its zoomed model is its socket's zoomed asset).

Goes into this doc's row "G3A3's zoomed eye through the ACOG". Off by more than 4 % in z: the ACOG's marks are that much the wrong size on the
G3A3: a finding for the ACOG row (an eye by the gun, as the RX01's), nothing changed here.

### K1, the Kobra's projection (the AKS-74u Uprising gives: no pick-up)

Any time from the bazaar door's stab on (the kit's AKS-74u with its Kobra), as R3 with `glassdump 82` (zoomed: `FOV: source 40.0`). Read:

- `Glass 82_18_0: the view's projection X: a FOV of Y`: the game's data says 18 for the AKS-74u's Kobra (as on 38 of the Kobra's 40 guns,
  `tools\recoil\unlocks.tsv`), X 6.314; `scopemarks::kKobra` was baked with 7.596 (15), never read off its own draw;
- `Glass 18/0: the view in its bone 0: eye (x y z), forward (...)` against the Kobra row's eye (0, 0.0402, -0.4236).

**K1, done (2026-12-02):** `Glass 83_18_0: the view's projection 6.314: a FOV of 18.00` (06:32:53, the AKS-74u zoomed); `Glass 18/0: the view in its
bone 0: eye (0.0001 0.0397 -0.4404)`: across 0.1 and 0.5 mm, along 1.68 cm (3.97 %) further than the row's. The row's `Weapon` is 6.314 now and
`src\scopemarks.h` was written again by the tool (only kKobraBright and kKobra's reach, 0.0284 to 0.0236, changed); g3a3sighttest g5's bake row is 6.314
and g6 checks the data's 18 on all 16 Kobras the campaign gives. The eye stays (under the 4 % line; the eye's distance is the gun's own): the AKS-74u's
own numbers are its own measured line's, `docs\research\aks74u-attachments.md` (weapon.txt `kobraline 1`).

Y 18 (X 6.314): the Kobra's marks are 20 % too large on every gun (7.596 / 6.314 = 1.20). The change, its own with a review:
`tools\scopemarks.ps1`'s Kobra row `Weapon = 6.314` (and its `Eye`, if off by more than 1 mm across or 4 % along); from the project's folder
`powershell -NoProfile -ExecutionPolicy Bypass -File tools\scopemarks.ps1` (it writes `src\scopemarks.h` whole from `build\mesh_*`: `git diff
src/scopemarks.h` must show only `kKobraBright` and kKobra's reach changed); `tools\g3a3sighttest.cpp`'s Kobra bake row in g5 (`{"the Kobra's dot
(kKobraBright)", 18, 0, 24, {0.0f, 0.0402f, -0.4236f}, 7.596f, 2.747f, ...}`) to the same numbers, or g5 fails; build, every offline program, a
film through the Kobra with the right eye on its line (the marks show in that eye only: R5). Y 15: kKobra is right on the AKS-74u; nothing changes.
Done (Y 18) on 2026-12-02; the film, with the sizes to expect and weapon.txt `kobrafov 15` (the old size, for the comparison and as the way back), is
`docs\research\aks74u-attachments.md` section 1, "What the game session must prove for K1".

### R5, the films (the films' tools; rounds only by `filmtrigger`)

As every film (stills by weapon.txt `burstnow N every`, a whole view and a dense one, both eyes; the log searched for `not finite`, `jumped` and
`Arms:`). The eye on a sight's line as `build\guntools\eotechfilm.ps1` puts it (`build\guntools\aligneye.ps1 -Y <the line on the frame> -Z <the
eye on the frame>`, by heldlog's line). **That puts the RIGHT eye on the line, and only that eye sees the marks**: the lens draws them by slope from
each eye's own centre of projection (`scopezoom.cpp`), as a real sight is seen, so an eye further from the lens's axis than the glass's radius (the
RX01's 11.5 mm) sees none; the left eye, 6.4 cm to the side, sees clear glass (`build\guntools\film_EoTech.png`, the EoTech the owner approved on
2026-11-13: its reticle in the right eye only; `film_ACOG.png` likewise). To film the left eye's too, align it in turn (`aligneye.ps1 ... -EyeX
-0.064`). **-Y is the line's height at the eye's z**, not at the glass: a row whose line falls with its gun's (`gunsLine`, the G3A3's 0.48 degrees,
tan 0.00838) rises toward the eye: y at the eye = y at the glass + (z of the glass - z of the eye) x 0.00838. The ACOG's line runs through its
eyepiece (0, 0.1286, 0.2996) on the frame: about 0.1292 some 7 cm behind it (z 0.23); the RX01's through its glass's middle (0, 0.1311, 0.4186):
**0.1333 at the game's zoomed eye, z 0.158** (the game's own eye there: 0.134). An eye 2.2 mm under the line (-Y 0.1311 at z 0.158) would see the
RX01's dot 0.48 degrees under the glass's middle, its own size off.

- The ACOG on the G3A3: its lens with the chevron and the real picture in the right eye (the left eye beside the scope sees past it), on the line at
  the zoomed eye and some 7 cm behind the eyepiece. Rounds: `filmtrigger 0.1 1 3` (three pulls of 0.1 s, the right trigger) written once and taken
  out, with the stand-in's look 45 degrees down or more (`standin 1 -70 ...`: filmtrigger fires only so; a few rounds, never toward the squad): the
  hits on the ground under a metre ahead (some 1.6 m at 45 degrees) on the chevron's tip.
- The RX01 on the G3A3 with weapon.txt `rx01lens 0` (the default): no lens, its ring drawn, `Scope: the RX01 on the G3A3 has no lens yet: its dot is
  measured on this gun but not yet filmed ...` once, the rounds through its glass's middle; with `rx01lens 1` (`Held gun: the RX01's lens drawn on a
  gun whose RX01 row is measured ...`), the right eye on the line (`aligneye.ps1 -Y 0.1333 -Z 0.158`: the line's height at the game's zoomed eye's z):
  its red dot in the right eye's glass, about 0.5 degrees across (8 px at 906.2 pixels per unit of tangent), square on the glass's middle, the rounds
  on it; the left eye clear glass. A dot off the middle by more than its own size, none in the right eye, or one in the left eye too (6.4 cm off the
  axis, it can't be): stop, `rx01lens 0`, say so. Then the owner's look at it decides the default.
- Each G3A3 let go of (the free hands' drop film): the rail and the sight lie with it in both eyes; lying on its RX01 it rests on it, not in it.
- From the AKS-74u's Kobra to the RX01 G3A3: no Kobra lens or dot in the RX01's glass in the first frames (the shared glass 210/0, `sightpick.h`).
- **Every other row's line, the A/B, is the owner's in the headset (it needs range):** the AKS-74u's Kobra and one magnified KH2002 sight (its
  PSO-1 or PK-A), rounds at a wall 50 m out, once with `sightsline 0` (the default: the rounds expected 37 cm and 41 cm from the reticle's middle,
  as always) and once with `sightsline 1` (the log: `Held gun: every sight's lens along its gun's sights' line, its bullets' (sightsline 1)`; the
  rounds expected on the reticle). The stand-in can't: 45 degrees down the rounds land some 2.3 m from the eye, where 7.3 mrad is under 2 cm. The
  default changes only on that A/B, as a change of its own with its review.

### Where each number goes

| Number | Step and line | Goes into | Then |
|---|---|---|---|
| The RX01's zoomed eye on the G3A3 | R3: `Glass 60/0: the view in its bone 0: eye (...)` | `src\rx01.h` `kOnGuns` G3A3 `eye`, `eyeMeasured`; this doc's table | build, g3a3sighttest g5, every offline program, R5 |
| ... the view's forward there | R3: the same line's `forward (...)` | `kOnGuns` G3A3 `forward`; the table | g5: under 1 degree off the gun's sights' line |
| The RX01 dot's colour | R3: `Glass 81_60_0: its pixel shader's constants 1, c0: r g b a` | `kColour`, `kColourMeasured`; the table | as above |
| The RX01 dot's projections | R3: `Glass 81_60_0: the view's projection P` and `FOV: source S` | nothing if 6.691 and 40.0; else stop (the data misread) | - |
| The parts on the G3A3's frame | R2, R3, R4: a part's `Glass ...: the view in its bone 0` and `Held gun: 23064: the view on its frame` | the table's `Wep_Root` row | off by more than 2 mm: stop |
| The ACOG's zoomed eye on the G3A3 | R4: `Glass 516/6957: the view in its bone 0` | the table's "G3A3's zoomed eye through the ACOG" | off by more than 4 % in z: a finding for the ACOG row |
| The Kobra's projection and eye | K1: `Glass 82_18_0: the view's projection` and `Glass 18/0: the view in its bone 0` | Y 18: `tools\scopemarks.ps1`'s Kobra row, `src\scopemarks.h` (by the tool), g3a3sighttest's Kobra bake row | build, every offline program, a Kobra film |

Every step's lines kept, quoted with their times, in a note of the run (`build\designs\`, as the EoTech's probe was).

## The M145, for its lane

- Its meshes: `m145_1p_mesh` body 6162/48, depth 6162/6210, glass 48/0 (Glass_Base, 17 vertices, flat at z -0.0488, 14.4 mm round (0 0.0366));
  zoomed `m145_zoom_1p_mesh`: dark marks 150/0 (94 vertices) and 480/4281 (120, a ring 10.4-14.3 mm round), both Scope_HUD (the multiplied kind),
  glass 210/150, body 3921/360, depth 3921/4761. Its glass key 48/0 is the PK-A's too: a row knows its own by its body drawn lately.
- On the M240 (Montes's in Uprising, no fair way to take it) its socket is on `Wep_Extra1`, the feed cover, at (0, 0.0116, -0.0996): it rides
  the cover as the M249's ACOG does, which needs the cover bone's place (the M249's took a recording with the sight on: `m249rows::kSightMount`).
  Zoomed by Aim_Slow_3_4x: 3_4xZoom, FOV 20, 2.95x; its marks at ZoomRenderFov 12 (9.514). Its zoomed eye: not measured.
- On the G3A3 it would sit on the same rail at (0, 0.0968772, 0.3681738) (Aim_Default_3_4x, ZoomRenderFov 15).
