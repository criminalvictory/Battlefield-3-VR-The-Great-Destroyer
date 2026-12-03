#pragma once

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
// at most grenades.txt "hide"), grenades on and grenades.txt "throwview hands": skin.cpp leaves the game's own grenade out of the first-person draws and
// keeps the arms as the hands hold the gun (the game draws no gun from +0.35 s to +1.22 s of its throw: Uprising's second session, 2026-12-02).
// "throwview game" (the default till a session's pictures pass), or grenades off: false (the game's throw arm).
bool ThrowViewHands();
// weapon.txt "grenadeprobe"'s level (0 off): skin.cpp says the game's own hold of the M67 while it's drawn ("Grenade hold:" lines).
int ProbeLevel();

// weapon.txt (skin.cpp's reader; any thread: acted on at the next OnFrame).
// "grenadeprobe N": 0 off; 1 each throw's lines (the game's data, its weapon's slot, its count and what's drawn, frame by frame for 4 s from the key;
// and skin.cpp's "Grenade hold:" lines, the game's own hold of its M67 while it draws it);
// 2 those and the grenade's own flight looked for in the game's memory after it's out (its start and speed as the game has them).
void SetProbe(int level);
// "grenadethrow game" | "grenadethrow <yaw> <pitch> <m/s> [live] [zero] [nocamera] [from <x> <y> <z>]": a test throw by numbers (the stand-in on, bf3
// in front): "game" presses the key alone (the game's own throw); else its launch written (degrees right of and above the game's aim, m/s; the start
// in the shot frame, m left, up, forward of the eye: 0.15 right, 0.15 down, 0.35 ahead by default), a dud unless "live", the game's delays left
// unless "zero", ForceSpawnToCamera left unless "nocamera". Acted on once a read with the line in it.
void TestThrow(const char* args);
// "grenadehand <vx> <vy> <vz> [live] [zero] [nocamera]": a throw through the hand's own path: from the right hand's grip (the stand-in's), at that
// velocity in the room (m/s), turned into the world and the shot frame as a let-go is (strength, ratio and the cap of grenades.txt), written and flown
// on each frame as "steer 1", "fly 1" and "start hand" do (its start the hand's own, up to startmost); a dud unless "live".
void TestHand(const char* args);

}  // namespace grenades
