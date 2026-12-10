#pragma once
// The knife's and the claymore's slots on the controllers (THE KNIFE: docs/research/missions/PLAN.md A14; Night Shift's E7; docs/research/knife.md). The
// game raises them by keys none of the mod's controls pressed (input.cpp has 1, 2 and 4: the rifle, the secondary, the launcher), so the knife (slot 7)
// came only by the game's own forced changes, and the claymore (slot 4: Night Shift's mall defence, whose kit adds it and selects it) never again once
// switched away from (and holding it no more is what starts the waves there). B on the right hand, on every controller with one (Quest 3 and 2, Index,
// the Steam Frame, the Touch layout's others; not Windows Mixed Reality's or the Vive's), pressed nothing since 2026-11-05 (the right stick's stance and
// the head's crouch took over its crouch). With weapon.txt "slotkeys 1" (off by default: never tried in the game, and the owner's way to the knife is
// the left hip, knifehip.h; the review of 1863003):
//   - B tapped (let go within kHoldMs): the knife out (key 6); tapped with the knife up: the gun it was taken out from back (its own key);
//   - B held kHoldMs (Y held's swap time): the claymore out (key 3); held with it up: the gun before back. NOT YET: what the game's key 3 does in play
//     is unmeasured (kClaymoreKey below: the game's data marks it "fire and switch back", as G's throw and F's quick knife), so B held sends nothing,
//     either way, and says why, until a film at Night Shift's mall measures it.
// Never a key blind: key 6 raises whatever slot 7 holds (The Great Destroyer's handcuffs are a slot-7 weapon too), and key 3 the game's static gadget
// as well (EIAStaticGadget: slots 2 and 3, Rock and a Hard Place's grenade launcher under the rifle), so each goes only with the knife or the machete in
// slot 7, or the claymore in slot 4 and slots 2 and 3 empty, by their blueprints' names. Nothing in a scripted moment or a fist fight (the game picks
// the weapon there), nor while the gun lies on the ground (as the D-pad's picks: it's drawn there only while it's the game's weapon), nor with a pick's
// key still down or the grenade launcher's shot under way. A pick of B's is the game's switch alone, never one of the user's picks for the holsters
// (input.cpp's NotePick: a gun put away at its shoulder before the knife came out is back at its shoulder after it, the hands as they were).
// The game's own keys (the game's data and the owner's settings, alike): Input/SoldierWeaponSwitching.txt's DirectSwitchMap: EIASelectWeapon7 ->
// wsMeleeWeapon (slot 7), EIASelectWeapon4 -> wsSlot4 (FireAndSwitchBackToPrev); Input/VeniceSoldierInputConcepts.txt's Win32 map and the owner's
// Documents\Battlefield 3\settings\PROF_SAVE_profile (GstKeyBinding.infantry.*): ConceptSelectInventoryItem7 key 6 (scan 0x07),
// ConceptSelectInventoryItem4 key 3 (scan 0x04), ConceptSwitchToStaticGadget key 3 too (scan 0x04), ConceptSelectInventoryItem5 key 4 (0x05: the
// launcher's slot 5, as input.cpp has it), items 1 and 2 keys 1 and 2. Pure, header only (tools/knifetest.cpp).

#include <cstdint>
#include <initializer_list>

#include "knifeprompt.h"

