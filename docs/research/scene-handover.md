# Your hands back the moment a scripted moment ends (2026-12-03)

## What the owner saw

After playing Semper Fidelis and Operation Swordbreaker in the headset (2026-12-03, 02:57 to 03:24, main d55fa58; his log
`build/logs/bf3vr_1203owner_playthrough_0324.log`): "Like defusing the bomb, right? You see like the gun, like your gun slowly lift up ... if there's
a way that's not shown and it immediately just shows your free arms with the gun, that would be a lot better than seeing like the scripted hands
after the animation's finished". A minute later: "make sure that doesn't happen for any of the animations ... I want it to be snappy, like as quick
as a snap. Like once the whatever animation you're going through is over, like I want my arms back immediately."

His log says what he saw. After every one of 15 scene ends (the train's carriages, the defuse, the breach, the fights, the level starts),
`Bare hands: allowed` came 503 to 529 ms after `Views: the game draws from its scripted camera no more`. For that half second the mod drew
the game's own arms (Semper Fidelis and Swordbreaker are bare-armed levels), and the game was raising the gun it had lowered for its scene
(`Hands: the game raises the M4A1 after its scene ...` in the scene's first picture without its camera, at 03:00:11, 03:00:27, 03:00:41,
03:06:18, 03:20:33 and 03:21:41). That is the "scripted hands, then the gun lifting". After each of two scripted turns (03:15:27, 03:16:11) the
gate waited 1.5 s for the game to leave the look alone, then 3.0 s more: 4.5 s of the game's arms each time.

## Every place the game's arms hand back to your hands

| Hand-over | What did it before | Now (weapon.txt `scenesnap 1`, the default) |
|---|---|---|
| A scene's end (the scripted camera gone: the train's scenes, a defuse, a breach, doors, climbs, a kit or the AT4 given by a prompt, the stab, a fight's scene, a knock-down and its get-up, the earthquake's fall, the climb out of a seat), bare-armed levels | `src/aimrules.h` CalmStep: the bare arms, the bare pistol and the sleeves (`src/skin.cpp` DrawBareArms, DrawBarePistol, DrawBareSleeves) waited 500 ms: 36 to 38 pictures of the game's arms raising its gun | The gate opens in the frame the scene's end is known: the next picture is your own arms on the gun |
| The same, gloved levels with no gun (the knife up, carried gear) | Empty hands (`src/emptyhands.h`) go by the same gate: 500 ms | Your own hands two pictures after the end (the hands' frame reads the scene's flag a frame late) |
| The same, gloved levels with a gun | The gloves (`DrawArms`, `DrawLauncherRig`) have no scene gate: back the frame the game draws the gun again | Unchanged |
| A scripted turn (the game turning the look itself with no scene camera: a fight's turns, false ones like a weapon switch's) | 1.5 s of the game leaving the look alone (`src/aim.cpp`), then 3 s more: 4.5 s | Back the frame the aim's 1.5 s of quiet ends. A fist fight (`input::QteFightLive`) still keeps its 3 s between turns, so its arms don't flicker in its gaps |
| The game's raise of a held gun after a scene | `src/gameleft.h` FollowMove: not followed (the left glove yours, the gun at your hand, its parts not moved by the raise) since 2026-12-02 | Unchanged; now your arms are drawn on it from the first picture. The game's own raise still runs underneath for its own state (about 0.5 s): the game may not fire the gun till it ends, which is the game's rule, kept |
| The knife in your hand (`src/knifehand.h`) | Its gate reads the scene's flag only: back two pictures after the end | Unchanged |
| A gun's seat (`src/mountseat.cpp`) | The game's gunner arms while seated (per eye, approved); your hands back the frame the seat ends; its climb-out is a scene (first row) | Unchanged |
| The van's knock-back (main's `src/vanknockrun.cpp`, behind `vanknock 1`, off by default) | Its own fixed 4.5 s window: the game's throw and get-up are 4.0 s, so up to 0.5 s of the game's arms after it | Not on this branch: a follow-up on main (end its window with the game's own animation) |

What is left, said plainly:

- **One picture**: the scene's first picture without its camera is drawn before its Present tells the mod the scene is over (the scene's flag is
  worked out as each picture is handed to the headset). The gate opens for the next one: at 72 pictures a second, 14 ms.
