// Operation Guillotine's start: the M224 mortar carried (Levels/SP_Bank/StartKitMortar: the mortar alone in slot 0, no slot 1, InputRestriction 3A43:
// no fire, zoom, jump, stance change, reload, prone, melee, grenade, weapon change), its set-up prompt (ID_H_INT_SP_BANK_MOUNT_MORTAR: EIAInteract, a
// press, 2 m, 360 degrees, one use) and the scene it starts (DeployMortar, the player an actor), the SCAR-H kit given 11 s into that scene: what every
// rule of the mod does with them, without the game (docs/research/m224-carry.md). Since 2026-12-02 night (lane-next-1202), with weapon.txt "emptygear 1"
// (off by default till its check in the game passes), the carry is the player's own tracked hands at the controllers and the mortar not drawn (empty
// hands' carried gear: emptyhands.h kGear, c7), never the game's carry arms at the view; without it the game's carry, as before; nothing else of the
// mod's on it. Each check prints PASS or FAIL (or SKIP), then the totals; the exit code is the number failed.
//   c1  its row (recoilguns.h, by its blueprint's name): no gun sway, no recoil, no body, no shape: no held gun (the profile none, the hands asleep for
//       it); bulletspeed never writes it (no bullet's kind)
//   c2  its slot as holsters read it (holster.h): gear, never at a holster (no role, no place), whatever slot; a kit of it alone is a level's kit still
//       (KitRole's gearToo), so the level before's memo goes at a new life on Guillotine (KitCheck)
//   c3  the SCAR-H kit given 11 s into DeployMortar, as a script's kit (KitSwap): on no shoulder ("kitguns none", the default), or by its slot with
//       "kitguns holster" (the SCAR-H the right's, the 870 the left's); the mortar before it gear: nothing of it carried over
//   c4  the set-up prompt a hand's (usepoint.h ByHand: the interact key, a press, 2 m, IET_None), by a click anywhere and by reach and hold alike; no gun
//       given by it (only the reload key's prompts give one): answered with the game's carry in the arms; the jump key's prompts never a hand's
//   c5  the sources: no held row for its mesh (skin.cpp: its body 13155 in no kHeldKinds row), DrawArms' first rule (the game's own arms with no gun of
//       the mod's drawn lately, unless empty hands: c7's), the hands asleep counting the right hand as the game's gun's (a prompt's free hand the left),
//       a stance key the game doesn't take given up (stance.h)
//   c6  its mesh (build\gamemesh\m224_sponly_1p_mesh: gamesounds --mesh; SKIP without it): its three sections on seven skeleton bones and its bomb's
//       own, the bomb 60 mm across, nothing of it a held gun's draw
//   c7  the carry with empty hands (emptyhands.h): the mortar's blueprint and its three draws are carried gear's; with it up and drawn, no gun, no scene,
//       the hands are the player's own and its draws left out; its scene (DeployMortar) the game's arms and mortar; the SCAR-H after it no gear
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

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build";
    C1();
    C2();
    C3();
    C4();
    C5();
    C6(dir);
    C7();
    std::printf("m224carrytest: %d of %d passed, %d skipped\n", g_counted - g_failed, g_counted, g_skipped);
    return g_failed;
}
