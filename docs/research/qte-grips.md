# The quick-time grips: the van's fire check and the grip owned for good (Uprising's run, 2026-12-02)

Written 2026-12-02 from Uprising's headless run (`build\handover\UPRISING_RUN_2026-12-02.md`, Part 3 "The van push by grip" and "The second van
push", Part 4's school gate, Part 5's breaks 2 and 3; logs `build\logs\bf3vr_1202_bazaar_rift.log` and `bf3vr_1202_school_staging.log`). **Built and
checked offline only; nothing here has been run in the game yet.** Everything new is behind one weapon.txt word, **`qtegrips 1`**, OFF by default: with
the word absent or `qtegrips 0` the DLL presses, frees and logs exactly as before (qtetest 36h and 37 compare the two rule sets frame for frame). The
one exception is a test word's own fix (`zoom 1` with nobody in the headset, section 3): it acts only with the test words `standin 1` and `zoom 1`.
Tags: [game] the run's log or pictures, [data] the game's data (the Venice-EBX dump in the scratchpad's `vebx\`), [code] the mod's source, [test]
the offline tests.

## 1. What broke

### Break A: the van's second push (07:33-07:36)
- [game] With the Parking Lot's fire check live (the player had not fired inside the lot since the load), the mod's reader listed two triggers before
  the push: `QTE: the game awaits Fire (action 0x07): the left mouse button, tapped (play's own action: answered only in a scripted moment) [trigger
  E76C0DE0, bus E76F8600]` and `QTE: a live trigger for action 0x1E, none the grips answer (by its edge) [trigger E76C0E10]`.
- [game] The push's scripted camera made the check's Fire count as awaited (play's own Fire, Jump and Interact count only in a scripted moment). The
  mash's E came 1.31 s after the use. A grip held from the use pressed **nothing for 185.56 s**: the held-grip rule (a grip squeezed from before never
  presses play's own Fire, Jump or Interact) refused the whole set, the event's own E with play's Fire. The push has no timer, so it waits for ever.
- [game] Let go and squeezed again, the grip pressed **E and the left mouse button together** (presses 1-4), then **the left mouse button alone** after
  E's trigger went (presses 5-22, 2.88 s) until the scene ended. Here the push's own input restriction kept the gun from firing; in a scene without one,
  the grip fires rounds at whatever is in front.

### Break B: the school gate (08:06-08:10)
- [game] Part 3's `qtetest 300 held` pressed the second push's mash and was then stopped with the test grip still squeezed. qte.h's `OwnerStep` frees a
  grip only when it reads that grip let go, and with nobody in the headset the real left grip is never read: the left grip stayed **owned by the
  quick-time event from 07:36:20 until 08:10:44** (34 minutes). hands.cpp counts an owned hand busy, so three test squeezes at the school gate (08:06:31,
  08:07:45, 08:09:10) were refused **with no log line**.
- [game] In the same stretch the mod's log kept "the game awaits Fire (0x07)" from 07:33:13 until 08:10:44 (2250.44 s) while `qtepeek` read 0 live
  triggers at 08:08:23. A `qtetest 3` at 08:10:44 cleared both.
- [code] **Why the "awaits" line stayed:** the reader (`qtewatch::Update`) runs only inside `QteStep`, which runs only while the headset session is
  focused with bf3 in front, or during a `qtetest` with the stand-in. With nobody in the headset and no test, nothing read the list for 37 minutes, so
  the line could only be corrected at the next read. The presses themselves never went by the stale line: `QteStep` reads the list first every frame
  it runs, so a squeeze then would have been judged against the list as it was (0 live). The run's worry "a squeeze in any scripted moment then would
  have pressed Fire" does not hold for the presses; it holds for the log, which misled the reader of the run.

## 2. What the game's data says

### The fire check
- [data] `Gameplay/Logic/PlayerFireCheck` is a LogicPrefabBlueprint with two `PlayerInputTriggerEntityData`: **EIAFire** (IndexInBlueprint 1) and
  **EIAMeleeAttack** (IndexInBlueprint 2), both `EnabledFromStart False`, enabled and disabled together by the prefab's interface (its input events
  -1328321720 Enable and 931428496 Disable). Fire's trigger checks the weapon in hand (`CheckPlayerHoldingRightWeapon`: the knife is the "right
  weapon"); MeleeAttack's is always "right". So the run's **action 0x1E is EIAMeleeAttack**: the entity E76C0E10 was made 0x30 bytes after the Fire's
  E76C0DE0 by the same prefab, and no other campaign trigger pairs a Fire with a second action on one bus. [data + inferred]
- [data] The whole campaign's play-Fire input triggers (the dump: 15 `EntryInputActions EIAFire`, counted per file: the fire check 1, SP_New_York 2,
  SP_Finale 1, SP_Villa 2, SP_Earthquake 1, SP_Sniper 1, SP_Valley 1, SP_Jet 5, SP_Tank 1): the shared fire check; Semper Fidelis's train two
  (452D7CD3: enabled by GeometryTrigger 162C, disables itself on the shot; E1961596: enabled by EventSync FFF5814E when the scene 37B05F39 ends,
  disabled on the shot); The Great Destroyer's train D743AF19 (enabled by GeometryTrigger 7B95, "the first shot wakes two idling guards", disables
  itself); Kaffarov's main room 8A4A8E8D (the shot starts the basement scene and lifts an input restriction) and its rail C83DA242 (fired by the level
  itself, `Trigger`); Swordbreaker's roof (the AT4's shot, in play); Night Shift's ReconNest (the steady-aim hint); **Rock and a Hard Place's
  E4384A8E** (`Levels/SP_Valley/Valley_Jet`: enabled by the Stinger's pickup, WeaponUnlockPickup 5B0D43E6's `OnPickup`; each `OnTrigger` increments
  IntEntity 468FD42B, a count of the shots; nothing disables it, so it stays live to the level's end); the jet's five and the tank's one (seats).
  **None is a quick-time event's own key**: each is a level's watch for the player's shot, one the level fires itself, or a seat's. Every one is the
  right trigger's to answer.
- [data] The quick-time actions proper are separate actions: EIAQuicktimeInteractDrag (0x3C), EIAQuicktimeFire (0x3D), Block (0x3E), FastMelee (0x3F),
  JumpClimb (0x40), CrouchDuck (0x41). Besides the fight prefab's six (one each): 3 single InteractDrag triggers (Guillotine's blocked door, Uprising's
  van, Comrades' gas), 3 single quick-time Fire (Guillotine's rappel, each train's grapple past the jammed door: The Great Destroyer's doc calls its
  clone the kick), 5 single JumpClimb (the rappel; each train's hanging and dangling).

### How to tell them apart (what the code goes by)
1. **The trigger's action** is enough: play's own Fire is 0x07, the quick-time Fire 0x3D. A grip never needs play's 0x07.
2. **The 0x1E companion** on the same bus says *which* Fire it is: the fire check's (said in the log as "sure"). Without it (the trains' hidden Fire
   triggers) the code says "unsure" and leaves the Fire out all the same: the safe fallback.
