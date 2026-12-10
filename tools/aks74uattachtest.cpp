// The AKS-74u's attachments on Uprising (the Silenced kit the stab gives: its Kobra, its suppressor, its light), measured in the game on 2026-12-02 and put
// into the mod, held to that run, the game's own files and skin.cpp, without the game (docs/research/aks74u-attachments.md):
//   a1  src/sightlines.h's Kobra row on the AKS-74u: the run's numbers (the eye on the frame, the forward's mean of the 11 seconds logged, the marks' eye,
//       the projections); its line 0.132 degrees above the frame's z, 9.1 cm above the bore at the eye, 3.2 cm above the irons' line at the muzzle
//   a2  its marks (sightmodels::kKobraMarks) the game's own mesh's to the bit (build\gamemesh\kobra_reticule_1p_mesh, SKIP without it), their middle across
//   a3  its bake: from the eye moved across onto the marks' middle, along the view's own forward, at 6.314 over 2.747 (bit for bit); the bars square on the
//       line, the line just over their top (the game's own height), its reach the generic Kobra's less the eye's further distance
//   a4  the aim with it: the bullets' start through the Kobra's glass along that line, on the measured line at the muzzle within 1 mm; the irons' line 0.29
//       degrees off it; the lens's marks' middle along the bullets' line (src/lensaxes.h as scopezoom's shader reads it)
//   a5  skin.cpp: weapon.txt "kobraline" (off unless a line says so) gates the measured line; every place that takes the held gun's up takes HeldUp, the
//       lens its line's fall, the marks the line's own bake, recoil's eye the line's eye
//   a6  src/suppressors.h's AKS-74u row against its blueprint (build\gamedata\AKS74u.txt: the socket, the silencer's muzzle effect; SKIP without it) and the
//       suppressor's mesh (build\survey\up1202\mesh_282_0_*, the run's dump; SKIP without it): the tube, its axis, the run's measured place
//   a7  the bullets' start with it: the sights' line carried on to its front (suppressors::SightsAt), as it is without
//   a8  its tube's corners; the AKS-74u's hull with it and its Kobra (suppressors::HullWith, as hands.cpp makes the held gun's): the tube's front face and
//       all the Kobra's points within loose's 22, the hull reaching every way as far as the gun's own, the Kobra's and the whole tube's points (4000 ways);
//       the way the review of 2026-12-02 found (bodyfit::WithExtra with the Kobra's points before the tube's) 14 cm short of the tube's front; with the
//       suppressor alone every point in too
//   a9  skin.cpp and hands.cpp: weapon.txt "suppressor" (off unless a line says so) gates the muzzle: the flash and smoke's (GameGunMuzzle), the bullets'
//       and recoil's line, the hull (HullWith, never the box: the box grown by the sights' points only); its draw seen with the gun, forgotten at a change
//       of gun
//   a12 hands.cpp: with the fitted tube the held gun's body rolls off its back (loose::Spec::tipBack, loosetest b1: the session of 2026-12-02 found the
//       suppressed AKS-74u lying on its Kobra, both ends in the air), never otherwise (SKIP in a tree from before it)
//   a10 the light (research only, nothing built): the game's own light entity sits on the gun's socket at the drawn lens (the blueprint; SKIP without it)
//   a11 K1's way back (weapon.txt "kobrafov 15", src/kobrafov.h): the Kobra's marks as baked before 2026-12-02 (FOV 15) made again from today's (FOV 18),
//       within 1.2e-5 of slope of the old file's; skin.cpp reads the word (18 unless a line says 15) and a measured line's marks still come first
// Usage: aks74uattachtest [<build folder> [<src folder>]]   (build and src of the folder it runs in by default: run it from the project's folder, and from
// a worktree's for its own sources). The exit code is the number of failed checks.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "../src/aimrules.h"
#include "../src/bodyfit.h"
#include "../src/gunbodies.h"
#include "../src/kobrafov.h"
#include "../src/lensaxes.h"
#include "../src/rx01.h"
#include "../src/scopemarks.h"
#include "../src/sightlines.h"
#include "../src/sightmodels.h"
#include "../src/suppressors.h"

namespace {

int g_checks = 0, g_failed = 0, g_skipped = 0;
void Check(bool ok, const char* what) {
    ++g_checks;
    g_failed += !ok;
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
}
void Skip(const char* what) {
    ++g_skipped;
    std::printf("SKIP %s\n", what);
}

constexpr float kPi = 3.14159265f;
float Rad(float degrees) { return degrees * kPi / 180.0f; }

std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
std::vector<std::string> Lines(const std::string& path) {
    std::ifstream f(path);
    std::vector<std::string> out;
    for (std::string line; std::getline(f, line);) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        out.push_back(line);
    }
    return out;
}
int Count(const std::vector<std::string>& lines, const std::string& text) {
    int n = 0;
    for (const std::string& line : lines)
        for (size_t at = line.find(text); at != std::string::npos; at = line.find(text, at + 1))
            ++n;
    return n;
}
float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}

// A mesh dump (gamesounds --mesh, or weapon.txt "dump"): each index's vertex, positions halves at +0, u v halves at uvAt.
struct Vertex {
    float at[3], uv[2];
};
bool LoadDump(const std::string& prefix, unsigned count, unsigned start, int uvAt, std::vector<Vertex>& out) {
    const std::vector<uint8_t> vb = ReadAll(prefix + "vb0.bin"), ib = ReadAll(prefix + "ib.bin");
    unsigned stride = 0, offset = 0;
    for (const std::string& line : Lines(prefix + "dump.txt"))
        if (std::sscanf(line.c_str(), "vb 0 stride %u offset %u", &stride, &offset) == 2)
            break;
    if (vb.empty() || stride < 8 || ib.size() < static_cast<size_t>(start + count) * 2)
        return false;
    out.clear();
    for (unsigned i = start; i < start + count; ++i) {
        uint16_t v;
        std::memcpy(&v, &ib[2 * static_cast<size_t>(i)], 2);
        const size_t o = offset + static_cast<size_t>(v) * stride;
        if (o + stride > vb.size())
            return false;
        Vertex p{};
        uint16_t h[3], uv[2];
        std::memcpy(h, &vb[o], 6);
        std::memcpy(uv, &vb[o + uvAt], 4);
        for (int k = 0; k < 3; ++k)
            p.at[k] = Half(h[k]);
        p.uv[0] = Half(uv[0]), p.uv[1] = Half(uv[1]);
        out.push_back(p);
    }
    return true;
}

