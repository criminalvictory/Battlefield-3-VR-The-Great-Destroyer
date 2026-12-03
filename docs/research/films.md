# The game's films in the headset

Written 2026-12-02 from Uprising's run of that morning (`build\handover\UPRISING_RUN_2026-12-02.md`, its pictures in `screenshots\up1202`, its log
`build\logs\bf3vr_1202_meatmarket.log`), older logs in `build\logs`, the public dump of the game's data (`Levels/*`, `UI/Flow/*`) and the mod's code.
Built on branch `lane-uprisingfix-1202`, **off by default** (`filmscreen 1` on a line of its own in `build\weapon.txt` turns it on) until a session in the
game has proved it (section 6). Nothing here was run in the game yet.

## 1. What a VR player saw

Every mission opens with a film (the interrogations, half a minute to over three minutes). The game draws it over its whole window, 16:9 with black
bars at the sides in the window's 2:1 picture (`p2_r2_film_20s.png`, taken with the stream view off), the level not drawn at all meanwhile, the film's
sound from the game.

The headset is handed that window as the two eyes side by side. So **each eye got a different half of the film**: the left eye the left half (one bar
and 2,134 of the film's 4,267 columns), the right eye the right half, each spread across its eye's 106 degrees and moving with the head. Nobody can
watch that.

The run's log took it for something else ("the picture handed to the headset is the level behind it, the dim rubble"). That reading came from a
picture taken at the wrong moment:

- Two bursts of the headset's picture were taken: at 05:51:23 (during the film) and at 05:52:40 (during Solomon's scene, the rubble). Both write the
  same files (`build\eye_burst_0.bmp`, `_1.bmp`), so the second replaced the first.
- `p2_r2_film_headset_burst0.png` and `p2_r2_solomon_headset_burst0.png` were both made after 05:52:41 (05:53 and 05:54) and are the same file (SHA1
  `82379ec68ab3cf492e341b409708b4b06767d62f`): both are Solomon's rubble.
- What the mod hands the headset is the back buffer as it is when the game presents it (`xr_runtime.cpp` RenderFrame, inside the Present hook; nothing
  draws between that and the real Present). The window showed the film full-window at that time, and the launch report's brightness readings of the
  same back buffer were lit every second from 20 s to 51 s into the film (otherwise its "stays black" line would have come at 20 s, not at 52 s).

## 2. Which missions play which film, and when (the game's data)

Every film is a level's `PlayVideoEntityData` (`Movie`, `KeepBlackScreen`, `AllowSkip`), played from the level's own logic. Its `OnPlay` and `OnFinish`
drive the `Gameplay/Logic/CutsceneInputLock` blueprint (`VideoStarted`, `VideoStopped`): the game's own input lock while a film plays. The lengths are
from each film's data size at Uprising's measured rate (73,553,380 bytes in 52 s, 1.41 MB a second): estimates, except where a log measured one.

