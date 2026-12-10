// Operation Guillotine's start: the M224 mortar carried (Levels/SP_Bank/StartKitMortar: the mortar alone in slot 0, no slot 1, InputRestriction 3A43:
// no fire, zoom, jump, stance change, reload, prone, melee, grenade, weapon change), its set-up prompt (ID_H_INT_SP_BANK_MOUNT_MORTAR: EIAInteract, a
// press, 2 m, 360 degrees, one use) and the scene it starts (DeployMortar, the player an actor), the SCAR-H kit given 11 s into that scene: what every
// rule of the mod does with them, without the game (docs/research/m224-carry.md). Since 2026-12-03 (the owner's play of the carry with his own hands),
// weapon.txt "emptygear" ON by default: the carry is the player's own tracked hands (empty hands' carried gear: emptyhands.h kGear, c7), never the game's
// carry arms at the view, and the mortar drawn IN them (m224hold.h, weapon.txt "gearcarry", on by default: c8): the right hand carrying it as the game's
// own right hand holds it, the left on its tube by its grip; "emptygear 0" the game's carry, as before. Each check prints PASS or FAIL (or SKIP), then
// the totals; the exit code is the number failed.
//   c1  its row (recoilguns.h, by its blueprint's name): no gun sway, no recoil, no body, no shape: no held gun (the profile none, the hands asleep for
//       it); bulletspeed never writes it (no bullet's kind)
//   c2  its slot as holsters read it (holster.h): gear, never at a holster (no role, no place), whatever slot; a kit of it alone is a level's kit still
//       (KitRole's gearToo), so the level before's memo goes at a new life on Guillotine (KitCheck)
//   c3  the SCAR-H kit given 11 s into DeployMortar, as a script's kit (KitSwap): on no shoulder ("kitguns none", the default), or by its slot with
//       "kitguns holster" (the SCAR-H the right's, the 870 the left's); the mortar before it gear: nothing of it carried over
//   c4  the set-up prompt a hand's (usepoint.h ByHand: the interact key, a press, 2 m, IET_None), by a click anywhere and by reach and hold alike; no gun
//       given by it (only the reload key's prompts give one): answered with the game's carry in the arms; the jump key's prompts never a hand's
//   c4b a click of either hand sets it up, the carrier's too (lane-doorclick-1209: the owner's run of 2026-12-09 06:18:26-30, his right's four clicks
//       "its hand holds something", his left's two given up as moved by the belly): usepoint.h at 72 Hz with hands.cpp's inputs (the carrier hand
//       empty for the use, UseGearHand; the grasp's gun with free hands asleep a gun in a hand; the near-gun rule off): the right's click asked as it's
//       let go, the left's moving a little by the belly too; a squeeze held from before and moved by the belly never (letting go of the tube alone is
//       no click); hands.cpp's gear-hand lines word for word
//   c5  the sources: no held row for its mesh (skin.cpp: its body 13155 in no kHeldKinds row), DrawArms' first rule (the game's own arms with no gun of
//       the mod's drawn lately, unless empty hands: c7's), the hands asleep counting the right hand as the game's gun's (a prompt's free hand the left),
//       a stance key the game doesn't take given up (stance.h)
//   c6  its mesh (build\gamemesh\m224_sponly_1p_mesh: gamesounds --mesh; SKIP without it): its three sections on seven skeleton bones and its bomb's
//       own, the bomb 60 mm across, nothing of it a held gun's draw
//   c7  the carry with empty hands (emptyhands.h): the mortar's blueprint and its three draws are carried gear's; with it up and drawn, no gun, no scene,
//       the hands are the player's own and the game's carry of it not drawn at the view; its scene (DeployMortar) the game's arms and mortar; the SCAR-H
//       after it no gear
//   c8  the carry in the hands (m224hold.h): its rows rigid and one carry (the left palm on the right the same through either row), the hands' tables on
//       their palms; against the recording (build\survey\M224_carry.bin; SKIP without it) every paired frame within 1 mm and 0.1 degrees of the rows,
//       the fingers within 1 mm of the tables; against the mesh (SKIP without it) both palms on the tube, 15 to 45 mm off its surface (the glove and
//       the wrap); who carries it (the right, the left alone, neither); the left's take and let-go on the tube; its draws placed by one rigid move, the
//       depth pass's round folded, a hidden frame refused; the sources: emptygear and gearcarry on by default, the draw and the step wired
// Usage: m224carrytest [build folder]   (from the project folder or the worktree: it reads src\*.cpp there)

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "../src/bulletspeed.h"
#include "../src/emptyhands.h"
#include "../src/holster.h"
#include "../src/m224hold.h"
#include "../src/recoilguns.h"
#include "../src/usepoint.h"

namespace {

int g_counted = 0, g_failed = 0, g_skipped = 0;
void Check(bool ok, const char* what) {
    ++g_counted;
    g_failed += ok ? 0 : 1;
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
}
void Skip(const char* what) {
    ++g_skipped;
    std::printf("SKIP %s\n", what);
}
std::string ReadText(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    std::string text{std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()}, out;
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}
std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}

constexpr const char* kMortar = "Weapons/Gadgets/M224/M224_SPOnly";

// ---- c1 ----
void C1() {
    const recoilguns::Row* row = recoilguns::ByName(kMortar);
    Check(row && row->kind == recoil::Kind::kNone && row->body == 0 && row->shape == nullptr && row->kick.back.peak == 0.0f && row->kick.rise.peak == 0.0f &&
              row->kick.lift.peak == 0.0f,
          "c1 recoilguns.h: the M224 by its blueprint, kind none, no kick, no body, no shape: no held gun (the profile none: the hands asleep for it)");
    Check(row && !bulletspeed::BulletKind(row->kind) && bulletspeed::RoundOf(row, 30.0f) == nullptr,
          "c1 bulletspeed: never written (no bullet's kind, no round of its own)");
}

// ---- c2 ----
void C2() {
    holster::Settings s;
    holster::SlotIn slots[holster::kSlots];
    slots[0].carried = true, slots[0].gear = true, slots[0].kind = holster::NameKey(kMortar);
    holster::CopyName(slots[0].name, "M224 mortar");
    Check(holster::KitRole(slots, s, 0) == holster::Role::kNone && holster::KitRole(slots, s, 0, true) == holster::Role::kPrimary,
          "c2 the mortar alone in slot 0: gear, no role (never at a holster); as a gun only for the kit's level test (gearToo: the primary's slot)");
    holster::Place places[holster::kSlots];
    holster::PlacesOf(slots, s, places);
    bool none = true;
    for (const holster::Place p : places)
        none = none && p == holster::Place::kNone;
    Check(none, "c2 no slot has a place: nothing at either shoulder, behind the neck or anywhere (a squeeze there draws nothing of it)");

}