// The public dump's blueprint: an instance's lines from "<Type> <GUID...>" at the margin to the next.
std::vector<std::string> InstanceLines(const std::vector<std::string>& file, const std::string& head) {
    std::vector<std::string> out;
    bool in = false;
    for (const std::string& line : file) {
        if (!line.empty() && line[0] != '\t') {
            if (in)
                break;
            in = line.rfind(head, 0) == 0;
            continue;
        }
        if (in)
            out.push_back(line.substr(std::min(line.find_first_not_of('\t'), line.size())));
    }
    return out;
}
// The first "trans::Vec3" (or the first Vec3 named so) after a line holding `after`: its x y z.
bool Vec3After(const std::vector<std::string>& lines, const std::string& after, const std::string& vec, float* out) {
    size_t i = 0;
    while (i < lines.size() && lines[i].find(after) == std::string::npos)
        ++i;
    for (; i < lines.size(); ++i)
        if (lines[i].rfind(vec, 0) == 0 && i + 3 < lines.size()) {
            const bool ok = std::sscanf(lines[i + 1].c_str(), "x %f", &out[0]) == 1 && std::sscanf(lines[i + 2].c_str(), "y %f", &out[1]) == 1 &&
                            std::sscanf(lines[i + 3].c_str(), "z %f", &out[2]) == 1;
            return ok;
        }
    return false;
}

