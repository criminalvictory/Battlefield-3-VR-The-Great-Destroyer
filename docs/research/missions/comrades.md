# Comrades (`SP_Paris`) for VR: survey, first checkpoint to the end

Read-only survey, 2026-11-19, against main `7e99b44`. Nothing was run in the game. Sources: the
public Venice-EBX dump (level files under `Levels/SP_Paris/`, the kit and the enemies' kits under
`Characters/Soldiers/Customizations/`), the mod's source (`src/skin.cpp` `kHeldKinds`,
`kHeldSights`, `kArmDraws`; `README.md`), `docs/research/weapons-catalog.md` (2.6) and the
campaign QTE survey of 2026-11-19. Tags: [data] read in the dump, [mod] read in the mod's code or
notes, [web] walkthroughs as the QTE survey quoted them, [inferred] my own reading, not checked.

You play **Dima** (GRU), with Vladimir and Kiril. The level is all on foot after one car ride:
no vehicle to drive, no mounted gun, no launcher, no ladder. After it the campaign loads
`SP_Tank` (Thunder Run, a tank mission that waits) [data: `Flow.txt:1840`].

## 1. What decides whether it is playable

1. **Dima's arms had no table in the mod** (built 2026-12-03, seen working 2026-12-09: below).
   The level draws `arms1p_rus_mesh`, not the Marines'
   gloves (`kArmDraws` knows the gloves 13755/15051, their depth pass, the bare forearms, the
   sleeves and the body: nothing Russian) [mod]. The README says so to players: "Where you play
   someone else (Dima in Comrades and Kaffarov ...), the arms and guns are still the game's own."
   No gun of this mission is in the player's own hands until that table exists. It was never
   looked at on foot: the only headset time in this level was the opening drive (2026-11-01).
   **2026-12-03:** his seven draws are drawn by the Marines' rows, `dimaarms` on by default
   ([dima-arms.md](../dima-arms.md)). **2026-12-09, seen working in the game** (Comrades' parking
   deck, the main session, nobody in the headset): with the AKS-74u in hand (key 2) the log said
   "Dima's arms: the last 10 s, 10066 of his draws drawn by the Marines' rows (your own hands), 0
   as the game sent them", both eyes' pictures alike (his green sleeves, the player's hands on the
   gun): dima-arms.md section 6's first doubt answered, his keys right. With the AS Val in hand
   the same line said 0 and 10066: a gun with no held row leaves his arms to the game.