3. **The bus's blueprint name** would say it too (`Gameplay/Logic/PlayerFireCheck`), but it needs new reads of the bus (as the fights' reader does
   for `QuickTimePrefab`); not needed for the rule, so not read.

### The van's push (for the record, and for the keyboard E in section 5)
- [data] `Levels/SP_Earthquake2/Prefabs/Logic/PushObject_1p`: the use (`OnInteraction`) starts Delay 6FB0 (1.3 s) which enables the push's
  EIAQuicktimeInteractDrag trigger (2D109AA4, client realm, edge). Each **press** (`OnTrigger`) goes to Delay 1C15 (**0.2 s**, server, RunOnce False,
  RemoveDuplicateEvents True), whose Out **resets** EventSwitch 98DF. Each **release** (`OnReleased`) moves the switch on (`NextOut`) and fires its out
  (Out0-Out4: a step of the push's animation, its effect and sound); **Out5** fires FinishSequence and FinalPush and disables the trigger. So the push
  counts releases that come close behind their presses; a lone tap is undone 0.2 s after its press, and a key held past 0.2 s is reset before its
  release counts.
- [game] The mod's mash (down 70 ms, again every 130 ms) pushed the van after **5** presses in the first push and **4** in the second (the second's
  extra count is not explained).

## 3. What is built (weapon.txt `qtegrips 1`)

### A. Play's own keys riding along are never the grips' (qtelist.h `Riding`, qtewatch.h `Ride`, qtewatch.cpp `Update`)
- Of the keys awaited in a **scripted moment** (the only place play's own keys are awaited at all), the grips leave out:
  - **play's Fire (0x07), always**: "sure" when a MeleeAttack (0x1E) trigger is live on its bus (the fire check), "unsure" otherwise; out either way;
  - **play's Jump (0x0C) and Interact (0x23)** while a single quick-time event's own trigger (0x3C-0x41, not a fight's) is live beside them and their
    key is not that event's key. Alone in a scripted moment they are answered as before.
- **Never left out:** a key a quick-time action proper awaits, whoever else awaits it too. The train's hanging (JumpClimb 0x40 with play's Jump 0x0C,
  both Space) and a fire check's Fire beside the quick-time Fire 0x3D (both the left mouse button) keep their key.
- **Never touched:** a fist fight's open prompt (its answer is the fights' reader's), a frame the fights couldn't be read, anything in play.
- The keys left out are taken out of what the frame awaits before the grips' step sees them (as the launcher's barred left button is), so:
  - a grip held from before presses the event's own key 0.1 s after it came (qte.h's `HeldMay` sees no play key beside it): the van's E;
  - a fresh squeeze presses the event's own key alone: E, never E with the left mouse button;
  - once the event's key goes, nothing awaited is left: the press ends; no left-button taps after the mash;
  - the rest of the mod's word on the quick-time event goes by the frame so ridden (`QteKeyAwaited`, the test grip's squeeze, the "QTE grips:" lines).
