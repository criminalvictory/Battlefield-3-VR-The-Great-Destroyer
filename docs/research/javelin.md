# The FGM-148 Javelin and the standalone M320 (Operation Guillotine)

Lane guilllaunch, 2026-12-02, from main d1aa118, brought up to main 96ba2a3 the same day (the SCAR-H's gunprofile row 19 comes before the
Javelin's 20 and the M320's 21), and settled after that merge's reviews (recoil.txt's `gun M320` line reaching the M320 under the M416 as
before: section 4; the shipped `gun Javelin 0`: section 2 and R7). Read from the game's own files only: **nothing here has run in the game.** Both are behind
weapon.txt words that are off without their lines; without them the Javelin and the standalone M320 are the game's own, as before this lane.
Section 8 is lane-javelin-1209's first build (2026-12-09, after the owner's plaza run with the game's own Javelin): the weapon picks, the lock
by the tube and its log lines, for every player; none of it run in the game either. Section 10 is its second build, the same day: the held
Javelin's own loose body, its collision shape and free hands for it (behind `javelinbyhand`, off by default till filmed: 8.9). Section 11 is
lane-cluscope-1211's (2026-12-11): the held Javelin's CLU eyepiece shows the second renderer's own picture at the game's 1.43, and the aim
goes along the CLU's line while it does (weapon.txt `cluscope`); not run in the game either.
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
  frame bone 0, its sights' line the tube's axis while the mod draws no CLU picture (`up` -14.93, `right` 0.025, through the front opening's
  middle: the game aims, and so locks, along the tube the player sees and points; section 8.3), the CLU's (`up` -0.66, `right` 0.50, the launcher
  turned to look along the aim through its CLU) while its CLU shows its own picture (live since 2026-12-11: section 11; it was the CLU's till 2026-12-09), its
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
  **Either grip alone is a full hold** (build 2: grasp.h's `Frame::handgrips`, from the profile's `handgrips`): the trigger hand lets go with
  the other on its own grip and that hand holds it alone, its trigger the one that fires ("Free hands: the right hand let go of the
  Javelin's grip: the left hand holds it alone by its own grip, its trigger fires it (once let off)"); every other gun is held by its front
  alone then, as before. Its trigger fires only once it has been under 0.4 since (the review's point 10: a trigger squeezed at the hand-over
  never launches; grasptest 87d). Both let go: it falls. The left hand as the trigger hand is the game's own left glove at rest on the left
  grip (`LeftOnPistol`'s own-grip way), the right hand as the support the game's own right glove on the right grip (`RightGlove`'s
  `RigRestRight`), never either mirrored across x 0.
- **Free hands for it** (build 2, 2026-12-09: section 10). Its own loose body (gunbodies.h's "javelin": a launcher's own hull of 64 points,
  `bodyfit::kMostHullLauncher`, where a gun's are 22) wakes free hands with it in hand ("Free hands: awake (the Javelin in hand)"). Let go, it
  falls however the physics take it (the owner, 2026-12-09: "It should fall however the physics allow it to fall.."): no rule turns it, and
  it comes to rest only where it truly rests, its middle over what it touches; most often upside down leaning onto its left side, or on its
  right side with the CLU up (10.1's counts), its mesh never 1 cm into the ground (bodytest's launcher checks; a picture of each kind of rest in
  section 10.1). Either hand takes it off the ground (the magnet's take, as any gun), each on its own side's grip; it is put away by hand on the
  owner's launcher place, the left shoulder, behind the neck while a slot-1 gun has that shoulder (Guillotine's 870: holster.h's launcher rule,
  javelintest j6, holstertest KG7k), and drawn there by either hand. The gloves stay out of it: its collision shape (shaperecipes.h's
  "javelin", 5 mm cells) is made on each player's PC from the game's own mesh at its first hold and read on a thread of its own (section 10).
  The launcher pick (the D-pad up, the Index's left trackpad pressed hard, Y held from the rifle) brings the launcher you carry; with none,
  your second gun (since 2026-12-09, section 8.2: before that it raised the 870 MCS of slot 1 on the plaza, and nothing brought the Javelin
  back). **`javelinbyhand` still stays out of the owner's and every player's weapon.txt** till build 2 is filmed and 8.9's preconditions hold
  (7.5). The owner plays the plaza with the game's own Javelin and `javelinlock 1` alone (below), which puts nothing of the mod's hands on it.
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
  the data's missile 6.8 degrees above the aim, so 6.8 above the tube's own line now that the held aim is the tube's (section 8.3); with the
  aim along the CLU's line (before 2026-12-09, and again once a CLU picture lands) it left the tube 8 degrees below the tube's line (the model's
  tube points 14.3 above the CLU's line).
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
- **Only while the game's aim is the tube's line** (since 2026-12-09, section 8.3): the game locks along the look the mod writes, so the
  no-zoom lock is withheld while no hand holds it, while the look is the head's, while the tube lies past the aim's limit and while no look is
  written, and given again 250 ms after. Its lines: the lock given, withheld and given again, each press of Fire, each launch (section 8.4).
- **What the player sees.** The game's own lock is the zoomed CLU's picture (its 1.43x view: 11.2, the "4.9x" here before was its weapon pass's
  ZoomRenderFov misread; its HUD's reticle, the lock's box) and its tones. Since 2026-12-11 the held CLU's eyepiece has its own picture (section 11).
  Unzoomed, as built: the CLU drawn on the launcher, unmagnified, and the game's own lock tones (if the game plays them unzoomed: unproven,
  section 8.5's M2).
  The project's second renderer gives magnified scopes their own picture ("every magnified scope", the owner's rule): the CLU's would go on its
  eyepiece's lens (72/0's ring at z 0.4995), but its zoomed eye, its power and its reticle's sheet are numbers only the game gives zoomed, so it
  is refused till the run measures them (section 3). The owner's open question 14 (weapons-catalog.md: the lock shown inside its CLU picture, or
  hidden like the Stinger's marker) decides it.

### What isn't built for it

- **Its loose body and its collision shape** were missing till build 2 (section 10): a gun's 22 hull points left its mesh 4 to 6 cm past
  them, and bodytest's gun rules failed on it (it stood on its grips, rested tipped on its CLU, sank 3 cm into the ground at its grips). A
  launcher's own hull of 64 points passes them, resting by the physics alone (loose's `trueRest`, 10.1), and its own checks besides.
- **A lefty's first draw**: till R2's palms are in javelin.h (`kPalmsMeasured`), its rest is learned from the game's own hands in play, so
  the first draw of a launch is the right hand's (handed over, or put away and drawn by the left, after: 8.9's precondition).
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
| How it lies on the plaza's ground | offline only on level ground (bodytest, its mesh's 512 outermost vertices) | its rests as the physics leave them: upside down leaning onto its left side most often, on its right side with the CLU up, four rarer kinds; each with its middle over what it touches (10.1, a picture of each) | R-5's drops on the plaza, filmed (8.8) |
| Its shape against the gloves | the gloves' fingers in play | 5 mm cells: 1.1 mm off its mesh on average, 2.9 mm at the 95th percentile (the study's) | R-5's film: the gloves on its grips, never through the tube |
| Its first hold's cost | the frame timing in play | its 9.8 MB shape read on a thread of its own at the take (`gunshape::UseSoon`'s `always`, firstholdtest g4) | R-5's "Frame timing" lines round the first hold (8.8) |
| The hand-over in the hands | the controllers' grips in play | either grip alone a full hold; a squeezed trigger fires only once let off (grasptest 87) | R-5's hand-over line and film (8.8) |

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

**Build 2 (2026-12-09, section 10):** `src/bodyfit.h` (`kMostHullLauncher`), `src/loose.h/.cpp` (`kPoints` 64, the contacts' cap per body,
`trueRest`: build 2's `touchDamp` and `tipUpright` taken out the same day, 10.1), `tools/gunbodyfit.cpp` and `src/gunbodies.h` (its row
and body), `src/shaperecipes.h` (its recipe, `Recipe::cell`,
`CellArgument`), `src/shapemake.cpp` (the cell to gunshape.exe), `tools/gunshape.cpp` (the solid voxels of a coarse cell), `src/gunshape.h/.cpp`
(`UseSoon`'s `always`), `src/gunprofile.h` (`Profile::handgrips`), `src/grasp.h` (`Frame::handgrips`, `Result::handedOver`), `src/hands.cpp`
(the hand-over's line, the gloves' own grips, the shape read off the drawing thread, no attachments merged), `src/skin.cpp` (the opt-in rows'
rule; the word's comments), `src/freetest.h` (round 15); the tests in section 9.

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

**Build 2 (section 10) adds one step after merging it:** gunbodyfit again, into a copy of the header as in steps 3 and 4 (`copy /y
src\gunbodies.h %TEMP%\gunbodies_javelin.h`, then `%B%\gunbodyfit.exe build %TEMP%\gunbodies_javelin.h` and `%B%\gunbodyfit.exe build
src\gunbodies.h --check`), so `build\bodytest_points.bin` holds the Javelin's outermost vertices (its dumps `build\mesh_22698_72_*` are in the
project's `build\` already: step 6). Before it, the merged bodytest on the project's points file says "234 checks, 2 failed, 8 mesh checks
skipped (no points)": "NONE for javelin" and b4's launcher line, which needs its points (read on 2026-12-09 from the lane, the project's file
only read). After it: 234 checks, 0 failed, 0 mesh checks skipped, as in the lane's worktree. Its collision shape needs no step: each PC makes
it at its first hold (shapemake.h); `%B%\gunshape.exe build build\guns\javelin.bin 0.005 22698@72 0` makes it ahead, as step 8 the M320's
(122 x 136 x 294 cells of 5 mm, 9756132 bytes).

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
  against the view's z or the tube's. **What R1 decides** (as changed on 2026-12-09, section 8.3): the held row's sights' line is the tube's
  axis (`kTubeUp` -14.93, `kTubeRight` 0.025) while no CLU picture is drawn, since a VR player can only point the tube he sees; R1 no longer
  picks the held row's line. It says which line the game's own Javelin keeps along the view (the frame bone's z against the view's: about 0.7
  degrees below it for the CLU's line, 14.9 below for the tube's), which the lock of the game's own Javelin (`javelinlock 1` with
  `javelinbyhand 0`) goes by: section 8's R-3 (8.8) measures it before the owner is told what to point at (8.10).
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
  the launcher doesn't turn with it. Since build 2 "Free hands: awake (the Javelin in hand)", and its drops, takes, hand-over and holster are
  R-5's (8.8). The owner's shot, as R6:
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
- **The held Javelin (`javelinbyhand 1`) never goes into his or any player's weapon.txt** till build 2 (section 10: its own hull of 64
  points, its collision shape, free hands for it: either hand, as every gun; let go, taken up, put on the left shoulder by hand,
  as the launchers are) is filmed in the game (R-5, 8.8) and the owner has seen the pictures of its rests (section 10.1: the review's
  point 14, before build 2 merges; since 2026-12-09 one of each kind it comes to by the physics alone). Then only after R1 (its sights'
  line decided), R2, R3 and R4 are in the rows, and the side-by-side
  pictures of the game's own hands and ours (at rest, at the eye, firing) are made and checked finger by finger. Since 2026-12-09 (section
  8.9) the flip of its default has three preconditions besides: the held lock and launch step of R-5 passing (the stand-in's tube on a T-90
  3 s, then `filmtrigger`: "Javelin: a round gone from slot 5"), R2's palms in javelin.h (`kPalmsMeasured` true: till then every first draw
  is the right hand's), and the owner's yes.
- **The standalone M320 (`m320alone 1`)**: after R8 is in the rows (its rest in play, its kick) and its pictures are checked the same way.

What he alone can say then:

