# The AKS-74u's attachments on Uprising: its Kobra, its suppressor, its light (and the Kobra on every gun)

Built 2026-12-02, offline, from the Uprising run of the same morning (`build\handover\UPRISING_RUN_2026-12-02.md`, part 3: "The AKS-74u in the hands:
its suppressor, Kobra and light" and "The G3A3 with the RX01"; the morning's `build\bf3vr.log`), the game's own files (`build\gamemesh`,
`build\gamedata\AKS74u.txt`) and the run's mesh dumps (`build\survey\up1202`). **Nothing here has run in the game yet.** Code: `src\sightlines.h`,
`src\suppressors.h`, `src\kobrafov.h`, `src\scopemarks.h` (written by `tools\scopemarks.ps1`), `src\sightmodels.h` (written by `tools\sightmodels.ps1`),
`src\rx01.h`, `src\skin.cpp`, `src\hands.cpp`. Tests: `tools\aks74uattachtest.cpp` (new), `tools\g3a3sighttest.cpp`. The RX01 on the G3A3 is in
`docs\research\g3a3-sights.md` (R3). Settled after its reviews the same day (the last section).

The gun: Uprising's kit `UsHumanSpSoldier_SP_Earthquake2_Silenced`, given by the stab at the bazaar door: the AKS-74u (colour draw 17991/0) with a
suppressor, the Kobra on its side mount and a weapon light. It is the gun of the whole mission.

## In short

| What | weapon.txt | Default | What it changes |
|---|---|---|---|
| The Kobra's marks at the game's own projection (K1) | `kobrafov 15` puts the old size back | **on** | every gun's Kobra marks 17 % smaller (reach 0.0284 to 0.0236 of slope): the game draws them at 6.314 (FOV 18), the bake had 7.596 (FOV 15). `kobrafov 15` draws them as before, for K1's comparison film and as the way back should it fail (section 1) |
| The AKS-74u's Kobra on its own line | `kobraline 1` | off | the gun aims along the line the game's zoom looks through the Kobra (0.132 degrees above its z, not the irons' 0.42); the lens and its marks along it; the marks baked from that gun's own zoomed eye; recoil's eye at z 0.072. Off, its rounds land 4.5 mrad (23 cm at 50 m) higher against the reticle than in the game |
| The RX01's dot on the G3A3 | `rx01lens 1` | off | the G3A3's RX01 gets its lens and red dot (measured, R3); off, it's refused as before |
| The suppressor | `suppressor 1` | off | the AKS-74u's muzzle at the suppressor's front (z 0.8532, 14.3 cm on) for the smoke's place and moved region and the bullets' start; the tube in the gun's hull, its front face first (never the gun's box: the hands' near-the-gun zone stays as it is); let go of, it never rests on its back on the Kobra (rolled onto its side: the second session's drop lay so, section 3) |
| The weapon light | none | - | research and a plan only (section 4) |

Each word is read like `sightsline`: a line taken away is the default again at the next read; a change is logged (`Held gun: a Kobra ...`,
`Held gun: the RX01's lens ...`, `Held gun: a fitted suppressor ...`, `Held gun: the Kobra's marks ...`).

**A reflex sight's marks show in one eye only: the eye on its line.** The lens draws its marks by slope from each eye's own centre of projection
(`scopezoom.cpp`), as a real red dot is seen: only an eye within the glass's radius of the lens's axis (the Kobra's 12.5 mm, the RX01's 11.5 mm) sees
them. `build\guntools\aligneye.ps1` puts the RIGHT eye on the line; the left eye, 6.4 cm to its side, sees clear glass (`build\guntools\film_EoTech.png`,
the EoTech the owner approved on 2026-11-13: its reticle in the right eye only; `film_ACOG.png` the same for the ACOG). To look with the left eye too,
align it in turn: `aligneye.ps1 ... -EyeX -0.064`. Every "the marks in the glass" below means the eye on the line.

## 1. The Kobra's projection (the runbook's K1): on for every gun

- **Measured** (06:32:53, the AKS-74u zoomed by the right mouse button held, `glassdump 83`): `Glass 83_18_0: the view's projection 6.314: a FOV of
  18.00`. `scopemarks::kKobra` was baked with 7.596 (FOV 15), never read off its own draw: its marks stood 7.596 / 6.314 = 1.203 times, 20 %, too large
  on every gun.
