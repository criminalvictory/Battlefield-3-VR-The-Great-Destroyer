# The stream view: the desktop window and OBS

The stream view (`src/streamview.cpp`, built 2026-11-01) is what the game's desktop window shows while the headset has the game, and so what OBS's
game capture records: the left eye's picture alone, its middle 85 degrees across (`[stereo] stream_fov`), drawn 16:9 (`stream_aspect`), never the two
eyes side by side in any release (Home switches it in the game; weapon.txt `streamview 0/1`). It is drawn over the window's back buffer after the
eyes' copy for the headset was made (`xr_runtime.cpp`, `streamview::Draw` after the frame is handed over), so it never changes what the headset shows.
How the window's camera follows the head is `[stereo] stream_steady` (weapon.txt `streamsteady`):

| Way | Word | What the window does |
|---|---|---|
| 1, every player's default | `streamsteady 1 0.5 3` | steadied with the horizon level: yaw and pitch smoothed (a 1-euro filter each), the head's tilt taken out |
| 0 | `streamsteady 0` | as the head moves: the eye's own camera, every shake and tilt in it |
| 2 (new, 2026-12-09) | `streamsteady 2 0.5 3` | smoothed, the head's tilt kept: the head's whole turn followed, its small shakes taken out (section 1) |

No other doc describes the stream view; `docs/research/films.md` section 4 has the film's picture in the window (`DrawFilm`).

## 1. The smoothed way, `streamsteady 2` (branch lane-streamsmooth-1209)

**Why.** The owner, 2026-12-09, in the headset, looking at his monitor: "when I tilt my head left to right, why don't I see that tilt in like the
mirrored stream?" The steadied way takes the tilt out on purpose. Given `streamsteady 0` (the log: `[06:55:00.123] Stream view: as the head moves`):
"Yeah, that's pretty cool. Is there any way you can also add like motion smoothing for the stream only? Because sometimes it looks a little jittery
with my motions." Way 2 is that: the tilt as in way 0, the steadiness of way 1.

