#pragma once
// The game's own pause menu from the controllers. BF3 opens it with Escape, and no control of the mod's pressed Escape (keybind.h: never sent for one of the
// player's actions), so in the headset the menu (GAME MENU: RETURN TO GAME, LOAD LAST CHECKPOINT, RESTART MISSION, OPTIONS, EXIT TO MENU, QUIT) was out of
// reach: the owner, 2026-12-02, told to use the pause menu, pressed the Steam button looking for it and opened SteamVR's menu 16 times (4.7 minutes
// without his hands). B only opens and closes it: a row is chosen with the mouse, or the arrow keys and Enter (nothing of the mod's picks one; the right
// trigger is still the mouse's left button, so a pull with the menu up clicks wherever the game's pointer is).
//
// B held kHoldMs: Escape tapped (held kTapMs, then let go). Again, the same: Escape closes the menu (the game's RETURN TO GAME). B on the right hand, on every
// controller the mod binds with one: the Steam Frame (A, B, X, Y all on its right hand), the Quest 3 and 2 (A and B on the right), the Index (its right
// B), the Touch layout's others (the Reverb G2, the Vive Cosmos and Focus 3, the Pico 4); not the Vive's wands nor Windows Mixed Reality's (no B: the
// keyboard's Escape there). B presses nothing by itself since 2026-11-05 (its crouch went to the right stick and the head; weapon.txt "slotkeys 1", off
// by default, gives it the knife on a tap and the claymore at 0.7 s held), so a hold of a second and a half is a deliberate press: nothing in play holds
// it. Once a hold: B must be let go before the next.
// Never sent: with bf3's window not in front (the keys go to whatever is in front), while a quick-time event is live (a trigger awaited, a fist fight,
// a key the game awaits: a wrong key or a paused moment fails some), while the game targets a scripted prompt (a use point's "press E": the door, the
// seat, the van) or the knife's prompt on Fire, in a scripted scene (the game's own camera: a quick-time event may come in it), when the same hold
// already pressed something else (slotkeys' claymore at 0.7 s), nor while a Ctrl, Alt or Windows key is down (Modifier: the mod's own, the head's real
// crouch holding the game's crouch-and-hold on Left Ctrl; or the keyboard's): Escape with Ctrl is Windows' Start menu, over the game, and with Alt the
// next window; either would take the game out of front, every control in the headset dead (the review of 2026-12-02). Each hold that reaches kHoldMs and
// sends nothing says why, once. Escape is never left down: let go after kTapMs, at once with bf3 out of front, and by input.cpp's ReleaseAll (the
// headset off, the session lost) and its let-go at the end; and while it's down the head's crouch doesn't press Left Ctrl (input.cpp: EscapeDown).
// weapon.txt "pausebutton 0": off (B held does nothing, said); "pausebutton 1" or no line: on (the default).
// Header only, no game memory, no Windows calls: tools\pausetest.cpp runs it.

#include <cstdint>