// The run's heldlog, zoomed through the Kobra on the AKS-74u (build\bf3vr.log of 2026-12-02, 06:32:24 to 06:32:58: "Held gun: 17991: the view on its frame:
// eye (0.000 0.109 0.072), forward (...)"), each second's forward x and y (z 1.0000 in all).
constexpr float kKobraForwards[][2] = {{0.0009f, 0.0027f},  {0.0016f, 0.0031f},  {0.0016f, 0.0019f},  {0.0019f, 0.0021f},  {0.0016f, 0.0013f},  {0.0009f, 0.0023f},
                                       {0.0000f, 0.0032f},  {-0.0009f, 0.0023f}, {-0.0016f, 0.0013f}, {-0.0019f, 0.0020f}, {-0.0017f, 0.0032f}};

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build", src = argc > 2 ? argv[2] : "src";
    char what[1600];
    const std::vector<std::string> skin = Lines(src + "\\skin.cpp"), hands = Lines(src + "\\hands.cpp");
    const sightlines::Line* kobra = sightlines::On(17991, 6492, 210);
    // skin.cpp's and hands.cpp's lines are checked only in sources this test was built with (they have its three headers): from the project's folder before
    // this branch is merged its src is main's, older than the test, and those checks would fail on lines that aren't there yet.
    const bool ownSources = !Lines(src + "\\sightlines.h").empty() && !Lines(src + "\\suppressors.h").empty() && !Lines(src + "\\kobrafov.h").empty();
    const auto skinSkip = [&](const char* id) {
        std::snprintf(what, sizeof(what),
                      "%s skin.cpp: %s isn't this test's sources (no sightlines.h, suppressors.h and kobrafov.h in it): run it from the folder it was built in", id,
                      src.c_str());
        Skip(what);
    };

    // ---- a1: the row ----
    {
        float mean[2] = {};
        for (const auto& f : kKobraForwards)
            mean[0] += f[0] / std::size(kKobraForwards), mean[1] += f[1] / std::size(kKobraForwards);
        const bool numbers = kobra && std::strcmp(kobra->gun, "AKS-74u") == 0 && kobra->eye[0] == 0.0f && kobra->eye[1] == 0.109f && kobra->eye[2] == 0.072f &&
                             kobra->marksEye[0] == 0.0001f && kobra->marksEye[1] == 0.0397f && kobra->marksEye[2] == -0.4404f && kobra->weapon == 6.314f &&
                             std::fabs(kobra->world - 1.0f / std::tan(Rad(20.0f))) < 2e-5f && kobra->forward[2] == 1.0f &&
                             std::fabs(kobra->forward[0] - mean[0]) < 1e-5f && std::fabs(kobra->forward[1] - mean[1]) < 1e-5f && kobra->colour[0] == 1.0f &&
                             kobra->colour[1] == 0.0f && kobra->colour[2] == 0.0f && kobra->marks == sightmodels::kKobraMarks;
        std::snprintf(what, sizeof(what),
                      "a1 the Kobra's line on the AKS-74u (sightlines.h): eye on the frame (%.3f %.3f %.3f), forward (%.5f %.5f %.1f) against the 11 seconds' mean (%.5f "
                      "%.5f), the marks' eye (%.4f %.4f %.4f), %.3f over %.4f",
                      kobra ? kobra->eye[0] : 0.0f, kobra ? kobra->eye[1] : 0.0f, kobra ? kobra->eye[2] : 0.0f, kobra ? kobra->forward[0] : 0.0f,
                      kobra ? kobra->forward[1] : 0.0f, kobra ? kobra->forward[2] : 0.0f, mean[0], mean[1], kobra ? kobra->marksEye[0] : 0.0f,
                      kobra ? kobra->marksEye[1] : 0.0f, kobra ? kobra->marksEye[2] : 0.0f, kobra ? kobra->weapon : 0.0f, kobra ? kobra->world : 0.0f);
        Check(numbers, what);
        const float up = kobra ? sightlines::Up(*kobra) : 0.0f, atMuzzle = kobra ? sightlines::HeightAt(*kobra, 0.710f) : 0.0f;
        std::snprintf(what, sizeof(what),
                      "a1 its line %.3f degrees above the frame's z, %.1f cm above the bore (y 0.018) at the eye, at the bare muzzle y %.4f: %.1f cm above the irons' line "
                      "there (y 0.0783)",
                      -up, kobra ? (kobra->eye[1] - 0.018f) * 100.0f : 0.0f, atMuzzle, (atMuzzle - 0.0783f) * 100.0f);
        Check(kobra && std::fabs(up + 0.1323f) < 0.001f && std::fabs(kobra->eye[1] - 0.018f - 0.091f) < 1e-4f && std::fabs(atMuzzle - 0.11047f) < 2e-4f, what);
        bool onlyKobras = true;
        for (const sightlines::Line& l : sightlines::kLines)
            onlyKobras = onlyKobras && l.sightBody[0] == 6492 && l.sightBody[1] == 210;
        Check(onlyKobras, "a1 every row of sightlines.h a Kobra's (weapon.txt \"kobraline\" turns them on, as skin.cpp's MeasuredLine reads it)");
    }

    // ---- a2: the marks' mesh ----
    {
        std::vector<Vertex> mesh;
        const std::string prefix = dir + "\\gamemesh\\kobra_reticule_1p_mesh\\mesh_18_0_";
        if (!LoadDump(prefix, 18, 0, 24, mesh)) {
            Skip("a2 the Kobra's marks against the game's mesh: no build\\gamemesh\\kobra_reticule_1p_mesh (gamesounds --mesh weapons/accessories/kobra/kobra_reticule_1p_mesh)");
        } else {
            bool same = mesh.size() == std::size(sightmodels::kKobraMarks);
            float lo = 1.0f, hi = -1.0f;
            for (size_t i = 0; same && i < mesh.size(); ++i) {
                const sightmodels::Vertex& v = sightmodels::kKobraMarks[i];
                same = v.x == mesh[i].at[0] && v.y == mesh[i].at[1] && v.z == mesh[i].at[2] && v.u == mesh[i].uv[0] && v.v == mesh[i].uv[1];
                if (v.y > 0.0401f && std::fabs(v.x) < 0.001f)  // (the bars' inner ends)
                    lo = std::min(lo, v.x), hi = std::max(hi, v.x);
            }
            const float middle = 0.5f * (lo + hi);
            std::snprintf(what, sizeof(what), "a2 sightmodels::kKobraMarks the game's mesh's to the bit (%zu vertices); the bars' inner ends %.6f and %.6f, their middle %.6f (the row's %.6f)",
                          mesh.size(), lo, hi, middle, kobra ? kobra->marksMiddleX : 0.0f);
            Check(same && kobra && std::fabs(middle - kobra->marksMiddleX) < 2e-6f, what);
        }
    }

    // ---- a3: the bake ----
    if (kobra) {
        const std::array<float, 3> eye = sightlines::BakeEye(*kobra);
        const sightlines::Baked& baked = sightlines::kBaked[sightlines::IndexOf(kobra)];
        bool bitForBit = true;
        float barLo[2] = {1.0f, 1.0f}, barHi[2] = {-1.0f, -1.0f}, postTop = -1.0f, measuredLo = 1.0f, measuredHi = -1.0f;
        for (size_t i = 0; i < kobra->marksCount; ++i) {
            const scopemarks::Vertex a = rx01::BakedAlong(kobra->marks[i], eye.data(), kobra->forward, kobra->weapon / kobra->world);
            bitForBit = bitForBit && a.x == baked[i].x && a.y == baked[i].y && a.u == baked[i].u && a.v == baked[i].v;
            const scopemarks::Vertex m = rx01::BakedAlong(kobra->marks[i], kobra->marksEye, kobra->forward, kobra->weapon / kobra->world);
            if (kobra->marks[i].y > 0.0401f) {  // the bars
                barLo[0] = std::min(barLo[0], a.x), barHi[0] = std::max(barHi[0], a.x), barLo[1] = std::min(barLo[1], a.y), barHi[1] = std::max(barHi[1], a.y);
                measuredLo = std::min(measuredLo, m.x), measuredHi = std::max(measuredHi, m.x);
            } else {
                postTop = std::max(postTop, a.y);
            }
        }
        const scopemarks::Marks* marks = sightlines::MarksOf(kobra);
        std::snprintf(what, sizeof(what),
                      "a3 the Kobra's marks on the AKS-74u baked along its own view (bit for bit %d) from the eye moved across to x %.6f (measured %.4f): the bars from %.2f to "
                      "%.2f mrad across (square on the line: %.3f), as measured %.2f to %.2f",
                      bitForBit, eye[0], kobra->marksEye[0], barLo[0] * 1000.0f, barHi[0] * 1000.0f, (barLo[0] + barHi[0]) * 1000.0f, measuredLo * 1000.0f,
                      measuredHi * 1000.0f);
        Check(bitForBit && std::fabs(barLo[0] + barHi[0]) < 2e-5f && std::fabs(measuredLo + measuredHi) > 5e-4f && marks && marks->bright == baked.data() &&
                  marks->brightCount == static_cast<int>(kobra->marksCount) && !marks->dark,
              what);
        std::snprintf(what, sizeof(what),
                      "a3 the game's height: its line %.2f mrad over the bars' top (the bars %.2f to %.2f mrad), the post's tip %.2f mrad under it; the generic Kobra's line "
                      "on the bars' foot (kKobraBright's bars from %.2f mrad)",
                      -barHi[1] * 1000.0f, barLo[1] * 1000.0f, barHi[1] * 1000.0f, -postTop * 1000.0f, scopemarks::kKobraBright[0].y * 1000.0f);
        Check(barHi[1] < 0.0f && barHi[1] > -0.0008f && barLo[1] > -0.0032f && postTop < -0.004f && postTop > -0.006f, what);
        const float ratio = marks ? marks->reach / scopemarks::kKobra.reach : 0.0f, distances = 0.4236f / -kobra->marksEye[2];
        std::snprintf(what, sizeof(what),
                      "a3 its reach %.5f against the generic Kobra's %.5f (6.314 too): %.4f of it, the eyes' distances' %.4f (0.4236 against %.4f m: the AKS-74u's %.1f %% "
                      "further)",
                      marks ? marks->reach : 0.0f, scopemarks::kKobra.reach, ratio, distances, -kobra->marksEye[2], (1.0f / distances - 1.0f) * 100.0f);
        Check(marks && std::fabs(ratio - distances) < 0.01f, what);
    } else {
        Check(false, "a3 no Kobra row for the AKS-74u in sightlines.h");
    }

    // ---- a4: the aim with it ----
    if (kobra) {
        // The Kobra's glass on the frame: its socket on Wep_Root (the blueprint's 6A8E294B, (0 0.0689186 0.3130127)) plus skin.cpp's eyepiece.
        const float glass[3] = {0.0f, 0.0689186f + 0.0405f, 0.3130127f + 0.064f};
        const int eyepiece = Count(skin, "{{6492, 210, 0}, {6492, 6702, 0}, {210, 0, 0}, {0.0f, 0.0405f, 0.064f}, 0.0125f, 1.0f, &scopemarks::kKobra, {18, 0, 0}}");
        const float irons[3] = {0.0f, 0.0783f, 0.710f}, ironsUp = -0.42f;
        const float up = sightlines::Up(*kobra);
        float start[3], startIrons[3];
        aimrules::HeldShotLine(irons, up, glass, start);
        aimrules::HeldShotLine(irons, ironsUp, glass, startIrons);
        const float apart = std::fabs(up - ironsUp) * kPi / 180.0f;
        std::snprintf(what, sizeof(what),
                      "a4 the bullets' start through the Kobra's glass (%.4f %.4f %.4f; skin.cpp's eyepiece %d) along its line: y %.5f at z %.3f, the measured line's %.5f; "
                      "along the irons' up (%.2f) %.2f mrad (%.0f cm at 50 m) off it",
                      glass[0], glass[1], glass[2], eyepiece, start[1], start[2], sightlines::HeightAt(*kobra, start[2]), ironsUp, apart * 1000.0f, apart * 5000.0f);
        Check(eyepiece == 1 && std::fabs(start[1] - sightlines::HeightAt(*kobra, start[2])) < 0.001f && start[2] == 0.710f && apart > 0.004f, what);
        // The lens as the shader reads it (lensaxes::Axes, a reflex sight, its line falling by tan(up)): the marks' middle (the ray square to x and y) on the
        // bullets' line, on a gun turned anyhow.
        const float c = std::cos(0.7f), s = std::sin(0.7f), c2 = std::cos(-0.3f), s2 = std::sin(-0.3f);
        const float pose[12] = {c, s * s2, s * c2, 0.1f, 0.0f, c2, -s2, 0.2f, -s, c * s2, c * c2, 0.3f};
        float x[3], y[3], z[3], middle[3], bullets[3];
        lensaxes::Axes(pose, std::tan(Rad(up)), true, x, y, z);
        middle[0] = x[1] * y[2] - x[2] * y[1], middle[1] = x[2] * y[0] - x[0] * y[2], middle[2] = x[0] * y[1] - x[1] * y[0];
        const float t = std::tan(Rad(up));
        for (int k = 0; k < 3; ++k)
            bullets[k] = pose[k * 4 + 2] - t * pose[k * 4 + 1];
        const auto norm = [](float* v) {
            const float m = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
            for (int k = 0; k < 3; ++k)
                v[k] /= m;
        };
        norm(middle), norm(bullets);
        if (middle[0] * z[0] + middle[1] * z[1] + middle[2] * z[2] < 0.0f)
            for (float& m : middle)
                m = -m;
        const float off = std::acos(std::min(1.0f, middle[0] * bullets[0] + middle[1] * bullets[1] + middle[2] * bullets[2]));
        std::snprintf(what, sizeof(what), "a4 its lens along its line (fall %.5f): the marks' middle %.4f mrad off the bullets' line", t, off * 1000.0f);
        Check(off < 1e-4f, what);
    }

    // ---- a5: skin.cpp, the Kobra's line ----
    if (!ownSources) {
        skinSkip("a5");
    } else {
        const int startsOff = Count(skin, "std::atomic<bool> g_kobraLine{false};"), word = Count(skin, "std::strstr(line, \"kobraline\")"),
                  offAgain = Count(skin, "int kobraLine = 0, rx01Lens = 0, suppressorOn = 0;"), set = Count(skin, "g_kobraLine.exchange(kobraLine != 0)"),
                  gated = Count(skin, "return g_kobraLine.load(std::memory_order_relaxed) ? sightlines::On(gunBody, s.body.indexCount, s.body.startIndex) : nullptr;"),
                  heldLine = Count(skin, "if (!kind.bodyIndices || !g_kobraLine.load(std::memory_order_relaxed))"),
                  marksFirst = Count(skin, "if (const sightlines::Line* line = MeasuredLine(s, gunBody))"),
                  upFallback = Count(skin, "return line ? sightlines::Up(*line) : kind.up;"),
                  heldNow = Count(skin, "out.up = HeldUp(kind, g_frameSerial.load(std::memory_order_relaxed));"),
                  launcherUp = Count(skin, "return HeldUp(HeldKindNow(), g_frameSerial.load(std::memory_order_relaxed));"),
                  sight = Count(skin, "out.up = HeldUp(kind, frameNow);"), bullets = Count(skin, "const float heldUp = HeldUp(kind, frameNow);"),
                  eye = Count(skin, "out.eyeZ = line->eye[2];"),
                  lens = Count(skin, "const float lineFall = measured ? std::tan(sightlines::Up(*measured) * 3.14159265f / 180.0f) : fall;"),
                  lensUse = Count(skin, "at, lineFall, radius, sight.power,"), kindUp = Count(skin, "kind.up"), oldUp = Count(skin, "out.up = kind.up;");
        std::snprintf(what, sizeof(what),
                      "a5 skin.cpp: weapon.txt \"kobraline\" off at the start (%d), read (%d), off again with its line gone (%d), set and said (%d); the measured line only "
                      "with it (%d, %d); the marks the line's first (%d); the held gun's up HeldUp's (its row's without: %d) in HeldNow (%d), LauncherUp (%d), recoil's "
                      "Sight (%d), the bullets (%d); recoil's eye the line's (%d); the lens along the line (%d, both lenses %d); kind.up read %d times (the fallback and "
                      "the rows' own fall), as before nowhere (%d)",
                      startsOff, word, offAgain, set, gated, heldLine, marksFirst, upFallback, heldNow, launcherUp, sight, bullets, eye, lens, lensUse, kindUp, oldUp);
        Check(startsOff == 1 && word == 1 && offAgain == 1 && set == 1 && gated == 1 && heldLine == 1 && marksFirst == 1 && upFallback == 1 && heldNow == 1 &&
                  launcherUp == 1 && sight == 1 && bullets == 1 && eye == 1 && lens == 1 && lensUse == 2 && kindUp == 2 && oldUp == 0,
              what);
    }

    // ---- a6: the suppressor's row against its blueprint and mesh ----
    const suppressors::Fitted* fitted = suppressors::On(17991);
    {
        const std::vector<std::string> blueprint = Lines(dir + "\\gamedata\\AKS74u.txt");
        if (blueprint.empty()) {
            Skip("a6 the suppressor against the AKS-74u's blueprint: no build\\gamedata\\AKS74u.txt");
        } else {
            float socket[3] = {}, effect[3] = {};
            const std::vector<std::string> object = InstanceLines(blueprint, "WeaponRegularSocketObjectData A2C27F50");
            const bool mesh = std::any_of(object.begin(), object.end(), [](const std::string& l) {
                return l.rfind("Asset1p weapons/accessories/soundsupressor/sound_supressor_1p_Mesh", 0) == 0;
            });
            const bool haveSocket = Vec3After(object, "Transform::LinearTransform", "trans::Vec3", socket);
            const std::vector<std::string> effects = InstanceLines(blueprint, "WeaponFiringEffectsModifier 979A597C");
            const bool haveEffect = Vec3After(effects, "FX_Muzz_Generic_Silencer_1P", "Offset::Vec3", effect);
            std::snprintf(what, sizeof(what),
                          "a6 the AKS-74u's suppressor (suppressors.h) its blueprint's: socket A2C27F50 (%.7f %.7f %.7f) naming sound_supressor_1p_Mesh (%d), its silencer's "
                          "muzzle effect at (%.7f %.7f %.7f); the row's socket (%.7f %.7f %.7f), muzzle (%.7f %.7f %.7f)",
                          socket[0], socket[1], socket[2], mesh, effect[0], effect[1], effect[2], fitted ? fitted->socket[0] : 0.0f, fitted ? fitted->socket[1] : 0.0f,
                          fitted ? fitted->socket[2] : 0.0f, fitted ? fitted->muzzle[0] : 0.0f, fitted ? fitted->muzzle[1] : 0.0f, fitted ? fitted->muzzle[2] : 0.0f);
            bool same = fitted && mesh && haveSocket && haveEffect;
            for (int k = 0; same && k < 3; ++k)
                same = std::fabs(socket[k] - fitted->socket[k]) < 1e-6f && std::fabs(effect[k] - fitted->muzzle[k]) < 1e-6f;
            Check(same, what);
        }
        std::vector<Vertex> tube;
        if (!LoadDump(dir + "\\survey\\up1202\\mesh_282_0_", 282, 0, 24, tube)) {
            Skip("a6 the suppressor against its mesh: no build\\survey\\up1202\\mesh_282_0_* (the run's dumpown of 2026-12-02)");
        } else {
            float lo[3] = {1, 1, 1}, hi[3] = {-1, -1, -1}, most = 0.0f;
            for (const Vertex& v : tube)
                for (int k = 0; k < 3; ++k)
                    lo[k] = std::min(lo[k], v.at[k]), hi[k] = std::max(hi[k], v.at[k]);
            for (const Vertex& v : tube)
                most = std::max(most, std::hypot(v.at[0] - 0.5f * (lo[0] + hi[0]), v.at[1] - 0.5f * (lo[1] + hi[1])));
            std::snprintf(what, sizeof(what),
                          "a6 its mesh (the run's 282/0): a tube round (%.4f %.4f), %.4f in radius (the row's %.4f), from z %.4f to %.4f (the row's length %.4f): its front "
                          "on the frame at %.4f, %.1f cm past the bare muzzle (%.3f)",
                          0.5f * (lo[0] + hi[0]), 0.5f * (lo[1] + hi[1]), most, suppressors::kRadius, lo[2], hi[2], suppressors::kLength,
                          fitted ? fitted->socket[2] + hi[2] : 0.0f, fitted ? (fitted->socket[2] + hi[2] - fitted->bareMuzzle[2]) * 100.0f : 0.0f,
                          fitted ? fitted->bareMuzzle[2] : 0.0f);
            Check(fitted && std::fabs(0.5f * (lo[0] + hi[0])) < 2e-4f && std::fabs(0.5f * (lo[1] + hi[1])) < 2e-4f && std::fabs(most - suppressors::kRadius) < 2e-4f &&
                      std::fabs(lo[2]) < 1e-4f && std::fabs(hi[2] - suppressors::kLength) < 2e-4f,
                  what);
        }
        // The run's own measures of it (unzoomed: the frame's line in millimetres, the game's sway between them): its bone 0 at (-0.0025 0.0175 0.6532), its
        // front face 0.8495, the suppressed muzzle 13.9 cm past the bare one.
        const float measured[3] = {-0.0025f, 0.0175f, 0.6532f};
        float off = 0.0f;
        for (int k = 0; fitted && k < 3; ++k)
            off = std::max(off, std::fabs(measured[k] - fitted->socket[k]));
        std::snprintf(what, sizeof(what), "a6 the run's measured bone 0 within %.1f mm of the socket; its front face 0.8495 against %.4f; the muzzle %.1f cm past the bare one",
                      off * 1000.0f, fitted ? fitted->socket[2] + suppressors::kLength : 0.0f, fitted ? (fitted->muzzle[2] - fitted->bareMuzzle[2]) * 100.0f : 0.0f);
        Check(fitted && off < 0.003f && std::fabs(fitted->socket[2] + suppressors::kLength - 0.8495f) < 0.0005f && fitted->muzzle[2] - fitted->bareMuzzle[2] > 0.13f, what);
        const int row = Count(skin, "{17991, 2, -0.42f, {0.0f, 0.0783f, 0.710f}, {0.0f, 0.018f, 0.710f},");
        Check(row == 1 && fitted && fitted->bareMuzzle[1] == 0.018f && fitted->bareMuzzle[2] == 0.710f,
              "a6 its bare muzzle the AKS-74u's own row's (skin.cpp's kHeldKinds: (0 0.018 0.710), its irons' line y 0.0783 there)");
        Check(!suppressors::On(23064) && !suppressors::On(0) && suppressors::IsDraw(282, 0, 0) && suppressors::IsDraw(282, 282, 0) && !suppressors::IsDraw(282, 0, 1) &&
                  !suppressors::IsDraw(2058, 0, 0),
              "a6 a row a gun (none on the G3A3, none for no gun); its draw the suppressor's colour or depth pass alone, from base 0");
    }

    // ---- a7: the bullets' start with it ----
    if (fitted) {
        const float irons[3] = {0.0f, 0.0783f, 0.710f};
        float with[3], without[3];
        suppressors::SightsAt(irons, -0.42f, fitted, with);
        suppressors::SightsAt(irons, -0.42f, nullptr, without);
        const float expect = 0.0783f + (fitted->muzzle[2] - 0.710f) * std::tan(Rad(0.42f));
        std::snprintf(what, sizeof(what), "a7 the irons' line carried on to the suppressor's front: (%.5f %.5f %.4f) (expected y %.5f); without it as it is (%.4f %.4f %.3f)",
                      with[0], with[1], with[2], expect, without[0], without[1], without[2]);
        Check(std::fabs(with[1] - expect) < 1e-6f && with[2] == fitted->muzzle[2] && without[0] == irons[0] && without[1] == irons[1] && without[2] == irons[2], what);
        if (kobra) {
            const float glass[3] = {0.0f, 0.0689186f + 0.0405f, 0.3130127f + 0.064f};
            float sights[3], start[3];
            suppressors::SightsAt(irons, sightlines::Up(*kobra), fitted, sights);
            aimrules::HeldShotLine(sights, sightlines::Up(*kobra), glass, start);
            std::snprintf(what, sizeof(what), "a7 with the Kobra's line too: the bullets start at z %.4f, y %.5f, the measured line's %.5f there", start[2], start[1],
                          sightlines::HeightAt(*kobra, start[2]));
            Check(start[2] == fitted->muzzle[2] && std::fabs(start[1] - sightlines::HeightAt(*kobra, start[2])) < 0.001f, what);
        }
    }

    // ---- a8: its corners ----
    if (fitted) {
        float corners[suppressors::kCorners][3];
        suppressors::Corners(*fitted, corners);
        float lo[3] = {1, 1, 1}, hi[3] = {-1, -1, -1};
        for (const auto& p : corners)
            for (int k = 0; k < 3; ++k)
                lo[k] = std::min(lo[k], p[k]), hi[k] = std::max(hi[k], p[k]);
        std::snprintf(what, sizeof(what), "a8 its tube's corners: x %.4f to %.4f, y %.4f to %.4f, z %.4f to %.4f (the hull's front %.1f cm past the bare muzzle)", lo[0], hi[0],
                      lo[1], hi[1], lo[2], hi[2], (hi[2] - fitted->bareMuzzle[2]) * 100.0f);
        bool backThenFront = true;
        for (int i = 0; i < suppressors::kCorners; ++i)
            backThenFront = backThenFront && corners[i][2] == (i < suppressors::kCorners / 2 ? lo[2] : hi[2]) && suppressors::Inside(*fitted, corners[i]);
        Check(std::fabs(lo[0] + suppressors::kRadius) < 1e-6f && std::fabs(hi[0] - suppressors::kRadius) < 1e-6f &&
                  std::fabs(lo[1] - (fitted->socket[1] - suppressors::kRadius)) < 1e-6f && std::fabs(hi[1] - (fitted->socket[1] + suppressors::kRadius)) < 1e-6f &&
                  lo[2] == fitted->socket[2] && std::fabs(hi[2] - (fitted->socket[2] + suppressors::kLength)) < 1e-6f && backThenFront,
              what);

        // The AKS-74u's hull with the suppressor and its Kobra, as hands.cpp makes the held gun's (the gun's fitted hull, gunbodies.h; the Kobra's kAttach
        // points where its socket puts them, the blueprint's 6A8E294B (0 0.0689186 0.3130127), unturned).
        const gunbodies::Body* body = gunbodies::For("aks74u");
        const gunbodies::Attach* sight = gunbodies::AttachFor(6492, 210, 0);
        if (!body || !body->spec || !body->spec->hull || !sight || sight->points != 8) {
            Check(false, "a8 the AKS-74u's fitted body and the Kobra's kAttach row in gunbodies.h");
        } else {
            const float kobraAt[3] = {0.0f, 0.0689186f, 0.3130127f};
            float onGun[8][3];
            for (int p = 0; p < 8; ++p)
                for (int k = 0; k < 3; ++k)
                    onGun[p][k] = sight->point[p][k] + kobraAt[k];
            float hull[bodyfit::kMostHull][3], before[bodyfit::kMostHull][3], alone[bodyfit::kMostHull][3], review[16][3];
            const int n = suppressors::HullWith(*fitted, body->spec->hull, body->spec->hullPoints, body->restFrom, onGun, 8, hull);
            const int nAlone = suppressors::HullWith(*fitted, body->spec->hull, body->spec->hullPoints, body->restFrom, nullptr, 0, alone);
            std::memcpy(review, onGun, sizeof(onGun));  // (the review's case: the Kobra's points first, then the tube's eight, all through WithExtra)
            std::memcpy(review + 8, corners, sizeof(corners));
            const int nBefore = bodyfit::WithExtra(body->spec->hull, body->spec->hullPoints, body->restFrom, review, 16, before);
            const auto has = [](const float (*set)[3], int count, const float* p) {
                for (int i = 0; i < count; ++i)
                    if (set[i][0] == p[0] && set[i][1] == p[1] && set[i][2] == p[2])
                        return true;
                return false;
            };
            const auto front = [](const float (*set)[3], int count) {
                float most = -1.0f;
                for (int i = 0; i < count; ++i)
                    most = std::max(most, set[i][2]);
                return most;
            };
            int frontIn = 0, kobraIn = 0, gunInside = 0;
            for (int i = suppressors::kCorners / 2; i < suppressors::kCorners; ++i)
                frontIn += has(hull, n, corners[i]) ? 1 : 0;
            for (const auto& p : onGun)
                kobraIn += has(hull, n, p) ? 1 : 0;
            for (int i = 0; i < body->spec->hullPoints; ++i)
                gunInside += suppressors::Inside(*fitted, body->spec->hull[i]) ? 1 : 0;
            // How far short of everything it should reach each hull is, the worst of 4000 ways round (a contact is a hull point: loose's Support).
            const auto support = [](const float (*set)[3], int count, const float* d) {
                float most = -1e9f;
                for (int i = 0; i < count; ++i)
                    most = std::max(most, set[i][0] * d[0] + set[i][1] * d[1] + set[i][2] * d[2]);
                return most;
            };
            float short1 = 0.0f, shortAlone = 0.0f, shortBefore = 0.0f;
            for (int s = 0; s < 4000; ++s) {
                const float z = 1.0f - 2.0f * (s + 0.5f) / 4000.0f, r = std::sqrt(std::max(0.0f, 1.0f - z * z)), a = s * 2.39996323f;
                const float d[3] = {r * std::cos(a), r * std::sin(a), z};
                const float wanted = std::max({support(body->spec->hull, body->spec->hullPoints, d), support(corners, suppressors::kCorners, d)});
                short1 = std::max(short1, std::max(wanted, support(onGun, 8, d)) - support(hull, n, d));
                shortAlone = std::max(shortAlone, wanted - support(alone, nAlone, d));
                shortBefore = std::max(shortBefore, std::max(wanted, support(onGun, 8, d)) - support(before, nBefore, d));
            }
            std::snprintf(what, sizeof(what),
                          "a8 the AKS-74u's hull with the suppressor and its Kobra (HullWith): %d points (loose's at most %d), its front z %.4f, the tube's front face %d of "
                          "4 in, the Kobra's points %d of 8, the gun's %d points inside the tube left out; %.2f mm short of the gun's, the Kobra's and the tube's points "
                          "the worst way; with the suppressor alone %d points, %.2f mm short; the review's way (WithExtra, the Kobra first) its front z %.4f, %.1f mm "
                          "short",
                          n, bodyfit::kMostHull, front(hull, n), frontIn, kobraIn, gunInside, short1 * 1000.0f, nAlone, shortAlone * 1000.0f, front(before, nBefore),
                          shortBefore * 1000.0f);
            Check(n <= bodyfit::kMostHull && bodyfit::kMostHull == 22 && front(hull, n) >= fitted->socket[2] + suppressors::kLength - 1e-6f && frontIn == 4 &&
                      kobraIn == 8 && gunInside == 2 && short1 < 1e-4f && nAlone <= bodyfit::kMostHull && shortAlone < 1e-4f &&
                      front(before, nBefore) < fitted->bareMuzzle[2] + 0.001f && shortBefore > 0.13f,
                  what);
        }
    }

    // ---- a9: skin.cpp, the suppressor ----
    if (!ownSources) {
        skinSkip("a9");
    } else {
        const int startsOff = Count(skin, "std::atomic<bool> g_suppressorOn{false};"), word = Count(skin, "std::strstr(line, \"suppressor\")"),
                  set = Count(skin, "g_suppressorOn.exchange(suppressorOn != 0)"),
                  gated = Count(skin, "if (!kind.bodyIndices || !g_suppressorOn.load(std::memory_order_relaxed) || g_suppressorKind != kind.bodyIndices || !g_suppressorFrame ||"),
                  seen = Count(skin, "if (!colour && !depth && kind.bodyIndices && suppressors::IsDraw(count, start, base) && suppressors::On(kind.bodyIndices)) {"),
                  muzzle = Count(skin, "const float* heldMuzzle = HeldMuzzle(HeldKindNow(), g_frameSerial.load(std::memory_order_relaxed));"),
                  muzzleUse = Count(skin, "held ? heldMuzzle[1] :") + Count(skin, "held ? heldMuzzle[2] :"),
                  sights = Count(skin, "HeldSightsAtMuzzle(kind, heldUp, frameNow, sightsAt);") + Count(skin, "HeldSightsAtMuzzle(kind, out.up, frameNow, sightsAt);"),
                  shot = Count(skin, "aimrules::HeldShotLine(sightsAt, heldUp, glassSight >= 0 ? g_glassSeen[glassSight].onFrame : nullptr, shotLine);") +
                         Count(skin, "aimrules::HeldShotLine(sightsAt, out.up, glass, out.line);"),
                  hull = Count(skin, "if (const suppressors::Fitted* s = HeldSuppressor(HeldKindNow(), frameNow)) {"),
                  forget = Count(skin, "g_suppressorFrame = 0, g_suppressorKind = 0;"), oldMuzzle = Count(skin, "HeldKindNow().muzzle[");
        std::snprintf(what, sizeof(what),
                      "a9 skin.cpp: weapon.txt \"suppressor\" off at the start (%d), read (%d), set and said (%d); the fitted suppressor only with it, on its own gun, drawn "
                      "within 2 frames (%d), its draw seen with the gun (%d), forgotten at a change of gun (%d); the flash and smoke's muzzle by it (%d, used %d; the row's "
                      "read directly %d), the bullets' and recoil's line to its front (%d, %d), its row for the hull (%d)",
                      startsOff, word, set, gated, seen, forget, muzzle, muzzleUse, oldMuzzle, sights, shot, hull);
        Check(startsOff == 1 && word == 1 && set == 1 && gated == 1 && seen == 1 && forget == 1 && muzzle == 1 && muzzleUse == 2 && oldMuzzle == 0 && sights == 2 &&
                  shot == 2 && hull == 1,
              what);
        // Its tube in the hull by HullWith, never among the attachments' points (so never the box's): skin.cpp hands its row over, hands.cpp makes the hull.
        // (Asked for a body of a gun's 22 points at most, as every gun's is: the Javelin's own 64-point hull, bodyfit::kMostHullLauncher, is never merged.)
        const int given = Count(skin, "*tube = s;"), noCorners = Count(skin, "suppressors::Corners(*s, corners);"),
                  asked = Count(hands, "const int n = in.held && b->spec->hullPoints <= bodyfit::kMostHull ? skin::AttachmentsOnGun(points, "
                                       "static_cast<int>(std::size(points)), set, &tube) : 0;"),
                  alone = Count(hands, "if ((n > 0 || tube) && n <= static_cast<int>(std::size(points)) && gunprofile::FiniteAll(&points[0][0], n * 3)) {"),
                  made = Count(hands, ": tube ? suppressors::HullWith(*tube, b->spec->hull, b->spec->hullPoints, restFrom, points, n, g_attachedHull)"),
                  box = Count(hands, "for (int j = 0; j < n; ++j)  // (the sights' points: a suppressor's tube is never the box's, above)");
        std::snprintf(what, sizeof(what),
                      "a9 the tube's hull: skin.cpp hands its row over (%d), its corners no longer among the attachments' points (%d); hands.cpp asks for it (%d), makes a "
                      "hull with it alone too (%d), by HullWith (%d), the box grown by the sights' points only (%d)",
                      given, noCorners, asked, alone, made, box);
        Check(given == 1 && noCorners == 0 && asked == 1 && alone == 1 && made == 1 && box == 1, what);
        // a12: let go of upside down it rolls off its sight onto its side (loose::Spec::tipBack: loosetest b1), only with the fitted tube (weapon.txt
        // suppressor 1; the session of 2026-12-02 found it lying on its Kobra, both ends in the air). (A tree from before it: nothing to check.)
        if (Lines(src + "\\loose.h").empty() || Count(Lines(src + "\\loose.h"), "    bool tipBack = false;") == 0) {
            Skip("a12 hands.cpp's tipBack: src\\loose.h has no Spec::tipBack (a tree from before it)");
        } else {
            const int tipBack = Count(hands, "g_attachedBody.tipBack = tube != nullptr;"), anyOther = Count(hands, "tipBack = true");
            std::snprintf(what, sizeof(what), "a12 hands.cpp: the held gun's body rolls off its back only with a fitted suppressor (%d), nowhere else set (%d)",
                          tipBack, anyOther);
            Check(tipBack == 1 && anyOther == 0, what);
        }
    }

    // ---- a10: the light (research only) ----
    {
        const std::vector<std::string> blueprint = Lines(dir + "\\gamedata\\AKS74u.txt");
        if (blueprint.empty()) {
            Skip("a10 the light's entity on the AKS-74u's blueprint: no build\\gamedata\\AKS74u.txt");
        } else {
            float light[3] = {};
            const std::vector<std::string> object = InstanceLines(blueprint, "WeaponRegularSocketObjectData 3A452D22");
            const bool entity = std::any_of(object.begin(), object.end(), [](const std::string& l) {
                return l.rfind("Asset1p Weapons/Accessories/Flashlight/Flashlight_1p", 0) == 0;
            });
            const bool have = Vec3After(object, "Transform::LinearTransform", "trans::Vec3", light);
            // The run's lens: a disc at z 0.654-0.657, its middle about (0.031 0.037), 1.4 cm in radius.
            const float lens[3] = {0.031f, 0.037f, 0.6555f};
            const float apart = std::sqrt((light[0] - lens[0]) * (light[0] - lens[0]) + (light[1] - lens[1]) * (light[1] - lens[1]) + (light[2] - lens[2]) * (light[2] - lens[2]));
            std::snprintf(what, sizeof(what),
                          "a10 the game's own light (Flashlight_1p, %d) on the AKS-74u's socket 3A452D22 at (%.4f %.4f %.4f), %.1f mm from the lens the run measured: the "
                          "light starts at the drawn lens on the game's own gun (moved with the gun drawn in the hand it would start there too)",
                          entity, light[0], light[1], light[2], apart * 1000.0f);
            Check(entity && have && apart < 0.004f, what);
        }
    }

    // ---- a11: K1's way back (weapon.txt "kobrafov 15") ----
    {
        // scopemarks.h's kKobraBright before 2026-12-02 (baked at 7.596, FOV 15; reach 0.0284), each vertex's x y as the file had them.
        constexpr float kOld[][2] = {{-0.00306f, -0.00005f}, {-0.02821f, 0.00293f}, {-0.00306f, 0.00293f}, {-0.02821f, 0.00293f}, {-0.00306f, -0.00005f},
                                     {-0.02821f, -0.00005f}, {0.02839f, -0.00005f},  {0.00323f, 0.00293f},  {0.02839f, 0.00293f},  {0.02839f, -0.00005f},
                                     {0.00323f, -0.00005f},  {0.00323f, 0.00293f},  {-0.00144f, -0.00284f}, {0.00144f, -0.02416f}, {-0.00144f, -0.02416f},
                                     {0.00144f, -0.02416f},  {-0.00144f, -0.00284f}, {0.00144f, -0.00284f}};
        float off = 0.0f;
        bool same = std::size(kOld) == kobrafov::kBeforeBright.size() && kobrafov::kBeforeMarks.brightCount == static_cast<int>(std::size(kOld)) &&
                    kobrafov::kBeforeMarks.bright == kobrafov::kBeforeBright.data() && !kobrafov::kBeforeMarks.dark &&
                    kobrafov::kBeforeMarks.color[0] == 1.0f && kobrafov::kBeforeMarks.color[1] == 0.0f && kobrafov::kBeforeMarks.color[2] == 0.0f;
        for (size_t i = 0; same && i < std::size(kOld); ++i) {
            off = std::max({off, std::fabs(kobrafov::kBeforeBright[i].x - kOld[i][0]), std::fabs(kobrafov::kBeforeBright[i].y - kOld[i][1])});
            same = kobrafov::kBeforeBright[i].u == scopemarks::kKobraBright[i].u && kobrafov::kBeforeBright[i].v == scopemarks::kKobraBright[i].v;
        }
        std::snprintf(what, sizeof(what),
                      "a11 K1's way back (kobrafov.h): the Kobra's marks at FOV 15 made from today's (FOV 18) times %.5f: %.2e of slope at most from the old file's, "
                      "reach %.5f (the old 0.0284), today's %.4f (%.1f %% smaller)",
                      kobrafov::kScale, off, kobrafov::kBeforeMarks.reach, scopemarks::kKobra.reach, (1.0f - scopemarks::kKobra.reach / kobrafov::kBeforeMarks.reach) * 100.0f);
        Check(same && off < 1.2e-5f && std::fabs(kobrafov::kBeforeMarks.reach - 0.0284f) < 1.2e-4f && std::fabs(kobrafov::kScale - 7.596f / 6.314f) < 1e-6f, what);
        if (!ownSources) {
            skinSkip("a11");
        } else {
            const int startsOff = Count(skin, "std::atomic<bool> g_kobraFov15{false};"), word = Count(skin, "std::strstr(line, \"kobrafov\")"),
                      againGame = Count(skin, "int kobraFov = 18;"), set = Count(skin, "g_kobraFov15.exchange(kobraFov == 15)"),
                      gated = Count(skin, "if (s.marks == &scopemarks::kKobra && g_kobraFov15.load(std::memory_order_relaxed))"),
                      given = Count(skin, "return &kobrafov::kBeforeMarks;");
            // In SightMarks a measured line's marks come first ("kobraline 1" keeps its own), then the word.
            int lineAt = -1, wordAt = -1;
            for (size_t i = 0; i < skin.size(); ++i) {
                if (skin[i].find("if (const sightlines::Line* line = MeasuredLine(s, gunBody))") != std::string::npos)
                    lineAt = static_cast<int>(i);
                if (skin[i].find("if (s.marks == &scopemarks::kKobra && g_kobraFov15.load(std::memory_order_relaxed))") != std::string::npos)
                    wordAt = static_cast<int>(i);
            }
            std::snprintf(what, sizeof(what),
                          "a11 skin.cpp: weapon.txt \"kobrafov\" off at the start (%d), read (%d), the game's 18 again with its line gone (%d), set and said (%d); the old "
                          "marks only with it, for the generic Kobra row (%d, %d), after a measured line's (line %d, then %d)",
                          startsOff, word, againGame, set, gated, given, lineAt + 1, wordAt + 1);
            Check(startsOff == 1 && word == 1 && againGame == 1 && set == 1 && gated == 1 && given == 1 && lineAt >= 0 && wordAt == lineAt + 2, what);
        }
    }

    std::printf("%d checks, %d failed, %d skipped\n", g_checks, g_failed, g_skipped);
    return g_failed;
}
