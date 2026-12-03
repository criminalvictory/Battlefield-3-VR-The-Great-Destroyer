#pragma once
// The van's knock-back in Operation Swordbreaker's parking lot, over the whole of both cars' sides and ends (weapon.txt "vanknock 1"; OFF by default
// till its check in the game passes: docs/research/missions/swordbreaker.md, "The van's knock-back").
//
// The owner, 2026-12-02: after "I don't like it, it's too quiet", the sniped soldier and the drag, an RPG hits the white van; in the game on a monitor a
// player near the van is thrown back (arms and legs seen as they land). In VR it never fired for them: "I would like to recover it where if the RPG
// does hit the van and you're around that perimeter, it at least launches you back", at the right depth in both eyes.
//
// The game's own logic (read from the level's data on disk, 2026-12-02 and 2026-12-03: Levels/SP_Earthquake/ParkingLot, ParkingLotSurroundings):
//   - the first shot of anyone landing in either car's box (UnderFireTriggerEntityData 303a95aa / 5ebf9bd6, radius 5, RunOnce) goes out of the
//     surroundings' interface (-1460531404) into the parking lot's (956750901), to the client's EventSyncEntity 6a57b091 (index 365) as its In
//     (0xA23A0E7C): the sync tells the server, whose Out enables GeometryTriggerEntityData 8cbac49b (players only, RunOnce) and starts a 0.25 s
//     DelayEntityData (87f23365) that disables it again: the game's own window;
//   - in that window, the soldier's FEET inside zone A (VolumeVectorShapeData 31297a36: off the van's back end, the east) or zone B (b0172702:
//     between the van's front and the other car) send the trigger's OnEnter to the client's AnimationSignalEntityData 624b1236
//     (index 308) as its event 434301581 (0x19E2EA8D): the signal (its Ant asset 357094778, "CarExplosion1P Anim", 120 frames of the whole
//     skeleton) played on the player's soldier: the throw. No health, damage or stance check (god mode is not why it never fired: the owner stood
//     beside the van's side or just off zone A's edge, outside both zones).
// The mod's addition: as the game's own window opens (the sync's In, on the game's own thread, where the game itself delivers it), the feet within kBand
// of either car's outline (both sides and both ends), and not inside zone A or B (by more than kZoneEdge: there the game throws by its own zone), and
// the throw's way back clear of both cars (kRoom, below): the mod delivers the game's own event 434301581 to the game's own signal entity (its own
// handler, as the trigger's OnEnter reaches it), so the game's own animation plays. Once a life at most (a checkpoint's load is a new one, as the
// game's RunOnce is): a throw of the game's own after the mod's in the same life (the feet stepping into a zone within the window) is dropped, never a
// second throw; once the game's own has thrown, the mod throws nothing. Decided once, as the window opens (no frame of the game's thread comes to the
// mod in the next 0.25 s): a player walking into the band in those 0.25 s isn't thrown (the game's own zones still throw).
//
// The way back (the review of 2026-12-03): the animation throws the soldier BACK, against where he faces. The game's own zones lie off the van's two
// ends (zone B up to the other car's front), where a player in cover faces the van: its throw goes away from it. The band has no such side: beside
// the van a player facing away from it (the RPG's side, say) has the van behind him, and thrown back he would land in it. So the
// mod throws only when the way back is clear: kRoom along the ground against the soldier's facing (his transform's forward row), kRoomSide either
// side of it, clear of both cars' outlines (a car counted only with the feet under its roof). Facing the van beside it: thrown away from it; facing
// away from it there: not thrown.
//
// The throw's scene (kScene from the throw, the mod's or the game's own): the free hands sleep and hand nothing to the draws (hands.cpp, as in a gun's
// seat: the game's own arms and legs drawn as it animates them, never the tracked hands over them, nothing hidden); the game's first-person views made
// from one camera for both eyes are placed for each eye by the seat's path (skin.cpp SeatBody, seatbody.h: told by where they are) when the throw's
// pictures are the player's own camera's; when they are a scripted camera's, the body lock does it (skin.cpp LockBody, bodystereo) as in every
// scene. The view: the game's camera place (the thrown body's) with the head's own pose on it, as in all play.
//
// Pure: no game, no Windows. vanknockrun.cpp runs it in the game; tools/vanknocktest.cpp checks the band, the zones, the way back, once a life and the
// window.

