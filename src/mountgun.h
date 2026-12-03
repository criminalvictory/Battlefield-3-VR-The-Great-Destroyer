#pragma once
// The mounted gun: Operation Swordbreaker's truck .50 and Uprising's Humvee M2 held by both grips. The owner, 2026-11-18, at Swordbreaker's end ("Get on
// the 50 cal"): "held with both hands ... two grips held ... together and close ... move both of their arms ... at the same directions, like mirroring each
// other, so it can move the machine gun"; 2026-11-25: "The truck 50 cal is important as well." The design and its review: docs/research/mounted_gun.md.
// The owner's three questions there are settled: the gun goes where the hands put its handles (on the truck's post, the handles pushed left swing the barrel
// right); past the arms' reach the right stick turns, as on foot (the body's own push at the edge, "mountpush", stays off); either trigger fires while its
// grip holds a handle.
//
// Pure: no game, no Windows. src/mountseat.cpp runs it in the game; tools/mountguntest.cpp tests every rule here, against a simulated turret for the
// steering. What is here:
//   the rows: every number the seat needs, each named with the runbook's step it must come from (docs/research/mounted_gun.md section 6) and marked
//     measured or not. The dump's figure stands beside a row where the dump has one, only to check a measurement against: nothing is ever steered,
//     placed or matched on a row that isn't measured, that lacks a number it needs, or (a yes or no) that was measured as no (Ready names the first
//     such row and why, and src/mountseat.cpp says it in the log). The numbers a law takes come from the rows alone (AxisRowsOf, GeometryOf): none of
//     its own (an AxisRows or a Geometry left unfilled is refused).
//   the seat's states (4.1): on foot; another seat (any seat no row is told for: Rock's ride, Guillotine's Humvee, Kaffarov's SUV, The Great
//     Destroyer's police car: today's behaviour exactly, the review's second high finding; and a gun's seat whose steering stopped itself); the gun's
//     climb-in (the game's own scene, at most its measured length); the gun. A read missed for a moment changes nothing.
//   the quiet list (4.8): what the seat holds quiet, the one table the gates read (aim.cpp, input.cpp, hands.cpp, xr_runtime.cpp); and the right
//     stick's routing (RouteStick, input.cpp's UpdateTurn): never through the mouse in the seat, where the mouse's X is the ring's own turn (the
//     review's first high finding).
//   the handle law (4.4): the gun put where the hands put its handles; each hand's offset at its take kept in the holding frame and turned with every
//     stick turn (the review's fifth finding); both handles fitted at once; a lost hand's place never moves the other's frame.
//   the stick's turn in the seat (4.5): the body about the ring's axis, the eye's speed on its circle held to a comfortable one (the review's sixth).
//   the steering (4.6): the gun the hands want against the game's gun (read off the game's own camera, which looks along the barrel), into the turret's
//     own input, the pad's right stick or the mouse; it brakes for the turret's momentum by its stopping point, follows a sweep without a standing
//     lag, learns the input's strength only while the input holds steady, and stops itself when the turret doesn't answer the way it's asked, whatever
//     the push's size (a read that doesn't follow the turret, a game not reading the input, a wrong sign: the second review's first two findings); a
//     stop ends the steering for the rest of that seat, which goes back to today's behaviour (SeatSteer, StopSteering: its third).
//   the fire rule (4.7): either trigger, its grip holding a handle.
//   Uprising's run of 2026-12-02 (docs/research/mounted_gun.md 11, 12): the Humvee's measured rows; telling a seat by its entry and its place while its
//     vehicle's name isn't measured (TellGun, PlaceMatches); the mouse found to set the turret's angle (no momentum), so it is steered by angle
//     (AngleStep, SeatAngleSteer: the counts that put the turret where the hands want it, the first push a 2-degree probe of its sign and its degrees a
//     count, each rest judged and learned from); the handles taken where the hands close while R6 isn't measured (HandleFromHand); the stick's turn at
//     the seat's own rate (SeatTurn). The rate law above (SteerAxis) stays for the pad's stick, which isn't used.
//
// Angles: the game's own sense, as its look yaw has them (aim.cpp: atan2 of the camera's back row's x and -z, growing turning right; pitch up
// positive). The world: the game's (y up). The steering works in degrees (its rows are), the geometry in radians and metres.

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace mountgun {

constexpr float kPi = 3.14159265358979f;
constexpr float kDeg = kPi / 180.0f;
constexpr float kNaN = std::numeric_limits<float>::quiet_NaN();  // a number not filled: every law refuses it
constexpr float kInf = std::numeric_limits<float>::infinity();

// ------------------------------------------------------------------ vectors ------------------------------------------------------------------

struct V3 {
    float x = 0.0f, y = 0.0f, z = 0.0f;
};
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline float Dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Length(V3 a) { return std::sqrt(Dot(a, a)); }
inline bool Finite(V3 a) { return std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z); }
inline float Wrap(float radians) { return std::remainder(radians, 2.0f * kPi); }
inline float WrapDegrees(float degrees) { return std::remainder(degrees, 360.0f); }
inline float Clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

// The turn about the vertical by a yaw, the game's way: (0, 0, 1) turned by yaw looks along yaw (YawOf). The ring's turn.
inline V3 Turn(float yaw, V3 v) {
    const float c = std::cos(yaw), s = std::sin(yaw);
    return {v.x * c - v.z * s, v.y, v.x * s + v.z * c};
}
// The tilt about the gun's own sideways axis: (0, 0, 1) tilted by pitch looks up by pitch. The gun's turn on its pivot.
inline V3 Tilt(float pitch, V3 v) {
    const float c = std::cos(pitch), s = std::sin(pitch);
    return {v.x, v.y * c + v.z * s, -v.y * s + v.z * c};
}
inline float YawOf(V3 forward) { return std::atan2(-forward.x, forward.z); }
inline float PitchOf(V3 forward) {
    const float l = Length(forward);
    return l > 0.0f ? std::asin(Clamp(forward.y / l, -1.0f, 1.0f)) : 0.0f;
}
inline V3 Forward(float yaw, float pitch) { return Turn(yaw, Tilt(pitch, {0.0f, 0.0f, 1.0f})); }
// The way a camera looks, from its rows as the game makes them (right, up, back: 9 floats; camera.cpp's, before the mod turns them).
inline void AnglesOfRows(const float* rows, float& yaw, float& pitch) {
    const V3 back{rows[6], rows[7], rows[8]};
    yaw = std::atan2(back.x, -back.z);
    const float l = Length(back);
    pitch = l > 0.0f ? -std::asin(Clamp(back.y / l, -1.0f, 1.0f)) : 0.0f;
}

// ------------------------------------------------------------------ the rows ------------------------------------------------------------------

// What can't run without a row.
enum Need : uint32_t {
    kNeedMatch = 1u << 0,  // telling a seat is this gun's (its entry, its vehicle's name, its camera on the gun)
    kNeedView = 1u << 1,   // the body fixed to the vehicle, the eye at the gunner's place (4.2)
    kNeedSteer = 1u << 2,  // the gun turned by the hands (4.4, 4.6) and fired by its triggers (4.7)
    kNeedPad = 1u << 3,    // ... through the pad's right stick
    kNeedMouse = 1u << 4,  // ... through the mouse
    kNeedHands = 1u << 5,  // step 2: the gloves drawn on the handles
    kNeedHud = 1u << 6,    // step 2: the seat's crosshair hidden
    // The gun turned by the hands through the mouse by angle (Uprising's run, 2026-12-02, R5: the mouse's X sets the ring's angle, 0.1083 degrees a
    // count, no momentum; its Y the gun's pitch the same way): the gun's place and stops, the camera on it, the rounds along it, the left button, the
    // mouse's answer and its degrees a count. Not the handles (taken where the hands close until R6 measures them: HandleFromHand), not the turret's
    // lag or the pad's table (the rate law's), not the game's invert (the first push's answer judged instead: AngleSteer's guards).
    kNeedAngle = 1u << 7,
    // Step 2's buzz a round (4.7; not built): each hand on a handle buzzed at the gun's own rate while it fires, stopped by the game's own overheat, read
    // from the gun's own firing state (R8, the second game session of 2026-12-02) instead of a copy of the game's heat.
    kNeedBuzz = 1u << 8,
};

enum RowId : int {
    kRowEntry,          // the seat's entry index in its vehicle
    kRowVehicle,        // the vehicle's name as the seat reader reads it (text)
    kRowPivot,          // p: the gun's pivot from the ring's axis point, in the ring's frame (m)
    kRowCamera,         // c: the game's camera from the pivot, in the gun's frame (m)
    kRowCameraRigid,    // yes (1): the game's camera rides the gun's pitch body rigidly in play, so it looks along the barrel: the steering's read of the game's
                        // gun and the ring's point taken from it. Measured as no (0: animated), both are refused: another read of the gun would be needed.
    kRowPitchLimits,    // the gun's pitch: least and most (degrees)
    kRowHandleLeft,     // the left handle's grip point from the pivot, in the gun's frame (m)
    kRowHandleRight,    // the right handle's
    kRowEye,            // e: the gunner's eye from the ring's axis point, in the ring's frame (m)
    kRowClimbIn,        // the climb-in's length (s): the seat's first frame to the scene camera's last move; its end waited for at most this and a second
    kRowLag,            // the turret's time to speed, yaw and pitch (s): its momentum as the steering's model has it (the turret's own, either input)
    kRowPadAnswer,      // the pad's way: its delay from a stick step to the camera's first turn (s); which way its X turns the yaw and its Y the pitch (+1 or
                        // -1, the game's vehicle invert as it was then: kRowInvert); the least stick that turns the yaw and the pitch (a share of its most)
    kRowMouseAnswer,    // the mouse's way: the same, from a count step (its delay, its X's and Y's signs, the least counts' share of its most)
    kRowInvert,         // the game's own vertical invert (text: the profile key whose change flips a pitch sign, GstInput.Scheme<N>FlipY expected, or "none");
                        // its value while the signs above were measured; which it flips (1 the pad's Y, 2 the mouse's Y, 3 both)
    kRowBarrelLine,     // yes (1): the rounds go along the game's gun (its camera), not along the view the mod turns to the head
    kRowFires,          // yes (1): the left mouse button fires the seat's gun (and nothing else of the mod's is needed for it)
    kRowPadYaw,         // the yaw's rate at the right stick: two to six (stick, degrees a second) pairs from the dead zone's edge to the whole stick, rising
    kRowPadPitch,       // the pitch's
    kRowMouseYaw,       // the mouse's X: degrees a count at a steady stream, the most counts a second that still add
    kRowMousePitch,     // its Y
    kRowArmsDraws,      // step 2: the gunner's arm draws in the seat (their keys)
    kRowCrosshairDraw,  // step 2: the seat's crosshair's draw
    kRowTurnCentre,     // step 2: the hands' turn's centre, settled in the headset for both guns (R10): 0 the fit about the ring's axis as built, 1 the hands'
                        // turn about the player's body taken as the gun's (a seated torso's turn parts the hands from the handles on both: 4.4)
    kRowPlace,          // the gun's place in its level (world metres): its ring's axis across the ground (x, z) and the game camera's height at rest (y): with
                        // its entry, it tells the seat while the vehicle's name isn't measured (TellGun, PlaceMatches at the climb-in's end)
    kRowFiring,         // the gun's firing state in the game's memory (R8): from the vehicle, [vehicle + a] a component whose + b is the gun's weapon object, and
                        // [that + c] its WeaponFiring; in that the heat (a float) at + d, the overheat's penalty left (s, a float) at + e, the trigger held (a
                        // byte, 1 while the fire button is down) at + f, overheated (a byte, 1 from the heat's 1.0 till it's back at 0) at + g. Text: the three
                        // objects' vtables, each to be checked before a field of it is read (heap objects, nothing the game mapped for writing: AMD-safe)
    kRowHeat,           // the gun's heat as the game runs it (R8): the heat a round, the cooling a second, the overheat's penalty (s), the rounds a minute
    kRowCount
};

struct RowKind {
    const char* name;
    const char* from;  // where it must come from: the runbook's step (docs/research/mounted_gun.md section 6)
    uint32_t need;
    int count;  // the numbers it must have, every one a number (a table: its least, two pairs)
    int most;   // the numbers it may have: count, but a table's six pairs (filled from the first, none after a gap, rising)
    bool text;  // a text too (alone with count 0)
    bool yes;   // a yes or no: the need asks for its yes (1); measured as no, the need stays refused and the log says so
};
// (The vehicle's name and the gun's place need no bit: the seat is told for a gun by its entry and either of them, TellGun.)
inline constexpr RowKind kRowKinds[kRowCount] = {
    {"the gunner's entry index", "R1 and R3: the entry the use key gives, read beside the vehicle", kNeedMatch, 1, 1, false, false},
    {"the vehicle's name", "R3: read from the vehicle the player is attached to (the log's \"Mounted gun: a vehicle's seat\" line names it)", 0, 0, 0, true,
     false},
    {"the pivot from the ring's axis", "R4: the camera's circle and arc fitted (yaw a full turn, pitch from limit to limit, no input on the fitted frames)",
     kNeedMatch | kNeedView | kNeedSteer | kNeedAngle, 3, 3, false, false},
    {"the camera from the pivot", "R4: the same fit", kNeedMatch | kNeedView | kNeedSteer | kNeedAngle, 3, 3, false, false},
    {"the camera rigid on the gun", "R4: the fit's residual against the gun's turn (yes: the steering reads the game's gun off the camera)",
     kNeedView | kNeedSteer | kNeedAngle, 1, 1, false, true},
    {"the pitch limits", "R4: the pitch driven to each stop", kNeedSteer | kNeedAngle, 2, 2, false, false},
    {"the left handle", "R6: the game's own left palm on the gun at four yaws and three pitches, against the camera", kNeedSteer | kNeedHands, 3, 3, false,
     false},
    {"the right handle", "R6: the game's own right palm, the same", kNeedSteer | kNeedHands, 3, 3, false, false},
    {"the gunner's eye", "R6: the gunner's head against the camera (the camera's place at zero pitch where they agree)", kNeedView, 3, 3, false, false},
    {"the climb-in's length", "R7: the seat's first frame to the scene camera's last move (Uprising's 4.33 s in the data; Swordbreaker's untimed)", kNeedView,
     1, 1, false, false},
    {"the turret's time to speed", "R5: step responses, each held 1 s from rest", kNeedSteer, 2, 2, false, false},
    {"the pad's answer", "R5 by mountprobe: a stick step's first turn of the camera (s), which way X and Y turn it, the least stick that turns each",
     kNeedPad, 5, 5, false, false},
    {"the mouse's answer", "R5: a count step's first turn of the camera (s), which way X and Y turn it, the smallest count step that turns each", kNeedMouse | kNeedAngle,
     5, 5, false, false},
    {"the game's vertical invert", "R5: the sign steps again with the game's vehicle invert switched (then back): the key that flipped a sign, its value "
                                   "during the sign steps, which sign it flipped",
     kNeedSteer, 2, 2, true, false},
    {"the rounds along the gun", "R5: a burst with the view turned 30-40 degrees from the barrel: the hits on the barrel's line (yes)", kNeedSteer | kNeedAngle, 1,
     1, false, true},
    {"the left mouse button fires", "R2: the trigger in the seat with today's DLL (yes)", kNeedSteer | kNeedAngle, 1, 1, false, true},
    {"the yaw's rate at the stick", "R5: the right stick from its dead zone's edge through the curve's knees to the whole stick, held 1 s each", kNeedPad, 4,
     12, false, false},
    {"the pitch's rate at the stick", "R5: the same on the pitch", kNeedPad, 4, 12, false, false},
    {"the mouse's X", "R5: 20, 50, 100 and 200 counts in one frame, and a steady 5 a frame (degrees a count, the most counts a second)",
     kNeedMouse | kNeedAngle, 2, 2, false, false},
    {"the mouse's Y", "R5: the same on the pitch", kNeedMouse | kNeedAngle, 2, 2, false, false},
    {"the gunner's arm draws", "R6: tail in the seat (the glove draws expected)", kNeedHands, 2, 2, false, false},
    {"the seat's crosshair draw", "R6: tail in the seat", kNeedHud, 1, 1, false, false},
    {"the hands' turn's centre", "R10, both guns, in the headset: a seated torso's turn with both hands and with one, before step 2's let-go by distance",
     kNeedHands, 1, 1, false, false},
    {"the gun's place", "R4: the ring's axis fitted (x, z) and the camera's height at rest (y), world metres", 0, 3, 3, false, false},
    {"the gun's firing state", "R8: fields.ps1 and owner.ps1 from the vehicle to its weapon's WeaponFiring, its fields polled through a burst to the overheat",
     kNeedBuzz, 7, 7, true, false},
    {"the gun's heat", "R8: the heat polled through a burst to the overheat (a round's heat, the cooling a second, the penalty, the rounds a minute)", kNeedBuzz,
     4, 4, false, false},
};

