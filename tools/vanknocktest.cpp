// Operation Swordbreaker's van knock-back over both cars' whole outline (src/vanknock.h), without the game:
//   v1  the game's own zones: each zone's own middle inside it (the game's own throw), points past each of its edges outside it, the zones' heights
//   v2  the band and the way back: 1.0, 2.4 and 2.6 m from each car's outline off both its sides and both its ends, and off its four corners on the
//       diagonal, each facing the car, away from it and along it both ways: as a 1 cm walk along the way back judges it by itself (thrown within
//       2.5 m with the way clear, not thrown with a car in it, too far past 2.5 m)
//   v3  the owner's own places of 2026-11-13 (6 m south of the van, the street, both as far from the moved van): past the band; 2 m off the van's south
//       side facing it thrown (away from it), facing the street not (the van behind)
//   v4  inside a zone by more than 0.15 m: the game's own (nothing of the mod's), within the band or not; inside it nearer its edge, or just outside
//       it, within the band: the mod's
//   v5  the feet's height: the lot's floor and a car's roof in; 1.1 m under the floor, 3.1 m over it (the garage's first floor) out; a zone's own top
//   v6  once a life: the mod's throw, a second window the same life none, the game's own throw after the mod's dropped (never a second), a new life after
//       the scene thrown again
//   v7  the game's own first: its zone's verdict, its throw passed on, nothing of the mod's after it that life; its scene from its throw
//   v8  the window: a try 0.2 s after it opened within it, 0.3 s after past it, before it opened (a clock gone back) and with none opened none
//   v9  a soldier found again inside the throw's scene (god.cpp's serial up mid-throw): the same life kept till the scene is over
//   v10 the game's data as the level has it: the signal's record (its index, Signal, game states, values, Reset, Continuous) and the sync's index; each
//       field changed refused
//   v11 the soldier not read, or not numbers, or no facing along the ground: nothing
//   v12 the level's own places agree with the moved cars: zone A off the van's back end, zone B between the van's front and the other car, both
//       spanning the van's whole width along z (they straddle its ends); the cars 9.3 m apart along x
//   v13 the wiring, read from src (run from the project folder or a lane's; SKIP where the sources have no vanknockrun.cpp): the word read standing
//       alone and handed to vanknock::SetOn, off with no file and no line; the hooks only after every check; the sync's own handler first; the throw by
//       the game's own handler past the hook; the soldier's facing read and judged; the free hands' early return and the seat's per-eye path through
//       the scene; OnFrame called each frame
//   v14 the way back at the in-game check's places (the review of 2026-12-03, moved with the cars 2026-12-03): the street side (a) facing the street not
//       thrown (the van behind), facing the van, west or east thrown, half-turned to the street not; the van's front (b, between it and zone B) and the
//       far end (c) facing their car thrown, facing away not; between the cars, now inside zone B, the game's own; on the van's roof thrown
//   v16 the owner's own places of 2026-12-03 (the game's memory, in the headset): his three windows at the van (lives 2, 3, 4) and his four marks
//       touching the van, each facing as logged: all thrown, the way back clear, within the band of the van; the data's unmoved van puts the windows
//       4.33, 3.46 and 4.26 m off, as the game's log said
//   v15 the way's distance to a car (SegmentDistance) agrees with a 1 mm walk along it: segments round both cars in 8 directions, and through them 0
// Usage: vanknocktest   (the exit code is the number of failed checks)

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>

#include "../src/vanknock.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[2048];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

using vanknock::Verdict;

vanknock::Soldier Make(float x, float y, float z, float fx, float fz) {
    vanknock::Soldier s;
    s.have = true;
    s.feet[0] = x, s.feet[1] = y, s.feet[2] = z;
    s.facing[0] = fx, s.facing[1] = fz;
    return s;
}

Verdict At(float x, float y, float z, float fx, float fz, vanknock::Place* p = nullptr) {
    const vanknock::Place place = vanknock::Judge(Make(x, y, z, fx, fz));
    if (p)
        *p = place;
    return place.verdict;
}

// Facing a car: toward the nearest point of its outline (from inside it: north, +z).
void Toward(const vanknock::Car& c, float x, float z, float& fx, float& fz) {
    const float dx = x - c.x, dz = z - c.z;
    float lx = dx * c.rightX + dz * c.rightZ, lz = dx * c.forwardX + dz * c.forwardZ;
    lx = lx < c.minX ? c.minX : lx > c.maxX ? c.maxX : lx;
    lz = lz < c.minZ ? c.minZ : lz > c.maxZ ? c.maxZ : lz;
    const float px = c.x + lx * c.rightX + lz * c.forwardX, pz = c.z + lx * c.rightZ + lz * c.forwardZ;
    fx = px - x, fz = pz - z;
    const float n = std::sqrt(fx * fx + fz * fz);
    if (n < 1e-4f)
        fx = 0.0f, fz = 1.0f;
    else
        fx /= n, fz /= n;
}
// Facing the nearer car.
void TowardNearest(float x, float z, float& fx, float& fz) {
    const int c = vanknock::CarDistance(vanknock::kCars[0], x, z) <= vanknock::CarDistance(vanknock::kCars[1], x, z) ? 0 : 1;
    Toward(vanknock::kCars[c], x, z, fx, fz);
}

