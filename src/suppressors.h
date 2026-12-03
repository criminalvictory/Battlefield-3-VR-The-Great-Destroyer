// A suppressor fitted to a held gun: where the gun's muzzle is with it on, and its tube, by the gun. The game draws every rifle's suppressor from one mesh
// (weapons/accessories/soundsupressor/sound_supressor_1p_mesh: a draw of its own, 282 indices from 0, rigid on its own bone 0, its depth pass 282/282), put
// on each gun by that gun's own socket; the gun's silencer unlock moves its muzzle effect to the tube's front (FX_Muzz_Generic_Silencer_1P: no flash, only
// smoke). So a row a gun: its socket and its muzzle with the suppressor on, both from the gun's blueprint, found in the game's draws by the suppressor's
// own draw drawn with that gun (skin.cpp). Used only with weapon.txt "suppressor 1": the flash and smoke's place and the moved region, the bullets'
// start, the gun's hull (never its box: HullWith below; docs/research/aks74u-attachments.md). Pure, no game: tools/aks74uattachtest.cpp holds it to the
// mesh, the blueprint, the run's measurements and the AKS-74u's hull with its Kobra.

#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <iterator>

#include "bodyfit.h"

namespace suppressors {

// Its tube in its own bone 0 (the mesh: 84 vertices, round its z, from its back face at z 0 to its front face): its radius and length, m. On the AKS-74u the
// game drew it so (Uprising, 2026-12-02): its back over the barrel 5.7 cm, its front 13.9 cm past the bare muzzle.
inline constexpr float kRadius = 0.0198f, kLength = 0.1962f;
inline constexpr unsigned kDraw[2] = {282, 0}, kDepth[2] = {282, 282};

struct Fitted {
    const char* gun;     // for the log
    unsigned gunBody;    // the gun's colour draw's index count (skin.cpp's HeldKind::bodyIndices)
    float socket[3];     // the suppressor's bone 0 on the gun's frame (its blueprint's socket on Wep_Root, unturned)
    float muzzle[3];     // the muzzle with it on, on the frame (its silencer unlock's FireEffects1p offset: the effect's start)
    float bareMuzzle[3]; // the muzzle without (the gun's row's, kHeldKinds' muzzle): for the test and the log
};

// The AKS-74u (Uprising's kit Silenced; Weapons/AKS74u/AKS74u, socket A2C27F50 on Wep_Root at (0 0.0182003 0.6532460), unturned; its silencer's
// WeaponFiringEffectsModifier 979A597C: FX_Muzz_Generic_Silencer_1P at (0 0.0182003 0.8532460)). Measured in the game: its bone 0 at (-0.0025 0.0175 0.6532)
// unzoomed (the frame's line prints millimetres, the game's sway between them), its front face 0.8495 (0.1962 on from its socket: the mesh).
inline constexpr Fitted kFitted[] = {
    {"AKS-74u", 17991, {0.0f, 0.0182003f, 0.6532460f}, {0.0f, 0.0182003f, 0.8532460f}, {0.0f, 0.018f, 0.710f}},
};

// Its row on a gun (nullptr: none).
constexpr const Fitted* On(unsigned gunBody) {
    for (const Fitted& f : kFitted)
        if (f.gunBody == gunBody)
            return &f;
    return nullptr;
}
// A draw is the suppressor's own (its colour draw or its depth pass), on a gun with a row.
constexpr bool IsDraw(unsigned count, unsigned start, int base) {
    return base == 0 && ((count == kDraw[0] && start == kDraw[1]) || (count == kDepth[0] && start == kDepth[1]));
}
// A gun's sights' line at its muzzle's distance (where its bullets start: skin.cpp's HeldKind::sights, falling `up` degrees along z) carried on along that
// line to the suppressor's front; with none, as it is.
inline void SightsAt(const float* sights, float up, const Fitted* f, float* out) {
    out[0] = sights[0], out[1] = sights[1], out[2] = sights[2];
    if (!f)
        return;
    out[1] = sights[1] - (f->muzzle[2] - sights[2]) * std::tan(up * 3.14159265f / 180.0f);
    out[2] = f->muzzle[2];
}
// Its tube's eight corners on the gun's frame (a box round it, as the hull corners of an attachment in src/gunbodies.h): its back face's four (z at the
// socket), then its front face's four (i & 4).
inline constexpr int kCorners = 8;
constexpr void Corners(const Fitted& f, float (*out)[3]) {
    for (int i = 0; i < kCorners; ++i) {
        out[i][0] = f.socket[0] + ((i & 1) ? kRadius : -kRadius);
        out[i][1] = f.socket[1] + ((i & 2) ? kRadius : -kRadius);
        out[i][2] = f.socket[2] + ((i & 4) ? kLength : 0.0f);
    }
}
// A point on the gun's frame inside the tube's box (its eight corners' box).
constexpr bool Inside(const Fitted& f, const float* p) {
    return p[0] >= f.socket[0] - kRadius && p[0] <= f.socket[0] + kRadius && p[1] >= f.socket[1] - kRadius && p[1] <= f.socket[1] + kRadius &&
           p[2] >= f.socket[2] && p[2] <= f.socket[2] + kLength;
}
// The gun's hull with it on, at most bodyfit::kMostHull points (loose's kPoints, the same 22): bodyfit::WithExtra on the gun's own hull less its points
// inside the tube's box (its muzzle end, which the tube wraps), with the extras in this order: the tube's front face's four corners (the gun's new front:
// 13.9 cm past the bare muzzle on the AKS-74u), then the other attachments' points (`others`: skin::AttachmentsOnGun's, a sight's), then the tube's back
// face's four (over the barrel, within what the rest spans: aks74uattachtest a8), taken while there's room. So a sight never crowds the tube's front
// out of the cap (the review of 2026-12-02: with the Kobra's eight first and the tube's corners after, the gun's 12 and the Kobra's 8 left the front
// face no room, and a gun let go of had no point past its bare muzzle). On the AKS-74u with its Kobra: 10 + 4 + 8 = 22, its back face and the gun's own
// two "rest" points left out. The hull only: the gun's box (the hands' near-the-gun zone, a pick-up's reach) stays the gun's with its sights, every point
// of the tube within 14 cm of it (hands.cpp).
inline constexpr int kMostOthers = 32;
inline int HullWith(const Fitted& f, const float (*hull)[3], int hullPoints, int restFrom, const float (*others)[3], int otherPoints, float (*out)[3]) {
    if (!out)
        return 0;
    float corners[kCorners][3];
    Corners(f, corners);
    float gun[bodyfit::kMostHull][3];
    int kept = 0, keptFirst = 0;  // (keptFirst: how many of those kept came before restFrom)
    hullPoints = hull ? std::clamp(hullPoints, 0, bodyfit::kMostHull) : 0;
    restFrom = std::clamp(restFrom, 0, hullPoints);
    for (int i = 0; i < hullPoints; ++i) {
        if (Inside(f, hull[i]))
            continue;
        std::memcpy(gun[kept++], hull[i], sizeof(gun[0]));
        keptFirst += i < restFrom ? 1 : 0;
    }
    float extra[kCorners + kMostOthers][3];
    int e = 0;
    for (int i = kCorners / 2; i < kCorners; ++i)
        std::memcpy(extra[e++], corners[i], sizeof(extra[0]));
    for (int j = 0; others && j < otherPoints && j < kMostOthers; ++j)
        std::memcpy(extra[e++], others[j], sizeof(extra[0]));
    for (int i = 0; i < kCorners / 2; ++i)
        std::memcpy(extra[e++], corners[i], sizeof(extra[0]));
    return bodyfit::WithExtra(gun, kept, keptFirst, extra, e, out);
}

constexpr bool RowsFit() {
    for (size_t i = 0; i < std::size(kFitted); ++i) {
        const Fitted& f = kFitted[i];
        // Its muzzle past the bare one, on the bore's line within 2 mm, the tube's front within 1 cm of it.
        if (!(f.muzzle[2] > f.bareMuzzle[2]) || f.muzzle[1] - f.bareMuzzle[1] > 0.002f || f.bareMuzzle[1] - f.muzzle[1] > 0.002f ||
            f.socket[2] + kLength - f.muzzle[2] > 0.01f || f.muzzle[2] - (f.socket[2] + kLength) > 0.01f || !(f.socket[2] < f.bareMuzzle[2]))
            return false;
        for (size_t j = i + 1; j < std::size(kFitted); ++j)
            if (kFitted[j].gunBody == f.gunBody)
                return false;
    }
    return true;
}
static_assert(RowsFit(), "a fitted suppressor's muzzle past its gun's bare one on its bore, at its tube's front; one row a gun");

}  // namespace suppressors
