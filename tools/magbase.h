// The magazine standing on the palm by its floor plate (the owner, 2026-12-09, his words at 19:50: "the bottom of the magazine is on his
// palm ... resting on the palm of his hand ... he's using the palm of his hand as like a stabilizer"): what tools/magfit.cpp's base mode fits the hand on
// and tools/magbasetest.cpp checks the tables on, the same code for both. The magazine's other draws (an AK's ribs, the Mk11's sleeve, the Saiga's
// shells) added to its mesh; points over its faces; its floor plate; the glove's parts and the measures of a grip on it (where the plate stands on the
// palm, the magazine's axis off the palm's normal, the way the forearm comes from, each part's height above the plate); and how far a finger is into
// another (FingersInto, at the end). Header only.

#pragma once

#include <algorithm>
#include <array>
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

// ---- The grip's measures (the owner's grip, 2026-12-09 19:50: the floor plate on the palm's middle, the magazine square out of the palm) ----

// The hand's middle in the left glove's bind space (handmag.cpp's kHandInGlove): where on the palm the floor plate stands.
constexpr float kHandMiddle[3] = {0.5363f, 1.0976f, 0.2092f};

// The hand's axes in the left glove's bind space, square to each other (meshdump's are to three decimals): F along the hand (the wrist to the fingers),
// N the way the palm faces, A = F x N across it (towards the little finger).
inline void HandAxes(float* F, float* A, float* N) {
    std::memcpy(F, meshdump::kAlong, 3 * sizeof(float));
    meshdump::Normalize(F);
    std::memcpy(N, meshdump::kPalm, 3 * sizeof(float));
    const float d = Dot(N, F);
    for (int k = 0; k < 3; ++k)
        N[k] -= d * F[k];
    meshdump::Normalize(N);
    meshdump::Cross(F, N, A);
}

// What tools/magbasetest.cpp holds every table to, and tools/magfit.cpp's base fit five times as dear past it:
//   kPlateOffMost   the floor plate's middle no further from the hand's middle in the palm's plane (mm): on the palm's middle
//   kPlateUp        the plate's middle out from the hand's middle along the palm's normal (mm), least and most: the glove's palm skin there is 25.3
//                   to 25.8 mm out (the glove's dump, over its palm's faces within 5 mm of the hand's middle: its vertices are sparse there, 3 within
//                   15 mm); standing on it, never through (from 3 mm under that), its middle up to 12 mm over it where the plate is curved or
//                   wider than the palm's hollow (the AK family's, the Saiga's and the AS Val's middles stand 32 to 34 mm out with the palm on their
//                   edges; whether it touches is tools/magbasetest.cpp's b1, on the meshes)
//   kAxisOffMost    the magazine's axis at its base no further off the palm's normal (degrees): it leaves the hand square to the palm (the old fist,
//                   the magazine through it along the knuckles in the palm's plane, 77 to 98)
//   kForearmBack    the forearm (the hand's length backwards, on the gun with the magazine seated) at least this far back along the gun's z (-z: the
//                   player's side; the old fist's M4A1 forearm -0.05, from the gun's left; its AKS-74u's +0.39, from the muzzle's side)
//   kHeightMost     each finger's last part and the thumb's tip no higher above the plate than this (mm): round the magazine's lower part
//   kPartsIn        no part of the hand (the palm, each finger's three parts as the fit measures them) further into the magazine than this (mm)
//   kWholeIn        each finger whole, the vertices at its joints that the bend pinches inwards too, no further in than this (mm)
//   kTouching       each finger's last part and the thumb's within this of the magazine (mm): closed round it
constexpr float kPlateOffMost = 15.0f, kPlateUp[2] = {22.0f, 38.0f}, kAxisOffMost = 30.0f, kForearmBack = 0.30f, kHeightMost = 75.0f;
constexpr float kPartsIn = 3.0f, kWholeIn = 6.0f, kTouching = 3.5f;

// Where the floor plate stands in the hand (the left glove; a right hold measured as the left's mirror image is the same numbers):
//   up, along, across  its middle from the hand's middle along the palm's normal, the hand's length and across it (mm); off: in the palm's plane
//   axisOff            the magazine's axis at its base (the plate's Y) off the palm's normal (degrees: 0 square to the palm)
//   forearm            the forearm's way on the gun, the magazine seated (the hand's length backwards, turned onto the frame)
// hold: the gun's frame (the magazine seated) to the left glove's bind space; centre and axis on the frame.
struct Stand {
    float up = 0.0f, along = 0.0f, across = 0.0f, off = 0.0f, axisOff = 0.0f;
    float forearm[3] = {};
};