// A point off a car: along its own axes from its box's middle, out past its edge by d (axis 0: its right, 1: its forward; side -1 or +1).
void OffCar(const vanknock::Car& c, int axis, int side, float d, float& x, float& z) {
    const float midX = (c.minX + c.maxX) / 2, midZ = (c.minZ + c.maxZ) / 2;
    float lx = midX, lz = midZ;
    if (axis == 0)
        lx = side < 0 ? c.minX - d : c.maxX + d;
    else
        lz = side < 0 ? c.minZ - d : c.maxZ + d;
    x = c.x + lx * c.rightX + lz * c.forwardX;
    z = c.z + lx * c.rightZ + lz * c.forwardZ;
}
// Off a corner on the diagonal, d from the corner.
void OffCorner(const vanknock::Car& c, int sx, int sz, float d, float& x, float& z) {
    const float k = d / std::sqrt(2.0f);
    const float lx = sx < 0 ? c.minX - k : c.maxX + k, lz = sz < 0 ? c.minZ - k : c.maxZ + k;
    x = c.x + lx * c.rightX + lz * c.forwardX;
    z = c.z + lx * c.rightZ + lz * c.forwardZ;
}

void Middle(const vanknock::Zone& zone, float& x, float& z) {
    x = z = 0;
    for (int i = 0; i < zone.count; ++i)
        x += zone.x[i], z += zone.z[i];
    x /= zone.count, z /= zone.count;
}

constexpr float kFloorY = vanknock::kFloor + 0.05f;  // the feet on the lot's floor
constexpr float kShift = vanknock::kCarShiftZ;       // places given off the cars move with them (the zones' own don't)

// The way back walked by itself: 1 cm steps along it, each step's distance to each counted car's outline (CarDistance; a car counted with the feet
// under its roof). The least; car: whose (-1 none counted).
float WalkedGap(float x, float y, float z, float fx, float fz, int* car) {
    float best = 1e30f;
    *car = -1;
    const int steps = static_cast<int>(vanknock::kRoom * 100.0f + 0.5f);
    for (int c = 0; c < 2; ++c) {
        if (y >= vanknock::kFloor + vanknock::kCars[c].top)
            continue;
        for (int i = 0; i <= steps; ++i) {
            const float t = vanknock::kRoom * static_cast<float>(i) / static_cast<float>(steps);
            const float d = vanknock::CarDistance(vanknock::kCars[c], x - t * fx, z - t * fz);
            if (d < best)
                best = d, *car = c;
        }
    }
    return best;
}

// What a place should be, judged here by itself: inside a game's zone by more than its edge the game's own; else past the band (or off the floor's
// height) too far; else the way back as walked. near: the walked way within 1 cm of kRoomSide (the 1 cm steps can't tell: not counted).
Verdict Want(const vanknock::Place& p, float x, float y, float z, float fx, float fz, bool* near = nullptr) {
    if (near)
        *near = false;
    if (p.zone >= 0 && p.edge > vanknock::kZoneEdge)
        return Verdict::kGameOwn;
    const float d = std::fmin(vanknock::CarDistance(vanknock::kCars[0], x, z), vanknock::CarDistance(vanknock::kCars[1], x, z));
    if (d > vanknock::kBand || y < vanknock::kFloor - vanknock::kBelow || y > vanknock::kFloor + vanknock::kAbove)
        return Verdict::kTooFar;
    int car = -1;
    const float gap = WalkedGap(x, y, z, fx, fz, &car);
    if (near)
        *near = std::fabs(gap - vanknock::kRoomSide) < 0.01f;
    return gap < vanknock::kRoomSide ? Verdict::kNoRoom : Verdict::kThrow;
}

void RowZones() {
    int wrong = 0;
    char said[256] = "";
    for (int i = 0; i < 2; ++i) {
        const vanknock::Zone& zone = vanknock::kZones[i];
        float x, z;
        Middle(zone, x, z);
        vanknock::Place p;
        const Verdict v = At(x, kFloorY, z, 0.0f, -1.0f, &p);  // (facing the street: inside a zone the game's own whatever the facing)
        if (v != Verdict::kGameOwn || p.zone != i)
            ++wrong;
        // Past each edge: the edge's middle, 0.5 m out along its outward normal (the outline runs either way: out is away from the middle).
        for (int e = 0; e < zone.count; ++e) {
            const int f = (e + 1) % zone.count;
            const float mx = (zone.x[e] + zone.x[f]) / 2, mz = (zone.z[e] + zone.z[f]) / 2;
            float nx = -(zone.z[f] - zone.z[e]), nz = zone.x[f] - zone.x[e];
            const float n = std::sqrt(nx * nx + nz * nz);
            nx /= n, nz /= n;
            if (nx * (mx - x) + nz * (mz - z) < 0)
                nx = -nx, nz = -nz;
            if (vanknock::InZone(zone, mx + 0.5f * nx, kFloorY, mz + 0.5f * nz) || !vanknock::InZone(zone, mx - 0.5f * nx, kFloorY, mz - 0.5f * nz))
                ++wrong;
        }
        // Its height: inside from its floor up its own height.
        if (!vanknock::InZone(zone, x, zone.base, z) || !vanknock::InZone(zone, x, zone.base + zone.height - 0.01f, z) ||
            vanknock::InZone(zone, x, zone.base + zone.height + 0.01f, z) || vanknock::InZone(zone, x, zone.base - 0.01f, z))
            ++wrong;
        std::snprintf(said + std::strlen(said), sizeof(said) - std::strlen(said), "%s's middle (%.2f %.2f): %s; ", i ? "B" : "A", x, z,
                      vanknock::VerdictName(v));
    }
    Report("v1", "the game's own zones", wrong == 0, "%s%d wrong (6 edges each, 0.5 m either side; heights)", said, wrong);
}

