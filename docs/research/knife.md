# The knife: its Fire prompts, its holster at the left rib cage, the swing, B for the knife and the claymore, the knife in the hand

Written 2026-11-25 (THE KNIFE: `docs/research/missions/PLAN.md` A14 and B7, `docs/research/missions/uprising.md` items 4 and 11, Night Shift's
E7); the hip, the swing and the stealth kills added 2026-12-02 (the owner's decision of 2026-11-30: the knife at the LEFT HIP / WAIST, grabbed there by
either hand and put back by letting go there; a regular swing hits through the game's own melee; the stab at Uprising's bazaar door and the stealth
kills must work; the enemy's body moving with the knife waits until every level works); settled after two reviews the same day (the trigger's press
point kept apart from the grips' tap, B off by default, the hip reached across in front of the belly and yielding to a gun on the floor, the reach
back into the hip no swing, the left-hand knife aiming with the left controller: section 2.8). The knife in the hand added 2026-12-02 (section 4:
Uprising's run measured the knife's draws, frame bone and slash; built and off, `knifehand`); its second session's defects traced and its hold taken
on the game's palm from that session's recording the same day (section 4.8), then settled after that work's review (section 4.9: the gun guard only
for the player's own draws, the wait for a first pair limited, the runbook's films timed by the log, the arms checked first, the stab's scene filmed).
**Built and checked offline only; the knife in the hand has been run in the game once (the second session, with the old wrist anchor); nothing of
sections 4.8 and 4.9 has.** The owner's own look at the knife in his hand (2026-12-02 ~17:30) and his knife design (~17:35) are section 7: the knife in
the hand ON by default, its fingers firm, held still through the game's attack, and real-time swings, world impacts and the sneak takedown behind
`knifestrike` (off), settled after two reviews the same evening (section 7.9). Section 7 supersedes what the earlier sections say about the knife in
the hand being off. **On 2026-12-09**, after playing Operation Guillotine from beginning to end, the owner moved the knife's holster from the left hip
to the **LEFT RIB CAGE**, on for every player, either hand drawing, taking and putting back the knife (section 8: built and checked offline, not yet
run in the game). Section 8 supersedes what sections 2.3, 2.7, 3, 5 and 6.3 say about the hip and `knifehip 1`. **The same day**, with Comrades
played as Dima, his machete (slot 7) was made the knife's equal: in either hand, its own hold fitted offline from that level's recording, drawn, taken
and put back at the same left rib cage, its swing the knife's (section 9: built and checked offline, not yet run in the game, **off for players till
the owner approves its pictures**: one constant, `kniferows.h kMacheteApproval`; weapon.txt `machetehand 1` films it). Section 9 supersedes what
sections 4.6, 6, 8.3 and 8.10 say about the machete. Tags: [data] the game's data (the
Venice-EBX dump, a local copy), [files] the game's own files read with `gamesounds --mesh`, [game] measured in the game, [owner] the
owner's own settings file, [code] the mod's source.

## 1. What the game does

| What | Numbers | Source |
|---|---|---|
| Uprising's stab | a scripted prompt (ServerInteractionEntity) `ID_H_INT_SP_EARTHQUAKE2_STAB`: InputAction **EIAFire**, UseWithinRadius **1.5 m**, UseWithinAngle **180**, MaxUses **1**, HoldToInteractTime **0** (a press), at **(-141.90, 65.98, -103.33)** facing +x | [data] `Levels/SP_Earthquake2/Bazaar_LOG.txt:3312` (entity `834B31D9`) |
| The guard it kills | spawns at **(-141.42, 64.32, -103.37)**: the prompt's point is 0.48 m behind him (west) at **1.66 m** over his feet, his neck | [data] `Bazaar_LOG.txt:431` (CharacterSpawnReferenceObjectData `35A4`) |
| What the stab does | OnInteraction: `Prefabs/anim/UnarmedStealthKill` (first person, the guard its second actor), the kit `UsHumanSpSoldier_SP_Earthquake2_Silenced` (AKS-74u slot 0 with suppressor, Kobra and light; M67 slot 6; knife slot 7), the other guards' senses on | [data] the bazaar's event graph (`scratchpad\missions\uprising\s_Bazaar.txt`) |
| Its window | entering the box `9BE4DFA6` (centre (-142.63, 64.98, -103.57), half extents 1.94 x 2.08 x 3.96 m: from x -144.57 on, coming from the door) starts a **4.0 s** delay (`Delay 022C`); walking on past the guard into the polygon `8F9ED116` (x -142.9 to -138.6 round him) ends it at once. Either way the prompt is switched off and the guards wake | [data] `Bazaar_SCM.txt:840` (GeometryTrigger `4EFF`), `:600` (`0F9D`), `Bazaar_LOG.txt:3710`, `:4840` |
| Its time to answer | the prompt comes up only within 1.5 m of its point, about 1.2 m into the box: at a crouched walk (about 1 m/s) **about 3 s** of the 4 are left to answer | from the two rows above [inferred] |
| Before it | the knife is the kit's only weapon, in **slot 0** (`PlayerUnarmed`, `UsHumanSpSoldier_SP_Earthquake2_Knife`: WeaponSlot_0, active). The bazaar's door: `ID_H_INT_SP_EARTHQUAKE2_OPEN`, EIAInteract, 2.0 m, any angle, once: the player immortal, a save 0.15 s later, `Prefabs/anim/Bazaar_OpenDoor` | [data] `PlayerUnarmed.txt`, `Bazaar_LOG.txt:3261` |
| "SECURE A WEAPON" | a check every 0.1 s that the knife is still in hand (CharacterStateTrigger `E17E`, Weapon `Weapons/Knife/Knife`); the first "no" completes it | [data] `Bazaar_SCM.txt:2` |
| Night Shift's stairs guard | `ID_H_INT_SP_SNIPER_STEALTH_KILL`: EIAFire, **5.0 m**, 360, once, off at the start; the knife forced 0.5 s before it opens (active slot 7); about 3 s to pull, then death | [data] `Levels/SP_Sniper/RocketApartment_Logic.txt:1891`; `docs/research/missions/nightshift.md` |
| Guillotine's atrium guard | no prompt: inside a zone near him the shared `Gameplay/Logic/PlayerFireCheck` enables two input triggers, **EIAFire** (then a check of the weapon in hand: `Weapons/Knife/Knife` is the "right weapon", anything else the "wrong weapon") and **EIAMeleeAttack** (F: always the right one); the right one opens the scripted kill (`SP_Bank_SFX_Stealth_Kill`, every input off, the player an actor). The same check watches Night Shift's five stealth stretches, where a shot (the wrong weapon) alerts | [data] `Gameplay/Logic/PlayerFireCheck.txt`; `docs/research/missions/guillotine.md` 5.16, `nightshift.md` |
| The campaign's stealth kills | three scripted ones, each its own first-person animation bundle: `b_SP03_Sub_unarmedstealthkill` (Uprising's stab), `b_SP05_Sub_bankstealthkill` (Guillotine's atrium), `b_SP08_Sub_knifesteathkill` (Night Shift); 17 interaction prompts on EIAFire in the campaign's levels, none on EIAMeleeAttack | [data] `Animations/AntAnimations/`; `git grep "InputAction EIA" Levels/SP_*` in the dump |
| The knife's own attack | `Weapons/Knife/Knife.txt`: FireInputAction **EIAFire**, single fire, RateOfFire **175** a minute (one attack every **0.343 s**), the hit an instant one **0.3 s** in (SpawnDelay), **100** damage (StartDamage, no fall-off within 100 m), its reach about **1.8 m** from the camera (InitialSpeed 1.8 m/s, TimeToLive 1.0 s), DeployTime **0.5 s**; MeleeWeaponData UseCannedAnimation True, UseSphereDamage True | [data] `Weapons/Knife/Knife.txt` |
| The soldier's own melee (takedowns) | the campaign soldier has the same melee entity as multiplayer's and the AI's: `Characters/Soldiers/SpSoldier.txt` MeleeEntityData, CommonData `Characters/Shared/AnimationConfig/MeleeCommonSettings`: MeleeAttackDistance **2.7 m**, MaxAttackHeightDifference **1.2 m**, InvalidMeleeAttackZone **150 degrees**, KillDamage **100**, KillDelay **1.0 s**, MeleeEndDelay **4.0 s**; the campaign soldier's input restrictions keep MeleeAttack and SelectMeleeWeapon on. Twelve first-person takedown clips, four sides by three stances (`weapons-catalog.md` 4.10.9) | [data] `SpSoldier.txt:1561`, `MeleeCommonSettings.txt`, `MpSoldier.txt:1802` |
| The campaign's other prompts on Fire | Semper Fidelis's `ID_H_INT_SP_FINALE_FIRE` (4.0 m) with the train's pistol up; the jet's cannon (300 m). Never a melee weapon's | [data] `Levels/SP_New_York/TrainRide_LOG.txt:5259`, `Levels/SP_Jet/Logic.txt:249` |
| EIAFire | the enum's 7: the QTE reader's Fire 0x07, the game's input state's analog action 7 | [code] `src/qtelist.h` (read in the game 2026-11-18) |
| The knife's slot and key | `Input/SoldierWeaponSwitching.txt`: EIASelectWeapon7 to **wsMeleeWeapon** (slot 7); the Win32 map binds ConceptSelectInventoryItem7 to **key 6** (DirectInput scan 0x07); EIAMeleeAttack (F) quick-switches to the knife and back (FireAndSwitchBackToPrev, SwitchBackToPrevMaxTimePressed 0.25 s, PreventMeleeRepeatTime 0.5 s) | [data] `Input/SoldierWeaponSwitching.txt`, `Input/VeniceSoldierInputConcepts.txt` |
| The claymore's | EIASelectWeapon4 to **wsSlot4** (FireAndSwitchBackToPrev) by ConceptSelectInventoryItem4 on **key 3** (scan 0x04); ConceptSwitchToStaticGadget is on key 3 too (EIAStaticGadget: slots 2 and 3 from slot 0, Rock and a Hard Place's M320 in slot 2) | same |
| The owner's own bindings | the same as the game's map: items 1, 2, 4, 5, 6, 7 on keys 1, 2, 3, 4, 5, 6 (scans 2-7), the static gadget on key 3, melee on F (scan 0x21) | [owner] `Documents\Battlefield 3\settings\PROF_SAVE_profile`, `GstKeyBinding.infantry.*` (read only) |
| The weapons' names | `Weapons/Knife/Knife`, `Weapons/Machete/Machete`, `Weapons/Gadgets/Claymore/Claymore`, `Weapons/Handcuffs/Handcuff` (The Great Destroyer's slot 7) | [data]; the guns' table `src/recoilguns.h` (from `tools/recoil/guns.tsv`) |
| Night Shift's claymore | the kit `UsHumanSpSoldier_SP_Sniper_Claymores` adds it in slot 4 and selects it (ammo 2); wave 1 starts once it's no longer held | `docs/research/missions/nightshift.md` |

**How the campaign does its stealth kills** (the task of 2026-12-02): three scripted ones and the soldier's own melee.

| Kill | What the game waits for | Answered in VR by (this branch) |
|---|---|---|
| Uprising's bazaar guard (the stab) | a prompt on **Fire** (1.5 m, 180 degrees, once) with the knife up | the right trigger (as ever), either grip (`knifeprompt 1`, the default), a stab swing of the knife's hand (`knifeswing 1` or `2`) |
| Night Shift's stairs guard | a prompt on **Fire** (5.0 m, 360 degrees, once), the knife forced in 0.5 s before | the same three |
| Guillotine's atrium guard | no prompt: in his zone, **Fire with the knife in hand**, or **F** with anything | with the knife up (the hip with `knifehip 1`, or B with `slotkeys 1`): the trigger, or a swing with `knifeswing 2` (the knife's own attack is Fire). The grips don't: there's no prompt the mod sees, and the quick-time reader answers the game's Fire trigger only in a scripted moment. With a gun up the trigger fires the gun (the wrong weapon: no kill); the mod has no key for F |
| The soldier's own melee (a takedown on an enemy within 2.7 m) | the melee: the knife's attack with the knife up (its canned animation), or F | the trigger, or a swing with `knifeswing 2`, with the knife up. Whether the game plays one of its takedown clips on a campaign enemy, or only the slash, only the game can tell (runbook step 8) |

## 2. Built on this branch

### 2.1 The prompts on Fire (`src/knifeprompt.h`, input.cpp's `KnifeStep`)

- **The right trigger answers them, as before.** With the knife up free hands sleep (the knife has no hold of the mod's: `gunprofile` kNone), the
  grasp is the right hand's as at a spawn, so `hands::FireHand()` is 1 and every stop in `FireButton` belongs to a gun in hand (the pistol's slide,
  the launchers, the shotguns, a held gun's empty chamber): nothing holds the trigger off. [code] Semper Fidelis's prompt on Fire was answered so by
  the owner (the mission is done).
- **Either grip answers them too** (the owner's rules: prompts by the grips, "no matter what", 2026-11-18; a grip already held answers too, the
  cellar's fight, 2026-11-19): while the game targets a prompt on Fire (pickups.h's UseTarget: action 7, a press, not a flag, its radius 5 m at most,
  on, not used up) and the game's weapon is the knife or the machete by its blueprint's name, a grip squeezed past 0.6 taps the game's Fire **once,
  120 ms**, through the trigger's own button (the fire mapping: the guards, the lone releases and the fights' guard see it as the trigger's press).
  Squeezed after the prompt came: at once. Squeezed already as it came (or as what barred the grips went: the knife forced in while a grip was held):
  **0.15 s after**, so a prompt caught for a frame at its reach's edge isn't the one pressed. One tap a squeeze: let go and squeeze again for another.
- **A stab swing answers them too** (`knifeswing 1` or `2`, section 2.4): the same tap, as a fresh squeeze's.
- **The trigger's press point stays the trigger's own** (`knifeprompt::TriggerDown`, at the fire mapping's read, `FireButton`'s left trigger and a
  film's): past 0.6 to press, under 0.4 to let go, by the mapping's own press last frame with the tap's frames left out. Before the settle the tap set
  the mapping's press, so a trigger resting at 0.4 to 0.6 (the index finger on it as the hand makes a fist on the grip) became a press the frame after
  the tap began and held Fire from the tap's end on: the knife's attack again and again, every later squeeze refused ("the trigger's own press is
  down"), and the stab's kit's AKS-74u firing as it came up. Now the tap ends and Fire is up (knifetest K22: 0 frames held after it, 60 by the old
  rule; none into the gun).
- **The test with nobody in the headset** (`knifetest`, the stand-in on): a tap sent while the session was out of focus is handed to the fire mapping
  if the headset wakes on its sensor mid-tap, so it's let up as the tap ends (`HandAloneButtons`; a quick-time test's mouse buttons alike). Before,
  a tap ending on that very frame stayed down.
- **Never:** with a gun up (or the weapon not known: taken as a gun; Semper Fidelis's prompt has the pistol up), while a quick-time key is awaited or
  a fist fight runs (the grips are theirs; a Fire would be a wrong key), over the trigger's own press, by a squeeze a quick-time event owns (one owner
  per squeeze, till that grip is let go), for another window (bf3 out of front lets the key up at once). The tap is never cut short by the prompt
  going (its own use may be what took it), but **a gun come up mid-tap lets its key up that very frame** (the stab's own kit gives the AKS-74u a frame
  or two after its use; a weapon not read taken as a gun alike), so no Fire of the mod's goes on into a gun: `Knife: the tap's Fire let up after N ms`.
- **Its lines** (`Knife:`): the prompt as it comes ("the game targets the prompt ... on Fire (1.5 m, 0 of 1 uses; at (x y z)) with the knife up: the
  trigger answers it, and either grip taps Fire once (120 ms; a grip held already, 0.15 s on), and a stab swing of the knife's hand", the last part
  with `knifeswing` 1 or 2), each tap ("the right grip squeezed at the prompt", "a stab swing of the right hand (2.8 m/s) at the prompt"), whether the
  game's own input showed its Fire (`seen by the game after N ms` / `NOT seen` / `couldn't be read`), the trigger's own first press at it, every
  squeeze or swing that pressed nothing and why (once a second), the prompt's going with the taps at it.
- **weapon.txt:** `knifeprompt 0` the trigger alone (as before; 1, the default); `knifetest 60` a test's left grip let go and squeezed from 0.3 s after
  such a prompt is answerable until it isn't, with nobody in the headset too (the stand-in on, the game in front); `knifetest 60 held` the grip held
  the whole test; `knifetest 60 swing` a test swing of the right hand instead (section 2.4). A line taken away is its default again.

### 2.2 B: the knife and the claymore (`src/slotkeys.h`, input.cpp's `SlotKeysStep`): weapon.txt `slotkeys 1` (0, the default)

B on the right hand pressed nothing since 2026-11-05 (its crouch went to the right stick and the head), and **still does by default**: B for the
knife was never tried in the game, the owner never asked for it (his way to the knife is the left hip, 2026-11-30 and 2026-12-02), and B is the
Quest's last free face button (`controller-layouts`: once it's used, anything more goes on the body), so a brush of B mid-fight would swap the gun for
the knife in every mission. With `slotkeys 1` it is on every controller the mod binds with a B:

