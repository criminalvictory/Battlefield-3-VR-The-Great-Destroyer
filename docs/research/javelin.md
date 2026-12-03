# The FGM-148 Javelin and the standalone M320 (Operation Guillotine)

Lane guilllaunch, 2026-12-02, from main d1aa118, brought up to main 96ba2a3 the same day (the SCAR-H's gunprofile row 19 comes before the
Javelin's 20 and the M320's 21), and settled after that merge's reviews (recoil.txt's `gun M320` line reaching the M320 under the M416 as
before: section 4; the shipped `gun Javelin 0`: section 2 and R7). Read from the game's own files only: **nothing here has run in the game.** Both are behind
weapon.txt words that are off without their lines; without them the Javelin and the standalone M320 are the game's own, as before this lane.
The mortar carried at the start is in [m224-carry.md](m224-carry.md); the level's survey is [missions/guillotine.md](missions/guillotine.md)
(section 9 sums this lane up; its section 8 is the kit's guns, the SCAR-H's lane).

Sources, as tagged below:

- **mesh**: the first LOD of each MeshSet and its chunk, written as the mod's own dumps by `gamesounds --mesh` (r870.md's way). The
  Javelin's `weapons/fgm148/fgm148_sp_1p_mesh`, its zoomed CLU `weapons/fgm148/fgm148_scopezoom_1p_mesh`, the standalone M320's
  `weapons/gadgets/m320/m320_1p_mesh`.
- **sections**: each section's index count, start and skeleton bone list (the MeshSet's section at +0x27 the count, +0x28 the list's offset,
  u16 bone numbers: read with a scratch copy of gamesounds that also saved the MeshSet; the M1014's lists decode to its known `[2,3,4,1]`,
  `[1]`, `[7]`, `[2,3,4,1,7]`).
- **bp**: the blueprints in the public Venice-EBX dump (`Weapons/FGM148/FGM148_SP`, `Weapons/Gadgets/M320/M320` and `40mm_HE_Firing`), their
  `Mesh3pTransforms` the skeleton at rest (for the M1014 they matched its palette in play to 0.1 mm).
- **level**: `Levels/SP_Bank` of the same dump.
- **strings**: `bf3.exe`'s own strings (a dump of them in the main session's scratchpad, `bf3_strings.txt`).

## 1. The Javelin: what the game's files give

| What | Value | From |
| --- | --- | --- |
| Draws | the glass 72/0 (two lenses), the body 22698/72, the depth pass 22770/22770: all three on **one** skeleton bone (1, Wep_Root, the identity at rest) | sections |
| So | rigid: nothing moves on it. Its own reload (3.0 s) moves it whole with the arms; nothing comes off it | sections |
| The model | x to its left, y up, z forward; from z -0.480 (its rear end cap) to 0.886 (its front), 1.37 m | mesh |
| The CLU (its sight) | left of the tube, x 0.09 to 0.34; its eyepiece's lens (8 sides, 1.98 cm round) at (0.1338 -0.1069 0.4995), its eyecup back to z 0.48; its objective's (16 sides, 2.74 cm round) at (0.1310 -0.1032 0.8203) | mesh (javelintest j1) |
| The CLU's line | eyepiece to objective: **0.66 degrees above z, 0.50 right of it**; at the muzzle's z (0.8653) it passes (0.1306 -0.1027) | mesh |
| The tube | 16 cm across; its axis 14.93 degrees above z: seven clean rings across it (round to 0.5 mm) with their middles within 2.8 mm of it. So in the game's model the tube points **14.3 degrees above the CLU's line**: they aren't parallel | mesh (j1) |
| Its front opening | middle (-0.0038 0.1259 0.8653), its rim 6.8 to 8.4 cm round, a flat ring whose normal is 15.0 degrees above z | mesh (j1) |
| Its rear end cap | middle (-0.0026 -0.2228 -0.4495), 12.3 cm round: the back blast | mesh (j1) |
| Two handgrips | hanging 3.6 to 4.4 cm under the CLU, one each side of its line: the right's middle (0.0554 -0.2258 0.6349), the left's (0.2196 -0.2190 0.6265). Mirror images across x 0.1375 (the CLU's own middle), **not across x 0** (the tube's middle), as every other gun's grips are | mesh (j1) |
| A lens cap | hanging on a strap under the objective (z 0.80 to 0.84): no grip | mesh |
| Its zoomed CLU | another model, no bones (7680/0, a 12-vertex plane 30/7680 at z 0.6543 across the CLU's line: its reticle's sheet, and its depth pass 7680/7710) | mesh |
| Its shot | ShotConfigData from the game's eye (`ForceSpawnToCamera`): start (-0.15 -0.30 0), direction (0 0.12 1), speed (0 0 16); a homing missile (top attack) | bp |
| Its FiringFunctionData | the class's vtable 021C2A68 (at4shot.h's), RateOfFire 60 (42700000), ReloadTime 3.0 (40400000), at the AT4's places (+0x120, +0x13C) | bp, at4shot.h |
| Its lock | LockingControllerData: LockTime 2.5 s, ReleaseTime 4.0, ReleaseOnNewTargetTime 1.0, SampleRate 0.06, HoldStillThreshold 10, RayLength 500 m, AcceptanceAngle 5 degrees, LockOnVisibleTargetsOnly; its ZoomLevelLock: unzoomed **LockNever**, zoomed **LockOnRadar**. Its secondary controller: the same seven numbers, both slots LockNever. LockingWeaponData: FireOnlyWhenLockedOn True, IsHoming True | bp |
| LockType's numbers | bf3.exe's strings list the enum's names in the reverse of their order (LockTypeCount, LockNever, LockOnLaserPainted, LockOnHeat, LockOnRadar, LockAlways): LockAlways 0, **LockOnRadar 1**, LockOnHeat 2, LockOnLaserPainted 3, **LockNever 4**, LockTypeCount 5. The Stinger's two, read in this game (other-guns.md), are 5 and 2: that order's | strings |
| Ammo | 1 missile, spare count -1 (unlimited); AlwaysAutoReload: it reloads itself 3.0 s after a shot (held off while fire and zoom are held) | bp |
| Its animation set | wabsAT (the anti-tank set); ZoomRenderFov 12; Aim_NoAssist_AT | bp |
| Its sway | 40mm_GunSway, shared with the SMAW, the Stinger and the M320 (ClearLauncherSpread's) | bp, weapons-catalog 4.5 |
| In the level | a pickup at the dead Javelin team (`Tank_LOG.txt:8765`), slot 5. UseJavelinLogic only shows hints ("hold aim on target to lock on", a resupply hint). Three T-90s, an AND gate of their deaths moves the mission on; then the kit `UsHumanSpSoldier_SP_Bank_NoJavelin` empties slot 5 | level, survey 3.1 and 4 |

## 2. The Javelin: what the VR version does

### Held (weapon.txt `javelinbyhand 1`)

- **The row.** `skin.cpp`'s `kHeldKinds` row, opt-in by its own word (`HeldKind::optIn` `kOptInJavelin`, `KindOn`): its body 22698 from 72, its depth pass,
  frame bone 0, its sights' line the CLU's (`up` -0.66, `right` 0.50, so the launcher is turned to look along the aim through its CLU), its
  muzzle the tube's front opening, the rear end cap as its "port". Its two lenses (72/0) are drawn with it from its first draw (`kHeldParts`).
- **The hold is the game's own.** The launcher rig moves the game's arms whole with the launcher, so both gloves are on its two handgrips as
  the game's own first-person animation (wabsAT) has them, never the SMAW's hold. Only where the whole is placed is the mod's: the game's own
  right palm on it goes to the right controller.
- **Its palms aren't measured.** `palmsLearned`: the game's own rest is taken in play (`heldpalms.h`: both palms still within a centimetre
  for a second). Until then it is drawn in the right hand on a stand-in: each grip's middle 2 cm behind it (javelin.h `kStandInRightPalm`,
  `kStandInLeftPalm`; derived from the mesh, never a hold). The learned rest is kept through switches for the rest of the launch.
