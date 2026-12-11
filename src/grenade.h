#pragma once
// Grenades by hand, worked out on their own so tools/grenadetest.cpp runs them without the game: no game calls and no logs (a Result says what
// happened and why). src/grenades.cpp builds the Frame each frame from the hands (hands.cpp's FreeHands, before the grasp), acts on the Result (the
// sounds, the buzz, the lines) and drives the game's own throw with the launch worked out here.
//
// The method is DanInDev's (github.com/DanInDev: his own work on the same game engine; used with his permission, MIT License), rewritten here in the
// mod's own code, no line of his copied: the game keeps everything of its grenade (the projectile, the fuse, the blast, the count, the sounds, the
// enemies' warnings), and the mod steers the game's own throw once, at the let-go. The throw is committed by the release velocity's look-back (the
// fastest 80 ms of the last 150 ms before the grip opens: hands slow as the fingers open); its start and speed go into the grenade's own
// FiringFunctionData's shot just before the player's own grenade key is pressed, and back once the grenade is out; one throw at a time; a hand that
// loses tracking while it holds one puts it back, never throws it. The owner, 2026-11-30: "we go with Dan and Dev's version".
// What is the mod's own: the left chest (the owner's place, 2026-11-05), either hand taking with the gun kept in the other, the pin pulled by the
// other hand's trigger (the owner's finger in the ring, 2026-11-04), the runtime's own sensed velocity with the hand's spin, the launch turned into the
// game's shot frame by skin.cpp's ShotStart basis (never the room's axes: his "#85"), and the flying copy written again each frame until the spawn.
//
//   - Take: a fresh squeeze (past kTake from under kArm) of an empty hand (nothing of the gun's in it, its squeeze no one else's: Hand::empty), seen
//     and read, its own controller, in the left chest's place (holster.h's kLeftChestEgg grown by Settings::chestMore, nearer it than the belly's zone),
//     while the game has a grenade (count above 0), no throw is with the game and its next is ready (readyAfter). Either hand; the other keeps whatever
//     it holds (the gun stays in it).
//   - The pin: the other hand's grip point within pinReach of the grenade and its trigger pulled past kTrigOn hooks the ring, for a pull begun near it
//     (within pinReach and kClaimMore: a trigger held from firing the gun never hooks). Held past kTrigOff and pulled pinPull further apart than at the
//     hook (ending over half pinReach apart), the pin is out; the trigger let go first, the ring is let go and the pin stays. Near the grenade with its
//     pin in (pinReach and kClaimMore), and while it hooks the ring, that hand's trigger is the ring's: it fires nothing (input.cpp). "teeth 1": the
//     grenade held at the mouth biteSeconds puts the pin in the teeth; moved mouthPull from the mouth, the pin is out (one hand, the gun kept in the
//     other; from DanInDev's work, where it was tried in the headset; off by default: the owner decides).
//   - Let go (the holding hand's grip under kLetGo letGoFrames frames, read and seen): the pin in, back to the chest; the pin out, a release velocity of
//     throwSpeed or more is a throw, slower a drop (the game's grenade as slow as the hand: it goes off where it falls).
//   - Back to the chest, never thrown: the holding hand not seen for lostMost, or its grip opening while it isn't seen; free hands asleep; a scripted
//     moment; the game's count at none; grenades turned off.
//   - The launch: the grenade's middle and its release velocity, in the game's world, turned into the game's shot frame (from its eye, x left, y up, z
//     along its aim: ShotBasis, ShotStart's own lines); the speed a throw's hand speed times strength over ratio (the game's real-to-written, measured),
//     capped at most (the game's own throw); the start toward the hand, never further from the eye than the game's own throw starts ("start game", the
//     default: no wall check exists yet) or than startMost ("start hand"). Until the game's grenade is out, the copy flying on from the let-go (its
//     gravity) is written again each frame (Rewrite), its start kept within the same reach of the eye (the copy itself flies on), within guard.
//   - A hand lost a moment (controllers held together lose their cameras' sight for a frame or more): the ring's claim on the other hand's trigger and a
//     pull begun at the ring go by the places last seen, within lostMost (a stray round never comes of a gap); the pin comes out only by places seen
//     now. At the let-go, a hand lost no longer than kSeenAtLetGo (steer 1: its place is the start) or lostMost (steer 0: the game throws from its eye)
//     counts as seen.
//
// Everything by side, [0] the left and [1] the right. The room: the tracked space as the hands have it (metres, y up). The world: the game's own (the
// arms' space plus its origin in whole metres: loose.h's).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#include "ammozone.h"
#include "gamebuild.h"
#include "holster.h"