constexpr float kNone = 1e30f;  // a dump figure there isn't

constexpr int kRowNumbers = 12;
struct Measure {
    bool measured = false;
    // Every number not filled stays not a number (a row half filled is refused, never read as a zero: the second review's eleventh finding).
    float value[kRowNumbers] = {kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN};
    const char* text = nullptr;  // a text row's
};
// A measured row with up to five numbers, the rest left not numbers (never zeros: braces alone would fill them with zeros).
constexpr Measure Measured(float a, float b = kNaN, float c = kNaN, float d = kNaN, float e = kNaN, const char* text = nullptr) {
    Measure m{};
    m.measured = true;
    m.value[0] = a, m.value[1] = b, m.value[2] = c, m.value[3] = d, m.value[4] = e;
    m.text = text;
    return m;
}

// The Humvee's M2's firing state (R8): seven offsets, beyond Measured's five numbers.
constexpr Measure FiringMeasured() {
    Measure m = Measured(800.0f, 176.0f, 4.0f, 260.0f, 264.0f, "ClientChildComponent 02147838, weapon 0214C9F0, WeaponFiring 021AD810");
    m.value[5] = 257.0f;  // + 0x101 the trigger held
    m.value[6] = 258.0f;  // + 0x102 overheated
    return m;
}

struct Gun {
    const char* name;
    const char* level;  // where it is (the game's level name: what the runbook loads)
    float dump[kRowCount][kRowNumbers];  // the dump's figures (kNone: none): to check a measurement against, never used for anything else
    Measure m[kRowCount];
    // Its gunner seat has passed its moving-head check in the game (the gunner's arms placed for each eye with a head swinging like a player's, read from
    // the "Seat arms" lines) and the owner's look: there the gunner's arms for each eye (ArmsSeat) and the plain fixes (FixSeat) act without their
    // weapon.txt lines (the Humvee's M2 since 2026-12-02, Swordbreaker's truck since 2026-12-03: docs/research/mounted_gun.md 18.4). A seat told by its
    // vehicle's name whose gun hasn't gets them only with the test words ("seatarms 1 any", "seatfix 1"), as every other vehicle's seat.
    bool seatProven = false;
};

// The guns. The truck's rows unmeasured but two (the runbook's first run, 2026-11-25, didn't reach it; the owner played it on 2026-11-26, nothing
// measured): its gunner entry and its vehicle's name, both read from the game's own data (2026-12-02, docs/research/mounted_gun.md 18): the player's
// truck is Vehicles/technicaltruck/TechnicalTruck_Restricted (MeatMarketLogic's spawn EB4B7D4C), whose VehicleEntityData's Mesh is the MeshAsset named
// "vehicles/technicaltruck/technicaltruck_restricted_Mesh" (the field the seat's reader reads: the Humvee's reader line named its own MeshAsset's Name,
// "vehicles/humveearmored/spec/humveearmored_hmg_Mesh", letter for letter, both seat passes of the second session and every pass since); the name is in
// Swordbreaker's own bundle on this PC (Data and Update\Patch: Levels\SP_Earthquake\SP_Earthquake.sb, 3 times each) and in no other level's; its
// gunner entry (AntEntryID Humvee_Gunner) is EntryOrderNumber 1, the driver's 0, as the Humvee's data numbers them and its seat read +0x3D4 1. So its
// gunner seat is told by its name (TellGun's kByName) and nothing else: every other row unmeasured, its seat as before with or without "mountgun 1"
// (Ready refuses: another seat); its gunner's arms and plain fixes on by default since the owner played its seat and approved it (seatProven, 18.4).
// The Humvee's from Uprising's run of 2026-12-02 (build\handover\UPRISING_RUN_2026-12-02.md, Part 4: R1, R3, R4, R5, R7), each with its numbers in its
// comment; its handles, the gunner's arms, the crosshair (R6), the turret's lag and the pad's table (the rate law's), the game's invert and the vehicle's
// name are not measured. The dump's figures are its component transforms summed at rest (section 2.2), only to check a measurement against; a measured
// row replaces nothing here but its own Measure.
// The Humvee's geometry (R4, the ring's axis fitted at (126.532, -68.154) by two fits within 7 mm, the camera's place logged every frame): the ring's
// axis point taken at the camera's height at rest, so the camera stands level with it; the ring's frame x to the driver's side (left), z ahead. The
// camera at rest 0.165-0.172 m behind the axis (0.168 taken; the dump 0.182), 0.007-0.016 m to the side, the right (0.011 taken; the dump 0.010 right);
// the pivot 1.005 m ahead of and 0.340 m below the camera at rest (an arm of 1.061 m; the dump's 1.014): so the pivot from the axis (-0.011, -0.340,
// 0.837) (the dump (-0.010, 0.495, 0.796) from the ring's own point 0.835 m lower), the camera from the pivot (0, 0.340, -1.005) (the dump (0, 0.268,
// -0.978)), the eye where the camera rests (R6 may move it, if the gunner's head is found away from it). Its pitch's stops 27.6 degrees down and 31.8 up
// from rest, the camera at rest about 1 degree down (its pitch -1.7 to 0 as the game wrote it): -28.6 and 30.8 (the dump -35, 35). The camera rigid on
// the gun but for a lean of 0.11 m sideways it takes with the yaw's input and holds (the zoom sets it back), so its place is read only at rest.
inline constexpr Gun kGuns[] = {
    {"the truck's .50 (Operation Swordbreaker's end)",
     "SP_Earthquake",
     {
         {1.0f, kNone},                                  // the entry: the gunner, entry order 1
         {kNone},                                        // the vehicle's name: how the reader names it is R3's
         {0.0f, 0.173f, -0.024f, kNone},                 // the pivot: (0.008, 2.024, -1.438) less the ring's (0.008, 1.851, -1.414)
         {0.0f, 0.202f, -0.608f, kNone},                 // the camera: (0.008, 2.226, -2.046) less the pivot
         {kNone},                                        // rigid: SoldierAnimatedCamera on (0.5 s): the dump can't say
         {-20.0f, 20.0f, kNone},                         // the pitch limits
         {0.139f, 0.032f, -0.307f, kNone},               // the left handle: the left hand's IK target (0.147, 2.056, -1.745) less the pivot
         {kNone},                                        // the right handle: none in the data
         {0.0f, 0.375f, -0.632f, kNone},                 // the eye: the camera at zero pitch, if the gunner's head is where it is
         {kNone},                                        // the climb-in: an in-vehicle scenario whose length the dump doesn't give
         {kNone}, {kNone}, {kNone}, {kNone}, {kNone}, {kNone},
         {0.15f, 0.0f, kNone},                           // the stick: the seat's curve has its dead zone to 0.15 (PadInputCurve_OpenGunner_Roll)
         {0.15f, 0.0f, kNone},                           // (_Pitch)
         {kNone}, {kNone}, {kNone}, {kNone}, {kNone},
         {-609.0f, 80.67f, -2091.8f, kNone},             // its place: the truck at (-610.41, 78.44, -2091.80) facing -x, its ring's axis 1.414 m behind its origin,
                                                         // the camera 2.226 m up at rest; the objective's marker (-609.0, 79.9, -2091.2)
         {kNone},                                        // its firing state: in memory, not in the dump
         {0.075f, 0.5f, 1.2f, 550.0f, kNone},            // its heat: Mounted_TechnicalTruck_Firing's (2.6): 0.075 a round, 0.5 a second, 1.2 s, 550 a minute
     },
     {
         Measured(1.0f),                                 // the entry: 1, the gunner's (the data: TechnicalTruck_Restricted's second PlayerEntryComponentData,
                                                         // EntryOrderNumber 1, AntEntryID Humvee_Gunner; the driver's EntryOrderNumber 0); the check's first step
                                                         // reads it in the seat line (its entry +0x3D4)
         Measured(kNaN, kNaN, kNaN, kNaN, kNaN, "vehicles/technicaltruck/technicaltruck_restricted_Mesh"),
                                                         // the vehicle's name as the reader reads it (the data's VehicleEntityData Mesh: the CompositeMeshAsset
                                                         // 1A025C8F, its Name; Swordbreaker's bundle names it); the check's first step reads it in the seat line
     },
     true},                                              // its seat proven: the owner's own play in the headset, 2026-12-03 02:02 ("it was good. I liked it"),
                                                         // 6796 of 6800 gunner views moved over 1707 frames (docs/research/mounted_gun.md 18.4): seatarms and
                                                         // seatfix there by default, as in the Humvee's
    {"the Humvee's M2 (Uprising's staging area)",
     "SP_Earthquake2",
     {
         {1.0f, kNone},
         {kNone},
         {-0.010f, 0.495f, 0.796f, kNone},               // the pivot: (-0.011, 2.410, 0.682) less the ring's (-0.001, 1.915, -0.114)
         {0.0f, 0.268f, -0.978f, kNone},                 // the camera: (-0.011, 2.678, -0.296) less the pivot
         {kNone},
         {-35.0f, 35.0f, kNone},
         {kNone},                                        // no hand point in the data: the gunner's animation holds both handles
         {kNone},
         {-0.010f, 0.763f, -0.182f, kNone},              // the eye: the camera at zero pitch
         {4.33f, kNone},                                 // the climb-in: 4.33 s to the scene's "ScenarioFinished" (section 2.1)
         {kNone}, {kNone}, {kNone}, {kNone}, {kNone}, {kNone},
         {0.15f, 0.0f, kNone},                           // the same pad curves as the truck's (the review: the active gunner entry carries them)
         {0.15f, 0.0f, kNone},
         {kNone}, {kNone}, {kNone}, {kNone}, {kNone},
         {126.44f, 61.97f, -68.18f, kNone},              // its place: the prefab at (126.44, 59.28, -68.18), the ring's axis point 1.915 m up and the camera
                                                         // 0.763 m above that (the axis's own place from the prefab's turn: not in the dump's sums)
         {kNone},                                        // its firing state: in memory, not in the dump
         {0.075f, 0.5f, 1.2f, 550.0f, kNone},            // its heat: Mounted_M2HB_Firing's (2.6): the truck's numbers
     },
     {
         Measured(1.0f),                                 // the entry: 1 (R1: the seat the prompt gives; R3: +0x3D4 1 seated, 0 on foot; five uses)
         Measured(kNaN, kNaN, kNaN, kNaN, kNaN, "vehicles/humveearmored/spec/humveearmored_hmg_Mesh"),
                                                         // the vehicle's name as the reader reads it (the data's Mesh +0x170, its name at +0x8), its NameSid "Humvee"
                                                         // (+0x1A0) beside it, the data's own name "Vehicles/HumveeArmored/spec/HumveeArmored_hmg" (+0xD4): the
                                                         // second game session of 2026-12-02, both seat passes (pass b's vehicle E0888250, its data E508E1F0), read
                                                         // by a memory tool (SESSION2_2026-12-02.md part 5); the mod's own reader names it in the log's seat line
         Measured(-0.011f, -0.340f, 0.837f),             // the pivot from the ring's axis (R4, above)
         Measured(0.0f, 0.340f, -1.005f),                // the camera from the pivot (R4)
         Measured(1.0f),                                 // the camera rigid on the gun: yes (R4: its height 62.545-62.547 and its offset along the gun the same all
                                                         // round a whole circle; its sideways lean the only give)
         Measured(-28.6f, 30.8f),                        // the pitch limits (R4: 27.6 down and 31.8 up from rest, the rest about 1 down)
         {},                                             // the left handle: R6, not measured
         {},                                             // the right handle: R6, not measured
         Measured(-0.011f, 0.0f, -0.168f),               // the gunner's eye: where the camera rests (R4; R6 may move it)
         Measured(4.9f),                                 // the climb-in: a scripted camera of 4.77-4.90 s (R1 and R7, four passes; the dump's 4.33)
         {},                                             // the turret's time to speed: the rate law's (the mouse sets an angle: R5)
         {},                                             // the pad's answer: not measured
         Measured(0.045f, 1.0f, -1.0f, 1.0f / 110.0f, 1.0f / 100.0f),
                                                         // the mouse's answer (R5): the camera's first turn 1-3 frames after a move (0.018-0.045 s), mouse right
                                                         // turns the gun right (+-20 counts: +-2.17 degrees), mouse down puts its nose down; the least step a count
                                                         // (1 count: 0.11 degrees; 2: 0.21; 3: 0.32), a share of the most a frame takes
         {},                                             // the game's vertical invert: not measured (the owner's as it is: mouse down, nose down)
         Measured(1.0f),                                 // the rounds along the gun: yes (R5: the turret at yaw 90, the view 35 degrees down, the tracers and the hits
                                                         // along the barrel, none at the view's centre)
         Measured(1.0f),                                 // the left mouse button fires: yes (R2)
         {},                                             // the yaw's rate at the stick: not measured
         {},                                             // the pitch's: not measured
         Measured(0.1083f, 7920.0f),                     // the mouse's X (R5): 0.1083 degrees a count (+-20 -> +-2.17, +-50 -> +-5.42, +-100 -> +-10.83; 200 clipped at
                                                         // about 110 in one frame), every frame's 110 at 72 frames a second (a steady 5 a frame: 37.3 degrees at 1.2 s)
         Measured(0.105f, 7200.0f),                      // the mouse's Y (R5): about 0.105 degrees a count (+20 -> the camera 3.6 cm up, +50 -> 8.6, +100 -> 17.0 on its
                                                         // 1.06 m arm: 2.1, 5.2, 10.5 degrees), 100 taken whole in one frame, at 72 frames a second
         {},                                             // the gunner's arm draws: R6, not measured
         {},                                             // the seat's crosshair draw: R6, not measured
         {},                                             // the hands' turn's centre: R10, not measured
         Measured(126.532f, 62.115f, -68.154f),          // its place (R4): the ring's axis (126.532, -68.154), the camera at rest at a height of 62.10-62.13
         FiringMeasured(),                               // its firing state (R8): [vehicle + 0x320] a ClientChildComponent, its + 0xB0 the M2's weapon object
                                                         // (embedded), [that + 0x4] its WeaponFiring (the soldier's own class); there the heat + 0x104, the
                                                         // penalty + 0x108, the trigger held + 0x101, overheated + 0x102: proved on both Humvees of the level
                                                         // and in the seat (vehicle E0888250 -> E7005EE0 -> E7005F90 -> E088E5D0)
         Measured(0.075f, 0.5f, 1.2f, 550.0f),           // its heat (R8, a 7.2 s burst polled every 61 ms): +0.075 a round, -0.5 a second (a sawtooth rising 0.185
                                                         // a second), 1.000 after 4.9 s of fire, held there while the penalty counted 1.167 -> 0 (its first read a 30 Hz
                                                         // tick after the overheat: 1.2 less 1/30, the data's 1.2 s), then down at 0.50 a second; a round every 0.109 s
     },
     true},  // its moving-head check passed (build\handover\MOVINGHEAD_2026-12-02.md part 1: 99.88-100% of the gunner's views placed with the head
             // swinging) and the owner's look in the headset, 2026-12-02 21:35: "No complaints whatsoever"
};
constexpr int kGunCount = static_cast<int>(sizeof(kGuns) / sizeof(kGuns[0]));

// Why a row keeps a need refused.
enum class RowFault : uint8_t {
    kNone,
    kUnmeasured,  // not measured yet
    kHalf,        // measured, but a number (or the text) it needs isn't filled
    kNotRising,   // a table whose pairs don't rise
    kNo,          // a yes or no measured as no
};
inline const char* RowFaultName(RowFault f) {
    switch (f) {
    case RowFault::kNone: return "measured";
    case RowFault::kUnmeasured: return "not measured yet";
    case RowFault::kHalf: return "measured, but not every number it needs";
    case RowFault::kNotRising: return "measured, but its table doesn't rise";
    case RowFault::kNo: return "measured as no";
    }
    return "?";
}

// One row as the laws take it: measured, every number it must have a number, its text if it has one; a table's pairs filled from the first with none
// after a gap, each pair whole, its sticks rising and its rates never falling; a yes or no's yes (the second review's fourth finding: a row measured as
// no had passed whatever it said).
inline RowFault RowState(const Gun& g, int row) {
    if (row < 0 || row >= kRowCount)
        return RowFault::kUnmeasured;
    const RowKind& k = kRowKinds[row];
    const Measure& m = g.m[row];
    if (!m.measured)
        return RowFault::kUnmeasured;
    if (k.text && !(m.text && m.text[0]))
        return RowFault::kHalf;
    for (int i = 0; i < k.count && i < kRowNumbers; ++i)
        if (!std::isfinite(m.value[i]))
            return RowFault::kHalf;
    if (k.most > k.count) {
        bool gap = false;
        float lastX = -kInf, lastY = -kInf;
        for (int i = 0; i + 1 < k.most && i + 1 < kRowNumbers; i += 2) {
            const bool x = std::isfinite(m.value[i]), y = std::isfinite(m.value[i + 1]);
            if (x != y)
                return RowFault::kHalf;
            if (!x) {
                gap = true;
                continue;
            }
            if (gap)
                return RowFault::kHalf;
            if (!(m.value[i] > lastX) || m.value[i + 1] < lastY)
                return RowFault::kNotRising;
            lastX = m.value[i], lastY = m.value[i + 1];
        }
    }
    if (k.yes && m.value[0] != 1.0f)
        return RowFault::kNo;
    return RowFault::kNone;
}