- Log, as a key comes to be left out (once while it stays so): `QTE: play's own action on the left mouse button awaited in a scripted moment, no
  quick-time event's own key beside it: not a quick-time event's own key, the grips never press it; a grip held from before presses the event's own key
  as ever (weapon.txt qtegrips 1; the right trigger fires the gun as ever); play's Fire a fire check's (a MeleeAttack trigger, action 0x1E, live on its bus
  E76F8600: the level's Gameplay/Logic/PlayerFireCheck) [trigger E76C0DE0]` (at the van's camera, before its E comes; "beside the quick-time event's own
  E" when the event's key is already awaited; "unsure ... never the gun's Fire from a grip all the same" without the companion).
- The reader's own line as a trigger comes says the rule in force (qtewatch.cpp `SayChanges`): with `qtegrips 1` play's Fire is tagged `(play's own
  action: never pressed by the grips, weapon.txt qtegrips 1: the right trigger fires the gun)`, play's Jump and Interact `(play's own action: answered
  only in a scripted moment, and never beside a quick-time event's own other key: weapon.txt qtegrips 1)` (in a scripted moment: `answered, this being
  a scripted moment, unless beside ...`). With `qtegrips 0` the tags are as before (`answered only in a scripted moment`, `answered, this being a
  scripted moment`).

### B. A grip owned by a quick-time event is freed when its hand is lost (qte.h `OwnerStepLost`, input.cpp `QteOwnStep`, `QteOwnAlone`)
- As before, a grip that presses (or is owed a press) is the event's from that frame until it is **read let go under 0.4**.
- New: it is also freed, **only on a frame its hand is unseen** (its grip not read, or its controller not tracked),
  - when its hand has been **unseen for 1.0 s** (`kOwnLostMs`);
  - sooner, **after 0.5 s** (`kOwnOverMs`) when the quick-time event is over (no press under way or owed, nothing awaited, no fight's prompt or run, the
    fights read).
  - The unseen time is **counted frame by frame, at most 0.1 s a frame** (`kOwnStepMostMs`), as the hands count their own: hands.cpp's `frameSeconds`
    and grasp.h's `dt` are capped at 0.1 s, and the hands' takes want a fresh crossing within 0.4 s of their own clock (grasp.h, holster.h, the pouch,
    the rockets, the grenade launcher). So a stall (one frame of 1.2 s) never ages the owner more than it moves the hands' clocks.
- **The event's again:** a grip freed while its hand was unseen whose hand is next seen **still squeezed** (never read let go in between) is owned again
  on that frame, until it is read let go. Its squeeze may be the one that pressed, and the hands' clocks may not have moved past its crossing: with the
  headset off its frames aren't asked for, xr_runtime.cpp runs nothing of the hands, while `QteOwnAlone` still steps the owner. A hand never seen again
  (the school gate: the test grip gone, the real controller never read) stays free.
- Kept: a hand seen with its grip squeezed stays owned until it is let go, however long the frame before; a press under way keeps it whatever the hand
  does (a mash with the controller out of the cameras' view); a blip under 1.0 s with the event live.
- Why (the review of 2026-12-02): the first build freed a grip once its hand was last seen 1.0 s before, counted by the wall clock, even with the hand seen
  squeezed on this frame; and never owned it again. qtetest 36j and 36k run that first rule beside grasp.h: after a 1.2 s frame right after a fresh
  squeeze answered E in play, and after the headset was off 3 s and back with the grip held, the hands took a dropped gun with the very squeeze that
  pressed E (two owners). Today's rule takes nothing in either.
- **Stepped with the headset out of focus too:** `ReleaseAll` (Sync's not-focused branch, bf3 not in front, the session not running) now runs the owner
  with the grips as read now (none with the session out of focus) and **runs the trigger list's reader** (`QteOwnAlone`), so its "awaits" lines go as
  the list reads none live. Nothing else of the hands' flags or presses changes there.
- Log: `QTE: the left grip's squeeze is the quick-time event's no more: the quick-time event over (nothing awaited, no press) and its hand unseen half a
  second, counted frame by frame (its hand unseen 0.50 s; weapon.txt qtegrips 1): the hands may take its next squeeze` (or "its hand unseen ... a
  second, counted frame by frame"); and when it is owned again: `QTE: the left grip's squeeze is the quick-time event's again: its hand seen again with
  the grip still squeezed, never read let go since it was set free (that squeeze may be the one that pressed): the hands take nothing with it till it's
  let go (weapon.txt qtegrips 1)`.
- **A prompt's squeeze refused for being the event's is said** (hands.cpp `UseFrame`, once a second at most): `Use: the left grip squeezed while the
  prompt ID_H_INT_... shows: refused, that grip's squeeze is still a quick-time event's (one owner per squeeze: it frees as the grip is read let go under
  0.4, or as its hand goes unseen a second, half a second with the event over)` (with "(the use test's hand: ...)" for `usetest`). Never in a fist
  fight's run (both grips the fight's by design; `QteFightLive` is checked whatever pickups.txt `usereach` says).

### Test tools (item 5 of the task)
- **weapon.txt `zoom 1` with nobody in the headset** (input.cpp `ZoomAlone`, inputrules.h `ZoomAlone`): the word held the zoom's *mapping*, and no
  mapping runs with the session out of focus, so the run's `zoom 1` logged "held" and the FOV stayed 55. Now, with the stand-in on and bf3 in front, the
  mod holds the right mouse button itself (`Input: the game's zoom held by the right mouse button itself (weapon.txt zoom with nobody in the headset: no
  mapping runs then)`), lets it go as the word, the stand-in or the front goes, and hands it to the zoom's mapping when the session focuses again. A test
  grip's quick-time press of the right button has the button meanwhile. Only the test words (`standin 1` + `zoom 1`) reach this code: not behind
  `qtegrips`.
- **The run's keyboard E at the van** (not counted while the mod's E was): both are the same scan code (0x12, `KEYEVENTF_SCANCODE`) by SendInput
  (`build\survey\up1202\scratch\up3.ps1`'s `Scan`, the mod's `SendKey`). The likely reason is the push's count (section 2): it counts releases and a
  press resets it 0.2 s on. The run's taps were separate driver calls seconds apart (14 taps over about a minute), so each tap's count was reset before
  the next; the 250 ms taps were released after their own reset. The mod's mash keeps each press within 130 ms of the last. Not proven in the game;
  `qtepeek`'s "keys seen: nothing" may only mean it read the input between taps. To check: one driver call that taps E six times 70 ms down, 60 ms up.

## 4. Offline tests
`tools\qtetest.cpp` 35-37 (and every row before them, unchanged), `tools\inputrulestest.cpp` 19, `tools\weaponwordstest.cpp` w2 (the new word in the
reader's chain).

| Row | What it shows |
|---|---|
| 35a | `Riding` on the van's second push's list: the fire check's Fire out ("sure", its bus E76F8600), E left; in play nothing; the check alone; the train's hidden Fire ("unsure", out) |
| 35b | never a key a quick-time action proper awaits (the hanging's Space, the grapple's left button); Jump and Interact ride beside InteractDrag, alone answered as before; a fight's six with the check; the list not read |
| 35c | `Ride` as `Bar`: out of await and hold, only what was awaited recorded |
| 35d | the van's second push with qtegrips 0, the game's count simulated from the dump: the held grip presses nothing in 20 s (why: play's own key); a re-squeeze presses E with the left button, then the left button alone (18 taps) after the push |
| 35e | qtegrips 1: the held grip presses E alone 0.1 s on, mashed, the van over after 5 presses in 0.71 s; never the left button; a fresh squeeze E alone |
| 35f | a squeeze in the push's scene after the mash: qtegrips 0 taps the left button 12 times, qtegrips 1 nothing |
| 35g | the first push (the check spent): the same keys frame for frame either way, three grips' ways |
| 36a | the school gate: owned through the scene either way; then never read: qtegrips 0 owned at 2250 s, qtegrips 1 free 0.5 s after it was last seen (not before), said once |
| 36b | the controller lost mid-mash: free at 1.0 s (1008 ms at 72 frames a second), not before |
| 36c | tracking lost with the grip squeezed: free 0.5 s on after the event, at 1.0 s with the event live, not before |
| 36d-e | a 0.5 s blip kept; a 3 s mash untracked owned throughout |
| 36f | no step for 0.5 s or 2 s, the hand back seen squeezed: kept either way (as qtegrips 0); a 2 s gap with the hand unseen counts 0.1 s, free once its frames come to 1.0 s (1010 ms counted), said once |
| 36g | a clock gone back: counted from then; a 0.999 s step counts 0.1 s; free after 65 more steps of 14 ms (1.0 s counted) |
| 36h | hands seen every frame: `OwnerStepLost` is `OwnerStep` frame for frame over 20 000 frames |
| 36i | the gate's prompt (usepoint as hands.cpp asks it): owned, no use asked (the run's silent refusal); free, the use asked 7 frames after the squeeze |
| 36j | the review's stall, with grasp.h's hands beside each owner (the player's gun put away, a dropped gun under the empty left hand): a fresh squeeze answers E in play, E goes 0.15 s on, then one 1.2 s frame with the hand seen squeezed. The first rule frees it and the hands take the gun with that squeeze on the stall's frame; today's keeps it (as qtegrips 0), nothing taken; let go and squeezed again: taken that frame |
| 36k | the review's headset off: the same squeeze, the headset off 3 s 70 ms after E went (the owner stepped unseen: free at 0.5 s, said; the hands not run), back still squeezed. The first rule leaves it free and the hands take the gun on the first frame back; today's owns it again that frame (said), nothing taken; let go and squeezed again: taken |
| 37a | Semper Fidelis's train (The Great Destroyer's is its clone): grapple, hanging, dangling, three grips' ways, scripted and not: the same presses, keys and times |
| 37b | the fist fights (the interrogation, the cellar, Solomon, the rat and its free play): held, fresh, squeezed between prompts: the same keys frame for frame |
| 37c | The Great Destroyer's train kick (0x3D) beside its hidden play Fire: fresh the same frame for frame; a held grip one click either way, qtegrips 0 at the trigger's listing, qtegrips 1 0.1 s on (as every single's: qtetest 27j) |
| 37d | after that kick, the hidden Fire still live: qtegrips 0's fresh squeeze taps the left button 34 times (the van's fault again), qtegrips 1 nothing |
| inputrulestest 19a-b | the headless zoom: held only with the word, the stand-in and the front; input.cpp wired so |

**Found by 37c-d (not seen in the game):** wherever a level's hidden Fire trigger is live in a scripted moment beside a single quick-time event (The
Great Destroyer's train kick, if nothing was shot since trigger 7B95; Semper Fidelis's grapple, if nothing was shot since GeometryTrigger 162C or the
end of scene 37B05F39), today's DLL has the van's fault too: a fresh squeeze taps the left button on after the event (the sim keeps the trigger
live; in the game it disables itself as it takes the first press, so that may be one press: one round fired from the gun in hand, unless the
scene's input restriction holds it back as the van's did). `qtegrips 1` ends it. There a grip held from before also presses the kick 0.1 s after
its trigger is listed instead of on that frame (37c; the kick's window is 7.0 s). Runbook step 10 runs this in the game. The finished missions' own
windows are otherwise unchanged (37a-b).

**What qtegrips 1 changes in the finished missions, all told:** wherever a play-Fire trigger is live during a scripted moment, a squeeze no longer
presses the left mouse button (with `qtegrips 0` a fresh squeeze there fires the gun in hand; play's own keys are never awaited in play, so nothing
changes in play). In the finished missions that can be: the trains' hidden Fire just above; Swordbreaker's roof Fire (the AT4's); and Rock and a Hard
Place's E4384A8E, live from the Stinger's pickup to the level's end. With the AT4 or the Stinger in a hand the left button is never a grip's anyway
(`QteBarred`: a launcher in a hand), so there the change shows only with another gun in hand. Play's Jump and Interact change only beside a single
quick-time event's own other key: Semper Fidelis's hanging (JumpClimb with play's Jump, both Space) keeps its Space (37a).

## 5. Runbook for the next game session
Before: install the lane's DLL; `build\weapon.txt` with this session's test lines first (as the Uprising run did), the hand-over lines after; the owner's
save backed up and put back at the end (close the game, copy the 4 files, check the SHA256s). A save copy goes in with the game closed (the 4 files of
`build\saves\<copy>` into `Documents\Battlefield 3\settings`), launch, RESUME CAMPAIGN, Cancel the EA cloud dialog with a test
save in place. Nobody in the headset unless a step says so: `standin 1`, `forceheadless 1`, and **the headset in standby all through** (SteamVR's
`vrserver.txt`: device 0 in standby, as in the Uprising run), so the session is out of focus: steps 5 and 6 test the new path (`QteOwnAlone`) only so.
With the session focused `QteStep` runs every frame and reads the trigger list under `qtegrips 0` too, and those steps would prove nothing. Copy
`build\bf3vr.log` out after each step.

Each step twice where it says so: first with `qtegrips 0` (as today: it must match the run's lines), then `qtegrips 1`. With nobody in the headset
`qtegrips 1` runs the trigger list's reader between the tests too (`QteOwnAlone`), so its trigger lines (`QTE: the game awaits ...`, `QTE: the game no
longer awaits ...`, `QTE: a live trigger for action ...`, `QTE: play's own action on ...`) come at their own moments, where `qtegrips 0` logs them
only while a `qtetest` runs (the reader runs in `QteStep` alone); and play's own actions carry the new tags (section 3A). Expected, not a
difference: compare the lines each step names.

