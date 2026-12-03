#pragma once
// The gunner's own arms in a vehicle's seat, each eye's (docs/research/mounted_gun.md 14 and 16; weapon.txt "seatarms", src/mountseat.h's ArmsMode).
//
// The defect (the second game session of 2026-12-02, Uprising's Humvee, the critic's measure): in the gunner's seat the game draws the gunner's own
// first-person arms (the gloves, the bare forearms, the sleeves) from ONE camera for both eyes, so they have no depth of their own: on the eye pictures
// p5_seat_a_hands_m30_L/_R the right fist and the forearm sit at the same pixels in both eyes (0.0 px, a difference of 0.7-1.2 of 255) while the M2's
// right spade grip they hold is -117.9 px apart and the far street -4.0 px (tools\disparity.ps1): in the headset the hands float far off, off the grips,
// and the world's parts near them cut into them in one eye and not the other (the mount plate across the right upper arm at the nose-up stop). Measured on
// the same pictures, the fists stand halfway between the places each eye should see them at (about 50 px off in each eye, the other way): they are drawn
// from one place, not from either eye. The turret's own first-person parts (the beige cross-bar under the hands, the plates with the octagonal
// holes) are drawn flat with them (0.0 px at the nose-up stop), the M2 itself with each eye's own view (-98.6 px there).
//
// Why: on foot the mod draws the hands itself, placed for each eye (skin.cpp ToArms); in a scripted picture the body lock moves the body's own views to
// each eye's place (skin.cpp LockBody, viewturn.h ShiftPerView). In a gunner's seat neither runs: the free hands sleep (no gun of the soldier's out), and
// the seat's camera is the player's kind, not a scripted one. The game makes the gunner's first-person views (352 bytes of per-view constants, in the arms'
// space: the world less whole metres) from ONE camera of its own, the weapon camera (bf3vr.ini's game_camera; viewturn.h: "both eyes' first-person views
// come from one camera of the game's own"), at the game's camera place, for both eyes' passes. The mod turns that camera to the head where the game writes
// it (camera.cpp's OnException, with gun_flip 1 by the turn it works out from that camera itself, the view turn published at that moment), and the game
// uploads the same camera's view-projection in the world too (80 bytes): what the game draws in the world's space with it is as flat.
//
// The first proof (lane-seat3-1202) took a view for the body's only if its rows were one of the newest view builds' turned rows to 0.01 degrees. That holds
// only while the weapon camera is turned the very way the picture's camera is: the headless checks (the stand-in's head still, the picture taken from the
// game camera's own yaw, the turret at rest). In the owner's 70 seconds in the seat (2026-12-02 17:37:40-17:38:51, his log) it held in 5 of them:
//   - the hands aiming (mouse aim steering the view): the picture is the body's yaw and the head and nothing of the game's camera (camera.cpp's
//     PureRows); the weapon camera keeps what its turn doesn't take out (the Humvee's roll: 0.4 degrees at the climb-in's end): 0 moved a second,
//     232-264 "with another camera's rows" (17:37:41-17:38:27, 17:38:44-17:38:51; the headless run's own toggle of mouse aim did the same with the
//     stand-in's head still, 16:35:29-16:35:39, 288 of 288 a second);
//   - the weapon camera's watch dropped (17:38:28.763-17:38:41.895, "Camera watch: slot 3 dropped"): its views not turned at all, while the picture
//     followed the head from the game camera's own yaw (17:38:33 on): 0 moved; and with the view turn off too (17:38:29-17:38:32) both unturned: matched;
//   - an explosion's shake: the weapon camera's yaw off the game camera's by up to 8 degrees (the headless run, 16:35:59); the climb-in's end: the weapon
//     camera not turned for a frame or more as its watch is armed again.
//
// The proof now (lane-seat4-1202, mounted_gun.md 16): a view is the body's by WHERE it is. Its eye in the arms' space within kNear on every axis of one
// of a fresh view build's places less whole metres (either eye, their middle, the game's own camera: the weapon camera's place moves from the build's
// camera by the turret's swing, up to 68 mm measured, the head's own move, the camera's shake), the whole metres the seat's own (kSure, Passes::origin:
// 0.25 m off a place less whole metres is as much 0.75 m off it the other way, a camera a metre from the gunner's), its forward within kFacing of the
// build's turned forward or of the game's own as it built it (the weapon camera unturned looks along the game's), and its hand the build's (a mirrored
// camera's isn't): another camera's (a light's from above, a reflection's sideways or mirrored) is refused, as is every view in the world (the main views
// teach the passes). A view that fits the first proof exactly (rows alike, its place within kExact) is taken by it, as before. Each body view is then
// made the view of its frame's own build from its pass's eye: its own rows kept when
// they are that build's to 0.01 degrees (the first proof's, as before, bit for bit), else that build's turned rows put on it (the picture's own: the arms'
// vertices are where the game poses them in the world, not riding the camera, as the headless run's gloves on the grips with the head 30 degrees down
// showed), the pass's eye, its projection and the rest as the game made them (PutRows, viewturn::MovePerView). Its frame's build: the one the frame's main
// views named (their rows and eyes are a build's exactly), or the one as many builds behind the newest as the frame before's were (drawing runs about a
// build behind in the headset), or else the one its rows and place found.
// The weapon camera's view-projection in the world (80 bytes, 6 a frame in the seat: from the game's camera place or near another of a build's places,
// never at an eye's place to kExact with a build's rows, which is a main view's) is told the same way, at the game's field of view or the picture's by
// its up row (the game's 55 degrees up, and not so across, in the climb-in's frames: the body lock's "widened here from 55.0 degrees"), and only
// counted: what the game draws with it isn't known (no draw tail in the seat; at 55 degrees in the 105.9-degree picture a part drawn with it would show
// 2.3 times too big, so the cross-bar drawn flat isn't plainly one of them: the review of lane-seat4-1202, its first and fifth findings). skin.cpp
// never moves it (place false); PlaceViewProjection can (PutViewProjectionRows, viewturn::MoveViewProjection) for the day a tail names its draws. Which view
// each pass
// draws: from the frame's own eye pictures (the first eye's picture goes onto the window between the two passes: skin.cpp's NoteEyePicture) and the pass's
// own main views (a view in the world at one eye's place), counted through a whole frame and taken from the frame before (Passes: the second pass opens
// with the first view's own leftover main view). A pass not known, a view at no place of a build, a view looking elsewhere: left exactly as the game made
// it, and counted. "seatarms 2": everything worked out and said, nothing moved (main's picture, for a measure: R6's arms' space origin).
// The view-projections' first one in each seat is dumped (skin.cpp), so their projection is known.
//
// Pure: no game, no Windows. skin.cpp runs it as each 352- and 80-byte upload comes (HandleUpload, after the body lock), tools/mountguntest.cpp the v
// and w checks.