- **Every campaign gun that carries a Kobra** (`docs\research\weapons-catalog.md`; `tools\recoil\unlocks.tsv`, the game's data): the AK-74M, RPK-74M,
  Saiga 12K, AKS-74u, KH2002, AN-94, AEK-971, the M1014's forced kit, the AS Val's Comrades-only one, F2000, SCAR-H, USAS-12, PDW-R, MP7, PP-2000 and
  Type 88: **ZoomRenderFov 18 on all 16**. Of the game's 40 Kobra unlocks two differ: the UMP-45's (19), which no level gives (Semper Fidelis' UMP-45s
  bare, Comrades' police bare, the GIGN's RX01 or EoTech), and the DAO-12's, which has no zoom modifier at all (its gun's own ZoomRenderFov rules: read
  it when the DAO-12 becomes a held gun). The world's side stays 2.747 (FOV 40, DefaultIronSights): the Kobra has no aiming controller of its own on
  those guns; the M1014's and the Saiga's name `aim_fastmove_ironsight`, whose zoom level isn't read here (both guns' irons zoomed to FOV 40 when they
  were measured): open, a `FOV: source` line zoomed through the Kobra on either settles it.
- **The change:** `tools\scopemarks.ps1`'s Kobra row `Weapon = 6.314`; the tool run against the project's own dumps (`build\mesh_*`, read only) wrote
  `src\scopemarks.h`, and `git diff` shows only `kKobraBright` and kKobra's reach (0.0284 to 0.0236) changed. `g3a3sighttest` g5 makes the bake again
  from its dump at 6.314 (4.7e-6 of slope at most) and g6 holds the 16 guns' data to 18.
- **Its eye:** the zoomed eye in the marks' bone 0 on the AKS-74u is (0.0001 0.0397 -0.4404) against the row's (0 0.0402 -0.4236), measured 2026-11-05
  on a gun of Rock and a Hard Place: across 0.1 and 0.5 mm, along 1.68 cm further (3.97 %). **Judged: the generic row stays as it is.** The eye's
  distance is the gun's (each gun has its own zoom pose and its own socket for the marks: on the AKS-74u they sit 20.0 cm ahead of the Kobra), so the
  4 % is the AKS-74u's own, not an error of the row; it is under the runbook's 4 % line; and the AKS-74u's own numbers go into its own row (section 2),
  where its marks are baked from them exactly. Other guns keep the 2026-11-05 eye until each is measured (a `glassdump` zoomed through its Kobra).
- **Open:** the game has two Kobra reticles. The AKS-74u, G3A3, M416 and M240 blueprints name `kobra_reticule_1p_mesh` (the very bytes of
  `build\mesh_18_0_*`, which the bake uses); the M249's names `kobra_reticule_small_1p_mesh`, whose bars reach 3.4 mm against 4.3 mm. The blueprints of
  the other Kobra guns aren't in `build\gamedata`: a held gun whose socket names the small one would show the big one's marks, about 29 % too large.
  Check each gun's socket (its `Asset1pzoom`) when it gets a measured line.
- **The way back, `kobrafov 15`** (`src\kobrafov.h`): the marks as baked before, made again from today's times 7.596 / 6.314 (the bake is linear in
  that number), within 1.2e-5 of slope of the old file's (aks74uattachtest a11); any other number or no line: the game's 6.314. A gun on its measured
  line (`kobraline 1`) keeps that line's own marks either way. K1 is the only default this branch changes, and no film has shown it yet: the word keeps
  the old size one line away until one has.

### What the game session must prove for K1 (the size, before the owner plays a Kobra)

The size to expect (the lens draws each mark at its slope from the lens's axis; at the picture's middle a slope s is s times the log's `Render FOV ...
at P pixels per unit of tangent`, 906.2 on the owner's PC, in a burst picture at the window's 2400 pixels an eye):

| | each bar's outer end from the axis | the bars end to end | the post's lower end under the axis |
|---|---|---|---|
| default (FOV 18, 6.314) | 0.0236 of slope, 1.35 degrees, 21.4 px | 0.0471, 2.70 degrees, 42.6 px | 0.0201, 1.15 degrees, 18.2 px |
| `kobrafov 15` (as before) | 0.0284 of slope, 1.63 degrees, 25.7 px | 0.0566, 3.24 degrees, 51.3 px | 0.0242, 1.38 degrees, 21.9 px |

(The generic marks sit on the axis the same way at either size: the bars' lower edge on it, the bars 2.5 mrad tall above it (2.9 with `kobrafov 15`),
the post from 2.4 mrad under it (2.8) down.)

1. The AKS-74u with its Kobra in hand (Uprising from the stab on), nobody in the headset, `kobraline 0` (the default: the generic marks), the right eye on
   the Kobra's lens axis: `build\guntools\aligneye.ps1 -Y 0.1094 -Z 0.127` (without `kobraline` the axis runs along the gun's z through the glass's
   middle, (0 0.1094 0.3770) on the frame). Two bursts (`burstnow`) from the same pose: first with `kobrafov 15`, then with the line taken out (the log
   says `Held gun: the Kobra's marks ...` each time).
2. In the right eye: the bars end to end 42.6 px (40 to 45) by default and 51.3 px (49 to 54) with `kobrafov 15`, the ratio 0.83 (0.81 to 0.85); the
   bars square across; the left eye clear glass. Off by more: stop, write `kobrafov 15` into the hand-over weapon.txt (the old size), say so.
3. When a finished level's Kobra gun is next in hand (Semper Fidelis' forced-kit M1014, or a Kobra AN-94 dropped on Rock and a Hard Place), the same
   two bursts on it: the same sizes (its marks are the same generic row; only the eye on its line differs by the gun).
