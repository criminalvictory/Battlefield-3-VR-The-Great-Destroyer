#pragma once
// What the game's quick-time events await, read from the game each frame (qtelist.h: its list of live input triggers; qtefight.h: a fist fight's
// open prompt, from its prefab's gates) for the grips' version 2 (qte.h, input.cpp).

#include <cstdint>

namespace qtewatch {

struct Frame {
    unsigned await = 0;     // the keys awaited now (qte::Key bits); 0: nothing, or the list couldn't be found or read
    unsigned hold = 0;      // those of them held rather than tapped
    unsigned seen = 0;      // the keys the game's own input state shows down
    bool seenRead = false;  // ... that state was read
    bool read = false;      // the list was read (a manager's, or none: between levels)
    // A fist fight (qtefight.h): while one's prompt is up, await is its one key (or nothing) and every other quick-time key the mod would send
    // is held up (input.cpp's guard).
    bool prompt = false;    // a fight's prompt is up (its right or wrong gate open, the fight running it: its fail gate open, not standing a minute)
    unsigned answer = 0;    // ... the one key it awaits (0: none safe to press: two prompts, a wrong gate); never barred (Bar)
    bool mash = false;      // ... a mash (pressed again every 130 ms while the grip stays squeezed), not a press (one tap a squeeze)
    bool unknown = false;   // the fights couldn't be read this frame (a fight not as attached, the list not read): nothing pressed, and the guard
                            // left as it was (a prompt may be up; it lapses by itself)
    unsigned barred = 0;    // the keys awaited but barred (Update's barred, by Bar): never in await or hold
    unsigned ride = 0;      // weapon.txt "qtegrips 1" (Update's ride): play's own keys awaited in a scripted moment that are no quick-time event's own
                            // (qtelist::Riding: play's Fire always, a fire check's; play's Jump and Interact beside a single's own key), taken out by
                            // Ride: never in await or hold, so the grips never press them (the trigger fires the gun's Fire as ever). 0 otherwise
    unsigned quick = 0;     // no fight's prompt up: of await, the keys a quick-time action proper awaits (0x3C-0x41; not play's own Fire, Jump,
                            // Interact), none while a fight's triggers are live: those a grip squeezed already may press in a scripted moment (qte.h)
    unsigned proper = 0;    // no fight's prompt up: of await, the keys a quick-time action proper awaits, a fight's triggers live or not
                            // (qtelist::ProperKeys): E and Space go down as the quick-time actions' own keys, the rest as play's (input.cpp's QteLogical)
    unsigned gates = 0;     // a fight's prompt up: the keys of all its gates read open, right or wrong (unclear: whether another action's is open)
    int fights = 0;         // fist fights read this frame (attached, their gates read): qte::FightStep holds a fight's run between its prompts by it
    int live = 0;           // buses with quick-time triggers live this frame (a fist fight's six from its Start, a single's: qtefight's Frame::live)
    // Not quick-time keys: a climb on the stick and two of the game's own input, for input.cpp's left stick and its lines.
    uint32_t climb = 0;       // a live trigger reads the game's Throttle (qtelist::Climb: a climb on the forward push): its entity; 0 none
    float throttle = 0.0f;    // the game's Throttle (the forward push) as its input state shows it (throttleRead: read)
    bool throttleRead = false;
    bool clutchSeen = false;  // the game's input shows its crouch-and-hold (Clutch, action 0x2A: Left Ctrl) down (inputRead: read)
    bool inputRead = false;   // the game's input state read this frame, the trigger list found and read or not (qtelist::OwnInput)
};

// The keys the grips never press now (input.cpp's QteStep: the left mouse button while a launcher is in a hand, the SMAW, the Stinger, the AT4: a
// squeeze would fire it, and Operation Swordbreaker's hotel roof awaits Fire 0x07 with the AT4 out; its trigger fires it) taken out of what the
// frame awaits, whoever awaits them: a live trigger or a fist fight's open prompt. The one rule for both, and with the fights' guard: answer stays
// the prompt's own, so the guard (input.cpp's SendKey and SendMouseButton) still lets it through from whatever sends it, the trigger's own fire
// among them, and holds up every other quick-time key; only the grips' press of it is barred. Pure (tools/at4test.cpp t7).
inline void Bar(Frame& f, unsigned barred) {
    f.barred = f.await & barred;
    f.await &= ~barred;
    f.hold &= ~barred;
}

// weapon.txt "qtegrips 1" (Uprising's van push with its fire check live, the run of 2026-12-02): play's own keys riding along in a scripted moment
// (qtelist::Riding's keys) taken out of what the frame awaits, as Bar takes the barred: the grips press only a quick-time event's own keys, and a grip
// held from before presses those (qte.h's HeldMay sees no play key beside them). Never a fist fight's open prompt's (Update takes nothing out of it).
// The rest of the mod's word on the quick-time event goes by the frame so ridden (its key awaited, a fight's run, the use key's tap held off). Pure
// (tools/qtetest.cpp 35).
inline void Ride(Frame& f, unsigned ride) {
    f.ride = f.await & ride;
    f.await &= ~ride;
    f.hold &= ~ride;
}

// Each frame with weapon.txt "qte 2" (input.cpp, the render thread). scripted: version 1's scripted moment (a cutscene's camera, or the game
// turning the look with no gun in hand as that began): play's own Fire, Jump and Interact triggers count only then. fights: weapon.txt
// "qtefight 1" (the default): a fight's open prompt read from its gates; 0: a fight's six quick-time triggers press nothing (as also when the
// reader's constants aren't borne out by the game's code). barred: keys never pressed now (Bar), said once when the game comes to await one.
// The manager's pointer is found by its signature in the game's code (the first calls; a part a frame if it isn't where 1.6.0.0 has it) and
// trusted by the vtables alone; every read is guarded. Not found or not readable: said once in the log, and nothing awaited. A trigger appearing
// or leaving is logged, and a fight's attach, prompts and presses. ride: weapon.txt "qtegrips 1": play's own keys riding along in a scripted moment
// taken out (Ride; said once while they stay so); false, as before.
Frame Update(bool scripted, bool fights, unsigned barred = 0, bool ride = false);

// The game's own Fire in its input state for the local player (qtelist.h's ReadInput: analog action 7 over 0.5), read now with guarded reads of the
// same objects Update reads (the client's game context, never anything the game maps for writing), whatever the list of triggers holds: the knife's
// prompts (knifeprompt.h) say by it whether the game saw a grip's tap of Fire. *read: that state could be read (a level's player). Render thread.
bool FireDown(bool* read);

}  // namespace qtewatch
