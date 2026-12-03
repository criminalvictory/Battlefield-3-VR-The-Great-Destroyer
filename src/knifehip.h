#pragma once
// The knife at the hip (THE KNIFE: docs/research/knife.md section 2.4; the owner, 2026-11-30: "for knives, in terms of holstering them, I think they
// need to be on the left hip or waist area ... In case someone wants to use a knife, they can just grab it from the left waist area"; grabbed there by
// either hand, put back by letting go there). Beside holster.h's places for the guns, on its body frame (the neck point and the body's heading:
// pouch::BodyFrame, its axes right, up, forward) and its rules for a grip (a fresh squeeze crossing kTake from under kArm draws, kLetGoFrames under
// kLetGo let go). The knife is the game's: its key raises it the game's own way (slotkeys.h's rules, as B's: key 6 only with the knife or the machete in
// slot 7, the cuffs never; back to the gun it came out from by that gun's own key, slots 0, 1 and 5), the game's own deploy plays, and while it's up the
// game draws it (kniferows.h: the knife in the hand waits for its unmeasured rows). weapon.txt "knifehip 1" turns it on ("knifehip 0", the default: the
// hip does nothing, B and the game's own ways as before).
//   - Drawn: an empty hand's fresh squeeze at the hip (within kDrawWindowMs of its crossing), its controller seen and the player's own, with neither
//     hand holding a gun (the owner's rule for the guns, 2026-11-16: put the one in hand away first; a magazine, a round or a rocket in a hand alike),
//     the gun not on the ground (it's drawn there only while it's the game's weapon), no take under way, the knife or the machete in slot 7: its key.
//     The squeeze is the knife's till it's let go (one owner per squeeze: the grasp, a prompt's use and the use key's tap take nothing with it), the
//     game's own deploy, the holsters' draw sound and a click. The game's weapon not the knife after kKeyAgainMs (its slot not moved): the key once
//     more; not after kGiveUpMs: given up, said (the owner's rule for the holsters, 2026-11-13: check the switch, press again, say when it failed).
//   - In the hand: the hand that drew it has it while the knife is the game's weapon (knifeswing.h swings with that hand); the knife come up another way
//     (B, a script's kit, the game's own switch: Uprising's knife alone in slot 0, Night Shift's forced knife) is in the right hand, the game's own. The
//     other hand's fresh squeeze at the hip takes it into that hand (a left-handed player's way after the game raised it).
//   - Put back: the knife's hand, having left the hip since it had the knife, let go of there (its squeeze opened inside the hip grown by kLetGoMore):
//     the gun it came out from back by its key, the holsters' put-away sound and a click; the gun comes back as the holsters bring a gun back after
//     the knife or a grenade (put away at its shoulder before: still there; in the hand before: into the right hand). Not with no gun to go back to (the
//     knife alone), nor while a prompt on Fire waits for the knife (Uprising's stab, Night Shift's stealth kill), in a scripted moment, a fight, a key
//     awaited, a seat or with a pick's key down: the knife stays, said. The game not switching back in kGiveUpMs: the knife stays, said.
//   - Never: in a scripted moment, a fist fight, a quick-time key awaited, a vehicle's or a gun's seat, with a pick's key still down or the grenade
//     launcher's shot under way, the game's weapon not known; a hand not seen (a guess of the runtime's), not the player's own (the stand-in's), or
//     whose squeeze is a module's; a hand within the grasp's reach of a gun on the ground (Hand::floor: the magnet's column under a hand reaching down
//     runs through the hip's lower half; that squeeze is the take's, the hip says nothing: the review of 1863003).
// The place is cut out wherever a squeeze is something else's: the chests' eggs grown by the holsters' keepOut (grenades and C4), the belly's own zone
// (where its takes are: a magazine, a round, a rocket, a shell) and every gun's place (the shoulders, the neck, the rib with "launcher rib":
// holster::PlaceAt), so no squeeze is both. Not the belly's grown margin (its put-back's 5 cm and keepOut's 2 cm: holster::KeptOut's): a draw needs both
// hands empty, when the belly takes nothing at all (usepoint.h's BellyTakes), and the right hand reaching across in front of the belly comes to the hip
// through it (the review of 1863003: the reach test's cross reach, 20 cm left and 5 cm in front of the neck point, carried down to the hip, had 14 of
// the egg's 19 cm cut away there, silently). A fresh squeeze inside the hip's own egg where it's cut away, or by a hand only guessed there, is said
// with where it was (Out::miss), so a reach that misses shows its numbers. No tick as a hand comes in (the owner, 2026-11-19: no new sounds or cues;
// the draw's and the put-away's sounds are the holsters' own). Pure, header only: tools/knifetest.cpp runs it as hands.cpp does.