// ---- c3 ----
void C3() {
    holster::Settings s;
    holster::SlotIn slots[holster::kSlots];
    slots[0].carried = true, slots[0].known = false, slots[0].kind = holster::NameKey("Weapons/SCAR-H/SCAR-H");
    holster::CopyName(slots[0].name, "SCAR-H");
    slots[1].carried = true, slots[1].kind = holster::NameKey("Weapons/Remington870/Remington870MCS");
    holster::CopyName(slots[1].name, "870 MCS");
    holster::State st;
    const holster::Role scar = holster::KitSwap(s, slots, st, 0, holster::Role::kNone, "M224 mortar");
    const holster::Role r870 = holster::KitSwap(s, slots, st, 1, holster::Role::kNone, "");
    Check(scar == holster::Role::kNone && r870 == holster::Role::kNone,
          "c3 the SCAR-H kit 11 s into DeployMortar (\"kitguns none\", the default): the SCAR-H and the 870 on no shoulder (the game's slots; a hand puts them on one)");
    holster::Settings h;
    h.kitHolster = true;
    holster::State st2;
    const holster::Role scarH = holster::KitSwap(h, slots, st2, 0, holster::Role::kNone, "M224 mortar");
    const holster::Role r870H = holster::KitSwap(h, slots, st2, 1, holster::Role::kNone, "");
    Check(scarH == holster::Role::kPrimary && r870H == holster::Role::kSecondary,
          "c3 with \"kitguns holster\": by their slots (the mortar before it gear: no role to carry over): the SCAR-H the right shoulder's, the 870 the left's");
}

// ---- c4 ----
void C4() {
    // ID_H_INT_SP_BANK_MOUNT_MORTAR (Intro_LOG.txt): EIAInteract, HoldToInteractTime 0, UseWithinRadius 2.0, IET_None, MaxUses 1.
    const int kIetNone = 0;
    Check(usepoint::ByHand(usepoint::kActionInteract, kIetNone, 0.0f, 2.0f, true) && usepoint::ByHand(usepoint::kActionInteract, kIetNone, 0.0f, 2.0f, false),
          "c4 the mortar's set-up prompt a hand's: the interact key, a press, 2 m (by a click anywhere, and by reach and hold)");
    Check(usepoint::ByHand(usepoint::kActionInteract, kIetNone, 0.0f, 2.0f, true) && usepoint::kActionInteract != usepoint::kActionReload,
          "c4 it gives no gun (the interact key's, not the reload key's): answered with the game's carry in the arms, no gun to put down first");
    const int kJumpAction = 20;  // (any action but the reload and interact keys': the rift's and the low wall's prompts are on the jump key)
    Check(!usepoint::ByHand(kJumpAction, kIetNone, 0.0f, 3.0f, true), "c4 a prompt on another key (the jump key's climbs) never a hand's: its own button");
    Check(!usepoint::ByHand(usepoint::kActionInteract, kIetNone, 0.5f, 2.0f, true),
          "c4 a hold prompt never a hand's (the mortar's is a press: HoldToInteractTime 0)");
}

// ---- c5 ----
bool Has(const std::string& text, const char* line) {
    return text.find(line) != std::string::npos;
}
void C5() {
    const std::string skin = ReadText("src\\skin.cpp"), hands = ReadText("src\\hands.cpp"), stance = ReadText("src\\stance.h");
    if (skin.empty() || hands.empty() || stance.empty()) {
        Skip("c5 the sources (src\\skin.cpp, hands.cpp or stance.h not there: run from the project folder or the worktree)");
        return;
    }
    // No kHeldKinds row with the mortar's body (13155) or its bomb's (696): the mortar is no held gun.
    const size_t rows = skin.find("constexpr HeldKind kHeldKinds[] = {"), end = skin.find("\n};", rows);
    const std::string table = rows != std::string::npos && end != std::string::npos ? skin.substr(rows, end - rows) : "";
    Check(!table.empty() && table.find("13155") == std::string::npos && table.find("{696,") == std::string::npos,
          "c5 skin.cpp: no held row for the mortar's mesh (13155/0): a gun the hands don't know");
    // (The rule's start and its return, whatever follows its gun test on that line: main since 2bade43 keeps the arms the mod's for the knife's hand and a
    // grenade throw's hold too, "&& g_knifeHandsNow ... < 0 && !throwHold", neither of them with the mortar: both off by default, and no grenade in its kit.)
    const size_t rule = skin.find("    if (draw.roles[0] != 'G' && !DrawnLately(g_rifleDrawn, g_rifleFrame)");
    const size_t eol = rule == std::string::npos ? std::string::npos : skin.find('\n', rule);
    Check(eol != std::string::npos && skin.compare(eol, 22, "\n        return false;") == 0,
          "c5 skin.cpp: the arms the game's own with no gun of the mod's drawn lately, unless empty hands (its carry: c7)");
    Check(Has(hands, "(s == (knifeHand == 0 ? 0 : 1) && !enabled);") && Has(hands, "u.otherGrip = enabled ? (holder == Holder::kHeld && g_grasp.trigger == 1 - s) : s == 0;"),
          "c5 hands.cpp: free hands asleep (a gun the hands don't know): the right hand the game's gun's, the left a prompt's free hand");
    Check(Has(stance, "one not taken is pressed again once, then given up (no room, water, the air, a scripted lock), and the stance stays what the game says"),
          "c5 stance.h: a stance key the game doesn't take (the restriction's no stance change) pressed once more, then given up; the stance the game's");
}

