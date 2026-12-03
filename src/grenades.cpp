#include "grenades.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "ammo.h"
#include "camera.h"
#include "grenade.h"
#include "grenadewalk.h"
#include "input.h"
#include "log.h"
#include "recoilguns.h"
#include "scanthread.h"
#include "skin.h"
#include "sounds.h"

// Grenades by hand in the game (grenades.h). The rules are grenade.h's; here the game: its grenades (the soldier's slot holding the M67, its count and
// its FiringFunctionData through its firing state: at4shot.h's way), its own throw by the player's own key, the launch written into that data for the
// throw and put back once the grenade is out, and the lines a measuring session needs. Everything the game is given goes through ReadProcessMemory and
// WriteProcessMemory (plain read-write memory: never a pointer the game maps for writing, AMD's slow reads), and before every write the place is looked
// at again: still a FiringFunctionData (its vtable), still holding what was last written there; otherwise nothing is written and it's said.

namespace {

using grenade::Event;
using grenade::Phase;
using grenade::Why;
namespace gd = grenade::data;

constexpr const char* kM67 = "weapons/m67/m67";  // the player's own (recoilguns.h's row; the enemies' is m67_ai, never theirs)
constexpr ULONGLONG kTuningCheckMs = 300;
constexpr float kProbeSeconds = 4.0f;            // a throw's frame-by-frame lines last this long from the key (the gun back at +1.22 s, the next
                                                 // grenade readied at about +1.9 s: grenade.h's probe::)
constexpr int kWatchFrames = 24;                 // the probe's places (grenade::watch::Choose's) each sampled this many frames

const char* const kHand[2] = {"left", "right"};

// ---- Reading and writing the game's data (ReadProcessMemory, WriteProcessMemory: a bad place fails, never faults) ----
bool Read(uintptr_t at, void* out, size_t n) {
    SIZE_T got = 0;
    return at > 0x10000 && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(at), out, n, &got) && got == n;
}
bool Write(uintptr_t at, const void* in, size_t n) {
    SIZE_T put = 0;
    return at > 0x10000 && WriteProcessMemory(GetCurrentProcess(), reinterpret_cast<LPVOID>(at), in, n, &put) && put == n;
}
uintptr_t ReadPointer(uintptr_t at) {
    uint32_t v = 0;
    return Read(at, &v, sizeof(v)) ? v : 0;
}
float Length3(const float* v) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
bool Finite3(const float* v) { return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]); }

// ---- The game's grenades: the slot with the M67, its count, its data ----
struct Grenades {
    bool soldier = false;  // the soldier's slots read (any weapon in them)
    int slot = -1;         // the slot holding the player's M67
    uintptr_t state = 0;   // its firing state
    int loaded = -1, spare = -1;
    uintptr_t firing = 0;  // its FiringFunctionData (its vtable checked), 0 not found
    int count() const { return slot < 0 ? (soldier ? 0 : -1) : loaded < 0 || spare < 0 ? -1 : loaded + spare; }
};
Grenades FindGrenades() {
    Grenades g;
    for (int k = 0; k < 10; ++k) {
        if (!ammo::SlotCarried(k))
            continue;
        g.soldier = true;
        const recoilguns::Row* row = ammo::RowInSlot(k);
        if (!row || !row->blueprint || _stricmp(row->blueprint, kM67) != 0)
            continue;
        g.slot = k;
        g.state = ammo::SlotFiringRead(k);
        int loaded = -1, spare = -1;
        if (g.state && Read(g.state + gd::kCountLoaded, &loaded, sizeof(loaded)) && Read(g.state + gd::kCountSpare, &spare, sizeof(spare)) && loaded >= 0 &&
            loaded < 100 && spare >= 0 && spare < 1000)
            g.loaded = loaded, g.spare = spare;
        const uintptr_t weaponData = g.state ? ReadPointer(g.state + gd::kStateData) : 0;
        const uintptr_t firing = weaponData ? ReadPointer(weaponData + gd::kPrimaryFire) : 0;
        if (firing && ReadPointer(firing) == gd::kFiringVtable)
            g.firing = firing;
        break;
    }
    return g;
}
// This frame's (OnFrame, at its start; Hands and the throw read it the same frame).
Grenades g_grenades;

// The game's own sound by name if the player's game gave it, else the other (below).
void PlayOwn(const char* own, const char* otherwise);

// The grenade's data as it is now: the shot (start, its pad, direction, its pad, speed), the rest of FiringFunctionData through HoldAndRelease.
struct Data {
    uint8_t bytes[gd::kFiringBytes] = {};
    const float* f(uint32_t at) const { return reinterpret_cast<const float*>(bytes + at); }
    float spawnDelay() const { return *f(gd::kSpawnDelay); }
    float holdDelay() const { return *f(gd::kHoldDelay); }
    uintptr_t projectile() const { uint32_t p; std::memcpy(&p, bytes + gd::kProjectile, 4); return p; }
};
bool ReadData(uintptr_t firing, Data& d) {
    return firing && Read(firing, d.bytes, sizeof(d.bytes)) && *reinterpret_cast<const uint32_t*>(d.bytes) == gd::kFiringVtable;
}
// Its data's numbers sane for a grenade's throw: its speed 5-40 m/s, its direction about unit, its projectile's data there.
bool Sane(const Data& d) {
    const float speed = Length3(d.f(gd::kSpeed)), direction = Length3(d.f(gd::kDirection));
    return Finite3(d.f(gd::kStart)) && speed >= 5.0f && speed <= 40.0f && direction > 0.9f && direction < 1.1f && d.projectile() > 0x10000;
}

// ---- What's written for the throw under way, to put back ----
struct Written {
    bool on = false;
    uintptr_t firing = 0;
    Data before;                     // as it was
    float start[3] = {}, speed[3] = {};  // as last written
    bool delays = false, camera = false;
    uintptr_t projectile = 0;        // the dud: its projectile's data, DetonateOnTimeout as it was
    bool dud = false;
    uint8_t detonate = 1;
    bool dudWaitSaid = false;        // ... its put-back waiting for the M67 to be found again, said
    bool fly = false;                // the copy flown on, written each frame
    grenade::Flight flight;
    float flown = 0.0f;              // s the copy had flown at the key (the let-go's frames)
    int rewrites = 0, refusedWrites = 0;
};
Written g_written;

// The place still the grenade's FiringFunctionData, holding what was last written there.
bool StillOurs(const Written& w) {
    float shot[11];
    return w.firing && ReadPointer(w.firing) == gd::kFiringVtable && Read(w.firing + gd::kStart, shot, sizeof(shot)) &&
           std::memcmp(shot, w.start, sizeof(w.start)) == 0 && std::memcmp(shot + 8, w.speed, sizeof(w.speed)) == 0;
}

// force: a write of the throw's own just failed (the place was read a moment ago as the grenade's): every field back from what was read, the
// place's vtable alone looked at.
void PutBack(const char* when, bool force = false) {
    Written& w = g_written;
    if (!w.on)
        return;
    w.on = false;
    if (force ? ReadPointer(w.firing) != gd::kFiringVtable : !StillOurs(w)) {
        Log("Grenade: the game's data not put back %s: it isn't as the throw left it (a new life or a level's load freed it): nothing written", when);
        return;
    }
    bool ok = Write(w.firing + gd::kStart, w.before.bytes + gd::kStart, 12) && Write(w.firing + gd::kDirection, w.before.bytes + gd::kDirection, 12) &&
              Write(w.firing + gd::kSpeed, w.before.bytes + gd::kSpeed, 12);
    if (w.delays)
        ok = Write(w.firing + gd::kSpawnDelay, w.before.bytes + gd::kSpawnDelay, 4) && Write(w.firing + gd::kHoldDelay, w.before.bytes + gd::kHoldDelay, 4) && ok;
    if (w.camera)
        ok = Write(w.firing + gd::kToCamera, w.before.bytes + gd::kToCamera, 1) && ok;
    Log("Grenade: the game's data put back %s%s (%d frames of the flying copy written%s)", when, ok ? "" : ": a write failed", w.rewrites,
        w.refusedWrites ? ", some refused" : "");
}

// The test's dud put back (its projectile's DetonateOnTimeout as it was), only where the M67's data still is: the M67's FiringFunctionData found by
// its slot this frame (its vtable checked, FindGrenades) still naming that projectile's data, and its byte still the dud's 0. The M67 not found now (no
// soldier between lives, a load under way): kept for a later frame (FindGrenades runs while it waits), never written blind. Found naming other data:
// the level's data was made anew (its own fuse with it): nothing to put back.
void PutBackDud() {
    Written& w = g_written;
    if (!w.dud)
        return;
    const Grenades& gr = g_grenades;
    if (!gr.firing) {
        if (!w.dudWaitSaid)
            Log("Grenade: the test's dud waits to be put back: the M67's data not found now (no soldier, or no M67 carried); looked for each frame");
        w.dudWaitSaid = true;
        return;
    }
    w.dud = false;
    w.dudWaitSaid = false;
    if (ReadPointer(gr.firing + gd::kProjectile) != w.projectile) {
        Log("Grenade: the test's dud not put back: the M67's data names other projectile data now (made anew by a load: its fuse its own)");
        return;
    }
    uint8_t now = 1;
    if (!Read(w.projectile + gd::kDetonateOnTimeout, &now, 1) || now != 0) {
        Log("Grenade: the test's dud not put back: its projectile's data isn't as it left it");
        return;
    }
    Log("Grenade: the test's dud over: the grenade goes off again at its time (%s)", Write(w.projectile + gd::kDetonateOnTimeout, &w.detonate, 1) ? "put back" : "the write FAILED");
}

