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
#include "grenadedraw.h"
#include "grenaderows.h"
#include "grenadewalk.h"
#include "ground.h"
#include "input.h"
#include "log.h"
#include "m67rows.h"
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
    uintptr_t weaponData = 0;  // its WeaponFiringData (the firing state's +0x94: DeployTime at +0x0C, "deploy 0"), 0 not found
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
        if (firing && ReadPointer(firing) == gd::kFiringVtable) {
            g.firing = firing;
            g.weaponData = weaponData;
        }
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
    // The instant copy's two more at the key (grenades.txt "visual copy", "deploy 0"; grenade-hand.md section 4), put back with the rest: the shot's
    // SpawnVisualAtWeaponBone (a byte, written 0), the firing data's DeployTime (written 0, only on the M67's own: its next three floats its fingerprint).
    bool visual = false;
    uint8_t visualWas = 0;
    bool deploy = false;
    uintptr_t weaponData = 0;
    float deployWas = 0.0f;
};
Written g_written;

// The M67's WeaponFiringData at weaponData: its DeployTime's next three floats the M67's own (0.0, 0.25, 2.0): nothing written on anything else.
bool DeployPrint(uintptr_t weaponData) {
    float print[3];
    return weaponData && Read(weaponData + gd::kDeployPrint, print, sizeof(print)) && print[0] == gd::kDeployPrintWant[0] &&
           print[1] == gd::kDeployPrintWant[1] && print[2] == gd::kDeployPrintWant[2];
}

// The place still the grenade's FiringFunctionData, holding what was last written there (and the two more, written at the key, as left).
bool StillOurs(const Written& w) {
    float shot[11];
    if (!(w.firing && ReadPointer(w.firing) == gd::kFiringVtable && Read(w.firing + gd::kStart, shot, sizeof(shot)) &&
          std::memcmp(shot, w.start, sizeof(w.start)) == 0 && std::memcmp(shot + 8, w.speed, sizeof(w.speed)) == 0))
        return false;
    uint8_t visual = 1;
    if (w.visual && !(Read(w.firing + gd::kVisualAtBone, &visual, 1) && visual == 0))
        return false;
    float deploy = 1.0f;
    if (w.deploy && !(DeployPrint(w.weaponData) && Read(w.weaponData + gd::kDeployTime, &deploy, 4) && deploy == 0.0f))
        return false;
    return true;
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
    if (w.visual)
        ok = Write(w.firing + gd::kVisualAtBone, &w.visualWas, 1) && ok;
    if (w.deploy)
        ok = (force ? DeployPrint(w.weaponData) : true) && Write(w.weaponData + gd::kDeployTime, &w.deployWas, 4) && ok;
    Log("Grenade: the game's data put back %s%s (%d frames of the flying copy written%s)%s%s", when, ok ? "" : ": a write failed", w.rewrites,
        w.refusedWrites ? ", some refused" : "", w.visual ? ", its visual at the weapon's bone again" : "", w.deploy ? ", its deploy time again" : "");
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
std::atomic<bool> g_throwHands{false};  // grenades.txt "throwview hands" (g_set's, for skin.cpp's threads)
// This throw's view by its own copy (grenade::ThrowHands with its copy drawn, set at its key; cleared there and once the view's hold ends): only a throw
// whose copy left the hand drawn forces the hands' view. A throw with none (the hold owed, the run's first take before the game drew its M67, a hand not
// drawn, a copy that couldn't start, a test's flown unseen) keeps "throwview" as said, so the game's throw arm and its grenade show as before.
std::atomic<bool> g_copyView{false};
std::atomic<bool> g_showsHold{false};   // grenades on, "show 1" and the hold measured (ShowsHold: skin.cpp's threads)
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
    g_showsHold = grenade::ShowOn(s) && grenaderows::HoldReady();  // (skin.cpp: the M67 drawn in the hand, kept as the game drew it)
    g_bridgeMs = static_cast<unsigned>(grenade::HideMost(s) * 1000.0f);  // (the bridge's longest: BridgeSwitch ends it by the key's own release)
    g_throwHands = s.throwHands;  // ("throwview hands" alone: the instant copy forces the view only for a throw whose copy is drawn, g_copyView)
    if (grenade::InstantRefused(s))
        Log("Grenade: grenades.txt \"instant 1\" refused with steer 0: the game's own throw starts from its eye (instant needs steer 1)");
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
    if (exists && s.on) {
        const grenaderows::Owed* owed = grenaderows::Missing();
        Log("Grenade: the grenade in the hand: %s; the instant copy %s; walls %s, converge %s, the ring %s; late %.2f s, lead %.0f ms; at the key: visual %s, "
            "deploy %s",
            !s.show ? "off (show 0)" : grenaderows::HoldReady() ? "drawn in the holding hand, its pin and ring" : "not drawn yet (its hold not measured)",
            grenade::InstantOn(s) ? (grenaderows::HoldReady() ? "on (it leaves the hand at the let-go)"
                                                              : "on once the hold is drawn (not measured yet: each throw as before)")
                                  : s.steer ? "off (instant 0)" : "off (steer 0)",
            s.walls ? "on" : "off", s.converge ? "on" : "off", s.ring ? "falls" : "vanishes", grenade::LateFor(s),
            grenade::LeadFor(s, m67rows::kLeadMeasured, m67rows::kLead) * 1000.0f,
            grenade::VisualCopyOn(s, m67rows::kVisualCopy) ? "copy (0 written)" : "the game's", grenade::DeployZeroOn(s, m67rows::kDeployZero) ? "0" : "the game's");
        if (owed && s.show)
            Log("Grenade: the hold's rows owed (grenaderows.h): %s, by %s", owed->what, owed->from);
        if (grenaderows::InvertedRefused(s.leftHold))
            Log("Grenade: %s: the left hand's grenade mirrored across its fuze-and-spoon plane (Z1) as before: the fingers have no fit for it turned "
                "over (the one fit closes round the body as Z1 places it; the right's grip, that fit mirrored, would no longer match the right's own "
                "body: grenaderows.h kInvertedFitted)",
                s.leftHold == 1 ? "grenades.txt \"lefthold inverted\" refused" : "the fitter's inverted hold (grenaderows.h kLeftInverted) not taken");
    }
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

// ---- The grenade in the hand and the instant throw (grenadedraw.h, grenaderows.h, m67rows.h, docs/research/grenade-hand.md) ----
// The copy that leaves the hand at the let-go (grenades.txt "instant", on with steer 1): flown here, on the render thread at Present (its clock, its
// bounces off what its path's sweeps hit, the floor), its state a lead ahead written as the game's start and speed each frame till the game's grenade
// is out (WriteAhead: the start never further out than the eye's own sweep proved clear), drawn by skin.cpp from the state latched once a frame (Latch)
// till the game's own grenade takes over (seen drawn near it, else its count's drop and a frame), the late cut-off with no grenade out, or the hands
// stale. It flies on unseen past the late cut-off while the data stays written (a late out continues its path) and ends when the data's put back.
// A player's own throw starts it only from the body drawn in the hand (the hold measured, its hand's glove drawn): else the throw as before. Only a
// test's (weapon.txt "grenadehand") flies with nothing drawn, for the record. Nothing of it with grenades off: g_copy never starts and the latched
// state stays empty.
namespace gdraw = grenadedraw;

uint32_t g_frame = 0;                      // OnFrame's count (the render thread): the hide rules' frames
std::atomic<uint32_t> g_frameNow{0};       // ... for the other threads
std::mutex g_drawMutex;                    // g_draw and g_bodySeen
gdraw::Latched g_draw;                   // the latched state skin.cpp draws (DrawNow)
struct BodySeen {
    uint32_t frame = 0;                    // g_frameNow when skin.cpp drew it
    bool have = false;
    float arms[12] = {};                   // its mesh into the arms' space
    int origin[3] = {};
};
BodySeen g_bodySeen[2];
std::atomic<bool> g_handedOver{false};     // the game's grenade seen drawn near the copy: the copy drawn no more ...
std::atomic<float> g_handoverApart{-1.0f}; // ... this far from it (m) then
std::mutex g_printMutex;                   // g_printPlaces
gdraw::PrintPlaces g_printPlaces;          // where the game's grenades were drawn this throw (one lying there before isn't this throw's)
std::atomic<bool> g_watchWorld{false};     // skin.cpp's watch of the world's draws wanted (WatchingWorld)
std::atomic<float> g_copyAt[3];            // the copy's place now (the game's world) and in the arms' space, for the watch
std::atomic<float> g_copyArms[3];
std::atomic<bool> g_copyFlying{false};
std::atomic<float> g_gripShare[2], g_hookShare[2];

// The pin and its ring through the throw (RingPose's modes): in with the body, hooked and sliding out, on the pin hand's index, gone. On the finger and
// falling only with the ring's rows measured (grenaderows::RingReady); till then it's gone at the out (and the loose ring isn't built: grenade-hand.md).
struct RingLife {
    gdraw::Ring mode = gdraw::Ring::kIn;
    int hand = -1;            // the pin hand (hooked, on the finger)
    float slide = 0.0f;       // hooked: how far out
    int frames = 0;           // on the finger: frames since the out
    float sinceOut = 0.0f;
};
RingLife g_ring;

// weapon.txt "grenadehold": a still hold for pictures (the stand-in on): its hand, till when (GetTickCount64), the pin out.
struct TestHoldReq {
    int side = -1;
    ULONGLONG until = 0;
    bool pinOut = false;
};
TestHoldReq g_testHold;
std::string g_testHoldAsk;  // under g_requestMutex

// One sweep asked of the game (ground::Sweep) for the copy: the path's (a stretch of its flight a couple of frames ahead) or the eye's (the game's eye
// to the copy a lead and a couple of frames ahead).
struct Ask {
    uint32_t serial = 0;       // 0: none
    float at = 0.0f;           // the copy's clock when asked
    float t0 = 0.0f, t1 = 0.0f;  // the path's: the stretch of the copy's clock it covers
    int bounces = 0;           // the path's: the copy's bounces when asked (an answer after another bounce is stale)
    float from[3] = {}, to[3] = {};
};
constexpr int kAsks = 6;
constexpr uint32_t kPathFlags = 0xB5;   // ground.h's rays' own (the terrain, buildings, crates, cars)
constexpr uint32_t kEyeFlags = 0x95;    // knifestrike::kFlags: the soldiers stop it too
constexpr float kFrameS = 1.0f / 72.0f;
struct CopyRun {
    bool on = false;            // flying: its clock runs and its state is written while the throw's data is
    gdraw::Copy copy;
    float t = 0.0f;             // s since the let-go
    float lead = gdraw::kLeadDefault;
    bool drawable = false;      // its turn and middle known (the body drawn in the hand at the let-go): skin.cpp draws it; else it flies unseen
    float bounce = gdraw::kBounce, restBelow = gdraw::kRestBelow;  // the game's own (GrenadeEntityData), read at the let-go
    Ask path[kAsks], eye[kAsks];
    gdraw::EyeLine line;        // the newest eye sweep answered ...
    float lineAt = -1.0f;       // ... asked at this clock
    bool sweeps = false;        // any sweep taken (ground on)
    int pathHits = 0, lost = 0, proven = 0, unproven = 0, guarded = 0;
    bool countDropped = false;
    uint32_t countFrame = 0;
    bool gameDrawn = false;
    uint32_t gameDrawnFrame = 0;
    float gameApart = -1.0f;
    bool hidden = false;        // hidden for good (HideEnds): drawn no more, flown on for the writes
    gdraw::Hide hide = gdraw::Hide::kNoCopy;
    float hiddenAt = 0.0f;
    bool blocked = false;       // this frame's line from the eye answered blocked: not drawn this frame
    float sweptTo = 0.0f;       // its path asked to this clock (0 at the let-go: its first ask from the hand; a bounce's time after it): PathStretches
    bool pending = false;       // a path's hit still ahead of the copy's clock: bounced when the clock gets there
    float pendingAt = 0.0f;
    int pendingBounces = 0;
    float pendingPoint[3] = {}, pendingNormal[3] = {};
    float written[3] = {};      // the last start written (the world)
    bool haveWritten = false, writtenProven = false;
    int side = -1;
};
CopyRun g_copy;

// A wide string's path beside the DLL (grenades.txt's way).
void BesideDll(const wchar_t* name, wchar_t* out, size_t size) {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&BesideDll), &self);
    out[0] = 0;
    if (!GetModuleFileNameW(self, out, static_cast<DWORD>(size)))
        return;
    if (wchar_t* slash = wcsrchr(out, L'\\'))
        wcscpy_s(slash + 1, size - static_cast<size_t>(slash + 1 - out), name);
}

