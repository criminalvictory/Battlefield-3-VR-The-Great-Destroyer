// The knife's grip on the game's own meshes, for tools/knifegrip.cpp (which fits kniferows.h's kGrip) and tools/knifehandtest.cpp's F rows (which
// measure it again): the right glove's vertices (the gloves' colour draw dumped in the game, build\mesh_13755_15051_*, bones 23-44), the knife's
// (gamesounds --mesh weapons/knife/knife_1p_mesh, build\knife\mesh_4380_0_*), the game's own idle hold on the knife (the second session's recording,
// build\survey\s2_knife_allrec14.bin: its 185 idle frames, the hand and the knife on the right palm, frame-paired) and how far each finger's skin is
// from the knife's surface. The machete likewise (docs/research/knife.md section 9): Dima's own right hand from the game's files (gamesounds --mesh
// characters/arms/arms1p_ru/arms1p_rus_mesh, build\gamemesh\arms1p_rus_mesh: his gloves' and his fingers' draws), the machete's mesh (build\machete)
// and the game's own hold on it in Comrades (build\survey\Machete_idle_slash.bin, 2026-12-09: his draws made into the Marines' gloves' row as skin.cpp's
// DrawDimaArms makes it). Header only; each tool includes it once. Nothing here runs in the game: the DLL draws the hold with kniferows.h's numbers.

#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "../src/dimaarms.h"
#include "../src/handpose.h"
#include "../src/knifehand.h"
#include "../src/kniferows.h"
#include "meshdump.h"