// ---- The state ----
std::mutex g_requestMutex;  // weapon.txt's requests (skin.cpp's reader), taken at the next OnFrame
std::string g_testThrow, g_testHand;
std::atomic<int> g_probe{0};

grenade::Settings g_set;
grenade::State g_state;
grenade::Driver g_driver;
int g_throwSlot = -1;
std::atomic<bool> g_on{false};
std::atomic<int> g_holding{-1};
std::atomic<bool> g_trigger[2] = {};
std::atomic<bool> g_underway{false}, g_bridge{false};
std::atomic<bool> g_viewHold{false};  // the hands' view held through the throw (grenade::ViewHeld: from the key till it's over and the gun's drawn again)
std::atomic<unsigned> g_bridgeMs{2000};
std::atomic<bool> g_throwHands{false};  // grenades.txt "throwview" (g_set's, for skin.cpp's threads)
bool g_haveWorld = false;
float g_roomToArms[12] = {};
int g_origin[3] = {};
ULONGLONG g_handsAt = 0;  // when Hands last ran (hands.cpp's FreeHands): the hands' state goes stale without it (OnFrame) ...
int g_framesWithoutHands = 0;  // ... OnFrame's calls since (OnPresent's start; Hands runs later in the same OnPresent, in RenderFrame)
// Stale: this long and this many frames without Hands (the hands stopped: the headset's frames, the mod's hands off), never one long frame alone (a
// checkpoint's save, a stall: Hands ran every frame).
constexpr ULONGLONG kHandsStaleMs = 250;
constexpr int kHandsStaleFrames = 3;

void ReadTuning() {
    static FILETIME lastWrite{};
    static ULONGLONG lastCheck = 0;
    static bool first = true;
    const ULONGLONG now = GetTickCount64();
    if (!first && now - lastCheck < kTuningCheckMs)
        return;
    lastCheck = now;
    wchar_t path[MAX_PATH];
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&ReadTuning), &self);
    GetModuleFileNameW(self, path, MAX_PATH);
    if (wchar_t* slash = wcsrchr(path, L'\\'))
        wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - path), L"grenades.txt");
    WIN32_FILE_ATTRIBUTE_DATA info{};
    const bool exists = GetFileAttributesExW(path, GetFileExInfoStandard, &info) != 0;
    if (!first && CompareFileTime(&info.ftLastWriteTime, &lastWrite) == 0)
        return;
    FILE* f = nullptr;
    if (exists && (_wfopen_s(&f, path, L"rb") != 0 || !f))
        return;  // (still being written: read at the next check)
    first = false;
    lastWrite = info.ftLastWriteTime;
    static char text[8192];
    size_t length = 0;
    if (f) {
        length = fread(text, 1, sizeof(text), f);
        fclose(f);
    }
    grenade::ParseReport report;
    g_set = grenade::Parse(f ? text : nullptr, length, &report);
    const grenade::Settings& s = g_set;
    g_on = s.on;
    g_bridgeMs = static_cast<unsigned>(grenade::HideMost(s) * 1000.0f);  // (the bridge's longest: BridgeSwitch ends it by the key's own release)
    g_throwHands = s.throwHands;
    if (exists)
        Log("Grenade: grenades.txt read (%d lines, %d words, %d refused): grenades by hand %s, the game's throw %s%s%s%s; a throw from %.1f m/s, its "
            "strength %.2f over %.2f, at most %.2f m/s; the pin %.0f cm near, %.0f cm pulled; the teeth %s; the key held %.2f-%.2f s, given up %.1f s "
            "after it with no grenade out, the switch kept from the hands %.1f s (both counted from its release as if let go at its least); through the "
            "game's throw %s",
            report.lines, report.read, report.refused, s.on ? "on" : "off", s.steer ? "steered from the hand" : "the game's own (from its eye)",
            s.steer ? (s.zeroDelay ? ", its delays 0" : ", its delays the game's") : "", s.steer ? (s.camera ? "" : ", not forced to its camera") : "",
            s.steer ? (s.startHand ? ", its start where the hand let go (no wall check yet)" : ", its start no further out than the game's own") : "",
            s.throwSpeed, s.strength, s.ratio, s.most, s.pinReach * 100.0f, s.pinPull * 100.0f, s.teeth ? "on" : "off", s.keyLeast, s.keyMost, s.spawnMost,
            s.hideFor, s.throwHands ? "the hands as they hold the gun (throwview hands)" : "the game's own throw arm (throwview game)");
    else
        Log("Grenade: no grenades.txt: grenades by hand off (every hand as before; \"grenades 1\" turns them on, \"steer 1\" steers the game's throw)");
    for (int k = 0; k < report.refused && k < 4; ++k)
        Log("Grenade: grenades.txt %s (refused: that word as it was)", report.why[k]);
}

// ---- The probe: a throw's frame-by-frame lines ----
// Seconds since the last throw's key went down (the driver's own clock stops once its throw is over; the probe's lines and its watch run on).
LARGE_INTEGER g_keyTime{};
float g_lastFrameSinceKey = -1.0f;  // SinceKey at the last OnFrame's end while a throw was with the game (-1: none): the out is between it and the next
float SinceKey() {
    if (!g_keyTime.QuadPart)
        return 0.0f;
    LARGE_INTEGER now, frequency;
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&frequency);
    return static_cast<float>(static_cast<double>(now.QuadPart - g_keyTime.QuadPart) / static_cast<double>(frequency.QuadPart));
}
struct Timeline {
    bool on = false;
    float at = 0.0f;     // s from the key
    int slot = -2, count = -2, drawn = -1;
    float slotAt = -1.0f, slotGoneAt = -1.0f, countAt = -1.0f, drawnGoneAt = -1.0f, drawnBackAt = -1.0f, keyUpAt = -1.0f;
    bool asked = false;  // the first-person draws asked to be logged (fpunknown) once its grenade was the game's weapon
};
Timeline g_line;

// What the game draws in the hands now: 0 nothing (no gun the mod knows drawn in the last 2 frames), 1 the rifle, 2 a held gun, 3 the launcher.
int DrawnNow() {
    const int ago = skin::GunDrawnFramesAgo();
    if (ago < 0 || ago > 2)
        return 0;
    return skin::LauncherInHand() ? 3 : skin::HeldGunInHand() ? 2 : skin::RifleInHand() ? 1 : 0;
}
const char* DrawnWords(int d) {
    return d == 3 ? "the launcher drawn" : d == 2 ? "a held gun drawn" : d == 1 ? "the rifle drawn" : "no gun drawn";
}

void SayData(const char* when, const Data& d, uintptr_t firing) {
    const float* p = d.f(gd::kStart);
    const float* dir = d.f(gd::kDirection);
    const float* v = d.f(gd::kSpeed);
    Log("Grenade probe: %s: its data at %08X: start (%.3f %.3f %.3f), direction (%.3f %.3f %.3f), speed (%.3f %.3f %.3f) = %.2f m/s, the soldier's speed "
        "passed on %.2f, spawn delay %.3f s, forced to the camera %d (now %d), hold-and-release: most %.2f s, power %.2f-%.2f +%.2f/s, delay %.3f s",
        when, static_cast<unsigned>(firing), p[0], p[1], p[2], dir[0], dir[1], dir[2], v[0], v[1], v[2], Length3(v), *d.f(gd::kInherit), d.spawnDelay(),
        d.bytes[gd::kToCamera], d.bytes[gd::kActiveToCamera], *d.f(gd::kHoldMost), *d.f(gd::kPowerLeast), *d.f(gd::kPowerMost), *d.f(gd::kPowerRate),
        d.holdDelay());
    uint8_t proj[gd::kProjectileBytes];
    if (Read(d.projectile(), proj, sizeof(proj))) {
        float fuse = 0.0f, gravity = 0.0f;
        std::memcpy(&fuse, proj + gd::kTimeToLive, 4);
        std::memcpy(&gravity, proj + gd::kGravityAt, 4);
        Log("Grenade probe: %s: its projectile's data at %08X: fuse %.2f s, goes off then %d, gravity %.2f m/s/s", when, static_cast<unsigned>(d.projectile()),
            fuse, proj[gd::kDetonateOnTimeout], gravity);
    }
}