void RowBand() {
    int wrong = 0, cases = 0, near = 0, thrown = 0, noRoom = 0, tooFar = 0, gameOwn = 0;
    const float ds[3] = {1.0f, 2.4f, 2.6f};
    // Each point four ways: facing the car (toward its outline's nearest point), away from it, and along it both ways.
    const auto judge = [&](const vanknock::Car& c, float x, float z, float d) {
        float tx, tz;
        Toward(c, x, z, tx, tz);
        const float faces[4][2] = {{tx, tz}, {-tx, -tz}, {-tz, tx}, {tz, -tx}};
        for (const auto& f : faces) {
            vanknock::Place p;
            const Verdict v = At(x, kFloorY, z, f[0], f[1], &p);
            bool borderline = false;
            const Verdict want = Want(p, x, kFloorY, z, f[0], f[1], &borderline);
            ++cases;
            if (borderline) {
                ++near;
                continue;
            }
            thrown += v == Verdict::kThrow, noRoom += v == Verdict::kNoRoom, tooFar += v == Verdict::kTooFar, gameOwn += v == Verdict::kGameOwn;
            if (v != want || std::fabs(vanknock::CarDistance(c, x, z) - d) > 1e-3f)
                ++wrong;
        }
    };
    for (int c = 0; c < 2; ++c)
        for (int axis = 0; axis < 2; ++axis)
            for (int side = -1; side <= 1; side += 2)
                for (float d : ds) {
                    float x, z;
                    OffCar(vanknock::kCars[c], axis, side, d, x, z);
                    judge(vanknock::kCars[c], x, z, d);
                }
    for (int c = 0; c < 2; ++c)
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sz = -1; sz <= 1; sz += 2)
                for (float d : ds) {
                    float x, z;
                    OffCorner(vanknock::kCars[c], sx, sz, d, x, z);
                    judge(vanknock::kCars[c], x, z, d);
                }
    // Facing away from the car within the band, its own outline is always in the way back (it is nearer than kRoom): never thrown into it.
    int awayThrown = 0;
    for (int c = 0; c < 2; ++c)
        for (int axis = 0; axis < 2; ++axis)
            for (int side = -1; side <= 1; side += 2)
                for (float d : {1.0f, 2.4f}) {
                    float x, z, tx, tz;
                    OffCar(vanknock::kCars[c], axis, side, d, x, z);
                    Toward(vanknock::kCars[c], x, z, tx, tz);
                    awayThrown += At(x, kFloorY, z, -tx, -tz) == Verdict::kThrow;
                }
    Report("v2", "the band and the way back round both cars", wrong == 0 && awayThrown == 0 && thrown > 0 && noRoom > 0 && tooFar > 0,
           "%d of %d (4 facings at 1.0, 2.4 and 2.6 m off the sides, ends and corners) as the 1 cm walk judges them wrong, %d within 1 cm of the way's "
           "edge not counted; thrown %d, a car in the way back %d, too far %d, the game's own %d; facing away within the band thrown %d (of 16)",
           wrong, cases, near, thrown, noRoom, tooFar, gameOwn, awayThrown);
}

void RowOwner() {
    // The van's south side: its outline's -z edge is at about z -2014.06 (the data's -2017.91, moved); 6 m south of the van's middle, and in the street.
    vanknock::Place a, b, c, d;
    const Verdict sixSouth = At(-471.9f, kFloorY, -2023.0f + kShift, 0.0f, -1.0f, &a);
    const Verdict street = At(-471.9f, kFloorY, -2027.0f + kShift, 0.0f, -1.0f, &b);
    const Verdict sideFacingVan = At(-471.9f, kFloorY, -2019.9f + kShift, 0.0f, 1.0f, &c);
    const Verdict sideFacingStreet = At(-471.9f, kFloorY, -2019.9f + kShift, 0.0f, -1.0f, &d);
    Report("v3", "the owner's places",
           sixSouth == Verdict::kTooFar && street == Verdict::kTooFar && sideFacingVan == Verdict::kThrow && sideFacingStreet == Verdict::kNoRoom &&
               d.blocker == 0,
           "6 m south of the van: %.2f m from %s, %s; in the street: %.2f m, %s; 2 m off the van's south side (%.2f m) facing it: %s; facing the "
           "street: %s (%s in the way back)",
           a.distance, vanknock::kCars[a.car].name, vanknock::VerdictName(sixSouth), b.distance, vanknock::VerdictName(street), c.distance,
           vanknock::VerdictName(sideFacingVan), vanknock::VerdictName(sideFacingStreet), d.blocker >= 0 ? vanknock::kCars[d.blocker].name : "nothing");
}

void RowZoneFirst() {
    // Zone A's corner (its point 1, -468.855 -2014.6): 1.0 m from the moved van's outline (its back end's south corner), inside the band. The feet face
    // the van (in cover).
    const vanknock::Zone& a = vanknock::kZones[0];
    float mx, mz;
    Middle(a, mx, mz);
    // Deep inside A near that corner: a tenth of the way from the corner to the middle (past its edge's 0.15 m), and 0.05 m in from the corner.
    const float deepX = a.x[1] + (mx - a.x[1]) * 0.1f, deepZ = a.z[1] + (mz - a.z[1]) * 0.1f;
    float fx, fz;
    vanknock::Place deep, edge, out;
    TowardNearest(deepX, deepZ, fx, fz);
    const Verdict vDeep = At(deepX, kFloorY, deepZ, fx, fz, &deep);
    const float inX = a.x[1] + (mx - a.x[1]) * 0.015f, inZ = a.z[1] + (mz - a.z[1]) * 0.015f;
    TowardNearest(inX, inZ, fx, fz);
    const Verdict vEdge = At(inX, kFloorY, inZ, fx, fz, &edge);
    const float outX = a.x[1] - (mx - a.x[1]) * 0.1f, outZ = a.z[1] - (mz - a.z[1]) * 0.1f;
    TowardNearest(outX, outZ, fx, fz);
    const Verdict vOut = At(outX, kFloorY, outZ, fx, fz, &out);
    // Zone B's middle (between the moved cars, within the band of both): deep inside B, the game's own there too.
    float bx, bz;
    Middle(vanknock::kZones[1], bx, bz);
    const Verdict vB = At(bx, kFloorY, bz, 0.0f, -1.0f);
    const bool pass = vDeep == Verdict::kGameOwn && deep.distance <= vanknock::kBand && vEdge == Verdict::kThrow && edge.zone == 0 && edge.edge <= vanknock::kZoneEdge &&
                      vOut == Verdict::kThrow && out.zone < 0 && vB == Verdict::kGameOwn;
    Report("v4", "a game's zone before the band", pass,
           "deep inside A (%.2f m in, %.2f m from the van): %s; %.2f m inside A's edge facing the van: %s; just outside A (%.2f m from the van) facing it: %s; "
           "B's middle: %s",
           deep.edge, deep.distance, vanknock::VerdictName(vDeep), edge.edge, vanknock::VerdictName(vEdge), out.distance, vanknock::VerdictName(vOut),
           vanknock::VerdictName(vB));
}

