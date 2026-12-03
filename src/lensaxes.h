// A sight's lens's axes on its gun (skin.cpp's ScopeLens): scopezoom's shader reads the sight's marks by a ray's slope on them, (ray.x, ray.y) / ray.z,
// and shows what's along z + slope.x x + slope.y y, so a mark's middle (slope 0) is where the ray is square to x and to y. Pure, no game.
//   z: the gun's z falling `fall` per metre along its y (a held sight's line falls with its gun's sights' when it's set to, HeldSight::gunsLine: its
//      bullets' line).
//   x: the gun's x.
//   y: a magnified sight: the gun's y, as it always was (the picture its own: the reticle's middle shows what's along z, as on the M416's ACOG and the
//      bridge M249's). A reflex sight (the eye's own picture through its glass: a red dot or a holographic sight, drawn at 1x) with its line falling:
//      the gun's y made square to z, so the glass shows what's round it (no step at its rim: with the gun's y it would be shifted `fall` there, 7 mrad on
//      the AKS-74u's Kobra) and its reticle's middle lies on z. With no fall every axis as before, bit for bit.
// Which a sight is, the caller says (reflex): the sight's own kind, never the magnifying weapon.txt "scopepower" asks for (the M416's ACOG at 1.1 is
// still a magnified sight's lens).

#pragma once

#include <cmath>

namespace lensaxes {

inline constexpr float kReflexBelow = 1.2f;  // a held sight's own power under this is a reflex sight's (the shader's own line: no scope's dark edge under it)

inline void Axes(const float* gun, float fall, bool reflex, float* x, float* y, float* z) {
    for (int i = 0; i < 3; ++i)
        z[i] = gun[i * 4 + 2] - fall * gun[i * 4 + 1];
    const float length = std::sqrt(z[0] * z[0] + z[1] * z[1] + z[2] * z[2]);
    for (int i = 0; i < 3; ++i) {
        x[i] = gun[i * 4];
        y[i] = gun[i * 4 + 1];
        z[i] = z[i] / length;
    }
    if (reflex && fall != 0.0f) {
        for (int i = 0; i < 3; ++i)
            y[i] = gun[i * 4 + 1] + fall * gun[i * 4 + 2];
        const float yLength = std::sqrt(y[0] * y[0] + y[1] * y[1] + y[2] * y[2]);
        for (int i = 0; i < 3; ++i)
            y[i] = y[i] / yLength;
    }
}

}  // namespace lensaxes
