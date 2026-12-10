// A street gun's fitted hand on its lever from below against the gun, offline (lane-streetguns-1209; the review of 2026-12-09): the left glove (the
// gloves' dump, build\mesh_13755_15051_*) posed by the fitted table and put on the gun by its hold, against the gun's own mesh at rest (its colour
// draw's dump with its palette at rest: f2000test --rest and sg553test --rest write those), measured as tools/magfit.cpp measures its lever fits and
// tools/asvaltest.cpp's A10 the AS Val's (lane-asval-1209's review of 2026-12-09, its first fit's fist hovering 29.7 mm off the gun): the gun less its
// lever's bone, what lies between its two sides at any height and place along it counted as in it (a gun's model is hollow, and open where a grid cuts
// it), and the lever's bone alone; a place's gap the nearer of the two; 2 mm cells round the knob, as tools/m249test.cpp's w4 its M249's. The limits
// are A10's: the palm -2 to 8 mm off the gun or its knob, the index's tip on the knob (3 mm off at most, within 2 cm of the knob's middle), no part of
// the hand more than 4 mm in. A fist from below that never reaches the knob fails it (the review: the F2000's first fit's palm 34.9 mm off, the SG
// 553's 18.4). Header only, reads only; its program links src/handpose.cpp.

#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "../src/handpose.h"
#include "meshdump.h"

