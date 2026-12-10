# Operation Guillotine (`SP_Bank`) in VR: survey

Read-only research, 2026-11-19. Nothing was run in the game. Sources:

- **[data]** the public Venice-EBX dump, `Levels/SP_Bank/*` (file and line given where it matters),
  the player kits from `Characters/Soldiers/Customizations/*` of the same dump;
- **[mod]** the code in main at `7e99b44` (`src\skin.cpp` `kHeldKinds` / `kHeldSights`,
  `src\recoilguns.h`, `src\input.cpp`, `src\qtelist.h`, `src\qtefight.h`);
- **[survey]** the campaign QTE survey of 2026-11-19 and `docs\research\weapons-catalog.md` 2.5;
- **[web]** walkthroughs quoted in that survey (GameFAQs, portforward, the Battlefield wiki).

Anything marked **check** is read from data only and has to be seen in the game once.

## 1. Short verdict

The mission is long (14 start points, 21 checkpoints) and is **not playable to the mod's standard yet**.
What stands in the way, most important first:

1. **The kit's guns are not held guns.** The SCAR-H with ACOG (the primary from the first wall to the
   end of the bridge) and the 870 MCS (the secondary for the whole mission) are not in `kHeldKinds`.
   They stay as the game draws them (`skin.cpp:9139`).
2. **The Javelin** (three T-90s on the bank plaza have to be destroyed) is not a held launcher.
   Played on 2026-12-09 (the owner, Steam Frame) with the game's own Javelin and `javelinlock 1`: the tanks
   went down, but "really difficult": the launcher pick raised the 870 and nothing brought the Javelin
   back, and nothing told the lock. Fixed outside the game on lane-javelin-1209 (section 12): the picks,
   the lock by the tube, its log lines; then (build 2) the held Javelin's own body, its shape and free
   hands for it (either hand, let go, taken up, behind the neck by hand); the held Javelin still off by
   default till that is filmed.
3. **The ACOG on a held gun** is not in `kHeldSights`. The M4A1 the game hands over after the bridge
   carries one, and it stays the primary to the end.
4. **The mortar carry** at the very start: a kit with only the M224 in the arms, never seen in VR.
5. Two long **scripted rides** in a Humvee (36.7 s, then about 69 s ending in a slow-motion ambush)
   and nine more scenes that animate the player's body. The mod's cutscene camera and body lock are
   generic, but none of these has been run.
6. **Quick-time events:** one fist fight (the bathroom, fail = mission failed), one E mash (the
   blocked door), two single presses on the rappel. All fit what is built; the fight needs the
   real-grip fix that is in work.
7. Optional pickups with new mechanics: the M98B (bolt action, 12x scope, bipod), the standalone
   M320, the PKP.

No mounted gun and no vehicle is ever the player's. No sniper-kill scene like Swordbreaker's roof.

## 2. The mission in play order

Start points [data, `Flow.txt:1931-2096`, by SortIndex]: Level Start, Intro, Hill, Assault, House,
Convoy, Ambush, BridgeTopFight, PostBridge, Passage, Plaza, Bathroom, Bankregroup, Elevatorshaft, Vault.

Sub-levels that nothing ever streams in, so **cut content, not in play** [data, no StreamIn link in
`SP_Bank.txt`]: `Ministry_SUB` (the general with the G3A3, its two breach doors, the `ENTER_VEHICLE`
prompt of `Ride_LOG.txt:824`), `Highway_01_SUB`, `Highway_02_SUB`, `Ride_SUB`, `Breach_SUB`.
The catalog's "general in the ministry" line is from this cut part.

| # | Section (checkpoints) | What happens | Kit in the hands |
| --- | --- | --- | --- |
| 0 | Movie | `SP_Bank_Interrogation` plays first (`Flow.txt:1896`, skippable) | none |
| 1 | Intro, the hill (`SaveBeforeIntro` twice) | Trench scene, mortar carried down, set up by a prompt, wall climbed by a prompt | M224 only |
| 2 | Assault, the canal (`SaveAfterWall`, `CanalEnd`) | Run downhill under mortars, MG nests, the canal | SCAR-H, 870 |
| 3 | House, the apartment block (`SaveInHouse`) | Blocked door (prompt + E mash), a door that hits you (prompt, forced crouch, slow motion) | SCAR-H, 870 |
| 4 | Convoy | Brady's briefing, `GET IN` prompt, Humvee ride 36.7 s, fade | SCAR-H, 870 (no input) |
| 5 | Ambush, the bridge (`AmbushStartSave`, `BRIDGEHUTSAVE`, `POSTBRIDGESAVE`) | Ride goes on about 69 s, ambush in slow motion, fight under and on the overpass, T-90s chase (`FLEE TANK`), climb into the rift by a prompt, fade | SCAR-H, 870 |
| 6 | Passage (`PassageMiddleSave`) | Scene "trapped by the tank", sewer passage | **M4A1 + ACOG**, 870 |
| 7 | Plaza (`PassageDoorSave`, `SAMSITESAVE`, `REGROUPFLANKSAVE`, one unnamed) | Plaza fight, Javelin picked up, three T-90s, regroup, climb over (prompt), ladder and window (prompt + stick) | M4A1, 870, Javelin |
| 8 | Bank (`POSTBATHROOMSAVE`, `POSTBANKSAVE`, `SAVEBANKREGROUP`, `VAULTPASSAGESAVE`) | Bathroom fist fight, the atrium guard, atrium fight, regroup scene with Brady | M4A1, 870 (knife forced in the bathroom) |
| 9 | Vault (`Shaft`, `Vault`) | Rappel down the lift shaft (prompt + two quick-time presses), vault fight, the lid (prompt), end | M4A1, 870 |

## 3. Guns

### 3.1 The kits [data]

