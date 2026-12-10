#pragma once
// The knife at the LEFT RIB CAGE (THE KNIFE: docs/research/knife.md section 8; the owner, 2026-11-30: the left hip or waist; moved by him on
// 2026-12-09 after Operation Guillotine's bathroom fight: "Maybe it'd be better if it was left rib cage. So when that fight is over, you can easily just
// take the knife from whichever hand and just put it back in the holster, which is the left rib cage"; grabbed there by either hand, put back by letting
// go there). On by default for every player since 2026-12-09 (weapon.txt "knifehip 0" takes it away). Beside holster.h's places for the guns, on its
// body frame (the neck point and the body's heading: pouch::BodyFrame, its axes right, up, forward) and its rules for a grip (a fresh squeeze crossing
// kTake from under kArm draws, kLetGoFrames under kLetGo let go). The knife is the game's: its key raises it the game's own way (slotkeys.h's rules, as
// B's: key 6 only with the knife in slot 7, the cuffs never; back to the gun it came out from by that gun's own key, slots 0, 1 and 5), the game's own
// deploy plays, and while it's up the knife is drawn in the hand that has it (knifehand.h).
//   - Drawn: an empty hand's fresh squeeze at the rib cage (within kDrawWindowMs of its crossing), its controller seen and the player's own, with
//     neither hand holding a gun (the owner's rule for the guns, 2026-11-16: put the one in hand away first; a magazine, a round, a rocket or a grenade
//     in a hand alike), the gun not on the ground, no take under way, the knife in slot 7 (Dima's machete alike with its switch on, In::machete:
//     weapon.txt "machetehand 1" or its hold approved, kniferows.h kMacheteApproval; with it off refused, said, the game's own ways): its
//     key. The squeeze is the knife's till it's let go (one owner per squeeze: the grasp, a prompt's use and the use key's tap take nothing with it),
//     the game's own deploy, the holsters' draw sound and a click. The game's weapon not the knife after kKeyAgainMs (its slot not moved): the key once
//     more; not after kGiveUpMs: given up, said (the owner's rule for the holsters, 2026-11-13: check the switch, press again, say when it failed).
//   - In the hand: the hand that drew it has it while the knife is the game's weapon (knifeswing.h swings with that hand, and its trigger attacks:
//     TriggerHand); the knife come up another way (B, a script's kit, the game's own switch: Uprising's knife alone in slot 0, Night Shift's forced
//     knife, Guillotine's bathroom) is in the right hand, the game's own. The other hand's fresh squeeze at the rib cage takes it into that hand.
//   - Put back: the knife's hand, having left the rib cage since it had the knife, let go of there (its squeeze opened inside the rib grown by
//     kLetGoMore): the gun it came out from back by its key, the holsters' put-away sound and a click; the gun comes back as the holsters bring a gun
//     back after the knife (put away at its shoulder before: still there; in a hand before: into that hand). Not with no gun to go back to (the knife
//     alone), nor while a prompt on Fire waits for the knife (Uprising's stab, Night Shift's stealth kill), in a scripted moment, a fight, a key
//     awaited, a seat or with a pick's key down, nor for kHoldOffMs after the game raised the knife by itself outside a scripted moment (Night Shift's
//     stairs guard: the knife forced 0.5 s before its prompt): the knife stays, said. The game not switching back in kGiveUpMs: the knife stays, said.
//   - Never stuck: with the knife up a fresh squeeze at a gun's place (the shoulders, the launcher's: holster::PlaceAt) draws that gun by its key
//     (weapon.txt "knifeshoulders": 1, the default, by either hand, the knife's own too: the game gives its forced knife to the right hand, and after
//     Guillotine's bathroom fight that hand reached for the right shoulder's gun; free by the hand without the knife; 0 none), the gun coming into the
//     drawing hand if it still squeezes as it comes (hands.cpp's OnGunChanged: DrawArrives), else at its place (said); the holsters must be on. Only a
//     hand seen there: a hand the runtime only guesses (its cameras lost it, a hand lifted to the headset) draws nothing, as holster.h draws a guessed
//     hand at a shoulder only with holsters.txt "unseenshoulders" (off by default), within 30 cm and 1.5 s of where it was last seen.
//   - Never: in a scripted moment, a fist fight, a quick-time key in play, a vehicle's or a gun's seat, with a pick's key still down or the grenade
//     launcher's shot under way, the game's weapon not known; a hand not seen (a guess of the runtime's), not the player's own (the stand-in's), or
//     whose squeeze is a module's; a hand within the grasp's reach of a gun on the ground (Hand::floor: that squeeze is the take's, the rib says
//     nothing). The moments' refusals are quiet (a line once a second, no double click), so a fight's squeezes never buzz.
// The place is cut out wherever a squeeze is something else's: the chests' eggs grown by kChestTakeMost (grenades and C4 by hand, however far their
// takes grow), the belly's own zone (where its takes are: a magazine, a round, a rocket, a shell) and every gun's place (the shoulders, the neck, the
// rib with "launcher rib": hands.cpp moves a launcher asked at the rib behind the neck while the knife's place is on, LauncherWith), so no squeeze is
// both. A fresh squeeze inside the rib's own egg where it's cut away, or by a hand only guessed there, is said with where it was (Out::miss); one
// within kNearMore outside it is said with how far (Out::nearMiss), so a reach that misses shows its numbers. No tick as a hand comes in (the owner,
// 2026-11-19: no new sounds or cues; the draw's and the put-away's sounds are the holsters' own). Pure, header only: tools/knifetest.cpp runs it as
// hands.cpp does.