1. **The rat** (`up_SaveAfterIntro_2026-12-02`): the Meat Market route of the run's Part 2 (the crouch prompt by Left Ctrl held 1.5 s, the prone prompt
   by Z) into the rat's box A908 at (-165.25, 64.45, -96.95). `qtetest 600 held`, then after LOAD LAST CHECKPOINT `qtetest 600`. Must show, both rule
   sets alike: `QTE fight: the game awaits the quick-time Fire (the left mouse button), a press [a scripted moment]` about 8.4 s after the box; `press 1
   (the left mouse button): seen by the game after` under 50 ms; no death; then 30 s of free play with squeezes: no `QTE: press` line, `qtepeek`: six
   live, gates 0.
2. **The stab** (`up_SaveAfterSneak_2026-12-02`), `qtegrips 1`: walk crouched from the door to the guard's back; `filmtrigger 0.3 1 1` (stand-in head
   at -80): `Use: the game targets a scripted prompt ID_H_INT_SP_EARTHQUAKE2_STAB ... the right trigger answers it` and the kill's scene 0.4 s after the
   fire; once more with `knifetest 60`: the grip's tap (`Knife:` lines). No `QTE: press` line in either.
3. **The van, the check spent** (`up_OutsideBazaar_2026-12-02`): fire one round inside the lot before the push (`filmtrigger 0.3 1 1`; the check
   disables itself); `usetest 60` + `qtetest 600 held` at the push prompt (-44.72, 66.72, -48.76). Both rule sets: E 1.3 s after the use, `press 1 (E):
   seen ...` within 0.15 s of E coming, the van over in about 5 presses, no line naming the left mouse button. The same in both logs apart from times:
   the `QTE: the left grip ...`, `QTE: press N ...`, `QTE grips: ...` and `... let go after ...` lines. Trigger lines logged between the tests are
   `qtegrips 1`'s alone (above).
