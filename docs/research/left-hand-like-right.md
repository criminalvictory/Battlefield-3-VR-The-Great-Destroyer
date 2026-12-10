# The left glove posed as the right one is (weapon.txt `leftlikeright`)

2026-12-09, lane-lefthand-1209. Built and checked offline only; **nothing here has been run in the game yet** (section 8 is the
check). Code: `src/leftlike.h` (the pure part), `src/hands.cpp` (the posing), `src/skin.cpp` and `src/skin.h` (the word). Test:
`tools/leftliketest.cpp`. Pictures: `tools/handview.cpp` (`hand=r mirror=1`, new). The two holds made of finger numbers fitted again
at the word's posing: `tools/leverfit.cpp` (`onlever=1 vfit=1`, new) and `tools/leverv.h` (section 4a). The review of f257de6 and
what came of it: section 4a, section 3's point 8 and last paragraph, section 10.

## 1. Why

The owner, 2026-12-09, in the headset: he likes how his right hand looks more than his left, which "looks a little awkward", and
asked for the right's look, "the thickness and everything else", on the left. He knows the left was changed at his own word early on.

That change is commit 79422a6 (2026-10-30, "it looked skinny"): since then the left glove has been posed

- with its palm widened 1.15 across, about the hand's middle (grip.txt `leftwidth 1.15`, hands.cpp `g_leftWidth`);
- with its fingers keeping 0.88 of their width (handpose.cpp's `slim`, a `Fingers::slim` of 0);
- with its cuff, and the solved forearm under it, widened half as much, 1.075 (`handpose::CuffWiden`).

The right glove is posed at the glove's own proportions: `PoseRight` at width 1 with its fingers whole (freetune's `rightwidth 1 1`),
or it is the game's own hand on the pistol grip.

## 2. What he sees is mostly the posing, not the mesh

The game's two gloves are one model mirrored in x. Measured on the gloves' mesh dump (leftliketest l4, "as made"): each vertex of the
left glove, its watch aside, lies from the right glove's surface mirrored

| | median | 90% | the most |
| --- | --- | --- | --- |
| the meshes as made (no bone moved) | 0.79 mm | 2.32 mm | 5.10 mm |

So the difference he sees lives in the bone matrices the left is drawn with. Drawing the right's geometry on the left's bones
(approach A, section 9) would carry the same widening and look as awkward; taking the widening off is the copy he asked for.

What was learned about the gloves' draw (13755 indices from 15051, vertices at 186288, 48 bytes each, 16-bit indices):

- The left hand is 2663 triangles (1991 vertices) on bones 0-22; the right 1922 triangles (1313 vertices) on bones 23-44. Without
  its watch the left is 1925 triangles: the same hand as the right's, but for 3 triangles.
- A vertex (48 bytes): 0-7 the position (halves), 8-11 four bones, 12-15 their weights (every one of the 3304 vertices sums to 255),
  16-19 a colour, 20-25 and 28-33 two directions (halves from -1 to 1: the normal and the tangent, most likely), 36-39 the texture's
  place (two halves: the left's u from 0.5 to 1.0, the right's from 0 to 0.5, v from 0.56 to 1.0 on both), 26-27, 34-35 and 40-47
  the same on every vertex. **The two gloves paint from the two halves of one texture**: whether the halves differ is not knowable
  without the texture (section 11).
- **The watch is the colour's alpha (byte 19) at 0**: 577 of the left's vertices; 255 on the other 1414 of the left and on all 1313
  of the right. Its 738 triangles have every corner at 0 and no other triangle has one: three runs of the draw, indices [15066, +3),
  [24921, +2097) and [28692, +114), weighted to bones 0, 1, 4 and 5 (the wrist, palm and cuff). (Of the design's two studies one
  counted about 360 triangles in about 40 runs: measured here, 738 in 3. That point, which mattered only for stage 2, is settled.)
- Open edges (an edge of one triangle only, corners joined by position): the left hand without its watch 23, the watch 70, the right
  14 (handview, joining corners its own way, counts 84 on the left with its watch and 14 on the right). So the right has fewer of
  the left's cracks; with the posing alike, the left's are drawn as they always were.

## 3. The method, as built

The left glove keeps its own mesh, its draws, its watch and its half of the texture. With the word on it is posed exactly as the
right is posed:

- its palm at width 1, the glove's own (`leftlike::Width`);
- its fingers their whole width, slim 1 (`leftlike::Slim`);
- its cuff and the solved forearm at width 1: `CuffWiden(1)` is the identity exactly (l1);
- every fitted hand's table drawn through `handpose::SkinTable` (`leftlike::SkinTables`, `leftlike::Skinned`): each finger back on
  its own knuckle, every joint bent as it was, a rigid table (the game's own hand recorded) back bit for bit;
- the two holds made of finger numbers rather than a table, the V on the M416's charging handle and the belly magazine, by their own
  numbers fitted again at width 1 with the fingers whole (`leftlike::kLeverCurl`, `kLeverApart`, `kOnMag`: section 4a), the glove's
  place on each unchanged.

That is how the bare hands of Semper Fidelis and The Great Destroyer have been drawn since 2026-11-18 (Semper Fidelis was played from
start to end on 2026-12-04). Tracking, the controller's finger numbers, every table's data, the holds, the collision code and the
draws are unchanged. The word is the left glove's alone: the right glove is drawn exactly as before, the word on or off (the end of
this section).

### The word

`leftlikeright` in build\weapon.txt: no line or `leftlikeright 1`, the new look (the default, `leftlike::kDefault`);
`leftlikeright 0`, the old left's own posing exactly (grip.txt's leftwidth, slim 0.88, the cuff and forearm 1.075) with the fitted
tables as they are: the 25 fitted again for the new hand later that day (section 13) are drawn whole, at the glove's own width, as the
old look has drawn its rigid holds all along, so it is no longer the old look exactly on those holds (section 13, "The word off on the
tables fitted again": at the wrist the old look's own). Read live like every word of weapon.txt, no restart. The log says it at the
first read and at each change:

- `Hands: the left glove posed as the right one is (weapon.txt leftlikeright 1, the default): palm at the glove's own width, fingers their whole width, fitted hands without the widening they were made with`
- `Hands: the left glove widened as before (weapon.txt leftlikeright 0): palm grip.txt's leftwidth, fingers slimmed to 0.88, fitted hands as they are (those fitted again for the new hand whole)`

skin.cpp: the atomic beside `g_dimaArms`, its setter `SetLeftLikeRight` (logs once a change), the reader's handler beside
`dimaarms`' (`WordAt`, so no other word's line is taken: weaponwordstest w2 reads the chain), the no-file reset, the words list,
`skin::LeftLikeRight()` beside `BareHold()`. No word of the chain is found inside "leftlikeright".

### hands.cpp, place by place

`Update` reads the word once a frame into `g_leftLike`, so every place of a frame poses the left alike; `LeftWidth()` is
`leftlike::Width(g_leftLike, g_leftWidth)`. With the word off each place gives exactly the numbers it gave before (l1; l7 reads the
wiring).

