#include "mountseat.h"

#include <windows.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "camera.h"
#include "gamebuild.h"
#include "god.h"
#include "input.h"
#include "log.h"
#include "seatread.h"
#include "views.h"

namespace {

using mountgun::kDeg;

// On the gun (weapon.txt "mountgun 1"): the rows the seat needs (its telling and its own view) and the steering's way, the mouse by angle (Uprising's
// run, R5: the mouse sets the ring's angle; mounted_gun.md 4.6 and 11). The rate law's rows (the turret's lag, the pad's table, the game's invert) and
// the handles' (R6) aren't asked: the handles are taken where the hands close until R6 measures them (mountgun::HandleFromHand).
constexpr uint32_t kNeed = mountgun::kNeedMatch | mountgun::kNeedView;
constexpr uint32_t kWay = mountgun::kNeedAngle;

std::atomic<int> g_state{static_cast<int>(mountgun::State::kOnFoot)};
std::atomic<bool> g_inVehicle{false};
// weapon.txt "seatfix": the plain fixes' seats (mountgun::FixSeats: 0 off, 1 every seat the player controls, 2 the Humvee's alone, without the line;
// off till the reader's first read: InVehicle)
std::atomic<int> g_seatFix{static_cast<int>(mountgun::FixSeats::kOff)};
std::atomic<int> g_seatArms{0};            // weapon.txt "seatarms 1" (2: said only): the gunner's own arms for each eye in such a seat (ArmsMode)
std::atomic<bool> g_seatArmsAny{false};    // ... "seatarms N any": in every seat the player controls, not only one told by its measured name (a test)
std::atomic<int> g_armsMode{0};            // ... now: the switch's while the player sits in such a seat (mountgun::ArmsSeat), else 0
int g_saidArms = -1;                       // the seat's seatarms as last said (Frame: 0 not here, else the mode; -1 nothing said since the seat was left)
std::atomic<bool> g_gunOn{false};          // weapon.txt "mountgun 1"
std::atomic<ULONGLONG> g_logUntil{0};      // "mountlog N" (GetTickCount64)
std::atomic<float> g_turnMost{mountgun::kSeatTurnMost};  // "mountturn N"
std::atomic<int> g_testAskMs{-1};          // "mounttest N": its length asked (ms; 0 stop), -1 nothing asked since
std::atomic<bool> g_testAskFire{false};
mountgun::Seat g_seat;
seatread::TypeCache g_types;
enum class Proved { kNotYet, kYes, kNo };
Proved g_proved = Proved::kNotYet;
uint32_t g_base = 0;
bool g_saidOff = false;
bool g_missSaid[8] = {};
char g_name[64] = {};
mountgun::Fire g_fire;
bool g_holding[2] = {};
float g_stick = 0.0f;  // the stick's turn noted this frame (radians, left positive), taken by SeatView
// The seat as last said: its vehicle, entry, whether the player controls it, and its state (a new one said once).
uint32_t g_saidVehicle = 0;
int g_saidEntry = -2;
int g_saidControls = -1;
int g_saidState = -1;
bool g_startFailed = false;  // the gun couldn't be taken up at its climb-in's end (StartGun said why): its seat as before, not a steering stop
// The game's gun on the turret (its weapon camera) read within this (ms) for the steering: the game writes it every frame in the seat (72 a second in
// Uprising's run); a camera frozen longer (a pause, a hitch) is no reading (mountgun::SeatAngleSteer's start again), rather than up to 200 ms of one
// angle the turret has left that a rest would judge as no answer.
constexpr unsigned kGunReadFreshMs = 80;

// What weapon.txt's seatfix does now (its log lines).
const char* FixSaid(mountgun::FixSeats which) {
    switch (which) {
    case mountgun::FixSeats::kNamed:
        return "in the Humvee's gunner seat (a seat told by its vehicle's measured name whose moving-head check has passed) the look's search nudges "
               "nothing and the stance isn't read from the vehicle (seatfix without its line, since 2026-12-02); every other vehicle's seat as before, "
               "Swordbreaker's truck too till its check passes (weapon.txt seatfix 1 for all of them, a test; seatfix 0 none: docs/research/mounted_gun.md "
               "12.1, 17, 18)";
    case mountgun::FixSeats::kEvery:
        return "in every vehicle's seat the player controls (his +0x3D8 the vehicle) the look's search nudges nothing and the stance isn't read from the "
               "vehicle (weapon.txt seatfix 1: the truck's, the jet's and the tank's never run with it, a test there: docs/research/mounted_gun.md 6.1 S7)";
    case mountgun::FixSeats::kOff:
        break;
    }
    return "the vehicles' seats as before 2026-12-02 (the plain fixes off: weapon.txt seatfix 0)";
}

// The gun's runtime: from the climb-in's end till the seat is left (render thread).
struct Runtime {
    int gun = -1;
    mountgun::Geometry geo;
    bool handleRows = false;  // the handles' rows measured (else taken where the hands close)
    mountgun::Body body;
    bool haveCentre = false;  // the head's place in the room as the gun was taken up: the room's centre (RoomToWorld)
    mountgun::V3 centre, lastHead;
    mountgun::Holds holds;
    bool haveAnswer = false;  // the hands' gun (Solve's answer: radians, the game's sense)
    float answerYaw = 0.0f, answerPitch = 0.0f;
    // The game's gun as last read (its camera, radians): the hands' holds go by it on a frame it isn't read (HoldStep), never by a 0 (the review of
    // lane-mount50-1202, its second finding: a pair formed on such a frame had taken the handles' spacing at yaw 0).
    float gunYaw = 0.0f, gunPitch = 0.0f;
    mountgun::Smooth smoothYaw, smoothPitch;
    mountgun::SeatAngles angles;
    double lastAt = -1.0;
    double activeUntil = -1.0;  // steered till then (a hand holding or the stick turning, and a moment after: the last counts' gap closed)
    float ownFov = 0.0f;        // the game's field of view as the gun was taken up: its zoom is narrower
    bool squeezed[2] = {};
    bool zoomSaid = false, behindSaid = false, takeSaid = false;
    // The test (weapon.txt "mounttest"): till then (-1 none), from, with fire; its handles set, the gun's angles it sweeps about.
    double testUntil = -1.0, testFrom = 0.0;
    bool testFire = false, testSet = false;
    float testYaw0 = 0.0f, testPitch0 = 0.0f;
    float testPull = 0.0f;  // its trigger this frame (FireDown)
};
Runtime g_run;

// Every read of the game's memory for the seat: guarded (camera::SafeRead), never the first 64 KB.
struct Reader {
    bool operator()(uint32_t address, void* out, size_t size) const {
        return address >= 0x10000 && address <= 0xFFFFFFFFu - static_cast<uint32_t>(size) && camera::SafeRead(address, out, size);
    }
};

double Seconds() {
    static LARGE_INTEGER s_frequency{};
    if (!s_frequency.QuadPart)
        QueryPerformanceFrequency(&s_frequency);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) / static_cast<double>(s_frequency.QuadPart);
}