#include <cmath>
#include <cstdint>

#include "holster.h"
#include "slotkeys.h"

namespace knifehip {

// The left hip, from the neck point in the body's axes (m): a seated player's waist at the left side, the reach test's (2026-11-13: the left hand
// at the left side 24 cm left, 45 cm down, 3 cm in front of the neck point; the belly's zone 43 cm down, 13 cm in front, ammozone.h), 24 cm across, 26
// cm high and 28 cm deep, from 14 cm to 38 cm out to the left, 35 cm to 61 cm down, 15 cm behind to 13 cm in front. "mirror 1": the right.
constexpr holster::Egg kHip{{-0.26f, -0.48f, -0.01f}, {0.12f, 0.13f, 0.14f}};
constexpr float kLetGoMore = 0.03f;     // m round it for the knife's let-go there (holster.h's stowMore)
constexpr float kLeaveSize = 1.1f;      // its Size past which a hand has left it (holster.h's kLeaveSize)
constexpr float kArm = holster::kArm, kTake = holster::kTake, kLetGo = holster::kLetGo;  // the grip's (0.4, 0.6, 0.35)
constexpr int kLetGoFrames = holster::kLetGoFrames;                                     // frames under kLetGo: opened (3)
constexpr unsigned long long kDrawWindowMs = 100;  // a fresh squeeze draws at the hip within this of its crossing (holster.h's drawWindow)
constexpr unsigned long long kKeyAgainMs = 600;    // the key once more, the game's weapon not switched (holster.h's keyAgain)
constexpr unsigned long long kGiveUpMs = 1500;     // ... given up (holster.h's keyGiveUp)
constexpr unsigned long long kSayEveryMs = 1000;   // a refusal said once a second a hand at most
constexpr unsigned long long kStaleMs = 500;       // the game's weapon unread this long: the knife taken as away (holster.h's kSlotStale: a load, a death)
constexpr int kKnifeSlot = slotkeys::kKnifeSlot;   // 7

enum class Phase : uint8_t { kAway, kDrawing, kUp, kReturning };

enum class Event : uint8_t {
    kNone,
    kDrawn,       // a hand's squeeze at the hip: the knife's key (Out::key)
    kDrawAgain,   // its key once more: the game's weapon hasn't moved
    kDrawFailed,  // the game didn't raise the knife in kGiveUpMs
    kInHand,      // the knife the game's weapon, in the hand that drew it
    kUpByGame,    // the knife came up another way (B, a script, a kit): in the right hand
    kTaken,       // the other hand took it at the hip
    kBack,        // the knife's hand let go at the hip: the gun's key (Out::key)
    kBackAgain,   // its key once more
    kBackFailed,  // the game didn't switch back in kGiveUpMs: the knife stays
    kGunBack,     // the gun the knife came out from is the game's weapon again (the knife at the hip)
    kGone,        // the knife no longer the game's weapon by another way (B, a script, a death)
    kRefused,     // a squeeze or a let-go at the hip did nothing (Out::why)
};

enum class Why : uint8_t {
    kNone,
    kNotSeen,      // its controller not seen this frame (the runtime's guess), or the body's frame not known
    kNotOwn,       // not the player's own controller (the stand-in's hand)
    kBusy,         // its squeeze a module's (a magazine, a prompt's use)
    kGunInHand,    // a hand holds the gun (its grip or its front), a magazine, a round or a rocket: put it away first
    kGunLies,      // the gun on the ground or flying into a hand
    kTake,         // a take off the ground under way
    kScripted,     // a scripted moment: the game picks the weapon
    kFight,        // a fist fight runs
    kQuickTime,    // a quick-time key is awaited
    kSeat,         // a vehicle's or a gun's seat
    kPick,         // a pick's key still down, or the grenade launcher's shot under way
    kUnknown,      // the game's weapon not known now
    kNoKnife,      // slot 7 holds no knife or machete
    kPrompt,       // a prompt on Fire waits for the knife
    kNothingBack,  // no gun to go back to (the keys reach slots 0, 1 and 5)
    kFloor,        // a gun on the ground within that hand's reach: its squeeze is the take's (never said: the grasp's)
};
inline const char* WhyWord(Why w) {
    switch (w) {
    case Why::kNotSeen: return "its controller isn't seen now (or the body's place isn't known)";
    case Why::kNotOwn: return "not the player's own controller";
    case Why::kBusy: return "its squeeze is something else's (a magazine, a prompt's use)";
    case Why::kGunInHand: return "a hand holds the gun (or a magazine, a round, a rocket): put it away first";
    case Why::kGunLies: return "the gun is on the ground: pick it up (or put it away) first";
    case Why::kTake: return "a take off the ground is under way";
    case Why::kScripted: return "a scripted moment: the game picks the weapon";
    case Why::kFight: return "a fist fight runs";
    case Why::kQuickTime: return "a quick-time key is awaited";
    case Why::kSeat: return "the soldier is in a seat";
    case Why::kPick: return "a pick's key is still down, or the grenade launcher's shot is under way";
    case Why::kUnknown: return "the game's weapon isn't known now";
    case Why::kNoKnife: return "slot 7 holds no knife or machete";
    case Why::kPrompt: return "a prompt on Fire waits for the knife (the stab)";
    case Why::kNothingBack: return "no gun to go back to (the keys reach slots 0, 1 and 5)";
    case Why::kFloor: return "a gun on the ground within that hand's reach: the squeeze takes it";
    default: return "";
    }
}
inline const char* EventWord(Event e) {
    switch (e) {
    case Event::kDrawn: return "drawn";
    case Event::kDrawAgain: return "its key again";
    case Event::kDrawFailed: return "not raised";
    case Event::kInHand: return "in the hand";
    case Event::kUpByGame: return "up by the game";
    case Event::kTaken: return "taken by the other hand";
    case Event::kBack: return "put back";
    case Event::kBackAgain: return "the gun's key again";
    case Event::kBackFailed: return "the gun didn't come";
    case Event::kGunBack: return "the gun back";
    case Event::kGone: return "away by the game";
    case Event::kRefused: return "nothing";
    default: return "";
    }
}

struct Hand {
    holster::Seen seen = holster::Seen::kNone;
    float at[3] = {};       // its grip from the neck point, body axes (m)
    bool read = false;      // its grip read this frame
    float squeeze = 0.0f;   // 0-1
    bool own = false;       // the player's own controller (not the stand-in's)
    bool busy = false;      // its squeeze a module's (the grasp's busy, a prompt's use)
    bool holds = false;     // it holds the gun (its grip or its front), a magazine, a round or a rocket; with free hands asleep the right holds the
                            // game's gun when it's one
    bool floor = false;     // a gun on the ground (the game's own lying, a dropped one offered) within its reach for a take as the grasp measures it
                            // (pickReach; the magnet's sphere and the column under a hand reaching down: hands.cpp's FloorTakeNear): a squeeze there is
                            // the take's
};

struct In {
    unsigned long long nowMs = 0;
    bool on = false;                          // weapon.txt "knifehip 1"
    bool body = false;                        // the neck point and the body's heading known
    const holster::Settings* set = nullptr;   // the holsters' (mirror, the places to keep out of); null: their defaults
    Hand hand[2];
    bool gunLies = false;    // the game's gun on the ground or flying into a hand
    bool take = false;       // a take under way (the grasp's, a scene's gift)
    bool scripted = false, fight = false, quickTime = false, seat = false, pick = false;
    bool prompt = false;     // a prompt on Fire the knife answers is up now (knifeprompt.h's Live)
    int gameSlot = -1;       // the game's weapon's slot (-1 not known)
    slotkeys::Kind kind[slotkeys::kSlots] = {};
};

struct Grip {
    bool low = false;    // seen under kArm since its last squeeze (or since it was last not read)
    bool down = false;   // squeezed past kTake, till kLetGoFrames under kLetGo
    int under = 0;
    bool fresh = false;  // ... its crossing came from under kArm
    unsigned long long crossAt = 0;
    bool spent = false;    // its squeeze did something at the hip, or was refused there: nothing more till it's let go
    bool claimed = false;  // ... its squeeze is the knife's (a draw, a take, the knife's hand's squeeze at the hip): the grasp and the use take nothing with it
    bool in = false;       // at the hip (in by its Size 1, out past kLeaveSize)
};

struct State {
    Phase phase = Phase::kAway;
    int hand = -1;           // the knife's hand (kDrawing: the hand drawing it)
    bool left = false;       // ... has left the hip since it had the knife
    unsigned long long since = 0;
    bool again = false;      // the phase's key sent once more
    int fromSlot = -1;       // the game's slot as the phase's key went
    int back = -1;           // the gun the knife came out from: the last slot 0, 1 or 5 the game had with a gun up (slotkeys.h's rule)
    bool upWas = false;      // the knife up as the game's weapon was last read
    unsigned long long unknownSince = 0;  // the game's weapon unread since (0: read)
    unsigned long long saidAt[2] = {};
    unsigned long long missSaidAt[2] = {};  // a squeeze in the egg where the hip is cut away (Out::miss): said once a second a hand at most
    Grip grip[2];
};

enum class Sound : uint8_t { kNone, kDraw, kStow };

struct Out {
    int key = 0;              // a key to hold (slotkeys::ScanOfKey), the slot it raises
    int slot = -1;
    bool toKnife = false;     // ... the knife (else the gun before)
    Event event = Event::kNone;
    int hand = -1;            // the hand of the event
    Why why = Why::kNone;     // kRefused: why
    bool say = true;          // kRefused: said now (once a second a hand)
    bool letGo = false;       // kRefused: the knife's hand's let-go (a put-back), not a squeeze
    bool quiet = false;       // kRefused with a gun in a hand or a squeeze something else's: no double click (the holsters' places stay silent then)
    Sound sound = Sound::kNone;
    bool click = false;       // a click pulse on the hand (a draw, a take, a put-back)
    bool doubleClick = false; // a refusal's two pulses
    float size = 0.0f;        // the hand's Size at the hip (the line)
    float where[3] = {};      // ... and where it was from the neck point (m; right, up, forward), for a draw, a take, a put-back, a refusal
    // A fresh squeeze inside the hip's own egg where the hip is nothing (a chest's, the belly's zone, a gun's place) or by a hand only the runtime's
    // guess places there, while the hip would answer (a draw, a take): nothing done, said with where (once a second a hand).
    bool miss = false;
    int missHand = -1;
    bool missSeen = false;    // ... the hand seen there (the cut's), not a guess of the runtime's
    float missAt[3] = {};     // ... where it was from the neck point (m)
    bool busy[2] = {};        // each hand's squeeze is the knife's this frame (the grasp, a prompt's use and the use key's tap take nothing with it)
    bool at[2] = {};          // each hand at the hip where it answers now (a draw, a take, a put-back): a prompt's use and the use key's tap yield there
    bool live = false;        // the hip answers now (a draw would be weighed there, or the knife is up): hands.cpp keeps a prompt's still click clear of it
    int knifeHand = -1;       // the knife's hand now (-1: the knife isn't the game's weapon)
    bool knifeUp = false;     // the knife (or the machete) is the game's weapon
};

inline const holster::Settings& SettingsOf(const In& in) {
    static const holster::Settings kDefaults;
    return in.set ? *in.set : kDefaults;
}
inline holster::Egg EggOf(const holster::Settings& set) {
    return set.mirror ? holster::Mirrored(kHip) : kHip;
}
// Where the hip is nothing (a point from the neck point, body axes): a chest's egg grown by the holsters' keepOut (grenades and C4), the belly's own
// zone (ammozone::Inside: where its takes are), a gun's place (holster::PlaceAt: the shoulders, the neck, the rib with "launcher rib"). Not the belly's
// grown margin (holster::KeptOut's put-back and keepOut): nothing takes an empty hand's squeeze there.
inline bool CutAt(const float p[3], const holster::Settings& set) {
    const float more = set.keepOut > 0.0f ? set.keepOut : 0.0f;
    return holster::Size(holster::kLeftChestEgg, p, more) <= 1.0f || holster::Size(holster::Mirrored(holster::kLeftChestEgg), p, more) <= 1.0f ||
           ammozone::Inside(p) || holster::PlaceAt(p, set) != holster::Place::kNone;
}
// A point's Size at the hip (its egg grown by more): 1e9 where the hip is cut away (CutAt), or for a point not finite. (The cuts are looked at only
// near the hip, past kCutFrom it's outside whatever they say: every use of it asks 1.1 at most.)
constexpr float kCutFrom = 1.5f;
inline float SizeAt(const float p[3], const holster::Settings& set, float more = 0.0f) {
    if (!holster::Finite3(p))
        return 1e9f;
    const float z = holster::Size(EggOf(set), p, more);
    if (z > kCutFrom)
        return z;
    if (CutAt(p, set))
        return 1e9f;
    return z;
}

// The gun the knife goes back to: the one it came out from, else the first gun in slot 0, 1 or 5 (-1 none), as slotkeys::BackSlot.
inline int BackSlot(const State& s, const In& in) {
    if ((s.back == 0 || s.back == 1 || s.back == 5) && in.kind[s.back] == slotkeys::Kind::kOther)
        return s.back;
    for (int slot : {0, 1, 5})
        if (in.kind[slot] == slotkeys::Kind::kOther)
            return slot;
    return -1;
}

// What bars the moment (a draw's, a take's, a put-back's), the hands aside.
inline Why MomentWhy(const In& in) {
    if (in.scripted)
        return Why::kScripted;
    if (in.fight)
        return Why::kFight;
    if (in.quickTime)
        return Why::kQuickTime;
    if (in.seat)
        return Why::kSeat;
    if (in.pick)
        return Why::kPick;
    return Why::kNone;
}
// A hand's own (seen, the player's, its squeeze free).
inline Why HandWhy(const In& in, int h) {
    const Hand& hand = in.hand[h];
    if (!in.body || hand.seen != holster::Seen::kSeen)
        return Why::kNotSeen;
    if (!hand.own)
        return Why::kNotOwn;
    if (hand.busy)
        return Why::kBusy;
    return Why::kNone;
}
inline Why DrawWhy(const In& in, int h) {
    Why w = HandWhy(in, h);
    if (w != Why::kNone)
        return w;
    if (in.hand[h].floor)
        return Why::kFloor;  // (the take's squeeze: a gun on the ground within that hand's reach wins over the knife)
    if (in.hand[0].holds || in.hand[1].holds)
        return Why::kGunInHand;
    if (in.gunLies)
        return Why::kGunLies;
    if (in.take)
        return Why::kTake;
    if ((w = MomentWhy(in)) != Why::kNone)
        return w;
    if (in.gameSlot < 0 || in.gameSlot >= slotkeys::kSlots)
        return Why::kUnknown;
    if (!slotkeys::Melee(in.kind[kKnifeSlot]))
        return Why::kNoKnife;
    return Why::kNone;
}

inline Out Step(State& s, const In& in) {
    Out o;
    const unsigned long long now = in.nowMs;
    const holster::Settings& set = SettingsOf(in);
    const int g = in.gameSlot;
    const bool known = g >= 0 && g < slotkeys::kSlots;
    // The game's weapon unread for a moment (a frame's gap) keeps what it was; past kStaleMs (a load, a death) the knife is taken as away.
    if (known)
        s.unknownSince = 0;
    else if (!s.unknownSince || now < s.unknownSince)
        s.unknownSince = now;
    const bool stale = !known && now - s.unknownSince >= kStaleMs;
    const bool knifeUp = known ? slotkeys::Melee(in.kind[g]) : stale ? false : s.upWas;
    s.upWas = knifeUp;
    o.knifeUp = knifeUp;
    if (known && (g == 0 || g == 1 || g == 5) && in.kind[g] == slotkeys::Kind::kOther)
        s.back = g;  // (the gun up: the one the knife goes back to)
    // Each hand at the hip, and its grip: a fresh crossing of kTake (from under kArm), let go after kLetGoFrames under kLetGo. Not read: nothing known.
    float size[2], letGoSize[2];
    bool inside[2], letGo[2] = {};
    for (int h = 0; h < 2; ++h) {
        const Hand& hand = in.hand[h];
        const bool placed = in.body && hand.seen == holster::Seen::kSeen;
        size[h] = placed ? SizeAt(hand.at, set) : 1e9f;
        letGoSize[h] = placed ? SizeAt(hand.at, set, kLetGoMore) : 1e9f;
        inside[h] = size[h] <= 1.0f;
        Grip& gr = s.grip[h];
        gr.in = inside[h] || (gr.in && size[h] <= kLeaveSize);
        if (!(hand.read && std::isfinite(hand.squeeze))) {
            const bool wasIn = gr.in;
            gr = Grip{};
            gr.in = wasIn;
            continue;
        }
        const float v = hand.squeeze;
        if (!gr.down) {
            if (v < kArm)
                gr.low = true;
            if (v > kTake) {
                gr.down = true;
                gr.under = 0;
                gr.fresh = gr.low;
                gr.low = false;
                gr.crossAt = now;
                gr.spent = gr.claimed = false;
            }
        } else if (v < kLetGo) {
            if (++gr.under >= kLetGoFrames) {
                gr.down = false;
                gr.under = 0;
                gr.low = v < kArm;
                gr.spent = gr.claimed = false;
                letGo[h] = true;
            }
        } else {
            gr.under = 0;
        }
    }
    // A fresh squeeze at the hip, still in its window, not spent: what may act on it now.
    const auto freshAt = [&](int h) {
        const Grip& gr = s.grip[h];
        return gr.down && gr.fresh && !gr.spent && inside[h] && now >= gr.crossAt && now - gr.crossAt <= kDrawWindowMs;
    };
    const auto whereOf = [&](int h) {
        for (int i = 0; i < 3; ++i)
            o.where[i] = in.hand[h].at[i];
    };
    const auto refuse = [&](int h, Why why, bool quiet) {
        s.grip[h].spent = true;
        o.event = Event::kRefused;
        o.hand = h;
        o.why = why;
        o.quiet = quiet;
        o.doubleClick = !quiet;
        o.size = size[h];
        whereOf(h);
        o.say = !s.saidAt[h] || now < s.saidAt[h] || now - s.saidAt[h] >= kSayEveryMs;
        if (o.say)
            s.saidAt[h] = now;
    };
    const auto enterUp = [&](int hand, Event e) {
        s.phase = Phase::kUp;
        s.hand = hand;
        s.left = !s.grip[hand].in;
        s.since = now;
        s.again = false;
        o.event = e;
        o.hand = hand;
    };
    switch (s.phase) {
    case Phase::kAway:
        if (knifeUp) {
            enterUp(1, Event::kUpByGame);  // (B, a script, a kit: the game's own hand)
            break;
        }
        if (!in.on)
            break;
        for (int h = 0; h < 2; ++h) {
            if (!freshAt(h))
                continue;
            const Why why = DrawWhy(in, h);
            if (why != Why::kNone) {
                // (Quiet with a gun in a hand, as the holsters' places are; a squeeze a module has is the module's, one by a gun on the ground the
                // take's: no word of the knife's, nothing claimed.)
                if (why != Why::kBusy && why != Why::kFloor)
                    refuse(h, why, why == Why::kGunInHand);
                else
                    s.grip[h].spent = true;
                break;
            }
            Grip& gr = s.grip[h];
            gr.spent = gr.claimed = true;
            s.phase = Phase::kDrawing;
            s.hand = h;
            s.since = now;
            s.again = false;
            s.fromSlot = g;
            o.key = slotkeys::KeyOfSlot(kKnifeSlot);
            o.slot = kKnifeSlot;
            o.toKnife = true;
            o.event = Event::kDrawn;
            o.hand = h;
            o.size = size[h];
            whereOf(h);
            o.sound = Sound::kDraw;
            o.click = true;
            break;
        }
        break;
    case Phase::kDrawing:
        if (knifeUp) {
            enterUp(s.hand, Event::kInHand);
        } else if (now < s.since || now - s.since >= kGiveUpMs) {
            s.phase = Phase::kAway;
            o.event = Event::kDrawFailed;
            o.hand = s.hand;
            s.hand = -1;
        } else if (!s.again && now - s.since >= kKeyAgainMs && known && g == s.fromSlot && MomentWhy(in) == Why::kNone) {
            s.again = true;
            o.key = slotkeys::KeyOfSlot(kKnifeSlot);
            o.slot = kKnifeSlot;
            o.toKnife = true;
            o.event = Event::kDrawAgain;
            o.hand = s.hand;
        }
        break;
    case Phase::kUp: {
        if (!knifeUp) {
            s.phase = Phase::kAway;
            o.event = Event::kGone;
            o.hand = s.hand;
            s.hand = -1;
            break;
        }
        const int k = s.hand;
        if (!s.left && !s.grip[k].in)
            s.left = true;
        if (!in.on)
            break;
        // The other hand's fresh squeeze at the hip: the knife into that hand (it's the game's knife either way).
        const int other = 1 - k;
        if (freshAt(other)) {
            Why why = HandWhy(in, other);
            if (why == Why::kNone)
                why = MomentWhy(in);
            if (why != Why::kNone) {
                if (why != Why::kBusy)
                    refuse(other, why, false);
                else
                    s.grip[other].spent = true;
            } else {
                s.grip[other].spent = s.grip[other].claimed = true;
                s.hand = other;
                s.left = false;
                o.event = Event::kTaken;
                o.hand = other;
                o.size = size[other];
                whereOf(other);
                o.click = true;
            }
            break;
        }
        // The knife's hand squeezed at the hip: its squeeze the knife's there (nothing else takes it); let go there, having left it: put back.
        if (freshAt(k))
            s.grip[k].spent = s.grip[k].claimed = true;
        if (letGo[k] && letGoSize[k] <= 1.0f && s.left) {
            Why why = HandWhy(in, k);
            if (why == Why::kBusy)
                why = Why::kNone;  // (a let-go: its squeeze is over whoever had it)
            if (why == Why::kNone)
                why = MomentWhy(in);
            if (why == Why::kNone && in.prompt)
                why = Why::kPrompt;
            const int slot = BackSlot(s, in);
            if (why == Why::kNone && slot < 0)
                why = Why::kNothingBack;
            if (why != Why::kNone) {
                refuse(k, why, false);
                o.size = letGoSize[k];
                o.letGo = true;
                break;
            }
            s.phase = Phase::kReturning;
            s.since = now;
            s.again = false;
            s.fromSlot = g;
            o.key = slotkeys::KeyOfSlot(slot);
            o.slot = slot;
            o.event = Event::kBack;
            o.hand = k;
            o.size = letGoSize[k];
            whereOf(k);
            o.sound = Sound::kStow;
            o.click = true;
        }
        break;
    }
    case Phase::kReturning:
        if (!knifeUp) {
            s.phase = Phase::kAway;
            o.event = known ? Event::kGunBack : Event::kGone;
            o.hand = s.hand;
            s.hand = -1;
        } else if (now < s.since || now - s.since >= kGiveUpMs) {
            s.phase = Phase::kUp;
            s.left = !s.grip[s.hand].in;
            o.event = Event::kBackFailed;
            o.hand = s.hand;
        } else if (!s.again && now - s.since >= kKeyAgainMs && g == s.fromSlot && MomentWhy(in) == Why::kNone) {
            const int slot = BackSlot(s, in);
            if (slot >= 0) {
                s.again = true;
                o.key = slotkeys::KeyOfSlot(slot);
                o.slot = slot;
                o.event = Event::kBackAgain;
                o.hand = s.hand;
            }
        }
        break;
    }
    // Each hand at the hip where it answers now (a draw there would be weighed, or the knife is the hand's or the other's to take), and the squeezes
    // that are the knife's.
    const bool drawable = in.on && s.phase == Phase::kAway && slotkeys::Melee(in.kind[kKnifeSlot]) && !in.hand[0].holds && !in.hand[1].holds &&
                          !in.gunLies;
    o.live = in.on && (drawable || s.phase != Phase::kAway);
    for (int h = 0; h < 2; ++h) {
        o.at[h] = o.live && inside[h];
        o.busy[h] = s.grip[h].claimed && s.grip[h].down;
    }
    // A fresh squeeze this frame inside the hip's own egg where the hip is nothing (cut away: a chest's, the belly's zone, a gun's place) or by a hand
    // the runtime only guesses there, while the hip would answer it (a draw; a take by the hand without the knife): said with where it was, once a
    // second a hand (a squeeze a module has, or a gun on the ground's take, is theirs: nothing said).
    for (int h = 0; h < 2 && !o.miss; ++h) {
        const Grip& gr = s.grip[h];
        const Hand& hand = in.hand[h];
        const bool answers = o.live && (s.phase == Phase::kAway || (s.phase == Phase::kUp && h != s.hand));
        if (!answers || !gr.down || !gr.fresh || gr.crossAt != now || inside[h] || !in.body || hand.seen == holster::Seen::kNone || !hand.own ||
            hand.busy || hand.floor || !(holster::Size(EggOf(set), hand.at) <= 1.0f))
            continue;
        if (s.missSaidAt[h] && now >= s.missSaidAt[h] && now - s.missSaidAt[h] < kSayEveryMs)
            continue;
        s.missSaidAt[h] = now;
        o.miss = true;
        o.missHand = h;
        o.missSeen = hand.seen == holster::Seen::kSeen;
        for (int i = 0; i < 3; ++i)
            o.missAt[i] = hand.at[i];
    }
    o.knifeHand = knifeUp && (s.phase == Phase::kUp || s.phase == Phase::kReturning) ? s.hand : -1;
    return o;
}

// A new life, another level, a load: forgotten (the game's weapon read afresh says where the knife is).
inline void Clear(State& s) {
    s = State{};
}

}  // namespace knifehip
