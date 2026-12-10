#pragma once
// Empty hands: the player's own tracked hands at the controllers while the knife is the game's weapon and no gun is in hand (docs/research/knife.md,
// "Hands with the knife only (2026-12-02)").
//
// The owner in the headset at Uprising's start, 2026-12-02 (the knife alone in the kit, before the stab gives the AKS-74u): "This mission, I should
// have the full motion of my hands ... I don't have the VR motion of my hand. It's like I'm playing a flat screen game where my hand is there, but ...
// I can't twist and turn my hand." Why (build\logs\bf3vr_1202owner_1356.log, mod b01a563): with the knife the game's weapon free hands sleep (the
// knife has no gun profile), and skin.cpp's DrawArms gave every arms' draw back to the game whenever the M416 hadn't been drawn in the last 30 frames
// and no knife was drawn in a hand ("knifehand 0", the default then): the gloves, their bare forearms, the sleeves and the knife were the game's own
// first-person arm, drawn where the game holds it in front of the eye and turned with the head, in both eyes alike. The arms solved once a second in
// that log ("Bare arms: left wrist bent ...") are the bare-armed levels' (Semper Fidelis, The Great Destroyer: their 18108-index draw, DrawBareArms);
// Uprising's arms are the Marines' gloves (13755 from 15051), so that solve was drawn on nothing.
//
// Now (weapon.txt "emptyhands 1", the default; "emptyhands 0": the game's own arm and knife, as before): with the knife up and no gun in hand both
// gloves are the player's own at their controllers, placed as free hands place a hand with no gun (hands.cpp: the left glove's line-up, the right's
// its mirror; the fingers by the controller: the trigger the index, the grip the other three, the thumb on the stick), each arm solved from its hand
// (PlaceForearms, armik.h: the wrist bends and twists, the forearm follows, the sleeve whole to the shoulder, never stretched), and a hand whose
// controller isn't seen folded away (never the game's own hand of its knife pose at the view). The knife isn't drawn at all (its draws: knifehand.h's
// four): never floating at the view. The knife's own attack is the game's as ever (the trigger, a swing with "knifeswing", the stab's and the stealth
// kills' prompts): only what is drawn changes.
// Since the owner's look of 2026-12-02 (~17:30) the knife in the hand ("knifehand 1") is the default: these hands are its FALLBACK, on whenever the
// knife can't be drawn in a hand (its hand's controller unseen, the game's own hand not read with it yet, a switch's gun still drawn, ...: knifehand.h's
// gate refuses, kKnifeInHand isn't set) and on with "knifehand 0" (the old way).
//
// Only while the game draws its knife: the player's own first-person knife's draws (knifehand.h's, its own frame bone, the player's own palette, the
// first-person stencil) seen in the last kKnifeFrames frames, as well as the game's weapon read as the knife. The game's weapon changes at the key, but
// the game goes on drawing what was in hand as it lowers it (about 0.7 s), and a gun the mod doesn't stamp (a gun with no row, an opt-in row without its
// word: the 870 without "pumpbyhand", the SCAR-H without "scarh", ...) isn't "a gun drawn" to skin::GunDrawnFramesAgo: by the weapon alone, the
// hands would have been the player's at the controllers while the game still drew that gun at the view with no hand on it (the review of 2026-12-02).
// By the knife's own draws they are the player's only once the knife is up, and stay so as it goes down, never past its last draw.
// Not on (as before): a gun in hand or drawn lately (free hands' profile, a switch's bridge included; a gun the mod stamps drawn in the last kGunFrames
// frames); the knife drawn in a hand ("knifehand" on: its own path; Dima's machete too with its own switch on, "machetehand": knifehand.h); the
// machete otherwise (its switch off till the owner approves it: kniferows.h kMacheteApproval) but on Dima's levels, where it's his knife (Comrades,
// Kaffarov's start: hands.cpp takes it for the knife while his arms are drawn, skin::DimaArmsLately, its draws noted and left out as the knife's); a
// cutscene, a scripted turn or a
// fist fight (the stab's own scene is the game's arms: the owner's rule for scenes), and the calm after one (skin.cpp's bare hands' gate: 0.5 s after a
// cutscene, 3 s after a scripted turn); a bare-armed level (DrawBareArms has its own hands there); a level whose arms the mod can't draw (Dima's with
// weapon.txt "dimaarms 0": his own arm keeps its knife, never an empty fist of the game's at the view; with it on, the default, his arms are drawn by
// the Marines' rows, dimaarms.h, and are as the Marines' gloves here); the mod's hands
// off; weapon.txt "knifehold" measuring the game's own hold (its side-by-side pictures are of the game's hand).
// The knife going away (a switch away from it: the game's weapon another at the key while it goes on drawing the knife, lowering it): the hands stay
// the player's and the knife hidden while its draws go on, kGoingMs at most, never once a gun is drawn. The game's weapon read as none for a moment
// keeps the answer kUnknownMs. Through the first kGunFrames frames after a gun's last draw, free hands on that gun (their hands drawn by the mod, not
// the game's arm) and the knife already the game's weapon, the knife is hidden too (hideKnife), never the game's own knife at the view beside them;
// through the switch's bridge after that (free hands keep the gun 0.5 s with none drawn) the arms are the game's again, so its knife is drawn with them.
//
// Carried gear the hands don't know (2026-12-02 night, lane-next-1202): the same hands whenever the game's weapon is a thing carried in both hands that no
// hand of the mod's holds and no scripted scene is on: today the M224 mortar at Operation Guillotine's start (kGear; the Guillotine run, "Start, run 2":
// the game's first-person arms carrying it, locked to the view, 0 px between the eyes, for the first minute of play: the owner's rule, his own tracked
// hands outside scripted scenes, "no matter what"). Both gloves the player's own at their controllers as with the knife, the arms solved, and the carried
// thing never the game's carry flat at the view (hideGear: its own draws, kGear's, not drawn as the game draws them). Since 2026-12-03 it is drawn IN the
// hands (m224hold.h, hands.cpp's GearCarryStep, weapon.txt "gearcarry", on by default; docs/research/m224-carry.md section 8): the right hand carrying it
// as the game's own right hand holds it (measured from its recording, build\survey\M224_carry.bin), the left on its tube by its grip; neither hand seen,
// left out. Its use prompt is the left grip's (usepoint.h) as before, and its scene (DeployMortar, the player an actor) is the game's arms and mortar
// (kScripted). ON BY DEFAULT since the owner's play of 2026-12-03 (his own hands and the grip's set-down approved): weapon.txt "emptygear 0" makes
// hands.cpp read no gear (In::gear -1: the gate as before it, the carry the game's own).
// By its blueprint's name (GearOf: the slot's weapon, ammo::NameInSlot) and its own draws seen (GearDrawOf, the first-person stencil and the player's
// own palette: skin::GearDrawnFramesAgo), as the knife by its kind and draws. A gun the hands don't know (an opt-in row without its word: the SCAR-H
// without "scarh 1", the 870 without "pumpbyhand 1") is NOT gear: hidden, it would be fired unseen; its own row's word holds it.
// Pure, header only: tools/emptyhandstest.cpp runs it as hands.cpp does.