| | Quest 3 / Quest 2 | Valve Index | Steam Frame |
|---|---|---|---|
| **B tapped** (let go within 0.7 s) | the knife out (key 6, slot 7); with the knife up, the gun it came from back | same | same |
| **B held 0.7 s** | nothing yet (the claymore's key 3 is unmeasured: below) | same | same |

- **B held sends nothing until a film measures key 3** (`slotkeys.h`'s `kClaymoreKey`, measured false): the game's data marks key 3 "fire and switch
  back to the previous weapon" (as G's throw and F's quick knife), so it may place a claymore at once or switch back after one, and at Night Shift's
  mall the waves start once the claymore isn't held. Said: `Input: B held 0.7 s (the claymore): nothing picked: what the game's key 3 does in play
  isn't measured yet ...`. The rules for it once measured (slot 4 a claymore, slots 2 and 3 empty, the gun before back) are built and tested.
- The other controllers with a B (the HP Reverb G2, the Vive Cosmos and Focus 3, the Pico 4: `src/xrprofiles.h`'s Touch layout binds it to the
  same action) have it there too; the Vive's wands and Windows Mixed Reality's have no B: no knife key on them (the hip is theirs).
- The keys follow the player's own bindings as every key of the mod's does (`src/keybind.h`'s kSlot4 and kSlot7).
- The gun "before": the last of slots 0, 1 and 5 the game had a gun in; otherwise the first gun in 0, 1 or 5.
- Never sent blind: key 6 only with the knife or the machete in slot 7 (The Great Destroyer's cuffs are a slot-7 weapon too). Nothing in a scripted
  moment or a fist fight, with a pick's key still down or the M320's shot under way, nor while the gun lies on the ground (the D-pad's rule).
- A pick of B's is the game's switch alone, never one of the user's picks for the holsters: a gun put away at its shoulder before the knife came out
  is back at its shoulder after it; one in the hand comes back into the right hand.
- `slotkeys 0` in weapon.txt, or no `slotkeys` line: B does nothing (the default); `slotkeys 1` (or `slotkeys` alone) turns it on.

### 2.3 The knife at the left hip (`src/knifehip.h`, hands.cpp's `KnifeHipStep`): weapon.txt `knifehip 1` (0, the default)

**Superseded on 2026-12-09: the knife's holster is the left rib cage, on by default (section 8).** What follows is the hip as it was built on
2026-12-02; its rules (the draw, the take, the put-back, the cuts, the floor's take first) carry over to the rib cage, with the changes section 8
lists.

The owner's place (2026-11-30): "for knives, in terms of holstering them, I think they need to be on the left hip or waist area ... In case someone
wants to use a knife, they can just grab it from the left waist area."

- **The place:** an egg from the holsters' neck point in the body's axes (pouch.h's body frame, holster.h's own heading), the left hip at a seated
  player's waist: middle **26 cm left, 48 cm down, 1 cm behind** the neck point, half-sizes **12 x 13 x 14 cm** (from 14 to 38 cm out to the left,
  35 to 61 cm down, 15 cm behind to 13 cm in front). Its numbers come from the owner's reach test of 2026-11-13 (the left hand at the left side 24 cm
  left, 45 cm down, 3 cm in front: Size 0.40 inside) and the belly's zone beside it. It is **cut out** wherever a squeeze is something else's: the
  chests' eggs grown by the holsters' keepOut (grenades, C4), the belly's own zone (where its takes are: a magazine, a round, a rocket, a shell) and
  every gun's place (the shoulders, the neck, the rib with `launcher rib`): no squeeze is both. **Not the belly's grown margin** (its put-back's 5 cm
  and keepOut's 2 cm): a draw needs both hands empty, when the belly takes nothing at all, and the right hand reaching across comes to the hip
  through it. What's left is **9.1 litres** (a 1 cm grid; 0.9 of them the belly's margin). The right hand reaches it across (the owner, 2026-12-02:
  "with your right hand or left hand"): in front of the belly's side, where the reach test's cross reach (2026-11-13: to the left rib, 20 cm left, 5
  cm in front) comes carried down to the hip, from 40 to 57 cm down (Size 0.68 at 50 cm down; before the settle only 53 to 57 cm, the rest cut away
  silently), and behind it (22 cm left, 50 cm down, 6 cm behind: Size 0.51). Both are guesses from the rib's reach until runbook step 7d writes down
  where a natural cross reach ends. `mirror 1` in holsters.txt puts it on the right hip.
- **Drawn:** a fresh squeeze (the grip from under 0.4 to past 0.6, within 0.1 s of crossing at the hip), by either hand, its controller seen and the
  player's own, with **neither hand holding a gun** (the owner's rule for the guns, 2026-11-16: put the one in hand away first; a magazine, a round
  or a rocket alike), the gun not on the ground, no take under way, the knife or the machete in slot 7: **key 6** held as a pick's, the game's own
  deploy (0.5 s), the holsters' draw sound (`take`, from the game's files) and a click. The squeeze is the knife's till it's let go: the grasp, a
  prompt's use and the use key's tap take nothing with it, and a prompt's use and the use key's tap yield to a hand at the hip while the hip answers;
  in play no quick-time key comes of it either (it's carried as an item: one owner per squeeze). The game's weapon not the knife 0.6 s after: key 6
  once more; not after 1.5 s: given up, said.
- **A gun on the floor wins:** a hand within the grasp's own reach of a gun on the ground (the game's own lying, a dropped one offered: pickReach, the
  magnet's sphere, the column under a hand reaching down, as hands.cpp's `FloorTakeNear` measures it) leaves its squeeze to the take, the hip saying
  nothing. The magnet's reaching-down band (0.5 m and more under the neck point, outside the belly) runs through the hip's lower 11 cm: before the
  settle a squeeze by the seat drew the knife where the gun on the floor was wanted (the magnet pickup the owner approved on 2026-11-13).
- **In the hand:** the hand that drew it has it while the knife is the game's weapon; its swing is that hand's (section 2.4). The knife come up any
  other way (B, a script, a kit: Uprising's knife alone in slot 0, Night Shift's forced knife) is in the right hand, the game's own; the other hand's
  fresh squeeze at the hip takes it into that hand (a left-handed player's way). Let go of anywhere else, it stays in the hand (the game can't drop
  a knife). The game still draws it at the view (section 2.5). **With the knife in the left hand the game aims with the left controller** (section
  2.4), so its attack goes where that hand points; in the right hand, the right controller as ever. With the knife up free hands sleep, so the
  shoulders draw nothing: put the knife back at the hip first, then draw the gun (the owner's rule for the guns: one put away before the next is
  drawn), or press B with `slotkeys 1`.
- **Put back:** the knife's hand, having left the hip since it had the knife, **let go of there** (its squeeze opening inside the hip grown by 3 cm;
  squeeze and let go if the grip was open already): the gun it came out from back by its key (1, 2 or 4), the holsters' put-away sound (`stow`, as
  `stowsound` says) and a click; the gun comes back as the holsters bring a gun back after the knife (put away at its shoulder before: still there).
  The game not switching back in 1.5 s: the knife stays, said. **Not** with no gun to go back to (Uprising's knife alone), while a prompt on Fire waits
  for the knife (the stab), in a scripted moment, a fight, a key awaited, a seat or with a pick's key down: the knife stays, said, two short clicks.
- **Never:** in a scripted moment, a fist fight, a quick-time key awaited, a vehicle's or a gun's seat, with a pick's key still down or the grenade
  launcher's shot under way, the game's weapon not known; a hand not seen (a guess of the runtime's), not the player's own (the stand-in's), or whose
  squeeze is a module's. With a gun in a hand the hip stays quiet (a line, no double click), as the holsters' places do.
- **No tick as a hand comes in** (the owner, 2026-11-19: no new sounds or cues): the draw's and the put-away's sounds are the holsters' own, from the
  game's files, so nothing depends on the controllers' buzz (the owner's binding has none).
- **Lines** (`Knife:`), each draw, take, put-back and refusal with where the hand was from the neck point (right, up, forward, cm): `the left hand's
  squeeze at the left hip (its Size 0.40, -24 -45 +3 cm from the neck point) drew the knife: key 6 held (slot 7: Weapons/Knife/Knife), the game's own
  deploy`; `the knife up, in the left hand (drawn at the left hip)`; `the Weapons/Knife/Knife up the game's way (B, a script or a kit: slot 7), in the
  right hand`; `the left hand took the knife at the left hip (its Size N, ... cm from the neck point)`; `the left hand let go of the knife at the left
  hip (its Size 0.52, ...): key 1 held for the Weapons/AKS74u/AKS74u (slot 0), the game's own switch back`; `the Weapons/AKS74u/AKS74u is the game's
  weapon again (slot 0): the knife at the left hip`; `the left hand's squeeze at the left hip (its Size 0.40, ...) did nothing: a hand holds the gun
  (or a magazine, a round, a rocket): put it away first`; a squeeze inside the hip's own egg where it's cut away, or by a hand the runtime only
  guesses there, while the hip would answer (once a second a hand: before the settle such a miss said nothing): `the right hand's squeeze at -20 -38
  -2 cm from the neck point (right, up, forward) is inside the left hip's egg but where the hip is cut away (the belly's zone, a chest, a gun's
  place): nothing drawn` (or `its controller isn't seen there (the runtime's guess)`); and input's `Input: key 6 held for the knife at the hip (slot
  7: the knife, the game's own switch)`.

### 2.4 The stab by a real swing (`src/knifeswing.h`, input.cpp's `KnifeSwingStep`): weapon.txt `knifeswing` 0 (the default), 1 or 2

- **What a swing is**, from the runtime's own speed and place of the knife hand's controller (XrSpaceVelocity, as loose.h's throws take it; raw:
  place and turn valid, its speed given, never a grip placed from its aim), tuned for a player sitting:
  - **at least 2.0 m/s** (`knifeswing 2 2.4` sets it, 1.2 to 5.0): a seated forearm stab or slash peaks at about 2.5-4 m/s at the grip; reaching,
    turning a hand over, settling it on the lap stay near 1 m/s and under 1.5 (guesses: kniferows.h's swing row is unmeasured, hence off by default);
  - **a real move:** the grip moved at least **8 cm** in a straight line over the last **0.12 s**, every frame of it seen and none a jump of more
    than 15 cm (or 8 m/s times the frame's time): a jolt of the tracking or a flick of the wrist is none;
  - **not back toward the body:** a way within **40 degrees** of the body's backward (a stab's return) is none;
  - **not into the knife's holster** (the hip with `knifehip 1` until 2026-12-09; the left rib cage, on by default, since: section 8.6, where a reach
    from in front is a stab's return already): a way within **40 degrees** of the way from the hand to the hip's middle, the hand within **60 cm** of
    it, is the reach that puts the knife back (down and back at about 45 degrees, no "back" by the body's heading: before the settle a quick put-back
    at 2 m/s or more was a swing, and with `knifeswing 2` the knife attacked as it went away). A slash in front of the body crosses the way to the hip
    at 40 degrees and more (knifetest W9: the left hand's reach from 30 cm in front and the right hand's across, none; a backhand slash and a downward
    stab at the left side, swings);
  - **once a swing:** nothing more till the hand has been under **1.0 m/s** (half the speed) for **0.1 s**, and never within **0.35 s** of the last
    swing that pressed (the knife's own pace: 175 a minute);
  - **the knife up 0.5 s first** (its deploy), so the reach out of the hip that drew it is no swing;
  - **no swing across a gap:** a frame not seen, the knife's hand changed, or no step for 0.1 s (a gun's seat, a film's frames, a hitch, bf3 out of
    front): its path starts afresh and the hand must be quiet first.
- **What it presses:** the game's own Fire, the knife's attack, tapped 120 ms through the trigger's own button (the same tap as a grip's at a prompt,
  let go with everything else: bf3 out of front, the session lost, the game's exit or a crash). `knifeswing 1`: at a prompt on Fire the grips may
  answer (the stab), as a fresh squeeze. `knifeswing 2`: also with no such prompt, the knife's own attack in play (its slash, 100 damage 0.3 s in;
  near an enemy the game's melee may play a takedown). The player's key for it: Fire is on the left mouse button (keybind.h only checks Fire and Zoom
  are the mouse's two buttons, and says so in the log if not).
- **Where it goes:** the game's own attack hits along the game's aim (about 1.8 m ahead of the camera). With the knife up free hands sleep, and the
  game aims with a controller, within the aim's limit from the head: **the left one while the knife is the left hand's** (drawn or taken there at
  the hip: xr_runtime.cpp's source, input.cpp's `KnifeAimPose`: the left's own aim pose, else from its grip by the right's learned aim-to-grip,
  mirrored; `Aiming with the left controller (the knife in the left hand)`), the right one otherwise, as ever. The switch between them is reset as
  every switch of the aim's source is (no jump). Before the settle a left-hand stab went where the right controller pointed (the right hand resting
  on the lap: at the floor). With `knifehip 0` (the default) the knife is always the right hand's.
- **Never:** with a gun up or the weapon not known, in a scripted moment (the game's camera or turn), off foot (a vehicle's or a gun's seat; no soldier
  read: a menu, a load, a death), over a quick-time key awaited or a fist fight, over the trigger's own press, over a tap under way, with bf3 out of
  front. One swing is one moment: a swing that comes over a tap under way presses nothing (said). **The game's own pause menu is not read:** whether a
  swing with the knife up clicks in it is runbook step 2.
- **Lines** (`Knife:`): `a stab swing of the right hand (2.8 m/s) at the prompt ...: Fire tapped 120 ms`, `a swing of the left hand (3.1 m/s): the
  knife's own attack, its Fire tapped 120 ms (weapon.txt knifeswing 2)`, `a swing of the right hand (2.6 m/s, 18 cm in 0.12 s) pressed nothing: the
  knife still coming up (0.5 s)`, and for the measuring session, every move of the knife's hand past 0.8 m/s as it ends while `knifeswing` isn't 0
  (three a second at most): `a move of the right hand with the knife up: its peak 2.93 m/s, its longest path 24 cm in 0.12 s, 0.31 s long: a swing (a
  swing is 2.0 m/s)` or `...: slower than a swing`, `fast, but back toward the body (a stab's return)`, `fast, but into the knife's holster (putting
  the knife back)` (`into the hip` before 2026-12-09), `fast, but the hand moved less than 8 cm in 0.12 s (a flick, a jolt)`. The moves held back by the three a second are never lost: the next
  line ends `(N more moves not said: the fastest peaked N m/s, the longest path N cm in 0.12 s, none a swing)`, or with no next move, a line of their
  own a third of a second on (`Knife: N moves of the knife's hand not said: the fastest peaked ...`). Before the settle only their count was said, so
  the handling's fastest move, the one that sets the threshold, could go missing.
- The knife's hand is hands.cpp's (section 2.3: the hand that drew it at the hip, else the right); with the mod's hands off, the right.

### 2.5 The knife in the hand: what is used (`src/kniferows.h`, `src/knifehand.h`)

- **By default nothing changes: the game's own drawn knife is used** (at the view, as the game draws it, with the game's own arms: section 4.2).
  (Superseded on 2026-12-02 evening: the knife in the hand is the default, section 7.1.)
- **Built on 2026-12-02 and off** (`knifehand`, section 4.3): the knife drawn in the hand that holds it, the game's own hand on it, taken on the game's
  palm. `knifehand 1` waits for kniferows.h's hold row (measured: its rest on the palm and its slash's path, both from the second session's recording;
  its pictures approved by three judges: not yet); `knifehand test` runs it for the measuring sessions (section 4.4).
- **Measured** [files]: the three first-person meshes (the knife, the machete, the claymore: sections, vertices, boxes, the blades' tips, guards and
  grips, section 4.1). [game] Uprising's run of 2026-12-02: the knife's draws as the game binds them, its frame bone, its rest pose and its slash
  (section 4.2); the second session's recording, frame-paired: the game's own hand on the knife, its rest on the palm and its slash's path in the
  fingers (kniferows.h `kHold`, `kSlashPath`: section 4.8).
- **Decided:** where the knife is kept on the body (the owner, 2026-11-30: the left hip; moved by him on 2026-12-09 to the left rib cage,
  `knifehip.h`: section 8).
- **Unmeasured:** the swing's speed that is a stab (`knifeswing.h`'s 2.0 m/s is a seated guess, so the swing is off by default till the runbook's
  measuring session fills the row). **Unjudged:** the side-by-side pictures of the knife in the hand (section 4.4 step 7).

### 2.6 Tests

The knife in the hand has its own: `tools/knifehandtest.cpp`, 40 checks from the project folder (36 elsewhere: the four that read the second session's
recording are skipped without it; section 4.3). `tools/knifetest.cpp` (CMake target `knifetest`), **131
checks** (3 mesh checks skipped without the game's dumps; K16 holds kniferows.h's rows as the 2026-12-02 run left them and as the measuring session
fills them in), run from the project folder (S9,
K16 and the C rows read the sources beside the build folder the test was built in): K1-K14 the prompts (section 2.1), S1-S11 B's keys (S10 B held
unmeasured, S11 the hip's gun back is B's), **W1-W9 the swing** (2.0 m/s over and under, the threshold set and clamped, one press a swing through a
long stab, a stab's return and a slash's turn back, two stabs with a quiet moment, too soon at 0.26 s, a tracking jolt, a jump, a frame unseen, the
knife's deploy, the draw out of the hip, off, back toward the body, no swing across a gap of 0.3 s, the reach back into the hip none), **K17-K21 the
swing's presses** (the stab by a swing, the knife's own attack with `knifeswing 2` only, nine moments that bar it, the cut when a gun comes up
mid-tap, one press for a grip and a swing together), **K22 the trigger's press point through a tap** (resting at 0.45: Fire up after the tap, 60
frames held by the old rule; the trigger's own hysteresis, mid-tap too; nothing into the stab's kit's gun), **H1-H14 the hip** (the place against the
reach test, the belly, the shoulders, the chests, the rib with `launcher rib`, `mirror 1`, a 1 cm grid of four settings, the cross reach in front of
the belly from 40 to 57 cm down; the draw by either hand with where it was, its claim of the squeeze, the knife in that hand, a let-go before leaving
the hip, the put-back, the right hand across behind and in front of the belly; eleven refusals; a squeeze carried in, a grip read again squeezed; the
knife alone, a prompt up, a scripted moment; the take by the other hand; the key again and given up; B's switch away and a moment unread; the machete;
one owner; Night Shift's forced knife; a gun on the floor within reach wins; a squeeze where the hip is cut away said with where, once a second),
**C1-C8 the wiring** (hands.cpp: the hip after holsters' Update and before a prompt's use and the grasp, the claims, the quick-time step's empty hand
by the knife's, the floor into the hip's step, the hip's middle; input.cpp: the swing into the knife's step through the trigger's own button, let go
with everything, the trigger's press point, the test's hand-over, the moves not said; skin.cpp: the words and their defaults, B off; xr_runtime.cpp:
the left controller's aim), K15-K16 the knife's numbers, T the time (0.05 us, 0.01 us, 0.27 us and 0.41 us a step).

Each guard taken out of a scratch copy fails its checks: the build's 22 mutations (both hands empty H4a; left the hip first H2b; the claim H2a H11; a
fresh squeeze H5; the prompt keeps it H6; the key again H8; a moment unread H9; the cuts H1c H1e; the path W3; once a swing W1a W2a; back W6; the
deploy W4; the pace W2b; the jump W3; no swing over a gap W7; the cut K19; one press K17 K21; scripted and off foot K18b; the slash with 1 K18a K20;
the claymore's row S10; the hip's claim in UseYields C2), and the settle's 15 (section 2.8). (Since 2026-12-09 the H rows test the rib cage and
there are 143 checks: section 8.8.)

### 2.7 Not built (said so)

- The knife drawn in the VR hand for players: built (section 4.3) but off, and `knifehand 1` refuses until the side-by-side pictures of section 4.4
  are approved by three judges (kniferows.h's hold row is measured since section 4.8).
- The enemy's body moving with the knife (the owner, 2026-11-30: after every level works). The damage and the game's own reaction are the game's.
- F (the quick knife with a gun in hand): no control yet. Guillotine's atrium guard takes Fire with the knife up (the hip with `knifehip 1`, or B
  with `slotkeys 1`), so F isn't needed there. **With every switch at its default no control raises the knife in VR** (the hip and B off), as in main
  before this branch: Uprising's stab and Night Shift's stairs guard have the knife forced by the game, Guillotine's atrium guard does not. (Since
  2026-12-09 the knife's holster at the left rib cage is on by default: either empty hand's squeeze there raises it, section 8.)
- The claymore's key 3 (B held) until a film measures it; the claymore by hand from the right chest.
- A read of the game's own pause menu (for the swing's click there): runbook step 2.
- A door's prompt and the hip: with `knifehip 1` and the hip able to draw, a hand's click at the hip draws the knife and leaves the door alone (the use
  yields there, by design: runbook step 7f checks it).

### 2.8 The settle after the two reviews (2026-12-02)

Each finding judged by reading the code; each real one fixed, with a test that fails without the fix (the settle's 15 mutations, run on a scratch
copy, each caught by the rows named).

| Finding | Verdict | What changed | Rows (mutation) |
|---|---|---|---|
| A grip's or swing's tap lowered the trigger's press point to 0.4, so a trigger resting at 0.4-0.6 held Fire after the tap (and into the stab's kit's gun) | real (on by default: `knifeprompt 1`) | `knifeprompt::TriggerDown`: the trigger's press point by the fire mapping's press with the knife's tap alone left out (`g_fireTapAlone`), at its read, `FireButton`'s left trigger and a film's | K22a-c (N1), C6 (N13) |
| `knifetest` with nobody in the headset: a tap left down if the session came back into focus as it ended | real, narrow (test word only) | `HandAloneButtons`: at focus a test's button still down goes to its mapping, which lets it up (the quick-time test's mouse buttons alike) | C6 (N9) |
| The quick-time step took the right as the gun's hand with the knife in the left, and could press E with the knife's held squeeze | real (`knifehip 1` only) | the empty hand by the knife's hand; the knife's claimed squeeze carried as an item | C7 (N11) |
| A fast reach into the hip to put the knife back was a swing | real (`knifehip 1` with `knifeswing`) | `knifeswing.h`: not within 40 degrees of the way to the hip's middle, the hand within 60 cm | W9 (N2) |
| B drew the knife by default in every mission, untried and not asked for | real | `slotkeys` 0 by default (input.cpp's start, skin.cpp's default); README and CHANGELOG list it to try | C5 (N10) |
| With `knifehip 1` the hip took the squeeze that should pick a gun off the floor | real (`knifehip 1` only) | `Hand::floor` from hands.cpp's `FloorTakeNear` (the grasp's own reaches): the take's squeeze, nothing said | H13 (N3, N8) |
| The right hand across in front of the belly landed in the belly's grown margin, cut out silently | real (`knifehip 1` only) | the cut: the chests, the belly's own zone, the gun places, not the belly's margin (8.2 to 9.1 litres); a squeeze in the egg where it's cut away said with where; every draw, take and put-back line says where | H1e, H1f, H3b, H14, H2a (N4, N5, N6, N7, N14, N15) |
| A left-hand knife attacked where the right controller pointed | real (`knifehip 1` only) | the game aims with the left controller while the knife is the left hand's | C8 (N12) |
| The swing's measuring log could drop the fastest handling move | real | the moves not said told with their fastest peak and longest path, alone if no move follows | C6 |
| The README promised the claymore on B held; the CHANGELOG said "every controller"; two runbook references wrong | real | README's table and lists, the CHANGELOG's controllers, `knife.md`'s step 8, `slotkeys.h`'s Night Shift paragraph | (docs) |

## 3. In-game runbook: Uprising, a measuring session

Not run yet. One game, one headset: lane G, never at night with someone in the headset, never while the owner plays, every compile at Idle.
**Since 2026-12-09** the knife's holster is the left rib cage and on by default: read "the left hip" below as the left rib cage (section 8), leave the
`knifehip 1` line out, and run section 8.9's checks first.

**Before.** Back up the owner's save (`Documents\Battlefield 3\settings`: the four files, hashes against the latest `build\saves\user_live_*`):
Replay Missions moves the campaign's resume point to Uprising. The DLL from this branch. **weapon.txt:** its hand-over state plus three lines, each on
a line of its own:

```
knifehip 1
knifeswing 2
slotkeys 1
```

