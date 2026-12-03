// The RX01, a red dot (Uprising's G3A3 drops carry it; so do the UMP-45 of Comrades' police, the G36C, the SG 553, and Kaffarov's SCAR-H, M27, DAO-12,
// MP7 and M60E4): its numbers in one place, every one from the game's own files (weapons/accessories/rx01/rx_01_1p_mesh and rx01_reticule_small_1p_mesh
// as gamesounds --mesh writes them, the G3A3's blueprint and its zoom modifiers: docs/research/g3a3-sights.md), which skin.cpp builds its row of
// kHeldSights from and tools/g3a3sighttest.cpp holds to those files (an edit here is an edit the test sees). Pure, no game.
//
// Unzoomed, and VR never zooms, the game draws its body, its glass and a thin ring 9.4 mm round inside the glass's rim (its own Scope_HUD part): no dot.
// The dot is a part of its own the game swaps in only zoomed, on a socket of its own ahead of the sight on the gun (the G3A3's 18 cm ahead), drawn with
// the first person's zoomed projection: the mod draws it on its lens instead, as it does the Kobra's and the EoTech's, at the slope the game's zoomed
// picture shows it at. That needs numbers only the game gives, and two of them are the GUN's, not the sight's: the dot's socket sits at a different
// distance ahead of the RX01 on each gun (the game's data: the UMP-45's 8.1 cm, the M416's 13.3, the G3A3's 18.1, the AKS-74u's 19.9) and each gun zooms
// it by a modifier of its own, so the zoomed eye in the dot's own bone 0 (how big the dot looks) and the view's forward there are measured on each gun
// (kOnGuns); the dot's colour (its shader's constant) is the sight's. Measured on the G3A3 (Uprising, 2026-12-02, the runbook's R3: glassdump with the
// RX01 zoomed on a held G3A3): its row and the colour below. On any other gun its lens is refused and skin.cpp says why, once a launch for each gun: the
// RX01 is drawn as the game draws it, moved with the gun, its glass taken for the bullets' line (that is the mesh's own, not a guess). Never another gun's
// dot: a gun with no row here, or whose row isn't measured, has no lens. A gun measured: put its eye and forward in its row and set its eyeMeasured,
// build; the dot is baked below as tools/scopemarks.ps1 bakes every other sight's, from the view's own line. Even measured, skin.cpp draws the lens only
// with weapon.txt "rx01lens 1" till a film has shown it (docs/research/g3a3-sights.md R5).
//
// The decision in the bake (BakeEye): the game's zoomed eye on the G3A3 sits 5.2 mm right of the dot's middle (its x -0.0052, steady over 13 s and two
// readings; with the irons the game's eye is on the gun's middle, x 0), looking straight ahead (its forward's x 0.0001 on average): in the flat game its
// dot would show 12.9 mrad of the first person's slope, 31 mrad (1.8 degrees) of the world's, left of where its bullets go, 1.6 m at 50 m. Up it agrees with
// itself: 3.1 mm above the middle but looking 0.44 degrees down (the forward's y -0.0076 on average), its line meets the dot's middle within 0.04 mm (0.2
// mrad of the world). So the eye is taken as measured along the line and up it (the dot's size, and its height against the line, the game's own), and
// moved across onto the dot's middle: in VR the eye looks through the glass from wherever it is and a red dot lies on its sight's own line, the line the
// bullets fly; the flat game's sideways pose of its camera has no place there. Kept as measured otherwise, the dot would sit 1.8 degrees off every shot.

#pragma once

#include <array>
#include <cstddef>

#include "scopemarks.h"
#include "sightmodels.h"