4. The never-break list, 72 frames a second (the old marks' map is made once, at the first `kobrafov 15`: a stall then is the lead in the last
   section, not a fault of the marks).

## 2. The AKS-74u's Kobra on its own line: `kobraline 1`

### What was measured (the run, 06:32:24 to 06:32:58, zoomed, FOV source 40.0)

- `Held gun: 17991: the view on its frame: eye (0.000 0.109 0.072)` in all 11 seconds logged; the forward swung with the game's sway from (-0.0019
  0.0013 1) to (0.0019 0.0034 1), a period of about 12 s; **its mean (0.00022 0.00231 1)**: the line **0.132 degrees above the frame's z**, 0.013
  degrees to the side (nothing: the sway's middle). Glassdump's one sample (0.0009 0.0023 1) is one second of it.
- The line is 9.1 cm above the bore (y 0.018) at the eye and 3.2 cm above the irons' line at the bare muzzle (y 0.1105 against 0.0783). The zoomed eye is
  at z 0.072, 5.5 cm further back (toward the stock: z grows to the muzzle) than the irons' (0.127).
- The marks (`kobra_reticule_1p_mesh` 18/0, on the socket 1C687093 at (0 0.0689 0.5128) on Wep_Root, 20.0 cm ahead of the Kobra's own (0 0.0689 0.3130);
  measured within 0.5 mm): `Glass 18/0: the view in its bone 0: eye (0.0001 0.0397 -0.4404), forward (0.0009 0.0023 1.0000)` (the marks' bone has the
  frame's axes: the same forward); projection 6.314; colour `c0: 1 0 0`.

### What `kobraline 1` does (src/sightlines.h, skin.cpp)

With the Kobra drawn on the AKS-74u in a hand (its body 6492/210 seen within 2 frames, `g_glassSeen`):

- **The aim:** the held gun's up (`HeldUp`) is the line's, -0.132, instead of the irons' -0.42, in every place that takes it: the hands (`HeldNow`,
  `LauncherUp`: the gun is raised by it so the line looks along the aim, as for every row), the bullets' start (through the Kobra's glass along that
  line: at the bare muzzle 0.28 mm from the measured line), recoil's sights at the eye. The gun turns 0.29 degrees in the hand against today's.
- **Recoil's eye:** the game's zoomed eye on the line, z 0.072 (`SightNow::eyeZ`), not the irons' 0.127.
- **The lens:** along that line (its fall -0.00231 per metre), with the marks' middle on it (aks74uattachtest a4: 0.0000 mrad off the bullets' line).
- **The marks:** baked at compile time from the AKS-74u's own zoomed view (`sightlines::kBaked`, `rx01::BakedAlong` along the mean forward, 6.314 over
  2.747), not the generic row's. Their size the game's on this gun: reach 0.0226 of slope, 4.1 % under the generic 0.0236 (the eye's 0.4404 m against
  0.4236). Their height the game's own: its line passes **0.35 mrad over the bars' top** (the bars from 2.74 to 0.35 mrad under it, the post's tip 4.97
  mrad under); the generic row puts its line on the bars' foot. Across: the eye moved onto the marks' middle (the same decision as the RX01's on the
  G3A3, g3a3-sights.md): the measured eye's line crosses the marks 0.19 mm off their middle, 0.95 mrad; centred, the bars sit square on the line.
- **Without the word** (the default): the gun's own row, as before: the rounds fly along the irons' line (0.42 degrees above z, 7.3 mrad) through the
  Kobra's glass, the lens and its marks along the gun's z, the generic marks' bars from 0.05 mrad under that line to 2.44 over it. The rounds land
  4.9 mrad over the bars' top where the game's land 0.35 mrad over it: **4.5 mrad (23 cm at 50 m) higher against the reticle than in the game**.

### What the game session must prove before `kobraline` goes on

Nobody in the headset, the AKS-74u with its Kobra in hand (Uprising from the stab on; the save `build\saves\up_SaveAfterSneak_2026-12-02` is the door's,
before the stab):

1. weapon.txt `kobraline 1`; the log says `Held gun: a Kobra on a gun with its line measured ...` once, and with `heldlog 1` zoomed nothing else
   changes (the game's own zoom is untouched).
2. Stills (burstnow) with the RIGHT eye on the lens's axis: `build\guntools\aligneye.ps1 -Y 0.1087 -Z 0.072` (with `kobraline 1` the axis runs through
   the glass's middle, (0 0.1094 0.3770) on the frame, rising 0.00231 a metre toward the muzzle: 0.1087 at the eye's z; the game's own eye, 0.109, is
   0.3 mm over it, 1 mrad). In the right eye: the red bars and post in the glass, square across, about 4 % smaller than with `kobraline 0` (the bars
   end to end about 41 px against 42.6 at 906.2 pixels per unit of tangent: section 1's table); the bars' TOP at the glass's middle (the line 0.35 mrad,
   0.3 px, over it). With `kobraline 0`, the eye on that axis instead (section 1's step 1, `-Y 0.1094`), the bars' LOWER edge is at the glass's middle:
   against the glass's middle the bars are some 2.7 mrad (2.5 px) lower with the word than without. The left eye: clear glass. (Each still with the eye
   on its own case's axis: from one pose for both, the eye 0.7 mm off one of them, the glass's middle moves 2.3 mrad against the marks.)