namespace slotkeys {

constexpr int kSlots = 10;
constexpr int kKnifeSlot = 7, kClaymoreSlot = 4;  // wsMeleeWeapon, wsSlot4 (the Silenced kit's knife in WeaponSlot_7; the claymore kit's in WeaponSlot_4)
constexpr unsigned long long kHoldMs = 700;       // B held this long: the claymore (input.cpp's kHoldToSwap, Y held's swap)

// What only the game in play gives, with where it comes from: false until a film fills it in here (and the words say what it showed).
struct Row {
    const char* what;
    const char* from;
    bool measured;
};
// The claymore's key. The game's data: Input/SoldierWeaponSwitching.txt's DirectSwitchMap gives EIASelectWeapon4 (key 3) -> wsSlot4 with
// FireAndSwitchBackToPrev True, UseQuickSwitch False, SwitchBackToPrevMaxTimePressed 0 (line 340), the flag EIAThrowGrenade (G, line 368) and
// EIAMeleeAttack (F, line 375) carry, whose keys use the weapon at once and go back; keys 1, 2, 4 and 6 have it False (the knife's key 6 raises the
// knife to keep). So key 3 may place a claymore at once, or raise it and switch back to the gun after one placement, and at Night Shift's mall the
// waves start once the claymore isn't held any more (polled once a second: docs/research/missions/nightshift.md). Until measured, B held sends nothing
// either way: the claymore out or put away (none of B's keys may bring it back), said with this row's words.
constexpr Row kClaymoreKey = {
    "what the game's key 3 (slot 4, the claymore) does in play: raised to be placed, placed at once, or back to the gun by itself after one",
    "a film at Night Shift's mall defence: the slots and the claymores left before and after key 3 and after one placement, the gun up after it, and "
    "when wave 1 starts (docs/research/knife.md section 3, the Night Shift paragraph after the runbook's \"After.\")",
    false};

// A slot's weapon by its blueprint's name (ammo::NameInSlot): the knife and the machete (knifeprompt.h), the claymore (the guns' table's
// weapons/gadgets/claymore/claymore), another (a gun, a grenade, the handcuffs), nothing carried.
enum class Kind : uint8_t { kNone, kKnife, kMachete, kClaymore, kOther };
inline Kind KindOf(bool carried, const char* blueprint) {
    if (!carried)
        return Kind::kNone;
    if (knifeprompt::SameName(blueprint, "Weapons/Gadgets/Claymore/Claymore"))
        return Kind::kClaymore;
    switch (knifeprompt::MeleeOf(blueprint)) {
    case knifeprompt::Melee::kKnife: return Kind::kKnife;
    case knifeprompt::Melee::kMachete: return Kind::kMachete;
    default: return Kind::kOther;  // (a name not read: carried, so taken as another weapon)
    }
}
inline bool Melee(Kind k) {
    return k == Kind::kKnife || k == Kind::kMachete;
}
inline const char* KindName(Kind k) {
    switch (k) {
    case Kind::kKnife: return "the knife";
    case Kind::kMachete: return "the machete";
    case Kind::kClaymore: return "the claymore";
    case Kind::kOther: return "a gun";
    default: return "nothing";
    }
}

// The game's key for a slot (0 none) and its DirectInput scan code (0 none): 0 key 1, 1 key 2, 4 key 3, 5 key 4, 7 key 6.
constexpr int KeyOfSlot(int slot) {
    switch (slot) {
    case 0: return 1;
    case 1: return 2;
    case 4: return 3;
    case 5: return 4;
    case 7: return 6;
    default: return 0;
    }
}
constexpr unsigned short ScanOfKey(int key) {
    switch (key) {
    case 1: return 0x02;
    case 2: return 0x03;
    case 3: return 0x04;
    case 4: return 0x05;
    case 6: return 0x07;
    default: return 0;
    }
}

// The launcher pick's slot (input.cpp's LauncherSlot: the D-pad's and the trackpads' launcher pick; Touch's menu button and Y held toward it): slot 1
// whenever it holds a weapon, as before 2026-12-09 (Rock and a Hard Place's Stinger once taken up, Swordbreaker's Mk11, a second gun picked up), else
// slot 5; but slot 5 where slot 5's gun is a launcher and slot 1's is known to be none (Operation Guillotine's plaza: the M4A1, the 870 MCS in slot 1,
// the Javelin in slot 5; the old rule raised the 870 and no button brought the Javelin back, the owner 2026-12-09). carried1: ammo::SecondaryCarried;
// known1: slot 1's gun is in the guns' table (ammo::RowInSlot(1)); launcher1, launcher5: ammo::LauncherInSlot. A slot 1 gun not known (its name not read
// yet, or one the table lacks) keeps slot 1, as before.
constexpr int LauncherPickSlot(bool carried1, bool known1, bool launcher1, bool launcher5) {
    return carried1 && (launcher1 || !known1 || !launcher5) ? 1 : 5;
}
// Y held's and the swap button's way (input.cpp): toward the launcher pick from slot 0 (the rifle up), toward the rifle from the launcher pick's own
// slot; from any other slot (the M320 in 2, a grenade in 6, the knife in 7, Rock's SMAW in 5 with the Stinger carried in 1) or the game's slot not read
// (-1), the toggle as before (the review of 2026-12-09: Rock exactly as today for Quest players, whose only switch is Y held).
constexpr bool SwapToLauncher(int gameSlot, int launcherSlot, bool toggle) {
    return gameSlot == 0 ? true : gameSlot == launcherSlot ? false : toggle;
}
// Three guns to go between: the launcher pick raises slot 5 (a launcher there) and slot 1 carries a gun the guns' table knows is no launcher, so neither
// the launcher pick nor the rifle's first press reaches slot 1 (Operation Guillotine's plaza: the M4A1, the 870 MCS, the Javelin). launcherSlot:
// LauncherPickSlot's answer; carried1: ammo::SecondaryCarried.
constexpr bool ThreeGuns(int launcherSlot, bool carried1) {
    return launcherSlot == 5 && carried1;
}
// Y held's and the swap button's slot (input.cpp's PickAsked; Touch's menu button and Y held are the only picks on the Quest, which has no D-pad and no
// trackpads: the review of 2026-12-09). With three guns (ThreeGuns) the three in turn: from the rifle (slot 0) the launcher (5), from the launcher slot
// 1's gun, from slot 1's gun the rifle, so each comes up with at most two presses on every controller; from any other slot (a grenade in 6, the knife in
// 7) or the game's slot not read (-1), the toggle (true: the launcher, false: the rifle). Everywhere else SwapToLauncher's way, as before: the launcher
// pick's slot or the rifle (Rock and a Hard Place, the SMAW then the Stinger; Swordbreaker's Mk11; slot 1 empty).
constexpr int SwapSlot(int gameSlot, int launcherSlot, bool carried1, bool toggle) {
    return ThreeGuns(launcherSlot, carried1) && gameSlot == 0   ? 5
           : ThreeGuns(launcherSlot, carried1) && gameSlot == 5 ? 1
           : ThreeGuns(launcherSlot, carried1) && gameSlot == 1 ? 0
           : SwapToLauncher(gameSlot, launcherSlot, toggle)     ? launcherSlot
                                                                : 0;
}
// The rifle pick's slot (the D-pad's and the trackpads' rifle pick; Y held and the swap button never come here): slot 0; but with three guns
// (ThreeGuns: Guillotine's 870 MCS, which the launcher pick no longer raises) slot 1 at its second press within kRifleTwiceMs, the rifle up in a hand
// at both (the game's slot 0, and a hand holding it: hands::HoldsGun, so neither put away at its place nor lying on the ground). rifleInHand: that hand;
// sinceUpPressMs: since the rifle pick's last press with the rifle up in a hand that raised it (input.cpp's g_rifleUpPressAt, RifleUpPress; ~0 none).
// So the rifle put away at its place is drawn by its pick (slot 0, holsters' PickIsOwnSlot: the review of 2026-12-09, the M4A1 at the right shoulder
// went to the 870 instead), and presses a second or more apart, a player making sure, keep the rifle (his plaza run pressed it 3.8 s apart and then
// 1.0 s apart with the M4A1 up, 06:36:36, 06:36:40, 06:36:41). Everywhere else the launcher pick is slot 1's or slot 1 is empty: slot 0.
constexpr unsigned kRifleTwiceMs = 500;
constexpr int RiflePickSlot(int launcherSlot, bool carried1, int gameSlot, bool rifleInHand, unsigned long long sinceUpPressMs) {
    return ThreeGuns(launcherSlot, carried1) && gameSlot == 0 && rifleInHand && sinceUpPressMs <= kRifleTwiceMs ? 1 : 0;
}
// A rifle pick's press that a second press may follow (input.cpp keeps its time): the rifle up in a hand and the press raising it (slot 0), not one
// that raised slot 1 (a third press in the window is a first again).
constexpr bool RifleUpPress(int gameSlot, bool rifleInHand, int slot) {
    return gameSlot == 0 && rifleInHand && slot == 0;
}

// Why B tapped or held sent nothing.
enum class Why : uint8_t {
    kNone,
    kOff,          // weapon.txt "slotkeys 0"
    kScripted,     // a scripted moment: the game picks the weapon
    kFight,        // a fist fight runs
    kBusy,         // a pick's key still down, or the grenade launcher's shot under way
    kRifleLies,    // the gun on the ground or flying into a hand: no pick till a hand has it
    kUnknown,      // the game's weapon's slot isn't known now
    kNoKnife,      // slot 7 holds no knife or machete
    kNoClaymore,   // slot 4 holds no claymore
    kGadgetToo,    // key 3 would raise slot 2's or 3's gadget too (the static gadget's key)
    kNothingBack,  // the knife or the claymore up, and no gun a key raises to go back to
    kUnmeasured,   // B held: what the game's key 3 does in play isn't measured yet (kClaymoreKey)
};
inline const char* WhyWord(Why w) {
    switch (w) {
    case Why::kUnmeasured:
        return "what the game's key 3 does in play isn't measured yet (its data: \"fire and switch back\", as G's throw: it may place a claymore at "
               "once or switch back after one), so B held sends nothing yet";
    case Why::kOff: return "weapon.txt \"slotkeys 0\"";
    case Why::kScripted: return "a scripted moment: the game picks the weapon";
    case Why::kFight: return "a fist fight runs";
    case Why::kBusy: return "a pick's key is still down, or the grenade launcher's shot is under way";
    case Why::kRifleLies: return "the gun is on the ground: pick it up first";
    case Why::kUnknown: return "the game's weapon isn't known now";
    case Why::kNoKnife: return "slot 7 holds no knife or machete";
    case Why::kNoClaymore: return "slot 4 holds no claymore";
    case Why::kGadgetToo: return "key 3 would raise the gadget in slot 2 or 3 too";
    case Why::kNothingBack: return "no gun to go back to (the keys reach slots 0, 1 and 5)";
    default: return "";
    }
}

struct In {
    unsigned long long nowMs = 0;
    bool on = true;            // weapon.txt "slotkeys 0/1" (1, the default)
    bool read = false;         // B read this frame (the session focused, bf3 in front)
    bool b = false;            // ... and down
    int gameSlot = -1;         // the game's weapon's slot (ammo::GameSlot; -1 not known)
    Kind kind[kSlots] = {};    // each slot's weapon
    bool scripted = false;     // a scripted moment (a cutscene's camera, or the game turning the look with no gun in hand as that began)
    bool fight = false;        // a fist fight runs (input.cpp's QteFightLive)
    bool rifleLies = false;    // free hands: the gun on the ground or flying into a hand (input.cpp's D-pad rule: !HoldsGun && !GunStowed)
    bool busy = false;         // a pick's key still down (input.cpp's g_selectScan), or the grenade launcher's shot under way
    // The claymore's key measured: always kClaymoreKey's own (input.cpp never sets it); knifetest sets it to run the hold's rules as they'll be once
    // the row is filled.
    bool claymoreMeasured = kClaymoreKey.measured;
};

struct State {
    bool down = false;              // B down (since)
    bool holdDone = false;          // ... its hold made already this press
    unsigned long long since = 0;
    int back = -1;                  // the gun the knife or the claymore was taken out from: the last slot 0, 1 or 5 the game had with a gun in it
};

struct Out {
    bool tap = false, hold = false;  // B tapped, or held kHoldMs, this frame
    int key = 0;                     // the key to send (0 none), its scan code (slotkeys::ScanOfKey), the slot it raises
    int slot = -1;
    Kind kind = Kind::kNone;         // what it raises
    bool toGun = false;              // ... the gun the knife or the claymore came out from
    Kind from = Kind::kNone;         // what's put away (toGun: the knife, the machete, the claymore)
    Why why = Why::kNone;            // tapped or held with nothing sent: why
};

// The gun to go back to: the one the knife or the claymore came out from, else the first gun in slot 0, 1 or 5 (-1 none).
inline int BackSlot(const State& s, const In& in) {
    if (s.back >= 0 && s.back < kSlots && KeyOfSlot(s.back) && in.kind[s.back] == Kind::kOther)
        return s.back;
    for (int slot : {0, 1, 5})
        if (in.kind[slot] == Kind::kOther)
            return slot;
    return -1;
}

inline Out Step(State& s, const In& in) {
    Out o;
    const unsigned long long now = in.nowMs;
    const int g = in.gameSlot;
    if (g >= 0 && g < kSlots && KeyOfSlot(g) && (g == 0 || g == 1 || g == 5) && in.kind[g] == Kind::kOther)
        s.back = g;  // (the gun up: the one B brings back)
    // B: a tap (let go within kHoldMs), a hold (kHoldMs, once a press). Not read: let go, nothing (no tap of a press not seen ending).
    const bool b = in.read && in.b;
    if (!in.read) {
        s.down = false;
    } else if (b && !s.down) {
        s.down = true;
        s.holdDone = false;
        s.since = now;
    } else if (b) {
        if (now < s.since) {
            s.since = now;  // (a clock gone back: the press counted from now)
        } else if (!s.holdDone && now - s.since >= kHoldMs) {
            s.holdDone = true;
            o.hold = true;
        }
    } else if (s.down) {
        s.down = false;
        o.tap = !s.holdDone;
    }
    if (!o.tap && !o.hold)
        return o;
    // What it asks for: the tap the knife (slot 7), the hold the claymore (slot 4); with that one up, the gun before. The hold not while its key is
    // unmeasured, whatever is up (kClaymoreKey).
    if (!in.on)
        o.why = Why::kOff;
    else if (o.hold && !in.claymoreMeasured)
        o.why = Why::kUnmeasured;
    else if (in.scripted)
        o.why = Why::kScripted;
    else if (in.fight)
        o.why = Why::kFight;
    else if (in.busy)
        o.why = Why::kBusy;
    else if (in.rifleLies)
        o.why = Why::kRifleLies;
    else if (g < 0 || g >= kSlots)
        o.why = Why::kUnknown;
    if (o.why != Why::kNone)
        return o;
    const Kind up = in.kind[g];
    const bool back = o.tap ? Melee(up) : up == Kind::kClaymore;
    if (back) {
        const int slot = BackSlot(s, in);
        if (slot < 0) {
            o.why = Why::kNothingBack;
            return o;
        }
        o.toGun = true;
        o.from = up;
        o.slot = slot;
        o.kind = in.kind[slot];
        o.key = KeyOfSlot(slot);
        return o;
    }
    if (o.tap) {
        if (!Melee(in.kind[kKnifeSlot])) {
            o.why = Why::kNoKnife;
            return o;
        }
        o.slot = kKnifeSlot;
    } else {
        if (in.kind[kClaymoreSlot] != Kind::kClaymore) {
            o.why = Why::kNoClaymore;
            return o;
        }
        if (in.kind[2] != Kind::kNone || in.kind[3] != Kind::kNone) {
            o.why = Why::kGadgetToo;
            return o;
        }
        o.slot = kClaymoreSlot;
    }
    o.kind = in.kind[o.slot];
    o.key = KeyOfSlot(o.slot);
    return o;
}

// Everything let go from outside (bf3 not in front, the headset off): a press under way is no tap.
inline void Stop(State& s) {
    s.down = false;
    s.holdDone = false;
}

}  // namespace slotkeys
