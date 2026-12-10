# Grenades by hand

The owner, 2026-11-04: grenades held in either hand, the pin pulled by the other hand's finger in its ring ("with the trigger ... yanking it"),
thrown for real, "pristine". 2026-11-30: "we go with Dan and Dev's version". Built offline on 2026-12-02 (branch `lane-grenades-1202`); the same
day Uprising's probe measured the game's own throw on main, its timings went into the defaults and what's seen through the throw was built (branch
`lane-knifehand-1202`). Uprising's second session (2026-12-02 11:11-11:16, DLL 96ba2a3, nobody in the headset) ran the probe's steps A-F: its
answers, and what this branch (`lane-grenade3-1202`) changed by them, are "The second session's probe" below. **Nothing of grenades by hand has run
with a player yet, and all of it is off by default** (`build\grenades.txt`, below): with no file, every hand and key is as before.

Grenades by hand: the throw steers the game's own grenade from your hand's motion, after DanInDev's work (github.com/DanInDev), used with his
permission (MIT License). His method is rewritten in the mod's own code (no line of his copied): `src\grenade.h` says which parts are his and which
are the mod's own.

**The grenade in the hand and the instant throw** (the owner's first try, 2026-12-03: "I don't see it in my hand", "make it instantaneous") are in
docs\research\grenade-hand.md (branch `lane-grenadehand-1209`): the game's own M67 draw kept and drawn at the hand, a copy leaving the hand at the
let-go that the game's grenade takes over from. Its drawing waits for numbers only the game can give (that file's runbook); till then every throw
of the hands is as described here (the copy starts only from a grenade drawn in the hand; the test throw `grenadehand` flies it unseen).

## How it works

The game keeps everything of its grenade: the projectile, the 3.6 s fuse, the blast, the count, its sounds and the enemies' warnings. The mod
never makes a grenade of its own. At the let-go it presses the player's own key for "throw a grenade" (`ConceptThrowGrenade`, G by default), and
with `steer 1` it writes that one throw's start and speed into the grenade's own data just before the key and puts them back once the grenade is
out.