namespace pausemenu {

constexpr unsigned long long kHoldMs = 1500;  // B held this long (the recenter's click is 1 s, Y's swap and B's claymore 0.7 s: this is the longest)
constexpr unsigned long long kTapMs = 100;    // Escape held this long (the game reads its keys once a frame of its own: a press let go at once can be missed)
constexpr uint8_t kScanEscape = 0x01;         // Escape's scan code (DIK_ESCAPE)

enum class Why : uint8_t { kNone, kOff, kBehind, kQuickTime, kPrompt, kScene, kTaken, kModifier };

// A key that makes Escape Windows' own rather than the game's (DirectInput codes, as keybind.h has them: extended keys over 0x80): Left and Right
// Ctrl (Ctrl+Esc, the Start menu), Left and Right Alt (Alt+Esc, the next window to the front), the Windows keys.
inline bool Modifier(uint8_t dik) {
    return dik == 0x1D || dik == 0x9D || dik == 0x38 || dik == 0xB8 || dik == 0xDB || dik == 0xDC;
}

struct In {
    unsigned long long nowMs = 0;
    bool on = true;          // weapon.txt "pausebutton" (1, the default)
    bool b = false;          // B as read this frame (before anything else's use of it)
    bool front = false;      // bf3's window in front
    bool quickTime = false;  // a quick-time event live: a trigger or a key awaited, a fist fight
    bool prompt = false;     // a scripted prompt the game targets now, or the knife's prompt on Fire
    bool scene = false;      // a scripted scene: the game draws from its own camera
    bool taken = false;      // this hold of B already pressed something else (slotkeys' claymore)
    bool modifier = false;   // a Ctrl, Alt or Windows key down (Modifier: one the mod holds, the real crouch's Left Ctrl; or the keyboard's)
};

struct State {
    bool bDown = false;              // B down as last read
    unsigned long long since = 0;    // ... since then
    bool done = false;               // this hold has had its turn (Escape sent, or refused and said)
    bool escDown = false;            // Escape held by this now
    unsigned long long escUntil = 0;
};

struct Out {
    bool press = false;        // Escape down now
    bool release = false;      // Escape up now
    Why refused = Why::kNone;  // this hold reached kHoldMs and nothing was sent: why (once a hold)
    unsigned long long held = 0;  // how long B has been held (0 up)
};

inline Out Step(State& s, const In& in) {
    Out o;
    // Escape let go once its time is up, or at once with bf3 out of front (never a key left down into another window).
    if (s.escDown && (in.nowMs >= s.escUntil || !in.front)) {
        s.escDown = false;
        o.release = true;
    }
    if (!in.b) {
        s.bDown = false;
        s.done = false;
        return o;
    }
    if (!s.bDown) {
        s.bDown = true;
        s.since = in.nowMs;
    }
    o.held = in.nowMs >= s.since ? in.nowMs - s.since : 0;
    if (s.done || o.held < kHoldMs)
        return o;
    s.done = true;
    o.refused = !in.on         ? Why::kOff
                : !in.front    ? Why::kBehind
                : in.quickTime ? Why::kQuickTime
                : in.prompt    ? Why::kPrompt
                : in.scene     ? Why::kScene
                : in.taken     ? Why::kTaken
                : in.modifier  ? Why::kModifier
                               : Why::kNone;
    if (o.refused == Why::kNone && !s.escDown) {
        s.escDown = true;
        s.escUntil = in.nowMs + kTapMs;
        o.press = true;
    }
    return o;
}

// Everything let go (input.cpp's ReleaseAll): true when Escape was down (its release owed now). The hold under way is forgotten too: B must be let go
// and held again.
inline bool LetGo(State& s) {
    const bool was = s.escDown;
    s.escDown = false;
    s.done = s.bDown;
    return was;
}

// Escape down by this now: the head's crouch presses no Left Ctrl meanwhile (input.cpp), so no Ctrl+Esc is made while it's down either.
inline bool EscapeDown(const State& s) {
    return s.escDown;
}

inline const char* WhyWord(Why w) {
    switch (w) {
    case Why::kOff: return "off (weapon.txt pausebutton 0)";
    case Why::kBehind: return "bf3's window isn't in front";
    case Why::kQuickTime: return "a quick-time event is live";
    case Why::kPrompt: return "the game shows a prompt to use";
    case Why::kScene: return "a scripted scene plays (the game's own camera)";
    case Why::kTaken: return "this hold of B already picked the claymore (slotkeys)";
    case Why::kModifier:
        return "Ctrl, Alt or a Windows key is down (the real crouch holds the game's crouch key, Left Ctrl, while your head is low): Escape with it is "
               "Windows' own (Ctrl+Esc its Start menu, Alt+Esc another window), never sent; stand up, or crouch with the stick, and hold B again";
    default: return "nothing";
    }
}

}  // namespace pausemenu
