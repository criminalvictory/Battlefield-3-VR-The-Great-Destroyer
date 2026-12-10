// Fits the left glove onto the rifle's charging handle without the game: the glove (the gloves'
// mesh dump, posed by src/handpose.cpp as the mod does) palm down, fingers forward over the handle's
// T bar (the gun's mesh dump, posed in the gun's model space: x left, y up, z to the muzzle), the
// index and middle fingers hooked round the bar. Searches where to put the hand: as many index and
// middle finger vertices as possible on the bar's top and front faces, none inside the bar, the
// shaft, or the receiver and stock under it. Prints the placement for hands.cpp and draws the fit
// from four sides into a .bmp.
// Usage: leverfit <dump folder> <out.bmp> [curl index,middle,ring,little,thumb,spread] [w=width] [slim=s] [oldhand]
//   w=width    the palm's width (1, the default since 2026-12-09: the new hand, the glove's own width; 1.15 the old left's, hands.cpp's g_leftWidth then)
//   oldhand    the old left glove the V was fitted on (2026-10-31): w=1.15 slim=0.88 (leftlike::kOldSlim), to make that fit again bit for bit
//                 [apart=index,middle[,ring,little]] [tilt=degrees] [at=x,y,z] [onlever=1 [vfit=1]]
//   slim=s     how much of their width the fingers keep (handpose::Fingers::slim): 1 all of it, as the right glove is posed and the left with
//              weapon.txt "leftlikeright" (the default since 2026-12-09); none or 0 handpose's own, all of it since 2026-12-09 (the new hand, every
//              glove's); slim=0.88 as the left was posed when the V was fitted (2026-10-31, at w=1.15)
//   onlever=1  the glove where the mod puts it on the handle (reload.h's kOnLever: the gloves' bind space into the rifle's model space), not searched,
//              and the fit measured as it was judged on 2026-10-31 (the user: the index and middle fingers round the T bar, touching it, "its shaft
//              between them with room, through neither"), by tools/leverv.h (leftliketest's l10 measures the same): the gun round the handle but the
//              magazine, the handle alone (gun bone 0 over the receiver) and its neck, shaft and latch ahead of the bar, 0.5 mm voxels; the receiver
//              at every 5 mm of the handle's 70 mm pull (the glove slid back with it), by rays: a voxel solid leaks where its box cuts the receiver's
//              shell
//   vfit=1     with onlever: the V fitted again at this width and slim, the glove's place kept: the index's and middle's turns towards the thumb
//              (apart) and their curls, nearest the numbers given, that hold the handle as the fit of 2026-10-31 does at its own posing by the same
//              measures (leverv::Holds: nothing in the gun past 0.25 mm, the surface's own voxel; the index and middle each within 0.5 mm of the
//              handle, the voxel beside it; its neck, shaft and latch 1.5 mm or more clear of both; the receiver 0.3 mm in at most at any pull);
//              printed for src/leftlike.h's kLeverCurl and kLeverApart (the left glove posed with weapon.txt "leftlikeright" on)
// (2026-12-09: the V of 2026-10-31, fitted at 1.15 with the fingers slimmed, posed at 1 with them whole put the index 2.5 to 2.8 mm into the
// handle's neck behind the T bar: leverfit <dump> out.bmp 0.292,0.288,0.9,0.9,0.3,0.4 apart=16.4,-15.6,-14.4,-16.8 w=1 slim=1 onlever=1 vfit=1.)


#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "../src/leftlike.h"
#include "meshdump.h"
#include "leverv.h"

using namespace meshdump;