// ---- The probe at level 2: the grenade's own flight found in the game's memory ----
// The look (src\grenadewalk.h, by grenade.h's watch rules) on a thread of its own at the lowest priority (ScanThread): from the key a walk of the game's
// plain read-write memory for every place holding the grenade's projectile data's address (the level's own references, earlier grenades'); once
// OnFrame says the grenade is out, with the game's eye then, the same walk again, each place with how near a thing round it lies to that eye; the places
// new or changed since, the nearest first (at most grenade::watch::kWatchMost), sampled round for kWatchFrames frames; the three numbers among them that
// move as a thrown thing moves (under the game's gravity) are its place. A throw begun before "grenadeprobe 2", or with a look still running at its
// key, has the look from the out alone (nothing left out as the level's: the nearest sampled). Each cap reached is said. (The second session's misses,
// 2026-12-02: every look but the first stopped at 64 places, the first 64 in the order of their addresses, said nowhere; and an earlier look's samples,
// freed with the address in them, were places of the next: likely many of those 64.)
std::atomic<int> g_scansRunning{0};
std::atomic<bool> g_watchReady{false};
std::atomic<bool> g_lookOut{false}, g_lookOff{false};  // the grenade out (the look from the out goes on), or none came (the look over)
std::atomic<float> g_lookEye[3];                       // the game's eye as the grenade was out (written before g_lookOut)
std::atomic<bool> g_lookEyeKnown{false};
std::mutex g_watchMutex;
// What a look found (its thread's; under g_watchMutex till StepWatch takes it, once g_watchReady).
struct LookFound {
    bool fromKey = false, out = false;  // a look made from the key; one from the out
    grenadewalk::Result before, after;  // (their places let go once chosen from: the counts below)
    int beforePlaces = 0, afterPlaces = 0;
    uint32_t beforeLast = 0, afterLast = 0;  // the last place each took (a cap reached: the memory past it not looked at)
    grenade::watch::Choice choice;
    // The samples' buffer (kWatchFrames x the places chosen x kFloats, NaN), made here on the look's thread: the frame that takes the look's places never
    // makes and fills up to 4.7 MB itself (the review of 2026-12-02).
    std::vector<float> samples;
};
LookFound g_lookFound;
struct Watch {
    bool on = false;               // a look under way, or its places being sampled
    bool waiting = false;          // the look from the key waits for the grenade's out
    uint32_t target = 0;           // the grenade's projectile data's address
    float spawnAt = 0.0f;          // s from the key by the clock the grenade was out (the middle of the frame its count was seen down in)
    float gravity = grenade::kGravity;  // m/s/s: the M67's own (its GrenadeEntityData's, read at the look's start), what its fall is matched against
    int frames = 0;
    std::vector<uintptr_t> hits;   // the places sampled
    std::vector<uint32_t> lo, hi;  // ... each one's window: the sampling reads round it only inside its region as the walk found it (ReadWindow)
    std::vector<float> samples;    // [frame][place][float]: the memory round each place, each frame (its copies of the address wiped and the buffer
                                   // freed as it's let go: LetSamplesGo)
    std::vector<float> times;      // s from the key
    float eye[3] = {};
    float written[3] = {}, writtenSpeed[3] = {};  // the start and speed written, in the world (0: the game's own)
    bool haveWritten = false;
};
Watch g_watch;

// The samples let go: every copy of the grenade's data's address in them wiped (each word equal to it: grenade::watch::WipeAddress, one read of the
// buffer, where SecureZeroMemory on this 32-bit build stores each of its up to 4.7 MB a byte at a time, 1.5-2 ms of one frame), then the buffer freed
// (a vector's "= {}" keeps what it had: 4.7 MB of the 32-bit address space kept for the DLL's life). Never a place of a later look's.
void LetSamplesGo(Watch& w) {
    if (!w.samples.empty())
        grenade::watch::WipeAddress(w.samples.data(), w.samples.size() * sizeof(float), w.target);
    std::vector<float>().swap(w.samples);
}

struct LookArgs {
    uint32_t target = 0;
    uintptr_t skip = 0;
    bool fromKey = false;
    LARGE_INTEGER key{};
};
DWORD WINAPI LookForGrenade(LPVOID p) {
    ScanThread scanning(g_scansRunning);
    const LookArgs args = *static_cast<LookArgs*>(p);
    SecureZeroMemory(p, sizeof(LookArgs));  // (its copy of the address wiped before it's freed: never a place of a later look's)
    delete static_cast<LookArgs*>(p);
    LookFound found;
    found.fromKey = args.fromKey;
    if (args.fromKey)
        grenadewalk::Walk(args.target, args.skip, nullptr, args.key, found.before);
    // The grenade out (OnFrame says so, the game's eye then written first), or the throw over without one: waited for at most 6 s.
    for (int waited = 0; waited < 6000 && !g_lookOff.load(); waited += 5) {
        if ((found.out = g_lookOut.load()))
            break;
        Sleep(5);
    }
    if (found.out) {
        float eye[3];
        for (int i = 0; i < 3; ++i)
            eye[i] = g_lookEye[i].load();
        grenadewalk::Walk(args.target, args.skip, g_lookEyeKnown.load() ? eye : nullptr, args.key, found.after);
        found.choice = grenade::watch::Choose(found.before.hits, args.fromKey, found.after.hits);
        if (!found.choice.places.empty())
            found.samples.assign(static_cast<size_t>(kWatchFrames) * found.choice.places.size() * grenade::watch::kFloats, std::nanf(""));
    }
    found.beforePlaces = static_cast<int>(found.before.hits.size());
    found.afterPlaces = static_cast<int>(found.after.hits.size());
    found.beforeLast = found.before.hits.empty() ? 0 : found.before.hits.back().place;
    found.afterLast = found.after.hits.empty() ? 0 : found.after.hits.back().place;
    std::vector<grenade::watch::Hit>().swap(found.before.hits);  // (let go here, not kept for the frame's thread to free)
    std::vector<grenade::watch::Hit>().swap(found.after.hits);
    scanning.Foreground();
    {
        std::lock_guard lock(g_watchMutex);
        g_lookFound = std::move(found);
    }
    g_watchReady = true;
    return 0;
}

// A look started: from the key (fromKey: the memory before the grenade's made walked first, then its out waited for), or from the out (the caller
// gives the out at once). False, said: one still running, or the data's address not known.
bool StartLook(uint32_t target, uintptr_t skip, bool fromKey) {
    if (g_scansRunning.load() > 0 || g_watch.on || !target) {
        Log("Grenade probe: the grenade's flight not looked for (%s)", target ? "a look still running, or its places still sampled" : "its projectile's data not known");
        return false;
    }
    Watch& w = g_watch;
    LetSamplesGo(w);  // (any left, by the address they were sampled for, before it's this look's)
    w.on = true;
    w.waiting = fromKey;
    w.target = target;
    w.spawnAt = 0.0f;
    // Its fall matched against the M67's own gravity (its GrenadeEntityData's), else the world's 9.81.
    float gravity = grenade::kGravity;
    if (!Read(target + gd::kGravityAt, &gravity, sizeof(gravity)) || !std::isfinite(gravity) || gravity > 0.0f || gravity < -40.0f)
        gravity = grenade::kGravity;
    w.gravity = gravity;
    w.frames = 0;
    w.hits.clear(), w.lo.clear(), w.hi.clear(), w.times.clear();
    g_watchReady = false;
    g_lookOut = false, g_lookOff = false, g_lookEyeKnown = false;
    g_scansRunning.fetch_add(1);
    auto* args = new LookArgs{target, skip, fromKey, g_keyTime};
    if (HANDLE h = CreateThread(nullptr, 0, LookForGrenade, args, 0, nullptr)) {
        CloseHandle(h);
        Log("Grenade probe: looking for the grenade in the game's memory (the places holding its data's address %08X) %s", static_cast<unsigned>(target),
            fromKey ? "from the key (the memory before it's made), and again once it's out" : "once, now it's out (no look from the key: none left out as the level's)");
        return true;
    }
    SecureZeroMemory(args, sizeof(*args));
    delete args;
    g_scansRunning.fetch_sub(1);
    w.on = w.waiting = false;
    Log("Grenade probe: the look for the grenade's flight not started (no thread)");
    return false;
}

