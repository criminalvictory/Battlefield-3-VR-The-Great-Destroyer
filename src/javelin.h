#pragma once
// The FGM-148 Javelin (Operation Guillotine's bank plaza: three T-90s must be destroyed with it) held in the hands, from the game's own files: its mesh
// (gamesounds --mesh weapons/fgm148/fgm148_sp_1p_mesh), its MeshSet's section bone lists and its blueprint (the public Venice-EBX dump,
// Weapons/FGM148/FGM148_SP). Nothing here was measured in play: docs/research/javelin.md says what the Guillotine run measures and proves first.
// Pure, header only (no game calls, no logs): skin.cpp's row, scan and writers, hands.cpp's profile, tools/javelintest.cpp.
//
// The mesh (first LOD): three sections on ONE skeleton bone (its Wep_Root, skeleton bone 1, at rest the identity): the glass 72/0 (two lenses), the
// body 22698/72, the depth pass 22770/22770. One bone, so the launcher is rigid: its own reload (3.0 s) moves it whole with the arms, nothing comes
// off it. The model's axes are the mod's (x to its left, y up, z forward):
//   - the command launch unit (the CLU, the sight) sits LEFT of the tube (x 0.09 to 0.34), its eyepiece (a lens 4.0 cm across, its eyecup out to
//     z 0.48) at z 0.4995 and its objective (5.5 cm) at z 0.8203: the line through their middles lies 0.66 degrees ABOVE z and 0.50 degrees right
//     of it (toward -x);
//   - the tube (16 cm across) lies 14.3 degrees above the CLU's line: in the game's model the CLU and the tube aren't parallel. Its front opening's
//     middle (-0.0038 0.1259 0.8653), its rear end cap's (-0.0026 -0.2228 -0.4495) (each a flat ring: its middle, and the face's normal 15.0
//     degrees above z); its axis through its rings' middles 14.93 degrees above z (seven clean rings, each within 2.8 mm of it);
//   - two handgrips hang under the CLU, one each side of its line, at the same height and nearly the same z: the right's middle
//     (0.0554 -0.2258 0.6349), the left's (0.2196 -0.2190 0.6265). Not mirror images across the gun's x = 0 (the tube's middle) as every other
//     gun's grips are: across the CLU's own middle (x 0.1375).
// The game's palms on it are NOT known (only the game's own hands at rest show them): the row's are a stand-in, the grips' middles 2 cm behind them,
// where the launcher is drawn in the right hand until the game's own rest is learned in play (heldpalms.h, a second at rest), the game's own arms on it
// all the while (the launcher rig moves them whole with it). Its zoomed eye isn't known either (no kHeldEyes row: recoil gets none).
//
// Its data (Venice-EBX, FGM148_SP; the same numbers in the multiplayer FGM148):
//   - its shot (ShotConfigData, ForceSpawnToCamera): InitialPosition (-0.15 -0.30 0), InitialDirection (0 0.12 1), InitialSpeed (0 0 16), each
//     padded to 16 bytes, from the game's eye; its FiringFunctionData's RateOfFire 60 and ReloadTime 3.0 (at4shot.h's places: the class's vtable at its
//     start, the shot at +0x60, its RateOfFire at +0x120, its ReloadTime at +0x13C);
//   - its lock (LockingControllerData): LockTime 2.5, ReleaseTime 4.0, ReleaseOnNewTargetTime 1.0, SampleRate 0.06, HoldStillThreshold 10, RayLength
//     500, AcceptanceAngle 5, behind the pointer to its ZoomLevelLock array of two {OutlineTaggedDistance, LockType}: unzoomed LockNever, zoomed
//     LockOnRadar; its LockingWeaponData's FireOnlyWhenLockedOn True: it fires only locked, and the game locks only zoomed. A second controller (its
//     SecondaryLockingController: LockNever both, Sensitivity 8) has the same seven floats.
//   - LockType's numbers: the enum's names lie in bf3.exe's strings in the reverse of their order (LockTypeCount, LockNever, LockOnLaserPainted,
//     LockOnHeat, LockOnRadar, LockAlways), so LockAlways 0, LockOnRadar 1, LockOnHeat 2, LockOnLaserPainted 3, LockNever 4, LockTypeCount 5. Borne
//     out by the Stinger's, read in this game (docs/research/other-guns.md): unzoomed 5 (LockTypeCount), zoomed 2 (LockOnHeat). Radar's 1 and Never's 4
//     are that order's, not read yet: the write takes only an array that reads {4, 1}, else it says what it read and writes nothing.
// The VR player never zooms: so, as the Stinger's, the unzoomed slot is given the zoomed one's type while the Javelin is in the hands (LockWord), and
// put back once it's out of them for half a second or the word is turned off (nothing of the mod's left in the game's data: a marine's Javelin shares
// the data). Its shot's start is made the tube's front opening each frame while a hand holds it, as the AT4's and the Stinger's, and put back half a
// second after the last write, whatever the words say then (skin.cpp's RestoreJavelinShot, the AT4's rule). Its data is looked for once each stretch in
// the hands (Seek: a stretch begins afresh after kFreshMs out of them or at a new life, when a load may have moved it).
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "at4shot.h"

