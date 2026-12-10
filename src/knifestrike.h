#pragma once
// The knife's real-time swings (the owner, 2026-12-02 ~17:35, the knife in his right hand in the headset): "I want real-time swings ... maneuver a
// swing and it'll create a knife attack ... I want my knife to be in my hand no matter what". The attack comes from the controller's own swing: each
// frame of a fast move the knife's blade, as drawn in the hand (the guard to the tip, kniferows.h's mesh, at its rest in the hand: knifehand.h's Steady),
// is cast through the game's own world (ground.h's Sweep: the game's ray cast on its own thread, its detail meshes and its characters), along the blade
// and along the tip's path since the frame before. When it meets a soldier at a real swing's speed (knifeswing.h's: 2.0 m/s, weapon.txt "knifeswing 2
// 2.4" sets it), the game's own knife attack is pressed (its Fire, tapped as knifeprompt.h taps it) and the game aims at the point the blade met until
// its hit lands (Knife.txt: an instant hit 0.3 s after the press, its sphere's damage, 100, within 1.8 m of the camera): the damage, the soldier's own
// hit reaction, the blood, the sound and the takedown where the game offers one are the game's, from its own code. One hit a swing.
//
// Why this path and not the game's damage called by hand: pressing the game's own attack goes through everything the game checks (who may be hurt,
// friendly or not, how much, its hit reaction, its takedown's conditions, its sound and blood, its network of server and client), with nothing of the
// game's called from the mod's threads and nothing read from memory the game mapped for writing (AMD); the cast is the one the mod already runs for the
// ground (ground.cpp: the game's own cast, its code checked byte for byte first, on the game's own thread). What it costs: the game's own 0.3 s from the
// press to its hit (its SpawnDelay), and the game's own pace (175 a minute: one attack each 0.343 s).
//
// What a cast meets (ground::What of its physics entity): a soldier's character (the game's CharacterPhysicsEntity, its capsule) other than the player's
// own (input's pose read: ClientSoldierEntity +0x164) is a soldier; the player's own is passed by; a dead body (a ragdoll), water and trigger volumes
// are left out by the cast's flags. The world (the terrain, a static or a moving mesh, a breakable, a group of meshes): the owner's "swing on a wall
// ... on concrete, it makes a noise or it creates like a spark": weapon.txt "knifestrike 1" presses the attack there too, aimed at that point, and the
// game's own knife hit lands on it with the game's own impact effect and sound for that material, found in its files (each level's material grid,
// Levels/<level>/MaterialGrid_Win32/Grid: the knife's projectile, physics material 33 (Weapons/Knife/Knife's MaterialPair), against concrete
// FX/Impacts/Concrete/FX_Impact_Concrete_01_S and Sound/maoism/Melee_impacts/Melee_Impact_Hard, metal FX/Impacts/Metal/FX_Impact_Metal_01_S (its
// sparks) and Melee_Impact_Metal, wood FX_Impact_Wood_01_S and Melee_Impact_Wood, glass, gravel, sand, grass, cloth, tarmac, foliage their own, a
// soldier's body FX_Impact_Soldier_Body_S and Melee_Impact_Body: docs/research/knife.md section 7), and its decal; "knifestrike soldiers" soldiers
// alone. Off by default ("knifestrike 0"): nothing of this runs, the trigger and the prompts as ever, until a session films a swing into a guard
// and into a wall.
//
// Never: with the knife not drawn in a hand (knifehand's gate), its controller unseen or its speed not given, the blade's place unknown (no picture's
// view, no world origin), a scripted moment, a fight, a quick-time key awaited, a seat, the soldier not on foot (the caller's barred); a contact
// past the knife's own reach (kReach from the game's own eye, where its hit starts: never the head's 6DoF lean), beyond the aim's limit (the game's
// look is kept within max_aim_offset of where the head faces: its hit couldn't be turned there), on a soldier's body while the player's own isn't
// known (it may be his own), from a cast asked under a swing's speed, a second in one swing (the speed-only swing's tap at a prompt included: Spend),
// within the knife's pace of the last. The tap itself goes through knifeprompt.h's swing (its own bars: a gun up, the trigger's own press, a tap under
// way, bf3 not in front, ...); the takedown is watched for from the tap's press (Pressed), never from a strike nothing pressed (Unpressed).
// Pure, header only: tools/knifestriketest.cpp runs it as hands.cpp does.

