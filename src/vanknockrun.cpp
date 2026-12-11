// The van's knock-back in the game (vanknockrun.h; the rule: vanknock.h). Two hooks on the game's own code, put on only once weapon.txt "vanknock 1" is
// read and every check below passes: the client's EventSyncEntity's event handler (its In is the game's own window opening) and the client's
// AnimationSignalEntity's (its event 0x19E2EA8D is the throw). Both run where the game delivers its own events to its client entities (the game's
// thread), so the mod's throw is made there, as the window opens, by the game's own handler (MinHook's way past the hook, as the game's own call goes):
// nothing of the mod's runs on the game's thread but these two, a few guarded reads, and that one call. The render thread: the word, the hooks put on,
// the soldier handed to the game's thread, the log (the game's thread notes, the render thread says). Every address is a VA in build\bf3_mem.exe (bf3.exe
// 1.6.0.0, never relocated: the game always loads at 0x400000, as pickups.cpp and footsteps.cpp take it), read 2026-12-03. (Every address, byte, hash
// and word here is that build's: gamebuild.h gives the running build's own.)

#include "vanknockrun.h"

#include <windows.h>
#include <MinHook.h>

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>

#include "aim.h"
#include "camera.h"
#include "depth3d.h"
#include "gamebuild.h"
#include "god.h"
#include "input.h"
#include "log.h"
#include "vanknock.h"
#include "views.h"