| Mission | Level | Film | When | Skip | Length |
|---|---|---|---|---|---|
| Semper Fidelis | `SP_New_York` | `Movies/SP_Intro` | the level's start: the player spawned and two sounds buffered (on PC after a 10 s delay), then a 1 s streaming gate | no | about 24 s |
| Operation Swordbreaker | `SP_Earthquake` | `SP_Earthquake_Interrogation` | Level Start: the initial save's Continue | yes | about 115 s (logs of 11-13 and 11-18: 111 to 113 s) |
| Uprising | `SP_Earthquake2` | `SP_Earthquake2_Interrogation` | Level Start: the initial save's Continue | yes | **52 s** (measured twice, 05:40:59-05:41:51, 05:51:00-05:51:52) |
| Going Hunting | `SP_Jet` | `SP_Jet_Interrogation` | Level Start | yes | about 57 s |
| Operation Guillotine | `SP_Bank` | `SP_Bank_Interrogation` | Level Start | yes | about 60 s |
| Comrades | `SP_Paris` | `SP_Paris_Interrogation` | Level Start | yes | about 69 s |
| Thunder Run | `SP_Tank` | `SP_Tank_Interrogation` | Level Start | yes | about 68 s |
| Fear No Evil | `SP_Tank_b` | `SP_Tank_b_Interrogation` | LevelStart | yes | about 27 s |
| Night Shift | `SP_Sniper` | `SP_Sniper_Interrogation` | Level Start | yes | about 70 s |
| Rock and a Hard Place | `SP_Valley` | `SP_Valley_Interrogation` | Level Start | yes | about 69 s |
| Kaffarov | `SP_Villa` | `SP_Villa_Interrogation` | LevelStart (`Streaming_Schematic`) | yes | about 93 s |
| Kaffarov | `SP_Villa` | `SP_Villa_Interrogation2` | **halfway**: the "Pre-Blackburn Save" fade-out after Dima's part, with the next part streamed in; then Blackburn's part | yes | about 51 s |
| The Great Destroyer | `SP_Finale` | `SP_Finale_Interrogation` | the level's start, after its streaming gate (10 s at most) | yes | about 193 s (the 11-25 log: 187 s seen, the handcuffed start after it) |
| The Great Destroyer | `SP_Finale` | `Dima_Epilogue` | **the end**: the credits' start, 1 s later; the credits roll 5 s after it ends | yes | about 79 s |
| (The Great Destroyer) | `SP_Finale` | `SP_Tank/Movies/Tank_Keyart_Outro_01` | on the level's "NewYork" interface event: not seen in a log; likely a start the campaign doesn't use | yes | about 117 s |
| (none) | `SP_Bank` | `SP_Paris/Movies/E3_Paris_Outro` | only from the debug menu's "Demo flow" start | yes | |

The front end plays `Movies/Startup/LOGOS` (no skip), `Movies/Startup/Intro` and the main menu's idle `Movies/Startup/Attract`: in the menus, where the
mod is in theater mode (one flat screen of the whole window) until a soldier exists, so they were never split and nothing here changes them.

Scenes drawn by the engine are not films: Solomon's (39 s), the dig-out, the rat, the stealth kill and every other scripted camera are the level drawn
in 3D, both eyes, body locked to the game's camera (`cutscenes-and-qte` in the notes). They stay as they are.

## 3. How the game draws a film, as the mod sees it

The mod's own count of the frame's finished pictures (`overlay.cpp`: an unblended draw over the whole window, 2:1, at its left edge) is two in every
frame of the level (the left eye's, the right eye's) and **one in a film's frame**: the film. `gputime.cpp` logs it every second as the "left eye"
stretch with no "right eye":

- Uprising's run, all 7,742 seconds of it (`build\bf3vr.log` to 07:39): exactly the two plays of the film (50 and 48+2 seconds) and nothing else in
  2 h 9 min of play, scripted scenes, the pause menu (two pictures: the level stays drawn behind it, `p2_r2_menu.png`), deaths, loads (no picture),
  the rat's fight, the door, the stab and the grenade probe.
- During the film: left eye 1.7 ms of the graphics card, right eye 0, no HUD phase; the level's frames: 4 to 5 and 7 ms. The film's first 2 s at the
  level's start come before the player's soldier exists (the load).
- Older logs the same: Swordbreaker's film (11-13, 11-18: 111 to 113 s), The Great Destroyer's (11-25: 187 s); only a handful of single seconds
  elsewhere, all at a level's first moments, never 0.3 s of frames in a row outside a film (they were the film's own first frames).

The film's own pixel shader isn't known: none of the 4,251 shaders dumped in `build\ps` converts video colours (the two that do are SteamVR's own
tracked-camera shaders). A session can name it with weapon.txt `tail` during a film (section 6), and a later version could require it too.

## 4. What is built (behind `filmscreen`, off by default)