#include <cmath>
#include <cstdint>
#include <cstring>

#include "viewturn.h"

namespace seatbody {

// One view build's cameras as views.cpp made the eyes (skin.cpp's NoteMainCamera, once a build): the main camera's rows (right, up, back: both eyes'
// alike), each view's eye in the world (the first view's, the second's: as views.cpp shifted them each half the eye distance along the head's right), and
// the game's own camera as it built it (views.cpp's gameEye: before the mod's turn, the head's move, a mounted gun's eye and the eye shift), its rows
// too (gameRows, haveGameRows: the weapon camera not yet turned looks along them); serial: the build's own count (0 not known), which the frame's main
// views name.
struct Build {
    bool have = false;
    float rows[9] = {};
    double eye[2][3] = {};
    double game[3] = {};
    float gameRows[9] = {};
    bool haveGameRows = false;
    uint32_t serial = 0;
};

// Which of a build's places a view was made from.
enum class Source : uint8_t { kNone, kView0, kView1, kMiddle, kGame };
inline const char* SourceName(Source s) {
    switch (s) {
    case Source::kNone: return "no place of the build";
    case Source::kView0: return "the first view's eye";
    case Source::kView1: return "the second view's eye";
    case Source::kMiddle: return "the eyes' middle";
    case Source::kGame: return "the game's own camera";
    }
    return "?";
}
constexpr int kSources = 5;

// The exact place (the main views', and the first proof's): within this of a place on every axis (metres), less whole metres in the arms' space. The eyes
// stand 64 mm apart, their middle 32 mm from each: a view is told apart from the others by far more than this; the game works the arms' space out in
// floats a few metres from its origin (a hundredth of a millimetre).
constexpr double kExact = 0.003;
// The place proof's: a body view's eye within this of one of a build's places on every axis (metres), less whole metres. The weapon camera's place moves
// from the build's game camera by the turret's swing on its 1.06 m arm (68 mm measured with the gun pushed up at speed, 2026-12-02 16:35:18; at 200 degrees
// a second some 50 mm a frame), the eyes' places by the head's own move and the camera's shake. Past kSure the whole metres it gives must be the seat's
// own (Passes::origin): rounded alone they can't be told from the next metre's.
constexpr double kNear = 0.30;
// The place proof's sure place: a view within this of a place less whole metres on every axis gives the arms' space's origin itself (the gunner's views
// stand within 70 mm of the game's camera place: 68 mm measured at the turret's fastest). One 0.15-0.30 m off is as near 0.70-0.85 m off the other way (a
// camera a metre from the gunner's, its whole metres a metre out, would be moved a metre off its eye: the review of lane-seat4-1202, its third finding),
// so it is the body's only with the whole metres the seat's views gave last. (A camera 0.85-1.15 m off a place still reads as sure: none is seen in the
// seat, where the gunner's 4 views a frame are the arms' space's only ones; it can never hold the gunner's own back, whose next view gives the origin
// again.)
constexpr double kSure = 0.15;
// The place proof's look: the view's forward within this of the build's turned forward or of the game's own (the cos: 60 degrees). The weapon camera turned
// to the head stays within the vehicle's roll and a shake of the picture's (8 degrees in the biggest explosion measured), and unturned it looks along the
// game's camera; a light's from above, a reflection's sideways or behind don't.
constexpr double kFacing = 0.5;
// Choosing among the fresh builds whose places fit when the frame's build isn't known: the place's miss plus this times the rows' angle off the build's
// (metres a radian: the arms half a metre from the eyes). The turret's swing tells builds apart by the game camera's place, the head's turn by the rows.
constexpr double kAngleCost = 0.5;
// The arms' space: a view whose eye is within this of the origin on every axis (metres; viewturn::kBodyReach, the body lock's).
constexpr double kReach = viewturn::kBodyReach;

inline bool InArms(const double eye[3]) {
    return std::fabs(eye[0]) < kReach && std::fabs(eye[1]) < kReach && std::fabs(eye[2]) < kReach;
}

// The nearest of a build's places to a view's eye, within a limit or not: which, its whole metres (the arms' space's origin it gives) and how far off
// (R6's origin where a view is from no place: the review of lane-seat3-1202, its eighth finding).
struct Nearest {
    Source source = Source::kNone;
    double origin[3] = {};
    double off = 1e30;  // the most an axis is off, less the whole metres (m)
};

// The place of a build a view's eye was made from (eye: in the arms' space when arms, else in the world): the nearest within limit on every axis, less
// whole metres in the arms' space (origin: those whole metres, each axis's own; 0 in the world). residual: the nearest place's most off on an axis (m),
// found or not; nearest: that place, found or not. kNone: none within limit.
inline Source SourceWithin(const double eye[3], const Build& b, bool arms, double limit, double origin[3], double* residual = nullptr,
                           Nearest* nearest = nullptr) {
    double middle[3];
    for (int i = 0; i < 3; ++i)
        middle[i] = 0.5 * (b.eye[0][i] + b.eye[1][i]);
    const double* places[4] = {b.eye[0], b.eye[1], middle, b.game};
    const Source names[4] = {Source::kView0, Source::kView1, Source::kMiddle, Source::kGame};
    Source best = Source::kNone;
    double bestOff = 1e30, bestOrigin[3] = {};
    for (int k = 0; k < 4; ++k) {
        double off = 0.0, o[3] = {};
        bool finite = true;
        for (int i = 0; i < 3; ++i) {
            const double d = places[k][i] - eye[i];
            finite = finite && std::isfinite(d);
            o[i] = arms ? std::round(d) : 0.0;
            off = std::fmax(off, std::fabs(d - o[i]));
        }
        if (finite && off < bestOff) {
            bestOff = off;
            best = names[k];
            std::memcpy(bestOrigin, o, sizeof(bestOrigin));
        }
    }
    if (residual)
        *residual = bestOff;
    if (nearest && best != Source::kNone) {
        nearest->source = best;
        std::memcpy(nearest->origin, bestOrigin, sizeof(bestOrigin));
        nearest->off = bestOff;
    }
    if (!(bestOff < limit))
        return Source::kNone;
    std::memcpy(origin, bestOrigin, sizeof(bestOrigin));
    return best;
}
// The same within kExact: the first proof's place, and a main view's.
inline Source SourceOf(const double eye[3], const Build& b, bool arms, double origin[3], double* residual = nullptr, Nearest* nearest = nullptr) {
    return SourceWithin(eye, b, arms, kExact, origin, residual, nearest);
}

// The angle between two cameras' rows (right, up, back; nine numbers each): the turn from one to the other, radians (from the trace; NaN: pi).
inline double RowsAngle(const float* a, const float* b) {
    double trace = 0.0;
    for (int i = 0; i < 9; ++i)
        trace += static_cast<double>(a[i]) * b[i];
    const double c = 0.5 * (trace - 1.0);
    if (!std::isfinite(c))
        return 3.14159265358979;
    return std::acos(c > 1.0 ? 1.0 : c < -1.0 ? -1.0 : c);
}
// A view's forward within kFacing of the build's turned forward or of the game's own (the back rows' dot: both cameras look the same way along them).
inline bool Facing(const float* rows, const Build& b) {
    const auto dot = [rows](const float* other) {
        return static_cast<double>(rows[6]) * other[6] + static_cast<double>(rows[7]) * other[7] + static_cast<double>(rows[8]) * other[8];
    };
    return dot(b.rows) > kFacing || (b.haveGameRows && dot(b.gameRows) > kFacing);
}

// The passes of a frame: which view's place each pass's main views were drawn from (a view in the world with a build's rows at one eye's place: that pass
// draws that view), counted through the frame, and each pass's word taken from the frame before's whole count. In the game's own order (the second session
// of 2026-12-02, its seat's "Picture order" lines, all 40 of them: "F3N12N16F12N81 ... N68|N1F3n12n16F12n81 ... n68/n") the second pass OPENS with one main
// view at the FIRST view's eye, before its own first-person views: the first view's own passes (its depth of field, damage, blur) drawn over the left eye
// after its picture went onto the window (overlay.cpp), before the second view's scene. Taken as the second pass's word (the first build of seatarms) it
// made that pass "mixed" or "the first view's", and the second pass's arms were never moved (the review of lane-seat3-1202, its first finding). So a pass's
// word is the view most of its main views were at over the whole frame (some 27-32 a pass in the seat), used from the next frame on, never its first nor
// a single one; within a frame (nothing from the frame before) only a clear lead counts, the finished first pass's word deciding the second's otherwise.
// The main views also name the build the frame is drawn with (mainSerial, this frame's newest main view's; mainAge, how many builds behind the newest it
// was then: the next frame's opening body views, before any main view of their own, go by that age).
constexpr uint32_t kMainsToTell = 2;  // a pass's word: at least this many of its main views at one view's eye
struct Passes {
    uint32_t frame = 0xFFFFFFFFu;
    uint32_t mains[2][2] = {};   // this frame's main views: [pass][the view whose eye they were at]
    int lastWord[2] = {-1, -1};  // each pass's word from the frame before's whole count (-1: too few, a tie, or both passes at one view)
    uint32_t mainSerial = 0;     // the build the newest main view carried (0: none known)
    uint32_t mainFrame = 0xFFFFFFFFu;  // ... in this frame
    uint32_t mainAge = 0;        // ... builds behind the newest then
    bool haveAge = false;
    double origin[3] = {};       // the arms' space's origin as the seat's body views gave it last (whole metres: BodyPlace, kSure)
    bool haveOrigin = false;
};
// Two origins (whole metres) the same.
inline bool SameOrigin(const double a[3], const double b[3]) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}
// A pass's word from its main views at each view's eye so far in a frame (mains[0] at the first view's, mains[1] at the second's): the view with at
// least kMainsToTell of them and more than twice the other's (a pass's own first ones may be the other view's leftovers); -2 mixed (at least
// kMainsToTell at each, neither so far ahead); -1 too few to tell.
inline int WordOf(const uint32_t mains[2]) {
    const uint32_t a = mains[0], b = mains[1];
    if (a >= kMainsToTell && a > 2 * b)
        return 0;
    if (b >= kMainsToTell && b > 2 * a)
        return 1;
    return a >= kMainsToTell && b >= kMainsToTell ? -2 : -1;
}
// A pass's word from a whole frame's main views: the view most were at, at least kMainsToTell of them (the second pass's leftover opening outnumbered by
// its own); -1 a tie or too few.
inline int FrameWordOf(const uint32_t mains[2]) {
    const uint32_t a = mains[0], b = mains[1];
    return a >= kMainsToTell && a > b ? 0 : b >= kMainsToTell && b > a ? 1 : -1;
}
// A new frame: each pass's word from the frame just ended (two words that can't both be right, both passes at one view, dropped), this frame's count
// begun. True when a frame before it ended here (not the first call).
inline bool BeginFrame(Passes& p, uint32_t frame) {
    if (p.frame == frame)
        return false;
    const bool ended = p.frame != 0xFFFFFFFFu;
    p.frame = frame;
    int w[2] = {FrameWordOf(p.mains[0]), FrameWordOf(p.mains[1])};
    if (w[0] >= 0 && w[0] == w[1])
        w[0] = w[1] = -1;
    for (int i = 0; i < 2; ++i) {
        p.lastWord[i] = w[i] >= 0 ? w[i] : -1;
        p.mains[i][0] = p.mains[i][1] = 0;
    }
    return ended;
}
inline void NoteMain(Passes& p, int pass, int view) {
    if (pass < 0 || pass > 1 || view < 0 || view > 1)
        return;
    ++p.mains[pass][view];
}
// A main view's build (its serial) against the newest fresh one's: the frame's build, and (unique: no other fresh build as near, which a still head and a
// still turret make of every build) its age for the next frame's opening, which a tie can't tell.
inline void NoteMainBuild(Passes& p, uint32_t serial, uint32_t newest, bool unique = true) {
    if (!serial || !newest || serial > newest)
        return;
    p.mainSerial = serial;
    p.mainFrame = p.frame;
    if (!unique)
        return;
    p.mainAge = newest - serial;
    p.haveAge = true;
}
// The frame's own build among the fresh ones (builds' index, -1 not known): the one this frame's main views named; before any has, the one as many builds
// behind the newest as the last main view's was.
inline int FrameBuild(const Passes& p, const Build* builds, int count) {
    if (count <= 0 || !builds[0].serial)
        return -1;
    uint32_t want = 0;
    if (p.mainFrame == p.frame && p.mainSerial)
        want = p.mainSerial;
    else if (p.haveAge && builds[0].serial > p.mainAge)
        want = builds[0].serial - p.mainAge;
    if (!want)
        return -1;
    for (int b = 0; b < count; ++b)
        if (builds[b].have && builds[b].serial == want)
            return b;
    return -1;
}
// What a pass is known to draw: the frame before's word (its whole count: steady through the second pass's leftover opening), else this frame's count so
// far (-1 neither, -2 mixed in this frame).
inline int KnownView(const Passes& p, int pass) {
    return p.lastWord[pass] >= 0 ? p.lastWord[pass] : WordOf(p.mains[pass]);
}
// The view a pass draws: what it is known to draw; else the other view from the one the other pass is known to draw; else the pass itself (nothing known:
// the game draws the first view first, as the rest of the mod takes it: the first eye's picture is the left eye's). -1: not to be told (a pass's main
// views mixed in a frame with no word from the frame before, either pass's; both passes known to draw one view; no pass).
inline int ViewOf(const Passes& p, int pass) {
    if (pass < 0 || pass > 1)
        return -1;
    const int mine = KnownView(p, pass), other = KnownView(p, 1 - pass);
    if (mine == -2 || other == -2)
        return -1;
    if (mine >= 0)
        return mine == other ? -1 : mine;
    return other >= 0 ? 1 - other : pass;
}