void RowHeight() {
    float x, z, fx, fz;
    OffCar(vanknock::kCars[0], 1, 1, 1.0f, x, z);  // 1 m off the van's front, facing it
    Toward(vanknock::kCars[0], x, z, fx, fz);
    const Verdict floor = At(x, vanknock::kFloor, z, fx, fz), under = At(x, vanknock::kFloor - 1.1f, z, fx, fz),
                  over = At(x, vanknock::kFloor + 3.1f, z, fx, fz), high = At(x, vanknock::kFloor + 2.9f, z, fx, fz);
    // Zone A's middle above its own 3 m: not the game's zone, and above the band's height: nothing.
    float ax, az;
    Middle(vanknock::kZones[0], ax, az);
    vanknock::Place p;
    const Verdict aboveA = At(ax, vanknock::kZones[0].base + vanknock::kZones[0].height + 0.2f, az, 0.0f, -1.0f, &p);
    Report("v5", "the feet's height", floor == Verdict::kThrow && high == Verdict::kThrow && under == Verdict::kTooFar && over == Verdict::kTooFar &&
                                          aboveA == Verdict::kTooFar && p.zone < 0,
           "1 m off the van's front facing it: on the floor %s, 2.9 m up %s, 1.1 m under %s, 3.1 m up %s; over zone A's top %s", vanknock::VerdictName(floor),
           vanknock::VerdictName(high), vanknock::VerdictName(under), vanknock::VerdictName(over), vanknock::VerdictName(aboveA));
}

void RowOnce() {
    vanknock::State s;
    float x, z, fx, fz;
    OffCar(vanknock::kCars[0], 0, -1, 1.5f, x, z);  // the van's one side, 1.5 m off, facing it
    Toward(vanknock::kCars[0], x, z, fx, fz);
    const vanknock::Soldier soldier = Make(x, kFloorY, z, fx, fz);
    const Verdict first = vanknock::Open(s, 7, 100.0, soldier);
    if (first == Verdict::kThrow)
        vanknock::ThrownByMod(s, 100.0);
    const Verdict second = vanknock::Open(s, 7, 160.0, soldier);
    const bool gameAfter = vanknock::GameThrow(s, 7, 100.1);  // the feet stepped into a zone within the window: the game's own would be a second
    const bool scene = vanknock::Scene(s, 102.0), sceneOver = vanknock::Scene(s, 104.6);
    const unsigned dropped = s.dropped;  // (before the new life starts it all again)
    const Verdict newLife = vanknock::Open(s, 8, 200.0, soldier);
    Report("v6", "once a life", first == Verdict::kThrow && second == Verdict::kAlready && !gameAfter && dropped == 1 && scene && !sceneOver &&
                                    newLife == Verdict::kThrow && s.dropped == 0,
           "the first window: %s; a second the same life: %s; the game's own after the mod's: %s (dropped %u); the scene 2 s on %s, 4.6 s on %s; a new "
           "life: %s",
           vanknock::VerdictName(first), vanknock::VerdictName(second), gameAfter ? "PASSED ON" : "dropped", dropped, scene ? "on" : "OFF",
           sceneOver ? "STILL ON" : "over", vanknock::VerdictName(newLife));
}

void RowGameFirst() {
    vanknock::State s;
    float x, z;
    Middle(vanknock::kZones[0], x, z);
    const Verdict open = vanknock::Open(s, 3, 50.0, Make(x, kFloorY, z, 0.0f, -1.0f));
    const bool passed = vanknock::GameThrow(s, 3, 50.05);
    float bx, bz, fx, fz;
    OffCar(vanknock::kCars[1], 0, -1, 1.0f, bx, bz);
    Toward(vanknock::kCars[1], bx, bz, fx, fz);
    const Verdict after = vanknock::Open(s, 3, 50.1, Make(bx, kFloorY, bz, fx, fz));
    const bool scene = vanknock::Scene(s, 54.5), over = vanknock::Scene(s, 54.6);
    Report("v7", "the game's own first", open == Verdict::kGameOwn && passed && after == Verdict::kAlready && scene && !over && !s.byMod,
           "in zone A as the window opens: %s; its throw %s; a try in the band after it: %s; its scene 4.45 s on %s, 4.55 s on %s",
           vanknock::VerdictName(open), passed ? "passed on" : "DROPPED", vanknock::VerdictName(after), scene ? "on" : "OFF", over ? "STILL ON" : "over");
}