// ---- The record (grenadeprobe 3): its lines kept in memory on whichever thread takes them, appended to build\m67\record.txt at the throw's summary
// (never a file opened by a draw's thread mid-frame) ----
std::mutex g_recordMutex;
std::string g_record;
constexpr size_t kRecordMost = 2u << 20;  // bytes kept unwritten at most (a throw's hold frames are about 0.3 MB)
uint32_t g_recordFrame = 0;               // the last frame a hold was recorded in (once a frame)
std::atomic<int> g_recordHolds{0};        // hold frames recorded (taken on the draws' threads)
std::atomic<int> g_recordDraws{0};        // world draws recorded near this throw's copy (from 0 at each copy's start)
constexpr int kRecordDrawsMost = 4000;    // ... at most: the throw's whole watch (from the key till the out and 0.5 s), each place once a frame
// The world's draws recorded in this frame: the same draw at the same place again (the other eye, another pass of it) adds nothing to the path the
// fingerprint is found by, so it's recorded once a frame (and the player's own draws near the copy as it leaves the hand don't fill the record before
// the game's grenade is out). Under g_recordMutex.
struct RecordedDraw {
    unsigned count = 0, start = 0;
    int base = 0;
    float at[3] = {};
};
constexpr int kRecordedKept = 64;
RecordedDraw g_recordedNow[kRecordedKept];
int g_recordedCount = 0;
uint32_t g_recordedFrame = 0;
void RecordLine(const char* line) {
    std::lock_guard lock(g_recordMutex);
    if (g_record.size() + std::strlen(line) + 2 > kRecordMost)
        return;
    g_record += line;
    g_record += "\r\n";
}
void RecordFlush() {
    std::string out;
    {
        std::lock_guard lock(g_recordMutex);
        out.swap(g_record);
    }
    if (out.empty())
        return;
    wchar_t dir[MAX_PATH], path[MAX_PATH];
    BesideDll(L"m67", dir, MAX_PATH);
    CreateDirectoryW(dir, nullptr);
    BesideDll(L"m67\\record.txt", path, MAX_PATH);
    FILE* f = nullptr;
    if (_wfopen_s(&f, path, L"ab") != 0 || !f) {
        Log("Grenade record: build\\m67\\record.txt not written (%u bytes)", static_cast<unsigned>(out.size()));
        return;
    }
    std::fwrite(out.data(), 1, out.size(), f);
    std::fclose(f);
    Log("Grenade record: %u bytes added to m67\\record.txt beside the DLL (%d hold frames so far, %d world draws near the last throw's copy%s)",
        static_cast<unsigned>(out.size()), g_recordHolds.load(), g_recordDraws.load(), g_recordDraws.load() >= kRecordDrawsMost ? ": its most, more left out" : "");
}