// The look's lines: what each walk found, what was left out, and every cap reached.
void SayLook(const LookFound& f) {
    namespace gw = grenade::watch;
    if (f.fromKey)
        Log("Grenade probe: the look from the key: %d places held the grenade's data's address (%d regions read in %.2f s, to %.2f s after the key)",
            f.beforePlaces, f.before.regions, f.before.seconds, f.before.endAt);
    if (f.out)
        Log("Grenade probe: the look from the out: %d places (%d regions read in %.2f s, to %.2f s after the key); %d of them there before with the memory "
            "round them unchanged (no moving thing: left out), %d new or changed, %d of those with a thing within %.0f m of the game's eye (the nearest "
            "%.2f m)%s",
            f.afterPlaces, f.after.regions, f.after.seconds, f.after.endAt, f.choice.same, f.choice.candidates, f.choice.nearCount, gw::kNearMost,
            std::isfinite(f.choice.nearest) ? f.choice.nearest : -1.0f, f.fromKey ? "" : " (no look from the key: none left out)");
    for (int k = 0; k < 2; ++k) {
        if (k == 0 ? !f.fromKey : !f.out)
            continue;
        const grenadewalk::Result& r = k == 0 ? f.before : f.after;
        const char* which = k == 0 ? "from the key" : "from the out";
        if (r.capped)
            Log("Grenade probe: the look %s reached its cap of %d places (grenade::watch::kScanMost): the memory past %08X not looked at", which,
                gw::kScanMost, static_cast<unsigned>(k == 0 ? f.beforeLast : f.afterLast));
        if (r.timedOut)
            Log("Grenade probe: the look %s stopped at its %.0f s (grenade::watch::kLookMostSeconds): the rest of the memory not looked at", which,
                gw::kLookMostSeconds);
        if (r.slow)
            Log("Grenade probe: the look %s left %d regions part read: a 256 KB piece cost its thread over %u of its own cycles (plain RAM about 320,000: "
                "not plain RAM, a card's memory)",
                which, r.slow, static_cast<unsigned>(gw::kSlowCycles));
    }
    if (f.out && f.choice.capped)
        Log("Grenade probe: the sampling's cap reached: %d places new or changed, the nearest %d sampled (grenade::watch::kWatchMost), the %d farthest left "
            "out",
            f.choice.candidates, gw::kWatchMost, f.choice.candidates - gw::kWatchMost);
}