bool GameInFront() {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}

// Once a run, in the first level: how the gunner's seats are.
void SayOff() {
    const char* from = nullptr;
    if (const char* missing = seatread::FirstUnmeasured(seatread::kLayout, &from))
        Log("Mounted gun: the gunner's seats work as before: the seat isn't read (%s not measured yet: %s)", missing, from);
    for (int i = 0; i < mountgun::kGunCount; ++i) {
        int row = -1;
        mountgun::RowFault fault = mountgun::RowFault::kNone;
        const mountgun::Gun& g = mountgun::kGuns[i];
        const bool tellable = mountgun::RowState(g, mountgun::kRowEntry) == mountgun::RowFault::kNone &&
                              (mountgun::RowState(g, mountgun::kRowVehicle) == mountgun::RowFault::kNone ||
                               mountgun::RowState(g, mountgun::kRowPlace) == mountgun::RowFault::kNone);
        if (!mountgun::Ready(g, kNeed | kWay, &row, &fault) && row >= 0)
            Log("Mounted gun: %s is not steered by the hands: %s %s (%s; docs\\research\\mounted_gun.md 6)", g.name, mountgun::kRowKinds[row].name,
                mountgun::RowFaultName(fault), mountgun::kRowKinds[row].from);
        else if (!tellable)
            Log("Mounted gun: %s is not steered by the hands: its seat can't be told (its entry, and its vehicle's name or its place, not measured yet: R1, R3, R4)",
                g.name);
        else
            Log("Mounted gun: %s is steered by the hands with weapon.txt mountgun 1 (%s; the mouse by angle; the handles taken where the hands close, R6 not "
                "measured)%s",
                g.name, mountgun::RowState(g, mountgun::kRowVehicle) == mountgun::RowFault::kNone ? "told by its entry and its vehicle's name"
                                                                                                  : "told by its entry and its place, its vehicle's name not measured",
                g_gunOn.load(std::memory_order_relaxed) ? ": on" : ": off now, as before");
    }
}

// The gun taken up at the climb-in's end: its geometry (its rows; the handles taken where the hands close while theirs aren't measured), the body at the
// game camera's yaw, the ring's axis from the camera, its rows for the steering.
void StartGun(const mountgun::CameraNow& camera) {
    Runtime& r = g_run;
    const int gun = g_seat.gun;
    r = Runtime{};
    if (gun < 0 || gun >= mountgun::kGunCount)
        return;
    const mountgun::Gun& g = mountgun::kGuns[gun];
    r.handleRows = mountgun::RowState(g, mountgun::kRowHandleLeft) == mountgun::RowFault::kNone &&
                   mountgun::RowState(g, mountgun::kRowHandleRight) == mountgun::RowFault::kNone;
    if (!mountgun::GeometryOf(g, r.geo, r.handleRows)) {
        Log("Mounted gun: %s's geometry not whole from its rows: the seat as before till it's left", g.name);
        mountgun::StopSteering(g_seat, 0, mountgun::SteerStop::kNoAnswer);
        g_startFailed = true;  // (said here: not a steering stop)
        return;
    }
    if (!camera.fresh) {
        // (the climb-in ended by its time with the game's camera not read: no place to take the ring's axis from)
        Log("Mounted gun: %s taken up without the game's camera read: the seat as before till it's left", g.name);
        mountgun::StopSteering(g_seat, 0, mountgun::SteerStop::kNoAnswer);
        g_startFailed = true;  // (said here: not a steering stop)
        return;
    }
    mountgun::BodyAtClimbEnd(r.body, r.geo, camera);
    const bool rows = mountgun::AngleRowsOf(g, 0, r.angles.rows[0]) && mountgun::AngleRowsOf(g, 1, r.angles.rows[1]);
    if (!r.body.have || !rows) {
        Log("Mounted gun: %s taken up without %s: the seat as before till it's left", g.name, r.body.have ? "its steering's rows" : "the game's camera");
        mountgun::StopSteering(g_seat, 0, mountgun::SteerStop::kNoAnswer);
        g_startFailed = true;  // (said here: not a steering stop)
        return;
    }
    r.gun = gun;
    r.ownFov = camera::SourceFov();
    r.gunYaw = camera.yaw, r.gunPitch = camera.pitch;
    const mountgun::V3 eye = mountgun::EyeAt(r.body, r.geo);
    float off = -1.0f;
    if (mountgun::RowState(g, mountgun::kRowPlace) == mountgun::RowFault::kNone) {
        const mountgun::V3 at = mountgun::RowV3(g.m[mountgun::kRowPlace]);
        off = std::sqrt((r.body.ring.x - at.x) * (r.body.ring.x - at.x) + (r.body.ring.z - at.z) * (r.body.ring.z - at.z));
    }
    Log("Mounted gun: on the gun: %s: the body faces yaw %.1f (the game's camera's as the climb-in ended), the eye at (%.3f %.3f %.3f), the ring's axis at "
        "(%.3f %.3f)%s%.3f m from its row's; the handles %s; the stick turns the body at %.0f degrees a second at most",
        g.name, r.body.yaw / kDeg, eye.x, eye.y, eye.z, r.body.ring.x, r.body.ring.z, off >= 0.0f ? ", " : "", off >= 0.0f ? off : 0.0f,
        r.handleRows ? "as their rows have them" : "taken where the hands close (R6 not measured)", g_turnMost.load(std::memory_order_relaxed));
}

