// The magazine held by its base in the fist (the owner, 2026-12-09: a second grip on a stick magazine, the base in the palm, the thumb up one face and the
// fingers up the other, as in his photos): what tools/magfit.cpp's base mode fits the hand on and tools/magbasetest.cpp checks the tables on, the same
// code for both. The magazine's other draws (an AK's ribs, the Mk11's sleeve, the Saiga's shells) added to its mesh; points over its faces; its floor
// plate; the glove's parts and the measures of a grip on it (each part's height above the plate, which face each is on). Header only.

#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "meshdump.h"

namespace magbase {

using meshdump::Apply;
using meshdump::Dot;
using meshdump::GloveVertex;
using meshdump::Mesh;

constexpr float kPi = 3.14159265f;
constexpr float kDegree = kPi / 180.0f;
// Each glove bone's place along its finger (tools/magfit.cpp's kDepth): 1 the first part from the palm .. 3 the last; 0 the palm's.
constexpr int8_t kDepth[handpose::kBones] = {0, 0, 3, 3, 0, 0, 0, 1, 0, 1, 3, 1, 0, 1, 0, 3, 2, 2, 1, 2, 2, 2, 3};

// A dump's vertex buffer as the draw had it bound: dump.txt's "vb 0 stride S offset O".
inline bool VertexBuffer(const std::string& name, size_t& offset, unsigned& stride) {
    std::ifstream text(name + "dump.txt");
    std::string word;
    while (text >> word)
        if (word == "vb") {
            int slot = -1;
            std::string strideWord, offsetWord;
            unsigned s = 0, o = 0;
            if (text >> slot >> strideWord >> s >> offsetWord >> o && slot == 0) {
                offset = o, stride = s;
                return true;
            }
            return false;
        }
    return false;
}

// Another draw of the magazine: "add <count>@<start> <its bone> <the first draw's bone>": its triangles on its own bone (no other: the Mk11's sleeve
// draw 1902 also has the frame's plate at the stock on its bone 0), its bone the first draw's bone, whose place the first draw's own palette says.
// "... in <count>@<start> at <vertex>": a draw that was never dumped by itself (the AK-74M's ribs, 894@22035) read from a dump that has it in its
// buffers: its indices at <start> in that dump's index buffer, its first vertex <vertex> in that dump's vertex buffer, every vertex on the first
// draw's bone (that draw's own palette was never seen).
struct Piece {
    int count = 0, start = 0, ownBone = 0, firstBone = 0;
    int inCount = -1, inStart = 0, baseVertex = 0;
};

// Reads one "add" from argv[i] on; used: how many words it took. False: not an add.
inline bool ParsePiece(int argc, char** argv, int i, Piece& p, int& used) {
    if (i + 3 >= argc || std::strcmp(argv[i], "add"))
        return false;
    meshdump::ParseDraw(argv[i + 1], p.count, p.start);
    p.ownBone = std::atoi(argv[i + 2]);
    p.firstBone = std::atoi(argv[i + 3]);
    used = 4;
    if (i + 7 < argc && !std::strcmp(argv[i + 4], "in") && !std::strcmp(argv[i + 6], "at")) {
        meshdump::ParseDraw(argv[i + 5], p.inCount, p.inStart);
        p.baseVertex = std::atoi(argv[i + 7]);
        used = 8;
    }
    return true;
}

inline void Invert(const float* m, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        out[i * 4 + 3] = -(out[i * 4] * m[3] + out[i * 4 + 1] * m[7] + out[i * 4 + 2] * m[11]);
}

inline void Compose(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        out[i * 4 + 3] += a[i * 4 + 3];
    }
}