#include <cmath>
#include <cstdint>

#include "holster.h"
#include "slotkeys.h"

namespace knifehip {

// The left rib cage, from the neck point in the body's axes (m): the owner's place of 2026-12-09, a seated player's lower ribs at the left side under
// the arm, 17 cm across, 27 cm high and 23 cm deep: from 16 cm to 33 cm out to the left, 23 cm to 50 cm down, 9 cm behind to 14 cm in front. Its
// middle 24.5 cm left, 36.5 cm down, 2.5 cm in front. The reach test's (2026-11-13, seated, every reach seen): the left hand at the left side (24 cm
// left, 45 cm down, 3 cm in front: Size 0.63), the right hand across the body to the left rib (20 cm left, 30-38 cm down, 5 cm in front: Size 0.58 at 38
// cm down, 0.75 at 30). Outside it: the arm hanging by the seat (27 cm left, 62 cm down: 1.92), the old hip's hanging hand (30 cm left, 58 cm down:
// 1.73), the lap (3.1), the belly (its middle 3.06, its left front edge 1.80), the left chest (its middle 2.52, its low edge 2.08), the left shoulder
// (2.69, its low edge 1.69), a rifle's front held low (4.08), the right rib (5.76). "mirror 1": the right rib cage.
constexpr holster::Egg kRib{{-0.245f, -0.365f, 0.025f}, {0.085f, 0.135f, 0.115f}};
// The chests' eggs are kept clear of by this much at least (m): their takes (grenades by hand on the left chest, C4 on the right) may grow out of the
// egg by up to it; the rib never takes a squeeze one of them may want. (holster.h's keepOut, 2 cm, is less.)
constexpr float kChestTakeMost = 0.10f;
// A squeeze (or the knife's let-go) this much outside the rib (its egg grown by up to it) is a near miss: said with how far, once a second a hand.
constexpr float kNearMore = 0.05f;
constexpr float kLetGoMore = 0.03f;     // m round it for the knife's let-go there (holster.h's stowMore)
constexpr float kLeaveSize = 1.1f;      // its Size past which a hand has left it (holster.h's kLeaveSize)
constexpr float kArm = holster::kArm, kTake = holster::kTake, kLetGo = holster::kLetGo;  // the grip's (0.4, 0.6, 0.35)
constexpr int kLetGoFrames = holster::kLetGoFrames;                                     // frames under kLetGo: opened (3)
constexpr unsigned long long kDrawWindowMs = 100;  // a fresh squeeze draws at the rib within this of its crossing (holster.h's drawWindow)
constexpr unsigned long long kKeyAgainMs = 600;    // the key once more, the game's weapon not switched (holster.h's keyAgain)
constexpr unsigned long long kGiveUpMs = 1500;     // ... given up (holster.h's keyGiveUp)
constexpr unsigned long long kSayEveryMs = 1000;   // a refusal said once a second a hand at most
constexpr unsigned long long kStaleMs = 500;       // the game's weapon unread this long: the knife taken as away (holster.h's kSlotStale: a load, a death)
// The knife raised by the game itself (no key of the mod's within kOwnKeyMs, no scripted moment: Night Shift's stairs guard, whose knife is forced 0.5 s
// before its prompt on Fire opens): no put-back and no gun drawn at a shoulder for this long, quietly (a hand resting at the rib as the knife comes
// would otherwise switch it away before the prompt; once the prompt is up, kPrompt holds it).
constexpr unsigned long long kHoldOffMs = 1500;
constexpr unsigned long long kOwnKeyMs = 2000;     // the mod's own key 6 (B, the rib's draw) this recent: the knife came by it
constexpr unsigned long long kSwitchKeepsMs = 2000;  // a switch of the knife's (Switch) waits this long for its gun (hands.cpp's OnGunChanged)
constexpr int kKnifeSlot = slotkeys::kKnifeSlot;   // 7

enum class Phase : uint8_t { kAway, kDrawing, kUp, kReturning };

// weapon.txt "knifeshoulders": with the knife up, a squeeze at a gun's place draws that gun. kEither (the default, "1"): by either hand, the knife's own
// too (the game's forced knife is the right hand's: a squeeze at the right shoulder by that hand draws the gun there); kFree ("free"): by the hand
// without the knife; kOff ("0"): none (put the knife back at the rib cage first). A draw needs a fresh crossing of the grip at the place either way, so
// the knife's hand carried past a shoulder with its grip held draws nothing.
enum class Shoulders : uint8_t { kOff, kEither, kFree };
inline const char* ShouldersWord(Shoulders s) {
    return s == Shoulders::kOff ? "0" : s == Shoulders::kEither ? "1" : "free";
}

enum class Event : uint8_t {
    kNone,
    kDrawn,       // a hand's squeeze at the rib cage: the knife's key (Out::key)
    kDrawAgain,   // its key once more: the game's weapon hasn't moved
    kDrawFailed,  // the game didn't raise the knife in kGiveUpMs
    kInHand,      // the knife the game's weapon, in the hand that drew it
    kUpByGame,    // the knife came up another way (B, a script, a kit): in the right hand
    kTaken,       // the other hand took it at the rib cage
    kBack,        // the knife's hand let go at the rib cage: the gun's key (Out::key)
    kBackAgain,   // its key once more
    kBackFailed,  // the game didn't switch back in kGiveUpMs: the knife stays
    kGunBack,     // the gun the knife came out from (or the one drawn at its place: Out::place) is the game's weapon again (the knife at the rib)
    kGone,        // the knife no longer the game's weapon by another way (B, a script, a death)
    kRefused,     // a squeeze or a let-go at the rib cage (or at a gun's place with the knife up) did nothing (Out::why)
    kShoulderDraw,  // with the knife up, a squeeze at a gun's place: that gun's key (Out::key, Out::place); the knife goes to the rib cage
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
    kGrenade,      // a hand holds a grenade (its squeeze the grenade's)
    kMachete,      // slot 7 holds Dima's machete and its switch is off (In::machete: not approved yet, "machetehand 0"): the game's own ways
    kHoldOff,      // the game raised the knife by itself just now (kHoldOffMs): a prompt on Fire may follow
    kNoGunThere,   // with the knife up, a squeeze at a place with no gun (or one no key reaches)
    kKnifeHand,    // ... by the knife's own hand ("knifeshoulders free")
    kShouldersOff, // ... with "knifeshoulders 0"
};
inline const char* WhyWord(Why w) {
    switch (w) {
    case Why::kNotSeen: return "its controller isn't seen now (or the body's place isn't known)";
    case Why::kNotOwn: return "not the player's own controller";
    case Why::kBusy: return "its squeeze is something else's (a magazine, a prompt's use)";
    case Why::kGunInHand: return "a hand holds the gun (or a magazine, a round, a rocket): put it away first";
    case Why::kGrenade: return "a hand holds a grenade";
    case Why::kMachete: return "the machete in the hand is off (Dima's levels: not approved yet, weapon.txt machetehand 1 films it): the game's own ways";
    case Why::kHoldOff: return "the game raised the knife itself a moment ago (a prompt on Fire may follow): the knife stays a moment";
    case Why::kNoGunThere: return "no gun at that place";
    case Why::kKnifeHand: return "that hand holds the knife: put it back at the rib cage first, or draw with the other hand";
    case Why::kShouldersOff: return "weapon.txt knifeshoulders 0: put the knife back at the rib cage first";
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
    case Event::kShoulderDraw: return "a gun drawn at its place";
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
    bool carries = false;   // ... of those, what the hand itself has (a magazine, a round, a rocket, a grenade), never the asleep right's game gun
    bool grenade = false;   // it holds a grenade (grenades::Holding: its squeeze the grenade's)
    bool floor = false;     // a gun on the ground (the game's own lying, a dropped one offered) within its reach for a take as the grasp measures it
                            // (pickReach; the magnet's sphere and the column under a hand reaching down: hands.cpp's FloorTakeNear): a squeeze there is
                            // the take's
};

struct In {
    unsigned long long nowMs = 0;
    bool on = false;                          // weapon.txt "knifehip" (on by default since 2026-12-09; "knifehip 0" off)
    bool body = false;                        // the neck point and the body's heading known
    const holster::Settings* set = nullptr;   // the holsters' (mirror, the places to keep out of); null: their defaults
    Hand hand[2];
    bool gunLies = false;    // the game's gun on the ground or flying into a hand
    bool take = false;       // a take under way (the grasp's, a scene's gift)
    bool scripted = false, fight = false, quickTime = false, seat = false, pick = false;
    bool prompt = false;     // a prompt on Fire the knife answers is up now (knifeprompt.h's Live)
    int gameSlot = -1;       // the game's weapon's slot (-1 not known)
    slotkeys::Kind kind[slotkeys::kSlots] = {};
    // With the knife up, a gun drawn at its place: the holsters on (holsters.txt), weapon.txt "knifeshoulders", and the gun at each holster place now
    // (hands.cpp: holster::PlacesNow and GunAt, filled while the knife is the game's weapon; -1 none).
    bool holsters = false;
    Shoulders shoulders = Shoulders::kEither;
    int gunAt[holster::kPlaces] = {-1, -1, -1, -1, -1, -1, -1, -1, -1};
    unsigned long long knifeKeyAt = 0;  // when the mod last held key 6 (B, the rib's draw; 0 never): a knife come up within kOwnKeyMs came by it
    // Dima's machete in slot 7 (Comrades) drawn, taken by the other hand and put back at the rib as the knife: its switch on (skin::MacheteInHand:
    // weapon.txt "machetehand 1", or no line and kniferows.h kMacheteApproval given). Off: refused at the rib, said (Why::kMachete), the game's own ways.
    bool machete = false;
};

struct Grip {
    bool low = false;    // seen under kArm since its last squeeze (or since it was last not read)
    bool down = false;   // squeezed past kTake, till kLetGoFrames under kLetGo
    int under = 0;
    bool fresh = false;  // ... its crossing came from under kArm
    unsigned long long crossAt = 0;
    bool spent = false;    // its squeeze did something at the rib, or was refused there: nothing more till it's let go
    bool claimed = false;  // ... its squeeze is the knife's (a draw, a take, the knife's hand's squeeze at the rib, a gun drawn at its place): the
                           // grasp and the use take nothing with it
    bool in = false;       // at the rib (in by its Size 1, out past kLeaveSize)
};

// A switch of the knife's own on its way to a gun (hands.cpp's OnGunChanged takes it within kSwitchKeepsMs): a put-back (its gun comes back as the
// holsters bring a gun back after the knife; a scene's 2 s end window is no new life for it: ArrivalNewLife), or a gun drawn at its place with the
// knife up (it comes into the drawing hand while that hand still squeezes: DrawArrives; else at its place, said).
enum class SwitchKind : uint8_t { kNone, kBack, kShoulder };
struct Switch {
    SwitchKind kind = SwitchKind::kNone;
    int slot = -1;                 // the gun's slot
    int side = -1;                 // the hand that let go (kBack) or drew (kShoulder)
    holster::Place place = holster::Place::kNone;  // kShoulder: where
    unsigned long long atMs = 0;
    bool keeps = false;            // kShoulder: the drawing hand still squeezes (cleared once it opens, holds something, or after kGiveUpMs)
    bool test = false;             // kniferibtest's scripted hand (hands.cpp: the stand-in's, never tracked, taken as placed)
};

struct State {
    Phase phase = Phase::kAway;
    int hand = -1;           // the knife's hand (kDrawing: the hand drawing it)
    bool left = false;       // ... has left the rib since it had the knife
    unsigned long long since = 0;
    bool again = false;      // the phase's key sent once more
    int fromSlot = -1;       // the game's slot as the phase's key went
    int back = -1;           // the gun the knife came out from: the last slot 0, 1 or 5 the game had with a gun up (slotkeys.h's rule)
    bool upWas = false;      // the knife up as the game's weapon was last read
    unsigned long long unknownSince = 0;  // the game's weapon unread since (0: read)
    unsigned long long saidAt[2] = {};
    unsigned long long missSaidAt[2] = {};  // a squeeze in the egg where the rib is cut away, or a near miss: said once a second a hand at most
    Grip grip[2];
    // kReturning by a gun drawn at its place (kShoulderDraw): that gun's slot (its key again by it), the hand that drew it, where; -1 a put-back's.
    int drawSlot = -1;
    int drawSide = -1;
    holster::Place drawPlace = holster::Place::kNone;
    unsigned long long holdOff = 0;  // the knife raised by the game itself: no put-back or gun drawn till then (0 none)
    Switch sw;                       // the knife's own switch on its way to its gun (hands.cpp's OnGunChanged)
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
    float size = 0.0f;        // the hand's Size at the rib (or at a gun's place: Out::place) (the line)
    float where[3] = {};      // ... and where it was from the neck point (m; right, up, forward), for a draw, a take, a put-back, a refusal
    // A fresh squeeze inside the rib's own egg where the rib is nothing (a chest's, the belly's zone, a gun's place) or by a hand only the runtime's
    // guess places there, while the rib would answer (a draw, a take): nothing done, said with where (once a second a hand).
    bool miss = false;
    int missHand = -1;
    bool missSeen = false;    // ... the hand seen there (the cut's), not a guess of the runtime's
    float missAt[3] = {};     // ... where it was from the neck point (m)
    bool busy[2] = {};        // each hand's squeeze is the knife's this frame (the grasp, a prompt's use and the use key's tap take nothing with it)
    bool at[2] = {};          // each hand at the rib where it answers now (a draw, a take, a put-back), or at a gun's place with the knife up
                              // (kShoulderDraw): a prompt's use and the use key's tap yield there
    bool live = false;        // the rib answers now (a draw would be weighed there, or the knife is up): hands.cpp keeps a prompt's still click clear of it
    int knifeHand = -1;       // the knife's hand now (-1: the knife isn't the game's weapon)
    bool knifeUp = false;     // the knife (or the machete) is the game's weapon
    holster::Place place = holster::Place::kNone;  // kShoulderDraw, kGunBack after one, a refusal there: the gun's place
    bool byShoulder = false;  // kGunBack, kBackAgain, kBackFailed: of a gun drawn at its place (Out::place) by Out::hand
    bool holdOff = false;     // kUpByGame: the knife raised by the game itself, outside a scripted moment and by no key of the mod's (kHoldOffMs)
    // A fresh squeeze (or the knife's let-go) within kNearMore outside the rib where the rib would answer it: how far outside (m, to 0.5 cm), its Size.
    bool nearMiss = false;
    int nearHand = -1;
    bool nearLetGo = false;
    float nearBy = 0.0f, nearSize = 0.0f;
    float nearAt[3] = {};
};

inline const holster::Settings& SettingsOf(const In& in) {
    static const holster::Settings kDefaults;
    return in.set ? *in.set : kDefaults;
}
inline holster::Egg EggOf(const holster::Settings& set) {
    return set.mirror ? holster::Mirrored(kRib) : kRib;
}
// Where the rib is nothing (a point from the neck point, body axes): a chest's egg grown by kChestTakeMost (or the holsters' keepOut if more: grenades
// and C4 by hand), the belly's own zone (ammozone::Inside: where its takes are), a gun's place (holster::PlaceAt: the shoulders, the neck, the rib with
// "launcher rib"). Not the belly's grown margin (holster::KeptOut's put-back and keepOut): nothing takes an empty hand's squeeze there.
inline bool CutAt(const float p[3], const holster::Settings& set) {
    const float more = set.keepOut > kChestTakeMost ? set.keepOut : kChestTakeMost;
    return holster::Size(holster::kLeftChestEgg, p, more) <= 1.0f || holster::Size(holster::Mirrored(holster::kLeftChestEgg), p, more) <= 1.0f ||
           ammozone::Inside(p) || holster::PlaceAt(p, set) != holster::Place::kNone;
}
// A point's Size at the rib (its egg grown by more): 1e9 where the rib is cut away (CutAt), or for a point not finite. (The cuts are looked at only
// near the rib, past kCutFrom it's outside whatever they say: every use of it asks 1.1 at most.)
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
// How far outside the rib's egg grown by from (0 a squeeze's, kLetGoMore a let-go's) a point is, to 0.5 cm (by halving how much the egg is grown, on
// a near miss's frame only): -1 inside it, more than kNearMore past it, where the rib is cut away, or for a point not finite.
inline float NearBy(const float p[3], const holster::Settings& set, float from) {
    const holster::Egg e = EggOf(set);
    if (!holster::Finite3(p) || holster::Size(e, p, from) <= 1.0f || holster::Size(e, p, from + kNearMore) > 1.0f || CutAt(p, set))
        return -1.0f;
    float lo = 0.0f, hi = kNearMore;  // (grown by hi it's in, by lo it's out)
    while (hi - lo > 0.005f) {
        const float mid = 0.5f * (lo + hi);
        if (holster::Size(e, p, from + mid) <= 1.0f)
            hi = mid;
        else
            lo = mid;
    }
    return hi;
}

// The launchers' place as asked (holsters.txt "launcher rib") with the knife's place on: the rib cage is the knife's, so a launcher asked there goes
// behind the neck (hands.cpp's ApplyKnifeRib, said); with the knife's place off ("knifehip 0"), as asked.
inline holster::Launcher LauncherWith(holster::Launcher asked, bool knifeOn) {
    return asked == holster::Launcher::kRib && knifeOn ? holster::Launcher::kNeck : asked;
}
// The trigger that attacks with the knife (hands.cpp's FireHand): the left's while the knife is the left hand's, outside a scripted moment, a fist fight
// and a quick-time key (the game's own then: as before); -1 otherwise (today's: the hand on the gun's grip, else the right).
inline int TriggerHand(int knifeHand, const In& in) {
    return knifeHand == 0 && !in.scripted && !in.fight && !in.quickTime ? 0 : -1;
}
// A new life for the holsters' arrival of the game's new weapon (hands.cpp's OnGunChanged): a new life, a scripted moment, or a scene's end within its
// 2 s window, except for a switch of the knife's own (a put-back or a gun drawn at its place): the player's own word just after a scene (the knife put
// back as the bathroom's fight ends) brings the gun as the holsters bring it, never into the right hand as at a spawn.
inline bool ArrivalNewLife(bool newLife, bool scripted, bool sceneEndWindow, bool knifeSwitch) {
    return newLife || scripted || (sceneEndWindow && !knifeSwitch);
}
// The switch of the knife's own the game's new weapon in slot answers (OnGunChanged; the record kept kSwitchKeepsMs), or null.
inline const Switch* SwitchFor(const State& s, int slot, unsigned long long now) {
    const Switch& w = s.sw;
    if (w.kind == SwitchKind::kNone || slot < 0 || w.slot != slot || now < w.atMs || now - w.atMs > kSwitchKeepsMs)
        return nullptr;
    return &w;
}
// The gun drawn at its place with the knife up comes into the drawing hand (its side; -1 not: at its place): its record, the hand still squeezing
// (keeps) and placed (seen, or the runtime's own guess).
inline int DrawArrives(const State& s, int slot, const bool placed[2], unsigned long long now) {
    const Switch* w = SwitchFor(s, slot, now);
    if (!w || w->kind != SwitchKind::kShoulder || !w->keeps || (w->side != 0 && w->side != 1) || !placed[w->side])
        return -1;
    return w->side;
}
// The record taken (its gun arrived): the drawing hand's squeeze no longer the knife's, so the grasp holds the gun with it.
inline void SwitchTaken(State& s) {
    if (s.sw.kind == SwitchKind::kShoulder && (s.sw.side == 0 || s.sw.side == 1))
        s.grip[s.sw.side].claimed = false;
    s.sw = Switch{};
}
// The hand that held the gun as the knife came up (hands.cpp's g_knifeGunHand: the put-back brings that gun into it again), from the pistol-grip hand
// in the last frame free hands were awake (lastHeldSide; -1 none, or put away) and how long ago that frame was: within kGunHandMs; in a scripted moment
// or a fist fight (hands.cpp: In::scripted or In::fight) whatever its age (the scene's camera put free hands to sleep: Guillotine's bathroom forced the
// knife 17 s after it, the M4A1 in the left before the scene the gun the left has after). -1: none (the put-back's gun as any switch's).
constexpr unsigned long long kGunHandMs = 1500;
inline int GunHandAtUp(int lastHeldSide, unsigned long long sinceHeldMs, bool scripted) {
    return (lastHeldSide == 0 || lastHeldSide == 1) && (sinceHeldMs <= kGunHandMs || scripted) ? lastHeldSide : -1;
}
// The put-back's gun into the left hand again (OnGunChanged: gunprofile::OnChange told the left just now, the knife's time up not counted, so the left
// takes it if it's seen and it isn't a new life): the knife's own put-back (its switch record), its gun the one held in the left as the knife came up
// (gunId, the profile then; 0 none).
inline bool BackIntoLeft(const Switch* w, int gunHand, uint32_t gunId, uint32_t arrivingId) {
    return w && w->kind == SwitchKind::kBack && gunHand == 0 && gunId != 0 && arrivingId == gunId;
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
    if (in.hand[0].grenade || in.hand[1].grenade)
        return Why::kGrenade;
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
    if (in.kind[kKnifeSlot] == slotkeys::Kind::kMachete && !in.machete)
        return Why::kMachete;  // (Dima's, its switch off: not approved yet, the owner's word owed; the game's own ways)
    return Why::kNone;
}
// The refusals said with no double click (a line once a second): a gun, a grenade or a hand's item in a hand (as the holsters' places), the moments (a
// fight's squeezes never buzz: the owner's grips answer the fight), the game's own knife a moment ago. The rest buzz twice.
inline bool QuietWhy(Why w) {
    return w == Why::kGunInHand || w == Why::kGrenade || w == Why::kScripted || w == Why::kFight || w == Why::kQuickTime || w == Why::kSeat ||
           w == Why::kPick || w == Why::kHoldOff;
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
    // Each hand at the rib, and its grip: a fresh crossing of kTake (from under kArm), let go after kLetGoFrames under kLetGo. Not read: nothing known.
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
    // The knife's own switch on its way (Switch): its drawing hand opened (kLetGoFrames under kLetGo, or its grip unread), holding something, or
    // kGiveUpMs gone: its gun will stay at its place; past kSwitchKeepsMs the record is over.
    if (s.sw.kind != SwitchKind::kNone) {
        if (now < s.sw.atMs || now - s.sw.atMs > kSwitchKeepsMs) {
            s.sw = Switch{};
        } else if (s.sw.kind == SwitchKind::kShoulder && s.sw.keeps) {
            const int d = s.sw.side;
            if (d < 0 || d > 1 || now - s.sw.atMs >= kGiveUpMs || !s.grip[d].down || in.hand[d].carries)
                s.sw.keeps = false;
        }
    }
    // A fresh squeeze still in its window, not spent (freshCross: wherever it is; freshAt: at the rib): what may act on it now.
    const auto freshCross = [&](int h) {
        const Grip& gr = s.grip[h];
        return gr.down && gr.fresh && !gr.spent && now >= gr.crossAt && now - gr.crossAt <= kDrawWindowMs;
    };
    const auto freshAt = [&](int h) { return freshCross(h) && inside[h]; };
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
    const auto endDraw = [&]() {
        s.drawSlot = s.drawSide = -1;
        s.drawPlace = holster::Place::kNone;
    };
    const bool holdOff = s.holdOff && now < s.holdOff;
    const bool machete = known && in.kind[g] == slotkeys::Kind::kMachete && !in.machete;  // (the game's weapon Dima's machete, its switch off)
    bool shoulderAnswers[2] = {};
    switch (s.phase) {
    case Phase::kAway:
        if (knifeUp) {
            enterUp(1, Event::kUpByGame);  // (B, a script, a kit: the game's own hand)
            // Raised by the game itself (no key 6 of the mod's within kOwnKeyMs, no scripted moment: Night Shift's stairs guard, the knife forced 0.5 s
            // before its prompt on Fire): no put-back and no gun drawn at a shoulder for kHoldOffMs, quietly; the prompt holds it after.
            const bool ours = in.knifeKeyAt && now >= in.knifeKeyAt && now - in.knifeKeyAt <= kOwnKeyMs;
            if (!ours && !in.scripted) {
                s.holdOff = now + kHoldOffMs;
                o.holdOff = true;
            }
            break;
        }
        s.holdOff = 0;
        if (!in.on)
            break;
        for (int h = 0; h < 2; ++h) {
            if (!freshAt(h))
                continue;
            const Why why = DrawWhy(in, h);
            if (why != Why::kNone) {
                // (Quiet with a gun or a grenade in a hand, as the holsters' places are, and in a moment; a squeeze a module has is the module's, one
                // by a gun on the ground the take's: no word of the knife's, nothing claimed.)
                if (why != Why::kBusy && why != Why::kFloor)
                    refuse(h, why, QuietWhy(why));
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
            s.holdOff = 0;
            break;
        }
        const int k = s.hand;
        if (!s.left && !s.grip[k].in)
            s.left = true;
        // Never stuck (2026-12-09): with the knife up, a fresh squeeze at a gun's place (the shoulders, the launcher's) draws that gun by its key, the
        // knife going to the rib cage (weapon.txt "knifeshoulders": 1, the default, either hand; free by the hand without the knife; 0 none). The holsters
        // on; whether "knifehip" is on or not (the knife raised by the game, B or a script, is never a dead end). Its gun comes into the drawing hand if it
        // still squeezes as it comes (Switch, DrawArrives), else at its place (said by hands.cpp). A seen hand only: a guess of the runtime's draws
        // nothing here, and its squeeze isn't the knife's (Out::at false: the grasp or a prompt's use may have it). holster.h draws a guessed hand at a
        // shoulder only with "unseenshoulders 1", off by default; at the launchers' place it presumes one by default, and the knife's draw is stricter.
        if (in.holsters && in.body) {
            bool acted = false;
            for (int h = 0; h < 2 && !acted; ++h) {
                const Hand& hand = in.hand[h];
                if (hand.seen != holster::Seen::kSeen || inside[h])
                    continue;
                float placeSize = 1e9f;
                const holster::Place q = holster::PlaceAt(hand.at, set, &placeSize, 0.0f, true);
                if (q == holster::Place::kNone)
                    continue;
                const int qi = static_cast<int>(q);
                const int slot = qi >= 0 && qi < holster::kPlaces ? in.gunAt[qi] : -1;
                const int key = slot >= 0 ? slotkeys::KeyOfSlot(slot) : 0;
                const bool byHand = in.shoulders == Shoulders::kEither || (in.shoulders == Shoulders::kFree && h != k);
                shoulderAnswers[h] = byHand && key != 0 && hand.own;
                if (!freshCross(h))
                    continue;
                acted = true;
                Why why = !hand.own ? Why::kNotOwn : hand.busy ? Why::kBusy : Why::kNone;
                bool quiet = false;
                if (why == Why::kBusy) {
                    s.grip[h].spent = true;  // (a module's squeeze: theirs, nothing said)
                    break;
                }
                if (why == Why::kNone && in.shoulders == Shoulders::kOff)
                    why = Why::kShouldersOff;
                if (why == Why::kNone && !byHand)
                    why = Why::kKnifeHand;
                if (why == Why::kNone && (hand.grenade || hand.holds))
                    why = hand.grenade ? Why::kGrenade : Why::kGunInHand;
                if (why == Why::kNone)
                    why = MomentWhy(in);
                if (why == Why::kNone && in.prompt)
                    why = Why::kPrompt;  // (the prompt's: the grips answer it)
                if (why == Why::kNone && holdOff)
                    why = Why::kHoldOff;
                quiet = why == Why::kPrompt || QuietWhy(why);
                if (why == Why::kNone && key == 0)
                    why = Why::kNoGunThere;
                if (why != Why::kNone) {
                    refuse(h, why, quiet);
                    o.size = placeSize;
                    o.place = q;
                    break;
                }
                Grip& gr = s.grip[h];
                gr.spent = gr.claimed = true;
                s.phase = Phase::kReturning;
                s.since = now;
                s.again = false;
                s.fromSlot = g;
                s.drawSlot = slot;
                s.drawSide = h;
                s.drawPlace = q;
                s.sw = Switch{SwitchKind::kShoulder, slot, h, q, now, true};
                o.key = key;
                o.slot = slot;
                o.event = Event::kShoulderDraw;
                o.hand = h;
                o.size = placeSize;
                whereOf(h);
                o.place = q;
                o.sound = Sound::kDraw;
                o.click = true;
            }
            if (o.event != Event::kNone)
                break;
        }
        if (!in.on)
            break;
        // The other hand's fresh squeeze at the rib: the knife into that hand (it's the game's knife either way). Not in a moment; not while a prompt on
        // Fire waits for the knife (the squeeze is the prompt's then: the grips answer it, nothing claimed, said quietly); not Dima's machete with its
        // switch off.
        const int other = 1 - k;
        if (freshAt(other)) {
            Why why = HandWhy(in, other);
            if (why == Why::kNone)
                why = MomentWhy(in);
            if (why == Why::kNone && in.prompt)
                why = Why::kPrompt;
            if (why == Why::kNone && machete)
                why = Why::kMachete;
            if (why != Why::kNone) {
                if (why != Why::kBusy)
                    refuse(other, why, QuietWhy(why) || why == Why::kPrompt);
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
        // The knife's hand squeezed at the rib: its squeeze the knife's there (nothing else takes it), outside a moment (a fight's or a quick-time
        // event's squeeze is theirs); let go there, having left it: put back.
        if (freshAt(k) && MomentWhy(in) == Why::kNone)
            s.grip[k].spent = s.grip[k].claimed = true;
        if (letGo[k] && letGoSize[k] <= 1.0f && s.left) {
            Why why = HandWhy(in, k);
            if (why == Why::kBusy)
                why = Why::kNone;  // (a let-go: its squeeze is over whoever had it)
            if (why == Why::kNone)
                why = MomentWhy(in);
            if (why == Why::kNone && in.prompt)
                why = Why::kPrompt;
            if (why == Why::kNone && holdOff)
                why = Why::kHoldOff;
            if (why == Why::kNone && machete)
                why = Why::kMachete;
            const int slot = BackSlot(s, in);
            if (why == Why::kNone && slot < 0)
                why = Why::kNothingBack;
            if (why != Why::kNone) {
                refuse(k, why, QuietWhy(why));
                o.size = letGoSize[k];
                o.letGo = true;
                break;
            }
            s.phase = Phase::kReturning;
            s.since = now;
            s.again = false;
            s.fromSlot = g;
            endDraw();
            s.sw = Switch{SwitchKind::kBack, slot, k, holster::Place::kNone, now, false};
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
    case Phase::kReturning: {
        const bool byShoulder = s.drawSlot >= 0;
        if (!knifeUp) {
            s.phase = Phase::kAway;
            o.event = known ? Event::kGunBack : Event::kGone;
            o.byShoulder = byShoulder;
            o.hand = byShoulder ? s.drawSide : s.hand;
            o.place = s.drawPlace;
            if (!known)
                s.sw = Switch{};
            s.hand = -1;
            s.holdOff = 0;
            endDraw();
        } else if (now < s.since || now - s.since >= kGiveUpMs) {
            s.phase = Phase::kUp;
            s.left = !s.grip[s.hand].in;
            o.event = Event::kBackFailed;
            o.byShoulder = byShoulder;
            o.hand = s.hand;
            o.slot = byShoulder ? s.drawSlot : BackSlot(s, in);
            o.place = s.drawPlace;
            s.sw = Switch{};
            endDraw();
        } else if (!s.again && now - s.since >= kKeyAgainMs && g == s.fromSlot && MomentWhy(in) == Why::kNone) {
            const int slot = byShoulder ? s.drawSlot : BackSlot(s, in);
            if (slot >= 0) {
                s.again = true;
                o.key = slotkeys::KeyOfSlot(slot);
                o.slot = slot;
                o.event = Event::kBackAgain;
                o.byShoulder = byShoulder;
                o.place = s.drawPlace;
                o.hand = s.hand;
            }
        }
        break;
    }
    }
    // Each hand at the rib where it answers now (a draw there would be weighed, or the knife is the hand's or the other's to take), or at a gun's place
    // where a squeeze would draw that gun with the knife up (the door's use and the use key's tap yield there too), and the squeezes that are the knife's.
    const bool drawable = in.on && s.phase == Phase::kAway &&
                          (in.kind[kKnifeSlot] == slotkeys::Kind::kKnife || (in.kind[kKnifeSlot] == slotkeys::Kind::kMachete && in.machete)) &&
                          !in.hand[0].holds && !in.hand[1].holds && !in.hand[0].grenade && !in.hand[1].grenade && !in.gunLies;
    o.live = in.on && (drawable || s.phase != Phase::kAway);
    for (int h = 0; h < 2; ++h) {
        o.at[h] = (o.live && inside[h]) || shoulderAnswers[h];
        o.busy[h] = s.grip[h].claimed && s.grip[h].down;
    }
    // A fresh squeeze this frame inside the rib's own egg where the rib is nothing (cut away: a chest's, the belly's zone, a gun's place) or by a hand
    // the runtime only guesses there, or within kNearMore outside it (a near miss: how far), while the rib would answer it (a draw; a take by the hand
    // without the knife): said with where it was, once a second a hand (a squeeze a module has, or a gun on the ground's take, is theirs: nothing said).
    for (int h = 0; h < 2 && !o.miss && !o.nearMiss; ++h) {
        const Grip& gr = s.grip[h];
        const Hand& hand = in.hand[h];
        const bool answers = o.live && (s.phase == Phase::kAway || (s.phase == Phase::kUp && h != s.hand));
        if (!answers || !gr.down || !gr.fresh || gr.crossAt != now || inside[h] || !in.body || hand.seen == holster::Seen::kNone || !hand.own ||
            hand.busy || hand.floor || (o.event != Event::kNone && o.hand == h))
            continue;
        const bool inEgg = holster::Size(EggOf(set), hand.at) <= 1.0f;
        const float by = !inEgg && hand.seen == holster::Seen::kSeen ? NearBy(hand.at, set, 0.0f) : -1.0f;
        if (!inEgg && !(by > 0.0f))
            continue;
        if (s.missSaidAt[h] && now >= s.missSaidAt[h] && now - s.missSaidAt[h] < kSayEveryMs)
            continue;
        s.missSaidAt[h] = now;
        if (inEgg) {
            o.miss = true;
            o.missHand = h;
            o.missSeen = hand.seen == holster::Seen::kSeen;
            for (int i = 0; i < 3; ++i)
                o.missAt[i] = hand.at[i];
        } else {
            o.nearMiss = true;
            o.nearHand = h;
            o.nearBy = by;
            o.nearSize = holster::Size(EggOf(set), hand.at);
            for (int i = 0; i < 3; ++i)
                o.nearAt[i] = hand.at[i];
        }
    }
    // The knife's hand let go within kNearMore outside the rib's let-go egg, having left it: a near miss of the put-back (the knife stays), said so.
    if (!o.miss && !o.nearMiss && in.on && s.phase == Phase::kUp && o.event == Event::kNone && (s.hand == 0 || s.hand == 1)) {
        const int k = s.hand;
        const Hand& hand = in.hand[k];
        if (letGo[k] && s.left && in.body && hand.seen == holster::Seen::kSeen && hand.own && letGoSize[k] > 1.0f &&
            !(s.missSaidAt[k] && now >= s.missSaidAt[k] && now - s.missSaidAt[k] < kSayEveryMs)) {
            const float by = NearBy(hand.at, set, kLetGoMore);
            if (by > 0.0f) {
                s.missSaidAt[k] = now;
                o.nearMiss = true;
                o.nearLetGo = true;
                o.nearHand = k;
                o.nearBy = by;
                o.nearSize = holster::Size(EggOf(set), hand.at);
                for (int i = 0; i < 3; ++i)
                    o.nearAt[i] = hand.at[i];
            }
        }
    }
    o.knifeHand = knifeUp && (s.phase == Phase::kUp || s.phase == Phase::kReturning) ? s.hand : -1;
    return o;
}

// A new life, another level, a load: forgotten (the game's weapon read afresh says where the knife is).
inline void Clear(State& s) {
    s = State{};
}

}  // namespace knifehip