// What became of an upload (skin.cpp counts them).
enum class Verdict : uint8_t {
    kNotView,     // not per-view constants, or a view in the world of another camera (a light's, a reflection's): left as it is
    kMainView,    // a view in the world at one eye's place: that pass's own (noted: which view the pass draws), left as it is
    kWorldLeft,   // a 352-byte view in the world from the eyes' middle or the game's camera, with the build's rows: left as it is (counted: none seen)
    kOtherRows,   // at a place of a build's, but looking elsewhere (another camera's: a light's, a reflection's): left as it is
    kNoPlace,     // in the arms' space but at no place of a fresh build within kNear: left as it is
    kNoPass,      // the body's, its pass's view not known: left as it is
    kAtItsEye,    // the body's, at its pass's own eye already: left as it is
    kWouldMove,   // the body's, not at its pass's eye ("seatarms 2": said, not moved)
    kMoved,       // the body's, moved to its pass's eye
};
constexpr int kVerdicts = 9;
inline const char* VerdictName(Verdict v) {
    switch (v) {
    case Verdict::kNotView: return "not a view of the build";
    case Verdict::kMainView: return "a main view (its pass's eye)";
    case Verdict::kWorldLeft: return "a view in the world from the eyes' middle";
    case Verdict::kOtherRows: return "at a place of the body's but looking elsewhere (another camera's)";
    case Verdict::kNoPlace: return "at no place of a view build";
    case Verdict::kNoPass: return "the body's, its pass not known";
    case Verdict::kAtItsEye: return "the body's, at its eye already";
    case Verdict::kWouldMove: return "the body's, to be moved (seatarms 2)";
    case Verdict::kMoved: return "the body's, moved to its eye";
    }
    return "?";
}