- **One picture more to confirm the end** (settled 2026-12-03): the scene's flag drops on a single picture without the scene's own evidence, so a
  camera cut inside a scene would have shown your arms for the 3 pictures the flag takes to come back. The snap now waits for 2 pictures in a row
  without that evidence: every real end costs 14 ms more, a one-picture cut never opens the gate (`build/scenesnaptest.exe` r10).
- **A fist fight still live at a scene's end**: the snap waits for the fight (`input::QteFightLive`) to be over, then opens that frame, or by the old
  0.5 s, whichever is first (r9: the owner's fight scene at 03:06:18.893, its triggers read till 19.271). Before this the snap would have drawn your
  arms 378 ms into a live fight.
- **Empty hands and the knife in the hand**: one picture more (their gate is in the hands' own frame, which reads the flag a frame late).
- **A fist fight's flag** (`input::QteFightLive`) lasts up to 6 s past its last prompt while the fight's triggers are read, and empty hands and the
  knife in the hand wait for it. In the owner's runs the fights' triggers were gone at their scenes' ends (03:06:19.271, 03:21:41.758) and the
  rat fight's last prompt was 8.5 s before its scene ended, so nothing waited.
- **A gun given by a scene whose palms aren't measured** (the opt-in rows: the Javelin, the standalone M320, the M98B) is drawn on a stand-in grip
  with the game's own hands on it till the game's hands have rested on it a second (`src/heldpalms.h`), as anywhere else.

`scenesnap 0` on a line of `build/weapon.txt` brings back the old hand-over (0.5 s after a scene, 3 s after a scripted turn).

## The checks

- Offline, frame by frame: `build/scenesnaptest.exe` (tools/scenesnaptest.cpp). It replays the owner's 26.5 minutes: the old rule gives his 17
  `Bare hands: allowed` times within 23 ms; with the snap there are no pictures of the game's arms past the boundary at any of the 15 scene ends
  (555 pictures, 7.7 s before) or after the two turns (434 pictures, 6.0 s before); the gate is never open in a scene or a turn; a fist fight's
  gaps still hold; the breach's end is printed picture by picture (the arms, the left glove, the gun); empty hands come back one picture after
  the boundary (38 before); and the wiring in `src/xr_runtime.cpp`, `src/skin.cpp` and `src/hands.cpp` is read.
- In the game: `tools/scenesnapcheck.ps1`, run from the project folder while someone plays (the owner in the headset, or a run's own driver; it
  presses nothing and never starts or stops the game). It writes `sceneburst 10` first in `build/weapon.txt` (put back byte for byte after), and
  at each scene's end keeps both eyes' pictures of the first 10 frames (`build/eye_burst_N.bmp`, moved at once into
  `build/survey/scenesnap/run_<time>/scene_NN_<time>/` with `sheet.png`). It passes a scene when the gate opened within 40 ms of its end, the
  game's raise was not followed and all 10 pictures were kept, and prints how much each eye's arms-and-gun part changed between pictures.
  Play: Semper Fidelis's train (its carriages' scenes, the AKS-74u raised after each; the M1014 by the door) and Operation Swordbreaker's breach
  (the door kicked in, the M4A1 raised after it). Look at each sheet: picture 0 is the boundary; pictures 1 to 9 must show your own arms holding
  the gun where the controllers are, both eyes alike, nothing rising from below. `-Old` writes `scenesnap 0` for a run to compare. Don't use it
  with `vanknock 1 burst` (both take pictures through the same burst).
