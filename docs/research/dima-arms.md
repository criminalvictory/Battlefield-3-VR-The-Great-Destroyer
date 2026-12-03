# Dima's arms: the player's own hands as Dima (Comrades, Kaffarov's start)

2026-12-03, lane-dima-1203. Read from the game's own files only; **nothing here has been run in the game yet** (section 7 is the check).
Code: `src/dimaarms.h` (the tables and the pure parts), `src/skin.cpp` (`DrawDimaArms`, the capture in `DrawWithPalette`, the word),
`src/hands.cpp` (the machete as his knife for empty hands). Test: `tools/dimaarmstest.cpp`.

## 1. Why

The owner's order: every on-foot mission playable with the player's own tracked hands, "no matter what". On Comrades and on Kaffarov
from the plane to the pool the player is Dima, and the mod's arm tables (`skin.cpp`'s `kArmDraws`) knew only the Marines' gloves and
Blackburn's bare arms. So on those levels every arm draw went to the game: the game's own flat arm at the view, no gun in the player's
hands (docs/research/missions/comrades.md section 1, item 1; kaffarov.md item 1).

Now (weapon.txt `dimaarms`, **on by default**; `dimaarms 0` gives the game's own arms back) Dima's arms are drawn by the Marines' own
rows, so everything the mod does with the Marines' hands it does with his: free hands, the wrists and forearms solved from the hands
and never stretched, the game's hold on a held gun learned, the fitted hands on the guns, the magazine and handle by hand, the hands
folded away when a controller is lost, empty hands, the game's own arms in its scenes (each eye's), the grenade throw's hands.

## 2. Which mesh, which draws (how each was told)

| What | How it was told | Evidence |
| --- | --- | --- |
| Comrades draws `characters/arms/arms1p_ru/arms1p_rus_mesh` | Comrades' kit `SP_Dima_Sp_06` wears the visual unlock `RUS_UpperBody_01`, which links that mesh | `gamesounds --dump sp_dima` and `--dump upperbody` |
| Kaffarov (Dima's part) draws the same mesh | its three kits (`SP_Dima_Sp_10`, `_HALO`, `_Sniper`) wear `SP_RUS_Dima_Fullbody01`, which links the same mesh with its variation `arms1p_rus_dima` (textures only: the same sections) | `gamesounds --dump fullbody01` |
| A draw's key is a section of the mesh's first LOD (index count, first index, base vertex 0) | `gamesounds --mesh` on the Marines' `arms1p_bareglove03_mesh` gives every key `kArmDraws` has, found in the game in October (8529/0, 4506/8529, 2016/13035, 13755/15051, 21189/28806, 7617/49995), and on Blackburn's two meshes both of `barestate.h`'s states | the method gives the game's draws on both meshes measured in play |
| Dima's seven draws | the same tool on his mesh | `dimaarms.h` `kDraws` |
| No other draw has his keys | all 6309 MeshSets of the game read (every LOD): his keys are in his mesh alone | `dimaarmstest --meshsets <folder>` d10 |

His seven draws:

| Key | What | Palette (skeleton bones) |
| --- | --- | --- |
| 6759 from 0 | the chest's plastic (one bone, the spine) | 6 |
| 9684 from 6759 | the gloves: palms, the fingers' roots, wrists | 42: both hands but four fingertips, the forearms' 47-49 and 120-122 |
| 4890 from 16443 | the bare fingers | 29 |
| 6039 from 21333 | the legs | 17 |
| 3882 from 27372 | the sleeves, shoulder to wrist | 20 |
| 22194 from 31254 | the body's depth pass (the left arm and hand whole) | 53 |
| 9060 from 53448 | the hands' depth pass (the right arm and hand whole) | 38 |

The Marines' arms are split otherwise (gloves whole, bare forearms, short sleeves with the chest); his fingers are bare and his
sleeves reach the gloves.

## 3. One skeleton: the bones are what every Marines' map was matched by

Each section lists the first-person skeleton's bones its palette holds (the MeshSet's section, its list at +0x28; `gamesounds --mesh`
now writes it as dump.txt's last line, `skeleton <count> <bones>`). The Marines', Blackburn's and Dima's meshes number the skeleton alike:

- Every map the Marines' rows were given by matching vertices in October (`kGloveDepthLeft`, `kBodyDepthLeft`, `kForearmLeft`,
  `kForearmRight`, handpose.h's `kGloveDepthRight` and `kBodyDepthRight`) is the bone lists matched bone for bone, and every forearm map
  (`kGlovesForearm`, `kGloveDepthForearm`, `kBareForearm`, `kSleevesForearm`, `kBodyDepthForearm`) gives each bone the same part of the
  solved arm in every row: 216 entries, none different (dimaarmstest d3). Each row's '-' roles are exactly its entries no vertex uses (d8).
- In the game's recordings a bone's matrix is the same in every draw of a frame, and both eyes' alike (the gloves and their depth pass,
  1007 frames of `build\survey\s2_knife_allrec14.bin`, the two draws of each frame: bit for bit).