inline void StandOf(const float* hold, const float* centre, const float* axis, Stand& s) {
    float F[3], A[3], N[3];
    HandAxes(F, A, N);
    float c[3], ax[3];
    Apply(hold, centre, c);
    for (int k = 0; k < 3; ++k)
        ax[k] = hold[k * 4] * axis[0] + hold[k * 4 + 1] * axis[1] + hold[k * 4 + 2] * axis[2];
    meshdump::Normalize(ax);
    const float d[3] = {c[0] - kHandMiddle[0], c[1] - kHandMiddle[1], c[2] - kHandMiddle[2]};
    s.up = Dot(d, N) * 1000.0f, s.along = Dot(d, F) * 1000.0f, s.across = Dot(d, A) * 1000.0f;
    s.off = std::hypot(s.along, s.across);
    s.axisOff = std::acos(std::clamp(Dot(ax, N), -1.0f, 1.0f)) / kDegree;
    // (The hold's inverse turn is its transpose: the bind's -F onto the frame.)
    for (int k = 0; k < 3; ++k)
        s.forearm[k] = -(hold[k] * F[0] + hold[4 + k] * F[1] + hold[8 + k] * F[2]);
}

// Each part's height above the plate (mm): the thumb's tip, each finger's last part's middle; the glove put on the gun by toGun.
inline void Heights(const GloveSets& sets, const float* toGun, const float (*bones)[12], const Plate& plate, float* height) {
    for (int f = 0; f < 5; ++f) {
        float a[3], c[3], pa[3], pc[3];
        JointOf(bones, sets.joints, f, f == 0 ? 3 : 2, a);
        JointOf(bones, sets.joints, f, 3, c);
        Apply(toGun, a, pa);
        Apply(toGun, c, pc);
        const float mid[3] = {(pa[0] + pc[0]) / 2, (pa[1] + pc[1]) / 2, (pa[2] + pc[2]) / 2};
        height[f] = (Dot(f == 0 ? pc : mid, plate.Y) - plate.level) * 1000.0f;
    }
}

// ---- One finger into another (the owner, 2026-12-09 night, on the M4A1's base grip: "the middle row is good but the orange finger is clipping
// through the red thumb": the index through the thumb) ----
// Each finger's skin as the glove is made: the triangles whose three corners are on that finger (each corner by its bone with the most weight), the
// corners welded by place (the dump has a vertex for each side of a texture seam). Welded, each finger's skin is a tube closed at its tip and open at
// the palm in one loop (the left's thumb 182 triangles and a loop of 14 corners, the index 330 and 22, the middle 280 and 24, the ring 276 and 30, the
// little finger 294 and 24); closed there by a fan from the loop's middle, a solid. A point of another finger's skin is in it where the line along x
// through it crosses the solid's faces, each counted by the way it faces, to other than nought ahead and as much behind; where those two disagree (the
// line through an edge or a corner, counted twice or not at all), where the faces' winding number about it (their solid angle over 4 pi) is more than
// a half. How deep: its distance to the nearest face.
// The thumb is clear of the four fingers in the glove as made, and so is each finger of those not beside it; but the fingers side by side are made
// pressed into each other: in the left glove the index's skin 10.6 mm into the middle finger's (the middle's 10.0 into the index's), the middle's 3.6
// into the ring's (3.9 back), the ring's 8.5 into the little finger's (8.2 back); in the right glove 9.6 (9.1), 3.4 (3.6), 6.7 (6.4). So a finger
// counts as into another by how much deeper it goes than the glove as made has it there (FingerSkins::made): every pair with the thumb, and the
// fingers not side by side, all of it; the fingers side by side, beyond their own. (Each point beyond its own depth as made was tried first: as the
// fingers curl the skin they press with slides along, and the glove's own relaxed hand (handpose::Pose, curl 0) read 3.1 mm, its fist 7.4, the ring
// finger's last part on the little finger's side. Beyond the pair's own, handpose::Pose open to half closed reads 0.0 to 0.8, the ring and the little
// finger; three quarters closed its thumb 3.0 mm into the middle finger, its fist 4.2 and 2.1 into the index: the left glove; the right's 0.9 and 1.4.)
// Measured where the glove is posed: a glove's place on the gun or in the hand turns and moves it whole, which changes no depth. The left glove's
// own skin posed by the table, the right glove's own skin by handpose::LeftToRight of it, as hands.cpp draws them. tools/magbasetest.cpp's b8
// holds every base table to kIntoMost; tools/magfit.cpp's base mode fits no finger into another.