struct Placed {
    Verdict verdict = Verdict::kNotView;
    Source source = Source::kNone;
    int build = -1;           // the build it fits (builds' index), -1 none
    int view = -1;            // the view its pass draws, -1 not known
    bool byPlace = false;     // the body's by the place proof (its rows not one of the builds' to 0.01 degrees, or its place not within kExact)
    bool rowsSet = false;     // the body's, its rows not its build's to 0.01 degrees: the build's turned rows put on it (the picture's own)
    double eye[3] = {};       // its eye as made (the arms' space, or the world)
    double origin[3] = {};    // the arms' space's origin found (whole metres; 0 in the world)
    double moved[3] = {};     // the move to its eye (m, the world's axes), done or (seatarms 2) not
    double residual = 0.0;    // its eye's nearest place of a build, off whole metres (m)
    double placeOff = 0.0;    // the body's: its eye off the place it was told by, less whole metres (m)
    double rowsAngle = 0.0;   // the body's: its rows off its build's turned rows (radians), the turn put on it when rowsSet
    Nearest nearest;          // that nearest place, its whole metres and how far off, found or not (a view from no place: R6's origin all the same)
    // An 80-byte view-projection's (PlaceViewProjection): its scales across and up (1/tan of half its field of view each way: ScaleOf), in the arms' space
    // (none such seen: counted), at a place of the body's and facing as it does but at neither the game's field of view nor the picture's (FovFits).
    double scaleAcross = 0.0, scaleUp = 0.0;
    bool inArms = false;
    bool otherFov = false;
};