1. `KeepOutOfGun`: the collision spheres posed as the glove is drawn (slim from the word, `LeftWidth()`).
2. `M320ByHand`: the palm handed to the grenade launcher's module, made again when `LeftWidth()` changes (the word flipped).
3. `PlaceForearms`: the cuff on the solved forearm at `LeftWidth()` (the identity with the word).
4. The grenade launcher's tables in the left hand at work (`leftlike::Skinned(g_leftLike && m320Side == 0, ...)`): its palm at
   `LeftWidth()`; with the word, `fingers` and `fingersAlt` each through `SkinTable` into scratch **before** the `fingersMix` blend,
   then the rebase as before. Not after the blend (the carry's widening would be read off a blend), and never the carry left as fitted
   on a width-1 palm (the rebase would squash the whole pinch by 1/1.15 across). In the right hand (side 1, `RightGlove` flips it)
   its tables as made, the word or not: that squash is what the right hand has had since it got the grenade launcher, its palm being
   at width 1, and it stays so (section 11).
5. The left's fingers: `skinLook = leftlike::SkinTables(g_leftLike, bareHands)`; posed at slim 1, width 1 when it holds; `onSkin`
   (the held gun's fitted hand, a shell's pinch, the launcher case) goes by it.
6. The stand-in: relaxed fingers at slim 1 with the word (its width follows from that already).
7. The fallback after a number not finite: slim from the word, `LeftWidth()`.
8. The two holds made of finger numbers: `OnTheLever`'s `FingersOnLever(fingers, g_lever, g_leftLike)` and the left's
   `FingersOnMagazine(fingers, g_magFingers, g_leftLike)`: with the word leftlike.h's numbers (section 4a), without it today's, bit
   for bit (`whole` false). The call `OnTheLever(t, fingers);` itself is untouched: lane-magbase-1209 edits the lines beside it.

Unchanged: `SaveLeftOffset` still writes grip.txt's own leftwidth; the knife in the left hand (the game's right hand mirrored,
rigid); the M224's carry (rigid); the handguard's, the launcher's and the grenade launcher's grips (the game's own, rigid); the bare
pistol's hand (already width 1); `PoseRight` and `KeepOutOfGunRight` (already 1 and 1).

And the right glove, whole: its flipped fitted tables (a held gun's hand, a shell's pinch) as made, through SkinTable on bare skin
only, as before; its V and its belly magazine by today's numbers (`RightGlove`'s `FingersOnLever(fingers, g_leverBy[1])` and
`FingersOnMagazine(fingers, g_magFingersBy[1])`); the grenade launcher's tables in the right hand as made. The lane's first version
(f257de6) drew the right's flipped tables through SkinTable with the word too, to keep its look in them; the review asked that the
word change the left alone, since no film of section 8 covers the right, and every fitted grip of the right stays as it is. l7 reads
that these lines are main's again.

### What it adds per frame