void RowWindow() {
    vanknock::State s;
    float x, z, fx, fz;
    OffCar(vanknock::kCars[1], 0, 1, 2.0f, x, z);  // 2 m off the other car's street side, facing it (the way back into the street)
    Toward(vanknock::kCars[1], x, z, fx, fz);
    const vanknock::Soldier soldier = Make(x, kFloorY, z, fx, fz);
    const Verdict none = vanknock::Try(s, 10.0, soldier);
    float farX, farZ;
    OffCar(vanknock::kCars[1], 0, 1, 6.0f, farX, farZ);  // the window opened with the feet 6 m off the other car's street side
    const Verdict opened = vanknock::Open(s, 1, 10.0, Make(farX, kFloorY, farZ, fx, fz));
    const Verdict within = vanknock::Try(s, 10.2, soldier), past = vanknock::Try(s, 10.3, soldier), before = vanknock::Try(s, 9.9, soldier);
    Report("v8", "the window", none == Verdict::kNoWindow && opened == Verdict::kTooFar && within == Verdict::kThrow && past == Verdict::kNoWindow &&
                                   before == Verdict::kNoWindow,
           "no window: %s; opened 6 m off: %s; 0.2 s on, 2 m off: %s; 0.3 s on: %s; 0.1 s before it opened: %s", vanknock::VerdictName(none),
           vanknock::VerdictName(opened), vanknock::VerdictName(within), vanknock::VerdictName(past), vanknock::VerdictName(before));
}

void RowLifeInScene() {
    vanknock::State s;
    float x, z, fx, fz;
    OffCar(vanknock::kCars[0], 1, 1, 1.0f, x, z);
    Toward(vanknock::kCars[0], x, z, fx, fz);
    vanknock::Open(s, 4, 20.0, Make(x, kFloorY, z, fx, fz));
    vanknock::ThrownByMod(s, 20.0);
    const bool gameMid = vanknock::GameThrow(s, 5, 20.2);  // the soldier found again 0.2 s into the throw: still the one thrown
    const bool keptMid = s.thrown && s.life == 4;
    vanknock::Life(s, 5, 25.0);  // after the scene: the new life
    const bool fresh = !s.thrown && s.life == 5;
    Report("v9", "a soldier found again inside the scene", !gameMid && keptMid && fresh, "the game's own 0.2 s in, serial up: %s; the life %s; after the scene: %s",
           gameMid ? "PASSED ON" : "dropped", keptMid ? "kept" : "LOST", fresh ? "a new one" : "NOT NEW");
}

void Put32(uint8_t* d, int at, uint32_t v) {
    std::memcpy(d + at, &v, 4);
}

void RowData() {
    uint8_t d[vanknock::kSignalRead] = {};
    const auto make = [&]() {
        std::memset(d, 0, sizeof(d));
        Put32(d, 0, 0x021B0A94);  // (its vtable: not read here)
        d[8] = 308 & 0xFF, d[9] = 308 >> 8;
        d[0x0A] = 0, d[0x0B] = 3;
        Put32(d, 0x0C, 1);  // Realm_Client (not read)
        Put32(d, 0x10, 357094778u);
        Put32(d, 0x14, 0xFFFFFFFFu);
        Put32(d, 0x18, 0xFFFFFFFFu);
        Put32(d, 0x1C, 0);
        Put32(d, 0x20, 0);
        d[0x24] = 1, d[0x25] = 0;
    };
    make();
    const bool right = vanknock::IsSignalData(d);
    int refused = 0, changes = 0;
    const int at[] = {0x08, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x25};
    for (int a : at) {
        make();
        d[a] ^= 1;
        ++changes;
        refused += !vanknock::IsSignalData(d);
    }
    uint8_t sync[0x0C] = {};
    sync[8] = 365 & 0xFF, sync[9] = 365 >> 8;
    const bool syncRight = vanknock::IsSyncIndex(sync);
    sync[8] ^= 2;
    const bool syncWrong = vanknock::IsSyncIndex(sync);
    Report("v10", "the game's data as the level has it", right && refused == changes && syncRight && !syncWrong,
           "the signal's record %s, %d of %d changed fields refused; the sync's index 365 %s, another %s", right ? "taken" : "REFUSED", refused, changes,
           syncRight ? "taken" : "REFUSED", syncWrong ? "TAKEN" : "refused");
}

void RowNoFeet() {
    const float nan = std::nanf("");
    vanknock::Soldier unread = Make(-471.9f, kFloorY, -2019.0f + kShift, 0.0f, 1.0f);
    unread.have = false;
    const Verdict a = vanknock::Judge(unread).verdict;
    const Verdict b = vanknock::Judge(Make(nan, kFloorY, -2017.0f + kShift, 0.0f, 1.0f)).verdict;
    const Verdict c = vanknock::Judge(Make(-471.9f, kFloorY, -2019.0f + kShift, nan, 1.0f)).verdict;
    const Verdict d = vanknock::Judge(Make(-471.9f, kFloorY, -2019.0f + kShift, 0.0f, 0.0f)).verdict;
    vanknock::State s;
    const Verdict e = vanknock::Open(s, 1, 1.0, unread);
    const bool facingWorks = vanknock::Judge(Make(-471.9f, kFloorY, -2019.0f + kShift, 0.0f, 1.0f)).verdict == Verdict::kThrow;
    Report("v11", "the soldier not read", a == Verdict::kNoFeet && b == Verdict::kNoFeet && c == Verdict::kNoFeet && d == Verdict::kNoFeet &&
                                              e == Verdict::kNoFeet && !s.thrown && facingWorks,
           "not read: %s; the feet not a number: %s; the facing not a number: %s; no facing along the ground: %s; a window with it unread: %s, nothing "
           "thrown; the same place read, facing the van: %s",
           vanknock::VerdictName(a), vanknock::VerdictName(b), vanknock::VerdictName(c), vanknock::VerdictName(d), vanknock::VerdictName(e),
           facingWorks ? "thrown" : "NOT THROWN");
}