// The body's place: a fresh build (builds: the newest first, count of them) and its place a view at eye with rows was made from. First the exact proof
// (lane-seat3-1202's, bit for bit): the newest build whose rows are alike (viewturn::RowsAlike) with the eye within kExact of one of its places. Else the
// place proof: among the builds with one of their places within kNear (in the arms' space past kSure only with the whole metres the seat's views gave
// last: passes.origin), the view facing as they do (Facing) and of their hand (viewturn::Hand9), the nearest by place and turn (the place's miss plus
// kAngleCost times the rows' angle; the newest on a tie). Either way its build then the frame's own (FrameBuild) where that is known and fresh.
// out: build, source, origin, byPlace, placeOff, rowsSet and rowsAngle (off the build taken), residual, nearest. Returns false with out.verdict kNoPlace
// (no build's place within kNear with whole metres to trust) or kOtherRows (a place fits, the look or the hand doesn't).
inline bool BodyPlace(const viewturn::BodyView& v, const Build* builds, int count, bool arms, const Passes& passes, Placed& out) {
    out.residual = 1e30;
    for (int b = 0; b < count; ++b) {
        if (!builds[b].have || !viewturn::RowsAlike(v.rows, builds[b].rows))
            continue;
        double origin[3] = {}, residual = 0.0;
        Nearest closest;  // (not "near": windows.h's old word, empty)
        const Source s = SourceOf(v.eye, builds[b], arms, origin, &residual, &closest);
        out.residual = std::fmin(out.residual, residual);
        if (closest.off < out.nearest.off)
            out.nearest = closest;
        if (s == Source::kNone)
            continue;
        out.source = s;
        out.build = b;
        out.byPlace = false;
        out.placeOff = residual;
        std::memcpy(out.origin, origin, sizeof(out.origin));
        break;
    }
    if (out.build < 0) {
        bool placeFits = false;
        double bestCost = 1e30;
        for (int b = 0; b < count; ++b) {
            if (!builds[b].have)
                continue;
            double origin[3] = {}, residual = 0.0;
            Nearest closest;
            const Source s = SourceWithin(v.eye, builds[b], arms, kNear, origin, &residual, &closest);
            out.residual = std::fmin(out.residual, residual);
            if (closest.off < out.nearest.off)
                out.nearest = closest;
            if (s == Source::kNone)
                continue;
            if (arms && !(residual < kSure) && !(passes.haveOrigin && SameOrigin(origin, passes.origin)))
                continue;  // (its whole metres may be the next metre's: a camera 0.70-0.85 m off the place, not the gunner's)
            placeFits = true;
            if (!Facing(v.rows, builds[b]) || viewturn::Hand9(v.rows) != viewturn::Hand9(builds[b].rows))
                continue;
            const double cost = residual + kAngleCost * RowsAngle(v.rows, builds[b].rows);
            if (!(cost < bestCost))
                continue;
            bestCost = cost;
            out.source = s;
            out.build = b;
            out.byPlace = true;
            out.placeOff = residual;
            std::memcpy(out.origin, origin, sizeof(out.origin));
        }
        if (out.build < 0) {
            out.verdict = placeFits ? Verdict::kOtherRows : Verdict::kNoPlace;
            return false;
        }
    }
    // The build it is made the view of: its frame's own where the frame's main views have told it (a view's rows may match another fresh build's by
    // chance, a camera's shake against a head's turn), else the one found. Its own rows kept when they are that build's to 0.01 degrees (the first
    // proof's views, as before), else that build's turned rows put on it (rowsSet). The origin, whole metres, is the view's own whichever build's place
    // gave it: every fresh build's places are within a few centimetres of each other.
    const int frameBuild = FrameBuild(passes, builds, count);
    if (frameBuild >= 0)
        out.build = frameBuild;
    out.rowsSet = !viewturn::RowsAlike(v.rows, builds[out.build].rows);
    out.rowsAngle = RowsAngle(v.rows, builds[out.build].rows);
    return true;
}

// The move of a body view at eye (the arms' space when arms, else the world) to the eye of the view its pass draws, in a build (out.build, out.origin):
// out.view, out.moved; the verdict kNoPass (not known), kAtItsEye (there already, with its own rows: nothing to do), or the move to make (move, in floats:
// true). place false: kWouldMove.
inline bool PassMove(const double eye[3], const Build* builds, int pass, const Passes& passes, bool place, Placed& out, float move[3]) {
    out.view = ViewOf(passes, pass);
    if (out.view < 0) {
        out.verdict = Verdict::kNoPass;
        return false;
    }
    const Build& b = builds[out.build];
    double most = 0.0;
    for (int i = 0; i < 3; ++i) {
        out.moved[i] = (b.eye[out.view][i] - out.origin[i]) - eye[i];
        move[i] = static_cast<float>(out.moved[i]);
        most = std::fmax(most, std::fabs(out.moved[i]));
    }
    if (most < 1e-5 && !out.rowsSet) {
        out.verdict = Verdict::kAtItsEye;
        return false;
    }
    if (!place) {
        out.verdict = Verdict::kWouldMove;
        return false;
    }
    out.verdict = Verdict::kMoved;
    return true;
}

