#pragma once
// The knife's prompts on Fire, answered in VR (THE KNIFE: docs/research/missions/PLAN.md A14 and B7; docs/research/knife.md). Uprising's bazaar door:
// the stab that gives the first gun is no quick-time trigger but a scripted prompt on the game's Fire, with the knife the only weapon (a
// ServerInteractionEntity: Levels/SP_Earthquake2/Bazaar_LOG.txt:3312, ID_H_INT_SP_EARTHQUAKE2_STAB: InputAction EIAFire, UseWithinRadius 1.5,
// UseWithinAngle 180, MaxUses 1, HoldToInteractTime 0). Its OnInteraction plays Prefabs/anim/UnarmedStealthKill and gives the kit with the AKS-74u;
// missed, the chance passes: 4 s after the player comes into the zone by the guard (GeometryTrigger 4EFF, Delay 022C 4.0 s), or at once on walking on
// past him (GeometryTrigger 0F9D), a splitter switches the prompt off and wakes the guards (the bazaar's event graph). Night Shift's stairs guard is the
// campaign's other (Levels/SP_Sniper/RocketApartment_Logic.txt:1891, ID_H_INT_SP_SNIPER_STEALTH_KILL: EIAFire, 5.0 m, 360 degrees, once), the knife
// forced into the hand 0.5 s before it opens.
//
// The game's own Fire answers both: the right trigger, as ever. With the knife up free hands sleep (it has no hold of the mod's), so the trigger is the
// right hand's and nothing of the mod's holds it off (input.cpp's FireButton: every stop of it belongs to a gun in hand). The owner's rules for prompts
// (2026-11-18: the grips answer them, "no matter what"; 2026-11-19: a grip already held answers too, the cellar's fight) make either grip answer as
// well: while the game targets such a prompt with a melee weapon up, a grip taps the game's Fire once, kTapMs, as a pull of the trigger does, through
// the trigger's own button (input.cpp's fire mapping): one squeezed after the prompt came at once; one squeezed already as it came (the hands hold
// nothing with the knife up: no gun's grip to keep) kHeldSettleMs after it came, so a prompt caught at the edge of its reach for a frame isn't the one
// pressed. Once a squeeze: a grip that pressed it is spent till it's let go (no second tap of a held grip, which with the knife up would be a swing).
// Never:
//   - with a gun up (the game's weapon not the knife or the machete by its blueprint's name, or not known): a squeeze must never fire a gun; its trigger
//     answers then. A gun come up mid-tap (the stab's own kit gives the AKS-74u a frame or two in) lets the tap's key up that frame;
//   - while a quick-time key is awaited or a fist fight runs (qte.h, qtefight.h): the grips are theirs there, and a Fire would be a wrong key;
//   - over the trigger's own press (the game has its Fire already);
//   - by a squeeze a quick-time event owns (one owner per squeeze, the audit of 2026-11-19: qte.h's Owner, till that grip is let go).
// A swing of the knife's hand (knifeswing.h: weapon.txt "knifeswing 1" or "2"; 0, the default, none) is one more such press: at a prompt the grips may
// answer, the prompt's tap as a fresh squeeze's; with "knifeswing 2" and no such prompt, the knife's own attack in play (the game's Fire with the knife
// up: its slash, its takedown where the game offers one), the same tap. A swing never waits (it is one moment): one that comes over a tap under way, the
// trigger's own press or a moment that bars it presses nothing, said. A slash is never in a scripted moment, off foot (a seat, a menu with no soldier),
// with a gun up, over a quick-time key or a fight.
// The prompt's coming and going, each tap, whether the game's own input showed its Fire, the trigger's own press at it and every squeeze or swing that
// pressed nothing (and why) are Out's, for input.cpp's "Knife:" lines. Pure, header only (tools/knifetest.cpp runs it as input.cpp does).

#include <cmath>
#include <cstdint>