- **No zoomed eye** (`eyeUnmeasured`): recoil gets no eye for it.
- **The two handgrips.** gunprofile.h's `In::handgrips` (skin's `HeldHandgrips`): a hand on its own side's grip is the game's own palm on that
  grip, never the right's mirrored across x 0 (that would be in the air 14 cm off). The hand on the other grip holds it and buzzes as a front
  grip, but **doesn't steer it**: the grips are side by side, so a steer by the line between the hands would turn the launcher with a hand
  moved forward (`LauncherSupport`'s steer is off for it). The trigger hand points it; in real life the tube rests on the shoulder.
- **Free hands sleep for it** (no loose body: section 4). So the right hand holds it, it never drops, and holsters don't take it by hand: the
  game's own switch keys (the D-pad, Y) bring it and put it away. The owner's left-shoulder place for launchers is where it will go once it
  has a body (holster.h's launcher rule as it is: the left shoulder, behind the neck while a slot-1 gun has that shoulder: javelintest j6).
  That misses two of the owner's rules (either hand, both-hands-guns.md; launchers by hand on the left shoulder, controls-and-holsters.md),
  so **`javelinbyhand` stays out of the owner's and every player's weapon.txt until a launcher's own hull gives it free hands** (7.5). The
  owner plays the plaza with the game's own Javelin and `javelinlock 1` alone (below), which puts nothing of the mod's hands on it.
- **Its count is the game's.** Like the Stinger's (`ammo.cpp`'s own-path launchers): no hidden round, it reloads itself 3 s after a shot
  as its data has it. A round gone from its slot's loaded count while it's drawn is a shot: its kick (the placeholder below) and buzz
  (`hands.cpp`'s `ownLauncherShot`). **With the shipped `recoil.txt` that kick is 0:** the owner's `build\recoil.txt` and every
  player's (`package.ps1`) have `gun Javelin 0` (with the SMAW's, the Stinger's and the RPG-7's: the launchers' kick off till pipeline item
  3), and recoil.txt's gun scale multiplies the kick and the drift (`recoil.h`), not the buzz. So the shot shows no kick in the hands, and
  its log line says "its kick and buzz" all the same; the placeholder's kick is seen only with that line taken out (R7). Its slot is found
  by its blueprint's name in ammo's own reading of the slots each frame, as the AT4's
  (`OwnLauncherSlot`; never pickups' words, which are none while pickups are off or failed), and only its loaded count is read
  (`ammo::LoadedInSlot`: its data's spare count is -1, "unlimited", which the full count's read refuses). Recoil reads its slot by name too.
- **The missile's start** is the tube's front opening, written each frame while a hand holds it, as the AT4's rocket: only over its own
  FiringFunctionData (its vtable, 60, 3.0 and its shot's direction and speed, read again before each write; `javelin::FiringOurs`), and put
  back as its data has it half a second (36 frames) after the last write, whatever the words say then (`RestoreJavelinShot`, the AT4's
  rule): `javelinlock 0`, or a word taken out while it's held, leaves nothing of it in the data the marine's Javelin shares. A place never
  written is never put back nor said. The missile then flies along the aim (the data's direction from the eye) and homes on what it locked:
  it leaves the tube 8 degrees off the tube's own line (the model's tube points 14.3 above the CLU's line, the data's missile 6.8 above the
  aim).
- **Its scan** (`FindJavelin`, the fifth scan with a ScanThread: scantest s2): the start's places and its two controllers' ZoomLevelLock
  arrays (the pointer before the seven floats), plain read-write memory through ReadProcessMemory only (AMD-safe). Wanted while its lock is
  the mod's and it's in the hands, and while the mod holds it (the start's writer: `javelinbyhand 1` with `javelinlock 0` too). It looks
  **once a stretch** in the hands (`javelin::SeekNext`): a stretch begins afresh after 15 s out of the hands or in a new life (a death, a
  checkpoint loaded: `ammo::LifeSerial`), when a load may have moved its data; then what the mod wrote is put back where it's still the data
  and everything known is forgotten before it looks again ("Javelin: in the hands afresh ..."). In a stretch it never looks again after a
  look that kept nothing (a refused lock: the same walk finds the same, said once), and looks again only once everything it kept has gone, at
  most once in 15 s. It runs after the launchers' sway scan (`ClearLauncherSpread`, started at the first draw), one scan at a time.
- **The kit takes it away** after the three tanks: slot 5 empties, the game switches to the M4A1, the Javelin isn't drawn, and half a second
  later its lock and start are put back ("Javelin: out of the hands: its lock zoomed only again ...", and "... its missile's start put back
  ..." while the mod held it). Nothing else: the hands go to the next gun as at any switch.

### Its lock with no zoom (weapon.txt `javelinlock`)

- **Why.** The VR player never zooms, and the game locks the Javelin only zoomed, and fires it only locked. Without this the plaza's tanks
  can't be destroyed by the player (unless the marines' Javelin does it: the survey's open question).
- **What.** As the Stinger's: while the Javelin is in the hands, the array that reads {LockNever 4, LockOnRadar 1} has its unzoomed slot
  given LockOnRadar (`javelin::LockWord`: never an array that reads otherwise: the secondary controller's {4, 4} is left alone, anything else is
  said with what it read and left alone). Half a second out of the hands, or at once when its word goes off, only an array the mod gave
  ({1, 1}) goes back to {4, 1}: nothing of the mod's stays in the game's data (the marine's Javelin shares it).
- **After a death or a checkpoint.** Back in the hands in a new life (or after 15 s out of them), its data is looked for afresh and the array
  a look keeps is given at the next frame (`javelin::GivenAfter`: "none to give" is kept only while arrays it read are still known, never
  after a give found them all gone). Before the review of 2026-12-02 a reload left the old array's address known, and the lock never came back
  while the Javelin was held: the tanks couldn't be fired at.
- **Its words.** `javelinlock 1`: whenever the Javelin is in the hands, held by the mod or the game's own current weapon by its name
  (`IsJavelinName`); so it is also the fallback with `javelinbyhand 0` (the game's own Javelin drawn as before, the lock by its aim with no
  zoom). `javelinlock 0`: never (the game's own, zoomed only); with `javelinbyhand 1` the Javelin is held and its missile still leaves the
  tube's front opening. No `javelinlock` line: as `javelinbyhand` (on with it, only while the mod holds it; off without it).
- **What the player sees.** The game's own lock is the zoomed CLU's picture (its 4.9x view, the reticle sheet, the lock's box) and its tones.
  Unzoomed, as built: the CLU drawn on the launcher, unmagnified, and the game's own lock tones (if the game plays them unzoomed: a run check).
  The project's second renderer gives magnified scopes their own picture ("every magnified scope", the owner's rule): the CLU's would go on its
  eyepiece's lens (72/0's ring at z 0.4995), but its zoomed eye, its power and its reticle's sheet are numbers only the game gives zoomed, so it
  is refused till the run measures them (section 3). The owner's open question 14 (weapons-catalog.md: the lock shown inside its CLU picture, or
  hidden like the Stinger's marker) decides it.

### What isn't built for it

- **Its loose body**, so free hands, either hand, a holster by hand and letting it go. A gun's 22 hull points leave its mesh 4 to 6 cm past
  them whatever the fit's own trials (`--faces 0` or 2, `--band`): bodytest's gun rules failed on it (it stood on its grips, rested tipped on
  its CLU, sank 3 cm into the ground at its grips). A launcher's own hull (more points, or a body per part) is a follow-up; `gunbodyfit.cpp`
  says so where its row would be.
- **Its collision shape** (shaperecipes.h): none: the gloves pass through it. With no loose body free hands sleep for it, so no free glove
  meets it yet; its recipe comes with its hull. (The standalone M320 has one: section 4.)
- **The reload by hand** (the CLU onto a new tube, the catalog's design): the game's own 3 s reload stays till that reload is recorded.
- **The CLU's picture** and a lock marker: above.

## 3. The Javelin: what isn't measured, and what the code does instead

| Row | Why it's not measured | What the code does | What measures it (section 7) |
| --- | --- | --- | --- |
| Palms at rest | only the game's own hands in play show them | learned in play; till then drawn on the grips' stand-ins | the line "Held gun: the game's palms rest on it at right (...), left (...)" (R2) |
| Zoomed eye | the game's zoomed camera | none (`eyeUnmeasured`) | drawscan zoomed (R3) |
| The frame's place at the eye | the game's first-person pose | not used (the rig places it at the hand) | drawscan unzoomed (R1) |
| Its kick in the hands | its fire clip | `kick.tsv` "given" placeholder: 0.6 cm back, 1.5 degrees, lift 3.0 cm; its body 22698 and shape javelin (recoilgen) | allrec while the game's own Javelin fires unzoomed in the owner's R6 (R4: no shot without a person in the headset) |
| Its reload's way | its 3 s clip | the game's own | the same recording's reload (R4) |
| LockOnRadar 1, LockNever 4 | the strings' order, not read | the write takes only {4, 1} | the scan's lines (R5) |
| The lock unzoomed works | the game's lock code | as the Stinger's | a lock on a T-90 (R6) |
| The CLU's power and reticle | zoomed only | no picture | glassdump zoomed (R3) |

## 4. The standalone M320

### What the game's files give

| What | Value | From |
| --- | --- | --- |
| Draws | body 12450/0 on skeleton bones {1, 4, 7, 9}; the round 1440/12450 on {8} (the very mesh of the underbarrel's round 1440/7848, 441 vertices each); depth 13890/13890 on {1, 4, 7, 9, 8} | sections |
| At rest | each bone's vertices in its own space: drawn at rest each goes to its skeleton bone's rest (`Mesh3pTransforms`, all unturned): 1 the frame (0 0 0), 4 (-0.0093 -0.0848 0.0747), 7 (-0.0194 0.1317 0.4062), 9 (0.0425 0.0235 0.3102), 8 the round (0.0153 0.1760 0.3659) | bp (m320alonetest a1) |
| Posed | palette 0 the frame (receiver, pistol grip, trigger guard, the folding stock's rod and butt back to z -0.014, the sight's bracket on the LEFT); 1 the piece under the barrel's front half (z 0.369 to 0.487); 2 the barrel, 6.6 cm across, z 0.257 (breech) to 0.537 (muzzle); 3 the leaf sight folded flat on the left (x 0.028 to 0.051, y 0.131 to 0.143); the round in the chamber | mesh (a2) |
| The bore | its line at x 0.0153, y 0.0389 along z (three rings within 0.5 mm of it), 4 cm across: **1.5 cm left of the grip's middle** | mesh (a2) |
| The round | base z 0.273, nose 0.392, on the bore's line | mesh (a2) |
| Its data | 1 round, ReloadTime 2.9 s, AlwaysAutoReload, RateOfFire 250; its shot from the eye (-0.1 -0.3 0.86) at (0 1.5 45) m/s; the pickup's 8 rounds; its leaf sight zooms (ZoomRenderFov 35); wabsRif (a rifle's set) | bp |

### Held (weapon.txt `m320alone 1`)

- Its own row (`m320alone.h`), opt-in: frame bone 0, its sights' line its bore's (the leaf's raise unmeasured), its muzzle, palms learned
  in play (stand-ins: the slanted pistol grip's middle 1.5 cm behind it, and 1 cm under the piece below the barrel; m320alonetest a2 holds
  both within 2 cm of its surface), no zoomed eye. Its round is drawn with it (`kHeldParts`).
- **A loose body** (gunbodyfit: 1.5 kg, polymer, its keel under the grip; bodytest passes it): so free hands take it like any held gun,
  **either hand** (its pistol grip mirrored across x 0 lands on the grip: the grip's middle is x 0), let go it falls, and holsters put it on
  a shoulder by hand (its slot's: the primary's in slot 0, the secondary's in slot 1).
- **Its collision shape** (`shaperecipes.h`'s `m320alone`, made as the 870's was: from its dump at rest, never dumped in play): frame bone 0,
  its leaf sight (3) left out (the game raises it zoomed), the piece under its barrel (1) and its barrel (2) kept and checked at rest, so the
  shape is read back on the player's PC only with the barrel shut; its grid 64 x 122 x 217 cells of 3 mm. Made the first time it's held at
  rest (shapemake), the gloves then stay out of it (the left under its barrel, the right round its grip). shapemaketest T and R hold the row,
  and its "all" makes it the runtime's way from the dump (2 s, its grid the recipe's). If the game's palette in play isn't the blueprint's rest
  within 1 mm (R8 reads it), the shape is never made and the gloves pass through it as before.
- **Its count and reload are the game's**: no magazine row, so the hidden round never goes on (`HeldByHand` false): it reloads itself after a
  round, and X held is the game's own reload. A round gone from its slot's loaded count while drawn is a shot (its kick and buzz, as the
  Javelin's; its slot by ammo's own names of the slots, never slot 2).
- **Its grenade's start** is the game's own (from the eye along the aim the held gun gives), as the underbarrel's: nothing of its data
  written (the writer passes it by). Its sway is the launchers' (ClearLauncherSpread at its first draw).
- **Its kick**: its own recoil row (`kick.tsv`'s "M320", found by its body 12450 and shape m320alone, and by its blueprint): a placeholder
  of its own, design 6 4.1's for the standalone M320, 4 cm back and 6 degrees up (the square root of its 2.27 times the free recoil, capped at
  the two-hand caps), never the M416's launcher's recording copied onto a gun a third of the rifle's weight. Its measured kick (R8) goes into
  that line as `recorded`.
- **Rock and a Hard Place untouched.** The underbarrel M320 is that very blueprint in the M416 kit's slot 2. Its recoil row is now its own,
  "M320 (under the M416)", found by its name alone (`recoilrun.cpp`'s `M320Name` looks for that name first, as it always has; recoilgen.ps1
  allows that one variant of a blueprint), with the numbers it had before (its recording: 2.7 cm, 5.8 degrees; recoiltest 20 holds it to
  them), so the standalone's measured kick never changes a finished mission. A recoil.txt line `gun M320 <scale>` (or `m320`, or the
  blueprint) still scales it as before (`recoilrun.cpp`'s `GunScaleOf`: the standalone's row comes first by that name, so a variant with no
  line of its own takes the line that names its blueprint's row by its name or blueprint; the review of 2026-12-02), and the standalone's
  with it; `gun M320 (under the M416) <scale>` sets the underbarrel's alone and `gun m320alone <scale>` the standalone's alone
  (recoilruntest 12e, 12f). Neither the owner's nor the shipped recoil.txt has an M320 line. A slot's gun is known to the hands by its
  row's body only with `m320alone` on (`skin::HeldBodyOn`, `ProfileIdOfRow`: the blueprint's name finds the standalone's row first), and never in slot 2
  (`UnderbarrelSlot`: holsters' known, the change-of-gun moment while the game raises it for a shot), so with the word off, and on Rock with
  it on, everything is as before the row had a body.

### The break-open reload by hand: not built (refused till measured)

The owner's ask is the game's own reload by hand, as the underbarrel's (approved 2026-11-06). The way the game's own standalone reload goes
(95 frames, 3.17 s; its wave's hits at 0.07, 0.43, 0.76-0.93, 1.25-1.59, 2.06 and 2.50 s) was never recorded, and its barrel's hinge isn't in
the mesh: the barrel's bone rests 13 cm above its own bore (its bone's origin at (-0.019 0.132 0.406)), so the turn about it is the animation's.
Guessing it would be the "guessed hand" the owner forbids. What reuses the underbarrel's code once it's recorded (R8 below):

- `m320.h/.cpp` is the M416's launcher: its hinge (15 degrees about (0 -1 0) through (-0.018, *, 0.751) of the M416's body), its bore line and
  its round's places are constants in it. The standalone's own would go in a geometry row the module takes (its hinge from the recording, its
  bore (0.0153 0.0389) from 0.257 to 0.537, its round's base at 0.273), the underbarrel's row bit for bit as it is (m320test 127/127).
- The same round mesh (1440 indices), the same spent case (loose.cpp's `m320`), the same clips (`*_m320`), the same 40 mm from the left
  chest, the same slap and push shut: none of them new.
- Its count: the underbarrel's `ammo::M320Loaded` keeps slot 2's; the standalone's slot is 0 or 1 (`pickups::SlotOf` by name), so the count
  needs the slot as an argument.

## 5. Tables touched

**New:** `src/javelin.h`, `src/m320alone.h`, `tools/javelintest.cpp` (59 checks), `tools/m320alonetest.cpp` (22, and `--rest`),
`tools/m224carrytest.cpp` (16), this note, `docs/research/m224-carry.md`.

**Edited:**

- `src/skin.h/.cpp`: weapon.txt `javelinbyhand`, `javelinlock`, `m320alone` (read where they stand alone, said when they change);
  `HeldKind::optIn`'s `kOptInJavelin` and `kOptInM320Alone` (main's int since the SCAR-H's merge) and `KindOn`; the two rows and their parts; `kJavelinGun` (1002) and `kM320AloneGun` (1003); `FindJavelin`,
  `JavelinShotThere`, `JavelinLockWords`, `PutJavelinShotBack`, `AddJavelinShots`, `RestoreJavelinShot`, `RestoreJavelinLock`,
  `ForgetJavelin`, `JavelinFrame` (called from `Update`); the Javelin's start writer in the draw; the launchers' sway scan for both; both
  left out of the rifle's scan, the bullets' start and recoil's eye; `KindDataThere` for both; `JavelinHeld`, `M320AloneHeld`,
  `HeldHandgrips`; main's `HeldBodyOn` (the SCAR-H's merge) covers both rows by their words; the stand-in line names each gun's own stand-in.
- `src/gunprofile.h`: name rows 20 and 21 (`kJavelinRow`, `kM320AloneRow`: after the SCAR-H's 19); `In::handgrips`; the Javelin's slot 5.
- `src/hands.cpp`: the handgrips into the profile; no steer by the other handgrip; recoil's slot by name, front grip and extra shot for both;
  their shot from their slot's loaded count, the slot by ammo's names (`OwnLauncherSlot`); `UnderbarrelSlot`; `ProfileIdOfRow` as main's
  (`HeldBodyOn`, the merge of 2026-12-02 dropped this lane's `HeldRowOn`).
- `src/ammo.h/.cpp`: the Javelin on the launchers' own count path; `LoadedInSlot` (the loaded count alone); `LifeSerial` (a new life).
- `src/gunbodies.h` (gunbodyfit: the M320's body), `tools/gunbodyfit.cpp` (its row; the Javelin's note).
- `src/shaperecipes.h`: the standalone M320's collision shape's recipe (`m320alone`).
- `tools/recoil/kick.tsv`, `tools/recoilgen.ps1` and `src/recoilguns.h`: the Javelin's row body 22698, shape javelin; the M320's row the
  standalone's (body 12450, shape m320alone, its own placeholder kick); a row of its own for the M320 under the M416 by its name (its
  recording, as before), the one variant recoilgen allows; `tools/recoiltest.cpp` 17 and 20 for the two M320 rows.
- `src/recoilrun.cpp`: `GunScaleOf`, recoil.txt's `gun M320` line still reaching the M320 under the M416 (section 4);
  `tools/recoilruntest.cpp` 12e and 12f.
- `tools/scantest.cpp`: FindJavelin the fifth scan.
- `CMakeLists.txt`: the three tests.

## 6. After a merge into main, in the project's folder (the data steps)

The dumps aren't in the repository, and a merge never brings `build\`. Made from the game's own files, read only from the game's folder, once
main with this merge is built. **Run them as part of the merge, before its test gate:** until steps 1 to 6 are done, `bodytest` from the
project's folder fails by one ("208 checks, 1 failed, 5 mesh checks skipped": "NONE for m320alone", `src\gunbodies.h` has its body, the
project's `build\bodytest_points.bin` doesn't), `m320alonetest` a2, `javelintest` j1 and `m224carrytest` c6 skip (no dumps), a failure and
skips the merge brings, not a lane's regression. `shapemaketest` (from the project's dumps: 112 checks, 0 failed, main's SCAR-H row among
them) checks the M320's row whole without comparing it while its dump isn't there; between steps 1 and 2 (the dump's palette the identity)
its R check fails, so run the steps in order before the gate. `%B%` is the merged main's build folder:

```
set B=<the merged main's build folder>
%B%\gamesounds.exe --mesh weapons/gadgets/m320/m320_1p_mesh --out build
%B%\m320alonetest.exe --rest build
copy /y src\gunbodies.h %TEMP%\gunbodies_m320alone.h
%B%\gunbodyfit.exe build %TEMP%\gunbodies_m320alone.h
%B%\gunbodyfit.exe build src\gunbodies.h --check
%B%\gamesounds.exe --mesh weapons/fgm148/fgm148_sp_1p_mesh --out build\gamemesh\fgm148_sp_1p_mesh
copy /y build\gamemesh\fgm148_sp_1p_mesh\mesh_22698_72_* build\
copy /y build\gamemesh\fgm148_sp_1p_mesh\mesh_22770_22770_* build\
%B%\gamesounds.exe --mesh weapons/fgm148/fgm148_scopezoom_1p_mesh --out build\gamemesh\fgm148_scopezoom_1p_mesh
%B%\gamesounds.exe --mesh weapons/gadgets/m224/m224_sponly_1p_mesh --out build\gamemesh\m224_sponly_1p_mesh
%B%\bodytest.exe
%B%\m320alonetest.exe
%B%\javelintest.exe
%B%\m224carrytest.exe
%B%\gunshape.exe build build\guns\m320alone.bin 0.003 12450 0 3
```

1. `gamesounds --mesh` the M320: 12 files in `build\` (`mesh_12450_0_*`, `mesh_1440_12450_*`, `mesh_13890_13890_*`); it says "12450 indices
   from 0, 4908 vertices of 48 bytes from 0, 4 bones" first. No name clashes with the project's dumps (checked 2026-12-02).
2. `m320alonetest --rest`: their three `_bones.bin` written again with the skeleton at rest (three "m320alonetest --rest:" lines). It must
   come after step 1, which writes every bone the identity.
3. and 4. `gunbodyfit` into a copy of the header: writes `build\bodytest_points.bin` with the M320 in it (the copy comes out as
   `src\gunbodies.h`, line ends aside).
5. `gunbodyfit --check`: "0 numbers ... off by more than 1 mm".
6. The Javelin's dumps: its body and depth pass into `build\` (javelintest j1 reads them there), its lenses stay in their own folder: their
   draw is 72/0, the same numbers as the PSO-1's glass, so `build\mesh_72_0_*` is left for a dump of that. The zoomed CLU's and the mortar's
   in their own folders (`build\gamemesh\`: g3a3-sights.md's way).
7. Then: `bodytest` "208 checks, 0 failed, 0 mesh checks skipped" (its count as main's with the one more body), `m320alonetest` 22 of 22,
   `javelintest` 59 of 59, `m224carrytest` 16 of 16. (`m320alonetest` a2 FAILS, never skips, on a `mesh_12450_0_bones.bin` that is neither
   the identity nor the rest: a dumpown of the game's frame written over it; steps 1 and 2 again put it right.)
8. `gunshape`, optional, as the 870's: the standalone M320's collision shape now ("64 x 122 x 217 cells of 3 mm"), in place of the one a
   player's PC makes from the gun held at rest. `shapemaketest` (T and R, 112 checks) needs nothing of this; its `all` makes it from the dump.

Run on 2026-12-02 in the lane's worktree (the project's dumps copied into its `build\`, these made there): gunbodyfit wrote only the M320's body
(the header otherwise byte for byte main's, line ends aside), bodytest 200 checks, 0 failed, 0 skipped; the three tests as step 7; step 8's
shape into a scratch folder (64 x 122 x 217 cells, the recipe's). **Nothing was written into the project's `build\`.**

Run again after the merge with main 96ba2a3 (2026-12-02, main's tools: the SCAR-H's gunbodyfit row and shape recipe among them), in a scratch
copy of the project's folder (its `build\mesh_*`, `bodytest_points.bin`, `gamemesh\` and `gamedata\`, and the merged `src\`): every step's lines
as above; gunbodyfit's copy came out as the merged `src\gunbodies.h` (the SCAR-H's body and the M320's), `--check` "0 numbers (of 2352) off by
more than 1 mm"; bodytest 208 checks, 0 failed, 0 mesh checks skipped (main 96ba2a3's own bodytest on the project's data: 200, the M320's body
8 more; before the steps, from the project's folder: 208 checks, 1 failed, 5 mesh checks skipped); m320alonetest 22 of 22, javelintest 59 of
59, m224carrytest 16 of 16; gunshape 64 x 122 x 217 cells of 3 mm; shapemaketest 112 checks, 0 failed, on the project's dumps and on the copy
(the M320's row then compared: 0.006 mm apart), and on step 1's dumps alone its R check fails (427.5 mm apart), as said above. **Nothing was
written into the project's `build\`.**

Run a third time after that merge's reviews were settled (2026-12-02, the settled tip's tools, a fresh scratch copy of the same project data
and the tip's `src\`): before the steps bodytest 208 checks, 1 failed ("NONE for m320alone"), m320alonetest a2, javelintest j1 and
m224carrytest c6 skipped; after them every line as above (gunbodyfit's copy equal to `src\gunbodies.h` line ends aside, `--check` 0 of 2352
off, bodytest 208 checks, 0 failed, 0 skipped, m320alonetest 22 of 22, javelintest 59 of 59, m224carrytest 16 of 16, gunshape 64 x 122 x
217 cells of 3 mm, 3388704 bytes, shapemaketest 0 of 112 failed). The settle changed no body, mesh or shape: the steps are the same.
**Nothing was written into the project's `build\`.**

**With the M98B merged after these (branch `lane-turnbolt-1202`, brought up to main 255f78a on 2026-12-02), run `m98b.md` section 10.1 instead of
the list above:** it holds these steps and the M98B's in one order. gunbodyfit fits every body and sight in its table or writes nothing, so it must
come after the M98B's dumps are made and put at rest and the ballistic scope's is made too; run where steps 3 and 4 stand above, it now writes
nothing (exit 2: the M98B and the ballistic scope "NOT FITTED"). After the whole list: `--check` 0 numbers of 2468 off, bodytest 216 checks, 0
failed, 0 mesh checks skipped (before the steps 216 checks, 1 failed, "NONE for m320alone, m98b"), shapemaketest 0 of 114 failed, this note's three
tests as step 7 says.

## 7. In the game: the runbook (the Guillotine run)

### 7.0 Before

- Section 6 done, the merged DLL in `build\` (the one it replaces kept as `bf3vr.HHMM.dll`).
- The PC quiet, nobody in the headset for the measuring (R1-R3, R5, R5b, R8) and the films at rest.
- Back up the owner's save first (`build\saves\user_live_<date>_<time>` with `SHA256.txt`), and put it back at the end, hashes equal.
- Fire through `filmtrigger`, never the mouse. Real rounds only with the look written well down (`standin 1 -80`, `forceheadless 1`):
  `filmtrigger` holds its pull off otherwise (`inputrules::FilmPullHeldOff`: the stand-in on and the look written 45 degrees down or more).
  **The Javelin can't be fired that way at all**: it fires only locked (FireOnlyWhenLockedOn), and it locks only on a vehicle within 5
  degrees of the look (LockOnRadar), never on the ground 45 degrees down. So every Javelin shot (R4's recording, R6, R7's shot, R7b) needs a
  person in the headset aiming at a T-90: the owner, in his own session (7.5), never a headless run. The standalone M320's shots go headless
  as any gun's (the look down).
- At the end `build\weapon.txt` back to its hand-over state: no `javelinbyhand`, `javelinlock`, `m320alone`, `drawscan`, `allrec`,
  `dumpown`, `zoom`, `glassdump`, `filmtrigger`, `xhold`, `launcherlog` lines; `standin 0`, `forceheadless 0`; `build\pickups.txt` back as
  it was (its `log 2` out); `build\recoil.txt` as it was (`gun SMAW 0`, `gun Stinger 0`, `gun Javelin 0`, `gun RPG-7 0`: R7's
  `gun Javelin 0` back if it was taken out for a film). `launcherlog` stays on once read, its line taken out or not (skin.cpp sets it and nothing clears it): restart the
  game before the owner plays, or it logs a line a second while a launcher is drawn.
- `launcherlog 1` for R7's films only (the Javelin's start line each second).

### 7.1 Where, and taking them with nobody in the headset

- **The Javelin**: the Plaza, after `SAMSITESAVE` (the HAWK site on the roof). Its pickup lies at the dead Javelin team (`Tank_LOG.txt:8765`),
  slot 5, 2.5 m reach. Copy the checkpoint at once as `build\saves\og_SAMSITESAVE_<date>`. The three T-90s come one after the other
  (`Tank_LOG.txt:6972`, `7119`, `7266`); "support the Javelin team", then "destroy remaining armor".
- **The standalone M320**: the Assault, the crater just past the first wall (`Assault_LOG.txt:36968`), after `SaveAfterWall`. It goes into
  slot 0 in place of the SCAR-H (else 1, the 870's). Copy `SaveAfterWall` as `build\saves\og_SaveAfterWall_<date>`.
- **Finding a pickup.** The level's numbers aren't world numbers. Put `log 2` in `build\pickups.txt`: each second the log names every pickup
  near, the level's own too ("Pickups:   Javelin N m at (x y z): the level's, ..."; "Pickups:   M320 ..."), its distance and its world place.
- **Getting there.** `build\guntools\walk.ps1 -Yaw <degrees> -Seconds <s>` (the stand-in faces that yaw, W held, the place said after) until
  the pickup's line says under 2 m (its radius is 2.5 m).
- **The take.** `xhold 2` in weapon.txt (the mod's own X held 2 s, the game's own pickup's key; only with the stand-in on and neither
  controller tracked; written once and taken out). Expect "Ammo: the soldier's slots: ... 5 Javelin (a launcher) ..." (or "0 M320" / "1
  M320" for the M320).
- **Drawing it.** The game's slot keys with the game in front, by scan code as the films send keys: key 4 for slot 5,
  `tools\drawhunt.ps1 -Action hold -Vk 0x34 -Seconds 0.3`; key 1 for slot 0 (`-Vk 0x31`), key 2 for slot 1 (`-Vk 0x32`). A take of the M320 may
  draw it by itself. Expect the game's own current weapon in the log at that slot (R5's lines with `javelinlock 1`; `drawscan`'s draws).

### 7.2 Measure first: the Javelin (nobody in the headset; `javelinbyhand` and `javelinlock` NOT in weapon.txt, but where a step says)

- **R1, its draws and its line along the view.** The Javelin drawn (the game's own), `drawscan 60`. Expect the body 22698/72 with one bone,
  its depth pass 22770/22770, the lenses 72/0. Then move section 6's `build\mesh_22698_72_*` aside, `dumpown 22698 72`, compare `_vb0.bin` and
  `_ib.bin` (`fc /b`): the same bytes. Put them back. The drawscan's frame bone 0 against the camera: where the game holds it, the CLU's line
  against the view's z or the tube's. **What R1 decides:** the row's sights' line is the CLU's (`kUp` -0.66, `kRight` 0.50, from its two
  lenses). If the game's own unzoomed pose keeps the tube level with the view instead (the frame bone's z within a degree of 14.9 degrees
  below the view's), `kUp` and `kRight` become the tube's line (or the frame's measured pose against the camera), with javelintest j1's
  numbers, before any picture of the held Javelin is made.
- **R2, its palms at rest.** The line "Held gun: the game's palms rest on it at right (...), left (...)" needs the row on: add
  `javelinbyhand 1` for this step only, the Javelin drawn and still a second. Copy the line whole. These go into javelin.h (`kPalmsMeasured`
  true, the stand-ins out). If they aren't on the two handgrips (within 3 cm of their middles), say so: the hold isn't what the mesh says.
  Take `javelinbyhand` out again.
- **R3, its zoomed eye and the CLU's picture.** `zoom 1` with `drawscan 60`: the eye on the frame (a `kHeldEyes` row): is it on the CLU's
  line, at the eyepiece (z about 0.46-0.50)? The zoomed CLU's model (7680/0) and its reticle's sheet (30/7680) with their view: `glassdump`
  zoomed. The camera's FOV zoomed (the CLU's power). **Then the `zoom` and `drawscan` lines out.**
- **R4, its kick and its reload: not here.** No headless shot (7.0). Recorded in the owner's R6 (7.5): `allrec 8` written just before his
  first shot with the game's own Javelin, unzoomed (with `javelinlock 1` the lock and the shot are unzoomed: the hip's kick, as kick.tsv's
  rows are "one round from rest, two hands at the hip"). Copy `reloadrec.bin` to `build\survey\FGM148_fire.bin` (its kick: the frame bone's
  back and rise, as the AT4's was read) and, the same recording, its reload's 3 s (the arms and the launcher: whether the whole launcher
  moves, and where the left hand goes for the tube). Till then kick.tsv's placeholder stays.
- **R5, its data.** With `javelinlock 1` alone (the game's own Javelin, the lock the mod's), draw it: expect "Javelin: in the hands (the
  game's own): its data looked for (its lock by the aim with no zoom)", then "Javelin: its missile's start found in N places, N known" (1 or
  2: the marine's shares it), "Javelin: its lock found in 1 place (1 its secondary controller's, left alone; 0 others)", then "Javelin: its
  lock works with no zoom (1 array): ...". A line "a lock's array like its own at ... reads {a, b}" means the enum isn't as the strings'
  order has it: copy it whole, nothing was written, and no other look is made while it's held (one walk a stretch). Switch away: half a
  second later "Javelin: out of the hands: its lock zoomed only again (1 array)", and no line about its start (never written).
- **R5b, a load.** Still `javelinlock 1`: load `SAMSITESAVE` again (the game's own LOAD LAST CHECKPOINT), take and draw it again: "Javelin:
  in the hands afresh (15 s out of them, or a new life): N places it knew forgotten ...", R5's look and its lines again, and "Javelin: its
  lock works with no zoom (1 array)": the lock back after a load (the review of 2026-12-02). Then `javelinlock` out.

### 7.3 Then the test (the lines to expect in `build\bf3vr.log`)

- **R6, the lock with no zoom: the owner** (in the headset; `javelinlock 1` alone, the game's own Javelin: 7.5 says when). Aim at a T-90 (the
  head's or the hand's aim, whichever drives the game's own Javelin then: say which) and hold it 2.5 s within 5 degrees: the game's lock tone
  (say whether it plays unzoomed, and whether a lock box shows in the HUD). Fire (`allrec 8` before it: R4): the missile goes up and comes
  down on the tank. Unlocked, the trigger fires nothing (FireOnlyWhenLockedOn). Switch away: half a second later "Javelin: out of the hands:
  its lock zoomed only again (1 array)". A death on the plaza: back in the hands, R5b's lines, and the lock works again.
- **R7, held** (`javelinbyhand 1`, no `javelinlock` line; only as 7.5 allows). "Javelin: held in the hands ...", "Held gun: the Javelin's
  palms aren't measured ... (its grips' middles from its mesh) ...", then "Held gun: the game's palms rest on it ..." within about a second,
  and "Javelin: in the hands (held by the mod): its data looked for (its missile's start, and its lock by the aim with no zoom)". Film both
  eyes (headless, at rest): the game's own arms on both handgrips, the CLU before the face when the right controller is at the shoulder; the
  tube 14 degrees above the CLU's line (the model's). The left hand on its grip: "Hands: the left hand took hold of the launcher's front grip":
  the launcher doesn't turn with it. "Free hands: asleep: no body for the Javelin yet; ...": it never drops. The owner's shot, as R6:
  "Javelin: a round gone from slot 5 (0 left in it, the game's own count): its kick and buzz", the missile from the tube's front opening
  (`launcherlog 1`: "Javelin: the missile starts at (...)"). With `build\recoil.txt` as handed over (`gun Javelin 0`, section 2) the
  shot moves nothing in the hands: R7 checks its log line, not a kick. To film the placeholder's kick (0.6 cm back, 1.5 degrees, lift
  3.0 cm), take the `gun Javelin 0` line out of `build\recoil.txt` for that shot (recoil.txt is read again within 0.3 s: "Recoil: ..."
  without "the Javelin x0") and put it back after (7.0). 3 s later it has reloaded itself. Switch away: half a second later "Javelin: out
  of the hands: its missile's start put back as its data has it (N places)" and "... its lock zoomed only again (1 array)". With
  `javelinlock 0` beside it: held, the missile still from the tube, no lock given, and the start's put-back line half a second after it
  leaves the hands.
- **R7b, the three tanks** (the owner). All three destroyed by the player's Javelin; then the kit's `NoJavelin`: the switch to the M4A1, and
  half a second later the put-back lines. Nothing of the Javelin left in the hands.
- **R7c, never-break.** Rock and a Hard Place's Stinger (its lock as before), the SMAW and the M416's M320 (its shot, its reload by hand, its
  kick: "Recoil: the M320 (under the M416)'s own kick taken out ..." with the numbers it had; the holsters' lines while the game raises it:
  none new) with and without the three words.

### 7.4 The standalone M320 (`m320alone` NOT in weapon.txt for R8)

- **R8, measure.** The M320 taken at the crater (it replaces the SCAR-H in slot 0): `drawscan 60` (its body 12450/0 with 4 bones, its round
  1440/12450, its depth 13890/13890). Then move section 6's four `build\mesh_12450_0_*` aside, `dumpown 12450 0`, and compare the new
  `_vb0.bin` and `_ib.bin` with the moved ones (`fc /b`): the same bytes. Copy the new `_bones.bin` to `build\survey\M320ALONE_rest_bones.bin`
  (the game's palette of that frame: the bones' rest in play; against m320alone.h's `kRest`: within 1 mm, or the shape recipe's rest and the
  stand-ins move with it). **Put section 6's four files back** (their `_bones.bin` is the rest's: `m320alonetest` a2 fails on a palette of the
  game's), the `dumpown` line out; then `m320alonetest` says 22 of 22, nothing skipped. Its reload: `allrec 8`, fire once
  (`filmtrigger 0.15 1 1`, the look down), and the game reloads it by itself: copy `reloadrec.bin` to `build\survey\M320ALONE_reload.bin`
  (the barrel's bone against the frame over 3.17 s: its hinge and its angle; the round's way in; the left hand's place). Its zoomed eye:
  `zoom 1` with `drawscan 60` (the leaf sight raised: its bone 3's turn, the eye's place), then the lines out. Its kick: a second `allrec`
  while firing, unzoomed (`build\survey\M320ALONE_fire.bin`), read as the one under the M416 was (`M320_vanilla.bin`): it goes into
  kick.tsv's "M320" line (the standalone's own) as `recorded`; the "M320 (under the M416)" line stays as it is.
- **R9, the test** (`m320alone 1`). "M320: the standalone one held in the hands ...", "Held gun: the M320's palms aren't measured ... (its grips'
  middles from its mesh) ...", the learned rest's line within a second, "Free hands: awake (the M320 in hand)", and "Gun shape: m320alone's
  shape made on this PC from the game's own mesh" (once, the gun at rest, the barrel shut): the gloves stay out of it after. Film: the right
  hand on its pistol grip, the left under the barrel. Fire (the look down): "M320: a round gone from slot 0 ...", its kick; it reloads itself
  2.9 s later. The lefty: taken off the floor by the left hand. Let go: it falls (polymer knocks). The holster: to the right shoulder and
  back.

### 7.5 What only the owner can say, and when

- **His first: the plaza with the game's own Javelin and `javelinlock 1` alone** (R6, with R4's recording in it), once R5 and R5b read right
  headless. No hand of the mod's is on it (the game's own carry arms, as any gun the hands don't know), so there is nothing of ours for him to
  find wrong; he is told the word is on and how to turn it off (the line out).
- **The held Javelin (`javelinbyhand 1`) never goes into his or any player's weapon.txt** till a launcher's own hull (more hull points, or a
  body per part: gunbodyfit.cpp's note) gives it free hands: either hand (both-hands-guns.md), let go and put on the left shoulder by hand
  (controls-and-holsters.md). Then only after R1 (its sights' line decided), R2, R3 and R4 are in the rows, and the side-by-side pictures of
  the game's own hands and ours (at rest, at the eye, firing) are made and checked finger by finger.
- **The standalone M320 (`m320alone 1`)**: after R8 is in the rows (its rest in play, its kick) and its pictures are checked the same way.

What he alone can say then:

- The Javelin's CLU picture or a lock marker (question 14), and whether the lock by the aim feels steady (HoldStillThreshold 10).
- Whether the tube's 14 degrees above the CLU's line looks wrong in VR (the game's model); a mod's correction would be his decision.
- The standalone M320's break-open by hand (R8 first), as the underbarrel's.

## 8. Tests

- `tools\javelintest.cpp` (59 checks): j1 the mesh (one bone; the lenses; the CLU's line; the tube's seven clean rings and its ends; the
  handgrips and the stand-ins; the grips' own mirror plane), j2 the shot's identity (its own, a written start, never the Stinger's or the
  AT4's, another rate, class or speed; the start's bound), j3 the lock (the seven floats; each array kind; the put-back; the enum's order;
  the give's bookkeeping), j4 when (the words; in the hands, half a second out, turned off, back within the half second; by name; the look
  once a stretch, never again after one that kept nothing, again once all it kept has gone, afresh after 15 s out or a new life, wanted
  while held with `javelinlock 0`; the review's sequence: given, put back, a load, the stale array let go of, the new one given), j5 the
  profile's handgrips (and bit for bit without), its recoil row, no body yet, j6 its holster place, j7 the sources (skin.cpp, hands.cpp,
  ammo.cpp: the start's put-back by its writes' frames, a start never written never put back, the look and the give wired, its slot by
  ammo's names and its loaded count; skipped on a tree without the Javelin, main before this merge).
- `tools\m320alonetest.cpp` (22): a1 the rest table and palettes, a2 the mesh at rest (the bore's rings, the muzzle and breech, the round,
  the leaf sight, the stand-ins; a FAIL on a posed palette), a3 the sources (the row, the word, the part, no writer, the row's body guard;
  skipped on a tree without it), a4 its name, its own recoil row and the underbarrel's by name, its body. `--rest <folder>` writes the dumps'
  palettes at rest.
- `tools\m224carrytest.cpp` (16): m224-carry.md.
- `tools\scantest.cpp`: FindJavelin among the scans (s2).
- `tools\shapemaketest.cpp`: the M320's recipe (T, R; its "all" makes it from the dump the runtime's way).
- `tools\recoiltest.cpp`: 17 and 20 with the two M320 rows (each its own name; the one under the M416 shares the standalone's numbers, its
  recording as before).
- `tools\recoilruntest.cpp` 12e and 12f: recoil.txt's `gun M320 0` (by the name, the blueprint's last part or the whole blueprint) scales
  the M320 under the M416 as before the standalone's row, and the standalone's with it; `gun M320 (under the M416)` sets the underbarrel's
  alone, `gun m320alone` the standalone's alone; the shipped file scales neither.