// A body view read so (viewturn::ReadPerView) given a camera's rows (right, up, back) about its own eye: the view's rows (its back row times its zSign),
// its translation made again from the eye, the view-projection again from the projection, the one for points less the eye again from the projection and
// the view's turn; the projection, the eye at +320 and the rest left as they are. v.rows becomes rows.
inline void PutRows(float* f, viewturn::BodyView& v, const float rows[9]) {
    float* view = f + viewturn::kViewAt;
    const float* p = f + viewturn::kProjectionAt;
    for (int r = 0; r < 3; ++r) {
        const float s = r == 2 ? v.zSign : 1.0f;
        for (int i = 0; i < 3; ++i)
            view[4 * r + i] = s * rows[3 * r + i];
        view[4 * r + 3] = static_cast<float>(-(view[4 * r] * v.eye[0] + view[4 * r + 1] * v.eye[1] + view[4 * r + 2] * v.eye[2]));
    }
    viewturn::Mul4(p, view, f + viewturn::kViewProjectionAt);
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 3; ++c)
            f[viewturn::kFromEyeAt + 4 * r + c] = p[4 * r] * view[c] + p[4 * r + 1] * view[4 + c] + p[4 * r + 2] * view[8 + c];
    std::memcpy(v.rows, rows, sizeof(v.rows));
}
// A view-projection alone read so (viewturn::ReadViewProjection) given a camera's rows about its own eye: the turn from its rows to them, as its own frame
// has it, put on it (viewturn::TurnViewProjection; in double). v.rows becomes rows.
inline void PutViewProjectionRows(float* vp, viewturn::BodyView& v, const float rows[9]) {
    float turn[9];
    for (int r = 0; r < 3; ++r)
        for (int k = 0; k < 3; ++k)
            turn[3 * r + k] = rows[3 * r] * v.rows[3 * k] + rows[3 * r + 1] * v.rows[3 * k + 1] + rows[3 * r + 2] * v.rows[3 * k + 2];
    viewturn::TurnViewProjection(vp, v, turn);
    std::memcpy(v.rows, rows, sizeof(v.rows));
}

// A 352-byte upload (f, as uploaded) in a vehicle's seat the player controls, in an ordinary picture (never a scripted one: the body lock's): read as
// per-view constants (viewturn::ReadPerView); a view in the world at an eye's place notes its pass and its build (passes); the body's own view (the arms'
// space, at a place of a fresh build: BodyPlace) moved to the eye of the view its pass draws (viewturn::MovePerView: its eye, the eye at +320, its
// translation and its view-projection), told by its place alone given its frame's build's turned rows first (PutRows), when place; else said. builds: the
// newest first (count of them). pass: the frame's eye pictures so far (0 before the first eye's picture went onto the window, 1 after it; -1 not known).
// Each body view's whole metres are kept as the seat's (passes.origin: BodyPlace's kSure).
inline Placed PlacePerView(float* f, const Build* builds, int count, int pass, Passes& passes, bool place) {
    Placed out;
    viewturn::BodyView v;
    if (viewturn::ReadPerView(f, v) != viewturn::kPerViewOk)
        return out;
    std::memcpy(out.eye, v.eye, sizeof(out.eye));
    if (!InArms(v.eye)) {
        // In the world: the main views (a build's own camera, exactly), which teach the passes and name the frame's build; another view of the build's rows
        // from its middle or the game's camera counted, left (none seen in the seat); anything else not the build's. Never moved. A main view carries its
        // own build's rows bit for bit and stands at its eye, and a slow head leaves the next build's rows within kRowsAlike (0.01 degrees a frame is 0.6
        // degrees a second), a still turret its eyes within kExact: the build nearest by both names it (the newest of equals), not the newest alike.
        out.residual = 1e30;
        double bestOff = 1e30, nextOff = 1e30;
        for (int b = 0; b < count; ++b) {
            if (!builds[b].have || !viewturn::RowsAlike(v.rows, builds[b].rows))
                continue;
            double origin[3] = {}, residual = 0.0;
            const Source s = SourceOf(v.eye, builds[b], false, origin, &residual);
            out.residual = std::fmin(out.residual, residual);
            if (s == Source::kNone)
                continue;
            double rowsOff = 0.0;
            for (int i = 0; i < 9; ++i)
                rowsOff = std::fmax(rowsOff, std::fabs(static_cast<double>(v.rows[i]) - builds[b].rows[i]));
            const double off = residual + kAngleCost * rowsOff;
            if (!(off < bestOff)) {
                nextOff = std::fmin(nextOff, off);
                continue;
            }
            nextOff = bestOff;
            bestOff = off;
            out.source = s;
            out.build = b;
        }
        if (out.source == Source::kView0 || out.source == Source::kView1) {
            NoteMain(passes, pass, out.source == Source::kView0 ? 0 : 1);
            NoteMainBuild(passes, builds[out.build].serial, builds[0].serial, nextOff - bestOff > 5e-5);
            out.verdict = Verdict::kMainView;
        } else {
            out.verdict = out.source == Source::kNone ? Verdict::kNotView : Verdict::kWorldLeft;
        }
        return out;
    }
    if (!BodyPlace(v, builds, count, true, passes, out))
        return out;
    std::memcpy(passes.origin, out.origin, sizeof(passes.origin));
    passes.haveOrigin = true;
    float move[3];
    if (!PassMove(v.eye, builds, pass, passes, place, out, move))
        return out;
    if (out.rowsSet)
        PutRows(f, v, builds[out.build].rows);
    viewturn::MovePerView(f, v, move);
    return out;
}