// ---- c4b ----
// The set-up prompt by a click of either hand while the mortar is carried, the carrier's too (lane-doorclick-1209). The owner's run, 2026-12-09: his
// right's clicks at 06:18:26.942, 27.249, 27.528 and 28.222 were "its hand holds something" (free hands asleep, the right counted the game's gun's), his
// left's at 29.055 and 29.374 given up as moved by the belly (a gun in a hand: the grasp's, while asleep), the mount used at 29.92 by a held squeeze.
// usepoint.h's rule at 72 Hz with the inputs hands.cpp gives it now: the carrier hand empty for the use (UseGearHand), both hands' near-gun rule off
// (no Hand::nearGun), a gun in a hand.
void C4b() {
    const float point[3] = {1.0f, 0.0f, 2.0f}, rightAt[3] = {0.25f, 1.0f, 0.3f}, leftAt[3] = {-0.1f, 0.85f, 0.2f};
    const auto frame = [&](const float* left, float leftSqueeze, float rightSqueeze) {
        usepoint::Frame f;
        f.dt = 1.0f / 72.0f;
        f.anywhere = true;
        f.point.on = true;
        std::memcpy(f.point.at, point, sizeof(f.point.at));
        f.gunHeld = true;  // (the grasp's gun with free hands asleep: hands.cpp's GunInAHand)
        const float* at[2] = {left, rightAt};
        const float squeeze[2] = {leftSqueeze, rightSqueeze};
        for (int s = 0; s < 2; ++s) {
            usepoint::Hand& h = f.hand[s];
            h.tracked = true;
            h.empty = true;  // (the right: the gear hand's line; the left: nothing in it, its tube hold only the glove's blend)
            h.clear = false;
            std::memcpy(h.at, at[s], sizeof(h.at));
            h.squeeze = squeeze[s];
        }
        f.hand[0].otherGrip = true;  // (asleep: the left's other hand the game's gun's, hands.cpp's "s == 0")
        return f;
    };
    const auto down = [](int i, int from, int to) { return i >= from && i < to ? 1.0f : 0.0f; };
    const auto moved = [&](int i, float metresAFrame, int from, int frames, float* at) {  // (from `from`, `frames` frames)
        const int k = i < from ? 0 : i > from + frames ? frames : i - from;
        at[0] = leftAt[0], at[1] = leftAt[1], at[2] = leftAt[2] + metresAFrame * static_cast<float>(k);
    };
    usepoint::State st;
    usepoint::Out o;
    // The right's click (down 5-22, not clear: the carry by the belly), let go at 23.
    int rightAsked = -1, rightAsks = 0;
    usepoint::Ask rightHow = usepoint::Ask::kNone;
    for (int i = 0; i < 50; ++i) {
        usepoint::Update(frame(leftAt, 0.0f, down(i, 5, 23)), st, o);
        if (o.use == 1 && rightAsked < 0)
            rightAsked = i, rightHow = o.how[1];
        rightAsks += o.use == 1;
    }
    // The left's click by the belly (Hand::nearBody, not its own zone), moving 0.2 m/s over its first frames (5-8), down 5-20, let go at 21.
    usepoint::Clear(st);
    int leftAsked = -1, leftAsks = 0;
    bool leftGaveUp = false;
    usepoint::Ask leftHow = usepoint::Ask::kNone;
    for (int i = 0; i < 50; ++i) {
        float at[3];
        moved(i, 0.2f / 72.0f, 5, 3, at);
        usepoint::Frame f = frame(at, down(i, 5, 21), 0.0f);
        f.hand[0].nearBody = true;
        usepoint::Update(f, st, o);
        if (o.use == 0 && leftAsked < 0)
            leftAsked = i, leftHow = o.how[0];
        leftAsks += o.use == 0;
        leftGaveUp = leftGaveUp || o.yielded[0] || o.given[0];
    }
    // The left's squeeze on the tube held from before (2), moved by the belly, the prompt from 10: never the prompt's; GripOf "the body's".
    usepoint::Clear(st);
    int heldAsks = 0;
    bool body = true;
    for (int i = 0; i < 60; ++i) {
        float at[3];
        moved(i, 0.3f / 72.0f, 3, 5, at);
        usepoint::Frame f = frame(at, i >= 2 ? 1.0f : 0.0f, 0.0f);
        f.point.on = i >= 10;
        f.hand[0].nearBody = true;
        usepoint::Update(f, st, o);
        heldAsks += o.use == 0;
        if (i >= 21)
            body = body && usepoint::GripOf(f, st, 0) == usepoint::Grip::kBodyHeld;
    }
    char what[400];
    std::snprintf(what, sizeof(what), "c4b the set-up by a click of either hand: the carrier's (the right) asked at %d how %d, %d time(s) (23, let go, once); the left's "
                                      "moving by the belly at %d how %d, %d time(s), given up %d (21, let go, once, never); held from before by the belly: asked %d, "
                                      "GripOf the body's %d (0, yes)",
                  rightAsked, static_cast<int>(rightHow), rightAsks, leftAsked, static_cast<int>(leftHow), leftAsks, leftGaveUp, heldAsks, body);
    Check(rightAsked == 23 && rightHow == usepoint::Ask::kLetGo && rightAsks == 1 && leftAsked == 21 && leftHow == usepoint::Ask::kLetGo && leftAsks == 1 &&
              !leftGaveUp && heldAsks == 0 && body,
          what);
    const std::string hands = ReadText("src\\hands.cpp");
    if (hands.empty()) {
        Skip("c4b hands.cpp's gear-hand lines (src\\hands.cpp not there: run from the project folder or the worktree)");
        return;
    }
    Check(Has(hands, "int UseGearHand() { return !g_freeOn && (g_gearCarrierWas == 0 || g_gearCarrierWas == 1) ? g_gearCarrierWas : -1; }") &&
              Has(hands, "        const bool gearHand = s == UseGearHand();\n        if (gearHand && !in.busy && !in.onSupport && !onPistol)\n            u.empty = true;") &&
              Has(hands, "    if (UseGearHand() < 0 && (holder == Holder::kHeld || holder == Holder::kBarrel || holder == Holder::kGlide) && f.haveGun && "
                         "Finite(f.gunRoom, 12)) {\n        grasp::ToModel(f.gunRoom, at, m);\n        if (grasp::BoxDistance(m, f.boxMin, f.boxMax) < kUseNearGun)\n"
                         "            return yields(kNearGunWhy);"),
          "c4b hands.cpp: the carrier hand empty for the use (UseGearHand, last frame's carrier, free hands asleep) and no hand near the grasp's gun then");
}

