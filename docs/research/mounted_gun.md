# The mounted gun: Swordbreaker's truck .50 and Uprising's Humvee M2 in VR

The owner, 2026-11-18, on the end of Operation Swordbreaker ("Get on the 50 cal"): "held with both hands ... two grips
held ... together and close ... move both of their arms ... at the same directions, like mirroring each other, so it can
move the machine gun". The same rule holds for Uprising's Humvee .50 (PLAN.md item A6, Uprising item B2).

This note is lane A6's design, written 2026-11-25 from the public Venice-EBX dump and the mod's code on main (85d59d2).
**Nothing here was run in the game.** Tags: [data] read from the dump; [code] read from the mod's source; [inferred] my
reading of the two; [measure] what the runbook (section 6) must settle in the game before a line is built on it.

**Reviewed and corrected, 2026-11-25.** An independent review found 14 problems (2 high, 5 medium, 7 low); each is answered
in place below and listed in section 10. The owner's three questions (section 8) are settled. Step 1's parts that need no
game are built and tested offline (section 5): `src/mountgun.h` (the law), `src/seatread.h` (the seat's reader),
`src/mountseat.cpp` (the seat's one state, the gates' source), `tools/mountguntest.cpp` (the review's broken laws among its
checks, each shown failing). A second review, of that build (1e2db2b), found 1 high, 4 medium and 8 low problems and a nit:
the steering's guards missed small pushes (a read that doesn't follow the turret ran it away, a wrong sign on a small first
move ran the pitch into its stop), a guard's stop left a dead gun, yes-or-no rows passed whatever they said, and a seated
torso's turn parts the hands from the handles on the truck too. Each is answered in place and listed in section 10b; the
test now has 77 checks. **All of it is off**: every number it needs is an unmeasured row (section 11), the first in-game run
of the runbook (2026-11-25, "fifty") did not reach the truck, and the log says once a run which row is missing. On foot
nothing changes.

**Uprising's run (2026-12-02) and step 2 by angle (branch lane-mount50-1202).** The run reached the Humvee's gunner seat five
times and measured R1, R3, R4, R5 (the mouse), R7 and part of R9 on it (build\handover\UPRISING_RUN_2026-12-02.md, Part 4).
Its biggest finding changes the steering: **the mouse sets the turret's angle, it does not drive a rate** (0.1083 degrees a
count of X, 0.105 of Y, no momentum, the camera's first turn 1-3 frames after a move). Built on it (section 12): the seat
reader's places filled and borne out by the game's own code; **two plain fixes for a vehicle seat whose vehicle the
player controls, behind weapon.txt `seatfix 1`, off by default** (no look search, no nudge and no view tilt while the
player's +0x3D0 holds a vehicle and his +0x3D8, the soldier's place, is that vehicle; the stance never read from the
vehicle there, the stick's crouch and prone pressing nothing; a ride where he keeps his own soldier and gun is never such
a seat); and **the Humvee's M2 steered by the hands, behind weapon.txt `mountgun 1`, off by default** (the gun by angle
through the mouse with the measured counts, the body fixed to the vehicle with the eye at the gunner's place, the stick
turning the body at the seat's own 90 degrees a second, either trigger with its grip firing; the seat the gun's only
where the player got in from near its place). The truck's rows are still unmeasured: the same code, and it stays as
before. R6 (the hands' hold), R8, R10, the Humvee's own name and both triggers are still owed: section 6's next session.
Both switches were settled after two reviews (section 13): without either line every seat is exactly as on main.

**The second game session (2026-12-02) and the gunner's arms in stereo (branch lane-seat3-1202, section 14).** The session
sat in the Humvee's gunner seat twice with the DLL 96ba2a3 (before both switches): it measured R8, read the Humvee's names
and recorded the game's palms, but took 8 turret places for R6 and none of its camera dump, tail, head or HUD draws. Its
pictures showed what it had called "both eyes look alike": **the game draws the gunner's own arms from one place for both
eyes**, so in the headset they have no depth (the right fist 0.0 px between the eyes, the spade grip it holds -117.9 px:
`tools\disparity.ps1`). Built on it, **behind weapon.txt `seatarms 1`, off by default**: in the Humvee's gunner seat (a
seat the player controls, told by its vehicle's measured name; `seatarms 1 any` every seat he controls, a test), each of
the game's first-person views of the gunner moved to its own eye's place (the game's arms where the game puts them, seen
from each eye), proved offline (`mountguntest` v1-v11, p3); the turret's first-person bar and plates are drawn flat with
them and move with them; the one-eye mount plate across the arm is that defect's, the forearms under the cross-bar at the
nose-up stop the game's own pose (both are first-person draws from one camera: 14.3). **The Humvee's name and R8 are in the
rows** (S3 and S6 done; 14.4). R6's runbook is rewritten as the critic asked (6.1 S5), and S9 proves `seatarms`. The
branch's review found the second eye's pass never moved in the game's own order of uploads, S9 unable to pass as written
and short of the owner's picture rules, and `seatarms` reaching seats it was never proven in: all settled (section 15).
Without `seatarms`, `seatfix` and `mountgun` lines every seat is as on main.

**The owner's play (2026-12-02 evening) and the place proof (branch lane-seat4-1202, section 16).** With `seatarms 1` in
the owner's own play the gunner's hands were still flat: his log shows 0 of the gunner's views moved in 57 of his 70
seconds in the seat (1,092 of 16,772 in all, most of them in the 4 seconds the view turn was off). They come from the game's weapon camera, which the mod turns to the head where the game writes it, by
a turn that comes out the same as the picture's only in the headless check's conditions: with his hands aiming the
picture drops the camera's roll (0.4 degrees on the Humvee) and the weapon camera keeps it; with that camera's watch
dropped (13 s) its views weren't turned at all; a shake and the climb-in's end did the same. The proof now tells a gunner
view by where it is (within 0.30 m of a view build's places, looking within 60 degrees of the picture or the game's
camera), makes it its frame's own build's view from its pass's eye (the picture's own rows where its own differ), and tells
the weapon camera's view-projection in the world the same way but only counts it (what the game draws with it isn't known:
section 17). `mountguntest` w1 replays his 70 seconds with the game's own turn math: the old proof moves what his log moved,
the new one every view, each within 0.03 px of its eye's own picture. **Both `seatfix` and `seatarms` are now on by default
in the Humvee's gunner seat alone** (told by its vehicle's measured name; `seatfix 1` puts the plain fixes in every seat the
player controls, a test there); `seatfix 0` and `seatarms 0` bring back the old ways. Section 16.5 is the next session's
check with a moving head; section 17 settles the branch's review.

**Swordbreaker's truck told by its name (2026-12-02 night, lane-next-1202, section 18).** After the owner approved the
Humvee's gunner arms ("No complaints whatsoever ... do that for Swordbreaker's ... 50 cal as well"), the truck's gunner seat
is told by its own vehicle's name, read from the game's data (`vehicles/technicaltruck/technicaltruck_restricted_Mesh`, the
field the reader reads on the Humvee; its gunner entry 1). Its arms for each eye and its plain fixes come on without their
lines once its own moving-head check (18.3) passes (one word, `seatProven`, in mountgun.h); till then only with `seatarms 1
any` and `seatfix 1`, as before.

## 1. In short

- **Measured on Uprising's Humvee (2026-12-02), and what it changed** (section 12): the seat is the player's entry 1,
  its +0x3D0 the vehicle and its +0x3D8 (the controllable he controls) the vehicle too; the climb-in a scripted camera
  of 4.8 s, then the player's kind of camera on the gun; the mouse's X turns the ring 0.1083 degrees a count and its Y
  the gun 0.105, **as an angle, with no momentum** (the rate law of 4.6 below stays for the pad's stick, which isn't
  used); the rounds go along the barrel; the left button fires. So step 2 steers by angle: each frame the counts that put
  the turret where the hands want it.
- **The game seats the player as a vehicle's second entry** (entry order 1, the "Humvee_Gunner" animation) on a turret
  of two rotation bodies: a ring turned by the input action `EIARoll` (mouse X, the pad's right stick X) and a gun
  turned by `EIAPitch` (mouse Y, right stick Y). Both are **rate-driven bodies with momentum**, not angles anyone writes.
  The camera rides the gun's pitch body. The soldier's own look angles are locked to the seat and do not aim anything.
  [data]
- **The two guns are opposite shapes.** On Uprising's Humvee the ring's axis stands 0.18 m in front of the gunner's
  eye: turning the gun is the gunner turning in place, the gun swinging round him. On Swordbreaker's truck the axis is
  the gun's own post, 0.63 m in front of the eye: the gun pivots in front of the gunner like a tiller. [data] One rule
  covers both (section 4.4): **the gun is put where the two hands put its handles**, whatever the shape.
- **The player's body stays fixed to the vehicle; only the gun moves.** The head is free, the horizon level, the eye at
  the gunner's place. The game's own camera, which swings with the gun, is never the view (it would turn the world with
  the player's hands). Bigger turns than the arms can make go on the right stick, as on foot.
- **The game's turret is steered by its own input**, the way its own controls turn it: each frame the mod compares
  where the hands put the gun with where the game's gun points (read off the game's camera, which looks along the
  barrel) and sends the difference as right-stick or mouse input. Nothing of the turret is written in memory: the game's
  server simulates the turret from the input, so shots land where the gun is drawn. [inferred, measure] The right
  stick's own turn never goes through the mouse in the seat (it would turn the ring: section 3).
- **Triggers fire, from a hand on a handle.** Either hand. Nothing reloads (endless ammunition, the game's overheat is
  the limit). The zoom is never pressed (it would magnify the headset's picture).
- **Everything else is quiet in the seat**: the look angles' search and writes, mouse aim, holsters, stance, jump,
  grenades, magazines, the quick-time grips, walking keys.
- **Two steps.** Step 1 (*finish*, M): the seat found, the fixed body and eye, the gun turned by the grips with the
  game's own arms drawn on it, the right-stick turn, the triggers firing, the rest quiet. Step 2 (*full*, L): the gloves
  drawn on the handles from the player's own shoulders, each hand taking and leaving its handle by reach, the buzz a
  round, the seat's crosshair hidden.
- **First in the game: section 6's runbook.** Four things decide the build and are not in the dump: how today's DLL
  behaves in the seat, where the seat is in memory, how the turret answers input, and where the game draws the arms and
  handles.

## 2. What the game does (from the dump)

### 2.1 The two guns

| | Swordbreaker (`SP_Earthquake`) | Uprising (`SP_Earthquake2`) |
|---|---|---|
| Vehicle | `Vehicles/technicaltruck/TechnicalTruck_Restricted` (team 2, spawned by an event) | `Vehicles/HumveeArmored/spec/HumveeArmored_hmg` inside `Prefabs/Logic/HumveeStagingArea` |
| Where | `MeatMarketLogic` spawn EB4B7D4C at (-610.41, 78.44, -2091.80), facing -x | the prefab at (126.44, 59.28, -68.18); the seat's prompt at (125.31, 60.44, -67.11) |
| Objective | `ID_H_OBJ_SP_EARTHQUAKE_GET_ON_50_CAL` | "Enter gunner seat", then "HOLD OUT FOR OSPREY" |
| Getting on | the vehicle's own entry: the use key (E, `EIAChangeVehicle`) within 5 m of the gunner's entry; no enter restriction | a scripted use point: E within 1.5 m, any angle (`ID_H_INT_SP_EARTHQUAKE2_ENTER_GUNNER_SEAT`), then the player is moved into seat 1 standing; a plain E at the Humvee itself should seat nobody (its spawn allows the primary entry only, and that entry's radius is 0) |
| Climb-in | an in-vehicle scenario (asset 357064800, scenario 3, actor 7) on the gunner's entering | the same asset, scenario 47, plus the door's animation; 4.33 s until "ScenarioFinished" |
| Time on the gun | about 19 s of fighting, then the earthquake; pulled out at about 29 s | 75 s or more (see 2.9); the survey's 50 s took the Osprey's start for the rocket |
| Getting off | locked; the game pulls the player out (`LeaveCurrentVehicle`, no exit point, physics off) into the end scene | locked; the game's rocket sequence: immortal, fade out, moved out by an exit point, Humvee destroyed, fade in, a get-up animation |
| Weapon | `Mounted_TechnicalTruck_Firing` | `Mounted_M2HB_Firing` |

The catalog's other mounted .50s (the Abrams roof in Thunder Run and Fear No Evil) wait with those missions; the seat
reader and the rules below are written to take them as rows later.

### 2.2 The turret's shape

Positions in the vehicle's frame (y up, z forward, x toward the driver's side: the Humvee's driver sits at x +0.69 and
its front-right passenger at -0.76), every rotation at rest, in metres. [data, summed along the component tree]

| | Truck (restricted technical) | Humvee M2 |
|---|---|---|
| Ring axis point (yaw body) | (0.008, 1.851, -1.414) | (-0.001, 1.915, -0.114) |
| Gun pivot (pitch body) | (0.008, 2.024, -1.438): on the ring's axis, 2.4 cm behind it | (-0.011, 2.410, 0.682): 0.80 m in front of the ring's axis |
| Camera (the game's eye) | (0.008, 2.226, -2.046): 0.61 m behind the pivot, 0.20 above; 0.63 m behind the axis | (-0.011, 2.678, -0.296): 0.98 m behind the pivot, 0.27 above; 0.18 m behind the axis |
| Rounds leave from | (0.006, 2.112, -0.225): 1.21 m ahead of the pivot, 9 cm above it | (0.002, 2.441, 1.668): 0.99 m ahead of the pivot, 3 cm above it |
| Known hand point | the left hand's IK target (0.147, 2.056, -1.745): 0.31 m behind the pivot, 0.14 m to the driver's side, 0.30 m in front of the eye and 0.17 m under it | none in the data: the gunner's animation holds both handles [measure] |
| Gunner's entry (the soldier's base) | on the ring, its offset cancelling the ring's: the vehicle's origin, turning with the ring | on the ring at its axis, 1.30 m up: he stands in the hatch and turns with the ring |
| Yaw | `EIARoll`, no limit (the data's -65/65 is switched off), held still in the world when the truck turns (`WorldSpaceLockEfficiency` 1) | `EIARoll`, no limit, turns with the hull (0) |
| Pitch | `EIAPitch`, -20 to +20 degrees, held in the world (1) | `EIAPitch`, -35 to +35 degrees (0) |
| Bodies' motion | mass 100, inertia 1, `AngularMomentumMultiplier` 125, `ForceModifier` 250, damping 0.2 (yaw) and 0.32 (pitch), acceleration and deceleration damping 0.1, linear input; the pitch also an angular momentum threshold of 120 | the same numbers |

What the shapes mean for the hands [inferred]: on the Humvee the ring turns about a line just in front of the gunner's
face, so the M2 swings round him and its handles stay in front of his chest: to aim left he turns left, hands and all.
On the truck the gun turns about its post 0.3 m in front of the hands: to aim left the handles go right. A real gunner
walks round the post; the game turns him with the ring. Neither is a choice for us to make: it is where the handles
are, and section 4.4's rule follows it for both.

### 2.3 The camera

- A `StaticCameraData` from `Vehicles/common/1pOpenGunner_CameraConfig` on the gun's pitch body (positions in 2.2), so
  it turns and tilts with the gun and looks along it: the camera's forward is the barrel's direction, the rounds' line
  parallel to the camera's and 11 cm under it on the truck, 24 cm under it on the Humvee (2.2's heights). [data]
- No free look of its own: its yaw and pitch angles are 0; mouse or stick input only leans it a few centimetres
  (`LeftCurve` 0.1 m, `UpCurve` 0.05 m) through `EIACameraYaw`/`EIACameraPitch`, averaged over 10 frames. [data]
- Field of view 60 (truck) and 55 (Humvee); the zoom (`AlternateView`, right mouse button) narrows it to 22 and cuts the
  turret's turn input to 0.3 (truck) or 0.4 (Humvee) of itself. Uprising tells the player to use it ("ZOOM GUN", 3 s
  after the climb-in). [data]
- `SoldierAnimatedCamera` on (0.5 s) on both gunner cameras: the camera may follow the soldier's animated head bone, at
  least in transitions. Whether it stays rigid on the pitch body in play decides how the gun's pivot is found
  (section 6, R4). [measure]

### 2.4 The aim the game reads

- The turret's two angles, integrated from `EIARoll` and `EIAPitch`. `LockSoldierAimingToEntry` is set on every seat:
  the soldier's own look angles (the five slots aim.cpp writes) follow the seat and aim nothing. [data]
- In the campaign the game's server runs inside bf3.exe (god.cpp's finding) and simulates vehicles from each frame's
  input as the client does; rounds start from the server's turret. So the turret must be turned **by input**: a turret
  angle written in the client's memory would be drawn but would not shoot there. [inferred from the engine's design;
  section 6, R5 checks that rounds land where the drawn gun points]
- Rounds start at the weapon component's point (2.2) along the pitch body's forward, 600 m/s (the firing data's shot
  setting; 350 is the bullet's own default, which the shot overrides: the review), spread 0.3 to 1.0 degrees (+0.4 a
  round, -5 a second). [data]

### 2.5 Input in the gunner's seat (PC, `Input/VeniceGunnerInputConcepts`, root map)