4. **The van, the check live** (`up_OutsideBazaar_2026-12-02`, reloaded): no shot inside the lot before the push (shots at the spawn, as the run's, are
   fine). Before the use: `QTE: the game awaits Fire (action 0x07) ... [trigger ..., bus B]` and `QTE: a live trigger for action 0x1E` (as the run; with
   `qtegrips 0` they show only once a `qtetest` runs, with `qtegrips 1` as the lot's check arms). Every push: `usetest 30` at the prompt with the
   quick-time word in the same write (the push's use needs the use test's hand with nobody in the headset: no use, no push camera, no E).
   - `qtegrips 0`: reproduce the run: `usetest 30` + `qtetest 300 held`: `QTE grips: E, the left mouse button awaited ... a grip held from before doesn't
     press play's own Fire` for 20 s; then let go and squeeze again (`qtetest 0`, then `qtetest 300 held`): presses naming `E, the left mouse button`,
     then `the left mouse button` alone.
   - `qtegrips 1`, the held grip: `usetest 30` + `qtetest 300 held`: at the push's camera `QTE: play's own action on the left mouse button awaited in a
     scripted moment, no quick-time event's own key beside it ... play's Fire a fire check's (a MeleeAttack trigger, action 0x1E, live on its bus B ...)`;
     at E: `QTE: the left grip squeezed already ...: the game awaits E: tapped 70 ms, and again every 130 ms`, `press 1 (E): seen by the game after` under
     50 ms, `the game no longer awaits InteractDrag ... after` under 1.5 s, the van over; **no press line naming the left mouse button**, none after the
     mash; the stretch's end line `E awaited ... over: 1 press, the first by the left grip taken as it was held`. Step 5 follows here, before the fresh run.
   - `qtegrips 1`, the fresh grip, on another load: `usetest 30` + `qtetest 300`: E alone.
5. **The owned grip let go unseen (break B)**, `qtegrips 1`, right after step 4's held push has won (`qtetest 300 held` still running, its grip still
   squeezed, the scene over), before the fresh run: write `qtetest 0`. Must show 0.5 s later: `QTE: the left grip's squeeze is the quick-time event's no
   more: the quick-time event over ...` (not after the fresh run: its test grip is let go as E goes, which frees the grip by its let-go, a line never
   said). Then LOAD LAST CHECKPOINT, walk to the van, `usetest 60`: `Use: the left grip's squeeze is the prompt ID_H_INT_SP_EARTHQUAKE2_PUSH's` (not
   refused), and no `... is the quick-time event's again` line (the test grip gone, the real controller never read). With `qtegrips 0` the same steps
   reproduce the run: no "no more" line, the use test's squeezes refused with no line.