(no `knifeprompt` or `knifetest` lines: those stay their defaults, the grips' tap on). Copy `build\bf3vr.log` aside before closing the game. Uprising is
in Replay Missions only once Operation Swordbreaker is finished; otherwise play Swordbreaker's end and the game loads it. Uprising's checkpoints:
Level Start, **Meat Market** (after the dig-out), **Bazaar** (at its start, and at the door: the stab's retry point), Parking Lot, the garage, School,
Staging Area.

1. **Meat Market** (CAMPAIGN, REPLAY MISSIONS, Uprising; or LOAD LAST CHECKPOINT after the dig-out). The knife alone, in slot 0.
   Look for: `Knife: the Weapons/Knife/Knife up the game's way (B, a script or a kit: slot 0), in the right hand; let go of it at the hip ...`,
   `Knife: a swing of the knife's hand past 2.0 m/s ... answers the prompts on Fire, and presses the knife's own attack (its Fire) in play
   (weapon.txt knifeswing 2)`.
   - **a. The swing's numbers** (the reason for the session). Seated as you play: ten deliberate stabs and slashes with the right hand, a second
     apart, at nothing. Each should give `Knife: a swing of the right hand (N m/s): the knife's own attack, its Fire tapped 120 ms`, `Knife: the tap's
     Fire seen by the game after N ms`, the game's knife slash in view, and `Knife: a move of the right hand ...: its peak N m/s ...: a swing`. Then
     30 s of ordinary handling with the knife up: look around, reach to the hip and the shoulders, rest the hands on the lap, turn a hand over: its
     `a move` lines should all say `slower than a swing` (or another reason: `into the hip` for a reach to it) and no slash should come. **Write
     down** the lowest peak of the ten swings and the highest of the handling, the `(N more moves not said: the fastest peaked ...)` endings and the
     `N moves of the knife's hand not said` lines included: the threshold goes between them (`kniferows.h`'s swing row filled, `knifeswing.h`'s
     kOnDefault).
   - **b. Either hand:** squeeze the left grip at the left hip: `Knife: the left hand took the knife at the left hip`, `Aiming with the left controller
     (the knife in the left hand)`; ten left-hand swings as in a, the slash in view going where the left hand points.
   - **c. Put back with the knife alone:** the knife's hand at the hip, squeeze and let go: `... did nothing: no gun to go back to (the keys reach
     slots 0, 1 and 5)`, the knife stays.
2. **The pause menu.** With the knife up, press Escape; with the menu up, one stab swing over it. Note what happened: whether the log said `a swing
   ... the knife's own attack` and whether the menu took a click (a button pressed). If it did, the swing needs a read of the menu before it can be on
   by default.
3. **The crawl and the rat** (the fight's prompt, the left mouse once): with the knife up, a swing during the fight presses nothing:
   `Knife: a swing ... pressed nothing: a fist fight runs` (or a quick-time key is awaited). Answer the rat with a grip as `uprising.md` says.
4. **The patrols:** stay crouched; no swings needed. A swing near a patrol presses the knife's attack: note if a guard turns at it.
5. **The bazaar door** (E): a click of the left grip, a hand free (main's prompts by grip): `Use: the game targets a scripted prompt
   ID_H_INT_SP_EARTHQUAKE2_OPEN ...`, the door's scene, the save 0.15 s after. This checkpoint is the stab's retry point.
6. **The stab**, each once from the door's checkpoint, walking (crouched) straight on from the door to the guard's back, about 8 m:
   - **a. a stab swing:** `Knife: the game targets the prompt ID_H_INT_SP_EARTHQUAKE2_STAB on Fire (1.5 m, 0 of 1 uses; at (-141.90 65.98
     -103.33)) with the knife up: the trigger answers it, and either grip taps Fire once (120 ms; a grip held already, 0.15 s on), and a stab swing of
     the knife's hand`, then one stab forward: `Knife: a stab swing of the right hand (N m/s) at the prompt ...: Fire tapped 120 ms, as the trigger's
     own press`, `Knife: the tap's Fire seen by the game after N ms`, the scene; maybe `Knife: the tap's Fire let up after N ms: the game's weapon isn't
     the knife any more (a gun come up: a kit's)` (that's the kit's AKS-74u: no round may follow).
   - **b. the same with `knifeswing 1`** (the prompts alone): the stab by a swing as in a; a swing before the prompt says `pressed nothing: weapon.txt
     "knifeswing" doesn't press the knife's attack in play`.
   - **c. a grip** (a fresh squeeze, then one held from the door on) and **d. the trigger**, as before: `Knife: the right grip squeezed at the prompt
     ...`, `Knife: the trigger pressed Fire at the prompt ...`.
   - **e. a grip with the index finger resting on the trigger** (a fist on the grip, the trigger touched but not pulled): the grip's tap as in c,
     then no `Knife: the trigger pressed Fire at the prompt` line, no second slash, and no round from the AKS-74u as the kit brings it (the trigger's
     press point kept apart from the tap: section 2.1).
   - Pass: the stab's scene plays each time; after it the slots read `0 AKS-74u, 6 M67, 7 Knife`, `Free hands: awake (the AKS-74u in hand)`, the
     objective SECURE A WEAPON done; no round fired by the stab's tap. Fail to note: the prompt targeted but the tap `NOT seen by the game`, the prompt
     never targeted (no `Knife:` line), the chance passing before the prompt came up (the window is about 3 s from the prompt).
7. **After the stab, the hip** (the AKS-74u in the right hand):
   - **a.** Squeeze the left grip at the left hip with the AKS-74u still in the right hand: `Knife: the left hand's squeeze at the left hip ... did
     nothing: a hand holds the gun (or a magazine, a round, a rocket): put it away first`, nothing drawn, no double click.
   - **b.** Put the AKS-74u on the right shoulder (`Holster: ...`), then squeeze the left grip at the left hip: `Knife: the left hand's squeeze at the
     left hip (its Size N) drew the knife: key 6 held (slot 7: Weapons/Knife/Knife)`, `Input: key 6 held for the knife at the hip`, the game's deploy,
     the draw's sound, `Knife: the knife up, in the left hand (drawn at the left hip)`, `Free hands: asleep`, `Holster: free hands asleep with the
     AKS-74u put away`. Swing with the left hand at nothing: `a swing of the left hand ... the knife's own attack`.
   - **c.** Bring the left hand back to the hip and open it (squeeze and let go if it was open): `Knife: the left hand let go of the knife at the
     left hip (its Size N): key 1 held for the Weapons/AKS74u/AKS74u (slot 0)`, the put-away's sound, `Knife: the Weapons/AKS74u/AKS74u is the game's
     weapon again (slot 0): the knife at the left hip`, `Holster: the AKS-74u still put away at its place`. Draw the AKS-74u from the right shoulder.
   - **d.** The same with the right hand reaching across to the left hip **the way it goes naturally** (seated, not steered to a spot): **write down**
     the `... cm from the neck point` its draw line gives, or the miss line's (`... is inside the left hip's egg but where the hip is cut away`) if
     nothing came; five reaches. Those numbers replace the test's guessed cross-draw points (knifetest's `kAcross`, `kAcrossFront`) and, if they fall
     outside the egg, its size.
   - **e.** B tapped with the knife drawn at the hip (`slotkeys 1`): `Input: B tapped: the knife put away, back to ...`, then `Knife: the knife is no
     longer the game's weapon (B, a script, a death or a load): at the left hip`.
   - **g.** A quick put-back (a fast reach into the hip, `knifeswing 2` on): its move line says `fast, but into the hip (putting the knife back)`, no
     slash comes, and the gun's key follows at once.
   - **h.** A gun on the floor at the left (drop an enemy's, or the AKS-74u, beside the seat), both hands empty: the left hand reaching down by the seat
     and squeezing takes the gun off the floor (the magnet), not the knife; higher, at the hip, the knife.
   - **f.** At a door with the knife at the hip and a hand at the hip: the hand's click draws the knife, never opens the door (the use yields there:
     `Interact:` / `Use:` lines say the squeeze was something else's).
8. **Takedowns** (the bazaar's fight after the stab): with the knife drawn, walk up behind an unaware enemy to within about 2 m and stab once: the
   slash line, and watch whether the game plays a takedown (a first-person knife kill) or only its slash; once from the front too. Note which.
   Then with the knife in the left hand (drawn at the hip with the left), a left-hand stab at an enemy while the right controller points away (down at
   the lap): it should hit (the game aims with the left controller while the knife is the left hand's: section 2.4); note it, and whether the aim's
   switch to the left controller and back (the knife put back) shows a jump of the view or the crosshair.
9. **Headless, if nobody can play** (the controllers still, the owner's word): weapon.txt `standin 1`, `knifeswing 2` and `knifetest 120 swing`
   before LOAD LAST CHECKPOINT at the door; walk the soldier to the guard with the keyboard (W held about 6 s crouched, straight on from the door:
   unmeasured, watch the stream view); look for `Knife test: for 120.0 s a test swing of the right hand (3.0 m/s) instead of a grip ...`, then 6a's
   lines with `a stab swing of the right hand (3.0 m/s)`; and with the knife up and no prompt, every 1.5 s `a swing of the right hand (3.0 m/s): the
   knife's own attack` with `seen by the game after N ms` (the slash's way to the game). The test swing proves the path, never a real swing: 1a and 6a
   by hand are still owed. The hip needs real controllers (the stand-in's hand is never the player's own).

**After.** Put weapon.txt back to its hand-over state (`standin 0`, the `knifehip`, `knifeswing`, `slotkeys` and `knifetest` lines out) and the save
back.

**Night Shift's stairs guard and Guillotine's atrium guard** (later, their own runs): the stairs guard as 6a with `ID_H_INT_SP_SNIPER_STEALTH_KILL`
(5.0 m; the knife forced in 0.5 s before the prompt: a swing with the M40A5 still up presses nothing, `the game's weapon isn't the knife`); about 3 s.
Guillotine's atrium guard: draw the knife (the hip with `knifehip 1`, or B with `slotkeys 1`) before his zone, walk in behind him, one swing
(`knifeswing 2`) or the trigger: the scripted kill should play (the game's check sees Fire with the knife: the right weapon); a swing with a gun up is
never sent (the knife's attack only), and the trigger with a gun fires it (the wrong weapon). Night Shift's mall (`slotkeys 1`): B held says the
claymore's key is unmeasured; a film there measures it (what key 3 does: raised, placed at once, or back to the gun after one) before B held may send
it.

## 4. The knife in the hand

### 4.1 Measured from the game's files [files]

`build\gamesounds.exe --mesh <name> --out build\<folder>` (the mesh dump main's Saiga 12K lane added to `tools/gamesounds.cpp`) on the knife's, the
machete's and the claymore's first-person meshes, their first LOD, in each mesh's own vertices' space (no bone moved). Every number below is in
`src/kniferows.h`, and knifetest K15 measures it again from the dumps (`build\knife`, `build\machete`, `build\claymore`; skipped, never passed, without
them):

| Mesh | Sections (indices from, vertices) | Box of the colour section (m) | Along y (m) |
|---|---|---|---|
| `weapons/knife/knife_1p_mesh` | colour **4380 from 0** (1475 vertices of 48 bytes, bone 0); depth **6000 from 6300** (1028 of 16 bytes: the knife and the tags) | x -0.0436..0.0446, y -0.2449..0.0870, z -0.0161..0.0166 (0.088 x 0.332 x 0.033) | the tip **-0.2449**; the cross guard **-0.0503 to -0.0449** (the vertices more than 2.5 cm off its middle in x: the guard is its widest part, x -0.044 to 0.045); the grip **-0.0449 to +0.0870** (the pommel), x +-0.015 to +-0.017; the blade 3.8 cm wide, 5 mm thick (z) |
| | 1620 from 4380 (398 vertices, bones 0-4) | flat, 5 x 6 cm at y 0.145 | the dog tags (multiplayer's) |
| | 300 from 6000 (104 vertices, bones 0-6) | 47 cm along z | the tags' chain |
| `weapons/machete/machete_1p_mesh` | colour **3990 from 0** (1682 vertices, bone 0); depth **3990 from 3990** (678) | x -0.0622..0.0449, y -0.3257..0.0913, z -0.0197..0.0197 (0.107 x 0.417 x 0.040) | the tip **-0.3257**; the guard **-0.0651 to -0.0594** (the vertices more than 1.7 cm off its middle in z: its thickest part; the blade 6 mm); the grip **-0.0594 to +0.0913** |
| `weapons/gadgets/claymore/claymore_1p_mesh` | colour **8124 from 0** (2631 vertices, bone 0); depth **8124 from 8124** (1427) | x -0.1080..0.1080, y -0.1154..0.0807, z -0.0603..0.0736 (0.216 x 0.196 x 0.134) | the claymore with its legs (no blade) |

### 4.2 What Uprising's run measured, 2026-12-02 [game]

From `build\handover\UPRISING_RUN_2026-12-02.md` (part 2, "Measurements ... The knife"): the knife alone at SaveAfterIntro, nobody in the headset,
`drawscan 90` and `allrec 14` with two slashes (Fire, a 0.1 s click) and one F; main f7c8188.

| What | Numbers |
|---|---|
| The knife's draws as the game binds them | colour **4380 from 0**, base vertex 0, stride 48, stencil 32; depth **6000 from 6300**, stride 16 (the knife and its tags); the dog tags **1620 from 4380** (stride 48) and their chain **300 from 6000**; the player's own 60-bone palette |
| Its frame bone | **palette bone 0** in the colour and the depth draw (bone 1 stale: its place jumps 1.8 m) |
| Where the game holds it, at rest | its frame **0.42 m ahead, 0.12 m right, 0.12 m below the game's eye**; the tip 0.55 m ahead, 0.33 m right, 0.16 m below: the blade 57 degrees right of the view, 9 degrees down; head-locked; idle sway about 5 mm |
| The slash (Fire) | moving 50-100 ms after the press; its frame sweeps right to left, 0.63 m right and 0.35 m low at +150 ms, straight ahead 0.56 m at +240 ms, 0.30 m left at +340 ms; the tip 8.5-11 m/s from +150 to +290 ms; the knife "busy" (loaded 0) from +385 to +665 ms; at rest again at +1.46 s; the second slash the same path |
| F with the knife up | nothing |

**What the player sees with the knife up (a correction of the run's reading).** With the knife the game's weapon, free hands sleep (the knife has no
gun profile) and the mod moves no arm draw: skin.cpp's `DrawArms` leaves the gloves as the game sends them unless the M416 was drawn in the last 30
frames, `DrawLauncherRig` unless a launcher or a held gun was. So the gloves, the forearms, the chest and the legs are the game's own, **and so is the
hand on the knife**: both head-locked. The run's `p2_knife_down70.png`, brightened (looking 70 degrees down), shows the game's right fist with the
blade out beside its cuff, not the stand-in's forearm; `p2_knife_down40.png` the same fist with the knife behind it. The player's own hands are not
drawn at all while the knife is up. (So until 2026-12-02: since then, with `emptyhands 1`, the default, the player's own hands are drawn at the
controllers and the knife isn't drawn: section 6.)

**Why the run found "no glove bone moves with the knife".** Its analysis paired each knife record with the gloves record of the same millisecond
(`kniferec.ps1`'s `byMs`). The recorder's milliseconds step 15-16 ms (GetTickCount64), so a pair is often another frame's: in the recording on the
disk at 07:23 (a held gun at rest), 318 of 2014 such pairs were another frame's. And a skinning matrix's place sits about 1.2 m from its joint (the
bind pose's), so a frame's turn of the hand in a slash moves it 20-40 cm: the 13-20 cm the run saw. knifehandtest K1 replays it: a hand holding the
knife rigidly, paired a frame off through a slash, shows the knife 55 mm off its hold and a 1.2 m skinning place moving 63 mm in a frame. On this
level both views of a frame have the very same arm bones (the 07:23 recording: bone 37 equal to the last bit in all 1007 frames), so pairing by the
frame is exact. **The game's own hand on the knife was therefore not measured yet**: section 4.4's step measures it frame-paired. (The second
session did, and it is not rigid on the wrist: the knife sways there 2.2 degrees at idle and turns up to 55 degrees through a slash, the game bending
its wrist bone; on the palm it is still at idle and the slash moves it in the fingers: section 4.8. The hold is taken on the palm since.)

### 4.3 Built (off by default): the knife in the hand (`src/knifehand.h`; skin.cpp `DrawKnifePart`; hands.cpp `KnifeInHandStep`)

**The design: the game's own hand and its knife, as the game draws them this very frame, moved together onto the player's glove.** No hold of the
mod's: every number of the hold is the game's, every frame. **Taken on the game's palm** (the gloves' bone 32, `knifehand::kAnchor`; since the second
session, section 4.8): on the glove's root, the wrist bone 37, the knife sways 2.2 degrees at idle and turns up to 55 degrees through a slash, because
the game bends its wrist bone against the hand; on the palm the knife is still within 0.07 mm at idle.

- **The right hand** (the knife's hand: the one that drew it at the hip, else the right, `knifehip.h`): the glove is the player's own at the right
  controller (the free right glove's place, hands.cpp's `g_rightFree`: the left glove's line-up mirrored), drawn with the game's own right hand
  relative to its palm (each of the gloves' bones 23-44 as inverse(bone 32) times the bone, from the gloves' colour draw: `skin::KnifeGameHand`; the
  palm's own entry the identity, so the palm is drawn exactly where the free glove's palm is). Every bone of the knife's four draws is placed by the
  knife's place on the game's palm of the same frame: drawn = glove * inverse(palm) * bone. So the knife sits in the fingers exactly as the game holds
  it this frame, its slash's own moves in the fingers included (the vanilla animation, frame by frame; kniferows.h's `kSlashPath` is its record), and
  the game's arm's sweep and its wrist's bend are gone: the knife follows the real hand, and the player's own wrist is the wrist (the glove's cuff rides
  the arm solved from the hand, as every glove's does).
- **The left hand** (drawn at the hip with the left, or taken there): the same hold mirrored onto the left glove (the gloves' bind spaces are each
  other's mirror image across x = 0: `handpose.h`), drawn = glove * S * inverse(palm) * bone * Z, with S = diag(-1, 1, 1) and Z = diag(1, 1, -1)
  the knife's own flat plane (its mesh is symmetric in its thickness, z -0.016 to 0.017 m: kniferows.h): a proper turn (determinant +1, its faces as
  they were), the mirror image of the right hand's knife, its edge on the mirrored side. The left glove's fingers are the game's right hand mirrored
  (`handpose::RightToLeft`: the left palm the identity too); the right glove is then the free glove (its fingers by the right controller), or folded
  away if not seen.
- **The arms:** both gloves are the player's own, so `DrawArms` draws them (its gate lets the knife in): the arms solved from the hands
  (PlaceForearms; the left forearm's cuff not widened when the knife is in the left hand, its glove the game's own hand mirrored at width 1), the
  chest and legs folded as with any gun, a hand whose controller isn't seen folded away (never the game's own hand of its knife pose at the view);
  never a gun's rig drawn lately (`DrawLauncherRig` is left out while the knife is in a hand). Free hands' 0.5 s bridge of a switch is left out for
  the knife (`KnifeBridgeOff`).
- **The switches** (the second session's films, section 4.8): free hands are put to sleep for the knife as soon as its own draws pair with the game's
  hand and no gun has been drawn for 3 frames (`knifehand::TakesHands`, asked by FreeHands before it decides it's awake), not 30 frames (about
  0.42 s) after the gun's last draw, when the gate used to refuse the knife all that while and the game drew it at the view beside the free glove. While
  the knife is wanted in a hand that can't hold it yet (a switch's gun still drawn or free hands holding one, its first pair not taken yet, its own
  put-away after a gun came) its draws are drawn nowhere (`knifehand::Hide`, `HandTargets::knifeHide`): never at the view. The wait for a first pair is
  limited: its first pair comes in the very frame the knife is first shown (Uprising: every shown frame paired), so a knife still with no pair after
  11 shown frames (0.15 s: the first and 10 more, `knifehand::kFirstPairFrames`) is on a level whose draws don't pair as Uprising's do, and from the
  next frame it is drawn as the game draws it, as before, said once: `Knife: its draws shown 11 frames with no pair with the game's own hand (...):
  drawn as the game draws it, not hidden longer` (skin.cpp counts the knife shown with no pair standing at its colour draw, `knifehand::NoteShown`;
  a few frames unseen go on counting, more than 30 start afresh). And the player's own gun's draws in a frame whose hand targets (the frame before's)
  still have the knife in a hand, the gun's first frame of a switch, are drawn nowhere too (skin.cpp's `KnifeInAHand` in DrawGun, DrawLauncher,
  DrawHeldPart and the rifle's parts in DrawArms, after the stamps that say the gun is drawn, so the next frame's gate gives the hands to it, and each
  after its check that the bones are the player's own: another soldier's sight or launcher tube, or any other draw with one of those keys, is drawn as
  the game draws it): never the gun in the knife's hand.
- **The knife going away:** the game makes the next weapon its weapon at the switch's key and goes on drawing the old one while it lowers it
  (Uprising's probe: its gun drawn till +0.72 s, the switch at +0.076 s). So the gate keeps the knife in the hand it was in last frame while the
  knife's own colour draw still pairs with the game's hand (the last two frames) and no gun is drawn yet: the hands go from the knife in the hand to
  the gun, never through the game's own put-away at the view (`knifehand::Step`'s `lastHand`); once a gun is drawn, the put-away's last draws are drawn
  nowhere (`Hide`).
- **One place a frame:** the knife's colour draw pairs its frame with the gloves' of the same frame (the pair, with that frame's palm and hand). Every
  draw of the knife in a frame (both views, the depth pass that comes before the colour pass, the tags and their chain) is placed by one pair, the one
  standing at the frame's first knife draw (the frame before's), and the glove holding it is drawn with that same pair's hand (`knifehand::Keep`). So
  the depth and colour passes, the two eyes and the fingers always agree, the knife moving in the fingers or not. A knife the game hides (its frame
  bone scaled to 1e-4) makes no pair, and with the knife in a hand it is drawn nowhere, as is a frame with no pair to place it by.
- **Refused** (the knife as the game draws it, said with why, a second apart at most; nothing said with `knifehand 0`): `knifehand 0` (the default);
  the knife not the game's weapon; the machete (its draws not measured in play); `knifehand 1` with the hold row not measured or its pictures not
  approved; the mod's hands off; a scripted moment, a cutscene or a fist fight (the stab's own scene: the game's arms); free hands holding a gun or a
  gun drawn in the last 2 frames (a switch: drawn nowhere meanwhile, above); a bare-arms level; the knife's hand not seen; the game's own right hand
  not read with the knife yet (drawn nowhere meanwhile while the Marines' gloves 13755 from 15051 are read: its first pair comes, within 11 shown
  frames or never: then the game's own, above; on every level whose arms aren't those gloves no pair ever comes: Dima's in Comrades and Kaffarov's
  start are a mesh the mod has no table for, `kaffarov.md`: there the knife stays the game's, never hidden, until that mesh's draws are found and its
  own hold measured the same way; Night Shift is Blackburn's, `weapons-catalog.md`).
- **The stand-in** (nobody in the headset, for the pictures): with `knifehand` on and the knife up or in a hand, the stand-in's left glove is drawn at
  the right glove's mirror image across the head's middle (hands.cpp's stand-in block, `knifehand::Mirror`), not under a rifle's handguard 30 cm ahead
  of the right hand: there it was 0.22 m beyond the left arm's reach, its shoulder was brought across the view and its sleeve hid the right hand, the
  knife in it and all (section 4.8). Mirrored, both hands are in sight and within reach, and the right and left modes' pictures are each other's mirror
  image. Said once each way: `Stand-in hand: the left glove at the right one's mirror image across the head's middle while the knife is up ...`. The
  mirror turns the left hand with the right: an aim yaw that brings the right hand across the middle brings the left across the other way, the arms
  through each other (`standin 1 -70 60` does: section 4.8), so section 4.4's poses keep the hands apart.
- **weapon.txt:** `knifehand 1` (only once kniferows.h's `kHold` is measured, its path recorded and its pictures approved by three judges:
  `HoldReady()`), `knifehand test` (the measuring sessions: on without the approval, said as a test), `knifehand test left` (the knife in the left
  hand, for the pictures: the stand-in's left), `knifehand 0` or no line (the default). `knifehold 30`: for 30 s the knife's frame on the game's
  right palm, frame-paired, a line a second, its rest's numbers in kniferows.h's own form and, at the end, the rest against kHold's and the slashes'
  path on the palm against kniferows.h's recorded one (section 4.4).
- **Lines:** `Knife: in the right hand (weapon.txt knifehand test: its hold not approved for players): the game's own hand on it, taken on its palm, the
  glove at the right controller (...); the palms in the view: the right glove's 14 degrees right and 37 down, 0.49 m from the head; the left's 14 left
  and 37 down, 0.49 m` (where each glove's palm is drawn: the pictures' judges find each hand by it); `Knife test: the knife in the right hand; the palms
  in the view: ...` (again when a glove moved 5 degrees or 5 cm, the stand-in on, a second apart at most); `Knife: drawn nowhere till a hand can hold it
  (never at the view): <why>`; `Knife: as the game draws it: <why>`; `Knife: its draws shown 11 frames with no pair with the game's own hand (the
  Marines' gloves read: this level's draws don't pair as Uprising's do): drawn as the game draws it, not hidden longer (knifehand.h kFirstPairFrames)`
  (never on Uprising); `Free hands: asleep: ... the knife takes the hands (weapon.txt knifehand: its draws pair with the game's hand, no gun drawn);`;
  `Knife hold: ...` (section 4.4). The first time the knife comes up in a session (input.cpp):
  `Knife: the knife up, drawn as the game draws it (weapon.txt knifehand 0, the default): the knife in the hand (knifehand 1) waits for kniferows.h's
  hold row (...: measured yes, its slash's path recorded yes, its pictures approved by three judges no; from ...)`, or with `knifehand test`
  `Knife: the knife up, weapon.txt knifehand test: drawn in the hand that holds it for the measuring session ...`.
- **AMD:** nothing new is read from the game's memory: the palettes are the mod's own copies of the uploads it already takes (`t_upload`), and the
  knife's draws are drawn with the mod's own palette (`DrawWithPalette`), as every held gun's.
- **Tests:** `tools/knifehandtest.cpp` (CMake target `knifehandtest`), 40 checks from the project folder (36 elsewhere: R3's four skipped, never
  passed, without the recording in the working folder's `build\survey`): D1-D2 the draws, the gloves' numbers and the palm as the anchor; M1-M4 the matrices, the right placing, the left, the
  hand's table on the palm (the palm drawn at the glove's place, on the old wrist anchor turned 30 degrees with a bent game wrist); M5 one place a
  frame; G1 the gate; G2 free hands asleep for the knife; G3 the hide and its wait's limit; G4 a gun to the knife frame by frame (the old way 35 frames
  of the game's knife at the view, now none, the knife in the hand 3 frames after the gun's last draw); G5 the knife to a gun frame by frame; G6 the
  wait for a first pair frame by frame (paired from the first shown frame in either view, or 5 frames late: never at the view; never paired: hidden 11
  frames, then the game's own, said once); A1 the stand-in's mirror; R1 kniferows.h's rows and the hold's numbers, as shipped and once approved; R2
  the recorded slash path's shape; R3 the recording itself (the idle on the palm and on the wrist, the meter over it, the first slash's path frame for
  frame, all 1007 frames drawn as the code draws them, right and left: the knife on each of the 22 finger bones as the game has it); K1 the meter on
  the palm; S1 the wiring read from skin.cpp, hands.cpp and input.cpp (the gun guards each after its check that the bones are the player's own, the
  wait's count fed to the gate); T the time.

### 4.4 The measuring step, the side-by-side pictures and the table

**The table: `src/kniferows.h`'s `kHold`, on the game's palm, and `kSlashPath`.** Filled on 2026-12-02 from the second session's recording
(`build\survey\s2_knife_allrec14.bin`, frame-paired offline: section 4.8); only `approved` is left, for the judges. Until it's true, `knifehand 1`
refuses in every build (said: `its side-by-side pictures ... aren't judged yet by three judges`).

| Field | From | Now |
|---|---|---|
| `rel` (12 numbers) | the recording's 185 idle frames, the knife's frame on the palm, their mean; `knifehold`'s rest line prints the same live | `{0.3870, 0.5047, 0.7717, -0.5343, 0.7370, 0.3336, -0.5878, 1.0666, -0.5541, 0.7962, -0.2428, 0.2050}` |
| `palmOnKnife` (3) | inverse(rel) times the palm's middle | (8.79, -0.82, -0.07) cm: on the grip's span along the knife (y -4.5 to +8.7 cm), 8.8 cm off its axis |
| `tipInHand` (3) | rel times the knife's tip | (-65.8, 98.5, 1.0) cm in the gloves' bind space |
| `slashMm`, `slashDeg` | the farthest the knife's frame went on the palm through the two recorded slashes | 147.0 mm, 25.5 degrees |
| `measured` | the rest from the game, frame-paired | true |
| `path` | the slash's path recorded (`kSlashPath`: 108 frames from the press) | true |
| `approved` | step 7: three judges, each given only the pictures, find nothing wrong | **false** |
| `where` | the session | Uprising, SaveAfterIntro, 2026-12-02, DLL 96ba2a3 |

**The next session** (the third; nobody in the headset, never at night with someone in the headset; the owner's save backed up first,
`build\saves\user_live_*`, put back after; a quiet PC). The DLL from this branch (the old one kept as `bf3vr.HHMM.dll`). Self-test and the never-break
list first.

1. **Uprising, the knife alone.** Load `build\saves\up_SaveAfterIntro_2026-12-02` as the live save, resume, or LOAD LAST CHECKPOINT after the dig-out
   (`Ammo: the soldier's slots: 0 Knife`). **No `knifetest` line anywhere in this runbook** (it is the prompts' test: with the stand-in on it squeezes
   a grip and taps Fire at a knife prompt, the stab's among them), so the knife's first `Knife: ... up` line doesn't come headless (input.cpp says it
   only in a focused session's knife step or with `knifetest`): don't wait for it; step 2 reads the build's row instead.
2. **weapon.txt** (the hand-over state plus, each on a line of its own): `emptyhands 0` (section 6: with empty hands on, the default since
   2026-12-02, `knifehand 0` shows the player's own hands and no knife, so step 4a's pictures of the game's own arms and knife need it off; `knifehand
   test` and `knifehold` give the game's hand back anyway), `standin 1 -30`, `forceheadless 1`, `streamview 0` and, for 2 s first,
   `knifehand 1`: the log says `Knife: the knife in the hand that holds it, the game's own hand on it (weapon.txt knifehand 1): only once ...` and,
   the knife up, `Knife: as the game draws it: its side-by-side pictures (the game's hand and ours) aren't judged yet by three judges (kniferows.h's
   hold row)` (its rest and path measured, not approved: this branch's row; `isn't measured yet` is an older DLL: stop). Nothing of the knife changes
   with it (the game's own knife and arms, as with no line). Then `knifehand test` in its place and `knifehold 40`. The log: `Stand-in hand: the left
   glove at the right one's mirror image across the head's middle while the knife is up` and `Knife: in the right hand (...): ...; the palms in the
   view: the right glove's about 14 degrees right and 37 down, about 0.5 m from the head; the left's 14 left and 37 down` (write the numbers down: they
   say where to crop). If the mirror line doesn't come, stop: the pictures would show the left arm across the right hand again.
3. **Measure.** Hold still 10 s: `Knife hold: at rest (1 s within 2 mm and 1 degree on the game's right palm): kniferows.h kHold's numbers: rel
   {...}`. Then three slashes (the left mouse button clicked 0.1 s by SendInput, 2 s apart, the game in front), then still 5 s. The lines a second
   say `on the palm since the rest: idle within A mm and B degrees (the rest holds: yes), moving up to C mm and D degrees (its grip's middle G mm, its
   tip T mm) ... (a slash seen: its path the game's, followed frame by frame); the game's wrist bone 37 bent W degrees on the palm`. At the end:
   `Knife hold: over, N frames paired (M left out ...): the rest on the game's palm {...}, X mm and Y degrees from kniferows.h kHold's (the same hold);
   at idle since it within A mm and B degrees (the rest holds: yes)` and `Knife hold: through the slashes the knife moved on the palm as the game
   animates it: its frame up to C mm and D degrees, its grip's middle G mm, its tip T mm ... (kniferows.h's recorded path: up to 147.0 mm and 25.5
   degrees ...)`. **Pass:** the rest line came; "the same hold" (within 2 mm and 1 degree of kHold's); the rest holds (A at most 5 mm, B at most 3
   degrees); C within 15 mm of 147 and D within 3 degrees of 25.5. **Fail:** write the numbers down and change nothing in kniferows.h (the next builder
   compares them with the recording).
4. **The side-by-side pictures, the right hand.** Each with `burstnow 1` (both eyes, `streamview 0`), in four poses that keep the two hands apart
   (computed offline from the stand-in's own numbers, input.cpp's `kStandInAim` and `build\standin.txt`'s grip; the log gives the real places):
   `standin 1 -30` and `standin 1 -70` (the hands ahead: they follow the head's pitch, so both give the same places in the view, the right palm about
   14 degrees right and 37 down, 0.48 m, the hands about 19 cm apart; -70 lights them otherwise), `standin 1 -70 -60` (the stand-in's aim 60 degrees
   left: the right hand turned in, its palm about 21 degrees right and 18 down, the hands about 34 cm apart, pointing at each other: look at the knife's
   tip against the left glove) and `standin 1 -50 30` (turned out 30 degrees: about 15 degrees right and 43 down, 19 cm apart; if the blade leaves the
   picture's lower edge there, `standin 1 -40 20`: about 20 right and 42 down, 25 cm apart). **Not `standin 1 -70 60`** (the second session's): with the left glove mirrored, the right palm comes about 11 degrees left of the middle and the left 11 right, the
   arms through each other (section 4.8). **a.** `knifehand 0`: the game's own arms and knife at the view; **b.** `knifehand test`: the knife in the
   stand-in's right hand. The palms' places: the `Knife: in the right hand ...` line as the knife comes, then a `Knife test:` line whenever a glove
   moved 5 degrees or 5 cm (so none for -70 after -30: the same places; use the last line); a palm more than about 45 degrees off straight ahead is at
   the picture's edge: say so and skip the pose. **The arms first, both, in every pose** (a pose that fails here isn't judged for fingers; its pictures
   are kept as a failure, and any such picture fails step 7): the `Bare arms: left ...` and `Bare arms: right ...` lines of the pose's second each say
   `the shoulder brought along` 0.05 m or less, never `not brought along: the hand ... beyond the arm's reach` (the second session's left arm: 0.18
   m beyond at -60, its shoulder dragged, the torn sleeve: section 4.8); for the gloves' own numbers too, `log 1` in `build\arms.txt` (taken out
   after: the hand-over has no arms.txt) gives `Arms: left reach ...` lines, `brought along` 0.05 m or less; and in the pictures no sleeve, forearm or
   shoulder stretched, smeared, torn or detached, either arm, no arm through the other or through the body. Then crop each glove at its place, the
   game's right fist and ours at the same scale, side by side (one picture each pose). The same hand round the same knife (the fingers are the game's
   own, bone for bone): judge finger by finger: the index finger's place on the grip (not on the guard, not through it), the thumb's side and where its
   tip rests, the palm against the grip, every finger closed on it with no gap (hovering) and none through the grip, the guard or the blade, the
   wrist's bend natural for where the hand is; the right glove lit like the left (a black glove or knife is a depth pass drawn without its colour: say
   so).
5. **The slash films, timed by the log.** A film holds 16 pictures (depth3d.cpp `kBurstMost`), copied frame by frame and written at its end, so
   `burstnow 16 1` is 16 frames, 0.22 s at 72 a second, and weapon.txt is read every 0.3 s, so a film starts 0 to 0.3 s after its line is written.
   Each film is therefore placed by its own log line, `Depth 3D: burst: 16 textures ready` (its first picture's frame), against the click's time (the
   session's own SendInput stamp, the log's clock): picture i of a film taken every E frames is frame (ready - click) x 72 + i x E after the press,
   give or take one; write that number on each picture. The recording says what to look for (kniferows.h `kSlashPath`): frames 5-6 after the press
   (70-90 ms) and 34-35 (470-490 ms) the game's own knife is 10-15 cm off its palm for a frame or two (its knife and hand palettes a fraction of a
   frame apart while the arm sweeps 13-29 cm a frame), and from frame 36 the recovery carries it 7 cm along the palm, coming back 2 mm a frame while
   it turns up to 24 degrees about its grip, for about 0.6 s (back at rest by frame 107, 1.5 s). At -30, three takes, each once with `knifehand 0`,
   once with `knifehand test` and once with `knifehand test left`:
   - **a. the strike, frames 0-15:** write `burstnow 16 1`, watch the log for its `textures ready` line and click (0.1 s) within 50 ms of it: the film
     holds about frames -3 to 12, 5 and 6 among them. Keep it only if (ready - click) is between -0.05 and 0 s; else take it again 2 s later.
   - **b. the recovery's jump, frames 34-35:** click first, then write `burstnow 16 1` 0.15 s after the click; keep the take only if its `textures
     ready` came 0.27 to 0.47 s after the click (the film then holds frames 34 and 35); otherwise click again 2 s later, up to 8 tries (say how many).
   - **c. the drift, frames 36-107:** write `burstnow 16 7`, click within 50 ms of its `textures ready`: every 7th frame from about 0 to 105 (1.5 s),
     the drift's whole length.
   In the `knifehand 0` films the knife sweeps across the view; in the others it stays in the hand at the controller, the fingers moving as the game's.
   The hand follows the game's path frame by frame: say for each picture (by its frame after the press) whether the knife is in the fist, and if not,
   how far out, above all frames 5-6, 34-35 and 36-80 (a judge's question, then the owner's: the game's own path, or a path without its two jumps).
6. **The left hand:** `knifehand test left` (the stand-in's left hand holds it, the right free): the pictures of steps 4 and 5 again. The stand-in's
   hands are each other's mirror image, so each left picture is the right one's mirror image: put the right one flipped beside it. The knife the right
   hand's mirror image (its edge on the mirrored side), the left glove's fingers the game's right hand's mirrored. Look at the left wrist too: the
   forearm's cuff as wide as the glove it joins, no step or gap at the wrist.
6b. **The switches, filmed, timed by the log.** Load `build\saves\up_OutsideBazaar_2026-12-02` (the Parking Lot: the AKS-74u in slot 0, the M67, the
   knife), `knifehand test`, `standin 1 -30`. The moments to catch last a frame or a few, at a time after the key the log gives (the second session's
   `bf3vr_1202s2_parkinglot.log`): **gun to knife**, the gun lowered for about 0.2 s, then the knife in the hand 3 frames after the gun's last draw
   (`Knife: in the right hand ...`, about 0.25 s after the key); **knife to gun**, the gun's first draw about 0.2 s after the key (`Held gun: 17991
   indices in hand`: 0.20 s there), the frame the knife's targets still stand and the gun is drawn nowhere. So: press the game's key first (6 for the
   knife, 1 for the gun; by SendInput, the game in front), then write `burstnow 16 1` within 0.05 s of it (its `textures ready` comes 0-0.3 s after the
   write). **Keep a film only if** its window, from its `textures ready` line to 0.22 s after it, holds the moment's line (`Knife: in the ... hand`
   coming; `Held gun: ... in hand` going) with at least 3 frames (0.04 s) before it; otherwise switch back, wait 2 s and take it again, up to 8 tries
   each way (say how many). Each way with the right hand, then with `knifehand test left`; then once each way `burstnow 16 3` (the whole switch at
   every 3rd frame, 0.67 s) written within 0.05 s of the key. Write on each picture its time after the key. **Pass:** no picture with the knife at the
   view (head-locked, the game's own arms) or loose beside a glove as it comes or as it goes; as it goes the knife stays in the hand until the gun
   comes, then the gun is in the hands; never the gun in a glove holding the knife; no sleeve, forearm or shoulder stretched, torn or detached, no arm
   through the other. The log as it comes: `Knife: drawn nowhere till a hand can hold it (never at the view): free hands hold a gun, or a gun is drawn
   (a switch)`, then `Free hands: asleep: ... the knife takes the hands ...` and `Knife: in the right hand ...` in the same millisecond, about 0.05 s
   after the gun's last draw (not 0.6-0.7 s after the key as in the second session: write down the time from the key to `in the ... hand`), and never
   `Knife: its draws shown 11 frames with no pair` (Uprising's draws pair); as it goes, `Held gun: ... in hand`, then `Knife: drawn nowhere till a
   hand can hold it ...` or `Knife: as the game draws it: free hands hold a gun ...` with the knife's draws over.
6c. **The stab's scene with the knife in the hand** (section 4.5; the second session's part 3 reached it). A fresh launch with
   `build\saves\up_SaveAfterSneak_2026-12-02` as the live save (a swapped save isn't read by LOAD LAST CHECKPOINT), the knife alone, `knifehand test`,
   `standin 1 -30`: walk crouched from the door to about 0.7 m from the prompt's point (-141.90, -103.33) (the second session's (-142.61, -103.28))
   till `Use: the game targets a scripted prompt ID_H_INT_SP_EARTHQUAKE2_STAB`, then the game's Fire, the left mouse button 0.3 s by SendInput. The
   second session's times from the click: the kit's gun read at +0.09 s (`Ammo: the gun in hand has 31 rounds loaded`), the scene's camera at +0.42 s
   (`Camera: a scripted scene begins`), its end 5.0 s later (`Views: the game draws from its scripted camera no more`), the AKS-74u's first draw 0.56
   s after that (`Held gun: 17991 indices in hand`). Three films, each from the save again: **a.** `burstnow 16 3` with the click within 50 ms of its
   `textures ready` (the lead-in and the scene's first frames, about +0 to +0.67 s); **b.** `burstnow 16 1` kept only if its window holds the
   `Camera: a scripted scene begins` line with 3 frames or more before it (the lead-in's last frames, frame by frame; up to 8 tries); **c.**
   `burstnow 16 3` written right after the `... scripted camera no more` line (the AKS-74u coming up). **The log:** from the click to the scene's
   camera, write down each `Knife:` line and its time (expected: the knife kept in the hand while its draws still pair, the gate's going case once the
   kit's gun is the game's weapon, then `Knife: as the game draws it: a scripted moment (the game's own arms)` by the scene's first camera line at the
   latest); after the scene `Free hands: awake (the AKS-74u in hand)` with no `Knife:` line saying the knife is in a hand. **Pass:** no picture with
   the knife at the controller while the game's own arms do the stab, none with two knives or a knife loose, no knife at the view or loose while the
   AKS-74u comes up, no stretched or torn sleeve. **Fail:** write down the frames and the lines (the case to fix: the stab answered while the knife is
   in the hand, before the game's camera says so; the fix would take the prompt's answer itself, knifeprompt's tap, as the scripted moment's start).
7. **The judges:** three agents, each given only the pictures of steps 4, 5, 6, 6b and 6c (no notes, no log, no other judge's answer; each picture
   named by its pose or its frame after the press or the key), each answers: are both arms whole in every picture: any sleeve, forearm or shoulder
   stretched, smeared, torn or detached, either arm, any arm through the other or through the body (a yes fails that picture whatever the knife does:
   arms-never-stretch); does each hand hold the knife; which fingers are wrong; does anything hover or pass through; is the knife ever at the view, at
   the controller in the stab's scene, or loose; is it ever out of the fist in the slash films, at which frames and how far. Only when all three find
   nothing wrong in every picture: `approved` true in kniferows.h, rebuild, every offline test again (none needs changing: R1 and K16 hold the row as
   shipped and approved).
8. **Then** the owner's try in the headset: `knifehand 1` (with `knifehip 1` and `knifeswing 2` as section 3's runbook).

**Put back after:** weapon.txt to its hand-over state (`standin 0`, `forceheadless 0`, the `knifehold`, `knifehand` and `emptyhands` lines out), `build\arms.txt`
as it was before step 4 (the hand-over has none), the owner's save.

**What only the owner can prove** (after step 7): the knife in his own hand at the controller, still and slashing (whether the game's path in the
fingers feels right), the left hand's knife, the switches by the hip and B, the stab by grip and its scene with the knife in his hand (whether the
moment before the game's camera takes over feels right).

**Which draws and bones, for a recording instead** (`allrec 14`, build\reloadrec.bin): the knife's colour draw 4380 from 0 (its bone 0 the knife's
frame) and the gloves' colour draw 13755 from 15051 (bone 32 the right palm, the hold's anchor; 37 the right wrist; 23-44 the right hand; the right
palm's middle is (-0.505, 1.129, 0.150) in the gloves' bind space). Each record's header has the frame's number (its second word, as `Record` writes
it): pair the knife and the gloves **by that frame number**, never by the millisecond (the first run's mistake: section 4.2). The hold is
inverse(gloves' bone 32) times the knife's bone 0, per frame; knifehandtest R3 reads the second session's recording this way.

### 4.5 What only the game can prove (before `knifehand 1` is offered to the owner)

- The rest on the palm, live: the DLL's `knifehold` lines say the same hold as the recording (step 3).
- The knife in the right glove and in the left, both hands in sight (the stand-in's mirror), the fingers round the grip as the game's (steps 4, 6).
- The slash: the knife following the game's own path in the fingers, and whether its two jumps (10-15 cm for a frame or two) and its recovery's 7 cm
  drift show in the hand (step 5).
- The knife's depth pass and colour pass coincide in the hand (no black or doubled knife: every draw of a frame is placed by one pair, the frame
  before's, the fingers by that pair's hand too: offline exact, knifehandtest M5; the game must show the passes are those draws); the right glove lit
  like the left.
- The gloves with the knife up: the arms solved, no arm stretched, torn or through the other, the chest folded as with guns, the free hand at its
  controller; with the knife in the left hand, the left cuff as wide as its glove (steps 4, 6, 6b, 7).
- The dog tags and their chain: hidden as the game hides them, or riding the knife as the game has them.
- The switches in and out (the hip, B, a kit, a death): no frame of the knife at the view or loose as it comes up, none as it goes; the knife in the
  hand within a few frames of the gun's last draw (free hands asleep for it); the gun's first frame drawn nowhere, never in the knife's glove (step 6b);
  other soldiers' sights and launcher tubes drawn as the game draws them while the knife is held (the Parking Lot's soldiers in step 6b's films).
- The stab's own scene (step 6c) and the stealth kills: the scripted moment gives back the game's own arms with its knife (by its first camera frame at
  the latest: the lead-in between the click and the camera, 0.42 s in the second session, is what the step films), and nothing of the knife is in a
  hand while the kit's gun comes up after it.
- A second level of the Marines' gloves: Operation Guillotine's atrium guard (the knife drawn by the hip with `knifehip 1` or B with `slotkeys 1`
  before his zone, `knifehand test`): the knife in the hand as in Uprising (`Knife: in the right hand ...`); if that level's draws don't pair, the
  line `Knife: its draws shown 11 frames with no pair ...` once and the game's own knife, never hidden longer than 11 frames (step 6b's film at the
  knife's coming says which). Night Shift's stairs guard (Blackburn's arms, the knife forced 0.5 s before its prompt) the same way; Comrades and
  Kaffarov's start are Dima's arms: the game's own knife there, never hidden.
- The frame rate: unchanged (the placing costs about 1 us a draw offline; the gloves' bones copied once a gloves' draw while the knife is up or watched).

### 4.6 The machete and the claymore

The machete is the same design on its own mesh (Comrades' wire cut forces it for a 4.63 s scene: no hands there; Kaffarov's kit carries it, and
the hip draws it as the knife): its draws (3990 from 0, 3990 from 3990, from its files) are in knifehand.h's list but never moved until a `drawscan`
with the machete up confirms them (`measured` false: the knife in the hand refuses it, "its draws aren't measured in play yet"), then section 4.4's
step for its own hold. **Done 2026-12-09: section 9** (its draws confirmed in Comrades, its own hold fitted offline, off for players till the owner's
look). The claymore by hand (E7): taken from the right chest (the owner's layout), set down by opening the hand near the floor or by
the trigger (the game's own placing), its mesh above: its draws and hold measured the same way first.

### 4.7 The settle of the knife in the hand after its review (2026-12-02)

Each finding judged by reading the code; each real one fixed with a check that fails without the fix. The grenade's findings of the same review are
in `docs/research/grenades.md` ("The settle").

| Finding | Verdict | What changed | Rows |
|---|---|---|---|
| Filling in `kHold` as step 4 says (`measured`, `rigid` true) failed knifehandtest R1 twice and knifetest K16 once: both pinned the row empty, so the measuring session's own rebuild broke the offline tests | real | R1 and K16 rewritten to hold as shipped and as filled in (the gate's refusal by the row's state, every state of it; Missing() the hand's row while owed, then the swing's; Ready with none), R1 checking the filled-in numbers were copied right; steps 4 and 7 say no test needs changing | R1, K16 |
| The knife left the hand for the game's whole put-away: the gate followed the game's current weapon, which changes at the switch's key while the game still draws the knife lowering it | real (`knifehand` on only) | the gate keeps last frame's hand while the knife's colour draw still pairs (the last two frames) and no gun is drawn; step 6b films both switches, both hands; 4.5 asks for no frame of the knife at the view as it goes | G1 (the going cases and a switch frame by frame: 30 drawn frames left to the game before) |
| The knife's depth pass (the frame before's place), its colour pass (this frame's own pairing) and the glove holding it (the frame before's hand) came from different frames; two views, two places | real (exact only for a rigid hold) | one place a frame: every knife draw of a frame by the pair standing at its first knife draw, the glove by that same pair's hand (`knifehand::Keep`, `PairHand`) | M5 (on a hold moving 3 mm and 2 degrees a frame, the first way's depth and colour passes a whole frame's move apart, 3 mm and 2 degrees; now 0 within a frame), S1 |
| `knifehold`'s meter took frames the knife in the hand refuses (a knife the game hides, scaled to 1e-4): a rest over such a stretch would print rows 1e-4 long, a hide's jump read as the knife moving on the hand | real (the measuring session) | `knifehand::Note` takes only a rigid wrist and knife (the frames DrawKnifePart pairs), counts the rest (`left out`), and starts the knife's own move afresh after them | K1 (a 1.3 s and a 0.4 s hide: 122 frames left out, the rest the hold's, still rigid) |
| With the knife in the left hand the left forearm's cuff was widened (1.15) where it joins the game's own hand, mirrored at width 1 | real (`knifehand` on, the left hand) | no widening on the knife's left hand, as on the game's own left (PlaceForearms); step 6 looks at the left wrist | S1 |
| The first `Knife:` line as the knife comes up said "drawn as the game draws it" even with `knifehand test` drawing it in the hand, and once `kHold` is filled in would name the swing's speed as what the hand waits for | real (the log and the players' report) | the line says the knife in the hand's own state: the mode, and the one row that gates it (the hold row, measured, rigid, approved); the machete's unmeasured draws | S1, K16 |

### 4.8 The second session (2026-12-02, DLL 96ba2a3): the knife in the hand's defects traced, and its hold from the game's own moving hold

The second session (`build\handover\SESSION2_2026-12-02.md` parts 2 and 4, nobody in the headset, the stand-in on; its pictures in
`screenshots\s2_1202\` `s2_knife_*` and `p4_kswitch_*`, its logs `build\logs\bf3vr_1202s2_filmknife.log` and `_parkinglot.log`, its recording
`build\survey\s2_knife_allrec14.bin`) failed every knife picture with every judge. Each defect below was traced in the pictures (brightened, cropped,
both eyes), the log and the code; each change is behind `knifehand` (off by default: with no line nothing of it runs) and has its offline rows.

| Defect (the session's judges and critic) | What it is | What changed | Rows |
|---|---|---|---|
| (a) In the right hand the knife is not in the glove at -30 or -70, still or slashing; turned 60 degrees a dark unlit blade lies 20-30 cm away | **The glove judged was the left one.** The stand-in puts its left hand 30 cm ahead of the right hand's aim and 7 cm under it (input.cpp `StandIn`: under a rifle's handguard), 75 cm from the head; that is 0.22 m beyond the left arm's reach (the log's `Bare arms: left ... the hand 0.22 m beyond the arm's reach`), so the arm solver brings its shoulder along and the left upper arm's sleeve crosses the lower middle of the view, in front of the right hand (about 15 degrees right, 37 down, 0.49 m from the head). The visible glove (relaxed, the watch on its back as the game's left glove has it, 23 degrees down and 3 right) is that left hand. The yaw-60 picture brightened 4 times (`s2_knife_rest_p70_yaw60_right_00_L.png`, the box from (400, 1500), 900 x 900 px) shows the right glove beside the sleeve, its fingers round the knife's grip, the pommel above the fist, the blade out toward the lower left: **the knife is in the right glove**, dark but textured (in the sleeve's shade), not black. The "20-30 cm" is from the left glove. | The stand-in's left glove at the right one's mirror image across the head's middle while the knife is up or in a hand with `knifehand` on (hands.cpp; `knifehand::Mirror`): both hands in sight and within reach. The `Knife: in the ... hand` line (and `Knife test:` as the stand-in's hands move) names where each glove's palm is drawn in the view, so a judge crops the right one. Step 4 asks for the right glove lit like the left. | A1, S1 |
| (b) A second bare forearm appears | The right arm's own forearm: its hand hidden behind the left sleeve (in the yaw-60 picture the forearm lying across the right side leads under the sleeve to the right fist at the lower left). | The same: with the mirror both forearms lead to their own gloves in sight. | A1 |
| (c) In the left mode the knife fist is on the same arm, in the same place, as the "right" glove; the switch films' right and left modes look alike | Both were the left arm: in the right mode its glove is the free hand, in the left mode it holds the knife, as it should (`Knife: in the left hand`). The right hand was hidden in both. | The same: the two modes' pictures are each other's mirror image (step 6 puts each right picture flipped beside its left one). | A1 |
| (d) The free hand vanishes in both modes | In the left mode the free right hand was behind the left sleeve (seen in the yaw-60 picture: the open right glove at the lower left); in the right mode the "vanished" free hand was the visible glove. With both controllers tracked (a player) nothing of this happens. | The same. | A1 |
| (e) R_knife2gun_11 shows the gun in the knife arm's glove | Picture 11 is the AKS-74u's first frame in the hands at the stand-in's rifle hold: its handguard over the stand-in's left glove, which the stand-in puts exactly there; the next frame the left arm is the game's own left hand on the gun (`Arms: the game's own left hand on the AKS-74u` at 11:05:45.526). But a real gap behind it: in a gun's first frame the hand targets are the frame before's, the knife still in the hand, so the gun was placed at the right hand whose glove still had the knife's fingers, and a last draw of the knife could come with it. | A gun's own draws in a frame whose fresh targets have the knife in a hand are drawn nowhere (skin.cpp `KnifeInAHand` in DrawGun, DrawLauncher, DrawHeldPart and the rifle's parts in DrawArms), after the stamps that say the gun is drawn, so the next frame's gate gives the hands to it; the knife's own last draws after the gun came are drawn nowhere (`knifehand::Hide`). | G5, S1 |
| (f) L_gun2knife_10 shows a loose knife beside the glove | The game's own knife at the view (head-locked, rising from below in its deploy) beside the free right glove: the gate refused the knife (`free hands hold a gun`) while free hands stayed awake for `kGoneFrames` (30 frames, 0.42 s) after the AKS-74u's last draw ("drawn lately"), and the game drew its knife meanwhile. | Free hands sleep for the knife as soon as its draws pair with the game's hand and no gun has been drawn for 3 frames (`knifehand::TakesHands`, FreeHands); while the knife waits for a hand its draws are drawn nowhere (`knifehand::Hide`, `HandTargets::knifeHide`). | G2, G3, G4, S1 |
| (g) On the way in, 0.6-0.7 s of "as the game draws it" before "in the hand" | The gun's own put-away (about 0.2 s: R_gun2knife's pictures 0-2) plus free hands' 30-frame window: `Free hands: asleep: no gun drawn lately` came in the same millisecond as `Knife: in the right hand` (11:04:53.104, 0.63 s after the key; the left 35.304, 0.63 s). | The window is cut for the knife (G4: the old way 35 frames of the game's knife at the view, now none, the knife in the hand 3 frames after the gun's last draw). What remains is the game's own put-away of the gun: the gun in the hand meanwhile, the knife drawn nowhere. | G4 |
| (h) At -60 degrees a torn or stretched sleeve (the critic's; the session called it a test pose) | **The left arm, dragged by the old stand-in's left hand.** `s2_knife_rest_p70_yawm60_right_00_L.png` brightened 3.5 times: the right forearm comes in from the right edge to the right glove about 20 degrees right of the middle; just left of it the left upper arm's camo sleeve, end on, with a long smeared band from it to the lower right corner. The log of that second (10:11:08.576-10:11:11.577, `standin 1 -70 -60`): `Bare arms: left ... the elbow end 0.48 m from the shoulder (the upper arm 0.30) ... its sleeve off, the shoulder not brought along: the hand 0.18 m beyond the arm's reach from the body`; the right `the elbow end 0.26 m ... the shoulder brought along 0.00 m` (in reach). So the old left hand (30 cm along the aim, about 0.8 m below the head at -70 -60) was out of reach, its shoulder dragged 0.18 m toward it and the chest's cloth tied to the chest stretched after it: "Mr. Elastic" from the stand-in, not from the knife's hand, nor from the right arm crossing (it was in reach: 0.25-0.28 m in all four poses). The same left arm was 0.22 m beyond at -30 and -70 and 0.13 m at +60. | The mirror puts the left hand where the right one's twin is, so it is in reach whenever the right is. But the mirror also turns it with the right: computed from the stand-in's own numbers (`kStandInAim` (0.08, -0.25, -0.45) m from the head turned by its pitch and aim, `build\standin.txt`'s grip 1.6 cm right, 3.5 down and 7.4 back of the aim), `standin 1 -70 60` puts the right palm about 11 degrees left of the middle and the left 11 right (the hands crossed by 15 cm: the arms through each other), `standin 1 -70 30` about 2 degrees off the middle (the hands 3 cm apart). Section 4.4 step 4 drops `-70 60` and takes `-70 -60` (21 degrees each side, 34 cm apart) and `-50 30` (15 degrees each side, 19 cm apart) for the hand's two sides, checks both arms' reach lines and the pictures for any stretched, torn or crossed arm first, and step 7 fails any picture that has one. | A1 (the mirror); step 4 |

**The hold, from the game's own moving hold** (the recording, 1007 frames paired by their frame numbers, every one with the knife's colour draw and the
gloves'; read again offline, knifehandtest R3 reads it the same way):

- **On the wrist bone 37 the knife is not still:** at idle two frames up to 2.9 mm and 2.22 degrees apart; through a slash up to 147 mm and 56
  degrees. The game bends its wrist bone against the hand (it turns up to 55 degrees on the palm in a slash). Taken on the wrist, the drawn palm turned
  with it, away from the controller the player holds (R3: up to 56 degrees on the recording).
- **On the palm, bone 32, it is still at idle:** within 0.07 mm (and the float's 0.03 degrees) of its rest over the 185 idle frames, and so on the
  finger bones that move with the palm. **So the hold is taken on the palm** (`knifehand::kAnchor`): the hand's table and the knife's place are on it,
  the palm drawn exactly where the free glove's palm is, the game's wrist bend left to the player's own wrist (the glove's cuff rides the arm solved
  from the hand). kniferows.h's `kHold` is that rest (`rel`, `palmOnKnife` (8.79, -0.82, -0.07) cm on the knife: on the grip's span, `tipInHand`).
- **Through a slash the knife moves in the fingers as the game animates it** (kniferows.h `kSlashPath`, the first slash frame by frame; the second the
  same a frame earlier): frames 5-6 after the press (70-90 ms) the knife 118-136 mm off its rest on the palm with only 9-10 degrees of turn while the
  knife's grip moves 176-288 mm a frame (the game's knife and hand palettes a fraction of a frame apart in the fastest sweep); frames 7-33 within 1-22
  mm and under a degree; frames 34-35 (470-490 ms) 141 and 86 mm, 25.5 and 18 degrees (the same jump into the recovery); then the recovery: the knife
  72 mm along the palm, coming back about 2 mm a frame while it turns about its grip up to 24 degrees by frame 71 (the tip 111 mm), within 2 degrees by
  frame 82 (1.1 s) and 0.1 degree by frame 107 (1.5 s). The fingers move too: bones 23, 24, 28, 30 and 35 stay with the palm, the others turn up to
  3.9-15.6 degrees on it.
- **The code follows it frame by frame** (the vanilla animation, as asked): the knife and every finger bone of the frame placed on the palm by the same
  pair, so knife and fingers move together as in the game (R3: all 1007 frames drawn as the code draws them, the knife on each of the 22 finger bones as
  the game has it within 1e-6, right and left; the palm still at the glove). Whether the two jumps and the drift show at the controller is what the
  slash films at every frame must show (section 4.4 step 5); if they do, the owner decides between the game's own path and a path without its two jumps
  (a filter, not built).
- **The meter (`knifehold`) on the palm** gives the rest after 1 s and the slashes' path; idle only after the knife has been still 30 frames (the
  slash's tail settles slowly: at +1.1-1.3 s the knife moves 1-3 mm a frame while it still turns 2-5 degrees back in the fingers, which the second
  session's rule took for idle sway). R3 runs it over the recording: the rest 0.04 mm from kHold's, the idle within 0.1 mm and 0.03 degrees, the path
  up to 147.0 mm and 25.5 degrees (kHold's `slashMm`, `slashDeg`).
- **The gate:** kHold `measured` and `path` true (from the recording), `approved` false: `knifehand 1` still refuses (`its side-by-side pictures ...
  aren't judged yet by three judges`); `knifehand test` runs it for the next session.

**Not changed, and why:** the stand-in's left hand for every other test (only with the knife up and `knifehand` on); the game's own knife with
`knifehand 0` (the default: nothing of this section runs, the gun guards and the hide included: the targets' knife hand is -1 and the hide false);
the grenade's hold line (`grenadeprobe`), still said on the wrist as its lane wrote it.

### 4.9 The settle after the review of fd7d996 (2026-12-02)

Each finding judged by reading the code (real only where the failure can be shown); each real code finding fixed with a check that fails without the
fix (five mutations of a scratch copy, each caught: N1 the DrawArms guard put back before the bones' check, S1; N2 Hide without its limit, G3 and G6;
N3 the wait restarted by any gap over two frames, G6; N4 skin.cpp not counting, S1; N5 hands.cpp not feeding the count, S1). Everything stays behind
`knifehand` (off by default; with no line the code behaves as main b01a563).

| Finding | Verdict | What changed | Rows |
|---|---|---|---|
| The rifle-part guard in DrawArms came before its check that the bones are the player's own: with the knife in a hand every draw with a key of the rifle's parts (the ACOG's body, reticle 12 from 0, glass, cable, the M320 tube's three) was drawn nowhere, another soldier's sight or launcher and any world or HUD draw of 12 indices from 0 included | real (medium; `knifehand` on: `KnifeInAHand` is true on every frame the knife is held, not only a switch's) | the guard moved below the check, as DrawGun's, DrawLauncher's and DrawHeldPart's are: another soldier's draws are left as the game draws them | S1 (each guard after its own `PlayersOwn`; N1) |
| The runbook's films can't show the frames asked for: 16 pictures (0.22 s) starting 0-0.3 s after the line is written never reach frames 34-35 or the drift, catch 5-6 by chance, and miss the switches' one-frame moments | real (medium) | steps 5, 6b and 6c time each film by its own `textures ready` line against the click's or the key's time, keep only takes whose window holds the moment (frames 0-15, 34-35, every 7th to 105; the knife's arrival, the gun's first draw, the scene's camera), up to 8 tries, each picture labelled with its frame or time | (docs) |
| The judges were never asked about stretched or torn arms, and the critic's torn sleeve at -60 not traced | real (medium) | traced (section 4.8 (h)): the left arm, 0.18 m beyond reach with the old stand-in's left hand, its shoulder dragged; the right arm in reach. With the mirror, `standin 1 -70 60` would cross the arms (computed): dropped for `-50 30`. Step 4 checks both arms' reach lines and the pictures first, 6b and 6c look for it, step 7 asks it first and fails any picture with it | (docs) |
| Hide waited for the knife's first pair with no limit: where the Marines' gloves are read but no pair comes, the knife invisible for as long as it's up | real but not seen (low: every one of Uprising's 2878 shown frames paired; shown in code, the gate kNoGameHand with gloves read hides every frame) | a limit: hidden while it waits for 11 shown frames (0.15 s) at most; still with no pair, from then on drawn as the game draws it, said once (`knifehand::Unpaired`, `NoteShown`, `UnpairedFrames`, `kFirstPairFrames` 10, `WaitOver`; skin.cpp counts at the knife's colour draw after its own pairing, `KnifeUnpairedFrames`; a few frames unseen go on counting, 30 start afresh); 4.5 names Guillotine's atrium and Night Shift's stairs guard as the next Marines-gloves levels to film | G3 (the limit; N2), G6 (frame by frame; N2, N3), S1 (N4, N5) |
| The stab's scripted scene listed in 4.5 but with no runbook step before approval | real (low) | step 6c: from SaveAfterSneak the stab answered by Fire, three timed films (the lead-in, its last frames into the scene's camera, the AKS-74u after), the log's `Knife:` lines from the click to the camera; the owner's list says the scene with the knife in his hand | (docs) |
| Step 1 named `knifetest` (the prompts' test word: with the stand-in it squeezes and taps Fire at a knife prompt); step 4 promised a place line the -70 pose never gives | real (low) | step 1: no `knifetest` anywhere; step 2 reads the build's row from `knifehand 1`'s own refusal line (`aren't judged yet by three judges`), 2 s with the stand-in on (its frames worked headless) before `knifehand test`; step 4: -70 keeps -30's places (the last line), only a pose that moves a glove 5 degrees or 5 cm says them again | (docs) |
| Two comments in hands.cpp said the knife hand's table is on the wrist | real (low) | both say the palm (bone 32, `kAnchor`, its own entry the identity; the wrist bone 37 replaced by the solved forearm), and why never the wrist again | (comments) |

Also corrected: Night Shift is Blackburn's level (`weapons-catalog.md`), not Dima's (section 4.3's refusals, knifehand.h's Hide).

## 5. For the owner

- **The knife at your left rib cage** (since 2026-12-09, on for everyone: section 8; before, `knifehip 1` at the left hip): with both hands
  empty (your gun on a shoulder), squeeze either grip at your left side, just under the chest, and the knife comes out the game's way; bring the
  knife's hand back there and let go to put it away, and your gun comes back to its shoulder (into your hand if it was there when the game raised
  the knife). Your right hand reaches it across your body. With the knife in one
  hand, the other hand's squeeze there takes it over, and a squeeze at a gun's shoulder with either hand (the knife's own too) draws that gun (the knife
  goes back by itself). With a gun still in a hand nothing happens there, and a gun on the floor under your hand is picked up instead. With the knife
  in your left hand you aim it with the left controller and the left trigger attacks with it. If the place should sit lower, higher, further back
  or on the right, say so.
- **The swing** (`knifeswing 2`; off by default because the speed that counts as a stab is a guess until you've swung in the headset): with the knife
  up, a quick stab or slash (2.0 m/s, about 8 cm in a tenth of a second) presses the game's own knife attack once; at the stab prompts it stabs. The
  first session's swings set the real number (`knifeswing 2 2.4` sets it meanwhile). `knifeswing 1` makes swings answer the stab prompts only.
- **B for the knife, to try** (`slotkeys 1`; off by default: you asked for the knife at the hip, and B is the Quest's last free button): tapped, the
  knife; again, your gun back. B held (the claymore) sends nothing until a film at Night Shift's mall measures what the game's claymore key does.
  Should B be the knife for everyone?
- **The stab by grip is a squeeze anywhere** while the game shows the prompt (the game's own 1.5 m and 180 degrees), not a reach to the guard: the
  window is about 3 s. A grip already held counts (0.15 s after the prompt comes up), as in the fights.
- **Takedowns:** the game's own melee may play a takedown when you stab near an enemy; whether the campaign's enemies get one is for the first
  session to show.
- **The knife in your hand** (built, not yours to try yet): until 2026-12-02, with the knife up, you saw the game's own arms holding it in front of
  your face, moving with your head; now you see your own hands, without the knife (section 6). The new build puts the game's own hand, exactly as the game holds the knife, on your hand at the controller, so the
  knife is in your fist and goes where your hand goes, a slash included; in your left hand it's the mirror image. The game's own slash moves the
  knife in its fingers (a turn of up to 24 degrees and a slide of up to 7 cm for about half a second after each slash, and two single frames where its
  knife runs ahead of its hand): the hand copies that frame by frame, as the game animates it. The next measuring session films it at every frame,
  and three checkers, each given only the pictures, look at the game's hand and ours side by side, finger by finger. If the slide shows, you choose:
  the game's own motion, or the same without its two jumps. Then `knifehand 1` on a line of its own in `build\weapon.txt` turns it on for you.

## 6. Hands with the knife only (2026-12-02)

### 6.1 What the owner saw, and why

The owner in the headset at Uprising's start, 13:47 to 13:56 (the knife alone in the kit, before the stab gives the AKS-74u): "This mission, I
should have the full motion of my hands ... I don't have the VR motion of my hand. It's like I'm playing a flat screen game where my hand is there,
but ... I can't twist and turn my hand." The log: `build\logs\bf3vr_1202owner_1356.log` (mod b01a563, their save SaveAfterIntro; weapon.txt
`filmscreen 1`, `firsthold 1`, `qtegrips 1`); SteamVR's: `build\logs\vrserver_1202owner_1356.txt`.

What each eye showed with the knife up: the game's own first-person arm and knife, in both eyes alike (each eye from its own camera, so with
depth), but where the game holds them in front of the eye, turned with the head: a flat-screen arm. Never the player's own hands. Why, in the code
(main b01a563):

1. skin.cpp `DrawArms`, its first test:
   `if (draw.roles[0] != 'G' && !DrawnLately(g_rifleDrawn, g_rifleFrame) && g_knifeHandsNow.load(std::memory_order_relaxed) < 0 && !throwHold) return false;`
   With the knife the game's weapon, no M416 drawn in the last 30 frames, no knife drawn in a hand (`knifehand 0`, the default) and no grenade
   throw, every arms' draw went back to the game as it sent them: the gloves (13755 from 15051) and their depth (7617 from 49995), the bare
   forearms (2016 from 13035), the chest and sleeves (8529 from 0), the body's depth, the legs. `DrawLauncherRig` likewise (no launcher or held gun
   drawn). The knife's own four draws (4380 from 0, 6000 from 6300, 1620 from 4380, 300 from 6000) went through `DrawKnifePart` to
   `if (side < 0 || ...) return false;`: as the game draws them.
2. hands.cpp: the knife has no gun profile, so free hands sleep (the log: `Free hands: asleep: no gun drawn lately`) and `RightGlove` takes its
   dormant branch (`t.rightGlove = t.gun ? skin::kRightOnGrip : skin::kRightGame;`): no pose of the right hand's own.
3. The `Bare arms: left/right wrist bent ...` lines every second are hands.cpp `PlaceBareForearms`, which runs every frame for the bare-armed
   levels' arms (Semper Fidelis and The Great Destroyer: their 18108-index draw, barestate.h, drawn by `DrawBareArms`). Uprising's arms are the
   Marines' gloves (`arms1p_bareglove03`, 13755 from 15051), so that solve was drawn on nothing: the wrist it reports bending never reached a
   picture.
4. `Hands: draws placed for the left eye 0, the right eye 30/42/24` was not the hands placed in one eye. It counts the draws that reach `ToArms`,
   by their eye. With the knife up no arms' draw reached it (DrawArms returned before it); the few counted, in the right eye only, are draws whose
   roles start with 'G' (the M416 parts' table `kGunPartDraws`, such as 12 indices from 0), which pass that first test whatever is in hand and are
   placed nowhere (no part of the M416 learned this launch). With a gun in hand the same line reads about 1800 and 1800 a second; with
   `knifehand test` (the gloves placed) 680 and 746 (session 2's log, 10:04:51).
5. `Bare hands: off (a cutscene, a scripted turn, or the aim not found)` came after SteamVR's menu. The menu opened 13 times (vrserver
   `EVTYPE_OPEN_DASHBOARD`); each time the session went out of focus (state 4: the game loses the controllers, `Aiming with the head`) and bf3's
   window lost or got back the front, and 13 to 132 ms later the game's own look yaw jumped 38 to 166 degrees in one frame (the desktop's pointer,
   which the menu moves, read by the game as a mouse turn). aim.cpp took each for a scripted moment: `Aim: the game turned the look yaw itself by
   117.9 degrees` at 13:53:32.929, 0.11 s after `Aiming with the head`; `by 166.5 degrees` at 13:53:44.693, 47 ms after bf3 came back to the front
   with the menu still up; also 114.3, 147.3, 76.6, 116.2 and 37.9. Each stopped the aim until the game left the look alone 1.5 s (2.2 to 5.3 s),
   and xr_runtime.cpp's calm gate kept the bare hands off 3.0 s more (`Bare hands: allowed` at 13:53:38.335, 13:53:52.740 ...): 44.9 s of the
   session's 5.5 minutes. On Uprising's gloves that gate drew nothing yet, but it froze free hands' grasp (hands.cpp's `g_scripted`), and the new
   hands go by it: left as it was, every menu would have kept the hands away 5 to 8 s after the controllers came back.

### 6.2 Built (weapon.txt `emptyhands 1`, the default with no line; `emptyhands 0` as before)

- **Empty hands** (`src/emptyhands.h`; hands.cpp `EmptyHandsRead`, `EmptyHandsStep` and `RightGlove`'s empty branch, `EmptyRightGlove`; skin.cpp):
  with the knife (never the machete: its draws aren't measured in play) the game's weapon **and drawn by the game**, and no gun in hand, both gloves
  are the player's own at their controllers, placed as free hands place a hand with no gun: the left glove by its controller's line-up, the right
  by its mirror (`g_rightFree`); the fingers by the controllers (the trigger the index finger, the grip the other three, the thumb on the stick;
  smoothed as free hands smooth them). Each arm is solved from its hand (`PlaceForearms`, armik.h): the wrist bends and twists, the forearm
  follows, the sleeve whole to the shoulder, never stretched. A hand whose controller isn't seen is folded away (DrawArms: `leftFolds`,
  `kRightHidden`), never the game's own hand of its knife pose at the view. DrawArms lets them in by its first test's new term, `&& !emptyHands`.
- **Only while the game draws its knife**: the player's own first-person knife's draws (its colour or depth draw, the player's own palette, the
  first-person stencil) seen in the last 6 frames (`emptyhands::kKnifeFrames`; `skin::KnifeDrawnFramesAgo`, noted in `DrawKnifePart` before it
  leaves them out and in `NoteKnifeDrawn` when the mod's hands weren't handed that frame), not the weapon slot alone. The game's slot changes at the
  key while it goes on drawing what was in hand as it lowers it (about 0.7 s), and a gun the mod doesn't stamp (no row, or an opt-in row without its
  word: the 870 without `pumpbyhand`, the SCAR-H without `scarh`, ...) isn't "a gun drawn" to `skin::GunDrawnFramesAgo`: by the slot alone the
  hands were the player's while the game still drew that gun at the view with no hand on it, both ways (the review of 2026-12-02; emptyhandstest
  E8 replays both ways, the old rule beside).
- **The knife isn't drawn**: `DrawKnifePart` leaves the player's own first-person knife's four draws out (after they're noted and paired for
  `knifehold` and `knifehand`), till the knife in the hand (`knifehand 1`) is measured and approved: never floating at the view. It still works as
  ever: the trigger is the game's own knife attack along the right controller's aim, a swing with `knifeswing`, the stab and stealth-kill prompts
  (the trigger, either grip, a stab swing). In a switch to the knife, through the gun's 30 frames after its last draw (free hands drawn on that
  gun: DrawArms and DrawLauncherRig place the arms with a gun drawn lately) the knife, already the game's weapon, is hidden too; never through the
  switch's bridge after that (free hands keep the gun 0.5 s with none drawn, but neither draw places the arms then: the game's arm keeps its knife,
  as at b01a563; the review found it hidden there, the game's arm raising no knife).
- **The rifle's sleeping mechanics held off** (`emptyhands::GunAsleep`, hands.cpp's `gunAsleep`): with free hands asleep, the M416's handguard,
  its pistol grip, its charging handle and its shape ran on the right controller's aim whatever was in hand, the knife too: a left squeeze 15 cm
  above and 25-47 cm ahead of the right hand took the handguard of no gun (`Hands: the left hand took hold of the handguard`) and steered the
  knife's look, the left glove blended onto it if the M416 had been held earlier in the launch, a trigger near where its charging handle would be
  took the handle (its sound on a pull), and its shape pushed the glove; the game's arm hid it all until empty hands drew the gloves (the review of
  2026-12-02). Now with the knife up and drawn, no gun in hand and empty hands on (not on a bare-armed level), none of it runs (Support either hand,
  the blend onto the game's hold, the shape's push, `reload::UpdateHands` given no gun, arms.txt's test guard), a hold already taken let go of
  (`Hands: the left hand let go of the handguard (no gun)`); said as it comes and goes (`Hands: the knife up, no gun in hand: the rifle's
  handguard, pistol grip, charging handle and shape held off`). With the game's arms drawn (a scene) nothing seen changes; `emptyhands 0` and the
  bare-armed levels (the finished missions' knife fights) as before.
- **Not on** (the game's own, as before): a gun in hand or drawn in the last 30 frames (free hands' profile, a switch's bridge, a gun the mod
  stamps); the knife not drawn in the last 6 frames (what was in hand still going down); the knife drawn in a hand (`knifehand`); a cutscene, a
  scripted turn or a fist fight (the stab's own scene is the game's arms: the owner's rule for scenes) and the calm after one (0.5 s after a
  cutscene, 3 s after a scripted turn); a bare-armed level (DrawBareArms has its own); a level whose arms aren't the Marines' gloves (Dima's: no
  gloves' draw seen in 30 frames, so the game's arm keeps its knife, never an empty fist at the view); the mod's hands off; `knifehold` measuring.
  With the mod's hands off or in a gun's seat its state is let go of (`EmptyHandsOff`), so it starts from nothing when they're back.
- **The knife going away** (the game's weapon a gun at its key, the knife lowered and still drawn about 0.7 s): the hands stay the player's and the
  knife hidden while the knife's own draws go on, 1.5 s at most, never once a gun is drawn; off within 6 frames of its last draw (the game's arms
  till the gun is drawn). The game's weapon read as none for a moment: the last answer kept 0.3 s.
- **The stand-in's left hand** (headless films only): with empty hands on, the stand-in's left glove is put at the right one's mirror image across
  the head's middle, as `knifehand` has it (section 4.8 A1), so a film of empty hands has both hands in sight and within reach; the old left hand,
  30 cm ahead of the right under a rifle's handguard, was 0.22 m out of the arm's reach and dragged its sleeve across the view (section 4.8 (a), (b),
  (d), (h): the second session's "second bare forearm" and "vanishing free hand").
- **Lines:** `Empty hands: on: the knife up, no gun in hand: your own hands at the controllers ...; now the left seen, the right seen`, `Empty
  hands: off: <why>`, `Empty hands: not with the knife up: <why>` (a scene, the calm after it, a gun, the knife not drawn yet ...), every 10 s while
  on `Empty hands: the last 10 s: N frames, the left hand seen in N, the right in N ...; the knife's draws left out N`; and the first time the knife
  comes up `Knife: the knife up: your own hands at the controllers, the knife not drawn (weapon.txt emptyhands 1, the default; ...)`.
- **The hand-over's jumps** (`src/aimrules.h` `JudgeJump`, aim.cpp, xr_runtime.cpp): a jump of the game's look yaw is put back (the look written
  from the hand or the head as before, the game's camera following it at its next tick), never a scripted moment, within 1.5 s of a hand-over (the
  session's focus lost or got back: `aim::NoteFocus`, each frame; once the session has been focused this launch, bf3's window leaving the front or
  coming back to it: noted each frame in `aim::Update`), and all the while the session is out of focus after it has been focused this launch (the
  runtime's menu holds the controllers), 120 s at most. A session never focused this launch (nobody in the headset, the stand-in's films) judges
  as before, the window's front included. Not a hand-over (since the review of 2026-12-02): the aim's source switching alone (the head and a
  controller, the knife's left), a recenter or a mode switch (`aim::Reset`): none moves the desktop's pointer, and a real scripted turn just after
  one (a controller lost a moment in a fight) is a scene's at once, as before; every one of the owner's 34 `Aiming with ...` came with a focus
  change within 25 ms, so all eight menu jumps are put back by the focus alone (A1-A3). The game's real scripted turns still count: a scene's turn
  with no gun at once, with a gun once kept up 4 frames running, never the train's 2-degree curves, one 1.5 s after a hand-over. The player's own
  stick turn and a recenter never show as the game's: aim.cpp measures the game's move from the yaw it wrote, which carries them. Said once a
  second: `Aim: the game jumped the look yaw N degrees in a frame with the VR runtime's menu up (the session out of focus): put back, no scripted
  moment` (or `... within 1.5 s of a hand-over (...)`).
- **After the menu** the hands are back the frame the controllers are: no false scripted moment, so the calm gate (now `aimrules::CalmStep`, the
  code as it stood in xr_runtime.cpp) stays open through the menu; untracked meanwhile, the hands are folded away.

### 6.3 Why it's on by default

The owner's rule of 2026-12-02 (14:08): every fix that is safe goes on for them; a switch they must find and add is no result. And it changes
nothing once a gun is in hand, nor in any finished mission: the gate never turns on with a gun in hand (200,000 random frames, emptyhandstest E3),
nor with any weapon but the knife the game's and drawn (E3), nor on a bare-armed level (Semper Fidelis, The Great Destroyer: E2, E7); without empty
hands DrawArms's first test is as before in every case (D1). In the finished missions played in VR the knife is never the game's weapon outside a
scene: B (`slotkeys`) and the hip (`knifehip`) are off by default (since 2026-12-09 the knife's holster at the left rib cage is on, but only a
hand's squeeze there raises the knife: section 8), the controllers send no knife key (F, key 6), Semper Fidelis's knife fight is a
scene (and bare-armed), The Great Destroyer's slot 7 is the handcuffs (E7, S4). Only the keyboard's F (the quick knife) on Swordbreaker or Rock and
a Hard Place could show the player's hands for part of its swing, if the game makes the knife its weapon for it. The jumps' fix changes only a jump
within 1.5 s of the session's focus changing or the window's front changing in a focused session, or with the menu up: a session never focused
(every headless film) judges as before (A4, A7).

### 6.4 Not done, said plainly

- **Not run in the game: no film and no picture of it yet.** Before the owner tries it, a session films both eyes at Uprising's start
  (`build\saves\up_SaveAfterIntro_2026-12-02`, the knife alone), `forceheadless 1`, `standin 1 -30` then `standin 1 -70`, and the hand turned
  (`standin 1 -70 -60`, `standin 1 -50 30`), each with `burstnow 1`, once with no `emptyhands` line and once with `emptyhands 0` beside it.
  **Pass:** the log says `Empty hands: on ...` and `Stand-in hand: the left glove at the right one's mirror image ... while empty hands are on`; in
  both eyes two gloves at the stand-in's hands, each forearm and sleeve whole from its glove to its shoulder, no bare forearm or sleeve apart from
  its glove, nothing at the view where the game holds its knife, no knife drawn; the `Bare arms:` lines of each pose say `the shoulder brought
  along` 0.05 m or less. Then a slash (the left mouse button 0.1 s) with `burstnow 16 3`: the hands stay, no blade. Then the bazaar's stab from
  `up_SaveAfterSneak_2026-12-02` (a fresh launch): the scene is the game's arms (`Empty hands: off: a cutscene ...`), the AKS-74u in the hands after
  it with `Free hands: awake`. And a switch both ways in the Parking Lot (`up_OutsideBazaar_2026-12-02`, key 6 then key 1 by SendInput, `burstnow
  16 3` within 0.05 s of each key): to the knife, the gun in the hands as it goes down, then the player's empty hands (never the game's knife at
  the view, never a knife beside the hands); to the gun, the empty hands while the knife goes down, then the gun in the hands. If anything is
  wrong, `emptyhands 0` brings the old view back for the owner until it's fixed.
- The knife itself isn't seen (until `knifehand 1`): a slash shows your hand, no blade.
- The shadows: the game's shadow passes of the first-person arms and knife (stencil 2 and 0: 96 from 0, 180 from 5730, 5508 from 54 in the
  Uprising run's drawscan) stay at the game's own pose, as with every gun today.
- Grenade throws, the machete, Dima's levels (Comrades, Kaffarov): unchanged (the game's own arm keeps what it holds).
- A knife going away to a gun with frames between the knife's last draw and the gun's first (if the game has such a gap) shows the game's arms for
  those frames, as before; a gun the mod doesn't stamp comes up in the game's own arms, as before.

### 6.5 Tests

`tools/emptyhandstest.cpp` (CMake target `emptyhandstest`; in the self-test's offline list), 23 checks: E1 the owner's moment on; E2 each refusal
in order (the knife's draws not seen in the last 6 frames among them); E3 a gun in hand never, the knife not drawn never, through a bridge the
knife never hidden (200,000 random frames); E4 the knife going away while its draws go on, off within 6 frames of its last; E5 a read missing; E6 a
switch to the knife: hidden in the gun's 30 frames, not through the bridge after; E7 the finished missions' kits; E8 a gun the mod doesn't stamp
both ways, the old rule beside; E9 the rifle's sleeping mechanics held off with the knife up and no gun (15 cases); D1 the arms' draw choice
before and now; A1 and A2 the owner's 117.9 and 166.5 degree misreads replayed from the log's own sequence (a scripted moment by the old rule, now
put back by the focus alone), A3 all eight of the session's menu jumps, A4 the game's real scripted turns still seen, A5 the stick turn and a
recenter never a jump, A6 the menu held open, A7 each kind of hand-over alone, and a source switch, a recenter and the window in a session never
focused none; C1 the log's eight `Bare hands: allowed` times reproduced from its scripted moments and its cutscene (within two frames), C2 the menus
never taking the hands away and the hands back the frame the controllers are; S1 to S4 the wiring read from the sources beside the build folder
(the knife's draws noted for the gate, the rifle's mechanics held off, the state let go of, the stand-in's mirror, a reset no hand-over).
`grenadetest` e1 and `knifehandtest` S1 read DrawArms's two changed lines word for word: updated to them.

### 6.6 For the owner

At Uprising's start (your save SaveAfterIntro), with nothing to add to `build\weapon.txt` (nobody has seen it in the game yet: a film of both eyes
comes first):

1. With only the knife, look at your hands: both are yours, at your controllers. Turn and bend each wrist: the hand, forearm and sleeve follow.
   Grip, trigger and thumb on the stick close the fingers. Nothing stays stuck in front of your face when you turn your head. The knife itself isn't
   drawn yet.
2. Pull the right trigger to slash: it goes where your right hand points. The left hand no longer grabs anything.
3. Open and close SteamVR's menu: your hands go while it's open and are back as soon as it closes, and the view no longer swings round after it.
4. Take the stab at the bazaar: that scene is the game's own arms, like every scene; the AKS-74u is in your hands after it.
5. If anything looks wrong, put `emptyhands 0` on a line of its own in `build\weapon.txt` (the old view) and say what you saw.

## 7. The owner's knife, 2026-12-02 evening

The owner in the headset at Uprising's start (main 866f5f9, weapon.txt `knifehand test` written live, the knife in his right hand, the game's own grip
followed every frame), about 17:30: "it looks good. I would say have the fingers really grip the grip of the knife. But other than that, the placement
looks good." Then, about 17:35: "I want real-time swings ... you need to press the right trigger to do a swing ... I kind of do see like the knife moving
out of my hand when that happens. I kind of don't like that. I want my knife to be in my hand no matter what ... maneuver a swing and it'll create a
knife attack ... impact around the environment too ... swing on a wall ... on concrete, it makes a noise or it creates like a spark ... a sneak attack
from behind, I want to be able to also access that with just swinging on an enemy, and then it does the execution animation." What this section built,
part by part (each its own commit on lane-knife4-1202), **checked offline only: nothing of it has run in the game yet**. It supersedes what sections 2.5,
2.7, 4.3, 4.4, 5 and 6 say about the knife in the hand being off by default.

| Part | What | Switch |
|---|---|---|
| 7.1 | The knife always in the hand | **on by default** (`knifehand 0` the old way: your own empty hands, no knife drawn) |
| 7.2 | The fingers closed firmly round its handle | on with the knife in the hand (`knifehand loose`: the game's own fingers) |
| 7.3 | The knife never leaves the hand through the game's attack | on (`knifehand path`: the game's own slash in the fingers, for a comparison film) |
| 7.4 | Real-time swings into soldiers | **off**: `knifestrike 1` (or `knifestrike soldiers`) |
| 7.5 | World impacts, the game's own effect and sound | **off**: `knifestrike 1` (not with `soldiers`) |
| 7.6 | The sneak takedown by a swing | **off**: `knifestrike 1` or `soldiers` |
| | the test with nobody in the headset | `knifestrike test` (as 1, the stand-in's still hand taken as swinging every 1.5 s) |

### 7.1 The knife always in the hand (on by default)

- `kniferows.h kHold.approved` is true, its `approval` the owner's look of 2026-12-02 ~17:30 (who, when, what was seen); `knifehand::kDefault` is on, so
  no `knifehand` line (or the line taken out, or no weapon.txt) draws the knife in the hand that holds it: the right, or the left when it was drawn or
  taken at the left hip (`knifehip 1`, the existing left mode: the right hand's hold mirrored). `knifehand 0` brings back the old way.
- **Empty hands stay the fallback** whenever the knife can't be drawn in a hand: its controller not seen, the game's own hand not read with the knife
  yet, a switch's gun still drawn (section 6: both hands yours, no knife). Scripted scenes, bare-armed levels and other levels' arms as before (the
  game's own). The refusal's line now says `Knife: not in the hand: <why>` (no longer "as the game draws it": empty hands draw your hands then).
- Never break: nothing changes with a gun in hand; in the finished missions the knife comes up only in scenes (the game's arms) or by the keyboard's F.

### 7.2 The fingers tight (`kniferows.h kGrip`, `knifehand::FirmHand`, `tools/knifegrip.cpp`)

Measured on the game's own meshes: the right glove (the gloves' colour draw dumped in the game, `build\mesh_13755_15051_*`), the knife's mesh from the
game's files (`gamesounds --mesh weapons/knife/knife_1p_mesh --out build\knife`) and the game's own idle hold (the second session's recording, its 185
idle frames on the right palm). Each segment's nearest skin to the knife's surface, mm (negative: into it):

| Finger | The game's own idle hold (first, middle, last segment) | Made firmer | Turns at its joints (degrees, from the palm out) |
|---|---|---|---|
| thumb | -0.2, 0.0, **52.6** | -0.2, 0.5, -0.9 | 0, -10.25, 59.50 (its base the game's) |
| index | -9.6, -0.1, 3.6 | -9.0, -1.0, 0.0 | -3.50, 10.25, 5.25 |
| middle | -7.0, 5.2, 5.8 | -7.4, 0.3, -1.0 | 3.25, 11.25, -4.75 |
| ring | -7.9, 6.4, 7.4 | -8.5, 1.4, -0.9 | 1.25, 19.00, -30.00 |
| little | -9.5, 1.9, 12.4 | -9.4, -1.0, 0.0 | 1.25, 29.25, 13.75 |

- What the game's hold has: the handle runs through the base of the fingers (the palm 10 mm and each finger's first segment 7-10 mm into it, near its
  axis, inside the fist where nobody sees it), while the rest of each finger stands 2-12 mm off the handle and the thumb's tip 53 mm off it: the loose
  grip the owner saw. No turn of a finger's own joints takes a segment out of a handle its joint is inside, and moving the knife would change the
  approved placement, so the first segments stay the game's (never deeper) and the middle and last segments are brought onto the handle.
- The fit (`knifegrip`, a tool like rocketfit, not run by the self-test): each finger's three joints turned about the right glove's own joints and axes
  (`handpose::BendRightJoints`, new: the right glove's twin of `BendFingerJoints`) to the least cost: its middle and last segments touching (0.3 mm
  into the surface, the glove pressing; into it 25 times worse than off it), its first never deeper than the game's own less 0.5 mm, the knuckles
  within -10 to 15 degrees (they came to 4 at most), the others -30 to 60, the thumb's base the game's. Made firmer, every middle and last segment is
  within 1.5 mm of the handle's surface (0.97 mm into it to 1.45 mm off), the thumb's tip on the handle's side.
- `knifehand::FirmHand` makes the firmer hand afresh from the game's own each frame the knife is in a hand (never bent twice); the right glove is drawn
  with it, the left glove with its mirror. Pictures of the fit before and after, three sides: `knifegrip --bmp`.
- `knifehand loose` (alone, or with `1`, `test`, `test left`) draws the game's own idle fingers instead, not made firmer (`knifehand::GloveHand`): the
  comparison picture beside the firm grip, and the way back if a finger looks wrong in the headset without losing the knife in the hand (`knifehand 0`
  would). Said as it changes (`Knife: the fingers on it as the game has them, not made firmer (weapon.txt knifehand loose)`).

### 7.3 The knife never leaves the hand (`knifehand::Hold`, `kniferows.h kHoldHand`)

- Every draw of the knife (both eyes, its depth pass, the tags) is put at its rest on the game's palm (`kHold.rel`), and the glove holding it is drawn
  with the game's idle hand (`kHoldHand`: the recording's 185 idle frames on the palm, their mean; the game's fingers are still on the palm at idle within
  0.07 mm), made firmer. The game's slash moved its knife 12-14 cm off the palm for a frame or two at the strike and at the recovery and then 7 cm along
  it, turning 24 degrees, for 0.6 s (`kSlashPath`): none of it reaches the hand now. The hand stays at the controller. The live pairs (the knife's draws
  with the game's hand) still say when the knife may be in a hand.
- `knifehand path` (with `1` or `test`) brings back the game's own path in the fingers, for a comparison film, with the game's own fingers on every
  frame of it (the firm grip's bends were fitted on the idle hold alone: on the slash's frames the knife is 12-14 cm off the palm, so they are never
  added there).
- **The trigger: the game's own knife attack, the knife held still in the hand.** Why: the owner's complaint was the knife leaving his hand, which this
  fixes; the stab at Uprising's bazaar and the stealth kills answer Fire, and the trigger is their tried answer (never break); the real-time swing is
  behind a word until a session films it, so without the trigger no default would attack at all; and a seated or Quest player without room to swing
  keeps an attack. With `knifestrike` on the trigger still works the same (a swing is one more way to press the attack). If the owner, once the swing
  is proven, wants the trigger off for the knife, that is a small change.

### 7.4 Real-time swings into soldiers (`src/knifestrike.h`, hands.cpp `KnifeStrikeStep`, ground.cpp `Sweep`): `knifestrike 1` (off by default)

- Each frame of a fast move of the knife's hand (from 1.5 m/s, three quarters of a swing's speed), once the hand has been quiet since the last strike,
  the blade as drawn (its guard to 2 cm past its tip, at its rest in the glove) is cast through the game's own world, along the blade and along the
  tip's path since the frame before (never across a tracking jump: a step past twice what the controller's own speed and turn allow in that frame,
  plus 5 cm, never under 15 cm nor over 50 cm, so a hard slash's 16 cm a frame is cast; nor across a gap of 0.1 s): the game's own ray cast, on its
  own thread, as the mod
  casts for the ground (ground.cpp: its code checked byte for byte first), now with segments (`Sweep`, `SweepBack`), flags 0x95 (its detail meshes and
  its characters; not water, ragdolls or trigger volumes, as the game's own dropped weapons cast with characters), cast ahead of the other rays, never
  remembered as the ground. At most two casts a frame, answered a frame or two later.
- A cast that meets a soldier's character (the game's CharacterPhysicsEntity, his capsule), not the player's own (input's pose read: ClientSoldierEntity
  +0x164, proved by its vtable, passed by; while it isn't known no character is struck at all, it may be his own), when the hand was at a swing's speed
  (knifeswing's 2.0 m/s; `knifeswing 2 2.4` sets it), within 1.7 m of **the game's own eye** (the soldier's camera, where its knife's hit starts and
  reaches 1.8 m; never the 6DoF head's lean, up to 0.32 m off it), **within the aim's limit** (the game's look is kept within bf3vr.ini's
  `max_aim_offset`, 30 degrees, of where the head faces, in yaw and in pitch: a point beyond it, less 3 degrees, would have the hit land elsewhere, so
  it presses nothing, said with how far off it was; a stab at a guard's chest 0.6 m away with the head level is about 30 degrees down, so the session's
  lines say how often a real swing meets that), not within the knife's pace (0.35 s) of the last strike: **one strike a swing**. The strike presses
  the game's own knife attack as a swing's tap (knifeprompt's own bars: a gun up, the trigger's press, a tap under way, a scene, a fight, bf3 not in
  front), and the game aims from its own eye at the point the blade met for 0.45 s (the room's way from that eye to the point:
  `knifestrike::RoomWay`; xr_runtime.cpp, before the aim's limit), so its own hit (0.3 s after the press, 100 damage, its sphere) lands on him: the
  damage, his hit reaction, the blood and the sound are the game's own.
- **Why the attack and not the game's damage called by hand:** pressing the game's own attack goes through everything the game checks (who may be hurt,
  how much, the hit reaction, the takedown's conditions, sound, blood, its server and client), with nothing of the game's called from the mod's threads
  and nothing read from memory the game mapped for writing (AMD). Its cost: the game's own 0.3 s from the press to the hit, and its pace.
- While strikes are on, the speed-only swing (knifeswing) answers the prompts on Fire alone (away from such a prompt it isn't handed on, so the log has
  no `knifeswing 2` advice for it), and **one press a swing** both ways: a strike's tap spends the same swing's speed-only swing, and the speed-only
  swing's tap at a prompt (a stealth kill's answer) spends the same swing's blade contacts. The strike is pressed by input.cpp's tap the frame after
  (KnifeStep with the session focused and bf3 in front; KnifeAlone for the stand-in's `knifestrike test` with nobody in the headset); a strike no tap
  took up by the next frame (bf3 out of front, the session not focused without the stand-in's test, a film's pulls) or taken up late (0.15 s) is said
  never pressed, its aim dropped at once; a strike whose tap was barred drops its aim, said.
- **Lines** (`Knife strike:`): each strike (`the right hand's swing (3.1 m/s) met a soldier 0.82 m from the game's eye (material N): handed to the
  knife's tap ... the game aimed at that point 0.45 s ...`), then `Knife strike: pressed: ... Fire tapped 120 ms (weapon.txt knifestrike)` (and the
  game's `Knife: the tap's Fire seen by the game after N ms`) or `Knife strike: its tap pressed nothing: <why>`; each contact that pressed nothing
  once a second (too slow, pressed already, the pace, past the reach, beyond the aim's limit, your own body or yours not known, ...), and every 10 s
  while on `so far N casts of the blade, N met something (N of them the test's casts from the eye), N strikes, N lost`.

### 7.5 World impacts (`knifestrike 1`)

- A cast that meets the world (the terrain, a static or moving mesh, a breakable, a group of meshes) at a swing's speed strikes too, once a swing, aimed
  at that point: the game's own knife hit lands there and **the game plays its own impact effect and sound for that surface**. `knifestrike soldiers`
  keeps the world out. Water and trigger volumes are never struck.
- Found in the game's files (each level's material grid, `Levels/<level>/<level>/MaterialGrid_Win32/Grid`, read in the EBX dump): the knife's projectile
  (Weapons/Knife/Knife's BulletEntityData, MaterialPair `1CD84A6D`: physics material 33) against each material:

| Surface (physics materials) | Effect | Sound |
|---|---|---|
| concrete (Uprising's physics materials 2, 8, 14, 22, 23, 67) | `FX/Impacts/Concrete/FX_Impact_Concrete_01_S` | `Sound/maoism/Melee_impacts/Melee_Impact_Hard` |
| metal (3, 4, 90, 95, 97-99) | `FX/Impacts/Metal/FX_Impact_Metal_01_S` (its sparks) | `Melee_Impact_Metal` |
| wood (13, 89) | `FX/Impacts/Wood/FX_Impact_Wood_01_S` | `Melee_Impact_Wood` |
| glass (10) | `FX/Impacts/Glass/FX_Impact_Glass_01_S` | `Melee_Impact_Hard` |
| tarmac (17) | `FX/Impacts/Tarmac/FX_Impact_Tarmac_01_S` | `Melee_Impact_Hard` |
| gravel, sand, grass, cloth, foliage (11, 12, 15, 16, 20, 93, 94, 118) | their own `FX_Impact_*_01_S` | `Melee_Impact_Soft` |
| a soldier's body (65, 66, 158) | `FX/Impacts/Soldier/FX_Impact_Soldier_Body_S` | `Melee_Impact_Body` |
| anything else (0, 5-7, 9, 18, 19, 142) | `FX/Impacts/Generic/FX_Impact_Generic_01_S` | `Melee_Impact_Hard` |

  The same pairs on Night Shift's, Guillotine's, Thunder Run's and Comrades' grids (each level numbers its materials its own way: metal is 117 on Night
  Shift's, for one). The clips themselves are in the game's sound index
  (`sound/maoism/melee_impacts/melee_impact_{hard,metal,wood,soft,body}_wave`). The mod plays none of them itself: the game does, at its hit, 0.3 s after
  the press (its knife's SpawnDelay). If the owner finds that late, the next step is the same clips played by the mod at the blade's contact (cut by
  gamesounds from those waves) without pressing the attack for the world, at the cost of the game's effect there.

### 7.6 The sneak takedown (`knifestrike 1` or `soldiers`)

- The knife's weapon data has `MeleeWeaponData UseCannedAnimation True`: with the knife up, the game's own melee decides at its attack whether it plays a
  takedown (its first-person clips from front, back and sides by stance), by its own conditions: `Characters/Shared/AnimationConfig/MeleeCommonSettings`
  (the campaign soldier's MeleeEntityData's CommonData), at their places in the game's own type info (`MeleeEntityCommonData`, read in bf3_mem.exe):
  **MeleeAttackDistance +0x4C 2.7 m, MaxAttackHeightDifference +0x50 1.2 m, InvalidMeleeAttackZone +0x48 150 degrees**, KillDelay +0x40 1.0 s,
  MeleeEndDelay +0x44 4.0 s, KillDamage +0x54 100. The strike aims the game at the point of the soldier the blade met, so its own check is made on him:
  nothing of the angle is guessed by the mod (his facing isn't read). The code that applies them (`ClientMeleeEntity`, `ServerMeleeEntity` by their type
  names; 64 places in the code read floats at those three offsets close together) isn't traced yet: a session with a disassembler.
- A strike on a soldier is watched 1.5 s **from its tap's press** (a strike nothing pressed is never watched, so no false "slash alone"): a scripted
  moment beginning in that time (the game's camera or its turn) is said as `Knife strike: the game's
  own takedown: its scene began 0.42 s after the strike's tap pressed ...`, the aim at him dropped at once; the knife in the hand and the empty hands
  give the arms to the game in a scripted moment (the owner's rule for scenes: the game's arms, per eye, as every scene). None: `no takedown within
  1.5 s of the strike's tap on the soldier: the game's slash alone`. A strike whose tap pressed nothing, or that no tap took up, watches nothing.
- The stealth kills answered as today: while strikes are on a stab swing answers the prompts on Fire (Uprising's stab, Night Shift's stairs guard) as
  `knifeswing 1` does, and a strike at the guard taps Fire once at the prompt, counted as its answer.
- Not known: whether the campaign's soldiers get the game's takedown at all (runbook step 8), and whether its scene registers as a scripted moment (if
  it doesn't, the mod keeps your hands with the knife through it: the session's film says which).

### 7.7 Tests

- `knifehandtest` 45 checks from the project folder (F1 and R3 and N1 need the recording and the dumps: looked for in the working folder's `build\`, then
  beside the test; skipped, never passed, without them): G1, G2, R1 the new default and the approval; **F1** the grip on the game's meshes, **F2** the
  firmer hand; **N1** all 1007 recorded frames held still (0 mm, 0 degrees; the path way 147 mm, 25.5 degrees), **N2** the held place and hand, **N3**
  the glove's hand (firm by default, the game's own with `knifehand loose`, the pair's own never bent with `knifehand path`); S1 the wiring (the words
  `path` and `loose`, the mode said at the first read, GloveHand afresh each frame, the held draws).
- `knifestriketest` (new) 26 checks: K1-K12 the strike (off, a swing into a soldier, your own body, too slow, the pace, the world, barred, the tip's
  path, the reach, lost casts, the aim, the draw's reach), K13-K16 the takedown (said with its time from the tap's press, the slash alone, the game's own
  conditions, a strike answering Uprising's stab prompt), K17 the test word's swing (and its casts from the eye), the settle's K18-K24 (section 7.9: your
  own body not known, the aim's limit, the game's eye not the leaned head, a hard slash's path, one press a swing, the test's cast from the eye, the
  watch from the press), S1 the wiring (hands.cpp, input.cpp, xr_runtime.cpp, skin.cpp, ground.cpp), T.
- `emptyhandstest` S1, S4 read the new lines; `knifetest` unchanged. Every test of the build (89, not playtest or xrtest) passes from the project
  folder and from the worktree (whose `src\` is this branch's: the tests that read the sources by the working folder read these there). From the build
  folder itself the knife tests pass; the ones that read sources or data by the working folder (holstertest HT6, inputrulestest, otherhandtest h13,
  packagetest, reporttest, scantest, scopegovtest, weaponwordstest, aks74uattachtest, g3a3sighttest, bodytest's points) say "run from the project's
  folder" there, as they always have.

### 7.8 The next session's checks

One game, nobody in the headset where it says so; the owner's save backed up first and put back after; never while the owner plays. The DLL from this
branch (the old one kept as `bf3vr.HHMM.dll`). Saves: `build\saves\up_SaveAfterIntro_2026-12-02` (the knife alone), `up_SaveAfterSneak_2026-12-02` (the
stab), `up_OutsideBazaar_2026-12-02` (the Parking Lot: guards, walls).

Steps 3-5 run with the headset asleep (the session not focused: input.cpp's KnifeAlone presses the stand-in's strikes, with the game in front) or awake
on a desk with `forceheadless 1` (KnifeStep presses them); keep bf3 in front either way. Every strike's line must be followed by `Knife strike: pressed:
...` and `Knife: the tap's Fire seen by the game after N ms`: a strike line followed by `Knife strike: its tap pressed nothing: <why>` pressed nothing
(say why in the run log), and the guard's state on film then says nothing about the cast.

1. **The knife in the hand with the fingers, both eyes** (no `knifehand`, `knifestrike` or `emptyhands` line: the defaults; `forceheadless 1`,
   `standin 1 -30`, `streamview 0`), SaveAfterIntro: the log says, at the mod's first read of weapon.txt, `Knife: the knife in the hand that holds it,
   the game's own hand on it (weapon.txt knifehand 1, the default with no line ...)`, as the knife first comes up `Knife: the knife up, weapon.txt
   knifehand 1 (the default since the owner's look of 2026-12-02): in the hand that holds it, the game's own hand on it, the fingers firm round the
   handle, held still in the hand through the attack ...`, and `Knife: in the right hand ... the palms in the view: ...`. `burstnow 1` at `standin 1
   -30`, `-70`, `-70 -60`, `-50 30` (section 4.4 step 4's poses). Pass, finger by finger, in both eyes: every finger closed on the handle (no gap you
   can see between a finger and the grip), none through the handle, the guard or the blade, the thumb on the handle's side (its last joint bent about
   60 degrees: does it look like a thumb?), the palm on the grip, the right glove lit like the left, the arms whole (no sleeve stretched, `Bare arms:`
   lines `brought along` 0.05 m or less). The comparison: the same poses with `knifehand loose` (the game's own idle fingers: `Knife: the fingers on it
   as the game has them, not made firmer`), side by side with the firm grip. The same with `knifehand test left` (the left hand: the mirror).
2. **The trigger's slash with the knife staying put**: at `standin 1 -30`, `burstnow 16 3` and a 0.1 s click of the left mouse button within 50 ms of its
   `textures ready` line (section 4.4 step 5a's timing): in every picture the knife at the same place in the fist (the game's slash path gone), the
   hand at the stand-in's place; the log `Knife: ... held still in the hand through the attack` once, the game's slash sound heard. For comparison the same
   with `knifehand path`: the knife leaves the fist at frames 5-6 and 34-35 (the old way), the fingers the game's own on every frame.
3. **A swing into a guard** (`knifestrike test`, nobody in the headset): OutsideBazaar, the knife up by the game's own key (6, by SendInput, the game in
   front: `Knife: in the right hand ...`), walk the soldier with the keyboard up to a guard's back (0.5-0.8 m) so the stand-in's blade reaches into him
   (the stand-in's hand sits 0.25 m under the eyes and 0.45 m ahead of them, input.cpp's kStandInAim, about 29 degrees under where the head looks: a
   blade contact close in can come out just past the aim's 27 degrees, said `beyond the aim's limit (N degrees ...)`, while the test's cast from the eye
   to the tip stays inside it; if every contact is refused so, `standin 1 -30 0 0 0.15 0` lifts the hand 15 cm). Look for `Knife strike: A TEST ...`,
   then every 1.5 s `Knife strike: the right hand's swing (3.0 m/s) met a soldier N m from the game's eye`, `Knife strike: pressed: ...`, `Knife: the tap's Fire
   seen by the game after N ms`, the guard hurt or killed (film `burstnow 16 3` from the strike's line), and the 10 s tally (`N casts of the blade, N met
   something (N of them the test's casts from the eye) ...`). The test casts the blade (its guard to past its tip) and, the blade being still, from the
   game's eye to past its tip: a cast that starts inside a body meets nothing of it, so the eye's cast meets a guard the blade's guard is already in.
   Read it so: both kinds meeting him, the cast sees soldiers; only the eye's meeting him, the blade's cast started inside him (stand a little further
   back for the blade's own); neither meeting him while he stands within 1 m in front of the knife (`your own body` or nothing in the lines), the
   soldiers' capsules aren't in the client's cast (then the next step: the cast with the client soldiers' hit boxes, plain 0). `beyond the aim's limit`
   lines: the stand-in's hand points too far from where the head looks; `your own isn't known`: the pose read missed (say which `Stance:` line).
   **The owner then**: `knifestrike 1`, real swings at a guard from the front.
4. **A swing into a wall** (`knifestrike test`): the stand-in's blade held into a concrete wall in front of the soldier, then a metal one (a car, a
   door): `Knife strike: ... met the world N m from the game's eye (material N) ... with the game's own impact effect and sound for that material`, then
   `Knife strike: pressed: ...`; film the wall 0.3-0.6 s after the strike (`burstnow 16 3`): the game's concrete puff or metal sparks at the blade, the
   decal; the melee impact sound heard. A wall to the side (more than 27 degrees from where the head looks) says `beyond the aim's limit`: turn to it.
   **The owner then**: real swings at walls, and whether the 0.3 s feels late.
5. **A swing from behind a guard** (`knifestrike test`): an unaware guard (the bazaar's patrols before the alarm), the soldier crouched right behind him:
   after `Knife strike: pressed: ...`, either `Knife strike: the game's own takedown: its scene began N s after the strike's tap pressed` with the game's
   arms in its scene (both-eye pictures: the arms at the right depth, the forearm's disparity against the guard's body; never your hands with the knife
   in the scene), or `no takedown within 1.5 s ...: the game's slash alone` (note which: whether the campaign's soldiers get takedowns at all). Then
   Uprising's stab from SaveAfterSneak with `knifestrike 1` and
   a test swing at the guard: `Knife: a stab swing ... at the prompt ID_H_INT_SP_EARTHQUAKE2_STAB` or the strike's tap at it, the scene as before.
6. **Never break**: with no knife lines, Swordbreaker and Rock and a Hard Place play as before (a gun in hand: nothing of this runs); `knifehand 0` gives
   the empty hands of section 6 exactly; `knifestrike 0` (no line) casts nothing (no `Knife strike:` line). The trigger's slash with `knifestrike 1` on
   and nothing met: one Fire, no `Knife strike: pressed` line.

**Only the owner can judge**: whether the grip looks firm in the headset (finger by finger; `knifehand loose` for the game's own fingers if one looks
wrong), whether the knife held still through the trigger's attack feels right (or the trigger should leave the knife alone once swings work), the
swing's speed (`knifeswing 2 N` for its threshold: the `Knife: a move` lines give each swing's peak), whether the game's hit 0.3 s after a real swing
feels connected, whether the aim's 30 degrees leave enough room for a swing at what is beside him, and the takedown's feel.

### 7.9 The settle after the two reviews (2026-12-02)

Two reviews of 1c43a51 found thirteen points (some the same point twice); each was read against the code, all were real, and all are fixed. Checked
offline only, as the rest of section 7.

| Found | Fixed |
|---|---|
| The strike aimed the game, and measured its 1.7 m reach, from the VR head; the game's knife hit starts at the soldier's own eye, and the 6DoF lean puts the head up to 0.32 m from it (a 0.2 m lean beside a guard 0.5 m ahead: 31 degrees from the head, 11 from the eye: a miss) | Everything from the game's own eye (`skin::GameShotEye`, the eye the grenades' throws start from; the picture's head only when that isn't known): the reach, the test's cast, and the aim (`knifestrike::RoomWay`: the way from that eye to the point, turned into the room by the picture's and the head's turns). K20 |
| A strike beyond the aim's limit (30 degrees from where the head faces, in yaw and in pitch) was pressed, and xr_runtime.cpp clamped its aim: a wall beside him, or the floor under a level look, got the hit elsewhere or in the air | Each point met is weighed as xr_runtime.cpp clamps it (`knifestrike::WithinAim`, less 3 degrees; bf3vr.ini's own `max_aim_offset`; the aim not the controller's at all counts as beyond): beyond, nothing pressed, said `beyond the aim's limit`. K19 |
| With nobody in the headset (the session not focused) no knife's tap ran for a strike, yet the log said `pressed` and steered the aim, and 1.5 s on said `the game's slash alone`: a wasted session | `knifestrike test` with the stand-in is pressed in Sync's not-focused branch too (`KnifeAlone`, as `knifetest`'s tap); the hands say `handed to the knife's tap`, input says `Knife strike: pressed` or `its tap pressed nothing: <why>`; a strike no tap took up by the next frame is said never pressed, its aim dropped; the takedown is watched from the tap's press only. K13, K14, K24 |
| The player's own body counted as a soldier whenever the pose read missed (its physics 0) | The player's physics is kept whenever it was read and proved by its vtable, its poses read or not; while it's still not known no character is struck (`your own isn't known`). K18 |
| One swing could press Fire twice at a stealth kill's prompt (the speed-only swing's tap, then the blade's strike more than 0.18 s later) | One press a swing both ways: a strike's tap spends the same swing's speed-only swing (`knifeswing::Spend`), the speed-only swing's tap at a prompt spends the same swing's blade contacts (`knifestrike::Spend`). K22 |
| The firm grip had no word to turn it off, and `knifehand path` bent the slash's own frames, where it was never measured | `knifehand loose` draws the game's own idle fingers (the comparison picture, the way back); `knifehand path` draws the game's own fingers, never bent (`knifehand::GloveHand`). N3 |
| The runbook's first step looked for a line never written with no knifehand line | The knife's mode is said once at the mod's first read of weapon.txt whatever it is; step 1 names the lines written |
| The test's still blade, its cast starting inside the guard, would meet nothing even with his capsule in the cast, and step 3 would conclude it isn't | The test also casts from the game's eye to past the blade's tip (the eye is inside the player's own body, which a cast from inside never meets); the tally counts those; step 3 reads the two kinds apart. K17, K23 |
| The tip's path wasn't cast for a step over 15 cm a frame, which the hardest real slashes pass | The jump is judged by the controller's own speed and turn (twice what they allow, plus 5 cm, 15 cm at least, 50 cm at most). K21 |
| With strikes on, every swing that met nothing logged `knifeswing 2` advice, which strikes override | Away from a prompt on Fire the speed-only swing isn't handed to the prompts' step while strikes are on |

## 8. The knife's holster at the left rib cage, either hand (2026-12-09)

Built on lane-knifeholster-1209 and checked offline only: **nothing of this section has run in the game yet** (section 8.9 is its runbook).

### 8.1 What the owner asked

On 2026-12-09 the owner played Operation Guillotine from beginning to end on the Steam Frame. The hiccups he named were the knife and the Javelin.
The bathroom's fist fight (`guillotine.md` 5.15) forces the knife into the hand, and after it there was no proper way to put it away. His fix:
render the knife held in either hand, and give it a holster. He had asked for the left hip (2026-11-30) and now chose the left rib cage instead,
so that once the fight is over "you can easily just take the knife from whichever hand and just put it back in the holster, which is the left rib
cage".

What the lane was given on top of that: on by default for every player; either hand draws, holds, takes and puts back the knife; the end of a
scripted knife moment clean and measured (measured now; not yet clean: 8.5); never stuck (the put-back at the rib cage, and a gun drawn at its
shoulder with the knife up); a log line
for every step. The body layout stays as it is (primary right shoulder, secondary left, launchers the left shoulder or behind the neck, grenades left
chest, C4 right chest, ammo at the belly), and so do the button reloads, A never jumping and every control working on the Quest.

### 8.2 The place (`knifehip.h` `kRib`)

An egg from the holsters' neck point in the body's axes (the same frame and heading as the gun places): middle **24.5 cm left, 36.5 cm down, 2.5 cm in
front** of the neck point, half-sizes **8.5 x 13.5 x 11.5 cm**: from 16 to 33 cm out to the left, 23 to 50 cm down, 9 cm behind to 14 cm in front.
A seated player's lower ribs at the left side, under the arm. Its numbers come from the owner's reach test of 2026-11-13 (seated, every reach seen):

| Reach | From the neck point (right, up, forward) | Size (1 at the egg's edge) |
|---|---|---|
| The left hand at the left side | -24, -45, +3 cm | 0.63 |
| The right hand across the body to the left rib | -20, -38, +5 cm (-21, -38, +6 in the tests) | 0.58 (0.52) |
| The same, higher | -20, -30, +5 cm | 0.75 |
| The cross reach carried down (knifetest H1f) | -20, -27 to -47, +5 cm | all inside |

Outside it: the arm hanging by the seat (1.92), the old hip's hanging hand (1.73), the lap (3.1), the belly (3.06), the left chest (2.52), the left
shoulder (2.69), a rifle's front held low (4.08), the right rib cage (5.76). `mirror 1` in holsters.txt puts it at the right rib cage.

**Cut out** wherever a squeeze is something else's, as the hip was: the chests' eggs grown by **10 cm** (`kChestTakeMost`: grenades on the left
chest and C4 on the right taken by hand may grow that far), the belly's own zone (its magazines, rounds, rockets, shells) and every gun's place. On a
1 cm grid that leaves **5.47 litres** (6 cm3 cut away), with every setting (the default, `mirror 1`, `launcher neck`); none of it in a chest's
grown egg, the belly's zone or a gun's place (knifetest H1e).

**The launchers' rib:** holsters.txt's `launcher rib` used the same rib cage. While the knife's place is on, hands.cpp moves a launcher asked
at the rib **behind the neck** (`knifehip::LauncherWith`), said in the log as holsters.txt is read and whenever `knifehip` changes: `Holster:
holsters.txt's "launcher rib" goes behind the neck: the left rib cage is the knife's (weapon.txt knifehip; "knifehip 0" gives the rib back to the
launchers)`. The default launcher place (the secondary's shoulder) is untouched.

### 8.3 Either hand: draw, hold, take, put back

- **Draw:** an empty hand's fresh squeeze inside the rib cage (the grip from under 0.4 to past 0.6 there), its controller seen and the player's own,
  **neither hand holding a gun, a magazine, a round, a rocket or a grenade** (`grenades::Holding`, new: a grenade in either hand is a hand that
  holds something), the gun not on the ground, no take under way, the knife in slot 7: **key 6** held as a pick's, the game's own deploy (0.5 s), the
  holsters' draw sound (`take`, from the game's files) and a click. Not raised 0.6 s after: key 6 again; not after 1.5 s: given up, said.
- **Hold:** the hand that drew it has it while the knife is the game's weapon: the knife drawn in that hand (section 7), its swing that hand's,
  **the left trigger attacks with it in the left hand** (hands.cpp `FireHand`: the trigger of the hand that has the knife; outside a scripted moment,
  a fight and a quick-time key; `Input: the left trigger attacks with the knife now (the knife in the left hand)`), and the game aims with the left
  controller then (section 2.4). Let go of anywhere but the rib cage, it stays in the hand: the game can't drop a knife.
- **Take:** the knife up in one hand (drawn there, or raised the game's way: B, a script, a kit, the game forcing it, which puts it in the right
  hand), the other hand's fresh squeeze at the rib cage takes it into that hand (no key: the game's weapon is the knife already). This is how a
  left-handed player, or the owner after the bathroom, gets the game's knife into the left hand.
- **Put back:** the knife's hand, having left the rib cage since it had the knife, **opened inside it** (the egg grown by 3 cm): the gun it came out
  from back by its key (1, 2 or 4), the holsters' put-away sound (as holsters.txt's `stowsound` has it) and a click. The gun comes back as the
  holsters bring it: held in the left hand when the knife came up, into the left again if it's seen; held in the right, into the right; put away on
  its shoulder before, it stays there (a `Holster:` line says which). The hand that held it is the one of free hands' last awake frame: within 1.5 s
  of the knife coming up, or whatever its age when the knife came up in a scripted moment or a fist fight, whose camera put free hands to sleep long before (the
  bathroom forced the knife 17 s after its scene began: with the age alone a left-handed player's M4A1 came back into the right hand; the review of
  2026-12-09, `knifehip::GunHandAtUp` and `BackIntoLeft`, knifetest H26). The game not switching back in 1.5 s: the knife stays, said. Refused (the knife
  stays, said, two short clicks): no gun to go back to (Uprising's knife alone), a prompt on Fire waiting for the knife (the stab, Night Shift's
  stealth kill), the machete; quietly (a line, no clicks) the hold-off (8.5), a scripted moment, a fight, a quick-time key, a seat, a pick.
- **Dima's machete** (Comrades, Kaffarov: slot 7) is refused at the rib cage while its own switch is off, said (`the machete in the hand is off
  (Dima's levels: not approved yet, weapon.txt machetehand 1 films it): the game's own ways`), never drawn nor taken there; the shoulders still draw
  with it up. With its switch on it is drawn, taken and put back there as the knife (section 9).

### 8.4 Never stuck: a gun drawn at its shoulder with the knife up

Before this lane, with the knife up free hands slept and the shoulders drew nothing: the only way back to a gun was the hip. Now, with the knife up,
**a fresh squeeze at a gun's place** (the shoulders, the launchers' place) draws that gun by its key (weapon.txt `knifeshoulders`):

| `knifeshoulders` | Which hand draws |
|---|---|
| `1` (the default, no line) | either hand, the knife's own too |
| `free` | the hand without the knife |
| `0` | none: put the knife back at the rib cage first |

Either hand by default since the lane's review (2026-12-09; the lane began with `free`): the game gives a knife it forces to the right hand, and
after the bathroom's fight the owner's right hand, the knife's, squeezed by the right shoulder where the M4A1 was (06:44:54.655 in that run's log:
20 cm right, 1 cm up, 2 cm behind the neck point). With `free` that squeeze is refused, said only by a line and two short clicks (his binding has no
vibration), and the left would have had to cross the body to that shoulder: the shoulder as dead to him as before. A draw still wants a fresh crossing
of the grip at the place (from under 0.4 to past 0.6 within 0.1 s there), so the knife's grip held while the hand passes a shoulder draws nothing
(knifetest H25).

The gun comes **into the drawing hand** if it still squeezes as the gun comes (hands.cpp's `OnGunChanged`: `knifehip::DrawArrives`, within 2 s), else
it stays at its place, said (`Holster: <gun> stays put away at <place>: the right hand that drew it with the knife up opened, or held something, as
it came (squeeze there again to draw it)`); the knife goes back to the rib cage with the game's switch. Only a hand **seen** there draws: one the
runtime only guesses (its cameras lost it: a hand lifted to the headset, a reach over the shoulder) draws nothing and holds nothing there, as
holster.h draws a guessed hand at a shoulder only with holsters.txt `unseenshoulders 1` (off by default), within 30 cm and 1.5 s of where it was last
seen (the lane's review, 2026-12-09: the lane first let a guess draw anywhere at a shoulder, with no limit). The holsters must be on (`holsters 0`:
nothing). Refused, each said, no key: the knife's own hand (`free`), `knifeshoulders 0`, no gun at that place, the stand-in's hand; quietly a prompt on
Fire, a fight, a quick-time key, a grenade in that hand, the hold-off.

### 8.5 The scene's end, the moments, the hold-off

- **No automatic switch back.** A scripted moment that forces the knife (Guillotine's bathroom) leaves it in the hand; the mod switches nothing in a
  scripted moment, and after it the knife stays until a hand puts it back, takes it, or draws a gun at a shoulder (or the game switches by itself).
- **The fight's squeezes are quiet:** in a scripted moment, a fist fight, with a quick-time key in play, a seat or a pick's key down, a squeeze or a
  let-go at the rib cage does nothing, said once a second at most, **with no double click**, so a fight's grips never buzz.
- **The scene's end measured, and not yet clean (open).** The bathroom's run placed the hands' draws **in the right eye alone** in the fight's last
  seconds, while the scene's camera was still up: `Hands: draws placed for the left eye 0, the right eye 12` (then 18, 18, 12, 6) at 06:44:45-49,
  and 12 and 6 at 06:44:31-32, against 720 in each eye in plain play; the scripted camera ended at 06:44:49.919 and the knife was in the right hand
  at 06:44:49.933. Most likely the glitch the owner saw as the knife "trying to render" at the fight's end. Which draws those were, and why one eye
  (a draw the game drew in the right eye's view alone, or a placement whose view only the right eye's buffer matched), isn't known: nothing of this
  lane changes that placement yet. A count from the moment's end alone, as the lane first had it, could never see it (this run would have read about
  "14 ms after the scripted moment ended (1 frames between ...)"), so the measure now starts **when the knife comes up inside a scripted moment** and
  runs till 2 s after the moment's end:
  - skin.cpp counts every draw the hands place (`ToArms`) by eye and by what it draws, by the key of the draw under way (the rifle's pass, a held
    gun, gun parts, the arms, the bare arms, the bare body, a launcher, the knife, other), said once a second: `Scene draws (the knife up in a
    scripted moment, till 2 s after it): placed for the left eye N (...), the right eye N (...), eye not known N (...)`, with `: NOT the same in both
    eyes` when they differ;
  - hands.cpp counts the frames with the knife up in no hand: in the moment (the game's own arms have it), and after its end drawn nowhere while the
    hand's wait hides it (`knifehand::Hide`) or not hidden (as the game or empty hands had it);
  - the knife back in a hand says how long after the end, those frames and the draws by eye so far: `Knife: in the right hand, 412 ms after the
    scripted moment ended (30 frames between: 30 drawn nowhere, 0 not hidden; 1400 frames in the moment in no hand; draws placed since the knife came
    up in it: the left eye 0, the right eye 66): ...` (made-up numbers; the watch over by then, `its draws by eye in the scene's watch line above`;
    the knife not up in the moment, only the frames after it); the watch's end says its totals: `Knife: the scene's watch over, 21.8 s from
    the knife up in the scripted moment to 2 s after its end: draws placed for the left eye N, the right eye N, eye not known N (NOT the same in both
    eyes: still open, docs/research/knife.md 8.5); frames with the knife up in no hand: ...`.
  The fix (a draw placed in both eyes or in neither while the scene's camera is up) waits for those lines from the owner's next run through a
  scripted knife moment: the `Scene draws:` line names the kind. Until then nothing here says the end is clean.
- **The arrival after a scene:** a change of gun inside a scene's 2 s end window is taken as a new life (the gun into the right hand, as at a spawn).
  A switch of the knife's own (its put-back, a gun drawn at a shoulder with the knife up) is the player's word and is **not** (`knifehip::
  ArrivalNewLife`): the gun comes as the holsters bring it (holstertest KG6b, KG6c).
- **The hold-off (Night Shift's stairs guard):** the game raising the knife by itself, outside a scripted moment and with no key 6 of the mod's in the
  2 s before (`input::KnifeKeyAt`: B's or the rib's), forces it 0.5 s before a stealth-kill prompt on Fire. For **1.5 s** no put-back and no gun drawn
  at a shoulder, quietly (`raised by the game itself (no key of the mod's, no scripted moment): no put-back or gun drawn for 1.5 s, a prompt on Fire
  may follow`); the prompt then holds the knife as before.

### 8.6 The swing, the heading, the grasp

- **The swing** (`knifeswing.h`): its "into the knife's holster" rule now uses the rib cage's middle. A put-back from in front is mostly back toward
  the body (39 degrees off straight back) and is a stab's return already; from out at the left side (53 degrees off back) and the right hand across
  (60 degrees) the holster's rule keeps them from being swings; a backhand slash in front and a downward stab at the left side still swing (the stab's
  way 41.5 degrees off the way to the rib's middle as it starts, past the rule's 40, about 50 by its swing's frame: a small margin, section 8.10).
  The move line's word is now `fast, but into the knife's holster (putting the knife back)`.
- **The holsters' heading** (`holster.h` `Frame::moreUp`): a hand at the rib cage **while the knife is in a hand** holds the holsters' heading still,
  as a hand at a shoulder does, so a look aside while putting the knife back doesn't turn the places (holstertest H10). hands.cpp keys it on the
  knife's hand (`g_knifeHandNow`), and the rib is grown for it by the let-go's 3 cm (`Frame::moreUpGrow`, `kLetGoMore`), not the holsters' 13 (their
  put-away margin and grace): the lane first keyed it on the rib answering, which it does with the knife put away too, and grew it by 13 cm, a block
  over the whole left side (a hand resting at the side with the elbow bent, 25 cm left, 45 down, 10 in front, is inside the rib itself): the places
  stopped following a turn in every mission (the lane's review, 2026-12-09; holstertest H11: put away, a 60-degree turn followed; the knife in a hand,
  the other arm hanging by the seat, followed too). With the knife in a hand, a hand resting at the side still holds them till the knife is put back.
- **The grasp and a prompt's use** leave the knife's squeeze alone (one owner per squeeze), as with the hip; a gun on the ground within the hand's
  reach wins (the floor's take), as before.

### 8.7 weapon.txt and the log

| Word | What |
|---|---|
| `knifehip` (no line: on) | the knife's holster at the left rib cage (the right with holsters.txt `mirror 1`); `knifehip 0` takes it away |
| `knifeshoulders 1` / `free` / `0` (no line: `1`) | with the knife up, a squeeze at a gun's shoulder draws that gun by either hand, the knife's own too / by the hand without the knife / never |
| `kniferibtest 1` ... `6` | a headless round of scripted hands at the rib cage (section 8.9); runs only with `standin 1`, nobody in the headset |

Lines (`Knife:`; each with where the hand was, cm from the neck point, right, up, forward):

- at the first read of weapon.txt: `Knife: at the left rib cage (the right with holsters.txt mirror 1), on by default: drawn by either empty hand's
  squeeze there, put back by letting go of it there, the other hand's squeeze there takes it (weapon.txt knifehip; "knifehip 0" takes it away)`;
- the draw: `Knife: the left hand's squeeze at the left rib cage (its Size 0.63, -24 -45 +3 cm from the neck point) drew the knife: key 6 held (slot
  7: Weapons/Knife/Knife), the game's own deploy`, `Input: key 6 held for the knife at its holster (slot 7: the knife, the game's own switch)`,
  `Knife: the knife up, in the left hand (drawn at the left rib cage): its swing is that hand's and the left trigger attacks with it; let go of it
  at the left rib cage, having moved it out, to put it back`;
- the game's own knife: `Knife: the Weapons/Knife/Knife up the game's way (B, a script or a kit: slot 7), in the right hand; back to a gun: let go
  of it at the left rib cage, a squeeze at a gun's shoulder (either hand), or a pick (Y held, the D-pad)`;
- the knife up in a scripted moment (the scene's watch, 8.5): `Knife: up in a scripted moment: the hands' draws counted by eye from now till 2 s
  after the moment ends ("Scene draws:" lines; the frames with the knife in no hand counted too)`, then `Scene draws (...)` once a second and `Knife:
  the scene's watch over, ...`;
- the take: `Knife: the left hand took the knife at the left rib cage (its Size N, ...): its swing is that hand's now and the left trigger attacks
  with it`;
- the put-back: `Knife: the left hand let go of the knife at the left rib cage (its Size N, ...): key 1 held for the <gun> (slot 0), the game's own
  switch back`, `Input: key 1 held for the knife's put-back (slot 0: the gun, ...)`, `Knife: the <gun> is the game's weapon again (slot 0): the
  knife at the left rib cage`;
- the shoulder draw: `Knife: the right hand's squeeze at the right shoulder (its Size N, ...) with the knife up: key 1 held for the <gun> (slot 0),
  the game's own switch; the knife back at the left rib cage, the gun into that hand if it still squeezes as it comes`, then `Holster: <gun> in the
  right hand (drawn from the right shoulder with the knife up; the knife back at the left rib cage)` and `Knife: the <gun> is the game's weapon
  again (slot 0), drawn at the right shoulder by the right hand: the knife at the left rib cage`;
- **a near miss** (new): a squeeze within 5 cm outside the rib cage while it would answer, said with how far (to 0.5 cm) and its Size, once a
  second a hand: `Knife: the left hand's squeeze at -25 -53 +3 cm from the neck point (right, up, forward) is 3.1 cm outside the left rib cage (its
  Size 1.22): nothing drawn`; a let-go of the knife just outside its put-back egg: `Knife: the left hand let go of the knife 2.2 cm outside the left
  rib cage (its Size N, ...): the knife stays (let go of it inside the left rib cage to put it back)`;
- a squeeze inside the egg where it's cut away, or by a hand only guessed there: `... is inside the left rib cage's egg but where the rib is cut
  away (the belly's zone, a chest, a gun's place)` / `... but its controller isn't seen there (the runtime's guess): nothing drawn`;
- refusals: `Knife: the left hand's squeeze at the left rib cage (its Size N, ...) did nothing: <why>`, each why in words.

### 8.8 Tests

- `knifetest` **146 checks**, 0 failed (3 mesh checks skipped without the game's dumps), run from the project folder. The H rows now test the rib cage:
  H1a-H1f the place (the reach test's hands in it, nothing that isn't, `launcher rib` behind the neck while it's on, `mirror 1`, the 1 cm grid of four
  settings, the cross reach from 28 to 46 cm down), H2-H14 as before at the rib cage (the draw by either hand, the put-back, the right hand across,
  the refusals now with a grenade in a hand and the moments quiet, the machete refused, a gun on the floor first), and new: **H15** never stuck (the
  right hand's squeeze at the right shoulder draws the M4A1 with the knife in the left), **H16** the shoulder's gun staying at its place when the hand
  opened, held something or wasn't placed, **H17** the shoulder draw's refusals (the knife's own hand only with `free`), the default either hand,
  `knifeshoulders` free and 0, a guessed hand drawing nothing, the holsters off, **H18** the near misses, **H19** the left trigger's attack, **H20**
  Guillotine's bathroom end to end, **H21** the take refused (a prompt, a fight, the machete), **H22** the arrival's new life, **H23** the hold-off,
  **H24** the switch record for `OnGunChanged`, **H25** the owner's reach after the bathroom's fight (the knife's right hand at the right shoulder:
  the M4A1 into it by the default; refused with `free`; the grip held as it came there: nothing), **H26** a left-handed player's bathroom (the M4A1
  in the left as the scene came, the knife forced 17 s on, put back by the right: the M4A1 into the left again); W8 and W9 the swing at the rib cage;
  C5 the words and defaults (the rib cage on, `knifeshoulders 1`, no rib test), **C9** to **C11** the new wiring in hands.cpp, input.cpp and skin.cpp
  (the heading keyed on the knife in a hand, the scene's watch from the knife up in the moment in ToArms, DrawIndexed and Probe, the gun's hand by
  `GunHandAtUp` and `BackIntoLeft`, the rib test's round 6; skin.cpp's knife draw left as it was: knifehandtest and emptyhandstest read its lines);
  K16 the place decided (the left rib cage); T the rib cage's step 0.51 us.
- `holstertest` 297 checks, 0 failed: **H10** a hand at the knife's rib cage holds the holsters' heading; **H11** not with the knife put away (a hand
  resting at the side, inside the rib: a 60-degree turn followed), nor an arm hanging by the seat with the knife in a hand; **KG6b** the bathroom's put-back inside the
  scene's end window (the M4A1 put away before: at its place, drawn there; held: into the hand), **KG6c** the same switch taken as a new life (into
  the right hand even put away: what any other switch in that window does).
- `emptyhandstest` S4: the knife's holster on by default, B off.

### 8.9 In-game checks (not run yet)

One game; never while the owner plays; his save backed up first and put back after (`build\saves\user_live_*`); the DLL from this lane (the old one
kept as `bf3vr.HHMM.dll`).

1. **Headless rounds** (nobody in the headset: the headset awake on a desk with `forceheadless 1`, `standin 1`, the game in front), at
   `build\saves\og_POSTBANKSAVE_2026-12-09` (Operation Guillotine after the bank, the M4A1 in hand, the 870, M67 and knife: the bathroom's kit).
   Add `kniferibtest 1` on a line of its own; when `Knife rib test: round 1 over` comes, change it to `kniferibtest 2`, and so on to 6. Each round's
   hands are scripted at the rib's frame (`Knife rib test: round N at T s: ...` for each step); film both eyes (`burstnow 1`) while the knife is in a
   hand in rounds 1, 2 and 3.
   - Round 1 (the left draws at its side, out, back, lets go): the draw's lines, `Input: key 6 held ...`, the game's deploy, the knife in the left
     hand; then the put-back's lines, `Input: key 1 held for the knife's put-back ...`, the M4A1 back, a `Holster:` line for its arrival.
   - Round 2 (the right across): the same with the right hand (-21 -38 +6 cm).
   - Round 3 (the right draws, the left takes, the left puts back): `Knife: the left hand took the knife at the left rib cage ...` between.
   - Round 4: `... is 3.1 cm outside the left rib cage (its Size 1.22): nothing drawn`, then `... its controller isn't seen there (the runtime's
     guess): nothing drawn`; no key.
   - Round 5 (the left draws; the right squeezes and holds at the right shoulder): the shoulder draw's lines, `Holster: ... in the right hand (drawn
     from the right shoulder with the knife up; ...)`, `Knife: the ... is the game's weapon again (slot 0), drawn at the right shoulder by the right
     hand: ...`.
   - Round 6 (the right draws across and lets go in front; then the right, the knife's own hand, squeezes at the right shoulder where the owner reached
     after the bathroom, 20 cm right, 1 up, 2 behind): the knife stays after the let-go in front; the right shoulder's squeeze draws the M4A1 into the
     right hand (`knifeshoulders 1`, the default).
   - Pass: every line above, no `Knife: the game didn't ...` failures, no key in round 4, the knife never drawn at the view in the films.
2. **Uprising** (`up_SaveAfterSneak_2026-12-02`, the same weapon.txt without `kniferibtest`): after the stab, `kniferibtest 1` again with the
   AKS-74u (slot 0): the same lines with the AKS-74u; at `up_SaveAfterIntro_2026-12-02` (the knife alone, slot 0, up already): round 1's squeeze
   takes the knife into the left hand (`Knife: the left hand took the knife ...`), and its put-back is refused (`no gun to go back to`): the knife
   stays.
3. **Cleanup:** weapon.txt back (`standin 0`, `forceheadless 0`, the `kniferibtest` line out), holsters.txt as it was, the owner's save back.
4. **The owner, in the headset** (his next Guillotine run through the bathroom, or any level): after the bathroom's fight the knife stays in the
   right hand; the left hand at the left rib cage takes it; opened there it goes back and the M4A1 returns; with the knife up, either hand at the
   right shoulder (the knife's own too) draws the M4A1. Elsewhere: either hand draws the knife at the left rib cage with the gun on a shoulder. The
   log from the knife up in the fight till 2 s after it: the `Scene draws:` lines say what the hands' draws were and whether both eyes had them
   (`NOT the same in both eyes`: the one-eye glitch of 8.5 still there, its kind named for the fix), and `Knife: in the right hand, N ms after the
   scripted moment ended (...)` how the end went (0 not hidden: nothing of the game's knife at the view after the end).

### 8.10 Not done, and the risks

- **Not run in the game.** Every number here is from the 2026-11-13 reach test and from tests; whether the rib cage sits right for the owner (seated,
  reclined, looking down at it) is his to say. If it should be lower, higher, further back or forward, its numbers are one line (`kRib`).
- **The machete**: its own hold since the same day (section 9), off for players till the owner approves its pictures; refused at the rib cage, said,
  while its switch is off.
- **The one-eye draws at the bathroom's end** (8.5): measured from the knife up in the moment now, not fixed; the fix waits for the next run's
  `Scene draws:` lines.
- **A guessed hand draws nothing at a shoulder** with the knife up (only a seen hand: the holsters' own rule with `unseenshoulders` off, the
  default): a reach over the shoulder that loses the controller's cameras draws when the hand is seen again and squeezes again.
- **The heading with the knife in a hand:** a hand resting at the side (inside the rib cage) holds the holsters' places still, so a body turn with
  the knife up is followed only once the knife is put back, or past 100 degrees (the drag); a gun drawn at a shoulder after such a turn could miss.
- **The hold-off** is 1.5 s for a knife the game raises by itself outside a scripted moment; if a level raises it that way for another reason, a
  put-back in those 1.5 s is refused quietly (said in the log).
- **The downward stab at the left side** keeps only a small margin (41.5 degrees against the holster rule's 40) as it starts; a stab begun closer
  to the rib cage could be taken as a reach into it (no swing). Only with `knifeswing` on (off by default).
- **No knife drawn at the rib cage while it's put away** (no holster model); the draw's and the put-away's sounds are the holsters' own.
- **`tools/selftest.ps1`** doesn't run `knifetest` (outside this lane's files): the main session may add it to the never-break list.
- The README's mission table still says Operation Guillotine hasn't been played all the way through; the owner did on 2026-12-09 (left to the main
  session with the rest of that run's notes).

## 9. Dima's machete in the hand (Comrades, 2026-12-09)

Comrades is played as Dima, his kit slot 0 the AS Val, 1 the AKS-74u, 6 the M67, 7 the machete (Kaffarov's kit carries the machete too). The machete
now works as the knife does: in either hand, placed on the glove by knifehand with its **own** hold fitted offline, drawn in both eyes, drawn, taken and
put back at the same left rib cage (section 8), its swing and its hits the knife's (the trigger is the game's own attack; `knifestrike`'s casts from its
own tip and guard). **Off for players until the owner approves its pictures** (one constant, 9.4); weapon.txt `machetehand 1` shows it for the films.
Built and checked offline only; nothing of this section has been run in the game.

### 9.1 What the game does with it, measured [game] [files]

From the main session's run of 2026-12-09 08:08 at `og_Save_IntroStart_2026-12-09` (Comrades after the ride, the AS Val in hand, key 6 for slot 7):

- **Its draws** (`build\survey\Machete_draws*.txt`, a draw scan with it up): colour **3990 from 0** (48-byte vertices, the first-person stencil),
  depth **3990 from 3990** (16-byte), its frame bone 0 in both: as its files have them (4.1's row). knifehand.h's list now marks both measured and the
  machete's (`Draw::machete`).
- **Its hold** (`build\survey\Machete_idle_slash.bin`: 12 s, two slashes, 15471 records), frame-paired offline as `DrawKnifePart` pairs on his levels
  (Dima's gloves' row as `DrawDimaArms` makes it, the Marines' gloves' row, read before the machete's colour draw of the same frame:
  `NoteKnifeGameHand`): **860 machete frames of 860 paired**, his rows 1719 fresh, 0 stale. The game holds the machete **with the knife's own
  animation**: its idle hold (306 frames before 4244 ms) sits on the right palm 0.062 mm and 0.000 degrees from the knife's `kHold`, the fingers' bones
  within 0.001 mm and 0.028 degrees of `kHoldHand` (his wrist and cuff, bones 37 and 44, his own). Its rows are its own anyway (`kMacheteHold`,
  `kMacheteHoldHand`: the recording's own mean), so a change to either blade's rows never moves the other.
- **Its slash** (the first, from its first move at 4344 ms, frame 141241): 102 frames back to rest, its farthest **144.5 mm at the grip and 26.96
  degrees** (`kMacheteSlashPath`): the knife's slash again (the strike's jump of 141 and 108 mm, the strike itself within 25 mm and a degree, the
  recovery's 147 mm and 27 degrees, the drift turning to 24 degrees, within 2 degrees by frame 79, at rest by its last).
- **Its mesh** (`build\machete`, `gamesounds --mesh weapons/machete/machete_1p_mesh`): the tip at y -0.3257, the pommel +0.0913, the guard -0.0651 to
  -0.0594, the grip -0.0594 to +0.0913; its tip 32.9 cm from the palm's middle (the knife's 25.3).

### 9.2 The fit: its own hold on Dima's own hand (`tools/knifegrip.cpp --machete`) [files]

`build\knifegrip.exe --machete --rows --bmp build\machetegrip.bmp` (from the project folder) reads the recording above, **Dima's own right hand**
(`build\gamemesh\arms1p_rus_mesh`: his gloves' draw 9684 from 6759 and his fingers' 4890 from 16443, at **their own width, the fingers whole**: the new
left hand's rule, never the old 1.15 palm and 0.88 fingers) and the machete's mesh, and prints every row of 9.3. The rule is the knife's (7.2): each
finger's middle and last segments on the handle within 1.5 mm, its first segment never deeper than the game's own less 1 mm, the knuckles turned -10
to 15 degrees, the other joints -30 to 60; for the machete the thumb's base may turn too, up to 40 degrees (`kMacheteThumbBase`: with it fixed the thumb
stood out of the fist, its middle segment 11 mm through the pommel's end).

| mm (first, middle, last segment; negative: into the machete) | thumb | index | middle | ring | little | palm |
|---|---|---|---|---|---|---|
| the game's own idle hold | -5.4 -11.0 -3.4 | -14.1 -4.6 +1.5 | -10.4 -0.5 +0.6 | -9.6 +3.1 +4.5 | -13.8 -2.5 +5.6 | -15.6 |
| made firmer (`kMacheteGrip`) | -4.5 -0.9 -0.0 | -11.9 -0.9 -0.0 | -10.4 -0.9 -0.0 | -10.1 -0.6 -0.0 | -13.9 -0.9 -0.0 | -15.2 |
| its bends, degrees towards the palm at the three joints | -36 13.75 26.25 | -7.5 3.5 1.25 | 0 1 0.5 | 1.25 8.5 0 | -6.25 10 23.75 | |

- **No finger through the handle:** every finger's middle and last segments touch it (0.0 to 0.95 mm into its surface); the first segments (the
  knuckles' skin) stay as deep as the game's own animation has them (4.5 to 13.9 mm; the knife's 0.2 to 9.4), never deeper than the game's own less 1 mm
  (the little finger's 0.14 mm deeper); the palm 15.2 mm into the handle where the game's own has it 15.6 (no deeper; the knife's 10).
- **The guard clear:** the nearest skin 21.2 mm from it, no vertex of the hand inside it, before and after.
- **The thumb's base turned 36 degrees** (with 50 allowed it turns 36 too: a free optimum, not a bound).
- **The picture:** `build\machetegrip.bmp` in this lane's worktree (top: the game's own hold; below: made firmer; three sides each: along the blade's
  back, across its flat, from its edge). Not committed (build\ is the build's); the command above makes it again.

### 9.3 Built

- `src/kniferows.h`: the machete's points (`kMacheteTip`, `kMachetePommel`, `kMacheteGripMiddle`, `kMacheteGuard`), its rows `kMacheteHold` (its rest
  on the palm, the palm on it, its tip in the hand, its slash), `kMacheteSlashPath`, `kMacheteHoldHand` (the 22 bones), `kMacheteGrip`, the one switch
  `kMacheteApproval`, `MacheteHoldReady()`, and `HoldOf`, `HandOf`, `GripOf` (each blade's own rows by a flag); static_asserts: its grip holds by the
  knife's rule, approved only with an approval, its tables the knife's shape.
- `src/knifehand.h`: the machete's two draws measured, its frame bone 0, marked `machete`; `FirmHand`, `HeldRel`, `HeldHand`, `GloveHand` by the
  blade; `MacheteOn(word)` (`machetehand` 1, 0, or no line: `kMacheteFollow`); the gate's new refusal `kMacheteOff` ("the machete in the hand is off
  (not approved yet: ...; weapon.txt machetehand 1 films it)"): with it nothing hidden, nothing waited for, free hands never put to sleep for it.
- `src/skin.cpp`, `src/skin.h`: weapon.txt `machetehand`; `MacheteInHand()` (its switch on and `knifehand` not 0); `DrawKnifePart`: the machete's
  draws placed the knife's way only with it on and Dima's arms drawn lately, at its own rest; otherwise `MacheteOnDima` as before (his own empty hands,
  the game's machete unseen); its frame noted only on his levels.
- `src/hands.cpp`: the blade up remembered (`g_knifeMachete`: the game's weapon while up, the last one's while it goes); the gate fed its row and its
  switch; the glove by its own hand and grip; free hands asleep for it only with it on; the rib cage's `In::machete`; the switch's bridge left out for
  it as for the knife whatever its switch (`KnifeBridgeOff`, as before: with it off his own empty hands take its frames straight); `KnifeStrikeStep`
  with its own rest, guard and tip and its tip's arm. hands.cpp's line names it (`Knife: the machete in the right hand ...`).
- `src/knifehip.h`: with its switch on the rib cage draws, takes and puts back the machete as the knife (key 6, slot 7; key 1 back); off: refused as
  before (`kMachete`, said).
- `src/knifestrike.h`: `kMacheteTipArm` 0.33 m (its tip 32.9 cm from the palm's middle): a slash's path cast allows its longer arc (`JumpLimit`).
- `src/input.cpp`: the first `Knife:` line with the machete up says which way it is; `src/emptyhands.h` its comment.
- `tools/knifegrip.cpp`, `tools/knifegripfit.h`: `--machete` (the recording read and frame-paired, Dima's right hand from his gloves' and fingers'
  dumps, the machete's mesh), `--thumbbase`, the first slash alone.

### 9.4 The switch: off for players till the owner's look

| weapon.txt | What |
|---|---|
| no `machetehand` line (every player) | follows `kniferows::kMacheteApproval` in `src/kniferows.h`. Today `nullptr`: the machete as before this work (the game's own ways: his own empty hands at the controllers, the game's machete unseen; refused at the rib cage, said) |
| `machetehand 1` | the machete in the hand, for the films (the log says "not approved for players yet") |
| `machetehand 0` | never in the hand, even once approved |
| `knifehand 0` | neither the knife nor the machete in the hand |

**To turn it on for every player** once the owner has approved the pictures: set `kMacheteApproval` in `src/kniferows.h` to his words with the date
(for example `"the owner, 2026-12-1x: the machete's pictures approved"`), nothing else. The static_asserts and knifehandtest MA1 keep the rows'
`approved` and the switch together.

### 9.5 Tests

Every `build\*test.exe` but xrtest and playtest, run from the worktree's root: **98 programs, 0 failed**.

- `knifehandtest` 52 checks, 0 failed (the recording and the dumps present): D1 the machete's draws measured and marked; **MA1** its rows (a proper
  turn, the palm on its grip, its numbers as its rest gives them, the slash its path's farthest, the knife's own rest within 0.5 mm; the switch: no line
  follows `kMacheteApproval`, 1 films, 0 never); **MA2** its slash path's shape; **MA3** the gate with it up (off: refused, said, in the knife's test
  too, nothing hidden nor waited for, free hands never asleep for it; on: either hand, hidden while coming, kept while going; the knife's gate as before;
  `knifehand 0` neither); **MA4** its hold as drawn (its draws at its rest, its glove made firmer exactly as the fitting tool bends it, the bends within
  the fit's bounds; the knife's glove as before); **MA5** the recording: 860 of 860 paired; its idle rest 0.062 mm and 0.000 degrees and its hand 0.001
  mm and 0.028 degrees from the rows; its slash's 102 frames within 0.05 mm and 0.005 degrees of `kMacheteSlashPath`; **drawn as the code draws it on
  the game's own palm, at idle within 0.13 mm of the game's own machete** (its tip, grip and pommel; held still through the slash as the knife is, 7.3:
  up to 163 mm off the game's own swing), the left a proper turn (determinant 1.0001) and exactly the right's mirror image; **MA6** the grip on Dima's
  own hand (9.2's numbers again; `kMacheteGrip`'s rows within 0.07 mm); **MS** its wiring in skin.cpp, hands.cpp and input.cpp; S1's older lines read
  with the blade's flag.
- `knifetest` 150 checks, 0 failed: H10 the machete refused at the rib cage with its switch off (as before); **H10b** with it on, Comrades' kit (the
  AS Val, the AKS-74u, the M67, the machete): drawn at the left rib cage by the left hand (key 6, slot 7) into that hand, taken by the right reaching
  across, put back by the right (key 1, slot 0), drawn by the right across into the right, and with its switch off refused again (no key).
- `knifestriketest` 27 checks, 0 failed: S1 reads the machete's strike lines; **K21b** its longer tip allows its longer arc, the knife's arm the default.
- `dimaarmstest` 15 checks, 0 failed (d10 skipped without `--meshsets`): **d9** Dima's machete in his hand (its draws the knife's way only on his
  levels with its switch on, paired with his gloves' fresh row, his glove by the machete's own hand and grip).
- `emptyhandstest` 30 checks, 0 failed: with its switch off still his own empty hands (`MacheteOnDima`), with it on the knife's way.
- `holstertest` 297 checks, 0 failed; every other test as before.
- `leftliketest` (the new left hand, lane-lefthand-1209) isn't on this work's base (77bcbca): its l9 runs when the two meet. The machete's tables are
  rigid turns on the game's right palm, fitted on Dima's own hand at its own width with the fingers whole, the left its mirror image (MA5).

### 9.6 In-game runbook (the main session, nobody in the headset; not run yet)

One game; never while the owner plays. With the game closed: the live save backed up, then `build\saves\og_Save_IntroStart_2026-12-09` (its four
files: PROF_SAVE_body, PROF_SAVE_header, PROF_SAVE_profile, meta.xml) put in as the live save (the owner's own; every load rewrites the live one);
this work's DLL installed (the old one kept as `bf3vr.HHMM.dll`). Comrades through Steam, PLAY CAMPAIGN, LOAD LAST CHECKPOINT only (RESTART MISSION is
the row under it); the ride replays with input off (`Camera: a scripted scene begins (scene 17)`), then Dima on foot with the AS Val. The headset awake
on a desk; weapon.txt `forceheadless 1`, `standin 1` (sticky: `standin 0` before handing over). Before the gate: no shot, no grenade (the bunker's two
men wake on either).

1. **The switch.** Add `machetehand 1` on a line of its own. Within 1 s: `Knife: Dima's machete in the hand that holds it, weapon.txt machetehand 1:
   FOR THE FILMS (its hold not approved for players yet: kniferows.h kMacheteApproval)`.
2. **The right hand, by the game's own switch.** Key 6 (a key press sent with `-Vk 0x36 -Scan 0x07`). Expect: the game's weapon slot 7 (was 0);
   `Knife: the machete up: in the hand that holds it, the game's own hand on it by its own rows (kniferows.h kMacheteHold, kMacheteGrip) (weapon.txt
   machetehand 1, for the films: not approved for players yet); ...`; a `Knife: ... up the game's way (B, a script or a kit: slot 7), in the right hand;
   back to a gun: let go of it at the left rib cage, ...` line; and `Knife: the machete in the right hand (weapon.txt machetehand 1, for the films: its
   hold not approved for players yet): the game's own hand on it, taken on its palm, the glove at the right controller (the machete's, by kniferows.h
   kMacheteHold and kMacheteGrip, draws on it: knifehand.h); the palms in the view: ...`. Pictures: `burstnow 4 9` (build\eye_burst_0-3.bmp, both
   eyes) copied to `build\survey\machete_right_<n>\`; then with the head moving (build\headtest.txt `shake both 40 15 0.8`, `seconds 25`, `log 2`) two
   more sets. Each pair judged with `tools\disparity.ps1` (the blade and the glove: within 24 px and never 0 px).
3. **The slash** (the trigger is the game's own attack): the stand-in looking 45 degrees down (as for firing), `filmtrigger 1 1 1` (one pull of the
   right trigger, 1 s; never the mouse) with `burstnow 16 2 0` in the same write: the machete stays in the glove through the game's slash (held still,
   as the knife: 7.3), the fingers unmoved on the handle; no `Knife: drawn nowhere ...` line. Key 1 after (the AS Val back).
4. **The left hand, at the rib cage.** With the AS Val up: `kniferibtest 1` (round 1: the left hand draws at its side, out in front at 2.7 s, back,
   lets go at the rib cage's middle at 4 s) with `burstnow 16 6 140` in the same write (pictures from about 2 s after the read, the machete in the left
   hand). Expect: `Knife rib test: round 1 at ...` lines; `Knife: the left hand's squeeze at the left rib cage (its Size 0.63, -24 -45 +3 cm from the
   neck point) drew the knife: key 6 held (slot 7: Weapons/Machete/Machete), the game's own deploy` (the rib cage's lines call any blade "the knife";
   the slot's name is the machete's); `Input: key 6 held ...`; `Knife: the knife up, in the left hand (drawn at the left rib cage): ...`; `Knife: the
   machete in the left hand ...`; then `Knife: the left hand let go of the knife at the left rib cage (...): key 1 held for the ... (slot 0), the game's
   own switch back` and `Knife: the ... is the game's weapon again (slot 0): the knife at the left rib cage`. The pictures: the machete in the LEFT
   glove, the right's mirror image (the blade the same way along the hand, the thumb on the handle), both eyes alike.
5. **Rounds 2 and 3.** `kniferibtest 2` (the right hand across the body draws it and puts it back), then `kniferibtest 3` (the right draws, the left
   takes it: `Knife: the left hand took the knife at the left rib cage ...`; the left puts it back), a burst in each while it's in a hand.
6. **Off again.** `machetehand 0`: `Knife: Dima's machete not in the hand (weapon.txt machetehand 0): the game's own ways with it up, as before`; key 6:
   `Knife: the machete up, not in the hand (weapon.txt machetehand 0): the game's own ways with it, as before ...` and `Empty hands: on: the knife up, no
   gun in hand: ...` (his own hands, no machete drawn: as this morning); key 1; `kniferibtest 1`: `Knife: the left hand's squeeze at the left rib cage
   (...) did nothing: the machete in the hand is off (Dima's levels: not approved yet, weapon.txt machetehand 1 films it): the game's own ways`, no key.
   Then the line out: no line says the same ("till the owner approves its pictures").
7. **Pass:** every line above; the machete in the hand in every picture of 2 to 5, both eyes alike; no finger through the handle, the thumb on it (not
   through the pommel), the guard clear of the index finger; the blade along the hand as the knife's; no game arm and no second machete anywhere; 72
   frames a second when quiet. **Fail:** a `Knife: drawn nowhere ...` or `Knife: not in the hand: ...` line that stays with `machetehand 1`, or `Empty
   hands: on: the knife up` with no `Knife: the machete in the ... hand` after it.
8. **Cleanup:** weapon.txt back (`standin 0`, `forceheadless 0`, the `kniferibtest`, `filmtrigger` and `machetehand` lines out), build\headtest.txt
   deleted, the live save put back (the owner's `og_Save_IntroStart_2026-12-09`).
9. **The owner** (the pictures first; then in the headset with `machetehand 1`): draws it at the left rib cage with either hand, swings it, slashes
   (the trigger), puts it back; at the parking entrance's wire cut the game forces slot 7 for 4.6 s: the machete in his right hand there. If he approves:
   9.4's one constant, and every player has it.

### 9.7 Not done, and the risks

- **Not run in the game.** Every number is offline: the recording, the dumps, the tests. Its pairing in play is the knife's on Dima's levels (his
  gloves' row read before the machete's draw: 860 of 860 in the recording).
- **Off for players** till the owner approves its pictures (9.4).
- **The palm 15 mm into the handle** and the knuckles' skin 4.5 to 13.9 mm into it, as the game's own animation holds it (the knife's 10, and 0.2 to
  9.4): the pictures will show whether the handle shows through the fist from some side.
- **The thumb's base turned 36 degrees** (the knife's not at all): the thumb wraps the handle instead of standing through the pommel; whether it looks
  natural is the pictures' to say.
- **Its longer blade:** its tip 33 cm from the palm (the knife's 25): it reaches further into walls and bodies; the strike's path cast allows its longer
  arc (`kMacheteTipArm`), a tracking jump still not.
- **Kaffarov** (Dima's other level with it) neither recorded nor checked; the same rows (the game's same animation) are expected to hold there.
- **The wire cut** (Comrades' parking entrance: slot 7 forced for 4.6 s, no scene camera): with it on, the machete is in the right hand there; not
  filmed.
- **The rib cage's lines** call any blade "the knife" (the slot's name says the machete); hands.cpp's and input.cpp's lines name it.
- **leftliketest l9** (the new left hand) runs only once this work meets lane-lefthand-1209.