// The body as skin.cpp drew it in that hand within the last 3 frames, into the world (the game's): false otherwise (the hold not drawn: owed, a hand
// not drawn, "show 0").
bool BodyWorld(int side, float* world) {
    if (side != 0 && side != 1)
        return false;
    std::lock_guard lock(g_drawMutex);
    const BodySeen& b = g_bodySeen[side];
    if (!b.have || g_frame - b.frame > 3u)
        return false;
    std::memcpy(world, b.arms, 12 * sizeof(float));
    for (int i = 0; i < 3; ++i)
        world[i * 4 + 3] += static_cast<float>(b.origin[i]);
    return gdraw::IsRigid(world, 5e-3f);
}

// The copy's sweeps: the answers taken (a path's hit bounces it; the eye's newest kept as the clear line), and the next asked: each frame one from the
// eye and the path's next stretch (one sweep; two or three where its frame has more to cover: its first from the hand, a hitch, a bounce answered late).
// A sweep's hit on the player's own body (the copy leaves from inside his capsule; the eye's line starts in it), or on a soldier's while his own isn't
// known: passed by, as the knife's casts pass his own by (knifestrike.h).
bool SelfHit(const ground::SweepHit& hit) {
    if (!hit.hit || hit.what != ground::kCharacter)
        return false;
    const uint32_t self = input::PlayerPhysics();
    return !self || hit.entity == self;
}
// The copy bounced at a hit (a path's sweep's, or the floor's: its clock at the hit's time or later): every path sweep asked before it is stale, and its
// new path is swept from the hit on (sweptTo: the stretch from the bounce to the next ask's start is never left unswept).
void BounceAt(float t, const float point[3], const float normal[3]) {
    CopyRun& c = g_copy;
    const float at = std::max(t, c.copy.flight.since);
    if (gdraw::Bounce(c.copy, at, point, normal, c.bounce, c.restBelow)) {
        ++c.pathHits;
        for (Ask& stale : c.path)
            stale.serial = 0;  // (asked along the path before this bounce)
        c.sweptTo = at;
    }
}
void TakeSweeps() {
    CopyRun& c = g_copy;
    for (Ask& a : c.path) {
        if (!a.serial)
            continue;
        ground::SweepHit hit;
        const int back = ground::SweepBack(a.serial, hit);
        if (back == 0 && c.t - a.at <= gdraw::kSweepLost)
            continue;
        a.serial = 0;
        if (back <= 0) {
            ++c.lost;
        } else if (hit.hit && !SelfHit(hit) && a.bounces == c.copy.flight.bounces && !c.copy.flight.resting) {
            const float th = a.t0 + (a.t1 - a.t0) * std::clamp(hit.along, 0.0f, 1.0f);
            if (th > c.t) {
                // (Still ahead: bounced when the clock gets there, the nearer of two kept.)
                if (!c.pending || th < c.pendingAt) {
                    c.pending = true;
                    c.pendingAt = th;
                    c.pendingBounces = a.bounces;
                    std::memcpy(c.pendingPoint, hit.point, sizeof(c.pendingPoint));
                    std::memcpy(c.pendingNormal, hit.normal, sizeof(c.pendingNormal));
                }
            } else {
                c.pending = false;
                BounceAt(th, hit.point, hit.normal);
                break;
            }
        }
    }
    if (c.pending && (c.pendingBounces != c.copy.flight.bounces || c.copy.flight.resting))
        c.pending = false;  // (another bounce came first: its path is another)
    if (c.pending && c.t >= c.pendingAt) {
        c.pending = false;
        BounceAt(c.pendingAt, c.pendingPoint, c.pendingNormal);
    }
    for (Ask& a : c.eye) {
        if (!a.serial)
            continue;
        ground::SweepHit hit;
        const int back = ground::SweepBack(a.serial, hit);
        if (back == 0 && c.t - a.at <= gdraw::kSweepLost)
            continue;
        if (back <= 0) {
            ++c.lost;
        } else if (a.at >= c.lineAt && !SelfHit(hit)) {
            const float d[3] = {a.to[0] - a.from[0], a.to[1] - a.from[1], a.to[2] - a.from[2]};
            const float length = Length3(d);
            if (length > 1e-4f) {
                c.line.have = true;
                c.line.hit = hit.hit;
                c.line.metres = hit.hit ? length * std::clamp(hit.along, 0.0f, 1.0f) : length;
                for (int i = 0; i < 3; ++i)
                    c.line.dir[i] = d[i] / length;
                c.lineAt = a.at;
            }
        }
        a.serial = 0;
    }
    if (c.line.have && c.t - c.lineAt > gdraw::kSweepLost)
        c.line = gdraw::EyeLine{};  // (too old to stand for the line now)
}
void AskSweeps(const float eye[3], bool haveEye) {
    CopyRun& c = g_copy;
    if (!g_set.walls || c.copy.flight.resting)
        return;
    const auto freeSlot = [](Ask* asks) -> Ask* {
        for (int k = 0; k < kAsks; ++k)
            if (!asks[k].serial)
                return &asks[k];
        return nullptr;
    };
    // The path: from where the last ask left off to a couple of frames past the copy's clock (grenadedraw.h PathStretches), so the stretches tile its
    // flight whatever the frame's time: the first frame's from the hand (sweptTo 0: this runs from the Present after the let-go's), a 60 Hz frame's or a
    // hitch's whole, a bounce's from its hit (BounceAt). Answered a frame or two late: a hit still ahead bounces it when its clock gets there, one passed
    // bounces it from where it met. A stretch not asked (no ask free, a place not finite, or refused: the queue full, the ground off) is counted lost: the
    // floor check takes over (OnFrame), never a stretch left unswept with nothing said.
    int open = 0;
    for (const Ask& a : c.path)
        open += a.serial == 0;
    float at[gdraw::kSweepPieces + 1];
    const int n = gdraw::PathStretches(c.sweptTo, c.t, open, at);
    if (n == 0 && open == 0 && c.t + gdraw::kSweepAhead > c.sweptTo) {
        ++c.lost;  // (every ask still out: this stretch given up to the floor check)
        c.sweptTo = c.t + gdraw::kSweepAhead;
    }
    for (int k = 0; k < n; ++k) {
        Ask* a = freeSlot(c.path);
        float p0[3], p1[3];
        gdraw::CopyAt(c.copy, at[k], nullptr, p0, nullptr);
        gdraw::CopyAt(c.copy, at[k + 1], nullptr, p1, nullptr);
        const uint32_t serial = a && Finite3(p0) && Finite3(p1) ? ground::Sweep(p0, p1, kPathFlags) : 0;
        if (!serial) {
            ++c.lost;
            continue;
        }
        a->serial = serial;
        a->t0 = at[k], a->t1 = at[k + 1];
        a->at = c.t;
        a->bounces = c.copy.flight.bounces;
        std::memcpy(a->from, p0, sizeof(p0));
        std::memcpy(a->to, p1, sizeof(p1));
        c.sweeps = true;
    }
    if (n > 0)
        c.sweptTo = at[n];
    if (!haveEye)
        return;
    if (Ask* a = freeSlot(c.eye)) {
        float p[3];
        gdraw::CopyAt(c.copy, c.t + c.lead + 2.0f * kFrameS, nullptr, p, nullptr);
        if (Finite3(p)) {
            a->serial = ground::Sweep(eye, p, kEyeFlags);
            a->at = c.t;
            std::memcpy(a->from, eye, 12);
            std::memcpy(a->to, p, sizeof(p));
            c.sweeps = c.sweeps || a->serial != 0;
        }
    }
}
// The floor under the copy where no sweep answers for it (walls 0, ground off, the answers lost): the game's ground under its place, a bounce off it.
void FloorCheck() {
    CopyRun& c = g_copy;
    if (c.copy.flight.resting)
        return;
    float p[3], v[3];
    gdraw::CopyAt(c.copy, c.t, nullptr, p, v);
    if (!Finite3(p) || v[1] >= 0.0f)
        return;
    const float from[3] = {p[0], p[1] + 0.5f, p[2]};
    ground::Hit h;
    if (!ground::Down(from, 6.0f, h) || h.source == ground::kNone || h.source == ground::kNothing)
        return;
    const float above = (p[0] - h.point[0]) * h.normal[0] + (p[1] - h.point[1]) * h.normal[1] + (p[2] - h.point[2]) * h.normal[2];
    if (above > c.copy.radius)
        return;
    float onPlane[3];
    for (int i = 0; i < 3; ++i)
        onPlane[i] = p[i] - h.normal[i] * above;
    BounceAt(c.t, onPlane, h.normal);  // (as a path's hit: the asks along the old path stale, the new one swept from here)
}