#include <cstdint>

namespace emptyhands {

// Carried gear: its blueprint's name (as ammo::NameInSlot reads the slot's weapon; letters and digits compared in any case) and its own first-person
// draws (index count and start: the colour, the round on it, the depth pass), left out while the hands are the player's.
struct GearDraw {
    unsigned count, start;
};
struct Gear {
    const char* blueprint;
    const char* name;
    GearDraw draws[3];
};
inline constexpr Gear kGear[] = {
    // The M224 mortar carried (Guillotine's start: Levels/SP_Bank/StartKitMortar, slot 0 alone): U_M224_SP, Weapons/Gadgets/M224/M224_SPOnly; its mesh
    // (weapons/gadgets/m224/m224_sponly_1p_mesh, m224-carry.md section 1): the body 13155/0, its bomb 696/13155, the depth pass 13851/13851, all three
    // seen drawn in the run (GUILLOTINE_RUN_CRITIC_2026-12-02.md, R1).
    {"Weapons/Gadgets/M224/M224_SPOnly", "the M224 mortar", {{13155, 0}, {696, 13155}, {13851, 13851}}},
};
constexpr int kGearCount = static_cast<int>(sizeof(kGear) / sizeof(kGear[0]));
// Two names alike by their letters and digits in any case ("Weapons/Gadgets/M224/M224_SPOnly" and "weapons/gadgets/m224/m224_sponly").
inline bool SameName(const char* a, const char* b) {
    if (!a || !b)
        return false;
    auto keep = [](char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); };
    auto low = [](char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c; };
    for (;;) {
        while (*a && !keep(*a))
            ++a;
        while (*b && !keep(*b))
            ++b;
        if (!*a || !*b)
            return !*a && !*b;
        if (low(*a) != low(*b))
            return false;
        ++a, ++b;
    }
}
// The gear a weapon's blueprint name is (kGear's index), -1 none.
inline int GearOf(const char* blueprint) {
    for (int g = 0; g < kGearCount; ++g)
        if (SameName(kGear[g].blueprint, blueprint))
            return g;
    return -1;
}
// The gear a draw is one of (kGear's index), -1 none.
inline int GearDrawOf(unsigned count, unsigned start) {
    for (int g = 0; g < kGearCount; ++g)
        for (const GearDraw& d : kGear[g].draws)
            if (d.count == count && d.start == start)
                return g;
    return -1;
}

