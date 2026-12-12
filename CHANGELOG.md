# Changelog

Every upload to GitHub gets an entry here: what changed since the last one, and the stage the
project is at. Stages: pre-alpha, alpha, beta, release. A change of stage is also marked as a
GitHub release.

## 2026-12-12: BF3 VR 0.1.24-prealpha, the Javelin in your own hands (stage: pre-alpha, experimental)

**Operation Guillotine's Javelin is now held in your own hands, with a sight you can look through.** Before 0.1.24 the plaza's
Javelin was the game's own, which locks only when zoomed in, so the plaza's tank fight was very hard in VR.

- Take it off the ground with the grip, like any gun.
- Raise its sight (the CLU, the box with the eyepiece) to your eye. You see the world magnified a little (1.43x, as the game's own
  Javelin view), with a cross in the middle and the four corners of the lock box around it.
- Hold the cross on a tank. You hear the tracking tone, then after about 2.5 s the steady locked tone. Fire, and the missile climbs
  and comes down on the tank. It only fires once it's locked.
- It works with free hands like any gun: either hand, let go of it, take it up again, put it on the left shoulder.
- Tried in the headset in the plaza: picked up, aimed through the sight, locked, fired, and it hit the T-90. The sight's picture
  costs under a millisecond a frame, and the game held 72 frames a second.
- Not tried in the headset yet: the plaza's second and third tanks, and holding it in the left hand.

**If you'd rather not:** each of these goes on a line of its own in `build\weapon.txt`.

- `cluscope 0`: the sight without its own picture, and the aim along the tube instead.
- `javelinbyhand 0`: the game's own Javelin, as before 0.1.24.

## 2026-12-11: BF3 VR 0.1.23-prealpha, the mod repaired after EA's Battlefield 3 update (stage: pre-alpha, experimental)

**EA's update of Battlefield 3 on December 10, 2026 broke the mod, and 0.1.23 repairs it.** If your Battlefield 3 has updated since
December 10 (Steam updates it by itself), 0.1.22 and every version before it no longer work with it: the game starts and the headset
connects, but the mod can't find the level, so there's no VR view and no gun in your hands. Download 0.1.23, unzip it into a new
folder and start from there.

**What happened**

- The update (Steam build 27127625) rebuilt the game's program, `bf3.exe`. It's still version 1.6.0.0 and the same game, and none of
  its data layouts changed, but almost all of its code moved to new places.
- The mod finds the game's camera, soldier, guns, controls and scripted scenes at fixed places in that code, so after the update it
  found none of them.

**What 0.1.23 does**

- Every place the mod uses in the game, 1,132 of them, was found again in the updated game, and each one was then checked a second
  time on its own, against both versions of the game. None was missing.
- The mod tells the two versions of `bf3.exe` apart as it starts and uses the right places for each, so 0.1.23 works on the updated
  game and on the game as it was before the update. `build\launch.log` and "BF3 VR report.txt" say which one it found.
- If the game is updated again to a version the mod doesn't know, the mod switches off everything that reads the game and says so in
  its log and report ("bf3.exe build not known"): the game can't crash because of it, and the headset still starts. A new release of
  the mod will then be needed.
- Tried on the updated game in Operation Guillotine: the level, the guns in your slots, your stance, both eyes drawn at 72 frames a
  second, and the mod's own in-game self-test (the game aiming where the gun points, the view staying still while the gun turns,
  turning with the stick, the HUD in both eyes, the gun let go of and taken up again): all passed, as they did before the update.
- The README and the release page now link the project's Ko-fi page, for anyone who'd like to support the work on the mod.

**Also changed**

- **The magazine held by its base is off again for everyone** (it was on by default in 0.1.22). It needs more work and comes back
  in the polishing stage. Magazines are held by their middle, as before 0.1.22; `magbase 1` on a line of its own in
  `build\weapon.txt` still turns it on, for anyone who'd like to try it as it is.

## 2026-12-10: BF3 VR 0.1.22-prealpha, a fresh magazine standing on your palm by its base (stage: pre-alpha, experimental)

The first download since 0.1.21, with one change: the magazine held by its base, off in 0.1.21 unless you turned it on, is now on for
everyone. The owner tried it in the headset on the M4A1 in Operation Guillotine on 2026-12-10 and asked for it in this download. Only the
M4A1 has been tried in the game; on the other guns the grip is fitted and checked outside the game. If something's off, double-click
`Make a report.bat` and send the report.

Everything else is as in 0.1.21: Semper Fidelis, Operation Swordbreaker, Uprising and Rock and a Hard Place play from start to end in VR,
Operation Guillotine has been played in VR up to its Javelin fight, and Comrades isn't playable in VR yet.

**New**