// The copy's end for good in the drawing (flown on unseen while the data stays written), said once.
void HideCopy(gdraw::Hide why) {
    CopyRun& c = g_copy;
    if (c.hidden)
        return;
    c.hidden = true;
    c.hide = why;
    c.hiddenAt = c.t;
    float p[3];
    gdraw::CopyAt(c.copy, c.t, nullptr, p, nullptr);
    char line[480];
    std::snprintf(line, sizeof(line),
                  "Grenade: the copy hidden %.3f s after the let-go (%s)%s; at (%.2f %.2f %.2f); %d bounces, %d sweeps lost, writes %d proven clear, %d "
                  "within the launch's reach, %d past the guard",
                  c.t, gdraw::HideName(why), c.drawable ? "" : " (flown unseen: the hold isn't drawn yet)", p[0], p[1], p[2], c.copy.flight.bounces, c.lost,
                  c.proven, c.unproven, c.guarded);
    Log("%s", line);
    if (g_probe.load() >= 3) {
        char rec[640];
        std::snprintf(rec, sizeof(rec),
                      "handover %.3f %s copy %.3f %.3f %.3f written %.3f %.3f %.3f %s game %.3f",
                      c.t, gdraw::HideName(why), p[0], p[1], p[2], c.written[0], c.written[1], c.written[2],
                      !c.haveWritten ? "none" : c.writtenProven ? "proven" : "unproven", c.gameApart);
        RecordLine(rec);
    }
}
void EndCopy(const char* why) {
    CopyRun& c = g_copy;
    if (!c.on)
        return;
    if (!c.hidden)
        HideCopy(gdraw::Hide::kStale);
    for (Ask& a : c.path)
        a.serial = 0;
    for (Ask& a : c.eye)
        a.serial = 0;
    c.on = false;
    g_copyFlying = false;
    g_watchWorld = false;
    Log("Grenade: the copy's flight over (%s): %.2f s", why, c.t);
}

// The pin and ring through a frame of the hands (Hands): in, hooked and sliding, out onto the finger (with its rows) or gone, falling.
void StepRing(const grenade::Result& r, const grenades::HandsIn& in) {
    RingLife& g = g_ring;
    if (r.event == Event::kTaken)
        g = RingLife{};
    if (r.holding && !r.armed && r.event != Event::kPinPulled) {
        g.mode = r.hooked ? gdraw::Ring::kHooked : gdraw::Ring::kIn;
        g.hand = r.hooked ? r.pinSide : -1;
        g.slide = r.hooked && g_set.pinPull > 0.0f ? std::clamp((r.apart - g_state.hookApart) / g_set.pinPull, 0.0f, 1.0f) : 0.0f;
        return;
    }
    if (r.event == Event::kPinPulled) {
        const bool finger = !r.byTeeth && grenaderows::RingReady() && (r.pinSide == 0 || r.pinSide == 1);
        g.mode = finger ? gdraw::Ring::kOnFinger : gdraw::Ring::kGone;  // (the teeth's pin falls from the mouth: the loose ring isn't built, so gone)
        g.hand = finger ? r.pinSide : -1;
        g.frames = 0;
        g.sinceOut = 0.0f;
        return;
    }
    if (g.mode == gdraw::Ring::kOnFinger && (g.hand == 0 || g.hand == 1)) {
        ++g.frames;
        g.sinceOut += std::isfinite(in.dt) ? std::clamp(in.dt, 0.0f, 0.1f) : 0.0f;
        const grenades::HandIn& p = in.hand[g.hand];
        if (!p.tracked || gdraw::RingFalls(p.trigger, p.squeeze >= grenade::kTake, g.sinceOut))
            g.mode = gdraw::Ring::kGone;  // (falling and lying: the loose ring, its own lane: grenade-hand.md "not built")
        return;
    }
    if (!r.holding && (g.mode == gdraw::Ring::kIn || g.mode == gdraw::Ring::kHooked))
        g = RingLife{};  // (put back, or thrown with the pin in: no ring of its own)
}

