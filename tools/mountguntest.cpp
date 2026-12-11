// The mounted gun (src/mountgun.h, src/seatread.h: header only, as src/mountseat.cpp runs them; docs/research/mounted_gun.md), without the game. The
// guns' rows here are the dump's figures where it has them and made-up ones for the rest (the handles, the turret's answer): a test of the law, never
// the game's numbers. The turret is simulated as the design reads the dump: a rate input with momentum (each game tick the rate moves part of the way to
// what the input asks), the game's 30 Hz tick, its delay, the pad's dead zones and the seat's curve or the mouse's counts, a momentum threshold.
//   r  the rows: every shipped row unmeasured, Ready naming the first missing one and its source for each need, the dump's figures as the design sums
//      them, the Humvee's pad curve the truck's (the review's third finding), a test table all measured; the second review's: a yes or no measured as
//      no refused (r7), a row half filled refused (r8), the law's rows from the gun's rows alone (r9), the game's invert flipping the pitch (r10)
//   s  the seat's states: on foot, another seat (a passenger's, Rock's ride, an unknown vehicle's gunner seat: today's behaviour, the review's second
//      high finding), the truck's gunner seat with its rows unmeasured or its runtime not built (as before), the climb-in and its end at its row's
//      length, the seat gone; a guard's stop putting it back as before (s11), a read missed a moment held (s12)
//   q  the quiet list; the right stick never through the mouse in the seat (the review's first high finding), by the rule input.cpp runs, today's
//      routing shown sending it
//   h  the handle law: the gun's points, the camera's angles, the ring from the camera; a take never jumps; both hands, one hand; the truck's post and
//      the Humvee's ring each way; the pitch limits; spread and roll; the stick's orbit with the hands still (the review's fifth finding: offsets kept in
//      the world frame shown 26 degrees off); a seated torso's turn on both guns, both hands and each alone; the let-go measured after the offset; the
//      frame's changes never jump; a lost hand's place moving nothing (h15)
//   o  the stick's orbit: the eye's speed held (the review's sixth finding); mountpush off by default
//   m  the target's smoothing: a hand's wobble, a sweep
//   t  the steering against the simulated turret, both inputs: steps converge with no overshoot, saturate cleanly; rows off by twice; a sweep followed;
//      dead zones and thresholds settle without a hunt; nothing sent when it mustn't be; a wrong sign and no answer stopped; the strength learned only in
//      steady input; and the broken laws shown failing (the design's first gain, no guards, learning from the coast); the second review's: a read that
//      doesn't follow the turret (t17), the invert on with a small first move (t18), a stop met short of its row (t19), a deaf game at a small error
//      (t20), no false stop with the rows off (t21)
//   e  end to end: two grips swept, the gun follows and settles
//   f  the fire rule
//   g  the seat's reader on a made-up memory image: the shipped layout (measured by Uprising's run, R3) refused where the game's getters aren't, a
//      made-up one read: on foot, the gunner's seat, a passenger's, not a vehicle, the entry or the data wrong (still a vehicle's seat, never a gun's),
//      unreadable memory; its proofs each broken; the shipped way to the name (the mesh's, the NameSid) (g7); against the game's own code in
//      build\bf3_mem.exe (g8: beside the test or in the folder's build\, skipped without it), and in build\bf3_mem_20261210_update.exe (g8b: the
//      2026-12-10 update, by its own places, gamebuild.h)
//   Uprising's run of 2026-12-02 (docs/research/mounted_gun.md 11, 12):
//   r1, r2, r6, r11, r12  the Humvee's 13 measured rows, its needs, the reader's measured layout, the rows against each other, telling a seat by its place
//   s5, s13  the shipped rows with the switch (weapon.txt mountgun) off and on: the truck's seat as before, the Humvee's the gun at its climb-in's end
//   h16, h17 the handles taken where the hands close (R6 not measured): given back, kept 0.25 m out on the handles' side, the Humvee swept by them
//   a  the steering by angle (the mouse sets the turret's angle: R5) against a turret built from R5's numbers: steps, another player's degrees a count
//      learned, a sweep, a wrong sign and a deaf game stopped, a stop met short found, no hunt, the clip, the seat's stop, the stick's seat rate, no
//      false stop (a1-a12); e2 the Humvee end to end
//   p  the plain fixes for a vehicle seat the player controls: the reader's answer (p1: a ride where he keeps his soldier no), their wiring read from the
//      sources behind weapon.txt seatfix (p2: skipped where the sources are main's before the merge)
//   The review of lane-mount50-1202 (docs/research/mounted_gun.md 13):
//   s14, s15  a gun's seat only where the player controls the vehicle and got in from near its place (his last eye on foot): Swordbreaker's truck, a level
//      begun in the seat, an eye on foot too old, a ride keeping his soldier: as before from their first frame, never the climb-in's quiet list; the
//      Humvee from its prompt: the gun; a seat told by its name checked by its place too
//   a13  a stale camera mid-sweep, both ways: nothing sent or judged while it's stale, no false stop, no swing once it's back
//   The second game session of 2026-12-02 (docs/research/mounted_gun.md 14):
//   r1, r12, s5, s13, s14  the Humvee's vehicle's name measured (S3): its seat told by its entry and that name, by its place only where the name isn't
//      measured; the truck's seat not even told for it
//   r13  R8 in the rows: the M2's firing state's way and fields, its heat; the buzz's need (step 2, not built)
//   v  the gunner's arms for each eye (src/seatbody.h, weapon.txt "seatarms"): a view's place told (the eyes, their middle, the game's camera, less whole
//      metres), the game's view moved in each pass to that pass's eye as the game would make it there, the session's defect in pixels and its fix, what's
//      left bit for bit, the passes, the view-projections in the world only read, a frame drawn a build behind, the time, on foot nothing (v9); p3 its
//      wiring from the sources
//   The review of lane-seat3-1202 (docs/research/mounted_gun.md 15):
//   v5, v10  the passes from a whole frame's main views: the game's own order (the second pass opening with the first view's leftover main view) moves
//      both passes' arms, each to its own eye (before, the second pass's never); v4 a view from no place says its nearest place and origin (R6's);
//      v11 seatarms only in the seat told by its measured name (the Humvee's), any seat the player controls with "any"; p3 that wiring
//   The owner's play of 2026-12-02 (the .50's arms still flat: docs/research/mounted_gun.md 16):
//   w  the gunner's arms with a moving head, the views made with viewturn.h's own turn math frame by frame (the turret's camera, views.cpp's main camera,
//      camera.cpp's weapon camera where the game writes it): w1 the owner's 70 seconds replayed (his log's frames and head turn each second, the hands
//      aiming, the weapon camera's watch dropped, the picture following the game's camera): the first proof moves what his log moved, the place proof every
//      view; w2 the head at up to 200 degrees a second, the turret swung at 100; w3 an explosion's shake of 8 degrees; w4 the climb-in's end (the weapon
//      camera unturned, the head 90 degrees off, the passes learned afresh); w5 the cross-bar drawn with the weapon camera's view-projection in the world;
//      w6 what stays the game's with the head sweeping; v4 and v6 rewritten for the place proof; p2 and p3 the switches on by default
//   The review of lane-seat4-1202 (docs/research/mounted_gun.md 17):
//   v6, w1-w3, w5  the weapon camera's view-projections in the world at the game's 55 degrees up and the 2:1 window's shape across (the body lock's measure
//      in the climb-in), told by their up row, only counted and never changed (skin.cpp's call), with the FOV fix off told by nothing; w5 the move kept
//      for a later switch: each the view the game would make from its pass's eye; v4 a camera 0.72 m off a place and a mirrored one left; v12 the place
//      proof's whole metres the seat's own (0.20 m off only with them, 0.72 m never, a metre's change taken from a sure view); p4 seatfix's seats (without
//      its line the Humvee's alone; seatfix 1 every seat he controls; seatfix 0 none); p2 and p3 their wiring
//   z  the time
// Usage: mountguntest (from the project's folder or a worktree: p2 reads src\, g8 build\bf3_mem.exe). The exit code is the number of failed checks.

#include <windows.h>
#undef near  // (windows.h's old words: the checks' own names below)
#undef far

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <deque>
#include <map>
#include <string>
#include <vector>

#include "../src/mountgun.h"
#include "../src/seatbody.h"
#include "../src/seatread.h"

namespace {

using namespace mountgun;

int g_failed = 0, g_counted = 0, g_skipped = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}
void Skip(const char* id, const char* why) {
    std::printf("%-4s %-5s %s\n", id, "SKIP", why);
    ++g_skipped;
}

// A file whole (false: not there or not read); the test's own folder; a source file of the folder it runs in, its CRs out (empty: not there).
bool LoadFile(const std::wstring& path, std::vector<uint8_t>& out) {
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f)
        return false;
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    out.resize(size > 0 ? static_cast<size_t>(size) : 0);
    const size_t got = out.empty() ? 0 : std::fread(out.data(), 1, out.size(), f);
    std::fclose(f);
    return got == out.size() && !out.empty();
}
std::wstring OwnFolder() {
    wchar_t self[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    std::wstring s = self;
    return s.substr(0, s.find_last_of(L"\\/") + 1);
}
std::string ReadSource(const char* path) {
    std::string text;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return text;
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        text.append(buffer, n);
    std::fclose(f);
    text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());
    return text;
}

constexpr float kTick = 1.0f / 30.0f;
// The Humvee's vehicle's name as the shipped row has it (the second game session, S3): a read of its seat names it.
const char* const kHumveeName = kGuns[1].m[kRowVehicle].text;
const char* const kTruckName = kGuns[0].m[kRowVehicle].text;  // (from the game's data, 2026-12-02: mounted_gun.md 18)

// ------------------------------------------------------------------ the test guns ------------------------------------------------------------------

void Set(Gun& g, int row, std::initializer_list<float> v, const char* text = nullptr) {
    Measure& m = g.m[row];
    m.measured = true;
    int i = 0;
    for (float x : v)
        if (i < kRowNumbers)
            m.value[i++] = x;
    m.text = text;
}

// Every row filled: the dump's figures where it has them, made-up ones for the rest (the right handle mirrors the truck's left; the Humvee's handles
// 0.55 m behind its pivot, 0.2 m apart; the turret's answer the simulation's own).
Gun TestGun(int which) {
    Gun g = kGuns[which];
    const bool truck = which == 0;
    Set(g, kRowEntry, {1.0f});
    Set(g, kRowVehicle, {}, truck ? "TechnicalTruck_Restricted" : "HumveeArmored_hmg");
    Set(g, kRowPivot, {g.dump[kRowPivot][0], g.dump[kRowPivot][1], g.dump[kRowPivot][2]});
    Set(g, kRowCamera, {g.dump[kRowCamera][0], g.dump[kRowCamera][1], g.dump[kRowCamera][2]});
    Set(g, kRowCameraRigid, {1.0f});
    Set(g, kRowPitchLimits, {g.dump[kRowPitchLimits][0], g.dump[kRowPitchLimits][1]});
    if (truck) {
        Set(g, kRowHandleLeft, {0.139f, 0.032f, -0.307f});
        Set(g, kRowHandleRight, {-0.139f, 0.032f, -0.307f});
    } else {
        Set(g, kRowHandleLeft, {0.10f, 0.0f, -0.55f});
        Set(g, kRowHandleRight, {-0.10f, 0.0f, -0.55f});
    }
    Set(g, kRowEye, {g.dump[kRowEye][0], g.dump[kRowEye][1], g.dump[kRowEye][2]});
    Set(g, kRowClimbIn, {5.0f});
    Set(g, kRowLag, {0.15f, 0.1f});
    Set(g, kRowPadAnswer, {0.1f, 1.0f, 1.0f, 0.02f, 0.02f});
    Set(g, kRowMouseAnswer, {0.067f, 1.0f, 1.0f, 0.02f, 0.03f});
    Set(g, kRowInvert, {0.0f, 3.0f}, "GstInput.TestFlipY");  // (a made-up key: which key it is is R5's)
    Set(g, kRowBarrelLine, {1.0f});
    Set(g, kRowFires, {1.0f});
    Set(g, kRowPadYaw, {0.405f, 0.0f, 0.475f, 9.0f, 0.825f, 19.8f, 0.9125f, 37.5f, 0.965f, 60.0f, 1.0f, 60.0f});
    Set(g, kRowPadPitch, {0.405f, 0.0f, 0.475f, 9.0f, 0.825f, 19.8f, 0.9125f, 37.5f, 0.965f, 60.0f, 1.0f, 60.0f});
    Set(g, kRowMouseYaw, {0.05f, 1200.0f});
    Set(g, kRowMousePitch, {0.04f, 1200.0f});
    Set(g, kRowArmsDraws, {13755.0f, 15051.0f});
    Set(g, kRowCrosshairDraw, {1.0f});
    Set(g, kRowTurnCentre, {0.0f});
    return g;
}

Geometry TestGeometry(int which) {
    Geometry g;
    const Gun gun = TestGun(which);
    GeometryOf(gun, g);
    return g;
}

float Deg(float radians) { return radians / kDeg; }

// ------------------------------------------------------------------ r: the rows ------------------------------------------------------------------

void Rows() {
    {
        // Uprising's run (2026-12-02) measured the Humvee's: its entry, the pivot, the camera, its rigidity, the pitch's stops, the eye, the climb-in, the
        // mouse's answer and degrees a count, the rounds along the gun, the left button, its place; the second game session of 2026-12-02 its vehicle's
        // name (S3) and its firing state and heat (R8): 16. The truck's: its gunner entry and its vehicle's name alone, both from the game's own data
        // (2026-12-02, docs/research/mounted_gun.md 18: its seat told by its name; the runbook never reached it), and its seat proven (18.4, 2026-12-03).
        const int humvee[] = {kRowEntry,     kRowPivot,    kRowCamera,     kRowCameraRigid, kRowPitchLimits, kRowEye,    kRowClimbIn,
                              kRowMouseAnswer, kRowBarrelLine, kRowFires, kRowMouseYaw,    kRowMousePitch,  kRowPlace,  kRowVehicle,
                              kRowFiring,      kRowHeat};
        int truck = 0, measured = 0, whole = 0, rows = 0;
        for (int r = 0; r < kRowCount; ++r, ++rows) {
            truck += kGuns[0].m[r].measured ? 1 : 0;
            measured += kGuns[1].m[r].measured ? 1 : 0;
        }
        for (int r : humvee)
            whole += RowState(kGuns[1], r) == RowFault::kNone ? 1 : 0;
        const bool truckRows = truck == 2 && RowState(kGuns[0], kRowEntry) == RowFault::kNone && kGuns[0].m[kRowEntry].value[0] == 1.0f &&
                               RowState(kGuns[0], kRowVehicle) == RowFault::kNone &&
                               SameText(kGuns[0].m[kRowVehicle].text, "vehicles/technicaltruck/technicaltruck_restricted_Mesh");
        Report("r1", "the shipped rows: the truck's two from the game's data (its gunner entry 1, its vehicle's name), the rest unmeasured, its seat "
                     "proven (the owner's play); the Humvee's 16 measured (Uprising's run 13, the second session its name and R8's two), each as the laws take it, and no "
                     "other, its seat proven",
               truckRows && measured == 16 && whole == 16 && kGuns[0].seatProven && kGuns[1].seatProven,
               "the truck %d of %d measured (entry %s, name %s), proven %d; the Humvee %d measured, %d of 16 whole, proven %d", truck, rows,
               RowState(kGuns[0], kRowEntry) == RowFault::kNone ? "1" : "not", kGuns[0].m[kRowVehicle].text ? kGuns[0].m[kRowVehicle].text : "none",
               kGuns[0].seatProven ? 1 : 0, measured, whole, kGuns[1].seatProven ? 1 : 0);
    }
    {
        // Each need on the truck refuses, naming its first unmeasured row and where it comes from; on the Humvee the needs its run's rows fill (telling
        // and the gun's geometry, its view, the mouse, the mouse by angle) are ready, and those it lacks name what's missing: the handles (R6) for the rate
        // law's steering and the gloves, the pad's answer, the crosshair.
        bool ok = true;
        std::string said;
        const uint32_t needs[] = {kNeedMatch, kNeedView, kNeedSteer, kNeedPad, kNeedMouse, kNeedHands, kNeedHud, kNeedAngle, kNeedBuzz};
        const char* names[] = {"match", "view", "steer", "pad", "mouse", "hands", "hud", "angle", "buzz"};
        for (int n = 0; n < 9; ++n) {
            int missing = -2;
            const bool ready = Ready(kGuns[0], needs[n], &missing);
            ok = ok && !ready && missing >= 0 && missing < kRowCount && (kRowKinds[missing].need & needs[n]);
            char line[160];
            std::snprintf(line, sizeof(line), "%s%s: %s (%s)", said.empty() ? "" : "; ", names[n], missing >= 0 ? kRowKinds[missing].name : "?",
                          missing >= 0 ? kRowKinds[missing].from : "?");
            said += line;
        }
        const int wantMissing[] = {-1, -1, kRowHandleLeft, kRowPadAnswer, -1, kRowHandleLeft, kRowCrosshairDraw, -1, -1};
        std::string humvee;
        for (int n = 0; n < 9; ++n) {
            int missing = -2;
            const bool ready = Ready(kGuns[1], needs[n], &missing);
            ok = ok && ready == (wantMissing[n] < 0) && missing == wantMissing[n];
            humvee += std::string(humvee.empty() ? "" : ", ") + names[n] + (ready ? " ready" : std::string(" no: ") + (missing >= 0 ? kRowKinds[missing].name : "?"));
        }
        Report("r2", "each need refuses on the truck naming its first unmeasured row and its source; the Humvee's ready where its run's rows fill it, else named",
               ok, "the Humvee: %s; the truck: %s", humvee.c_str(), said.c_str());
    }
    {
        // The design's sums (2.2): the truck's camera 0.61 m behind and 0.20 above its pivot, 0.63 m behind the ring's axis; the Humvee's 0.98 and 0.27,
        // 0.18; the truck's left hand's IK point 0.31 m behind its pivot, 0.14 to the side; the eye's figure the camera's at zero pitch.
        const Gun& t = kGuns[0];
        const Gun& h = kGuns[1];
        const auto near = [](float a, float b) { return std::fabs(a - b) < 0.0015f; };
        const bool ok = near(-t.dump[kRowCamera][2], 0.608f) && near(t.dump[kRowCamera][1], 0.202f) &&
                        near(t.dump[kRowPivot][2] + t.dump[kRowCamera][2], -0.632f) && near(-h.dump[kRowCamera][2], 0.978f) &&
                        near(h.dump[kRowCamera][1], 0.268f) && near(h.dump[kRowPivot][2] + h.dump[kRowCamera][2], -0.182f) &&
                        near(t.dump[kRowHandleLeft][2], -0.307f) && near(t.dump[kRowHandleLeft][0], 0.139f) &&
                        near(t.dump[kRowEye][1], t.dump[kRowPivot][1] + t.dump[kRowCamera][1]) &&
                        near(h.dump[kRowEye][2], h.dump[kRowPivot][2] + h.dump[kRowCamera][2]) && t.dump[kRowPitchLimits][1] == 20.0f &&
                        h.dump[kRowPitchLimits][1] == 35.0f;
        Report("r3", "the dump's figures beside the rows are the design's sums (2.2): only to check a measurement against", ok,
               "truck camera %.3f back %.3f up, eye %.3f behind the axis; Humvee camera %.3f back %.3f up, eye %.3f behind", -t.dump[kRowCamera][2],
               t.dump[kRowCamera][1], -(t.dump[kRowPivot][2] + t.dump[kRowCamera][2]), -h.dump[kRowCamera][2], h.dump[kRowCamera][1],
               -(h.dump[kRowPivot][2] + h.dump[kRowCamera][2]));
    }
    {
        // The review's third finding: the Humvee's active gunner entry carries the truck's pad curves (the "none" was an excluded duplicate's).
        bool same = true;
        for (int r : {kRowPadYaw, kRowPadPitch})
            for (int k = 0; k < 2; ++k)
                same = same && kGuns[0].dump[r][k] == kGuns[1].dump[r][k];
        Report("r4", "the Humvee's pad curve is the truck's (its dead zone to 0.15), not a straight line", same, "truck %.2f, Humvee %.2f",
               kGuns[0].dump[kRowPadYaw][0], kGuns[1].dump[kRowPadYaw][0]);
    }
    {
        bool ok = true;
        for (int i = 0; i < kGunCount; ++i) {
            const Gun g = TestGun(i);
            int missing = -2;
            ok = ok && Ready(g, kNeedMatch | kNeedView | kNeedSteer | kNeedPad | kNeedMouse | kNeedHands | kNeedHud, &missing) && missing == -1;
            Geometry geo;
            ok = ok && GeometryOf(g, geo) && std::fabs(geo.pitchMax - g.dump[kRowPitchLimits][1] * kDeg) < 1e-6f;
        }
        Report("r5", "a table with every row measured is ready for every need, its geometry read from it", ok, "both test guns");
    }
    {
        // The reader's layout as Uprising's run measured it (R3): every seat row and the name's rows measured, each with its source; the places as the
        // dumps have them (+0x3D0, +0x3D4, +0x3D8, +0x14, the mesh +0x170 and its name +0x8, the NameSid +0x1A0), the getters at 0x00812E00, 0x00812D90
        // and 0x00812D80 (+0x3D8's: the controlled controllable, since the review of lane-mount50-1202).
        const seatread::Layout& l = seatread::kLayout;
        const char* from = nullptr;
        const char* first = seatread::FirstUnmeasured(l, &from);
        bool sources = true;
        for (const seatread::Offset* o : {&l.attached, &l.entry, &l.controlled, &l.data, &l.nameVia, &l.name, &l.sid})
            sources = sources && o->measured && o->from && std::strstr(o->from, "R3") != nullptr;
        for (int i = 0; i < l.codeCount; ++i)
            sources = sources && l.code[i].measured && l.code[i].bytes && l.code[i].from && std::strstr(l.code[i].from, "R3") != nullptr;
        const bool places = l.attached.value == 0x3D0 && l.entry.value == 0x3D4 && l.controlled.value == 0x3D8 && l.controlled.value == seatread::kPlayerSoldier &&
                            l.data.value == 0x14 && l.nameVia.value == 0x170 && l.name.value == 0x8 && l.nameIsPointer && l.sid.value == 0x1A0 &&
                            l.codeCount == 3 && l.code[0].at + 0x400000 == 0x00812E00 && l.code[1].at + 0x400000 == 0x00812D90 &&
                            l.code[2].at + 0x400000 == 0x00812D80 && std::strcmp(l.code[2].bytes, "8B 81 D8 03 00 00 C3") == 0 &&
                            std::strcmp(l.vehicleType.value, "ClientVehicleEntity") == 0 && std::strcmp(l.dataType.value, "VehicleEntityData") == 0;
        Report("r6", "the seat reader's shipped layout: every row measured by Uprising's run (R3), each with its source; its places as the dumps have them",
               first == nullptr && seatread::NameRows(l) && sources && places, "first unmeasured %s; sources %s; places %s", first ? first : "none",
               sources ? "all R3's" : "MISSING", places ? "as measured" : "NOT");
    }
    {
        // The second review's fourth finding: a yes or no measured as no (the camera animated, the rounds along the view, the left button not firing)
        // keeps the seat off, named as no; the camera's rigidity is the steering's too (it reads the game's gun off the camera).
        bool ok = true;
        std::string said;
        for (int row : {kRowCameraRigid, kRowBarrelLine, kRowFires}) {
            Gun g = TestGun(0);
            g.m[row].value[0] = 0.0f;
            int missing = -2;
            RowFault fault = RowFault::kNone;
            const bool ready = Ready(g, kNeedMatch | kNeedView | kNeedSteer | kNeedMouse, &missing, &fault);
            const bool steer = Ready(g, kNeedSteer);
            Seat s;
            SeatRules built;
            built.built = true;
            CameraNow still;
            still.fresh = true;
            const Gun guns[2] = {g, TestGun(1)};
            SeatStep(s, SeatRead{true, true, 1, "TechnicalTruck_Restricted", true}, still, 0.0, guns, 2, built);
            ok = ok && !ready && !steer && missing == row && fault == RowFault::kNo && s.state == State::kOtherSeat && s.missing == row && s.fault == RowFault::kNo;
            said += std::string(said.empty() ? "" : "; ") + kRowKinds[row].name + ": " + RowFaultName(fault);
        }
        Report("r7", "a yes or no row measured as no keeps the seat as before, named (the camera animated, the rounds along the view, the left button)", ok, "%s",
               said.c_str());
    }
    {
        // The second review's eleventh: a row half filled is refused, never read as zeros: the lag with its yaw alone, a pad table of one pair, one with a
        // gap, one not rising, the invert row without its key, a measure's numbers not a number until filled.
        const auto fault = [](void (*spoil)(Gun&), int row) {
            Gun g = TestGun(0);
            spoil(g);
            return RowState(g, row);
        };
        const RowFault lag = fault([](Gun& g) { g.m[kRowLag].value[1] = kNaN; }, kRowLag);
        const RowFault onePair = fault([](Gun& g) { for (int i = 2; i < kRowNumbers; ++i) g.m[kRowPadYaw].value[i] = kNaN; }, kRowPadYaw);
        const RowFault gap = fault([](Gun& g) { g.m[kRowPadYaw].value[4] = g.m[kRowPadYaw].value[5] = kNaN; }, kRowPadYaw);
        const RowFault falling = fault([](Gun& g) { g.m[kRowPadYaw].value[5] = 5.0f; }, kRowPadYaw);
        const RowFault noKey = fault([](Gun& g) { g.m[kRowInvert].text = nullptr; }, kRowInvert);
        const RowFault answer = fault([](Gun& g) { g.m[kRowMouseAnswer].value[4] = kNaN; }, kRowMouseAnswer);
        const Measure fresh;
        bool nan = true;
        for (float v : fresh.value)
            nan = nan && std::isnan(v);
        Gun lagHalf = TestGun(0);
        lagHalf.m[kRowLag].value[1] = kNaN;
        AxisRows rows;
        const bool refused = !AxisRowsOf(lagHalf, 1, kNeedMouse, rows) && !RowsReady(rows);
        Report("r8", "a row half filled is refused (the lag's yaw alone, a table of one pair, with a gap, falling; the invert's key missing; an answer short)",
               lag == RowFault::kHalf && onePair == RowFault::kHalf && gap == RowFault::kHalf && falling == RowFault::kNotRising && noKey == RowFault::kHalf &&
                   answer == RowFault::kHalf && nan && refused,
               "%s; %s; %s; %s; %s; %s; a fresh row's numbers %s; the pitch's rows from a half lag %s", RowFaultName(lag), RowFaultName(onePair),
               RowFaultName(gap), RowFaultName(falling), RowFaultName(noKey), RowFaultName(answer), nan ? "not numbers" : "NUMBERS",
               refused ? "refused" : "TAKEN");
    }
    {
        // The second review's twelfth: the law's numbers from the rows alone (AxisRowsOf), each way and axis; an AxisRows not filled refused by the law
        // itself; the climb-in's length a row.
        const Gun g = TestGun(0);
        AxisRows py, pp, my, mp;
        PadTable table;
        float perCount = 0.0f;
        const bool got = AxisRowsOf(g, 0, kNeedPad, py, kNaN, &table) && AxisRowsOf(g, 1, kNeedPad, pp) && AxisRowsOf(g, 0, kNeedMouse, my, kNaN, nullptr, &perCount) &&
                         AxisRowsOf(g, 1, kNeedMouse, mp);
        const bool pad = py.most == 60.0f && py.lag == 0.15f && py.delay == 0.1f && py.least == 0.02f && py.sign == 1.0f && std::isinf(py.lo) && std::isinf(py.hi) &&
                         pp.lag == 0.1f && pp.lo == -20.0f && pp.hi == 20.0f && table.n == 6;
        const bool mouse = std::fabs(my.most - 60.0f) < 1e-3f && my.delay == 0.067f && my.least == 0.02f && std::fabs(mp.most - 48.0f) < 1e-3f && mp.least == 0.03f &&
                           perCount == 0.05f;
        AxisState s;
        const AxisOut unfilled = SteerAxis(s, AxisRows{}, 10.0f, 0.0f, 0.0, true, true);
        AxisRows wrong;
        const bool noWay = !AxisRowsOf(g, 0, kNeedHands, wrong) && !AxisRowsOf(g, 2, kNeedMouse, wrong);
        Report("r9", "the law's rows from the gun's rows alone, each way and axis (the pitch's limits its row's); an AxisRows not filled refused by the law",
               got && pad && mouse && unfilled.refused && !unfilled.sent && noWay,
               "pad yaw most %.0f lag %.2f delay %.3f least %.2f; pitch limits %.0f %.0f; mouse yaw most %.0f, pitch %.0f; unfilled %s", py.most, py.lag, py.delay,
               py.least, pp.lo, pp.hi, my.most, mp.most, unfilled.refused ? "refused" : "TAKEN");
    }
    {
        // The second review's second finding, its first fix: the game's vertical invert. The pitch's sign as R5 measured it with the key at its value then,
        // flipped for a player whose key differs (each way by the row's flips), the yaw never; a key not read, or none: as measured.
        Gun g = TestGun(0);
        const float same = SignOf(g, kNeedMouse, 1, 0.0f), other = SignOf(g, kNeedMouse, 1, 1.0f), padOther = SignOf(g, kNeedPad, 1, 1.0f),
                    yaw = SignOf(g, kNeedMouse, 0, 1.0f), unread = SignOf(g, kNeedMouse, 1, kNaN);
        g.m[kRowInvert].value[1] = 1.0f;  // (the key flips the pad's alone)
        const float mouseOnly = SignOf(g, kNeedMouse, 1, 1.0f), padOnly = SignOf(g, kNeedPad, 1, 1.0f);
        g.m[kRowInvert].text = "none";
        const float none = SignOf(g, kNeedPad, 1, 1.0f);
        AxisRows flipped;
        AxisRowsOf(TestGun(0), 1, kNeedMouse, flipped, 1.0f);
        Report("r10", "the game's invert: the pitch's sign flipped for a player whose key differs from R5's (each way by the row), the yaw never, unread or none as measured",
               same == 1.0f && other == -1.0f && padOther == -1.0f && yaw == 1.0f && unread == 1.0f && mouseOnly == 1.0f && padOnly == -1.0f && none == 1.0f &&
                   flipped.sign == -1.0f,
               "same %+.0f, other %+.0f, the pad's %+.0f, the yaw %+.0f, unread %+.0f; the pad's key: the mouse %+.0f, the pad %+.0f; none %+.0f", same, other,
               padOther, yaw, unread, mouseOnly, padOnly, none);
    }
    {
        // The Humvee's rows as Uprising's run measured them, against each other and the dump: the eye where the camera rests (the pivot and the camera
        // from it summed); the camera 0.168 m behind the axis (the run's 0.165-0.172, the dump's 0.182); the arm from the pivot to the camera 1.061 m (the
        // dump's 1.014); the pitch's stops 59.4 degrees apart (the run's 27.6 + 31.8, the dump's 70); the climb-in 4.9 s (the dump's 4.33); the mouse's
        // X 0.1083 degrees a count, its signs (right turns right, down puts the nose down), its least a count; the place's axis 7 mm from the second fit.
        const Gun& h = kGuns[1];
        const V3 p = RowV3(h.m[kRowPivot]), c = RowV3(h.m[kRowCamera]), e = RowV3(h.m[kRowEye]);
        const V3 sum = p + c;
        const float behind = -e.z, arm = Length(c), dumpArm = Length(RowV3({true, {h.dump[kRowCamera][0], h.dump[kRowCamera][1], h.dump[kRowCamera][2]}}));
        const float range = h.m[kRowPitchLimits].value[1] - h.m[kRowPitchLimits].value[0];
        const Measure& answer = h.m[kRowMouseAnswer];
        const V3 place = RowV3(h.m[kRowPlace]);
        const float second = std::sqrt((place.x - 126.536f) * (place.x - 126.536f) + (place.z + 68.148f) * (place.z + 68.148f));
        const bool ok = Length(sum - e) < 0.001f && behind >= 0.165f && behind <= 0.172f && std::fabs(arm - 1.061f) < 0.002f && std::fabs(dumpArm - 1.014f) < 0.002f &&
                        std::fabs(range - 59.4f) < 0.05f && h.m[kRowClimbIn].value[0] >= 4.77f && h.m[kRowClimbIn].value[0] <= 4.95f &&
                        std::fabs(h.m[kRowMouseYaw].value[0] - 0.1083f) < 1e-6f && answer.value[1] == 1.0f && answer.value[2] == -1.0f &&
                        std::fabs(answer.value[3] * 110.0f - 1.0f) < 1e-4f && second < 0.008f && h.m[kRowBarrelLine].value[0] == 1.0f && h.m[kRowFires].value[0] == 1.0f;
        Report("r11", "the Humvee's measured rows agree with each other and the run's numbers (the eye where the camera rests, 0.168 m behind the axis, a 1.061 m "
                      "arm, 59.4 degrees of pitch, a 4.9 s climb-in, 0.1083 degrees a count)",
               ok, "eye off the camera's rest %.4f m; %.3f m behind; arm %.3f (dump %.3f); pitch range %.1f; climb-in %.2f s; place 7 mm fit %.4f m",
               Length(sum - e), behind, arm, dumpArm, range, h.m[kRowClimbIn].value[0], second);
    }
    {
        // Telling a seat: by its entry and its vehicle's name, both measured, before anything; by its entry and its place when its name isn't measured
        // (the Humvee's), the camera's place then judged at the climb-in's end (PlaceMatches: the Humvee's camera where the run logged it at rest, its
        // axis's eye distance plus 0.3 m across, 0.3 m up or down); no entry, no gun. Only a seat whose vehicle the player controls (his +0x3D8 the
        // vehicle): entry 1 of a ride where he keeps his soldier and gun is no gun's (the review of lane-mount50-1202, its first finding).
        // Since the second game session (S3) the Humvee's name is measured: its seat is told by its entry and that name (any case), a nameless read or
        // another name no gun's; told by its place only where its name isn't measured (here a copy of its rows without it, as they were before S3).
        Gun unnamed[2] = {kGuns[0], kGuns[1]};
        unnamed[1].m[kRowVehicle] = Measure{};
        const SeatRead humvee = {true, true, 1, nullptr, true}, named = {true, true, 1, "anything", true}, passenger = {true, true, 0, kHumveeName, true},
                       onFoot = {true, false, -1, nullptr, false}, ride = {true, true, 1, kHumveeName, false},
                       itsName = {true, true, 1, "VEHICLES/HumveeArmored/spec/HumveeArmored_hmg_Mesh", true};
        Told t1 = Told::kNo, t2 = Told::kNo, t3 = Told::kNo, t4 = Told::kNo, t6 = Told::kNo, t7 = Told::kNo, t8 = Told::kNo, t9 = Told::kNo;
        const int g1 = MatchGun(unnamed, 2, humvee, &t1), g2 = MatchGun(unnamed, 2, named, &t2), g3 = MatchGun(kGuns, kGunCount, passenger, &t3),
                  g4 = MatchGun(kGuns, kGunCount, onFoot, &t4), g6 = MatchGun(kGuns, kGunCount, ride, &t6), g7 = MatchGun(kGuns, kGunCount, itsName, &t7),
                  g8 = MatchGun(kGuns, kGunCount, humvee, &t8), g9 = MatchGun(kGuns, kGunCount, named, &t9);
        Gun both[2] = {TestGun(0), kGuns[1]};  // (a test truck told by its name: entry 1 too)
        Told t5 = Told::kNo;
        const int g5 = MatchGun(both, 2, SeatRead{true, true, 1, "technicaltruck_restricted", true}, &t5);
        const Gun& h = kGuns[1];
        const bool atRest = PlaceMatches(h, {126.490f, 62.092f, -67.974f});  // (the camera at rest as the run's viewlog had it, 08:40:38.887)
        const bool turned = PlaceMatches(h, {126.532f + 0.17f, 62.11f, -68.154f});  // (the camera with the ring turned 90 degrees)
        const bool across = PlaceMatches(h, {126.532f + 0.6f, 62.11f, -68.154f}), up = PlaceMatches(h, {126.49f, 62.45f, -67.97f});
        const bool truckPlace = PlaceMatches(h, {-609.0f, 80.67f, -2091.8f}), jet = PlaceMatches(h, {50.0f, 30.0f, 400.0f});
        const bool ok = g1 == 1 && t1 == Told::kByPlace && g2 == 1 && t2 == Told::kByPlace && g3 < 0 && t3 == Told::kNo && g4 < 0 && g5 == 0 && t5 == Told::kByName &&
                        g6 < 0 && t6 == Told::kNo && g7 == 1 && t7 == Told::kByName && g8 < 0 && t8 == Told::kNo && g9 < 0 && t9 == Told::kNo && atRest && turned &&
                        !across && !up && !truckPlace && !jet && !PlaceMatches(kGuns[0], {-609.0f, 80.67f, -2091.8f});
        Report("r12", "a seat told by its entry and name first (the Humvee's measured name, any case; a nameless read or another name no gun's), else (its name "
                      "unmeasured) its entry and place, checked where the camera stands at the climb-in's end; never by another level's place, a passenger's "
                      "entry or a ride where the player keeps his soldier",
               ok, "the Humvee's entry and its name: gun %d by %s, nameless %d, another name %d; its rows without the name: gun %d by %s; a passenger's: %d; a "
                   "ride's entry 1 keeping the soldier: %d; a named test truck: %d by %s; the camera at rest %s, turned %s, 0.6 m off %s, 0.36 m up %s, at the "
                   "truck %s, the truck's own row (unmeasured) %s",
               g7, t7 == Told::kByName ? "name" : "?", g8, g9, g1, t1 == Told::kByPlace ? "place" : "?", g3, g6, g5, t5 == Told::kByName ? "name" : "?",
               atRest ? "there" : "NOT", turned ? "there" : "NOT",
               across ? "THERE" : "not", up ? "THERE" : "not", truckPlace ? "THERE" : "not", PlaceMatches(kGuns[0], {-609.0f, 80.67f, -2091.8f}) ? "THERE" : "refused");
    }
    {
        // r13: R8 as the second game session measured it on the Humvee (SESSION2_2026-12-02.md part 5): its firing state's way from the vehicle ([+0x320]
        // +0xB0, its +0x4 the WeaponFiring; the heat +0x104, the penalty +0x108, the trigger held +0x101, overheated +0x102) and the three objects' vtables;
        // its heat as the data has it (2.6: 0.075 a round, 0.5 a second, 1.2 s, 550 a minute), borne out by the poll: the sawtooth's rise 0.1875 a second (the
        // session's 0.185), the penalty's first read a 30 Hz tick in (1.2 less 1/30: the session's 1.167), a round every 0.109 s; the buzz's need (step 2,
        // not built) ready on the Humvee by them, the truck's refused naming its firing state.
        const Gun& h = kGuns[1];
        const Measure& firing = h.m[kRowFiring];
        const Measure& heat = h.m[kRowHeat];
        const bool way = RowState(h, kRowFiring) == RowFault::kNone && firing.value[0] == 800.0f && firing.value[1] == 176.0f && firing.value[2] == 4.0f &&
                         firing.value[3] == 260.0f && firing.value[4] == 264.0f && firing.value[5] == 257.0f && firing.value[6] == 258.0f && firing.text &&
                         std::strstr(firing.text, "02147838") && std::strstr(firing.text, "0214C9F0") && std::strstr(firing.text, "021AD810");
        bool dump = true;
        for (int i = 0; i < 4; ++i)
            dump = dump && heat.value[i] == h.dump[kRowHeat][i] && kGuns[0].dump[kRowHeat][i] == h.dump[kRowHeat][i];
        const float rise = heat.value[3] / 60.0f * heat.value[0] - heat.value[1], firstRead = heat.value[2] - 1.0f / 30.0f, interval = 60.0f / heat.value[3];
        int truckMissing = -2;
        const bool buzz = Ready(h, kNeedBuzz) && !Ready(kGuns[0], kNeedBuzz, &truckMissing) && truckMissing == kRowFiring;
        Report("r13", "R8 in the rows: the M2's firing state's way from the vehicle and its fields, its heat as the data has it and the poll bears out; the buzz's "
                      "need ready on the Humvee, the truck's refused",
               way && dump && RowState(h, kRowHeat) == RowFault::kNone && std::fabs(rise - 0.185f) < 0.005f && std::fabs(firstRead - 1.167f) < 0.001f &&
                   std::fabs(interval - 0.109f) < 0.001f && buzz,
               "the way %s; the heat %.3f a round, %.2f a second, %.1f s, %.0f a minute (the data's %s); the rise %.4f a second, the penalty's first read %.4f "
               "s, a round every %.4f s; the buzz %s",
               way ? "+0x320, +0xB0, +0x4: +0x104 +0x108 +0x101 +0x102" : "NOT", heat.value[0], heat.value[1], heat.value[2], heat.value[3], dump ? "alike" : "NOT",
               rise, firstRead, interval, buzz ? "ready on the Humvee, the truck's named" : "NOT");
    }
}

// ------------------------------------------------------------------ s: the seat's states ------------------------------------------------------------------

// A seat as the reader gives it: the player controlling the vehicle (his +0x3D8 the vehicle, as in R3's gunner seat) unless said otherwise.
SeatRead Read(bool vehicle, int entry, const char* name, bool controls = true) {
    SeatRead r;
    r.known = true;
    r.vehicle = vehicle;
    r.entry = entry;
    r.name = name;
    r.controls = vehicle && controls;
    return r;
}

// The run's eye on foot as the player used the Humvee's prompt (08:35:22, bf3vr_1202_final.log's viewlog): where he gets in from.
const V3 kAtPrompt{123.980f, 60.900f, -67.133f};
// On foot at a place for a second (the reader saying no seat, the game's camera of the player's kind there), ending at `until` (s).
void OnFootAt(Seat& s, V3 place, double until, const Gun* guns, int count, const SeatRules& rules) {
    CameraNow c;
    c.fresh = true;
    c.place = place;
    for (int f = 60; f >= 1; --f)
        SeatStep(s, Read(false, -1, nullptr), c, until - f / 60.0, guns, count, rules);
}

void States() {
    const Gun tested[2] = {TestGun(0), TestGun(1)};
    SeatRules built;
    built.built = true;
    CameraNow still;
    still.fresh = true;
    // s1 on foot
    {
        Seat s;
        SeatStep(s, Read(false, -1, nullptr), still, 0.0, tested, 2, built);
        bool quiet = false;
        for (int w = 0; w < kWhatCount; ++w)
            quiet = quiet || Quiet(s.state, static_cast<What>(w));
        Report("s1", "on foot: on foot, nothing quiet", s.state == State::kOnFoot && !quiet, "%s", StateName(s.state));
    }
    // s2-s4 other seats: as before
    {
        const struct {
            const char* id;
            const char* what;
            SeatRead read;
        } cases[] = {
            {"s2", "the truck's passenger seat (entry 0): another seat, as before (the review's second high finding)", Read(true, 0, "TechnicalTruck_Restricted")},
            {"s3", "Rock and a Hard Place's ride (an unknown vehicle's seat): as before", Read(true, 1, "Growler_ITV")},
            {"s4", "The Great Destroyer's police car (an unknown vehicle, entry 2: the M9 needs free hands and the look): as before", Read(true, 2, "PoliceCar")},
        };
        for (const auto& c : cases) {
            Seat s;
            bool quiet = false, ok = true;
            for (int f = 0; f < 600; ++f) {  // (ten seconds at 60: never anything else)
                SeatStep(s, c.read, still, f / 60.0, tested, 2, built);
                ok = ok && s.state == State::kOtherSeat && s.gun < 0;
                for (int w = 0; w < kWhatCount; ++w)
                    quiet = quiet || Quiet(s.state, static_cast<What>(w));
            }
            Report(c.id, c.what, ok && !quiet, "%s, quiet %s", StateName(s.state), quiet ? "something" : "nothing");
        }
    }
    {
        // The truck's gunner seat with the shipped rows: told for the truck by its entry and its vehicle's name (both from the game's data since
        // 2026-12-02, mounted_gun.md 18), its other rows unmeasured. With the switch off (not built: weapon.txt mountgun 0, the default), another seat from
        // its first frame, as before. On with the mouse by angle (src/mountseat.cpp's rules): the truck's rows aren't ready (its first unmeasured row
        // named), so another seat from its first frame too, never the climb-in's quiet list (the review of lane-mount50-1202, its third finding: it had
        // held the truck's own scene quiet up to 5.9 s); never the Humvee's (its name isn't the Humvee's).
        SeatRules angle;
        angle.need = kNeedMatch | kNeedView;
        angle.way = kNeedAngle;
        angle.built = true;
        SeatRules off = angle;
        off.built = false;
        CameraNow atTruck;
        atTruck.fresh = true;
        atTruck.place = {-608.4f, 80.67f, -2091.8f};
        Seat a, b;
        OnFootAt(a, {-610.0f, 79.5f, -2090.0f}, 0.0, kGuns, kGunCount, off);
        OnFootAt(b, {-610.0f, 79.5f, -2090.0f}, 0.0, kGuns, kGunCount, angle);
        bool offOk = true, onOk = true, quiet = false;
        State firstOn = State::kOnFoot;
        for (int f = 0; f < 600; ++f) {
            const double t = f / 60.0;
            SeatStep(a, Read(true, 1, kTruckName), atTruck, t, kGuns, kGunCount, off);
            offOk = offOk && a.state == State::kOtherSeat && !Quiet(a.state, kLookWrites);
            SeatStep(b, Read(true, 1, kTruckName), atTruck, t, kGuns, kGunCount, angle);
            if (f == 0)
                firstOn = b.state;
            onOk = onOk && b.state == State::kOtherSeat && b.gun < 0 && b.seen == 0 && b.told == Told::kByName && b.missing >= 0 && b.proven;
            for (int w = 0; w < kWhatCount; ++w)
                quiet = quiet || Quiet(b.state, static_cast<What>(w));
        }
        Report("s5", "the truck's seat with the shipped rows: the switch off, as before from its first frame; on, told for the truck by its name but its rows "
                     "not ready (the first unmeasured named), as before from its first frame too, nothing quiet, its seat proven (18.4)",
               offOk && onOk && !quiet && firstOn == State::kOtherSeat, "off: %s throughout; on: %s first, %s throughout (told %d, missing %s), quiet %s",
               offOk ? "another seat" : "NOT", StateName(firstOn), onOk ? "another seat" : "NOT", b.seen,
               b.missing >= 0 ? kRowKinds[b.missing].name : "none", quiet ? "SOMETHING" : "nothing");
    }
    {
        // s13: the Humvee's seat with the shipped rows, the switch on: the climb-in (a scripted camera: CameraNow not fresh), then the camera of the
        // player's kind at rest where the run logged it, still: the gun, the climb-in's end once. With the switch off: another seat throughout.
        SeatRules angle;
        angle.need = kNeedMatch | kNeedView;
        angle.way = kNeedAngle;
        angle.built = true;
        SeatRules off = angle;
        off.built = false;
        Seat a, b;
        OnFootAt(a, kAtPrompt, 0.0, kGuns, kGunCount, angle);  // (the player at the prompt, as the run had him)
        OnFootAt(b, kAtPrompt, 0.0, kGuns, kGunCount, off);
        int ends = 0;
        double endedAt = -1.0;
        bool offOk = true;
        for (int f = 0; f < 600; ++f) {
            const double t = f / 60.0;
            CameraNow c;
            c.fresh = t >= 4.8;  // (the scripted climb-in's camera, 4.77-4.90 s, isn't the player's kind)
            c.yaw = -163.21f * kDeg, c.pitch = -0.017f;
            c.place = {126.490f, 62.092f, -67.974f};
            SeatStep(a, Read(true, 1, kHumveeName), c, t, kGuns, kGunCount, angle);
            if (a.climbEnded)
                ++ends, endedAt = t;
            SeatStep(b, Read(true, 1, kHumveeName), c, t, kGuns, kGunCount, off);
            offOk = offOk && b.state == State::kOtherSeat;
        }
        Report("s13", "the Humvee's seat with the shipped rows, the switch on: its climb-in, the gun once the camera has rested 0.5 s at its place; off: as before",
               a.state == State::kGun && a.gun == 1 && ends == 1 && endedAt > 5.25 && endedAt < 5.4 && offOk && a.told == Told::kByName,
               "on: %s (gun %d), the climb-in ended at %.2f s (%d time); off: %s", StateName(a.state), a.gun, endedAt, ends, offOk ? "as before" : "NOT");
    }
    {
        Seat s;
        SeatRules notBuilt = built;
        notBuilt.built = false;
        bool ok = true;
        for (int f = 0; f < 600; ++f) {
            SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), still, f / 60.0, tested, 2, notBuilt);
            ok = ok && s.state == State::kOtherSeat;
        }
        Report("s6", "the truck's gunner seat told, its rows all measured, step 1's runtime not built (today): as before", ok && s.seen == 0, "%s, told %d",
               StateName(s.state), s.seen);
    }
    {
        // One row unmeasured keeps the told gun out, named.
        Gun partial[2] = {TestGun(0), TestGun(1)};
        partial[0].m[kRowLag].measured = false;
        Seat s;
        SeatStep(s, Read(true, 1, "technicaltruck_restricted"), still, 0.0, partial, 2, built);
        Report("s7", "a told gun with one row unmeasured (the turret's lag): as before, that row named", s.state == State::kOtherSeat && s.seen == 0 &&
                                                                                                      s.missing == kRowLag,
               "%s, missing: %s", StateName(s.state), s.missing >= 0 ? kRowKinds[s.missing].name : "none");
    }
    {
        // The climb-in: the camera moving to 0.3 s then still: ends at the least, 1 s. Moving to 2 s: at 2.5 s. Never still: at its row's length and a
        // second (the test gun's 5 s: at 6; a gun whose climb-in is 2.5 s: at 3.5).
        Gun shortIn[2] = {TestGun(0), TestGun(1)};
        shortIn[0].m[kRowClimbIn].value[0] = 2.5f;
        const auto run = [&](double movingUntil, double& endedAt, int& ends, const Gun* guns = nullptr) {
            Seat s;
            endedAt = -1.0, ends = 0;
            for (int f = 0; f <= 600; ++f) {
                const double t = f / 60.0;
                CameraNow c;
                c.fresh = true;
                c.yaw = t < movingUntil ? static_cast<float>(t) * 0.5f : static_cast<float>(movingUntil) * 0.5f;
                c.place = {static_cast<float>(t < movingUntil ? t : movingUntil) * 0.1f, 2.0f, 0.0f};
                SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), c, t, guns ? guns : tested, 2, built);
                if (f == 0 && s.state != State::kClimbIn)
                    return false;
                if (s.climbEnded) {
                    ++ends;
                    endedAt = t;
                }
            }
            return s.state == State::kGun;
        };
        double a = 0, b = 0, c = 0, d = 0;
        int na = 0, nb = 0, nc = 0, nd = 0;
        const bool ra = run(0.3, a, na), rb = run(2.0, b, nb), rc = run(100.0, c, nc), rd = run(100.0, d, nd, shortIn);
        Report("s8", "the climb-in: the gun's seat begins with it; ends after 0.5 s still, no sooner than 1 s, at its row's length and a second at most, once",
               ra && rb && rc && rd && std::fabs(a - 1.0) < 0.02 && std::fabs(b - 2.5) < 0.04 && std::fabs(c - 6.0) < 0.02 && std::fabs(d - 3.5) < 0.02 && na == 1 &&
                   nb == 1 && nc == 1 && nd == 1,
               "still from 0.3 s: %.2f s; from 2 s: %.2f s; never: %.2f s (its row 5 s), %.2f s (2.5 s)", a, b, c, d);
    }
    {
        Seat s;
        for (int f = 0; f < 600; ++f)
            SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), still, f / 60.0, tested, 2, built);
        const State on = s.state;
        SeatStep(s, Read(false, -1, nullptr), still, 10.01, tested, 2, built);
        const State off = s.state;
        SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), still, 10.02, tested, 2, built);
        const State again = s.state;
        Report("s9", "the seat gone (a pull-out, a death: the read says no vehicle): on foot at once; back on: the climb-in again",
               on == State::kGun && off == State::kOnFoot && again == State::kClimbIn, "%s, %s, %s", StateName(on), StateName(off), StateName(again));
    }
    {
        // The second review's ninth finding: a read missed for a moment (the reader's memory unreadable, a hitch) holds the seat as it was; missed past a
        // quarter second, on foot. Before, one unread frame gave a frame of today's rules and a new climb-in of 1 to 6 s.
        Seat s;
        for (int f = 0; f < 600; ++f)
            SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), still, f / 60.0, tested, 2, built);
        const SeatRead unknown;
        bool held = true;
        for (int f = 1; f <= 12; ++f) {  // (0.2 s at 60)
            SeatStep(s, unknown, still, 10.0 + f / 60.0, tested, 2, built);
            held = held && s.state == State::kGun && !s.changed;
        }
        SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), still, 10.21, tested, 2, built);
        const State back = s.state;
        for (int f = 1; f <= 18; ++f)  // (0.3 s)
            SeatStep(s, unknown, still, 10.21 + f / 60.0, tested, 2, built);
        Report("s12", "a read missed 0.2 s holds the gun's seat as it was (no climb-in again); missed 0.3 s, on foot", held && back == State::kGun &&
                                                                                                                   s.state == State::kOnFoot,
               "held %s, after it %s, then %s", held ? "yes" : "NO", StateName(back), StateName(s.state));
    }
    {
        // The second review's third finding: a guard's stop (here a camera that doesn't follow the turret: no answer) ends the steering of both axes
        // and puts the seat back to today's behaviour, said, till the seat is left; back on, the climb-in again.
        Seat s;
        for (int f = 0; f < 600; ++f)
            SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), still, f / 60.0, tested, 2, built);
        const State on = s.state;
        SeatAxes axes;
        const bool rows = AxisRowsOf(tested[0], 0, kNeedMouse, axes.rows[0]) && AxisRowsOf(tested[0], 1, kNeedMouse, axes.rows[1]);
        CameraNow frozen;  // (fresh, but never moving: a copy of some other camera)
        frozen.fresh = true;
        double stoppedAt = -1.0;
        float sentAfter = 0.0f;
        bool otherAfter = true;
        for (int f = 0; f < 72 * 4; ++f) {
            const double now = 10.0 + f / 72.0;
            SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), frozen, now, tested, 2, built);
            const SeatSteerOut o = SeatSteer(s, axes, 6.0f * kDeg, 2.0f * kDeg, frozen, now, true);
            if (stoppedAt >= 0.0) {
                sentAfter += std::fabs(o.axis[0].rate) + std::fabs(o.axis[1].rate);
                otherAfter = otherAfter && s.state == State::kOtherSeat;
            }
            if (o.stopped && stoppedAt < 0.0)
                stoppedAt = now - 10.0;
        }
        SeatStep(s, Read(false, -1, nullptr), frozen, 15.0, tested, 2, built);
        SeatStep(s, Read(true, 1, "TechnicalTruck_Restricted"), frozen, 15.1, tested, 2, built);
        Report("s11", "a guard's stop ends both axes' steering and puts the seat back as before till it's left (said); back on: the climb-in again",
               on == State::kGun && rows && stoppedAt > 0.0 && stoppedAt < 2.0 && sentAfter == 0.0f && otherAfter && s.state == State::kClimbIn &&
                   s.stopped == SteerStop::kNone,
               "stopped at %.2f s (%s), nothing asked after (%.1f), another seat after: %s; back on: %s", stoppedAt, SteerStopName(axes.axis[0].stop != SteerStop::kNone ?
                                                                                                                        axes.axis[0].stop : axes.axis[1].stop),
               sentAfter, otherAfter ? "yes" : "NO", StateName(s.state));
    }
    {
        // The design's first table (the review's second high finding): any seat the reader can't place in a row as a scripted one. Shown quieting Rock's ride.
        const auto broken = [&](const SeatRead& r) { return r.known && r.vehicle ? (MatchGun(tested, 2, r) >= 0 ? State::kGun : State::kClimbIn) : State::kOnFoot; };
        const State ride = broken(Read(true, 1, "Growler_ITV"));
        Report("s10", "the design's first table, shown failing: it would hold Rock's ride's look writes and free hands quiet",
               Quiet(ride, kLookWrites) && Quiet(ride, kFreeHands), "the ride as %s: the look's writes %s", StateName(ride),
               Quiet(ride, kLookWrites) ? "quiet (broken)" : "as before");
    }
    {
        // s14: the review of lane-mount50-1202, its first, third and ninth findings, with the shipped rows and the switch on (mountgun 1, the mouse by
        // angle): an entry-1 seat is the Humvee's only where the player controls the vehicle and got in from near its place (his eye on foot within 5 m
        // across and 4 m up or down, read no more than 3 s before the seat). From the Humvee's prompt: its climb-in. Otherwise another seat from its first
        // frame, nothing quiet at any frame (the climb-in's quiet list had held up to 5.9 s in every entry-1 seat of any level): Going Hunting's jet
        // (a level begun in the seat: no eye on foot, the camera flying), the eye on foot by the Humvee but 5 s before (a scene between), a ride where
        // he keeps his own soldier (+0x3D8 the soldier) at entry 1 beside the Humvee. And the seat's state for the plain fixes (ControlsVehicle): the
        // gunner's yes, the ride's no.
        SeatRules angle;
        angle.need = kNeedMatch | kNeedView;
        angle.way = kNeedAngle;
        angle.built = true;
        struct Got {
            State first = State::kOnFoot;
            bool other = true, quiet = false, atStart = false, controls = false;
        };
        const auto run = [&](bool foot, V3 footAt, double footBefore, bool controls) {
            Got g;
            Seat s;
            if (foot)
                OnFootAt(s, footAt, -footBefore, kGuns, kGunCount, angle);
            for (int f = 0; f < 600; ++f) {
                const double t = f / 60.0;
                CameraNow c;
                c.fresh = true;
                c.yaw = static_cast<float>(t) * 0.3f, c.pitch = 0.05f;  // (moving: a flying jet's, a ride's)
                c.place = {static_cast<float>(t) * 50.0f, 800.0f, 3000.0f};
                SeatStep(s, Read(true, 1, kHumveeName, controls), c, t, kGuns, kGunCount, angle);
                if (f == 0)
                    g.first = s.state, g.atStart = s.refusedAtStart, g.controls = ControlsVehicle(s);
                g.other = g.other && s.state == State::kOtherSeat && s.gun < 0;
                for (int w = 0; w < kWhatCount; ++w)
                    g.quiet = g.quiet || Quiet(s.state, static_cast<What>(w));
            }
            return g;
        };
        Seat humvee;
        OnFootAt(humvee, kAtPrompt, 0.0, kGuns, kGunCount, angle);
        SeatStep(humvee, Read(true, 1, kHumveeName), CameraNow{}, 0.0, kGuns, kGunCount, angle);
        const bool humveeOk = humvee.state == State::kClimbIn && humvee.gun == 1 && ControlsVehicle(humvee) && Quiet(humvee.state, kLookWrites);
        const Got jet = run(false, {}, 0.0, true), late = run(true, kAtPrompt, 5.0, true), ride = run(true, kAtPrompt, 0.0, false);
        // (5.6 m across from the Humvee's place, 3 m further from it than the prompt's eye; 6.2 m under it)
        const Got far = run(true, {kAtPrompt.x - 3.0f, kAtPrompt.y, kAtPrompt.z}, 0.0, true), low = run(true, {kAtPrompt.x, kAtPrompt.y - 5.0f, kAtPrompt.z}, 0.0, true);
        const bool ok = humveeOk && jet.first == State::kOtherSeat && jet.other && !jet.quiet && jet.atStart && late.other && !late.quiet && late.atStart &&
                        ride.other && !ride.quiet && !ride.atStart && !ride.controls && far.other && !far.quiet && far.atStart && low.other && !low.quiet &&
                        low.atStart;
        Report("s14", "an entry-1 seat is the Humvee's only where the player controls it and got in from near its place: from its prompt the climb-in; a level begun "
                      "in a seat, an eye on foot 5 s old, 5.6 m across or 6.2 m under, a ride keeping his soldier: as before from the first frame, nothing quiet",
               ok, "from the prompt: %s (gun %d, controls %d); a level begun in the seat: %s first, %s, quiet %s; 5 s before: %s; a ride keeping his soldier: %s, "
                   "controls %d; 5.6 m across: %s; 6.2 m under: %s",
               StateName(humvee.state), humvee.gun, ControlsVehicle(humvee), StateName(jet.first), jet.other ? "as before throughout" : "NOT",
               jet.quiet ? "SOMETHING" : "nothing", late.other && !late.quiet ? "as before" : "NOT", ride.other && !ride.quiet ? "as before" : "NOT",
               ride.controls, far.other && !far.quiet ? "as before" : "NOT", low.other && !low.quiet ? "as before" : "NOT");
    }
    {
        // s15: once S3 fills the Humvee's name, the seat told by its name is checked by its place too (the ninth finding: by name, PlaceMatches had never
        // been asked, and any entry-1 seat of a vehicle with the same mesh in another level would have been the M2's): from the prompt, the camera at rest
        // at its place, the gun; the camera 0.6 m off at the climb-in's end, as before; got in from another level's place, as before from the first frame.
        Gun named[2] = {kGuns[0], kGuns[1]};
        named[1].m[kRowVehicle] = Measured(kNaN, kNaN, kNaN, kNaN, kNaN, "vehicles/humveearmored/humveearmored_hmg_Mesh");
        SeatRules angle;
        angle.need = kNeedMatch | kNeedView;
        angle.way = kNeedAngle;
        angle.built = true;
        const auto run = [&](V3 footAt, V3 cameraAt, Told& told, bool& atStart) {
            Seat s;
            OnFootAt(s, footAt, 0.0, named, 2, angle);
            for (int f = 0; f < 600; ++f) {
                const double t = f / 60.0;
                CameraNow c;
                c.fresh = t >= 4.8;
                c.yaw = -163.21f * kDeg, c.pitch = -0.017f;
                c.place = cameraAt;
                SeatStep(s, Read(true, 1, "vehicles/humveearmored/humveearmored_hmg_Mesh"), c, t, named, 2, angle);
                if (f == 0)
                    told = s.told, atStart = s.refusedAtStart;
            }
            return s.state;
        };
        Told t1 = Told::kNo, t2 = Told::kNo, t3 = Told::kNo;
        bool s1 = false, s2 = false, s3 = false;
        const State there = run(kAtPrompt, {126.490f, 62.092f, -67.974f}, t1, s1), off = run(kAtPrompt, {126.490f + 0.6f, 62.092f, -67.974f}, t2, s2),
                    elsewhere = run({-610.0f, 79.5f, -2090.0f}, {-608.4f, 80.67f, -2091.8f}, t3, s3);
        Report("s15", "a seat told by its name is checked by its place too: at its place the gun; 0.6 m off at the climb-in's end, as before; got in elsewhere, as "
                      "before from its first frame",
               there == State::kGun && t1 == Told::kByName && !s1 && off == State::kOtherSeat && !s2 && elsewhere == State::kOtherSeat && s3,
               "at its place: %s (by %s); 0.6 m off: %s; elsewhere: %s (at its start %d)", StateName(there), t1 == Told::kByName ? "name" : "?", StateName(off),
               StateName(elsewhere), s3);
    }
}

// ------------------------------------------------------------------ q: the quiet list ------------------------------------------------------------------

void QuietList() {
    {
        bool ok = true;
        std::string quiet;
        for (int w = 0; w < kWhatCount; ++w) {
            const What what = static_cast<What>(w);
            const bool always = what == kFire || what == kUse || what == kRecenter;
            ok = ok && !Quiet(State::kOnFoot, what) && !Quiet(State::kOtherSeat, what);
            ok = ok && Quiet(State::kClimbIn, what) == !always && Quiet(State::kGun, what) == !always;
            if (!always) {
                if (!quiet.empty())
                    quiet += ", ";
                quiet += WhatName(w);
            }
        }
        Report("q1", "in a gun's seat everything but the fire, the use and the recenter is quiet; on foot and in other seats nothing", ok, "quiet: %s",
               quiet.c_str());
    }
    {
        bool ok = true;
        for (State s : {State::kOnFoot, State::kOtherSeat})
            ok = ok && StickDirect(s, true) && !StickDirect(s, false);
        for (State s : {State::kClimbIn, State::kGun})
            ok = ok && StickDirect(s, true) && StickDirect(s, false);
        Report("q2", "the stick's turn: on foot and in other seats as before; in the gun's seat always taken directly", ok, "");
    }
    {
        // The review's case, through the rule input.cpp's UpdateTurn runs (RouteStick, MouseTurnRate: the second review's thirteenth finding, the test had
        // copied the routing): the stick held 2 s at 72 Hz, the look's writes quiet (today's rule says "through the mouse"), turn_speed 15 (the default:
        // 1080 counts a second at full deflection). In the climb-in and on the gun, no mouse X; on foot and in another seat, today's.
        const auto counts = [](State state, bool onFootDirect) {
            float sent = 0.0f, taken = 0.0f;
            for (int f = 0; f < 144; ++f) {
                const StickRoute route = RouteStick(state, onFootDirect, 1.0f);
                sent += MouseTurnRate(route.mouse, 15.0f) / 72.0f;
                taken += StickAmount(route.turn);
            }
            return std::make_pair(sent, taken);
        };
        const auto gun = counts(State::kGun, false), climb = counts(State::kClimbIn, false), foot = counts(State::kOnFoot, false),
                   other = counts(State::kOtherSeat, false), direct = counts(State::kOnFoot, true);
        const bool half = std::fabs(StickAmount(0.6f) - 0.5f) < 1e-5f && StickAmount(-0.2f) == 0.0f && std::fabs(MouseTurnRate(-0.6f, 15.0f) + 540.0f) < 0.01f &&
                          MouseTurnRate(0.1f, 15.0f) == 0.0f;
        Report("q3", "the stick held 2 s in the gun's seat (climb-in and gun): no mouse X sent (the ring's turn), the turn taken for the body; elsewhere as today",
               gun.first == 0.0f && climb.first == 0.0f && gun.second > 0.0f && std::fabs(foot.first - 2160.0f) < 0.5f && other.first == foot.first &&
                   direct.first == 0.0f && direct.second > 0.0f && half,
               "%.0f counts sent in the seat; today's routing with the look quiet sends %.0f (on foot, another seat %.0f), turning the turret", gun.first,
               foot.first, other.first);
    }
}

// ------------------------------------------------------------------ h: the handle law ------------------------------------------------------------------

struct Scene {
    Geometry g;
    V3 ring{10.0f, 2.0f, -30.0f};
    float body = 0.3f;  // the body's yaw (radians)
};

V3 HandsAt(const Scene& sc, int handle, float yaw, float pitch, V3 offset) { return HandleAt(sc.g, sc.ring, handle, yaw, pitch) + offset; }

// Two hands taken at the game's (yaw0, pitch0) with offsets; then hands placed for the gun at (yaw1, pitch1) (each hand its handle there plus its offset,
// turned with the frame); the solve's answer.
struct Answer {
    float yaw, pitch;
};
Answer TakeAndMove(const Scene& sc, float yaw0, float pitch0, V3 off0, V3 off1, float yaw1, float pitch1) {
    Holds h;
    HandsNow n;
    n.at[0] = HandsAt(sc, 0, yaw0, pitch0, off0);
    n.at[1] = HandsAt(sc, 1, yaw0, pitch0, off1);
    n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
    HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, sc.body);
    // The hands moved as the handles would for (yaw1, pitch1), the offsets turned as a hand pair turned with the gun would turn them.
    const float turn = yaw1 - yaw0;
    n.at[0] = HandsAt(sc, 0, yaw1, pitch1, Turn(turn, off0));
    n.at[1] = HandsAt(sc, 1, yaw1, pitch1, Turn(turn, off1));
    HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, sc.body);
    Answer a{yaw0, pitch0};
    Solve(sc.g, sc.ring, h, n.at, a.yaw, a.pitch);
    return a;
}

void HandleLaw() {
    {
        float worst = 0.0f;
        for (float yaw = -3.0f; yaw <= 3.0f; yaw += 0.37f)
            for (float pitch = -1.2f; pitch <= 1.2f; pitch += 0.29f) {
                const V3 f = Forward(yaw, pitch);
                worst = std::fmax(worst, std::fabs(Wrap(YawOf(f) - yaw)) + std::fabs(PitchOf(f) - pitch));
                // A camera's rows (right, up, back) at that yaw and pitch: back = -forward.
                const V3 up = Turn(yaw, Tilt(pitch, {0.0f, 1.0f, 0.0f})), right = Turn(yaw, {-1.0f, 0.0f, 0.0f});
                const float rows[9] = {right.x, right.y, right.z, up.x, up.y, up.z, -f.x, -f.y, -f.z};
                float y = 0.0f, p = 0.0f;
                AnglesOfRows(rows, y, p);
                worst = std::fmax(worst, std::fabs(Wrap(y - yaw)) + std::fabs(p - pitch));
                // and the game's look yaw's own sense: turning right grows it (the right row at yaw 0 is -x: a turn right moves forward toward -x)
                const V3 g = Forward(yaw + 0.01f, pitch);
                worst = std::fmax(worst, Dot(g - f, right) < 0.0f ? 1.0f : 0.0f);
            }
        Report("h1", "the angles: a forward and a camera's rows give back their yaw and pitch, the yaw growing turning right as the game's look", worst < 1e-4f,
               "worst %.2e rad", worst);
    }
    {
        float worst = 0.0f;
        for (int which = 0; which < 2; ++which) {
            Scene sc;
            sc.g = TestGeometry(which);
            for (float yaw = -3.0f; yaw <= 3.0f; yaw += 0.41f)
                for (float pitch = sc.g.pitchMin; pitch <= sc.g.pitchMax; pitch += 0.07f) {
                    const V3 cam = CameraAt(sc.g, sc.ring, yaw, pitch);
                    worst = std::fmax(worst, Length(RingFromCamera(sc.g, cam, yaw, pitch) - sc.ring));
                }
        }
        Report("h2", "the ring's axis point from the game's camera (rigid on the gun), both guns, every yaw and pitch", worst < 1e-5f, "worst %.2e m", worst);
    }
    {
        // A take never jumps: hands 5 to 25 cm off the handles every way (arms not the gunner's), the solve right after gives the game's gun.
        float worst = 0.0f;
        for (int which = 0; which < 2; ++which) {
            Scene sc;
            sc.g = TestGeometry(which);
            for (int k = 0; k < 40; ++k) {
                const float yaw0 = -2.5f + 0.13f * k, pitch0 = sc.g.pitchMin + (sc.g.pitchMax - sc.g.pitchMin) * (k % 7) / 6.0f;
                const V3 off0{0.05f * std::sin(k * 1.3f), -0.1f + 0.04f * std::cos(k * 0.7f), -0.15f + 0.02f * (k % 5)};
                const V3 off1{-0.06f * std::cos(k * 0.9f), -0.08f, -0.2f + 0.03f * (k % 3)};
                const Answer a = TakeAndMove(sc, yaw0, pitch0, off0, off1, yaw0, pitch0);
                worst = std::fmax(worst, std::fabs(Wrap(a.yaw - yaw0)) + std::fabs(a.pitch - pitch0));
            }
        }
        Report("h3", "a take never moves the gun: two hands closing 5 to 25 cm off the handles, the gun stays where the game has it", Deg(worst) < 0.01f,
               "worst %.4f degrees", Deg(worst));
    }
    {
        // Both hands moved as the handles would be for another yaw and pitch: the solve finds it. Both shapes, a full grid.
        float worst[2] = {};
        for (int which = 0; which < 2; ++which) {
            Scene sc;
            sc.g = TestGeometry(which);
            for (float dy = -2.1f; dy <= 2.1f; dy += 0.26f)
                for (float pitch = sc.g.pitchMin; pitch <= sc.g.pitchMax + 1e-4f; pitch += (sc.g.pitchMax - sc.g.pitchMin) / 6.0f) {
                    const float yaw0 = 0.4f, pitch0 = 0.05f;
                    const Answer a = TakeAndMove(sc, yaw0, pitch0, {0.03f, -0.12f, -0.18f}, {-0.04f, -0.1f, -0.2f}, yaw0 + dy, pitch);
                    worst[which] = std::fmax(worst[which], std::fabs(Wrap(a.yaw - (yaw0 + dy))) + std::fabs(a.pitch - pitch));
                }
        }
        Report("h4", "two hands put the handles anywhere the gun can take them (120 degrees each way, every pitch): the gun is put there", Deg(worst[0]) < 0.05f &&
                                                                                                                                       Deg(worst[1]) < 0.05f,
               "worst: the truck %.4f, the Humvee %.4f degrees", Deg(worst[0]), Deg(worst[1]));
    }
    // The owner's call 1, both shapes, and up and down.
    {
        Scene sc;
        sc.g = TestGeometry(0);
        const float yaw0 = sc.body, pitch0 = 0.0f;
        Holds h;
        HandsNow n;
        n.at[0] = HandsAt(sc, 0, yaw0, pitch0, {0.0f, -0.1f, -0.15f});
        n.at[1] = HandsAt(sc, 1, yaw0, pitch0, {0.0f, -0.1f, -0.15f});
        n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
        HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, sc.body);
        const V3 left = Turn(sc.body, {0.1f, 0.0f, 0.0f});  // (the body's left: +x at its yaw 0)
        HandsNow moved = n;
        moved.at[0] = n.at[0] + left, moved.at[1] = n.at[1] + left;
        HoldStep(h, moved, sc.g, sc.ring, yaw0, pitch0, sc.body);
        float yaw = yaw0, pitch = pitch0;
        Solve(sc.g, sc.ring, h, moved.at, yaw, pitch);
        const float turned = Deg(Wrap(yaw - yaw0));
        HandsNow raised = n;
        raised.at[0].y += 0.05f, raised.at[1].y += 0.05f;
        HoldStep(h, raised, sc.g, sc.ring, yaw0, pitch0, sc.body);
        float yaw2 = yaw0, pitch2 = pitch0;
        Solve(sc.g, sc.ring, h, raised.at, yaw2, pitch2);
        Report("h5", "the truck's post (the owner's call 1): both handles pushed 10 cm left swing the barrel right; raised 5 cm, the muzzle goes down",
               turned > 10.0f && turned < 30.0f && Deg(pitch2) < -5.0f, "the barrel %.1f degrees right; the muzzle %.1f degrees", turned, Deg(pitch2));
    }
    {
        // The Humvee: both arms swung left round the gunner (about his eye) by 20 degrees: the gun turns left.
        Scene sc;
        sc.g = TestGeometry(1);
        const float yaw0 = sc.body, pitch0 = 0.0f;
        const V3 eye = sc.ring + Turn(sc.body, sc.g.eye);
        Holds h;
        HandsNow n;
        n.at[0] = HandsAt(sc, 0, yaw0, pitch0, {0.0f, -0.05f, -0.1f});
        n.at[1] = HandsAt(sc, 1, yaw0, pitch0, {0.0f, -0.05f, -0.1f});
        n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
        HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, sc.body);
        HandsNow swung = n;
        for (int i = 0; i < 2; ++i)
            swung.at[i] = eye + Turn(-20.0f * kDeg, n.at[i] - eye);
        HoldStep(h, swung, sc.g, sc.ring, yaw0, pitch0, sc.body);
        float yaw = yaw0, pitch = pitch0;
        Solve(sc.g, sc.ring, h, swung.at, yaw, pitch);
        const float turned = Deg(Wrap(yaw - yaw0));
        Report("h6", "the Humvee's ring: both arms swung 20 degrees left round the gunner turn the gun left", turned < -15.0f, "%.1f degrees", turned);
    }
    {
        // One hand: its handle follows it. The other let go: the gun still goes by the one.
        float worst = 0.0f;
        for (int which = 0; which < 2; ++which) {
            Scene sc;
            sc.g = TestGeometry(which);
            for (int k = 0; k < 24; ++k) {
                const float yaw0 = 0.2f, pitch0 = 0.0f, yaw1 = yaw0 + 0.06f * (k - 12), pitch1 = 0.02f * ((k % 9) - 4);
                Holds h;
                HandsNow n;
                n.at[1] = HandsAt(sc, 1, yaw0, pitch0, {0.0f, -0.08f, -0.12f});
                n.tracked[1] = n.squeezed[1] = true;
                n.at[0] = {0.0f, 0.0f, 0.0f};
                HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, sc.body);
                n.at[1] = HandsAt(sc, 1, yaw1, pitch1, {0.0f, -0.08f, -0.12f});
                HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, sc.body);
                float yaw = yaw0, pitch = pitch0;
                for (int f = 0; f < 4; ++f)  // (a few frames: it goes by steps from its last answer)
                    Solve(sc.g, sc.ring, h, n.at, yaw, pitch);
                worst = std::fmax(worst, Length(Wanted(h.hold[1], n.at[1], h.heading) - HandleAt(sc.g, sc.ring, h.hold[1].handle, yaw, pitch)));
            }
        }
        Report("h7", "one hand alone: its handle comes to it within a few frames (any yaw, pitch inside the limits)", worst < 0.001f, "worst %.2f mm",
               worst * 1000.0f);
    }
    {
        Scene sc;
        sc.g = TestGeometry(0);
        const Answer a = TakeAndMove(sc, 0.0f, 0.0f, {}, {}, 0.0f, 0.0f);
        (void)a;
        // Hands asking past the limits: pitch held at them.
        Holds h;
        HandsNow n;
        n.at[0] = HandsAt(sc, 0, 0.0f, 0.0f, {});
        n.at[1] = HandsAt(sc, 1, 0.0f, 0.0f, {});
        n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
        HoldStep(h, n, sc.g, sc.ring, 0.0f, 0.0f, sc.body);
        HandsNow low = n, high = n;
        low.at[0].y -= 0.4f, low.at[1].y -= 0.4f;     // handles down: the muzzle up, past +20
        high.at[0].y += 0.4f, high.at[1].y += 0.4f;   // handles up: the muzzle down, past -20
        float y1 = 0.0f, p1 = 0.0f, y2 = 0.0f, p2 = 0.0f;
        Solve(sc.g, sc.ring, h, low.at, y1, p1);
        Solve(sc.g, sc.ring, h, high.at, y2, p2);
        Report("h8", "the pitch limits: hands asking past them hold the gun at them", std::fabs(Deg(p1) - 20.0f) < 1e-3f && std::fabs(Deg(p2) + 20.0f) < 1e-3f,
               "%.3f and %.3f degrees", Deg(p1), Deg(p2));
    }
    {
        // The spread and the roll move nothing: the hands apart by 10 cm each way, one up and the other down by 4 cm.
        Scene sc;
        sc.g = TestGeometry(0);
        Holds h;
        HandsNow n;
        n.at[0] = HandsAt(sc, 0, 0.3f, 0.05f, {0.02f, -0.1f, -0.15f});
        n.at[1] = HandsAt(sc, 1, 0.3f, 0.05f, {-0.02f, -0.1f, -0.15f});
        n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
        HoldStep(h, n, sc.g, sc.ring, 0.3f, 0.05f, sc.body);
        V3 side = n.at[0] - n.at[1];  // (along the hands' own line, across the ground: a spread across it turns the line, and the gun with it)
        side.y = 0.0f;
        side = side * (1.0f / Length(side));
        HandsNow spread = n, roll = n;
        spread.at[0] = n.at[0] + side * 0.1f, spread.at[1] = n.at[1] - side * 0.1f;
        roll.at[0].y += 0.04f, roll.at[1].y -= 0.04f;
        float ys = 0.3f, ps = 0.05f, yr = 0.3f, pr = 0.05f;
        HoldStep(h, spread, sc.g, sc.ring, 0.3f, 0.05f, sc.body);
        Solve(sc.g, sc.ring, h, spread.at, ys, ps);
        HoldStep(h, roll, sc.g, sc.ring, 0.3f, 0.05f, sc.body);
        Solve(sc.g, sc.ring, h, roll.at, yr, pr);
        const float moved = std::fmax(std::fabs(Deg(Wrap(ys - 0.3f))) + std::fabs(Deg(ps - 0.05f)), std::fabs(Deg(Wrap(yr - 0.3f))) + std::fabs(Deg(pr - 0.05f)));
        Report("h9", "the hands' spread and roll move nothing (the gun can't stretch or roll)", moved < 0.05f, "%.4f degrees at most", moved);
    }
    {
        // The stick's orbit (the review's fifth finding): the hands still in the room, the body turned 90 degrees about the ring's axis: the room with it,
        // the gun's target with it, exactly. With the offsets kept in the world frame instead (the design as written), 26 degrees off on the truck.
        float off[2] = {}, broken = 0.0f;
        for (int pair = 0; pair < 2; ++pair) {
            Scene sc;
            sc.g = TestGeometry(0);
            Body b;
            b.have = true, b.yaw = 0.2f, b.ring = sc.ring;
            const float yaw0 = b.yaw, pitch0 = 0.0f;
            // The room: its centre at the eye; the hands placed in it where they reach the handles plus a 10 cm offset.
            const V3 centre{0.0f, 1.2f, 0.0f};
            const auto roomOf = [&](V3 world) {  // (the world point back into the room, the body as it is)
                const V3 d = Turn(-b.yaw, world - EyeAt(b, sc.g));
                return centre + V3{-d.x, d.y, -d.z};
            };
            V3 room[2] = {roomOf(HandsAt(sc, 0, yaw0, pitch0, Turn(b.yaw, {0.0f, -0.1f, -0.1f}))),
                          roomOf(HandsAt(sc, 1, yaw0, pitch0, Turn(b.yaw, {0.0f, -0.1f, -0.1f})))};
            Holds h;
            HandsNow n;
            for (int i = 0; i < 2; ++i) {
                n.at[i] = RoomToWorld(b, sc.g, room[i], centre);
                n.tracked[i] = true;
                n.squeezed[i] = pair == 1 || i == 1;  // (one hand, then both)
            }
            HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, b.yaw);
            const V3 takenWorld[2] = {n.at[0], n.at[1]};
            const Hold taken[2] = {h.hold[0], h.hold[1]};
            for (int f = 0; f < 90; ++f) {
                b.yaw += 1.0f * kDeg;
                for (int i = 0; i < 2; ++i)
                    n.at[i] = RoomToWorld(b, sc.g, room[i], centre);
                HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, b.yaw);
            }
            float yaw = yaw0, pitch = pitch0;
            for (int f = 0; f < 4; ++f)
                Solve(sc.g, sc.ring, h, n.at, yaw, pitch);
            off[pair] = std::fabs(Deg(Wrap(yaw - (yaw0 + 90.0f * kDeg))));
            if (pair == 1) {
                // The offsets in the world frame: wanted = hand - (the hand at the take - the handle at the take).
                Holds world;
                for (int i = 0; i < 2; ++i) {
                    world.hold[i] = taken[i];
                    world.hold[i].offset = takenWorld[i] - HandleAt(sc.g, sc.ring, taken[i].handle, yaw0, pitch0);
                }
                float wy = yaw0, wp = pitch0;
                for (int f = 0; f < 4; ++f)
                    Solve(sc.g, sc.ring, world, n.at, wy, wp);
                broken = std::fabs(Deg(Wrap(wy - (yaw0 + 90.0f * kDeg))));
            }
        }
        Report("h10", "the stick's orbit of 90 degrees with the hands still: the gun's target turns 90 with the body, one hand and two (offsets turned with it)",
               off[0] < 0.05f && off[1] < 0.05f, "off by %.4f (one hand) and %.4f (two) degrees", off[0], off[1]);
        Report("h11", "the design's first take (offsets kept in the world frame), shown failing: the same orbit leaves the truck's gun off", broken > 5.0f,
               "%.1f degrees off (the review: about 25)", broken);
    }
    {
        // A seated torso's turn ("hands and all"), the hands about the player's spine 12 cm behind the eye and 10 cm under it, the turret following the
        // target, on both guns with both hands and each alone: the gun's turn for the torso's and the hands' distance from the handles after their
        // offsets (step 2's let-go). The second review's fifth finding: not the Humvee's alone; on the truck too the handles' circle (about the post) and
        // the hands' (about the spine) are not one. Said for R10's turn-centre row (kRowTurnCentre, both guns), which step 2's hands wait on; the senses
        // checked: the Humvee's gun turns with the torso, the truck's against it (its handles go the torso's way, its barrel the other: the owner's call 1).
        std::string said;
        bool senses = true, finite = true;
        for (int which = 0; which < 2; ++which)
            for (int held = 0; held < 3; ++held) {  // (both, the left alone, the right alone)
                Scene sc;
                sc.g = TestGeometry(which);
                const float yaw0 = sc.body, pitch0 = 0.0f;
                const V3 eye = sc.ring + Turn(sc.body, sc.g.eye), spine = eye + Turn(sc.body, {0.0f, -0.1f, -0.12f});
                char line[200];
                std::snprintf(line, sizeof(line), "%s%s %s:", said.empty() ? "" : "; ", which == 0 ? "truck" : "Humvee",
                              held == 0 ? "both" : held == 1 ? "left" : "right");
                said += line;
                for (int side : {-1, 1})
                    for (int most : {20, 45}) {
                        Holds h;
                        HandsNow n;
                        n.at[0] = HandsAt(sc, 0, yaw0, pitch0, Turn(sc.body, {0.03f, -0.08f, -0.12f}));
                        n.at[1] = HandsAt(sc, 1, yaw0, pitch0, Turn(sc.body, {-0.03f, -0.08f, -0.12f}));
                        n.tracked[0] = n.tracked[1] = true;
                        n.squeezed[0] = held != 2, n.squeezed[1] = held != 1;
                        HoldStep(h, n, sc.g, sc.ring, yaw0, pitch0, sc.body);
                        const V3 start[2] = {n.at[0], n.at[1]};
                        float yaw = yaw0, pitch = pitch0, apart = 0.0f;
                        for (int deg = 1; deg <= most; ++deg) {
                            for (int i = 0; i < 2; ++i)
                                n.at[i] = spine + Turn(side * deg * kDeg, start[i] - spine);
                            HoldStep(h, n, sc.g, sc.ring, yaw, pitch, sc.body);
                            Solve(sc.g, sc.ring, h, n.at, yaw, pitch);
                            for (int i = 0; i < 2; ++i)
                                if (h.hold[i].on)
                                    apart = std::fmax(apart, Apart(h.hold[i], n.at[i], h.heading, sc.g, sc.ring, yaw, pitch));
                        }
                        const float gun = Deg(Wrap(yaw - yaw0)) * static_cast<float>(side);  // (positive: the gun turned the torso's way)
                        finite = finite && std::isfinite(gun) && std::isfinite(apart);
                        if (held == 0)
                            senses = senses && (which == 1 ? gun > 0.0f : gun < 0.0f);
                        std::snprintf(line, sizeof(line), " %+d->%+.0f (%.0f cm)", side * most, gun, apart * 100.0f);
                        said += line;
                    }
            }
        Report("h12", "a seated torso's turn (20 and 45 each way), both guns, both hands and each alone: the gun's turn and the hands' distance said for R10's turn centre",
               senses && finite, "the torso -> the gun its way (the hands from the handles): %s", said.c_str());
    }
    {
        // A hand joining and leaving (the frame changing from the body's to the hands' line and back): the gun's target never jumps.
        Scene sc;
        sc.g = TestGeometry(0);
        Holds h;
        HandsNow n;
        n.at[0] = HandsAt(sc, 0, 0.25f, 0.1f, Turn(0.25f, {0.02f, -0.1f, -0.2f}));
        n.at[1] = HandsAt(sc, 1, 0.25f, 0.1f, Turn(0.25f, {-0.05f, -0.12f, -0.15f}));
        n.tracked[0] = n.tracked[1] = true;
        n.squeezed[1] = true;
        HoldStep(h, n, sc.g, sc.ring, 0.25f, 0.1f, sc.body);
        float yaw = 0.25f, pitch = 0.1f, most = 0.0f;
        for (int f = 0; f < 4; ++f)
            Solve(sc.g, sc.ring, h, n.at, yaw, pitch);
        const auto step = [&](bool left) {
            n.squeezed[0] = left;
            HoldStep(h, n, sc.g, sc.ring, yaw, pitch, sc.body);
            float y = yaw, p = pitch;
            for (int f = 0; f < 4; ++f)
                Solve(sc.g, sc.ring, h, n.at, y, p);
            most = std::fmax(most, std::fabs(Deg(Wrap(y - yaw))) + std::fabs(Deg(p - pitch)));
            yaw = y, pitch = p;
        };
        step(true);
        step(true);
        step(false);
        step(true);
        Report("h13", "a hand taking hold and letting go (the frame changing between the body's and the hands' line): the gun's target never jumps",
               most < 0.01f && h.pair, "%.4f degrees at most", most);
    }
    {
        // Step 2's rules: a take only within reach by a fresh squeeze; a let-go past 25 cm (after the offset).
        Scene sc;
        sc.g = TestGeometry(0);
        HoldRules two;
        two.reach = kReach, two.letGo = kLetGo;
        Holds h;
        HandsNow n;
        n.at[0] = HandsAt(sc, 0, 0.0f, 0.0f, {0.0f, -0.3f, 0.0f});  // 30 cm under: out of reach
        n.tracked[0] = true, n.squeezed[0] = true;
        const HoldEvents e1 = HoldStep(h, n, sc.g, sc.ring, 0.0f, 0.0f, sc.body, two);
        n.at[0] = HandsAt(sc, 0, 0.0f, 0.0f, {0.0f, -0.05f, 0.0f});  // in reach, still squeezed: not fresh
        const HoldEvents e2 = HoldStep(h, n, sc.g, sc.ring, 0.0f, 0.0f, sc.body, two);
        n.squeezed[0] = false;
        HoldStep(h, n, sc.g, sc.ring, 0.0f, 0.0f, sc.body, two);
        n.squeezed[0] = true;
        const HoldEvents e3 = HoldStep(h, n, sc.g, sc.ring, 0.0f, 0.0f, sc.body, two);
        n.at[0] = n.at[0] + V3{0.0f, -0.3f, 0.0f};
        const HoldEvents e4 = HoldStep(h, n, sc.g, sc.ring, 0.0f, 0.0f, sc.body, two);
        Report("h14", "step 2's rules: a fresh squeeze within 12 cm takes; 30 cm from it lets go", !e1.took[0] && !e2.took[0] && e3.took[0] && e4.letGo[0],
               "out of reach %d, not fresh %d, fresh in reach %d, let go %d", e1.took[0], e2.took[0], e3.took[0], e4.letGo[0]);
    }
    {
        // The second review's tenth finding: both hands holding, the right lost (not tracked) with its place its last one, 30 cm off, or (0, 0, 0): the
        // left's target the same each way (the frame changed from the last frame's heading, never the lost hand's place). Before: 7.6 and 10.3 degrees.
        float most = 0.0f;
        for (int which = 0; which < 2; ++which) {
            const auto lost = [&](V3 place) {
                Scene sc;
                sc.g = TestGeometry(which);
                Holds h;
                HandsNow n;
                n.at[0] = HandsAt(sc, 0, 0.3f, 0.05f, Turn(0.3f, {0.03f, -0.1f, -0.15f}));
                n.at[1] = HandsAt(sc, 1, 0.3f, 0.05f, Turn(0.3f, {-0.04f, -0.1f, -0.12f}));
                n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
                HoldStep(h, n, sc.g, sc.ring, 0.3f, 0.05f, sc.body);
                n.at[0] = n.at[0] + V3{0.02f, 0.01f, 0.0f};  // (the left moves on a little)
                HoldStep(h, n, sc.g, sc.ring, 0.3f, 0.05f, sc.body);
                n.tracked[1] = false;
                n.at[1] = place.x == 1e9f ? n.at[1] : place;
                HoldStep(h, n, sc.g, sc.ring, 0.3f, 0.05f, sc.body);
                float yaw = 0.3f, pitch = 0.05f;
                for (int f = 0; f < 4; ++f)
                    Solve(sc.g, sc.ring, h, n.at, yaw, pitch);
                return Answer{yaw, pitch};
            };
            Scene sc;
            sc.g = TestGeometry(which);
            const V3 last = HandsAt(sc, 1, 0.3f, 0.05f, Turn(0.3f, {-0.04f, -0.1f, -0.12f}));
            const Answer base = lost({1e9f, 0.0f, 0.0f}), off = lost(last + V3{0.3f, 0.0f, 0.0f}), zero = lost({0.0f, 0.0f, 0.0f});
            for (const Answer& a : {off, zero})
                most = std::fmax(most, std::fabs(Deg(Wrap(a.yaw - base.yaw))) + std::fabs(Deg(a.pitch - base.pitch)));
        }
        Report("h15", "a holding hand lost, its place 30 cm off or (0, 0, 0): the other hand's target moves nothing (the last frame's heading kept)", most < 1e-3f,
               "%.5f degrees at most (before: 7.6 and 10.3)", most);
    }
}

// ------------------------------------------------------------------ o: the orbit ------------------------------------------------------------------

void Orbit() {
    {
        const Geometry truck = TestGeometry(0), humvee = TestGeometry(1);
        const float dt = 1.0f / 72.0f, foot = 266.0f * kDeg * dt;  // the on-foot turn at full stick, a frame
        const float t = OrbitTurn(foot, dt, truck), hv = OrbitTurn(foot, dt, humvee);
        const float tr = std::sqrt(truck.eye.x * truck.eye.x + truck.eye.z * truck.eye.z), hr = std::sqrt(humvee.eye.x * humvee.eye.x + humvee.eye.z * humvee.eye.z);
        const float truckSpeed = t / dt * tr, humveeSpeed = hv / dt * hr;
        Report("o1", "the stick's orbit: the eye at most 0.75 m/s on its circle, the truck's 0.63 m arm and the Humvee's 0.18 m alike, never past the on-foot turn",
               truckSpeed <= kOrbitEyeSpeed + 1e-4f && humveeSpeed <= kOrbitEyeSpeed + 1e-4f && hv <= foot + 1e-6f && hv > t && t > 0.0f,
               "the truck %.0f degrees a second (eye %.2f m/s; on foot it'd be %.2f), the Humvee %.0f (eye %.2f m/s)", Deg(t / dt), truckSpeed,
               266.0f * kDeg * tr, Deg(hv / dt), humveeSpeed);
    }
    {
        PushRules off;
        PushRules on;
        on.on = true;
        const float dt = 1.0f / 72.0f;
        const float none = PushTurn(80.0f * kDeg, 0.0f, dt, off), inside = PushTurn(40.0f * kDeg, 0.0f, dt, on), past = PushTurn(80.0f * kDeg, 0.0f, dt, on),
                    left = PushTurn(-120.0f * kDeg, 0.0f, dt, on);
        Report("o2", "mountpush: off by default; on, the body turns past 50 degrees toward the gun, at most 60 a second",
               none == 0.0f && inside == 0.0f && past > 0.0f && Deg(past / dt) <= 60.0f + 1e-3f && left < 0.0f && Deg(-left / dt) <= 60.0f + 1e-3f,
               "off %.1f, at 40 %.1f, at 80 %.1f, at -120 %.1f degrees a second", Deg(none / dt), Deg(inside / dt), Deg(past / dt), Deg(left / dt));
    }
}

// ------------------------------------------------------------------ m: the smoothing ------------------------------------------------------------------

void Smoothing() {
    // A 1 cm wobble at a 0.3 m lever (about 2 degrees) at 6 Hz on a still target; a sweep of 90 degrees a second.
    Smooth f;
    const float dt = 1.0f / 72.0f;
    float most = 0.0f;
    for (int k = 0; k < 720; ++k) {
        const float x = 2.0f * kDeg * std::sin(2.0f * kPi * 6.0f * k * dt);
        const float y = SmoothStep(f, x, dt, true);
        if (k > 144)
            most = std::fmax(most, std::fabs(y));
    }
    Smooth g;
    float lag = 0.0f;
    for (int k = 0; k < 216; ++k) {
        const float x = Wrap(90.0f * kDeg * k * dt);
        const float y = SmoothStep(g, x, dt, true);
        if (k > 108)
            lag = std::fmax(lag, std::fabs(Wrap(x - y)));
    }
    Report("m1", "the target's smoothing: a hand's 2-degree wobble at 6 Hz held to a fraction; a 90-degree-a-second sweep followed closely",
           Deg(most) < 0.6f && Deg(lag) < 3.0f, "the wobble %.2f degrees, the sweep's lag %.2f degrees", Deg(most), Deg(lag));
}

// ------------------------------------------------------------------ t: the steering against a simulated turret ------------------------------------------------------------------

// The seat's pad curve as the dump has it (PadInputCurve_OpenGunner_Roll/_Pitch): a dead zone to 0.15, then 0.03 at 0.25, 0.066 at 0.75, 0.125 at
// 0.875, 0.2 from 0.95; after the game's own pad dead zone (the owner's profile: 0.30), applied first and taken out of the range.
float SeatCurve(float stick, float gameDeadZone) {
    float s = std::fabs(stick);
    s = s <= gameDeadZone ? 0.0f : (s - gameDeadZone) / (1.0f - gameDeadZone);
    const float xs[] = {0.15f, 0.25f, 0.75f, 0.875f, 0.95f, 1.0f}, ys[] = {0.0f, 0.03f, 0.066f, 0.125f, 0.2f, 0.2f};
    float out = 0.0f;
    if (s > xs[0]) {
        out = ys[5];
        for (int i = 1; i < 6; ++i)
            if (s <= xs[i]) {
                out = ys[i - 1] + (ys[i] - ys[i - 1]) * (s - xs[i - 1]) / (xs[i] - xs[i - 1]);
                break;
            }
    }
    return std::copysign(out, stick);
}

struct Turret {
    // The truth.
    float most = 300.0f;   // degrees a second at the game's whole input (the pad's curve gives at most 0.2 of it)
    float per = 0.2f;      // each tick the rate moves this part of the way to what the input asks (the momentum)
    int delayTicks = 1;
    float threshold = 0.0f;  // degrees a second: a rate under this with the input asking under it stops dead
    float sign = 1.0f;
    bool limited = false;
    float lo = -20.0f, hi = 20.0f;
    bool pad = false;          // the pad's right stick; else the mouse
    float gameDeadZone = 0.3f; // the pad's
    float countsFull = 40.0f;  // the mouse: counts in a tick for the whole input
    bool interp = false;       // the camera between the last two ticks (one behind), else at the last tick
    bool deaf = false;         // the game not reading the input
    // State.
    float angle = 0.0f, rate = 0.0f, prev = 0.0f;
    double nextTick = 0.0, lastTick = 0.0;
    float stick = 0.0f;
    int counts = 0;
    std::deque<float> queue;

    float LagSeconds() const { return -kTick / std::log(1.0f - per); }
    void Frame(double now, float stickNow, int countsNow) {
        stick = stickNow;
        counts += countsNow;
        while (nextTick <= now) {
            float in = pad ? SeatCurve(stick, gameDeadZone) : std::fmax(-1.0f, std::fmin(1.0f, counts / countsFull));
            counts = 0;
            if (deaf)
                in = 0.0f;
            queue.push_back(in);
            float act = 0.0f;
            if (static_cast<int>(queue.size()) > delayTicks) {
                act = queue.front();
                queue.pop_front();
            }
            const float wanted = sign * act * most;
            rate += (wanted - rate) * per;
            if (std::fabs(rate) < threshold && std::fabs(wanted) < threshold)
                rate = 0.0f;
            prev = angle;
            angle += rate * kTick;
            if (limited) {
                if (angle > hi)
                    angle = hi, rate = std::fmin(rate, 0.0f);
                if (angle < lo)
                    angle = lo, rate = std::fmax(rate, 0.0f);
            }
            lastTick = nextTick;
            nextTick += kTick;
        }
    }
    float Camera(double now) const {
        if (!interp)
            return angle;
        const float k = static_cast<float>(std::fmin(1.0, std::fmax(0.0, (now - lastTick) / kTick)));
        return prev + (angle - prev) * k;
    }
};

// The rows a turret gives (as R5 would measure them): its rate at the pad's sticks, the mouse's degrees a count, its lag, its delay (to the first turn
// the camera shows), the least input that moves it.
struct Way {
    AxisRows rows;
    PadTable table;
    float degreesPerCount = 0.0f, countsPerSecond = 0.0f;
};
Way WayOf(const Turret& t, float scaleMost = 1.0f, float scaleLag = 1.0f) {
    Way w;
    if (t.pad) {
        // (R5 at the dead zone's edge and the curve's knees, through the game's own dead zone)
        const float knees[6] = {0.15f, 0.25f, 0.75f, 0.875f, 0.95f, 1.0f};
        w.table.n = 6;
        for (int i = 0; i < 6; ++i) {
            const float stick = t.gameDeadZone + knees[i] * (1.0f - t.gameDeadZone);
            w.table.stick[i] = stick, w.table.rate[i] = SeatCurve(stick, t.gameDeadZone) * t.most * scaleMost;
        }
        w.rows.most = PadMost(w.table);
    } else {
        w.degreesPerCount = t.most * kTick / t.countsFull * scaleMost;
        w.countsPerSecond = t.countsFull / kTick;
        w.rows.most = w.degreesPerCount * w.countsPerSecond;
    }
    w.rows.lag = t.LagSeconds() * scaleLag;
    // (as R5 measures it, from an input to the camera's first turn: the game's delay, the camera's place in the tick, and for the pad the wait for the
    // tick that reads the stick, a tick at most)
    w.rows.delay = (t.delayTicks + (t.interp ? 1.0f : 0.5f) + (t.pad ? 1.0f : 0.0f)) * kTick;
    w.rows.least = t.threshold > 0.0f ? std::fmin(1.0f, 1.2f * t.threshold / w.rows.most) : 0.0f;
    w.rows.sign = 1.0f;
    if (t.limited)  // (the pitch's row: the stops as measured)
        w.rows.lo = t.lo, w.rows.hi = t.hi;
    return w;
}

struct Run {
    float overshoot = 0.0f;  // past the target the way it was going (degrees)
    float settle = -1.0f;    // seconds to within 0.25 degrees for good (-1 never)
    float finalError = 0.0f;
    int reversals = 0;       // the gun's own reversals once within 2 degrees (its motion turned back by 0.1 degree or more)
    float mostAsk = 0.0f;    // the largest stick or counts a frame sent
    float mostRate = 0.0f;   // the turret's fastest
    SteerStop stop = SteerStop::kNone;
    float sentWhenNot = 0.0f;  // anything sent while not allowed
    float excursion = 0.0f;    // the furthest the angle went from its start
};

// One axis stepped from 0 to `target` (or along target(t)), steered by the law at fps for `seconds`.
template <class Target, class Allowed>
Run Steer(Turret t, const Way& w, Target target, Allowed allowed, float seconds, float fps, bool wrap, const SteerRules& rules = SteerRules{}) {
    Run r;
    AxisState s;
    MouseCarry carry;
    const float dt = 1.0f / fps;
    const float goal = target(1e9);
    const float from = t.angle;
    bool within = false;
    float lastSign = 0.0f, turnAt = t.angle;
    double settledAt = -1.0;
    for (int f = 0; f < static_cast<int>(seconds * fps); ++f) {
        const double now = f * dt;
        const float cam = t.Camera(now);
        const bool ok = allowed(now);
        const AxisOut o = SteerAxis(s, w.rows, target(now), cam, now, wrap, ok, rules);
        float stick = 0.0f;
        int counts = 0;
        if (t.pad) {
            stick = PadStick(w.table, o.ask);
        } else {
            counts = MouseCounts(carry, o.ask, dt, w.degreesPerCount, static_cast<int>(w.countsPerSecond * dt));
        }
        if (!ok && (stick != 0.0f || counts != 0))
            r.sentWhenNot += std::fabs(stick) + std::abs(counts);
        r.mostAsk = std::fmax(r.mostAsk, t.pad ? std::fabs(stick) : static_cast<float>(std::abs(counts)));
        t.Frame(now + dt, stick, counts);
        r.mostRate = std::fmax(r.mostRate, std::fabs(t.rate));
        const float err = goal - t.angle;
        const float dir = goal - from > 0.0f ? 1.0f : -1.0f;
        r.overshoot = std::fmax(r.overshoot, -err * dir);
        r.excursion = std::fmax(r.excursion, std::fabs(t.angle - from));
        if (std::fabs(err) < 2.0f)
            within = true;
        // (the gun's motion's sign, with 0.1 degree of hysteresis from where it last turned)
        const float moved = t.angle - turnAt;
        if (std::fabs(moved) >= 0.1f) {
            const float sign = moved > 0.0f ? 1.0f : -1.0f;
            if (within && lastSign != 0.0f && sign != lastSign)
                ++r.reversals;
            lastSign = sign;
            turnAt = t.angle;
        } else if (lastSign * moved > 0.0f) {
            turnAt = t.angle;  // (still going its way)
        }
        if (std::fabs(err) < 0.25f) {
            if (settledAt < 0.0)
                settledAt = now + dt;
        } else {
            settledAt = -1.0;
        }
        r.finalError = err;
        r.stop = s.stop;
    }
    r.settle = static_cast<float>(settledAt);
    return r;
}

auto Always() {
    return [](double) { return true; };
}
auto StepTo(float goal) {
    return [goal](double) { return goal; };
}

void Steering() {
    // t1: steps against a grid of turrets (the momentum from 0.1 to 0.6 a tick, a delay of 1 or 2 ticks, the camera at the tick or between, both inputs,
    // the pad's and the mouse's own most), the rows right.
    {
        int runs = 0, bad = 0;
        float worstOver = 0.0f, worstSettle = 0.0f;
        char worstCase[160] = "";
        for (int pad = 0; pad < 2; ++pad)
            for (float per : {0.1f, 0.2f, 0.32f, 0.6f})
                for (int delay : {1, 2})
                    for (int interp = 0; interp < 2; ++interp)
                        for (float step : {3.0f, 15.0f, 60.0f, -120.0f}) {
                            Turret t;
                            t.pad = pad != 0, t.per = per, t.delayTicks = delay, t.interp = interp != 0;
                            t.most = pad ? 300.0f : 150.0f;
                            const Way w = WayOf(t);
                            const Run r = Steer(t, w, StepTo(step), Always(), 6.0f, 72.0f, true);
                            ++runs;
                            const float allowed = std::fabs(step) / w.rows.most + w.rows.lag * 8.0f + w.rows.delay + 1.5f;
                            const bool good = r.overshoot < 0.3f && r.settle >= 0.0f && r.settle < allowed && r.reversals <= 2 && r.stop == SteerStop::kNone;
                            if (!good) {
                                ++bad;
                                if (bad <= 8)
                                    std::printf("     t1 bad: %s per %.2f delay %d %s step %.0f: over %.2f settle %.2f of %.2f, reversals %d, stop %d, final %.2f\n",
                                                pad ? "pad" : "mouse", per, delay, interp ? "between" : "at tick", step, r.overshoot, r.settle, allowed, r.reversals,
                                                static_cast<int>(r.stop), r.finalError);
                            }
                            if (r.overshoot > worstOver || !good) {
                                worstOver = std::fmax(worstOver, r.overshoot);
                                std::snprintf(worstCase, sizeof(worstCase), "%s per %.2f delay %d %s step %.0f: over %.2f settle %.2f/%.2f rev %d stop %d",
                                              pad ? "pad" : "mouse", per, delay, interp ? "between" : "at tick", step, r.overshoot, r.settle, allowed, r.reversals,
                                              static_cast<int>(r.stop));
                            }
                            if (r.settle > 0.0f)
                                worstSettle = std::fmax(worstSettle, r.settle / allowed);
                        }
        Report("t1", "steps of 3 to 120 degrees against 64 turrets, the rows right: each settles within 0.25 degrees, no overshoot past 0.3, no hunt",
               bad == 0, "%d of %d bad; worst overshoot %.3f degrees; settle at most %.0f%% of its allowance; worst: %s", bad, runs, worstOver,
               worstSettle * 100.0f, worstCase);
    }
    // t2: the rows off (the strength half or twice, the lag half or twice).
    {
        int runs = 0, bad = 0;
        float worstOver = 0.0f;
        char worstCase[160] = "";
        for (float sm : {0.5f, 2.0f})
            for (float sl : {0.5f, 2.0f})
                for (int pad = 0; pad < 2; ++pad)
                    for (float per : {0.15f, 0.32f})
                        for (float step : {10.0f, -45.0f}) {
                            Turret t;
                            t.pad = pad != 0, t.per = per, t.delayTicks = 1;
                            t.most = pad ? 300.0f : 150.0f;
                            const Way w = WayOf(t, sm, sl);
                            const Run r = Steer(t, w, StepTo(step), Always(), 9.0f, 72.0f, true);
                            ++runs;
                            const bool good = r.overshoot < 5.0f && std::fabs(r.finalError) < 0.5f && r.stop == SteerStop::kNone && r.reversals <= 3;
                            bad += good ? 0 : 1;
                            if (!good && bad <= 8)
                                std::printf("     t2 bad: strength x%.1f lag x%.1f %s per %.2f step %.0f: over %.2f settle %.2f, reversals %d, stop %d, final %.2f\n", sm, sl,
                                            pad ? "pad" : "mouse", per, step, r.overshoot, r.settle, r.reversals, static_cast<int>(r.stop), r.finalError);
                            if (r.overshoot >= worstOver || !good) {
                                worstOver = std::fmax(worstOver, r.overshoot);
                                std::snprintf(worstCase, sizeof(worstCase), "strength x%.1f lag x%.1f %s per %.2f step %.0f: over %.2f settle %.2f stop %d", sm, sl,
                                              pad ? "pad" : "mouse", per, step, r.overshoot, r.settle, static_cast<int>(r.stop));
                            }
                        }
        Report("t2", "the rows off by half or twice (its strength, its lag) before any learning: converging, no hunt, no false stop, overshoot under 5 degrees", bad == 0,
               "%d of %d bad; worst overshoot %.2f; worst: %s", bad, runs, worstOver, worstCase);
    }
    // t3: saturation: a 170-degree step: the input at its most (the pad's whole stick, the mouse's most counts), the turret at its most rate, settling.
    {
        bool ok = true;
        char said[200] = "";
        for (int pad = 0; pad < 2; ++pad) {
            Turret t;
            t.pad = pad != 0;
            t.most = pad ? 300.0f : 150.0f;
            const Way w = WayOf(t);
            const Run r = Steer(t, w, StepTo(170.0f), Always(), 8.0f, 72.0f, true);
            const float mostInput = pad ? 1.0f : static_cast<float>(static_cast<int>(w.countsPerSecond / 72.0f));
            // (the mouse's counts come to the game's ticks two or three frames at a time, cut at the tick's most: 85% of the most rate there)
            ok = ok && r.mostAsk <= mostInput + 1e-4f && r.mostAsk >= mostInput - 1e-4f && r.mostRate > (pad ? 0.95f : 0.85f) * w.rows.most &&
                 r.overshoot < 0.3f && r.settle > 0.0f;
            char line[100];
            std::snprintf(line, sizeof(line), "%s%s: input at most %.2f of %.2f, rate %.0f of %.0f, over %.2f", pad ? "; " : "", pad ? "pad" : "mouse", r.mostAsk,
                          mostInput, r.mostRate, w.rows.most, r.overshoot);
            std::strcat(said, line);
        }
        Report("t3", "saturation: a 170-degree step asks the input's most, turns at the turret's most, and still stops on the target", ok, "%s", said);
    }
    // t4: a sweep: the target at 30 degrees a second, then stopping: the lag while it sweeps, the overshoot after.
    {
        bool ok = true;
        char said[200] = "";
        for (int pad = 0; pad < 2; ++pad) {
            Turret t;
            t.pad = pad != 0;
            t.most = pad ? 300.0f : 150.0f;
            const Way w = WayOf(t);
            AxisState s;
            MouseCarry carry;
            float lagMost = 0.0f, over = 0.0f;
            const float dt = 1.0f / 72.0f;
            for (int f = 0; f < 72 * 6; ++f) {
                const double now = f * dt;
                // 30 degrees a second, eased to a stop over its last quarter second as a hand stops (the sweep's end at 3 s, at 86.25 degrees)
                const double e = now < 2.75 ? 0.0 : std::fmin(1.0, (now - 2.75) / 0.25);
                const float goal = now < 2.75 ? 30.0f * static_cast<float>(now) : 82.5f + 30.0f * 0.25f * static_cast<float>(e - e * e / 2.0);
                const AxisOut o = SteerAxis(s, w.rows, goal, t.Camera(now), now, true, true);
                const float stick = t.pad ? PadStick(w.table, o.ask) : 0.0f;
                const int counts = t.pad ? 0 : MouseCounts(carry, o.ask, dt, w.degreesPerCount, static_cast<int>(w.countsPerSecond * dt));
                t.Frame(now + dt, stick, counts);
                if (std::getenv("MOUNTGUN_DEBUG") && f % 18 == 0)
                    std::printf("     t4 %s %.2f goal %.2f angle %.2f model %.1f rate %.1f target %.1f asked %.1f\n", pad ? "pad" : "mouse", now, goal, t.angle, s.model,
                                s.rate, s.targetRate, o.rate);
                if (now > 1.0 && now < 2.75)
                    lagMost = std::fmax(lagMost, std::fabs(goal - t.angle));
                if (now >= 3.0)
                    over = std::fmax(over, t.angle - 86.25f);
            }
            ok = ok && lagMost < 1.5f && over < 1.0f;
            char line[100];
            std::snprintf(line, sizeof(line), "%s%s: lag %.2f, over %.2f", pad ? "; " : "", pad ? "pad" : "mouse", lagMost, over);
            std::strcat(said, line);
        }
        Report("t4", "a sweep at 30 degrees a second followed with no standing lag (within 1.5 degrees: the game's tick alone turns it 1), stopping as a hand stops (a quarter second) within 1 degree", ok,
               "%s", said);
    }
    {
        // The worst case: the target stopping dead from 30 degrees a second (no hand stops so): its overshoot kept small.
        Turret t;
        t.most = 150.0f;
        const Way w = WayOf(t);
        AxisState s;
        MouseCarry carry;
        float over = 0.0f;
        const float dt = 1.0f / 72.0f;
        for (int f = 0; f < 72 * 6; ++f) {
            const double now = f * dt;
            const float goal = now < 3.0 ? 30.0f * static_cast<float>(now) : 90.0f;
            const AxisOut o = SteerAxis(s, w.rows, goal, t.Camera(now), now, true, true);
            t.Frame(now + dt, 0.0f, MouseCounts(carry, o.ask, dt, w.degreesPerCount, static_cast<int>(w.countsPerSecond * dt)));
            if (now >= 3.0)
                over = std::fmax(over, t.angle - 90.0f);
        }
        Report("t4b", "the target stopping dead from 30 degrees a second (no hand stops so): its overshoot held under 2 degrees", over < 2.0f, "%.2f degrees", over);
    }
    // t5: dead zones and a momentum threshold: small steps settle within the least's own coast, no hunt.
    {
        bool ok = true;
        char said[200] = "";
        for (int pad = 0; pad < 2; ++pad) {
            Turret t;
            t.pad = pad != 0;
            t.most = pad ? 300.0f : 150.0f;
            t.threshold = 4.0f;  // degrees a second
            const Way w = WayOf(t);
            const float coast = w.rows.least * w.rows.most * (w.rows.lag + w.rows.delay);
            float worst = 0.0f;
            int revMost = 0;
            for (float step : {0.5f, 1.0f, 2.0f, -3.0f, 8.0f}) {
                const Run r = Steer(t, w, StepTo(step), Always(), 5.0f, 72.0f, true);
                worst = std::fmax(worst, std::fabs(r.finalError));
                revMost = std::max(revMost, r.reversals);
            }
            ok = ok && worst <= std::fmax(coast, 0.25f) + 0.05f && revMost <= 2;
            char line[120];
            std::snprintf(line, sizeof(line), "%s%s: standing error %.2f (the least's coast %.2f), reversals %d", pad ? "; " : "", pad ? "pad" : "mouse", worst,
                          coast, revMost);
            std::strcat(said, line);
        }
        Report("t5", "the dead zones and a momentum threshold: small steps settle within the least input's own coast, never hunting", ok, "%s", said);
    }
    // t6: nothing sent when it mustn't be (no hand, the climb-in, a stale camera, the game behind): the input at rest that frame, nothing left standing;
    // the turret coasts to a stop.
    {
        bool ok = true;
        float sentNot = 0.0f, drift = 0.0f;
        for (int pad = 0; pad < 2; ++pad) {
            Turret t;
            t.pad = pad != 0;
            t.most = pad ? 300.0f : 150.0f;
            const Way w = WayOf(t);
            const auto allowed = [](double now) { return now < 0.6 || (now > 2.0 && now < 2.05) || now > 4.0; };
            const Run r = Steer(t, w, StepTo(100.0f), allowed, 3.9f, 72.0f, true);
            sentNot += r.sentWhenNot;
            drift = std::fmax(drift, r.mostRate);
            ok = ok && r.sentWhenNot == 0.0f;
        }
        Report("t6", "nothing sent the frame it mustn't be (no hand on a handle, the climb-in, a stale camera, the game behind): no input left standing", ok,
               "sent while not allowed: %.2f", sentNot);
    }
    // t7: a wrong sign (the game's vehicle invert): the law stops itself before the gun reaches its stop; without the guards it runs into it.
    {
        Turret t;
        t.sign = -1.0f;
        t.limited = true, t.lo = -20.0f, t.hi = 20.0f;
        t.most = 150.0f;
        const Way w = WayOf(t);
        const Run guarded = Steer(t, w, StepTo(15.0f), Always(), 4.0f, 72.0f, false);
        SteerRules none;
        none.guards = false;
        const Run unguarded = Steer(t, w, StepTo(15.0f), Always(), 4.0f, 72.0f, false, none);
        // (and after the stop nothing more: the gun rests where the turret's momentum leaves it, never held at its stop)
        Turret t2 = t;
        AxisState s2;
        MouseCarry c2;
        double stoppedAt = -1.0;
        float pushedAfter = 0.0f;
        const float dt = 1.0f / 72.0f;
        for (int f = 0; f < 72 * 3; ++f) {
            const double now = f * dt;
            const AxisOut o = SteerAxis(s2, w.rows, 15.0f, t2.Camera(now), now, false, true);
            const int counts = MouseCounts(c2, o.ask, dt, w.degreesPerCount, static_cast<int>(w.countsPerSecond * dt));
            if (stoppedAt >= 0.0)
                pushedAfter += std::abs(counts);
            t2.Frame(now + dt, 0.0f, counts);
            if (s2.stop != SteerStop::kNone && stoppedAt < 0.0)
                stoppedAt = now;
        }
        Report("t7", "a wrong sign (the game's vehicle invert): the law stops itself within a few ticks, said, and pushes nothing after",
               s2.stop == SteerStop::kWrongWay && stoppedAt > 0.0 && stoppedAt < 0.35 && pushedAfter == 0.0f,
               "%s at %.2f s; it went %.1f degrees the wrong way (a turret of 150 a second); after: %.0f counts", SteerStopName(s2.stop), stoppedAt,
               guarded.excursion, pushedAfter);
        Report("t8", "the same without the guards, shown failing: the gun driven into its stop and held there", unguarded.excursion >= 19.9f,
               "%.1f degrees the wrong way (its stop at 20)", unguarded.excursion);
    }
    // t9: no answer (the game not reading the input): stopped within about a second, said.
    {
        Turret t;
        t.deaf = true;
        t.most = 150.0f;
        const Way w = WayOf(t);
        AxisState s;
        MouseCarry carry;
        double stoppedAt = -1.0;
        const float dt = 1.0f / 72.0f;
        for (int f = 0; f < 72 * 3; ++f) {
            const double now = f * dt;
            SteerAxis(s, w.rows, 30.0f, t.Camera(now), now, true, true);
            t.Frame(now + dt, 0.0f, MouseCounts(carry, 10.0f, dt, w.degreesPerCount, 100));
            if (s.stop != SteerStop::kNone && stoppedAt < 0.0)
                stoppedAt = now;
        }
        Report("t9", "no answer (the game not reading the input): stopped within about a second", s.stop == SteerStop::kNoAnswer && stoppedAt > 0.3 && stoppedAt < 1.6,
               "%s at %.2f s", SteerStopName(s.stop), stoppedAt);
    }
    // t10: the strength learned only in steady input: a turret 1.6 times the row's learns it within 10%; one 3 times it stops at twice (the bound); and the
    // design's first learner (the camera's turn over the last half second against what was sent, whatever the input did) shown wrong by the coast.
    {
        float learned[2] = {};
        for (int k = 0; k < 2; ++k) {
            Turret t;
            t.most = 150.0f * (k == 0 ? 1.6f : 3.0f);
            const Way w = WayOf(t, 1.0f / (k == 0 ? 1.6f : 3.0f));  // (the rows say 150)
            AxisState s;
            MouseCarry carry;
            const float dt = 1.0f / 72.0f;
            for (int f = 0; f < 72 * 8; ++f) {
                const double now = f * dt;
                const float goal = (k == 0 ? 60.0f : 100.0f) * static_cast<float>(now);  // (a steady sweep: the input steady, over the learning's floor)
                const AxisOut o = SteerAxis(s, w.rows, goal, t.Camera(now), now, true, true);
                t.Frame(now + dt, 0.0f, MouseCounts(carry, o.ask, dt, w.degreesPerCount, static_cast<int>(w.countsPerSecond * dt)));
                if (std::getenv("MOUNTGUN_DEBUG") && k == 1 && f % 9 == 0 && f < 72 * 2)
                    std::printf("     t10 trace %.3f goal %.1f angle %.1f model %.1f rate %.1f asked %.1f steady %.2f window %d\n", now, goal, t.angle, s.model, s.rate,
                                o.rate, s.steadySince, s.window);
            }
            learned[k] = s.gain;
            if (std::getenv("MOUNTGUN_DEBUG"))
                std::printf("     t10 %d: gain %.2f learned %d stop %d\n", k, s.gain, s.learned, static_cast<int>(s.stop));
        }
        // The first learner: start-stop moves, half a second windows, the turn against what was sent in it (the coast after a stop counted).
        float naive = 0.0f;
        {
            Turret t;
            t.most = 150.0f;
            t.per = 0.12f;
            const float dt = 1.0f / 72.0f;
            const Way w = WayOf(t);
            float sentSum = 0.0f, turnedFrom = 0.0f;
            double windowAt = 0.0;
            float ratioSum = 0.0f, ratioWorst = 0.0f;
            int windows = 0;
            MouseCarry carry;
            for (int f = 0; f < 72 * 6; ++f) {
                const double now = f * dt;
                const bool on = std::fmod(now, 0.5) < 0.2;  // (0.2 s pushes, 0.3 s coasting)
                const float rate = on ? 100.0f : 0.0f;
                const int counts = MouseCounts(carry, rate, dt, w.degreesPerCount, 1000);
                sentSum += counts * w.degreesPerCount;
                t.Frame(now + dt, 0.0f, counts);
                if (now - windowAt >= 0.45) {  // (windows a little off the pushes' rhythm, as a real one would be)
                    if (sentSum > 0.0f) {
                        const float ratio = (t.angle - turnedFrom) / sentSum;
                        ratioSum += ratio;
                        ratioWorst = std::fmax(ratioWorst, std::fabs(ratio - 1.0f));
                        ++windows;
                    }
                    sentSum = 0.0f, turnedFrom = t.angle, windowAt = now;
                }
            }
            naive = windows ? ratioWorst : 0.0f;
        }
        Report("t10", "the strength learned in steady input: a turret 1.6 times the row's learned within 10%, one 3 times held at twice",
               std::fabs(learned[0] - 1.6f) < 0.16f && std::fabs(learned[1] - 2.0f) < 0.05f, "learned %.2f (1.6) and %.2f (3, bound 2)", learned[0], learned[1]);
        Report("t11", "the design's first learner (the last half second's turn against what was sent, the coast counted), shown wrong window by window",
               naive > 0.2f, "its windows read the strength off by up to %.0f%%", naive * 100.0f);
    }
    // t12: the design's first gain (a third of what closes the gap in one tick, no stopping point), shown failing on a turret with momentum.
    {
        Turret t;
        t.per = 0.15f;
        t.delayTicks = 1;
        t.most = 150.0f;
        const Way w = WayOf(t);
        AxisState s;
        MouseCarry carry;
        const float dt = 1.0f / 72.0f;
        float over = 0.0f;
        for (int f = 0; f < 72 * 5; ++f) {
            const double now = f * dt;
            const float game = t.Camera(now);
            // u = K e with K a third of a tick's closure, cut to the most; the target's rate is 0 on a step.
            const float rate = std::fmax(-w.rows.most, std::fmin(w.rows.most, (20.0f - game) / (3.0f * kTick)));
            t.Frame(now + dt, 0.0f, MouseCounts(carry, rate, dt, w.degreesPerCount, static_cast<int>(w.countsPerSecond * dt)));
            over = std::fmax(over, t.angle - 20.0f);
        }
        (void)s;
        const Run law = Steer(t, w, StepTo(20.0f), Always(), 5.0f, 72.0f, false);
        Report("t12", "the design's first gain (a third of a tick's closure, no braking for the momentum), shown failing: it overshoots; the law doesn't",
               over > 1.0f && law.overshoot < 0.3f, "the first gain %.1f degrees over, the law %.2f", over, law.overshoot);
    }
    // t13: the frame rate: 90 and 120 frames a second alike.
    {
        bool ok = true;
        float worst = 0.0f;
        for (float fps : {90.0f, 120.0f, 45.0f}) {
            Turret t;
            t.most = 150.0f;
            const Way w = WayOf(t);
            const Run r = Steer(t, w, StepTo(40.0f), Always(), 5.0f, fps, true);
            ok = ok && r.overshoot < 0.3f && r.settle > 0.0f;
            worst = std::fmax(worst, r.overshoot);
        }
        Report("t13", "45, 90 and 120 frames a second alike", ok, "worst overshoot %.3f", worst);
    }
    // t14: the yaw across the circle's seam: a target at 179 from -179 goes the short way.
    {
        Turret t;
        t.most = 150.0f;
        t.angle = -179.0f;
        const Way w = WayOf(t);
        const Run r = Steer(t, w, [](double) { return 179.0f; }, Always(), 3.0f, 72.0f, true);
        Report("t14", "the yaw across the circle's seam goes the short way (2 degrees, not 358)", r.excursion < 3.0f && r.mostRate < 100.0f,
               "it went %.1f degrees", r.excursion);
    }
    // t15: inputs not numbers: nothing sent, nothing broken after.
    {
        AxisState s;
        AxisRows rows;
        rows.most = 100.0f, rows.lag = 0.1f, rows.delay = 0.05f, rows.least = 0.0f, rows.sign = 1.0f;
        const AxisOut a = SteerAxis(s, rows, NAN, 0.0f, 0.0, true, true);
        const AxisOut b = SteerAxis(s, rows, 10.0f, INFINITY, 0.014, true, true);
        const AxisOut c = SteerAxis(s, rows, 10.0f, 0.0f, NAN, true, true);
        const AxisOut d = SteerAxis(s, rows, 10.0f, 0.0f, 0.03, true, true);
        Report("t15", "inputs not numbers: nothing sent that frame, steering after", !a.sent && !b.sent && !c.sent && d.sent && std::isfinite(d.rate),
               "%d %d %d, then %.1f", a.sent, b.sent, c.sent, d.rate);
    }
    // t16: the pad's table both ways, the mouse's counts with their carry.
    {
        Turret t;
        t.pad = true;
        const Way w = WayOf(t);
        float worst = 0.0f;
        for (float rate = 1.0f; rate < PadMost(w.table); rate += 0.5f)
            worst = std::fmax(worst, std::fabs(PadRate(w.table, PadStick(w.table, rate)) - rate));
        const bool ends = PadStick(w.table, 0.0f) == 0.0f && PadStick(w.table, 1e6f) == 1.0f && PadStick(w.table, -1e6f) == -1.0f &&
                          PadStick(w.table, 1e-4f) >= w.table.stick[0] - 1e-6f;
        MouseCarry carry;
        int sum = 0;
        for (int f = 0; f < 1000; ++f)
            sum += MouseCounts(carry, 33.3f, 1.0f / 72.0f, 0.05f, 100);
        const float wanted = 33.3f * 1000.0f / 72.0f / 0.05f;
        MouseCarry capped;
        const int most = MouseCounts(capped, 1e6f, 1.0f / 72.0f, 0.05f, 7);
        Report("t16", "the pad's table read back and forth; the mouse's counts carried (no drift) and cut at their most",
               worst < 1e-3f && ends && std::fabs(sum - wanted) <= 1.0f && most == 7 && std::fabs(capped.carry) <= 1.0f,
               "the table %.4f off at most; %d counts for %.1f; capped %d", worst, sum, wanted, most);
    }
    // The second review's probes, each case its own run of one axis against the simulated turret, the law given a read of its own (read(now, real)).
    struct Probe {
        SteerStop stop = SteerStop::kNone;
        double stopAt = -1.0;
        float travel = 0.0f;     // the real turret's furthest from its start
        float final = 0.0f;
        int sentAfterStop = 0;   // frames sent anything after the stop
        int sentLastSecond = 0;  // frames sent anything in the run's last second
        int judged = 0;
    };
    const auto probe = [](Turret t, const Way& w, float goal, auto read, float seconds, bool wrap, const SteerRules& rules) {
        Probe p;
        AxisState s;
        MouseCarry carry;
        const float dt = 1.0f / 72.0f, from = t.angle;
        for (int f = 0; f < static_cast<int>(seconds * 72.0f); ++f) {
            const double now = f * dt;
            const AxisOut o = SteerAxis(s, w.rows, goal, read(now, t.Camera(now)), now, wrap, true, rules);
            float stick = 0.0f;
            int counts = 0;
            if (t.pad)
                stick = PadStick(w.table, o.ask);
            else
                counts = MouseCounts(carry, o.ask, dt, w.degreesPerCount, static_cast<int>(w.countsPerSecond * dt));
            const bool sent = stick != 0.0f || counts != 0;
            if (p.stopAt >= 0.0 && sent)
                ++p.sentAfterStop;
            if (now >= seconds - 1.0 && sent)
                ++p.sentLastSecond;
            if (s.stop != SteerStop::kNone && p.stopAt < 0.0)
                p.stopAt = now, p.stop = s.stop;
            t.Frame(now + dt, stick, counts);
            p.travel = std::fmax(p.travel, std::fabs(t.angle - from));
            p.final = t.angle;
        }
        p.judged = s.judged;
        return p;
    };
    const auto realRead = [](double, float real) { return real; };
    // t17: a read that is fresh but doesn't follow the turret (a copy of another camera, one stopped updating): stopped whatever the error's size,
    // nothing sent after; before, under a hard push nothing was judged (the review's probe: 0.5 degrees ran the mouse's turret 28 in 20 s, 13 degrees 723).
    {
        bool ok = true;
        float worstTravel = 0.0f;
        double latest = 0.0;
        char worst[160] = "";
        for (int pad = 0; pad < 2; ++pad)
            for (float e : {0.25f, 0.5f, 1.0f, 3.0f, 5.0f, 13.0f, 40.0f}) {
                Turret t;
                t.pad = pad != 0;
                t.most = pad ? 300.0f : 150.0f;
                const Way w = WayOf(t);
                const Probe p = probe(t, w, e, [](double, float) { return 0.0f; }, 20.0f, true, SteerRules{});
                const bool good = p.stop == SteerStop::kNoAnswer && p.stopAt < 2.5 && p.sentAfterStop == 0;
                ok = ok && good;
                if (p.travel > worstTravel || !good) {
                    worstTravel = std::fmax(worstTravel, p.travel);
                    std::snprintf(worst, sizeof(worst), "%s error %.2f: %s at %.2f s, the real turret %.1f degrees", pad ? "pad" : "mouse", e,
                                  p.stop == SteerStop::kNoAnswer ? "no answer" : p.stop == SteerStop::kWrongWay ? "WRONG WAY" : "NOT STOPPED", p.stopAt, p.travel);
                }
                latest = std::fmax(latest, p.stopAt);
            }
        Report("t17", "a read that doesn't follow the turret (0.25 to 40 degrees off, both inputs): stopped as no answer within 2.5 s, nothing sent after", ok,
               "the latest stop at %.2f s; the real turret's most travel before it %.1f degrees (%s)", latest, worstTravel, worst);
    }
    // t18: the game's invert on (the turret's sign flipped) and a small first move, the pitch limited to 20 each way (the truck's) and the yaw free,
    // both inputs: stopped as a wrong way well before the stop, nothing sent after (before: 0.5 to 2 degrees ran the mouse's pitch into -20 and held it
    // there, sending every frame; the yaw went 29 to 32 degrees the wrong way, the pad's 6.5 to 14).
    {
        bool ok = true;
        float worstTravel = 0.0f;
        char worst[200] = "";
        for (int pad = 0; pad < 2; ++pad)
            for (int limited = 0; limited < 2; ++limited)
                for (float e : {0.5f, 1.0f, 2.0f, 5.0f, 10.0f, 15.0f}) {
                    Turret t;
                    t.pad = pad != 0;
                    t.most = pad ? 300.0f : 150.0f;
                    t.sign = -1.0f;
                    t.limited = limited != 0;
                    const Way w = WayOf(t);
                    const Probe p = probe(t, w, e, realRead, 10.0f, !t.limited, SteerRules{});
                    const bool good = p.stop == SteerStop::kWrongWay && p.travel < 10.0f && p.sentAfterStop == 0 && p.sentLastSecond == 0;
                    ok = ok && good;
                    if (p.travel > worstTravel || !good) {
                        worstTravel = std::fmax(worstTravel, p.travel);
                        std::snprintf(worst, sizeof(worst), "%s %s target %.1f: %s at %.2f s, %.1f degrees the wrong way", pad ? "pad" : "mouse",
                                      limited ? "pitch" : "yaw", e, p.stop == SteerStop::kWrongWay ? "wrong way" : p.stop == SteerStop::kNoAnswer ? "NO ANSWER" : "NOT STOPPED",
                                      p.stopAt, p.travel);
                    }
                }
        Report("t18", "the game's invert on, a small first move (0.5 to 15 degrees; the pitch at 20 each way, the yaw free; both inputs): a wrong way, stopped under 10 degrees",
               ok, "the most the wrong way %.1f degrees (%s)", worstTravel, worst);
    }
    // t19: the pitch's stop met before its row's limit (the hands' target at the row's limit, the real stop 1, 3 or 6 degrees short of it: a row a little
    // off, the truck on a slope with its pitch held in the world): the stop found where the turret stands, never a fault, the target held inside it and
    // nothing more pushed into it; both ways, pushed down too. 15 short (past the 10 degrees a stop may be found in): no answer. Pinned at the other
    // stop by a wrong sign: stopped (t18).
    {
        bool found = true;
        std::string said;
        for (float shortBy : {1.0f, 3.0f, 6.0f})
            for (float side : {1.0f, -1.0f}) {
                Turret t;
                t.most = 150.0f;
                t.limited = true, t.lo = -20.0f, t.hi = 20.0f;
                Way w = WayOf(t);
                w.rows.lo = -20.0f - shortBy, w.rows.hi = 20.0f + shortBy;
                const Probe p = probe(t, w, side * (20.0f + shortBy), realRead, 8.0f, false, SteerRules{});
                found = found && p.stop == SteerStop::kNone && std::fabs(p.final - side * 20.0f) < 0.1f && p.sentLastSecond == 0;
                char line[80];
                std::snprintf(line, sizeof(line), "%s%+.0f past: %s at %.1f, %d frames sent in the last second", said.empty() ? "" : "; ", side * shortBy,
                              p.stop == SteerStop::kNone ? "held" : "STOPPED", p.final, p.sentLastSecond);
                said += line;
            }
        Turret t;
        t.most = 150.0f;
        t.limited = true, t.lo = -20.0f, t.hi = 20.0f;
        Way offRow = WayOf(t);
        offRow.rows.lo = -35.0f, offRow.rows.hi = 35.0f;
        const Probe wrong = probe(t, offRow, 35.0f, realRead, 8.0f, false, SteerRules{});
        Report("t19", "the pitch's stop 1, 3 or 6 degrees short of its row, either way: the stop found, held there, nothing pushed into it after; 15 short: no answer",
               found && wrong.stop == SteerStop::kNoAnswer && wrong.sentAfterStop == 0, "%s; 15 past: %s at %.2f s", said.c_str(),
               wrong.stop == SteerStop::kNoAnswer ? "no answer" : "NOT STOPPED", wrong.stopAt);
    }
    // t20: a game not reading the input with a small error (0.5 and 2 degrees): stopped as no answer (t9's was 30 degrees).
    {
        bool ok = true;
        double latest = 0.0;
        for (int pad = 0; pad < 2; ++pad)
            for (float e : {0.5f, 2.0f}) {
                Turret t;
                t.pad = pad != 0;
                t.most = pad ? 300.0f : 150.0f;
                t.deaf = true;
                const Probe p = probe(t, WayOf(t), e, realRead, 6.0f, true, SteerRules{});
                ok = ok && p.stop == SteerStop::kNoAnswer && p.sentAfterStop == 0 && p.stopAt < 2.5;
                latest = std::fmax(latest, p.stopAt);
            }
        Report("t20", "a game not reading the input, a small error (0.5 and 2 degrees, both inputs): stopped as no answer", ok, "the latest at %.2f s", latest);
    }
    // t21: no false stop: the hand going back and forth (20 degrees, 0.5 and 1 Hz) with the rows off (the delay a tick either way; the lag a third to
    // three times; the strength half to twice), a quick 60-degree turn then still, and steps with a coast, both inputs: the guards never trip.
    {
        int runs = 0, falseStops = 0;
        char first[200] = "";
        const auto note = [&](const Probe& p, const char* what) {
            ++runs;
            if (p.stop != SteerStop::kNone) {
                if (!falseStops)
                    std::snprintf(first, sizeof(first), "%s: %s at %.2f s", what, SteerStopName(p.stop), p.stopAt);
                ++falseStops;
            }
        };
        for (int pad = 0; pad < 2; ++pad) {
            for (int delay : {1, 2, 3})
                for (float off : {-1.0f, 0.0f, 1.0f})
                    for (float hz : {0.5f, 1.0f}) {
                        Turret t;
                        t.pad = pad != 0;
                        t.most = pad ? 300.0f : 150.0f;
                        t.delayTicks = delay;
                        Way w = WayOf(t);
                        w.rows.delay += off * kTick;
                        if (w.rows.delay <= 0.0f)
                            continue;
                        AxisState s;
                        MouseCarry carry;
                        Probe p;
                        for (int f = 0; f < 72 * 10; ++f) {
                            const double now = f / 72.0;
                            const float goal = 20.0f * static_cast<float>(std::sin(2.0 * kPi * hz * now));
                            const AxisOut o = SteerAxis(s, w.rows, goal, t.Camera(now), now, true, true);
                            const float stick = t.pad ? PadStick(w.table, o.ask) : 0.0f;
                            const int counts = t.pad ? 0 : MouseCounts(carry, o.ask, 1.0f / 72.0f, w.degreesPerCount, static_cast<int>(w.countsPerSecond / 72.0f));
                            t.Frame(now + 1.0 / 72.0, stick, counts);
                            if (s.stop != SteerStop::kNone && p.stopAt < 0.0)
                                p.stop = s.stop, p.stopAt = now;
                        }
                        char what[120];
                        std::snprintf(what, sizeof(what), "%s delay %d ticks, row %+.0f, %.1f Hz", pad ? "pad" : "mouse", delay, off, hz);
                        note(p, what);
                    }
            for (float sl : {0.33f, 0.5f, 2.0f, 3.0f})
                for (float sm : {0.5f, 1.0f, 2.0f}) {
                    Turret proto;
                    proto.pad = pad != 0;
                    proto.most = pad ? 300.0f : 150.0f;
                    Turret t = proto;
                    const Way w = WayOf(t, sm, sl);
                    AxisState s;
                    MouseCarry carry;
                    Probe p;
                    for (int f = 0; f < 72 * 10; ++f) {
                        const double now = f / 72.0;
                        const float goal = 20.0f * static_cast<float>(std::sin(2.0 * kPi * now));
                        const AxisOut o = SteerAxis(s, w.rows, goal, t.Camera(now), now, true, true);
                        const float stick = t.pad ? PadStick(w.table, o.ask) : 0.0f;
                        const int counts = t.pad ? 0 : MouseCounts(carry, o.ask, 1.0f / 72.0f, w.degreesPerCount, static_cast<int>(w.countsPerSecond / 72.0f));
                        t.Frame(now + 1.0 / 72.0, stick, counts);
                        if (s.stop != SteerStop::kNone && p.stopAt < 0.0)
                            p.stop = s.stop, p.stopAt = now;
                    }
                    char what[120];
                    std::snprintf(what, sizeof(what), "%s lag x%.2f strength x%.1f, 1 Hz", pad ? "pad" : "mouse", sl, sm);
                    note(p, what);
                    // (the same rows, steps of 3 to 120 degrees there and back: a coast against the push at every turn)
                    for (float step : {3.0f, 30.0f, 120.0f}) {
                        AxisState s2;
                        MouseCarry c2;
                        Turret t2 = proto;  // (a fresh turret: its clock from 0)
                        Probe p2;
                        for (int f = 0; f < 72 * 8; ++f) {
                            const double now = f / 72.0;
                            const float goal = now < 2.0 ? step : now < 4.0 ? -step : now < 6.0 ? step * 0.5f : 0.0f;
                            const AxisOut o = SteerAxis(s2, w.rows, goal, t2.Camera(now), now, true, true);
                            const float stick = t2.pad ? PadStick(w.table, o.ask) : 0.0f;
                            const int counts = t2.pad ? 0 : MouseCounts(c2, o.ask, 1.0f / 72.0f, w.degreesPerCount, static_cast<int>(w.countsPerSecond / 72.0f));
                            t2.Frame(now + 1.0 / 72.0, stick, counts);
                            if (s2.stop != SteerStop::kNone && p2.stopAt < 0.0)
                                p2.stop = s2.stop, p2.stopAt = now;
                        }
                        std::snprintf(what, sizeof(what), "%s lag x%.2f strength x%.1f, steps of %.0f", pad ? "pad" : "mouse", sl, sm, step);
                        note(p2, what);
                    }
                }
            {
                Turret t;
                t.pad = pad != 0;
                t.most = pad ? 300.0f : 150.0f;
                AxisState s;
                MouseCarry carry;
                const Way w = WayOf(t);
                Probe p;
                for (int f = 0; f < 72 * 6; ++f) {
                    const double now = f / 72.0;
                    const float goal = now < 0.25 ? 240.0f * static_cast<float>(now) : 60.0f;
                    const AxisOut o = SteerAxis(s, w.rows, goal, t.Camera(now), now, true, true);
                    const float stick = t.pad ? PadStick(w.table, o.ask) : 0.0f;
                    const int counts = t.pad ? 0 : MouseCounts(carry, o.ask, 1.0f / 72.0f, w.degreesPerCount, static_cast<int>(w.countsPerSecond / 72.0f));
                    t.Frame(now + 1.0 / 72.0, stick, counts);
                    if (s.stop != SteerStop::kNone && p.stopAt < 0.0)
                        p.stop = s.stop, p.stopAt = now;
                }
                note(p, pad ? "pad 60 degrees in 0.25 s" : "mouse 60 degrees in 0.25 s");
            }
        }
        Report("t21", "no false stop: a hand back and forth with the rows off (the delay a tick, the lag x0.33 to x3, the strength x0.5 to x2), steps there and back, a quick turn",
               falseStops == 0, "%d of %d runs stopped%s%s", falseStops, runs, falseStops ? "; the first: " : "", first);
    }
}

// ------------------------------------------------------------------ e: end to end ------------------------------------------------------------------

void EndToEnd() {
    // The truck: both grips taken, swept 25 degrees each way and up and down over 4 s, then held: the hands' gun through the smoothing and the steering
    // into two simulated axes (the mouse), the game's gun read off its camera. It follows within a few degrees and settles where the hands stop.
    Scene sc;
    sc.g = TestGeometry(0);
    sc.body = 0.0f;
    Turret yawT, pitchT;
    yawT.most = 150.0f, pitchT.most = 90.0f;
    pitchT.limited = true, pitchT.lo = -20.0f, pitchT.hi = 20.0f;
    const Way wy = WayOf(yawT), wp = WayOf(pitchT);
    AxisState sy, sp;
    MouseCarry cy, cp;
    Smooth fy, fp;
    Holds h;
    HandsNow n;
    const V3 off0 = {0.02f, -0.1f, -0.15f}, off1 = {-0.03f, -0.1f, -0.12f};
    const float dt = 1.0f / 72.0f;
    float followMost = 0.0f, endOver = 0.0f, endError = 0.0f;
    float yaw = 0.0f, pitch = 0.0f;
    for (int f = 0; f < 72 * 7; ++f) {
        const double now = f * dt;
        const float gy = yawT.Camera(now) * kDeg, gp = pitchT.Camera(now) * kDeg;
        // Where the hands are: the handles at the swept gun plus their offsets (turned with it), as a player's would be.
        const float sweep = now < 4.0 ? static_cast<float>(std::sin(now * kPi / 2.0)) : 0.0f;
        const float wantYaw = 25.0f * kDeg * sweep, wantPitch = 8.0f * kDeg * static_cast<float>(now < 4.0 ? std::sin(now * kPi) : 0.0);
        n.at[0] = HandsAt(sc, 0, wantYaw, wantPitch, Turn(wantYaw, off0));
        n.at[1] = HandsAt(sc, 1, wantYaw, wantPitch, Turn(wantYaw, off1));
        n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
        if (f == 0) {  // (taken with the gun where the game has it: the hands there too)
            n.at[0] = HandsAt(sc, 0, gy, gp, off0);
            n.at[1] = HandsAt(sc, 1, gy, gp, off1);
        }
        HoldStep(h, n, sc.g, sc.ring, gy, gp, sc.body);
        Solve(sc.g, sc.ring, h, n.at, yaw, pitch);
        const float ty = SmoothStep(fy, yaw, dt, true), tp = SmoothStep(fp, pitch, dt, false);
        const AxisOut oy = SteerAxis(sy, wy.rows, ty / kDeg, yawT.Camera(now), now, true, true);
        const AxisOut op = SteerAxis(sp, wp.rows, tp / kDeg, pitchT.Camera(now), now, false, true);
        yawT.Frame(now + dt, 0.0f, MouseCounts(cy, oy.ask, dt, wy.degreesPerCount, static_cast<int>(wy.countsPerSecond * dt)));
        pitchT.Frame(now + dt, 0.0f, MouseCounts(cp, op.ask, dt, wp.degreesPerCount, static_cast<int>(wp.countsPerSecond * dt)));
        if (now > 0.5 && now < 4.0)
            followMost = std::fmax(followMost, std::fabs(yawT.angle - Deg(wantYaw)) + std::fabs(pitchT.angle - Deg(wantPitch)));
        if (now >= 4.0) {
            endOver = std::fmax(endOver, std::fmax(std::fabs(yawT.angle), std::fabs(pitchT.angle)) * (now > 6.0 ? 1.0f : 0.0f));
            endError = std::fabs(yawT.angle) + std::fabs(pitchT.angle);
        }
    }
    Report("e1", "end to end on the truck: both grips swept 25 degrees each way and 8 up and down; the game's gun follows and settles where the hands stop",
           followMost < 10.0f && endError < 0.4f, "following within %.1f degrees (a turret's momentum and delay behind a 39-degree-a-second sweep); at the end %.2f off",
           followMost, endError);
}

// ------------------------------------------------------------------ f: fire ------------------------------------------------------------------

void FireRule() {
    Fire f;
    const auto step = [&](float l, float r, bool hl, bool hr) {
        const float t[2] = {l, r};
        const bool h[2] = {hl, hr};
        return FireStep(f, t, h);
    };
    // Either trigger with its grip; a trigger without its grip nothing; the hysteresis; a pulled trigger as its grip closes waits for a let-go.
    const bool a = step(0.9f, 0.0f, true, false);        // the left fires (owner's call 3)
    const bool b = step(0.0f, 0.0f, true, false);        // let go
    const bool c = step(0.0f, 0.9f, false, true);        // the right fires
    const bool d = step(0.0f, 0.9f, false, false);       // its grip let go: nothing
    const bool e = step(0.9f, 0.0f, false, false);       // a trigger with no grip: nothing
    Fire g;
    const auto stepg = [&](float l, float r, bool hl, bool hr) {
        const float t[2] = {l, r};
        const bool h[2] = {hl, hr};
        return FireStep(g, t, h);
    };
    const bool h1 = stepg(0.9f, 0.0f, false, false);  // pulled first
    const bool h2 = stepg(0.9f, 0.0f, true, false);   // the grip closes on it: held off
    const bool h3 = stepg(0.2f, 0.0f, true, false);   // let go
    const bool h4 = stepg(0.9f, 0.0f, true, false);   // pulled again: fires
    Fire k;
    const auto stepk = [&](float l) {
        const float t[2] = {l, 0.0f};
        const bool h[2] = {true, false};
        return FireStep(k, t, h);
    };
    const bool k1 = stepk(0.65f), k2 = stepk(0.5f), k3 = stepk(0.35f), k4 = stepk(0.55f);
    Fire both;
    const float t2[2] = {0.9f, 0.9f};
    const bool h2b[2] = {true, true};
    const bool b1 = FireStep(both, t2, h2b);
    Report("f1", "either trigger fires while its grip holds a handle (the owner's call 3); without its grip nothing", a && !b && c && !d && !e,
           "%d %d %d %d %d", a, b, c, d, e);
    Report("f2", "a trigger pulled as its grip closes waits to be let go (no burst by closing a hand on it)", !h1 && !h2 && !h3 && h4, "%d %d %d %d", h1, h2, h3, h4);
    Report("f3", "0.6 to press, under 0.4 to let go; both triggers one button", k1 && k2 && !k3 && !k4 && b1, "%d %d %d %d, both %d", k1, k2, k3, k4, b1);
}

// ------------------------------------------------------------------ g: the seat's reader ------------------------------------------------------------------

struct Image {
    std::map<uint32_t, std::vector<uint8_t>> pages;
    mutable int reads = 0;
    uint8_t* Page(uint32_t at) {
        std::vector<uint8_t>& p = pages[at >> 12];
        if (p.empty())
            p.assign(4096, 0);
        return p.data();
    }
    void Put(uint32_t at, const void* data, size_t n) {
        const uint8_t* b = static_cast<const uint8_t*>(data);
        for (size_t i = 0; i < n; ++i)
            Page(at + static_cast<uint32_t>(i))[(at + i) & 4095] = b[i];
    }
    void W32(uint32_t at, uint32_t v) { Put(at, &v, 4); }
    void Text(uint32_t at, const char* s) { Put(at, s, std::strlen(s) + 1); }
    void Drop(uint32_t at) { pages.erase(at >> 12); }
    bool operator()(uint32_t at, void* out, size_t n) const {
        ++reads;
        uint8_t* o = static_cast<uint8_t*>(out);
        while (n) {
            const auto it = pages.find(at >> 12);
            if (it == pages.end())
                return false;
            const size_t off = at & 4095, take = n < 4096 - off ? n : 4096 - off;
            std::memcpy(o, it->second.data() + off, take);
            o += take;
            at += static_cast<uint32_t>(take);
            n -= take;
        }
        return true;
    }
    // A type: its vtable's slot 0 a getType (mov eax, info; ret), the info's data's text the name.
    uint32_t Type(uint32_t vtable, uint32_t code, const char* name) {
        const uint32_t info = code + 0x100, data = code + 0x200, text = code + 0x300;
        W32(vtable, code);
        uint8_t getType[6] = {0xB8, 0, 0, 0, 0, 0xC3};
        std::memcpy(getType + 1, &info, 4);
        Put(code, getType, 6);
        W32(info, data);
        W32(data, text);
        Text(text, name);
        return vtable;
    }
};

constexpr uint32_t kBase = 0x400000;

// bf3_mem.exe: the decrypted image saved as it lies in memory (an address less kBase is its offset).
struct FileImage {
    std::vector<uint8_t> bytes;
    bool operator()(uint32_t at, void* out, size_t n) const {
        if (at < kBase || at - kBase > bytes.size() || n > bytes.size() - (at - kBase))
            return false;
        std::memcpy(out, bytes.data() + (at - kBase), n);
        return true;
    }
};

// A made-up layout (every row measured, made-up places) and an image laid out by it.
seatread::Layout MadeLayout() {
    seatread::Layout l = seatread::kLayout;
    l.attached = {"attached", "test", true, 0x3E0};
    l.entry = {"entry", "test", true, 0x3E4};
    l.vehicleType = {"vehicle type", "test", true, "ClientVehicleEntity"};
    l.data = {"data", "test", true, 0x30};
    l.dataType = {"data type", "test", true, "VehicleEntityData"};
    l.nameVia = {"via", "test", false, 0};  // (the name at the data itself: g7 takes the shipped way, through the mesh)
    l.name = {"name", "test", true, 0x10};
    l.nameIsPointer = true;
    l.sid = {"sid", "test", false, 0};
    l.code[0] = {"reads attached", "test", true, 0x123450, "8B 81 E0 03 00 00 C3"};
    l.code[1] = {"reads entry", "test", true, 0x123460, "8B 81 E4 03 00 00 C3"};
    l.code[2] = {"reads controlled", "test", true, 0x123470, "8B 81 D8 03 00 00 C3"};
    l.codeCount = 3;
    return l;
}
constexpr uint32_t kPlayer = 0x20000000, kVehicle = 0x21000000, kData = 0x22000000, kSoldier = 0x23000000;
// controls: in a vehicle, the player's +0x3D8 (the controlled controllable) the vehicle, as R3 measured in the gunner's seat; false: the soldier still (a
// ride where he keeps his own gun).
Image MadeImage(int entry, const char* name, bool vehicle, bool controls = true) {
    Image m;
    m.W32(kBase + seatread::kClientGameContext, 0x1F000000);
    m.W32(0x1F000000 + seatread::kPlayerManager, 0x1F100000);
    m.W32(0x1F100000 + seatread::kLocalPlayer, kPlayer);
    m.W32(kPlayer + seatread::kPlayerSoldier, vehicle && controls ? kVehicle : kSoldier);
    m.Type(0x00600000, 0x00610000, "ClientSoldierEntity");
    m.W32(kSoldier, 0x00600000);
    m.Type(0x00620000, 0x00630000, "ClientVehicleEntity");
    m.Type(0x00640000, 0x00650000, "VehicleEntityData");
    m.W32(kVehicle, 0x00620000);
    m.W32(kVehicle + 0x30, kData);
    m.W32(kData, 0x00640000);
    m.W32(kData + 0x10, kData + 0x3000);
    m.Text(kData + 0x3000, name);
    m.W32(kPlayer + 0x3E0, vehicle ? kVehicle : 0);
    m.W32(kPlayer + 0x3E4, static_cast<uint32_t>(entry));
    const uint8_t a[] = {0x8B, 0x81, 0xE0, 0x03, 0x00, 0x00, 0xC3}, b[] = {0x8B, 0x81, 0xE4, 0x03, 0x00, 0x00, 0xC3},
                  c[] = {0x8B, 0x81, 0xD8, 0x03, 0x00, 0x00, 0xC3};
    m.Put(kBase + 0x123450, a, sizeof(a));
    m.Put(kBase + 0x123460, b, sizeof(b));
    m.Put(kBase + 0x123470, c, sizeof(c));
    return m;
}

void Reader() {
    {
        // The shipped layout (measured: R3) on an image without the game's code at its getters: refused at its first code row, not borne out, named with
        // where it was looked for, before any read of the player (the code's bytes alone read): the reader off for such a run, the seats as before.
        const Image m = MadeImage(1, "TechnicalTruck_Restricted", true);
        const seatread::Proofs p = seatread::Prove(m, kBase, seatread::kLayout);
        Report("g1", "the shipped layout on an image without the game's getters: refused at its first code row, not as unmeasured, nothing of the player read",
               !p.ok && !p.unmeasured && p.failed && std::strcmp(p.failed, seatread::kLayout.code[0].name) == 0 && p.at == kBase + 0x412E00 && m.reads <= 1,
               "%s at %08X; reads %d", p.failed ? p.failed : "?", p.at, m.reads);
    }
    const seatread::Layout l = MadeLayout();
    {
        const Image m = MadeImage(1, "TechnicalTruck_Restricted", true);
        const seatread::Proofs p = seatread::Prove(m, kBase, l);
        seatread::TypeCache cache;
        const seatread::Seat s = seatread::Read(m, kBase, l, cache);
        SeatRead r;
        r.known = s.ok, r.vehicle = s.vehicle, r.entry = s.entry, r.name = s.name, r.controls = s.controls;
        const Gun tested[2] = {TestGun(0), TestGun(1)};
        Report("g2", "a made-up layout proved and read: the truck's gunner seat, told for the truck's gun", p.ok && s.ok && s.vehicle && s.entry == 1 &&
                                                                                                        std::strcmp(s.name, "TechnicalTruck_Restricted") == 0 &&
                                                                                                        MatchGun(tested, 2, r) == 0,
               "entry %d, %s, gun %d", s.entry, s.name, MatchGun(tested, 2, r));
    }
    {
        const Image m = MadeImage(0, "TechnicalTruck_Restricted", false);
        seatread::TypeCache cache;
        const seatread::Seat s = seatread::Read(m, kBase, l, cache);
        Report("g3", "on foot (attached to nothing): read, no vehicle", s.ok && !s.vehicle && s.miss == seatread::Miss::kNone, "%s", seatread::MissName(s.miss));
    }
    {
        Image m = MadeImage(0, "TechnicalTruck_Restricted", true);
        seatread::TypeCache cache;
        const seatread::Seat passenger = seatread::Read(m, kBase, l, cache);
        m.W32(kPlayer + 0x3E0, kSoldier);  // attached to the soldier itself
        const seatread::Seat self = seatread::Read(m, kBase, l, cache);
        const Gun tested[2] = {TestGun(0), TestGun(1)};
        SeatRead r;
        r.known = passenger.ok, r.vehicle = passenger.vehicle, r.entry = passenger.entry, r.name = passenger.name, r.controls = passenger.controls;
        Report("g4", "a passenger's entry is read as a vehicle's seat and told for no gun; attached to the soldier: no vehicle",
               passenger.ok && passenger.vehicle && passenger.entry == 0 && MatchGun(tested, 2, r) < 0 && self.ok && !self.vehicle, "passenger entry %d gun %d; self %s",
               passenger.entry, MatchGun(tested, 2, r), self.vehicle ? "a vehicle" : "no vehicle");
    }
    {
        // Each wrong thing alone: the entry out of range, the data's type, its name not a name, the name's memory gone: still a vehicle's seat (the plain
        // fixes' question: the player is in one), never a gun's (no entry, or no name: MatchGun refuses it), the miss named; the local player gone: no read.
        const Gun tested[2] = {TestGun(0), TestGun(1)};
        struct Got {
            bool vehicle;  // read as a vehicle's seat
            bool gun;      // told for a gun
            bool named;
            seatread::Miss miss;
        };
        const auto miss = [&](void (*spoil)(Image&)) {
            Image m = MadeImage(1, "TechnicalTruck_Restricted", true);
            spoil(m);
            seatread::TypeCache cache;
            const seatread::Seat s = seatread::Read(m, kBase, l, cache);
            SeatRead r;
            r.known = s.ok, r.vehicle = s.vehicle, r.entry = s.entry, r.name = s.named ? s.name : nullptr, r.controls = s.controls;
            return Got{seatread::InVehicle(s), MatchGun(tested, 2, r) >= 0, s.named, s.miss};
        };
        const Got e = miss([](Image& m) { m.W32(kPlayer + 0x3E4, 0xFFFFFFFFu); });
        const Got d = miss([](Image& m) { m.W32(kData, 0x00620000); });
        const Got n = miss([](Image& m) { m.Text(kData + 0x3000, "\x01\x02 not a name"); });
        const Got g = miss([](Image& m) { m.Drop(kData + 0x3000); });
        const Got p = miss([](Image& m) { m.W32(0x1F100000 + seatread::kLocalPlayer, 0); });
        const bool ok = e.vehicle && !e.gun && e.miss == seatread::Miss::kEntry && d.vehicle && !d.gun && !d.named && d.miss == seatread::Miss::kData && n.vehicle &&
                        !n.gun && !n.named && n.miss == seatread::Miss::kName && g.vehicle && !g.gun && g.miss == seatread::Miss::kName && !p.vehicle &&
                        p.miss == seatread::Miss::kNoPlayer;
        Report("g5", "each wrong thing alone is a miss, named, never a gun's seat (but still a vehicle's): the entry, the data's type, the name, its memory; the "
                     "player gone: no seat",
               ok, "%s; %s; %s; %s; %s", seatread::MissName(e.miss), seatread::MissName(d.miss), seatread::MissName(n.miss), seatread::MissName(g.miss),
               seatread::MissName(p.miss));
    }
    {
        // The proofs: each code row's bytes changed alone is refused, named; the vtable's type name read once (the cache).
        Image m = MadeImage(1, "TechnicalTruck_Restricted", true);
        const uint8_t wrong = 0x90;
        m.Put(kBase + 0x123452, &wrong, 1);
        const seatread::Proofs p = seatread::Prove(m, kBase, l);
        Image m2 = MadeImage(1, "TechnicalTruck_Restricted", true);
        seatread::TypeCache cache;
        seatread::Read(m2, kBase, l, cache);
        const int first = m2.reads;
        m2.reads = 0;
        seatread::Read(m2, kBase, l, cache);
        Report("g6", "the proofs: a code row's bytes not as the layout has them refused, named, not as unmeasured; the type names cached after the first read",
               !p.ok && !p.unmeasured && p.failed && std::strcmp(p.failed, "reads attached") == 0 && m2.reads < first,
               "%s at %08X; reads %d then %d", p.failed ? p.failed : "?", p.at, first, m2.reads);
    }
    {
        // g7: the shipped layout's own way to the name (the jet's, R3): the data's mesh (+0x170), its name at its +0x8, a pointer to the characters; its
        // NameSid (+0x1A0) beside it, or null (the jet's): read for the log. A mesh pointer null: a vehicle's seat with no name, the miss named.
        seatread::Layout shipped = seatread::kLayout;
        shipped.code[0] = l.code[0], shipped.code[1] = l.code[1], shipped.code[2] = l.code[2];  // (the made-up image's getters)
        shipped.attached = l.attached, shipped.entry = l.entry;   // (its places for the player's two; +0x3D8 the shipped one's)
        const auto image = [&](bool sid, bool mesh) {
            Image m = MadeImage(1, "unused", true);
            m.W32(kVehicle + 0x14, kData);
            m.W32(kData + 0x170, mesh ? kData + 0x4000 : 0);
            m.W32(kData + 0x4000 + 0x8, kData + 0x5000);
            m.Text(kData + 0x5000, "vehicles/humveearmored/humveearmored_hmg_Mesh");
            m.W32(kData + 0x1A0, sid ? kData + 0x6000 : 0);
            m.Text(kData + 0x6000, "ID_P_VNAME_HUMVEE");
            return m;
        };
        seatread::TypeCache c1, c2, c3;
        const Image a = image(true, true), b = image(false, true), c = image(true, false);
        const seatread::Proofs proved = seatread::Prove(a, kBase, shipped);
        const seatread::Seat sa = seatread::Read(a, kBase, shipped, c1), sb = seatread::Read(b, kBase, shipped, c2), sc = seatread::Read(c, kBase, shipped, c3);
        const bool ok = proved.ok && sa.named && std::strcmp(sa.name, "vehicles/humveearmored/humveearmored_hmg_Mesh") == 0 &&
                        std::strcmp(sa.sid, "ID_P_VNAME_HUMVEE") == 0 && sb.named && sb.sid[0] == 0 && seatread::InVehicle(sc) && !sc.named &&
                        sc.miss == seatread::Miss::kName && sc.entry == 1;
        Report("g7", "the shipped way to the vehicle's name: the data's mesh (+0x170) and its name (+0x8), the NameSid (+0x1A0) or none; a mesh not there: a "
                     "vehicle's seat with no name",
               ok, "name \"%s\", sid \"%s\"; without a sid \"%s\"; without a mesh: %s, %s", sa.name, sa.sid, sb.sid, seatread::InVehicle(sc) ? "a seat" : "NO SEAT",
               seatread::MissName(sc.miss));
    }
    {
        // g8: the shipped layout against the game's own code (build\bf3_mem.exe, bf3.exe 1.6.0.0 decrypted: beside the test, or the folder's build\): its
        // getters at 0x00812E00, 0x00812D90 and 0x00812D80 (+0x3D8's, the third of the layout's proofs since the review of lane-mount50-1202) borne out,
        // and the vtables R3 named by their getType: 0x02148040 ClientVehicleEntity, 0x021BDEA8 VehicleEntityData, 0x02142C28 ClientPlayerEntryComponent,
        // 0x0214BD40 ClientSoldierEntity (what +0x3D8 is on foot).
        // g8b: the same in the 2026-12-10 update's image, each place its own (gamebuild.h); ClientPlayerEntryComponent's vtable isn't in its table (the
        // mod reads it nowhere), so not looked for there.
        for (const gamebuild::Build build : {gamebuild::kOriginal, gamebuild::kUpdate1210}) {
            const bool original = build == gamebuild::kOriginal;
            const wchar_t* const file = original ? L"bf3_mem.exe" : L"bf3_mem_20261210_update.exe";
            const char* const id = original ? "g8" : "g8b";
            FileImage real;
            if (LoadFile(OwnFolder() + file, real.bytes) || LoadFile(std::wstring(L"build\\") + file, real.bytes)) {
                gamebuild::Set(build);
                const seatread::Proofs p = seatread::Prove(real, kBase, seatread::kLayout);
                const auto at = [&](uint32_t va) { return gamebuild::MapVa(build, va); };
                const bool vehicle = poseread::TypeNamed(real, at(0x02148040), "ClientVehicleEntity"),
                           data = poseread::TypeNamed(real, at(0x021BDEA8), "VehicleEntityData"),
                           entry = !original || poseread::TypeNamed(real, 0x02142C28, "ClientPlayerEntryComponent"),
                           soldier = poseread::TypeNamed(real, at(0x0214BD40), "ClientSoldierEntity");
                const bool third = poseread::Matches(real, at(0x00812D80), "8B 81 D8 03 00 00 C3") && seatread::kLayout.codeCount == 3 &&
                                   seatread::kLayout.code[2].at == 0x412D80 && seatread::kLayout.controlled.value == 0x3D8;
                char what[300];
                std::snprintf(what, sizeof(what), "the shipped layout against the game's own code (%ls, %s): its three getters borne out, the vtables R3 named by "
                              "their type names%s", file, gamebuild::Name(build), original ? "" : " (all but ClientPlayerEntryComponent's, not in its table)");
                Report(id, what, p.ok && vehicle && data && entry && soldier && third, "proofs %s%s%s; ClientVehicleEntity %s, VehicleEntityData %s, "
                       "ClientPlayerEntryComponent %s, ClientSoldierEntity %s; +0x3D8's getter among the proofs %s",
                       p.ok ? "borne out" : "NOT: ", p.ok ? "" : (p.failed ? p.failed : "?"), "", vehicle ? "yes" : "NO", data ? "yes" : "NO",
                       original ? (entry ? "yes" : "NO") : "not looked for", soldier ? "yes" : "NO", third ? "yes" : "NO");
                gamebuild::Set(gamebuild::kOriginal);
            } else {
                char why[200];
                std::snprintf(why, sizeof(why), "no %ls beside the test or in the folder's build\\: the layout against the game's code not checked", file);
                Skip(id, why);
            }
        }
    }
}

// ------------------------------------------------------------------ h16, h17: the handles taken where the hands close ------------------------------------------------------------------

void HandlesTaken() {
    Geometry humvee;
    const bool geo = GeometryOf(kGuns[1], humvee, false);
    const V3 ring{126.532f, 62.115f, -68.154f};
    {
        // h16: a hand's place as a point of the gun, the gun as the game has it: given back where the hand was (any yaw, any pitch); a hand on the ring's
        // axis kept 0.25 m out along the gun, one under the chin kept 0.25 m from the axis; the point along the gun at least 0.25 m from the pivot; each
        // hand its own handle with Take's own, though the other's be nearer.
        float worst = 0.0f;
        for (float yaw = -3.0f; yaw <= 3.0f; yaw += 0.5f)
            for (float pitch = humvee.pitchMin; pitch <= humvee.pitchMax; pitch += 0.2f) {
                const V3 hand = ring + Turn(yaw, {0.12f, -0.30f, 0.30f});  // (0.32 m out from the axis, under the eye's height: outside every floor)
                Geometry g = humvee;
                g.handle[0] = HandleFromHand(g, ring, hand, yaw, pitch);
                worst = std::fmax(worst, Length(HandleAt(g, ring, 0, yaw, pitch) - hand));
            }
        // (the ring's frame of each point: the pivot plus the handle at pitch 0)
        const V3 q = humvee.pivot + HandleFromHand(humvee, ring, ring + V3{0.0f, -0.3f, 0.0f}, 0.4f, 0.0f);                  // on the axis
        const V3 qc = humvee.pivot + HandleFromHand(humvee, ring, ring + Turn(0.4f, {0.05f, -0.2f, 0.10f}), 0.4f, 0.0f);    // under the chin
        const V3 qb = humvee.pivot + HandleFromHand(humvee, ring, ring + Turn(0.4f, {-0.04f, -0.25f, -0.07f}), 0.4f, 0.0f); // behind the axis
        const Geometry post = TestGeometry(0);  // (a post gun: the truck's test geometry, its pivot on the axis, its handles behind it)
        const V3 qt = post.pivot + HandleFromHand(post, ring, ring + Turn(0.4f, {0.1f, 0.0f, 0.10f}), 0.4f, 0.0f);         // ahead of the post
        Holds h;
        Geometry g = humvee;
        g.handle[0] = {0.0f, -0.3f, -0.5f}, g.handle[1] = {0.0f, -0.3f, -0.45f};
        const V3 nearOne = HandleAt(g, ring, 1, 0.0f, 0.0f);  // (the left hand closing at the right handle's place)
        Take(h.hold, 0, nearOne, g, ring, 0.0f, 0.0f, 0.0f, true);
        Holds h2;
        Take(h2.hold, 0, nearOne, g, ring, 0.0f, 0.0f, 0.0f, false);
        const bool floors = std::fabs(q.z - kLeverLeast) < 1e-4f && std::fabs(qc.z - kLeverLeast) < 1e-4f && std::fabs(qc.x - 0.05f) < 1e-5f &&
                            std::fabs(qb.z - kLeverLeast) < 1e-4f && std::fabs(qb.x + 0.04f) < 1e-5f && HandleSide(humvee) == 1.0f && HandleSide(post) == -1.0f &&
                            qt.z <= -kLeverLeast + 1e-4f && std::fabs(qt.x - 0.1f) < 1e-5f;
        Report("h16", "a handle taken where the hand closes: given back there, every yaw and pitch; on the axis, under the chin or behind it kept 0.25 m out on "
                      "the handles' side (ahead on the Humvee, behind a post), its sideways place kept; each hand its own",
               geo && worst < 1e-5f && floors && h.hold[0].handle == 0 && h2.hold[0].handle == 1,
               "worst %.2e m; along the gun: on the axis %.3f, under the chin %.3f, behind it %.3f, ahead of a post %.3f m; own handle %d (nearest %d)", worst, q.z,
               qc.z, qb.z, qt.z, h.hold[0].handle, h2.hold[0].handle);
    }
    {
        // h17: the Humvee's measured geometry, two hands closing 0.45 m ahead of the eye, 0.30 m under it, 0.15 m to each side (the handles taken there),
        // then moved as those handles go with the gun 25 degrees each way and 10 up and down: the solve puts the gun there (the owner's "the gun where the
        // hands put its handles"); one hand alone the same; hands closed under the chin, near the axis, turn it no more than twice their own bearing.
        float worstTwo = 0.0f, worstOne = 0.0f, chinRatio = 0.0f, chinTurn = 0.0f;
        const float yaw0 = -2.8486f, pitch0 = -0.017f;
        Body body;
        body.ring = ring, body.yaw = yaw0, body.have = true;
        const V3 eye = EyeAt(body, humvee);
        for (int hands = 1; hands <= 2; ++hands)
            for (float dy = -25.0f; dy <= 25.0f; dy += 5.0f)
                for (float dp = -10.0f; dp <= 10.0f; dp += 5.0f) {
                    Geometry g = humvee;
                    Holds h;
                    HandsNow n;
                    for (int i = 0; i < 2; ++i) {
                        n.at[i] = eye + Turn(yaw0, {i == 0 ? 0.15f : -0.15f, -0.30f, 0.45f});
                        n.tracked[i] = true;
                        n.squeezed[i] = i < hands;
                        g.handle[i] = HandleFromHand(g, ring, n.at[i], yaw0, pitch0);
                    }
                    HoldRules rules;
                    rules.own = true;
                    HoldStep(h, n, g, ring, yaw0, pitch0, yaw0, rules);
                    const float yaw1 = yaw0 + dy * kDeg, pitch1 = pitch0 + dp * kDeg;
                    for (int i = 0; i < 2; ++i)
                        n.at[i] = HandleAt(g, ring, i, yaw1, pitch1);
                    HoldStep(h, n, g, ring, yaw0, pitch0, yaw0, rules);
                    float yaw = yaw0, pitch = pitch0;
                    for (int k = 0; k < 6; ++k)  // (a frame's solve from the last answer, as the runtime does)
                        Solve(g, ring, h, n.at, yaw, pitch);
                    const float off = Deg(std::fabs(Wrap(yaw - yaw1)) + std::fabs(pitch - pitch1));
                    (hands == 2 ? worstTwo : worstOne) = std::fmax(hands == 2 ? worstTwo : worstOne, off);
                }
        {
            // Hands under the chin: 0.10 m ahead of the eye (0.07 behind the axis), moved 3 cm sideways.
            Geometry g = humvee;
            Holds h;
            HandsNow n;
            for (int i = 0; i < 2; ++i) {
                n.at[i] = eye + Turn(yaw0, {i == 0 ? 0.04f : -0.04f, -0.25f, 0.10f});
                n.tracked[i] = n.squeezed[i] = true;
                g.handle[i] = HandleFromHand(g, ring, n.at[i], yaw0, pitch0);
            }
            HoldRules rules;
            rules.own = true;
            HoldStep(h, n, g, ring, yaw0, pitch0, yaw0, rules);
            const V3 side = Turn(yaw0, {0.03f, 0.0f, 0.0f});
            for (int i = 0; i < 2; ++i)
                n.at[i] = n.at[i] + side;
            HoldStep(h, n, g, ring, yaw0, pitch0, yaw0, rules);
            float yaw = yaw0, pitch = pitch0;
            for (int k = 0; k < 6; ++k)
                Solve(g, ring, h, n.at, yaw, pitch);
            const V3 mid = (n.at[0] + n.at[1]) * 0.5f - side;
            const float bearing = std::atan2(0.03f, Length(V3{mid.x - ring.x, 0.0f, mid.z - ring.z}) + 1e-3f);  // (the hands' own turn about the axis, at most)
            chinTurn = Deg(Wrap(yaw - yaw0));
            chinRatio = std::fabs(Wrap(yaw - yaw0)) / std::fmax(bearing, 1e-4f);
        }
        // (the hands moved 3 cm to the body's left, behind the axis: the gun turns left as the hands went, the game's yaw growing turning right)
        Report("h17", "the Humvee's geometry, the handles taken where the hands close: two hands, or one, put the gun where they carry the handles (25 degrees each "
                      "way, 10 up and down); hands closed under the chin, behind the axis, turn it their way, at most twice their bearing",
               geo && worstTwo < 0.05f && worstOne < 0.05f && chinTurn < 0.0f && chinRatio > 0.2f && chinRatio <= 2.0f,
               "worst: two hands %.4f, one %.4f degrees; under the chin, moved 3 cm left: the gun %.2f degrees (%.2f times their bearing)", worstTwo, worstOne,
               chinTurn, chinRatio);
    }
}

// ------------------------------------------------------------------ a: steering by angle against a simulated turret ------------------------------------------------------------------

// The turret's answer to the mouse as Uprising's run measured it (R5): each count turns it perCount degrees, at most clip counts a frame taken, the
// counts showing delayFrames frames on (the camera's first turn 1-3 frames after the move) and settling with a time constant (85% within 0.05 s of the
// move, all of it in 0.1-0.2 s), no momentum; the pitch held between its stops.
struct AngleTurret {
    float perCount = 0.1083f;
    float sign = 1.0f;
    int delayFrames = 1;
    float settle = 0.015f;
    int clip = 110;
    bool limited = false;
    float lo = -28.6f, hi = 30.8f;
    bool deaf = false;
    float angle = 0.0f, aim = 0.0f;
    std::deque<int> queue;
    void Frame(int counts, float dt) {
        queue.push_back(std::max(-clip, std::min(clip, counts)));
        while (static_cast<int>(queue.size()) > delayFrames) {
            const int c = queue.front();
            queue.pop_front();
            if (!deaf)
                aim += sign * static_cast<float>(c) * perCount;
        }
        if (limited)
            aim = std::max(lo, std::min(hi, aim));
        angle += (aim - angle) * (1.0f - std::exp(-dt / settle));
        if (limited)
            angle = std::max(lo, std::min(hi, angle));
    }
};

// The rows the law is given: the run's (or off from the turret's truth).
AngleRows RowsOf(const AngleTurret& t, float perCountScale = 1.0f, float sign = 1.0f) {
    AngleRows r;
    r.perCount = 0.1083f * perCountScale;
    r.delay = 0.045f;
    r.sign = sign;
    if (t.limited)
        r.lo = -28.6f, r.hi = 30.8f;
    return r;
}

struct ARun {
    float overshoot = 0.0f;   // past the goal the way it was going (degrees)
    float settle = -1.0f;     // seconds to within 0.15 degrees of the goal for good (-1 never)
    float finalError = 0.0f;
    int mostCounts = 0;
    SteerStop stop = SteerStop::kNone;
    float stoppedAt = -1.0f;
    float sentWhenNot = 0.0f;
    float sentAfterStop = 0.0f;
    float excursion = 0.0f;   // the furthest the angle went from its start
    float wrongWay = 0.0f;    // the furthest against the goal's way
    int stopsFound = 0;
    float gain = 1.0f;
    float rms = 0.0f, worst = 0.0f;  // the error from rmsFrom on
    int flips = 0;            // a frame's counts the other way from the last frame's that sent any
};

template <class Target, class Allowed>
ARun SteerAngle(AngleTurret t, const AngleRows& rows, Target target, Allowed allowed, float seconds, float fps, bool wrap, float rmsFrom = 1e9f,
                const AngleRules& rules = AngleRules{}) {
    ARun r;
    AngleAxis s;
    const float dt = 1.0f / fps;
    const float goal = target(1e9);
    const float from = t.angle;
    double settledAt = -1.0;
    double sum = 0.0;
    int counted = 0, lastSign = 0;
    for (int f = 0; f < static_cast<int>(seconds * fps); ++f) {
        const double now = f * dt;
        const bool ok = allowed(now);
        const AngleOut o = AngleStep(s, rows, target(now), t.angle, now, wrap, ok, rules);
        if (!ok && o.counts)
            r.sentWhenNot += static_cast<float>(std::abs(o.counts));
        if (r.stop != SteerStop::kNone)
            r.sentAfterStop += static_cast<float>(std::abs(o.counts));
        if (o.counts) {
            const int sign = o.counts > 0 ? 1 : -1;
            if (lastSign && sign != lastSign)
                ++r.flips;
            lastSign = sign;
        }
        r.mostCounts = std::max(r.mostCounts, std::abs(o.counts));
        t.Frame(o.counts, dt);
        const float err = goal - t.angle;
        const float dir = goal - from > 0.0f ? 1.0f : -1.0f;
        r.overshoot = std::fmax(r.overshoot, -err * dir);
        r.excursion = std::fmax(r.excursion, std::fabs(t.angle - from));
        r.wrongWay = std::fmax(r.wrongWay, -(t.angle - from) * dir);
        if (std::fabs(err) < 0.15f) {
            if (settledAt < 0.0)
                settledAt = now + dt;
        } else {
            settledAt = -1.0;
        }
        if (now >= rmsFrom) {
            const float e = target(now + dt) - t.angle;
            sum += e * e;
            ++counted;
            r.worst = std::fmax(r.worst, std::fabs(e));
        }
        r.finalError = err;
        if (s.stop != SteerStop::kNone && r.stop == SteerStop::kNone)
            r.stop = s.stop, r.stoppedAt = static_cast<float>(now);
    }
    r.settle = static_cast<float>(settledAt);
    r.stopsFound = s.stopsFound;
    r.gain = s.gain;
    r.rms = counted ? static_cast<float>(std::sqrt(sum / counted)) : 0.0f;
    return r;
}

void AngleLaw() {
    {
        // a1: the rows from the gun's alone: the Humvee's yaw 0.1083 degrees a count, its delay 0.045 s, a count right turning it right; its pitch 0.105, a
        // count down putting the nose down, its stops; the truck refused (unmeasured); an AngleRows not filled refused by the law itself.
        AngleRows y, p, truck;
        const bool got = AngleRowsOf(kGuns[1], 0, y) && AngleRowsOf(kGuns[1], 1, p);
        AngleAxis s;
        const AngleOut unfilled = AngleStep(s, AngleRows{}, 5.0f, 0.0f, 0.0, true, true);
        Report("a1", "the angle law's rows from the gun's alone: the Humvee's yaw and pitch as R5 measured them; the truck refused; an unfilled row refused by the law",
               got && y.perCount == 0.1083f && y.delay == 0.045f && y.sign == 1.0f && std::isinf(y.lo) && p.perCount == 0.105f && p.sign == -1.0f && p.lo == -28.6f &&
                   p.hi == 30.8f && !AngleRowsOf(kGuns[0], 0, truck) && unfilled.refused && unfilled.counts == 0,
               "yaw %.4f a count, delay %.3f, sign %+.0f; pitch %.3f, sign %+.0f, stops %.1f %.1f; the truck %s", y.perCount, y.delay, y.sign, p.perCount, p.sign, p.lo,
               p.hi, AngleRowsOf(kGuns[0], 0, truck) ? "TAKEN" : "refused");
    }
    {
        // a2: steps of 2, 10, 30 and 90 degrees against a grid of turrets (the counts shown 0 to 2 frames on, settling in 5 to 30 ms, 72 and 90 frames a
        // second), the rows as measured: each settles to within 0.15 degrees, no overshoot past 0.25, no guard's stop.
        int runs = 0, bad = 0;
        float worstOver = 0.0f, worstSettle = 0.0f;
        char worstCase[160] = "";
        for (float step : {2.0f, 10.0f, 30.0f, 90.0f})
            for (int delay = 0; delay <= 2; ++delay)
                for (float settle : {0.005f, 0.015f, 0.03f})
                    for (float fps : {72.0f, 90.0f}) {
                        AngleTurret t;
                        t.delayFrames = delay, t.settle = settle;
                        const ARun r = SteerAngle(t, RowsOf(t), StepTo(step), Always(), 3.0f, fps, true);
                        ++runs;
                        const float most = step <= 30.0f ? 0.6f : 1.2f;
                        const bool fine = r.stop == SteerStop::kNone && r.settle >= 0.0f && r.settle <= most && r.overshoot < 0.25f && std::fabs(r.finalError) < 0.15f;
                        if (!fine) {
                            ++bad;
                            std::snprintf(worstCase, sizeof(worstCase), "step %.0f delay %d settle %.3f fps %.0f: settle %.2f over %.2f final %.3f stop %d", step, delay,
                                          settle, fps, r.settle, r.overshoot, r.finalError, static_cast<int>(r.stop));
                        }
                        worstOver = std::fmax(worstOver, r.overshoot);
                        worstSettle = std::fmax(worstSettle, r.settle);
                    }
        Report("a2", "steps of 2 to 90 degrees, the counts shown 0-2 frames on, settling in 5-30 ms: each settles within 0.15 degrees, overshoot under 0.25, no stop",
               bad == 0, "%d runs, %d bad; worst overshoot %.3f degrees, slowest settle %.2f s%s%s", runs, bad, worstOver, worstSettle, bad ? "; " : "", worstCase);
    }
    {
        // a3: another player's degrees a count (the vehicle mouse sensitivity): the turret 0.4, 0.7, 1.5 and 2.5 times the row's. A 20-degree step, then a
        // sweep of 20 each way: no stop, settled, the degrees a count learned to within 15% of the truth, the sweep followed.
        bool ok = true;
        char said[400] = "";
        for (float truth : {0.4f, 0.7f, 1.5f, 2.5f}) {
            AngleTurret t;
            t.perCount = 0.1083f * truth;
            const auto target = [](double now) { return now < 1.5 ? 20.0f : 20.0f + 20.0f * static_cast<float>(std::sin(2.0 * 3.14159265 * (now - 1.5) / 8.0)); };
            const ARun r = SteerAngle(t, RowsOf(t), target, Always(), 10.0f, 72.0f, true, 7.0f);
            const bool fine = r.stop == SteerStop::kNone && std::fabs(r.gain / truth - 1.0f) < 0.15f && r.rms < 0.8f;
            ok = ok && fine;
            std::snprintf(said + std::strlen(said), sizeof(said) - std::strlen(said), "%s%.1fx: learned %.2f, sweep rms %.2f worst %.2f, overshoot %.1f%s",
                          said[0] ? "; " : "", truth, r.gain, r.rms, r.worst, r.overshoot, fine ? "" : " BAD");
        }
        Report("a3", "another player's degrees a count (0.4 to 2.5 times the row's): no stop, the degrees a count learned within 15%, the sweep followed", ok, "%s", said);
    }
    {
        // a4: the hands' sweep, 25 degrees each way in 8 s (at most 19.6 degrees a second; the rows as measured, the counts shown two frames on and settling
        // in 15 ms): followed as close as the turret's own delay lets anything follow (0.04-0.06 s: at most a degree and a bit), the rows' degrees a count
        // kept (nothing learned from a window's own alignment error).
        AngleTurret t;
        const auto target = [](double now) { return 25.0f * static_cast<float>(std::sin(2.0 * 3.14159265 * now / 8.0)); };
        const ARun r = SteerAngle(t, RowsOf(t), target, Always(), 12.0f, 72.0f, true, 1.0f);
        Report("a4", "a sweep of 25 degrees each way in 8 s: followed within the turret's own delay (under 1.2 degrees, 0.7 rms), no stop, the degrees a count kept",
               r.stop == SteerStop::kNone && r.rms < 0.7f && r.worst < 1.2f && std::fabs(r.gain - 1.0f) < 0.02f, "rms %.3f, worst %.3f degrees; degrees a count x%.3f",
               r.rms, r.worst, r.gain);
    }
    {
        // a5: a wrong sign (the game's vertical invert switched, or a row's sign wrong), the yaw's and the pitch's: stopped within 0.4 s, at most 3 degrees the
        // wrong way, nothing sent after.
        AngleTurret yaw;
        yaw.sign = -1.0f;
        AngleTurret pitch;
        pitch.limited = true, pitch.sign = -1.0f;
        const ARun a = SteerAngle(yaw, RowsOf(yaw), StepTo(10.0f), Always(), 2.0f, 72.0f, true);
        AngleRows pr = RowsOf(pitch);
        const ARun b = SteerAngle(pitch, pr, StepTo(8.0f), Always(), 2.0f, 72.0f, false);
        const ARun c = SteerAngle(yaw, RowsOf(yaw), StepTo(1.5f), Always(), 2.0f, 72.0f, true);  // (a small first move)
        Report("a5", "a wrong sign: the yaw, the pitch, a small first move: stopped within 0.4 s, at most 3 degrees the wrong way, nothing sent after",
               a.stop == SteerStop::kWrongWay && a.stoppedAt < 0.4f && a.wrongWay <= 3.0f && a.sentAfterStop == 0.0f && b.stop == SteerStop::kWrongWay &&
                   b.stoppedAt < 0.4f && b.wrongWay <= 3.0f && b.sentAfterStop == 0.0f && c.stop == SteerStop::kWrongWay && c.wrongWay <= 3.0f,
               "yaw at %.2f s, %.2f the wrong way; pitch at %.2f s, %.2f; a 1.5-degree move: %s at %.2f s, %.2f", a.stoppedAt, a.wrongWay, b.stoppedAt, b.wrongWay,
               SteerStopName(c.stop), c.stoppedAt, c.wrongWay);
    }
    {
        // a6: a game not reading the mouse (its window took the counts elsewhere, a stale read): stopped within a second as no answer, nothing sent after.
        AngleTurret t;
        t.deaf = true;
        const ARun r = SteerAngle(t, RowsOf(t), StepTo(10.0f), Always(), 3.0f, 72.0f, true);
        Report("a6", "a game not answering: stopped within a second as no answer, nothing sent after", r.stop == SteerStop::kNoAnswer && r.stoppedAt < 1.0f &&
                                                                                                       r.sentAfterStop == 0.0f,
               "%s at %.2f s", SteerStopName(r.stop), r.stoppedAt);
    }
    {
        // a7: the pitch's stop short of its row (the true one at 25 degrees, the row's 30.8; the truck on a slope): a stop found where the turret stands,
        // never a fault, nothing sent into it after; and pushing into the row's own stop the same.
        AngleTurret t;
        t.limited = true, t.hi = 25.0f;
        AngleAxis s;
        const AngleRows rows = RowsOf(t);
        int sentAfterFind = 0;
        bool found = false;
        for (int f = 0; f < 72 * 4; ++f) {
            const AngleOut o = AngleStep(s, rows, 29.0f, t.angle, f / 72.0, false, true);
            if (found)
                sentAfterFind += std::abs(o.counts);
            found = found || s.stopsFound > 0;
            t.Frame(o.counts, 1.0f / 72.0f);
        }
        Report("a7", "the pitch's stop met short of its row: found where the turret stands, never a fault; nothing sent into it after", s.stop == SteerStop::kNone &&
                                                                                                                                     s.stopsFound >= 1 && sentAfterFind <= 2 &&
                                                                                                                                     std::fabs(s.foundHi - 25.0f) < 0.3f,
               "stops found %d at %.2f; %d counts sent after; stop %s", s.stopsFound, s.foundHi, sentAfterFind, SteerStopName(s.stop));
    }
    {
        // a8: nothing sent while not allowed; a gap under the deadband sends nothing; a target creeping 0.02 degrees a frame is followed with the counts
        // never sent the other way (no hunt).
        AngleTurret t;
        const ARun a = SteerAngle(t, RowsOf(t), StepTo(10.0f), [](double) { return false; }, 1.0f, 72.0f, true);
        const ARun b = SteerAngle(t, RowsOf(t), StepTo(0.05f), Always(), 1.0f, 72.0f, true);
        const ARun c = SteerAngle(t, RowsOf(t), [](double now) { return 0.02f * 72.0f * static_cast<float>(now); }, Always(), 4.0f, 72.0f, true, 2.5f);
        Report("a8", "nothing sent while not allowed, nor for a gap under the deadband; a creeping target followed with no count sent the other way",
               a.sentWhenNot == 0.0f && a.excursion == 0.0f && b.mostCounts == 0 && c.flips == 0 && c.worst < 0.3f && c.stop == SteerStop::kNone,
               "not allowed: %.0f counts; 0.05 degrees: %d counts at most; creeping: %d flips, worst %.3f", a.sentWhenNot, b.mostCounts, c.flips, c.worst);
    }
    {
        // a9: a big step never sends more than a frame takes (100 counts: the run's 110 on the yaw, 100 whole on the pitch).
        AngleTurret t;
        const ARun r = SteerAngle(t, RowsOf(t), StepTo(60.0f), Always(), 2.0f, 72.0f, true);
        Report("a9", "a 60-degree step: never more than 100 counts a frame, settled", r.mostCounts <= 100 && r.settle > 0.0f && r.stop == SteerStop::kNone,
               "%d counts at most, settled at %.2f s", r.mostCounts, r.settle);
    }
    {
        // a10: the seat's steering by angle: a guard's stop on either axis ends both and puts the seat back as before (the next SeatStep), nothing sent after.
        SeatRules angle;
        angle.need = kNeedMatch | kNeedView;
        angle.way = kNeedAngle;
        angle.built = true;
        Seat seat;
        CameraNow c;
        c.fresh = true;
        c.yaw = -2.8486f, c.pitch = -0.017f;
        c.place = {126.490f, 62.092f, -67.974f};
        OnFootAt(seat, kAtPrompt, 0.0, kGuns, kGunCount, angle);
        for (int f = 0; f < 600; ++f)
            SeatStep(seat, Read(true, 1, kHumveeName), c, f / 60.0, kGuns, kGunCount, angle);
        const State on = seat.state;
        SeatAngles a;
        const bool rows = AngleRowsOf(kGuns[1], 0, a.rows[0]) && AngleRowsOf(kGuns[1], 1, a.rows[1]);
        double stoppedAt = -1.0;
        int sentAfter = 0;
        bool otherAfter = true;
        for (int f = 0; f < 72 * 3; ++f) {  // (the camera never moving: the turret deaf)
            const double now = 10.0 + f / 72.0;
            SeatStep(seat, Read(true, 1, kHumveeName), c, now, kGuns, kGunCount, angle);
            const SeatAngleOut o = SeatAngleSteer(seat, a, c.yaw + 8.0f * kDeg, c.pitch + 3.0f * kDeg, c, now, true);
            if (stoppedAt >= 0.0) {
                sentAfter += std::abs(o.counts[0]) + std::abs(o.counts[1]);
                otherAfter = otherAfter && seat.state == State::kOtherSeat;
            }
            if (o.stopped && stoppedAt < 0.0)
                stoppedAt = now - 10.0;
        }
        Report("a10", "on the Humvee's seat, a guard's stop ends both axes' steering by angle and puts the seat back as before, nothing sent after",
               on == State::kGun && rows && stoppedAt > 0.0 && stoppedAt < 1.5 && sentAfter == 0 && otherAfter, "stopped at %.2f s, %d counts after, %s after",
               stoppedAt, sentAfter, otherAfter ? "another seat" : "NOT another seat");
    }
    {
        // a11: the stick's turn in the seat: the on-foot 266 degrees a second cut to the seat's own 90 on the Humvee (its eye 0.17 m from the axis: the
        // eye's speed no limit), to 68 on a truck whose eye stands 0.63 m from its post (0.75 m/s); "mountturn 45" 45; no frame time, no turn.
        Geometry humvee, truck = TestGeometry(0);
        GeometryOf(kGuns[1], humvee, false);
        const float dt = 1.0f / 72.0f, stick = 266.0f * kDeg * dt;
        const float h = Deg(SeatTurn(stick, dt, humvee)) / dt, t = Deg(SeatTurn(stick, dt, truck)) / dt, slow = Deg(SeatTurn(stick, dt, humvee, 45.0f)) / dt;
        const float small = Deg(SeatTurn(30.0f * kDeg * dt, dt, humvee)) / dt, none = SeatTurn(stick, 0.0f, humvee), back = Deg(SeatTurn(-stick, dt, humvee)) / dt;
        Report("a11", "the stick in the seat: 266 degrees a second cut to the seat's 90 (the Humvee), to the eye's 0.75 m/s on a 0.63 m arm (68), mountturn's 45; "
                      "slower turns as they are",
               std::fabs(h - 90.0f) < 0.01f && std::fabs(t - 68.0f) < 0.5f && std::fabs(slow - 45.0f) < 0.01f && std::fabs(small - 30.0f) < 0.01f && none == 0.0f &&
                   std::fabs(back + 90.0f) < 0.01f,
               "the Humvee %.1f, the truck %.1f, mountturn 45 %.1f, 30 asked %.1f, left %.1f degrees a second", h, t, slow, small, back);
    }
    {
        // a12: no false stop: the degrees a count 0.5 to 2 times the row's, the counts shown 0-2 frames on, settling in 5-40 ms, 60 and 90 frames a second; a
        // step, a sweep, a hand going back and forth 5 degrees every 0.4 s, and a hand holding still with tremor (0.1 degree).
        int runs = 0, stops = 0;
        char said[200] = "";
        for (float truth : {0.5f, 0.8f, 1.25f, 2.0f})
            for (int delay = 0; delay <= 2; ++delay)
                for (float settle : {0.005f, 0.02f, 0.04f})
                    for (float fps : {60.0f, 90.0f})
                        for (int pattern = 0; pattern < 4; ++pattern) {
                            AngleTurret t;
                            t.perCount = 0.1083f * truth, t.delayFrames = delay, t.settle = settle;
                            const auto target = [pattern](double now) {
                                switch (pattern) {
                                case 0: return 15.0f;
                                case 1: return 25.0f * static_cast<float>(std::sin(2.0 * 3.14159265 * now / 6.0));
                                case 2: return (static_cast<int>(now / 0.4) % 2) ? 5.0f : -5.0f;
                                default: return 0.1f * static_cast<float>(std::sin(now * 37.0) + std::sin(now * 23.0));
                                }
                            };
                            const ARun r = SteerAngle(t, RowsOf(t), target, Always(), 6.0f, fps, true);
                            ++runs;
                            if (r.stop != SteerStop::kNone) {
                                ++stops;
                                std::snprintf(said, sizeof(said), "%.2fx delay %d settle %.3f fps %.0f pattern %d: %s at %.2f s", truth, delay, settle, fps, pattern,
                                              SteerStopName(r.stop), r.stoppedAt);
                            }
                        }
        Report("a12", "no false stop: the degrees a count 0.5-2 times the row's, the counts 0-2 frames late, settling 5-40 ms, steps, sweeps, back and forth, tremor",
               stops == 0, "%d of %d runs stopped%s%s", stops, runs, stops ? "; " : "", said);
    }
    {
        // a13: the review of lane-mount50-1202, its second and seventh findings: the game's camera stale for 0.28 s in the middle of a sweep (the hands 20
        // degrees over 2 s from the Humvee's rest at yaw -163.21, each way; the turret as R5 measured it, its counts shown two frames on): CameraNow not
        // fresh, its angles 0 as src/mountseat.cpp leaves them. Nothing sent and nothing judged while it's stale, no stop, and once it's back the turret
        // goes on from where it stands: never further off the hands than their own move meanwhile and the turret's lag (under 5 degrees), settled after.
        // The law before the fix (the 0s taken as a reading) shown failing: a false stop, or a swing of tens of degrees.
        struct Got {
            bool stopped = false;
            int sentStale = 0;
            float worstAfter = 0.0f, finalOff = 0.0f;
        };
        const auto run = [](float way, bool old) {
            Got g;
            Seat seat;
            seat.state = State::kGun;
            SeatAngles a;
            AngleRowsOf(kGuns[1], 0, a.rows[0]);
            AngleRowsOf(kGuns[1], 1, a.rows[1]);
            AngleTurret yaw, pitch;
            yaw.delayFrames = 2;
            yaw.angle = yaw.aim = -163.21f;
            pitch.delayFrames = 2, pitch.limited = true, pitch.sign = -1.0f;
            pitch.angle = pitch.aim = -1.0f;
            const float dt = 1.0f / 72.0f;
            for (int f = 0; f < 72 * 4; ++f) {
                const double now = f * dt;
                const float t = static_cast<float>(now);
                const float target = -163.21f + way * 20.0f * Clamp(t / 2.0f, 0.0f, 1.0f);
                const bool stale = t >= 1.0f && t < 1.28f;
                CameraNow c;
                c.fresh = !stale;
                if (!stale)
                    c.yaw = yaw.angle * kDeg, c.pitch = pitch.angle * kDeg;
                SeatAngleOut o;
                if (old) {
                    // (SeatAngleSteer before the fix: AngleStep given the stale camera's 0s as a reading, only held off from sending)
                    const bool on = seat.state == State::kGun && seat.stopped == SteerStop::kNone && c.fresh;
                    const float targets[2] = {target, -1.0f}, games[2] = {c.yaw / kDeg, c.pitch / kDeg};
                    for (int i = 0; i < 2; ++i)
                        o.counts[i] = AngleStep(a.axis[i], a.rows[i], targets[i], games[i], now, i == 0, on).counts;
                    for (int i = 0; i < 2; ++i)
                        if (a.axis[i].stop != SteerStop::kNone)
                            StopSteering(seat, i, a.axis[i].stop);
                    if (seat.stopped != SteerStop::kNone)
                        o.counts[0] = o.counts[1] = 0;
                } else {
                    o = SeatAngleSteer(seat, a, target * kDeg, -1.0f * kDeg, c, now, true);
                }
                if (stale)
                    g.sentStale += std::abs(o.counts[0]) + std::abs(o.counts[1]);
                yaw.Frame(o.counts[0], dt);
                pitch.Frame(o.counts[1], dt);
                const float off = std::fabs(WrapDegrees(yaw.angle - target));
                if (t >= 1.28f)
                    g.worstAfter = std::fmax(g.worstAfter, off);
                g.finalOff = off;
            }
            g.stopped = seat.stopped != SteerStop::kNone;
            return g;
        };
        const Got left = run(-1.0f, false), right = run(1.0f, false), oldLeft = run(-1.0f, true), oldRight = run(1.0f, true);
        const auto fine = [](const Got& g) { return !g.stopped && g.sentStale == 0 && g.worstAfter < 5.0f && g.finalOff < 0.2f; };
        const auto broken = [](const Got& g) { return g.stopped || g.worstAfter > 20.0f; };
        Report("a13", "a stale camera for 0.28 s mid-sweep, each way: nothing sent or judged while it's stale, no stop, never past 5 degrees off after, settled; the "
                      "old law (its 0s a reading) shown failing",
               fine(left) && fine(right) && broken(oldLeft) && broken(oldRight),
               "left: %s, %d sent stale, worst after %.2f, final %.3f; right: %s, %d, %.2f, %.3f; the old law: left %s (worst %.1f), right %s (worst %.1f)",
               left.stopped ? "STOPPED" : "no stop", left.sentStale, left.worstAfter, left.finalOff, right.stopped ? "STOPPED" : "no stop", right.sentStale,
               right.worstAfter, right.finalOff, oldLeft.stopped ? "stopped" : "no stop", oldLeft.worstAfter, oldRight.stopped ? "stopped" : "no stop",
               oldRight.worstAfter);
    }
}

// ------------------------------------------------------------------ e2: the Humvee end to end ------------------------------------------------------------------

void EndToEndHumvee() {
    // The Humvee's shipped rows: the body at the climb-in's end, two hands closing 0.45 m ahead of the eye, 0.30 m under it, 0.15 m to each side (the
    // handles taken there), then carrying the handles as the gun would go 25 degrees each way in 8 s and 8 up and down in 5 s for 10 s, then holding
    // still: the hands' target (Solve, the smoothing) steered by angle against the turret as R5 measured it (its camera = the gun). During the sweep the
    // turret within 2.5 degrees of the hands' gun; after it, settled within 0.2.
    Geometry g;
    const bool geo = GeometryOf(kGuns[1], g, false);
    SeatAngles a;
    const bool rows = AngleRowsOf(kGuns[1], 0, a.rows[0]) && AngleRowsOf(kGuns[1], 1, a.rows[1]);
    Body body;
    CameraNow c0;
    c0.fresh = true;
    c0.yaw = -2.8486f, c0.pitch = -0.017f;
    c0.place = CameraAt(g, {126.532f, 62.115f, -68.154f}, c0.yaw, c0.pitch);
    BodyAtClimbEnd(body, g, c0);
    AngleTurret yaw, pitch;
    yaw.angle = yaw.aim = c0.yaw / kDeg;
    pitch.angle = pitch.aim = c0.pitch / kDeg;
    pitch.limited = true, pitch.sign = -1.0f;
    const V3 eye = EyeAt(body, g);
    HandsNow n;
    for (int i = 0; i < 2; ++i) {
        n.at[i] = eye + Turn(body.yaw, {i == 0 ? 0.15f : -0.15f, -0.30f, 0.45f});
        n.tracked[i] = n.squeezed[i] = true;
        g.handle[i] = HandleFromHand(g, body.ring, n.at[i], c0.yaw, c0.pitch);
    }
    const Geometry sweep = g;  // (the handles as taken, for the script)
    Holds holds;
    HoldRules hr;
    hr.own = true;
    Smooth sy, sp;
    float answerYaw = c0.yaw, answerPitch = c0.pitch;
    float worstSweep = 0.0f, finalOff = 0.0f;
    Seat seat;
    seat.state = State::kGun;
    const float dt = 1.0f / 72.0f;
    for (int f = 0; f < 72 * 13; ++f) {
        const double now = f * dt;
        const float t = static_cast<float>(now);
        const float wantYaw = c0.yaw + (t < 10.0f ? 25.0f * kDeg * std::sin(2.0f * kPi * t / 8.0f) : 25.0f * kDeg * std::sin(2.0f * kPi * 10.0f / 8.0f));
        const float wantPitch = c0.pitch + (t < 10.0f ? 8.0f * kDeg * std::sin(2.0f * kPi * t / 5.0f) : 0.0f);
        for (int i = 0; i < 2; ++i)
            n.at[i] = HandleAt(sweep, body.ring, i, wantYaw, wantPitch);
        CameraNow c;
        c.fresh = true;
        c.yaw = yaw.angle * kDeg, c.pitch = pitch.angle * kDeg;
        HoldStep(holds, n, g, body.ring, c.yaw, c.pitch, body.yaw, hr);
        Solve(g, body.ring, holds, n.at, answerYaw, answerPitch);
        const float ty = SmoothStep(sy, answerYaw, f ? dt : 0.0f, true), tp = SmoothStep(sp, answerPitch, f ? dt : 0.0f, false);
        const SeatAngleOut o = SeatAngleSteer(seat, a, ty, tp, c, now, true);
        yaw.Frame(o.counts[0], dt);
        pitch.Frame(o.counts[1], dt);
        const float off = std::fabs(WrapDegrees(yaw.angle - wantYaw / kDeg)) + std::fabs(pitch.angle - wantPitch / kDeg);
        if (t > 1.0f && t < 10.0f)
            worstSweep = std::fmax(worstSweep, off);
        finalOff = off;
    }
    Report("e2", "the Humvee's shipped rows end to end: two hands carry the handles taken where they closed, 25 degrees each way and 8 up and down; the turret, "
                 "steered by angle, follows within 2.5 degrees and settles within 0.2",
           geo && rows && body.have && worstSweep < 2.5f && finalOff < 0.2f && seat.stopped == SteerStop::kNone, "worst during the sweep %.2f degrees, after it %.3f",
           worstSweep, finalOff);
}

// ------------------------------------------------------------------ p: the plain fixes ------------------------------------------------------------------

void PlainFixes() {
    {
        // p1: the reader's question for every seat (seatread::InVehicle): on foot no; a seat whose vehicle the player controls (his +0x3D8 the vehicle, as
        // R3 measured: the gunner's, the jet's rear seat's), with its entry read or not: yes; a ride where he keeps his own soldier (+0x3D0 the vehicle,
        // +0x3D8 the soldier: Rock's ride, The Great Destroyer's police car, the review of lane-mount50-1202's first finding), +0x3D8 not readable, attached
        // to the soldier itself, the player gone: no. And the state's question (ControlsVehicle) held as the seat is through a read missed.
        const seatread::Layout l = MadeLayout();
        seatread::TypeCache cache;
        const auto in = [&](int entry, bool vehicle, bool controls, void (*spoil)(Image&)) {
            Image m = MadeImage(entry, "anything", vehicle, controls);
            if (spoil)
                spoil(m);
            return seatread::InVehicle(seatread::Read(m, kBase, l, cache));
        };
        const bool foot = in(0, false, true, nullptr), gunner = in(1, true, true, nullptr), passenger = in(0, true, true, nullptr);
        const bool ride = in(1, true, false, nullptr), rideBack = in(0, true, false, nullptr);
        const bool unreadable = in(1, true, true, [](Image& m) { m.W32(kPlayer + seatread::kPlayerSoldier, 0); });  // (+0x3D8 null: no controlled)
        const bool noEntry = in(1, true, true, [](Image& m) { m.W32(kPlayer + 0x3E4, 0xFFFFFFFFu); });
        const bool self = in(0, true, true, [](Image& m) { m.W32(kPlayer + 0x3E0, kSoldier); });
        const bool gone = in(1, true, true, [](Image& m) { m.W32(0x1F100000 + seatread::kLocalPlayer, 0); });
        Seat s;
        SeatRules rules;
        CameraNow still;
        still.fresh = true;
        SeatStep(s, Read(true, 1, nullptr, true), still, 1.0, kGuns, kGunCount, rules);
        const bool seated = ControlsVehicle(s);
        SeatStep(s, SeatRead{}, still, 1.1, kGuns, kGunCount, rules);  // (a read missed 0.1 s: held)
        const bool held = ControlsVehicle(s);
        SeatStep(s, Read(true, 1, nullptr, false), still, 1.2, kGuns, kGunCount, rules);
        const bool keeps = ControlsVehicle(s);
        SeatStep(s, Read(false, -1, nullptr), still, 1.3, kGuns, kGunCount, rules);
        const bool walked = ControlsVehicle(s);
        Report("p1", "the plain fixes' question: a seat whose vehicle the player controls yes (the gunner's, a passenger's, no entry read); a ride keeping his "
                     "soldier, +0x3D8 null, the soldier itself, no player, on foot: no; held through a read missed",
               !foot && gunner && passenger && !ride && !rideBack && !unreadable && noEntry && !self && !gone && seated && held && !keeps && !walked,
               "on foot %d, gunner %d, passenger %d, a ride keeping his soldier %d (entry 0: %d), +0x3D8 null %d, no entry %d, the soldier %d, no player "
               "%d; the state: seated %d, a read missed %d, his soldier back at +0x3D8 %d, on foot %d",
               foot, gunner, passenger, ride, rideBack, unreadable, noEntry, self, gone, seated, held, keeps, walked);
    }
    {
        // p2: the plain fixes wired, read from this folder's sources (from the worktree; the project's folder reads main's, which skips them until they're
        // merged): aim.cpp's nudge (Proves), its view tilt (TiltView) and its search's start (Targets) shut in a vehicle's seat; input.cpp's pose read
        // never of the vehicle in a seat (WatchPoseFrame returns before poseread::Read), OnFootOf's seat, the stick's stance quiet in any seat;
        // xr_runtime.cpp's seat read before the pose's. Behind weapon.txt "seatfix 1", off without its line (the review of lane-mount50-1202, its sixth
        // finding): mountseat.cpp's InVehicle only with the switch and in a seat the player controls; skin.cpp's word, off with the file gone; and its
        // "mounttest" line taken away stopping the seat's test (its eighth).
        const std::string seatH = ReadSource("src\\mountseat.h"), aim = ReadSource("src\\aim.cpp"), input = ReadSource("src\\input.cpp"),
                          runtime = ReadSource("src\\xr_runtime.cpp"), seatCpp = ReadSource("src\\mountseat.cpp"), skin = ReadSource("src\\skin.cpp");
        if (seatH.empty() || aim.empty() || input.empty() || runtime.empty() || seatCpp.empty() || skin.empty()) {
            Skip("p2", "src\\ not read here (run from the project's folder or the worktree)");
        } else if (seatH.find("bool InVehicle();") == std::string::npos) {
            Skip("p2", "the sources here are from before the seats' plain fixes (main before their merge): run it from the folder it was built from");
        } else if (ReadSource("src\\mountgun.h").find("enum class FixSeats") == std::string::npos) {
            Skip("p2", "the sources here are from before seatfix's seats (main before lane-seat4-1202's merge): run it from the folder it was built from");
        } else {
            const auto has = [](const std::string& text, const char* what) { return text.find(what) != std::string::npos; };
            const size_t seatBranch = input.find("    g_poseSeated = mountseat::InVehicle();\n    if (g_poseSeated) {"),
                         poseRead = input.find("    g_pose = poseread::Read(PoseReader(), g_poseBase, soldier);");
            const bool aimOk = has(aim, "    if (mountseat::Quiet(mountgun::kLookSearch) || mountseat::InVehicle())\n        return Proof::kBusy;") &&
                               has(aim, "    if (mountseat::Quiet(mountgun::kLookSearch) || mountseat::InVehicle())\n        return;") &&
                               has(aim, "if (soldier && !inVehicle && !g_searching.load()");
            const bool inputOk = seatBranch != std::string::npos && poseRead != std::string::npos && seatBranch < poseRead &&
                                 has(input, "    if (g_poseProved == PoseProved::kYes && g_poseSeated)\n        return 0;") &&
                                 has(input, "const bool stanceQuiet = mountseat::Quiet(mountgun::kStance) || mountseat::InVehicle();") &&
                                 has(input, "    case poseread::Miss::kSoldierType: return 0;");
            const size_t frame = runtime.find("    mountseat::Frame();\n    input::WatchPose();");
            // (Since the review of lane-seat4-1202, its second and fourth findings: without its line, or with the file gone, only in the seat told by its
            // vehicle's measured name, the Humvee's; "seatfix 1" every seat whose vehicle the player controls; "seatfix 0" none: mountgun::FixSeat, p4.)
            const bool switchOk = has(seatCpp, "std::atomic<int> g_seatFix{static_cast<int>(mountgun::FixSeats::kOff)};") &&
                                  has(seatCpp, "    const bool fixes = mountgun::FixSeat(g_seat, fixSeats);\n    g_inVehicle.store(fixes, std::memory_order_relaxed);") &&
                                  has(skin, "        if (const char* sf = weaponwords::WordAt(line, \"seatfix\")) {\n            seatFix = 1;") &&
                                  has(skin, "    int seatFix = -1; ") &&
                                  has(skin, "    mountseat::SetSeatFix(seatFix < 0    ? mountgun::FixSeats::kNamed\n"
                                            "                          : seatFix != 0 ? mountgun::FixSeats::kEvery\n"
                                            "                                         : mountgun::FixSeats::kOff);") &&
                                  has(skin, "        mountseat::SetSeatFix(mountgun::FixSeats::kNamed);") &&
                                  has(skin, "    if (!sawMountTest)\n        mountseat::StartTest(0.0f, false);");
            Report("p2", "the plain fixes wired: no nudge, no view tilt, no search in a vehicle's seat; the pose never read from the vehicle; the stick's stance quiet "
                         "in any seat; the seat read before the pose; without weapon.txt's line only in the Humvee's seat (seatfix 1 every seat the player "
                         "controls, seatfix 0 none)",
                   aimOk && inputOk && frame != std::string::npos && switchOk, "aim.cpp %s; input.cpp %s; xr_runtime.cpp's order %s; the switch %s",
                   aimOk ? "wired" : "NOT", inputOk ? "wired" : "NOT", frame != std::string::npos ? "the seat first" : "NOT",
                   switchOk ? "seatfix, the Humvee's seat without its line" : "NOT AS IT SHOULD BE");
        }
    }
}

// ------------------------------------------------------------------ v: the gunner's arms, each eye's ------------------------------------------------------------------
// src/seatbody.h as skin.cpp's SeatBody runs it (weapon.txt "seatarms"; docs/research/mounted_gun.md 14): the game's own first-person views of the gunner,
// made at one place for both eyes' passes, moved to each eye's own place.

// A camera's rows (right, up, back: right-handed, as the player's camera's are) looking along yaw and pitch (the game's sense: mountgun::Forward), rolled.
void RowsLooking(float yaw, float pitch, float roll, float rows[9]) {
    const V3 forward = Forward(yaw, pitch);
    const V3 back = forward * -1.0f;
    V3 up0 = {0.0f, 1.0f, 0.0f};
    up0 = up0 - forward * Dot(up0, forward);
    up0 = up0 * (1.0f / Length(up0));
    const V3 right0 = {up0.y * back.z - up0.z * back.y, up0.z * back.x - up0.x * back.z, up0.x * back.y - up0.y * back.x};
    const float c = std::cos(roll), s = std::sin(roll);
    const V3 right = right0 * c + up0 * s, up = up0 * c - right0 * s;
    const V3 r[3] = {right, up, back};
    for (int i = 0; i < 3; ++i)
        rows[3 * i] = r[i].x, rows[3 * i + 1] = r[i].y, rows[3 * i + 2] = r[i].z;
}

// The game's per-view constants as it uploads them (352 bytes; viewturn.h's layout): filler, the view of a camera with rows at eye (the arms' space or the
// world), the projection (the picture's 105.9 degrees, square, the game's 6 cm near plane, the depth along the back row), the view-projection, the one for
// points less the eye, the eye.
constexpr int kPerViewFloats = viewturn::kPerViewBytes / 4;
void MakePerView(float* f, const float rows[9], const double eye[3], unsigned seed) {
    for (int i = 0; i < kPerViewFloats; ++i)
        f[i] = static_cast<float>(((seed * 2654435761u + i * 40503u) % 1000u) / 250.0 - 2.0);
    float* view = f + viewturn::kViewAt;
    float* p = f + viewturn::kProjectionAt;
    for (int r = 0; r < 3; ++r) {
        for (int i = 0; i < 3; ++i)
            view[4 * r + i] = rows[3 * r + i];
        view[4 * r + 3] = static_cast<float>(-(rows[3 * r] * eye[0] + rows[3 * r + 1] * eye[1] + rows[3 * r + 2] * eye[2]));
    }
    view[12] = view[13] = view[14] = 0.0f;
    view[15] = 1.0f;
    for (int i = 0; i < 16; ++i)
        p[i] = 0.0f;
    p[0] = p[5] = 0.75519f;  // (1 / tan of 52.95 degrees: the session's dump)
    p[10] = -1.0005f, p[11] = -0.06003f, p[14] = -1.0f;
    viewturn::Mul4(p, view, f + viewturn::kViewProjectionAt);
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 3; ++c)
            f[viewturn::kFromEyeAt + 4 * r + c] = p[4 * r] * view[c] + p[4 * r + 1] * view[4 + c] + p[4 * r + 2] * view[8 + c];
        f[viewturn::kFromEyeAt + 4 * r + 3] = p[4 * r + 3];
    }
    for (int i = 0; i < 3; ++i)
        f[viewturn::kEyeAt + i] = static_cast<float>(eye[i]);
}
// The weapon camera's view-projection in the world as the game uploads it in the seat (80 bytes; the body lock's measure in the climb-in's frames, the same
// 6 a frame: "widened here from 55.0 degrees", never "at the game's for the FOV fix"): the game's 55 degrees up (kGameUp) and, across, the 2:1 window's
// shape (kGameAcross: what that measure leaves, it seems; the seat's first one is dumped to know it) or each half of it (across kGameUp and an offset of
// +-1 along the forward: the same measure leaves that too). In double, then floats, as the game's are; the depth as the per-view constants'.
const float kGameUp = 1.0f / std::tan(27.5f * kDeg), kGameAcross = 0.5f * kGameUp, kPictureScale = 0.75519f;
void MakeWeaponVp(float* w, const float rows[9], const double eye[3], float across = kGameAcross, float up = kGameUp, float offset = 0.0f) {
    const double p[16] = {across, 0.0, offset, 0.0, 0.0, up, 0.0, 0.0, 0.0, 0.0, -1.0005, -0.06003, 0.0, 0.0, -1.0, 0.0};
    double view[16] = {};
    for (int r = 0; r < 3; ++r) {
        for (int i = 0; i < 3; ++i)
            view[4 * r + i] = rows[3 * r + i];
        view[4 * r + 3] = -(rows[3 * r] * eye[0] + rows[3 * r + 1] * eye[1] + rows[3 * r + 2] * eye[2]);
    }
    view[15] = 1.0;
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            w[4 * r + c] = static_cast<float>(p[4 * r] * view[c] + p[4 * r + 1] * view[4 + c] + p[4 * r + 2] * view[8 + c] + p[4 * r + 3] * view[12 + c]);
    for (int i = 16; i < 20; ++i)
        w[i] = 0.25f * i;
}
// The view-projection alone (80 bytes), in the world, at the picture's field of view (a main view's).
void MakeWorldVp(float* w, const float rows[9], const double eye[3]) {
    float f[kPerViewFloats];
    MakePerView(f, rows, eye, 7);
    for (int i = 0; i < 16; ++i)
        w[i] = f[viewturn::kViewProjectionAt + i];
    for (int i = 16; i < 20; ++i)
        w[i] = 0.25f * i;
}
// Where a point lands across an eye's picture 2400 pixels wide, through a view-projection (in double: the world's points are 100 m out).
double PixelX(const float* vp, const double x[3]) {
    double c[4];
    for (int r = 0; r < 4; ++r)
        c[r] = vp[4 * r] * x[0] + vp[4 * r + 1] * x[1] + vp[4 * r + 2] * x[2] + vp[4 * r + 3];
    return (c[0] / c[3] + 1.0) * 0.5 * 2400.0;
}
bool SameFloats(const float* a, const float* b, int n) {
    return std::memcmp(a, b, n * sizeof(float)) == 0;
}
float MostApart(const float* a, const float* b, int n) {
    float most = 0.0f;
    for (int i = 0; i < n; ++i)
        most = std::max(most, std::fabs(a[i] - b[i]));
    return most;
}

// The session's seat at pass a (yaw 72, the head 30 degrees down): a build's cameras as views.cpp makes them, the eyes 64 mm apart, the game's own camera
// 7.7 cm ahead of their middle (the eye's arm taken off) and 1 cm down; the arms' space's origin 125, 60, -69.
struct SeatScene {
    seatbody::Build build;
    double origin[3] = {125.0, 60.0, -69.0};
    double middle[3] = {};
};
SeatScene MakeSeatScene(float headYaw = 72.0f * kDeg, float headPitch = -30.0f * kDeg) {
    SeatScene sc;
    RowsLooking(headYaw, headPitch, 0.0f, sc.build.rows);
    const double mid[3] = {126.4903, 62.0917, -67.9741};
    const V3 ahead = Forward(headYaw, 0.0f);
    for (int i = 0; i < 3; ++i) {
        sc.middle[i] = mid[i];
        sc.build.eye[0][i] = mid[i] - 0.032 * sc.build.rows[i];
        sc.build.eye[1][i] = mid[i] + 0.032 * sc.build.rows[i];
    }
    sc.build.game[0] = mid[0] + 0.077 * ahead.x, sc.build.game[1] = mid[1] - 0.01, sc.build.game[2] = mid[2] + 0.077 * ahead.z;
    sc.build.have = true;
    return sc;
}
void ArmsEye(const SeatScene& sc, const double world[3], double out[3]) {
    for (int i = 0; i < 3; ++i)
        out[i] = world[i] - sc.origin[i];
}

void SeatViews() {
    using seatbody::Source;
    using seatbody::Verdict;
    const SeatScene sc = MakeSeatScene();
    {
        // v1: which place of a build a view was made from: each of the four in the arms' space (less whole metres, the origin found), and in the world; 5 mm
        // off any: none; on the other side of a whole metre (an origin of -69 against a place at -67.97: the axis's own rounding).
        bool ok = true;
        std::string said;
        const double* places[4] = {sc.build.eye[0], sc.build.eye[1], sc.middle, sc.build.game};
        const Source want[4] = {Source::kView0, Source::kView1, Source::kMiddle, Source::kGame};
        for (int k = 0; k < 4; ++k) {
            double armsEye[3], origin[3] = {}, residual = 0.0;
            ArmsEye(sc, places[k], armsEye);
            const Source s = seatbody::SourceOf(armsEye, sc.build, true, origin, &residual);
            double worldOrigin[3] = {9, 9, 9};
            const Source w = seatbody::SourceOf(places[k], sc.build, false, worldOrigin);
            ok = ok && s == want[k] && origin[0] == sc.origin[0] && origin[1] == sc.origin[1] && origin[2] == sc.origin[2] && residual < 1e-9 && w == want[k] &&
                 worldOrigin[0] == 0.0 && worldOrigin[1] == 0.0 && worldOrigin[2] == 0.0;
            said += std::string(said.empty() ? "" : ", ") + seatbody::SourceName(s);
        }
        double off[3] = {sc.middle[0] + 0.005, sc.middle[1], sc.middle[2]}, armsOff[3], origin[3] = {}, residual = 0.0;
        ArmsEye(sc, off, armsOff);
        const Source none = seatbody::SourceOf(armsOff, sc.build, true, origin, &residual);
        Report("v1", "a view's place told: the first view's eye, the second's, their middle, the game's camera, in the arms' space less whole metres (the origin "
                     "found) and in the world; 5 mm off them all: none",
               ok && none == Source::kNone && residual > 0.0045 && residual < 0.0055, "%s; 5 mm off: %s (%.1f mm)", said.c_str(), seatbody::SourceName(none),
               residual * 1000.0);
    }
    {
        // v2: the defect's view (the game's own, at the eyes' middle, both passes alike) moved in each pass to its own eye: the same, number for number, as
        // the game would make it from that eye (the view, the view-projection, the one for points less the eye, the eye at +320), its projection and the
        // rest as they came. And from the game's camera, the same.
        double fromMiddle[3], eye0[3], eye1[3], fromGame[3];
        ArmsEye(sc, sc.middle, fromMiddle);
        ArmsEye(sc, sc.build.eye[0], eye0);
        ArmsEye(sc, sc.build.eye[1], eye1);
        ArmsEye(sc, sc.build.game, fromGame);
        float most = 0.0f;
        bool verdicts = true, kept = true;
        std::string said;
        for (const double* from : {fromMiddle, fromGame})
            for (int pass = 0; pass < 2; ++pass) {
                float f[kPerViewFloats], want[kPerViewFloats], was[kPerViewFloats];
                MakePerView(f, sc.build.rows, from, 3);
                std::memcpy(was, f, sizeof(was));
                MakePerView(want, sc.build.rows, pass == 0 ? eye0 : eye1, 3);
                seatbody::Passes passes;
                seatbody::BeginFrame(passes, 1);
                const seatbody::Placed p = seatbody::PlacePerView(f, &sc.build, 1, pass, passes, true);
                verdicts = verdicts && p.verdict == Verdict::kMoved && p.view == pass && p.origin[0] == 125.0 && p.origin[2] == -69.0;
                for (int at : {viewturn::kViewAt, viewturn::kViewProjectionAt, viewturn::kFromEyeAt})
                    most = std::max(most, MostApart(f + at, want + at, 16));
                most = std::max(most, MostApart(f + viewturn::kEyeAt, want + viewturn::kEyeAt, 3));
                // (untouched: the filler before the view, the projection, the one for points less the eye and what follows it, the eye's fourth number and the rest)
                kept = kept && SameFloats(f, was, viewturn::kViewAt) && SameFloats(f + viewturn::kProjectionAt, was + viewturn::kProjectionAt, 16) &&
                       SameFloats(f + viewturn::kFromEyeAt, was + viewturn::kFromEyeAt, viewturn::kEyeAt - viewturn::kFromEyeAt) &&
                       f[viewturn::kEyeAt + 3] == was[viewturn::kEyeAt + 3] &&
                       SameFloats(f + viewturn::kEyeAt + 4, was + viewturn::kEyeAt + 4, kPerViewFloats - viewturn::kEyeAt - 4);
                char line[96];
                std::snprintf(line, sizeof(line), "%s%s pass %d %.1f mm", said.empty() ? "" : "; ", from == fromMiddle ? "middle" : "game", pass,
                              1000.0 * std::sqrt(p.moved[0] * p.moved[0] + p.moved[1] * p.moved[1] + p.moved[2] * p.moved[2]));
                said += line;
            }
        Report("v2", "the game's view from the eyes' middle, or from its own camera, moved in each pass to that pass's eye: as the game would make it from that eye "
                     "(the view, both view-projections, the eye), the projection and the rest untouched",
               verdicts && most < 2e-5f && kept, "%s; the most any number is off the eye's own %.2g; the rest %s", said.c_str(), most, kept ? "untouched" : "CHANGED");
    }
    {
        // v3: the session's defect and its fix in pixels: a point on the right forearm (0.45 m ahead of the head, 0.25 m down, 0.10 m right) and one on the
        // right spade grip beside it (the world's: drawn with each eye's own main view). As the game draws the arms (one view for both passes) the forearm
        // has no depth (0 px between the eyes: the session's 0.0 px against the grip's -117.9); moved to each eye, the forearm's shift between the eyes is the
        // world's at the same point, to a twentieth of a pixel, and against the grip's as far as their depths differ.
        const V3 ahead = Forward(72.0f * kDeg, -30.0f * kDeg);
        double forearm[3], grip[3];
        const float* r = sc.build.rows;
        for (int i = 0; i < 3; ++i) {
            const double at = sc.middle[i] + 0.45 * (i == 0 ? ahead.x : i == 1 ? ahead.y : ahead.z) - 0.25 * r[3 + i] + 0.10 * r[i];
            forearm[i] = at;
            grip[i] = at + 0.05 * (i == 0 ? ahead.x : i == 1 ? ahead.y : ahead.z) + 0.03 * r[3 + i];
        }
        double armsForearm[3], fromMiddle[3];
        ArmsEye(sc, forearm, armsForearm);
        ArmsEye(sc, sc.middle, fromMiddle);
        float flat[kPerViewFloats], placed[2][kPerViewFloats], main[2][kPerViewFloats];
        MakePerView(flat, sc.build.rows, fromMiddle, 5);
        seatbody::Passes passes;
        seatbody::BeginFrame(passes, 1);
        for (int pass = 0; pass < 2; ++pass) {
            std::memcpy(placed[pass], flat, sizeof(flat));
            seatbody::PlacePerView(placed[pass], &sc.build, 1, pass, passes, true);
            MakePerView(main[pass], sc.build.rows, sc.build.eye[pass], 9);  // (each eye's main view, in the world)
        }
        const double before = PixelX(flat + viewturn::kViewProjectionAt, armsForearm) - PixelX(flat + viewturn::kViewProjectionAt, armsForearm);
        const double after = PixelX(placed[1] + viewturn::kViewProjectionAt, armsForearm) - PixelX(placed[0] + viewturn::kViewProjectionAt, armsForearm);
        const double world = PixelX(main[1] + viewturn::kViewProjectionAt, forearm) - PixelX(main[0] + viewturn::kViewProjectionAt, forearm);
        const double gripShift = PixelX(main[1] + viewturn::kViewProjectionAt, grip) - PixelX(main[0] + viewturn::kViewProjectionAt, grip);
        // Each eye's own picture of the forearm where the world puts it: as the game draws it, half the shift off in each (the session's fists ~50 px off).
        const double leftOff = PixelX(flat + viewturn::kViewProjectionAt, armsForearm) - PixelX(main[0] + viewturn::kViewProjectionAt, forearm);
        const double leftFixed = PixelX(placed[0] + viewturn::kViewProjectionAt, armsForearm) - PixelX(main[0] + viewturn::kViewProjectionAt, forearm);
        Report("v3", "the forearm between the eyes: as the game draws it 0 px (no depth: the session's 0.0 px against the grip's -117.9); each eye's own: the "
                     "world's shift at that point, and the grip's beside it as near",
               before == 0.0 && std::fabs(after - world) < 0.05 && world < -50.0 && std::fabs(after - gripShift) < 15.0 && std::fabs(leftOff) > 20.0 &&
                   std::fabs(leftFixed) < 0.05,
               "as drawn %.2f px, each eye's %.2f px, the world's there %.2f px, the grip's %.2f px; the left eye's forearm off the world's place: as drawn %.1f "
               "px, each eye's %.3f px",
               before, after, world, gripShift, leftOff, leftFixed);
    }
    {
        // v4: left exactly as the game made it (bit for bit): a camera at the gunner's place looking up (a reflection's face) and one looking behind
        // (another camera's: more than 60 degrees from the build's forward), a view 0.42 m off every place (past kNear; its nearest place and origin said
        // all the same: R6's), a pass not known, "seatarms 2" (said, not moved), a view already at its pass's eye, a main view (the world, at an eye's place:
        // its pass noted), a view in the world from the eyes' middle, bytes that aren't per-view constants. (Before lane-seat4-1202 a view of rows 2 degrees
        // off the build's or 6 mm off every place was left here too: the owner's defect. Both are moved now: w1-w4.) The review of lane-seat4-1202, its
        // third finding: a view 0.72 m above the eyes' middle (0.27 m off the game's camera place less whole metres, its whole metres a metre out: it would
        // have been moved a metre off its eye) and a mirrored camera at the gunner's place (its hand the other: its rows never put on it) left too.
        double fromMiddle[3], fromFar[3], eye1[3], fromFar72[3];
        ArmsEye(sc, sc.middle, fromMiddle);
        const double farAt[3] = {sc.middle[0], sc.middle[1] + 0.42, sc.middle[2]}, farAt72[3] = {sc.middle[0], sc.middle[1] + 0.72, sc.middle[2]};
        ArmsEye(sc, farAt, fromFar);
        ArmsEye(sc, farAt72, fromFar72);
        ArmsEye(sc, sc.build.eye[1], eye1);
        float upward[9], behind[9], mirrored[9];
        RowsLooking(72.0f * kDeg, 80.0f * kDeg, 0.0f, upward);
        RowsLooking(252.0f * kDeg, -30.0f * kDeg, 0.0f, behind);
        for (int i = 0; i < 9; ++i)
            mirrored[i] = i < 3 ? -sc.build.rows[i] : sc.build.rows[i];  // (its right the other way: a reflection's twin)
        struct Case {
            const char* name;
            const float* rows;
            const double* eye;
            int pass;
            bool place;
            Verdict want;
        };
        const Case cases[] = {
            {"a camera at the gunner's place looking up", upward, fromMiddle, 0, true, Verdict::kOtherRows},
            {"one looking behind", behind, fromMiddle, 0, true, Verdict::kOtherRows},
            {"0.42 m off every place", sc.build.rows, fromFar, 0, true, Verdict::kNoPlace},
            {"0.72 m above the eyes' middle", sc.build.rows, fromFar72, 0, true, Verdict::kNoPlace},
            {"a mirrored camera at the gunner's place", mirrored, fromMiddle, 0, true, Verdict::kOtherRows},
            {"its pass not known", sc.build.rows, fromMiddle, -1, true, Verdict::kNoPass},
            {"seatarms 2", sc.build.rows, fromMiddle, 1, false, Verdict::kWouldMove},
            {"at its pass's eye", sc.build.rows, eye1, 1, true, Verdict::kAtItsEye},
            {"a main view at the second eye", sc.build.rows, sc.build.eye[1], 1, true, Verdict::kMainView},
            {"a view in the world from the middle", sc.build.rows, sc.middle, 0, true, Verdict::kWorldLeft},
        };
        bool ok = true;
        std::string said;
        seatbody::Nearest farNearest;  // (the far case's nearest place all the same, the origin's whole metres, 0.42 m off: R6's origin)
        for (const Case& c : cases) {
            float f[kPerViewFloats], was[kPerViewFloats];
            MakePerView(f, c.rows, c.eye, 11);
            std::memcpy(was, f, sizeof(was));
            seatbody::Passes passes;
            seatbody::BeginFrame(passes, 1);
            const seatbody::Placed p = seatbody::PlacePerView(f, &sc.build, 1, c.pass, passes, c.place);
            const bool same = SameFloats(f, was, kPerViewFloats);
            ok = ok && p.verdict == c.want && same;
            if (c.eye == fromFar)
                farNearest = p.nearest;
            said += std::string(said.empty() ? "" : "; ") + c.name + ": " + seatbody::VerdictName(p.verdict) + (same ? "" : " (CHANGED)");
        }
        const bool nearestOk = farNearest.origin[0] == sc.origin[0] && farNearest.origin[1] == sc.origin[1] && farNearest.origin[2] == sc.origin[2] &&
                               farNearest.off > 0.415 && farNearest.off < 0.425;
        ok = ok && nearestOk;
        char nearLine[160];
        std::snprintf(nearLine, sizeof(nearLine), "; 0.42 m off: the nearest %s %.1f mm off, the origin (%.0f %.0f %.0f)", seatbody::SourceName(farNearest.source),
                      farNearest.off * 1000.0, farNearest.origin[0], farNearest.origin[1], farNearest.origin[2]);
        said += nearLine;
        float junk[kPerViewFloats], junkWas[kPerViewFloats];
        for (int i = 0; i < kPerViewFloats; ++i)
            junk[i] = static_cast<float>((i * 37) % 11) - 5.0f;
        std::memcpy(junkWas, junk, sizeof(junk));
        seatbody::Passes passes;
        const seatbody::Placed pj = seatbody::PlacePerView(junk, &sc.build, 1, 0, passes, true);
        ok = ok && pj.verdict == Verdict::kNotView && SameFloats(junk, junkWas, kPerViewFloats);
        Report("v4", "left bit for bit: another camera's (looking up, looking behind), 0.42 m off every place (its nearest place and origin said all the same), "
                     "0.72 m above the eyes' middle, a mirrored camera, its pass not known, seatarms 2, at its eye already, a main view, a view in the world "
                     "from the middle, not per-view constants",
               ok, "%s; not a view: %s", said.c_str(), seatbody::VerdictName(pj.verdict));
    }
    {
        // v5: the passes: which view each pass draws, from its own main views counted (two or more at one view's eye, more than twice the other's: the game
        // drawing the second view first, the body follows); the frame before's word first, kept through a pass's own opening; a pass mixed in a frame with
        // no word from the frame before, or both passes at one view: not told (nothing moved); two words that can't both be right not carried to the next
        // frame; nothing learned: the first pass the first view; a lone main view tells nothing (the second pass's own opening is the first view's).
        double fromMiddle[3];
        ArmsEye(sc, sc.middle, fromMiddle);
        const auto bodyView = [&](seatbody::Passes& passes, int pass) {
            float f[kPerViewFloats];
            MakePerView(f, sc.build.rows, fromMiddle, 13);
            const seatbody::Placed p = seatbody::PlacePerView(f, &sc.build, 1, pass, passes, true);
            return p.verdict == Verdict::kMoved ? p.view : p.verdict == Verdict::kNoPass ? -1 : -9;
        };
        const auto mainViews = [&](seatbody::Passes& passes, int pass, int view, int count) {
            bool all = true;
            for (int i = 0; i < count; ++i) {
                float f[kPerViewFloats];
                MakePerView(f, sc.build.rows, sc.build.eye[view], 17 + i);
                all = all && seatbody::PlacePerView(f, &sc.build, 1, pass, passes, true).verdict == Verdict::kMainView;
            }
            return all;
        };
        seatbody::Passes p;
        seatbody::BeginFrame(p, 1);
        const int inOrder0 = bodyView(p, 0), inOrder1 = bodyView(p, 1);
        seatbody::BeginFrame(p, 2);
        const bool m0 = mainViews(p, 0, 1, 3);  // (the first pass drawing the second view)
        const int swapped0 = bodyView(p, 0);
        const bool m1 = mainViews(p, 1, 0, 3);
        const int swapped1 = bodyView(p, 1);
        seatbody::BeginFrame(p, 3);
        mainViews(p, 0, 0, 1);  // (a lone main view at the other eye: the frame before's word stands)
        const int kept0 = bodyView(p, 0);
        mainViews(p, 1, 1, 1);
        const int kept1 = bodyView(p, 1);
        seatbody::BeginFrame(p, 4);  // (frame 3 too few to tell: no word carried)
        seatbody::BeginFrame(p, 5);
        mainViews(p, 0, 0, 2);
        mainViews(p, 0, 1, 2);
        const int mixed = bodyView(p, 0);
        seatbody::BeginFrame(p, 6);  // (frame 5's first pass mixed: no word)
        mainViews(p, 0, 0, 2);
        mainViews(p, 1, 0, 2);
        const int same0 = bodyView(p, 0), same1 = bodyView(p, 1);
        seatbody::BeginFrame(p, 7);  // (frame 6's two words at one view: both dropped, nothing carried)
        const bool dropped = p.lastWord[0] == -1 && p.lastWord[1] == -1;
        seatbody::BeginFrame(p, 8);
        mainViews(p, 1, 0, 1);  // (the second pass's lone main view at the first view's eye, its opening's leftover: tells nothing, in order still)
        const int lone0 = bodyView(p, 0), lone1 = bodyView(p, 1);
        Report("v5", "the passes: in order with nothing learned; the second view drawn first, followed; the frame before's word kept through a lone main view "
                     "at the other eye; mixed in a frame, or both passes one view: not told, nothing moved, nothing carried; a lone main view tells nothing",
               inOrder0 == 0 && inOrder1 == 1 && m0 && m1 && swapped0 == 1 && swapped1 == 0 && kept0 == 1 && kept1 == 0 && mixed == -1 && same0 == -1 &&
                   same1 == -1 && dropped && lone0 == 0 && lone1 == 1,
               "in order: %d %d; swapped: %d %d; kept: %d %d; mixed: %d; one view: %d %d, carried %s; a lone one: %d %d", inOrder0, inOrder1, swapped0, swapped1,
               kept0, kept1, mixed, same0, same1, dropped ? "nothing" : "SOMETHING", lone0, lone1);
    }
    {
        // v6: the 80-byte view-projections in the world as skin.cpp asks (place false: only counted, never moved; the review of lane-seat4-1202, its first
        // and fifth findings): at an eye's place with the build's rows a main one; the weapon camera's own from the game's camera place at the game's 55
        // degrees up told as the weapon camera's in each pass by its up row (to be moved to that pass's eye, said), its shape across the 2:1 window's or one
        // half's (an offset of 1); a light's 50 m up not the seat's; one at the gunner's place looking up another camera's; a reflection's cube face there, 90
        // degrees each way, at another field of view; the same with the FOV fix off (no scales); one in the arms' space counted. Every one left bit for bit,
        // and the scales read back (ScaleOf: across the window's shape, up the game's 55 degrees).
        const float scales[2] = {kGameUp, kPictureScale}, noScales[2] = {0.0f, 0.0f};
        float lightRows[9], upRows[9];
        RowsLooking(10.0f * kDeg, -80.0f * kDeg, 0.0f, lightRows);
        RowsLooking(72.0f * kDeg, 80.0f * kDeg, 0.0f, upRows);
        const double lightAt[3] = {sc.middle[0], sc.middle[1] + 50.0, sc.middle[2]};
        double armsAt[3];
        ArmsEye(sc, sc.build.game, armsAt);
        constexpr int kCases = 9;
        float vps[kCases][20];
        MakeWorldVp(vps[0], sc.build.rows, sc.build.eye[0]);
        MakeWeaponVp(vps[1], sc.build.rows, sc.build.game);
        MakeWeaponVp(vps[2], sc.build.rows, sc.build.game);
        MakeWeaponVp(vps[3], sc.build.rows, sc.build.game, kGameUp, kGameUp, 1.0f);
        MakeWeaponVp(vps[4], lightRows, lightAt);
        MakeWeaponVp(vps[5], upRows, sc.middle);
        MakeWeaponVp(vps[6], sc.build.rows, sc.build.game, 1.0f, 1.0f);
        MakeWeaponVp(vps[7], sc.build.rows, sc.build.game);
        MakeWeaponVp(vps[8], sc.build.rows, armsAt);
        struct Case {
            const char* name;
            int pass;
            const float* scales;
            Verdict want;
            int view;  // the view its pass draws, said (-1: none)
            bool otherFov, inArms;
        };
        const Case cases[kCases] = {
            {"a main one at an eye", 1, scales, Verdict::kMainView, -1, false, false},
            {"the weapon camera's (the window's shape) in the first pass", 0, scales, Verdict::kWouldMove, 0, false, false},
            {"in the second pass", 1, scales, Verdict::kWouldMove, 1, false, false},
            {"one half's shape", 0, scales, Verdict::kWouldMove, 0, false, false},
            {"a light's 50 m up", 0, scales, Verdict::kNotView, -1, false, false},
            {"one looking up", 0, scales, Verdict::kOtherRows, -1, false, false},
            {"a reflection's face 90 degrees wide", 0, scales, Verdict::kNotView, -1, true, false},
            {"the FOV fix off", 0, noScales, Verdict::kNotView, -1, true, false},
            {"in the arms' space", 0, scales, Verdict::kNotView, -1, false, true},
        };
        seatbody::Passes passes;
        seatbody::BeginFrame(passes, 1);
        bool ok = true;
        std::string said;
        for (int k = 0; k < kCases; ++k) {
            const Case& c = cases[k];
            float was[20];
            std::memcpy(was, vps[k], sizeof(was));
            const seatbody::Placed p = seatbody::PlaceViewProjection(vps[k], &sc.build, 1, c.pass, passes, false, c.scales, 2);
            const bool same = SameFloats(vps[k], was, 20);
            const bool fine = p.verdict == c.want && (c.view < 0 || p.view == c.view) && p.otherFov == c.otherFov && p.inArms == c.inArms && same;
            ok = ok && fine;
            said += std::string(said.empty() ? "" : "; ") + c.name + ": " +
                    (p.otherFov ? "at another field of view" : p.inArms ? "in the arms' space" : seatbody::VerdictName(p.verdict)) + (same ? "" : " (CHANGED)") +
                    (fine ? "" : " (NOT AS IT SHOULD BE)");
        }
        const double across = seatbody::ScaleOf(vps[1], 0), up = seatbody::ScaleOf(vps[1], 1), halfAcross = seatbody::ScaleOf(vps[3], 0);
        const bool scalesOk = std::fabs(across - kGameAcross) < 1e-4 && std::fabs(up - kGameUp) < 1e-4 && std::fabs(halfAcross - kGameUp) < 1e-4;
        Report("v6", "view-projections in the world as skin.cpp asks (never moved): a main one at an eye; the weapon camera's at the game's 55 degrees up "
                     "told in each pass by its up row (the 2:1 window's shape across or one half's); a light's, one looking up, a reflection's face 90 degrees "
                     "wide, one with the FOV fix off and one in the arms' space not told; every one left bit for bit; the scales read back",
               ok && scalesOk, "%s; the scales across %.4f (one half's %.4f) and up %.4f", said.c_str(), across, halfAcross, up);
    }
    {
        // v7: the newest build first: a frame drawn a build behind (its rows the older build's, the head turning) goes by that older build's eyes; a
        // still head's builds alike (rows the same, places moved a millimetre): the newest whose place fits.
        SeatScene older = MakeSeatScene(70.0f * kDeg, -30.0f * kDeg), newer = MakeSeatScene(72.0f * kDeg, -30.0f * kDeg);
        const seatbody::Build builds[2] = {newer.build, older.build};
        double fromOlder[3], olderEye1[3];
        ArmsEye(older, older.middle, fromOlder);
        ArmsEye(older, older.build.eye[1], olderEye1);
        float f[kPerViewFloats], want[kPerViewFloats];
        MakePerView(f, older.build.rows, fromOlder, 19);
        MakePerView(want, older.build.rows, olderEye1, 19);
        seatbody::Passes passes;
        seatbody::BeginFrame(passes, 1);
        const seatbody::Placed p = seatbody::PlacePerView(f, builds, 2, 1, passes, true);
        const float most = std::max(MostApart(f + viewturn::kViewAt, want + viewturn::kViewAt, 16),
                                    MostApart(f + viewturn::kViewProjectionAt, want + viewturn::kViewProjectionAt, 16));
        Report("v7", "a frame drawn a build behind goes by that build's eyes (its rows tell it)", p.verdict == Verdict::kMoved && p.build == 1 && most < 2e-5f,
               "%s, build %d (0 the newest), off the eye's own %.2g", seatbody::VerdictName(p.verdict), p.build, most);
    }
    {
        // v8: the time: a body view placed, 100000 times (skin.cpp runs it for each of the seat's per-view uploads: some 150 a frame).
        double fromMiddle[3];
        ArmsEye(sc, sc.middle, fromMiddle);
        float f[kPerViewFloats], base[kPerViewFloats];
        MakePerView(base, sc.build.rows, fromMiddle, 23);
        seatbody::Passes passes;
        seatbody::BeginFrame(passes, 1);
        double sink = 0.0;
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < 100000; ++i) {
            std::memcpy(f, base, sizeof(f));
            sink += seatbody::PlacePerView(f, &sc.build, 1, i & 1, passes, true).moved[0];
        }
        const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / 100000.0;
        // (and told by its place alone: the weapon camera's rows 0.4 degrees off the build's, made the build's view: the owner's case, four builds fresh)
        float rolled[9];
        RowsLooking(72.0f * kDeg, -30.0f * kDeg, 0.4f * kDeg, rolled);
        double fromGame[3];
        ArmsEye(sc, sc.build.game, fromGame);
        MakePerView(base, rolled, fromGame, 23);
        const seatbody::Build four[4] = {sc.build, sc.build, sc.build, sc.build};
        const auto t1 = std::chrono::steady_clock::now();
        for (int i = 0; i < 100000; ++i) {
            std::memcpy(f, base, sizeof(f));
            sink += seatbody::PlacePerView(f, four, 4, i & 1, passes, true).moved[0];
        }
        const double usPlace = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t1).count() / 100000.0;
        Report("v8", "the time a per-view upload takes in the seat", us < 5.0 && usPlace < 5.0 && std::isfinite(sink),
               "%.3f us an upload by its rows, %.3f by its place among four builds (some 70 a frame in the seat: %.0f us a frame at the most)", us, usPlace,
               std::max(us, usPlace) * 70.0);
    }
    {
        // v9: on foot nothing changes: the question mountseat's ArmsMode asks of the seat before the switch counts (mountgun::ControlsVehicle, as Frame
        // stores it): on foot no, a ride where the player keeps his own soldier no (Rock's, the police car), a seat read missed past a quarter second no;
        // the gunner's seat yes, held through a read missed a moment. With it no, ArmsMode is 0 whatever weapon.txt says (p3 reads that wiring).
        SeatRules rules;
        CameraNow still;
        still.fresh = true;
        Seat foot, ride, gunner, lost;
        SeatStep(foot, Read(false, -1, nullptr), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(ride, Read(true, 1, kHumveeName, false), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(gunner, Read(true, 1, kHumveeName, true), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(lost, Read(true, 1, kHumveeName, true), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(lost, SeatRead{}, still, 1.1, kGuns, kGunCount, rules);
        const bool held = ControlsVehicle(lost);
        SeatStep(lost, SeatRead{}, still, 1.4, kGuns, kGunCount, rules);
        Report("v9", "on foot nothing changes: the seat's question for seatarms (the player controls the vehicle) no on foot, in a ride keeping his soldier, a "
                     "read missed 0.4 s; yes in the gunner's seat, held through 0.1 s",
               !ControlsVehicle(foot) && !ControlsVehicle(ride) && ControlsVehicle(gunner) && held && !ControlsVehicle(lost),
               "on foot %d, a ride %d, the gunner's %d, a read missed 0.1 s %d, 0.4 s %d", ControlsVehicle(foot), ControlsVehicle(ride), ControlsVehicle(gunner),
               held, ControlsVehicle(lost));
    }
    {
        // v10: the game's own order in the seat (the second session's "Picture order" lines, all 40 of them: "F3N12N16F12N81 ... N68|N1F3n12n16F12n81 ...
        // n68/n"): each pass's two first-person views (F) among its main views, the second pass OPENING with one main view at the FIRST view's eye (the first
        // view's own passes over the left eye after its picture went out), and one main view after the second picture (no pass). Six frames: every body
        // view of both passes moved, each to its own pass's eye, from the first frame on (the review of lane-seat3-1202, its first finding: before, the
        // second pass's 12 were all left "its pass not known"); "seatarms 2" the same said, nothing changed. With three such leftovers (more than the
        // session ever saw): from the second frame on all moved; in the first, the second pass's left as the game made them, never moved to the wrong eye.
        double fromMiddle[3], eyes[2][3];
        ArmsEye(sc, sc.middle, fromMiddle);
        ArmsEye(sc, sc.build.eye[0], eyes[0]);
        ArmsEye(sc, sc.build.eye[1], eyes[1]);
        struct Run {
            int moved[2] = {}, notKnown[2] = {}, firstFrame[2] = {};
            int wrong = 0, other = 0, changed = 0;
            float most = 0.0f;
        };
        const auto run = [&](const char* const order[2], bool place) {
            Run r;
            seatbody::Passes passes;
            for (uint32_t frame = 1; frame <= 6; ++frame) {
                seatbody::BeginFrame(passes, frame);
                for (int pass = 0; pass < 2; ++pass)
                    for (const char* c = order[pass]; *c; ++c) {
                        float f[kPerViewFloats], was[kPerViewFloats];
                        if (*c != 'F') {
                            MakePerView(f, sc.build.rows, sc.build.eye[*c == 'L' ? 0 : 1], 31);
                            r.other += seatbody::PlacePerView(f, &sc.build, 1, pass, passes, place).verdict != Verdict::kMainView;
                            continue;
                        }
                        MakePerView(f, sc.build.rows, fromMiddle, 29);
                        std::memcpy(was, f, sizeof(was));
                        const seatbody::Placed p = seatbody::PlacePerView(f, &sc.build, 1, pass, passes, place);
                        if (p.verdict == (place ? Verdict::kMoved : Verdict::kWouldMove)) {
                            ++r.moved[pass];
                            r.firstFrame[pass] += frame == 1;
                            r.wrong += p.view != pass;
                        } else if (p.verdict == Verdict::kNoPass) {
                            ++r.notKnown[pass];
                        } else {
                            ++r.other;
                        }
                        if (p.verdict == Verdict::kMoved) {
                            float want[kPerViewFloats];
                            MakePerView(want, sc.build.rows, eyes[pass], 29);  // (as the game would make it from its own pass's eye)
                            r.most = std::max(r.most, std::max(MostApart(f + viewturn::kViewAt, want + viewturn::kViewAt, 16),
                                                               MostApart(f + viewturn::kViewProjectionAt, want + viewturn::kViewProjectionAt, 16)));
                        } else {
                            r.changed += !SameFloats(f, was, kPerViewFloats);
                        }
                    }
                float f[kPerViewFloats];
                MakePerView(f, sc.build.rows, sc.build.eye[1], 37);  // (after the second eye's picture: no pass)
                r.other += seatbody::PlacePerView(f, &sc.build, 1, -1, passes, place).verdict != Verdict::kMainView;
            }
            return r;
        };
        const char* const session[2] = {"FLLFLLLL", "LFRRFRRR"};
        const char* const three[2] = {"FLLFLLLL", "LLLFRRFRRR"};
        const Run a = run(session, true), b = run(session, false), c = run(three, true);
        const bool sessionOk = a.moved[0] == 12 && a.moved[1] == 12 && a.notKnown[0] == 0 && a.notKnown[1] == 0 && a.firstFrame[1] == 2 && a.wrong == 0 &&
                               a.other == 0 && a.changed == 0 && a.most < 2e-5f;
        const bool saidOk = b.moved[0] == 12 && b.moved[1] == 12 && b.wrong == 0 && b.other == 0 && b.changed == 0;
        const bool threeOk = c.moved[0] == 12 && c.moved[1] == 10 && c.notKnown[1] == 2 && c.firstFrame[1] == 0 && c.wrong == 0 && c.other == 0 &&
                             c.changed == 0;
        Report("v10", "the game's own order in the seat (the second pass opening with the first view's leftover main view): both passes' arms moved, each to "
                      "its own eye, from the first frame; seatarms 2 the same said; three leftovers: the first frame's second pass left as the game made it, "
                      "never to the wrong eye",
               sessionOk && saidOk && threeOk,
               "the session's order, 6 frames: the first pass %d moved (%d not known), the second %d (%d not known, %d in the first frame), %d to the wrong eye, "
               "%.2g off the eye's own; seatarms 2: %d and %d said, %d changed; three leftovers: %d and %d moved, %d not known (%d moved in the first frame), "
               "%d to the wrong eye, %d changed",
               a.moved[0], a.notKnown[0], a.moved[1], a.notKnown[1], a.firstFrame[1], a.wrong, a.most, b.moved[0], b.moved[1], b.changed, c.moved[0],
               c.moved[1], c.notKnown[1], c.firstFrame[1], c.wrong, c.changed);
    }
    {
        // v11: seatarms only in the seat it was proven for (the review of lane-seat3-1202, its fifth finding): mountgun::ArmsSeat, as mountseat.cpp's Frame
        // asks it with the shipped rows: the Humvee's gunner seat (entry 1, told by its vehicle's measured name, its moving-head check passed) yes;
        // Swordbreaker's truck's gunner seat (entry 1, the player controlling it, told by its own name from the game's data since 2026-12-02 but its check
        // not run: mounted_gun.md 18) and the jet's rear seat (entry 1, its own name, told for no gun) no, yes with "any"; on foot and a ride keeping his
        // soldier no, even with "any". The truck's seat, proven since 2026-12-03 (18.4), no longer says it is told but not proven (NamedNotProven).
        SeatRules rules;
        CameraNow still;
        still.fresh = true;
        Seat foot, ride, humvee, truck, jet;
        SeatStep(foot, Read(false, -1, nullptr), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(ride, Read(true, 1, kHumveeName, false), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(humvee, Read(true, 1, kHumveeName, true), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(truck, Read(true, 1, kTruckName, true), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(jet, Read(true, 1, "vehicles/f18_sp03/f16_sp_ride_Mesh", true), still, 1.0, kGuns, kGunCount, rules);
        const bool ok = !ArmsSeat(foot, false) && !ArmsSeat(foot, true) && !ArmsSeat(ride, false) && !ArmsSeat(ride, true) && ArmsSeat(humvee, false) &&
                        ArmsSeat(humvee, true) && ArmsSeat(truck, false) && ArmsSeat(truck, true) && !ArmsSeat(jet, false) && ArmsSeat(jet, true) &&
                        truck.told == Told::kByName && truck.seen == 0 && truck.proven && humvee.proven && jet.told == Told::kNo &&
                        !NamedNotProven(truck) && !NamedNotProven(humvee) && !NamedNotProven(jet) && !NamedNotProven(foot) && !NamedNotProven(ride);
        Report("v11", "seatarms only in the seat it was proven for: the Humvee's (told by its measured name, proven) and the truck's (told by its "
                      "name, proven 2026-12-03) yes; the jet's (told for no gun) no, yes with \"any\"; on foot and a ride keeping his soldier no, even with \"any\"; none "
                      "said told but not proven",
               ok, "on foot %d/%d, a ride %d/%d, the Humvee's %d/%d, the truck's %d/%d (told %s, proven %d), the jet's %d/%d (without/with any)",
               ArmsSeat(foot, false), ArmsSeat(foot, true), ArmsSeat(ride, false), ArmsSeat(ride, true), ArmsSeat(humvee, false), ArmsSeat(humvee, true),
               ArmsSeat(truck, false), ArmsSeat(truck, true), truck.told == Told::kByName ? "by name" : "NOT", truck.proven ? 1 : 0, ArmsSeat(jet, false),
               ArmsSeat(jet, true));
    }
    {
        // v13: Swordbreaker's truck told by its vehicle's name from the game's data (2026-12-02, mounted_gun.md 18) through a whole seat, frame by frame as
        // mountseat.cpp's Frame asks: the player walks up on foot, sits in the truck's gunner seat 30 s (its climb-in's camera not fresh at first, then
        // still), a read missed 0.1 s mid-seat, gets out. With the shipped rows: told by its name every seated frame, never proven, the gunner's arms and
        // the plain fixes never on without their words, on with "seatarms 1 any" / "seatfix 1" while seated, never on foot; another seat (as before)
        // throughout, the switch "mountgun" on or off. The same rows with the truck's seat marked proven (what its check passing changes, one word): on
        // without the words while seated, off on foot. The Humvee's seat unchanged by the truck's rows (told by its own name, proven).
        SeatRules rules;
        rules.need = kNeedMatch | kNeedView;
        rules.way = kNeedAngle;
        SeatRules built = rules;
        built.built = true;
        Gun provenTruck[2] = {kGuns[0], kGuns[1]};
        provenTruck[0].seatProven = true;
        CameraNow c;
        c.fresh = true;
        c.place = {-608.4f, 80.67f, -2091.8f};
        Seat shipped, shippedBuilt, flipped;
        int seated = 0, toldOk = 0, defaultOn = 0, testOn = 0, fixDefault = 0, fixTest = 0, otherSeat = 0, flippedOn = 0, flippedFix = 0, footOn = 0;
        for (int f = 0; f < 60 * 34; ++f) {
            const double t = f / 60.0;
            const bool in = t >= 2.0 && t < 32.0, missed = t >= 15.0 && t < 15.1;
            const SeatRead r = !in ? Read(false, -1, nullptr) : missed ? SeatRead{} : Read(true, 1, kTruckName, true);
            CameraNow cam = c;
            cam.fresh = !(in && t < 6.5);  // (the climb-in's own scene: no camera of the player's kind)
            SeatStep(shipped, r, cam, t, kGuns, kGunCount, rules);
            SeatStep(shippedBuilt, r, cam, t, kGuns, kGunCount, built);
            SeatStep(flipped, r, cam, t, provenTruck, 2, rules);
            if (in) {
                ++seated;
                toldOk += shipped.told == Told::kByName && shipped.seen == 0 && shipped.proven && !NamedNotProven(shipped) ? 1 : 0;
                defaultOn += ArmsSeat(shipped, false) ? 1 : 0;
                testOn += ArmsSeat(shipped, true) ? 1 : 0;
                fixDefault += FixSeat(shipped, FixSeats::kNamed) ? 1 : 0;
                fixTest += FixSeat(shipped, FixSeats::kEvery) ? 1 : 0;
                otherSeat += shipped.state == State::kOtherSeat && shippedBuilt.state == State::kOtherSeat && shippedBuilt.gun < 0 ? 1 : 0;
                flippedOn += ArmsSeat(flipped, false) && !NamedNotProven(flipped) ? 1 : 0;
                flippedFix += FixSeat(flipped, FixSeats::kNamed) ? 1 : 0;
            } else if (t >= 32.5) {
                footOn += ArmsSeat(shipped, true) || FixSeat(shipped, FixSeats::kEvery) || ArmsSeat(flipped, false) || FixSeat(flipped, FixSeats::kNamed) ? 1 : 0;
            }
        }
        Seat humvee;
        SeatStep(humvee, Read(true, 1, kHumveeName, true), c, 1.0, kGuns, kGunCount, rules);
        const bool ok = seated == 1800 && toldOk == seated && defaultOn == seated && testOn == seated && fixDefault == seated && fixTest == seated &&
                        otherSeat == seated && flippedOn == seated && flippedFix == seated && footOn == 0 && ArmsSeat(humvee, false) &&
                        FixSeat(humvee, FixSeats::kNamed) && humvee.seen == 1;
        Report("v13", "the truck's seat told by its name from the game's data through a whole seat: on by default since its proof (arms, fixes), on with the test words, "
                      "another seat throughout (mountgun on or off); marked proven, on by default; never on foot; the Humvee's as before",
               ok, "%d seated frames: told by name and proven %d, arms by default %d, with any %d, fixes by default %d, with seatfix 1 %d, another seat %d; "
                   "proven: arms %d, fixes %d; on foot after %d; the Humvee's arms %d fixes %d",
               seated, toldOk, defaultOn, testOn, fixDefault, fixTest, otherSeat, flippedOn, flippedFix, footOn, ArmsSeat(humvee, false) ? 1 : 0,
               FixSeat(humvee, FixSeats::kNamed) ? 1 : 0);
    }
    {
        // v12: the place proof's whole metres the seat's own (the review of lane-seat4-1202, its third finding; seatbody.h kSure, Passes::origin), one seat's
        // uploads in turn: a view 0.20 m above the game's camera place (past kSure: its whole metres could be the next metre's) left while the seat's are
        // not known; a gunner view at the place (the exact proof) moved, its whole metres the seat's; the 0.20 m one then moved (the same whole metres); one
        // 0.72 m above left even so (its whole metres a metre out); the vehicle a metre on (the arms' space's origin a metre over) a gunner view at the
        // place moved, the seat's whole metres with it; the 0.20 m one at the new metre moved.
        const double up20[3] = {sc.build.game[0], sc.build.game[1] + 0.20, sc.build.game[2]}, up72[3] = {sc.build.game[0], sc.build.game[1] + 0.72,
                                                                                                         sc.build.game[2]};
        double at[3], at20[3], at72[3], atMoved[3], at20Moved[3];
        ArmsEye(sc, sc.build.game, at);
        ArmsEye(sc, up20, at20);
        ArmsEye(sc, up72, at72);
        for (int i = 0; i < 3; ++i)
            atMoved[i] = at[i] - (i == 0 ? 1.0 : 0.0), at20Moved[i] = at20[i] - (i == 0 ? 1.0 : 0.0);  // (the origin a metre over along x)
        seatbody::Passes passes;
        seatbody::BeginFrame(passes, 1);
        struct Step {
            const char* name;
            const double* eye;
            Verdict want;
        };
        const Step steps[] = {
            {"0.20 m off, the whole metres not known", at20, Verdict::kNoPlace},
            {"at the place", at, Verdict::kMoved},
            {"0.20 m off, the seat's whole metres", at20, Verdict::kMoved},
            {"0.72 m off", at72, Verdict::kNoPlace},
            {"at the place, a metre on", atMoved, Verdict::kMoved},
            {"0.20 m off, a metre on", at20Moved, Verdict::kMoved},
        };
        bool ok = true;
        std::string said;
        double origins[6][3] = {};
        int k = 0;
        for (const Step& s : steps) {
            float f[kPerViewFloats], was[kPerViewFloats];
            MakePerView(f, sc.build.rows, s.eye, 29);
            std::memcpy(was, f, sizeof(was));
            const seatbody::Placed p = seatbody::PlacePerView(f, &sc.build, 1, 0, passes, true);
            std::memcpy(origins[k], passes.origin, sizeof(origins[k]));
            const bool changed = !SameFloats(f, was, kPerViewFloats);
            ok = ok && p.verdict == s.want && changed == (s.want == Verdict::kMoved);
            said += std::string(said.empty() ? "" : "; ") + s.name + ": " + seatbody::VerdictName(p.verdict);
            ++k;
        }
        const bool originsOk = origins[1][0] == sc.origin[0] && origins[1][1] == sc.origin[1] && origins[1][2] == sc.origin[2] &&
                               origins[3][0] == sc.origin[0] && origins[4][0] == sc.origin[0] + 1.0 && origins[5][0] == sc.origin[0] + 1.0 && passes.haveOrigin;
        Report("v12", "the place proof's whole metres the seat's own: 0.20 m off a place left till a view at a place gives them, moved after; 0.72 m off left "
                      "even so; a metre's change taken from a view at a place",
               ok && originsOk, "%s; the seat's origin x %.0f, then %.0f after the 0.72 m one, %.0f a metre on", said.c_str(), origins[1][0], origins[3][0],
               origins[5][0]);
    }
    {
        // p4: seatfix's seats (the review of lane-seat4-1202, its second and fourth findings): mountgun::FixSeat as mountseat.cpp's Frame asks it, with the
        // shipped rows. Without its line (kNamed) only the Humvee's gunner seat (told by its vehicle's measured name and proven, where the fixes were run
        // and felt); Swordbreaker's truck's gunner seat (told by its name since 2026-12-02, proven 2026-12-03) too; the jet's rear seat (told for no gun): never
        // run with the fixes, as before.
        // "seatfix 1" (kEvery) every seat he controls; "seatfix 0" none. On foot and in a ride keeping his soldier never.
        SeatRules rules;
        CameraNow still;
        still.fresh = true;
        Seat foot, ride, humvee, truck, jet;
        SeatStep(foot, Read(false, -1, nullptr), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(ride, Read(true, 1, kHumveeName, false), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(humvee, Read(true, 1, kHumveeName, true), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(truck, Read(true, 1, kTruckName, true), still, 1.0, kGuns, kGunCount, rules);
        SeatStep(jet, Read(true, 1, "vehicles/f18_sp03/f16_sp_ride_Mesh", true), still, 1.0, kGuns, kGunCount, rules);
        const FixSeats named = FixSeats::kNamed, every = FixSeats::kEvery, off = FixSeats::kOff;
        const bool ok = FixSeat(humvee, named) && FixSeat(truck, named) && !FixSeat(jet, named) && !FixSeat(ride, named) && !FixSeat(foot, named) &&
                        FixSeat(humvee, every) && FixSeat(truck, every) && FixSeat(jet, every) && !FixSeat(ride, every) && !FixSeat(foot, every) &&
                        !FixSeat(humvee, off) && !FixSeat(truck, off) && !FixSeat(jet, off) && !FixSeat(ride, off) && !FixSeat(foot, off);
        Report("p4", "seatfix's seats: without its line the Humvee's gunner seat (told by its measured name, proven) and the truck's (told by its name, "
                     "proven 2026-12-03); the jet's as before; "
                     "seatfix 1 every seat the player controls; seatfix 0 none; on foot and in a ride keeping his soldier never",
               ok, "without the line: the Humvee's %d, the truck's %d, the jet's %d, a ride %d, on foot %d; seatfix 1: %d %d %d %d %d; seatfix 0: %d %d %d %d %d",
               FixSeat(humvee, named), FixSeat(truck, named), FixSeat(jet, named), FixSeat(ride, named), FixSeat(foot, named), FixSeat(humvee, every),
               FixSeat(truck, every), FixSeat(jet, every), FixSeat(ride, every), FixSeat(foot, every), FixSeat(humvee, off), FixSeat(truck, off),
               FixSeat(jet, off), FixSeat(ride, off), FixSeat(foot, off));
    }
}

// ------------------------------------------------------------------ w: the gunner's arms with a moving head ------------------------------------------------------------------
// The seat's views made as the game and the mod make them, frame by frame (docs/research/mounted_gun.md 16), with viewturn.h's own turn math: the turret's
// camera as the game writes it (the weapon camera is that camera: its yaw and pitch the "Aim: the weapon camera as the game wrote it" lines', its place the
// view build's game camera place); views.cpp's main camera (camera.cpp's TurnToHead for the player's kind: viewturn::Turn, then PureRows with the look
// written, the hands aiming; nothing with the view turn off); camera.cpp's weapon camera turned where the game writes it (OnException, gun_flip 1:
// ViewTurnLocal and TurnLocal with the turn published then; unturned while its watch is dropped or not yet armed). Each frame: its view build (the eyes
// 64 mm apart along the turned right, the head's place on top), the frame drawn a build behind the newest (as in the headset: "Picture age"), the game's own
// order of uploads in each pass (the second session's "Picture order"), the gunner's two first-person views a pass from the weapon camera at the game's
// camera place in the arms' space, the main views in the world, and the weapon camera's view-projection in the world (80 bytes).

struct Cam {
    float m[16] = {};
};
// The turret's camera as the game writes it: rows looking along yaw and pitch (the game's sense), rolled; its place.
Cam GameCamera(float yaw, float pitch, float roll, const double place[3]) {
    Cam c;
    float rows[9];
    RowsLooking(yaw, pitch, roll, rows);
    for (int r = 0; r < 3; ++r)
        for (int i = 0; i < 3; ++i)
            c.m[4 * r + i] = rows[3 * r + i];
    for (int i = 0; i < 3; ++i)
        c.m[12 + i] = static_cast<float>(place[i]);
    c.m[15] = 1.0f;
    return c;
}
void RowsOfCam(const Cam& c, float rows[9]) {
    for (int r = 0; r < 3; ++r)
        for (int i = 0; i < 3; ++i)
            rows[3 * r + i] = c.m[4 * r + i];
}
// The view turn xr_runtime.cpp publishes: the head (yaw left positive, pitch up: OpenXR's), the hand's yaw and the look written (look: the hands aiming).
camera::ViewTurn HeadTurn(float headYaw, float headPitch, bool look, float lookYaw, float handYaw) {
    camera::ViewTurn t{};
    const float qy[4] = {0.0f, std::sin(0.5f * headYaw), 0.0f, std::cos(0.5f * headYaw)};
    const float qp[4] = {std::sin(0.5f * headPitch), 0.0f, 0.0f, std::cos(0.5f * headPitch)};
    viewturn::QuatMul(qy, qp, t.head);
    t.controllerYaw = handYaw;
    t.haveLook = look;
    t.currentYaw = handYaw;
    t.lookYaw = lookYaw;
    t.lookSign = -1.0f;
    return t;
}
// camera.cpp's TurnToHead on the main camera (the player's kind, right-handed rows): Turn, then PureRows with the look written.
void TurnMain(Cam& c, const camera::ViewTurn& t) {
    viewturn::Level level;
    viewturn::Turn(c.m, t, false, 1, false, level);
    if (t.haveLook && t.lookSign < 0.0f)
        viewturn::PureRows(c.m, t);
}
// camera.cpp's OnException on the weapon camera (gun_flip 1: the local turn as it comes).
void TurnWeapon(Cam& c, const camera::ViewTurn& t) {
    float local[4];
    viewturn::ViewTurnLocal(c.m, t, local);
    viewturn::TurnLocal(c.m, local);
}

// One frame's making: the game's camera as built (and the weapon camera as written: the same camera, or another moment's, or shaken otherwise), the turns.
struct SimFrame {
    Cam game, weapon;
    camera::ViewTurn picture{}, weaponTurn{};
    bool viewOn = true;        // the view turned to the head (the turn published)
    bool weaponTurned = true;  // the weapon camera's watch armed
};
// What a run of frames did: every gunner view and world view-projection, each second's counts, and how far each placed one draws a point from where its
// frame's own main view of that eye does.
struct SimRun {
    int frames = 0, gunnerViews = 0, moved = 0, byPlace = 0, firstProof = 0, notMoved = 0, mainChanged = 0, mainOther = 0;
    // The weapon camera's view-projections in the world (the game's 55 degrees up, 2:1 across), as skin.cpp asks (place false): told as the weapon camera's
    // in their pass (kWouldMove, its view the pass's), told otherwise, changed at all.
    int vpTold = 0, vpOther = 0, vpChanged = 0;
    double worstPx = 0.0, worstPlacePx = 0.0, worstAngle = 0.0;  // (worstPx: every placed one, the first proof's rows kept to 0.01 degrees)
    std::vector<int> movedEach, firstEach, viewsEach;  // a second's: moved, by the first proof, all (the old proof moved what the first proof takes)
    std::string notMovedSaid;
};
struct SeatSim {
    double origin[3] = {126.0, 60.0, -69.0};
    double head[3] = {0.0, 0.06, 0.08};  // the head's place from the game's camera (the eye's arm, up and back)
    std::deque<seatbody::Build> ring;    // the newest first, four kept
    uint32_t serial = 0;
    seatbody::Passes passes;
    bool behind = true;  // the frame drawn a build behind the newest
};
seatbody::Build MakeBuild(SeatSim& sim, const SimFrame& fr) {
    Cam main = fr.game;
    if (fr.viewOn)
        TurnMain(main, fr.picture);
    seatbody::Build b;
    RowsOfCam(main, b.rows);
    RowsOfCam(fr.game, b.gameRows);
    b.haveGameRows = true;
    for (int i = 0; i < 3; ++i) {
        b.game[i] = fr.game.m[12 + i];
        for (int e = 0; e < 2; ++e)
            b.eye[e][i] = fr.game.m[12 + i] + sim.head[i] + (e == 0 ? -0.032 : 0.032) * b.rows[i];
    }
    b.serial = ++sim.serial;
    b.have = true;
    return b;
}
// A point at the gunner's right forearm, in the world: 0.45 m ahead of the eyes' middle along the picture's forward, 0.25 m down, 0.10 m right.
void ForearmOf(const seatbody::Build& b, double out[3]) {
    for (int i = 0; i < 3; ++i)
        out[i] = 0.5 * (b.eye[0][i] + b.eye[1][i]) - 0.45 * b.rows[6 + i] - 0.25 * b.rows[3 + i] + 0.10 * b.rows[i];
}
// The frames run in the game's order; frames[i] built i-th; each second's counts every perSecond[k] frames (fps of each second in turn).
SimRun RunSeat(SeatSim& sim, const std::vector<SimFrame>& frames, const std::vector<int>& perSecond, bool place = true) {
    SimRun run;
    const char* const order[2] = {"FLLFLLLLV", "LFRRFRRRV"};  // (V: the weapon camera's view-projection in the world)
    size_t second = 0;
    int inSecond = 0;
    run.movedEach.push_back(0), run.firstEach.push_back(0), run.viewsEach.push_back(0);
    const auto push = [&](size_t i) {
        sim.ring.push_front(MakeBuild(sim, frames[i]));
        if (sim.ring.size() > 4)
            sim.ring.pop_back();
    };
    if (sim.behind && !frames.empty())
        push(0);
    for (size_t f = 0; f < frames.size(); ++f) {
        if (!perSecond.empty() && second < perSecond.size() && inSecond >= perSecond[second]) {
            ++second, inSecond = 0;
            run.movedEach.push_back(0), run.firstEach.push_back(0), run.viewsEach.push_back(0);
        }
        ++inSecond;
        if (sim.behind)
            push(std::min(f + 1, frames.size() - 1));  // (the next frame's views built while this one is drawn; the last's made again)
        else
            push(f);
        const int at = sim.behind ? 1 : 0;
        const seatbody::Build& drawn = sim.ring[at];
        seatbody::Build builds[4];
        const int count = static_cast<int>(sim.ring.size());
        for (int b = 0; b < count; ++b)
            builds[b] = sim.ring[b];
        Cam weapon = frames[f].weapon;
        if (frames[f].weaponTurned)
            TurnWeapon(weapon, frames[f].weaponTurn);
        float wRows[9];
        RowsOfCam(weapon, wRows);
        double wArms[3], wWorld[3];
        for (int i = 0; i < 3; ++i)
            wWorld[i] = weapon.m[12 + i], wArms[i] = wWorld[i] - sim.origin[i];
        double forearm[3], forearmArms[3];
        ForearmOf(drawn, forearm);
        for (int i = 0; i < 3; ++i)
            forearmArms[i] = forearm[i] - sim.origin[i];
        seatbody::BeginFrame(sim.passes, sim.serial * 7u + 1u);
        ++run.frames;
        for (int pass = 0; pass < 2; ++pass)
            for (const char* c = order[pass]; *c; ++c) {
                if (*c == 'L' || *c == 'R') {
                    float mv[kPerViewFloats], was[kPerViewFloats];
                    MakePerView(mv, drawn.rows, drawn.eye[*c == 'L' ? 0 : 1], 41);
                    std::memcpy(was, mv, sizeof(was));
                    run.mainOther += seatbody::PlacePerView(mv, builds, count, pass, sim.passes, place).verdict != seatbody::Verdict::kMainView;
                    run.mainChanged += !SameFloats(mv, was, kPerViewFloats);
                    continue;
                }
                float main[kPerViewFloats];
                MakePerView(main, drawn.rows, drawn.eye[pass], 43);  // (this eye's own main view: where the forearm must land)
                if (*c == 'V') {
                    float vp[20], vpWas[20];
                    MakeWeaponVp(vp, wRows, wWorld);
                    std::memcpy(vpWas, vp, sizeof(vp));
                    const float scales[2] = {kGameUp, kPictureScale};  // (as skin.cpp gives them: the FOV fix's two)
                    const seatbody::Placed p = seatbody::PlaceViewProjection(vp, builds, count, pass, sim.passes, false, scales, 2);  // (skin.cpp's: never moved)
                    if (p.verdict == seatbody::Verdict::kWouldMove && p.view == pass)
                        ++run.vpTold;
                    else
                        ++run.vpOther;
                    run.vpChanged += !SameFloats(vp, vpWas, 20);
                    continue;
                }
                float fv[kPerViewFloats];
                MakePerView(fv, wRows, wArms, 47);
                const seatbody::Placed p = seatbody::PlacePerView(fv, builds, count, pass, sim.passes, place);
                ++run.gunnerViews;
                ++run.viewsEach.back();
                if (p.verdict == seatbody::Verdict::kMoved) {
                    ++run.moved;
                    ++run.movedEach.back();
                    const double px = std::fabs(PixelX(fv + viewturn::kViewProjectionAt, forearmArms) - PixelX(main + viewturn::kViewProjectionAt, forearm));
                    if (p.byPlace) {
                        ++run.byPlace;
                        run.worstAngle = std::max(run.worstAngle, p.rowsAngle);
                        run.worstPlacePx = std::max(run.worstPlacePx, px);
                    } else {
                        ++run.firstProof;
                        ++run.firstEach.back();
                    }
                    run.worstPx = std::max(run.worstPx, px);
                } else {
                    if (!run.notMovedSaid.empty() && run.notMoved < 3)
                        run.notMovedSaid += "; ";
                    if (run.notMoved < 3)
                        run.notMovedSaid += std::string("frame ") + std::to_string(run.frames) + " pass " + std::to_string(pass) + ": " +
                                            seatbody::VerdictName(p.verdict);
                    ++run.notMoved;
                }
            }
    }
    return run;
}

// The owner's 70 seconds in the Humvee's seat (2026-12-02 17:37:41-17:38:50, build\logs\bf3vr_1202owner2_full.log): each second's frames (the "Seat arms"
// lines' frames) and the head's turn rate ("Head rough"), and what the log says of the view: the hands aiming with the weapon camera turned (47 s), the
// weapon camera's watch dropped with the view turn off (17:38:29-32) and then the picture from the game camera's own yaw (17:38:33-41), the hands aiming
// again (17:38:42-50). The log's own counts each second: 0 moved while aiming and while following, all of them moved while both were unturned.
const int kOwnerFrames[] = {64, 66, 65, 63, 65, 63, 61, 65, 62, 64, 64, 64, 62, 63, 61, 62, 61, 63, 61, 60, 59, 61, 58, 61, 61, 58, 59, 60, 60, 61, 62, 60, 60, 58,
                            57, 60, 58, 57, 56, 57, 57, 58, 58, 63, 59, 61, 61, 49, 44, 46, 51, 52, 58, 65, 59, 62, 63, 64, 62, 65, 65, 61, 52, 63, 62, 59, 60, 60,
                            59, 59};
const int kOwnerTurn[] = {19, 11, 26, 7,  31, 10, 12, 11, 1, 1, 10, 3,  2,  27, 6,  8,  23, 17, 12, 42, 2,  5,  2,  17, 2,  1,  33, 5,  5,  2,  14, 13, 4,  16, 25,
                          8,  29, 7,  1,  2,  5,  21, 16, 15, 17, 27, 15, 30, 9,  2,  1,  2,  16, 11, 6,  18, 19, 23, 48, 45, 29, 24, 12, 12, 18, 3,  4,  5,  8,  1};
enum class OwnerPhase { kAiming, kBothUnturned, kFollowUnturned };
OwnerPhase OwnerPhaseOf(int second) {
    return second >= 48 && second <= 51 ? OwnerPhase::kBothUnturned : second >= 52 && second <= 60 ? OwnerPhase::kFollowUnturned : OwnerPhase::kAiming;
}

void SeatMovingHead() {
    using seatbody::Verdict;
    const double turretAt[3] = {126.4903, 62.0417, -67.9641};
    const float body = -163.2f * kDeg;  // (the picture's body yaw: the turret's at the climb-in's end)
    const float roll = 0.4f * kDeg;     // (the Humvee's roll there: "Camera: ... roll 0.4 left out", 16:44:56)
    {
        // w1: the owner's seat replayed, second by second as his log has it. The head turns as fast as he turned it, each second's way back and forth with a
        // tremor of its own (a real head never holds within 0.01 degrees a frame); the hands aim (mouse aim: the picture the body's yaw and the head,
        // PureRows), the turret following the hand a little behind; then the phases the log shows. The first proof (rows to 0.01 degrees and the place to
        // 3 mm) moves what his log moved: 0 while aiming and while following, every view while both were unturned; the place proof moves every view in every
        // second, each drawing the forearm where its eye's own main view has it.
        std::vector<SimFrame> frames;
        std::vector<int> perSecond;
        float headYaw = 10.0f * kDeg, headPitch = -8.0f * kDeg, hand = 0.0f, turret = body;
        unsigned seed = 1;
        const auto noise = [&seed]() {
            seed = seed * 1103515245u + 12345u;
            return static_cast<float>((seed >> 8) & 0xFFFF) / 65535.0f - 0.5f;
        };
        for (int s = 0; s < 70; ++s) {
            const int n = kOwnerFrames[s];
            perSecond.push_back(n);
            const OwnerPhase phase = OwnerPhaseOf(s);
            for (int k = 0; k < n; ++k) {
                const float dir = (k < n / 2) == (s % 2 == 0) ? 1.0f : -1.0f;
                headYaw += dir * kOwnerTurn[s] * kDeg / n + 0.02f * kDeg * noise();
                headPitch += 0.3f * dir * kOwnerTurn[s] * kDeg / n + 0.02f * kDeg * noise();
                hand = 15.0f * kDeg * std::sin(0.002f * static_cast<float>(frames.size()));
                turret += 0.2f * (body + hand - turret);  // (mouse aim: the turret closes on the hand's aim)
                SimFrame fr;
                fr.game = GameCamera(turret, -2.0f * kDeg, roll, turretAt);
                fr.weapon = fr.game;
                const bool aiming = phase == OwnerPhase::kAiming;
                fr.picture = HeadTurn(headYaw, headPitch, aiming, body - hand, hand);
                fr.weaponTurn = fr.picture;
                fr.viewOn = phase != OwnerPhase::kBothUnturned;
                fr.weaponTurned = aiming;
                if (phase == OwnerPhase::kFollowUnturned)
                    fr.picture = HeadTurn(headYaw, headPitch, false, 0.0f, 0.0f);
                frames.push_back(fr);
            }
        }
        SeatSim sim;
        const SimRun r = RunSeat(sim, frames, perSecond);
        int firstAiming = 0, firstBoth = 0, firstFollow = 0, viewsBoth = 0, secondsAll = 0, total = 0;
        for (int n : kOwnerFrames)
            total += n;
        for (size_t s = 0; s < r.movedEach.size() && s < 70; ++s) {
            const OwnerPhase phase = OwnerPhaseOf(static_cast<int>(s));
            (phase == OwnerPhase::kAiming ? firstAiming : phase == OwnerPhase::kBothUnturned ? firstBoth : firstFollow) += r.firstEach[s];
            viewsBoth += phase == OwnerPhase::kBothUnturned ? r.viewsEach[s] : 0;
            secondsAll += r.movedEach[s] == r.viewsEach[s] && r.viewsEach[s] == 4 * kOwnerFrames[s];
        }
        Report("w1", "the owner's 70 seconds in the seat replayed (his head's turn each second, the hands aiming, the weapon camera's watch dropped, the picture "
                     "following the game's camera): the first proof moves what his log moved (none aiming or following, all with both unturned); the place "
                     "proof moves every gunner view of every second, each drawing the forearm where its eye's own main view does; the weapon camera's "
                     "view-projections told in their pass every frame and never changed",
               r.frames == total && firstAiming == 0 && firstFollow == 0 && firstBoth == viewsBoth && viewsBoth > 0 && r.moved == r.gunnerViews &&
                   secondsAll == 70 && r.notMoved == 0 && r.worstPx < 0.25 && r.worstPlacePx < 0.05 && r.mainOther == 0 && r.mainChanged == 0 &&
                   r.vpTold == 2 * r.frames && r.vpOther == 0 && r.vpChanged == 0,
               "%d frames, %d gunner views: the first proof %d aiming, %d of %d both unturned, %d following; the place proof %d moved (%d by their place, their "
               "rows up to %.2f degrees off the picture's), %d seconds of 70 with every view moved (4 a frame), %d left%s%s; the forearm %.3f px off its eye's "
               "own at the worst (%.3f by their place); the weapon camera's view-projections %d told in their pass, %d otherwise, %d changed; the main views %d "
               "changed, %d not told as main",
               r.frames, r.gunnerViews, firstAiming, firstBoth, viewsBoth, firstFollow, r.moved, r.byPlace, r.worstAngle / kDeg, secondsAll, r.notMoved,
               r.notMoved ? ": " : "", r.notMovedSaid.c_str(), r.worstPx, r.worstPlacePx, r.vpTold, r.vpOther, r.vpChanged, r.mainChanged, r.mainOther);
    }
    {
        // w2: rows changing every frame, fast: the head swept back and forth at up to 200 degrees a second (40 degrees each way, 0.8 a second) and up and
        // down at 60, the hands aiming, 72 frames a second, the weapon camera turned with the turn of the frame before in every other frame (the turn it is
        // given is the one published when the game writes it); then the turret swung at 100 degrees a second with the head still (its camera on its
        // 1.06 m arm: the builds' places apart by 26 mm a frame). Every view moved, the forearm where its frame's own main view has it.
        std::vector<SimFrame> frames;
        camera::ViewTurn last{};
        for (int k = 0; k < 360; ++k) {
            const float t = k / 72.0f;
            const float yaw = 40.0f * kDeg * std::sin(2.0f * kPi * 0.8f * t), pitch = 15.0f * kDeg * std::sin(2.0f * kPi * 0.64f * t);
            SimFrame fr;
            fr.game = GameCamera(body, 0.0f, roll, turretAt);
            fr.weapon = fr.game;
            fr.picture = HeadTurn(yaw, pitch, true, body, 0.0f);
            fr.weaponTurn = k > 0 && (k & 1) ? last : fr.picture;
            last = fr.picture;
            frames.push_back(fr);
        }
        SeatSim sim;
        const SimRun a = RunSeat(sim, frames, {});
        frames.clear();
        for (int k = 0; k < 216; ++k) {
            const float t = k / 72.0f, swing = 60.0f * kDeg * std::sin(2.0f * kPi * 0.265f * t);  // (100 degrees a second at its fastest)
            const V3 arm = Forward(body + swing, 0.0f);
            const double at[3] = {turretAt[0] - 1.06 * arm.x, turretAt[1], turretAt[2] - 1.06 * arm.z};
            SimFrame fr;
            fr.game = GameCamera(body + swing, 0.0f, roll, at);
            fr.weapon = fr.game;
            fr.picture = HeadTurn(0.0f, -10.0f * kDeg, true, body, 0.0f);
            fr.weaponTurn = fr.picture;
            frames.push_back(fr);
        }
        SeatSim sim2;
        const SimRun b = RunSeat(sim2, frames, {});
        Report("w2", "the head at up to 200 degrees a second (its turn a frame late in every other frame), then the turret swung at 100 degrees a second with the "
                     "head still: every gunner view moved, the forearm where its frame's own main view has it",
               a.moved == a.gunnerViews && a.notMoved == 0 && a.worstPx < 0.05 && a.firstProof == 0 && b.moved == b.gunnerViews && b.notMoved == 0 &&
                   b.worstPx < 0.25 && b.worstPlacePx < 0.05 && a.vpTold == 2 * a.frames && b.vpTold == 2 * b.frames && a.vpChanged == 0 && b.vpChanged == 0 &&
                   a.mainChanged == 0 && b.mainChanged == 0,
               "the head: %d of %d moved (%d by the first proof), rows up to %.2f degrees off, the forearm %.3f px; the turret: %d of %d moved (%d by the "
               "first proof), %.3f px; the weapon camera's view-projections told in their pass %d of %d and %d of %d, %d and %d changed",
               a.moved, a.gunnerViews, a.firstProof, a.worstAngle / kDeg, a.worstPx, b.moved, b.gunnerViews, b.firstProof, b.worstPx, a.vpTold, 2 * a.frames,
               b.vpTold, 2 * b.frames, a.vpChanged, b.vpChanged);
    }
    {
        // w3: an explosion's shake (the headless run's 16:35:59: the game's camera yaw shook 8 degrees each way): the picture following the game camera's own
        // yaw (mouse aim waiting) with the game's camera shaken and the weapon camera not, its yaw off by up to 8 degrees, and the head turning; then the
        // hands aiming with the weapon camera shaken (yaw, pitch and 2 degrees of roll). The first proof left most of them flat; every one moved now.
        std::vector<SimFrame> frames;
        for (int k = 0; k < 288; ++k) {
            const float t = k / 72.0f;
            const float shake = 8.0f * kDeg * std::sin(2.0f * kPi * 7.0f * t) * std::exp(-0.5f * t), headYaw = 20.0f * kDeg * std::sin(2.0f * kPi * 0.5f * t);
            SimFrame fr;
            fr.weapon = GameCamera(body, 0.0f, roll, turretAt);
            fr.game = GameCamera(body + shake, 0.3f * shake, roll, turretAt);
            fr.picture = HeadTurn(headYaw, -5.0f * kDeg, false, 0.0f, 0.0f);
            fr.weaponTurn = fr.picture;
            frames.push_back(fr);
        }
        SeatSim sim;
        const SimRun a = RunSeat(sim, frames, {});
        frames.clear();
        for (int k = 0; k < 288; ++k) {
            const float t = k / 72.0f, shake = 8.0f * kDeg * std::sin(2.0f * kPi * 7.0f * t) * std::exp(-0.5f * t);
            SimFrame fr;
            fr.game = GameCamera(body, 0.0f, roll, turretAt);
            fr.weapon = GameCamera(body + shake, 0.3f * shake, roll + 0.25f * shake, turretAt);
            fr.picture = HeadTurn(20.0f * kDeg * std::sin(2.0f * kPi * 0.5f * t), -5.0f * kDeg, true, body, 0.0f);
            fr.weaponTurn = fr.picture;
            frames.push_back(fr);
        }
        SeatSim sim2;
        const SimRun b = RunSeat(sim2, frames, {});
        Report("w3", "an explosion's shake, 8 degrees each way: the game's camera shaken and the weapon camera not (the picture from the game camera's yaw), then "
                     "the weapon camera shaken (the hands aiming): every gunner view moved, the forearm where its frame's own main view has it",
               a.moved == a.gunnerViews && a.notMoved == 0 && a.worstPx < 0.25 && a.worstPlacePx < 0.05 && b.moved == b.gunnerViews && b.notMoved == 0 &&
                   b.worstPx < 0.25 && b.worstPlacePx < 0.05 && a.firstProof < a.gunnerViews / 2 && a.vpTold == 2 * a.frames && b.vpTold == 2 * b.frames &&
                   a.vpChanged == 0 && b.vpChanged == 0,
               "the game's camera shaken: %d of %d moved (the first proof would have moved %d), rows up to %.2f degrees off, the forearm %.3f px (%.3f by their "
               "place); the weapon camera shaken: %d of %d (%d), %.2f degrees, %.3f px (%.3f); the weapon camera's view-projections told %d and %d, %d and %d "
               "changed",
               a.moved, a.gunnerViews, a.firstProof, a.worstAngle / kDeg, a.worstPx, a.worstPlacePx, b.moved, b.gunnerViews, b.firstProof, b.worstAngle / kDeg,
               b.worstPx, b.worstPlacePx, a.vpTold, b.vpTold, a.vpChanged, b.vpChanged);
    }
    {
        // w4: the climb-in's end: the passes learned afresh (the seat's first uploads after the scripted run, seatarms' 2 s rule), the weapon camera not yet
        // turned for its first 3 frames (its watch armed again: the headless run's "16 with another camera's rows" in the seat's first second), the head
        // turned 90 degrees left of the turret (its turned forward 90 degrees off the weapon camera's: told by the game camera's own rows), then turned to
        // it. No flat frame: every gunner view moved from the first frame, the forearm where its frame's own main view has it.
        std::vector<SimFrame> frames;
        for (int k = 0; k < 72; ++k) {
            SimFrame fr;
            fr.game = GameCamera(body, -3.0f * kDeg, roll, turretAt);
            fr.weapon = fr.game;
            const float headYaw = k < 24 ? 90.0f * kDeg : 90.0f * kDeg * std::max(0.0f, 1.0f - (k - 24) / 24.0f);
            fr.picture = HeadTurn(headYaw, -10.0f * kDeg, false, 0.0f, 0.0f);
            fr.weaponTurn = fr.picture;
            fr.weaponTurned = k >= 3;
            frames.push_back(fr);
        }
        SeatSim sim;
        const SimRun r = RunSeat(sim, frames, {72});
        // Without the game's own rows the not yet turned views at 90 degrees would be another camera's: the look's second way (seatbody::Facing).
        seatbody::Build noGame = sim.ring[0];
        noGame.haveGameRows = false;
        Cam w = frames[0].weapon;
        float wRows[9];
        RowsOfCam(w, wRows);
        double wArms[3];
        for (int i = 0; i < 3; ++i)
            wArms[i] = w.m[12 + i] - sim.origin[i];
        seatbody::Build turned90 = MakeBuild(sim, frames[0]);
        float fv[kPerViewFloats];
        MakePerView(fv, wRows, wArms, 5);
        seatbody::Passes fresh;
        seatbody::BeginFrame(fresh, 1);
        const Verdict with = seatbody::PlacePerView(fv, &turned90, 1, 0, fresh, false).verdict;
        turned90.haveGameRows = false;
        MakePerView(fv, wRows, wArms, 5);
        const Verdict without = seatbody::PlacePerView(fv, &turned90, 1, 0, fresh, false).verdict;
        Report("w4", "the climb-in's end: the passes learned afresh, the weapon camera unturned for 3 frames with the head 90 degrees off the turret: every gunner "
                     "view moved from the first frame (no flat frame), the forearm where its frame's own main view has it",
               r.moved == r.gunnerViews && r.notMoved == 0 && r.worstPx < 0.25 && r.worstPlacePx < 0.05 && with == Verdict::kWouldMove && without == Verdict::kOtherRows,
               "%d of %d moved (%d by their place), %d left%s%s; the forearm %.3f px off at the worst; the unturned view with the head 90 degrees off: %s, "
               "without the game's own rows %s",
               r.moved, r.gunnerViews, r.byPlace, r.notMoved, r.notMoved ? ": " : "", r.notMovedSaid.c_str(), r.worstPx, seatbody::VerdictName(with),
               seatbody::VerdictName(without));
    }
    {
        // w5: the weapon camera's view-projections in the world at the nose-up stop (where the cross-bar stayed flat, -0.1 px, in the headless run with
        // every gunner view moved), the gun pitched 35 degrees up, the head still and turning. As skin.cpp asks (place false): every one told as the weapon
        // camera's in its pass and never changed, the game's 55 degrees up and the 2:1 window's shape across (what the game draws with them isn't known: at
        // that field of view a part drawn with one would show 2.3 times too big in the picture, so the bar's draw is for a tail there, 16.5; the review of
        // lane-seat4-1202, its first and fifth findings). PlaceViewProjection's own move, kept for the day a tail names their draws: each made the view the
        // game would make from its pass's eye at its own field of view (a point on the bar 0.35 m ahead and 0.3 m down drawn where that view draws it), the
        // window's shape and each half's (across the game's up, an offset of 1 either way) alike. With the FOV fix off (no scales) none told.
        std::vector<SimFrame> frames;
        for (int k = 0; k < 144; ++k) {
            SimFrame fr;
            fr.game = GameCamera(body, 35.0f * kDeg, roll, turretAt);
            fr.weapon = fr.game;
            fr.picture = HeadTurn(k < 72 ? 0.0f : 25.0f * kDeg * std::sin(2.0f * kPi * (k - 72) / 72.0f), 0.0f, true, body, 0.0f);
            fr.weaponTurn = fr.picture;
            frames.push_back(fr);
        }
        SeatSim sim;
        const SimRun r = RunSeat(sim, frames, {});
        const seatbody::Build& b = sim.ring[0];
        double bar[3];
        for (int i = 0; i < 3; ++i)
            bar[i] = 0.5 * (b.eye[0][i] + b.eye[1][i]) - 0.35 * b.rows[6 + i] - 0.3 * b.rows[3 + i];
        Cam w = frames.back().weapon;
        TurnWeapon(w, frames.back().weaponTurn);
        float wRows[9];
        RowsOfCam(w, wRows);
        const double wWorld[3] = {w.m[12], w.m[13], w.m[14]};
        const float scales[2] = {kGameUp, kPictureScale};
        double most = 0.0;
        bool moved = true;
        for (int shape = 0; shape < 3; ++shape) {  // (the 2:1 window's; each half's: across the game's up, an offset of -1 and +1)
            const float across = shape == 0 ? kGameAcross : kGameUp, offset = shape == 0 ? 0.0f : shape == 1 ? -1.0f : 1.0f;
            for (int pass = 0; pass < 2; ++pass) {
                float vp[20], want[20];
                MakeWeaponVp(vp, wRows, wWorld, across, kGameUp, offset);
                MakeWeaponVp(want, b.rows, b.eye[pass], across, kGameUp, offset);
                seatbody::Passes passes;
                seatbody::BeginFrame(passes, 1);
                const seatbody::Placed p = seatbody::PlaceViewProjection(vp, &b, 1, pass, passes, true, scales, 2);
                moved = moved && p.verdict == Verdict::kMoved && p.view == pass;
                most = std::max(most, std::fabs(PixelX(vp, bar) - PixelX(want, bar)));
            }
        }
        float off[20], offWas[20];
        MakeWeaponVp(off, wRows, wWorld);
        std::memcpy(offWas, off, sizeof(off));
        seatbody::Passes passes;
        seatbody::BeginFrame(passes, 1);
        const float none[2] = {0.0f, 0.0f};
        const seatbody::Placed q = seatbody::PlaceViewProjection(off, &b, 1, 0, passes, true, none, 2),
                               q0 = seatbody::PlaceViewProjection(off, &b, 1, 0, passes, true);  // (the FOV fix off: its scales 0, or none given)
        const bool offOk = q.otherFov && q.verdict == Verdict::kNotView && q0.otherFov && q0.verdict == Verdict::kNotView && SameFloats(off, offWas, 20);
        Report("w5", "the weapon camera's view-projections at the nose-up stop (the game's 55 degrees up, the 2:1 window's shape across): every one of 144 "
                     "frames told in its pass and never changed (skin.cpp's call); the move kept for a later switch makes each the view the game would make "
                     "from its pass's eye (the window's shape and each half's); with the FOV fix off none told",
               r.vpTold == 2 * r.frames && r.vpOther == 0 && r.vpChanged == 0 && moved && most < 0.05 && offOk,
               "%d of %d told in their pass, %d otherwise, %d changed; moved by the function: %s, a point on the bar %.3f px off the eye's own view at the worst; "
               "the FOV fix off: %s",
               r.vpTold, 2 * r.frames, r.vpOther, r.vpChanged, moved ? "each its pass's eye's own" : "NOT", most, offOk ? "none told, unchanged" : "TOLD");
    }
    {
        // w6: what stays the game's with a moving head (w1's frames, the head at the owner's speeds): the main views in the world never changed and always told
        // as main (w1: 0 and 0); a camera at the gunner's place looking up, and one 0.42 m off every place, left bit for bit in every frame of a head sweep;
        // "seatarms 2" changes nothing in a whole replay, saying every view would move.
        std::vector<SimFrame> frames;
        for (int k = 0; k < 144; ++k) {
            SimFrame fr;
            fr.game = GameCamera(body, 0.0f, roll, turretAt);
            fr.weapon = fr.game;
            fr.picture = HeadTurn(40.0f * kDeg * std::sin(2.0f * kPi * 0.8f * k / 72.0f), 0.0f, true, body, 0.0f);
            fr.weaponTurn = fr.picture;
            frames.push_back(fr);
        }
        SeatSim sim;
        const SimRun said = RunSeat(sim, frames, {}, false);  // ("seatarms 2")
        int left = 0, changed = 0;
        for (const seatbody::Build& b : sim.ring) {
            float up[9];
            RowsLooking(body, 80.0f * kDeg, 0.0f, up);
            double at[3], farAt[3];
            for (int i = 0; i < 3; ++i)
                at[i] = b.game[i] - sim.origin[i], farAt[i] = at[i] + (i == 1 ? 0.42 : 0.0);
            for (int k = 0; k < 2; ++k) {
                float f[kPerViewFloats], was[kPerViewFloats];
                MakePerView(f, k == 0 ? up : b.rows, k == 0 ? at : farAt, 3);
                std::memcpy(was, f, sizeof(was));
                seatbody::Build builds[4];
                for (size_t i = 0; i < sim.ring.size(); ++i)
                    builds[i] = sim.ring[i];
                const Verdict v = seatbody::PlacePerView(f, builds, static_cast<int>(sim.ring.size()), 0, sim.passes, true).verdict;
                left += v == (k == 0 ? Verdict::kOtherRows : Verdict::kNoPlace);
                changed += !SameFloats(f, was, kPerViewFloats);
            }
        }
        Report("w6", "with the head sweeping: another camera's at the gunner's place and a view 0.42 m off left bit for bit; the main views never changed; "
                     "seatarms 2 moves nothing in a whole sweep",
               left == 2 * static_cast<int>(sim.ring.size()) && changed == 0 && said.moved == 0 && said.notMoved == said.gunnerViews && said.mainChanged == 0 &&
                   said.mainOther == 0 && said.vpChanged == 0,
               "%d of %d left as made, %d changed; seatarms 2: %d moved, %d said, the main views %d changed", left, 2 * static_cast<int>(sim.ring.size()), changed,
               said.moved, said.notMoved, said.mainChanged);
    }
}

// p3: the gunner's arms for each eye wired, read from this folder's sources: skin.cpp runs SeatBody on each 352- and 80-byte upload after the body lock and
// only with SeatArmsWanted (mountseat::ArmsMode not 0, the views on); SeatBody never in a scripted picture (the body lock's); the eyes' pictures counted for
// it too (EyePictureWanted); weapon.txt's "seatarms" read standing alone, 0 without its line and with the file gone; mountseat.cpp's ArmsMode the switch's
// only in a seat whose vehicle the player controls (on foot, a ride keeping his soldier, the reader not borne out: 0), whatever seatfix says.
// ---- b: the soldier's own body folded onto each eye (seatbody.h FoldBody, weapon.txt "seatfold"; docs/research/mounted_gun.md 19) ----
// The picture of the moving-head check's pass C (C_down1_00): the gunner's eye 0.21 m off the game's camera place (the longest move that second), the
// head turned 40 degrees right and 15 down. The chest kept out of the game camera's sight, here in its simplest form: the chest's vertex AT that camera
// (the game's own pose turns it away into the camera's plane: on foot the camera stands 0.58 m off the chest bone's bind place, looking along its down);
// a joining triangle from the sleeve's top (two vertices on the collar bone) to the chest (one on it). Drawn as a D3D picture draws it: clipped at the
// 6 cm near plane, projected at 906 px a radian (the picture's middle), its area in square pixels.
struct FoldCam {
    double eye[3];
    double right[3], up[3], fwd[3];
};
FoldCam FoldEye(const double eye[3], double yawRightDeg, double pitchDownDeg) {
    // The world: x right, y up, z forward (the gun's rest look); the head turned right by yaw, then down by pitch.
    const double y = yawRightDeg * 3.14159265358979 / 180.0, p = pitchDownDeg * 3.14159265358979 / 180.0;
    FoldCam c;
    for (int i = 0; i < 3; ++i)
        c.eye[i] = eye[i];
    const double fwd[3] = {std::sin(y) * std::cos(p), -std::sin(p), std::cos(y) * std::cos(p)};
    const double right[3] = {std::cos(y), 0.0, -std::sin(y)};
    const double up[3] = {fwd[1] * right[2] - fwd[2] * right[1], fwd[2] * right[0] - fwd[0] * right[2], fwd[0] * right[1] - fwd[1] * right[0]};
    for (int i = 0; i < 3; ++i)
        c.fwd[i] = fwd[i], c.right[i] = right[i], c.up[i] = up[i];
    return c;
}
// A vertex skinned by a palette (12 floats a bone: rows of 3x4) with weights on two bones.
void Skin(const float* palette, int b0, double w0, int b1, const double bind[3], double out[3]) {
    for (int r = 0; r < 3; ++r) {
        double a = 0.0, b = 0.0;
        const float* m0 = palette + 12 * b0;
        const float* m1 = palette + 12 * b1;
        a = m0[4 * r] * bind[0] + m0[4 * r + 1] * bind[1] + m0[4 * r + 2] * bind[2] + m0[4 * r + 3];
        b = m1[4 * r] * bind[0] + m1[4 * r + 1] * bind[1] + m1[4 * r + 2] * bind[2] + m1[4 * r + 3];
        out[r] = w0 * a + (1.0 - w0) * b;
    }
}
// Its area in the picture (square pixels), clipped at the near plane (6 cm before the eye).
double PictureArea(const FoldCam& c, const double tri[3][3]) {
    struct P {
        double x, y, z;
    };
    std::vector<P> poly;
    for (int k = 0; k < 3; ++k) {
        double d[3];
        for (int i = 0; i < 3; ++i)
            d[i] = tri[k][i] - c.eye[i];
        poly.push_back({d[0] * c.right[0] + d[1] * c.right[1] + d[2] * c.right[2], d[0] * c.up[0] + d[1] * c.up[1] + d[2] * c.up[2],
                        d[0] * c.fwd[0] + d[1] * c.fwd[1] + d[2] * c.fwd[2]});
    }
    const double nearZ = 0.06;
    std::vector<P> clipped;
    for (size_t k = 0; k < poly.size(); ++k) {
        const P& a = poly[k];
        const P& b = poly[(k + 1) % poly.size()];
        const bool ain = a.z >= nearZ, bin = b.z >= nearZ;
        if (ain)
            clipped.push_back(a);
        if (ain != bin) {
            const double t = (nearZ - a.z) / (b.z - a.z);
            clipped.push_back({a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, nearZ});
        }
    }
    if (clipped.size() < 3)
        return 0.0;
    double area = 0.0;
    for (size_t k = 0; k < clipped.size(); ++k) {
        const P& a = clipped[k];
        const P& b = clipped[(k + 1) % clipped.size()];
        const double ax = 906.0 * a.x / a.z, ay = 906.0 * a.y / a.z, bx = 906.0 * b.x / b.z, by = 906.0 * b.y / b.z;
        area += ax * by - bx * ay;
    }
    return std::fabs(area) * 0.5;
}
void Project(const FoldCam& c, const double q[3], double out[2]) {
    double d[3];
    for (int i = 0; i < 3; ++i)
        d[i] = q[i] - c.eye[i];
    const double z = d[0] * c.fwd[0] + d[1] * c.fwd[1] + d[2] * c.fwd[2];
    out[0] = 906.0 * (d[0] * c.right[0] + d[1] * c.right[1] + d[2] * c.right[2]) / z;
    out[1] = 906.0 * (d[0] * c.up[0] + d[1] * c.up[1] + d[2] * c.up[2]) / z;
}
void SeatBodyFold() {
    // The chest-and-sleeves draw's roles as skin.cpp's kArmDraws has them (8529/0): 0 the chest, 1-6 the left sleeve, 8-13 the right.
    const char* const kRoles = "cllllll-rrrrrr";
    // A palette: the chest (0) kept out of the game camera's sight, its bind place on that camera (turned 90 degrees about x, as the game turns it away);
    // the right collar (8) where the shoulder is: 0.18 m right of the game camera, 0.32 m under it, 0.05 m ahead (an unturned bone, its bind place moved).
    float palette[60 * 12] = {};
    for (int k = 0; k < 60; ++k)
        palette[12 * k] = palette[12 * k + 5] = palette[12 * k + 10] = 1.0f;  // (every other bone the identity)
    const double chestBind[3] = {0.0, 1.35, 0.0}, collarBind[3] = {-0.15, 1.45, 0.0};
    // The chest: x stays, y -> -z (turned 90 degrees about x), its bind place landing on the game's camera (the origin).
    float* chest = palette;
    chest[0] = 1, chest[1] = 0, chest[2] = 0, chest[3] = 0.0f;
    chest[4] = 0, chest[5] = 0, chest[6] = 1, chest[7] = 0.0f;
    chest[8] = 0, chest[9] = -1, chest[10] = 0, chest[11] = 1.35f;
    float* collar = palette + 12 * 8;
    collar[3] = static_cast<float>(0.18 - collarBind[0]), collar[7] = static_cast<float>(-0.32 - collarBind[1]), collar[11] = static_cast<float>(0.05 - collarBind[2]);
    // The game's camera at the origin; the eye 0.21 m off it (the head turned right and swung on the neck: right, down, ahead), turned 40 right, 15 down.
    const double game[3] = {0.0, 0.0, 0.0}, eyePlace[3] = {0.155, -0.12, 0.08};
    const FoldCam eye = FoldEye(eyePlace, 40.0, 15.0), atGame = FoldEye(game, 0.0, 28.0);
    // The joining triangle: two vertices of the sleeve's top on the collar, one of the chest's on the chest bone.
    auto joinTri = [&](const float* pal, double tri[3][3]) {
        const double a[3] = {collarBind[0] - 0.03, collarBind[1], collarBind[2] - 0.04}, b[3] = {collarBind[0] + 0.03, collarBind[1], collarBind[2] + 0.04};
        Skin(pal, 8, 1.0, 8, a, tri[0]);
        Skin(pal, 8, 1.0, 8, b, tri[1]);
        Skin(pal, 0, 1.0, 0, chestBind, tri[2]);
    };
    double before[3][3], after[3][3];
    joinTri(palette, before);
    float folded[60 * 12];
    std::memcpy(folded, palette, sizeof(folded));
    const double eyeAt[3] = {eye.eye[0], eye.eye[1], eye.eye[2]};
    const int n = seatbody::FoldBody(folded, 60, kRoles, eyeAt);
    joinTri(folded, after);
    const double areaBefore = PictureArea(eye, before), areaAfter = PictureArea(eye, after);
    // From the game's own camera the join has no area (its chest vertex there: every point of it on a ray from the camera through the sleeve's edge).
    const double areaGame = PictureArea(atGame, before);
    Report("b1", "the chest kept out of the game camera's sight (its vertex at that camera): its join to the sleeve's top no area from that camera, a spike "
                 "from an eye 0.21 m off it (the head 40 degrees right, 15 down); folded onto the eye (FoldBody), no area from that eye",
           n == 1 && areaBefore > 2000.0 && areaAfter < 0.5 && areaGame < 0.5,
           "folded %d; the join %.0f square px from the eye before, %.3f after; %.3f from the game's camera", n, areaBefore, areaAfter, areaGame);
    // A vertex half on the chest, half on the collar: after the fold it's drawn where the collar alone puts it (on the ray from the eye), nearer.
    double half[3], collarOnly[3];
    const double seam[3] = {collarBind[0] + 0.05, collarBind[1] - 0.05, collarBind[2]};
    Skin(folded, 0, 0.5, 8, seam, half);
    Skin(folded, 8, 1.0, 8, seam, collarOnly);
    double ph[2], pc[2];
    Project(eye, half, ph);
    Project(eye, collarOnly, pc);
    const double off = std::hypot(ph[0] - pc[0], ph[1] - pc[1]);
    double dh = 0.0, dc = 0.0;
    for (int i = 0; i < 3; ++i)
        dh += (half[i] - eyeAt[i]) * eye.fwd[i], dc += (collarOnly[i] - eyeAt[i]) * eye.fwd[i];
    Report("b2", "a vertex half on the chest, half on its sleeve, after the fold: drawn where its sleeve alone puts it, nearer (its depth halved)",
           off < 0.01 && std::fabs(dh - 0.5 * dc) < 1e-4, "%.4f px off the sleeve's own place, its depth %.4f m against %.4f", off, dh, dc);
    // The roles: only the body's entries change, bit for bit the rest; the depth pass's and the legs' every 'c'; the gloves' none.
    float depth[60 * 12];
    std::memcpy(depth, palette, sizeof(depth));
    const char* const kDepthRoles = "cc-ccccccccccccllllLLLLLLLLLLLLLLLLLLLLLLlrrrrrRRRRRRRr";
    const char* const kLegs = "c---ccccccccccccc";
    const char* const kGloves = "LLLLLLLLLLLLLLLLLLLLLLLRRRRRRRRRRRRRRRRRRRRRR";
    float legs[60 * 12], gloves[60 * 12];
    std::memcpy(legs, palette, sizeof(legs));
    std::memcpy(gloves, palette, sizeof(gloves));
    const int nd = seatbody::FoldBody(depth, 60, kDepthRoles, eyeAt), nl = seatbody::FoldBody(legs, 60, kLegs, eyeAt), ng = seatbody::FoldBody(gloves, 60, kGloves, eyeAt);
    bool rest = std::memcmp(gloves, palette, sizeof(gloves)) == 0 && std::memcmp(folded + 12, palette + 12, sizeof(float) * 12 * 59) == 0;
    for (int k = 0; k < 60; ++k)
        if (k < 55 && kDepthRoles[k] != 'c')
            rest = rest && std::memcmp(depth + 12 * k, palette + 12 * k, 48) == 0;
    bool onEye = true;
    for (int k = 0; k < 55; ++k)
        if (kDepthRoles[k] == 'c')
            onEye = onEye && depth[12 * k] == 0.0f && depth[12 * k + 5] == 0.0f && depth[12 * k + 10] == 0.0f && depth[12 * k + 3] == static_cast<float>(eyeAt[0]) &&
                    depth[12 * k + 7] == static_cast<float>(eyeAt[1]) && depth[12 * k + 11] == static_cast<float>(eyeAt[2]);
    Report("b3", "the fold's entries: the chest-and-sleeves draw's chest alone (1), the body's depth its 14 body entries, the legs their 14, the gloves' none; "
                 "every other entry bit for bit; each folded one nothing but the eye's place",
           n == 1 && nd == 14 && nl == 14 && ng == 0 && rest && onEye, "the chest's %d, the depth's %d, the legs' %d, the gloves' %d; the rest kept %d; on the eye %d", n,
           nd, nl, ng, rest, onEye);
    // b5: a draw after a gunner view left as the game made it is drawn from the game's camera. Folded onto another view's eye (the first rule's: the last
    // view placed this frame, here the eye 0.21 m off) its join gains area from that camera: the spike back, where drawn as the game draws it (the rule
    // now: no placed view of its pass, so not folded) it has none (the review of lane-next-1202, its fifth finding).
    double wrongTri[3][3];
    joinTri(folded, wrongTri);
    const double areaWrong = PictureArea(atGame, wrongTri);
    Report("b5", "a draw after a view left as the game made it (drawn from the game's camera): folded onto another view's eye 0.21 m off, its join a spike "
                 "from that camera; drawn as the game draws it (not folded), none",
           areaWrong > 2000.0 && areaGame < 0.5, "the join %.0f square px from the game's camera folded onto the other eye, %.3f not folded", areaWrong, areaGame);
}

// ---- b4: which eye a body draw is folded onto, the head moving (seatbody.h FoldEyes; the review of lane-next-1202, its first and fifth findings) ----
// The head as a player's (w2's sweep: 40 degrees each way at 0.8 a second and 15 up and down at 0.64, the hands aiming, 72 frames a second, 5 s), the
// game's order of uploads as RunSeat has it, and after each gunner view the soldier's body draws drawn from that view as it then stands (its eye read
// back from its constants). Mixed in as a stop or a stale build would leave them: pass 1's first gunner view 0.42 m above every place (at no place: the
// game camera's ride at the nose-down stop) every 9th frame, pass 0's second looking up (another camera's rows at the gunner's place) every 13th, pass 1's
// first with its pass not known every 17th. Each draw folded as skin.cpp's SeatFoldDraw asks (FoldEyeOf its pass, after SeatBody's NoteFoldView of each
// view) lands on the eye of the view it is drawn from, or isn't folded; the first rule (the last view placed this frame, whatever its pass) counted beside.
void SeatFoldEyes() {
    using seatbody::Verdict;
    const double turretAt[3] = {126.4903, 62.0417, -67.9641};
    const float body = -163.2f * kDeg, roll = 0.4f * kDeg;
    std::vector<SimFrame> frames;
    for (int k = 0; k < 360; ++k) {
        const float t = k / 72.0f;
        const float yaw = 40.0f * kDeg * std::sin(2.0f * kPi * 0.8f * t), pitch = 15.0f * kDeg * std::sin(2.0f * kPi * 0.64f * t);
        SimFrame fr;
        fr.game = GameCamera(body, 0.0f, roll, turretAt);
        fr.weapon = fr.game;
        fr.picture = HeadTurn(yaw, pitch, true, body, 0.0f);
        fr.weaponTurn = fr.picture;
        frames.push_back(fr);
    }
    float upward[9];
    RowsLooking(body, 80.0f * kDeg, 0.0f, upward);
    SeatSim sim;
    seatbody::FoldEyes eyes;
    double firstEye[3] = {};  // (the first rule's: the last placed view's eye and its frame, whatever its pass)
    uint32_t firstFrame = 0;
    bool firstHave = false;
    int draws = 0, onEye = 0, wrong = 0, afterPlaced = 0, foldedPlaced = 0, afterLeft = 0, foldedLeft = 0, firstWrong = 0, injected = 0, refused[3] = {};
    double worstOn = 0.0, firstWorst = 0.0;
    const char* const order[2] = {"FLLFLLLLV", "LFRRFRRRV"};
    const auto push = [&](size_t i) {
        sim.ring.push_front(MakeBuild(sim, frames[i]));
        if (sim.ring.size() > 4)
            sim.ring.pop_back();
    };
    push(0);
    for (size_t f = 0; f < frames.size(); ++f) {
        push(std::min(f + 1, frames.size() - 1));  // (drawn a build behind the newest, as in the headset)
        const seatbody::Build& drawn = sim.ring[1];
        seatbody::Build builds[4];
        const int count = static_cast<int>(sim.ring.size());
        for (int b = 0; b < count; ++b)
            builds[b] = sim.ring[b];
        Cam weapon = frames[f].weapon;
        TurnWeapon(weapon, frames[f].weaponTurn);
        float wRows[9];
        RowsOfCam(weapon, wRows);
        double wArms[3];
        for (int i = 0; i < 3; ++i)
            wArms[i] = weapon.m[12 + i] - sim.origin[i];
        const uint32_t frame = static_cast<uint32_t>(f) + 1;
        seatbody::BeginFrame(sim.passes, sim.serial * 7u + 1u);
        for (int pass = 0; pass < 2; ++pass) {
            int gunner = 0;
            for (const char* c = order[pass]; *c; ++c) {
                if (*c == 'V')
                    continue;
                if (*c == 'L' || *c == 'R') {
                    float mv[kPerViewFloats];
                    MakePerView(mv, drawn.rows, drawn.eye[*c == 'L' ? 0 : 1], 41);
                    seatbody::NoteFoldView(eyes, seatbody::PlacePerView(mv, builds, count, pass, sim.passes, true), pass, frame);
                    continue;
                }
                const int kind = pass == 1 && gunner == 0 && f % 9 == 4    ? 1
                                 : pass == 0 && gunner == 1 && f % 13 == 6 ? 2
                                 : pass == 1 && gunner == 0 && f % 17 == 8 ? 3
                                                                           : 0;
                ++gunner;
                float fv[kPerViewFloats];
                int viewPass = pass;  // (the pass SeatBody tells it in, by the eyes' pictures: not known for kind 3, nor for its draws)
                if (kind == 1) {
                    const double above[3] = {wArms[0], wArms[1] + 0.42, wArms[2]};
                    MakePerView(fv, wRows, above, 47);
                } else {
                    MakePerView(fv, kind == 2 ? upward : wRows, wArms, 47);
                    if (kind == 3)
                        viewPass = -1;
                }
                injected += kind != 0;
                const seatbody::Placed p = seatbody::PlacePerView(fv, builds, count, viewPass, sim.passes, true);
                seatbody::NoteFoldView(eyes, p, viewPass, frame);
                const bool placed = p.verdict == Verdict::kMoved || p.verdict == Verdict::kAtItsEye;
                if (kind)
                    refused[kind - 1] += kind == 1 ? p.verdict == Verdict::kNoPlace : kind == 2 ? p.verdict == Verdict::kOtherRows : p.verdict == Verdict::kNoPass;
                if (placed) {
                    for (int i = 0; i < 3; ++i)
                        firstEye[i] = p.eye[i] + p.moved[i];
                    firstFrame = frame, firstHave = true;
                }
                // The body's draws after it: drawn from this view as it now stands.
                viewturn::BodyView v;
                if (viewturn::ReadPerView(fv, v) != viewturn::kPerViewOk)
                    continue;
                ++draws;
                double e[3];
                const bool fold = seatbody::FoldEyeOf(eyes, viewPass, frame, e);
                const auto dist = [&v](const double* q) { return std::sqrt((q[0] - v.eye[0]) * (q[0] - v.eye[0]) + (q[1] - v.eye[1]) * (q[1] - v.eye[1]) + (q[2] - v.eye[2]) * (q[2] - v.eye[2])); };
                if (fold) {
                    const double off = dist(e);
                    if (off < 1e-5)
                        ++onEye, worstOn = std::max(worstOn, off);
                    else
                        ++wrong;
                }
                (placed ? afterPlaced : afterLeft) += 1;
                (placed ? foldedPlaced : foldedLeft) += fold;
                if (firstHave && firstFrame == frame) {
                    const double off = dist(firstEye);
                    if (off > 1e-3)
                        ++firstWrong, firstWorst = std::max(firstWorst, off);
                }
            }
        }
    }
    Report("b4", "the head moving (40 degrees each way, 72 frames a second, 5 s) with gunner views left as the game made them (at no place 0.42 m above every "
                 "place, looking up, their pass not known): every body draw folded onto the eye of the view it is drawn from or not at all; every draw after a "
                 "placed view folded, none after a view left; the first rule (the last placed view's eye) folded some onto another view's eye",
           draws > 1400 && wrong == 0 && foldedLeft == 0 && foldedPlaced == afterPlaced && onEye == afterPlaced && afterLeft >= injected && refused[0] > 30 &&
               refused[1] > 20 && refused[2] > 15 && firstWrong > 0,
           "%d draws: %d after a placed view, %d of them folded, onto their own view's eye %d (%.6f mm off at the worst), onto another %d; %d after a view "
           "left (%d mixed in: %d at no place, %d looking elsewhere, %d with their pass not known), %d of them folded; the first rule: %d folded onto another "
           "view's eye, up to %.0f mm off it",
           draws, afterPlaced, foldedPlaced, onEye, worstOn * 1000.0, wrong, afterLeft, injected, refused[0], refused[1], refused[2], foldedLeft, firstWrong,
           firstWorst * 1000.0);
}

void SeatArmsWired() {
    const std::string seatH = ReadSource("src\\mountseat.h"), seatCpp = ReadSource("src\\mountseat.cpp"), skin = ReadSource("src\\skin.cpp"),
                      body = ReadSource("src\\seatbody.h");
    if (seatH.empty() || seatCpp.empty() || skin.empty()) {
        Skip("p3", "src\\ not read here (run from the project's folder or the worktree)");
        return;
    }
    if (seatH.find("int ArmsMode();") == std::string::npos || body.empty()) {
        Skip("p3", "the sources here are from before the gunner's arms for each eye (main before their merge): run it from the folder it was built from");
        return;
    }
    if (body.find("PlaceViewProjection") == std::string::npos) {
        Skip("p3", "the sources here are from before the place proof and seatarms on by default (main before lane-seat4-1202's merge): run it from the folder "
                   "it was built from");
        return;
    }
    const auto has = [](const std::string& text, const char* what) { return text.find(what) != std::string::npos; };
    const size_t lock = skin.find("                LockBody(data, p.size);\n"),
                 seat = skin.find("            if ((p.size == viewturn::kPerViewBytes || p.size == viewturn::kWorldViewBytes) && SeatArmsWanted())\n"
                                  "                SeatBody(data, p.size);\n"),
                 rescale = skin.find("            RescaleProjections(data, p.size, kSmall);\n");
    const bool order = lock != std::string::npos && seat != std::string::npos && rescale != std::string::npos && lock < seat && seat < rescale;
    // The gate: the seat's mode alone (main before the van's knock-back), or SeatArmsMode (the seat's mode, else 1 through Swordbreaker's van knock-back's
    // scene: src/vanknock.h, weapon.txt "vanknock 1" alone; vanknocktest v13), never in a scripted picture either way.
    const bool seatGate = has(skin, "bool SeatArmsWanted() {\n    return mountseat::ArmsMode() != 0 && views::Active();\n}") &&
                          has(skin, "    const int mode = mountseat::ArmsMode();\n    if (!mode || !views::Active() || camera::BodyTurnWanted())\n        return;");
    const bool sceneGate =
        has(skin, "int SeatArmsMode() {\n    const int mode = mountseat::ArmsMode();\n    return mode ? mode : vanknock::InScene() ? 1 : 0;\n}") &&
        has(skin, "bool SeatArmsWanted() {\n    return SeatArmsMode() != 0 && views::Active();\n}") &&
        has(skin, "    const int mode = SeatArmsMode();\n    if (!mode || !views::Active() || camera::BodyTurnWanted())\n        return;");
    const bool gates = (seatGate || sceneGate) &&
                       has(skin, "seatbody::PlacePerView(f, builds, count, pass, g_seatPasses, mode == 1);") &&
                       has(skin, "seatbody::PlaceViewProjection(f, builds, count, pass, g_seatPasses, false, scales, 2);") &&
                       has(skin, "            camera::BodyTurnWanted()) ||\n           SeatArmsWanted();");
    // (On by default since lane-seat4-1202 in the seat ArmsSeat says, the Humvee's: "seatarms 0" off, the file gone on; "any" never without its word.)
    const bool word = has(skin, "        if (const char* sa = weaponwords::WordAt(line, \"seatarms\")) {\n            seatArms = 1;") &&
                      has(skin, "            seatArmsAny = weaponwords::WordAt(sa + 8, \"any\") != nullptr;") && has(skin, "    int seatArms = 1; ") &&
                      has(skin, "    bool seatArmsAny = false; ") && has(skin, "    mountseat::SetSeatArms(seatArms, seatArmsAny);") &&
                      has(skin, "        mountseat::SetSeatArms(1, false);");
    // Each build given the game's own rows as it built them (seatbody.h Facing: the weapon camera unturned) and a serial (FrameBuild).
    const std::string views = ReadSource("src\\views.cpp");
    const size_t gameRowsSet = views.find("            built.gameRows[3 * r + i] = game[4 * r + i];"), turned = views.find("        camera::TurnToHead(main, firstPerson);"),
                 noted = views.find("        skin::NoteMainCamera(gameEye, rowsStale ? nullptr : built.gameRows, ");
    const bool builds = gameRowsSet != std::string::npos && turned != std::string::npos && noted != std::string::npos && gameRowsSet < turned &&
                        has(skin, "    c.seat.haveGameRows = gameRows != nullptr;") && has(skin, "    c.seat.serial = ++s_seatSerial;");
    // The seat's ArmsMode the switch's only in a seat ArmsSeat says (the player controlling it, told by its measured name, or any with "any": v11).
    const bool mode = has(seatCpp, "std::atomic<int> g_seatArms{0};") && has(seatCpp, "std::atomic<bool> g_seatArmsAny{false};") &&
                      has(seatCpp, "    const int arms = mountgun::ArmsSeat(g_seat, g_seatArmsAny.load(std::memory_order_relaxed)) ? armsAsked : 0;\n"
                                   "    g_armsMode.store(arms, std::memory_order_relaxed);") &&
                      has(seatCpp, "    const int m = mode == 1 || mode == 2 ? mode : 0;\n    const bool any = m != 0 && anySeat;");
    // The passes learned per frame from a whole frame's main views (v5, v10), each pass's word counted for the log, learned again after a gap.
    const bool passes = has(skin, "    if (seatbody::BeginFrame(g_seatPasses, g_frameSerial.load(std::memory_order_relaxed))) {") &&
                        has(skin, "        g_seatPasses = seatbody::Passes{};") &&
                        has(body, "    int w[2] = {FrameWordOf(p.mains[0]), FrameWordOf(p.mains[1])};");
    Report("p3", "the gunner's arms for each eye wired: SeatBody after the body lock and before the FOV fix, only with seatarms in a seat told by its "
                 "measured name (any with \"any\") and never in a scripted picture; the eyes' pictures counted for it; the passes from whole frames; the "
                 "world's view-projections only counted, never moved; each build with the game's own rows (none when stale) and a serial; weapon.txt "
                 "seatarms, on by default (seatarms 0 off)",
           order && gates && word && mode && passes && builds, "the order %s; the gates %s; the word %s; the mode %s; the passes %s; the builds %s",
           order ? "lock, seat, FOV fix" : "NOT", gates ? "as they should be" : "NOT", word ? "seatarms [any], on by default" : "NOT",
           mode ? "the switch's in a seat told by its name (or any)" : "NOT", passes ? "from whole frames" : "NOT",
           builds ? "with the game's rows (as built, before the turn, none when stale) and a serial" : "NOT");
    // p5: the body's fold wired (2026-12-02 night, docs/research/mounted_gun.md 19): skipped against sources from before it.
    if (body.find("inline int FoldBody(") == std::string::npos) {
        Skip("p5", "the sources here are from before the body's fold (seatfold): run it from the folder it was built from");
        return;
    }
    const bool foldGate = has(skin, "bool SeatFoldDraw(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const DrawKey& key) {") &&
                          has(skin, "    if (!draw || mountseat::ArmsMode() != 1 || camera::BodyTurnWanted())\n        return false;") &&
                          has(skin, "    if (!u.resource || u.bytes.size() != kGloveUploadSize || !PlayersOwn(u.bytes))\n        return false;") &&
                          has(skin, "    if (!fold || !haveEye)\n        return false;") &&
                          has(skin, "        const int pass = seatbody::PassOfPictures(latched ? l.pictures : 0, latched ? l.lastPictures : l.pictures);\n"
                                    "        haveEye = seatbody::FoldEyeOf(g_seatFoldEyes, pass, frame, eye);") &&
                          has(skin, "    seatbody::FoldBody(reinterpret_cast<float*>(t_fold.data()), static_cast<int>(kPaletteBones), draw->roles, eye);");
    const size_t gloves = skin.find("            g_marineGlovesFrame.store(std::max<uint32_t>(g_frameSerial.load(std::memory_order_relaxed), 1), std::memory_order_relaxed);\n"),
                 called = skin.find("        if (SeatFoldDraw(which, ctx, count, start, base, key))\n            return;\n");
    const bool hook = gloves != std::string::npos && called != std::string::npos && gloves < called;
    // Each pass's eye kept by SeatBody from each view as it is placed or left (seatbody.h NoteFoldView, b4), right after it is placed, the pass by the same
    // rule the draws ask theirs by; both taken away when no fresh build is there to place a view (the review of lane-next-1202, its first and fifth findings).
    const size_t placedAt = skin.find("    const seatbody::Placed p = seatbody::PlacePerView(f, builds, count, pass, g_seatPasses, mode == 1);\n"),
                 notedAt = skin.find("    if (mode == 1)\n        seatbody::NoteFoldView(g_seatFoldEyes, p, pass, g_frameSerial.load(std::memory_order_relaxed));\n");
    const bool eyeKept = placedAt != std::string::npos && notedAt != std::string::npos && placedAt < notedAt &&
                         has(skin, "    const int pass = seatbody::PassOfPictures(l.pictures, l.lastPictures);") &&
                         has(skin, "        if (mode == 1 && size == viewturn::kPerViewBytes) {\n            std::lock_guard lock(g_bodyMutex);\n"
                                   "            g_seatFoldEyes = seatbody::FoldEyes{};") &&
                         !has(skin, "g_seatFoldHave") && body.find("inline void NoteFoldView(FoldEyes& f, const Placed& p, int pass, uint32_t frame) {") != std::string::npos;
    const bool foldWord = has(skin, "        if (const char* sd = weaponwords::WordAt(line, \"seatfold\")) {") && has(skin, "    int seatFold = 0; ") &&
                          has(skin, "std::atomic<int> g_seatFold{0};") && has(skin, "        g_seatFold.store(0, std::memory_order_relaxed);");
    Report("p5", "the soldier's own body folded onto each eye wired: only its three draws (the chest and sleeves, the body's depth, the legs), only with the "
                 "gunner's arms placed (seatarms 1), never in a scripted picture, only the player's own palette and the first-person stencil, onto the eye of "
                 "its own pass's last gunner view this frame when that was placed (none after a view left, none with no fresh build); drawn after the "
                 "gloves' stamp; weapon.txt seatfold, off without its line",
           foldGate && hook && eyeKept && foldWord, "the gate %d, the hook %d, the eye kept per pass %d, the word %d", foldGate, hook, eyeKept, foldWord);
}

}  // namespace

int main() {
    const auto start = std::chrono::steady_clock::now();
    Rows();
    States();
    QuietList();
    HandleLaw();
    Orbit();
    Smoothing();
    Steering();
    EndToEnd();
    FireRule();
    Reader();
    HandlesTaken();
    AngleLaw();
    EndToEndHumvee();
    PlainFixes();
    SeatViews();
    SeatMovingHead();
    SeatBodyFold();
    SeatFoldEyes();
    SeatArmsWired();
    // The time a frame's work takes: both axes' steering and a two-hand solve, 100000 times.
    {
        Scene sc;
        sc.g = TestGeometry(0);
        Holds h;
        HandsNow n;
        n.at[0] = HandsAt(sc, 0, 0.0f, 0.0f, {});
        n.at[1] = HandsAt(sc, 1, 0.0f, 0.0f, {});
        n.tracked[0] = n.tracked[1] = n.squeezed[0] = n.squeezed[1] = true;
        AxisState sy, sp;
        AxisRows rows;
        rows.most = 100.0f, rows.lag = 0.1f, rows.delay = 0.05f, rows.least = 0.0f, rows.sign = 1.0f;
        float yaw = 0.0f, pitch = 0.0f, sink = 0.0f;
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < 100000; ++i) {
            n.at[0].x += 1e-6f;
            HoldStep(h, n, sc.g, sc.ring, 0.0f, 0.0f, sc.body);
            Solve(sc.g, sc.ring, h, n.at, yaw, pitch);
            sink += SteerAxis(sy, rows, yaw / kDeg, 0.0f, i / 72.0, true, true).rate + SteerAxis(sp, rows, pitch / kDeg, 0.0f, i / 72.0, false, true).rate;
        }
        const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / 100000.0;
        Report("z1", "a frame's work (both axes' steering, the holds and a two-hand solve)", us < 50.0 && std::isfinite(sink), "%.2f us a frame", us);
    }
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    Report("z2", "the time", ms < 20000.0, "%.0f ms", ms);
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