namespace knifeprompt {

// ---- The game's own numbers (the game's data; docs/research/knife.md section 1) ----
constexpr int kActionFire = 7;       // EntryInputActionEnum's EIAFire: the prompts' InputAction (qtelist.h's Fire 0x07, the game's input state's
                                     // analog action 7; usepoint.h's kActionReload 15 and kActionInteract 35 are the same enum)
constexpr int kFlagKind = 3;         // InteractionEntityType IET_CTFFlag: its own path (a ray test, no key), never a hand's (usepoint.h)
constexpr float kMostRadius = 5.0f;  // m: the melee prompts' UseWithinRadius at most: the stab 1.5, the stealth kill 5.0. The campaign's other Fire prompts
                                     // are never a melee weapon's: Semper Fidelis's (TrainRide_LOG.txt:5259, 4.0 m) with the train's pistol up, the jet's
                                     // cannon (SP_Jet/Logic.txt:249, 300 m)
// ---- The mod's own (as qte.h's and usepoint.h's) ----
constexpr float kPress = 0.6f, kLetGo = 0.4f;     // a grip squeezed past kPress, let go under kLetGo (the free hands' own thresholds)
constexpr unsigned long long kTapMs = 120;       // the Fire key's press: qte.h's kShortest (a press a frame long still reaches the game's input, 30 a second)
constexpr unsigned long long kGapMs = 60;        // its key up at least this long before the next tap (qte.h's kGap)
constexpr unsigned long long kHeldSettleMs = 150;  // a grip squeezed already as the prompt came presses it this long after (qte.h's held settle is 100
                                                   // for a trigger's add; here the game's own target held that long, not one caught at its reach's edge)
constexpr unsigned long long kSeenMs = 500;      // the game's input shows the tap's Fire within this, or it's said not seen

// A trigger's own press of the game's Fire (input.cpp: Sync's fire mapping, FireButton's left trigger, FilmFireDown): past kPress to go down, under
// kLetGo to come up, by the fire mapping's own press last frame (mappingWas) with a tap's frames left out (tapAloneWas: the mapping down by a tap of the
// knife's alone, no trigger's or quick-time event's press with it). A tap holds the game's Fire kTapMs through the trigger's own button: taken as the
// trigger's own press it would lower the trigger's press point to kLetGo, and a trigger resting between kLetGo and kPress (the index finger on it as
// the hand makes a fist on the grip) would hold Fire from the tap's end on, into the next gun too (the review of 1863003).
inline bool TriggerDown(float pull, bool mappingWas, bool tapAloneWas) {
    return pull > (mappingWas && !tapAloneWas ? kLetGo : kPress);
}

// The weapon the game has in the soldier's hands, by its blueprint's name (ammo::NameInSlot of ammo::GameSlot: "Weapons/Knife/Knife"; the guns' table
// in recoilguns.h has the same names from the game's data: weapons/knife/knife, weapons/machete/machete, kind kNone). kUnknown: no name read now.
enum class Melee : uint8_t { kNone, kKnife, kMachete, kUnknown };

// Two blueprint names alike: letters whatever their case, '\' as '/'.
inline bool SameName(const char* a, const char* b) {
    if (!a || !b)
        return false;
    for (;; ++a, ++b) {
        char x = *a, y = *b;
        if (x >= 'A' && x <= 'Z')
            x = static_cast<char>(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z')
            y = static_cast<char>(y - 'A' + 'a');
        if (x == '\\')
            x = '/';
        if (y == '\\')
            y = '/';
        if (x != y)
            return false;
        if (!x)
            return true;
    }
}

// null or "": not known (kUnknown).
inline Melee MeleeOf(const char* blueprint) {
    if (!blueprint || !*blueprint)
        return Melee::kUnknown;
    if (SameName(blueprint, "Weapons/Knife/Knife"))
        return Melee::kKnife;
    if (SameName(blueprint, "Weapons/Machete/Machete"))
        return Melee::kMachete;
    return Melee::kNone;
}

inline bool IsMelee(Melee m) {
    return m == Melee::kKnife || m == Melee::kMachete;
}

inline const char* MeleeName(Melee m) {
    return m == Melee::kKnife ? "the knife" : m == Melee::kMachete ? "the machete" : m == Melee::kUnknown ? "a weapon not known now" : "no melee weapon";
}

// The scripted use point the game targets now, as pickups.h's UsePoint has it (pickups::UseTarget: its numbers as the game's thread last read them).
struct Prompt {
    bool targeted = false;  // the game targets a use point now (UseTarget true)
    uint32_t entity = 0;
    int action = -1;        // its InputAction
    int kind = 0;           // its InteractionEntityType
    float hold = 0.0f;      // its HoldToInteractTime (s)
    float radius = 0.0f;    // its UseWithinRadius (m)
    bool enabled = false;
    uint32_t uses = 0, maxUses = 0;  // its uses so far, its MaxUses (0 no limit)
};

// A prompt on the game's Fire, targeted now.
inline bool OnFire(const Prompt& p) {
    return p.targeted && p.entity && p.action == kActionFire;
}

// ... one the grips may answer: a press (no hold), not a flag, the game's own reach for it within kMostRadius, on and not used up.
inline bool Answerable(const Prompt& p) {
    return OnFire(p) && p.kind != kFlagKind && p.hold == 0.0f && std::isfinite(p.radius) && p.radius > 0.0f && p.radius <= kMostRadius && p.enabled &&
           (!p.maxUses || p.uses < p.maxUses);
}

// Why the grips press nothing at a prompt on Fire.
enum class Bar : uint8_t {
    kNone,
    kOff,        // weapon.txt "knifeprompt 0"
    kPrompt,     // not a prompt the grips answer: a hold, a flag, past kMostRadius, off or used up
    kGun,        // the game's weapon isn't a melee weapon: a squeeze never fires a gun (its trigger answers)
    kUnknown,    // the game's weapon in hand isn't known now (no name read: a take's window, no soldier): as a gun
    kFight,      // a fist fight runs: a Fire would be a wrong key
    kQuickTime,  // a quick-time key is awaited: the grips are its (qte.h)
    kTrigger,    // the trigger's own press is down: the game has its Fire from it
    kOwned,      // that squeeze is a quick-time event's (qte.h's Owner)
    // A swing's (knifeswing.h) alone:
    kSwingOff,   // weapon.txt "knifeswing 0" (or 1, the prompts' alone, with no prompt to answer)
    kScripted,   // a scripted moment (the game's camera or its turn): its own keys
    kNotOnFoot,  // the soldier isn't on foot (a seat), or isn't read (a menu, a load, a death)
    kTapping,    // a tap of Fire under way or just let up: that press is this swing's moment's
    kFront,      // bf3 isn't in front
};

inline const char* BarWord(Bar b) {
    switch (b) {
    case Bar::kOff: return "weapon.txt \"knifeprompt 0\"";
    case Bar::kPrompt: return "not a prompt the grips answer (a hold, a flag, past 5 m, off or used up)";
    case Bar::kGun: return "the game's weapon isn't the knife or the machete: a squeeze never fires a gun (its trigger answers the prompt)";
    case Bar::kUnknown: return "the game's weapon in hand isn't known now: taken as a gun (its trigger answers the prompt)";
    case Bar::kFight: return "a fist fight runs: a Fire there would be a wrong key";
    case Bar::kQuickTime: return "a quick-time key is awaited: the grips are its";
    case Bar::kTrigger: return "the trigger's own press is down: the game has its Fire from it";
    case Bar::kOwned: return "that squeeze is a quick-time event's";
    case Bar::kSwingOff: return "weapon.txt \"knifeswing\" doesn't press the knife's attack in play (\"knifeswing 2\" does; 1 answers prompts on Fire alone)";
    case Bar::kScripted: return "a scripted moment (the game's camera or its turn)";
    case Bar::kNotOnFoot: return "the soldier isn't on foot (a seat), or isn't read (a menu, a load, a death)";
    case Bar::kTapping: return "a tap of Fire is under way or just let up (the same press)";
    case Bar::kFront: return "bf3 isn't in front";
    default: return "";
    }
}

// weapon.txt "knifeswing" (knifeswing.h's Mode): what a swing of the knife's hand may press.
constexpr int kSwingPrompts = 1, kSwingAll = 2;

struct In {
    unsigned long long nowMs = 0;
    bool on = true;            // weapon.txt "knifeprompt 0/1" (1, the default)
    bool front = false;        // bf3 in front (nothing is pressed for another window)
    Prompt prompt;
    Melee melee = Melee::kUnknown;  // the game's weapon in hand, by its name
    bool quickTime = false;    // a quick-time key awaited now (qtewatch's frame: a trigger's or a fight's prompt's)
    bool fight = false;        // a fist fight runs (input.cpp's QteFightLive: its prompt up, or one within 6 s)
    bool triggerDown = false;  // the trigger's own press of the game's Fire is down this frame (the fire mapping's, before the grips' tap)
    bool read[2] = {};         // each grip read this frame ([0] left, [1] right)
    float squeeze[2] = {};     // how far it's squeezed (0-1)
    bool owned[2] = {};        // that grip's squeeze is a quick-time event's (input.cpp's QteOwns)
    bool fireRead = false;     // the game's own input state was read this frame (qtewatch: its Fire, analog action 7), before this frame's sends
    bool fireSeen = false;     // ... and shows Fire down
    // A swing of the knife's hand this frame (knifeswing.h's Out::swing with nothing of its own barring it), and what it may press.
    bool swing = false;
    int swingHand = -1;
    float swingSpeed = 0.0f;   // m/s (for the lines)
    int swingMode = 0;         // weapon.txt "knifeswing" 0, 1 (kSwingPrompts), 2 (kSwingAll)
    bool scripted = false;     // a scripted moment (input.cpp: the game's camera, or its turn not armed by a gun in hand)
    bool onFoot = true;        // the soldier on foot as its pose read has it (input::OnFoot 1)
};

struct Grip {
    bool low = false;    // seen let go (under kLetGo) since it last pressed, or since it was last not read
    bool down = false;   // squeezed (past kPress, till under kLetGo)
    bool open = false;   // squeezed after the grips could answer the prompt (seen let go, then past kPress): presses at once
    bool held = false;   // squeezed already as they could (or since without being seen let go): presses kHeldSettleMs after they could
    bool spent = false;  // it pressed, or was refused or a quick-time event's: nothing more till it's let go
};

struct State {
    Grip grip[2];
    uint32_t fireEntity = 0;           // the prompt on Fire targeted last frame (0 none), and since when
    unsigned long long fireSince = 0;
    bool live = false;                 // the grips could answer it last frame
    unsigned long long liveSince = 0;  // ... since when (a held grip's settle)
    bool triggerWas = false;           // the trigger's press last frame
    bool triggerSaid = false;          // ... its press at this prompt said
    unsigned taps = 0;                 // the grips' taps at this prompt
    bool tapping = false;              // a tap under way: the Fire key down till tapUntil
    int tapHand = -1;
    unsigned long long tapAt = 0, tapUntil = 0, upAt = 0;
    bool wasUp = false;                // a tap's key went up before (upAt: when the last did)
    bool watching = false;             // its Fire looked for in the game's input (kSeenMs)
    bool armed = false;                // ... the input seen without Fire since it went down (a Fire run into one before it is no telling)
    bool everRead = false;             // ... the input read at all meanwhile
};

struct Out {
    bool fire = false;     // the game's Fire to be down this frame for the grips' tap
    bool began = false;    // a tap began this frame, by that grip
    int hand = -1;
    bool byHold = false;   // ... a grip squeezed already as the prompt came (taken as it was held), not a squeeze after it
    bool bySwing = false;  // ... a swing of that hand (knifeswing.h), not a squeeze
    bool slash = false;    // ... the knife's own attack in play ("knifeswing 2"), not a prompt's tap
    float swingSpeed = 0.0f;
    // A swing that pressed nothing, and why.
    Bar swingBar = Bar::kNone;
    int swingBarHand = -1;
    // A prompt on Fire came or went this frame (any, answerable or not: for the log).
    bool came = false;
    bool went = false;
    uint32_t cameEntity = 0, wentEntity = 0;
    bool answerable = false;       // came: the grips may answer it now
    Bar why = Bar::kNone;          // came: why they may not
    unsigned long long upMs = 0;   // went: how long it was targeted
    unsigned wentTaps = 0;         // went: the grips' taps at it
    // The tap's outcome in the game's own input.
    bool seen = false, unseen = false, unread = false;
    unsigned long long seenMs = 0;
    // The tap's key let go early this frame because a gun is the game's weapon now (after cutMs of its kTapMs).
    bool cut = false;
    unsigned long long cutMs = 0;
    // A squeeze that pressed nothing at a prompt on Fire, and why.
    Bar bar = Bar::kNone;
    int barHand = -1;
    bool byTrigger = false;        // the trigger's own press went down at the prompt this frame (its first a prompt)
};

// Why the grips may not answer the prompt on Fire targeted now (kNone: they may).
inline Bar Why(const In& in) {
    if (!in.on)
        return Bar::kOff;
    if (!Answerable(in.prompt))
        return Bar::kPrompt;
    if (in.melee == Melee::kUnknown)
        return Bar::kUnknown;
    if (!IsMelee(in.melee))
        return Bar::kGun;
    if (in.fight)
        return Bar::kFight;
    if (in.quickTime)
        return Bar::kQuickTime;
    return Bar::kNone;
}

// Each frame (Sync's, at the fire mapping: Out::fire goes into the game's Fire button with the trigger's own press).
inline Out Step(State& s, const In& in) {
    Out o;
    const unsigned long long now = in.nowMs;
    // The tap under way: its key down kTapMs (never cut short by the prompt going: its own use may be what took it), up at once with bf3 out of front
    // or a clock gone back.
    if (s.tapping && (!in.front || now < s.tapAt || now >= s.tapUntil)) {
        s.tapping = false;
        s.wasUp = true;
        s.upAt = now;
    }
    // A gun come up mid-tap (the stab's own kit gives the AKS-74u a frame or two after its use; a weapon not read now taken as a gun): the tap's key up
    // this frame, so no Fire of the mod's goes on into a gun.
    if (s.tapping && !IsMelee(in.melee)) {
        o.cut = true;
        o.cutMs = now >= s.tapAt ? now - s.tapAt : 0;
        s.tapping = false;
        s.wasUp = true;
        s.upAt = now;
    }
    // Its Fire in the game's own input: armed by the input seen without it, then seen with it; kSeenMs on: not seen (or the input never read).
    if (s.watching) {
        s.everRead = s.everRead || in.fireRead;
        if (now < s.tapAt || now - s.tapAt > kSeenMs) {
            s.watching = false;
            (s.everRead ? o.unseen : o.unread) = true;
        } else if (in.fireRead && !s.armed) {
            s.armed = !in.fireSeen;
        } else if (in.fireRead && in.fireSeen) {
            s.watching = false;
            o.seen = true;
            o.seenMs = now - s.tapAt;
        }
    }
    // The prompt on Fire: came, went (any, for the log), and whether the grips may answer it.
    const bool fire = OnFire(in.prompt) && in.front;
    const uint32_t entity = fire ? in.prompt.entity : 0;
    if (s.fireEntity && s.fireEntity != entity) {
        o.went = true;
        o.wentEntity = s.fireEntity;
        o.upMs = now >= s.fireSince ? now - s.fireSince : 0;
        o.wentTaps = s.taps;
        s.fireEntity = 0;
    }
    const Bar why = fire ? Why(in) : Bar::kPrompt;
    const bool live = fire && why == Bar::kNone;
    const bool came = entity && entity != s.fireEntity;
    if (came) {
        s.fireEntity = entity;
        s.fireSince = now;
        s.taps = 0;
        s.triggerSaid = false;
        o.came = true;
        o.cameEntity = entity;
        o.answerable = live;
        o.why = why;
    }
    // Each grip: let go, squeezed (fresh: seen let go first; else held), a quick-time event's. Not read: nothing known (no press on a guess).
    bool fresh[2] = {};
    for (int h = 0; h < 2; ++h) {
        Grip& g = s.grip[h];
        if (!(in.read[h] && std::isfinite(in.squeeze[h]))) {
            g = Grip{};
            continue;
        }
        const float v = in.squeeze[h];
        if (v < kLetGo) {
            g = Grip{};
            g.low = true;
        } else if (v > kPress && !g.down) {
            g.down = true;
            fresh[h] = g.low;
            g.open = g.low;    // (seen let go, then squeezed: a press)
            g.held = !g.low;   // (squeezed without being seen let go: as held)
            g.low = false;
        }
        if (in.owned[h] && g.down && !g.spent) {  // (one owner per squeeze: a quick-time event's is never the knife's, till it's let go)
            g.open = g.held = false;
            g.spent = true;
            if (fire && fresh[h]) {
                o.bar = Bar::kOwned;
                o.barHand = h;
            }
        }
    }
    // The grips come to be able to answer it (it came, or what barred them went): every grip squeezed then is held, its press kHeldSettleMs on.
    if (live && (!s.live || came)) {
        s.liveSince = now;
        for (int h = 0; h < 2; ++h) {
            Grip& g = s.grip[h];
            if (g.down && !in.owned[h] && (!g.open || !fresh[h])) {
                g.open = false;
                g.held = true;
                g.spent = false;
            }
        }
    }
    s.live = live;
    // The trigger's own press at it (its first at a prompt said: the game's own way).
    if (fire && in.triggerDown && !s.triggerWas && !s.triggerSaid) {
        s.triggerSaid = true;
        o.byTrigger = true;
    }
    s.triggerWas = in.triggerDown;
    for (int h = 0; h < 2 && fire; ++h) {
        Grip& g = s.grip[h];
        if (!g.open && !g.held)
            continue;
        if (!live) {  // (a squeeze at a prompt the grips may not answer: refused, said; a grip held on waits for them to be able to)
            if (g.open) {
                g.open = false;
                g.spent = true;
                if (fresh[h]) {
                    o.bar = why;
                    o.barHand = h;
                }
            }
            continue;
        }
        if (g.held && now >= s.liveSince && now - s.liveSince < kHeldSettleMs)
            continue;  // (squeezed already: the game's own target held kHeldSettleMs first)
        if (in.triggerDown) {  // (the game has its Fire from the trigger)
            g.open = g.held = false;
            g.spent = true;
            o.bar = Bar::kTrigger;
            o.barHand = h;
            continue;
        }
        if (s.tapping) {  // (a squeeze while the tap's key is down, the other grip's with it: the same press)
            g.open = g.held = false;
            g.spent = true;
            continue;
        }
        if (s.wasUp && now >= s.upAt && now - s.upAt < kGapMs)
            continue;  // (its key just up: this press waits a frame or two)
        o.byHold = g.held;
        g.open = g.held = false;
        g.spent = true;
        s.tapping = true;
        s.tapHand = h;
        s.tapAt = now;
        s.tapUntil = now + kTapMs;
        ++s.taps;
        s.watching = true;
        s.armed = !(in.fireRead && in.fireSeen);  // (this frame's input was read before the tap's key goes: Fire up then, or not read)
        s.everRead = in.fireRead;
        o.began = true;
        o.hand = h;
        break;  // (one tap a frame; the other grip's, if any, is the same press)
    }
    // A swing of the knife's hand (knifeswing.h): at a prompt the grips may answer now, its tap as a fresh squeeze's (the prompt's own targeting is the
    // game's: no more asked); with "knifeswing 2" and no such prompt, the knife's own attack in play, never in a scripted moment, off foot, with a gun up,
    // over a quick-time key or a fight. One moment: a swing that comes over a tap under way (the grips' this frame too) or just let up, or over the
    // trigger's own press, presses nothing.
    if (in.swing) {
        const int h = in.swingHand == 0 ? 0 : 1;
        const bool atPrompt = live;
        Bar bar = Bar::kNone;
        if (in.swingMode < kSwingPrompts)
            bar = Bar::kSwingOff;
        else if (!in.front)
            bar = Bar::kFront;
        else if (!atPrompt && in.swingMode < kSwingAll)
            bar = fire ? why : Bar::kSwingOff;
        else if (!atPrompt && in.melee == Melee::kUnknown)
            bar = Bar::kUnknown;
        else if (!atPrompt && !IsMelee(in.melee))
            bar = Bar::kGun;
        else if (!atPrompt && in.fight)
            bar = Bar::kFight;
        else if (!atPrompt && in.quickTime)
            bar = Bar::kQuickTime;
        else if (!atPrompt && in.scripted)
            bar = Bar::kScripted;
        else if (!atPrompt && !in.onFoot)
            bar = Bar::kNotOnFoot;
        else if (o.began || s.tapping || (s.wasUp && now >= s.upAt && now - s.upAt < kGapMs))
            bar = Bar::kTapping;
        else if (in.triggerDown)
            bar = Bar::kTrigger;
        if (bar != Bar::kNone) {
            o.swingBar = bar;
            o.swingBarHand = h;
        } else {
            s.tapping = true;
            s.tapHand = h;
            s.tapAt = now;
            s.tapUntil = now + kTapMs;
            if (atPrompt)
                ++s.taps;
            s.watching = true;
            s.armed = !(in.fireRead && in.fireSeen);
            s.everRead = in.fireRead;
            o.began = true;
            o.hand = h;
            o.bySwing = true;
            o.slash = !atPrompt;
            o.swingSpeed = in.swingSpeed;
        }
    }
    o.fire = s.tapping;
    return o;
}

// Everything let go from outside (input.cpp's ReleaseAll: bf3 not in front, the headset off): the tap ends, the grips are read afresh (one squeezed
// then is held, its press kHeldSettleMs after the grips may answer again).
inline void Stop(State& s, unsigned long long nowMs) {
    if (s.tapping) {
        s.wasUp = true;
        s.upAt = nowMs;
    }
    s.tapping = false;
    s.live = false;
    s.grip[0] = s.grip[1] = Grip{};
}

// weapon.txt "knifetest 60" (input.cpp): the test's left grip as a player's: let go, and squeezed from kTestAfter after the grips may answer a prompt on
// Fire (live) until they may not, let go kTestEnd before the test's end. "knifetest 60 held": squeezed the whole test from kTestAfter on instead (a grip
// held as a prompt comes: it presses kHeldSettleMs after the prompt came, once).
constexpr unsigned long long kTestAfter = 300, kTestEnd = 200;
struct TestGrip {
    bool live = false;
    unsigned long long since = 0;
};
inline bool TestSqueezed(TestGrip& t, bool live, unsigned long long nowMs, unsigned long long untilMs) {
    if (!live)
        t.live = false;
    else if (!t.live)
        t.live = true, t.since = nowMs;
    return t.live && nowMs >= t.since + kTestAfter && nowMs + kTestEnd < untilMs;
}
inline bool TestHeld(unsigned long long nowMs, unsigned long long fromMs, unsigned long long untilMs) {
    return nowMs >= fromMs && nowMs + kTestEnd < untilMs;
}
// Whether the grips may answer the prompt on Fire now, as Step would judge it (the test's grip goes by it).
inline bool Live(const In& in) {
    return OnFire(in.prompt) && in.front && Why(in) == Bar::kNone;
}

}  // namespace knifeprompt
