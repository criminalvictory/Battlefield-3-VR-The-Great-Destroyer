#pragma once
// The knife's stab by a real swing (THE KNIFE: docs/research/knife.md section 2.5; the owner, 2026-11-30: a regular knife swing hits and hurts the
// enemy through the game's own melee). With the knife or the machete the game's weapon, a fast swing of the hand that has the knife is one swing,
// whatever its direction (a stab, a slash, a chop) but back toward the body (a stab's return). What a swing then presses is knifeprompt.h's: the game's
// own knife attack, its Fire, tapped once (Weapons/Knife/Knife.txt: FireInputAction EIAFire, an instant hit 0.3 s in, 100 damage, 175 a minute; the
// soldier's own melee picks a takedown when an enemy is in its reach: Characters/Shared/AnimationConfig/MeleeCommonSettings.txt, 2.7 m), or at a
// prompt on Fire (Uprising's stab, Night Shift's stealth kill) the prompt's tap as a grip's.
//
// A swing, from the runtime's own speed of the controller (XrSpaceVelocity: input::HandVelocity, as loose.h's throws take it) and its place, tuned for
// a player sitting (every test so far seated: the owner's), each number a guess until a recording measures it (kniferows.h's row "a swing's speed that
// is a stab", the runbook's measuring session in docs/research/knife.md):
//   - fast: the controller at least kOn (2.0 m/s; weapon.txt "knifeswing 2 2.4" sets it, kOnLeast to kOnMost). A seated forearm slash or stab peaks
//     at about 2.5-4 m/s at the grip; reaching, turning a hand over, settling it on the lap stay near 1 m/s and under 1.5;
//   - a real move, not a jolt of the tracking: the grip moved at least kTravel in a straight line over the last kLookBackMs, each of those frames seen
//     and none a jump of more than kJump;
//   - not back toward the body: its way within kBackDegrees of the body's backward (its heading's opposite, level) is a stab's return (taken out only
//     with the body known);
//   - not into the knife's holster: with the knife's place on (knifehip.h, weapon.txt "knifehip", on by default: the left rib cage since 2026-12-09,
//     the left hip before; the names below keep "hip"), a way within kHipDegrees of the way from the hand to its middle, the hand within kHipNear of
//     it, is the reach that puts the knife back (from out at the side or the other hand across; from in front the way is mostly back toward the body
//     already, a stab's return; the review of 1863003);
//   - once a swing: then nothing till the hand has been under kRearmShare of kOn for kQuietMs (the turn at a stab's end, a slash's follow-through,
//     the return are the same swing), and never within kGapMs of the last swing that pressed (the knife's own pace, 175 a minute: 0.343 s);
//   - the knife up kSettleMs first (its deploy, Knife.txt's DeployTime 0.5 s: the reach out of the holster that drew it is no swing).
// Every move of the knife's hand past kMoveFrom is told as it ends (its peak and its path, whether it was a swing and why not) for the measuring
// session's log. Pure, header only: tools/knifetest.cpp runs it as input.cpp does.

#include <cmath>
#include <cstdint>

