# A click by the gun opens the door (lane-doorclick-1209)

Lane doorclick-1209, 2026-12-09, from main a27ae87. Built and checked outside the game (`tools/at4test.cpp` t21, `tools/m224carrytest.cpp`
c4b); **not yet run in the game.** The rule is `src/usepoint.h`'s `Ask::kNear` (its header tells it), with its inputs from `src/hands.cpp`'s use
path (`UseYields`, `UseClear`, `UseFrame`).

## 1. The owner's request

2026-12-09, about 06:20, in the headset (his words):

> "Also, one issue that I'm going through is, one issue that I just went through is opening doors, like opening the door to the laundry room in
> Operation Swordbreaker. I want to be able to hold my gun and open the door at the same time. You know what I'm saying? Like, it doesn't like
> activate the scripted event of him opening the door. But I want to be able to open it with either hand. So if I'm holding the gun, and instead
> of with the trigger grip, but with holding it with the barrel, right? But I have my right hand free. I should be able to not even hold grip,
> but click grip, and it should activate the scripted event of him opening a door. This has to be for every door. It's not only for this level.
> This has to be for everything. Or the reverse. If I'm holding the gun with the trigger grip, my rifle, and I have my left hand free, it's not on
> the barrel, it's free, I should be able to kind of just click grip and it activates it because I'm right in front of the scripted event of
> either opening a door, whatever it is. But I'm having trouble with trying to open these doors."

