#pragma once
// The game's list of live input triggers, read (found 2026-11-18, bf3.exe 1.6.0.0): what a quick-time event awaits. A level's quick-time events
// are ClientPlayerInputTriggerEntity objects; enabled, each is in a client manager's list, and its data names the input action it waits for.
//   the manager     one a level, null between levels; its pointer is a global the code below finds by the signature of the code that reads it
//                   +0x0C/+0x10  the enabled entities, a pointer array's begin and end
//                   +0x1C/+0x20  adds and removes not yet applied (within 50 ms), 8 bytes each: the entity, 0 add / 1 remove
//   an entity       +0x0C the EntityBus that made it (a fist fight's prefab's: qtefight.h); +0x10 its data; +0x18/+0x1C/+0x20 property
//                   links (none: the trigger sends an event on the input's edge)
//   its data        +0x10 the action, +0x20 SendTriggerEvents
// Every object is known by its vtable, checked on every read. The actions: InteractDrag 0x3C (E), the quick-time Fire 0x3D (the left mouse
// button), Block 0x3E (the right), FastMelee 0x3F (F), JumpClimb 0x40 (Space), CrouchDuck 0x41 (Z): the game's quick-time actions, answered
// whenever a trigger awaits them; Fire 0x07, Jump 0x0C and Interact 0x23 (the same keys): play's own actions, answered only in a scripted moment
// (an ordinary Fire trigger must never fire the gun). Throttle 0 has no key: a climb on the stick (Climb), the left stick's forward answers it.
// Everything else (Yaw 4 and Pitch 5 are always in the list; cameras) is ignored.
// Pure: memory is read through the caller's reader (the game's, guarded, in qtewatch.cpp; a made-up image in tools/qtetest.cpp), never directly.

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "gamebuild.h"
#include "qte.h"