// The piece added to mesh, in the space the first draw (firstCount@firstStart) was loaded in: its bone loadFrame's. Its vertices' part: -2.
inline bool AddPiece(const std::string& dir, const Piece& piece, int firstCount, int firstStart, int loadFrame, Mesh& mesh) {
    const bool inOther = piece.inCount >= 0;
    const std::string name = dir + "\\mesh_" + std::to_string(inOther ? piece.inCount : piece.count) + "_" + std::to_string(inOther ? piece.inStart : piece.start) + "_";
    const auto vb = meshdump::ReadAll(name + "vb0.bin"), ib = meshdump::ReadAll(name + "ib.bin"), bones = meshdump::ReadAll(name + "bones.bin");
    const auto first = meshdump::ReadAll(dir + "\\mesh_" + std::to_string(firstCount) + "_" + std::to_string(firstStart) + "_bones.bin");
    size_t vbOffset = 0;
    unsigned stride = 0;
    if (vb.empty() || ib.size() < static_cast<size_t>(piece.start + piece.count) * 2 || !VertexBuffer(name, vbOffset, stride) || vbOffset >= vb.size() ||
        first.size() < 48u * (std::max(loadFrame, piece.firstBone) + 1) || (!inOther && bones.size() < 48u * (piece.ownBone + 1))) {
        std::printf("add %d@%d: its dump %s isn't whole\n", piece.count, piece.start, name.c_str());
        return false;
    }
    if (stride != static_cast<unsigned>(meshdump::kStride)) {  // (a depth pass, 16 bytes a vertex: the same triangles as the colour draws, nothing to add)
        std::printf("add %d@%d: %u bytes a vertex, not a colour draw's %d\n", piece.count, piece.start, stride, meshdump::kStride);
        return false;
    }
    const float* f = reinterpret_cast<const float*>(first.data());
    float toLoad[12], onLoad[12], toOwn[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    Invert(f + loadFrame * 12, toLoad);
    Compose(toLoad, f + piece.firstBone * 12, onLoad);
    const float* b = inOther ? nullptr : reinterpret_cast<const float*>(bones.data());
    const int boneCount = static_cast<int>(bones.size() / 48);
    if (!inOther)
        Invert(b + piece.ownBone * 12, toOwn);
    const size_t n = (vb.size() - vbOffset) / stride;
    std::vector<int> index(n, -1);
    std::vector<int> mainBone(n, -1);
    size_t kept = 0, left = 0;
    for (int i = piece.start; i + 2 < piece.start + piece.count; i += 3) {
        int corner[3];
        bool keep = true;
        for (int c = 0; c < 3; ++c) {
            uint16_t raw;
            std::memcpy(&raw, &ib[2 * (i + c)], 2);
            const size_t v = static_cast<size_t>(raw) + (inOther ? piece.baseVertex : 0);
            if (v >= n) {
                keep = false;
                continue;
            }
            if (index[v] < 0) {
                const uint8_t* o = &vb[vbOffset + v * stride];
                uint16_t h[3];
                std::memcpy(h, o, 6);
                const float p[3] = {meshdump::Half(h[0]), meshdump::Half(h[1]), meshdump::Half(h[2])};
                float own[3] = {p[0], p[1], p[2]};
                if (!inOther) {
                    float sum[3] = {}, wsum = 0.0f;
                    int mainWeight = -1;
                    for (int s = 0; s < 4; ++s) {
                        const int bone = o[8 + s], w = o[12 + s];
                        if (!w)
                            continue;
                        if (bone >= boneCount) {
                            std::printf("add %d@%d: a vertex on bone %d, its palette has %d\n", piece.count, piece.start, bone, boneCount);
                            return false;
                        }
                        float q[3];
                        Apply(b + bone * 12, p, q);
                        for (int k = 0; k < 3; ++k)
                            sum[k] += q[k] * w;
                        wsum += static_cast<float>(w);
                        if (w > mainWeight)
                            mainWeight = w, mainBone[v] = bone;
                    }
                    if (wsum > 0)
                        for (int k = 0; k < 3; ++k)
                            sum[k] /= wsum;
                    Apply(toOwn, sum, own);
                }
                float at[3];
                Apply(onLoad, own, at);
                index[v] = static_cast<int>(mesh.part.size());
                mesh.pos.insert(mesh.pos.end(), at, at + 3);
                mesh.part.push_back(-2);
            }
            if (!inOther && mainBone[v] != piece.ownBone)
                keep = false;
            corner[c] = index[v];
        }
        if (keep) {
            mesh.tris.insert(mesh.tris.end(), corner, corner + 3);
            ++kept;
        } else {
            ++left;
        }
    }
    std::printf("add %d@%d: %zu triangles on its bone %d as the first draw's bone %d (%zu left out)\n", piece.count, piece.start, kept, piece.ownBone, piece.firstBone, left);
    return kept > 0;
}

// Points over the magazine's faces about every step metres, x y z each (a plain box of a magazine has no vertex between its corners).
inline std::vector<float> FacePoints(const Mesh& mesh, float step = 0.002f) {
    std::vector<float> out;
    for (size_t t = 0; t + 2 < mesh.tris.size(); t += 3) {
        const float* a = &mesh.pos[mesh.tris[t] * 3];
        const float* b = &mesh.pos[mesh.tris[t + 1] * 3];
        const float* c = &mesh.pos[mesh.tris[t + 2] * 3];
        float span = 0.0f;
        for (int k = 0; k < 3; ++k)
            span = std::max({span, std::fabs(b[k] - a[k]), std::fabs(c[k] - a[k]), std::fabs(c[k] - b[k])});
        const int steps = std::clamp(static_cast<int>(span / step), 1, 80);
        for (int i = 0; i <= steps; ++i)
            for (int j = 0; i + j <= steps; ++j) {
                const float u = static_cast<float>(i) / steps, w = static_cast<float>(j) / steps;
                for (int k = 0; k < 3; ++k)
                    out.push_back(a[k] + (b[k] - a[k]) * u + (c[k] - a[k]) * w);
            }
    }
    return out;
}

// The floor plate: the magazine's bottom face, its lean phi (degrees) about the gun's x: its axis there Y = (0, cos phi, -sin phi) from the base up
// (positive: the base forward of the axis above it, an AK's curve), Z = (0, sin phi, cos phi) forward along the plate, X the gun's x. Its points:
// those within 2 mm of the lowest along Y; the lean with the most of them, near ties to the lean of the magazine's lowest 4 cm. level: the plate's
// height along Y (its points' mean); corner: its front edge (back: its back edge) at x = the magazine's middle, on the plate.
struct Plate {
    float phi = 0.0f, lean = 0.0f;
    float X[3] = {1, 0, 0}, Y[3] = {0, 1, 0}, Z[3] = {0, 0, 1};
    float level = 0.0f, centre[3] = {}, corner[3] = {};
    float length = 0.0f, width = 0.0f, middle = 0.0f;
    int points = 0;
};

inline bool FindPlate(const std::vector<float>& pts, bool back, Plate& plate, bool print) {
    const size_t n = pts.size() / 3;
    if (n < 10)
        return false;
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (size_t i = 0; i < n; ++i)
        for (int k = 0; k < 3; ++k)
            lo[k] = std::min(lo[k], pts[i * 3 + k]), hi[k] = std::max(hi[k], pts[i * 3 + k]);
    plate.middle = (lo[0] + hi[0]) / 2;
    // The lean of its lower part: the middles of two bands' front and back, 5 and 8 cm over its lowest point (above a slanted plate's own slope).
    auto bandMid = [&](float y0, float y1) {
        float zl = 1e9f, zh = -1e9f;
        for (size_t i = 0; i < n; ++i)
            if (pts[i * 3 + 1] >= y0 && pts[i * 3 + 1] < y1)
                zl = std::min(zl, pts[i * 3 + 2]), zh = std::max(zh, pts[i * 3 + 2]);
        return zh > zl ? (zl + zh) / 2 : 1e9f;
    };
    const float z1 = bandMid(lo[1] + 0.050f, lo[1] + 0.055f), z2 = bandMid(lo[1] + 0.080f, lo[1] + 0.085f);
    plate.lean = z1 < 1e8f && z2 < 1e8f ? std::atan2(-(z2 - z1), 0.030f) / kDegree : 0.0f;
    struct Count {
        float phi;
        int points;
    };
    std::vector<Count> counts;
    int most = 0;
    for (float phi = -70.0f; phi <= 70.001f; phi += 0.5f) {
        const float y[3] = {0.0f, std::cos(phi * kDegree), -std::sin(phi * kDegree)};
        float least = 1e9f;
        for (size_t i = 0; i < n; ++i)
            least = std::min(least, Dot(&pts[i * 3], y));
        int c = 0;
        for (size_t i = 0; i < n; ++i)
            if (Dot(&pts[i * 3], y) < least + 0.002f)
                ++c;
        counts.push_back({phi, c});
        most = std::max(most, c);
    }
    // (Near ties: a flat plate counts much the same over a degree or two either way.)
    const int tie = most - std::max(2, most / 50);
    float best = 0.0f, bestOff = 1e9f;
    for (const Count& c : counts)
        if (c.points >= tie && std::fabs(c.phi - plate.lean) < bestOff)
            bestOff = std::fabs(c.phi - plate.lean), best = c.phi;
    plate.phi = best;
    const float s = std::sin(best * kDegree), co = std::cos(best * kDegree);
    const float Y[3] = {0.0f, co, -s}, Z[3] = {0.0f, s, co};
    std::memcpy(plate.Y, Y, sizeof(Y));
    std::memcpy(plate.Z, Z, sizeof(Z));
    float least = 1e9f;
    for (size_t i = 0; i < n; ++i)
        least = std::min(least, Dot(&pts[i * 3], Y));
    float sum[3] = {}, zl = 1e9f, zh = -1e9f, xl = 1e9f, xh = -1e9f;
    int c = 0;
    for (size_t i = 0; i < n; ++i) {
        const float* p = &pts[i * 3];
        if (Dot(p, Y) >= least + 0.002f)
            continue;
        for (int k = 0; k < 3; ++k)
            sum[k] += p[k];
        zl = std::min(zl, Dot(p, Z)), zh = std::max(zh, Dot(p, Z));
        xl = std::min(xl, p[0]), xh = std::max(xh, p[0]);
        ++c;
    }
    plate.points = c;
    for (int k = 0; k < 3; ++k)
        plate.centre[k] = sum[k] / c;
    plate.level = Dot(plate.centre, Y);
    plate.length = zh - zl, plate.width = xh - xl;
    const float edge = (back ? zl : zh) - Dot(plate.centre, Z);
    for (int k = 0; k < 3; ++k)
        plate.corner[k] = plate.centre[k] + edge * Z[k];
    plate.corner[0] = plate.middle;
    if (print) {
        std::printf("the floor plate: leans %.1f degrees (the lowest 4 cm lean %.1f), %d points, %.1f cm long and %.1f cm wide; its middle (%.4f %.4f %.4f), its %s edge at (%.4f %.4f %.4f)\n", plate.phi,
                    plate.lean, plate.points, plate.length * 100.0f, plate.width * 100.0f, plate.centre[0], plate.centre[1], plate.centre[2], back ? "back" : "front", plate.corner[0], plate.corner[1],
                    plate.corner[2]);
        std::printf("  the most points by lean:");
        for (const Count& k : counts)
            if (k.points >= most * 0.8f)
                std::printf(" %.1f:%d", k.phi, k.points);
        std::printf("\n");
    }
    return c > 0;
}

// The glove's parts (tools/magfit.cpp's, the same rules): 0 the palm with the cuff, 1 the thumb, 2-5 the fingers; the palm without the cuff; each
// finger's vertices by its part 1-3, without those at the joint before it, which the joint's bend pinches inwards.
struct GloveSets {
    std::vector<int> part[6], palmOnly, seg[5][4];
    float joints[5][4][3] = {};
};

inline void BuildSets(const std::vector<GloveVertex>& glove, GloveSets& s) {
    handpose::Joints(s.joints);
    for (size_t i = 0; i < glove.size(); ++i) {
        if (glove[i].finger < -1)
            continue;
        s.part[glove[i].finger + 1].push_back(static_cast<int>(i));
        int best = 0;
        for (int k = 1; k < 4; ++k)
            if (glove[i].weight[k] > glove[i].weight[best])
                best = k;
        const int b = glove[i].bone[best];
        if (glove[i].finger == -1 && b != 0 && b != 4 && b != 5)
            s.palmOnly.push_back(static_cast<int>(i));
        const int f = glove[i].finger;
        if (f >= 0 && kDepth[b] >= 1) {
            const float* j0 = s.joints[f][kDepth[b] - 1];
            const float dx = glove[i].pos[0] - j0[0], dy = glove[i].pos[1] - j0[1], dz = glove[i].pos[2] - j0[2];
            const float* j1 = s.joints[f][kDepth[b]];
            const float ex = j1[0] - j0[0], ey = j1[1] - j0[1], ez = j1[2] - j0[2];
            const float length = std::sqrt(ex * ex + ey * ey + ez * ez);
            const float margin = kDepth[b] >= 2 ? length * 0.35f : f == 0 ? 0.025f : 0.018f;
            if (std::sqrt(dx * dx + dy * dy + dz * dz) > margin)
                s.seg[f][kDepth[b]].push_back(static_cast<int>(i));
        }
    }
}

inline void PosePoint(const std::vector<GloveVertex>& glove, const float (*bones)[12], int i, float* out) {
    const GloveVertex& v = glove[i];
    out[0] = out[1] = out[2] = 0.0f;
    for (int s = 0; s < 4; ++s) {
        if (v.weight[s] <= 0 || v.bone[s] >= handpose::kBones)
            continue;
        float p[3];
        Apply(bones[v.bone[s]], v.pos, p);
        for (int k = 0; k < 3; ++k)
            out[k] += v.weight[s] * p[k];
    }
}

// A finger's joint j (0 its root on the palm .. 3 its tip) as these bones pose it, in the bind space.
inline void JointOf(const float (*bones)[12], const float (*joints)[4][3], int f, int j, float* out) {
    const int depth = std::min(j + 1, 3);
    for (int b = 0; b < handpose::kBones; ++b)
        if (meshdump::kFinger[b] == f && kDepth[b] == depth) {
            Apply(bones[b], joints[f][j], out);
            return;
        }
    out[0] = out[1] = out[2] = 0.0f;
}

// The way the thumb's pad faces, posed (its last bone's turn of the pad's way at rest: handpose.cpp's, the palm's and across's sum), in the bind space.
inline void ThumbPad(const float (*bones)[12], float* out) {
    float pad[3] = {meshdump::kPalm[0] + meshdump::kAcross[0], meshdump::kPalm[1] + meshdump::kAcross[1], meshdump::kPalm[2] + meshdump::kAcross[2]};
    meshdump::Normalize(pad);
    for (int b = 0; b < handpose::kBones; ++b)
        if (meshdump::kFinger[b] == 0 && kDepth[b] == 3) {
            for (int k = 0; k < 3; ++k)
                out[k] = bones[b][k * 4] * pad[0] + bones[b][k * 4 + 1] * pad[1] + bones[b][k * 4 + 2] * pad[2];
            meshdump::Normalize(out);
            return;
        }
}

// What tools/magbasetest.cpp holds every table to (b2), and tools/magfit.cpp's base fit five times as dear past it: above the plate (mm), the thumb's tip
// and the index's last part at least and at most, the little finger's at most; the fist's bottom under the plate (mm; negative: the plate below the
// fist), as the owner's photos have it, the plate about level with the fist's bottom; the magazine's axis at least this far off the palm's normal
// (degrees: 90 in the palm's plane, the photos' fist; the first fit's tables, the magazine standing on an upturned palm, 27.5 to 42.5; every middle
// grip table 85 to 106). (The index to 90 and the fist to 25 mm under: the Mk11's magazine is 6 cm below its well, shorter than the hand is wide, so
// its index is on the well's bottom edge, 8 cm up, and its fist sits lower.)
constexpr float kThumbLeast = 45.0f, kThumbMost = 90.0f, kIndexLeast = 45.0f, kIndexMost = 90.0f, kLittleMost = 20.0f;
constexpr float kBelowLeast = -6.0f, kBelowMost = 25.0f, kAxisPalmLeast = 70.0f;

// How a grip lies on the magazine, from the gun's frame: each part's height above the plate (mm: the thumb's tip, each finger's last part's middle),
// the lowest of the glove below it (mm, positive below), the thumb's last part's angle from the magazine's axis (degrees), the thumb's tip behind
// the plate's front edge (mm), which side of the magazine's middle the thumb's tip and the index's first part are (x, m), the thumb's pad's way's x;
// the magazine's axis at its base (the plate's Y) off the way the palm faces (degrees: 90 the axis in the palm's plane, under 90 tipped towards where
// the palm faces, the magazine standing on it).
struct Measure {
    float height[5] = {}, below = 0.0f, thumbLine = 0.0f, thumbBehind = 0.0f, thumbX = 0.0f, indexX = 0.0f, padX = 0.0f, axisPalm = 0.0f;
};

// The magazine's axis at its base off the palm's normal (Measure::axisPalm), the glove put on the gun by toGun.
inline float AxisOffPalm(const float* toGun, const Plate& plate) {
    float n[3] = {meshdump::kPalm[0], meshdump::kPalm[1], meshdump::kPalm[2]};
    meshdump::Normalize(n);
    float onGun[3];
    for (int k = 0; k < 3; ++k)
        onGun[k] = toGun[k * 4] * n[0] + toGun[k * 4 + 1] * n[1] + toGun[k * 4 + 2] * n[2];
    meshdump::Normalize(onGun);
    return std::acos(std::clamp(Dot(onGun, plate.Y), -1.0f, 1.0f)) / kDegree;
}

// (withThumb false: the thumb not counted for the lowest, as while it's still open at rest.)
inline void Measures(const std::vector<GloveVertex>& glove, const GloveSets& sets, const float* toGun, const float (*bones)[12], const Plate& plate, Measure& m, bool withThumb = true) {
    auto onGun = [&](int f, int j, float* out) {
        float p[3];
        JointOf(bones, sets.joints, f, j, p);
        Apply(toGun, p, out);
    };
    float tip[3], before[3];
    onGun(0, 3, tip);
    onGun(0, 2, before);
    m.height[0] = (Dot(tip, plate.Y) - plate.level) * 1000.0f;
    m.thumbX = tip[0];
    float line[3] = {tip[0] - before[0], tip[1] - before[1], tip[2] - before[2]};
    meshdump::Normalize(line);
    m.thumbLine = std::acos(std::clamp(Dot(line, plate.Y), -1.0f, 1.0f)) / kDegree;
    float front[3];
    std::memcpy(front, plate.corner, sizeof(front));
    m.thumbBehind = (Dot(front, plate.Z) - Dot(tip, plate.Z)) * 1000.0f;
    for (int f = 1; f < 5; ++f) {
        float a[3], c[3];
        onGun(f, 2, a);
        onGun(f, 3, c);
        const float pad[3] = {(a[0] + c[0]) / 2, (a[1] + c[1]) / 2, (a[2] + c[2]) / 2};
        m.height[f] = (Dot(pad, plate.Y) - plate.level) * 1000.0f;
    }
    {
        float a[3], c[3];
        onGun(1, 0, a);
        onGun(1, 1, c);
        m.indexX = (a[0] + c[0]) / 2;
    }
    // (The fist's bottom: the heel of the palm and the fingers, not the cuff, which hangs below with the wrist.)
    float lowest = 1e9f;
    for (int set = 0; set < 6; ++set) {
        if (set == 1 && !withThumb)
            continue;
        for (int i : set == 0 ? sets.palmOnly : sets.part[set]) {
            float q[3], g[3];
            PosePoint(glove, bones, i, q);
            Apply(toGun, q, g);
            lowest = std::min(lowest, Dot(g, plate.Y));
        }
    }
    m.below = (plate.level - lowest) * 1000.0f;
    float pad[3], padGun[3];
    ThumbPad(bones, pad);
    for (int k = 0; k < 3; ++k)
        padGun[k] = toGun[k * 4] * pad[0] + toGun[k * 4 + 1] * pad[1] + toGun[k * 4 + 2] * pad[2];
    m.padX = padGun[0];
    m.axisPalm = AxisOffPalm(toGun, plate);
}

}  // namespace magbase