enum class Mode : int { kOff = 0, kOn = 1 };
constexpr Mode kDefault = Mode::kOn;

constexpr int kGunFrames = 30;              // a gun drawn this many frames ago or fewer is in hand (skin.cpp's kGoneFrames, its DrawnLately)
// The knife's own draws seen this many frames ago or fewer: the game draws its knife (0 each frame it's up: session 2's knifehold paired 2878 frames in
// 40 s). Some slack for a frame or two the game draws without it (no flicker of the hands), little for a gun the mod doesn't stamp coming up after
// it with no hand on it (83 ms at 72 frames a second at most).
constexpr int kKnifeFrames = 6;
constexpr unsigned long long kGoingMs = 1500;   // the knife going away: the player's hands kept this long at most while its draws go on
constexpr unsigned long long kUnknownMs = 300;  // the game's weapon not read: the last answer kept this long

enum class Why : uint8_t {
    kNone,
    kOff,          // weapon.txt "emptyhands 0"
    kHandsOff,     // the mod's hands off
    kNotKnife,     // the game's weapon isn't the knife (a gun, a grenade, a gadget, the machete, nothing read)
    kGun,          // a gun in hand: free hands hold one (a switch's bridge too), or one the mod stamps was drawn lately
    kKnifeNotDrawn,  // the knife the game's weapon but its draws not seen lately: what was in hand still going down (a gun the mod may not know)
    kKnifeInHand,  // the knife drawn in a hand ("knifehand"): its own path
    kScripted,     // a cutscene, a scripted turn, a fist fight: the game's own arms
    kCalm,         // just after one (the bare hands' gate: 0.5 s after a cutscene, 3 s after a scripted turn)
    kBareArms,     // a bare-armed level: DrawBareArms's own hands
    kNoGloves,     // the arms drawn aren't ones the mod can draw (Dima's with "dimaarms 0"): the game's own arm and its knife
    kMeasuring,    // weapon.txt "knifehold": the game's own hold measured and pictured
    kGearNotDrawn, // carried gear the game's weapon but its draws not seen lately: what was in hand still going down, or it isn't up yet
};
inline const char* WhyWords(Why w) {
    switch (w) {
    case Why::kOff: return "weapon.txt \"emptyhands 0\"";
    case Why::kHandsOff: return "the mod's hands are off";
    case Why::kNotKnife: return "neither the knife nor carried gear the hands don't know is the game's weapon";
    case Why::kGun: return "a gun is in hand (or was drawn lately)";
    case Why::kKnifeNotDrawn: return "the knife isn't drawn yet (what was in hand still going down: the game's own arms with it)";
    case Why::kKnifeInHand: return "the knife is drawn in a hand (weapon.txt knifehand)";
    case Why::kScripted: return "a cutscene, a scripted turn or a fight (the game's own arms)";
    case Why::kCalm: return "just after a cutscene or a scripted turn (the game's arms a moment longer)";
    case Why::kBareArms: return "a bare-armed level (its own hands)";
    case Why::kNoGloves: return "the arms drawn aren't the Marines' gloves (another level's arms: the game's own arm and its knife)";
    case Why::kMeasuring: return "weapon.txt knifehold measures the game's own hold";
    case Why::kGearNotDrawn: return "the carried gear isn't drawn yet (what was in hand still going down: the game's own arms with it)";
    default: return "";
    }
}