2. **The gun in hand at the first checkpoint, the AS Val, was not a held gun**, so Comrades played
   flat (the owner, 2026-12-09: "I can't play Comrades because it's not in VR. It's like a flat.
   It's a 3DOF in terms of my gun and stuff"). **2026-12-09:** its row is built
   ([as-val.md](../as-val.md), `lane-asval-1209`), measured from its own recordings in Comrades
   that morning (its palms, its zoomed eye through its Kobra, its reloads' hands), on by default
   (`asval 0` gives the game's own back; the default's one place is `asvalrows::kOnByDefault`, and
   no release carries it on until the runbook passes: as-val.md section 0); not yet run in the game
   (its runbook: as-val.md section 7).
   The second gun of the kit, the AKS-74u with its PK-A, is built.
3. **All 13 guns a player can hold here are held guns in the mod** (AKS-74u, AK-74M, AEK-971,
   M1014, UMP-45, the PKP and the 870 MCS since 2026-11-25, the AS Val since 2026-12-09, the F2000,
   the SG 553, the MP7, the G36C and the P90 since 2026-12-09 on `lane-streetguns-1209`:
   [street-guns.md](../street-guns.md), not yet run in the game, so each off by default till its
   runbook passes (its header's `kOnByDefault`; `f2000 1`, `sg553 1`, `mp7 1`, `g36c 1`, `p90 1`
   turn them on); the MP7's reload by hand waits for its own recorded reload). Their sights are not
   all built: the RX01 has no row, the ACOG is the M416's alone (section 7, item 7).
4. **Every prompt and QTE can be answered from the controllers today** (E is Y / left B, Space is
   A, left mouse is the trigger), so none of them stops a player. None is yet done the owner's
   way (reach and hold the grip for prompts; either grip for fights, where a real grip failed on
   2026-11-19 and the fix is not in main).
5. **Three timed moments can kill or fail:** the gas mask (2.5 s), the chase (two 15 s legs) and
   the metro fight (three prompts, a miss fails the mission).

## 2. The kit and every gun, with the mod's state

Kit `Characters/Soldiers/Customizations/SP_Dima_Sp_06` (spawn template
`Gameplay/Soldiers/SoldierSpawnTemplates/Sp_006HumanSoldierSpawnTemplateData`) [data]:

| Slot | Weapon | Unlock asset | Sight | In the mod |
| --- | --- | --- | --- | --- |
| 0 (in hand) | AS Val | `Weapons/ASVal/U_ASVal` | `U_ASVal_Kobra_SP_Paris` (a Kobra unlock of this level only) | **Held gun since 2026-12-09** (`asval`, 15012; [as-val.md](../as-val.md)), on by default, `asval 0` the game's own: the AK block (magazine rocked off its hook by hand, the Afghan flick, the knob on the right, no hold-open), its hands fitted from its own reloads in Dima's arms; its built-in suppressor is its body's mesh (muzzle z 0.905). Its Kobra is `kHeldSights`' Kobra (the same mesh: its glass at this gun's socket on the measured eye's line to 0.4 mm); its own line (`sightlines.h`, `kobraline 1`) waits for a steady zoomed stretch. Not yet run in the game |
| 1 | AKS-74u | `Weapons/AKS74u/U_AKS74u` | `U_AKS74u_PKA` (PK-A, 2.95x) | **Held gun** (`aks74u`, 17991), AK reload by hand; PK-A is a `kHeldSights` row with the second renderer's picture. Measured on the train's bare arms; **seen held in Dima's arms on 2026-12-09** (his arms drawn by the Marines' rows, section 1) |
| 6 | M67 | `Weapons/M67/U_M67` | | No grenade by hand yet (G on the keyboard) |
| 7 | Machete | `Weapons/Machete/U_Machete` | | Not by hand; the game draws it itself in the wire cut |

Pickups placed in the level (`WeaponUnlockPickupEntityData`, radius 2.5 m, the game's HOLD [R] =
X held, or the mod's magnet pickup) [data]:

| Where | Weapon | Parts | Ammo | In the mod |
| --- | --- | --- | --- | --- |
| Gas sluice (`GasEventSluice_Logic.txt:1361`) | M1014, slot 0 (alt 1) | lists F2000 EoTech, foregrip and light: cannot fit, so bare [inferred] | as placed | **Held gun** (`m1014`), shells by hand |
| Upper office (`Upper_Office_Logic.txt:4499`) | AKS-74u, slot 0 (alt 1) | Kobra | 200-400 | **Held gun**; Kobra row built |
| Upper office (`Upper_Office_Logic.txt:4579`) | AK-74M, slot 0 (alt 1) | Kobra + foregrip | 200-300 | **Held gun** (`ak74`); Kobra built; the foregrip has no hold of its own |

Drops (every kit below has `DisableDeathPickup False`) [data]:

| Who | Where they are | Weapon | Sights and parts | In the mod |
| --- | --- | --- | --- | --- |
| PLR assault (`TERR_assault`, `_NoGasMask`) | garage, offices, trading floor, street | AK-74M | none | **Held gun** |
| same | same | AEK-971 | none | **Held gun** |
| same | same | F2000 | none; EoTech on the unmasked ones | **Held gun since 2026-12-09** (`f2000`, 18720; [street-guns.md](../street-guns.md)), off by default till its runbook passes (`f2000 1` the mod's; `f2000 0` or no line the game's own: street-guns.md section 1.2): its measured palms, its own 1x sight drawn with it (no magnified row), the magazine behind the grip dropped by X or drawn by hand along the game's own way, the handle on the left by either hand (over or under), its recorded kick; not yet run in the game (its runbook: street-guns.md section 7); the EoTech on the unmasked ones not checked |
| PLR SMG (`TERR_SMG`) | garage, lobby, offices | MP7 | lists an AKS-74u laser: bare [inferred] | **Held gun since 2026-12-09** (`mp7`, 24186; [street-guns.md](../street-guns.md) section 4), off by default till its runbook passes (`mp7 1` the mod's; `mp7 0` or no line the game's own: street-guns.md section 1.2): its measured palms, its irons' dots' line proven offline from the game's own zoomed view, its scatter and bullets; its kick a placeholder (its rounds counted 16-31 ms apart: no single round recorded yet); its magazine by hand refused till its own reload is recorded (the runbook's Z2; X held reloads it the game's way); not yet run in the game |
| same | same | AKS-74u | none | **Held gun** |
| PLR SMG unmasked (`TERR_SMG_NoGasMask`) | street, chase | UMP-45 | none | **Held gun** (`ump45`), not yet run in the game |
| PLR shotgun (`TERR_SHG`) | offices, street | M1014 | none | **Held gun** |
| PLR heavy (`TERR_Heavy_Support`) | lower office, street | PKP Pecheneg | none | **Held gun** since 2026-11-25 (`pkp`, `src/pkprows.h`; its belt from the right) |
| Bomb carrier (`TERR_bomber`) | lobby, street | AK-74M | none | never dropped in reach [inferred] |
| PLR rocket men (`Template_TERR_RPG_*`) | barricade, SWAT van | RPG-7 | | never dropped (`DisableDeathPickup`, catalog 1.4) |
| Police (`SP_FR_Policeman_*`) | barricade, bus, police cars | G36C | none | **Held gun since 2026-12-09** (`g36c`, 21105; [street-guns.md](../street-guns.md) section 5), off by default till its runbook passes (`g36c 1` the mod's; `g36c 0` or no line the game's own: street-guns.md section 1.2): its measured palms, its carry handle's irons (their dots drawn with it) and the game's zoomed eye on them (proven offline from its own zoomed view), its recorded kick, its magazine rocked off its hook by hand (no button: the Afghan flick), its folding handle on top swung out to the left and drawn back with the bolt carrier by either hand (no bolt catch); not yet run in the game |
| same | same | 870 MCS | none | **Held gun** since 2026-11-25 (`r870`, `src/r870rows.h`; its pump by hand, `pumpbyhand` on by default since 2026-12-03; its shells the game's reload till their hand is fitted) |
| same | same | P90 or UMP-45 | none | P90 **held gun since 2026-12-09** (`p90`, 16398; [street-guns.md](../street-guns.md) section 6), off by default till its runbook passes (`p90 1` the mod's; `p90 0` or no line the game's own: street-guns.md section 1.2): its measured palms, its irons drawn with it when its kit has them (`NoOptics`: whether the police's does is the runbook's pickup step) and the game's zoomed eye on their dots (proven offline), its recorded kick, its top magazine taken anywhere across its top by either hand and drawn off along the game's own way (the rear lifted, slid back), a fresh one laid on behind its seat going home by itself, its cocking knobs by either hand, each on its own side; not yet run in the game. UMP-45 held |
| GIGN (`SP_PoliceSWAT_01`) | SWAT van, chase intro | UMP-45 | RX01, EoTech, RX01 + laser | gun held; **RX01 no row**; laser none |
| same | same | P90 | EoTech, RX01, EoTech + laser | gun held (`p90`, street-guns.md section 6); **RX01 no row**; the EoTech on it not checked; laser none |
| GIGN rifles (`SP_PoliceSWAT_01_ASR`) | same | G36C | EoTech, RX01, ACOG, + foregrip, ACOG + heavy barrel, laser | gun held (`g36c`, street-guns.md section 5); **RX01 no row**; **ACOG only on the M416**; the EoTech on it and a foregrip's left hand not checked; laser none |
| same | same | SG 553 | ACOG, RX01, EoTech, foregrip, heavy barrel, laser + foregrip | **Held gun since 2026-12-09** (`sg553`, 17937; [street-guns.md](../street-guns.md) section 3), off by default till its runbook passes (`sg553 1` the mod's; `sg553 0` or no line the game's own: street-guns.md section 1.2): its measured palms, its recorded kick, its magazine rocked off its hook by hand (no button: the Afghan flick), its bolt release slapped on the left above the back of the well, its knob on the right (its travel the mesh's); its irons drawn only with `NoOptics`, their zoomed eye not yet measured (Z1); **ACOG only on the M416**; not yet run in the game |

Counts (2026-12-09): built as held guns 13 (AKS-74u, AK-74M, AEK-971, M1014, UMP-45, PKP, 870 MCS, AS Val, F2000, SG 553, MP7, G36C, P90); not built none. Sights: Kobra, PK-A
and EoTech rows exist; RX01 has none; the ACOG exists only as the M416's. Lasers and weapon
lights: none. Friends' guns (Vladimir's A-91, Kiril's AS Val) are never the player's.

A gun with no row "stays as the game draws it" [mod: `skin.cpp:9139`]: the game's own hold and
reload, no recoil of the mod's, and Dima's arms the game's while it is in hand (section 1). A held
gun is in the player's own hands, Dima's arms drawn by the Marines' rows (seen with the AKS-74u,
2026-12-09).

**No launcher, no mounted gun, no vehicle the player uses** [data: the only vehicle spawns are two
enemy `Wz11_SP_Paris` police helicopters, scripted, one made immortal and destroyed by a sequence;
every car and van is a prop].

## 3. Play order

The level's own start points [data: `Flow.txt:2962-3215`] give the order: Ride, Gate, Parking
Deck, Headlights, Sprinkler Fight, Gas Event, Lower Office, Office Stairs, Upper Office, Atrium,
Trading Floor, Elevator Fight, Lobby, Barricade, Bus, Police Cars, SWAT Van, Traffic Jam /
Vladimir Dies, Chase Intro, Chase, Train Station. Nineteen save points sit along it.

| # | Section (save) | What happens | Input the game takes | Mod's verdict |
| --- | --- | --- | --- | --- |
| 0 | Intro movie | `SP_Paris_Interrogation` video, skippable, then save `Save_IntroStart` | skip | Flat movie as between other missions; not looked at here |
| 1 | **Ride** (`Rail_Schema.txt`) | A three-actor scripted scene in the car through the tunnel to the garage gate, 74 s to the next step; log lines for place and time; the jammer armed in the car | Look only (restriction `A3C961AE`: throttle to roll); everything back at the end (`42D593F9`) | **DONE, the owner's approval 2026-11-01**: head-turned scripted camera, body locked, body per eye. Three weeks of changes since: watch it once again |
| 2 | **Gate** (`ParkingDeckGate_Logic.txt:155`), save `Save_ParkingDeck` | Prompt `ID_H_INT_SP_PARIS_TO_CUT_WIRE`: Interact, **press**, radius 1.0 m, within 120 degrees, **occlusion tested**, one use. Then all input off (`BEC05C3F`), the game forces **stand** and **slot 7** (machete), a 4.63 s cut, the gate pushed open, then forces **slot 0** | E | Works by the Use button (Y / left B). Not yet by reach and held grip (no interaction reader in main). Checks: the 120-degree cone is the game's look direction, which the mod steers; the forced stand against the stick's stance; the forced slots against the holsters' "press the key again" |
| 3 | **Parking deck**: first encounter, the "bunker", headlights, sprinklers (saves `SAVE_FirstParkingDeckEncounterDone`, `SAVE_ParkingDeckPostBunker`, `SAVE_HeadlightsFightDone`) | Firefights among cars. At the bunker two men are unaware until the player fires, throws a grenade (a ThrowGrenade detector, `Parkingdeck_Logic.txt:1739`), walks in, or 30 s pass | play | Plain shooting. The grenade is optional (none by hand in the mod). Full-frame screen dirt in the garage's look (`VE_Paris_ParkingGarage_01`) |
| 4 | **Gas event** (`GasEventSluice_*`) | Prompt `ID_H_INT_SP_PARIS_BREACH_DOOR`: Interact, press, radius 2.0 m, any angle, enabled when the squad is ready; a save; the breach scene (player is an actor); gas. **3.0 s after the breach ends the game awaits QuicktimeInteractDrag (E); at 5.5 s the player is killed** [data: Delay `A182`, Sequence `CA03` KillPlayer at 5499 ms]. On E: the first-person scene of the mask going on (`SP_Paris_Player_Put_On_GasMask`), look only (`76F7B516`). Squad puts masks on | E, then E | Breach: Use button. Mask: QTE verdict **AS IS** (a standalone trigger the grips answer, 2.5 s window); the Use button sends E too. From here to the lobby's exit a **full-frame gas-mask overlay** (`VE_SP_Paris_LensRain_01_GasMaskOn`, shader `Fullscreen_GasMask_WithRain`) |
| 5 | Stairs after the breach (`GasEventSluice_Squad_Logic.txt:783`) | `Sp_Paris_Stairs_Fight`: a man at the railing; the fight prefab starts with the scene, all input off (`A77E63DC`) | E, one press; a miss is **not fatal** (Vladimir does it) [web] | **FIGHT** (the prefab reader in main). M1014 pickup in this area |
| 6 | **Lower office**, office stairs (saves `Save_LowerOffice`, `Lower office`, `Save_NukeRoom`) | Firefights, a PKP gunner | play | Plain shooting, in the mask |
| 7 | **Upper office, atrium** (save `Save_UpperOffice`) | Firefights; the AKS-74u and AK-74M pickups; a squad scene | play | Plain shooting |
| 8 | **Trading floor** (`Trading_Floor_Squad.txt:239`), saves before and `PostTradingFloor` | Prompt `ID_H_INT_SP_PARIS_OPEN_DOOR`: Interact, press, radius 2.0 m, any angle, enabled when the squad is ready; a save; the door-kick scene, look only (`F537D7A2`), then a large firefight (the save comes when all are dead) | E | Use button; scene by the scripted-camera handling |
| 9 | **Corridor, lift** (`CorridorSluice_Squad_Logic.txt`), save `Elevator Fight Save` | Walking in turns all input off (`9675A7E1`); the jammer checked in the player's hands (a scene); then the corridor fight (`SP_Paris_Gas_Mask_Fight`), the fight prefab | E, one press; a miss is **not fatal** [web] | **FIGHT**; its Stop is never wired, so the six triggers stay live afterwards: the reader must stay quiet in play (the survey's "never stopped"); after 10 s of play with only them live they no longer hold back B's pause, A as X or a free grip's click (section 9) |
| 10 | **Lobby** (`Lobby_AssaultEvent.txt`) | A look-at trigger, the chandelier scene, all input off (`D7C8F46E`); "stay on mission" message at the edges | none | Scripted camera |
| 11 | **Lobby exit, barricade** (`Heat_BarricadeFight.txt`), save `Barricades Save` | `SP_Paris_LobbyExit`: all input off (`B1496627`), masks off (the overlay ends), out into the street; police and PLR fight; rocket men | none, then play | Scripted camera, then shooting. Rain on the lens outdoors (`VE_SP_Paris_LensRain_01`, full frame) |
| 12 | **Bus, police cars, SWAT van** (saves `Bus Save`, `Bus`) | Street fight; a police helicopter overhead (scripted); GIGN out of a van | play | Plain shooting; the first G36C, SG 553, P90, 870 drops |
| 13 | **Vladimir dies** (`HeatStreet_Logic.txt`) | Walking into a trigger turns all input off (`4F62BDC0`); a rocket, **slow motion** (a sequence drives the time scale), the bus blows up, a four-actor scene | none | Scripted camera. Slow motion against the mod's own timers (reload taps, buzzes, the 130 ms mash) is unchecked |
| 14 | **Chase intro, chase** (saves `Chase`, then `Train Station`) | Run after the bomb carrier. Fail "HE ESCAPED" on five wrong-way triggers, on leaving the area, and on **two 15 s timers**, each closed by reaching the next trigger [data: `Chase_Logic_Schematics.txt`, Delays `1E6F`, `801D`] | play, sprint | Sprint is the left stick's click, the way the head faces. Seated players must turn by stick while sprinting: try it |
| 15 | **Train station** (`Chase_Logic_Schematics.txt:1052`) | On the platform all input off (`FBDC5D0E`), the fight prefab: **three successes** counted (CountDowns 1, 2, 3), each failure sends the fail branch; the carrier goes under a train | E, left mouse, Space [web]; **a miss fails the mission** | **FIGHT**. Answerable today by Y, the trigger and A; the grips' real-squeeze failure (2026-11-19) is not fixed in main |
| 16 | **End** | `SP_Paris_EndScene_FakeNuke` (the empty case), the blast's rumble and camera shake, fades, level complete, loads `SP_Tank` | none | Scripted camera; then the tank mission, which waits |

## 4. Prompts, in one place

| Prompt | Key | Kind | Radius, cone | Today | The owner's rule |
| --- | --- | --- | --- | --- | --- |
| Cut wire | Interact (E) | press, hold time 0 | 1.0 m, 120 degrees, occlusion tested | Use button | reach to it, hold a grip: not built (needs a reader of the interaction entities) |
| Breach door | Interact (E) | press | 2.0 m, 360 degrees | Use button | same |
| Open door (trading floor) | Interact (E) | press | 2.0 m, 360 degrees | Use button | same |
| Three weapon pickups | HOLD [R] | hold | 2.5 m | X held, or the magnet pickup | built |

No prompt here uses a key other than E and R. No hold-to-interact, no Jump, Fire, Prone or
Clutch prompt, no Throttle climb.

## 5. QTEs, in one place

| Where | Awaited | Kind | Window, fail | Verdict |
| --- | --- | --- | --- | --- |
| Gas mask | E (0x3C), standalone trigger `8B214FD3` | one tap | opens 3.0 s in, **death at 5.5 s** | AS IS |
| Stairs, railing | E | fight prefab, one press | not fatal | FIGHT |
| Corridor by the lift | E | fight prefab, one press | not fatal; never stopped | FIGHT, then quiet |
| Metro platform | E, left mouse, Space | fight prefab, three presses | **mission failed** | FIGHT |

A wrong one of the six quick-time keys during an open prompt fails a prefab fight, so the guard
that keeps the mod's own aim, stance and fire keys off during a prompt matters at the platform.

## 6. Other things a VR player meets

- **No crawl, climb, ladder, vault or swim is required** [data: no climb or ladder entity; the 12
  vault waypoints are the AI's]. [inferred: the chase's route was not walked.]
- **Forced stance:** only the wire cut (stand). No forced crouch or prone.
- **Forced weapon:** the wire cut (slot 7, then slot 0). Whatever the player held, the game puts
  the AS Val back in hand afterwards.
- **Screen overlays, full frame, the same in both eyes:** garage dirt, the gas mask from the gas
  event to the lobby's exit (about half the mission), rain on the lens in the street. Drawn once
  per eye they sit at no depth; how they look in the headset is unknown.
- **Slow motion** at the bus.
- **Edges:** "STAY ON MISSION" messages at the lobby and the street; out-of-bounds kills are the
  game's own.
- **Checkpoint loads** fade in from black each time (a Fade on every save's load).
- **Hand grenades:** in the kit, never needed.
- **Sniper moments, counted kills, stealth:** none.

## 7. What is missing, in the order to do it

1. Dima's arms (`arms1p_rus_mesh`): **done** (built 2026-12-03, `dimaarms`; seen working with the
   AKS-74u in Comrades on 2026-12-09, section 1). Left: the machete in a hand ([as-val.md](../as-val.md)
   section 10: a draw scan with it up, its place on the game's palm, the knife's swing and hit for
   its blade, its holster: waits for `lane-knifeholster-1209`).
2. The AS Val as a held gun: **built 2026-12-09** ([as-val.md](../as-val.md)), on by default; its
   Kobra is the Kobra row's mesh (checked against its glass at this gun's socket); its own Kobra line
   (`kobraline 1`) after a steady zoomed stretch. Left: its runbook in the game (as-val.md section 7:
   the hold in Dima's arms, the reload by hand filmed, its fire and kick recorded, either hand), then
   the owner's try.
3. One run on foot from the gate to the gas event, now with the AS Val held, to see what the
   build does there (aim, the hold, holsters with a two-gun kit, the overlays; the ride once more,
   in case the held AS Val shows in the car).
4. Prompts by reach and held grip (shared with every mission): wire, breach, door.
5. The grips' real-squeeze fix for the fights, then the platform fight and the mask tap with a
   held grip.
6. The street's guns (`lane-streetguns-1209`, [street-guns.md](../street-guns.md)): the F2000, the
   SG 553, the MP7, the G36C and the P90 **built 2026-12-09** (the PKP and the 870 are held guns
   since 2026-11-25). Left: their one runbook in the game (street-guns.md section 7: the L steps
   gun by gun with each word on, the NoOptics steps unzoomed for the F2000's, the SG 553's and
   the P90's sights, the street pickups, Z2 and Z3 for the MP7's reload and kick), the F2000's
   zoomed eye taken in from its Z1 scan and the SG 553's looked at again (its scan 2.2 mm off at
   the notch; section 10 there), then the owner's try (section 8 there: his weapon.txt's words
   on). Each is off by default till its own steps pass (street-guns.md section 1.2); then its
   `kOnByDefault` turns true, gun by gun.
7. RX01 row; the ACOG on held guns.
8. Checks: slow motion, forced stand and slots, the chase seated, the never-stopped corridor
   fight staying quiet (and B's pause back 10 s after it: section 9), the overlays.

## 8. Not verified

- Nothing here was run. Every "works by the Use button" is the README's mapping plus the data's
  action, not a played prompt.
- How today's build behaves with Dima's arms and a held-kind gun (the AKS-74u) is not known: the
  gun may be moved to the hand while the game's arms stay where the game draws them. (Answered
  2026-12-09: his arms are drawn by the Marines' rows with the AKS-74u in hand, section 1.)
- The dump is the 2022 public one; it was not compared with the local install.
- Prompt windows inside the fights are in the animations, not in the level data.
- The chase's route and the platform's approach were read as triggers, not walked.

## 9. The corridor's fight left live (2026-12-09)

[data] The corridor's fight (`CorridorSluice_Squad_Logic` BB472C3E, the shared QuickTimePrefab) is
started by the scenario 9FEFE6ED's TriggerProps (`CorridorSluice_Squad`); that scenario's
ScenarioFinished is wired to Stop on 2A0F11D3, the fail animation's entity
(`SP_Paris_Gas_Mask_Fight_Fail_gasmask`), never to the prefab. So its six quick-time triggers stay
live after the fight. The stairs' (BB85EFD2) and the metro's (3A679633) are stopped.

[code] The mod took any live trigger for a live quick-time event, so after the corridor's fight B's
hold was refused ("no pause menu: a quick-time event is live"), the right A was not X and a free
grip's click with no prompt did not tap the use key, until the six went. In Uprising's rat, the
same case, they went 2.8-3.5 s into the next scripted scene in three of the owner's runs
[game: logs of 2026-12-02]; here the next scene is likely the lobby's [inferred].

Now (qte.h `LeftoverStep`, input.cpp `QteOwnStep`; built and checked offline only, qtetest 38):
after 10 s of play with only fist fights' six live (no prompt, no key awaited, no fight's run, no
scene, every live bus read as a fight) they no longer hold those three back; anything else live,
a scene or a frame not read counts them again at once. The corridor's fight itself, the gas mask's
E, the stairs and the metro's three are answered exactly as before (qtetest 38b, 38d, 38e). The log
lines (`QTE: a fist fight's quick-time triggers left live: 10 s of play ...` and `... count again
after ...`) and the rule in full: `docs/research/qte-grips.md` section 6.

To check in the game (`Elevator Fight Save`): win the corridor's fight; about 10 s after its run
ends, in play, the set-aside line; B held 1.5 s opens the menu, again closes it; A as X and a free
grip's click work. Pass: no `no pause menu: a quick-time event is live` from the set-aside line to
the next count-again line (bar its last second); that line about 1 s into the next scene, unless
the six are gone within that second.
