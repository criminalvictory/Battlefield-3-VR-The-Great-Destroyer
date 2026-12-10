# The M224 mortar carried (Operation Guillotine's start)

Lane guilllaunch, 2026-12-02, from main d1aa118, brought up to main 96ba2a3 the same day (the SCAR-H as a held gun, `scarh`, off by default).
**Since 2026-12-03 (section 8): the carry is the player's own tracked hands with the mortar drawn IN them, on by default** (weapon.txt
`emptygear` and `gearcarry`, both on with no line): the right hand carries it as the game's own right hand holds it, the left takes its tube by
its grip; never the game's carry arms flat at the view, never hidden. Section 7 (2026-12-02 night, lane-next-1202) gave the player's own hands
with the mortar not drawn; the owner played that on 2026-12-03 ("the mortar disappears while I'm running through the field") and liked the grip's
set-down ("pressing grip to sort of put the mortar down ... That's good"). Sections 1-6 are the lane guilllaunch study as it was written, the rows
below marked where 7 and 8 changed them.

Read from the game's own files and the mod's code: **nothing here has run in the game.** No behaviour of the mod changes for it: the mortar
stays the game's own, its carry arms as the game draws them, and this note and `tools/m224carrytest.cpp` hold the rules that keep it so. The
Javelin and the standalone M320 are in [javelin.md](javelin.md).

## 1. What the game does [data: Venice-EBX `Levels/SP_Bank`, `Weapons/Gadgets/M224/M224_SPOnly`]

- **The kit.** `Intro_SCM.txt:42`: `Levels/SP_Bank/StartKitMortar`, RemoveAllExistingWeapons: slot 0 the M224 (`U_M224_SP`:
  `Weapons/Gadgets/M224/M224_SPOnly`), nothing else: no slot 1, no grenade, no knife.
- **The restriction.** InputRestriction `3A43`: no fire, zoom, jump, stance change, reload, prone, melee, grenade, weapon change. Walking,
  looking and the interact key stay.
- **The weapon.** `wcMortarStrike`, AnimBaseSet `wabsBag` (the carried kits' set: its own carry, crawl and sprint clips), no zoom (ZoomRenderFov 10,
  Aim_Default_NoZoom), one bomb and one spare; its "fire" would place the deployed mortar 1.5 m in front 1.3 s later (VehicleDeployWeaponData:
  DeployAreaRadius 0.5, ground flatness 0.9), never fired by the player here (the restriction).
- **Its mesh** [mesh, `gamesounds --mesh weapons/gadgets/m224/m224_sponly_1p_mesh`]: the body 13155/0 on seven skeleton bones
  `[2, 17, 1, 19, 18, 6, 5]` (the tube and baseplate, its two legs, the sight, the collar, two small levers), its bomb 696/13155 on bone 9
  (60 mm across, 23 cm long), the depth pass 13851/13851. No held row has its body: it is a gun the hands don't know.
- **The set-up prompt.** `Intro_LOG.txt:790`: `ID_H_INT_SP_BANK_MOUNT_MORTAR`, a `GameInteractionEntityData`: EIAInteract (35), HoldToInteractTime
  0 (a press), UseWithinRadius 2.0 m, UseWithinAngle 360, IET_None, MaxUses 1, enabled when the squad arrives.
- **The scene.** It starts `DeployMortar` with the player an actor (every input off): at 9.25 s the shot's sound, at **11 s the kit
  `UsHumanSpSoldier_SP_Bank`** (slot 0 the SCAR-H with its ACOG, slot 1 the 870 with its laser, 6 the M67s, 7 the knife), at 12 s Campo's
  illumination round. Then the climb-over prompt (EIAInteract) and its scene.

## 2. What the mod does with it (each rule, read in the code; c1-c6 hold them)