6. **The reader with nobody in the headset**, after step 4: `qtetest`, `usetest` and `knifetest` lines out of weapon.txt, `standin 1` and
   `forceheadless 1` kept, the headset in standby; walk into the lot (the check arms) and fire one round by `filmtrigger 0.3 1 1` (never the mouse).
   - `qtegrips 1`: must show at that second `QTE: the game no longer awaits Fire (action 0x07, the left mouse button) after N s [trigger ...]`.
   - `qtegrips 0`, the same walk and round: no such line at that second (the reader doesn't run); it comes only at the next `qtetest`'s first frame,
     as the run's 08:10:44. If it shows at the round's second under `qtegrips 0`, the session was focused and the step proves nothing: check the
     headset's standby and run it again.
7. **The train's QTEs** (Semper Fidelis, `sf_SaveBeforeC4_2026-11-18` in `build\saves`), `qtegrips 1`, `qtetest 600` then `qtetest 600 held`: the
   grapple one left click (`press 1 (the left mouse button): seen`), the hanging one Space, the dangling climb about 30 Spaces, the checkpoint
   TrainrideRoof; no `QTE: play's own` line. Compare with `build\logs\bf3vr_1118_qtetrain.log`. That log's grapple listed only the quick-time Fire
   (0x3D, trigger E769E730) and the hanging JumpClimb with play's Jump (0x40, 0x0C): no hidden play Fire was live there, so this step runs the train as
   the finished mission was played. Step 10 runs the one changed path.
8. **The headless zoom**: `standin 1`, `forceheadless 1`, `zoom 1`, nobody in the headset, a gun in hand: `Input: the game's zoom held by the right mouse
   button itself ...` and the `FOV: source` line at the gun's zoomed FOV (40 on the AKS-74u) within a second; `zoom 0`: `Input: the game's zoom let go
   ...` and FOV 55.
9. **With a person** (the owner, when awake; `qtegrips 1`, `standin 0`): step 4 with a real grip held from the use (E pressed, the van over, no left
   button); the same with the controller switched off right after the push: `... no more: ...` within 1.0 s (0.5 s once the scene is over); any door
   prompt after: opened by a click. Then a squeeze that answers a prompt, the headset taken off at once and put back on with the grip still held:
   `... no more: ...` while it's off, `... is the quick-time event's again ...` the frame it's back, nothing picked up or drawn with that squeeze; let go
   and squeezed again: the hands take it.
10. **A finished mission's train with its hidden play Fire live** (the one quick-time path `qtegrips 1` changes in a finished mission: 37c-d), each rule
    set from the train's start again (a checkpoint reload may not bring the hidden trigger back): Semper Fidelis from TrainrideStart (a copy of
    `user_live_2026-11-18_0541`; not `sf_SaveBeforeC4`, step 7). Its hidden Fire triggers: 452D7CD3, enabled as the player enters GeometryTrigger 162C
    (the landing's car), and E1961596, enabled as the scene 37B05F39 ends; each disables itself on the first shot ("the first shot wakes two idling
    guards"). So fire no round from the landing to the grapple: car 1's two guards killed without a shot (any left alive knife the player about 7 s after
    control), the M1014 at the jammed door taken (R held 0.6 s) and not fired. Write `qtetest 600 held` before the door (with `qtegrips 0` the reader
    runs only while a `qtetest` runs). Before the door scene the log must have `QTE: the game awaits Fire (action 0x07) ... [trigger ..., bus ...]` (the
    entity of 452D7CD3 or E1961596) and no `the game no longer awaits Fire` since; if not, the path wasn't reached: write down why and start over.
    - `qtegrips 0`: the held grip presses the grapple's left button within a frame of `QTE: the game awaits the quick-time Fire (action 0x3D) ...`
      (37c: 0 ms), `press 1 (the left mouse button): seen`, won; then, the scene still running after it, `qtetest 0` and `qtetest 60` (fresh): a press
      naming the left mouse button 0.3 s on (37d: the van's fault, the gun's Fire). 37d's sim keeps the hidden trigger live and counts 34 presses; in
      the game the trigger disables itself as it takes the first press (its `OnTrigger`), unless the scene's input restriction holds the input back
      as the van's did, so one press or a few may be all: write down how many, and whether a round was fired.
    - `qtegrips 1`: at the door scene's camera `QTE: play's own action on the left mouse button awaited in a scripted moment, no quick-time event's own
      key beside it ... (unsure: never the gun's Fire from a grip all the same) [trigger ...]`; the grapple pressed about 0.1 s after its 0x3D line
      (37c: 112 ms), `press 1 (the left mouse button): seen`, won; the same `qtetest 0`, `qtetest 60` after it: **no press line naming the left mouse
      button**.
    The Great Destroyer's train is the same with its D743AF19 (enabled by GeometryTrigger 7B95; the kick, 0x3D, won on its release within 7.0 s) when
    a save at its train is to hand.

What only the game can prove: that the push takes the mod's E with the check live (steps 4-5), that the fire check's 0x1E really is MeleeAttack
(step 4's lines), that the reader and the owner run with the session out of focus without a cost (the frame lines in steps 5-6), that a finished
mission's train with its hidden Fire live still wins its grapple with the held and the fresh grip and that nothing presses the gun's Fire after it
(step 10), and the real grip and headset, the owner owning a squeeze again as the headset comes back (step 9). Until then `qtegrips` stays 0 by default.

## 6. A fist fight's six left live in play (Comrades' corridor, 2026-12-09)

Built and checked offline only (qtetest 38); not yet run in the game. Not behind a word: it acts with `qtegrips` 0 or 1 alike.

**What was wrong.** [data] Three fist fights are never stopped by their level, so their six quick-time triggers (0x3C-0x41) stay live on their
bus after the fight: Comrades' corridor by the lift (`CorridorSluice_Squad_Logic` BB472C3E, started by the scenario 9FEFE6ED's TriggerProps; that
scenario's ScenarioFinished goes to Stop on 2A0F11D3, the fail animation's entity, never to the prefab), Uprising's rat (MeatMarket 2AECE263,
started by a GeometryTrigger, no Stop) and Kaffarov's ending (SP_Villa, Blackburn's AA363546, started by a Delay, only Failed wired). Every other
fight's Stop is wired (the metro 3A679633, the stairs BB85EFD2, the cellar 8674DCE8, the parking lot 8BB79EF8, the bank's bathroom F71B6944, the
finale's, the villa's Chopper and Rail). [code] input.cpp's `QteOwnStep` stored the quick-time flag (`g_qteAnyLiveNow`) true while any bus was live,
so after such a fight B's hold was refused ("a quick-time event is live", pausemenu.h), the right A was not X (ejectkey.h `ACounts`) and a free grip's
click with no prompt was not the use key's tap (usepoint.h `TapBar::kQuickTime`). [game] In three of the owner's rat runs (2026-12-02) that was 17.4 s,
23.9 s and 170.6 s of play; the six went 2.8-3.5 s into the next scripted scene each time (not at the level's end, as uprising.md item 6 says). No log
has a refused pause yet: the case rests on the data and the code. Nothing that answers a quick-time event reads the flag.

**The rule** (qte.h `FightsAlone`, `LeftoverStep`; input.cpp `QteOwnStep`, `SayLeftover`). Alone: in play (QTE on, bf3 in front, `InPlay`), every live
bus read as an attached fist fight, nothing awaited, barred or riding, no prompt, the frame read, no fight's run (`FightStep`: a prompt and 6 s after).
After **10 s of play alone** (`kLeftoverMs`) the flag is stored false, from that frame on. It is counted again on the first frame of anything else: a
prompt, a key awaited, a scripted moment, a frame not read, a bus not read as a fight, more buses than when it was set aside (another fight's six), the
clock gone back. None live on a frame read (the six gone, a load) ends it unsaid. Frames not stepped (the headset off) neither count nor end it. The
flag's expression is otherwise as before; the grips' presses, the fights' guard and run and the other flags are untouched.
- Real fights' waits stay under 10 s even with no scene at all: in 21 fights in the logs the six came 0.3-0.7 s before their scene and 2.2-8.4 s
  before the first prompt, and each next prompt within 8.8 s of the last; a fight's run holds 6 s past each prompt, so only a gap of over 16 s from
  prompt to prompt could be set aside, and a prompt counts again on its first frame (qtetest 38d, its edges).
- The blind spot: buses are not told apart, so a left fight's six swapped on one frame for a new fight's (the same count), or a new fight's coming
  during frames not read for under a second, stay set aside through its lead-in (0.3-0.7 s) to its scene's first frame. A key does nothing with every
  gate shut (qtetest 24e, 24h), and B's pause is refused in a scene anyway.
- Not built: the review's amendment 5 (set aside only a fight the mod saw run). Lead-ins of 0.3-0.7 s and first prompts 2.2-8.4 s after the six are
  already under 10 s, and it would keep the fault wherever the mod didn't see the fight's prompt (the headset off during it, a load right after).

**Log** (once each, 200 lines at most): `QTE: a fist fight's quick-time triggers left live: 10 s of play with only them live (1 bus, each read as an
attached fist fight; no prompt, no key awaited, no fight's run, no scripted moment): ... set aside: B's pause, A as X and a free grip's click with no
prompt no longer wait for them; ...`, and when counted again `QTE: a fist fight's quick-time triggers left live count again after 7.4 s set aside: a
second or more not alone in play (...), counted from its first frame (1 bus live, 1 before): ...` (or "another fist fight's triggers came live", "the
clock went back"), said 1 s after the first frame not alone (at once for the other two).

**Offline:** qtetest 38a (the rule's cases), 38b (the corridor as its data has it, won, then 600 s of play: B refused at A + 7.5 s, the menu at 11 s
and closed at 21.5 s; a click and A at 9.9 s barred, at 10.1 s the use key's tap and X; the tap's E with the gates shut: nothing), 38c (the rat as the
owner played it), 38d (every real fight with no scene, never set aside; the edges), 38e (singles never), 38f (what counts them again), 38g (input.cpp's
lines word for word).

**In the game** (Comrades from `Elevator Fight Save`, or Uprising before the meat market): win the fight; about 10 s after its run ends in play the
set-aside line; B held 1.5 s opens the menu, again closes it; A as X and a free grip's click work. Pass: no `no pause menu: a quick-time event is
live` between a set-aside line and the next count-again line, except in its last second; the count-again line 1 s into the next scene. Ask for B only
after the set-aside line (a scene, a prompt or a load before it starts the 10 s again). In a scene with the six still live a refusal names the
quick-time event first (pausemenu.h and usepoint.h ask it before the scene), as before. A load says a count-again line only if the six are still read a
second into it; otherwise the next line is a new set-aside line. With nobody in the headset none of this steps outside a weapon.txt `qtetest` window
with the stand-in on (`QteAloneOn`): there `ReleaseAll` stores the flag false every frame anyway.

**No live off switch:** no weapon.txt word turns the rule off (`qtefight 0` would stop the grips answering fights too); a fault found in the game
means a rebuild.