constexpr float kIntoMost = 1.0f;  // mm: how far a finger may go into another beyond the glove as made (magbasetest b8)

// The right glove's vertices and triangles from the same dump (the gloves' draw's bones 23 to 44; LoadGlove keeps the left's, 0 to 22): each vertex's
// finger by handpose::kRightFinger, its bones as the draw numbers them (posed with a palette from bone 23: handpose::LeftToRight's).
inline bool LoadRightGlove(const std::string& dir, std::vector<GloveVertex>& verts, std::vector<int>& tris) {
    const auto vb = meshdump::ReadAll(dir + "\\mesh_13755_15051_vb0.bin"), ib = meshdump::ReadAll(dir + "\\mesh_13755_15051_ib.bin");
    if (vb.size() < static_cast<size_t>(meshdump::kGloveOffset) || ib.size() < (meshdump::kGloveFirst + meshdump::kGloveCount) * 2u)
        return false;
    std::vector<int> index(65536, -1);
    for (int j = meshdump::kGloveFirst; j + 2 < meshdump::kGloveFirst + meshdump::kGloveCount; j += 3) {
        int corner[3];
        bool right = true;
        for (int c = 0; c < 3; ++c) {
            uint16_t v;
            std::memcpy(&v, &ib[2 * (j + c)], 2);
            const size_t at = static_cast<size_t>(meshdump::kGloveOffset) + static_cast<size_t>(v) * meshdump::kStride;
            if (at + meshdump::kStride > vb.size())
                return false;
            const uint8_t* o = &vb[at];
            if (index[v] < 0) {
                GloveVertex x{};
                uint16_t h[3];
                std::memcpy(h, o, 6);
                int best = 0;
                for (int k = 0; k < 3; ++k)
                    x.pos[k] = meshdump::Half(h[k]);
                for (int s = 0; s < 4; ++s) {
                    x.bone[s] = o[8 + s], x.weight[s] = o[12 + s] / 255.0f;
                    if (x.weight[s] > x.weight[best])
                        best = s;
                }
                const int b = x.bone[best] - handpose::kRightFirst;
                x.finger = b >= 0 && b < handpose::kRightBones ? handpose::kRightFinger[b] : -2;
                index[v] = static_cast<int>(verts.size());
                verts.push_back(x);
            }
            const GloveVertex& x = verts[index[v]];
            for (int s = 0; s < 4; ++s)
                if (x.weight[s] > 0 && (x.bone[s] < handpose::kRightFirst || x.bone[s] >= handpose::kRightFirst + handpose::kRightBones))
                    right = false;
            corner[c] = index[v];
        }
        if (right)
            tris.insert(tris.end(), corner, corner + 3);
    }
    return !tris.empty();
}

// A glove's vertices posed, xyz each: palette[b - first] bone b's move (the left: a table, first 0; the right: handpose::LeftToRight's, first
// handpose::kRightFirst); a vertex on no bone of the palette where it is made.
inline void PoseVertices(const std::vector<GloveVertex>& glove, const float (*palette)[12], int first, int count, std::vector<float>& out) {
    out.assign(glove.size() * 3, 0.0f);
    for (size_t i = 0; i < glove.size(); ++i) {
        const GloveVertex& v = glove[i];
        float sum[3] = {}, w = 0.0f;
        for (int s = 0; s < 4; ++s) {
            if (v.weight[s] <= 0 || v.bone[s] < first || v.bone[s] >= first + count)
                continue;
            float p[3];
            Apply(palette[v.bone[s] - first], v.pos, p);
            for (int k = 0; k < 3; ++k)
                sum[k] += v.weight[s] * p[k];
            w += v.weight[s];
        }
        if (w <= 0.0f)
            std::memcpy(sum, v.pos, sizeof(sum));
        std::memcpy(&out[i * 3], sum, sizeof(sum));
    }
}

struct SkinSample {
    int a, b, c;  // welded corners
    float u, v;   // the point a + u (b - a) + v (c - a)
};