namespace grenade {

constexpr float kArm = 0.4f, kTake = 0.6f, kLetGo = 0.35f;  // the grip's (grasp.h's numbers)
constexpr float kTrigOn = 0.6f, kTrigOff = 0.35f;            // the trigger at the ring: pulled, let go
constexpr float kClaimMore = 0.05f;  // m past pinReach where a hand's trigger is the ring's already (input.cpp reads the claim a frame old)
constexpr float kGravity = -9.81f;   // m/s/s, the world's y (the game's own is read for a throw: GrenadeEntityData's Gravity)
constexpr int kSamples = 64;         // the holding hand's last frames (0.15 s at 144 Hz is 22)
constexpr float kMouthDown = 0.08f, kMouthAhead = 0.09f;  // the mouth from the middle of the eyes (DanInDev's measure)
// s: with steer, a holding hand last seen this recently as its grip opens counts as seen (a throw's speed blurs the cameras for a frame or two: its last
// seen place is the start, at most this old); longer, it goes back. Without steer, lostMost (the game throws from its own eye: the hand's place unused).
constexpr float kSeenAtLetGo = 0.05f;

// ---- The game's data (bf3.exe 1.6.0.0, 32-bit), each offset from bf3_mem.exe's own reflection (tools/grenadetest.cpp g1 reads them back) ----
namespace data {
constexpr uint32_t kStateData = 0x94, kPrimaryFire = 0x08;   // a weapon's firing state -> its WeaponFiringData -> its FiringFunctionData (at4shot.h's)
constexpr gamebuild::Va kFiringVtable = 0x021C2A68;          // FiringFunctionData's (the image is never relocated: at4shot.h; the running build's by gamebuild.h)
constexpr uint32_t kCountLoaded = 0xF4, kCountSpare = 0xF8;  // in the firing state (ammo.cpp's)
// In the FiringFunctionData: its Shot (ShotConfigData, 0x60 long) at +0x60, its FireLogic (FireLogicData) at +0xC0.
constexpr uint32_t kStart = 0x60, kDirection = 0x70, kSpeed = 0x80;  // Shot.InitialPosition, InitialDirection, InitialSpeed (each a Vec3, 16 bytes)
constexpr uint32_t kInherit = 0x90;                                   // Shot.InheritWeaponSpeedAmount (the soldier's own speed passed on)
constexpr uint32_t kProjectile = 0x98;                                // Shot.ProjectileData (its ProjectileEntityData: the M67's GrenadeEntityData)
constexpr uint32_t kSpawnDelay = 0xAC;                                // Shot.SpawnDelay (s)
constexpr uint32_t kToCamera = 0xBD, kActiveToCamera = 0xBF;          // Shot.ForceSpawnToCamera, ActiveForceSpawnToCamera (bytes)
constexpr uint32_t kHoldMost = 0xC0, kPowerLeast = 0xC4, kPowerMost = 0xC8, kPowerRate = 0xCC;  // FireLogic.HoldAndRelease: MaxHoldTime, Min/MaxPowerModifier,
constexpr uint32_t kHoldDelay = 0xD0;                                                            // PowerIncreasePerSecond, Delay
constexpr uint32_t kFiringBytes = 0xE0;                               // read from its start: through HoldAndRelease
// In the ProjectileEntityData (the M67's GrenadeEntityData).
constexpr uint32_t kTimeToLive = 0x78, kDetonateOnTimeout = 0x99;     // its fuse (s), and whether it goes off then (a dud: 0)
constexpr uint32_t kGravityAt = 0xC4;                                 // GrenadeEntityData.Gravity (m/s/s)
constexpr uint32_t kProjectileBytes = 0xD0;
// The grenade in the hand and the instant throw (grenadedraw.h, docs/research/grenade-hand.md): written at the key only by their words ("visual copy",
// "deploy 0"), put back with the rest; checked against the game's own reflection (tools/grenadetest.cpp g1).
constexpr uint32_t kVisualAtBone = 0xBE;          // Shot.SpawnVisualAtWeaponBone (a byte): 0, the game's visual starts where its grenade does
constexpr uint32_t kDeployTime = 0x0C;            // WeaponFiringData.DeployTime (s), the firing state's +0x94's
constexpr uint32_t kDeployPrint = 0x10;           // ... its next three floats, the M67's fingerprint (0.0, 0.25, 2.0): nothing written without them
constexpr float kDeployPrintWant[3] = {0.0f, 0.25f, 2.0f};
constexpr uint32_t kBounceAt = 0xC0, kRestBelowAt = 0xCC;  // GrenadeEntityData.CollisionSpeedMultiplier (0.3), MinBounceSpeed (0.5 m/s)
}  // namespace data

// ---- The game's own throw, as Uprising's second session measured it (2026-12-02 11:11-11:16, DLL 96ba2a3, the Parking Lot, the AKS-74u held by the
// mod's stand-in, the mod's own key held 0.150-0.156 s, the game's weapon, count and the gun's draws read each frame; 11 throws, each one thrown:
// build\handover\SESSION2_2026-12-02.md part 4 B, its lines build\survey\s2_1202\scratch_p4\gthrow_*.txt). Times from the key going down, by the
// clock (the driver's own runs a frame ahead: its first step counts the key's frame). ----
namespace probe {
constexpr float kTap = 0.16f;            // s the key is held (the driver's 0.16 s: 0.150-0.156 s by the clock; each of the 11 threw)
constexpr float kWeaponFrom = 0.069f;    // s: the M67 the game's weapon (its slot 6; 0.039-0.069 s)
constexpr float kGunGone = 0.345f;       // s: the gun in the hands last drawn (0.315-0.345 s; the game lowering it from the key on)
constexpr float kOut = 0.971f;           // s: its count down, the game's delays kept (SpawnDelay 0.170 s, HoldAndRelease.Delay 0.500 s): 0.942-0.971 s
constexpr float kWeaponTo = 1.167f;      // s: the game's weapon the gun's again (1.136-1.167 s)
constexpr float kGunBack = 1.222f;       // s: the gun drawn again (1.193-1.222 s)
constexpr float kOutZero = 0.330f;       // s: its count down with both delays written 0 (0.303-0.330 s, 7 throws)
constexpr float kWeaponToZero = 0.538f;  // s: ... the gun's again (0.510-0.538 s)
constexpr float kGunBackZero = 0.582f;   // s: ... the gun drawn again (0.553-0.582 s)
constexpr float kNextReady = 1.87f;      // s: the next grenade readied (loaded 0 -> 1): the first run's 3.34 s less its 1.47 s held still (below)
// The first run (07:14, main f7c8188, G tapped 0.16 s by SendInput: build\handover\UPRISING_RUN_2026-12-02.md "Grenade probe") had its grenade out at
// +2.402 s. Not the game's own time: its picture burst ("burstnow 16 5", 16 pictures 5 frames apart from 0.125 s before the key) ended its capture
// 0.917 s after the key, and the 16 pictures' writes held the game's frames still for 1.47 s (their file times 17.782-19.202 s, no frame's line in
// the log between): the grenade came out on the first frames after (0.917 + 1.47 + a frame = 2.401 s), its switch back (+2.586 s), the gun's return
// (+2.61 s) and the next grenade (+3.34 s) 1.47 s late alike. Its "+0.72 s the gun last drawn" was the mod's own 30 frames of "in hand" after the
// gun's last draw (its burst's pictures show the gun last at +0.29 s).
constexpr float kFirstRunOut = 2.402f, kFirstRunCaptureEnd = 0.917f, kFirstRunStill = 1.47f;
}  // namespace probe

// ---- The game's own grenade in first person (the same probe's drawscan 400): the M67's colour draw 7065 indices from 0 (stride 48, stencil 32, the
// player's own 60-bone palette) and its depth pass 7065 from 7065, drawn only while the M67 is the game's weapon (from about +0.3 s of the key), in the
// game's own throw arm at the view. ----
namespace draws {
constexpr uint32_t kM67Count = 7065, kM67Start = 0, kM67DepthStart = 7065;
constexpr bool IsM67(uint32_t count, uint32_t start, int32_t base) {
    return base == 0 && count == kM67Count && (start == kM67Start || start == kM67DepthStart);
}
// skin.cpp's GrenadeFirstPerson: the game's own M67 left out of first person only through the mod's throw with "throwview hands" (viewHands), the arms
// held on the gun (hold), and those arms drawn by the mod this frame or the last (armsFrame: the frame the arms' draw was last drawn so, 0 never; frame:
// now). Else the game's throw arm is what's drawn, and its grenade stays in it (never an empty game arm: the review of 2026-12-02; the arms' draw may
// come after the M67's in a frame, so the last frame's counts).
constexpr bool LeaveOut(bool viewHands, bool hold, uint32_t armsFrame, uint32_t frame) {
    return viewHands && hold && armsFrame != 0 && frame - armsFrame <= 1;
}
}  // namespace draws

// ---- Settings: build\grenades.txt (Parse; every line optional, no file: every default; read again whole when it changes) ----
struct Settings {
    bool on = false;            // grenades 0|1: off (the default till the owner's first try): nothing of this runs, every hand as before
    bool steer = false;         // steer 0|1: the game's throw steered from the hand (its launch data written, and back); 0: the game's own throw as it
                                // is (from its eye, along its aim, at its own speed) at the let-go. Off until the in-game probe proves it.
    bool zeroDelay = true;      // delays zero|game: with steer, the shot's SpawnDelay and HoldAndRelease's Delay written 0 for the throw (DanInDev's
                                // monitor: 0.97 s from the key to the grenade with the game's, 0.12 s with both 0)
    bool camera = true;         // camera game|off: with steer, ForceSpawnToCamera as the data has it (the launchers' starts work with it on in this
                                // game), or written off for the throw (it had to be off in his game for the start to count)
    bool fly = true;            // fly 1|0: with steer, the copy flying on from the let-go written again each frame until the spawn; 0: the let-go's once
    bool startHand = false;     // start game|hand: with steer, the start toward where the hand let go, never further from the eye than the game's own
                                // throw starts (its data's InitialPosition's length: game, the default) or up to startMost (hand). No wall check
                                // exists yet (the game's ray cast the mod calls casts straight down only): "hand" can start it past a wall the eye
                                // is near (the review, 2026-12-02); the game's own reach is the vanilla throw's.
    float throwSpeed = 1.8f;    // m/s: a let-go with the pin out at least this fast is a throw (seated: 1.5-2; his 1.5, the design's 3)
    float strength = 1.5f;      // the hand's speed times this (his default) ...
    float ratio = 1.0f;         // ... over the game's real-to-written speed (his game's 0.83; this game's from the probe)
    float most = 18.25f;        // m/s: never faster than the game's own throw (its data's (0, 3, 18) m/s)
    float chestMore = 0.03f;    // m round the left chest's egg where a squeeze takes one (the reach test's squeezes were 5 cm under the egg's middle)
    float pinReach = 0.12f, pinPull = 0.05f;  // m: the other hand's grip point this near the grenade hooks the ring; pulled this much further, out
    bool teeth = true;          // teeth 0|1 (on by default: the owner, 2026-12-09, "a teeth pull like danindev's")
    float mouthReach = 0.10f, biteSeconds = 0.15f, mouthPull = 0.18f;
    float lookBack = 0.15f, window = 0.08f;  // s: the release velocity, the fastest window this long within the look-back
    float offset = 0.035f;      // m: the grenade's middle from the controller's grip point, along the palm's normal (the spin's lever)
    float lostMost = 0.25f;     // s a holding hand may go unseen before the grenade goes back
    int letGoFrames = 2;        // frames under kLetGo: a let-go (one frame's dip in the grip is none)
    float readyAfter = 1.0f;    // s after a throw before the chest gives the next (the game's next is ready in 1.0 s)
    float startMost = 0.8f;     // m: the start never further from the game's eye (an arm's length)
    float guard = 5.0f;         // m: past this from the eye the flying copy isn't written again (the let-go's stays)
    // The timings, from Uprising's second session (probe:: above): the M67 the game's weapon from +0.04-0.07 s to +1.14-1.17 s, its count down at
    // +0.94-0.97 s with the game's delays (+0.30-0.33 s with both 0), the gun back at +1.19-1.22 s (+0.55-0.58 s). The 3.5 s and 3.0 s before were set
    // from the first run's 2.40 s, 1.47 s of it the game held still by a picture burst's writes (probe::kFirstRunStill). The driver's clock takes at most
    // 0.1 s a frame (Step), so a stall of the frames counts as 0.1 s, never as the whole stall.
    float spawnMost = 2.0f;     // s from the key: no grenade out by then, the data goes back and the throw is given up (said): the measured 0.97 s and a
                                // second more (a slower frame, a crouch's animation, unmeasured); never before the game's own throw could be out. Counted
                                // from the key's release as if it were let go at keyLeast (GiveUpAt: a key held longer moves it on by as much). A key the
                                // game never takes (let go at keyMost) holds the triggers and the hands' view 2.14 s
    float keyLeast = 0.16f, keyMost = 0.30f;  // s the grenade key is held: at least the probe's tap (the one proven to throw; shorter unmeasured), at most;
                                              // let go once the game shows the throw
    bool keyFull = false;       // keyfull 0|1: 1 holds the key its most whatever the game shows (should the game lose a throw let go of early)
    float restoreAfter = 0.30f; // s after the grenade is seen out before the data goes back; with the game's delays kept ("delays game") at least its
                                // SpawnDelay and 0.1 s more (Begin's keepAfterOut): the projectile may come that long after the count goes down
    float hideFor = 2.0f;       // s from the key the game's short switch to its grenade is kept from the hands and holsters (his "#83": 1 s; this game's
                                // switch lasts to +1.17 s and its gun is back at +1.22 s: the second session), and the most the hands' view is held
                                // through the throw waiting for the gun's return (ViewHeld); on by the key's lateness as spawnMost (HideFor; HideMost
                                // at the key, 2.14 s with the default key)
    bool throwHands = false;    // throwview hands|game: through the game's own throw the hands drawn as they hold the gun, its own grenade and throw
                                // arm left out (skin.cpp); game, the default: as the game draws its throw (its arm and grenade at the view,
                                // head-locked). Game till a session's pictures pass with "throwview hands" (its pictures of 2026-12-02 failed: the
                                // held gun's grip and the game's left arm let go of 30 frames after the gun's last draw, docs/research/grenades.md)
    float buzz = 1.0f;          // the pulses' strength: 0 none
    bool log = false;           // log 1: the hands at the chest and the ring said, once a second at most
    // The grenade in the hand and the instant throw (grenadedraw.h, docs/research/grenade-hand.md). None of these does anything with "grenades 0" or no
    // file (the Effective rules below): nothing hooked, caught or changed.
    bool show = true;           // show 1|0: the M67 drawn in the holding hand, its pin and ring; 0: as before (nothing drawn of the mod's)
    bool first = true;          // first 1|0: the run's first take drawn too, before the game has drawn its own M67 (Layer 2: m67kit, from the record)
    int instant = -1;           // instant 1|0: the copy leaves the hand at the let-go and the game's grenade takes over from it; -1 (no word): 1 with
                                // steer 1. Refused with steer 0 (said once): the game's own throw starts from its eye. Forces throwview hands.
    int visualCopy = -1;        // visual copy|game: copy writes the shot's SpawnVisualAtWeaponBone 0 at the key; -1 (no word): m67rows.h's choice
    int deployZero = -1;        // deploy 0|game: 0 writes the firing data's DeployTime 0 at the key; -1 (no word): m67rows.h's choice
    bool walls = true;          // walls 1|0: the path's and the eye's sweeps (bounces, the start never past what's proven clear); 0: pulled in as before
    bool converge = true;       // converge 1|0: the drawn copy slides onto the game's own path when its start isn't honoured or proven clear
    bool ring = true;           // ring 1|0: the ring falls and lies (30 s); 0: it's gone when the finger lets go
    float late = -1.0f;         // late s (0.2-2): the copy hidden this long after the key with no grenade out; -1: 0.45 with both delays 0, 1.10 the game's
    float lead = -1.0f;         // lead s (-0.05-0.10): the write's lead ahead of the copy; -1: the record's (m67rows.h), else 1/72 s
    int leftHold = -1;          // lefthold mirror|inverted: the left hand's M67 mirrored across its fuze-and-spoon plane (Z1) or its equator (Z2);
                                // -1: the fitter's choice (grenaderows.h)
    bool gripGame = false;      // grip photos|game: the fingers the fitter closed onto it by the owner's photos, or the game's own right hand's
};

// What each word does with everything else said (players without "grenades 1" get none of it).
inline bool ShowOn(const Settings& s) { return s.on && s.show; }
inline bool FirstOn(const Settings& s) { return s.on && s.show && s.first; }
// The instant copy: steer 1 and instant not 0 ("instant 1" with steer 0 refused: InstantRefused).
inline bool InstantOn(const Settings& s) { return s.on && s.steer && s.instant != 0; }
inline bool InstantRefused(const Settings& s) { return s.on && !s.steer && s.instant == 1; }
// The hands' view through a throw: "throwview hands", or forced by that throw's own instant copy drawn (copyDrawn: it left the hand from the body drawn
// in it; grenades.cpp sets it at each throw's key, g_copyView): the game's throw arm and its grenade never shown with it, so never a second grenade. A
// throw with no copy drawn (the hold owed, the run's first take before the game drew its M67, a hand not drawn, a copy that couldn't start, a test's
// flown unseen) keeps the view as grenades.txt says: the game's throw arm and its grenade as before (never a throw with no grenade seen).
inline bool ThrowHands(const Settings& s, bool copyDrawn) { return s.throwHands || (InstantOn(s) && copyDrawn); }
inline float LateFor(const Settings& s) { return s.late > 0.0f ? s.late : s.zeroDelay ? 0.45f : 1.10f; }
// The write's lead: the word's, else the record's (recorded: m67rows.h), else a frame.
inline float LeadFor(const Settings& s, bool recorded, float recordedLead) {
    if (s.lead >= -0.05f && s.lead <= 0.10f)
        return s.lead;
    return recorded && std::isfinite(recordedLead) ? recordedLead : 1.0f / 72.0f;
}
// The two writes at the key: the word's, else the record's default (false while it's owed).
inline bool VisualCopyOn(const Settings& s, bool recordedDefault) { return InstantOn(s) && (s.visualCopy < 0 ? recordedDefault : s.visualCopy == 1); }
inline bool DeployZeroOn(const Settings& s, bool recordedDefault) { return InstantOn(s) && (s.deployZero < 0 ? recordedDefault : s.deployZero == 1); }

struct ParseReport {
    int lines = 0, read = 0, refused = 0;
    char why[4][160] = {};
};

namespace detail {
inline bool Space(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f'; }
inline bool Finite3(const float v[3]) { return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]); }
inline float Length(const float v[3]) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
inline float Dist(const float a[3], const float b[3]) {
    const float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    return Length(d);
}
inline float Dot(const float a[3], const float b[3]) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline void Cross(const float a[3], const float b[3], float out[3]) {
    const float c[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
    out[0] = c[0], out[1] = c[1], out[2] = c[2];
}
// The word at [b, e) is word, ignoring case.
inline bool Same(const char* b, const char* e, const char* word) {
    const size_t n = std::strlen(word);
    if (static_cast<size_t>(e - b) != n)
        return false;
    for (size_t i = 0; i < n; ++i) {
        char c = b[i];
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
        if (c != word[i])
            return false;
    }
    return true;
}
// One line into s; false (and why) for a word it doesn't know or a value out of its range; blank: nothing on it but a comment or spaces.
inline bool ParseLine(const char* p, const char* end, Settings& s, char* why, size_t whySize, bool* blank) {
    *blank = false;
    const char* words[4][2] = {};
    int n = 0;
    while (p < end && n < 4) {
        while (p < end && Space(*p))
            ++p;
        if (p >= end || *p == '#')
            break;
        const char* b = p;
        while (p < end && !Space(*p) && *p != '#')
            ++p;
        words[n][0] = b, words[n][1] = p, ++n;
    }
    if (n == 0) {
        *blank = true;
        return true;
    }
    const auto number = [&](int k, float& out) {
        if (k >= n)
            return false;
        char text[32];
        const size_t len = static_cast<size_t>(words[k][1] - words[k][0]);
        if (len == 0 || len >= sizeof(text))
            return false;
        std::memcpy(text, words[k][0], len);
        text[len] = 0;
        char* stop = nullptr;
        const float v = std::strtof(text, &stop);
        if (!stop || *stop != 0 || !std::isfinite(v))
            return false;
        out = v;
        return true;
    };
    const auto no = [&](const char* text) {
        std::snprintf(why, whySize, "%s", text);
        return false;
    };
    const auto within = [](float v, float lo, float hi) { return v >= lo && v <= hi; };
    const char* w0 = words[0][0];
    const char* w1 = words[0][1];
    float v = 0.0f, v2 = 0.0f;
    // A switch: 0 or 1, or its two words.
    const auto flag = [&](bool& out, const char* yes, const char* noWord, const char* text) {
        if (n >= 2 && (Same(words[1][0], words[1][1], yes) || Same(words[1][0], words[1][1], "1")))
            return out = true, true;
        if (n >= 2 && (Same(words[1][0], words[1][1], noWord) || Same(words[1][0], words[1][1], "0")))
            return out = false, true;
        return no(text);
    };
    if (Same(w0, w1, "grenades"))
        return flag(s.on, "on", "off", "grenades: 0 (off) or 1 (on)");
    if (Same(w0, w1, "steer"))
        return flag(s.steer, "on", "off", "steer: 0 (the game's own throw) or 1 (steered from the hand)");
    if (Same(w0, w1, "delays"))
        return flag(s.zeroDelay, "zero", "game", "delays: zero or game");
    if (Same(w0, w1, "camera")) {
        bool off = false;
        if (!flag(off, "off", "game", "camera: game or off"))
            return false;
        s.camera = !off;
        return true;
    }
    if (Same(w0, w1, "fly"))
        return flag(s.fly, "on", "off", "fly: 1 (the copy written each frame) or 0 (the let-go's once)");
    if (Same(w0, w1, "start"))
        return flag(s.startHand, "hand", "game", "start: game (no further out than the game's own start) or hand (up to startmost)");
    if (Same(w0, w1, "teeth"))
        return flag(s.teeth, "on", "off", "teeth: 0 or 1");
    if (Same(w0, w1, "log"))
        return flag(s.log, "on", "off", "log: 0 or 1");
    if (Same(w0, w1, "keyfull"))
        return flag(s.keyFull, "on", "off", "keyfull: 0 (the key let go as the game shows the throw) or 1 (held its most)");
    if (Same(w0, w1, "throwview"))
        return flag(s.throwHands, "hands", "game", "throwview: hands (the hands as they hold the gun through the game's throw) or game (its throw arm)");
    if (Same(w0, w1, "throwspeed"))
        return number(1, v) && within(v, 0.5f, 6.0f) ? (s.throwSpeed = v, true) : no("throwspeed: m/s, 0.5 to 6");
    if (Same(w0, w1, "strength"))
        return number(1, v) && within(v, 0.5f, 4.0f) ? (s.strength = v, true) : no("strength: 0.5 to 4");
    if (Same(w0, w1, "ratio"))
        return number(1, v) && within(v, 0.3f, 1.5f) ? (s.ratio = v, true) : no("ratio: the game's real speed over the written, 0.3 to 1.5");
    if (Same(w0, w1, "most"))
        return number(1, v) && within(v, 5.0f, 40.0f) ? (s.most = v, true) : no("most: m/s, 5 to 40");
    if (Same(w0, w1, "chest"))
        return number(1, v) && within(v, 0.0f, 0.10f) ? (s.chestMore = v, true) : no("chest: m round the left chest's place, 0 to 0.10");
    if (Same(w0, w1, "pin"))
        return number(1, v) && number(2, v2) && within(v, 0.04f, 0.25f) && within(v2, 0.02f, 0.15f) ? (s.pinReach = v, s.pinPull = v2, true)
                                                                                                    : no("pin: reach m (0.04-0.25) and pull m (0.02-0.15)");
    if (Same(w0, w1, "mouth")) {
        float v3 = 0.0f;
        return number(1, v) && number(2, v2) && number(3, v3) && within(v, 0.03f, 0.25f) && within(v2, 0.05f, 1.0f) && within(v3, 0.05f, 0.4f)
                   ? (s.mouthReach = v, s.biteSeconds = v2, s.mouthPull = v3, true)
                   : no("mouth: reach m (0.03-0.25), s held (0.05-1), pull m (0.05-0.4)");
    }
    if (Same(w0, w1, "lookback"))
        return number(1, v) && number(2, v2) && within(v, 0.03f, 0.5f) && within(v2, 0.01f, 0.3f) && v2 <= v ? (s.lookBack = v, s.window = v2, true)
                                                                                                             : no("lookback: s (0.03-0.5) and its window s (0.01-0.3, no longer)");
    if (Same(w0, w1, "offset"))
        return number(1, v) && within(v, 0.0f, 0.15f) ? (s.offset = v, true) : no("offset: m, 0 to 0.15");
    if (Same(w0, w1, "lost"))
        return number(1, v) && within(v, 0.0f, 2.0f) ? (s.lostMost = v, true) : no("lost: s, 0 to 2");
    if (Same(w0, w1, "letgo"))
        return number(1, v) && within(v, 1.0f, 10.0f) && v == std::floor(v) ? (s.letGoFrames = static_cast<int>(v), true) : no("letgo: frames, 1 to 10");
    if (Same(w0, w1, "ready"))
        return number(1, v) && within(v, 0.0f, 5.0f) ? (s.readyAfter = v, true) : no("ready: s, 0 to 5");
    if (Same(w0, w1, "startmost"))
        return number(1, v) && within(v, 0.1f, 2.0f) ? (s.startMost = v, true) : no("startmost: m, 0.1 to 2");
    if (Same(w0, w1, "guard"))
        return number(1, v) && within(v, 0.5f, 20.0f) ? (s.guard = v, true) : no("guard: m, 0.5 to 20");
    if (Same(w0, w1, "spawn"))
        return number(1, v) && within(v, 0.3f, 6.0f) ? (s.spawnMost = v, true) : no("spawn: s, 0.3 to 6");
    if (Same(w0, w1, "key"))
        return number(1, v) && number(2, v2) && within(v, 0.0f, 0.5f) && within(v2, 0.02f, 2.0f) && v <= v2 ? (s.keyLeast = v, s.keyMost = v2, true)
                                                                                                              : no("key: s held at least (0-0.5) and at most (0.02-2)");
    if (Same(w0, w1, "restore"))
        return number(1, v) && within(v, 0.0f, 3.0f) ? (s.restoreAfter = v, true) : no("restore: s, 0 to 3");
    if (Same(w0, w1, "hide"))
        return number(1, v) && within(v, 0.0f, 4.0f) ? (s.hideFor = v, true) : no("hide: s, 0 to 4");
    if (Same(w0, w1, "buzz"))
        return number(1, v) && within(v, 0.0f, 1.0f) ? (s.buzz = v, true) : no("buzz: 0 to 1");
    // The grenade in the hand and the instant throw (docs/research/grenade-hand.md).
    const auto second = [&](const char* word) { return n >= 2 && Same(words[1][0], words[1][1], word); };
    if (Same(w0, w1, "show"))
        return flag(s.show, "on", "off", "show: 1 (the grenade, its pin and ring in the hand) or 0 (as before)");
    if (Same(w0, w1, "first"))
        return flag(s.first, "on", "off", "first: 1 (the run's first take drawn too) or 0");
    if (Same(w0, w1, "walls"))
        return flag(s.walls, "on", "off", "walls: 1 (the copy's and the eye's sweeps) or 0 (the start pulled in as before)");
    if (Same(w0, w1, "converge"))
        return flag(s.converge, "on", "off", "converge: 1 (the copy slides onto the game's path) or 0");
    if (Same(w0, w1, "ring"))
        return flag(s.ring, "on", "off", "ring: 1 (the ring falls and lies) or 0 (gone when let go)");
    if (Same(w0, w1, "instant")) {
        bool on = false;
        if (!flag(on, "on", "off", "instant: 1 (the grenade leaves the hand at the let-go) or 0"))
            return false;
        s.instant = on ? 1 : 0;
        return true;
    }
    if (Same(w0, w1, "visual"))
        return second("copy") ? (s.visualCopy = 1, true) : second("game") ? (s.visualCopy = 0, true) : no("visual: copy or game");
    if (Same(w0, w1, "deploy"))
        return second("0") ? (s.deployZero = 1, true) : second("game") ? (s.deployZero = 0, true) : no("deploy: 0 or game");
    if (Same(w0, w1, "lefthold"))
        return second("mirror") ? (s.leftHold = 0, true) : second("inverted") ? (s.leftHold = 1, true) : no("lefthold: mirror or inverted");
    if (Same(w0, w1, "grip"))
        return second("photos") ? (s.gripGame = false, true) : second("game") ? (s.gripGame = true, true) : no("grip: photos or game");
    if (Same(w0, w1, "late"))
        return number(1, v) && within(v, 0.2f, 2.0f) ? (s.late = v, true) : no("late: s, 0.2 to 2");
    if (Same(w0, w1, "lead"))
        return number(1, v) && within(v, -0.05f, 0.10f) ? (s.lead = v, true) : no("lead: s, -0.05 to 0.10");
    return no("not a word of grenades.txt");
}
}  // namespace detail

inline Settings Parse(const char* text, size_t length, ParseReport* report = nullptr) {
    Settings s;
    ParseReport rep;
    if (text) {
        const char* p = text;
        const char* end = text + length;
        if (length >= 3 && static_cast<unsigned char>(p[0]) == 0xEF && static_cast<unsigned char>(p[1]) == 0xBB &&
            static_cast<unsigned char>(p[2]) == 0xBF)
            p += 3;
        while (p < end) {
            const char* e = p;
            while (e < end && *e != '\n' && *e != '\r' && *e != 0)
                ++e;
            ++rep.lines;
            char why[120];
            bool blank = false;
            if (detail::ParseLine(p, e, s, why, sizeof(why), &blank)) {
                rep.read += !blank;
            } else {
                if (rep.refused < 4) {
                    char shown[40];
                    const size_t n = static_cast<size_t>(e - p) < sizeof(shown) - 1 ? static_cast<size_t>(e - p) : sizeof(shown) - 1;
                    std::memcpy(shown, p, n);
                    shown[n] = 0;
                    std::snprintf(rep.why[rep.refused], sizeof(rep.why[0]), "line %d (%s): %s", rep.lines, shown, why);
                }
                ++rep.refused;
            }
            if (e >= end || *e == 0)
                break;
            if (*e == '\r' && e + 1 < end && e[1] == '\n')
                ++e;
            p = e + 1;
        }
    }
    if (report)
        *report = rep;
    return s;
}

// ---- The place: the left chest (holster.h's egg, the owner's grenades), measured from the neck point in the body's axes (pouch::BodyFrame) ----

// A room point from the neck point in the body's axes (right, up, forward), as grasp.h's FromNeck. False for a number not finite.
inline bool FromNeck(const float at[3], const float neck[3], float yaw, float out[3]) {
    if (!detail::Finite3(at) || !detail::Finite3(neck) || !std::isfinite(yaw))
        return false;
    const float d[3] = {at[0] - neck[0], at[1] - neck[1], at[2] - neck[2]};
    const float c = std::cos(yaw), s = std::sin(yaw);
    out[0] = d[0] * c - d[2] * s;
    out[1] = d[1];
    out[2] = -d[0] * s - d[2] * c;
    return detail::Finite3(out);
}

// That point (from the neck, body axes) takes a grenade: inside the left chest's egg grown by more, and nearer it by its Size than the belly's zone
// (where the magazines are). size: its Size in the chest's grown egg.
inline bool AtChest(const float fromNeck[3], float more, float* size = nullptr) {
    if (!detail::Finite3(fromNeck))
        return false;
    const float chest = holster::Size(holster::kLeftChestEgg, fromNeck, more);
    if (size)
        *size = chest;
    return chest <= 1.0f && chest < ammozone::Size(fromNeck);
}

// ---- The frame ----

struct Hand {
    bool tracked = false;   // its place seen now (the runtime's own tracked bit, raw: not input's 0.5 s hold of a hand lost a moment)
    bool read = false;      // its grip and trigger read this frame (the headset's session focused, the action active)
    bool own = false;       // its own controller (not the stand-in, which never takes)
    bool empty = false;     // nothing in it (no gun's pistol grip or front, no magazine, round, case or part), its squeeze no one else's (no quick-time
                            // key, no prompt's use, no draw waiting): it may take
    float pose[12] = {};    // its grip pose in the room: three rows, rotation | translation
    float squeeze = 0.0f, trigger = 0.0f;  // 0-1
    bool sensed = false;    // the runtime gave its own speed and turn (input::HandVelocity)
    float velocity[3] = {}, spin[3] = {};  // m/s and rad/s, the room's axes
};

struct Frame {
    float dt = 0.0f;           // s since the last (clamped 0-0.1)
    bool awake = false;        // free hands awake (a switch's bridging too): false, a held grenade goes back
    bool frozen = false;       // a scripted moment (the game's camera, or the game turning the look): no take; a held one goes back
    Hand hand[2];
    bool body = false;         // the body's frame known: the neck point (the room) and the body's heading (radians, pouch::BodyFrame's)
    float neck[3] = {};
    float yaw = 0.0f;
    int count = -1;            // the game's grenades, loaded and spare (-1 not read: none taken)
    bool throwPending = false; // a throw still with the game (the driver): none taken meanwhile
    float sinceThrow = 1e9f;   // s since the last throw ended (its grenade out, or given up)
    bool head = false;         // the head's pose (the room), for the teeth
    float headPose[12] = {};
};

enum class Event : uint8_t { kNone, kTaken, kHooked, kUnhooked, kBitten, kPinPulled, kPutBack, kThrown, kDropped };
enum class Why : uint8_t {
    kNone,
    kPinIn,         // let go with the pin in
    kUnseen,        // the holding hand not seen for lostMost
    kOpenedUnseen,  // its grip opened while it wasn't seen
    kAsleep,        // free hands asleep
    kScripted,      // a scripted moment
    kNoneLeft,      // the game's count at none
    kOff,           // grenades turned off
    // A squeeze at the chest that took nothing:
    kNotEmpty,      // the hand holds something, or its squeeze is another's
    kNoGrenades,    // the game has none
    kCountUnread,   // the game's count not read
    kPending,       // a throw is still with the game
    kNotReady,      // the game's next isn't ready yet
};

struct Result {
    Event event = Event::kNone;
    Why why = Why::kNone;       // a put-back's reason
    int side = -1;              // the hand holding the grenade (or that let go of it, or that took it)
    int pinSide = -1;           // the other hand (-1 none held)
    bool holding = false, armed = false, hooked = false, bitten = false;
    bool byTeeth = false;       // kPinPulled: by the teeth
    float point[3] = {};        // the grenade's middle now (the room); a let-go's: where it left the hand
    float pointNow[3] = {};     // a let-go's: the grenade's middle in the frame the let-go is seen (the room; its last seen place): where it's drawn then,
                                // the instant copy's start while the hold isn't drawn (grenade-hand.md: no jump from the hand)
    float velocity[3] = {};     // a let-go's release velocity (the room, m/s), as the hand gave it (no strength)
    float speed = 0.0f;
    bool sensedVelocity = false;  // from the runtime's own speeds (else the steps between places)
    float sinceOpen = 0.0f;     // a let-go's: s from the frame the grip opened to now (the copy has flown that long already)
    float endsAgo = 0.0f;       // ... its fastest window's end, s before the grip opened
    float apart = 0.0f;         // the other hand's grip point from the grenade (m), while held
    bool busy[2] = {};          // that hand's squeeze is the grenade's this frame: nothing else takes it (the holder; a take's hand)
    bool triggerTaken[2] = {};  // that hand's trigger is the ring's: it fires nothing (input.cpp, a frame later)
    bool atChest[2] = {};       // that hand, empty, in the chest's place while a take could be made: a prompt's use or the use key's tap never takes it
    int refusedSide = -1;       // a fresh squeeze at the chest that took nothing: that hand ...
    Why refused = Why::kNone;   // ... and why
    float chestSize[2] = {};    // each hand's Size in the chest's grown egg (the lines; 1e9 not judged)
};

struct Sample {
    float t = 0.0f;
    float point[3] = {};     // the grenade's middle, the room
    float velocity[3] = {};  // its sensed velocity: the controller's own plus its spin times the grenade's offset (the room), when sensed
    bool sensed = false;
};

struct State {
    float clock = 0.0f;
    bool holding = false;
    int side = -1;
    bool armed = false, hooked = false, bitten = false, pullNear = false;
    float hookApart = 0.0f;      // the hands' distance at the hook
    float biteFor = 0.0f;
    float unseenFor = 0.0f;
    int openFrames = 0;          // frames the holder's grip has been under kLetGo
    float openAt = 0.0f;         // the clock at the first of them
    float openUnseen = 0.0f;     // s the holder had been unseen at the first of them (0: seen)
    bool pinKnown = false;       // the other hand seen since the take: its grip point last seen, and how long ago
    float pinAt[3] = {};
    float pinUnseenFor = 0.0f;
    float gripWas[2] = {}, triggerWas[2] = {};
    // Under kArm (kTrigOff) since the last time past kTake (kTrigOn): a fresh one counts. Not at the start: a grip or trigger held as grenades come on
    // (or as the grip is first read) is no fresh squeeze or pull until it has opened.
    bool gripArmed[2] = {false, false}, triggerArmed[2] = {false, false};
    Sample samples[kSamples];
    int count = 0, next = 0;
};

// The grenade's middle and its sensed velocity for a hand: its grip point moved offset along its palm's normal (the grip pose's x: +x out of the
// left's palm, into the right's, so the left's sign +, the right's -), and the controller's own velocity plus its spin times that lever.
inline void GrenadePoint(const Hand& h, int side, float offset, float point[3], float lever[3]) {
    const float sign = side == 0 ? 1.0f : -1.0f;
    for (int i = 0; i < 3; ++i) {
        lever[i] = h.pose[i * 4] * sign * offset;  // the pose's x column
        point[i] = h.pose[i * 4 + 3] + lever[i];
    }
}
inline void GrenadeVelocity(const Hand& h, const float lever[3], float out[3]) {
    float spun[3];
    detail::Cross(h.spin, lever, spun);
    for (int i = 0; i < 3; ++i)
        out[i] = h.velocity[i] + spun[i];
}

// ---- The release velocity's look-back ----
struct Release {
    bool ok = false;
    float velocity[3] = {};
    float speed = 0.0f;
    bool sensed = false;   // from the runtime's own speeds (any sample in the look-back had them); else the steps between the places
    int used = 0;          // samples in the fastest window
    float endsAgo = 0.0f;  // s before `at` the fastest window ends
};

// From the samples (a ring of kSamples, count of them, the next to write at next): the fastest mean velocity over `window` seconds among the windows
// ending within `lookBack` seconds before (and at) `at`. With the runtime's own speeds, the mean of the sensed samples in each window; without any,
// the step from the oldest place in the window to its newest over their time (DanInDev's way).
inline Release ReleaseVelocity(const Sample* ring, int count, int next, float at, float lookBack, float window) {
    Release out;
    if (count <= 0)
        return out;
    count = count < kSamples ? count : kSamples;
    const auto get = [&](int back) -> const Sample& { return ring[((next - 1 - back) % kSamples + kSamples) % kSamples]; };
    bool anySensed = false;
    for (int k = 0; k < count; ++k) {
        const Sample& e = get(k);
        if (e.t > at + 1e-4f)
            continue;
        if (at - e.t > lookBack + 1e-4f)
            break;
        anySensed = anySensed || e.sensed;
    }
    out.sensed = anySensed;
    float best = -1.0f;
    for (int k = 0; k < count; ++k) {
        const Sample& e = get(k);
        if (e.t > at + 1e-4f)
            continue;
        if (at - e.t > lookBack + 1e-4f)
            break;
        float v[3] = {};
        int used = 0;
        if (anySensed) {
            for (int j = k; j < count; ++j) {
                const Sample& s = get(j);
                if (e.t - s.t > window + 1e-4f)
                    break;
                if (!s.sensed || !detail::Finite3(s.velocity))
                    continue;
                for (int i = 0; i < 3; ++i)
                    v[i] += s.velocity[i];
                ++used;
            }
            if (used == 0)
                continue;
            for (float& c : v)
                c /= static_cast<float>(used);
        } else {
            int oldest = -1;
            for (int j = k + 1; j < count; ++j) {
                if (e.t - get(j).t > window + 1e-4f)
                    break;
                oldest = j;
            }
            if (oldest < 0)
                continue;
            const Sample& s = get(oldest);
            const float dt = e.t - s.t;
            if (!(dt > 1e-3f) || !detail::Finite3(e.point) || !detail::Finite3(s.point))
                continue;
            for (int i = 0; i < 3; ++i)
                v[i] = (e.point[i] - s.point[i]) / dt;
            used = oldest - k + 1;
        }
        const float speed = detail::Length(v);
        if (std::isfinite(speed) && speed > best) {
            best = speed;
            std::memcpy(out.velocity, v, sizeof(v));
            out.speed = speed;
            out.used = used;
            out.endsAgo = at - e.t;
            out.ok = true;
        }
    }
    return out;
}

// ---- The hands, a frame ----

namespace detail {
inline void Clear(State& st) {
    const float clock = st.clock;
    float gripWas[2], triggerWas[2];
    bool gripArmed[2], triggerArmed[2];
    std::memcpy(gripWas, st.gripWas, sizeof(gripWas));
    std::memcpy(triggerWas, st.triggerWas, sizeof(triggerWas));
    std::memcpy(gripArmed, st.gripArmed, sizeof(gripArmed));
    std::memcpy(triggerArmed, st.triggerArmed, sizeof(triggerArmed));
    st = State{};
    st.clock = clock;
    std::memcpy(st.gripWas, gripWas, sizeof(gripWas));
    std::memcpy(st.triggerWas, triggerWas, sizeof(triggerWas));
    std::memcpy(st.gripArmed, gripArmed, sizeof(gripArmed));
    std::memcpy(st.triggerArmed, triggerArmed, sizeof(triggerArmed));
}
}  // namespace detail

// The grenade back in the chest (nothing thrown, the game's count as it was) for why.
inline void PutBack(State& st, Result& r, Why why) {
    r.event = Event::kPutBack;
    r.why = why;
    r.side = st.side;
    detail::Clear(st);
}

inline Result Update(const Settings& s, const Frame& f, State& st) {
    Result r;
    const float dt = std::isfinite(f.dt) ? (f.dt < 0.0f ? 0.0f : f.dt > 0.1f ? 0.1f : f.dt) : 0.0f;
    st.clock += dt;
    // Each hand's fresh squeeze and fresh pull: past kTake (kTrigOn) after being under kArm (kTrigOff) since the last time past it. An unread grip is
    // never fresh, nor a crossing seen through a gap in its reading.
    bool fresh[2] = {}, pull[2] = {};
    for (int k = 0; k < 2; ++k) {
        const Hand& h = f.hand[k];
        r.chestSize[k] = 1e9f;
        if (!h.read) {
            st.gripArmed[k] = st.triggerArmed[k] = false;
            st.gripWas[k] = st.triggerWas[k] = 1.0f;
            continue;
        }
        if (h.squeeze < kArm)
            st.gripArmed[k] = true;
        fresh[k] = st.gripArmed[k] && h.squeeze >= kTake;
        if (fresh[k])
            st.gripArmed[k] = false;
        if (h.trigger < kTrigOff)
            st.triggerArmed[k] = true;
        pull[k] = st.triggerArmed[k] && h.trigger >= kTrigOn;
        if (pull[k])
            st.triggerArmed[k] = false;
        st.gripWas[k] = h.squeeze;
        st.triggerWas[k] = h.trigger;
    }
    if (!s.on) {
        if (st.holding)
            PutBack(st, r, Why::kOff);
        return r;
    }

    // ---- Holding ----
    if (st.holding) {
        const int g = st.side, o = 1 - g;
        const Hand& h = f.hand[g];
        if (!f.awake)
            PutBack(st, r, Why::kAsleep);
        else if (f.frozen)
            PutBack(st, r, Why::kScripted);
        else if (f.count == 0)
            PutBack(st, r, Why::kNoneLeft);
        if (!st.holding)
            return r;
        st.unseenFor = h.tracked ? 0.0f : st.unseenFor + dt;
        if (st.unseenFor > s.lostMost) {
            PutBack(st, r, Why::kUnseen);
            return r;
        }
        float point[3] = {}, lever[3] = {};
        if (h.tracked) {
            GrenadePoint(h, g, s.offset, point, lever);
            Sample& sm = st.samples[st.next];
            sm = Sample{};
            sm.t = st.clock;
            std::memcpy(sm.point, point, sizeof(point));
            sm.sensed = h.sensed && detail::Finite3(h.velocity) && detail::Finite3(h.spin);
            if (sm.sensed)
                GrenadeVelocity(h, lever, sm.velocity);
            st.next = (st.next + 1) % kSamples;
            st.count = st.count < kSamples ? st.count + 1 : kSamples;
        } else if (st.count > 0) {
            std::memcpy(point, st.samples[(st.next - 1 + kSamples) % kSamples].point, sizeof(point));  // (its last place seen)
        }
        std::memcpy(r.point, point, sizeof(point));
        // The let-go: the grip read and under kLetGo letGoFrames frames (an unread grip is never a let-go).
        if (h.read && h.squeeze < kLetGo) {
            if (st.openFrames == 0)
                st.openAt = st.clock, st.openUnseen = st.unseenFor;
            ++st.openFrames;
        } else if (h.read) {
            st.openFrames = 0;
        }
        if (st.openFrames >= (s.letGoFrames > 0 ? s.letGoFrames : 1)) {
            // Seen as it let go: last seen within kSeenAtLetGo with steer (its last seen place is the start), within lostMost without (its place unused;
            // past lostMost it went back above). The first open frame's and this one's alike.
            const float seenWithin = s.steer ? kSeenAtLetGo : s.lostMost;
            if (st.openUnseen > seenWithin || st.unseenFor > seenWithin) {
                PutBack(st, r, Why::kOpenedUnseen);
                return r;
            }
            if (!st.armed) {
                PutBack(st, r, Why::kPinIn);
                return r;
            }
            const Release rel = ReleaseVelocity(st.samples, st.count, st.next, st.openAt, s.lookBack, s.window);
            std::memcpy(r.pointNow, point, sizeof(point));  // (where it is now: the instant copy leaves from here)
            // Where it left the hand: its place at the first open frame.
            for (int k = 0; k < st.count; ++k) {
                const Sample& sm = st.samples[((st.next - 1 - k) % kSamples + kSamples) % kSamples];
                if (sm.t <= st.openAt + 1e-4f) {
                    std::memcpy(r.point, sm.point, sizeof(r.point));
                    break;
                }
            }
            if (rel.ok)
                std::memcpy(r.velocity, rel.velocity, sizeof(r.velocity));
            r.speed = rel.ok ? rel.speed : 0.0f;
            r.sensedVelocity = rel.sensed;
            r.sinceOpen = st.clock - st.openAt;
            r.endsAgo = rel.endsAgo;
            r.event = r.speed >= s.throwSpeed ? Event::kThrown : Event::kDropped;
            r.side = g;
            r.pinSide = o;
            detail::Clear(st);
            return r;
        }
        // The pin, while it's in. The other hand's grip point: seen now, or as last seen within lostMost (the holder's own place likewise: its last
        // sample, and back to the chest past lostMost above). Controllers held together lose their cameras' sight for a frame or more: the ring's claim
        // on that hand's trigger and a pull begun at the ring go by those places (a stray round never comes of a gap, a pull is never lost to one); the
        // pin comes out only by both places seen now.
        const Hand& p = f.hand[o];
        const float pinNow[3] = {p.pose[3], p.pose[7], p.pose[11]};
        if (p.tracked && detail::Finite3(pinNow)) {
            std::memcpy(st.pinAt, pinNow, sizeof(pinNow));
            st.pinKnown = true;
            st.pinUnseenFor = 0.0f;
        } else {
            st.pinUnseenFor += dt;
        }
        const bool pinNear = p.read && st.pinKnown && st.pinUnseenFor <= s.lostMost && st.count > 0;
        const bool pinLive = pinNear && p.tracked && h.tracked;
        const float apart = pinNear ? detail::Dist(point, st.pinAt) : 1e9f;
        r.apart = pinNear ? apart : 0.0f;
        if (!st.armed) {
            if (!st.hooked) {
                if (pinNear && pull[o] && apart <= s.pinReach + kClaimMore)
                    st.pullNear = true;
                if (p.read && p.trigger < kTrigOff)
                    st.pullNear = false;
                if (st.pullNear && pinNear && p.trigger >= kTrigOn && apart <= s.pinReach) {
                    st.hooked = true;
                    st.hookApart = apart;
                    r.event = Event::kHooked;
                }
            } else if (p.read && p.trigger < kTrigOff) {
                st.hooked = st.pullNear = false;
                r.event = Event::kUnhooked;
            } else if (pinLive && apart - st.hookApart >= s.pinPull && apart > 0.5f * s.pinReach) {
                st.armed = true;
                st.hooked = st.pullNear = st.bitten = false;
                r.event = Event::kPinPulled;
            }
            // The teeth (teeth 1): the grenade at the mouth biteSeconds, then away mouthPull.
            if (!st.armed && s.teeth && f.head && h.tracked && r.event == Event::kNone) {
                const float* hp = f.headPose;
                // The head's down (-y) and ahead (-z) columns.
                const float mouth[3] = {hp[3] - kMouthDown * hp[1] - kMouthAhead * hp[2], hp[7] - kMouthDown * hp[5] - kMouthAhead * hp[6],
                                        hp[11] - kMouthDown * hp[9] - kMouthAhead * hp[10]};
                const float toMouth = detail::Finite3(mouth) ? detail::Dist(point, mouth) : 1e9f;
                if (!st.bitten) {
                    st.biteFor = toMouth < s.mouthReach ? st.biteFor + dt : 0.0f;
                    if (st.biteFor >= s.biteSeconds) {
                        st.bitten = true;
                        r.event = Event::kBitten;
                    }
                } else if (toMouth > s.mouthPull) {
                    st.armed = true;
                    st.bitten = st.hooked = st.pullNear = false;
                    r.event = Event::kPinPulled;
                    r.byTeeth = true;
                }
            }
        }
        r.holding = true;
        r.side = g;
        r.pinSide = o;
        r.armed = st.armed;
        r.hooked = st.hooked;
        r.bitten = st.bitten;
        r.busy[g] = true;
        // (Hooked, the trigger is the ring's till it's let go, seen or not.)
        r.triggerTaken[o] = !st.armed && (st.hooked || (pinNear && apart <= s.pinReach + kClaimMore));
        return r;
    }

    // ---- Empty-handed: a take at the chest ----
    const bool takes = f.awake && !f.frozen && f.count > 0 && !f.throwPending && f.sinceThrow >= s.readyAfter;
    for (int k = 0; k < 2; ++k) {
        const Hand& h = f.hand[k];
        const float at[3] = {h.pose[3], h.pose[7], h.pose[11]};
        float fromNeck[3];
        const bool there = f.body && h.tracked && h.read && h.own && FromNeck(at, f.neck, f.yaw, fromNeck) && AtChest(fromNeck, s.chestMore, &r.chestSize[k]);
        r.atChest[k] = there && h.empty && takes;
        if (!there || !fresh[k] || st.holding)
            continue;
        const Why no = !f.awake ? Why::kAsleep
                       : f.frozen ? Why::kScripted
                       : !h.empty ? Why::kNotEmpty
                       : f.count < 0 ? Why::kCountUnread
                       : f.count == 0 ? Why::kNoGrenades
                       : f.throwPending ? Why::kPending
                       : f.sinceThrow < s.readyAfter ? Why::kNotReady
                                                     : Why::kNone;
        if (no != Why::kNone) {
            r.refusedSide = k;
            r.refused = no;
            continue;
        }
        detail::Clear(st);
        st.holding = true;
        st.side = k;
        r.event = Event::kTaken;
        r.side = k;
        r.pinSide = 1 - k;
        r.holding = true;
        r.busy[k] = true;
        float lever[3];
        GrenadePoint(h, k, s.offset, r.point, lever);
        // Its first sample.
        Sample& sm = st.samples[st.next];
        sm = Sample{};
        sm.t = st.clock;
        std::memcpy(sm.point, r.point, sizeof(sm.point));
        st.next = (st.next + 1) % kSamples;
        st.count = 1;
    }
    return r;
}

// ---- The launch, in the game's shot frame ----

// The game's shot frame for its aim (yaw, pitch: camera::GameWeaponAngles, radians): x left, y up, z along the aim, in the world. ShotStart's lines
// (skin.cpp) word for word (tools/grenadetest.cpp l1 reads them both): the launchers' starts are written with it.
struct Basis {
    float left[3] = {}, up[3] = {}, forward[3] = {};
};
inline bool ShotBasis(float yaw, float pitch, Basis& b) {
    if (!std::isfinite(yaw) || !std::isfinite(pitch))
        return false;
    const float cp = std::cos(pitch);
    const float f[3] = {-std::sin(yaw) * cp, std::sin(pitch), std::cos(yaw) * cp};
    float left[3] = {f[2], 0.0f, -f[0]};
    const float length = detail::Length(left);
    if (length <= 1e-4f)
        return false;
    for (float& c : left)
        c /= length;
    const float up[3] = {f[1] * left[2] - f[2] * left[1], f[2] * left[0] - f[0] * left[2], f[0] * left[1] - f[1] * left[0]};
    std::memcpy(b.left, left, sizeof(left));
    std::memcpy(b.up, up, sizeof(up));
    std::memcpy(b.forward, f, sizeof(f));
    return true;
}
// A world vector (an offset from the eye, a velocity) into the shot frame, and back.
inline void ToShot(const Basis& b, const float v[3], float out[3]) {
    const float o[3] = {detail::Dot(v, b.left), detail::Dot(v, b.up), detail::Dot(v, b.forward)};
    out[0] = o[0], out[1] = o[1], out[2] = o[2];
}
inline void FromShot(const Basis& b, const float v[3], float out[3]) {
    for (int i = 0; i < 3; ++i)
        out[i] = v[0] * b.left[i] + v[1] * b.up[i] + v[2] * b.forward[i];
}

struct LaunchIn {
    float point[3] = {};     // the world: the grenade's middle as it leaves the hand
    float velocity[3] = {};  // the world: its release velocity (m/s), as the hand gave it
    float eye[3] = {};       // the world: the game's eye, where its shots start from
    float yaw = 0.0f, pitch = 0.0f;  // the game's aim (radians)
    bool thrown = true;      // a throw: strength over ratio, the cap; a drop: as the hand gave it (the cap alone)
    float gameStart = -1.0f; // m: the game's own start's distance from its eye (its data's InitialPosition's length), -1 not read ("start game" needs it)
};
struct Launch {
    bool ok = false;
    const char* why = "";            // not ok: why
    float start[3] = {};             // InitialPosition (the shot frame)
    float speed[3] = {};             // InitialSpeed (the shot frame)
    float direction[3] = {0.0f, 0.0f, 1.0f};  // InitialDirection: along the aim, so the speed is the shot frame's own
    float startWorld[3] = {}, speedWorld[3] = {};  // the same in the world (the copy's flight, the lines)
    float metres = 0.0f;             // the start's distance from the eye (after pulling it in)
    float reach = 0.0f;              // m: the start's farthest from the eye ("start game": the game's own start's, at most startMost; "start hand": startMost)
    float asked = 0.0f;              // m/s before the cap
    float written = 0.0f;            // m/s written
    bool capped = false, pulledIn = false;
};
// The start's farthest from the eye: "start hand" startMost; "start game" the game's own start's distance (gameStart) within startMost; -1 not known.
inline float StartReach(const Settings& s, float gameStart) {
    if (s.startHand)
        return s.startMost;
    if (!std::isfinite(gameStart) || gameStart < 0.0f)
        return -1.0f;
    return gameStart < s.startMost ? gameStart : s.startMost;
}
inline Launch MakeLaunch(const Settings& s, const LaunchIn& in) {
    Launch out;
    Basis b;
    if (!detail::Finite3(in.point) || !detail::Finite3(in.velocity) || !detail::Finite3(in.eye)) {
        out.why = "a number not finite";
        return out;
    }
    if (!ShotBasis(in.yaw, in.pitch, b)) {
        out.why = "the game's aim not known";
        return out;
    }
    const float reach = StartReach(s, in.gameStart);
    if (reach < 0.0f) {
        out.why = "the game's own start not read (grenades.txt start game)";
        return out;
    }
    out.reach = reach;
    float d[3] = {in.point[0] - in.eye[0], in.point[1] - in.eye[1], in.point[2] - in.eye[2]};
    float metres = detail::Length(d);
    if (metres > reach && metres > 0.0f) {
        for (float& c : d)
            c *= reach / metres;
        metres = reach;
        out.pulledIn = true;
    }
    const float scale = in.thrown ? s.strength / (s.ratio > 0.0f ? s.ratio : 1.0f) : 1.0f;
    float v[3] = {in.velocity[0] * scale, in.velocity[1] * scale, in.velocity[2] * scale};
    out.asked = detail::Length(v);
    if (out.asked > s.most && out.asked > 0.0f) {
        for (float& c : v)
            c *= s.most / out.asked;
        out.capped = true;
    }
    ToShot(b, d, out.start);
    ToShot(b, v, out.speed);
    for (int i = 0; i < 3; ++i)
        out.startWorld[i] = in.eye[i] + d[i], out.speedWorld[i] = v[i];
    out.metres = metres;
    out.written = detail::Length(out.speed);
    out.ok = detail::Finite3(out.start) && detail::Finite3(out.speed);
    if (!out.ok)
        out.why = "a number not finite";
    return out;
}

// The copy flying on from the let-go (the world): where it is and how fast t seconds after, under the game's own gravity (its world's y).
struct Flight {
    float point[3] = {}, velocity[3] = {};
    float gravity = kGravity;
    float reach = 0.8f;  // m: its start never written further from the eye than its launch's (Launch::reach), unless the eye's sweep proves more clear
    // The instant copy's (grenadedraw.h): its turn at since (the M67's mesh into the world's axes, rows), its spin (rad/s, the world's axes), and its
    // bounce state: point and velocity are the place and speed at since (s from the let-go: a bounce starts it again there), resting once a bounce was
    // slower than the game's MinBounceSpeed. Untouched (since 0, not resting) it flies as before.
    float rotation[9] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    float spin[3] = {};
    float since = 0.0f;
    bool resting = false;
    int bounces = 0;
};
inline void FlightAt(const Flight& fl, float t, float p[3], float v[3]) {
    const float tau = fl.resting ? 0.0f : t - fl.since;
    for (int i = 0; i < 3; ++i) {
        const float g = i == 1 && !fl.resting ? fl.gravity : 0.0f;
        p[i] = fl.point[i] + fl.velocity[i] * tau + 0.5f * g * tau * tau;
        v[i] = fl.velocity[i] + g * tau;
    }
}
// Its start and speed in the shot frame now (the eye and the aim as they are now): the speed the copy's own; the start the copy's place, pulled in
// along the line from the eye to within its reach (the copy itself flies on: a wall or a floor between the eye and it is never crossed further than the
// launch's own start could). False past guard from the eye (the last written stays) or with a number not finite. metres: the copy's distance from the
// eye; startWorld, speedWorld: what's written, in the world; pulledIn: the start pulled in.
inline bool Rewrite(const Settings& s, const Flight& fl, float t, const float eye[3], float yaw, float pitch, float start[3], float speed[3],
                    float* metres = nullptr, float* startWorld = nullptr, float* speedWorld = nullptr, bool* pulledIn = nullptr) {
    Basis b;
    if (!detail::Finite3(eye) || !ShotBasis(yaw, pitch, b) || !std::isfinite(t))
        return false;
    float p[3], v[3];
    FlightAt(fl, t, p, v);
    float d[3] = {p[0] - eye[0], p[1] - eye[1], p[2] - eye[2]};
    const float m = detail::Length(d);
    if (metres)
        *metres = m;
    if (!(m <= s.guard))
        return false;
    const float reach = std::isfinite(fl.reach) && fl.reach >= 0.0f ? fl.reach : 0.0f;
    const bool in = m > reach && m > 0.0f;
    if (in)
        for (float& c : d)
            c *= reach / m;
    if (pulledIn)
        *pulledIn = in;
    ToShot(b, d, start);
    ToShot(b, v, speed);
    if (startWorld)
        for (int i = 0; i < 3; ++i)
            startWorld[i] = eye[i] + d[i];
    if (speedWorld)
        std::memcpy(speedWorld, v, sizeof(v));
    return detail::Finite3(start) && detail::Finite3(speed);
}

// ---- The game's own throw, timed (grenades.cpp's driver: the key, the spawn, the data put back) ----
enum class Phase : uint8_t { kIdle, kKey, kFlying, kDud };
struct Driver {
    Phase phase = Phase::kIdle;
    float since = 0.0f;        // s since the key went down
    float keyFor = 0.0f;       // s the key has been down
    bool keyDown = false;
    float keyUpAt = -1.0f;     // s from the key it went up (-1: not yet)
    int countAtKey = -1;       // the game's count as the key went down (-1 not read)
    bool slotSeen = false;     // the game's grenade seen as its weapon (its slot), and when (s from the key), and gone again
    float slotAt = -1.0f, slotGoneAt = -1.0f;
    bool spawned = false;      // its count down: the grenade out, and when
    float spawnAt = -1.0f;
    bool written = false;      // the launch data is written (steered): to go back
    bool dud = false;          // a test's dud: its projectile's DetonateOnTimeout back dudFor s after the throw ends
    float dudLeft = 0.0f;
    float sinceDone = 1e9f;    // s since the last throw ended (its grenade out, or given up)
    bool gaveUp = false;       // the last ended with no grenade seen out
    float keepAfterOut = 0.0f; // s the written data stays at least after the count goes down (the game's SpawnDelay and 0.1 s, its delays kept: Begin)
};
constexpr float kDudFor = 6.0f;  // s: the fuse is 3.6 s from the throw (DanInDev put his dud's back after 6 s)

struct DriverIn {
    float dt = 0.0f;
    int count = -1;        // the game's grenades now (-1 not read)
    int rawSlot = -1;      // the game's own current weapon's slot as read (ammo's raw, not the hidden one)
    int grenadeSlot = -1;  // the slot the grenades are in
};
struct DriverOut {
    bool keyUp = false;       // let go of the grenade key now
    bool rewrite = false;     // write the flying copy now (steered, the grenade not out yet)
    bool restore = false;     // put the launch data back now
    bool dudBack = false;     // put the dud's DetonateOnTimeout back now
    bool spawnedNow = false, gaveUpNow = false, slotNow = false, slotGoneNow = false;
};

// A throw begins: the key goes down now. False (nothing changed) while one is still with the game. keepAfterOut: s the written data must stay after the
// count goes down besides restoreAfter (with the game's delays kept, its SpawnDelay as written and 0.1 s: whether the count goes down as the game
// fires or as the projectile is made isn't measured, so the data waits out the delay between them; with both delays written 0, nothing more).
inline bool Begin(Driver& d, int count, bool written, bool dud, float keepAfterOut = 0.0f) {
    if (d.phase != Phase::kIdle)
        return false;
    const float sinceDone = d.sinceDone;
    d = Driver{};
    d.sinceDone = sinceDone;
    d.phase = Phase::kKey;
    d.keyDown = true;
    d.countAtKey = count;
    d.written = written;
    d.dud = dud;
    d.keepAfterOut = std::isfinite(keepAfterOut) && keepAfterOut > 0.0f ? (keepAfterOut < 5.0f ? keepAfterOut : 5.0f) : 0.0f;
    return true;
}
// The written data's stay after the count goes down: restoreAfter, or the throw's keepAfterOut if longer.
inline float KeepAfterOut(const Settings& s, const Driver& d) {
    return s.restoreAfter > d.keepAfterOut ? s.restoreAfter : d.keepAfterOut;
}
// The key held past keyLeast (s; while it's down, its time down so far past it): by as much the game's throw may come later. The measured throws had it
// up at the tap (0.150-0.156 s by the clock); whether the game waits for its release isn't measured, and the M67's own fire logic is hold-and-release
// (its HoldAndRelease, MaxHoldTime 9999 s), so it may (keyfull 1 with a longer "key": the review of 2026-12-02). The give-up and the switch's hide count
// on by it, as if the key were let go at keyLeast; with the defaults a frame at most (the key up as the game shows its grenade, at keyLeast).
inline float KeyLate(const Settings& s, const Driver& d) {
    const float up = d.keyDown ? d.since : d.keyUpAt;
    return std::isfinite(up) && up > s.keyLeast ? up - s.keyLeast : 0.0f;
}
// When a throw with no grenade out is given up, s from the key: spawnMost, on by the key's lateness. Never while the key is down (it's up by keyMost).
inline float GiveUpAt(const Settings& s, const Driver& d) {
    return s.spawnMost + KeyLate(s, d);
}
// How long from the key the game's switch to its grenade is kept from the hands and the hands' view held at most: hideFor, on by the key's lateness
// ("hide 0": none, whatever the key).
inline float HideFor(const Settings& s, const Driver& d) {
    return s.hideFor > 0.0f ? s.hideFor + KeyLate(s, d) : 0.0f;
}
// ... at most, whenever the key goes up (by keyMost): the holsters' hide set at the key (ammo::HideGameSlot) and the hands' bridge's longest.
inline float HideMost(const Settings& s) {
    return s.hideFor > 0.0f ? s.hideFor + (s.keyMost > s.keyLeast ? s.keyMost - s.keyLeast : 0.0f) : 0.0f;
}
inline bool Busy(const Driver& d) { return d.phase == Phase::kKey || d.phase == Phase::kFlying; }

inline DriverOut Step(const Settings& s, const DriverIn& in, Driver& d) {
    DriverOut out;
    const float dt = std::isfinite(in.dt) ? (in.dt < 0.0f ? 0.0f : in.dt > 0.1f ? 0.1f : in.dt) : 0.0f;
    if (d.phase == Phase::kIdle) {
        d.sinceDone += dt;
        return out;
    }
    d.since += dt;
    if (d.phase == Phase::kDud) {
        d.sinceDone += dt;
        d.dudLeft -= dt;
        if (d.dudLeft <= 0.0f) {
            out.dudBack = true;
            d.dud = false;
            d.phase = Phase::kIdle;
        }
        return out;
    }
    // The game's grenade as its weapon (the quick throw's switch), and its count down (the grenade out).
    const bool slotNow = in.grenadeSlot >= 0 && in.rawSlot == in.grenadeSlot;
    if (slotNow && !d.slotSeen) {
        d.slotSeen = true;
        d.slotAt = d.since;
        out.slotNow = true;
    } else if (!slotNow && d.slotSeen && d.slotGoneAt < 0.0f) {
        d.slotGoneAt = d.since;
        out.slotGoneNow = true;
    }
    if (!d.spawned && d.countAtKey >= 0 && in.count >= 0 && in.count < d.countAtKey) {
        d.spawned = true;
        d.spawnAt = d.since;
        out.spawnedNow = true;
    }
    if (d.phase == Phase::kKey) {
        d.keyFor += dt;
        if (d.keyFor >= s.keyLeast && ((!s.keyFull && (d.slotSeen || d.spawned)) || d.keyFor >= s.keyMost)) {
            out.keyUp = true;
            d.keyDown = false;
            d.keyUpAt = d.since;
            d.phase = Phase::kFlying;
        }
    }
    out.rewrite = d.written && !d.spawned;
    // Out: back once its stay is over (KeepAfterOut), whenever that is (a grenade out just before the give-up keeps its data its whole stay: the review
    // of the probe's timings, 2026-12-02; before, spawnMost cut it). Not out: given up at GiveUpAt, counted from the key's release (a key held past
    // keyLeast, keyfull 1 with a longer "key", may hold the game's throw back as long: the review of 2026-12-02; never while it's down).
    const bool back = d.spawned ? d.since - d.spawnAt >= KeepAfterOut(s, d) : !d.keyDown && d.since >= GiveUpAt(s, d);
    if (back) {
        if (d.keyDown) {
            out.keyUp = true;  // (never left down past its data's stay)
            d.keyDown = false;
            d.keyUpAt = d.since;
        }
        out.restore = d.written;
        out.rewrite = false;
        out.gaveUpNow = !d.spawned;
        d.gaveUp = !d.spawned;
        d.written = false;
        d.sinceDone = 0.0f;
        if (d.dud) {
            d.phase = Phase::kDud;
            d.dudLeft = kDudFor;
        } else {
            d.phase = Phase::kIdle;
        }
    }
    return out;
}

// The game's own current weapon as the hands and holsters are told it (ammo's GameSlot): through a throw's window (his "#83"), the game's short
// switch to its grenade is kept from them: the slot shown before it. raw: as read; previous: the last slot shown.
inline int ShownSlot(bool window, int raw, int grenadeSlot, int previous) {
    return window && grenadeSlot >= 0 && raw == grenadeSlot && previous >= 0 && previous != grenadeSlot ? previous : raw;
}

// The hands' view through the mod's throw (grenades.txt "throwview hands": skin.cpp holds the arms on the gun the hands held at the key, the game's own
// grenade left out): held from the key while the throw is with the game (grenades.cpp's g_underway: its data back, or given up), then on till the game
// draws the gun again, at most hideFor from the key (the caller's HideFor: on by the key's lateness). The second session's throws had the gun back
// 0.24-0.25 s after the count went down, 0.05-0.10 s before the throw was over (its data back 0.30 s after): a slower return is waited for, never shown
// as the game's own arms for its frames. held: the view held last frame; gunDrawn: a gun the mod knows drawn in the last 2 frames; sinceKey: s by the
// clock.
inline bool ViewHeld(bool held, bool underway, bool gunDrawn, float sinceKey, float hideFor) {
    if (underway)
        return true;
    return held && !gunDrawn && std::isfinite(sinceKey) && sinceKey <= hideFor;
}

// ---- The probe's look for the grenade's own flight (weapon.txt "grenadeprobe 2": grenades.cpp's watch, src\grenadewalk.h's walk), its rules ----
// Every place in the game's plain read-write memory holding the grenade's projectile data's address is a candidate (each live grenade of it points at
// its data); the grenade's own is found among them by its fall, sampled round each for 24 frames. The second session (2026-12-02) found it once in 6
// steered throws: C1's look had 29 places in all and found it (at EA88F614, its place +396, +572 and +700 bytes); every other look stopped at 64, the
// first 64 in the order of their addresses (the level's own references, earlier grenades'), never reaching it. Now a look from the key (before the
// throw) and one from the out: a place there before whose memory round it is unchanged is no moving thing (left out: a grenade's place changes as it
// flies); the rest go by how near a thing in the memory round them lies to the game's eye (the grenade was out at the eye a moment before), the nearest
// sampled; every cap reached is said.
namespace watch {
constexpr int kWatchMost = 128;                      // places sampled each frame, at most (the nearest to the eye)
constexpr int kScanMost = 16384;                     // places a look takes, at most (reached: the rest of memory not looked at, said)
constexpr uint32_t kBefore = 0x200, kAfter = 0x400;  // the memory round each place: kBefore before it to kAfter after
constexpr int kFloats = static_cast<int>((kBefore + kAfter) / 4);
constexpr float kNearMost = 30.0f;                   // m: a thing this near the eye round a place (how many had one, said)
// A 256 KB piece of a region whose read cost the look's thread more than this of its own cycles (QueryThreadCycleTime) isn't plain RAM whatever the
// system calls it (aimrules.h: plain RAM about 80,000 cycles a 64 KB piece, AMD's write-combined video memory about 40 million): the rest of its
// region is left (said). Four times aimrules.h's 2,000,000 a 64 KB piece, for its four times the size.
constexpr uint64_t kSlowCycles = 8000000;
constexpr float kLookMostSeconds = 4.0f;             // s: a look's walk stops past this (said)
constexpr uint32_t kMemCommit = 0x1000, kPageReadWrite = 0x04;
// A region a look reads: committed, read-write with no modifier (never write-combined, uncached or a guard page: what the game maps for the card).
inline bool Reads(uint32_t state, uint32_t protect) {
    return state == kMemCommit && protect == kPageReadWrite;
}
inline bool Slow(uint64_t cycles, uint64_t most = kSlowCycles) {
    return cycles > most;
}
// The memory round a place as one number (FNV-1a): unchanged, the same.
inline uint64_t Hash(const uint8_t* p, size_t n) {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i)
        h = (h ^ p[i]) * 1099511628211ull;
    return h;
}
// The least distance from the eye of any three numbers in a row of n (each finite, 4 bytes apart): where a thing round a place lies; +inf none.
inline float Nearest(const float* f, int n, const float eye[3]) {
    float best = INFINITY;
    for (int i = 0; i + 2 < n; ++i) {
        const float d[3] = {f[i] - eye[0], f[i + 1] - eye[1], f[i + 2] - eye[2]};
        if (!detail::Finite3(f + i) || !detail::Finite3(d))
            continue;
        const float m = detail::Length(d);
        if (m < best)
            best = m;
    }
    return best;
}
struct Hit {
    uint32_t place = 0;      // where the address is held
    float at = 0.0f;         // s from the key it was read
    uint64_t hash = 0;       // the memory round it (Hash)
    float toEye = INFINITY;  // m: the nearest thing round it to the eye (the look from the out; +inf without an eye)
    // The memory a look may read round it: [lo, hi), inside the region the walk found it in (plain read-write RAM, never a slow piece of it), the round
    // clipped to it. 0 0: none known, none read (the sampling never reads past a region's end into its neighbour, which may be the card's).
    uint32_t lo = 0, hi = 0;
};
// The part of a place's round (kBefore before it to kAfter after) a look may read: inside [lo, hi), its region's as the walk found it. False: none
// (no window known, or none of the round in it).
inline bool ReadWindow(uint32_t place, uint32_t lo, uint32_t hi, uint32_t& from, uint32_t& to) {
    const uint64_t a = std::max<uint64_t>(place >= kBefore ? static_cast<uint64_t>(place) - kBefore : 0u, lo);
    const uint64_t b = std::min<uint64_t>(static_cast<uint64_t>(place) + kAfter, hi);
    if (hi <= lo || b <= a)
        return false;
    from = static_cast<uint32_t>(a);
    to = static_cast<uint32_t>(b);
    return true;
}
// Every 4-byte word equal to target in a buffer of `bytes` (its start 4-aligned) zeroed, the rest left, by a volatile store each (never dropped as a dead
// store before the buffer is let go): the look's copies of the address wiped at the cost of one read of the buffer (SecureZeroMemory on this 32-bit
// build is a volatile store of every byte: the 4.7 MB of a look's samples in one frame, 1.5-2 ms, the review of 2026-12-02). How many were wiped.
inline size_t WipeAddress(void* buffer, size_t bytes, uint32_t target) {
    auto* p = static_cast<unsigned char*>(buffer);
    volatile unsigned char* const v = p;
    size_t wiped = 0;
    for (size_t at = 0; p && at + 4 <= bytes; at += 4) {
        uint32_t word;
        std::memcpy(&word, p + at, 4);
        if (word != target)
            continue;
        v[at] = 0, v[at + 1] = 0, v[at + 2] = 0, v[at + 3] = 0;
        ++wiped;
    }
    return wiped;
}
struct Choice {
    std::vector<uint32_t> places;  // to sample, the nearest first
    std::vector<uint32_t> lo, hi;  // ... each one's window (Hit's lo, hi): what the sampling may read round it
    int after = 0;                 // places the look from the out found
    int same = 0;                  // ... there before, the memory round them unchanged: left out
    int candidates = 0;            // the rest
    int nearCount = 0;             // ... with a thing within kNearMost of the eye
    bool capped = false;           // more candidates than kept: the farthest left out (said)
    float nearest = INFINITY;      // m: the nearest candidate's
};
// The places to sample: the look from the out's, less those the look before had with the memory round them unchanged (haveBefore: one was made),
// the nearest to the eye first (then by place), at most `most`.
inline Choice Choose(const std::vector<Hit>& before, bool haveBefore, const std::vector<Hit>& after, int most = kWatchMost) {
    Choice c;
    c.after = static_cast<int>(after.size());
    std::vector<Hit> was;
    if (haveBefore) {
        was = before;
        std::sort(was.begin(), was.end(), [](const Hit& a, const Hit& b) { return a.place < b.place; });
    }
    std::vector<Hit> kept;
    kept.reserve(after.size());
    for (const Hit& h : after) {
        const auto it = std::lower_bound(was.begin(), was.end(), h.place, [](const Hit& a, uint32_t p) { return a.place < p; });
        if (it != was.end() && it->place == h.place && it->hash == h.hash) {
            ++c.same;
            continue;
        }
        kept.push_back(h);
    }
    c.candidates = static_cast<int>(kept.size());
    for (const Hit& h : kept)
        c.nearCount += h.toEye <= kNearMost ? 1 : 0;
    std::sort(kept.begin(), kept.end(), [](const Hit& a, const Hit& b) {
        const bool fa = std::isfinite(a.toEye), fb = std::isfinite(b.toEye);
        if (fa != fb)
            return fa;
        if (fa && a.toEye != b.toEye)
            return a.toEye < b.toEye;
        return a.place < b.place;
    });
    const size_t keep = most < 0 ? 0 : static_cast<size_t>(most);
    c.capped = kept.size() > keep;
    for (size_t k = 0; k < kept.size() && k < keep; ++k) {
        c.places.push_back(kept[k].place);
        c.lo.push_back(kept[k].lo);
        c.hi.push_back(kept[k].hi);
    }
    c.nearest = kept.empty() ? INFINITY : kept[0].toEye;
    return c;
}
}  // namespace watch