// Whether every row the need names is as the laws take it for this gun (kNeedPad and kNeedMouse alike: both asked, both wanted); the first that isn't,
// and why, otherwise.
inline bool Ready(const Gun& g, uint32_t need, int* missing = nullptr, RowFault* fault = nullptr) {
    for (int i = 0; i < kRowCount; ++i) {
        if (!(kRowKinds[i].need & need))
            continue;
        const RowFault f = RowState(g, i);
        if (f != RowFault::kNone) {
            if (missing)
                *missing = i;
            if (fault)
                *fault = f;
            return false;
        }
    }
    if (missing)
        *missing = -1;
    if (fault)
        *fault = RowFault::kNone;
    return true;
}

// ------------------------------------------------------------------ the geometry ------------------------------------------------------------------

struct Geometry {
    V3 pivot;          // p: the pivot from the ring's axis point, the ring's frame
    V3 camera;         // c: the camera from the pivot, the gun's frame
    V3 handle[2];      // each handle's grip point from the pivot, the gun's frame (0 left, 1 right)
    V3 eye;            // e: the gunner's eye from the ring's axis point, the ring's frame
    float pitchMin = kNaN, pitchMax = kNaN;  // radians, from the row alone (none of its own: Solve refuses a geometry without them)
};

inline V3 RowV3(const Measure& m) { return {m.value[0], m.value[1], m.value[2]}; }

// The geometry from a gun's measured rows; false while any of them isn't as the laws take it (RowState). handles false: the handles' rows not asked for
// (taken where the hands close, HandleFromHand: R6 not measured), left at the pivot meanwhile.
inline bool GeometryOf(const Gun& g, Geometry& out, bool handles = true) {
    const int rows[] = {kRowPivot, kRowCamera, kRowEye, kRowPitchLimits, kRowHandleLeft, kRowHandleRight};
    for (int i = 0; i < (handles ? 6 : 4); ++i)
        if (RowState(g, rows[i]) != RowFault::kNone)
            return false;
    out.pivot = RowV3(g.m[kRowPivot]);
    out.camera = RowV3(g.m[kRowCamera]);
    out.handle[0] = handles ? RowV3(g.m[kRowHandleLeft]) : V3{};
    out.handle[1] = handles ? RowV3(g.m[kRowHandleRight]) : V3{};
    out.eye = RowV3(g.m[kRowEye]);
    out.pitchMin = g.m[kRowPitchLimits].value[0] * kDeg;
    out.pitchMax = g.m[kRowPitchLimits].value[1] * kDeg;
    return true;
}

// A point of the gun (q from the pivot, the gun's frame) with the gun at yaw and pitch, the ring's axis point at ring (the world).
inline V3 PointAt(const Geometry& g, V3 ring, V3 q, float yaw, float pitch) { return ring + Turn(yaw, g.pivot + Tilt(pitch, q)); }
inline V3 HandleAt(const Geometry& g, V3 ring, int handle, float yaw, float pitch) { return PointAt(g, ring, g.handle[handle & 1], yaw, pitch); }
inline V3 CameraAt(const Geometry& g, V3 ring, float yaw, float pitch) { return PointAt(g, ring, g.camera, yaw, pitch); }
// The ring's axis point from the game's camera (its place, the way it looks): exact while the camera rides the pitch body rigidly. Taken once, at the
// climb-in's end (BodyAtClimbEnd): the camera leans by up to 10 cm with the turret's own input (LeftCurve, UpCurve), so taken every frame the eye would
// wobble with the hands (the review's eighth finding).
inline V3 RingFromCamera(const Geometry& g, V3 camera, float yaw, float pitch) { return camera - Turn(yaw, g.pivot + Tilt(pitch, g.camera)); }

// ------------------------------------------------------------------ the seat's states ------------------------------------------------------------------

enum class State : uint8_t {
    kOnFoot,     // no seat
    kOtherSeat,  // a seat no row is told for, one whose rows aren't all as the laws take them, or one whose steering stopped itself: today's behaviour
    kClimbIn,    // a gun's seat, its climb-in (the game's scene): the cutscene rules, the seat's quiet list on
    kGun,        // a gun's seat, the gun the hands'
};
// Why the steering stopped itself on an axis (SteerAxis's guards); the seat then goes back to today's behaviour till it's left (StopSteering).
enum class SteerStop : uint8_t { kNone, kWrongWay, kNoAnswer };
inline const char* SteerStopName(SteerStop s) {
    return s == SteerStop::kWrongWay ? "the turret turned the other way from the input (a sign wrong: the game's vehicle invert?)"
           : s == SteerStop::kNoAnswer ? "the turret didn't answer the input (the game not reading it, or its camera not the turret's?)"
                                       : "steering";
}
inline const char* StateName(State s) {
    return s == State::kOnFoot ? "on foot" : s == State::kOtherSeat ? "another seat (as before)" : s == State::kClimbIn ? "the gun's climb-in" : "on the gun";
}
inline bool InSeat(State s) { return s == State::kClimbIn || s == State::kGun; }

// A frame's read of the seat (src/seatread.h, through src/mountseat.cpp).
struct SeatRead {
    bool known = false;    // the reader is borne out and read this frame (false: nothing known, taken as on foot)
    bool vehicle = false;  // the player sits in a vehicle's entry
    int entry = -1;
    const char* name = nullptr;  // the vehicle's name as read (nullptr: not read)
    // The player controls that vehicle (seatread::Seat::controls: his +0x3D8 is the vehicle, as in R3's Humvee gunner seat and jet seat). False in a seat
    // where he keeps his own soldier and gun (a ride's passenger): never a gun's seat, and no plain fix there (ControlsVehicle).
    bool controls = false;
};
// The game's camera this frame as the game made it, before the mod turns it.
struct CameraNow {
    bool fresh = false;  // made within the last 100 ms
    float yaw = 0.0f, pitch = 0.0f;  // radians
    V3 place;
};

inline bool SameText(const char* a, const char* b) {
    if (!a || !b)
        return false;
    for (; *a && *b; ++a, ++b) {
        const char ca = *a >= 'A' && *a <= 'Z' ? static_cast<char>(*a + 32) : *a, cb = *b >= 'A' && *b <= 'Z' ? static_cast<char>(*b + 32) : *b;
        if (ca != cb)
            return false;
    }
    return *a == *b;
}

// How a seat is told for a gun: by its entry and its vehicle's name, both measured and both the seat's; or, its name not measured (the Humvee's, 2026-12-02:
// the seat was gone before the way to it was read), by its entry and its place (kRowPlace). Either way, a gun whose place is measured is the seat's only
// where the player got in from near it (StartNear: his last place on foot) and where the game's camera stands at the climb-in's end (PlaceMatches), the
// seat as before otherwise (SeatStep). Only a seat whose vehicle the player controls (SeatRead::controls) is ever a gun's: a gunner controls his turret.
// No row to tell it by: no gun's.
enum class Told : uint8_t { kNo, kByName, kByPlace };
inline Told TellGun(const Gun& g, const SeatRead& r) {
    if (!r.known || !r.vehicle || !r.controls || RowState(g, kRowEntry) != RowFault::kNone || static_cast<int>(g.m[kRowEntry].value[0]) != r.entry)
        return Told::kNo;
    if (RowState(g, kRowVehicle) == RowFault::kNone)
        return SameText(g.m[kRowVehicle].text, r.name) ? Told::kByName : Told::kNo;
    return RowState(g, kRowPlace) == RowFault::kNone ? Told::kByPlace : Told::kNo;
}
// The gun a seat is (-1: none): one told by its name first, else the first told by its place; how, if asked.
inline int MatchGun(const Gun* guns, int count, const SeatRead& r, Told* how = nullptr) {
    int byPlace = -1;
    for (int i = 0; i < count; ++i) {
        const Told t = TellGun(guns[i], r);
        if (t == Told::kByName) {
            if (how)
                *how = t;
            return i;
        }
        if (t == Told::kByPlace && byPlace < 0)
            byPlace = i;
    }
    if (how)
        *how = byPlace >= 0 ? Told::kByPlace : Told::kNo;
    return byPlace;
}
// Whether the game's camera stands at a gun's place (kRowPlace): across the ground within the eye's own distance from the ring's axis (its row's; 0.2 m
// without it) and kPlaceAcross more, and within kPlaceUp of the camera's height at rest. Its places in two levels are worlds apart; another vehicle of the
// same level with the same seat is never there. False while the row isn't as the laws take it or the place isn't one.
constexpr float kPlaceAcross = 0.3f, kPlaceUp = 0.3f;
inline bool PlaceMatches(const Gun& g, V3 camera) {
    if (RowState(g, kRowPlace) != RowFault::kNone || !Finite(camera))
        return false;
    const V3 at = RowV3(g.m[kRowPlace]);
    float eye = 0.2f;
    if (RowState(g, kRowEye) == RowFault::kNone) {
        const V3 e = RowV3(g.m[kRowEye]);
        eye = std::sqrt(e.x * e.x + e.z * e.z);
    }
    const float across = std::sqrt((camera.x - at.x) * (camera.x - at.x) + (camera.z - at.z) * (camera.z - at.z));
    return across <= eye + kPlaceAcross && std::fabs(camera.y - at.y) <= kPlaceUp;
}
// Whether the player got into a seat from near a gun's place: his eye on foot (the game's camera of the player's kind, the last one read before the
// seat's first frame, no more than kFootFresh before it) within kFootAcross of the gun's place across the ground and kFootUp up or down. The Humvee's use
// prompt (at (125.31, 60.44, -67.11), shown from 1.4-1.6 m) stands 1.6 m across from its place; in Uprising's run the eye stood 2.75 m across and 1.22 m
// under it as the player used it (08:35:22). A seat elsewhere (Swordbreaker's truck, 2.6 km away), or one a level starts in (Going Hunting's jet: no eye
// on foot before it), is never the gun's, from its first frame: no climb-in's quiet list there (the review of lane-mount50-1202, its third and ninth
// findings). False while the row isn't as the laws take it, or with no eye on foot read.
constexpr float kFootAcross = 5.0f, kFootUp = 4.0f;
constexpr double kFootFresh = 3.0;  // s
inline bool FootNear(const Gun& g, V3 foot) {
    if (RowState(g, kRowPlace) != RowFault::kNone || !Finite(foot))
        return false;
    const V3 at = RowV3(g.m[kRowPlace]);
    const float across = std::sqrt((foot.x - at.x) * (foot.x - at.x) + (foot.z - at.z) * (foot.z - at.z));
    return across <= kFootAcross && std::fabs(foot.y - at.y) <= kFootUp;
}

struct SeatRules {
    float stillDegrees = 0.05f;  // the camera still: turned less than this a frame
    float stillMetres = 0.002f;  // ... and moved less than this
    double stillFor = 0.5;       // still this long ends the climb-in
    double least = 1.0;          // ... no sooner than this after the seat appeared
    double after = 1.0;          // ... and at its row's length (kRowClimbIn) and this much more, still or not
    double unread = 0.25;        // a seat not read this long (a read missed: a hitch) is held as it was; longer, on foot (the second review's ninth finding)
    // What the seat needs ready beside the rows (src/mountseat.cpp's): the rows it needs (need), the steering's way (kNeedPad or kNeedMouse for the rate
    // law, kNeedAngle for the mouse by angle with need kNeedMatch | kNeedView), and whether its own view and outputs are built and switched on (false: no
    // seat is ever a gun's).
    uint32_t need = kNeedMatch | kNeedView | kNeedSteer;
    uint32_t way = kNeedMouse;
    bool built = false;
};

struct Seat {
    State state = State::kOnFoot;
    int gun = -1;        // the gun told (kGuns' index), -1 none
    int missing = -1;    // a gun told but kept out: the first row of it not as the laws take it (-1: none, or the runtime not built, or stopped)
    RowFault fault = RowFault::kNone;  // ... and why
    int seen = -1;       // the gun a seat was told for even while kept out (for the log), -1 none
    double since = 0.0;  // when this seat appeared (s)
    double lastRead = -1.0;  // the last frame the seat was read (s; -1 never)
    double stillSince = -1.0;
    bool haveLast = false;
    float lastYaw = 0.0f, lastPitch = 0.0f;
    V3 lastPlace;
    SteerStop stopped = SteerStop::kNone;  // the steering stopped itself in this seat (StopSteering): another seat, today's behaviour, till it's left
    int stoppedAxis = -1;                  // ... on this axis (0 the yaw, 1 the pitch)
    Told told = Told::kNo;     // how the seat was told for its gun (TellGun)
    bool proven = false;       // ... told by its name, and that gun's seat has passed its moving-head check (Gun::seatProven): ArmsSeat's default
    // A gun's place (kRowPlace measured) not borne out: the player didn't get in from near it (refusedAtStart: his last eye on foot, StartNear), or the
    // game's camera wasn't there at the climb-in's end: another seat, as before, till it's left.
    bool placeRefused = false;
    bool refusedAtStart = false;
    bool changed = false;  // this step changed the state
    bool climbEnded = false;  // this step ended the climb-in (the body takes the camera's yaw now: BodyAtClimbEnd)
    bool controls = false;    // the player controls the vehicle he sits in (SeatRead::controls, held through a read missed as the seat is)
    // The player's eye on foot as last read (the game's camera of the player's kind, fresh, the reader saying no seat), and when (s): where he got into
    // a seat from (StartNear).
    bool haveFoot = false;
    V3 footPlace;
    double footAt = -1.0;
};

// Whether the player got into this seat from near the gun's place (FootNear): his last eye on foot read no more than kFootFresh before the seat's first
// frame (since). With no eye on foot read before it (a level that starts in the seat), no.
inline bool StartNear(const Seat& s, const Gun& g) {
    return s.haveFoot && s.footAt <= s.since && s.since - s.footAt <= kFootFresh && FootNear(g, s.footPlace);
}

// A vehicle's seat whose vehicle the player controls (his +0x3D8, the soldier's place, is the vehicle), held through a read missed a moment as the seat
// is: the seat the plain fixes (FixSeat) and the gunner's arms (ArmsSeat) ask for. Not a seat where he keeps his own soldier (a ride with his own gun: the
// look and the stance read there as on foot).
inline bool ControlsVehicle(const Seat& s) { return s.state != State::kOnFoot && s.controls; }

// The gunner's arms for each eye's seat (src/mountseat.cpp's ArmsMode, weapon.txt "seatarms"): a seat whose vehicle the player controls AND that is told
// for a gun of the rows by its vehicle's measured name (TellGun's kByName) AND whose gun's seat has passed its moving-head check (Gun::seatProven: today
// the Humvee's M2 and Swordbreaker's truck, the seats they were proven for); "seatarms N any" (anySeat) every seat whose vehicle the player controls (Swordbreaker's truck, told
// by its name since 2026-12-02 but its check not run yet, the jet's, the tank's: a test till each is proven, their arms otherwise as the game draws them:
// the review of lane-seat3-1202, its fifth finding; docs/research/mounted_gun.md 18). Never where he keeps his own soldier.
inline bool ArmsSeat(const Seat& s, bool anySeat) { return ControlsVehicle(s) && (anySeat || (s.told == Told::kByName && s.proven)); }
// A seat told by its vehicle's name whose gun's moving-head check hasn't passed (Swordbreaker's truck today): as every other seat by default, said so.
inline bool NamedNotProven(const Seat& s) { return ControlsVehicle(s) && s.told == Told::kByName && !s.proven; }

// The plain fixes' seats (src/mountseat.cpp's InVehicle, weapon.txt "seatfix"): off ("seatfix 0"); without the line only in a seat told for a gun by its
// vehicle's measured name whose moving-head check has passed (kNamed: the Humvee's gunner seat, the one they were run in and the owner felt, 2026-12-02;
// the truck's, told by its name, not till its check passes); "seatfix 1" every seat whose vehicle the player controls (kEvery: Swordbreaker's truck,
// Going Hunting's jet, Thunder Run's tank too, where they were never run: a test there till each has been, docs/research/mounted_gun.md 6.1 S7 and 18;
// the review of lane-seat4-1202, its second and fourth findings). Never where he keeps his soldier.
enum class FixSeats : int { kOff = 0, kEvery = 1, kNamed = 2 };
inline bool FixSeat(const Seat& s, FixSeats which) { return which != FixSeats::kOff && ArmsSeat(s, which == FixSeats::kEvery); }

