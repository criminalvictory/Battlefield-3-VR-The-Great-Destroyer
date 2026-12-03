# Operation Swordbreaker (`SP_Earthquake`): the van's knock-back

Written 2026-12-03 on branch `lane-vanknock-1203` (from main 461f153). Nothing here has run in the game yet. The build
is behind weapon.txt `vanknock 1`, **off by default**, till the check in section 4 passes.

## 1. The owner's ask (2026-12-02)

In the parking lot, after "I don't like it, it's too quiet", the sniped soldier and the drag, an RPG hits the white van.
In the game on a monitor a player near the van is thrown back (arms and legs seen as they land). In VR it never fired
for the owner. "I would like to recover it where if the RPG does hit the van and you're around that perimeter, it at
least launches you back", at the right depth in both eyes.

## 2. What the game does (the level's data on disk, read 2026-12-02 and 2026-12-03)

`Levels/SP_Earthquake/ParkingLot` and `ParkingLotSurroundings` (the gamesounds dumps of the study, scratchpad `sbknock`):

1. The first shot of anyone landing in either car's box (`UnderFireTriggerEntityData` 303a95aa on the van, 5ebf9bd6 on
   the other car: radius 5, RunOnce, enabled by the level) goes through an EventSplitter out of the surroundings'
   interface (event -1460531404) into the parking lot's (956750901).
2. There it reaches the client's `EventSyncEntityData` 6a57b091 (IndexInBlueprint 365) as its In (0xA23A0E7C). The sync
   tells the server, whose Out enables `GeometryTriggerEntityData` 8cbac49b (players only, RunOnce) and starts a
   `DelayEntityData` 87f23365 of **0.25 s** that disables it again: the game's own window.
3. In that window the soldier's **feet** inside zone A (`VolumeVectorShapeData` 31297a36, six points, from y 76.423 up
   3 m: off the van's back end, the east) or zone B (b0172702, six points, 4 m high: between the van's front and the
   other car) send the trigger's OnEnter to the client's `AnimationSignalEntityData` 624b1236
   (IndexInBlueprint 308) as its event 434301581 (0x19E2EA8D).
4. The signal (its Ant asset 357094778, `b_SP03_Sub_CarExplosion1P`, "CarExplosion1P Anim", 120 frames of the whole
   skeleton, Reset true) plays on the player's soldier, linked to it through the parking lot's interface: the throw.

No health, damage or stance check anywhere: god mode is not why it never fired. The owner (the 11-13 log) stood on the
street side south of the van, then in the street: the game on a monitor would not have thrown him there either.

The cars (the surroundings' props, their `BlueprintTransform` and their meshes' first-LOD bounds, `gamesounds --mesh`),
and where they really stand (measured in the game, below):

| | the van | the other car |
|---|---|---|
| prop | `props/vehicles/civiliancar_04` (28e30bfc) | `props/vehicles/civiliancar_03`, variation v1 (78b6730d) |
| place in the data | (-471.909, 76.423, -2017.03), facing -x | (-481.187, 76.423, -2017.76), facing +x |
| place in the game | (-471.909, 76.423, **-2013.18**) | (-481.187, 76.423, **-2013.91**) |
| size | 4.22 m long, 1.76 m wide, 1.42 m high | 4.72 m long, 2.10 m wide, 1.50 m high |

**The cars stand 3.85 m north (+z) of the data's place** (`kCarShiftZ` in `src/vanknock.h`, measured 2026-12-03 on
main de3d27c, the owner in the headset). The props' places come from `layer1_parkinglotsurroundingprops`, placed with an
identity transform in `ParkingLotSurroundings`; the shift is `ParkingLotSurroundings`' own placement in the level,
which the study's dump didn't hold. Both cars are in that one layer, so both move alike. The measurements:

- The window opened three times with the owner standing right at the van facing it, and each time the mod (judging
  the data's place) said `farther than the band`: life 2 the feet at (-469.42, -2011.91) facing (-0.23, -0.97), 4.33 m
  from the van's outline, 0.12 m outside zone A's edge; life 3 (-469.16, -2012.81) facing (-0.15, -0.99), 3.46 m,
  0.02 m outside zone A; life 4 (-469.78, -2011.96) facing (-0.56, -0.83), 4.26 m, 0.49 m from zone A.
- Then he marked the van by touching it, facing it (the soldier's place from the game's memory): the middle of its
  door side (-472.17, 76.42, -2011.86) facing (-0.54, -0.84) and (-472.23, 76.42, -2011.77) facing (-0.22, -0.98); its
  east-end corner (the end next to zone A, which he called its front corner) (-469.79, 76.43, -2011.97) facing (-0.15,
  -0.99) and (-469.78, 76.43, -2011.96) facing (-0.34, -0.94).
- So the van's x is as the data has it (its east end at about -469.8; the data's -469.77), and its door side (north)
  is at about z -2012.3 (a standing soldier's feet are about 0.35-0.45 m from what his body touches) where the data has
  -2016.14: 3.85 m. Its middle at about z -2013.2.

With the cars moved, the zones (the `ParkingLot` sub-level's own logic, not moved) agree: they straddle the van's two
ends over z -2015.7 to -2008.6, both spanning the van's whole width (z -2014.14 to -2012.22). Zone A lies off the van's
back (east) end, 0.51 m from it at its nearest; zone B between the van's front (west) end, 1.07 m off, and the other
car's front, which it touches. The van's two long sides and the other car's far end have no zone.

Checkpoints on the way (their `SaveEntityData`): **SNIPERPOSTWAVE1SAVE** (wave 1's layer, after its last voice line),
**GARAGESAVE** (the sniper's layer, 0.1 s after a two-actor scene ends: most likely the drag into the garage; the
nearest before the RPG), POSTPARKINGLOTFIGHTSAVE (wave 2's layer: after the RPG, the owner's old save; too late).

## 3. What the mod adds (`vanknock 1`)

**The rule** (`src/vanknock.h`, pure; `tools/vanknocktest.cpp`, 16 rows): as the game's own window opens, the feet within
**2.5 m** of either car's outline (the cars at their measured places, section 2; both sides and both ends, the
corners round), from 1 m under the lot's floor to 3 m over it, not inside zone A or B by more than **0.15 m** (there
the game's own zone throws), and the throw's way back clear of both cars (below): the mod gives the game's own event 434301581 to the game's own signal entity, through the
signal's own handler, exactly as the trigger's OnEnter reaches it. The game's own animation plays; nothing of the
mod's is drawn.

- **Once a life** (god.cpp's soldier serial: a new life or a checkpoint's load starts again, as the game's RunOnce does).
  A throw of the game's own after the mod's in the same life (the feet stepping into a zone within the 0.25 s) is
  dropped: never a second throw. Once the game's own has thrown, the mod throws nothing. Near a zone's edge (within
  0.15 m either side) the mod judges the place as any other in the band (thrown with the way back clear), so a place
  the game's test and the mod's might judge differently is never thrown twice.
- **Never outside that mission and moment:** only on the In of a client EventSync whose data is index 365, whose bus
  (the parking lot's) holds an AnimationSignal entity whose data is the knock-back's own (index 308, Signal 357094778,
  both game states -1, values 0, Reset 1, Continuous 0), and only with the feet at those world places.
- **Decided once, as the window opens**, on the game's own thread inside the game's own delivery of the sync's In (no
  frame of the game's thread comes to the mod in the next 0.25 s): a player walking into the band within those 0.25 s
  isn't thrown (the game's own zones still throw).
- **Only with the way back clear** (added after the review of 2026-12-03). The animation throws the soldier *back*,
  against where he faces. The game's own zones lie off the van's two ends, where a player in cover faces the van, so its
  throw goes away from it. The band has no such side: beside the van a player facing away from it (toward the RPG, say)
  has the van behind him, and thrown back he would land in it, the view inside the van's body. So the mod throws only
  when **2.5 m** along the ground against the soldier's facing (the server soldier's transform, its forward row),
  **0.35 m** either side of that line, is clear of
  both cars' outlines (a car counted only with the feet under its roof). Facing the van beside it: thrown, away from
  it. Facing away from it there: not thrown (`within the band, a car in the way back: not thrown`). The
  2.5 m is **taken, not read**: the animation's travel isn't read from its data. Every throw's scene logs how far the
  feet and the game camera's eye went back, so the check below sets it (`kRoom` in `src/vanknock.h`).

**Why this way and not the zones widened in the loaded data.** The parking lot is a streamed sub-level (`AutoLoad
false`): its data and its entities are made mid-mission and again at every checkpoint load, and nothing in the mod sees
a partition load to rewrite it before the trigger is made; the zones' data is found only by a scan of the game's
memory (the kind that cost 1.8 s a frame on AMD); a `VolumeVectorShapeData` has six points and can't take more, so two
hexagons can't follow two cars' outlines with a 2.5 m band without overshooting at the corners or dropping parts; and
it is a server entity whose use of its shapes isn't read. The way taken uses only what the mod already reads and
calls elsewhere: an entity's bus and data (`qtefight.h`'s layout, proven in the fights), the server soldier's place
(`pickups.cpp`'s), and the game's own function called on the game's own thread (as `pickups.cpp` calls the game's use).
Its whole path is read: the signal's handler takes only the event's id (+4), then `01097740` (its Ant handles from its
data) and `010A6790` with 1 (`010A6620`: the animatables linked to it; the signal queued on each). The sync's handler
(`00F932C0`, 21 bytes) byte for byte, the signal's (`010A8510`) up to the end of its throw's case (78 bytes), the three
functions' FNV-1a 64, both vtables' slots 0 and 4, both class ids, both data types' getters and the bus's `getEntity`
(its layout) are checked before anything is hooked (all of them checked against `build\bf3_mem.exe` 2026-12-03); one
not as read: nothing hooked, said once. With the word off the hooks are never made: the game's code is untouched.

**The throw's scene** (4.5 s from a throw, the mod's or the game's own: 120 frames at 30 a second and 0.5 s):

- `hands.cpp` returns before the free hands, as in a gun's seat: `skin::SetHands(nullptr)`, nothing held, taken or
  hidden: the game's own arms and legs are drawn as it animates them, never the tracked hands over them.
- The game's first-person views (the arms and legs, made by the game from one camera for both eyes) are placed for each
  eye by the seat's path (`skin.cpp` `SeatArmsMode`: `SeatBody`, `seatbody.h`, told by where they are; mode 1, the
  soldier's body fold `seatfold` left a seat's alone) when the throw's pictures are the player's own camera's; when
  they are a scripted camera's, the body lock does it (`LockBody`, `bodystereo`), as in every scene already. That
  extension is how the existing per-eye path covers this 1P animation: which of the two the throw is, the log says.