// Each finger's skin, its opening at the palm, the points over it, and how deep each finger is in each other one as made.
struct FingerSkins {
    std::vector<int> tube[5];                   // its triangles (welded corners, 3 a triangle, wound as the glove winds them)
    std::vector<std::vector<int>> openings[5];  // its loops open at the palm, corner after corner the way its faces go round them
    std::vector<SkinSample> samples[5];         // points over its skin: its corners, then over its faces
    std::vector<int8_t> part;                   // each glove vertex's part of its finger (0 the palm's bone, 1 the first part .. 3 the last), by its bone with the most weight
    float made[5][5] = {};                      // [g][f]: the deepest any point of g's skin is in f as made (m)
    bool ok = false;
};

// One finger's solid as posed: its skin's triangles then the fan closing its opening (xyz, 9 floats a triangle), each triangle's part of the finger
// (the fan's -1: the palm end), its box, and its triangles binned over (y, z) for the ray along +x.
struct PosedSolid {
    std::vector<float> tri;
    std::vector<float> box;  // each triangle's box: least x y z, most x y z
    std::vector<int8_t> triPart;
    float lo[3] = {}, hi[3] = {};
    float cell = 0.003f;
    int ny = 0, nz = 0;
    std::vector<std::vector<int>> bins;
};

inline void PoseSolid(const FingerSkins& s, int f, const std::vector<float>& posed, PosedSolid& out) {
    out.tri.clear(), out.triPart.clear();
    const std::vector<int>& tube = s.tube[f];
    out.tri.reserve(tube.size() * 3 + 64 * 9);
    for (size_t k = 0; k < tube.size(); ++k) {
        out.tri.insert(out.tri.end(), &posed[tube[k] * 3], &posed[tube[k] * 3] + 3);
        if (k % 3 == 0)
            out.triPart.push_back(s.part[tube[k]]);
    }
    for (const std::vector<int>& loop : s.openings[f]) {
        float mid[3] = {};
        for (int i : loop)
            for (int k = 0; k < 3; ++k)
                mid[k] += posed[i * 3 + k] / static_cast<float>(loop.size());
        // (Each fan triangle runs its loop's edge the other way from the skin's face on it: the solid's faces all wound alike.)
        for (size_t k = 0; k < loop.size(); ++k) {
            const int a = loop[k], b = loop[(k + 1) % loop.size()];
            out.tri.insert(out.tri.end(), &posed[b * 3], &posed[b * 3] + 3);
            out.tri.insert(out.tri.end(), &posed[a * 3], &posed[a * 3] + 3);
            out.tri.insert(out.tri.end(), mid, mid + 3);
            out.triPart.push_back(-1);
        }
    }
    // (Written out: as std::min and std::max of each axis in one statement over the strided floats, this build's optimizer left the box's x and y
    // wrong, its least x the solid's first corner's; every point then fell outside it.)
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (size_t i = 0; i + 2 < out.tri.size(); i += 3) {
        const float x = out.tri[i], y = out.tri[i + 1], z = out.tri[i + 2];
        if (x < lo[0])
            lo[0] = x;
        if (x > hi[0])
            hi[0] = x;
        if (y < lo[1])
            lo[1] = y;
        if (y > hi[1])
            hi[1] = y;
        if (z < lo[2])
            lo[2] = z;
        if (z > hi[2])
            hi[2] = z;
    }
    std::memcpy(out.lo, lo, sizeof(lo));
    std::memcpy(out.hi, hi, sizeof(hi));
    out.ny = std::max(1, static_cast<int>(std::ceil((out.hi[1] - out.lo[1]) / out.cell)));
    out.nz = std::max(1, static_cast<int>(std::ceil((out.hi[2] - out.lo[2]) / out.cell)));
    out.bins.assign(static_cast<size_t>(out.ny) * out.nz, {});
    const int n = static_cast<int>(out.tri.size() / 9);
    out.box.resize(static_cast<size_t>(n) * 6);
    for (int t = 0; t < n; ++t) {
        const float* p = &out.tri[static_cast<size_t>(t) * 9];
        float* box = &out.box[static_cast<size_t>(t) * 6];
        for (int k = 0; k < 3; ++k) {
            box[k] = box[k + 3] = p[k];
            for (int c = 1; c < 3; ++c) {
                if (p[c * 3 + k] < box[k])
                    box[k] = p[c * 3 + k];
                if (p[c * 3 + k] > box[k + 3])
                    box[k + 3] = p[c * 3 + k];
            }
        }
        const float y0 = box[1], y1 = box[4], z0 = box[2], z1 = box[5];
        const int a0 = std::clamp(static_cast<int>((y0 - out.lo[1]) / out.cell), 0, out.ny - 1), a1 = std::clamp(static_cast<int>((y1 - out.lo[1]) / out.cell), 0, out.ny - 1);
        const int b0 = std::clamp(static_cast<int>((z0 - out.lo[2]) / out.cell), 0, out.nz - 1), b1 = std::clamp(static_cast<int>((z1 - out.lo[2]) / out.cell), 0, out.nz - 1);
        for (int a = a0; a <= a1; ++a)
            for (int b = b0; b <= b1; ++b)
                out.bins[static_cast<size_t>(a) * out.nz + b].push_back(t);
    }
}