// The steering stopped itself (SeatSteer, on a guard's stop): the seat goes back to today's behaviour at its next step and stays so till it's left (the
// second review's third finding: a stop had left the quiet list on and the stick off the mouse, a gun nothing turned).
inline void StopSteering(Seat& s, int axis, SteerStop why) {
    if (s.stopped == SteerStop::kNone && why != SteerStop::kNone)
        s.stopped = why, s.stoppedAxis = axis;
}

// Each frame: the seat's state from its read and the game's camera. Only a seat told for a gun whose every row the seat needs is as the laws take it,
// with the runtime built and its steering not stopped, is ever the gun's (the climb-in, then the gun); every other seat is another seat, today's
// behaviour exactly; no seat, on foot. A read saying no seat (the reader's pointer gone: a pull-out, a death) ends the gun's at once; a read missed (the
// reader's memory unreadable a moment, a load's first frames) holds the seat as it was for `unread`, then on foot.
inline void SeatStep(Seat& s, const SeatRead& r, const CameraNow& c, double now, const Gun* guns, int count, const SeatRules& rules) {
    const State was = s.state;
    s.changed = false;
    s.climbEnded = false;
    if (!r.known && was != State::kOnFoot && s.lastRead >= 0.0 && now - s.lastRead < rules.unread)
        return;  // (the seat as it was, nothing new learned)
    if (!r.known || !r.vehicle) {
        s.state = State::kOnFoot;
        s.gun = -1, s.seen = -1, s.missing = -1, s.fault = RowFault::kNone;
        s.haveLast = false;
        s.stillSince = -1.0;
        s.stopped = SteerStop::kNone, s.stoppedAxis = -1;
        s.controls = false;
        s.proven = false;
        s.lastRead = r.known ? now : -1.0;
        // The player's eye on foot, where he'll get into a seat from (StartNear): the reader saying no seat, the game's camera of the player's kind.
        if (r.known && c.fresh && Finite(c.place)) {
            s.haveFoot = true;
            s.footPlace = c.place;
            s.footAt = now;
        }
        s.changed = s.state != was;
        return;
    }
    s.lastRead = now;
    s.controls = r.controls;
    Told told = Told::kNo;
    const int gun = MatchGun(guns, count, r, &told);
    const bool fresh = was == State::kOnFoot || gun != s.seen;
    if (fresh) {
        s.since = now, s.stillSince = -1.0, s.haveLast = false;
        s.stopped = SteerStop::kNone, s.stoppedAxis = -1;
        s.placeRefused = false, s.refusedAtStart = false;
    }
    s.seen = gun;
    s.told = told;
    s.proven = gun >= 0 && told == Told::kByName && guns[gun].seatProven;
    int missing = -1;
    RowFault fault = RowFault::kNone;
    const bool ready = gun >= 0 && Ready(guns[gun], rules.need | rules.way, &missing, &fault);
    s.missing = gun >= 0 ? missing : -1;
    s.fault = gun >= 0 ? fault : RowFault::kNone;
    // A gun whose place is measured, about to begin its climb-in: the player got in from near it (his last eye on foot), or the seat is another one's,
    // as before, from its first frame till it's left (never the climb-in's quiet list in another level's seat or a seat a level starts in).
    const bool beginning = !InSeat(was) || fresh;
    if (gun >= 0 && ready && rules.built && s.stopped == SteerStop::kNone && !s.placeRefused && beginning &&
        RowState(guns[gun], kRowPlace) == RowFault::kNone && !StartNear(s, guns[gun]))
        s.placeRefused = true, s.refusedAtStart = true;
    if (gun < 0 || !ready || !rules.built || s.stopped != SteerStop::kNone || s.placeRefused) {
        s.state = State::kOtherSeat;
        s.gun = -1;
        s.changed = s.state != was;
        return;
    }
    s.gun = gun;
    if (beginning) {
        s.state = State::kClimbIn;
    } else if (was == State::kClimbIn) {
        // The climb-in ends when the game's camera has kept still a while, no sooner than `least` after the seat came and at its measured length and
        // `after` more whatever it does (Ready asked for the row).
        bool still = false;
        if (c.fresh && s.haveLast) {
            const float turned = std::fabs(Wrap(c.yaw - s.lastYaw)) + std::fabs(c.pitch - s.lastPitch);
            still = turned < rules.stillDegrees * kDeg && Length(c.place - s.lastPlace) < rules.stillMetres;
        }
        if (!still)
            s.stillSince = -1.0;
        else if (s.stillSince < 0.0)
            s.stillSince = now;
        const double in = now - s.since, most = static_cast<double>(guns[gun].m[kRowClimbIn].value[0]) + rules.after;
        if ((in >= rules.least && s.stillSince >= 0.0 && now - s.stillSince >= rules.stillFor) || in >= most) {
            // Its place measured (told by it, or by its name too once that's measured: both tell it): the game's camera there now, or the seat is
            // another one's, as before till it's left (said by src/mountseat.cpp).
            if (RowState(guns[gun], kRowPlace) == RowFault::kNone && !(c.fresh && PlaceMatches(guns[gun], c.place))) {
                s.placeRefused = true;
                s.state = State::kOtherSeat;
                s.gun = -1;
                s.changed = s.state != was;
                return;
            }
            s.state = State::kGun;
            s.climbEnded = true;
        }
    }
    if (c.fresh) {
        s.lastYaw = c.yaw, s.lastPitch = c.pitch, s.lastPlace = c.place;
        s.haveLast = true;
    }
    s.changed = s.state != was;
}

// ------------------------------------------------------------------ the quiet list ------------------------------------------------------------------

// What the mod does that the seat changes (4.8). Each gate asks Quiet with its own; on foot and in any other seat nothing is quiet.
enum What : int {
    kLookWrites,         // aim.cpp: the look angles written (they aim nothing in the seat: LockSoldierAimingToEntry)
    kLookSearch,         // aim.cpp: the search and its nudges of candidates (a nudge in a vehicle is an unknown)
    kMouseAim,           // aim.cpp: the view steered by mouse moves while the look isn't found (the mouse turns the ring in the seat)
    kStickThroughMouse,  // input.cpp: the right stick's turn sent as mouse X by its thread (the ring's own turn in the seat): the turn goes to the body
    kStance,             // input.cpp: the stick's crouch and prone (X is the seat's countermeasures; the level locks the stance)
    kJump,               // input.cpp: the jump button and the stick's click
    kCrouchKey,          // input.cpp: the head's real crouch holding Left Ctrl
    kSprintKey,          // input.cpp: the left stick's click (Left Shift)
    kWalk,               // input.cpp, pad.cpp: W/A/S/D and the pad's left stick (the seat's throttle and yaw)
    kGrenadeKey,         // input.cpp: G
    kWeaponKeys,         // input.cpp: the picks, 1, 2 and 4 (they select the vehicle's weapons), Y held's swap
    kReloadKey,          // input.cpp: X (its tap, its hold's R) and the D-pad's eject
    kZoom,               // input.cpp: the left trigger's right mouse button and the "zoom 1" test (it would narrow the headset's picture to 22 degrees)
    kFreeHands,          // hands.cpp: the free hands, the held guns and everything they work (the game's own arms drawn as it draws them)
    kHolsters,           // holster.h through hands.cpp: no draws, no put-aways, no keys 1, 2 or 4
    kGrenadesByHand,     // hands.cpp: the grenades at the chest
    kMagazines,          // hands.cpp, handmag.cpp, pouch.cpp: magazines and reloads by hand, the pouch
    kQuickTimeGrips,     // input.cpp's QteStep for qtewatch.cpp: no scripted moment's presses; a fist fight's open prompt still answered, as in play
    kFire,               // never quiet: the seat's own rule (FireStep) takes the trigger
    kUse,                // never quiet: the use button (get off where a level allows it)
    kRecenter,           // never quiet: the right stick's click held (the room's front at the body's, the head at the eye)
    kWhatCount
};
inline const char* WhatName(int w) {
    static const char* const kNames[kWhatCount] = {"the look's writes", "the look's search", "mouse aim", "the stick's turn through the mouse",
                                                   "the stick's stance", "the jump", "the head's crouch key", "the sprint key", "walking",
                                                   "the grenade key", "the weapon keys", "X and the D-pad's eject", "the zoom", "the free hands",
                                                   "the holsters", "grenades by hand", "magazines by hand", "the grips' quick-time presses",
                                                   "the fire button", "the use button", "the recenter"};
    return w >= 0 && w < kWhatCount ? kNames[w] : "?";
}
// In the seat (its climb-in and the gun) everything but the fire, the use button and the recenter: one gate on every mapping (the review's thirteenth).
inline bool Quiet(State s, What w) {
    if (!InSeat(s))
        return false;
    return w != kFire && w != kUse && w != kRecenter;
}
// The right stick's turn this frame: into the frame's own turn (on foot the look yaw it writes, in the seat the body) or through the mouse thread
// (input.cpp's UpdateTurn). In the seat always the first: the mouse's X turns the ring there, and the stick through it would fight the steering and turn
// the gun in the climb-in (the review's first high finding: with the look writes quiet, the stick went to the mouse thread).
inline bool StickDirect(State s, bool onFootDirect) { return InSeat(s) || onFootDirect; }
// The right stick's routing each frame, as input.cpp's UpdateTurn takes it (the second review's thirteenth finding: the seat's rule had stood only in
// xr_runtime.cpp's call, which no offline test runs): x through the mouse thread (its X, TurnThread's counts) or into the frame's own turn.
struct StickRoute {
    bool direct = false;
    float mouse = 0.0f;  // the mouse thread's stick (0: nothing sent)
    float turn = 0.0f;   // the frame's own turn's stick (TakeTurn's)
};
inline StickRoute RouteStick(State s, bool onFootDirect, float x) {
    StickRoute r;
    r.direct = StickDirect(s, onFootDirect);
    r.mouse = r.direct ? 0.0f : x;
    r.turn = r.direct ? x : 0.0f;
    return r;
}
// How far the stick at x (-1 to 1) is past its dead zone (0 to 1): input.cpp's TurnAmount.
inline float StickAmount(float x) {
    const float a = std::fabs(x);
    return a > 0.2f ? (a - 0.2f) / 0.8f : 0.0f;
}
// The mouse thread's counts a second for the stick at x (turn_speed: the counts of a 72nd of a second at full deflection): input.cpp's SetMouseTurn.
inline float MouseTurnRate(float x, float turnSpeed) {
    const float a = StickAmount(x);
    return a == 0.0f ? 0.0f : std::copysign(a * turnSpeed * 72.0f, x);
}

// ------------------------------------------------------------------ the hands on the handles ------------------------------------------------------------------

// A hand's hold of a handle (4.3). Step 1: a hand holds while its grip is squeezed (the game's own arms are drawn on the gun; there is no reach to take a
// handle by yet). Step 2: a fresh squeeze within reach takes one, past kLetGo from it lets go.
struct Hold {
    bool on = false;
    int handle = -1;
    V3 offset;  // the hand from its handle at its take, in the holding frame (Holds: the hands' line, or the body): turned with that frame after
};
constexpr float kReach = 0.12f;      // step 2: a squeeze takes a handle within this (m)
constexpr float kLetGo = 0.25f;      // step 2: a hand this far from its handle (its offset taken off first) lets go (m)
constexpr float kPairLeast = 0.08f;  // two holding hands closer than this across the ground: their line's heading is unsure, the body's frame instead

// Both hands' holds and the frame their offsets turn with (the review's fifth finding, and a torso's turn): while both hold, apart, the line between them
// (from the left to the right, across the ground: a seated player's torso turned on the Humvee, "hands and all", turns the offsets with the hands; a
// wrist's twist doesn't move it), else the body's yaw (the stick's turn: the room turns about the ring's axis and the offsets with it). A change of frame
// (a hand taking hold or letting go, the hands coming together) puts every holding hand's offset into the new one with its wanted place where it was.
struct Holds {
    Hold hold[2];
    bool pair = false;
    float heading = 0.0f;  // the frame's heading as of the last step
    V3 spread[2];          // with the pair: each held handle from the handles' middle as the pair formed, in its frame (the handles' own spacing)
    bool was[2] = {};      // each grip squeezed at the last step (step 2's fresh squeezes)
};

// The hands' line's heading, both holding and both tracked (a lost hand's place is whatever the runtime last had, or nothing: never a heading).
inline bool PairHeading(const Hold hold[2], const V3 hands[2], const bool tracked[2], float& heading) {
    if (!(hold[0].on && hold[1].on && tracked[0] && tracked[1] && Finite(hands[0]) && Finite(hands[1])))
        return false;
    const V3 d = hands[1] - hands[0];
    if (std::sqrt(d.x * d.x + d.z * d.z) < kPairLeast)
        return false;
    heading = std::atan2(-d.z, -d.x);  // (the yaw whose right, Turn(yaw, (-1, 0, 0)), lies along the line)
    return true;
}

// A hand closes (0 left, 1 right): the handle nearest it with the gun where the game has it, the other's if the nearest is held; its offset from it kept
// in the frame of the given heading, so the gun never jumps as a hand closes and a player whose arms aren't the gunner's moves it as far as his hands move.
// own: each hand its own handle (0 the left's, 1 the right's) whatever's nearest: the handles taken where the hands close (HandleFromHand, the handles'
// rows not measured), each where its own hand was.
inline void Take(Hold holds[2], int hand, V3 handWorld, const Geometry& g, V3 ring, float gameYaw, float gamePitch, float heading, bool own = false) {
    Hold& h = holds[hand & 1];
    const Hold& other = holds[(hand & 1) ^ 1];
    const V3 at[2] = {HandleAt(g, ring, 0, gameYaw, gamePitch), HandleAt(g, ring, 1, gameYaw, gamePitch)};
    int pick = own ? (hand & 1) : Length(handWorld - at[0]) <= Length(handWorld - at[1]) ? 0 : 1;
    if (other.on && other.handle == pick)
        pick ^= 1;
    h.on = true;
    h.handle = pick;
    h.offset = Turn(-heading, handWorld - at[pick]);
}
inline void LetGo(Hold& h) { h = Hold{}; }
// Where a holding hand wants its handle: the hand less its take's offset, turned with its frame.
inline V3 Wanted(const Hold& h, V3 handWorld, float heading) { return handWorld - Turn(heading, h.offset); }
// How far a holding hand is from its handle as the gun is (step 2's let-go): after its take's offset is taken off (a raw distance let go of the Humvee's
// handles mid-turn, the ring's axis 0.18 m in front of the eye and not at the spine: the review's fifth finding).
inline float Apart(const Hold& h, V3 handWorld, float heading, const Geometry& g, V3 ring, float yaw, float pitch) {
    return Length(Wanted(h, handWorld, heading) - HandleAt(g, ring, h.handle, yaw, pitch));
}

// Which side of the ring's axis a gun's handles are on, along the gun (+1 ahead, -1 behind): where its pivot is when it stands off the axis (the Humvee's
// 0.84 m ahead: the gun swings round the gunner, its handles between him and the pivot, ahead of the axis), else the gunner's side (the truck's pivot is
// on its post: the handles between the gunner and the post, behind it).
inline float HandleSide(const Geometry& g) {
    if (std::fabs(g.pivot.z) >= 0.1f)
        return g.pivot.z > 0.0f ? 1.0f : -1.0f;
    return g.eye.z > 0.0f ? 1.0f : -1.0f;
}
// A handle taken where the hand closes (step 2 with the handles' rows not measured: R6): the hand's place as a point of the gun (the gun's frame, from
// its pivot) with the gun where the game has it, so the gun goes where the hands put it, as far as they move it (the owner's rule, both shapes). Along
// the gun at least leastLever from the ring's axis on the handles' side (HandleSide) and from the pivot: on the Humvee the axis stands 0.17 m in front of
// the eye, and a hand closed under the chin, on the axis or behind it, would turn the ring by its every millimetre, or the wrong way; on the truck a
// hand by the post the same. Its sideways place and height are the hand's. The hand's offset from the point (Take) keeps the gun still as it closes.
constexpr float kLeverLeast = 0.25f;
inline V3 HandleFromHand(const Geometry& g, V3 ring, V3 hand, float yaw, float pitch, float leastLever = kLeverLeast) {
    const float side = HandleSide(g);
    V3 q = Turn(-yaw, hand - ring);  // (the ring's frame)
    if (!(q.z * side >= leastLever))
        q.z = side * leastLever;
    V3 h = Tilt(-pitch, q - g.pivot);  // (the gun's frame, from the pivot)
    if (!(std::fabs(h.z) >= leastLever))
        h.z = h.z > 0.0f ? leastLever : -leastLever;
    return h;
}

