# The Comrades street guns: F2000, G36C, SG 553, MP7, P90 as held guns (`lane-streetguns-1209`)

In Comrades the PLR carry the F2000 and the MP7 from the parking deck on, and in the street fight the police and the GIGN drop the G36C, the SG 553
and the P90. None of the five had a held row, so a picked-up one showed as the game's own flat gun (the owner, 2026-12-09, at the start of Comrades:
"flat ... 3DOF in terms of my gun and stuff"; he wants Guillotine and Comrades "100% tweaked into Virtual Reality"). The same guns come back with the
Marines' arms: the MP7 in Kaffarov (`SP_Villa`), The Great Destroyer (`SP_Finale`), `SP_New_York` and Night Shift (`SP_Sniper`); the F2000 in Kaffarov
and `SP_Finale`; the SG 553 in `SP_Finale`.

One branch, three builders in turn: (1) the shared ground and the F2000, (2) the SG 553 and the MP7, (3) the G36C and the P90. All five are built;
none has been run in the game with the lane's DLL (the runbook for all five is section 7; the F2000's and the SG 553's zoomed eyes are still owed).
**Each is the game's own by default till its runbook passes** (its header's `kOnByDefault`, false: with no line in weapon.txt the game's own gun, as
before this lane; `f2000 1`, `sg553 1`, `mp7 1`, `g36c 1`, `p90 1` give the mod's): the review of 2026-12-09, section 1.2.