No draw, no triangle, no D3D11 state, no Map, no read of memory the game mapped (AMD), nothing per eye: both eyes and every pass take
the one set of hand targets a frame. On the CPU, Pose costs as before; `SkinTable` runs only while a fitted table blends in:
0.84 to 1.43 microseconds each in the runs, at most five a frame (the held gun's, a shell's, the launcher case's, the grenade
launcher's two), 0.005 to 0.007 ms (l8, measured at Idle priority while the game ran). The two holds' own numbers are a choice of
array, nothing more.

## 4. What moves: the trade-off

The look is in the bones, so changing it moves the fingers. Every knuckle moves towards the hand's middle by the widening's own shift
(l5: within 0.004 mm of it), every joint keeps its angle (within 0.0000 degrees), so each finger moves with its knuckle:

| | thumb | index | middle | ring | little |
| --- | --- | --- | --- | --- | --- |
| each fingertip of every widened table, mm | 4.3 | 4.1 | 0.8 | 3.0 | 5.6 |

The fitted tables (58 checked, l5):

- **Rigid, back bit for bit (33)**: the AEK-971, AK-74, AKS-74u and AN-94 magazines and levers, the G3A3 lever, the M240, M249 and
  PKP lids, the M240, M249, Mk11, RPK, PKP, UMP-45 and Saiga 12K magazines, the UMP-45 and Saiga 12K levers, the Stinger's aerial
  lift (all seven keys), the M224's carry, the grenade launcher's three recorded holds, the knife's hand.
- **Widened, through SkinTable (25)**: the G3A3, KH2002, M16A4 and M4A1 magazines; every lever-under (AEK-971, AK-74, AKS-74u,
  AN-94, M240, M249, RPK, PKP, Saiga 12K); the belt guns' levers-over (M240, M249, RPK, PKP); the Mk11, M4A1, M16A4 and KH2002
  levers; the belt pinch; the shotgun shell (shellposes); the launcher case (rocketposes); the grenade launcher's carry (m320carry).

The fitted grips keep their shape and sit up to 4 to 6 mm differently on what they hold. Any way of changing the look does this. If a
film shows a pad sunk more than 2.5 mm into its part, or lifted off it, that one table is fitted again at width 1 with its fit tool
(a follow-up; magfit belongs to the magbase lane today).

The grenade launcher (l6, src/m320.cpp itself): hands.cpp's rebase on the carry through SkinTable is the identity (4.7e-7), so the
carry is drawn as fitted, without its widening; the recorded holds' rebase is the same with and without SkinTable, bit for bit; the
module's own reach for the carry (`DrawnGloveFor`, which takes the palm hands.cpp gives) lies 0.27 mm from the hand's middle as
drawn in the left hand, with the word and without; in the right hand 0.00 mm, the same with the word on and off, bit for bit.

The wrist: with the word the cuff, the bare forearm's skin, the forearm's copies in the body's depth pass and the sleeve's elbow end
are all un-widened together, in every pass and both eyes. The seam becomes the game's own bind-pose seam, as on the right arm. On the
bare levels the fingers were at 1 and 1 already; only the left forearm's 1.075 goes there.

### 4a. The V on the M416's charging handle and the belly magazine, fitted again

Two of the left's holds are not tables but finger numbers posed by hands.cpp: the V on the M416's charging handle (`kLeverCurl`,
`kLeverApart`, `kLeverThumb`, `kLeverSpread`, fitted 2026-10-31) and the belly magazine (`kOnMag` and the opposed thumb, option A).
Both were fitted at the palm width 1.15 with the fingers slimmed. SkinTable does not reach finger numbers, so with the word the
narrower palm moved these fingers onto their parts: the review of f257de6, measured on the 2026-10-30 dumps, found the V's index
2.5 to 2.8 mm into the charging handle's neck and the magazine's little finger 1.8 mm into it. With the word each now has its own
numbers, fitted again at width 1 with the fingers whole, the glove's place on each unchanged (src/leftlike.h); without it, today's,
bit for bit. leftliketest's l10 measures both on the dumps.

**The V.** tools/leverfit.cpp gained `slim=`, `apart=` (the index's and middle's turn towards the thumb, as hands.cpp sets it),
`onlever=1` (the glove where the mod puts it, reload.h's `kOnLever`, measured) and `vfit=1` (the V nearest the numbers given that
holds the handle as the fit of 2026-10-31 does by the same measures, tried nearest first). The measures are tools/leverv.h's, shared
with l10: the gun round the handle but the magazine (0.5 mm voxels), the handle alone (the index's and middle's nearest), its neck,
shaft and latch ahead of the T bar (their clearance from the two fingers) and the receiver, by rays straight up, at every 5 mm of the
handle's 70 mm pull.

    leverfit <dump> v.bmp 0.292,0.288,0.9,0.9,0.3,0.4 apart=16.4,-15.6,-14.4,-16.8 w=1 slim=1 onlever=1 vfit=1

| the V, mm | in the gun, at most | index to the handle | middle to the handle | neck, shaft, latch clear of the index, the middle | the receiver, most in at any pull |
| --- | --- | --- | --- | --- | --- |
| today's numbers at 1.15, slim 0.88 (the word off) | 0.25 | 0.50 | 0.50 | 2.50, 1.80 | 0.28 (pulled 20 mm) |
| today's numbers at 1, slim 1 (the word on, f257de6) | 2.75 (the index) | 2.25 into it | 1.12 off it | 0.50, 1.41 | 2.07 (pulled 20 mm) |
| refitted, at 1, slim 1 (the word on) | 0.25 | 0.50 | 0.50 | 2.92, 1.80 | 0.00 |

0.25 mm is the surface's own voxel and 0.50 the voxel beside it: today's fit by these measures (its own words then: the shaft "1.5
and 1.9" mm clear). The bounds of the search and of l10: nothing past 0.25 mm, each finger within 0.5 mm of the handle, 1.5 mm or
more clear of its neck, shaft and latch, the receiver 0.3 mm in at most. The refit turns the index 7.5 degrees more towards the
thumb (16.4 to 23.9) and curls it 0.01 less (0.292 to 0.282), the middle 0.5 degrees more away (-15.6 to -16.1) and 0.01 more
(0.288 to 0.298); the ring, the little finger, the thumb (0.30) and the spread (0.4) are today's. 28158 of 281385 Vs were tried
before it. Pictures (leverfit's four sides, close up), made from the main checkout's dump into the worktree's build\:
`lever_v_today.bmp` (today's), `lever_v_today_at_1.bmp` (today's numbers at the word's posing), `lever_v_word.bmp` (the refit).

**The belly magazine** (pouch.cpp's hold, FingersOnMagazine at share 1 and the thumb pressed on 15.49 degrees; each glove vertex's
depth in the magazine, 0.5 mm voxels; magfit's limit 1.5 mm):

| mm into the magazine | thumb | index | middle | ring | little |
| --- | --- | --- | --- | --- | --- |
| today's numbers at 1.15, slim 0.88 (the word off) | 0.96 | 0.25 | 0.25 | 0.25 | 0.75 |
| today's numbers at 1, slim 1 (the word on, f257de6) | 1.12 | 0.25 | 0.25 | 0.25 | 1.75 (2 vertices past 1.5) |
| the little finger's curl 0.156 to 0.150 (the word on) | 1.12 | 0.25 | 0.25 | 0.25 | 0.75 |

Easing the little finger's curl by 0.006 is all it takes (at 0.151 it is still 1.12 mm in; below 0.141 it lifts off the magazine).
The thumb sits 0.16 mm deeper than today's, its numbers untouched (the narrower palm). By magfit's own measure (1 mm voxels over
each finger's parts) the little finger is 1.5 mm in, as today's; the index and the ring 1.5 (today's 0.5: one voxel deeper, at its
limit).

**The right glove** is posed at width 1 with its fingers whole and takes the left's numbers for both holds, mirrored (its place on
the handle `handpose::Mirror(reload::kOnLever)`, its magazine hold pouch.cpp's `MirrorHold`). Measured the same ways by the mirror
(the gloves are one model mirrored: the left glove against the gun, or the magazine, mirrored in x):

- its V by today's numbers: the index 2.25 mm into the handle's neck (2.75 mm into the gun), the middle 3.00 mm off the handle, the
  receiver 1.97 mm in at a 25 mm pull. The left's width-1 numbers do not fit it as they stand, the rifle not being its own mirror
  image: the index comes off the neck (0.50 mm from the handle), but the middle goes 1.75 mm into the gun, 2.06 mm off the handle,
  and the receiver 1.72 mm in at a 15 mm pull. A V of its own would be fitted against the gun mirrored (leverfit `vfit=1`);
- its belly magazine by today's curls: the little finger 1.75 mm in (the thumb 1.12, the rest 0.25), as the left's at width 1;
  leftlike.h's curls would put it 0.75 mm in, as the left's.

That is the right as it has been drawn all along, and it is not changed here: the word is the left's, and every fitted grip of the
right stays as it is. For the owner to decide after a look (section 11).

## 5. The offline checks (tools/leftliketest.cpp)

`leftliketest [dump folder]` (from the project folder or the worktree: it reads src for l5's recorded holds, l7, l9 and l10's belly
hold; the dump folder read only). 19 checks, all passing with the main checkout's build\ as the dump folder (13 without it: l4 and
l10 skipped):

- **l1 word off**: leftlike's numbers; Pose at them bit for bit Pose at today's (3000 hands); handpose's own slim 0.88; the cuff on
  the forearm at every share of the handguard as before (1.0750 across with none), the identity exactly with the word; the hand's
  cuff bones the forearm's.
- **l2 mirror**: 3000 hands, 600 of them with numbers not finite: the right glove as drawn, in the left's layout, bit for bit the
  left with the word, all 23 bones (5 too; the cuff bones the identity).
- **l3 winding**: every bone the left draws with the word rigid (worst determinant 2.3e-4, orthonormal 1.6e-4): the hands, every
  table through SkinTable and blended half way onto a relaxed hand, the grenade launcher's tables rebased. Nothing is mirrored, so no
  face turns inside out and the culling needs nothing.
- **l4 surface** (both gloves of the dump; skipped without it): each left vertex, the watch aside, to the right's surface mirrored:

  | | with the word: median, 90%, most | today's (1.15, 0.88) |
  | --- | --- | --- |
  | relaxed | 0.82, 2.35, 5.12 mm | 1.91, 4.08, 7.60 |
  | pointing | 0.84, 2.31, 4.97 | 1.78, 3.90, 7.82 |
  | half closed | 0.82, 2.31, 5.08 | 1.86, 4.04, 8.42 |
  | a fist | 0.85, 2.29, 4.97 | 1.66, 3.81, 7.82 |

  With the word the left is as close to the right's mirror image in every pose as the two meshes are as made (0.79, 2.32, 5.10).
- **l5 tables**, **l6 M320**: section 4.
- **l7 wiring**: hands.cpp reads the word once a frame and poses by it everywhere, grip.txt's width only where the word is off; the
  left's V and belly magazine by leftlike.h's numbers with the word, the right's two calls with today's; the right glove's table
  lines main's (SkinTable on bare skin only), the grenade launcher's tables skinned for the left only; hands.cpp's own numbers for the
  two holds the ones l10 measures; skin.cpp's reader, setter, reset and list; skin.h.
- **l8 time**: section 3.
- **l9 listed** (src\magposes; skipped without it): every hand table declared there (44 today, in 49 files) is in the test's list,
  so l3 and l5 check it; of the list's 54, the widened are today's 25 and no other. A table fitted since and not listed, or listed
  and widened, fails it (section 10). After the merges into int-1209 of 2026-12-09: 59 tables in 64 files, the list's 69, the
  widened today's 25 and 13 fitted since on the old glove (the AS Val's lever from below and the twelve magazines held by their
  base), each named on a line of its own: l9 fails till they're fitted again (section 12), as wanted. Outside src\magposes (src\*.h
  and src\*.cpp) every hand table declared is one it knows (18: the knife's and the machete's holds, the mortar's two hands, the
  M320's carry and the game's three of its reload in m320.cpp, the pistol's eight, the launcher case's, the shell's pinch), the
  knife's, the machete's and the mortar's right hand rigid; none in src\javelin.h or src\asvalrows.h.
- **l10 holds** (the M416's and the gloves' dumps; skipped without them): the V and the belly magazine of section 4a, with the word
  and without, each within the fit's bounds; today's numbers at the word's posing printed beside (outside them: the review's
  finding).

## 6. The pictures (no game needed)

`handview` draws each pose from four sides. New: `hand=r mirror=1` draws the right glove posed by `PoseRight` with the left's pose
rows, seen in a mirror and from the left's sides, tile for tile against the left. Made from the main checkout's dump (read only)
into the worktree's build\:

- `left_now.bmp`: `handview <dump> left_now.bmp w=1.15 p=1 <poses>` (today's left);
- `left_new.bmp`: `handview <dump> left_new.bmp w=1 slim:1 p=1 <poses>` (the left with the word);
- `right_mirrored.bmp`: `handview <dump> right_mirrored.bmp hand=r mirror=1 w=1 slim:1 <poses>`;
- `gloves_side_by_side.png` (the back of the hand, then first person) and `gloves_side_by_side_palm.png` (the palm, then the thumb's
  side): for each pose a row, in each group today's left, the new left, the right mirrored.

The poses: relaxed, pointing, half closed, a fist, spread 0.7. In the palm view today's left has visibly thinner fingers on a wider
palm; the new left has whole fingers on the glove's own palm, as the right mirrored. The watch stays on the left.

handview's finger-clipping numbers (how deep a vertex of one finger sinks into the next finger's capsules, mm; index-middle,
middle-ring, ring-little):

| | today's left | the new left | the right, mirrored |
| --- | --- | --- | --- |
| as made | 10.9, 3.4, 10.5 | (the same mesh) | 10.2, 4.8, 9.4 |
| relaxed | 1.4, -5.5, 2.1 | 7.4, 0.6, 6.4 | 7.3, 1.1, 5.3 |
| pointing | -1.9, -2.4, 3.3 | 1.5, 3.7, 8.8 | -4.1, 3.0, 7.2 |
| half closed | 2.8, -3.7, 1.9 | 8.5, 1.8, 6.5 | 8.3, 2.7, 5.1 |
| a fist | 3.0, -2.4, 3.3 | 9.9, 4.8, 8.8 | 7.4, 3.0, 7.2 |

Against today's left, the new left reads 3.4 to 7.2 mm deeper on every pair: today's fingers are slimmed to 0.88 and spread apart by
the 1.15 palm, which is the look being taken away. Against the right mirrored (the design's bar: "no worse"):

- relaxed and half closed, within 1.4 mm on every pair: index-middle and ring-little 0.1 to 1.4 mm deeper, middle-ring 0.5 and 0.9
  shallower;
- **pointing and in a fist it is worse on some pairs**: index-middle pointing 1.5 against -4.1 (5.6 mm deeper), in a fist 9.9 against
  7.4 (2.5); middle-ring 0.7 and 1.8 deeper; ring-little 1.6 deeper in both. The thumb into the index in a fist: 6.7 against 2.8.

The bones are the right's mirrored bit for bit (l2), so these differences are the two meshes', not the posing's: each number is the
one deepest vertex, and each glove's capsules are made from its own vertices (the left's middle finger's first capsule has a radius
of 16.3 mm, the right's 14.1; the deepest left vertex index-middle in a fist sits wholly on the index's first bone, the right's on the
middle's: the weights at the knuckles differ). The surfaces themselves stay as close posed as made (l4: median 0.85 mm, the most
5.1 mm in every pose). So the bar is met in relaxed and half-closed hands and missed by up to 5.6 mm on single vertices pointing and in
a fist, where only the meshes differ. Whether any of it shows is for the films; if it does, the cure is stage 2 (the right's own mesh
on the left), not the posing.

Fixed on the way: handview's `SegmentDistance` gave NaN (0/0) for a vertex beyond a capsule's end, so such vertices were left out of
every clipping number before (and the capsules' radii sorted with NaNs among them). The numbers above are with the fix; older
handview numbers in other notes were made without it.

## 7. The tests

Built in the lane's worktree (Ninja, 32-bit Release, the main checkout's build\_deps read only): every target rebuilt from clean at
f257de6 (428 steps, bf3vr.dll and every test), no compiler or linker warning, as at main's state (424 steps, none). After the
review's fixes `tools\make.bat all` rebuilt 13 steps (bf3vr.dll, leverfit, leftliketest, buildinfotest), again with no warning.

Every build\*test.exe but xrtest and playtest, run from the worktree's root at Idle priority while the game ran, after the review's
fixes: three full runs of the 99. All 99 pass. The only failures in the three runs were wall-clock bounds under the load of a run
beside the game, each test passing when run again on its own, and none of them is code of this lane:

- viewturntest's 16e (the body lock, 3.36 microseconds a call against 2; alone 0.69), grasptest's 26 and 26m (1e5 updates in 64 to
  83 ms against 50; alone 29 to 33), mountguntest's v8 (a per-view upload in the seat; alone within its bound), knifetest's T (a swing
  3.2 microseconds against 2; on its retry and alone within). Their sources: tools/viewturntest.cpp, tools/mountguntest.cpp,
  tools/knifetest.cpp, and grasptest's freeplaces.cpp, pouch.cpp, m320.cpp and handpose.cpp, none changed here.
- bodytest reads build\bodytest_points.bin (gunbodyfit's output), which a fresh worktree's build\ does not have: without it 5 of its
  216 checks fail (the gun bodies' mesh checks skipped, the M249's at rest with them), at main's state as here, which is what the
  first round counted as its one failure. Given the main checkout's file (read only), 216 of 216; copied into the worktree's build\,
  it passes as it runs.

leftliketest 13 of 13 without the dumps (l4 and l10 skipped), 19 of 19 with the main checkout's build\ as its dump folder.
knifehandtest's S1 reads the cuff line by its text, so its string follows the line (`LeftWidth()`); weaponwordstest's w2 reads 245
handlers from skin.cpp (244 at main's state), none taking another word's line; stretchtest, collidetest, leverfingerstest, twintest
and m320test pass as before.

## 8. In the game

Nothing of this has been run in the game: the owner was playing, and build\ is his. After he is done and the game is closed:

**By pictures, nobody in the headset** (the main session, after installing the DLL):

1. Back up build\weapon.txt with `tools\weaponkeep.ps1` (WkStart), pouch.txt and arms.txt with their SHA1s. Start BF3 once (Steam,
   PLAY CAMPAIGN, `tools\resume.ps1 -Stereo`); LOAD LAST CHECKPOINT on a Marines' gloved level with the M416 (Swordbreaker or
   Uprising).
2. Through WkPut: `standin 1`, `forceheadless 1`, `stretchcheck 1`; each line on file over 300 ms, its log line seen.
3. Both hands side by side: the knife up with no gun in hand (empty hands, on by default); the stand-in's left glove sits at the
   right's mirror image across the head's middle, fingers relaxed. `burstnow 4 2` (build\eye_burst_N.bmp, moved out at once as
   `tools\mh50.ps1` does); then `leftlikeright 0`, its log line, burst again; take the line out. The left glove in the left eye
   against the right glove in the right eye, mirrored: palm width in pixels within 3%, the fingers' thickness, the knuckle row. The
   watch on the left only is expected.
4. Head moving: step 3 with `headwave 30 2` and `burstnow 16 2`.
5. The wrist seam: the rifle back in the stand-in's hand; build\arms.txt `test bend 60 0 0`, `test bend -60 0 0`,
   `test bend 0 30 0`, `test bend 0 0 80`, `test guard`, a burst each, both eyes, the word on and off. No gap or black sliver at
   the cuff, the forearm round.
6. The fitted grips, `burstnow 16 2` through each, the word on and off, both eyes: pouch.txt `test 1` (the belly magazine: its
   thumb moves 4.3 mm); `heldtest 4` and `heldtest 3` on the Mk11 (a widened lever) and on an M16A4 or M4A1 where a save has one;
   `m320test 7` (the rim's pinch and the carry); `shelltest 1` on an M1014 level; `rockettest 4` on a SMAW level. No pad inside its
   part, none floating, no jump of the palm's width in the blends, no black slivers, no stretch lines in the log. The M416's charging
   handle with the left on it: no stand-in reaches it (`pull 30` moves the handle alone; the V goes on at a real grab,
   `reload::HandleSide()`), so its pictures are leverfit's (section 4a) and its film is the owner's look below.
7. Dima and the bare levels: Comrades from a save, step 3; Semper Fidelis, steps 3 and 5 (only the left forearm's width should
   differ between on and off).
8. `tools\selftest.ps1` once; 72 fps in the log.
9. Hand-over: WkBack (weapon.txt byte for byte by SHA1), the other files back; `standin 0` and the log's "Stand-in hand: off". Send
   the owner step 3's pair and step 6's sheets, with the offline pictures of section 6, before it goes in.

**The owner, in the headset** (after the install, the game closed): both hands up, open, then fists, then pointing: mirror images in
thickness, palm and knuckles? (The left keeps the game's watch: does he mind it?) Take the handguard and let go a few times: the left
palm never swells or shrinks. A belly reload, then an Afghan reload or a lever on a gun with fitted hands (the Mk11's handle, an AK's
lever): the fingers on the parts, not in them; the belly magazine's little finger on it. The M416's charging handle pulled all the
way back with the left hand and let go, a few times, looking with one eye and then the other; then `leftlikeright 0` and again: the
index and middle round the T bar, touching it, its shaft between them with room, through neither (as fitted 2026-10-31), the same
with the word on and off. Bend and turn the left wrist and look at the cuff: no gap. Anything off:
`leftlikeright 0` in build\weapon.txt gives the old left back at once (its posing: the holds fitted again later that day stay whole
with it, section 13).

At release: one CHANGELOG line and one README line ("`leftlikeright 0` in weapon.txt gives the old left glove back", with the holds
fitted again for the new hand drawn as they are: section 13).

## 9. Stage 2 (approach A), not built

Only if the owner still sees a difference after this. Hide the left glove and draw the right glove's geometry mirrored on the left's
bones: in the colour pass the right's runs again under mirrored faces, with the palette's entries 23-44 the left's bones times the
mirror and a mod-owned copy of the right's vertices with the bitangent's sign (position.w) negated; the left's runs and the watch's
left out; the gloves' and body's depth passes the same way. It costs new depth copies in three passes an eye, the right's texture
half shown mirrored, the watch lost (or drawn apart), about 10 DrawIndexed an eye instead of 3 and 3850 more triangles, every draw
path covered (DrawArms, DrawLauncherRig, PlaceOnRig, WithScissor, empty hands, the knife, the throw; never under t_capture), the
index and vertex buffers, the rasterizer and both constant buffers restored, and Dima studied apart. With the posing fixed it gains
only what the meshes differ by (section 2: 0.8 mm median, 5 mm at most, and the knuckle weights of section 6).

## 10. Merge notes

This lane touches hands.cpp (the posing places of section 3), skin.cpp (the word's state, reader, reset, list, accessor; no draw),
skin.h (one declaration), CMakeLists.txt (one target, after twintest), tools/knifehandtest.cpp (its S1 reads PlaceForearms' cuff line,
now with `LeftWidth()`), and adds src/leftlike.h, tools/leftliketest.cpp, tools/leverv.h and this note; tools/handview.cpp gains
`mirror=1` and the SegmentDistance fix, tools/leverfit.cpp `slim=`, `apart=`, `onlever=1` and `vfit=1`. None is another lane's
file. Expect textual conflicts only in hands.cpp's left fingers (if a lane adds a blend there) and in skin.cpp's reader; against
lane-magbase-1209's a9975e5 the hunks near `OnTheLever(t, fingers);` stay apart (unchanged lines between them, the call itself
untouched here).

- **lane-magbase-1209** (its a9975e5, read in its worktree): its twelve base-grip tables (src/magposes/<gun>_base.h) are fitted by
  magfit at `kWidth` 1.15 through `handpose::PoseJoints`, which has no slim of its own: it poses with handpose's slim, 0.88 unless
  `handpose::Tune("slim", &one, 1)` sets it. Each table's palm reads width 1.1501. With the word on, a widened table blended into the
  left's fingers goes through SkinTable and sits up to 6 mm off its fit (section 4). Fit them at the glove's own width with the
  fingers whole: magfit's `kWidth` 1 and `const float one = 1.0f; handpose::Tune("slim", &one, 1);` before any posing. Each table is
  then rigid, SkinTable gives it back bit for bit, the word draws it exactly as fitted (with the word off it is drawn as the 33 rigid
  tables are today). Blend it through hands.cpp's `onSkin`; list each in leftliketest's `kShipped` (and stretchtest's). l9 holds the
  merge to this: a table in src\magposes missing from `kShipped`, or in it and widened but not one of today's 25, fails it, whichever
  lane goes in second.
- **lane-grenadehand-1209**: a grenade grip in the left hand is either finger numbers posed by hands.cpp (Pose at `LeftWidth()`,
  slim from the word) or a table blended through `onSkin`. Never `handpose::Pose` with `g_leftWidth` or the default slim directly.
  As merged on int-1209: its M67 grip (grenaderows.h `kHandLeft`, joint numbers) was posed by `PoseJoints` at grip.txt's width and
  then drawn through `onSkin`; it is posed at `LeftWidth()` now (with the word the same hand within 0.001 mm, every bone rigid; with
  `leftlikeright 0` its numbers exactly), and l7 counts `PoseJoints` calls with `g_leftWidth` as it counts `Pose`'s. Its pin hook
  (`BendFingerJoints` on the posed left) follows the posing by itself. Its hold and ring on the palm and index are taken off the
  glove's widening and slimming as handpose puts them on (grenadedraw.h `HandBone`, handpose::RigidBone): with the word the bones are
  rigid already and come through as they are; with `leftlikeright 0` the review of int-1209 found Rigid alone left the hold 83 mm
  and the ring 67 mm off (the 1.15 palm widened about the hand's middle, the index slimmed about its knuckle), now 0.01 mm at most
  (grenadetest q2, i2). Its fit (tools/grenadefit.cpp, not built) is to be made at width 1 with the fingers whole, as the base grips.

## 11. Open questions

1. The watch, the texture and the vertex colours: whether "awkward" took in the watch (it stays: it is the game's left glove); the
   left paints from the texture's other half (u 0.5 to 1.0, the right's 0 to 0.5: section 2). Whether the halves differ is not
   knowable without the texture; stage 2 if he still sees a difference. Of the design's other stage-2-only points the watch's runs
   and the cracks are settled (section 2); the colour pass's depth test (EQUAL or LESS_EQUAL) needs the game.
2. The fitted grips' contacts after SkinTable: the shifts are known (section 4), not the pads' gaps against each part. The belly
   magazine's opposed thumb (4.3 mm) has been played at width 1 on the bare levels, never seen on gloved ones. The films decide.
3. The bare levels lose the left forearm's 1.075 widening too: filmed in step 7, not yet seen.
4. Dima: whether his two hands are mirror images is not measured; his left follows his own mesh at 1 and 1.
5. Pointing and in a fist single vertices of the left read up to 5.6 mm deeper into the next finger than the right's mirrored (section
   6): the meshes' own (the bones are the same), so the design's "no worse than the mirrored right" holds relaxed and half closed and
   not there. Seen only in the films; stage 2 would cure it, the posing cannot.
6. The fallback for a number not finite (hands.cpp) leaves `apart` as it came (as before this lane): a lever V not finite would still
   pose the left not finite there. Never seen; noted only.
7. The right glove's two holds made of finger numbers (section 4a), measured by the mirror: today's numbers at its own width 1 put
   the index 2.25 mm into the M416's charging handle's neck and the belly magazine's little finger 1.75 mm into it. As it has always
   been; not changed here (the word is the left's). leftlike.h's magazine curls fit the right as they fit the left (0.75 mm); its V
   would need one of its own (the left's width-1 V puts the right's middle finger 1.75 mm into the gun). The owner's call, after a
   look with the right hand on the handle and a belly magazine in it.
8. The grenade launcher in the right hand: its tables as made on a width-1 palm squash the pinch by 1/1.15 across (section 3, point
   4), as always; not changed here.

## 12. The new hand as the default (2026-12-09)

The owner, about 10:30 on 2026-12-09, after seeing the left posed as the right: "Well this new hand has to be the default now". So
every glove the mod draws, left and right, gloved and bare, is drawn at the glove's own width with its fingers whole while the word
is on (the default), and the old left (its palm 1.15 across, its fingers at 0.88 of their width) is drawn only where `leftlikeright
0` asks for it, posed bit for bit as before (its fitted tables as they are: since section 13's refit the 25 fitted again are drawn
whole with it too).

### What changed in the code

- `handpose`: an unspecified slim (a `Fingers`' 0, `PoseJoints` with none) is all of it now (`g_slim` 1, was 0.88). The old 0.88 is
  `leftlike::kOldSlim`, given outright where the word is off: `leftlike::Slim(false, 0)` is 0.88 (it was 0, which handpose read as its
  own 0.88), and every place that poses the old left passes it (the free fingers' else, `KeepOutOfGun`'s spheres, the fallback, the
  stand-in, the M67's grip in the left hand). leftliketest l1 and l12 pose each of them both ways, with handpose's own slim pinned
  at the old 0.88 through `handpose::Tune("slim", ...)` for the old calls: bit for bit.
- A player's own files as before: grip.txt's `leftwidth` is the old left's width with the word off; freehands.txt's `rightwidth w
  s` poses the right as it says, and a width or slim set there (not 1 1) keeps the right's fitted tables as made, as before
  (`leftlike::WholeRight`, `leftlike::SkinRightTables`).
- The right glove (`RightGlove`, the update's grenade launcher block): with the word and at `rightwidth 1 1` its flipped fitted
  tables (a held gun's magazine, a handle on the gun's middle, the lid, the belt's pinch, a shell's pinch) and the grenade launcher's
  go through `SkinTable` as the left's do, and its belly magazine closes by leftlike.h's curls (`FingersOnMagazine(..., wholeRight)`).
  On bare skin the held and shell tables go through `SkinTable` either way, as before. This undoes the review's choice of section 3
  (the word the left's alone), by the owner's word: the new hand is both hands' now.
- The bare left's shell pinch off the rig (`barehold 0`, the bare hand's own bones): through `SkinTable` with the word. Relative to
  its own widened palm alone its fingers had been drawn at 0.77 of their width (the slimming over the palm's 1.15).

### Every place a hand is posed, with the word on (before this change, after it)

| Place | Hand | Glove or skin | Before | After |
|---|---|---|---|---|
| Free fingers (`Update`, `skinLook`) | left | both | width 1, whole | the same |
| `KeepOutOfGun` spheres, the fallback | left | glove | width 1, whole | the same (word off: 0.88 given, bit for bit) |
| The stand-in | left | both | width 1, whole | the same (word off: 0.88 given, bit for bit) |
| The M67's grip | left | both | `PoseJoints` at width 1 with handpose's 0.88, then `onSkin` (whole within 0.001 mm) | width 1, whole outright |
| A held gun's tables, the rocket case (`onSkin`) | left | both | width 1, whole (SkinTable) | the same |
| The grenade launcher's tables | left | glove | whole (SkinTable before the blend) | the same |
| The shell pinch on the bare hand off the rig | left | skin | as made on its own palm: fingers at 0.77 | whole (SkinTable) |
| The pistol's holds, the knife's hold, the M224 | left | both | the game's or rigid fits | the same |
| Free fingers (`PoseRight`), `KeepOutOfGunRight`, the knife and empty hands | right | both | width 1, whole | the same |
| The M67's grip (flipped) | right | both | width 1, whole | the same |
| The belly magazine's curls | right | both | today's numbers on the whole glove (the little finger 1.75 mm in) | leftlike.h's (0.75 mm) |
| The V on the charging handle | right | both | today's numbers | the same (open question 7) |
| A held gun's tables, a shell's pinch (flipped) | right | glove | as made: palm 1.15, fingers 0.88 | whole (SkinTable) |
| The same on bare skin | right | skin | whole (SkinTable) | the same |
| The grenade launcher's tables | right | glove | as made on a width-1 palm: the pinch squashed by 1/1.15, fingers at 0.77 | whole (SkinTable), drawn as fitted |
| The game's own hands (handguard, pistol grip, knife, launchers' grips) | either | both | rigid | the same |

leftliketest l11 walks each of these paths for both hands with the word and fails if any bone's determinant is off 1 by more than
1e-3: all of them within 2.3e-4.

### The fitted tables drawn whole, against what they hold (tools/wholefit.cpp)

The 25 tables fitted on the old left glove are drawn through `SkinTable` now in both hands. `wholefit <dump folder>` puts each, as
fitted and whole, on what it holds: a gun's table on the gun's collision shape (build\guns, without its moving parts) and those parts
from the gun's mesh dump (1 mm cells); the shell and the round on their own outlines (as tools/basegrip.cpp fitted them); the case
on its 44.5 mm cylinder (as tools/rocketfit.cpp). For each finger the deepest it goes, as fitted and whole, and how much further in it
goes whole (only what is in counts). The fit's own measure is printed beside its header's first line: on the four magazines it is the
same to the tenth of a millimetre, so the measure is the fit's.

A finger that goes more than 1 mm further in whole than as fitted (millimetres, as fitted, whole):

| Table | Hand | Finger | As fitted | Whole | Sinks |
|---|---|---|---|---|---|
| `kKh2002Fingers` (magazine) | both | index | -1.5 | -5.5 | 4.0 |
| `kM16a4Fingers` (magazine) | both | index | -6.5 | -8.5 | 2.0 (the thumb 1.1 in the left) |
| `kM4a1Fingers` (magazine) | both | index | -6.5 | -8.5 | 2.0 |
| `kM16a4LeverFingers`, `kM4a1LeverFingers` (T handle) | right | index | -1.9 | -2.9 | 1.0 |
| `kMk11LeverFingers` (T handle) | both | index | -3.3 | -6.6 | 3.3 (the right 3.0) |
| `kM240LeverOverFingers` | left | middle | -1.2 | -3.1 | 1.9 |
| `kPkpLeverOverFingers` | left | index | 1.0 | -1.5 | 1.5 |
| `kRpkLeverOverFingers` | left | thumb, middle | 0.3, -3.0 | -4.2, -5.3 | 4.2, 2.3 |
| `shellposes::kFingers` | both | index | -1.0 | -3.5 | 2.5 |
| `m320carry::kFingers` | both | thumb, index | -1.0, -1.0 | -2.6, -2.4 | 1.6, 1.4 |
| `rocketposes::kFingers` | left | little, thumb, ring | -2.5, -4.0, -3.6 | -4.4, -5.5, -4.9 | 1.9, 1.5, 1.3 |

The other 13 (the AEK-971's and the AK-74's, the AN-94's, the AKS-74u's, the Saiga 12K's, the M240's, the M249's, the PKP's and the RPK's levers
from under, the M249's from over, the G3A3's magazine, the KH2002's handle, the belt's pinch, the M16A4's and M4A1's handles in the
left hand, 0.4 mm) go in by 1 mm or less, most of them not at all (their fingers were clear and stay clear, or come out). On the magazines
the index's deepest is in the gun's own shape (its well), where the fit (on the magazine alone) never looked: as fitted it was 6.5 mm
in there already.

Not fitted again in this change: each of these grips would be a new hand in the game that nobody has seen, and their fitters still
fit on the old glove (`kWidth` 1.15 in magfit.cpp, rocketfit.cpp, basegrip.cpp, roundfit.cpp, gripfit.cpp). Since handpose's own slim
is all of it now, a fitter run as it is fits whole fingers on a 1.15 palm, neither hand: to fit one again at the new hand set its
`kWidth` to 1 (handpose's own slim is 1 already); to make an old table again exactly, `kWidth` 1.15 and `handpose::Tune("slim",
&old, 1)` with 0.88. magfit.cpp is lane-magbase-1209's file today and is not touched here. The Mk11's handle has no fitter (it is the
M4A1's moved, its header says), so its numbers above are the report. The right hand's numbers are the left's mirror image on the gun
mirrored about the part's middle (handmag's `MirrorHold`); the shell and the round are round their own line, the same for either
hand.

### The merged lanes' tables (int-1209, after the merges of 2026-12-09)

Merged into int-1209 the same day: the AS Val's three tables (lane-asval-1209), the twelve magazines held by their base
(lane-magbase-1209), the machete's hold (lane-machete-1209), the Javelin (lane-javelin-1209: no hand table of its own, its hands
the free fingers on its grips). The machete's hold is the game's own recorded hand made rigid (kniferows.h), drawn as recorded
either way. The AS Val's magazine and its lever from over (`asval.h`, `asval_lever.h`) are rigid too: `SkinTable` gives them back
bit for bit, so they sink nowhere by construction (wholefit measures 0.0 on both, either hand). The AS Val's lever from below
(`asval_lever_under.h`) and the twelve base tables were fitted on the old glove: widened, drawn whole through `SkinTable`, measured
here.

wholefit's rows for them: the AS Val's on its collision shape (`gunshape <dump folder> <folder>\guns\asval.bin 0.003 15012 1 0,3`,
shaperecipes.h's row: 48 x 93 x 358 cells) and its parts 0 and 3 from the dump; each base table on its magazine (the magazine's draw
and its other draws as tools/magbase.h puts them together, magbasetest's rows, 1 mm cells) with the gun's shape round it, the
magazine seated in the well, the right hand mirrored about the magazine's middle (`handmag::MirrorHold`, the Saiga's at -2 mm); and
on the magazine alone, as a fresh one from the belly is held. The fit's own measure (on the magazine and its other draws, as magfit
measures it), printed beside each header's first line, is the same to the tenth of a millimetre on every finger of the twelve; three
palms differ (the RPK's and the M4A1's 0.4 mm deeper here, the Mk11's 1.0: not looked into).

The most sunk finger drawn whole (mm further in than as fitted; left, right; the magazine alone):

| Table | Left | Right | Alone | wholefit |
|---|---|---|---|---|
| `kAsValLeverUnderFingers` | 0.0 (the thumb comes out, -1.3 to +3.2) | (a fist: no table) | | as it is |
| `kAn94BaseFingers` | 5.3 (little) | 5.0 (little) | 5.3 | SINKS |
| `kG3a3BaseFingers` | 3.0 (little) | 2.6 (little) | 3.0 | SINKS |
| `kKh2002BaseFingers` | 2.0 (little) | 2.0 (little) | 2.0 | SINKS |
| `kM16a4BaseFingers` | 1.8 (index) | 1.4 (little) | 1.8 | SINKS |
| `kAk74BaseFingers` | 1.2 (thumb) | 1.0 (thumb) | 1.2 | SINKS |
| `kRpkBaseFingers` | 1.2 (thumb) | 1.2 (thumb) | 1.2 | SINKS |
| `kAek971BaseFingers` | 1.0 (ring) | 0.8 (little) | 1.0 | SINKS (left) |
| `kAks74uBaseFingers` | 1.0 (little) | 1.0 (thumb) | 1.0 | SINKS (left) |
| `kUmp45BaseFingers` | 1.0 (thumb) | 0.6 (middle) | 1.0 | SINKS (left) |
| `kSaiga12kBaseFingers` | 1.0 (palm) | 1.0 (palm) | 1.0 | SINKS |
| `kM4a1BaseFingers` | 1.0 (thumb) | 0.6 (palm) | 1.0 | as it is |
| `kMk11BaseFingers` | 0.8 (index) | 0.0 | 0.0 | as it is |

The field is read at the cell a point falls in (no blending between cells), so on the magazines' 1 mm cells a sink of 1.0 is one
cell's step, and whether it counts as more than 1 mm (SINKS) is decided by rounding in the last bit: the AEK-971's, AKS-74u's,
UMP-45's and Saiga's, and the AK-74M's right, are on that line; the AN-94's to the RPK's clearly over it. On the magazine alone the
most sunk is the left's amount on every one but the Mk11 (0.0; its left's 0.8 is the index on the gun round the magazine): the
fingers go into the magazine itself. The fitter of each: `tools/magfit.cpp base` (docs/research/mag-base-grip.md section 3 has each gun's line); the AS Val's lever
from below `magfit ... AsValLeverUnder ... under` (docs/research/as-val.md); each at the glove's own width with the fingers whole
(`kWidth` 1, `handpose::Tune("slim", &one, 1)`), as section 10 asks. With all 13 fitted again l9 passes. The ten base tables
flagged are seen at every reload of those guns: with `magbase` on (the default) a fresh magazine from the belly is held by its base.

### Found on the way: the collision of the new hand

tools/collidetest.cpp had posed the free left glove as the old left (1.15, the fingers at handpose's own 0.88), while `KeepOutOfGun`
has posed the spheres with the new hand since the word came in. Posed as the game poses it now (width 1, whole), one scenario fails:
"slide up over the top edge" reverses its correction twice within five frames (bound 1), the glove's height off the hand going +0.6,
-0.6, +0.9 mm as the palm slides up the receiver's side towards the edge. `collidetest oldhand` poses the old left: every scenario
passes, as before. The flutter is in the game since the word came in; the collide solver is not changed here (open question 9).

### Open questions, again

7. (Above) The right's V: still today's numbers (the index 2.25 mm into the M416's charging handle's neck on the whole right glove).
   Its belly magazine now takes leftlike.h's curls with the word.
8. (Above) The grenade launcher in the right hand: whole with the word at `rightwidth 1 1` now, drawn as fitted.
9. The new hand's collision flutter at the receiver's top edge (collidetest, above). Answered in section 13: fixed, both hands.
10. The 12 tables above that sink more than 1 mm whole, to be fitted again at the new hand, each filmed before it goes in; and the
    13 the merged lanes fitted on the old glove (the AS Val's lever from below, which sinks nowhere, and the twelve base tables, ten
    of them over the line), to be fitted again the same way: l9 fails till they are. Answered in section 13: all 25 fitted again
    (pictures, not films: offline only), l9 passes.

## 13. The fitters on the new hand, the tables fitted again, the flutter (2026-12-09)

### The fitters

`tools/magfit.cpp`, `rocketfit.cpp`, `basegrip.cpp`, `roundfit.cpp`, `gripfit.cpp` and `leverfit.cpp` fit the new hand by default now:
the glove's own width (1) with the fingers whole. `oldhand` among the arguments gives the old glove (the palm 1.15 across, the fingers at
`leftlike::kOldSlim`, 0.88) and remakes the old tables bit for bit: checked against the tools as they were before the word came in
(cf8f4a4^): rocketfit `pick 20 6 0.020`, magfit's AS Val lever from below (`AsValLeverUnder ... under`, also the committed table),
roundfit `pick 20 5 0.0125` with `base 0`, basegrip's fit A (12 starts, all six outputs), gripfit's and leverfit's default runs.
`tools/knifegrip.cpp` poses the right glove by its own recorded joints, no width: unchanged. (The committed `rocketposes.h` of 11-05
isn't remade by either tool: handpose changed since.)

Each table fitter that wrote a widened table has a `refit` now, on the shared `tools/refit.h`: the table as fitted on the old glove is
drawn whole (SkinTable), and each finger that went further in, or off what it touched, is bent at its three joints (16 degrees each way in
2 degree steps, then a quarter) and swung (8 each way) by the least that puts no part (the palm, each finger's knuckle and three parts)
more than 1 mm further into what it holds than as fitted, each part that touched (0.5 mm or nearer) within 0.5 mm of where it was or of
the surface; the whole hand moves (6 mm at most) only when the palm or the knuckles, which no bend helps, break those rules. The header
is written again in place, its origin comment kept and a note added with the numbers (as fitted / drawn whole / now, the most any joint
changed). The commands: `magfit <dump> <out.bmp> <draw> <frame> <bone> 0 <name> <header> refit <header> [shape <gun.bin>] [parts <bones>]
[mirror <x>] [add ...]` (each table's line: the header's note and `wholefit`'s list), `basegrip <build> <out folder> refit <header>
[shell12g]` (the 40 mm round's carry, the shell's pinch), `rocketfit <dump> <out.bmp> refit <header>` (the launcher case's hold).

### The tables

How far each sank drawn whole past where it was as fitted on the old glove, before and after (mm, its deepest part), and the most any joint
changed (degrees); every part that touched as fitted touches after:

| Table | before | after | most changed |
|---|---|---|---|
| kKh2002Fingers | 4.0 (index) | 0.1 | 4.00 (the index's swing) |
| kM16a4Fingers | 2.0 (index) | 1.0 | 2.50 (little; the hand 0.25 mm) |
| kM4a1Fingers | 2.0 (index) | 1.0 | 2.00 (little; the hand 0.45 mm) |
| kM16a4LeverFingers, kM4a1LeverFingers | 1.0 (index) | 0.0 | 1.75 (the index's knuckle) |
| kMk11LeverFingers | 3.3 (index; 3.0 the right) | 0.1 | 2.25 (index) |
| kM240LeverOverFingers | 1.9 (middle) | 0.2 | 5.00 (little: its second part back on the lever, 0.5 as fitted, 5.1 whole, 0.9 now) |
| kPkpLeverOverFingers | 1.6 (ring) | 1.0 | 4.00 (the ring's swing) |
| kRpkLeverOverFingers | 4.2 (thumb) | 0.9 | 2.00 (thumb) |
| kAsValLeverUnderFingers | 0.0 | 0.5 | 8.00 (thumb: 3.2 mm off the lever whole, back on it, -1.0 against -1.3 as fitted) |
| kAk74BaseFingers | 1.4 | 1.0 | 2.00 |
| kAek971BaseFingers | 1.0 | 1.0 | 1.00 |
| kAn94BaseFingers | 5.3 (little) | 1.0 | 0.75 (the hand 3.79 mm) |
| kRpkBaseFingers | 1.2 | 1.0 | 2.25 |
| kAks74uBaseFingers | 1.0 | 0.0 | 1.00 |
| kG3a3BaseFingers | 3.0 (little) | 1.0 | 4.00 |
| kKh2002BaseFingers | 2.0 (little) | 1.0 | 2.00 |
| kM16a4BaseFingers | 1.4 | 1.0 | 3.00 |
| kM4a1BaseFingers | 0.6 | 0.6 | 1.50 |
| kUmp45BaseFingers | 1.0 | 1.0 | 1.25 |
| kMk11BaseFingers | 2.0 (little) | 1.0 | 3.75 |
| kSaiga12kBaseFingers | 1.0 | 1.0 | 0.50 |
| shellposes::kFingers | 2.5 (index) | 0.9 | 1.25 (index) |
| m320carry::kFingers | 1.6 (thumb) | 1.0 | 1.00 (thumb) |
| rocketposes::kFingers | 1.9 (little) | 0.5 | 2.25 (ring) |

The Mk11's lever was made as a copy of the M4A1's fingers with the hold moved to its handle; the M4A1's rows as fitted again, copied the
same way, put the index 5.1 mm into this handle, 1.8 mm further than as fitted (4.5 and 1.6 the right), so it has this handle's own refit
(magfit, the Mk11's draw 12456@2214, frame 0, its part 3), the hold as it was. The 13 tables still widened sink 1 mm or less drawn whole and
are drawn as they are. `wholefit build\wholefit` after: 61 tables, none with a finger sunk more than 1 mm (33 sides before). leftliketest:
31 checks, none failed (l9: 13 widened, every one of that day's list; l8 times a widened table again, the carry's being rigid now).
stretchtest's s4 blends the Mk11's lever fingers with themselves turned a half turn: fitted again, the joint passes 5 cm between shares 0.35
and 0.5 (4.97 cm at 0.35, 7.3 at 0.5), no longer by 0.35, so s4 checks the finder at each share exactly where a joint is over the bound.
Pictures (as fitted on the old glove, drawn whole before, after; the fitters' own, outside the repo): one stacked picture per table.

Measured with the dumps (`magbasetest build\wholefit`, read only copies), three checks fail on the base tables, from the worktree's root
without the dumps skipped as before: b2 the AEK-971's thumb tip 45 mm above the plate (49 as fitted on the old glove; the bound 45) and the
Mk11's 43 (47), and b3 the Mk11's hand 1.4 mm into its gun's shape (1.0 as fitted; 1 mm of give). The thumbs are not moved by the refit:
the new hand drawn whole puts their tips that much lower (as the game has drawn them since the word came in); the Mk11's little finger was
2.0 mm further in than as fitted drawn whole, 1.0 after. Not changed here: to be fitted again by `magfit base` at the new hand if wanted.

### The word off on the tables fitted again (the review of int-1209)

The word off draws every fitted table as it is (`leftlike::Skinned` with it off), so since the refit the 25 above, rigid now, are drawn
with `leftlikeright 0` at the glove's own width with the fingers whole, on the old left's free hand (its palm 1.15 across, its fingers
0.88, its cuff and forearm 1.075): not the old look exactly on those holds, where the tables as first fitted (63a44be) had the palm
1.15 across and the fingers at 0.88 like the free hand. The review asked whether that shows a step or a crack at the wrist. Measured on
the gloves' own mesh (the dump, read only: leftliketest l13), the wrist straight (the solved forearm's frames the glove's own, the cuff
on them `CuffWiden(1.15)` as `PlaceForearms` puts it off the handguard), each table at its full share:

- **No crack.** The left glove has 1991 vertices, 535 places in the mesh with two or more at them, and at every one of those places all
  of them are weighted alike, so none comes apart however the bones are moved: 0.0000 mm apart, with the word on or off, on every hold.
- **The step at the wrist is the old look's own.** Across each edge of the wrist band (1359 edges whose two ends are weighted to the
  wrist's and the palm's bones alone, the palm's share differing), how far apart its two ends are moved by being moved differently: with
  the word off at most 0.97 mm on each of the 25 holds fitted again, 0.97 on the 21 holds rigid since before the word (the AKs', the
  AN-94's, the AKS-74u's, the RPK-74M's, the Saiga 12K's, the UMP-45's, the Mk11's and the belt guns' magazines, levers and lids,
  rigid as fitted from 2026-11-05 on, which the old look has drawn so all along), 0.97 on the old look's own free hand and 0.98 on
  the 13 tables still widened (drawn as made: as the 25 were before the refit, their wrist bones Pose's at 1.15 to the five places
  written). The most is on an edge 16.7 mm long whose palm share goes 0.34 from end to end: a taper over the band, not a ledge. It
  is the same size every way because the palm and the cuff are widened 0.075 apart every way: the free hand's palm 1.15 against the
  cuff's 1.075, a rigid hold's palm 1 against the same cuff. Only its sign changes on the 25: the palm a little narrower than the
  cuff where it was a little wider. With the word on: 0.003 mm at most (the cuff on the forearm the identity).

So the choice: the old tables are not kept; the texts say what the word gives (`leftlike.h`, skin.cpp's words list and its log line,
skin.h, section 3 above, leftliketest's header): the old left's own posing exactly, bit for bit (l1, l12), with today's tables as they
are, those fitted again drawn whole as the old look's rigid holds always were. l13 pins it: the 25 rigid with their wrist bones the
identity, drawn as they are with the word off and the same with it on, and on the mesh no crack and the step with the word off within
0.05 mm of the rigid holds', the free hand's and the widened tables', 0.05 mm at most with it on. The right glove with the word off
draws the 25 as made, flipped, as before: now whole on a palm of its own width against its unwidened cuff, where the tables as first
fitted put a 1.15 palm and fingers at 0.88 on it.

### The collision flutter (open question 9)

Not the palm: the thumb's tip (sphere 2, on bone 18) on the bevel of the receiver's top edge. As the hand slid up with the glove held out by
the thumb, `CatchUp`'s step along the surface turned up past the hand, then down as the thumb came off the edge: the glove up and down
0.4 to 0.7 mm a frame between the two (frames 48 and 50, counted twice; the old hand's does the same a frame earlier, once, alone: not
counted). The fix
(src/collide.cpp): with the hand sliding along the gun (moving more than 1 mm a frame, its move at least 60 degrees off the way to it,
turning less than half a degree a frame), catching up never takes the glove past the hand along the hand's move, nor further behind it
than it is; a slap (its move along the way to the hand) or a turning wrist as before. The reversal count also changed: a change now goes back
only if it goes back along the last one by more than 0.05 mm (half the shape's step); square across it (the thumb off the edge, the glove
settling 0.4 mm into the side 15 frames after it last lagged) it had been counted by the sign of a product under a micrometre. With the
solver as it was that changes no number in either hand (the new hand still failed). collidetest, every row compared at 0.1 micrometre:
the new hand's "slide up over the top edge" jerk 0.8029 mm to 0.5576, rev 2 to 0, pass; the old hand's (`collidetest oldhand`) jerk
0.7854 to 0.5289, rev 0; the other 24 scenarios of each hand and the right glove's 17 checks the same to the last digit.