struct HandsNow {
    V3 at[2];  // each hand in the world
    bool tracked[2] = {};
    bool squeezed[2] = {};
};
struct HoldRules {
    float reach = 0.0f;  // step 2: kReach (a take only within it, by a fresh squeeze); 0 step 1: any squeeze holds
    float letGo = 0.0f;  // step 2: kLetGo; 0 step 1: only the grip's release (or the hand lost) lets go
    bool own = false;    // each hand takes its own handle (Take's own: the handles taken where the hands close)
};
struct HoldEvents {
    bool took[2] = {}, letGo[2] = {};
};

// Each frame on the gun: let-goes (the grip released, the hand not tracked, step 2's distance), takes, the frame kept and changed with its offsets'
// places kept. gameYaw and gamePitch: the game's gun now (its camera); bodyYaw: the body's. A holding hand lost this frame changes the frame from the
// last frame's heading, never from its own place (the second review's tenth finding: a lost hand's place 30 cm off had moved the other's target 7.6
// degrees, at (0, 0, 0) 10.3).
inline HoldEvents HoldStep(Holds& h, const HandsNow& n, const Geometry& g, V3 ring, float gameYaw, float gamePitch, float bodyYaw,
                           const HoldRules& rules = HoldRules{}) {
    HoldEvents e;
    float pairNow = 0.0f;
    const float before = h.pair ? (PairHeading(h.hold, n.at, n.tracked, pairNow) ? pairNow : h.heading) : bodyYaw;
    for (int i = 0; i < 2; ++i)
        if (h.hold[i].on && (!n.squeezed[i] || !n.tracked[i] || !Finite(n.at[i]) ||
                             (rules.letGo > 0.0f && Apart(h.hold[i], n.at[i], before, g, ring, gameYaw, gamePitch) > rules.letGo))) {
            LetGo(h.hold[i]);
            e.letGo[i] = true;
        }
    for (int i = 0; i < 2; ++i) {
        const bool fresh = n.squeezed[i] && !h.was[i];
        h.was[i] = n.squeezed[i];
        if (h.hold[i].on || !n.squeezed[i] || !n.tracked[i] || !Finite(n.at[i]))
            continue;
        if (rules.reach > 0.0f) {
            const float nearest = std::fmin(Length(n.at[i] - HandleAt(g, ring, 0, gameYaw, gamePitch)), Length(n.at[i] - HandleAt(g, ring, 1, gameYaw, gamePitch)));
            if (!fresh || nearest > rules.reach)
                continue;
        }
        Take(h.hold, i, n.at[i], g, ring, gameYaw, gamePitch, before, rules.own);
        e.took[i] = true;
    }
    float pairHeading = 0.0f;
    const bool pair = PairHeading(h.hold, n.at, n.tracked, pairHeading);
    const float heading = pair ? pairHeading : bodyYaw;
    if (pair != h.pair) {
        for (Hold& x : h.hold)
            if (x.on)
                x.offset = Turn(-heading, Turn(before, x.offset));
        if (pair) {
            // The handles' own spacing as they are now (the game's gun), in the pair's frame: the hands' spread and roll never stretch or roll it.
            const V3 a = HandleAt(g, ring, h.hold[0].handle, gameYaw, gamePitch), b = HandleAt(g, ring, h.hold[1].handle, gameYaw, gamePitch);
            const V3 middle = (a + b) * 0.5f;
            h.spread[0] = Turn(-heading, a - middle);
            h.spread[1] = Turn(-heading, b - middle);
        }
    }
    h.pair = pair;
    h.heading = heading;
    return e;
}

// One Gauss-Newton step of the gun's (yaw, pitch) toward the wanted handle places (n of them).
inline void FitStep(const Geometry& g, V3 ring, const int* handles, const V3* wanted, int n, float& yaw, float& pitch) {
    float a = 0.0f, b = 0.0f, d = 0.0f, ry = 0.0f, rp = 0.0f;
    for (int i = 0; i < n; ++i) {
        const V3 tilted = Tilt(pitch, g.handle[handles[i] & 1]);
        const V3 v = g.pivot + tilted;
        const V3 jy = Turn(yaw, {-v.z, 0.0f, v.x});            // d/dyaw
        const V3 jp = Turn(yaw, {0.0f, tilted.z, -tilted.y});  // d/dpitch
        const V3 r = wanted[i] - (ring + Turn(yaw, v));
        a += Dot(jy, jy), b += Dot(jy, jp), d += Dot(jp, jp);
        ry += Dot(jy, r), rp += Dot(jp, r);
    }
    const float damp = 1e-6f + 1e-3f * (a + d);
    a += damp, d += damp;
    const float det = a * d - b * b;
    if (!(std::fabs(det) > 1e-12f))
        return;
    float dy = (d * ry - b * rp) / det, dp = (a * rp - b * ry) / det;
    const float step = std::sqrt(dy * dy + dp * dp);
    if (step > 0.5f)  // (half a radian a step at most: far answers come in a few frames)
        dy *= 0.5f / step, dp *= 0.5f / step;
    if (std::isfinite(dy) && std::isfinite(dp))
        yaw = Wrap(yaw + dy), pitch += dp;
}

// The gun's yaw and pitch that put the held handles nearest where their hands want them (4.4). Both held: the handles' middle where the hands' middle
// wants it, their line turned as the hands' line turns, their own spacing kept (the hands' spread and roll move nothing the gun can't do; the owner's
// "at the same directions, like mirroring each other": hands moved together move the middle), fitted at once: the tilt from the handles' height, the turn
// from their places about the ring's axis (closed form), then one Gauss-Newton step on both. One held: its handle at its hand, two steps from the last
// answer. The pitch inside the gun's limits. From the last answer (yaw, pitch), which it overwrites; false with no hand holding, or a geometry without
// its rows' limits (they're left as they were).
inline bool Solve(const Geometry& g, V3 ring, const Holds& holding, const V3 hands[2], float& yaw, float& pitch) {
    if (!(g.pitchMin < g.pitchMax))
        return false;
    const Hold* holds = holding.hold;
    const float heading = holding.heading;
    int handles[2] = {}, n = 0, which[2] = {};
    V3 wanted[2];
    for (int i = 0; i < 2; ++i)
        if (holds[i].on && Finite(hands[i])) {
            handles[n] = holds[i].handle;
            which[n] = i;
            wanted[n] = Wanted(holds[i], hands[i], heading);
            ++n;
        }
    if (!n || !std::isfinite(yaw) || !std::isfinite(pitch))
        return false;
    if (n == 2 && holding.pair) {
        const V3 middle = (wanted[0] + wanted[1]) * 0.5f;
        for (int k = 0; k < 2; ++k)
            wanted[k] = middle + Turn(heading, holding.spread[which[k]]);
    }
    if (n == 2 && handles[0] != handles[1]) {
        // The tilt: the handles' middle at the wanted places' height, m.y cos(pitch) + m.z sin(pitch) = t, the root nearest the last pitch.
        const V3 m = (g.handle[0] + g.handle[1]) * 0.5f;
        const float t = (wanted[0].y + wanted[1].y) * 0.5f - ring.y - g.pivot.y;
        const float rr = std::sqrt(m.y * m.y + m.z * m.z);
        if (rr > 1e-4f) {
            const float phi = std::atan2(m.z, m.y), across = std::acos(Clamp(t / rr, -1.0f, 1.0f));
            const float p1 = Wrap(phi + across), p2 = Wrap(phi - across);
            pitch = std::fabs(Wrap(p1 - pitch)) <= std::fabs(Wrap(p2 - pitch)) ? p1 : p2;
        }
        pitch = Clamp(pitch, g.pitchMin, g.pitchMax);
        // The turn: the handles about the ring's axis onto the wanted places about it (a rotation in the ground's plane, least squares; the ground's plane as
        // the complex number z - i x, which the yaw turns by e^(i yaw)).
        float re = 0.0f, im = 0.0f;
        for (int i = 0; i < 2; ++i) {
            const V3 v = g.pivot + Tilt(pitch, g.handle[handles[i]]);
            const V3 u = wanted[i] - ring;
            const float a = u.z, b = -u.x, c = v.z, dd = -v.x;
            re += a * c + b * dd;
            im += b * c - a * dd;
        }
        if (re * re + im * im > 1e-10f)
            yaw = std::atan2(im, re);
        FitStep(g, ring, handles, wanted, n, yaw, pitch);
    } else {
        FitStep(g, ring, handles, wanted, n, yaw, pitch);
        FitStep(g, ring, handles, wanted, n, yaw, pitch);
    }
    pitch = Clamp(pitch, g.pitchMin, g.pitchMax);
    return std::isfinite(yaw) && std::isfinite(pitch);
}

// The target's smoothing (4.4): a 1 cm wobble of a hand at a 0.3 m lever is 2 degrees of gun. A low-pass that opens with the target's own speed: steady
// while the hands are slow, no lag to speak of when they sweep.
struct Smooth {
    bool have = false;
    float value = 0.0f, speed = 0.0f;
};
struct SmoothRules {
    float slowHz = 1.5f;   // the cutoff with the target still
    float perRadian = 2.0f;  // ... opened this much a radian a second of its speed
    float speedHz = 1.0f;  // the speed's own cutoff
};
inline float SmoothStep(Smooth& f, float x, float dt, bool wrap, const SmoothRules& r = SmoothRules{}) {
    if (!f.have || !(dt > 0.0f) || !std::isfinite(x)) {
        f.have = std::isfinite(x);
        f.value = x, f.speed = 0.0f;
        return x;
    }
    const auto alpha = [dt](float hz) {
        const float tau = 1.0f / (2.0f * kPi * hz);
        return 1.0f / (1.0f + tau / dt);
    };
    const float step = wrap ? Wrap(x - f.value) : x - f.value;
    f.speed += (step / dt - f.speed) * alpha(r.speedHz);
    const float hz = r.slowHz + r.perRadian * std::fabs(f.speed);
    f.value += step * alpha(hz);
    if (wrap)
        f.value = Wrap(f.value);
    return f.value;
}

// ------------------------------------------------------------------ the body, the eye, the stick ------------------------------------------------------------------

// The body in the seat (4.2): its yaw (the game's sense) and the ring's axis point, fixed to the vehicle. Both vehicles stand still while the player is
// on the gun (the truck moves only in the last 0.3 s before its pull-out), so the world is the vehicle's.
struct Body {
    bool have = false;
    float yaw = 0.0f;
    V3 ring;
};
// At the climb-in's end: the body takes the game camera's yaw (nothing moves), the ring's point taken once from the camera.
inline void BodyAtClimbEnd(Body& b, const Geometry& g, const CameraNow& c) {
    b.ring = RingFromCamera(g, c.place, c.yaw, c.pitch);
    b.yaw = c.yaw;
    b.have = Finite(b.ring) && std::isfinite(b.yaw);
}
// The eye: the gunner's place on the ring with the ring facing the body's yaw.
inline V3 EyeAt(const Body& b, const Geometry& g) { return b.ring + Turn(b.yaw, g.eye); }
// A point in the room (OpenXR's: x right, y up, z back) into the world: the room's straight ahead along the body's front, its centre (where the head
// was at the recenter) at the eye. The stick's turn of the body turns the room about the ring's axis with it.
inline V3 RoomToWorld(const Body& b, const Geometry& g, V3 room, V3 roomCentre) {
    const V3 d = room - roomCentre;
    return EyeAt(b, g) + Turn(b.yaw, {-d.x, d.y, -d.z});
}

// The stick's turn in the seat (4.5): the body about the ring's axis, so the handles stay in the hands and the gun turns with it (on the Humvee a turn in
// place, on the truck an orbit about the post). The turn the stick asks this frame (radians, the game's sense: right positive, as on foot at its speed)
// cut so the eye moves at most eyeSpeed along its circle: on the truck the eye stands 0.63 m from the post, and the on-foot 266 degrees a second would
// carry it sideways at 2.9 m/s (the review's sixth finding); at 0.75 m/s the truck turns 68 degrees a second, the Humvee (0.18 m) its on-foot speed.
constexpr float kOrbitEyeSpeed = 0.75f;
inline float OrbitTurn(float turn, float dt, const Geometry& g, float eyeSpeed = kOrbitEyeSpeed) {
    if (!std::isfinite(turn) || !(dt > 0.0f))
        return 0.0f;
    const float radius = std::sqrt(g.eye.x * g.eye.x + g.eye.z * g.eye.z);
    if (radius < 1e-3f)
        return turn;
    const float most = eyeSpeed / radius * dt;
    return Clamp(turn, -most, most);
}

// The stick's turn in a gun's seat at the seat's own rate (Uprising's run, 2026-12-02: today's stick through the mouse spun the Humvee's turret 798
// degrees in 4.2 s, up to 265 a second, "no way to aim"): the turn this frame asks (radians, as on foot) cut to mostDegrees a second, then to the eye's
// speed on its circle (OrbitTurn). The body turns with it and the gun's target with the body; the hands aim, the stick only turns the player round.
constexpr float kSeatTurnMost = 90.0f;  // degrees a second (weapon.txt "mountturn")
inline float SeatTurn(float turn, float dt, const Geometry& g, float mostDegrees = kSeatTurnMost, float eyeSpeed = kOrbitEyeSpeed) {
    if (!std::isfinite(turn) || !(dt > 0.0f) || !(mostDegrees > 0.0f))
        return 0.0f;
    const float most = mostDegrees * kDeg * dt;
    return OrbitTurn(Clamp(turn, -most, most), dt, g, eyeSpeed);
}

// "mountpush 1" (off by default: players first, the owner's word wanted): the body turning by itself while the hands hold the gun past startDegrees from
// the body's front, faster the further past, at most mostPerSecond.
struct PushRules {
    bool on = false;
    float startDegrees = 50.0f, perDegree = 2.0f, mostPerSecond = 60.0f;
};
inline float PushTurn(float gunYaw, float bodyYaw, float dt, const PushRules& r) {
    if (!r.on || !(dt > 0.0f))
        return 0.0f;
    const float off = Wrap(gunYaw - bodyYaw) / kDeg, past = std::fabs(off) - r.startDegrees;
    if (past <= 0.0f)
        return 0.0f;
    const float rate = std::fmin(past * r.perDegree, r.mostPerSecond);
    return std::copysign(rate * kDeg * dt, off);
}

// ------------------------------------------------------------------ steering the game's turret ------------------------------------------------------------------

// One axis of the turret as its rows have it (degrees and seconds), from the rows alone (AxisRowsOf): none of its own (the second review's twelfth
// finding: a builder who forgot a field steered on a made-up one). most: its rate at the input's most (the way's: the pad's full stick, the mouse's most
// counts a second), lag: its time to speed (its momentum), delay: an input to the camera's first turn, least: the least input that moves it (a share of
// the most), sign: which way the input turns it; lo and hi: its limits (the pitch's row; the yaw has none).
struct AxisRows {
    float most = kNaN, lag = kNaN, delay = kNaN, least = kNaN, sign = kNaN;
    float lo = -kInf, hi = kInf;
};
// Whether the rows are whole: a law given any other asks nothing (SteerAxis refuses them).
inline bool RowsReady(const AxisRows& r) {
    return std::isfinite(r.most) && r.most > 0.0f && std::isfinite(r.lag) && r.lag >= 0.0f && std::isfinite(r.delay) && r.delay >= 0.0f &&
           std::isfinite(r.least) && r.least >= 0.0f && r.least <= 1.0f && (r.sign == 1.0f || r.sign == -1.0f) && !std::isnan(r.lo) && !std::isnan(r.hi) &&
           r.lo < r.hi;
}
struct SteerRules {
    float deadband = 0.15f;       // degrees: an error under this, nothing sent (4.6)
    float horizonTicks = 3.0f;    // the time the law means to close the stopping point's gap in: at least this many game ticks...
    float horizonLags = 1.5f;     // ... and this many of the turret's lags (with its rows off by twice, its coast still braked for)
    float tick = 1.0f / 30.0f;    // the game's tick (s)
    float targetHz = 10.0f;       // the target's own rate's low-pass (Hz; the hands' target comes through SmoothStep already)
    float rateSpan = 0.1f;        // the camera's measured rate: its turn over about this long (s; the camera steps at the game's ticks, so a frame's step is no rate)
    float modelPull = 5.0f;       // the model's rate pulled toward the measured this much a second (a stop it didn't make, a limit, an input of someone else's)
    float brakeTicks = 1.0f;      // the stopping point past the target while the turret turns toward it: the gap braked away over a tick, as hard as the input allows
    // The guards (both off with guards false: the tests' broken laws only).
    bool guards = true;
    // (1) A hard push (this share of the most): the turret turning the other way, faster and faster, past its delay and half its lag and guardSeconds
    // more, by wrongWayDegrees: a wrong sign, told at once (a big first move with the game's invert on).
    float hardPush = 0.25f;
    float wrongWayDegrees = 1.0f;
    float guardSeconds = 0.1f;
    // (2) Any push held one way, whatever its size (the second review's first and second findings: a read that didn't follow the turret, or a wrong sign
    // on a small first move, had run it away while the push stayed under the hard one): from its delay and answerLags of its lag on, window by window
    // (each answerWindow long at least, with answerTurn asked in it at least), the turn the turret made against the turn asked of it. Under answerLow of
    // it answerRuns windows running: no answer; against it by more than answerWrong of it: a wrong sign.
    float answerLags = 2.0f;
    float answerWindow = 0.25f;  // s
    float answerTurn = 0.5f;     // degrees
    float answerLow = 0.1f;
    float answerWrong = 0.25f;
    int answerRuns = 2;
    // A push into a stop answered by nothing (past the middle of the axis's limits toward the push, within stopSlack of that limit) is the stop found
    // where the turret stands, never a fault: the target held inside it from then on (a row a degree or two off, the truck standing on a slope: its
    // pitch is held in the world). Past stopSlack from the row's limit: no answer.
    float stopSlack = 10.0f;     // degrees
    // (3) A push begun from rest (nothing asked for the turret's delay and two lags before it, the camera still): no coast to take for an answer, so the
    // first answer is judged at once, the sign probed by the first move itself (the second review's second finding: "probe the sign at the take"). Past
    // its delay, restTurn against the push: a wrong sign; restTurn with it: answered, done; past its delay and two lags with restAsked asked and under
    // answerLow of it turned: no answer.
    float restRate = 1.0f;       // degrees a second: the camera at rest under this
    float restTurn = 0.5f;       // degrees
    float restAsked = 2.0f;      // degrees
    float learnLeast = 0.15f;     // the strength learned only from a push one way held at least this fraction of the most...
    float learnWindow = 0.25f;    // ... over windows this long, each once the push has lasted the turret's delay and three lags (never the coast after one)
    float learnLow = 0.5f, learnHigh = 2.0f;  // the learned strength within half and twice the row's
};
constexpr int kSentMost = 96;  // the rates asked, kept for the stopping point (at 90 frames a second, a little over a second)