// Whether the seat's test may run now: nobody holding the controllers, as a test's X held (inputrules::StepXHold): the stand-in on and neither controller
// giving a place (seen or guessed by the runtime). nullptr: it may; else why not. Its hands replace the player's and its pulls fire the M2 (FireDown):
// never under a player's hands (the review of lane-mount50-1202, its fourth finding).
const char* TestRefused() {
    if (!input::StandInOn())
        return "the stand-in isn't on (weapon.txt standin 1)";
    for (int i = 0; i < 2; ++i) {
        tracking::Record record;
        if (input::TrackingOf(i, record) && (record.state == tracking::State::kSeen || record.state == tracking::State::kGuessed))
            return i ? "the right controller is tracked (someone may hold it)" : "the left controller is tracked (someone may hold it)";
    }
    return nullptr;
}

// The seat's test (weapon.txt "mounttest N [fire]"): both grips held, the hands where the handles are with the gun swept 25 degrees each way (8 s round)
// and 8 up and down (5 s round) about where it stood as the test began, the right trigger pulled at 5-6 s and 12-13 s with "fire". Only with nobody
// holding the controllers (TestRefused: refused, or cut short, said); the stand-in on and the game in front for the fire (input.cpp's film trigger). Asked
// on the gun only (Frame drops one asked off it); a read while it runs leaves its end as it was; "mounttest 0", or its line taken away, stops it. True
// while it runs (n filled).
bool TestStep(double now, const mountgun::CameraNow& c, mountgun::HandsNow& n) {
    Runtime& r = g_run;
    r.testPull = 0.0f;
    const int ask = g_testAskMs.exchange(-1);
    if (ask == 0 && r.testUntil >= 0.0) {
        r.testUntil = -1.0;
        Log("Mounted gun: the seat's test stopped (weapon.txt mounttest 0, or its line taken away)");
    } else if (ask > 0 && r.testUntil < 0.0) {
        if (const char* why = TestRefused()) {
            Log("Mounted gun: the seat's test refused: %s (it is for the headset with nobody in it)", why);
        } else {
            r.testUntil = now + ask / 1000.0;
            r.testFrom = now;
            r.testFire = g_testAskFire.load(std::memory_order_relaxed);
            r.testSet = false;
            Log("Mounted gun: the seat's test for %.0f s: both grips held, the gun swept 25 degrees each way and 8 up and down%s", ask / 1000.0,
                r.testFire ? ", the right trigger pulled at 5-6 s and 12-13 s" : "");
        }
    }
    if (r.testUntil < 0.0)
        return false;
    if (now >= r.testUntil) {
        r.testUntil = -1.0;
        Log("Mounted gun: the seat's test is over");
        return true;  // (this frame nothing held: the holds let go)
    }
    if (const char* why = TestRefused()) {
        r.testUntil = -1.0;
        Log("Mounted gun: the seat's test cut short: %s", why);
        return true;  // (this frame nothing held: the holds let go; the player's own hands from the next)
    }
    if (!c.fresh)
        return true;
    if (!r.testSet) {
        // Its handles 0.45 m ahead of the eye, 0.30 m under it, 0.15 m to each side, where the gun stands now.
        const mountgun::V3 eye = mountgun::EyeAt(r.body, r.geo);
        for (int i = 0; i < 2; ++i) {
            const mountgun::V3 hand = eye + mountgun::Turn(r.body.yaw, {i == 0 ? 0.15f : -0.15f, -0.30f, 0.45f});
            r.geo.handle[i] = mountgun::HandleFromHand(r.geo, r.body.ring, hand, c.yaw, c.pitch);
        }
        r.testYaw0 = c.yaw, r.testPitch0 = c.pitch;
        r.testSet = true;
    }
    const float t = static_cast<float>(now - r.testFrom);
    const float yaw = r.testYaw0 + 25.0f * kDeg * std::sin(2.0f * mountgun::kPi * t / 8.0f);
    const float pitch = mountgun::Clamp(r.testPitch0 + 8.0f * kDeg * std::sin(2.0f * mountgun::kPi * t / 5.0f), r.geo.pitchMin + 2.0f * kDeg,
                                        r.geo.pitchMax - 2.0f * kDeg);
    for (int i = 0; i < 2; ++i) {
        n.at[i] = mountgun::HandleAt(r.geo, r.body.ring, i, yaw, pitch);
        n.tracked[i] = n.squeezed[i] = true;
    }
    if (r.testFire && ((t >= 5.0f && t < 6.0f) || (t >= 12.0f && t < 13.0f))) {
        r.testPull = 1.0f;
        input::SetFilmTrigger(1, 1.0f);  // (with nobody in the headset the fire button goes by a film's trigger: input.cpp's FilmFireDown, the seat's rule)
    }
    return true;
}

}  // namespace