- **Take.** Squeeze the grip of an empty hand at the left chest: the place is holster.h's left-chest egg (its middle 8 cm left of, 18 cm below and
  12 cm in front of the neck point; 12 x 10 x 18 cm) grown by 3 cm all round (18 x 16 x 24 cm), and nearer it than the belly's magazine zone. Either
  hand takes; the other keeps whatever it holds (the gun stays in it). Only a fresh squeeze counts (a squeeze carried into the chest takes nothing),
  only while the game has a grenade (its count above 0), and not within 1 s of the last throw (the game's next is ready after 1.0 s).
- **The pin.** Bring the grenade to the other hand (its grip point within 12 cm of the grenade's middle) and pull that hand's trigger: the finger is
  in the ring (a short buzz). Keep the trigger pulled and pull the hands 5 cm further apart: the pin is out (the game's own pin sound). Let the
  trigger go first and the pin stays in. Within 17 cm of the grenade with its pin in, that hand's trigger is the ring's: it fires nothing, also when
  that hand holds the rifle by its pistol grip (the fire is held off until the trigger is let go, as for the pistol's slide). `teeth 1` adds
  a one-handed way from DanInDev's work (tried in his headset): hold the grenade at the mouth 0.15 s, then pull it 18 cm away (on by default since the owner asked for it on 2026-12-09: "a teeth pull like danindev's"; `teeth 0` turns it off).
- **Let go.** The pin in: the grenade goes back into the chest. The pin out: a **throw** if the hand moved at least 1.8 m/s in its fastest 80 ms of
  the last 150 ms before the fingers opened (hands slow as they open); slower, a **drop** at the hand (it goes off where it falls; only with
  `steer 1`: the game's own throw would send it full speed, so without steering a slow let-go puts it back). The hand's speed is the runtime's own
  sensed speed of the controller plus its spin times the grenade's 3.5 cm offset from the grip (a wrist flick counts); without sensors, the steps
  between its places.
- **Never thrown by accident.** The holding hand not seen for 0.25 s: back in the chest. Its grip opening while it isn't seen: with `steer 1` a hand
  last seen within 50 ms counts as seen (a throw's speed can blur the cameras for a frame or two; its last seen place is the start), longer goes back;
  with `steer 0` any loss under 0.25 s counts (the game throws from its own eye: the hand's place isn't used). Free hands asleep, a scripted moment,
  the game's count at none, grenades turned off: back in the chest. A grip not read (the headset's session not in focus) is never a let-go. One throw
  at a time. No throw mid-way through the grenade launcher's shot or its own reload, nor in the gun's own reload (R held, and 2.5 s after): the key
  would switch the game to its grenade and cut them short, so the grenade goes back (the vest's rustle), as the holsters' draws wait for the same.
  The hands not stepping for 0.25 s and 3 frames (the headset's frames stopped, the mod's hands off): back; one long frame (a checkpoint's save) is
  never taken for it.
- **A hand lost a moment at the ring.** Controllers held together can lose their cameras' sight for a frame or more. The ring's claim on the other
  hand's trigger goes by the places last seen for 0.25 s, and while the ring is hooked it holds till the trigger is let go: a stray round never comes
  of a gap. A pull begun in a gap hooks; the pin comes out only by both places seen now.
- **The game's throw.** With `steer 0` (the default) it throws as it always does: from its eye, along its aim, at its own 18.25 m/s (its data's
  (0, 3, 18) m/s). In VR the game's aim is the gun's: the grenade then goes where the gun in the other hand points, not where the hand threw it.
  With `steer 1`: the start is toward the grenade's middle as the fingers opened, from the game's own eye (the eye the launchers' starts are
  measured from), never further out than the game's own throw starts (`start game`, the default: its data's InitialPosition's length, at most 0.8 m;
  the M67's is (0, 0, 0): the eye itself; no wall check exists yet) or than 0.8 m (`start hand`: the hand's own place, but a hand pushed through a
  wall the eye is near could start it on the wall's far side); the speed is the hand's times 1.5 (`strength`) over `ratio` (1.0: the second
  session's C1 found the game's real speed 101 % of the written), at
  most 18.25 m/s (`most`); both turned into the game's shot frame (x left, y up, z along its aim) by the very lines skin.cpp's ShotStart uses for the
  launchers (tools\grenadetest.cpp `l1` checks them word for word), never the room's axes. Until the grenade is out the copy flying on from the let-go
  (the game's own gravity) is written again each frame (`fly 1`): its speed the copy's own, its start pulled in to the same reach of the eye on the
  line to the copy (the copy itself flies on: 0.12 s after a 12 m/s throw it is 1.7 m out, which could be past a wall or under the floor), not past
  5 m. The game's SpawnDelay and hold-and-release Delay are written 0 for the throw (`delays zero`); ForceSpawnToCamera is left as the data has it
  (`camera game`). Everything goes back 0.3 s after the grenade is out (its count down; with `delays game`, at least the game's SpawnDelay and 0.1 s
  after), or 2.0 s after the key with no grenade out (the second session's came at 0.94-0.97 s, 0.30-0.33 s with both delays 0), counted from the
  key's release as if it were let go at its least, 0.16 s (`grenade::GiveUpAt`): the M67's fire logic is hold-and-release, so a key held longer
  (`keyfull 1` with a longer `key`) may hold its throw back as long, and the give-up moves on by as much (a key the game never takes, let go at its
  most, 0.30 s: 2.14 s); never while the key is down. Before every write
  the place is looked at again (still the grenade's FiringFunctionData, still holding what was last written). A slow let-go with the pin out is dropped only
  when the steered throw is really made (the data read and written): otherwise it goes back, never thrown at the game's full speed.
- **The rest of the hands meanwhile.** A hand holding a grenade is busy: the grasp, the holsters, the handguard, a front grip, a prompt's use, the
  use key's tap, the charging handle, the pouch (the seated magazine and the belly), a held gun's magazine, the grenade launcher's rounds, the
  shotgun's shells, the Stinger's flap and the rocket take nothing with its squeeze (not even a grip eased to between 0.35 and 0.4 and closed again,
  which they would take for a fresh squeeze while the grenade stays held), and a quick-time key never takes it (tools\grenadetest.cpp `l3` reads each
  module's line). While the game's grenade is its weapon for the throw (its switch), the hands, the holsters and the pickups are told the gun before
  it for up to 2.0 s (`hide`, counted from the key's release as `spawn` is: `grenade::HideFor`; the holsters' hide is set at the key for the key's
  longest, `grenade::HideMost`, 2.14 s with the default key; DanInDev's lesson: the gun hand had flickered; this game's switch lasts to +1.17 s and
  its gun is back at +1.22 s: the second session), and neither trigger fires.
- **What's seen through the game's throw** (`throwview game`, the default: the game's own throw arm and grenade at the view, head-locked, as on
  main). `throwview hands` only by its line, and only for a session's pictures till they pass (its pictures of 2026-12-02 failed: "The second
  session's probe" below): the game draws no gun from +0.35 s to +1.22 s of its throw (+0.58 s with both delays 0). From the key until the throw is
  over and the game draws the gun again (at most `hide`), the arms keep being drawn as the hands hold the gun they held as it began: the throwing hand
  empty at its controller, the other closed on the gun, a hand not seen folded away, no throw arm at the view; and the game's own grenade is left out
  of the first-person draws only while the mod did draw the arms so (this frame or the last). Where it can't (Dima's levels, a gun's hand it can't
  place, `launcher 0`), the game's throw stays whole, its grenade in its arm: never an empty game arm. The gun itself the game doesn't draw from about
  0.35 s to 1.22 s, so for that time the other hand holds nothing visible (hosting the gun in the hand is the next step). The gun in hand at the key
  stays the gun in hand for the hands through it: a held gun by `skin::HeldNow`'s latch, the SMAW by `skin::ThrowHoldsLauncher` (hands.cpp's
  `smawKept`: its grips, whose left glove is drawn, its left arm, its shape; its rockets and reload by what the game draws).

**Controls:** only the grip and trigger buttons of either controller: the same on the Steam Frame and the Quest 2 and 3. No new button, no D-pad.

**Sounds:** the game's own. `pin_m67` (the M67's own pin wave, its first take whole: 0.68 s, the pull's strike at 0.01-0.03 s) at the pin;
`take_m67` (its deploy wave's first 0.2 s, the hand's grab) at the take, else the mod's generic take; the vest's rustle (`stow`) when it goes back.
Both new clips are cut from the player's own game files by `gamesounds.exe` at the mod's next start (the launch's check makes any missing clip; both
cut here from this PC's game without a failure). Measured by their levels, not heard. The game's own throw plays its own throw sound.

## build\grenades.txt

Every line optional; no file: every default. Read again whole when it changes; refused words are said in the log.

| Word | Default | What |
| --- | --- | --- |
| `grenades 0/1` | 0 | grenades by hand on |
| `steer 0/1` | 0 | the game's throw steered from the hand (its data written and put back); 0: the game's own throw at the let-go |
| `delays zero/game` | zero | with steer: SpawnDelay and HoldAndRelease.Delay 0 for the throw |
| `camera game/off` | game | with steer: ForceSpawnToCamera as the data has it, or written off for the throw |
| `fly 1/0` | 1 | with steer: the flying copy written each frame until the grenade is out (its start within the launch's reach of the eye); 0: the let-go's once |
| `start game/hand` | game | with steer: the start toward the hand, no further out than the game's own throw starts (game: no wall check yet), or up to `startmost` (hand) |
| `throwspeed` | 1.8 | m/s: the slowest let-go that throws |
| `strength` | 1.5 | the hand's speed times this |
| `ratio` | 1.0 | the game's real speed over the written (the probe's step C: the second session's C1 101 %) |
| `most` | 18.25 | m/s, the cap |
| `chest` | 0.03 | m grown round the left chest's place |
| `pin` | 0.12 0.05 | m: the reach to the ring, the pull |
| `teeth 0/1` | 1 | the pin by the teeth |
| `mouth` | 0.10 0.15 0.18 | m to the mouth, s held there, m pulled away |
| `lookback` | 0.15 0.08 | s looked back, s window |
| `offset` | 0.035 | m from the grip point to the grenade's middle (the spin's lever) |
| `lost` | 0.25 | s a holding hand may go unseen (and the other hand's last seen place still counts for the ring's claim and a hook) |
| `letgo` | 2 | frames the grip under 0.35 makes a let-go |
| `ready` | 1.0 | s after a throw before the next take |
| `startmost` | 0.8 | m: the start's farthest from the eye (`start hand`; with `start game` the game's own start's, never past this) |
| `guard` | 5.0 | m: the flying copy no longer written past this |
| `spawn` | 2.0 | s from the key: no grenade out, the throw given up and its data put back (the second session's grenades were out at 0.94-0.97 s, 0.30-0.33 s with both delays 0; once out, its data keeps its whole stay whatever this says). Counted from the key's release as if it were let go at its least (a key held longer moves it on by as much; never while the key is down). A key the game never takes (let go at its most, 0.30 s) holds both triggers off 2.14 s |
| `key` | 0.16 0.30 | s the key is held at least (0.150-0.156 s by the clock: the second session's 11 throws, each thrown), at most (let go as soon as the game shows the throw) |
| `keyfull 0/1` | 0 | 1: the key held its most whatever the game shows (should the game lose a throw let go of early) |
| `restore` | 0.30 | s after the grenade is out before the data goes back; with `delays game` at least the game's SpawnDelay and 0.1 s |
| `hide` | 2.0 | s the game's switch to its grenade is kept from the hands and holsters (the second session's switch lasts to +1.17 s, the gun back at +1.22 s); also the longest the hands' view waits for the gun's return (`throwview hands`). Counted from the key's release as `spawn` is; the holsters' hide is set at the key for the key's longest (2.14 s with the default key) |
| `throwview game/hands` | game | through the game's throw: game, its throw arm at the view (head-locked, as on main); hands, the hands as they hold the gun, its own grenade and throw arm left out (for a session's pictures till they pass: the owner's file says `game`) |
| `buzz` | 1.0 | the pulses' strength |
| `log 0/1` | 0 | the held grenade's state once a second |
| `show 1/0` | 1 | the M67, its pin and ring drawn in the hand (once the hold is measured: grenade-hand.md); 0 as before |
| `first 1/0` | 1 | the run's first take drawn too (Layer 2: not built; the word is read) |
| `instant 1/0` | 1 with `steer 1` | the copy leaves the hand at the let-go (only from the grenade drawn in the hand: till the hold is measured, every throw as before), its state written a lead ahead each frame; refused with `steer 0` (said once); forces `throwview hands` for a throw whose copy is drawn (a throw with none: the game's throw arm and grenade as before) |
| `visual copy/game` | game | copy: the shot's SpawnVisualAtWeaponBone (+0xBE) written 0 at the key and put back (step D of grenade-hand.md decides the default) |
| `deploy 0/game` | game | 0: the firing data's DeployTime (+0x0C) written 0 at the key, only where its fingerprint is the M67's (step DT decides) |
| `walls 1/0` | 1 | the copy's two sweeps a frame (its path's bounces, the eye's clear line); 0: the start pulled in as before |
| `converge 1/0` | 1 | the copy slid onto the game's own path (read; not wired till the start rule is measured) |
| `ring 1/0` | 1 | the ring falls and lies (the loose ring isn't built: gone when the finger lets go either way) |
| `late` | 0.45 / 1.10 | s from the key with no grenade out before the copy is hidden (0.2-2; with both delays 0 / the game's) |
| `lead` | 1/72 | s the write leads the copy (-0.05-0.10; the record's once measured) |
| `lefthold mirror/inverted` | mirror | the left hand's M67 mirrored across its fuze-and-spoon plane or its equator |
| `grip photos/game` | photos | the fitted fingers (the owner's photos) or the game's own hand (read; the fitter isn't built) |

## The game's data (bf3.exe 1.6.0.0, from bf3_mem.exe's own reflection)

The player's M67 is found by its slot's row (`weapons/m67/m67`; the enemies' `m67_ai` is another block), its count at its firing state's +0xF4 and
+0xF8, its FiringFunctionData through the firing state's +0x94 and that one's +0x08 (at4shot.h's way; its vtable 021C2A68 checked). In it:
Shot.InitialPosition +0x60, InitialDirection +0x70, InitialSpeed +0x80, InheritWeaponSpeedAmount +0x90, ProjectileData +0x98, SpawnDelay +0xAC,
ForceSpawnToCamera +0xBD, ActiveForceSpawnToCamera +0xBF; FireLogic.HoldAndRelease at +0xC0: MaxHoldTime +0xC0, Min/MaxPowerModifier +0xC4/+0xC8,
PowerIncreasePerSecond +0xCC, Delay +0xD0. Its projectile's data: TimeToLive +0x78, DetonateOnTimeout +0x99; GrenadeEntityData.Gravity +0xC4.
For the grenade in the hand (grenade-hand.md): Shot.SpawnVisualAtWeaponBone +0xBE, GrenadeEntityData.CollisionSpeedMultiplier +0xC0 and
MinBounceSpeed +0xCC, WeaponFiringData.PrimaryFire +0x08 and DeployTime +0x0C. tools\grenadetest.cpp `g1` reads every one back from
build\bf3_mem.exe (21 of 21).

## The game's own throw, measured (Uprising's second session, 2026-12-02)

From `build\handover\SESSION2_2026-12-02.md` part 4 B (11:11-11:16, DLL 96ba2a3, the Parking Lot's second marker, the AKS-74u held by the mod's
stand-in, nobody in the headset): 11 throws by `grenadethrow`, `grenadehand` and the hands' own key (the mod's own grenade key held 0.150-0.156 s by
the clock), every one thrown; the game's weapon, its count and the gun's draws read each frame; the lines in `build\survey\s2_1202\scratch_p4\gthrow_*.txt`.
Times from the key going down, by the clock. They are `src\grenade.h`'s `probe::` row, and tools\grenadetest.cpp d10-d16 and e2-e3 replay them.

| When | the game's delays (SpawnDelay 0.170 s, HoldAndRelease.Delay 0.500 s: A, B1, F1, F2) | both written 0 (B2, C1, C2, C2b, D1, D2, E) |
| --- | --- | --- |
| the M67 the game's weapon | +0.041-0.069 s | +0.039-0.067 s |
| its first-person draws (7065 from 0, its depth 7065 from 7065, 60 bones) | from about +0.3 s, in the game's own throw arm at the view | the same |
| the gun last drawn | +0.315-0.345 s | +0.316-0.345 s |
| **its count down** (the grenade out) | **+0.942-0.971 s** (the driver's clock 0.958-0.997 s) | **+0.303-0.330 s** (the driver's 0.319-0.347 s) |
| the gun the game's weapon again | +1.136-1.167 s | +0.510-0.538 s |
| the gun drawn again | +1.193-1.222 s | +0.553-0.582 s |
| the next grenade readied | about +1.87 s (the first run's, below; not measured again) | not measured |

The 0.63 s between the two counts is the two delays (0.67 s). The game's raise after the throw is the same either way: its weapon the gun's again
0.19-0.21 s after the count goes down, the gun drawn 0.24-0.25 s after. The driver's own clock (each frame's step, at most 0.1 s) runs a frame
ahead of the key for a test throw (its first step counts the key's own frame): the `Grenade: out` lines say 0.016 s more than the clock.

**The first run's 2.40 s (07:14, main f7c8188, `build\logs\bf3vr_1202_bazaar_rift.log`) was its picture burst, not the game.** That probe wrote
`burstnow 16 5` (16 pictures 5 frames apart, from 0.125 s before the key: the burst's textures ready at 07:14:16.685, the key at 16.81) and tapped G
0.16 s. Its 16th picture was taken 0.917 s after the key; then the 16 pictures were written, and the writes held the game's frames still: the
pictures' file times run 17.782 to 19.202 s (about 90 ms each), the log has no frame's line between 17.690 and 19.202, and its next second says
`Hands: draws placed for the left eye 0` and `Aim: 30 head moves written in the last second`. The grenade came out on the first frames after:
0.917 + 1.47 s still + a frame = 2.401 s (its log: +2.402 s), the game's own time from the key 0.93-0.97 s, as this session's. Its switch back
(+2.586 s), the gun's return (+2.61 s) and the next grenade (+3.34 s) are 1.47 s late alike: 1.12, 1.14 and 1.87 s of the game's time. Its "+0.72 s
the gun last drawn" was the mod's own line at +0.72 s (`Arms: the game's own left hand on the AKS-74u no more: its arm gone with it`: the mod's 30
frames of "in hand" after the gun's last draw, `kGoneFrames`); its burst's pictures show the gun last in picture 6 (+0.29 s). d15 replays it.
**So in a session with a burst and a throw, the burst's capture must outlast the throw** (16 pictures 10 frames apart: 2.2 s, past the 1.3 s; 5
frames apart, 1.1 s, is not), or every time after its capture's end is the stall's too. The driver counts a stall as one 0.1 s step (never a give-up).

**What changed by the measured times** (this branch; both for `steer 0`, the game's own throw, and `steer 1`):

| Setting | Was | Now | Why |
| --- | --- | --- | --- |
| `spawn` (no grenade out: given up) | 3.5 s | **2.0 s**, counted from the key's release as if let go at 0.16 s (the settle below) | 3.5 s was the first run's 2.40 s and a second: the game's own out is 0.94-0.97 s (0.30-0.33 s with both delays 0); 2.0 s is a second past the slowest. A key the game never takes (a scripted moment) held both triggers off and the hands' view 3.6 s; now 2.14 s (its key let go at its most, 0.30 s: d4, d11). A 1.5 s key with `keyfull 1` and a throw that waits for its release: given up at 3.34 s, after its out at 2.31 s (d16) |
| `hide` (the switch kept from the hands and holsters, and the most the hands' view waits for the gun) | 3.0 s | **2.0 s**, counted as `spawn` (the holsters' set at the key for its longest: 2.14 s) | the switch lasts to +1.167 s and the gun is back at +1.222 s: 0.78 s of room. The hands' bridge of a switch (hands.cpp, `max(0.5 s, hide)` from its first frame with no gun: +0.71 s, ended by the throw's own end or `hide`) needs 0.51 s of it |
| the hands' view through the throw (`throwview hands`) | the throw's span (its data back) | **the throw's span, then on till the game draws the gun again, at most `hide`** (`grenade::ViewHeld`) | the session's throws had the gun back 0.05-0.10 s before their data went back: no frame of the game's own arms without a gun now if a return is slower (e3) |
| `throwview` | hands | **game** | the session's pictures 06-08 failed (below); the owner's file says `game` till a session's pictures pass |
| `key` (held at least, at most) | 0.16-0.30 s | 0.16-0.30 s (kept) | 0.150-0.156 s by the clock, every one of the 11 thrown; the game shows its grenade at +0.04-0.07 s, so the key goes up at its least |
| `restore` (the data's stay after the out) | 0.30 s | 0.30 s (kept) | with both delays 0 the grenade is made at its count down (C1's start, put back to the out, 0.19 m from the eye); with `delays game` at least SpawnDelay and 0.1 s (0.27 s: the 0.3 s) |
| `ready` (the next take after a throw) | 1.0 s | 1.0 s (kept) | from the throw's end (+1.27 s): the next take from +2.27 s, after the game's own at about +1.87 s (d10) |
| the bridge's frames (`Grenade: the throw over: N frames`) | about 190 expected | **91-93 with the game's delays, 45-47 with both 0** (e2) | the session's 91 (1.27 s at 72 a second): the doc's 190 was the first run's 2.4 s |

With both delays 0 (`steer 1`'s default) the grenade is out 0.30-0.33 s after the key: its flying copy is written each frame till then, at 14 m/s
about 4.6 m out (inside the 5 m `guard`), and the grenade appears at the start written last (with `start game`, the default: the eye, below) 0.3 s
after the hand let it go, flying as the copy flies then.

## What the player sees through the game's throw (built: `throwview hands`; the default `throwview game` till its pictures pass)

The game's throw arm draws at the view, head-locked, a second grenade in its hand, from about +0.3 s to the switch back at +1.17 s (+0.54 s with both
delays 0), while the real hand has already let go; the gun in the other hand isn't drawn by the game from +0.35 s to +1.22 s. Decided (behind
`grenades 1` and `throwview hands`): **the player sees their own two hands, the throwing one empty at its controller, the other as it holds the gun;
never the game's throw arm, never a second grenade.** Built in skin.cpp: from the frame the mod's throw goes to the game until the throw is over and
the game draws the gun again (at most `hide`), the arms' draws stay on the gun the hands held as it began (latched at its key: the rifle's learned
hold, or a launcher-pose gun's rig, a rig only with `launcher` on as the rig is drawn at all), as if it were still drawn. No game arm is left as the
game sends it meanwhile: a right hand whose controller isn't seen (the game's own right glove, `kRightGame`) and a left not seen are folded away, and
when the rig can't place a launcher-pose gun's hands (its hand not seen: the gun in no hand) `DrawArms` draws the seen hand at its controller and
folds the other. The M67's first-person draws (7065 from 0 and from 7065, the player's own palette, the first-person stencil) are left out only while
the mod did draw the arms' draw this frame or the last (`grenade::draws::LeaveOut`, the stamp `g_throwArmsFrame`: the gloves by the rig or
`DrawArms`, the bare arms on a gun's rig). So wherever the arms are the game's own (Dima's levels in Comrades, Night Shift and Kaffarov, arms the mod
has no table for; `launcher 0`; the bare arms each at its controller with the game's own pose), the game's throw stays whole, its grenade in its arm,
never an empty arm. What's still missing: the gun itself for those 0.9 s (the game doesn't draw it: the hand holds nothing visible), the grenade in
flight before the game makes it (at +0.97 s with its delays: `steer 0` can't help that). `throwview game`: the game's own throw arm, as on main.

**The second session's pictures (step F, the held gun, 11:15:30; `screenshots\s2_1202\p4_gren_F_hands_*.png`): 06-08 failed.** The burst
(`burstnow 16 10`, its textures ready 0.011 s before the key) took picture k about 0.139 k - 0.011 s after the key. 00-03 (to +0.41 s): the AKS-74u in
the hands. 04-05 (+0.54, +0.68 s): no gun drawn by the game, the hands as they held it (the left on its handguard's place, its arm to the shoulder;
the right on its grip's place): as the design wants. **06-08 (+0.82, +0.96, +1.10 s), alike in all three: a bare forearm with its glove and no upper
arm, and the right arm reaching on to the middle of the view from the lower right.** 09-15: the gun back. The log says when it turned:
`[11:15:31.416] Arms: the game's own left hand on the AKS-74u no more: its arm gone with it`, +0.71 s, and back at +1.21 s (`... its arm solved from
it, whole to the shoulder`). The cause: the mod keeps a gun "in hand" 30 frames after its last draw (`kGoneFrames`, skin.cpp), about +0.3 s and 30
frames (0.42 s) = +0.71 s; the hold over the throw (`g_throwHold`) kept the rig's arms drawn past that, but hands.cpp asks skin.cpp's `HeldNow` for the held gun each
frame, and `HeldNow` said none from then on. So hands.cpp (1) placed the gun by the launcher's own grip and raise instead of the AKS-74u's: its
grip at (-0.031 -0.080 0.193) of the gun's frame against (-0.026 -0.141 0.061), the gun's frame moved 14.5 cm (13.2 cm along its barrel, 6.1 cm up),
and every hand placed on it with it, the right glove 14.5 cm off its controller, its arm solved to it reaching on from the lower right; and (2) let go
of the game's left hand's solved arm (`launcherHeld` false): the left's sleeve and upper arm folded away, its bare forearm drawn whole on the moved
gun, with no upper arm. The first run on main f7c8188 shows the same turn at its +0.72 s (pictures 12-15 of its sheet: the arms gone, the game's
throw arm). Frames 04-05 were before it, 09 after the gun's return.

**Fixed on this branch (behind `throwview hands`, which is no longer the default):** at the hold's first frame skin.cpp latches the rig's gun as
hands.cpp has it then (`HeldNow`'s whole answer for a held gun; whether it is the launcher), and while the hold lasts `HeldNow` answers with it once
the game's own 30 frames are over (the same gun only: its kind unchanged), so hands.cpp keeps the gun on its own grip and raise and the game's left
hand's arm solved on it. The SMAW alike since the review (below): `skin::ThrowHoldsLauncher` keeps it the gun in hand for the hands (hands.cpp's
`smawKept`: its profile, `launcherHeld` and `launcherHands`, so whose left glove is drawn stays as it was at the key, the player's own at its
controller for a tracked left, the game's on its front grip with its whole arm for an untracked one; its grips, its shape, recoil's gun), while its
rockets, its rounds by hand and its reload go by what the game draws (`smawHeld`, `smawHands`), as before. (Only its left arm was kept at first: from
the same +0.71 s `launcherHands` went false, and a tracked left glove would have gone from its controller onto the SMAW's front grip till the SMAW
was drawn again.) The hold also lasts now till the game draws the gun again (`grenade::ViewHeld`, at most `hide`). tools\grenadetest.cpp e4 shows
the 14.5 cm and reads the latch in skin.cpp and hands.cpp; e6 the SMAW's; e2-e3 the hold's times. **Not proven in the game:** the next session's
step F (below) must show pictures 04-08 alike (09-10 the gun back in the same hands) for every gun and hand in it, passed by the judges too; until
then `throwview game` stays the default and the owner's grenades.txt says `throwview game`.

## The grenade in the hand: the options (the study of 2026-12-02)

Today the hand that takes a grenade closes on nothing. The game draws its M67 (7065 from 0, 60 bones, measured) only while the M67 is its weapon,
which with this method is the throw alone (from about +0.3 s of the key), never while the player holds one.

| Option | How | Safe now? |
| --- | --- | --- |
| A. Host the M67's draw | keep the M67's draws as the game makes them during a throw (as hosting keeps a lying gun's: `src\gunhost.h`, its draw state and palette), then draw that kept draw at the holding hand each frame while a grenade is held, its bones by the game's own hold of it (B's numbers) | no: needs the hold measured (B), hosting extended to an object held in a hand and drawn after another draw of each pass (today a hosted gun is drawn right after the game's own gun's draw, and with a grenade held the game draws the rifle: the hook point exists), and the first grenade of each level has no kept draw (none seen yet) |
| B. Measure the game's own hold of the M67 | while the game throws (grenadeprobe 1), its M67's frame on the game's right wrist, frame-paired as the knife's (the gloves' colour draw of the same frame), with its bones 1 and 2 (the pin, the spoon?) on it | **built**: `Grenade hold:` lines four times a second while the M67 is drawn with `grenadeprobe` on (skin.cpp `GrenadeFirstPerson`) |
| C. Make the M67 the game's weapon while held | press slot 6's key at the take, so the game draws the M67 in its own hand and the mod moves it to the player's hand (the knife's way) | no: the gun in the other hand would leave the game's hands (it isn't drawn, nor fires) while a grenade is held: against "the gun stays in the other hand", and the game's own fire of the M67 is its own throw |
| D. A stand-in shape of the mod's own | its own mesh and shaders into each eye | no: not the game's own model (the owner's rule), and nothing of it can be checked offline |
| E. Hide the second grenade | the M67's draws left out through the mod's throw | **built** (`throwview hands`) |

**Next (in order):** B's numbers: the second session logged `Grenade hold:` lines four times a second through its probe throws
(build\survey\s2_1202\scratch_p4\gthrow_A_111143_clean.txt, gthrow_B1_111211.txt: the M67's frame on the game's right wrist, its swing between
them), not read for a hold yet (not this branch's work); then A: keep the M67's draw at its first throw, draw it at the hand with B's hold behind its
own switch, the side-by-side pictures (the game's hand on the M67 at the view and ours) checked finger by finger before the owner sees it, as the
knife's.

**2026-12-09 (branch `lane-grenadehand-1209`, docs\research\grenade-hand.md):** A is built: the M67's draw kept as the game draws it and pinned for
the run (gunhost::KeepAsDrawn, Pin), drawn after the arms' own draw at the hand's bones (src\skin.cpp DrawGrenade), and B's record taken by
`grenadeprobe 3` (the hold frame-paired on the palm, into build\m67\record.txt). Nothing is drawn till the record's hold and the M67's mesh are
measured (src\grenaderows.h HoldReady): its runbook's steps 0, M, D, DT.

## What isn't built, and why

- **The grenade isn't drawn in the hand.** The hand closes as on any squeeze, with nothing in it: the options above (A is built and waits for B's
  numbers: grenade-hand.md).
- **Toss and catch: not built.** A grenade in the air has to be seen to be caught, and nothing can draw it yet (above); loose bodies (src\loose.h)
  are drawn only inside their own gun's draw. Once the M67's draw is kept, a round loose body (6.4 cm across, 0.4 kg) carries the toss until a throw
  is committed, with the design's rules (a catch within 15 cm by either hand; a live one's 0.30 s window): build\designs\star05_06_holsters_grenades.md
  part 2 D.
- **No wall ray.** Nothing checks for a wall between the eye and the hand: the game's ray cast the mod calls (src\ground.cpp) casts straight down
  only. So with `steer 1` the start is never further from the eye than the game's own throw starts (`start game`, the default), and the flying copy's
  start is held to the same reach. With `start hand` (up to 0.8 m) a hand pushed through a wall the eye is near could start the grenade on its far side.
  (The instant copy of grenade-hand.md sweeps the eye's line with the knife's cast, ground::Sweep, and writes a start further than that reach only
  where the line is proven clear past it, up to 10 m; with no answer, the same reach as here.)
- **No cooking** (the game's grenade never cooks), and the campaign has no other grenade than the M67.

## The second session's probe (2026-12-02 part 4 B) and this branch's answers

| Step | Asked | The session found | This branch |
| --- | --- | --- | --- |
| A | the game's own throw, Q1-Q2 | the throw arm plays; the M67 the game's weapon +0.069 to +1.167 s; no gun drawn +0.345 to +1.222 s | the timings: "The game's own throw, measured" |
| B | the delays, Q3 | out 0.958 s (B1) and 0.987 s (A) by the driver with the game's delays; 0.319-0.347 s with both 0 (7 throws) | `spawn` 2.0 s, `hide` 2.0 s; the first run's 2.40 s explained (its burst's 1.47 s stall) |
| C | steering, Q4 | C1 found: 101 % of the written speed, 0.1 degrees off its way; C2 (-30 degrees) never found | the look's cap and its copies fixed (below); steer 1's answer below |
| D | the start | never found (`64 places ... nothing moved`, twice) | the look fixed; the out's moment by the clock |
| E | the hand's own path | never found; the hand's path itself ran (`9.43 m/s ... 14.15 m/s asked, 14.15 written, from 0.42 m of the game's eye`, 24 frames of the copy written) | the look fixed |
| F | what's seen, `throwview hands` | the held gun: pictures 06-08 failed; the rifle's half not run | the cause found and fixed; `throwview game` the default till F passes |

**The look for the flight (C, D, E).** Every look but C1's read exactly 64 places: `kWatchMost = 64` in src\grenades.cpp took the first 64
references to the grenade's projectile data in the order of their addresses and stopped there, saying nothing; C1's had 29 in all and found the
grenade at EA88F614 (a high address: its place +396, +572 and +700 bytes hold its position). A second cause, likely the larger: each look's 24
frames of samples (copies of the memory round each place, the address in each) were freed unwiped, so every later look met those copies first (C2
came 14 s after C1: C1's 29 places x 24 frames = 696 copies). Now (src\grenadewalk.h, grenade.h's `watch`, src\grenades.cpp):
- **Two looks.** From the key (the memory as it is before the grenade is made) and from the out. A place there before with the memory round it
  unchanged (one number for its 1.5 KB) is no moving thing: left out. The rest are ranked by how near a thing in the memory round them lies to the
  game's eye at the out (the grenade left the eye 0.3 s or less before), the nearest 128 sampled (`kWatchMost`, was 64). A throw begun before
  `grenadeprobe 2` has the look from the out alone (the nearest 128 of all).
- **Every cap said:** a look's 16,384 places (`kScanMost`: `the look from the out reached its cap of 16384 places ... the memory past XXXXXXXX not
  looked at`), its 4 s (`stopped at its 4 s`), a region read too slowly (`left N regions part read`), the sampling's 128 (`the sampling's cap reached:
  N places new or changed, the nearest 128 sampled, the M farthest left out`).
- **No copies of its own:** the samples, the walk's own buffers and its thread's argument are wiped before they are let go; every thread's stack is
  left out (aimmemory.h's AddThreadStacks: a thread's locals hold the address for a moment). The samples' buffer (24 frames x up to 128 places x
  1.5 KB: 4.7 MB) is made on the look's thread, and as it's let go each word holding the address is wiped (`grenade::watch::WipeAddress`: one read
  of the buffer; SecureZeroMemory on this 32-bit build stores every byte one at a time, 1.5-2 ms of one frame) and the buffer freed (a vector's
  `= {}` kept its 4.7 MB for the DLL's life).
- **AMD-safe:** only committed read-write pages with no modifier are read (never write-combined or uncached), on the look's own thread at the
  lowest priority Windows gives (ScanThread), a 256 KB piece costing that thread more than 8,000,000 of its own cycles (plain RAM about 320,000;
  AMD's write-combined video memory about 160 million) leaves the rest of its region **with none of its own places taken** (they were kept at
  first, and the sampling read round them on the frame's thread), and a walk stops at 4 s. The sampling reads only the chosen places, 1.5 KB each,
  24 frames, **and only inside the region the walk found each in** (its window, `Hit::lo`/`hi`: never past a region's end into a neighbour that
  may be the card's memory).
- **The out's moment by the clock:** the middle of the frame its count was seen down in (`Grenade probe: out between +a and +b s after the key by the
  clock (taken as +c s; the driver's clock +d s)`); the samples are by the clock too. Before, the driver's clock (a frame ahead) put C1's start a
  frame late along its flight (0.015-0.029 s: 0.2-0.4 m at 14 m/s); now within half a frame (0.1 m).
- tools\grenadetest.cpp w1-w9: the rules; C2 replayed (300 places of the level's before the grenade's: the old first-64 rule misses it, the new one
  samples it first); the walk on the test's own memory (read-write pages found, write-combined and read-only ones never read, the walk's own buffers
  and stack never taken, each place's window inside its region, before and after, the cap, a slow piece's places never taken); the wipe word by
  word and the sampling's window; and src\grenades.cpp's look read from the source.

## Steer 1: what C1 answered, and what remains

C1 (`grenadethrow 30 50 14 zero`, 11:13:09): written 14.00 m/s at (5.36 11.91 5.03) in the world, from (-79.30 64.61 -69.42) (the shot frame's
(-0.15 -0.15 0.35): 0.41 m out from the eye); found falling at -10.25 m/s/s (the M67's -9.80), put back to the out: from (-79.66 64.51 -69.61) at
(5.37 11.99 5.03) = 14.07 m/s. **The direction and speed written are the throw's: 101 % of the written speed (ratio 1.0 stays), 0.1 degrees off its
way.** Its start: 0.19 m from the game's eye, 0.42 m from the written start. That is about what a start at the eye itself gives when put back to
an out taken a frame late (the driver's 0.319 s against the clock's count down between +0.290 and +0.304 s: 0.015-0.029 s, 0.2-0.4 m along its
flight at 14 m/s): **most likely the grenade starts at the game's camera and the written start is not used** (the M67's ForceSpawnToCamera 1, as its
data has it); D on the clock tells it for sure. With `start game` (the default) that is what steer 1 writes anyway: the M67's own start is (0, 0, 0),
its reach 0, so every steered throw's start is the eye.

What remains before `steer 1` goes to the owner:
1. **Other ways (C):** one direction found. A throw to the left and a slower one, found by the new look, each within 2 degrees of its way and 97-103
   % of its speed. Else `ratio` = their mean / 100. (C2's film, `screenshots\s2_1202\p4_gren_C2_left30_*.png`, can't tell which way it went: the
   Parking Lot's storm carries dark debris across every picture, a 6.4 cm grenade a few pixels among it; the look has to find it.)
2. **The start (D):** only for `start hand` (a start out at the hand: no wall check exists). With ForceSpawnToCamera on, the written start 0.4 m left
   should not move the found start; with `nocamera`, it should (then `camera off` with `start hand`).
3. **The hand's path (E):** the copy written each frame till the out (0.30-0.33 s with both delays 0: about 4.6 m out at 14 m/s, inside the 5 m
   guard) found as written last.
4. **Only the owner:** how it feels. The grenade appears at the eye 0.3 s after the hand let go (the game makes it no sooner), flying as the hand
   threw it from there; the hand's speed times 1.5 (`strength`), at most 18.25 m/s.

## What only the game can prove: the next session's runbook

One session on the monitor, nobody in the headset, a quiet PC (no builds), **this branch's DLL** (the installed one kept as `bf3vr.HHMM.dll`),
outdoors, nobody of the squad in front, god mode on. Two levels, so two launches:
- **Uprising** (`build\saves\up_OutsideBazaar_2026-12-02`): the AKS-74u, a held gun. Steps 1-5, and F's parts a-c.
- **Rock and a Hard Place** (`build\saves\rifle_rock_and_a_hard_place`; its kit, bf3-weapon-list.md: slot 0 the M416, 2 its M320, 5 the SMAW, 6 the
  grenades, 7 the knife): the rifle's own path (`... as they hold the rifle ...`) and the SMAW. F's parts d-f. Operation Swordbreaker has no rifle:
  its saves (`build\saves\sb_*`) hold the M4A1, a held gun, the same path as the AKS-74u (the second session's part 6).
- **Changing level is a relaunch with the save swapped in** (LOAD LAST CHECKPOINT reads only the save already in memory: the second session, part
  6): `build\bf3vr.log` copied to `build\logs\` first; the live save's 4 files backed up (`build\saves\<name>_<date>_<time>`, their SHA256 in a
  SHA256.txt); the level's copy put in their place; the game started as bf3-relaunch.md says (through Steam, PLAY CAMPAIGN, never CO-OP;
  tools\resume.ps1's RESUME CAMPAIGN); the EA app's cloud dialog as ea-cloud-local-data.md says for a test save. At the hand-over the owner's save
  goes back (the backup made before the first swap, its 4 hashes checked equal).
- **Before each level's first throw, read the key-down line's count** (`N grenades (r ready, s spare)`): none, and that level's throws can't be made
  (write it down; F's parts there wait).

Every test throw is a **dud** (its DetonateOnTimeout written 0 and put back 6 s after
the throw) unless its line says `live`; a dud that can't be made (the grenade's data not found) is no throw at all (`its dud couldn't be made`). Test
throws act only with the stand-in on and bf3 in front, once a read of weapon.txt with their line in it.

**Between throws:**
- Write the throw's line, then wait for `Grenade: the test's dud over` (about 7 s after the key), take the line out, then write the next.
- Each throw uses one of the kit's grenades. The key-down line says how many are left (`N grenades (r ready, s spare)`). When it says 1, or a line
  says `none left`, wait for the dud to be over, then LOAD LAST CHECKPOINT (the kit's grenades come back; the weapon.txt lines stay) and go on.
- tools\weaponkeep.ps1 never carries `grenadethrow` or `grenadehand` from one film to the next.
- **A picture burst with a throw:** its capture must outlast the throw (`burstnow 16 10`: 2.2 s; never `burstnow 16 5`, 1.1 s): the 16 pictures'
  writes hold the game still about 1.4 s after the capture, and every time after its end is the stall's too (the first run's 2.40 s).

1. **Ready.** Load the checkpoint (LOAD LAST CHECKPOINT). weapon.txt:
   ```
   standin 1 10
   forceheadless 1
   grenadeprobe 2
   ```
   (`standin 1 10`: the stand-in's look 10 degrees up, the game's aim with it; `forceheadless 1`: the hands' frame runs with nobody in the headset.)
   Put bf3 in front. No build\grenades.txt (grenades by hand off: the test throws need none).
2. **A, once on this DLL:** `grenadethrow game`. **Pass:** `Grenade probe: out between +a and +b s after the key by the clock` with b within
   0.93-1.00 s; no `Grenade: no grenade out ... after the key` line; the summary's switch back by +1.2 s and the gun back by +1.25 s. The look lines
   come too (the game's own throw: nothing written, so no `... written:` line).
   **Then the throws `spawn` and `hide` were not set from** (all 11 measured were standing): `grenadethrow game` crouched and again prone (X and Z
   by keyboard, as the second session's part 6 did; wait for `Stance: the game's pose: crouched` / `prone` first, then stand up again), once
   straight after a sprint (W with Left Shift held 2 s, the throw's line written as they're let go), once mid-switch (the game's key 6, the knife,
   as the second session's part 4 A pressed it; once it's in hand, key 1, and the throw's line written 0.2 s after key 1: the throw behind the gun's
   raise). **Pass:** every one's `out between +a and +b s` with b at most 1.5 s and its summary's switch back by +1.7 s. Else write the slowest
   down: `spawn` and `hide` become that time plus 0.5 s (both counted from the key's release as if let go at 0.16 s), a change of grenade.h's
   defaults, d10-d17 again.
3. **C: the direction.** `grenadethrow 30 50 14 zero`, then `grenadethrow -30 55 14 zero`, then `grenadethrow 0 35 10 zero`. Each: `Grenade probe:
   looking for the grenade ... from the key ..., and again once it's out`, `the look from the key: N places ...`, `the look from the out: M places
   ...; K of them there before with the memory round them unchanged ..., C new or changed, ...`, `sampling round S places ...`, then `the grenade
   (likely 1 of 3): ...` and `... written: ... the game's real speed N % of the written, its way D degrees off it; its real start X m from the written
   start (the written Y m from the game's eye, the real Z m)`. Any `reached its cap`, `stopped at its 4 s`, `left N regions part read` or `the
   sampling's cap reached` line: write it down with the throw (a cap reached is the first thing to read when a flight isn't found). **Pass:** all three
   found, D at most 2 degrees, N 97-103 %, Z under 0.2 m (the start at the camera; half a frame of the out's moment is 0.1 m at 14 m/s). Else
   `ratio` = the mean N / 100 into the owner's grenades.txt with `steer 1` later.
4. **D: the start.** `grenadethrow 0 50 14 zero from 0.4 0 0.5`, then `grenadethrow 0 50 14 zero from 0.4 0 0.5 nocamera`. **Read:** with the camera
   forced, Z under 0.2 m and X about Y (the written start not used); with `nocamera`, if X is under 0.2 m and Z about Y the start counts with the
   camera force off (then `camera off` with `start hand`); if Z is still under 0.2 m, it never counts (`start hand` is moot: leave `start game`).
5. **E: the hand's own path.** `grenadehand 0 8 -5 zero`. **Pass:** found; its `... written:` line (the copy's last written start and speed) D at
   most 2 degrees, N 97-103 %.
6. **F: what's seen through the throw.** build\grenades.txt **exactly** `grenades 1` and `throwview hands` (two lines: the default is `game` now);
   weapon.txt as in step 1 with `grenadeprobe 0`. Each throw a dud, the wait between them, `burstnow 16 10` in the same write (picture k about
   0.139 k s after the key). Every gun and every hand the owner can throw with, since each takes its own path through the hold:
   - **a. A held gun in the right hand, the left untracked** (Uprising, the AKS-74u; the stand-in's left: the game's own left hand on the gun, its
     arm solved): `grenadethrow game`; then with both delays 0, `grenadethrow 0 20 12 zero`.
   - **b. A held gun in the right hand, a tracked left** (Uprising; a film round's left hand counts as tracked): build\freehands.txt `test 1` (26 s;
     freetest.h: the right takes the pistol grip back at 23.0 s, arrived 23.12 s; the left lets go of the handguard at 24.0 s; the round ends at
     26.0 s): `grenadethrow game` written 24.1-24.2 s into the round (the throw is over by +1.27 s, before the round's end).
   - **c. A held gun in the LEFT hand, the right free** (Uprising, the same round, written first: the left has the pistol grip from 5.12 s, the right
     takes the handguard at 7.4 s): `grenadethrow game` written 5.2-5.3 s into the round. Then the dud's wait; b after it in the same round.
   - **d. The rifle** (Rock and a Hard Place, the M416, the stand-in's left): `grenadethrow game`.
   - **e. The SMAW in the right hand, the left untracked** (Rock and a Hard Place; the SMAW drawn by the game's key 4, `Free hands: awake (the
     launcher in hand)`): `grenadethrow game`. If the game won't throw with the SMAW in hand (`no grenade out ... after the key`, no count down),
     write that down: its path then needs nothing more, and the doc says so.
   - **f. The SMAW, a tracked left** (Rock and a Hard Place): freehands.txt `test 13` (the holsters' round, made for this kit; freetest.h: the right
     draws the SMAW behind the neck at 5.9 s, in its hand by 7.4 s; the left takes its front grip at 8.0 s and lets go at 9.0 s; the SMAW put away at
     10.74 s): `grenadethrow game` written at 9.1 s into the round (pictures 00-09 before the put-away), then freehands.txt `off`. A round that
     doesn't keep those times (the throw in the switch's frames) is no answer: write it down, f waits.
   - Each again with grenades.txt `throwview game`, to compare (the same picture numbers).
   - (A `Grenade: ... taken` line in a round is the round's hand squeezing at the left chest: write it down with its time.)

   **Pass**, for every set:
   - **The pictures:** 04-08 (+0.54 to +1.10 s) alike: no gun drawn by the game, each hand where and as it was in 00-01 (the gun in the hands
     before the game lowers it): the gun hand's glove at its controller's place on the grip; the other hand as it was (an untracked left on a held
     gun or the SMAW: the game's left hand on its handguard's or front grip's place, its arm whole to the shoulder; the stand-in's left with the
     rifle, d: where it was; a tracked left, b and f: the player's own glove at its controller, never on the gun; the free right, c: at its
     controller), never moved onto or off the gun; nothing floating, nothing from the lower right reaching past a hand, no arm stretched
     (arms-never-stretch.md); no game throw arm and no M67 at the view in any picture; the gun back in the same hands by picture 09-10 (+1.24 to
     +1.38 s; with both delays 0: 03-04 alike, the gun back by 05). Side by side with its `throwview game` picture (the game's arm at the view in
     its 07-08).
   - **Both eyes:** each picture's left and right eye (`_L`, `_R`) show the same hands and arms, each at its eye's own place (the arms are placed per
     eye: an arm in one eye and not the other, or elsewhere in it, is a failure).
   - **The judges:** an agent given only the pictures (03-10 of each `throwview hands` set, both eyes, each next to the matching `throwview game`
     picture) passes them through the view, contact and fingers lenses (vanilla-animation-first.md: a second check before the owner sees a hand).
     A judge's fail is F's fail, whatever the session read.
   - **The log:** `Grenade: through the game's own throw the hands are drawn as they hold the gun in hand (its rig) ...` (a-c, e-f) or `... as they
     hold the rifle ...` (d); **no `Arms: the game's own left hand on the <gun> no more` line between the key and the throw's end** (`AKS-74u`;
     `launcher` for the SMAW); then `Grenade: the throw over: N frames drawn on the gun the hands held, the game's own grenade left out of M draws`:
     N 90-93 with the game's delays, 45-47 with both 0, M above 0.

   A picture with a floating forearm, a glove off its controller, a glove gone onto the gun that was free at the key, or the game's throw arm is a
   failure: write which, and that gun's part stops (`throwview game` stays).
7. **Hand-over.** grenades.txt deleted (or `throwview game` in it if the owner is to try: never `hands` before F passed); freehands.txt deleted.
   Take `grenadeprobe`, `standin 1 10` and `forceheadless 1` out (`standin 0`, `forceheadless 0`: stand-in-kick.md). The owner's save back (its 4
   hashes equal to the backup made before the first swap). Every dud is put back 6 s after its throw (`Grenade: the test's dud over`); one the M67
   couldn't be found for then (a load under way) waits and is put back as soon as the M67's data is found naming it again (`... waits to be put
   back`), never written anywhere else.

**Only the owner can prove** (in the headset, after the session above): the take at the left chest with either hand, the pin by the other hand's
trigger, the throw by letting go mid-swing (seated: 1.8 m/s is enough), the drop and the put-back; `throwview hands` only once **every part of F
(a-f) passed, the judges' too** (a part that couldn't run keeps it `game`: there is no setting by gun; else his grenades.txt says `throwview game`);
`steer 1` only once C and E passed (how the throw feels: from the eye 0.3 s after the let-go, the hand's speed times 1.5). His grenades.txt:
`grenades 1`, `throwview game` (or `hands` after F), `steer 1` only after C and E.

## The settle after the knife-in-hand lane's review (2026-12-02)

Each finding judged by reading the code; each real one fixed (the knife's findings of the same review: `docs/research/knife.md` 4.7).

| Finding | Verdict | What changed | Rows |
|---|---|---|---|
| `throwview hands` left the game's M67 out while the game's own throw arm could still be drawn: the right controller lost mid-throw (its glove the game's, `kRightGame`, left as sent by `DrawArms`), a launcher-pose gun whose hand the rig couldn't place (`DrawLauncherRig` and `DrawArms` both declined), `launcher 0` (the rig latched though none is drawn); the check only read whether the gloves were seen | real for those three; not real for the hands going off mid-throw (`SetHands(nullptr)` turns `g_handsActive` off, and the M67's draw is never looked at then: the game's whole throw) | the M67 left out only while the mod drew the arms' draw this frame or the last (`grenade::draws::LeaveOut`, the stamp `g_throwArmsFrame` set by the rig, `DrawArms` and the bare arms on a rig); through the hold `DrawArms` folds the game's right glove and an unseen left and is let in for a rig it can't place; a rig latched only with `launcher` on | e1 (the rule; the stamp, the folds and the latch read from skin.cpp) |
| `throwview hands` is the default with `grenades 1`, but no step proved it in the game before the owner's try | real (a runbook gap) | the probe's step F, nobody in the headset: the rifle and a held gun, `burstnow 16 10` with each test throw, both views compared; the owner's try gets `throwview hands` only after F passes | (docs) |
| The probe's summary said "past 3 s" though its window is 4 s now | real (words) | it prints the window it watched (`kProbeSeconds`) | e1 |

## The settle after this branch's review (2026-12-02)

Each finding judged by reading the code (a failure shown, or it isn't real); each real one fixed. Everything below acts only with its switch:
`grenades 1` with `throwview hands` (the SMAW's hold), `grenadeprobe 2` (the look), a throw with the game (the give-up and the hide); with no
build\grenades.txt and no grenade words in weapon.txt the code behaves as main b01a563.

| Finding | Verdict | What changed | Rows |
|---|---|---|---|
| A throw with the SMAW in hand: only its left arm was kept (`ThrowHoldsLauncher` read in one line of hands.cpp), so 30 frames after its last draw (+0.71 s) `launcherHands` went false, and with it `t.launcherLeftFree`: a tracked left glove went from its controller onto the SMAW's front grip (the game's left hand there) till the SMAW was drawn again (+1.22 s); a left holding it by its pistol grip folded away | real (medium): `launcherHands` is `launcherHeld && LauncherHands()` and `launcherHeld` was `LauncherInHand() \|\| heldGun`, both false then; skin.cpp's `PlaceOnRig` takes `gameLeft` (`t.gun && t.rightOnPistol`) once `leftFree` is false | hands.cpp's `smawKept` (`LauncherInHand() \|\| ThrowHoldsLauncher()`): the SMAW the gun in hand for the hands through the hold, as `HeldNow` keeps a held gun (its profile `in.launcher`, `launcherHeld`, `launcherHands`, so whose left glove is drawn, its grips, its left arm, its collision shape, recoil's gun); its rockets, its rounds by hand and its reload by what the game draws (`smawHeld`, `smawHands`, unchanged); the one-line term reverted to main's | e6 (read from hands.cpp); F's parts e and f |
| The probe's samples: 4.7 MB (24 frames x 128 places x 1.5 KB) filled on the frame's thread, then wiped by SecureZeroMemory, which on this 32-bit build stores every byte one at a time (1.5-2 ms of one frame); `w.samples = {}` keeps the vector's 4.7 MB for the DLL's life | real (low): winnt.h's RtlSecureZeroMemory uses `__stosb` only for x64; `= {}` is the initializer-list assignment, which keeps capacity | the buffer made (NaN) on the look's thread; let go by `LetSamplesGo`: each word holding the address wiped by a volatile store (`grenade::watch::WipeAddress`: one read of the buffer), then freed (`std::vector<float>().swap`); the walks' places freed on the look's thread | w7, w8 |
| The give-up at 2.0 s counted from the key going down, though Parse takes `keyfull 1` with a key held up to 2.0 s: a 1.5 s key leaves 0.5 s, and if the game waits for the key's release (the M67's fire logic is hold-and-release, MaxHoldTime 9999 s) its out comes at about 2.3 s, after the give-up put the steered data back; `hide` alike | real for that setting (low), never for the defaults (the key up at 0.16 s) | `grenade::KeyLate` (the key held past `keyLeast`): the give-up `GiveUpAt` = `spawn` + it, never while the key is down; the bridge and the view's hold by `HideFor` = `hide` + it; the holsters' hide and the bridge's longest set at the key by `HideMost` = `hide` + (`keyMost` - `keyLeast`): 2.14 s with the default key (`hide 0`: none, whatever the key). A key the game never takes (let go at 0.30 s) is now given up at 2.14 s | d4, d11, d16, d17, e5 |
| A slow piece's own places were still taken (their 1.5 KB rounds read, then sampled 24 frames on the frame's thread) before the walk left its region; the sampling also read each round whole, past its region's end | real (low): Walk scanned the piece before `if (slow)`; StepWatch read `place - 0x200` for 1.5 KB unclipped (a neighbour within 0x400 bytes may be another allocation, a card's) | the slow check comes first: a slow piece leaves its region with none of its places taken; each place keeps its window inside its region (`Hit::lo`/`hi`, `Choice::lo`/`hi`) and the sampling reads only there (`grenade::watch::ReadWindow`, the rest NaN) | w4, w5, w7, w8, w9 |
| Runbook F's rifle half pointed at Operation Swordbreaker, whose saves hold the M4A1 (a held gun: the path part 4 filmed), so the rifle's own path would stay unfilmed | real (medium, docs) | the rifle in Rock and a Hard Place (`build\saves\rifle_rock_and_a_hard_place`: the M416), its relaunch with the save swapped in and the owner's put back, the count read before each level's first throw, the rifle's own pass line | (docs: the runbook) |
| The SMAW's path and a gun in the left hand were in no step, yet F's pass gave the owner `throwview hands` | real (medium, docs) | F's parts: a held gun with the left untracked (a) and tracked (b, freehands `test 1`), a held gun in the left hand (c), the rifle (d), the SMAW with the left untracked (e) and tracked (f, freehands `test 13`); the owner gets `throwview hands` only once every part passed | (docs: the runbook) |
| F was judged by the session alone: no independent judges, no check that both eyes agree | real (low, docs: the owner's rule of 2026-12-02) | F passes only with the judges' view, contact and fingers lenses on pictures 03-10 of each set, both eyes, beside the `throwview game` picture, by an agent given only the pictures; each picture's two eyes must show the same arms | (docs: the runbook) |
| `spawn` and `hide` were cut to 2.0 s from standing throws only | no failure shown (no throw measured past 2.0 s; the give-up now counts from the key's release), but a runbook gap (low) | step 2 measures a crouched, a prone, a post-sprint and a post-switch throw: b at most 1.5 s and the switch back by +1.7 s, else `spawn` and `hide` become the slowest plus 0.5 s | (docs: the runbook) |
| skin.cpp's per-throw log line and four comments still gave the first run's timings (no gun for "some 1.9 s", "+0.72 s to +2.6 s", the hold "till it's over") | real (low, words: the next session reads that line judging F) | the line says no gun is drawn from about +0.35 s to +1.22 s, held till it's drawn again; the comments say the same, and that the hold lasts till the gun's drawn again (at most `hide`) | (words) |
