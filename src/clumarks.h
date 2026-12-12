#pragma once
// The Javelin's CLU picture's marks (javelin.h's CluOn, skin.cpp's lens on its eyepiece). The CLU's own reticle is drawn by its zoomed model's HUD
// material (Weapons/FGM148/FGM148_HUD, a shader graph with no texture) on a plane of that model, not from the game's sheet of scope markings, so it
// can't be taken the way the other scopes' marks are (scopemarks.h, tools\scopemarks.ps1). These are plain marks of the mod's own instead: a centre
// cross, and the seek box's four corners at the lock's AcceptanceAngle (5 degrees off the line: its LockingControllerData's), each a light line with a
// dark edge, so it shows on a night sky and a lit wall alike. Placed by the world's slope from the CLU's line, as every scope's marks: they stay on
// what's under them as the eye moves behind the glass. Nothing of the lock's progress is drawn (javelin.h: its fields aren't measured).
// Their map is made on the CPU once (Make), in the lens shader's own layout (gunshaders.h's kScopeZoom: u = 0.5 + x k, v = 0.5 - y k with
// k = 0.5 / (reach 1.02); a texel's colour premultiplied by its cover, the cover in alpha; the shader draws colour * (1 - alpha) + rgb * 5).
// Pure, header only (no game calls, no logs): scopezoom.cpp, tools/javelintest.cpp.

#include <cmath>
#include <cstdint>
#include <vector>

#include "scopemarks.h"