// The distance from p to a triangle (its nearest point, Ericson's).
inline float TriangleDistance(const float* p, const float* a, const float* b, const float* c) {
    const float ab[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, ac[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]}, ap[3] = {p[0] - a[0], p[1] - a[1], p[2] - a[2]};
    const float bp[3] = {p[0] - b[0], p[1] - b[1], p[2] - b[2]}, cp[3] = {p[0] - c[0], p[1] - c[1], p[2] - c[2]};
    const float d1 = Dot(ab, ap), d2 = Dot(ac, ap), d3 = Dot(ab, bp), d4 = Dot(ac, bp), d5 = Dot(ab, cp), d6 = Dot(ac, cp);
    const float vc = d1 * d4 - d3 * d2, vb = d5 * d2 - d1 * d6, va = d3 * d6 - d5 * d4;
    float q[3];
    if (d1 <= 0 && d2 <= 0) {
        std::memcpy(q, a, sizeof(q));
    } else if (d3 >= 0 && d4 <= d3) {
        std::memcpy(q, b, sizeof(q));
    } else if (vc <= 0 && d1 >= 0 && d3 <= 0) {
        const float v = d1 / (d1 - d3);
        for (int k = 0; k < 3; ++k)
            q[k] = a[k] + v * ab[k];
    } else if (d6 >= 0 && d5 <= d6) {
        std::memcpy(q, c, sizeof(q));
    } else if (vb <= 0 && d2 >= 0 && d6 <= 0) {
        const float w = d2 / (d2 - d6);
        for (int k = 0; k < 3; ++k)
            q[k] = a[k] + w * ac[k];
    } else if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) {
        const float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        for (int k = 0; k < 3; ++k)
            q[k] = b[k] + w * (c[k] - b[k]);
    } else {
        const float den = 1.0f / (va + vb + vc), v = vb * den, w = vc * den;
        for (int k = 0; k < 3; ++k)
            q[k] = a[k] + ab[k] * v + ac[k] * w;
    }
    const float d[3] = {p[0] - q[0], p[1] - q[1], p[2] - q[2]};
    return std::sqrt(Dot(d, d));
}

// The faces' winding number about p (their solid angle over 4 pi): about 1 inside the solid, about 0 outside.
inline double Winding(const PosedSolid& s, const float* p) {
    const int n = static_cast<int>(s.tri.size() / 9);
    double solid = 0.0;
    for (int t = 0; t < n; ++t) {
        const float* q = &s.tri[static_cast<size_t>(t) * 9];
        const float A[3] = {q[0] - p[0], q[1] - p[1], q[2] - p[2]}, B[3] = {q[3] - p[0], q[4] - p[1], q[5] - p[2]}, C[3] = {q[6] - p[0], q[7] - p[1], q[8] - p[2]};
        const float la = std::sqrt(Dot(A, A)), lb = std::sqrt(Dot(B, B)), lc = std::sqrt(Dot(C, C));
        float bc[3];
        meshdump::Cross(B, C, bc);
        const float num = Dot(A, bc), den = la * lb * lc + Dot(A, B) * lc + Dot(B, C) * la + Dot(C, A) * lb;
        solid += 2.0 * std::atan2(static_cast<double>(num), static_cast<double>(den));
    }
    return std::fabs(solid) / (4.0 * 3.14159265358979);
}