- The Javelin's CLU picture or a lock marker (question 14), and whether the lock by the aim feels steady (HoldStillThreshold 10).
- Whether the tube's 14 degrees above the CLU's line looks wrong in VR (the game's model); a mod's correction would be his decision.
- The standalone M320's break-open by hand (R8 first), as the underbarrel's.

## 8. Build 1 of the Javelin lane (lane-javelin-1209, 2026-12-09): the picks, the lock by the tube, its lines, the frame drop

From main a27ae87, after the owner's run at the plaza on 2026-12-09 (the Steam Frame, the game's own Javelin with `javelinlock 1`): "I just
lost my javelin. I can't find my javelin", then, once through, "I'd rather just have the Javelin implemented into VR." **Nothing of this
section has run in the game.** Build 2 of the same branch makes the held Javelin's loose body, its collision shape, free hands for it and its
left-shoulder holster by hand. Defaults: the picks' fix on for everyone; `javelinbyhand` off and `javelinlock` as they were (no `javelinlock`
line: as `javelinbyhand`); the two new words (`javelinlockwatch`, `pickpress`) do nothing without their lines.

### 8.1 What his run's log shows (build\bf3vr.log, read only)

- 06:33:45.674 his right hand reached for the Javelin at the dead Javelin team and the game took it into slot 5; 06:33:46.549 "Javelin: its
  lock works with no zoom (1 array)".