namespace {
float g_scale = kTile / 0.16f;  // pixels a metre: 16 cm across a tile
const char* const kNames[6] = {"the palm", "the thumb", "the index finger", "the middle finger", "the ring finger", "the little finger"};
}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: leverfit <dump folder> <out.bmp> [curl i,m,r,l,thumb,spread] [w=width] [slim=s] [apart=i,m[,r,l]] [tilt=deg] [at=x,y,z] "
                        "[onlever=1 [vfit=1]]\n");
        return 1;
    }
    const std::string dir = argv[1];
    handpose::Fingers fingers;
    fingers.curl[0] = fingers.curl[1] = 0.62f;
    fingers.curl[2] = fingers.curl[3] = 0.9f;
    fingers.thumb = 0.35f;
    fingers.spread = 0.05f;
    float width = 1.0f, tilt = 0.0f;  // (the new hand's: the glove's own width, the fingers whole; oldhand or w= and slim= for another)
    bool fixedAt = false, close = false, onLever = false, vfit = false;
    float window = 0.006f, stepSize = 0.0005f;
    float at[3] = {};
    for (int i = 3; i < argc; ++i) {
        if (!std::strncmp(argv[i], "w=", 2))
            width = static_cast<float>(atof(argv[i] + 2));
        else if (!std::strncmp(argv[i], "slim=", 5))
            fingers.slim = static_cast<float>(atof(argv[i] + 5));
        else if (!std::strcmp(argv[i], "oldhand"))
            width = 1.15f, fingers.slim = leftlike::kOldSlim;
        else if (!std::strncmp(argv[i], "tilt=", 5))
            tilt = static_cast<float>(atof(argv[i] + 5));
        else if (!std::strncmp(argv[i], "apart=", 6))
            sscanf_s(argv[i] + 6, "%f,%f,%f,%f", &fingers.apart[0], &fingers.apart[1], &fingers.apart[2], &fingers.apart[3]);
        else if (!std::strncmp(argv[i], "win=", 4))
            window = static_cast<float>(atof(argv[i] + 4));
        else if (!std::strncmp(argv[i], "step=", 5))
            stepSize = static_cast<float>(atof(argv[i] + 5));
        else if (!std::strncmp(argv[i], "close=", 6))
            close = atoi(argv[i] + 6) != 0;
        else if (!std::strncmp(argv[i], "onlever=", 8))
            onLever = atoi(argv[i] + 8) != 0;
        else if (!std::strncmp(argv[i], "vfit=", 5))
            vfit = atoi(argv[i] + 5) != 0;
        else if (!std::strncmp(argv[i], "at=", 3))
            fixedAt = sscanf_s(argv[i] + 3, "%f,%f,%f", &at[0], &at[1], &at[2]) == 3;
        else
            sscanf_s(argv[i], "%f,%f,%f,%f,%f,%f", &fingers.curl[0], &fingers.curl[1], &fingers.curl[2], &fingers.curl[3],
                     &fingers.thumb, &fingers.spread);
    }

    Mesh gun;
    std::vector<GloveVertex> glove;
    std::vector<int> gloveTris;
    if (!LoadGun(dir, gun) || !LoadGlove(dir, glove, gloveTris)) {
        fprintf(stderr, "the gun's or the gloves' mesh dump isn't in %s\n", dir.c_str());
        return 1;
    }

    // The handle's T bar: bone 0's vertices up at the receiver's top, behind its shaft's latch.
    Box bar{{1, 1, 1}, {-1, -1, -1}, "the bar"};
    for (size_t v = 0; v < gun.part.size(); ++v) {
        const float* p = &gun.pos[v * 3];
        if (gun.part[v] != 0 || p[1] < 0.05f || p[2] < 0.24f || p[2] > 0.285f)
            continue;
        for (int k = 0; k < 3; ++k)
            bar.lo[k] = std::min(bar.lo[k], p[k]), bar.hi[k] = std::max(bar.hi[k], p[k]);
    }
    printf("the T bar: x %.4f..%.4f, y %.4f..%.4f, z %.4f..%.4f\n", bar.lo[0], bar.hi[0], bar.lo[1], bar.hi[1],
           bar.lo[2], bar.hi[2]);
    // Its shaft and latch just in front of it, which go between the index and middle fingers (the
    // user: it went through them).
    Box shaft{{1, 1, 1}, {-1, -1, -1}, "the shaft"};
    for (size_t v = 0; v < gun.part.size(); ++v) {
        const float* p = &gun.pos[v * 3];
        if (gun.part[v] != 0 || p[1] < 0.05f || p[2] <= bar.hi[2] || p[2] > bar.hi[2] + 0.04f)
            continue;
        for (int k = 0; k < 3; ++k)
            shaft.lo[k] = std::min(shaft.lo[k], p[k]), shaft.hi[k] = std::max(shaft.hi[k], p[k]);
    }
    printf("the shaft and latch: x %.4f..%.4f, y %.4f..%.4f, z %.4f..%.4f\n", shaft.lo[0], shaft.hi[0], shaft.lo[1],
           shaft.hi[1], shaft.lo[2], shaft.hi[2]);
    // The gun near the handle (all of it but the magazine) as solid voxels, 0.5 mm.
    const std::vector<Box> solid{bar, shaft};
    Solid body;
    {
        const float lo[3] = {-0.05f, -0.03f, 0.15f}, hi[3] = {0.05f, 0.12f, 0.35f};
        body.Build(gun, lo, hi, 0.0005f);
    }
    auto inBody = [&](const float* p) { return body.Depth(p); };

    // The posed glove in its bind space.
    const std::vector<float> posed = PoseGlove(glove, fingers, width);
    // The glove's vertices in the gun's model space, as drawn.
    std::vector<float> placed(posed.size());
    if (onLever) {
        // ---- The glove where the mod puts it on the handle (reload.h's kOnLever), measured (leverv.h); with vfit=1 the V fitted again there ----
        printf("the glove at reload.h's kOnLever, width %.2f, its fingers keeping %.2f of their width\n", width, fingers.slim > 0.0f ? fingers.slim : 1.0f);
        leverv::Handle handle;
        handle.Build(gun);
        auto report = [&](const char* what, const handpose::Fingers& f, const leverv::Fit& m) {
            printf("%s: curl index %.3f middle %.3f ring %.3f little %.3f, apart %.1f %.1f %.1f %.1f, thumb %.2f, spread %.2f\n", what, f.curl[0], f.curl[1],
                   f.curl[2], f.curl[3], f.apart[0], f.apart[1], f.apart[2], f.apart[3], f.thumb, f.spread);
            printf("  in the gun near the handle at most %.2f mm (%s); the index %.2f mm from the handle, the middle %.2f (negative: in it); its neck, shaft "
                   "and latch %.2f mm clear of the index, %.2f of the middle; the receiver: %.2f mm in at most (%s, pulled %.0f mm): %s\n",
                   m.sink * 1000.0f, m.sink > 0.0f ? kNames[std::clamp(m.sinkFinger + 1, 0, 5)] : "nothing", m.touch[0] * 1000.0f, m.touch[1] * 1000.0f,
                   m.clear[0] * 1000.0f, m.clear[1] * 1000.0f, m.pullSink * 1000.0f, m.pullSink > 0.0f ? kNames[std::clamp(m.pullFinger + 1, 0, 5)] : "nothing",
                   m.pullAt * 1000.0f, leverv::Holds(m) ? "holds the handle as fitted" : "NOT as fitted");
        };
        const leverv::Fit given = handle.Measure(glove, fingers, width, true, &placed);
        report("as given", fingers, given);
        if (vfit) {
            // The V nearest the numbers given that holds the handle as the fit of 2026-10-31 does by these same measures (leverv::Holds). Tried nearest
            // first: the first that holds it is the answer. (0.01 of a curl is about 0.9 mm at the fingertip: weighed as a degree.)
            struct Try {
                float cost, apart[2], curl[2];
            };
            std::vector<Try> tries;
            for (int a0 = -12; a0 <= 32; ++a0)
                for (int a1 = -24; a1 <= 12; ++a1)
                    for (int c0 = -6; c0 <= 6; ++c0)
                        for (int c1 = -6; c1 <= 6; ++c1) {
                            Try t{0.5f * static_cast<float>(std::abs(a0) + std::abs(a1)) + static_cast<float>(std::abs(c0) + std::abs(c1)),
                                  {fingers.apart[0] + 0.5f * static_cast<float>(a0), fingers.apart[1] + 0.5f * static_cast<float>(a1)},
                                  {fingers.curl[0] + 0.01f * static_cast<float>(c0), fingers.curl[1] + 0.01f * static_cast<float>(c1)}};
                            tries.push_back(t);
                        }
            std::stable_sort(tries.begin(), tries.end(), [](const Try& a, const Try& b) { return a.cost < b.cost; });
            int tried = 0;
            bool found = false;
            handpose::Fingers best = fingers;
            leverv::Fit bestFit;
            for (const Try& t : tries) {
                handpose::Fingers f = fingers;
                f.apart[0] = t.apart[0], f.apart[1] = t.apart[1], f.curl[0] = t.curl[0], f.curl[1] = t.curl[1];
                ++tried;
                leverv::Fit m = handle.Measure(glove, f, width, false);  // (the receiver's rays only for one that holds the rest)
                m.pullSink = 0.0f;
                if (!leverv::Holds(m))
                    continue;
                m = handle.Measure(glove, f, width, true);
                if (!leverv::Holds(m))
                    continue;
                best = f, bestFit = m, found = true;
                break;
            }
            printf("tried %d of %zu Vs nearest first (the index's and middle's apart -6..+16 and -12..+6 degrees, their curls +-0.06)\n", tried, tries.size());
            if (found) {
                report("fitted again", best, bestFit);
                printf("for src/leftlike.h: kLeverCurl[4] = {%.3ff, %.3ff, %.2ff, %.2ff}; kLeverApart[4] = {%.1ff, %.1ff, %.1ff, %.1ff} (the thumb %.2f, the "
                       "spread %.1f)\n",
                       best.curl[0], best.curl[1], best.curl[2], best.curl[3], best.apart[0], best.apart[1], best.apart[2], best.apart[3], best.thumb, best.spread);
                handle.Measure(glove, best, width, false, &placed);
            } else {
                printf("no V held the handle as fitted\n");
            }
        }
    } else {
    // Palm down, fingers forward: along -> +z, across (thumb to little finger) -> +x, the back of the
    // hand -> +y; then pitched down by tilt degrees (fingers lower) about the gun's x.
    const float back[3] = {-kPalm[0], -kPalm[1], -kPalm[2]};
    float r[9];
    for (int j = 0; j < 3; ++j)
        r[0 * 3 + j] = kAcross[j], r[1 * 3 + j] = back[j], r[2 * 3 + j] = kAlong[j];
    const float t = tilt * 3.14159265f / 180.0f, c = std::cos(t), s = std::sin(t);
    float rotation[9];
    for (int j = 0; j < 3; ++j) {
        rotation[0 * 3 + j] = r[0 * 3 + j];
        rotation[1 * 3 + j] = c * r[1 * 3 + j] + s * r[2 * 3 + j];
        rotation[2 * 3 + j] = -s * r[1 * 3 + j] + c * r[2 * 3 + j];
    }
    std::vector<float> turned(posed.size());
    for (size_t i = 0; i < glove.size(); ++i)
        for (int k = 0; k < 3; ++k)
            turned[i * 3 + k] = rotation[k * 3] * posed[i * 3] + rotation[k * 3 + 1] * posed[i * 3 + 1] +
                                rotation[k * 3 + 2] * posed[i * 3 + 2];

    // Where to put it: the bar inside the curled index and middle fingers. Each curled finger is a
    // ring round a hole (its vertices' centre is the hole's); the two rings' centres go to the bar's
    // centre, the index on the shaft's right and the middle on its left. Then, every 0.5 mm within
    // 6 mm, the most of their vertices within 2 mm of the bar's sides (top, front, bottom, back:
    // round it) and nothing inside the gun.
    struct Fit {
        int faces[4];  // touching the bar's top, front, bottom, back
        float sink;
        const char* where;
        int finger;  // the deepest vertex's (-1 the palm, 0 the thumb ... 4 the little finger)
    };
    auto measure = [&](const float* offset) {
        Fit f{{}, 0.0f, "", -1};
        for (size_t i = 0; i < glove.size(); ++i) {
            const float p[3] = {turned[i * 3] + offset[0], turned[i * 3 + 1] + offset[1], turned[i * 3 + 2] + offset[2]};
            for (const Box& b : solid) {
                const float in = Inside(b, p);
                if (in > f.sink)
                    f.sink = in, f.where = b.name, f.finger = glove[i].finger;
            }
            if (const float in = inBody(p); in > f.sink)
                f.sink = in, f.where = "the gun", f.finger = glove[i].finger;
            if ((glove[i].finger != 1 && glove[i].finger != 2) || Outside(bar, p) > 0.002f || Inside(bar, p) > 0)
                continue;
            if (p[1] >= bar.hi[1] - 0.0005f)
                ++f.faces[0];
            else if (p[2] >= bar.hi[2] - 0.0005f)
                ++f.faces[1];
            else if (p[1] <= bar.lo[1] + 0.0005f)
                ++f.faces[2];
            else if (p[2] <= bar.lo[2] + 0.0005f)
                ++f.faces[3];
        }
        return f;
    };
    auto score = [](const Fit& f) {
        const int sides = (f.faces[0] > 0) + (f.faces[1] > 0) + (f.faces[2] > 0) + (f.faces[3] > 0);
        return sides * 100.0f + f.faces[0] + f.faces[1] + f.faces[2] + f.faces[3] - std::max(f.sink - 0.001f, 0.0f) * 2000000.0f;
    };
    float best[3] = {};
    if (fixedAt) {
        std::memcpy(best, at, sizeof(best));
    } else {
        float rings[2][3] = {}, counts[2] = {};
        for (size_t i = 0; i < glove.size(); ++i) {
            const int f = glove[i].finger - 1;
            if (f != 0 && f != 1)
                continue;
            for (int k = 0; k < 3; ++k)
                rings[f][k] += turned[i * 3 + k];
            ++counts[f];
        }
        float guess[3];
        for (int k = 0; k < 3; ++k)
            guess[k] = (bar.lo[k] + bar.hi[k]) / 2 - (rings[0][k] / counts[0] + rings[1][k] / counts[1]) / 2;
        printf("the rings' centres %.1f mm apart across\n",
               std::fabs(rings[0][0] / counts[0] - rings[1][0] / counts[1]) * 1000);
        float bestScore = -1e9f;
        for (float dx = -window; dx <= window; dx += stepSize)
            for (float dy = -window; dy <= window; dy += stepSize)
                for (float dz = -window; dz <= window; dz += stepSize) {
                    const float o[3] = {guess[0] + dx, guess[1] + dy, guess[2] + dz};
                    const float sc = score(measure(o));
                    if (sc > bestScore)
                        bestScore = sc, std::memcpy(best, o, sizeof(best));
                }
    }
    const Fit fit = measure(best);
    printf("curl index %.2f middle %.2f ring %.2f little %.2f thumb %.2f spread %.2f, width %.2f, tilt %.0f\n",
           fingers.curl[0], fingers.curl[1], fingers.curl[2], fingers.curl[3], fingers.thumb, fingers.spread, width, tilt);
    printf("at %.4f,%.4f,%.4f: index/middle vertices on the bar's top %d, front %d, bottom %d, back %d; deepest: %s "
           "%.1f mm in %s\n",
           best[0], best[1], best[2], fit.faces[0], fit.faces[1], fit.faces[2], fit.faces[3],
           fit.sink > 0 ? kNames[std::clamp(fit.finger + 1, 0, 5)] : "nothing", fit.sink * 1000, fit.where);
    // The placement for hands.cpp: the glove's bind space -> the gun's model space (rows).
    printf("placement: {%.5ff, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff}\n",
           rotation[0], rotation[1], rotation[2], best[0], rotation[3], rotation[4], rotation[5], best[1], rotation[6],
           rotation[7], rotation[8], best[2]);
    for (size_t i = 0; i < glove.size(); ++i)
        for (int k = 0; k < 3; ++k)
            placed[i * 3 + k] = turned[i * 3 + k] + best[k];
    }

    // Four views round the bar: from the left side, from above, from behind (as the shooter), from
    // in front and to the left. close=1: 6 cm across, only the handle's end and the index and middle
    // fingers, from the left, the right, above and behind, to see them round the bar.
    if (close)
        g_scale = kTile / 0.06f;
    Image img(kTile * 4, kTile);
    const View wide[4] = {MakeView(-1, 0, 0, 0, 1, 0), MakeView(0, -1, 0, 0, 0, 1), MakeView(0, -0.3f, 1, 0, 1, 0),
                          MakeView(0.6f, -0.4f, -1, 0, 1, 0)};
    const View near[4] = {MakeView(-1, 0, 0, 0, 1, 0), MakeView(1, 0, 0, 0, 1, 0), MakeView(0, -1, 0, 0, 0, 1),
                          MakeView(0, -0.2f, 1, 0, 1, 0)};
    const View* views = close ? near : wide;
    const float centre[3] = {(bar.lo[0] + bar.hi[0]) / 2, bar.hi[1], (bar.lo[2] + bar.hi[2]) / 2};
    constexpr float kGunColour[3] = {0.55f, 0.55f, 0.6f}, kHandle[3] = {0.85f, 0.35f, 0.85f};
    constexpr float kFingerColour[6][3] = {{0.6f, 0.5f, 0.4f}, {0.9f, 0.25f, 0.2f}, {0.95f, 0.55f, 0.15f},
                                           {0.9f, 0.85f, 0.2f}, {0.3f, 0.8f, 0.3f}, {0.3f, 0.5f, 0.95f}};
    for (int v = 0; v < 4; ++v) {
        for (size_t i = 0; i + 2 < gun.tris.size(); i += 3) {
            const float* a = &gun.pos[gun.tris[i] * 3];
            if (std::fabs(a[2] - centre[2]) > (close ? 0.04f : 0.12f) || (close && a[1] < 0.03f))
                continue;
            DrawTriangle(img, v * kTile, 0, views[v], centre, g_scale, a, &gun.pos[gun.tris[i + 1] * 3], &gun.pos[gun.tris[i + 2] * 3],
                         gun.part[gun.tris[i]] == 0 ? kHandle : kGunColour);
        }
        for (size_t i = 0; i + 2 < gloveTris.size(); i += 3) {
            const int finger = glove[gloveTris[i]].finger;
            if (close && finger != 1 && finger != 2)
                continue;
            DrawTriangle(img, v * kTile, 0, views[v], centre, g_scale, &placed[gloveTris[i] * 3], &placed[gloveTris[i + 1] * 3],
                         &placed[gloveTris[i + 2] * 3], kFingerColour[finger + 1]);
        }
    }
    img.Save(argv[2]);
    printf("saved %s\n", argv[2]);
    return 0;
}