namespace streetunder {

// The glove's parts as magfit sees them (asvaltest A10's): the palm without the cuff, each finger's three parts (each vertex on its main bone, less
// those by the joint before it, which a bend pinches in).
inline constexpr int8_t kGloveDepth[handpose::kBones] = {0, 0, 3, 3, 0, 0, 0, 1, 0, 1, 3, 1, 0, 1, 0, 3, 2, 2, 1, 2, 2, 2, 3};  // magfit.cpp's kDepth
struct Glove {
    bool read = false;
    std::vector<meshdump::GloveVertex> vertices;
    std::vector<int> palm;
    std::vector<int> part[5][4];  // [finger][1-3]
};
inline float Apart(const float* a, const float* b) {
    const float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    return std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}
inline Glove LoadGloveParts(const std::string& dir) {
    Glove g;
    std::vector<int> tris;
    if (!meshdump::LoadGlove(dir, g.vertices, tris))
        return g;
    float joints[5][4][3];
    handpose::Joints(joints);
    for (size_t i = 0; i < g.vertices.size(); ++i) {
        const meshdump::GloveVertex& v = g.vertices[i];
        if (v.finger < -1)
            continue;
        int best = 0;
        for (int s = 1; s < 4; ++s)
            if (v.weight[s] > v.weight[best])
                best = s;
        const int b = v.bone[best];
        if (b < 0 || b >= handpose::kBones)
            continue;
        if (v.finger == -1 && b != 0 && b != 4 && b != 5)
            g.palm.push_back(static_cast<int>(i));
        const int f = v.finger, d = kGloveDepth[b];
        if (f >= 0 && d >= 1) {
            const float margin = d >= 2 ? Apart(joints[f][d - 1], joints[f][d]) * 0.35f : f == 0 ? 0.025f : 0.018f;
            if (Apart(v.pos, joints[f][d - 1]) > margin)
                g.part[f][d].push_back(static_cast<int>(i));
        }
    }
    g.read = !g.palm.empty();
    return g;
}
// A rigid 3x4's inverse (the hold: the gun -> the gloves' bind space; its inverse puts the glove on the gun).
inline void InvertRigid(const float* m, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        out[i * 4 + 3] = -(out[i * 4] * m[3] + out[i * 4 + 1] * m[7] + out[i * 4 + 2] * m[11]);
}
// A glove vertex posed by a hand's bones (from the gloves' bind space), then put on the gun by toGun.
inline void PoseVertex(const meshdump::GloveVertex& v, const float (*bones)[12], const float* toGun, float* out) {
    float sum[3] = {};
    for (int s = 0; s < 4; ++s) {
        if (v.weight[s] <= 0.0f || v.bone[s] < 0 || v.bone[s] >= handpose::kBones)
            continue;
        float p[3];
        meshdump::Apply(bones[v.bone[s]], v.pos, p);
        for (int k = 0; k < 3; ++k)
            sum[k] += v.weight[s] * p[k];
    }
    meshdump::Apply(toGun, sum, out);
}
struct Field {
    meshdump::Solid solid;
    std::vector<float> distance;
    float At(const float* p) const {  // metres to the mesh's surface, negative inside; off the grid, a lot
        int x, y, z;
        return solid.Cell(p, x, y, z) ? distance[solid.At(x, y, z)] : 0.05f;
    }
};
struct LeverGun {
    Field rest, lever;
    float At(const float* p) const { return std::min(rest.At(p), lever.At(p)); }
};
inline Field FieldOf(const meshdump::Mesh& mesh, const float* lo, const float* hi, float cell, bool between) {
    Field f;
    f.solid.Build(mesh, lo, hi, cell, -1);
    f.distance = meshdump::DistanceField(f.solid);
    for (int z = 0; between && z < f.solid.n[2]; ++z)
        for (int y = 0; y < f.solid.n[1]; ++y) {
            int lowest = -1, highest = -1;
            for (int x = 0; x < f.solid.n[0]; ++x)
                if (f.solid.depth[f.solid.At(x, y, z)] >= 1) {
                    if (lowest < 0)
                        lowest = x;
                    highest = x;
                }
            for (int x = lowest + 1; lowest >= 0 && x < highest; ++x) {
                float& d = f.distance[f.solid.At(x, y, z)];
                d = std::min(d, -static_cast<float>(std::min(x - lowest, highest - x)) * f.solid.cell);
            }
        }
    return f;
}
// The nearest of these glove vertices to the gun's surface (metres, negative in it).
inline float GapOf(const Glove& g, const std::vector<int>& set, const float (*bones)[12], const float* toGun, const LeverGun& gun) {
    float gap = 1.0f;
    for (int i : set) {
        float p[3];
        PoseVertex(g.vertices[static_cast<size_t>(i)], bones, toGun, p);
        gap = std::min(gap, gun.At(p));
    }
    return gap;
}

// A fitted hand on the lever, against the gun (millimetres).
struct Fit {
    bool read = false;
    std::string missing;    // what wasn't there (a SKIP's text), when not read
    float palm = 0.0f;      // the palm's gap to the gun or its knob (- in it)
    float part[5][3] = {};  // thumb ... little, each finger's three parts from the palm out
    float deepest = 0.0f;   // the furthest in of the palm and every part (- in it)
    float toKnob = 0.0f;    // the index's tip's nearest vertex to the knob's middle
};
// The limits asvaltest A10 holds the AS Val's fit from below to.
inline constexpr float kPalmMost = 8.0f, kPalmLeast = -2.0f, kTipMost = 3.0f, kTipToKnob = 20.0f, kDeepestIn = 4.0f;
inline bool OnTheGun(const Fit& f) {
    return f.read && f.palm <= kPalmMost && f.palm >= kPalmLeast && f.part[1][2] <= kTipMost && f.toKnob <= kTipToKnob && f.deepest >= -kDeepestIn;
}
// The glove (dir's gloves' dump) posed by fingers and put on the gun by hold's inverse, against the gun's colour draw count/start (its palette at
// rest) less the lever's bone, and that bone alone, round the knob (frame bone's space).
inline Fit Measure(const std::string& dir, int count, int start, int frameBone, int leverBone, const float* knob, const float* hold,
                   const float (*fingers)[12]) {
    Fit fit;
    const Glove glove = LoadGloveParts(dir);
    if (!glove.read) {
        fit.missing = "no gloves' dump in " + dir + " (mesh_13755_15051_*: the hands' dump, weapon.txt \"dump 13755 15051\")";
        return fit;
    }
    meshdump::Mesh rest, lever;
    if (!meshdump::LoadDraw(dir, count, frameBone, {leverBone}, rest, -1, 0, start) || !meshdump::LoadDraw(dir, count, frameBone, {}, lever, leverBone, 0, start)) {
        fit.missing = "no body's dump in " + dir + " (mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_*, its palette at rest: the gun's test --rest)";
        return fit;
    }
    const float lo[3] = {knob[0] - 0.12f, knob[1] - 0.12f, knob[2] - 0.14f}, hi[3] = {knob[0] + 0.10f, knob[1] + 0.10f, knob[2] + 0.14f};
    const LeverGun gun{FieldOf(rest, lo, hi, 0.002f, true), FieldOf(lever, lo, hi, 0.002f, false)};
    float toGun[12];
    InvertRigid(hold, toGun);
    fit.palm = GapOf(glove, glove.palm, fingers, toGun, gun) * 1000.0f;
    fit.deepest = fit.palm;
    for (int f = 0; f < 5; ++f)
        for (int d = 1; d <= 3; ++d) {
            fit.part[f][d - 1] = GapOf(glove, glove.part[f][d], fingers, toGun, gun) * 1000.0f;
            fit.deepest = std::min(fit.deepest, fit.part[f][d - 1]);
        }
    float toKnob = 1e9f;
    for (int i : glove.part[1][3]) {
        float p[3];
        PoseVertex(glove.vertices[static_cast<size_t>(i)], fingers, toGun, p);
        toKnob = std::min(toKnob, Apart(p, knob));
    }
    fit.toKnob = toKnob * 1000.0f;
    fit.read = true;
    return fit;
}
// Its numbers, for a check's line.
inline std::string Said(const Fit& f) {
    char text[400];
    std::snprintf(text, sizeof(text), "palm %.1f mm (%.0f to %.0f); thumb %.1f %.1f %.1f; index %.1f %.1f %.1f; middle %.1f %.1f %.1f; ring %.1f %.1f %.1f; little %.1f %.1f "
                                      "%.1f (- in it); the index's tip %.1f mm off (%.0f at most), %.1f mm from the knob's middle (%.0f at most); the deepest %.1f mm in (%.0f "
                                      "at most)",
                  f.palm, kPalmLeast, kPalmMost, f.part[0][0], f.part[0][1], f.part[0][2], f.part[1][0], f.part[1][1], f.part[1][2], f.part[2][0], f.part[2][1],
                  f.part[2][2], f.part[3][0], f.part[3][1], f.part[3][2], f.part[4][0], f.part[4][1], f.part[4][2], f.part[1][2], kTipMost, f.toKnob, kTipToKnob,
                  -f.deepest, kDeepestIn);
    return text;
}

}  // namespace streetunder