// The state skin.cpp draws, latched (OnFrame, and Hands after a let-go, both at Present): the hand holding the M67, its pin and ring, the copy. Empty
// unless grenades by hand are on with "show 1" and the hold is measured (grenaderows::HoldReady).
void Latch() {
    gdraw::Latched d;
    d.frame = g_frame;
    const bool show = grenade::ShowOn(g_set) && grenaderows::HoldReady();
    if (show) {
        const int holding = g_holding.load(std::memory_order_relaxed);
        if (holding == 0 || holding == 1) {
            d.hand = holding;
            d.pinIn = !g_state.armed;
        } else if (g_testHold.side >= 0 && GetTickCount64() < g_testHold.until) {
            d.hand = g_testHold.side;
            d.pinIn = !g_testHold.pinOut;
        }
        // (Z2 only with a finger fit for it: grenaderows.h kInvertedFitted; asked for without one, Z1 and the log says why as grenades.txt is read.)
        d.leftInverted = grenaderows::LeftInverted(g_set.leftHold);
        d.ring = d.hand >= 0 && d.pinIn ? (g_ring.mode == gdraw::Ring::kHooked ? gdraw::Ring::kHooked : gdraw::Ring::kIn) : g_ring.mode;
        if (d.hand >= 0 && !d.pinIn && d.ring == gdraw::Ring::kIn)
            d.ring = gdraw::Ring::kGone;  // (a test's pin out)
        d.ringHand = g_ring.hand;
        d.ringSlide = g_ring.slide;
        d.ringBlend = gdraw::RingBlend(g_ring.frames);
        const CopyRun& c = g_copy;
        if (c.on && c.drawable && !c.hidden && !c.blocked && !g_handedOver.load(std::memory_order_relaxed)) {
            float world[12];
            gdraw::CopyAt(c.copy, c.t, world, nullptr, nullptr);
            if (gdraw::Finite(world, 12)) {
                d.copy = true;
                std::memcpy(d.copyWorld, world, sizeof(world));
                for (int i = 0; i < 3; ++i) {
                    d.copyOrigin[i] = g_origin[i];
                    d.copyWorld[i * 4 + 3] -= static_cast<float>(g_origin[i]);
                }
            }
        }
        d.copyHide = c.on ? (c.hidden ? c.hide : c.blocked ? gdraw::Hide::kBlocked : gdraw::Hide::kShown) : gdraw::Hide::kNoCopy;
    }
    d.any = d.hand >= 0 || d.copy || d.ringLoose || d.ring == gdraw::Ring::kOnFinger;
    // The hands' shares for hands.cpp: the fitted grip while it's drawn in a hand (GripReady), the hook while that hand holds the ring.
    for (int k = 0; k < 2; ++k) {
        const float grip = grenaderows::GripReady() && d.hand == k ? 1.0f : 0.0f;
        const float hook = show && (d.ring == gdraw::Ring::kHooked || d.ring == gdraw::Ring::kOnFinger) && d.ringHand == k ? 1.0f : 0.0f;
        const float g0 = g_gripShare[k].load(std::memory_order_relaxed), h0 = g_hookShare[k].load(std::memory_order_relaxed);
        g_gripShare[k].store(g0 + (grip - g0) * 0.35f, std::memory_order_relaxed);
        g_hookShare[k].store(h0 + (hook - h0) * 0.35f, std::memory_order_relaxed);
    }
    std::lock_guard lock(g_drawMutex);
    g_draw = d;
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
    // The instant copy (grenades.txt "instant"): started at the let-go from the body as drawn, flown here once the key is pressed (BeginThrow).
    bool instant = false;
    gdraw::Copy copy;
    bool drawable = false;          // its turn and middle known (the body drawn in the hand): skin.cpp draws it
    float lead = gdraw::kLeadDefault;
    float bounce = gdraw::kBounce, restBelow = gdraw::kRestBelow;
    int side = -1;
    bool visual = false;            // the shot's SpawnVisualAtWeaponBone 0 at the key ("visual copy", a test's "visual")
    bool deploy = false;            // the firing data's DeployTime 0 at the key ("deploy 0", a test's "deploy0")
    bool noKey = false;             // a test's "nokey": the key not pressed (a refused key)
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
            // (The two more the instant copy may ask: each only as its word says, each put back with the rest.)
            if (ok && p.visual) {
                w.visualWas = d.bytes[gd::kVisualAtBone];
                w.visual = true;
                ok = Write(w.firing + gd::kVisualAtBone, &off, 1);
            }
            if (ok && p.deploy) {
                if (DeployPrint(gr.weaponData) && Read(gr.weaponData + gd::kDeployTime, &w.deployWas, 4) && std::isfinite(w.deployWas)) {
                    w.weaponData = gr.weaponData;
                    w.deploy = true;
                    ok = Write(w.weaponData + gd::kDeployTime, &zero, 4);
                } else {
                    Log("Grenade: %s: its deploy time not written (the firing data isn't the M67's as measured: its next three numbers not 0, 0.25, 2)", p.by);
                }
            }
            std::memcpy(w.start, p.start, sizeof(w.start));
            std::memcpy(w.speed, p.speed, sizeof(w.speed));
            w.on = true;
            if (!ok) {
                w.delays = w.camera = true;  // (each field back as it was read, whichever write failed)
                if (p.visual && !w.visual) {
                    w.visualWas = d.bytes[gd::kVisualAtBone];
                    w.visual = true;
                }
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
    if (p.noKey || !input::GrenadeKey(true, p.by)) {
        PutBack("at once (the key not pressed)");
        PutBackDud();
        Log("Grenade: %s's throw not made: the game's grenade key not pressed (%s)", p.by,
            p.noKey ? "the test's nokey: a refused key, nothing thrown, no copy" : "bf3 not in front, or no key for \"throw a grenade\" in its controls");
        return false;
    }
    // (Steered with the game's delays kept: its data stays the SpawnDelay and 0.1 s more after the count goes down, whichever of the two the count marks.)
    const float keepAfterOut = w.on && !w.delays && data && std::isfinite(d.spawnDelay()) ? std::fmax(d.spawnDelay(), 0.0f) + 0.1f : 0.0f;
    grenade::Begin(g_driver, gr.count(), w.on, w.dud, keepAfterOut);
    QueryPerformanceCounter(&g_keyTime);
    g_throwSlot = gr.slot;
    // (Hidden from the holsters for the longest the key may make it: HideMost, the key let go by keyMost; the hands' bridge and view by its release.)
    ammo::HideGameSlot(gr.slot, static_cast<unsigned>(grenade::HideMost(g_set) * 1000.0f));
    g_copyView = false;  // (this throw's own: forced below only by a copy that leaves the hand drawn)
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
    // The instant copy (only steered: its state is what's written): flying from now, the key pressed.
    if (p.instant && w.on && w.fly) {
        EndCopy("a new throw");
        CopyRun& c = g_copy;
        c = CopyRun{};
        c.on = true;
        c.copy = p.copy;
        c.drawable = p.drawable;
        c.lead = p.lead;
        c.bounce = p.bounce, c.restBelow = p.restBelow;
        c.side = p.side;
        c.haveWritten = true;
        std::memcpy(c.written, p.worldStart, sizeof(c.written));
        // Its place for the world's watch from its first frame (the next frame's draws come before OnFrame's next store): its start, never the last
        // copy's place (a grenade of the last throw lying there would be taken for this one's and hide it at once) nor the arms' origin (0 0 0 before any).
        float p0[3];
        gdraw::CopyAt(c.copy, 0.0f, nullptr, p0, nullptr);
        for (int i = 0; i < 3; ++i) {
            g_copyAt[i].store(p0[i], std::memory_order_relaxed);
            g_copyArms[i].store(p0[i] - static_cast<float>(g_origin[i]), std::memory_order_relaxed);
        }
        g_handedOver = false;
        g_handoverApart = -1.0f;
        {
            std::lock_guard lock(g_printMutex);
            g_printPlaces.Reset(g_frame);  // (the game's grenades drawn from here on: those already lying in the world learnt in its first frames)
        }
        g_recordDraws = 0;  // (grenadeprobe 3: each throw's own world draws near its copy, up to kRecordDrawsMost)
        g_copyFlying = true;
        g_watchWorld = m67rows::kProjectileCount > 0 || g_probe.load() >= 3;
        // The hands' view through this throw (grenade::ThrowHands): forced by its copy drawn (the game's throw arm and its grenade never shown with it,
        // so never a second grenade), till the view's hold ends (OnFrame); a throw with no copy drawn keeps grenades.txt's view (g_throwHands alone: the
        // game's throw arm and its grenade as before, never a throw with no grenade seen).
        g_copyView = grenade::ThrowHands(g_set, p.drawable);
        Log("Grenade: %s: the copy leaves the hand at once (%s), at %.2f m/s, spinning %.1f rad/s; written a lead of %.0f ms ahead each frame till the "
            "game's grenade is out%s",
            p.by, p.drawable ? "from the body as drawn in the hand" : "from the hand's grenade point: a test's, flown unseen (the hold isn't drawn)",
            Length3(p.copy.flight.velocity), Length3(p.copy.flight.spin), p.lead * 1000.0f,
            g_set.walls ? ", its start no further out than the eye's sweep proves clear" : " (walls 0: its start within the launch's reach)");
    }
    return true;
}

// A let-go of the hands' (thrown or dropped): the world's numbers from the room's, the launch in the shot frame, the throw. A drop is made only
// steered (as slow as the hand): the game's own throw from its eye at its own speed is no drop, so without it the grenade goes back, nothing thrown.
// Never mid-way through a sequence of the game's that its switch to the grenade would break (the grenade launcher's shot or its own reload, the gun's
// own reload: the holsters' draws wait for the same, hands.cpp's hf.m320 and hf.gameReload): back in the chest. Whatever isn't thrown is back in the
// chest with the vest's rustle. dud: a test's (its going off put back after). test: weapon.txt "grenadehand"'s (its copy flies unseen while the hold
// isn't drawn: the record's world draws near it).
void ThrowFromHand(const grenade::Result& r, bool thrown, bool dud = false, const float* spinRoom = nullptr, bool noKey = false, bool visual = false,
                   bool deploy = false, bool test = false) {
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
    p.noKey = noKey;
    p.side = r.side;
    if (g_haveWorld) {
        const float* m = g_roomToArms;
        grenade::LaunchIn in;
        float nowWorld[3], spinWorld[3] = {};
        for (int i = 0; i < 3; ++i) {
            in.point[i] = m[4 * i] * r.point[0] + m[4 * i + 1] * r.point[1] + m[4 * i + 2] * r.point[2] + m[4 * i + 3] + static_cast<float>(g_origin[i]);
            in.velocity[i] = m[4 * i] * r.velocity[0] + m[4 * i + 1] * r.velocity[1] + m[4 * i + 2] * r.velocity[2];
            nowWorld[i] = m[4 * i] * r.pointNow[0] + m[4 * i + 1] * r.pointNow[1] + m[4 * i + 2] * r.pointNow[2] + m[4 * i + 3] + static_cast<float>(g_origin[i]);
            if (spinRoom && Finite3(spinRoom))
                spinWorld[i] = m[4 * i] * spinRoom[0] + m[4 * i + 1] * spinRoom[1] + m[4 * i + 2] * spinRoom[2];
        }
        in.thrown = thrown;
        // The grenade's data as it is (no throw is with the game: its own): its own start's reach ("start game") and its gravity (the flying copy's), its
        // bounce and the speed below which it rests (the instant copy's).
        Data d;
        const bool data = ReadData(g_grenades.firing, d);
        float gravity = grenade::kGravity, bounce = gdraw::kBounce, restBelow = gdraw::kRestBelow;
        if (data) {
            in.gameStart = Length3(d.f(gd::kStart));
            uint8_t proj[gd::kProjectileBytes];
            if (Read(d.projectile(), proj, sizeof(proj))) {
                std::memcpy(&gravity, proj + gd::kGravityAt, 4);
                float k = 0.0f, rest = 0.0f;
                std::memcpy(&k, proj + gd::kBounceAt, 4);
                std::memcpy(&rest, proj + gd::kRestBelowAt, 4);
                if (std::isfinite(k) && k > 0.0f && k <= 1.0f)
                    bounce = k;
                if (std::isfinite(rest) && rest >= 0.0f && rest <= 5.0f)
                    restBelow = rest;
            }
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
            // The instant copy (grenade-hand.md section 4: the fix of the copy's start): it leaves from where the body is drawn in the hand now, at the
            // launch's speed, under the game's gravity, turning at the hand's spin; its clock from this frame (nothing flown before it: no jump from the
            // hand). What's written is its state a lead ahead (WriteAhead), from the key. A player's own throw makes it only from a body drawn in the hand:
            // while the hold isn't drawn (owed, a hand not drawn, "show 0") the throw is as before (its start pulled in, the old flying copy), never a
            // copy flown unseen that would put the game's grenade out where nothing was seen. A test's (grenadehand) flies unseen from the hand's grenade
            // point in this frame: the record's world draws near it, the handover's line.
            p.visual = visual;
            p.deploy = deploy;
            if (grenade::InstantOn(g_set) && p.steer) {
                float body[12];
                const bool drawn = BodyWorld(r.side, body);
                if (drawn || test) {
                    if (!drawn) {
                        gdraw::Identity(body);
                        body[3] = nowWorld[0], body[7] = nowWorld[1], body[11] = nowWorld[2];
                    }
                    const float zero[3] = {};
                    const float lead = grenade::LeadFor(g_set, m67rows::kLeadMeasured, m67rows::kLead);
                    if (gdraw::StartCopy(p.copy, body, drawn ? grenaderows::kMesh.centre : zero, grenaderows::kMesh.radius, l.speedWorld, spinWorld,
                                         p.flight.gravity, l.reach)) {
                        const gdraw::Ahead a = gdraw::WriteAhead(g_set, p.copy, 0.0f, lead, in.eye, in.yaw, in.pitch, gdraw::EyeLine{}, g_set.walls);
                        if (a.ok) {
                            p.instant = true;
                            p.drawable = drawn;
                            p.lead = lead;
                            p.bounce = bounce, p.restBelow = restBelow;
                            p.fly = true;
                            p.flight = p.copy.flight;
                            p.flown = 0.0f;
                            std::memcpy(p.start, a.start, sizeof(p.start));
                            std::memcpy(p.speed, a.speed, sizeof(p.speed));
                            std::memcpy(p.worldStart, a.startWorld, sizeof(p.worldStart));
                            std::memcpy(p.worldSpeed, a.speedWorld, sizeof(p.worldSpeed));
                            p.visual = visual || grenade::VisualCopyOn(g_set, m67rows::kVisualCopy);
                            p.deploy = deploy || grenade::DeployZeroOn(g_set, m67rows::kDeployZero);
                        } else {
                            Log("Grenade: %s's copy not started: %s (thrown as before, from the start pulled in)", by, a.why);
                        }
                    } else {
                        Log("Grenade: %s's copy not started: its numbers not finite or its body not a turn and a place (thrown as before, from the start "
                            "pulled in)", by);
                    }
                }
            }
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
    p.visual = args.find("visual") != std::string::npos;    // (step D: the shot's SpawnVisualAtWeaponBone 0)
    p.deploy = args.find("deploy0") != std::string::npos;   // (step DT: the firing data's DeployTime 0)
    p.noKey = args.find("nokey") != std::string::npos;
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
    std::memcpy(r.pointNow, r.point, sizeof(r.point));  // (the hand's place now: the copy's start, as a let-go's)
    const grenade::Settings kept = g_set;
    g_set.steer = true;
    g_set.zeroDelay = args.find("zero") != std::string::npos;
    g_set.camera = args.find("nocamera") == std::string::npos;
    g_set.fly = true;
    g_set.startHand = true;
    ThrowFromHand(r, true, args.find("live") == std::string::npos, nullptr, args.find("nokey") != std::string::npos, args.find("visual") != std::string::npos,
                  args.find("deploy0") != std::string::npos, true);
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
    StepRing(r, in);
    if (r.event != Event::kNone) {
        SayEvent(r);
        if (r.event == Event::kThrown || r.event == Event::kDropped) {
            const HandIn& h = in.hand[r.side == 1 ? 1 : 0];
            ThrowFromHand(r, r.event == Event::kThrown, false, h.sensed ? h.spin : nullptr);
        }
    }
    Latch();  // (again after the hands: a let-go's copy, a take, the pin, drawn from the next frame on)
}

void OnFrame() {
    ++g_frame;
    g_frameNow.store(g_frame, std::memory_order_relaxed);
    ReadTuning();
    // The game's grenades looked at only while something wants them (grenades on, a throw under way, a test asked, the probe, a test's dud waiting to
    // be put back): nothing read otherwise.
    bool asked = false;
    std::string holdAsk;
    {
        std::lock_guard lock(g_requestMutex);
        asked = !g_testThrow.empty() || !g_testHand.empty();
        holdAsk.swap(g_testHoldAsk);
    }
    // weapon.txt "grenadehold <left|right> [s] [out]": a still hold for pictures (the stand-in on), drawn while the hold is measured.
    if (!holdAsk.empty()) {
        if (!input::StandInOn()) {
            Log("Grenade probe: \"grenadehold\" refused: only with the stand-in on (weapon.txt \"standin 1\")");
        } else {
            char side[16] = "";
            float seconds = 3.0f;
            const int n = std::sscanf(holdAsk.c_str(), "%15s %f", side, &seconds);
            const int k = n >= 1 && _stricmp(side, "left") == 0 ? 0 : n >= 1 && _stricmp(side, "right") == 0 ? 1 : -1;
            if (k < 0 || !std::isfinite(seconds) || seconds <= 0.0f || seconds > 60.0f) {
                Log("Grenade probe: \"grenadehold %s\" not understood: grenadehold <left|right> [seconds, up to 60] [out]", holdAsk.c_str());
            } else {
                g_testHold.side = k;
                g_testHold.until = GetTickCount64() + static_cast<ULONGLONG>(seconds * 1000.0f);
                g_testHold.pinOut = holdAsk.find("out") != std::string::npos;
                Log("Grenade probe: the M67 held in the %s hand for %.1f s, its pin %s%s", kHand[k], seconds, g_testHold.pinOut ? "out" : "in",
                    grenaderows::HoldReady() ? "" : " (NOT drawn: the hold isn't measured yet, grenaderows.h kOwed)");
            }
        }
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
    // The instant copy: its clock, the game's count down (the out), the sweeps' answers (its bounces, the eye's clear line), the floor, the next sweeps.
    CopyRun& c = g_copy;
    float copyEye[3] = {};
    const bool haveCopyEye = c.on && skin::GameShotEye(copyEye);
    if (c.on) {
        c.t += dt;
        if (o.spawnedNow && !c.countDropped) {
            c.countDropped = true;
            c.countFrame = g_frame;
        }
        TakeSweeps();
        if (!c.sweeps || !g_set.walls || c.lost > 0)
            FloorCheck();
        if (!c.hidden)
            AskSweeps(copyEye, haveCopyEye);
    }
    if (o.rewrite && w.on && w.fly && c.on) {
        // (The copy a lead ahead written as the game's start and speed: its start no further out than the eye's sweep proved clear: grenadedraw.h's
        // WriteAhead.)
        float yaw = 0.0f, pitch = 0.0f;
        if (haveCopyEye && camera::GameWeaponAngles(yaw, pitch)) {
            const gdraw::Ahead a = gdraw::WriteAhead(g_set, c.copy, c.t, c.lead, copyEye, yaw, pitch, c.line, g_set.walls);
            if (!a.ok) {
                ++c.guarded;  // (past the guard: the last written stays)
            } else if (StillOurs(w) && Write(w.firing + gd::kStart, a.start, 12) && Write(w.firing + gd::kSpeed, a.speed, 12)) {
                std::memcpy(w.start, a.start, sizeof(w.start));
                std::memcpy(w.speed, a.speed, sizeof(w.speed));
                ++w.rewrites;
                ++(a.proven ? c.proven : c.unproven);
                std::memcpy(c.written, a.startWorld, sizeof(c.written));
                c.writtenProven = a.proven;
                if (g_watch.haveWritten) {
                    std::memcpy(g_watch.written, a.startWorld, sizeof(g_watch.written));
                    std::memcpy(g_watch.writtenSpeed, a.speedWorld, sizeof(g_watch.writtenSpeed));
                }
            } else {
                ++w.refusedWrites;
            }
        }
    } else if (o.rewrite && w.on && w.fly) {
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
        g_ring = RingLife{};
    }
    // The copy's hiding (grenadedraw.h HideNow): handed over (the game's own drawn near it), the game's count down a frame on, no grenade out by the late
    // cut-off, the hands stale or no soldier (a death, a load); this frame only: its line from the eye answered blocked. Flown on unseen while the data's
    // written; over once it's put back.
    if (c.on) {
        const bool stale = (g_handsAt && g_framesWithoutHands >= kHandsStaleFrames && GetTickCount64() - g_handsAt > kHandsStaleMs) || !g_grenades.soldier;
        if (g_handedOver.load(std::memory_order_relaxed) && !c.gameDrawn) {
            c.gameDrawn = true;
            c.gameDrawnFrame = g_frame;
            c.gameApart = g_handoverApart.load(std::memory_order_relaxed);
            Log("Grenade: handover: the game's grenade %.1f cm from ours at its first drawn frame, %.3f s after the let-go", c.gameApart * 100.0f, c.t);
        }
        float p[3];
        gdraw::CopyAt(c.copy, c.t, nullptr, p, nullptr);
        c.blocked = false;
        if (c.line.have && c.line.hit && haveCopyEye) {
            const float d[3] = {p[0] - copyEye[0], p[1] - copyEye[1], p[2] - copyEye[2]};
            const float m = Length3(d);
            const float along = m > 1e-4f ? (d[0] * c.line.dir[0] + d[1] * c.line.dir[1] + d[2] * c.line.dir[2]) / m : 0.0f;
            c.blocked = along > std::cos(gdraw::kClearCone * 3.0f * 3.14159265f / 180.0f) && m > c.line.metres + c.copy.radius;
        }
        gdraw::HideIn hi;
        hi.copy = true;
        hi.frame = g_frame;
        hi.gameDrawn = c.gameDrawn;
        hi.gameDrawnFrame = c.gameDrawnFrame;
        hi.worldFirst = true;  // (skin.cpp's M67PartsNow asks CopyHandedOver before it draws: a draw after the game's in the same frame is left out)
        hi.countDropped = c.countDropped;
        hi.countFrame = c.countFrame;
        hi.keySent = true;
        hi.sinceKey = g_driver.phase != Phase::kIdle ? g_driver.since : c.t;
        hi.late = grenade::LateFor(g_set);
        hi.stale = stale;
        hi.blocked = c.blocked;
        const gdraw::Hide h = gdraw::HideNow(hi);
        if (gdraw::HideEnds(h))
            HideCopy(h);
        for (int i = 0; i < 3; ++i) {
            g_copyAt[i].store(p[i], std::memory_order_relaxed);
            g_copyArms[i].store(p[i] - static_cast<float>(g_origin[i]), std::memory_order_relaxed);
        }
        // Over: the throw's data put back (or never written), the throw over, or stale.
        if (!w.on || g_driver.phase == Phase::kIdle || stale)
            EndCopy(stale ? "a death, a load or the hands stale" : !w.on ? "the game's data put back" : "the throw over");
        // The world's draws watched from the key till the out and half a second (the fingerprint, or grenadeprobe 3's search).
        g_watchWorld = c.on && (m67rows::kProjectileCount > 0 || g_probe.load() >= 3) &&
                       (!c.countDropped || (g_driver.spawnAt >= 0.0f && g_driver.since - g_driver.spawnAt <= 0.5f));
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
            if (g_probe.load() >= 3)
                RecordFlush();  // (the record's lines of this throw: build\m67\record.txt)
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
    // (A copy's forcing of the view ends with the view's hold, not with the copy: after its flight, till the gun's drawn again, the game's throw arm
    // would show its follow-through at the view instead of the hands.)
    if (!g_viewHold.load(std::memory_order_relaxed))
        g_copyView = false;
    g_lastFrameSinceKey = g_driver.phase != Phase::kIdle ? SinceKey() : -1.0f;
    Latch();  // (what skin.cpp draws of the M67 in the next frame: the hands' Hands latches it again after a let-go)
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
    // ("throwview hands", or this throw's copy drawn (g_copyView: the game's throw arm and its grenade never shown with it, so never a second grenade);
    // a throw with no copy drawn: as grenades.txt says.)
    return g_on.load(std::memory_order_relaxed) && (g_throwHands.load(std::memory_order_relaxed) || g_copyView.load(std::memory_order_relaxed)) &&
           g_viewHold.load(std::memory_order_relaxed);
}

int ProbeLevel() {
    return g_probe.load(std::memory_order_relaxed);
}

void SetProbe(int level) {
    level = level < 0 ? 0 : level > 3 ? 3 : level;
    if (g_probe.exchange(level) != level)
        Log("Grenade probe: %s", level == 0   ? "off"
                                 : level == 1 ? "each throw's lines (weapon.txt grenadeprobe 1)"
                                 : level == 2 ? "each throw's lines and its grenade's flight looked for in the game's memory (grenadeprobe 2)"
                                              : "each throw's lines, its flight looked for, and the record for the grenade in the hand (grenadeprobe 3: m67\\record.txt "
                                                "beside the DLL: the game's own hold frame by frame, the world's draws near the copy, the handover)");
}

void DrawNow(grenadedraw::Latched& out) {
    std::lock_guard lock(g_drawMutex);
    out = g_draw;
}

void NoteBodyDrawn(int side, const float* bodyArms, const int* origin) {
    if ((side != 0 && side != 1) || !bodyArms || !origin || !g_on.load(std::memory_order_relaxed) || !grenadedraw::Finite(bodyArms, 12))
        return;
    std::lock_guard lock(g_drawMutex);
    BodySeen& b = g_bodySeen[side];
    b.frame = g_frameNow.load(std::memory_order_relaxed);
    b.have = true;
    std::memcpy(b.arms, bodyArms, sizeof(b.arms));
    std::memcpy(b.origin, origin, sizeof(b.origin));
}

bool ShowsHold() {
    return g_showsHold.load(std::memory_order_relaxed);
}

bool WatchingWorld() {
    return g_watchWorld.load(std::memory_order_relaxed);
}

void NoteGameGrenadeDrawn(const float* world) {
    if (!world || !g_copyFlying.load(std::memory_order_relaxed) || g_handedOver.load(std::memory_order_relaxed))
        return;
    {
        // (Only a grenade new to the world: one drawn there before, an earlier throw's lying at the feet or by a wall, is never this throw's.)
        std::lock_guard lock(g_printMutex);
        if (!g_printPlaces.Note(g_frameNow.load(std::memory_order_relaxed), world))
            return;
    }
    float copy[3];
    for (int i = 0; i < 3; ++i)
        copy[i] = g_copyAt[i].load(std::memory_order_relaxed);
    if (grenadedraw::NearCopy(world, copy)) {
        const float d[3] = {world[0] - copy[0], world[1] - copy[1], world[2] - copy[2]};
        g_handoverApart.store(grenadedraw::Length3(d), std::memory_order_relaxed);
        g_handedOver.store(true, std::memory_order_relaxed);  // (the game's own drawn near it: ours drawn no more, from this draw on)
    }
}

bool CopyHandedOver() {
    return g_handedOver.load(std::memory_order_relaxed);
}

bool CopyPlace(float* world, float* arms) {
    if (!g_copyFlying.load(std::memory_order_relaxed))
        return false;
    for (int i = 0; i < 3; ++i) {
        if (world)
            world[i] = g_copyAt[i].load(std::memory_order_relaxed);
        if (arms)
            arms[i] = g_copyArms[i].load(std::memory_order_relaxed);
    }
    return true;
}

float GripShare(int side) {
    return side == 0 || side == 1 ? g_gripShare[side].load(std::memory_order_relaxed) : 0.0f;
}

float HookShare(int side) {
    return side == 0 || side == 1 ? g_hookShare[side].load(std::memory_order_relaxed) : 0.0f;
}

void RecordHold(uint32_t frame, const float* m67, const float* palm, const float (*hand)[12]) {
    if (g_probe.load(std::memory_order_relaxed) < 3 || !m67 || !palm || !hand)
        return;
    {
        std::lock_guard lock(g_recordMutex);
        if (frame == g_recordFrame)
            return;  // (once a frame: both eyes' colour draws have the same bones)
        g_recordFrame = frame;
    }
    float inverse[12], rel[12], pin[12], m0inv[12];
    if (!grenadedraw::Invert(palm, inverse) || !grenadedraw::Invert(m67, m0inv))
        return;
    grenadedraw::Compose(inverse, m67, rel);       // the M67's bone 0 on the game's right palm (bone 32): H's sample
    grenadedraw::Compose(m0inv, m67 + 12, pin);    // its bone 1 (the pin and ring) on its bone 0
    std::string line;
    char head[96];
    std::snprintf(head, sizeof(head), "hold %.4f %u rigid %d", g_keyTime.QuadPart ? SinceKey() : -1.0f, frame, grenadedraw::IsRigid(rel, 0.02f) ? 1 : 0);
    line += head;
    const auto add = [&](const char* name, const float* m) {
        char part[360];
        int n = std::snprintf(part, sizeof(part), " %s", name);
        for (int k = 0; k < 12 && n > 0 && n < static_cast<int>(sizeof(part)); ++k)
            n += std::snprintf(part + n, sizeof(part) - static_cast<size_t>(n), " %.6g", m[k]);
        line += part;
    };
    add("H", rel);
    add("pin", pin);
    for (int b = 0; b < 22; ++b) {
        float onPalm[12];
        grenadedraw::Compose(inverse, hand[b], onPalm);  // (the game's right hand on its palm: "grip game", the fitter's start)
        char name[8];
        std::snprintf(name, sizeof(name), "b%d", 23 + b);
        add(name, onPalm);
    }
    RecordLine(line.c_str());
    ++g_recordHolds;
}

void RecordWorldDraw(unsigned count, unsigned start, int base, const float* world, float apart) {
    if (g_probe.load(std::memory_order_relaxed) < 3 || !world || g_recordDraws.load(std::memory_order_relaxed) >= kRecordDrawsMost)
        return;
    {
        std::lock_guard lock(g_recordMutex);
        const uint32_t frame = g_frameNow.load(std::memory_order_relaxed);
        if (frame != g_recordedFrame) {
            g_recordedFrame = frame;
            g_recordedCount = 0;
        }
        for (int k = 0; k < g_recordedCount; ++k) {
            const RecordedDraw& r = g_recordedNow[k];
            if (r.count == count && r.start == start && r.base == base && std::fabs(r.at[0] - world[0]) < 1e-3f && std::fabs(r.at[1] - world[1]) < 1e-3f &&
                std::fabs(r.at[2] - world[2]) < 1e-3f)
                return;  // (drawn there already this frame: the other eye, another pass)
        }
        if (g_recordedCount < kRecordedKept) {
            RecordedDraw& r = g_recordedNow[g_recordedCount++];
            r.count = count, r.start = start, r.base = base;
            std::memcpy(r.at, world, sizeof(r.at));
        }
    }
    char line[200];
    std::snprintf(line, sizeof(line), "world %.4f %u %u %u %d at %.3f %.3f %.3f apart %.3f", g_keyTime.QuadPart ? SinceKey() : -1.0f,
                  g_frameNow.load(std::memory_order_relaxed), count, start, base, world[0], world[1], world[2], apart);
    RecordLine(line);
    ++g_recordDraws;
}

void TestHold(const char* args) {
    std::lock_guard lock(g_requestMutex);
    g_testHoldAsk = args && *args ? args : "left";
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
