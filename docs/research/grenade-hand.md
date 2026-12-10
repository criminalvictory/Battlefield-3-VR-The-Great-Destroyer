# The grenade in the hand and the instant throw

The owner's first try of grenades by hand (2026-12-03, a Quest 3, `build\grenades.txt`: `grenades 1`, `steer 1`, `strength 4`):

- "I don't see the grenades at all ... I can hear it being grabbed ... pulling the pin ... I can see it on the floor. But I don't see it in my
  hand. That's really bad."
- "Is there any way you can make it instantaneous?": 0.35 s from the let-go (the mod presses the game's grenade key) to the game's grenade coming
  out, the game's own throw animation before its release.

The job: **(A)** the M67 visibly in the holding hand, fitted in the palm with its pin and ring while the pin is in, from the first take in a level;
the pin and ring in the other hand as it's pulled, and falling. **(B)** the throw instant: at the let-go the grenade leaves the hand at once on the
steered path, and the game's own grenade takes over mid-air where and as fast as ours is then (no jump, no second grenade), ours hidden then; if the
game's grenade never comes out, nothing misleading.

The owner's grip photos (2026-12-09, build\designs\grenade_grip_photos\ball_01..04.jpg): a ball held in the left hand, cupped round the whole of it,
the thumb's pad on one side, the index curled over the top, the middle and ring fingers round the far side, the little finger under it, every finger
touching it, the palm close behind but not flat on it; from the back of the hand a C.

Branch `lane-grenadehand-1209` (from main 1594f33). The grenade method itself stays DanInDev's (github.com/DanInDev, MIT), credited in
`src\grenade.h`; nothing of this part is his.

## Where it stands

**Everything that can be built and checked without the game is built and checked offline; everything that needs a number only the game can give is
behind an "owed" flag, and nothing runs from an owed number.** Until the rows are measured (the runbook below), a player with `grenades 1` plays
exactly as before: nothing is drawn, the fingers are as before, and a player's own throw starts the instant copy only from a body drawn in the hand,
so each throw goes as before (its start pulled in, the old flying copy written). Only the test throw `grenadehand` flies the copy unseen, for the
record. Players without `grenades 1` get none of it (p5).

Why a player's throw gets no unseen copy: with nothing drawn, a copy flown from the hand would have the game's grenade come out where the copy is
when the game spawns it (up to 10 m out with the eye's line proven clear, 0.33 s after the let-go with both delays 0), out of nothing, and a copy
bounced off a near wall would have it come out near the eye already slowed, where the game's own physics would have bounced it as before.

| Part | State |
| --- | --- |
| The pure math (src\grenadedraw.h): the body in a hand, the pin and ring, the palettes, the copy's flight, spin, bounces and rest, the converge, the path's sweeps, the write ahead, the hiding, a grenade already lying, first wins | built, tools\grenadetest.cpp q, i, k, a, o rows (o9 the sweeps, o10 a grenade already lying) |
| grenades.txt's new words (src\grenade.h) | built, p5-p8 |
| The game's data for it (SpawnVisualAtWeaponBone, DeployTime, CollisionSpeedMultiplier, MinBounceSpeed) | built, g1 checks all 21 offsets against bf3_mem.exe's own reflection: 21 of 21 |
| Layer 1: the game's own M67 draw kept as drawn, pinned for the run, drawn at the mod's bones (src\gunhost.cpp KeepAsDrawn, HostBones, Pin; src\hostrules.h) | built, tools\hosttest.cpp h17-h19, w21-w24 (on WARP: the same pixels as the game's own draw) |
| The draw points in src\skin.cpp (DrawGrenade after the arms; GrenadeFirstPerson's first-wins redraw; the world's draws watched while a copy flies) | built, l4 reads them; **nothing drawn till the hold is measured** (HoldReady) |
| The instant copy in src\grenades.cpp (from the body as drawn; its clock, sweeps, bounces, floor, write ahead, hiding, handover line) | built, l5 reads its start; a player's own throw only once the body is drawn (till then as before); `grenadehand`'s flies unseen from the hand's point |
| The pin and ring's life (in, hooked and sliding, on the finger, gone) | built; on the finger only once its rows are measured (RingReady), till then gone at the out |
| The fingers closed onto it, the pin hand's index hooked (src\hands.cpp) | built behind the shares (GripShare, HookShare: 0 till measured); the right's grip posed at the right glove's own width and slim, its fingers whole (q4, l6) |
| The record (weapon.txt `grenadeprobe 3`: the game's hold frame by frame, the world's draws near the copy, build\m67\record.txt) | built, not yet run in the game |
| grenaderows.h (the hold, the mesh, the fingers, the ring on the index, the left's mirror) | **owed**: start values only, never drawn from |
| m67rows.h (the projectile's fingerprint, the lead, visual and deploy, the start rule) | **owed**: the safe defaults (the count drop, a frame, the game's own data) |
| Layer 2 (src\m67kit.*, shaders.cpp's catches): the run's first take before the game ever drew its M67 | **not built** (its record is owed) |
| tools\grenadefit.cpp (the fitter) | **not built** (it needs the M67's mesh dump) |
| The loose ring (loose.cpp's `m67ring`) | **not built**: the ring is gone when the finger lets go |
| The converge onto the game's own path | the math built (a5), **not wired**: the game's start rule is owed (m67rows.h kStartRule) |

## How it works

### What is drawn

Only the game's own first-person M67 draw (colour 7065 indices from 0, depth 7065 from 7065, base 0, the first-person stencil 32), never a stand-in,
moved by the mod's own palette as the knife and the lying guns are. Its per-draw block is the gloves' size (4096 bytes: 60 bones of 48 bytes, then the
block's tail as the game uploaded it). Bone 0 is the body with its spoon, bone 1 the pin and ring, every other bone zero (a part folded onto a point:
nothing drawn of it). The palettes (grenadedraw.h `Palettes`):

```
the pin in:   one draw   [B, R1, 0 ...]          (R1 = B: the pin and ring with the body)
the pin out:  two draws  [B, 0 ...]  (the body)  and  [0, R1, 0 ...]  (the pin and ring)
after the throw: the ring alone [0, R1, 0 ...]; the copy in flight: [Bflight, 0 ...]
```

Each draw has its own near cut: only what is in a hand is drawn with none (nearer the eye than the game's 6 cm near plane); the copy in flight and a
lying ring are cut as the world is. The world stays on the game's own near plane.

### Where and when

- **Right after the arms' own draw** in each first-person pass and eye (`DrawGrenade` in src\skin.cpp): after the gloves' colour and depth draws and
  the body's depth (DrawArms or a gun's rig: kArmDraws 0, 1, 4), after the bare arms (DrawBareArms), after Dima's gloves and depth passes
  (DrawDimaArms). Never in the scope's own view (scopeview::Drawing), never without the hands on, never without that hand's glove drawn (the
  right's own pose, the left tracked): an untracked hand shows no grenade.
- **Once a frame, eye and pass** (`FirstWins`, keyed by the frame, the eye, the pass's hash and its view): when the game's own M67 draw comes first in
  that pass (only during the game's own throw: the game draws its M67 only while it's the game's weapon), that draw itself is redrawn at our bones
  (`GrenadeFirstPerson`, the knife's DrawWithPalette way) and the host skips that pass; else the host draws it and the game's own M67 draw is left out
  there. When no pass key can be made, the game's own draw is ours (never left out with nothing drawn).
- **Depth after colour** in each eye (hostrules::DepthAfterColour, as the lying guns'): never a silhouette of depth alone.

### Layer 1: kept from the game's own draw, for the run

The first time the game draws its M67 (a throw, the probe, a scripted throw), `gunhost::KeepAsDrawn` keeps that draw as the game made it (its mesh
copied on the graphics card, its shaders, textures, layout and states held, its material constants copied; refreshed every 2 s while seen) and
`gunhost::Pin` keeps the kind for the run: never let go by Sweep's idle rule nor by the cap on kinds; let go only by Clear (`lyinghost 0`, a device
change). Every later take shows the grenade, every level, till the game exits. `gunhost::HostBones` draws the kept draw with the bones given (its
first n, the rest zero, the block's tail kept: hostrules::BonesPalette), through gunhost's own palette buffer, with the host pass's own view.
hosttest w21-w24: on a software graphics card, the kept draw at the game's own bones gives the same pixels as the game's own draw (0 differ).

**Layer 2 is not built** (below): **the first take of each run shows no grenade until the game has drawn its own M67 once** (its first throw).

### The body in a hand

```
the right:  B = Rigid(P32) H                 P32 = rightGlovePose x RigidBone(32, rightFingers[32 - 23])   (the right palm, bone 32)
the left:   B = Rigid(P1) S H Z              P1  = leftPose x RigidBone(1, leftFingers[1])                (the left palm, bone 1)
```

H is grenaderows.h kHoldRel (the M67's mesh on the right palm as the game's own hand holds it), S negates x (the gloves' bind spaces are each other's
mirror across x), Z the M67's own mirror: Z1 across its fuze-and-spoon plane (kMirror), Z2 across its equator (kMirrorInverted, `lefthold
inverted`). det(S H Z) = +1 with either: no face drawn inside out (q1). The palm is taken without the glove's widening (grenadedraw.h `HandBone`,
handpose::RigidBone: the widening taken off as handpose puts it on, across the hand about its middle, the width read off the bone's own determinant as
SkinTable reads it), then Rigid makes its turn exact, its handedness and place kept (q2): the grenade is never drawn wider with the palm. The left body
is exactly the right's mirror image across the room when the left palm is the right's mirrored (q3).

With the left glove posed as the right one is (weapon.txt `leftlikeright`, on by default since lane-lefthand-1209, merged with this lane on int-1209)
the left palm and fingers are drawn rigid and HandBone gives them back as they are. With `leftlikeright 0` the palm is 1.15 wide and the fingers at
0.88, and Rigid alone could not take that off: handpose widens the palm along its own across axis about the hand's middle (kAcross, kMiddle: 1.24 m
from the bind space's origin), not along the bind axes about the origin as q2's first row models it, so Rigid of the 1.15 palm kept a turn of 4.4
degrees and a place that put the hold 83 mm from where the palm at width 1 puts it, at the hand's middle (the ring on an index slimmed to 0.88 likewise,
67 mm at its tip). Found by the review of int-1209 (2026-12-09) while nothing was drawn (HoldReady false); HandBone takes both off exactly (q2's and
i2's second rows: 0.01 mm at most, either hand, against those 83 and 67 mm the old way).

The body drawn in a hand is noted each frame (grenades::NoteBodyDrawn, the arms' space with its origin): the copy leaves from there.

### The pin and ring (bone 1)

`RingPose`'s modes: **in** (R1 = B); **hooked** (R1 = B T(s Lpin upin), s = min(apart / pinPull, 1): slid out along the pin's own axis); **on the
finger** once out (R1 = Rigid(F) K for the right index's last segment, bone 31; the left's F S K Zring with its bone 15; F through HandBone, the
finger's slimming taken off about its own knuckle where the palm put it, so the ring sits on the finger's middle line as drawn), reached over 3 frames from
the pin's last place (a blend, RingBlend); **falling and lying** (a loose body's pose through hostrules::FrameInDraw); **gone**. It falls when that
trigger is let go (under 0.35), that hand grips something, or 1.0 s after the out (RingFalls). The pin hand's index is hooked while it holds the ring
(grenaderows.h kPinHook: 70 and 40 degrees more at its middle and last joints, start values).

While the ring's rows are owed (RingReady false) the ring is drawn with the body while the pin is in and is gone at the out. The loose ring isn't
built: "falling" is "gone" for now.

### The instant copy

At the let-go (the frame it's seen, `letgo` 2 frames):

- **its start**: the body's middle as drawn in that hand within the last 3 frames (BodyWorld): never the launch's start pulled in towards the eye
  (the old copy's, `l.startWorld`). No jump at the let-go. A player's own throw with no body drawn (the hold owed, that hand's glove not drawn,
  `show 0`) makes no copy: the throw as before. The test throw `grenadehand` leaves from the hand's grenade point in that frame (`pointNow`), flown
  unseen while the hold isn't drawn (step M's world draws, the handover line);
- **its speed**: the launch's (MakeLaunch: strength, ratio, the cap); **its turn**: the body's as drawn; **its spin**: the hand's sensed spin, capped at
  20 rad/s; **its gravity**: the M67's own (GrenadeEntityData +0xC4); its bounce 0.3 and rest below 0.5 m/s (+0xC0, +0xCC), read at the let-go.

It flies p(t) = p0 + v0 t + 1/2 g t^2 (no drag), turning at its spin (a2). Its sweeps while it flies (ground::Sweep, answered a frame or two
later, lost after 0.4 s): along its path (flags 0xB5: a hit bounces it, v' = k (v - 2 (v.n) n), its radius off the surface; slower than the rest
speed it lies), and from the game's eye to its place a lead and two frames ahead (flags 0x95: soldiers stop it too). The path's stretches tile its
whole flight whatever the frame's time (grenadedraw.h PathStretches, o9): each frame from where the last ask left off to three frames past its clock,
the first from the hand, after a bounce from the hit (BounceAt, the floor's too); one sweep a frame at 72 or 60 Hz, two or three where a frame has
more to cover (its first, from the hand; a hitch; a bounce answered late: no piece longer than three frames unless three can't cover it). The old
fixed stretch a frame left 2.8 ms of every 60 Hz frame, the first frame from the hand and the stretch after a bounce unswept (a wall crossed there
was missed). A hit on the player's own body is passed by (the copy leaves from inside his capsule). Without answers (`walls 0`, the ground off, a
sweep lost, refused or not asked for want of a free ask: each counted), the floor under it (ground::Down) bounces it.

**The write** (WriteAhead), every frame from the key while the game's data is written: the copy's place and speed a lead (1/72 s till the record
calibrates it) ahead of now, as the game's InitialPosition and InitialSpeed in its shot frame. The start never further from the eye than proven
clear: the eye's newest answered line within 3 degrees of the copy's and clear past it by 0.1 m: the copy's own place (**proven**, the guard 10 m);
a wall or a clear line ending before it: pulled in to 0.1 m inside; no answer or `walls 0`: the launch's reach as before (the guard grenades.txt's 5 m);
**a line answered along another way proves nothing: the launch's reach, and never past a hit it found** (o5; the design's text read "the last
proven-clear distance", which along another way could have let a start past a wall). Past the guard nothing new is written (the last stays).

**The hiding** (HideNow), each frame: handed over when the game's grenade is first drawn in the world within 1.5 m of the copy (that same frame when
the world is drawn before the first person: skin.cpp's M67PartsNow asks grenades::CopyHandedOver before it puts the copy among its draws, the latch
being the last Present's; a copy drawn already in an eye or pass of that frame stays for the frame's rest, both eyes alike, and goes from the next:
never a frame with neither, never one eye alone). Only a grenade new to the world counts (grenadedraw.h PrintPlaces, o10): every draw with the
fingerprint is noted from the copy's start, near it or not, and one counts only where none was drawn before (5 cm, each followed as it rolls on
slowly), none in the copy's first 3 frames (the game's is out 0.30 s after the key at the soonest): an earlier throw's grenade lying at the seated
player's feet, or at the foot of the wall the next is thrown at, never hides this one's copy. The copy's place is published as it starts (never the
last copy's, nor the arms' origin), and each draw's place is read only from the palette bound for that draw (BoundSlot: an unskinned draw, or one
before the frame's first skinned one, would read another draw's bones). With no fingerprint known (now), at the game's count down and
a frame; no grenade out by the late cut-off (0.45 s from the key with both delays 0, 1.10 s with the game's): hidden, nothing misleading left
flying (one line in the log); a death, a load, the hands stale or no soldier: at once; its line from the eye answered blocked: that frame only
(never seen through a wall). The copy flies on unseen while the data is written (a late out continues its path) and ends when the data goes back.
The handover is said once: "Grenade: handover: the game's grenade X cm from ours at its first drawn frame".

**The view through the throw**: a throw whose instant copy leaves the hand drawn forces `throwview hands` for that throw (from its key till the
view's hold ends, grenades.cpp g_copyView): the game's throw arm and its grenade never shown with it, so never a second grenade. A throw with no copy
drawn (the hold owed, the run's first take before the game drew its M67, a hand whose glove isn't drawn, a copy that couldn't start, a test's flown
unseen) keeps the view as grenades.txt says: the game's throw arm and its grenade as before, never a throw with no grenade seen. The ring alone (on
the finger after a throw, no body, no copy) never takes the game's own M67 draw (its throw arm's grenade would go, only the ring left): it's drawn
after the arms' draw, and the game's M67 as before.

**Fallbacks**: refused before the key (bf3 not in front, the game busy, none left, scripted, asleep): no copy, the grenade back with the stow sound
as before. A copy that can't start (numbers not finite, a body not rigid): the throw as before, from the start pulled in, said. The give-up, the data
put back, the dud's rules: as before.

## Settings (build\grenades.txt)

None of these words does anything with `grenades 0` or no file (p5).

| Word | Default | What |
| --- | --- | --- |
| `show 1/0` | 1 | the M67, its pin and ring in the hand (once measured); 0 as before |
| `first 1/0` | 1 | the run's first take drawn too (Layer 2: not built, the word is read) |
| `instant 1/0` | 1 with `steer 1` | the copy at the let-go and the handover (a player's throw: only from the body drawn in the hand); refused with `steer 0` (said once); forces `throwview hands` for a throw whose copy is drawn |
| `visual copy/game` | game (m67rows.h) | copy: the shot's SpawnVisualAtWeaponBone (+0xBE) written 0 at the key, put back with the rest (step D decides) |
| `deploy 0/game` | game (m67rows.h) | 0: the firing data's DeployTime (+0x0C) written 0 at the key, only where its fingerprint (0.0, 0.25, 2.0 after it) is the M67's (step DT decides) |
| `walls 1/0` | 1 | the sweeps (the path's and the eye's); 0: the start pulled in as before |
| `converge 1/0` | 1 | the slide onto the game's path (read; not wired till the start rule is measured) |
| `ring 1/0` | 1 | the ring falls and lies (the loose ring isn't built: gone either way) |
| `late` | 0.45 / 1.10 | s from the key with no grenade out before the copy is hidden (0.2-2) |
| `lead` | the record's, else 1/72 | s the write leads the copy (-0.05-0.10) |
| `lefthold mirror/inverted` | the fitter's (mirror) | the left hand's M67: Z1 or Z2 |
| `grip photos/game` | photos | the fingers the fitter closed onto it, or the game's own hand (read; the fitter isn't built) |

weapon.txt's words for the tests:

- `grenadeprobe 3` (a level, as `grenadeprobe 1` and `2`: kept while its line is in weapon.txt, 0 without it): each throw's lines, its flight looked
  for, and the record: the game's own hold frame by frame (the M67's bone 0 on the game's right palm, bone 32, with its pin and the game's right hand
  of the same frame, `hold` lines), the world's draws within 3 m of the copy (`world` lines: each throw's own from its copy's start, each draw at
  its place once a frame, both eyes and every pass alike, up to 4,000 a throw; only a draw placed by its own palette), the handover (`handover`
  lines), appended to build\m67\record.txt beside the DLL at the throw's summary (never written from a draw's thread). It also keeps and pins the
  M67's draw (for the record), with grenades by hand on or off.
- Acting once, at the read that has their line, and only with the stand-in on (`standin 1`); tools\weaponkeep.ps1 never carries them from one film to
  the next:
  - `grenadehold <left|right> [s] [out]`: the M67 held still in that hand for pictures (up to 60 s, the pin out with "out"): drawn only once the hold
    is measured, said otherwise;
  - `grenadethrow ... [visual] [deploy0] [nokey]` and `grenadehand ... [visual] [deploy0] [nokey]`: steps D and DT's writes (`visual`: the shot's
    SpawnVisualAtWeaponBone 0; `deploy0`: DeployTime 0); `nokey`: the key refused as if bf3 weren't in front: the data put back at once, nothing
    thrown, no copy (step H7: nothing may fly).

## The rows and how they're measured

`src\grenaderows.h` (the fit) and `src\m67rows.h` (the record) say where every number comes from. Owed today:

| Row | From |
| --- | --- |
| the M67's mesh: its body's middle and radius, the spoon's line, the pin's axis and length, the ring's hole | step 0: `build\gamesounds.exe --mesh weapons/m67/m67_1p_mesh --out build\m67` (and m67_3p_mesh; `--dump weapons/m67/`) with the game NOT running, into the worktree's build |
| the game's own hold (kHoldRel's turn) | step M: the record's `hold` lines over the steadiest frames (+0.45 to +0.90 s after the key), at least 10 |
| the seat by the photos, the fingers and thumb closed onto the body, the contact table | tools\grenadefit.cpp (not built: rocketfit's JointPose way, knifegrip's --rows way) |
| the ring on the index (kRingOnIndex), the left's mirror (Z1 or Z2) | the fitter's ring check |
| the projectile's world-draw fingerprint | step M's `world` lines (draws near the copy from the out on) |
| the lead | the handover line's distance over several throws |
| visual and deploy's defaults, the start rule | steps D and DT |
| Layer 2's pieces (the shaders' checksums, the layout, the textures, the states, the material constants) | the record (not built) |

Evidence so far (build\survey\s2_1202\scratch_p4\gthrow_A_111143_clean.txt and gthrow_B1_111211.txt, the probe's `Grenade hold:` lines four times a
second through two throws): the game's right palm's middle at (9.5 -3.7 -1.8) cm and, a quarter of a second later, (10.2 -3.2 -1.7) cm in the M67's
frame (its bone 0), the same numbers in both throws (the game's throw animation repeats exactly): the mesh's origin 10.3 to 10.8 cm from the palm's
middle. The M67's axes were logged on the game's right wrist, not on the palm (bone 32) that H is taken on, and its y axis turns 43 degrees on the wrist
between those two samples while the palm's middle moves 9 mm on it: H's turn waits for step M's frame-paired lines on the palm. Its bone 1 (the pin and
ring) is 37 to 38 cm from bone 0 in those two samples (pulled away from the body: by the look of it, in the game's other hand), its bone 2 garbage
(metres away, a different place each time): nothing but bones 0 and 1 is drawn.

## The runbook (nobody in the headset; never main's build\; "standin 0" before handing over)

1. **Step 0** (the game not running, into the worktree's build only): the three gamesounds dumps above. Read the mesh for kMesh.
2. **Setup**: weapon.txt `standin 1 10`, `forceheadless 1`, `grenadeprobe 3`; grenades.txt `grenades 1`, `steer 1`, `strength 4`, `log 1`. Uprising's
   save up_OutsideBazaar_2026-12-02 by LOAD LAST CHECKPOINT (Swordbreaker's van for walls).
3. **M**: `grenadethrow 0 50 14` (a dud, the game's delays): build\m67\record.txt gets the hold frames (`hold` lines: any throw the game draws its
   M67 in records them). Then `grenadehand 0 8 -5` (a dud, the game's delays, from the stand-in's right hand): its copy flies unseen and the world's
   draws within 3 m of it are recorded (`world` lines: only a throw with a copy watches the world, so never by `grenadethrow`), with the `handover`
   line at its hiding. Fill kHoldRel's turn from the hold lines, m67rows.h's fingerprint (kPrintMeasured, kProjectile) from the world lines (the
   draws that follow the copy's path from the out on).
4. **D**: `grenadethrow 0 50 14 zero from 0.4 0 0.5`, three ways: as it is, `visual`, `visual nocamera` (grenadeprobe's look finds the grenade's
   flight in the game's memory): the start honoured when its first place is within 2 cm of the written start. Set kVisualCopy, kStartRule. Once the
   fingerprint is in, `grenadehand 0 8 -5 zero` gives the handover line ("the game's grenade X cm from ours at its first drawn frame") over several
   throws: kLead from it.
5. **DT**: `deploy0` against without, 3 throws each: the key-to-out times. Set kDeployZero.
6. The fitter (to build) on both meshes and the record; fill grenaderows.h (kOwed true row by row), rebuild; q1's HoldReady then turns the drawing on.
   The fingers are fitted on the left glove as it's drawn by default: at width 1 with the fingers whole (leftlike.h; PoseJoints at 1 with its slim 1,
   or after `handpose::Tune("slim", &one, 1)`), never at the old 1.15 and 0.88 (hands.cpp poses kHandLeft at LeftWidth() through onSkin, and for the
   right hand at the right glove's own width and slim, 1 1 by default: grenadetest q4, l6).
7. **Pictures** (burstnow 16 10, never 16 5; frame-by-frame film for every transition; tools\disparity.ps1 on every pair): H1 `grenadehold left 3` on
   the first take of a fresh launch (expected: nothing till the game's first throw, Layer 2 not built), H2 `grenadehold right 3`, H3 the pin (take,
   hook, pull, the ring on the finger, gone), H4 `grenadehand 0 8 -5 zero` from the let-go through the out, H5 a throw at a wall from 1 m, H6
   `grenadehand 0 0 0 zero` (a drop), H7 the same with `nokey`, H8 the cost held against none. Side by side with the game's own hold (throwview game,
   +0.6 s) and the owner's four photos.

## What the owner tries in the headset (once the pictures pass)

From the first take after the game's first throw: the M67 in the hand that took it, wrapped as in his photos, the spoon under the hand, the ring
towards the other hand; the other trigger hooks and pulls the ring; the grenade leaves the hand the moment he lets go, the game's grenade taking over
with no jump and no second grenade; a drop at the feet, a throw at a near wall; the right hand takes and throws; whether strength 4 feels right.

## Per-frame cost

Nothing with `grenades 0`, `show 0` or the hold owed (one flag read per first-person draw). Held: one or two host calls a pass and eye (4 to 8 draws of
2,355 triangles a frame), a save and restore each. Flying: two sweeps a frame at 72 Hz, the eye's and the path's (4-11 microseconds each on the
game's thread; three or four in a frame with more of the path to cover), one compare per world draw from the key till the out and 0.5 s, only with a
fingerprint known or `grenadeprobe 3` (a draw that would count also asks its bound constant buffers once, and the fingerprint's its places under a
lock). The kept M67: its mesh's copies on the card (about 1 MB).

## What isn't built, and why

- **Layer 2** (src\m67kit.*, the shaders' and textures' catches in src\shaders.cpp, a CreateInputLayout hook): everything it needs is in the record,
  and the record has never been taken. Without it the first take of each run shows nothing till the game draws its own M67 once.
- **tools\grenadefit.cpp**: it works on the M67's mesh dump, and step 0 needs the game not running (it was running all morning of 2026-12-09, the owner
  possibly in the headset). The hold's numbers in grenaderows.h are start values, never drawn from.
- **The loose ring** (loose.cpp `m67ring`): a round body in the casings' pool; the ring is gone when the finger lets go meanwhile.
- **The converge**: its math is in (a5) but the game's start rule (m67rows.h kStartRule) is owed; till step D says, ours is hidden at the out and the
  game's grenade starts where its rule puts it (a jump of the distance between, at worst the launch's pull-in).
- **The fingerprint**: none known; the copy is hidden at the game's count down and a frame (never a frame with neither, but a frame or two of the
  game's grenade's start may differ from ours).
- **The teeth's pin falling from the mouth**, the ring staying while the pin hand is lost: with the loose ring.

## What was learned building it

- The new offsets are the game's own: g1 found SpawnVisualAtWeaponBone at Shot +0xBE (FiringFunctionData +0xBE), CollisionSpeedMultiplier at
  GrenadeEntityData +0xC0, MinBounceSpeed at +0xCC, WeaponFiringData.PrimaryFire at +0x08 and DeployTime at +0x0C (21 of 21 with the earlier 16).
- `DrawState` is a Windows macro (DrawStateA/W): the latched state is `grenadedraw::Latched`.
- A palm's bone as drawn isn't a turn (the glove's widening): composing the hold onto it drew the grenade wider with the hand; Rigid takes the widening
  off first, keeping a mirrored bone mirrored. But only a widening along the bone's own axes about its origin: handpose's is across the hand about its
  middle, 1.24 m from the origin, and a finger's slimming about its knuckle, so with `leftlikeright 0` Rigid alone left the hold 83 mm and the ring 67
  mm off (the review of int-1209). HandBone (handpose::RigidBone) takes them off as they were put on; Rigid then only makes the turn exact.
- FirstWins kept a pass of 0 as 1 but compared it as 0: a second claim of the same pass won again. Both ways now take 0 as 1 (k2).
- GrenadeFirstPerson left the game's M67 out when no pass key could be made, with nothing drawn in its place: now that draw is ours.
- The eye's line answered along another way said nothing of the copy's line; the design's "last proven-clear distance" would have let a start go past
  a wall there (o5).