- The view: the game's camera place (the thrown body's) with the head's own pose on it, as in all play; if the game
  turns the look itself, `aim.cpp` already hands it the camera with the head free.

**The log** (`bf3vr.log`, all lines start `Van knock-back:`): `on (weapon.txt vanknock 1 ...)`; `hooked (...)` or `the
game's code isn't as read (<what>)`; at the window `the game's own window opened (the parking lot's sync, its knock-back
signal, life N): the feet at (x y z) facing (fx fz) along the ground (x z) (the game camera facing (cx cz)), D m from
<car>'s outline, <zone>, the way back (2.5 m against the facing) clear (G m from the nearest car) | meets <car> (G m from
it): <verdict>[; the game's own event given to the game's own signal: the throw plays]`; `the throw's scene (4.5 s)
...`; once a second in it and at its end `the throw's pictures: N of a scripted camera's, M of the player's own camera (K
with the game turning the look); the feet at (x y z), from the scene's start A m along the ground at most (B m back
against the facing), C m down; the game camera's eye at (...), ...`; `the game's own zone threw the player`; `the game's
own throw after the mod's in the same life dropped`. The seat path's own `Seat arms:` lines run through the scene too.
`vanknock 1 burst` (a test's) writes 16 pictures of both eyes 0.25 s apart from each throw's start
(`build\eye_burst_0.bmp` to `_15.bmp`, as `burstnow`).

## 4. The check in the game (the next session; nobody else using the game)

1. **The save.** REPLAY MISSIONS, Operation Swordbreaker, Normal. Before starting:
   `powershell -ExecutionPolicy Bypass -File tools\savewatch.ps1 -Prefix sb -Minutes 120` (every checkpoint copied to
   `build\saves\sb_<name>_<date>`). Play to the parking lot through wave 1, the sniper and the drag: keep the copies of
   `SNIPERPOSTWAVE1SAVE` and `GARAGESAVE`. The attempts below start from `GARAGESAVE` (LOAD LAST CHECKPOINT, never
   RESTART MISSION), the nearest before the RPG, **but only once the first attempt has shown the window's line** (step
   3). Both cars' under-fire triggers are `Enabled: false` in the level's data. What turns them on is read: the
   `SNIPERPOSTWAVE1SAVE` save entity's own two events (278616d7, connections 57 and 58 of the parking lot's data) go to
   splitter 7799beb8, whose interface event 390844227 (connection 65) reaches both triggers' Enable; the only other way
   is a 5 s flow delay (72afe908) started from outside the parking lot. Whether a `GARAGESAVE` load turns them on again
   is not read. **So if the RPG hits after a `GARAGESAVE` load with no `Van knock-back: the game's own window opened`
   line, or the van is already burnt when the load ends, every attempt starts from the copy of
   `SNIPERPOSTWAVE1SAVE` instead** (put in place as the live save, the one replaced backed up first).