namespace {

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The game's.

constexpr gamebuild::Va kSyncVt = 0x0213C400;        // ClientEventSyncEntity's vtable (slot 0 00F86EF0: its type 023E97C8, class 0x1E0)
constexpr gamebuild::Va kSyncEvent = 0x00F932C0;     // its event handler (slot 4): In (0xA23A0E7C) calls 00F89250, the sync told to the server
constexpr gamebuild::Va kSignalVt = 0x02149460;      // ClientAnimationSignalEntity's vtable (slot 0 01090390: its type 023EB0F0, class 0x1CD)
constexpr gamebuild::Va kSignalEvent = 0x010A8510;   // its event handler (slot 4): 0x19E2EA8D calls 01097740 (its Ant handles, from its data's Signal and
                                                     // game states), then 010A6790 with 1 (010A6620: the animatables linked to it, the player's soldier;
                                                     // the signal queued on each, and with Reset its reset): the event read only for its id (+4)
constexpr gamebuild::Va kSignalDataVt = 0x021B0A94;  // AnimationSignalEntityData's vtable (slot 0 01FA0ED0: its type 023F2FFC)
constexpr gamebuild::Va kSyncDataVt = 0x021B5D28;    // EventSyncEntityData's (slot 0 01FAE5F0: its type 023F57D4)
constexpr gamebuild::Va kBusVt = 0x020793A8;         // the connected EntityBus's (qtefight.h kBusType)
constexpr gamebuild::Va kSoldierVt = 0x020E1268;     // the server's soldier (pickups.cpp's soldierVt, god.cpp's kServerSoldierType)

// Every entity: +0x0C its bus, +0x10 its data. A bus: +0x14 its flags (bits 29-30 its realm, 0 the client's), +0x1C its entities, +0x30 its compiled
// info, whose +0x6C/+0x70 is the client's target table (data pointers, each once): an entity's place in it is its place in the entities (the bus's
// getEntity, 00551870, its vtable's slot 16; qtefight.h reads fights by the same way).
constexpr uint32_t kEntityBus = 0x0C, kEntityData = 0x10;
constexpr uint32_t kBusFlags = 0x14, kBusEntities = 0x1C, kBusInfo = 0x30, kInfoTable = 0x6C;
constexpr uint32_t kMostTargets = 8192;
// The soldier's place (pickups.cpp's ReadTransform): its transform at [+0x1C], or with bit 0x40000 of its +8 the indexed one.
constexpr uint32_t kEntityTransform = 0x1C, kEntityFlags = 8;

// Every piece of the game's code this goes through, byte for byte, or by its FNV-1a 64.
struct Bytes {
    gamebuild::Va at;
    const uint8_t* bytes;
    uint32_t size;
    const char* what;
};
constexpr uint8_t kSyncEventBytes[] = {0x8B, 0x44, 0x24, 0x04, 0x81, 0x78, 0x04, 0x7C, 0x0E, 0x3A, 0xA2, 0x75, 0x05, 0xE8, 0x7E, 0x5F, 0xFF, 0xFF, 0xC2, 0x04, 0x00};
constexpr uint8_t kSignalEventBytes[] = {
    0x8B, 0x44, 0x24, 0x04, 0x8B, 0x40, 0x04, 0x83, 0xEC, 0x28, 0x3D, 0x66, 0x45, 0xEE, 0x56, 0x56, 0x57, 0x8B, 0xF1, 0x0F, 0x8F, 0xBD, 0x00, 0x00, 0x00, 0x0F,
    0x84, 0xA1, 0x00, 0x00, 0x00, 0x3D, 0x7F, 0x9D, 0x43, 0xCA, 0x74, 0x56, 0x3D, 0x82, 0xA1, 0xCF, 0x19, 0x74, 0x21, 0x3D, 0x8D, 0xEA, 0xE2, 0x19, 0x0F, 0x85,
    0x11, 0x01, 0x00, 0x00, 0xE8, 0xF3, 0xF1, 0xFE, 0xFF, 0x6A, 0x01, 0x8B, 0xCE, 0xE8, 0x3A, 0xE2, 0xFF, 0xFF, 0x5F, 0x5E, 0x83, 0xC4, 0x28, 0xC2, 0x04, 0x00};
static_assert(sizeof(kSyncEventBytes) == 21 && sizeof(kSignalEventBytes) == 78);
constexpr uint8_t kSyncType[] = {0xB8, 0xC8, 0x97, 0x3E, 0x02, 0xC3};        // mov eax, 023E97C8h; ret
constexpr uint8_t kSignalType[] = {0xB8, 0xF0, 0xB0, 0x3E, 0x02, 0xC3};      // mov eax, 023EB0F0h; ret
constexpr uint8_t kSignalDataType[] = {0xB8, 0xFC, 0x2F, 0x3F, 0x02, 0xC3};  // mov eax, 023F2FFCh; ret
constexpr uint8_t kSyncDataType[] = {0xB8, 0xD4, 0x57, 0x3F, 0x02, 0xC3};    // mov eax, 023F57D4h; ret
// The bus's getEntity up to its read of the entity (the realm's test at +0x14, the info at +0x30, the client's table at +0x6C, the entities at +0x1C).
constexpr uint8_t kGetEntityBytes[] = {
    0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C, 0x8B, 0xD9, 0x85, 0xED, 0x75, 0x07, 0x5D, 0x33, 0xC0, 0x5B, 0xC2, 0x08, 0x00, 0xF7, 0x43, 0x14, 0x00, 0x00, 0x00,
    0x60, 0x8B, 0x43, 0x30, 0x75, 0x05, 0x83, 0xC0, 0x6C, 0xEB, 0x03, 0x83, 0xE8, 0x80, 0x56, 0x8B, 0x70, 0x04, 0x57, 0x8B, 0x38, 0x0F, 0xB6, 0x40, 0x10,
    0x50, 0x8D, 0x4C, 0x24, 0x18, 0x51, 0x56, 0x57, 0xE8, 0xE1, 0xB1, 0xFF, 0xFF, 0x83, 0xC4, 0x10, 0x3B, 0xC6, 0x74, 0x0B, 0x3B, 0x28, 0x72, 0x07, 0x8D,
    0x48, 0x04, 0x3B, 0xC1, 0x75, 0x02, 0x8B, 0xC6, 0x3B, 0xC6, 0x75, 0x09, 0x5F, 0x5E, 0x5D, 0x33, 0xC0, 0x5B, 0xC2, 0x08, 0x00, 0x8B, 0x53, 0x1C, 0x2B,
    0xC7, 0x5F, 0x5E, 0xC1, 0xF8, 0x02, 0x8B, 0x04, 0x82};
constexpr Bytes kBytes[] = {
    {kSyncEvent, kSyncEventBytes, sizeof(kSyncEventBytes), "the client's event sync's event handler"},
    {kSignalEvent, kSignalEventBytes, sizeof(kSignalEventBytes), "the client's animation signal's event handler (to its throw's case)"},
    {0x00F86EF0, kSyncType, sizeof(kSyncType), "the event sync's type"},
    {0x01090390, kSignalType, sizeof(kSignalType), "the animation signal's type"},
    {0x01FA0ED0, kSignalDataType, sizeof(kSignalDataType), "the animation signal data's type"},
    {0x01FAE5F0, kSyncDataType, sizeof(kSyncDataType), "the event sync data's type"},
    {0x00551870, kGetEntityBytes, sizeof(kGetEntityBytes), "the bus's getEntity (its layout)"},
};
struct Code {
    gamebuild::Va at;
    uint32_t size;
    uint64_t fnv;
    const char* what;
};
constexpr Code kCode[] = {
    {0x01097740, 156, 0xB06F2574E425EC13ull, "the signal's Ant handles"},
    {0x010A6790, 276, 0x57C74D7161C66C0Dull, "the signal sent to its animatables"},
    {0x010A6620, 356, 0x4F24F19CBD9F1E55ull, "the signal's animatables from its link"},
};
struct Word {
    gamebuild::Va at;
    uint32_t value;
    const char* what;
};
constexpr Word kWords[] = {
    {kSyncVt.old + 0x00, 0x00F86EF0, "the event sync's slot 0 (its type)"},
    {kSyncVt.old + 0x10, kSyncEvent.old, "the event sync's slot 4 (its event handler)"},
    {kSignalVt.old + 0x00, 0x01090390, "the animation signal's slot 0 (its type)"},
    {kSignalVt.old + 0x10, kSignalEvent.old, "the animation signal's slot 4 (its event handler)"},
    {0x023E97C8 + 0x14, 0x01E001E0, "the event sync's class id"},
    {0x023EB0F0 + 0x14, 0x01CD01CD, "the animation signal's class id"},
    {kSignalDataVt, 0x01FA0ED0, "the animation signal data's slot 0"},
    {kSyncDataVt, 0x01FAE5F0, "the event sync data's slot 0"},
    {kBusVt.old + 16 * 4, 0x00551870, "the bus's slot 16 (its getEntity)"},
    {kSoldierVt, 0x00AB78B0, "the server soldier's slot 0"},
};

using EventFn = void(__fastcall*)(void* self, void* edx, void* event);

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Shared between the threads.

std::atomic<bool> g_on{false};
std::atomic<bool> g_burst{false};             // "vanknock 1 burst": the eyes' pictures through each throw (a test's)
std::atomic<uint32_t> g_soldier{0};           // the player's server soldier (the render thread's, each frame), for the game's thread
std::atomic<ULONGLONG> g_sceneUntil{0};       // ms: the throw's scene runs till then
EventFn g_syncOriginal = nullptr, g_signalOriginal = nullptr;  // past the hooks (set before they're turned on)
std::atomic<bool> g_dead{false};              // a fault in the mod's throw: off for the session

// What the game's thread saw, for the render thread to say (under the mutex; the game's thread never waits long: a few words copied).
struct Note {
    bool fresh = false;
    vanknock::Verdict verdict = vanknock::Verdict::kNoFeet;
    vanknock::Place place;
    vanknock::Soldier soldier;
    float cameraFacing[2] = {};  // the game camera's, as last built (beside the soldier's: the throw goes back against the soldier's)
    bool haveCameraFacing = false;
    bool fired = false, faulted = false;
    DWORD fault = 0;
    uint32_t signal = 0, sync = 0;
    unsigned life = 0;
};
std::mutex g_noteMutex;
Note g_note;
// Counts the render thread says once a second (the game's thread only adds).
std::atomic<uint32_t> g_syncsIn{0}, g_syncsOther{0}, g_noSignal{0}, g_gameThrows{0}, g_dropped{0};

// The game's thread's own (only the two hooks come into it, both from the game's own event deliveries to the client's entities): the rule's state, under
// its own lock all the same (never held across the game's own call).
std::mutex g_stateMutex;
vanknock::State g_state;
uint32_t g_signalSeen = 0;  // the knock-back's signal entity last found (said only)

// The render thread's own.
bool g_hooked = false, g_failed = false;
bool g_wantedSaid = false;

bool Read32(uintptr_t at, uint32_t& out) {
    return at && camera::SafeRead(at, &out, sizeof(out));
}

double Seconds(ULONGLONG ms) {
    return static_cast<double>(ms) / 1000.0;
}

// The soldier: its feet in the world (its transform's translation) and where it faces along the ground (its forward row's, made unit).
bool SoldierRead(uint32_t soldier, vanknock::Soldier& out) {
    out = vanknock::Soldier{};
    uint32_t vtable = 0, at = 0, flags = 0;
    if (!Read32(soldier, vtable) || vtable != kSoldierVt || !Read32(soldier + kEntityTransform, at) || !at || !Read32(soldier + kEntityFlags, flags))
        return false;
    if (flags & 0x40000) {
        uint8_t index = 0;
        if (!camera::SafeRead(at + 6, &index, 1))
            return false;
        at = at + 0x10 + 0x50 * index;
    }
    float m[16];
    if (!camera::SafeRead(at, m, sizeof(m)))
        return false;
    for (float v : m)
        if (!(v == v) || v > 1e7f || v < -1e7f)
            return false;
    const float ground = std::sqrt(m[8] * m[8] + m[10] * m[10]);
    if (!(ground > 0.5f))
        return false;
    out.feet[0] = m[12], out.feet[1] = m[13], out.feet[2] = m[14];
    out.facing[0] = m[8] / ground, out.facing[1] = m[10] / ground;
    out.have = true;
    return true;
}

// The game's main camera as last built (views::LastCameras, any thread): its eye, and where it looks along the ground (its back row's opposite; not
// with the rows the mod's own left in it: rowsStale). For the log beside the soldier's facing and the throw's travel.
bool GameCamera(float* eye3, float* facing2, bool& haveFacing) {
    haveFacing = false;
    views::BuiltCameras c;
    if (!views::LastCameras(c))
        return false;
    std::memcpy(eye3, c.gameEye, 3 * sizeof(float));
    const float x = -c.gameRows[6], z = -c.gameRows[8], ground = std::sqrt(x * x + z * z);
    if (!c.rowsStale && ground > 0.1f) {
        facing2[0] = x / ground, facing2[1] = z / ground;
        haveFacing = true;
    }
    return true;
}

// The knock-back's signal entity in the sync's bus: its data the level's (vanknock::IsSignalData), its entity the client's signal on that bus with that
// data. 0: none (another level's sync with the same index, or not readable).
uint32_t FindSignal(uint32_t bus) {
    uint32_t b[(kBusInfo + 4) / 4] = {};
    if (!bus || !camera::SafeRead(bus, b, sizeof(b)) || b[0] != kBusVt || ((b[kBusFlags / 4] >> 29) & 3) != 0)
        return 0;
    const uint32_t info = b[kBusInfo / 4], entities = b[kBusEntities / 4];
    uint32_t table[2] = {};
    if (!info || !entities || !camera::SafeRead(info + kInfoTable, table, sizeof(table)) || !table[0] || table[1] < table[0] ||
        (table[1] - table[0]) % 4 != 0)
        return 0;
    const uint32_t count = (table[1] - table[0]) / 4;
    if (count == 0 || count > kMostTargets)
        return 0;
    uint32_t chunk[256];
    for (uint32_t first = 0; first < count; first += 256) {
        const uint32_t n = count - first < 256 ? count - first : 256;
        if (!camera::SafeRead(table[0] + first * 4, chunk, n * 4))
            return 0;
        for (uint32_t i = 0; i < n; ++i) {
            uint8_t d[vanknock::kSignalRead];
            uint32_t vt = 0;
            if (!chunk[i] || !Read32(chunk[i], vt) || vt != kSignalDataVt || !camera::SafeRead(chunk[i], d, sizeof(d)) || !vanknock::IsSignalData(d))
                continue;
            uint32_t entity = 0, e[(kEntityData + 4) / 4] = {};
            if (Read32(entities + (first + i) * 4, entity) && entity && camera::SafeRead(entity, e, sizeof(e)) && e[0] == kSignalVt &&
                e[kEntityBus / 4] == bus && e[kEntityData / 4] == chunk[i])
                return entity;
        }
    }
    return 0;
}

// The mod's throw: the game's own handler (past the hook) given the game's own event, as the trigger's OnEnter reaches it. Guarded.
bool ThrowGuarded(uint32_t signal, DWORD& fault) {
    alignas(16) uint8_t event[16] = {};
    const uint32_t id = vanknock::kThrowEvent;
    std::memcpy(event + 4, &id, sizeof(id));
    DWORD code = 0;
    __try {
        g_signalOriginal(reinterpret_cast<void*>(signal), nullptr, event);
        return true;
    } __except (code = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) {
        fault = code;
        return false;
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The game's thread: the two hooks.

// A sync's In: the parking lot's (its data's index, its bus holding the knock-back's signal) opens the game's own window.
void OnSyncIn(uint32_t self) {
    uint32_t e[(kEntityData + 4) / 4] = {};
    uint8_t d[0x0C] = {};
    uint32_t dataVt = 0;
    if (!camera::SafeRead(self, e, sizeof(e)) || e[0] != kSyncVt || !Read32(e[kEntityData / 4], dataVt) || dataVt != kSyncDataVt ||
        !camera::SafeRead(e[kEntityData / 4], d, sizeof(d)) || !vanknock::IsSyncIndex(d)) {
        g_syncsOther.fetch_add(1, std::memory_order_relaxed);
        return;
    }
    const uint32_t signal = FindSignal(e[kEntityBus / 4]);
    if (!signal) {
        g_noSignal.fetch_add(1, std::memory_order_relaxed);
        return;
    }
    g_syncsIn.fetch_add(1, std::memory_order_relaxed);
    g_signalSeen = signal;
    vanknock::Soldier soldier;
    SoldierRead(g_soldier.load(std::memory_order_relaxed), soldier);
    const unsigned life = god::SoldierSerial();
    const ULONGLONG nowMs = GetTickCount64();
    vanknock::Place place;
    vanknock::Verdict v;
    {
        std::lock_guard lock(g_stateMutex);
        v = vanknock::Open(g_state, life, Seconds(nowMs), soldier, &place);
    }
    Note n;
    n.fresh = true;
    n.verdict = v;
    n.place = place;
    n.soldier = soldier;
    float eye[3];
    GameCamera(eye, n.cameraFacing, n.haveCameraFacing);  // (only said: the throw's way is the soldier's facing's)
    n.signal = signal;
    n.sync = self;
    n.life = life;
    if (v == vanknock::Verdict::kThrow && !g_dead.load(std::memory_order_relaxed)) {
        DWORD fault = 0;
        if (ThrowGuarded(signal, fault)) {
            {
                std::lock_guard lock(g_stateMutex);
                vanknock::ThrownByMod(g_state, Seconds(nowMs));
            }
            g_sceneUntil.store(nowMs + static_cast<ULONGLONG>(vanknock::kScene * 1000.0), std::memory_order_relaxed);
            n.fired = true;
        } else {
            g_dead.store(true, std::memory_order_relaxed);
            n.faulted = true;
            n.fault = fault;
        }
    }
    std::lock_guard lock(g_noteMutex);
    g_note = n;
}

void __fastcall SyncHook(void* self, void* edx, void* event) {
    g_syncOriginal(self, edx, event);  // the game's own first: its window opens as ever
    if (!g_on.load(std::memory_order_relaxed) || g_dead.load(std::memory_order_relaxed))
        return;
    uint32_t id = 0;
    if (!Read32(reinterpret_cast<uintptr_t>(event) + 4, id) || id != vanknock::kSyncIn)
        return;
    OnSyncIn(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
}

// The knock-back's signal: the entity's vtable and its data the level's.
bool IsKnockSignal(uint32_t self) {
    uint32_t e[(kEntityData + 4) / 4] = {}, vt = 0;
    uint8_t d[vanknock::kSignalRead];
    return camera::SafeRead(self, e, sizeof(e)) && e[0] == kSignalVt && Read32(e[kEntityData / 4], vt) && vt == kSignalDataVt &&
           camera::SafeRead(e[kEntityData / 4], d, sizeof(d)) && vanknock::IsSignalData(d);
}

void __fastcall SignalHook(void* self, void* edx, void* event) {
    if (g_on.load(std::memory_order_relaxed)) {
        uint32_t id = 0;
        const uint32_t entity = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
        if (Read32(reinterpret_cast<uintptr_t>(event) + 4, id) && id == vanknock::kThrowEvent && IsKnockSignal(entity)) {
            const ULONGLONG nowMs = GetTickCount64();
            bool pass;
            {
                std::lock_guard lock(g_stateMutex);
                pass = vanknock::GameThrow(g_state, god::SoldierSerial(), Seconds(nowMs));
            }
            if (!pass) {
                g_dropped.fetch_add(1, std::memory_order_relaxed);
                return;  // the mod threw already this life: the game's own would be a second throw
            }
            g_gameThrows.fetch_add(1, std::memory_order_relaxed);
            g_sceneUntil.store(nowMs + static_cast<ULONGLONG>(vanknock::kScene * 1000.0), std::memory_order_relaxed);
        }
    }
    g_signalOriginal(self, edx, event);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The render thread.

uint64_t Fnv(const uint8_t* p, uint32_t n) {
    uint64_t h = 0xCBF29CE484222325ull;
    for (uint32_t i = 0; i < n; ++i)
        h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

// Every check of the game's code and data, each as the running build has it (gamebuild.h); the first that fails, named (null: all as read).
const char* FirstWrong() {
    for (const Bytes& b : kBytes) {
        uint8_t now[128];
        if (b.size > sizeof(now) || !camera::SafeRead(b.at, now, b.size) || !gamebuild::Same(gamebuild::Key(b.at), b.bytes, now, b.size))
            return b.what;
    }
    for (const Code& c : kCode) {
        uint8_t now[512];
        if (c.size > sizeof(now) || !camera::SafeRead(c.at, now, c.size) || Fnv(now, c.size) != gamebuild::Fnv(gamebuild::Key(c.at), c.size, c.fnv))
            return c.what;
    }
    for (const Word& w : kWords) {
        uint32_t now = 0, is = 0;
        if (!Read32(w.at, now) || !gamebuild::Word(gamebuild::Key(w.at), w.value, is) || now != is)
            return w.what;
    }
    return nullptr;
}

void Hook() {
    if (g_hooked || g_failed || !gamebuild::Known())  // (a bf3.exe the mod has no table for: never hooked; said once at the start)
        return;
    if (const char* wrong = FirstWrong()) {
        g_failed = true;
        Log("Van knock-back: the game's code isn't as read (%s): nothing hooked, the game's own knock-back only", wrong);
        return;
    }
    void* syncOriginal = nullptr;
    void* signalOriginal = nullptr;
    if (MH_CreateHook(gamebuild::Ptr(kSyncEvent), reinterpret_cast<void*>(&SyncHook), &syncOriginal) != MH_OK || !syncOriginal) {
        g_failed = true;
        Log("Van knock-back: the event sync's handler couldn't be hooked: the game's own knock-back only");
        return;
    }
    if (MH_CreateHook(gamebuild::Ptr(kSignalEvent), reinterpret_cast<void*>(&SignalHook), &signalOriginal) != MH_OK || !signalOriginal) {
        MH_RemoveHook(gamebuild::Ptr(kSyncEvent));
        g_failed = true;
        Log("Van knock-back: the animation signal's handler couldn't be hooked: the game's own knock-back only");
        return;
    }
    g_syncOriginal = reinterpret_cast<EventFn>(syncOriginal);
    g_signalOriginal = reinterpret_cast<EventFn>(signalOriginal);
    // The signal's first: a sync's In never finds its hook's original unset.
    if (MH_EnableHook(gamebuild::Ptr(kSignalEvent)) != MH_OK || MH_EnableHook(gamebuild::Ptr(kSyncEvent)) != MH_OK) {
        MH_DisableHook(gamebuild::Ptr(kSyncEvent));
        MH_DisableHook(gamebuild::Ptr(kSignalEvent));
        g_failed = true;
        Log("Van knock-back: the hooks couldn't be turned on: the game's own knock-back only");
        return;
    }
    g_hooked = true;
    Log("Van knock-back: hooked (the client's event sync and animation signal handlers, every check of the game's code as read): as Operation "
        "Swordbreaker's parking-lot window opens, the feet within %.1f m of the van or the other car, not inside the game's own zones, with %.1f m of "
        "way back against the soldier's facing clear of both cars, throw the player by the game's own signal, once a life",
        vanknock::kBand, vanknock::kRoom);
}

const char* CarName(int car) {
    return car >= 0 && car < 2 ? vanknock::kCars[car].name : "no car";
}

void SayNote() {
    Note n;
    {
        std::lock_guard lock(g_noteMutex);
        if (!g_note.fresh)
            return;
        n = g_note;
        g_note.fresh = false;
    }
    const vanknock::Soldier& s = n.soldier;
    char feet[160] = "not read";
    if (s.have)
        snprintf(feet, sizeof(feet), "(%.2f %.2f %.2f) facing (%.2f %.2f) along the ground (x z)", s.feet[0], s.feet[1], s.feet[2], s.facing[0],
                 s.facing[1]);
    char camera[96] = "the game camera's facing not read";
    if (n.haveCameraFacing)
        snprintf(camera, sizeof(camera), "the game camera facing (%.2f %.2f)", n.cameraFacing[0], n.cameraFacing[1]);
    char zone[160] = "in neither zone";
    if (n.place.zone >= 0)
        snprintf(zone, sizeof(zone), "in %s, %.2f m inside its edge", vanknock::kZones[n.place.zone].name, n.place.edge);
    else if (s.have)
        snprintf(zone, sizeof(zone), "in neither zone (%.2f m from the nearest's edge)", n.place.edge);
    char way[160] = "the way back not looked at";
    if (n.place.wayJudged && n.place.blocker >= 0)
        snprintf(way, sizeof(way), "the way back (%.1f m against the facing) meets %s (%.2f m from it)", vanknock::kRoom, CarName(n.place.blocker),
                 n.place.gap);
    else if (n.place.wayJudged && n.place.gap < 1e29f)
        snprintf(way, sizeof(way), "the way back (%.1f m against the facing) clear (%.2f m from the nearest car)", vanknock::kRoom, n.place.gap);
    else if (n.place.wayJudged)
        snprintf(way, sizeof(way), "the way back clear (the feet over both cars' roofs)");
    Log("Van knock-back: the game's own window opened (the parking lot's sync %08X, its knock-back signal %08X, life %u): the feet at %s (%s), %.2f m from "
        "%s's outline, %s, %s: %s%s",
        n.sync, n.signal, n.life, feet, camera, n.place.distance, CarName(n.place.car), zone, way, vanknock::VerdictName(n.verdict),
        n.fired ? "; the game's own event given to the game's own signal: the throw plays" : "");
    if (n.faulted)
        Log("Van knock-back: the game's signal handler faulted (exception %08lX) on the mod's throw: the mod's throw off for this session", n.fault);
}

// A throw's travel through its scene (the render thread), for kRoom (vanknock.h: taken, not read): a place from its first in the scene, the farthest
// along the ground, the farthest back against the soldier's facing as the scene began, the lowest under the first.
struct Travel {
    bool have = false;
    float first[3] = {}, now[3] = {};
    float most = 0.0f, back = 0.0f, down = 0.0f;  // m
    void Note(const float* p, const float* facing) {
        if (!have) {
            have = true;
            std::memcpy(first, p, sizeof(first));
        }
        std::memcpy(now, p, sizeof(now));
        const float dx = p[0] - first[0], dz = p[2] - first[2];
        most = std::fmax(most, std::sqrt(dx * dx + dz * dz));
        if (facing)
            back = std::fmax(back, -(dx * facing[0] + dz * facing[1]));
        down = std::fmax(down, first[1] - p[1]);
    }
    void Say(char* out, size_t size, const char* what) const {
        if (!have)
            snprintf(out, size, "%s not read", what);
        else
            snprintf(out, size, "%s at (%.2f %.2f %.2f), from the scene's start %.2f m along the ground at most (%.2f m back against the facing), %.2f m down",
                     what, now[0], now[1], now[2], most, back, down);
    }
};

}  // namespace

namespace vanknock {

void SetOn(bool on, bool burst) {
    const bool burstNow = on && burst;
    const bool onChanged = g_on.exchange(on, std::memory_order_relaxed) != on;
    const bool burstChanged = g_burst.exchange(burstNow, std::memory_order_relaxed) != burstNow;
    if (onChanged || burstChanged || !g_wantedSaid) {
        g_wantedSaid = true;
        Log("Van knock-back: %s%s", on ? "on (weapon.txt vanknock 1, a test till its check in the game passes: docs/research/missions/swordbreaker.md)"
                                       : "off (vanknock 0, or no line): Operation Swordbreaker's van throws as the game has it, only inside its own two zones",
            burstNow ? "; each throw's 16 eye pictures 0.25 s apart written to build\\eye_burst_N.bmp (vanknock 1 burst)" : "");
    }
}

void OnFrame() {
    const bool on = g_on.load(std::memory_order_relaxed);
    if (on) {
        Hook();
        // The player's soldier for the game's thread (the server's: the one the game's trigger tests the feet of).
        g_soldier.store(static_cast<uint32_t>(god::PlayerServerSoldier()), std::memory_order_relaxed);
    }
    if (!g_hooked)
        return;
    SayNote();
    // The throw's scene: what its pictures were, once a second while it runs, and its end.
    static bool s_scene = false;
    static uint32_t s_scripted = 0, s_play = 0, s_turned = 0;
    static ULONGLONG s_saidAt = 0;
    static Travel s_feet, s_eye;  // the soldier's feet and the game camera's eye through the scene
    static float s_facing[2] = {};
    static bool s_haveFacing = false;
    const bool scene = InScene();
    const ULONGLONG now = GetTickCount64();
    if (scene) {
        if (!s_scene) {
            Log("Van knock-back: the throw's scene (%.1f s): the free hands hand nothing to the draws, the game's own arms and legs drawn as it animates them; "
                "the game's first-person views placed for each eye (a scripted camera's by the body lock, the player's own camera's by the seat's path)",
                kScene);
            if (g_burst.load(std::memory_order_relaxed)) {
                depth3d::BurstArm(16, 18, 0);  // (16 at most: depth3d.cpp's kBurstMost)
                depth3d::BurstStart();
                Log("Van knock-back: the throw's eye pictures: 16, 18 frames apart, from now (build\\eye_burst_0.bmp to _15.bmp)");
            }
            s_feet = s_eye = Travel{};
            vanknock::Soldier soldier;
            s_haveFacing = SoldierRead(g_soldier.load(std::memory_order_relaxed), soldier);
            std::memcpy(s_facing, soldier.facing, sizeof(s_facing));
        }
        ++(input::InCutscene() ? s_scripted : s_play);
        s_turned += aim::Scripted() ? 1 : 0;
        vanknock::Soldier soldier;
        if (SoldierRead(g_soldier.load(std::memory_order_relaxed), soldier))
            s_feet.Note(soldier.feet, s_haveFacing ? s_facing : nullptr);
        float eye[3], facing[2];
        bool haveFacing = false;
        if (GameCamera(eye, facing, haveFacing))
            s_eye.Note(eye, s_haveFacing ? s_facing : nullptr);
    }
    if ((scene && now - s_saidAt >= 1000) || (!scene && s_scene)) {
        s_saidAt = now;
        char feet[224], eye[224];
        s_feet.Say(feet, sizeof(feet), "the feet");
        s_eye.Say(eye, sizeof(eye), "the game camera's eye");
        Log("Van knock-back: the throw's pictures: %u of a scripted camera's, %u of the player's own camera (%u with the game turning the look); %s; %s%s",
            s_scripted, s_play, s_turned, feet, eye, scene ? "" : "; the scene is over: the free hands back");
        s_scripted = s_play = s_turned = 0;
    }
    s_scene = scene;
    static ULONGLONG s_countsAt = 0;
    if (now - s_countsAt >= 1000) {
        s_countsAt = now;
        const uint32_t game = g_gameThrows.exchange(0, std::memory_order_relaxed), dropped = g_dropped.exchange(0, std::memory_order_relaxed);
        const uint32_t none = g_noSignal.exchange(0, std::memory_order_relaxed);
        g_syncsIn.exchange(0, std::memory_order_relaxed);
        g_syncsOther.exchange(0, std::memory_order_relaxed);
        if (game)
            Log("Van knock-back: the game's own zone threw the player (%u); nothing of the mod's this life", game);
        if (dropped)
            Log("Van knock-back: the game's own throw after the mod's in the same life dropped (%u): never a second throw", dropped);
        if (none)
            Log("Van knock-back: %u sync In%s with the parking lot's index but no knock-back signal on its bus (another level's): nothing done", none,
                none == 1 ? "" : "s");
    }
}

bool InScene() {
    return g_on.load(std::memory_order_relaxed) && GetTickCount64() < g_sceneUntil.load(std::memory_order_relaxed);
}

}  // namespace vanknock