namespace qtelist {

// Offsets in bf3.exe (its image base 0x400000 taken off), as the build the mod was made for has them: gamebuild.h gives the running build's own.
constexpr gamebuild::Rva kManagerType = 0x1D40E18;    // vtables
constexpr gamebuild::Rva kEntityType = 0x1D403A0;
constexpr gamebuild::Rva kDataType = 0x1DBDD5C;
constexpr gamebuild::Rva kSignatureAt = 0xBD9F46;     // where the signature was found (looked at first; the whole code section otherwise)
constexpr gamebuild::Rva kManagerGlobal = 0x1F84F7C;  // where it pointed (tried only if the signature isn't found, and trusted only by the manager's vtable)
constexpr gamebuild::Rva kGameContext = 0x1F80B58;    // the client's game context: +0x30 the players, +0xBC the local one, +0x3E0 its input state

// The code that reads the manager's global: mov ecx,[global]; test ecx,ecx; jnz +41; push edi; push 10h; push 4Ch; mov ecx,...
constexpr int kSignatureSize = 16;
inline bool SignatureAt(const uint8_t* p) {
    static const uint8_t kTail[] = {0x85, 0xC9, 0x75, 0x41, 0x57, 0x6A, 0x10, 0x6A, 0x4C, 0xB9};
    return p[0] == 0x8B && p[1] == 0x0D && std::memcmp(p + 6, kTail, sizeof(kTail)) == 0;
}
// Its first place in size bytes from `from` on, or -1; the global's address is the four bytes at +2 (SignatureGlobal).
inline long long FindSignature(const uint8_t* data, size_t size, size_t from = 0) {
    for (size_t i = from; i + kSignatureSize <= size; ++i)
        if (data[i] == 0x8B && SignatureAt(data + i))
            return static_cast<long long>(i);
    return -1;
}
inline uint32_t SignatureGlobal(const uint8_t* at) {
    uint32_t v;
    std::memcpy(&v, at + 2, sizeof(v));
    return v;
}

// The search of the game's code for it, a part a call (the whole section is 28 MB: a megabyte a frame costs under a millisecond).
struct Scan {
    uint32_t at = 0, end = 0;  // what is left to look through
    uint32_t found = 0;        // where the last find is (the search goes on past it)
    uint32_t global = 0;       // ... and the address it reads a pointer from
    int unread = 0;            // pages that couldn't be read (left out)
};
constexpr uint32_t kScanPage = 4096;
// Looks through the next `bytes` of [scan.at, scan.end), page by page (a signature across two pages is found too; an unreadable page is left
// out). valid(global): whether a find's global can be one (in the game's image, aligned); a find that fails it is passed over. True at a
// find (scan.found, scan.global; the next call goes on after it); false with scan.at == scan.end: no more.
// The signature is not the only one of its shape: 1.6.0.0's code has it twice (at 0x00A36996 another manager's, got and made the same way),
// so every find is a candidate (Candidates) and the manager's vtable picks the one (Pick).
template <class Reader, class Valid>
bool ScanStep(const Reader& read, Scan& scan, uint32_t bytes, const Valid& valid) {
    uint8_t page[kScanPage + kSignatureSize - 1];
    const uint32_t stop = scan.end - scan.at > bytes ? scan.at + bytes : scan.end;
    while (scan.at < stop) {
        const uint32_t left = scan.end - scan.at;
        uint32_t size = left < sizeof(page) ? left : static_cast<uint32_t>(sizeof(page));
        if (!read(scan.at, page, size)) {
            size = left < kScanPage ? left : kScanPage;  // (without the next page's first bytes)
            if (!read(scan.at, page, size)) {
                ++scan.unread;
                scan.at += size;
                continue;
            }
        }
        for (long long from = 0;;) {
            const long long at = FindSignature(page, size, static_cast<size_t>(from));
            if (at < 0)
                break;
            const uint32_t place = scan.at + static_cast<uint32_t>(at), global = SignatureGlobal(page + at);
            if (valid(global) && (!scan.found || place > scan.found)) {  // (not the last find again: its page is looked through once more)
                scan.found = place;
                scan.global = global;
                return true;
            }
            from = at + 1;
        }
        scan.at += size < kScanPage ? size : kScanPage;
    }
    return false;
}

// The addresses the finds read a pointer from; the manager's is among them.
constexpr int kMostCandidates = 8;
struct Candidates {
    int count = 0;
    uint32_t global[kMostCandidates] = {};
    uint32_t found[kMostCandidates] = {};  // where each was found in the code (0: not by the signature)
};
inline void AddCandidate(Candidates& c, uint32_t global, uint32_t found) {
    for (int i = 0; i < c.count; ++i)
        if (c.global[i] == global)
            return;
    if (c.count < kMostCandidates) {
        c.global[c.count] = global;
        c.found[c.count++] = found;
    }
}
// The candidate whose pointer leads to the manager right now (an object with the manager's vtable), or -1: none does (no level loaded, or
// none of them is it). Nothing is read through a candidate before this picks it.
template <class Reader>
int Pick(const Reader& read, const Candidates& c, uint32_t managerType) {
    for (int i = 0; i < c.count; ++i) {
        uint32_t manager = 0, type = 0;
        if (c.global[i] && read(c.global[i], &manager, sizeof(manager)) && manager >= 0x10000 && manager < 0xFFFF0000u && !(manager & 3) &&
            read(manager, &type, sizeof(type)) && type == managerType)
            return i;
    }
    return -1;
}

constexpr uint32_t kMgrBegin = 0x0C,kMgrEnd = 0x10, kMgrPendingBegin = 0x1C, kMgrPendingEnd = 0x20;
constexpr uint32_t kEntityBus = 0x0C, kEntityData = 0x10, kEntityLinks = 0x18;  // (three links)
constexpr uint32_t kDataAction = 0x10, kDataSendEvents = 0x20;

constexpr int kMost = 32;         // enabled entities walked
constexpr int kMostPending = 16;  // adds and removes walked

// The absolute vtables (the module's base added).
struct Types {
    uint32_t manager = 0, entity = 0, data = 0;
};
inline Types TypesAt(uint32_t base) {
    return Types{static_cast<uint32_t>(base + kManagerType), static_cast<uint32_t>(base + kEntityType), static_cast<uint32_t>(base + kDataType)};
}

struct Trigger {
    uint32_t entity = 0;
    uint32_t action = 0;
    bool hold = false;     // read by its level (property links, or no trigger events): the key is held; else its edge: tapped
    bool pending = false;  // an add not yet applied
    uint32_t bus = 0;      // the entity's +0x0C: the EntityBus that made it (its prefab's, or its level's), as read
    uint32_t data = 0;     // its +0x10: its data
};

enum class Status {
    kNone,        // no manager (between levels): nothing awaited
    kOk,
    kUnreadable,  // the global, the manager or its arrays couldn't be read
    kWrongType,   // what the global points at isn't the manager (its vtable)
};

struct List {
    Status status = Status::kNone;
    uint32_t manager = 0;
    int count = 0;
    Trigger at[kMost + kMostPending];
    int refused = 0;      // entries left out: a bad pointer, an unreadable object, a wrong vtable, an action out of range
    int twice = 0;        // ... an entity already in the list
    bool capped = false;  // more entries than are walked, or bounds that make no sense
};

inline bool Pointer(uint32_t v) {
    return v >= 0x10000 && v < 0xFFFF0000u && !(v & 3);
}

// One entity into the list, if it and its data are what their vtables say.
template <class Reader>
void Add(const Reader& read, const Types& types, List& list, uint32_t entity, bool pending) {
    for (int i = 0; i < list.count; ++i)
        if (list.at[i].entity == entity) {
            ++list.twice;
            return;
        }
    uint32_t e[9] = {};  // +0x00 the vtable ... +0x10 the data, +0x18/+0x1C/+0x20 the links
    if (!Pointer(entity) || !read(entity, e, sizeof(e)) || e[0] != types.entity || !Pointer(e[kEntityData / 4])) {
        ++list.refused;
        return;
    }
    uint32_t d[9] = {};  // +0x00 the vtable ... +0x10 the action, +0x20 SendTriggerEvents (a byte)
    if (!read(e[kEntityData / 4], d, sizeof(d)) || d[0] != types.data || d[kDataAction / 4] > 0xFF) {
        ++list.refused;
        return;
    }
    Trigger& t = list.at[list.count++];
    t.entity = entity;
    t.action = d[kDataAction / 4];
    const bool links = e[kEntityLinks / 4] || e[kEntityLinks / 4 + 1] || e[kEntityLinks / 4 + 2];
    t.hold = links || !(d[kDataSendEvents / 4] & 0xFF);
    t.pending = pending;
    t.bus = e[kEntityBus / 4];
    t.data = e[kEntityData / 4];
}

// The list as it is now: the enabled entities (at most kMost), then the adds not yet applied in, the removes out. global: the address the
// manager's pointer is read from. Nothing here can fault: every read goes through read(address, out, bytes), false if it can't be read.
template <class Reader>
List Read(const Reader& read, uint32_t global, const Types& types) {
    List list;
    uint32_t manager = 0;
    if (!global || !read(global, &manager, sizeof(manager))) {
        list.status = Status::kUnreadable;
        return list;
    }
    if (!manager)
        return list;  // (kNone)
    list.manager = manager;
    uint32_t m[9] = {};  // +0x00 the vtable ... +0x20
    if (!Pointer(manager) || !read(manager, m, sizeof(m))) {
        list.status = Status::kUnreadable;
        return list;
    }
    if (m[0] != types.manager) {
        list.status = Status::kWrongType;
        return list;
    }
    list.status = Status::kOk;
    const uint32_t begin = m[kMgrBegin / 4], end = m[kMgrEnd / 4];
    if (begin != end) {
        if (!Pointer(begin) || end < begin || ((end - begin) & 3)) {
            list.capped = true;
        } else {
            uint32_t n = (end - begin) / 4;
            if (n > static_cast<uint32_t>(kMost)) {
                n = kMost;
                list.capped = true;
            }
            uint32_t entities[kMost] = {};
            if (!read(begin, entities, n * 4)) {
                list.status = Status::kUnreadable;
                return list;
            }
            for (uint32_t i = 0; i < n; ++i)
                Add(read, types, list, entities[i], false);
        }
    }
    const uint32_t pBegin = m[kMgrPendingBegin / 4], pEnd = m[kMgrPendingEnd / 4];
    if (pBegin != pEnd) {
        if (!Pointer(pBegin) || pEnd < pBegin || ((pEnd - pBegin) & 7)) {
            list.capped = true;
        } else {
            uint32_t n = (pEnd - pBegin) / 8;
            if (n > static_cast<uint32_t>(kMostPending)) {
                n = kMostPending;
                list.capped = true;
            }
            uint32_t pending[kMostPending * 2] = {};
            if (!read(pBegin, pending, n * 8)) {
                list.status = Status::kUnreadable;
                return list;
            }
            for (uint32_t i = 0; i < n; ++i) {
                const uint32_t entity = pending[i * 2], remove = pending[i * 2 + 1] & 0xFF;  // (the flag's byte alone: what lies above it isn't the game's)
                if (remove == 0) {
                    Add(read, types, list, entity, true);
                } else if (remove == 1) {
                    for (int k = 0; k < list.count; ++k)
                        if (list.at[k].entity == entity) {
                            for (int j = k; j + 1 < list.count; ++j)
                                list.at[j] = list.at[j + 1];
                            --list.count;
                            break;
                        }
                } else {
                    ++list.refused;
                }
            }
        }
    }
    return list;
}

// A read that may have caught the game changing its list (a failed read, an entry refused): this frame's or the last good one's.
struct Steady {
    bool have = false;
    unsigned long long at = 0;
    List good;
};
constexpr unsigned long long kSteadyMs = 50;
// The list to go by: a doubtful one (not read, or entries refused) gives way to the last good one for kSteadyMs, so a read torn by the game
// changing the list on its own thread doesn't drop a press for a frame; past that, or with none, the doubtful one as it is.
inline const List& Settle(Steady& steady, const List& now, unsigned long long nowMs) {
    const bool good = (now.status == Status::kOk || now.status == Status::kNone) && !now.refused && !now.capped;
    if (good) {
        steady.have = true;
        steady.at = nowMs;
        steady.good = now;
        return steady.good;
    }
    if (steady.have && nowMs >= steady.at && nowMs - steady.at <= kSteadyMs)
        return steady.good;
    steady.have = false;
    return now;
}

// The key an action is answered with (a qte::Key), 0 for one not answered.
inline unsigned KeyOf(uint32_t action) {
    switch (action) {
    case 0x3C: case 0x23: return qte::kKeyE;
    case 0x3D: case 0x07: return qte::kKeyLeftMouse;
    case 0x3E: return qte::kKeyRightMouse;
    case 0x3F: return qte::kKeyF;
    case 0x40: case 0x0C: return qte::kKeySpace;
    case 0x41: return qte::kKeyZ;
    default: return 0;
    }
}
// Play's own actions: answered only in a scripted moment.
inline bool Gated(uint32_t action) {
    return action == 0x07 || action == 0x0C || action == 0x23;
}
inline const char* ActionName(uint32_t action) {
    switch (action) {
    case 0x3C: return "InteractDrag";
    case 0x3D: return "the quick-time Fire";
    case 0x3E: return "Block";
    case 0x3F: return "FastMelee";
    case 0x40: return "JumpClimb";
    case 0x41: return "CrouchDuck";
    case 0x07: return "Fire";
    case 0x0C: return "Jump";
    case 0x23: return "Interact";
    case 0x04: return "Yaw";
    case 0x05: return "Pitch";
    case 0x00: return "Throttle";
    default: return "another action";
    }
}

// The game's Throttle read by a live trigger (action 0, the game's forward push: the left stick's, or W): a climb on the stick. Operation Guillotine's
// ladder into the bank (Prefabs/anim/ClimbingBankEntry) and The Great Destroyer's climb out of the sewer (Prefabs/anim/ClimbUp_Sewer) read its value by
// their level and drive the climb's time by its integral; no other on-foot level has one (the Venice-EBX dump). The first such trigger's entity, 0
// none (or the list not read): the stick's forward then goes in unturned by the head (inputrules::GameMove). The tank levels have such triggers too
// (SP_Tank's F7F75622 in DesertIntroSchema_FriendlyAI, SP_Tank_b's F3BCE0AC in DriveToBankPlaza_01, the review of 7f71e28): while one is live
// there the stick goes in unturned and the head walks nothing, likely harmless in a tank's seat and never tried: the vehicle lane's to check.
constexpr uint32_t kThrottle = 0x00;
inline uint32_t Climb(const List& list) {
    if (list.status != Status::kOk)
        return 0;
    for (int i = 0; i < list.count; ++i)
        if (list.at[i].action == kThrottle)
            return list.at[i].entity;
    return 0;
}

// The six quick-time actions (0x3C-0x41): a fist fight's prefab has a trigger for each, live the whole fight.
inline bool QuickTime(uint32_t action) {
    return action >= 0x3C && action <= 0x41;
}
// The quick-time actions live on one bus (an entity's +0x0C), as their keys' bits: all six (qte::kKeysV2) is a fist fight's prefab
// (build\designs\qte_fights.md: the 13 fights are one prefab, all six of its triggers live from its Start; a key its prompt doesn't name FAILS it).
inline unsigned QuickTimeOn(const List& list, uint32_t bus) {
    unsigned keys = 0;
    if (list.status != Status::kOk)
        return keys;
    for (int i = 0; i < list.count; ++i)
        if (list.at[i].bus == bus && QuickTime(list.at[i].action))
            keys |= KeyOf(list.at[i].action);
    return keys;
}

// Buses whose triggers are a fight's by more than their count (the fight reader, qtefight.h: proven its prefab's), left out as well.
struct Skip {
    static constexpr int kMostBuses = 8;
    int count = 0;
    uint32_t bus[kMostBuses] = {};
    void Add(uint32_t b) {
        for (int i = 0; i < count; ++i)
            if (bus[i] == b)
                return;
        if (count < kMostBuses)
            bus[count++] = b;
    }
    bool Has(uint32_t b) const {
        for (int i = 0; i < count; ++i)
            if (bus[i] == b)
                return true;
        return false;
    }
};

// The awaited keys: await, and among them hold (a key any of its live triggers reads by its level is held).
struct Keys {
    unsigned await = 0, hold = 0;
};
// Every trigger whose bus has all six quick-time actions live is left out (a fight's: pressing all six fails it, and three fights are never
// stopped, their six triggers live in free play after them), and so is every trigger of a bus in fights (null: none more): what a fight's open
// prompt awaits is the fight reader's to say (qtefight.h), never these keys all at once.
inline Keys Awaited(const List& list, bool scripted, const Skip* fights = nullptr) {
    Keys keys;
    if (list.status != Status::kOk)
        return keys;
    for (int i = 0; i < list.count; ++i) {
        const Trigger& t = list.at[i];
        const unsigned key = KeyOf(t.action);
        if (!key || (Gated(t.action) && !scripted))
            continue;
        if ((fights && fights->Has(t.bus)) || QuickTimeOn(list, t.bus) == qte::kKeysV2)
            continue;
        keys.await |= key;
        if (t.hold)
            keys.hold |= key;
    }
    return keys;
}
// Of those, the keys a quick-time action proper (0x3C-0x41) awaits: what a grip squeezed already may press for a single quick-time event in a scripted
// moment (qte.h, 2026-11-19). Play's own Fire, Jump and Interact, answered in a scripted moment as ever, want a fresh squeeze there: they are play's
// inputs too, and a ride's gun grip held through one must never start firing. None while a fist fight's triggers are live (a bus with all six, or one
// of fights): between its prompts a held grip would tap a single's key on and on (a climb's Space beside the train's fight), and a tap meeting the
// fight's next prompt as it opens reaches its wrong gate; a fresh squeeze answers the single then, as before.
inline unsigned QuickKeys(const List& list, const Skip* fights = nullptr) {
    unsigned keys = 0;
    if (list.status != Status::kOk)
        return keys;
    for (int i = 0; i < list.count; ++i) {
        const Trigger& t = list.at[i];
        if (!QuickTime(t.action))
            continue;
        if ((fights && fights->Has(t.bus)) || QuickTimeOn(list, t.bus) == qte::kKeysV2)
            return 0;
        keys |= KeyOf(t.action);
    }
    return keys;
}
// The keys a quick-time action proper (0x3C-0x41) awaits among Awaited's triggers (the same buses: a fight's and one with all six left out), a fist
// fight's triggers live beside them or not: QuickKeys gives none then, for a held grip, but a single's key is still its quick-time action's. The key
// each of E and Space goes down as (input.cpp's QteLogical): the quick-time action's own, else play's Interact and Jump (a player's who moved them).
// The Great Destroyer's train climbs beside its fight: JumpClimb's Space, never the player's jump key (the players lane, 2026-11-25).
inline unsigned ProperKeys(const List& list, const Skip* fights = nullptr) {
    unsigned keys = 0;
    if (list.status != Status::kOk)
        return keys;
    for (int i = 0; i < list.count; ++i) {
        const Trigger& t = list.at[i];
        if (!QuickTime(t.action) || (fights && fights->Has(t.bus)) || QuickTimeOn(list, t.bus) == qte::kKeysV2)
            continue;
        keys |= KeyOf(t.action);
    }
    return keys;
}

// ---- Play's own keys riding along: weapon.txt "qtegrips 1" (off by default; qtewatch.cpp's Update takes them out of the grips' keys: qtewatch::Ride) ----
// Uprising's van push with the level's fire check live (the run of 2026-12-02, 07:33-07:36): play's own Fire (0x07, bus E76F8600) awaited in the
// push's scripted moment beside the push's own InteractDrag (0x3C, E). A grip held from the use pressed nothing for 185.56 s (a held grip never
// presses play's own keys, and the push has no timer); a fresh squeeze pressed E and the left mouse button together, then the left button alone after
// E went (22 presses): a squeeze fires the gun wherever a scripted moment has the check live. The check is the shared Gameplay/Logic/PlayerFireCheck
// (the Venice-EBX dump: a LogicPrefabBlueprint of two PlayerInputTriggerEntityData, EIAFire and EIAMeleeAttack, both off from the start and enabled
// together by the level: the run's "a live trigger for action 0x1E, none the grips answer" is its EIAMeleeAttack, the entity made 0x30 bytes after the
// Fire's). Of the campaign's fifteen play Fire input triggers (the dump) none is a quick-time event's own key: each a level's watch for the player's
// shot (the fire check; Semper Fidelis's train's two hidden ones and The Great Destroyer's one, "the first shot wakes two idling guards", each disabling
// itself on the shot; Kaffarov's main room, the shot that starts its scene; Swordbreaker's roof, the AT4's; Night Shift's steady-aim hint; Rock and a
// Hard Place's E4384A8E, live from the Stinger's pickup on and never disabled, each shot a step of its counter 468FD42B), one the level fires itself
// (Kaffarov's rail), or a seat's (the jet's five, the tank's one): every one the trigger's to answer, never a grip's. So, of the keys awaited in a
// scripted moment (Awaited's, the same buses), the grips leave out:
//   - play's Fire (0x07), always: a fire check's when a MeleeAttack trigger (0x1E) is live on its bus (fireCheck: sure), and by this rule when not
//     (unsure: a grip never presses the gun's Fire; the right trigger fires it as ever);
//   - play's Jump (0x0C) and Interact (0x23) while a single quick-time event's own trigger (0x3C-0x41, not a fight's) is live and their key isn't
//     its key: they ride along beside it. Alone in a scripted moment they're answered as before.
// A key a quick-time action proper awaits is never left out, whoever else awaits it too (the train's hanging: JumpClimb and play's Jump, both Space; a
// fire check's Fire beside the quick-time Fire: the left mouse button, the event's own). A fight's buses and a bus with all six live are left out as
// Awaited leaves them (a fight's open prompt is the fights' reader's alone: qtewatch.cpp takes nothing out of it). In play play's own keys aren't
// awaited at all: nothing to leave out. Pure.
constexpr uint32_t kFire = 0x07, kMeleeAttack = 0x1E;
// A MeleeAttack trigger live on that bus (PlayerFireCheck's pair beside a Fire), the bus known (0: never).
inline bool FireCheckOn(const List& list, uint32_t bus) {
    if (list.status != Status::kOk || !bus)
        return false;
    for (int i = 0; i < list.count; ++i)
        if (list.at[i].bus == bus && list.at[i].action == kMeleeAttack)
            return true;
    return false;
}
struct Ride {
    unsigned keys = 0;       // the keys the grips leave out now (qte::Key bits)
    unsigned fire = 0;       // ... play's Fire's key (the left mouse button), if among them
    unsigned beside = 0;     // ... play's Jump's and Interact's keys riding beside a single's own key
    uint32_t fireTrigger = 0, fireBus = 0;  // the first play Fire trigger left out, and its bus
    bool fireCheck = false;  // ... a fire check's by a MeleeAttack trigger on that bus (else unsure: left out all the same)
    unsigned own = 0;        // the keys a single's quick-time action proper awaits beside them (ProperKeys), for the log
};
inline Ride Riding(const List& list, bool scripted, const Skip* fights = nullptr) {
    Ride r;
    if (list.status != Status::kOk || !scripted)
        return r;
    r.own = ProperKeys(list, fights);
    for (int i = 0; i < list.count; ++i) {
        const Trigger& t = list.at[i];
        const unsigned key = KeyOf(t.action);
        if (!key || !Gated(t.action) || (key & r.own))
            continue;
        if ((fights && fights->Has(t.bus)) || QuickTimeOn(list, t.bus) == qte::kKeysV2)
            continue;  // (Awaited leaves them out too)
        if (t.action == kFire) {
            r.keys |= key;
            r.fire |= key;
            const bool check = FireCheckOn(list, t.bus);
            if (!r.fireTrigger || (check && !r.fireCheck)) {
                r.fireTrigger = t.entity;
                r.fireBus = t.bus;
                r.fireCheck = check;
            }
        } else if (r.own) {
            r.keys |= key;
            r.beside |= key;
        }
    }
    return r;
}

// The game's own input state for the local player: the digital actions as a mask (bit = action - 10), the analog ones 0-9 as floats.
constexpr uint32_t kContextPlayers = 0x30, kPlayersLocal = 0xBC, kPlayerInput = 0x3E0;
constexpr uint32_t kInputAnalog = 0x10, kInputDigital = 0x1E0;
struct Input {
    bool read = false;
    uint64_t digital = 0;
    float fire = 0.0f;      // the analog action 7
    float throttle = 0.0f;  // the analog action 0 (the forward push; read: throttleRead, and a number)
    bool throttleRead = false;
};
template <class Reader>
Input ReadInput(const Reader& read, uint32_t context) {
    Input in;
    uint32_t at = 0;
    if (!context || !read(context, &at, 4) || !Pointer(at) || !read(at + kContextPlayers, &at, 4) || !Pointer(at) ||
        !read(at + kPlayersLocal, &at, 4) || !Pointer(at) || !read(at + kPlayerInput, &at, 4) || !Pointer(at))
        return in;
    if (!read(at + kInputAnalog + 4 * 7, &in.fire, sizeof(in.fire)) || !read(at + kInputDigital, &in.digital, sizeof(in.digital)))
        return in;
    in.read = true;
    // (The forward push, for a climb's lines: its own read, never the others' undoing.)
    float throttle = 0.0f;
    in.throttleRead = read(at + kInputAnalog + 4 * kThrottle, &throttle, sizeof(throttle)) && std::isfinite(throttle);
    in.throttle = in.throttleRead ? throttle : 0.0f;
    return in;
}
inline bool ActionOn(const Input& in, uint32_t action) {
    if (!in.read)
        return false;
    if (action == 0x07)
        return in.fire > 0.5f;  // (not a number: off)
    return action >= 10 && action < 74 && (in.digital >> (action - 10) & 1);
}
// The keys that state shows down ("seen by the game"), by the six quick-time actions: each key sets its own whether a trigger awaits it or not
// (play's Interact, 0x23, goes on with E and with the left mouse button alike: no telling by it).
inline unsigned SeenKeys(const Input& in) {
    unsigned keys = 0;
    for (uint32_t action = 0x3C; action <= 0x41; ++action)
        if (ActionOn(in, action))
            keys |= KeyOf(action);
    return keys;
}

// The game's own input as a frame of the watch takes it (qtewatch.cpp's Update, every frame it runs): read whatever the trigger list's state (its
// game context needs the image alone), its quick-time keys and its Throttle taken only with the list read, as before (the grips' presses and the
// climb's lines go by those), Left Ctrl's Clutch (action 0x2A) whenever it reads: the game makes its trigger manager only with a level's first input
// trigger's Enable, and Uprising's CROUCH comes before its first (the van, the rat), so the stick's crouch-and-hold's line could only say "wasn't
// read" there (the review of 7f71e28).
constexpr uint32_t kClutch = 0x2A;  // the crouch-and-hold, Left Ctrl (the research's mask 0000000100000000: bit 32 of the digital actions)
struct Own {
    bool read = false;          // the game's input state read this frame
    bool clutch = false;        // ... Left Ctrl's Clutch down in it
    unsigned seen = 0;          // with the list read: the quick-time keys it shows down (SeenKeys)
    bool seenRead = false;      // ... read so
    float throttle = 0.0f;      // with the list read: its Throttle (throttleRead: read, and a number)
    bool throttleRead = false;
};
template <class Reader>
Own OwnInput(const Reader& read, uint32_t context, bool listRead) {
    Own o;
    const Input in = ReadInput(read, context);
    o.read = in.read;
    o.clutch = ActionOn(in, kClutch);
    if (listRead) {
        o.seen = SeenKeys(in);
        o.seenRead = in.read;
        o.throttle = in.throttle;
        o.throttleRead = in.read && in.throttleRead;
    }
    return o;
}

}  // namespace qtelist