- **A magazine held by its base, for everyone.** On the AK-74M, AEK-971, AN-94, RPK-74M, AKS-74u, G3A3, KH2002, M16A4, M4A1, UMP-45,
  Mk11 and Saiga 12K (and Comrades' AS Val, with `asval 1`) the magazine stands on your palm by its floor plate, your thumb up one side
  and your fingers round its lower part, its front forward, in either hand. A fresh one from your belly is always held this way; push it
  home from there (near the empty well it flies in as before). The seated one, taken out by hand (pulled off, or straight down out of the
  well on the guns with a magazine button), is taken by its base when your hand comes up under it palm up from behind (your forearm back
  along the gun, or from the hand's own side), and by its middle from the side as before; with your forearm from the muzzle's side it's
  never taken by its base. Out of the gun it eases from where it was into your hand over three frames. In 0.1.21 it was off unless
  `magbase 1`, and tried in the headset it held the magazine wrong; since then each gun's grip was made again as the owner holds a
  magazine and fitted on that gun's own magazine, with no finger through another. `magbase 0` on a line of its own in
  `build\weapon.txt` brings back the old way, the magazine held by its middle. The M416, the SCAR-H, the street guns, the belt boxes,
  the pistols, the shotgun shells and the launchers hold theirs as before.

**Known**

- Only the M4A1's grip has been seen in the headset. If a magazine sits wrong in your hand on another gun, `magbase 0` on a line of its
  own in `build\weapon.txt` brings back the old grip; please send a report too.

## 2026-12-09: BF3 VR 0.1.21-prealpha, a click by your gun opens the door, the knife at your left rib cage, your left glove like your right, Operation Guillotine up to its Javelin fight (stage: pre-alpha, experimental)

The first download since 0.1.20. Asked for after the owner's runs on the Steam Frame on 2026-12-09: Operation Guillotine up to its
Javelin fight, then the start of Comrades. The door click (four of Operation Guillotine's prompts, two of them right by the gun) and the new left
glove (an evening of Operation Guillotine) were tried in the headset before this upload; the knife's new place, the Javelin's picks and
the quick-time change were checked outside the game. If something's off, double-click `Make a report.bat` and send the report.

Semper Fidelis, Operation Swordbreaker, Uprising and Rock and a Hard Place play from start to end in VR. Operation Guillotine has been
played in VR up to its Javelin fight, where the held Javelin (`javelinbyhand 1`, below) locked on and hit, but not yet all the way
through. **Comrades isn't playable in VR yet:** Dima's AS Val and the guns you pick up in its streets are still being tried, so they're
off unless you turn them on (below), and without them they're the game's own, drawn flat at your view. Dima's own hands (0.1.19) were
tried in the headset there.

**New**

- **A click by your gun opens the door.** At every scripted prompt for **E** or **R** (a door, a breach, a wire, a climb, Operation
  Guillotine's mortar, on every level), a quick click of the grip of the hand that isn't on your gun's pistol grip uses it, wherever that
  hand is, right by your gun too. Your rifle in the right hand: click the left grip by its handguard. Your rifle in the left hand by its
  handguard: click the right grip, even on the pistol grip (the gun goes back to your left hand as it was, then the door opens, about a
  twentieth of a second after you let go). A click is a squeeze under half a second, the hand kept in place. Held half a second or more,
  a squeeze by your gun is your gun's as ever (a regrip, the handguard), and a reload's magazine, a draw from a shoulder, a grenade or the
  knife never open the door. A click that takes hold of your gun's magazine or lever and lets go again, nothing pulled out or loaded, opens
  it too; pulling the magazine out or drawing the lever far enough to load a round never does. The hand on your rifle's front, let go and
  squeezed again, opens it as you let go even if it doesn't take the front again (the front grip under an underbarrel launcher too). On
  Operation Guillotine's mortar a click of either hand sets it up, the right hand carrying the mortar too (a click never drops it).
  Tried in the headset: the mortar set up, a wall climbed, a breach and the prompt after it, each by a click, the climb and the breach
  right by the gun. With no prompt the mod sees (a vehicle's "press E"), nothing changed. `build\bf3vr.log` says more about a squeeze
  at a prompt that did nothing (its `Use grips:` lines).
- **The knife at your left rib cage, for everyone, in either hand.** With your gun on a shoulder, squeeze either grip at your left side,
  just under your chest, to draw the knife (your right hand reaches across your body); bring it back there and let go to put it away, and
  your gun is back, on its shoulder where you left it (in your hand, if the game put the knife there while you held the gun). With the
  knife in one hand, the other hand's squeeze there takes it over, and a squeeze at a gun's shoulder with either hand draws that gun (the
  knife goes back by itself). In your left hand you aim it with the left controller and the left trigger attacks with it. After a scene
  that puts the knife in your hand (Operation Guillotine's bathroom fight) it stays there until you put it back. It was at your left hip,
  off unless you turned it on; now it's on for everyone, and `knifehip 0` on a line of its own in `build\weapon.txt` takes it away. Not
  yet tried in the headset.
- **Your left glove like your right.** Since the first weeks the left glove was drawn widened, its fingers slimmed; now it's posed as the
  right one is, at the glove's own width with its fingers their whole width, and the holds of its fingers on magazines, handles and levers
  were fitted again for it, so they don't sink into what they hold. Worn in the headset through an evening of Operation Guillotine.
  `leftlikeright 0` on a line of its own in `build\weapon.txt` brings back the old left glove.
- **The log tells Operation Guillotine's Javelin:** its lock given, withheld (with why) and given again, each press of the trigger with a
  round in it, each launch, and each weapon pick, naming the gun and why. A test word, `javelinlockwatch 1`, logs the game's own lock
  data while it locks, to measure it (log lines only).
- **`START HERE.txt` names one thing worth trying:** Operation Swordbreaker's van knock-back (stand beside the van, facing it, when the
  RPG hits it).

**Fixed**

- **The launcher pick brings the launcher you carry; with none, your second gun.** On Operation Guillotine's plaza (the M4A1, the 870 and
  the Javelin) the launcher pick (the D-pad, the trackpad, Y held) raised the 870, and nothing brought the Javelin back. Now it raises the
  Javelin, and the rifle's pick pressed twice quickly (within half a second) with the M4A1 in your hand brings the 870; pressed again a
  second later it keeps the M4A1, and with the M4A1 put away on your shoulder it draws it there into your hand. Holding Y goes round the
  three on the plaza: the M4A1, the Javelin, the 870 (on the Quest holding Y is the only switch, so it reaches the 870 too). Every other
  mission picks as before. A pick refused while your gun is on the ground names that gun (it said "the rifle" whatever it was). Checked
  outside the game.
- **A fist fight the game leaves running no longer holds your buttons.** Comrades' corridor fight, Uprising's rat and Kaffarov's ending
  leave their quick-time keys live after the fight; after 10 s of play with only those left, B's pause menu, the right A as the magazine
  button and a free hand's click with no prompt work again, until a prompt, a key the game waits for or a scripted moment. Every
  quick-time event is answered as before. Checked outside the game.

**Being tried (off unless you add its line to `build\weapon.txt`)**

- `magbase 1`: **a fresh magazine held by its base.** On the AK-74M, AEK-971, AN-94, RPK-74M, AKS-74u, G3A3, KH2002, M16A4, M4A1,
  UMP-45, Mk11 and Saiga 12K the magazine from your belly sits in your fist by its base, its floor plate in your palm, the thumb up one
  side and the fingers up the other; the seated one, taken out by hand, is held by its base when your hand closes on its bottom (not on
  the KH2002, the Mk11 and the Saiga 12K, whose old grip is round the bottom already). Tried in the headset on 2026-12-09 (the M4A1,
  Comrades' AS Val): it held the magazine wrong, so it's being fitted again. Without the line, magazines are held by their middle, as in
  0.1.20.
- `asval 1`: **Comrades' AS Val in Dima's hands**, his starting gun, with its magazine and its bolt handle by hand, the AK family's way.
  Tried briefly in the headset on 2026-12-09: its magazine was held wrong, not fixed yet.
- `f2000 1`, `sg553 1`, `mp7 1`, `g36c 1`, `p90 1`: **Comrades' street guns in your hands:** the F2000 and the MP7 the PLR carry from
  the parking deck on, the G36C, the SG 553 and the P90 the police and the GIGN drop in the street fight (the MP7, the F2000 and the SG
  553 come back in later missions too), each with its own hold and sights and its magazine and handle by hand (the MP7's reload stays the
  game's own for now). Built from recordings of the game; nobody has held them in the headset yet.
- `javelinbyhand 1`: **Operation Guillotine's Javelin in your own hands**, by its two handgrips, and its own body when it lies on the
  ground. Held and fired in the headset on 2026-12-09 (two rounds, locked along the tube); not ready for everyone yet.
- `javelinlock 1`: **the Javelin's lock with no zoom, along the tube.** Point the tube at a tank, your head toward it too, and hold it
  there 2.5 s before you fire. It's given only while the game aims along the Javelin in your hand: not while the tube points past the
  aim's limit beside your head, nor in scripted turns and cutscenes; a quarter of a second after, it's given again. With
  `javelinbyhand 1` it's on without its line. In the headset on 2026-12-09 the game's own tones told the lock: its tracking tone, then its locked tone.
- `scopeglare 1`: **the glares of lights kept off a magnified scope's lens**, where they showed at the wrong size and place for the
  magnification (outside the lens every glare is the game's own); `scopeglare 2` also gives the scope's own picture the game's lens
  flares, placed for its own view. Not yet tried in the headset.
- `streamsteady 2` (or `stream_steady=2` under `[stereo]` in `build\bf3vr.ini`): **the stream view smoothed** (the monitor, OBS and
  Discord): it follows your head's whole turn with its tilt kept, smoothed. The default is still the steadied view, the horizon kept
  level. Not yet tried with a stream.
- In `build\grenades.txt`, the test of **grenades by hand** (`grenades 1`, DanInDev's method): **the pin pulled with your teeth** is on
  now: hold the grenade at your mouth a moment, then pull it away (the other hand's trigger at the ring still works). `teeth 0` on a line
  of its own in that file turns it off. The grenade isn't drawn in your hand yet: that waits for its hold to be measured in the game.

**Known**

- The frame drop in the first tank fight on Operation Guillotine's plaza isn't the Javelin's lock (it began 16 s after the lock was given
  and outlasted it; the mod's own drawing stayed flat): most likely the scene itself.

## 2026-12-04: the README lists the missions that play from start to end in VR (no new download: 0.1.20 is the latest)

Semper Fidelis, Operation Swordbreaker, Uprising and Rock and a Hard Place play from start to end in VR (played through in the
headset); Operation Guillotine has been played in VR, but not yet all the way through, and The Great Destroyer, which goes on from
Semper Fidelis, only as far as the train. The README says so at its top, in its pre-alpha notes and in its
mission-by-mission table, which also tells of Operation Swordbreaker's walk after the APC ride (the game itself holds your guns there
for a while). The launcher no longer calls VDXR experimental (it says tested on a Quest Pro and a Quest 3), and the 0.1.20 zip on
the Releases page was rebuilt with these texts in its `START HERE.txt` and launcher. No code changed.

## 2026-12-04: BF3 VR 0.1.20-prealpha, VDXR tested and its exit crash fixed, the right A as the magazine button, the AT4 where you aim (stage: pre-alpha, experimental)

Fixes asked for after playing Operation Swordbreaker and Uprising on Virtual Desktop's VDXR, on a Meta Quest Pro and then a Meta
Quest 3, and a player's report. The VDXR exit, the right A, a gun's first draw (the M4A1 and the Mk11) and the AT4's rocket (a hit
from the hotel roof) were tried in the headset before this upload; the walk after a scene was checked outside the game, and the aim
after a cutscene hasn't worked in the headset yet. If something's off, double-click `Make a report.bat` and send the report.

**New**

- **Virtual Desktop's VDXR is tested, and it works.** The owner played Operation Swordbreaker and Uprising with
  `Start BF3 VR (VDXR).bat` through Virtual Desktop, first on a Meta Quest Pro, then on a Meta Quest 3: every launch step OK, and no
  crash while playing. The only crash was as the game closed: fixed below. Set the headset to 72 Hz in Virtual Desktop's settings (at
  90 Hz the game made about 70 pictures a second). `Start BF3 VR.bat` (SteamVR) plays as before.
- **The right A is the magazine button on the Quest and the Index, and no longer jumps on any controller.** With your gun in your right
  hand by its pistol grip, the right A does what the left hand's magazine button does (X on the Quest, A on the Index): tap to drop the
  magazine, hold for the game's own reload, or to pick something up at **HOLD [R]**. Otherwise (your right hand empty, the gun in your
  left hand, the knife, a launcher, a gun the mod doesn't know yet, a seat or a vehicle, or while the game shows a quick-time key) A
  does nothing, and on the Steam Frame and the other controllers it does nothing at all. The jump is the right stick's click alone, and
  in the game's menus that click works as Enter (it picks the row that's lit). `aeject 0` on a line of its own in `build\freehands.txt`
  makes A do nothing at all.
- **Your aim back at once after a cutscene, a first try:** after each scene the mod needed about 2 seconds to find the game's aim
  again, and steered it more loosely meanwhile. Now it keeps hold of it through the scene and tries to take it up again as the scene
  ends. In the headset it hasn't managed that yet: each time it gave up, and your aim came back the old way. `lookresume 0` on a line
  of its own in `build\weapon.txt` turns it off.
- **The player report** (`Make a report.bat`) names Virtual Desktop's Streamer version and the version and date of its 32-bit library.

**Fixed**

- **No crash when the game closes on VDXR.** Closing the game on Virtual Desktop's VDXR crashed inside Virtual Desktop's own 32-bit
  library (`VirtualDesktop.LibOVRRT32_1.dll`) as it cleaned up (once on our PC, and most likely in a player's report too). Now, when you close the game on VDXR, the mod ends it at once, before
  that clean-up (tried in the headset: the game closed in 0.6 s, no crash). The crashes players reported in that library before were
  most likely this one. If the game still crashes during play on VDXR, double-click `Make a report.bat` right away, send the report,
  and play with `Start BF3 VR.bat` (SteamVR) meanwhile. SteamVR's exit is as before. `vdxr_quick_exit=0` under `[general]` in
  `build\bf3vr.ini` turns it off.
- **The AT4's rocket flies where the tube points** (Operation Swordbreaker's hotel roof). As the game lets you fire, its scripted raise
  swung the game's own aim up to 17 degrees off the tube in your hands for a second or two, and the rocket flew along that aim (the
  owner missed twice). Now it flies along the tube's sights as your hands hold them, and the mod keeps your aim through the raise.
  Tried in the headset: the raise still swung the game's aim, the rocket flew where the tube pointed, and it hit. `at4line 0` on a
  line of its own in `build\weapon.txt` sends it along the game's aim again.
- **A gun's first draw after the game starts:** the first time you drew each gun after starting the game (the owner's Mk11 from the
  left shoulder in Operation Swordbreaker), your right glove waited as a fist, then jumped onto the gun, and both gloves rode the game's
  raise for about 2 seconds. Now your hands stay your own until the game's hands are on its grips, then ease on, as on every later
  draw. Tried in the headset: your gloves were on the M4A1 about a tenth of a second after the game's hands reached it, and on the
  Mk11 about four tenths (it was almost 4 seconds before).
- **Walking after a scene goes where you look:** after some scenes, while the mod was still finding the game's aim again, the left
  stick walked sideways, about 90 degrees off where you looked (a player, after Semper Fidelis's climb-out, for almost two minutes).
  Now it walks where you look; scenes, scripted moments and seats walk as before. `build\bf3vr.log` says why when finding the aim
  takes long.

**Known**

- **Operation Swordbreaker, the walk right after the APC ride:** the game itself holds your guns there (no switching, firing or
  grenades) until you follow your squad a little way down the street, so the Mk11 doesn't come off your left shoulder until then.
  After that it does, as always. The mod leaves this as the game has it.

## 2026-12-03: BF3 VR 0.1.19-prealpha, the van knock-back for everyone, your own hands as Dima (stage: pre-alpha, experimental)

Two more from the same night as 0.1.18. The van knock-back was tried in the headset (it threw the owner back from beside the van);
Dima's hands were checked outside the game only. If something's off, double-click `Make a report.bat` and send the report.

**New**

- **Operation Swordbreaker's van knock-back, on by default:** in the parking lot, when the RPG hits the van and you're within about
  2.5 m of the van or the car beside it, facing it, the game's own blast throws you back (never into the van), as the game does when
  you stand in its own spot behind the van. The two cars now sit where the game really draws them (they were 3.85 m off in the
  level's data, measured in the game). `vanknock 0` on a line of its own in `build\weapon.txt` turns it off.
- **Your own hands as Dima, on by default** (Comrades, and Kaffarov's start): the mod knew only the Marines' gloves, so when you play
  Dima the game's flat arms were stuck to your view. Now his hands, wrists and sleeves follow your controllers like the Marines' do,
  with his guns in your hands. Not yet tried in the game: if his hands look wrong, `dimaarms 0` gives the game's own arms back, and
  please send a report. His AS Val is still the game's own for now.

## 2026-12-03: BF3 VR 0.1.18-prealpha, VR that starts on more PCs, your arms back the moment a scene ends, Guillotine's mortar in your hands (stage: pre-alpha, experimental)

The first download since 0.1.16, so it has everything in 0.1.17 below too. The mortar carry and the SCAR-H and the 870 in your hands
were tried in the headset before this upload; the rest was checked outside the game. If something's
off, double-click `Make a report.bat` and send the report.

**New**

- **VR starts on more PCs, by itself.** Some programs (overlays, performance tools, ReShade) install OpenXR add-ons that every VR game
  loads. Battlefield 3 is a 32-bit game, and an add-on it can't load (a 64-bit one, or a broken one) stopped VR from starting at all:
  you saw both eyes side by side on your monitor instead. The mod now checks every add-on before VR starts and leaves out of the game
  any it can't load (only inside Battlefield 3: your PC and your other games keep it), tries once more with all of them out if VR still
  won't start, and the launch report names the add-on. Virtual Desktop's own runtime (`Start BF3 VR (VDXR).bat`) switches to SteamVR
  by itself if it can't start.
- **One picture on your monitor until the headset connects,** never both eyes side by side, and a line in the launch report saying the
  headset isn't connected yet.
- **Your arms back the moment a scripted moment ends** (scenes, climbs, doors, the defuse, the breach, fights, getting in and out of a
  seat): no more half a second of the game's arms raising your gun before your own hands come back. `scenesnap 0` on a line of its own
  in `build\weapon.txt` brings back the old hand-over.
- **Operation Guillotine's mortar in your hands:** at the start you carry the M224 in your right hand, as the game's own hand holds it;
  squeeze the left grip by its tube to hold it with both hands; at the wall the grip still sets it up. `gearcarry 0` hides it again.
- **The SCAR-H in your hands, on by default** (Operation Guillotine), with its ACOG, its magazine and its left-side charging handle by
  hand: X drops the magazine, take a fresh one from your belly; when it ran dry the bolt stays back: slap the release or pull the handle.
  The fingers on the magazine and the handle are still being fitted. `scarh 0` gives the game's own SCAR-H back.
- **The 870 in your hands, on by default** (Uprising's Parking Lot, Operation Guillotine): pull the fore-end back and push it home after
  each shot. It only moves when you mean it (a pull of 3 cm, 4.5 cm on the locked action), never from turning or walking, and your aim
  has no drag. Its shells go in by the game's own reload for now. `pumpbyhand 0` gives the game's own 870 back.
- **The player report** (`Make a report.bat`) now lists the VR runtimes and add-ons a 32-bit game sees and Virtual Desktop's own log,
  so a problem like this shows at once.

**Fixed**

- **The mod's reload sounds now play for everyone.** They stayed silent when the mod's folder was inside the game's folder, or in a
  folder Windows won't let a normal user write to. Now they're made in the mod's own folder, or, if that can't be written, in your own
  user folder (`%LOCALAPPDATA%\BF3 VR\sounds`), and the launch report says if anything stops them.

**Being tried (off unless you add its line to `build\weapon.txt`)**

- `vanknock 1`: Operation Swordbreaker's parking lot. When the RPG hits the van and you're within about 2.5 m of the van or the car
  beside it, facing it, the game's own blast throws you back (never into the van).

**Known**

- In Operation Guillotine, the 870's laser dot shows 30 to 50 cm above the gun in your hands.

**What's next**

- Operation Guillotine's other guns (the M98B, the M320, the Javelin) and the SCAR-H's fingers.
- Comrades with your own hands as Dima.

## 2026-12-03: BF3 VR 0.1.17-prealpha, the knife in your hand, the .50 gunner's arms in 3D, the game's menu on B (stage: pre-alpha, experimental)

Fixes asked for after playing Uprising in the headset. The knife's place in your hand and both .50 gunner seats (Uprising's Humvee,
Operation Swordbreaker's truck) were tried in the headset before this upload; the rest was checked outside the game: if something's off,
double-click `Make a report.bat` and send the report. Much more is in, off until you switch it on: see **Being tried** below.

**New**

- **The knife in your hand, on by default.** With the knife up and no gun in your hands (Uprising's start, before the stab gives you a
  gun), the knife sits in your right hand at the controller and goes wherever your hand goes, the fingers closed firmly round its handle,
  instead of the game's arm holding it in front of your face and turning with your head. Your other hand is your own too: the wrists bend
  and twist, the arms follow, and the fingers close with the trigger, the grip and your thumb. The trigger is still the game's own slash,
  where your right hand points, and the knife stays put in your fist through it. While the headset can't see the knife's hand you get
  both your own hands, without the knife, until it can; a hand it can't see is hidden. `knifehand 0` on a line of its own in
  `build\weapon.txt` gives you your own empty hands with the knife not drawn; `emptyhands 0` as well brings back the game's arm.
- **The .50 gunner's arms in 3D, on by default** (Uprising's Humvee, and Operation Swordbreaker's truck at the mission's end): the game
  draws the gunner's hands from one place for both eyes, so they looked flat and far off, floating away from the grips. Now each eye sees
  them from where it is, on the grips. The gun still turns and fires by the game's own controls. `seatarms 0` on a line of its own in
  `build\weapon.txt` brings back the game's flat arms.
- **The game's menu on B, on by default:** hold **B** (right hand) for 1.5 seconds for the game's own menu (RETURN TO GAME, LOAD LAST
  CHECKPOINT, RESTART MISSION, OPTIONS, EXIT TO MENU, QUIT); hold it again to close it. Pick a row with the mouse, or the arrow keys and
  Enter (the right trigger still clicks wherever the game's mouse pointer is). Not during a quick-time event, a prompt or a cutscene, nor
  while you're crouched for real (stand up, or crouch with the stick). The Steam button isn't it: that opens SteamVR's own menu, and the
  game loses your controllers while it's open. Windows Mixed Reality's and the Vive's controllers have no B: press Escape. `pausebutton 0`
  turns it off.
- **The knife's stab by the grips too:** where the game wants a stab with the knife up (Uprising's guard behind the bazaar's door, the
  prompt that gives you your first gun; Night Shift's stairs guard), pull the trigger as before, or squeeze either grip (one you're
  already holding counts, a moment after the prompt appears). The prompt lasts only a few seconds; one stab a squeeze. With a gun in your
  hands the grips never press the game's fire. `knifeprompt 0` leaves it to the trigger.

**Fixed**

- **Your left hand stays yours on your gun** when the game moves the gun by itself (a gun fired dry, the raise after a cutscene): it
  used to jump to the game's own left hand, 26 cm in one frame on the KH2002. The game's left hand comes back only while your left
  controller isn't tracked, and the gun's own parts (the magazine, the SMAW's rocket) still move as the game moves them. `gameleft 1`
  brings back the old way.
- **After SteamVR's menu** your aim and your hands are back the moment your controllers are (they could stay gone up to 8 seconds after
  it closed), and the view no longer swings round by itself (38 to 166 degrees in one frame).
- **The Kobra red dot's reticle is the game's own size** on every gun that has one (measured in the game: it was drawn 20 % too large).
  `kobrafov 15` brings back the old size.
- **The G3A3's optics** (Uprising): with the RX01 red dot on it your rounds go through the middle of its glass (its body hides the iron
  sights), and the RX01 and the rail under the G3A3's optics stay on the gun when you drop or throw it.
- **The launch report** no longer says the game's picture stays black when a mission's opening film gives way to its dark first scene:
  it takes 20 seconds of black in a row now, and a film doesn't count.

**Changed**

- **No hit markers:** the X the game flashes round the middle of your view when your rounds hit (on foot and in a vehicle's seat) is left
  out, as the crosshair already was: in a headset it sits in the middle of your view, not where your gun points. `hitmarkers 1` keeps it.
- **In the .50's seat** (the Humvee's, the truck's): the view no longer hops every couple of seconds (3.5 to 5.3 cm at a time), turning the
  gun no longer stalls for up to a second, and the right stick's crouch and prone press nothing there (they pressed the vehicle's own
  keys). `seatfix 0` brings back the old seat.

**Being tried (off unless you add its line to `build\weapon.txt`)**

Each on a line of its own; take the line out to switch it off again. Most haven't been played in the headset yet; the mortar carry, the SCAR-H and the 870 were tried on the night of this upload and are being finished.

- `knifehip 1`: the knife at your left hip: with your gun on a shoulder and both hands empty, squeeze either hand's grip there to draw it,
  and let go of it there to put it back.
- `knifeswing 2`: with the knife up, a quick stab or slash (2.0 m/s: about 8 cm in a tenth of a second) presses the game's own knife
  attack once, and stabs at the stab prompts (`knifeswing 1`: the prompts only; `knifeswing 2 2.4` sets the speed).
- `knifestrike 1`: a fast swing whose blade meets an enemy or a wall in front of you (within 30 degrees of where you look) lands right
  there: his hit, or the game's own spark and sound on the wall, 0.3 s later; from behind an unaware enemy the game may play its own
  takedown (`knifestrike soldiers` leaves walls alone).
- `slotkeys 1`: tap **B** (right hand) for the knife, and again for your gun back (holding B for the claymore does nothing yet).
- `grenades 1` in a new file, `build\grenades.txt`: **grenades by hand, after DanInDev's method** (used with his permission). Squeeze an
  empty hand's grip at your left chest to take one (your gun stays in the other hand), bring it to your other hand and pull that hand's
  trigger to hook the ring, pull your hands 5 cm apart for the pin, then throw (1.8 m/s or faster as you let go) and the game throws its
  own grenade; let go with the pin in and it goes back to your chest. It flies where your gun points; `steer 1` on another line of that
  file sends it where your hand threw it, and `teeth 1` adds DanInDev's one-handed pin (hold it at your mouth, then pull it away).
- `mountgun 1`: Uprising's Humvee .50 turned by both hands: squeeze your grips and carry the gun round with your hands; either trigger
  fires while its own grip is squeezed, and the right stick turns you and the gun at 90 degrees a second (`mountturn 60` for another
  speed, 20 to 270). Not on the truck yet.
- `seatfold 1`: in a .50's seat, your soldier's chest kept out of each eye's sight, as the game keeps it out of its own camera's, so no
  sleeve stretches into a spike with the gun pushed all the way down.
- `emptygear 1`: your own hands while you carry the mortar at Operation Guillotine's start, the mortar not drawn (without it the game's
  arms carry it, flat and stuck to your view).
- `scarh 1`: Operation Guillotine's SCAR-H in your hands, on the game's own grip, with its ACOG; its reload stays the game's own for now
  (hold X).
- `pumpbyhand 1`: the 870 pump shotgun (a drop in Uprising's Parking Lot, Operation Guillotine's kit) in your hands: after each shot pull
  its fore-end back and push it home with your other hand (no shot till you do); its shells still go in by the game's reload (hold X).
- `filmscreen 1`: each mission's film on a screen in the room, 3 m ahead of where you faced as it began and 3.4 m across, the same picture
  in both eyes (without it each eye gets half the film); `filmscreen 1 4 5` sets the metres away and across.
- `firsthold 1`: no frozen moment the first time a gun comes into your hands (Uprising's AKS-74u after the stab stopped the picture for
  0.37 s).
- `qtegrips 1`: in a quick-time event the grips press only that event's own key: a grip you're already squeezing pushes Uprising's van,
  and a squeeze never fires your gun with it.
- `kobraline 1`: the AKS-74u's Kobra aims where the game's own zoom looks through it (without it, its rounds land about 23 cm higher
  against the reticle at 50 m than in the game).
- `rx01lens 1`: the G3A3's RX01 red dot gets its dot (the game draws it only zoomed, which VR never does: without the line its glass shows
  just a thin ring).
- `suppressor 1`: a fitted suppressor (the AKS-74u's) moves the flash, the smoke and where the bullets start to its front, and a dropped
  suppressed gun rolls onto its side instead of resting balanced on its sight.

**Known**

- **Operation Swordbreaker, after the cellar fist fight: don't load the last checkpoint.** The game's own bug (also without the mod) locks
  the street door after that reload. Walk straight out after the fight.
- **The .50s** still turn and fire by the game's own controls (both hands on the Humvee's: `mountgun 1` above). With the gun pushed all
  the way down and your head turned, a sleeve can stretch into a spike in front of you (`seatfold 1` above); on the truck your left glove
  can sit a few centimetres off its grip.
- **Uprising's van push** (the Parking Lot): a grip you were already squeezing when it begins does nothing there; let go and squeeze again.
- **No control raises the knife** unless you add `knifehip 1` or `slotkeys 1` (above); it's in your hand whenever the game raises it.
- **Operation Guillotine:** its kit's SCAR-H and 870 stay in the game's own hands unless you add their words above, and the plaza's Javelin
  locks only while zoomed. If the mission stops after the canal (no enemy comes, your squad waits), look away from the
  machine-gun nest and wait: its next gunner can take up to 10 minutes, as the mod keeps bodies that long (`corpse_seconds=600` under
  `[world]` in `build\bf3vr.ini`; `0` there, set with the game closed, is the game's own 15 seconds). The most likely cause found, not yet
  proven in the game.

**What's next**

- Operation Guillotine's guns tried in the game and switched on (the SCAR-H, the 870, the M98B, the M320, the Javelin), and your own
  hands with its mortar.
- The knife's swings and grenades by hand tried in the headset.
- The .50s turned with both hands.
- Operation Swordbreaker's van knock-back from anywhere around the van.

## 2026-11-30: BF3 VR 0.1.16-prealpha, faster bullets, the grip as the interact button, an instant stick (stage: pre-alpha, experimental)

Fixes asked for after playing Operation Swordbreaker in the headset, and a player's request. Checked outside the game, not yet played in the
headset: if something's off, double-click `Make a report.bat` and send the report.

**New**

- **Faster bullets, on by default:** every gun's bullets fly 1.5 times as fast as the game has them, never past that gun's real round's
  muzzle speed: the M416 600 m/s to 880, the M4A1 580 to 870, the AK-74M 600 to 900, the M249 620 to 915, the SVD 530 to 795, the
  shotguns' buckshot 300 to 400. Less lead on a running enemy, about half the drop. Guns the game already fires at their real speed (the
  M9, the Glock 18, the .44, the UMP-45, the AS Val) stay as they are. Enemies firing a gun you carry or have carried shoot as fast (it's
  the gun's own data). Rockets, grenades, the M320, mounted guns and vehicles are untouched. `bulletspeed 1` on a line of its own in
  `build\weapon.txt` is the game's own; `bulletspeed 2` (at most 3) takes the slower guns nearer their real speed. The log's "Bullets:"
  lines say each gun's.

**Fixed**

- **Boxes, magazines and guns no longer fall through Operation Swordbreaker's overpass.** The game's own ray test, which the mod
  uses to find the ground, can't see the overpass's road at all. Anything you let go of there landed for a moment, then fell
  through to the embankment 7 m below. Now, where you stand steady and the game's ray test finds no floor under you, the mod keeps
  the floor you're standing on, and anything let go of within 1 m of where you stood lands on it and stays there. Where the game
  does see your floor (roofs, streets, the train), nothing changes: a magazine dropped past a roof's edge or corner still falls to
  the street. Close to the overpass's railing, a box dropped just over the side may rest in the air beside it.

**Changed**

- **The right stick answers at once:** standing, its click jumps the moment you press it, as A does (it used to wait for you to let go);
  crouched or prone, a quick click stands you up as before. A flick down crouches the moment the stick goes down (keep holding and you go on
  down to prone, as soon as before; sprinting, holding it dives straight to prone as before); a flick up stands you up as it goes up. A click
  while you push the stick over (to turn, crouch or go prone) is never a jump. Holding the click recenters the view after **1 second** (was
  1.5). A press can't know yet that you'll hold it, so standing, the soldier hops once as you press it to recenter; crouched, prone or in a
  cutscene nothing else happens.
- **Cutscenes start in front of you:** a scripted scene (breaching a door, a ride, a cinematic) now begins where you're facing, however
  far round you've turned in your room since you last recentered, and play carries on from there after it. Look around in it as before.
  `scenefacing 0` on a line of its own in `build\weapon.txt` brings back the old way (the scene at the room's straight ahead).
- **Prompts by a click of the grip:** while the game shows a prompt for **E** or **R** (a door, a breach, the cellar's wire, the AT4 on
  the hotel roof), a click of the grip of a hand that holds nothing, wherever it is, does it (no holding it any more): the game uses it
  as you let go, or a tenth of a second into the squeeze while that hand is still and away from your gun, your shoulders and your belly
  (0.1.15 waited half a second). A squeeze on its way to your gun, a shoulder or a magazine at your belly stays theirs, so reloading or
  drawing at a door works as before (held half a second, it's the prompt's). A grip you were already squeezing counts once the prompt
  has been up a moment (walking past a door with a fist held doesn't open it). With your rifle in both hands, let go of its front and
  squeeze again: that hand holds the front again, then the prompt's used (the hand on the pistol grip never answers; a squeeze that
  takes the magazine or the charging handle instead uses nothing). A hand resting just by the belly with a gun in the other is a free
  hand now. A use the game didn't take for a moment is tried again only for that same prompt, never the next one.
- **Getting into a vehicle by grip:** the game's own "press E" prompts the mod can't see (the truck's .50 cal on Operation
  Swordbreaker) get a click of a free hand's grip too, or of the hand on your rifle's front (let go of it and squeeze again): it
  presses the game's use key once, as Y does, by the same times as a prompt's click. With nothing there it does nothing; never in a
  quick-time event (nor while a fist fight's moves are live), a fight, a cutscene, a vehicle's seat, or for a second after a prompt's
  use. `interact 0` on a line of its own in `build\pickups.txt` turns it off.

**Also**

- **Uprising's crouch prompt** ("hold Ctrl to crouch"): crouching with the stick (a flick down) answers it while the game asks for it.

**Known**

- **Operation Swordbreaker, after the cellar fist fight: don't load the last checkpoint.** The game's own bug (also without the mod)
  locks the street door after that reload. Walk straight out after the fight.
- **The truck's .50 cal** still uses the game's own controls once you're on it; holding it with both hands is next.

**What's next**

- Uprising's guns: the 870 pump shotgun, the G3A3's ACOG and red dot, the knife.
- The truck's .50 cal held with both hands, and the Swordbreaker door fix.

## 2026-11-26: BF3 VR 0.1.15-prealpha, every gun of Operation Swordbreaker in your hands, holsters you swing to, prompts by grip (stage: pre-alpha, experimental)

Played through Operation Swordbreaker in the headset before this upload: the AT4 picked up by grip and fired, the breach doors by grip, the
overpass M249 with its ACOG, the Mk11's moving lever, holsters by swinging. Much of the rest was checked outside the game: if something's
off, double-click `Make a report.bat` and send the report.

**New**

- **Every gun Operation Swordbreaker drops, in your hands with its own reload by hand.** New: the Saiga 12K (its magazine drawn in your
  hand, rocked off AK-style, the handle over or under) and the PKP (lift the cover, take the box off to the gun's right, a fresh box on,
  lay the belt, shut the cover, pull the handle). With the earlier ones (AK-74M, G3A3, RPK-74M, AEK-971, KH2002, AKS-74u, M16A4, the
  M249) every gun lying in the mission works the same way.
- **The overpass M249's ACOG sits on the gun** (it floated in the air before), with the scope's real magnified picture and its reticle,
  on the feed cover: lift the cover and it goes up with it.
- **Prompts by grip, no reaching:** while the game shows a prompt for **E** or **R** (a door, a breach, the AT4 on the hotel roof), hold
  the grip of a hand that holds nothing, wherever it is, and it's done, with a light tick on that hand. A squeeze you carry on to your
  gun, a magazine, the handguard, a shoulder or a gun on the ground is theirs, as before; the AT4 still needs both hands empty. Cutscenes
  don't stop it. `usereach 1` on a line of its own in `build\pickups.txt` brings back reaching for the prompt.
- **Hold a gun by any part and work it with the other hand.** Hold it by its barrel or handguard with either hand and pull the lever,
  lift the cover, change the box or the magazine with the other: no need to keep a hand on the pistol grip.
- **Holsters you don't have to aim for.** Swing the gun to your shoulder and let go: each shoulder takes a gun anywhere in a generous
  space around it, at any speed, and a quick grab there draws it again.
- **The AT4:** a rifle you drop before taking it stays on the floor where it fell while the AT4 is out (and after a death in that scene),
  and the thrown tube lies on the ground for 30 seconds.
- **Your own key bindings:** if you moved use, jump or reload in the game's settings, the mod presses your keys.
- **More controllers:** Windows Mixed Reality and the Reverb G2, the Vive wands (the trackpad clicked at its edges), Cosmos, Focus 3 and
  Pico 4 now have their own buttons.
- **Depth of field in both eyes:** each eye gets its own blur. `huddepth 2` on a line in `build\weapon.txt` puts the HUD two metres away
  instead of infinitely far (leave it out for the HUD as before).
- **A frame-rate guard for magnified scopes, off unless you switch it on:** with `scopegov 1` in `build\weapon.txt`, three seconds under
  60 frames a second with a scope's own picture up make the scope magnify your eye's own picture (softer) for a while.

**Fixed**

- **The aim after a death or a checkpoint load** is found within a second or two (it could take minutes, with your shots going where your
  head looked).
- **Letting go of a lever, cover or belt:** the fingers open smoothly from where they were (they jumped toward the magazine grip).
- **A gun held only by its front and let go next to the other shoulder** goes to its own shoulder (it could fall).
- **A rifle dropped right next to the AT4** no longer takes your squeeze instead of the AT4.
- **Missions that swap your guns** (Guillotine, Uprising, Kaffarov, The Great Destroyer) no longer leave a ghost gun on a shoulder.
- **Quick-time keys in ordinary play** answer either grip, your gun hand too (the gun isn't dropped while the game shows the key); fist
  fights hold your hands still through their prompts.
- **Page Up / Page Down** (the view's size) count only with the headset on and held half a second, so a bumped keyboard can't change
  your view; the view they leave is kept in `build\bf3vr.player.ini` (delete it to go back to the mod's own).
- **The Mk11's scope picture** comes back within a second with your eye pressed right up to the eyepiece.
- **Fewer pauses when you swap guns**, and your report is made again when the game closes.

**Known**

- **Operation Swordbreaker, after the cellar fist fight: don't load the last checkpoint.** It's the game's own bug (also without the
  mod): after that checkpoint is loaded, the street door out of the basement never opens again. Walk straight out after the fight; if
  you're stuck there, replay the mission from an earlier checkpoint. A fix is being worked on.
- **Getting into a vehicle** (the truck's .50 cal): press the use button (Y on the left controller); the grip doesn't do it yet. On the
  gun it's the game's own controls for now: holding it with both hands is the next step.
- A dropped M249 box can fall through some floors; being fixed.

**What's next**

- The grip as a quicker interact button, instant jump and crouch on the stick, a 1-second recenter, scenes that face you.
- The truck's .50 cal held with both hands.
- Uprising's guns: the 870 pump shotgun, the G3A3's ACOG and red dot, the knife.

## 2026-11-19: BF3 VR 0.1.14-prealpha, the first two missions' guns in your hands, quick-time events on the grips (stage: pre-alpha, experimental)

The biggest update so far. Most of it was built and checked outside the game and is new in the headset: if something's off,
double-click `Make a report.bat` and send the report.

**New**

- **Quick-time events on the grips.** When the game shows a key to press (the train's jumps and climbs, the fist fights),
  squeeze either grip: the mod reads which key the game is waiting for and presses exactly that one. Where the game wants a key
  hammered, keep the grip squeezed and it's pressed again and again. A prompt the mod can't read presses nothing: use the button
  or the keyboard key as before.
- **Semper Fidelis's guns in your hands:** the AKS-74u (no magazine button: rock the magazine off by hand, or knock it out with
  the fresh one), the UMP-45 (its handle locks up in its notch) and the M1014 shotgun, loaded shell by shell: a shell from your
  belly, pushed up the loading port.
- **Operation Swordbreaker's guns in your hands:** the Mk11 with its scope's real magnified picture and mil-dot reticle (magazine
  button, bolt catch by slap, the T handle), and the M249: lift the cover, take the box off and put a fresh one on, lay the belt,
  shut the cover, pull the handle.
- **Every new gun kicks with its own recoil**, buzzes the controllers, throws its casings from its own port and reloads only by
  hand, as the others do.
- **Holsters by hand only.** A gun you pick up off the ground stays in your hand: it goes onto a shoulder only when your hand
  puts it there, and stays on that shoulder until your hand takes it out. Open your hand on the right shoulder and it's your main
  gun, on the left and it's your second one. If the game swaps a gun on your shoulder for one you picked up, it waits where the
  new one lay: reach that shoulder and squeeze within a couple of metres to have it back with its own rounds. A double buzz
  means something can't be done there (the gun stays in your hand, it never drops).
- **Whole arms on the train.** In Semper Fidelis and The Great Destroyer (bare arms, no gloves) your hands now close round the
  gun the way the gloved hands do, and the arms are whole up to the shoulders with their sleeves, handcuffed or not.
- **The AT4 in your hands** (Operation Swordbreaker's hotel roof): no button prompt. With both hands empty, reach a hand to the
  AT4 on the floor and hold the grip: it comes into that hand. Drop your rifle or put it on a shoulder first; with a gun still in
  a hand you get a double buzz. It's drawn in your hands, aims by its own sights, fires once, and is thrown away by letting go.
  Afterwards your rifle is back on its shoulder, or lies where you dropped it for you to pick up.
- **Doors, wires and other scripted prompts by hand:** reach your hand to the prompt and squeeze and hold the grip. The button
  the game shows still works.
- **Quick-time events answer a grip you're already holding:** in a fist fight, a grip you hold (or a fresh squeeze) answers
  each prompt the moment it appears, once per prompt, and keeps hammering where the game wants a key mashed.
- **Crouch and prone follow the game's own stance:** the stick reads your soldier's real stance, so a sprint or a death can no
  longer leave it backwards (flick down standing you up, flick up crouching you).
- **The Mk11:** its T handle moves with your hand as you pull it, and a magazine in your hand is always drawn (after a death
  while prone it could go missing).
- **The M249:** a full box counts as the whole 100 rounds (the overpass gun's 200).

**Fixed**

- **The hand passing through the gun, and the bolt release not answering a slap** (a player's M4A1): the releases never had
  the guns' collision shapes in them. The mod now makes each gun's shape on your PC from your own copy of the game, the first time
  you hold it (a few seconds a gun, once, in the background).
- **Shots going where your head looked instead of where the gun pointed**, in some starts of a level: the mod now searches
  further for the game's aim and finds it.
- **New sounds after an update:** a newer version's new sounds (a new gun's) are made at the first start even when you already
  have the mod's sounds. Only the missing ones, in a few seconds to half a minute.
- **Stray keys:** the mod's keys (F8, F9, End, Home, Insert) count only while the game's window is in front, and the developer's
  keys (F10, F11, F12 and others) do nothing unless you switch them on. F12, Steam's screenshot key, started a search inside the
  game before.

**What to do**

- **Update:** unzip into a new folder and start from there, or over the old one. The first start makes the new guns' sounds.
- **The controllers don't vibrate?** SteamVR is using a binding saved for the game that has no vibration in it. SteamVR,
  Settings, Controllers, Manage Controller Bindings, pick the game, choose its default binding, then start the game again.
- **Quick-time events on the grips in your way?** Write `qte 0` in `build\weapon.txt` (a line of its own) for the buttons and
  keys alone.
- **Anything wrong:** double-click `Make a report.bat` right away and send `BF3 VR report.txt`.

**Known issues**

- The new guns, the quick-time events and the holsters' new rule were built from recordings of the game and checked offline;
  they haven't all been played through in the headset yet.
- A quick-time fight the mod can't read presses nothing with the grips: press the key the game shows.
- The Mk11's shots scatter as the SVD's do for now.
- Guns the mod doesn't know yet stay in the game's own hands and may reload by themselves.
- VDXR (Virtual Desktop without SteamVR) stays experimental: use `Start BF3 VR.bat` if it crashes.
- Next, being built: bigger holsters you don't have to aim for (swing the gun to your shoulder and let go), the overpass M249's
  ACOG (it floats beside the gun for now), any lever worked while holding the gun by its barrel, the Saiga 12K and the PKP.
- The M249's ammo box looks dark while it's off the gun.

## 2026-11-18: BF3 VR 0.1.13-prealpha, the train pistol for real, and help with launch problems (stage: pre-alpha, experimental)

- **The train pistol's reload is real** (the M9 in Semper Fidelis and The Great Destroyer): the magazine you seat by hand gives
  the rounds, the slide locks open on the last shot, the trigger does nothing while it's empty, and the game never reloads it by
  itself. A fresh magazine takes 15 from your spare ones; the slide (or the next trigger pull) chambers a round.
- **The launcher cleans up and retries:** it stops a leftover injector from an earlier try (from any folder), keeps the last game
  start's logs, and when the EA app fails to start the game it closes and reopens the EA app and tries once more by itself.
- **The report says more** (Make a report.bat): Steam's launch options for the game, whether Steam or the EA app runs as
  administrator, the EA app's own launch lines without its noise, the game start before the last one, and the key lines from the
  mod's whole log (the guns, the hands, the picture).
- **VDXR stays experimental:** the first player to try it had the game crash inside Virtual Desktop's own runtime; use
  `Start BF3 VR.bat` if it does, and make a report right after a crash.
- Quick-time events on the grips are being built: off for now.

## 2026-11-18: BF3 VR 0.1.12-prealpha, one report that tells everything (stage: pre-alpha, experimental)

- **`Make a report.bat`:** when the game doesn't start (or anything's wrong), it makes `BF3 VR report.txt` in the mod's folder,
  the one file to send: which copy of the game you have (Steam's or the EA app's) and where, Steam, the EA app and Battlelog's
  links to it, VR, the mod's files and whether an antivirus took one, what's running, the crashes Windows saw, the launcher's,
  the injector's and the mod's logs, and Steam's and the EA app's own lines about starting the game. Your Windows user and PC
  names, e-mail addresses, account ids and tokens are taken out.
- **The launcher keeps a log:** everything its window says is also written to `build\launcher.log`, and it makes the report
  itself each time it stops on a problem. It now also says when the game started and closed again before the mod was in,
  with how long it ran and its exit code.

## 2026-11-18: BF3 VR 0.1.11-prealpha, VDXR for Virtual Desktop players to try (stage: pre-alpha, experimental)

- **New, to try: Virtual Desktop's own runtime (VDXR).** VDXR comes with Virtual Desktop and runs games in the headset without
  SteamVR, which Virtual Desktop says is faster. Start with the new `Start BF3 VR (VDXR).bat` (with the Virtual Desktop Streamer's
  OpenXR runtime set to VDXR or Automatic): it doesn't start SteamVR and closes it if it's running, and the mod points the game at
  VDXR. Not tested by us yet (no Virtual Desktop here): if it doesn't work, send `build\launch.log` and `build\bf3vr.log`.
- **Nothing changes with `Start BF3 VR.bat`:** it still plays through SteamVR, as before.

## 2026-11-17: BF3 VR 0.1.10-prealpha, the mod's sounds on every PC (stage: pre-alpha, experimental)

- **The mod's sounds play where the game's sound plays.** A player on a Quest heard the game but none of the mod's sounds
  (the magazines, the bolt, magazines hitting the floor). The mod played them on Windows' default output, which with a
  headset's link or SteamVR can be a different device from the one the game uses. Now it finds the output the game itself
  plays on and uses that, follows it if it moves, and starts again if the output goes away (a link dropping).
- **The sounds are made even without the launcher.** If `build\sounds` is empty when the game starts (the game was started
  some other way than `Start BF3 VR.bat`), the mod makes them from your game's own files right away (about a minute)
  instead of staying silent.
- **The launch report says it.** `build\launch.log` now gives how many sounds there are and which output they play on, so a
  report shows at once why a player hears nothing.

## 2026-11-16: BF3 VR 0.1.9-prealpha, holsters that are easier to use (stage: pre-alpha, experimental)

- **Putting a gun away is easier.** Tried in the headset: the gun kept falling to the ground instead of going into the holster.
  The hand had to be strictly inside the shoulder spot at the moment of letting go, and a quick, natural release counted as a
  throw. Now the spot for putting away is 3 cm bigger than the one that ticks (so if you feel the tick, it works), letting go up
  to half a second after leaving the spot still puts the gun away while your hand is close, and only a release faster than
  2.2 m/s (was 1.5) counts as a throw.

## 2026-11-16: BF3 VR 0.1.8-prealpha, the sun no longer blinds you (stage: pre-alpha, experimental)

- **The yellow sun glare is dimmed.** In Operation Swordbreaker, stepping out of the APC into the sun filled the headset with a
  blinding yellow haze. That glare is one sprite the game draws around the sun; the mod now draws it at about a third of its
  light, so the sun keeps a warm glow and you can see the street again. The blue lens flare and everything else stay as the
  game draws them. It applies wherever the game draws that glare, and it's the same in every build (nothing to set).
- The download now includes the `LICENSE` file (MIT).

## 2026-11-15: BF3 VR 0.1.7-prealpha, one clean picture for OBS and Discord (stage: pre-alpha, experimental)

- **Streaming shows one picture again.** The download's settings had the monitor (and so OBS and Discord) show both eyes side by
  side, a setting meant only for testing. The monitor now shows one eye fitted to the window again, ready to stream or record.
  The Home key still switches to both eyes and back, and remembers your choice.

## 2026-11-15: BF3 VR 0.1.6-prealpha, help for controllers that don't vibrate (stage: pre-alpha, experimental)

- **Controllers that don't vibrate: the launch report now says how to fix it.** A Quest 3 player's controllers never buzzed (no
  buzz on a shot, at a holster or a reload): SteamVR was using a controller binding for the game with no vibration in it, often
  one saved for another mod of the same game. `build\launch.log` now says so once, with the fix: in SteamVR's settings,
  Controllers, Manage Controller Bindings, pick the game and choose its default binding (this mod's own).
- Checked on the tuned PC (NVIDIA): 0.1.5's check of the graphics memory picks the normal, fast way there, as before.

## 2026-11-15: BF3 VR 0.1.5-prealpha, holsters stay put when you look at them (stage: pre-alpha, experimental)

- **Looking towards a shoulder no longer moves the holsters.** The holster spots used the same body direction as the belly, which
  followed your head as soon as it turned more than 35 degrees, so turning your head to look at a shoulder slid the shoulder spot
  away from your hand and the gun dropped instead of going into the holster. The holsters now have their own body direction: a
  look doesn't move them, they hold still while a hand is up at your shoulders, and they follow only when your whole body has
  turned (held for about 2.5 seconds, or at once when you turn right round). The belly's ammo works as before.
- **AMD: safer and surer.** The check for slow graphics memory now looks again now and then while the memory reads fast, so
  memory that turns slow later in a level is caught too, and the copies are never used with the mod's rarely needed second way
  of hooking the game's drawing (where they couldn't always reach the card).

## 2026-11-15: BF3 VR 0.1.4-prealpha, AMD cards, holsters on, the same graphics settings everywhere (stage: pre-alpha, experimental)

- **AMD graphics cards in a level.** On a Radeon RX 7900 XT the game showed one picture every few seconds once a level was on
  (0.1.2 fixed the hooks; this was the next problem). Every frame the mod read back the game's freshly written graphics data
  (for the gun's field of view, the hands and the vignette), and on AMD cards that memory is extremely slow to read: about 5
  seconds a frame. Where it reads slowly, the game now writes into a copy of the mod's own, the mod reads that, and hands it to
  the card in one go. On cards where it reads fast (NVIDIA) nothing changes. The log says which way it took ("Skin: the game's
  uploads ..."); `upload_copy = on` or `off` under `[render]` in `build\bf3vr.ini` overrides the choice.

- **Holsters are switched on.** Your main gun sits on your right shoulder and a second gun (one you take from an enemy) on your
  left. The rocket launchers (the SMAW, the Stinger) go on your left shoulder too, or behind your neck when a second gun already
  has that shoulder. Reach there with
  either hand: squeeze the grip to draw, open your hand there to put the gun away. The hand that draws is the trigger hand.
  The controller ticks when your hand is where it can draw or put away, and clicks when it does. The weapon buttons still
  switch: the gun in your hand goes to its place and the new one comes from its own. Guns the mod doesn't know yet stay on the
  buttons. `holsters 0` in `build\holsters.txt` switches holsters off.
- **The game's graphics settings, the same on every PC.** The launcher now sets Battlefield 3's own graphics settings at every
  start to the ones the mod was tuned with (high quality, MSAA on, post anti-aliasing off, motion blur off, field of view 90, in a
  window), listed in `build\gamesettings.txt`. Your monitor's resolution and refresh rate are never touched, and your old settings
  file is kept once as `PROF_SAVE_profile.before-bf3vr`. Change a value in `gamesettings.txt` to keep one of your own.
- **A hand the headset can't see keeps its gun.** With holsters on, letting go of the grip while the headset can't see that hand
  no longer drops the gun: it stays in the hand until you squeeze and let go again (or, reaching into a holster, it's put away
  there).
- **The rifle's kick after a put-away:** the guard that gives a gun its kick back when the mod stops drawing it took a gun put
  away for one the mod had stopped drawing, and changed its kick a second after every put-away; a long hitch did the same. It now
  leaves a gun put away alone, and needs both a second and 30 pictures without the mod drawing the gun.
- Filmed in the game frame by frame before switching on: put-aways and draws at both shoulders by either hand, a hand not seen
  or lost on its way, a throw at the shoulder, the M320 reloaded in between, both eyes; and the films of what already worked (the
  magnetic pickup, magazines from the belly, the D-pad's magazine button, the M320 and SMAW reloads) with holsters on and off.

## 2026-11-15: BF3 VR 0.1.3-prealpha, the bolt slap for everyone, one injector for every release (stage: pre-alpha, experimental)

- **The bolt release's slap works in the download.** The M16A4's, the M4A1's and the M416's slap went by the glove touching the
  gun, which needs the gun's collision shape, and the download carries none (they're made from the game's meshes). The code took
  the gun's name for its shape, so the slap waited for a touch that never came. It now asks whether the shape really loaded, and
  without one goes by a quick hand right at the release, as it did before the touch came in. With the shapes, nothing changes.
- **One injector.exe for every release:** each release now ships the very `injector.exe` of 0.1.0, the file Windows Security's
  false alarm was reported to Microsoft for, so its clearance covers every release (the packer refuses that if the injector's code
  ever changes). The zip is still built on GitHub's own servers.

## 2026-11-15: BF3 VR 0.1.2-prealpha, AMD graphics cards (stage: pre-alpha, experimental)

A player on a Quest 3 with an AMD Radeon RX 7900 XT: the VR launch worked, but the mod couldn't hook three of the graphics card's
drawing functions (Map, Unmap and DrawIndexed: "Skin: hooking Map/Unmap/DrawIndexed failed"), and the game stalled once a level
was up (a picture every 3 seconds, then a hitch every second or two). Changed:

- each of the three is hooked on its own: a graphics driver may share any of them between the game's main and background drawing,
  and one hook then covers both (only Map could be shared before, and one failure gave up on all three);
- nothing half-hooked: when one can't be hooked, none of the others is kept (before, those already made stayed switched on);
- a second way when the first can't take them: at the game's first picture, the entries in the game's own drawing context's table.
  Tried on an NVIDIA card with it forced: a steady 72 pictures a second and the per-eye views working; the hands may not follow
  the controllers that way yet;
- the log says exactly why the first way couldn't take one (and the function's first bytes), and the launch report says when the
  second way was needed.

Also: the README's Quest controls (hold Y to switch weapons: the left menu button is SteamVR's), and safer antivirus advice: let
only the mod's folder be (the launcher opens Windows Security's settings for that when the injector is gone), never "Allow on
device", which allows that whole detection name on the PC. The zip is built on GitHub's own servers.

## 2026-11-14: BF3 VR 0.1.1-prealpha, the launch report (stage: pre-alpha, experimental)

A player on a Quest 3 wrote that the game starts to the menu, then freezes. To see why on anyone's PC, the new `build\launch.log`
(its lines also in `build\bf3vr.log`, starting with LAUNCH) says in plain words, step by step, whether the VR launch worked:

- eight steps, each written OK the moment it happens: the mod in the campaign, the game drawing, the VR runtime (OpenXR) and the
  headset, the VR session, the session started, the first picture in the headset, the headset giving the game focus, and a
  level in the headset;
- a step that doesn't come in time gets a PROBLEM line saying what it was waiting for, why if the mod knows, and what to try;
- step 8 reads the game's own state (the player in a level), the pictures a second the headset gets, and a small brightness
  reading of the picture once a second, so a level that stays black in the headset, or a headset that gets no pictures, says so;
- one line says when VR is up (steps 1-7), and one when all eight are OK;
- LAUNCH WATCH lines say when the game hands the mod no new picture for 15 s, 60 s and 120 s (the last a PROBLEM: it looks
  frozen) and where the drawing was then: waiting for the headset, handing a picture to SteamVR, or in the game itself.

Its own thread, waking once a second; it touches neither the game nor OpenXR. The README's reporting section and START HERE.txt
point at the LAUNCH lines. Nothing else changed from 0.1.0.

## 2026-11-13, night: the first download anyone can play, BF3 VR 0.1.0-prealpha (stage: pre-alpha, experimental)

The code goes public in one repository, with a release a stranger can play: download the zip, unblock and unzip it, double-click
`Start BF3 VR.bat`, click PLAY CAMPAIGN in Battlelog. It's a test build: god mode on by default on purpose, holsters off. All of it was
checked offline; the game wasn't started for any of it, and none of it has been tried in the headset yet.

- **The campaign only** (`src/campaign.h`, `injector/main.cpp`, `injector/cmdline.h`, `src/dllmain.cpp`, `tools/campaigntest.cpp`): the
  injector reads how each new `bf3.exe` was started and loads the mod only into Battlelog's PLAY CAMPAIGN start (`-webMode SP` with a
  campaign request). A multiplayer or co-op start, or one it can't read, gets nothing but a "REFUSED" line in the launcher's window and in
  `build\injector.log`, and the injector waits on for a campaign start. As it loads, the mod checks its own start too, and leaves at once,
  before any hook, if it isn't the campaign. The rule follows how the EA app starts the game (every campaign start and server join its
  logs kept on the test PC) and is proven offline in 18 checks, the release's own injector among them.
- **Nothing to install but the game and SteamVR** (`CMakeLists.txt`): the C runtime is built into the mod, the injector and the sound
  cutter, so a PC without Microsoft's Visual C++ runtime runs them.
- **SteamVR's 32-bit OpenXR runtime preferred** (`src/xrpick.h`, `src/xr_runtime.cpp`): with SteamVR installed and another runtime active
  (a Quest's Meta runtime), the game is pointed at SteamVR's, in the game's own process only, and the log says so ("OpenXR runtime
  choice"). `[general] prefer_steamvr=0` in `bf3vr.ini` leaves the OpenXR loader's own choice.
- **A launcher for any PC** (`Start BF3 VR.bat`, `tools/launch_vr.ps1`): from any folder, it finds the game (Steam's or the EA app's copy),
  checks Steam and SteamVR, takes Windows' download mark off its own files, warns about other graphics hooks in the game's folder, sets a
  game set to full screen to windowed (the old settings file kept beside it), makes the mod's sounds from the player's own copy of the
  game the first time, starts SteamVR and the game (through Steam, or Battlelog in the browser) and shows any start the injector refused.
  The first time, the campaign menu is the player's (a new player has no RESUME CAMPAIGN); from the next start on it clicks RESUME
  CAMPAIGN as before. `-Check` only checks and makes the sounds; `-Menu` stops at the menu.
- **The sounds from the player's own game** (`tools/gamesounds.cpp`): it finds the game by itself (the EA app's install, else Steam's
  libraries), and `--mod` cuts all 118 clips the mod plays, the older ones included, now found in the game's own files at the same places
  and levels.
- **The release** (`tools/package.ps1`, `THIRD-PARTY-NOTICES.txt`): one commit built clean, its programs checked to need no runtime, the
  settings it's played with (god mode on, holsters off, dropped guns on), `START HERE.txt`, the licences of the code built in (the OpenXR
  loader with JsonCpp, MinHook, AMD's FSR 1 upscaling in the scopes), every file checked for anything private, zipped.
- **README:** for players first: what pre-alpha means here and why god mode is on, what works, download and play step by step (Quest 3
  and 2, Index, Steam Frame and others; unblocking the zip, the antivirus question, SteamVR as the OpenXR runtime, Battlelog), the controls
  on each controller, what to expect mission by mission, troubleshooting and how to report a problem, campaign only. The building notes
  and how it works follow below them.
- **Walked through as a stranger would meet it** (a Quest on Meta's runtime, an Index, the EA app's copy, no Visual C++ runtime, an
  antivirus, a weaker card, a brand-new player), and what that found fixed: the launcher no longer stops with "Something went wrong" when
  Steam lists a library on a drive that's gone, when the game's settings file can't be changed (read-only, Controlled folder access), when
  the sound cutter is blocked (the mod then starts without its sounds), or when the package sits in a folder named with [ ]; it also finds
  the game among Windows' installed programs and in the EA app's and Origin's usual folders, and else asks for its folder and remembers
  it; it says so when the game has never been started on the PC (no settings: it would open in full screen); an injector the antivirus
  blocks or stops gets its own words; Steam that has to start first gets 4 minutes for SteamVR instead of 90 s. The campaign rule also
  refuses a `webMode` or `requestState` written anywhere else after the program's name (inside a quoted value, joined by `=` or `:`, after
  another sign than `-`), in case the game reads its line otherwise than the rule splits it: Battlelog's lines are judged as before
  (48 lines in the offline test now). The README and START HERE say to close the game before playing online, where to unzip, and what to
  do about Smart App Control, overlays and a game run as administrator.

Not tried yet: a PC without the Visual C++ runtime, a Quest PC with Meta's runtime active, the EA app's copy of the game, a brand-new
player's first campaign menu, and the switch from full screen on a real game.

## 2026-11-13: a gun off the ground comes to the hand, and the D-pad's right is the magazine button (stage: pre-alpha, experimental)

Tried in the headset the night they were built: both work with real hands. Filmed once with scripted hands before that (six takes off the ground by both hands,
standing; crouched and prone filmed, not yet read frame by frame). The D-pad's film is still to make.

- **A gun lying on the ground comes to the hand** (`src/grasp.h`, `src/hands.cpp`, `src/freetune.cpp`, `src/input.cpp`): seated, the ground under a standing soldier is
  out of reach, and the take only answered within 25 cm of the gun. Now a gun at rest answers a fresh squeeze from a hand within 35 cm of it in any direction, or
  from a hand lowered beside the body (half a metre under the neck or more) up to 1.2 m above it and about half a metre around; it flies to the hand in 0.13 to
  0.25 s by its pistol grip, with the game's own weapon-handling sound (`tools/gamesounds.cpp` cuts the clip from the game's files). Either hand, every gun that can
  lie. Nothing is taken without a fresh squeeze by a hand the headset sees steadily; a gun in flight is caught as before, within 25 cm. The game's dropped guns get
  the same take when that feature is on (it stays off). `build\freehands.txt`: `magnet 0` is the old take exactly; `magnet` and `snap` with numbers set the reach
  and the speed; `lowsqueeze 1` asks for the squeeze to be made with the hand already low. Offline: rows 60 to 73 of `tools/grasptest.cpp` (92 checks), and the old take compared
  frame by frame over 46481 frames with the magnet off.
- **The D-pad's right is the magazine button with the rifle in the left hand** (`src/ejectkey.h`, `src/input.cpp`, `src/hands.cpp`): on the Steam Frame X is on the
  right controller, the other hand's once the left holds the rifle by its pistol grip. There the left controller's D-pad right now does all X does: a tap drops the
  magazine, held it is the game's own reload. X is unchanged, the D-pad's right does nothing with the rifle in the right hand, and controllers without a D-pad are
  as they were. `build\freehands.txt` `dpadeject 0` switches it off, `2` gives it to whichever hand holds the rifle.
- **Later that night: a gun taken off the ground is a gun like the player's own** (`src/ammo.cpp`, `src/pickrules.h`, `src/hands.cpp`, `src/recoilrun.cpp`,
  `src/input.cpp`, `src/pickups.cpp`): the game keeps a picked-up gun in whichever weapon slot has room, and the counts, the reload by hand, the trigger's
  stop, the recoil and the vibration only went by the first slot. Tried in the headset: a dead soldier's AN-94 reloaded by itself and had no recoil. Now the
  gun in the hands is followed into its slot, a reload the game starts by itself is undone, and a fired kept-back round is put back at once. Filmed on real
  dropped AN-94s with real rounds through the mod's own trigger (`weapon.txt` `filmtrigger`): fired to empty the trigger stops and nothing reloads, the recoil
  and the pulses asked for name the right gun, the magazine by hand and the lever work with the gun's own counts. Not filmed: a fresh drop fired with real
  rounds (the film's aim never settled with it), and the vibration as felt. The dropped guns stay off by default (`build\pickups.txt` `level 2` turns them on).
- **A dropped gun's own attachments on the ground: built, not yet seen** (`src/pickparts.cpp`, `src/pickpartsrules.h`): the game keeps a dead soldier's
  attachments in his dropped gun and draws only its bare body, so an optic appears once the gun is in the hand. Behind `build\pickups.txt` `parts N`, off by
  default: each drop's unlocks are read and their meshes made with the game's own calls. In its first film nothing leaked or crashed, and nothing was seen:
  the game's pickup renderer draws only each pickup's one body. Next: have that renderer draw the parts too.
- **Corrected, the next morning:** the night's film fired real rounds from one AN-94 only, the checkpoint's (in the game's second slot), not from a dropped
  one. The user's own try in the headset then did both: the checkpoint's AN-94 and a dead soldier's AN-94 taken by hand stopped at empty with no reload by
  itself, kicked at every burst and sent their vibration pulses ("Works right"). Still open: guns the mod has no hand hold for yet (the AKS-74u, SVD,
  shotguns) can still reload by themselves and have no recoil, and a picked-up gun's shots can land off where it points (being fixed).
- **The recoil's drift no longer switches itself off** (`src/recoilrun.cpp`, `tools/recoilruntest.cpp`, `tools/selftest.ps1`): a check meant to catch the
  game's own kick still in its data read the game camera's ordinary shake as that kick, and after about ten rounds turned the climb off for that gun until
  the next gun change. It now looks only for the camera climbing with the rounds, in strings of five or more fired with two hands, and switches the drift off
  only after three such strings in a row (and on again after three without). In the user's next play the AN-94's climb held through 54 seconds of firing.
  With nothing drawn, the hands' slot is now the game's own current weapon (`src/ammo.cpp`, `src/pickrules.h`).
- **Operation Swordbreaker** (the campaign's second mission) checked and played: the arms, the M4A1 by hand, its magazine and lever, recoil, the magnetic
  pickup and the D-pad's right all work as on Rock and a Hard Place. Not yet: the M4A1's holographic sight shows no reticle (the mod draws each sight's marks
  itself, and this one has none yet), the rooftop launcher can only be taken with its button, and the frame rate dips below 60 on the opening street.
- **README:** a Contributors section, naming DanInDev.
- **The holographic sight's reticle** (`src/skin.cpp`, `src/scopemarks.h`, `tools/scopemarks.ps1`, `src/gunbodies.h`, `tools/gunbodyfit.cpp`,
  `src/recoilrun.cpp`): the game draws the M4A1's EoTech reticle only while zoomed, which VR never does, so in the headset its glass was empty. The mod now
  draws it in the sight's glass itself, as it does the Kobra's: the red ring, its dot and four ticks, taken from the game's own zoomed part, at 1x, at
  infinity along the gun's line (it stays on the gun's line as the eye moves, and shows to the eye behind the glass). Its outline also joins the M4A1's
  shape on the ground and for the magnetic take. Filmed in both eyes with scripted hands; the user's first look in the headset came the same afternoon.
- **A picked-up gun's shots go where it points** (`src/aim.cpp`, `src/aimrules.h`, `src/skin.cpp`, `tools/aimrulestest.cpp`): with the enemies' guns the
  mod often hadn't found the game's look angles, so the shots went where the view looked rather than where the gun pointed. The search now compares each
  candidate with the camera as it walks, proves it as it is after its wait (no false "vehicle's turn"), remembers what worked for the soldier, and no longer
  tries a lost address again for 15 seconds after a take; mouse aim closes its last half degree; and a held gun with a scope or red dot fires along that
  sight's line, not 3 to 5 cm under it. `build\weapon.txt` `aimfind 0` and `heldshot 0` put back the old. Proven offline; on Swordbreaker the look was found
  within seconds of a hand holding the gun. The same afternoon: with the head held level the new search never ran (the self-test found nothing in 90 s);
  while the look isn't found, the game's view is now held 2 degrees under a level head, and a fresh start finds it in about 30 s.
- **The soldier no longer keeps firing by himself after a death** (`src/input.cpp`, `src/inputrules.h`, `src/god.cpp`): after the user died on
  Swordbreaker's roof and took the headset off, the game kept a fire press it never saw released, and the soldier fired about 3,700 rounds into the floor
  over ten minutes. The mod now sends the fire button's release (and the zoom's, when it isn't holding it) at every new soldier and whenever the game comes
  back to the front, again over 4 s, never while a trigger or a real button holds one; every press and release it sends is logged. Seen in the game at two
  relaunches.
- **X held no longer shows a magazine the game never loaded** (`src/input.cpp`, `src/ammo.cpp`): the new magazine, the bolt and the chamber now wait for
  the game's own count to rise; one pushed home by hand meanwhile takes that reload over.
- **The reach test's lines** (`src/tracking.h`, `src/input.cpp`): whenever the headset loses or finds a controller, its place from the neck in the body's
  terms, each squeeze near the body and the path of a reach; and the game's current weapon slot. For deciding where the holsters go.
- **The self-test fires no real rounds** (`src/freetest.h` area, `tools/selftest.ps1`): its free hands round pulls the trigger for real only with
  `fire 1` in `build\freehands.txt`; its rounds 13 and 13b read any gun's words (Swordbreaker's M4A1 passes 15 of 15).
- **Holsters, the first half** (`src/holster.h`, `src/grasp.h`, `src/skin.cpp`, `tools/gamesounds.cpp`, `tools/holstertest.cpp`): the rules (the primary
  at the right shoulder, the secondary at the left, launchers behind the neck or on the left rib cage, put away by opening the hand there, drawn by a
  squeeze into that hand, a tick when a hand reaches a place it can act at, the game's switch checked and its key pressed once more), the grasp's
  put-away state, a put-away gun drawn nowhere, and the two sounds cut from the game's files. Not wired into the hands yet: nothing changes in play.
  Proven offline (holstertest 120 checks, grasptest 613).
- **Holsters, wired into the hands** (`src/hands.cpp`, `src/input.cpp`, `src/ammo.cpp`, `src/rocket.cpp`, `src/holster.h`): the places moved to the
  user's own reach test (seated, every reach seen by the headset, behind the neck too, so launchers go behind the neck); open a hand at a gun's place and
  it is put away, squeeze there and it is in that hand; another slot's gun comes by the game's own switch, its key pressed again if the game hasn't
  switched and a double click if it never does; a tick when an empty hand reaches a place it can act at; the picks, X and the magazine tap say their own
  words while the gun is away; no rocket from the belly while the launcher is away; a hand the headset doesn't see never drops a gun. `build\holsters.txt`
  `holsters 0` leaves everything as before. Reviewed twice, proven offline; the films come next.

## 2026-11-12: a steady world when the head turns, a wider picture, every gun's recoil (stage: pre-alpha, experimental)

Tried in the headset: the steady world, the 106-degree picture, the recoil. The rest filmed with scripted hands or measured with a replayed head,
nobody in the headset. The dropped guns are built and switched off.

- **The world holds still when the head turns** (`src/xr_runtime.cpp`, `src/camera.cpp`, `src/headmove.cpp`, `src/skin.cpp`): each picture is handed to the headset
  under the head pose it was really drawn with (named by the view build most of its main-view uploads carried, not by its first), the pose follows the head faster
  the faster it turns, and the camera stands exactly where the head is. The log's "World turn" and "Edge" lines measure both in every session.
- **A wider picture at the same sharpness** (`src/config.cpp`, `src/views.cpp`, `src/scopeview.cpp`): with bf3vr.ini `[stereo] pixels_per_tangent` the angle follows
  `[window] size` (2400 pixels an eye is 106 degrees where 2160 is 100), `detail_fov` keeps the level of detail, `[world] shadowmap_resolution` keeps the shadows'
  edges, and `[world] motion_blur_passes=0` switches off the blur passes of a game whose blur amount is 0, which pays for most of the width. The black band at the far
  edges is smaller; covering the whole lens is for later. The vignette is held as it is at 100 degrees (`src/postpin.cpp`, `[stereo] pin_effects`).
- **Every gun's own recoil** (`src/recoil.h`, `src/recoilguns.h`, `src/recoilrun.cpp`, `src/hands.cpp`): the game's kick in the hands, harder in one hand; the
  launchers' kick is off until its timing is right.
- **Two crashes guarded** (`src/footsteps.cpp`, `src/framemem.cpp`): the game's 96-place animation list is kept from running over, and its memory for one frame's
  draws is 64 MB instead of 16 (`[world] frame_memory_mb`), with a meter in the log.
- **Three hand fixes, filmed:** the game's left arm whole on launcher-pose guns, hands in place when a gun is switched with the left hand kept, the hand's place
  at the handguard.
- **The game's dropped guns taken by hand: built, off** (`src/pickups.cpp`, `src/pickrules.h`, `[world] pickups`, off by default): the game hands the gun over,
  but it does not arrive in the hand yet.
- **Tests with nobody in the headset:** a head replay with its own judge (`src/headtest.cpp`, `tools/headfit.ps1`, `tools/headtrack.ps1`), pictures of two launches
  compared (`tools/cmpcentre.ps1`, `cmpshift.ps1`, `localshift.ps1`, `cmpbright.ps1`, `picdiff.ps1`), the self-test warning when the HUD's corner panels are
  missing. README: 72 Hz is the recommended rate.
- **Known:** the hands are one picture behind the gun at a weapon switch; with both controllers untracked a dropped magazine lies on until one is tracked again.
- **Later the same evening, a second upload:** the dropped guns' first run in the game was read and its causes corrected (`src/pickups.cpp`, `src/pickrules.h`,
  `src/hands.cpp`): free hands were asleep, then frozen, for the whole 1.5 s a take allows, so the gun never reached the hand; and the "round" that went off was a count
  left in the rifle, not a shot. Still off, not yet run again. The first upload's offline test of the take's rules failed (it took the new default of off): it passes again.
- **Late that night, a third upload: the sun's glare and the far mountains hold still** (`src/views.cpp`): the eyes are drawn from the game's own near plane (6 cm)
  again. Since 2026-11-05 the world had been drawn from 1 cm, for the eye pressed up to a sight. The depth buffer has 24 bits: at 1 cm one step of it is 6 m at a
  kilometre (1 m at the game's 6 cm), so the sun's glare flashed on and off and far mountains flickered as the head moved. Tried in the headset, 1 cm, 3 cm and
  6 cm by letter: flicker only at 1 cm, and nothing cutting through the sight at 6 cm. Measured with a replayed head, the two alternated within seconds: the glare
  steady in every burst at the game's plane and flashing in every burst at 1 cm; a far mountain's pixels changing from frame to frame, 0.7 to 0.9% against 4.8 to
  6.4%. `weapon.txt` `nearplane` still moves the plane for a test.

## 2026-11-11 (evening): free hands for every gun in the hands (stage: pre-alpha, experimental)

Filmed in the game with scripted hands on Rock and a Hard Place; not yet tried in the headset.

- **Every gun the mission puts in your hands now has free hands, not only the M416** (`src/gunprofile.h`, `src/hands.cpp`, `src/skin.cpp`): the AN-94, RPK-74M, AEK-971, AK-74M, G3A3, KH2002, M16A4, M4A1, M240, the Stinger and the SMAW. Each can be held by either hand on its pistol grip (the hand that picks it up is the trigger hand), by its handguard or front grip alone, dropped, thrown, left lying on the real ground and picked up again by either hand, with the M416's rules: nothing drops it by accident, and while no hand has it nothing fires. Filmed gun by gun, each through the same round as the M416's (dropped, taken up by the left, its trigger pulled, held by the right on its front alone, the pistol grip taken back, dropped again, taken up by the right, held by the left's front alone), a throw and the free right glove's poses: every moment in order on 11 of the 12, with nothing out of place in the log.
- **Each gun's grips are the game's own:** where the game's right hand holds it and where its left hand holds the front, read from the game's own hold at rest; the other hand's hold is that one mirrored. The left glove on a gun's pistol grip is the game's own right hand there, mirrored, learned the first time the gun is held (within 1 mm of where the game's hand rests on every gun).
- **Each gun falls and lies as itself** (`tools/gunbodyfit.cpp` writes `src/gunbodies.h`; `src/bodyfit.h`): its shape for the ground is fitted from its own first-person mesh, its sight or carry handle in it, with a keel along its bottom so a gun never stays standing on its magazine or bipod but tips onto its side. It lands with the game's own sounds: the AK family's polymer; the M16's, M4's, G3's and KH2002's metal; for the M240, the Stinger and the SMAW the game's own heavy metal knock.
- **A gun held in the left hand stays in the left through a weapon switch** and back (filmed with the AN-94 to the SMAW and back). A gun lying on the ground that the game switches away from (the Stinger after its last missile) goes with the switch instead of being left behind.
- **Whatever the other hand carries when the gun leaves your hands is never lost:** a magazine in the hand stays in it and falls when you let go; one on its way into the well falls where it is; the seated one stays in; a drawn lever springs home; the M240's lid stays as it was, its belt hanging (filmed thrown with its lid up: it flies and lies with it up); a rocket in the hand stays there, and the SMAW lies with its spent case on or bare as it was; the Stinger's aerial stays folded.
- **Guns the mod has never seen** (`src/gunlearn.cpp`, `tools/learntest.cpp`): the learner that will read an unknown gun's mesh, grips and body by itself is written and tested offline, not yet switched on in the game.
- **For testing:** `build\freehands.txt` "guns m416" puts every other gun back in the right hand only, as before; "twosided 1" draws a lying gun's faces both ways. The self-test runs the new offline tests and checks every gun's body against its mesh. Offline, all passing: `profiletest` (21), `bodytest` (118), `learntest` (131), `flaptest` (64), `heldmagtest` (122), `rockettest` (1925), `grasptest` (286), `m320test` (127). Self-test: 0 failed (one run in three trips on the view's camera following the game's eye for a moment when the look jumps 20 degrees at once: an old timing flake in code this upload doesn't touch). The old films (every held gun's reload by the scripted hand, the M320's reload, magazines on the ground, the rocket's reload, weapon switches) are as before.

Not done, or known: none of this has been tried in the headset. **The SMAW stays in the right hand after a switch from the M416** (putting the rifle away left its "seated in the car" sign on, with nothing to take it off): found by the films, fixed for the next upload. The M416 alone has its reload by either hand: on every other gun the magazine, lever and lid are still worked by the left hand only, and only with the gun in the right. Picking up an enemy's gun by hand isn't built yet.

## 2026-11-11: every M416 mechanic by either hand, and the campaign's weapons counted (stage: pre-alpha, experimental)

Filmed in the game with scripted hands on Rock and a Hard Place; not yet tried in the headset.

- **The right hand does everything the left does on the M416** (`src/reload.cpp`, `src/pouch.cpp`, `src/m320.cpp`, `src/hands.cpp`): whichever hand isn't on the pistol grip is the hand at work, so with the rifle in the left hand the right reloads it. The charging handle drawn by the right's trigger or grip, the bolt release slapped on the rifle's left side (where the M416's is: reach over or under the rifle to it), the seated magazine drawn out by hand and let fall, a fresh one taken at the belly, caught under the well and pushed home. The left's own way of doing each is unchanged, checked frame by frame against the old code (`tools/reloadtest.cpp`, `tools/magtest.cpp`).
- **The tactical reload:** hold the rifle by its handguard with the left alone and the right is free: magazine out, a fresh one in, the handle pulled, then the right takes the pistol grip back. A squeeze on the seated magazine takes the magazine, never the pistol grip by mistake.
- **The grenade launcher by either hand:** the right pinches a spent case by its rim, draws it, pushes it back home or pulls it out to fall, takes a 40 mm at the belly, carries it, puts it in along the barrel and slaps the barrel shut, each the left's own move flipped. The launcher's trigger is the trigger of whichever hand is on its grip: with the barrel shut and empty, its pull is the release that opens it. A round turned into line by the wrist while the hand was still drawing back could go in and come straight back out with the hand (one time in three for the right hand): it now goes on only with a push, and once on it comes back out only when the round itself is pulled out (18 of 18 home in a row). With the rifle in the left hand, a flick that shuts the launcher is the right hand's flick mirrored.
- **A magazine in the hand when the rifle drops** falls a frame after the rifle, with that hand's own movement. The hand opens as it goes (its fingers closed through the falling magazine for a frame or two) and stays open until you let go of the grip.
- **The free right glove collides with the rifle** as the left glove does: it rests on the gun's surface instead of going through it, its poses still the left's approved ones mirrored. A hand pushed straight through the receiver stays on the near side until it is 20 cm from it.
- **The campaign's weapons counted** (`docs/research/weapons-catalog.md`): the 12 missions load 58 hand-held weapons, 51 of which can reach your hands: 40 guns, 6 launchers, 2 grenades or mines and 3 melee or scripted items. 11 of the 40 are in the mod's hands today; 29 are new work, most of them combinations of mechanics already built (the AK family's blocks alone cover 11). Mission by mission, every gun's real mechanics and the game's own reload, each one's recoil from its data, and the order to build them in. There is no underbarrel shotgun and no GP-30 anywhere in the campaign; only two soldier types ever drop a gun.
- **For testing:** `build\freehands.txt` "test 4" to "test 9" run each mechanic with a scripted right hand after its left twin; the films show each right-hand step beside its left twin, flipped, with the rifle held up at the eyes for the magazine work so it is seen from below. `weapon.txt` "forceheadless 1" works every frame headless while the stand-in hand is on, so a film's head looks where the test says even with the headset awake on a desk. The films bring the game to the front before each round (the launcher's trigger is read only then). The log says when free hands go to sleep and why. The self-test runs a whole tactical reload by the right hand (13 of 13) and the new offline test, and it, like the films, refuses to run while the headset looks worn: focused since it last woke, or the head moving like a person's. Offline, all passing: `reloadtest` (72), `magtest` (74), `m320test` (127), `grasptest` (286), `twintest` (38), `collidetest`.

Not done, or known: none of this has been tried in the headset. Free hands and the either-hand mechanics are the M416's alone; the other guns and the launchers stay in the right hand. Picking up an enemy's gun by hand isn't built yet. Letting go of the pistol grip with the hand still eases the glove from the game's grip to your hand in 70 ms, with a roll of the wrist and a swing of the elbow (either hand): known, a fix for hand-overs is designed. Open questions: should a rifle magazine stay in the hand when the rifle drops, as a 40 mm does; the right glove at the game's width or the left's; a hold of the launcher's barrel for the right hand; the right's rim pinch on the case's other side if it clips; whether the left trigger hand's index should also slap the bolt release, as real left-handers do.

## 2026-11-06: the rifle in either hand, the grenade launcher loaded by hand, magazines on the real ground, a real picture in the scope (stage: pre-alpha, experimental)

Tried in the headset on Rock and a Hard Place, except where it says otherwise.

- **The rifle in either hand** (`src/grasp.h`, `src/gunbody.h`; the M416 for now): the grip button of the hand on its pistol grip now holds it. Let go, and it stays only in a hand on its handguard, held there alone and still aimed, though nothing fires; otherwise it falls. It lands with the game's own sound of a dropped gun, tips onto its side (it never stands on its magazine) and stays as long as you leave it: guns don't go after 30 s as magazines do. Thrown, it flies with your hand's own speed and spin. A fresh squeeze within 25 cm of it picks it up with either hand: it glides into that hand by its pistol grip in 0.12 s, and that hand's trigger fires it, the left trigger too. The other hand supports it on the handguard, and with the rifle held there alone the free hand can take its pistol grip again. "It works. I can pick it up with both hands. And throw it. It works wonderfully."
- **Nothing drops it by accident:** at a spawn, a checkpoint or a cutscene's end the rifle is in your right hand, and it only drops once that grip has been squeezed and let go; with the headset off or a controller asleep the hold freezes, and nothing changes hands in a scripted moment. While no hand has it, nothing fires and no weapon is switched to, and the aim eases to your head. A tap of X does nothing then, and X held is still the game's own pickup ("HOLD [R]"): a gun lying within 2.5 m comes into your right hand and your rifle goes where it lay (not tried in the headset yet). `build\freehands.txt` "off" puts the old right hand back.
- **The free right hand** has fingers of its own: relaxed, pointing or a fist, from the right controller's own grip, trigger and thumb, never the left's. Every pose is the left glove's approved one mirrored onto the right (`src/handpose.cpp`, checked by `tools/twintest.cpp`), never fitted again, and each was filmed beside its left twin. The right grip and thumb are now bound on the Index, Touch (Quest) and Frame controllers; a runtime that won't take them keeps the old bindings, and the rifle then simply never leaves the right hand.
- **A hold of its own on the grenade launcher under the rifle:** a squeeze near the M320's pistol grip takes it, apart from the handguard's hold, with the game's own left hand on that grip and the index finger fitted onto its trigger (the game's own hand rests 26 mm off it): "in place, and it's well gripped". Going back to the handguard no longer clicks and settles again. With the hand there, the left trigger fires a grenade and the right trigger still fires the rifle: the launcher is switched to for the moment of the shot and the rifle comes straight back, both switches instant (0.5 s each in the game's data). The grenade leaves 0.2 s after the pull, the rifle is back at 0.56 s. "It seems to be working just fine."
- **The M320 reloaded by hand** (`src/m320.cpp`, `tools/m320test.cpp`), as the real one and the game's own reload work: once it's fired, a pull of the left trigger puts the index on the barrel's release, and the barrel swings out to the left, 15 degrees about its front pin. The spent case slides out by itself with the muzzle raised past about 30 degrees, a jab of the gun throws it, or the hand pulls it out by its rim; it falls to the ground and lies there. A new round comes from the belly, held by its base end between the thumb and the index and middle fingertips (the pick of four fitted grips: `src/m320carry.h`, `tools/basegrip.cpp`). Bring its nose to the open end, in line, and push it: past half way it slides home by itself with a click. A slap or a push on the barrel's left side shuts it, and so does a flick of the wrist. Its sounds are cut from the game's own reload of it. "It's good. It's good. It feels really good." (Before that, both arms vanished for moments and a hand twisted away from the body: the reload's finger tables pointed at memory already given back. Fixed, and filmed in the game since.)
- **The flick that opened the M320 is gone** ("I would flick my gun and it would open"): a pull of the trigger on the release opens it, so a loaded launcher only opens by firing it. The flick still shuts it. Not tried in the headset yet.
- **The game's own M320 reload** (X held with the hand on its grip) now lets go of the old case as its hand pulls it out: it falls and lies on the ground, and the new round comes up from the hip. "The 40 mm casing shells do stay on the ground."
- **Magazines and cases fall for real** (`src/loose.cpp`, `tools/loosetest.cpp`), each a rigid body in the world. Out with the button, a magazine slides down its well with the gun (held sideways, it slides out sideways) and tips over the well's lip as it leaves; let go of or thrown, it keeps your hand's speed and spin and tumbles; knocked out by a fresh one, it flies. Each bounces, slides, rolls and settles on a flat side, drawn in the world for each eye with its own depth (the falling magazine had "a weird depth to it", "some other dimension"). It lies 30 s, then goes only while you aren't looking at it, never in view ("I don't want to flood the map full of artifacts"). A falling magazine no longer vanishes on landing. "It works really well ... so far the magazines look good." The SMAW's spent case goes the same way (not tried in the headset).
- **The game's own ground** (`src/ground.cpp`): what falls lands on the game's own collision, the terrain, buildings, crates and cars, found by the game's own ray cast on its own thread, 5 to 16 microseconds a ray. Every piece of the game's code it goes through is checked byte for byte first; anything not as expected leaves it on the soldier's feet instead. Seated or standing, a dropped thing finds the game's floor, not a guess below your eyes.
- **Landings have the game's own sounds:** a magazine's or the rifle's first landing is the game's own dropped gun, the smaller knocks after it rattly metal, or hollow plastic for the AK family's polymer magazines and the SMAW's case; the 40 mm case has its own casing's landing.
- **Throws:** a hard throw from behind the shoulder was taken for a tracking jump and held back, so the magazine "sometimes locks itself behind my shoulder". The controllers' own motion sensors now tell a real fast move from a glitch, and a move taken out that they confirm within 3 frames is put back. The rifle's throws go this way; a magazine's from behind the shoulder hasn't been tried again.
- **All ammo at the belly button** (`src/ammozone.h`), no longer over the left shoulder: magazines for any gun, the SMAW's rockets, the 40 mm rounds and the train pistol's magazines are taken with the left grip at your navel, a generous zone 36 cm across, 32 high and 24 deep that stops short of the gun's handguard and magazine well. The belly gives what's open: the launcher's barrel open, a 40 mm; the rifle's magazine out, a magazine; both, whichever was opened last. The shoulders are kept for holsters later (the primary on the right, the secondary on the left), the chest for grenades (left) and C4 and claymores (right).
- **A real picture in the scope** (`src/scopeview.cpp`): a second copy of the game's own world renderer draws the view along the sight's line, 720 by 720 pixels, only while a magnified sight is looked through, and the glass shows that instead of the eye's picture stretched. Every magnified sight the mod knows gets it, the ACOG, PSO-1, PKS-07, PK-A and PK-AS; the Kobra, unmagnified, keeps the plain lens. "That looks amazing." Its own smoke, sparks and fire came out as "paper squares", so it borrows the eye's particles: "That's way better now." It borrows the eye's terrain too: asked for a third view, the game's one terrain kept working 4.5 ms a frame harder for good. With its own sun shadows it costs about 1.8 ms of the graphics card's frame: 69 to 72 fps through the scope, 61 at the worst through explosions on film. `weapon.txt` "scopeview 0" brings back the old lens.
- **No clipping with the eye pressed to the sight:** the near plane is 1 cm instead of the game's 6 cm, for the world and the gun alike, so the rim, the glass and the receiver no longer cut through each other. "When I press my eye right up against the scope, I do not see any sort of clipping." `weapon.txt` "nearplane 0" puts the game's back.
- **Every reload sound from the game's own files** (`tools/gamesounds.cpp`): it reads the game's sound data and decodes each gun's own reload wave, cut into its parts: magazine out and in, lever, bolt, the M240's lid, box and belt, the Stinger's aerial, the M320's breech and rounds. The lever pulls recorded from the game's sound output last time sounded "really weird" (they were mostly the battle around) and are gone. The M16, M4 and M416 never pull their handle in the game, so they borrow the G36C's: "I did hear the lever pull sound ... That's a good touch." The AN-94's: "they sound great". The clips aren't in the repository: the tool makes them from the game's own files.
- **Crouch and prone on the right stick**, which every controller has, Quest's too: flick it down to crouch, flick it down and hold to go prone, flick it up to stand from either; each stays until you flick up. B no longer crouches; a sprint or a jump stands you up, as in the game; crouching for real still crouches the soldier from standing. **A short click of the right stick jumps** (held, it still recenters, with no jump; a click with the stick pushed over doesn't count), and A still jumps too. Neither judged in the headset yet.
- **Footsteps:** the game's own still play in VR, 2 to 3 a second at a full push of the stick, only quietly, as the game mixes them. Nothing changed; `weapon.txt` "steplog 1" counts them.
- **The AN-94 as uploaded last time**, levers over and under, its magazine by hand, the magnet and the knock, tried again: "this is perfect ... Keep this as a baseline for like most of the guns." New guns start from it; the M4 family keeps its own two-finger pull and bolt slap.
- **Tried and set aside:** the left eye at half rate to free frames for the scope (`weapon.txt` "halfeye 1", off): turning the head, "it was almost doubling". The mod's own casings that land and lie (`src/casings.*`, `tools/casingtest.cpp`): written, not built in, and put off ("We might not implement that at all").
- **For testing:** `build\freehands.txt` "test 1" to "test 3" run the hand-overs, the throw and the right glove's poses with scripted hands; `weapon.txt` "m320test 7" works the M320's reload by a scripted hand; "loose 0" and "m320byhand 0" bring back the old fall and the game's own M320 reload. Offline, all passing: `grasptest` (208 checks, every row also run with the hands swapped), `loosetest` (148), `twintest` (34), `m320test` (113). The self-test checks the right grip's bindings, runs the free hands round and the new offline tests, and now ends with the stand-in off (left on, it throws the gun at any tracking gap). Self-test: 0 failed, the free hands round 15 of 15, 71.9 fps.

Not done, or known: free hands are the M416's alone for now. Picking up an enemy's gun by hand and pulling the lever with the right hand were both tried, and neither is built yet, nor any reload by the right hand, nor the other guns or the launchers in either hand. With the rifle on the ground and no gun near, X held makes the game reload the rifle where it lies, and weapons can't be switched until a hand has it. The right glove doesn't collide with the rifle in the left hand. The M320's grip is the left hand's only. A loose thing is drawn only with its own gun: magazines vanish while another gun is out, and the SMAW's cases while the rifle is, back when it is. Every ground sounds like dirt for now (the ground's material isn't read yet). The train pistol's magazine still falls the old way.

## 2026-11-05: the first whole mission, every gun in it in the hands, scopes that magnify (stage: pre-alpha, experimental)

Tried by the user in the headset, except where it says otherwise.

- **Rock and a Hard Place plays from start to finish in VR:** the jet came down to the Stinger in the hands. "A complete playable mission."
- **Every gun of that mission in the hands** (`src/skin.cpp`, table in `docs/research/other-guns.md`): AN-94, RPK-74M, AEK-971, AK-74M, G3A3, KH2002, M16A4, M4A1, M240 and the FIM-92 Stinger, each on its own frame with its flash at the muzzle, casings at the port, its own collision shape and a hand fitted to its own magazine (`tools/magfit.cpp`, `src/magposes/`).
- **Magazines by hand on all of them** (`src/handmag.cpp`): taken over the left shoulder, a magnet at 10 cm and 0.15 s ("Yeah, that works"); guns with no button have the old one out by hand or knocked out with the new one, which takes real speed and pushes back when it doesn't ("I like the resistance"); guns with a button can also have it pulled by hand. Reloading works with the gun at the eye.
- **Grip or trigger, either one,** takes a magazine, a lever or a lid; the front grip stays the grip's.
- **Levers:** over and under the top on the side levers, a fist closed on the knob; the M4s' and M16's two-finger pull; the KH2002's index hooked round its fin, through the handle ("that's wonderful"); the G3's handle swings out as it's drawn. A pull now has a sound: the M240's and KH2002's own from their reloads, the KH2002's on the others for now (the clips aren't in the repo; cut by the lever's timing and not yet checked by ear).
- **The M16 and M4:** the port's flap opens and shuts with the lever and flicks open on each shot. The game only ever shows it open, so its mesh has only the one side: shut it was gone but for its edges, now it's drawn from both. Their bolt locks back, and a slap on the release sends it home, with the M416 too, only with the hand really on it. Their hand on the magazine is the M416's, thumb round it, a little higher up ("Yep, looking good").
- **The M240, all of it by hand** (`src/handmag.cpp`): the lid snaps up, the box comes off, a new box snaps in with its belt hanging, the belt's pinched with thumb and pointer and snaps into the feed, the lid shut, the lever. The belt stays there after a reload and gets shorter as it fires. "This is fantastic." The tape on the box stays on (it went with the rounds for a moment), links now go with the gun: neither filmed nor tried yet.
- **The Stinger's reload by hand** (`src/flap.cpp`): as in its own animation, the aerial folds after a shot, the left hand lifts it, it springs open and the next missile is ready. "I like this one a lot." It locks without the zoom and its missile leaves from the tube's end.
- **Scopes magnify inside the glass only** (`src/scopezoom.cpp`, `src/scopemarks.h`): on the game's own glass disc, inside its rim, with every line, number and range mark of each sight, for the ACOG, PSO-1, PKS-07, PK-A, PK-AS and Kobra. Everything in the hands is left out of the bit of picture the lens reads, so no part of the gun shows magnified in the glass. An edge-following filter (AMD's FSR 1 EASU, its MIT licence noted in the source) gives clean edges, but the picture's still soft: the lens stretches about 100 of the eye's pixels over about 340. Making it truly crisp is still open: the game can't draw a third view.
- **The gun isn't cut off near the eye any more:** what's in the hands is drawn nearer than the game's 6 cm near plane. It "sort of" still clips, much less than it did: nearer than that its parts lose their depth order.
- **Tracking gaps:** a jump of a controller in a single frame is taken out and eased back, and a gap of up to half a second holds the hand where it was (`src/input.cpp`). Not yet tried in the headset. What the user felt as the gun kicking away near the scope was the mod's own test hand left on: fixed.
- **A crash guard** for the game's particle job, which died once reading an emitter's transform from a page of its table that wasn't there. Not reproduced.
- **For testing:** `tools/heldmagtest.cpp` (offline, in the self-test), the gun's reload scripted with `weapon.txt heldtest`, and `forcehand` to film with the controllers awake.

Not done, or known: a falling magazine still vanishes on landing; most reload sounds are the M416's; the M9 has no collision; there's no real pick-up from a dead enemy by hand; the AN-94's overhand lever is the AEK's hand; the RPK's lever kick and the G3's handle haven't been filmed firing.

## 2026-11-04: the launcher loaded by hand, a rifle that goes where it points, switches that are instant (stage: pre-alpha, experimental)

All of it tried by the user in the headset on Rock and a Hard Place, except where it says otherwise. Only the Stinger against the jet is left in that mission.

- **Arms that never stretch:** held out of reach, the sleeve used to stretch across the view (1.08 m from shoulder to hand on a 0.56 m arm, "I look like Mr. Elastic"). Each bone now keeps its length, in the arm solver itself, for every weapon; its far end and the collar go where that is. The chest turns as a body holding a rifle does, the hand further out bringing its shoulder forward. A hold the arm truly can't reach, with the real hand far from it, lets the glove go back to the real hand and take the gun again by itself, the grip held all along. "Looks right." `tools/armtest.cpp` row 9 fails if a bone ever stretches.
- **Recentering is quicker:** the right stick's click held 1.5 s instead of 2.5, and a moment's slip of the thumb doesn't start the wait again. Tried in the headset.
- **A lean no longer creeps:** at some headings the head's offset crept a few millimetres a second sideways as the view's rows, square only to 0.015 degrees, were applied with no turn at all.
- **The graphics card's time in the log,** by part of the frame, once a second (`src/gputime.cpp`).
- **A steady frame rate:** 99% of seconds at 72 in the headset, nothing under it in a real fight but the odd frame; the earlier dips came from outside the mod.
- **Reloads by hand no longer die after the mission moves on:** the mod read the rifle's and the launcher's rounds at two fixed places (+0x248, +0x258 from the weapons component) that turned out not to belong to it: past its end, in whatever the game's memory pool had put next to it. Right at a mission's start and after most deaths, wrong after others, and then every reload was "only the picture": the rifle's magazine and the launcher's rocket both dead for the rest of the run. Now they're read from the soldier's own list of weapons by slot (`src/ammo.cpp`), the way the train's pistol was found. Both reloads by a scripted hand, before and after a death, on film: fine. In the headset: the user's report; to try.
- **All ammo from over the left shoulder:** magazines for any gun, on every level, are now taken where the rockets are (`src/ammozone.h`); the pelvis was awkward and is gone. Reach over the left shoulder and squeeze the left grip. X no longer puts a free magazine in with one out (`build\pouch.txt` "xinsert 1" brings that back); holding X is still the game's own reload. Tried by a scripted hand; the zone itself by the offline test.
- **The left View button does nothing now:** it lined the left glove up with a beep, and was pressed by accident some ten times, the hand lined up all over again each time. `build\pouch.txt` "lineup 1" brings it back.
- **A steadier head:** moving the head jittered, and the aim was off on and off. Measured frame by frame, three things moved the picture. A follower meant for vehicles stayed on on foot ("0 degrees off" is not 0), so the whole world stepped up to half a degree a frame as the gun moved: it went into the picture but not the shots. The game's camera wobble is now left out of the view's turn (`viewturn::PureRows`). The game's eye swings on a 7.73 cm arm, 1.3 mm a degree in steps: that's taken off the cameras (`headmove`). The head's turn and place are also smoothed a little, 6 and 12 Hz, with a small lead (`posefilter`, `placefilter`, `poselead` in `build\weapon.txt`), and the gun follows the picture's own head pose when the picture comes a frame older. On film, with the gun turning, the world moves 0.000 degrees and the cameras under a millimetre. In the headset: "pretty good", not gone. What's left waits for the end, with performance.
- **Pulling the left hand back no longer pushes the gun forward:** when the two hands' line came round past the gun, the steering faded and reversed. It now stays ahead of the gun and bends with the body (`steer::KeepAhead`, `steer::LimitLine`). On film only, by a stand-in hand.
- **Tried and set aside, the picture's black edges:** the picture's edge carried outwards (`edgefill`, off by default) was "worse than the black". A real 120-degree picture at the same sharpness holds 72 only with the game's 4x MSAA swapped for FXAA, and the leaves were too rough without it. Back at 100 degrees and 4x MSAA until the end. Past 2160 pixels high the game's HUD also goes off the picture, for whoever tries it next.

- **The rifle goes where it points:** without the zoom the M416's scatter is taken down to what it is zoomed, for free hands that never zoom. "riflespread 0" in `build\weapon.txt` puts the game's back.
- **The aim comes back after a switch:** the game keeps its look angles in five copies, and a weapon switch changes which it reads. All of them are written now, each checked before every write.
- **The launcher is reloaded by your hands** (`src/rocket.cpp`): the spent case stays on after the shot. Take it with the left grip, twist or pull it off and let it fall; reach over your shoulder for a new one; bring it to the launcher's back, push it on and twist it locked. Holding X with it empty is the game's own reload. Recorded sounds aren't part of this repository. "Feels right."
- **A real grip on the rocket:** the hand starts from where the game's own reload puts it, then the fingers and thumb are closed onto the rocket's real shape (8.9 cm across) by `tools/rocketfit.cpp`, the thumb the other way round. "Okay, it's perfect. You polished it."
- **The left hand on the launcher:** a squeeze near the front grip snaps the glove onto it, and it steers the launcher as it does the rifle.
- **Weapon switches are instant:** the arms are on the rifle from its first frame back from the launcher, instead of floating ahead of it for 5 s. On film: 3 frames (under 50 ms) with no gun while the game swaps them. "It is instant."
- **The rifle's magazine goes in more easily.**
- **The car ride at the mission's start:** seated, the game poses the M416's parts differently: the grenade launcher's tube hung out under the gun, turned, and slid back as you got out. They now stay where they are on foot (`docs/research/smaw.md`, "The rifle in the car"). "Looks right."
- **Bendable wrists on the gloved arms, both of them:** each forearm stays on the line from the elbow and only the hand bends at the wrist, as on The Great Destroyer. It's on by default, with the rifle and the launcher in hand. Each arm is now whole up to the shoulder, sleeve included (a forearm alone was an open tube you could look into). Every depth bone's twin in the colour draws was checked vertex by vertex: the passes agree within 0.1 mm. "Looks right."
- **The rifle's aim:** measured, three things were off. Its sights look 0.29 degrees below the barrel's line, so the rifle is raised that much. Its bullets started from the soldier's head, not the gun, so they now start on the sights' line at the muzzle. And the ACOG's chevron was a little shape 29 cm from the eye, 2 degrees off for each centimetre the eye is off the tube's axis: each eye now sees it on its own line along the sights, as with a real sight. On film, shots at a car 12 m off land on the chevron, within about 0.3 degrees before the recoil. In the headset: on the tip.
- **A code review of all this**, with the real findings fixed: the left hand's steer on the launcher was switched off by a setting's name being found inside another's; the arms' depth copies weren't placed from the launcher's data; a game paused at the wrong moment could set the arms' rest; memory the mod writes to is looked at before each write.
- **Not tried in the headset:** the left hand's steer since that fix; the game's own reload (on film only).
- **Still to do on this mission:** recoil for every gun, the Stinger, then picking up enemy guns from the floor. At the very end of the list: the 6DoF head when seated, the HUD's place and the launcher's count reading one high, this level's low-resolution look.

## 2026-11-02, evening: the SMAW in the hands, and the two BMPs beaten in VR (stage: pre-alpha, experimental)

On Rock and a Hard Place the rocket launcher now works in VR, and the user beat the mission's two BMPs with it in the headset. Only the Stinger against the jet is left in that mission.

- **The launcher in the hands:** the tube follows the right controller, with the game's own grip and reload kept. Tried in the headset and liked.
- **Picking a weapon:** left D-pad up for the launcher, down for the rifle, or Y held 0.7 s to swap. Only D-pad up has been seen working in the headset.
- **Free aim:** the launcher's spread is taken out of the game's data, the rocket starts at the tube's muzzle, and the tube is lined up with its iron sights. No zoom needed.
- **Not tried in the headset yet:** at the BMPs rockets fell short, so they keep the game's small upward tilt again. With a gun in hand, a lone jump of the game's aim no longer takes the aim from the hand for 1.5 s; this is meant to help the rifle "losing its aim", but that link is read from the log, not proven.
- **Still to do:** the rifle's own spread, reloading the launcher with real hands, a snap grip, and the Stinger. See `docs/research/smaw.md`.

## 2026-11-02: a new name on GitHub (stage: pre-alpha, experimental)

The project is now **Battlefield 3 VR: The Great Destroyer**, at
`github.com/criminalvictory/Battlefield-3-VR-The-Great-Destroyer` (GitHub's addresses can't have spaces). The old address still
works, it leads here. Nothing in the mod changed.

## 2026-11-02, overnight: 6DoF head, the muzzle flash and smoke at the barrel, casings out of the port (stage: pre-alpha, experimental)

Tried by the user in the headset the same morning, seated, on a Steam Frame. The flash, smoke and casings: "It looks really great."
Firing while leaning and looking away, the headset off and on, and the train's pistol all came out right. The head's movement:
"it's okay", to be polished at the very end. The real head's walking and standing crouch haven't been judged yet, from a chair.

### New
- **Your head moves the view**: lean, duck, peek. Up to 25 cm freely, then more and more gently to 32 cm, and past that the
  view stops going further so you can't put your head through a wall. Walk in your room and the soldier walks under
  your head. Crouch for real (30 cm down) and the game's soldier crouches, with your eyes staying where they are. Hold the
  right stick's click to set where "standing here" is. In a cutscene or a ride it moves a little (10 cm, 15 at most) and
  your body stays on the scene. `[head]` in `build\bf3vr.ini` turns each part off (`position`, `walk`, `crouch`).
- **The muzzle flash comes out of the barrel**, not the chest: the game's own fire and smoke, moved with the gun, on the
  M416 and the train's pistol. The flash comes only some of the time, as in the game itself.
- **Smoke and sparks** that go with a shot come from the drawn gun too, rifle and pistol: the plume along the barrel and the
  small puff at the ejection port. What's moved is a long shape round the barrel's line: all of it within 0.6 m of that
  line up to 2.2 m past the muzzle, then less and less. The dirt a bullet throws up where it lands stays where it lands,
  unless you shoot something within about 3 m: nothing in the game's data tells that dirt from the smoke.
- All of it follows your head: lean, crouch or look away from your aim, and it stays on the barrel, at the right depth in each
  eye, and when you run. When the shooting stops the smoke stays in the air as the gun moves on.

### Fixed
- **Casings fly out of the ejection port** in ordinary play. What was wrong: the mod often didn't know where the gun's own
  coordinates sit in the world, and then what it moved with the gun swung kilometres away or not at all (the flash too).
  It's now always worked out from the camera. They also stay with the gun further (0.45 m, gone by 1.3 m); at the old 0.2
  m and 0.8 m a casing, thrown at 4 m/s, was soon on its way back to the chest.
- **The train's pistol** has its casings moved too (a different mesh), and shots are told on it (its rounds weren't being read).
- **"I can't move"**: the game looks for controllers only once, 5.6 s after it starts, and never listens to one it didn't
  find then. The mod now hands it one at that moment, so the walking stick is read from the start. A Valve Index plugged in
  needs no dongle wait in `tools\launch_vr.ps1`.

### Careful with the headset coming off
- **Off and on again**: the view starts afresh where you are when the headset's back on, standing. Set down on a desk, nothing is
  walked and the game's crouch is let go. Too low a start (bending for a controller as the game first saw the headset) finds
  itself in 2 s.
- **Left Ctrl is never left held**: a real crouch holds it, as the B button does. The injector now stays until the game has gone
  and lets go of everything the mod could have held down, so a crash can't leave the desktop with Ctrl stuck.

### Not yet
- **Bullets still start at the soldier**, not your leaned head. Lean out past a door frame and shots can hit it; step further than
  25 cm and the soldier walks out with you. Starting them at the drawn muzzle is its own piece of research.
- **Guns the mod doesn't hold in your hand yet**: their flash stays where the game has it, off the barrel by as far as you lean.
- **While you shoot**, the smoke within reach of the barrel moves with the gun, old and new alike, rather than trailing behind it.
- **Playing seated**: leaning far walks the soldier, and rising and sitting down again can leave it crouched with the view low until
  you hold the right stick's click. A seated mode is on the list for the very end, with HUD placement.
- **Rock and a Hard Place looks low resolution** in its forest, though the other levels look great. The resolution hasn't changed
  (2160 per eye); the foliage and its shading are the suspects. Also for the very end.

### Looked into
- **Tracers and bullets**: only other soldiers' guns draw tracers. The M416 and the train's pistol draw none of their own
  and bullets aren't drawn otherwise, so there's nothing there to move.
- **Lens ghosts**: the flash's lens flare (the blobs across the view on some shots) is left as the game draws it: it belongs
  to the picture, not the gun. So is the light the flash throws on nearby things, at the game's own muzzle.

### For finding things
- `build\weapon.txt`: `flashquads`, `flashburst N` (N frames in a row from the next trigger pull, as pictures), `flashscan`,
  `flashsurvey ms` (everything near the gun that comes with firing), `sixlog`, `sixlean`, `headtest`, `movetest`; the census
  now names shaders by checksums that hold between runs.
- `standin 1 0 25` aims the stand-in hand 25 degrees right of the head, with nobody in the headset.

## 2026-11-01, evening: the desktop and Discord show the stream view (stage: pre-alpha, experimental)

Tried by the user, streaming the game on Discord: "it works".

### New
- **The game's window fits your monitor and shows the stream view**: borderless, 16:9 (2:1 when Home shows both
  eyes), the whole view. It was 4320x2160, more than twice the size of a 1920x1080 screen, so the desktop showed
  only its top left ("way too zoomed in ... way too cropped"). The headset's picture is untouched: the game is told
  its window is still the headset's size and draws at it, and Windows scales the picture into the window.
  `[window] fit=0` (or weapon.txt "windowfit 0") puts the big window back.
