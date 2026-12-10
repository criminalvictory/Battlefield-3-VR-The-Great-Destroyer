# AS Val: a held gun, its magazine and its bolt handle by hand (Comrades)

Measured 2026-12-09 in Comrades' parking deck by the main session (nobody in the headset: weapon.txt `forceheadless 1`, `standin 1 0 0`,
`heldlog 1`), built offline the same day on `lane-asval-1209`. **Not yet run in the game**: everything under "In VR" comes from the rows and the
offline tests. The rows are in `src/asvalrows.h`, each with its source; `tools/asvaltest.cpp` holds them to the gun's mesh, its recordings and its
data.

**Why.** The owner at the start of Comrades, 2026-12-09, after playing Operation Guillotine through: "I can't play Comrades because it's not in VR.
It's like a flat. It's a 3DOF in terms of my gun and stuff." The AS Val is Dima's starting gun (his kit: slot 0 the AS Val with its Kobra, 1 the
AKS-74u with its PK-A, 6 the M67, 7 the machete) and it had no held row, so `DrawHeldPart` never placed it and Dima's arms stayed the game's. The
live log said so every 10 s from 07:43 to 07:46: "Dima's arms: the last 10 s, 0 of his draws drawn by the Marines' rows (your own hands), 10066 as
the game sent them". With the AKS-74u in hand (key 2) the same line said 10066 drawn by the Marines' rows and 0 as the game sent them, both eyes'
pictures alike (his green sleeves, the player's hands on the gun): Dima's arms (`src/dimaarms.h`, [dima-arms.md](dima-arms.md)) work with a held
gun. The AS Val's row was the missing piece.

**On by default.** weapon.txt `asval 0` gives the game's own AS Val back (drawn flat at the view, as before this work); the line taken away, or
`asval 1`, turns it on again. Each change is logged: "Held gun: the AS Val held and worked by the mod (weapon.txt asval 1, the default: ...)" or
"Held gun: the AS Val the game's own, as before it (its hold and its reload: weapon.txt asval 0)". Why on: without it Comrades plays flat from its
first minute, and everything the hands need is measured from the gun's own recordings (its palms, its zoomed eye, its reload's hands), none of it
guessed or borrowed from another gun; its magazine and handle by hand are the AK family's block the owner approved on the AN-94 and the AK-74M. Only
its kick is not measured (a placeholder, as every gun not yet recorded).

**The way back is one edit.** The default is `asvalrows::kOnByDefault` (`src/asvalrows.h`) and nothing else: skin.cpp's flag starts from it
(`std::atomic<bool> g_asVal{asvalrows::kOnByDefault}`), its reset with no weapon.txt goes back to it (`g_asVal.store(asvalrows::kOnByDefault, ...)` in
`ReadWeaponSelection`), a read with no `asval` line takes it (`int asval = asvalrows::kOnByDefault ? 1 : 0;`: the three places a flip must reach; the
review of 2026-12-09 found the first draft of this note naming only the first two, and with the read's own `int asval = 1;` left, every read of a
weapon.txt with no `asval` line, the owner's among them, would have turned the gun on again), and its change line says "the default" by it (off by
default, the lines read "weapon.txt asval 1: ..." and "weapon.txt asval 0, or no line: the default"). asvaltest A7 holds all of them to it and fails on
any written as a bare `true`, `false`, `1` or `0`. So if the runbook (section 7) finds the gun wrong in the game, the main session sets
`kOnByDefault = false`, rebuilds, and tells the owner `asval 1` turns it on. **Nothing of it has run in the game yet (section 9): no release (a players'
download) carries it on until the runbook's R1 to R7 pass**; a release made before then is built with `kOnByDefault = false`.

## 1. The data

### 1.1 Sources

Read in place in the main checkout (read only) and copied into the worktree's `build\`:

- `build\mesh_15012_0_*`: its body dumped in play (`dump 15012 0`), its palette at rest.
- `build\survey\ASVal_partial.bin` (`allrec 12`, a tactical reload) and `ASVal_empty.bin` (`allrec 16`, the gun fired dry into the floor, its empty
  reload, then a second, tactical reload). `ASVal_empty_noreload.bin` (the gun was full: a failed try) is **not used** (the critic's amendment 7):
  the palms come from the still stretches of the other two, the bolt's lack of a catch from `ASVal_empty`'s start (fired dry just before).
- `build\survey\ASVal_zoom_all.txt` (`drawscan 40` zoomed): "15012: the view in its bone 1: eye (0.000 0.104 0.153), forward (-0.0019 -0.0003
  1.0000), the game's FOV 40.00".
- The game's own files (`tools\gamesounds.exe`, read only): `--mesh weapons/asval/asval_1p_mesh` (the rounds 312/15012, the irons' dots 126/15324,
  the depth pass 15450/15450, each with its skeleton line), `--mesh weapons/accessories/kobra/kobra_1p_mesh` (its glass 210/0), `--dump
  weapons/asval/` (firing data, sockets, gun sway, the skeleton at rest) and its two reload waves.
- `tools\recoil\stances.tsv` (its GunSwayData, numbers no other gun has) and `kick.tsv` line 50.

### 1.2 What the game draws

