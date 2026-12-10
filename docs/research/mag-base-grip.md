# A magazine held by its base: the second magazine grip

Built 2026-12-09 on lane-magbase-1209 (from 1594f33). **Part 1 is built for twelve guns; nothing of it has run in the game
yet.** Everything below was checked outside the game, against the game's own meshes dumped earlier (the main checkout's
`build` folder, read only). Part 2 (the M416) waits for Part 1 to pass in the headset (section 10).

## 1. What the owner asked (2026-12-09)

His photos show a stick magazine held by its base in the fist: the floor plate in the palm, the thumb up one side, the
fingers up the other. He wants it as a second grip beside today's (the hand round the magazine's middle,
`src/magposes/<gun>.h`, which stays exactly as it is):

- A fresh magazine from the belly: held by its base, on by default, on every gun that has the grip, like the photos.
- The seated one taken out by hand (pulled off a gun with no magazine button, or taken straight down out of the well of
  one with it: the M16A4, the M4A1, the Mk11, the KH2002): by its base when the hand closes on its bottom, by its
  middle (the grip as before) when it closes on its upper middle.
- Either hand. The magnet (a magazine brought near the empty well flies home) works from the base grip.
- The Mk11 must have it.
- `magbase` in `build\weapon.txt`: on by default; `magbase 0` is today's behaviour exactly; `magbase 1 <split>`
  tunes the split.
- Part 2, the M416, only after Part 1 passes in the game.

## 2. What was built, file by file

