# Each hand its own side (the hands check of 2026-12-09)

2026-12-09, int-1209. Checked and built offline only; **nothing here has been run in the game yet** (section 4 is the check for the next
install). The standing test: `tools/handednesstest.cpp` (selftest's "Each hand its own side (offline)"). The grenade fixes: `src/grenaderows.h`,
`src/grenades.cpp`, `src/grenadedraw.h`, `src/skin.cpp`, with their rows in `tools/grenadetest.cpp` (q5, i6, l7). The lanes' tables still to
come: `tools/leftliketest.cpp` l9.

## 1. The rule

For every hand and every thing held, on each side:

- **Which glove:** the left place shows the left glove (the gloves' bones 0-22, the one with the watch), the right place the right glove (23-44),
  each under a pose that is a turn (determinant +1). A finger table made for one glove reaches the other only through `handpose::LeftToRight` or
  `RightToLeft` (the twin map, and the mirror on both sides, S m S with S = diag(-1, 1, 1), which keeps a turn a turn). One glove's mesh is never
  drawn at the other's place.
- **Inside out:** every bone and every held thing is drawn under a determinant above 0 (about +1). A mirror on a held thing always comes with a
  second one: S H Z for the M67, S rel Z for the knife, S hold Mc for a magazine. A draw with a determinant of -1 happens only inside
  `MirroredFaces` (its culling flipped): today the port cover's other side only.
- **Wiring:** side 0 is /user/hand/left (leftPose, the left's fingers, bones 0-22, forearm[0]); side 1 is /user/hand/right (rightPose and
  rightGlovePose, the right's fingers, bones 23-44, forearm[1]). A thing held by side k is drawn from side k's glove that frame.
- **Switching hands:** the side is decided once a frame (hands.cpp's targets) and every draw reads that frame's. A draw whose side isn't the
  frame's is drawn nowhere that frame, never on the old side.

## 2. What the check found

Main as installed (a27ae87), int-1209 with the grenade, left hand, stream and scope glare lanes merged, and every lane of 2026-12-09 as it stood
at about 10:20: 61 places where a hand or a held thing is drawn or posed, **none of them drawn as the wrong hand**. Four faults, all in the grenade
lane (merged here, drawing nothing yet: grenaderows.h's HoldReady is false), none of them a side fault:

- **D1, the M67 and its ring off the drawn hand** on a widened palm or slimmed fingers (83 mm and 67 mm at the old left's 1.15 and 0.88): fixed
  in 186f329 (grenadedraw::HandBone, the bone put back on the glove as handpose draws it).
- **D2, the right's M67 grip always slimmed to 0.88**: fixed in 98147d8 (PoseJoints at the right glove's own width and slim).
- **D3, grenades.txt `lefthold inverted` with no fit for it:** the left's M67 turned over (Z2) while its fingers are fitted round the upright
  body (Z1), so they'd pass through it, and the right's grip didn't match its body. Fixed here: grenaderows.h's `kInvertedFitted` (false until a
  finger fit for the turned-over body is made), `LeftInverted` and `InvertedRefused`; grenades.cpp's latch draws Z2 only with that fit and its
  settings' read says why it refuses the word; `kHandRightOwn` taken out (no code read it). grenadetest q5 and l7.
- **D4, the ring on an index that isn't drawn:** with the left holding the grenade and the right on the rifle's pistol grip (the game's own hand
  there), the right's trigger pulls the pin as the owner designed, but the ring was put on the right glove's index, which isn't drawn. Fixed
  here: `grenadedraw::RingShown` keeps the ring at the pin's place on the body (hooked or out) whenever the ring hand's own glove isn't drawn;
  with it drawn, on its index as before. The pull itself unchanged. grenadetest i6 and l7.

The lanes not merged here (the AS Val's, the magazine's base grip, the SCAR-H's hooks) bring tables fitted on the old left (1.15, 0.88):
leftliketest l9 names them, a note while they aren't on the branch; once merged they fail l9 until fitted again at the glove's own width with
the fingers whole (or `leftlike::kOldSlim` set where they're posed), as wanted.

## 3. The standing test (tools/handednesstest.cpp)

Its rows, by letter: A the anchors (the twin maps, each glove's thumb-side sign from its own drawn points, the right's joints the left's
mirrored); B every pose path and fitted table of either glove (as made, on skin, flipped), the bare arms' and Dima's maps, and a scan that every
hand table and hold in the pose headers is in its lists; C every held thing's place in either hand (the knife, the M67 and its ring, every held
gun's magazine, lever and lid, the pouch's, the grenade launcher's, a shell's), each a turn and each hand's the other's mirror image; D the
switches frame by frame (grasp.h over freetest's rounds 1, 12 and 14, handmag, the knife's gate, the grenade, the launcher's and a shell's hand
at work) and no cross-talk between the hands; E the wiring read from src. 35 rows, all passing; 10 notes, each a lane's file not on the branch.

Where it departs from the check's plan, and why:

- **The thumb-side sign** is taken with its line from the hand's middle to the middle finger's knuckle, not from the knuckle to the tip: in a
  fist the tip turns back past the palm's normal and the sign flips with no mirror anywhere. Each palm normal is checked by the first move of a
  curl (relaxed to 0.15): a whole fist's tip ends by the palm's heel, nearer the palm's plane than the relaxed finger's tip was.
- **A3** holds the right's joints to 10 mm of the left's mirrored, not 3.5 mm: they're found from the right's own mesh (handpose.cpp: "within
  9 mm"; the middle finger's knuckle is the most off, 8.99 mm; 3 mm is how far its bones' vertices are from the left's mirrored). Each is also
  held nearer its own twin than any other mirrored joint (by 11.6 mm at the least), so a finger or joint swapped still fails.
- **B6**: the bare mesh numbers its two arms' bones in different orders, so the row holds no bone on the other side's glove bone, each glove bone
  once, and the two sides' glove bones each other's twins as sets.
- **C4 and C5** allow 1e-4 between a glove and the other's mirror image: float rounding over a gun's frame a metre out (3.9e-5 and 4.0e-5
  measured); a wrong mirror is off by tenths.
- **D1** places the hands simply (the forced takes wherever the hand is, a pistol grip's regrip at that side's grip point, the support where
  the round puts it with its grip closed), not as hands.cpp places them; **D2** is one hand-over each way with the AN-94's magazine (a fresh one
  in the right, the seated one in the left), not round 5's; the base grip's part of it (g_base dropped at the switch) is a note until
  lane-magbase-1209 is merged.
- **E4**: DrawLauncherRig places its palette by PlaceOnRig, so its roles are read there.

Checked that it bites: `handpose::Mirror` made a plain copy fails A2, B2, B3, B4, C2 and C3; the grenade's take frame giving `pinSide` the
holding hand fails D4.

What needs the game: the palettes and the culling bound for each draw, which controller the runtime calls left, hands.cpp's choice of the right
glove's mode each frame, the meshes and recordings (the knife's, Dima's, the M67's owed hold rows), the look of each glove, and which side is
left on the screen at all. Section 4.

## 4. The in-game sheet (next install, nobody in the headset)

Setup:

1. Back up weapon.txt with `tools\weaponkeep.ps1` (WkStart). The owner has no build\freehands.txt: make it only for the rounds below and delete it
   at the end.
2. Start once: Steam, PLAY CAMPAIGN, `tools\resume.ps1 -Stereo`. Copy each save below in as the live save, backing up the one it replaces.
3. Through WkPut, one line each, each seen in the log: `standin 1 -30`, `forceheadless 1`, `streamview 0`, `stretchcheck 1`.

Each picture: `burstnow 4 2` (both eyes in every frame) unless the step says otherwise. Move the eye_burst_N.bmp files out of build\ at once,
as `tools\mh50.ps1` does, and run `tools\disparity.ps1` on each pair. After each, the log has no "turned inside out" line.

How to judge each eye's half:

- **Thumbs:** with the backs of the hands to the camera, each thumb points to the middle of the picture (the thumbs face each other); with a palm
  to the camera, that thumb points out. Both thumbs pointing the same way: two left or two right hands.
- **Watch:** only the glove at the left place wears it.
- **Faces:** solid outsides lit like the gun beside them, knuckles bulging out, nothing see-through, no inside surfaces, the watch's face
  outside. Held things solid, their outsides showing.
- **Both eyes:** the two halves agree, the disparity in range.

Pictures:

- **P0, the reference (the game's own arms).** Uprising, `build\saves\up_SaveAfterIntro_2026-12-02`; `emptyhands 0`, `knifehand 0`, the knife
  up. The watch on the game's left wrist, the knife in its right hand, edge down: this says which mesh is the left one.
- **P1, empty hands.** The same save, both lines out, the knife key. The log says "Stand-in hand: the left glove at the right one's mirror
  image". Burst; then `leftlikeright 0` and burst again, then that line out. Then freehands.txt `test 3` with `burstnow 16 36` (relaxed,
  pointing, fist, half closed; the left the right's mirror twin). The thumbs face each other in every pose.
- **P2, the gun in the right, the left free.** test 3 after 9.12 s: the right thumb round the grip's left side, the index on the trigger; the
  free left thumb points to the middle.
- **P3, a magazine in the left (the rifle in the right).** freehands `test 5`, bursts at about 3 s and 5 s; once the base grip is merged,
  `heldtest 10` (by the base) and `heldtest 1` (by the middle). The magazine curves as it does on the gun (never mirrored).
- **P4, a magazine in the right (the rifle in the left).** test 5 at about 16.5 s and 18.5 s: the grip the left's mirror image. Also
  `burstnow 16 2` from 12.9 s: the rifle in the right until "arrived", in the left from that frame on, never drawn twice.
- **P5, a grenade in the left.** Only once HoldReady is true (today the word is refused, as it should be) and after the game's first throw in
  that launch: `grenadehold left 3` with `burstnow 16 10`. The M67 in the left palm, the spoon under the hand, the ring towards the right, the
  body solid. Again with `leftlikeright 0` (D1 fixed: on the palm too).
- **P6, a grenade in the right.** `grenadehold right 3`, the same, mirrored.
- **P7, the knife in the right.** `knifehand test`, `knifehold 40`, `burstnow 1` in each of `standin 1 -30`, `standin 1 -70`,
  `standin 1 -70 -60` and `standin 1 -50 30`: the knife as in P0's hand, edge down.
- **P8, the knife in the left.** `knifehand test left`, the same poses: the right's mirror image (tip and edge mirrored, edge down), the blade
  solid, the right glove empty.
- **P9, Dima in Comrades.** `build\saves\og_Save_IntroStart_2026-12-09`; `forceheadless 1`, `standin 1 0 0`, `viewlog 20`, `heldlog 1`,
  `streamview 0`, `stretchcheck 1`. Wait out the ride (about 100 s); at the parking deck: empty (the knife key), the AKS-74u (key 2), and the
  AS Val once its lane is merged; `burstnow 4 9` twice each, with the disparity. Thumbs as in P1, his left hand at the left place, sleeves whole.
- **P10, bare hands.** `build\saves\sf_SaveBeforeC4_2026-11-18`: the knife key, then freehands `test 3`, with the word on and off. Only the
  left forearm's width may differ; judge by the thumbs alone.

Finish: `heldtest 0`; `standin 0` and the log's "Stand-in hand: off"; WkBack (weapon.txt the same by SHA1); delete build\freehands.txt; put the
live save back.

Later, ten seconds of the owner's: moving only the left controller moves the glove with the watch.