#include <cmath>
#include <cstdint>
#include <cstring>

#include "ground.h"

namespace knifestrike {

// weapon.txt "knifestrike": 0 off (the default); 1 soldiers and the world; "knifestrike soldiers" soldiers alone (the world never struck).
enum Mode : int { kModeOff = 0, kModeAll = 1, kModeSoldiers = 2 };

// weapon.txt "knifestrike test" (a session with nobody in the headset, the stand-in on): as "knifestrike 1", with the stand-in's still hand taken as
// swinging kTestSwingMs every kTestEveryMs at kTestSpeed (it can't swing): its blade cast where it is, so a soldier walked up to with the knife held
// into him is struck (the cast, the contact, the tap, the aim, the takedown's watch), never a real swing's measure. Never with a player's own hands.
// A still blade has no tip's path, and a cast that starts inside a body meets nothing of it (the game's casts): so the test also casts from the game's
// eye to the blade's tip (In::test, Ask::fromEye; the eye is inside the player's own body, which a cast from inside never meets): a guard the blade is
// in is met by that cast whether or not the blade's guard is in him, and the tally says how many each kind met (a session that sees neither meet a
// guard in front of the knife knows the soldiers' capsules aren't in the client's cast).
constexpr uint64_t kTestEveryMs = 1500, kTestSwingMs = 60;
constexpr float kTestSpeed = 3.0f;
// The stand-in's speed now (0.2 m/s quiet, kTestSpeed through each test swing).
inline float TestSpeed(uint64_t nowMs) {
    return nowMs % kTestEveryMs < kTestSwingMs ? kTestSpeed : 0.2f;
}

// The game's cast's flags (ground.cpp): 0x01 the detail meshes (what bullets and decals land on), 0x04 not water, 0x10 not bodies (ragdolls), 0x80 not
// trigger volumes; characters NOT left out (0x20 clear, as the game's own dropped weapons cast, 0x14).
constexpr uint32_t kFlags = 0x95;
constexpr float kCastShare = 0.75f;      // the blade cast from this share of a swing's speed (1.5 m/s at 2.0): a contact is weighed by its own speed
constexpr float kRearmShare = 0.5f;      // a swing over once the hand is under this share of a swing's speed ...
constexpr uint64_t kQuietMs = 100;       // ... this long (knifeswing.h's kRearmShare, kQuietMs)
constexpr uint64_t kPaceMs = 350;        // the knife's own pace: 175 a minute (Knife.txt RateOfFire), 0.343 s
constexpr uint64_t kAimMs = 450;         // the game aims at what was struck this long: its hit 0.3 s after the press (SpawnDelay) and a frame or two
constexpr uint64_t kBackMostMs = 400;    // a cast not back by then is lost (ground.cpp kStaleMs)
constexpr uint64_t kGapMostMs = 100;     // no frame for longer (a hitch, bf3 out of front): the tip's path starts afresh
// The tip's step between two frames past what the controller's own speeds allow in that time (JumpLimit: its linear speed and its turn at the tip,
// kTipArm, twice over, and kJumpSlack) is the tracking's jump: no path cast across it. Never under kJump (15 cm), never over kJumpMost (a chord that long
// cuts across the arc the blade swept).
constexpr float kJump = 0.15f;           // m
constexpr float kJumpMost = 0.5f;        // m
constexpr float kTipArm = 0.25f;         // m: the tip's distance from the controller's grip (the hand's 5 cm and the blade's 20)
constexpr float kMacheteTipArm = 0.33f;  // m: ... Dima's machete's (its tip 32.9 cm from the palm's middle on it: kniferows.h kMacheteTip, kMacheteHold; the knife's 25.3)
constexpr float kJumpSlack = 0.05f;      // m
constexpr float kLeast = 0.01f;          // m: a tip's step under this is no path to cast
constexpr float kBeyond = 0.02f;         // m: the blade's cast reaches this past its tip
constexpr float kReach = 1.7f;           // m: a contact farther than this from the game's eye is past its knife (its hit reaches 1.8 m from the camera)
constexpr float kAimMargin = 3.0f;       // degrees: the aim's limit less this (the head the hands were placed with and the limit's are a frame apart)
constexpr int kPending = 16;             // casts waiting for their answer at most (2 a frame, back in 1-3 frames)
// The world met at a swing's speed strikes too ("knifestrike 1"; "knifestrike soldiers" soldiers alone): the owner's walls and sparks.
constexpr bool kWorldStrikes = true;
// The sneak takedown (the owner: "a sneak attack from behind ... just swinging on an enemy, and then it does the execution animation"): the game's own
// melee decides it when its knife attack is pressed at a soldier (Weapons/Knife/Knife's MeleeWeaponData: UseCannedAnimation True), by its own
// conditions (Characters/Shared/AnimationConfig/MeleeCommonSettings, the campaign soldier's MeleeEntityData's CommonData; their places in the game's own
// type info, MeleeEntityCommonData: MeleeAttackDistance +0x4C 2.7 m, MaxAttackHeightDifference +0x50 1.2 m, InvalidMeleeAttackZone +0x48 150 degrees,
// KillDelay +0x40 1.0 s, KillDamage +0x54 100): within 2.7 m of him, 1.2 m of height, outside the 150 degrees the game keeps from a takedown (his
// front). The strike aims the game at the point of him the blade met, so its own check is made on him. Its scene (the game's camera or its turn) is
// the game's own, with the game's own arms (the owner's rule for scenes: knifehand.h's and emptyhands.h's gates give the arms back to the game in a
// scripted moment); a scene beginning within kTakedownWatchMs of the press of a strike on a soldier (Pressed: input.cpp's tap began) is said as the
// takedown, none as the slash alone; a strike whose tap pressed nothing, or was never taken up, watches nothing (Unpressed).
constexpr float kTakedownReach = 2.7f, kTakedownHeight = 1.2f, kTakedownInvalidZone = 150.0f;
constexpr uint64_t kTakedownWatchMs = 1500;
// The blade on the knife's own mesh (kniferows.h kKnife: the cross guard -0.0503 to -0.0449 along y, its tip at -0.2449).
inline constexpr float kGuard[3] = {0.0f, -0.0476f, 0.0f};
inline constexpr float kTip[3] = {0.0f, -0.2449f, 0.0f};

enum class Kind : uint8_t { kNothing, kSoldier, kSelf, kWorld, kOther };
inline const char* KindWord(Kind k) {
    switch (k) {
    case Kind::kSoldier: return "a soldier";
    case Kind::kSelf: return "your own body";
    case Kind::kWorld: return "the world";
    case Kind::kOther: return "something else (water, a trigger volume, a body, a kind not known)";
    default: return "nothing";
    }
}
// What a cast's hit is: its entity's kind (ground::What) and whether it's the player's own character (self 0, not known: a character is said a soldier
// here, and Step presses nothing for it: Why::kSelfUnknown).
inline Kind KindOf(bool hit, int what, uint32_t entity, uint32_t self) {
    if (!hit)
        return Kind::kNothing;
    switch (what) {
    case ground::kCharacter: return self && entity == self ? Kind::kSelf : Kind::kSoldier;
    case ground::kTerrain:
    case ground::kStatic:
    case ground::kGroup:
    case ground::kMoving:
    case ground::kBreakable: return Kind::kWorld;
    default: return Kind::kOther;
    }
}

// Why a contact pressed nothing (the log).
enum class Why : uint8_t {
    kNone,
    kSlow,      // its cast asked under a swing's speed
    kStruck,    // its swing pressed already: a strike, or the speed-only swing's tap at a prompt (one press a swing)
    kLate,      // its swing is over (the hand quiet since, a new one armed): an answer come late
    kPace,      // within the knife's pace of the last strike
    kFar,       // past the knife's reach from the game's eye
    kWorldOff,  // the world, with "knifestrike soldiers"
    kSelf,      // the player's own body
    kOther,     // water, a trigger, a body, a kind not known
    kSelfUnknown,  // a soldier's body while the player's own isn't known (the pose read missed): it may be his own
    kAimLimit,  // beyond the aim's limit from where the head faces (Back::beyond): the game's hit can't be turned there
};
inline const char* WhyWord(Why w) {
    switch (w) {
    case Why::kSlow: return "slower than a swing when it met it";
    case Why::kStruck: return "that swing pressed already (one press a swing)";
    case Why::kLate: return "its swing was over when it came back";
    case Why::kPace: return "within the knife's own pace (0.35 s) of the last strike";
    case Why::kFar: return "past the knife's reach (1.7 m from the game's eye, where its hit starts)";
    case Why::kWorldOff: return "the world, and weapon.txt \"knifestrike soldiers\" strikes soldiers alone";
    case Why::kSelf: return "your own body";
    case Why::kOther: return "not a soldier nor the world";
    case Why::kSelfUnknown: return "a soldier's body while your own isn't known (the soldier's pose not read): it may be yours";
    case Why::kAimLimit:
        return "beyond the aim's limit from where your head faces (bf3vr.ini max_aim_offset, 30 degrees unless set; or the aim not the controller's): "
               "the game's hit can't be turned there";
    default: return "";
    }
}

// The longest step of the tip between two frames dtMs apart that is still the hand's own move (see kJump): a hard slash, the hand at 5-6 m/s and the
// wrist sweeping the blade on top of it, passes 15 cm a frame at 72 Hz and its path is cast all the same; a tracking jump (the place leaping with no
// speed to show for it) isn't.
// arm: the tip's distance from the controller's grip (kTipArm, the knife's; kMacheteTipArm, the machete's).
inline float JumpLimit(float speed, float angular, uint64_t dtMs, float arm = kTipArm) {
    const float v = (std::isfinite(speed) && speed > 0.0f ? speed : 0.0f) + (std::isfinite(angular) && angular > 0.0f ? angular : 0.0f) * arm;
    const float most = 2.0f * v * static_cast<float>(dtMs) / 1000.0f + kJumpSlack;
    return most < kJump ? kJump : most > kJumpMost ? kJumpMost : most;
}

// A way's look as xr_runtime.cpp's LookAngles has it (yaw about up from -z, pitch up), radians; false for no way.
inline bool LookOf(const float* way, float& yaw, float& pitch) {
    const float n = std::sqrt(way[0] * way[0] + way[1] * way[1] + way[2] * way[2]);
    if (!std::isfinite(n) || n < 1e-6f)
        return false;
    const float up = way[1] / n;
    yaw = std::atan2(-way[0], -way[2]);
    pitch = std::asin(up < -1.0f ? -1.0f : up > 1.0f ? 1.0f : up);
    return true;
}
// The game's aim turned along `way` (the room's way from the game's eye to what was met) within the aim's limit of `facing` (the head's forward in the
// room), as xr_runtime.cpp keeps it (the yaw's and the pitch's offsets each within max_aim_offset), less kAimMargin. The offsets, degrees, for the log.
inline bool WithinAim(const float* way, const float* facing, float limitDeg, float* yawOffDeg = nullptr, float* pitchOffDeg = nullptr) {
    constexpr float kPi = 3.14159265f;
    float yaw = 0.0f, pitch = 0.0f, headYaw = 0.0f, headPitch = 0.0f;
    if (!LookOf(way, yaw, pitch) || !LookOf(facing, headYaw, headPitch))
        return false;
    float dy = yaw - headYaw;
    if (dy > kPi)
        dy -= 2.0f * kPi;
    if (dy < -kPi)
        dy += 2.0f * kPi;
    const float yawOff = dy * 180.0f / kPi, pitchOff = (pitch - headPitch) * 180.0f / kPi;
    if (yawOffDeg)
        *yawOffDeg = yawOff;
    if (pitchOffDeg)
        *pitchOffDeg = pitchOff;
    const float most = (std::isfinite(limitDeg) ? limitDeg : 30.0f) - kAimMargin;
    return std::fabs(yawOff) <= most && std::fabs(pitchOff) <= most;
}

// A cast's answer as the caller had it from ground::SweepBack this frame.
struct Back {
    uint32_t serial = 0;
    int status = 0;          // 1 back, 0 not yet, -1 lost (stale, faulted, another world)
    bool hit = false;
    float point[3] = {};     // the world
    float along = 0.0f;      // 0 at its from, 1 at its to
    int what = 0;            // ground::What
    uint32_t entity = 0;
    int material = -1;
    // The game's aim can't be turned to the point (the caller's: the room's way from the game's eye to it beyond WithinAim's limit of where the head
    // faces, or the aim not the hand's at all: bf3vr.ini's controller aim off): its hit would land elsewhere. How far off, degrees (the larger of the
    // yaw's and the pitch's; -1 not known), for the log: the session's numbers for the limit.
    bool beyond = false;
    float offDeg = -1.0f;
};

struct In {
    uint64_t nowMs = 0;
    int mode = kModeOff;
    int hand = -1;           // the knife drawn in this hand (knifehand.h's gate: hands.cpp's g_knifeInHand), -1 none
    bool seen = false;       // its controller located this frame and its speed given
    float speed = 0.0f;      // m/s, the controller's own (the runtime's)
    float angular = 0.0f;    // rad/s, its turn (the runtime's; 0 not given): the tip's path's jump goes by it too (JumpLimit)
    float on = 2.0f;         // a swing's speed (knifeswing.h's kOn: weapon.txt "knifeswing 2 2.4")
    bool placed = false;     // the blade's place in the world known this frame
    float guard[3] = {};     // the blade's guard and tip in the world, as drawn this frame
    float tip[3] = {};
    float tipArm = kTipArm;  // the blade's tip from the controller's grip (Dima's machete's: kMacheteTipArm)
    float eye[3] = {};       // the game's own eye in the world (where its knife's hit starts; else the picture's head)
    bool test = false;       // "knifestrike test" with the stand-in: a cast from the eye to the tip too, when no tip's path is cast
    uint32_t self = 0;       // the player's own character (its physics entity), 0 not known
    bool barred = false;     // a scripted moment, a fight, a quick-time key, a seat, not on foot (the caller's)
    bool scene = false;      // a scripted moment now: the game's camera or its turn (the takedown's own scene)
    int backs = 0;           // this frame's answers to the casts pending
    Back back[kPending];
};

struct Pending {
    uint32_t serial = 0;
    uint64_t at = 0;
    float speed = 0.0f;
    uint32_t swing = 0;      // the swing it was asked in
    bool fromEye = false;    // the test's cast from the eye to the tip
};

struct State {
    int hand = -1;
    bool armed = false;      // quiet kQuietMs since the last strike (or since the knife came into a hand)
    bool quiet = false;
    uint64_t quietSince = 0;
    uint32_t swing = 0;      // this swing's number (one more each time it's armed again)
    uint64_t lastStrike = 0;
    bool haveTip = false;
    float tipWas[3] = {};
    uint64_t tipAt = 0;
    Pending pending[kPending];
    int pendingCount = 0;
    bool aiming = false;     // the game aims at aimAt till aimUntil
    uint64_t aimUntil = 0;
    float aimAt[3] = {};
    uint32_t strikes = 0, casts = 0, backHits = 0, lost = 0, eyeHits = 0;  // (the log's tally; eyeHits: the test's casts from the eye that met)
    // The takedown's watch: the press of a strike on a soldier awaited (pressSoldier), then watched since its press; the scene last frame.
    bool pressSoldier = false;
    bool watching = false;
    uint64_t watchSince = 0;
    bool sceneWas = false;
};

struct Ask {
    float from[3] = {}, to[3] = {};
    bool path = false;       // the tip's path since the frame before (else the blade itself, or the test's cast from the eye)
    bool fromEye = false;    // the test's cast from the game's eye to the tip
};

struct Out {
    int asks = 0;            // casts to ask this frame: the caller's ground::Sweep(from, to, kFlags), then Asked(state, its serial, speed, fromEye)
    Ask ask[2];
    bool strike = false;     // the knife's attack to be pressed now
    Kind kind = Kind::kNothing;
    float point[3] = {};     // where the blade met it (the world)
    float speed = 0.0f;      // the hand's speed as it was cast (m/s)
    float distance = 0.0f;   // from the game's eye (m)
    int material = -1;
    uint32_t entity = 0;
    int hand = -1;
    bool fromEye = false;    // met by the test's cast from the eye (not the blade's own)
    bool missed = false;     // a contact that pressed nothing, and why (the log)
    Kind missKind = Kind::kNothing;
    Why why = Why::kNone;
    float missSpeed = 0.0f, missDistance = 0.0f;
    bool missFromEye = false;
    float missOffDeg = -1.0f;  // (beyond the aim's limit: how far, degrees; -1 not known)
    bool aim = false;        // the game aims at aimAt this frame
    float aimAt[3] = {};
    // The takedown's watch over: a scene began takedownMs after the press of the strike on a soldier (the game's takedown), or none within
    // kTakedownWatchMs (the game's slash alone: he wasn't within its conditions).
    bool takedown = false, slashOnly = false;
    uint64_t takedownMs = 0;
};

inline float Distance(const float* a, const float* b) {
    const float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    const float n = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    return std::isfinite(n) ? n : 1e9f;
}
inline bool Finite3(const float* v) {
    return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}

// The room's way from the game's eye to a point (both in the world): the world's turn into the head's space (toHead: the inverse of the picture's head
// -> the world, a 3x4 whose place isn't used: a way has none), then the head's into the room (headPose's turn). The game's look along it (xr_runtime.cpp's
// LookAngles) is aimed at the point from where its hit starts: from the head instead, a 0.2 m lean beside a guard 0.5 m ahead turns it 20 degrees off.
inline bool RoomWay(const float* toHead, const float* headPose, const float* eye, const float* point, float* way) {
    const float d[3] = {point[0] - eye[0], point[1] - eye[1], point[2] - eye[2]};
    float v[3];
    for (int i = 0; i < 3; ++i)
        v[i] = toHead[i * 4] * d[0] + toHead[i * 4 + 1] * d[1] + toHead[i * 4 + 2] * d[2];
    for (int i = 0; i < 3; ++i)
        way[i] = headPose[i * 4] * v[0] + headPose[i * 4 + 1] * v[1] + headPose[i * 4 + 2] * v[2];
    return Finite3(way);
}

// Everything let go of (the knife out of the hand, the mode off, the session lost): no swing armed, nothing pending, no aim. (Not the takedown's watch:
// the scene it waits for takes the knife out of the hand itself.)
inline void Forget(State& s) {
    s.armed = s.quiet = s.haveTip = s.aiming = false;
    s.pendingCount = 0;
}
// The aim at what was struck dropped at once (its tap barred, a scene begun: the game's camera).
inline void StopAim(State& s) {
    s.aiming = false;
}
// The strike's tap pressed nothing (knifeprompt's bars, taken up late, or never taken up: no tap run that frame): no aim at what it met, no takedown to
// watch for (a strike on a soldier ended any watch before it as it struck; a wall's leaves an earlier soldier's watch be).
inline void Unpressed(State& s) {
    s.aiming = false;
    s.pressSoldier = false;
}
// The strike's tap pressed (input.cpp: knifeprompt's tap began for it): a strike on a soldier watched for the game's takedown from now.
inline void Pressed(State& s, uint64_t nowMs) {
    if (s.pressSoldier) {
        s.watching = true;
        s.watchSince = nowMs ? nowMs : 1;
    }
    s.pressSoldier = false;
}
// The same swing pressed the knife's attack another way (the speed-only swing's tap at a prompt on Fire: a stealth kill's answer): none of its blade's
// contacts presses again, armed once the hand is quiet (one press a swing).
inline void Spend(State& s) {
    s.armed = false;
    s.quiet = false;
}
// A cast asked this frame (Out::ask[i]) and its serial (0: not taken: nothing pending).
inline void Asked(State& s, uint32_t serial, float speed, uint64_t nowMs, bool fromEye = false) {
    if (!serial)
        return;
    if (s.pendingCount == kPending) {  // (full: the oldest goes)
        for (int i = 1; i < kPending; ++i)
            s.pending[i - 1] = s.pending[i];
        --s.pendingCount;
        ++s.lost;
    }
    Pending& p = s.pending[s.pendingCount++];
    p.serial = serial;
    p.at = nowMs;
    p.speed = speed;
    p.swing = s.swing;
    p.fromEye = fromEye;
    ++s.casts;
}

inline Out Step(State& s, const In& in) {
    Out o;
    const uint64_t now = in.nowMs;
    // The takedown's watch (before all: its scene takes the knife out of the hand): a scene begun since the press of the strike on a soldier is the
    // game's takedown, its aim dropped at once (the game's camera has the look); none in kTakedownWatchMs, the slash alone.
    if (s.watching) {
        if (in.scene && !s.sceneWas) {
            o.takedown = true;
            o.takedownMs = now >= s.watchSince ? now - s.watchSince : 0;
            s.watching = false;
            s.aiming = false;
        } else if (now < s.watchSince || now - s.watchSince > kTakedownWatchMs) {
            o.slashOnly = true;
            s.watching = false;
        }
    }
    s.sceneWas = in.scene;
    const bool on = in.mode != kModeOff && (in.hand == 0 || in.hand == 1);
    if (!on || in.hand != s.hand) {
        Forget(s);
        s.hand = on ? in.hand : -1;
        if (!on)
            return o;
    }
    // The answers back: each contact weighed in the order it was asked (the earliest first: one hit a swing).
    for (int b = 0; b < in.backs; ++b) {
        const Back& back = in.back[b];
        int at = -1;
        for (int i = 0; i < s.pendingCount; ++i)
            if (s.pending[i].serial == back.serial)
                at = i;
        if (at < 0 || back.status == 0)
            continue;
        const Pending p = s.pending[at];
        for (int i = at + 1; i < s.pendingCount; ++i)
            s.pending[i - 1] = s.pending[i];
        --s.pendingCount;
        if (back.status < 0) {
            ++s.lost;
            continue;
        }
        const Kind kind = KindOf(back.hit && Finite3(back.point), back.what, back.entity, in.self);
        if (kind == Kind::kNothing)
            continue;
        ++s.backHits;
        if (p.fromEye)
            ++s.eyeHits;
        const float distance = Finite3(in.eye) ? Distance(back.point, in.eye) : 0.0f;
        Why why = Why::kNone;
        if (kind == Kind::kSelf)
            why = Why::kSelf;
        else if (kind == Kind::kOther)
            why = Why::kOther;
        else if (kind == Kind::kSoldier && !in.self)
            why = Why::kSelfUnknown;  // (the player's own character not read this frame: a character met may be his own)
        else if (kind == Kind::kWorld && (!kWorldStrikes || in.mode == kModeSoldiers))
            why = Why::kWorldOff;
        else if (p.speed < in.on)
            why = Why::kSlow;
        else if (p.swing != s.swing)
            why = Why::kLate;
        else if (!s.armed)
            why = Why::kStruck;
        else if (s.lastStrike && now >= s.lastStrike && now - s.lastStrike < kPaceMs)
            why = Why::kPace;
        else if (distance > kReach)
            why = Why::kFar;
        else if (back.beyond)
            why = Why::kAimLimit;
        if (why != Why::kNone) {
            if (!o.missed || (o.why == Why::kSelf && why != Why::kSelf)) {  // (the first miss said; the player's own body the least of them)
                o.missed = true;
                o.missKind = kind;
                o.why = why;
                o.missSpeed = p.speed;
                o.missDistance = distance;
                o.missFromEye = p.fromEye;
                o.missOffDeg = why == Why::kAimLimit ? back.offDeg : -1.0f;
            }
            continue;
        }
        if (o.strike)
            continue;  // (one a frame: this swing struck already, as the rule above says next frame)
        o.strike = true;
        o.kind = kind;
        std::memcpy(o.point, back.point, sizeof(o.point));
        o.speed = p.speed;
        o.distance = distance;
        o.material = back.material;
        o.entity = back.entity;
        o.hand = s.hand;
        o.fromEye = p.fromEye;
        s.armed = false;  // (one hit a swing: armed again once the hand is quiet)
        s.quiet = false;
        s.lastStrike = now ? now : 1;
        s.aiming = true;  // (from the strike: the game aims there before its tap's press reaches it; dropped if nothing is pressed: Unpressed)
        s.aimUntil = now + kAimMs;
        std::memcpy(s.aimAt, back.point, sizeof(s.aimAt));
        ++s.strikes;
        s.pressSoldier = kind == Kind::kSoldier;  // (the game's takedown may come of it: watched from its tap's press, Pressed)
        if (s.pressSoldier)
            s.watching = false;  // (an earlier strike's watch gives way to this one's; a wall's strike leaves it be)
    }
    // Casts gone unanswered too long are lost.
    for (int i = 0; i < s.pendingCount;) {
        if (now < s.pending[i].at || now - s.pending[i].at > kBackMostMs) {
            for (int j = i + 1; j < s.pendingCount; ++j)
                s.pending[j - 1] = s.pending[j];
            --s.pendingCount;
            ++s.lost;
        } else {
            ++i;
        }
    }
    // The aim at what was struck, till its time is up.
    if (s.aiming && (now < s.aimUntil - kAimMs || now >= s.aimUntil))
        s.aiming = false;
    if (s.aiming) {
        o.aim = true;
        std::memcpy(o.aimAt, s.aimAt, sizeof(o.aimAt));
    }
    // This frame's hand: unseen or barred, nothing cast and its path starts afresh; quiet re-arms (a new swing); fast and armed, the blade cast.
    const bool seen = in.seen && std::isfinite(in.speed) && in.placed && Finite3(in.guard) && Finite3(in.tip);
    if (!seen || in.barred) {
        s.haveTip = false;
        s.quiet = false;
        return o;
    }
    const float swingOn = std::isfinite(in.on) && in.on > 0.0f ? in.on : 2.0f;
    if (in.speed < swingOn * kRearmShare) {
        if (!s.quiet || now < s.quietSince)
            s.quiet = true, s.quietSince = now;
        if (!s.armed && now - s.quietSince >= kQuietMs) {
            s.armed = true;
            ++s.swing;
        }
    } else {
        s.quiet = false;
    }
    const bool path = s.haveTip && now >= s.tipAt && now - s.tipAt <= kGapMostMs;
    const float step = path ? Distance(in.tip, s.tipWas) : 0.0f;
    if (s.armed && in.speed >= swingOn * kCastShare) {
        // The blade itself, from its guard to a little past its tip.
        const float len = Distance(in.tip, in.guard);
        Ask& a = o.ask[o.asks++];
        std::memcpy(a.from, in.guard, sizeof(a.from));
        for (int i = 0; i < 3; ++i)
            a.to[i] = in.tip[i] + (len > 1e-4f ? (in.tip[i] - in.guard[i]) / len * kBeyond : 0.0f);
        a.path = false;
        // The tip's path since the frame before (a slash sweeps the blade across what it meets between two frames), never across a jump (past what the
        // controller's own speeds allow: JumpLimit) or a gap.
        if (path && step >= kLeast && step <= JumpLimit(in.speed, in.angular, now - s.tipAt, in.tipArm)) {
            Ask& t = o.ask[o.asks++];
            std::memcpy(t.from, s.tipWas, sizeof(t.from));
            std::memcpy(t.to, in.tip, sizeof(t.to));
            t.path = true;
        } else if (in.test && Finite3(in.eye)) {
            // ("knifestrike test": the stand-in's still blade has no path; from the game's eye to past the tip, so a guard the blade is in is met even when
            // the blade's own cast starts inside him.)
            Ask& e = o.ask[o.asks++];
            std::memcpy(e.from, in.eye, sizeof(e.from));
            std::memcpy(e.to, a.to, sizeof(e.to));
            e.fromEye = true;
        }
    }
    // (Its path goes on from here next frame: a jump or a gap is never cast itself, only what comes after it.)
    std::memcpy(s.tipWas, in.tip, sizeof(s.tipWas));
    s.tipAt = now;
    s.haveTip = true;
    return o;
}

}  // namespace knifestrike