// ---- c6 ----
void C6(const std::string& dir) {
    const std::string stem = dir + "\\gamemesh\\m224_sponly_1p_mesh\\mesh_";
    const std::string body = ReadText(stem + "13155_0_dump.txt"), bomb = ReadText(stem + "696_13155_dump.txt"), depth = ReadText(stem + "13851_13851_dump.txt");
    if (body.empty() || bomb.empty() || depth.empty()) {
        Skip("c6 its mesh (no build\\gamemesh\\m224_sponly_1p_mesh\\mesh_13155_0_*: gamesounds --mesh weapons/gadgets/m224/m224_sponly_1p_mesh --out "
             "build\\gamemesh\\m224_sponly_1p_mesh)");
        return;
    }
    Check(body.rfind("draw 13155 0 0", 0) == 0 && bomb.rfind("draw 696 13155 0", 0) == 0 && depth.rfind("draw 13851 13851 0", 0) == 0,
          "c6 its three sections: the body 13155/0, its bomb 696/13155, the depth pass 13851/13851 (13155 + 696)");
    // The bomb: its vertices across (x and y): about 60 mm.
    const auto vb = ReadAll(stem + "696_13155_vb0.bin"), ib = ReadAll(stem + "696_13155_ib.bin");
    unsigned stride = 0, offset = 0;
    const char* vbLine = std::strstr(bomb.c_str(), "vb 0 stride ");
    if (!vbLine || std::sscanf(vbLine, "vb 0 stride %u offset %u", &stride, &offset) != 2 || !stride || ib.size() < (13155 + 696) * 2) {
        Check(false, "c6 its bomb's dump readable");
        return;
    }
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (unsigned i = 0; i < 696; ++i) {
        uint16_t v = 0;
        std::memcpy(&v, &ib[(13155 + i) * 2], 2);
        const size_t at = offset + static_cast<size_t>(v) * stride;
        if (at + 6 > vb.size())
            continue;
        uint16_t h[3];
        std::memcpy(h, &vb[at], 6);
        for (int k = 0; k < 3; ++k)
            lo[k] = std::fmin(lo[k], Half(h[k])), hi[k] = std::fmax(hi[k], Half(h[k]));
    }
    char what[200];
    std::snprintf(what, sizeof(what), "c6 its bomb %.1f by %.1f mm across, %.0f mm long: the M224's 60 mm round", (hi[0] - lo[0]) * 1000.0f, (hi[1] - lo[1]) * 1000.0f,
                  (hi[2] - lo[2]) * 1000.0f);
    Check(std::fabs(hi[0] - lo[0] - 0.060f) < 0.004f && std::fabs(hi[1] - lo[1] - 0.060f) < 0.004f && hi[2] - lo[2] > 0.2f, what);
}

// ---- c7 ----
void C7() {
    // Its kit as ammo::NameInSlot reads it (U_M224_SP: Weapons/Gadgets/M224/M224_SPOnly), its three draws (c6's sections).
    const int gear = emptyhands::GearOf("Weapons/Gadgets/M224/M224_SPOnly");
    Check(gear >= 0 && emptyhands::GearDrawOf(13155, 0) == gear && emptyhands::GearDrawOf(696, 13155) == gear && emptyhands::GearDrawOf(13851, 13851) == gear &&
              emptyhands::GearOf("Weapons/SCAR-H/SCAR-H") < 0 && emptyhands::GearOf("Weapons/870/870") < 0,
          "c7 the mortar carried is gear the hands don't know by its blueprint's name, its body, round and depth draws its own; the SCAR-H and the 870 no gear");
    // The carry after the trench scene: the mortar alone, its draws every frame, no gun ever, the calm, the Marines' gloves.
    emptyhands::In in;
    in.nowMs = 5000;
    in.handsOn = true;
    in.weaponKnown = true;
    in.knife = false;
    in.gear = gear;
    in.gearFramesAgo = 0;
    in.calm = true;
    in.gloves = true;
    emptyhands::State s;
    const emptyhands::Out carry = emptyhands::Step(s, in);
    Check(carry.on && carry.hideGear && carry.gear == gear && !carry.hideKnife,
          "c7 the carry: your own hands at the controllers, the mortar's draws left out (never the game's carry arms flat at the view)");
    emptyhands::In scene = in;
    scene.nowMs = 5014;
    scene.scripted = true;
    emptyhands::State s2;
    const emptyhands::Out deploy = emptyhands::Step(s2, scene);
    Check(!deploy.on && !deploy.hideGear && deploy.why == emptyhands::Why::kScripted,
          "c7 its scene (DeployMortar, the player an actor): the game's own arms and mortar, nothing hidden");
    emptyhands::In kit = in;
    kit.nowMs = 5028;
    kit.gear = emptyhands::GearOf("Weapons/SCAR-H/SCAR-H");
    kit.gunFramesAgo = 0;
    const emptyhands::Out after = emptyhands::Step(s, kit);
    Check(!after.on && !after.hideGear, "c7 the SCAR-H kit after the scene: no gear, nothing hidden (a gun the hands hold or the game's own)");
}