His earlier words on the same rule (`usepoint.h`'s header): 2026-11-25 "holding the grip button instead"; 2026-11-26 "make those grip prompts very
responsive, like even a click will open whatever. That's like the interactive button".

## 2. What his run's log shows

`build\logs\bf3vr_1209_0546_owner_frame_doors.log` (a copy of that run's `bf3vr.log`, 73473 lines, on the Steam Frame).

**Door 1, the bank's breach** (`ID_H_INT_SP_BANK_BREACH` on the interact key, shown 06:11:18.586, used only at 06:11:38.693: 20 s). The M4A1 has
an underbarrel launcher (the log calls its front "the launcher's front grip").
- 21.513: the left's click at (-9, -45, 30) cm from the neck, under 0.6 at 21.805 (0.29 s), in place, the M4A1 in the right by its pistol grip
  since 20.667: nothing. It was "something else's: within 25 cm of the gun in hand" (`UseYields`' `kUseNearGun` rule): most of his clicks by the
  gun died there.
- 23.416: the front click: the left let go of the front grip at 23.124 and squeezed again 0.29 s later at (-20, -39, 32), the right on the pistol
  grip. Given up at 23.513, "its hold on the gun's front wasn't taken again with it": LauncherSupport never took the front grip again (the palm
  was past its 250 mm), so `kFrontWait` (0.1 s) ran out.
- 24.263 (0.19 s), 24.569 (0.12 s), 24.777 (0.18 s): clicks by the gun, all nothing. At 29.110 one closed on the gun's lever ("Held magazine:
  the fist closed on the lever"); others regripped the pistol grip.
- In the end he put the gun away on his shoulder (37.902) and the empty right hand's squeeze opened the door (38.679, held 0.46 s).

**Door 2, the laundry room's door** (an unnamed prompt on the interact key, shown 06:13:44.661, used at 06:13:48.718; a fist fight's quick-time
events start at once).
- From 44.925 the left holds the M4A1 by its handguard alone (the right let go of the pistol grip).
- 45.856, the right's click at (15, -37, 23) cm, 0.26 s, grip 0.73: "within 25 cm of the gun": nothing (nothing took it either: a dead squeeze).
  46.510 (0.72) the same.
- 47.092, the right's regrip click: the pistol grip taken at 47.301 and let go 56 ms later at 47.357: nothing.
- 47.537: a squeeze at the belly took a fresh magazine, put back at 47.732.
- 48.092, the gun now in the right: the left's click by the belly given up at 48.329, "carried by the belly or a chest with a gun in a hand"
  (`h.moved` with `Hand::nearBody`: it moved a little as it squeezed).
- 48.453: the left's next click, let go after 236 ms: used.

**Guillotine's mortar** (`ID_H_INT_SP_BANK_MOUNT_MORTAR`, shown 06:18:26.915, used 06:18:29.944: 3 s). The M224 carried (`m224hold.h`, the
right hand carrying it rigid, the left on its tube), free hands asleep.
- The right's clicks at 26.942, 27.249, 27.528 and 28.222: "its hand holds something". `UseFrame`'s `holdsGun`: while free hands are asleep
  the right counts as the game's gun's hand.
- The left's tube squeeze, held from before, was shown as "the prompt's once it has shown 0.15 s" for 2 s and never was: it had moved by the
  body (`h.moved` with `nearBody`); `GunInAHand` is true while asleep (the grasp cleared to kHeld, trigger 1) and `GripOf` had no body test.
- He let go of the tube (28.874); the left's clicks by the belly at 29.055 (the carry took the tube and let it go, 0.222 s) and 29.374
  (0.181 s) were never the prompt's: both moved in their first frames, and the body rule ("moved by the belly") gave them up.
- 29.694: a squeeze let go 222 ms later (29.916) was the prompt's.

**His clicks this run**, squeeze to let-go: 56, 70, 111, 124, 153, 236, 306, 338, 351 ms. They moved 0 to 2.2 cm.

## 3. The rule: a click near the gun (`Ask::kNear`)

**It begins** (`NearFrom::kBy`) as a fresh squeeze while the prompt shows (or in its gap) of a hand that is empty at its first frame, whose only bar
is the gun's nearness (`Hand::yield` with `Hand::nearGun`: `UseYields`' last rule, within 25 cm of the gun in a hand, nothing else's place there),
while the other hand holds the gun by its pistol grip (`Hand::otherGrip`) or by its front alone (`Hand::otherFront`, the grasp's kBarrel), as at
that first frame (`HandState::startOther`); not the other hand's used prompt, and not barred (a prompt that gives a gun, with a gun in a hand).

**While it's down** it stays the hands', exactly as before: never spent, owned, claimed nor busy, so a regrip, the handguard or a front grip take
it at once, and a held one keeps it. No delay is added to anything of the gun's.

**It's asked** (`Ask::kNear`, a tick on that hand) as it's let go, if:
- it was down `kClickMost` or less;
- it stayed within `kClickCarry` of where it squeezed, the let-go frame's own place included;
- it took nothing but the gun's own hold (`Hand::gunHold`, section 4);
- within `kUndoWait` of the let-go the hand is empty again (the gun's hold it took let go) and the other hand holds the gun as at its first frame.

**It comes to nothing** (`Out::nearEnded`, `NearEndWord`) if it's held past `kClickMost` (a hold: the gun's), carried past `kClickCarry`, the hand
takes anything that isn't the gun's own hold, its squeeze comes to a place of the hands' (`Hand::yield` for anything but the gun's nearness: a
holster's, the knife's, the left chest's grenade, the belly's) while down, at its let-go or while the undo waits, the gun isn't back as it was in
time or the hand squeezes again first, the other hand's use comes first (one use for both), the prompt goes or another shows, or its grip goes
unread.

**It's turned into one** from the prompt's own fresh squeeze (`NearFrom::kOwned`) that comes within reach of the gun, or that the gun's own hold
takes, before its use was asked (till now those gave up), and from the click on the gun's front through its fallbacks (section 5).

**The times** (72 Hz):
- `kClickMost` 0.45 s: his longest click (351 ms) and about 100 ms more. It equals `kFreshAsk`, so every squeeze has one bound: shorter is a click,
  longer a hold (the prompt's when held away from everything, the gun's when held by the gun). A squeeze let go after 32 down frames (0.444 s) is a
  click; at its 33rd frame (0.458 s) it's dropped.
- `kClickCarry` 8 cm: about four times his largest click's movement (2.2 cm), and half the shortest reach the reviews test (15 cm in t19b; the
  belly's reach in t19a is 18 cm).
- `kUndoWait` 0.15 s: the grasp lets go after 3 frames under 0.35, and the use sees it a frame later. Support, LauncherSupport and PistolSupport let
  go under 0.4 on the let-go frame itself, and so does handmag (its seated magazine or lever), seen the frame after. Asked on the first frame from the let-go (L) to L+10 that finds the gun back as it was; not back by
  L+10, dropped there (`NearEnd::kGun`).

"One owner per squeeze" (the audit of 2026-11-19) stays true: while the squeeze is held its owner is the gun's hold, and the use is asked only
after the let-go, once that hold has been let go again. A take that lasts (an item, a place) cancels the click. One use a near click, one for both
hands. Owed in the prompt's gap (`HandState::dueHow`) and asked again after a moment's failure (`Rearm`), as any click let go.

## 4. What a click may take and let go again

| Counted: the gun's own hold (`Hand::gunHold`) | Undone when |
|---|---|
| The grasp's regrip of the pistol grip from the front alone (kGlide or kHeld in this hand) | the grasp's let-go puts the gun back in the other hand's front alone (kBarrel): `otherFront` again, 3 frames after the let-go |
| Support's handguard and the grenade launcher's grip (`g_supportingBy`, `g_onM320By`; the launcher's grip is no `Hand::front`: section 5) | let go under 0.4 on the let-go frame |
| LauncherSupport's front grip: a launcher-pose gun's, a held gun's, the 870's fore-end at home | the same |
| PistolSupport: the train pistol's left (`g_pistolSupport`, and its blend's 5 frames after, `g_pistolBlend`) | the same |
| A held gun's own part, the gun as it was (`GunHold::kPart`, `usepoint::PartStep`, `g_usePartBy`): handmag's seated magazine taken and not yet free (`hideSeated` with `holding`, not `pulledOut`), or its lever drawn less than half its travel since its take (`kLeverToCharge`, handmag.cpp's own), nothing else in that hand | handmag lets go on the let-go frame (the magazine stays in; the lever springs home, nothing chambered); seen the frame after |

Excluded outright, never undone in the use's eyes, because their takes change the gun or the kit (and a let-go doesn't always put them back):
- everything else behind `HandIn::busy`: the pouch's magazine; handmag's magazine or box pulled free or taken from the shoulder, its lever drawn
  half its travel or more since its take (let go, a round is chambered; a handle into its notch passes that first), its lid and its belt; a 40 mm
  round, the M320's barrel or rim; a shell or the bolt handle; a case or a rocket; the Stinger's aerial; the M416's charging handle
  (`reload::HandleSide`); the lining; a grenade; a quick-time squeeze;
- the pistol's slide and its magazine;
- a take of a gun off the ground that is waiting (`pendingSide`);
- the trigger pulled to 0.4 or more (a shot is no click), the pump's fore-end out of its home (a stroke is the pump's);
- every hard place: a holster's place, a draw or a put-away, the knife's place, the left chest's grenade, the belly's own zone (`BellyTakes`) with
  a gun in a hand, a lying gun nearer than the prompt.

