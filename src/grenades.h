#pragma once

#include <cstdint>

#include "grenadedraw.h"

// Grenades by hand in the game: src/grenade.h's rules (pure, tools/grenadetest.cpp) driven here. build\grenades.txt (read again whole when it changes;
// no file: every default), the hands' frame from hands.cpp's FreeHands, the game's own throw (the player's own key for "throw a grenade", G by default)
// with its launch data written for that throw and put back once its grenade is out ("steer 1"), the game's own sounds and the buzz, the lines; and the
// probe for a measuring session (weapon.txt "grenadeprobe", "grenadethrow", "grenadehand": docs/research/grenades.md).
// Off till grenades.txt says "grenades 1" (the hands) and "steer 1" (the game's data written): with neither, nothing here changes anything, and the
// probe's words act only as they're written into weapon.txt (with the stand-in on). Render thread unless said.
// The method is DanInDev's (github.com/DanInDev; used with his permission, MIT License): grenade.h says what is his and what is the mod's own.
namespace grenades {

// A hand as hands.cpp has it this frame (the room: the tracked space).
struct HandIn {
    bool tracked = false;  // its place seen now (the tracking record's own, not input's 0.5 s hold)
    bool read = false;     // its grip read this frame
    bool own = false;      // its own controller (not the stand-in)
    bool empty = false;    // nothing in it (no gun's grip or front, no magazine, round, case or part), its squeeze no one else's
    float pose[12] = {};   // its grip pose: three rows, rotation | translation
    float squeeze = 0.0f, trigger = 0.0f;
    bool sensed = false;   // the runtime's own speed and turn given
    float velocity[3] = {}, spin[3] = {};
};
struct HandsIn {
    float dt = 0.0f;
    bool awake = false;    // free hands awake (a switch's bridging too)
    bool frozen = false;   // a scripted moment
    HandIn hand[2];
    bool body = false;     // the neck point (the room) and the body's heading (pouch::BodyFrame)
    float neck[3] = {};
    float yaw = 0.0f;
    bool head = false;     // the head's pose (the room)
    float headPose[12] = {};
    bool world = false;    // the room into the world: loose's frame (rotation | translation into the arms' space, and that space's origin)
    float roomToArms[12] = {};
    int origin[3] = {};
};
struct HandsOut {
    bool busy[2] = {};     // that hand's squeeze is the grenade's: the grasp, the holsters, the modules take nothing with it
    bool atChest[2] = {};  // that hand, empty, at the left chest with a grenade to take: a prompt's use and the use key's tap leave its squeeze
    int holding = -1;      // the hand holding one (-1 none)
};
// Once a frame from hands.cpp's FreeHands, before the holsters, the prompts and the grasp.
void Hands(const HandsIn& in, HandsOut& out);

// Every frame, headset on or off (xr_runtime.cpp, after ammo's and the grenade launcher's): grenades.txt, the game's grenades, the throw under way
// (its key, the copy written each frame, the data put back), the probe.
void OnFrame();

// Any thread.
bool On();                    // grenades.txt "grenades 1"
bool Holding(int hand);       // that hand holds one (its squeeze the grenade's)
bool TriggerTaken(int hand);  // that hand's trigger is the grenade's ring (near it with the pin in, or hooking it): it fires nothing (input.cpp)
bool ThrowUnderway();         // the game's throw under way, its grenade selected for it: neither trigger fires (input.cpp)
// Within a throw's window (grenades.txt "hide", from the key): the game's short switch to its grenade kept from the hands (hands.cpp's bridging of a
// switch, at most this many ms) as it's kept from the holsters (ammo's GameSlot).
bool BridgeSwitch();
unsigned BridgeMs();
// Through the mod's throw with the game (from its key till it's over, the grenade out and its data back or given up, and the game draws the gun again:
// at most grenades.txt "hide"), grenades on and grenades.txt "throwview hands", or that throw's instant copy left the hand drawn (grenade::ThrowHands:
// forced for that throw alone): skin.cpp leaves the game's own grenade out of the first-person draws and keeps the arms as the hands hold the gun (the
// game draws no gun from +0.35 s to +1.22 s of its throw: Uprising's second session, 2026-12-02). "throwview game" (the default till a session's pictures
// pass) with no copy drawn in that throw, or grenades off: false (the game's throw arm and its grenade, as before).
bool ThrowViewHands();
// weapon.txt "grenadeprobe"'s level (0 off): skin.cpp says the game's own hold of the M67 while it's drawn ("Grenade hold:" lines).
int ProbeLevel();

// weapon.txt (skin.cpp's reader; any thread: acted on at the next OnFrame).
// "grenadeprobe N": 0 off; 1 each throw's lines (the game's data, its weapon's slot, its count and what's drawn, frame by frame for 4 s from the key;
// and skin.cpp's "Grenade hold:" lines, the game's own hold of its M67 while it draws it);
// 2 those and the grenade's own flight looked for in the game's memory after it's out (its start and speed as the game has them);
// 3 those and the record for the grenade in the hand (build\m67\record.txt: the game's own hold frame by frame, the world's draws near the copy, the
// handover; RecordHold, RecordWorldDraw below).
void SetProbe(int level);
// "grenadethrow game" | "grenadethrow <yaw> <pitch> <m/s> [live] [zero] [nocamera] [from <x> <y> <z>]": a test throw by numbers (the stand-in on, bf3
// in front): "game" presses the key alone (the game's own throw); else its launch written (degrees right of and above the game's aim, m/s; the start
// in the shot frame, m left, up, forward of the eye: 0.15 right, 0.15 down, 0.35 ahead by default), a dud unless "live", the game's delays left
// unless "zero", ForceSpawnToCamera left unless "nocamera". Acted on once a read with the line in it.
void TestThrow(const char* args);
// "grenadehand <vx> <vy> <vz> [live] [zero] [nocamera]": a throw through the hand's own path: from the right hand's grip (the stand-in's), at that
// velocity in the room (m/s), turned into the world and the shot frame as a let-go is (strength, ratio and the cap of grenades.txt), written and flown
// on each frame as "steer 1", "fly 1" and "start hand" do (its start the hand's own, up to startmost); a dud unless "live". With grenades.txt's instant
// copy on (instant 1 with steer 1) the copy leaves the hand at once as a let-go's does. "nokey": the game's key not pressed (a refused key: nothing
// thrown, no copy, the grenade back in the chest).
void TestHand(const char* args);

// ---- The grenade in the hand and the instant throw (grenadedraw.h, grenaderows.h, m67rows.h, docs/research/grenade-hand.md) ----
// Nothing of these does anything with "grenades 0" or no grenades.txt: DrawNow's state is empty, the notes are taken and dropped.

// What skin.cpp draws of the M67 this frame (the hand holding it, its pin and ring, the copy in flight): latched once a frame at Present (OnFrame, and
// again after Hands in the same Present), the same for both eyes, both passes and the fingers. Empty (any false) with "show 0", grenades off, or the
// hold not yet measured (grenaderows::HoldReady: nothing drawn from a number not measured). Any thread.
void DrawNow(grenadedraw::Latched& out);
// skin.cpp: the M67's body as it drew it in a hand this frame (its mesh into the arms' space, that space's origin in whole metres): the copy leaves the
// hand from there at the let-go (no jump). Any thread.
void NoteBodyDrawn(int side, const float* bodyArms, const int* origin);
// Grenades on, "show 1" and the hold measured (grenaderows.h HoldReady): skin.cpp keeps the game's own M67 draw as the game drew it (pinned for the run)
// and draws ours. False: the game's M67 as before. Any thread.
bool ShowsHold();
// skin.cpp's watch of the world's draws while a throw is under way (from the key till the out and 0.5 s): the record's fingerprint of the game's own
// grenade (m67rows.h) matched by a draw placed at world (the game's world, metres; read only from the palette bound for that very draw), each one told:
// taken as the copy's own when within 1.5 m of the copy then and where none was drawn before in this throw (one already lying in the world, an earlier
// throw's, never is: grenadedraw.h PrintPlaces), and the copy hidden from that frame on (a draw of this frame after it: drawn no more). Any thread.
bool WatchingWorld();
void NoteGameGrenadeDrawn(const float* world);
// Whether the copy is hidden from now on by the game's own grenade drawn this frame: skin.cpp's M67PartsNow asks before it puts the copy among its draws
// (the latch is the last Present's), and leaves it out from that draw on (kept for the rest of a frame it was drawn in already, both eyes alike). Any
// thread.
bool CopyHandedOver();
// The copy's place now (the game's world; arms: the same in the arms' space, its origin taken off): false with no copy flying. Its start from the key on
// (published as it's started), then OnFrame's each frame. Any thread.
bool CopyPlace(float* world, float* arms = nullptr);
// How much of the holding hand's fingers are the fitted grip's (grenaderows.h; 0-1, eased): hands.cpp blends the hand's table onto it. 0 unless the fit
// is measured (GripReady) and the grenade's drawn in that hand. Render thread.
float GripShare(int side);
// The pin hand's index hooked in the ring (while it's hooked or holds the ring on its finger), 0-1, eased: hands.cpp bends that finger. Render thread.
float HookShare(int side);

// "grenadeprobe 3" (weapon.txt): each throw's lines and its record (build\m67\record.txt): the game's own hold, frame by frame (RecordHold: its M67's
// bone 0 and 1 and the gloves' right hand as the game drew them, from the colour draws of the same frame), the world's draws found near the copy (the
// fingerprint search: RecordWorldDraw), the handover. skin.cpp calls these only at that level.
void RecordHold(uint32_t frame, const float* m67, const float* palm, const float (*hand)[12]);
void RecordWorldDraw(unsigned count, unsigned start, int base, const float* world, float apart);

// "grenadehold <left|right> [s] [out]" (weapon.txt, the stand-in on): the M67 drawn held in that hand for s seconds (3 by default), its pin in (or out:
// the body alone), nothing taken, thrown or counted: still pictures of the hold.
void TestHold(const char* args);

}  // namespace grenades