namespace knifeswing {

constexpr float kOnDefault = 2.0f;               // m/s: a swing's speed (seated)
constexpr float kOnLeast = 1.2f, kOnMost = 5.0f; // m/s: what weapon.txt may set it to
constexpr float kRearmShare = 0.5f;              // under this share of kOn ...
constexpr unsigned long long kQuietMs = 100;     // ... this long: the next swing may come
constexpr unsigned long long kLookBackMs = 120;  // the look-back of its path
constexpr float kTravel = 0.08f;                 // m: its grip moved at least this far over the look-back (a forearm's slash: 15-30 cm)
constexpr float kJump = 0.15f;                   // m between two frames: a jump of the tracking (10 m/s at 72 Hz), not a hand's move ...
constexpr float kJumpSpeed = 8.0f;               // ... or more than this times the time between them (a frame late: no hand moves 8 m/s)
constexpr float kBackDegrees = 40.0f;            // a way within this of the body's backward: back toward the body
constexpr float kHipDegrees = 40.0f;             // a way within this of the way to the holster's middle ...
constexpr float kHipNear = 0.60f;                // m: ... the hand within this of it: into the holster (the put-back's reach: from 30 cm out at the left
                                                 // side, 55 cm for the right hand across, its swing's frame a sixth of the way in; a slash in front of
                                                 // the body crosses the way to the holster at 40 degrees and more)
constexpr unsigned long long kGapMs = 350;       // the knife's pace: 175 a minute (Knife.txt RateOfFire 175: 343 ms)
constexpr unsigned long long kSettleMs = 500;    // the knife up this long before a swing counts (Knife.txt DeployTime 0.5 s)
constexpr float kMoveFrom = 0.8f;                // m/s: a move worth telling (the measuring log), over when under 60% of it for kQuietMs
constexpr unsigned long long kGapMostMs = 100;   // no step for longer (a seat, a film's frames, a hitch): its path starts afresh, quiet before a swing
constexpr int kHistory = 32;                     // frames kept (the look-back at 120 Hz is 15)

// weapon.txt "knifeswing": 0 nothing (the default); 1 a stab swing answers the prompts on Fire (the trigger and the grips as ever); 2 also the knife's
// own attack in play.
enum Mode : int { kModeOff = 0, kModePrompts = 1, kModeAll = 2 };

// Why a swing pressed nothing (knifeswing's own: the moment's are knifeprompt.h's).
enum class Why : uint8_t {
    kNone,
    kOff,       // weapon.txt "knifeswing 0"
    kSettling,  // the knife up less than kSettleMs
    kSoon,      // within kGapMs of the last swing that pressed
};
inline const char* WhyWord(Why w) {
    switch (w) {
    case Why::kOff: return "weapon.txt \"knifeswing 0\"";
    case Why::kSettling: return "the knife still coming up (0.5 s)";
    case Why::kSoon: return "within 0.35 s of the last swing (the knife's own pace)";
    default: return "";
    }
}

// Why a move wasn't a swing (the measuring log).
enum class Short : uint8_t {
    kNone,      // it was one
    kSlow,      // its peak under kOn
    kTravel,    // fast, but its grip moved less than kTravel over the look-back (a flick of the wrist, a jolt)
    kBack,      // fast, but back toward the body (a stab's return)
    kUnseen,    // fast, but a frame of its look-back not seen, or a jump of the tracking
    kArmed,     // fast, but not after a quiet moment (the same swing as the last)
    kHip,       // fast, but into the knife's holster (the reach that puts the knife back)
};
inline const char* ShortWord(Short s) {
    switch (s) {
    case Short::kSlow: return "slower than a swing";
    case Short::kTravel: return "fast, but the hand moved less than 8 cm in 0.12 s (a flick, a jolt)";
    case Short::kBack: return "fast, but back toward the body (a stab's return)";
    case Short::kHip: return "fast, but into the knife's holster (putting the knife back)";
    case Short::kUnseen: return "fast, but not seen all through it (or a jump of the tracking)";
    case Short::kArmed: return "fast, but with no quiet moment after the last swing";
    default: return "a swing";
    }
}

struct In {
    unsigned long long nowMs = 0;
    int mode = kModeOff;
    float on = kOnDefault;  // m/s
    int hand = -1;          // the knife's hand: 0 the left, 1 the right, -1 none (the knife isn't up)
    bool seen = false;      // that hand's grip located this frame (place and turn valid) and its speed given
    float at[3] = {};       // its grip in the room (m)
    float velocity[3] = {}; // its speed in the room (m/s)
    bool body = false;      // the body's heading known (pouch::BodyFrame)
    float forward[3] = {};  // ... its forward in the room (level, unit: (-sin yaw, 0, -cos yaw))
    bool knifeUp = false;   // the game's weapon is the knife or the machete
    bool hip = false;       // the knife's place on (weapon.txt "knifehip": the left rib cage) and the body known: ...
    float hipAt[3] = {};    // ... its egg's middle in the room (m)
};

struct Sample {
    unsigned long long at = 0;
    float p[3] = {};
    bool seen = false;
};

struct State {
    int hand = -1;
    Sample history[kHistory];
    int count = 0, head = 0;      // samples kept, the next one's index
    bool armed = false;           // quiet kQuietMs since the last swing (or since the hand was first seen)
    unsigned long long quietSince = 0;
    bool quiet = false;
    unsigned long long lastPress = 0;  // the last swing that pressed (0 none)
    bool upWas = false;
    unsigned long long upSince = 0;    // the knife up since
    // The move under way (for the measuring log).
    bool moving = false;
    unsigned long long moveSince = 0, moveQuietSince = 0;
    bool moveQuiet = false;
    float peak = 0.0f, peakTravel = 0.0f;
    bool counted = false;
    Short worst = Short::kSlow;   // how close a fast frame of it came: the reason it wasn't one
};

struct Out {
    bool swing = false;           // a swing this frame: it presses (knifeprompt.h's), unless why
    int hand = -1;
    float speed = 0.0f, travel = 0.0f;  // m/s now, m over the look-back
    Why why = Why::kNone;         // a swing that presses nothing of knifeswing's own: why
    // A move of the knife's hand ended this frame (the measuring log): its peak, its longest path over a look-back, whether a swing came of it.
    bool moveEnded = false;
    float movePeak = 0.0f, moveTravel = 0.0f;
    unsigned long long moveMs = 0;
    bool moveSwung = false;
    Short moveShort = Short::kSlow;
};

inline float Length(const float v[3]) {
    const float n = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    return std::isfinite(n) ? n : 0.0f;
}
inline bool Finite3(const float v[3]) {
    return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}
inline float ClampOn(float on) {
    return std::isfinite(on) ? (on < kOnLeast ? kOnLeast : on > kOnMost ? kOnMost : on) : kOnDefault;
}

inline void Forget(State& s) {
    s.count = 0;
    s.head = 0;
    s.armed = false;
    s.quiet = false;
    s.moving = false;
}

// The straight path of the grip over the look-back, and whether every frame of it was seen with no jump (false: not all seen, or not that long kept).
inline bool Path(const State& s, unsigned long long now, const float at[3], float* travel) {
    *travel = 0.0f;
    if (s.count < 2)
        return false;
    bool whole = false;
    const Sample* oldest = nullptr;
    const float* next = at;
    unsigned long long nextAt = now;
    for (int k = 1; k <= s.count; ++k) {
        const Sample& h = s.history[(s.head - k + kHistory * 2) % kHistory];
        if (!h.seen || h.at > nextAt)
            return false;
        const float step[3] = {next[0] - h.p[0], next[1] - h.p[1], next[2] - h.p[2]};
        const float most = std::fmax(kJump, kJumpSpeed * static_cast<float>(nextAt - h.at) / 1000.0f);
        if (!(Length(step) <= most))
            return false;
        next = h.p;
        nextAt = h.at;
        oldest = &h;
        if (now - h.at >= kLookBackMs) {
            whole = true;
            break;
        }
    }
    if (!whole || !oldest)
        return false;
    const float d[3] = {at[0] - oldest->p[0], at[1] - oldest->p[1], at[2] - oldest->p[2]};
    *travel = Length(d);
    return true;
}

inline Out Step(State& s, const In& in) {
    Out o;
    const unsigned long long now = in.nowMs;
    // The knife up since when (its settle), the hand that has it.
    if (in.knifeUp && !s.upWas)
        s.upSince = now;
    s.upWas = in.knifeUp;
    const bool watched = in.knifeUp && (in.hand == 0 || in.hand == 1) && in.mode != kModeOff;
    if (!watched || in.hand != s.hand) {
        Forget(s);
        s.hand = watched ? in.hand : -1;
        if (!watched)
            return o;
    }
    // Not seen, or numbers that aren't, or no step for kGapMostMs (or the clock gone back): the path starts afresh (no swing over a gap), quiet again
    // before the next.
    const bool seen = in.seen && Finite3(in.at) && Finite3(in.velocity);
    if (!seen) {
        Forget(s);
        return o;
    }
    if (s.count > 0) {
        const unsigned long long last = s.history[(s.head - 1 + kHistory) % kHistory].at;
        if (now < last || now - last > kGapMostMs)
            Forget(s);
    }
    const float speed = Length(in.velocity);
    const float on = ClampOn(in.on);
    float travel = 0.0f;
    const bool whole = Path(s, now, in.at, &travel);
    // Kept (after its path was taken: the look-back ends at the frame before this one's place).
    Sample& h = s.history[s.head];
    h.at = now;
    h.p[0] = in.at[0], h.p[1] = in.at[1], h.p[2] = in.at[2];
    h.seen = true;
    s.head = (s.head + 1) % kHistory;
    if (s.count < kHistory)
        ++s.count;
    // Quiet: under kRearmShare of kOn for kQuietMs re-arms (the clock gone back: quiet from now).
    if (speed < on * kRearmShare) {
        if (!s.quiet || now < s.quietSince)
            s.quiet = true, s.quietSince = now;
        if (now - s.quietSince >= kQuietMs)
            s.armed = true;
    } else {
        s.quiet = false;
    }
    // Back toward the body: its way within kBackDegrees of the body's backward.
    bool back = false;
    if (in.body && Finite3(in.forward) && speed > 1e-3f) {
        const float n = Length(in.forward);
        if (n > 1e-3f) {
            const float c = -(in.forward[0] * in.velocity[0] + in.forward[1] * in.velocity[1] + in.forward[2] * in.velocity[2]) / (n * speed);
            back = std::isfinite(c) && c > std::cos(kBackDegrees * 3.14159265f / 180.0f);
        }
    }
    // Into the holster: its way within kHipDegrees of the way to its middle, the hand within kHipNear of it (the put-back's reach).
    bool hipward = false;
    if (in.hip && Finite3(in.hipAt) && speed > 1e-3f) {
        const float d[3] = {in.hipAt[0] - in.at[0], in.hipAt[1] - in.at[1], in.hipAt[2] - in.at[2]};
        const float n = Length(d);
        if (n > 1e-3f && n <= kHipNear) {
            const float c = (d[0] * in.velocity[0] + d[1] * in.velocity[1] + d[2] * in.velocity[2]) / (n * speed);
            hipward = std::isfinite(c) && c > std::cos(kHipDegrees * 3.14159265f / 180.0f);
        }
    }
    // A swing: armed, fast, a real path, not back, not into the holster.
    Short shortOf = Short::kSlow;
    if (speed >= on) {
        shortOf = !s.armed  ? Short::kArmed
                  : !whole  ? Short::kUnseen
                  : back    ? Short::kBack
                  : hipward ? Short::kHip
                  : travel < kTravel ? Short::kTravel
                                     : Short::kNone;
        if (shortOf == Short::kNone) {
            s.armed = false;
            s.quiet = false;
            o.swing = true;
            o.hand = in.hand;
            o.speed = speed;
            o.travel = travel;
            if (!in.knifeUp || now < s.upSince || now - s.upSince < kSettleMs)
                o.why = Why::kSettling;
            else if (s.lastPress && now >= s.lastPress && now - s.lastPress < kGapMs)
                o.why = Why::kSoon;
            if (o.why == Why::kNone)
                s.lastPress = now;
        }
    }
    // The move (the measuring log): from past kMoveFrom till under 60% of it kQuietMs.
    if (!s.moving && speed >= kMoveFrom) {
        s.moving = true;
        s.moveSince = now;
        s.moveQuiet = false;
        s.peak = 0.0f, s.peakTravel = 0.0f;
        s.counted = false;
        s.worst = Short::kSlow;
    }
    if (s.moving) {
        if (speed > s.peak)
            s.peak = speed;
        if (whole && travel > s.peakTravel)
            s.peakTravel = travel;
        if (o.swing)
            s.counted = true;
        // (The nearest a fast frame came to a swing: a path not seen over one not long enough over one going back, over one with no quiet moment first.)
        if (speed >= on && shortOf != Short::kNone) {
            const auto rank = [](Short k) {
                return k == Short::kTravel ? 4 : k == Short::kBack || k == Short::kHip ? 3 : k == Short::kUnseen ? 2 : k == Short::kArmed ? 1 : 0;
            };
            if (s.worst == Short::kSlow || rank(shortOf) > rank(s.worst))
                s.worst = shortOf;
        }
        if (speed < kMoveFrom * 0.6f) {
            if (!s.moveQuiet || now < s.moveQuietSince)
                s.moveQuiet = true, s.moveQuietSince = now;
            if (now - s.moveQuietSince >= kQuietMs) {
                s.moving = false;
                o.moveEnded = true;
                o.movePeak = s.peak;
                o.moveTravel = s.peakTravel;
                o.moveMs = s.moveQuietSince >= s.moveSince ? s.moveQuietSince - s.moveSince : 0;
                o.moveSwung = s.counted;
                o.moveShort = s.counted ? Short::kNone : s.worst;
            }
        } else {
            s.moveQuiet = false;
        }
    }
    return o;
}

// The knife's hand let go of from outside (bf3 not in front, the session lost): its path starts afresh, quiet before the next swing.
inline void Stop(State& s) {
    Forget(s);
}

// The same swing pressed the knife's attack another way (a real swing's strike, knifestrike.h: its blade met something): no swing of it presses
// again, the next once the hand has been quiet (one press a swing). Its path and the move's log go on.
inline void Spend(State& s) {
    s.armed = false;
    s.quiet = false;
}

}  // namespace knifeswing
