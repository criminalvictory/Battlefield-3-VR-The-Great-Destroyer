# A magazine held by its base: the second magazine grip

Built 2026-12-09 on lane-magbase-1209 (from 1594f33). **Part 1 was built for twelve guns (thirteen since section 14); only the M4A1's has been tried in the
headset, on 2026-12-10 (section 16). Off by default again since 0.1.23 (section 17).** Everything below was checked outside the game, against the game's own meshes dumped earlier (the main checkout's
`build` folder, read only). Part 2 (the M416) waits for Part 1 to pass in the headset (section 10).

**Remade the same evening (lane-asvalmag-1209, section 14):** the owner saw the first base grip and said it was modelled
wrong: the magazine stands on the palm by its floor plate, the palm a stabiliser; the first grip held it through the fist
from the side, and reversed. The thirteen tables (the twelve and the AS Val's) are fitted again that way, the seated one is
chosen by the hand's turn, and the grip was off unless weapon.txt said `magbase 1` (on by default since 0.1.22, section
16). Sections 3 to 13 are the first grip's record; where they differ, section 14 is what's built.

**Fitted again that night (section 15):** the owner, of the M4A1's picture: "the orange finger is clipping through the
red thumb". The fit now keeps every finger out of the others (tools/magfit.cpp, measured by tools/magbase.h's
`FingersInto`), the thirteen are fitted again with it, and magbasetest's new b8 holds them to it; 15.6 has the tables
as they are now.

**On by default since 0.1.22 (section 16):** the owner tried the base grip in the headset on 2026-12-10 (Operation
Guillotine, the M4A1, `magbase 1`) and asked for it in the download. It's on without the line now; `magbase 0` brings
back the old way. Only the M4A1 has been tried in the game; the other twelve tables are fitted and checked outside it.

## 1. What the owner asked (2026-12-09)

He holds a stick magazine by its base in the fist: the floor plate in the palm, the thumb up one side, the
fingers up the other. He wants it as a second grip beside today's (the hand round the magazine's middle,
`src/magposes/<gun>.h`, which stays exactly as it is):