// How deep p is in the solid (m; 0 outside), and the part of the finger its nearest face is on (-1 the palm end). Inside: the line along x through it
// crosses the solid's faces, each counted by the way it faces, to other than nought ahead and as much the other way behind; where the two don't
// agree (the line through an edge or a corner, counted twice or not at all: the glove's places as made are half floats, a millimetre apart, and
// many lie on one line), the faces' winding number decides. above: a depth that doesn't matter (the caller wants only what's deeper): a point
// the faces in its cell and the eight round it come within that of is given as that near, unmeasured further.
inline float DepthIn(const PosedSolid& s, const float* p, float above, int* part) {
    if (p[0] < s.lo[0] || p[0] > s.hi[0] || p[1] < s.lo[1] || p[1] > s.hi[1] || p[2] < s.lo[2] || p[2] > s.hi[2])
        return 0.0f;
    const int a = std::clamp(static_cast<int>((p[1] - s.lo[1]) / s.cell), 0, s.ny - 1), b = std::clamp(static_cast<int>((p[2] - s.lo[2]) / s.cell), 0, s.nz - 1);
    int ahead = 0, behind = 0;
    for (int t : s.bins[static_cast<size_t>(a) * s.nz + b]) {
        const float* q = &s.tri[static_cast<size_t>(t) * 9];
        const float y0 = q[1], z0 = q[2], y1 = q[4], z1 = q[5], y2 = q[7], z2 = q[8];
        const float den = (y1 - y0) * (z2 - z0) - (y2 - y0) * (z1 - z0);
        if (den == 0.0f)
            continue;
        const float u = ((p[1] - y0) * (z2 - z0) - (y2 - y0) * (p[2] - z0)) / den, v = ((y1 - y0) * (p[2] - z0) - (p[1] - y0) * (z1 - z0)) / den;
        if (u < 0.0f || v < 0.0f || u + v > 1.0f)
            continue;
        (q[0] + u * (q[3] - q[0]) + v * (q[6] - q[0]) > p[0] ? ahead : behind) += den > 0.0f ? 1 : -1;
    }
    if (ahead + behind == 0 ? ahead == 0 : Winding(s, p) <= 0.5)
        return 0.0f;
    // The nearest face: first those in its cell and the eight round it, then any whose box comes nearer.
    float nearest = 1e9f;
    int at = -1;
    for (int da = -1; da <= 1; ++da)
        for (int db = -1; db <= 1; ++db) {
            const int ca = a + da, cb = b + db;
            if (ca < 0 || cb < 0 || ca >= s.ny || cb >= s.nz)
                continue;
            for (int t : s.bins[static_cast<size_t>(ca) * s.nz + cb]) {
                const float* q = &s.tri[static_cast<size_t>(t) * 9];
                const float d = TriangleDistance(p, q, q + 3, q + 6);
                if (d < nearest)
                    nearest = d, at = t;
            }
        }
    if (above > 0.0f && nearest <= above) {
        if (part)
            *part = -2;
        return nearest;
    }
    const int n = static_cast<int>(s.tri.size() / 9);
    for (int t = 0; t < n; ++t) {
        const float* box = &s.box[static_cast<size_t>(t) * 6];
        const float dx = std::max({box[0] - p[0], 0.0f, p[0] - box[3]}), dy = std::max({box[1] - p[1], 0.0f, p[1] - box[4]}), dz = std::max({box[2] - p[2], 0.0f, p[2] - box[5]});
        if (dx * dx + dy * dy + dz * dz >= nearest * nearest)
            continue;
        const float* q = &s.tri[static_cast<size_t>(t) * 9];
        const float d = TriangleDistance(p, q, q + 3, q + 6);
        if (d < nearest)
            nearest = d, at = t;
    }
    if (part)
        *part = at >= 0 ? s.triPart[at] : -1;
    return nearest;
}

inline void SamplePoint(const SkinSample& s, const std::vector<float>& posed, float* out) {
    for (int k = 0; k < 3; ++k) {
        const float a = posed[s.a * 3 + k];
        out[k] = a + s.u * (posed[s.b * 3 + k] - a) + s.v * (posed[s.c * 3 + k] - a);
    }
}

