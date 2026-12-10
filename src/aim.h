#pragma once

namespace aim {

// Head or controller tracking by way of the player's look angles: each stereo frame, the change
// in yaw since the last frame is added (the mouse turns the body too), and pitch is set outright.
// BF3 then turns, culls, renders and aims from them itself.
// headYaw: radians, turning left is positive. headPitch: radians, looking up is positive.
// turn: the right stick's smooth turn for this frame (radians, left positive), added with it.
// False while the angles aren't known: they're looked for from the player's soldier (each new
// life or checkpoint) in the background, and nothing is written until then.
// body: the picture's body yaw, the game yaw the room's straight ahead shows (radians, the look yaw's sense;
// xr_runtime.cpp), or nullptr. Wherever the look yaw starts again (the angles found, a scripted moment over,
// mouse aim after a pause or a cutscene) it starts from there, so the view goes on and the game's camera turns
// to the gun.
bool Update(float headYaw, float headPitch, float turn = 0.0f, const float* body = nullptr);

// Forget the last head angles (mode switch, recenter), so the next Update doesn't jump: it starts
// again from the game's own yaw (a recenter turns the hand and the head together). No hand-over of the jumps': a
// scripted turn just after is a scene's as before (the runtime's menu is told by NoteFocus; aimrules.h JudgeJump).
void Reset();

// Each frame before Update: whether the VR session is focused (the game has the controllers). A change is a hand-over (the runtime's own menu
// opening or closing), and with the session out of focus after it has been focused this launch (the menu up) no jump of the game's look yaw is a
// scripted moment: put back (aimrules.h JudgeJump; the owner's 117.9 and 166.5 degree misreads of 2026-12-02).
void NoteFocus(bool focused);

// Drops the look angles found, so they're looked for again: after the game drew from its own camera (a
// cutscene, the jump onto the train in The Great Destroyer; unturned, or a scripted camera turned to the
// head), the place they were found can hold something else, and writing there crashed the game 2 s after
// the jump (2026-10-31). why: the log's reason when it isn't a cutscene (a gun's seat: mountseat.h), nullptr for a cutscene's.
void Forget(const char* why = nullptr);

// weapon.txt "mouseaim 0/1": the view steered with the mouse while the look angles aren't found (on by default).
void SetMouseAim(bool on);

// weapon.txt "aimfind 0/1" (aim.cpp, src/aimrules.h): the search matching the camera at each window of its walk, one hold of mouse aim a pass, a pair
// proved as it is after its wait, what proved itself kept per soldier with the take it came after, the pass by the pitch alone held at most 0.6 s a
// search; mouse aim's last step; a level view not turned while mouse aim steers; the pitch limits learned only where the game left the yaw alone,
// forgotten at each find and tried again. On by default; 0: all as before. Logged when it changes.
void SetFind(bool on);

// weapon.txt "lookresume 0/1": the look angles written up to a cutscene kept through it and written again at its end, taken up once the game's camera is
// seen following those writes (aim.cpp's ResumeFrame, src/lookresume.h; undone and looked for as before if not); 0: looked for from nothing after every
// scene, as before. On by default. Logged when it changes.
void SetResume(bool on);
// Each stereo picture (xr_runtime.cpp, before Update): whether it has a scene's own evidence (g_sceneRaw). The look kept through a scene is written again
// only after lookresume::kCalmPictures pictures without.
void NoteScene(bool raw);

// True while this frame's mouse aim held its corrections for the search's nudge of a candidate: the game's
// facing then keeps the stick's turn but not the hand's (xr_runtime.cpp turns the walk from where it was).
bool Nudging();

// Whether the game is turning the look yaw itself (a scripted moment): nothing written meanwhile.
bool Scripted();
// ... and that moment began with a gun in hand: perhaps none at all, but the game reading a look slot nothing writes (input.cpp's quick-time
// events take no squeeze for a prompt's answer then).
bool ScriptedArmed();

// weapon.txt "scripted 0/1": whether a scripted moment (the game turning the look yaw itself) stops the
// writes until it's over (on by default; aim.cpp).
void SetScriptedFollow(bool on);

// weapon.txt "aimtest 20": for 2 s from 1 s after, TestTurn() is that many degrees (radians), added
// to the hand's yaw, to check the view's turn without moving the controllers.
void StartTest(float degrees);
float TestTurn();

// The player's look yaw as BF3 stores it (radians, atan2(x, -z) of the camera's backwards row),
// and which way it moves for a controller turn to the left (+1 or -1). False if unreadable.
bool LookYaw(float& radians, float& sign);
// Whether LookYaw's yaw is the look angles as written (found, the game facing the yaw written), not mouse aim's steering toward them while they aren't
// found (the game's view turned by the mouse, which it may not follow at once or at all): xr_runtime.cpp's walk goes by the game's own facing then
// (walkturn.h). Render thread.
bool LookWritten();

// The look angles as Update last wrote them (radians as the game stores them: yaw 0 to 2 pi, growing turning right; pitch up positive). False
// before any write, and while none is written (mouse aim, a scripted moment, the angles not found). pitchHeld: how far the game's own pitch
// limits (as learned) held that pitch back from the one asked for (radians, 0 none). Render thread.
bool LastWritten(float& yaw, float& pitch, float* pitchHeld = nullptr);
// The weapon camera as the game last built it (camera::GameWeaponAngles) less the look it was built from: of the looks in the slot over the last
// few frames (each one written, and each one found there before the write), the one nearest the camera. So the game's build falling between two
// of the mod's writes is never read as a deviation: with nothing of its own added, the camera is exactly one of them. Radians, camera minus look
// (the yaw wrapped, a vehicle's turn taken out). False with no look written lately, or no camera built since the last call. Render thread.
bool WeaponDeviation(float& yaw, float& pitch);
// The look yaws Update wrote lately, as the game's camera has them (a vehicle's turn added: what LookYaw gave after each write), the newest first, up to most of them (8 are kept): one a frame,
// in the order written, so one that no view build ever took is among them. The game's eye stands on one of them, most often not the newest: the one its last tick read (headmove.h, the eye's
// arm). counts: each one's number among all the writes so far (one more with each write), or nullptr. 0 while none is written (mouse aim, a scripted moment, a cutscene, the angles not found).
// Any thread.
int WrittenYaws(float* yaws, int most, unsigned* counts = nullptr);

// Logs about once a second where the yaw/pitch pointers lead and how many head moves were written.
void Probe();

// F4 / F2: flip which way a head turn / tilt moves the view, saved to bf3vr.ini.
void FlipYaw();
void FlipPitch();

// What the look was taken from in a frame (xr_runtime.cpp's aim block, each frame with head tracking on), for the Javelin's lock by the tube (skin.cpp's
// JavelinFrame, javelin::TubeNow): free hands' gun (kHands), the right controller steered by both hands (kTwoHands) or alone (kRightController), the left
// controller with the knife in it (kKnifeLeft), the point a knife's swing struck (kKnifeStrike), or the head (no hand's aim). rightDeg, upDeg: the hand's
// aim off where the aim's limit faces (the block's own facing: the smooth head beside a pose candidate, else the picture's), before the limit, degrees
// right and up (0 for the head); limitDeg: that limit (max_aim_offset); clamped: the limit cut in; writes: the block meant to write the look (no
// cutscene, no gun's seat). Any thread.
enum class Source : int { kNone = 0, kHead = 1, kRightController = 2, kTwoHands = 3, kHands = 4, kKnifeLeft = 5, kKnifeStrike = 6 };
void NoteSource(Source source, float rightDeg, float upDeg, float limitDeg, bool clamped, bool writes);
struct Sourced {
    Source source = Source::kNone;
    float rightDeg = 0.0f, upDeg = 0.0f, limitDeg = 30.0f;
    bool clamped = false, writes = false;
    unsigned long long at = 0;  // GetTickCount64 of the note (0 never)
};
Sourced LastSource();

}
