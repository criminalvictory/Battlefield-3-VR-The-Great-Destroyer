// The left glove's V on the M416's charging handle measured against the game's meshes (the gun's mesh dump and the gloves'), as the fit of 2026-10-31 was
// judged (the user: the index and middle fingers round the T bar, touching it, "its shaft between them with room, through neither"): the glove where the
// mod puts it on the handle (reload.h's kOnLever), posed by src/handpose.cpp. Header only: tools/leverfit.cpp (onlever=1, vfit=1) and tools/leftliketest.cpp
// (l10) include it once, after meshdump.h. Every field is 0.5 mm voxels over the same box, so both print the same numbers. (Keep the box: around's solid
// leaks where the box cuts the receiver's shell, and a smaller box cuts it elsewhere: of 400 Vs round the handle, 59 measured up to 5 mm shallower in
// a box from y 0.03, z 0.20 to 0.34, every one of them failing either way.)
//   around    the gun round the handle but its magazine: how deep any glove vertex is in it (its solid leaks where the box cuts the receiver's shell: the
//             handle's closed parts, the T bar and its neck, are whole in it; the receiver by rays, below)
//   handle    the handle over the receiver (gun bone 0 above y 0.04; the bone also weights parts inside the gun): the index's and middle's nearest to it
//   front     its neck, shaft and latch in front of the bar (each of its triangles with a corner ahead of the bar's front face): their clearance from the
//             index and middle (its triangles aren't closed: the distance without its sign, the clearance where nothing is in the handle)
//   receiver  the gun but the handle and the magazine, by rays straight up from each glove vertex (an odd number of crossings: in it), the glove slid
//             back with the handle every 5 mm of its 70 mm pull

#pragma once

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

#include "../src/handpose.h"
#include "../src/reload.h"
#include "meshdump.h"