void RowPlaces() {
    // Zone A's nearest point to the van's outline, zone B's to each car (its points and its edges' middles).
    const auto nearest = [](const vanknock::Zone& zone, const vanknock::Car& car) {
        float best = 1e9f;
        for (int i = 0; i < zone.count; ++i) {
            const int j = (i + 1) % zone.count;
            for (int k = 0; k <= 10; ++k) {
                const float t = k / 10.0f;
                best = std::fmin(best, vanknock::CarDistance(car, zone.x[i] + t * (zone.x[j] - zone.x[i]), zone.z[i] + t * (zone.z[j] - zone.z[i])));
            }
        }
        return best;
    };
    const float aVan = nearest(vanknock::kZones[0], vanknock::kCars[0]), bVan = nearest(vanknock::kZones[1], vanknock::kCars[0]),
                bOther = nearest(vanknock::kZones[1], vanknock::kCars[1]);
    float ax, az, bx, bz;
    Middle(vanknock::kZones[0], ax, az);
    Middle(vanknock::kZones[1], bx, bz);
    const vanknock::Car &van = vanknock::kCars[0], &other = vanknock::kCars[1];
    // The van's outline along z (its four corners), and each zone's span along z: both zones span it (they straddle the van's ends).
    float vanZ0 = 1e9f, vanZ1 = -1e9f;
    for (float lx : {van.minX, van.maxX})
        for (float lz : {van.minZ, van.maxZ}) {
            const float z = van.z + lx * van.rightZ + lz * van.forwardZ;
            vanZ0 = std::fmin(vanZ0, z), vanZ1 = std::fmax(vanZ1, z);
        }
    bool span = true;
    for (const vanknock::Zone& zone : vanknock::kZones) {
        float z0 = 1e9f, z1 = -1e9f;
        for (int i = 0; i < zone.count; ++i)
            z0 = std::fmin(z0, zone.z[i]), z1 = std::fmax(z1, zone.z[i]);
        span = span && z0 < vanZ0 && z1 > vanZ1;
    }
    const float vanBack = van.x + van.minZ * van.forwardX;  // the van's back end along x (it faces -x)
    const float vanFront = van.x + van.maxZ * van.forwardX;
    const bool backEnd = ax > vanBack;
    const bool between = bx < vanFront && bx > other.x;
    const float apart = std::fabs(van.x - other.x);
    Report("v12", "the level's own places agree with the moved cars",
           aVan < 1.5f && bVan < 1.5f && bOther < 0.5f && span && backEnd && between && std::fabs(apart - 9.28f) < 0.05f,
           "zone A %.2f m from the van, its middle past the van's back end (x %.2f) %s; zone B %.2f m from the van and %.2f m from the other car, "
           "between the van's front (x %.2f) and the other car %s; both zones span the van's z %.2f to %.2f %s; the cars %.2f m apart along x",
           aVan, vanBack, backEnd ? "yes" : "NO", bVan, bOther, vanFront, between ? "yes" : "NO", vanZ0, vanZ1, span ? "yes" : "NO", apart);
}

// ---- v13: the wiring, from src ----
std::string ReadText(const char* path) {
    std::string text;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return text;
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        text.append(buffer, n);
    std::fclose(f);
    std::string out;
    out.reserve(text.size());
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}
std::string Source(const char* name) {
    for (const char* prefix : {"src/", "../src/", "../../src/"}) {
        std::string t = ReadText((std::string(prefix) + name).c_str());
        if (!t.empty())
            return t;
    }
    return {};
}
size_t Find(const std::string& text, const char* what, size_t from = 0) {
    return text.find(what, from);
}