namespace knifegrip {

constexpr int kFingers = 5;  // 0 the thumb ... 4 the little finger
inline const char* const kFingerName[kFingers] = {"thumb", "index", "middle", "ring", "little"};

// ---- The game's idle hold (the recording) ----
// Each frame's first knife colour draw (4380 from 0) and gloves' colour draw (13755 from 15051), paired by the frame's number (never the millisecond).
struct Idle {
    int frames = 0;
    float rel[12] = {};                          // the knife's frame on the right palm, their mean
    float hand[knifehand::kBones][12] = {};      // each of the gloves' bones 23-44 on the right palm, their mean
};
inline void MeanRigid(const std::vector<std::vector<float>>& ms, float* out) {
    double sum[12] = {};
    for (const auto& m : ms)
        for (int k = 0; k < 12; ++k)
            sum[k] += m[k];
    double m[12];
    for (int k = 0; k < 12; ++k)
        m[k] = sum[k] / static_cast<double>(ms.size());
    double r0[3] = {m[0], m[1], m[2]}, r1[3] = {m[4], m[5], m[6]};
    const double l0 = std::sqrt(r0[0] * r0[0] + r0[1] * r0[1] + r0[2] * r0[2]);
    for (double& v : r0)
        v /= l0;
    const double d = r1[0] * r0[0] + r1[1] * r0[1] + r1[2] * r0[2];
    for (int i = 0; i < 3; ++i)
        r1[i] -= d * r0[i];
    const double l1 = std::sqrt(r1[0] * r1[0] + r1[1] * r1[1] + r1[2] * r1[2]);
    for (double& v : r1)
        v /= l1;
    const double r2[3] = {r0[1] * r1[2] - r0[2] * r1[1], r0[2] * r1[0] - r0[0] * r1[2], r0[0] * r1[1] - r0[1] * r1[0]};
    const double o[12] = {r0[0], r0[1], r0[2], m[3], r1[0], r1[1], r1[2], m[7], r2[0], r2[1], r2[2], m[11]};
    for (int k = 0; k < 12; ++k)
        out[k] = static_cast<float>(o[k]);
}
// The idle frames: before the recording's first slash (its press less 100 ms). A finger bone's table entry is rigid only if its bone is (the game's
// fingers are): the mean of rigid entries made rigid again.
inline bool LoadIdle(const char* path, Idle& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") || !f)
        return false;
    struct Knife {
        uint32_t frame;
        int ms;
        float m[12];
    };
    std::vector<Knife> knives;
    std::vector<std::pair<uint32_t, std::vector<float>>> gloves;
    std::vector<uint8_t> body;
    int32_t head[8];
    uint32_t lastKnife = 0xffffffffu, lastGloves = 0xffffffffu;
    while (std::fread(head, sizeof(head), 1, f) == 1) {
        const int32_t kind = head[0], pass = head[3], ms = head[6], bones = head[7];
        const uint32_t frame = static_cast<uint32_t>(head[1]);
        if (bones < 0 || bones > 256)
            break;
        body.resize(static_cast<size_t>(bones) * 48);
        if (bones && std::fread(body.data(), body.size(), 1, f) != 1)
            break;
        if (kind == 4380 && pass == 0 && bones >= 1 && frame != lastKnife) {
            Knife k;
            k.frame = frame, k.ms = ms;
            std::memcpy(k.m, body.data(), sizeof(k.m));
            knives.push_back(k);
            lastKnife = frame;
        } else if (kind == 13755 && pass == 15051 && bones >= 45 && frame != lastGloves) {
            std::vector<float> g(45 * 12);
            std::memcpy(g.data(), body.data(), g.size() * sizeof(float));
            gloves.emplace_back(frame, std::move(g));
            lastGloves = frame;
        }
    }
    std::fclose(f);
    std::vector<std::vector<float>> rels, hands[knifehand::kBones];
    size_t j = 0;
    for (const Knife& k : knives) {
        if (k.ms >= kniferows::kSlashPressMs - 100)
            continue;
        while (j < gloves.size() && gloves[j].first < k.frame)
            ++j;
        if (j >= gloves.size() || gloves[j].first != k.frame)
            continue;
        const float* g = gloves[j].second.data();
        float rel[12], table[knifehand::kBones][12];
        if (!knifehand::Rel(g + knifehand::kAnchor * 12, k.m, rel) || !knifehand::HandTable(g, table))
            continue;
        rels.emplace_back(rel, rel + 12);
        for (int b = 0; b < knifehand::kBones; ++b)
            hands[b].emplace_back(table[b], table[b] + 12);
    }
    if (rels.empty())
        return false;
    out.frames = static_cast<int>(rels.size());
    MeanRigid(rels, out.rel);
    for (int b = 0; b < knifehand::kBones; ++b)
        MeanRigid(hands[b], out.hand[b]);
    return true;
}

// ---- The right glove ----
struct Vertex {
    float pos[3];      // the gloves' bind space
    int bone[4];       // the gloves' bones (23-44 the right hand)
    float weight[4];
    int main;          // its bone with the most weight
    int finger;        // handpose::kRightFinger of it (-1 the palm and wrist)
    int depth;         // handpose::kRightDepth of it (0 a bone of the palm, 1-3 out to the tip)
};
// The right hand's triangles of the gloves' colour draw (every corner weighted to bones 23-44 alone).
inline bool LoadRightGlove(const std::string& dir, std::vector<Vertex>& verts, std::vector<int>& tris) {
    using namespace meshdump;
    auto vb = ReadAll(dir + "\\mesh_13755_15051_vb0.bin"), ib = ReadAll(dir + "\\mesh_13755_15051_ib.bin");
    if (vb.size() < kGloveOffset || ib.size() < (kGloveFirst + kGloveCount) * 2u)
        return false;
    std::vector<int> index(65536, -1);
    for (int j = kGloveFirst; j + 2 < kGloveFirst + kGloveCount; j += 3) {
        int corner[3];
        bool right = true;
        for (int c = 0; c < 3; ++c) {
            uint16_t v;
            std::memcpy(&v, &ib[2 * (j + c)], 2);
            if (kGloveOffset + (v + 1u) * kStride > vb.size()) {
                right = false;
                break;
            }
            const uint8_t* o = &vb[kGloveOffset + v * kStride];
            if (index[v] < 0) {
                Vertex x{};
                uint16_t h[3];
                std::memcpy(h, o, 6);
                for (int k = 0; k < 3; ++k)
                    x.pos[k] = Half(h[k]);
                int best = 0;
                for (int s = 0; s < 4; ++s) {
                    x.bone[s] = o[8 + s], x.weight[s] = o[12 + s] / 255.0f;
                    if (x.weight[s] > x.weight[best])
                        best = s;
                }
                x.main = x.bone[best];
                const int r = x.main - handpose::kRightFirst;
                x.finger = r >= 0 && r < handpose::kRightBones ? handpose::kRightFinger[r] : -2;
                x.depth = r >= 0 && r < handpose::kRightBones ? handpose::kRightDepth[r] : -1;
                index[v] = static_cast<int>(verts.size());
                verts.push_back(x);
            }
            const Vertex& x = verts[index[v]];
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
// A vertex posed by a hand's table on the palm (each of 23-44 as knifehand::HandTable has them): the gloves' bind space with the palm at its own.
inline void Posed(const Vertex& v, const float (*table)[12], float* out) {
    float sum[3] = {}, w = 0.0f;
    for (int s = 0; s < 4; ++s) {
        const int r = v.bone[s] - handpose::kRightFirst;
        if (v.weight[s] <= 0 || r < 0 || r >= handpose::kRightBones)
            continue;
        float p[3];
        knifehand::Transform(table[r], v.pos, p);
        for (int k = 0; k < 3; ++k)
            sum[k] += v.weight[s] * p[k];
        w += v.weight[s];
    }
    for (int k = 0; k < 3; ++k)
        out[k] = w > 0 ? sum[k] / w : v.pos[k];
}

// ---- The knife ----
struct Knife {
    std::vector<float> pos;  // its own space (bone 0's: the dump's bones are the identity), xyz each
    std::vector<int> tris;
    std::vector<float> normal;  // each triangle's, unit, outward (as drawn)
    float lo[3] = {}, hi[3] = {};
};
// The knife's colour section (or another blade's: kniferows.h's kMachete), in its own space; with yLo < yHi only its triangles whose middle lies within
// that span along the blade (y): its guard alone, say.
inline bool LoadKnife(const std::string& dir, Knife& k, const kniferows::Mesh& mesh = kniferows::kKnife, float yLo = 0.0f, float yHi = 0.0f) {
    meshdump::Mesh m;
    if (!meshdump::LoadDraw(dir, mesh.colourCount, 0, {}, m, -1, 0, mesh.colourStart))
        return false;
    k.pos = m.pos;
    k.tris.clear();
    for (size_t t = 0; t + 2 < m.tris.size(); t += 3) {
        const float y = (m.pos[m.tris[t] * 3 + 1] + m.pos[m.tris[t + 1] * 3 + 1] + m.pos[m.tris[t + 2] * 3 + 1]) / 3.0f;
        if (yLo < yHi && (y < yLo || y > yHi))
            continue;
        k.tris.insert(k.tris.end(), m.tris.begin() + static_cast<std::ptrdiff_t>(t), m.tris.begin() + static_cast<std::ptrdiff_t>(t) + 3);
    }
    k.normal.assign(k.tris.size(), 0.0f);
    for (int a = 0; a < 3; ++a)
        k.lo[a] = 1e9f, k.hi[a] = -1e9f;
    for (size_t t = 0; t + 2 < k.tris.size(); t += 3) {
        const float* a = &k.pos[k.tris[t] * 3];
        const float* b = &k.pos[k.tris[t + 1] * 3];
        const float* c = &k.pos[k.tris[t + 2] * 3];
        float e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, e2[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]}, n[3];
        meshdump::Cross(e1, e2, n);
        meshdump::Normalize(n);
        std::memcpy(&k.normal[t], n, sizeof(n));
        for (const float* p : {a, b, c})
            for (int q = 0; q < 3; ++q)
                k.lo[q] = std::min(k.lo[q], p[q]), k.hi[q] = std::max(k.hi[q], p[q]);
    }
    return !k.tris.empty();
}
// The point of triangle abc nearest p (Ericson's Real-Time Collision Detection 5.1.5).
inline void Nearest(const float* p, const float* a, const float* b, const float* c, float* out) {
    float ab[3], ac[3], ap[3];
    for (int i = 0; i < 3; ++i)
        ab[i] = b[i] - a[i], ac[i] = c[i] - a[i], ap[i] = p[i] - a[i];
    const float d1 = meshdump::Dot(ab, ap), d2 = meshdump::Dot(ac, ap);
    if (d1 <= 0 && d2 <= 0) {
        std::memcpy(out, a, 12);
        return;
    }
    float bp[3];
    for (int i = 0; i < 3; ++i)
        bp[i] = p[i] - b[i];
    const float d3 = meshdump::Dot(ab, bp), d4 = meshdump::Dot(ac, bp);
    if (d3 >= 0 && d4 <= d3) {
        std::memcpy(out, b, 12);
        return;
    }
    const float vc = d1 * d4 - d3 * d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) {
        const float v = d1 / (d1 - d3);
        for (int i = 0; i < 3; ++i)
            out[i] = a[i] + v * ab[i];
        return;
    }
    float cp[3];
    for (int i = 0; i < 3; ++i)
        cp[i] = p[i] - c[i];
    const float d5 = meshdump::Dot(ab, cp), d6 = meshdump::Dot(ac, cp);
    if (d6 >= 0 && d5 <= d6) {
        std::memcpy(out, c, 12);
        return;
    }
    const float vb = d5 * d2 - d1 * d6;
    if (vb <= 0 && d2 >= 0 && d6 <= 0) {
        const float w = d2 / (d2 - d6);
        for (int i = 0; i < 3; ++i)
            out[i] = a[i] + w * ac[i];
        return;
    }
    const float va = d3 * d6 - d5 * d4;
    if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) {
        const float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        for (int i = 0; i < 3; ++i)
            out[i] = b[i] + w * (c[i] - b[i]);
        return;
    }
    const float denom = 1.0f / (va + vb + vc), v = vb * denom, w = vc * denom;
    for (int i = 0; i < 3; ++i)
        out[i] = a[i] + ab[i] * v + ac[i] * w;
}
// How far p (the knife's own space) is from the knife's surface: metres, negative inside (by the nearest triangle's own face: its outward normal).
// Points farther than `beyond` from its box come back as that far (no triangle looked at).
inline float Signed(const Knife& k, const float* p, float beyond = 0.05f) {
    float out = 0.0f;
    for (int a = 0; a < 3; ++a)
        out = std::max(out, std::max(k.lo[a] - p[a], p[a] - k.hi[a]));
    if (out > beyond)
        return out;
    float best = 1e9f, sign = 1.0f;
    for (size_t t = 0; t + 2 < k.tris.size(); t += 3) {
        float c[3];
        Nearest(p, &k.pos[k.tris[t] * 3], &k.pos[k.tris[t + 1] * 3], &k.pos[k.tris[t + 2] * 3], c);
        const float d[3] = {p[0] - c[0], p[1] - c[1], p[2] - c[2]};
        const float dd = meshdump::Dot(d, d);
        if (dd < best - 1e-12f) {
            best = dd;
            const float s = meshdump::Dot(d, &k.normal[t]);
            sign = s < 0.0f ? -1.0f : 1.0f;
        }
    }
    return sign * std::sqrt(best);
}

// ---- A finger's segments against the knife ----
// The nearest each segment of each finger comes to the knife (m, negative: into it), its vertices posed by table (on the palm) and put on the knife by
// the hold rel (the knife's frame on the palm): segment [finger][depth - 1]; the palm's own (depth 0 of any finger, and the palm's bones) apart. FLT_MAX
// for a segment with no vertex.
struct Gaps {
    float seg[kFingers][3];
    float palm;
    int vertices[kFingers][3];
};
inline Gaps Measure(const std::vector<Vertex>& glove, const float (*table)[12], const float* rel, const Knife& k, int onlyFinger = -1) {
    Gaps g{};
    for (auto& f : g.seg)
        for (float& s : f)
            s = 1e9f;
    g.palm = 1e9f;
    float inverse[12];
    if (!knifehand::Invert(rel, inverse))
        return g;
    for (const Vertex& v : glove) {
        const bool fingerSeg = v.finger >= 0 && v.depth >= 1 && v.depth <= 3;
        if (onlyFinger >= 0 && (!fingerSeg || v.finger != onlyFinger))
            continue;
        float posed[3], onKnife[3];
        Posed(v, table, posed);
        knifehand::Transform(inverse, posed, onKnife);
        const float d = Signed(k, onKnife);
        if (fingerSeg) {
            float& s = g.seg[v.finger][v.depth - 1];
            s = std::min(s, d);
            ++g.vertices[v.finger][v.depth - 1];
        } else if (v.finger == -1 || v.depth == 0) {
            g.palm = std::min(g.palm, d);
        }
    }
    return g;
}

// A hand's table bent by kniferows.h's grip (each finger's three joints): through the right glove's own joints and axes (handpose::BendRightJoints), on a
// palette whose entries 23-44 are the table's.
inline void Bent(const float (*table)[12], const float bend[kFingers][3], float (*out)[12]) {
    float palette[handpose::kRightFirst + handpose::kRightBones][12] = {};
    for (int b = 0; b < handpose::kRightBones; ++b)
        std::memcpy(palette[handpose::kRightFirst + b], table[b], sizeof(palette[0]));
    for (int f = 0; f < kFingers; ++f)
        handpose::BendRightJoints(palette, f, bend[f]);
    for (int b = 0; b < handpose::kRightBones; ++b)
        std::memcpy(out[b], palette[handpose::kRightFirst + b], sizeof(palette[0]));
}

// ---- The machete (Dima's: Comrades, his kit's slot 7) ----
// The recording of 2026-12-09 08:08 (build\survey\Machete_idle_slash.bin: the reload recorder's records, as the knife's) has the machete's colour draw
// (3990 from 0, its bone 0 its frame) and Dima's own arms' draws (dimaarms.h), never the Marines' gloves: the game's right hand is read as skin.cpp's
// DrawDimaArms reads it for NoteKnifeGameHand, the Marines' gloves' row made from his bones (dimaarms::Note on each of his draws as it comes,
// RowPalette at his gloves' draw), taken only when every bone of the row is this frame's (fresh). Each frame's first machete colour draw pairs with the
// row of its own frame, as DrawKnifePart pairs it (the gloves' row of the frame read, the same frame's number).
struct MachetePair {
    uint32_t frame = 0;
    int ms = 0;
    float rel[12] = {};                       // the machete's frame on the right palm (the row's bone 32)
    float hand[knifehand::kBones][12] = {};   // the right hand's table on the palm (the row's 23-44)
    float machete[12] = {};                   // its frame in the arms' space (its own move from frame to frame)
};
struct MacheteRead {
    int records = 0;
    int rowsFresh = 0;      // his gloves' draws whose row was every bone this frame's (NoteKnifeGameHand would be called)
    int rowsStale = 0;      // ... with a bone of the frame before (the first view's, before his fingers' draw)
    int macheteFrames = 0;  // frames with a machete colour draw
    int paired = 0;         // ... paired with a fresh row of their own frame
};
inline bool LoadMachetePairs(const char* path, std::vector<MachetePair>& out, MacheteRead& read) {
    out.clear();
    read = MacheteRead{};
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") || !f)
        return false;
    std::vector<dimaarms::Cache> cacheHolder(1);  // (8 KB: off the stack)
    dimaarms::Cache& cache = cacheHolder[0];
    std::vector<uint8_t> body;
    std::vector<float> row(static_cast<size_t>(dimaarms::kMarineRows[dimaarms::kGlovesRow].count) * 12);
    int32_t head[8];
    uint32_t rowFrame = 0, lastMachete = 0xffffffffu;
    bool haveRow = false;
    while (std::fread(head, sizeof(head), 1, f) == 1) {
        const int32_t kind = head[0], pass = head[3], ms = head[6], bones = head[7];
        const uint32_t frame = static_cast<uint32_t>(head[1]);
        if (bones < 0 || bones > 256)
            break;
        body.resize(static_cast<size_t>(bones) * 48);
        if (bones && std::fread(body.data(), body.size(), 1, f) != 1)
            break;
        ++read.records;
        const auto* palette = reinterpret_cast<const float*>(body.data());
        const int d = kind > 0 && pass >= 0 ? dimaarms::DrawOf(static_cast<uint32_t>(kind), static_cast<uint32_t>(pass), 0) : -1;
        if (d >= 0 && bones >= dimaarms::kDraws[d].boneCount) {
            dimaarms::Note(cache, dimaarms::kDraws[d], palette, frame);
            if (d == dimaarms::kGloves) {
                bool fresh = false;
                if (dimaarms::RowPalette(cache, dimaarms::kGlovesRow, dimaarms::kDraws[d], palette, row.data(), frame, &fresh) && fresh) {
                    rowFrame = frame;
                    haveRow = true;
                    ++read.rowsFresh;
                } else {
                    ++read.rowsStale;
                }
            }
        } else if (kind == kniferows::kMachete.colourCount && pass == kniferows::kMachete.colourStart && bones >= 1 && frame != lastMachete) {
            lastMachete = frame;
            ++read.macheteFrames;
            if (!haveRow || rowFrame != frame)
                continue;
            MachetePair p;
            p.frame = frame, p.ms = ms;
            if (!knifehand::IsRigid(palette) || !knifehand::Rel(row.data() + knifehand::kAnchor * 12, palette, p.rel) || !knifehand::IsRigid(p.rel) ||
                !knifehand::HandTable(row.data(), p.hand))
                continue;
            std::memcpy(p.machete, palette, sizeof(p.machete));
            out.push_back(p);
            ++read.paired;
        }
    }
    std::fclose(f);
    return !out.empty();
}
// The slash's first frame: the first pair whose machete moved more than 5 mm in the arms' space since the pair before (knifehand::Note's slash), -1
// none. Idle is every pair before it less kIdleMarginMs.
constexpr int kIdleMarginMs = 100;
inline int SlashStart(const std::vector<MachetePair>& pairs) {
    for (size_t i = 1; i < pairs.size(); ++i) {
        const float* a = pairs[i - 1].machete;
        const float* b = pairs[i].machete;
        const float d = std::sqrt((a[3] - b[3]) * (a[3] - b[3]) + (a[7] - b[7]) * (a[7] - b[7]) + (a[11] - b[11]) * (a[11] - b[11]));
        if (d > 0.005f)
            return static_cast<int>(i);
    }
    return -1;
}
// The idle hold: the mean of the pairs before the slash (less kIdleMarginMs), each made rigid again, as LoadIdle's for the knife.
inline bool MacheteIdle(const std::vector<MachetePair>& pairs, int beforeMs, Idle& out) {
    std::vector<std::vector<float>> rels, hands[knifehand::kBones];
    for (const MachetePair& p : pairs) {
        if (p.ms >= beforeMs - kIdleMarginMs)
            continue;
        rels.emplace_back(p.rel, p.rel + 12);
        for (int b = 0; b < knifehand::kBones; ++b)
            hands[b].emplace_back(p.hand[b], p.hand[b] + 12);
    }
    if (rels.empty())
        return false;
    out.frames = static_cast<int>(rels.size());
    MeanRigid(rels, out.rel);
    for (int b = 0; b < knifehand::kBones; ++b)
        MeanRigid(hands[b], out.hand[b]);
    return true;
}

// Dima's own right hand from the game's files (build\gamemesh\arms1p_rus_mesh: gamesounds --mesh with its "skeleton" lines): his gloves' draw (9684 from
// 6759) and his fingers' (4890 from 16443), the hand drawn on his levels. Each vertex's bones are its draw's palette entries; through the skeleton's
// bone (dimaarms.h's lists, the dump's own "skeleton" line checked against them) each is the Marines' gloves' entry of the same bone (dimaarms::
// kMarineGloves: 23-44 the right hand), so a vertex is posed by the same hand table the Marines' glove is (his bind space is theirs: dimaarmstest d8).
// Only the triangles whose every weighted bone is of the right hand (23-44) are kept: the hand, never the cuff's forearm.
inline bool LoadDimaRightHand(const std::string& dir, std::vector<Vertex>& verts, std::vector<int>& tris) {
    verts.clear(), tris.clear();
    for (const int d : {dimaarms::kGloves, 2}) {
        const dimaarms::Draw& draw = dimaarms::kDraws[d];
        const std::string name = dir + "\\mesh_" + std::to_string(draw.count) + "_" + std::to_string(draw.start) + "_";
        const auto vb = meshdump::ReadAll(name + "vb0.bin"), ib = meshdump::ReadAll(name + "ib.bin");
        std::ifstream text(name + "dump.txt");
        std::string line;
        size_t offset = 0, stride = 0;
        std::vector<int> skeleton;
        while (std::getline(text, line)) {
            std::istringstream in(line);
            std::string word;
            in >> word;
            if (word == "vb") {
                int slot = -1;
                std::string a, b;
                in >> slot >> a >> stride >> b >> offset;
            } else if (word == "skeleton") {
                int n = 0;
                in >> n;
                for (int bone; n-- > 0 && in >> bone;)
                    skeleton.push_back(bone);
            }
        }
        if (vb.empty() || ib.size() < (static_cast<size_t>(draw.start) + draw.count) * 2 || stride < 16 ||
            skeleton.size() != static_cast<size_t>(draw.boneCount) || !std::equal(skeleton.begin(), skeleton.end(), draw.bones))
            return false;
        std::vector<int> index(65536, -1);
        for (uint32_t j = draw.start; j + 2 < draw.start + draw.count; j += 3) {
            int corner[3];
            bool right = true;
            for (int c = 0; c < 3; ++c) {
                uint16_t v;
                std::memcpy(&v, &ib[2 * (j + c)], 2);
                if (offset + (v + 1u) * stride > vb.size()) {
                    right = false;
                    break;
                }
                const uint8_t* o = &vb[offset + v * stride];
                if (index[v] < 0) {
                    Vertex x{};
                    uint16_t h[3];
                    std::memcpy(h, o, 6);
                    for (int k = 0; k < 3; ++k)
                        x.pos[k] = meshdump::Half(h[k]);
                    int best = 0;
                    for (int s = 0; s < 4; ++s) {
                        const int entry = o[8 + s];
                        const int bone = entry < draw.boneCount ? draw.bones[entry] : -1;
                        x.bone[s] = bone >= 0 ? dimaarms::IndexIn(dimaarms::kMarineGloves, static_cast<int>(sizeof(dimaarms::kMarineGloves)), bone) : -1;
                        x.weight[s] = o[12 + s] / 255.0f;
                        if (x.weight[s] > x.weight[best])
                            best = s;
                    }
                    x.main = x.bone[best];
                    const int r = x.main - handpose::kRightFirst;
                    x.finger = r >= 0 && r < handpose::kRightBones ? handpose::kRightFinger[r] : -2;
                    x.depth = r >= 0 && r < handpose::kRightBones ? handpose::kRightDepth[r] : -1;
                    index[v] = static_cast<int>(verts.size());
                    verts.push_back(x);
                }
                const Vertex& x = verts[index[v]];
                for (int s = 0; s < 4; ++s)
                    if (x.weight[s] > 0 && (x.bone[s] < handpose::kRightFirst || x.bone[s] >= handpose::kRightFirst + handpose::kRightBones))
                        right = false;
                corner[c] = index[v];
            }
            if (right)
                tris.insert(tris.end(), corner, corner + 3);
        }
    }
    return !tris.empty();
}

// The nearest the hand's skin comes to a part of a blade (its guard: part, the blade's triangles within its span along y), unsigned (m), and the hand's
// vertices inside the whole blade (whole) within that span (yLo to yHi along y): a finger in the guard. Each vertex posed by table (on the palm) and put on
// the blade by the hold rel. at: the nearest vertex's place on the blade (its own space, m).
struct Near {
    float metres = 1e9f;
    int inside = 0;
    float at[3] = {};
};
inline Near NearPart(const std::vector<Vertex>& hand, const float (*table)[12], const float* rel, const Knife& part, const Knife& whole, float yLo, float yHi) {
    Near n;
    float inverse[12];
    if (!knifehand::Invert(rel, inverse))
        return n;
    for (const Vertex& v : hand) {
        float posed[3], on[3];
        Posed(v, table, posed);
        knifehand::Transform(inverse, posed, on);
        const float d = std::fabs(Signed(part, on, 0.2f));
        if (d < n.metres)
            n.metres = d, std::memcpy(n.at, on, sizeof(n.at));
        if (on[1] >= yLo && on[1] <= yHi && Signed(whole, on) < 0.0f)
            ++n.inside;
    }
    return n;
}

// The machete's slash on the palm against its rest (each pair from the slash's first frame): its grip's middle and its tip moved (mm) and its turn
// (degrees), as kniferows.h's kSlashPath is the knife's.
inline void MacheteApart(const float* rel, const float* rest, float* gripMm, float* tipMm, float* deg) {
    float ga[3], gb[3], ta[3], tb[3], metres = 0.0f;
    knifehand::Transform(rel, kniferows::kMacheteGripMiddle, ga), knifehand::Transform(rest, kniferows::kMacheteGripMiddle, gb);
    knifehand::Transform(rel, kniferows::kMacheteTip, ta), knifehand::Transform(rest, kniferows::kMacheteTip, tb);
    *gripMm = std::sqrt((ga[0] - gb[0]) * (ga[0] - gb[0]) + (ga[1] - gb[1]) * (ga[1] - gb[1]) + (ga[2] - gb[2]) * (ga[2] - gb[2])) * 1000.0f;
    *tipMm = std::sqrt((ta[0] - tb[0]) * (ta[0] - tb[0]) + (ta[1] - tb[1]) * (ta[1] - tb[1]) + (ta[2] - tb[2]) * (ta[2] - tb[2])) * 1000.0f;
    knifehand::Apart(rel, rest, &metres, deg);
}

}  // namespace knifegrip