namespace leverv {

constexpr float kVoxel = 0.0005f;
constexpr float kBoxLo[3] = {-0.05f, -0.03f, 0.15f}, kBoxHi[3] = {0.05f, 0.12f, 0.35f};
constexpr float kPullTravel = 0.07f, kPullStep = 0.005f;  // (reload.cpp's kPullTravel)

// A part of the gun as a solid and its distance field (metres to its surface, negative inside; off the grid: far).
struct Field {
    meshdump::Solid solid;
    std::vector<float> distance;
    float At(const float* p) const {
        int x, y, z;
        if (!solid.Cell(p, x, y, z))
            return 0.05f;
        return distance[solid.At(x, y, z)];
    }
};
// The gun's triangles that keep(first index) takes, as a Field over the box.
template <class Keep>
void MakeField(const meshdump::Mesh& gun, Keep keep, Field& field, const float* lo = kBoxLo, const float* hi = kBoxHi) {
    meshdump::Mesh part;
    part.pos = gun.pos;
    part.part = gun.part;
    for (size_t t = 0; t + 2 < gun.tris.size(); t += 3)
        if (keep(t))
            part.tris.insert(part.tris.end(), gun.tris.begin() + static_cast<std::ptrdiff_t>(t), gun.tris.begin() + static_cast<std::ptrdiff_t>(t) + 3);
    field.solid.Build(part, lo, hi, kVoxel, -100);  // (nothing left out: the triangles are already the part's)
    field.distance = meshdump::DistanceField(field.solid);
}

// The gun's triangles but the handle's and the magazine's, in 2 mm columns over x and z: a point is in the gun when a ray straight up from it crosses
// them an odd number of times; its depth is how far up the first of them is.
struct Columns {
    float x0 = -0.06f, z0 = -0.05f, cell = 0.002f;
    int nx = 60, nz = 450;
    std::vector<std::vector<int>> at;
    const meshdump::Mesh* gun = nullptr;
    void Build(const meshdump::Mesh& g) {
        gun = &g;
        at.assign(static_cast<size_t>(nx) * nz, {});
        for (size_t t = 0; t + 2 < g.tris.size(); t += 3) {
            const int part = g.part[g.tris[t]];
            if (part == 0 || part == meshdump::kMagazineBone)
                continue;
            float lo[2] = {1e9f, 1e9f}, hi[2] = {-1e9f, -1e9f};
            for (int c = 0; c < 3; ++c) {
                const float* p = &g.pos[g.tris[t + c] * 3];
                lo[0] = std::min(lo[0], p[0]), hi[0] = std::max(hi[0], p[0]), lo[1] = std::min(lo[1], p[2]), hi[1] = std::max(hi[1], p[2]);
            }
            const int ax = std::max(0, static_cast<int>(std::floor((lo[0] - x0) / cell))), bx = std::min(nx - 1, static_cast<int>(std::floor((hi[0] - x0) / cell)));
            const int az = std::max(0, static_cast<int>(std::floor((lo[1] - z0) / cell))), bz = std::min(nz - 1, static_cast<int>(std::floor((hi[1] - z0) / cell)));
            for (int z = az; z <= bz; ++z)
                for (int x = ax; x <= bx; ++x)
                    at[static_cast<size_t>(z) * nx + x].push_back(static_cast<int>(t));
        }
    }
    // How deep p is in the gun (metres, straight up to its surface; 0 outside).
    float Depth(const float* p) const {
        const int x = static_cast<int>(std::floor((p[0] - x0) / cell)), z = static_cast<int>(std::floor((p[2] - z0) / cell));
        if (x < 0 || z < 0 || x >= nx || z >= nz)
            return 0.0f;
        int crossings = 0;
        float nearest = 1e9f;
        for (int t : at[static_cast<size_t>(z) * nx + x]) {
            const float* a = &gun->pos[gun->tris[t] * 3];
            const float* b = &gun->pos[gun->tris[t + 1] * 3];
            const float* c = &gun->pos[gun->tris[t + 2] * 3];
            // (x, z) inside the triangle's shadow (half open, so an edge two triangles share is crossed once), then its height there.
            const float d = (b[0] - a[0]) * (c[2] - a[2]) - (c[0] - a[0]) * (b[2] - a[2]);
            if (std::fabs(d) < 1e-12f)
                continue;
            const float u = ((p[0] - a[0]) * (c[2] - a[2]) - (c[0] - a[0]) * (p[2] - a[2])) / d;
            const float v = ((b[0] - a[0]) * (p[2] - a[2]) - (p[0] - a[0]) * (b[2] - a[2])) / d;
            if (u < 0.0f || v < 0.0f || u + v >= 1.0f)
                continue;
            const float y = a[1] + u * (b[1] - a[1]) + v * (c[1] - a[1]);
            if (y > p[1]) {
                ++crossings;
                nearest = std::min(nearest, y - p[1]);
            }
        }
        return crossings % 2 ? nearest : 0.0f;
    }
};

// The V on the handle, measured.
struct Fit {
    float sink = 0.0f;        // the deepest any glove vertex is in the gun near the handle (m)
    int sinkFinger = -2;      // its finger (-1 the palm, 0 the thumb ... 4 the little finger)
    float touch[2] = {1, 1};  // the index's and middle's nearest to the handle (m; negative: in it)
    float clear[2] = {1, 1};  // ... and to its neck, shaft and latch
    float pullSink = 0.0f;    // the deepest in the gun but the handle and the magazine at any pull (m)
    float pullAt = 0.0f;      // ... the pull (m)
    int pullFinger = -2;
};

// The handle's parts and the fields round them, from the M416's mesh dump (meshdump::LoadGun).
struct Handle {
    meshdump::Box bar{{1, 1, 1}, {-1, -1, -1}, "the bar"}, shaft{{1, 1, 1}, {-1, -1, -1}, "the shaft"};
    Field around, handle, front;  // (not "near": windows.h makes that nothing)
    Columns receiver;
    void Build(const meshdump::Mesh& gun, const float* lo = kBoxLo, const float* hi = kBoxHi) {
        // The T bar: bone 0's vertices up at the receiver's top, behind its shaft's latch; its shaft and latch just in front of it (tools/leverfit.cpp's).
        for (size_t v = 0; v < gun.part.size(); ++v) {
            const float* p = &gun.pos[v * 3];
            if (gun.part[v] != 0 || p[1] < 0.05f || p[2] < 0.24f || p[2] > 0.285f)
                continue;
            for (int k = 0; k < 3; ++k)
                bar.lo[k] = std::min(bar.lo[k], p[k]), bar.hi[k] = std::max(bar.hi[k], p[k]);
        }
        for (size_t v = 0; v < gun.part.size(); ++v) {
            const float* p = &gun.pos[v * 3];
            if (gun.part[v] != 0 || p[1] < 0.05f || p[2] <= bar.hi[2] || p[2] > bar.hi[2] + 0.04f)
                continue;
            for (int k = 0; k < 3; ++k)
                shaft.lo[k] = std::min(shaft.lo[k], p[k]), shaft.hi[k] = std::max(shaft.hi[k], p[k]);
        }
        MakeField(gun, [&](size_t t) { return gun.part[gun.tris[t]] != meshdump::kMagazineBone; }, around, lo, hi);
        MakeField(gun, [&](size_t t) { return gun.part[gun.tris[t]] == 0 && gun.pos[gun.tris[t] * 3 + 1] > 0.04f; }, handle, lo, hi);
        MakeField(gun, [&](size_t t) {
            if (gun.part[gun.tris[t]] != 0)
                return false;
            bool ahead = false;
            for (int c = 0; c < 3; ++c) {
                const float* p = &gun.pos[gun.tris[t + c] * 3];
                if (p[1] < 0.05f)
                    return false;
                ahead = ahead || p[2] > bar.hi[2] + 0.0002f;
            }
            return ahead;
        }, front, lo, hi);
        receiver.Build(gun);
    }
    // The left glove posed by f at width, at reload.h's kOnLever, measured; pulls: the receiver at every pull too (its rays are most of the time). placed:
    // the glove's vertices in the gun's model space.
    Fit Measure(const std::vector<meshdump::GloveVertex>& glove, const handpose::Fingers& f, float width, bool pulls, std::vector<float>* placed = nullptr) const {
        const std::vector<float> p = meshdump::PoseGlove(glove, f, width);
        Fit m;
        std::vector<float> q(p.size());
        for (size_t i = 0; i < glove.size(); ++i) {
            meshdump::Apply(reload::kOnLever, &p[i * 3], &q[i * 3]);
            const int finger = glove[i].finger;
            if (const float d = -around.At(&q[i * 3]); d > m.sink)
                m.sink = d, m.sinkFinger = finger;
            if (finger == 1 || finger == 2) {
                m.touch[finger - 1] = std::min(m.touch[finger - 1], handle.At(&q[i * 3]));
                m.clear[finger - 1] = std::min(m.clear[finger - 1], front.At(&q[i * 3]));
            }
        }
        if (pulls)
            for (size_t i = 0; i < glove.size(); ++i)
                for (int step = 0; step * kPullStep <= kPullTravel + 1e-4f; ++step) {
                    const float pull = kPullStep * static_cast<float>(step);
                    const float back[3] = {q[i * 3], q[i * 3 + 1], q[i * 3 + 2] - pull};
                    if (const float d = receiver.Depth(back); d > m.pullSink)
                        m.pullSink = d, m.pullAt = pull, m.pullFinger = glove[i].finger;
                }
        if (placed)
            *placed = q;
        return m;
    }
};

// The bounds the V is fitted to (tools/leverfit.cpp vfit=1) and checked against (leftliketest l9): the fit of 2026-10-31 by these same measures at its
// own posing (1.15, the fingers slimmed): nothing in the gun past the surface's voxel (0.25 mm), the index and middle each 0.5 mm from the handle (the
// voxel beside its surface), its neck, shaft and latch 2.5 and 1.8 mm clear of them (the fit's own words: "1.5 and 1.9"), the receiver 0.28 mm in at most
// (at a 20 mm pull). So: nothing past 0.25 mm, each within 0.5 mm of the handle, both 1.5 mm or more clear of its neck, shaft and latch, the receiver
// 0.3 mm in at most at any pull.
constexpr float kSinkMost = 0.00025f, kTouchMost = 0.0005f, kClearLeast = 0.0015f, kPullMost = 0.0003f;
inline bool Holds(const Fit& m) {
    return m.sink <= kSinkMost && m.touch[0] <= kTouchMost && m.touch[1] <= kTouchMost && m.clear[0] >= kClearLeast && m.clear[1] >= kClearLeast &&
           m.pullSink <= kPullMost;
}

}  // namespace leverv