2. **On.** weapon.txt `vanknock 1 burst`. The log must say `Van knock-back: on ...` and `Van knock-back: hooked ...`
   (else stop: the line names what isn't as read).
3. **Places and facings outside both zones**, one attempt each: walk out of the garage with the squad and stand still,
   facing as said, before "RPG, my 12, second floor" (the facings along the ground in the log's (x z): south, the
   street, is about (0 -1); north, the garage, (0 1); east (1 0)):
   - (a1) the street side: an arm's length south of the van's middle, about (-471.9, 76.4, -2015.55), **facing the van**
     (north): thrown, into the street;
   - (a2) the same place **facing the street** (south, the RPG's side: the van behind): the window's line says `the way
     back ... meets the van` and `within the band, a car in the way back: not thrown`; no scene line, no throw;
   - (b) the van's front: 0.6 m west of its front bumper, about (-474.6, 76.4, -2013.15) (zone B begins 0.5 m farther
     west), facing the van (east): thrown;
   - (c) the far end: a step west of the other car's rear, about (-485.0, 76.4, -2014.05), facing the other car (east):
     thrown;
   - (d) the owner's own place of 2026-12-03: the van's north side by its east end, about (-469.8, 76.4, -2012.0),
     facing the van (south): thrown (vanknocktest v16 judges his three windows and four marks so).
   The first attempt, whichever it is, must show the window's line at all (step 1 if not). Pass at (a1), (b), (c) and
   (d):
   the window's line says `within the band: thrown` and `the game's own event given ...`, its feet within 2.5 m of a car,
   the way back clear; its soldier's facing within about 20 degrees of the game camera's beside it (else the forward row
   isn't the soldier's facing: stop, the way back can't be trusted); the scene's line follows; the 16 eye pictures show
   the game's own throw (arms and legs, the landing) **away from the car, never in its body**, no tracked hand or gun of
   the mod's in them; the per-second lines say which camera the throw was. During (a1) the head moves like a player's
   **and leans about 20 cm** (the .50's lesson: a check with the head still proves nothing about views; its sleeve spike
   showed with the eyes 21-23 cm off the game's camera): `build\headtest.txt` with `track vanlean.txt` and `seconds 20`
   written as the squad leaves the garage, `off` after; `build\vanlean.txt` the rows (ms, yaw, pitch, roll, x, y, z:
   degrees and metres) `0 0 0 0 0 0 0`, `1250 15 8 0 0.2 0 0`, `2500 0 0 0 0 0 0`, `3750 -15 -8 0 -0.2 0 0` (a 15 and
   8 degree turn with a 20 cm lean each way, looped; on foot the head moves one to one up to 25 cm, in a moment the
   game drives only up to 10-15 cm: `headmove.h`).
4. **The depth, from the pictures.** For two pictures of each attempt (the arms up, the legs on landing):
   `tools\disparity.ps1 -Pair build\eye_burst_<n>.bmp -Patch "forearm:...;leg:...;near:...;far:..." -Against near -Judge
   forearm,leg`, the patches picked on the left half: the forearm and the legs must not read 0 px (drawn alike in both
   eyes, the defect) and must sit within 24 px of a world thing at their distance (the van's side, the ground by the
   feet). With the player's own camera, the `Seat arms:` lines in the scene must count views moved, not "from no place";
   with a scripted camera, the body lock's own lines count them turned. **The sleeves, in all 16 pictures of (a1):** no
   camo sleeve stretched into a spike toward the eyes and no thin black slivers beside one (the .50's defect,
   `seatbody.h` above `FoldBody`: the game's chest-to-sleeve joins seen from an eye far off its camera). If one shows,
   the next build lets `SeatFoldDraw`'s gate (`skin.cpp`, a seat's alone today) take the throw's scene too
   (`vanknock::InScene()`, behind its own word, off) and (a1) is checked again with it. Then the pictures are moved out
   of `build\` to `screenshots\vanknock\`.
5. **The throw's travel** (it sets `kRoom`, taken as 2.5 m). The scene's last line (`the scene is over`) gives, for the
   feet and for the game camera's eye, how far each went back against the facing (`B m back`) and down. The largest
   `back` over (a1), (b) and (c), plus 0.5 m, is the way back the throw needs: if it differs from 2.5 m
   by more than 0.3 m, `kRoom` in `src/vanknock.h` takes it (vanknocktest v2, v3 and v14 say what changes), and (a1) and
   (a2) are run again.
6. **Inside zone A once** (off the van's back end, about (-467.0, 76.4, -2012.0), deep inside, facing the
   van): the window's line says `inside the game's own zone (the game throws)`, then `the game's own zone threw the
   player (1); nothing of the mod's this life`; exactly one throw in the pictures; no `dropped` line.
7. **6 m away once** (south of the van in the street, about (-471.9, 76.4, -2019.65)): the window's line says `farther
   than the band`; no throw, no scene line.
8. **Hand-over state:** the `vanknock` line taken out of weapon.txt (off), `headtest.txt` `off`, the saves kept in
   `build\saves`. If every step passed: the owner at (a1) in the headset, facing the van (both eyes, the throw felt),
   then `vanknock` on by default in a follow-up.

## 5. Open

- Which camera the throw is drawn from (scripted or the player's own): only the game says; both paths are wired.
- The throw's real length (4.5 s taken: 120 frames at 30 a second and 0.5 s): from the pictures and the log's scene
  lines; `kScene` in `src/vanknock.h` if it differs.
- Whether the seat path finds the first-person views' places on foot through the throw (they may come from a camera
  away from every build's place while the body flies back): its `Seat arms:` lines say; if it doesn't, the views stay
  as the game made them (flat), nothing worse.
- The game's own feet test against `InZone` at a zone's very edge (the 0.15 m margin covers it either way).
- The way back's length (`kRoom` 2.5 m, taken): step 5 sets it from the throws' own travel. That the server soldier's
  forward row is the facing the animation throws him back from: step 3's window lines (the soldier's facing beside the
  game camera's) and the pictures (the throw away from the car) say.
- With the way back blocked the mod throws nothing (the game's own zones still throw as ever): on the street side a
  player facing the street is not thrown, by design, rather than thrown into the van.
- The chest-to-sleeve joins from eyes off the game's camera through the throw (the .50's spike): step 4 looks; the
  fold isn't wired to the scene until a picture shows it is needed.
