# The walk while the look isn't known, and the look found again after a scene

2026-12-03, lane-walkfix-1203. Offline only: **nothing here has been run in the game yet** (section 4 is the check).

## 1. The reports

- A player (release 0.1.18, a Meta Quest 3 through VDXR with Touch controllers, an RTX 4080, Semper Fidelis): "it launches into vr ok,
  but i can only move forward in the mission by turning sideways and using the joystick and pressing left to right ... only by standing
  sideways can i move". His log: the look angles found at 15:28:32 (by the pitch alone, 0 degrees off), the climb-out prompt at 15:30:26
  and the scripted scenes after it, `the look angles forgotten (a cutscene ...)` at 15:31:32, `the view steered with the mouse until the
  look angles are found (from the picture's turn)` at 15:31:34.955, then 1 min 45 s of searches whose candidates (two slot-shaped,
  0x40 apart) `kept the nudge, the camera didn't follow`, 31 lines `no look angles yet`, and at 15:33:19.881 `the look angles found again
  by the address that proved itself last, at once (0 degrees off the camera's yaw)`.
- The owner's log of the same stretch (`build/logs/bf3vr_1203owner_playthrough_0324.log`, SteamVR, the Steam Frame): forgotten at
  02:59:48.930 (the climb-out scene, the dangling QTE inside it), the scene over at 03:00:11.689, another 03:00:25.333 to 03:00:27.576,
  found again at 03:00:35.454; after the next scene (03:00:38.760 to 03:00:41.650) found again at 03:00:49.445.

## 2. The walk (fixed: `src/walkturn.h`, `tools/walkgaptest.cpp`)

The game walks along its own facing; the mod turns the stick by the head's angle from it (`input::SetMoveTurn`). With the look angles
written, the game faces the yaw written and the turn is the head's yaw less the hand's, exact. Without them the mod took the yaw it
*meant* the game to face: mouse aim's (the gun's line, which mouse aim steers the game's view toward) or the yaw the view holds out of the
game's camera. Where the game didn't face it, the walk was turned by the difference. In the player's gap the game's camera followed
nothing the mod did (no candidate's nudge, and by his walk not mouse aim either), so his walk went about 90 degrees off his head.

Now, while the look angles aren't written, the walk goes by the game's own facing: the weapon camera as the game wrote it
(`camera::GameWeaponAngles`, the camera the look angles build, fresh within 200 ms) against the picture's body, so the walk goes where
the head looks in the picture whatever the game did. Not readable, or no picture body yet: as before. With the look written
(`aim::LookWritten`, or a gun's seat): exactly as before, bit for bit (walkgaptest w4), so the owner's walk whenever the look is known
is untouched.

The log says which reference the walk goes by when it changes and the new one has held half a second (`Walk: the stick's walk goes
where the head looks by ...`), and while it goes by the game's facing, every 2 s at most, how far the old reference was off where 15
degrees or more for a second (`Walk: the game faces N degrees from the yaw mouse aim steers it to (it hasn't followed it for a
second); the walk goes by the game's`): the next report shows it directly.

walkgaptest replays both gaps at 72 Hz: the player's (his game 90 degrees from mouse aim's yaw, not following it) with every frame's
walk within 3 degrees of the head's line (the old rule's mean 61, worst 122); the owner's (his game following mouse aim half the gap a
frame, his 96 and 68 degree stick turns, the recentre at 03:00:28.703), the game taking the walk a frame after the camera the turn was
made against: off by no more than that frame's turn of the camera, never further than the old rule.

## 3. The look found again after a scene (logged; no rule changed)

What the logs show:

- **The owner's second gap (03:00:41.65 to 49.45) is firing**: he fired the AKS-74u from 03:00:42.4 to 48.4 (7, 2, 8, 4, 7, 3 shots a
  second); a proof never runs while firing nor 300 ms after a shot (recoil moves the camera: `kProofAfterFire`), and the look was
  found at once 1 s after his last burst.
- **The owner's first (03:00:27.58 to 35.45)**: the game turning its own camera 19 degrees as the scene handed over, his stick turns
  (+96 and +68 degrees, 03:00:28.7 to 30.6: the stick's turn is sent even while a proof holds mouse aim, so each try was "the camera
  moving"), the recentre at 28.703; 30.7 to 35.0 isn't told by the log (no per-try answer was ever logged).
- **The player's 1 min 45 s**: the two slot-shaped candidates at the camera's exact angles kept their nudge and the camera didn't
  follow them, every 3 s; by the code each of those searches also tried his known address first and then the reach (16 MB about every
  look proved in the launch, his known address among them), and nothing proved itself; then the known address did, at once. A proof can only pass while the game builds its camera from the address
  nudged: during his gap the game's camera was built from none of them (and, by his walk, didn't take mouse aim's turns either), so
  every rule would have refused, as it must. What kept the game's camera off its look there (the train's roof after the climb-out on
  his setup) the log can't tell.

So nothing in the logs shows a proof refusing the real address while it was readable. The tries weren't too few: after the first 15 s
of tries every 400 ms, every search (every 2 to 3 s) tries the proven addresses first, so his was tried some 35 times, and it passed
at the first try after the game took it again. Loosening a proof (accepting a pitch off the camera's, a partial follow, the yaw nudged
the other way) would risk aiming off the gun's line, and a look "found" while the game isn't taking it (a limit on its turn, its own
scripted facing) would put the walk back on the yaw written, which the game wouldn't face: the walk by the game's own facing
(section 2) is the right one until the game takes the look again. So no rule was changed (walkgaptest w7 checks they're as they
were). What changed: each address tried again after a loss (the ones that proved themselves for this soldier, the last route's) now
logs its answers every 3 s and at its proof, counted from that loss on (`Aim: the proven E730234C tried again N times in 3.0 s:
proved 0, kept the nudge 0, the camera moving or firing 7, ... the last: ...`), so the next gap says exactly why.

## 4. The in-game check (nobody in the headset; no weapon.txt line needed)

Semper Fidelis from **REPLAY MISSIONS** (or the TrainrideRoof save), the hand-over weapon.txt, the stand-in turning the body
(`standin 1 0 0`, `turnby` as in sf-train-walkthrough) and the head sweeping (headtest), the right grip for the QTE taps.

1. **Before the climb-out** (the look found, inside the car): `Walk: ... by the look angles written` once; walk forward with the head
   turned 40 degrees left and right: the soldier walks where the head looks, as before (the owner's walk unchanged).
2. **The climb-out** (`PRESS [E] CLIMB OUT`, the dangling QTE, the scene's end): after `the view steered with the mouse until the look
   angles are found`, `Walk: ... by the game's own facing (its weapon camera ...)` within a frame.
3. **Walk forward right after it** (the roof, before `found again`): push the stick forward with the head straight ahead, then 45
   degrees left, then 45 right, 3 s each: the picture's ground moves straight toward where the head looks each time (pictures every
   0.5 s, the soldier's place from the log's camera lines rising along the head's line); a `Walk: the game faces N degrees ...` line
   only if the game didn't follow mouse aim (the player's case), and the walk still where the head looks.
4. **The gap's length**: from the scene's end to `found again`, with the per-try lines (`Aim: the proven ... tried again`) every 3 s:
   their counts say why (the camera moving, firing, kept the nudge, its pitch not on the camera's). Note it with the time.
5. **After the find**: `Walk: ... by the look angles written` again; step 1's walk again.

Any failure: the lines and pictures go into this section; the old walk is one line in `src/xr_runtime.cpp` (`walk.haveGame = false`).
