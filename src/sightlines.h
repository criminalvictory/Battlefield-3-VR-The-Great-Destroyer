// A held sight's own line on the gun it's on, as the game's own zoomed view through that sight has it, measured in the game: the line the gun aims along
// with that sight on it (not its irons' row), the game's zoomed eye on it (recoil's eye at the sight), and the sight's marks baked from that very view
// (how big they look, and where they lie against the line). Each row is one sight on one gun; skin.cpp uses a row only with its weapon.txt word
// ("kobraline 1" for the Kobra's rows) and only while that sight is drawn on that gun in a hand. Measured on Uprising, 2026-12-02 (the run's log,
// build\handover\UPRISING_RUN_2026-12-02.md, and build\bf3vr.log of that morning; docs/research/aks74u-attachments.md). Pure, no game:
// tools/aks74uattachtest.cpp holds every number here to the run's lines, the meshes and skin.cpp.
//
// The decision kept in the bake (the same as the RX01's on the G3A3, src/rx01.h): the game's zoomed eye is taken as it is along the line and up it, and
// moved across onto the marks' middle. Its height on the marks is the game's own (where the game's bullets go against the reticle, its sway's middle);
// its sideways place is the flat game's zoom pose, which VR never has: a reflex sight's marks lie on its own line, wherever the eye is.

#pragma once

#include <array>
#include <cmath>
#include <cstddef>

#include "rx01.h"
#include "scopemarks.h"
#include "sightmodels.h"