| Draw | Key | Bones |
| --- | --- | --- |
| Colour | 15012/0 | 0 the slide (Wep_Slide: the carrier's side and the bolt handle's knob, on the RIGHT), 1 the frame (Wep_Root), 2 the trigger, 3 the magazine |
| Rounds | 312/15012 | 0 Wep_Mag_Ammo |
| Irons' three dots | 126/15324 | 0 the frame (a 1.6 mm strip of light on the suppressor: the rear pair at z 0.554, the front one at 0.886) |
| Depth | 15450/15450 | the colour's four, then 4 the rounds |
| Sight rail | 4689/0, depth 4689/4689 | its own buffer, bone 0 at the blueprint's socket #77 (the AN-94's own rail mesh) |
| Kobra | 6492/210, glass 210/0, marks 18/0, depth 6492/6702 | `kHeldSights`' Kobra row (any gun), on the rail at socket #82 |

One buffer: 61800 index bytes (15012 + 312 + 126 of colour, then 15450 of depth), 302896 vertex bytes. No other held row uses 15012, 15450 or
15324. In every frame of both recordings the depth pass's bones are the body's and the rounds' (asvaltest A1).

### 1.3 On the frame (bone 1: x left, y up, z to the muzzle, metres)

- Rests: the slide (-0.018937 -0.051174 0.032413), the trigger (0 0.054977 0.153949), the magazine (0 0.112314 0.331722), all unturned.
- **Magazine** (20 rounds of 9x39, steel): 18.8 cm tall, its top y 0.0261 over z 0.370 to 0.414, the receiver's underside at -0.006, its bottom
  -0.1616; 2.9 cm across; curved forward: its back edge z 0.3724 at the underside, 0.3877 at y -0.084, 0.4053 at -0.158 (its base, for the base grip
  of `lane-magbase-1209`: (0 -0.158 0.405)). The well's lowest lip y -0.0233 at z 0.44 to 0.46. The release paddle behind the well: 2.8 cm wide
  (narrowing to 1 cm below y -0.05), y -0.029 to -0.056, z 0.356 to 0.378; the release's point (0 -0.045 0.375) 3.7 mm behind the magazine's back
  edge at its height.
- **Bolt handle:** the slide bone's knob on the right, x -0.0307 to -0.0261, y 0.0218 to 0.0296, z 0.4318 to 0.4392 (middle (-0.0284 0.0255
  0.4355)).
- **Muzzle:** the built-in suppressor's front face, z 0.9023 to 0.9053, y 0.0036 to 0.0443 (middle 0.024). The game's silencer flash
  (`fx_muzz_generic_silencer_1p`) starts at z 0.86, 4.5 cm inside it.
