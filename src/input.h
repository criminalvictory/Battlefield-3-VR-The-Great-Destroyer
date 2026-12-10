#pragma once
#include <openxr/openxr.h>

#include "tracking.h"

namespace input {

// SteamVR's extension for the Steam Frame's controllers; enabled when the runtime offers it.
constexpr const char* kFrameControllerExtension = "XR_VALVE_frame_controller_interaction";

// Creates the controller actions and suggests bindings for the common controller profiles
// (SteamVR maps them onto any controller, Steam Frame included). Call once after the session is
// created. Returns false if controllers can't be used; the mod still works without them.
bool Init(XrInstance instance, XrSession session);
// The other controllers' profiles' extensions the instance enabled (xrprofiles.h's kExtensions, as bits by their index), before Init: a profile
// whose extension isn't among them is left out (the HP Reverb G2's, the Vive Cosmos', the Vive Focus 3's, the Pico 4's).
void SetProfileExtensions(unsigned enabled);

// Once per frame: reads the controllers, locates the right-hand aim pose in space, and turns
// buttons and sticks into keyboard/mouse input for BF3 (only while its window has focus).
void Sync(XrSession session, XrSpace space, XrTime time);
// Lets go of everything held down for the game: for when Sync won't be running (the session stopped, a frame not begun, SteamVR gone). lost: the
// session is gone for good (xr_runtime.cpp's g_failed, or a call's XR_ERROR_SESSION_LOST or XR_ERROR_INSTANCE_LOST with no loss event, xrPollEvent's
// too with the session stopped: inputrules::SessionLoss; Sync's own xrSyncActions taken in here too): nothing kept then, not even the right stick's
// crouch-and-hold that's kept with bf3 in front while the session can come back (stance::KeepClutch). The lone releases go on meanwhile (the mouse
// buttons', and a key's whose release Windows refused).
void LetGo(bool lost);
// As bf3's process ends (dllmain.cpp's DLL_PROCESS_DETACH) or crashes (its crash filter, before the crash is handed on): every key and mouse button
// the mod has down for the game let go (Windows keeps an injected key down after the process is gone): every key SendKey sent down and not up
// (heldkeys.h: the player's own key for each action, as it went), whoever held it, and each mouse button down or whose release Windows refused.
// Plain SendInput, nothing else: safe in a crash's filter. From then on no key or mouse button of the mod's goes down (a crash's other threads run
// on till the process ends); KeysBack opens them again, for a crash the game's own crash filter took and played on from.
void LetGoAtExit();
void KeysBack();
// Each frame (xr_runtime.cpp): the game's scripted moment as the mod sees it, for the quick-time events on the grips (qte.h): cutscene, the game
// draws from its own camera; turn, it turns the look yaw itself (aim::Scripted); turnArmed, that turn began with a gun in hand (aim::ScriptedArmed).
// In one (a cutscene's camera, or a turn begun with no gun in hand) a fresh squeeze of either grip holds E, F, Space, Z and both mouse buttons
// down till it's let go or the moment is over; Sync takes it the next frame.
void SetScripted(bool cutscene, bool turn, bool turnArmed);
// weapon.txt "qte 0/1/2": the grips' answer to quick-time events: 0 none; 1 version 1, the above; 2 (the default) version 2: a fresh squeeze of
// either grip presses exactly the keys the game's live input triggers await (qtewatch.cpp), tapped or held as each trigger reads its input.
void SetQte(int version);
// weapon.txt "qtemash 0/1": version 2's tapped keys again every 130 ms while the grip stays squeezed (1, the default) or once a squeeze (0).
void SetQteMash(bool on);
// One owner per squeeze (qte.h, the audit of 2026-11-19), from Sync for hands.cpp, which runs after it the same frame (render thread):
// QteOwns: that grip's squeeze is the quick-time event's (version 2's press, from its first frame, or from a press owed to it for the key-up gap, till
// that grip is let go under 0.4; both grips while a fist fight runs): the hands take nothing with it (no draw, magazine, handguard, door, gun off the
// floor). In play a hand that carries something (hands::HoldsSomething: a magazine, a round, the handle... never the gun's own holds) never answers a
// key, so it is never one of these there.
bool QteOwns(int hand);
// A quick-time key awaited in play (a single trigger: no scripted moment, no fight's prompt): no let-go drops a gun meanwhile (the gun's pistol-grip
// hand and the front hand disarmed, as in a scripted moment: a player answering with the gun's own grip would drop it otherwise). For 10 s of the key
// at most (qte::KeyKeepsGun: a trigger left live in free play never keeps a gun from being dropped for good; said as it passes).
bool QteKeyInPlay();
// A fist fight runs (its prompt up, or one within 6 s with a fight still read: qte::FightStep): the hands are held still as in a scripted moment
// (xr_runtime.cpp's hands::SetScripted), both grips the fight's.
bool QteFightLive();
// Any quick-time trigger live (a fist fight's six from its Start, between its prompts too; a single's), a key awaited however long, a fight's prompt or
// run, or a frame the fights couldn't be read (version 2's step): hands.cpp's grip taps no use key meanwhile (usepoint.h's TapBar::kQuickTime). Any thread.
bool QteAnyLive();
// The game draws from its own camera (SetScripted's cutscene, as xr_runtime.cpp last gave it): hands.cpp's prompt by grip takes no grip held from
// before then, nor one held through it (usepoint.h's Frame::cutscene). Any thread.
bool InCutscene();
// weapon.txt "qtefight 0/1": a fist fight's open prompt read from its prefab's gates (1, the default: qtefight.h), its one key pressed alone and every
// other quick-time key the mod would send held up while it's open; 0: a fight's six quick-time triggers press nothing (never all six at once).
void SetQteFight(bool on);
// weapon.txt "qtegrips 0/1" (qte.h's rules of 2026-12-02 from Uprising's run; 0, the default, as before, bit for bit, till the game proves them:
// docs/research/qte-grips.md): 1: play's own keys riding along in a scripted moment (a fire check's Fire) never pressed by the grips, so a grip held
// from before presses the quick-time event's own key (the van's second push); a grip the event owns set free once its hand has gone unseen a second,
// or half a second with the event over, counted frame by frame (the event's again if its hand comes back still squeezed), stepped with the headset out
// of focus too, the trigger list read on there (the school gate); hands.cpp says a prompt's squeeze refused for being the event's. QteGrips: as set.
// Any thread.
void SetQteGrips(bool on);
bool QteGrips();
// weapon.txt "qtetest 1.5": a test: the left grip as let go for 0.3 s, then squeezed that many seconds, by the same rules (it presses only in a
// scripted moment); with nobody in the headset too, with the stand-in on and the game in front. 0 stops it. With version 2: for that many
// seconds the grip is let go, and squeezed from 0.3 s after the game awaits a key until it awaits none. "qtetest 600 held" (heldThroughout):
// squeezed the whole time from 0.3 s on instead, through every prompt and between them, as a player holding a grip (qte::TestHeld).
void StartQteTest(float seconds, bool heldThroughout = false);
// The knife's prompts on the game's Fire (knifeprompt.h: Uprising's stab at the bazaar door, Night Shift's stairs guard): weapon.txt "knifeprompt 0/1"
// (1, the default: with the knife or the machete up, either grip taps Fire once, a squeeze after the prompt came at once, one held already 0.15 s on;
// 0: the trigger alone, as before).
void SetKnifePrompt(bool on);
// weapon.txt "knifetest 60": a test: the left grip let go, and squeezed from 0.3 s after the grips may answer a prompt on Fire until they may not, for
// that many seconds, with nobody in the headset too (the stand-in on, the game in front); "knifetest 60 held" (heldThroughout): held the whole test from
// 0.3 s on (a grip held as the prompt comes: taken as held, its tap 0.15 s on, once); "knifetest 60 swing" (bySwing): a test swing of the right hand
// instead of the grip, 0.3 s after a prompt on Fire may be answered (once a prompt), and every 1.5 s with the knife up and no such prompt (the knife's
// own attack, with "knifeswing 2"). 0 stops it.
void StartKnifeTest(float seconds, bool heldThroughout = false, bool bySwing = false);
// weapon.txt "knifeswing 0/1/2 [m/s]" (knifeswing.h): a fast swing of the knife's hand presses nothing (0, the default), answers the prompts on Fire as
// a grip's squeeze does (1), or also presses the knife's own attack in play (2); its speed (m/s, 1.2-5.0; 2.0 by default). Each move of the knife's hand
// is said as it ends while it isn't 0 (the measuring session's numbers).
void SetKnifeSwing(int mode, float metresPerSecond);
// The knife at the rib cage (hands.cpp, knifehip.h): its key held as a pick's (slotkeys.h's keys: 6 the knife, 1, 2 or 4 the gun it came out from or the
// one drawn at its shoulder with the knife up), never one of the user's picks; what: the line's words for it ("the knife at its holster", "the knife's
// put-back", "a gun drawn at its shoulder with the knife up"). False: no key (bf3 not in front, the grenade launcher's shot under way, no key for it).
// Render thread.
bool KnifeKey(int key, int slot, bool toKnife, const char* what = nullptr);
// When the mod last held key 6 (the knife's: B, the rib's draw; GetTickCount64 ms, 0 never): knifehip's "came by a key of the mod's". Any thread.
unsigned long long KnifeKeyAt();
// The knife's prompt on Fire may be answered now (knifeprompt.h's live: the game targets it, the knife up, nothing barring the grips), as Sync last
// stepped it. Render thread.
bool KnifePromptLive();
// A pick's key still down (the D-pad's, Y held's, holsters', B's, the knife's) or the grenade launcher's shot under way. Render thread.
bool PickBusy();
// A quick-time key awaited this frame (version 2: a live trigger's key or a fight's prompt up; version 1: its scripted moment), as Sync last read it.
bool QteKeyAwaited();
// weapon.txt "slotkeys 0/1": B on the right hand (slotkeys.h): 1 tapped, the knife (slot 7, key 6); held 0.7 s, the claymore (slot 4, key 3); again
// with that one up, the gun before. 0 (the default): B does nothing, as before.
void SetSlotKeys(bool on);
// weapon.txt "pausebutton 0/1" (pausemenu.h): B held 1.5 s taps Escape, the game's pause menu (held again, closes it), on every controller with a B (the
// Steam Frame, Quest 3 and 2, the Index, the Touch layout's others), sent only with bf3 in front, never in a quick-time event, at a prompt or in a scripted
// scene, nor with a Ctrl, Alt or Windows key down (the real crouch's Left Ctrl: Ctrl+Esc is Windows' Start menu). 1 (the default): on; 0: B held does
// nothing.
void SetPauseButton(bool on);

// The right controller's aim pose from the last Sync, if it's being tracked.
bool AimPose(XrPosef& out);
// The left controller's aim pose from the last Sync while the knife is the left hand's (hands::KnifeHand 0: drawn or taken there at the rib cage,
// weapon.txt "knifehip", on by default) and that aim is tracked (its own aim pose, else from its grip by the right's learned aim-to-grip, mirrored):
// the game aims with it then, so the knife's own attack goes where the hand that has it points. False otherwise (the right controller's, as ever).
bool KnifeAimPose(XrPosef& out);

// A hand's grip pose (0 left, 1 right) from the last Sync, in the same space, if it's tracked.
bool HandPose(int hand, XrPosef& out);
// Its pose follows its own reading as the runtime gave it: not held where it was through a moment out of sight, nor within 3 frames of a jump taken
// out (weapon.txt "steadyhands"; the jump's fade after it still runs); with the steadying off, whenever it's tracked.
bool HandSettled(int hand);
// Its controller's own speed (m/s) and turn (rad/s, 0 if not given), in that space, as the runtime gives them from its motion sensors: false if it doesn't.
bool HandVelocity(int hand, float* linear, float* angular);
// Its controller's tracking record as the last Sync left it (tracking.h): seen, guessed by the runtime or no place, read raw (not HandPose's 0.5 s hold
// of a hand lost for a moment); where and when it was last seen and its speed then; the runtime's last guess; "not watched" with the headset off or
// out of focus. Also the reach test's "Tracking:" lines. A copy; false for another hand. Render thread.
bool TrackingOf(int hand, tracking::Record& out);
// A buzz in that hand's controller (0 left, 1 right): amplitude 0-1, seconds, hertz (0: the runtime's own). Render thread (the session's).
// Nothing when the haptics weren't bound (a profile that refused them) or the session isn't focused. A new one replaces one still going.
void Buzz(int side, float amplitude, float seconds, float hertz = 0.0f);
// Holsters' draw (hands.cpp): the game's own switch to that slot by its key, held as a pick's (0 key 1, 1 key 2, 5 key 4; ammo::Picked told); false: no key (another
// slot, bf3 not in front, the grenade launcher's shot under way). Not a pick (LastPickAt stays); Y held's toggle then gives the other gun. Render thread.
bool SelectSlot(int slot);
// Grenades by hand (grenades.cpp): the game's own grenade throw (the player's own key for "throw a grenade", G by default) down or up. Down only with
// bf3 in front and a key for it in the game's controls (false otherwise: nothing sent); a press of it held at most 2 s, let go with bf3 out of front
// too (ReleaseAll), and at bf3's end with every key of the mod's (heldkeys.h). by: what presses it, for the fights' guard's line. Render thread.
bool GrenadeKey(bool down, const char* by);
// A scripted prompt's own key for a hand's use of it (hands.cpp, only where the game's own use isn't as read: pickups::UseByKey): R for the reload's
// action (the AT4's hand-over: pickups::kUseReload) held 300 ms, with no gun in either hand (R with one is its reload); E for the interact's (a door:
// pickups::kUseInteract) held 200 ms through the use button's own mapping (the player's key for use, as Y presses it) at the next Sync. False for
// another action, a gun in a hand (R), bf3 not in front, or the key down already. why: the words for its line (by default the game's use not as read;
// hands.cpp's scripted moment: its key, the game's input deciding). Render thread.
bool TapPromptKey(int action, const char* why = nullptr);
// The grip as the interact button (hands.cpp's "Interact:" lines, usepoint.h's Out::tap): a free hand's click with no prompt the mod sees (a vehicle's
// entry, "press E to enter") presses the player's own key for use as Y does, through the use button's own mapping, held inputrules::kUseTapMs at the next
// Sync. False, with whyNot (inputrules::UseTapWord), when bf3 isn't in front, in a gun's seat, with no key for use, the key down already (Y) or the last
// tap still held or just let go. key: the key's name for the line ("E"). Render thread.
bool TapInteract(const char* why, const char** whyNot = nullptr, char* key = nullptr, size_t keySize = 0);
// The player's soldier on foot as the last pose read had it (WatchPose, poseread.h): 1 its object a ClientSoldierEntity, 0 another object (a vehicle's or a
// gun's seat), -1 not known (its pose's code not as read this run, or no soldier). Any thread.
int OnFoot();
// The player's own character's physics entity (the pose read's: ClientSoldierEntity +0x164, proved by its vtable, whether or not its poses read right:
// poseread.h), 0 not read: the knife's real swing passes it by, and strikes no character while it's 0 (knifestrike.h). A swing's speed (knifeswing.h's
// kOn as weapon.txt "knifeswing" sets it, m/s). Any thread.
uint32_t PlayerPhysics();
float KnifeSwingSpeed();
// The user's last pick, never SelectSlot's (GetTickCount64 ms, 0 none): the D-pad, Touch's menu, Y held, X held's R for a pickup each frame; *slot 0, 1, 5, -1 X held's; *picks counts.
unsigned long long LastPickAt(int* slot = nullptr, unsigned* picks = nullptr);

// The stand-in hand (weapon.txt "standin 1"): each frame after Sync, with the head's pose. While
// it's on and the right controller isn't tracked, AimPose and HandPose(1) give a right hand holding
// the rifle out in front, aimed where the head looks, to test the gun with nobody in the headset.
// pitchDegrees ("standin 1 45"): with the headset asleep (headless frames), the head looks that far
// up, so test shots go into the sky.
// yawDegrees ("standin 1 45 25"): the gun aims that far right of the head (to see its side).
// shift ("standin 1 45 0 -0.25 -0.15 0"): the hold moved (right, up, back; metres).
void SetStandIn(bool on, float pitchDegrees = 0.0f, float yawDegrees = 0.0f, const float* shift = nullptr);
void SetStandInUp(float degrees);
float StandInPitch();  // radians
// weapon.txt "zoom 1": the game's zoom (right mouse) held while it's set.
void SetZoomHold(bool on);
// weapon.txt "steadyhands 0": the controllers' tracking jumps left in.
void SetSteadyHands(bool on);
// weapon.txt "forcehand 1": a test: the stand-in hand holds the gun even with the right controller awake.
void SetForceHand(bool on);
// Sprint is held (the left stick's click), or was let go of less than a second ago: the game's
// hands hold its gun differently then (skin.cpp doesn't copy them). Prone too, and just after the stance changes (the game's, read; else the stick's).
bool Sprinting();
// Each frame, headset on or off: the grenade launcher under the rifle's shot (its pick, fire and the rifle back), with the game in front.
void UpdateM320();
// Each frame, headset on or off (xr_runtime.cpp's frame, before the headset's): the player's soldier's pose read from the game (poseread.h: its
// constants borne out once, in a level), its changes said in the log ("Stance: the game's pose: crouched (was standing)"); the right stick's crouch
// and prone act on it (stance.h). Render thread.
void WatchPose();
// The game's eye above the soldier's feet in the game's pose (as the mod last put it when that isn't read; 1.6 m standing, 1.0 crouched, 0.3 prone):
// where a dropped thing's floor is till the real one's known.
float StanceEyeHeight();
// That stance: 0 standing, 1 crouched, 2 prone.
int StanceIndex();
// The soldier's body's own pose as the game read this frame has it (poseread.h's +0x7C), settled (no change under way: +0x80 the same, its time run
// out): 0 standing, 1 crouched, 2 prone; -1 not read (no soldier, a bf3.exe not as read) or changing. Where his eye is that pose's height over his feet
// for sure: the floor he stands on kept from it where the rays see none (ground.h, stood.h), never from a belief. Render thread.
int BodyPose();
// weapon.txt "m320shot": as a pull of the left trigger with the hand on the launcher's grip (a test).
void TestM320Shot();
// The game's own reload of the grenade launcher under way (picked to be reloaded, R held): the reload by hand stands aside (m320.h Frame::gameReload).
bool M320GameReloading();
// Its shot or game reload under way from the pull (picked, firing, reloading, the rifle coming back): the wrist's flick doesn't open it then (m320.h Frame::shotUnderway).
bool M320ShotUnderway();
// One more each time the grenade launcher's round left (UpdateM320Shot's "fired"). Any thread.
unsigned M320Fired();
// How far the right trigger is pulled (0-1): the glove's trigger finger follows it.
float RightTrigger();
// weapon.txt "fingertest 1": the trigger finger drawn as if pulled that far (nothing fires).
void SetTriggerTest(float pull);
// A film round's trigger (build\freehands.txt "test N", hands.cpp's scripted hands) for a hand it moves (0 left, 1 right), each frame it
// moves it: how far it's pulled (0-1). With nobody in the headset no buttons are read, so this alone then works the game's fire button, by
// the rules a controller's pull goes by (the hand on the rifle's pistol grip fires it: hands::FireHand); a frame without it is that trigger
// let go. Only with the stand-in on (weapon.txt "standin 1") and the game in front; with the headset's session focused (awake on its sensor, nobody
// in it) only while the stand-in holds the gun with neither controller tracked and weapon.txt "forceheadless 1" on (inputrules::FilmPullFocusedOff):
// the real triggers otherwise. Its real rounds only as asked for and into the ground (inputrules::FilmRoundRefused: the look written 45 degrees down).
void SetFilmTrigger(int hand, float pull);
// weapon.txt "filmtrigger 2 1 3": a film's pulls of a trigger (0 left, 1 right; the right by default), held 2 s each, 3 of them (1 by default),
// 0.6 s let go between, given as SetFilmTrigger's each frame: the same fire button by the same rules (the trigger's stop at an empty magazine
// included). Only with the stand-in on and the look the mod last wrote 45 degrees down or more (real rounds, what they follow:
// inputrules::FilmPullHeldOff; the stand-in's gun sits above its head); held off without it, dropped after 10 s of that or once its pulls have
// begun; "filmtrigger 0" stops it. Each pull said. With the session focused, only as SetFilmTrigger's (neither controller tracked, forceheadless 1).
void StartFilmPull(float seconds, int hand, int pulls);
// weapon.txt "xhold 2": a test's X held that long (0.05-30 s), X as read through the mod's own X-held path (its tap, its hold at 0.6 s: R, a prompt on
// the reload key used, the game's reload; its let-go), only with the stand-in on, neither controller tracked and the game in front
// (inputrules::StepXHold); cut short otherwise, let go with nothing tapped. "xhold 0" stops it; a read while it holds leaves its end as it was.
void StartXHold(float seconds);
// weapon.txt "pickpress launcher|rifle|swap|y" (word: what follows the word): one press of that pick at the next frame through the buttons' own
// handler, its refusals too (none in a gun's seat, none while the gun lies on the ground), only with the stand-in on, neither controller tracked and the
// game in front (xhold's rules), refused and said otherwise. A test of the in-game runbook (docs/research/javelin.md): written once and taken out.
void StartPickPress(const char* word);
void StandIn(const XrPosef& head);
bool StandingIn();
// The stand-in's left hand this frame (the left controller asleep too): a pose like HandPose(0)'s,
// under the handguard, only to be drawn; HandPose(0) doesn't give it.
bool StandInLeftPose(XrPosef& out);
// The stand-in is switched on (weapon.txt "standin 1"), whether or not it holds the gun now.
bool StandInOn();

// The left glove's fingers: how far the grip is squeezed (0-1, the middle, ring and little
// fingers), how far the trigger is pulled (0-1, the index finger), and the thumb resting on the
// stick. All three: a fist.
float LeftSqueeze();
float LeftTrigger();
bool LeftThumbOnStick();
// The same by hand (0 left, 1 right), for free hands: each hand's own grip and trigger hold or let go of the gun.
// How far that hand's grip is squeezed (0-1); Squeeze(0) == LeftSqueeze().
float Squeeze(int hand);
// Its grip was read this frame: the headset's session focused (the sync worked) and its action active (bound,
// the controller awake), whether or not BF3 has focus. False: nothing is known of it, so it must never count as a let-go.
bool SqueezeRead(int hand);
// How far its trigger is pulled (0-1), read before the focus check.
float Trigger(int hand);
// Its thumb resting on the stick; ThumbOnStick(0) == LeftThumbOnStick().
bool ThumbOnStick(int hand);
// The aim pose that hand's controller would give for this grip pose: 1 the learned aim-to-grip (build\standin.txt),
// 0 the same mirrored across x (exact for mirror-image controllers). False before it's known.
bool AimFromGrip(int hand, const XrPosef& grip, XrPosef& aim);
// The game's own reload (R, held for X held): 0 while R is held, else the ms since it was let go; ~0ULL never.
unsigned long long GameReloadSince();
// X held's R for the game's own pickup (nothing in the hands, a dropped gun near): 0 while it's held, else the ms since it was let go; ~0ULL never.
// Holsters: a take the game makes with it is X held's (hands.cpp's key once R is let go), never one of another of the game's takes.
unsigned long long PickupRSince();
// X held's R for a scripted prompt on the reload key (the roof's AT4: the game's own use of it): ms since it was pressed; ~0ULL never. hands.cpp takes
// the gun the scene gives within its window for the prompt's gift (where a gun that lay on the ground when the gift took its slot lay).
unsigned long long PromptRSince();
// The left View button (Steam Frame) was pressed since the last call: line up the left glove.
bool TakeCalibratePress();

// X tapped (F16 from tools/drawhunt.ps1 does the same): the magazine out, dropping to the floor,
// or with it out a new one in. With a gun the mod doesn't know the magazine of, the game's reload.
// fromScript (F16): with the magazine out it always puts one in, whatever pouch.txt "xinsert" says.
void MagazineTap(bool fromScript = false);
// A tap with the magazine out puts none in (it's taken over the left shoulder and pushed in by hand:
// hands.cpp; pouch.txt "xinsert 1" brings the tap back); holding X is still the game's reload.
void SetTapInsert(bool on);

// F17 (from tools/drawhunt.ps1): for 3 s, turns the way the right stick held all the way does,
// to measure how even the turn is without the controller.
void StartTurnTest();
// Once per frame, after Sync: the smooth turn from the right stick (or the F17 test), only while
// BF3 has focus. direct: the frame's turn is taken with TakeTurn and written into the look yaw
// with the head's (aim.cpp), which the picture follows; otherwise a thread moves the mouse. In a
// gun's seat (mountseat.h) always the first, whatever direct says (mountgun::RouteStick).
void UpdateTurn(bool direct);
// The direct turn since the last call: radians, left positive ([controllers] turn_degrees).
float TakeTurn();
// The right stick's click held 2.5 s since the last call: the view is to be recentered (as F9).
bool TakeRecenter();
// weapon.txt "turnby 30": the view turned that many degrees at once, right positive (to find the
// sun for the lens flare with nobody in the headset).
void TurnBy(float degrees);
// Each frame: how far the head is turned from the way the game faces (radians, left positive).
// The left stick walks where the head faces, so it's turned by this into the game's frame.
void SetMoveTurn(float radians);
// The turn's evenness from frame to frame, logged once a second while the stick turns: which 0 =
// the yaw of the game's own camera as built, 1 = the yaw shown. Radians.
void NoteTurnStep(int which, float yaw);

}