// ---- The soldier's own body folded onto each eye (weapon.txt "seatfold 1", OFF by default; docs/research/mounted_gun.md 19) ----
// The moving-head check of 2026-12-02 (build\handover\MOVINGHEAD_2026-12-02.md, pass C, screenshots\mh1202\C_down1_00 and _01) saw, at the M2's
// nose-down stop with the head turned 40 degrees right and 15 down, a camo sleeve stretched into a long spike in both eyes, its point some 6-7 cm
// before the eyes (its tip 841 px apart between them: the game's 6 cm near plane, where the stretched triangles are cut) and thin black slivers beside
// it (depth with no colour: the depth pass's copy of the same mesh cut otherwise). Not a view of the mod's: that second all 288 gunner views were placed
// (0 at no place, 0 pass not known), the 80-byte view-projections are never moved, the sleeve's camo runs on into the spike. It is the game's own
// first-person soldier mesh: its chest-and-sleeves draw (8529 from 0, palette entry 0 the chest, 1-6 the left sleeve, 8-13 the right: skin.cpp's
// kArmDraws), its body's depth (21189 from 28806) and its legs (4506 from 8529). The game keeps its chest out of its own camera's sight (on foot the draw
// scan has the camera 0.58 m off the chest bone's bind place, at neck height, looking along the bone's down: the chest turned away into the camera's
// plane), so the triangles that join the sleeves' tops to the chest are stretched where only that camera never sees them. Each eye's place is that
// camera's no more: in the seat 21-23 cm off it at the worst (the turret's camera rides 0.42 m above its rest at the nose-down stop, the head turned and
// swung on the neck), and from there the joins show, cut at the near plane. On foot the mod never shows them (its own arms fold every body bone onto a
// line: DrawArms' 'c'); in a scripted scene the eyes stand 32 mm off the game's camera and the joins stay too thin to see.
// The fold: each of those draws drawn with its body's bones ('c' in its roles) folded onto the eye of the view it's drawn from (the gunner views'
// place for this pass, in the arms' space, where the palette is too), each bone's matrix nothing but that point: every vertex wholly on them lies at
// the eye and every triangle with one at the eye has no area from it, the game's own way of keeping the chest unseen, from each eye's own place. A vertex
// partly on them lies on the ray from the eye through where its sleeve bones alone put it: drawn where the sleeve puts it (nearer). The sleeves, the
// gloves, the forearms and every other entry as the game poses them.
// FoldBody: the palette (entries bones of 12 floats) with each 'c' entry of roles folded onto eye. Returns how many.
inline int FoldBody(float* palette, int entries, const char* roles, const double eye[3]) {
    int folded = 0;
    for (int k = 0; k < entries && roles && roles[k]; ++k) {
        if (roles[k] != 'c')
            continue;
        float* bone = palette + 12 * k;
        std::memset(bone, 0, 12 * sizeof(float));
        bone[3] = static_cast<float>(eye[0]), bone[7] = static_cast<float>(eye[1]), bone[11] = static_cast<float>(eye[2]);
        ++folded;
    }
    return folded;
}

// Which eye a body draw is folded onto (skin.cpp: SeatBody notes every per-view upload's verdict here, SeatFoldDraw asks for its own pass's eye): the eye
// of that pass's LAST gunner view this frame, and only while that view was placed (moved to its pass's eye, or there already), since the body's draws
// after a view are drawn from it. A gunner view in the arms' space left as the game made it (at no place of a fresh build, looking elsewhere, its pass
// not known, said only by "seatarms 2") takes its pass's eye away, both passes' when its pass isn't known: the draws after it are drawn from where the
// game put it, and folded onto an eye elsewhere their joins would gain the very area the fold takes away (the review of lane-next-1202, its first and
// fifth findings: pass 0 placed, pass 1's first view left at no place at a stop, pass 1's chest and legs folded onto the left eye up to 0.2 m off the
// camera they're drawn from: the spike again, and counted as folded). Views in the world (main views, a light's, a reflection's) change nothing; each
// eye holds for its own frame alone. So a draw is folded onto the eye of the view it is drawn from, or not at all (drawn as the game draws it, counted).
// tools/mountguntest.cpp b4 (a moving head with views left at no place, looking elsewhere and with no pass) and b5 (the spike a wrong eye brings back).
struct FoldEyes {
    bool have[2] = {};
    uint32_t frame[2] = {};
    double eye[2][3] = {};
};
// A verdict PlacePerView gives a view in the arms' space: one of the gunner's own first-person views, placed or left.
inline bool ArmsVerdict(Verdict v) {
    return v == Verdict::kOtherRows || v == Verdict::kNoPlace || v == Verdict::kNoPass || v == Verdict::kAtItsEye || v == Verdict::kWouldMove ||
           v == Verdict::kMoved;
}
// A per-view upload as PlacePerView judged it (with pass, in frame): a gunner view placed keeps its eye for its pass (where the move put it; at its eye
// already, where it is), a gunner view left takes its pass's away (both with its pass not known); anything else changes nothing.
inline void NoteFoldView(FoldEyes& f, const Placed& p, int pass, uint32_t frame) {
    if (!ArmsVerdict(p.verdict))
        return;
    const bool known = pass == 0 || pass == 1;
    if (known && (p.verdict == Verdict::kMoved || p.verdict == Verdict::kAtItsEye)) {
        const bool moved = p.verdict == Verdict::kMoved;
        for (int i = 0; i < 3; ++i)
            f.eye[pass][i] = p.eye[i] + (moved ? p.moved[i] : 0.0);
        f.frame[pass] = frame;
        f.have[pass] = true;
        return;
    }
    if (known)
        f.have[pass] = false;
    else
        f.have[0] = f.have[1] = false;
}
// The eye a body draw of pass in frame is folded onto. False (drawn as the game draws it): the pass not known, no gunner view of it placed this frame, or
// its last one left as the game made it.
inline bool FoldEyeOf(const FoldEyes& f, int pass, uint32_t frame, double eye[3]) {
    if ((pass != 0 && pass != 1) || !f.have[pass] || f.frame[pass] != frame)
        return false;
    for (int i = 0; i < 3; ++i)
        eye[i] = f.eye[pass][i];
    return true;
}
// The pass a view or a draw falls in, from the eyes' pictures gone onto the window (skin.cpp's NoteEyePicture: each ends its eye's pass): told only while
// the frame before counted both and this one fewer than both so far; -1 otherwise. SeatBody's views and SeatFoldDraw's draws both by it.
inline int PassOfPictures(int pictures, int lastPictures) { return lastPictures == 2 && pictures >= 0 && pictures < 2 ? pictures : -1; }