- **Port:** its shell effect (`fx_shellejection_m_russian`, the AK-74M's) at (-0.008 0.028 0.40), turned 9 degrees about y zoomed, on the slide's
  span (z 0.357 to 0.444).
- **Sights:** the zoomed eye (0 0.104 0.153), FOV 40, forward (-0.0019 -0.0003 1): one sample, 0.11 degrees right and 0.017 down, inside the sway (the
  AKS-74u's samples wander 0.1 degrees), so the line is taken along z (up 0, right 0) at the eye's height until the runbook's R3 gives a mean. The
  Kobra's glass at its socket: z 0.4555 to 0.4560, y 0.091 to 0.116, its middle 0.1036, 0.4 mm under the eye's height. Nothing of the gun's own mesh
  comes within 4 cm of that line (its top, y 0.0603, the nearest); the rear of the sight rail is at z 0.316.
- **Palms at rest** (the mod's convention, skin.cpp's palm points on the right hand's root and the left palm): right (-0.0316 -0.0795 0.1909), left
  (0.0027 -0.0349 0.5175), each still stretch's mean within 0.25 mm of these. Dima's gloves' entries 7 and 4 (bones 122 and 50) are the Marines'
  entries 37 and 1 (`dimaarms.h`), so the rows' palms are the Marines' convention: the same row serves an AS Val in the Marines' gloves.

### 1.4 What the game does

- **Hold:** the right hand on the pistol grip, the left under the handguard just ahead of the magazine.
- **The tactical reload** (`ASVal_partial` 4.25 to 6.2 s; the second change in `ASVal_empty`, about 7 to 8.3 s): the left hand takes the magazine low on
  its left side, rocks it off its front hook 18 degrees in 110 ms (4.59 to 4.70 s), carries it away; the same bone comes back as the fresh one,
  turned about 31 degrees bottom forward, its top **2.7 to 3.1 cm under** where a turn about the hook would put it (it hooks low and rises), rocked
  home at 5.64 s.
- **The empty reload** (`ASVal_empty`, from 2.93 s): the magazine the same way (rocked off 3.31 to 3.42 s); the fresh one sits on the hook turned
  30.5 to 30.6 degrees for 80 ms (4.16 to 4.23 s), its top within 1.8 mm of the turn about the hook, then rocked home (seated 4.41 s). Then the left
  hand goes over the top of the gun to the knob on the right and draws it straight back 9.96 cm (5.031 to 5.156 s; x and y within 0.03 mm, turned no
  more than 0.07 degrees), holds it till 5.266 s and lets go: it springs home by itself by 5.406 s. **No bolt catch:** the slide stays at rest
  through the dry fire before that reload.
- **The rounds** sink into the magazine up to 2.4 cm in each of the game's reloads (`ASVal_partial` 4.33 to 5.3 s; `ASVal_empty` 3.0 to 3.75 and 7.0
  to 7.7 s: 57 of 863 and 131 of 1152 frames); outside those they sit on the magazine to 0.12 mm. The mod's reload by hand draws them at the seat.
- **Counts:** 21 as the game counts them (20 and one), 900 rounds a minute, 333 m/s (its 9x39's real speed is 295: bulletspeed leaves the game's
  faster one alone).
- **Waves** (10 ms levels, not heard): the long one (3.367 s, the empty reload): the magazine rocked off and pulled 0.32 to 0.53 s, the fresh one
  hooked 1.18 to 1.29, rocked home 1.38 to 1.49, the handle drawn 2.11 to 2.23 (the wave's loudest), the bolt home 2.29 to 2.43. The recording's bones
  have the same moments 0.0 to 0.06 s later. The short one (2.100 s) has the magazine's alone.

## 2. In VR

One row in each per-gun table, no new mechanics code: the AS Val is an AK, and the AK family's block in `handmag.cpp` is untouched.

- **Hold:** on its measured palms at once (no stand-in second, nothing learned first), either hand (the hand that takes it is the trigger hand, the
  other holds the handguard at the left palm's place, mirrored for a left-hander). Dima's gloves on it in Comrades (`dimaarms`), the Marines'
  anywhere else. Its fingers settle on its collision shape.
- **Magazine:** no button. Either free hand squeezes on it (grip or trigger) and rocks it off its front hook; a little over 5 cm down it is free. A
  fresh one from the belly goes home by itself near the well, drawn to the mouth turned 31 degrees and rocked up about the hook. A fresh one swept
  into the old one's back edge at 1.3 m/s or more knocks it out (the Afghan flick); slower, it only touches. X held is the game's own reload,
  untouched.
- **Bolt handle:** grip or trigger near the knob closes the game's own hand on it (over the top, its empty reload's), or a fist from below when the
  palm faces up. Drawn half its 9.96 cm and let go, it chambers; it springs home (the mod's spring, `handmag.cpp`'s `kLeverSpring` 0.06 s, every
  lever's; the game's own takes 0.13 to 0.14 s). Run dry, the trigger is stopped until a magazine is in and the handle drawn (its recoil row's body
  and shape: the hidden round).
- **Sights:** the Kobra on it is `kHeldSights`' Kobra (the same mesh: its glass at this gun's socket sits on the measured eye's line to 0.4 mm). The
  bullets start on the line through its glass along the gun's z (`kUp` 0), where its marks are drawn. With `kobraline 0` (the default) the marks are
  every gun's: on this gun about 38% larger than the flat game draws them (its marks 58.5 cm ahead of the eye against the generic 42.4 cm). Its own
  `sightlines.h` row waits for R3 (section 6).
- **Recoil, scatter, bullets:** its scatter row 20 (its own GunSwayData), 333 m/s in `IsBulletSpeed` (without it the held gun's bullets would never
  start from it), its kick the physics placeholder (kick.tsv's 1.0 and 1.4, an SMG's: 1.5 cm back and 1.9 degrees up a shot) until R4 records it;
  its climb, sideways and spring from its data.
- **Body, shape, magazine on the ground, casings:** `gunbodies.h` kAsVal (19 hull points, 2.5 kg, 20 rounds of 23 g), its collision shape
  `build\guns\asval.bin` made on each player's PC from `shaperecipes.h`'s row (the slide and the magazine left out), the dropped magazine a curved
  steel box (`loose.cpp`), its casings the AK-74M's effect at its port (`casings.cpp`).
- **Sounds:** its own long wave cut into `mag_out_asval` 0.315 to 0.545 s, `mag_in_asval` 1.375 to 1.525, `lever_asval` 2.095 to 2.235, `bolt_asval`
  2.285 to 2.455, by the waves' levels inside windows opened earlier than the bones' moments (the critic's amendment 14: the AKS-74u's sounds come
  about 0.08 s ahead of its bones). No new sound.
- **Holsters:** the AS Val the right shoulder's (slot 0), the AKS-74u the left's; the wire cut's forced machete and slot 0 (holstertest KC1).

## 3. The rows, file by file

| File | What |
| --- | --- |
| `src/asvalrows.h` (new) | every number above, each with its source; `kOnByDefault` (the default's one place, section 0); `kMag` (the AK block: top, grab, paddle, hook, mouth, knob, travel, rock-in 31 degrees, back edges, fitted hands, no button, no bolt catch); `static_assert(kReloadMeasured == fitted holds)` |
| `src/skin.cpp` | `g_asVal{asvalrows::kOnByDefault}`, its reset and the read's default by it, the word `asval` (`WordAt`) and its change line ("the default" by it); `kOptInAsVal = 6` in `KindOn` and `OptInRowsOneEach`; `kAsValBones`; the `kHeldKinds` row; `kHeldParts` (irons, rail, rail's depth); `kHeldEyes` and `AsValEyeRow`; the scatter row 20 and the rows' chain; 333 in `IsBulletSpeed`; a log line when a held gun's bullets' start is dropped, once a place (the critic's amendment 2: before it, a place no longer like its data, its speed not in `IsBulletSpeed` among the rest, was dropped without a word) |
| `src/magposes/asval.h`, `asval_lever.h`, `asval_lever_under.h` (new) | its fitted hands: the magazine as its tactical reload holds it, the knob over the top as its empty reload has it, a fist from below (section 5) |
| `src/magposes.h` | their three include lines |
| `src/gunprofile.h` | `{"asval", "AS Val"}`, row 23 after the M98B's |
| `src/shaperecipes.h` | `kRestAsVal` (its trigger) and the row `{"asval", 1, "0,3", {48, 93, 358}, ...}` |
| `tools/gunbodyfit.cpp`, `src/gunbodies.h` (made by it) | its row and kAsVal |
| `src/loose.cpp` | its dropped magazine: box, sweep 3.6 cm, sag 3.2 mm, 0.12 kg, 23 g a round, 20 |
| `src/casings.cpp` | its casing: `k545` at its port, 9 degrees zoomed |
| `tools/recoil/kick.tsv`, `src/recoilguns.h` (made by `recoilgen.ps1`) | body 15012, shape asval; still the physics placeholder |
| `tools/gamesounds.cpp` | the alias `{"AS Val", {"asval", "as_val"}}`, `kAsValLong` and its four cuts |
| `tools/dimagloves.h`, `tools/dimagloves.cpp` (new) | a recording of Dima's arms given the Marines' gloves' records, for magfit |
| `tools/asvaltest.cpp` (new) | A0 to A10 (section 4) |
| shared tests | the AS Val's rows in heldmagtest, otherhandtest, leverfingerstest, stretchtest, loosetest, learntest, magseattest, seatresttest, profiletest, dimaarmstest (d6: its keys are not Dima's), bulletspeedtest (333), m98btest (the AS Val's spread row after the M98B's) |
| `CMakeLists.txt`, `tools/selftest.ps1` | the `asvaltest` (with `src/handpose.cpp`, for A10's glove) and `dimagloves` targets; the Offline row |

Not touched: `handmag.cpp`/`.h`, `dimaarms.h`, `hands.cpp`, `input.cpp`, the knife, scope and launcher files, `sightlines.h` (its row waits for R3),
`injector\`.

## 4. The offline checks

`build\asvaltest.exe [build folder [src folder]]` reads the worktree's `build\` (dumps and recordings) and the sources; each check that needs a file
it lacks is skipped with the command that makes it (none is failed for a missing file). 23 checks on 2026-12-09, all passing:

- **A0** the rows themselves: `kMag` holds every named place; the AK block's flags; the sights along z at the eye's height; palms and eye measured,
  kick not; the clips in order inside the long wave; the handle's moments in order; row 20, 333 m/s, "asval".
- **A1** the game files' skeleton lines (body Wep_Slide, Wep_Root, Wep_Trigger, Wep_Mag; rounds Wep_Mag_Ammo; irons the frame; depth the body's four
  and the rounds'); in both recordings, every frame: the depth pass the body's and the rounds' bones, the irons' bone the frame, the first frame at
  the rests (0.00 mm), the rounds on the magazine to 1 mm outside the game's reloads (0.12 mm at most) and sunk no more than 2.5 cm in them.
- **A2** the magazine against its mesh: its box, top, grab (a slice of its triangles half way down what hangs under the receiver), back edges (0.71 mm
  at most), the release in the paddle and 3.7 mm behind the magazine, the hook 3.1 mm from its top's front corner, the mouth clearing the lowest lip
  (the top dropped 5 cm: 0.6 mm under it). And the fresh one on its hook in the recordings (turned 30 to 31.6 degrees): in the empty reload its top on
  `Rock`'s path to 1.8 mm (7 frames); in both tactical reloads 27 to 31 mm under it, between `Rock` and `HookedAt` (critic's amendment 5).
- **A3** the knob the middle of the knob's vertices, on the right; in `ASVal_empty` the slide at rest until 5.031 s (no catch), 9.96 cm straight back,
  at full travel 5.141 to 5.266 s, home 5.406 s; in `ASVal_partial` never moved.
- **A4** the palms over four still stretches (0.24 mm at most).
- **A5** the zoomed line (the rows' eye and forward; the same line in the other bones less their rests, 0.69 mm); the Kobra's glass at its socket
  (z 0.4557, its middle 0.1036) and the eye at its height (0.4 mm).
- **A6** the muzzle the suppressor's front face, the data's flash 4.5 cm inside; the port on the slide's span, on the right.
- **A7** skin.cpp's text: the row, its bones, the word's default `asvalrows::kOnByDefault` in its three places and its change line, none of them a
  bare `true`, `false`, `1` or `0` (section 0), `WordAt`, said; opt-in 6, the spread row and chain, 333, `kHeldParts`, `kHeldEyes`, the palm points A4
  copies, the dropped bullets' line. A copy of skin.cpp with the flag and its reset turned to `false` and the read's default left (the half-done flip
  the review of 2026-12-09 warned of), or with `int asval = 1;` back, fails it.
- **A8** gunprofile (row after the M98B's), `shaperecipes::Find("asval")` (shapemaketest only collects quoted names), `gunbodies::For("asval")`,
  loose.cpp, casings.cpp, kick.tsv and recoilguns.h, gamesounds (alias, wave, the four cuts at `asvalrows.h`'s times), bulletspeedtest.
- **A9** `dimagloves.h` on both recordings: a Marines' gloves' record (45 bones) after every one of Dima's (1726 and 2304), none missing, their palms
  Dima's own to 0.01 mm, the two records of each frame the same in every used entry (the critic's amendment 6: one cache).
- **A10** the hand on the bolt handle from below against the gun's mesh and the gloves' dump, as magfit measures its lever fits (the gun less its
  slide bone, what lies between its two sides in it, and the slide bone alone; 2 mm cells, as m249test's w4 its M249's): its palm 4.0 mm off (8 at
  most), the index's tip on the knob (-1.0 mm, 3.5 mm from its middle), the deepest part 1.0 mm in (4 at most). The first fit's table fails it (its
  palm 29.7 mm off: section 5).

The whole suite (every `build\*test.exe` but xrtest and playtest, from the worktree's root): 99 tests, all passing; `campaigntest`'s check 6 (a
30000-character line judged in under 1 ms) missed once (1.3 ms) while other lanes were compiling and passed when run again. After the review of
2026-12-09 (the fit from below, the default's one place, A10), rebuilt with no new warning: 99 tests, all passing, twice (before and after the last
rebuild); stretchtest 18, leverfingerstest 232 (the AS Val from below by either hand among them), heldmagtest, otherhandtest 190, asvaltest 23.

## 5. How the tables were made

```
dimagloves build\survey\ASVal_partial.bin <temp>\ASVal_partial_gloves.bin   (and ASVal_empty)
magfit build asval.bmp 15012 1 3 -0.006 AsVal src\magposes\asval.h grip <temp>\ASVal_partial_gloves.bin 4560 5550
magfit build lev.bmp 15012 1 0 0.03 AsValLever src\magposes\asval_lever.h vanilla <temp>\ASVal_empty_gloves.bin 5031 5266
magfit build und.bmp 15012 1 0 0.03 AsValLeverUnder src\magposes\asval_lever_under.h under -0.0284 0.0255 0.4355 palm 7
gunshape build build\guns\asval.bin 0.003 15012 1 0,3
gunbodyfit build src\gunbodies.h
powershell -File tools\recoilgen.ps1
gamesounds --mesh weapons/asval/asval_1p_mesh --out build\gamemesh\asval_1p_mesh
gamesounds --mesh weapons/accessories/kobra/kobra_1p_mesh --out build\gamemesh\kobra_1p_mesh
```

- The grip window: the left palm still on the magazine, rigid, from 4.56 to 5.55 s of the tactical reload (143 frames, the steadiest 5375 ms); fitted
  y -0.088, slide 0.403, tilt 2: the palm 12 mm off the magazine, the finger bones from 3.5 mm into it to 11 mm off (the AKS-74u's: 15 mm, 3.5 in to
  11 off). The lever window: the game's hand at the knob 5.031 to 5.266 s (36 frames, the steadiest 5234 ms).
- From below, the palm kept within 7 mm of the gun or the knob (`palm 7`, as the M249's and the PKP's fits from below since the review of
  2026-11-18): the palm 3.0 mm off, the fist beside the receiver's right side a little under and behind the knob (the hand's middle at (-0.070 0.007
  0.386)), the index's tip on the knob (-0.5 mm), the thumb's first two parts on the receiver (-1.0 mm) and its tip 31 mm free, standing up beside the
  receiver as the AKS-74u's thumb does in its own fit from below; nothing of the hand in the gun. The review of 2026-12-09 found the first fit (the
  same command without `palm 7`) with its palm 29.7 mm off: the worst of the ten fits from below (the others -0.5 to 10.4 mm, the AKS-74u's 10.0), a
  fist hovering by the gun, what the owner turned down on the SCAR-H's handle the same morning; asvaltest A10 now fails a palm more than 8 mm off.
  `palm 10`, `15` and `20` give the very same table (byte for byte, 2026-12-09): if R5's film shows the free thumb tip wrong, a looser bound is no way
  out; the thumb would need a fit of its own.
- Over the top, the game's own hand (`vanilla`): its palm 6.1 mm off the slide. Measured against the whole gun with no fill between its sides (1 mm
  cells), its little finger's first part lies 5.5 mm into the receiver at the knob's rest, as the AKS-74u's own game hand does there (5.5 mm; the
  Saiga-12K's 2.5): the game's hold, taken as it is, for R5's film to look at.
- `dimagloves` writes into a temp folder of its own (each recording 90 to 120 MB given the gloves), never into the live `build\`; it refuses an output
  that's there.
- `magfit` writes a `.start` file beside its header: not kept in `src`.

## 6. Changed from the design, and why

None of the critic's 14 amendments is rejected. Applied: 1, 8, 10, 11, 12, 13 in the runbook; 2 (the dropped place's log line, R4 reads the write
itself); 4 (the shared tests' rows); 5 (A2 against `Rock` and `HookedAt`, and the reload it copies, below); 6 (one cache); 7 (palms and the bolt's
catch from the two used recordings); 9 (A1 outside the sink windows, the rounds drawn at the seat, R2's seat lines); 14 (the cut windows); and the
smaller points (`kUp` 0 as `kRight`, the game's spring of 0.13 s said beside the mod's 0.06, 126/15324 named the irons, the AS Val in the static_assert's
message, the marks' 38% told the owner). Amendment 3 resolved another way: see the rounds part below.

The review of 2026-12-09 (two findings, both taken): the hand on the bolt handle from below re-fitted with its palm kept on the gun (`palm 7`: its
first fit's palm stood 29.7 mm off; section 5, asvaltest A10), and the default given one place, `asvalrows::kOnByDefault` (the way back had named
two of its three places; section 0, asvaltest A7).

- **Which reload the fresh magazine copies (amendment 5).** The hook (0 0.021 0.441) is the empty reload's pivot: there the fresh one's top stays on
  `Rock`'s path to 1.8 mm. The tactical reloads hook 2.7 to 3.1 cm lower and rise into the seat. What the player sees is the module's `HookedAt`
  (`Rock` by rockIn·x plus the mouth's drop, mouth·x): at 31 degrees the fresh one is 5 cm under the seat, about 2 cm under the game's tactical
  reload and 5 cm under its empty one, as every AK of the block (the mouth is the drop the top needs to clear the well's lowest lip, measured on this
  mesh). The block is shared and stays as it is.
- **The rounds part in gunbodyfit (amendment 3).** Not added: the rounds (312/15012) lie inside the magazine's top and the receiver, so a fit with them
  gives the same hull and box; with no part there is no dump to await after a merge.
- **The grab** z 0.424, not 0.421: the middle of a slice of the magazine's triangles at y -0.084 (z 0.3876 to 0.4601); its vertices alone are too
  sparse to slice.
- **The dropped magazine's sag** 3.2 mm, not 6: its back, sliced every centimetre down its length, lies at most 3.2 mm behind the straight line from
  its top's back corner to its bottom's (that line's run forward is the sweep, 3.6 cm).
- **Its mass** 2.5 kg empty (the AS Val's public figure), not 2.7 (the AKS-74u's).
- **`kSights`** (0 0.104 0.905): with `kUp` 0 the line is level at the eye's height.
- **The optional `tipBack` line in hands.cpp:** not made. Offline its body never stands (bodytest b1: 0 of 195 drops left standing), but its Kobra
  joins the dropped hull only in play (`AttachmentsOnGun`): R5 drops it.
- **The SCAR-H's 420 m/s** (amendment 2's older bug): not fixed here (another gun's behaviour; the lane changes only the AS Val's). With this
  build its dropped place is now said in the log ("Held gun: its bullets' start at ... isn't there any more: not written") instead of silently: the
  main session's to fix (420 in `IsBulletSpeed` and in bulletspeedtest's copy).

**The Kobra's own line, ready for R3.** With R3's numbers, this row goes into `src/sightlines.h` (used with `kobraline 1` only, as the AKS-74u's),
and `tools/aks74uattachtest.cpp`, which holds every row there to its run's lines, gets its lines:

```
{"AS Val", "Kobra", 15012, {6492, 210}, {0.000f, 0.104f, 0.153f}, <forward: R3's mean>, {0.0000f, 0.0405f, -0.585f}, 0.000013f,
 sightmodels::kKobraMarks, std::size(sightmodels::kKobraMarks), <weapon: R3's projection, the AKS-74u's 6.314f>, 2.747477f, {1.0f, 0.0f, 0.0f}},
```

(marksEye is the eye less the reticle's socket (0 0.0635 0.738); checked on the AKS-74u, the same way gives its glassdump line to 0.4 mm. world 2.747477
is 1 / tan of half the zoom's FOV 40.)

**After a merge into main:** re-run `gunbodyfit build src\gunbodies.h` if `lane-javelin-1209` regenerated `gunbodies.h` too; the include lines in
`magposes.h` meet `lane-magbase-1209`'s (keep both; its base grip will want an AS Val table, its base at (0 -0.158 0.405), `asvalrows::kBase`);
`recoilgen.ps1` after R4's kick goes into `kick.tsv`.

## 7. In the game: the runbook (the main session, nobody in the headset)

**R0. Before.**
- The merged build installed by the main session's own routine (the DLL it replaces kept as `bf3vr.HHMM.dll`). This lane never writes `build\`.
- The PC quiet, nobody in the headset (the films' guard: the log's last `Session state` not 5, `Head rough` under 0.06 mm).
- Back up the live save (`build\saves\user_live_<date>_<time>` with `SHA256.txt`) and copy `build\weapon.txt` byte for byte; weapon.txt only through
  `tools\weaponkeep.ps1` (`WkStart "build\weapon.txt" -HandOver -Name asval`, `WkPut`, `WkBack` at the end whatever happens); give each write 1 s.
- `unfitted 1` is in the owner's weapon.txt: the AS Val doesn't need it (its tables are fitted, `kReloadMeasured` true): leave it.
- God mode on (`bf3vr.ini` `[god] enabled=1`). Fire only through `filmtrigger`, never the mouse.

**R1. Start.** One start through Steam, PLAY CAMPAIGN (never CO-OP); the EA "no local save" box: wait. Load `build\saves\og_Save_IntroStart_2026-12-09`
as the live save (the live one backed up in R0). The ride comes first (74 s, look only), then the gate's wire cut (E: the game forces the machete,
then slot 0). **Watch the ride:** it was approved on 2026-11-01 with the game's own arms and gun; if the AS Val shows in the car, it is now drawn by
the mod: film it, and if it looks wrong say so before the owner plays (`asval 0` gives the ride as it was approved). After the cut the AS Val is in
hand; copy the gate's save (`Save_ParkingDeck`) as `og_Save_ParkingDeck_<date>`. Every step below starts in the parking deck, as the morning's
recordings did.

**R2. Held.** `standin 1 0 0`, `forceheadless 1`, `heldlog 1`. Expect:
- "Held gun: 15012 indices in hand", "Recoil: the AS Val set up from slot 0 (pose N, body 15012): ...", "Free hands: awake (the AS Val in hand)" at
  once (its palms are measured: nothing learned first), "Held gun: 15012: the view on its frame: ... palms known".
- "Dima's arms: the last 10 s, N of his draws drawn by the Marines' rows (your own hands), 0 as the game sent them", N about 10000.
- "Held gun: the AS Val's magazine's seat N taken from the magazine at rest on its frame (the game's palms on it ...)", its four seats: taken at rest,
  never while a reload of the game's moves it (the rounds sink 2.4 cm then; seatresttest replays both recordings: no seat taken from a magazine on its
  way).
- The ammo tracker follows the AS Val, not the AKS-74u's 31 (at 07:22:49 "Ammo: 31 rounds -> 0" was still the AKS-74u's): switch to the AKS-74u and
  back (key 2, key 1): "Ammo: the gun in hand has N rounds loaded, M spare", N up to 21 (the game's HUD's count).
- "Bullets: the AS Val's as the game has them, 333 m/s: its round's real 295 is no faster" (bulletspeed leaves it alone).
- `burstnow` pictures of both eyes: the gun in the stand-in's hand with Dima's gloves on it; the Kobra, rail, irons' dots and rounds with the gun;
  nothing left floating at the head; both eyes alike.

**R3. Zoomed.** `zoom 1`, `drawscan 60`, `glassdump 1`, `riflelog 1`, held 11 s or more:
- the mean of "Held gun: 15012: the view on its frame: eye (...), forward (...)": `kZoomedForward` and, from it, `kUp` and `kRight` (asvaltest A0
  and A5 move with them);
- "Glass 18/0: the view in its bone 0: eye (...)" (expect about (0 0.0405 -0.585)) and "Glass 83_18_0: the view's projection ...": the sightlines row
  (section 6);
- "Recoil: the sights at the eye on the AS Val: its line at the muzzle (0.000 0.104 0.905), 0.00 degrees below its z, the game's zoomed eye at z
  0.153; the Kobra (1.00x), its glass at z 0.456".
Then the `zoom`, `drawscan`, `glassdump` lines out.

**R4. Fire (the critic's amendments 1, 2 and 8).**
- Safe first: build\arms.txt `test guard` (both hands on the gun), `standin 1 -80` (the look 80 degrees down: the recoil tests' rule asks 70 or
  more; the code's own film gate is only 45), `forceheadless 1`, and no squadmate (Kiril, Vladimir) in the line of fire: look before each pull.
- `riflelog 1`, `allrec 8`, then one 2 s pull, `filmtrigger 2 1 1` (900 a minute: the magazine is out in 1.4 s): copy `build\reloadrec.bin` to
  `build\survey\ASVal_dry.bin` (seatresttest s3 waits for it). Then a fresh magazine (X held) and a short pull for the first round's kick,
  `allrec 4` and `filmtrigger 0.15 1 1`. From them: its kick as `KH2002_partial.bin`'s was read, into `kick.tsv` as `recorded` (then
  `recoilgen.ps1`, `kKickMeasured` true).
- The bullets start from the held gun: proof is the write itself, "Held gun: its bullets start at (x y z) from the game's eye (left, up, forward), on
  the Kobra's line", with no "Held gun: its bullets' start at ... isn't there any more: not written"; and hits landing on the marks with the head off
  the line (the rifle-aim test). "Rifle: its bullets' start found in N places" alone proves nothing.
- "Rifle: its scatter's numbers found in N places (its own firing data's)" for row 20.
- Wep_Slide (bone 0) against the frame at each shot in `ASVal_dry.bin`: if it cycles, nothing to do; if it never moves, set `kMag.kickLever` to
  0.08 (the RPK's) and A0's check with it.
- With `casings 2`, the casings from the port; the flash and smoke at the suppressor's front as in the flat game (if they sit 4.5 cm out, set
  `kMuzzle` z to 0.86).
- "Held magazine: it's run dry: a new magazine, then the lever", the trigger dead.

**R5. The reload by hand** (scripted, the AK block's films). Film every step and look at each frame before ringing the owner:
- `heldtest 1`: the magazine taken, rocked off its hook ("Held magazine: pulled out by hand", `mag_out_asval`), let go, a fresh one from the belly to
  the mouth turned 31 degrees and rocked home about the hook ("near the well: going home by itself", "rocked home", `mag_in_asval`).
- `heldtest 2`: the Afghan knock ("the fresh one knocked the old one out at N m/s").
- Run dry first (R4), then `heldtest 3` (over the top) and `heldtest 4` (from below): "the fist closed on the lever", "the lever let go of, drawn 100
  mm", "a round chambered", `lever_asval` and `bolt_asval`; the knob drawn straight back along the receiver, home by itself. From below, look at the
  fist: its palm by the receiver's right side (3 mm off in the fit, not the hovering fist), the index round the knob, the thumb standing up
  beside the receiver with its tip free (31 mm), as the AKS-74u's from below; over the top, the game's own hand, its little finger by the receiver
  (section 5).
- **Either hand (amendment 11):** build\freehands.txt `test 14` (`heldtest 0` first): the handle by each hand, over and under, while the other holds
  the gun by its front alone, then the same mirrored. The magazine by the right with the gun in the left: offline in otherhandtest and heldmagtest;
  in the game the owner's (section 8).
- Drop it (the right lets go): does it lie, or balance on its Kobra? If it balances, the `tipBack` line in hands.cpp (section 6).

**R6. The button reload.** `xhold 2`: the game's own reload, the magazine as the game moves it, no "Held magazine:" line meanwhile.

**R7. The word.** `asval 0`: "Held gun: the AS Val the game's own, as before it ...", the gun flat at the view again and Dima's arms the game's ("0
of his draws drawn by the Marines' rows"); the line out: "Held gun: the AS Val held and worked by the mod ...", held again.

**R8. Nothing else broken.** The AKS-74u (key 2, or the left shoulder): Dima's arms still drawn by the Marines' rows, its PK-A as before; the M67 (G)
and the machete's wire cut as before. Frame time with the AS Val against the AKS-74u's in the same place **unzoomed** (zoomed, the AKS-74u's PK-A runs
the second scope renderer, about 1.8 ms; the Kobra doesn't).

**R9. Hand-over (the stand-in's kick, amendment 10).** `standin 0` (it is sticky) and "Stand-in hand: off" in the log; `filmtrigger 0` before its
line goes; `forceheadless 0`; every test word out (`heldlog`, `riflelog`, `allrec`, `heldtest`, `xhold`, `zoom`, `drawscan`, `glassdump`; a
`casings` line as R0's copy had it); `asval` left unwritten; then weapon.txt back byte for byte from R0's copy (`WkBack`), arms.txt's `test guard`
out, and the live save put back, its hashes equal.

## 8. What the owner checks in the headset (Comrades from its start)

1. The AS Val follows his tracked hands, not his head, with Dima's gloves: the right on the grip, the left under the handguard; the arms never
   stretched.
2. Through the Kobra the shots land on the red marks. With `kobraline 0` the marks look about 38% larger than in the flat game (he may have seen it on
   Uprising's AKS-74u with its Kobra): tell him; its own line comes after R3. The kick small and suppressed (its own after R4); the sound the gun's.
3. The magazine by hand: taken, rocked off, a fresh one from the belly rocked in about the hook; the Afghan flick.
4. On an empty gun the knob on the right drawn back by the free hand, over the top or from below; it springs home.
5. **Either hand:** the gun in the left, the right working the magazine and the knob ("Free hands: the right hand works the AS Val now").
6. Holding X still gives the game's reload. The holsters: the AS Val at the right shoulder, the AKS-74u at the left.
7. If anything is wrong: `asval 0` gives the flat gun back.

## 9. Not measured, not checked

- **Nothing here has run in the game**: the hold, the hands' tables on Dima's gloves in play, the reload by hand, the sounds, the holsters, a drop.
- Its kick (R4); its slide at each shot (R4); the flash's place (R4); the Kobra's own line (R3: one zoomed sample so far).
- The ride: whether the AS Val shows in the car, and how the mod draws it there (R1).
- The ammo tracker's count for it (R2).
- The fitted hands come from recordings of Dima's arms turned into the Marines' gloves' records (`dimagloves`); the gloves' rests agree, but no
  side-by-side picture of the game's hand and ours has been made (R5's films).
- The sound cuts are by the waves' levels and the bones' times, not heard.
- An AS Val in the Marines' gloves: no level is known to give one (Kiril's is the AI's); the row is the same.

## 10. The machete (not built)

Its draws (3990/0, depth 3990/3990) are read from its files only (`measured false`: the `kUnmeasuredDraws` gate); its hold on the game's palm was never
measured, so today it is only left out while empty hands are on. To put it in a hand it needs:

1. A draw scan with the machete up. B gave nothing on 2026-12-09 because Dima's `slotkeys` are 0, so the knife key must work for his slot 7 first.
2. `knifehold` measuring its place on the game's palm, through Dima's fresh gloves row.
3. knifehand's place and swing for its longer blade, knifestrike's hit along the blade.
4. Its holster place: the owner's call (the knife goes to the left rib cage now, `lane-knifeholster-1209`).
5. Either hand.
6. The game's own swing and hit sounds.

All of it waits for `lane-knifeholster-1209`, which owns `knifehand.h` and `knifehip.h`.
