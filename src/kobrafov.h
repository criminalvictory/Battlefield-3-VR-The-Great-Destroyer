// The Kobra's marks of every gun as baked before 2026-12-02, for weapon.txt "kobrafov 15": at the first person's projection 7.596 (FOV 15), carried over
// from the ACOG's and never read off the Kobra's own draw. The game draws them at 6.314 (FOV 18: the Uprising run's "Glass 83_18_0: the view's projection
// 6.314", and the data's ZoomRenderFov 18 on all 16 Kobras the campaign gives), which scopemarks::kKobra is baked with since K1 (the default). Kept for
// K1's comparison film and as the way back should that film fail (docs/research/aks74u-attachments.md, section 1). tools/scopemarks.ps1's bake is linear
// in that projection (each mark's slope times weapon over world), so the old marks are today's times 7.596 / 6.314, their u v as they are: within 1.1e-5
// of slope of the old file's numbers (both rounded to 1e-5; tools/aks74uattachtest.cpp a11 holds them to it). Pure, no game.

#pragma once

#include <array>
#include <cstddef>
#include <iterator>

#include "scopemarks.h"

namespace kobrafov {

inline constexpr float kGame = 6.314f, kBefore = 7.596f, kScale = kBefore / kGame;

using Bright = std::array<scopemarks::Vertex, std::size(scopemarks::kKobraBright)>;
constexpr Bright Before() {
    Bright out{};
    for (size_t i = 0; i < out.size(); ++i)
        out[i] = {scopemarks::kKobraBright[i].x * kScale, scopemarks::kKobraBright[i].y * kScale, scopemarks::kKobraBright[i].u, scopemarks::kKobraBright[i].v};
    return out;
}
inline constexpr Bright kBeforeBright = Before();
inline constexpr scopemarks::Marks kBeforeMarks{nullptr, 0, kBeforeBright.data(), static_cast<int>(kBeforeBright.size()),
                                                {scopemarks::kKobra.color[0], scopemarks::kKobra.color[1], scopemarks::kKobra.color[2]},
                                                scopemarks::kKobra.reach * kScale};

static_assert(scopemarks::kKobra.bright == scopemarks::kKobraBright && scopemarks::kKobra.brightCount == static_cast<int>(std::size(scopemarks::kKobraBright)) &&
                  !scopemarks::kKobra.dark,
              "the Kobra's marks one bright list, no dark lines: the old ones made from it");

}  // namespace kobrafov