// A view-projection's scale along one of its rows (row 0: across, 1: up; 1/tan of half its field of view that way): that row less its part along the forward
// (its w row: an off-centre picture's offset), as long as it is.
inline double ScaleOf(const float* vp, int row) {
    const double w[3] = {vp[12], vp[13], vp[14]};
    const double wl = std::sqrt(w[0] * w[0] + w[1] * w[1] + w[2] * w[2]);
    if (!(wl > 0.5) || row < 0 || row > 1)
        return 0.0;
    const float* r = vp + 4 * row;
    const double along = (r[0] * w[0] + r[1] * w[1] + r[2] * w[2]) / wl;
    double l = 0.0;
    for (int i = 0; i < 3; ++i) {
        const double x = r[i] - along * w[i] / wl;
        l += x * x;
    }
    return std::sqrt(l);
}
// A field of view the weapon camera's view-projection may have: its scale UP within 2% of one of scales (the game's own and the picture's: the FOV fix's
// two), as the body lock reads one (viewturn::BodyFovOf: the up row; across it carries the picture's shape too). The seat's are the game's 55 degrees up
// with the 2:1 window's shape across, it seems (the climb-in's frames, the same 6 a frame: "widened here from 55.0 degrees", never "at the game's for the
// FOV fix", which wants both rows at 55; the FOV fix rescaled nothing in the seat). A reflection's cube face at the gunner's place, 90 degrees each way, is
// no gunner's. With the FOV fix off (scaleCount 0, or no scale above 0) nothing is told by it: false.
inline bool FovFits(const float* vp, const float* scales, int scaleCount) {
    const double scale = ScaleOf(vp, 1);
    for (int k = 0; k < scaleCount; ++k)
        if (scales[k] > 0.0f && std::fabs(scale - scales[k]) < 0.02 * scales[k])
            return true;
    return false;
}

// An 80-byte upload's view-projection (vp, in the world) in the same seat: at an eye's place to kExact with a build's rows, a main view (kMainView, never
// moved, telling nothing: the 352-byte main views alone tell the passes, as before); the weapon camera's own in the world (at the game's camera place, the
// eyes' middle, or near one of a fresh build's places within kNear, facing as the build does: BodyPlace in the world; then at the game's or the picture's
// field of view: FovFits, else otherFov) told as the body's views are, and made its frame's build's view from its pass's eye (PutViewProjectionRows when
// its rows aren't the build's, viewturn::MoveViewProjection) only when place: skin.cpp never asks it (said, kWouldMove: what the game draws with it isn't
// known). Anything else (a light's, a shadow's, a reflection's face, far from every place): kNotView (or kOtherRows at a place, looking elsewhere), left;
// one in the arms' space (inArms) left too. Its scales across and up said whatever it is (scaleAcross, scaleUp).
inline Placed PlaceViewProjection(float* vp, const Build* builds, int count, int pass, const Passes& passes, bool place, const float* scales = nullptr,
                                  int scaleCount = 0) {
    Placed out;
    viewturn::BodyView v;
    if (!viewturn::ReadViewProjection(vp, v))
        return out;
    std::memcpy(out.eye, v.eye, sizeof(out.eye));
    out.scaleAcross = ScaleOf(vp, 0);
    out.scaleUp = ScaleOf(vp, 1);
    if (InArms(v.eye)) {
        out.inArms = true;  // (a view-projection in the arms' space: not one of these; counted)
        return out;
    }
    for (int b = 0; b < count; ++b) {
        if (!builds[b].have || !viewturn::RowsAlike(v.rows, builds[b].rows))
            continue;
        double origin[3] = {};
        const Source s = SourceOf(v.eye, builds[b], false, origin);
        if (s != Source::kView0 && s != Source::kView1)
            continue;
        out.source = s;
        out.build = b;
        out.verdict = Verdict::kMainView;
        return out;
    }
    if (!BodyPlace(v, builds, count, false, passes, out)) {
        if (out.verdict == Verdict::kNoPlace)
            out.verdict = Verdict::kNotView;  // (far from every place: the world's own, a light's; not the seat's)
        return out;
    }
    if (!FovFits(vp, scales, scaleCount)) {
        out.otherFov = true;  // (at a place of the body's, looking its way, at another field of view: another camera's, or the FOV fix off)
        out.verdict = Verdict::kNotView;
        return out;
    }
    float move[3];
    if (!PassMove(v.eye, builds, pass, passes, place, out, move))
        return out;
    if (out.rowsSet)
        PutViewProjectionRows(vp, v, builds[out.build].rows);
    viewturn::MoveViewProjection(vp, move);
    return out;
}

}  // namespace seatbody