namespace mountseat {

void Frame() {
    // The reader off for the run (unmeasured, or not borne out) and said so: nothing more of the game is read here, the seat stays on foot (the second
    // review's nit: the player chain had been read every frame after it).
    if (g_proved == Proved::kNo && g_saidOff)
        return;
    const uintptr_t soldier = god::PlayerClientSoldier();  // (in a level: the soldier on foot, the vehicle seated)
    if (!g_saidOff && soldier) {
        g_saidOff = true;
        SayOff();
    }
    if (g_proved == Proved::kNotYet && soldier) {
        g_base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)));
        const seatread::Proofs p = seatread::Prove(Reader(), g_base, seatread::kLayout);
        g_proved = p.ok ? Proved::kYes : Proved::kNo;
        if (p.ok)
            Log("Mounted gun: the seat is read from the game (the local player's attached controllable +0x%X, its entry +0x%X, the controllable it controls "
                "+0x%X, a %s's data +0x%X, its mesh's name; %d pieces of code borne out): %s",
                seatread::kLayout.attached.value, seatread::kLayout.entry.value, seatread::kLayout.controlled.value, seatread::kLayout.vehicleType.value,
                seatread::kLayout.data.value, seatread::kLayout.codeCount,
                FixSaid(static_cast<mountgun::FixSeats>(g_seatFix.load(std::memory_order_relaxed))));
        else if (!p.unmeasured)
            Log("Mounted gun: %s isn't as this bf3.exe has it (%s; looked for at %08X): the seat isn't read this run, the vehicles' seats work as before",
                p.failed, gamebuild::Name(gamebuild::Current()), p.at);
    }
    mountgun::SeatRead read;
    seatread::Seat s;
    if (g_proved == Proved::kYes) {
        s = seatread::Read(Reader(), g_base, seatread::kLayout, g_types);
        read.known = s.ok;
        read.vehicle = s.vehicle;
        read.controls = s.controls;
        read.entry = s.entry;
        if (s.vehicle && s.named) {
            std::memcpy(g_name, s.name, sizeof(g_name));
            read.name = g_name;
        }
        const int m = static_cast<int>(s.miss);
        if (s.miss != seatread::Miss::kNone && s.miss != seatread::Miss::kNoPlayer && m >= 0 && m < 8 && !g_missSaid[m]) {
            g_missSaid[m] = true;
            Log("Mounted gun: %s (said once a run): %s", seatread::MissName(s.miss),
                s.vehicle ? "a vehicle's seat all the same, never a gun's by its name" : "taken as no seat");
        }
    }
    // The game's camera as it made it, for the climb-in's end and the gun's place: its angles (the weapon camera as the game wrote it, camera.cpp), its
    // place (the main camera as the game built it, views.cpp); never a scripted camera's (the climb-in's own scene).
    mountgun::CameraNow camera;
    {
        float yaw = 0.0f, pitch = 0.0f;
        views::BuiltCameras built;
        if (!input::InCutscene() && camera::GameWeaponAngles(yaw, pitch) && views::LastCameras(built) && GetTickCount64() - built.at <= 150) {
            camera.fresh = true;
            camera.yaw = yaw, camera.pitch = pitch;
            camera.place = {built.gameEye[0], built.gameEye[1], built.gameEye[2]};
        }
    }
    mountgun::SeatRules rules;
    rules.need = kNeed;
    rules.way = kWay;
    rules.built = g_gunOn.load(std::memory_order_relaxed);
    const double now = static_cast<double>(GetTickCount64()) / 1000.0;
    const mountgun::State before = g_seat.state;
    mountgun::SeatStep(g_seat, read, camera, now, mountgun::kGuns, mountgun::kGunCount, rules);
    // The plain fixes (weapon.txt "seatfix"): only in a seat whose vehicle the player controls (his +0x3D8 the vehicle), never where he keeps his soldier;
    // without the line only in the seat told by its vehicle's measured name (the Humvee's), "seatfix 1" in every such seat (mountgun::FixSeat).
    const auto fixSeats = static_cast<mountgun::FixSeats>(g_seatFix.load(std::memory_order_relaxed));
    const bool fixes = mountgun::FixSeat(g_seat, fixSeats);
    g_inVehicle.store(fixes, std::memory_order_relaxed);
    // The gunner's arms for each eye (weapon.txt "seatarms"): in a seat the player controls told by its vehicle's measured name (the Humvee's), or with
    // "any" in every seat he controls, whatever seatfix says (skin.cpp's SeatBody); said once a seat while the switch is on.
    const int armsAsked = g_seatArms.load(std::memory_order_relaxed);
    const int arms = mountgun::ArmsSeat(g_seat, g_seatArmsAny.load(std::memory_order_relaxed)) ? armsAsked : 0;
    g_armsMode.store(arms, std::memory_order_relaxed);
    if (!mountgun::ControlsVehicle(g_seat) || !armsAsked) {
        g_saidArms = -1;
    } else if (arms != g_saidArms) {
        g_saidArms = arms;
        if (arms)
            // (which way it came: the proven seat's by default, or the test word "any": the truck's told by its name but not proven yet is a test too,
            // never "measured" alone: the review of lane-next-1202, its third finding)
            Log("Mounted gun: seatarms %d in this seat (%s): the gunner's own first-person arms %s", arms,
                mountgun::ArmsSeat(g_seat, false)
                    ? "told by its vehicle's measured name, its moving-head check passed: on by default"
                : mountgun::NamedNotProven(g_seat)
                    ? "seatarms ... any: a test; told by its vehicle's name from the game's data, its moving-head check not passed yet, docs/research/mounted_gun.md 18"
                    : "not told by a measured name: seatarms ... any, a test",
                arms == 1 ? "placed for each eye" : "worked out and said, nothing moved");
        else if (mountgun::NamedNotProven(g_seat))
            Log("Mounted gun: seatarms %d not here by default: this seat (%s, entry %d of %s) is told by its vehicle's name but its moving-head check hasn't "
                "passed yet, the gunner's arms as the game draws them (weapon.txt seatarms %d any and seatfix 1 for that check: "
                "docs/research/mounted_gun.md 18)",
                armsAsked, g_seat.seen >= 0 ? mountgun::kGuns[g_seat.seen].name : "a gun's seat", read.entry, read.name ? read.name : "a vehicle not named",
                armsAsked);
        else
            Log("Mounted gun: seatarms %d not here: this seat (entry %d of %s) isn't told by a measured vehicle name, the gunner's arms as the game draws them "
                "(weapon.txt seatarms %d any for a test in it)",
                armsAsked, read.entry, read.name ? read.name : "a vehicle not named", armsAsked);
    }
    // A new seat said once (a vehicle's, with its names: R3's way to the vehicle's name; who the player controls in it), and every change of the seat's state.
    if (s.vehicle && (s.controllable != g_saidVehicle || s.entry != g_saidEntry || static_cast<int>(s.controls) != g_saidControls)) {
        g_saidVehicle = s.controllable, g_saidEntry = s.entry, g_saidControls = s.controls;
        Log("Mounted gun: a vehicle's seat: entry %d of a %s at %08X (its data %08X), its mesh \"%s\", its NameSid \"%s\"; the player's +0x3D8 %08X: %s%s",
            s.entry, seatread::kLayout.vehicleType.value, s.controllable, s.data, s.named ? s.name : "(not read)", s.sid[0] ? s.sid : "", s.controlled,
            !s.controls                              ? "he keeps his own soldier there (the look and the stance as on foot, whatever seatfix says)"
            : fixes                                  ? "he controls the vehicle (seatfix: the look's search nudges nothing in it, the stance isn't read from it)"
            : fixSeats == mountgun::FixSeats::kOff ? "he controls the vehicle (the plain fixes off: weapon.txt seatfix 0, as before)"
            : mountgun::NamedNotProven(g_seat)     ? "he controls the vehicle (the plain fixes not in this seat by default: told by its vehicle's name, its "
                                                     "moving-head check not passed yet, as before; weapon.txt seatfix 1 for that check: "
                                                     "docs/research/mounted_gun.md 18)"
                                                   : "he controls the vehicle (the plain fixes not in this seat: it isn't told by a measured vehicle name, "
                                                     "as before; weapon.txt seatfix 1 for every seat he controls, a test)",
            g_seat.seen >= 0 ? "" : "; no gun's, as before");
    } else if (!s.vehicle && read.known) {
        g_saidVehicle = 0, g_saidEntry = -2, g_saidControls = -1;
    }
    const int stateNow = static_cast<int>(g_seat.state);
    if (g_seat.changed || stateNow != g_saidState) {
        g_saidState = stateNow;
        const char* gunName = g_seat.seen >= 0 ? mountgun::kGuns[g_seat.seen].name : "the gun";
        if (g_seat.state == mountgun::State::kOtherSeat && g_seat.stopped != mountgun::SteerStop::kNone && g_startFailed)
            Log("Mounted gun: %s's seat works as before till it's left (not taken up: said above)", gunName);
        else if (g_seat.state == mountgun::State::kOtherSeat && g_seat.stopped != mountgun::SteerStop::kNone)
            Log("Mounted gun: the steering stopped on the %s: %s: %s's seat works as before till it's left", g_seat.stoppedAxis == 1 ? "pitch" : "yaw",
                mountgun::SteerStopName(g_seat.stopped), gunName);
        else if (g_seat.state == mountgun::State::kOtherSeat && g_seat.placeRefused && g_seat.refusedAtStart && g_seat.seen >= 0) {
            // (the player's last eye on foot, where he got in from: StartNear)
            const mountgun::V3 at = mountgun::RowV3(mountgun::kGuns[g_seat.seen].m[mountgun::kRowPlace]), foot = g_seat.footPlace;
            if (g_seat.haveFoot)
                Log("Mounted gun: %s's seat by its entry, but the player didn't get in from near its place (his eye on foot %.1f m across and %+.1f m up from "
                    "it, %.1f s before the seat): another vehicle's, as before till it's left",
                    gunName, std::sqrt((foot.x - at.x) * (foot.x - at.x) + (foot.z - at.z) * (foot.z - at.z)), foot.y - at.y, g_seat.since - g_seat.footAt);
            else
                Log("Mounted gun: %s's seat by its entry, but no eye on foot read before it (a level begun in the seat): another vehicle's, as before till it's "
                    "left",
                    gunName);
        } else if (g_seat.state == mountgun::State::kOtherSeat && g_seat.placeRefused)
            Log("Mounted gun: %s's seat by its entry, but the game's camera isn't at its place as the climb-in ends%s: another vehicle's, as before till it's "
                "left",
                gunName, camera.fresh ? "" : " (the camera not read then)");
        else if (g_seat.state == mountgun::State::kOtherSeat && g_seat.seen >= 0 && g_seat.missing >= 0)
            Log("Mounted gun: %s's seat (entry %d), kept as before: %s %s", gunName, read.entry, mountgun::kRowKinds[g_seat.missing].name,
                mountgun::RowFaultName(g_seat.fault));
        else if (g_seat.state == mountgun::State::kOtherSeat && g_seat.seen >= 0)
            Log("Mounted gun: %s's seat (entry %d), kept as before (weapon.txt mountgun 1 steers it by the hands)", gunName, read.entry);
        else if (g_seat.state == mountgun::State::kOtherSeat)
            Log("Mounted gun: a vehicle's seat (entry %d of %s): no gun's, as before", read.entry, read.name ? read.name : "a vehicle not named");
        else
            Log("Mounted gun: %s%s%s", mountgun::StateName(g_seat.state), g_seat.gun >= 0 ? ": " : "", g_seat.gun >= 0 ? mountgun::kGuns[g_seat.gun].name : "");
    }
    if (g_seat.climbEnded)
        StartGun(camera);
    if (g_seat.state != mountgun::State::kGun && (g_run.gun >= 0 || before == mountgun::State::kGun)) {
        g_run = Runtime{};  // (the seat left, or as before: nothing of the gun's kept)
        g_holding[0] = g_holding[1] = false;
    }
    if (g_seat.stopped == mountgun::SteerStop::kNone)
        g_startFailed = false;  // (on foot, or a fresh seat: the stop StartGun made went with the seat)
    // A seat's test asked while not on the gun (weapon.txt mounttest read on foot, in the climb-in, in another seat, after a stop): dropped, said; never
    // kept to start under the next take-up's hands (the review of lane-mount50-1202, its fourth and eighth findings). Asked again once on the gun.
    if (g_seat.state != mountgun::State::kGun) {
        const int ask = g_testAskMs.exchange(-1);
        if (ask > 0)
            Log("Mounted gun: the seat's test asked while not on the gun: dropped (write mounttest again once the log says \"on the gun\")");
    }
    g_state.store(static_cast<int>(g_seat.state), std::memory_order_relaxed);
}