| Concept | Action | Keyboard / mouse | Pad |
|---|---|---|---|
| ConceptRoll | `EIARoll`: the ring | mouse X | right stick X |
| ConceptPitch | `EIAPitch`: the gun | mouse Y | right stick Y |
| ConceptFire | `EIAFire` | left button | right trigger |
| ConceptZoom | `EIAZoom` | right button | left trigger |
| ConceptReload | `EIAReload` | R | X |
| ConceptChangeVehicle | get off | E | B |
| ConceptInteract | use | E | Y |
| ConceptToggleCamera | camera | C | right stick click |
| ConceptFireCountermeasure | (none on these guns) | X | Y |
| ConceptSelectInventoryItem1-3 | vehicle weapons | 1, 2, 3 | D-pad |
| ConceptSelectPosition1-8 | change seat | F1-F8 | |
| ConceptMoveFB, ConceptYaw | throttle, yaw (nothing on a gunner's seat) | W/S, A/D | right trigger, left stick X |

Both gunners have the same pad curves (`PadInputCurve_OpenGunner_Roll`/`_Pitch`, and `MountedCamera_Yaw`/`_Pitch`): a
dead zone to 0.15 of the stick, then 0.03 at 0.25, 0.066 at 0.75, 0.125 at 0.875 and the most, 0.2, from 0.95. (The
first reading gave the Humvee none: that came from a duplicate entry, 05C54AEA, whose parent 8009E143 is `Excluded True`;
the active gunner entry 231BD75C on the ring C72E0337 carries the truck's curves. The review's third finding; a component
tree's sums must skip excluded parts.) The game's own pad dead zone comes first (`GstInput.Deadzone`, 0.30 on the owner's
PC), so the stick moves nothing until about 0.4. The mouse's speed is the player's vehicle mouse setting (1.48 on the
owner's PC), and each control scheme may invert the vertical (`GstInput.Scheme0-3FlipY`, `FlipCameraY`). [data]

### 2.6 Fire, heat, reload

Both guns: 550 rounds a minute, automatic, endless ammunition (`MagazineCapacity` -1), no reload in practice; heat 0.075
a round, cooling 0.5 a second, a 1.2 s penalty once hot, `OverHeatThreshold` 0.01 (a copy of the heat needs it too: the
review). At 550 a minute the heat climbs about 0.19 a second: about
5 s of fire to overheat, then about 3 s silent. [data] The game's HUD shows the heat. There is no charging handle in
the game's own handling of either gun; vanilla first, so none by hand.

### 2.7 The hands the game draws

- `Show1pSoldierInEntry` on, `ShowSoldierWeaponInEntry` off: the gunner's first-person soldier is drawn and his own
  rifle is not. His pose is the entry's animation (`AntEntryIdEnum_Humvee_Gunner`, both guns). [data]
- The truck adds an IK target for the left hand on its gun (2.2); its turret's angles do not reach the soldier's
  animation (`SoldierBaseIndex` 0, no rotations). The Humvee's turret feeds its yaw and pitch to the soldier's animation
  (`SoldierBaseIndex` 1, rotations Y and X), so his arms follow the M2's tilt. [data]
- Both levels' arms are `arms1p_bareglove03` (Swordbreaker's, Rock's and Uprising's gloves): if the seat draws the same
  first-person mesh, skin.cpp's glove draws are the ones it already tells apart. [inferred, measure]
- Which pass draws them is not in the data: the first-person views (the arms' space the mod re-poses on foot) or the
  world's. Nor which draws are the guns and their handles. [measure, R6]

### 2.8 The scenes round the seat

- Climb-in: an in-vehicle scenario with the player as the actor (both missions). The mod's rule for scenes holds: the
  game's body as it is drawn, locked, per eye, the head free, no hands of the player's.
- Uprising's restrictions: from the press, fire, get-off, seat change, stance, weapon change and the grenade are off;
  at the climb-in's end fire comes back and only get-off, seat change and stance stay off. [data]
- Swordbreaker's restriction from the player's entering: get-off, seat change, stance, weapon change and map zoom off;
  fire, zoom, reload and the turret on. At the end scene fire goes off too. [data]
- The six quick-time triggers armed at Uprising's rat stay live for the rest of that level (the survey). Nothing in the
  seat asks for one. [data]

### 2.9 Timelines (the game's server, from the player's press)

Swordbreaker [data]:
- 0 s: on entering, the restriction above, six runners spawned along paths (killed at their path's end), voice; the
  climb-in scenario on the gunner's entering. Five soldiers with search-and-destroy orders are already there (spawned
  1 s after the area starts).
- 18 s: "defend" succeeds, voice. 19 s: the earthquake's effects start. 25 s: spawns cancelled; 26 s: the five killed.
- About 28.7 s: the truck's own animation (`Technicalearthquake`, 101 keys of move and turn) starts, and 0.3 s later the
  player is taken out of the seat. The end scene follows with fire off.

Uprising [data, the order of events; the run time is the inferred part]:
- 0 s: the press; moved into seat 1; restrictions; climb-in. 4.33 s: climb-in done; fire on; enemies start;
  "ZOOM GUN" at about 7 s.
- 35 s: the Osprey's event (sounds, the enemies retreat, the friendly Humvee's loop changed).
- 52 s: an unseen RPG blows up a car near the player; 3-5 s later an extra soldier is spawned and runs a path.
- When he reaches its end, 15.35 s later, the rocket's sequence starts: the rocket on the player's Humvee (the player
  made immortal only now), fade, moved out, the get-up. 75 s or more on the gun in all (the runner's path and the
  rocket's place in its sequence are not in the dump's text).
- The player can die on the gun before the rocket (nothing makes him immortal earlier). [inferred]

## 3. What the mod does in the seat today (from the code; never seen)

Nothing in the mod knows a vehicle seat. What each part should do there, and why the first run must look:

- **The view.** camera.cpp turns whatever camera the game renders with. If the seat's camera has its w lanes filled it
  counts as scripted (viewturn.h `IsScriptedCamera`): the body follows the game's camera, which swings with the gun,
  level, the head free, no free hands. If not, it is the player's kind and xr_runtime.cpp follows it from the yaw it last
  held. Either way the view follows the turret. [code; which kind, measure]
- **The aim.** The look angles stop matching the camera, so aim.cpp searches again, nudging candidate floats near the
  soldier for 150 ms each. With `LockSoldierAimingToEntry` the game may also move the look itself, which aim.cpp takes for
  a scripted moment and stops writing. Mouse aim (`MouseAim`) steers "the game's view" toward the right hand by mouse
  moves while the angles are unknown, if `camera::GameWeaponAngles` still has the soldier's weapon camera fresh (200 ms):
  then the turret may already follow the right hand by luck, or never move. [code; measure]
- **The right stick.** Its turn goes into the written look yaw only while the look angles are written
  (`g_turnDirect`, xr_runtime.cpp). When they aren't (a scripted camera, or `aim::Update` writing nothing: the seat, where
  the look stops matching the camera), `input::UpdateTurn(false)` hands the stick to `SetMouseTurn`, and `TurnThread`
  sends it as mouse X, up to 1080 counts a second; `TakeTurn` gives the view none of it. In the gunner's seat mouse X is
  the ring's turn (`ConceptRoll`). **So today the right stick probably turns the turret**, at the mouse's speed. (The
  review's first high finding: the first version of this note said the stick aimed nothing in the seat.) [code + data]
  With the seat built, `UpdateTurn` itself takes the stick directly in a gun's seat, whatever its caller says
  (`mountgun::RouteStick`, the rule `tools/mountguntest.cpp` q3 runs: the second review's thirteenth finding).
- **The trigger.** With no gun profile the free hands sleep, `hands::FireHand` is the right, and the right trigger sends
  the left mouse button: the gun should fire. [code]
- **Stray keys.** The stick's stance flick sends X (countermeasures on this seat: none) and Z (unbound); a squeeze at a
  shoulder sends 1, 2 or 4 (1 and 2 select the seat's weapon slots, 4 is unbound); the weapon buttons 1 and 4; the head's
  real crouch Left Ctrl (bound to "crawl" in the seat); the left stick's click Left Shift; the grips' quick-time keys F
  and Z in a scripted moment (the climb-in is one by its camera); the use button E (get off, locked here). The left
  trigger does **not** zoom today: with free hands on (the default) input.cpp drops its right mouse button. [code + data]

So today's seat is probably a gun the right stick turns (through the mouse) and the right trigger fires, with the view
turning when the turret does. Whether Uprising can be finished that way is the first thing R2 answers (the plan's B2): if
it can, B2 need not wait for step 1.

## 4. The design

### 4.1 States

| State | When | What runs |
|---|---|---|
| On foot | no seat, or the seat not read for 0.25 s (a read missed for less holds the seat as it was) | everything as today |
| Other seat | **every seat not told for a gun by measured rows**: Rock and a Hard Place's Growler ride, Guillotine's Humvee ride, Kaffarov's SUV, The Great Destroyer's police car (its M9 needs the free hands and the look), a passenger's or driver's seat of the truck itself, a gun's seat whose rows aren't all as the laws take them (measured, every number filled, the yes-or-no rows measured yes) or whose runtime isn't built, **a gun's seat whose steering stopped itself** (4.6's guards), till it's left, and (since the review of 2026-12-02, section 13) **any seat where the player keeps his own soldier** (his +0x3D8 the soldier: never a gun's) and **a gun's seat the player didn't get into from near its place** (his last eye on foot over 5 m across or 4 m up or down from it, or read over 3 s before the seat, or none: another level's seat, a level begun in a seat) | as today, exactly: never changed by this work; with weapon.txt `seatfix 1` only the plain fixes (12.1) in a seat whose vehicle the player controls |
| Seat, scripted | a gun's seat told and ready, its first moments (the climb-in) | the cutscene rules: the game's body and camera, level, head free, no hands of the player's; the seat's quiet list (4.8) already on |
| Seat, gun | the same, the climb-in over | sections 4.2 to 4.11 |

(The first version put "any seat the reader can't place in a row" under Seat, scripted: every vehicle seat without a
row would have had the cutscene rules and the quiet list, breaking finished missions. The review's second high finding;
`tools/mountguntest.cpp` s2-s7 and s10.)

**The one state the gates read** (`mountseat::Seated()`, `src/mountseat.cpp`): true only in Seat, scripted or Seat, gun,
that is only when the reader is measured and borne out, the seat is told for a gun by its entry and its vehicle's name
(both measured), every row that gun's view and steering need is measured (`mountgun::Ready`), and step 1's runtime parts
that need the game are built (the seat's view and the steering's outputs, section 5). False otherwise: everything as
before. A partly measured seat is never half on: with the stick held off the mouse and the look quiet but no steering of
our own, the gun would turn worse than today's.

**The seat reader** (`src/seatread.h`, built: written as poseread.h is: pure, read through camera.cpp's guarded reader,
heap objects and the image only, AMD-safe): from the local player (god.cpp's chain, `[[[bf3+0x1F80B58]+0x30]+0xBC]`)
the controllable it is attached to, checked by its vtable's type name (a `ClientVehicleEntity` or its kind expected, the
name cached by vtable), the entry index (0 to 15), the vehicle's data checked by its type name, and the data's name.
Every place is a row (`seatread::kLayout`): **all unmeasured** (R3), each with where it must come from, plus the code
that reads them, borne out by its bytes at startup. `Prove` refuses at the first unmeasured row before reading anything
of the game; a measured row not borne out turns the reader off for the run with one log line. Either way the mod
behaves as today.

**Which gun (the rows).** A row per number (`mountgun::kGuns`, section 11): the entry, the vehicle's name, the pivot and
camera offsets, the camera's rigidity, the pitch limits, the handles, the eye, the climb-in's length, the turret's answer
(its lag; each way's delay, signs and least input; the game's vertical invert; the pad's rates, the mouse's), the rounds'
line, the fire, step 2's draws and turn centre. Each beside the dump's figure where it has one (2.2), only to check a
measurement against: nothing is matched, placed or steered on a row that isn't measured, that lacks a number it needs (a
row's unfilled numbers are not numbers, never zeros; a table's pairs rise from the first with no gap), or, for the three
yes-or-no rows (the camera rigid on the gun, the rounds along it, the left button firing), that was measured as no: the
log names the row and why (`mountgun::RowState`, `Ready`; the second review's fourth and eleventh findings, r7 and r8).
The law's numbers come from the rows alone (`mountgun::AxisRowsOf`, `GeometryOf`): an `AxisRows` or a `Geometry` left
unfilled is refused (r9). A seat is told for a gun by its entry index and its vehicle's name, both read; a third vehicle
with the same seat type is never taken for one of these.

**The climb-in's end.** Seat, scripted ends when the game's camera has kept still for 0.5 s with nothing of ours sent,
at least 1 s after the seat appeared and at most the climb-in's measured length and a second (`kRowClimbIn`, R7: Uprising's
scene is 4.33 s in the data, Swordbreaker's untimed; the first build's fixed 6 s was a number from no source, the second
review's twelfth finding). At that moment the body takes the game camera's yaw (4.2), so nothing jumps.

**A read missed** (the reader's memory unreadable for a moment, a hitch) holds the seat as it was for 0.25 s; only a read
saying no vehicle, or another seat, ends a gun's seat at once (the second review's ninth finding: one unread frame had
given a frame of today's rules and a new climb-in of 1 to 6 s; s12).

### 4.2 The view: a body fixed to the vehicle, the eye at the gunner's place

- **Body yaw** β: set once from the game camera's yaw at the climb-in's end, then changed only by the right stick (4.5).
  It never follows the gun. On the truck, whose turret is held still in the world, β also keeps still in the world; on
  the Humvee (turret turns with the hull) it is kept relative to the hull. Both vehicles stand still while the player is
  on the gun (the truck moves only in the last 0.3 s before the pull-out).
- **Horizon level**, as in every scene: the vehicle's pitch and roll never reach the view.
- **The eye**: the gunner's place on the ring when the ring faces β and the gun is level, E = Y + Ry(β)·e, with Y the
  ring's axis point in the world and e the eye's offset in the ring's frame, plus the head's own movement as on foot
  (headmove.h's 6DoF and limits). e starts as the game camera's offset at zero pitch (2.2) and is moved to where the
  game's own palms say the gunner's eye is, if R6 finds the camera sits away from his head. The game camera's own place
  (which swings on a 0.6 to 1.0 m arm as the gun turns and tilts) is never the eye.
- **Y in the world**: taken **once**, at the climb-in's end, from the game camera: Y = C - Ry(ψ)·(p + Rx(θ)·c), with C
  its place, ψ and θ its yaw and pitch and p, c the row's offsets (exact while the camera is rigid on the pitch body, R4;
  `mountgun::RingFromCamera`, `BodyAtClimbEnd`). Not every frame: the camera leans by up to 10 cm sideways and 5 cm down
  with the very input that turns the turret (`LeftCurve`, `UpCurve`), so the eye would wobble with the hands (the
  review's eighth finding). Both vehicles stand still on the gun; a moving seat would take Y from the vehicle's
  transform (a row then).
- **The game's camera as it made it** (its rows and place before the mod turns it, each build): the steering reads the
  game's gun off it (4.6) and the climb-in's end waits on it. camera.cpp keeps it today only while the head test's detail
  is on (`NoteBuildPose`'s `made`), so the seat's view keeps its own copy, always, as it's built (the review's ninth
  finding; part of the seat's view, not built yet).
- **The picture** is drawn from that eye: the render and cull cameras get the eye's place and the head's turn about β, as
  the stick turn's view does on foot (camera.cpp's turn, views.cpp's eyes; `purerows` keeps the game camera's shake out).
  The game's camera turning with the gun never moves the picture.
- **The gunner's body and arms as the game draws them** are seen from that eye where the game puts them. If R6 shows them
  drawn in the first-person views (the arms' space follows the game camera), they get the turn and the shift between the
  game camera and the eye on their per-view uploads, as the scene body lock does (skin.cpp's per-view lock, viewturn's
  `TurnWith`, with the translation added); if they are world draws, nothing is needed.

Why not the game's own way, the body turning with the ring: then the view turns whenever the hands move the gun (the
world swinging by the player's own arms), and with the body turning, the handles never move relative to the hands, so the
hands could only push the gun like a joystick, not move it. The owner's rule is the hands moving the gun.

### 4.3 The hands on the handles

- **Take**: a fresh squeeze of a grip with that hand within 12 cm of a handle's grip point (a rough reach, the holsters'
  lesson: no precise finding). Either hand, either handle. The short buzz a holster draw already gives; no new sound.
- **Hold**: while the grip stays squeezed. The handle holds the hand: in step 2 the glove is drawn on the handle (its grip
  frame from the row, fingers closed by grasp.h's pose for that handle), the arm solved from the player's own shoulder
  (the wrists rule, never stretched); the controller may sit a few centimetres off it.
- **Let go**: the grip released, or (step 2) the controller 25 cm from its handle **after its take's offset is taken
  off** (`mountgun::Apart`: |hand - R(frame)·d - H|; a raw distance would drop the Humvee's handles mid-turn, the review's
  fifth finding). The glove then goes back to its controller. The gun stays where it was: a mounted gun does not fall.
- **The other hand**, not on a handle, is an empty glove at its controller (step 2) and does nothing in the seat: no
  holster, no grenade, no magazine.
- **Step 1** draws no hands of the mod's: the game's own gunner arms stay on the gun as the game animates them, and
  follow it as the hands move it. On the Humvee they turn with the ring as the player turns with it, so they stay close to
  the player's arms; on the truck their shoulders swing round the post with the gun, which shows more the further the
  gun is turned. Step 2 replaces them with the player's own.

### 4.4 Where the hands put the gun

The gun's yaw ψ about the ring's axis and pitch θ about its pivot put each handle i at
H_i(ψ, θ) = Y + Ry(ψ)·(p + Rx(θ)·h_i), with h_i the handle's point in the pitch body's frame (row).

- **At the take** the gun's angles (ψ0, θ0) are read off the game camera and each holding hand's offset from its handle
  kept: d_i = hand_i - H_i(ψ0, θ0). So the gun never jumps when a hand closes, and a player whose arms are shorter or
  longer than the gunner's still moves it as far as his hands move. **The offsets are kept in the holding frame, not the
  world** (the review's fifth finding: kept in the world, a 90-degree stick orbit on the truck left the gun 11 to 26
  degrees off, by the offset's direction; `tools/mountguntest.cpp` h10, h11): with both hands holding, the frame of the
  line between them across the ground (a seated torso's turn turns the offsets with the hands, a wrist's twist doesn't);
  with one hand, the body's yaw (the stick's orbit turns them). A change of frame (a hand taking hold or letting go, the
  hands closer than 8 cm) puts every offset into the new frame with its wanted place where it was: the gun never jumps
  (h13). A holding hand lost (not tracked) changes the frame from the last frame's heading, never from the lost hand's
  place, which is whatever the runtime last had (the second review's tenth finding: 30 cm off it moved the other hand's
  target 7.6 degrees, at (0, 0, 0) 10.3; now nothing, h15). `mountgun::Holds`, `HoldStep`.
- **Each frame** the gun's target is the ψ, θ that put the held handles where the hands want them: with both hands, the
  handles' middle where the hands' middle (less the offsets) wants it and their line turned as the hands' line turns,
  their own spacing kept, fitted at once (the tilt from the handles' height in closed form, the turn about the ring's
  axis in closed form, then one Gauss-Newton step on both); with one hand, its handle at its hand (two Gauss-Newton steps
  from the last answer). θ inside the pitch limits. The hands' spread and roll move nothing at all (h9): the gun cannot
  roll or stretch. `mountgun::Solve`.
- This is the owner's rule for both shapes: on the Humvee, both arms swinging left round the body turn the gun left; on
  the truck, both arms pushing left swing the barrel right about its post, as a pintle gun does. Up and down likewise
  (on the truck, handles up, muzzle down).
- **Smoothing**: a 1 cm hand wobble at a 0.3 m lever is 2 degrees of gun. The target goes through a speed-dependent
  low-pass (steady when the hands are slow, no lag when they sweep); with two hands the midpoint already halves the
  wobble. The game's own bodies add their weight on top.
- **Reach**: there is no arc. The gun goes as far as the hands can carry the handles: on the Humvee, as far as the player
  turns himself (a seated player about 90 degrees each way, a swivel chair all the way); on the truck, 60 to 90 degrees
  each way before the handles are out at arm's length to the side. The right stick does the rest.
- **Found building it (for R10, both guns): the turn's centre.** A seated player turns about his own spine, about 0.12 m
  behind the eye and 0.10 m under it. Neither gun's handles turn about that point: the Humvee's ring axis stands 0.30 m in
  front of the spine, the truck's post 0.75 m. The handles' circle and the hands' are then not one, and no offset rule
  keeps them together through a big turn. In the test's geometry (the handles made up: the Humvee's 0.55 m behind its
  pivot, the truck's right one the mirror of its left IK point), `tools/mountguntest.cpp` h12:
  - **the Humvee**, both hands: a torso turned 20 degrees turns the gun about 38, turned 45 about 75; the hands stand up to
    21 cm from where the handles can be. "The gun put where the hands put its handles" overturns.
  - **the truck**, both hands: a torso turned 20 degrees swings the gun 17 the other way (the handles go the torso's way,
    the barrel the other: the owner's call 1), turned 45 degrees 27; the hands stand 13 cm from the handles at 20 and
    34 cm at 45. One hand alone is lopsided: the left alone turned 45 one way swings the gun 7, the other way 45. (The
    second review's fifth finding: the first version said this was not a question for the truck.)
  
  Step 1 doesn't mind (the game's own arms are drawn; a hand holds while its grip is squeezed). Step 2 does: its gloves
  would sit up to 34 cm from the controllers, and its 25 cm let-go would drop the truck's handles at about 35 degrees of
  torso turn. So the turn's centre is a row for both guns (`kRowTurnCentre`: the fit about the ring's axis as built, or
  the hands' turn about the player's body taken as the gun's), settled in the headset at R10 with both hands and with one;
  step 2's hands (`kNeedHands`) wait on it, its let-go by distance with them.

### 4.5 Turning further: the right stick

- The right stick's turn (smooth, as on foot; the mod has no snap turn) turns the body about the ring's axis and the
  gun's target with it, so the handles stay in the hands. On the Humvee that is a turn in place; on the truck an orbit
  about the post (the gunner walking round his gun). **Its speed is held so the eye moves at most 0.75 m/s on its
  circle** (`mountgun::OrbitTurn`, h10 and o1): on foot's 266 degrees a second would carry the truck's eye sideways at
  2.9 m/s on its 0.63 m arm (the review's sixth finding). So the truck turns 68 degrees a second, the Humvee (0.18 m)
  236. My call, made for the owner (section 8, question 4): a capped smooth turn over a snap orbit, since the owner's
  answer to question 2 is "as on foot".
- The stick's turn **never goes through the mouse** in the seat (`mountgun::StickDirect`; xr_runtime.cpp's
  `input::UpdateTurn` takes it directly whenever the seat is on): the mouse's X is the ring's own turn there, and the
  turn thread would have fought the steering and turned the gun in the climb-in (section 3; the review's first high
  finding; q3: 2 s of a held stick, no count sent, where today's routing sends 2160).
- The stick's down and up do nothing in the seat (the stance is locked anyway; X is the seat's countermeasures).
- **Option for the owner to try, off by default**: `mountpush 1`, the body turning by itself while the hands hold the gun
  past 50 degrees from the body's front (at most 60 degrees a second, more the further past). It saves reaching for the
  stick and costs a turn the player did not ask for in so many words; players-first says off until the owner says.

### 4.6 Steering the game's turret

Each frame on the render thread, while in Seat, gun (`mountgun::SeatSteer`: `SteerAxis` for each axis with the rows
`AxisRowsOf` makes, built and tested against a simulated turret: section 5):

1. **Where the game's gun points**: the yaw and pitch of the game's camera rows as the game made them, before the mod's
   turn (the seat's own copy, 4.2). A camera older than 100 ms: send nothing.
2. **Where the turret would come to rest** if nothing more were asked: its angle, plus the turn the rates already asked
   will still make (those sent within the last delay), plus its momentum's coast (its rate times its lag). The rate is
   the law's own model of what it asked (through the delay and the lag), kept honest by the camera's measured rate (its
   turn between its own moves, which come at the game's ticks: a frame's step is no rate).
3. **The demand**: the rate that closes the gap between the target and that resting point over a horizon of three ticks
   or one and a half lags, plus the target's own rate (a steady sweep followed with no standing lag). The target is taken
   where it will be when the demand acts (its rate and its own slowing, never past where that slowing stops it: a hand
   stopping). With a first-order turret the law's roots are -1/lag and -1/horizon, both real: no overshoot. **Braking**:
   the resting point past the target while the turret turns toward it (a hand stopping sooner than the turret can coast
   to a stop) takes the gap away over one tick, as hard as the input allows: coasting from 30 degrees a second the
   turret stops 6 degrees on, the whole input the other way stops it in 2, a hand in about 4. Cut to the input's most.
   Under 0.15 degrees: nothing sent. **Under the least input that moves the turret** (the dead zones, the momentum's
   threshold), the least, held for its delay and lag once begun (a shorter pulse never gets past the threshold), while
   the gap is more than the least's own coast; else nothing: a standing error under that coast, never a hunt.
   (The first version's gain, "a third of what would close the gap in one tick", overshot by 8.3 degrees against a
   turret with the dump's momentum: t12.)
4. **The input**, two ways behind one call, the better one chosen by R5, **the mouse by default** (the review's fourth
   finding):
   - **mouse moves** (`SendInput`, as mouse aim does): counts from the demand, the fraction carried (no drift), at most
     the row's counts a second. Only with the game's window in front, as today.
   - **the pad's right stick**: pad.cpp already answers the game's XInput for controller 0 (its left stick walks); the
     right stick would go in the same answer. The demand goes through R5's own table of rate against stick, measured at
     the seat's curve's knees through the game's own pad dead zone (four points from 0.25 to 1 read its top half as a
     straight line and missed half the rate there). Not read for 500 ms (the known stall): the mouse instead.
   **The rows per way**: each way has its own answer row (`kRowPadAnswer`, `kRowMouseAnswer`: its delay to the camera's
   first turn, which way its X and Y turn the gun, the least input that turns each axis), since the pad waits a tick
   more for the game to read the stick and its least is the dead zone's edge, where the mouse's is a count step; the
   turret's own time to speed (`kRowLag`) is one for both. `mountgun::AxisRowsOf(gun, axis, way)` makes the law's rows
   from them alone, the pitch's limits from its row (r9).
5. **The input's strength** is learned only from a push held one way, strongly, past the turret's delay and three lags,
   never from the coast after a push (the review's fourth finding: t10 learns a turret 1.6 times the row's as 1.58 and
   holds one 3 times at the bound; the first version's "last half second against what was sent" read windows up to 26%
   off, t11). Kept within half and twice the row's figure. The player's own settings, read where the launcher already
   reads the profile (`GstInput` keys: the vehicle mouse sensitivity, the scheme's vertical invert, the pad dead zone),
   are to scale the owner's measured rows, so the learning has only small errors left (with the outputs: not built).
   **The game's vertical invert** is a row of its own (`kRowInvert`, R5's run with the invert switched: which profile key
   flipped a pitch sign, its value while the signs were measured, which way's pitch it flips): the runtime reads the
   player's key and `mountgun::SignOf` flips the pitch's sign for a player whose key differs (r10), so a player with the
   invert on steers right from the first push (the second review's second finding, its first fix).
6. **The guards** (`SteerRules`), each on one axis; whatever their reason, the axis stops for good, said once, and sends
   nothing more:
   - **A push begun from rest** (nothing asked for the turret's delay and two lags before it, the camera still: no input
     in flight, no coast to take for an answer): its first answer is judged at once, so the first move itself probes the
     sign. Past the delay, 0.5 degrees against the push: a wrong sign; 0.5 with it: answered; past the delay and two lags
     with 2 degrees asked and under a tenth of it turned: no answer. (The second review's second finding: "probe the
     sign with a small known input at the take". The first move after the climb-in is such a push.)
   - **A hard push** (a quarter of the most): the turret turning the other way faster and faster past its delay and half
     its lag (an overshoot's coast against the push only slows, so it never trips this).
   - **Any push held one way, whatever its size**: from the turret's delay and two lags on, window by window (a quarter
     second and half a degree asked at least), the turn the turret made against the turn asked of it: under a tenth of
     it twice running, no answer; against it by more than a quarter of it, a wrong sign. (The second review's first
     finding: the first build armed both guards on hard pushes alone, so a read that is fresh but doesn't follow the
     turret, a camera copy that stopped updating or follows the head bone, with a small target error never tripped
     either: the review's probe ran the turret 28 degrees in 20 s at 0.5 degrees of error, 723 at 13. Now stopped 0.36
     to 2 s after the push began, the smaller the error the later: the turret 1.5 degrees on at 0.5 of error, 14 at 13,
     43 at 40, t17; a game not reading the input at 0.5 degrees, t20.)
   - **A push into a stop answered by nothing** is the stop found, never a fault: past the middle of the axis's limits
     toward the push and within 10 degrees of the row's limit there, the target is held inside the stop where the turret
     stands (a row a degree or two off; the truck on a slope, its pitch held in the world). Further off: no answer (t19).
     A wrong sign that pins the gun at the other stop pushes away from it, so it stops as no answer (t18).
   
   With the game's invert on and a small first move (0.5 to 15 degrees), the gun now goes 0.9 to 5.8 degrees the wrong
   way before the stop (t18; the first build: the mouse's pitch into its stop at -20 and held there, sending every frame,
   the yaw 29 to 32 degrees). No false stop with the hand going back and forth, the rows off (the delay a tick either way,
   the lag a third to three times, the strength half to twice), steps there and back, a quick turn (t21: 0 of 134).
   **A stop ends the steering of both axes for the rest of that seat**: `mountgun::SeatSteer` calls `StopSteering`, and
   the next `SeatStep` puts the seat to Other seat, today's behaviour (the look, the free hands, the stick through the
   mouse), till the seat is left; the log says "the steering stopped on the yaw/pitch: <why>: ...'s seat works as before
   till it's left". (The second review's third finding: the first build's stop left the quiet list on and the stick off
   the mouse, a gun nothing turned for the rest of the seat, 70 s or more on Uprising; s11.)
7. **Nothing is sent** with no hand on a handle and no stick turn (the gun holds still), in Seat, scripted, with the
   game's window behind (mouse), or with the camera stale. A demand's last value is never left standing: the right
   stick goes back to zero on any stop, as the walk's left stick does (t6).

The drawn gun follows the hands as fast as the game turns it. If R5 finds the turret much slower than a quick sweep,
the hands (drawn on the handles in step 2) lag with it, which reads as weight; past 25 cm the hand lets go (4.3).

### 4.7 Fire

- The left mouse button is down while the trigger of a hand that holds a handle is pulled (either hand, both triggers
  one button: the owner's call, question 3), 0.6 to press and under 0.4 to let go, with input.cpp's release guard
  (`StepRelease`: a release the game never got is sent again, after Swordbreaker's roof, where the game kept firing by
  itself). A trigger of a hand not on a handle does nothing; a trigger pulled before its hand took hold waits to be let
  go (no burst by closing a hand on it), while a grip and trigger squeezed in the same frame fire. In Step 1, a hand
  counts as on its handle when its grip is squeezed (there is no drawn take yet). `mountgun::FireStep`,
  `mountseat::FireDown`, input.cpp's fire mapping while seated (f1-f3). **When it ships**, the README and the CHANGELOG
  say it in one line ("on a mounted gun, squeeze a grip and pull its trigger"), so nobody takes a trigger alone for a
  broken gun (the review's fourteenth finding).
- `FireButton`'s seat branch takes over from `hands::FireHand` in the seat; nothing of the held guns' rules (slide,
  tube, launcher) applies there.
- The overheat is the game's: it stops the rounds and shows its bar. The buzz a round (the recoil foundation) goes to
  each hand on a handle at the game's 550 a minute while the button is down, stopped by a copy of the game's heat
  (0.075 a round, 0.5 a second down, 1.2 s penalty: 2.6) until R8 finds the game's own firing state to read instead
  (found by the second session of 2026-12-02: the rows `kRowFiring` and `kRowHeat`, section 14.4; the buzz isn't built).
- Never the zoom: the left trigger sends no right button in the seat. If the game ever zooms anyway, the mod's render
  field of view must win (R7 checks).

### 4.8 Quiet in the seat (all states of the seat)

One table (`mountgun::Quiet`, `mountgun::What`), one state (`mountseat::Seated`): in the seat **every mapping but the
fire, the use button and the recenter** is quiet (the review's thirteenth finding: the first table missed the weapon
buttons, the head's crouch, the left stick's click, F and Z). Built and wired, each gate a single read of the state that
is false today (so on foot, and in every other seat, nothing changes):

| What | Why | Where (built) |
|---|---|---|
| The look angles: no writes, no search, no nudges, no mouse aim, no view tilt | they aim nothing here (`LockSoldierAimingToEntry`); a nudge in a vehicle is an unknown; the search's tilt is 24 counts of mouse X and Y, about 6 degrees of the ring and the gun | xr_runtime.cpp: as in a cutscene, `aim::Forget` with the seat's reason, no `aim::Update`; aim.cpp `Proves`: a search begun before the seat (its own thread) nudges nothing ("busy"), and `TiltView` sends nothing (the second review's sixth finding) |
| The right stick's turn through the mouse | the mouse's X is the ring's turn (section 3) | input.cpp's `UpdateTurn`: `mountgun::RouteStick`, the stick always direct in the seat (q3 runs that rule); the turn to `mountseat::NoteStickTurn` (the body's orbit) |
| Every mapping but fire and use: G, the jump and the stick's click, the head's crouch (Left Ctrl), the sprint (Left Shift), the picks (1, 2, 4), Y held's swap, the left trigger's right mouse button and the "zoom 1" test | the seat's own bindings (1 and 2 its weapons, Left Ctrl "crawl", the right button the zoom to 22 degrees) | input.cpp's mapping loop |
| Stance from the stick (X, Z) | locked by the level; X is countermeasures here | input.cpp: `UpdateStance` given a still stick, as a cutscene's |
| X and the D-pad's eject (the magazine out, R) | no magazine here | input.cpp before `XButton` |
| Walking keys and the left stick, and the walk under the head | the seat's throttle and yaw | input.cpp before `pad::SetMove` and the keys |
| The free hands and all they work: holsters (no draws, no put-aways, no keys 1/2/4; holster.h's frame isn't run), grenades by hand, magazines and reloads by hand, the pouch, the held guns' recoil rows, the M320 | the soldier's own gear is not out; the game's own gunner arms are drawn | hands.cpp's `Update`: returns as with free hands off, the game's arms as it draws them; `M320HeldBy` says no hand on the 40 mm (its flags would stand as they were when the seat began, and a trigger pull would have been the launcher's: the second review's seventh finding) |
| Quick-time answers on the grips | the grips hold the handles; the climb-in is a scripted moment by its camera | input.cpp `QteStep`: never a scripted moment's press, so qtewatch.cpp awaits only a fist fight's open prompt, as in play |
| The fire | the seat's own rule (4.7) | input.cpp's fire mapping: `mountseat::FireDown` |
| With nobody in the headset: the head's crouch, the walk under the head, a film's trigger | so a film shows the seat's own rules | input.cpp `HeadMoveAlone`: no Left Ctrl, no walk; `FireAlone`: the seat's fire rule, so a film's trigger with no grip on a handle fires nothing, said once a pull (the second review's eighth finding: the held guns' rules had fired it) |

The right stick's click (recenter when held) stays: in the seat a recenter puts the room's front at β and the head at the
eye. The use button stays (get off where a level allows it).

### 4.9 Controls in the seat

| | Steam Frame | Quest 2 / 3 |
|---|---|---|
| Take a handle | either grip near it | either grip near it |
| Fire | either trigger, its hand on a handle | the same |
| Aim | move the handles: both hands, or one | the same |
| Turn further | right stick left and right | right stick left and right |
| Recenter | right stick click held | right stick click held |
| Use (get off where a level allows it) | Y, as today | Y (left hand), as today |
| Everything else | nothing in the seat | nothing in the seat |

No D-pad and no View button anywhere: every control has a Quest twin. Left-handed players: either hand on either
handle, either trigger.

### 4.10 Getting on and off

- **Now**: the use button (E). On the truck, E within 5 m (the game picks the seat: which one is R1's first check; the
  level forbids changing seats once on, so a wrong seat would trap the player). On the Humvee, E at the prompt.
- **With the prompts-by-reach work (A15)**: reaching to the Humvee's prompt and holding a grip presses E there; on the
  truck, both hands reaching to the gun's handles and squeezing presses E (the handles' place known from the vehicle
  once the reader can see vehicles nearby, not before). The climb-in then plays as the game's own scene.
- **Off**: both levels do it themselves. The seat's going (the reader's pointer gone) ends every seat rule at once:
  the scene that follows is a scripted one as usual, then the look angles are searched again and the free hands wake
  with the soldier's gun when the game draws it, as after any cutscene. Swordbreaker's pull-out comes 0.3 s after the
  truck starts its earthquake motion: the body follows the vehicle for those frames (no jump), then the scene.
- **A death on the gun** (Uprising before the rocket, Swordbreaker's 19 s): a new soldier at the checkpoint; the reader
  sees no seat; all as after any death.

### 4.11 The HUD

The game draws the seat's crosshair (the truck's `SimpleCrosshair`) at the centre of its own camera, which is not the
headset's view: in VR it would sit nowhere near where the gun points. It is hidden in the seat, as the on-foot centre
crosshair is not shown. The heat bar and the objective stay. (Which HUD draws they are: R6 with `tail`.) No mark of the
mod's own on the target: aim by the gun's sights (the head leans behind them) and its tracers.

### 4.12 Settings and test words

(Built 2026-12-02: `mountgun 1`, `seatfix 1`, `mountturn N`, `mountlog N` and `mounttest N [fire]`, section 12; `seatarms 1`
(and `seatarms 2`, said only; either with `any` after the number for every seat the player controls, else only the Humvee's,
told by its measured name), sections 14 and 15. Not built: `mountsteer`, `mountpush`, `mountseat 0` and `mountprobe`; every
seat is as before without `mountgun 1`, `seatfix 1` and `seatarms 1`.)

With the runtime parts (not built yet; the log says the seat's state and once a run why it is off, `src/mountseat.cpp`):
- weapon.txt `mountlog N`: N seconds of one line a frame (the seat, the hands' targets, the game's angles, the error, what
  was sent and by which way, the learned gain).
- weapon.txt `mountsteer pad|mouse|auto`, `mountpush 0|1`, `mountseat 0` (the whole seat work off: today's behaviour).
- weapon.txt `mountprobe yaw|pitch mouse|pad N`: R5's steps sent by the mod itself in the seat (the counts or the stick
  held 1 s), so the runbook needs no outside script and the right stick's steps exist at all.
- build\freehands.txt `test N` gains seat tests (scripted hands taking the handles, sweeping, firing), so the films need
  nobody in the headset, like the holsters' tests.
- No player-facing setting: the rows' numbers are measured, the gain learned.

### 4.13 Never break, players first, AMD

- Unknown seats, a failed proof, a row that doesn't match, a row not measured, the runtime not built: today's behaviour,
  said once.
- Leaving the seat restores every rule; on-foot code paths are untouched when no seat is read (one boolean read a frame):
  every offline program's output is the same with the gates in as without (the build's run, section 5).
- Reads: the local player and its vehicle are heap objects, vtable-checked before every use; the game's camera rows are
  the ones camera.cpp already copies on the game's thread. Nothing the game mapped from the graphics card is read; no
  wait on the card. Only the right stick (or the mouse) is new output, and it is zero whenever the seat rules aren't
  steering; the stick's own turn never reaches the mouse in the seat (true now: section 3's path is gated).
- The frame cost: one 2x2 solve and a few vector sums a frame.

## 5. Build steps

**Step 1, *finish* (M, about a day after R1-R5):**
- **Built, 2026-11-25** (offline, off until measured):
  - `src\seatread.h`: the reader and its proofs, every place a row (all unmeasured). Its test is in
    `tools\mountguntest.cpp` (g1-g6, a made-up memory image as stancetest has).
  - `src\mountgun.h` (pure) + `tools\mountguntest.cpp` (77 checks): the rows (r1-r10: unmeasured, each need naming its
    first missing row and why, the yes-or-no rows measured as no and half-filled rows refused, the law's rows from the
    gun's rows alone, the game's invert flipping the pitch's sign), the states (s1-s12: the climb-in at its row's length,
    a read missed for 0.2 s holding the seat, a guard's stop putting it back as before), the quiet list and the stick's
    routing as input.cpp runs it (q1-q3), the handle law with its takes in the holding frame (h1-h15: a seated torso's turn
    on both guns with one hand and two, a lost hand's place moving nothing), the stick's orbit and mountpush (o1-o2), the
    target's smoothing (m1), the steering against a simulated turret (t1-t21: a rate input with momentum from 0.1 to 0.6
    of the way a tick, a 30 Hz tick, a delay of one or two ticks, the camera at the tick or between, the pad's dead zones
    and the seat's curve or the mouse's counts, a momentum threshold, the rows right or off by half or twice, a wrong sign
    big and small with the pitch's stops, a deaf game, a read that doesn't follow the turret, a stop met short of its row,
    no false stop with the rows off), end to end (e1), the fire rule (f1-f3), the time (z1: about 2 us a frame). The
    reviews' broken laws each shown failing (s10, h11, t8, t11, t12; q3 shows today's routing sending 2160 counts).
  - `src\mountseat.cpp`: the seat's one state each frame (the reader once its rows are measured, the gun told, the
    states), the log's lines (once a run: why the seat is off, each row's fault named; then each change of seat, a
    steering stop), `Seated()` and `Quiet()`, the fire in the seat; once the reader is off for the run nothing more of the
    game is read there; the gates wired in xr_runtime.cpp, aim.cpp, input.cpp and hands.cpp (4.8). The steering is there
    to call (`mountgun::SeatSteer` with `AxisRowsOf`'s rows); nothing calls it yet.
- **Left for step 1, needing the game** (each waits on its rows, R3-R7):
  - the seat's view: the body fixed to the vehicle and the eye at the gunner's place into xr_runtime.cpp, headmove.h and
    camera.cpp (4.2), with the game's camera kept as it made it, always (4.2's second bullet);
  - the steering's outputs: the mouse's counts (`SendInput`) and the pad's right stick in pad.cpp's XInput answer, the
    profile's keys read (the invert key for `SignOf`, the sensitivity scaling the rows), and `mountprobe` for R5 (4.12);
  - the hands' world places from the room through the body (`mountgun::RoomToWorld`), `HoldStep`, `Solve`, `SmoothStep`
    and `SeatSteer` called each frame, said by `mountlog` (its stop said by `mountseat.cpp` already);
  - the seat's scripted grips for the films (freehands.txt's seat test), so section 7's steps 12 to 14 run with nobody in
    the headset;
  - `kBuilt` in `src\mountseat.cpp` set true only then: until it is, no seat is ever a gun's.
- Hands: the game's own (4.3). A hand counts as on its handle while its grip is squeezed.

**Step 2, *full* (L):** the gloves drawn on the handles from the player's shoulders (skin.cpp's arm placement with a
handle as the target), takes within reach and lets-go by distance (both waiting on R10's turn centre, on both guns: 4.4),
the buzz a round, the hidden crosshair, `mountpush`, the reach-and-grip entry with A15. Every offline test program, at
Idle priority, before each merge.

**Built 2026-12-02 (lane-mount50-1202), from Uprising's run; section 12 has the whole of it:**
- Always on: `src\seatread.h`'s layout measured (R3: +0x3D0, +0x3D4, +0x3D8 and the name's way) and borne out by three of
  the game's getters at the first level; `mountseat::Frame` runs before the pose's read. The log names each vehicle seat
  once: its entry, its pointer, its mesh's name and NameSid, and what the player's +0x3D8 is there.
- Behind weapon.txt `seatfix 1` (the plain fixes, off by default since the review of 2026-12-02: section 13), in a seat
  whose vehicle the player controls (+0x3D8 the vehicle, never a ride where he keeps his soldier): `mountseat::InVehicle`;
  aim.cpp starts no search, nudges nothing and tilts nothing while it holds; input.cpp reads no pose from the vehicle at
  +0x3D8 and the stick's stance presses nothing there.
- Behind weapon.txt `mountgun 1` (off by default; without it and `seatfix` every seat is as main's): the Humvee's 13
  measured rows; the seat told by its entry and its place while its name isn't measured, the player got in from near the
  place and the camera there at the climb-in's end; the seat's own view
  (camera.h's `ViewTurn::seat`, views.cpp, headmove.cpp, xr_runtime.cpp); the steering by angle (`mountgun::AngleStep`,
  `SeatAngleSteer`) through the mouse; the handles taken where the hands close until R6 (`HandleFromHand`); the stick at
  the seat's rate (`SeatTurn`, weapon.txt `mountturn`); `mountlog N`; `mounttest N [fire]` for headless films.
- `kBuilt` is gone: the switch is the runtime's "built". The rate law (`SteerAxis`, the pad) is kept and tested, unused.

The work shares its first game session with the plan's B2 (Uprising) and Swordbreaker's end; the tank's roof .50 later
takes a row.

## 6. The runbook: what must be measured in the game

**Where it stands (2026-12-02).** Uprising's run (build\handover\UPRISING_RUN_2026-12-02.md, Part 4) did on the Humvee:
R1 (the seat, entry 1, the climb-in 4.77-4.90 s), R2 (today's DLL: the look search nudged the camera 3.5-5.3 cm every
~2 s; the hand turned 30 degrees didn't turn the gun; the stick spun it 798 degrees in 4.2 s; the left button fires; the
zoom's FOV 55 to 22 for ~2 s, the headset not magnified), R3 (all the reader's places, R3_*.txt), R4 (the axis, the
camera, the pivot, the stops), R5 by the mouse (an angle, not a rate) and the rounds' line (yes), R7 (the move-out at
75.4-76.3 s, the get-up 5.8 s) and R9's pictures with today's view. The second session (2026-12-02, section 14) did R8 and
read the Humvee's own name (both now in the rows) and R6's palms at 8 places with no camera dump. **Still owed: R6 (6.1 S5,
the 12 places), `seatarms` (S9), R10, the pad's answer, both triggers by hand**, and the whole truck. The next session's exact steps are at this section's
end; the pad's answer is no longer needed (the mouse sets the angle: section 12), so it is measured only if the mouse way
ever fails.

Rules for every round: the owner not playing and nobody in the headset (or the owner's word); the owner's live save
backed up first (`build\saves\user_live_<date>_<time>`, hashes kept) and put back after; weapon.txt in its hand-over
state after every film (`standin 0`); every compile and offline test elsewhere at Idle priority while the game runs;
memory tools read-only (`tools\dwords.ps1`, `fields.ps1`, `owner.ps1`, `findcode.ps1`, run in the 32-bit PowerShell);
loading a mission from Replay Missions moves the campaign's resume point: say so first. Swordbreaker's gun is reached in
one playthrough from a save before it: **the level has no checkpoint after the cellar fight** (none in the bridge fight,
the meat market or the earthquake), and the truck is spawned only by the earthquake part's event (the objectives: CLEAR
THE WALKWAY AREA, HOLD THE WALKWAY AREA, GET ON 50 CAL at (-609.0, 79.9, -2091.2), DEFEND; the truck at (-610.4, 78.4,
-2091.8)). The first run (2026-11-25, "fifty": `build\logs\bf3vr_1125_fifty_part1.log`, `_part2.log`) did not reach it:
from the owner's save (the cellar fight's end) the laundry's street door at (-590.3, 77.0, -2079.8) stayed shut after
both loads (its sequence starts from the street-side breach prompt or the bridge fight's door trigger, which did not fire
after a load), and the route from `build\saves\sb_PARKOURSTARTSAVEb_2026-11-18` didn't finish in the time box. Its next
route, at least 2 hours in one session: from the parkour save, the bomb site and its 55 s timer, the breach door from the
street side, the laundry, the corridor and the landing, the crawl under the fallen shelf (prone at (-584.6, 73.2,
-2100.0), along x -584.7 to z -2108, down at (-589.9, 72.85, -2109.3); copy the checkpoint saved there), E at (-593.13,
69.39, -2116.99) for the cellar fight (`qtetest 600 held`), back out, the walkway fight, the hold, the truck (that run's
scripts: `scratchpad\fifty\sb.ps1`, `route.txt`, in the session's scratch folder, not the repository). Uprising's needs the first run of that mission (B1) to reach the Staging
Area.

**Cheaper first.** R3's rows are the player's, not the truck's: the attached controllable and the entry index sit on the
local player in every seat, so any seated stretch gives them (Rock and a Hard Place's Growler ride; Swordbreaker's
opening ride, seated about a minute by the level's data, which the 2026-11-25 check pointed at). A Replay Missions load
moves the campaign's resume point: back up the owner's save and say so first. Only the truck itself gives the truck's own
rows (its entry and name, R1, R2, R4 to R7). Uprising's Humvee gives the Humvee's rows, never the truck's: the dump gives
both turrets the same motion numbers, but each gun's rows are measured on that gun.

**R1. Getting there, and the seat it gives.** Walk to the truck with whatever gun is in hand; press the use button
within 5 m. Log:
the "Views:", "Aim:", "Free hands:" and "Input:" lines; a screenshot each second. Settles: which seat E gives (gunner or
driver), how long the climb-in takes, the objective's success.

**R2. Today's DLL in the seat, nothing changed.** 10 s still; then the right hand turned left and right (the stand-in's
hand turned, as the aim films do); the right stick held right 3 s (F17: no test word holds it left, and only F17 drives
the stick's mouse path with nobody in the headset); the right trigger 1 s; the left trigger once.
`viewlog 10` through it. Settles section 3: the camera's kind (scripted or the player's), whether the look search nudges
in the seat (if it does, stop and note: the gate is built, but off), whether anything turns the turret (mouse aim, the
stick through the mouse: section 3 expects it), whether it fires, whether the left trigger zooms the headset's picture
(section 3 expects not). **This decides whether Uprising's *finish* waits on step 1.**

**R3. Where the seat is in memory.** `dwords.ps1` on the local player on foot and in the seat: `-Chain 1F80B58,30,BC,0
-Start 0x380 -Length 0xC0` (the tool reads the chain's last step too, so the trailing 0 lands on the local player
itself; without it the dump is the player manager's: the review's twelfth finding). The words that change: a pointer
whose vtable's type (slot 0's class info, the way poseread names them) is the vehicle's, and a small integer (the entry
index, 1 expected). Then on that vehicle: `fields.ps1` for its data pointer and the data's name; `findcode.ps1` on the
image for the code that reads the player's two offsets (the proofs: their bytes and addresses). Each fills a row of
`seatread::kLayout` (section 11). Check that `+0x3D8` (the soldier) stays the same in the seat and that poseread's read of
it still works.

**R4. The camera and the pivot.** With `viewlog`, the game camera's rows and place per frame while the turret is turned
by known mouse moves (a script's `SendInput`, the game in front): a full circle of yaw and the pitch from limit to limit.
Fit the circle and the arc **on the frames with no input** (the camera leans with the input: LOW 8): the ring's axis
point and the pivot in the world, the camera's offsets (2.2's 0.61/0.20 and 0.98/0.27 expected), its forward against the
barrel's line, the pitch's stops. Settles the rows the pivot, the camera, its rigidity and the pitch limits (Y is taken
once at the climb-in's end either way).

**R5. How the turret answers.** Step responses, each held 1 s from rest, the camera's yaw and pitch per frame:
- mouse: 20, 50, 100 and 200 counts in one frame, each axis; a steady 5 counts a frame; and the smallest step that
  turns each axis at all (1, 2, 3 counts...);
- pad right stick (needs the pad output behind `mountprobe`): the dead zone's edge (the first stick that turns it), then
  the seat's curve's knees through the game's own dead zone, then the whole stick, each axis (both seats carry the same
  curve: section 2.5);
- each again with the game's vehicle invert as the owner has it, and once with it switched (then back): which profile
  key the switch changed (`GstInput.Scheme<N>FlipY` expected; the profile is plain text, read before and after), its
  value during the sign steps, and which pitch input it flipped (the pad's, the mouse's, both), or "none";
- **the rounds' line**: fire a burst at a wall with the turret at a known angle **and the mod's view turned 30 to 40
  degrees away from the barrel** (the stand-in's head turned): the hits must follow the barrel (the game's camera), not
  the view (the review's seventh finding: with the view and the barrel together the test can't tell them apart).
Settles the rows the lag (the turret's own), each way's answer (its delay to the camera's first turn, its two signs, its
least input on each axis), the game's vertical invert, the pad's rates, the mouse's, the rounds' line (a yes: the hits on
the barrel's line; a no keeps the seat off, said). The steering's way by default: the mouse (the pad only if R5 shows it
better). A row R5 can't fill stays unmeasured, and the seat stays as before.

**R6. What the game draws in the seat.** (The protocol as the next session runs it: 6.1 S5. Found on 2026-12-02: the game
draws the gunner's arms from one place for both eyes, section 14.) `tail` for one frame in the seat, and the draw hunt if needed:
- the arm draws' keys (the glove draws 13755/15051 and their depth pass expected), the views they are drawn with
  (first-person, in the arms' space, or world), their bones;
- the gun's draws (the M2 and its shield, the truck's gun) and where their place comes from;
- **the handles**: the game's own palms (the gloves' roots) in the seat at four turret angles and three pitches, against
  the camera: each handle's point and grip frame in the pitch body's frame (the truck's left one against its IK point,
  2.2), and where the gunner's head is against the camera;
- the seat's HUD draws: the crosshair, the heat bar.

**R7. The scenes and the zoom.** The climb-in's camera (still, moving, scripted kind?) and its length, the seat's first
frame to the scene camera's last move (`kRowClimbIn`; Uprising's 4.33 s in the data is measured too); one press of the
right mouse button in the seat, and what the headset's picture does; Swordbreaker's end: the truck's motion from
`viewlog`'s places, the frame the seat goes, the end scene; Uprising's rocket: fade, the move out, the get-up, the
Osprey.

**R8. The firing state** (step 2's buzz): the vehicle weapon's heat and its firing flag, by `fields.ps1`/`owner.ps1` on
its weapon object (from the vehicle's weapon component), checked against a 6 s burst to overheat. **Done on the Humvee by the
second session of 2026-12-02 (a 7.2 s burst), in the rows `kRowFiring` and `kRowHeat`: section 14.4.**

**R9. Uprising's Humvee**, once B1 reaches the Staging Area: R1 to R7 on it, plus the shield: the M2's shield turns with
the ring about a line 0.18 m in front of the eye, so with the body held still and the gun turned 60 and 90 degrees, look
for armour passing through the head.

**R10. The turn's centre** (step 2, both guns, the owner in the headset): a seated torso's turn of 20 and 45 degrees each
way, with both hands and with each alone, on the truck first (it is reached first), then the Humvee: the fit about the
ring's axis as built against the hands' turn about the body taken as the gun's (4.4). Settles `kRowTurnCentre` for each
gun; step 2's gloves and its let-go by distance wait on it.

### 6.1 The next game session on the Humvee (written 2026-12-02 for the merged DLL with lane-mount50-1202)

Nobody in the headset for S1 to S7 (the stand-in on, `forceheadless 1` where a film's trigger is used, the game in front),
the owner for S8. Every compile and test at Idle priority while the game runs. The owner's save backed up first
(`build\saves\user_live_<date>_<time>`, its 4 hashes) and put back at the end; weapon.txt back to its hand-over bytes after
every step (`standin 0`, no `mountgun`, `seatfix`, `mountlog`, `mounttest`, `allrec` line left). **Copy `build\reloadrec.bin` out
right after every `allrec`** (each recording overwrites it: the run lost the knife's that way).

**S1. To the seat (about 60 s).** Close the game; copy `build\saves\up_STAGINGAREASAVE_2026-12-02`'s 4 files into
`Documents\Battlefield 3\settings` (cancel the EA cloud dialog: a test save); launch, RESUME
CAMPAIGN. Walk (the run's route, `build\survey\up1202\scratch\final.ps1`'s first lines, its `$me` set to that folder):
(106, -70), (118, -71), (122.4, -68.7), (123.6, -67.3) (a stuck spot at (123.0, 59.3, -68.0), the Humvee's back corner);
weapon.txt `usetest 120` and short W taps till the log says `Use: the game used the prompt
ID_H_INT_SP_EARTHQUAKE2_ENTER_GUNNER_SEAT` (the prompt at (125.31, 60.44, -67.11) shows from 1.4-1.6 m). The climb-in is
4.8 s; the rocket moves the player out 75.4-76.3 s after the use, then the Osprey's 25 s (walk Montes's route north at
once, or the mission fails and the save reloads: about 2.5 minutes a pass). Each step below fits one pass or two.

**S2. The plain fixes, `seatfix 1`, `mountgun` off (proof before anything else).** Once without the line first (the
seat as main's: the log's seat line below says `the plain fixes off: as before`), then with weapon.txt `seatfix 1` and
`viewlog 20`, nothing else: the log's `Mounted gun: a vehicle's seat: entry 1 of a ClientVehicleEntity at <pointer> (its
data <pointer>), its mesh "<name>", its NameSid "<sid>"; the player's +0x3D8 <the same pointer>: he controls the vehicle
(seatfix 1: ...)` once; `Aim: in a vehicle's seat: the look angles aren't searched there` once; `Stance: in a vehicle's
seat: the game's pose isn't read there` once and no `isn't a ClientSoldierEntity` line after the seat line (one said just
before it, in the use's own frame, says +0x3D8 turned to the vehicle a frame before +0x3D0: write it down) to the
move-out; the viewlog's camera place still while nothing is sent (the run's 3.5-5.3 cm hops gone: no `| nudge` frame after
the climb-in, and no `Aim: ... kept a nudge` count above 0 said after it; a search begun on foot just before the use may
end once in the seat with `Aim: no look angles yet (..., 0 kept a nudge, ...)`: that is no nudge); the stand-in's hand
turned 30 degrees each way (`standin 1 0 30`, then `-30`) still turns the turret by mouse aim (`Aim: the view steered with
the mouse`), as before. After the move-out: the seat line's vehicle gone (the log's `Mounted gun: on foot`, the player's
+0x3D0 back to 0; or at least his +0x3D8 back to the soldier, a seat line saying `he keeps his own soldier there`: if
neither, stop and say so, the plain fixes would then stay on), the look found again on foot (`Aim:
the look angles found`), and the pose read again: no `Stance: in a vehicle's seat` line after it, and at the next crouch
(X on the keyboard, or the stick) `Stance: the game's pose: crouched (was standing)` (`a soldier's first read` comes only
for a new soldier: the same soldier after the seat says nothing till his pose changes). Fails if a `| nudge` frame or an
`isn't a ClientSoldierEntity` line comes between the climb-in's end and the move-out, or if the pose isn't read again on
foot. Then `seatfix 1` may go on by default (the owner's word; it changes no picture: section 12.1).

**S3. The Humvee's own name: DONE in the rows (lane-seat3-1202, section 14.4)** from the second session's read:
"vehicles/humveearmored/spec/humveearmored_hmg_Mesh", NameSid "Humvee". S2's line must show the mod's own reader naming it
so: `Mounted gun: a vehicle's seat: entry 1 of a ClientVehicleEntity at <pointer> (its data <pointer>), its mesh
"vehicles/humveearmored/spec/humveearmored_hmg_Mesh", its NameSid "Humvee"; ...`. If it names it otherwise, or `(not read)`,
write the line down and stop S4: with `mountgun 1` the seat is then no gun's (as before), and the row must be set from
that line.

**S4. Step 2 headless: `mountgun 1`, `mountlog 25`, then `mounttest 20 fire` once the log says `Mounted gun: on the gun:
the Humvee's M2`.** (The test runs only on the gun, with the stand-in on and neither controller tracked: written before
the take-up it is dropped, said; with a controller tracked it is refused or cut short, said; a read of weapon.txt while it
runs leaves its end as it was; its line taken away stops it.) Pass: `Mounted gun: the gun's climb-in` at the use (the
player at the prompt, 2.75 m across from the gun's place in the run: a seat got into from further than 5 m is as before,
said `didn't get in from near its place`), `on the gun` 5.2-5.9 s after it, the line
`Mounted gun: on the gun: ... the ring's axis at (126.5x -68.1x), 0.0xx m from its row's` (under 0.05 m); `mountlog`'s
lines: the target sweeping 25 degrees each way and 8 up and down, the game's angles following within 2.5 degrees during
the sweep (the first 0.2 s capped at a 2-degree probe, said `degrees a count x1.0x` after), `sent` never past 100 a
frame, no `stopped`; the fire's two pulls (5-6 s, 12-13 s): `Input: a film round's right trigger: the fire button down`
with the M2 firing (tracers in the headset burst); after the test `sent 0 0` and the gun still. The headset's picture (eye bursts,
`tools\burst.ps1`, at 0, 5 and 10 s of the test): the world still while the gun swings (the view fixed to the vehicle),
level, from the gunner's place (the M2's receiver ahead, never sliding round the eye), **the gunner's gloves and the M2 drawn
where the game draws them (R6's open question: if they slide with the head or float, stop and say so; the second session
found them with no depth of their own, section 14: with `seatarms 0` expect them flat, S9 step 10 puts them right)**; the shield never
through the head at 25 degrees (R9). Then F17 (the stick held right 3 s): the body and the gun turn together at 90
degrees a second at most (`mountlog`'s `body`; the `Turn (the game's camera)` lines about 1.25 degrees a frame at 72, never
the run's 3.7), nothing from the turn thread (every count is `mountlog`'s `sent`). The zoom
(right button held 1.5 s by SendInput): `Mounted gun: the game's zoom is on ... the steering waits`, the picture not
magnified, `is off` after. The pause menu (Esc) for 2 s during the sweep and back: `mountlog`'s lines `(stale)` and `sent 0
0` while it's up, no `stopped` line, the gun picking up from where it stands after (a frame without the game's gun read
within 80 ms is no reading: nothing judged). Fails: any `steering stopped` line (read its why), the gun more than 3
degrees off the target for more than a second, the picture swinging with the gun, a jump of the view at the climb-in's
end bigger than the scene's own last turn (say it; it's a one-off cut).

**S5. R6, the game's hands on the spade grips at 12 turret places (rewritten 2026-12-02 for the critic of the second
session: it took 8 places and none of the rest).** `seatarms 2` on (the gunner's views worked out and said, nothing moved:
the pictures as main draws them; section 14.2; **`seatarms 2 any` if S2's seat line named the vehicle otherwise or
`(not read)`**: `seatarms` alone acts only in a seat told by its measured name, and the log then says `Mounted gun: seatarms
2 not here: this seat ... isn't told by a measured vehicle name`), **`seatfix 1` (once S2 has passed: its line `Aim: in a
vehicle's seat: the look angles aren't searched there`; the second session's look search, with `mouseaim 0` written,
turned this turret 2-5 degrees seven times, `Aim: ... turned a little to look again`: a turn inside a place's recording
puts the palms up to 4 cm off the camera its rows are worked from)**, `mountgun 0`, `mouseaim 0` (the stand-in's hand never
turns the turret), `standin 1 0 0` (the stand-in's head straight), `forceheadless 1`, the game in front; the turret at rest
after the climb-in (the log's `Seat arms (seatarms 2: said, nothing moved): this second ...` lines coming each second: if
they don't, stop and say so, the seat isn't one the player controls). If S2 hasn't passed and `seatfix` stays off: after
each place, look in the log for `turned a little to look again` or a viewlog `| nudge` frame between its viewlog and its
recording's end, and take that place again. Every place's files into `build\survey\s3_seat\` at once, each named by its
place (`y<0|90|180|270>_p<0|up|down>`).
1. **At rest, once: `tail`** (one frame's draws in order, `effects.cpp`'s tail): write down each of the gunner's draws with
   its key and pass (the gloves 13755/15051 expected and their depth 7617/49995, the bare forearms 2016/13035, the chest
   and sleeves 8529/0, the body's depth 21189/28806, the legs 4506/8529; which constant buffer and stencil each is drawn
   with), the M2's own draws (the world's: their vertex counts) and **the seat's HUD draws** (the heat bar; a crosshair of
   the seat's own if there is one: the draws the overlay copies into the right eye, against the tail of a frame on foot).
   They fill `kRowArmsDraws` (the gloves' two numbers) and `kRowCrosshairDraw`.
2. **The 12 places**: the yaw at rest, then +90, +180 and +270 degrees (831 counts of mouse X each, sent by SendInput at
   most 100 counts a frame: a frame takes about 110), and at each yaw the pitch at rest, 20 degrees up (190 counts of Y,
   negative) and 20 down (190 positive). At each place, the turret still a second, in this order:
   a. `viewlog 3`: the game camera's place and rows each frame (its `View:` lines: the turret's yaw and pitch, the
      camera's place: R4's way to the ring's axis and the pivot at that place);
   b. **`dumpview`**: the next first-person view of the seat logged whole (`Seat arms: the view as the game uploaded it
      ...`, 22 rows: the view at +48, the projection at +112, the eye at +320), and the line before it with the place it
      was made from and **the arms' space's origin (whole metres)**; the second lines also say the origin each second. A
      view from no place of a build says instead `... from no place of it: its eye (x y z); the nearest place <which>, N mm
      off less whole metres (X Y Z) (the arms' space's origin it gives)`: write down that origin and the N;
   c. `allrec 2`, then copy `build\reloadrec.bin` to `build\survey\s3_seat\R6_<place>.bin` at once (each recording
      overwrites it);
   d. an eye burst (`tools\burst.ps1`, both eyes: `<place>_L.png`, `<place>_R.png`, moved out of build\ after the
      conversion).
3. **Offline, the handles** (at each place): the game's palms from the recording (`tools\allrec.ps1 -Kind 13755 -Start
   15051`; the right palm bone 37 x (-0.505, 1.129, 0.150), the left bone 0 x (0.537, 1.098, 0.207), skin.cpp's bind-pose
   centres, as the session's `palms.py` took them) in the arms' space; plus the origin (2b) into the world (with the views
   from no place, the nearest place's origin 2b wrote down; and as a check either way, each axis's whole metres as
   round(the viewlog's camera place at that place less the dumped eye at +320): the two must agree, say which was taken);
   less the ring's axis and the pivot at that place (`mountgun::RingFromCamera` from the viewlog's camera at the place, then `Turn(-yaw)`,
   less the pivot, `Tilt(-pitch)`): each palm's point and its grip frame (bones 37's and 0's rows turned the same way) in the
   gun's frame. The same at all 12 within 1 cm: `kRowHandleLeft`, `kRowHandleRight` (section 11's R6 table). Not the same:
   say how far at which places (the arms aren't rigid on the gun: step 2's gloves wait).
4. **The gunner's head against the camera** (at rest): from the rest recording's chest-and-sleeves draw (8529/0) and the
   body's depth draw (21189/28806), every bone the palettes hold, in the world (the origin added); the neck is the bone
   highest above the two upper arms' roots' middle (the head itself if a palette holds one). Against the camera's place at
   rest (the viewlog, the pitch at rest): 3 cm or more apart, `kRowEye` moves to the head (its offset from the ring's axis);
   under 3 cm, or no palette holding a bone above the shoulders: `kRowEye` stays where the camera rests, said with the
   numbers.
5. **The disparity of the arms, as main draws them** (each place's burst, `tools\disparity.ps1 -Left <place>_L.png -Right
   <place>_R.png -Patch "fist:...;forearm:...;grip:...;far:..." -Against grip -Judge fist,forearm`, the patches picked on
   the left eye's picture: the right fist, the right forearm, the right spade grip or the butterfly trigger beside it, the
   far street; `-Judge` names the patches judged against the grip, the far street printed `not judged`): the fist and
   forearm 0.0 px at every place (so `OFF` against the grip and exit code 2: here that is the defect, expected), the grip
   -90 to -130 px, the far street -2 to -8 px (the session's at pass a: 0.0, 0.0, -117.9, -4.0; its patches there
   `fist:1040,1230,1180,1330;forearm:1130,1330,1270,1450;grip:1140,1085,1195,1190;far:450,150,750,450`). Any place where
   the fist isn't 0.0 with `seatarms 2`: stop and say so (the game drew them per eye there: section 14's reading is wrong
   for that place). Keep each place's patches written down: S9 takes the grip's and the far street's again.
6. The side-by-side pictures, finger by finger: the game's hand at each place against nothing of ours yet (step 2's gloves
   are built only on these numbers).

**S6. R8, the firing state: DONE (the second session, part 5) and in the rows** (`kRowFiring`, `kRowHeat`; section 14.4).
Nothing more to measure on the Humvee; the truck's when it is reached (the same chain looked for from the truck: `chain.ps1`).

**S7. What the switches may never change.** Right after S4, in the same run: on foot again the never-break list (aim
follows the gun, the view still, the stick turn's sign, walking, shots landing, 72 fps, the grip holding, a reload by
hand), the self-test. And one load of each finished mission's ride or seat, each with `mountgun 1`, `seatfix 1` and
`seatarms 1` on and again with all three off (Rock's opening ride, The Great Destroyer's police car, Swordbreaker's opening
ride, and **Swordbreaker's end truck, from a save of its own**, below): the log's seat line says what the player's +0x3D8
is there. Where it says `he keeps his own soldier there` (expected in Rock's ride and the police car, where his own gun is
in his hands): the look found and written as on foot (`Aim: the look angles found`), the stance read, the free hands and
the gun as before, with the switches on or off, and no `Seat arms` or `Mounted gun: seatarms` line. Where it says `he
controls the vehicle`: `no gun's, as before` (since S3 an entry-1 seat whose name isn't the Humvee's is no gun's at all:
Swordbreaker's truck, never a `the gun's climb-in` line), or for a seat named as the Humvee's elsewhere `didn't get in from
near its place ... as before` from the seat's first frame, with `seatfix 1` the two plain fix lines, and with `seatarms 1`
(a seat not told by its measured name) once `Mounted gun: seatarms 1 not here: this seat (entry <n> of <its name>) isn't
told by a measured vehicle name, the gunner's arms as the game draws them ...` and no `Seat arms` line: the truck's arms as
the owner played them on 2026-11-26. Nothing else different; any seat where the player holds his own gun and the look is
not found, stop and say so.

*The truck's own save.* No save of the truck is kept (the 2026-11-18 headless run stopped at the basement's landing; the
owner finished it on 2026-11-26 with nothing measuring). Load `build\saves\user_live_2026-11-26_0105` (SP_Earthquake; the
same bytes as `user_live_2026-11-25_1849`: the save the owner's 2026-11-26 play began from, the truck reached at 03:30:48
that night, 15 minutes after the headset woke at 03:15:43: write down where it resumes), or else
`sb_PARKOURSTARTSAVEb_2026-11-18` (the run's furthest checkpoint), its 4 files into the settings folder as S1 (the EA cloud
dialog cancelled: a test save). On the way, copy the game's own checkpoint saves into `build\saves\sb_<sid>_<date>` (the
4 files and their SHA256, as `build\survey\s2_1202\scratch_p5\savecopy.ps1` does) as each comes, and the last one before the truck (or the truck's own:
its seat line and the objective "Get on the 50 cal") is **the truck's save** for every later session. At the truck: its
seat line's entry, mesh name and NameSid written down (the truck's `kRowEntry` and `kRowVehicle`, R1 and R3), then S9
there with `seatarms 1 any` (its steps 1-5: the gate of 12.3 for the truck).

**S9. `seatarms 1`, the gunner's arms seen from each eye (section 14; never run in the game; rewritten for the review of
the branch, section 15; since lane-seat4-1202 the per-second line's left counts read `at no place of a view build` and `at a
place of the body's but looking elsewhere`, and the check must also run with the head moving and the hands aiming: 16.5).** In the Humvee's seat after S5 (or in its own pass), **`seatfix 1`** (S2 passed: the look search
can't turn the turret between two pictures meant for one place), `mountgun 0`, `mouseaim 0`, `forceheadless 1`, the
stand-in's head straight, then 30 degrees down. Places: at rest, the nose-up stop, the nose-down stop, yaw +90 (S5's
counts). Any step's fail stops S9; nothing of it reaches the owner (S8) till every step passes.
1. **The log.** weapon.txt `seatarms 1`: `Mounted gun: in a seat the player controls told by its vehicle's measured name
   (the Humvee's M2; ...), the gunner's own first-person arms seen from each eye's own place (weapon.txt seatarms 1; ...)`
   and, in the seat, `Mounted gun: seatarms 1 in this seat (told by its vehicle's measured name): the gunner's own
   first-person arms placed for each eye`; once `Seat arms (seatarms 1): the gunner's first-person view (352 bytes, the
   arms' space) made from <...>, the view build's turned rows: its eye (...) in the arms' space, the arms' space's origin
   (...), whole metres; the pass 0 draws the first view: the body's, moved to its eye N mm (...)` (from the eyes' middle
   N = 32 mm; from the game's own camera more, about 84: write down which). Each second `Seat arms (seatarms 1: placed for
   each eye): this second N of the gunner's first-person views: ...`. **The healthy line**, from the second session's
   seat frames (its 40 `Picture order` lines: two first-person views a pass, two eye pictures a frame, some 32 main views
   in the first pass and 26 in the second plus the one the second opens with): at 72 frames a second N about 288; M = N
   moved, `a` and `b` about 144 each, `0 at their eye already`; all N made from one place (the middle or the game's
   camera); the origin the same whole metres every second; `0 with their pass not known`, `0 from no place of a view
   build`, `0 in the arms' space with another camera's rows`; the passes' main views: the first pass at the first view's
   eye P about 2300, at the second's 0, the second pass about 72 (one a frame: the first view's own passes drawn over the
   left eye after its picture, the `|N1` of the Picture order lines) and S about 1900; `72 frames, each pass's word from its
   main views: the first pass the first view 72, the second 0, none 0; the second pass the first 0, the second 72, none
   0`. **Fails** (copy the line; for the two kinds of view not moved, a `dumpview` of one): the count `with their pass not
   known` above a tenth of N for 3 s running (`(... with the eyes' pictures not counted the frame before)` says if the
   eyes' pictures aren't counted in the seat); **a count above 0** of `from no place of a view build` or of `in the arms'
   space with another camera's rows` in any second (the phrases themselves are in every line: read their numbers); a
   pass's word the other pass's view (the first pass the second view, or the second the first) in any frame, or `none`
   in more than one frame a second for 3 s running; Q above a tenth of P, or R above a tenth of S.
2. **The disparity check.** At each place, the turret still, the head straight and then 30 degrees down: an eye burst
   with `seatarms 1`, then one with `seatarms 0` at the same place (nothing turned between them: `seatfix 1`), each
   `<place>_sa1_L/_R.png` and `<place>_sa0_L/_R.png`. Each pair through `tools\disparity.ps1 -Left ... -Right ... -Patch
   "fist:...;forearm:...;grip:...;far:..." -Against grip -Judge fist,forearm -Range 300` (`-Judge`: only the fist and the
   forearm judged against the grip; the far street, and at the nose-up stop the bar, printed against it `not judged` and
   read on their own shifts). **The fist's and the forearm's patches picked again on each burst's own left-eye picture**:
   with `seatarms 1` the left eye sees the arms from its own place, about 60 px right of where S5 (as main draws them)
   found them, so S5's boxes no longer frame them; the grip's and the far street's stay S5's. Pass, with `seatarms 1`:
   exit code 0 (the fist and the forearm `within` 24 px of the grip's shift, neither 0.0 px: at pass a's place the grip
   about -118 px, the fist and forearm -100 to -140 px); the far street's own shift within 0.5 px of the same place's
   `seatarms 0` burst's. With `seatarms 0`: the fist and the forearm 0.0 px again (`OFF` against the grip, exit code 2:
   main's picture, the switch's own doing). At the nose-up stop add the cross-bar (`barleft:240,1452,720,1572;
   barright:1700,1452,2200,1572`, the session's, 0.0 px as main draws it; at 0.25-0.4 m from the eyes it shifts 145-230 px,
   so `-Range 300`): with `seatarms 1` -100 px or nearer, the forearms beside it alike; with `seatarms 0` 0.0 px. Exit
   code 1 (a patch not told: flat, out of the picture, no clear best): pick it again, never pass a place on it.
3. **Both eyes alike in what crosses what**: at the nose-up stop the mount plate over the right upper arm in both eyes or
   in neither (it was the right eye's alone, `p5_seat_b_up_p00_R`); the forearms against the cross-bar the same in
   both eyes (still behind it in both: the game's own pose, section 14.3; say so).
4. **The side-by-side pictures, finger by finger** (the owner's rule of 2026-12-02, `vanilla-animation-first`: the game's
   hand and ours at the same moment, in the same view, before he sees it). From step 2's pairs at each place: both gloves
   cropped from each eye at the same scale (`build\survey\s2_1202\scratch_p5\crop.ps1`), and one sheet a place
   (`sheet.ps1 -Files ... -Cols 2`): the game's as main draws it (`seatarms 0`) beside ours (`seatarms 1`), the left eye's
   pair over the right eye's. Judged finger by finger: each palm on its spade grip and the fingers round it, no glove
   hovering off its grip or sunk into it, no finger through the grip, no hole, doubled edge or dark band on the gloves,
   forearms or sleeves (an arms' pass drawn with an unmoved 80-byte view-projection would show so: 14.6), the sleeve whole
   and never stretched, the same in both eyes. Judged by the session and by independent judges given only the sheets
   (contact, fingers, view). Any judge's fail fails S9.
5. **The head moved** (the arms must hold still in the world as the head leans: S8's question). At rest with `seatarms 1`:
   `headtest 0.10 0 0` (the head 10 cm right), then `headtest 0 0 -0.10` (10 cm forward), then `headtest 0 -0.05 0` (5 cm
   down), 3 s each, `headtest off` after. At each: the per-second lines with 0 from no place, 0 with another camera's rows,
   `a` and `b` as at rest, and the longest move as the place the views come from says (from the eyes' middle 32 mm
   whatever the head's place; from the game's camera it grows with the head's move); an eye burst at each through step 2's
   check (the fist and forearm within 24 px of the grip). A view from no place while the head is moved fails: the arms
   would flick between flat and placed as the player leans.
6. **The gun fired.** At rest with `seatarms 1`, the left button held 3 s by SendInput (as the second session's R8 burst,
   `build\survey\s2_1202\scratch_p5\seat5.ps1`'s fire; the game in front); `burstnow 1 1` written 1.5 s into it. The
   per-second lines through the fire: 0 from no place, 0 with another camera's rows, not known under a tenth (whether the
   camera shakes when the M2 fires, 12.3: a shake that moves the arms' view off every place shows here); the burst
   through step 2's check: the fists on the grips in both eyes.
7. **Nothing else changes**: `seatarms 1` against `seatarms 0` at the same place, the world's patches the same shift
   within 0.5 px; 72 frames a second in the seat (`Frame timing` lines; the line's own cost about 0.1 ms a frame); the HUD
   in both eyes as before (`Overlay: ... HUD draws in the left eye, ... copied into the right`).
8. **Scripted pictures untouched, and the hand-overs filmed**: no `Seat arms` line during the climb-in or the get-up scene
   (there the body lock's `Camera: the body's first-person views turned with the head ...` lines, as before). Dense films
   with `seatarms 1`, both eyes: `burstnow 16 3` written 4.4 s after the use (`Use: the game used the prompt ...`): 16
   pictures 42 ms apart over 0.63 s, across the climb-in's end at 4.77-4.90 s after the use, where the body lock hands the
   arms over to the seat's placement; and `burstnow 16 4` written 75.4 s after the use: 16 pictures 56 ms apart over 0.83 s,
   across the get-up scene's start (75.8-75.9 s after the use in the second session's two passes), where it hands them
   back (each window still covers its moment with the weapon.txt read up to 0.25 s late). Checked picture by picture, both
   eyes: the arms never jump between two pictures more than the scene's own move, never flat in one eye and placed in the
   other, never doubled or gone. A jump fails.
9. **On foot and in the rides**: no `Seat arms` line after the move-out; `Hands: draws placed for the left eye N, the
   right eye N` back to equal counts with the rifle drawn. In every ride of S7 with `seatarms 1` (Rock's opening ride,
   the police car, Swordbreaker's opening ride): no `Seat arms` line (the player keeps his own soldier, or the seat isn't
   told by its measured name: then the one `Mounted gun: seatarms 1 not here ...` line). Swordbreaker's truck with
   `seatarms 1`: the `not here` line, no `Seat arms` line (as the owner played it); with `seatarms 1 any`: steps 1-5 there.
10. With `mountgun 1` (after S4 passes): S4's sweep with `seatarms 1`: the gloves stay on the grips as the M2 swings (the
   bursts at 0, 5 and 10 s: the fist's shift within 24 px of the grip's at each, and step 4's sheet at each).

**S8. The owner in the headset (R10 and both triggers).** With `mountgun 1`: both grips on the handles, the gun swept by
both hands together, then by each alone; a seated torso's turn of 20 and 45 degrees each way (R10: does the gun turn as
much as the torso, about twice, or the other way?); the right stick's turn (is 90 degrees a second right? `mountturn N`
to try others); either trigger fires only with its own grip squeezed, a trigger alone nothing; the climb-in's end cut;
the zoom (left trigger: nothing should happen). With `mountgun 0` (today's way) and `seatfix 1`: the right trigger
fires, the hand (mouse aim) turns the turret, the stick spins it, the view never hops. After S9 passes, with `seatarms 1`
(and `mountgun 0`, then 1): the gunner's hands on the grips at the grips' depth, holding still in the world as the head turns
and leans, the same in both eyes up close (look at the gloves with one eye shut, then the other); then `seatarms 0` for the
difference (the hands far off, the plate across the arm in one eye). The owner's words decide R10's row and whether each
switch goes on by default; for `seatarms`, only in the Humvee's seat it was proven in (12.3: any other seat first passes
S9 there with `seatarms 1 any`).

## 7. Filling the rows and proving it in the game

**Filled 2026-12-02 (lane-mount50-1202), from Uprising's run:** A's steps 1 to 3 (the reader's layout, its proofs borne
out by `build\bf3_mem.exe` offline: `mountguntest` g8) and B's 6 and 7 for the Humvee, by the mouse (its pivot, camera,
rigidity, stops, eye, climb-in, the mouse's answer and degrees a count, the rounds' line, the left button: section 11),
plus its place (the new row that tells its seat while its name isn't read). B's 9 is done against an angle turret built
from R5's numbers (`mountguntest` a1-a12, e2); B's 10 is built behind weapon.txt `mountgun 1` (section 12). **Left:** A's
4 and 5 and C's 11-19 are section 6.1's S2 to S8 on the Humvee; the truck's every row (it is reached only by
Swordbreaker's route, section 6); the steps below stay as written for the truck.

Nobody in the headset first (the stand-in and the films, as every runbook round), then the owner. Every compile and
offline test at Idle priority while the game runs; weapon.txt in its hand-over state after each round.

**A. Fill the reader's rows (R3), then prove the reader alone.** Any seat gives the player's two places (section 6's
"cheaper first"): Rock's Growler ride or Swordbreaker's opening ride before the truck.
1. In a seat: `tools\dwords.ps1 -Chain 1F80B58,30,BC,0 -Start 0x380 -Length 0xC0` on foot, then seated; the pointer that
   changes to an object whose type is the vehicle's, and the small integer (the entry index).
2. `tools\owner.ps1` / the vtable's getType on that pointer (its type name), `tools\fields.ps1` on it (its data pointer;
   the data's type name and its name: a pointer to characters or the characters inline), `tools\findcode.ps1` on
   `build\bf3_mem.exe` for the code that reads the player's two offsets (each one's bytes and address).
3. Write them into `seatread::kLayout` (`src\seatread.h`): each row `measured` true, its value, its source in its comment.
   Rebuild; `mountguntest` must still pass (g1 checks the shipped layout: change it to expect a proved layout, with the
   game's own bytes in `build\bf3_mem.exe` as stancetest's proofs do).
4. In the game: the log's `Mounted gun: the seat is read from the game (...)` at the first level, no "isn't as bf3.exe
   1.6.0.0 has it"; in Rock's ride (a Replay Missions load, said first) `a vehicle's seat (entry N of <name>): no gun's,
   as before`; on foot again, nothing. Nothing else changes anywhere.
5. Reach the truck (section 6's route) and get on with the use button (R1): the log's `Mounted gun: a vehicle's seat
   (entry <N> of <name>): no gun's, as before` names the gunner's entry and the vehicle's name. Write the truck's
   `kRowEntry` and `kRowVehicle` from it (`src\mountgun.h`, `kGuns[0].m`); rebuilt, the same seat says `the truck's .50
   ...'s seat (entry 1 of <name>), kept as before: <first row> not measured yet`.

**B. Fill the gun's rows (R4-R7), then build the runtime parts (section 5's list).**
6. R4 with `viewlog` and known mouse moves (frames with no input fitted): `kRowPivot`, `kRowCamera`, `kRowCameraRigid` (a
   yes or no), `kRowPitchLimits`, each checked against the dump's figure beside it (a measurement far off the dump's is
   said and looked at, not taken).
7. R5 (the mouse first; the pad with `mountprobe` once the outputs are built): `kRowLag`, `kRowMouseAnswer` (and
   `kRowPadAnswer`), `kRowInvert` (the invert run: the key, its value, which it flips), `kRowMouseYaw`, `kRowMousePitch`,
   `kRowPadYaw`, `kRowPadPitch`, `kRowBarrelLine` (the burst with the view turned away: a yes or no), and R2's
   `kRowFires` (a yes or no).
8. R6 (`tail` in the seat, the game's palms at four yaws and three pitches): `kRowHandleLeft`, `kRowHandleRight`,
   `kRowEye`; step 2's `kRowArmsDraws`, `kRowCrosshairDraw`. R7: `kRowClimbIn`.
9. Run `mountguntest` with the measured truck in place of the test table (its steering rows in the simulated turret:
   t1's, t17's, t18's and t21's criteria must hold with them).
10. Build the seat's view and the outputs (the profile's invert key read for `SignOf`, `SeatSteer` each frame, the seat's
    scripted grips for the films); set `kBuilt` true; rebuild; every offline program, at Idle priority.

**C. Prove it (nobody in the headset, then the owner).**
11. On the truck: the log's `Mounted gun: the gun's climb-in: the truck's .50`, then `on the gun` 1 s to the climb-in's
    measured length and a second later; the view still in the room while the turret moves, the head free, the horizon
    level.
12. The stand-in's scripted hands (freehands.txt's seat test, with the runtime): both grips squeezed and swept 25 degrees
    each way and up and down: `mountlog 10` shows the target, the game's angles, the error and what was sent; the gun
    follows within a few degrees and settles with no overshoot; one hand alone; no hand: nothing sent; no "the steering
    stopped" line. Then the pitch held at each stop: at most "a stop found" (never a stop of the steering).
13. The right stick (F17): the body and the gun turn together, no mouse X sent (the log's "Turn steps" line shows none
    from the turn thread), the eye's speed at most 0.75 m/s.
14. Either trigger fires only with its grip squeezed (a film's trigger alone: "no grip on a handle, nothing fired"); the
    overheat stops it; the button up after (no lone release).
15. Nothing stray in the log, with nobody in the headset too: no stance key, no Left Ctrl, no walk, no holster or weapon
    key, no zoom, no jump, no look writes, no search's nudge or view tilt ("busy" at most), no quick-time press, no
    grenade launcher.
16. The invert and the guards, on purpose: the game's vehicle invert switched before the launch (the profile key
    flipped): the first move goes the right way (`SignOf`). Then switched back in the game's options while seated (after
    the mod read the profile): the next move stops within a few degrees, the log says "the steering stopped on the
    pitch: the turret turned the other way ...", and the seat works as before till it's left (the look written, the
    stick through the mouse); left and taken again after a relaunch, steering again. The profile back to the owner's.
17. The earthquake and the pull-out, the end scene, the mission's end; a death on the gun and the checkpoint after it:
    the log's `Mounted gun: on foot` each time, the free hands back with the soldier's gun.
18. The never-break list on foot after the seat: aim follows the gun, the view still, the stick turn's sign, walking,
    shots landing, both eyes, 72 fps, the grip holding, a reload by hand. The self-test.
19. The owner: the feel of the handles on the truck's post; `mountpush` both ways; the orbit's speed.

Step 2: R10's turn centre first (both guns), then the gloves on the handles from the shoulders at full turn and pitch
(no stretch, wrists bent), takes and let-goes, the buzz stopping at the overheat, the crosshair gone, then Uprising's
Humvee from the climb-in to the Osprey.

## 8. The owner's questions, settled (2026-11-25)

1. On the truck, pushing the handles left swings the barrel right, as on a real post-mounted gun: **as is**. The gun goes
   where the hands put its handles.
2. Turning past the arms' reach: **the right stick, as on foot**; the body turning by itself at the edge (`mountpush`)
   stays off by default (built in the law, `mountgun::PushTurn`, off).
3. **Either trigger fires while its grip holds a handle.**
4. (The review's sixth finding, mine to settle with question 2's answer) The truck's stick turn is an orbit of the eye
   about the post: **a smooth turn as on foot, held to 0.75 m/s of the eye** (68 degrees a second on the truck), not a
   snap orbit the mod doesn't have. For the owner to feel at step 7.19.
5. (The second review's third finding, mine: players first) When the steering stops itself, the seat goes back to
   **today's behaviour for the rest of that seat** (the stick turning the turret through the mouse, the trigger firing),
   said in the log, never a gun nothing turns; and a push into a pitch stop that the turret doesn't answer is a stop
   found, never a fault (a row a little off, or the truck on a slope).

## 9. Not verified

Everything in sections 2 and 3 is read from the dump and the code. The pivot, camera and weapon places are the data's
component transforms summed at rest; the handles, the seat's draws, the turret's response, the seat's place in memory,
the climb-ins' lengths and which seat E gives on the truck are not known until section 6 is run. Uprising's time on the
gun is the data's chain of events with one runner's path in it, not a measurement. The steering is tested against a
simulated turret built from the dump's numbers as read (a rate input approached a part of the way each tick); the game's
own equations for its rotation bodies are not in the dump, and R5's step responses are what the law's rows come from.
The guards' thresholds (half a degree from rest, a tenth of the asked turn twice running, a quarter against it, ten
degrees in which a stop may be found) are set against that turret and the reviews' probes, with no false stop in t21's
134 runs; the game's own turret may show what the simulation doesn't (a stop that rebounds, camera noise at rest), and
section 7's step 12 (the films and `mountlog`) is where that shows. A no-answer at the least input alone says the least
row is too small.

How it was read: the vehicles' and weapons' files fetched from the dump (`Vehicles/technicaltruck/*`,
`Vehicles/HumveeArmored/*`, `Vehicles/common/1pOpenGunner_CameraConfig`, the open gunner's pad curves, the three
`Mounted_*_Firing` files), the levels' and `Input/*` files from a local copy of it, by three small readers in the
session's scratch folder (`mounted_a6`; **not in the repository**, a working aid only): a vehicle's component tree with
its offsets summed (it must skip excluded parents: section 2.5), a seat's input bindings per concept, and a level's
event graph (the earthquake area's in `eq_events.txt`).

## 10. The review of 2026-11-25 and what became of each finding

| # | Finding | Resolved |
|---|---|---|
| 1 (high) | The right stick already turns the turret through the mouse when the look writes stop (`g_turnDirect` false: `SetMouseTurn`/`TurnThread` send mouse X, the ring's turn); built as written, the seat's quiet look would have sent the stick to the turret, fighting the steering and turning it in the climb-in | Section 3 names it; 4.5 and 4.8: in the seat the stick is always taken directly (`mountgun::StickDirect`, wired in xr_runtime.cpp's `input::UpdateTurn` call), its turn to the body; q3: 2 s held, no count sent (today's routing: 2160); R2 expects it and asks whether today's DLL already finishes Uprising |
| 2 (high) | Seats no row matches were "Seat, scripted": Rock's ride, Guillotine's and Kaffarov's cars, The Great Destroyer's police car would have lost the look and the free hands | 4.1: only a seat told for a gun by measured rows, every row it needs measured and the runtime built, is ever one; every other seat exactly as today; s2-s7 (a passenger's seat, the ride, the police car, the truck with rows unmeasured, one row missing, the runtime not built), s10 the first table shown failing |
| 3 (medium) | The Humvee's pad curves are the truck's (the "none" was an excluded duplicate's) | 2.5 corrected; one curve for both (`kGuns`' dump rows, r4); R5 measures the pad's table at the curve's knees through the game's own dead zone (four points missed half the rate at the top) |
| 4 (medium) | The learned gain can't survive a flipped sign, the dead zones, the momentum threshold or the coast | 4.6: the guards (a wrong sign by the turret's acceleration against a hard push, no answer: the axis stops, said; t7, t9; without them t8 runs into the stop); the least input held through its delay and lag, a standing error under its coast, never a hunt (t5); the strength learned only in sustained one-way pushes (t10; the first learner off by up to 26%, t11); the profile's keys to scale the rows (with the outputs); R5 with the invert run and the least step; the mouse by default. **Not closed by that build**: its guards armed on hard pushes only, so a small first move with the invert on still ran the pitch into its stop (the second review's second finding); closed in 10b |
| 5 (medium) | The take offsets kept in the world frame; the let-go on a raw distance | 4.4: the offsets in the holding frame (the hands' line, or the body), turned with the stick's orbit (h10: 0.0004 degrees; the world frame 11.5 off, h11) and a torso's turn; the let-go after the offset (`Apart`). Found building it: on the Humvee a seated torso's turn overturns the gun and leaves the hands up to 42 cm from the handles (h12): R9's turn-centre row, the Humvee's step 2 let-go waits on it. (The second review: the truck too; now R10's row for both guns, 10b) |
| 6 (medium) | The truck's stick orbit at the on-foot 266 degrees a second carries the eye sideways at 2.9 m/s; "snap if set" doesn't exist | 4.5: the eye held to 0.75 m/s (68 degrees a second on the truck), the snap removed; section 8 question 4 (o1) |
| 7 (medium) | R5 can't tell the barrel's line from the render camera's | R5's burst with the view turned 30-40 degrees from the barrel; `kRowBarrelLine` a steering row |
| 8 (low) | The camera leans with the steering input: Y from it each frame wobbles the eye | 4.2: Y once at the climb-in's end (`BodyAtClimbEnd`); R4 fits the frames with no input |
| 9 (low) | The game's camera rows aren't kept by default | 4.2: the seat's view keeps its own copy, always (with the view, not built) |
| 10 (low) | The left trigger doesn't zoom today | Section 3 corrected; the seat's gate holds the right button up anyway |
| 11 (low) | 600 m/s, not 350; `OverHeatThreshold` 0.01 | 2.4 and 2.6 corrected |
| 12 (low) | R3's chain needs its last step; start at 0x380; no word holds the stick left | R3's command corrected; R2 uses F17 (right); `mountprobe` with the outputs (4.12) |
| 13 (low) | The quiet list missed the weapon buttons, the head's crouch, the left stick's click, F and Q | 4.8: one gate on every mapping but the fire, the use and the recenter, wired (input.cpp's loop, the stance, X and the D-pad, the walk, the quick-time grips: F and Z are the grips' quick-time keys; the mod sends no Q anywhere) |
| 14 (low) | Step 1 makes firing need a squeezed grip | The owner's call (question 3): it does; the README and CHANGELOG line when it ships (4.7) |
| nit | The scratch readers aren't in the repo; PLAN A6's "overpass MG" | Section 9 says so; PLAN A6 says the overpass gun is the bridge's M249, a gun in the hands |
| outside | `docs/research/missions/uprising.md` published the local scratch path | Replaced by the short form destroyer.md uses |

## 10b. The second review (2026-11-25, of 1e2db2b) and what became of each finding

That review built the merge base, the branch, main and a trial merge with every offline program, and ran probes of its own
against the law (a read stuck at the start angle, a read flipped, scaled or a frame wrong, the rows a tick or three lags
off, the invert on with small moves, pushes into a stop short of its row, a seated torso's turn, a lost hand). On foot
nothing changed, and the first review's two high findings were closed. What it found, and what became of it:

| # | Finding | Resolved |
|---|---|---|
| 1 (high) | A read that is fresh but doesn't follow the turret (a camera copy from another camera, stopped updating, or following the head bone) ran the turret away: both guards armed on hard pushes only, so a small error never tripped either (0.5 degrees of error: the turret 28 degrees on in 20 s; 13: 723); `Learn` silently dropped a zero answer | 4.6: every push held one way is judged against the turn it asked, whatever its size, window by window (under a tenth twice running: no answer) and, from rest, at once; t17 (0.25 to 40 degrees off, both inputs: stopped within 2 s, the turret 1.5 degrees on at 0.5 of error, 43 at 40), t20 (a deaf game at 0.5 degrees); the review's own probe A run again: stopped every time |
| 2 (medium) | Finding 4 of the first review not closed: with the game's vehicle invert on, a small first move ran the pitch into its stop and held it there sending every frame; the yaw went 29 to 32 degrees the wrong way | `kRowInvert` (R5's invert run) and `SignOf`: the pitch's sign flipped for a player whose key differs (r10); a push from rest judged at once, the first move probing the sign (the review's "probe at the take"); the windowed judgment catches a gun pinned at the other stop; t18: 0.5 to 15 degrees, the pitch at its 20-degree stops or the yaw free, both inputs: stopped after 0.9 to 5.8 degrees the wrong way |
| 3 (medium) | A guard's stop left a dead gun: the state stayed "on the gun", the quiet list on and the stick off the mouse, so that axis couldn't be turned at all for the rest of the seat | `mountgun::SeatSteer` and `StopSteering`: a stop on either axis ends both axes' steering and the next `SeatStep` puts the seat to Other seat, today's behaviour, till it's left, said in the log (s11); section 8 question 5 |
| 4 (medium) | The yes-or-no rows passed whatever they said (the rounds along the barrel, the left button firing, the camera rigid on the gun) | `RowKind::yes`: `Ready` asks for the yes and names a row measured as no (r7); the camera's rigidity is the steering's row too (it reads the game's gun off the camera) |
| 5 (medium) | A seated torso's turn parts the hands from the handles on the truck too (13 cm at 20 degrees, 34 at 45; one hand lopsided), not on the Humvee alone | 4.4 rewritten for both guns with h12's numbers (both hands and each alone); `kRowTurnCentre` a row for both guns (R10, in the headset), step 2's hands and their let-go by distance waiting on it |
| 6 (low) | The aim search's view tilt (24 counts of mouse X and Y) wasn't gated | aim.cpp `TiltView` sends nothing in a gun's seat (4.8) |
| 7 (low) | The M320's shot wasn't gated and its grip flag went stale in the seat | hands.cpp `M320HeldBy` says no hand on the launcher in a gun's seat, so a trigger there is never the 40 mm's (a shot already under way finishes as before) |
| 8 (low) | The headless paths (`HeadMoveAlone`, `FireAlone`) weren't gated, so a film couldn't prove the seat's rules | gated as `Sync` is: no Left Ctrl, no walk; a film's trigger by the seat's fire rule (no grip on a handle: nothing fired, said) (4.8) |
| 9 (low) | One unread frame dropped the seat to on foot and restarted the climb-in | a read missed holds the seat 0.25 s; only a read saying no vehicle or another seat ends it at once (4.1, s12) |
| 10 (low) | A lost hand's place fed the change of holding frame (30 cm off: the other's target 7.6 degrees; (0, 0, 0): 10.3) | `PairHeading` asks both hands tracked; a lost holding hand changes the frame from the last frame's heading (h15: nothing moves) |
| 11 (low) | Half-filled rows passed (a measure's numbers defaulted to 0; `Ready` read the first only; a 4-point pad table's most became 0) | every number not filled is not a number; `RowState` asks every number a row needs, a table's pairs whole and rising with no gap (r8); `PadTableOf` stops at the first pair not filled |
| 12 (low) | Numbers from no source in the law's interface (the `AxisRows` defaults, the `Geometry`'s pitch default, the climb-in's 6 s) | `AxisRows` and `Geometry` default to not a number and are refused (`RowsReady`, `Solve`); `AxisRowsOf(gun, axis, way)` tested (r9), the per-way rows split out (`kRowPadAnswer`, `kRowMouseAnswer`); the climb-in's length a row (`kRowClimbIn`, R7) |
| 13 (low) | q3 and s10 re-implemented the stick's routing inside the test, so nothing offline exercised the high finding's closure | the rule moved into `mountgun::RouteStick`, `StickAmount` and `MouseTurnRate`, which input.cpp's `UpdateTurn`, `TurnAmount` and `SetMouseTurn` now call; q3 runs them (s10 shows the first table's states, which need no routing) |
| 14 (nit) | PLAN.md A6 still said step 1 turns the gun by the right hand's aim or the stick; `mountseat::Frame` read the player chain every frame after the reader was off | PLAN.md A6 says the two grips and the right stick; `Frame` reads nothing once the reader is off for the run |

Found settling them: a push into a pitch stop that the turret doesn't answer is now the stop found, the target held inside
it (a row a degree or two off, the truck on a slope: its pitch is held in the world); before, that was either no stop at
all (a push held into the stop forever) or, with the new guards, a false stop (t19). And no false stop anywhere in the
review's own probes F and G or in t21's 134 runs.

## 11. The rows: every number the build needs, and where it must come from

Filled 2026-12-02 from Uprising's run (build\handover\UPRISING_RUN_2026-12-02.md, Part 4; its files build\survey\up1202\
R3_*.txt and the scratch folder's `view_r2.txt`, `seatpass.txt`, `py\circle.py`, `py\steps.py`): the reader's layout whole,
13 of the Humvee's rows; the second session of 2026-12-02 its vehicle's name and R8's two (16; section 14.4). The truck's: none (2026-11-25's run never reached it; the owner played it on 2026-11-26 with
nothing measuring). The code refuses on the first row a need names (`mountgun::Ready`, `RowState`, `seatread::Prove`), and
`src\mountseat.cpp` says it once a run ("Mounted gun: the truck's .50 ... is not steered by the hands: the gunner's entry
index not measured yet ...", "Mounted gun: the Humvee's M2 ... is steered by the hands with weapon.txt mountgun 1 (told by
its entry and its place, its vehicle's name not measured ...): off now, as before").

The seat's reader (`seatread::kLayout`, `src\seatread.h`), all R3, borne out by the game's code at the first level and
offline in `build\bf3_mem.exe` (`mountguntest` g8):

| Row | Measured | From |
|---|---|---|
| the player's attached controllable | ClientPlayer +0x3D0: 0 on foot, the vehicle seated | R3_onfoot_0831.txt, R3_onfoot_humvee_0835.txt, R3_seated_0836.txt, R3_jetseat_0903.txt |
| the player's entry index | +0x3D4: 0 on foot, 1 in the Humvee's gunner seat and the jet's rear seat | the same dumps |
| the player's controlled controllable (the soldier's place, a reader row since the review of 2026-12-02) | +0x3D8: the soldier on foot, **the vehicle in both seats measured** (the plain fixes' cause); a seat where it is still the soldier (a ride with the player's own gun) is never a gun's and gets no plain fix | the same dumps; god.cpp's soldier pointer |
| the vehicle's type name | ClientVehicleEntity (vtable 0x02148040, the Humvee's and the jet's) | R3_jet_types_0903.txt; the image (g8) |
| the vehicle's data | +0x14, a VehicleEntityData (vtable 0x021BDEA8) | R3_vehicle_DE90B4C0.txt, R3_jet_types_0903.txt |
| the vehicle's name | its data's Mesh +0x170, an asset whose +0x8 points at the name ("vehicles/f18_sp03/f16_sp_ride_Mesh" on the jet); its NameSid +0x1A0 beside it (null on the jet) | VehicleEntityData's reflection fields (`fields.ps1 -Address 02434AF8`); `strptrs.ps1` |
| the code | `8B 81 D0 03 00 00 C3` at 0x00812E00, `8B 81 D4 03 00 00 C3` at 0x00812D90 and `8B 81 D8 03 00 00 C3` at 0x00812D80 (the third a proof since the review of 2026-12-02) | `findcode.ps1` on build\bf3_mem.exe; the image (g8) |

Each gun (`mountgun::kGuns`, `src\mountgun.h`), each measured on its own gun; every number a row has must be filled (a
table: two to six pairs, rising); the dump's figure only to check against. The Humvee's measured column is what the build
carries (the ring's axis point taken at the camera's height at rest; the ring's frame x to the driver's side, z ahead):

| Row | Its numbers | Needed for | The truck's dump figure | The Humvee's dump figure | **The Humvee, measured 2026-12-02** | From |
|---|---|---|---|---|---|---|
| the gunner's entry index | 1 | telling the seat | 1 | 1 | **1** (R1, R3) | R1, R3 |
| the vehicle's name | a text | telling the seat (or the place) | (R3's) | (R3's) | **"vehicles/humveearmored/spec/humveearmored_hmg_Mesh"** (the data's Mesh +0x170, its name +0x8; NameSid "Humvee"): the second session, read by a memory tool; told by it and checked by the place (14.4) | R3, S3 |
| the pivot from the ring's axis | 3 (m) | telling, the view, the steering | (0, 0.173, -0.024) | (-0.010, 0.495, 0.796) | **(-0.011, -0.340, 0.837)**: the pivot 1.005 m ahead of and 0.340 m below the camera at rest | R4 |
| the camera from the pivot | 3 (m) | telling, the view, the steering | (0, 0.202, -0.608) | (0, 0.268, -0.978) | **(0, 0.340, -1.005)**: an arm of 1.061 m (the dump's 1.014) | R4 |
| the camera rigid on the gun | a yes (1) or no | the view, the steering | (none) | (none) | **yes**: height 62.545-62.547 and the offset along the gun the same round a whole circle; a sideways lean of 0.11 m with the yaw's input, held, the zoom setting it back | R4 |
| the pitch limits | 2 (degrees) | the steering | -20, 20 | -35, 35 | **-28.6, 30.8**: 27.6 down and 31.8 up from rest, the camera about 1 degree down at rest | R4 |
| the left handle | 3 (m) | the rate law's steering, step 2's gloves | (0.139, 0.032, -0.307): the left hand's IK point | (none) | not measured: **R6's table below**; the angle way takes the handles where the hands close till then | R6 |
| the right handle | 3 (m) | the same | (none) | (none) | not measured: R6's table | R6 |
| the gunner's eye | 3 (m) | the view | (0, 0.375, -0.632) | (-0.010, 0.763, -0.182) | **(-0.011, 0, -0.168)**: where the camera rests, 0.165-0.172 m behind the axis (the dump's 0.182), 0.007-0.016 m to the right; R6 may move it to the gunner's head | R4 (R6) |
| the climb-in's length | 1 (s) | the view | (none) | 4.33 | **4.9**: a scripted camera of 4.77-4.90 s, four passes | R1, R7 |
| the turret's time to speed | 2: yaw, pitch (s) | the rate law | (none) | (none) | not needed by the angle way (no momentum): left unmeasured | R5 |
| the mouse's answer | 5: its delay (s), X's sign on the yaw, Y's on the pitch, the least count step's share of the most a frame takes, each axis | the mouse's way, the angle way | (none) | (none) | **0.045, +1, -1, 1/110, 1/100**: the camera's first turn 1-3 frames after a move (0.018-0.045 s); right turns right; down puts the nose down; one count turns it | R5 |
| the pad's answer | 5: the same for the right stick | the pad's way | (none) | (none) | not measured (not needed: the mouse sets the angle) | R5 with `mountprobe` (not built) |
| the game's vertical invert | a text and 2 | the rate law | (none) | (none) | not measured: the angle way probes the sign at the first push instead (a wrong one stops it within 2 degrees) | R5's invert run |
| the rounds along the gun | a yes (1) or no | the steering | (none) | (none) | **yes**: the turret at yaw 90, the view 35 degrees down, the hits along the barrel | R5 |
| the left mouse button fires | a yes (1) or no | the steering | (the binding: yes) | (yes) | **yes** | R2 |
| the yaw's and the pitch's rate at the stick | 2 to 6 pairs each | the pad's way | the curve's dead zone to 0.15 | the same | not measured | R5 |
| the mouse's X and Y | 2 each: degrees a count, the most counts a second | the mouse's way, the angle way | (none) | (none) | **X 0.1083 and 7920; Y 0.105 and 7200**: +-20, 50, 100 counts -> +-2.17, 5.42, 10.83 degrees, 200 clipped at about 110 a frame, a steady 5 a frame 37.3 degrees at 1.2 s; Y 20, 50, 100 -> 2.1, 5.2, 10.5 degrees (100 whole in one frame); the most a second is a frame's most at 72 frames | R5 |
| the gunner's arm draws | 2 | step 2's gloves | (13755/15051 expected) | (the same) | not measured: R6 | R6 |
| the seat's crosshair draw | 1 | step 2's HUD | (none) | (none) | not measured: R6 | R6 |
| the hands' turn's centre | 1: 0 about the ring's axis, 1 about the body | step 2's hands and let-go | (none) | (none) | not measured: R10, the owner | R10 |
| **the gun's place** (new) | 3 (m): the ring's axis (x, z), the camera's height at rest (y) | telling the seat while its name isn't measured | (-609.0, 80.67, -2091.8): the truck's origin and its parts | (126.44, 61.97, -68.18): the prefab and its parts | **(126.532, 62.115, -68.154)**: two fits within 7 mm; the camera at rest at 62.10-62.13 | R4 |
| **the gun's firing state** (new, 2026-12-02) | 7 offsets and a text (the three objects' vtables) | step 2's buzz (`kNeedBuzz`, not built) | (in memory) | (in memory) | **[vehicle + 0x320] + 0xB0 the weapon, [its + 0x4] the WeaponFiring; heat + 0x104, penalty + 0x108, trigger held + 0x101, overheated + 0x102**; "ClientChildComponent 02147838, weapon 0214C9F0, WeaponFiring 021AD810" | R8 |
| **the gun's heat** (new, 2026-12-02) | 4: a round's heat, the cooling a second, the penalty (s), the rounds a minute | step 2's buzz | 0.075, 0.5, 1.2, 550 | the same | **0.075, 0.5, 1.2, 550**: the poll's sawtooth +0.185 a second, 1.000 after 4.9 s of fire, the penalty's first read 1.167 (a 30 Hz tick after the overheat), a round every 0.109 s | R8 |

**The truck against the game's data (2026-12-02's check).** Its dump figures stand as summed in 2.2 and checked by
`mountguntest` r3; its place row's dump figure is new: the truck spawned at (-610.41, 78.44, -2091.80) facing -x puts its
ring's axis 1.414 m behind its origin, at x -609.0, and its camera at rest 2.226 m up, at 80.67, beside the objective's
marker (-609.0, 79.9, -2091.2). None of it is measured: the truck's every row stays unmeasured, so its seat is never
told for its gun and stays as before, the switch on or off. With `mountgun 1` its gunner seat (entry 1, if R1 finds it so)
would match the Humvee's by its entry (the Humvee's name isn't measured), but the player gets in from 2.6 km away from the
Humvee's place: another vehicle's seat, as before, from its first frame, nothing of the climb-in's quiet list (`mountguntest`
s5; before the review of 2026-12-02 it had the quiet list through its climb-in, up to 5.9 s). The owner finished
Swordbreaker on the truck on 2026-11-26 with mouse aim turning it by the hand (build\logs\bf3vr_1126_owner_play_swordbreaker.log,
03:30:48-03:31:17); with `seatfix 1` the plain fixes keep that and take away the look search's nudges and holds there (it
searched every 1-2 s in that seat), if the truck's +0x3D8 is the truck as the Humvee's was (its 2026-11-26 log's "isn't a
ClientSoldierEntity" says it isn't the soldier there).

**R6's table: to be filled from section 6.1's S5** (per gun; points in the gun's frame from the pivot, metres: x to the
driver's side, y up, z along the barrel; a grip's frame as its three axes in the same frame; "at the 12" = the spread of
each number over the four yaws and three pitches, under 0.01 m for a rigid hold):

| Number | The truck | The Humvee | Spread at the 12 | Into |
|---|---|---|---|---|
| the left palm's point | | | | `kRowHandleLeft` |
| the left palm's grip frame (x, y, z axes) | | | | step 2's glove (a new row) |
| the right palm's point | | | | `kRowHandleRight` |
| the right palm's grip frame | | | | step 2's glove |
| the gunner's head against the camera at rest | | | | `kRowEye` (moved if 0.03 m or more off) |
| the glove draws (index count / start), their pass and stencil | | | | `kRowArmsDraws` |
| the crosshair's draw, the heat bar's | | | | `kRowCrosshairDraw` |
| the recordings (build\survey\up1202\R6_*.bin) and pictures (screenshots\...) | | | | the side-by-side check, finger by finger |

Until the table is filled no hand pose of the mod's is drawn in a seat: the game's own gunner arms stay as the game draws
them, with the switch on or off.

## 12. The plain fixes and step 2 by angle (2026-12-02, lane-mount50-1202)

### 12.1 The plain fixes, weapon.txt `seatfix` (since 2026-12-02 on without its line in the Humvee's gunner seat alone: 16.4, 17), in a seat whose vehicle the player controls

In both seats R3 measured (the Humvee's gunner seat, the jet's) the player's +0x3D8, which god.cpp, the stance reader and
the look's search all take for the soldier, is the vehicle: the controllable the player controls, beside the one he is
attached to at +0x3D0 (ClientPlayer's trio, the game's getters at 0x00812E00, 0x00812D90 and 0x00812D80). Two of today's
behaviours then went wrong in the Humvee (R2) and the truck (the owner's log):

- **The look's search walked the vehicle's memory and nudged its floats** about every 2 s (each nudge moved the Humvee's
  camera 3.5-5.3 cm: a hop in the view), proved a wrong pair once and wrote it every frame, and held mouse aim's
  corrections for 0.1-1 s a search. With `seatfix 1`, while `mountseat::InVehicle()` (the reader says the player's +0x3D0
  holds a ClientVehicleEntity and his +0x3D8 is that same vehicle; a read missed a moment holds it 0.25 s): `aim::Targets`
  starts no search (said once a seat), `Proves` nudges nothing (a search begun before the seat ends empty), `TiltView`
  sends nothing. Mouse aim goes on as while the angles aren't found (it is what turned the truck by the hand on
  2026-11-26); angles found on foot are kept and written again as soon as the soldier is back at +0x3D8.
- **The stance reader read the vehicle's first word as a soldier's** and gave up ("isn't a ClientSoldierEntity"), so the
  stick's crouch and prone went by belief in the seat (pressing X, a vehicle's countermeasures, and Z), and the vehicle
  pointer counted as a new soldier going in and out. With `seatfix 1` nothing is read from +0x3D8 in such a seat: the
  pose isn't known there (said once a seat), `input::OnFoot` is 0 (the seat, as before), the stance's soldier stays the
  one last read on foot, and the stick's stance presses nothing.
- **Never in a seat where the player keeps his own soldier** (+0x3D0 the vehicle, +0x3D8 still the soldier: expected in
  Rock and a Hard Place's opening ride, where the look angles were found by walking +0x3D8 on 2026-10-31 and the M416 is
  held seated, and in The Great Destroyer's police car, whose M9 needs the free hands and the look): there the look is
  searched and the stance read exactly as on foot, as on main (the review of 2026-12-02, its first finding; `mountguntest`
  p1, r12, s14). Nor with the reader not borne out (another bf3.exe): as before.
- **Since 2026-12-02 on without its line in the Humvee's gunner seat alone** (told by its vehicle's measured name,
  `mountgun::FixSeat`: run there headless and felt by the owner, "easier to maneuver"), `seatfix 1` in every seat the
  player controls (a test in the truck, the jet and the tank till S7 runs there), `seatfix 0` in none (sections 16.4 and
  17). Before that: **off by default** (the review's sixth finding: unproven in the game, it would have changed every vehicle seat of every
  level with no way back). Without the line every seat is exactly main's: the reader still reads each frame and says
  each seat once (the line S2 and S3 need), and nothing else changes. Section 6.1's S2 must prove it (the camera's hops
  gone, the pose read again on foot after the move-out, +0x3D0 back to 0 then) and S7 that no finished mission's ride
  changes; then it may go on by default. It changes no picture: in a gunner's seat the pose was already unknown on main
  (its type check failed there), and mouse aim turns the turret either way.
- Tests: `mountguntest` p1 (the reader's answer on made-up seats, the ride keeping its soldier among them), p2 (the
  wiring, the switch and its default, read from the sources: skips from a folder whose sources are main's before the
  merge), g1-g8 (the reader and its three proofs, the real image's), and every other program as before.

Found beside them, not changed (not this lane's): god mode's health top-up reads the soldier's data through +0x3D8 too, so
in a seat it finds the vehicle's VehicleEntityData, not SoldierEntityData, and tops up nothing (`god.cpp ApplyServer`):
the player can die on the gun with god mode on. The soldier is reachable from the player's +0x3C0 (a weak pointer whose
first word is the soldier + 4, on foot; not checked seated) if that is ever wanted.

### 12.2 Step 2 behind weapon.txt `mountgun 1` (off by default)

**Telling the seat.** The Humvee's name wasn't read, so a seat is the Humvee's M2 by its entry (1) and its place, and
only where the player controls the vehicle (his +0x3D8 the vehicle: a gunner controls his turret; a ride keeping his
soldier is never a gun's). Its place is checked twice. At the seat's first frame the player must have got in from near it:
his eye on foot (the game's camera of the player's kind, the last one read before the seat, no more than 3 s before it)
within 5 m across and 4 m up or down of the gun's place (`StartNear`, `FootNear`: in the run his eye stood 2.75 m across
and 1.22 m under it at the use; the prompt shows from 1.4-1.6 m and stands 1.6 m across from it), else the seat is
another vehicle's from its first frame, as before till it's left, never the climb-in's quiet list (Swordbreaker's truck,
a level begun in a seat such as Going Hunting's jet). At the climb-in's end the game's camera must stand within the eye's
distance from the measured axis and 0.3 m more across, and 0.3 m of its height at rest (`PlaceMatches`); not there, as
before till it's left. Once S3 fills the name, the name and both place checks tell it (a gun whose place is measured is
always checked by it: `mountguntest` s15).

**The view (4.2).** At the climb-in's end the body takes the game camera's yaw (the gun at rest straight ahead of the
room's front) and the ring's axis is taken once from the camera (`BodyAtClimbEnd`). Each frame after it the picture is
the body's yaw and the head's turn and nothing else (the published turn's look yaw is the body's: `PureRows`), from the
gunner's eye (`EyeAt`: where the camera rests with the ring facing the body) plus the head's own 6DoF move (headmove,
no eye's arm taken off: `ViewTurn::seat`), in the main, cull and first-person cameras alike (views.cpp's `MakeEyes`). The
game's camera swinging on its 1.06 m arm as the gun turns and tilts is never the view. A scripted camera while on the gun:
the scene's rules, nothing steered.

**The hands (4.3, 4.4).** A hand holds while its grip is squeezed (step 1's rule: no reach yet). While R6 isn't measured
each hand's handle is taken where that hand closes (`HandleFromHand`), kept at least 0.25 m along the gun from the ring's
axis on the handles' side (ahead of it on the Humvee: a hand under the chin, on or behind the axis 0.17 m in front of the
eye, would otherwise turn the ring by its every millimetre, or the wrong way) and from the pivot; each hand its own
(`HoldRules::own`). The design's law then puts the gun where the hands carry those handles (`HoldStep`, `Solve`, the
smoothing). No hand pose is drawn (the game's arms stay). The right stick turns the body about the ring's axis at the
seat's own rate, 90 degrees a second at most (`SeatTurn`, weapon.txt `mountturn N`, 20-270), the gun with it; the
on-foot 266 (and today's 265 through the mouse) is too fast to aim.

**The steering by angle (`AngleStep`, `SeatAngleSteer`; replaces 4.6's rate law for the mouse).** Each axis keeps where
the turret will stand once all that's sent has shown (the command): each count moves it by the degrees a count learned,
so a step is asked once (at most 100 counts a frame) and nothing twice whatever the game's delay. At each rest (nothing
sent for the delay and 0.15 s) the command is set where the turret stands and the turn made since the last rest is judged
against the turn asked (at least 1 degree): the other way by more than a quarter, a wrong sign; under a tenth, no answer
(or, pushing into a pitch stop within 10 degrees of its row, the stop found there, never a fault); else the degrees a count
learned from it (another player's vehicle mouse sensitivity). Till the first such rest the push is a probe of 2 degrees at
most from rest (a wrong sign stops it at 0.5 degree the wrong way, at once; another degrees a count throws it no further).
On the move, windows of 0.4 s and 2 degrees judge the same (two low windows for no answer), learning only past 0.8 or
1.25 of the row. Any stop ends both axes' steering and the seat goes back to as before till it's left, said. Nothing is
sent with no hand holding and no stick turn (after 0.3 s), with the game's window behind, or with the game's own zoom on
(its field of view under 0.8 of the seat's own: the turret's input is cut to 0.4 then, which would be learned wrong; the
headset's picture is never magnified, R2). A frame without the game's gun read (its weapon camera not written within
80 ms: the pause menu, a hitch, the watch armed again; the game writes it every frame in the seat) is no reading: nothing
sent and nothing judged, and the next frame with one starts each axis again from where the turret stands then
(`SeatAngleSteer`; the hands' holds go by the last gun read meanwhile). Before the review of 2026-12-02 such a frame's
angles, 0, were taken as a reading: a false stop one way, a swing of the M2 by about 80 degrees the other (`mountguntest`
a13 shows the old law doing both). The mouse moves go by `SendInput`, as mouse aim's.

**Fire, the zoom, Quest.** Either trigger fires while its own grip is squeezed (step 1's `FireDown`, the owner's call 3);
the left trigger's right button stays held up in the seat, so the game's zoom is never pressed by the mod; the M2 has no
optic, so no magnified picture of the mod's either. Every control is a grip, a trigger or the right stick: the Quest 2
and 3 controllers have them all, no D-pad, no View button; either hand on either handle.

**The view when nothing publishes a turn.** The gunner's eye is taken from the frame's view turn only while the seat is
still the gun's (camera.cpp's `BeginViews` asks `mountseat::State()`, which `mountseat::Frame` keeps each frame, the
headset on or not): with the headset idle and no stand-in nothing publishes a turn, and a seat left meanwhile (the
rocket's move-out) had kept every camera, the window's and OBS's picture and the game's culling at the old gunner's place
till the headset asked for frames again. Now they go back to the game's own camera place the frame the seat is left.

**Words.** `mountgun 1` (off without the line), `seatfix 1` (12.1, off without the line), `mountturn N`, `mountlog N` (a
line a frame: the target, the game's angles, the gap, the counts sent, the degrees a count learned, the hands, the body),
`mounttest N [fire]` (scripted hands for headless films: both grips held, the gun swept 25 degrees each way in 8 s and 8
up and down in 5 s about where it stood, the right trigger pulled at 5-6 s and 12-13 s with "fire", by the film trigger,
so the stand-in and the game in front are needed for the fire). The test runs only on the gun and only with the stand-in
on and neither controller tracked, as a test's X held (its hands replace the player's and its pulls fire the M2: never
under a player's hands): asked off the gun it is dropped, said; refused or cut short, said, with a controller tracked; a
read of weapon.txt while it runs leaves its end as it was; `mounttest 0`, or its line taken away, stops it.

**Tested offline** (`mountguntest`, 101 checks): the rows (r1 r2 r6 r11 r12), the states with the shipped rows and the
switch on and off (s5, s13, s14, s15), the reader (g1-g8), the handles taken where the hands close (h16, h17), the angle law against
a turret built from R5's numbers (a1-a12: steps of 2 to 90 degrees settling within 0.15 with under 0.25 overshoot, the
counts shown 0-2 frames late and settling in 5-30 ms; another player's 0.4 to 2.5 times the degrees a count learned within
15%; a sweep followed within the turret's own delay; a wrong sign stopped at 1.5-2 degrees; a deaf game stopped in 0.2 s; a
stop met short found; no hunt; never past 100 counts a frame; the seat's stop putting it back as before; the stick's rate;
no false stop in 288 runs; a13 a stale camera mid-sweep), the Humvee end to end (e2: two hands sweep the handles 25
degrees and 8, the turret within 2 degrees, settled within 0.02), the plain fixes (p1, p2). The rate law's checks
(t1-t21) and every other stay as they were.

### 12.3 What the game session must prove before `seatfix 1`, `mountgun 1` and `seatarms 1` go on by default

Section 6.1's S2 (the plain fixes, `seatfix 1`) first; then S3, S4 and S7 headless; then S8 with the owner. Not
verified offline, and each a reason to stop at S4: whether the gunner's gloves and the M2 stay where the game draws them
with the eye moved to the gunner's place and the head turning (R6's open question: world draws or first-person ones;
answered by the second session for the gloves: first-person views the game makes at one place for both eyes, the M2 a
world draw; with `mountgun 1` the gloves need `seatarms 1` too, section 14, S9 step 10);
whether the game's camera shakes when the M2 fires (the steering reads the gun off it: a shake would show as `sent`
counts while the hands are still); whether the mouse's counts reach the turret with the stand-in's films running (they
did in the run, by SendInput); the climb-in's end cut; whether +0x3D8 turns to the vehicle in the same frame as +0x3D0 at
the use (a frame between them is a frame of main's ways, said once). For `seatfix 1` also S7: what +0x3D8 is in Rock's
ride and The Great Destroyer's police car (the soldier expected: then those rides stay exactly as main's). Until the
owner's word after S8 both switches stay off and every seat is as main's.

**Since lane-seat4-1202 (sections 16.4 and 17) `seatfix` and `seatarms` are on by default in the Humvee's gunner seat alone;
the rest of this gate stands for every other seat (S7 before `seatfix` goes on there) and for `mountgun`.**

**`seatarms 1` (the gate, section 15's fifth finding).** In code it acts only in a seat told for a gun by its vehicle's
measured name (`mountgun::ArmsSeat`: today the Humvee's M2 alone), or with `seatarms 1 any` in every seat the player
controls. It may go on by default **for the Humvee's seat only**, after S9 passes there whole (steps 1-10, step 4's
sheets passed by the judges) and the owner's word after S8. **Any other seat** (Swordbreaker's end truck, a finished
mission the owner played on 2026-11-26; Going Hunting's jet; Thunder Run's tank) stays as the game draws it, default or
not, until S9's steps 1-5 pass in that seat with `seatarms 1 any` (the log lines, the disparity check, the side-by-side
sheets, both eyes alike, the head moved, nothing else changed), its vehicle's name is measured into its own row (R3: so
the code tells it), and the owner has seen it there. S7 and S9 step 9 show the finished missions' rides untouched with
the switch on (no `Seat arms` line in Rock's, the police car's or Swordbreaker's opening ride) and the truck untouched
without `any`.

## 13. The review of 2026-12-02 (lane-mount50-1202) and what became of each finding

Two reviews of the branch (862ade7 to af7a6e4) found ten problems, two of them high. Each was judged against the code;
every one was real. Settled on the branch after main was merged into it (96ba2a3: one conflict, three spots in
src/skin.cpp where both sides added weapon.txt words, both sides kept), and main merged again after the fixes (255f78a,
Guillotine's launchers: no conflict):

| # | Finding | Resolved |
|---|---|---|
| 1 (high) | The always-on plain fixes asked only +0x3D0, so they would also fire in seats where the player still controls his own soldier and gun (Rock's ride, The Great Destroyer's police car): no look search for the whole ride, the pose not read, the stick's stance dead | The reader reads +0x3D8 (a reader row, its getter at 0x00812D80 a third proof); the plain fixes (`InVehicle`) and a gun's seat (`TellGun`) only where +0x3D8 is the vehicle at +0x3D0, R3's measured premise; such a ride stays exactly main's (p1, r12, s14) |
| 2, 7 (medium) | A stale game camera reached the angle steering as yaw 0 and pitch 0: a false stop, or a swing of about 75-83 degrees once it came back; the hands' holds took 0 too | `SeatAngleSteer` skips a frame without the gun read (nothing sent, nothing judged) and starts each axis again from where the turret stands; the gun read within 80 ms (`camera::GameWeaponAnglesWithin`), not 200; `HoldStep` goes by the last gun read (a13: no stop, nothing sent stale, 3.2 degrees off at worst after; the old law shown stopping one way and swinging 81.7 degrees the other) |
| 3, 9 (low) | With `mountgun 1` every entry-1 seat of any level had the Humvee's climb-in quiet list (no free hands, no mouse aim, the fire by the seat's rule) for up to 5.9 s; after S3 a seat told by its name would never have its place checked | The start check by the player's last eye on foot (within 5 m across and 4 m up or down of the gun's place, no more than 3 s before the seat), and the end check for every gun whose place is measured, by name too (s5, s14, s15) |
| 4, 8 (low) | `mounttest` replaced the hands and fired the M2 under a player's hands; a request read off the gun (or left in weapon.txt) waited for the next take-up, even after its line was gone | The test only on the gun, with the stand-in on and neither controller tracked (refused or cut short otherwise, `FireDown`'s override too); a request off the gun dropped, said; its line taken away (or the file) stops it; a read while it runs leaves its end (p2 checks the reader's side) |
| 5 (low) | With the headset idle and no stand-in, the last published turn kept every camera at the old gunner's eye after the seat was left | The gunner's eye taken from the frame's turn only while the seat is the gun's (camera.cpp's `BeginViews` asks `mountseat::State()`, kept each frame with the headset on or not): the frame the seat is left, the game's own camera place again |
| 6 (high) | The plain fixes were always on with no switch, unproven in the game | weapon.txt `seatfix 1`, off by default; without it every seat is main's; S2 and S7 say what must be proven first (12.1, 12.3) |
| 10 (low) | S2 expected a stance line after the move-out that never comes for the same soldier, and failed on any line with "nudge" in it, which a search begun on foot can print once in the seat | S2 rewritten: the pose read again shown by the next crouch's line; nudges judged by the viewlog's `\| nudge` frames and a `kept a nudge` count above 0 after the climb-in |

Left open, as before the review: R6 (the handles' rows, so the handles are taken where the hands close and the gloves are
the game's own), whether the gunner's arms and the M2 stay in place with the eye at the gunner's place, the Humvee's name
(S3), the truck's every row, a shake of the camera when the M2 fires, the climb-in's end cut, R8 and R10, the invert and pad
rows, and god mode's top-up in a seat (12.1).

## 14. The gunner's arms in stereo, and the seat's items the second session left (2026-12-02, lane-seat3-1202)

The second game session of 2026-12-02 (build\handover\SESSION2_2026-12-02.md, part 5; the DLL 96ba2a3, nobody in the headset)
sat in the Humvee's gunner seat twice: it measured R8 and read the Humvee's names, recorded the game's palms (R6's raw
data, `build\survey\s2_seat_allrec.bin`) and took eye bursts of the game's own hands on the grips. Its critic found what
the session had called "both eyes look alike": that is the defect.

### 14.1 The defect, measured on the session's pictures

`tools\disparity.ps1` (new: each patch of the left eye's picture found along the same rows of the right eye's, the best
shift to a tenth of a pixel; its `-SelfTest` finds -94, 0 and -95.5 px shifts made up for it) on
`screenshots\s2_1202\p5_seat_a_hands_m30_L.png` and `_R.png` (pass a: the turret at yaw 72.0 and pitch -5.8 degrees, the
stand-in's head 30 degrees down; 2400 x 2400 pixels an eye, 105.9 degrees across):

| patch (left eye's pixels) | shift between the eyes | the difference there / at 0 (of 255) |
|---|---|---|
| the M2's right spade grip (1140,1085)-(1195,1190) | **-117.9 px** | 2.07 / 25.15 |
| the M2's feed cover (1010,1000)-(1170,1060) | -98.7 px | 8.40 / 18.62 |
| the gunner's right fist (1040,1230)-(1180,1330) | **0.0 px** | 0.70 / 0.70 |
| the gunner's right forearm (1130,1330)-(1270,1450) | **0.0 px** | 1.18 / 1.18 |
| the far street (450,150)-(750,450) | -4.0 px | 1.03 / 1.99 |

The eyes stand 64 mm apart and an eye's picture is 906 px to the radian at its middle (1200 / tan 52.95 degrees): the
grip's -117.9 px is 0.49 m from the eyes; the fist that holds it is drawn alike for both eyes, so in the headset the hands
sit at infinity, off the grips. Where they are drawn from: in both eyes' pictures the fists stand halfway between where
each eye should see them (at pass a the grips' middle is 62 px right of the gloves' middle in the left eye and 53 px left
of it in the right; at the nose-up stop, `p5_seat_b_up_p00`, the butterfly trigger's middle 50 px each way): one camera at
the eyes' middle (or the game's own camera), for both eyes.

Not the arms alone: at the nose-up stop (`p5_seat_b_up_p00_L/_R`) the beige cross-bar under the hands reads 0.0 px
at both ends ((240,1452)-(720,1572) and (1700,1452)-(2200,1572): a difference of 1.9 and 2.3 of 255 there, though it spans
the picture a few decimetres from the eyes), the turret's plates with the octagonal holes -0.4 and -0.2 px, the forearms 0.0
and -0.1 px, the right upper arm 0.0 px, while the M2's butterfly trigger reads -98.6 px and the far buildings -1.8 px. So
the gunner's seat has first-person parts of the turret (the bar, the plates) drawn with the same one-place views as the
arms, and the M2 itself and the rest of the vehicle drawn with each eye's own (at pass a a beige frame bar beside the right
glove reads -37.2 px: a world part about 1.6 m off).

Why, from the seat's log (`build\logs\bf3vr_1202s2_seat.log`, 11:55:56 on): the climb-in is a scripted picture, and there
the body lock moves the body's own views to each eye ("108 moved to their eye's place (the eyes 64 mm apart)",
11:55:51.740); at the climb-in's end ("Views: the game draws from its scripted camera no more", 11:55:56.047) the camera is
the player's kind and the body lock stops (`camera::BodyTurnWanted` false); the free hands sleep ("Free hands: asleep: no gun
drawn lately"), so the mod's own per-eye placement of the hands (skin.cpp ToArms) doesn't run either. The game's
first-person views in the seat: "First-person FOV: matrices rescaled ... 0" every second (none at the game's 55 degrees:
they come at the picture's 105.9 already), and the "Picture order" lines (11:55:58-11:56:09) show each pass beginning with
two first-person views whose eye is in the arms' space and whose rows are the view build's turned rows (F), the main views
in the world after them (?). So the game makes the gunner's views from a camera with the head's turn in it, at the picture's
field of view, but at one place for both eyes' passes. ("Hands: draws placed for the left eye 0, the right eye 0-180" in
the seat counts the mod's own draws, which went by a first-person view noted on foot: NoteFirstPersonView takes only views
at the game's field of view, and none came in the seat.)

### 14.2 The fix: weapon.txt `seatarms 1` (OFF by default)

In a vehicle's seat whose vehicle the player controls (`mountseat::ArmsMode`: his +0x3D0 the vehicle and his +0x3D8 that
vehicle too, held through a read missed 0.25 s; whatever `seatfix` says) **and that is told for a gun by its vehicle's
measured name** (`mountgun::ArmsSeat`, since the review, section 15: today the Humvee's gunner seat alone; `seatarms 1 any`
every seat the player controls, a test for the truck, the jet and the tank), in an ordinary picture (never a scripted one:
the body lock's, as before), each per-view upload is read as it comes, before anything else reads it (skin.cpp `SeatBody`,
right after the body lock and before the FOV fix; the pure rules in `src\seatbody.h`):

- **The body's own view** (352 bytes read as per-view constants by `viewturn::ReadPerView`; its eye in the arms' space,
  within 5 m of its origin; its rows one of the newest four view builds' turned rows within `viewturn::kRowsAlike`, about
  0.01 degrees; its eye one of that build's places to 3 mm, less whole metres: the first view's eye, the second's, their
  middle, or the game's own camera as it built it) is moved to the eye of the view its pass draws: its eye, the eye at
  +320, its translation and its view-projection made again from that eye (`viewturn::MovePerView`); its rows, its
  projection, the one for points less the eye and the rest as the game made them. The arms' space's own origin comes out of
  the same match (whole metres). So the game's own arms are drawn where the game puts them, seen from each eye: the depth
  of everything at their place, and the same parts of the world in front of them in both eyes. The views are moved, not
  draws: whatever the game draws with them (the arms, the legs, and the turret's first-person bar and plates of 14.1) gets
  its depth alike.
- **The pass's view**: the pass from the frame's own eye pictures (0 before the first eye's picture goes onto the window,
  1 after it: the body lock's count, `skin::NoteEyePicture`, which the seat now asks for too: `EyePictureWanted`); which
  view each pass draws from that pass's own main views (a view in the world with a build's rows at one eye's place),
  **counted through the whole frame** and taken from the frame before (`seatbody::Passes`): each pass's word is the view
  most of its main views were at, two or more of them; two words for one view dropped. The game's own order is why (the
  second session's 40 `Picture order` lines in the seat, every one: `F3N12N16F12N81 ... N68|N1F3n12n16F12n81 ... n68/n`):
  **the second pass opens with one main view at the first view's eye**, the first view's own passes (depth of field,
  damage, blur) drawn over the left eye after its picture went out, before the second view's scene and its first-person
  views; the branch's first build took a pass's first main view as its word, so every frame the second pass's word was the
  first view's (the first pass's too: not told) and then "mixed", and its arms never moved (the review's first finding). With nothing from the frame before (the seat's first frame, a frame
  after one whose pictures weren't counted): this frame's count so far, only a clear lead (two or more, over twice the other
  view's) telling, so the second pass's lone leftover tells nothing and the finished first pass's word decides it (the
  other view); else in order (the first pass the first view, as the rest of the mod takes it). Not told (a pass mixed in a
  frame with nothing from the frame before, both passes at one view, the eye pictures not counted the frame before): left
  as the game made it, never moved to the wrong eye. The passes are learned again after 2 s without a seat upload.
- **Left exactly as the game made it**, and counted: a view of another camera's rows in the arms' space (a light's, or the
  game's own camera not turned with the head: such arms would ride the head), a view from no place of a build, a pass not
  known, a view already at its pass's eye, every view in the world (the main ones teach the passes), and every 80-byte
  view-projection in the world (only read: the body lock never moves those either, and what the game draws with one in the
  seat isn't known yet).
- **`seatarms 2`**: everything worked out and said, nothing moved (main's picture): for R6's measure (the arms' space's
  origin) and for a before-and-after of the disparity on one launch.
- **`dumpview` in the seat** (with `seatarms` 1 or 2): the next view in the arms' space logged whole, as the game uploaded
  it, with its source and where it went; a view from no place with its nearest place, how far off, and the whole metres
  (the arms' space's origin) that place gives, R6's origin all the same. (`dumpview` alone waits for a first-person view at
  the game's own field of view, which never comes in the seat: the session's seven tries logged nothing.)
- **The log**: `Mounted gun: in a seat the player controls told by its vehicle's measured name (the Humvee's M2; ...), the
  gunner's own first-person arms seen from each eye's own place (weapon.txt seatarms 1; ...)` as the switch changes (`in
  any vehicle's seat the player controls (weapon.txt seatarms ... any: a test; ...)` with `any`); once a seat the player
  controls, with the switch on, `Mounted gun: seatarms 1 in this seat (told by its vehicle's measured name): ...`, or `...
  seatarms 1 not here: this seat (entry N of <name>) isn't told by a measured vehicle name, the gunner's arms as the game
  draws them (weapon.txt seatarms 1 any for a test in it)`; once a seat `Seat arms (seatarms 1): the gunner's
  first-person view (352 bytes, the arms' space) made from <the eyes' middle | the game's own camera | the first view's
  eye | the second view's eye>, the view build's turned rows: its eye (x y z) in the arms' space, the arms' space's origin (X
  Y Z), whole metres; the pass 0 draws the first view: the body's, moved to its eye N mm (...)`; each second `Seat arms
  (seatarms 1: placed for each eye): this second N of the gunner's first-person views: M moved to their pass's eye (a to
  the first view's eye, b to the second's; the longest L mm), ... made from the eyes' middle ..., the game's camera ...; the
  arms' space's origin (X Y Z); left as the game made them: ... with their pass not known (... with the eyes' pictures not
  counted the frame before), ... from no place of a view build (the nearest D mm off), ... in the arms' space with another
  camera's rows; the passes' main views: the first pass at the first view's eye P, at the second's Q, the second pass R and
  S; F frames, each pass's word from its main views: the first pass the first view A, the second B, none C; the second
  pass the first D, the second E, none G; ... views in the world from the eyes' middle; view-projections in the world (80
  bytes, only read): ... at an eye, ... from the eyes' middle` (the healthy numbers: 6.1 S9 step 1).
- **With `mountgun 1`** the eyes stand at the gunner's place fixed to the vehicle (12.2) and the arms' views go to those
  eyes: the game's hands on the grips, as the game turns the M2, seen from the seat's eye (R6's open question in 12.3: with
  the switch off they would be drawn from the game's camera place, which swings on its 1.06 m arm).
- **Swordbreaker's truck** (and Going Hunting's jet, Thunder Run's tank): told for no gun (their names aren't measured),
  so `seatarms 1` leaves them exactly as the game draws them, the truck as the owner played it on 2026-11-26, with the one
  `not here` line. Only `seatarms 1 any` places their arms (if the player's +0x3D8 is the vehicle there: the truck's
  2026-11-26 log's "isn't a ClientSoldierEntity" says it isn't the soldier), a test for S7 and S9 there; 12.3's gate.
- **Never break**: without the line nothing is read or changed (one atomic read an upload: `SeatArmsWanted`); on foot,
  in a ride where the player keeps his own soldier (Rock and a Hard Place's, The Great Destroyer's police car), in a seat
  not told by its measured name without `any`, with the reader not borne out, `ArmsMode` is 0 whatever the line says; a
  scripted picture is the body lock's alone. AMD-safe: the
  uploads are the ones the body lock and the FOV fix already change (the mod's own copy on a card whose mapped memory reads
  slowly). The cost in the seat with it on: 0.9-1.1 us an upload (`mountguntest` v8), some 70 per-view uploads a frame
  there (the session's Picture order lines): under 0.1 ms a frame; and the eyes' pictures looked for among the seat's
  six-vertex draws (effects.cpp's IsEyePicture, as in every cutscene with the body lock: a few render-state reads each).
- **Tested offline** (`mountguntest`, 114 checks, from the worktree and the project's folder): v1 a view's place told (the four places, less whole
  metres, the origin found; 5 mm off them all: none); v2 the game's view from the eyes' middle or from its own camera moved
  in each pass to that pass's eye, number for number what the game would make from that eye (1.2e-7 at most), the projection
  and the rest untouched; v3 the defect and its fix in pixels (a forearm point 0.45 m ahead: as drawn 0.00 px between the
  eyes, placed -128.89 px against the world's -128.88 at that point, the grip beside it -116.00; the left eye's forearm
  64.4 px off the world's place as drawn, 0.004 px placed); v4 left bit for bit (another camera's rows, 6 mm off every place
  with its nearest place and origin said all the same, a pass not known, `seatarms 2`, at its eye already, a main view, a
  view in the world from the middle, bytes that aren't per-view constants); v5 the passes (in order with nothing learned,
  the second view drawn first followed, the frame before's word kept through a lone main view at the other eye, a pass
  mixed or one view for both: nothing moved and nothing carried, a lone main view telling nothing); v6 the view-projections
  in the world only read; v7 a frame drawn a build behind goes by that build's eyes; v8 the time; v9 on foot nothing
  changes (the seat's question `ArmsMode` asks: no on foot, in a ride keeping the soldier, after a read missed 0.4 s; yes in
  the gunner's seat); **v10 the game's own order** (six frames of the session's: both passes' 12 body views moved, each to
  its own eye, from the first frame; `seatarms 2` the same said, nothing changed; three leftovers at the second pass's
  opening: its first frame left as the game made it, never to the wrong eye, all moved after); **v11 the seat it acts in**
  (the Humvee's yes; the truck's and the jet's no, yes with `any`; on foot and a ride keeping the soldier no, even with
  `any`); p3 the wiring read from the sources (SeatBody after the body lock and before the FOV fix, its gates, the word
  `seatarms [any]` off without its line, `ArmsMode` the switch's only in a seat `ArmsSeat` says, the passes from whole
  frames). `weaponwordstest` w6: `seatarms 1 any` and the like taken by the seatarms word. `tools\disparity.ps1 -SelfTest`:
  `-Judge` (all judged: 2; one judged: 0; a name with no patch: 1).

### 14.3 The forearms through the cross-bar, and the mount plate in one eye

- **The mount plate across the right upper arm, the right eye only** (`p5_seat_b_up_p00_R.png`, about (1380,1610)-(2065,1865)):
  **ours**. In the right eye a flat dark plate with a lit edge is drawn over the sleeve and its left end stands about 157 px
  past the sleeve's edge; in the left eye no part of it shows: moved right by its own disparity it falls wholly inside the
  sleeve's silhouette, and there the sleeve wins the depth test. A world part beside the arms, which are drawn from the eyes'
  middle, is in front of them in one eye and behind them in the other: the flat arms' depth tested against each eye's own
  world. Not "the third-person mount drawn in one eye's pass": the plate's own edge would show at its disparity in the other
  eye if the sleeve weren't over it there. With `seatarms 1` both eyes test the same points of the arm: the plate crosses it
  in both eyes or in neither (S9 step 3).
- **The forearms behind the cross-bar at the nose-up stop** (`p5_seat_b_up_p00`, both eyes): **the game's own**. The
  bar is one of the turret's first-person parts (0.0 px between the eyes, 14.1), drawn with the same one-place views as the
  forearms: the two are drawn from one camera, so which covers which is the game's own first-person geometry, the gunner's
  pose meeting its own turret bar; no depth of the world's is tested against them there. At that stop the game's camera looks
  35 degrees up with the gun and never shows the gunner's elbows; the headset's level view does. Not ours to change by moving
  the game's arms (the owner's rule: the game's own arms where the game puts them, `vanilla-animation-first`); step 2's own
  gloves on the handles from the player's shoulders are the way past it. With `seatarms 1` the bar and the forearms move to
  each eye together, so they keep meeting the same way, now at their depth (S9 step 3: the same in both eyes).

### 14.4 R8 and the Humvee's name in the rows

- **The vehicle's name (S3 done)**: `kGuns[1].m[kRowVehicle]` =
  "vehicles/humveearmored/spec/humveearmored_hmg_Mesh" (the data's Mesh +0x170, its name at +0x8; the NameSid "Humvee" at
  +0x1A0 beside it; the data's own name "Vehicles/HumveeArmored/spec/HumveeArmored_hmg" at +0xD4), read by a memory tool on
  both seat passes (vehicles E0888250 and the first; data E508E1F0). The seat is now told by its entry and that name (any
  case) and checked by its place both (s15's rule with the shipped rows): a seat whose name the mod's own reader doesn't
  read, or reads otherwise, is no gun's, as before (with `mountgun 1` the Humvee's M2 is then not steered: S2's seat line
  must show the reader naming it exactly so). Swordbreaker's truck and Going Hunting's jet (entry 1 too) are no longer told
  for the Humvee by their entry at all: their seat line says `a vehicle's seat (entry 1 of ...): no gun's, as before`
  where it said `... didn't get in from near its place`: the same state. Tests changed by it alone: r1 (16 measured rows),
  r12 (by name; by place only where the name isn't measured), s5 (the truck's seat not told), s13, s14 and a10 (their
  Humvee reads carry its name).
- **R8 (S6 done)**: two rows for step 2's buzz (a new need, `kNeedBuzz`; the buzz itself isn't built):
  `kRowFiring` = 0x320, 0xB0, 0x4, 0x104, 0x108, 0x101, 0x102 and the text "ClientChildComponent 02147838, weapon 0214C9F0,
  WeaponFiring 021AD810" ([vehicle + 0x320] a ClientChildComponent, its + 0xB0 the M2's weapon object (embedded), [that +
  0x4] its WeaponFiring: the heat a float at + 0x104, the penalty left at + 0x108, the trigger held a byte at + 0x101,
  overheated at + 0x102; proved on both Humvees of the level and in the seat); `kRowHeat` = 0.075 a round, 0.5 a second,
  1.2 s, 550 a minute, the data's own (2.6) borne out by the poll: the sawtooth's rise 550/60 x 0.075 - 0.5 = 0.1875 a
  second (the poll's 0.185), the penalty's first read 1.167 s one 30 Hz tick after the overheat (1.2 less 1/30: the data's
  1.2 s, not a 1.167 s penalty), a round every 0.109 s. `mountguntest` r13. The truck's firing state stays unmeasured (its
  heat row carries the data's figure only beside it).

### 14.5 What the next game session must prove (nobody in the headset), and what only the owner can

The steps are 6.1's, in this order on the Humvee (the build with this lane merged; the DLL it runs named in the log's first
line):
1. **S1** to the seat; **S2** the plain fixes, its seat line naming the vehicle exactly as S3 says (the mod's own reader has
   never read a vehicle's name in the game: the session's names came from a memory tool). From here on `seatfix 1` stays
   on in the seat (the look search can't turn the turret mid-measure).
2. **S5**, R6 at the 12 places with `seatarms 2` (nothing moved; `seatarms 2 any` if S2's name line differed): `tail`
   once; at each place `viewlog 3`, `dumpview`, `allrec 2` copied out, an eye burst; offline the handles' rows (the origin
   from the `Seat arms` lines, or a view from no place's nearest-place origin, checked against round(the camera place less
   the dumped eye)), the head against the camera (the eye's row), the HUD's draws, and the arms' disparity as main draws
   them (`-Judge fist,forearm`: 0.0 px expected at every place).
3. **S9**, `seatarms 1`, its ten steps: the log lines against the healthy line (288 views a second, a and b about 144, a
   count above 0 of `from no place` or `another camera's rows` fails, each pass's word its own view in all 72 frames); the
   disparity check, two bursts a place (`seatarms 1` then `0`), the fist and forearm boxes picked again on each left-eye
   picture, `-Judge fist,forearm -Range 300` (exit code 0 with `seatarms 1`; the far street within 0.5 px of `seatarms 0`'s;
   the bar at the nose-up stop -100 px or nearer); both eyes alike in what crosses what; the side-by-side sheets of the
   game's gloves (`seatarms 0`) and ours (`seatarms 1`), judged finger by finger by the session and by independent judges
   (any fail fails); the head moved (`headtest`, three leans) and the gun fired 3 s, with 0 views from no place through
   both; nothing else changed (the world's shifts, 72 frames a second, the HUD); the climb-in's end and the get-up's start
   filmed with `burstnow 16 3` and `16 4`, no jump; no `Seat arms` line in the climb-in, the get-up, on foot or in any of
   S7's rides.
4. **S4** (`mountgun 1`) with S9 step 10 (the gloves on the grips through the sweep), then **S7**, with Swordbreaker's
   truck from the save its first pass makes (6.1 S7): `seatarms 1` leaves it as the owner played it (the `not here` line);
   `seatarms 1 any` runs S9's steps 1-5 there.
5. S6 and S3 need nothing more.

Only the owner, in the headset, after S9 passes (S8): whether the gunner's hands now look on the grips, at their depth, up
close and in each eye alone (`seatarms 1` against `0`); whether they hold still in the world as the head turns and leans; the
forearms against the cross-bar at the nose-up stop as he sees them; then whether `seatarms` may go on by default (with or
without `mountgun`) **in the Humvee's seat only**: the truck, the jet and the tank stay as the game draws them till each
passes S9 with `any`, has its name in its row and has been seen by him (12.3). R10, both triggers by their grips, the
stick's turn speed and the climb-in's end cut stay his (S8).

### 14.6 Left open

- What the game draws with the seat's 80-byte view-projections in the world (counted by the `Seat arms` lines, never moved):
  S5's `tail` names their draws; if any of the gunner's arms' passes use one from the eyes' middle, those passes stay flat
  (S9 step 4's sheets would show a dark or doubled edge on the arms in one eye).
- Whether the game's arms view in the seat sits within 3 mm of one of the four places with the head moved and the gun
  firing, not only at rest (S9 steps 5 and 6); whether the eye pictures are counted in the seat (the body lock's detection,
  proven only in cutscenes: S9 step 1's `pass not known` count).
- The second pass's leftover opening: one main view a frame in the session; more of them (heavier effects drawn over the
  left eye) cost only the seat's first frame (v10), never a wrong eye.
- The forearms under the cross-bar at the nose-up stop if S9 shows them so in both eyes: the game's own pose; step 2's own
  gloves (R6's rows, R10's centre) are the way past it.
- The truck: every row (its entry and name from its seat line: S7), a save of its own (S7), its seat's views as the
  Humvee's (S9 with `seatarms 1 any`), its firing state. The jet and the tank: `seatarms` never acts there without `any`,
  never proven.
- God mode's top-up in a seat (12.1), the pad's answer, the game's invert (as before).

## 15. The review of lane-seat3-1202 and what became of each finding

The reviews of the branch (4e2d478 to d23c638) found eight problems, one high, five medium and two low. Each was judged
against the code and the session's own files; every one was real. Main had not moved (b01a563 still the branch's base): no
merge.

| # | Finding | Real? | Resolved |
|---|---|---|---|
| 1 (high) | `seatarms 1` never moved the second pass's arm views: in every seat frame the upload right after the first eye's picture is a main view at the FIRST view's place (`\|N1F3n12...` in all 40 of the session's seat `Picture order` lines: the first view's own passes drawn over the left eye after its picture), which the first build counted as the second pass's word (its first, then "mixed" at the second view's), so the second pass was never told and its arms stayed flat; the right eye about half the disparity, S9 failing | Real: the review's own scratch harness on the old `seatbody.h`, six frames of the session's order, the first pass 12 moved, the second 0 moved and 12 not known; read in the code the same way | `seatbody::Passes` counts each pass's main views through the whole frame and takes the frame before's word (the view most were at, two or more; two words for one view dropped); within a frame with nothing from before only a clear lead counts, so the lone leftover tells nothing and the finished first pass decides the second. The same harness on the fixed header: 12 and 12 moved, 0 not known. `mountguntest` v10 (the session's order and a three-leftover one), v5 rewritten (its old "a mixed pass moves nothing" was the defect's own case); the per-second line counts each pass's word every frame; S9 step 1's healthy numbers (the second pass about 72 a second at the first view's eye, not 0) |
| 2 (medium) | S9's disparity pass ("exit code 0 ... with seatarms 1") could never be met with the patches it named: `disparity.ps1` judged every patch against the grip, and the far street (about -4 px against the grip's -118) is always 114 px off; the bar at the nose-up stop past the default 200 px range; S5's fist box no longer framing the fist once placed | Real: the tool on `p5_seat_a_hands_m30_L/_R` with the runbook's own patches printed `far against grip: 113.9 px (OFF 24 px)`, exit code 2 | `disparity.ps1 -Judge fist,forearm`: only the named patches judged against the reference, the rest printed `not judged` and read on their own shifts (its `-SelfTest` checks it: all judged 2, one judged 0, a name with no patch 1); S9 step 2 rewritten: two bursts a place, the fist and forearm boxes picked again on each left-eye picture, `-Range 300`, the far street against `seatarms 0`'s own, the bar -100 px or nearer |
| 3 (medium) | S9 had no side-by-side pictures, no judges and no films of the hand-overs before the owner | Real: against the owner's rule of 2026-12-02 (`vanilla-animation-first`) and `check-by-film` | S9 step 4: the sheets of both gloves, the game's (`seatarms 0`) beside ours (`seatarms 1`), each eye, judged finger by finger by the session and by independent judges, any fail failing S9; step 8: `burstnow 16 3` across the climb-in's end and `16 4` across the get-up's start, picture by picture |
| 4 (medium) | S9 never moved the head nor fired the gun: a view leaving every one of the four places as the head leans or the camera shakes would flick the arms between flat and placed, first seen by the owner | Real: `kExact` 3 mm and the four places only show at rest; `headtest x y z` and the second session's SendInput fire make both possible headless | S9 step 5 (`headtest 0.10 0 0`, `0 0 -0.10`, `0 -0.05 0`, 3 s each: 0 from no place, the move as the source says, a burst through the disparity check) and step 6 (the left button 3 s, a burst 1.5 s in: 0 from no place, the fists on the grips) |
| 5 (medium) | `seatarms` acted in every seat the player controls (the truck of a finished mission, the jet, the tank) while only the Humvee was to be proven; no gate before default-on | Real: `mountseat.cpp`'s Frame stored the switch on `ControlsVehicle` alone | In code: `mountgun::ArmsSeat`, the switch only in a seat told for a gun by its vehicle's measured name (the Humvee's), `seatarms N any` every seat the player controls (a test); a seat it doesn't act in says so once (`seatarms N not here ...`). v11, p3, weaponwordstest w6. The gate in 12.3 and 14.5: default-on for the Humvee's seat only; any other seat after S9 there with `any`, its name in its row and the owner's look. S7 gets the truck from a save of its own (the owner's `user_live_2026-11-26_0105`, the checkpoints copied on the way) and runs every ride with `seatarms 1`; S9 step 9 covers all of S7's rides |
| 6 (medium) | S5 and S9 ran without `seatfix 1`, so the look search (seven 2-5 degree turns of this turret in the second session) could turn the turret inside a place's measure | Real: the session's part 5 and the critic | S5 and S9 with `seatfix 1` once S2 has passed; without it, each place checked for `turned a little to look again` or a `\| nudge` frame and taken again |
| 7 (low) | S9's fail phrases are printed with their counts in every healthy per-second line | Real: `LogSeatArms` prints `0 from no place ...` and `0 in the arms' space with another camera's rows` every second | S9 step 1: "a count above 0", and the healthy line in numbers |
| 8 (low) | R6's offline step had no origin when the views come from no place | Real: the line printed only the eye, the per-second line `origin not found` | `seatbody::Nearest`: a view from no place says its nearest place, how far off, and the whole metres it gives (v4 checks it); S5 step 3 takes it, checked against round(the camera place less the dumped eye) |

Left open by the review: everything 14.6 lists; nothing of `seatarms` has run in the game.

## 16. The owner's play of 2026-12-02: the arms still flat, the place proof, both switches on (lane-seat4-1202)

The owner played Uprising in the headset with `seatarms 1` and `seatfix 1` in weapon.txt (main 866f5f9) and finished it at
17:50: the .50's hands "still hovering ... a weird depth of field ... not really actually gripping the gun"; the gun "easier
to maneuver" (`seatfix`). The headless check of the same afternoon (build\handover\HANDSVERIFY_2026-12-02.md, part 2) had
passed with the stand-in's head still: 288 gunner views moved a second, the fist on the grip at -120 px against the grip's
-117 px.

### 16.1 What his log says (build\logs\bf3vr_1202owner2_full.log, the seat from 17:37:40.412 to 17:38:51)

One gunner view moved at the climb-in's end (17:37:40.433: `made from the game's own camera ... moved to its eye 82.1 mm`),
then, each second (the `Seat arms` lines; the view from the `View:` and `Aim:` lines; the weapon camera from `Camera watch`):

| seconds | the picture's turn | the weapon camera | moved a second | left, "another camera's rows" | frames a second |
|---|---|---|---|---|---|
| 17:37:41-17:38:27 (47 s) | the hands aiming (mouse aim steering: PureRows) | turned to the head (its watch armed) | 0 (4 in the first second) | 232-264 | 56-66 |
| 17:38:28 | the same | its watch dropped at 17:38:28.763 | 100 | 92 | 49 |
| 17:38:29-17:38:32 (4 s) | none published (`View: 1 of the last second's 4 pictures ...`) | not turned | 176-208 | 0 | 44-52 |
| 17:38:33-17:38:41 (9 s) | following the game camera's own yaw (`62 of 62 pictures turned from the game camera's own yaw`) | not turned (armed again 17:38:41.895) | 0 (40 in the first second) | 192-260 | 58-65 |
| 17:38:42-17:38:50 (9 s) | the hands aiming | turned | 0-112 | 96-252 | 52-63 |

His head turned 1 to 48 degrees a second all through ("Head rough"), and the head's speed decided nothing: at 1 degree a
second (17:37:49) every view was left; at 1-9 degrees a second (17:38:29-32) every view was moved.

### 16.2 What rows the gunner's views carry, and why the first proof left them

- **The gunner's first-person views come from the game's weapon camera** (bf3vr.ini [aim] `game_camera`, 1F8AADC +0x60;
  viewturn.h: "both eyes' first-person views come from one camera of the game's own"), at the game's camera place, one
  camera for both eyes' passes. camera.cpp's `OnException` turns that camera where the game writes it (slot 3: `Camera watch:
  per slot 0 0 0 61-82` a second in the seat), with `gun_flip=1` by the turn `ViewTurnLocal` works out from that camera
  itself and the view turn published at that moment. The picture's camera is turned by views.cpp's `MakeEyes`; with the
  look written (the hands aiming: mouse aim steering) camera.cpp then **replaces its rows by `PureRows`**: the body's yaw and
  the head, nothing of the game's camera.
- So the first proof's match (each of nine numbers within 2e-4, about 0.01 degrees, of a fresh view build's turned rows)
  needed the two turns to come out the same, and in his seat they didn't:
  - **The hands aiming**: the weapon camera's turn takes out its own yaw and pitch and puts the head in, but not its roll;
    `PureRows` has none. The Humvee's camera rolls with the vehicle's tilt (its climb-in's scripted camera ended with 0.4
    degrees of roll, 16:44:56 in the headless run): every frame left (17:37:41-17:38:27, 17:38:42-50; and the headless run's
    own toggle of mouse aim, 16:35:29-39, 288 of 288 a second with the stand-in's head still). Offline, `mountguntest` w1 with
    viewturn.h's own math: with that 0.4 degrees of roll the first proof takes 0 of the aiming views; with no roll it takes
    all 13,772 of them.
  - **The weapon camera's watch dropped** (camera.cpp's watch drops slot 3 after 1 s without a published turn, and arms it
    again only later): its views not turned at all. With no turn published either (17:38:29-32) the picture's rows and
    the views' were the game's own: matched. With the picture following the head again (17:38:33 on): left; drawn as they
    came, the arms would carry no head turn at all (up to the head's whole turn off the picture: 34 degrees in w1's replay).
  - **An explosion's shake** (the headless run, 16:35:46-36:05): with the picture following the game camera's own yaw the
    turn keeps each camera's yaw, and the game camera's yaw and the weapon camera's differ by the shake (8 degrees each way
    at 16:35:59): 20-100 left a second.
  - **The climb-in's end**: the weapon camera's watch is armed again on the watch's next 50 ms tick after the scripted
    camera ends (29 ms after it at 16:44:56): 1-4 frames not turned, the headless run's flat frames there. (For the owner it
    was armed 3 ms before the end.)
- The headless check had none of these: the stand-in's head still, mouse aim waiting (the picture from the game camera's
  own yaw, no `PureRows`), the turret at rest. The head's turn alone breaks nothing: the weapon camera and the view build
  take the same published turn (the headless run's 30-degree step at 16:35:14.588 left no view; w1 replays his head second
  by second and the first proof still moves exactly what his log moved).

### 16.3 The fix: a gunner view told by its place (src\seatbody.h; on by default, 16.4)

- **The body's by where it is**: a 352-byte view in the arms' space (within 5 m of its origin) whose eye, less whole metres,
  is within 0.30 m on every axis (`kNear`) of one of a fresh view build's places (the first view's eye, the second's, their
  middle, the game's own camera; the weapon camera's place moves off the build's camera by the turret's swing on its 1.06 m
  arm, 68 mm measured with the gun pushed up at speed, about 50 mm a frame at 200 degrees a second), **and whose forward is
  within 60 degrees (`kFacing`) of the build's turned forward or of the game camera's own as it built it** (the weapon camera
  unturned looks along the game's; views.cpp now gives each build the game's rows and a serial). A view that fits the first
  proof (rows alike, place within 3 mm) is taken by it, as before. Still left exactly as the game made it, and counted: a
  view looking more than 60 degrees from both (another camera's: a reflection's face, a light's), a view more than 0.30 m off
  every place, a view in the world (the main views, which teach the passes), a pass not known, a view at its eye already.
- **Made its frame's own build's view from its pass's eye**: the build the frame's main views named (a main view carries its
  own build's rows bit for bit and stands at its eye: the build nearest by both names it; the newest of equals), or, for a
  frame's opening views before any main view, the build as many behind the newest as the last unambiguous main view's was
  (drawing runs about a build behind in the headset: "Picture age" in the 2026-11-12/13 logs, 6287 of 8488 pictures), or
  else the one its rows and place found. Its own rows are kept when they are that build's to 0.01 degrees (the first proof's
  case, bit for bit); else **that build's turned rows are put on it** (`PutRows`: the picture's own rows; the one for points
  less the eye rebuilt from them, the projection and the rest as the game made them), and its eye moved to the pass's eye
  (`viewturn::MovePerView`). The arms' vertices are where the game poses them in the world, not riding the camera (the
  headless run's gloves stayed on the grips with the head 30 degrees down): drawn with the picture's own rows from each
  eye, they sit where the world puts them in every case above: the roll, the watch dropped, the shake, the hand-over.
- **The weapon camera's view-projection in the world** (80 bytes, 6 a frame in the seat, from the game's camera place:
  the first proof only read them, `432 from the eyes' middle` a second) is told the same way (`PlaceViewProjection`), never
  one at an eye's place to 3 mm with a build's rows (a main view's), at the game's or the picture's field of view by its
  scale UP (the game's are 55 degrees up but not across: section 17), and **only counted, never moved** (section 17:
  nothing names what the game draws with them). The seat's first one is dumped whole once. `PutViewProjectionRows` and
  `viewturn::MoveViewProjection` stay for the day a tail names their draws (w5 checks their math).
- **The cross-bar at the nose-up stop**: with `seatarms 1` all 288 gunner views a second were moved at the nose-up stop in
  the headless run (16:35:20-22) and the bar still read -0.1 px: it is not drawn with those. The first build of this lane
  moved the weapon camera's 80-byte view-projections for it, an inference (no draw tail was recorded in the seat); the
  review showed them at the game's 55 degrees up, where a part drawn with one would show 2.3 times too big in the
  105.9-degree picture, so the bar is not plainly one of theirs, and they are only counted now. What draws the bar stays
  open: 16.5 step 4 records a `tail` there.
- **The log** each second: `Seat arms (seatarms 1: placed for each eye): this second N of the gunner's first-person views:
  M moved to their pass's eye (a to the first view's eye, b to the second's; the longest L mm), K at their eye already; P
  of them told by their place alone (their place X mm off at the worst), R given the picture's own rows (theirs, the weapon
  camera's, D degrees off on average, W at the worst); made from ...; the arms' space's origin (...); left as the game made
  them: ... with their pass not known (...), ... at no place of a view build (the nearest ... mm off), ... at a place of the
  body's but looking elsewhere; the passes' main views: ...; F frames, each pass's word ...; ... views in the world from the
  eyes' middle; view-projections (80 bytes, only counted, never moved): V of the weapon camera's in the world (c in the first
  view's pass, d in the second's, ... with their pass not known; X degrees across and Y up, the last), ... at a place of the
  body's at another field of view, ... at a place but looking elsewhere, ... at an eye (main views), ... in the arms' space,
  ... not the seat's (far off, or not a view-projection)`; once a seat `Seat arms (seatarms 1): the gunner's first-person
  view ... made from <place>, told by <its place | its rows and its place exactly>, its rows D degrees off its frame's view
  build's turned rows (<the build's put on it | its own kept>): ...`, and `Seat arms (seatarms 1): the weapon camera's
  view-projection in the world (80 bytes, this seat's first: only counted, never moved): its eye (...), made from <place>,
  ... mm off it; its field of view X degrees across (scale ...) and Y up (...) ...` with its five rows of four numbers.
- **Never break**: on foot, in a ride where the player keeps his own soldier, in any seat not told by its measured name (the
  truck, the jet, the tank) and in every scripted picture nothing runs (`ArmsMode` 0, or `camera::BodyTurnWanted`: the body
  lock's); the main views are never changed. The cost in the seat: 0.9 us an upload by its rows, 1.8 us by its place among
  four builds (`mountguntest` v8; some 70 uploads a frame there: under 0.13 ms a frame).

### 16.4 Both switches on by default

- **`seatfix`**: on without its line **in the Humvee's gunner seat alone** (told by its vehicle's measured name,
  `mountgun::FixSeat`; since the review, section 17: the first build of this lane put it in every seat the player
  controls); `seatfix 1` in every vehicle seat the player controls (his +0x3D8 the vehicle: Swordbreaker's truck, Going
  Hunting's jet, Thunder Run's tank too, a test there till S7 runs in each), `seatfix 0` in none. Proven offline to change
  nothing on foot, in a ride where he keeps his own soldier (p1, p4, v9: `InVehicle` false there whatever the switch says)
  or in a scripted scene on foot; in the seat's own climb-in it only keeps the look search out of the vehicle's memory (the
  stance is quiet in a scene either way). The headless check passed its S2 rules (no nudge, the pose read again on foot)
  and the owner felt it ("easier to maneuver"). Swordbreaker's truck would gain by it too (its owner-played log of
  2026-11-26 shows the very defects it removes: the search walking the truck's memory, "1 kept a nudge", mouse aim holding
  its corrections 142-890 ms a search, the stance "isn't a ClientSoldierEntity"), but it never ran there: `seatfix 1`
  until S7 has.
- **`seatarms`**: on without its line **in the Humvee's gunner seat alone** (told by its vehicle's measured name:
  `mountgun::ArmsSeat`); `seatarms 0` brings back the game's flat arms; `seatarms 1 any` (every seat the player controls)
  stays a test word. The truck, the jet and the tank are untouched by it (v11). Proven offline (w1-w6) to place every gunner
  view with the head moving as the owner's did, at 200 degrees a second, through an 8-degree shake and at the hand-over;
  on foot, in rides keeping the soldier and in scripted pictures it never runs (v9, v11, p3's gates).
- 12.3's gate asked for S9 in the game and the owner's word first. The owner's word of 2026-12-02 (every fix that is safe
  goes on for him; a switch he must find and add is no result) and his play (the flat arms are the default's defect) decide
  it; 16.5 is the check the next session runs before he is told.

### 16.5 The headless check with a moving head (the next session), and its pass numbers

The Humvee's seat from `up_STAGINGAREASAVE_2026-12-02` (as the headless run of 2026-12-02 got there: build\survey\hv1202\
scratch_humvee\seat50.ps1), nobody in the headset. weapon.txt: the hand-over lines plus `forceheadless 1`, `standin 1 0 0`
(no `seatfix` or `seatarms` line: both on by default), `viewlog 20` for the view's mode. The head is moved by the head replay
(build\headtest.txt, read when it changes; it never acts with somebody in the headset, and one there before the game started
is ignored: write it once in the seat).

1. **The owner's state: the hands aiming.** `mouseaim 0`, 1 s, then `mouseaim 1` with `standin 1 0 20` (the stand-in's
   hand turned 20 degrees: the headless run's pass 1 got the aim-steered picture so); the log says `Aim: the view steered
   with the mouse ...` and, while it holds, **no** `View: N of the last second's ... turned from the game camera's own yaw`
   line (if one comes, write it down: that second is the next part's). build\headtest.txt:

   ```
   shake both 40 15 0.8
   noise 0.02 0.2
   noisefast 0.26 60 180
   seconds 25
   log 2
   ```

   (a sine of 40 degrees each way in yaw and 15 in pitch, 0.8 a second: up to 200 degrees a second in yaw, with a real
   head's unevenness). Then `burst yaw 60 250 400` with `seconds 15` (60-degree swings in a quarter second, a pause at each
   end).
2. **Mouse aim waiting** (the picture from the game camera's own yaw): `mouseaim 0`, the same two head files.
3. **The shake**: in either part, the seconds with explosions (the staging area's), and the gun fired 3 s (the left button
   by SendInput, the game in front).
4. **The pictures**: during the burst's pauses (the head still a moment after a fast swing) and during the shake's sweep,
   `burstnow 4 9` (4 pictures 9 frames apart) at rest, then at the nose-up stop (mouse Y -40 a frame for 2.4 s); then the
   same with `seatarms 0` for the flat picture beside it. Each pair through `tools\disparity.ps1 -Left ... -Right ... -Patch
   "fist:...;forearm:...;grip:...;far:..." -Against grip -Judge fist -Range 300`, the fist's and the forearm's boxes
   picked on each picture's own left eye (the forearm read on its own shift: the rule below); at the nose-up stop the
   cross-bar too (`barleft`, `barright`, picked on the picture), and a `tail` recorded there with `seatarms` 1 and with 0,
   naming the draws after the seat's 6 view-projections a frame and the bar's own (what draws the bar: section 17).
5. **The climb-in's end** filmed again: `burstnow 16 3` written 4.4 s after the use, `shake yaw 30 1.0` in build\headtest.txt
   from before the use.

**Pass**, every second of parts 1-3 and of the climb-in's end (the `Seat arms (seatarms 1: placed for each eye)` lines):
- `this second N of the gunner's first-person views: N moved to their pass's eye`, N = 4 x the line's own frames (about 288
  at 72 frames a second; 0 in no second), `a` and `b` each N/2 within 4;
- `0 with their pass not known`, `0 at no place of a view build`, `0 at a place of the body's but looking elsewhere` (the
  climb-in's first second may show up to 4 not known: the passes learned afresh);
- `R given the picture's own rows`: above 0 while the hands aim (the weapon camera's roll) and in the shake, their degrees
  off written down (about 0.4 with the head still while aiming, a few in a fast swing or a shake; above 45 is a camera no
  build makes: copy the line and a `dumpview`);
- `view-projections (80 bytes, only counted, never moved): V of the weapon camera's in the world (c in the first view's
  pass, d in the second's, 0 with their pass not known; X degrees across and Y up, the last)`, V = 6 x frames (432 at 72
  frames a second, the first proof's "from the eyes' middle" count), c and d each V/2 within 6; Y about 55.0 (the game's),
  X written down (about 92.3 with the 2:1 window's shape, 55.0 with one half's); `0 at a place of the body's at another
  field of view`; the seat's first one's dump (`the weapon camera's view-projection in the world (80 bytes, this seat's
  first ...)` and its five rows) copied into the notes;
- the disparity: the fist within 24 px of the grip's shift in every pair with `seatarms` on (the grip about -117 px at rest:
  the fist -93 to -141 px); the forearm within 10 px of its own placed values at that place (the headless run of
  2026-12-02 at rest: about -136 px with the head 30 degrees down, about -153 px by the wrist with it straight, -161 to -177
  px further down: nearer the eyes than the grip, it shows more), or of a part beside it at its own depth; both **never
  0**; with `seatarms 0` both 0.0 px;
- the cross-bar at the nose-up stop written down with `seatarms` 1 and 0 (near 0 px in both is expected now: nothing the
  mod moves draws it), and the `tail`s there kept for the next lane;
- the climb-in's end film: no picture flat between placed ones, no jump beyond the scene's own move;
- nothing else: 72 frames a second in the quiet seconds, the HUD in both eyes as before, no `Seat arms` line on foot after
  the move-out or in the climb-in and get-up scenes.

Then the owner (S8): the gloves on the grips at their depth, holding still in the world as the head turns fast and leans,
the same in each eye alone; the cross-bar at the nose-up stop.

### 16.6 Tested offline (`mountguntest`, 122 checks since the review, from the worktree and the project's folder)

The views are made frame by frame as the game and the mod make them, with viewturn.h's own turn math: the turret's camera
as the game writes it, views.cpp's main camera turned (`viewturn::Turn`, then `PureRows` with the look written), camera.cpp's
weapon camera turned where the game writes it (`ViewTurnLocal`, `TurnLocal`), each build's eyes 64 mm apart, the frame drawn
a build behind the newest, the game's own order of uploads in each pass (the second session's `Picture order`), and a point
on the right forearm (0.45 m ahead, 0.25 m down, 0.10 m right) drawn through each placed view against its eye's own main
view:
- **w1** the owner's 70 seconds replayed from his log, second by second (its frames a second, his head's turn rate, the
  phases of 16.1): the first proof moves what his log moved (0 aiming, 772 of 772 with both unturned, 0 following); the
  place proof moves all 16,796 gunner views (16,024 by their place; their rows up to 33.8 degrees off the picture's), 4 a
  frame in all 70 seconds, the forearm 0.030 px from where its eye's own main view draws it at the worst, the weapon
  camera's view-projections (since the review: the game's 55 degrees up, the 2:1 window's shape across) all 8,398 told in
  their pass and never changed;
- **w2** the head at up to 200 degrees a second, its turn a frame late in every other frame (1,440 of 1,440 moved, 0 by the
  first proof, 0.029 px), then the turret swung at 100 degrees a second with the head still (864 of 864, 0.020 px);
- **w3** an 8-degree shake: the game's camera shaken and the weapon camera not (1,152 of 1,152 moved; the first proof would
  have taken 48), then the weapon camera shaken with 2 degrees of roll (1,152 of 1,152; 0.070 px at the worst);
- **w4** the climb-in's end: the passes learned afresh, the weapon camera unturned for 3 frames with the head 90 degrees off
  the turret: 288 of 288 moved from the first frame (0.024 px); without the game's own rows that view would be another
  camera's (why each build now carries them);
- **w5** (since the review) the weapon camera's view-projections at the nose-up stop: 288 of 288 told in their pass, none
  changed; the move kept for a later switch makes each the view the game would make from its pass's eye (the window's shape
  and each half's, a point on the bar within 0.041 px); with the FOV fix off none told;
- **w6** with the head sweeping: a view at the gunner's place looking up and one 0.42 m off every place left bit for bit,
  the main views never changed, `seatarms 2` moving nothing;
- v4 and v6 rewritten for the place proof (a view looking up or behind, 0.42 m off, and since the review 0.72 m off and a
  mirrored camera; the world's view-projections: a main one, the weapon camera's told in each pass and left, a light's, one
  looking up, a reflection's 90-degree face, one with the FOV fix off, one in the arms' space), v8 the time of both proofs;
  v12 the place proof's whole metres the seat's own; p4 seatfix's seats; p2 and p3 the switches' defaults and the new
  wiring (they skip against sources from before this lane: the project's folder before the merge).

### 16.7 Left open

- The cross-bar: what draws it isn't known (16.3, 17); 16.5 step 4's `tail` names it. The weapon camera's 80-byte
  view-projections: their shape across (the seat's first one's dump) and what the game draws with them.
- The arms are given the picture's own rows when the weapon camera's differ: the game's own relation between the arms and
  a shaking camera (on a flat screen the arms ride the shaken camera) isn't kept; in the headset they sit where the game
  poses them in the world. The owner judges it (S8).
- camera.cpp's watch left the weapon camera unturned for 13 s in his play (dropped after 1 s with no published turn, armed
  again only at 17:38:41.895): harmless to the arms now, but whatever else the game places from that camera was unturned
  meanwhile; not this lane's.
- Nothing of this has run in the game. The truck, the jet and the tank as before for `seatarms` (12.3, 14.5).

## 17. The review of lane-seat4-1202 and what became of each finding

The reviews of the branch (f39b31b) found six problems, three medium (two of them the same) and three low. Each was judged
against the code and the day's logs; every one was real. Main had not moved (866f5f9 still the branch's base): no merge.

| # | Finding | Real? | Resolved |
|---|---|---|---|
| 1 (medium) | The weapon camera's 80-byte view-projections were told by their scale ACROSS (`ScaleAcross` against the FOV fix's 1.921 and 0.755, within 2%), but the game's are 55 degrees UP and not so across: in this seat's climb-in and get-up the body lock counted the same 6 a frame as `widened here from 55.0 degrees`, never `at the game's for the FOV fix` (which wants both rows at 55), and the FOV fix rescaled nothing in the seat. With the 2:1 window's shape across (0.96) every one would have been refused, so the cross-bar's move never ran in the game; the tests built them at the per-view constants' square 105.9 degrees, a projection the game doesn't upload; and at 55 degrees a part drawn with one would show 2.3 times too big in the picture, so the cross-bar is not plainly drawn with them | Real. Their scale up is the game's (the body lock's own measure); their shape across isn't measured (0.96 with the window's 2:1, 1.921 with one half's and an offset: both leave that measure), and no dump of one exists | Told by their scale UP (`seatbody::FovFits`, as the body lock's `viewturn::BodyFovOf`: the row less its part along the forward, `ScaleOf`), none told with the FOV fix off; and **only counted, never moved** (skin.cpp calls `PlaceViewProjection` with place false in every mode). The seat's first one is dumped whole once (its eye, its place, its fields of view across and up, its 20 numbers); the per-second line counts them: the weapon camera's in each pass, at another field of view, in the arms' space, not the seat's. v6, w1-w3 and w5 build them at the game's 55 degrees up and the 2:1 window's shape across (`MakeWeaponVp`); w5 keeps the move's math checked for a later switch (each would be the view the game makes from its pass's eye, the window's shape and each half's) |
| 2 (medium) | `seatfix` went on by default in every seat the player controls: Swordbreaker's end truck (a finished mission), Going Hunting's jet (where the owner's live save starts: the stick's crouch flick, X, is its countermeasures and would press nothing), Thunder Run's tank; none ever ran with it (S7 never ran) | Real: mountseat.cpp stored `fixes && ControlsVehicle(g_seat)`, no seat's name asked | Three states (`mountgun::FixSeats`, `mountgun::FixSeat`): **without the line only in the seat told by its vehicle's measured name, the Humvee's gunner seat**, where it was run and the owner felt it; `seatfix 1` in every seat he controls (a test there till S7 runs: the truck from `user_live_2026-11-26_0105`, the jet from `up_AfterUprisingEnd_SP_Jet`; the stick's flicks, the countermeasures, the look); `seatfix 0` in none. The seat's line says which (`the plain fixes not in this seat ...`). p4: the Humvee's yes, the truck's and the jet's no without the line, all three with `seatfix 1`, none with 0, never on foot or in a ride keeping his soldier; p2 the wiring |
| 3 (low) | The place proof rounded each axis alone: a view 0.72 m off a place reads 0.28 m off the next whole metre, inside 0.30 m, and would have been moved a metre off its eye with the picture's rows; no hand check (a mirrored camera would get unmirrored rows); the game's rows taken from builds whose rows were the mod's own from the build before (`rowsStale`) | Real in the code, not in the data: in the seat the gunner's 4 views a frame are the arms' space's only ones, within 70 mm of the game's camera | Past 0.15 m of a place less whole metres (`kSure`) a view is the body's only with the whole metres the seat's views gave last (`Passes::origin`: a view at a place gives them, a metre's change too); its hand must be its build's (`viewturn::Hand9`); views.cpp gives a build no game rows when they are stale. v4 (0.72 m off and a mirrored camera left bit for bit), v12 (0.20 m off left till the whole metres are known and moved after; 0.72 m off left even so; a metre's change taken). Left: a camera 0.85-1.15 m off a place still reads as sure (none seen; it can't keep the gunner's views out, whose next one gives the whole metres again); an unturned weapon camera more than 60 degrees from the head is told only by builds with the game's own rows (as before: the stale rows were the head's own) |
| 4 (medium) | The same as 2, with 12.1's text still saying `seatfix` was off by default | Real (2) | As 2; 12.1, 12.3 and 16.4 say the three states |
| 5 (low) | The weapon camera's view-projections were moved by default with nothing naming what the game draws with them (the cross-bar only inferred: no draw tail in the seat); with the FOV fix off any field of view was taken | Real | As 1: only counted; with the FOV fix off none told (v6, w5); 16.5 step 4 records a `tail` at the nose-up stop with `seatarms` 1 and 0, naming the draws after them and the bar's own |
| 6 (low) | 16.5's disparity rule (the fist and the forearm within 24 px of the grip) fails with the arms placed right: the headless run's rest with the head straight had the forearm -153.2 px by the wrist against the grip's -122.8, 30.4 px apart (the forearm nearer the eyes); the view-projections' rule had no split by pass | Real: HANDSVERIFY_2026-12-02.md part 4 | 16.5: the fist within 24 px of the grip; the forearm within 10 px of its own placed values (about -136 px at rest with the head 30 degrees down, about -153 px by the wrist with it straight) or of a part beside it at its own depth; never 0; the view-projections told in each pass, c and d each V/2 within 6 |

Rebuilt and run: `mountguntest` 122 checks (v12 and p4 new) from the worktree, every other test program from both folders
(the numbers in the branch's report). Left open by the review: what the weapon camera's view-projections draw and their
shape across (the dump and a `tail` in the seat); what draws the cross-bar; nothing of this branch has run in the game, and
the owner gets it only after 16.5 passes.

## 18. Swordbreaker's truck .50: its seat told by its name, its moving-head check (2026-12-02 night, lane-next-1202)

The owner approved the Humvee's gunner arms in the headset at 21:35 ("No complaints whatsoever ... do that for
Swordbreaker's ... 50 cal as well"). The truck had no row at all, so its seat was "another vehicle's seat": the game's flat
arms whatever `seatarms` said (only `seatarms 1 any` reached it). Now its seat is told by its own vehicle's name, and the
gunner's arms for each eye and the plain fixes act there **once its own moving-head check (18.3) has passed**; until then
they act there only with the test words, as in every other vehicle's seat.

### 18.1 The truck's name and entry, from the game's own data

- **Which truck**: the player's end truck is `Vehicles/technicaltruck/TechnicalTruck_Restricted` (2.1: MeatMarketLogic's
  spawn EB4B7D4C at (-610.41, 78.44, -2091.80)). Its `VehicleEntityData` Mesh is the CompositeMeshAsset 1A025C8F whose Name
  is **`vehicles/technicaltruck/technicaltruck_restricted_Mesh`** (the public dump's `TechnicalTruck_Restricted.txt`, its
  Mesh line, and `technicaltruck_restricted_Mesh.txt`, its Name; both kept in the session's `mounted_a6\ebx`). That is the
  field the seat's reader reads (the data's Mesh at +0x170, its name at +0x8): on the Humvee it read the Humvee's own
  MeshAsset Name, `vehicles/humveearmored/spec/humveearmored_hmg_Mesh`, letter for letter, in every seat pass since the
  second session (`bf3vr_1202hv_humvee50.log`, `bf3vr_1202mh_humvee50.log`). The truck has no NameSid (the Humvee's is
  "Humvee").
- **On this PC**: Swordbreaker's own bundle names it (`Data\Win32\Levels\SP_Earthquake\SP_Earthquake.sb` and the patch's,
  3 times each, beside the enemy technicals' `technicaltruck_mesh` and the KORD's `kord_mesh`); no other level's bundle has
  it (Uprising's has only `technicaltruck_static_mesh`, a prop; Night Shift's, SP_Sniper, the plain `technicaltruck_mesh`). So a seat with
  this name is Swordbreaker's end truck.
- **Its gunner entry**: the restricted truck's second `PlayerEntryComponentData`, `EntryOrderNumber 1`, `AntEntryID
  Humvee_Gunner` (the driver's `EntryOrderNumber 0`), numbered as the Humvee's data numbers its gunner, whose seat the reader
  read as +0x3D4 1 in all its passes.
- **The earlier Swordbreaker logs** have no seat line for it: the owner's only time on the truck
  (`build\logs\bf3vr_1126_owner_play_swordbreaker.log`, 03:30:48-03:31:32) was before the seat reader. It shows the seat's
  start (`the player's soldier pointer isn't a ClientSoldierEntity`, 03:30:48.694: +0x3D8 not the soldier, the player
  controlling the truck as on the Humvee), its climb-in's scripted camera (03:30:48.697 to 03:30:52.941: 4.2 s), and the
  gunner's own first-person views drawn from one camera there too (the 352-byte dump at 03:30:48.745: its eye (0.567 2.138
  0.323) in the arms' space, the picture's 105.9 degrees, the near plane 6 cm), then the end scene and the level's end at
  03:31:32.

### 18.2 What changed (src\mountgun.h, src\mountseat.cpp; `mountguntest` r1, s5, v11, v13, p4)

- `kGuns[0]` (the truck): its entry row (1) and its vehicle's name row filled from the data (18.1); every other row
  unmeasured as before. So its gunner seat is told for the truck by its name (TellGun's kByName) and its rows are refused
  (Ready: its pivot first): another seat, as before, with or without `mountgun 1` (s5, v13).
- `Gun::seatProven`: the gun's seat has passed its moving-head check and the owner's look. The Humvee's: yes (part 1 of
  build\handover\MOVINGHEAD_2026-12-02.md and the owner's 21:35). The truck's: **no** until 18.3 passes.
- `ArmsSeat` (seatarms) and `FixSeat`'s default (seatfix without its line) ask for a seat told by its name **and proven**:
  the Humvee's as before; the truck's only with `seatarms 1 any` and `seatfix 1`, as every other seat the player controls.
  On foot and in a ride where the player keeps his soldier never (v11, v13, p4).
- The log in the truck's seat says so: `Mounted gun: a vehicle's seat: entry 1 of a ClientVehicleEntity at ... its mesh
  "vehicles/technicaltruck/technicaltruck_restricted_Mesh" ... he controls the vehicle (the plain fixes not in this seat by
  default: told by its vehicle's name, its moving-head check not passed yet ...)`, and `Mounted gun: seatarms 1 not here by
  default: this seat (the truck's .50 (Operation Swordbreaker's end), entry 1 of ...) is told by its vehicle's name but its
  moving-head check hasn't passed yet ...`. With the check's own words (`seatarms 1 any`) the arms' line says it is the test:
  `Mounted gun: seatarms 1 in this seat (seatarms ... any: a test; told by its vehicle's name from the game's data, its
  moving-head check not passed yet, docs/research/mounted_gun.md 18): the gunner's own first-person arms placed for each eye`;
  only the proven seat (the Humvee's) reads `(told by its vehicle's measured name, its moving-head check passed: on by default)`
  (the review of lane-next-1202, its third finding: the line had read "measured name" for the truck under `any` too).
- **When 18.3 passes**: `kGuns[0]`'s last word in mountgun.h becomes `true` (one word), `mountguntest` r1 and v13 are told
  so, and the truck's arms and plain fixes are on without their lines. Nothing else changes.

### 18.3 The truck's moving-head check (the next game session; nobody in the headset)

The truck's seat lasts about 29 s (2.9: the earthquake at 19 s, the player pulled out at about 29 s into the end scene),
and each pass ends the level's fight: every pass starts from a checkpoint before the truck.

1. **Getting there.** The nearest copy is `build\saves\sb_PARKOURSTARTSAVEb_2026-11-18` (four files and SHA256.txt: the
   newest of Swordbreaker's, the parkour's start, the player at (-542.8 77.2 -2032.5) facing west); `sb_EXTRACTIONSTARTSAVE_
   2026-11-18` is earlier (after the AT4 roof). From the parkour: the rooftops, the bazaar (kill the three in the hall or the
   squad holds), the IED wire down the "Mohamed & Mohamad Trading Co" stairs, the laundry, the corridor to the landing with
   "PRESS [Z] TO PRONE" at (-590.3 74.4 -2099.6) where the 2026-11-18 run stuck (the owner went on from there on 2026-11-26:
   look for the crawl gap prone, the stand-in's head 50-70 degrees down); then the trigger-man, the bomb, the overpass with
   its M249, the meat market and "GET ON THE 50 CAL": the truck at (-610.4 78.4 -2091.8), its gunner entry by the use key
   within 5 m. **`tools\savewatch.ps1 -Prefix sb -Minutes 120` from the start** (the four files copied each time they change
   and stay still 1.5 s, with SHA256.txt, never over a copy; its lines in `build\survey\savewatch_sb.txt`): every checkpoint
   kept as `build\saves\sb_<sid>_<date>` (b, c, ... after the first); the last one before the truck is where passes B and C
   start (LOAD LAST CHECKPOINT after each end scene, or that copy put in under a closed game). The owner's save backed up
   first and put back after (4 of 4 SHA256); weapon.txt back to its hand-over bytes at the end.
2. **weapon.txt** (the hand-over lines below them): `forceheadless 1`, `standin 1 0 0`, `viewlog 20`, **`seatarms 1 any`** and
   **`seatfix 1`** (the truck's test words: without them its seat is as the game draws it), `usetest 120` only for the use.
   The head: `build\headtest.txt` written once seated (never before the game starts), as 16.5's files.
3. **The seat line** (the first pass): copy `Mounted gun: a vehicle's seat: entry 1 of a ClientVehicleEntity ... its mesh
   "..."`. **Pass: entry 1 and the mesh `vehicles/technicaltruck/technicaltruck_restricted_Mesh`** (any case) and `he
   controls the vehicle (seatfix: ...)`. If the reader names it otherwise, write its text down: kGuns[0]'s name row takes
   it, nothing else changes; with `seatarms 1 any` the pass goes on all the same. The arms' line then says the test:
   `Mounted gun: seatarms 1 in this seat (seatarms ... any: a test; told by its vehicle's name from the game's data, its
   moving-head check not passed yet ...)` (18.2).
   **The driver**: `tools\mh50.ps1 -Seat Truck -Plan A` (then B, C), the soldier within 5 m of the truck: it puts in
   `seatarms 1 any` and `seatfix 1` itself, taps E till the seat's line comes (no `usetest`: the truck's entry is no scripted
   prompt), and runs steps 4-6 on the truck's 29 s (written from these steps and the Humvee's driver; **not run yet**: watch
   the first pass's notes, `build\survey\mh50\seat_notes.txt`, and stop it if a step lands outside the seat). Its hand-over
   copy of weapon.txt is `build\weapon.mh50.bak` (made from weapon.txt as it is when the copy isn't there: make it while
   weapon.txt is the hand-over's).
4. **Pass A, the hands aiming** (16.5 part 1): `mouseaim 0` for 1 s, then `mouseaim 1` with `standin 1 0 20`; the shake file
   (`shake both 40 15 0.8`, `noise 0.02 0.2`, `noisefast 0.26 60 180`, `seconds 12`, `log 2`), then the burst file (`burst yaw
   60 250 400`, `seconds 8`, `log 2`); the gun fired 3 s (the left button, the game in front) in the shake; `burstnow 4 9`
   twice in each file.
5. **Pass B, mouse aim waiting** (16.5 part 2): `mouseaim 0`, the same two files and bursts; the climb-in's end filmed
   (`shake yaw 30 1.0` written right after the use, `burstnow 16 3` written 3.8 s after it: the climb-in is 4.2 s).
6. **Pass C, the gun's stops**: `mouseaim 0`, the shake file (`seconds 20`); mouse Y -40 a frame for 1.5 s (the nose-up stop:
   the truck's stops are 20 degrees each way, 2.2), `burstnow 4 9`; mouse Y +40 a frame for 3 s (the nose-down stop),
   `burstnow 4 9` with the head turned 40 degrees each way (the Humvee's arm spike showed there: section 19, its pass C done
   here too with `seatfold 1` and without).
7. **Pass** (every second of every pass, the `Seat arms (seatarms 1: placed for each eye)` lines, read with
   `tools\seatlines.ps1 -From <the use's time>`): **every gunner view moved and none left as the game made it**, the views a
   frame read in the seat's own first quiet second (the Humvee's are 4 a frame, 2 a pass; the truck's were never seen:
   seatlines reads the commonest N / frames and says it, and a count other than 4 is written down, not a failure) and the
   same in every second after (0 in no second), a and b each about half; `0 with their pass not known` (up to one frame's
   views in the seat's first second), `0 at no place of a view build` (16.5's rule: the Humvee had 1-2 such frames at its
   stops and before its move-out; write each down with its nearest place; more than 2 frames in a pass fails), `0 at a
   place of the body's but looking elsewhere`; the fists within 24 px of the spade grips' shift in every burst picture where both are seen
   (`tools\disparity.ps1 -Against grip -Judge fist -Range 300`), never 0; the forearms never 0; the far world within 0.5 px of
   what `seatarms 0` gives there; the climb-in's end film with no flat picture between placed ones; 72 frames a second in the
   quiet seconds; the HUD in both eyes; with `seatfix 1` 0 `| nudge` frames, no look search, no `isn't a ClientSoldierEntity`
   line while seated; no `Seat arms` line in the climb-in, the end scene or on foot after.
8. **Then**: kGuns[0]'s `seatProven` made `true` (18.2), the tests run from both folders, and the owner told, with both eyes'
   pictures of the truck's gloves on its grips beside the Humvee's.

Only the owner can judge the hands on the truck's grips in the headset. The truck's own left-hand IK target and its turret's
angles feeding no bone of the gunner's (2.7) may leave the left glove off its grip at the stops: write the glove's distance
from its grip down in pass C's pictures.

### 18.4 The owner's play of the truck's seat (2026-12-03 02:02): approved, `seatProven` true

The headless check's pass A (01:24, `tools\mh50.ps1 -Seat Truck -Plan A`, build\handover\VERIFYNEXT_2026-12-02.md) told the seat by its
name and put the arms in stereo on the truck's gun (the right fist within 24 px of its grip, the climb-in film with no flat picture), but by
18.3 step 7's numbers it failed: 132 views (about 33 frames) at no place of a view build, the left glove 36.9 and 40.4 px off the receiver
beside it (about 5-6 cm deeper), 63-69 frames a second in the quiet seconds. Every truck seat ends the level (straight into Uprising) and
needs a walk onto the overpass to spawn the truck again, so the owner walked the soldier there and then played the seat himself in the
headset with `seatarms 1 any` and `seatfix 1` (02:02:25-02:02:54, a real moving head): `tools\seatlines.ps1 -From 02:02:25`: 6800
gunner views, 6796 moved, 40 left as the game made them, 1707 frames. **The owner: "Yeah, no, it was good. I liked it. I liked the
finishing touch."** So kGuns[0].seatProven is true: the truck's gunner arms (ArmsSeat) and the plain fixes (FixSeat) act there by
default, as in the Humvee's. Left as polish for the end (the owner, 2026-12-03: polish waits till the levels are done): the left glove's
depth against its grip, the frames at no place, the seat's frame rate.

## 19. The arm spike at the nose-down stop: the soldier's own body, folded onto each eye (2026-12-02 night, lane-next-1202)

The moving-head check of 2026-12-02 (build\handover\MOVINGHEAD_2026-12-02.md part 1, pass C) took four pictures at the M2's nose-down stop
(`screenshots\mh1202\C_down1_00..03`, `burstnow 4 9` ending 20:12:12.082). In 00 and 01 (the head turned 40 degrees right and 15 down: the
`View:` lines' "head -40.5, pitch -15.2" at 20:12:12.06) **a camo sleeve is stretched into a long spike in both eyes**; in 02 and 03 (the head
swung back) it isn't.

### 19.1 What the pictures and the log say

- **Its point sits at the near plane.** Its tip is at (2158, 558) in the left eye and (1317, 670) in the right (of 2400 x 2400): 841 px apart,
  where the far street is 0-4 px and the grips about 110: about 6-7 cm before the eyes, where the game's first-person projection cuts
  (its near plane 6 cm: the 352-byte dumps' `-0.06`; the mod's own `nearplane` isn't used). The sleeve's camo runs on into it, and in the
  right eye thin black slivers stand beside it (depth with no colour: a depth pass's copy of the same mesh cut otherwise, as the forearm's
  black spikes of 2026-10-31).
- **Not a view of the mod's.** That second (`Seat arms` 20:12:12.303) all 288 gunner views were placed, each told by its place within 0.4 mm
  (`made from the game's camera 288`), 0 at no place, 0 pass not known, 0 looking elsewhere; the two "no place" frames of pass C were 6 s
  earlier (20:12:05, one frame) and 6 s later than the pictures; the 80-byte view-projections are only counted, never moved (`PlaceViewProjection`
  with place false in every mode); the 4 views a frame are the gunner's own (2 a pass: the first carrying 3 draws, the second 10-11, the
  `Picture order` lines' `f3 ... f10`), drawn with the sleeve that grows into the spike. The far world and the gun stand where they should.
- **Each eye is far from the game's camera there.** The views were moved up to 210.6 and 226.4 mm in those seconds (the head turned 40 degrees
  and swung on the replay's neck, the arm of the game's eye taken off), and at the nose-down stop the game's camera, rigid on the gun's
  pitch body (R4: from the pivot (0, 0.340, -1.005)), rides 0.42 m above and 0.28 m ahead of its rest place while the gunner's body stays on the ring.

### 19.2 The cause: the game's own first-person soldier, seen from where its camera never is

The gunner's first-person soldier (`Show1pSoldierInEntry`, 2.7) is the same mesh the mod knows on foot (skin.cpp `kArmDraws`): the gloves
(13755/15051) and their depth (7617/49995), the bare forearms, **the chest and sleeves (8529/0: palette entry 0 the chest, 1-6 the left
sleeve, 8-13 the right)**, **the body's depth (21189/28806)** and **the legs (4506/8529)**. The game keeps the chest out of its own camera's
sight: on foot the draw scan has the camera 0.58 m off the chest bone's bind place, at neck height, looking along that bone's down (the chest
turned away into the camera's plane), where the collars and sleeves sit as a body's do (the camera at 1.70 m in the collar's bind frame). The
triangles joining the sleeves' tops to the chest are stretched where only that camera can't see them. Each eye's place is that camera's no
more: 21-23 cm off it at the worst, and from there the joins show, cut at the near plane: the spike, and its depth copy's black slivers. On foot
the mod never shows them (its own arms fold every body bone onto a line: DrawArms' `c`); in a scripted scene the eyes stand 32 mm off the
game's camera and the joins stay too thin to see; in the seat with `seatarms 0` the arms are drawn from that camera, flat.

**Not yet seen in the seat itself**: no draw list (`tail`) was taken there, so that these three draws are the seat's is the mesh's own
reading (the seat's gloves, forearms and camo sleeves are the on-foot mesh's). The `Seat arms` line now counts them each second (19.4).

### 19.3 The fix, behind weapon.txt `seatfold 1` (OFF by default)

In a gun's seat with the gunner's arms placed for each eye (`seatarms 1`; never a scripted picture), those three draws (the player's own
palette, the first-person stencil) are drawn with a copy of their palette whose **body entries (`c`) are folded onto the eye of the view
they're drawn from** (`seatbody::FoldBody`; skin.cpp `SeatFoldDraw`, in the arms' space where the palette is too): every vertex wholly on
them lies at the eye, so every joining triangle has no area from that eye, the game's own way of keeping the chest unseen, from each eye's own
place. A vertex partly on them is drawn where its sleeve bones alone put it (on the ray from the eye), nearer. The sleeves, gloves, forearms
and every other entry stay as the game poses them. The cost: three palette copies a pass in the seat.

**Which eye** (`seatbody::FoldEyes`, since the review of lane-next-1202, its first and fifth findings): each pass keeps the eye of **its own
last gunner view this frame, and only while that view was placed** (moved to its pass's eye, or there already: `SeatBody` notes each view as
it judges it, `NoteFoldView`). A gunner view of the pass left as the game made it (at no place, looking elsewhere, its pass not known) takes
the pass's eye away (both passes' when its pass isn't known), and so does a view that comes with no fresh build to place it by: the body's
draws after such a view are drawn from it, where the game put it, and folded onto an eye elsewhere their joins would gain the very area the
fold takes away (pass 0 placed, pass 1's first view left at no place at a stop: pass 1's chest folded onto the left eye up to 0.2 m off the
camera it is drawn from, the spike again, and counted as folded). A draw asks for its own pass's eye by the same rule its views are told by
(the eyes' pictures so far: `PassOfPictures`); with none, or the switch off, it is drawn as the game draws it (counted: E below).

Tested offline (`mountguntest`, 129 checks): **b1** a join from the sleeve's top to a chest kept out of the game camera's sight: no area from
that camera, 53,454 square px from an eye 0.21 m off it turned as the picture's, 0.008 after the fold; **b2** a vertex half on the chest drawn
0.0000 px from its sleeve's own place, its depth halved; **b3** only the body's entries change (the chest 1, the depth's 14, the legs' 14, the
gloves' none), every other entry bit for bit; **b4** the head moving (40 degrees each way at 0.8 a second and 15 up and down, the hands
aiming, 72 frames a second, 5 s, the game's order of uploads) with gunner views left as the game made them mixed in (40 at no place 0.42 m
above every place, 28 looking up, 19 with their pass not known): of 1,440 body draws the 1,353 after a placed view all folded onto their
own view's eye (0.0003 mm off at the worst), the 87 after a view left none folded; the first rule (the last placed view's eye, whatever its
pass) folded all 87 onto another view's eye, up to 373 mm off; **b5** such a draw folded onto another view's eye 0.21 m off: its join
94,133 square px from the game's camera it is drawn from (the spike), 0.1 drawn as the game draws it; **p5** the wiring (the gates, the hook
after the gloves' stamp, each pass's eye noted right after each view is placed or left and taken away with no fresh build, the draws' pass
told as the views', the word off without its line).

### 19.4 The check for the next game session (nobody in the headset), before `seatfold` goes on by default

Uprising's Humvee from `up_STAGINGAREASAVE_2026-12-02`, as 16.5, driven by **`tools\mh50.ps1 -Plan S`** (the 12-02 driver of MOVINGHEAD_2026-12-02.md
part 1, kept in the repository since the review of lane-next-1202, its eighth finding: its plans A, B and C as they ran, S for this check;
its hand-over copy of weapon.txt `build\weapon.mh50.bak`, made from weapon.txt as it is when the copy isn't there), which puts in
`forceheadless 1`, `standin 1 0 0`, `viewlog 20`, `usetest 120` for the use and `mouseaim 0` above the hand-over lines; the lines read
after with `tools\seatlines.ps1 -From <the use's time>`:
1. **Which draws**: in the seat, the per-second `Seat arms` line's new end: `the soldier's own body draws (the chest and sleeves 8529/0, the
   body's depth 21189/28806, the legs 4506/8529): N seen, F with their body's bones folded onto their eye, E left unfolded with seatfold on:
   no placed gunner view of their pass before them this frame (seatfold S)`. **Pass**: N about 2 passes x 72 frames x the draws a pass
   (expect 144-432 a second); with `seatfold 0` F = E = 0. If N is 0, these draws aren't the seat's: take a `tail` at the nose-down stop and
   stop here (the fold does nothing then; leave it off).
2. **The stop, the head moving** (plan S does it): the shake file (`shake both 40 15 0.8`, `noise 0.02 0.2`, `noisefast 0.26 60 180`,
   `seconds 31`), mouse Y +40 a frame for 4.5 s (the nose-down stop), then `burstnow 4 9` four times 3 s apart with `seatfold 0`, then the
   same with `seatfold 1` (written mid-shake; the head keeps swinging). Then one held pose, the head 40 degrees right and 15 down
   (C_down1_00's): a track of **two** alike rows (a track of one row is refused: `Head test: no track of two rows or more`), written as
   `build\headhold.txt` with the rows `0 -40 -15` and `60000 -40 -15` (yaw left positive: -40 is 40 to the right) and `build\headtest.txt`
   `track headhold.txt`, `seconds 14`, `log 2`; a burst with `seatfold 1`, then one with `seatfold 0`.
3. **Pass**: with `seatfold 1` no spike or black sliver at the nose-down stop in any picture, either eye, at any head turn of the sweep or in
   the held pose; in every second with `seatfold 1`, **F + E = N; E = 0 in a second whose gunner views were all placed** (0 pass not known,
   0 at no place, 0 looking elsewhere), **and otherwise E no more than that pass's body draws for each view left** (N / the line's frames /
   2 a view, rounded up: the draws after a view left as the game made it are drawn as the game draws them, by design: 16.5 allows 1-2 such
   frames at the stops; a frame with no fresh view build leaves its draws unfolded too, and its gunner views aren't counted at all, so
   that second's gunner views fall short of 4 x its frames as well: write it down); seatlines.ps1 judges both. The sleeves, gloves and forearms in the rest pictures (`C_rest`-like, the gun at rest,
   the head still) the same with `seatfold` 0 and 1 (`tools\picdiff.ps1` on the arms' box: under 2 of 255 apart), the fists still within
   24 px of the grips' shift; 72 frames a second in the quiet seconds; no `Seat arms` line on foot.
4. **Then**: `seatfold` on by default in a seat with `seatarms 1` (skin.cpp's `int seatFold = 0;` and the file-gone reset to 1, the p5 check
   told so), the owner's look at the nose-down stop with his head turned. Swordbreaker's truck gets the same pass in 18.3 step 6.