3. Rounds by `filmtrigger 0.1 1 3`, the stand-in's look 45 degrees down or more (never toward the squad): in the right eye the hits at the bars' top
   (the bullets fly the lens's axis; the eye on it sees no parallax); the left eye sees the hits, no marks. The real test is the owner's at range:
   rounds at a wall 50 m out, once with `kobraline 0` (expected about 25 cm over the bars' top: 23 cm over where the game puts them) and once with
   `kobraline 1` (on the bars' top).
4. The never-break list, 72 frames a second.

## 3. The suppressor: `suppressor 1`

### What the game does (its files and the run)

- **One mesh for every rifle:** `weapons/accessories/soundsupressor/sound_supressor_1p_mesh`, a draw of its own, 282 indices from 0, rigid on its own
  bone 0, its depth pass 282/282: a tube 1.98 cm in radius from z 0 to 0.1962 in its bone (84 vertices; the run's dump `mesh_282_0_*`).
- **On the AKS-74u** (`Weapons/AKS74u/AKS74u`): the socket A2C27F50 on Wep_Root at (0 0.0182003 0.6532460), unturned; its silencer unlock's firing effect
  (979A597C) starts `FX_Muzz_Generic_Silencer_1P` at **(0 0.0182003 0.8532460)**, 14.3 cm past the bare gun's muzzle (0 0.018 0.710, the row's), and its
  shot modifier makes the bullet 290 m/s (440 bare). The tube's front face is at 0.8494, 3.8 mm short of the effect's start. Measured in the game (unzoomed,
  the frame's line prints millimetres): bone 0 at (-0.0025 0.0175 0.6532), within 2.5 mm of the socket; its front face 0.8495.
- **Smoke, no flash** (`flashscan`, 06:36:36): no flash batch at all; the smoke's quads from +172 ms at z 0.98 to 1.11 on the frame, 0.13-0.26 m past
  the tube's front; a small puff at the port (z 0.43-0.45). The mod moved them all (`140 batches of the flash's quads moved, 0 not`) with the bare
  muzzle's region (0.6 m behind to 2.2 m past 0.710, starting at 1 m past and growing in 0.6 s): **the smoke was already right**. The move is the gun's
  rigid delta, so a quad keeps its place on the gun: what `suppressor 1` changes for the smoke is only the region's far end (14.3 cm further out).

### What `suppressor 1` does (src/suppressors.h, skin.cpp)

With the suppressor's draw (282/0 from base 0) drawn on a held gun that has a row (the AKS-74u today), within 2 frames, forgotten at a change of gun:

- **The flash and smoke** (`GameGunMuzzle`, which the effects' move and `flashscan` read): the muzzle at the suppressor's front, (0 0.0182 0.8532) on
  the frame, the game's own place for its suppressed effect.
- **The bullets' start and recoil's line** (`HeldSightsAtMuzzle`, `suppressors::SightsAt`): the sights' line carried on to z 0.8532 (the irons' at y
  0.07935 there; with the Kobra's line, through its glass along it). The bullets start 14.3 cm further out, where the game's suppressed muzzle is.
- **The gun's hull, not its box** (`AttachmentsOnGun` hands the row over, `hands.cpp` makes the hull by `suppressors::HullWith`): the hull a gun let go
  of lies and bounces on (loose's contact points, 22 at most) takes the tube's front face's four corners (x and y within 1.98 cm of its axis, z 0.8494)
  first, then the sight's points, then the tube's back face (z 0.6532) while there's room; the gun's own points inside the tube (its muzzle end: the
  AKS-74u's "front end" and one "gap" point at z 0.709-0.710) are left out, the tube's corners round them. With the Kobra on: the gun's 10 + the front
  face's 4 + the Kobra's 8 = 22, and the hull still reaches every way as far as the gun's own points, the Kobra's and the whole tube's (aks74uattachtest
  a8, 4000 ways: 0.00 mm short). As first built (the tube's eight corners after the Kobra's eight, all through `bodyfit::WithExtra`) the cap left only
  two back corners in, the hull's front at the bare muzzle's 0.71, 14 cm short of the tube's front: the review of 2026-12-02.
- **The gun's box stays the gun's with its sights**: the box the hands measure "near the gun" by (a use squeeze within 25 cm of it is a regrip, not
  the prompt's: `UseYields`, `UseClear`) and a pick-up's reach (25 cm) are not grown by the tube. Every point of the tube is within 14 cm of that box
  (its front face 13.94 cm past the bare front, its x and y inside the box's), so a hand on the suppressor is near the gun either way, and a squeeze at
  a prompt in front of the muzzle (the school gate, the van) is taken as it is today. Grown, the zone would have reached 14 cm further out in front of
  the gun (the review of 2026-12-02, its finding on `UseYields`).
- **Let go of, it never rests on its back on the Kobra** (`loose::Spec::tipBack`, given to the held gun's body only with a fitted tube:
  `hands.cpp`): a gun that comes to rest upside down on a base under 4 cm across (the Kobra's top, 3.1 cm) is rolled over onto its side, as one stood
  on its keel already was (`loose.cpp`'s `TipPropped`). The second session's drop lay on its Kobra with both ends in the air (below).
- **Not changed, and why:** the magnet and the holsters use no gun length (the holsters' places are the body's; the magnet pulls a dropped gun by its
  box, and a dropped gun is drawn without its attachments, pickups `parts` off); the glove's keep-out (`collide.cpp`) is the bare gun's distance field
  (`guns\aks74u.bin`): **a glove can still pass through the tube** (the left hand on the handguard is at z 0.52, the tube from 0.65; open, below).
- **Without the word** (the default): the bare muzzle's, as before.

### The drop in the second session of 2026-12-02: on its back, balanced on the Kobra

**Seen** (part 3 D, `suppressor 1`, freehands.txt `test 2`, the second throw at 10:49:20, at rest from 10:49:23 at (-140.86, 64.34, -102.80), 2.58 m
ahead; pictures `screenshots\s2_1202\s2_supp_drop2_p22_00_L/_R.png`): the session wrote "the tube whole above the floor"; its judges failed it
(suspected hover); its critic's disparity check put the receiver about 9 cm and both ends 18 to 24 cm over the floor. This lane's check of the same pair
(the floor's disparity by block matching beside the gun: 19.3 px at row 1160 to 28.9 px at row 1320, its slope and level giving the view pitched 22
degrees down and the eye 0.99 m over the floor; the gun's edges row by row): the tube's front about 11 cm up, the top of the gun's silhouette about
21 cm up, and no part of it out to a side.

**Why:** the gun was lying upside down on its Kobra. Seen from its muzzle, its light (on the gun's left, x +0.033) shows on the left of the tube,
which a gun right way up shows on the right; nothing sticks out to a side, as the magazine does when it lies on its side; the frame's origin 4 cm
over the soldier's floor (64.34 against 64.3) is where it sits on its back tilted on the Kobra's four top points (4.7 cm, worked out from the hull).
Its hull (22 points: the gun's 10, the tube's front face's 4, the Kobra's 8) let it rest there: the Kobra's four top points are a base 3.1 cm
across and 12.5 cm long, and the gun's middle (z 0.364) lies over it (the Kobra's top from z 0.254 to 0.382), so it balanced with the receiver 9 to
10 cm up, the tube's front or the butt up to 18 cm, the magazine pointing up. `loose.cpp`'s `TipPropped` rolled a gun over only when it came to rest
with its top up on a narrow base (the keel's rule, the M1014's 3.4 cm), never on its back. A real one on its back on a 3 cm sight goes over at a
breath. The suppressor isn't the cause: the hull with the tube or without it rests so as often (`loosetest` b1: let go of upside down 200 ways,
25 of 200 at rest on the Kobra with the suppressor, 25 with the Kobra alone, `suppressor 0`'s hull; in a scratch run of the same kind of drops the
gun with no sight on it, with the tube or without, never did), and the tube's corners were where they should be (on its back the tube's top
corners, y 0.038, are clear of the floor or touch it, never under it).

**Fixed behind `suppressor 1`** (as asked): `loose::Spec::tipBack`, set on the held gun's body only with the fitted tube (`hands.cpp`:
`g_attachedBody.tipBack = tube != nullptr`); `TipPropped` then also rolls a gun at rest on its back on a base under 4 cm across, toward the side it
leans to (on its back a positive turn about its length lowers its +x side). `loosetest` b1: with it, 0 of the 200 rest on their backs, all at rest
within 6 s, never a hull point 2 mm into the floor; b2: thrown 200 ways (as g2), every throw that didn't come to rest on its back without it rests
bit for bit where it did (1 of the 200 throws had come to rest on its back). `aks74uattachtest` a12: `hands.cpp` sets it only there. Without
the word (`suppressor 0`, the default) nothing changes: **the AKS-74u with its Kobra can still come to rest on its back on the Kobra** (b1: 25 of
200 let go of upside down with `suppressor 0`'s hull): a defect of main today, rare in play (a gun must land on its back), for the main session to
decide (the same rule for every gun once a session has seen it work: its own word, or on by default).

### Other campaign guns with a suppressor

From the game's data (`unlocks.tsv` has 35 silencer unlocks on 34 guns; the levels' kits give one to these): the **AKS-74u** (Uprising's kit, its row),
the **MP7** (Night Shift's kit: the public dump's socket z 0.5217, its suppressed muzzle effect at (0 -0.0003 0.7214) against the bare 0.5214), the
**M40A5** (Night Shift's night scope unlock: its suppressed muzzle effect at (0 0.0427 1.3335) against the bare 1.0835; its socket not read) and the
**AS Val** (built in: its bare muzzle is the suppressor's, 0.721 m in the catalog). None of the three is a held gun yet: each gets its row in
`suppressors::kFitted` (its body's index count from its own survey, its socket, its suppressed muzzle) with its held row, and a check of its hull with
its tube and its sight as a8 makes the AKS-74u's (the tube's front face and the sight's points in, the hull nothing short any way; where the 22
points run out on another gun, that check shows what is lost). A friendly's (Campo's Mk11) is never in the player's hands.

### What the game session must prove before `suppressor` goes on

1. weapon.txt `suppressor 1`; the log says `Held gun: a fitted suppressor moves its gun's muzzle ...`.
2. `flashscan` and `flashburst 10` on rounds by `filmtrigger 0.1 1 1` (the look 45 degrees down or more): every smoke batch still moved
   (`... moved, 0 not`), the smoke in the pictures from the suppressor's front, as with `suppressor 0`.
3. `riflelog 1`: `Held gun: its bullets start at (...)` 14 cm further along the gun than with `suppressor 0`; hits where the sights point.
4. The gun let go of on the ground (the free hands' drop film): it lies on its suppressor too, not through it, also landing muzzle first or leaning on
   a wall. A `Free hands: the AKS-74u in hand: ... (22 hull points, 12 of them its attachments')` line, where one is written with both seen on it (the
   Kobra's 8, the tube's front face's 4): it comes only at a gun change, so switch to the knife and back (the game's keys 6 and 1, scan codes 0x07
   and 0x02, as the session's `kswitch.ps1` pressed them) once `suppressor 1` is read. **On its back** (the second session's drop, above): with
   nobody in the headset, `suppressor 1`, the soldier on a flat floor in light, freehands.txt `test 2` (its throws: the session's two landed 1.2 and
   2.6 m ahead). **Leave `test 2` running through every throw:** writing `off` takes a lying gun back into the right hand at once (the second
   session's log, 10:50:13.853: "Free hands: off (freehands.txt)", then "the AKS-74u back in the right hand", and no `Loose:` line after it), so
   a burst after `off` films the gun in the hand. Each `test 2` round is 50 s: the right hand lets go about 1 s in ("the right hand let go of the
   AKS-74u's pistol grip: it falls (loose #N)"), the gun is at rest about 3 s later (the `Loose:` line once a second ends in "lying"), and the
   right hand picks it up about 44 s after the throw ("the right hand picked the AKS-74u up"). After each throw's first `Loose: ... lying` line,
   add `burstnow 2 36` to `build\weapon.txt` (its other lines, `suppressor 1` among them, kept as they are: two pictures half a second apart, while
   it lies), and take it out at the next write (each read with the line in it films again). Five rounds (about 4 min 10 s), then `off` (or
   freehands.txt removed) at the end. Pass: every throw (at least five) comes to rest
   (`Loose: ... lying`) with no part of it more than 5 cm over the floor in a
   disparity check of both eyes (the critic's way: the floor's and the gun's disparity at the same rows; the receiver and both ends within 2 px of the
   floor's at 2.5 m), lying on a side (seen from its muzzle: the magazine out to a side, the light up or down, never on the left of the tube with
   nothing out to a side). The same throws with `suppressor 0` may still leave it on its back on the Kobra (main's defect, above): write down how
   many, it isn't this word's to fix. A landing against a wall and muzzle first as before.
5. A use by grip with the suppressed AKS-74u held in the other hand and pointed at the prompt (the school gate, `usetest` or the owner's way): taken
   as with `suppressor 0` (the box isn't grown: the `Use grips:` lines say no "within 25 cm of the gun in hand" that `suppressor 0` doesn't).
6. The never-break list, 72 frames a second.

## 4. The weapon light (research only; nothing built)

### What it is

- The game's own light on the AKS-74u is an entity, not a draw: the socket 3A452D22 on Wep_Root at **(0.0332 0.0391 0.6568)**, unturned, carries
  `Weapons/Accessories/Flashlight/Flashlight_1p`, a SpotLightEntityData (995E49EE): a frustum shape 20 degrees wide (aspect 1, outer cone 32.4 degrees),
  30 m of radius, intensity 20, colour (0.789 0.708 0.582), a projected texture (`FlashLightProjection_01`), specular on, **shadows on at Ultra only**,
  turned to shine along the gun's z. The socket is the lens the run measured (its middle about (0.031 0.037), z 0.654-0.657), 3.3 mm off
  (aks74uattachtest a10).
- Its draws are already the held gun's: the body 2058/0, its lens 144/2058, the glow cone 120/0 (43 cm from the lens forward) and its rail 714/0 are
  drawn on the gun in the hand.
- **The run:** the lit patch on a wall 15 m off moved with the gun turned 20 degrees by hand (`standin 1 0 20`, `0 -20`): the beam follows the aim,
  which follows the held gun. Its origin is the game's own gun at the view, not the lens in the hand: held low or far out, the beam starts 30-50 cm from
  the lens the player sees. At 15 m that is 1-2 degrees; on a wall 2 m off, the patch sits up to half a metre from where the gun points.

### Why it stays at the game's gun

The mod moves the gun's draws (each draw's bone palette, at draw time) to the hand; it never moves the game's own first-person skeleton on the CPU. The
light entity's world place comes from that skeleton's socket, so it stays where the game holds its gun.

### Ways to move it, weighed

- **A. Its transform on the CPU (recommended).** Each frame, write the light's world transform (the entity's, or the copy the renderer takes of it) as
  the gun's move times its own: the same rigid move the flash's quads get (`skin::GunDeltaWorld`, the game's gun to the drawn one). Lighting and its
  shadow map both come from that transform, so they stay together. **AMD-safe only if the copy is one on the game's own heap**, never a buffer the game
  maps for the graphics card: steps 1 and 4 below check it (on AMD with Smart Access Memory such memory reads uncached: version 0.1.3's FOV scan took
  1.8 s a frame there). Cost: a few writes a frame.
- **B. The light's draw on the GPU.** Rewrite the deferred light pass's constants for it (its place and direction). Needs that pass's layout; its shadow
  map would still be drawn from the game's gun (shadows out of step with the light); on AMD only through the mod's own shadow copies of uploads, never
  a read of the game's mapped buffer. Not recommended.
- **C. The game's own gun moved to the hand.** Everything would follow (light, effects, shells), but it changes the game's aim and animation for every
  gun: far too broad for this.

### The plan for A (each step its own change, with its review)

1. **Find it** (nobody in the headset, the AKS-74u in hand with its light on; read only): a search of the client's memory once a second for 10 s for
   3x4 and 4x4 float matrices whose place is the game's lens in the world (the game's gun body (`GameGunBody`) times (0.0332 0.0391 0.6568), plus the arms'
   origin) within 1 mm and whose z axis is the gun's z (or minus it): each address, the vtable of the object it's in, whether it changes every frame.
   The SpotLightEntity's own data pointer is 995E49EE's instance; its colour (0.789 0.708 0.582) and radius 30 sit next to its copy in a render list.
   **Never read memory the game maps for the graphics card** (every player's AMD card included): the search skips every page whose protection has
   PAGE_GUARD, PAGE_NOCACHE or PAGE_WRITECOMBINE (`fpbatchrules::ReadableProtect`'s rule, as the name search does), and drops any candidate inside a
   buffer the Map hook (`skin.cpp`'s `Map`) handed the game that frame (its pData for its ByteWidth: on the owner's NVIDIA card a mapped upload isn't
   flagged write-combined, so the page test alone would let one through). A copy found only there is the renderer's per-frame light data: then option
   B's route (the mod's own shadow copy of that upload, `UploadCopyOn`/`ShadowBegin`), never a direct read or write of the mapped memory.
2. **Which copy lights the world:** a weapon.txt test word writes one candidate 1 m up for 20 frames; a burst of pictures shows whether the lit patch
   jumps. The one that moves it (and its shadow, at Ultra) is the one.
3. **When:** the game rewrites it each frame from the socket; the write must land after that and before the render thread takes its frame's lights (the
   client thread's hook the look writes use, or the render thread's frame start). Found by the probe's timing (a frame where the old place shows: a
   flicker in a 16-frame burst).
4. **Build** behind weapon.txt `lightmove 1`, off by default, an address used only while it still holds what it held (re-checked each frame, as the
   bullets' start places are), its own log line, the move frozen when the gun isn't the mod's. The address is re-checked against step 1's two rules
   when it's found and whenever its page could change (a level load): never a page of those three protections, never inside a mapped buffer; else
   `lightmove` stops with a log line saying why.
5. **Films:** a wall 2 m off, the gun held 40 cm under the eye: the patch's middle 40 cm lower than with `lightmove 0`; held at the eye: no change; the
   gun turned 20 degrees off the head: the patch with it, as now; 16 frames in a row with no flicker; 72 frames a second; Ultra's shadow from the lens.

The same move would serve every gun's light the campaign gives (Night Shift's MP7, Kaffarov's AEK-971 and Saiga, the enemies' drops) and the laser's dot
and beam (their own entity on their own socket, the catalog's "the dot and beam from the drawn gun").

## The reviews of 2026-12-02, settled

Eight findings, each judged by reading the code; all eight real, all eight fixed:

1. **The tube's front never reached a dropped gun's hull with the Kobra on** (medium). The hull is capped at 22 points (`bodyfit::kMostHull`, loose's
   `kPoints`); the AKS-74u's own 12 and the Kobra's 8 came first, so only the tube's two back-bottom corners fit and the hull's front stayed at the bare
   muzzle's 0.71, 14 cm short (aks74uattachtest a8 shows it: 142.6 mm). Fixed: `suppressors::HullWith` (section 3).
2. **The runbooks expected a reflex sight's marks in both eyes** (medium): only the eye on the line sees them (the note under "In short"). Fixed here
   (section 2's steps 2 and 3) and in `g3a3-sights.md` (R5's RX01 and ACOG steps, the K1 step).
3. **The RX01's runbook put the eye 2.2 mm under its line** (medium): `-Y 0.1311` is the glass's height; the line falls 0.48 degrees toward the muzzle,
   0.1333 at the eye's z 0.158, where the dot would have shown its own size off the glass's middle. Fixed (R5: -Y is the line's height at the eye's z,
   with the rule). The same check on the Kobra's step: `-Y 0.109` is the game's eye, 0.3 mm (1 mrad) over the lens's axis: now `-Y 0.1087`.
4. **`suppressor 1` grew the gun's box 14 cm forward**, and with it the zone where a use squeeze counts as a regrip (low). Fixed in the code: the tube is
   in the hull, never the box (section 3); the session's list has a use prompt with the suppressed gun pointed at it (step 5).
5. **K1 changed every Kobra by default with no film and no size to film against** (low). The default stays the game's measured 6.314 (a number read
   off the game's own draw, where 7.596 was carried over from the ACOG); weapon.txt `kobrafov 15` puts the old size back at once, and section 1 lists
   the film with the sizes to expect, in pixels.
6. **R1 said only the owner could take an RX01 G3A3** (low): the run took one headless. Fixed: `g3a3-sights.md` R1 describes the way (the save, the
   re-roll, the fight, the pick-up's log lines). Open: its scripts are only in the session's scratchpad (`up1202`): to be copied into `build\guntools`.
7. **The light plan called itself AMD-safe without a step that keeps mapped memory out** (low). Fixed: steps 1 and 4 skip guard, uncached and
   write-combined pages and any buffer the Map hook handed the game; a copy found only there goes option B's way (section 4).
8. **"5.5 cm further forward"** was further back (z grows to the muzzle; low). Fixed in `src\sightlines.h` and section 2.

The pump3 lane's review (2026-12-02, after the second session), one finding here: **section 3's step 4 wrote `off` before its burst** (medium), and
`off` in freehands.txt takes a lying gun back into the right hand at once (the session's log, 10:50:13.853), so no throw could be filmed lying and
the step's pass could never be met. Fixed: the bursts are taken after each throw's first `Loose: ... lying` line while `test 2` runs, `off` only at
the end (the order the session itself used: its burst at 10:49:35, `off` at 10:50:13).

## Tests

- `build\aks74uattachtest.exe [<build folder> [<src folder>]]`: **24 checks, 0 failed, 0 skipped** with the project's `build` (its `gamemesh`,
  `gamedata` and `survey\up1202`) and this branch's `src` (after the reviews: a8's hull with the Kobra, a9's hull and box lines, a11's way back; 20
  before them); without the data a2, a6 (two) and a10 skip. It reads `src\skin.cpp` and `src\hands.cpp`: run it from the project's folder and from a
  worktree's for its own sources. Its source checks (a5, the two of a9, a11's second) skip in sources without its headers (`src\sightlines.h`,
  `src\suppressors.h`, `src\kobrafov.h`): main's before this branch's merge, read from the project's folder (there: 20 checks, 0 failed, 3 skipped).
- a12 (2026-12-02, after the second session): `hands.cpp` gives the held gun's body `loose::Spec::tipBack` only with the fitted tube; it skips in a
  tree without `Spec::tipBack` (main's before this lane's merge, read from the project's folder). `build\loosetest.exe` b1 and b2: the suppressed
  AKS-74u with its Kobra let go of upside down never rests on its back with `tipBack` (25 of 200 did without it, and with the Kobra alone), and
  thrown every which way rests bit for bit as before wherever it didn't come to rest on its back.
- `build\g3a3sighttest.exe`: **46 checks, 0 failed, 0 skipped** (K1's bake at 6.314, g6 the 16 guns' data, R3's numbers, the decision, the lens's word).
- The 368 ms frame the run saw as the AKS-74u came into the hands (`worst 368.09`, the second its shape loaded and the Kobra's marks were first drawn):
  a lead, not looked into further here: `scopezoom.cpp`'s `DrawMap` compiles three shaders (`D3DCompile`) each time a sight's marks are first drawn, on
  the render thread. `kobraline 1` draws the AKS-74u's own marks instead of the generic Kobra's, one map either way.