- "Aiming with the right controller" from 05:46:58 to 06:57:12: the game's own Javelin locked along his **right hand's** aim, not his head's
  ("Aim: N head moves written" counts the look's writes from any source: `aim.cpp`). The game's camera stayed within 0.10 degrees of the
  written look and the aim's 30-degree limit never cut in during either hold. That is the camera, not the tube: where the game draws its own
  tube against that look is unmeasured (R-3 below measures it).
- From 06:34:04.5 to 06:35:19 he pulled the trigger 8 times; the mod logged neither a lock nor a launch. The game's scripted "awaits Fire"
  ended about a second after his presses at 06:35:19, 06:39:47 and 06:41:09, and at 06:41:13.741 the game emptied slot 5 (the kit's
  NoJavelin after the tanks): locks and launches happened, unseen.
- 06:35:31.704 "Input: the Stinger (key 2) picked" (the launcher pick), then "Ammo: the game's own current weapon: slot 1 (was 5)": the 870 MCS
  came up and the Javelin left the hands. The old rule (`stinger ? 1 : launcher ? 5 : 0`, written for Rock and a Hard Place's Stinger taken up
  into slot 1) raised slot 1 whenever it held a gun, so no button could bring the Javelin back: he loaded the last checkpoint (06:38:43) and
  took it again (06:38:57).
- From 06:34:03 the frame rate fell from 72 to 40-50 (23 at the lowest), recovering from 06:36:12 and steady again by 06:36:30: 8.6.

### 8.2 The picks (on for every player)

`slotkeys.h`'s rules, from the slots as `ammo` read them this frame (nothing of the game read for them):

- **The launcher pick** (the D-pad up, the Index's left trackpad pressed hard; `LauncherPickSlot`): slot 1 whenever it holds a weapon, as
  before (Rock and a Hard Place's Stinger once taken up, Swordbreaker's Mk11, a second gun picked up), else slot 5; **but slot 5 where slot
  5's gun is a launcher and slot 1's is known (in the guns' table) to be none**: Guillotine's plaza (0 M4A1, 1 870 MCS, 5 Javelin). A slot-1
  gun whose name isn't read yet, or one the table lacks, keeps slot 1, as before. In a word: the launcher you carry; with none, your second
  gun. Of thirteen kits (knifetest S12) only Guillotine's plaza changes.
- **Y held and Touch's menu button** (`SwapSlot`): with three guns carried (`ThreeGuns`: the launcher pick raises slot 5 and slot 1 carries
  a gun, Guillotine's plaza) **the three in turn**: from slot 0 the launcher (slot 5), from slot 5 slot 1's gun, from slot 1 the rifle (slot
  0); from any other slot (a grenade in 6, the knife in 7) or the game's slot not read, the toggle as before. Everywhere else as before
  (`SwapToLauncher`): toward the launcher pick's slot from slot 0 (the rifle up), toward the rifle from the launcher pick's own slot; from any
  other slot (the M320 in 2, a grenade in 6, the knife in 7, Rock's SMAW in 5 with the Stinger carried) or none read, the toggle (the
  review's point 8: Rock exactly as today for Quest players, whose only switch is Y held). The review of 2026-12-09: Touch has only Y held
  and the menu button, and both went only between the M4A1 and the Javelin, so on the Quest nothing raised the 870 while the Javelin was
  carried (knifetest S13 has the three in turn and every other kit as before, holstertest KG8 each into the right hand).
- **The rifle pick** (the D-pad down, the Index's right trackpad pressed hard; `RiflePickSlot`): slot 0; but slot 1 where three guns are
  carried, **pressed twice within 0.5 s** (`kRifleTwiceMs`) with the rifle up in a hand: a press that finds the M4A1 up in a hand
  (`hands::HoldsGun() && !hands::GunStowed()`: not put away at its place, not lying) keeps it and starts the pair (`RifleUpPress`); a second
  within 0.5 s raises the 870. Presses a second or more apart keep the M4A1: the owner's log of 2026-12-09 has the rifle pick pressed at
  06:36:35.2, 36.4, 40.2 and 41.1 to make sure of the M4A1, and the old rule (slot 1 once 1.5 s had passed since the last pick) swapped it for
  the 870 at 06:36:40.175. With the M4A1 put away at its place (the game's slot still 0) the pick draws it there into the right hand
  (holsters' `PickIsOwnSlot`, no key), however quickly pressed again: only a press that finds it up in a hand starts a pair (the old rule took
  it away for the 870). Any other pick, or the press that raised slot 1, ends the pair. Everywhere else the launcher pick is slot 1's or slot
  1 is empty: slot 0, as before.
- **On the Quest** (no D-pad, no trackpads; its left menu button is SteamVR's own, the README): Y held goes round the three on the plaza:
  the M4A1, the Javelin, the 870, the M4A1 again. After the tanks (slot 5 emptied, the launcher pick's slot 1 again) it goes between the
  M4A1 and the 870, as before.
- **Its line** names the slot's gun and why: "Input: the launcher picked: the Javelin (slot 5, key 4): a launcher in slot 5, slot 1's 870
  MCS not one"; "Input: the second gun picked: the 870 MCS (slot 1, key 2): the rifle's pick pressed twice with the rifle up (the launcher
  pick raises the Javelin)"; "Input: Y held: the launcher picked: the Javelin (slot 5, key 4): a launcher in slot 5, slot 1's 870 MCS not one
  (the three in turn: the game's weapon in slot 0, the launcher next)", "Input: Y held: the second gun picked: the 870 MCS (slot 1, key 2):
  the three in turn: the game's weapon in slot 5, slot 1's gun next (the launcher pick raises the Javelin)", "Input: Y held: the rifle
  picked: the M4A1 (slot 0, key 1): the three in turn: the game's weapon in slot 1, the rifle next"; elsewhere "Input: Y held: the launcher
  picked: ... (toward the launcher: the game's weapon in slot 0)"; " (already the game's weapon)" where it is; with it put away "Input: the
  rifle picked: the M4A1 (slot 0, key 1), the key not sent (...): holsters are to draw it from its place into the right hand". The other
  reasons: "nothing in slot 1", "a launcher in slot 1" (the Stinger), "no launcher in slot 5, slot 1's gun as before", "slot 1's X not known
  to the guns' table, slot 1 as before". A pick refused while the game's gun lies on the ground names it ("Input: no weapon picked: the
  Javelin is on the ground", the review's point 16; it said "the rifle" whatever the gun).
- **`pickpress launcher|rifle|swap|y`** in weapon.txt, for the runbook with nobody in the headset: one press of that pick through the
  buttons' own handler at the next frame, its refusals too (none in a gun's seat, none with the gun on the ground), only with the stand-in on,
  neither controller tracked and the game in front (xhold's rules), refused and said otherwise. "Input: a test's press of the launcher pick
  (weapon.txt pickpress launcher)", then the pick's own line. Written once and taken out (each read with the line in it presses again).

### 8.3 The lock by the tube

- **Why.** The game locks along its weapon camera: the look the mod writes (`xr_runtime.cpp`'s aim block: free hands' gun, the right
  controller steered by both hands or alone, the left controller with the knife, a knife strike's point, or the head), kept within the aim's
  limit (`max_aim_offset`, 30 degrees) of where the head faces (the block's own facing: the smooth head beside a pose candidate). So the
  no-zoom lock (LockOnRadar in the unzoomed ZoomLevelLock slot) is given only while that look is the tube's line, and the game never locks on
  anything the player isn't pointing the tube at.
- **The held Javelin's aim line, a choice** (javelin.h `kCluPicture`, the review's point 1): the tube's axis (`kTubeUp` -14.93, `kTubeRight`
  0.025, `kTubeSights` its front opening's middle) while the mod draws no CLU picture. Along the CLU's line (the row till today) the aim sat
  14.3 degrees below the tube the player sees and points, far outside the lock's 5-degree AcceptanceAngle: he would never lock. The CLU's line
  again once a CLU picture lands (8.5). (The game's own Javelin is drawn by the game along its camera: which of its lines that keeps is R-3's
  measurement.)
- **Where its facts come from.** `xr_runtime.cpp`'s aim block notes each frame (`aim::NoteSource`) the source it used, the hand's aim off its
  own facing before the limit (degrees right and up), the limit, whether the limit cut in, and whether it meant to write the look (no cutscene,
  no gun's seat). `skin.cpp`'s `JavelinTubeIn` reads that (`aim::LastSource`) with `hands::HoldsGun` and `aim::LastWritten`. (The review's
  point 3: the design's `hands::Update` would go stale whenever Update returns early, free hands off or a seat, and measured against the head
  where the clamp uses the facing. No hands.cpp change.)
- **The rule** (`javelin::TubeNow`, `TubeNext`). Withheld (LockNever put back in the unzoomed slot, through `javelin::Next`'s "turned off while
  in the hands" branch) while:
  - no hand holds it (`kNotHeld`, free hands' own: it lies on the ground, or it's put away): at once;
  - the tube past the aim's limit of where the head faces (`kPastLimit`: past 27 degrees, either axis, the limit less 3): at once, and given
    back only within 25 (a band: no flicker at its edge);
  - the look the head's (`kHeadAim`: the right controller not tracked, or controller aim off), or no look written (`kNotWritten`: a scripted
    turn, a cutscene, a gun's seat, the look angles lost): only once it has lasted 400 ms, the two as one stretch (the review's point 2: a
    181 ms frame in his tank fight leaves the last write over 100 ms old, and a controller's tracking drops a few frames now and then; each
    withhold may start the game's 2.5 s over, what LockNever does mid-lock being unmeasured);
  - and given again after 250 ms with none. Nothing known of the aim (no note within 200 ms: head tracking off): the lock as it is.
- **The rest unchanged.** The seek's want is the old one (`(on && inHands) || held`): a withhold starts no new stretch and no new look. The
  words and their defaults; the Stinger's lock and everything on Rock; the game's zoomed lock; the lock's data taken only where its seven
  floats are FGM148_SP's to the bit and the array reads {LockNever, LockOnRadar}.
- **Reaching it by hand.** The game needs 2.5 s inside 5 degrees, at 500 m or less, the target visible. A hand at rest turns 1.4-3.6 degrees a
  second; each of the three presses the game took in his run came after 2 s or more at 5 degrees a second or less. HoldStillThreshold 10, its
  unit unknown (M4). ADS stays blocked under free hands (`input.cpp`), so the no-zoom slot is the only way in.
- **A decision for the main session** (the review's point 7, not changed here): with no `javelinlock` line the lock is the mod's only while
  the mod holds the Javelin (skin.cpp's `JavelinFrame`: `const bool inHands = byHand && lockLine < 0 ? held : held || current;`), and the
  release's weapon.txt has no `javelinlock` line. So a player who hasn't added `javelinlock 1` locks the game's own Javelin only zoomed, which
  free hands block: he can't destroy the plaza's tanks, unless the marines' Javelin does. After R-3 passes, the no-line case could be
  `held || current` on that line (guarded by the tube's rule, whatever `javelinbyhand` says), or the release's weapon.txt could carry
  `javelinlock 1`. Till then the README says the plaza needs `javelinlock 1`.

### 8.4 Its lines (build\bf3vr.log)

- **The lock.** The first give of a stretch, with the data's numbers as read: "Javelin: its lock works with no zoom (1 array): hold the tube
  on a tank 2.5 s, within 5 degrees, up to 500 m (its data: LockTime 2.5, AcceptanceAngle 5, RayLength 500, HoldStillThreshold 10)".
  Withheld: "Javelin: the lock withheld: REASON: its lock zoomed only again (1 array)", at most one a second, the others counted in the next
  (" (N more withholds in the last 10 s)"). The reasons: "no hand holds it (it lies on the ground, or it's put away)"; "the aim is the head's
  (no hand's aim: the right controller not tracked, or controller aim off)"; "the tube 34 degrees right of where the head looks, past the aim's
  limit (27 of 30): the game would aim at the limit's edge" (left of, above, below likewise); "no look written (a scripted turn, a cutscene, a
  gun's seat, or the look angles not found): the game aims by its own facing". Given back: "Javelin: the lock given again: the game's aim is
  the tube's line again (withheld 3.2 s)". Out of the hands, as before: "Javelin: out of the hands: its lock zoomed only again (1 array)".
- **Launches.** The game's own Javelin (while it's the game's weapon and the mod doesn't hold it): its slot's loaded count dropping 1 to 0 in
  one life with no write of the mod's is one launch (`javelin::ShotsNext`; its AlwaysAutoReload fills it again, so each drop is one): "Javelin:
  launched (the game's own Javelin, slot 5: its count 1 -> 0, 1.24 s after the last press; the lock by the tube given 3.4 s)". The held one, as
  before (hands.cpp): "Javelin: a round gone from slot 5 (0 left in it, the game's own count): its kick and buzz". Log lines only: never a
  shot, a kick or a buzz of the mod's for the game's own.
- **Presses** (either kind): each press of the game's Fire (`qtewatch::FireDown`: the game's own input, guarded reads) with a round in it:
  "Javelin: the game's Fire pressed with a round in it (the game's own Javelin, slot 5; the lock by the tube given 1.2 s)"; and "Javelin: no
  launch within 2 s of the last press of Fire (its count 1; not locked, most likely; ...)". Presses and launches are said apart, unpaired: the
  game's own time from a press to its launch is unmeasured (in his run its Fire await ended 1.2-1.5 s after the presses it took), so the 2 s
  window and its neutral words stand till R-3's numbers set them (the review's point 11). The slot is the one its name is found in.
- **The lock's state** in those lines: "the lock by the tube given N s", "the lock withheld: REASON", "the lock by the tube not given yet",
  "its lock the game's own (zoomed only)", "its lock not found".
- **Picks**: 8.2.
- **The lock gained and lost (what, how far): built, held off till M1.** The game keeps its lock's progress and target in its locking
  controller, whose fields are unmeasured. Built for M1 (8.7): the watch; and the decoder (`javelin::Decode`, `LockNext`), held off by
  `kLockFieldsMeasured` false till M1 fills `kLockerType`, `kLockProgressAt`, `kLockProgressFull`, `kLockTargetAt` and `kLockPlaceAt`.
  Then, for every player with no word (the review of 2026-12-09, job 5): the player's holder found once a stretch by Route 1 alone (8.7), its
  window decoded each frame, and its lines on by default with a budget of their own (four a second, 600 a stretch, whatever the watch says):
  "Javelin: its lock's holder found from the player's Javelin (its weapon W): a TYPE at ADDR (its lock's data at +0xNN), T ms: its lock said
  as it's made and lost" once a stretch (8.7), then "Javelin: locking on a ClientVehicleEntity (vehicles/t90/t90_Mesh), 212 m", "Javelin:
  locked on a ClientVehicleEntity (vehicles/t90/t90_Mesh), 208 m", "Javelin: the lock lost on a ClientVehicleEntity
  (vehicles/t90/t90_Mesh), 3.2 s after its locking began" (with "(out of the hands)", "(its lock's data forgotten)" or "(its lock's holder
  not read)" where that ended it: a lock under way is said lost as the Javelin leaves the hands).
  What it locked: seatread's measured path (a vehicle's data at +0x14, its Mesh at +0x170, its name at +0x8), else its type; how far: from
  its lock's place to the game's eye, "how far not measured" without `kLockPlaceAt`.

### 8.5 Telling the player: the game's own tones, unproven; the mod's built behind M1 and M2

- The game's tones (`build\gamesounds\ebx\sound_weapons_handheld_fgm148_weapon_at_fgm148.txt`): missile_tracking_handheld_wave loops while
  LockAmount is above 0 (or on LockOn), missile_locked_handheld_wave plays at LockAmount 1; both go to "Targeting System"; their loudness only
  IsFirstPerson and a 0.5-10 m fade. ZoomLevel feeds neither: the sound data has no zoom gate. The Stinger's graph has the same hashes and waves.
- **Unproven**: whether the game's code sends LockAmount with no zoom. Nobody has recorded hearing it: the README's "until you hear the lock
  tone" (the Stinger) is the mod's instruction to players, not a record, and nothing about a tone was recorded after the jet kill of
  2026-11-05 (the review's point 12). The main session asks the owner at a pause: "did you hear beeping before it fired, with the Stinger or
  the Javelin?"
- So build 1 built nothing for the cue: the game's own tones, if it plays them; M2 (8.7) proves it. **If the game is silent with no zoom,
  job (4), the player telling the lock, isn't met until M1's fields land.** The review of 2026-12-09 (nothing tells the player the Javelin is
  locking or locked): M1 and M2 are preconditions of the flip (8.9), and the mod's own tones are built, off till both are measured:
  - `javelin::ToneNext` from the decoded lock's state each frame (`LockNext`'s locking and locked): the tracking wave at once as locking
    begins and again each 141 ms while it lasts (the wave's own length: the game loops it), by due times, so the cadence holds at any frame
    rate (javelintest j10: 22 plays in 3 s at 60, 72, 90 and 120 frames a second), a gap longer than that starting afresh; the locked wave
    once as the lock is made, again only after a loss or a new locking. Played through sounds.cpp's one-shots (`sounds::Play`, in the
    middle); a clip not made yet is said once and plays nothing.
  - Only while the mod holds the Javelin (`javelinbyhand`: no zoom then, ADS blocked under free hands). The game's own Javelin may be zoomed,
    where the game plays its own tones.
  - The waves, from their chunks' headers (EA's stream header: XAS1, 48000 Hz, one channel; read, not decoded or heard):
    `missile_tracking_handheld_wave` 6734 samples (140.3 ms), `missile_locked_handheld_wave` 1622 samples (33.8 ms: the game loops it into a
    steady tone till released; played once it is a short blip, so whether to repeat it is decided when M2 is heard).
  - `javelin::kModTones` = `kLockFieldsMeasured && kGameTones.measured && !kGameTones.gamePlays`: false today. The commit that writes M2's
    answer into javelin.h's `kGameTones` (measured, and silent with no zoom) also adds tools\gamesounds.cpp's two rows for the clips, the waves
    whole (`{"tracking", "fgm148", "sound/weapons/shared_content/targeting/missile_tracking_handheld_wave", 0, <its end>, ...}` and `{"locked",
    "fgm148", ".../missile_locked_handheld_wave", ...}`: `build\sounds\tracking_fgm148.wav` and `locked_fgm148.wav`, made at each player's
    next start by gamesounds.exe's missing clips). javelintest j10 fails with `kModTones` true and the rows missing. Not added now: no clip
    every player's start would make for nothing.
- **No visible cue.** The owner, 2026-10-31: no lock marker, "the tone should be enough"; the game's HUD shows none for the Javelin or the
  Stinger (UseLockingController False). The honest visible cue is the CLU's own picture: the scope-glare lane's (scopeview, scopezoom)
  follow-up, not this lane's. What the main session must measure for it, the game's own Javelin, `javelinbyhand` off, nobody in the headset:
  1. `zoom 1` with `drawscan 60`: the zoomed eye on the frame bone (a `kHeldEyes` row), expected on the CLU's line at its eyepiece: x about
     0.134, y about -0.107, z about 0.46-0.50.
  2. The zoomed CLU's model (7680/0) and its reticle's sheet (30/7680) with their view: `glassdump` zoomed.
  3. The zoomed camera's FOV as the game builds it (its data's ZoomRenderFov 12: the CLU's power).
  4. Whether the game draws anything of the lock inside the zoomed CLU during a lock (run with M1).
  5. The reticle's texture is offline already: `build\gamemesh\fgm148_scopezoom_1p_mesh`.
  Then those lines out. Once a CLU picture lands, `kCluPicture` true puts the held aim back on the CLU's line (javelintest j1 holds both).
  (2026-12-11: built without these measures, section 11: the power from the data's zoom level, plain marks, the line live through `CluOn`;
  `kCluPicture` is gone.)

### 8.6 The frame drop of 06:34-06:36: not the lock

- The lock was given at 06:33:46.549, and 72 frames a second held until 06:34:02. Frames were already at 56-67 a second at 06:33:30-33 and
  06:33:41-44, before the Javelin was taken.
- The drop began at 06:34:03-04 with a 181 ms frame while the head turned about 83 degrees a second; frames then ran 19-25 ms until 06:35:31.
  The cost was in the graphics card's stretch ending with the left eye (5 ms up to 11-23 ms); the right eye stayed about 5 ms. The mod's own
  passes stayed flat (effects, HUD, key, copy and stream view 2.55-2.69 ms; buffer copies 0.34-0.37 ms).
- It got worse after the lock was put back (06:35:32.288: 26-34 ms) and recovered at 06:36:12. The second hold had the same lock given from
  06:38:58 to 06:41:14, with two launches, and stayed at 72.
- FindJavelin's walks ran only at 06:33:45.7-46.5 and 06:38:57.3-58.1, on the scan thread at the lowest priority; every second from 06:38:54
  to 06:39:01, round the second walk, had 71-72 frames at 13.9 ms.
- The lock samples every 0.06 s with a few ray casts. It can't cause a 6-18 ms cost that starts 16 s later, outlasts its removal and doesn't
  come in the second fight. Most likely the first tank fight's scene: the game's own CPU work or its once-a-frame GPU work in that view (the
  timestamps can't tell the two apart).
- **Build 1's own cost** each frame: the tube rule's few comparisons only while the lock is the mod's and it's in the hands; one read of the
  game's Fire and the slot's cached count while it's the game's weapon; the watch only with its word (at most four holders' windows of 0x100
  to 0x200 bytes through the guarded reader, their walk once a stretch on the scan thread at the lowest priority). Without the word no walk of
  memory beyond the old one. Once M1's fields are in (`kLockFieldsMeasured`, the review of 2026-12-09), every player's: the one holder's
  window each frame while it's the game's weapon, and once a stretch Route 1's reads on the scan thread at the lowest priority (the weapon
  object's 0x400 bytes; 0x104 of each object its words point to; 0x104 of each object the first 0x100 bytes of those point to: every read
  guarded, no walk). **Build 2's** (the review's point 15): with no "firsthold 1" in any weapon.txt a gun's collision shape is read
  on the drawing thread at its first hold (gunshape.cpp's `Use`). The held Javelin's (9.8 MB) is always read on a thread of its own
  (`gunshape::UseSoon(name, pending, true)`, hands.cpp: `heldGun && skin::HeldHandgrips()`): the drawing thread waits under 5 ms
  (firstholdtest g4, on a 122 x 136 x 294 shape), the gloves go through it for the moment it takes. Making it, once on each PC at its first
  hold, is shapemake's thread too (8.9 s at low priority here). R-5 still reads the Frame timing round the first hold (8.8).

### 8.7 The lock watch, and what M1-M4 measure (weapon.txt `javelinlockwatch 1`, log lines only)

- **D, its lock's data.** FindJavelin keeps the address of the word before the seven floats it took; D is the nearest word at or below it,
  within 0x20 bytes, that the guarded type namer names "LockingControllerData" (`javelin::LockDataAt`, the review's point 5). Only with the
  word on **when the look runs** (the draw, or a new stretch: 15 s out of the hands or a new life): "Javelin: lock watch: its lock's data at
  D (a LockingControllerData, its floats N bytes in): the objects holding it to be looked for"; none named: "Javelin: lock watch: no
  LockingControllerData named within 0x24 bytes before its lock's floats at ...: no watch this stretch".
- **Its holders.** Once a stretch, D known and the Javelin the game's weapon, `FindJavelinHolders` walks the game's private read-write memory
  (`javelin::HeapPage`: committed, private, exactly PAGE_READWRITE: nothing the game mapped for the graphics card, no write-combined, no-cache
  or guard page) for aligned words equal to D, at the lowest priority. Each hit's holder is named by a walk back of up to 0x100 bytes to a
  word whose type bf3.exe names (`javelin::HolderOf`, `TypeNameOf`: the vtable, getType's code and its ClassInfo accepted only inside
  bf3.exe's image and its sections; every heap read checked page by page, the pages' answers kept a second and forgotten at each new life: the
  review's point 4). The player's own told by Route 1 (the review's point 6: the marines' Javelins share the data): a holder in the first
  0x400 bytes of the player's own slot-5 weapon object, or in the first 0x100 of an object one of those words points to. At most four kept,
  the player's first. "Javelin: lock watch: the objects holding its lock's data at D looked for (weapon.txt javelinlockwatch 1; the player's
  Javelin's weapon W, slot 5)", then "Javelin: lock watch: its lock's data at D held by N objects (M words equal to it; K kept, the player's
  weapon W): a TYPE at ADDR (+0xNN, the player's), a TYPE at ADDR (+0xNN, another's), T ms".
- **Each frame** it's the game's weapon, each kept holder's window (from its start to D's word plus 0x40, at least 0x100 bytes, at most
  0x200: `javelin::WatchBytes`) is read through the guarded reader and compared with the last: "Javelin: lock watch: TYPE at ADDR (the
  player's) +0x14 0.000 -> 0.840, +0x20 00000000 -> 3B0C2E80 (a ClientVehicleEntity)" (its offsets and numbers made up here; eight changes a
  line at most, pointer-like words named by their type). At most 4 lines a second and 600 a stretch. A holder that no longer holds D: "... holds its lock's data no more (or can't
  be read): forgotten".
- **M1, its fields**: from those lines, a float rising to 2.5 or 1.0 over the 2.5 s (the progress), a pointer to a ClientVehicleEntity (the
  target), a place. They set javelin.h's `kLockerType`, `kLockProgressAt`, `kLockProgressFull`, `kLockTargetAt`, `kLockPlaceAt` and
  `kLockFieldsMeasured` true in a follow-up commit, and 8.4's lines follow. **The watch is Route 1's alone once measured** (built, the review
  of 2026-12-09): with `kLockFieldsMeasured` true and no `javelinlockwatch` line, the holder is looked for once a stretch only where Route 1
  reaches it (`FindJavelinRoute`, `javelin::RouteHolder`: the words of the player's Javelin's weapon object, its first 0x400 bytes, and of the
  first 0x100 of each object they point to; an object holding D's word within 0x100 of its start with no typed object nearer the word; every
  read through the guarded reader, on the scan thread; no walk of memory), "Javelin: its lock's holder found from the player's Javelin (its
  weapon W): a TYPE at ADDR (its lock's data at +0xNN), T ms: its lock said as it's made and lost" or "... not found ...: no lock lines or
  tones this stretch (weapon.txt javelinlockwatch 1 walks memory for it)". The walk and its lines of changed words stay the word's. So M1 must
  also show the player's holder as "the player's" in the walk's line (Route 1 reaches it); one Route 1 doesn't reach needs a deeper route
  before the flag. javelintest j9 holds RouteHolder (a step on found, two steps on never, a write-combined page never read).
- **M2, the tones**: capture.exe recording the device the game plays to, cross-correlated with the two decoded waves (8.5) and aligned to
  the log's lines: whether the tracking loop and the locked tone play with no zoom (or the owner's word at a pause: "did you hear beeping
  before it fired?"). Its answer goes into javelin.h's `kGameTones` (measured; whether the game plays them): silent, the mod's tones play
  (8.5).
- **M3, the cone follows the hand**: any lock at a yaw away from the head proves it.
- **M4, HoldStillThreshold's unit**: a lock building, the yaw stepped steadily at 5, 10 and 15 degrees a second: which rate stops it.

### 8.8 The runbook (the main session, nobody in the headset, only while the owner isn't playing)

- **R-0, before.** The lane merged, built and installed in `build\` (the DLL it replaces kept as `bf3vr.HHMM.dll`). The owner's live save
  backed up (`build\saves\user_live_<date>_<time>` with `SHA256.txt`), and his weapon.txt, pickups.txt, recoil.txt and freehands.txt.
  **SAMSITESAVE: none exists** (`build\saves` has og_SaveAfterWall, og_CanalEnd, og_Initial and og_POSTBANKSAVE; none at the plaza):
  `tools\savewatch.ps1 -Prefix og -Minutes 120` during his next Guillotine play, or ask him plainly: "could you play Operation Guillotine to
  the rooftop HAWK site on the plaza and say done?" Expect `build\saves\og_SAMSITESAVE_<date>`; load it as the live save. For the headless
  steps: `standin 1 0 0`, `forceheadless 1`, `javelinlock 1` (in his file already), god mode on.
- **R-1, the take.** `log 2` in pickups.txt; `walk.ps1` to the dead Javelin team until "Pickups:   Javelin N m" is under 2 m; `xhold 2`.
  Expect "Ammo: the soldier's slots: 0 M4A1, 1 870 MCS, 5 Javelin (a launcher), 6 M67, 7 Knife".
- **R-2, the picks**, from the M4A1, each a `pickpress` line written once and taken out:
  - `pickpress launcher`: "Input: a test's press of the launcher pick (weapon.txt pickpress launcher)", "Input: the launcher picked: the
    Javelin (slot 5, key 4): a launcher in slot 5, slot 1's 870 MCS not one", then "Ammo: the game's own current weapon: slot 5 (was 0)".
  - `pickpress rifle`: "Input: the rifle picked: the M4A1 (slot 0, key 1)". Then, 2 s later with the M4A1 up, `pickpress rifle` again:
    the M4A1 still, " (already the game's weapon)" (presses a second apart keep it: the owner's 06:36:40 case). The pair within 0.5 s that
    raises the 870 is the owner's to press (8.10 step 1); knifetest S12 and holstertest KG8 hold it.
  - `pickpress y` three times: "Input: Y held: the launcher picked: the Javelin (slot 5, key 4): a launcher in slot 5, slot 1's 870 MCS not
    one (the three in turn: the game's weapon in slot 0, the launcher next)", then "Input: Y held: the second gun picked: the 870 MCS (slot
    1, key 2): the three in turn: the game's weapon in slot 5, slot 1's gun next (the launcher pick raises the Javelin)", then "Input: Y held:
    the rifle picked: the M4A1 (slot 0, key 1): the three in turn: the game's weapon in slot 1, the rifle next". `pickpress swap` three
    times: the same without "Y held: ".
  - A FAIL if "the Stinger (key 2)" ever shows in Guillotine.
- **R-3, the lock follows the tube** (the game's own Javelin up):
  - On the draw: "Javelin: in the hands (the game's own): its data looked for (its lock by the aim with no zoom)", "Javelin: its lock found
    in 1 place (1 its secondary controller's, left alone; 0 others), N ms", then 8.4's first-give line with the data's numbers.
  - **The tube against the look** (the review's point 1: R1's frame bone, moved here): `drawscan 60` with `standin 1 0 0`. The body
    22698/72 with one bone, its depth pass 22770/22770, the lenses 72/0, and its frame bone 0 against the camera: the model's z about 0.7
    degrees below the view's means the game keeps the CLU's line along the look (its tube 14 degrees above it), about 14.9 below means the
    tube's. Copy the lines into a survey file; the `drawscan` line out. **This sets the owner's words in 8.10 step 2**: "hold the tube on the
    tank" only if the tube lies within about 2 degrees of the look; otherwise tell him what to point with (with the CLU's line along the look:
    his right controller itself at the tank, the tube drawn 14 degrees high).
  - Past the limit: `standin 1 0 40`: "Stand-in hand: aiming 40 degrees right of the head", "Javelin: the lock withheld: the tube 40 degrees
    right of where the head looks, past the aim's limit (27 of 30): the game would aim at the limit's edge: its lock zoomed only again (1
    array)". The band: `standin 1 0 26`, still withheld; `standin 1 0 0`: "Javelin: the lock given again: the game's aim is the tube's line
    again (withheld N s)".
  - A press with no lock: `standin 1 -50 0`, then `filmtrigger 0.5 1 1` (the look 50 degrees down: nothing to lock there, the game
    refuses): "Javelin: the game's Fire pressed with a round in it (the game's own Javelin, slot 5; the lock by the tube given N s)", and 2 s
    later "Javelin: no launch within 2 s of the last press of Fire (its count 1; not locked, most likely; the lock by the tube given N s)".
    No "launched" line. Then `filmtrigger 0`, `standin 1 0 0`.
  - Switch away: `pickpress rifle`; half a second later "Javelin: out of the hands: its lock zoomed only again (1 array)".
  - Frame timing: the "Frame timing" lines stay at 72 frames and 13.9 ms throughout.
  - The press-to-launch time (8.4's window) needs a real launch: the owner's next plaza run gives it (each "pressed" line, then
    "launched ..., N s after the last press").
- **R-4, M1 to M4** (`javelinlockwatch 1` written **before** the Javelin is drawn, or switch away 15 s and back: D is found by the look):
  - "Javelin: its lock watch on (...)", then 8.7's D line, "... looked for ...", and "... held by N objects ...".
  - M2: capture.exe recording the PC's sound.
  - M1: facing the plaza's T-90 (they come one after another: `Tank_LOG.txt:6972`, `7119`, `7266`), the stand-in's aim swept in 8-degree
    steps within 24 degrees of the head either way (`standin 1 <pitch> <yaw>`), each held 3.5 s, the soldier turned between sweeps
    (`walk.ps1 -Yaw y -Seconds 0`); a holder's words changing over 2.5 s (a float rising to 2.5 or 1.0, a pointer to a ClientVehicleEntity):
    those lines copied whole into a survey file; they set 8.7's fields in a follow-up commit.
  - M3: any lock at a yaw away from the head. M4: with a lock building, the yaw stepped at 5, 10 and 15 degrees a second.
  - If no tank locks within 10 minutes headless: M1 and M2 go to the owner's next plaza run with `javelinlockwatch 1` on (log lines only,
    nothing changes in the headset), the log read after.
  - `javelinlockwatch 0` at the end.
- **R-5, build 2's** (`javelinbyhand 1` for these steps only): R1's draws and dump (`drawscan 60`: the body 22698/72 with one bone, its depth
  pass 22770/22770, the lenses 72/0; `dumpown 22698 72` against section 6's dump, `fc /b`: the same bytes); the held lines of 7.3's R7 and
  R2's palms copied whole (within 3 cm of the grips' middles, then `kPalmsMeasured` true in a follow-up commit); build 2's own (section 10):
  - **Its first hold**: "Free hands: awake (the Javelin in hand)"; on a PC that hasn't made it yet "Gun shape: guns\javelin.bin isn't there
    ...", then "Gun shape: javelin's shape made on this PC from the game's own mesh in N s" (about 9 to 30 s, on its own thread) and "Gun
    shape: javelin's shape loaded, 122 x 136 x 294 cells of 5 mm". The "Frame timing" lines from 2 s before the take to 30 s after: 72
    frames a second, no frame over 20 ms that the same seconds without the Javelin don't have (the review's point 15).
  - **Round 15** (`test 15` in `build\freehands.txt`, src/freetest.h, 20 s a round; grasptest row 88 runs it offline), the Javelin in the
    stand-in's right hand, filmed in both eyes: 1.0 s the left glove on the LEFT grip (never 27 cm off it); 3.04 "Free hands: the right hand
    let go of the Javelin's grip: the left hand holds it alone by its own grip, its trigger fires it (once let off)" (its pull at 5 s fires
    nothing: no lock); 7.04 the left lets go: "Free hands: the left hand let go of the Javelin's pistol grip: it falls (loose #N)", and how
    it lies (below); 10.0 the left takes it up (a forced take: "Free hands: the left hand picked the Javelin up (N cm from it): by its pistol
    grip, its trigger fires it", the old line's words for its own grip); 13.4 the right glove on the
    RIGHT grip; 15.04 "... the left hand let go of the Javelin's grip: the right hand holds it alone by its own grip ...". The gloves never
    through it. The test line out after.
  - **Let go**: the right hand opened (the stand-in's grip let go): "Free hands: the right hand let go of the Javelin's pistol grip: it
    falls (loose #N)" (the old line's words: its grip), then on the plaza's ground, filmed from both eyes: lying as the physics leave it
    (10.1's kinds: most often upside down leaning onto its left side, or on its right side with the CLU up), still once at rest, its middle
    over what it lies on, never through the ground. With `javelinlock 1`: R-5's withheld line below.
  - **Taken up and put away**: `xhold 2` (the take of the dropped Javelin by the right, its magnet), then the stand-in's hand to the left
    shoulder with the 870 there, behind the neck: "Holster: the Javelin put away behind the neck by the right hand", and drawn: "Holster:
    the Javelin drawn from behind the neck by the right hand". The left hand's draw there is holstertest KG7k's; in the game, the owner's.
  **The held lock and launch** (the review's point 1): the
  stand-in's tube held on a T-90 3 s, then `filmtrigger 0.15 1 1`: "Javelin: a round gone from slot 5 (0 left in it, the game's own count):
  its kick and buzz". The film's pull needs the look 45 degrees down or more (`inputrules::FilmPullHeldOff`): only a T-90 that far below the
  roof will do headless; otherwise it is the owner's, in the headset, and the flip waits for it either way. With it lying on the ground and
  `javelinlock 1`: "Javelin: the lock withheld: no hand holds it (it lies on the ground, or it's put away): its lock zoomed only again (1
  array)". Then `javelinbyhand` out.
- **R-6, never-break** (7.3's R7c): Rock and a Hard Place's SMAW and Stinger ("Input: the launcher picked: the SMAW (slot 5, key 4): nothing
  in slot 1" before the Stinger, "the Stinger (slot 1, key 2): a launcher in slot 1" once it's taken; Y held from the SMAW or the M320 the
  toggle as before; the Stinger's lock as before), the M416's M320, Swordbreaker's AT4 roof and the Mk11's pick ("the Mk11 Mod 0 (slot 1, key
  2): no launcher in slot 5, slot 1's gun as before"). No new holster lines for those guns.
- **R-7, restore.** weapon.txt back to its hand-over state (no `pickpress`, `javelinlockwatch`, `javelinbyhand`, `drawscan`, `dumpown`,
  `zoom`, `glassdump`, `xhold` or `filmtrigger` lines; `standin 0`, `forceheadless 0`; `javelinlock 1` as he had it); pickups.txt's `log 2`
  out, freehands.txt's test line out; his save back, hashes equal; the game restarted before he plays if `launcherlog` was used.

### 8.9 The default of `javelinbyhand`: the line that flips it, and when

- **The line**: `src\skin.cpp:1840`, `int javelinByHand = 0, javelinLock = -1;` becomes `int javelinByHand = 1, javelinLock = -1;` (the word's
  value with no line, set again at every read). With it, as the SCAR-H's flip: `src\skin.cpp:1521` `std::atomic<bool> g_javelinByHand{false};`
  becomes `{true}` (before the first read), and beside `g_scarh.store(true, ...)` in the no-file branch (`src\skin.cpp:1568`)
  `g_javelinByHand.store(true, std::memory_order_relaxed);`. Their words then: skin.cpp's comment over `g_javelinByHand` (1515-1520), the
  weapon.txt list (1668-1672), its line at the read ("the game's own, as before it (javelinbyhand 0, or no line)", 3866-3869), javelin.h's
  row comment, 7.5 and this section. (Checked again after build 2 and after the review of 2026-12-09: the same lines, 1521, 1568, 1840
  and 3869.)
- **When**: after build 2 (its body, shape, free hands, holster by hand: section 10) is filmed (R-5), the owner has seen section 10's
  pictures of its rests (the review's point 14, before build 2 merges), and five preconditions. The review's point 1: R-5's held lock and
  launch passing; R2's palms in javelin.h (`kPalmsMeasured` true: till then every first draw is the right hand's, against "either hand,
  lefties too"); and the owner's yes. The review of 2026-12-09 (jobs 4 and 5: nothing tells the player the held Javelin is locking or
  locked, and no line says a lock gained or lost): **M1** (8.7: the lock's fields in javelin.h, `kLockFieldsMeasured` true, the player's
  holder reached by Route 1, so every player's watch is Route 1's alone and 8.4's lines are on by default) and **M2** (8.7: whether the game
  plays its tones with no zoom, written into `kGameTones`; silent, gamesounds.cpp's two rows go in with it and the mod's tones play, 8.5).

### 8.10 What the owner checks in the headset after (short, plain)

1. On Guillotine's plaza, from the M4A1: D-pad up (the Frame), the Index's left pad, or Y held (the Quest) brings up the Javelin, never the
   870. D-pad down brings back the M4A1; pressed again a second later it stays the M4A1; pressed twice quickly (within half a second) with
   the M4A1 in his hand it brings the 870. With the M4A1 put away on his right shoulder, D-pad down draws it there into his right hand, never
   the 870. Y held (the Quest's only pick) goes round the three: the M4A1, the Javelin, the 870, the M4A1 again.
2. With `javelinlock 1`: holding the tube on a T-90 for 2.5 s (R-3's result may change these words: point the controller instead), does he
   hear the game's tracking tone and then the locked tone with no zoom? Fire: the missile climbs and comes down on the tank. Turning his head
   far from the tube stops the lock. Does the lock feel steady? (And at a pause: "did you hear beeping before it fired, with the Stinger or
   the Javelin?")
3. Rock and a Hard Place's SMAW and Stinger, and Swordbreaker's AT4, work as before.
4. After build 2's film and the flip: the Javelin in either hand, each hand on its own grip; let go, it falls as the physics take it (his own
   ask, 2026-12-09: "It should fall however the physics allow it to fall.."): does it fall, roll and settle as a real one would, and lie
   still once settled, never left hanging on an edge, never into the ground (say if anything looks wrong); either hand picks it up; it
   goes behind the neck (the 870 on the left shoulder)
   and comes back to either hand; the gloves stay out of it; does the tube 14 degrees above the CLU's line look wrong?
5. The frame rate during the tank fight: the log will say whether it was the scene.

### 8.11 Not yet known

- Whether the game plays its lock tones with no zoom (M2); the locking controller's fields, and whether its lock place gives the distance
  (M1); whether Route 1 reaches the player's holder (M1's walk line); whether the locked wave played once (33.8 ms) is cue enough or wants
  the game's loop (heard with M2); HoldStillThreshold's unit (M4); what LockNever does mid-lock: drop at once or after ReleaseTime 4 s (M1's
  watch will show).
- Which line the game's own Javelin keeps along the look (R-3), the palms (R2), the CLU picture (8.5, R3), its kick and reload (R4: the
  owner's shot), the press-to-launch time (R-3's last item).
- The review's points 10, 13, 14 and 15 are done in build 2 (section 10): the hand-over's fire latch (grasptest 87d), the contacts' cap per
  body and the round ends' keys (loose.cpp, static_asserts on the 64 bits), the pictures of its rests (made again on 2026-12-09, one of each
  kind it comes to by the physics alone, after the owner's look at the first two: "It should fall however the physics allow it to fall..";
  his look at the new ones is owed before the merge), the shape read off the drawing thread (8.6). Not known: how it lies on the plaza's real
  ground (slopes, rubble, stairs: loose's ray casts, never run with it; 10.1's counts are level ground's), and the frames round its first hold
  in play (R-5).

## 9. Tests

- `tools\javelintest.cpp` (95 checks with section 6's mesh dumps since section 11's j11, 86 before it, 80 before the review of 2026-12-09, 78 before build 2; j1's mesh skipped
  on a tree without them; 59 before 2026-12-09):
  j1 the mesh (one bone; the lenses; the CLU's line; the tube's line from its axis, `kTubeUp`, `kTubeRight`, `kTubeSights`; the held aim line
  the tube's while no CLU picture, the two lines 14.27 degrees apart, past the lock's 5-degree cone: section 8.3; the tube's seven clean
  rings and its ends; the handgrips and the stand-ins; the grips' own mirror plane), j2 the shot's identity (its own, a written start, never the Stinger's or the
  AT4's, another rate, class or speed; the start's bound), j3 the lock (the seven floats; each array kind; the put-back; the enum's order;
  the give's bookkeeping), j4 when (the words; in the hands, half a second out, turned off, back within the half second; by name; the look
  once a stretch, never again after one that kept nothing, again once all it kept has gone, afresh after 15 s out or a new life, wanted
  while held with `javelinlock 0`; the review's sequence: given, put back, a load, the stale array let go of, the new one given; the lock by
  the tube, 2026-12-09: withheld at once with no hand on it or past the aim's limit, 27 of 30, given back only within 25, one put-back each;
  given again after 250 ms of the tube's line; a 181 ms gap in the look's writes and a 3-frame loss of the controller's tracking withhold
  nothing, 400 ms of either does; nothing known of the aim: as it is; the seek's want the old one bit for bit while the tube withholds
  nothing, a withhold no new stretch; the words), j5 the profile's handgrips (and bit for bit without), its recoil row, since build 2 its loose
  body (gunbodies.h: kept, more than 22 hull points and at most 64, resting only as the physics have it, its box the
  hull's with both grips inside, a heavy knock) with the handgrips profile, and every other profile's handgrips false, j6 its
  holster place, j7 the sources (since build 2 also hands.cpp's handgrips into the grasp, the left glove's own grip in `LeftOnPistol`, the
  right's in `RightGlove`, its shape read on a thread of its own, no attachments merged into its 64-point hull) (skin.cpp, hands.cpp, ammo.cpp: the start's put-back by its writes' frames, a start never written never put
  back, the look and the give wired; since 2026-12-09 the frame's want by the tube and its put-back with its reasons, the tube's facts from
  xr_runtime.cpp's note of the aim's source, the launches' lines, the watch only with its word, `javelinlockwatch` and `pickpress` read where
  they stand alone; its slot by ammo's names and its loaded count; since the review of 2026-12-09, once its fields are measured, its holder
  by Route 1 alone without the word, the changed words' lines only with it, the lock's lines on a budget of their own, lost as it leaves the
  hands, its tones only with `kModTones` and while held; skipped on a tree without the Javelin), j8 its launches and the trigger's
  presses (`ShotsNext`: a drop 1 to 0 in one life with no write of the mod's one launch, with the time since the last press; a load, a refill
  or the mod's write none; a press with a round in it said once while held; no launch within 2 s of a press said once), j9 the lock watch's
  guarded reads on a made-up image and heap (`HeapPage`, `TypeNameOf`, `LockDataAt`, `HolderOf`, `WatchBytes`: a type named only through the
  image's code and data; a write-combined, no-cache, guard, mapped or image page never read as heap; a vtable outside the image or a getType
  outside its code refused; the decoder silent while unmeasured; `LockNext`'s locking, locked, lost, and a new target lost then locking;
  `RouteHolder`, Route 1 alone: the holder a step and two steps from the weapon object found, three steps never, a write-combined page never
  read, never past 0x100 into it or behind a nearer typed object), j10 the tones (the waves' lengths and the clips' names; `ToneNext`:
  tracking at once and each 141 ms on by its due times, 22 plays in 3 s at 60, 72, 90 and 120 frames a second, the gaps within a frame of
  141 ms, locked once a lock; the mod's tones off till M1 and M2, and gamesounds.exe's rows with them).
- `tools\knifetest.cpp` (134 checks; 131 before): S12 the launcher pick's slot on thirteen kits by their blueprints (slot 5 on Guillotine's
  plaza alone, the old rule's answer on every other kit, Rock's SMAW then Stinger as before; the rifle pick's 870 there alone, pressed twice
  within 0.5 s with the rifle up in a hand: never with it put away or lying, never presses a second or more apart; the review of 2026-12-09),
  S13 Y held's and the swap button's way on nineteen rows (on the plaza the three in turn, the M4A1, the Javelin, the 870, and round again;
  everywhere else as before: toward the launcher from slot 0, toward the rifle from the launcher pick's slot, the toggle from any other slot
  or none read: Rock, Swordbreaker, after the NoJavelin kit), C12 input.cpp's wiring word for word (both picks through `LauncherSlot`, Y
  held and the buttons through `PickAsked` with `SwapSlot` and `RiflePickSlot`'s rifle in a hand and its pair, `pickpress` through the
  same; the old rules' and the old line's words gone; C9 on this lane, numbered C12 at its merge into int-1209, where the knife lane's C9
  to C11 came first).
- `tools\holstertest.cpp` (295; 293 before): KG8 beside KG7, Guillotine's picks on the plaza: the launcher pick raises the Javelin (slot 5,
  key 4, never the 870), the rifle pick the M4A1 (pressed again at once and a second apart, still the M4A1), twice within 0.5 s the 870; Y
  held the three in turn, the Javelin, the 870, the M4A1; the M4A1 put away at the right shoulder drawn there into the right hand by the
  rifle pick (once, and pressed again 0.1 s on), never the 870; each into the right hand, never at its place; KG8k the same with every gun
  held (the Javelin known to free hands). Build 2: KG7k
  puts it away by hand behind the neck (the 870 at the left shoulder), draws it there by the left (its trigger the left's), puts it away,
  draws it by the right, at the neck throughout.
- `tools\bodytest.cpp` (234 checks; 216 before build 2): the Javelin's row with its launcher checks (the file's head; since 2026-12-09 a
  real rest's, no side asked of it: 10.1): every rest with its middle over its support (`OverSupport`: the outline seen from above of its
  hull points within 1.125 mm of the ground, loose's 1 mm skin and one substep's fall), what it rests on counted (`RestKind`); b1 near
  upright, upside down leaning onto its left side (3.47 and 2.29 s, its middle 86 mm inside); b2 on its right side it stays (2.62 s, 34 mm),
  on its left it goes over its top to upside down leaning left (2.96 s); b3 195 ways, all upside down leaning onto its left side within
  4 s (the least 85.6 mm inside); b4 200 throws, each kind counted (10.1), all within 7 s (the latest 6.64 s), none moved once at rest, the
  least 14.6 mm inside, 1 on an end (on its nose, 17.2 mm inside), 6.8 us a frame; b6 64 points and `trueRest`, its bottom 8.5 cm wide; b10
  dropped on its nose and its rear end it falls over to upside down leaning left (3.56 s, 3.60 s); its mesh at most 8.1 mm into the ground at
  rest (the CLU's face, 1 throw; 4.0 mm at most otherwise). Every other row's lines as they were, word for word (compared with the lane's
  bodytest before 2026-12-09, timing aside).
- `tools\loosetest.cpp` (200): its lines as main's, word for word (the contacts' cap per body: 48 for a gun's 22 points, 128 above).
- `tools\grasptest.cpp` (681 checks; 655 before build 2): 87 the hand-over (either grip alone a full hold; held 2 s; both let go: it falls;
  the other's trigger squeezed at the hand-over fires only once it has been under 0.4, unread never; the other not seen: it falls; handed
  back; handgrips false: the front held alone as before); 88 round 15 (test 15) two rounds, every event within 2 frames, the trigger of
  the hand that holds it firing it; 25 the scripts' steps (15's places and times); each mirrored, every frame by the states' rules (a
  hand-over: held by that hand's own grip, the other let go, nothing else).
- `tools\firstholdtest.cpp` (14; 13 before): g4 the held Javelin's 122 x 136 x 294 shape asked for with `always` and no firsthold line: back
  in 0.06 ms with it pending, there 26 ms later on its own thread, its middle inside.
- `tools\shapemaketest.cpp` (119): the Javelin's recipe (its draw, its 5 mm cell, its grid against javelin.h's mesh), every recipe's cell
  passed to gunshape.exe and its voxels within the budget (32 million: the FIM-92's 26.1 the most); "all" makes it the runtime's way
  (byte for byte the study's).
- `tools\aks74uattachtest.cpp` a9 reads hands.cpp's ask for a held gun's attachments with build 2's guard (only for a body of a gun's 22
  points: the Javelin's 64 are never merged).
- `tools\m320alonetest.cpp` (22): a1 the rest table and palettes, a2 the mesh at rest (the bore's rings, the muzzle and breech, the round,
  the leaf sight, the stand-ins; a FAIL on a posed palette), a3 the sources (the row, the word, the part, no writer, the row's body guard;
  skipped on a tree without it), a4 its name, its own recoil row and the underbarrel's by name, its body. `--rest <folder>` writes the dumps'
  palettes at rest.
- `tools\m224carrytest.cpp` (16): m224-carry.md.
- `tools\scantest.cpp`: FindJavelin among the scans (s2); since 2026-12-09 FindJavelinHolders the sixth; since the review of 2026-12-09
  FindJavelinRoute the seventh, a scan with no walk (its first line the guard, its guarded reads followed by Foreground, nothing logged,
  locked or written before it) (10 checks; 9 before).
- `tools\knifestriketest.cpp` S1 holds xr_runtime.cpp's knife strike lines word for word: the aim block's note for the tube's rule (8.3)
  asks hands' two answers again after them, leaving those lines as they were.
- `tools\shapemaketest.cpp`: the M320's recipe (T, R; its "all" makes it from the dump the runtime's way).
- `tools\recoiltest.cpp`: 17 and 20 with the two M320 rows (each its own name; the one under the M416 shares the standalone's numbers, its
  recording as before).
- `tools\recoilruntest.cpp` 12e and 12f: recoil.txt's `gun M320 0` (by the name, the blueprint's last part or the whole blueprint) scales
  the M320 under the M416 as before the standalone's row, and the standalone's with it; `gun M320 (under the M416)` sets the underbarrel's
  alone, `gun m320alone` the standalone's alone; the shipped file scales neither.

## 10. Build 2 of the Javelin lane (lane-javelin-1209, 2026-12-09): its body, its shape, free hands for it

Built outside the game on the same branch after build 1; **none of it run in the game**, and `javelinbyhand` still off by default (8.9).
Everything below is measured offline; what only the game shows is R-5's (8.8).

### 10.1 Its loose body (by the physics alone since 2026-12-09)

- **A launcher's own hull.** `bodyfit::kMostHullLauncher` 64 points (a gun's stay 22, `kMostHull`); gunbodyfit's row for it asks for 64
  (`most`) and `trueRest` (build 2's `touchDamp` 3.0 and `tipUpright` 1 till 2026-12-09: below); gunbodies.h's "javelin" row (`kHeavy`,
  the rest from point 39), its hull box (-0.166 -0.361 -0.480)..(0.340 0.218 0.886), the mesh's own to the 0.1 mm. `gunbodyfit --check`
  passes within 1 mm.
- **loose.cpp** (`kPoints` 64; the contacts' cap per body, 48 for a body of a gun's 22 points as before, 128 above, and the round ends'
  contact keys kept from 22, apart from the hull points' bits, a static_assert each on the 64 bits: the review's point 13) and `Spec::trueRest`
  (below). Every other body is as it was: bodytest's and loosetest's lines word for word.
- **By the physics alone (the owner, 2026-12-09 about 12:55, after the pictures of build 2's two rests: "It should fall however the physics
  allow it to fall..").** Build 2 gave it two rules of its own, both taken out (loose.h, loose.cpp, gunbodyfit, gunbodies.h; no other body
  had either): `tipUpright`, which turned it off an end, from top up onto its right side and from its left side over its top, and
  `touchDamp` 3, its whole turn damped 3 a second whenever any of its points was within 1 mm of the ground. That one was no energy lost in
  a contact: a drag on its turn whatever its load and whether anything slid. It slowed gravity's own topples (b1's drop rolled 2 degrees:
  tipping on an edge at 40 to 50 degrees it turned at 0.7 rad/s with it, 1.6 without), so where it ended changed (that drop stopped on its
  right side with it, rolled on over its top without it), and with it (and the tips out) one of b4's throws came to rest with its middle
  only 0.5 mm inside its support. What slows it now is its contacts alone, as every body's: no bounce below 0.5 m/s, Coulomb friction,
  and the air. A rolling resistance at its hull's contacts (the ground's bumps times the load, as a round end's) was tried and left out:
  it held it off its support and awake in 1 to 11 of 200 throws. `Spec::trueRest` (its alone): no tip ever turns it (`TipPropped`), and
  the sleep rule
  (still for 0.3 s on three points or more, under 4 cm/s and 0.35 rad/s, then held still: every body's, kept) puts it to rest only where
  its middle is over its support (`OverSupport`: the outline seen from above of its hull points touching the ground, at least three not in
  a line, the middle inside it), never on an edge or a point (where another body may sleep after 1 s still), never balanced at the start
  of a fall. The speed the sleep takes away is one its next contact would take anyway; it never holds it where gravity would move it.
- **How it lies now** (bodytest on level dirt). b4's 200 throws: 131 upside down leaning onto its left side (on the tube's top, the CLU's
  top edge and its rear end, turned 146 degrees about its length, its middle 85 mm inside its support), 45 on its right side with the CLU
  up (85 degrees, 34 mm), 16 upside down leaning onto its right side (141 degrees, 36 mm), 6 top up leaning onto its right side (28
  degrees: on its right grip's foot, its front's underside and its rear cap's rim, 43 mm), 1 on its left side, the CLU's face (-84
  degrees, 14.6 mm), 1 on its nose (the tube's front rim and the front edge under it, 17.2 mm: the one on an end, its middle over it).
  b1's two drops near upright and all 195 of b3's: upside down leaning onto its left side (86 mm); b2 on its right side it stays, on its
  left it goes over its top to upside down leaning left; b10 on its nose or its rear end it falls over to upside down leaning left (3.56 s,
  3.60 s). Every rest with its middle at least 14.6 mm inside its support (bodytest's `OverSupport` at 1.125 mm: loose's 1 mm skin and
  one substep's fall, the points it rests on seen where it's drawn). At rest within 3.7 s in b1 to b3 and b10; b4's in 0-1 s 0, 1-2 s
  36, 2-3 s 77, 3-4 s 46, 4-5 s 31, 5-6 s 7, 6-7 s 3 (the latest 6.64 s: rocking slowly on two of its points, under 0.15 m/s and 1.2
  rad/s, until a third takes it); never moved once at rest (0.000 mm, none woke). Its hull at most 0.5 mm into the ground (loose's
  slop); its mesh 0.9 mm upside down leaning left, 0.5 on its right side, 4.0 upside down leaning right, 2.5 on its nose, 8.1 mm on the
  CLU's face (that face's lower front corner, 1.7 mm past the hull's points there, with the body tilted 11 degrees along it: under
  bodytest's 1 cm, the 64 points' limit). 6.8 us a frame while it moves.
- **The pictures (the review's point 14: for the owner before build 2 merges).** Made again on 2026-12-09 in `build\javelin_rests_physics\`
  of this worktree, one for each kind of rest bodytest's drops and throws come to, each of four views (its side, its other side, from
  behind along it, from above at a slant), the ground drawn, the CLU and the grips tan, the tube grey, the hull points it rests on red with
  the outline they make on the ground, its middle blue with its plumb line to the ground (inside the red outline: it rests):
  `javelin_rest_1_upside_down_leaning_left.png` (b1's drop), `javelin_rest_2_right_side_clu_up.png` (b2's drop on its right side),
  `javelin_rest_3_top_up_leaning_right.png` (throw 16), `javelin_rest_4_upside_down_leaning_right.png` (throw 47),
  `javelin_rest_5_left_side_clu_face.png` (throw 92), `javelin_rest_6_on_its_nose.png` (throw 162). Made from its own mesh
  (build\mesh_22698_72_*) posed as loose.cpp leaves it, by a scratch tool kept beside them (`build\javelin_rests_physics\tool\restpics.cpp`
  with its `build.bat`, built with the lane's src/loose.cpp; not in the tree: `restpics <folder with mesh_22698_72_*> <out folder>`; the
  same drops and throws as bodytest's). Build 2's pictures (`build\javelin_rests\`, its two kinds of rest) show the rules taken out.

### 10.2 Its collision shape

- shaperecipes.h's "javelin" row: its draw 22698/72, one bone, its grid 122 x 136 x 294, **5 mm cells** (`Recipe::cell`, every other
  recipe 3 mm as before, byte for byte: shapemaketest "all"). At 3 mm it would be 202 x 227 x 489, 44.8 MB, and 1.74 GB of memory to make;
  at 5 mm 9.8 MB, 516 MB and 8.9 s here, 1.1 mm off its mesh on average, 2.9 mm at the 95th percentile. shapemake passes the cell to
  gunshape.exe (`CellArgument`); gunshape.exe's solid voxels are 0.6 of a cell above 3.5 mm (3 mm shapes as before).
- Made on each player's PC at its first hold from the game's own mesh (shapemake.h, on its own thread), byte for byte the study's.
- Read at a hold on a thread of its own always (`gunshape::UseSoon`'s `always`: the review's point 15; 8.6).

### 10.3 Free hands for it

- **The profile**: gunprofile.h's `Profile::handgrips` (the held Javelin's row with its body: anchor[0] the game's own left palm on the left
  grip, support[1] its right palm on the right grip); free hands wake with it; every other profile's false.
- **The hand-over** (grasp.h `Frame::handgrips`, `Result::handedOver`): either grip alone a full hold; the trigger latch at the hand-over
  (the review's point 10); the line "Free hands: the X hand let go of the Javelin's grip: the Y hand holds it alone by its own grip, its
  trigger fires it (once let off)".
- **Each glove on its own grip**: the left as the trigger hand through `LeftOnPistol` (the game's own left glove at rest on the left grip,
  `skin::LauncherLeftGrip`, till learned free), the right as the support through `RightGlove` (`skin::RigRestRight`, flipped to the left's
  layout and back so the controller's fingers bend it as every hold), never mirrored across x 0 (27 cm off: its grips mirror across x
  0.1375).
- **No attachments merged** into its hull (hands.cpp: only for a body of a gun's 22 points): the merges keep 22.
- **The holster**: holster.h's launcher rule as it is (the left shoulder; behind the neck while a slot-1 gun has it), drawn by either hand
  (holstertest KG7k); skin.cpp's opt-in rows' rule lets its palms be measured before its eye (its eye is never used: `OptInRowsOneEach`).
- **Round 15** (`test 15`, src/freetest.h; grasptest 88): the film's round for it (8.8).

### 10.4 Not built

- Its drop on the plaza's real ground (slopes, rubble, stairs) is loose's ray casts, never run with it: R-5 films it. On a slope or a
  step it rests too only with its middle over what it touches; one caught still off its support stays awake (and costs its step, about
  7 us a frame) till it falls or is taken, never put to rest there.
- The first draw by the left (R2's palms, 8.9's precondition), the CLU picture (built 2026-12-11: section 11), the reload by hand (section 2).
- The design's 6.3 (c), the left's place in a switch's first frames by its own grip, isn't built: the block it names (hands.cpp, "The other
  pose at the same grip point": the launcher pose's place while the M416 is in the left) never meets the Javelin on Guillotine, whose kit has
  no M416. A switch from a held gun (the M4A1, the 870) into the left hand is placed by the gun before's grip until free hands' profile is
  the Javelin's (its first frame or frames), as every held gun's switch is; it can show only once a draw lands in the left (R2's palms).
- The lines "let go of the Javelin's pistol grip: it falls" and "picked the Javelin up ...: by its pistol grip" say "pistol grip" for its own
  grip (the old lines' words, kept for every gun).

## 11. The CLU's own picture (lane-cluscope-1211, 2026-12-11)

After his plaza run of 2026-12-09 the owner held the Javelin and found its CLU "not even usable": held, the game never shows its zoomed
CLU view, so the eyepiece showed nothing. This build gives the eyepiece the second renderer's own picture, as every magnified scope has
(the owner's rule of 2026-11-05), and makes 8.3's choice of the aim line live. Behind `javelinbyhand` (off by default till filmed: 8.9);
with `javelinbyhand 0`, and for every other gun, nothing changes. **Nothing here has run in the game.**

### 11.1 What was built

- **The lens** (skin.cpp's DrawHeldPart): in a hand, the Javelin's glass draw (72/0: both its lenses; the objective, at the CLU's far end,
  is behind its body from an eye at the eyepiece) is drawn as a lens, as a held scope's glass is (ScopeLens, scopezoom::Begin). The lens
  lies along the CLU's line: javelin.h's `CluFrame` (its axes the rows of `gunprofile::SightsTurn(kCluUp, kCluRight)`, so its z is the
  line through both lenses' middles; its origin the eyepiece's middle) put on the frame's bone, at power **1.43**, with the mod's plain
  marks (11.2). The second renderer (scopeview.cpp) draws along that line, one at a time as ever. While it has no picture for an eye
  (`scopeview 0`, its first two dispatches of a raise, the frame-rate guard with `scopegov 1`, a crowded frame memory) the lens magnifies
  the eye's own picture instead and the body and its depth pass are drawn with a window where the line goes (ScopeWindow, DrawWithWindow,
  as a held scope's body), then its copies and shells as its draw has them.
- **A lens under 1.5 that magnifies all the same** (scopezoom.h's `Lens::magnified`, `scopeview::NoteLens`'s last word,
  `scopegov::Seen::magnified`): every rule that took "magnified" as "a power over 1.5" (scopezoom's own picture, scopeview's eye rule and
  `LensLookedLocked`, scopegov's `StepView` on and faint) takes the word too. Only the CLU sets it; every other lens's rules are as they
  were (false by default; scopegovtest G14). The shader's dark rim and vignette start at 1.2 (`lensaxes::kReflexBelow`), so the CLU has
  them as any scope.
- **The aim line, live** (javelin.h's `kCluPicture` is gone). The row keeps the tube's line (`kUp` -14.93, `kRight` 0.025, `kSights` its
  front opening's middle); skin.cpp's `HeldUp`, `RowRight` and `RowSights` give the CLU's instead (`kCluUp` -0.66, `kCluRight` 0.50,
  `kCluSights`) while `javelin::CluOn` holds, so hands.cpp turns the launcher to look along the aim through its CLU, and the game's look,
  and so its lock, go along the line through the picture's middle. Switching turns the launcher 14.27 degrees about the hand's grip: with
  the picture on, its tube points 14.27 degrees above the aim (the game's own model: section 1).
- **The rule** (`javelin::CluOn`, skin.cpp's `CluPictureOn`): `javelinbyhand` on, `cluscope` not 0, `scopepower` over 1 (`scopepower 0`
  turns every held sight's lens off, this one too).
- **weapon.txt `cluscope`**: with no line, or `cluscope 1`, on whenever `javelinbyhand` is; `cluscope 0` off, the aim the tube's exactly as
  before. Read live where it stands alone (`weaponwords::WordAt`, after `javelinlockwatch` in the reader's chain).
- **The lines** (`build\bf3vr.log`): "Javelin: its CLU with its own picture while it's held with javelinbyhand, its aim the CLU's line
  (weapon.txt cluscope 1 | no cluscope line)" or "Javelin: its CLU without its own picture, its aim the tube's line as before (weapon.txt
  cluscope 0)" when the word changes; "Javelin: its CLU picture on: its eyepiece shows the world along the CLU's line, magnified 1.43 as the
  game's own Javelin view (field of view 40 of 55), a centre cross and the seek box's corners (5 degrees); the aim and its lock along the
  CLU's line (weapon.txt cluscope 0: off)" as it starts in the hands; "Javelin: its CLU picture off (out of the hands | weapon.txt cluscope 0
  | javelinbyhand 0 | weapon.txt scopepower 0: no lens on any sight)[: the aim and its lock along the tube's line, as before]" half a second
  after it stops; once, at the first lens, "Scope: the Javelin CLU's plain marks made: a centre cross and the seek box's corners (5 degrees
  off its line), reaching 0.0890". The scope view's own lines as for any scope ("Scope view: on: the lens N pixels across, M off its line,
  power 1.43, eye E", "Scope view: off", and its once-a-second cost line).

### 11.2 Where every number came from

| What | Value | From |
| --- | --- | --- |
| Its power | **1.43**: tan(27.5) / tan(20) = 1.4302 (`kCluPower`) | bp: FGM148_SP's AimingController `Aim_NoAssist_AT` zooms to its ZoomLevel `DefaultATSights`, FieldOfView 40, AllowFieldOfViewScaling False, no modifiers; the unzoomed view its RenderFov 55. The rule every scope's power follows: the ACOG's `4_0xZoom` 17.2 gives 3.44, the Mk11's `8_0xZoom` 8.7 6.84, the M98B's `12_0xZoom` 5.8 10.28 (javelintest j11 holds the rule to the powers the mod draws them at: acog.h's, skin.cpp's rows and its scope default, m98brows.h's; the 40 itself only against `build\gamedata\DefaultATSights.txt`, the public dump's zoom level copied flat as g3a3sighttest's are, skipped without it: no copy is here) |
| Not 4.9 | Section 1's "its 4.9x view" was tan(27.5) / tan(6), from **ZoomRenderFov 12**: the first-person weapon pass's field of view while zoomed (the zoomed CLU model filling the view), not the world's (m98brows.h has the M98B's marks at ZoomRenderFov 15 and its world at 5.8) | bp |
| The glass | the eyepiece's ring: middle (0.1338, -0.1069, 0.4995) on the frame, 1.98 cm round: the middle and radius of the ring of 8 vertices in the glass draw 72/0 (`kEyepiece`, `kEyepieceRadius`) | mesh (`fgm148_sp_1p_mesh`; javelintest j1 holds it within 0.3 mm) |
| Its line | 0.66 degrees above the frame's z, 0.50 right of it: the line through the eyepiece's and the objective's ring middles (`kCluUp`, `kCluRight`); the lens's z that line within 0.001 degrees, put on the aim by the hands' turn (`CluFrame`) | mesh (j1, j11) |
| The game's own reticle | the zoomed CLU model's material FGM148_HUD, a shader graph with no texture parameter, on a plane drawn with 30 indices at 7680. **Not taken**: no picture to bake as the other scopes' marks are (scopemarks.h) | mesh (`fgm148_scopezoom_1p_mesh`), bp |
| The seek box's corners | tan(5 degrees) = 0.0875 of slope off the line: the lock's AcceptanceAngle 5 (LockingControllerData) | bp (javelin.h's header) |
| The marks | clumarks.h, the mod's own: a cross from 4 to 28 mrad off the middle, the corners' arms 22 mrad; each line a light middle 1.0 mrad across (1.5 in the picture's linear light: 0.3 drawn five times, as the lens draws every mark) with a dark edge of 0.5 mrad each side; in the world's slope, as every scope's marks | choice |
| Their map | 512 x 512 RGBA8 and its 9 smaller levels (each the mean of the one before), reaching 0.089 of slope (the lens shader's layout: u = 0.5 + x k, v = 0.5 - y k, k = 0.5 / (0.089 x 1.02)); made once on the CPU, an immutable texture (scopezoom.cpp's `CluMap`), at the first frame they're waiting, wherever their map stands among the sights' (`clumarks::WantedNow`: a sight still waiting for the game's sheet never holds them back) | j11 |
| The lock's state | **none drawn**: its fields aren't measured (`kLockFieldsMeasured` false; 8.7's M1 sets them); the game's own tracking and locked tones tell it | 8.5, 8.7 |

### 11.3 Not measured

- **Its cost.** The second renderer is about 1.8 ms with the ACOG (measured in the game); the CLU's is never run. At 1.43 its picture is
  the widest any scope asks for (fitted to the lens up to a slope of 0.45: about 17.5 degrees of the world each side, the ACOG's 7.5), so
  more of the plaza goes into it: it may cost more. Its pixels are the same (`scopeview`'s size, 720 by default), one renderer at a time.
  The marks: a 512 x 512 map and its levels (about 1.4 MB), made once at the first lens, nothing after.
- **That the game keeps its lock along the CLU's line** once the look is written along it. 8.3 built and the owner's run proved the lock
  with the look along the tube's line; along the CLU's it is the same write of the look, 14.27 degrees lower on the launcher.
- **That AcceptanceAngle is the angle off the line** (the seek box's half-width). If it is the whole cone's, the corners belong at 2.5
  degrees: the box is a guide, nothing reads it.
- **How the marks look**: their light (1.5) and widths are chosen, never seen in the headset.
- **The missile's way out of the tube**: it leaves along the look plus its data's 6.8 degrees, so with the picture on it leaves the tube's
  mouth about 7.5 degrees below the tube's axis (section 1's "Held": 8 before 2026-12-09), then homes on what it locked.
- **The zoomed eye** (`kEyeMeasured` false) isn't needed for the picture (the lens works from wherever the eye is). An eye nearer than about 1.5 cm to the eyepiece at a raise gets the magnified eye's own picture,
  not its own (scopegov's size cap, 1.35 of slope: 1.98 / 1.35 = 1.47 cm); 2 cm back (the eyecup's rim, `kEyecupBack` 0.48) is clear of it.
- **The lock's words** ("the tube N degrees right of where the head looks, past the aim's limit") say "the tube" for the aim line, which is
  the CLU's while the picture is on.
- **The objective**: the same glass draw, so it is drawn as the lens too; from in front of the launcher it shows nothing (the lens shows
  nothing seen from its far side), where the game drew its glass.

### 11.4 The film runbook (the main session, nobody in the headset, only while the owner isn't playing)

- **Before.** The game closed; the lane's DLL installed in `build\` (the one it replaces kept as `bf3vr.HHMM.dll`); the owner's live save,
  weapon.txt and pickups.txt backed up (8.8 R-0); `build\saves\og_PassageDoorSave_2026-12-09` (the plaza checkpoint of 2026-12-09) put in as
  the live save. weapon.txt: `javelinbyhand 1` and `javelinlock 1` (his file has both), **no `cluscope` line**, `standin 1 0 0`,
  `forceheadless 1`, god mode on; `scopeview` as it is (never 0). Launch through Steam (PLAY CAMPAIGN) and resume.
- **The take** as 8.8 R-1 and R-2 (`xhold 2` at the dead Javelin team, `pickpress launcher`). Expect "Javelin: its CLU picture on: ..." as
  it comes into the hands, and once "Scope: the Javelin CLU's plain marks made: ..., reaching 0.0890".
- **The eye at the eyepiece**, 2.5 cm behind its glass on the CLU's line: `build\guntools\aligneye.ps1 -EyeX 0.134 -Y -0.107 -Z 0.475
  -Start 0.03,0.13,0.31` (its start from javelin.h's stand-in right palm, worked out here and never run; a palm learned in play moves it a
  few cm, and the tool's four rounds move the hold by the log's "Held gun: the eye on the gun in hand" line). Expect "Scope view: on: the
  lens N pixels across, M off its line, power 1.43, eye E". Then `burstnow 1 1`, alone. **Film**: the eyepiece holds the plaza at 1.43 (a
  T-90 in it about 1.4 times as big as just beside the CLU), the light cross in its middle with its dark edges, the four corners; the
  CLU's body whole round it (no window: the picture is the second renderer's).
- **The lock along the CLU's line.** The soldier turned onto a T-90 (`walk.ps1 -Yaw y -Seconds 0`, as 8.8's M1), the stand-in's line as
  aligned: 8.4's lock lines and the game's own tracking and locked tones (M2's capture). A launch headless needs the look 45 degrees down
  or more (`inputrules::FilmPullHeldOff`, as in 8.8): only a T-90 that far below, aligned again with `-Pitch -45`; then held 3 s and
  `filmtrigger 0.15 1 1`: "Javelin: a round gone from slot 5 (0 left in it, the game's own count): its kick and buzz", "Javelin: launched
  (the game's own Javelin, slot 5: its count 1 -> 0, N s after the last press; ...)" and the hit, `burstnow 8 4` from the press for its way
  out of the tube (11.3); then `filmtrigger 0`. Otherwise the launch is the owner's.
- **Live off and on.** `cluscope 0` written: "Javelin: its CLU without its own picture, its aim the tube's line as before (weapon.txt
  cluscope 0)" at the read, "Scope view: off", and half a second later "Javelin: its CLU picture off (weapon.txt cluscope 0): the aim and
  its lock along the tube's line, as before"; `burstnow 1 1`: the launcher turned 14.27 degrees nose down in the hands, the eyepiece the
  game's glass again. The line taken out: "Javelin: its CLU with its own picture while it's held with javelinbyhand, its aim the CLU's line
  (no cluscope line)", then "Javelin: its CLU picture on: ...".
- **Its cost.** Through all of it, the scope view's once-a-second line ("Scope view: N dispatches, X ms each on the client thread; M drawn,
  Y ms each on the render thread; ...") with the picture on, against the ACOG's (about 1.8 ms), and the "Frame timing" lines at 72.
- **After.** The stand-in's and the tool's lines out, the owner's live save and files put back (8.8 R-7).

### 11.5 What the owner checks in the headset

1. Take the Javelin and look through its sight's eyepiece: the plaza a little bigger in it (1.43 times), a light cross in the middle and
   four corners round it.
2. Put the cross on a tank and hold it there: the game's tracking tone, then its locked tone; fire, and it hits.
3. Say whether the picture is the right size, sharp enough, and the cross easy to see by day and by night.
4. If anything about it is wrong, `cluscope 0` in weapon.txt puts the Javelin back as it was (aim with the tube).

### 11.6 Tests

- javelintest j11 (11 checks, 1 skipped): the power from the data's 40 and 55; the 40 against `build\gamedata\DefaultATSights.txt` (skipped
  without it); the same rule against the powers the mod draws the ACOG, the Mk11 and the M98B at (acog.h, skin.cpp's rows and its scope
  default, m98brows.h; the ACOG's 17.2 g3a3sights.h's, which g3a3sighttest holds to the game's data); `CluOn`'s rule; `CluFrame`
  against `SightsTurn` and the lenses' line, put on the aim; the marks' map (a clear middle, the cross's light arms and dark edges, the
  corners at 5 degrees, nothing past them, symmetric) and its levels; the lens shader's layout word for word; skin.cpp's word, the live
  line, the lens and window, the lines; the marks wanted whenever they're waiting (`clumarks::WantedNow` on maps standing either way
  round a sight waiting for the sheet, made, failed; OnFrame takes it); no `kCluPicture` left. j1's choice check rewritten for the live
  line (the row the tube's). 91 checks, 2 skipped (section 6's mesh dumps, the zoom level's dump); 97 with the mesh dumps, 98 with both.
- scopegovtest G14 (4 checks): the CLU's lens (1.43 with the word) on at the second dispatch, kept on, off as a magnified sight's; without
  the word never on; the word false by default; scopeview.cpp and scopezoom.cpp take it word for word. 36 checks.
- Every other `build\*test.exe` (but xrtest and playtest) as before.

### 11.7 The review of 6c9b111 (2026-12-11): two minor findings, both put right

1. **The CLU's marks held back.** scopezoom.cpp's OnFrame made only the first map waiting. A sight's marks wait for the game's sheet
   of markings (never failed while it isn't there, tried again each frame), so with the sheet never captured and such a sight's lens
   drawn first in a session (the SCAR-H's ACOG in Guillotine's kit), the CLU's map stood behind it for good: no cross and no corners in
   the CLU, though they need no sheet. Now `clumarks::WantedNow`: the CLU's marks whenever they're waiting, wherever their map stands;
   the other sights' the first waiting, as before the CLU (and no longer a frame later when the CLU's map came first). j11 holds both.
2. **j11's "same rule" proved nothing.** It compared numbers typed into the test with numbers typed into the test. It now holds the
   rule to the powers the mod draws the other scopes at: acog.h's 3.44 (skin.cpp's ACOG row's and its scope default too) from
   g3a3sights.h's 17.2 (g3a3sighttest holds that to the game's data), the Mk11's row's 6.84 from its 8.7 (no constant of it in the
   source), m98brows.h's 10.28 (its row's) from its 5.8. The Javelin's 40 comes from the public dump, and no copy of its zoom level is
   here: j11 checks it against `build\gamedata\DefaultATSights.txt` (the zoom level's file, copied flat as g3a3sighttest's are) once
   it is put there, and skips it till then.

### 11.8 Filmed, tried, and on for everyone (2026-12-11, 0.1.24)

- **The film** (the owner away, his own SAMSITESAVE checkpoint, the stand-in and `forceheadless 1`): the Javelin taken at 2.3 m with
  `xhold 2`, `pickpress launcher`, then 11.4's aligneye run (its final stand-in `0.039 0.140 0.303`): "Scope view: on: the lens 1459
  pixels across, 14 off its line, power 1.43, eye 1". Through the eyepiece the plaza magnified, the centre cross and the seek box's
  four corners plain against the night. Its cost: 0.35 ms a frame on the client thread and about 0.9 ms on the render thread (the
  ACOG's 1.8), the frame 13.9 ms, 72 a second. `cluscope 0` took the picture away live ("Scope view: off", "its CLU picture off
  (weapon.txt cluscope 0): the aim and its lock along the tube's line, as before") and its line taken out put it back. From 19:45 to
  21:03 no "the lock withheld" line: the lock given along the CLU's line all through.
- **The lock and launch stay the owner's** (section 7.5's rule, and 11.4): a headless run can't show a lock. With
  `kLockFieldsMeasured` false nothing in the log says "locked"; only a launch does (FireOnlyWhenLockedOn), and the film's pull is held
  off unless the look is 45 degrees down. The stand-in's yaw turns the hand and the aim, not the picture shown (that one re-based at
  each stand-in start), so a sweep across the plaza from the roof needs the stick's turn, which headless has none of.
- **The owner's try** (23:35, the Steam Frame, his own weapon.txt with `javelinbyhand 1`): taken with the right grip at 23:36:01, its
  CLU picture on at once, the scope view on and off with each raise of the eyepiece to the eye (the lens 163 to 2493 pixels across;
  "an eyepiece pressed close" once), Fire at 23:36:17 with the lock given 7.0 s, "a round gone from slot 5": locked, as it fires only
  locked. The owner: "It hit".
- **On by default since 0.1.24** (`javelin::kByHandByDefault`): no `javelinbyhand` line holds it in the hands, its lock with no zoom
  as javelinbyhand, its CLU's picture as before (`cluscope`). `javelinbyhand 0` gives the game's own Javelin back; `cluscope 0` the
  sight without its picture, the aim along the tube. skin.cpp's read and its start take the default; weapon.txt gone, the three words
  go back to it with the others. javelintest j12 holds the default and where it's read.
- Not tried in the headset yet: the plaza's second and third T-90s, the Javelin in the left hand (free hands' tests hold it), and the
  first lines a player's log gets with no line (none: the default said only when a line changes it, as every word's).