// Each frame while the look runs or its places are sampled: the samples, then what they say.
void StepWatch() {
    namespace gw = grenade::watch;
    Watch& w = g_watch;
    if (!w.on || !g_watchReady.load())
        return;
    if (w.hits.empty() && w.frames == 0) {
        LookFound f;
        {
            std::lock_guard lock(g_watchMutex);
            f = std::move(g_lookFound);
            g_lookFound = LookFound{};
        }
        SayLook(f);
        if (!f.out) {
            Log("Grenade probe: no grenade out: its flight not looked for");
            w.on = false;
            return;
        }
        if (f.choice.places.empty()) {
            Log("Grenade probe: nothing new or changed in the game's read-write memory holds the grenade's data's address after it was out: its flight not "
                "found");
            w.on = false;
            return;
        }
        w.hits.assign(f.choice.places.begin(), f.choice.places.end());
        w.lo = f.choice.lo;
        w.hi = f.choice.hi;
        // (The buffer the look's thread made for them, NaN: else made here.)
        const size_t want = static_cast<size_t>(kWatchFrames) * w.hits.size() * gw::kFloats;
        if (f.samples.size() == want)
            w.samples = std::move(f.samples);
        else
            w.samples.assign(want, std::nanf(""));
        // (The look took its time: a grenade already down by the first sample can't be found by its fall. The runbook's steering throws are lobs, in
        // the air 2.2 s or more.)
        const float first = SinceKey();
        Log("Grenade probe: sampling round %d places (the nearest first) %d frames from %.2f s after the key (%.2f s after it was out), its fall matched "
            "against %.2f m/s/s (the M67's own)",
            static_cast<int>(w.hits.size()), kWatchFrames, first, first - w.spawnAt, w.gravity);
        skin::GameShotEye(w.eye);
    }
    constexpr int kFloats = gw::kFloats;
    const size_t per = w.hits.size() * kFloats;
    float* const row = w.samples.data() + static_cast<size_t>(w.frames) * per;
    for (size_t h = 0; h < w.hits.size(); ++h) {
        // (Only inside the window the walk read it in, its region's: never past its ends into a neighbour, which may be the card's memory; the rest NaN.)
        const uint32_t place = static_cast<uint32_t>(w.hits[h]);
        uint32_t from = 0, to = 0;
        if (h < w.lo.size() && h < w.hi.size() && gw::ReadWindow(place, w.lo[h], w.hi[h], from, to))
            Read(from, row + h * kFloats + (from - (place - gw::kBefore)) / 4, to - from);
    }
    w.times.push_back(SinceKey());
    if (++w.frames < kWatchFrames)
        return;
    // Every three numbers (each 4-byte aligned) round each place: finite, within 100 m of the eye, moved more than 0.2 m over the samples, and falling
    // as a thrown thing falls (its up acceleration within 4 m/s/s of the M67's own gravity): the best three said.
    struct Found {
        size_t hit;
        int at;
        float score, p0[3], p1[3], v[3], ay;
    };
    std::vector<Found> found;
    const int n = static_cast<int>(w.times.size());
    const int mid = n / 2;
    for (size_t h = 0; h < w.hits.size(); ++h)
        for (int i = 0; i + 2 < kFloats; ++i) {
            const auto at = [&](int frame, float* p) {
                const float* s = &w.samples[static_cast<size_t>(frame) * per + h * kFloats + i];
                p[0] = s[0], p[1] = s[1], p[2] = s[2];
                return Finite3(p);
            };
            float a[3], b[3], c[3];
            if (!at(0, a) || !at(mid, b) || !at(n - 1, c))
                continue;
            const float fromEye[3] = {a[0] - w.eye[0], a[1] - w.eye[1], a[2] - w.eye[2]};
            const float moved[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
            if (!(Length3(fromEye) < 100.0f) || !(Length3(moved) > 0.2f))
                continue;
            const float t0 = w.times[0], t1 = w.times[mid], t2 = w.times[n - 1];
            if (!(t1 - t0 > 1e-3f) || !(t2 - t1 > 1e-3f))
                continue;
            const float v01 = (b[1] - a[1]) / (t1 - t0), v12 = (c[1] - b[1]) / (t2 - t1);
            const float ay = (v12 - v01) / ((t2 - t0) * 0.5f);
            const float score = std::fabs(ay - w.gravity);
            if (score > 4.0f)
                continue;
            Found f{h, i, score, {a[0], a[1], a[2]}, {c[0], c[1], c[2]}, {}, ay};
            for (int k = 0; k < 3; ++k)
                f.v[k] = (c[k] - a[k]) / (t2 - t0);
            found.push_back(f);
        }
    std::sort(found.begin(), found.end(), [](const Found& x, const Found& y) { return x.score < y.score; });
    if (found.empty())
        Log("Grenade probe: round the %d places nothing moved as a thrown grenade does over %.2f s (from %.2f to %.2f s after the key, %.2f s after it "
            "was out): its flight not found (down already by then? a lob longer in the air: docs/research/grenades.md)",
            static_cast<int>(w.hits.size()), w.times[n - 1] - w.times[0], w.times[0], w.times[n - 1], w.times[0] - w.spawnAt);
    for (size_t k = 0; k < found.size() && k < 3; ++k) {
        const Found& f = found[k];
        // Back to the moment it was out (the middle of the frame its count was seen down in, by the clock as the samples are): its place and speed then,
        // under the game's gravity.
        const float tm = (w.times[0] + w.times[n - 1]) * 0.5f, back = w.spawnAt - tm;
        const float mid3[3] = {(f.p0[0] + f.p1[0]) * 0.5f, (f.p0[1] + f.p1[1]) * 0.5f, (f.p0[2] + f.p1[2]) * 0.5f};
        float start[3], speed[3];
        for (int i = 0; i < 3; ++i) {
            const float g = i == 1 ? f.ay : 0.0f;
            start[i] = mid3[i] + f.v[i] * back + 0.5f * g * back * back;
            speed[i] = f.v[i] + g * back;
        }
        const float off = static_cast<float>(static_cast<int>(gw::kBefore)) - static_cast<float>(f.at * 4);
        const float fromEye[3] = {start[0] - w.eye[0], start[1] - w.eye[1], start[2] - w.eye[2]};
        Log("Grenade probe: the grenade (likely %d of 3): 3 numbers %+.0f bytes from the place holding its data's address (%08X): (%.2f %.2f %.2f) at %.2f s, "
            "(%.2f %.2f %.2f) at %.2f s after the key: %.2f m/s (%.2f %.2f %.2f), falling %.2f m/s/s; back at its way out (%.3f s): from (%.2f %.2f %.2f), "
            "%.2f m from the game's eye, at (%.2f %.2f %.2f) = %.2f m/s%s",
            static_cast<int>(k + 1), -off, static_cast<unsigned>(w.hits[f.hit]), f.p0[0], f.p0[1], f.p0[2], w.times[0], f.p1[0], f.p1[1], f.p1[2],
            w.times[n - 1], Length3(f.v), f.v[0], f.v[1], f.v[2], f.ay, w.spawnAt, start[0], start[1], start[2], Length3(fromEye), speed[0], speed[1],
            speed[2], Length3(speed), w.haveWritten ? "" : " (nothing written: the game's own)");
        if (w.haveWritten) {
            const float apart[3] = {start[0] - w.written[0], start[1] - w.written[1], start[2] - w.written[2]};
            const float writtenOut[3] = {w.written[0] - w.eye[0], w.written[1] - w.eye[1], w.written[2] - w.eye[2]};
            Log("Grenade probe: ... written: from (%.2f %.2f %.2f) at (%.2f %.2f %.2f) = %.2f m/s: the game's real speed %.0f %% of the written, its way %.1f "
                "degrees off it; its real start %.2f m from the written start (the written %.2f m from the game's eye, the real %.2f m)",
                w.written[0], w.written[1], w.written[2], w.writtenSpeed[0], w.writtenSpeed[1], w.writtenSpeed[2], Length3(w.writtenSpeed),
                Length3(w.writtenSpeed) > 0.1f ? 100.0f * Length3(speed) / Length3(w.writtenSpeed) : 0.0f,
                Length3(speed) > 0.1f && Length3(w.writtenSpeed) > 0.1f
                    ? std::acos(std::fmax(-1.0f, std::fmin(1.0f, (speed[0] * w.writtenSpeed[0] + speed[1] * w.writtenSpeed[1] + speed[2] * w.writtenSpeed[2]) /
                                                                     (Length3(speed) * Length3(w.writtenSpeed))))) *
                          57.2958f
                    : 0.0f,
                Length3(apart), Length3(writtenOut), Length3(fromEye));
        }
    }
    // The samples hold copies of the memory round each place, the grenade's data's address among them: wiped before they're let go, never places of a
    // later look's (freed unwiped, they were likely many of the 64 places each of the second session's later looks stopped at), and freed.
    LetSamplesGo(w);
    w.on = false;
}

// ---- A throw ----
struct Plan {
    const char* by = "";            // the lines' words: "the left hand", "a test"
    bool steer = false;             // its launch written
    bool mustSteer = false;         // a drop: made only steered (as slow as the hand); the game's own throw would send it full speed, so else nothing
    bool dud = false;
    bool zeroDelays = false;
    bool cameraOff = false;
    bool fly = false;               // the flying copy written each frame
    float start[3] = {}, speed[3] = {};  // the shot frame
    grenade::Flight flight;         // the world (fly)
    float flown = 0.0f;             // s the copy has flown at the key
    bool haveWorld = false;         // start and speed in the world for the probe's comparison
    float worldStart[3] = {}, worldSpeed[3] = {};
};

// The throw begins: the launch written (steer), the key pressed, the driver started. False, nothing left changed, when it can't (said).
bool BeginThrow(const Plan& p) {
    if (g_driver.phase != Phase::kIdle) {
        Log("Grenade: %s's throw not made: the last is still with the game", p.by);
        return false;
    }
    if (g_written.dud) {
        Log("Grenade: %s's throw not made: the last test's dud isn't put back yet (the M67's data not found since)", p.by);
        return false;
    }
    const Grenades& gr = g_grenades;
    if (gr.slot < 0 || gr.count() <= 0) {
        Log("Grenade: %s's throw not made: %s", p.by, gr.slot < 0 ? "no grenade carried" : gr.count() == 0 ? "none left" : "its count not read");
        return false;
    }
    Data d;
    const bool data = ReadData(gr.firing, d) && Sane(d);
    if (g_probe.load() >= 1 && data)
        SayData("at the key", d, gr.firing);
    // A drop is made only steered (as slow as the hand): the game's own throw would send it full speed along its aim.
    if (p.mustSteer && !(p.steer && data)) {
        Log("Grenade: %s's drop not made: %s (the game's own throw would send it full speed along its aim): back in the left chest, nothing thrown", p.by,
            !p.steer ? "its launch not made" : gr.firing ? "the grenade's data not as a grenade's" : "no FiringFunctionData by its slot");
        return false;
    }
    Written& w = g_written;
    w = Written{};
    // A test's dud first: made, or no throw at all (a test throw is live only with "live" on its line). A failed write leaves the byte as it was.
    if (p.dud) {
        const uint8_t off = 0;
        w.projectile = data ? d.projectile() : 0;
        if (!w.projectile || !Read(w.projectile + gd::kDetonateOnTimeout, &w.detonate, 1) || !Write(w.projectile + gd::kDetonateOnTimeout, &off, 1)) {
            Log("Grenade: %s's throw not made: its dud couldn't be made (%s); a test throw is live only with \"live\" on its line", p.by,
                !w.projectile ? "the grenade's data not found or not as a grenade's" : "its projectile's data not read or not written");
            w = Written{};
            return false;
        }
        w.dud = true;
    }
    if (p.steer) {
        if (!data) {
            Log("Grenade: %s's throw not steered: the grenade's data not found or not as a grenade's (%s): the game's own throw", p.by,
                gr.firing ? "its numbers" : "no FiringFunctionData by its slot");
        } else {
            w.firing = gr.firing;
            w.before = d;
            const float direction[3] = {0.0f, 0.0f, 1.0f};
            const float zero = 0.0f;
            const uint8_t off = 0;
            bool ok = Write(w.firing + gd::kStart, p.start, 12) && Write(w.firing + gd::kDirection, direction, 12) && Write(w.firing + gd::kSpeed, p.speed, 12);
            if (ok && p.zeroDelays) {
                w.delays = true;
                ok = Write(w.firing + gd::kSpawnDelay, &zero, 4) && Write(w.firing + gd::kHoldDelay, &zero, 4);
            }
            if (ok && p.cameraOff) {
                w.camera = true;
                ok = Write(w.firing + gd::kToCamera, &off, 1);
            }
            std::memcpy(w.start, p.start, sizeof(w.start));
            std::memcpy(w.speed, p.speed, sizeof(w.speed));
            w.on = true;
            if (!ok) {
                w.delays = w.camera = true;  // (each field back as it was read, whichever write failed)
                PutBack("at once (a write failed)", true);
                PutBackDud();
                Log("Grenade: %s's throw not made: its launch couldn't be written", p.by);
                return false;
            }
            w.fly = p.fly;
            w.flight = p.flight;
            w.flown = p.flown;
        }
    }
    if (!input::GrenadeKey(true, p.by)) {
        PutBack("at once (the key not pressed)");
        PutBackDud();
        Log("Grenade: %s's throw not made: the game's grenade key not pressed (bf3 not in front, or no key for \"throw a grenade\" in its controls)", p.by);
        return false;
    }
    // (Steered with the game's delays kept: its data stays the SpawnDelay and 0.1 s more after the count goes down, whichever of the two the count marks.)
    const float keepAfterOut = w.on && !w.delays && data && std::isfinite(d.spawnDelay()) ? std::fmax(d.spawnDelay(), 0.0f) + 0.1f : 0.0f;
    grenade::Begin(g_driver, gr.count(), w.on, w.dud, keepAfterOut);
    QueryPerformanceCounter(&g_keyTime);
    g_throwSlot = gr.slot;
    // (Hidden from the holsters for the longest the key may make it: HideMost, the key let go by keyMost; the hands' bridge and view by its release.)
    ammo::HideGameSlot(gr.slot, static_cast<unsigned>(grenade::HideMost(g_set) * 1000.0f));
    g_underway = true;
    g_viewHold = true;
    if (g_probe.load() >= 1) {
        g_line = Timeline{};
        g_line.on = true;
        g_line.slot = ammo::GameSlotRaw();
        g_line.count = gr.count();
        g_line.drawn = DrawnNow();
        Log("Grenade probe: the key down (%s): the game's weapon in slot %d, %d grenades (%d ready, %d spare), %s", p.by, g_line.slot, g_line.count, gr.loaded,
            gr.spare, DrawnWords(g_line.drawn));
    }
    // The probe at level 2: the look from the key (the memory as it is before the grenade's made); the one from the out once it's out (OnFrame).
    if (g_probe.load() >= 2 && data)
        StartLook(static_cast<uint32_t>(d.projectile()), gr.firing + gd::kProjectile, true);
    g_watch.haveWritten = w.on && p.haveWorld;
    if (g_watch.haveWritten) {
        std::memcpy(g_watch.written, p.worldStart, sizeof(g_watch.written));
        std::memcpy(g_watch.writtenSpeed, p.worldSpeed, sizeof(g_watch.writtenSpeed));
    }
    if (w.on)
        Log("Grenade: %s: the game's throw asked, steered: from (%.2f %.2f %.2f) m (left, up, ahead of its eye) at (%.2f %.2f %.2f) = %.2f m/s along its aim%s%s%s%s",
            p.by, p.start[0], p.start[1], p.start[2], p.speed[0], p.speed[1], p.speed[2], Length3(p.speed), w.delays ? ", its delays 0" : "",
            w.camera ? ", not forced to its camera" : "", w.fly ? ", flown on each frame till it's out" : "", w.dud ? ", a dud" : "");
    else
        Log("Grenade: %s: the game's own throw asked (from its eye, along its aim, at its own speed)%s", p.by, w.dud ? ", a dud" : "");
    return true;
}

// A let-go of the hands' (thrown or dropped): the world's numbers from the room's, the launch in the shot frame, the throw. A drop is made only
// steered (as slow as the hand): the game's own throw from its eye at its own speed is no drop, so without it the grenade goes back, nothing thrown.
// Never mid-way through a sequence of the game's that its switch to the grenade would break (the grenade launcher's shot or its own reload, the gun's
// own reload: the holsters' draws wait for the same, hands.cpp's hf.m320 and hf.gameReload): back in the chest. Whatever isn't thrown is back in the
// chest with the vest's rustle. dud: a test's (its going off put back after).
void ThrowFromHand(const grenade::Result& r, bool thrown, bool dud = false) {
    char by[24];
    std::snprintf(by, sizeof(by), "the %s hand", kHand[r.side == 1 ? 1 : 0]);
    const char* busy = input::M320ShotUnderway()          ? "the grenade launcher's shot is under way"
                       : input::M320GameReloading()       ? "the grenade launcher's own reload is under way"
                       : input::GameReloadSince() < 2500 ? "the game's own reload is under way"
                                                          : nullptr;
    if (busy) {
        Log("Grenade: %s let go %s at %.2f m/s: not thrown: %s (the game's grenade key would cut it short): back in the left chest", by,
            thrown ? "throwing" : "slowly", r.speed, busy);
        PlayOwn("stow", "stow");
        return;
    }
    Plan p;
    p.by = by;
    p.dud = dud;
    p.steer = g_set.steer;
    p.mustSteer = !thrown;
    p.zeroDelays = g_set.zeroDelay;
    p.cameraOff = !g_set.camera;
    p.fly = g_set.fly;
    p.flown = r.sinceOpen;
    if (g_haveWorld) {
        const float* m = g_roomToArms;
        grenade::LaunchIn in;
        for (int i = 0; i < 3; ++i) {
            in.point[i] = m[4 * i] * r.point[0] + m[4 * i + 1] * r.point[1] + m[4 * i + 2] * r.point[2] + m[4 * i + 3] + static_cast<float>(g_origin[i]);
            in.velocity[i] = m[4 * i] * r.velocity[0] + m[4 * i + 1] * r.velocity[1] + m[4 * i + 2] * r.velocity[2];
        }
        in.thrown = thrown;
        // The grenade's data as it is (no throw is with the game: its own): its own start's reach ("start game") and its gravity (the flying copy's).
        Data d;
        const bool data = ReadData(g_grenades.firing, d);
        float gravity = grenade::kGravity;
        if (data) {
            in.gameStart = Length3(d.f(gd::kStart));
            uint8_t proj[gd::kProjectileBytes];
            if (Read(d.projectile(), proj, sizeof(proj)))
                std::memcpy(&gravity, proj + gd::kGravityAt, 4);
        }
        const bool eye = skin::GameShotEye(in.eye), aim = camera::GameWeaponAngles(in.yaw, in.pitch);
        const grenade::Launch l = eye && aim ? grenade::MakeLaunch(g_set, in) : grenade::Launch{};
        if (l.ok) {
            std::memcpy(p.start, l.start, sizeof(p.start));
            std::memcpy(p.speed, l.speed, sizeof(p.speed));
            std::memcpy(p.flight.point, l.startWorld, sizeof(p.flight.point));
            std::memcpy(p.flight.velocity, l.speedWorld, sizeof(p.flight.velocity));
            p.flight.reach = l.reach;
            p.flight.gravity = std::isfinite(gravity) && gravity <= 0.0f && gravity > -40.0f ? gravity : grenade::kGravity;
            p.haveWorld = true;
            std::memcpy(p.worldStart, l.startWorld, sizeof(p.worldStart));
            std::memcpy(p.worldSpeed, l.speedWorld, sizeof(p.worldSpeed));
            Log("Grenade: %s let go %s at %.2f m/s (%s; its fastest 80 ms ended %.3f s before the fingers opened): %.2f m/s asked, %.2f %s, from %.2f m of "
                "the game's eye%s",
                by, thrown ? "throwing" : "slowly (a drop: it goes off where it falls)", r.speed, r.sensedVelocity ? "the controller's own speed" : "by its steps",
                r.endsAgo, l.asked, l.written, l.capped ? "written (capped)" : "written", l.metres,
                !l.pulledIn ? "" : g_set.startHand ? " (pulled in to an arm's length)" : " (pulled in to the game's own start's reach: start game)");
        } else {
            p.steer = false;
            Log("Grenade: %s let go %s at %.2f m/s: its launch not made (%s): the game's own throw", by, thrown ? "throwing" : "slowly", r.speed,
                !eye ? "the game's eye not known" : !aim ? "the game's aim not known" : l.why);
        }
    } else {
        p.steer = false;
        Log("Grenade: %s let go %s at %.2f m/s: the room's place in the world not known: the game's own throw", by, thrown ? "throwing" : "slowly", r.speed);
    }
    if (!thrown && !p.steer) {
        Log("Grenade: %s's drop not made: only a steered throw drops it at the hand (grenades.txt steer 1); the game's own would throw it full: back in "
            "the left chest, nothing thrown",
            by);
        PlayOwn("stow", "stow");
        return;
    }
    if (!BeginThrow(p))
        PlayOwn("stow", "stow");  // (nothing thrown: back in the chest, said by BeginThrow)
}

// ---- weapon.txt's test throws (with the stand-in on) ----
bool TestAllowed(const char* word) {
    if (!input::StandInOn()) {
        Log("Grenade probe: \"%s\" refused: test throws only with the stand-in on (weapon.txt \"standin 1\")", word);
        return false;
    }
    return true;
}
void RunTestThrow(const std::string& args) {
    if (!TestAllowed("grenadethrow"))
        return;
    Plan p;
    p.by = "a test throw";
    p.dud = args.find("live") == std::string::npos;
    if (args.find("game") != std::string::npos) {
        BeginThrow(p);  // (the key alone: the game's own data, a dud unless "live")
        return;
    }
    float yaw = 0.0f, pitch = 0.0f, speed = 0.0f;
    if (std::sscanf(args.c_str(), "%f %f %f", &yaw, &pitch, &speed) != 3 || !std::isfinite(yaw) || !std::isfinite(pitch) || !(speed > 0.0f && speed <= 40.0f)) {
        Log("Grenade probe: \"grenadethrow %s\" not understood: grenadethrow game | <yaw right> <pitch up> <m/s> [live] [zero] [nocamera] [from x y z]",
            args.c_str());
        return;
    }
    constexpr float kRad = 3.14159265f / 180.0f;
    p.speed[0] = -std::sin(yaw * kRad) * std::cos(pitch * kRad) * speed;  // (x left: a throw to the right is -x)
    p.speed[1] = std::sin(pitch * kRad) * speed;
    p.speed[2] = std::cos(yaw * kRad) * std::cos(pitch * kRad) * speed;
    p.start[0] = -0.15f, p.start[1] = -0.15f, p.start[2] = 0.35f;
    if (const size_t from = args.find("from"); from != std::string::npos) {
        float x = 0, y = 0, z = 0;
        if (std::sscanf(args.c_str() + from + 4, "%f %f %f", &x, &y, &z) == 3 && std::isfinite(x) && std::isfinite(y) && std::isfinite(z) &&
            std::sqrt(x * x + y * y + z * z) <= 2.0f)
            p.start[0] = x, p.start[1] = y, p.start[2] = z;
    }
    p.steer = true;
    p.zeroDelays = args.find("zero") != std::string::npos;
    p.cameraOff = args.find("nocamera") != std::string::npos;
    // Its start and speed in the world for the probe's comparison: the shot frame turned back by the game's aim now.
    float eye[3], ay = 0.0f, ap = 0.0f;
    grenade::Basis b;
    if (skin::GameShotEye(eye) && camera::GameWeaponAngles(ay, ap) && grenade::ShotBasis(ay, ap, b)) {
        float d[3];
        grenade::FromShot(b, p.start, d);
        grenade::FromShot(b, p.speed, p.worldSpeed);
        for (int i = 0; i < 3; ++i)
            p.worldStart[i] = eye[i] + d[i];
        p.haveWorld = true;
    }
    BeginThrow(p);
}
void RunTestHand(const std::string& args) {
    if (!TestAllowed("grenadehand"))
        return;
    grenade::Result r;
    r.side = 1;
    if (std::sscanf(args.c_str(), "%f %f %f", &r.velocity[0], &r.velocity[1], &r.velocity[2]) != 3 || !Finite3(r.velocity) || Length3(r.velocity) > 40.0f) {
        Log("Grenade probe: \"grenadehand %s\" not understood: grenadehand <vx> <vy> <vz> [live] [zero] [nocamera] (m/s in the room)", args.c_str());
        return;
    }
    XrPosef grip{};
    if (!input::HandPose(1, grip)) {
        Log("Grenade probe: \"grenadehand\" refused: no right hand (the stand-in's) to throw from");
        return;
    }
    r.point[0] = grip.position.x, r.point[1] = grip.position.y, r.point[2] = grip.position.z;
    r.speed = Length3(r.velocity);
    // As a let-go of the hand's, written and flown on whatever grenades.txt says of steering: the test's own ask (the hand's own start, up to startmost).
    const grenade::Settings kept = g_set;
    g_set.steer = true;
    g_set.zeroDelay = args.find("zero") != std::string::npos;
    g_set.camera = args.find("nocamera") == std::string::npos;
    g_set.fly = true;
    g_set.startHand = true;
    ThrowFromHand(r, true, args.find("live") == std::string::npos);
    g_set = kept;
}

// ---- The hands' events said, heard and felt ----
void Buzz(int side, float amplitude, float seconds) {
    if (side >= 0 && side <= 1 && g_set.buzz > 0.0f)
        input::Buzz(side, amplitude * g_set.buzz, seconds);
}
void PlayOwn(const char* own, const char* otherwise) {
    sounds::Play(sounds::Have(own) ? own : otherwise);
}

void SayEvent(const grenade::Result& r) {
    const int g = r.side, o = r.pinSide;
    switch (r.event) {
    case Event::kTaken:
        Log("Grenade: the %s hand took one from the left chest (%d carried: %d ready, %d spare)%s", kHand[g == 1], g_grenades.count(), g_grenades.loaded,
            g_grenades.spare, g_set.steer ? "" : " (grenades.txt steer 0: thrown as the game throws from its eye)");
        PlayOwn("take_m67", "take");
        Buzz(g, 0.5f, 0.04f);
        break;
    case Event::kHooked:
        Log("Grenade: the %s hand's finger in the ring (its trigger, %.0f cm from the grenade)", kHand[o == 1], r.apart * 100.0f);
        Buzz(o, 0.25f, 0.02f);
        break;
    case Event::kUnhooked:
        Log("Grenade: the ring let go (the %s trigger let go before the pin came out): the pin stays in", kHand[o == 1]);
        break;
    case Event::kBitten:
        Log("Grenade: the pin in the teeth (yank the grenade away to pull it)");
        Buzz(g, 0.25f, 0.02f);
        break;
    case Event::kPinPulled:
        Log("Grenade: the pin out (%s)", r.byTeeth ? "by the teeth" : o == 1 ? "by the right hand's finger" : "by the left hand's finger");
        PlayOwn("pin_m67", "pin_m67");
        if (!r.byTeeth)
            Buzz(o, 0.5f, 0.04f);
        Buzz(g, 0.25f, 0.02f);
        break;
    case Event::kPutBack:
        Log("Grenade: back in the left chest, nothing thrown (%s)", grenade::WhyWords(r.why));
        if (r.why == Why::kPinIn)
            PlayOwn("stow", "stow");
        Buzz(g, 0.25f, 0.02f);
        break;
    case Event::kThrown:
        Buzz(g, 1.0f, 0.08f);
        break;
    default:
        break;
    }
}

}  // namespace