void RowWiring() {
    const std::string run = Source("vanknockrun.cpp");
    if (run.empty()) {
        std::printf("v13  SKIP  the wiring | no src\\vanknockrun.cpp here (run from the project folder or a lane's with it)\n");
        return;
    }
    const std::string skin = Source("skin.cpp"), hands = Source("hands.cpp"), xr = Source("xr_runtime.cpp"), cmake = [] {
        for (const char* p : {"CMakeLists.txt", "../CMakeLists.txt", "../../CMakeLists.txt"}) {
            std::string t = ReadText(p);
            if (!t.empty())
                return t;
        }
        return std::string();
    }();
    int wrong = 0;
    char said[1024] = "";
    const auto check = [&](bool ok, const char* what) {
        if (!ok) {
            ++wrong;
            std::snprintf(said + std::strlen(said), sizeof(said) - std::strlen(said), "%s; ", what);
        }
    };
    // The word: read standing alone, handed on after the loop, off with no file.
    check(Find(skin, "weaponwords::WordAt(line, \"vanknock\")") != std::string::npos, "skin.cpp doesn't read \"vanknock\" standing alone");
    check(Find(skin, "vanknock::SetOn(vanKnock != 0, vanKnockBurst)") != std::string::npos, "skin.cpp doesn't hand the line on");
    check(Find(skin, "int vanKnock = 1;") != std::string::npos, "the word isn't on without its line (on by default since the owner's try of 2026-12-03)");
    check(Find(skin, "vanknock::SetOn(true);") != std::string::npos, "the word isn't on with no weapon.txt");
    // Off by default: the switch starts off; the hooks only from OnFrame with it on, and only after every check.
    check(Find(run, "std::atomic<bool> g_on{false};") != std::string::npos, "the switch doesn't start off");
    const size_t hook = Find(run, "void Hook() {"), firstWrong = Find(run, "FirstWrong()", hook), create = Find(run, "MH_CreateHook", hook);
    check(hook != std::string::npos && firstWrong != std::string::npos && create != std::string::npos && firstWrong < create,
          "the hooks aren't put on after the checks");
    const size_t onFrame = Find(run, "void OnFrame() {"), onFrameHook = Find(run, "Hook();", onFrame), onBranch = Find(run, "if (on) {", onFrame);
    check(onFrame != std::string::npos && onBranch != std::string::npos && onFrameHook != std::string::npos && onBranch < onFrameHook,
          "OnFrame hooks without the word on");
    // The sync's own handler first, then the mod's; the throw by the game's own handler past the hook.
    const size_t sync = Find(run, "void __fastcall SyncHook("), original = Find(run, "g_syncOriginal(self, edx, event);", sync),
                 ours = Find(run, "OnSyncIn(", sync);
    check(sync != std::string::npos && original != std::string::npos && ours != std::string::npos && original < ours, "the sync's own handler isn't first");
    check(Find(run, "g_signalOriginal(reinterpret_cast<void*>(signal), nullptr, event);") != std::string::npos, "the throw isn't the game's own handler's");
    // The soldier's facing read (its forward row along the ground) and judged with the feet at the window (the way back).
    const size_t onSyncIn = Find(run, "void OnSyncIn(uint32_t self) {"), read = Find(run, "SoldierRead(g_soldier.load(std::memory_order_relaxed), soldier);", onSyncIn),
                 open = Find(run, "vanknock::Open(g_state, life, Seconds(nowMs), soldier, &place);", onSyncIn);
    check(onSyncIn != std::string::npos && read != std::string::npos && open != std::string::npos && read < open, "the window isn't judged with the soldier read");
    check(Find(run, "out.facing[0] = m[8] / ground, out.facing[1] = m[10] / ground;") != std::string::npos, "the facing isn't the forward row's");
    // The free hands' early return through the scene, after the seat's; the seat's per-eye path through it; OnFrame each frame; the source built.
    const size_t seat = Find(hands, "if (mountseat::Quiet(mountgun::kFreeHands)) {"), scene = Find(hands, "if (vanknock::InScene()) {", seat),
                 sceneHands = Find(hands, "skin::SetHands(nullptr);", scene), steer = Find(hands, "// Seconds since the last frame here", scene);
    check(seat != std::string::npos && scene != std::string::npos && sceneHands != std::string::npos && steer != std::string::npos && sceneHands < steer,
          "hands.cpp's scene return isn't there before the free hands");
    check(Find(skin, "return mode ? mode : vanknock::InScene() ? 1 : 0;") != std::string::npos && Find(skin, "return SeatArmsMode() != 0 && views::Active();") !=
                                                                                                    std::string::npos &&
              Find(skin, "void SeatBody(uint8_t* data, UINT size) {\n    const int mode = SeatArmsMode();") != std::string::npos,
          "skin.cpp's per-eye path doesn't take the scene");
    check(Find(skin, "if (!draw || mountseat::ArmsMode() != 1 || camera::BodyTurnWanted())") != std::string::npos, "the seat's fold isn't a seat's alone");
    check(Find(xr, "vanknock::OnFrame();") != std::string::npos, "xr_runtime.cpp doesn't call OnFrame");
    check(Find(cmake, "src/vanknockrun.cpp") != std::string::npos, "CMakeLists.txt doesn't build vanknockrun.cpp");
    Report("v13", "the wiring", wrong == 0, "%s%d wrong", said, wrong);
}

// ---- v14: the way back at the check's places ----
void RowWayBack() {
    int wrong = 0;
    char said[1536] = "";
    const auto expect = [&](const char* what, float x, float y, float z, float fx, float fz, Verdict want, int blocker) {
        const float n = std::sqrt(fx * fx + fz * fz);
        vanknock::Place p;
        const Verdict v = At(x, y, z, fx / n, fz / n, &p);
        const bool ok = v == want && (want != Verdict::kNoRoom || p.blocker == blocker);
        wrong += !ok;
        std::snprintf(said + std::strlen(said), sizeof(said) - std::strlen(said), "%s%s: %s%s%s; ", ok ? "" : "WRONG ", what, vanknock::VerdictName(v),
                      p.blocker >= 0 ? ", " : "", p.blocker >= 0 ? vanknock::kCars[p.blocker].name : "");
    };
    // (a) the street side, 1.49 m south of the van's side (the owner's hand-over place), moved with the van.
    expect("(a) facing the street", -471.9f, kFloorY, -2019.4f + kShift, 0.0f, -1.0f, Verdict::kNoRoom, 0);
    expect("(a) facing the van", -471.9f, kFloorY, -2019.4f + kShift, 0.0f, 1.0f, Verdict::kThrow, -1);
    expect("(a) facing west", -471.9f, kFloorY, -2019.4f + kShift, -1.0f, 0.0f, Verdict::kThrow, -1);
    expect("(a) facing east", -471.9f, kFloorY, -2019.4f + kShift, 1.0f, 0.0f, Verdict::kThrow, -1);
    expect("(a) half-turned to the street", -471.9f, kFloorY, -2019.4f + kShift, -1.0f, -1.0f, Verdict::kNoRoom, 0);  // (the van's side 2.1 m back on the slant)
    // (b) 0.6 m west of the van's front bumper (x -473.98), 0.5 m short of zone B's east edge (x -475.13 there: zone B, unmoved, now covers a step
    // farther west); (c) a step west of the other car's rear.
    expect("(b) facing the van", -474.6f, kFloorY, -2017.0f + kShift, 1.0f, 0.0f, Verdict::kThrow, -1);
    expect("(b) facing away", -474.6f, kFloorY, -2017.0f + kShift, -1.0f, 0.0f, Verdict::kNoRoom, 0);
    expect("(c) facing the other car", -485.0f, kFloorY, -2017.9f + kShift, 1.0f, 0.0f, Verdict::kThrow, -1);
    expect("(c) facing away", -485.0f, kFloorY, -2017.9f + kShift, -1.0f, 0.0f, Verdict::kNoRoom, 1);
    // Between the cars' fronts, 2.4 m from each: with the cars moved it is deep inside zone B, the game's own whatever the facing.
    expect("between, facing the van", -476.4f, kFloorY, -2017.4f + kShift, 1.0f, 0.0f, Verdict::kGameOwn, -1);
    expect("between, facing the garage", -476.4f, kFloorY, -2017.4f + kShift, 0.0f, 1.0f, Verdict::kGameOwn, -1);
    // On the van's roof: the way back passes over the van (the other car 9 m off).
    expect("on the van's roof facing the street", vanknock::kCars[0].x, vanknock::kFloor + vanknock::kCars[0].top + 0.05f, vanknock::kCars[0].z, 0.0f, -1.0f,
           Verdict::kThrow, -1);
    Report("v14", "the way back at the check's places", wrong == 0, "%s%d wrong", said, wrong);
}