mountgun::State State() {
    return static_cast<mountgun::State>(g_state.load(std::memory_order_relaxed));
}

bool Seated() {
    return mountgun::InSeat(State());
}

bool Quiet(mountgun::What w) {
    return mountgun::Quiet(State(), w);
}

bool InVehicle() {
    return g_inVehicle.load(std::memory_order_relaxed);
}

int ArmsMode() {
    return g_armsMode.load(std::memory_order_relaxed);
}

void NoteStickTurn(float radians) {
    if (std::isfinite(radians))
        g_stick += radians;  // (the body's turn about the ring's axis: SeatView; never the mouse's, which turns the ring here)
}

View SeatView(const float head[3], bool headKnown, bool cutscene) {
    View v;
    Runtime& r = g_run;
    const float stick = g_stick;
    g_stick = 0.0f;
    if (State() != mountgun::State::kGun || r.gun < 0 || !r.body.have)
        return v;
    if (cutscene) {
        // (The game draws from a scripted camera while on the gun: its scene as every scene, the cutscene rules; nothing steered, nothing held.)
        r.lastAt = -1.0;
        r.holds = mountgun::Holds{};
        return v;
    }
    const double now = Seconds();
    float dt = r.lastAt >= 0.0 ? static_cast<float>(now - r.lastAt) : 0.0f;
    r.lastAt = now;
    if (!(dt > 0.0f && dt < 0.25f))
        dt = 0.0f;
    if (headKnown && head && std::isfinite(head[0]) && std::isfinite(head[1]) && std::isfinite(head[2])) {
        const mountgun::V3 at{head[0], head[1], head[2]};
        if (!r.haveCentre) {
            r.centre = at;
            r.haveCentre = true;
        } else if (mountgun::Length(at - r.lastHead) > 0.25f) {
            // The room moved under the head in a frame (a recenter): its centre taken again, and the hands let go, to take the gun again where they are
            // (their offsets were the old room's: kept, the gun would jump).
            r.centre = at;
            r.holds = mountgun::Holds{};
            Log("Mounted gun: the room moved under the head (a recenter): the hands take the gun again where they are");
        }
        r.lastHead = at;
    }
    // The game's gun now (its camera as the game wrote it, within kGunReadFreshMs); the last one read kept for the hands' holds on a frame without it.
    mountgun::CameraNow c;
    {
        float yaw = 0.0f, pitch = 0.0f;
        if (camera::GameWeaponAnglesWithin(yaw, pitch, kGunReadFreshMs)) {
            c.fresh = true;
            c.yaw = yaw, c.pitch = pitch;
            r.gunYaw = yaw, r.gunPitch = pitch;
        }
    }
    // The stick: the body about the ring's axis at the seat's own rate (left positive: the game's yaw grows turning right), the gun's target with it.
    const float turn = dt > 0.0f ? mountgun::SeatTurn(stick, dt, r.geo, g_turnMost.load(std::memory_order_relaxed)) : 0.0f;
    const bool wasHolding = r.holds.hold[0].on || r.holds.hold[1].on;
    if (turn != 0.0f) {
        r.body.yaw = mountgun::Wrap(r.body.yaw - turn);
        if (r.haveAnswer && !wasHolding)
            r.answerYaw = mountgun::Wrap(r.answerYaw - turn);
    }
    // The hands: the controllers in the room through the body (the test's scripted ones instead while it runs).
    mountgun::HandsNow n;
    if (!TestStep(now, c, n)) {
        for (int i = 0; i < 2; ++i) {
            XrPosef pose{};
            const bool tracked = r.haveCentre && input::HandPose(i, pose);
            n.tracked[i] = tracked;
            if (tracked)
                n.at[i] = mountgun::RoomToWorld(r.body, r.geo, {pose.position.x, pose.position.y, pose.position.z}, r.centre);
            // (A grip not read this frame keeps its last state: a frame of nothing known is never a let-go, input.h's SqueezeRead.)
            if (input::SqueezeRead(i))
                r.squeezed[i] = input::Squeeze(i) > (r.squeezed[i] ? 0.4f : 0.6f);
            n.squeezed[i] = r.squeezed[i];
        }
    }
    // A hand closing takes its handle where it closes while the handles' rows aren't measured (R6); none with the game's gun not read this frame.
    for (int i = 0; i < 2; ++i) {
        if (r.holds.hold[i].on)
            continue;
        if (!c.fresh)
            n.squeezed[i] = false;
        else if (!r.handleRows && n.squeezed[i] && n.tracked[i] && mountgun::Finite(n.at[i]))
            r.geo.handle[i] = mountgun::HandleFromHand(r.geo, r.body.ring, n.at[i], c.yaw, c.pitch);
    }
    mountgun::HoldRules holdRules;
    holdRules.own = !r.handleRows;
    const mountgun::HoldEvents e = mountgun::HoldStep(r.holds, n, r.geo, r.body.ring, r.gunYaw, r.gunPitch, r.body.yaw, holdRules);
    const bool holding = r.holds.hold[0].on || r.holds.hold[1].on;
    if ((e.took[0] || e.took[1]) && !wasHolding && c.fresh) {
        // From the gun as the game has it as the first hand closes: nothing jumps.
        r.answerYaw = c.yaw, r.answerPitch = c.pitch;
        r.haveAnswer = true;
        r.smoothYaw = mountgun::Smooth{}, r.smoothPitch = mountgun::Smooth{};
        if (!r.takeSaid) {
            r.takeSaid = true;
            Log("Mounted gun: the %s hand takes the gun (%s)", e.took[0] ? "left" : "right", r.handleRows ? "its handle's row" : "its handle where it closed");
        }
    }
    if (!r.haveAnswer && c.fresh) {
        r.answerYaw = c.yaw, r.answerPitch = c.pitch;
        r.haveAnswer = true;
    }
    if (holding && r.haveAnswer)
        mountgun::Solve(r.geo, r.body.ring, r.holds, n.at, r.answerYaw, r.answerPitch);
    const float targetYaw = mountgun::SmoothStep(r.smoothYaw, r.answerYaw, dt, true);
    const float targetPitch = mountgun::SmoothStep(r.smoothPitch, r.answerPitch, dt, false);
    // The game's turret steered to it by the mouse, by angle: while a hand holds or the stick turns, and a moment after; never with the game's window
    // behind (the mouse would move the desktop's), nor with the game's own zoom on (it cuts the turret's input to 0.4: the degrees a count would be
    // learned wrong); the game's zoom never magnifies the headset's picture (the eyes are built at the mod's own field of view: R2).
    if (holding || turn != 0.0f)
        r.activeUntil = now + 0.3;
    const bool front = GameInFront();
    const float fov = camera::SourceFov();
    const bool zoomed = r.ownFov > 0.0f && fov > 0.0f && fov < 0.8f * r.ownFov;
    if (zoomed != r.zoomSaid) {
        r.zoomSaid = zoomed;
        if (zoomed)
            Log("Mounted gun: the game's zoom is on (its field of view %.0f degrees, the seat's own %.0f): the steering waits, the headset's picture as it was",
                fov / kDeg, r.ownFov / kDeg);
        else
            Log("Mounted gun: the game's zoom is off: the steering goes on");
    }
    if (!front && now < r.activeUntil && !r.behindSaid) {
        r.behindSaid = true;
        Log("Mounted gun: the game's window isn't in front: the gun's steering waits (its mouse would move the desktop's)");
    } else if (front) {
        r.behindSaid = false;
    }
    const bool allowed = now < r.activeUntil && front && !zoomed && r.haveAnswer;
    const mountgun::SeatAngleOut o = mountgun::SeatAngleSteer(g_seat, r.angles, targetYaw, targetPitch, c, now, allowed);
    if ((o.counts[0] || o.counts[1]) && front) {
        INPUT in{};
        in.type = INPUT_MOUSE;
        in.mi.dx = o.counts[0];
        in.mi.dy = o.counts[1];
        in.mi.dwFlags = MOUSEEVENTF_MOVE;
        SendInput(1, &in, sizeof(in));
    }
    if (GetTickCount64() < g_logUntil.load(std::memory_order_relaxed)) {
        Log("Mounted gun: target %.2f %.2f | game %.2f %.2f%s | gap %.2f %.2f | sent %d %d | degrees a count x%.2f x%.2f | hands %c%c%s | body %.1f%s%s",
            targetYaw / kDeg, targetPitch / kDeg, c.yaw / kDeg, c.pitch / kDeg, c.fresh ? "" : " (stale)", o.gap[0], o.gap[1], o.counts[0], o.counts[1],
            r.angles.axis[0].gain, r.angles.axis[1].gain, r.holds.hold[0].on ? 'L' : '-', r.holds.hold[1].on ? 'R' : '-', r.testUntil >= 0.0 ? " (test)" : "",
            r.body.yaw / kDeg, allowed ? "" : " | held", o.stopped ? " | stopped" : "");
    }
    v.on = true;
    v.bodyYaw = r.body.yaw;
    const mountgun::V3 eye = mountgun::EyeAt(r.body, r.geo);
    v.eye[0] = eye.x, v.eye[1] = eye.y, v.eye[2] = eye.z;
    return v;
}