// ---- Words ----
inline const char* EventName(Event e) {
    switch (e) {
    case Event::kTaken: return "taken";
    case Event::kHooked: return "the ring hooked";
    case Event::kUnhooked: return "the ring let go";
    case Event::kBitten: return "the pin in the teeth";
    case Event::kPinPulled: return "the pin out";
    case Event::kPutBack: return "put back";
    case Event::kThrown: return "thrown";
    case Event::kDropped: return "dropped";
    default: return "nothing";
    }
}
inline const char* WhyWords(Why w) {
    switch (w) {
    case Why::kPinIn: return "let go with the pin in";
    case Why::kUnseen: return "the hand holding it not seen";
    case Why::kOpenedUnseen: return "its grip opened while the hand wasn't seen";
    case Why::kAsleep: return "free hands asleep (no gun of theirs drawn)";
    case Why::kScripted: return "a scripted moment";
    case Why::kNoneLeft: return "the game has none left";
    case Why::kOff: return "grenades turned off";
    case Why::kNotEmpty: return "the hand holds something, or its squeeze is another's";
    case Why::kNoGrenades: return "the game has no grenades";
    case Why::kCountUnread: return "the game's count not read";
    case Why::kPending: return "the last throw is still with the game";
    case Why::kNotReady: return "the game's next grenade isn't ready yet";
    default: return "";
    }
}

}  // namespace grenade