struct In {
    Mode mode = kDefault;
    unsigned long long nowMs = 0;
    bool handsOn = false;      // the mod's hands on (hands.cpp's g_on)
    bool weaponKnown = false;  // the game's weapon read this frame (ammo::GameSlot)
    bool knife = false;        // ... and it's the knife (slotkeys::Kind::kKnife; the machete only on Dima's levels, his knife there: hands.cpp)
    bool gunProfile = false;   // free hands hold a gun (their profile, a switch's bridge included)
    int gunFramesAgo = -1;     // the last gun the mod stamps drawn so many frames ago (skin::GunDrawnFramesAgo; -1 none ever)
    int knifeFramesAgo = -1;   // the player's own first-person knife last drawn so many frames ago (skin::KnifeDrawnFramesAgo; -1 never)
    bool knifeInHand = false;  // the knife drawn in a hand (knifehand's gate)
    bool scripted = false;     // a cutscene, a scripted turn, a fist fight
    bool calm = false;         // the bare hands' gate allows (skin.cpp: no cutscene or scripted turn for a while)
    bool bareArms = false;     // a bare-armed level (skin::BareArmsLately)
    bool gloves = false;       // the Marines' gloves (or Dima's arms, dimaarms.h) drawn lately, the player's own (skin::MarineGlovesLately): the arms the mod can draw
    bool measuring = false;    // weapon.txt "knifehold" on
    int gear = -1;             // the game's weapon read this frame is carried gear (kGear's index: GearOf its blueprint's name), -1 not
    int gearFramesAgo = -1;    // that gear's own first-person draws last seen so many frames ago (skin::GearDrawnFramesAgo; -1 never)
};

struct State {
    bool on = false;                   // last frame's answer
    bool knifeWas = false;             // the game's weapon the knife, as last read (kept kUnknownMs through a read of none)
    int gearWas = -1;                  // ... carried gear, as last read (kept as long)
    unsigned long long unknownSince = 0;
    unsigned long long goingSince = 0; // the knife going away (the game's weapon another, the hands still the player's): since
};

struct Out {
    bool on = false;         // both gloves the player's own at their controllers, the arms solved (HandTargets::emptyHands)
    bool hideKnife = false;  // the player's own first-person knife not drawn (its four draws): on, or free hands drawn on a gun with the knife up
    bool hideGear = false;   // the carried gear's own draws not drawn (kGear's): on with the gear the game's weapon
    int gear = -1;           // on for carried gear: which (kGear's index), -1 the knife's
    bool going = false;      // on as the knife goes away (the game's weapon another, its draws still going on, no gun drawn)
    Why why = Why::kOff;     // kNone while on
};

inline bool GunDrawn(const In& in) {
    return in.gunFramesAgo >= 0 && in.gunFramesAgo <= kGunFrames;
}
inline bool KnifeDrawn(const In& in) {
    return in.knifeFramesAgo >= 0 && in.knifeFramesAgo <= kKnifeFrames;
}
// The carried gear's own draws seen lately (as the knife's: the game draws it every frame it's up).
inline bool GearDrawn(const In& in) {
    return in.gearFramesAgo >= 0 && in.gearFramesAgo <= kKnifeFrames;
}