bool FireDown(const float trigger[2], const float squeeze[2]) {
    float pull[2] = {trigger[0], trigger[1]}, grip[2] = {squeeze[0], squeeze[1]};
    if (g_run.testUntil >= 0.0 && !TestRefused()) {
        // (the seat's test: its grips held, its right trigger; never with a controller tracked, even the frame before SeatView cuts it short)
        grip[0] = grip[1] = 1.0f;
        pull[0] = 0.0f;
        pull[1] = g_run.testPull;
    }
    for (int i = 0; i < 2; ++i) {
        const float s = grip[i];
        g_holding[i] = s > (g_holding[i] ? 0.4f : 0.6f);
    }
    return mountgun::FireStep(g_fire, pull, g_holding);
}

void SetGun(bool on) {
    if (g_gunOn.exchange(on, std::memory_order_relaxed) != on)
        Log("Mounted gun: the gun in a gunner's seat %s", on ? "steered by the hands (weapon.txt mountgun 1: the Humvee's M2 from Uprising's run; never run in the "
                                                             "game before: docs/research/mounted_gun.md 6 and 7)"
                                                           : "as before (mountgun 0, or no line)");
}

void SetSeatFix(mountgun::FixSeats which) {
    const int w = static_cast<int>(which);
    if (g_seatFix.exchange(w, std::memory_order_relaxed) != w)
        Log("Mounted gun: %s", FixSaid(which));
}