constexpr int kSeenMost = 16;  // the camera's last turns kept for its measured rate (each frame it moved)

struct AxisState {
    bool have = false;
    double at = 0.0;          // the last frame's time
    float angle = 0.0f;       // the game's angle, unwrapped (degrees)
    float rate = 0.0f;        // its rate as measured: its turn over the last rateSpan (degrees a second)
    double seenAt[kSeenMost] = {};
    float seen[kSeenMost] = {};
    int seenNext = 0, seenCount = 0;
    float model = 0.0f;       // its rate as the rates asked make it, through the delay and the lag, kept honest by the measured one
    bool haveTarget = false;
    float target = 0.0f, targetRate = 0.0f;  // the target unwrapped near the angle, and its own rate
    double sentAt[kSentMost] = {};
    float sent[kSentMost] = {};
    int sentNext = 0, sentCount = 0;
    float gain = 1.0f;        // the learned strength against the row's (learnLow to learnHigh)
    int learned = 0;          // windows learned from
    double steadySince = -1.0;  // pushed one way, strongly enough to learn from, since (-1: not)
    float steadySign = 0.0f;
    bool window = false;      // a learning window open
    double windowAt = 0.0;
    float windowFrom = 0.0f;
    float windowSent = 0.0f;  // the turn the rates asked in it ask for, as the turret acts on them (its delay after)
    float targetAcc = 0.0f;   // the target's own change of rate (degrees a second a second)
    double pushSince = -1.0;  // pushed hard one way since (-1: not)
    float pushFrom = 0.0f, pushSign = 0.0f;
    bool pushWatched = false;  // the push's watch begun (past the turret's delay and half its lag)
    float watchFrom = 0.0f, watchRate = 0.0f;
    double leastUntil = -1.0;  // the least input held till then once begun
    float leastSign = 0.0f;
    // The answer watch (guard 2): the push's way and since when, the window open (from when, the angle then, the turn asked in it), the low windows
    // running, the windows judged.
    float answerSign = 0.0f;
    double answerSince = -1.0;
    bool answerOpen = false;
    double answerAt = 0.0;
    float answerFrom = 0.0f, answerAsked = 0.0f;
    int answerLows = 0;
    int judged = 0;
    // Guard 3: whether the last frame asked anything, and since when nothing has been asked (never: long ago); a push from rest watched (where it
    // began, the turn asked since).
    bool askedLast = false;
    double quietSince = -1e30;
    bool restWatch = false;
    float restFrom = 0.0f, restAsked = 0.0f;
    // The stops found (a push into a limit answered by nothing): the target held inside them; how many (for the log).
    float foundLo = -kInf, foundHi = kInf;
    int stopsFound = 0;
    SteerStop stop = SteerStop::kNone;
};

// The rate asked at a moment (the newest asked no later than it; 0 before any).
inline float SentAt(const AxisState& s, double when) {
    for (int k = 0; k < s.sentCount; ++k) {
        const int i = (s.sentNext - 1 - k + kSentMost) % kSentMost;
        if (s.sentAt[i] <= when)
            return s.sent[i];
    }
    return 0.0f;
}

// Where the turret would come to rest if nothing more were asked from now: the rates asked over the last delay still arriving, then its momentum's coast
// (the lag). Degrees, as the game's angle (unwrapped).
inline float StopPoint(const AxisState& s, const AxisRows& r, double now) {
    float angle = s.angle, rate = s.model;
    const float lag = r.lag > 1e-3f ? r.lag : 1e-3f;
    if (r.delay > 0.0f) {
        constexpr int kSteps = 8;
        const float dt = r.delay / kSteps;
        const float pull = 1.0f - std::exp(-dt / lag);
        for (int k = 0; k < kSteps; ++k) {
            rate += (SentAt(s, now - r.delay + (k + 0.5f) * dt) - rate) * pull;
            angle += rate * dt;
        }
    }
    return angle + rate * lag;
}

// The strength learning: over a window of a sustained push, the turret's turn against the turn the rates asked for as it acted on them (the strength
// already in them); the learned strength moves a quarter of the way to what it says, kept within the rules' bounds of the row's.
inline void Learn(AxisState& s, float askedTurn, float turned, const SteerRules& rules = SteerRules{}) {
    if (!(std::fabs(askedTurn) > 0.05f) || !std::isfinite(turned) || !std::isfinite(askedTurn))
        return;
    const float ratio = turned / askedTurn;
    if (!(ratio > 0.0f))
        return;
    const float wanted = Clamp(s.gain * ratio, rules.learnLow, rules.learnHigh);
    s.gain += (wanted - s.gain) * 0.25f;
    ++s.learned;
}

struct AxisOut {
    float rate = 0.0f;   // the rate asked of the turret (degrees a second, the game's sense): 0 sends nothing
    float ask = 0.0f;    // ... at the row's strength, signed for the input (the row's sign applied): what the input's table or counts are made from
    float input = 0.0f;  // ... as a fraction of the input's most (for the log)
    bool sent = false;
    bool refused = false;  // the rows not whole (RowsReady): nothing asked, nothing kept
};

// Each frame for one axis: the target (the hands' gun, degrees), the game's angle (its camera's, degrees), the time (s). wrap: a yaw (both taken round the
// circle). allowed: false asks nothing (no hand on a handle and no stick turn, the climb-in, a stale camera, the game's window behind for the mouse): the
// input goes back to rest at once, nothing left standing. The law: the rate that closes the gap between the target and where the turret would come to
// rest (StopPoint) over a horizon of a few ticks and its lag, plus the target's own rate (a steady sweep followed with no standing lag), cut to the
// turret's most. With its rows right the stopping point brakes for the momentum: no overshoot (for a first-order turret the law's roots are -1/lag and
// -1/horizon, both real; the delay is the stopping point's to carry). Nothing inside the deadband. Under the least input that moves it, the least only
// while the gap is more than the least's own coast (a standing error under that, never a hunt). The guards (SteerRules): a hard push answered the other
// way, faster and faster (a sign wrong); any push held one way answered the other way or not at all, window by window, against the turn it asked (a
// sign wrong, a game not reading the input, a read that doesn't follow the turret): the axis stops for good (stop) and asks nothing more. Rows not
// whole (RowsReady): refused, nothing asked.
inline AxisOut SteerAxis(AxisState& s, const AxisRows& r, float target, float game, double now, bool wrap, bool allowed,
                         const SteerRules& rules = SteerRules{}) {
    AxisOut out;
    if (!RowsReady(r)) {
        out.refused = true;
        return out;
    }
    if (!std::isfinite(game) || !std::isfinite(target) || !std::isfinite(now) || (now < s.at && s.have)) {
        allowed = false;
        if (!std::isfinite(game))
            game = s.angle;
        if (!std::isfinite(target))
            target = s.target;
        if (!std::isfinite(now) || now < s.at)
            now = s.at;
    }
    float dt = s.have ? static_cast<float>(now - s.at) : 0.0f;
    if (!(dt > 0.0f) || dt > 0.25f)
        dt = 0.0f;
    const float lag = r.lag > 1e-3f ? r.lag : 1e-3f;
    // The game's angle (unwrapped) and its measured rate; the model's rate from the rates asked, through the delay and the lag.
    const auto saw = [&]() {
        s.seenAt[s.seenNext] = now;
        s.seen[s.seenNext] = s.angle;
        s.seenNext = (s.seenNext + 1) % kSeenMost;
        if (s.seenCount < kSeenMost)
            ++s.seenCount;
    };
    if (!s.have) {
        s.angle = game;
        s.rate = s.model = 0.0f;
        s.seenCount = 0;
        saw();
    } else {
        const float step = wrap ? WrapDegrees(game - s.angle) : game - s.angle;
        s.angle += step;
        if (step != 0.0f)
            saw();
        if (dt > 0.0f) {
            // The measured rate: the turn from the oldest place seen within the span to now (the camera moves at the game's ticks, two or three frames
            // apart); not moved for a tick and a half, at rest.
            const int newest = (s.seenNext - 1 + kSeenMost) % kSeenMost;
            if (now - s.seenAt[newest] > 1.5f * rules.tick) {
                s.rate = 0.0f;
            } else {
                int oldest = newest;
                for (int k = 1; k < s.seenCount; ++k) {
                    const int i = (s.seenNext - 1 - k + kSeenMost) % kSeenMost;
                    if (now - s.seenAt[i] > rules.rateSpan)
                        break;
                    oldest = i;
                }
                // (from the place before the oldest in the span, when there is one: the span's whole turn)
                const int before = (oldest - 1 + kSeenMost) % kSeenMost;
                const int from = s.seenCount > 1 && before != newest && s.seenAt[before] < s.seenAt[oldest] ? before : oldest;
                const double span = s.seenAt[newest] - s.seenAt[from];  // (between two of its moves: never sagging between ticks)
                if (from != newest && span > 1e-3)
                    s.rate = (s.seen[newest] - s.seen[from]) / static_cast<float>(span);
            }
            s.model += (SentAt(s, now - r.delay) - s.model) * (1.0f - std::exp(-dt / lag));
            s.model += (s.rate - s.model) * (1.0f - std::exp(-dt * rules.modelPull));
        }
    }
    s.have = true;
    s.at = now;
    // The target, unwrapped near the game's angle (inside the axis's limits and the stops found), and its own rate.
    const float t = Clamp(wrap ? s.angle + WrapDegrees(target - s.angle) : target, std::fmax(r.lo, s.foundLo), std::fmin(r.hi, s.foundHi));
    if (s.haveTarget && dt > 0.0f) {
        const float moved = wrap ? WrapDegrees(t - s.target) : t - s.target;
        const float was = s.targetRate;
        s.targetRate += (moved / dt - s.targetRate) * (1.0f - std::exp(-dt * 2.0f * kPi * rules.targetHz));
        s.targetAcc += ((s.targetRate - was) / dt - s.targetAcc) * (1.0f - std::exp(-dt * 2.0f * kPi * rules.targetHz * 0.6f));
    } else {
        s.targetRate = s.targetAcc = 0.0f;
    }
    s.target = t;
    s.haveTarget = true;
    const auto ask = [&](float rate) {
        s.sentAt[s.sentNext] = now;
        s.sent[s.sentNext] = rate;
        s.sentNext = (s.sentNext + 1) % kSentMost;
        if (s.sentCount < kSentMost)
            ++s.sentCount;
        if (rate != 0.0f)
            s.askedLast = true;
        else if (s.askedLast)
            s.askedLast = false, s.quietSince = now;
    };
    if (!allowed || s.stop != SteerStop::kNone) {
        ask(0.0f);
        s.steadySince = -1.0, s.window = false;
        s.pushSince = -1.0;
        s.answerSign = 0.0f, s.answerSince = -1.0, s.answerOpen = false, s.answerLows = 0;
        s.restWatch = false;
        if (!allowed)
            s.targetRate = s.targetAcc = 0.0f;
        return out;
    }
    const float most = r.most * s.gain;
    const float lead = r.delay + lag;
    const float error = t - s.angle;
    // Where the target will be when what's asked now has acted: on at its rate, with its own slowing (a hand stopping), never past where that slowing
    // stops it.
    float ahead = s.targetRate * lead + 0.5f * s.targetAcc * lead * lead;
    if (s.targetRate * s.targetAcc < 0.0f) {
        const float stops = s.targetRate * s.targetRate / (2.0f * std::fabs(s.targetAcc));
        ahead = s.targetRate > 0.0f ? Clamp(ahead, 0.0f, stops) : Clamp(ahead, -stops, 0.0f);
    }
    const float gap = t + ahead - StopPoint(s, r, now);
    // The horizon: a few ticks and the turret's lag. Braking (the stopping point past the target while the turret turns toward it: a hand stopping
    // sooner than the turret can coast to a stop) takes the gap away over a tick, as hard as the input allows: coasting from 30 degrees a second the
    // turret stops 6 degrees on, the full input the other way stops it in 2, and a hand stops in about 4.
    const bool braking = gap * s.model < 0.0f && error * s.model > -rules.deadband;
    float rate = braking ? gap / (rules.brakeTicks * rules.tick) : gap / std::fmax(rules.horizonTicks * rules.tick, rules.horizonLags * lag) + s.targetRate;
    if (std::fabs(error) < rules.deadband && std::fabs(gap) < rules.deadband && std::fabs(s.targetRate) * lead < rules.deadband)
        rate = 0.0f;
    rate = Clamp(rate, -most, most);
    // Under the least input that moves the turret (its dead zones, its momentum's threshold): the least, held for its delay and lag once begun (a pulse
    // shorter never gets its rate past the threshold, and the model would count a turn that never came), while the gap is more than the least's own coast;
    // else nothing: a standing error under that coast, never a hunt.
    const float least = Clamp(r.least, 0.0f, 1.0f) * most;
    if (rate != 0.0f && std::fabs(rate) < least) {
        const float sign = rate > 0.0f ? 1.0f : -1.0f;
        if (now < s.leastUntil && sign == s.leastSign && error * sign > 0.0f) {
            rate = sign * least;
        } else if (std::fabs(gap) > least * lead) {
            rate = sign * least;
            s.leastUntil = now + lead;
            s.leastSign = sign;
        } else {
            rate = 0.0f;
        }
    }
    // Guard 1, on hard pushes: watched from the turret's delay and half its lag on, pushed one way, a wrong sign turns it faster and faster the other
    // way (an overshoot's coast against the push only slows).
    const float sign = std::fabs(rate) >= rules.hardPush * most ? (rate > 0.0f ? 1.0f : -1.0f) : 0.0f;
    if (sign == 0.0f || sign != s.pushSign) {
        s.pushSince = sign != 0.0f ? now : -1.0;
        s.pushFrom = s.angle;
        s.pushSign = sign;
        s.pushWatched = false;
    } else if (s.pushSince >= 0.0 && rules.guards) {
        const double over = now - s.pushSince - r.delay - 0.5f * lag;
        if (over > 0.0 && !s.pushWatched) {
            s.pushWatched = true;
            s.watchFrom = s.angle;
            s.watchRate = s.rate * sign;
        }
        const float moved = (s.angle - s.watchFrom) * sign, sped = s.rate * sign - s.watchRate;
        if (s.pushWatched && over > rules.guardSeconds && moved < -rules.wrongWayDegrees && sped < -0.1f * most)
            s.stop = SteerStop::kWrongWay;
    }
    // Guards 2 and 3, on any push held one way, whatever its size, against the turn it asked (the rates asked, as the turret acts on them: their delay
    // after). Guard 3, a push begun from rest: its first answer judged at once. Guard 2, every push: window by window from the turret's delay and
    // answerLags of its lag on (its coast from before the push mostly spent); a frame's gap (dt 0) opens the window again. A push into a stop answered by
    // nothing is the stop found (stopSlack), never a fault.
    const float way = rate > 0.0f ? 1.0f : rate < 0.0f ? -1.0f : 0.0f;
    const auto noAnswer = [&](float pushed) {
        const bool limited = std::isfinite(r.lo) && std::isfinite(r.hi), up = pushed > 0.0f;
        const float middle = 0.5f * (r.lo + r.hi);
        if (limited && (up ? s.angle > middle && s.angle >= r.hi - rules.stopSlack : s.angle < middle && s.angle <= r.lo + rules.stopSlack)) {
            if (up)
                s.foundHi = std::fmin(s.foundHi, s.angle);
            else
                s.foundLo = std::fmax(s.foundLo, s.angle);
            ++s.stopsFound;
            return;
        }
        s.stop = SteerStop::kNoAnswer;
    };
    if (way == 0.0f || way != s.answerSign) {
        // Guard 3 armed by a push from rest: nothing asked for the delay and two lags before it (no input in flight, no momentum), the camera still.
        s.restWatch = rules.guards && way != 0.0f && !s.askedLast && now - s.quietSince >= r.delay + 2.0f * lag && std::fabs(s.rate) < rules.restRate;
        s.restFrom = s.angle, s.restAsked = 0.0f;
        s.answerSign = way;
        s.answerSince = way != 0.0f ? now : -1.0;
        s.answerOpen = false;
        s.answerLows = 0;
    } else if (rules.guards && s.stop == SteerStop::kNone) {
        if (s.restWatch && dt > 0.0f) {
            s.restAsked += SentAt(s, now - r.delay) * dt;
            const float moved = (s.angle - s.restFrom) * way;
            const double since = now - s.answerSince;
            if (since > r.delay && moved <= -rules.restTurn) {
                s.stop = SteerStop::kWrongWay;
            } else if (moved >= rules.restTurn) {
                s.restWatch = false;  // (answered the way asked: the sign borne out)
            } else if (since > r.delay + 2.0f * lag && std::fabs(s.restAsked) >= rules.restAsked && moved < rules.answerLow * std::fabs(s.restAsked)) {
                s.restWatch = false;
                noAnswer(way);  // (or a stop found)
            }
        }
    } else if (rules.guards) {
        s.restWatch = false;
    }
    if (rules.guards && s.stop == SteerStop::kNone && way != 0.0f && way == s.answerSign && now > s.answerSince) {
        if (!(dt > 0.0f)) {
            s.answerOpen = false;
        } else if (!s.answerOpen) {
            if (now - s.answerSince >= r.delay + rules.answerLags * lag)
                s.answerOpen = true, s.answerAt = now, s.answerFrom = s.angle, s.answerAsked = 0.0f;
        } else {
            s.answerAsked += SentAt(s, now - r.delay) * dt;
            if (now - s.answerAt >= rules.answerWindow && std::fabs(s.answerAsked) >= rules.answerTurn) {
                const float turned = s.angle - s.answerFrom, share = turned / s.answerAsked;
                ++s.judged;
                if (share < -rules.answerWrong) {
                    s.stop = SteerStop::kWrongWay;
                } else if (share < rules.answerLow) {
                    if (++s.answerLows >= rules.answerRuns) {
                        s.answerLows = 0;
                        noAnswer(way);  // (or a stop found)
                    }
                } else {
                    s.answerLows = 0;
                }
                s.answerAt = now, s.answerFrom = s.angle, s.answerAsked = 0.0f;
            }
        }
    }
    if (s.stop != SteerStop::kNone) {
        ask(0.0f);
        return out;
    }
    // The strength learned only from a push one way held strongly past the turret's delay and three lags, never from the coast after one (the review's
    // fourth finding): each window's turn against the turn the rates asked for, as the turret acted on them (its delay after).
    const float pushing = std::fabs(rate) >= rules.learnLeast * most ? (rate > 0.0f ? 1.0f : -1.0f) : 0.0f;
    if (pushing != 0.0f && pushing == s.steadySign && s.steadySince >= 0.0) {
        if (now - s.steadySince >= r.delay + 3.0f * lag) {
            if (!s.window) {
                s.window = true, s.windowAt = now, s.windowFrom = s.angle, s.windowSent = 0.0f;
            } else {
                s.windowSent += SentAt(s, now - r.delay) * dt;
                if (now - s.windowAt >= rules.learnWindow) {
                    Learn(s, s.windowSent, s.angle - s.windowFrom, rules);
                    s.windowAt = now, s.windowFrom = s.angle, s.windowSent = 0.0f;
                }
            }
        }
    } else {
        s.steadySince = pushing != 0.0f ? now : -1.0;
        s.steadySign = pushing;
        s.window = false;
    }
    ask(rate);
    out.rate = rate;
    out.ask = r.sign * rate / s.gain;
    out.input = r.sign * rate / most;
    out.sent = rate != 0.0f;
    return out;
}