// The skins of a glove (the left's from LoadGlove, right false; the right's from LoadRightGlove), their openings, the points over them (its corners
// and over its faces about every spacing m), and how deep each finger is in each other one as made. False: a finger's skin isn't one tube open at
// the palm in closed loops.
inline bool BuildSkins(const std::vector<GloveVertex>& glove, const std::vector<int>& tris, bool right, FingerSkins& s, float spacing = 0.0015f) {
    s = FingerSkins{};
    std::vector<int> weld(glove.size());
    {
        std::vector<std::pair<std::array<float, 3>, int>> places;
        places.reserve(glove.size());
        for (size_t i = 0; i < glove.size(); ++i)
            places.push_back({{glove[i].pos[0], glove[i].pos[1], glove[i].pos[2]}, static_cast<int>(i)});
        std::sort(places.begin(), places.end());
        for (size_t i = 0; i < places.size(); ++i)
            weld[places[i].second] = i > 0 && places[i].first == places[i - 1].first ? weld[places[i - 1].second] : places[i].second;
    }
    s.part.assign(glove.size(), 0);
    for (size_t i = 0; i < glove.size(); ++i) {
        int best = 0;
        for (int k = 1; k < 4; ++k)
            if (glove[i].weight[k] > glove[i].weight[best])
                best = k;
        const int bone = glove[i].bone[best];
        if (!right)
            s.part[i] = bone >= 0 && bone < handpose::kBones ? kDepth[bone] : 0;
        else
            s.part[i] = bone >= handpose::kRightFirst && bone < handpose::kRightFirst + handpose::kRightBones ? handpose::kRightDepth[bone - handpose::kRightFirst] : 0;
    }
    for (int f = 0; f < 5; ++f) {
        std::vector<std::pair<int, int>> edges;
        for (size_t t = 0; t + 2 < tris.size(); t += 3) {
            if (glove[tris[t]].finger != f || glove[tris[t + 1]].finger != f || glove[tris[t + 2]].finger != f)
                continue;
            const int a = weld[tris[t]], b = weld[tris[t + 1]], c = weld[tris[t + 2]];
            if (a == b || b == c || a == c)
                continue;
            s.tube[f].insert(s.tube[f].end(), {a, b, c});
            edges.push_back({a, b}), edges.push_back({b, c}), edges.push_back({c, a});
        }
        if (s.tube[f].empty())
            return false;
        // Its openings: the edges its faces run one way only, chained.
        std::sort(edges.begin(), edges.end());
        std::vector<std::pair<int, int>> open;
        for (const auto& e : edges)
            if (!std::binary_search(edges.begin(), edges.end(), std::make_pair(e.second, e.first)))
                open.push_back(e);
        std::vector<char> used(open.size(), 0);
        for (size_t start = 0; start < open.size(); ++start) {
            if (used[start])
                continue;
            std::vector<int> loop{open[start].first};
            used[start] = 1;
            int at = open[start].second;
            bool closed = false;
            for (size_t guard = 0; guard <= open.size(); ++guard) {
                if (at == loop.front()) {
                    closed = true;
                    break;
                }
                loop.push_back(at);
                size_t next = open.size();
                for (size_t k = 0; k < open.size(); ++k)
                    if (!used[k] && open[k].first == at) {
                        next = k;
                        break;
                    }
                if (next == open.size())
                    break;
                used[next] = 1;
                at = open[next].second;
            }
            if (!closed)
                return false;
            s.openings[f].push_back(loop);
        }
        // The points: its corners, then over its faces.
        std::vector<int> corners(s.tube[f]);
        std::sort(corners.begin(), corners.end());
        corners.erase(std::unique(corners.begin(), corners.end()), corners.end());
        for (int i : corners)
            s.samples[f].push_back({i, i, i, 0.0f, 0.0f});
        for (size_t t = 0; t + 2 < s.tube[f].size(); t += 3) {
            const int a = s.tube[f][t], b = s.tube[f][t + 1], c = s.tube[f][t + 2];
            float span = 0.0f;
            for (int k = 0; k < 3; ++k)
                span = std::max({span, std::fabs(glove[b].pos[k] - glove[a].pos[k]), std::fabs(glove[c].pos[k] - glove[a].pos[k]), std::fabs(glove[c].pos[k] - glove[b].pos[k])});
            const int steps = std::clamp(static_cast<int>(std::ceil(span / spacing)), 1, 12);
            for (int i = 0; i <= steps; ++i)
                for (int j = 0; i + j <= steps; ++j)
                    if (!((i == 0 && j == 0) || (i == steps && j == 0) || (i == 0 && j == steps)))  // (its corners: above)
                        s.samples[f].push_back({a, b, c, static_cast<float>(i) / steps, static_cast<float>(j) / steps});
        }
    }
    // As made: how deep each finger's points are in each other finger.
    std::vector<float> made(glove.size() * 3);
    for (size_t i = 0; i < glove.size(); ++i)
        std::memcpy(&made[i * 3], glove[i].pos, 3 * sizeof(float));
    PosedSolid solid[5];
    for (int f = 0; f < 5; ++f)
        PoseSolid(s, f, made, solid[f]);
    for (int g = 0; g < 5; ++g)
        for (int f = 0; f < 5; ++f) {
            if (f == g)
                continue;
            for (const SkinSample& k : s.samples[g]) {
                float p[3];
                SamplePoint(k, made, p);
                s.made[g][f] = std::max(s.made[g][f], DepthIn(solid[f], p, 0.0f, nullptr));
            }
        }
    s.ok = true;
    return true;
}

