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

// The CLU's line as a held gun's sights: its angles (degrees: below z, right of z toward -x; HeldKind::up and ::right, gunprofile::SightsTurn) and
// that line at the muzzle's z (HeldKind::sights). Worked out from the two lenses, javelintest j2 holds them to the lenses.
constexpr float kUp = -0.66f;    // the line lies 0.66 degrees ABOVE z
constexpr float kRight = 0.50f;  // ... and 0.50 degrees right of it
constexpr float kSights[3] = {0.1306f, -0.1027f, 0.8653f};
constexpr float kTubeAboveSights = 14.27f;  // degrees the tube points above the CLU's line (14.93 + -0.66)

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
// weapon.txt: "javelinbyhand 1" the Javelin held in the hands (the row, off without the line); "javelinlock 1" its lock by the held launcher's aim with
// no zoom, whether the mod holds it or the game draws it; "javelinlock 0" never; no "javelinlock" line: as javelinbyhand.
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

}  // namespace javelin