#include <cmath>
#include <cstdint>

namespace vanknock {

// ---- the game's own, from the level's data ----
// The zones: VolumeVectorShapeData points in the world (GeometryTransform and Transform identity), a prism from the floor up its Height.
struct Zone {
    const char* name;
    int count;
    float x[6], z[6];
    float base, height;
};
inline constexpr Zone kZones[2] = {
    {"zone A (the van's back end)", 6,
     {-469.403f, -468.855f, -464.445f, -464.316f, -465.75f, -468.576f},
     {-2011.25f, -2014.6f, -2015.7f, -2011.45f, -2008.58f, -2008.67f},
     76.423f, 3.0f},
    {"zone B (between the van's front and the other car)", 6,
     {-478.011f, -474.987f, -475.245f, -475.868f, -478.45f, -479.719f},
     {-2015.49f, -2015.37f, -2011.42f, -2008.64f, -2008.91f, -2010.81f},
     76.423f, 4.0f},
};

// Where the cars really stand: the data's places moved north (+z) by this, measured in the game 2026-12-03 (main de3d27c, the owner in the headset).
// The props' places come from layer1_parkinglotsurroundingprops, placed with an identity transform in ParkingLotSurroundings; ParkingLotSurroundings'
// own placement in the level wasn't in the study's dump, and it moves both cars alike (one layer: the same shift for both).
//   - The window opened three times with the owner right at the van facing it, each "farther than the band" from the data's van: life 2 feet
//     (-469.42, -2011.91) facing (-0.23, -0.97), 4.33 m from the van's outline, 0.12 m outside zone A's edge; life 3 (-469.16, -2012.81) facing
//     (-0.15, -0.99), 3.46 m, 0.02 m outside zone A; life 4 (-469.78, -2011.96) facing (-0.56, -0.83), 4.26 m, 0.49 m from zone A.
//   - Then he marked the van by touching it, facing it (the soldier's place read from the game's memory): the middle of its door side (-472.17,
//     76.42, -2011.86) facing (-0.54, -0.84) and (-472.23, 76.42, -2011.77) facing (-0.22, -0.98); its east-end corner (the end next to zone A, "its
//     front corner") (-469.79, 76.43, -2011.97) facing (-0.15, -0.99) and (-469.78, 76.43, -2011.96) facing (-0.34, -0.94).
//   - So its x is as the data has it (its east end at about -469.8: the data's -469.77) and its door side is at about z -2012.3 (a standing soldier's
//     feet about 0.35-0.45 m from what his body touches), where the data has it at -2016.14: 3.85 m north. Its middle at about z -2013.2 (the data's
//     -2017.03). The zones A and B (the ParkingLot sub-level's logic, not moved) agree with the moved place: they straddle the van's two ends over
//     z -2015.7 to -2008.6.
constexpr float kCarShiftZ = 3.85f;  // m along +z, both cars; along x none

// The cars (ParkingLotSurroundings' ReferenceObjectData, each a prop's BlueprintTransform, moved by kCarShiftZ): their place on the floor, their right
// (the mesh's x) and forward (its z) along the ground, their mesh's box in those and its height over the floor (the first LOD's MeshSet bounds, read
// with tools/gamesounds --mesh 2026-12-03).
struct Car {
    const char* name;
    float x, z;
    float rightX, rightZ, forwardX, forwardZ;
    float minX, maxX, minZ, maxZ;
    float top;  // m over the floor: its roof
};
inline constexpr Car kCars[2] = {
    // 28e30bfc: props/vehicles/civiliancar_04 (the van the RPG hits; its under-fire trigger 303a95aa), facing -x: 4.22 m long, 1.76 m wide, 1.42 m
    // high. The data's place (-471.909, 76.423, -2017.03): moved, (-471.909, -2013.18).
    {"the van", -471.909f, -2017.03f + kCarShiftZ, 0.0385094f, 0.999258f, -0.999258f, 0.0385094f, -0.880f, 0.884f, -2.146f, 2.071f, 1.42f},
    // 78b6730d: props/vehicles/civiliancar_03 (variation v1; its under-fire trigger 5ebf9bd6), facing +x: 4.72 m long, 2.10 m wide, 1.50 m high.
    // The data's place (-481.187, 76.423, -2017.76): moved, (-481.187, -2013.91).
    {"the other car", -481.187f, -2017.76f + kCarShiftZ, 0.043539f, -0.999052f, 0.999052f, 0.043539f, -1.000f, 1.103f, -2.368f, 2.348f, 1.50f},
};

constexpr float kFloor = 76.423f;   // m: the lot's floor (the zones' base, both cars' place)
constexpr float kBand = 2.5f;       // m from either car's outline along the ground: the owner's "around that perimeter"
constexpr float kBelow = 1.0f;      // m: the feet at most this far under the floor ...
constexpr float kAbove = 3.0f;      // ... and this far over it (zone A's own height: a car's roof is in, the garage's first floor isn't)
constexpr float kZoneEdge = 0.15f;  // m: the feet this far inside a zone's edge are the game's own throw; nearer its edge (either side) the mod's
                                    // (where the game's own test and this one could differ: a throw of the game's after the mod's is dropped)
constexpr float kRoom = 2.5f;       // m: the throw's way back along the ground, against the facing, kept clear of both cars (TAKEN, not read: the
                                    // animation's travel isn't read; the check in the game logs each throw's travel, feet and camera, to set it)
constexpr float kRoomSide = 0.35f;  // m: ... this far either side of it (the soldier's half width, about)
constexpr double kWindow = 0.25;    // s: the game's own window (DelayEntityData 87f23365's Delay)
constexpr double kScene = 4.5;      // s: the throw's scene (120 frames at 30 a second = 4.0 s, and 0.5 s for the get-up's last frames)

// ---- the game's own, in its code (bf3.exe 1.6.0.0, read in build\bf3_mem.exe 2026-12-03; vanknock.cpp proves each before it hooks) ----
constexpr uint32_t kSyncIn = 0xA23A0E7Cu;      // EventSyncEntity's In (-1573253508)
constexpr uint32_t kThrowEvent = 0x19E2EA8Du;  // the signal's event the trigger's OnEnter sends (434301581)
constexpr int kSyncIndex = 365;                // the parking lot's sync (6a57b091): its data's IndexInBlueprint
constexpr int kSignalIndex = 308;              // the knock-back's signal (624b1236): likewise
constexpr int32_t kSignalAsset = 357094778;    // its Signal (AntRef AssetId): "CarExplosion1P Anim"
// AnimationSignalEntityData (0x28 bytes; its field table at 0x0242DC50): Realm +0x0C, Signal +0x10, IntGameState +0x14, FloatGameState +0x18,
// ValueInt +0x1C, ValueFloat +0x20, Reset +0x24, Continuous +0x25. GameObjectData's IndexInBlueprint (16 bits) at +0x08.
constexpr uint32_t kDataIndex = 0x08, kSignalAt = 0x10, kSignalRead = 0x28;
// The signal's data as the level has it: words 0x10-0x23 and the two flags.
inline bool IsSignalData(const uint8_t* d) {
    int32_t w[5];
    for (int i = 0; i < 5; ++i)
        w[i] = static_cast<int32_t>(static_cast<uint32_t>(d[kSignalAt + 4 * i]) | static_cast<uint32_t>(d[kSignalAt + 4 * i + 1]) << 8 |
                                    static_cast<uint32_t>(d[kSignalAt + 4 * i + 2]) << 16 | static_cast<uint32_t>(d[kSignalAt + 4 * i + 3]) << 24);
    const int index = static_cast<int16_t>(static_cast<uint16_t>(d[kDataIndex] | d[kDataIndex + 1] << 8));
    // (ValueFloat 0.0f is the word 0.)
    return index == kSignalIndex && w[0] == kSignalAsset && w[1] == -1 && w[2] == -1 && w[3] == 0 && w[4] == 0 && d[0x24] == 1 && d[0x25] == 0;
}
inline bool IsSyncIndex(const uint8_t* d) {
    return static_cast<int16_t>(static_cast<uint16_t>(d[kDataIndex] | d[kDataIndex + 1] << 8)) == kSyncIndex;
}

// ---- where the feet are ----
// Inside a zone's outline (its points in order, closed), along the ground: the crossing rule.
inline bool InsideOutline(const Zone& zone, float x, float z) {
    bool in = false;
    for (int i = 0, j = zone.count - 1; i < zone.count; j = i++) {
        const float xi = zone.x[i], zi = zone.z[i], xj = zone.x[j], zj = zone.z[j];
        if ((zi > z) != (zj > z) && x < (xj - xi) * (z - zi) / (zj - zi) + xi)
            in = !in;
    }
    return in;
}
// The distance along the ground from a point to the nearest edge of a zone's outline.
inline float EdgeDistance(const Zone& zone, float x, float z) {
    float best = 1e30f;
    for (int i = 0, j = zone.count - 1; i < zone.count; j = i++) {
        const float ax = zone.x[j], az = zone.z[j], bx = zone.x[i], bz = zone.z[i];
        const float ex = bx - ax, ez = bz - az, length = ex * ex + ez * ez;
        float t = length > 0.0f ? ((x - ax) * ex + (z - az) * ez) / length : 0.0f;
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        const float dx = x - (ax + t * ex), dz = z - (az + t * ez);
        best = std::fmin(best, std::sqrt(dx * dx + dz * dz));
    }
    return best;
}
// The feet inside the zone as the game takes them: the outline, and from its floor up its height.
inline bool InZone(const Zone& zone, float x, float y, float z) {
    return InsideOutline(zone, x, z) && y >= zone.base && y <= zone.base + zone.height;
}
// The distance along the ground from a point to a car's outline (0 inside it).
inline float CarDistance(const Car& car, float x, float z) {
    const float dx = x - car.x, dz = z - car.z;
    const float lx = dx * car.rightX + dz * car.rightZ, lz = dx * car.forwardX + dz * car.forwardZ;
    const float ox = lx < car.minX ? car.minX - lx : lx > car.maxX ? lx - car.maxX : 0.0f;
    const float oz = lz < car.minZ ? car.minZ - lz : lz > car.maxZ ? lz - car.maxZ : 0.0f;
    return std::sqrt(ox * ox + oz * oz);
}
// The distance along the ground from the segment a-b to a car's outline (0 where it touches or crosses it).
inline float SegmentDistance(const Car& car, float ax, float az, float bx, float bz) {
    // In the car's own axes (its right and forward unit and square to each other, so distances are kept): its outline a box.
    const float adx = ax - car.x, adz = az - car.z, bdx = bx - car.x, bdz = bz - car.z;
    const float p0x = adx * car.rightX + adz * car.rightZ, p0z = adx * car.forwardX + adz * car.forwardZ;
    const float p1x = bdx * car.rightX + bdz * car.rightZ, p1z = bdx * car.forwardX + bdz * car.forwardZ;
    const float dx = p1x - p0x, dz = p1z - p0z;
    // Any part of the segment inside the box (the segment clipped to it, slab by slab): 0.
    float t0 = 0.0f, t1 = 1.0f;
    bool crosses = true;
    const float p[4] = {-dx, dx, -dz, dz}, q[4] = {p0x - car.minX, car.maxX - p0x, p0z - car.minZ, car.maxZ - p0z};
    for (int i = 0; i < 4 && crosses; ++i) {
        if (p[i] == 0.0f) {
            crosses = q[i] >= 0.0f;  // along the slab's sides: inside it or never
        } else {
            const float t = q[i] / p[i];
            if (p[i] < 0.0f)
                t0 = std::fmax(t0, t);
            else
                t1 = std::fmin(t1, t);
            crosses = t0 <= t1;
        }
    }
    if (crosses)
        return 0.0f;
    // Apart: the nearest two points have an end of the segment or a corner of the box among them (both are convex).
    const auto boxDistance = [&car](float lx, float lz) {
        const float ox = lx < car.minX ? car.minX - lx : lx > car.maxX ? lx - car.maxX : 0.0f;
        const float oz = lz < car.minZ ? car.minZ - lz : lz > car.maxZ ? lz - car.maxZ : 0.0f;
        return std::sqrt(ox * ox + oz * oz);
    };
    float best = std::fmin(boxDistance(p0x, p0z), boxDistance(p1x, p1z));
    const float length = dx * dx + dz * dz;
    const float cx[4] = {car.minX, car.maxX, car.maxX, car.minX}, cz[4] = {car.minZ, car.minZ, car.maxZ, car.maxZ};
    for (int i = 0; i < 4; ++i) {
        float t = length > 0.0f ? ((cx[i] - p0x) * dx + (cz[i] - p0z) * dz) / length : 0.0f;
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        const float ex = cx[i] - (p0x + t * dx), ez = cz[i] - (p0z + t * dz);
        best = std::fmin(best, std::sqrt(ex * ex + ez * ez));
    }
    return best;
}
// The throw's way back from the feet (x y z) facing (fx fz) (unit, along the ground): kRoom against the facing. The car in its way: the nearest whose
// outline comes within kRoomSide of it, with the feet under its roof (over it, the way passes above); -1 none (clear). gap: the nearest counted car's
// outline's distance from the way (1e30 with none counted).
inline int InTheWay(float x, float y, float z, float fx, float fz, float* gap = nullptr) {
    const float bx = x - kRoom * fx, bz = z - kRoom * fz;
    int car = -1;
    float best = 1e30f;
    for (int i = 0; i < 2; ++i) {
        if (y >= kFloor + kCars[i].top)
            continue;
        const float d = SegmentDistance(kCars[i], x, z, bx, bz);
        if (d < best)
            best = d, car = i;
    }
    if (gap)
        *gap = best;
    return best < kRoomSide ? car : -1;
}

// The soldier as the mod reads him (vanknockrun.cpp: the server soldier's transform, rows right, up, forward, translation).
struct Soldier {
    bool have = false;     // read
    float feet[3] = {};    // m, in the world: its translation
    float facing[2] = {};  // along the ground (x, z): its forward row's, unit
};

enum class Verdict {
    kNoFeet,    // the soldier's place or facing not read (or not numbers)
    kGameOwn,   // the feet inside zone A or B by more than kZoneEdge: the game's own trigger throws, nothing of the mod's
    kThrow,     // within kBand of a car's outline, at the floor's height, not the game's own, the way back clear: the mod delivers the game's own event
    kTooFar,    // farther than kBand from both cars, or not at the floor's height
    kNoWindow,  // no window open, or past kWindow since it opened
    kAlready,   // a throw already this life (the mod's or the game's own)
    kNoRoom,    // within kBand, but a car in the throw's way back (InTheWay): not thrown, never into a car
};
inline const char* VerdictName(Verdict v) {
    switch (v) {
    case Verdict::kNoFeet: return "the soldier's place or facing not read";
    case Verdict::kGameOwn: return "inside the game's own zone (the game throws)";
    case Verdict::kThrow: return "within the band: thrown";
    case Verdict::kTooFar: return "farther than the band";
    case Verdict::kNoWindow: return "no window open";
    case Verdict::kAlready: return "thrown already this life";
    case Verdict::kNoRoom: return "within the band, a car in the way back: not thrown";
    }
    return "?";
}

// Where the feet are, said: the verdict of the place alone, the nearest car and its distance, the zone they're in, the way back.
struct Place {
    Verdict verdict = Verdict::kNoFeet;
    int car = -1;           // the nearest car (kCars)
    float distance = 0.0f;  // m to its outline
    int zone = -1;          // the zone the feet are in (kZones), -1 none
    float edge = 0.0f;      // m from that zone's edge (inside), or from the nearest zone's (outside)
    bool wayJudged = false; // the way back looked at (within the band, at the floor's height, not the game's own)
    int blocker = -1;       // the car in the way back (kCars), -1 none
    float gap = 0.0f;       // m: the nearest counted car's outline from the way back
};
inline Place Judge(const Soldier& soldier) {
    Place p;
    const float* feet = soldier.feet;
    if (!soldier.have || !std::isfinite(feet[0]) || !std::isfinite(feet[1]) || !std::isfinite(feet[2]) || !std::isfinite(soldier.facing[0]) ||
        !std::isfinite(soldier.facing[1]))
        return p;
    const float facing = std::sqrt(soldier.facing[0] * soldier.facing[0] + soldier.facing[1] * soldier.facing[1]);
    if (!(facing > 0.5f))  // (a standing soldier's forward row is level and unit: no direction along the ground is no facing)
        return p;
    const float fx = soldier.facing[0] / facing, fz = soldier.facing[1] / facing;
    const float x = feet[0], y = feet[1], z = feet[2];
    p.edge = 1e30f;
    for (int i = 0; i < 2; ++i) {
        const float d = EdgeDistance(kZones[i], x, z);
        if (InZone(kZones[i], x, y, z)) {
            p.zone = i;
            p.edge = d;
            break;
        }
        p.edge = std::fmin(p.edge, d);
    }
    for (int i = 0; i < 2; ++i) {
        const float d = CarDistance(kCars[i], x, z);
        if (p.car < 0 || d < p.distance)
            p.car = i, p.distance = d;
    }
    if (p.zone >= 0 && p.edge > kZoneEdge) {
        p.verdict = Verdict::kGameOwn;
        return p;
    }
    const bool height = y >= kFloor - kBelow && y <= kFloor + kAbove;
    if (!height || p.distance > kBand) {
        p.verdict = Verdict::kTooFar;
        return p;
    }
    p.wayJudged = true;
    p.blocker = InTheWay(x, y, z, fx, fz, &p.gap);
    p.verdict = p.blocker < 0 ? Verdict::kThrow : Verdict::kNoRoom;
    return p;
}

// ---- once a life, the window, the game's own after the mod's ----
struct State {
    bool haveLife = false;
    unsigned life = 0;          // the life it's for (god::SoldierSerial: a new life, a checkpoint's load, a level)
    bool open = false;
    double openedAt = 0.0;      // s: the game's own window, as the sync's In came
    bool thrown = false;
    bool byMod = false;         // the throw the mod's (else the game's own)
    double thrownAt = 0.0;      // s
    unsigned dropped = 0;       // the game's own throws dropped after the mod's (a second throw) this life
};
// A life of its own: all of it again (but never inside a throw's scene: a soldier found again in it is still the one thrown).
inline void Life(State& s, unsigned life, double now) {
    if (s.haveLife && s.life == life)
        return;
    if (s.haveLife && s.thrown && now >= s.thrownAt && now - s.thrownAt < kScene)
        return;
    s = State{};
    s.haveLife = true;
    s.life = life;
}
// A try while the window may be open: the place's verdict, or why not.
inline Verdict Try(State& s, double now, const Soldier& soldier, Place* placeOut = nullptr) {
    const Place p = Judge(soldier);
    if (placeOut)
        *placeOut = p;
    if (s.thrown)
        return Verdict::kAlready;
    if (!s.open || now < s.openedAt || now - s.openedAt > kWindow)
        return Verdict::kNoWindow;
    return p.verdict;
}
// The game's own window opens (the parking lot's sync's In, its bus holding the knock-back's signal): the try at once.
inline Verdict Open(State& s, unsigned life, double now, const Soldier& soldier, Place* placeOut = nullptr) {
    Life(s, life, now);
    s.open = true;
    s.openedAt = now;
    return Try(s, now, soldier, placeOut);
}
// The mod's throw went (the game's own handler took the event).
inline void ThrownByMod(State& s, double now) {
    s.thrown = true;
    s.byMod = true;
    s.thrownAt = now;
}
// The game's own throw event reaching the signal: pass it on (true), or drop it (false: the mod threw already this life, so it would be a second).
inline bool GameThrow(State& s, unsigned life, double now) {
    Life(s, life, now);
    if (s.thrown && s.byMod) {
        ++s.dropped;
        return false;
    }
    if (!s.thrown) {
        s.thrown = true;
        s.byMod = false;
        s.thrownAt = now;
    }
    return true;
}
// The throw's scene: from a throw (the mod's or the game's own) for kScene.
inline bool Scene(const State& s, double now) {
    return s.thrown && now >= s.thrownAt && now - s.thrownAt < kScene;
}

}  // namespace vanknock