- **Telling a film from play** (`src/filmwatch.h`, every frame, the switch or not): one picture a frame for 0.3 s and 20 frames in a row, with the
  count in force (per-eye stereo, the eyes the game's split screen, the right eye drawn at the left) and a level on (the player's soldier there:
  never the menus, where the window's picture is what the mouse clicks on) starts a film; the first frame with two pictures
  again ends it at once (the level is back), and so does no one-picture frame for 0.5 s (a load, black) or the count no longer in force. Unsure is no
  film. The log says each: `Film: a film plays ...`, `Film: over after 52.0 s (... frames of one picture): the level's two eyes drawn again`.
- **The screen** (`xr_runtime.cpp` BuildFilm, with `filmscreen 1`, for the frames the headset asks for and that aren't worked headless): the window's
  picture copied into the theater swapchain (made with the eyes', the back buffer's size: one GPU copy, as the eyes' own), all of it on a quad layer,
  both eyes the same picture, sized so the film's part (16:9 fitted and centred, as the game draws it: 4267x2400 at x 266 in a 4800x2400 picture) is
  3.4 m across, 1.91 m tall, about 59 degrees wide: the quad 3.82 m by 1.91 m, the black bars beside the film (0.21 m each) dark, and whatever the
  game anchors to the window's edges over a film (the save icon at the top right) still there, not cut. It is placed once, 3.0 m in front of where
  the head faces (its yaw alone: upright whatever the head's pitch or roll), its middle at the head's height, facing the head, and only from the head
  as located for the frame it is placed in (`filmwatch.h` Placing): as the film begins when the headset is asking for that frame; when it isn't (the
  headset taken off or asleep, or the frames worked headless with `forceheadless 1`), at the first frame of the film the headset asks for, never from
  the eyes last seen minutes before (the review of the 2026-12-02 build: placed from those, the screen could be behind the player for the whole film).
  It stays there while the head looks about (not stuck to the head); a recenter (the mod's or the runtime's) places it again, straight ahead of the
  head in the moved room, at the next frame the headset asks for (before, its numbers were kept and the room's turn carried it as far again off to
  the side). Nothing else is drawn round it: the game draws none of the level while a film plays. `filmscreen 1 2.5 3` sets the distance and the
  film's width (metres). When it can't be had (no swapchain, no head located for a frame of this film yet) the eyes' layers go out as before. The
  log: `Film: its screen placed as it began: 3.0 m away, ...` (or `at the first frame of it the headset asked for`, `again after a recenter`).
- **The window and OBS** (`streamview.cpp` DrawFilm, with the stream view on): the film's part of the picture drawn over the whole window in proportion
  for the window's 16:9, instead of the left eye's half of it; black at the sides when the shapes differ. With the stream view off the window is as the
  game drew it (the film with its bars), as before. One more GPU copy of the film's part (about 41 MB of the card's memory at 4800x2400, let go of
  when the film ends).
- **What the game draws over the film** (`overlay.cpp`, with `filmscreen 1`): its subtitles and the save icon are drawn once, as the game draws them,
  not as a HUD with a copy moved into the right half (a subtitle would have come out twice).
- **The sound**: the game's own, untouched.
- **The launch report** (`src/blackwatch.h`, always): "the game's picture stays black" now needs every reading black for 20 s in a row, and a film
  counts neither as black nor as the level's picture. Before, one dark reading once the level had been on 20 s was told: the moment a film gave way to
  its dark next scene (Uprising both times at 52 s, `LAUNCH 8/8 PROBLEM: in the level for 52 s, but the game's picture stays black (brightness 0.7 of
  255, its brightest pixel 1 ...)`; The Great Destroyer on 11-25 at 198 s). With the headset worn, "the headset gets the game's picture" now waits for
  the level's own picture, not the film's.
- **Cost**: outside films nothing new but a few comparisons a frame (the count was already made). During a film, with the switch: one copy of the
  window's picture into the theater swapchain (as the eyes' copy, about 0.1 ms) and the stream view's copy and draw. AMD: GPU copies only, nothing
  read back, no memory the game mapped read.

Tests offline: `tools/filmtest.cpp` (16 checks: Uprising's opening as logged and with the soldier coming 2 s in, play, menus, loads, stray frames, holes in a film, a slow PC's film, the
11-25 and Swordbreaker films, the film's place in the window, the screen's place and size, when its place is taken (a film begun with the headset
idle or headless, a recenter mid-film, each against the old rule), the launch report's black rule against the old one).

## 5. Left, and why

- **Skipping a film**: most films allow it (`AllowSkip True`), but no control on the controllers skips one yet (the keyboard's does). Not asked for.
- **The film's first moments at a level's start** come before the player's soldier exists (Uprising: its first 2 s): shown as before (at the
  launch's first level the theater screen, the mod not yet in stereo; at a restart the split halves), then 0.3 s after the soldier comes, the film's
  screen.
- **The epilogue at the end of The Great Destroyer** plays as the credits start: if the level's soldier is gone by then, it isn't taken for a film
  and goes out as before (the session must look: section 6, step 4).
- **The film's shader** is not required (section 3): the count alone decides. If a game session ever shows one picture a frame outside a film, the
  shader becomes the second condition.
- **Uprising's dig-out** (21 s after Solomon): the game's camera looks 73 degrees up and is rolled 79 degrees; the mod keeps the horizon level, so the
  digging arms are above, where the player has to look up. As designed (the owner's rule: the body on the game's camera, the head free, the horizon
  level); not marked as a break by the run; not seen in a picture yet.

## 6. What the game session must prove before `filmscreen` goes on by default

Steps 1, 2, 4 and 5 can be done headless (the stand-in with the headset idle, or `forceheadless 1`: nobody in the headset). Steps 3, 6 and 7 need the
headset asking for frames with no `forceheadless` line, which in practice means a person in the headset: BuildFilm builds the screen only for such
frames, so a headless session's log never shows a screen, and its lines say so (the start line `its screen goes where the head faces at the first
frame of it the headset asks for (this frame's head not located: ...)`, the end line `none of its frames went to the headset's screen (...)`); never
count steps 3 or 6 as passed from a headless log. The film can be replayed by RESTART MISSION (Uprising's starts at Level Start).

1. **Telling it** (headless is enough; switch off, or on): the log has `Film: a film plays ...` 0.3 s after the player's soldier comes (Uprising:
   about 2.3 s into the film; before the soldier, nothing) and `Film: over after` about 51 s `(...): the level's two eyes drawn again` as Solomon's
   scene begins; no other `Film:` line in a whole mission's play (pause menu, deaths, loads, scenes, QTEs). No `LAUNCH 8/8 PROBLEM ... stayed black`
   after the film.
2. **The window, and the picture the screen is made from** (headless is enough; `filmscreen 1`, `streamview 1`): pictures of the window during the
   film show the whole film filling it (not its left half), the save icon not over it; after the film the window shows the left eye as before. With
   the stream view on, DrawFilm paints the stretched film over the whole back buffer after the headset's copy, every film frame; the screen's next
   copy has black bars beside the film only if the game redraws them each frame. The run's pictures were all taken with the stream view off
   (`Stream view: off` 05:40:16 to 05:54:35 covers both plays), so check it: during the film, weapon.txt `burstnow 4 18` (four pictures a quarter
   second apart, taken in BuildStereo before the stream view draws over the window: the picture the headset's screen is copied from) and convert
   `build\eye_burst_0.bmp` to `_3.bmp` at once (the next burst writes over them: section 1's mistake). The bars beside the film (266 columns each side
   at 4800x2400, 240 at 4320x2160) black in all four, the film itself whole and not stretched. If a bar shows the film stretched, the game doesn't
   redraw them, and DrawFilm must draw somewhere else than the back buffer before this goes on.
3. **The headset** (a person; `filmscreen 1`): the film on a big upright screen straight ahead, both eyes alike (no double image, no depth), staying
   put as the head turns; its sound as before; the screen gone and the level back the moment Solomon's scene starts; nothing black flashing between;
   the log's `Film: its screen placed as it began: 3.0 m away, ...` and, at the end, `the headset had it on its screen for N frames`. The distance and
   size comfortable (the owner's call: `filmscreen 1 2.5 3` and the like).
4. **Every mission's film** (headless is enough for the log's lines) the same, Kaffarov's second one halfway and the epilogue at the end of The Great
   Destroyer included (if the epilogue has no `Film:` lines, the soldier is gone by then: it plays as before).
5. **Its shader, once** (headless is enough; for the notes): weapon.txt `tail` during a film logs the frame's draws: the lone unblended window draw's
   pixel shader.
6. **Frame rate** (a person): 72 a second during the film with the switch on, as with it off.
7. **Its place when the headset wasn't asking** (a person; `filmscreen 1`): start a film (RESTART MISSION) with the headset off the head, put it on
   about 10 s in: the screen straight ahead where the head faces then, not where it last looked before it was taken off (the log: the start line's
   `its screen goes where the head faces at the first frame of it the headset asks for`, then `Film: its screen placed at the first frame of it the
   headset asked for: ...`). Mid-film, turn about 60 degrees and recenter (the mod's recenter, or SteamVR's): the screen straight ahead again (`Film:
   its screen placed again after a recenter: ...`).