- **Discord streams the whole view.** Discord's Go Live copies the window as Windows shows it, and of a window off
  the screen's edges Windows kept only the part on the monitor up to date: the stream showed that part moving in a
  corner of an old, frozen picture. Now Discord gets the whole picture, current, at 16:9. OBS is unchanged.

### Fixed
- **Walking never gets stuck on the stick again.** In some runs the game stops reading the mod's controller stick
  (the user, The Great Destroyer: "i cannot move ... after fighting in the interrogation room"; twice before on
  2026-10-31). The mod notices within half a second and walks you on W/A/S/D instead, and goes back to the stick the
  moment the game reads it again (it's also told the devices changed, to look for its controller).
- With another window in front, the left stick no longer types W/A/S/D into it.
- In cutscenes, your body is moved to each eye's place only when the frame's eye pictures were counted; otherwise it
  stays as the game draws it, instead of possibly going to the wrong eye in a mission whose pictures are drawn
  another way (from the code review).

### Tools
- tools\resume.ps1 (and the desktop launcher with it) clicks RESUME CAMPAIGN in the fitted window; tools\selftest.ps1
  checks that the game still draws two `[window] size` squares for the headset.

## 2026-11-01, evening: your own body in cutscenes has depth (stage: pre-alpha, experimental)

Tried by the user in the headset, the Comrades drive: "it worked really well ... looked really good".

### New
- **In cutscenes and rides, your body is drawn for each eye**, so the hands, gun, knees and the jammer have their
  own depth. The game draws them from one camera for both eyes, flat against the scene around them, which felt
  "like looking cross-eyed", a split, when the jammer was raised to the face or the gun inspected up close. Each eye
  now gets its own view of the body, half the eye distance to its side, as the scene already had. On for every
  cutscene; weapon.txt "bodystereo 0" leaves the body as the game draws it.

### Fixed
- A body held by the cutscene's own camera no longer drifts by a frame's head turn while that camera holds still
  (from the code review).

### Known
- A dark layer around the arms, glove and gun in ordinary play is still unexplained (it isn't what caused this
  fix's first-try black holes, which were frames given the wrong eye).

## 2026-11-01, later in the afternoon: the body held through the whole Comrades drive (stage: pre-alpha, experimental)

Tried by the user in the headset: "stays put now".

### Fixed
- **The body in cutscenes and rides stays put through the whole drive of Comrades.** It had vanished for about ten
  seconds in the tunnel's dark stretch (looking down, no knees, no gun), and at the crash through the gate it let go of
  the head's turn and shook with the camera. In those shots the game draws the body from a place more than 5 m off
  the point the mod measured from, and the mod took it for something else and left it, while the rest of the body's
  drawing was turned, so the two no longer matched. The body is now known by the camera it's drawn from (the cutscene
  camera's exact angle, as the game made it), wherever it's placed, and each piece is turned by that camera's own turn.
  Replayed with the headset off, the body was held every second of the drive; offline tests: 33 of 33.

## 2026-11-01, afternoon: a stream view for OBS, a one-click launcher, cutscenes that follow the head, the pistol's magnetic reload (stage: pre-alpha, experimental)

Tried by the user: the stream view in OBS ("great work"), the Comrades drive and the interrogation with the head
turning the cutscene's camera ("super great"), the magnetic magazine ("goes in very smoothly") and slide, the
launcher. Not yet tried in the headset: the body held still in cutscenes (take 2), the stream view's steadying,
recentering by the stick.

### New
- **A stream view: OBS and the desktop window show one eye, in proportion.** In 3D the game's window holds both
  eyes side by side; once the headset has its frame, the mod draws over the window with the left eye's picture, 85
  degrees across, drawn 16:9 so OBS's "stretch to screen" shows it in proportion, and steadied while the headset
  is worn (small head shakes taken out, the horizon level). The headset's picture is untouched. The mod now runs
  before capture programs' hooks (OBS, Streamlabs, Discord), so they record the finished frame. Home switches it
  (saved); settings in [stereo] of bf3vr.ini (stream_view, stream_fov, stream_aspect, stream_fit, stream_steady,
  stream_tilt). README: "Streaming and recording".
- **A one-click launcher**: tools\launch_vr.ps1, with desktop shortcuts "BF3 VR" and "BF3 VR - Mission select".
  It starts SteamVR first (over the Steam Frame's dongle, not the home Wi-Fi: it waits for the dongle's link and
  restarts SteamVR if it took the Wi-Fi), the mod's injector, and BF3 through Steam; you click Battlelog's PLAY
  CAMPAIGN (the EA sign-in stays Battlelog's), and it resumes the campaign or stops at the menu.
- **Cutscenes and rides follow the head**: a scripted camera (the Comrades drive, the interrogation) is turned to
  where the head looks with the horizon level, so the picture fills the view with no black edges; the player's
  own body (arms, gun, legs) is turned with it, so it stays on the scene and only the head moves.
  weapon.txt "cutsceneturn 0" / "bodylock 0" put them back as before.
- **The pistol's reload, magnetic**: the magazine is caught from any direction within 7.5 cm and glides in; the
  slide is taken in three grips, picked by the way the hand comes, with the hand gliding on; the
  G2 carry (the index finger along the magazine's front). The reload sounds are the game's own (the M9's, and the
  M416's for the rifle), cut from its files and played centred; they aren't in this repository.
- **Recenter by holding the right stick's click** for 2.5 s (as F9).

### Fixed
- The stream view came out twice as wide with the headset idle (the user: "it looks stretched").
- tools\resume.ps1 kept clicking into a level that opens on a scripted ride (the Comrades drive) and reported a
  failed click; it now knows the level has started from the mod's switch to the headset's view.
- A steep scripted camera's level direction no longer swings with the least turn.

### Known
- The stream view crops out the subtitles and the HUD's corners (they sit at the eye's outer edge), and the pause
  menu; Home shows both eyes. Recorders other than OBS aren't tested; screen capture sees only part of the
  window, which is bigger than the monitor.
- The aim still takes a while to lock on after loads and cutscenes.

## 2026-11-01, night: The Great Destroyer: the pistol reloaded by hand, first try (stage: pre-alpha, experimental)

Tried in the headset by the user at the train: walking, racking the slide, X dropping the magazine, taking a
magazine at the belt and pushing it home, firing and the two-handed hold as before, and X held for the game's
reload all work. Grabbing the slide and getting the magazine in still take too precise a hand; they become
magnetic in the next round.

### New
- **The pistol's manual reload by hand, a rehearsal: the rounds don't change yet.** All of it is behind
  build\pistol.txt ("reload on", "slide 1", "mag 1"), off by default, so nothing changes without it.
  - The left trigger on the back of the slide grabs it. Pulled back its full 4.57 cm and let go, it springs
    home. The right trigger doesn't fire while the slide is held.
  - X drops the magazine out of the grip and it falls to the floor. The right trigger stays dead while the grip
    is empty.
  - The left grip at the front of the belt takes a magazine. The fingers open flat under the grip, the palm
    pushes it up, and it snaps home near the end ("seat N" cm; each try logs how close the palm came).
  - A magazine left part way in stays there. Let go anywhere else, it falls. X held is still the game's own
    reload.
  - Offline tests: 83 checks for the magazine, 60 for the slide.
- **The study behind it** (docs/research/pistol-manual-reload.md): the game's own reload measured from a
  recording, the pistol's ammo found in memory (read only), the hand poses, and the user's choices, including
  the G2 carry (the index finger along the magazine's front) for the next round.

### Fixed
- **The view keeps one body yaw** for walking and looking, so it no longer jumps when the look starts or stops.
- With the headset asleep the cutscene flag is still counted (the self-test's headless run).
- Cutscenes are kept where the hand faced again (the upside-down QTE report), and cameras the mod refuses log
  their up and forward.
- A long comment line in pistol.txt could have switched on the scripted test hand by itself.

### Known
- The slide's grab and the magazine's catch need a precise hand. Next: both magnetic, with animations, two more
  slide grips (fingers over the left side, and a pinch from behind), and the G2 carry.
- The pistol's magazine makes no sound yet.
- The upside-down QTE fix hasn't been checked in the headset yet.

## 2026-10-31, night: The Great Destroyer: no more teleporting view, a safe aim search, crash guards (stage: pre-alpha, experimental)

Built and pushed on request; not yet tried in the headset.

### Fixed
- **The view jumping ("teleporting"), walking or seated.** While the mod looked for the look angles,
  mouse aim paused for each candidate the search nudged. The picture then switched to the game camera's
  own direction and snapped back afterwards, undoing the stick's turn made in between: up to 112-180
  degrees in one frame. Mouse aim now keeps steering through a nudge. Only its corrections wait, and the
  stick's own turn is sent as it is. Checked offline against the recorded runs: the largest picture step
  away from the stick's turn went from 135-178 degrees to 0.
- **The crashes just after the interrogation (most likely).** To find the look angles, the aim search
  nudges values near the soldier by 0.03 and watches the camera. It nudged zeros too, which are often
  null pointers, and the game then read 0.03 as a pointer (bf3.exe+179AE2 reading 3CF5C28F: 0.03 exactly).
  It also put old values back after a nudge, even where the game had changed them meanwhile. Now only
  real, non-zero angles are nudged. Each nudge is written only over the value it read, and undone only
  where it is still there.

### New
- **Crash guards** for two crashes in the game's own code at that moment: a render step walking a freed
  list (bf3.exe+134E5F0, four times today) and a call through a freed node (bf3.exe+ADF021). Each is sent
  down its function's own way out, with the code checked first, and logged as "Crash guard".
- The crash log says whether a crash was on the render thread. The aim search logs how long it held
  mouse aim, and the view log marks the pictures turned from the game camera.

### Known
- The forearm still moves when only the wrist bends. A lock is designed but not built yet.
- The manual pistol reload is being studied.

## 2026-10-31, evening: The Great Destroyer: real wrists, the pistol in both hands, a smooth suppression blur (stage: pre-alpha, experimental)

Tried in the headset by the user: the wrists and forearms, the two-handed pistol, the fingers on
the grip and the suppression blur all passed. The in-game self-test passes, except the look-angle
check, which can't pass on the moving train.

### Fixed
- **The "candy wrapper" wrists.** The bare hands were placed by the thumb's last bone (45 and 19),
  not the palm (41 and 15). The whole hand followed the game's thumb: the wrist twisted thin and
  the left one sat crooked. They're placed by the palm now (the user: "a lot better, especially the
  wrists"). The twist offset that had hidden it is gone.
- **The wrung forearm with the palm up.** Each forearm now takes half the hand's roll at the elbow
  end, 80% in the middle and all of it at the wrist; before, it was nothing, half and 95%. The user:
  "a lot better ... this fixes everything". weapon.txt `bareshare E A B` changes the split.
- **The pistol was off the hand.** Its grip was taken at the magazine's place in the unassembled
  mesh, 13.6 cm off. The pistol and the hand holding it were drawn about 12 cm above and 7 cm behind
  the real hand. The grip is the seated magazine now, and the held hand is drawn where the real hand
  is.
- **Learning the game's hold on the pistol.** Draws are paired by frame, since the game records them
  on several threads. The hand taken is the one whose fist is on the grip, after the pistol's first
  second in hand, and both hands come from one settled moment. A nearer pair replaces a wrong first
  pick (not yet tried in the headset). If nothing is learned in 5 s, a hold fitted offline is used.
  `barehands pistol` learns it again; that switch did nothing before.
- **The square patches in the suppression blur.** They came from the mod's orange-marker remover, not
  the game. It took its "before" picture before the blur, then pasted the unblurred picture back on a
  32-pixel grid wherever the blur spread orange sparks or warm light. It now takes it after the blur
  and the damage pass, and only cuts where the HUD's own pixel is orange. Each eye also keeps its own
  blur: the right eye's blurred picture was drawn over the left eye too, which took away the depth
  under fire. The user: "it's smooth".
- **Free hands stuck off after a scripted moment.** The flag only cleared once the look angles were
  found, which took a minute and a half after the dumpster. It now clears at every cutscene, and
  after 1.5 s of quiet without the angles.
- The rifle-only systems no longer act on the pistol. The M416's handguard hold and steer, its
  collision and its charging handle had been running against an invisible M416 at the right hand.

### New
- **Two-handed pistol.** Bring the left hand to the pistol and squeeze the left grip: it goes into the
  game's own two-handed M9 hold. Let go of the grip to free it (the user: "fabulous"). While the right
  hand holds the pistol, the free left hand's fingers follow its controller.
- **Fingers on the grip.** In one hand, the right middle, ring and little fingers open 25 degrees. With
  both hands the middle eases to 8, because past about 12 degrees its tip comes out through the back of
  the game's left hand (weapon.txt `pistolfingers`, `pistolfingers2`). The game's own pose has them 13-17
  mm inside the grip; this halves the ring's and the little's.
- **Mouse aim.** While the look angles aren't found, the view is steered with the mouse, so aiming works
  at once after a load. After a cutscene it starts again from where the game left the view.
- **Stereo on at once** when the player's soldier is in; the resume script no longer presses F8.
- **Research tools.**
  - `reloadrec N` records the game's own pistol and arm bones; it caught the magazine's path and the
    slide's 4.5 cm travel.
  - `build\psdump.txt` saves every pixel shader's bytecode.
  - `pistoltest 1` puts the stand-in left hand on the pistol.
  - The crash log keeps the code round the crash and the stack's first words.
  - The camera watch says why it drops a camera.
  - The self-test reads the forearm lines case-sensitively, so the bare arms' own lines no longer fail
    it.

### Known
- **The view can jump ("teleporting").** It happens while the mod hunts for the look angles, after a
  cutscene and in the interrogation room: two ways of turning the picture disagree. The fix is being
  worked out.
- **The forearm moves when only the wrist bends.** A lock is being worked out.
- **An occasional crash** at bf3.exe+134E5F0, inside the game's own code (three times, all at scripted
  moments). The crash log now saves more to find it.
- **Only the M416 and the train pistol have hand support.** The shotgun picked up at the train's door
  falls back to the game's own hands.

Tried in the headset by the user, round by round; the offline tests pass. The in-game self-test
wasn't run (the user was in the headset).

### New
- **Free bare hands** after the interrogation (the user: free hands, but not in the opening and its
  QTEs): Blackburn's bare arms follow the controllers, lined up as the left glove of Rock and a Hard
  Place is (the bare arms are the gloves' rig: the right hand mirrored). On only once the game has left
  the view to the player for 3 s: no cutscene, no scripted turn, the aim found. The cuff round the right
  wrist goes with the forearm. The body, legs and sleeves and the game's depth-only copies (black arms
  and legs by the waist) are left out meanwhile. weapon.txt `barehands 0` leaves the game's own arms;
  `barehands learn 5` lines them up on the game's arms instead.
- **Wrists**: each forearm solved from its hand, a shoulder from the headset and an elbow (the same
  solver as the gloved left arm's): the hand bends at the wrist and the forearm stays on the arm's line,
  over a wider range than the gloves' (the user: "proper arm tracking behavior"). weapon.txt
  `barewrist 0` moves the forearm whole with the hand.
- Research switches: `pslog <pixel shader>` logs every draw using a shader (its code or this launch's
  pointer), with where its bones sit; `dump <count> <start>` now takes any draw by name.
  `tools\transcribe.ps1` roughly transcribes what's said in a recording.

### Known
- The chain and the open cuff hanging from the wrist are hidden for now: moved with the hand they
  jittered (set aside).
- Rock and a Hard Place's gloved arms don't have the wrist solver on both sides yet (to do there).

## 2026-10-31, afternoon: The Great Destroyer: no crash at the train, cutscenes you can look around in (stage: pre-alpha, experimental)

Tried by the user in The Great Destroyer. The in-game self-test wasn't run: on the moving train the
aim can't be found again (below); the offline tests pass.

### Fixed
- **The crash jumping onto the train** (four crashes, each at a different place in the game): after a
  cutscene or the jump into the train's section of the level, the mod kept writing your look angles
  where it had found them before, which by then held something else. While the game draws without the
  head's turn, nothing is written now, and the look angles are forgotten and looked for again after.
  The user then made it through the jump and through the train window.
- **Cutscenes turning the wrong way** (the user: "if I move it to the left, it goes to the right"):
  in the opening interrogation the game draws from its own camera, without the head's turn, but the
  picture went to the headset as if seen from the head. Such pictures are now handed over as drawn,
  kept still in the room, and the head looks about them. Black shows past the game's 100 degrees.
- **The game turning the view itself** (scripted moments, vehicles): the head's look angles were
  written over it every frame. Turned by the game more than 2 degrees in a frame, the mod lets it lead
  until it has left the view alone for 1.5 s. weapon.txt `scripted 0` writes through as before.

### New
- **A crash log**: a crash the game doesn't recover from is written to bf3vr.log ("CRASH?"): where,
  what it touched, the registers and the code addresses on the stack.

### Known
- On the moving train the aim isn't found again after the jump (the search only tests with the camera
  still): the view follows the head, the gun doesn't aim the game.

## 2026-10-31, midday: the left hand aims, the thumb wraps the magazine (stage: pre-alpha, experimental)

Both tried in the headset by the user and confirmed; the self-test passes.

### Changed
- **The left hand aims, the right hand levels** (the user: "the left hand needs to be the one that
  helps with the aiming… the right hand should be just the leveler"). With both hands on the rifle,
  the gun follows the line between the hands whenever that line points out ahead of the body (within
  70 degrees of its heading, fading out by 100; not more than 50-75 degrees down) and the hands are
  more than 3-8 cm apart. The right controller only takes over for a hand beside, below or behind the
  body, or turned back past the wrist. The easing, rate limit and coast from the morning stay. The
  first try made the gun point up when aiming far right: the hands came 9-12 cm apart there, and the
  old 10 cm limit handed the aim back to the right controller ("Fixed" after lowering it). weapon.txt
  `steer 35 65` returns to the morning's cone.
- **The magazine held round its back edge** (the user: "I just need the thumb to be really wrapping
  around that magazine"; they picked option A of three rendered grips, then "I love it" in the
  headset): the back edge in the palm, the thumb flat along the far side, angled forward, the fingers
  along the near side with their tips at the front edge. The thumb can now swing out and roll about
  its length (`handpose` thumbOut, thumbRoll).

## 2026-10-31, morning: the gun stays in your hands, no lens-flare ring, a steady grip (stage: pre-alpha, experimental)

From the user's headset session and videos this morning. The grip and wrist fixes were seen in the
headset ("both fixed"). The gun and the lens flare were then tried in the headset one test at a time,
and all six passed: two-handed aiming smooth with no jumps; the gun staying with the right hand while
the left wanders with the grip squeezed; settling back gently onto the handguard; no jump letting go;
the ring gone and the lens blobs kept; a relaxed left hand not grabbing or sticking (the grip reads
1.0 holding, about 0.2 let go).

### Fixed
- **The gun jumping to wrong places** (the user's video: the rifle lying across the body, swinging
  round at the face, dropping out of view). It happened only while the left hand "held" the handguard
  (the grip squeezed for 38 s): the gun then pointed from the right hand to the left wherever the left
  hand went, and switched in one jump. Now the left hand steers the gun only while the line between the
  hands is near where the right hand points it (fully within 35 degrees, not at all past 65) and the
  hands are more than 10-15 cm apart; the change eases in and out over a tenth of a second, a tracking
  jump of the left controller can't throw the gun across the view, a short loss of it changes nothing,
  and a hold taken on the way in follows the hand onto the handguard. The hold itself still lasts until
  the grip is let go. `src/steer.h`, with an offline test (`steertest.exe`, 19 checks, in the
  self-test). weapon.txt `steer 35 65` tries other angles; the log says once a second how far the hands
  strayed and what the left grip read, to tune them from.
- **The "crosshair" seen when hit** was the sun's lens flare: an aperture-shaped ring the game draws
  near the middle of the view when the sun is in sight (it came with the sun while being shot at). It's
  taken off; the dirty-lens blobs from the same flare stay (the user likes them). The game's shaders
  are now known by their code from one start to the next (`src/shaders.cpp`). weapon.txt `lensflare 1`
  keeps the ring.
- **A stretched, spiky glove while gripping**: the glove's blend onto the handguard (and the handle and
  magazine holds) turned about each joint, not about a point 1.2 m away.
- **Black patches on the left wrist**: the bare forearm's bones now move with the glove's own.
- **The camera following the right controller**: a stray F4 had flipped the aim's direction (saved).
  F2, F3, F4 and Scroll Lock now need Ctrl, and the log warns if the direction is flipped.

- **The game's own crosshair is gone** (the user: "I still see the crosshairs when I take damage"):
  four faint ticks round the middle of the view, hard to see in the mirror, caught in the headset's
  own pictures while being shot at. They are four HUD quads on a 128x64 compressed sheet nothing else
  in the HUD uses, now skipped (weapon.txt `crosshair 1` keeps them). Confirmed gone in the headset.
- **The left hand on the charging handle** refitted: the index and middle fingers open in a V round
  the handle's shaft, nothing through anything (checked independently). Confirmed in the headset
  ("came out perfect"), as was the right trigger finger.
- **The magazine in the left hand** refitted at the user's palm width: the thumb lies along its side
  instead of 11 mm inside it, the fingers round its front edge, the little finger under the base
  plate, and the hand closes on it the frame it's taken. Not yet seen in the headset.

### Notes
- The orange markers the user saw in a recording are only in recordings: OBS takes each frame before
  the mod takes them off. The headset's picture doesn't have them.
- weapon.txt `turnby 30` turns the view at once (finding the sun with nobody in the headset).

## 2026-10-31, overnight: a self-test, casings out of the port, the flap with the handle, a smooth glove, no crash in the aim search (stage: pre-alpha, experimental)

Since the last upload. Worked on overnight with nobody in the headset: a stand-in hand holds the
rifle while the controllers sleep, and a self-test checks what broke before after every build. The
flap was tested in the headset by the user before bed ("the flaps are great"); the rest by the
self-test and the mod's own pictures, not yet in the headset.

### New
- **Self-test** (`tools\selftest.ps1`), run after every build: the mod's parts came up, the look
  angles were found and held, the frame rate, the view staying still while the gun turns 20
  degrees, the game aiming where the gun points (its weapon camera against the yaw written), the
  stick turning the way the user confirmed, both eyes' HUD corners alike, no streaks, errors in the
  log, and the glove collision test. PASS/FAIL per line.
- **Glove collision test without the game** (`collidetest.exe`): 25 scripted hand paths at 72 Hz
  (resting, soft and hard slaps, sliding, turning the wrist, through the gun, tracking jumps)
  against the rifle's shape, checking penetration, passing through, jerks and felt slaps.
- **Stand-in hand** (weapon.txt `standin 1`): holds the rifle out in front while the right
  controller sleeps, so the gun, aim and effects can be tested with nobody in the headset; with the
  headset off the frame's work goes on headless. `standin 1 45` looks 45 degrees up (test shots into
  the sky only), more numbers turn the aim and move the hold. While the left controller sleeps too,
  a stand-in left hand rests under the handguard, palm up, to see the left glove and forearm.
- weapon.txt `hudskip 10-19 40`: those HUD draws of each frame left out, to tell which is which;
  `hudskiptex 64x32` those with a texture that size. `tail` now also logs each HUD draw's
  constants, textures and vertices.
- **The right glove's trigger finger pulls with the trigger**: the game's own grip curls the index
  further, up to 22 degrees with the trigger all the way in, in the gloves' colour pass and both
  depth passes. The right hand's finger bones were mapped from the game's meshes (`handpose`:
  `BendRightIndex`, checked offline with `handview hand=r`). weapon.txt `fingertest 1` shows it
  without firing. Not yet seen in the headset.
- **The enemies' orange markers are gone** (the user: they were the "crosshairs"; there is no centre
  crosshair in the game). Their draws can't be told from the blue squad and objective markers (one
  icon sheet, coloured inside the game's shader), so the picture is copied before the HUD is drawn,
  and at the end of the frame everything the HUD drew within about 40 pixels of a pixel it made more
  orange is put back as it was. The blue markers stay. It costs no measurable frame time (13.9 ms a
  frame with it and without). weapon.txt `orangemarkers 1` keeps them.
- **Spent casings come out of the gun's ejection port** (the user: "every time I shoot"): each
  casing is its own small draw whose world placement is in its instance data, so while firing that
  placement is copied on the graphics card and moved by a small compute shader the way the gun was
  moved from where the game holds it to the hand. Fully moved near the port, less as it flies off,
  not at all 0.8 m out, so casings lying on the ground stay where they fell. In the pictures the
  casings now start 3-4 cm from the port; before, they started about 20 cm off, where the game's
  own gun is. No measurable frame time (bursts at 15.4 and 15.7 ms a frame with it, 15.1 and 16.2
  without). weapon.txt `casings 0` leaves them where the game throws them; `casings 1 0.2 0.8` sets
  how near the port they're fully moved and how far out not at all. Not yet seen in the headset.
- **Magazines from a pouch at the pelvis, pushed into the M416 by hand** (the user: "physically
  picking up a magazine ... from the pelvis area and manually inserting it into the gun"). With the
  magazine out (X ejects it), or the bolt locked back on an empty one, a fresh squeeze of the left
  grip in front of the lower belly puts the gun's own magazine in the left glove. That's below the
  belly button and above the groin, placed from the headset, and nothing is drawn there.
  - Brought top first up under the magazine well, it's caught in a funnel below the well's mouth that
    straightens it as it's pushed. It slides only along the well, the glove with it.
  - It seats when pushed home (within 5 mm, two frames), and only then do the rounds go in, with the
    magazine's sound.
  - Let go of before that, it falls, or goes back in the pouch if let go there.
  - The hold in the glove was fitted against the meshes so no finger goes into the magazine.
  - Tested in the game with a scripted hand (pouch.txt `test 1`, `test 2`): taken, caught, seated,
    30 rounds in. Not yet in the headset.
  - X with the magazine out still puts one in for now; `xinsert 0` in build\pouch.txt turns that off.
    Holding X is still the game's reload.
  - Any other gun reloads with the game's own reload when the left hand squeezes at the pelvis
    (`anygun 0` turns that off).
  - `zone` in pouch.txt moves and sizes the pouch. Every squeeze near it is logged with where the hand
    was, to place it from the first session.
  - The design came from three independent designs and a judge; a rifle magazine never goes into the
    grenade launcher's firing state.
  - An offline test drives it with scripted hands at 72 Hz (`magtest.exe`, 50 checks, now in the
    self-test). It and a three-way review found 15 problems, all fixed:
    - a 6-degree turn of the wrist knocked the magazine off the well;
    - a one-frame tracking jump threw it out;
    - a one-frame loss of the right controller made it vanish;
    - it could be caught coming down through the receiver;
    - the other guns' pelvis reload could take the squeeze meant for the handguard;
    - a dropped magazine fell from rest instead of at the hand's speed;
    - a few smaller ones.
    These fixes are tested offline only: the game couldn't be restarted (Battlelog had signed out).
- `tools\launch.ps1` clicks Battlelog's LAUNCH CAMPAIGN when PLAY CAMPAIGN opens the campaign page.
- **The ACOG's reticle and red cable stand out more**: they're see-through, so they're drawn again on
  themselves (the reticle five more times, the cable three), the strongest of three levels the user
  compared in the headset. weapon.txt `scopeboost 12 2 129 1` tries other levels.
- weapon.txt `scopetrace`: three frames of the scope's draws logged, each with the bones it was
  drawn with, whether it moved with the gun, and once per part how it's drawn (blending, its pixel
  shader's constants and textures). `zoom 1` holds the game's zoom (to test the
  Stinger's lock-on, which only locks zoomed).
- Research notes in `docs\research\`: FrostbiteVR (what works there, what applies to BF3),
  the mission's weapons, a 6DoF head plan, ten ranked next steps.
- **Wrist movement, step 1 (the left hand)**: the left forearm is solved from the glove's hand and a
  shoulder estimated from the headset, so the glove bends at the wrist while the forearm keeps
  pointing at the elbow, and the forearm takes two thirds of the wrist's roll at the watch
  (`src/armik.h`; three designs and a judge). **Off until it has been seen in the headset**:
  `on` in build\arms.txt turns it on; no file, or `off`, draws the forearm exactly as before. `log 1`
  logs the wrist's readings once a second; `test move`, `test neutral`, `test bend` and `test drop`
  move, straighten, bend or remove the stand-in's left hand. Tested offline only (`armtest.exe`, 14
  checks, now in the self-test with an in-game row too); not yet run in the game.

### Changed
- **The ejection port's flap follows the charging handle**: pulled slowly it opens slowly, fully
  open 4 cm back, and it shuts with the handle as the spring takes it home.
- **The free left glove no longer jerks against the gun**: it was kept from a point 1.2 m from the
  hand, so small turns of the wrist threw it by centimetres, and its slide flipped direction on the
  bolt catch's edges. Now it's kept by the hand's middle, pushed out by all the spheres in the gun at
  once, and slides smoothly (turning the wrist while touching: 35 mm jerks before, about 1 mm now).
  A hard slap can't pass through the gun (its path is swept, stopping at the first touch).
- Muzzle flash research: its sprites were read back (`flashprobe`): flat quads placed through their
  own block of constants, not the view as tried before. Moving that block's first matrix with the
  gun (`flashmove 1`, off by default) applied only some of the time and the flash wasn't seen to
  move, so the flash still comes from where the game holds its gun.

### Fixed
- **The ACOG's dark lens circle, red cable and red dot floated in the sky**, moving with the gun
  (the user's video): they're drawn later in the frame than the rest of the gun, where the mod
  never learned where they sit on it, so they stayed where the game holds its own gun. They now
  take the scope body's place. Confirmed in the headset by the user ("it seems to work just fine
  now"). Two earlier attempts at it were taken out again: one moved world-space scope parts near
  the gun, which could have taken a squadmate's scope onto the player's gun; one kept a copy of
  every bone upload, which the scope never needed.
- **The hands slid about on the gun while sprinting**, and the gun could flip between two holds
  twice a second (the user's videos): the mod copied how the game's hands hold its gun every frame,
  sprint animation and all. Now it copies that only from the game's normal hold: not while
  sprinting (nor for a second after), and not while the game's hands are more than 3-4 cm off
  their usual grip (its other moves), unless both stay put elsewhere for 5 s of the game running (a
  pause or the rifle put away doesn't count; only the hand that's off takes the new hold). The
  first hold after loading is followed until both palms stay still for a second, and every draw of
  a frame copies the game's hands or keeps its own together. A log line every 10 s says how the
  hold was judged. Not yet tested with a sprint (the keyboard's didn't move the player there).
- **In some launches the right glove stayed at the game's hip instead of on the grip**: where the
  game's hands hold its gun was only learned when the gun was drawn before the arms in a view, and
  which comes first differs from launch to launch (in one tonight it learned only after a reload,
  2.5 minutes in). The arms' bones are now kept until the gun is drawn and learned then: in a launch
  where every view draws the arms first, the grip was learned 0.1 s after stereo started.
- **Black slivers could float between the hands** with the left hand off the gun (found by a code
  review): 15 small collar triangles mix the body and both arms, and the arms now fold into their
  forearms' middles while the body still folded between the wrists. The body folds onto the line
  between the arms' fold points again, where those triangles have no area.
- **The stand-in's left hand acted as a real one** (found by the review): with the headset off it
  could take a hold on the handguard or chamber a round with the controllers' last buttons. It's
  now only drawn. If the controllers failed to start, its first pose also stayed in the room.
- **Black spikes on the left forearm** below the watch (the user's picture): the bare forearm's far
  end was folded into the palm with an all-zero matrix, which made its stretched triangles black,
  and the depth passes' differently cut copy of them left more. The bare forearms now move whole
  with their hands, and the arms' hidden parts fold into the middle of the forearm, inside it.
  Checked with the stand-in's left hand; not yet seen in the headset.
- **Squeezing the right grip threw a grenade** (it was bound to the game's G): the right grip is for
  holding the gun; the grenade is unbound until it gets its own gesture.
- **The game could crash right after a load**: the look-angle search tried 24 of 163 matching
  places in memory when the game's yaw happened to be near zero. It now never tries when that many
  match, and turns the view a little to look again.
- The stand-in hand and the self-test: controllers aren't taken as tracked while input isn't
  focused (their old poses stayed).

### Known
- In the car ride at the mission's start the game turns the look itself (the seat's limits, the
  vehicle turning) and the mod writes its own back each frame: the picture follows the head, but
  the body doesn't turn with the vehicle yet, and turning the head turned the view the wrong way
  (the user). Needs a test in the headset before changing.
- The ammo counter reads one more than the gun holds.
- Looking along a forearm into its open elbow end shows a black disc (the depth pass's folded arm
  inside it); from the side nothing shows.
- To come (the user's list): the muzzle flash at the gun, wrist movement for the gloves, a pouch
  reload of their own for the other guns and the launchers.

## 2026-10-30, late night: aim, both hands on the gun, collisions, both eyes alike (stage: pre-alpha, experimental)

Since the last upload. The game aims where the gun points and the view stays put however the gun
moves, the left hand holds the gun, the free hand rests against the gun instead of passing through
it, and everything drawn over the picture is the same in both eyes. Tested in the headset by the
user ("they land there": the shots; the view no longer moves with the gun; the smooth turn the
right way) and by the mod's own pictures of both eyes in combat.

### New
- **Both hands on the gun**: squeeze the left grip near the handguard and the left hand holds it
  until the grip is let go (not on sway, not on a far swing). The gun points from the right hand to
  the left, and the game aims along it. The glove is the game's own left hand as its animation
  holds this gun (made for it, the grenade launcher included, so it doesn't clip), its fingers
  moving a little with the controller's, easing on and off the gun.
- **Collisions with the rifle**: the free left hand rests against the gun and slides along it
  instead of passing through, and slapping the bolt release counts when the glove touches it. The
  rifle's shape is a distance field built from its mesh dump by `gunshape.exe` (into
  `build\guns\m416.bin`; it's the game's model, so it isn't in the repository). The launcher, the
  stock and the scope aren't in it yet.
- **Walking with the left stick as an analog stick** (the game reads a virtual controller), where
  the head faces, not where the gun points.
- **Sharper picture**: 2160 pixels per eye.
- **God mode keeps the spare rounds up**, for testing the reloads over and over.
- Tools: `gunshape.exe` (the rifle's collision shape and the glove's collision spheres),
  `gripfit.exe` and `leverfit.exe` (the glove fitted on the gun from the mesh dumps),
  `tools\gunammo.ps1` (the gun's ammo state from outside), `tools\make.bat` (build only some
  targets, e.g. the tools while the game runs). weapon.txt: `tail` (one frame's draws onto the
  window, in order), `viewdiff`, `viewlog` (the view's turn each frame), `aimtest`.

### Fixed
- **Every shot froze the game**: the window is bigger than the monitor, so the mouse pointer sat on
  the taskbar's "Show desktop" corner and each fire click minimised everything. The pointer is now
  kept on the game's window.
- **The view moved with the gun, and the game aimed the other way**: BF3's look angle grows turning
  right, the headset's turning left. The old angle finder flipped it; the search that replaced it
  didn't. The flip is now built into the aim itself (the gun's turn and the stick's), the angle is
  set outright each frame, and the picture goes by the angle written.
- **Shots didn't go where the gun pointed**: recoil or a turn during the check that proves the
  look angles let a wrong pair through. The check now waits for a still camera, nudges both the
  yaw and the pitch each its own way, and needs the camera to follow both and come back.
- **The right eye smeared into streaks when suppressed** (seen as a blinding blur): BF3 drew the
  second eye as a split screen's right half, and its screen effects read the scene past its edge.
  The right eye is now drawn as the left one is and moved into place; the player's blood, damage
  tint and HUD go into both eyes.
- **Magazines held 59 or 88 rounds**: the game reloaded by itself on top of a hand reload. The
  game's count keeps one hidden round so it never runs dry, and the rifle's magazine is 30.
- The grip let go when the gun was swung far right or left, the free hand jittered against the
  gun, the gun shook aiming up past the game's pitch limit, and the reload sounds were off to the
  right: all fixed. The ejection port's cover swings shut between shots, and the black layer round
  the arms, glove and gun is gone.

### Known
- The ammo counter on the HUD shows one round more than the gun holds (the hidden round).
- The lever hand still clips the charging handle's shaft.
- The ACOG's reticle can float away from the scope.

## 2026-10-30, night: smooth turning and reloading by hand (stage: pre-alpha, experimental)

4 commits since the last upload. Turning is smooth, the rifle is reloaded by hand with the game's
own sounds, and the left glove keeps the user's line-up. Tested in the headset by the user
(turning: "super smooth"; the reloads, the cover and walking: "it seems okay").

### New
- **Reloading by hand** (the rifle): run dry, the bolt locks back and the gun won't fire. With a
  full magazine in, slap the bolt release on the left of the receiver (the flat-screen game's empty
  reload), or put the left hand on the charging handle, hold the left trigger, pull back and let
  go: the handle slides back with the hand and springs home. The ejection port's cover swings open
  on its hinge when the bolt moves. With free hands the left trigger works the handle instead of
  aiming down sights (the scope is looked through by holding the gun up to the eye).
- **The game's own reload sounds**: the magazine coming out, going in, and the bolt going home,
  recorded from the game's empty reload and played at the gun when the hands do the same. They
  follow bf3.exe's volume in Windows like the game. They aren't in the repository (they're the
  game's): `capture.exe` records them; the README says how.
- **The left glove's line-up** made on the test setup is built in, so a new install starts with
  the glove where the hand is.
- Tools: `sampler.exe` (where the game's threads spend their time, from outside), `capture.exe`
  (records what the PC plays, finds and cuts clips, lists app volumes), `playtest.exe` (plays a
  reload sound as the mod does), `anglescan.exe` (finds the look angles and pointer paths from
  outside the game).

### Fixed
- **Smooth turning**: every frame BF3 asked Windows for memory statistics, which took 11 ms with
  hundreds of processes running and dropped the game below the headset's 72 fps. The mod answers
  from a copy refreshed once a second: a steady 72 fps. The right stick's turn now goes into the
  look angle the mod writes each frame instead of the mouse, so each frame turns the same amount.
- **Walking backwards**: at a new checkpoint the pointer to the player's look angles led to other
  memory (the game's facing stopped following the head, so forward could walk backwards, and the
  mod wrote over a pointer there). The mod now finds the angles from the player's soldier at every
  life or checkpoint, writes only to an object of their type, and of those only to the one that
  keeps a small nudge.

### Known issues
- The ejection port's cover is slow between shots.
- The ACOG's reticle and lens tint sometimes vanish from the scope and float in the distance.
- A dark layer shows around the arms, glove and gun against bright light.
- The muzzle flash, its smoke and the casings come from where the game holds its own gun (the
  chest), not the drawn gun.
- The charging handle has no sound of its own (the M16's reloads never use it).
- The HUD is drawn once across both eyes (the minimap in the left eye, the ammo count in the right).

## 2026-10-30, evening: per-eye rendering and a real left hand (stage: pre-alpha, experimental)

2 commits since the last upload. The 3D is now made by the game itself, and the left glove has
working fingers. Tested in the headset by the user ("this is amazing... beautiful").

### New
- **Per-eye stereo** (the new default): BF3 draws both eyes itself every frame, from the same game
  state, each from its own camera half the eye distance from the middle of the head, so there is
  real depth everywhere and no halo. It uses a developer setting the retail game still has,
  `GameRenderSettings.SplitScreenTestViewCount`: set to 2, the game draws a second complete view
  beside the first. The mod hooks the function that builds the frame's views (found in BF3's
  decrypted code) and makes the two views the eyes, in a window twice as wide (3200×1600, each eye
  a square 1600×1600 half); each eye is shown its half. The approach FrostbiteVR takes for Bad
  Company 2, found already built into BF3. Depth 3D and the other methods stay on Scroll Lock.
- **The left glove's fingers** follow the controller: the left trigger curls the index finger, the
  grip the other three, the thumb on the stick folds the thumb in. All three make a fist; the
  grip alone, a pointing hand. Each finger bends at its own joints, measured from the glove's mesh;
  relaxed, the fingers are a little curved and apart. Three small cracks in the glove model that
  bending opened are closed.
- Tools: `handview.exe` (the glove's finger poses drawn without the game, with checks for
  clipping and the mesh's openings), `dumpimage.ps1` and `findcode.ps1` (BF3's decrypted code saved
  and searched, for `dumpbin` disassembly), `dwords.ps1` (memory as values), `alarm.ps1` (rings
  every speaker when a test is ready).

### Fixed
- In per-eye views the hands and gun looked giant: BF3 draws the first-person parts of both views
  from one camera with no eye offset, which reads as far away. The free hands and gun are now
  shifted per eye (the two views' first-person draws come in order, the left eye's first).
- In per-eye views the picture showed as a small square: the headset was told the game's own 55°
  for a 100° picture. It now gets the angle the views were really built with.

### Known issues
- Smooth turning with the stick stutters a little: about 70 fps against the headset's 72.
- The HUD is drawn once across both eyes (the minimap in the left eye, the ammo count in the right).
- With free hands off, the game's own arms and gun have no depth of their own.
- `[stereo] async_handover=1` silently stops the gun's FOV fix and free hands: keep it 0.
- A short piece of bare forearm shows under the left glove's cuff.

## 2026-10-30, later: free hands (stage: pre-alpha, experimental)

2 commits since the last upload. First of the milestones that make it feel like VR.

### New
- **Free hands** (Insert on/off, on by default): the gun is drawn in your right hand, pointing
  where the controller points and held where the game's own hand holds it, scope and stock
  included; the left glove follows the left controller, open when empty, closing as you squeeze
  the left grip; arms, sleeves and body are folded away. On the Steam Frame the left View button
  lines the glove up with your hand. Steady while walking and strafing (tested in the headset).
- `tools\videoframes.ps1`: frames from a screen recording, without ffmpeg.

### Fixed
- After the opening ride the mod could lose the game's camera: the game then drew its own 55°
  and the headset stretched it over 100° (zoomed, blurry, big gun and arms). The camera now stays
  found, and if it is ever lost the headset shows the angle the game really drew.
- A dropped magazine no longer follows you along the floor (it vanishes as it lands).

### Known issues
- Free hands know only the campaign's M16-type rifle; bullets leave from where the game holds
  its gun, not the drawn muzzle; no two-handed aiming yet.

## 2026-10-30: v0.1.0-pre-alpha (stage: pre-alpha, experimental)

First upload marked with a stage. 14 commits since the last upload.

### New
- **Depth 3D** (the default stereo): each game frame becomes both eyes, every pixel shifted by its
  distance from the game's depth buffer, so both eyes update every frame and head turns no longer
  double the picture. The gun and arms get their real depth back (the game draws them squeezed
  towards the eye and marks them in the stencil buffer). Tuning in `build\depth3d.txt`; Scroll
  Lock cycles depth 3D / hybrid / alternate eyes / mono / frozen.
- **Wide field of view** (100° by default, Delete / Page Up / Page Down): the campaign renders a
  fixed 55° whatever the menu says. The render and cull views are widened, and the gun and arms'
  own projection is rescaled so they keep their real size.
- **God mode** (End, on by default): keeps the health of the soldier in the game's own server,
  which decides deaths. Scripted deaths still happen.
- **Bodies stay** (`[world] corpse_seconds`, 600 on the test setup): dead soldiers lie as long as
  that instead of the game's 15 s.
- **Magazine eject** on X (the campaign's M16-type rifle): the magazine drops out of the gun,
  tumbles and vanishes at the floor; its rounds go back to the spare ones, one stays in the
  chamber. X again puts a new one in; holding X is the game's own reload. The gun doesn't fire
  with the magazine out or one round left.
- **Steam Frame controllers**: their own SteamVR profile is used, so the buttons are where the
  Frame has them (A, B, X, Y on the right hand). Before, SteamVR guessed and put crouch on X.
- **Quick start** in the README, and `tools\selfcheck.ps1`, which confirms from the log that every
  part of the mod came up.

### Changed
- The picture no longer sways with the hand: the view turn is read from each camera the game
  builds.
- Faster: the research hooks are off by default (about +11 fps), the scan for the gun's projection
  skips upload sizes that stopped matching (about 1 ms a frame), the desktop window no longer
  waits for the monitor.
- The hands test reads its direction from `build\hands.txt`.

### Removed
- The old health finders (god mode finds the health itself now).

### Tools added
Memory research for the campaign (run with the 32-bit PowerShell): find and set values
(`findints`, `pokeint`, `pokeabs`, `findfloat`, `findhud`), pointer paths (`pathto`, `findref`),
the game's type tables (`fields`, `owner`), the server's soldiers and bodies (`soldiers`,
`corpses`). Pictures: `eyebmp` (saved eyes), `weapontest`, `fpmap`, `stencilbox`, `huntstep`.

### Known issues
- The head's position doesn't move the view yet (no lean or duck), and the gun is fixed to the
  view: it only points where the controller points.
- Only the M16-type rifle's magazine is known; the SMAW and the grenade launcher make aiming go
  wrong.
- The crosshair stays in the middle of the view, and HUD text takes the depth of what's behind it.
- Around near things against far ones the 3D can show a soft halo.