**The filter** (`src/streamsmooth.h`, header only, free of Windows, OpenXR and the game; `streamview.cpp` Smoothed runs it). Its input is each
frame's `image`: the exact turn the left eye's picture was drawn with (the log's `Head poses: pictures drawn with the pose 1 frame old 72, ... it
changed 0 times`). The target is that turn with `streamtilt`'s tilt turned about the eye's own right (so a tilt rolls with the head, as in way 0; as
much of it as the window fits with, as way 0's Plain). Each frame the window's turn is slerped toward the target by `Alpha(cutoff, dt) = 1 / (1 + 1 /
(2 pi cutoff dt))`, the cutoff `still + speedUp * speed`: the 1-euro filter's rule on the whole turn at once (yaw, pitch and roll share one speed).
`still` and `speedUp` are way 1's numbers and shared with it (0.5 Hz, 3 Hz per radian a second). In a steady turn of w radians a second the window
trails by w / (2 pi (0.5 + 3 w)), never more than 1 / (6 pi) radians, 3.04 degrees:

| Turn | Trails by | As time |
|---|---|---|
| 30 degrees a second | 2.31 degrees | 77 ms |
| 60 | 2.62 | 44 ms |
| 90 | 2.75 | 31 ms |
| 180 | 2.89 | 16 ms |

**Two changes from way 1's OneEuro.** The speed is the eye's turn from the frame before as a vector about the room's axes, smoothed at 2 Hz as a
vector (a there-and-back spike cancels itself), and the cutoff takes the speed as it stood before this frame's turn. On the design's head model
(calibrated on the log's `Head rough` figures of 06:55-06:57) that keeps way 1's steadiness (0.16 px of turn jitter held still, 0.48 in 20-60 degree a
second turns; way 0: 0.30 and 2.06), follows deliberate turns closer (1.58 degrees behind on average against 1.94), and a single frame can no longer
open the filter for itself: a one-frame tracking hiccup of 7 degrees that comes back moves the window 0.29 degrees (way 1's rules: 1.30).

**The price, as it is** (the review's item 3): a jump that STAYS (the head's pose found again after a loss) opens the filter a frame late with the
whole jump still ahead, so the window glides after it over about a second. Measured by `streamsmoothtest` m5:

| A jump that stays | Way 2: the window's first three frames | Way 1's rules | Way 2 off after 0.5 s, 1 s |
|---|---|---|---|
| 7 degrees | 0.29, 1.87, 1.21 degrees | 1.30, 1.00, 0.78 | 0.189, 0.040 degrees |
| 12.8 degrees (past the owner's room: held to the edge) | 2.64, 4.08, 2.23 | 3.54, 2.42, 1.70 | 0.065, 0.014 |

**Cuts and recenters.** A jump past 0.35 radians (20 degrees, way 1's `kSnap`) from the last frame's target is gone to at once and the filter starts
afresh. A recenter starts it afresh on each of the next 4 frames with a pose (`kFresh`; the review's item 1): `Recenter()` runs at the frame's top and
its `Reset()` is used up by that frame, but the frame's picture was drawn with a pose a frame or more old (`drawnPoses`), so the recentered pose
reaches the window a frame later, and a recenter under 20 degrees (`Recentered (yaw 10 deg)`) would otherwise have glided in, the window 9.6 degrees
off for a quarter second (m5 shows both). A switch between the ways starts afresh too; reading weapon.txt again with the same way never does. A frame
without a pose draws the middle of the eye's picture as before and the next frame starts afresh.

**A cutscene's start and end** (the second review, of e869297). The game draws a cutscene without the head's turn; from its third picture in a row
`xr_runtime.cpp` hands each over level at the yaw the hand faced (`g_viewTurnYaw`: the headset keeps it still in the room), and with the head's turn
again from the first picture after. The turn the picture was drawn for jumps by the head's pitch, its roll and its yaw off the hand's while the
picture itself goes on, and under 20 degrees that glided: the scene shown off its middle as it began (12.3 degrees on its third picture for a head
pitched 10 and rolled 8, then 7.4 and 4.7, under 0.3 after a quarter of a second) and again as it ended; the owner's two logs of 2026-12-09 hold 13
such scenes (`Views: the game draws without the head's turn`), 26 lurches. Way 2 now starts afresh at a switch between a turn level about the room's
up alone (`streamsmooth::Level`: x and z exactly 0, as that hand-over makes it; a tracked head's turn never is) and any other, at the very frame the
turn switches (no pose comes later, unlike a recenter's), so the scene shows as the eye's own picture from its first frame to its last, as way 0 shows
it (m14; s9 on WARP: every frame of the eye's own view to within a level, where before the change 16 of 24 frames were off it and its middle 10.8
degrees off as the scene began). Way 1 does the same in yaw and pitch and is left as it was; `streamview::Reset()` at `xr_runtime.cpp`'s `Views:`
switch would cut it too, a change outside this lane for the merge to weigh. Camera cuts inside a scene don't move the turn, so they were already clean.

**Never past the eye's picture.** The window is drawn from the filter's turn when its four corners land on the eye's picture (`Fits`, moved from
`streamview.cpp` into the header as it was); otherwise from the turn pulled toward the eye's (12 halvings of the share of the way) only as far as it
must to stay on it, the filter carrying on from there. The eye's own turn always fits, so no black corner is ever drawn, and a frame's lag never grows
by more than the eye's own turn that frame. The window is as wide as way 1's (`sqrt(1 + 1 / shape^2)` in from the picture's edge, so any roll fits):
at the owner's picture (105.9 degrees square, the window 85) about 10.2 degrees of room in yaw and 24 in pitch; a 90-degree picture gets an
81.6-degree window with 3.9 degrees of yaw room. m6's 53 s of flicks (yaw up to 450 degrees a second, roll to 60 degrees) were held to the edge in 1-2
of 3,838 frames at the owner's picture, 217-537 at a 90-degree one, and never left the picture. Quaternions have no turning point looking straight
down (the belly, the pouch), unlike way 1's yaw and pitch.

**The frame interval** (`Pace`, way 2 only). `Paint` times itself by the CPU's clock (13.1-14.9 ms in calm seconds at 72 Hz) while the poses are
exactly 13.889 ms apart; fed that, the filter steps unevenly. Pace smooths the measured interval (each frame moves it 0.3 of the way to the measured
one), takes a missed frame (over 1.6 intervals) as it is, and after 8 missed frames in a row takes the measured one as the new interval (the review's
item 5: a 2 ms first sample, or three 5 ms ones, would otherwise have stopped it learning for good). m10: 0.45 ms of timing noise cut to 0.23 of it;
an even 60 degree a second turn's frame-to-frame roughness 0.044 degrees by the measured intervals, 0.009 paced. Way 1's timing is as it was.

**Numbers that aren't numbers** (the review's item 6). A pose that isn't finite or isn't near a unit turn (|q|^2 under 0.25), or a filter value or
matrix that isn't finite, draws the eye's own camera and starts afresh; a frame time or tilt that isn't a number is taken as 1/72 s or none.
`streamsteady 2 0.5 inf` made a NaN that `Fits` passes; `SetSteady` now leaves numbers that aren't finite as they were, for ways 1 and 2 alike.

**What it costs.** 0.85 microseconds of the CPU a frame (m13, over m6's frames); nothing on the graphics card: the same one draw as the other ways,
only its matrix differs. It reads nothing the game mapped for the graphics card.

### 1.1 Words, settings and the log

- **weapon.txt** `streamsteady 2 [still] [speedUp]`, through the existing word (`skin.cpp` passes its number as it is; before, `on != 0` would have
  turned 2 into 1). Logged at each read of the line: `Stream view: smoothed, the head's tilt kept` and `Stream view: smoothing held still 0.50 Hz,
  3.00 Hz faster per radian a second`. Ways 0 and 1 log their lines as before; any number but 0 and 2 is 1.
- **bf3vr.ini** `[stereo] stream_steady=2`, read once at the start through `streamsmooth::SteadyMode`: 0 and 2 as they are, any other number (1, 3,
  -1, 0.5, not a number) 1, exactly as the old `ReadBool` read it (text reads as 0, as before); an older DLL reads 2 as 1. The default text written
  into a new bf3vr.ini lists 1, 2 and 0; every player's default stays `stream_steady=1`. **Never write `stream_steady=2` into the owner's bf3vr.ini**:
  `tools\package.ps1` ships his ini to every player. His way 2 belongs in his weapon.txt, in place of his `streamsteady 0` line.
- **The window's line** when the stream view starts drawing: `... the left eye alone, 85 degrees across, drawn 1.78:1, smoothed, the head's tilt kept;
  Home switches it`.
- **Once a second** in way 2 while the headset gives frames: `Stream view, smoothed: turning N degrees a second; a frame's turn off the last's by X
  degrees on average, Y at the worst (the eye's own X', Y'); L degrees behind the eye on average, L' at the worst; held to the picture's edge in P of
  F frames[, started afresh S times]`. X is the window's jitter (the change between one frame's turn and the next's, 0 in any even turn); X' is the
  same of the eye's own turn, what way 0 would show, so one run gives the before and after. On a still head's shake X is under a tenth of X' (m11:
  0.075 of it); in the replay of section 3, turning 20 degrees a second or more, the design expects X at about a quarter of X' (at most a third), L
  at most 3.1 on average, L' under 10 and P 0 at the owner's picture. No script reads `Stream view` lines.

### 1.2 Tuning

`still` lower is steadier when the head is still; `speedUp` higher follows turns closer (the lag in a steady turn is never over 1 / (2 pi speedUp)
radians). The numbers are shared by ways 1 and 2 and kept until a line gives new ones (`streamsteady 1` or `2` without numbers keeps them; a game
start begins from 0.5 and 3, then reads weapon.txt's line). Turn jitter from the design's model:

| Word | Turn jitter | Lag in turns | |
|---|---|---|---|
| `streamsteady 2 0.5 3` | 0.48 px | at most 3.0 degrees | the default numbers |
| `streamsteady 2 0.5 5` | 0.60 px | at most 1.8 degrees | follows closer |
| `streamsteady 2 0.3 2` | 0.40 px | at most 4.6 degrees | steadier |
| `streamsteady 0`, `streamsteady 1` | | | the other ways |

## 2. What else makes the stream look jittery, and what smoothing can and can't fix

**Fixed by way 2:** the head's own shake and the head pose filter's frame-to-frame noise (its lead, `poseadapt`, passes that noise through about three
times over, plus its swings at starts and stops: way 2 brings turn jitter to about a quarter, 0.5 px against 2.1 in the design's model); tracking
hiccups that come back (cut to what the window needs to stay on the picture); the filter's own uneven timing (Pace); the tilt kept.

**Already right, nothing to change:** the picture's pose (named by draw, `changed 0 times`); the picture's age (the stream draws each frame's picture
with the pose that picture was drawn with).

**Not fixed by smoothing:**

- **The monitor's cadence.** The mod presents the window with sync interval 0 (`d3d11_hook.cpp`: `[window] vsync=0`, the default; the log's `Game's
  own Present: ... (sync interval 1)` is what the game asked for, not what is used). 72 pictures a second into the owner's 185 Hz monitor (Windows
  says 185, at 1920x1080): 41 of every 72 stay up 3 refreshes (16.2 ms), 31 stay up 2 (10.8 ms), an uneven judder in every steady pan (1.1, 1.7 and 2.9
  px rms at 40, 60 and 100 degrees a second in the design's model). After way 2 this is most of what is left. Nothing in this lane: `vsync=1` would
  hold the game up to 5.4 ms a frame and cost headset frames, and aiming the window for each refresh would be a guess on a card near its limit. The
  owner's own choices: the monitor at 144 Hz while streaming (exactly 2 refreshes a picture), G-SYNC for windowed programs if the monitor has it (it may
  not engage for a scaled window), OBS recordings at 72 or 36 fps.
- **OBS at 60 fps** drops 1 picture in 6.
- **Late frames** (28 in 120 s in the design's sample): each shows as a hold, then a double step.
- **Motion inside the picture:** scripted cameras, the walking bob, stick turns: the game's camera, not the head.
- **Judging it through the headset** (the review's item 4): looked at from inside the headset, through SteamVR's desktop view or the Frame's
  passthrough, the window passes through another capture, delay and reprojection that the stream view can't smooth. Judge it on an OBS recording made at
  72 fps, or on the monitor while someone else wears the headset.
- **The HUD** is in the eye's picture: in the window it slides by the lag in turns and keeps the small shakes the world loses (unlike way 1, it
  doesn't turn with a head roll, beyond the little the window trails one).
- **A wrong picture pose** would give a one-frame jolt in ways 1 and 2 (none seen in the log), and fine detail shimmers a little from the re-aiming,
  as in way 1.

## 3. Checks

**Offline** (branch lane-streamsmooth-1209, from the worktree's root): `streamsmoothtest` 39 checks m1-m14 (the way read from a number; a still head's
shake taken out and then the eye's own view; deliberate turns at 30-300 degrees a second and smooth ones; a roll followed; cuts, spikes, held jumps
and a recenter's frames; 53 s of flicks at the owner's picture and a 90-degree one, tilt 0 and 5; q and -q; frames of 2 and 100 ms; a scalar copy of
the rules; Pace; the once-a-second figures; numbers that aren't finite; the time; a cutscene's start and end), all pass. `streamviewtest` s7 (way 2
drawn on WARP, frames 14 ms apart by the clock: a head turning 90 degrees a second, nodding 25 and rolling 40, then ten 12-degree jumps and 1.1 s
still; every pixel of all 197 frames the left eye's, no black corner, none of the right eye's; the once-a-second line said, the jumps held to the edge
6-8 of 10), s8 (`SetSteady`'s lines for 2, 0, 1 and 7, numbers kept; the wiring in `skin.cpp`, `config.cpp` and `streamview.cpp`) and s9 (a
cutscene's pictures handed over as `xr_runtime.cpp` hands them, the owner's eye, a gradient for where each pixel was read: every frame the eye's own
view as the scene begins and ends, a nod of the head's own after it still smoothed), all pass. Every other test as on main (bodytest needs its points
file: `build\bodytest_points.bin`, or its path as the argument).

**In the game: not yet run.** With the merged DLL installed, the headset worn: replace only the `streamsteady` line of weapon.txt (find it by its
text; back weapon.txt up outside `build\`) with `streamsteady 2`, check `streamview 1` is there (a `streamview 0` is a film's word: ask whoever wrote
it), and look for the two lines of 1.1 and then the once-a-second line. A replay with `build\guntools\headshake.ps1 ... -Handover` only when the owner
says he is out of the headset (`Session state -> 4` is also a worn headset with its dashboard open). The owner's checks: tilt the head left and right,
the stream tilts with it, smoothly; slow turns without shake, quick looks followed within a moment, never a black corner; held still, the picture
still; a recenter cuts at once; a cutscene shows in its middle as it begins and ends, no lurch a moment in (the log's `Views: the game draws without
the head's turn` marks one); the HUD sliding a little in turns and a fine even judder in steady pans (the monitor) are expected.

## 4. The review's amendments

Applied: 1 (a recenter's next 4 posed frames afresh, m5), 2 (the run's steps above: the line found by its text, `streamview 1` checked, the backup out
of `build\`, the owner's word over the session state), 4 (section 2 and the owner's checks), 5 (Pace learns again after 8 missed frames, m10), 6
(m12), 7 (every function in the header `inline`), 8 (s7 waits 14 ms by the clock). Item 3 in part: its trade-off is stated (section 1) and m5 tests
the 7 and 12.8 degree held jumps with its worst-frame limits (2.0 and 4.3 degrees; 1.87 and 4.08 measured), but not "within 0.05 degrees after 0.5 s":
the 7-degree jump is 0.189 degrees off after 0.5 s in the code (m5) and 0.19 in a model of the same rules, so the limits are 0.25 after 0.5 s (0.1 for
12.8 degrees: 0.065) and 0.05 after 1 s (0.040 and 0.014).

The second review (of e869297), its one finding: way 2 didn't cut at a cutscene's start or end. Applied inside this lane as it suggested (section 1,
"A cutscene's start and end": `Smoothed` starts afresh at a switch between a level turn and any other, the last frame's kind kept in `Steadied`),
with one difference: started afresh on that frame alone, not on `kFresh` frames as a recenter is, since the switch is seen on the very pose that makes
it. Its other way, `streamview::Reset()` at `xr_runtime.cpp`'s `Views:` switch, is outside this lane and would change way 1 too: for the merge.

## 5. Left

- The README's stream section (README.md, the stream view's part), `tools\selftest.ps1`'s offline line for `streamsmoothtest`, and the
  `(sync interval 1)` wording of `d3d11_hook.cpp`'s line: for the main session at the merge or a release.
- `streamtilt nan` draws a matrix that isn't a number in ways 0 and 1 (as before this lane; way 2 takes it as no tilt).
- Pace for way 1 too: a later choice (way 1 is as it was).
- The monitor's cadence: the owner's settings (section 2).