namespace javelin {

// ---- The mesh ----
constexpr uint32_t kGlassCount = 72, kGlassStart = 0;      // the two lenses (Solid_Glass)
constexpr uint32_t kBody = 22698, kBodyStart = 72;         // the colour pass
constexpr uint32_t kDepth = 22770;                         // the depth pass (from 22770: as many indices in as it has)
constexpr int kFrameBone = 0;                              // its only bone (skeleton bone 1, Wep_Root)
constexpr int kSkeletonBone = 1;                           // the MeshSet's bone list of all three sections: {1}
constexpr const char* kShape = "javelin";                  // skin.cpp's HeldKind::shape, gunprofile.h's name row
constexpr const char* kBlueprint = "Weapons/FGM148/FGM148_SP";
constexpr const char* kMesh = "weapons/fgm148/fgm148_sp_1p_mesh";
constexpr int kKitSlot = 5;                                // the pickup's and the kit's slot (UseJavelinLogic checks slot 5)

// The CLU's two lenses (the glass's rings; each dome's tip 3.4 and 7.3 mm out of its ring, away from the CLU).
constexpr float kEyepiece[3] = {0.1338f, -0.1069f, 0.4995f};   // 8 sides, 1.98 cm round
constexpr float kEyepieceRadius = 0.0198f;
constexpr float kObjective[3] = {0.1310f, -0.1032f, 0.8203f};  // 16 sides, 2.74 cm round
constexpr float kObjectiveRadius = 0.0274f;
constexpr float kEyecupBack = 0.48f;                           // z: the eyecup's back rim (where an eye at the sight stops)

// The tube: its axis through its front opening's middle, along the line its clean rings' middles fit (least-squares circles across it, each
// round to 0.5 mm; their middles within 2.8 mm of the line, the rear end cap's 2.7), its front opening (the missile's way out) and its rear end cap.
constexpr float kTubeAxisPoint[3] = {-0.0038f, 0.1259f, 0.8653f};
constexpr float kTubeAxis[3] = {-0.00042f, 0.25762f, 0.96625f};  // 14.93 degrees above z
constexpr float kMuzzle[3] = {-0.0038f, 0.1259f, 0.8653f};      // the front opening's middle (its rim 6.8 to 8.4 cm round)
constexpr float kRear[3] = {-0.0026f, -0.2228f, -0.4495f};      // the rear end cap's middle (12.3 cm round): the back blast
constexpr float kTubeRadius = 0.081f;

// The handgrips (their middles, 3.6 to 4.4 cm below the CLU's body), and the stand-in palms: each 2 cm behind its grip's middle (a hand's palm round
// a grip it holds from behind). Never the hold: the launcher drawn in the right hand on these until the game's own rest is learned in play.
constexpr float kRightGrip[3] = {0.0554f, -0.2258f, 0.6349f};
constexpr float kLeftGrip[3] = {0.2196f, -0.2190f, 0.6265f};
constexpr float kStandInRightPalm[3] = {0.0554f, -0.2258f, 0.6149f};
constexpr float kStandInLeftPalm[3] = {0.2196f, -0.2190f, 0.6065f};
constexpr bool kPalmsMeasured = false;  // UNMEASURED: learned in play (HeldKind::palmsLearned)
constexpr bool kEyeMeasured = false;    // UNMEASURED: no zoomed eye (HeldKind::eyeUnmeasured)

// The CLU's line: its angles (degrees: below z, right of z toward -x, as HeldKind::up and ::right, gunprofile::SightsTurn have them) and that line at
// the muzzle's z. Worked out from the two lenses, javelintest j1 holds them to the lenses.
constexpr float kCluUp = -0.66f;    // the line lies 0.66 degrees ABOVE z
constexpr float kCluRight = 0.50f;  // ... and 0.50 degrees right of it
constexpr float kCluSights[3] = {0.1306f, -0.1027f, 0.8653f};
constexpr float kTubeAboveSights = 14.27f;  // degrees the tube points above the CLU's line (14.93 + -0.66)
// The tube's axis as a line of sights: 14.93 degrees above z, 0.02 right of it, through its front opening's middle (javelintest j1 holds them to
// kTubeAxis).
constexpr float kTubeUp = -14.93f;
constexpr float kTubeRight = 0.025f;
constexpr float kTubeSights[3] = {-0.0038f, 0.1259f, 0.8653f};
// The held Javelin's aim line (HeldKind::up, ::right, ::sights: what the game aims, and so locks, along), a choice (the review of 2026-12-09), live
// since 2026-12-11: the CLU's line while its eyepiece shows the CLU's own picture (CluOn below: the line through the picture's middle, so what's in its
// middle is what the lock looks at); the tube's axis otherwise, as before (these three, the row's), since a VR player with no picture in the CLU can only
// point the tube he sees (along the CLU's line the aim would sit 14.3 degrees below the tube, far outside the lock's 5-degree cone). skin.cpp's
// HeldUp, RowRight and RowSights choose between the two each frame.
constexpr float kUp = kTubeUp;
constexpr float kRight = kTubeRight;
constexpr float kSights[3] = {kTubeSights[0], kTubeSights[1], kTubeSights[2]};

// ---- The CLU's own picture (weapon.txt "cluscope"; docs/research/javelin.md section 11) ----
// While the Javelin is held (javelinbyhand), the CLU's eyepiece shows the second renderer's own picture (scopeview.cpp) on the game's own glass draw
// (kGlassCount at kGlassStart: the eyepiece's 8-sided ring, kEyepiece, kEyepieceRadius), along the CLU's line, magnified as the game's own Javelin view.
// Its power, as every other scope's is found: FGM148_SP's AimingController (Aim_NoAssist_AT) zooms to its ZoomLevel DefaultATSights, FieldOfView 40
// (AllowFieldOfViewScaling False, no modifiers), from the unzoomed 55 (its RenderFov, the game's view): tan(27.5) / tan(20) = 1.43. (The ACOG's 4_0xZoom
// FieldOfView 17.2 gives its 3.44, the Mk11's 8_0xZoom 8.7 its 6.84, the M98B's 12_0xZoom 5.8 its 10.28: the same rule.) Its ZoomRenderFov 12 is the
// first-person weapon pass's field of view while zoomed (the zoomed CLU model, fgm148_scopezoom_1p_mesh, filling the view), not the world's: the "about
// 4.9x" (tan(27.5) / tan(6)) an earlier note took from it was that misreading.
constexpr float kUnzoomedFov = 55.0f;  // degrees: FGM148_SP's RenderFov
constexpr float kCluFov = 40.0f;       // degrees: its zoom level DefaultATSights's FieldOfView
constexpr float kCluPower = 1.4302f;   // tan(kUnzoomedFov / 2) / tan(kCluFov / 2): javelintest j11 holds it to them
// The CLU's own reticle is drawn by its zoomed model's HUD material (Weapons/FGM148/FGM148_HUD, a shader graph with no texture) on a plane of that
// model, not from the game's sheet of scope markings the other scopes' marks are taken from: so its glass carries plain marks of the mod's own
// (clumarks.h). Its lock's progress isn't read (kLockFieldsMeasured below): nothing of the lock is drawn on the glass, the game's own tones tell it.
// The rule, each frame: the Javelin's row on (byHand: "javelinbyhand"), its picture not turned off (cluScope: weapon.txt "cluscope", -1 with no line,
// on whenever the row is; "cluscope 0" off), and the magnifying on (scopePower over 1: "scopepower 0" turns every held sight's lens off). Then the
// lens is drawn and the aim goes along the CLU's line; else neither, and the aim is the tube's, exactly as before.
inline bool CluOn(int cluScope, bool byHand, float scopePower) { return byHand && cluScope != 0 && scopePower > 1.0f; }
// The CLU's lens on the Javelin's frame (3x4, rows "rotation | translation" as the mod's matrices): its axes (columns: x, y, z) the rows of
// gunprofile::SightsTurn(kCluUp, kCluRight), the frame whose z is the CLU's line (at4shot::SightsLineOnFrame's), so its z goes along the aim once the
// hands turn the gun by the CLU's line; its origin the eyepiece's middle. skin.cpp puts it on the frame's bone for the lens and its window.
inline void CluFrame(float out[12]) {
    const float u = kCluUp * 3.14159265f / 180.0f, a = kCluRight * 3.14159265f / 180.0f;
    const float x[3] = {std::cos(a), 0.0f, std::sin(a)};
    const float y[3] = {-std::sin(u) * std::sin(a), std::cos(u), std::sin(u) * std::cos(a)};
    const float z[3] = {-std::cos(u) * std::sin(a), -std::sin(u), std::cos(u) * std::cos(a)};
    for (int i = 0; i < 3; ++i) {
        out[i * 4] = x[i];
        out[i * 4 + 1] = y[i];
        out[i * 4 + 2] = z[i];
        out[i * 4 + 3] = kEyepiece[i];
    }
}

// The point the left hand's places are mirrored across (gunprofile.h's handgrips): the CLU's middle between its grips.
constexpr float kGripsMiddleX = 0.1375f;

// The derived points within kSights's distance of the lenses' line, for the tests: a point at z on the CLU's line.
inline void SightLineAt(float z, float out[3]) {
    const float t = (z - kEyepiece[2]) / (kObjective[2] - kEyepiece[2]);
    for (int k = 0; k < 3; ++k)
        out[k] = kEyepiece[k] + (kObjective[k] - kEyepiece[k]) * t;
}

// ---- Its shot (the FiringFunctionData's ShotConfigData: 11 floats, the start, a pad, the direction, a pad, the speed) ----
constexpr float kStart[3] = {-0.15f, -0.30f, 0.0f};
constexpr float kDirection[3] = {0.0f, 0.12f, 1.0f};
constexpr float kSpeed = 16.0f;
constexpr float kRate = 60.0f, kReload = 3.0f;  // its FiringFunctionData's RateOfFire and ReloadTime (to the bit: 42700000, 40400000)

// The shot at there as its data has it (the direction and speed), its start the data's or the last written there (last; null: the data's alone).
inline bool ShotOurs(const float* there, const float* last) {
    const bool start = std::fabs(there[0] - kStart[0]) < 1e-4f && std::fabs(there[1] - kStart[1]) < 1e-4f && there[2] == 0.0f;
    return there[4] == 0.0f && std::fabs(there[5] - kDirection[1]) < 1e-4f && there[6] == 1.0f && there[8] == 0.0f && there[9] == 0.0f &&
           there[10] == kSpeed && (start || (last && std::memcmp(there, last, 3 * sizeof(float)) == 0));
}

// The FiringFunctionData whose first at4shot::kFiringBytes are at firing: the Javelin's own (the class's vtable, its RateOfFire and ReloadTime to the
// bit) with its shot as ShotOurs has it.
inline bool FiringOurs(const uint8_t* firing, const float* last) {
    uint32_t vtable = 0;
    float rate = 0.0f, reload = 0.0f, shot[11];
    std::memcpy(&vtable, firing, sizeof(vtable));
    std::memcpy(&rate, firing + at4shot::kRateAt, sizeof(rate));
    std::memcpy(&reload, firing + at4shot::kReloadAt, sizeof(reload));
    std::memcpy(shot, firing + at4shot::kShotAt, sizeof(shot));
    return vtable == at4shot::kFiringVtable && rate == kRate && reload == kReload && ShotOurs(shot, last);
}

// A start the writer may put there: a point within reach of the eye (the drawn tube's opening from the game's eye, metres; the AT4's bound).
inline bool StartFits(const float* start) {
    if (!start)
        return false;
    for (int k = 0; k < 3; ++k)
        if (!(std::fabs(start[k]) <= 1e30f))
            return false;
    return std::sqrt(start[0] * start[0] + start[1] * start[1] + start[2] * start[2]) < 3.0f;
}

// ---- Its lock ----
enum LockType : uint32_t { kLockAlways = 0, kLockOnRadar = 1, kLockOnHeat = 2, kLockOnLaserPainted = 3, kLockNever = 4, kLockTypeCount = 5 };
// The seven floats of its LockingControllerData in a row as the game has them (LockTime, ReleaseTime, ReleaseOnNewTargetTime, SampleRate,
// HoldStillThreshold, RayLength, AcceptanceAngle), the pointer to its ZoomLevelLock array just before them (the Stinger's layout, read in this game).
constexpr float kLock[7] = {2.5f, 4.0f, 1.0f, 0.06f, 10.0f, 500.0f, 5.0f};
inline bool LockFloats(const float* at) {
    return at[0] == kLock[0] && at[1] == kLock[1] && at[2] == kLock[2] && std::fabs(at[3] - kLock[3]) < 1e-4f && at[4] == kLock[4] && at[5] == kLock[5] &&
           at[6] == kLock[6];
}
// Its ZoomLevelLock array as read from 4 bytes before it: its count, then two {OutlineTaggedDistance, LockType}.
struct ZoomLocks {
    uint32_t count = 0;
    float distance0 = 0.0f;
    uint32_t type0 = 0;
    float distance1 = 0.0f;
    uint32_t type1 = 0;
};
static_assert(sizeof(ZoomLocks) == 20, "its count and two entries, as the game lays them out");
// What the unzoomed slot is to be given (LockWord): the array is the Javelin's own controller's as its data has it ({LockNever, LockOnRadar}: kWrite),
// already given ({LockOnRadar, LockOnRadar}: kAlready), its secondary controller's ({LockNever, LockNever}: kSecondary, never touched), or none of those
// (kNotOurs: another's, or the enum isn't as read from the strings: said, nothing written).
enum class Lock : int { kNotOurs = 0, kWrite = 1, kAlready = 2, kSecondary = 3 };
inline Lock LockWord(const ZoomLocks& z) {
    if (z.count != 2 || z.distance0 != 0.0f || z.distance1 != 0.0f)
        return Lock::kNotOurs;
    if (z.type0 == kLockNever && z.type1 == kLockOnRadar)
        return Lock::kWrite;
    if (z.type0 == kLockOnRadar && z.type1 == kLockOnRadar)
        return Lock::kAlready;
    if (z.type0 == kLockNever && z.type1 == kLockNever)
        return Lock::kSecondary;
    return Lock::kNotOurs;
}
// Putting it back (Restore): only an array the mod gave ({LockOnRadar, LockOnRadar}) goes back to {LockNever, LockOnRadar}.
inline bool LockPutBack(const ZoomLocks& z) {
    return LockWord(z) == Lock::kAlready;
}
// The give's bookkeeping (skin.cpp's g_javelinLocksGiven), from how many arrays the give wrote and how many it still knows after it (each one it read as
// its own, written or given already): the count given; none given but some still known (each read as given already): -1, not read again till put back
// or a look keeps another; none known any more (each gone, or not its data's now: a load moved it): 0, so the array a look keeps next is given.
inline int GivenAfter(int written, int keptAfter) {
    return written > 0 ? written : keptAfter > 0 ? -1 : 0;
}

// ---- When: the lock and the start the mod's, or the game's own ----
// weapon.txt: "javelinbyhand 1" the Javelin held in the hands (the row; on without the line since 0.1.24, kByHandByDefault); "javelinbyhand 0" the
// game's own Javelin, as before it; "javelinlock 1" its lock by the held launcher's aim with no zoom, whether the mod holds it or the game draws it;
// "javelinlock 0" never; no "javelinlock" line: as javelinbyhand.
// On for every player since 0.1.24: the owner's try of 2026-12-11 23:36 in Guillotine's plaza, held by hand and aimed through its CLU's own picture
// (section 11 of docs/research/javelin.md), locked, fired and hit a T-90 ("It hit"); his run of 2026-12-09 had locked and hit by the tube.
inline constexpr bool kByHandByDefault = true;
inline bool LockOn(int lockLine, bool byHand) {
    return lockLine > 0 || (lockLine < 0 && byHand);
}
// The lock's want: the Javelin is in the hands this frame (held by the mod, its row drawn in a hand; or the game's own current weapon by its name, its
// slot's blueprint FGM148_SP: the game drawing it, the mod not) and its lock is the mod's (LockOn). Given while it is; once it hasn't been in the hands
// for kPutBackMs, or at once when the lock's word is turned off, put back. (The start's writes aren't this: they're put back kPutBackMs after the last
// one, whatever the words, skin.cpp's RestoreJavelinShot.)
constexpr unsigned kPutBackMs = 500;
struct When {
    bool wantedBefore = false;  // the lock was the mod's (given) since it was last put back
    unsigned long long lastInHands = 0;  // ms
};
enum class Step : int { kNothing = 0, kWant = 1, kPutBack = 2 };
inline Step Next(When& w, bool on, bool inHands, unsigned long long now) {
    if (on && inHands) {
        w.lastInHands = now;
        w.wantedBefore = true;
        return Step::kWant;
    }
    if (w.wantedBefore && (!on || now - w.lastInHands >= kPutBackMs)) {
        w.wantedBefore = false;
        return Step::kPutBack;
    }
    return Step::kNothing;
}

// The slot's gun by its blueprint's name: the Javelin's (FGM148_SP, or the multiplayer FGM148: either data's numbers are the same), in any case.
inline bool IsJavelinName(const char* name) {
    if (!name)
        return false;
    const char* want = "weapons/fgm148/fgm148";
    size_t i = 0;
    for (; want[i]; ++i) {
        char c = name[i];
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
        if (c != want[i])
            return false;
    }
    return name[i] == 0 || ((name[i] == '_' || name[i] == '/') && (name[i + 1] == 'S' || name[i + 1] == 's') && (name[i + 2] == 'P' || name[i + 2] == 'p') &&
                            name[i + 3] == 0);
}

// ---- When its data is looked for (skin.cpp's FindJavelin: a walk of all of the game's memory, 0.6 to 1.1 s of a core) ----
// Wanted while its lock is (Next's kWant) or while the mod holds it (the start's writer needs its places whatever the lock's words). A stretch of
// wanting begins afresh at the first want, after kFreshMs without one, or in a new life (a death, a checkpoint loaded: a load may have put its data
// elsewhere, or other things where it was): what was known is forgotten then (after what was written there is put back) and looked for again. Within
// a stretch it's looked for once; again only once everything that look kept has gone (each read of it failed, or read as no Javelin's), and at most
// once in kFreshMs. A look that kept nothing, or only arrays it refused, isn't made again in that stretch: the same walk finds the same (the review of
// 2026-12-02: a refused lock walked all memory every 15 s while held).
constexpr unsigned kFreshMs = 15000;
struct Seek {
    unsigned long long lastWanted = 0;  // ms; 0 never wanted
    unsigned life = 0;                  // the life it was last wanted in (ammo::LifeSerial)
    unsigned long long lookedAt = 0;    // ms: this stretch's last look began; 0 none yet
};
struct SeekStep {
    bool forget = false;  // a new stretch: what's known put back and forgotten (before the look)
    bool look = false;    // look for it now (the scan started: one at a time)
};
// known: anything of it known now (a start's place or a lock's array); foundBefore: the stretch's last look kept something; busy: another scan runs
// (the look waits for it: one at a time).
inline SeekStep SeekNext(Seek& s, bool wanted, unsigned life, unsigned long long now, bool known, bool foundBefore, bool busy) {
    SeekStep out;
    if (!wanted)
        return out;
    if (!s.lastWanted || now - s.lastWanted >= kFreshMs || life != s.life) {
        out.forget = true;
        s.lookedAt = 0;
    }
    s.lastWanted = now ? now : 1;
    s.life = life;
    if (busy)
        return out;
    if (!s.lookedAt || (foundBefore && !known && now - s.lookedAt >= kFreshMs)) {
        s.lookedAt = now ? now : 1;
        out.look = true;
    }
    return out;
}

// ---- The lock by the tube (the owner, 2026-12-09, at Guillotine's plaza; docs/research/javelin.md section 8) ----
// The game locks along its weapon camera: the look the mod writes (xr_runtime.cpp's aim block: free hands' gun, the right controller alone or steered
// by both hands, or the head). So the no-zoom lock the mod gives (Next's kWant) is wanted only while that look is the tube's line, and the game never
// locks on anything the player isn't pointing the tube at. It isn't while:
//   kNotHeld    no hand holds it (free hands' own: it lies on the ground, or it's put away; their aim then eases to the head);
//   kHeadAim    the look is the head's (the right controller not tracked, or controller aim off), not a hand's;
//   kPastLimit  the tube lies past the aim's limit of where the head faces (max_aim_offset, 30): the game aims at the limit's edge, not along it;
//   kNotWritten no look written (a cutscene, a gun's seat, the look angles not found or lost): the game aims by its own facing.
// kNotHeld and kPastLimit withhold the lock at once (kPastLimit past kPastMargin inside the limit, 27 of 30, either axis; given back only within
// kBackMargin inside it, 25: a band, no flicker at its edge); kHeadAim and kNotWritten only once they have lasted kTubeSlowMs (a 181 ms frame in the
// owner's tank fight leaves the last write more than 100 ms old, and a controller's tracking drops a few frames now and then: neither withholds, since
// each withhold may start the game's 2.5 s over: the review of 2026-12-09). Given back after kTubeBackMs with none. Nothing known of the aim (no note
// within kTubeStaleMs: head tracking off): the lock as it is.
enum class TubeOff : int { kNone = 0, kNotHeld = 1, kHeadAim = 2, kPastLimit = 3, kNotWritten = 4 };
struct TubeIn {
    bool known = false;    // the aim's source noted lately (aim::LastSource within kTubeStaleMs)
    bool held = true;      // a hand holds it (hands::HoldsGun: true whenever free hands are dormant, so the game's own Javelin at the right controller)
    bool handAim = true;   // the look is a hand's aim on it (free hands', the right controller's alone or steered by both hands), not the head's
    bool written = true;   // the look is meant to be written (no cutscene, no gun's seat) and was lately (aim::LastWritten)
    bool wasPast = false;  // withheld for kPastLimit now (the band)
    float rightDeg = 0.0f, upDeg = 0.0f;  // the hand's aim off where the aim's limit faces, before the limit (aim::Sourced)
    float limitDeg = 30.0f;               // that limit
};
constexpr float kPastMargin = 3.0f, kBackMargin = 5.0f;
constexpr unsigned kTubeBackMs = 250, kTubeSlowMs = 400, kTubeStaleMs = 200;
inline TubeOff TubeNow(const TubeIn& in) {
    if (!in.known)
        return TubeOff::kNone;
    if (!in.held)
        return TubeOff::kNotHeld;
    if (!in.written)
        return TubeOff::kNotWritten;
    if (!in.handAim)
        return TubeOff::kHeadAim;
    const float edge = in.limitDeg - (in.wasPast ? kBackMargin : kPastMargin);
    return std::fabs(in.rightDeg) > edge || std::fabs(in.upDeg) > edge ? TubeOff::kPastLimit : TubeOff::kNone;
}
inline bool TubeSlow(TubeOff off) {
    return off == TubeOff::kHeadAim || off == TubeOff::kNotWritten;
}
struct Tube {
    TubeOff off = TubeOff::kNone;       // why it's withheld now (kNone: given)
    TubeOff seen = TubeOff::kNone;      // the last frame's reason
    unsigned long long seenSince = 0;   // ... seen since (ms; the slow ones as one: kHeadAim then kNotWritten one stretch)
    unsigned long long clearSince = 0;  // none seen since (ms) while withheld; 0 none
    unsigned long long withheldAt = 0;  // when it was last withheld (ms; 0 never)
    unsigned long long givenAt = 0;     // when it was last given back (ms; 0 never: given since the stretch began)
};
// This frame's step, now: this frame's TubeNow. True while the lock is given by the tube.
inline bool TubeNext(Tube& t, TubeOff now, unsigned long long ms) {
    if (now != TubeOff::kNone) {
        if (now != t.seen && !(TubeSlow(now) && TubeSlow(t.seen)))
            t.seenSince = ms;
        t.seen = now;
        t.clearSince = 0;
        if (t.off != TubeOff::kNone) {
            t.off = now;  // (withheld already: its reason as it is now)
        } else if (!TubeSlow(now) || ms - t.seenSince >= kTubeSlowMs) {
            t.off = now;
            t.withheldAt = ms ? ms : 1;
        }
        return t.off == TubeOff::kNone;
    }
    t.seen = TubeOff::kNone;
    if (t.off == TubeOff::kNone)
        return true;
    if (!t.clearSince)
        t.clearSince = ms ? ms : 1;
    if (ms - t.clearSince < kTubeBackMs)
        return false;
    t.off = TubeOff::kNone;
    t.clearSince = 0;
    t.givenAt = ms ? ms : 1;
    return true;
}
inline const char* TubeWords(TubeOff off) {
    switch (off) {
    case TubeOff::kNotHeld: return "no hand holds it (it lies on the ground, or it's put away)";
    case TubeOff::kHeadAim: return "the aim is the head's (no hand's aim: the right controller not tracked, or controller aim off)";
    case TubeOff::kPastLimit: return "the tube past the aim's limit of where the head looks: the game would aim at the limit's edge";
    case TubeOff::kNotWritten:
        return "no look written (a scripted turn, a cutscene, a gun's seat, or the look angles not found): the game aims by its own facing";
    default: return "nothing";
    }
}
// Its words with kPastLimit's numbers, the axis further out ("the tube 34 degrees right of where the head looks, past the aim's limit (27 of 30): the
// game would aim at the limit's edge").
inline void TubeLine(TubeOff off, float rightDeg, float upDeg, float limitDeg, char* out, size_t size) {
    if (!out || !size)
        return;
    if (off != TubeOff::kPastLimit) {
        std::snprintf(out, size, "%s", TubeWords(off));
        return;
    }
    const bool side = std::fabs(rightDeg) >= std::fabs(upDeg);
    const float v = side ? rightDeg : upDeg;
    std::snprintf(out, size, "the tube %.0f degrees %s where the head looks, past the aim's limit (%.0f of %.0f): the game would aim at the limit's edge",
                  std::fabs(v), side ? (v >= 0.0f ? "right of" : "left of") : (v >= 0.0f ? "above" : "below"), limitDeg - kPastMargin, limitDeg);
}

// ---- Its launches and the trigger's presses (log lines only: skin.cpp's JavelinFrame) ----
// The game's own count of the slot it's in (ammo::LoadedInSlot) dropping from 1 to 0 within one life (ammo::LifeSerial) and with no count the mod wrote
// meanwhile (ammo::CountWrites) is one launch: its AlwaysAutoReload fills it again, so each drop is one. A load, a refill (0 to 1) or the mod's own
// write is none. A press of the game's Fire (qtewatch::FireDown rising) with a round in it is said; so is no launch within kNoLaunchMs of the last press.
// The game's own time from a press to its launch is unmeasured (the review of 2026-12-09: its Fire await ended 1.2 to 1.5 s after the presses it took),
// so presses and launches are said apart, unpaired, and the window is the runbook's to set (docs/research/javelin.md). Never a shot of the mod's.
constexpr unsigned kNoLaunchMs = 2000;
struct Shots {
    int loaded = -1;                 // the count last frame (-1 none read)
    unsigned life = 0, writes = 0;   // ammo::LifeSerial, ammo::CountWrites last frame
    bool fire = false;               // the game's Fire down last frame
    unsigned long long pressAt = 0;  // the last press with a round in it, no launch yet (ms; 0 none)
};
struct ShotsOut {
    bool launched = false;          // a launch this frame
    unsigned long long sincePress = 0;  // ... that long after the last press (ms; 0 none awaited)
    bool pressed = false;           // a press of Fire with a round in it this frame
    bool noLaunch = false;          // no launch within kNoLaunchMs of the last press (said once)
};
inline ShotsOut ShotsNext(Shots& s, bool read, int loaded, unsigned life, unsigned writes, bool fireRead, bool fire, unsigned long long now) {
    ShotsOut out;
    if (life != s.life)
        s.pressAt = 0;  // (a new life: nothing awaited)
    if (read && s.loaded == 1 && loaded == 0 && life == s.life && writes == s.writes) {
        out.launched = true;
        out.sincePress = s.pressAt ? now - s.pressAt : 0;
        s.pressAt = 0;
    }
    const bool down = fireRead && fire;
    if (down && !s.fire && read && loaded >= 1) {
        out.pressed = true;
        s.pressAt = now ? now : 1;
    } else if (s.pressAt && now - s.pressAt >= kNoLaunchMs) {
        out.noLaunch = true;
        s.pressAt = 0;
    }
    s.fire = down;
    s.loaded = read ? loaded : -1;
    s.life = life;
    s.writes = writes;
    return out;
}

// ---- The game's objects named by their type, guarded (the lock watch: the AMD rule) ----
// A heap page is read only if VirtualQuery shows it committed (MEM_COMMIT 0x1000), private (MEM_PRIVATE 0x20000) and exactly read-write
// (PAGE_READWRITE 0x04: no write-combine, no-cache or guard flag with it), so never what the game mapped for the graphics card (AMD's slow reads: the
// FOV scan was 1400 times slower on an RX 7900 XT). A vtable, its getType's code and its ClassInfo only inside bf3.exe's image (the code inside its
// executable sections); its ClassInfoData and the name's text in the image or on a page HeapPage passes (the review of 2026-12-09).
constexpr bool HeapPage(unsigned long state, unsigned long type, unsigned long protect) {
    return state == 0x1000 && type == 0x20000 && protect == 0x04;
}
struct Image {
    uint32_t begin = 0, end = 0;   // bf3.exe's image [begin, end)
    uint32_t code[8][2] = {};      // its executable sections [begin, end)
    int codeCount = 0;
    bool Holds(uint32_t at, uint32_t n) const {
        return n && at >= begin && at < end && n <= end - at;
    }
    bool Code(uint32_t at, uint32_t n) const {
        for (int i = 0; i < codeCount && i < 8; ++i)
            if (n && at >= code[i][0] && at < code[i][1] && n <= code[i][1] - at)
                return true;
        return false;
    }
};
// reader.Heap(at, out, n): heap memory, read only where every page it touches passes HeapPage (the reader's own cache of VirtualQuery); reader.Image(at,
// out, n): memory inside the image (asked only after Holds here). The type's name poseread::TypeNamed's chain gives (vtable, getType's "mov eax,
// <ClassInfo>; ret", the ClassInfo's data, its name), into out (letters, digits and '_', at most size - 1); false if any step fails.
template <class Reader>
bool TypeNameOf(const Reader& r, const Image& image, uint32_t object, char* out, size_t size) {
    if (!out || size < 2)
        return false;
    out[0] = 0;
    uint32_t vtable = 0, getType = 0, info = 0, data = 0, text = 0;
    uint8_t code[6] = {};
    if (!r.Heap(object, &vtable, 4) || !image.Holds(vtable, 4) || !r.Image(vtable, &getType, 4) || !image.Code(getType, 6) || !r.Image(getType, code, 6) ||
        code[0] != 0xB8 || code[5] != 0xC3)
        return false;
    std::memcpy(&info, code + 1, 4);
    if (!image.Holds(info, 4) || !r.Image(info, &data, 4))
        return false;
    const auto any = [&](uint32_t at, void* to, uint32_t n) { return image.Holds(at, n) ? r.Image(at, to, n) : r.Heap(at, to, n); };
    if (!any(data, &text, 4))
        return false;
    char got[64] = {};
    const uint32_t most = static_cast<uint32_t>((size < sizeof(got) ? size : sizeof(got)) - 1);  // its letters at most; its end after them
    const uint32_t toPage = 0x1000u - (text & 0xFFFu), first = most + 1 < toPage ? most + 1 : toPage;  // (never across a page it may not read)
    if (!any(text, got, first))
        return false;
    if (first < most + 1 && !std::memchr(got, 0, first) && !any(text + first, got + first, most + 1 - first))
        return false;
    uint32_t len = 0;
    while (len <= most && got[len])
        ++len;
    if (!len || len > most)
        return false;
    for (uint32_t i = 0; i < len; ++i) {
        const char c = got[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_' || (i && c >= '0' && c <= '9')))
            return false;
    }
    std::memcpy(out, got, len);
    out[len] = 0;
    return true;
}
// Its lock data's own object (D) from the word before its seven floats (skin.cpp's FindJavelin: the ZoomLevelLock pointer's place): the nearest word at
// or below it, within kDataBack bytes, that TypeNameOf names "LockingControllerData" (the object's header size is unmeasured). 0 none.
constexpr uint32_t kDataBack = 0x20;
template <class Reader>
uint32_t LockDataAt(const Reader& r, const Image& image, uint32_t before) {
    char name[64];
    for (uint32_t back = 0; back <= kDataBack && back <= before; back += 4)
        if (TypeNameOf(r, image, before - back, name, sizeof(name)) && std::strcmp(name, "LockingControllerData") == 0)
            return before - back;
    return 0;
}
// A word equal to D found at hit (the holders' walk): the object that holds it, the nearest word at or below hit, within kHolderBack bytes, that
// TypeNameOf names (any type), its name into out. 0 none.
constexpr uint32_t kHolderBack = 0x100;
template <class Reader>
uint32_t HolderOf(const Reader& r, const Image& image, uint32_t hit, char* out, size_t size) {
    for (uint32_t back = 0; back <= kHolderBack && back <= hit; back += 4)
        if (TypeNameOf(r, image, hit - back, out, size))
            return hit - back;
    return 0;
}
// The watch's window of a holder (bytes from its start): to D's word and 0x40 past it, at least 0x100, at most 0x200 (the review of 2026-12-09: D's word
// can lie past the first 0x80 bytes).
inline uint32_t WatchBytes(uint32_t holder, uint32_t dWord) {
    const uint32_t to = dWord >= holder ? dWord - holder + 0x40 : 0;
    return to < 0x100 ? 0x100 : to > 0x200 ? 0x200 : to;
}

// ---- Its lock gained and lost: the live controller's fields (M1 measures them in play: docs/research/javelin.md section 8) ----
// UNMEASURED: nothing is decoded while kLockFieldsMeasured is false (Decode says none). M1's watch (weapon.txt "javelinlockwatch 1") fills them: the
// holder type that is the player's live lock (kLockerType, reached from the player's own slot-5 weapon), its lock's progress (a float at kLockProgressAt,
// full at kLockProgressFull), its target (a pointer at kLockTargetAt) and the place it locked on (three floats at kLockPlaceAt; -1: "how far not
// measured"). Set true only with M1's lines showing that holder "the player's" (Route 1's reach: every player's watch then finds it by Route 1 alone,
// RouteHolder, never the walk); its lines and tones are every player's from then (javelin.md 8.9, the flip's preconditions M1 and M2).
constexpr bool kLockFieldsMeasured = false;
constexpr const char* kLockerType = "";    // UNMEASURED
constexpr int kLockProgressAt = -1;        // UNMEASURED
constexpr float kLockProgressFull = 0.0f;  // UNMEASURED
constexpr int kLockTargetAt = -1;          // UNMEASURED
constexpr int kLockPlaceAt = -1;           // UNMEASURED
enum class LockState : int { kNone = 0, kLocking = 1, kLocked = 2 };
struct LockSeen {
    LockState state = LockState::kNone;
    uint32_t target = 0;
    float progress = 0.0f;
    bool havePlace = false;
    float place[3] = {};
};
// A holder's window (its bytes from its start, n of them) read as its lock: none, locking (progress above 0 with a target) or locked (progress at full
// with one). None while kLockFieldsMeasured is false, or with a field outside the window.
inline LockSeen Decode(const uint8_t* window, size_t n) {
    LockSeen s;
    if constexpr (!kLockFieldsMeasured || kLockProgressAt < 0 || kLockTargetAt < 0) {
        (void)window, (void)n;
        return s;
    } else {
        if (!window || static_cast<size_t>(kLockProgressAt) + 4 > n || static_cast<size_t>(kLockTargetAt) + 4 > n)
            return s;
        std::memcpy(&s.progress, window + kLockProgressAt, 4);
        std::memcpy(&s.target, window + kLockTargetAt, 4);
        if (kLockPlaceAt >= 0 && static_cast<size_t>(kLockPlaceAt) + 12 <= n) {
            std::memcpy(s.place, window + kLockPlaceAt, 12);
            s.havePlace = std::isfinite(s.place[0]) && std::isfinite(s.place[1]) && std::isfinite(s.place[2]);
        }
        if (!(s.progress > 0.0f) || !std::isfinite(s.progress) || !s.target)
            return LockSeen{};
        s.state = s.progress >= kLockProgressFull ? LockState::kLocked : LockState::kLocking;
        return s;
    }
}
// Its lines' events from one frame's LockSeen: locking (a new target, or none before), locked, lost (a target gone, or none now). (skin.cpp says them
// once measured on by default, with a budget of their own whatever the watch says: at most four a second, 600 a stretch; lost too as the Javelin leaves
// the hands mid-lock.)
enum class LockEvent : int { kNothing = 0, kLocking = 1, kLocked = 2, kLost = 3 };
struct LockTrack {
    LockState state = LockState::kNone;
    uint32_t target = 0;
    unsigned long long since = 0;  // its locking began (ms)
};
inline LockEvent LockNext(LockTrack& t, const LockSeen& s, unsigned long long now) {
    if (t.state != LockState::kNone && (s.state == LockState::kNone || s.target != t.target)) {
        t.state = LockState::kNone;  // (its target and since kept for the lost line; a new target's locking said at the next frame)
        return LockEvent::kLost;
    }
    if (s.state == LockState::kNone)
        return LockEvent::kNothing;
    if (t.state == LockState::kNone) {
        t.state = s.state;
        t.target = s.target;
        t.since = now ? now : 1;
        return s.state == LockState::kLocked ? LockEvent::kLocked : LockEvent::kLocking;
    }
    if (s.state == LockState::kLocked && t.state != LockState::kLocked) {
        t.state = LockState::kLocked;
        return LockEvent::kLocked;
    }
    return LockEvent::kNothing;
}

// ---- The player's own lock holder by Route 1 alone (once kLockFieldsMeasured, without "javelinlockwatch 1") ----
// The watch's walk of all the game's memory isn't for every player (a core's second once a stretch). Once the fields are measured the player's own live
// lock is looked for only where Route 1 reaches it (the walk's own rule for "the player's"): an object a word of his Javelin's weapon object points to
// (its first kRouteWeaponBytes), or one a word of such an object points to (its first kRouteInnerBytes), holding D's word within kHolderBack of its start
// with HolderOf naming that object (no typed object nearer the word). M1's lines say whether the player's holder is Route 1's ("the player's"); one
// that isn't needs a deeper route before kLockFieldsMeasured. Every read through the guarded reader (the AMD rule). Its holder's start (0 none), D's
// word in it and its type's name.
constexpr uint32_t kRouteWeaponBytes = 0x400, kRouteInnerBytes = 0x100;
template <class Reader>
uint32_t RouteHolder(const Reader& r, const Image& image, uint32_t weapon, uint32_t d, uint32_t& dWord, char* type, size_t size) {
    dWord = 0;
    if (type && size)
        type[0] = 0;
    uint32_t words[kRouteWeaponBytes / 4];
    if (!weapon || !d || !r.Heap(weapon, words, sizeof(words)))
        return 0;
    const auto pointer = [](uint32_t w) { return w >= 0x10000 && !(w & 3); };
    const auto holds = [&](uint32_t p) {
        uint32_t window[(kHolderBack + 4) / 4];
        if (!pointer(p) || !r.Heap(p, window, sizeof(window)))
            return false;
        for (uint32_t i = 0; i < (kHolderBack + 4) / 4; ++i) {
            char name[48];
            if (window[i] == d && HolderOf(r, image, p + i * 4, name, sizeof(name)) == p) {
                dWord = p + i * 4;
                if (type && size)
                    std::snprintf(type, size, "%s", name);
                return true;
            }
        }
        return false;
    };
    for (const uint32_t w : words)
        if (holds(w))
            return w;
    for (const uint32_t w : words) {
        uint32_t inner[kRouteInnerBytes / 4];
        if (!pointer(w) || !r.Heap(w, inner, sizeof(inner)))
            continue;
        for (const uint32_t v : inner)
            if (holds(v))
                return v;
    }
    return 0;
}

// ---- Telling the player: its lock tones (job 4; docs/research/javelin.md 8.5) ----
// The game's own (its sound graph, weapon_at_fgm148): missile_tracking_handheld_wave looped (LtForward) while LockAmount is above 0, then
// missile_locked_handheld_wave looped till released (LtRelease) once it's 1; both to its "Targeting System" output, loud only first person, no zoom gate
// in the sound data. Whether the game's code sends LockAmount with no zoom is unmeasured: M2 (javelin.md 8.7) records the game's sound through an
// unzoomed lock. Until then the mod plays none, as the game's own may play; measured silent, the mod plays the game's two waves at the lock's state
// (ToneNext) once M1's fields decode it (kLockFieldsMeasured): the flip of "javelinbyhand" waits for both (javelin.md 8.9).
struct ToneRow {
    const char* what;
    const char* from;
    bool measured;
    bool gamePlays;  // ... and the game plays its tones with no zoom (the mod's then never)
};
constexpr ToneRow kGameTones = {
    "whether the game plays its tracking and locked tones while javelinlock's lock locks the Javelin with no zoom",
    "M2: capture.exe recording the game's output through an unzoomed lock on a T-90 (javelin.md 8.8 R-4), cross-correlated with the two waves and "
    "aligned to the lock's lines; or the owner's word at a pause (\"did you hear beeping before it fired?\")",
    false, false};
// The mod's own tones: only with the lock decoded (M1) and the game measured silent with no zoom (M2).
constexpr bool kModTones = kLockFieldsMeasured && kGameTones.measured && !kGameTones.gamePlays;
// The waves as their chunks' headers give them (build\gamesounds\raw\sound_weapons_shared_content_targeting_missile_*_handheld_wave.sps, EA's stream
// header: XAS1, 48000 Hz, one channel, the sample count in the second word's low 29 bits): the tracking wave 6734 samples (140.3 ms: the game's loop,
// about 7 a second), the locked wave 1622 (33.8 ms, looped to a steady tone in the game). Read, not decoded or heard. The mod's clips (build\sounds\
// <name>.wav, made from the game's files by gamesounds.exe: two rows of its g_cuts, the waves whole, added with kModTones; javelintest j10 holds that).
constexpr const char* kToneTrackingClip = "tracking_fgm148";
constexpr const char* kToneLockedClip = "locked_fgm148";
constexpr const char* kToneTrackingWave = "sound/weapons/shared_content/targeting/missile_tracking_handheld_wave";
constexpr const char* kToneLockedWave = "sound/weapons/shared_content/targeting/missile_locked_handheld_wave";
constexpr unsigned kToneRate = 48000, kTrackingSamples = 6734, kLockedSamples = 1622;
constexpr unsigned kToneTrackingMs = (kTrackingSamples * 1000u + kToneRate - 1) / kToneRate;  // 141: the tracking clip again each time it ends
// What to play this frame: the tracking clip at once as locking begins and again every kToneTrackingMs while it lasts (each due time kToneTrackingMs on
// from the last, so the cadence holds whatever the frames: a play on the first frame at or past it; a gap longer than that starts afresh), the locked
// clip once as the lock is made (again only after it's lost or another target's locking began), nothing otherwise.
enum class Tone : int { kNone = 0, kTracking = 1, kLocked = 2 };
struct Tones {
    unsigned long long due = 0;  // the tracking clip's next play (ms; 0 none: not locking)
    bool lockedPlayed = false;   // the locked clip played for this lock
};
inline Tone ToneNext(Tones& t, LockState state, unsigned long long now) {
    if (state == LockState::kLocking) {
        t.lockedPlayed = false;
        if (t.due && now < t.due)
            return Tone::kNone;
        t.due = t.due && now - t.due < kToneTrackingMs ? t.due + kToneTrackingMs : now + kToneTrackingMs;
        return Tone::kTracking;
    }
    t.due = 0;
    if (state != LockState::kLocked) {
        t.lockedPlayed = false;
        return Tone::kNone;
    }
    if (t.lockedPlayed)
        return Tone::kNone;
    t.lockedPlayed = true;
    return Tone::kLocked;
}

}  // namespace javelin