// How far each finger is into each other one, the glove posed (PoseVertices'): mm[g][f] how much deeper g's skin is in f than the glove as made has
// it (FingerSkins::made; 0 for none), raw[g][f] its deepest in f, gPart and fPart the parts of g and of f there (0 the palm's bone .. 3 the last
// part; -1 f's palm end; -2 not found, quick). pairs: those measured ([g][f]; null every one), the rest 0. quick: only what's deeper than as made
// worked out exactly (raw then no more than what's past as made: tools/magfit.cpp's search; the checks measure it whole).
struct Into {
    float mm[5][5] = {}, raw[5][5] = {};
    int gPart[5][5] = {}, fPart[5][5] = {};
    // The more of either way between a and b.
    float Pair(int a, int b) const { return std::max(mm[a][b], mm[b][a]); }
    float Most() const {
        float m = 0.0f;
        for (int a = 0; a < 5; ++a)
            for (int b = 0; b < 5; ++b)
                if (a != b)
                    m = std::max(m, mm[a][b]);
        return m;
    }
};

inline void FingersInto(const FingerSkins& s, const std::vector<float>& posed, Into& out, const bool (*pairs)[5] = nullptr, bool quick = false) {
    out = Into{};
    PosedSolid solid[5];
    bool have[5] = {};
    for (int g = 0; g < 5; ++g)
        for (int f = 0; f < 5; ++f) {
            out.gPart[g][f] = out.fPart[g][f] = -2;
            if (f == g || (pairs && !pairs[g][f]))
                continue;
            if (!have[f])
                PoseSolid(s, f, posed, solid[f]), have[f] = true;
            float most = 0.0f;
            for (const SkinSample& k : s.samples[g]) {
                float p[3];
                SamplePoint(k, posed, p);
                int part = -2;
                const float d = DepthIn(solid[f], p, quick ? s.made[g][f] : 0.0f, &part);
                if (d > most) {
                    most = d;
                    out.gPart[g][f] = s.part[k.a];
                    out.fPart[g][f] = part;
                }
            }
            out.raw[g][f] = most * 1000.0f;
            out.mm[g][f] = std::max(most - s.made[g][f], 0.0f) * 1000.0f;
        }
}

// The glove's skin posed by a left glove's table as hands.cpp draws it: the left glove by the table (handpose::SkinTable's: a rigid table as it is),
// the right glove by its mirror image (handpose::LeftToRight).
inline void PoseByTable(const std::vector<GloveVertex>& glove, bool right, const float (*table)[12], std::vector<float>& out) {
    float skin[handpose::kBones][12];
    handpose::SkinTable(table, skin);
    if (!right) {
        PoseVertices(glove, skin, 0, handpose::kBones, out);
        return;
    }
    float flipped[handpose::kRightBones][12];
    handpose::LeftToRight(skin, flipped);
    PoseVertices(glove, flipped, handpose::kRightFirst, handpose::kRightBones, out);
}

inline const char* FingerName(int f) {
    static const char* const kNames[5] = {"thumb", "index", "middle", "ring", "little finger"};
    return f >= 0 && f < 5 ? kNames[f] : "?";
}
inline const char* PartName(int part) {
    static const char* const kParts[4] = {"knuckle", "first part", "middle part", "last part"};
    return part >= 0 && part < 4 ? kParts[part] : part == -1 ? "root" : "?";
}

}  // namespace magbase