So a click that pulled the magazine out, drew from a shoulder, took a grenade or drew the knife never opens the door, nor one that drew the lever
far enough to chamber a round or took the M416's charging handle. One that took the seated magazine or the lever and let it go again in place,
the gun as it was, does (the review of this lane's first build, finding 1: it was "took something" then; one of the owner's squeezes at door 1
closed on the lever, 29.110). A click a few centimetres off those parts that takes nothing does open it.

## 5. The click on the gun's front

`Hand::front` is the handguard or a front grip, never the grenade launcher's grip, as on main (6b92603, by the review of 01a5132's finding 2: a
move from the handguard to the launcher's grip to fire it is no click on the front). This lane's first build counted the launcher's grip; the
review of that build (finding 2) put main's rule back: a re-grip of it, or a move to it from the handguard within `kClickGap`, would have pressed
E with no prompt (the tap), and with a prompt asked the use as the hand took it. On the launcher's grip the hand holds the gun's own hold
(`Hand::gunHold` kFront, Support's), so with a prompt a click there is a click near the gun (asked as it's let go) and a move to it from the
handguard is a click on the front whose hold is taken instead (`NearFrom::kFront`: held, dropped); with no prompt neither taps. A launcher-pose
or held gun's front grip (LauncherSupport, `g_onLauncherBy`) was a `Hand::front` already: door 1's "launcher's front grip".
- Taken again within `kFrontWait`: `Ask::kFront`, as before.
- Not taken again within `kFrontWait` (door 1, 06:11:23.513): no longer given up. It becomes a click near the gun (`NearFrom::kFront`), asked as
  it's let go if it was a click (down `kClickMost` at most, moved under 8 cm, the other hand still on the pistol grip). Held past 0.45 s: dropped.