// ------------------------------------------------------------------ the inputs: the pad's right stick, the mouse ------------------------------------------------------------------

// A rate table as R5 measures it: (stick, degrees a second) pairs from the dead zone's edge to the whole stick, rising (the seat's curve has knees at
// 0.25, 0.75, 0.875 and 0.95 of its own range: four points from 0.25 to 1 read its top half as a straight line and missed half the rate there).
struct PadTable {
    int n = 0;
    float stick[6] = {}, rate[6] = {};
};
inline PadTable PadTableOf(const Measure& m) {
    PadTable t;
    for (int i = 0; i + 1 < kRowNumbers && t.n < 6; i += 2) {
        if (!(std::isfinite(m.value[i]) && std::isfinite(m.value[i + 1])))
            break;  // (its pairs end at the first not filled: RowState refuses any after a gap)
        t.stick[t.n] = m.value[i], t.rate[t.n] = m.value[i + 1], ++t.n;
    }
    return t;
}
inline float PadMost(const PadTable& t) { return t.n ? t.rate[t.n - 1] : 0.0f; }
// The stick that asks a rate (signed; degrees a second): the table read backward, the dead zone's edge for the least; 0 for none; the full stick past
// the most.
inline float PadStick(const PadTable& t, float rate) {
    if (rate == 0.0f || t.n < 2 || !std::isfinite(rate))
        return 0.0f;
    const float want = std::fabs(rate);
    float stick = t.stick[t.n - 1];
    if (want <= t.rate[0]) {
        stick = t.stick[0];
    } else {
        for (int i = 1; i < t.n; ++i)
            if (want <= t.rate[i]) {
                const float span = t.rate[i] - t.rate[i - 1];
                stick = t.stick[i - 1] + (t.stick[i] - t.stick[i - 1]) * (span > 0.0f ? (want - t.rate[i - 1]) / span : 1.0f);
                break;
            }
    }
    return std::copysign(Clamp(stick, 0.0f, 1.0f), rate);
}
// ... and the rate a stick asks (the table read forward; for the tests).
inline float PadRate(const PadTable& t, float stick) {
    const float s = std::fabs(stick);
    if (t.n < 2 || s < t.stick[0])
        return 0.0f;
    for (int i = 1; i < t.n; ++i)
        if (s <= t.stick[i]) {
            const float span = t.stick[i] - t.stick[i - 1];
            return std::copysign(t.rate[i - 1] + (t.rate[i] - t.rate[i - 1]) * (span > 0.0f ? (s - t.stick[i - 1]) / span : 1.0f), stick);
        }
    return std::copysign(t.rate[t.n - 1], stick);
}

// The mouse: counts this frame for a rate (degrees a second) over the frame's seconds, the fraction carried to the next (no drift), at most `most` a frame.
struct MouseCarry {
    float carry = 0.0f;
};
inline int MouseCounts(MouseCarry& c, float rate, float seconds, float degreesPerCount, int most) {
    if (!(degreesPerCount > 0.0f) || !std::isfinite(rate) || !(seconds > 0.0f) || rate == 0.0f) {
        c.carry = 0.0f;  // (stopped: nothing owed)
        return 0;
    }
    c.carry += rate * seconds / degreesPerCount;
    int n = static_cast<int>(c.carry);  // (toward zero, the rest carried)
    if (n > most)
        n = most;
    else if (n < -most)
        n = -most;
    c.carry -= static_cast<float>(n);
    if (std::fabs(c.carry) > 1.0f)
        c.carry = std::copysign(1.0f, c.carry);  // (cut to the most: what's over isn't owed)
    return n;
}

// ------------------------------------------------------------------ the rows into the law ------------------------------------------------------------------

// Which way an input turns an axis (0 the yaw, 1 the pitch) for this player: the row's sign (kRowPadAnswer's or kRowMouseAnswer's, the game's vertical
// invert as it was when R5 measured it), flipped on the pitch when the player's own invert key (keyNow, read from the profile by the runtime; not a
// number: not read) differs from its value then and the key flips that way's pitch (kRowInvert; "none": no key does). The second review's second
// finding: a player with the vehicle invert on would have had the pitch's sign wrong from the first push. 0: the rows not whole.
inline float SignOf(const Gun& g, uint32_t way, int axis, float keyNow) {
    const int answer = way == kNeedPad ? kRowPadAnswer : way == kNeedMouse ? kRowMouseAnswer : -1;
    if (answer < 0 || (axis != 0 && axis != 1) || RowState(g, answer) != RowFault::kNone || RowState(g, kRowInvert) != RowFault::kNone)
        return 0.0f;
    float sign = g.m[answer].value[1 + axis];
    if (sign != 1.0f && sign != -1.0f)
        return 0.0f;
    const Measure& invert = g.m[kRowInvert];
    const int flips = static_cast<int>(invert.value[1]);
    const bool keyed = !SameText(invert.text, "none") && (flips & (way == kNeedPad ? 1 : 2)) != 0;
    if (axis == 1 && keyed && std::isfinite(keyNow) && ((keyNow != 0.0f) != (invert.value[0] != 0.0f)))
        sign = -sign;
    return sign;
}

// One axis's rows (0 the yaw, 1 the pitch) for one way (kNeedPad or kNeedMouse), from the gun's rows alone: false, and out left unfilled (SteerAxis
// refuses it), while any row they need isn't as the laws take it. The pad's table and the mouse's degrees a count come with them for the outputs.
inline bool AxisRowsOf(const Gun& g, int axis, uint32_t way, AxisRows& out, float keyNow = kNaN, PadTable* table = nullptr, float* degreesPerCount = nullptr) {
    out = AxisRows{};
    if ((axis != 0 && axis != 1) || (way != kNeedPad && way != kNeedMouse) || !Ready(g, kNeedSteer | way))
        return false;
    AxisRows r;
    if (way == kNeedPad) {
        const PadTable t = PadTableOf(g.m[axis == 0 ? kRowPadYaw : kRowPadPitch]);
        r.most = PadMost(t);
        if (table)
            *table = t;
    } else {
        const Measure& m = g.m[axis == 0 ? kRowMouseYaw : kRowMousePitch];
        r.most = m.value[0] * m.value[1];
        if (degreesPerCount)
            *degreesPerCount = m.value[0];
    }
    const Measure& answer = g.m[way == kNeedPad ? kRowPadAnswer : kRowMouseAnswer];
    r.lag = g.m[kRowLag].value[axis];
    r.delay = answer.value[0];
    r.least = answer.value[3 + axis];
    r.sign = SignOf(g, way, axis, keyNow);
    if (axis == 1)
        r.lo = g.m[kRowPitchLimits].value[0], r.hi = g.m[kRowPitchLimits].value[1];
    if (!RowsReady(r))
        return false;
    out = r;
    return true;
}

// ------------------------------------------------------------------ the seat's steering ------------------------------------------------------------------

// Both axes as the runtime steers them each frame on the gun (src/mountseat.cpp, once its outputs are built): their rows (AxisRowsOf) and states.
struct SeatAxes {
    AxisRows rows[2];
    AxisState axis[2];
};
struct SeatSteerOut {
    AxisOut axis[2];   // 0 the yaw, 1 the pitch: what to send (nothing at all once stopped)
    bool stopped = false;
};
// One frame: the hands' target (radians, the game's sense), the game's camera as it made it, the time; allowed: a hand on a handle or the stick
// turning, and (the mouse) the game's window in front. Steered only on the gun, its steering not stopped, the camera fresh. A guard's stop on either
// axis ends the steering of both for the rest of this seat: StopSteering, so the next SeatStep puts the seat to another seat, today's behaviour (the
// second review's third finding), and nothing more is asked of either axis.
inline SeatSteerOut SeatSteer(Seat& seat, SeatAxes& a, float targetYaw, float targetPitch, const CameraNow& c, double now, bool allowed,
                              const SteerRules& rules = SteerRules{}) {
    SeatSteerOut out;
    const bool on = seat.state == State::kGun && seat.stopped == SteerStop::kNone && allowed && c.fresh;
    const float targets[2] = {targetYaw / kDeg, targetPitch / kDeg}, games[2] = {c.yaw / kDeg, c.pitch / kDeg};
    for (int i = 0; i < 2; ++i)
        out.axis[i] = SteerAxis(a.axis[i], a.rows[i], targets[i], games[i], now, i == 0, on, rules);
    for (int i = 0; i < 2; ++i)
        if (a.axis[i].stop != SteerStop::kNone)
            StopSteering(seat, i, a.axis[i].stop);
    if (seat.stopped != SteerStop::kNone) {
        out.axis[0] = out.axis[1] = AxisOut{};
        out.stopped = true;
    }
    return out;
}

// ------------------------------------------------------------------ steering by angle: the mouse ------------------------------------------------------------------

// Uprising's run (2026-12-02, R5) found the turret's mouse input an angle, not a rate: each count of the mouse's X turns the ring 0.1083 degrees, a frame
// takes about 110 counts at most, the least step one count; the camera's first turn 1-3 frames after the move (0.018-0.045 s), 85% of it within 0.05 s,
// all of it in 0.1-0.2 s, no overshoot, no momentum; the mouse's Y the gun's pitch about 0.105 degrees a count. So the gun is steered by angle: each
// frame the counts that close a share of the gap between where the hands want the gun and where it will stand once the counts already sent have shown
// (their delay and settle), at the measured degrees a count, learned on from what the turret does with them (another player's vehicle mouse sensitivity
// is another number of degrees a count), at most what a frame takes. Nothing to brake, nothing to coast. The rate law above stays for the pad's stick.

// One axis's rows (AngleRowsOf: the gun's rows alone, none of the law's own).
struct AngleRows {
    float perCount = kNaN;  // degrees a count (kRowMouseYaw's or kRowMousePitch's)
    float delay = kNaN;     // s: a count's first turn of the camera (kRowMouseAnswer's)
    float sign = kNaN;      // +1 or -1: which way a count turns the axis (kRowMouseAnswer's)
    float lo = -kInf, hi = kInf;  // degrees: the pitch's limits (kRowPitchLimits'); the yaw has none
};
inline bool AngleRowsReady(const AngleRows& r) {
    return std::isfinite(r.perCount) && r.perCount > 0.0f && std::isfinite(r.delay) && r.delay >= 0.0f && (r.sign == 1.0f || r.sign == -1.0f) &&
           !std::isnan(r.lo) && !std::isnan(r.hi) && r.lo < r.hi;
}
// An axis's rows (0 the yaw, 1 the pitch) from the gun's rows alone: false, and out left unfilled (AngleStep refuses it), while any row kNeedAngle names
// isn't as the laws take it.
inline bool AngleRowsOf(const Gun& g, int axis, AngleRows& out) {
    out = AngleRows{};
    if ((axis != 0 && axis != 1) || !Ready(g, kNeedAngle))
        return false;
    AngleRows r;
    r.perCount = g.m[axis == 0 ? kRowMouseYaw : kRowMousePitch].value[0];
    r.delay = g.m[kRowMouseAnswer].value[0];
    r.sign = g.m[kRowMouseAnswer].value[1 + axis];
    if (axis == 1)
        r.lo = g.m[kRowPitchLimits].value[0], r.hi = g.m[kRowPitchLimits].value[1];
    if (!AngleRowsReady(r))
        return false;
    out = r;
    return true;
}