namespace grenades {

void Hands(const HandsIn& in, HandsOut& out) {
    out = HandsOut{};
    g_handsAt = GetTickCount64();
    g_framesWithoutHands = 0;
    g_haveWorld = in.world;
    if (in.world) {
        std::memcpy(g_roomToArms, in.roomToArms, sizeof(g_roomToArms));
        std::memcpy(g_origin, in.origin, sizeof(g_origin));
    }
    grenade::Frame f;
    f.dt = in.dt;
    f.awake = in.awake;
    f.frozen = in.frozen;
    for (int k = 0; k < 2; ++k) {
        const HandIn& h = in.hand[k];
        grenade::Hand& d = f.hand[k];
        d.tracked = h.tracked, d.read = h.read, d.own = h.own, d.empty = h.empty;
        std::memcpy(d.pose, h.pose, sizeof(d.pose));
        d.squeeze = h.squeeze, d.trigger = h.trigger;
        d.sensed = h.sensed;
        std::memcpy(d.velocity, h.velocity, sizeof(d.velocity));
        std::memcpy(d.spin, h.spin, sizeof(d.spin));
    }
    f.body = in.body;
    std::memcpy(f.neck, in.neck, sizeof(f.neck));
    f.yaw = in.yaw;
    f.head = in.head;
    std::memcpy(f.headPose, in.headPose, sizeof(f.headPose));
    f.count = g_grenades.count();
    f.throwPending = g_driver.phase != Phase::kIdle || g_written.dud;  // (a test's dud waiting to be put back: no throw till it is)
    f.sinceThrow = g_driver.sinceDone;
    const grenade::Result r = grenade::Update(g_set, f, g_state);
    for (int k = 0; k < 2; ++k) {
        out.busy[k] = r.busy[k];
        out.atChest[k] = r.atChest[k];
        g_trigger[k] = r.triggerTaken[k];
    }
    out.holding = r.holding ? r.side : -1;
    g_holding = out.holding;
    if (r.refusedSide >= 0)
        Log("Grenade: the %s hand's squeeze at the left chest took nothing: %s", kHand[r.refusedSide == 1], grenade::WhyWords(r.refused));
    if (g_set.log && r.holding) {
        static ULONGLONG s_saidAt = 0;
        if (const ULONGLONG now = GetTickCount64(); now - s_saidAt >= 1000) {
            s_saidAt = now;
            Log("Grenade: held in the %s hand, the pin %s; the other hand %.0f cm from it, its trigger %s", kHand[r.side == 1], r.armed ? "out" : r.hooked ? "hooked" : "in",
                r.apart * 100.0f, r.triggerTaken[r.pinSide == 1 ? 1 : 0] ? "the ring's" : "its own");
        }
    }
    if (r.event == Event::kNone)
        return;
    SayEvent(r);
    if (r.event == Event::kThrown || r.event == Event::kDropped)
        ThrowFromHand(r, r.event == Event::kThrown);
}

void OnFrame() {
    ReadTuning();
    // The game's grenades looked at only while something wants them (grenades on, a throw under way, a test asked, the probe, a test's dud waiting to
    // be put back): nothing read otherwise.
    bool asked = false;
    {
        std::lock_guard lock(g_requestMutex);
        asked = !g_testThrow.empty() || !g_testHand.empty();
    }
    g_grenades = g_set.on || g_driver.phase != Phase::kIdle || asked || g_probe.load() > 0 || g_watch.on || g_written.dud ? FindGrenades() : Grenades{};
    if (g_framesWithoutHands < 1000)
        ++g_framesWithoutHands;
    static LARGE_INTEGER s_frequency{}, s_last{};
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (!s_frequency.QuadPart)
        QueryPerformanceFrequency(&s_frequency);
    const float dt = s_last.QuadPart ? std::fmin(static_cast<float>(now.QuadPart - s_last.QuadPart) / static_cast<float>(s_frequency.QuadPart), 0.1f) : 0.0f;
    s_last = now;
    // weapon.txt's test throws.
    std::string testThrow, testHand;
    {
        std::lock_guard lock(g_requestMutex);
        testThrow.swap(g_testThrow);
        testHand.swap(g_testHand);
    }
    if (!testThrow.empty())
        RunTestThrow(testThrow);
    if (!testHand.empty())
        RunTestHand(testHand);
    // The throw under way.
    grenade::DriverIn di;
    di.dt = dt;
    di.count = g_driver.phase != Phase::kIdle && g_grenades.slot == g_throwSlot ? g_grenades.count() : -1;
    di.rawSlot = ammo::GameSlotRaw();
    di.grenadeSlot = g_throwSlot;
    const bool wasKey = g_driver.phase == Phase::kKey;
    const grenade::DriverOut o = grenade::Step(g_set, di, g_driver);
    if (g_driver.phase != Phase::kKey)
        input::GrenadeKey(false, nullptr);  // (let go: as the game shows the throw, at its most, given up, or never left down)
    if (o.keyUp && wasKey && g_line.on)
        g_line.keyUpAt = SinceKey();
    Written& w = g_written;
    if (o.rewrite && w.on && w.fly) {
        // (Its start kept within the launch's reach of the eye, the copy flying on: grenade.h's Rewrite.)
        float eye[3], yaw = 0.0f, pitch = 0.0f, start[3], speed[3], metres = 0.0f, startWorld[3], speedWorld[3];
        if (skin::GameShotEye(eye) && camera::GameWeaponAngles(yaw, pitch) &&
            grenade::Rewrite(g_set, w.flight, w.flown + g_driver.since, eye, yaw, pitch, start, speed, &metres, startWorld, speedWorld)) {
            if (StillOurs(w) && Write(w.firing + gd::kStart, start, 12) && Write(w.firing + gd::kSpeed, speed, 12)) {
                std::memcpy(w.start, start, sizeof(w.start));
                std::memcpy(w.speed, speed, sizeof(w.speed));
                ++w.rewrites;
                // (The probe compares the grenade's real flight with what was written last before it was out.)
                if (g_watch.haveWritten) {
                    std::memcpy(g_watch.written, startWorld, sizeof(g_watch.written));
                    std::memcpy(g_watch.writtenSpeed, speedWorld, sizeof(g_watch.writtenSpeed));
                }
            } else {
                ++w.refusedWrites;
            }
        }
    }
    if (o.spawnedNow) {
        Log("Grenade: out %.3f s after the key (the game's count %d -> %d)%s", g_driver.spawnAt, g_driver.countAtKey, g_grenades.count(),
            g_driver.slotSeen ? "" : "; its grenade never the game's weapon meanwhile");
        // By the clock: made between the last frame's read of its count and this one's (the driver's own clock runs a frame ahead: its first step counts
        // the key's own frame), taken as the middle: what the probe's samples (by the clock) are put back to.
        const float now = SinceKey();
        const float outAt = g_lastFrameSinceKey >= 0.0f && g_lastFrameSinceKey <= now ? 0.5f * (g_lastFrameSinceKey + now) : now;
        if (g_probe.load() >= 1)
            Log("Grenade probe: out between +%.3f and +%.3f s after the key by the clock (taken as +%.3f s; the driver's clock +%.3f s)",
                g_lastFrameSinceKey >= 0.0f ? g_lastFrameSinceKey : now, now, outAt, g_driver.spawnAt);
        // (A look from the key always gets its out, "grenadeprobe" turned down meanwhile or not; one from the out only at level 2.)
        const bool waiting = g_watch.on && g_watch.waiting;
        if (waiting || g_probe.load() >= 2) {
            float eye[3] = {};
            const bool haveEye = skin::GameShotEye(eye);
            if (waiting || StartLook(static_cast<uint32_t>(ReadPointer(g_grenades.firing + gd::kProjectile)), g_grenades.firing + gd::kProjectile, false)) {
                for (int i = 0; i < 3; ++i)
                    g_lookEye[i] = eye[i];
                g_lookEyeKnown = haveEye;
                g_watch.waiting = false;
                g_watch.spawnAt = outAt;
                g_lookOut = true;  // (after the eye: the look's thread reads it once it sees this)
            }
        }
    }
    if (o.restore)
        PutBack(o.gaveUpNow ? "(given up)" : "(its grenade out)");
    if (o.gaveUpNow) {
        Log("Grenade: no grenade out %.1f s after the key: the throw given up (the game not ready for another? a scripted moment? its key not taken?)",
            g_driver.since);
        if (g_watch.on && g_watch.waiting) {  // (the look from the key: over, no look from an out)
            g_watch.waiting = false;
            g_lookOff = true;
        }
    }
    if (o.dudBack)
        PutBackDud();
    if (g_driver.phase == Phase::kIdle && (g_written.on || g_written.dud)) {
        PutBack("(the throw over)");  // (never left written past the throw)
        PutBackDud();
    }
    StepWatch();
    // The hands not stepping (the mod's hands turned off, the headset's frames stopped, a gun's seat): a grenade held goes back, and nothing is left
    // claimed (no trigger kept the ring's, no hand kept busy) for whatever runs without them. Frames without Hands, not one long frame (Hands ran in it).
    if (g_handsAt && g_framesWithoutHands >= kHandsStaleFrames && GetTickCount64() - g_handsAt > kHandsStaleMs &&
        (g_state.holding || g_holding.load() >= 0 || g_trigger[0].load() || g_trigger[1].load())) {
        if (g_state.holding)
            Log("Grenade: back in the left chest, nothing thrown (the hands not stepping: the mod's hands off or the headset's frames stopped)");
        grenade::Result dropped;
        if (g_state.holding)
            grenade::PutBack(g_state, dropped, Why::kAsleep);
        g_holding = -1;
        g_trigger[0] = g_trigger[1] = false;
    }
    // The probe's timeline: each change for kProbeSeconds from the key, then the summary.
    if (g_line.on) {
        Timeline& t = g_line;
        t.at = SinceKey();
        const int slot = ammo::GameSlotRaw(), count = g_grenades.slot == g_throwSlot ? g_grenades.count() : -1, drawn = DrawnNow();
        if (slot != t.slot) {
            Log("Grenade probe: +%.3f s: the game's weapon in slot %d (was %d)", t.at, slot, t.slot);
            if (slot == g_throwSlot && t.slotAt < 0.0f)
                t.slotAt = t.at;
            if (slot != g_throwSlot && t.slotAt >= 0.0f && t.slotGoneAt < 0.0f)
                t.slotGoneAt = t.at;
            t.slot = slot;
        }
        if (slot == g_throwSlot && !t.asked) {
            t.asked = true;
            skin::ProbeFirstPersonDraws(3);  // (weapon.txt "fpunknown"'s lines: the grenade's own first-person draws, if the game draws it)
        }
        if (count != t.count) {
            Log("Grenade probe: +%.3f s: its grenades %d (were %d)", t.at, count, t.count);
            if (count >= 0 && t.count >= 0 && count < t.count && t.countAt < 0.0f)
                t.countAt = t.at;
            t.count = count;
        }
        if (drawn != t.drawn) {
            Log("Grenade probe: +%.3f s: %s (was: %s)", t.at, DrawnWords(drawn), DrawnWords(t.drawn));
            if (drawn == 0 && t.drawnGoneAt < 0.0f)
                t.drawnGoneAt = t.at;
            if (drawn != 0 && t.drawnGoneAt >= 0.0f && t.drawnBackAt < 0.0f)
                t.drawnBackAt = t.at;
            t.drawn = drawn;
        }
        if (t.at >= kProbeSeconds) {
            t.on = false;
            // (Past the probe's own window, kProbeSeconds, its unit after it: the review of 2026-12-02 found the words of its first 3 s left here.)
            char past[32];
            std::snprintf(past, sizeof(past), "past %.0f", static_cast<double>(kProbeSeconds));
            Log("Grenade probe: the throw's summary: the key held %.3f s; its grenade the game's weapon %s; its count down %s; the gun in the hands %s",
                t.keyUpAt,
                t.slotAt < 0.0f ? "never" : (std::string("from +") + std::to_string(t.slotAt).substr(0, 5) + " to " + (t.slotGoneAt < 0.0f ? std::string(past) : "+" + std::to_string(t.slotGoneAt).substr(0, 5)) + " s").c_str(),
                t.countAt < 0.0f ? "never" : (std::string("at +") + std::to_string(t.countAt).substr(0, 5) + " s").c_str(),
                t.drawnGoneAt < 0.0f ? "drawn throughout (the game kept it)" : (std::string("not drawn from +") + std::to_string(t.drawnGoneAt).substr(0, 5) + " to " + (t.drawnBackAt < 0.0f ? std::string(past) : "+" + std::to_string(t.drawnBackAt).substr(0, 5)) + " s").c_str());
        }
    }
    g_underway = grenade::Busy(g_driver) || (g_throwSlot >= 0 && ammo::GameSlotRaw() == g_throwSlot && g_driver.phase != Phase::kIdle);
    // (Both by "hide" on by the key's lateness, as the give-up: grenade::HideFor.)
    const float hideFor = grenade::HideFor(g_set, g_driver);
    g_bridge = g_driver.phase != Phase::kIdle && g_driver.since <= hideFor;
    // The hands' view through the throw (throwview hands): on till it's over and the game draws the gun again, at most "hide" from the key (ViewHeld).
    const int gunAgo = skin::GunDrawnFramesAgo();
    g_viewHold = grenade::ViewHeld(g_viewHold.load(std::memory_order_relaxed), g_underway.load(std::memory_order_relaxed), gunAgo >= 0 && gunAgo <= 2,
                                   SinceKey(), hideFor);
    g_lastFrameSinceKey = g_driver.phase != Phase::kIdle ? SinceKey() : -1.0f;
}

bool On() {
    return g_on.load(std::memory_order_relaxed);
}

bool Holding(int hand) {
    return (hand == 0 || hand == 1) && g_holding.load(std::memory_order_relaxed) == hand;
}

bool TriggerTaken(int hand) {
    return (hand == 0 || hand == 1) && g_trigger[hand].load(std::memory_order_relaxed);
}

bool ThrowUnderway() {
    return g_underway.load(std::memory_order_relaxed);
}

bool BridgeSwitch() {
    return g_bridge.load(std::memory_order_relaxed);
}

unsigned BridgeMs() {
    return g_bridgeMs.load(std::memory_order_relaxed);
}

bool ThrowViewHands() {
    return g_on.load(std::memory_order_relaxed) && g_throwHands.load(std::memory_order_relaxed) && g_viewHold.load(std::memory_order_relaxed);
}

int ProbeLevel() {
    return g_probe.load(std::memory_order_relaxed);
}

void SetProbe(int level) {
    level = level < 0 ? 0 : level > 2 ? 2 : level;
    if (g_probe.exchange(level) != level)
        Log("Grenade probe: %s", level == 0 ? "off" : level == 1 ? "each throw's lines (weapon.txt grenadeprobe 1)" : "each throw's lines and its grenade's flight looked for in the game's memory (grenadeprobe 2)");
}

void TestThrow(const char* args) {
    std::lock_guard lock(g_requestMutex);
    g_testThrow = args && *args ? args : "game";
}

void TestHand(const char* args) {
    std::lock_guard lock(g_requestMutex);
    g_testHand = args ? args : "";
    if (g_testHand.empty())
        g_testHand = " ";
}

}  // namespace grenades