| Part | What it does with the mortar kit | Where |
| --- | --- | --- |
| Drawing | No held row. **With `emptygear 1` (section 7)**: the player's own hands at the controllers (empty hands, carried gear) and the mortar's three draws left out; without it (the default till section 7's check passes), the arms the game's own, drawn where the game draws them (the head's view: the carry arms move with the head) | skin.cpp `DrawArms` with empty hands, `GearPart` (c5, c7) |
| Free hands | Asleep (no held gun drawn by the mod: the line says "no gun drawn lately"): nothing is taken, dropped or put away; the right hand counts as the game's gun's | hands.cpp (c5) |
| Holsters | Off while free hands sleep; and the mortar is gear (its row's kind none): no holster, no place, in any slot | holster.h `KitRole`, `PlacesOf` (c2) |
| Its row | kind none: no recoil, no kick, no body, no shape; bulletspeed never writes it (no bullet's kind) | recoilguns.h, bulletspeed.h (c1) |
| Its count | no hidden round (no magazine of the hands'): the game's count, untouched | ammo.cpp `HeldByHand` |
| The prompt | a hand's: the interact key, a press, 2 m. With free hands asleep, a click of either hand answers it while it shows (`usereach 0`, the default; by reach and a quarter second's hold with `usereach 1`): the left's, and since 2026-12-09 the carrier's too (the mortar rigid in that hand, its grip never read by the carry, so a click never drops it: hands.cpp's `UseGearHand`; the owner's four right clicks there that day were "its hand holds something"); Y (the game's E) too. Letting go of the tube alone is no click (a squeeze held from before and moved by the body is the body's: [door-click.md](door-click.md) section 6). It gives no gun, so nothing has to be put down first | usepoint.h `ByHand` (c4, c4b) |
| The keys the restriction blocks | the trigger's fire, X held's R, the D-pad's and Y's weapon picks reach the game and do nothing; the stick's stance: a key the game doesn't take is pressed once more, then given up, the stance staying the game's (no "crouch inverted" after) | stance.h (c5) |
| The SCAR-H kit 11 s into the scene | a script's kit, no take: on no shoulder (`kitguns none`, the default: the game's slots, a hand puts them on one), or by slot with `kitguns holster`; the mortar before it is gear, so nothing of it carries over | holster.h `KitSwap` (c3) |
| A new life at the start | a kit of gear alone is still the level's kit: the level before's holster memo goes, as before gear was told apart | holster.h `KitCheck` (the A13 lane's) |

So: **nothing breaks with it**, and the carry was the game's own (section 7 since). The task's choice ("the game's own carry arms or a correct carry in the hands")
is the game's own carry, because a carry in the hands needs numbers only the game gives (below).

## 3. A carry in the hands: designed, not built

What it would take, from the game's own animation as the owner's rule wants:

1. The game's own carry recorded (`allrec` while walking with it, R2 below): where both palms sit on it (the tube and the baseplate or the
   bipod), and the frame bone's place at the eye (the carry pose).
2. A row of its own, opt-in, with its frame bone and those palms; the rig would then move the carry arms whole with it to the hands.
3. A **carried** kind: never dropped when a grip is let go (it is the kit, the scene needs it), never on a shoulder, no trigger, no recoil;
   both hands' controllers placing it (the right's place, the left steering the tube's angle), the set-up prompt still answered by a grip.
4. Its scene: at the prompt the mod's carry hands back to the game's (the player an actor), as at any scripted moment.

Nothing of it is needed for the mission to be played: the carry lasts from the trench to the wall (about a minute), with no input but walking.

## 4. In the game: the runbook (the Guillotine run)

**Before:** the merged DLL; nobody in the headset for R1, R2 and R4 (or R4 in the headset); the owner's save backed up; `build\weapon.txt`
at its hand-over state (no lane words are needed for the mortar), and back to it at the end (no `allrec`, `drawscan` or `usetest` lines;
`standin 0`, `forceheadless 0`).

- **Where.** A new Guillotine from the menu (`SaveBeforeIntro` is its first checkpoint, made twice: copy it as
  `build\saves\og_SaveBeforeIntro_<date>`). The interrogation film (skippable), the trench scene, then the mortar in the arms.
- **R1, look** (nobody in the headset: `forceheadless 1`, `standin 0`): `drawscan 60` with the mortar carried: its draws 13155/0 (7 bones),
  696/13155, 13851/13851, the gloves' draws; and the log's "Free hands: asleep: ..." line (copy it). Screenshots of both eyes: the carry arms and
  the mortar in front of the view, nothing of the mod's drawn elsewhere (no glove at a controller's place, no gun at a shoulder).
- **R2, record the carry** (for section 3, later): `allrec 8` while walking a few metres with it. With nobody in the headset the walk is
  `build\guntools\walk.ps1 -Yaw 0 -Seconds 4` (the stand-in faces that yaw and W is held: the mortar kit's restriction keeps walking); copy
  `reloadrec.bin` to `build\survey\M224_carry.bin`.
- **R3, the keys** (in the headset or with the stand-in): the trigger, X held, the D-pad, Y held, B, the stick down and up: nothing happens in
  the game, and after the restriction ends the stance is what the game shows (no inverted crouch: "Stance:" lines name what was given up).
- **R4, the prompt.** Walk to the wall (walk.ps1 as R2, till the log says "Use: the game targets a scripted prompt
  ID_H_INT_SP_BANK_MOUNT_MORTAR (its key's action 35: E ...)": within its 2 m). With nobody in the headset, `usetest 60` in weapon.txt (the
  stand-in on, the left controller not tracked): a test left hand, free, its grip squeezed 0.3 s after a prompt a hand uses shows, as the
  left grip's click would (usepoint.h's rule). It answers it: "Use: ... the game's own use asked (#1)" and "the game used the prompt ...", then
  the scene. Take `usetest` out after. In the headset: a click of either grip (the right's too, carrying it), and Y in another run. Copy the lines.
- **R5, the scene.** DeployMortar: the body locked to the game's camera, the head free; at 11 s the kit's SCAR-H and 870 (the log: holsters'
  "Holster: the SCAR-H ... a script's kit ... on no shoulder" lines, said once the take's window is over; no "into the right hand as at a spawn"
  flash in the middle of the scene); the illumination round at 12 s. After the scene: the SCAR-H drawn (the game's own; held by the mod only
  with weapon.txt `scarh 1`, main's since the SCAR-H's merge), it fires.
- **R6, a death at the start** (fall at the wall or reload `SaveBeforeIntro`): the mortar kit again, the same lines; nothing kept of the level
  before (no shoulder memo from Uprising).

What only the owner can say: whether the head-locked carry is acceptable for that minute, or the carry in the hands (section 3) is wanted.

## 5. Tests

`tools\m224carrytest.cpp` (16 checks; `m224carrytest [build folder]`, from the project folder or the worktree):

- c1 its row: kind none, no kick, no body, no shape; bulletspeed never writes it.
- c2 holsters: the mortar alone in slot 0 is gear (no role; the kit's level test takes it as the primary's slot), no slot has a place.
- c3 the SCAR-H kit mid-scene: on no shoulder by default, by slot with `kitguns holster`.
- c4 the prompt: a hand's (both reach rules), gives no gun; another key's or a hold never a hand's.
- c5 the sources: no held row for its mesh, the game's own arms for a gun the hands don't know, the hands asleep's two rules, stance's give-up.
- c6 its mesh (`build\gamemesh\m224_sponly_1p_mesh`, javelin.md section 6's data step; SKIP without it): its three sections, its 60 mm bomb.

## 7. The carry with the player's own hands (2026-12-02 night, lane-next-1202)

**Why.** The Guillotine run (build\handover\GUILLOTINE_RUN_2026-12-02.md, "Start, run 2", moment 4, pictures `r2_carry_*` and
`r2_afterload_m25_*`) saw the game's own first-person arms carrying the M224 at the first moment of play, locked to the view, the same pixels in
both eyes (0 px; the ground beside them 14 px), no tracked hand, no wrist: "Hands: draws placed for the left eye 0, the right eye 0". The owner's
rule of 2026-12-02 (his own tracked hands with full motion everywhere outside the game's scripted scenes, "no matter what") makes that a blocker.

**What.** With weapon.txt **`emptygear 1`** (OFF by default: unproven in the game till the check below passes; then it goes on by default, the
owner's rule asking every safe fix on), `src\emptyhands.h`'s gate, the knife's since the afternoon, takes **carried gear the hands don't know** too (`kGear`: today the
M224 mortar alone, by its blueprint's name `Weapons/Gadgets/M224/M224_SPOnly` as `ammo::NameInSlot` reads the game's slot, and its own three draws
13155/0, 696/13155, 13851/13851). With it the game's weapon and its draws seen in the last 6 frames, no gun held or drawn in the last 30 frames,
no scene and the calm after one, the Marines' gloves: both gloves the player's own at their controllers (the left's line-up, the right its mirror,
the fingers by the controller), each arm solved from its hand (the wrist bends and twists, the forearm follows, the sleeve whole to the shoulder),
a hand whose controller isn't seen folded away, **and the mortar's draws left out** (skin.cpp `GearPart`: only the player's own, its palette in the
arms' space and the first-person stencil 32; noted every frame for the gate whether or not the hands were handed). The log: `Empty hands: on: the M224
mortar carried (a weapon the hands don't know), no gun in hand: your own hands at the controllers ..., the M224 mortar not drawn rather than the
game's arms carrying it at the view (weapon.txt emptygear 1: a test, off by default till its check in the game, docs/research/m224-carry.md section
7) ...` (it said "emptyhands 1, the default" before the review of lane-next-1202, its second finding: the carry is the test word's alone), its draws
left out counted every 10 s (`the carried gear's N`), and `Hands: the M224 mortar up, no gun in hand: the rifle's handguard, pistol grip, charging
handle and shape held off ...` (with the knife up the same line names the knife).

**Held or not drawn: not drawn, and why.** The game's carry is a two-handed pose (both palms on the tube and the baseplate) on a thing with no row of
the mod's. Its recording exists (`build\survey\M224_carry.bin`, R2), but holding it in tracked hands needs a hold built from it (where each palm sits on
it, its frame bone at rest) and a rule for one rigid thing in two hands that part (which hand carries it, what the other does when it's 30 cm off):
neither is built, and drawn at either hand without them it would float off the other or swing with one wrist. Not drawn is true and never flat:
the carry is a minute of walking to the wall with no input but the use prompt. Section 3's carry in the hands is the next step, measured from that
recording and judged by the owner.

**Unchanged.** The use prompt is the left grip's (usepoint.h, c4) as before; its scene (DeployMortar, the player an actor) is the game's own arms and
mortar (`kScripted`); the SCAR-H kit given 11 s into the scene is no gear (a gun: held with `scarh 1`, else the game's own as before); a death at the
start brings the mortar kit back and the same hands. A gun the hands don't know (an opt-in row without its word) is NOT gear: hidden, it would be fired
unseen. The knife's own paths (its hand, `knifehold`) never refuse the gear. `emptygear 0` (or no line) and `emptyhands 0` keep the game's carry.

**Tests.** `emptyhandstest` G1-G6 and S5 (30 checks): the mortar told by its name and draws, the carry on with its draws hidden and the knife's not,
each refusal, 200,000 random frames (never on with a gun held or drawn, never for it without its draws seen, hidden only while on), the rifle's
sleeping mechanics held off with it and its line naming the mortar (the knife with the knife up: G5), a read missing a moment, the wiring. `m224carrytest` c7 (the carry, its scene, the SCAR-H after; 18 checks).

**The check for the next game session** (nobody in the headset; Guillotine from `build\saves\og_SaveBeforeIntro_2026-12-02d`, the mortar carry's
start; the owner's save backed up and put back; weapon.txt the hand-over lines with `forceheadless 1`, `standin 1 0 0` and **`emptygear 1`**, no
`emptyhands` line; when it passes, `emptygear` goes on by default: skin.cpp's `int emptyGear = 0;` and the file-gone reset to 1, S5 told so):
1. The log at the carry: `Empty hands: on: the M224 mortar carried ... (weapon.txt emptygear 1: a test, off by default ...)` within 1 s of
   `Bare hands: allowed`, `Hands: the M224 mortar up, no gun in hand ...`, and every 10 s `the carried gear's N` with N about 3 x 72 x 10 x 2 (its
   three draws, both eyes' passes); no `Empty hands: off` till the prompt's scene.
2. Both eyes' pictures (`burstnow 4 9`) with the head level, 25 and 50 degrees down, and with the shake file of mounted_gun.md 16.5 (40 degrees, 0.8
   a second): no mortar drawn anywhere, no carry arm at the view; with the stand-in's hand the gloves where it puts them, at depth (`tools\disparity.ps1`:
   never 0 px against the ground's 14 px); then `emptygear 0` one burst: the game's carry back, 0 px (the before picture).
3. Walk to the wall (walk.ps1 as R2, R4): `usetest 60`, the prompt answered (`Use: ... the game's own use asked`), the scene's own arms and mortar
   (`Empty hands: off: a cutscene ...`), and after it the SCAR-H the game's (or held with `scarh 1`), never hidden.
Only the owner can say whether an empty carry is right for that minute or the carry in the hands (section 3) is wanted.

## 8. The mortar carried in the hands (2026-12-03, lane-scarhmortar-1203)

**Why.** The owner played section 7's carry (main 461f153, `emptygear 1`) on 2026-12-03 about 02:15: "the mortar disappears while I'm running
through the field. I do like the idea of pressing grip to sort of put the mortar down to where they want it to be placed. That's good." His own
hands and the grip's set-down approved; a carry with nothing in the hands is not.

**The game's own carry, measured** (`tools\m224carryfit.cpp` on `build\survey\M224_carry.bin`, R2's recording: 1124 frames over 8.0 s of
walking, the mortar's body 13155/0 and the Marines' gloves 13755/15051 paired by frame; pictures of that frame, mortar and gloves posed:
`m224carryfit` gives the numbers, the rows are in `src\m224hold.h`):

| What | Measured |
| --- | --- |
| The mortar's frame | its palette's bone 0 (3362 of the body's 4889 vertices: the tube, the bracket under it, the breech's ball); the folded bipod's two legs, the sight, the collar and two levers ride it as the game moves them (bones 1-6) |
| One rigid carry | the frame on the game's right palm (bone 32) at most 0.30 mm and 0.000 degrees off one row through the whole walk; on the left palm (bone 1) 0.39 mm; the fingers on their palms 0.00 mm (only the wrists' and forearms' own bones move) |
| The RIGHT palm | on the tube's side, 35 cm ahead of the breech's ball: its middle (-0.080 -0.014 0.573) on the frame, 36.6 mm off the tube's surface, 7.7 cm from the tube's line; the fingers over the top of the tube |
| The LEFT palm | wrapped round the tube's other side and underneath, 10.7 cm nearer the breech, by the bracket under it: its middle (0.058 -0.068 0.679), 32.6 mm off the tube, 7.7 cm from its line |
| Why there | the game's own animation puts both palms on the TUBE, where it balances, frame for frame (the owner's rule: the game's own hold first). 3.3 to 3.7 cm from a palm's middle (inside the glove) to the surface is the glove and the fingers' wrap, as on the measured guns (the SCAR-H's right palm 2.2 cm off its grip's side). No palm is on the baseplate's plate: the bracket under the tube is the baseplate's frame, and the left hand holds the tube beside it |
| Its round | a draw of its own (696/13155) on a palette of its own, parked by the game 1.1 m off the frame during the carry; the depth pass (13851/13851) has the body's bones 0-6 as the colour draw's (the same matrices in all 562 frames with every draw) and the round on its bone 7 |

**The rule in the hands** (`src\m224hold.h`, `hands.cpp`'s `GearCarryStep`, `skin.cpp`'s `DrawGearCarried`):

- **The right hand carries it.** Its glove at its own place (the free right glove's, as the knife in the hand's, which the owner approved) with
  the game's own right hand of the carry on its palm, and the mortar on that palm exactly as the game has it: wherever the right controller goes,
  the mortar goes, rigid. Never dropped when a grip opens (it is the kit, the scene needs it), no trigger (the restriction), no recoil (its row has
  none), never on a shoulder (holster.h: gear).
- **The left holds it.** Squeeze the left grip with the left palm within 20 cm of its place on the tube (the game's left hold as the right carries
  it) and the left glove goes onto the tube there with the game's own left hand, eased over 5 frames; let go and it eases back to the controller.
  Never a squeeze a prompt's use, a quick-time event or a grenade owns.
- **Held till the grip opens** (the review of 2026-12-03; the handguard's rules, the owner's "locked no matter what until I let go"). A frame or
  more with the left controller not seen, or the right not seen (the left carrying it alone), takes the glove off the tube at once (folded away, or
  at its controller with the mortar) but keeps the hold: seen again with the grip still squeezed, it goes back on (eased), wherever the hand is.
  Before, a moment unseen let go for good till the grip was let go and squeezed again. Beyond the arm's reach (its hold's wrist over 0.80 m from
  the square left shoulder AND the real hands over 0.62 m apart: the right swung far out with the mortar, the left left behind) the glove eases off
  the tube to the real hand, still held, and back on under 0.74 m or 0.52 m, the handguard's numbers (hands.cpp holds them equal): no sleeve
  stretched across the chest ("Mr. Elastic"). Lines: `Gear carry: the left hand's hold on the tube ... out of the arm's reach ...` / `... back on the
  tube`.
- **Why not a steer by the left.** The game's palms are 10.7 cm apart along the tube and 13.8 cm across it: the line between them runs mostly
  ACROSS the tube. A two-hand steer by that line (the rifle's rule) would turn the mortar about 0.31 degrees for every millimetre the left hand
  moved, mostly about its own length and across it (the muzzle 75 cm out swinging about 4 mm per millimetre of the left hand's tracking noise), and
  a hand slid along the tube would roll it. The game itself holds both palms still on it (above): one rigid carry in the right hand with the left on
  it is that carry, with no jitter of its own.
- **A hand not seen.** The right not seen: the left carries it alone the same way (its own row); neither seen: not drawn (an untracked hand shows
  nothing, nor what it holds).
- **Its draws.** Every bone of the body's draw and of its depth pass moved by ONE rigid move, the game's frame bone onto the place the hands give it
  (per eye, from the same targets the gloves are drawn with: both eyes and both passes agree); the depth pass's round bone folded to nothing; the
  round's own colour draw not drawn (never a round floating a metre off the hands). A frame the game hides (scaled to 1e-4) stays hidden.
- **The set-up prompt** is a click of either grip while it shows (usepoint.h; the owner likes it), since 2026-12-09 the carrier's (the right's)
  too, and the left's quick squeeze by the belly even if it moves a little as it squeezes ([door-click.md](door-click.md) section 6). Letting go of
  the tube alone is no click: that squeeze was held from before and moved by the body (the owner's run of 2026-12-09: "held from before" for 2 s,
  never the prompt's): let go, then click. Its scene (DeployMortar, the player an actor) is the game's own arms and mortar. The SCAR-H kit after it
  is a gun (section 7).

**Switches** (`build\weapon.txt`): no line, both on. `gearcarry 0`: the mortar not drawn while the hands are your own (the 2026-12-03 build's way).
`emptygear 0`: the game's own carry back (its arms at the view, as before section 7).

**Lines** (`build\bf3vr.log`): `Empty hands: on: the M224 mortar carried ... drawn in your hands (weapon.txt gearcarry 1, the default) ...`;
`Gear carry: the M224 mortar in your right hand as the game's own right hand holds it ...`; `Gear carry: the left hand took hold of the mortar's
tube (N mm from its place, the grip at X)` / `... let go of the mortar's tube ...`; `Gear carry: the right hand not seen: the M224 mortar carried by
the left alone ...`; every 10 s `... the carried gear's L, the carried gear's drawn in your hands C` (L its round's draws left out, C the body's
and its depth pass's drawn in the hands).

**Tests.** `m224carrytest` c8 (with c1-c7: 28 checks with the recording and the mesh in the build folder, 24 and 3 skipped without them): its rows rigid
and one carry; against the recording every frame within 1 mm and 0.1 degrees of the rows and the fingers within 1 mm of the tables; against the
mesh both palms 15 to 45 mm off the tube; who carries it; the left's take, hold and let-go; its draws placed (the frame on the place, its parts
kept, the depth's round folded, a hidden frame refused); the sources wired, both words on by default. `emptyhandstest` S5 (the defaults).
`build\m224carryfit` re-derives the rows (`header <file>`).

**THE CHECK IN THE GAME.**

*In the headset (the owner; no `emptygear` or `gearcarry` line in weapon.txt):*
1. Guillotine from the start (or `og_SaveBeforeIntro`): after the trench scene the mortar comes into your RIGHT hand, its tube in the palm, the
   fingers over its top, the folded bipod along it. Turn the wrist, raise and lower the hand: the mortar goes with it, in both eyes at its depth
   (never flat, never doubled).
2. Bring the left hand to the tube, beside the right hand toward its back end, and squeeze the left grip: the left glove goes onto the tube (the
   log: `Gear carry: the left hand took hold of the mortar's tube ...`). Let go: back to your controller (`... let go ...`).
3. Run across the field to the wall, turning and looking down: the mortar stays in the hand the whole way (the 10 s line's `drawn in your hands`
   above 0 every time, `Gear carry: ... no longer drawn` never before the wall).
4. At the wall, when the prompt shows, a click of either grip (the right's carrying it too; the left: let go of the tube, then click) sets it up:
   the game's own DeployMortar scene plays.
5. Say: is the mortar where your hand would hold it (the right hand on the tube, the angle of the tube in the hand), and does the left belong
   where it goes.

*Without the headset (the next game session; nobody in it):* Guillotine from `build\saves\og_SaveBeforeIntro_2026-12-02d` (the owner's save
backed up and put back); weapon.txt the hand-over lines with `forceheadless 1`, `standin 1 0 0`, no `emptygear`/`gearcarry` lines.
1. The log at the carry, within 1 s of `Bare hands: allowed`: `Empty hands: on: the M224 mortar carried ... drawn in your hands ...` and
   `Gear carry: the M224 mortar in your right hand ...`; every 10 s `drawn in your hands` about 2 x 72 x 10 x 2 = 2880 (body and depth, both eyes)
   and `the carried gear's` about 1440 (the round); no `Empty hands: off` before the prompt's scene.
2. `burstnow 4 9` with the head level, 25 and 50 degrees down, and with the shake file of mounted_gun.md 16.5 (40 degrees, 0.8 a second): the
   mortar in the stand-in's right glove in both eyes, at depth (`tools\disparity.ps1`, the tube against the ground: never 0 px against the ground's
   14 px), the glove's fingers over the tube (no finger through it, no gap you can see), moving with the hand as the head turns. Then
   `gearcarry 0` one burst: the mortar gone, the hands empty; `emptygear 0` one burst: the game's carry at the view (0 px, the before picture).
3. Walk to the wall (walk.ps1 as R2), `usetest 60`: the prompt answered (`Use: ... the game's own use asked`), the scene's own arms and mortar
   (`Empty hands: off: a cutscene ...`, `Gear carry: ... no longer drawn: the carry is over ...`), and after it the SCAR-H.
4. Side by side (the owner's rule for every held thing): the game's own carry (`emptygear 0`) and ours in pictures of the same moment, the hands
   judged finger by finger (thumb side, palm contact, nothing through the tube) before the owner is told.