- His fingers lie where the Marines' gloved ones do in the bind space: each finger bone's vertices' weighted middle 2 to 11 mm from the
  Marines' (6 mm the median; his bare fingers a little thinner); the wrists' and forearms' bones weigh other strips of each glove (up to
  37 mm apart, which says nothing of the bones). So the hands fitted on the Marines' gloves fit his (d8).

## 4. How his draws are drawn

Each of his skeleton bones is drawn by **one** entry of **one** Marines' row (`dimaarms::SourceOf`), the same in every draw of his:

| His bones | Drawn by | Why |
| --- | --- | --- |
| the hand's 45 (with the left forearm's 47, 48, 49 and the right's 121, 122, as the gloves have them) | the gloves' row (13755/15051), the same entry | the hands, the game's hold, the fitted hands, the trigger finger |
| 120 (the right forearm's own bone), 77 and 150 (the elbows' helpers) | the bare forearms' row (2016/13035) | drawn with the hand when an arm isn't solved, as the left's 47 in the gloves |
| 44, 117 (collars), 45, 46, 118, 119 (upper arms) | the chest and sleeves' row (8529/0) | folded into the forearm when an arm isn't solved, as the Marines' sleeves |
| 80 (2 vertices on the left collar; a bone no Marines' mesh uses) | the left collar's entry | rides the collar |
| 6, 7, 9, 14-18, 21, 29-33, 36 (spine, hips, chest, legs) | the spine's entry ('c') | folded away as the Marines' body is |

A palette entry is the move from the bind space to where the bone is drawn, so a vertex drawn by another bone's entry goes rigidly where
that bone goes (bone 80 with the collar, the body's with the folded chest). Entries no vertex uses stay as the game sends them.

A draw of his (`DrawDimaArms`, with free hands on): its own bones are noted (`dimaarms::Cache`: this frame's, the same in every draw of
it); for each Marines' row it needs (`RowsOf`: the gloves' for the hands, the bare forearms' for 77, 120, 150, the chest and sleeves'
for the rest) a palette is made from his bones (`RowPalette`: this draw's own, the others as noted, this frame's, or the frame before's
for a bone not drawn yet this frame) and drawn **the Marines' own way** (`DrawLauncherRig`, else `DrawArms`) with its palette taken
instead of drawn (`t_capture`); the moved entries are put back in his draw's order (`FromRows`) and his draw is drawn so. A row not drawn
the mod's way (the hands off, no gun or knife or throw to place them by) leaves the whole draw to the game, as on the Marines' levels;
before every row's bones have been seen once the game draws it.

Only a row made of this frame's bones teaches the Marines' way anything (the game's hold judged, its offsets on the gun or the rig, the
game's right hand for the knife): one with a bone of the frame before is placed by what's known, nothing learned from it
(`t_noLearn`), so a bone of the frame before is never taken against this frame's gun. The gloves' row is noted as the gloves' draw is:
the arms the mod can draw at the controllers (empty hands' gate, `skin::MarineGlovesLately`), the game's own right hand (the knife's
pair), the arms drawn through the mod's grenade throw.

Every other level's draws are none of his (d6, d10), so nothing of the Marines' or Blackburn's levels changes: their draws take the
same path as before; the capture and `t_noLearn` are off for them; the one log count touched (`g_notJudged` in `KeepForLater`) only
skips the gloves' row kept twice in one view by two of his draws.

## 5. The machete, his knife

His melee weapon on both levels is the machete (`U_Machete` in every Dima kit). Empty hands came only with the knife up, so his hands
could never be his own with nothing in them. Now, while his arms are drawn (`skin::DimaArmsLately`, false with `dimaarms 0`), the machete counts as the knife
for empty hands (hands.cpp `EmptyHandsRead`): both gloves the player's own at their controllers, the arms solved, and the machete's
draws (3990/0 and its depth pass 3990/3990, **from its files, never seen drawn**) noted as the knife's and left out while the hands are
the player's (`MacheteOnDima`). It is never drawn **in** a hand: its hold on the game's palm isn't measured (knifehand.h refuses
unmeasured draws), which needs `knifehold` with the machete up (docs/research/knife.md's way). If its keys were wrong its draws would
never be noted, empty hands would never come on with it, and the game's own arm and machete would stay, as before.

## 6. What is not certain without the game

1. **That the game draws his sections with these keys** (base vertex 0). The method gives the right keys on the two meshes measured
   in play; his were never recorded. First line to look for: `Dima's arms: the last 10 s, N of his draws drawn by the Marines' rows`.
2. **The fitted hands on his bare fingers.** The Marines' fits slim the gloved fingers (handpose "slim" 0.88) and widen the palm; on
   bare fingertips that may look thin. Nothing changed for it: look at the both-eye pictures of the hands on the AKS-74u.
3. **The seams.** His sleeves end at his gloves' cuffs, the Marines' bare forearm doesn't exist on him: where the solved forearm
   meets the glove (47, 48, 49 and 120, 121, 122 drawn by the gloves' and the bare forearms' rows, as on the Marines) a gap or a crease
   may show at the wrist.
4. **Bones 80 and 9** (2 and 1 vertices): ridden on the collar and folded with the body. A small spike at the left shoulder would be them.
5. **The machete's draws** (above).
6. **The draws' order in a frame**: any order works (d7), and nothing is learned from a bone of the frame before.
7. **The cost**: up to 14 Marines' rows made per eye a frame (each a copy of the hands' targets and 60 bones): microseconds, never seen.
8. **Unused palette entries** (the draws' `Empty` lists): never noted nor taken into a row (d7b), so whatever the game leaves in
   them is never learned as a bone.
9. **Kaffarov's seats** (the helicopter): his body in a seat isn't folded per eye as the Marines' is in the Humvee's gunner seat
   (`SeatFoldDraw` knows the Marines' body draws only). Comrades has no seat.

## 7. The in-game check (nobody in the headset; `dimaarms` with no line)

Comrades from **REPLAY MISSIONS** (Comrades, its start), weapon.txt the hand-over lines with `forceheadless 1`, `standin 1 0 0`,
`viewlog 20`, `heldlog 1`.

1. **The ride** (the car through the tunnel): scripted, the game's arms and body, each eye's own as approved on 2026-11-01; no
   `Dima's arms` count while it runs (free hands asleep in a scene). Both-eye pictures of the dashboard and Dima's hands at it.
2. **The gate's wire cut** (Use at the gate): the game's own arms and machete through its 4.6 s, each eye's; the hands back the same
   frame it ends (the owner's rule of 2026-12-03).
3. **The parking deck** (play):
   - the log: `Dima's arms: the last 10 s, N of his draws drawn by the Marines' rows (your own hands), M as the game sent them` with N
     in the thousands, M near 0 while a held gun or empty hands are on; `Hands: the game's hold on its gun learned` once with the
     AKS-74u; no `Hands: ... learned` again while still.
   - **with the AS Val** (the gun in hand from the start): no held row yet, so the game's own gun and his arms as the game sends them
     (M high): expected till the AS Val has its row.
   - **with the AKS-74u** (key 2): the same, its PK-A's picture.
   - **empty, the machete up** (the knife key): `Empty hands: on: the knife up ...`, both hands at the controllers, no machete at the
     view; the knife key again or a gun's key: the gun back in the hands.
   - with the AKS-74u and empty: the shake file and the burst file (scar-h.md 11.1 step 3), `burstnow 4 9` twice; **pass** in every
     picture: the hands at the controllers' places and at the gun's own depth (`tools\disparity.ps1` on each pair: the right fist
     against the pistol grip, the left hand against the handguard, `-Range 300`, within 24 px; never 0 px), the wrists bending with the
     controllers, the sleeves whole to the shoulders, no spike at the left shoulder (bones 80, 9), no seam open at the wrists, no
     game arm left at the view, 72 frames a second in the quiet seconds.
4. **Both eyes, each of the three** (the left and the right picture of the same frame, `tools\disparity.ps1`): his hands empty (no
   gun, no machete), the machete up (the knife key), the AKS-74u. The same hands, sleeves and gun in both, at one depth.
5. `dimaarms 0` in weapon.txt: within a second `Dima's arms: the game's own on his levels, as before (weapon.txt dimaarms 0)` and the
   game's arms back; the machete up then: the game's own arm and machete, **no** `Empty hands: on: the knife up` line (it is the
   knife only while his arms are drawn); the line taken away: his own again.

Any failure: the pictures and lines go into this section, and `dimaarms 0` for players till fixed.

## 8. Tests (`tools/dimaarmstest.cpp`)

d1 the tables; d2 the Marines' rows' palettes against `kArmDraws`; d3 the skeleton as every map's match (216 entries); d4 one source a
bone that moves it; d5 the rows each draw needs; d6 no other draw taken (the 33 recordings of the gloved levels, the mod's other
tables); d7 a frame's rows made in any order, fresh or not, put back; d7b entries no vertex uses never noted nor taken; d8 the game's files (his mesh, the Marines', the fingers' bind
places; SKIP without `build\gamemesh\arms1p_rus_mesh` and `arms1p_bareglove03_mesh`: `gamesounds --mesh <name> --out
build\gamemesh\<name>`); d9 the wiring in src; d10 every MeshSet of the game (with `--meshsets`, the folder `gamesounds --ui _mesh`
writes).