- A fresh magazine from the belly: held by its base, on by default, on every gun that has the grip, as he holds it.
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
3. The hand, the owner's grip as numbers: the magazine runs through the closed fist along the knuckle line, in the palm's
   plane, its end at the fist's bottom. The floor plate's front corner on the palm's skin at the little finger's outer
   side (`kCornerAt`: 5 mm along the hand from its middle, 45 across towards the little finger, 12 out of the palm), the
   plate level with the fist's bottom; the palm on the magazine's front, the thumb's pad up its left side and the four
   fingers round its right (the left hand; the right is its mirror), each part at a height above the plate (`kBaseBand`,
   wanted: the thumb's tip 50 to 85 mm, the index's last part 50 to 76, the middle's 30 to 55, the ring's 10 to 34, the
   little finger's -3 to 15).
4. The search: the hand turned about the plate by three angles (a: the fingers swung from straight across the magazine
   towards along it; g: the magazine's axis tipped out of the palm's plane towards the way the palm faces, -10 to 20
   degrees, 0 in it as the owner's grip has it; a roll about that axis) and the corner moved along and across the palm; at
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
off the palm's normal), not the owner's fist. The review of a9975e5 caught it; the twelve were fitted again as above.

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

## 5. Where the fit is not the owner's grip

- **The thumb lies across the magazine's side**, 83 to 112 degrees off its axis, not up it (10 to 45 wanted): on every
  gun the fitter's best had it across, though the score charges every degree past 45.
- **The thumb's tip is 58 to 104 mm behind the plate's front edge** (20 to 50 wanted).
- **The fist sits 9 to 21 mm under the plate** (0 to 10 wanted; magbasetest's limit 25): the AN-94's 21, the Mk11's 20, the
  M16A4's 18, the G3A3's 17, the rest 9 to 11.
- **The magazine's axis is 77 to 98 degrees off the palm's normal** (90: in the palm's plane, as the owner's grip has it).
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

(Since the remake, section 14.7: off without the line, till 0.1.22; since 0.1.22 on without it, section 16.)

- `magbase 0` (and no line, from the remake till 0.1.22): magazines held only the old way. `BaseFromBelly` is then false for every gun, so the share is -1,
  the base grip's own take never asked and `g_base` never set: the paths are today's (heldmagtest g1 compares every
  field of 85 frames of a reload with the tables and `magbase 0` against the same gun without them).
- `magbase 1`, and no line since 0.1.22: on, the split 0.5.
- `magbase 1 0.6`: the split at 0.6 (0 to 1; any other number is clamped, one that isn't a number is 0.5). Since the
  remake the share is the hand's turn (1 turned as the base grip has it, 0 with the palm 75 degrees or more off it or,
  since the review of 46d93e4, its heading 100 or more: 14.12), not how far down the magazine the hand closes.
- Read with the other words (`weaponwords::WordAt`), applied after the file's lines, said in the log only when it
  changes; a missing weapon.txt gives on and 0.5 since 0.1.22 (off and 0.5 from the remake till then).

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
4. Whether the thumb across the side (not up it) and the fist a little under the plate read as the owner's grip (section 5).
5. `magbase 1 0.6` (a take of the seated one is the base's only with the hand closing lower on it), `magbase 0` (only the
   old way); the line is read as the file changes, no restart.

## 10. Not done

- **Part 2, the M416:** its magazine is `pouch.cpp`'s, not handmag's; it waits for Part 1 to pass in the headset.
- **The SCAR-H** has no fitted middle grip yet (its rows are refused until they're measured), so no base table either.
  The belt boxes (M240, M249, PKP) never take the base grip, by design; the pistols, the shotguns' shells, the M320's
  round and the rockets have their own.
- **The fits' differences from the owner's grip** (section 5), the thumb across rather than up the side above all: the
  fitter's best within the glove's reach. Pictures in the headset will say whether it reads as his grip.
- The design's otherhandtest variants of h2 and h5 by the base grip weren't added as their own checks; h12 runs the
  Saiga 12K's fresh one by its base in either hand, home and knocked out, and h2's Afghan reload sweeps it by its base.

## 11. Risks

- **Nothing of it had run in the game when this was written** (since 2026-12-10 the M4A1's has, section 16). The tables are fitted and checked against the dumped meshes and shapes, the rules
  on scripted frames; a gun whose magazine the game draws differently from its dump would show it first.
- **The fits differ from the grip asked for** (section 5): the thumb across the side, the fist lower under the plate. It may not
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

## 14. Remade the same evening: the magazine standing on the palm (lane-asvalmag-1209)

### 14.1 What the owner said

Seeing the first base grip, the owner said it was modelled wrong: the bottom of the magazine rests on the palm, "using the
palm of his hand as like a stabilizer"; an M4 or an AK magazine, tall as they are, standing on it. The first grip held it
from the side and in reverse, which he never wanted. So, now: the floor plate standing on the palm's middle (touching it,
never through it), the magazine's long axis leaving the hand roughly square to the palm, the thumb and the fingers closed
round its lower few centimetres from its sides (on the mesh, none through), the hand seated under it palm up, the forearm
from behind and below (the player's side), never from the muzzle's side. The old grip goes, its reversal with it.

### 14.2 The fault, measured

The twelve tables as they shipped on int-1209 (after the refit at the glove's own width), the left hand on the seated
magazine (`tools/basegripview.cpp`'s numbers and magbasetest's new b2 on them):

- The plate's middle 43.5 to 54.4 mm off the hand's middle in the palm's plane (42.5 to 54.4 of it across, towards the
  little finger) and 46.6 to 71.8 mm out along the palm's normal; the palm's skin is 25.3 to 25.8 mm out there. The plate
  was at the little finger's edge, not on the palm.
- The magazine's axis 77.5 to 97.5 degrees off the palm's normal: lying in the palm's plane, through the fist along the
  knuckle line, the palm on its front face.
- The forearm from the gun's side or the muzzle's: the M4A1's (+1.00 -0.06 -0.05) on the gun (straight from its left;
  every one of the twelve 0.89 to 1.00 along x), and on six of them forward too, from the muzzle's side: the KH2002's
  (+0.90 +0.04 +0.44), the AKS-74u's (+0.89 +0.21 +0.39), the UMP-45's (+0.93 -0.07 +0.35), the M16A4's (+0.98 +0.10
  +0.18), the RPK-74M's (+0.95 +0.28 +0.16), the AN-94's (+0.99 +0.03 +0.13).
- Reversed: a hand turned as the middle grip has it at the well (the way a hand goes in with a magazine) drew the
  base-held magazine turned 118.2 degrees about nearly its own length, its front to the player; a palm-up hand under the
  well drew it lying across the palm.
- On a pull the AKS-74u's drawn glove jumped up to 7 cm and 32 to 38 degrees a frame between the two grips' places.
- magbasetest's new checks on those tables: 31 of 92 fail (b1 9, b2 19, b3 1, b4 2); b2 fails every one of the twelve.

### 14.3 The cause

Section 3's fit modelled the grip as "the magazine runs through the closed fist along the knuckle line, in the palm's
plane, its end at the fist's bottom": the plate's frame was put on the hand with the magazine's axis along the hand's
across (the knuckle line), its front against the palm, the plate's front corner at the little finger's outer side
(`kCornerAt`), and magbasetest's b2 failed any table whose axis came LESS than 70 degrees off the palm's normal, the very
grip the owner wanted. The refit kept that shape. And the take (section 6) measured only how far down the magazine the
fist's bottom closed, never the hand's turn: a palm-up hand under the well was given that grip, the magazine drawn
across its palm, front to the player.

### 14.4 The fix: the fit (`tools/magfit.cpp` base, remade)

- The plate's frame (its middle, the magazine's axis up from it, the way to its front) is put on the palm: the plate's
  middle on the palm's middle (moved up to 12 mm along and across the palm, 4 mm steps), the palm's normal up the
  magazine's axis (tau: the fingers' side tipped up -5 to 25 degrees), the hand's length turned about that axis (psi: 0
  degrees the fingers towards the magazine's back, 90 towards its front; searched 0 to 70, 30 to 50 wanted, 0.3 a degree
  outside), and rolled -15 to 15 degrees. The open hand is brought up the axis till the palm's faces touch the magazine
  (1.5 mm of give; the palm's skin measured over its faces, not its vertices).
- The thumb and the four fingers are laid on the magazine's sides and closed joint by joint within bands above the plate
  (the thumb 20 to 65 mm, the index and the middle 15 to 65, the ring 12 to 62, the little 8 to 58); clear of the gun's
  own shape (1 mm), as every fit.
- The score: the palm's gap, each part's gap, the axis off the palm's normal, the plate off the palm's middle, the
  forearm (no hand whose forearm comes less than 0.30 back along the gun; a cost on one not coming from below), psi's.
- Its line is section 3's with the same colours, bones and added draws, `base shape <dumps>\guns\<gun>.bin [add ...]
  threads 3` (the RPK-74M's `span 0.34` too; the Mk11's `fist 24` is gone with the fist); the AS Val's: `15012 1 3
  -0.006 AsValBase`. About 20 seconds each; all thirteen, four at a time on three threads each at idle priority, under
  two minutes.

### 14.5 The thirteen tables

(As fitted in section 14; fitted again in section 15, whose 15.6 has them now.) The left hand on the seated magazine,
from magbasetest b2 (the right's is its mirror image, b5); "above the plate" each part's tip in mm:

| Gun | psi, tau, roll | the plate's middle off the palm's middle | out along the palm's normal | the axis off the palm's normal | the forearm on the gun | thumb, index, middle, ring, little above the plate |
|---|---|---|---|---|---|---|
| AK-74M | 30, 2.5, -3.75 | 2.0 | 33.3 | 4.5 | (+0.87 -0.32 -0.39) | 56, 37, 41, 49, 26 |
| AEK-971 | 25, -1.2, 3.75 | 2.8 | 32.1 | 4.0 | (+0.91 -0.22 -0.36) | 45, 40, 41, 44, 20 |
| AN-94 | 40, 6.2, 0 | 2.8 | 30.7 | 6.2 | (+0.76 -0.45 -0.47) | 42, 43, 47, 50, 22 |
| RPK-74M | 30, -5.0, 11.25 | 2.8 | 32.4 | 12.3 | (+0.86 -0.39 -0.32) | 59, 38, 37, 40, 24 |
| AKS-74u | 40, 2.5, 0 | 2.8 | 32.0 | 2.5 | (+0.77 -0.40 -0.51) | 46, 40, 43, 48, 18 |
| G3A3 | 20, 6.2, 0 | 2.8 | 30.4 | 6.2 | (+0.93 -0.15 -0.32) | 62, 43, 47, 52, 40 |
| KH2002 | 25, 10.0, -3.75 | 2.8 | 28.1 | 10.7 | (+0.89 -0.21 -0.40) | 62, 47, 51, 57, 43 |
| M16A4 | 25, 13.8, 0 | 2.0 | 25.1 | 13.7 | (+0.88 -0.34 -0.33) | 38, 20, 56, 18, 21 |
| M4A1 | 45, 10.0, -3.75 | 2.1 | 25.9 | 10.7 | (+0.70 -0.35 -0.62) | 49, 29, 53, 13, 8 |
| UMP-45 | 35, 13.8, -3.75 | 2.0 | 26.3 | 14.2 | (+0.80 -0.34 -0.50) | 61, 46, 56, 61, 44 |
| Mk11 | 50, 2.5, 3.75 | 2.0 | 32.2 | 4.5 | (+0.64 -0.12 -0.76) | 47, 34, 39, 43, 23 |
| Saiga 12K | 65, 2.5, -3.75 | 2.9 | 34.0 | 4.5 | (+0.42 -0.29 -0.86) | 60, 33, 34, 48, 13 |
| AS Val | 55, 2.5, -3.75 | 2.8 | 33.8 | 4.5 | (+0.57 -0.26 -0.78) | 33, 32, 36, 47, 25 |

The forearm's z is back (the player's side) on every one, its y down (from below), its x the gun's left for the left
hand. On the magazine (b1): the palm's skin 1.5 to 2.5 mm in (touching at 1 mm cells), no part more than 3 mm in, each
finger whole no more than 2.2. Where the plate's middle is 30 to 34 mm out (the five AKs, the G3A3, the Mk11, the Saiga,
the AS Val) it is 5 to 8 mm above the palm's skin at the hand's middle: the palm touches the magazine (b1) round that
hollow, not right under the plate's middle (section 14.11). tools/wholefit.cpp measures the thirteen on their magazines
and their guns' shapes, either hand: at most 3.5 mm in (the Mk11's right thumb, the AS Val's right ring 3.3), nothing
sinking drawn whole.

### 14.6 The take (`src/handmag.cpp`)

- **By the hand's turn**: `BaseShare` is the way the palm faces against the way the base grip's palm faces on the seated
  magazine: 1 within 30 degrees of it, 0 at 75 or more, between by the cosine; since the review of 46d93e4 (14.12) the
  lesser of that and its heading's share (the hand's turn about its palm's normal against the base grip's: 1 within 60
  degrees, 0 at 100 or more). `BaseTakes`: the share above 0 and at or past the split (0.5: the palm within about 56
  degrees of the base grip's way and the heading within about 81; 0.6 about 52 and 77, 0.8 about 42 and 69) and the
  hand's middle within 6 cm of where the base grip has it, under the plate. The middle grip's palm faces the magazine's side, 92 to 110 degrees
  off the base grip's on every gun (the left's tables: the Mk11's 91.7, the UMP-45's 109.8): its share is 0, so a hand
  turned as the middle grip has it is taken by its middle wherever down the magazine it closes, as it always was.
- **The old measure is gone**: the fist's bottom (`kFistBottom`), its height up the magazine (`UpMagazine`) and the
  take measured from the floor plate (`kBaseZone`).
- **`BaseOnPull`** (the grip as it was kept, section 13) is now true on all thirteen: the middle grip's own turn scores 0,
  under one half, on each. The KH2002, the Mk11 and the Saiga 12K, kept to the middle grip on a pull before, offer the
  base grip too, since the turn, not the height, tells the grips apart; the rule stays for a table fitted otherwise.
- **Never between**: the grip is latched at the take; what's drawn is the magazine by that grip's table in the glove,
  never a blend of the two holds (heldmagtest g3c pulls the seated one out either side of the split: one grip or the
  other every frame, exactly its table in the glove). While the magazine is on the gun the drawn glove eases to the
  chosen grip's place as before; out of it, held by its base, the magazine is in the glove as it's drawn while that
  eases back to the hand, by the base grip's table (14.12).
- **The log**: `Held magazine: ... held by its base ...` as before; with the grip off, `Magazines: held only the old way,
  by the middle (the base grip off: "magbase 1" turns it on)` (since 0.1.22 `Magazines: held only the old way, by the
  middle (weapon.txt magbase 0 0.50; with no line, the default since 0.1.22, by their base too)`, section 16).

### 14.7 Off by default (till 0.1.22)

No `magbase` line (or `magbase 0`), or no weapon.txt at all: the middle grip alone, bit for bit as before the base grip
(heldmagtest g1; magbasetest b7 checks it before any `SetBaseGrip`, as the game starts). `magbase 1`: on, the split 0.5;
`magbase 1 0.6`: the split 0.6 (section 7). Since 0.1.22 it's on without the line, and `magbase 0` alone gives the middle
grip alone (section 16).

### 14.8 The AS Val

Its base grip is fitted with the twelve (`src/magposes/asval_base.h`; `asvalrows::kMag` gets `.baseHold`, `.baseFingers`,
`.basePlate`). Its middle grip (`src/magposes/asval.h`, unchanged) drawn in the hand off the gun: the right way round. The
magazine's front faces the muzzle, as the seated one's; the palm on its left face, the fingers round its front, the thumb
round its back; the forearm from behind and below (-0.10 -0.62 -0.78).

### 14.9 The tests

- **magbasetest** rewritten (its header): b1 on the magazine (the palm's skin touching, every tip on it, none through),
  b2 where the plate stands in the hand (on the palm's middle within 15 mm, 22 to 38 mm out, the axis within 30 degrees
  of the palm's normal, the forearm at least 0.30 back; each tip no more than 75 mm above the plate), b3 clear of the gun,
  b4 the take by the turn (since 14.12 its heading too: the base grip's glove turned about its palm's normal 5 degrees a
  step to 180 either way, the share the heading's own and never rising, by its base just at or past the split, to 80
  degrees and not from 85; the forearm straight back along the gun and straight from the hand's own side taken by its
  base, from the muzzle's side never, at the split 0 neither), b5 the right the left's mirror, b6 sound numbers, b7 off
  without the line. 92 checks, 0 failed on the thirteen tables (the worktree's `build` dumps). The 31 of 92 that fail on
  the old twelve (14.2) are those tables built with this `handmag.cpp`; against the old code itself, 14.12.
- **heldmagtest**: g3 rewritten (the turn decides: the middle grip's turn slid down to the base grip's place never by
  its base and as with `magbase 0`; at the base grip's place turned to the middle grip's turn the share falls from 1 to
  0, by its base just at or past the split), g3b (a pull by the base: in the glove as drawn while that eases back to
  the hand, then in the real glove: 14.12), g3c new (no in-between, above), g11 new (14.12), g6 (the split 0.8 by the
  turn), g8 (a palm
  up taken only within 6 cm of the base grip's place, turned as it has it), g9 and g10 on the thirteen (`BaseOnPull` on
  all; the middle grip's whole pulls as with `magbase 0` but for the share read; a gun fitted otherwise, the AN-94 with
  its middle hold as its base hold, still the old rule), m6 with `magbase 1` on the thirteen. The AS Val is in its rows.
- **handednesstest** B8, **leftliketest** l9, **bareholdtest**, **stretchtest** and **wholefit**: the AS Val's base tables
  listed.
- Every `build\*test.exe` but xrtest and playtest, from the worktree's root: 109 run, 109 pass (again after 14.12: 109 run, 109 pass).

### 14.10 Pictures

`tools/basegripview.cpp` (new; pictures, not checks): `build\basegripview.exe <dumps> <out> [shape ...]` writes, per gun,
`<shape>_grips.bmp` (the base grip seated, pulled 3 cm, a fresh one from the belly; the middle grip; the right hand's
two), `<shape>_hands.bmp` (each hold drawn on other hands), `<shape>_take.bmp` (the take with `magbase 1`, the hand at
the base grip's place turned 0 to 90 degrees about the gun's x), and since the review of 46d93e4 (14.12)
`<shape>_heading.bmp` (the hand there turned about its palm's normal instead: 0, +40, -40, +80, +90 and 180 degrees) and
`<shape>_ease.bmp` (a pull by the base with the forearm straight back: the last frame on the gun, the frame it comes free,
the three after it, and the real hand at the freeing with the magazine in it, where it went at once before), the glove
drawn as hands.cpp draws it; four views a row, and it prints the numbers above. The magazine's front is drawn magenta
and its floor plate cyan.

### 14.11 Not sure yet

- Nothing of it had run in the game; how it reads in the headset is the owner's call (since 2026-12-10 the M4A1's has,
  section 16).
- psi (the hand's turn about the magazine) came out 20 to 65 degrees: the G3A3's fingers point back the most, the
  Saiga's and the AS Val's forward the most.
- On the M4A1 and the M16A4 the ring and little fingers close low (8 to 21 mm above the plate): the hand wraps the
  magazine's bottom more than its sides there.
- The little finger's first two parts stand 9 to 10.5 mm off the magazine on the M4A1, the Mk11, the Saiga 12K and the AS
  Val (its tip on it; b1), and the plate's middle 5 to 8 mm over the palm's hollow on nine guns (14.5): in the pictures
  the magazine sits in the cupped hand; how firm it reads in the headset is to be seen.
- A hand turned the middle grip's way holding a fresh one by its base draws it lying across: the base grip follows the
  hand, so the player turns the palm up to bring it to the well.
- A palm-up hand anywhere within 6 cm of the base grip's place takes the seated one (heldmagtest g8: on the AN-94 206 more
  places than with `magbase 0`, none near the front grip).
- The heading's 60 and 100 degrees (14.12) are set from where the fitted grips' forearms come from and where the muzzle's
  side begins, not from play: how far a turned hand should still take it by its base is the owner's call (`magbase 1
  <split>` moves the palm's and the heading's limits together).
- Out of the gun by its base the magazine turns into the hand with the glove over three frames (about 40 ms at 72 frames a
  second), by as much as the hand was turned from the base grip: smooth in the pictures, to be seen in the headset. The
  middle grip's freeing is as it always was (its magazine in the real hand at once while the glove eases): untouched, as
  the middle grip is.
- On the KH2002, the Mk11 and the Saiga 12K a palm up under the plate turned past the heading's limit (90 degrees off, or
  the forearm from the muzzle's side: basegripview's `_heading` rows) is taken by the middle grip's own take, which reaches
  under their short magazines' plates, and drawn by the middle grip's table on that hand, as with `magbase 0`; on the
  other ten it isn't taken there. Before 14.12 the base grip took it, reversed.

### 14.12 The review of 46d93e4, and what changed

1. **The take never looked at the hand's heading** (its turn about its palm's normal, the way the forearm comes from): a
   palm up under the plate was taken by its base at any heading, the forearm from the muzzle's side too; on the gun the
   glove was drawn at the base grip's heading, twisted from the real hand by all of the difference, and as the magazine
   came free it went into the real hand in one frame, turned by all of it about nearly its own length: for the left
   hand 25 to 70 degrees with the forearm straight back along the gun, 19 to 64 straight from the gun's left, 110 to 155
   from the muzzle's side (the thirteen; the right the mirror). magbasetest and heldmagtest never turned a hand that way.
   - `BaseShare` is now the lesser of the palm's share (14.6) and the heading's: the turn from the base grip's glove to
     the hand's, as the glove's bind space sees it, less its swing (the palm's way), its twist about the palm's normal
     (`HeadingOff`); 1 within 60 degrees, 0 at 100 or more, between by the cosine (`kBaseHeadingLeast`,
     `kBaseHeadingMost`). With the split 0.5 the heading within about 81 degrees (0.6 about 77, 0.8 about 69). The fitted
     forearms come from 26 to 71 degrees left of straight back, so straight back and straight from the hand's own side
     are the base grip's on every gun (their shares 0.77 to 1.00, the least the G3A3's straight back, and 0.92 to 1.00,
     the least the Saiga 12K's from the side), the muzzle's side on none.
   - `BaseTakes` also wants the share above 0 whatever the split: `magbase 1 0` never takes by the base from the
     muzzle's side either.
   - Out of the gun, a magazine held by its base is drawn in the glove as hands.cpp draws it (`BlendAbout`: the real glove
     and the base grip's place on the gun, turned by their quaternions and the palm point carried straight between, by
     `g_gloveBlend` 1, 0.65, 0.30, 0, a frame each), by the base table: in the real hand on the third frame after the
     freeing, never between the two grips. The palm point is `Frame::palm` where given, else `kPalmPoint` (hands.cpp's
     `g_leftAnchor` as shipped, mirrored for the right). The magazine is that glove composed with the base table, so it
     matches the drawn glove bit for bit (blending the two magazine poses instead was off up to 4e-5: the tables are
     rigid only to about 1e-5).
   - The middle grip's take and freeing are as before, bit for bit (heldmagtest g1 with `magbase 0`, g3's middle grip slid
     down the magazine and g10's whole pulls from the middle grip's place, each frame against `magbase 0`).
2. **The log lines** (`src/hands.cpp`, `Held magazine: ... grabbed ...`) told of the height measure that was gone: they now
   print the share, the palm's and the heading's angles off the base grip's, the hand's middle's distance from the base
   grip's place and the split (`Result::basePalmOff`, `baseHeadingOff`, `baseApart`, new); for a gun with the base grip
   only from the belly the line says its middle grip is turned too nearly as its base grip to tell them apart by the turn
   (none of the thirteen). skin.cpp's `Magazines:` line says the same take.
3. **README and CHANGELOG** said the grip was on unless `magbase 0`, taken where the hand "closes on its bottom", kept to
   the middle grip on a pull on the KH2002, the Mk11 and the Saiga 12K, with `magbase 1 0.6` moving a line down the
   magazine, and left out the AS Val: rewritten as the code is (off unless `magbase 1`; by the hand's turn; all thirteen;
   the split as how near the turn must be; the ease out of the gun).
4. **The proof**: the new tests' failures had been shown only with the old twelve tables built against the new
   `handmag.cpp` (14.2's 31 of 92); b7 passed though the old code had the grip on by default, and b4, g3, g3c and g8
   never ran against the height take. Run now against the code itself, each with the thirteen tables, in scratch copies
   of the worktree (not committed) with the old `handmag.cpp` in place and the three new `Result` fields added to it:
   - **int-1209 (b9a657f), the height take, on by default** (its `BaseTakes` given the new call's arguments): magbasetest
     14 of 92 fail: b4 on all thirteen (the AK-74M's base grip turned 60 degrees about the gun's x: the share 0.89, taken
     by its base; turned about its palm's normal to 180 degrees still taken; the muzzle's side taken, at the split 0
     too) and b7 (with no line "the base grip on 1; offered on 13 of 13"). heldmagtest 60 failures: g3 26 (the middle
     grip's turn slid down to the base grip's place taken by its base, 9 of 11 places on the AK-74M), g3b 2, g3c 26, g6 1
     (the share -1 at the split 0.8), g8 2 (the AN-94's palm up taken at 102 more places than with `magbase 0`, 34 of them
     away from the base grip's place and turn; the G3A3's 102, 26), g9 1, g10 1 (the KH2002, the Mk11 and the Saiga 12K
     `BaseOnPull` 0), g11 1.
   - **46d93e4's take** (`handmag.cpp` as 835044d has it: comments only since): magbasetest 13 of 92 fail, b4 on all
     thirteen (the muzzle's side taken with the share 1, at any heading). heldmagtest 29 failures: g3b 2 and g3c 26 (the
     magazine in the real glove at once, not in the glove as drawn), g11 1 (the turn of 40 to 47 degrees in one frame;
     the muzzle's side taken by its base 624 of 624).
   - **This fix**: magbasetest 92 checks, none failed; heldmagtest none failed.
   heldmagtest's new **g11**: the base grip's glove turned 40 degrees either way about its palm's normal, the thirteen,
   either hand, the palm point the module's own or given: 104 pulls, each taken by its base, out, the magazine in the
   glove as drawn (to 1e-5), then in the real glove, the most it turns in one frame at worst 0.35 of the whole turn; and
   the forearm from the muzzle's side (110 to 180 degrees either way, the split 0.5, 0.2 and 0) by its base 0 of 624.
   **m6** (`Claims` against `Update`, the thirteen with the base grip): a few fewer takes by the turn's heading (the
   AK-74M 340 to 334, the AEK-971 330 to 324, the M16A4 178 to 172; 0 disagree). g3, g6 and g8 as they were.

## 15. No finger through another (the night of 2026-12-09, lane-asvalmag-1209)

### 15.1 What the owner said

Of `M4A1_overview.png` (14.10): "The middle row is good but the orange finger is clipping through the red thumb." The
middle row is the base grip of section 14; orange is the index, red the thumb. Seen from the gun's left, the index's tip
came out through the thumb. Kept as it was: the floor plate on the palm's middle, the magazine square out of the palm,
the thumb up its left side and the fingers up its right round its lower part, the forearm from behind and below, the
take and its heading check (14.6, 14.12), off by default (14.7). The middle grip's tables are untouched.

### 15.2 The measure (`tools/magbase.h`, `FingersInto`)

- **Each finger a solid.** The glove's own triangles whose three corners are all on one finger (each vertex's main
  bone), welded by place, make one tube open at the palm in one loop; a fan from the loop's middle closes it. The left
  glove (`LoadGlove`): the thumb 182 triangles (its opening 14 corners), the index 330 (22), the middle 280 (24), the
  ring 276 (30), the little finger 294 (24). The right glove's own skin (`LoadRightGlove`: the same dump's bones 23 to
  44, the skin hands.cpp draws for the right hand): 188, 330, 280, 273, 289.
- **In it.** A point is in a solid when the line along x through it crosses the solid's faces (each counted by the way
  it faces) to other than nought ahead, and as much behind; where ahead and behind disagree (the line through an edge or
  a corner: the glove's places are half floats, many on one line) the faces' winding number decides. Its depth: the
  nearest face (those in its cell and the eight round it first, the rest only where a face's box comes nearer).
- **The points.** Each other finger's corners and points over its faces about every 1.5 mm (magbasetest b8 and the
  fit's last pick); the fit's search every 4 mm, and only what's deeper than as made worked out exactly.
- **Past the glove as made.** The glove's mesh has fingers side by side in each other at their roots (mm, the left
  glove; the right's in brackets): the index in the middle 10.6 (9.6), the middle in the index 10.0 (9.1), the middle
  in the ring 3.6 (3.4), the ring in the middle 3.9 (3.6), the ring in the little finger 8.5 (6.7), the little finger
  in the ring 8.2 (6.4); the thumb in none, nor any two fingers not side by side. A finger counts as in another only
  past that, each pair each way. (Allowing each point what it had as made was tried first: the glove's own relaxed hand,
  `handpose::Pose` curl 0, read 3.1 mm and its fist 7.4, a curl sliding the skin that presses. Past each pair's own,
  `handpose::Pose` open to half closed reads 0.0 to 0.8, the ring and the little finger; three quarters closed its
  thumb is 3.0 mm in the middle finger, its fist 4.2 in the middle finger and 2.1 in the index: the left glove; the
  right's 0.9 and 1.4.)
- **As drawn.** The left glove's skin posed by the table (`handpose::SkinTable`: a base table is rigid, so as it is),
  the right glove's own skin by its mirror image (`handpose::LeftToRight`), as hands.cpp draws them. A glove's place, on
  the gun or in the hand, turns and moves it whole and changes no depth (b8 measures both: the same to 0.00 mm).
- `magbase::kIntoMost`, 1 mm: the most a finger may be in another past the glove as made. The measure takes 30 to 76
  ms a hand, every pair, every 1.5 mm (the search's every 4 mm, 4 to 14 ms).

### 15.3 The 843daf3 tables, measured

Past the glove as made (mm, the left hand; the right):

| Gun | The thumb and the index | The deepest, where |
|---|---|---|
| AK-74M | 0.0; 0.0 | the little finger's first part in the ring's 1.2; 0.5 |
| AEK-971 | 0.0; 0.0 | the same, 1.2; 0.5 |
| AN-94 | 1.3; 0.0 | the index's knuckle in the thumb's middle part (left) |
| RPK-74M | 0.0; 0.0 | the little finger's first part in the ring's 1.2; 0.5 |
| AKS-74u | 0.9; 0.0 | the same, 1.2; 0.5 |
| G3A3 | 0.0; 0.0 | the same, 1.00 (over by under 0.01); 0.3 |
| KH2002 | 0.0; 0.0 | none |
| M16A4 | 12.1; 12.4 | the index's middle part in the thumb's middle part (either hand) |
| M4A1 | 12.6; 13.6 | the thumb's last part in the index's middle part (left); the index's last part in the thumb's first part (right) |
| UMP-45 | 13.0; 12.7 | the index's last part in the thumb's middle part (left), its last part (right) |
| Mk11 | 0.0; 0.0 | none |
| Saiga 12K | 0.0; 0.0 | none |
| AS Val | 2.3; 0.0 | the index's knuckle in the thumb's middle part (left) |

The M4A1's left thumb is also 1.2 mm in the middle finger, the M16A4's 0.5. b8 fails ten of the thirteen, all but the
KH2002, the Mk11 and the Saiga 12K.

### 15.4 The cause

The fit (14.4) laid each finger on the magazine on its own, its knuckle's angle across its range and the joints past
it closed onto the magazine, the least air kept, with the thumb wherever its own worth put it; nothing in the score
looked at one part of the hand in another. On the M4A1, the M16A4 and the UMP-45 the thumb up the magazine's left side
and the index round its front took the same corner and crossed there.

### 15.5 The fix: the fit (`tools/magfit.cpp` base)

- **The score**: the fingers in each other, past `kIntoFit` 0.5 mm, cost `kIntoCost` 20 a mm (both hands, the search's
  points).
- **Laying the fingers** (`LayClear`, new): each finger's ways as before, tried from the least air: the first clear of
  the gun and no further than 0.5 mm into the thumb or a finger laid before it; where the least-air way is in the gun,
  it opened a quarter at a time first, as before; where none is clear of the others, the least into them.
- **The thumb** (`BaseHand`): where the first of the thumb's best clear of the gun has it in a finger once all are
  laid, the next of its best too, up to six (each at least three quarters of a coarse step off every one tried, in some
  angle): the best scored of them.
- **Joint by joint** (`BaseFingersFine`): each finger bent with the thumb and the other fingers as they are (before:
  against the open hand), the same cost on it.
- **The pick**: the best twelve (were six) laid joint by joint, each measured every 1.5 mm; the pick is the best scored
  of those no further than `kIntoMost` (none: a WARNING, and the best scored; none of the thirteen). Eight of the
  thirteen picks are among the seventh to the twelfth.
- **The axis**: past 12 degrees off the palm's normal a degree costs 1 (was 0.1). With the fingers kept apart and the
  old cost, the M4A1's best had the magazine's axis 18 degrees off the palm's normal (the grip the owner saw: 10.7; now
  12.5).
- **Time**: 2.6 to 7.8 minutes a gun on five threads (the M4A1 the longest), the thirteen in 16 minutes four at a time
  at idle priority (each gun's line as in 14.4; there about 20 seconds each). The measure runs 55,000 to 133,000 times a
  gun.

### 15.6 The thirteen tables

The left hand on the seated magazine (magbasetest b2 and b8), before and after; the plate's middle off the palm's
middle in its plane and out along its normal (mm); the axis off the palm's normal (degrees); each tip above the plate
(mm); "in" the most of either hand's fingers in each other past the glove as made (mm):

| Gun | psi, tau, roll | The plate | The axis | The forearm on the gun | Thumb, index, middle, ring, little | In |
|---|---|---|---|---|---|---|
| AK-74M | 30, 2.5, -3.75 (the same) | 2.0, 33.3 (the same) | 4.5 (the same) | (+0.87 -0.32 -0.39) (the same) | 56, 37, 41, 49, 26 to 56, 37, 41, 46, 26 | 1.19 to 0.00 |
| AEK-971 | 25, -1.2, 3.75 (the same) | 2.8, 32.1 (the same) | 4.0 (the same) | (+0.91 -0.22 -0.36) (the same) | 45, 40, 41, 44, 20 to 45, 40, 40, 42, 20 | 1.19 to 0.00 |
| AN-94 | 40, 6.2, 0 to 25, 2.5, -3.75 | 2.8, 30.7 to 2.8, 33.4 | 6.2 to 4.5 | (+0.76 -0.45 -0.47) to (+0.91 -0.27 -0.33) | 42, 43, 47, 50, 22 to 56, 37, 41, 47, 35 | 1.32 to 0.40 |
| RPK-74M | 30, -5.0, 11.25 (the same) | 2.8, 32.4 to 2.8, 32.9 | 12.3 (the same) | (+0.86 -0.39 -0.32) (the same) | 59, 38, 37, 40, 24 to 59, 36, 35, 35, 16 | 1.18 to 0.00 |
| AKS-74u | 40, 2.5, 0 to 30, -1.2, 3.75 | 2.8, 32.0 to 2.8, 32.2 | 2.5 to 4.0 | (+0.77 -0.40 -0.51) to (+0.87 -0.26 -0.43) | 46, 40, 43, 48, 18 to 55, 39, 41, 42, 19 | 1.19 to 0.28 |
| G3A3 | 20, 6.2, 0 to 20, 10.0, 0 | 2.8, 30.4 to 2.8, 29.0 | 6.2 to 10.0 | (+0.93 -0.15 -0.32) to (+0.93 -0.21 -0.31) | 62, 43, 47, 52, 40 to 65, 48, 51, 55, 43 | 1.00 to 0.22 |
| KH2002 | the same table: its numbers bit for bit, its comment with the new measure | | | | | 0.00 |
| M16A4 | 25, 13.8, 0 to 25, 10.0, -3.75 | 2.0, 25.1 to 2.0, 25.6 | 13.7 to 10.7 | (+0.88 -0.34 -0.33) to (+0.89 -0.28 -0.35) | 38, 20, 56, 18, 21 to 60, 49, 54, 13, 17 | 12.42 to 0.03 |
| M4A1 | 45, 10.0, -3.75 to 45, 10.0, 7.5 | 2.1, 25.9 to 2.9, 23.9 | 10.7 to 12.5 | (+0.70 -0.35 -0.62) (the same) | 49, 29, 53, 13, 8 to 63, 15, 55, 13, 15 | 13.62 to 0.38 |
| UMP-45 | 35, 13.8, -3.75 to 40, 6.2, 7.5 | 2.0, 26.3 to 2.8, 26.4 | 14.2 to 9.8 | (+0.80 -0.34 -0.50) to (+0.76 -0.22 -0.61) | 61, 46, 56, 61, 44 to 63, 15, 51, 50, 8 | 13.04 to 0.33 |
| Mk11 | 50, 2.5, 3.75 (the same) | 2.0, 32.2 to 2.8, 31.8 | 4.5 (the same) | (+0.64 -0.12 -0.76) (the same) | 47, 34, 39, 43, 23 to 23, 36, 39, 44, 28 | 0.00 to 0.64 |
| Saiga 12K | 65, 2.5, -3.75 to 30, 6.2, -7.5 | 2.9, 34.0 to 2.9, 33.5 | 4.5 to 9.8 | (+0.42 -0.29 -0.86) to (+0.86 -0.24 -0.45) | 60, 33, 34, 48, 13 to 53, 36, 43, 50, 41 | 0.00 |
| AS Val | 55, 2.5, -3.75 to 50, 6.2, -7.5 | 2.8, 33.8 to 2.0, 33.5 | 4.5 to 9.8 | (+0.57 -0.26 -0.78) to (+0.64 -0.31 -0.70) | 33, 32, 36, 47, 25 to 56, 34, 42, 51, 32 | 2.35 to 0.69 |

Every one: the plate's middle 2.0 to 2.9 mm off the palm's middle and 23.9 to 33.5 mm out (b2: at most 15; 22 to 38),
the axis 4.0 to 12.5 degrees off the palm's normal (b2: at most 30), the forearm from behind (z -0.31 to -0.76; b2: at
most -0.30) and below (y -0.12 to -0.39), every tip 8 to 65 mm above the plate (b2: at most 75). On the magazine (b1):
the palm's skin 1.5 to 2.5 mm in, no part more than 1.5 in, each finger whole no more than 1.5 (before: the M16A4's
index whole 2.2); clear of the gun's own shape (b3). On the M4A1 the thumb now runs higher up the magazine's left side
(63 mm, was 49) and the index lower round it (its last part 15 mm above the plate, was 29). The right hand: 0.0 on all
thirteen, every pair.

The Mk11 and the Saiga 12K changed though nothing of theirs was in another: the search, wider now, found grips its own
score likes better. The Mk11's thumb from 47 mm up the side to 23: its old grip was the first of the twelve (laid again
joint by joint, its ring 2 mm lower) and scored 1.5 under the pick. The Saiga 12K turned 35 degrees about the magazine,
its forearm more from the gun's left and less from behind. Their 843daf3 tables pass b8 as they were; `git checkout
843daf3 -- src/magposes/mk11_base.h src/magposes/saiga12k_base.h` brings them back, magbasetest passing either way.

tools/wholefit.cpp (the thirteen on their magazines and their guns' shapes, either hand): nothing sinking drawn whole
(79 tables, none over 1 mm). The deepest any part of the thirteen goes into what it holds is now the AKS-74u's right
thumb, 4.2 mm (its left thumb 0.5: the right hand is the left's exact mirror about the magazine's middle, b5, so what it
holds isn't the same mirrored there), then the AS Val's right ring 2.7; before, the Mk11's right thumb 3.5 and the AS
Val's right ring 3.3 (14.5).

### 15.7 The check: magbasetest b8

As 15.2, on each of the thirteen, both hands, seated (`handmag::GloveFor`'s base glove, the magazine seated) and in the
hand (the glove turned 35 degrees about a slanted axis and moved 1.2 m, as a controller might hold it); the thumb and
the index first, then every pair, and the deepest pair's parts; FAIL past `kIntoMost`. On the 843daf3 tables 105
checks, 10 failed: b8 on all but the KH2002, the Mk11 and the Saiga 12K (the G3A3 at 1.00, just over). On the new
tables 105 checks, none failed; the most 0.69 (the AS Val's left index's knuckle in its thumb's middle part).

heldmagtest g8 (a palm up every centimetre over the magazine and the handguard) counted one of the G3A3's places
"elsewhere than within 6 cm of the base grip's place" with its new table: a place 6.000 cm from it, 0.06000 m to
handmag (taken, the share 1) and 0.06001 to the test, past the test's 1e-5; the test's allowance is now 1e-4 (0.1 mm).
Every `build\*test.exe` but xrtest and playtest, from the worktree's root: 109 run, none failed.

### 15.8 Pictures

`tools/basegripview.cpp` also writes `<shape>_closeup.bmp`: the left hand's base grip on the seated magazine from the
player's eye (its first tile's view), 11 cm across round the thumb's and the index's last parts, 800 px square. The
after pictures (14.10) are remade from the new tables, and `M4A1_overview.png` (the first base grip, the base grip, the
middle grip, four views each) has that close-up under its rows.

### 15.9 Not sure yet

- Nothing of it had run in the game; how it reads in the headset is the owner's call (since 2026-12-10 the M4A1's has,
  section 16).
- b8 sees a finger in its neighbour only past what the glove has as made, up to 10.6 mm (the index and the middle, at
  their roots): a finger sliding into the one beside it within that isn't counted.
- The new grips moved more than the crossing needed on some guns: the AN-94's and the AKS-74u's hands turned 10 to 15
  degrees about the magazine, the UMP-45's index and little finger close low (15 and 8 mm), the M16A4's thumb and index
  are higher (60 and 49 mm, were 38 and 20), and the Mk11 and the Saiga 12K changed with nothing to fix (15.6).
- The rule holds the base tables, not the game's own poses (its fist's thumb is 4.2 mm in its middle finger past as
  made, 15.2) nor the middle grip's tables, untouched by rule (the left hand: the AK-74M's and the AEK-971's middle
  finger in the ring 2.5, the AKS-74u's 3.3, the Mk11's ring in the little finger 2.7, the UMP-45's 0.8).
- The AKS-74u's right thumb is 4.2 mm into what it holds, the deepest of the thirteen and deeper than any before (15.6);
  no check holds the right hand on the magazine but as the left's mirror (b5).
- The solid's box is written out axis by axis (`PoseSolid`): as std::min and std::max of each axis in one statement over
  the strided floats, this build's optimizer left it wrong and every point fell outside, nothing measured. Written out,
  it agrees with the winding number at every point tried.
- The search's measure (every 4 mm) reads up to 1.5 mm under the 1.5 mm one in a deep crossing; the pick is by the
  finer one.
- The right hand reads 0.0 where the left reads up to 0.69: the right glove's skin isn't the left's mirror exactly.
  basegripview draws the right hand as the left glove mirrored; the game and b8 use the right glove's own skin.
- The fit takes 16 minutes for the thirteen (was under two).

## 16. On by default (0.1.22, 2026-12-10)

### 16.1 What the owner said

He tried the base grip in the headset on 2026-12-10 (Operation Guillotine, the M4A1, `magbase 1`, the tables of section
15) and asked for it in the download. Only the M4A1 has been tried in the game; the other twelve tables (the AS Val's
only with `asval 1`) are fitted and checked outside it (sections 14 and 15).

### 16.2 What changed

- `src/skin.cpp`: the read's default with no `magbase` line is on (`int magBase = 1`), and so is its reset with no
  weapon.txt (`handmag::SetBaseGrip(true, 0.5f)`). `magbase 0` gives the middle grip alone, bit for bit as before
  (section 7); `magbase 1` and `magbase 1 <split>` as before. The `Magazines:` line is said at weapon.txt's first read
  with the grip on (handmag's own start being off), and with `magbase 0` it names the default.
- `src/handmag.cpp`: its own start stays off (`g_baseOn` false). skin.cpp's read, or its reset with no weapon.txt, sets
  it at the first frame, before any level; a test that links handmag alone has the old way (magbasetest b7).
- Comments only in `handmag.h`, `magposes.h`, `asvalrows.h`, `hands.cpp` and the tests below.

### 16.3 Every other gun as before

The base grip reaches a gun only through its row's base table (`Gun::baseHold`, `baseFingers` and `basePlate`, set by
`WithBase` or the row's own fields): the thirteen. With none, `BaseFromBelly` and `BaseOnPull` are false, `BaseShare`
-1 and `BaseTakes` false, and `g_base` is never set, so the magazine is held by its middle exactly as with `magbase 0`.
The rows with none: the SCAR-H's, the Comrades street guns' (the F2000, the SG 553, the MP7, the G36C and the P90, each
the mod's only with its word) and the belt boxes' (the M240, the M249 and the PKP). The M416's magazine is `pouch.cpp`'s,
and the pistols', the shells' and the launchers' rounds are their own modules': none of them is handmag's. The AS Val
with `asval 0` is the game's own, with no row of the mod's.

### 16.4 The tests

- **heldmagtest g12** (new): the nine rows with no base table, the grip on: never offered it (`BaseFromBelly`,
  `BaseOnPull`, `BaseShare` at the middle grip's turn and at a palm up under the magazine, `BaseTakes` there), and g1's
  scripted run (85 frames: the seated one taken and pulled out, let go of, squeezes round its bottom, a fresh one from
  the belly brought under the empty well) every field of every frame the same with the grip on as off.
- **weaponwordstest w8** (new): skin.cpp's read with no line on, its reset with no weapon.txt on, the word alone on, and
  none of them written off.
- **magbasetest b7**: handmag's own start off before any `SetBaseGrip`, as before (its text now says a player's default
  is skin.cpp's).
- Every `build\*test.exe` but xrtest and playtest, from the worktree's root: 109 run, 109 pass.

## 17. Off by default again (0.1.23, 2026-12-11)

The owner, 2026-12-11, as 0.1.23 went out: "I would remove the base magazine hold for now.. it needs more work and I'm not too
worried about it so turn it off for everyone including me.. we'll work on that later in the polishing stage". So the default is
off again, as in 0.1.21: skin.cpp's read with no line `int magBase = 0;`, its reset with no weapon.txt
`handmag::SetBaseGrip(false, 0.5f);`. "magbase 1" still turns it on, with the thirteen tables as they are; nothing else of it
changed. weaponwordstest w8 now holds the default off; heldmagtest g12 and magbasetest b7 turn it on and off as each check says, as
before. The owner's own weapon.txt says "magbase 0". It comes back in the polishing stage.