namespace sightlines {

struct Line {
    const char* gun;        // for the log
    const char* sight;      // likewise
    unsigned gunBody;       // the gun's colour draw's index count (skin.cpp's HeldKind::bodyIndices)
    unsigned sightBody[2];  // the sight's body draw, count and start (skin.cpp's kHeldSights row's body)
    // The game's zoomed eye on the gun's frame (x left, y up, z to the muzzle, m: heldlog's "Held gun: <gun>: the view on its frame", zoomed) and the
    // zoomed view's forward on that frame, the mean of the steady stretch (the game's sway swings it about 0.002 each way, a period of about 12 s).
    float eye[3];
    float forward[3];
    // The marks: the zoomed eye in their own bone 0 (glassdump's "Glass <marks>: the view in its bone 0"; the marks' bone has the frame's axes, so the
    // forward above is theirs too), the marks' middle across in that bone (from their mesh), their mesh (sightmodels.h) and the projections they're drawn
    // with: the first person's zoomed (read off the marks' own draw) and the world's zoomed (1 / tan of half the zoom level's FOV).
    float marksEye[3];
    float marksMiddleX;
    const sightmodels::Vertex* marks;
    size_t marksCount;
    float weapon, world;
    float colour[3];
};

// The Kobra on the AKS-74u (Uprising's kit, the Silenced one the stab gives: its suppressor, the Kobra on its side mount, the light), zoomed by the
// right mouse button held, 06:32:24 to 06:32:58: the eye on the frame (0.000 0.109 0.072) in all 11 seconds; the forward from (-0.0019 0.0013 1) to
// (0.0019 0.0034 1), its mean (0.00022 0.00231 1): the line 0.132 degrees above the frame's z, 9.1 cm above the bore (y 0.018), 3.1 cm above the irons'
// line at the muzzle (y 0.0783), the eye 5.5 cm further back (toward the stock) than the irons' (z 0.127). The marks (kobra_reticule_1p_mesh 18/0, the socket 1C687093
// at (0 0.0689 0.5128) on Wep_Root, 20.0 cm ahead of the Kobra's own (0 0.0689 0.3130)): "Glass 18/0: the view in its bone 0: eye (0.0001 0.0397
// -0.4404)" and "Glass 83_18_0: the view's projection 6.314: a FOV of 18.00", its colour "c0: 1 0 0"; the zoom level DefaultIronSights' FOV 40.
inline constexpr Line kLines[] = {
    {"AKS-74u", "Kobra", 17991, {6492, 210}, {0.0f, 0.109f, 0.072f}, {0.00022f, 0.00231f, 1.0f}, {0.0001f, 0.0397f, -0.4404f}, 0.000013f,
     sightmodels::kKobraMarks, std::size(sightmodels::kKobraMarks), 6.314f, 2.747477f, {1.0f, 0.0f, 0.0f}},
};

// Its row for a gun and a sight's body (nullptr: none).
constexpr const Line* On(unsigned gunBody, unsigned sightCount, unsigned sightStart) {
    for (const Line& l : kLines)
        if (l.gunBody == gunBody && l.sightBody[0] == sightCount && l.sightBody[1] == sightStart)
            return &l;
    return nullptr;
}
constexpr size_t IndexOf(const Line* l) {
    return static_cast<size_t>(l - kLines);
}
// Degrees the line lies below the frame's z (HeldKind::up's sense: the gun is raised by it so the line looks along the aim). Not constexpr (atan2).
inline float Up(const Line& l) {
    return std::atan2(-l.forward[1], l.forward[2]) * 180.0f / 3.14159265f;
}
// Its height on the frame at a distance along z (where its bullets start: at the muzzle, a fitted suppressor's front).
inline float HeightAt(const Line& l, float z) {
    return l.eye[1] + (z - l.eye[2]) * l.forward[1] / l.forward[2];
}
// The eye the marks are baked from: the measured one moved across (x only) until the view's line crosses the marks' plane (z 0 of their bone) at their
// middle; along and up as measured.
constexpr std::array<float, 3> BakeEye(const Line& l) {
    return {l.marksMiddleX - (0.0f - l.marksEye[2]) * l.forward[0] / l.forward[2], l.marksEye[1], l.marksEye[2]};
}

// The marks baked on each row (rx01::BakedAlong: from the view's own forward, in the world's terms). At most 24 vertices a row.
inline constexpr size_t kMostMarks = 24;
using Baked = std::array<scopemarks::Vertex, kMostMarks>;
constexpr Baked Bake(const Line& l) {
    Baked out{};
    const std::array<float, 3> eye = BakeEye(l);
    for (size_t i = 0; i < l.marksCount && i < kMostMarks; ++i)
        out[i] = rx01::BakedAlong(l.marks[i], eye.data(), l.forward, l.weapon / l.world);
    return out;
}
constexpr std::array<Baked, std::size(kLines)> BakeAll() {
    std::array<Baked, std::size(kLines)> out{};
    for (size_t i = 0; i < out.size(); ++i)
        out[i] = Bake(kLines[i]);
    return out;
}
inline constexpr std::array<Baked, std::size(kLines)> kBaked = BakeAll();
constexpr float Reach(const Baked& b, size_t count) {
    float most = 0.0f;
    for (size_t i = 0; i < count && i < b.size(); ++i) {
        const float x = b[i].x < 0.0f ? -b[i].x : b[i].x, y = b[i].y < 0.0f ? -b[i].y : b[i].y;
        most = most > x ? most : x;
        most = most > y ? most : y;
    }
    return most;
}
// Each row's marks as the lens draws them: bright (in their colour), no dark lines (the Kobra has none).
constexpr std::array<scopemarks::Marks, std::size(kLines)> MarksAll() {
    std::array<scopemarks::Marks, std::size(kLines)> out{};
    for (size_t i = 0; i < out.size(); ++i)
        out[i] = scopemarks::Marks{nullptr, 0, kBaked[i].data(), static_cast<int>(kLines[i].marksCount),
                                   {kLines[i].colour[0], kLines[i].colour[1], kLines[i].colour[2]}, Reach(kBaked[i], kLines[i].marksCount)};
    return out;
}
inline constexpr std::array<scopemarks::Marks, std::size(kLines)> kMarks = MarksAll();
constexpr const scopemarks::Marks* MarksOf(const Line* l) {
    return l ? &kMarks[IndexOf(l)] : nullptr;
}

constexpr bool RowsFit() {
    for (size_t i = 0; i < std::size(kLines); ++i) {
        const Line& l = kLines[i];
        if (!l.marks || l.marksCount == 0 || l.marksCount > kMostMarks || l.marksCount % 3 != 0 || !(l.forward[2] > 0.9f) || !(l.marksEye[2] < -0.1f) ||
            !(l.weapon > l.world) || !(l.world > 0.0f))
            return false;
        for (size_t j = i + 1; j < std::size(kLines); ++j)
            if (kLines[j].gunBody == l.gunBody && kLines[j].sightBody[0] == l.sightBody[0] && kLines[j].sightBody[1] == l.sightBody[1])
                return false;
    }
    return true;
}
static_assert(RowsFit(), "each measured line one gun and sight, its marks whole triangles, its view forward and its eye behind its marks");

}  // namespace sightlines