// ---- v15: SegmentDistance against a 1 mm walk ----
void RowSegment() {
    int wrong = 0, cases = 0, crossing = 0;
    float worst = 0.0f;
    for (int c = 0; c < 2; ++c) {
        const vanknock::Car& car = vanknock::kCars[c];
        for (int ix = -6; ix <= 6; ++ix)
            for (int iz = -6; iz <= 6; ++iz)
                for (int k = 0; k < 8; ++k) {
                    const float ax = car.x + 0.5f * static_cast<float>(ix), az = car.z + 0.5f * static_cast<float>(iz);
                    const float angle = 0.785398f * static_cast<float>(k) + 0.1f;
                    const float bx = ax + vanknock::kRoom * std::cos(angle), bz = az + vanknock::kRoom * std::sin(angle);
                    const float exact = vanknock::SegmentDistance(car, ax, az, bx, bz);
                    float walked = 1e30f;
                    for (int i = 0; i <= 2500; ++i) {
                        const float t = static_cast<float>(i) / 2500.0f;
                        walked = std::fmin(walked, vanknock::CarDistance(car, ax + t * (bx - ax), az + t * (bz - az)));
                    }
                    ++cases;
                    crossing += exact == 0.0f;
                    const float off = std::fabs(exact - walked);
                    worst = std::fmax(worst, off);
                    if (off > 0.002f || exact > walked + 5e-4f)  // (the walk only ever finds a distance as near or farther; floats near x -2017: 0.25 mm)
                        ++wrong;
                }
    }
    // Straight through each car's middle, end to end: 0.
    int through = 0;
    for (int c = 0; c < 2; ++c) {
        const vanknock::Car& car = vanknock::kCars[c];
        through += vanknock::SegmentDistance(car, car.x - 4.0f * car.forwardX, car.z - 4.0f * car.forwardZ, car.x + 4.0f * car.forwardX,
                                             car.z + 4.0f * car.forwardZ) == 0.0f;
    }
    Report("v15", "the way's distance to a car", wrong == 0 && through == 2 && crossing > 0,
           "%d of %d segments (2.5 m, 8 ways, from a 6 x 6 m grid round each car) off the 1 mm walk by more than 2 mm (the worst %.4f m); %d of them "
           "crossing a car (0); end to end through each car's middle 0: %d of 2",
           wrong, cases, worst, crossing, through);
}

// ---- v16: the owner's own places of 2026-12-03 ----
void RowOwnerMarks() {
    struct Spot {
        const char* what;
        float x, y, z, fx, fz;
        float logged;  // m from the data's (unmoved) van, as the game's log said (0: not a window)
    };
    const Spot spots[] = {
        {"life 2's window", -469.42f, 76.43f, -2011.91f, -0.23f, -0.97f, 4.33f},
        {"life 3's window", -469.16f, 76.43f, -2012.81f, -0.15f, -0.99f, 3.46f},
        {"life 4's window", -469.78f, 76.43f, -2011.96f, -0.56f, -0.83f, 4.26f},
        {"the door side's middle", -472.17f, 76.42f, -2011.86f, -0.54f, -0.84f, 0.0f},
        {"the door side's middle again", -472.23f, 76.42f, -2011.77f, -0.22f, -0.98f, 0.0f},
        {"the east-end corner", -469.79f, 76.43f, -2011.97f, -0.15f, -0.99f, 0.0f},
        {"the east-end corner again", -469.78f, 76.43f, -2011.96f, -0.34f, -0.94f, 0.0f},
    };
    vanknock::Car unmoved = vanknock::kCars[0];
    unmoved.z -= vanknock::kCarShiftZ;
    int wrong = 0;
    char said[2048] = "";
    for (const Spot& s : spots) {
        const float n = std::sqrt(s.fx * s.fx + s.fz * s.fz);
        vanknock::Place p;
        const Verdict v = At(s.x, s.y, s.z, s.fx / n, s.fz / n, &p);
        const float before = vanknock::CarDistance(unmoved, s.x, s.z);
        const bool ok = v == Verdict::kThrow && p.car == 0 && p.wayJudged && p.blocker < 0 && p.gap >= vanknock::kRoomSide &&
                        (s.logged == 0.0f || std::fabs(before - s.logged) < 0.02f);
        wrong += !ok;
        std::snprintf(said + std::strlen(said), sizeof(said) - std::strlen(said), "%s%s: %.2f m from the van (the data's %.2f), %s, the way back %.2f m "
                      "clear; ", ok ? "" : "WRONG ", s.what, p.distance, before, vanknock::VerdictName(v), p.gap);
    }
    Report("v16", "the owner's own places of 2026-12-03", wrong == 0, "%s%d wrong", said, wrong);
}

}  // namespace

int main() {
    RowZones();
    RowBand();
    RowOwner();
    RowZoneFirst();
    RowHeight();
    RowOnce();
    RowGameFirst();
    RowWindow();
    RowLifeInScene();
    RowData();
    RowNoFeet();
    RowPlaces();
    RowWiring();
    RowWayBack();
    RowSegment();
    RowOwnerMarks();
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