namespace clumarks {

// In the world's slope from the CLU's line (tan of the angle off it; x and y alike, the marks are symmetric).
constexpr float kSeek = 0.08749f;    // tan(5 degrees): the seek box's corners
constexpr float kCornerArm = 0.022f;  // each corner's two arms, from the corner inward
constexpr float kCrossGap = 0.004f;   // the cross's four arms, from this far off the middle ...
constexpr float kCrossEnd = 0.028f;   // ... to this
constexpr float kCore = 0.0010f;      // a line's light middle, across
constexpr float kEdge = 0.0005f;      // its dark edge, each side
constexpr float kLight = 0.3f;        // the light's colour in the map: the lens draws it five times over (1.5, a little over the picture's white)
constexpr float kReach = 0.0890f;     // the furthest of them from the line (the corners' outer edges at 0.0885)
constexpr int kSize = 512;            // the map's side, texels (2.8 texels to a line's light middle)

// The marks as scopezoom's lens takes them: no triangles of the game's sheet (the map is Make's), reaching kReach.
inline constexpr scopemarks::Marks kMarks{nullptr, 0, nullptr, 0, {0.0f, 0.0f, 0.0f}, kReach};

// Which marks scopezoom.cpp's OnFrame makes this frame, of its maps (each its marks, its view, null till made, and failed): these whenever they're
// waiting, wherever they stand among the maps (made on the CPU, they need no sheet of the game's, so a sight still waiting for the sheet, tried
// again each frame, never holds them back), and the first other sight's waiting, from the sheet, as it always was.
struct Wanted {
    bool clu = false;
    const scopemarks::Marks* sheet = nullptr;
};
template <class Maps>
inline Wanted WantedNow(const Maps& maps) {
    Wanted w;
    for (const auto& m : maps)
        if (!m.view && !m.failed) {
            if (m.marks == &kMarks)
                w.clu = true;
            else if (!w.sheet)
                w.sheet = m.marks;
        }
    return w;
}

struct Rect {
    float x0, y0, x1, y1;
};
// The lines' light middles: the cross's four arms, then each corner's two (inward from the corner, each a half line past it so the two meet square).
inline std::vector<Rect> Lines() {
    const float h = kCore * 0.5f;
    std::vector<Rect> r = {{kCrossGap, -h, kCrossEnd, h}, {-kCrossEnd, -h, -kCrossGap, h}, {-h, kCrossGap, h, kCrossEnd}, {-h, -kCrossEnd, h, -kCrossGap}};
    for (const float sx : {-1.0f, 1.0f})
        for (const float sy : {-1.0f, 1.0f}) {
            const float outX = sx * (kSeek + h), inX = sx * (kSeek - kCornerArm), outY = sy * (kSeek + h), inY = sy * (kSeek - kCornerArm);
            r.push_back({std::fmin(outX, inX), sy * kSeek - h, std::fmax(outX, inX), sy * kSeek + h});  // across
            r.push_back({sx * kSeek - h, std::fmin(outY, inY), sx * kSeek + h, std::fmax(outY, inY)});  // up or down
        }
    return r;
}

// How much of the box [x0, x1] x [y0, y1] a rectangle covers (0 to 1), grown by grow on every side.
inline float Cover(const Rect& r, float grow, float x0, float y0, float x1, float y1) {
    const float w = std::fmin(x1, r.x1 + grow) - std::fmax(x0, r.x0 - grow), h = std::fmin(y1, r.y1 + grow) - std::fmax(y0, r.y0 - grow);
    return w > 0.0f && h > 0.0f ? w * h / ((x1 - x0) * (y1 - y0)) : 0.0f;
}

// The slope a texel's edges lie at (level 0), as the lens shader reads the map.
inline float SlopeOfU(float u) { return (u - 0.5f) * 2.0f * kReach * 1.02f; }
inline float SlopeOfV(float v) { return (0.5f - v) * 2.0f * kReach * 1.02f; }

// What the marks are over a box of slope: the light's cover and the cover of light and edge together (the light over its dark edge).
struct Seen {
    float light = 0.0f, alpha = 0.0f;
};
inline Seen At(const std::vector<Rect>& lines, float x0, float y0, float x1, float y1) {
    float light = 0.0f, dark = 0.0f;
    for (const Rect& r : lines) {
        light = std::fmax(light, Cover(r, 0.0f, x0, y0, x1, y1));
        dark = std::fmax(dark, Cover(r, kEdge, x0, y0, x1, y1));
    }
    return {light, light + dark * (1.0f - light)};
}

// The map: kSize x kSize texels of RGBA8 (R first; colour premultiplied, the cover in alpha), then each smaller level down to 1 x 1, one after
// another in texels (level l: side[l] across, from offset[l]). Each smaller level the mean of the four texels under each of its own.
struct Map {
    std::vector<uint32_t> texels;
    int levels = 0;
    int side[16] = {}, offset[16] = {};
};
inline uint32_t Pack(float light, float alpha) {
    const auto byte = [](float v) { return static_cast<uint32_t>(std::lround(std::fmin(std::fmax(v, 0.0f), 1.0f) * 255.0f)); };
    const uint32_t c = byte(kLight * light);
    return c | c << 8 | c << 16 | byte(alpha) << 24;
}
inline Map Make() {
    Map m;
    const std::vector<Rect> lines = Lines();
    std::vector<float> light(static_cast<size_t>(kSize) * kSize, 0.0f), alpha(light.size(), 0.0f);
    // Only the texels near a line: the rest is clear.
    for (const Rect& r : lines) {
        const float g = kEdge;
        const auto texel = [](float slope, bool v) {
            const float t = v ? 0.5f - slope / (2.0f * kReach * 1.02f) : 0.5f + slope / (2.0f * kReach * 1.02f);
            return static_cast<int>(std::floor(t * kSize));
        };
        const auto inMap = [](int t) { return t < 0 ? 0 : t > kSize - 1 ? kSize - 1 : t; };
        const int i0 = inMap(texel(r.x0 - g, false) - 1), i1 = inMap(texel(r.x1 + g, false) + 1);
        const int j0 = inMap(texel(r.y1 + g, true) - 1), j1 = inMap(texel(r.y0 - g, true) + 1);
        for (int j = j0; j <= j1; ++j)
            for (int i = i0; i <= i1; ++i) {
                const float x0 = SlopeOfU(static_cast<float>(i) / kSize), x1 = SlopeOfU(static_cast<float>(i + 1) / kSize);
                const float y1 = SlopeOfV(static_cast<float>(j) / kSize), y0 = SlopeOfV(static_cast<float>(j + 1) / kSize);
                const Seen s = At(lines, x0, y0, x1, y1);
                const size_t at = static_cast<size_t>(j) * kSize + i;
                light[at] = s.light;
                alpha[at] = s.alpha;
            }
    }
    m.texels.reserve(static_cast<size_t>(kSize) * kSize * 4 / 3 + 1);
    int side = kSize, offset = 0;
    std::vector<float> l = light, a = alpha;
    while (true) {
        m.side[m.levels] = side;
        m.offset[m.levels] = offset;
        ++m.levels;
        for (size_t k = 0; k < l.size(); ++k)
            m.texels.push_back(Pack(l[k], a[k]));
        offset += side * side;
        if (side == 1)
            break;
        const int half = side / 2;
        std::vector<float> nl(static_cast<size_t>(half) * half), na(nl.size());
        for (int j = 0; j < half; ++j)
            for (int i = 0; i < half; ++i) {
                const size_t p = static_cast<size_t>(2 * j) * side + 2 * i, q = p + side;
                nl[static_cast<size_t>(j) * half + i] = (l[p] + l[p + 1] + l[q] + l[q + 1]) * 0.25f;
                na[static_cast<size_t>(j) * half + i] = (a[p] + a[p + 1] + a[q] + a[q + 1]) * 0.25f;
            }
        l.swap(nl);
        a.swap(na);
        side = half;
    }
    return m;
}

}  // namespace clumarks