| Gun | Word | Header | Body | State on this branch |
| --- | --- | --- | --- | --- |
| F2000 | `f2000` | `src/f2000rows.h` | 18720/0 | **Built 2026-12-09** (builder 1), off by default (`f2000 1` on), `tools/f2000test.cpp` 31 checks pass, its zoomed eye UNPROVEN; **not yet run in the game** |
| SG 553 | `sg553` | `src/sg553rows.h` | 17937/0 | **Built 2026-12-09** (builder 2), off by default (`sg553 1` on), `tools/sg553test.cpp` 33 checks pass, its zoomed eye UNPROVEN; **not yet run in the game** (section 3) |
| MP7 | `mp7` | `src/mp7rows.h` | 24186/0 | **Built 2026-12-09** (builder 2), off by default (`mp7 1` on), `tools/mp7test.cpp` 20 checks pass, its zoomed eye proven offline; its reload by hand refused till the runbook's Z2; **not yet run in the game** (section 4) |
| G36C | `g36c` | `src/g36crows.h` | 21105/0 | **Built 2026-12-09** (builder 3), off by default (`g36c 1` on), `tools/g36ctest.cpp` 31 checks pass, its zoomed eye proven offline (Z1's `G36C_zoom2.txt`); **not yet run in the game** (section 5) |
| P90 | `p90` | `src/p90rows.h` | 16398/0 | **Built 2026-12-09** (builder 3), off by default (`p90 1` on), `tools/p90test.cpp` 32 checks pass, its zoomed eye proven offline (`P90_zoom.txt`); **not yet run in the game** (section 6) |

Everything under "In VR" below comes from the rows and the offline tests: nobody has held any of the five in the headset yet. The runbook (all five)
is section 7, what the owner checks section 8, the merge notes section 9, what the next builder must know section 10.

## 1. The shared ground (all five)

### 1.1 The recordings and the dumps

The main session recorded each gun in Comrades on 2026-12-09, 07:52-08:06, nobody in the headset (weapon.txt `forceheadless 1`, `standin 1 <pitch> 0`,
`heldlog 1`), each gun put in the AS Val's place in the game's memory with `build\guntools\gunswitch8.ps1`: `<G>_partial.bin` (`allrec 12`: a 0.5 s
burst into the floor, then R, a tactical reload), `<G>_empty.bin` (`allrec 16`: fired dry, R, then a second, tactical reload), `<G>_zoom.txt` and
`_zoom_all.txt` (`drawscan 40` zoomed: only the MP7's and the P90's hold their zoomed view; the others' draws had been scanned before, unzoomed, so
theirs are empty and wait for Z1). G = `F2000`, `G36C`, `SG553LB`, `MP7`, `P90`. Z1 was taken the same day for the G36C, the SG 553 and the F2000,
11:54 to 12:00 (`<G>_zoom2.txt`, each after "FOV: source 40.0": section 7). Copied read-only from the main checkout's `build\survey\` into the
worktree's `build\survey\` (the live `build\` is never written).

The swap carried the AS Val's unlock (`Weapons/ASVal/U_ASVal_Kobra_SP_Paris`), so no gun's own socket meshes were drawn: no F2000 sight, no SG 553
sights, no P90 irons, no MP7 magazine. Their draws come from the game's files (`tools\gamesounds.cpp --mesh`), written into the worktree's
`build\gamemesh\`: `f2000_1p_mesh`, `f2000_sight_1p_mesh`, `g36c_1p_mesh`, `sg553lb_1p_mesh`, `sg553lb_sights_1p_mesh`, `mp7_1p_mesh`, `p90_1p_mesh`,
`general_back_sight_1p_mesh` and `general_front_sight_1p_mesh` (the P90's irons). `gamesounds --mesh` writes every palette as the identity: a tool
that poses a dump at rest needs its rows' rests (`f2000test --rest <folder>` writes the F2000's: byte for byte the worktree's
`build\mesh_18720_0_bones.bin`, `mesh_19032_19032_bones.bin`, `mesh_312_18720_bones.bin`, which magfit, gunshape and gunbodyfit read).

Comrades is Dima's: his arms are their own draws (gloves 9684/6759, bare fingers 4890/16443), not the Marines' (13755/15051) that magfit and holdpic
read. `tools\dimagloves.exe <in> <out>` (`tools/dimagloves.h`, from `lane-asval-1209`) gives a recording the Marines' gloves' records, each made
from Dima's bones of the same frame as skin.cpp draws his arms by the Marines' rows; all ten recordings are converted (`build\survey\<G>_*_gloves.bin`).
f2000test D1 holds the converter to the F2000's two: every record kept byte for byte, one Marines' record after each of Dima's gloves' records (1726
and 2303, none missing), its entries 1 and 37 his 4 and 7 bit for bit, the palms read from them R1's to 0.01 mm. So the hold fitted in Dima's arms
is the Marines' arms' hold too.

### 1.2 Words, opt-in numbers, the rows' rule

**Each gun is the game's own by default till its runbook passes** (the review of 2026-12-09: nothing of the five had run in the game, and a default
on would have put them in every player's hands in any release cut before their runbooks). Each gun's default is ONE constant in its header,
`kOnByDefault` (`f2000rows::`, `sg553rows::`, `mp7rows::`, `g36crows::`, `p90rows::kOnByDefault`), false for all five, as the AS Val's
`asvalrows::kOnByDefault` (as-val.md section 0): skin.cpp's flag starts from it (`std::atomic<bool> g_f2000{f2000rows::kOnByDefault}`), its reset with
no weapon.txt goes back to it (`g_f2000.store(f2000rows::kOnByDefault, ...)`), a read with no line takes it (`int f2000 = f2000rows::kOnByDefault ? 1 :
0;`), and its change line says "the default" by it. Each gun's S1 (f2000test, sg553test, mp7test, g36ctest, p90test) holds all four to it and fails on
any of them written as a bare `true`, `false`, `1` or `0`, as asvaltest A7 holds the AS Val's. `f2000 1`, `sg553 1`, `mp7 1`, `g36c 1`, `p90 1` give
the mod's gun; `<word> 0`, or no line, the game's own, as before this lane (the line taken away, the default again at the next read). Each change is
logged; with the default off: "Held gun: the F2000 held and worked by the mod (weapon.txt f2000 1: its hold, its kick, its sights' line, its magazine
and handle by hand: docs/research/street-guns.md)" or "Held gun: the F2000 the game's own, as before it (its hold and its reload: weapon.txt f2000 0,
or no line: the default)" (with a gun's kOnByDefault true: "weapon.txt f2000 1, the default: ..." and "weapon.txt f2000 0)").

**The release rule, the AS Val's, gun by gun.** A release (a players' download) is built with a gun's `kOnByDefault` false until that gun's
runbook steps (section 7) pass in the game; then its one line turns true, nothing else. The owner's own build may carry a gun on meanwhile (his
weapon.txt's `<word> 1`, or a build of his own with the line true): the main session's call, never a release's.

| Gun | Its steps before its `kOnByDefault` turns true |
| --- | --- |
| F2000 | Z1: its eye taken into its rows (section 10, item 2), then its L step 1 without "zoomed eye isn't measured"; its NoOptics step (L, step 9: its own sight's 2004/0, its reticle's marks 90/2004 and their depth 2094/2094 drawn UNZOOMED on the held gun, a still down the sight in both eyes) and its street pickup (L, pickups 1); the films in both eyes of its hold, its magazine down its way and its handle over the top and from below (L, step 8) |
| SG 553 | Z1: its scan's 2.2 mm at the rear notch settled (section 10, item 3); its NoOptics step (L, step 9: its irons' 5616/0, 18/5616 and 5634/5634 unzoomed on the held gun, both eyes) and its street pickup (pickups 3); the films in both eyes of its hold, its magazine rocked out and in, and its knob over the top and from below (L, step 8) |
| MP7 | Z1: none owed (its eye from `MP7_zoom.txt`); its L steps (its dots are its body's own draw: no NoOptics step) and its pickup in the garage; the films in both eyes of its hold and fire (L, step 5); its magazine and handle by hand stay refused till Z2 (`kReloadMeasured`), whose films they then are |
| G36C | Z1: taken in (`G36C_zoom2.txt`); its L steps (its dots are its body's own draw: no NoOptics step) and its street pickup (pickups 2); the films in both eyes of its hold, its magazine rocked out and in, its handle swung out and **the bolt carrier drawn back with the handle** (L, step 8: DrawHeldPart's lever block for `leverAlso`, which no offline test runs) |
| P90 | Z1: its eye accepted from `P90_zoom.txt` (its irons not drawn there), and Z1's look with them drawn (in its NoOptics step); its NoOptics step (L, step 9: its irons' 3198/0, 48/3198, 576/0 and 24/576, never seen drawn yet, unzoomed on the held gun, both eyes) and its street pickup (pickups 4); the films in both eyes of its hold, its magazine off its top and on, and its knobs (L, step 8) |

In `src/skin.cpp` (all five numbered now, the rows added gun by gun):

- `constexpr int kOptInF2000 = kOptInAsVal + 1, kOptInG36c = kOptInF2000 + 1, kOptInSg553 = kOptInG36c + 1, kOptInMp7 = kOptInSg553 + 1, kOptInP90 = ...`
- `StreetRow(optIn)`: one of those five. `OptInRowsOneEach` leaves the street rows to their own rule (its line `if (k.optIn && !StreetRow(k.optIn) &&
  k.palmsLearned != k.eyeUnmeasured)`), and its return line is unchanged.
- `kStreetGuns` (a row per street gun in: its opt-in, its body, its eye and reload measured) and `StreetRowsOneEach()`: each street row of kHeldKinds
  is listed, exactly one row each, its body its own, its palms measured (`palmsLearned` false), no stand-in reload, its eye and reload flags its
  header's, and its `kHeldEyes` row there exactly when its eye is measured. A street gun added: its line in kStreetGuns, its rows in.

### 1.3 The nine word sites, gun by gun

| Site (skin.cpp) | F2000 | G36C | SG 553 | MP7 | P90 |
| --- | --- | --- | --- | --- | --- |
| (a) the flag, `std::atomic<bool> g_f2000{f2000rows::kOnByDefault};` beside the AS Val's | done | done | done | done | done |
| (b) its reset in `ReadWeaponSelection` (`g_f2000.store(f2000rows::kOnByDefault, ...)`) | done | done | done | done | done |
| (c) the selection's default, `int f2000 = f2000rows::kOnByDefault ? 1 : 0;` | done | done | done | done | done |
| (d) the reader, `weaponwords::WordAt(line, "f2000")` | done | done | done | done | done |
| (e) the change line, its `byDefault` ("the default" by `f2000rows::kOnByDefault`) in both its lines | done | done | done | done | done |
| (f) the opt-in number (`kOptInF2000`; all five numbered) | done | done | done | done | done |
| (g) `KindOn`'s case, `case kOptInF2000: return g_f2000.load(...)` | done | done | done | done | done |
| (h) the kHeldKinds row's opt-in (`kOptInF2000`) | done | done | done | done | done |
| (i) its `kStreetGuns` row | done | done | done | done | done |

`tools/weaponwordstest` reads the words from the reader's chain; f2000test S1 pins all nine for the F2000, sg553test S1, mp7test S1, g36ctest S1
and p90test S1 theirs (a test per gun pins its own): (a), (b) and (c) by its header's `kOnByDefault`, failing on any of them a bare `true`, `false`,
`1` or `0`, and (e) by its `byDefault`, as asvaltest A7 the AS Val's.

### 1.4 Scatter, bullets

- Scatter (`ClearRifleSpread`'s `kGuns`): the street guns' rows go after the AS Val's (row 20), each its own GunSwayData from its blueprint, in a
  block and an assert chain of their own: the F2000's is row 21, the SG 553's 22, the MP7's 23, the G36C's 24, the P90's 25 (each header's
  `kSpreadRow`), each with an assert of its own numbers, and the chain `asvalrows::kSpreadRow + 1 == f2000rows::kSpreadRow && f2000rows::kSpreadRow +
  1 == sg553rows::kSpreadRow && sg553rows::kSpreadRow + 1 == mp7rows::kSpreadRow && mp7rows::kSpreadRow + 1 == g36crows::kSpreadRow &&
  g36crows::kSpreadRow + 1 == p90rows::kSpreadRow && std::size(kGuns) == p90rows::kSpreadRow + 1`. A street gun added: its row appended, its header's
  kSpreadRow the last one's + 1, an assert of its own, its link in the chain and the chain's size its.
- Bullets' speeds: bulletspeed.h unchanged (F2000 {600, 900}, G36C {500, 750}, SG 553 {430, 700}, MP7 {390, 735}, P90 {420, 715}). `IsBulletSpeed`
  gets 430 (the SG 553's) and 390 (the MP7's); 600 and 500 were on it already. **Never 420**: 420 m/s is the P90's and the SCAR-H's, and the SCAR-H
  stays exactly as on main (its bullets' start dropped at its first write: its start none and 420 not on the list). `src/shotplace.h`'s `TakeOf` rules
  both writes of the bullets' start (the rifle's and the held gun's): a listed speed is written whatever gun is in hand; 420 only while the P90's row
  is the gun in hand (the held write passes `kind.optIn == kOptInP90`, the rifle's write `false`); with the SCAR-H's row in hand a 420 place is
  dropped as on main, or, if the P90's row wrote it, given back to the game first (its start none again: "Held gun: its bullets' start at ... (420
  m/s, the P90's, with the SCAR-H in hand) ...: not written"); with any other gun kept unwritten. `tools/bulletspeedtest` b7 holds the rule and steps
  it over the P90, the F2000, the M416, the P90 again and the SCAR-H. skin.cpp asserts `shotplace::kP90Speed == p90rows::kSpeed` (the P90's own 420,
  its row's). **The SCAR-H's own missing 420 (its bullets start where the game starts them) is a separate fix for later, to be proven by a hit test in
  Guillotine.**

### 1.5 The offline tests' shared reader, `tools/streetrec.h`

Header only, reads only. A street gun's test is its `GunSpec` and the calls (`tools/f2000test.cpp` is the template):

- `GunSpec`: its name; its two recordings' names (the part-used reload's, the empty one's); its colour draw (count, start), the entries its palette
  uses and the frame's; its depth pass (start = count) and its entries; its rounds' draw and the depth pass's rounds entry; its entries' names;
  `physics` (entries the game moves as it likes: never held to a rest); the trigger's entry (free while firing); its `Window`s (a part's travel in a
  recording: from, to, how far) and its `Rise`s (the count rising to N at ms).
- Checks: `Check`, `Skip` (with the command that makes the missing file), `Unproven` (what only the game proves: never a failure), `Totals` (exit code
  = failures).
- Recordings: `Load` (a frame = the records with one frame number), `Find`, `Entry`, `WithBody`, `Shots` (the count's drops), `Still` (from 0.1 s to
  the frame before the first shot), `PalmsOn`/`RestPalms` (the game's palms on an entry from Dima's gloves, `kDima`, or the Marines', `kMarines`, with
  skin.cpp's palm points), `RestOn` (an entry's rest on the frame: the still frames' medians), `Moves` (where an entry leaves its rest: over 1 mm or
  0.2 degrees, gaps under 120 ms joined), `KickOf` (the first round against the frame before the count drops, cut at the second round's count; held
  fire's mean back from 150 ms after the first round to the last), `Rises`.
- Meshes: `LoadMesh` (a dump's vertices by their heaviest bone, posed by given rests), `Skeleton` (the dump's "skeleton" line), `SizeOf` (its buffers'
  sizes), `Box`/`BoxOf`, `Slice` (where triangles cross a plane).
- 3x4s: `Apply`, `Compose`, `Invert` (rigid), `Relative`, `Distance`, `PlaceApart`, `TurnBetween` (in doubles from the turn's skew part and trace:
  an arc cosine of the trace alone reads float noise as up to 0.06 degrees), `Determinant`, `OffTurn`.

### 1.6 A word off is today's gun (the critic's 11th)

With `<word> 0` the row's `KindOn` is false: skin.cpp holds nothing of the gun (no row, no magazine, no parts, no eye, no scatter row, no bullets'
start of its own), as before this lane. `skin::HeldBodyOn(body)` is false too, so hands.cpp's `ProfileIdOfRow` gives 0 for its kick.tsv row: free
hands, holsters and pickups take it for a gun they don't know, as before its row had a body; and ammo.cpp's slot isn't one whose magazine the hands
work. recoilrun takes the same kick.tsv row as before (by its body, which the row now has, or by its data's numbers as before; the guard against a
slot holding another gun while the change is under way is unchanged). So:

- `mp7 0` is today's MP7 exactly: its kick row is still the physics placeholder (1.1 cm, 1.2 degrees), only its body and shape filled in.
- `sg553 0` is today's SG 553 but for its kick: kick.tsv is every gun's, held or not, and its line 55 is now its own recording (1.73 cm back;
  1.82 degrees at its peak, a kick of 1.68 with its sway's drift; held fire 1.75 times one round's back) where it was the physics placeholder (1.6
  cm, 1.8 degrees). The word gives back the game's hold and reload, not the old placeholder kick.
- `f2000 0` the same as `sg553 0`: its line 62 recorded since builder 1 (1.85 cm back, its rise drawn 1.66 degrees, held fire 1.29 times one
  round's back) where it was the physics placeholder (1.6 cm, 1.9 degrees).
- `g36c 0` and `p90 0` the same: their lines 54 and 47 are their own recordings now (the G36C 1.78 cm back and 1.88 degrees at 62 ms, held fire 2.58
  cm; the P90 1.81 cm and 1.78 degrees at 47 ms, held fire 2.36 cm) where they were the physics placeholders (the G36C 1.6 cm and 1.8 degrees, the
  P90 1.1 cm and 1.2 degrees: recoilguns.h's rows as they were on int-1209 before the merge, from kick.tsv's physics columns, 1.1 and 1.2 and 0.5
  and 0.5, which are not centimetres and degrees).

With each gun's default off (section 1.2), a weapon.txt with no line for it is `<word> 0`: in a build with the lane's DLL and no word in weapon.txt
the five are today's guns, as above (their kick.tsv lines are every gun's).

## 2. The F2000

### 2.1 What the game draws

Weapons/F2000/F2000 (Comrades' PLR from the parking deck on, Kaffarov's, The Great Destroyer's). One buffer: 76128 index bytes, 377392 vertex bytes.

| Draw | Index count/start | Vertices | Palette (the dump's "skeleton" line: the gun's skeleton bones) |
| --- | --- | --- | --- |
| body, colour | 18720/0 | 48 bytes, from 0 | 0 Wep_Trigger (3), 1 Wep_Slide (4: the charging handle), 2 Wep_Mag (7), 3 Wep_Physic2 (10), 4 Wep_Root (1: the frame) |
| rounds | 312/18720 | 48 bytes, from 318816 | 0 Wep_Mag_Ammo (8) |
| depth pass | 19032/19032 | 16 bytes, from 323856 | the body's five, then 5 Wep_Mag_Ammo (8) |
| its own sight, colour | 2004/0 (a buffer of its own: 8376 index bytes, 31312 vertex) | 32 bytes, rigid | bone 0 |
| its reticle's two marks | 90/2004 | 32 bytes | the rear ring (26 vertices at z 0.2871, 1.3 to 1.4 cm across) and the front dot (7 at z 0.592) |
| its sight's depth pass | 2094/2094 | | |

The body's vertices by entry: 62, 386, 552, 26, 5616 (the frame the most). No other held row has 18720 or 19032. Its own sight is drawn by the game
only when the kit carries no optic of another's (`Weapons/Common/NoOptics`); it is the F2000's 1x optic (its `ZoomRenderFov` 30 is the weapon pass's
field of view; zoomed, the world's is 40: the RX01's pattern, `src/rx01.h`), so it needs **no magnified sight row** (`kHeldSights` stays at its 10):
`kHeldParts` draws its three draws with the gun as its other parts are.

### 2.2 On the frame (entry 4, Wep_Root: x to its left, y up, z to the muzzle, metres)

| What | Where | Source |
| --- | --- | --- |
| The bones at rest | the trigger (0, 0.055341, 0.248529); the handle (0, -0.027130, 0.104793), both unturned; the magazine (0, 0.102336, 0.100847) and its rounds (0, 0.132920, 0.102101) turned 5.97 degrees about x (the magazine leans back in its well), Wep_Physic2 (0, -0.153741, -0.059663) turned 4.67 | MEASURED: the recordings' still frames; both recordings' rests the rows' to 0.001 mm and 0.0000 degrees (f2000test R2) |
| The game's palms | right (-0.0242, -0.0693, 0.2944), left (0.0053, -0.0799, 0.4885) | MEASURED: Dima's gloves (entries 7 and 4) with skin.cpp's palm points, the median of 107 and 100 still frames, spread 0.08 and 0.10 mm, the rows' within 0.07 mm of both (R1) |
| Its sights' line | level (up 0, right 0) at y 0.1107: the rear ring's middle (0, 0.1107, 0.2872) and the front dot's (0, 0.1107, 0.5920) | its sight mesh (M3); the game's zoomed eye on it UNPROVEN till Z1 |
| Its muzzle | (0, 0.039, 0.744): the frame's furthest z, the flash hider's last centimetre's middle (its front face alone is a lower lip, y 0.027 to 0.033) | the mesh (M2); its data's flash (0, 0.03, 0.70) is 4.4 cm inside it |
| Its ejection port | (-0.010, 0.055, 0.560), turned (0, 9, 35) | its 1p shell effect, `fx_shellejection_m` (the M416's own), not again zoomed (UseZoomRotation false): the mouth of the forward ejection tube on its right |
| Its magazine | seated behind the pistol grip in the stock, 19.2 cm tall: its top y 0.0271 over z 0.190 to 0.219, its bottom -0.1653; its box in its own vertices' space (-0.0142, -0.2769, 0.0605) to (0.0140, -0.0842, 0.1401) | the mesh (M2) |
| Its top, grab, middle | (0, 0.0271, 0.2043), (0, -0.127, 0.224) (the middle of what hangs below the stock's well, y -0.085 to -0.165), (0, -0.0691, 0.2226) | the mesh; boxway's grab and middle |
| Its release | (0, -0.030, 0.175), behind its back edge in the stock | DERIVED from the mesh; a button (X drops it), so no hand is fitted to it |
| The well's lip | y -0.0865 | the frame's slices |
| Its handle's knob | (0.0417, 0.0498, 0.539), the middle of the paddle out of the gun's LEFT, forward on its top: (0.0267, 0.0379, 0.4979) to (0.0567, 0.0617, 0.5801), `sidehandles.h`'s F2000 row to 0.07 mm | the mesh (M2) |

### 2.3 What the game does

- **Its reloads.** The tactical one (F2000_partial.bin): the old magazine drawn down out of the stock from 4.906 s, 13.6 cm down and about 6 degrees
  forward by 4.97, then away (45.2 cm from its seat at 5.156); the fresh one from the left at 5.86, under the well at 5.969 (14.6 cm under its seat,
  2.3 cm to its right, turned 14.8 degrees), pushed up home by 6.219; the count 31 at 6.234. The empty one (F2000_empty.bin: dry at 3.594, the reload
  from 3.651): the magazine 4.219 to 5.594 (54.1 cm at its furthest, 4.454), then the handle drawn straight back 14.16 cm from 6.375 to 6.454 (x and
  y within 0.01 mm, never turned), held creeping 0.5 cm forward till 6.547 and let go: home by 6.610 (2.96 s into the wave, not at sidehandles.h's
  3.07, which is the bolt's last sound); the count 30 at 6.313 (no round chambered by its count's rule); the second, tactical reload 8.422 to 9.735
  (45.2 cm at 8.672), the count 31. Nothing else moves: Wep_Physic2 (a part the game moves by physics) never moved; the trigger never; firing never
  moves the handle (no kick of its lever), and it stays at rest through the dry fire (no bolt catch).
- **Its waves** (`gamesounds --wav`, 10 ms levels, not heard): the long one 4.100 s (empty; ReloadTime 3.5): the release's click at 0.36, the magazine
  drawn out 0.62 to 0.74, the fresh one home 1.95 to 2.05, the handle drawn 2.74 to 2.86, let go at 2.91, the bolt home 2.93 to 3.07 (the loudest).
  The short one 3.167 s (ReloadTimeBulletsLeft 2.5) has the magazine's alone. The recording's bones have each moment within 0.08 s of the wave 3.651
  s ahead of them.
- **Its kick** (on the frame against the frame before the count first drops, cut before the second round's count): F2000_partial's first round 1.848
  cm back at 31 ms, 1.877 degrees up at 47 ms (the second round counted 62 ms on); F2000_empty's 31 rounds held 2.392 cm back on average (141
  frames from 150 ms after the first round to the last), its own first round 1.797 cm at 47 ms and 1.936 degrees at 63 ms.
- **Its counts:** 31 as the game counts a full gun (30 and one chambered: recoilguns.h's magazine); after its empty reload 30.
- **Its scatter:** its own GunSwayData (the blueprint's #4: standing base 2 to 7, moving 2.5, jumping 7, sprinting 4, both vaults 2.5, 0.1 a shot
  each; its recoil 10, 0.26 a shot, -0.4 to 0.5 sideways, 10, 18; zoomed 0.4 to 3 and 0.7 to 3; crouched 1.5 and 2; prone 1 and 1.5), 600 m/s (as
  the M416's and the AN-94's: the scan tells their rows apart by their sway numbers).

### 2.4 In VR (by the rows and the offline tests; not yet seen in the headset)

- Held in either hand at once by its measured palms (no learning wait), its frame where the controller puts it, its own sight drawn with it; Dima's
  arms drawn by the Marines' rows with it, as with the AKS-74u; the Marines' arms take it by the same palms (D1).
- **Its magazine** (`f2000rows::kMag`, a `handmag::Gun` with `.way`): a button gun, so **X drops it** (input.cpp's X for a gun with `button`; the
  mag_out clip; the well's length the way's free, 11.8 cm, skin.cpp's well-by-shape chain) and the button reload (X held / R) is the game's as before.
  By hand: either free hand squeezes it under the stock and draws it as the game's own reload does, down its own way (`src/magposes/f2000_way.h`), the
  magazine following the pull along the way; free once its grab point has come 11.8 cm along (its top then 3 mm under the well's lip); straight down
  works too (the way is down for its first 13.6 cm). A hand gone 8 cm off the way leaves it in. A fresh one from the belly, brought under the empty
  well, is caught by the magnet near where the game's own fresh one starts in (14.6 cm under its seat) and goes home along the game's way in. Nothing
  knocks the seated one out (`noKnock`: the stock's deep well).
- **Its handle** (the paddle on the gun's left, forward on its top): either free hand's trigger at it takes it, over the top as the game's own reload
  has it (`kF2000LeverHold`) or from below (`kF2000LeverUnderHold`, refitted at the review of 2026-12-09 with its palm on the handle: section 2.6)
  by the palm's way; drawn straight back up to 14.16 cm; let go past half its
  travel a round is chambered, under half none; it springs home. Racked after every empty magazine ("Held magazine: it's run dry: a new magazine, then
  the lever"). No bolt catch.
- **Its kick, scatter, bullets:** the recorded kick (recoilguns.h: 1.85 cm back, its rise drawn with the drift's 0.26 where they peak 1.66 degrees,
  held fire 1.29 times a round's back); its own scatter row; its bullets start on its sights' line at the muzzle's distance, 600 m/s made faster by
  `bulletspeed` as every gun's.
- **Dropped:** its loose magazine (loose.cpp: 30 rounds of 12.3 g, about 0.12 kg empty, a STANAG's sweep) and its loose gun (gunbodies.h: 3.6 kg, its
  hull and its sight's points); its casings 5.56 brass from the forward tube (the game's own effect's place and turn: its direction in play not
  checked); its shape (shaperecipes.h, made on each player's PC: the frame with its handle, magazine and Wep_Physic2 left out, the trigger at rest).
- Its magazine sounds as metal (magsound's default; a STANAG). Every sound is the game's own (gamesounds' cuts of its long wave).

### 2.5 The rows, file by file

- `src/f2000rows.h` (NEW): every row above with its source; `kMag`, `kWay`, the waves' clips, the kick, the reload's moments. Includes its fitted
  tables itself, in namespace magposes: `src/magposes/f2000.h` (the magazine), `f2000_lever.h` (the handle over), `f2000_lever_under.h` (from below),
  `f2000_way.h` (its way off and on) - not through `src/magposes.h` (lane-magbase-1209's).
- `src/skin.cpp`: the nine word sites; the kHeldKinds row of the header's constants (`palmsLearned` false, `eyeUnmeasured` true, `reloadUnfitted`
  false); `kF2000Bones` (HeldMagBones: the magazine 2, its rounds' draw, depth {2, 5}, the lever 1, its box); `kHeldParts`' three sight rows;
  its `kGuns` row and asserts; `IsBulletSpeed` 430 and 390; the bullets' start's two writes by `shotplace::TakeOf`; the knob's assert against
  sidehandles.h; the well-by-shape chain's F2000 (`-f2000rows::kMag.mouth`); StreetRow, kStreetGuns, StreetRowsOneEach.
- `src/shotplace.h` (NEW): the 420 rule (section 1.4).
- `src/casings.cpp` (its emitter), `src/loose.cpp` (its magazine), `src/gunprofile.h` (`{"f2000", "F2000"}` after the AS Val's), `src/shaperecipes.h`
  (`{"f2000", 4, "1,2,3", {60, 106, 287}, ...}`, its trigger's rest), `src/gunbodies.h` (gunbodyfit's F2000 rows: its body and its sight's points),
  `src/sidehandles.h` (the F2000 row's built text only: it keeps its 4 rows), `tools/recoil/kick.tsv` (its line 62: recorded) and
  `src/recoilguns.h` (regenerated by `tools/recoilgen.ps1`).
- `tools/gamesounds.cpp`: the alias `{"F2000", {"f2000"}}`, its long wave, four cuts (`mag_out`, `mag_in`, `lever`, `bolt`) at f2000rows.h's times.
- `tools/holdpic.cpp` (its row on `F2000_partial_gloves.bin`; its picture `build\holdpic_f2000\hold_f2000.bmp`), `tools/gunbodyfit.cpp` (its rows).
- Tests: `tools/f2000test.cpp` and `tools/streetrec.h` (NEW, CMake target `f2000test`, selftest's line); the F2000's rows in heldmagtest,
  learntest, leverfingerstest, magseattest, seatresttest, otherhandtest, profiletest, stretchtest, dimaarmstest, loosetest; bulletspeedtest's
  street speeds and b7; asvaltest A7's spread pin accepts the street chain after the AS Val's.

### 2.6 How its tables were made (in the worktree's `build\`)

- Its palettes at rest: `build\f2000test.exe --rest <folder>` into the dumps (`build\mesh_18720_0_*`, `mesh_19032_19032_*`, `mesh_312_18720_*`, copies
  of `build\gamemesh\f2000_1p_mesh\`).
- The fitted hands: `tools/magfit.cpp` with two lines changed (`kWidth` 1.0 and handpose's "slim" at 1: the glove's own width with its fingers
  whole, leftliketest l9's rule from `lane-lefthand-1209`), built apart in a temp folder since magfit.cpp is `lane-magbase-1209`'s:
  - `magfit build build/fits/f2000.bmp 18720 4 2 -0.0905 F2000 src/magposes/f2000.h grip build/survey/F2000_partial_gloves.bin 4700 4891` (the
    tactical reload's hand on the seated magazine before its pull: y -0.131, slide 0.174, tilt 9; the palm 20.6 mm off it, every finger on it);
  - `magfit build build/fits/f2000_lever.bmp 18720 4 1 0.03 F2000Lever src/magposes/f2000_lever.h vanilla build/survey/F2000_empty_gloves.bin 6313 6454`
    (the empty reload's hand on the handle, steadiest at 6.344);
  - `magfit build build/fits/f2000_lever_under_p7.bmp 18720 4 1 0.03 F2000LeverUnder build/fits/f2000_lever_under_p7.h under 0.0417 0.0498 0.539
    palm 7` (into `src/magposes/f2000_lever_under.h`): the review of 2026-12-09 found the first fit from below (the same line without `palm 7`) a fist
    hovering under the handle, its palm 34.4 mm off it by magfit's measure (34.9 by f2000test U1's) and its index's tip 12.5 mm off the paddle's
    middle; with the palm kept within 7 mm, as `lane-asval-1209`'s review refitted the AS Val's: palm 4.0 mm, the index's tip on the paddle (0.5 mm
    in by magfit, 3.0 mm in at U1's 2 mm cells, 10.8 mm from its middle), the middle, ring and little fingers round it (3.0 mm in at most), the thumb
    free (47 to 56 mm off: nothing of the gun under it).
- Its way: `boxway build/survey/F2000_partial.bin 18720@0 4 18720@0 2 0 -0.127 0.224 0 -0.0691 0.2226 4891 5156 5969 6234 F2000
  src/magposes/f2000_way.h free 0.118 onstart 5969`.
- Its shape: `gunshape build build/guns/f2000.bin 0.003 18720 4 1,2,3` (what shaperecipes.h's row makes on each PC).
- Its loose body: `gunbodyfit` on the worktree's `build\` (only the F2000's rows kept in gunbodies.h).
- Its kick: kick.tsv's line from the recordings (section 2.3), then `tools/recoilgen.ps1`.

### 2.7 Changed from the design, and why

- **The kick:** the design's table said 1.65 cm at 31 ms and 2.64 degrees at 62 ms. Measured on the frame against the frame before the count drops and
  cut before the second round's count (62 ms on), the recording gives 1.85 cm at 31 ms and 1.88 degrees at 47 ms; f2000test R3 holds the rows to it.
- **The magazine's hold** is fitted on the hand that holds the seated magazine before its pull (F2000_partial_gloves.bin 4.700 to 4.891 s), not on the
  hand pushing the fresh one home (5.969 to 6.219): that hand is under a moving magazine, with no hold on a seated one to fit.
- **The handle's home** is 6.610 s (2.96 s into the wave): sidehandles.h's 3.07 is the bolt's last sound (the critic's 11th). Its travel 14.16 cm.
- **R2's windows** include the empty recording's second, tactical reload (8.422 to 9.735 s), and the handle's window ends at its home.
- **No magnified sight row** (the critic: its optic is 1x, the RX01's pattern); its sight's line comes from its reticle's two marks.
- **bulletspeedtest:** the AS Val's speeds line is kept as it was (asvaltest pins it), the street speeds in a list of their own (`kStreetSpeeds`).
- **m98btest's pinned line:** unchanged: the AS Val lane's alternative already holds whatever rows follow. **asvaltest A7's** spread pin also
  accepts the street chain after the AS Val's.

### 2.8 The offline checks

`build\f2000test.exe` from the worktree's root (31 checks; each missing file a named SKIP with the command that makes it): T1 its fitted tables'
and way's turns (determinants within 0.001 of 1); T2 the rows themselves; R1 the palms in both recordings (within 1 mm, spread 0.5 mm or less, every
other entry over 5 mm off); R2 every bone's rest on the frame the rows' to 0.1 mm and 0.01 degrees and every move inside its window (within 50 ms and
5 mm), the handle drawn straight back; R3 the kick against the rows and recoilguns.h's row; R4 the counts' rises and the chamber rule; M1 the draws'
skeleton lines, sizes and the depth pass's entries in every frame; D1 the converter; M2 the magazine's box, the muzzle, the port and the knob on the
mesh; M3 the sights' line from its reticle (PASS), the zoomed eye UNPROVEN; B1 to B6 either hand through `src/handmag.cpp` (along the way and straight
down, X under a hand, a fresh one home along the way, never knocked out at 2 and 4 m/s, the handle's full travel, 6 cm, 8.4 cm, the right's hold the
left's mirrored); U1 the fitted hand from below against the gun at its rests and the gloves' dump (`tools/streetunder.h`, as asvaltest A10
measures the AS Val's: the palm -2 to 8 mm off the gun or the handle, the index's tip on it, 3 mm off at most and within 2 cm of its middle, no part
more than 4 mm in; SKIP without `build\mesh_18720_0_*` or `build\mesh_13755_15051_*`); S1 and S2 the places in the sources (S1 the default's four
sites by `f2000rows::kOnByDefault`, none a bare value). The F2000's rows in heldmagtest, otherhandtest, leverfingerstest, stretchtest, magseattest,
seatresttest, loosetest, learntest, profiletest and dimaarmstest run it through those tests' own checks too.

### 2.9 Not measured, not checked

- **The game's zoomed eye on its sight** (Z1): kEyeMeasured false, no kHeldEyes row, recoil gives it no eye ("Recoil: the F2000's zoomed eye isn't
  measured (a draw scan held zoomed): no eye at its sights given to the recoil"). Z1's scan (`F2000_zoom2.txt`, 12:00) is read in section 7: within
  1.5 mm of its two marks, not yet taken into its rows (section 10).
- Its own sight in play: drawn only with `NoOptics`, and its three draws (2004/0, 90/2004, 2094/2094) seen by the game only zoomed (Z1's scan):
  never yet unzoomed on the held gun (its NoOptics step, section 7, L step 9). If its reticle's marks 90/2004 aren't drawn unzoomed (as the RX01's
  dot, `src/rx01.h`, is swapped in only zoomed), the step says so in its notDone: the marks would then need a lens row, an 11th sight row, which
  `kHeldSights`' cap of 10 doesn't allow. The EoTech on the unmasked PLR's F2000 (the EoTech row is a sight of any gun: where it sits on this one is
  not checked).
- Its hands on the handle in the game: over the top the game's own hand from its empty reload (`vanilla`: its palm 11.3 mm off the handle at U1's 2
  mm cells, its thumb and index about 8 mm into the paddle there, as the recording has it: not refitted, the game's own hand first); from below the
  refit's thumb free. Both for the films (section 7, L step 8).
- A recording of it run dry and drawn again (seatresttest's `F2000_dry.bin`: SKIP).
- Its casings' direction, its loose body and magazine falling, its sounds: in play.
- The Marines' arms in play (Kaffarov, The Great Destroyer): only the converter proves they take the same palms.
- A real PLR F2000 picked up from the ground (the runbook's street pickups, step 1).

## 3. The SG 553

Built 2026-12-09 by builder 2 (`src/sg553rows.h`, word `sg553`, off by default till its runbook passes: `sg553 1` turns it on, section 1.2). Comrades'
GIGN rifles drop it in the street; with the Marines' arms it is in The Great Destroyer (`SP_Finale`). The game's name for it is SG553LB (its blueprint
`Weapons/SG553LB/SG553LB`).

### 3.1 What the game draws

- Its body 17937 from 0 (72996 bytes of indices, 369488 of vertices), four entries: 0 the charging handle's knob (Wep_Slide, skeleton bone 4), 1
  the magazine (Wep_Mag, 7), 2 the trigger (Wep_Trigger, 3), 3 the frame (Wep_Root, 1). Its rounds 312 from 17937 (Wep_Mag_Ammo, 8). Its depth
  pass 18249 from 18249: the body's four, then the rounds.
- Its irons are a socket mesh of their own (`sg553lb_sights_1p_mesh`), drawn only when the kit carries `Weapons/Common/NoOptics`: the sights 5616
  from 0, the front dot 18 from 5616, their depth pass 5634 from 5634 (22536 and 81024 bytes; one bone, the frame's). The swap carried the AS Val's
  unlock, so the recordings never drew them: their dumps are from the game's files.
- The handle never moves in any recording, not even while firing: the game never works it.

### 3.2 On the frame (entry 3, Wep_Root: x to its left, y up, z to the muzzle, metres)

- Rests: the handle (0, -0.0561, 0.0788), the magazine and its rounds (0, 0.0613, 0.3657), the trigger (0, 0.0237, 0.2024); none turned.
- The game's palms (Dima's gloves, the still frames before the first shot of both recordings, 0.1 mm apart): right (-0.0553, -0.1062, 0.2591),
  left (0.0060, -0.0483, 0.6109).
- Its bore is 2.4 mm right of the frame's x 0: the muzzle (-0.0024, 0.0024, 0.7969), the frame's furthest (its flash's data place z 0.7196); its
  irons' line x -0.0024, y 0.0645, level (the rear notch's at z 0.315, the front dot's middle at z 0.6851, from the irons' mesh); the port
  (-0.0151, 0.0289, 0.4712), on the receiver's right.
- The knob on the right (-0.0296, 0.0359, 0.5039); its slot in the mesh is about 8 cm long (`kHandleTravel` 0.08, flagged
  `kHandleTravelMeasured` false: the game never draws it).
- The bolt release (0.0435, 0.033, 0.420): where the game's own left palm slaps it in its empty reload (6.391 to 6.453 s), on the receiver's left
  above the back of the magazine well, 3.2 cm out from its side (the palm's point, not the skin).
- The magazine seated: its top (-0.0023, -0.0219, 0.448), its grab at its base (-0.0023, -0.105, 0.470), its hook (-0.0023, -0.036, 0.480), its
  back edge (y -0.0328 at z 0.4220, -0.105 at 0.4338, -0.172 at 0.4518: handmag's `.back`, what a fresh one strikes, from the mesh); its box in its
  own space (-0.0175, -0.2384, 0.0557) to (0.0130, -0.0832, 0.1564); rocked in 33 degrees (31 to 36 in the part-used reload).

### 3.3 What the game does

- SG553LB_partial.bin: 7 rounds, 1.422 to 1.922 s; the magazine off its hook from 4.516 s, furthest (50 cm, out of view) at 4.969; a fresh one
  hooked from 5.578, home at 5.828; the count 24 to 31 at 5.766 (30 and one chambered).
- SG553LB_empty.bin: 31 rounds, 1.578 to 4.157 s, fired dry; the magazine out 4.594 to 5.828 (furthest at 4.953); the count 0 to 30 at 6.203
  (none chambered); the left palm slaps the release 6.391 to 6.453 (a round chambered: the count stays 30); then a second, tactical reload, 8.219
  to 9.547, the count 30 to 31 at 9.485.
- The kick (streetrec's `KickOf`, kick.tsv's rule: the first round on the frame against the frame before the count drops, cut at the second
  round's count 78 ms on): 1.73 cm back at 62 ms and 1.82 degrees up at 62 ms (partial); 1.84 cm at 47 ms and 1.98 degrees at 63 ms (empty); held
  fire 3.02 cm back on average over 175 frames. kick.tsv's line is the partial recording's.
- Its reload's sounds: the long wave `sg553/ssg553_reload_long_wave` (3.133 s, the empty reload's: its 0 at 4.180 s in SG553LB_empty.bin), the
  short one 2.700 s (the magazine's alone). Cut by tools/gamesounds.cpp ("fairly sure", by the waves' levels against the bones): the magazine out
  0.455 to 0.575, the fresh one home 1.545 to 1.695, the release slapped and the bolt home 2.175 to 2.395.

### 3.4 In VR (by the rows and the offline tests; not yet seen in the headset)

- Held at once (its palms measured: no wait for learned palms), in Dima's arms and the Marines', either hand.
- Its kick the recorded 1.73 cm and 1.82 degrees, held fire its own; its scatter row 22 (its GunSwayData); its bullets at 430 m/s (bulletspeed.h's
  {430, 700}) from its line at the muzzle's distance; its casings (5.56) out of its port to the right.
- Its magazine by hand, the AK way (no magazine button): taken at its base, rocked forward off its hook (about 19 degrees) and free about 57 mm
  down; a fresh one from the belly under the empty well rocks home by itself; a fresh one swept into the seated one at 2 m/s knocks it out (the
  Afghan flick), at 0.4 m/s only touches. X tapped: "Input: X: this gun has no magazine button: take it out by hand, or knock it out with a fresh
  one"; X held: the game's own reload.
- Run dry, the bolt is held by its catch, unseen (the model never shows it back: no held-open look, the critic's 1st; hands.cpp's "Run dry: no bolt
  held back" kept): a fresh magazine home, then either hand slaps the release on the left above the back of the well (an arrival on it at a hand's
  speed: `reload::Slapped`), or draws the knob on the right its 8 cm over the top or from below (past half, a round chambered; its fitted hands).
- Its irons drawn with it (kHeldParts' three rows) when its kit has them; its zoomed eye not yet known (Z1): no kHeldEyes row, recoil gives it no
  eye.
- Its log lines (its default off): "Held gun: the SG 553 held and worked by the mod (weapon.txt sg553 1: its hold, its kick, its sights' line, its
  magazine rocked by hand, its bolt release, its handle (its travel the mesh's): docs/research/street-guns.md)"; with `sg553 0` or no line "Held
  gun: the SG 553 the game's own, as before it (its hold and its reload: weapon.txt sg553 0, or no line: the default)" (section 1.6).

### 3.5 The rows, file by file

- `src/sg553rows.h` (NEW): every row above with its source; `kMag`, the kick, the reload's moments and waves, `kReloadDoc`. It includes its fitted
  tables itself, in namespace magposes: `src/magposes/sg553.h` (the magazine), `sg553_lever.h` (the knob over the top), `sg553_lever_under.h` (from
  below), not through `src/magposes.h` (lane-magbase-1209's).
- `src/skin.cpp`: the include; the nine word sites; the kHeldKinds row of the header's constants (`palmsLearned` false, `eyeUnmeasured` true,
  `reloadUnfitted` false); `kSg553Bones` (HeldMagBones: the magazine 1, its rounds 312/17937, depth {1, 4}, the lever 0, its box, its
  `reloadDoc`); kHeldParts' three irons rows (5616/0, 18/5616, 5634/5634); its kStreetGuns line; its kGuns row (22), its assert and the chain;
  IsBulletSpeed's 430 (builder 1's).
- `src/casings.cpp` (5.56 at its port, the M416's ejection), `src/loose.cpp` (30 of 12.3 g, about 0.11 kg empty, bounce 1.15), `src/gunprofile.h`
  (`{"sg553", "SG 553"}`), `src/magsound.h` (a NEW line: `for (const char* polymer : {"sg553", "mp7"})`), `src/shaperecipes.h` (`{"sg553", 3, "0,1",
  {50, 90, 282}, ...}`, its handle and magazine left out, its trigger at its rest), `src/gunbodies.h` (gunbodyfit's: 3.2 kg, 22 hull points),
  `tools/recoil/kick.tsv` line 55 (recorded) and `src/recoilguns.h` (regenerated by `tools/recoilgen.ps1`).
- `tools/gamesounds.cpp`: the alias `{"SG 553", {"sg553", "sg553lb", "ssg553"}}`, its two waves on the reload list, the three cuts.
- `tools/holdpic.cpp` (its row on SG553LB_partial_gloves.bin; `build\holdpic_sg553mp7\hold_sg553.bmp`), `tools/gunbodyfit.cpp` (its row).
- Tests: `tools/sg553test.cpp` (NEW, CMake target `sg553test`, selftest's line); its rows in heldmagtest (a block and Claims against Update),
  learntest, leverfingerstest, magseattest (sixteen guns), seatresttest, otherhandtest, profiletest, stretchtest, dimaarmstest, loosetest.

### 3.6 How its tables were made (in the worktree's `build\`)

- Its palettes at rest: `build\sg553test.exe --rest <folder>` (byte for byte the worktree's `build\mesh_17937_0_bones.bin`,
  `mesh_18249_18249_bones.bin`, `mesh_312_17937_bones.bin`, copies of `build\gamemesh\sg553lb_1p_mesh\`).
- Its fitted hands: magfit with builder 1's two lines changed (width 1, the fingers whole: section 2.6), built apart:
  - `magfit build build/fits/sg553.bmp 17937 3 1 -0.0328 Sg553 build/fits/sg553.h grip build/survey/SG553LB_partial_gloves.bin 4500 4562` (the
    hand on the seated magazine just before its pull: y -0.105, slide 0.461, tilt 4; the palm 7.0 mm off it, every finger part within 5 mm);
  - `magfit build build/fits/sg553_lever.bmp 17937 3 0 0.045 Sg553Lever build/fits/sg553_lever.h over -0.0296 0.0359 0.5039`, and the same
    `under` (`Sg553LeverUnder`): the game never takes the knob, so these are magfit's over and under at the knob, no recorded hand.
  - The review of 2026-12-09 found the one from below hovering (its palm 17.5 mm off the gun by magfit's measure, 18.4 at sg553test U1's 2 mm cells,
    its index's tip 4.4 mm off the knob) and refitted it with the palm kept within 7 mm, as the AS Val's and the F2000's: `magfit build
    build/fits/sg553_lever_under_p7.bmp 17937 3 0 0.045 Sg553LeverUnder build/fits/sg553_lever_under_p7.h under -0.0296 0.0359 0.5039 palm 7` (into
    `src/magposes/sg553_lever_under.h`): palm 2.0 mm, the thumb's root on the receiver (2.0 mm in at U1's cells), the index's tip on the knob (1.0
    mm in, 4.1 mm from its middle), the middle finger beside it (17.5 mm off), ring and little free; nothing more than 2.0 mm in. The one over the
    top, fitted again with `palm 7` (`sg553_lever_p7`), gives the very table it has (its palm 7.2 mm): kept.
- Its shape: `gunshape build build/guns/sg553.bin 0.003 17937 3 0,1`. Its loose body: gunbodyfit on the worktree's `build\`. Its kick: kick.tsv's
  line from the partial recording, then `tools/recoilgen.ps1`. Its release: the game's left palm in SG553LB_empty.bin 6.391 to 6.453 s (the
  palm rolls 8 mm along x as it slaps: the middle of that stretch, 1.8 mm from the row; sg553test R5).

### 3.7 Changed from the design, and why

- **The kick:** 1.73 cm and 1.82 degrees at 62 ms by kick.tsv's rule (the critic's 6th), not 1.69 cm and 2.38 degrees.
- **No `openBack`, `kickLever` 0** (the critic's 1st and 9th): the game never moves its handle. The knob's 8 cm is the mesh's, flagged.
- **The release** sits above the back of the magazine well, not above the trigger guard (the critic's 9th): the log line and the owner's check say so.
- **`.back`** from the mesh (the critic's 8th). **R2's windows** include the empty recording's second, tactical reload, 8.219 to 9.547 s (the
  critic's 7th).
- **The magazine's hold** is fitted on the hand on the seated magazine just before its pull (4.500 to 4.562 s), as the F2000's, not on the fresh one
  going home.
- **The sights' line** x -0.0024 (the front dot's middle), y 0.0645 (the dot's and the rear notch's: level), not -0.0025 and 0.0645 to 0.066.

### 3.8 The offline checks

`build\sg553test.exe` from the worktree's root (33 checks): T1 its fitted tables' turns (72, determinants within 0.001 of 1); T2 the rows (its
places and back edges, its hands, the AK block with a bolt catch, the release on the left above the well's back, the sights, what's measured, the
waves and moments, its draws, spread row 22, 430 m/s, "sg553"); R1 the palms in both recordings; R2 every rest the rows' to 0.1 mm and 0.01 degrees,
the magazine's moves inside its windows, the handle never off its rest; R3 the kick (both recordings, held fire); R4 the counts and the chamber
rule; R5 the game's palm on the release; M1 the draws (skeleton lines, sizes, the depth pass's rounds); D1 the converter on both; M2 the magazine's
box, seat and back edges, the hook, the muzzle, the port, the knob, the release 3.2 cm out from the receiver's left; M3 the irons' line from their
mesh (PASS), the zoomed eye UNPROVEN; B1 to B4 and B6 either hand through `src/handmag.cpp` (rocked off its hook, home by itself, the flick at 2 m/s
and not at 0.4, no button, the knob's whole travel, under half none, past half one); B5 the release slapped by either hand (an arrival only, not a
touch on the gun's other side, not a hover; a hand's speed with no shape); B7 the hands' middles mirrored on the seated magazine; U1 the fitted hand
from below against the gun at its rests and the gloves' dump (`tools/streetunder.h`, as asvaltest A10: the palm -2 to 8 mm off the gun or the knob,
the index's tip on the knob, 3 mm off at most and within 2 cm of its middle, no part more than 4 mm in); S1 and S2 the places in the sources (S1 the
default's four sites by `sg553rows::kOnByDefault`, none a bare value).

### 3.9 Not measured, not checked

- **The game's zoomed eye on its irons** (Z1): kEyeMeasured false: "Recoil: the SG 553's zoomed eye isn't measured ...". Z1's scan
  (`SG553LB_zoom2.txt`, 11:57) is read in section 7: 2.2 mm above its irons' line at the rear notch, not accepted (section 10).
- Its knob's travel and the hands on it (the game never draws it: magfit's over and under, the one from below refitted at the review: U1; the
  mesh's 8 cm).
- Its irons in play (only with `NoOptics`; the GIGN's carry an ACOG, an RX01 or an EoTech: the RX01 and the ACOG on a held gun aren't built yet,
  comrades.md's list item 7); its irons' three draws seen by the game only zoomed (Z1's scan), never yet unzoomed on the held gun (its NoOptics
  step, section 7, L step 9).
- A recording of it run dry and drawn again (seatresttest's `SG553LB_dry.bin`: SKIP); its casings, its loose body and magazine falling, its sounds,
  in play; the Marines' arms in play (`SP_Finale`).

## 4. The MP7

Built 2026-12-09 by builder 2 (`src/mp7rows.h`, word `mp7`, off by default till its runbook passes: `mp7 1` turns it on, section 1.2): held, its kick,
its scatter, its sights' line; **its reload by hand refused till its own reload is recorded** (the runbook's Z2). The PLR's SMG men carry it from the
parking deck on; with the Marines' arms it is in Kaffarov (`SP_Villa`), The Great Destroyer (`SP_Finale`), `SP_New_York` and Night Shift
(`SP_Sniper`).

### 4.1 What the game draws

- Its body 24186 from 0 (97176 and 474528 bytes), four entries: 0 the T handle (Wep_Slide, skeleton bone 4), 1 the stock (Wep_Extra, 2: folded,
  its rest turned 90 degrees about x), 2 the trigger (Wep_Trigger, 3), 3 the frame (Wep_Root, 1). Its irons' dots 108 from 24186 (the frame's
  bone). Its depth pass 24294 from 24294, the same four.
- Its magazines are sockets of their own (the Saiga 12K's form), each on its own palette (Wep_Mag 7, Wep_Mag_Ammo 8): the regular one
  (`mp7_regularmag_1p_mesh`: its rounds 468 from 0, the magazine 576 from 468, their depth pass 1044 from 1044; 4176 and 22944 bytes) and the
  extended one (`mp7_extendedmag_1p_mesh`: the magazine 816 from 0, its rounds 468 from 816, depth 1284 from 1284; 5136 and 28384 bytes), carried by
  Night Shift's kit and Kaffarov's MERC (the critic's 5th). Neither was drawn in the recordings (the swap carried the AS Val's unlock).
- Nothing on the gun moves in either recording, the T handle included.

### 4.2 On the frame (entry 3)

- Rests: the T handle (0, -0.0449, -0.2041), the stock (0, 0.2014, 0.0501) turned 90 degrees about x, the trigger (0, 0.0448, 0.1747).
- The palms: right (-0.0463, -0.0852, 0.2509), left (0.0452, -0.0627, 0.4783) (0.1 mm apart in the two recordings).
- Its irons' dots: the front one at (0, 0.0556, 0.4434), the rear pair at x 0.0031 and -0.0031, y 0.0556, z 0.2266: the line y 0.0556, level and
  centred. The game's zoomed eye (`MP7_zoom.txt`, the frame's line, FOV 40): (0, 0.056, 0.074), looking along (-0.0018, 0.0007, 1), 0.37 mm off the
  dots' line; the same eye in the T handle's, the stock's and the trigger's bones is the frame's through their rests (to 0.9 mm), which proves the
  stock's turned rest. **Accepted** (the critic's 11th: on the two dots within 1.5 mm): kEyeMeasured true, its kHeldEyes row {24186, eye z 0.074,
  rear z 0.2085} (the rear sight's ears: the first of the gun within 1 cm of the line ahead of the eye).
- The muzzle (0, -0.0009, 0.5576) (its flash's data place z 0.5214); the port (-0.0112, -0.0017, 0.3087), on its right.
- The T handle's bar (0, 0.0313, 0.1893), the middle of its ears; its travel 6 cm the mesh's guess.
- Its regular magazine seated (its rest raked 13.9 degrees, the grip's rake): its top (0, -0.0304, 0.3108), its grab at its base (0, -0.104,
  0.319), its heel (0, -0.110, 0.293), its hook (its box's top front corner: 0, -0.0217, 0.3332), its mouth 7.8 cm down its rake (its top clears
  the grip's lowest there); the extended one's top the same, 7.9 cm longer. Its release on the receiver's left (0.0188, -0.008, 0.310), from the mesh
  (a guess: never in play while refused).

### 4.3 What the game does

- MP7_partial.bin: 8 rounds, 1.766 to 2.188 s; the count 13 to 21 at 6.719 s (20 and one chambered).
- MP7_empty.bin: 23 rounds from 1.625 s; the count 0 to 20 at 4.891 s (none chambered); two more rounds at 5.516 and 5.594; then 18 to 21 at
  10.172 after a second reload.
- **Its kick can't be read:** the second round is counted 31 ms after the first in the partial recording and 16 ms in the empty one, before
  most recorded guns' first rounds peak (kick.tsv's recorded rifles, SMGs and MGs: their back at 15 to 63 ms, their rise at 31 to 94 ms): cut
  there, it reads 0.48 cm and 0.41 degrees at 16 ms (partial), 0.11 cm and 0.24 degrees (empty), a third or less of any of theirs (1.5 cm and 1.8
  degrees at least). kick.tsv's physics row is kept (1.1 cm, 1.2 degrees), now on its body and shape; Z3 records a single round.
- Its reload moves nothing of its body, and its magazine (a socket) wasn't drawn: neither the magazine's way nor the hands on it can be fitted
  from these recordings (Z2).

### 4.4 In VR (by the rows and the offline tests; not yet seen in the headset)

- Held at once (its palms measured), in Dima's arms and the Marines', either hand.
- **Its sights' line proven offline**: aimed down its dots, its bullets start on that line at the muzzle's distance, and recoil gets its eye.
- Its kick the physics placeholder; its scatter row 23 (its GunSwayData); its bullets at 390 m/s (bulletspeed.h's {390, 735}); its casings out of
  its port to the right (9 mm brass, the nearest of the four kinds to its 4.6 mm round: flagged).
- **Its magazine, T handle and release by hand are refused** (`reloadUnfitted`: mp7rows.h `kReloadMeasured` false; `kMag` has no fitted hand):
  "Held gun: the MP7's magazine, handle and bolt by hand wait for its own reload's hands (not fitted from its recorded reload yet:
  docs/research/street-guns.md, the MP7: the runbook's Z2 records it): its reload is the game's own (X gives the game's reload; weapon.txt
  unfitted 1 works it by hand for a scripted test)". X held is the game's reload.
- Once fitted, its magazine by hand only with its regular magazine drawn (576/468 in the last 2 s) and none of the extended one's draws in the last
  2 s (`partRequired`): "Held gun: the MP7's magazine by hand waits for its own magazine's draw (576/468 not drawn on this one for 2 s: the
  extended one, or one the swap carried): X held reloads it", once a launch.
- Its log lines (its default off): "Held gun: the MP7 held by the mod (weapon.txt mp7 1: its hold, its kick, its sights' line:
  docs/research/street-guns.md); its magazine by hand waiting for its own recorded reload (mp7rows.h kReloadMeasured), its reload the game's own";
  with `mp7 0` or no line "Held gun: the MP7 the game's own, as before it (its hold and its reload: weapon.txt mp7 0, or no line: the default)"
  (section 1.6: exactly today's MP7).

### 4.5 The rows, file by file

- `src/mp7rows.h` (NEW): the rows above; its magazines' draws, bones and seats; `kMag` with no fitted hand (hold, fingers, way and lever hands
  none; a magazine button, nothing knocks it out, a bolt catch, straight in); `kReloadMeasured` false, with an assert that it is true only with its
  own fitted hold and way; `kReloadDoc`. No `src/magposes/mp7*.h` yet (Z2's).
- `src/skin.cpp`: the include; the nine word sites; the kHeldKinds row (`eyeUnmeasured` false, `reloadUnfitted` true); `kMp7Bones` (the regular
  magazine 576/468 on its bone 0, its rounds 468/0, its depth pass 1044/1044 with {1, 0}; `partRequired`; the extended one's three draws as the
  `alt` fields; `reloadDoc`); HeldMagBones' NEW fields (`partRequired`, `altPartCount` to `altPartDepth`, `reloadDoc`: none on every other row,
  bit for bit as before); `IsAltMagDraw`; `IsMagPart` (the alt draws are this gun's own); `NoteMagDraws` (when its regular and its extended
  magazines were last drawn, from the draw hook); HeldMagGun's guard, and its refusal line naming the row's `reloadDoc` (the SCAR-H's
  docs/research/scar-h.md 10.2 as before); kHeldParts' dots row; its kHeldEyes row; its kStreetGuns line; its kGuns row (23), its assert, the
  chain's end; IsBulletSpeed's 390 (builder 1's); the well-by-shape chain's MP7 (`-mp7rows::kMag.mouth`).
- `src/casings.cpp`, `src/loose.cpp` (20 of 6.4 g, about 0.05 kg empty, bounce 1.15), `src/gunprofile.h` (`{"mp7", "MP7"}`), `src/magsound.h`
  (polymer), `src/shaperecipes.h` (`{"mp7", 3, "0", ...}`: the T handle left out, the stock kept in it as a turned Rest, the critic's 10th, and the
  trigger), `src/gunbodies.h` (1.9 kg, 18 hull points, polymer), `tools/recoil/kick.tsv` line 46 (its body and shape; physics kept) and
  `src/recoilguns.h`.
- `tools/gamesounds.cpp`: nothing (no clip till its reload by hand). `tools/holdpic.cpp` (on MP7_partial_gloves.bin;
  `build\holdpic_sg553mp7\hold_mp7.bmp`), `tools/gunbodyfit.cpp` (its row).
- Tests: `tools/mp7test.cpp` (NEW, CMake target `mp7test`, selftest's line); its draws in dimaarmstest, its magazine in loosetest, its row in
  learntest and profiletest. Not in heldmagtest, otherhandtest, leverfingerstest, stretchtest, magseattest or seatresttest: no fitted hand, and
  no seat in its recordings (its magazine a socket, as the Saiga 12K's).

### 4.6 How its tables were made

- Its magazines' dumps: `build\gamesounds.exe --mesh weapons/mp7/mp7_regularmag_1p_mesh --out build\gamemesh\mp7_1p_mesh`, and
  `weapons/mp7/mp7_extendedmag_1p_mesh` the same.
- Its palettes at rest: `build\mp7test.exe --rest <folder>` writes all nine dumps' (the body, the depth pass, the dots, each magazine's three),
  byte for byte the worktree's `build\mesh_*_bones.bin`.
- Its shape: `gunshape build build/guns/mp7.bin 0.003 24186 3 0` (the stock kept, turned at its rest). Its loose body: gunbodyfit.

### 4.7 Changed from the design, and why

- **Its eye accepted offline** (the critic's 11th): kEyeMeasured true and its kHeldEyes row; its up 0 (the dots are level), not -0.04; its line y
  0.0556 (the dots'), not 0.0563.
- **The extended magazine** built now as the `alt` fields; `partRequired` refuses under any of its draws (the critic's 5th). Each refused row
  names its own note (`reloadDoc`), kept in HeldMagBones: the end of HeldKind is pinned by scarhtest S3, so it stays as it was.
- **The stock kept in its shape** as a turned Rest (the critic's 10th), not left out.
- **`kReloadMeasured` false** (the critic's 9th): no magposes tables, no way, no lever hands; its T handle's travel and its release are the mesh's
  guesses in `kMag`, never in play while refused.
- **R4:** 18 to 21 at 10.172 s (the critic's 7th).

### 4.8 The offline checks

`build\mp7test.exe` (20 checks): T1 the rows; R1 the palms in both recordings; R2 every rest (the stock turned) the rows' to 0.1 mm and 0.01
degrees, nothing off its rest but the trigger while firing; R3 the cut (31 and 16 ms) and the physics row kept, on its body and shape; R4 the counts;
M1 (each recording) the depth pass the body's every frame, none of its magazines' draws; D1 the converter on both; M1 the dumps' skeleton lines and
sizes, its six magazine draws; M2 the muzzle, the port, the T bar, the rear sight's ears, the release on the left, the magazines' own boxes and
seats (top, grab, hook, heel, mouth), the rounds inside, the extended one; M3 the dots' line, the zoomed eye 0.37 mm off it, the other bones' eyes
through their rests; B1 the refusal (no fitted hand, reloadUnfitted, HeldMagGun's line with its note); B2 `partRequired`'s rule on a clock (2000 ms
works, 2001 refused; each extended draw refuses for 2 s; its rounds and depth pass note nothing); S1 and S2 the places in the sources.

### 4.9 Not measured, not checked; what Z2 and Z3 bring

- **Its reload by hand.** After Z2 (`MP7R_*.bin` with the regular magazine drawn, `MP7X_*.bin` with the extended one, and their dumps): fit its
  magazine's way (boxway, as the F2000's) and hold (magfit on the `_gloves.bin` recordings, width 1, the fingers whole), its T handle's hands (magfit
  over and under at the bar, unless the game takes it), its release where the game's left hand goes in `MP7R_empty.bin`; new
  `src/magposes/mp7*.h`; `kMag`'s hold, fingers, way and lever hands; then `kReloadMeasured` true (the header's assert wants the hold and the way),
  mp7test's T1 and B1 to the new state, its rows in heldmagtest, otherhandtest, leverfingerstest and stretchtest, and leftliketest's kShipped.
- **Its kick:** Z3's single round (`MP7_single.bin`), the count dropped by exactly 1; then kick.tsv's line 46 recorded.
- In play: its casings, its loose body and magazine, the Marines' arms (Kaffarov, The Great Destroyer, New York, Night Shift).

## 5. The G36C

Built 2026-12-09 by builder 3 (`src/g36crows.h`, word `g36c`, off by default till its runbook passes: `g36c 1` turns it on, section 1.2). Comrades'
police drop it in the street (from the barricade on); the GIGN's rifles carry it with an optic. No Marines' level carries it.

### 5.1 What the game draws

- Its body 21105 from 0 (one buffer: 86100 bytes of indices, 456384 of vertices), five entries: 0 the frame (Wep_Root, skeleton bone 1: receiver,
  carry handle, stock, grip, barrel), 1 the trigger (Wep_Trigger, 3), 2 the charging handle (bone 2: it folds along the receiver's top under the carry
  handle and swings out to the gun's LEFT on a hinge, riding the bolt carrier), 3 the bolt carrier (Wep_Slide, 4: seen in the port), 4 the magazine
  (Wep_Mag, 7). Its vertices by entry 6828, 68, 145, 149, 808. Its rounds 312 from 21213 (Wep_Mag_Ammo, 8, on their own palette's bone 0); its irons'
  dots 108 from 21105 (on the frame's place); its depth pass 21525 from 21525: the body's five, then 5 the rounds.
- Its irons are its body's own (the carry handle's rear sight and its front post: no socket mesh), its dots a draw of their own in its own buffer. No
  other held row has 21105 or 21525.

### 5.2 On the frame (entry 0, Wep_Root: x to its left, y up, z to the muzzle, metres)

| What | Where | Source |
| --- | --- | --- |
| The bones at rest | the trigger (0, 0.047430, 0.161812), the handle (0, -0.083949, 0.310054), the carrier (0, -0.012816, 0.078462), the magazine and its rounds (0, 0.114360, 0.337458); none turned | MEASURED: both recordings' still frames, the rows' to 0.001 mm and 0.0000 degrees (g36ctest R2) |
| The game's palms | right (-0.0331, -0.0791, 0.2139), left (0.0054, -0.0299, 0.5380) | MEASURED: Dima's gloves (entries 7 and 4) with skin.cpp's palm points, 87 and 105 still frames, spread 0.12 and 0.10 mm, the rows' within 0.07 mm (R1) |
| Its sights' line | the carry handle's irons: the rear pair's middle (0.0001, 0.1054) at z 0.2942, the front post's dot (0.0001, 0.1057) at z 0.5688: rising 0.06 degrees (up -0.06, right 0), y 0.1059 at the muzzle | the dots' draw, 108/21105 (M3) |
| The game's zoomed eye | (0, 0.106, 0.101), forward (0.0017, -0.0001, 1), FOV 40: 0.77 mm off the dots' line; the same eye in the trigger's, the handle's, the carrier's and the magazine's bones the frame's through their rests (0.65 mm) | MEASURED: `G36C_zoom2.txt` (Z1, 11:54, after "FOV: source 40.0"; g36ctest M3, 1.5 mm wanted): kEyeMeasured, its kHeldEyes row {21105, eye z 0.101, rear z 0.261} (the carry handle's rear: the first of the gun within 1 cm of the line ahead of the eye) |
| Its muzzle | (0.0001, 0.0320, 0.7314): the flash hider's front, the frame's furthest z | the mesh (M2); its data's flash (0, 0.0324, 0.6946) 3.7 cm inside it |
| Its ejection port | (-0.0127, 0.0256, 0.4105), unturned (9 degrees about y zoomed: UseZoomRotation), on the receiver's right | its 1p shell effect, `fx_shellejection_m` (the M416's own) |
| Its magazine | seated, 19.2 cm tall (its lips y 0.0215 over z 0.3846 to 0.4331 inside the receiver, its bottom -0.170), curved forward, 3.4 cm across; its box in its own vertices' space (-0.0167, -0.2839, 0.0428) to (0.0171, -0.0928, 0.1444) | the mesh (M2, 0.04 mm) |
| Its top, grab, paddle, hook | (0.0001, 0.0215, 0.409); (0.0001, -0.105, 0.433), the middle of what hangs under the receiver; the paddle behind the well (0.0001, -0.050, 0.374); the front hook (0.0001, -0.0239, 0.4607) | the mesh; the hook MEASURED: the fixed point of its own reloads' rock home (least squares, G36C_partial 5.625 to 5.704 s, G36C_empty 5.593 to 5.703) |
| Its back edge | y -0.040 at z 0.3857, -0.105 at 0.3944, -0.160 at 0.4106 (what a fresh one's knocks against: `.back`); the well's lowest lip -0.040; its base (0.0001, -0.160, 0.4106), for lane-magbase-1209's base grip | the mesh (M2, 0.2 mm) |
| Its handle | folded, its tip forward at (0.0001, 0.0619, 0.5409); its hinge x 0 at z 0.5008 with the bolt home (0.4070 with the carrier 94 mm back); it turns 90 degrees about y to the gun's left (its tip to x +0.040), then draws 10.5 cm back | MEASURED: G36C_empty.bin (R5: the hinge from 12 frames, 0.1 mm) |

### 5.3 What the game does

- G36C_partial.bin: 7 rounds from 1.313 s; the paddle pressed (the magazine drops 2 mm at 4.438 s), the old one rocked forward off its hook by 7
  degrees and drawn 7 cm down by 4.563, then away to the left (29.1 cm from its seat at 4.985); a fresh one brought in turned 22.44 degrees bottom
  forward, hooked at its seat at 5.547, rocked home by 5.704 (the count 24 to 31 at 5.594: 30 and one chambered). The handle's 2 cm flick, 5.891 to
  6.235, is cosmetic (not reproduced).
- G36C_empty.bin: 31 rounds, run dry at 3.922 s; the carrier and the handle shown 93.8 mm back from 4.078 (the game's own look of its empty reload:
  nothing holds them, and the mod draws them home); the old one off its rest from 4.297 (29.1 cm away at 4.906), the fresh one hooked at 5.515 and
  home at 5.703; the count 0 to 30 at 6.172 (none chambered); the handle swung out to the left 90 degrees about its hinge 6.078 to 6.203, drawn on to
  105 mm back by 6.453, let go at 6.531 (the bolt home), folded home by 7.125 (bouncing about its hinge); then a second, tactical reload 8.187 to
  10.015 (the count 30 to 31 at 9.359) with its handle's flick 9.656 to 10.015.
- Firing moves the handle and the carrier themselves (the game's bones, 9.2 to 9.3 cm a round): no kick of its lever.
- **Its kick** (streetrec's `KickOf`, kick.tsv's rule): G36C_partial's first round 1.78 cm back at 62 ms and 1.88 degrees up at 62 ms (the second
  round counted 78 ms on); G36C_empty's held fire 2.58 cm back on average over 160 frames, its own first round 1.78 cm at 47 ms and 1.96 degrees at 47
  ms. kick.tsv's line 54 is the partial recording's.
- **Its waves** (`gamesounds --wav g36c_reload`, 10 ms levels, not heard): the long one 3.200 s (from empty; its 0 at 3.90 s in G36C_empty.bin): a
  touch at 0.25, the paddle and the magazine drawn out 0.42 to 0.58, the fresh one's rattle 0.94 to 1.07, its hook and push 1.42 to 1.62, its seat at
  1.68, the handle drawn to its stop 2.37 to 2.56, the bolt home 2.63 to 2.84 (the loudest), the handle folded 3.01 to 3.05. The short one (2.552 s)
  has the magazine's alone. gamesounds' four cuts: `mag_out` 0.415 to 0.595, `mag_in` 1.585 to 1.705, `lever` 2.365 to 2.565, `bolt` 2.625 to 2.855.
- **Its scatter:** its own GunSwayData (the blueprint's #4: standing base 2 to 7, moving 2.5, jumping 7, sprinting 3, both vaults 2.5, 0.1 a shot
  each; its recoil 10, 0.28 a shot, -0.3 to 0.3 sideways, 10, 18; zoomed 0.4 to 3 and 0.8 to 3; crouched 1.5 and 2; prone 1 and 1.5), 500 m/s (the
  G3A3's too: their sway tells them apart).

### 5.4 In VR (by the rows and the offline tests; not yet seen in the headset)

- Held in either hand at once by its measured palms, in Dima's arms (by the Marines' rows, as with the AKS-74u) and the Marines' (D1); its irons' dots
  drawn with it (kHeldParts' dots row).
- **Its sights' line proven offline:** aimed down the carry handle, its bullets start on the dots' line at the muzzle's distance, and recoil gets its
  eye (its kHeldEyes row): no "zoomed eye isn't measured" line for it.
- **Its magazine by hand, the AK way** (no magazine button): either free hand takes it under the well, rocks it forward off its front hook (about 19
  degrees) and it is free about 57 mm down; a fresh one from the belly brought under the empty well is caught by the magnet, hooked turned 22.4
  degrees (the game's own) and rocked home; a fresh one swept into the seated one at 2 m/s knocks it out (the Afghan flick), at 0.4 m/s only touches.
  X tapped: "Input: X: this gun has no magazine button: take it out by hand, or knock it out with a fresh one"; X held: the game's own reload.
- **Its folding handle by hand:** either free hand's grip or trigger at the handle's tip on top takes it; it swings out 90 degrees to the gun's left
  as it is taken (about its hinge on the carrier, in 0.1 s), then draws back up to 10.5 cm, the bolt carrier drawn back with it (skin.cpp's
  HeldMagBones `leverAlso`, both from their rests, never from the game's own last look of them 94 mm back); let go past half its travel a round is
  chambered (under half none), and it swings back folded. One hold, its own empty reload's (vanilla: the index and middle on the handle, the ring and
  little fingers off it); a hand from below takes the same hold (none fitted from below: the folded handle lies under the carry handle).
- **Run dry:** no bolt held back (hands.cpp's "Run dry: no bolt held back"; the game's own racks the handle after every empty magazine): "Held
  magazine: it's run dry: a new magazine, then the lever"; a fresh magazine home, then the handle.
- **Its kick, scatter, bullets:** the recorded kick (1.78 cm back, 1.88 degrees, held fire 2.58 cm); its scatter row 24; its bullets at 500 m/s
  (bulletspeed.h's {500, 750}), made faster by `bulletspeed` as every gun's.
- **Dropped:** its loose magazine (loose.cpp: 30 rounds of 12.3 g, about 0.127 kg empty, its curve) and its loose gun (gunbodies.h: 2.8 kg, 20 hull
  points, polymer); its casings' row (casings.cpp: 5.56 brass out of the port on its right, the M416's throw; casings.cpp is in no build target, on
  main as here, so in play its casings are the game's own, from its shell effect at that port); its shape (shaperecipes.h, made on each player's PC:
  the frame with its handle, carrier and magazine left out, the trigger at its rest).
- Its magazine sounds as polymer (magsound.h's line); every sound is the game's own (gamesounds' cuts of its long wave).
- Its log lines (its default off): "Held gun: the G36C held and worked by the mod (weapon.txt g36c 1: its hold, its kick, its sights' line and
  zoomed eye, its magazine rocked by hand, its folding handle swung out and drawn back: docs/research/street-guns.md)"; with `g36c 0` or no line
  "Held gun: the G36C the game's own, as before it (its hold and its reload: weapon.txt g36c 0, or no line: the default)" (section 1.6).

### 5.5 The rows, file by file

- `src/g36crows.h` (NEW): every row above with its source; `kMag`, the kick, the reload's moments and waves, `kReloadDoc`. It includes its fitted
  tables itself, in namespace magposes: `src/magposes/g36c.h` (the magazine) and `g36c_lever.h` (the handle), not through `src/magposes.h`
  (lane-magbase-1209's).
- `src/skin.cpp`: the include; the nine word sites; the kHeldKinds row of the header's constants (`palmsLearned` false, `eyeUnmeasured` false,
  `reloadUnfitted` false); `kG36cBones` (HeldMagBones: the magazine 4, its rounds 312/21213, depth {4, 5}, the lever 2, its box, its `reloadDoc`, and
  the NEW fields `leverAlso` (the carrier, 3), `leverFromRest`, `leverRest` and `leverAlsoRest`); DrawHeldPart's lever block (a second bone drawn back
  with the lever, both from their rests: only on a row with those fields); kHeldParts' dots row (108/21105); its kHeldEyes row; its kStreetGuns line;
  its kGuns row (24), its assert and the chain.
- `src/casings.cpp`, `src/loose.cpp`, `src/gunprofile.h` (`{"g36c", "G36C"}`), `src/magsound.h` (the polymer line), `src/shaperecipes.h` (`{"g36c", 0,
  "2,3,4", {57, 111, 279}, ...}`, its trigger's rest), `src/gunbodies.h` (gunbodyfit's), `tools/recoil/kick.tsv` line 54 (recorded) and
  `src/recoilguns.h` (regenerated by `tools/recoilgen.ps1`).
- `tools/gamesounds.cpp`: the alias `{"G36C", {"g36c"}}`, its long wave, the four cuts. `tools/holdpic.cpp` and `tools/gunbodyfit.cpp`: its rows.
- Tests: `tools/g36ctest.cpp` (NEW, CMake target `g36ctest`, selftest's line); its rows in heldmagtest, learntest, leverfingerstest, magseattest,
  seatresttest, otherhandtest, profiletest, stretchtest, dimaarmstest, loosetest.

### 5.6 How its tables were made (in the worktree's `build\`)

- Its palettes at rest: `build\g36ctest.exe --rest <folder>` (the body's five, the depth pass's six, the rounds' and the dots' one each: byte for byte
  the worktree's `build\mesh_21105_0_bones.bin`, `mesh_21525_21525_bones.bin`, `mesh_312_21213_bones.bin`, `mesh_108_21105_bones.bin`, copies of
  `build\gamemesh\g36c_1p_mesh\`).
- Its fitted hands: magfit with builder 1's two lines changed (width 1, the fingers whole: section 2.6), built apart:
  - `magfit build build/fits/g36c_lever.bmp 21105 0 2 0.03 G36cLever build/fits/g36c_lever.h vanilla build/survey/G36C_empty_gloves.bin 6187 6500`
    (its own empty reload's hand on the handle, steadiest at 6.234 s: swung out and drawn back);
  - `magfit build build/fits/g36c_g.bmp 21105 0 4 -0.040 G36c build/fits/g36c_g.h gripfrom build/fits/sg553.h.start` (the SG 553's fitted grip moved
    onto this magazine's middle and turned to its lean: y -0.109, slide 0.408, tilt 4; the palm 5.0 mm off it, every finger part within 1.5 mm but the
    index's 6.0 and the little's 5.0). The game's own hand on the seated one (`vanilla`, G36C_partial_gloves.bin 4.375 to 4.500 s) sinks its fingers
    11.5 mm into this magazine, and magfit's `grip` finds no place for it (its thumb lies behind the magazine's back: every place on the wrong side).
  - copied to `src/magposes/g36c_lever.h` and `src/magposes/g36c.h`.
- Its shape: `gunshape build build/guns/g36c.bin 0.003 21105 0 2,3,4`. Its loose body: gunbodyfit on the worktree's `build\`. Its kick: kick.tsv's
  line 54 from the partial recording (`KickOf`), then `tools/recoilgen.ps1`.

### 5.7 Changed from the design, and why

- **No `openBack`, no bolt catch** (the critic): hands.cpp's "Run dry: no bolt held back" is kept; the game's own look of its empty reload (the
  carrier and the handle 94 mm back from the last round) is never drawn by the mod: with the hand on the handle both are drawn from their rests
  (`leverFromRest`).
- **The handle's hinge** about x 0, z 0.4070 with the carrier back (0.5008 at rest, on the carrier: it moves with it), not 0.491: R5 finds it from the
  recording's 12 frames of the swing.
- **The carrier drawn with the handle** by a new HeldMagBones field (`leverAlso`), not a handmag change: handmag.h and handmag.cpp are another lane's
  and stay untouched.
- **R2's windows** include the handle's flicks in both tactical reloads (5891 to 6235 and 9656 to 10015 ms) and the empty recording's second, tactical
  reload (8187 to 9922 ms).
- **The rock in**, 22.4 degrees: about the measured hook it puts the fresh one within 0.2 mm of where the game hooks it (G36C_empty 5.515 s); the
  leaving one turns mostly as a 17.5-degree roll, which the hand's rock off (about 19 degrees) stands in for.
- **Its kick by `KickOf`** (1.78 cm and 1.88 degrees at 62 ms), as the F2000's and the SG 553's.
- **The magazine's hold** is the SG 553's grip moved onto this magazine (5.6), not the game's own hand, which sinks into it.

### 5.8 The offline checks

`build\g36ctest.exe` from the worktree's root (31 checks): T1 its fitted tables' turns (48, determinants within 0.001 of 1); T2 the rows (its places
and back edges in order, its hands, the AK block without a bolt catch, the handle folded ahead of its hinge and swung 90 degrees to the left, the
sights, what's measured, the waves and moments, its draws, spread row 24, 500 m/s, "g36c"); R1 the palms in both recordings; R2 every rest the rows'
to 0.1 mm and 0.01 degrees, every move inside its window; R3 the kick (both recordings, held fire); R4 the counts and the chamber rule; R5 the dry
timeline (run dry, held back by the game's look, swung out 90.00 degrees, its hinge, drawn 105.2 mm, home, folded); M1 (each recording) the depth pass
the body's and the rounds' every frame; D1 the converter on both; M1 the dumps' skeleton lines, sizes and vertices; M2 the magazine's box, seat and
back edges, the hook, the muzzle, the port; M3 the dots' line and the zoomed eye 0.77 mm off it, the other bones' eyes through their rests, kRearZ; B1
to B5 either hand through `src/handmag.cpp` (rocked off its hook and free 57 mm down, home by itself, the flick at 2 m/s and not at 0.4, no button,
the handle swung out 90 degrees by its fifth frame and drawn its whole 105 mm, 36 mm none, 60 mm one); B7 the hands' middles mirrored on the seated
magazine; S1 and S2 the places in the sources.

### 5.9 Not measured, not checked

- The GIGN's G36C with its optics: the RX01 and the ACOG on held guns aren't built (comrades.md's list item 7); the EoTech on it and a foregrip's left
  hand are not checked.
- The real G36's bolt release in the trigger guard and a held-open look: not built (the owner's call). The 2 cm handle flick of its tactical reloads:
  not reproduced.
- A recording of it run dry and drawn again (seatresttest's `G36C_dry.bin`: SKIP); its casings, its loose body and magazine falling, its sounds, in
  play. No Marines' level carries it: their hold of it is D1's alone.

## 6. The P90

Built 2026-12-09 by builder 3 (`src/p90rows.h`, word `p90`, off by default till its runbook passes: `p90 1` turns it on, section 1.2). Comrades'
police drop it in the street (the bus, the police cars); the GIGN's SMG men carry it with an EoTech or an RX01. No Marines' level carries it.

### 6.1 What the game draws

- Its body 16398 from 0 (one buffer: 65592 bytes of indices, 330976 of vertices), four entries: 0 the magazine (Wep_Mag, skeleton bone 7: the 50-round
  box along the top, its rounds part of it, no draw of their own), 1 the cocking knobs (bone 4: a slide with a knob out of each side, ahead of the
  thumbhole), 2 the trigger (Wep_Trigger, 3), 3 the frame (Wep_Root, 1: the whole bullpup shell, grip and thumbhole, barrel). Its vertices by entry
  1245, 353, 62, 4311. Its depth pass 16398 from 16398: the same four.
- Its irons are the shared sights (`Weapons/Common`, the M98B's too with no optic): the back sight 3198 from 0, its two dots 48 from 3198, its depth
  pass 3246 from 3246; the front sight 576 from 0, its dot 24 from 576, its depth pass 600 from 600 (buffers of their own, 12984 and 2400 bytes of
  indices; rigid on their palettes' bone 0, at the frame's own place), drawn only when the kit carries no optic of another's
  (`Weapons/Common/NoOptics`). The swap carried the AS Val's unlock, so the recordings drew none of them: their dumps are from the game's files
  (`general_back_sight_1p_mesh`, `general_front_sight_1p_mesh`) and their places the blueprint's sockets (`build\gamesounds\ebx\weapons_p90_p90.txt`).
- No other held row has 16398.

### 6.2 On the frame (entry 3, Wep_Root: x to its left, y up, z to the muzzle, metres)

| What | Where | Source |
| --- | --- | --- |
| The bones at rest | the magazine (0, 0.132856, 0.262159) turned 5.97 degrees about x (its front up), the knobs (0, -0.068335, 0.075404), the trigger (0, 0.055341, 0.248529) | MEASURED: both recordings' still frames, the rows' to 0.001 mm and 0.0000 degrees (p90test R2) |
| The game's palms | right (-0.0512, -0.0925, 0.2905) on its grip, left (0.0097, -0.0706, 0.4683) in front of the thumbhole | MEASURED: Dima's gloves with skin.cpp's palm points, 105 and 110 still frames, spread 0.08 and 0.11 mm, the rows' within 0.06 mm (R1) |
| Its sights' line | the back sight's two dots (x 0.0031 and -0.0031, y 0.1116, z 0.3611), the front dot (0, 0.1099) at z 0.4825: falling 0.80 degrees (up 0.80, right 0), y 0.1088 at the muzzle | the irons' meshes at the blueprint's sockets (M3) |
| The game's zoomed eye | (0, 0.113, 0.204), forward (-0.0017, -0.0080, 1), FOV 40: 0.84 mm off the dots' line at its own z, its own line past the rear dots 0.3 mm and the front dot 0.9 mm; the same eye in the magazine's (turned), the knobs' and the trigger's bones the frame's through their rests (0.78 mm) | MEASURED: `P90_zoom.txt` (08:05, its irons not drawn; p90test M3, 1.5 mm wanted): kEyeMeasured, its kHeldEyes row {16398, eye z 0.204, rear z 0.3555} (where the surface of the gun and its irons first comes within 1 cm of the line ahead of the eye: the back sight, 2.7 mm ahead of its rear face). Its own line falls 0.46 degrees, the dots' 0.80: up is the dots' (what the player lines up) |
| Its muzzle | (0, 0.0152, 0.5591): the barrel's front, the frame's furthest z | the mesh (M2); its data's flash (0, 0.015, 0.52) 3.9 cm inside it |
| Its ejection port | (0, -0.05, 0.2), turned (0, -15, 90): down through the bottom behind the grip, as the real P90 throws them; not turned again zoomed | its 1p shell effect, `fx_shellejection_46mm` (the MP7's own) |
| Its magazine | seated along its top, 27.3 cm long (z 0.2062 to 0.4794), 5.4 cm across, 3.2 cm tall (y 0.0248 to 0.0567), its front up 5.97 degrees; its box in its own vertices' space (-0.0272, -0.1298, -0.0665) to (0.0272, -0.0755, 0.2078) | the mesh (M2, 0.04 mm) |
| Where the hand takes it | the grab (0.0353, 0.0816, 0.2826): the game's own left palm laid on its top's rear before it lifts it, out over its left edge (P90_partial 4.844 to 4.985 s); its mirror over the right edge (`grabTo` -0.0353): a wide box, taken anywhere across its top | the recording (boxway's grab); M2 |
| Its middle, top, front | the middle (0, 0.0408, 0.3428); its underside's middle (0, 0.0248, 0.3428), what lies on the receiver (handmag's `top`); its underside's front edge (0, 0.0248, 0.4794); its catch behind it (0, 0.0567, 0.2062), DERIVED and unused (no button, nothing knocks it off) | the mesh (M2) |
| Its knobs | the left knob's front part (0.0210, 0.0075, 0.4801) (x 0.0155 to 0.0265, z 0.4726 to 0.4875), the right's its mirror, 4.2 cm apart; the lever their middle (0, 0.0075, 0.4801), on the gun's middle line; travel 10.1 cm straight back | the mesh (M2, 1 mm); the travel MEASURED (R5) |

### 6.3 What the game does

- P90_partial.bin: 8 rounds from 1.563 s; the left palm laid on its top's rear 4.844 to 4.985 s; the rear lifted from 5.000 (4 cm up by 5.078, turned
  18 degrees), slid back off the receiver (13 cm back by 5.219, turned 33), then away (54.3 cm from its seat at 5.532); the fresh one laid on 12 cm
  behind its seat at 5.969 (1.7 cm up, turned 4.9 degrees), slid forward to 2.7 cm above its seat by 6.141 and pressed down home at 6.282 (the count
  43 to 51 at 6.297: 50 and one chambered).
- P90_empty.bin: 51 rounds, fired dry; the magazine off 5.625 to 6.906 (thrown less far: 46.9 cm at 6.344), the fresh one home at 6.922; the knobs
  creep 14 mm forward with the fresh magazine (5.906 to 6.906), home again by 7.437, then drawn straight back 10.12 cm (x and y within 0.01 mm, never
  turned) by 7.562, held till 7.656 and let go: home by 7.781; the count 0 to 50 at 7.281 (none chambered); then a second, tactical reload 8.656 to
  9.937 (the count 50 to 51 at 9.937). The knobs stay at rest through the dry fire (no bolt catch); firing never moves them (no kick of its lever).
- **Its kick** (`KickOf`): P90_partial's first round 1.81 cm back at 47 ms and 1.78 degrees up at 47 ms (the second round counted 62 ms on);
  P90_empty's held fire 2.36 cm back on average over 230 frames, its own first round 1.81 cm and 1.92 degrees at 47 ms. kick.tsv's line 47 is the
  partial recording's.
- **Its waves** (`gamesounds --wav p90_reload`): the long one 3.167 s (from empty; its 0 at 4.95 s in P90_empty.bin): the catch at 0.49, the old one
  lifted and slid off 0.58 to 0.72, the fresh one laid on and slid 1.06 to 1.38 and 1.73 to 1.90, snapped home 1.95 to 2.02, the knobs taken 2.31 to
  2.40, drawn back 2.43 to 2.58, let go 2.73 to 2.80. The short one (2.833 s) has the magazine's alone. gamesounds' four cuts: `mag_out` 0.475 to
  0.735, `mag_in` 1.945 to 2.025, `lever` 2.435 to 2.585, `bolt` 2.725 to 2.815.
- **Its scatter:** its own GunSwayData (standing base 1 to 7, moving 1.5, jumping 7, sprinting 3, both vaults 2.5, 0.06 a shot each; its recoil 10,
  0.18 a shot, -0.4 to 0.4 sideways, 10, 20; zoomed 0.5 to 3 both; crouched 1 and 1.25; prone 1 and 1.25), 420 m/s (the SCAR-H's too: section 1.4).

### 6.4 In VR (by the rows and the offline tests; not yet seen in the headset)

- Held in either hand at once by its measured palms, in Dima's arms and the Marines' (D1); its irons drawn with it when its kit has them (kHeldParts'
  six rows).
- **Its sights' line proven offline:** aimed down its dots, its bullets start on the dots' line at the muzzle's distance, and recoil gets its eye: no
  "zoomed eye isn't measured" line for it. Its 420 m/s start is written only while its row is the gun in hand (shotplace.h's `TakeOf`; never on
  IsBulletSpeed: the SCAR-H as on main).
- **Its magazine by hand** (no magazine button): either free hand takes it anywhere across its top (a wide box: the left by the game's own place over
  its left edge, the right by the mirror over its right edge, each hold the left's fitted one mirrored about the magazine's middle) and draws it off
  along its own reload's way, the rear lifted and slid back off the receiver, each hand's pull followed along its own place's path as the box yaws 27
  degrees; free once its grab point has come 16 cm along (16.8 cm with the dead pull). Pushed straight down into the gun it stays in (the hand let go
  of 8 cm off its way). A fresh one from the belly brought near where the game's own is laid on (12 cm behind its seat) is caught by the magnet and
  goes home along the game's way in (slid forward, pressed down). Nothing knocks the seated one off the top (`noKnock`). X tapped: "Input: X: this gun
  has no magazine button: ..."; X held: the game's own reload.
- **Its knobs by hand:** either free hand at its own side's knob (by the trigger from anywhere, by the grip from above or the side: the left's fitted
  hand is 7.9 cm from the knobs, inside the grip's 10 cm reach and nearer than the front grip's 11.1) takes them: the left's fitted hand (its own
  empty reload's, vanilla) on the left knob, the right's its mirror on the right knob; drawn straight back up to 10.1 cm; let go past half a round is
  chambered, under half none; they spring home. From below only by the trigger (a grip there is the front grip's: otherhandtest's `underByTrigger`),
  with the same hold (none fitted from below: magfit's under sinks the middle and ring fingers 11 mm into the thumbhole's guard). The game's 14 mm
  creep is not reproduced.
- **Run dry:** no bolt held back: "Held magazine: it's run dry: a new magazine, then the lever"; a fresh magazine, then the knobs.
- **Its kick, scatter, bullets:** the recorded kick (1.81 cm back, 1.78 degrees, held fire 2.36 cm); its scatter row 25; 420 m/s made faster by
  `bulletspeed` as every gun's.
- **Dropped:** its loose magazine (loose.cpp: 50 rounds of 6.2 g, about 0.10 kg empty, straight) and its loose gun (gunbodies.h: 2.6 kg, 22 hull
  points, polymer, its irons' points); its casings' row (casings.cpp: out of the bottom behind the grip, 9 mm brass, the nearest the table has to the
  5.7x28: flagged; in play the game's own from its shell effect, as the G36C's); its shape (shaperecipes.h: the frame with its magazine and knobs left
  out, the trigger at its rest).
- Its magazine sounds as polymer; every sound is the game's own (gamesounds' cuts of its long wave).
- Its log lines (its default off): "Held gun: the P90 held and worked by the mod (weapon.txt p90 1: its hold, its kick, its sights' line and zoomed
  eye, its magazine off the top and on along its own reload's way, its cocking knobs: docs/research/street-guns.md)"; with `p90 0` or no line "Held
  gun: the P90 the game's own, as before it (its hold and its reload: weapon.txt p90 0, or no line: the default)".

### 6.5 The rows, file by file

- `src/p90rows.h` (NEW): every row above with its source; `kMag` (wide, its way, `noKnock`), `kWay`, the kick, the reload's moments and waves,
  `kReloadDoc`. It includes its fitted tables and its way itself, in namespace magposes: `src/magposes/p90.h` (the magazine), `p90_lever.h` (the
  knob), `p90_way.h` (its way off and on).
- `src/skin.cpp`: the include; the nine word sites; the kHeldKinds row (`palmsLearned` false, `eyeUnmeasured` false, `reloadUnfitted` false);
  `kP90Bones` (HeldMagBones: the magazine 0, its rounds none of their own, depth {0, -1}, the lever 1, its box, its `reloadDoc`); kHeldParts' six
  irons rows (3198/0, 48/3198, 3246/3246, 576/0, 24/576, 600/600); its kHeldEyes row; its kStreetGuns line; its kGuns row (25), its assert, the
  chain's end, and `shotplace::kP90Speed == p90rows::kSpeed` asserted.
- `src/hands.cpp`: weapon.txt `heldtest 1`'s scripted pull for a box whose way leaves its gun upward (the P90's alone): the hand through the places
  its way's rows put the grab point (p90test B7: drawn straight to the way's end, the box would stay in); every other gun's pull as before.
- `src/casings.cpp`, `src/loose.cpp`, `src/gunprofile.h` (`{"p90", "P90"}`), `src/magsound.h` (the polymer line), `src/shaperecipes.h` (`{"p90", 3,
  "0,1", {52, 92, 200}, ...}`), `src/gunbodies.h` (gunbodyfit's, with its two sights' points), `tools/recoil/kick.tsv` line 47 (recorded) and
  `src/recoilguns.h`.
- `tools/gamesounds.cpp`: the alias `{"P90", {"p90"}}`, its long wave, the four cuts. `tools/holdpic.cpp` and `tools/gunbodyfit.cpp` (its row and its
  two sights').
- Tests: `tools/p90test.cpp` (NEW, CMake target `p90test`, selftest's line); its rows in heldmagtest, learntest, leverfingerstest, magseattest,
  seatresttest, otherhandtest (with `Rig::underByTrigger`), profiletest, stretchtest, dimaarmstest, loosetest.

### 6.6 How its tables were made (in the worktree's `build\`)

- Its palettes at rest: `build\p90test.exe --rest <folder>` (the body's four, the magazine turned, and the depth pass's four: byte for byte the
  worktree's `build\mesh_16398_0_bones.bin` and `mesh_16398_16398_bones.bin`, copies of `build\gamemesh\p90_1p_mesh\`); its irons' dumps are rigid as
  written.
- Its fitted hands (magfit, width 1, the fingers whole):
  - `magfit build build/fits/p90_b.bmp 16398 3 0 0.06 P90 build/fits/p90_b.h vanilla build/survey/P90_partial_gloves.bin 5969 6282` (its tactical
    reload's hand pressing the fresh one home, steadiest at 6.188 s: on the magazine as the hand that lifted the old one, the palm 8.1 mm off it);
  - `magfit build build/fits/p90_lever.bmp 16398 3 1 0.03 P90Lever build/fits/p90_lever.h vanilla build/survey/P90_empty_gloves.bin 7453 7734` (its
    empty reload's hand on the knob, steadiest at 7.656 s);
  - from below, `... P90LeverUnder ... under 0.024 0.0075 0.479`, rejected: it sinks the middle and ring fingers 11 mm into the thumbhole's guard;
  - copied to `src/magposes/p90.h` and `p90_lever.h`.
- Its way: `boxway build/survey/P90_partial.bin 16398@0 3 16398@0 0 0.0353 0.0816 0.2826 0 0.0408 0.3428 5000 5219 5969 6282 P90 build/fits/p90_way.h
  free 0.16 onstart 5969`, copied to `src/magposes/p90_way.h` (its slide off, 18 rows to 18.2 cm along; on, 24 rows, 0.31 s to the seat).
- Its shape: `gunshape build build/guns/p90.bin 0.003 16398 3 0,1`. Its loose body: gunbodyfit (its body and its two sights'). Its kick: kick.tsv's
  line 47 from the partial recording, then `tools/recoilgen.ps1`.

### 6.7 Changed from the design, and why

- **Its eye accepted offline** from `P90_zoom.txt` (the critic's 11th: on its dots within 1.5 mm): kEyeMeasured true, its kHeldEyes row; kRearZ 0.3555
  from the surfaces of the gun and its irons, not a vertex's.
- **A wide box:** the grab the game's own palm's place over the left edge, `grabTo` its mirror. With the grab on the gun's middle and not wide, the
  left's pull was followed along the middle's path, 3.5 cm from its hand, and came free 2.6 cm late; with the palm's grab and not wide, the right's
  hold was the left's mirrored about the palm itself (the back of the hand to the magazine).
- **The knobs' place** is the left knob's front part from the mesh (3 mm off the first guess), and the lever their middle, so each hand's fitted hold
  lands on its own side's knob.
- **R2's windows** include the creep (the knobs' window from 5953 ms), the empty reload's throw (46.9 cm, not the tactical one's 54.3) and the second,
  tactical reload (8656 to 9937 ms).
- **The knobs from below** are the trigger's only (otherhandtest's new `Rig::underByTrigger`), the grip there being the front grip's: checked both
  ways.
- **heldtest 1's pull** goes through its way's rows (hands.cpp): its scripted straight pull, 16 cm down, would leave the magazine on top.

### 6.8 The offline checks

`build\p90test.exe` from the worktree's root (32 checks): T1 its fitted tables' and its way's turns (90, determinants within 0.001 of 1); T2 the rows
(the grab the palm's and the middle the gun's, its rear edge, its hands, a box on top's block: no button, `noKnock`, no bolt catch, its way, not
rocked, wide; its way in order; its knobs' middle on the gun's middle; the sights, what's measured, the waves and moments, its draws, spread row 25,
420 m/s, "p90"); R1 the palms in both recordings; R2 every rest (the magazine turned) and every move inside its window; R3 the kick; R4 the counts and
the chamber rule; R5 the knobs (at rest through the dry fire, the 14 mm creep, drawn 101.2 mm straight back, held, home); M1 (each recording) the
depth pass the body's every frame, none of its irons' draws; D1 the converter on both; M1 the dumps' skeleton lines, sizes, its irons' six draws; M2
the magazine's box and seat, the grab over the left edge and its mirror, the muzzle, the port, the knobs; M3 its irons at the blueprint's sockets, the
dots' line, the zoomed eye 0.84 mm off it, the other bones' eyes, kRearZ; B1 to B5 either hand through `src/handmag.cpp` (along its way and free at
168 mm, straight down never out, no button, a fresh one caught and seated along its way, never knocked off at 2 and 4 m/s, the knobs at its own side's
knob drawn 101 mm, 48 mm none, 56 mm one); B6 the hands mirrored on the magazine and the knobs; B7 heldtest 1's scripted pull through its way's rows
(free at 1.944 s; drawn straight it stays in) and its fresh one to the scripted place (caught, home at 4.264 s); S1 and S2 the places in the sources.

### 6.9 Not measured, not checked

- Its irons in play: drawn only with `NoOptics`, and never seen drawn by the game at all (the swap carried the AS Val's unlock): their six draws'
  rows are from the game's files. Its NoOptics step (section 7, L step 9) draws them unzoomed on the held gun in both eyes, with Z1's look at the
  game's eye with them drawn; whether a police P90 picked up carries `NoOptics` is the runbook's pickup step. The GIGN's EoTech on it is not
  checked, the RX01 has no row.
- Its casings (9 mm brass for the 5.7x28) and their way down out of the bottom; its loose body and magazine falling; its sounds, in play.
- A recording of it run dry and drawn again (seatresttest's `P90_dry.bin`: SKIP). No Marines' level carries it: their hold of it is D1's alone.

## 7. In the game: the runbook for all five (the main session, nobody in the headset)

Comrades' checkpoint (the AS Val in slot 0); LOAD LAST CHECKPOINT only, then the ~100 s car ride: wait for "Bare hands: allowed". God mode on. Fire
only at `standin -45`, before the gate. No grenades. weapon.txt stays under 1023 bytes; at the end the AS Val goes back and the owner's weapon.txt is
put back (its SHA256 compared). **Copy `build\bf3vr.log` aside before each relaunch.** Swaps with `build\guntools\gunswitch8.ps1 -Gun <G> -From
'ASVal/ASVal'` **without `-XHalf`** (the game menu is full width today). `<word> 0` gives today's gun. X tapped by a script is F16:
`tools\drawhunt.ps1 -Action f16` (input's MagazineTap, as X's own tap; it sends only with the game in front). `heldtest 6` taps X only on a gun with a
magazine button (the F2000's): on the SG 553, the G36C and the P90 its hand works on without X, and on the MP7 (no magazine by hand) it does nothing.

**The words on (the defaults are off: section 1.2).** With the lane's DLL each street gun is the game's own unless weapon.txt says otherwise, so
every weapon.txt the runbook writes in a gun's L steps carries that gun's word on, and in the street pickups all five: `Put('-10', "f2000 1`n")` for
the bare `Put('-10')`, `Put('-10', "f2000 1`nheldtest 1`n")` for a step's "`heldtest 1`", `Put('-45', "f2000 1`n")` for the dry fire, and so on (the
steps below spell out their first ones). Without it step 1's lines don't come, only "Held gun: the F2000 the game's own, as before it (... weapon.txt
f2000 0, or no line: the default)" if the flag changed.

The order (about an hour): Z1's state (below: nothing owed but the P90's look, now in its NoOptics step); the lane's DLL; the L steps gun by gun (the F2000, the SG
553, the MP7, the G36C, the P90); the street pickups; Z2 and Z3 (the MP7's reload and kick). The Marines' arms later.

**Z1: the zoomed eyes (data; no lane DLL needed).** Taken 2026-12-09, 11:54 to 12:00, for the G36C, the SG 553 and the F2000:
`build\survey\G36C_zoom2.txt`, `SG553LB_zoom2.txt`, `F2000_zoom2.txt`, each after "FOV: source 40.0", the SG 553 and the F2000 with `NoOptics` mapped
(their sights' draws, 5616/0 and 2004/0, in the scans). Read offline:

- **The G36C's: accepted** (g36crows.h, g36ctest M3): on its frame, eye (0, 0.106, 0.101), forward (0.0017, -0.0001, 1), 0.77 mm off its dots' line:
  its kHeldEyes row, kEyeMeasured true.
- **The P90's: accepted** from `P90_zoom.txt` (08:05, its irons not drawn: the AS Val's unlock), 0.84 mm off its dots' line (p90test M3). With its
  irons drawn it is a look, not a need: `NoOptics`, P90/P90, the same steps; expect "Draw scan: 16398: the view in its bone 3: eye (...)" within 1.5
  mm of (0, 0.113, 0.204), and 3198/0, 48/3198, 576/0, 24/576 in the key list; saved as `build\survey\P90_zoom2.txt`.
- **The MP7's: accepted** from `MP7_zoom.txt` (section 4.2); none owed.
- **The F2000's: read, not yet taken in.** On its frame, eye (0, 0.110, 0.120), forward (0.0016, 0.0021, 1): 0.7 mm under its sight's line at the eye;
  its own line passes the rear ring's middle 0.4 mm and the front dot 0.8 mm off (within the 1.5 mm the MP7's and the P90's were accepted by), looking
  0.12 degrees up and 0.09 sideways of level: 0.02 over the 0.1 degrees this runbook asked before (the scan gives the eye to 1 mm and its direction to
  4 places). Its rows are builder 1's, unchanged here: f2000test M3 reading the file, its kHeldEyes row {18720, eye z 0.120, rear z 0.2871} and
  kEyeMeasured true are the next builder's (section 10).
- **The SG 553's: read, not accepted.** On its frame, eye (-0.003, 0.067, 0.135), forward (0.0008, -0.0020, 1): 2.5 mm above its irons' line (x
  -0.0024, y 0.0645) at the eye; its own line passes the rear notch 2.2 mm above it and the front dot 1.4 mm above: over 1.5 mm at the notch. Its
  irons' line wants a look against this eye before a kHeldEyes row (section 10).

To take a scan again (the steps as run): map `sightmap -Sight 'Weapons/Common/NoOptics'` (`-ListOnly` first); swap; the ride; the lowered hold; right
button down; wait for **"FOV: source 40.0"** (never 30.0); `Put('-10', "drawscan 40`nglassdump N`n")` for 3 s (a new N each time), then `Put('-10')`.
Expect "Draw scan: <body>: the view in its bone <frame>: eye (...), forward (...)" (the F2000 18720 bone 4, the SG 553 17937 bone 3, the G36C 21105
bone 0, the P90 16398 bone 3) and its sight's draws in the key list (the F2000's `dump 2004 0`, `dump 90 2004`, `dump 2094 2094`; the SG 553's `dump
5616 0`, `dump 18 5616`, `dump 5634 5634`; the G36C's dots 108/21105 always). Save the lines as `build\survey\<G>_zoom2.txt` and a still
`gunzoom_<G>_irons`; `-Undo` (and again in finally). The MP7 needs none; taken all the same (MP7/MP7 with `NoOptics`), it should give the same eye,
(0, 0.056, 0.074), within 1.5 mm.

**L (with the lane's DLL installed), the F2000 first (about 8 min).**

1. Swap to F2000/F2000, wait on foot 20 s, then `Put('-10', "f2000 1`n")`. Expect "Held gun: the F2000 held and worked by the mod (weapon.txt f2000
   1: its hold, ...)" (no ", the default": its default off); "Held gun: 18720 indices in hand" with no wait for palms to be learned; "Held
   magazine: the left hand works the F2000's magazine, lever and the rest now"; "Rifle: its scatter's numbers found in N places" (N at least 1); "Held
   gun: its bullets start at (...) from the game's eye (left, up, forward), on ... line"; "Recoil: the F2000's zoomed eye isn't measured ..."; the
   "Dima's arms:" count as before; no "Crash guard" line.
2. Stills: `still.ps1 -Out sg_f2000_on` (the stand-in hands on the grip and the fore-end); `Put('-10')` (no line: its default): "Held gun: the F2000
   the game's own, as before it (its hold and its reload: weapon.txt f2000 0, or no line: the default)"; still `sg_f2000_off`; `Put('-10', "f2000
   1`n")`: "Held gun: the F2000 held and worked by the mod (weapon.txt f2000 1: ...)".
3. `heldtest 1`: the magazine out and in, then the handle: "Held magazine: pulled out by hand", "a fresh one taken at the belly", "near the well:
   going home by itself", "the fist closed on the lever", "the lever let go of, drawn 142 mm", "a round chambered".
4. `heldtest 2`: the old magazine stays in (no "knocked the old one out").
5. `heldtest 3` and `4`: the handle over the top and from below; a still of each.
6. `heldtest 6` (X): the magazine drops, with the mag_out clip (never "Input: X: this gun has no magazine button"); X again with it out: "Input: X
   with the magazine out: take one at the belly".
7. Dry: `Put('-45', "f2000 1`n")`, fire 4.0 s before the gate: "Held magazine: it's run dry: a new magazine, then the lever"; `heldtest 1`: "a
   round chambered".
8. Films (`streamview 0`, both eyes): at `standin -45` before the gate, `burstnow 16 2` written with `filmtrigger 2 1 1` (the stand-in's real rounds,
   into the ground): the kick, the flash at the muzzle, the casings out of the forward tube on the right; then `burstnow 16 5` with `heldtest 1`,
   with `heldtest 3` and with `heldtest 4`: the magazine down its way, the handle drawn over the top (the game's own hand) and from below (the
   refitted hold: its palm on the paddle, its thumb free, section 2.6). Each burst's `build\eye_burst_N.bmp` moved aside before the next. Its hold
   in both eyes from these films is the release rule's (section 1.2).
9. **NoOptics, unzoomed (about 4 min; the review of 2026-12-09: its sight's three draws were seen by the game only zoomed, in Z1's scan).** `-Undo`
   the swap; map `sightmap -Sight 'Weapons/Common/NoOptics'` (`-ListOnly` first); swap to F2000/F2000; the ride; on foot, the lowered hold, **no right
   button** (never zoomed). `Put('-10', "f2000 1`ndrawscan 40`n")` for 3 s, then `Put('-10', "f2000 1`n")`. Expect in the scan's key list 2004/0 (its
   own 1x sight), **90/2004** (its reticle's rear ring and front dot) and 2094/2094 (their depth pass), each drawn on the held gun, with "Held gun:
   18720 indices in hand". Then a still down the sight in both eyes (`streamview 0`, the head lowered to the rear ring: `still.ps1 -Out
   sg_f2000_sight`): the sight on the gun in the hands, its ring and dot drawn, in each eye. **If 90/2004 isn't in the unzoomed scan** (drawn only
   zoomed, as the RX01's dot: `src/rx01.h`), the step's notDone says so: its marks would need a lens row, an 11th sight row, which `kHeldSights`' cap
   of 10 doesn't allow; nothing is built for it here. `-Undo` (and again in finally).
10. Regression: swap to AKS74u/AKS74u: heldtest 1's lines and the stills as before the lane.

**L, the SG 553 (about 8 min, after the F2000's).**

1. Swap to SG553LB/SG553LB, wait on foot 20 s, then `Put('-10', "sg553 1`n")`. Expect "Held gun: the SG 553 held and worked by the mod (weapon.txt
   sg553 1: ...)"; "Held gun: 17937 indices in hand" (no wait for palms to be learned);
   "Held magazine: the left hand works the SG 553's magazine, lever and the rest now"; "Rifle: its scatter's numbers found in N places" (N at
   least 1: the first scan at 430 m/s); "Held gun: its bullets start at (...)"; "Recoil: the SG 553's zoomed eye isn't measured ..."; the "Dima's
   arms:" count as before; no "Crash guard" line.
2. Stills: `still.ps1 -Out sg_sg553_on` (the stand-in hands on the grip and the fore-end); `Put('-10', "sg553 0`n")`: "Held gun: the SG 553 the
   game's own, as before it (its hold and its reload: weapon.txt sg553 0, or no line: the default)"; still `sg_sg553_off`; `Put('-10', "sg553
   1`n")`: "Held gun: the SG 553 held and worked by the mod (weapon.txt sg553 1: ...)".
3. `heldtest 1`: "Held magazine: pulled out by hand", "a fresh one taken at the belly", "rocked home", "the fist closed on the lever", "the lever
   let go of, drawn 80 mm" (about: its knob's whole travel), "a round chambered".
4. `heldtest 2`: "the fresh one knocked the old one out at N m/s" (the Afghan flick).
5. `heldtest 3` and `4`: the knob over the top and from below; a still of each (`sg_sg553_over`, `sg_sg553_under`).
6. F16 (X): "Input: X: this gun has no magazine button: take it out by hand, or knock it out with a fresh one"; the magazine stays in (`heldtest 6`
   taps X only on a gun with a button).
7. Dry: `Put('-45', "sg553 1`n")`, fire 4.0 s before the gate: "Held magazine: it's run dry: a new magazine, then the lever"; no "bolt held open"
   line (none built: the critic's 1st); `heldtest 1`: "a round chambered". The release by a slap has no scripted test: the owner's check (section
   8), and sg553test B5 offline.
8. Films as the F2000's step 8: the kick, the flash, the casings to the right; the magazine rocked out and in with `heldtest 1`; the knob over the
   top and from below (the refitted hold: section 3.6) with `heldtest 3` and `heldtest 4`. Its hold in both eyes from these films.
9. **NoOptics, unzoomed (about 4 min; its irons' draws were seen by the game only zoomed, in Z1's scan).** As the F2000's step 9 with
   SG553LB/SG553LB and `sg553 1`: expect 5616/0 (its irons), 18/5616 (their front dot) and 5634/5634 (their depth pass) in the unzoomed scan's key
   list, each drawn on the held gun; a still down the irons in both eyes (`sg_sg553_irons`): the rear notch and the front dot on the gun in the
   hands, in each eye. A draw missing unzoomed goes in the step's notDone. `-Undo`.

**L, the MP7 (about 6 min).**

1. Swap to MP7/MP7, wait 20 s, then `Put('-10', "mp7 1`n")`. Expect "Held gun: the MP7 held by the mod (weapon.txt mp7 1: ...)"; "Held gun: 24186
   indices in hand"; "Rifle: its scatter's numbers found in N places"
   (the first scan at 390 m/s); "Held gun: its bullets start at (...)"; **no** "zoomed eye isn't measured" line for it (its kHeldEyes row); the
   "Dima's arms:" count as before; no "Crash guard" line.
2. Stills `sg_mp7_on`, then `mp7 0`: "Held gun: the MP7 the game's own, as before it (... weapon.txt mp7 0, or no line: the default)" and
   `sg_mp7_off`; `Put('-10', "mp7 1`n")`: "Held gun: the MP7 held by the mod (weapon.txt mp7 1: ... its sights' line ...); its magazine by hand
   waiting for its own recorded reload ...".
3. `heldtest 1`: "Held gun: the MP7's magazine, handle and bolt by hand wait for its own reload's hands (... the MP7: the runbook's Z2 records
   it) ..." once, and nothing of the gun moves. F16 (X): the game's own reload (the mod presses R), no drop by the mod (`heldtest 6` does
   nothing for it: no magazine by hand).
4. Aimed (right button down), a still `sg_mp7_zoomed`: the dots on the line, and never "Recoil: the MP7's zoomed eye isn't measured ...".
5. Films as the F2000's step 8 (the placeholder kick, the casings to the right): its hold in both eyes.

**L, the G36C (about 8 min).**

1. Swap to G36C/G36C, wait on foot 20 s, then `Put('-10', "g36c 1`n")`. Expect "Held gun: the G36C held and worked by the mod (weapon.txt g36c 1:
   ...)"; "Held gun: 21105 indices in hand" (no wait for palms to be learned); "Held
   magazine: the left hand works the G36C's magazine, lever and the rest now"; "Rifle: its scatter's numbers found in N places" (N at least 1); "Held
   gun: its bullets start at (...)"; **no** "Recoil: the G36C's zoomed eye isn't measured ..." line (its kHeldEyes row); the "Dima's arms:" count as
   before; no "Crash guard" line.
2. Stills: `still.ps1 -Out sg_g36c_on` (the stand-in hands on the grip and the fore-end, the dots on the carry handle); `Put('-10', "g36c 0`n")`:
   "Held gun: the G36C the game's own, as before it (its hold and its reload: weapon.txt g36c 0, or no line: the default)"; still `sg_g36c_off`;
   `Put('-10', "g36c 1`n")`: "Held gun: the G36C held and worked by the mod (weapon.txt g36c 1: ...)".
3. `heldtest 1`: "Held magazine: pulled out by hand", "a fresh one taken at the belly", "near the well: going home by itself", "rocked home", "the
   fist closed on the lever", "the lever let go of, drawn 100 mm" (the scripted hand's 10 cm; its stop is 105), "a round chambered". A still about 7.7
   s in, `sg_g36c_handle`: the handle swung out to the gun's LEFT, drawn back with the bolt carrier.
4. `heldtest 2`: "the fresh one knocked the old one out at N m/s" (the Afghan flick).
5. `heldtest 3` and `heldtest 4`: the handle over the top and from below: "the fist closed on the lever", "the lever let go of, drawn 100 mm" each;
   from below it takes the same hold (none fitted from below); a still of each (`sg_g36c_over`, `sg_g36c_under`).
6. F16 (X): "Input: X: this gun has no magazine button: take it out by hand, or knock it out with a fresh one"; the magazine stays in.
7. Dry: `Put('-45', "g36c 1`n")`, fire 4.0 s before the gate: "Held magazine: it's run dry: a new magazine, then the lever"; no "bolt held open"
   line (no bolt catch); `heldtest 1`: "a round chambered".
8. Films as the F2000's step 8: the kick, the flash at the flash hider, the casings out of the port to the right; the magazine rocked out and in and
   the handle swung out and drawn with `heldtest 1`, **the bolt carrier drawn back with the handle in both eyes** (DrawHeldPart's lever block for
   `leverAlso`, which no offline test runs: the release rule's own film for the G36C, section 1.2), and with `heldtest 3` and `heldtest 4`.

**L, the P90 (about 8 min).**

1. Swap to P90/P90, wait on foot 20 s, then `Put('-10', "p90 1`n")`. Expect "Held gun: the P90 held and worked by the mod (weapon.txt p90 1: ...)";
   "Held gun: 16398 indices in hand"; "Held magazine: the left hand works the P90's
   magazine, lever and the rest now"; "Rifle: its scatter's numbers found in N places" (N at least 1); "Held gun: its bullets start at (...)" (its 420
   m/s place written with its row in hand); **no** "zoomed eye isn't measured" line; **no** "Held gun: its bullets' start at ... (420 m/s, the P90's,
   with the SCAR-H in hand) ...: not written" line (that is the SCAR-H's alone); the "Dima's arms:" count as before; no "Crash guard" line.
2. Stills: `still.ps1 -Out sg_p90_on` (the right on the grip, the left ahead of the thumbhole; the swap carries no irons); `Put('-10', "p90 0`n")`:
   "Held gun: the P90 the game's own, as before it (its hold and its reload: weapon.txt p90 0, or no line: the default)"; still `sg_p90_off`;
   `Put('-10', "p90 1`n")`: "Held gun: the P90 held and worked by the mod (weapon.txt p90 1: ...)".
3. `heldtest 1`: the scripted hand draws the magazine off along its own way (through its way's rows from 1.3 to 2.0 s: p90test B7): "Held magazine:
   pulled out by hand" (about 1.95 s in), "a fresh one taken at the belly", "near the well: going home by itself", "rocked home" (laid on behind its
   seat, slid forward and pressed down: about 4.3 s in), "the fist closed on the lever", "the lever let go of, drawn 100 mm" (its stop 101), "a round
   chambered". A still about 1.7 s in, `sg_p90_magoff`: the rear lifted, sliding back off the top.
4. `heldtest 2`: no "knocked the old one out" and no "touched the old one" line (nothing knocks it off the top: `noKnock`); the fresh one let go of
   when the squeeze ends.
5. `heldtest 3` and `heldtest 4`: the knobs over the top and from below (by the trigger): "the fist closed on the lever", "the lever let go of, drawn
   100 mm" each, the glove on the LEFT knob; a still of each (`sg_p90_over`, `sg_p90_under`).
6. F16 (X): "Input: X: this gun has no magazine button: take it out by hand, or knock it out with a fresh one"; the magazine stays on.
7. Dry: `Put('-45', "p90 1`n")`, fire 4.0 s before the gate (50 rounds at 900 a minute: 3.4 s): "Held magazine: it's run dry: a new magazine, then
   the lever"; `heldtest 1`: "a round chambered".
8. Films as the F2000's step 8: the kick, the flash, the casings DOWN out of the bottom behind the grip; the magazine off and on its top and the knobs
   drawn with `heldtest 1`, `heldtest 3` and `heldtest 4`: its hold in both eyes.
9. **NoOptics, unzoomed (about 6 min; its irons have never been seen drawn: the swap carried the AS Val's unlock).** As the F2000's step 9 with
   P90/P90 and `p90 1`: expect 3198/0 (the back sight), 48/3198 (its dots), 576/0 (the front sight) and 24/576 (its dot) in the unzoomed scan's key
   list, each drawn on the held gun; a still down the irons in both eyes (`sg_p90_irons`). Then Z1's look with them drawn (right button down, "FOV:
   source 40.0", `drawscan 40`: section 7's Z1, `P90_zoom2.txt`). A draw missing unzoomed goes in the step's notDone. `-Undo`.
10. Regression: swap to AKS74u/AKS74u, then back to the AS Val: heldtest 1's lines and the stills as before the lane; then `-Undo`.

**L, the street pickups (no swap: the guns as the game's soldiers carry them; about 15 min).** God mode on, the AS Val back in slot 0. Each needs the
soldier walked to a body: with nobody in the headset only where the main session can walk him there; otherwise the owner walks there, says done, and
the step runs from there. weapon.txt carries all five words on (`f2000 1`, `sg553 1`, `mp7 1`, `g36c 1`, `p90 1`: written `<on>` here). For each:
picked up, 5 s, `Put('-10', "<on>drawscan 40`n")` for 3 s, then `Put('-10', "<on>")`; the lines of its own step 1; which of its sight's draws are in
the scan's key list (comrades.md's rows take them); a still `sg_<word>_pickup`.

1. The parking deck: a PLR F2000: "Held gun: 18720 indices in hand"; 2004/0 (its own 1x sight), 90/2004 (its reticle's two marks) and 2094/2094
   (their depth pass) only if its kit carries `NoOptics` (the unmasked ones carry an EoTech: then the EoTech's draws); 2004/0 there without 90/2004
   is its NoOptics step's notDone (L, the F2000's step 9).
2. The street: a police G36C: "Held gun: 21105 indices in hand"; its dots 108/21105 with its body; no "zoomed eye isn't measured" line.
3. A GIGN SG 553: "Held gun: 17937 indices in hand"; 5616/0, 18/5616 and 5634/5634 (its irons) only with `NoOptics` (the GIGN's carry an ACOG, an
   RX01 or an EoTech: say which draws were there).
4. A police P90 (no attachment listed: whether its kit then carries `NoOptics` is what this finds out): "Held gun: 16398 indices in hand"; 3198/0,
   48/3198, 576/0 and 24/576 (its irons and their dots) if drawn, and then a still down its dots.

**L, the Marines' arms (later, L9).** Not on Operation Swordbreaker's checkpoint: the street guns' blueprints aren't loaded there (the critic's 4th).
The MP7's on a Semper Fidelis save; the F2000's and the SG 553's on a Great Destroyer (`SP_Finale`) save, the F2000's also on a Kaffarov (`SP_Villa`)
one; each the swap `-From` that save's gun, then its steps 1 and 3. The G36C and the P90 have no Marines' level: their Marines' hold is D1's alone
(offline).

**Z2 and Z3 (the MP7's; the design's with the critic's fixes; what they bring: section 4.9).** Z2: map `-Sight 'Weapons/Common/NoSecondaryAccessory'` (the
regular magazine drawn: 576/468, 468/0, 1044/1044), swap to MP7/MP7, `allrec 12` 0.5 s and R (`MP7R_partial.bin`), `allrec 16` 4.0 s and R
(`MP7R_empty.bin`), the three dumps, `-Undo`. Only `NoSecondaryAccessory`, `u_mp7_silencer` and `u_mp7_flash_suppressor` turn the regular magazine on
(read their exact case first: `U_MP7_Flashlight` doesn't exist, `U_MP7_Targetpointer` doesn't draw it): if the first draws none, map one of the other
two. Then `-Sight 'Weapons/MP7/U_MP7_ExtendedMag'` the same (`MP7X_*.bin`, dumps 816/0, 468/816, 1284/1284). Z3: in Z2's first swap, fire 0.03 s with
`allrec 12` (`MP7_single.bin`); kept only if the count dropped by exactly 1 (MP7_empty.bin counted two rounds 16 ms apart), else again shorter.

## 8. What the owner checks in the headset (Comrades: the garage's F2000 and MP7, the street's SG 553, G36C and P90)

The five are off by default (section 1.2): for his try the main session turns each on in his weapon.txt, a line each, `f2000 1`, `sg553 1`, `mp7 1`,
`g36c 1`, `p90 1` (live, read at its next change; each said in the log "Held gun: the F2000 held and worked by the mod (weapon.txt f2000 1: ...)"),
or builds his own DLL with a gun's `kOnByDefault` true. A line `<word> 0`, or the line taken away, gives the game's own gun back. A players' release
keeps each one off till its runbook steps pass (section 1.2's table).

**The F2000 (the garage's PLR):**

1. Picked up, it is in the hand at once and follows the hands, no longer flat or head-locked; both hands where the game puts them.
2. Through its own sight at 20 to 30 m: single shots land where the dot points. Its sight is drawn only when the kit carries `NoOptics`; whether
   a PLR's F2000 picked up does is unknown (the runbook's street pickups, step 1): with no sight drawn, this point is skipped and said so (never aimed along a line nobody
   can see).
3. Firing: the kick; the casings out of the forward tube on the right.
4. The magazine down out of the stock behind the grip by hand, along the game's own way; X drops it; a fresh one from the belly goes home.
5. The handle on the left, forward: drawn back over the top or from below (from below the palm under the paddle, the thumb free: does it sit
   right?), a round chambered past half.
6. Left-handed: the gun in the left hand, worked by the right.
7. X held still reloads in the game's way, and A never jumps.
8. With the Marines' arms (Kaffarov, The Great Destroyer): points 1 to 7 again.

**The MP7 (the garage's PLR SMG men):**

1. Picked up, it is in the hand at once and follows the hands; both hands where the game puts them.
2. Down its irons' dots at 20 to 30 m: single shots land where the dots point (its eye proven offline from the game's own zoomed view: the first
   street gun with its eye in).
3. Firing: its kick is still a placeholder (1.1 cm, 1.2 degrees): does it feel right? Its casings to the right.
4. Its reload: X held reloads it the game's way; its magazine by hand waits for its own recorded reload (Z2): nothing to grab yet.
5. Left-handed; X held; A never jumps. With the Marines' arms (Kaffarov, The Great Destroyer, New York, Night Shift): points 1 to 4 again.

**The SG 553 (the street's GIGN rifles):**

1. Picked up, in the hand at once; both hands where the game puts them.
2. Its irons at 20 to 30 m only if its kit has them (`NoOptics`); with an ACOG, an RX01 or an EoTech on it, the sight's own row (the EoTech's
   only, for now): with none drawn, this point is skipped and said so.
3. Firing: the kick (its own recorded); the casings to the right.
4. Its magazine by hand: taken at its base and rocked forward off its hook, out; a fresh one from the belly rocks home under the well; X tapped
   says "no magazine button"; X held is the game's reload.
5. The Afghan flick: a fresh one swept hard into the seated one knocks it out; gently, it only touches.
6. Run dry: a fresh magazine home, then a slap on the bolt release on the LEFT, above the back of the magazine well (where the game's own left hand
   slaps it), chambers a round; or the knob on the right drawn back over the top or from below. Is the slap easy to find?
7. Left-handed; X held; A never jumps. With the Marines' arms (The Great Destroyer): points 1 to 6 again.

**The G36C (the street's police, from the barricade on):**

1. Picked up, in the hand at once; both hands where the game puts them (the left well forward under the fore-end).
2. Down its carry handle's irons at 20 to 30 m: single shots land where the dots point (its eye proven offline from the game's own zoomed view).
3. Firing: the kick (its own recorded); the casings to the right.
4. Its magazine by hand: taken under the well and rocked forward off its hook, out; a fresh one from the belly under the well hooks and rocks home by
   itself; X tapped says "no magazine button"; X held is the game's reload.
5. The Afghan flick: a fresh one swept hard into the seated one knocks it out; gently, it only touches.
6. Run dry: a fresh magazine home, then the folding handle on TOP, under the carry handle: taken by the grip or the trigger, it swings out to the
   gun's LEFT and draws back with the bolt carrier; let go past half, a round chambered. Does the swing feel right? (The real G36's bolt release in
   the trigger guard is not built: his call.)
7. Left-handed; X held; A never jumps. No Marines' level carries it.

**The P90 (the street's police and GIGN):**

1. Picked up, in the hand at once; the right on the grip, the left ahead of the thumbhole.
2. Its irons only if its kit has them (`NoOptics`: the runbook's pickup step says): single shots at 20 to 30 m land where the dots point; with an
   EoTech or an RX01 on it, the sight's own row (the EoTech's only, for now); with none drawn, this point is skipped and said so.
3. Firing: the kick (its own recorded); the casings DOWN out of the bottom behind the grip.
4. Its magazine by hand: either hand anywhere across its top lifts its rear and slides it back off, as the game's own reload does; a fresh one from
   the belly laid on behind its seat goes home by itself, slid forward and pressed down; X tapped says "no magazine button"; X held is the game's
   reload. Is the way natural, and the grab across the top?
5. Nothing knocks it off the top (no Afghan flick on a magazine along the top).
6. Run dry: a fresh magazine, then the cocking knobs (one each side, ahead of the thumbhole): each hand on its own side's knob, by the grip from above
   or the side or by the trigger (from below the trigger only: a grip there takes the front grip); drawn back 10 cm and let go: a round chambered.
7. Left-handed; X held; A never jumps. No Marines' level carries it.

**The SCAR-H (Guillotine) stays as it was:** its bullets' start at 420 m/s (the P90's speed too) is still dropped as on main; that missing 420 is a
separate fix for later, to be proven by a hit test in Guillotine.

## 9. Merge notes

- This branch starts on `lane-asval-1209` at 8e6d23f (its review's head: the AS Val's default in one place, `asvalrows::kOnByDefault`, and its hand
  from below refitted; rebased from e52147a at the review of 2026-12-09): merge it after that lane. skin.cpp's street lines sit beside the AS Val's
  reviewed ones (its flag, its reset, its read, its change line).
- **The review of 2026-12-09** (no table extended by it): each street gun's default in one constant, `kOnByDefault` (false), in its rows' header
  (f2000rows.h, sg553rows.h, mp7rows.h, g36crows.h, p90rows.h), used by its flag, its reset, its read and its change line in skin.cpp; each test's
  S1 pins those four (no bare value); the F2000's and the SG 553's holds from below refitted (`src/magposes/f2000_lever_under.h`,
  `sg553_lever_under.h`) and held by f2000test U1 and sg553test U1 through `tools/streetunder.h` (NEW: asvaltest A10's measure as a header; the two
  tests link `src/handpose.cpp`); sidehandles.h's F2000 text says its default (f2000test S2 pins it).
- The tables extended, each a block or a row of the F2000's own: kHeldKinds (the street block), the HeldMagBones row `kF2000Bones` (no new field),
  kHeldParts (three rows), kHeldEyes (none), kGuns and its assert chain (the street chain after the AS Val's), IsBulletSpeed (430, 390), the
  bullets' start's two writes (shotplace.h), kick.tsv and recoilguns.h, bulletspeedtest, casings, loose, gunprofile, shaperecipes, gunbodies,
  g_cuts, holdpic, gunbodyfit, sidehandles' text; magsound not extended for the F2000 (its STANAG is metal; the polymer line is the G36C's builder's).
- `lane-magbase-1209` owns `src/magposes.h` and `tools/magfit.cpp`: the F2000's tables are new files only (`src/magposes/f2000*.h`), included from
  `f2000rows.h`; once that lane lands they may move into magposes.h (and must then leave f2000rows.h).
- `lane-lefthand-1209`: leftliketest's `kShipped` gets the F2000's three finger tables (`kF2000Fingers`, `kF2000LeverFingers`,
  `kF2000LeverUnderFingers`) at the merge (stretchtest's has them already).
- `lane-scarhlever-1209` (handmag's LEVER block): the F2000 uses the existing lever fields only; handmag.h and handmag.cpp are untouched here.
- The SCAR-H stays exactly as on main; its missing 420 is a separate fix (section 1.4).
- **Builder 2's tables** (the SG 553 and the MP7), each a block or a row of its own after the F2000's: kHeldKinds (two rows), HeldMagBones (rows
  `kSg553Bones`, `kMp7Bones`; NEW fields `partRequired`, `altPartCount` to `altPartDepth` and `reloadDoc`, none on every other row),
  `IsAltMagDraw`, `IsMagPart` and `NoteMagDraws` (the MP7's draws; called from DrawHeldPart), HeldSeats (the alt draws on the regular one's
  bones), HeldMagGun (the `partRequired` guard; the refusal line names the row's `reloadDoc`), kHeldParts (the SG 553's three irons rows, the MP7's dots), kHeldEyes (the MP7's), kStreetGuns (two lines), kGuns and its chain
  (rows 22 and 23), the well-by-shape chain (the MP7's), casings, loose, gunprofile, magsound (its NEW polymer line), shaperecipes (two recipes,
  the MP7's stock a turned Rest), gunbodies, kick.tsv (lines 55 and 46) and recoilguns.h, gamesounds (the SG 553's alias, waves and three cuts),
  holdpic, gunbodyfit, CMake, selftest; the shared tests' rows (heldmagtest, learntest, leverfingerstest, magseattest, seatresttest,
  otherhandtest, profiletest, stretchtest, dimaarmstest, loosetest); f2000test S1's chain pin relaxed to its first link.
- `lane-lefthand-1209`: leftliketest's `kShipped` also gets the SG 553's three finger tables (`kSg553Fingers`, `kSg553LeverFingers`,
  `kSg553LeverUnderFingers`), fitted at width 1 with the fingers whole (stretchtest's has them already). The MP7 has none yet.
- `lane-magbase-1209`: the SG 553's tables are new files only (`src/magposes/sg553*.h`, included from `sg553rows.h`), as the F2000's.
- handmag.h and handmag.cpp untouched: the SG 553 uses the existing lever and release fields, the MP7 none in play.
- HeldKind is unchanged (its last fields `reloadUnfitted`, `standInReload` as scarhtest S3 pins them): the row's note went into HeldMagBones.
- **Builder 3's tables** (the G36C and the P90), each a block or a row of its own after the MP7's: kHeldKinds (two rows); HeldMagBones (rows
  `kG36cBones`, `kP90Bones`; NEW fields `leverAlso`, `leverAlsoDepth`, `leverFromRest`, `leverRest`, `leverAlsoRest`: -1, false and zeros on every
  other row, bit for bit as before); DrawHeldPart's lever block (the second bone drawn back with the lever, both from their rests, only on a row with
  those fields); kHeldParts (the G36C's dots row, the P90's six irons rows); kHeldEyes (two rows); kStreetGuns (two lines); kGuns and its chain (rows
  24 and 25, `shotplace::kP90Speed == p90rows::kSpeed` asserted); the nine word sites each and `KindOn`'s two cases; casings, loose, gunprofile (rows
  27 and 28), magsound's polymer line (`"g36c"`, `"p90"`), shaperecipes (two recipes), gunbodies (two bodies, the P90's two sights' points), kick.tsv
  (lines 54 and 47: recorded) and recoilguns.h; gamesounds (two aliases, two waves, four cuts each); holdpic, gunbodyfit, CMake (`g36ctest`,
  `p90test`), selftest's two lines; hands.cpp's `heldtest 1` (its scripted pull through the way's rows for a box whose way leaves upward: the P90's
  alone).
- The shared tests' rows: heldmagtest (two blocks; Claims against Update, seeds 25u and 26u), learntest, leverfingerstest (18 guns), magseattest
  ("eighteen"), seatresttest (its `wanted` now counts each gun's own draws: the rounds' draw, a second depth bone, a part), otherhandtest (two rigs;
  NEW `Rig::underByTrigger`, the P90's: its knobs from below are the trigger's, a grip there the front grip's, both checked), profiletest, stretchtest
  (both lists), dimaarmstest (their draws out of Dima's), loosetest (a sixth set; `n == 28`).
- `lane-lefthand-1209`: leftliketest's `kShipped` also gets `kG36cFingers`, `kG36cLeverFingers`, `kP90Fingers`, `kP90LeverFingers` at the merge
  (fitted at width 1 with the fingers whole; stretchtest's has them already).
- `lane-magbase-1209`: the G36C's and the P90's tables are new files only (`src/magposes/g36c*.h`, `p90*.h`, included from their rows' headers). The
  G36C's `kBase` is the bottom of its magazine's back, for the base grip.
- `lane-scarhlever-1209`: the G36C uses the existing lever fields (`leverSwing`, `leverPivot`) and HeldMagBones' new ones; handmag.h and handmag.cpp
  are untouched. No `openBack` on it.
- The SCAR-H stays exactly as on main: never 420 on IsBulletSpeed; shotplace.h's `TakeOf` takes 420 only while the P90's row is in hand. **The
  SCAR-H's missing 420 is a separate fix for later, proven by a hit test in Guillotine.**
- hands.cpp's change is inside weapon.txt `heldtest` (a scripted left hand, nobody in the headset): nothing a player's own hands do changes.

## 10. For the next builder

All five street guns are built on this branch; none has been run in the game. What is left, in order:

1. **The runbook in the game** (section 7): the L steps for the five (each with its word on: the defaults are off), the NoOptics steps unzoomed
   (the F2000's, the SG 553's, the P90's), the street pickups (which sight each soldier's gun carries), the films in both eyes. Nothing here has been
   seen in the headset. A gun whose steps pass (section 1.2's table) gets its `kOnByDefault` true, its one line in its header (its S1 pin holds the
   three sites to the constant, whichever its value).
2. **The F2000's zoomed eye:** `F2000_zoom2.txt` lies within 1.5 mm of its two marks (section 7, Z1). f2000test M3 to read it (g36ctest M3 is the
   template: the eye on the line at its own z, the same eye in the other bones through their rests), then its kHeldEyes row {18720, 0.120, 0.2871} and
   kEyeMeasured true (StreetRowsOneEach then wants the row), and its L step 1 without the "zoomed eye isn't measured" line.
3. **The SG 553's:** `SG553LB_zoom2.txt`'s eye lies 2.2 mm above its irons' line at the rear notch (1.4 at the front dot). Look at its irons' mesh
   against that eye (the rows' line is the notch's and the dot's middles) before anything goes in.
4. **The MP7's reload by hand and its kick:** Z2 and Z3, then section 4.9's list.
5. **Not built:** the G36C's held-open look and the real G36's bolt release (the owner's call); the 2 cm handle flick of its tactical reloads and the
   P90 knobs' 14 mm creep (cosmetic); the RX01 and the ACOG on held guns (comrades.md's list item 7); a foregrip's left hand on the GIGN's G36C and SG
   553.
6. **Not checked:** the EoTech on these guns; the P90's casings (9 mm brass for its 5.7x28, out of the bottom); a recording of each gun run dry and
   drawn again (seatresttest's `<G>_dry.bin`: SKIP for all five); the Marines' arms in play. `src/casings.cpp` (the mod's own casings, every gun's
   rows) is in no build target, on main as here: its rows are held by the tests' text checks alone, and in play the casings are the game's own.

The rules the rows keep:

- **Append, never insert**, after the P90's rows: kHeldKinds' street block, kGuns (a sixth street gun's row 26: its header's kSpreadRow the P90's + 1,
  an assert of its own numbers), the chain (its last line today `g36crows::kSpreadRow + 1 == p90rows::kSpreadRow && std::size(kGuns) ==
  p90rows::kSpreadRow + 1,` goes on with the new link and the size its), kStreetGuns, kHeldParts (after the P90's irons), gunprofile (after `{"p90",
  "P90"}`), casings, loose, shaperecipes, gunbodies, holdpic, gunbodyfit, gamesounds' g_cuts and alias, magsound's polymer line. The pins: f2000test
  S1 the chain's first link, sg553test S1 its first line, mp7test S1 the MP7's link, g36ctest S1 the G36C's, p90test S1 the P90's and the size at it
  (a row after it relaxes that pin to its link alone).
- **The nine word sites** for each gun (section 1.3), `KindOn`'s case, kStreetGuns' line; IsBulletSpeed never 420 (section 1.4).
- **Tests that count the rows** change with each gun: loosetest (`n == 28` today), magseattest ("eighteen"), leverfingerstest (18 guns), heldmagtest
  (a block each; Claims against Update: seed 27u next), learntest, otherhandtest (a rig; `underByTrigger` for a lever whose take from below is the
  trigger's alone), profiletest, stretchtest (both lists), seatresttest (its own draws counted), dimaarmstest (its draws).
- **HeldMagBones' fields:** `leverAlso` and `leverFromRest` (a second bone drawn back with the lever, both from their rests), `partRequired` and the
  `alt` draws (a magazine that is a socket), `reloadDoc` (a refused row's own note); a row whose reload isn't recorded stays `reloadUnfitted`
  (UnfittedRowsRefused: no guessed hand in play).
- **heldtest 1** (hands.cpp) draws a box whose way leaves upward through its way's rows (p90test B7); every other gun's scripted pull is 16 cm down. A
  magazine that comes off another way needs its own keys and a check like B7.
- **Fits** with builder 1's magfit variant (width 1, the fingers whole; section 2.6) on the `_gloves.bin` recordings; where the game's own hand sinks
  into the magazine (the G36C's), `gripfrom` a fitted grip of another gun's; `--rest` palettes for each dump first (each gun's test writes its own);
  leftliketest's kShipped gets every new finger table at the merge.
- On this lane's base, `m249acogtest` (a3: the M249's zoomed ACOG against the 11-05 dumps) and `m249test` (w4: the hand on the box against the pouch)
  already fail: before the rebase on e52147a, and at the review of 2026-12-09 on 8e6d23f too (its own two tests built from that commit and run on the
  worktree's `build\`: the same two checks, the same numbers); they fail the same here. asvaltest's 15 SKIPs are its own recordings, not in this
  worktree's `build\` (as on the base).