| When | Kit | Slots | Held in the mod? |
| --- | --- | --- | --- |
| Start (`Intro_SCM.txt:42`) | `Levels/SP_Bank/StartKitMortar`, RemoveAllExistingWeapons True | 0: `Weapons/Gadgets/M224/U_M224_SP` | No. A recoil row only (`recoilguns.h:485`, no sway) |
| 11 s after the mortar prompt (`Intro_SCM.txt:53`), and at every later start point | `UsHumanSpSoldier_SP_Bank` | 0: `Weapons/SCAR-H/U_SCAR-H` + `U_SCAR-H_Acog`; 1: `Weapons/Remington870/U_870` + `U_870_Target_Pointer` (laser); 6: M67; 7: knife | **SCAR-H: built, off by default** (weapon.txt `scarh 1`; unmeasured, its reload by hand refused till its own is recorded and fitted: section 8, `docs/research/scar-h.md`). **870 MCS: built, off by default** (weapon.txt `pumpbyhand 1`, unmeasured: `docs/research/r870.md`) |
| End of the bridge, on the fade (`Flow.txt:55`, fired by `Bridge_BMD` EventSync `513C` after Sequence `EFF9`'s "ExplosionTeleport") | `UsHumanSpSoldier_SP_005`, RemoveAllExistingWeapons False | 0: `Weapons/M4A1/U_M4A1` + `U_M4A1_ACOG`; 6, 7 as before. Slot 1 untouched | **M4A1: yes** (`kHeldKinds` "m4a1", magazine by button or hand, T handle, bolt slap, port flap). **Its ACOG: covered** by the ACOG row (`src\acog.h`: the same two meshes, 4x; section 8) |
| After the three tanks (`Tank_TANKAFTERMATH.txt:165`) | `UsHumanSpSoldier_SP_Bank_NoJavelin` | 5: emptied | nothing to hold |

Notes:

- The M4A1 kit replaces whatever is in slot 0 at the bridge's end, a picked-up gun too. The mod's
  holster memo must take this as the game's doing (like the roof AT4 on Swordbreaker): **check**.
- `Customize_Javelin` (`Tank_PLAZA.txt:12`) is applied to a **marine** (`SoldierExtra` `35A8`), not to
  the player. The catalog's "on a checkpoint reload the kit puts it in slot 0" is wrong for the player.

### 3.2 Pickups placed in the level [data, `WeaponUnlockPickupEntityData`, radius 2.5 m each]

| Gun | Where | Slot | Attachments | Rounds | Held? |
| --- | --- | --- | --- | --- | --- |
| M320 standalone (`Weapons/Gadgets/M320/U_M320_HE`) | Assault, `Assault_LOG.txt:36968` (the crater past the first wall [web]) | 0, else 1 | none | 8 | **No.** The mod's M320 is the one under the M416, found by slot 2 (`ammo.cpp:283`); in slot 0 or 1 nothing of it applies |
| AEK-971 (`U_AEK971`) | Assault, `Assault_LOG.txt:37047` | 0, else 1 | heavy barrel, foregrip, **PK-AS** | 82 | Yes ("aek971"; PK-AS in `kHeldSights`). The foregrip and heavy barrel on a held gun: **check** |
| FGM-148 Javelin (`Weapons/FGM148/U_FGM148_SP`) | Plaza, `Tank_LOG.txt:8765` (the dead Javelin team [web]) | 5 | none | 0 by its data; a hint asks to resupply | **No** by default (recoil placeholder `recoilguns.h:440`, kind kMissile; the launcher holster place knows the kind). Held only with `javelinbyhand 1` (section 9; its body and free hands built on 2026-12-09, off till filmed: section 12). The game's own: the launcher pick raises it (slot 5) since 2026-12-09, its no-zoom lock (`javelinlock 1`) given only while the game aims along its tube (section 11) |
| M98B (`Weapons/Model98B/U_M98B`) | Bank atrium, `Bank_LOG.txt:4688` (the game's own files: `Bank_LOG` at (269.356 155.945 -632.186)) | 0, else 1 | **ballistic scope (12x)**, flash suppressor, bipod | 15 | **Built, off by default** (weapon.txt `m98b 1`: held by the mod, its bolt and reload the game's own; its bolt by hand built offline, not wired till measured: section 8, `docs/research/m98b.md`) |
| M1014 (`U_M1014`) | Vault, `Vault_LOG.txt:4488` | 0, else 1 | lists F2000 EoTech, foregrip and flashlight (can't fit: bare) | 16 | Yes ("m1014", shells by hand) |

A supply crate stands in the bank (`Bank_LOG.txt`, `FromBF2/.../supply_crate`).

### 3.3 Dropped guns (see the catalog 2.5 for who carries what)

| Gun | Held? | Reload in the mod |
| --- | --- | --- |
| AK-74M | Yes | magazine pulled or knocked out by hand, lever over or under |
| AKS-74u (weapon light; bare, Kobra or PK-AS) | Yes | as the AK |
| AEK-971 | Yes | as the AK |
| RPK-74M | Yes | magazine by hand, lever |
| KH2002 (Kobra) | Yes | button or hand, finger on the fin |
| G3A3 | Yes | by hand, lever |
| M16A4, UMP-45, M249 (fallen marines; `UsSpSoldier_LMG` carries the M249) | Yes | button or hand; the M249's belt by hand |
| **PKP** (the MG nests: `EnemyNestGunner`, AI template `PLR_HeavySupport`; `RespawningBridgeEnemy_LMG`) | **No** (placeholder `recoilguns.h:269`) | none |
| Glock 18 (the bathroom soldier) | never drops | - |

The MG nests are AI soldiers behind sandbags, **not stationary guns**: there is no mounted weapon to man.

### 3.4 Sights and other attachments

| Attachment | On | In the mod |
| --- | --- | --- |
| ACOG | SCAR-H (kit), M4A1 (kit) | Built for the M416 only (`skin.cpp:466`, 3.44x). No `kHeldSights` row, so on a held M4A1 it has no lens picture and no eye line: **missing** |
| PK-AS | AEK-971 pickup, some AKS-74u | In `kHeldSights` |
| Kobra | KH2002, some AKS-74u | In `kHeldSights` |
| Ballistic scope 12x | M98B | Its `kHeldSights` row (the game's 10.28x); its lens refused till the M98B's zoomed eye is measured (`docs/research/m98b.md` section 5) |
| Laser (target pointer) | 870 MCS | Never looked at |
| Weapon light | AKS-74u | Never looked at. The atrium guard scene reads the player's flashlight state (section 6) |
| Bipod, flash suppressor | M98B | Studied (`docs/research/m98b.md` sections 1 and 6): both ride the held M98B; the muzzle the flash suppressor's front; the bipod's deploy not built |

## 4. Launchers, mounted guns, vehicles

- **Javelin** [data]: `UseJavelinLogic` only shows hints (the weapon's name, "switch to" on consoles,
  `ID_H_MES_SP_BANK_HOLD_AIM_ON_TARGET_TO_LOCK_ON`, a resupply hint when rounds in it plus spare are
  at or under a threshold). It checks slot 5 and whether `Weapons/FGM148/FGM148_SP` is in hand. The
  lock is the game's own: aim held on the tank. Three T-90s (`Tank_LOG.txt:6972`, `:7119`, `:7266`),
  one after the other; an AND gate of all three `OnDestroyed` moves the mission on
  (`Tank_T90` `DCB6`). After that the kit takes the Javelin away. A marine also carries one, so
  whether the tanks die without the player: **check**; the objective text is
  "support the Javelin team" then "destroy remaining armor".
- **M224 mortar**: carried, never fired by the player (section 5.1). The deployed mortar
  (`Weapons/Gadgets/M224/M224_Deployed`, spawned as a vehicle) is Campo's.
- **M320 standalone**: section 3.2.
- **Mounted guns: none for the player.** The Humvees' turrets and the Venom are scenery or AI.
- **Vehicles: none driven.** The Humvee ride is an animation with the player as an actor, not a
  vehicle seat (section 5.4). The T-90s are AI on waypoints or on a sequence.

## 5. Scripted scenes, rides and prompts, in play order

Prompts are `GameInteractionEntityData`; all are a **press** (HoldToInteractTime 0). "Interact" is
the game's E (`EIAInteract`), "Jump" its Space (`EIAJump`). In the mod today the use button (Y) sends
E and the jump (a short right-stick click; A never jumps since 2026-12-03) sends Space, so every prompt below can be
answered by a button as is. The owner's rule (2026-11-18) is the hand reached to the place and the
grip held; whether main's reach-and-hold answers these prompts, the Jump ones too, is a **check**.

"Player is an actor" means a `MultipleActorScenario` animates the player's body: the mod's scripted
camera (head free, body locked, per-eye body) is what should carry it.

| # | Where | What | Input | Mod's verdict |
| --- | --- | --- | --- | --- |
| 5.1 | Intro: the trench (`Prefabs/anim/TrenchIntro`) | Scene with Campo, Cole, Matkovic, Montes; **player is an actor** (binoculars prop). Then kit = mortar only, and InputRestriction `3A43`: no fire, zoom, jump, stance change, reload, prone, melee, grenade, weapon change | none | Scene: generic, **check**. **Mortar carry: never run.** The game's own carry arms have to show; the mod's hands and gun logic meet a kit with one unmeasured item and no slot 1: **check first** |
| 5.2 | Intro: the wall (`Intro_LOG.txt:790`) | Prompt `ID_H_INT_SP_BANK_MOUNT_MORTAR`, enabled when the squad arrives. Starts `DeployMortar` (**player is an actor**, every input off). 9.25 s the shot's sound, 11 s the SCAR-H kit, 12 s the illumination round | Interact, r 2.0, 360 degrees, 1 use | Button as is. Scene: **check** (weapon switch in the middle of a scene) |
| 5.3 | Intro: over the wall (`Intro_LOG.txt:842`) | Prompt `ID_H_INT_SP_BANK_CLIMB_OVER`, 5 s after the squad is in place. Scenario `F672`, **player is an actor** | Interact, r 2.0 | Button as is. Scene: **check** |
| 5.4 | Assault | Free fight. 42 deadly mortar strikes on timers (`Assault_Mortars`, loops of 7 to 23 s) mark the wrong ground; out-of-bounds prefab with a 5 s warning ("stay on mission"). A Venom crashes on a 45 s sequence. M320 and AEK-971 on the ground | - | As any fight. Nothing forced |
| 5.5 | House: the blocked door (`Prefabs/Logic/BlockedDoor01.txt:122`, `:230`) | Prompt `ID_H_INT_SP_BANK_BREACH`, then the `PushVan` animation (**player is an actor**). 1.3 s later quick-time trigger `7A74B299` (E, `EIAQuicktimeInteractDrag` 0x3C): **mash, counted on release**, 6 steps, a 0.2 s reset after each; the sixth opens the door. No fail link | Interact, r 2.3, then E mashed | Prompt: button. Mash: QTE version 2 as built (one live trigger; a held grip taps every 130 ms, each tap is a press and a release). **AS IS, check** |
| 5.6 | House: the door that hits you (`House_LOG.txt:3311`, `Prefabs/anim/HitByDoor`) | Prompt `ID_H_INT_SP_BANK_BREACH` (enabled by a 4-input AND gate). The door flies open into the player: **player is an actor**, **pose forced to crouch** (`CPTForceToCroch`), a 4 s sequence with "GunDown" (no fire) and "GunUp", slow motion (down 1.0 s, up 0.3 s), an enemy's senses switched on | Interact, **r 1.0, 180 degrees** (must face it), 1 use | Button. **Check:** the forced crouch against the mod's stick stance (the mod must not think it is standing); the gun lowered while the hands hold it |
| 5.7 | Convoy (`Convoy_LOG.txt:358`) | `BradyBrief`, then prompt `ID_H_INT_SP_BANK_GET_IN`. `Mount_Dismount_Humvee_Player_Passanger`: **player is an actor**, mounted, riding and dismounting are three scenarios on the Humvee's transform. InputRestriction `CB11`: no fire, zoom, jump, stance, weapon change, reload, sprint; looking stays free. Sequence `1EA0` **36.7 s** drives two Humvees (water splashes), ends in a fade | Interact, r 2.0 | **RIDE.** Same family as the Rock and a Hard Place car and the Comrades drive: body is the game camera's, head free, body drawn per eye. Never run here: **check** (seated pose of the held rifle, the fade, no free hands) |
| 5.8 | Ambush (`Bridge_AMBUSH`) | New Humvee, the ride goes on (Sequence `BDD0` 69 s). `Convoy_ambush2`: RPG hit, **player is an actor** with its own transform, **slow motion** driven by a synced sequence (`7B81` to `SlowMotion 9A91`), InputRestriction `1BB9`. Checkpoint `AmbushStartSave`, the dismount scenario, input back | none | **RIDE + scene, check.** Slow motion is new for the mod: hands and reloads run on real time while the game slows |
| 5.9 | Bridge | Fight under the overpass, the hut (`BRIDGEHUTSAVE`), the top, the flank run. Out of bounds here is an invisible SVD shot. Three T-90s on sequences of 4, 29.9 and 31.9 s (`BMD_LOGIC`): "flee tank" | - | As any fight |
| 5.10 | Bridge: the rift (`Bridge_LOG.txt:122`) | After `POSTBRIDGESAVE`: prompt `ID_H_INT_SP_BANK_TO_CLIMB`. Scenario `2CCC`, **player is an actor**, input off till it ends. Then Sequence `EFF9` (10 s), "ExplosionTeleport", **fade out**, the M4A1 kit, the bridge unloaded | **Jump**, r 3.0, 360 degrees | Jump button as is. Scene and kit swap under a fade: **check** (the holster memo) |
| 5.11 | Passage (`Passage_CUTSCENE`, `TrappedByTank`) | Fade, the player **moved** to a new place and stood up (`CharacterStateTrigger B774`), scene with Campo, Montes, Matkovic and a red signal flare, **player is an actor**; movement off, looking free (InputRestriction `D16A`) | none | Scene: **check** |
| 5.12 | Plaza | Fight on the plaza, the roof (`SAMSITESAVE`, a HAWK site), the Javelin pickup, three T-90s | Javelin: aim held to lock | **Played 2026-12-09** with the game's own Javelin and `javelinlock 1` (the tanks down, hard); the picks and the lock by the tube fixed outside the game (section 12); the held Javelin off by default (section 4) |
| 5.13 | Plaza: the low wall (`Tank_LOG.txt:4110`) | Prompt `ID_H_INT_SP_BANK_CLIMB_OVER`, 3 s after its scene is ready. Advances scenario `CE8F` (Matkovic and the **player as actors**), input off till it ends | **Jump**, r 2.0 | Jump button as is. Scene: **check** |
| 5.14 | Plaza: ladder and window (`Prefabs/anim/ClimbingBankEntry`, `BankEntry_Ladder`, `Tank_LOG.txt:4058`) | Matkovic is boosted up and drops a ladder (a 20 s delay). **The ladder is climbed by holding forward:** trigger `1B3E782F` reads **Throttle** (0x00) as a value, integrates it and drives the climb animation's time. No fail, no time limit. Then prompt `ID_H_INT_SP_BANK_JUMP_IN_WINDOW`, enabled 16 s after its start. InputRestriction `E1C9` leaves throttle, jump, reload and weapon change free | Left stick forward (analog), then **Jump**, r 2.0, **180 degrees** | The grips don't answer Throttle (`KeyOf(0x00)` is 0), and need not: the walking stick is the game's throttle. **Check** that the stick still reaches the game while the game holds the camera (the W fallback counts too) |
| 5.15 | Bank: the bathroom (`Bank_BATHROOM.txt:570`, `Prefabs/anim/ToiletFight`) | On entering: InputRestriction `D9E3` (no fire, zoom, weapon change, reload, melee, grenade; walking free). 5 s later the **knife is forced into the hand** (slot 7). A soldier bursts in; Matkovic, the guard and the **player are actors**. **Fist fight** on the shared `QuickTimePrefab`, started 0.15 s into the scene, stopped when it ends. PC keys [web]: **E, then left mouse**. `Failed` goes to the level's fail logic: **mission failed, checkpoint reloaded** [data] (the wiki speaks of a second chance [web]) | the awaited key only | **FIGHT.** `qtefight.h` reads the one awaited key. Proven with the test grip (The Great Destroyer); **real grips failed on Swordbreaker 2026-11-19**, fix in work. The trigger and the use button answer too. The knife forced into the hand: the mod's hands with slot 7: **check**. Since 2026-12-09 (the owner's run): the knife stays in the hand after the fight till either hand puts it back at the left rib cage, or the free hand draws the M4A1 at its shoulder (section 11) |
| 5.16 | Bank: the atrium guard (`Bank_SNEAKATTACK`, `Prefabs/anim/BankKillPlayer`) | A guard with his senses off and no melee target. Inside a zone near him the shared `PlayerFireCheck` logic opens the scripted kill on **Fire**: `SP_Bank_SFX_Stealth_Kill`, every input off, **player is an actor**. If the player's **flashlight is on** while looking at him (LookAt, 15 degrees), he wakes up and fights. Killing him any way also moves on (his `OnKilled` feeds the same gates) | **Fire** (the trigger) in the zone | Not a quick-time trigger and not a prompt: the trigger pull is the input. Walkthroughs call it the knife (F) [web]. **Check:** the gun must not also fire, the scene's body |
| 5.17 | Bank: the atrium, regroup | Fight (waves counted by kills), the M98B, a supply crate. Leaving back through the bathroom is a 1000-a-second damage area. `LobbyBrady` scene with Brady, Campo, Montes (the player is not an actor) | - | As any fight |
| 5.18 | Vault: the rappel (`Prefabs/anim/RapellScene2.txt:487`, `Vault_DESCENT.txt:719`, `:734`) | Prompt `ID_H_INT_SP_BANK_TO_RAPPEL`. 0.5 s later input off for the scene (**player is an actor**: rope, carabiner, a flashbang). Two quick-time triggers, each enabled by its own scene event, one live at a time, each disabling itself on the press: **Space** (`EIAQuicktimeJumpClimb` 0x40, `61E404C1`) and **left mouse** (`EIAQuicktimeFire` 0x3D, `CFCA2683`). The left-mouse press also saves checkpoint `Shaft`. **No fail link read.** Input back 7.8 s after a scene event | Interact, r 2.0, **180 degrees**; then one press each | Prompt: button. Presses: QTE version 2 as built (single triggers): a grip answers each. **AS IS, check** |
| 5.19 | Vault: the fight | Enemies down the corridor, the M1014, a blasting cap, a 50-a-second damage area | - | As any fight |
| 5.20 | Vault: the lid (`Prefabs/anim/VaultScene.txt:533`) | Prompt `ID_H_INT_SP_BANK_HELP_LIFT_THE_LID` once the squad stands at the crate. Scene (**player is an actor**), a camera shake, fade, every input off (`Vault_END`), 4 s later the next level loads | Interact, r 2.0 | Button. Scene: **check** |

Counted: 9 prompts in play (6 on Interact, 3 on Jump), 1 fist fight, 3 standalone quick-time
triggers (E mash, Space, left mouse), 1 analog climb, 2 rides, 11 scenes with the player's body
animated, 2 fades with the player moved, 1 forced crouch, 1 forced weapon (the knife), 2 slow-motion
moments.

## 6. Other things a VR player meets

- **No crawl, no real ladder, no swimming.** Every climb is a scene started by a prompt; the one
  "ladder" is the analog scene of 5.14.
- **Forced stances:** crouch at the door (5.6); "stand" set by the game when it moves the player
  (5.8, 5.11) and when it forces the knife (5.15).
- **Timers:** none on the player except the out-of-bounds warnings (5 s) and the deadly mortars of
  the Assault. The bathroom fight is the only timed input that fails the mission.
- **Night:** the first half is dark, lit by illumination rounds; the laser on the 870 and the weapon
  lights are the level's own answer. The mod has neither looked at.
- **The flashlight** matters once (5.16): the kit has none; an AKS-74u with a weapon light does.
- **Quick-time triggers in free play:** the bathroom fight is stopped at its scene's end, the other
  three disable themselves. So no trigger should stay live between scenes (the "open risk" of
  `qte-trigger-list`): **check** with qtepeek at the bathroom's exit.
- **Rebinds:** a Battlelog thread says the bathroom fight broke with melee rebound from F [survey].

## 7. What is missing, as a list

"Blocks" = the player is forced through it and the mod has nothing proven for it.

| # | Kind | Item | Where | Effort | Blocks |
| --- | --- | --- | --- | --- | --- |
| 1 | gun | SCAR-H as a held gun (frame, magazine by button and hand, charging handle, recoil recorded) | Kit primary, sections 2 to 5 | Large (a new rifle, measured like the Mk11) | Yes |
| 2 | scope | ACOG as a `kHeldSights` row (on the M4A1 and the SCAR-H) | Kit primary both halves | Medium (the M416's ACOG lens and marks exist) | Yes |
| 3 | launcher | FGM-148 Javelin: held, lock by held aim, its sight picture, reload, holster | Plaza, three T-90s | Large | Yes, unless the marines' Javelin is seen to finish the tanks. 2026-12-09: passed with the game's own Javelin and `javelinlock 1`; build 1 of lane-javelin-1209 (the picks, the lock by the tube, its lines) done outside the game, build 2 (its body, free hands, holster) next: section 11 |
| 4 | other | Mortar carry at the start (the game's own carry, the mod's hands out of the way) | Intro | Small if it only needs a look, medium otherwise | Yes, until seen |
| 5 | gun | 870 MCS as a held gun, pump by hand, shells by hand | Kit secondary, whole mission | Large (the M1014's shell loading helps) | No (the primary is enough) |
| 6 | ride | Humvee ride and ambush in slow motion, never run | Convoy, Ambush | Small to check, medium if the seated hold or slow motion need work | No, expected to work |
| 7 | qte | Bathroom fist fight with real grips (the fix in work) | Bank | Shared with Swordbreaker | Yes until the fix is in main; the trigger and Y are a way round |
| 8 | qte | Blocked door E mash and the rappel's two presses: built, unrun on this level | House, Vault | Small (a run) | No |
| 9 | prompt | Reach-and-hold-grip for this level's prompts, the three on Jump too | 9 places | Small to medium | No (buttons work) |
| 10 | other | Ladder by the stick while the game holds the camera | Plaza | Small (a run) | Yes if the stick doesn't reach the game there |
| 11 | other | Forced crouch at the door, forced knife in the bathroom, the kit swap under a fade | House, Bank, Bridge | Small each | No |
| 12 | other | Atrium guard: trigger pull starts the scripted kill | Bank | Small (a run) | No (he can be shot) |
| 13 | gun | M98B: bolt by hand, magazine (held: built offline, section 8; its bolt by hand not wired till measured) | Bank atrium pickup | Large | No (optional) |
| 14 | scope | Ballistic scope 12x for the M98B (its row built, its lens waiting for the eye), its bipod (studied) | Bank atrium pickup | Medium | No |
| 15 | launcher | M320 standalone (in slot 0 or 1) | Assault pickup | Medium (the under-barrel one exists) | No (optional) |
| 16 | gun | PKP as a held gun, belt by hand | MG nests' drops | Large (the M240 and M249 blocks help) | No (optional) |
| 17 | other | Laser on the 870, weapon light on the AKS-74u | Kit, drops | Small each | No |

## 8. The kit's guns in the hands (2026-12-02, offline; nothing run in the game)

Built in branch `lane-guillscar-1202` from the game's own files (`docs/research/scar-h.md` has every number, the data steps and the runbook).
Each new thing is off by default; this level's run must measure and prove it before it goes on.

| Gun | In the hands | Its switch | What the Guillotine run must prove |
| --- | --- | --- | --- |
| SCAR-H + ACOG (kit slot 0, `SaveAfterWall` to the bridge's rift) | **Built** as a held gun (`src\scarhrows.h`): its draws (15030/0, rounds 312/15030, depth 15342/15342), the KH2002's layout of bones, its magazine by X or straight down by hand (6.0 cm to clear), its bolt held open on an empty magazine (the release on its left, or the handle), its charging handle a knob on the LEFT drawn straight back (11.0 cm), either hand, its spread, casings, loose magazine, body, shape, clips; palms learned in play (the M4A1's rest a stand-in: the same grip), zoomed eye refused, kick a physics placeholder. **Its magazine, bolt and handle by hand are refused in code** till its own reloads are recorded and its hands fitted (`scarhrows::kReloadMeasured`): with `scarh 1` its reload is the game's own till then | `scarh 1` (off: the game's own SCAR-H, unknown to free hands, holsters and pickups too); the test word `unfitted 1` works its reload by hand on stand-in hands for a scripted test | its draws and dump bytes, its palms, its zoomed eye through the ACOG, its kick and whether the game cycles its handle at each shot, its own reloads (the magazine's way, the hand on it, the thumb at the release, the handle at the empty reload's start): `scar-h.md` 10.2; then the films of 10.3 |
| Its ACOG | **Covered already**: the ACOG row (`src\acog.h`) is this socket's two meshes, 4x, ZoomRenderFov 15; it goes to the held gun drawn last | with `scarh 1` | the lens on the held SCAR-H, its chevron on the hits (10.3 step 3) |
| M4A1 + ACOG (after the rift, `PassageMiddleSave` on) | **Covered already**: a held gun since Swordbreaker; its ACOG socket names the same meshes, 4x, 15 (its M16 front sight with it rides the gun) | none (on) | the lens on the held M4A1 (10.3 step 3); never-break (10.3 step 7) |
| 870 MCS + laser (kit slot 1, the whole level) | The 870 itself: `docs/research/r870.md` (`pumpbyhand 1`). Its laser: **studied, not built** (`scar-h.md` section 6): the module, rail and 1.4 m beam are meshes on its root and ride the held gun; the dot is a spot light on the game's own gun, on its irons' line, so it lands 30 to 50 cm above the held gun's line | `pumpbyhand 1` | the beam riding the gun, the dot against it, the light key (r870.md 7.3 step 3) |

**The side handle family** (the plan's SCAR-H, F2000, PDW-R, USAS-12): their handles are each gun's slide bone, all drawn straight back (handmag's
lever block, as it is, for the SCAR-H's, the F2000's and the USAS-12's single knobs); but none of the three shares the SCAR-H's reload (their own
empty reloads rack their handles, no hold-open; the SCAR-H's closes its bolt with the release) nor its magazine block, and none is in this level.
Their handles' numbers are in `src\sidehandles.h` for their own levels (`scar-h.md` section 4). **Not whole yet:** the PDW-R's bar stands out of
both sides and the lever block has one knob; a knob for each side is an open item (build it now or with the PDW-R in Kaffarov).

**The M98B** (the bank's atrium pickup; built offline 2026-12-02 in branch `lane-turnbolt-1202`, `docs/research/m98b.md` has every number, the
data steps and the runbook): a held gun behind weapon.txt `m98b 1` (off: the game's own M98B, unknown to free hands, holsters and pickups): its
draws (17274/0, rounds 552/17274, depth 17826/17826), its bolt and handle one bone out of the right, its ballistic scope's row (the game's 10.28x,
its lens refused till its zoomed eye is measured), its flash suppressor's muzzle, its scatter row, shape, body, kick placeholder and six clips; its
palms learned in play. With `m98b 1` its bolt and reload are still the game's own: the turn bolt by hand (lift, back, forward, down, either hand:
`src/turnbolt.cpp`) is built and tested offline, not wired into play till a recording measures its lift and travel (the game's files carry its
bolt's clips, but as compressed curves the mod's tools don't decode). The M40A5 and the SV-98 share the mechanism (`src/turnbolts.h`): one module,
their numbers checked against their meshes for Night Shift and Kaffarov. Where the run must take it and what it must record: `m98b.md` section 11.
Brought up to main 255f78a the same day (section 9's launchers first): its name row is 22, after the Javelin's 20 and the standalone M320's 21, and
its opt-in value 5; the data steps of both lanes run in one order, `m98b.md` section 10.1.

So section 7's items 1 (the SCAR-H), 2 (the ACOG on the held M4A1 and SCAR-H) and 17 (the 870's laser, studied) are done offline; item 5 (the 870)
was built on 2026-11-25 (`r870.md`). The Javelin, the mortar carry and the rest of section 7 are other lanes'.

## 9. The launchers and the mortar (lane guilllaunch, 2026-12-02)

Built from the game's own files on a branch from main d1aa118 (brought up to main 96ba2a3 the same day, after section 8's SCAR-H), behind
weapon.txt words that are off without their lines; **none of it has run in the game.** The notes: [../javelin.md](../javelin.md) (the Javelin
and the standalone M320, their data steps and the run's runbook) and [../m224-carry.md](../m224-carry.md) (the mortar). Corrections to this
survey from the files: the Javelin's mesh is rigid (one bone: nothing comes off it in its 3 s reload) and its tube points 14.3 degrees above
its CLU's sight line in the game's own model; the standalone M320's bore lies 1.5 cm left of its grip.

| # (section 7) | Item | State |
| --- | --- | --- |
| 3 | Javelin | `javelinbyhand 1`: held, the game's own arms on its two handgrips (placed by its rest learned in play), its missile from the tube's front opening, its count and reload the game's, its kick a placeholder (none in the hands under the shipped recoil.txt's `gun Javelin 0`, as the other launchers'). `javelinlock 1` (or with javelinbyhand): its lock by the aim with no zoom (its unzoomed slot given its zoomed LockOnRadar while it's in the hands, put back after; looked for afresh after a death or a checkpoint). Since build 2 (2026-12-09, section 12) its own loose body (a launcher's hull of 64 points) gives it free hands: either hand on its own grip, handed over between them, let go (it falls and rests by the physics alone, the owner's ask of 2026-12-09: most often upside down leaning onto its left side, or on its right side with the CLU up; javelin.md 10.1), taken up, put away by hand behind the neck (the 870 at the left shoulder) and drawn by either hand: **javelinbyhand stays out of the owner's and players' weapon.txt till that is filmed** (javelin.md 7.5, 8.9); the owner's own try is the game's own Javelin with `javelinlock 1` alone. No CLU picture till its zoomed eye is measured. The kit's NoJavelin: the game's switch, the data put back. Since 2026-12-09 (section 12): the held aim along the tube while no CLU picture, the lock given only while the game aims along the tube, the launcher pick raising it |
| 4 | Mortar carry | No change: the game's own carry arms (a gun the hands don't know), every rule of the mod checked safe for the kit (m224carrytest); the set-up prompt answered by the left grip's click (or Y); the SCAR-H kit mid-scene on no shoulder (`kitguns none`). A carry in the hands designed, not built (needs its carry recorded) |
| 15 | M320 standalone | `m320alone 1`: held, either hand, a loose body, its collision shape made on the player's PC at rest (a recipe as the 870's), holsters by hand, its count and reload the game's, its kick its own recoil row's (design 6's 4 cm and 6 degrees, a placeholder till R8 records it). Its break-open by hand refused till its own reload is recorded (R8); the underbarrel M320 on Rock untouched (its recoil row its own by name, its recording as before; a recoil.txt `gun M320` line still reaches it) |

The run's checks, in javelin.md section 7 and m224-carry.md section 4: the Javelin at `SAMSITESAVE` (R1-R7), the M320 at `SaveAfterWall`
(R8-R9), the mortar at `SaveBeforeIntro` (R1-R6).

## 10. The canal stall and `corpse_seconds=600`, this PC's and every player's (2026-12-02 night, lane-next-1202; read only, nothing changed)

The Guillotine run stalled after `CanalEnd` in both launches (build\handover\GUILLOTINE_RUN_2026-12-02.md, parts 3 and 4; the
critic's break 4). This PC's `build\bf3vr.ini` has `[world] corpse_seconds=600`, **and so does every release zip**:
`release\settings\bf3vr.ini` line 103 has said `corpse_seconds=600` since ebec50c (2026-11-14), so every release since
v0.1.1, v0.1.16 (a17eb6f) included. `tools\package.ps1`'s `ShippedIni` copies every line of that file into the zip's
`build\bf3vr.ini` (it only forces god mode on, swaps the dev_keys comment and drops lines that name a drive or the user), the
GitHub release workflow passes it `-SettingsFrom release\settings`, and README's feature list says "Bodies stay ... 600 here".
0 is the mod's default only when the line is missing (`src\config.cpp`: the game's own times, 15 s for most soldiers, 30 for
the player), and nothing rewrites the line at launch (`tools\*.ps1`, `src\bodies.cpp`). (This section's first reading said
players had 0. That was wrong: the review of lane-next-1202, its fourth finding.) **Answer: yes, it can cause that stall, and
it is the most likely cause found.** Not proven in the game.

What the setting does (`src\bodies.cpp`, once a second, campaign only): it raises every soldier's `TimeForCorpse` in the
game's server table (each soldier type's health module data, and each already-spawned soldier's own copy) to 600 s: a dead
soldier's body, the entity itself, stays 10 minutes before the game removes it. The run saw it at work: the soldier table at
the trench grew about 10 bodies a minute (52 soldiers with 27 dead at 14:23, 91 with 66 dead at 14:27), and the pile of dead
marines appears only with it (the critic).

Where the run stopped (part 4, from the level's own data, `Assault_SCM` / `Assault_LOG` / `Assault_SUB`): after `CanalEnd`
the gate **29B01995** waits for the MG nest gunner's death. Its In is the gunner's every death (the prefab's ungated event
-808218397, `Assault_SUB` member 616); it is opened by FE59027E (the marine 1CDECED5 reaching the canal's end with the player in
the trigger A811E7F5); its Out cancels the gunner's auto-spawn and sends the marines on. The gunner is
`Levels/SP_Bank/Prefabs/Logic/EnemyNestGunner` (1BB82B15 at (-1034.3 146.7 -328.7)), whose spawner (480D1746) is:
`InitialAutoSpawn False`, **`AutoSpawn True`, `SpawnDelay 0.0`, `MaxCount 0`, `MaxCountSimultaneously 1`**,
`TryToSpawnOutOfSight True`; the level spawns him once (91C6EEF3's impulse) and the spawner brings him back after each death.

So the level counts on a gunner being alive when the gate opens, or coming back soon after: a death before FE59027E (the
marines shoot him while the player is still on the canal's slope, as both launches had it) is lost at the closed gate, and
only a later gunner's death opens the way on. **With at most one of his spawner's soldiers at a time, a dead gunner's body
lying 600 s instead of 15 s holds his next life back for up to 10 minutes** (a spawner counts the soldiers it made while their
entities exist; a body is that entity till its time runs out). That is the run's picture exactly: once FE59027E had fired, no
enemy soldier was alive in the table in either launch, turning away 8 s (his spawn wants to be out of sight) spawned none,
the four bodies on the platform beside the nest stayed, and the level waited. With 0 (the game's own time) he would be back
about 15 s after his body went (when the player looks away), and his death after the gate would open it.

**Campo's squad at the wall** (part 3's first reading) is not the gate: part 4 traced every canal order to the one marine
1CDECED5 (`MaxCount 1`), and the squad's three (slots 3, 5, 7) are in none of them. The setting doesn't hold the squad;
the climb scenario's hand-over of them is a scene's (not replayed by a checkpoint load).

**What a player gets**: the same 600 as this PC. So if the gate theory holds, **every player who reaches CanalEnd** waits up
to 10 minutes for the nest gunner's next life (and only while looking away from his nest), or takes it for a stall and quits.
Nobody has reported it yet.

**The check that settles it, and the shipped value with it** (the critic's next-session step 2): back up this PC's
`build\bf3vr.ini`, set `corpse_seconds=0`, load `build\saves\og_CanalEnd_2026-12-02i`, enter A811E7F5 at its north end
(-1059.5 137.9 -297.3), and read whether the nest gunner (1BB82B15's soldier) is alive before and after FE59027E; with him
dead before it, turn away and count the seconds to his next life (about 15 s expected), kill him, and watch for marker
6D7ABD62 and `SaveInHouse`. Then the same with 600 for the contrast (his next life up to 10 minutes after his death, if at
all); put the owner's `bf3vr.ini` back (its SHA1 4C4CC0BD).

**What follows, before the next release:**
- **0 goes on and 600 stalls** (the theory holds): the shipped value changes. Either `release\settings\bf3vr.ini`'s line
  becomes `corpse_seconds=0`, or 120 or less (the gunner back within 2 minutes at the most, the bodies still kept a while), or
  `src\bodies.cpp` leaves the game's own time to the soldiers whose spawner allows one at a time (`MaxCountSimultaneously 1`,
  the nest gunner's: a code change with its own check in the game). Either way: a CHANGELOG line, README's "600 here" made
  true, and a line for players on v0.1.16 or earlier (the release notes and Discord): "If Operation Guillotine stops after
  the canal (no enemy comes and your squad waits), open build\bf3vr.ini, set corpse_seconds=0 under [world], and load the
  last checkpoint, or wait up to 10 minutes." Whether this PC goes to 0 or a shorter time as well is the owner's call (600
  has been his since the bodies were built, 2026-10-30).
- **Both go on**: the theory is wrong. Write down what held the level in the run instead (part 4's next reading); the shipped
  value stays.
- **Both stall**: not the bodies. The same: find what holds it, and the shipped value stays.

## 11. The bathroom's knife and the left rib cage (2026-12-09, lane-knifeholster-1209; offline only)

The owner played the mission from beginning to end on 2026-12-09 (the Steam Frame). Of what still went wrong, the knife came first: in the
bathroom (5.15) the game forces the knife into the hand for the fist fight, and after it he wanted to take the knife from whichever hand held it and
put it back in a holster, and he moved that holster from the left hip (2026-11-30) to the **left rib cage**. Built as `docs/research/knife.md`
section 8 describes, on by default for every player:

- **In the scene:** the knife forced in the right hand, the game's own way; the fight's squeezes at the rib cage do nothing, quietly (no double
  click: a refusal line once a second), so they never fight the quick-time grips. Nothing of the mod's switches the weapon in a scripted moment.
- **After it:** the knife stays in the right hand (no switch back of the mod's; the game's own, if it ever made one, is followed). Then any of:
  the left hand's squeeze at the left rib cage takes it (the left trigger attacks with it, the left controller aims it); the knife's hand opened at
  the rib cage puts it back (key 1: the M4A1, as the holsters bring it: held before the scene, into the hand; put on the right shoulder before, still
  there); either hand's squeeze at the right shoulder draws the M4A1 into that hand, the knife's own right too (`knifeshoulders 1`, the default:
  his right hand squeezed there at 06:44:54.655, and the lane's first default, the hand without the knife only, refused it); the knife goes away.
  Inside the scene's 2 s end window too: the knife's own switch is not taken as a new life (`knifehip::ArrivalNewLife`), so the M4A1 isn't pushed
  into the right hand as at a spawn; held in the left before the scene, it comes back into the left (the hand of free hands' last awake frame,
  whatever its age, since the knife came in a scripted moment).
- **The fight's end: still open.** In his run the hands' draws were placed **in the right eye alone** in the fight's last seconds with the scene's
  camera still up (`Hands: draws placed for the left eye 0, the right eye 12`, then 18, 18, 12, 6, at 06:44:45-49; 12 and 6 at 06:44:31-32), most
  likely the glitch he saw as the knife "trying to render" at the end. Not found nor fixed yet: from the knife up in the scene till 2 s after its end
  the log now counts every placed draw by eye and by what it draws (`Scene draws: ...` once a second, `Knife: the scene's watch over, ...`), and the
  knife back in the hand says how long after the end it came and how its frames went (`Knife: in the right hand, N ms after the scripted moment
  ended (...)`). His next run through the bathroom names the draws; the fix follows (`knife.md` 8.5).
- **Offline:** knifetest H20 (this bathroom, the BankKit: M4A1, 870, M67, knife), H22, H25 (his reach at 06:44:54 by the knife's right hand: the
  M4A1 drawn) and H26 (a left-handed player's M4A1 back into the left); holstertest KG6b and KG6c (the M4A1's arrival after the put-back, put away or
  held before). Not run in the game: no save of this PC's is before the bathroom (`og_POSTBANKSAVE_2026-12-09` is after it,
  with the same kit: the headless rounds `kniferibtest 1`-`6` run there, `knife.md` section 8.9). **check** in the owner's next run through the
  bathroom: the lines above, the knife in the hand after the fight, the put-back and the M4A1 back.

## 12. The Javelin on the plaza, played (2026-12-09), and build 1 of lane-javelin-1209

The owner played the plaza on the Steam Frame with the game's own Javelin and `javelinlock 1` (his weapon.txt): the tanks went down and
the kit's NoJavelin came at 06:41:13.741, but "Man, this is really difficult. I'd rather just have the Javelin implemented into VR." His log
(javelin.md 8.1): the game's own Javelin locked along his right controller's aim, not his head's; 8 trigger pulls and the locks and launches
went unlogged; the launcher pick at 06:35:31.704 raised the 870 MCS (slot 1) and no button brought the Javelin (slot 5) back, so he loaded the
last checkpoint to take it again; the frame rate fell to 40-50 from 06:34:03 to 06:36:30 (the scene, not the lock: javelin.md 8.6).

Built outside the game on lane-javelin-1209 (from main a27ae87; **none of it run in the game**; javelin.md section 8 has it whole, with the
runbook for the main session, R-0 to R-7, and the owner's checks):

| Item | State |
| --- | --- |
| The picks (on for every player) | The launcher pick (the D-pad, the trackpad, Y held from the rifle) raises the launcher you carry; with none, your second gun: on the plaza the Javelin, never the 870; the rifle's pick pressed twice within 0.5 s with the M4A1 in a hand brings the 870 (a second apart, or with the M4A1 put away, it stays the M4A1); Y held goes round the three, the M4A1, the Javelin, the 870 (the Quest's only pick). Every other mission's picks as before (knifetest S12 on thirteen kits, S13, holstertest KG8) |
| The lock by the tube | `javelinlock 1`'s no-zoom lock given only while the game aims along the tube: withheld with no hand on it, with the head's aim, past the aim's limit (27 of 30 degrees, back within 25), with no look written; given again after 250 ms. The held Javelin's aim line the tube's while no CLU picture is drawn |
| Its lines | The lock given, withheld (why) and given again; each press of Fire with a round in it; each launch of the game's own Javelin; each pick, naming the gun and why. The lock gained and lost (what, how far) is built and waits for M1: `javelinlockwatch 1` logs the game's lock data to measure it; once measured every player's, its holder found by Route 1 alone (no walk of memory) |
| The lock's tones | The game's own, if it plays them with no zoom: unproven (M2). If it plays none, the mod plays the game's own two waves while it holds the Javelin (built, off till M1 and M2: javelin.md 8.5). M1 and M2 are preconditions of `javelinbyhand`'s flip |
| The frame drop | Not the lock (javelin.md 8.6) |
| What the plaza needs | `javelinlock 1` in a player's weapon.txt (the release has none): the README says so. Whether the no-line case gives the lock to the game's own Javelin is the main session's decision (javelin.md 8.3) |
| `SAMSITESAVE` | None yet in `build\saves`: the runbook's R-0 gets one from his next play |
| Build 2 (same branch, built 2026-12-09) | The held Javelin's loose body (64 hull points; since 2026-12-09 it falls and rests by the physics alone, no rule turning it, at rest only with its middle over what it touches), its collision shape (5 mm cells, made on each PC, read off the drawing thread), free hands for it (either hand on its own grip, handed over as one lets go, a squeezed trigger firing only once let off), put away by hand behind the neck with the 870 at the left shoulder and drawn by either hand, film round 15 (javelin.md section 10). Not run in the game; pictures of its rests for the owner before it merges (one of each kind, made again 2026-12-09); then R-5's film and the flip of `javelinbyhand`'s default (javelin.md 8.8, 8.9) |