// freeHandsOn: free hands awake with a gun this frame (their hands the mod's: a switch's first kGunFrames frames, its bridge after).
inline Out Step(State& s, const In& in, bool freeHandsOn = false) {
    Out o;
    // The game's weapon: read this frame, or the last read kept a moment (a frame's gap in the read is no switch).
    bool knife = s.knifeWas;
    int gear = s.gearWas;
    if (in.weaponKnown) {
        knife = in.knife;
        gear = in.knife ? -1 : in.gear;
        s.unknownSince = 0;
    } else {
        if (!s.unknownSince || in.nowMs < s.unknownSince)
            s.unknownSince = in.nowMs ? in.nowMs : 1;
        if (in.nowMs - s.unknownSince >= kUnknownMs)
            knife = false, gear = -1;
    }
    s.knifeWas = knife;
    s.gearWas = gear;
    const bool gunDrawn = GunDrawn(in);
    const bool knifeDrawn = KnifeDrawn(in);
    // What stops it whatever the weapon, in order.
    Why common = Why::kNone;
    if (in.mode == Mode::kOff)
        common = Why::kOff;
    else if (!in.handsOn)
        common = Why::kHandsOff;
    else if (in.scripted)
        common = Why::kScripted;
    else if (!in.calm)
        common = Why::kCalm;
    else if (in.bareArms)
        common = Why::kBareArms;
    else if (!in.gloves)
        common = Why::kNoGloves;
    else if (in.measuring)
        common = Why::kMeasuring;
    else if (in.knifeInHand)
        common = Why::kKnifeInHand;
    // The knife going away: on last frame, the game's weapon another now (read: not the knife), the knife's own draws still going on (lowered), no gun
    // drawn, kGoingMs at most.
    bool going = false;
    if (common == Why::kNone && s.on && !knife && in.weaponKnown && knifeDrawn && !gunDrawn && !in.gunProfile) {
        if (!s.goingSince)
            s.goingSince = in.nowMs ? in.nowMs : 1;
        going = in.nowMs - s.goingSince < kGoingMs;
    }
    if (!going)
        s.goingSince = 0;
    // Carried gear (kGear) up, never the knife's own refusals (its hand's path, its hold measured): the same hands, the gear not drawn.
    const bool gearUp = !knife && !going && gear >= 0 && gear < kGearCount;
    if (common != Why::kNone && !(gearUp && (common == Why::kKnifeInHand || common == Why::kMeasuring)))
        o.why = common;
    else if (!knife && !going && !gearUp)
        o.why = Why::kNotKnife;
    else if (in.gunProfile || gunDrawn)
        o.why = Why::kGun;
    else if (gearUp)
        o.why = GearDrawn(in) ? Why::kNone : Why::kGearNotDrawn;
    else if (!knifeDrawn)
        o.why = Why::kKnifeNotDrawn;
    else
        o.why = Why::kNone;
    o.on = o.why == Why::kNone;
    o.going = o.on && going;
    o.gear = o.on && gearUp ? gear : -1;
    o.hideGear = o.gear >= 0;
    // The knife hidden: with the hands the player's, or with free hands drawn on a gun drawn in the last kGunFrames frames while the knife is already the
    // game's weapon (a switch's first frames: the arms the mod's, never the game's knife at the view beside them). Not through the bridge after that: the
    // arms are the game's then (DrawArms and DrawLauncherRig place none with no gun drawn lately), and its knife goes with them.
    o.hideKnife = (o.on && o.gear < 0) || (common == Why::kNone && knife && freeHandsOn && gunDrawn);
    s.on = o.on;
    return o;
}

// The knife (or carried gear) up and no gun in hand, empty hands on (weapon.txt "emptyhands 1", not a bare-armed level; whatever else the gate says this frame): hands.cpp
// holds off the M416's sleeping mechanics, which run on the right controller's aim with free hands asleep whatever is in hand: its handguard's hold and
// the steer and blend that come of it, its pistol grip's blend, its charging handle, its shape's push on the glove (the review of 2026-12-02: a left
// squeeze 15 cm above and 25-47 cm ahead of the right hand took the handguard of no gun, turning the knife's look, and empty hands drew the glove on
// it). Taken before the gate's own step each frame (Update runs those mechanics first): the game's weapon as read now (or as last judged through a read
// of none), and the knife going away as last judged. With the game's arms drawn (a scene) it changes nothing seen; "emptyhands 0" and the bare-armed
// levels (the finished missions' knife fights) as before.
inline bool GunAsleep(const State& s, const In& in) {
    const bool knife = in.weaponKnown ? in.knife : s.knifeWas;
    const int gear = in.weaponKnown ? (in.knife ? -1 : in.gear) : s.gearWas;
    const bool up = ((knife || s.goingSince != 0) && KnifeDrawn(in)) || (!knife && gear >= 0 && gear < kGearCount && GearDrawn(in));
    return in.mode == Mode::kOn && in.handsOn && !in.bareArms && up && !in.gunProfile && !GunDrawn(in);
}
// What GunAsleep found up, for its line: the carried gear's name when that is the game's weapon (read now, or as last judged), else "the knife".
inline const char* UpName(const State& s, const In& in) {
    const bool knife = in.weaponKnown ? in.knife : s.knifeWas;
    const int gear = in.weaponKnown ? (in.knife ? -1 : in.gear) : s.gearWas;
    return !knife && gear >= 0 && gear < kGearCount ? kGear[gear].name : "the knife";
}

}  // namespace emptyhands