struct AngleRules {
    int mostPerFrame = 100;    // counts a frame at most (R5: about 110 taken in one frame on the yaw, 100 whole on the pitch)
    float shownAfter = 0.15f;  // s past a count's delay by which it has shown all of its turn (R5: complete in 0.1-0.2 s of the move)
    float latency = 0.05f;     // s past a count's delay by which most of its turn has shown (R5: 85% within 0.05 s of the move): the windows' alignment
    float deadband = 0.06f;    // degrees: a gap under this asks nothing (half a count), and nothing owed is kept
    float margin = 1.0f;       // degrees: the target kept this far inside the pitch's limits
    // The first push's probe (the second review's "probe the sign at the take"): till a rest has borne the turret's answer out (its sign, and its
    // degrees a count: another player's vehicle mouse sensitivity), at most probeMost degrees are asked from where it rested, so neither a wrong sign
    // nor another degrees a count throws the gun far: probeAnswer against the push, at once, a wrong sign (the game's vertical invert).
    float probeMost = 2.0f;    // degrees
    float probeAnswer = 0.5f;  // degrees
    // The answer. At rest (nothing sent for the count's delay and shownAfter): the turn made since the last rest against the turn asked, at least
    // judgeTurn asked: against it by more than wrongShare, a wrong sign; under lowShare of it, no answer, or, toward a pitch's limit and within stopSlack
    // of it, its stop found there (the target held inside it from then on, never a fault); else the degrees a count learned from it (the probe's whole
    // ratio within firstLow and firstHigh, then within 0.5 and 2 a rest), within gainLow and gainHigh of the row's; then where the turret will stand
    // is where it stands. On the move, window by window (at least windowSeconds and windowTurn asked one way, the asked turn taken its delay and
    // latency ago): the same judgment, lowRuns windows running for no answer, the degrees a count learned on a gainStep power of the ratio.
    float judgeTurn = 1.0f;     // degrees
    float windowSeconds = 0.4f;
    float windowTurn = 2.0f;    // degrees
    float wrongShare = 0.25f;
    float lowShare = 0.1f;
    int lowRuns = 2;
    float stopSlack = 10.0f;    // degrees
    float firstLow = 0.25f, firstHigh = 4.0f;
    float windowKeepLow = 0.8f, windowKeepHigh = 1.25f;  // a window's ratio within these teaches nothing (the asked turn's alignment errs that much)
    float gainStep = 0.5f;
    float gainLow = 0.2f, gainHigh = 5.0f;
    bool guards = true;         // (false: the tests' law without them)
};

constexpr int kAngleHistoryMost = 128;
struct AngleAxis {
    bool have = false;
    double at = 0.0;
    float angle = 0.0f;    // the game's angle, unwrapped (degrees)
    float target = 0.0f;   // the target as last taken, unwrapped near it (inside the limits and the stops found)
    bool haveCommand = false;
    float command = 0.0f;  // where the turret will stand once all that's sent has shown (degrees, as the angle)
    float asked = 0.0f;    // every turn asked so far, summed (degrees, at the degrees a count as then learned)
    double lastSentAt = -1e30;  // the last frame anything was sent
    bool rested = true;    // at rest since then (judged and set where it stands)
    float restAngle = 0.0f, restAsked = 0.0f;  // the angle and the asked sum at the last rest
    // The asked sum as it was, a frame each (the newest at historyNext - 1): the windows' asked turn its delay and latency ago.
    double historyAt[kAngleHistoryMost] = {};
    float historyAsked[kAngleHistoryMost] = {};
    int historyNext = 0, historyCount = 0;
    float carry = 0.0f;    // a count's fraction owed (the mouse's own sign)
    float gain = 1.0f;     // the degrees a count learned, against the row's
    int learned = 0;       // judgments learned from
    bool confirmed = false;  // a rest has borne the answer out (its sign, its degrees a count): no more probe
    // The answer's window on the move: open since, the angle and the asked sum (its delay and latency ago) then, its way; the low windows running.
    bool window = false;
    double windowAt = 0.0;
    float windowAngle = 0.0f, windowAsked = 0.0f, windowSign = 0.0f, windowLast = 0.0f;
    int lows = 0;
    int judged = 0;
    // The stops found (a push into a limit answered by nothing): the target held inside them; how many (for the log).
    float foundLo = -kInf, foundHi = kInf;
    int stopsFound = 0;
    SteerStop stop = SteerStop::kNone;
};

struct AngleOut {
    int counts = 0;        // to send this frame, the mouse's own sign
    float gap = 0.0f;      // degrees: the target less where the turret will stand once what's sent has shown
    bool refused = false;  // the rows not whole: nothing asked, nothing kept
};

// The asked sum as it was at a moment (the newest kept no later than it); false before any was kept that long ago.
inline bool AskedThen(const AngleAxis& s, double when, float& asked) {
    for (int k = 0; k < s.historyCount; ++k) {
        const int i = (s.historyNext - 1 - k + kAngleHistoryMost) % kAngleHistoryMost;
        if (s.historyAt[i] <= when) {
            asked = s.historyAsked[i];
            return true;
        }
    }
    return false;
}

// Each frame for one axis: the target (the hands' gun, degrees), the game's angle (its camera's, degrees), the time (s). wrap: a yaw. allowed: false asks
// nothing (no hand on a handle and no stick turn, a stale camera, the game's window behind, the game's own zoom on): nothing owed is kept. Where the
// turret will stand once all that's sent has shown (the command) moves with each count sent, at the degrees a count learned, so a step is asked once,
// in as few frames as the most a frame takes, and nothing is asked twice whatever the delay (a gap's closing judged against what the camera shows
// would ask again everything the delay hides); at each rest it is set where the turret stands, so a count the game didn't take, or another degrees a
// count than the row's, is made good, and learned from. A guard's stop (a wrong sign, no answer) asks nothing more of the axis, ever (SeatAngleSteer ends
// the seat's steering with it).
inline AngleOut AngleStep(AngleAxis& s, const AngleRows& r, float target, float game, double now, bool wrap, bool allowed,
                          const AngleRules& rules = AngleRules{}) {
    AngleOut out;
    if (!AngleRowsReady(r)) {
        out.refused = true;
        return out;
    }
    if (!std::isfinite(game) || !std::isfinite(target) || !std::isfinite(now) || (s.have && now < s.at)) {
        allowed = false;
        if (!std::isfinite(game))
            game = s.angle;
        if (!std::isfinite(target))
            target = s.target;
        if (!std::isfinite(now) || (s.have && now < s.at))
            now = s.at;
    }
    const bool had = s.have;
    const double last = s.at;
    if (!had)
        s.angle = game;
    else
        s.angle += wrap ? WrapDegrees(game - s.angle) : game - s.angle;
    s.have = true;
    s.at = now;
    const float dt = had ? static_cast<float>(now - last) : 0.0f;
    if (!s.haveCommand || !had || !(dt > 0.0f && dt <= 0.25f)) {
        // (a start, or a gap: where the turret stands; nothing of before is in flight any more, nor judged)
        s.command = s.angle;
        s.haveCommand = true;
        s.rested = true;
        s.restAngle = s.angle, s.restAsked = s.asked;
        s.historyCount = 0;
        s.window = false;
    }
    const float horizon = r.delay + rules.shownAfter;
    // The answer.
    const auto noAnswer = [&](float way) {
        // Toward a limit, within stopSlack of it and past the middle: its stop found where the turret stands, the target held inside it.
        const bool limited = std::isfinite(r.lo) && std::isfinite(r.hi), up = way > 0.0f;
        const float middle = 0.5f * (r.lo + r.hi);
        if (limited && (up ? s.angle > middle && s.angle >= r.hi - rules.stopSlack : s.angle < middle && s.angle <= r.lo + rules.stopSlack)) {
            if (up)
                s.foundHi = std::fmin(s.foundHi, s.angle);
            else
                s.foundLo = std::fmax(s.foundLo, s.angle);
            ++s.stopsFound;
            s.command = s.angle;  // (what was sent into the stop never shows)
            return;
        }
        s.stop = SteerStop::kNoAnswer;
    };
    // The turn made against the turn asked: a wrong sign, no answer (low runs), or the degrees a count learned (the ratio within lowest and highest a
    // judgment, as its power step).
    const auto judge = [&](float turned, float askedTurn, int lowsNeeded, float lowest, float highest, float step) {
        const float ratio = turned / askedTurn;
        ++s.judged;
        if (ratio < -rules.wrongShare) {
            s.stop = SteerStop::kWrongWay;
            return false;
        }
        if (ratio < rules.lowShare) {
            if (++s.lows >= lowsNeeded) {
                s.lows = 0;
                noAnswer(askedTurn > 0.0f ? 1.0f : -1.0f);
            }
            return false;
        }
        s.lows = 0;
        if (step < 1.0f && ratio >= rules.windowKeepLow && ratio <= rules.windowKeepHigh)
            return true;  // (a window on the move: its alignment's own error, nothing to learn)
        s.gain = Clamp(s.gain * std::pow(Clamp(ratio, lowest, highest), step), rules.gainLow, rules.gainHigh);
        ++s.learned;
        return true;
    };
    // The probe: a turn against the push from the last rest, at once a wrong sign (never waiting for the rest, which would let it run on).
    if (rules.guards && s.stop == SteerStop::kNone && !s.confirmed && !s.rested) {
        const float askedTurn = s.asked - s.restAsked;
        if (std::fabs(askedTurn) > 1e-4f && (s.angle - s.restAngle) * (askedTurn > 0.0f ? 1.0f : -1.0f) <= -rules.probeAnswer)
            s.stop = SteerStop::kWrongWay;
    }
    // At rest: judged (the first time the probe's measure: its sign and its degrees a count), then where it will stand is where it stands.
    if (!s.rested && now - s.lastSentAt >= horizon && s.stop == SteerStop::kNone) {
        const float askedTurn = s.asked - s.restAsked, turned = s.angle - s.restAngle;
        if (rules.guards && std::fabs(askedTurn) >= rules.judgeTurn) {
            if (s.confirmed)
                judge(turned, askedTurn, 1, 0.5f, 2.0f, 1.0f);
            else if (judge(turned, askedTurn, 1, rules.firstLow, rules.firstHigh, 1.0f))
                s.confirmed = true;
        }
        s.command = s.angle;
        s.rested = true;
        s.restAngle = s.angle, s.restAsked = s.asked;
        s.window = false;
    }
    // On the move, window by window (the asked turn as the turret shows most of it: its delay and latency ago).
    if (rules.guards && s.confirmed && !s.rested && s.stop == SteerStop::kNone) {
        float askedThen = 0.0f;
        if (AskedThen(s, now - r.delay - rules.latency, askedThen)) {
            const float step = askedThen - s.windowLast;
            const float way = step > 1e-4f ? 1.0f : step < -1e-4f ? -1.0f : 0.0f;
            if (!s.window || (way != 0.0f && way != s.windowSign)) {
                s.window = true;
                s.windowAt = now, s.windowAngle = s.angle, s.windowAsked = askedThen, s.windowSign = way;
            } else {
                const float askedTurn = askedThen - s.windowAsked;
                if (std::fabs(askedTurn) >= rules.windowTurn && now - s.windowAt >= rules.windowSeconds) {
                    judge(s.angle - s.windowAngle, askedTurn, rules.lowRuns, 0.5f, 2.0f, rules.gainStep);
                    s.windowAt = now, s.windowAngle = s.angle, s.windowAsked = askedThen;
                }
            }
            s.windowLast = askedThen;
        }
    }
    // The target, unwrapped near where the turret will stand, inside the limits and the stops found.
    const float lo = std::fmax(r.lo + rules.margin, s.foundLo), hi = std::fmin(r.hi - rules.margin, s.foundHi);
    float t = wrap ? s.command + WrapDegrees(target - s.command) : target;
    t = lo <= hi ? Clamp(t, lo, hi) : Clamp(t, std::fmin(lo, hi), std::fmax(lo, hi));
    s.target = t;
    float gap = t - s.command;
    out.gap = gap;
    int n = 0;
    if (allowed && s.stop == SteerStop::kNone && std::fabs(gap) >= rules.deadband) {
        // Till a rest has borne the answer out, a probe's worth from where it rested (a wrong sign shows within a couple of degrees, another degrees a
        // count than the row's throws it no further than that).
        if (rules.guards && !s.confirmed) {
            const float done = s.asked - s.restAsked;
            gap = Clamp(gap, std::fmin(0.0f, -rules.probeMost - done), std::fmax(0.0f, rules.probeMost - done));
            if (std::fabs(gap) < rules.deadband)
                gap = 0.0f;  // (the probe's worth asked: nothing more till its rest, never a count back for a rounding)
        }
    }
    if (allowed && s.stop == SteerStop::kNone && std::fabs(gap) >= rules.deadband) {
        const float perCount = r.perCount * s.gain;
        const float want = gap / perCount * r.sign + s.carry;
        n = static_cast<int>(want);  // (toward zero, the rest carried)
        if (n > rules.mostPerFrame)
            n = rules.mostPerFrame;
        else if (n < -rules.mostPerFrame)
            n = -rules.mostPerFrame;
        s.carry = Clamp(want - static_cast<float>(n), -1.0f, 1.0f);
        if (n != 0) {
            const float turn = static_cast<float>(n) * r.sign * perCount;
            s.command += turn;
            s.asked += turn;
            s.lastSentAt = now;
            s.rested = false;
        }
    } else {
        s.carry = 0.0f;
    }
    s.historyAt[s.historyNext] = now;
    s.historyAsked[s.historyNext] = s.asked;
    s.historyNext = (s.historyNext + 1) % kAngleHistoryMost;
    if (s.historyCount < kAngleHistoryMost)
        ++s.historyCount;
    out.counts = n;
    return out;
}

// Both axes as the runtime steers them each frame on the gun (src/mountseat.cpp): their rows (AngleRowsOf) and states.
struct SeatAngles {
    AngleRows rows[2];
    AngleAxis axis[2];
};
struct SeatAngleOut {
    int counts[2] = {};   // the mouse's X and Y to send (nothing at all once stopped)
    float gap[2] = {};    // degrees
    bool stopped = false;
};
// One frame: the hands' target (radians, the game's sense), the game's camera as it made it, the time; allowed: a hand on a handle or the stick turning,
// the game's window in front, its zoom off. Steered only on the gun, its steering not stopped, the camera fresh. A guard's stop on either axis ends the
// steering of both for the rest of this seat (StopSteering: the next SeatStep puts the seat to another seat, today's behaviour, said).
// A frame without the game's gun read (the camera not fresh: its weapon camera not written within 80 ms, src/mountseat.cpp's kGunReadFreshMs; the pause
// menu, a hitch, the watch armed again) is no reading: nothing sent and nothing judged, and the next frame with one starts again from where the turret stands then (each axis's start, as after a
// gap). Its angles aren't the turret's (CameraNow leaves them 0): taken as a reading, they had judged a wrong way or no answer at the next rest, or set the
// command where the turret wasn't and swung it by its whole angle once the camera came back (the review of lane-mount50-1202, its second and seventh).
inline SeatAngleOut SeatAngleSteer(Seat& seat, SeatAngles& a, float targetYaw, float targetPitch, const CameraNow& c, double now, bool allowed,
                                   const AngleRules& rules = AngleRules{}) {
    SeatAngleOut out;
    if (!c.fresh || !std::isfinite(c.yaw) || !std::isfinite(c.pitch)) {
        for (AngleAxis& x : a.axis) {
            x.haveCommand = false;  // (AngleStep's start at the next reading: the command, the rest and the windows where the turret stands then)
            x.carry = 0.0f;
            x.lows = 0;
        }
        out.stopped = seat.stopped != SteerStop::kNone;
        return out;
    }
    const bool on = seat.state == State::kGun && seat.stopped == SteerStop::kNone && allowed && c.fresh;
    const float targets[2] = {targetYaw / kDeg, targetPitch / kDeg}, games[2] = {c.yaw / kDeg, c.pitch / kDeg};
    for (int i = 0; i < 2; ++i) {
        const AngleOut o = AngleStep(a.axis[i], a.rows[i], targets[i], games[i], now, i == 0, on, rules);
        out.counts[i] = o.counts;
        out.gap[i] = o.gap;
    }
    for (int i = 0; i < 2; ++i)
        if (a.axis[i].stop != SteerStop::kNone)
            StopSteering(seat, i, a.axis[i].stop);
    if (seat.stopped != SteerStop::kNone) {
        out.counts[0] = out.counts[1] = 0;
        out.stopped = true;
    }
    return out;
}

// ------------------------------------------------------------------ fire ------------------------------------------------------------------

// The fire in the seat (4.7): the left mouse button down while the trigger of a hand that holds a handle is pulled; either hand, both one button; 0.6 to
// press, under 0.4 to let go. A trigger pulled already, before its hand took hold, waits to be let go first (no burst by closing a hand on a pulled
// trigger); the grip and the trigger in the same frame fire. A trigger of a hand on no handle does nothing. Step 1: a hand holds while its grip is
// squeezed. (input.cpp's release guard, StepRelease, goes on behind it as for every press of the button.)
struct Fire {
    bool down = false;
    bool pulled[2] = {};
    bool heldOff[2] = {};
    bool holding[2] = {};
    float last[2] = {};  // each trigger's pull the frame before
};
inline bool FireStep(Fire& f, const float trigger[2], const bool holds[2]) {
    bool any = false;
    for (int i = 0; i < 2; ++i) {
        const float pull = std::isfinite(trigger[i]) ? trigger[i] : 0.0f;
        f.pulled[i] = pull > (f.pulled[i] ? 0.4f : 0.6f);
        if (holds[i] && !f.holding[i] && f.last[i] >= 0.4f && pull >= 0.4f)
            f.heldOff[i] = true;
        if (pull < 0.4f || !holds[i])
            f.heldOff[i] = false;
        f.holding[i] = holds[i];
        f.last[i] = pull;
        any = any || (holds[i] && f.pulled[i] && !f.heldOff[i]);
    }
    f.down = any;
    return any;
}

}  // namespace mountgun