namespace rx01 {

// Its draws (index count, start): its body and depth pass; its glass (Zoom_Glass: a disc round its line, nearest the eye at its middle); its ring inside
// the glass (Scope_HUD_Preset, drawn by the game unzoomed with the glass, in the see-through pass). The Kobra's glass is a draw of the same numbers, 210/0
// (both meshes start with a glass of 48 vertices): skin.cpp gives such a draw to the row whose body was drawn last (src/sightpick.h).
inline constexpr unsigned kBody[2] = {6642, 210}, kDepth[2] = {6642, 7020}, kGlass[2] = {210, 0}, kRing[2] = {168, 6852};
// Its glass in its bone 0: two rings of 24 vertices, its rim at z 0.0396 10.96 mm round (-0.00045 0.03412), its middle nearer the eye at z 0.0391
// (8.5 mm round (-0.0002 0.0342)); its dot zoomed is round (0 0.0342) in its own bone, whose socket on the G3A3 (and the AKS-74u, the M416) is at the
// body's height: the eyepiece is the glass's middle on the dot's line. The radius takes in the whole rim from that line (11.4 mm at most).
inline constexpr float kEyepiece[3] = {0.0f, 0.0342f, 0.0391f};
inline constexpr float kRadius = 0.0115f;
// Its power: a reflex sight, 1 (as the Kobra, which the game zooms to the same FOV 40; the RX01 has no aiming modifier, so the G3A3 zooms it with its own
// Aim_Default_IronSight: the iron sights' 40).
inline constexpr float kPower = 1.0f;

// ---- Its dot (sightmodels::kRx01Dot: rx01_reticule_small_1p_mesh), as the game draws it zoomed on each gun ----
// The G3A3's projections: the first person's zoomed, 1 / tan(ZoomRenderFov / 2), its RX01 modifier EA4C9145 saying 17 (tools/recoil/unlocks.tsv the
// same; on the M4A1 the EoTech's 20 measured as 5.671 by its own draw, on the M249 the ACOG's 15 as 7.596: the projection is the modifier's); the world's
// zoomed, 1 / tan(FOV / 2), DefaultIronSights' FieldOfView 40, as the Kobra's bake has it.
inline constexpr float kWeapon = 6.691156f;
inline constexpr float kWorld = 2.747477f;
// The RX01 on one gun: what its dot needs there.
struct OnGun {
    const char* gun;      // for the log
    unsigned body;        // the gun's colour draw's index count (skin.cpp's HeldKind::bodyIndices)
    float weapon, world;  // the first person's zoomed projection and the world's (the game's data, the gun's modifiers)
    // NOT MEASURED while false: eye and forward are never used (no lens on this gun). From glassdump's "Glass 60/0: the view in its bone 0: eye (x y z),
    // forward (x y z)" with the RX01 zoomed on this gun (runbook R3).
    bool eyeMeasured;
    float eye[3];      // the zoomed eye in the dot's bone 0, as measured (BakeEye moves it across onto the dot's middle: the decision above)
    float forward[3];  // the zoomed view's forward there, the mean of the steady stretch (the game's sway swings it about 0.002 each way): the dot's slopes
                       // are from this line (on a gun whose up isn't 0 the game's zoomed view can lie off the sight's z); until measured the bone's z
};
inline constexpr OnGun kOnGuns[] = {
    // The G3A3 (Uprising's drops; the dot's socket B597CCCC at (0 0.0969 0.5602) on Wep_Root, 18.1 cm ahead of the RX01's own). Measured 2026-12-02 on the
    // Parking Lot's RX01 G3A3, zoomed by the right mouse button (FOV source 40.0): "Glass 60/0: the view in its bone 0: eye (-0.0052 0.0373 -0.4026),
    // forward (0.0005 -0.0069 1.0000)" (07:05:24.404) and (-0.0053 0.0373 -0.4027), (-0.0012 -0.0070 1.0000) (07:05:29.727); "Glass 87_60_0: the view's
    // projection 6.691: a FOV of 17.00" (kWeapon); the eye on the frame (-0.005 0.134 0.158) in all 13 seconds 07:05:22 to :34, the forward's x from
    // -0.0019 to 0.0019 and its y from -0.0085 to -0.0067 (the sway), its mean (0.00009 -0.00761 1): 0.436 degrees down, 0.044 off the G3A3's sights' line
    // (0.48).
    {"G3A3", 23064, kWeapon, kWorld, true, {-0.0052f, 0.0373f, -0.4026f}, {0.00009f, -0.00761f, 1.0f}},
};
// Its colour, the constant its shader draws it in: "Glass 87_60_0: its pixel shader's constants 1, c0: 1 0 0 0" (and 88's the same): red.
inline constexpr bool kColourMeasured = true;
inline constexpr float kColour[3] = {1.0f, 0.0f, 0.0f};
// The dot's middle across in its bone (the mesh: sightmodels::kRx01Dot's middle vertex, (0.0000018 0.0342), round (0 0.0342)).
inline constexpr float kDotMiddleX = 0.0f;

// Its row on a gun (nullptr: none).
constexpr const OnGun* On(unsigned gunBody) {
    for (const OnGun& g : kOnGuns)
        if (g.body == gunBody)
            return &g;
    return nullptr;
}
constexpr size_t IndexOf(const OnGun* g) {
    return static_cast<size_t>(g - kOnGuns);
}

// A square root the compiler can take (Newton's, from above: exact for 1).
constexpr float Root(float v) {
    if (!(v > 0.0f))
        return 0.0f;
    float r = v > 1.0f ? v : 1.0f;
    for (int i = 0; i < 64; ++i) {
        const float next = 0.5f * (r + v / r);
        if (!(next < r))
            break;
        r = next;
    }
    return r;
}
// A vertex of a part baked as tools/scopemarks.ps1 bakes one (sightmodels::Baked), from the zoomed view's own line: its place from the eye in the view's
// terms (along its forward f; across it, the bone's x made square to f; up, f x across), each across over along, in the world's terms (scale: the first
// person's zoomed projection over the world's), and its place on the sheet. With f along the bone's z it is sightmodels::Baked, the same arithmetic.
constexpr scopemarks::Vertex BakedAlong(const sightmodels::Vertex& v, const float* eye, const float* forward, float scale) {
    const float fl = Root(forward[0] * forward[0] + forward[1] * forward[1] + forward[2] * forward[2]);
    const float f[3] = {forward[0] / fl, forward[1] / fl, forward[2] / fl};
    float across[3] = {1.0f - f[0] * f[0], -f[0] * f[1], -f[0] * f[2]};
    const float al = Root(across[0] * across[0] + across[1] * across[1] + across[2] * across[2]);
    for (float& a : across)
        a = a / al;
    const float up[3] = {f[1] * across[2] - f[2] * across[1], f[2] * across[0] - f[0] * across[2], f[0] * across[1] - f[1] * across[0]};
    const float d[3] = {v.x - eye[0], v.y - eye[1], v.z - eye[2]};
    const float along = d[0] * f[0] + d[1] * f[1] + d[2] * f[2];
    return {(d[0] * across[0] + d[1] * across[1] + d[2] * across[2]) / along * scale, (d[0] * up[0] + d[1] * up[1] + d[2] * up[2]) / along * scale, v.u, v.v};
}

// The eye its dot is baked from on a gun (the decision above): the measured one moved across (x only) until the view's line crosses the dot's plane (z 0
// of its bone) at the dot's middle; along and up as measured.
constexpr std::array<float, 3> BakeEye(const OnGun& g) {
    return {kDotMiddleX - (0.0f - g.eye[2]) * g.forward[0] / g.forward[2], g.eye[1], g.eye[2]};
}
// Its dot baked on each gun: zeros while that gun's eye isn't measured (nothing divides by it then).
using Dot = std::array<scopemarks::Vertex, std::size(sightmodels::kRx01Dot)>;
constexpr Dot Bake(const OnGun& g) {
    Dot out{};
    if (!g.eyeMeasured)
        return out;
    const std::array<float, 3> eye = BakeEye(g);
    for (size_t i = 0; i < out.size(); ++i)
        out[i] = BakedAlong(sightmodels::kRx01Dot[i], eye.data(), g.forward, g.weapon / g.world);
    return out;
}
constexpr std::array<Dot, std::size(kOnGuns)> BakeAll() {
    std::array<Dot, std::size(kOnGuns)> out{};
    for (size_t g = 0; g < out.size(); ++g)
        out[g] = Bake(kOnGuns[g]);
    return out;
}
inline constexpr std::array<Dot, std::size(kOnGuns)> kDots = BakeAll();
constexpr float Reach(const Dot& dot) {
    float most = 0.0f;
    for (const scopemarks::Vertex& v : dot) {
        const float x = v.x < 0.0f ? -v.x : v.x, y = v.y < 0.0f ? -v.y : v.y;
        most = most > x ? most : x;
        most = most > y ? most : y;
    }
    return most;
}
// Its marks on each gun: the dot alone, drawn in its colour (no dark part). Used only once measured there (MarksOn).
constexpr std::array<scopemarks::Marks, std::size(kOnGuns)> MarksAll() {
    std::array<scopemarks::Marks, std::size(kOnGuns)> out{};
    for (size_t g = 0; g < out.size(); ++g)
        out[g] = scopemarks::Marks{nullptr, 0, kDots[g].data(), static_cast<int>(kDots[g].size()), {kColour[0], kColour[1], kColour[2]}, Reach(kDots[g])};
    return out;
}
inline constexpr std::array<scopemarks::Marks, std::size(kOnGuns)> kMarks = MarksAll();

// Its lens on a gun (skin.cpp's HeldSight::marksOn and unmeasuredOn, by the gun's colour draw): its marks there, or why there are none, never both.
constexpr const scopemarks::Marks* MarksOn(unsigned gunBody) {
    const OnGun* g = On(gunBody);
    return g && g->eyeMeasured && kColourMeasured ? &kMarks[IndexOf(g)] : nullptr;
}
constexpr const char* WhyNot(unsigned gunBody) {
    const OnGun* g = On(gunBody);
    if (!g)
        return "its zoomed eye on this gun isn't measured (no row for the gun in src/rx01.h: glassdump with the RX01 zoomed on it, "
               "docs/research/g3a3-sights.md R3)";
    if (!g->eyeMeasured && !kColourMeasured)
        return "its zoomed eye on this gun and its dot's colour aren't measured yet (glassdump with the RX01 zoomed on it: docs/research/g3a3-sights.md R3)";
    if (!g->eyeMeasured)
        return "its zoomed eye on this gun isn't measured yet (glassdump with the RX01 zoomed on it: docs/research/g3a3-sights.md R3)";
    if (!kColourMeasured)
        return "its dot's colour isn't measured yet (glassdump with the RX01 zoomed: docs/research/g3a3-sights.md R3)";
    return nullptr;
}
constexpr bool EveryGunSaysOne() {
    for (const OnGun& g : kOnGuns)
        if ((MarksOn(g.body) != nullptr) == (WhyNot(g.body) != nullptr))
            return false;
    return MarksOn(0) == nullptr && WhyNot(0) != nullptr;  // (a gun with no row: no marks, a reason)
}
static_assert(EveryGunSaysOne(), "on every gun the RX01 has its marks or a reason why not, never both or neither");
constexpr bool GunsOnce() {
    for (size_t i = 0; i < std::size(kOnGuns); ++i)
        for (size_t j = i + 1; j < std::size(kOnGuns); ++j)
            if (kOnGuns[i].body == kOnGuns[j].body)
                return false;
    return true;
}
static_assert(GunsOnce(), "a gun has one row of the RX01's");

}  // namespace rx01