- `tools/magbase.h` (new, header only): the geometry the fitter and its test share. The magazine's other draws added to
  its mesh (an AK's ribs, the Mk11's sleeve, the Saiga's shells), points over its faces, its floor plate (`FindPlate`),
  the glove's parts (each finger's three parts without the vertices its joints' bends pinch inwards), and a grip's
  measures (each part's height above the plate, the fist's bottom under it, the thumb's line and its tip behind the
  plate's front edge, which side of the magazine the thumb and the index are on).
- `tools/magfit.cpp`: a `base` mode (section 3). The middle grip's fit is untouched.
- `src/magposes/<gun>_base.h` (twelve, new): `k<Gun>BaseHold` (the seated magazine in the left glove's bind space),
  `k<Gun>BaseFingers` (the left glove's 23 bones) and `k<Gun>BasePlate` (the floor plate's middle on the gun's frame,
  the magazine seated), each with its fit's line. `src/magposes.h` includes them.
- `src/handmag.h/.cpp`: `Gun::baseHold`, `Gun::baseFingers`, `Gun::basePlate` (`WithBase` sets the three on a row),
  `Result::byBase` and `Result::baseShare`, a `base` argument on `HoldFor` and `GloveFor` (false: as before),
  `SetBaseGrip`, `BaseGripOn`, `BaseGripSplit`, `BaseHeld`, `BaseFromBelly`, `BaseOnPull` (added after the review of
  int-1209, section 13), `UpMagazine`, `BaseShare` and `BaseTakes`; the take's rules (section 6).
- `src/skin.cpp`: the eleven rows of the AN-94, RPK-74M, AEK-971, AK-74M, G3A3, KH2002, M16A4, M4A1, AKS-74u, UMP-45
  and Mk11 given their base tables (`handmag::WithBase`); weapon.txt `magbase`. `src/saiga12krows.h`: the Saiga 12K's.
- `src/hands.cpp`: the glove's fingers from the base grip's table while the magazine is held by its base; two log
  lines; `heldtest 10` (heldtest 1 by the base grip); the scripted hand of the other heldtests follows the grip held.
- Tests: `tools/magbasetest.cpp` (new), `tools/heldmagtest.cpp` (the base grip, g1 to g10, and m6 on the twelve rows
  with it), `tools/otherhandtest.cpp`
  (h12's scripted hand, and h2's Afghan sweep, by the grip held), `tools/leverfingerstest.cpp` (the fingers' table by the grip held),
  `tools/bareholdtest.cpp` and `tools/stretchtest.cpp` (the twelve new finger tables in their lists),
  `tools/weaponwordstest.cpp` (w7). `CMakeLists.txt`: magbasetest.

No other gun's rows, no middle grip table, no button reload and nothing under `injector\` changed.

## 3. The fit (`tools/magfit.cpp` base)

1. The magazine's mesh, from the same dumps and draws as its middle grip's fit, seated on the gun's frame; a distance
   field of it at 1 mm.
2. Its floor plate: the points within 2 mm of the magazine's lowest along its axis there, at each lean about the
   gun's x; the lean with the most points (near ties to the lean of its lowest 4 cm). Its front edge's corner at the
   magazine's middle is where the hand goes.
3. The hand, the photos as numbers: the magazine runs through the closed fist along the knuckle line, in the palm's
   plane, its end at the fist's bottom. The floor plate's front corner on the palm's skin at the little finger's outer
   side (`kCornerAt`: 5 mm along the hand from its middle, 45 across towards the little finger, 12 out of the palm), the
   plate level with the fist's bottom; the palm on the magazine's front, the thumb's pad up its left side and the four
   fingers round its right (the left hand; the right is its mirror), each part at a height above the plate (`kBaseBand`,
   wanted: the thumb's tip 50 to 85 mm, the index's last part 50 to 76, the middle's 30 to 55, the ring's 10 to 34, the
   little finger's -3 to 15).
4. The search: the hand turned about the plate by three angles (a: the fingers swung from straight across the magazine
   towards along it; g: the magazine's axis tipped out of the palm's plane towards the way the palm faces, -10 to 20
   degrees, 0 in it as the photos have it; a roll about that axis) and the corner moved along and across the palm; at
   each, the open hand brought up the palm's way until the palm meets the magazine (1.5 mm of glove give). On the best
   24 the thumb's six angles are searched, then each finger is laid on the magazine; finer about the best three; the
   best one's fingers closed joint by joint, two passes, as the middle grip's fit does.
5. The score: each height against its band, the thumb's line (10 to 45 degrees off the magazine's axis wanted), its tip
   20 to 50 mm behind the plate's front edge, the fist's bottom 0 to 10 mm under the plate; past what magbasetest holds
   a table to five times as dear (`tools/magbase.h`: each part's air and depth as b1 has it, the thumb's tip and the
   index's last part 45 to 90 mm above the plate, the little finger's 20 at most, the fist's bottom from 6 mm above the
   plate to 25 under it). A hand with the magazine's axis less than 70 degrees off the palm's normal is thrown out.
6. Clear of the gun: no vertex of the hand more than 1 mm into the gun's own shape (`build\guns\<gun>.bin`, the shapes
   the game's hands use), the magazine seated.
7. It writes `src/magposes/<gun>_base.h` (the hold, the fingers and the floor plate's middle on the gun) and a picture,
   `build\magbase\<gun>_base.bmp`.

The first fit (a9975e5) searched g from 10 to 65 degrees with the corner in the palm's hollow on the ring finger's
line: all twelve came out at g 47.5 to 62.5, the magazine standing on an upturned palm (its axis 27.5 to 42.5 degrees
off the palm's normal), not the photos' fist. The review of a9975e5 caught it; the twelve were fitted again as above.

Each gun's line, run from the worktree (`<main>` the main checkout, read only; everything written in the worktree):

```
build\magfit.exe <main>\build build\magbase\<gun>_base.bmp <colours> <frame bone> <magazine bone> <below the well>
                 <Name> src\magposes\<gun>_base.h base shape <main>\build\guns\<gun>.bin [the added draws] threads 2
```

| Gun | colours, frame bone, magazine bone, below the well | Name | the added draws |
|---|---|---|---|
| AK-74M | 21723 2 3 -0.005 | Ak74Base | `add 894@22035 0 3 in 21723@0 at 7620` (its ribs) |
| AEK-971 | 21585 4 0 0.011 | Aek971Base | |
| AN-94 | 16188 0 4 -0.01 | An94Base | |
| RPK-74M | 24492 3 1 -0.03 | RpkBase | `span 0.34` (its long magazine) |
| AKS-74u | 17991 2 3 -0.003 | Aks74uBase | `add 894@18063 0 3` (its ribs) |
| G3A3 | 23064 0 1 0.015 | G3a3Base | |
| KH2002 | 15237 3 1 -0.012 | Kh2002Base | |
| M16A4 | 17013@312 4 2 -0.059 | M16a4Base | |
| M4A1 | 22194@312 2 3 -0.061 | M4a1Base | |
| UMP-45 | 19314@234 2 0 -0.027 | Ump45Base | |
| Mk11 | 12456@2214 0 3 -0.058 | Mk11Base | `add 1902@0 1 3` (its sleeve) `fist 24` |
| Saiga 12K | 1176 2@14970@0 0 -0.006 | Saiga12kBase | `add 450@1176 0 0` (its shells) |

The twelve take about eight minutes, four at a time on two threads each (the Mk11 the longest, five). `fist <mm>` (no place
or hand with the fist's bottom further under the plate than that) is the Mk11's alone: without it the fit's best had the
fist 29 to 33 mm under its plate, past magbasetest's 25, though a hand 20 under was there (the search's 24 best places had
moved when magbase.h's limits were widened). Three options were tried and left off (all still there): `roots <mm>` (the
fingers' roots no deeper than that as the palm is brought up), `creases <mm>` (each finger whole, with its joints'
creases, no deeper than that), section 5 says why; and `lower <mm>` (the four fingers' bands that far down: on the Mk11 at
5, 8, 11 and 14 mm its index stayed at 70 to 73 mm, on its well's edge).

## 4. The twelve tables

(2026-12-09, later: the twelve tables were fitted again for the new hand, the glove's own width with the fingers whole, by `magfit ...
refit` from these as fitted: docs/research/left-hand-like-right.md section 13, each header's note. The measures below are the tables as
fitted on the old glove; after the refit magbasetest with the dumps fails b2 on the AEK-971's thumb (45 mm) and the Mk11's (43) and b3 on
the Mk11 (1.4 mm into its shape), said there.)

Each gun's measures, from magbasetest's run on the final tables (heights above the floor plate, in mm: the thumb's tip, then
each finger's last part; negative is into the magazine or the gun; "over 50": nothing of the gun's shape within 5 cm of the
hand):

| Gun | the plate leans | thumb, index, middle, ring, little | the fist under the plate | the magazine's axis off the palm's normal | the thumb off the magazine's axis | its tip behind the front edge | the hand nearest the gun | the deepest part / crease | the fists' bottoms up the magazine (cm): the middle grip's, the base grip's (lower by); the middle grip's place's share |
|---|---|---|---|---|---|---|---|---|---|
| AK-74M | 34.0 | 68, 76, 50, 21, 1 | 9 | 97 | 106 | 88 | 44.4 | -1.5 / -9.4 | 4.9, 2.2 (2.7); 0.19 |
| AEK-971 | 34.0 | 49, 75, 50, 20, 1 | 10 | 95 | 110 | 97 | 43.5 | -1.5 / -10.1 | 4.8, 1.4 (3.4); 0.00 |
| AN-94 | 34.0 | 77, 78, 53, 25, 3 | 21 | 83 | 92 | 90 | 38.8 | -1.5 / -5.5 | 2.9, 0.4 (2.5); 0.23 |
| RPK-74M | 61.0 | 82, 73, 48, 19, -0 | 11 | 98 | 88 | 88 | over 50 | -1.9 / -10.5 | 8.1, 1.6 (6.6); 0.00 |
| AKS-74u | 34.0 | 52, 74, 49, 19, 0 | 11 | 98 | 103 | 77 | 31.5 | -2.5 / -7.1 | 4.0, 1.6 (2.4); 0.28 |
| G3A3 | 7.0 | 81, 77, 52, 22, 2 | 17 | 88 | 96 | 99 | 3.0 | -1.5 / -7.5 | 5.9, 0.0 (5.9); 0.00 |
| KH2002 | 5.5 | 84, 74, 49, 19, 1 | 10 | 97 | 87 | 73 | -0.9 | -1.5 / -6.5 | 1.3, 0.7 (0.6); 0.81 |
| M16A4 | 16.5 | 84, 82, 58, 30, 9 | 18 | 77 | 93 | 58 | 44.3 | -1.5 / -1.5 | 6.9, 0.0 (6.9); 0.00 |
| M4A1 | 15.5 | 83, 75, 49, 19, 1 | 10 | 98 | 85 | 94 | 41.0 | -1.9 / -9.4 | 7.0, 0.0 (7.0); 0.00 |
| UMP-45 | 10.5 | 82, 78, 52, 22, 3 | 9 | 98 | 83 | 84 | over 50 | -1.5 / -9.6 | 5.2, 0.5 (4.7); 0.00 |
| Mk11 | 6.0 | 47, 81, 48, 29, 5 | 20 | 77 | 112 | 94 | -1.0 | -2.5 / -3.5 | 0.0, 0.5 (-0.5); 1.00 |
| Saiga 12K | 16.0 | 83, 77, 51, 22, 2 | 10 | 92 | 89 | 104 | 1.7 | -1.5 / -11.9 | 1.6, 0.5 (1.1); 0.67 |

The plates lean in degrees about the gun's x, the base forward of the magazine's axis above it (the AKs' curve; the RPK's long
magazine curves furthest). On the M16A4 and the M4A1 the lowest flat part is the pull tab or loop under the floor plate, so
their heights are from it. "The deepest part" is the deepest of the palm and each finger's three parts as the fit measures
them; "crease" adds the vertices each joint's bend pinches inwards (section 5). The last column is section 6's measure: how
far up the magazine each grip has the fist's bottom (0 at the floor plate), and how far down it a hand at the middle grip's
own place closes (0 the middle grip's, 1 the base grip's; the split 0.5). At or past one half (the KH2002, the Mk11, the
Saiga 12K) the seated one is taken by its middle wherever the hand closes (section 6, `BaseOnPull`). On the refitted
tables that ship (magbasetest b4): the AK-74M's fists' bottoms 2.7 cm apart up the magazine (0.19), the AEK-971's 3.4
(0.00), the AN-94's 2.9 (0.12), the RPK-74M's 6.6 (0.00), the AKS-74u's 2.4 (0.28), the G3A3's 5.9 (0.00), the
KH2002's 0.6 (0.81), the M16A4's 6.9 (0.00), the M4A1's 7.1 (0.00), the UMP-45's 4.7 (0.00), the Mk11's -0.5 (1.00),
the Saiga 12K's 1.1 (0.67).

## 5. Where the fit is not the photos

- **The thumb lies across the magazine's side**, 83 to 112 degrees off its axis, not up it (10 to 45 wanted): on every
  gun the fitter's best had it across, though the score charges every degree past 45.
- **The thumb's tip is 58 to 104 mm behind the plate's front edge** (20 to 50 wanted).
- **The fist sits 9 to 21 mm under the plate** (0 to 10 wanted; magbasetest's limit 25): the AN-94's 21, the Mk11's 20, the
  M16A4's 18, the G3A3's 17, the rest 9 to 11.
- **The magazine's axis is 77 to 98 degrees off the palm's normal** (90: in the palm's plane, as the photos have it).
- **The Mk11:** its magazine shows only 59 mm below its well, less than the fist is wide, so its index's last part lies on
  the well's bottom edge (81 mm above the plate), 4 mm off the magazine with the well's wall between: magbasetest b1 counts
  a part the gun's own shape holds off the magazine as on the gun there. Out of the gun the index stays there, a few
  millimetres off the magazine's top. The hand is 1.0 mm into the gun's shape at the well (the fitter's 1 mm give).
  **The KH2002:** 0.9 mm into its gun's shape.
- **Creases:** each finger whole, the vertices its joints' bends pinch inwards too, goes up to 11.9 mm into the
  magazine's mesh (the Saiga 12K; the RPK-74M 10.5, the AEK-971 10.1, the UMP-45 9.6, the AK-74M and the M4A1 9.4); the
  middle grip tables that ship go as deep (11.5 mm, the M16A4's). It's inside the fist, against the magazine, but a corner
  of the magazine may show through the glove there. A 4 mm limit on it (`creases 4`, tried on the first fits) changed three
  fits and left the AN-94's and the UMP-45's index 4 mm off the magazine (hovering, the owner's complaint about the first
  magazine fits, 2026-11-05), and couldn't move the Saiga's at all: left off.

## 6. The rules in the game (`src/handmag.cpp`)

- **Which grip holds the magazine** is latched at its take (`g_base`) and dropped whenever nothing is held: let go of,
  home, a gun change, a hand-over, `Clear()`.
- **A fresh one from the belly** is held by its base wherever the gun has the grip (`BaseFromBelly`: magbase on, the
  row has both base tables and its floor plate, and it isn't a wide box, a box with a way or a belt box).
  `Result::baseShare` is -1 then.
- **The seated one taken by hand, which grip** (the owner: by its base when the hand closes on its bottom, by its
  middle when it closes on its upper middle). `BaseShare` is how far down the magazine the hand closes: the fist's
  bottom (`kFistBottom`, the palm's skin at the little finger's outer side, where the base grip has the floor plate's
  front corner) measured up the magazine along its own line (`UpMagazine`: from the floor plate's middle to the grab
  place, then on to its top, so an AK's or the RPK's curve is followed), 0 where the middle grip has the fist's bottom
  and 1 where the base grip has it (the middle grip's taken 3.3 cm above the base grip's at least). At or past the
  split (0.5) the magazine is held by its base, before it by its middle. On the nine long magazines the middle grip's
  own place is 0.00 to 0.28 of the way down, by its middle. A box held where the hand closed on it rather than at its
  fitted place (`g_takeOwn`: a wide box taken away from its place, a box hung off the gun's middle taken by the right)
  is never held by its base.
- **The grip as it was is kept** (the owner's rule, the base grip a second grip beside the one he always had; the
  review of int-1209, section 13). On a gun whose middle grip is round the magazine's bottom already, a hand closing
  just where that grip was fitted measured at or past the split and was given the base grip. So the seated one is
  offered by its base only where a hand at the middle grip's own place measures under one half (`BaseOnPull`: the
  share of the left's fitted middle place by `BaseShare`'s own steps, the right's being its mirror image; against one
  half, the split as shipped, so a split tuned in weapon.txt changes no gun's rule; the same as the middle grip's fist's
  bottom more than 1.65 cm, half the 3.3 cm least span, above the base grip's). Where it isn't, `BaseShare` is -1 and
  `BaseTakes` false: the seated one is taken by its middle wherever the hand closes, exactly as with `magbase 0`, and
  the base grip's own take is never asked; a fresh one from the belly is still held by its base (`BaseFromBelly`, the
  owner's priority from the belly). Found from the fitted places, not by a list: on the tables that ship, the KH2002
  (its middle grip's own place 0.81 of the way, the fists' bottoms 0.6 cm apart), the Saiga 12K (0.67, 1.1 cm) and the
  Mk11 (1.00, its middle grip's 0.5 cm lower than its base grip's); every other gun 0.28 or less (the AKS-74u's, 2.4
  cm), its split exactly as before. On those three a hand at the base grip's own place takes the seated one only if
  the middle grip's take would (as with `magbase 0`: it doesn't, on any of them).
- **The take** (whether a squeeze is the magazine's at all): the middle grip's, exactly as before this lane
  (`OnMagazine`: the hand's middle within 9 cm of the grab place and not more than 4.5 cm in front of it; a palm up
  there only 2.5 cm or more under it, else it's a hand going for the handguard). Besides it, only where the hand closes
  low on the magazine (its share at or past the split), the base grip's own (`BaseTakes`): the same test measured from
  the floor plate's middle (the RPK's long magazine runs out of the grab place's reach), or the hand's middle within
  3.5 cm of where the base grip has it (the palm on the magazine's front, out of that test's forward reach), a palm up
  there only 2.5 cm or more under that place. The trigger's take: reach alone from either, as before. `Claims` (who a
  squeeze is, against the front grip and the gun) asks the same two, the nearer of them.
- **The magnet** is unchanged: it moves the magazine wherever the hold puts it in the glove, the base grip's too.
- **Either hand:** the right's base hold is the left's mirrored about the magazine's middle (`MirrorHold`,
  `PartMiddle`), as the middle grip's is.
- **The fingers:** while the magazine is held by its base, hands.cpp eases the glove to the base grip's finger table
  (`Gun::baseFingers`), else to the middle grip's.
- **The log:** `Held magazine: a fresh one taken at the belly, held by its base (from the belly)`;
  `Held magazine: held by its base: the hand closed 1.00 of the way down it, from where the middle grip has the fist's
  bottom to where the base grip has it (split 0.50)` (or `by its middle`) at each take of the seated one; on the
  KH2002, the Mk11 and the Saiga 12K instead `Held magazine: held by its middle, as before the base grip: the <gun>'s
  middle grip is round the magazine's bottom already, so the seated one is taken by its middle wherever the hand closes
  (a fresh one from the belly by its base)`; `Magazines: ... (weapon.txt magbase 0 0.50)` when the line changes it.
- **The cost:** while nothing is held, three holds inverted and a few points moved and laid along the magazine, twice
  a frame for each hand (the take and `Claims`): a few thousand float operations, well under a microsecond; nothing
  more while held. No game memory is read for it.

## 7. `magbase` in `build\weapon.txt`

- No line, or `magbase 1`: on, the split 0.5.
- `magbase 0`: magazines held only the old way. `BaseFromBelly` is then false for every gun, so the share is -1,
  the base grip's own take never asked and `g_base` never set: the paths are today's (heldmagtest g1 compares every
  field of 85 frames of a reload with the tables and `magbase 0` against the same gun without them).
- `magbase 1 0.6`: the split at 0.6 of the way down (0 to 1; any other number is clamped, one that isn't a number is
  0.5).
- Read with the other words (`weaponwords::WordAt`), applied after the file's lines, said in the log only when it
  changes; a missing weapon.txt gives on and 0.5.

## 8. The tests

- **magbasetest** (new): b1 to b6 on each of the twelve tables, as its header says: on the magazine (each finger's last part
  on it, two of its three parts within 3.5 mm, or on the gun's own shape where it holds the part off the magazine, the
  Mk11's index's last part and nothing else; the palm on it, no part more than 6 mm in, the creases no deeper than the
  deepest middle grip table shipped and 1 mm), the grip's shape (the thumb on one face and the index on the other, the
  heights, the fist's bottom from 6 mm above the plate to 25 under it, the magazine's axis 70 degrees or more off the palm's
  normal), clear of the gun's own shape (1 mm of give), the split by the fists' bottoms (on the nine long magazines the base
  grip's 1 cm or more lower up the magazine than the middle grip's, 2.4 to 7.1 cm, `BaseOnPull` true, and the middle grip's
  own place by its middle, 0.15 or more off the split, `BaseShare` there and at the base grip's own place the measure as
  it was; on the KH2002, the Mk11 and the Saiga 12K the middle grip's fist's bottom within 1.2 cm of the base grip's or
  lower, its own place measured 0.15 or more past the split as it was, and so `BaseOnPull` false, `BaseShare` -1 at both
  places; a fresh one from the belly by its base on all twelve), either hand
  (the right's hold the left's mirror to 10 micrometres) and sound numbers. With the main checkout's dumps
  (`build\magbasetest.exe "<main>\build"`, read only): 72 checks, 0 failed on the tables as first fitted (on the refitted
  tables that ship, 3 fail: section 4). Without them (its run with no argument): 36 checks, 0 failed, 36 skipped (b1 to
  b3).
- **heldmagtest**: g1 `magbase 0` with the tables is every field of 85 frames of a reload the same as without them, and on,
  a gun with no tables the same as off (the AN-94, the KH2002 and the Mk11); g2 a fresh one from the belly in either hand:
  by its base, share -1, in the glove as the table has it (the right's the left's mirror), the base grip's finger table;
  g3 on each of the twelve rows as shipped, in either hand: on the nine long magazines the middle grip's own place (by
  its middle), the hand up the magazine (by its middle), the middle grip's glove slid straight down the magazine to the
  plate (taken all the way, the share never falling back, by its base just past the split, at the plate by its base) and
  the base grip's own place (by its base); on the KH2002, the Mk11 and the Saiga 12K each of those takes the same, field
  by field, as with `magbase 0`, by its middle (section 6); g3b the AN-94's taken at the base grip's
  place and pulled out, held by its base every frame; g4 the magnet from the base grip, either hand: caught, home, by its
  base all the way; g5 the right's base grip the left's mirror for all twelve tables (6e-8 m at worst); g6 the split at
  0.8; g7 the grip dropped after a let-go, a gun change and a hand-over, `magbase 0` taking by the middle, a belt box with
  base tables never by its base; g8 the eight squeezes of the gun or the magazine the same with it on as off and a palm up
  every centimetre over the magazine and the handguard (the AN-94, the Mk11 and the G3A3; section 11); g9 the twelve
  pistol grips never claimed or taken, either hand, turned as either grip or palm up, and the base grip's own place
  claimed and taken by its base (on the KH2002, the Mk11 and the Saiga 12K as with `magbase 0`); g10 the grip as it was
  kept (section 13): which guns `BaseOnPull` finds from the fitted places (the three, the same with the split at 0.2
  and 0.8, none with `magbase 0`), on the three in either hand whole pulls from five places (the middle grip's own, the
  base grip's own, the middle grip's slid down a third, two thirds and all the way to the plate: taken, drawn out,
  carried, let go of) every frame the same, field by field, as with `magbase 0`, by its middle, in the glove as the
  middle grip's table has it, and a fresh one from the belly by its base; on the nine in either hand the share at twelve
  places the measure as it was and the split there as before. m6 runs `Claims` against `Update` on
  the twelve rows with their base grips too (3000 gloves each, 0 disagree). Its scripted AKS-74u, UMP-45 and Saiga 12K
  reloads place the glove by the grip held.
- **otherhandtest** h12: the Saiga 12K's fresh one by its base in either hand, home and knocked out; h2's Afghan reload
  places the hand by the grip the fresh one is held by (the Saiga 12K's by its base), so the magazine sweeps the path it
  always did (180 checks).
- **leverfingerstest** (the fingers' table as hands.cpp picks it, 216 checks), **bareholdtest** and **stretchtest** (the
  twelve base finger tables among every fitted table shipped: clean on skin and on the right glove).
- **weaponwordstest** w7: `magbase 0`, `magbase 1`, `magbase 1 0.6`, `magbase 1 0.35` and `magbase 0 0.5` taken by the
  magbase line's own handler.
- **Every offline program** (each `build\*test.exe` but xrtest and playtest, from the worktree's root, no arguments): 99
  run, 99 pass. bodytest needs `build\bodytest_points.bin` (gunbodyfit writes it into the build folder; the worktree's had
  none, and without it bodytest skips 122 mesh checks and fails 5, at main as here): copied from the main checkout's build
  folder (read there, written in the worktree), it passes all 216.
- **`tools\make.bat all`**: no compiler or linker warning. The only warning printed is CMake's policy note on the OpenXR
  SDK's own CMakeLists as it configures.

## 9. To see it in the game

**By pictures, with nobody in the headset** (this lane's DLL installed the usual way; never xrtest or playtest):

1. A save with one of the twelve guns in the right hand: Operation Swordbreaker (the M4A1, the Mk11) or Semper Fidelis (the
   AKS-74u, the UMP-45, the Saiga 12K). Switch guns by LOAD LAST CHECKPOINT, never RESTART MISSION.
2. `build\weapon.txt`: `standin 1` and `heldtest 10` (on the KH2002, the Mk11 and the Saiga 12K `heldtest 10` is
   `heldtest 1` till the fresh one is taken, section 6: film the others for the seated one by its base). The scripted left
   hand closes round the seated magazine's base, pulls it out, takes a fresh one at the belly, brings it under the well,
   pushes it home, then works the lever (8.6 s). Film it frame by frame. To see: the fist round the base, the floor plate
   in the palm, the thumb across one side and the fingers up the other; nothing of the hand through the magazine or the
   gun; the fresh one home where the old one sat; the glove never jumping.
3. `build\bf3vr.log`: `Held magazine: held by its base: the hand closed 1.00 of the way down it, ...` and
   `Held magazine: a fresh one taken at the belly, held by its base (from the belly)`.
4. `heldtest 1`: the seated one by its middle (`held by its middle: the hand closed 0.00 of the way down it, ...`; on the
   KH2002, the Mk11 and the Saiga 12K `held by its middle, as before the base grip: ...`, section 6), the fresh one still
   by its base; the scripted hand follows it to the base grip's place at the belly (its turn changes there once, the
   script's alone). On a gun with a magazine button (the Mk11, the M4A1, the M16A4, the KH2002), `heldtest 6`: X drops
   it, the fresh one by its base.
5. `magbase 0`, then `heldtest 1` again: as before this lane (no `held by its ...` lines; the log says `Magazines: held only
   the old way, by the middle (weapon.txt magbase 0 0.50)`).
6. Before handing over: `heldtest 0`, `standin 0`, and the `magbase 0` line taken out.

**For the owner in the headset:**

1. Squeeze at the belly with each hand in turn: the fresh magazine in the fist by its base; push it home from below, and bring
   it near the empty well to see it fly in.
2. On a gun without a button (an AK, the G3A3, the UMP-45), and straight down out of the well on one with it (the M16A4,
   the M4A1): grab the seated one round its bottom, then round its upper middle: by its base, then by its middle as
   before. On the KH2002, the Mk11 and the Saiga 12K the seated one comes by its middle as it always did, wherever the
   hand closes (section 6); their fresh one from the belly is by its base. A hand coming up from under the floor plate
   palm up takes it by its base; a palm up higher, at the handguard, is still the gun's.
3. The Mk11 above all (the owner's must): its fresh one by its base, the bolt catch or the T handle after, as before; its
   seated one by its middle, as before the base grip.
4. Whether the thumb across the side (not up it) and the fist a little under the plate read as the photos (section 5).
5. `magbase 1 0.6` (a take of the seated one is the base's only with the hand closing lower on it), `magbase 0` (only the
   old way); the line is read as the file changes, no restart.

## 10. Not done

- **Part 2, the M416:** its magazine is `pouch.cpp`'s, not handmag's; it waits for Part 1 to pass in the headset.
- **The SCAR-H** has no fitted middle grip yet (its rows are refused until they're measured), so no base table either.
  The belt boxes (M240, M249, PKP) never take the base grip, by design; the pistols, the shotguns' shells, the M320's
  round and the rockets have their own.
- **The fits' differences from the photos** (section 5), the thumb across rather than up the side above all: the
  fitter's best within the glove's reach. Pictures in the headset will say whether it reads as the photos.
- The design's otherhandtest variants of h2 and h5 by the base grip weren't added as their own checks; h12 runs the
  Saiga 12K's fresh one by its base in either hand, home and knocked out, and h2's Afghan reload sweeps it by its base.

## 11. Risks

- **Nothing of it has run in the game.** The tables are fitted and checked against the dumped meshes and shapes, the rules
  on scripted frames; a gun whose magazine the game draws differently from its dump would show it first.
- **The fits differ from the photos** (section 5): the thumb across the side, the fist lower under the plate. It may not
  read as the owner's grip; `magbase 0` takes it all away.
- **The base grip's own take:** with the base grip on, a hand closing low on the seated magazine also takes it where the
  middle grip's test alone would not: within 9 cm of the floor plate's middle (not more than 4.5 cm in front of it), or
  within 3.5 cm of where the base grip has the hand; a palm up only 2.5 cm or more under those. heldmagtest g8 sweeps a
  palm-up hand every centimetre over the magazine and the handguard: on the AN-94, the Mk11 and the G3A3 102, 10 and 107
  places more than with `magbase 0` take it (of 2300, 1456 and 2160), every one of them under the floor plate or under
  the base grip's place, none within 6 cm of the front grip; none that took it with `magbase 0` doesn't now. The eight
  squeezes of the gun or the magazine (on the magazine at its fitted place and on its other side, low on it palm up,
  the game's own hold on the handguard, the handguard's back end palm up, just forward of the magazine, up at the well
  palm up, under the handguard well forward) take the same with it on as off, and the twelve pistol grips are never
  claimed (g9). A hand low under the magazine, which took nothing before, may now take it.
- **The three short magazines** (the KH2002, the Mk11, the Saiga 12K): their seated one is never taken by its base, only
  their fresh one from the belly (section 6). A hand closing round the very bottom of the seated one, under where the
  middle grip's take reaches, takes nothing there, as before the base grip.
- **Where the magazine sits in the hand:** held by its base, the fist's bottom is 2.4 to 7.0 cm further down the long
  magazines than the middle grip has it; a player used to the middle grip finds the fresh one standing higher out of the
  fist, and brings it to the well from lower down.
- **The creases:** a finger's joint crease up to 11.9 mm into the magazine's mesh (the Saiga 12K; 10.5 the RPK-74M, 10.1
  the AEK-971, 9.6 the UMP-45), as deep as the middle grip tables that ship: a corner of the magazine may show through the
  glove there.
- **Close to the gun:** the Mk11's hand 1.0 mm into its gun's shape at the well (the fit's 1 mm give), its index's last
  part on the well's bottom edge and so 4 mm off the magazine (section 5); the KH2002's 0.9 mm into its gun's shape: the
  glove touches the gun at the well, as the gun's shape allows.
- **The scripted heldtests** (1, 2, 5 and 6) follow the grip held: with magbase on their fresh magazine is held by its
  base, their hand goes to the base grip's place at the belly and its turn changes there once; films of them differ from
  before the lane (`magbase 0` films the old way).
- **The Afghan reload** (a fresh one swept into the seated one knocks it out): held by its base, the fresh one sits
  elsewhere in the hand than the middle grip had it, so a sweep that knocked the old one out before may pass beside it
  now; otherhandtest's h2 places its hand by the grip held.

## 12. The review of a9975e5, and what changed

1. **The take reached past the magazine** (the line from the grab place down to the base grip's place, `FromTake`, ran out
   in front of the magazine, over the handguard and onto the KH2002's pistol grip): the middle grip's take is main's again,
   exactly, and the base grip's own take is only where the hand closes low on the magazine, measured from the floor
   plate's middle (`Gun::basePlate`, new, fitted with each table) or within 3.5 cm of the base grip's place (section 6).
   heldmagtest's m6 runs `Claims` against `Update` on the twelve rows with the base grip too (0 disagree).
2. **The fit stood the magazine on an upturned palm**: fitted again as section 3 says, the magazine in the palm's plane
   (its axis 77 to 98 degrees off the palm's normal); magbasetest b2 fails a table under 70. The review's "magbase off by
   default until seen" was not taken: the owner asked for it on by default (2026-12-09); `magbase 0` turns it off.
3. **The split measured forward, not down**: it's the fist's bottom's height up the magazine, along its own line
   (`BaseShare`, `UpMagazine`). heldmagtest g3 slides each row's middle grip straight down its magazine to the plate in
   either hand: taken all the way, by its middle above the split, by its base past it, never back.
4. **The KH2002's regrip**: its pistol grip is no longer the magazine's (the base grip's place is 6.3 cm from it, the
   plate's test as the middle grip's); g9 squeezes the twelve pistol grips in either hand, turned as either grip and palm
   up: never claimed, never taken.
5. **Squeezes of the gun took the magazine**: as 1; g8 runs the eight squeezes of the gun or the magazine and a palm-up
   sweep on the AN-94, the Mk11 and the G3A3 (section 11).
6. **The split wasn't the owner's rule**: as 3, along the magazine's own curve (the AKs', the RPK's); magbasetest b4 holds
   each table's two places to it by their fists' bottoms (section 8).

## 13. The review of int-1209: the grip as it was kept

The review found that on the KH2002, the Saiga 12K and the Mk11 the fitted middle grip sits within about 1.1 cm of the base
grip up the magazine, or lower, so a hand closing just where the owner always took the seated magazine measured 0.67 to
1.00 of the way down and was given the base grip, against his rule that the grip he always had stays. `BaseOnPull`
(section 6) now finds such guns from their fitted places, the left's middle grip's own place measured at or past one
half: the three, and no other (the next, the AKS-74u, 0.28). On them the seated one is taken by its middle wherever the
hand closes, bit for bit as with `magbase 0` (heldmagtest g3, g9 and g10 compare every field of every frame), the base
grip never offered on that pull; the fresh one from the belly stays by its base. Every other gun's split is the code it
was (`BaseShare` and `BaseTakes` unchanged past the new test, which is true for them): g10 holds the share at twelve
places on each, either hand, to the measure as it was, and magbasetest b4 the same at both fitted places.