- Let go before its hold was taken again (`NearFrom::kFrontLetGo`): asked as a click near the gun. The review of 01a5132 (finding 2) made that
  nothing; its point, never asked on the squeeze's own frame on the way to the magazine well, is kept: a click near the gun is never asked on a
  squeeze's frame, and a magazine taken is `kTook`. Let go at a place of the hands' (`Hand::yield` for anything but the gun's nearness: the
  belly's, a holster's), never: the review of this lane's first build, finding 3, as a click by the gun's let-go there is `kElse`.
- The gun gone from the other hand: given up (`GaveUp::kFront`), as before. Something else taken: given up (`kTook`), as before. A prompt that
  gives a gun, with a gun in a hand: never.

## 6. The mortar (the scene's gear)

From `m224hold.h`'s `LeftStep` and `hands.cpp`'s `GearCarryStep`: neither hand's grip can do anything to the gear. The carrier's grip isn't read
at all (the mortar is rigid in that hand: a click can never drop it); the left's let-go or retake only blends the glove on the tube (kTake 0.6
within 20 cm of its hold, kLetGo 0.4), and it lets go when the use claims the squeeze (`LeftIn::owned`). So:
- the carrier hand is empty for the use while the gear is carried (`UseGearHand`: last frame's carrier, free hands asleep), and the near-gun rule
  is off for both hands then (the grasp's gun with free hands asleep is no real gun). The right's clicks are a free hand's: 26.942 would have been
  asked as it was let go, about 27.2;
- the left's quick squeeze in place, whether the tube hold takes it and lets it go or not, is a free hand's click through the body rule below:
  29.055 would have been asked at 29.277;
- the left's tube squeeze held from before stays not the prompt's: a fist held from before that moved by the body, as at any door. Letting go of
  the tube alone is no click (`GripOf` says so: `Grip::kBodyHeld`, "the body's: let go and click").

`GunInAHand` and the bar of a prompt that gives a gun are untouched.

## 7. The body rule for fresh squeezes

A fresh squeeze the prompt owns, by the belly or a chest with a gun in a hand (`Hand::nearBody`), is the body's once it has been carried
`kClickCarry` since its first frame (`HandState::carried`), not as soon as it "moved": a hand that moves a little as it squeezes is a click (door 2's
48.092, the mortar's 29.055 and 29.374). Moved there at all and still held at `kClickMost`, it's given up as before, so a held squeeze at the belly
stays the body's. A squeeze held from before, and the use key's tap, keep the old rule (`h.moved`) exactly. The reloads at a door are unchanged:
a squeeze in the belly's own zone is the belly's (`BellyTakes`, a yield), as before.

## 8. With no prompt showing: the use key's tap, unchanged

The tap paths keep `h.moved`, the near-gun yield as a full bar (no click near the gun without a prompt), and the front click's tap with its
`kFrontWait` and `tapGone`, bit for bit. With no prompt the mod sees, nothing says a press is wanted: a regrip or handguard click in a fight would
press E, and at a vehicle or a mounted gun that puts the player in it or on it mid-fight. Every door, breach, climb and the mortar is a prompt the
mod sees (`ByHand`), so the click near the gun covers them all. The truck keeps the free hand's click away from the gun, and Y. `pickups.txt`
`interact` is unchanged.

## 9. The lines (`bf3vr.log`)

- `Use: the <hand> grip squeezed by the gun while the prompt <name> shows: the gun's as ever (...); let go within 0.45 s in place, it's a click:
  the prompt's use`, once a showing a hand.
- `Use: the <hand> hand's hold on the gun's front wasn't taken again with its squeeze (0.10 s): a click near the gun now: ...` and `Use: the <hand>
  hand let go of its click on the gun's front before its hold was taken again: a click near the gun: ...`, each time.
- `Use: the <hand> hand's squeeze by the gun at the prompt <name>: no use (<why>)` and its `Interact:` line, at most once a second a hand (the rest
  counted): why in `NearEndWord`'s words (held 0.52 s, moved 12 cm, it took something, a place of the hands' and which, the gun not as before, the
  prompt gone, unread). Never for the other hand's use, nor for a hold that keeps the gun's own hold (ordinary handling).
- The use's own line says `a click near the gun, let go <ms> ms from its squeeze (nothing of the gun's taken | the gun's pistol grip it took let
  go again | the gun's front it took let go again | the gun's seated magazine or lever it took let go again, the gun as it was)`.
- The targets line tells the rule (and, with the M224 carried, "either hand's click, the carrier's too").
- `Use grips:`: a line whenever either grip comes to a state that doesn't answer yet (0.25 s apart at most) and every second while one stays so,
  16 a prompt (was every 0.5 s, 4 a prompt: most of his door clicks went unsaid), 1000 a run; the new states: a click near the gun waiting for its
  let-go, one that came to nothing (with why), and a squeeze held from before that's the body's.

## 10. The checks

`at4test` t21 (72 Hz, `usepoint::Update` frame by frame):
- t21a door 1 replayed: the left's click asked at its let-go (`kNear`, a tick, no Out before, `GripOf` a click near the gun); free and moving by the
  belly asked `kLetGo`; the front click a click near the gun at `kFrontWait`, asked at its let-go, held on dropped; the 0.19 s click asked.
- t21b door 2 replayed: the right's click asked; its regrip click asked 3 frames after its let-go ("the gun's pistol grip it took let go again"),
  given back only after 11 frames: dropped; the left's click by the belly asked `kLetGo` (given up before).
- t21c the mortar replayed: the carrier's click asked, the left's moving click by the belly asked, the left's squeeze held from before never
  (`GripOf` "the body's").
- t21d a hold by the gun is the gun's: a regrip held 2 s, the handguard 1 s, a squeeze nothing takes 1 s: no Out at all, dropped at 0.458 s, the
  let-go nothing; 32 frames down asked, 33 never.
- t21e-g a belly magazine carried to the well, a module's take (a magazine pulled free, the lever drawn to chamber, the handle, a shell, the
  M320's barrel and round, the aerial), a one-frame squeeze whose magazine shows after, a shoulder's draw (carried, or from 6 cm off), the
  grenade, the knife: never.
- t21h a fist held by the gun walking past: never; a fresh click there: asked. t21i the gift prompt: nothing. t21j no prompt: no tap, as before.
- t21k one use for both hands; t21l the undo (the gun dropped, kept by the grasp, squeezed again first); t21m the trigger pulled; t21n carried
  (9 cm never, 7 cm asked, 9 cm on the let-go's frame never); t21o the prompt's gaps (owed and asked as it's back; gone past `kGapMost`; another
  prompt); t21p a moment's failure (asked again 36 frames on, twice); t21q `GripOf` and every word; t21r the front click's fallbacks; t21s
  `hands.cpp`'s lines word for word, and `handmag.cpp`'s `kLeverToCharge` as `usepoint.h`'s.
- The review of the first build: t21t the grenade launcher's grip no `Hand::front` (no prompt: its re-grip and a move to it from the handguard
  never tap, the handguard's re-grip taps as before; a prompt: the move, or its re-grip, held on dropped, never asked; let go as a click, asked);
  t21u a held gun's own part (`PartStep` frame by frame as `hands.cpp` feeds it: the seated magazine taken and let go in place asked, its hold
  `kPart`; pulled free never; the lever drawn 0 or 3 cm of 7 asked, drawn to chamber never; the lid never; held never; `PartStep`'s own edges);
  t21v a place of the hands' after a click's let-go (the front click let go there never, by the gun alone asked; the undo there dropped, not
  there asked).
- Changed rows: t15 (the quoted `yieldWanted`), t17g (the words to `kBodyHeld`), t18f (the `otherGrip`, `otherFront` and `front` lines, the
  `front` line as main's), t19c (the front click not taken again is a click near the gun at 30, dropped held at 55; let go before its hold, asked
  as a click near the gun). Every other row of t14-t20 runs unchanged (they set no `nearGun`; the body rule changes only fresh squeezes that moved
  by the body under 8 cm), and so do qtetest, holstertest, inputrulestest and pickruntest.
- `m224carrytest` c4b: the carry's clicks (the carrier's, the left's by the belly) and the squeeze held from before, through `usepoint.h`, and
  `hands.cpp`'s gear-hand lines word for word.

## 11. What this run would have done

- Door 1: open at about 06:11:21.81 (the left's 21.513 click, let go at 21.805), not 38.68.
- Door 2: open at about 06:13:46.12 (the right's 45.856 click, 0.26 s), not 48.69.
- The M224: set up at about 06:18:27.2 (the right's 26.942 click), not 29.92.

## 12. Choices made in the build (beyond the design)

- `GripOf`: a squeeze by the gun alone (`nearGun`) says the prompt's own reason first (not showing, the other hand's use, a prompt that gives a gun,
  a cutscene, held from before) instead of "something else's", since a click there is the prompt's; `Use grips:` gives the yield's words with
  "held from before" too (the near-gun words `aks74u-attachments.md` reads stay in the line).
- The train pistol's left counts as the gun's front while its hold blends off (`g_pistolBlend`, 5 frames), so a click there isn't "took something".
- `g_gearCarrierWas` (GearCarryStep's last carrier) moved next to `UseGearHand`, in the same unnamed namespace; the field is `nearClick`, not
  `near` (a macro of `windows.h`).
- A squeeze turned a click near the gun is no longer spent, claimed or busy from that very frame.
- A held gun's own part (`GunHold::kPart`) is watched from handmag's `Result` after the frame's busy flags (`g_usePartBy`, for the use's next
  frame, as `HandIn::busy` is), only with nothing else in that hand (the pouch's magazine, the pistol's, a 40 mm round, a shell, a grenade; the
  left's rocket, case or aerial) and neither the M416's charging handle, the lining nor a quick-time squeeze in it. The lever counts while the
  farthest it has been drawn since its take is under `kLeverToCharge` (0.5) of its travel, `handmag.cpp`'s own bound for a round chambered as
  it's let go; once past, never again for that take. The M416's charging handle (`reload.cpp`) stays a take (`kTook`): out of this lane.

## 13. In the headset

1. At any door with the rifle in the right by its pistol grip: click the left grip by the rifle's handguard without holding it (a quick squeeze,
   let go): the door opens as you let go. `Use: ... a click near the gun, let go N ms from its squeeze (...)`.
2. The rifle in the left by its handguard alone: click the right grip by the gun, or on its pistol grip (the regrip, let go at once): the door
   opens as the gun goes back to the left's handguard (about 50 ms after the let-go).
3. Hold the handguard or the pistol grip (half a second or more): no door, the gun's as ever (`Use grips: ... squeezed by the gun, no click`).
4. A reload at a door (the magazine from the belly to the well), a draw from a shoulder, a grenade, the knife: no door.
5. A gun with no magazine button (an AK, the SVD) or a lever: click the free hand on its magazine or its lever and let go at once: the door opens
   (`... the gun's seated magazine or lever it took let go again, the gun as it was`). Pull the magazine out, or draw the lever all the way: no
   door.
6. Guillotine's start: at the wall, a click of the right hand (carrying the mortar) or of the left sets it up.