void SetSeatArms(int mode, bool anySeat) {
    const int m = mode == 1 || mode == 2 ? mode : 0;
    const bool any = m != 0 && anySeat;
    const bool changed = g_seatArms.exchange(m, std::memory_order_relaxed) != m;
    if ((g_seatArmsAny.exchange(any, std::memory_order_relaxed) != any || changed) && m)
        Log("Mounted gun: %s, the gunner's own first-person arms %s",
            any ? "in any vehicle's seat the player controls (weapon.txt seatarms ... any: a test; the jet's and the tank's not proven)"
                : "in a seat the player controls told by its vehicle's measured name whose moving-head check has passed (the Humvee's M2; other seats as "
                  "the game draws them, Swordbreaker's truck too till its check passes: seatarms ... any for a test there)",
            m == 1 ? "seen from each eye's own place, told by their place (on by default since 2026-12-02: the game draws them from one place for both "
                     "eyes; weapon.txt seatarms 0 brings back the game's flat arms: docs/research/mounted_gun.md 14, 16)"
                   : "as the game draws them, each eye's place worked out and said, nothing moved (weapon.txt seatarms 2: a measure)");
    else if (changed)
        Log("Mounted gun: in a vehicle's seat the player controls, the gunner's own first-person arms as the game draws them, flat (weapon.txt seatarms 0)");
}

void SetLog(float seconds) {
    const float s = std::isfinite(seconds) ? mountgun::Clamp(seconds, 0.0f, 120.0f) : 0.0f;
    g_logUntil.store(s > 0.0f ? GetTickCount64() + static_cast<ULONGLONG>(s * 1000.0f) : 0, std::memory_order_relaxed);
}

void SetTurnMost(float degreesPerSecond) {
    const float d = std::isfinite(degreesPerSecond) && degreesPerSecond > 0.0f ? mountgun::Clamp(degreesPerSecond, 20.0f, 270.0f) : mountgun::kSeatTurnMost;
    if (g_turnMost.exchange(d, std::memory_order_relaxed) != d)
        Log("Mounted gun: the stick turns the body in a gun's seat at %.0f degrees a second at most", d);
}

void StartTest(float seconds, bool fire) {
    const int ms = std::isfinite(seconds) && seconds > 0.0f ? static_cast<int>(mountgun::Clamp(seconds, 1.0f, 120.0f) * 1000.0f) : 0;
    g_testAskFire.store(fire, std::memory_order_relaxed);
    g_testAskMs.store(ms, std::memory_order_relaxed);
}

}  // namespace mountseat