// ---- c8 ----
// 3x4 helpers in double (the rows' checks).
void Mul(const float* a, const float* b, float* o) {
    float r[12];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        r[i * 4 + 3] = a[i * 4] * b[3] + a[i * 4 + 1] * b[7] + a[i * 4 + 2] * b[11] + a[i * 4 + 3];
    }
    std::memcpy(o, r, sizeof(r));
}
bool RigidRow(const float* m) {
    for (int i = 0; i < 3; ++i) {
        const float n = std::sqrt(m[i * 4] * m[i * 4] + m[i * 4 + 1] * m[i * 4 + 1] + m[i * 4 + 2] * m[i * 4 + 2]);
        if (std::fabs(n - 1.0f) > 0.002f)
            return false;
    }
    const float det = m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
    return std::fabs(det - 1.0f) < 0.005f;
}
float Apart(const float* a, const float* b) {
    return std::sqrt((a[3] - b[3]) * (a[3] - b[3]) + (a[7] - b[7]) * (a[7] - b[7]) + (a[11] - b[11]) * (a[11] - b[11]));
}
float TurnApart(const float* a, const float* b) {  // degrees between two rotations
    float tr = 0;
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 3; ++k)
            tr += a[i * 4 + k] * b[i * 4 + k];
    return std::acos(std::fmax(-1.0f, std::fmin(1.0f, (tr - 1.0f) / 2.0f))) * 57.29578f;
}
bool IsIdentity(const float* m) {
    const float id[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    for (int k = 0; k < 12; ++k)
        if (std::fabs(m[k] - id[k]) > 1e-4f)
            return false;
    return true;
}
bool Inverse(const float* m, float* o) {  // any 3x4 with a 3x3 not singular
    const float a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g = m[8], h = m[9], i = m[10];
    const float det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    if (!(std::fabs(det) > 1e-9f))
        return false;
    const float r[9] = {(e * i - f * h) / det, (c * h - b * i) / det, (b * f - c * e) / det, (f * g - d * i) / det, (a * i - c * g) / det,
                        (c * d - a * f) / det, (d * h - e * g) / det, (b * g - a * h) / det, (a * e - b * d) / det};
    for (int k = 0; k < 3; ++k) {
        o[k * 4] = r[k * 3], o[k * 4 + 1] = r[k * 3 + 1], o[k * 4 + 2] = r[k * 3 + 2];
        o[k * 4 + 3] = -(r[k * 3] * m[3] + r[k * 3 + 1] * m[7] + r[k * 3 + 2] * m[11]);
    }
    return true;
}

void C8(const std::string& dir) {
    // The rows: rigid, and one carry (the left palm on the right through the right's row and the left's inverse, as the recording's).
    bool rigid = RigidRow(m224hold::kFrameOnRightPalm) && RigidRow(m224hold::kFrameOnLeftPalm);
    for (const auto& b : m224hold::kRightHand)
        rigid = rigid && RigidRow(b);
    for (const auto& b : m224hold::kLeftHand)
        rigid = rigid && RigidRow(b);
    const bool palms = IsIdentity(m224hold::kRightHand[32 - 23]) && IsIdentity(m224hold::kLeftHand[1]);
    Check(rigid && palms && m224hold::kFrameBone == 0,
          "c8 its rows rigid (the frame on each palm, every bone of both hands' tables), each table's palm the identity (the palm drawn where the glove's "
          "pose is, the mortar on it), its frame the body's bone 0");
    // Placed by the right: the left's hold where the game's left palm is on the right's; the frame back on the left's row.
    float right[12] = {0.6f, -0.8f, 0, 0.3f, 0.8f, 0.6f, 0, 1.2f, 0, 0, 1, -0.4f}, frame[12], hold[12], back[12];
    m224hold::FrameOn(1, right, frame);
    m224hold::LeftHoldPose(frame, hold);
    m224hold::FrameOn(0, hold, back);
    Check(Apart(frame, back) < 1e-4f && TurnApart(frame, back) < 0.01f,
          "c8 the left's hold on the tube, as the right carries it, holds the frame where the right's does (one carry, both rows)");

    // Against the recording: every frame with the body and the gloves.
    const std::string rec = dir + "\\survey\\M224_carry.bin";
    std::ifstream f(rec, std::ios::binary);
    if (!f) {
        Skip("c8 the rows against the game's own carry (no build\\survey\\M224_carry.bin: weapon.txt allrec 8 while walking with the mortar, m224-carry.md R2)");
    } else {
        struct Head {
            int32_t kind, frame, eye, start, loaded, spare, ms, bones;
        } h{};
        std::vector<float> body, gloves;
        int bodyFrame = -1, glovesFrame = -1, pairs = 0;
        float worstR = 0, worstL = 0, worstTurn = 0, worstFinger = 0;
        auto pairUp = [&]() {
            if (bodyFrame < 0 || bodyFrame != glovesFrame || body.size() < 12 || gloves.size() < 45 * 12)
                return;
            float iR[12], iL[12], relR[12], relL[12];
            if (!Inverse(&gloves[32 * 12], iR) || !Inverse(&gloves[1 * 12], iL))
                return;
            Mul(iR, &body[0], relR);
            Mul(iL, &body[0], relL);
            worstR = std::fmax(worstR, Apart(relR, m224hold::kFrameOnRightPalm));
            worstL = std::fmax(worstL, Apart(relL, m224hold::kFrameOnLeftPalm));
            worstTurn = std::fmax(worstTurn, std::fmax(TurnApart(relR, m224hold::kFrameOnRightPalm), TurnApart(relL, m224hold::kFrameOnLeftPalm)));
            for (int b = 0; b < 22; ++b) {
                if (b + 23 == 37 || b + 23 == 44)
                    continue;  // (the wrist root and the cuff: the arm's, solved from the hand)
                float r[12];
                Mul(iR, &gloves[(23 + b) * 12], r);
                worstFinger = std::fmax(worstFinger, Apart(r, m224hold::kRightHand[b]));
            }
            for (int b = 0; b < 23; ++b) {
                if (b == 0 || b == 4 || b == 5 || b == 22)
                    continue;  // (the wrist root, the forearm's twist bones, the cuff: the arm's)
                float r[12];
                Mul(iL, &gloves[b * 12], r);
                worstFinger = std::fmax(worstFinger, Apart(r, m224hold::kLeftHand[b]));
            }
            ++pairs;
            bodyFrame = glovesFrame = -1;
        };
        while (f.read(reinterpret_cast<char*>(&h), sizeof(h))) {
            if (h.bones < 0 || h.bones > 512)
                break;
            std::vector<float> m(static_cast<size_t>(h.bones) * 12);
            if (!f.read(reinterpret_cast<char*>(m.data()), m.size() * 4))
                break;
            if (h.kind == 13155 && h.start == 0)
                body = std::move(m), bodyFrame = h.frame, pairUp();
            else if (h.kind == 13755 && h.start == 15051)
                gloves = std::move(m), glovesFrame = h.frame, pairUp();
        }
        char what[400];
        std::snprintf(what, sizeof(what),
                      "c8 the game's own carry (%d frames of the walk): its frame on the right palm at most %.2f mm off the row, on the left %.2f mm, "
                      "turned %.3f degrees; the fingers on their palms at most %.2f mm off the tables (one rigid carry, still fingers)",
                      pairs, worstR * 1000, worstL * 1000, worstTurn, worstFinger * 1000);
        Check(pairs > 1000 && worstR < 0.001f && worstL < 0.001f && worstTurn < 0.1f && worstFinger < 0.001f, what);
    }

    // Against the mesh: both palms on the tube (the frame's own part, bone 0's triangles), the glove's thickness and the wrap off its surface.
    const std::string stem = dir + "\\gamemesh\\m224_sponly_1p_mesh\\mesh_13155_0_";
    const std::string dump = ReadText(stem + "dump.txt");
    const auto vb = ReadAll(stem + "vb0.bin"), ib = ReadAll(stem + "ib.bin");
    unsigned stride = 0, offset = 0;
    const char* vbLine = std::strstr(dump.c_str(), "vb 0 stride ");
    if (!vbLine || std::sscanf(vbLine, "vb 0 stride %u offset %u", &stride, &offset) != 2 || !stride || ib.size() < 13155 * 2) {
        Skip("c8 the palms on its mesh (no build\\gamemesh\\m224_sponly_1p_mesh: gamesounds --mesh weapons/gadgets/m224/m224_sponly_1p_mesh)");
    } else {
        auto vertex = [&](unsigned i, float* p, int& bone) {
            uint16_t v = 0;
            std::memcpy(&v, &ib[i * 2], 2);
            const size_t at = offset + static_cast<size_t>(v) * stride;
            if (at + 16 > vb.size())
                return false;
            uint16_t hh[3];
            std::memcpy(hh, &vb[at], 6);
            p[0] = Half(hh[0]), p[1] = Half(hh[1]), p[2] = Half(hh[2]);
            int most = -1;
            for (int k = 0; k < 4; ++k)
                if (vb[at + 12 + k] > most)
                    most = vb[at + 12 + k], bone = vb[at + 8 + k];
            return true;
        };
        // The nearest of the frame's own triangles (all three corners on bone 0: at their mesh places) to each palm's middle.
        auto nearest = [&](const float* q) {
            float best = 1e9f;
            for (unsigned i = 0; i + 2 < 13155; i += 3) {
                float a[3], b[3], c[3];
                int ba = -1, bb = -1, bc = -1;
                if (!vertex(i, a, ba) || !vertex(i + 1, b, bb) || !vertex(i + 2, c, bc) || ba != 0 || bb != 0 || bc != 0)
                    continue;
                // (the triangle's nearest point: by its plane, clamped into it by its edges' nearest points)
                const float ab[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, ac[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
                float n[3] = {ab[1] * ac[2] - ab[2] * ac[1], ab[2] * ac[0] - ab[0] * ac[2], ab[0] * ac[1] - ab[1] * ac[0]};
                const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
                auto segment = [&](const float* x, const float* y) {
                    const float d[3] = {y[0] - x[0], y[1] - x[1], y[2] - x[2]}, w[3] = {q[0] - x[0], q[1] - x[1], q[2] - x[2]};
                    const float dd = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
                    const float t = dd > 0 ? std::fmax(0.0f, std::fmin(1.0f, (w[0] * d[0] + w[1] * d[1] + w[2] * d[2]) / dd)) : 0.0f;
                    const float e[3] = {w[0] - d[0] * t, w[1] - d[1] * t, w[2] - d[2] * t};
                    return std::sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
                };
                float d = std::fmin(segment(a, b), std::fmin(segment(b, c), segment(c, a)));
                if (len > 1e-9f) {
                    for (float& x : n)
                        x /= len;
                    const float h0 = (q[0] - a[0]) * n[0] + (q[1] - a[1]) * n[1] + (q[2] - a[2]) * n[2];
                    const float p[3] = {q[0] - n[0] * h0, q[1] - n[1] * h0, q[2] - n[2] * h0};
                    // inside the triangle: the same side of all three edges
                    auto side = [&](const float* x, const float* y) {
                        const float e[3] = {y[0] - x[0], y[1] - x[1], y[2] - x[2]}, w[3] = {p[0] - x[0], p[1] - x[1], p[2] - x[2]};
                        const float c3[3] = {e[1] * w[2] - e[2] * w[1], e[2] * w[0] - e[0] * w[2], e[0] * w[1] - e[1] * w[0]};
                        return c3[0] * n[0] + c3[1] * n[1] + c3[2] * n[2];
                    };
                    if (side(a, b) >= 0 && side(b, c) >= 0 && side(c, a) >= 0)
                        d = std::fmin(d, std::fabs(h0));
                }
                best = std::fmin(best, d);
            }
            return best;
        };
        const float right = nearest(m224hold::kRightPalmOn), left = nearest(m224hold::kLeftPalmOn);
        // (Both on the tube: its middle (-0.004 -0.022) at their z; each palm's middle 7 to 8.5 cm from that line.)
        const float rAxis = std::hypot(m224hold::kRightPalmOn[0] + 0.004f, m224hold::kRightPalmOn[1] + 0.022f),
                    lAxis = std::hypot(m224hold::kLeftPalmOn[0] + 0.004f, m224hold::kLeftPalmOn[1] + 0.022f);
        char what[300];
        std::snprintf(what, sizeof(what),
                      "c8 the palms on the tube: the right's middle %.1f mm off the frame's surface (%.1f cm from the tube's line), the left's %.1f mm (%.1f "
                      "cm), both 15 to 45 mm: the glove's thickness and its fingers' wrap, never through it nor off it",
                      right * 1000, rAxis * 100, left * 1000, lAxis * 100);
        Check(right > 0.015f && right < 0.045f && left > 0.015f && left < 0.045f && rAxis > 0.06f && rAxis < 0.09f && lAxis > 0.06f && lAxis < 0.09f, what);
    }

    // Who carries it.
    Check(m224hold::Carrier(true, true) == 1 && m224hold::Carrier(true, false) == 1 && m224hold::Carrier(false, true) == 0 && m224hold::Carrier(false, false) == -1,
          "c8 who carries it: the right when seen, the left alone when the right isn't, neither seen not drawn (an untracked hand shows nothing)");
    // The left on the tube.
    {
        using m224hold::LeftIn;
        m224hold::LeftState s;
        LeftIn in;
        in.rightCarries = true, in.seen = true, in.squeeze = 0.0f, in.apart = 0.05f;
        m224hold::LeftStep(s, in);
        const bool openNear = !s.holding && s.share == 0.0f;
        in.squeeze = 0.9f;
        const bool took = m224hold::LeftStep(s, in) && s.holding && std::fabs(s.share - m224hold::kEase) < 1e-6f;
        for (int k = 0; k < 4; ++k)
            m224hold::LeftStep(s, in);
        const bool eased = s.share == 1.0f;
        in.apart = 0.6f;  // (held: kept wherever the hand goes till let go, while the arm reaches its hold: below)
        m224hold::LeftStep(s, in);
        const bool kept = s.holding && s.share == 1.0f;
        in.squeeze = 0.3f;
        const bool let = m224hold::LeftStep(s, in) && !s.holding && s.share < 1.0f;
        // A squeeze begun out of reach and brought to the tube takes it; one owned by a prompt's use never does.
        m224hold::LeftState s2;
        LeftIn far = in;
        far.squeeze = 0.0f, far.apart = 0.5f;
        m224hold::LeftStep(s2, far);
        far.squeeze = 0.9f;
        m224hold::LeftStep(s2, far);
        const bool notFar = !s2.holding;
        far.apart = 0.1f;
        m224hold::LeftStep(s2, far);
        const bool brought = s2.holding;
        m224hold::LeftState s3;
        LeftIn owned = in;
        owned.squeeze = 0.0f, owned.apart = 0.05f;
        m224hold::LeftStep(s3, owned);
        owned.squeeze = 0.9f, owned.owned = true;
        m224hold::LeftStep(s3, owned);
        const bool notOwned = !s3.holding;
        // Held through frames unseen (the owner's "locked no matter what until I let go", as the handguard's): 3 frames unseen fold the glove away at
        // once and keep the hold; seen again still squeezed, back on (eased) 5 cm from its place, and 40 cm; the right not seen (the left carrying it
        // alone) the same; let go while unseen, it's let go, and seen again open it stays at its controller till a new squeeze by the tube takes it.
        m224hold::LeftState s4;
        LeftIn held = in;
        held.squeeze = 0.0f, held.apart = 0.05f, held.owned = false;
        m224hold::LeftStep(s4, held);
        held.squeeze = 0.9f;
        for (int k = 0; k < 5; ++k)
            m224hold::LeftStep(s4, held);
        LeftIn gone = held;
        gone.seen = false;
        bool unseenKept = s4.holding && s4.share == 1.0f;
        for (int k = 0; k < 3; ++k)
            unseenKept = !m224hold::LeftStep(s4, gone) && s4.holding && s4.share == 0.0f && unseenKept;
        const bool backOn = !m224hold::LeftStep(s4, held) && s4.holding && std::fabs(s4.share - m224hold::kEase) < 1e-6f;
        for (int k = 0; k < 3; ++k)
            m224hold::LeftStep(s4, gone);
        LeftIn farBack = held;
        farBack.apart = 0.4f;
        const bool backFar = !m224hold::LeftStep(s4, farBack) && s4.holding && s4.share > 0.0f;
        LeftIn alone = held;
        alone.rightCarries = false;
        const bool aloneKept = !m224hold::LeftStep(s4, alone) && s4.holding && s4.share == 0.0f;
        const bool aloneBack = !m224hold::LeftStep(s4, held) && s4.holding && s4.share > 0.0f;
        gone.squeeze = 0.2f;
        const bool letUnseen = m224hold::LeftStep(s4, gone) && !s4.holding;
        LeftIn letOpen = held;
        letOpen.squeeze = 0.2f;
        m224hold::LeftStep(s4, letOpen);
        const bool openBack = !s4.holding && s4.share == 0.0f;
        const bool retake = m224hold::LeftStep(s4, held) && s4.holding;
        // Beyond the arm's reach (the handguard's rule, the owner's "Mr. Elastic"): its hold 0.85 m from the square left shoulder AND the real hands
        // 0.70 m apart, the glove eases off the tube to the real hand, still held; either alone never; back on with the hands near (0.50 m) or the hold
        // in reach (0.70 m), not between (0.55 m apart).
        m224hold::LeftState s5;
        LeftIn r = held;
        r.squeeze = 0.0f;
        m224hold::LeftStep(s5, r);
        r.squeeze = 0.9f;
        for (int k = 0; k < 5; ++k)
            m224hold::LeftStep(s5, r);
        r.reach = 0.85f, r.away = 0.55f;
        m224hold::LeftStep(s5, r);
        const bool farAlone = s5.holding && !s5.outOfReach && s5.share == 1.0f;
        r.reach = 0.70f, r.away = 0.70f;
        m224hold::LeftStep(s5, r);
        const bool apartAlone = s5.holding && !s5.outOfReach && s5.share == 1.0f;
        r.reach = 0.85f, r.away = 0.70f;
        const bool offStart = !m224hold::LeftStep(s5, r) && s5.holding && s5.outOfReach && s5.share > 0.0f && s5.share < 1.0f;
        for (int k = 0; k < 5; ++k)
            m224hold::LeftStep(s5, r);
        const bool offAll = s5.holding && s5.share == 0.0f;
        r.away = 0.55f;
        m224hold::LeftStep(s5, r);
        const bool between = s5.outOfReach && s5.share == 0.0f;
        r.away = 0.50f;
        m224hold::LeftStep(s5, r);
        const bool nearBack = s5.holding && !s5.outOfReach && s5.share > 0.0f;
        r.away = 0.70f;
        for (int k = 0; k < 6; ++k)
            m224hold::LeftStep(s5, r);
        const bool offAgain = s5.outOfReach && s5.share == 0.0f;
        r.reach = 0.70f;
        m224hold::LeftStep(s5, r);
        const bool reachBack = s5.holding && !s5.outOfReach && s5.share > 0.0f;
        char what[900];
        std::snprintf(what, sizeof(what),
                      "c8 the left on its tube: open near it stays at its controller %d, a squeeze takes it %d, eased on over 5 frames %d, held wherever it "
                      "goes till let go %d, let go eases off %d; a squeeze out of reach doesn't %d, brought to it does %d; a prompt's squeeze never %d; "
                      "3 frames unseen folded away and still held %d, seen again back on 5 cm off %d and 40 cm off %d, the right not seen the same %d %d, "
                      "let go unseen let go %d, seen open at its controller %d, a new squeeze takes it %d; beyond the arm's reach: far from the shoulder "
                      "alone stays on %d, the hands apart alone stays on %d, both eases off still held %d, all off %d, between stays off %d, the hands near "
                      "back on %d, off again %d, in reach back on %d",
                      openNear, took, eased, kept, let, notFar, brought, notOwned, unseenKept, backOn, backFar, aloneKept, aloneBack, letUnseen, openBack,
                      retake, farAlone, apartAlone, offStart, offAll, between, nearBack, offAgain, reachBack);
        Check(openNear && took && eased && kept && let && notFar && brought && notOwned && unseenKept && backOn && backFar && aloneKept && aloneBack &&
                  letUnseen && openBack && retake && farAlone && apartAlone && offStart && offAll && between && nearBack && offAgain && reachBack,
              what);
    }
    // Its draws placed: one rigid move of the frame onto the place, its parts kept on it, the depth pass's round folded, a hidden frame refused.
    {
        float bones[m224hold::kPaletteBones * 12] = {};
        const float frameNow[12] = {0, -1, 0, 0.2f, 1, 0, 0, 2.3f, 0, 0, 1, 0.5f}, part[12] = {1, 0, 0, 0.25f, 0, 0.8f, -0.6f, 2.4f, 0, 0.6f, 0.8f, 0.1f};
        std::memcpy(bones, frameNow, sizeof(frameNow));
        std::memcpy(bones + 3 * 12, part, sizeof(part));
        for (int k = 0; k < 12; ++k)
            bones[7 * 12 + k] = k % 5 == 0 ? 1.0f : 0.3f;
        float depthBones[m224hold::kPaletteBones * 12];
        std::memcpy(depthBones, bones, sizeof(bones));
        const float place[12] = {0, 0, 1, -0.1f, 0, 1, 0, 0.3f, -1, 0, 0, -0.5f};
        const bool colour = m224hold::PlaceBones(place, bones, false), depth = m224hold::PlaceBones(place, depthBones, true);
        float before[12], after[12], invNow[12], invPlace[12];
        Inverse(frameNow, invNow), Mul(invNow, part, before);
        Inverse(bones, invPlace), Mul(invPlace, bones + 3 * 12, after);
        bool zero = true;
        for (int k = 0; k < 12; ++k)
            zero = zero && depthBones[7 * 12 + k] == 0.0f;
        const bool frameAt = Apart(bones, place) < 1e-5f && TurnApart(bones, place) < 0.01f, partKept = Apart(before, after) < 1e-5f;
        float hidden[m224hold::kPaletteBones * 12] = {};
        hidden[0] = hidden[5] = hidden[10] = 1e-4f;
        const bool refused = !m224hold::PlaceBones(place, hidden, false);
        char what[300];
        std::snprintf(what, sizeof(what),
                      "c8 its draws placed: the frame on the hands' place %d, a part kept on it as the game has it %d, both passes %d %d, the depth pass's "
                      "round folded to nothing %d (the colour pass's left as it is %d), a frame the game hides refused %d",
                      frameAt, partKept, colour, depth, zero, bones[7 * 12] != 0.0f, refused);
        Check(frameAt && partKept && colour && depth && zero && bones[7 * 12] != 0.0f && refused, what);
    }
    // The sources: on by default, the step and the draw wired.
    const std::string skin = ReadText("src\\skin.cpp"), hands = ReadText("src\\hands.cpp"), skinh = ReadText("src\\skin.h");
    if (skin.empty() || hands.empty()) {
        Skip("c8 the sources (src\\skin.cpp or hands.cpp not there: run from the project folder or the worktree)");
        return;
    }
    auto has = [](const std::string& t, const char* w) { return t.find(w) != std::string::npos; };
    const bool defaults = has(skin, "std::atomic<bool> g_emptyGear{true};") && has(skin, "std::atomic<bool> g_gearCarry{true};") &&
                          has(skin, "    int emptyGear = 1; ") && has(skin, "    int gearCarry = 1; ") &&
                          has(skin, "        g_emptyGear.store(true, std::memory_order_relaxed);") && has(skin, "        g_gearCarry.store(true, std::memory_order_relaxed);") &&
                          has(skin, "weaponwords::WordAt(line, \"gearcarry\")");
    const size_t part = skin.find("bool GearPart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, bool hideWanted) {");
    const size_t carried = skin.find("if (DrawGearCarried(which, ctx, count, start, base)) {", part);
    const size_t hidden = skin.find("g_gearHiddenDraws.fetch_add(1, std::memory_order_relaxed);", part);
    const bool draw = part != std::string::npos && carried != std::string::npos && hidden != std::string::npos && carried < hidden &&
                      has(skin, "if (!m224hold::PlaceBones(place, reinterpret_cast<float*>(t_gear.data()), depth))") &&
                      has(skin, "    if (t.gearCarry) {  // the carried gear in the hands") && has(skinh, "    float gearPose[12] = {};");
    const size_t gloveAt = hands.find("        RightGlove(t, fromHead, toView, work);\n    }\n");
    const size_t step = hands.find("    GearCarryStep(t, fromHead, toView);", gloveAt);
    const size_t arms = hands.find("    PlaceForearms(t, fromHead, toView, standInLeft", gloveAt);
    const bool wired = gloveAt != std::string::npos && step != std::string::npos && arms != std::string::npos && step < arms &&
                       has(hands, "const bool on = t.emptyHands && t.hideGear && g_emptyGearNow == 0 && skin::GearCarryOn();") &&
                       has(hands, "in.owned = QteHand(0) || g_useOwnsBy[0] || grenades::Holding(0);") &&
                       has(hands, "static_assert(m224hold::kOutOfReach == kHoldOutOfReach && m224hold::kInReach == kHoldInReach && m224hold::kHandsAway == kHoldHandAway &&") &&
                       has(hands, "        if (t.left && SquareShoulder(0, fromHead, toView, shoulder)) {") && has(hands, "            in.reach = Length(toHold);");
    char what[500];
    std::snprintf(what, sizeof(what),
                  "c8 the sources: emptygear and gearcarry on by default (no line, the file gone) %d; GearPart draws it carried before counting it left out, "
                  "its pose converted per eye %d; hands.cpp's GearCarryStep after the right glove, before the arms are solved, never a squeeze another's, "
                  "the arm's reach measured as the handguard's with its numbers held equal %d",
                  defaults, draw, wired);
    Check(defaults && draw && wired, what);
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build";
    C1();
    C2();
    C3();
    C4();
    C4b();
    C5();
    C6(dir);
    C7();
    C8(dir);
    std::printf("m224carrytest: %d of %d passed, %d skipped\n", g_counted - g_failed, g_counted, g_skipped);
    return g_failed;
}
