// The fitted hands drawn whole, against what they hold, without the game. The owner, 2026-12-09, after the left glove posed as the right one is
// (src/leftlike.h, weapon.txt "leftlikeright"): "Well this new hand has to be the default now". Since then every glove, left and right, is drawn at the
// glove's own width with its fingers whole, and every hand table that was fitted on the old left glove (its palm 1.15 across, its fingers slimmed to
// 0.88 of their width: tools/leftliketest.cpp's kWidenedToday, 25 of them) is drawn through handpose::SkinTable, without the widening it was made with:
// each bone rigid, each finger at its whole width, each knuckle where the unwidened palm has it. Here each of them, as fitted and as drawn whole, is put
// on what it holds (the gun's own mesh and its collision shape, the shotgun's shell, the grenade launcher's round, the launcher's case) and each finger's
// deepest point measured, either hand where that hand draws it:
//   made    the deepest any vertex of the finger (or the palm, without its cuff) goes into what it holds as fitted (mm; negative in, positive clear)
//   whole   the same drawn whole (SkinTable), as the game draws it now
//   sink    how much further in it goes whole than as fitted (only what is in counts: a finger 3 mm clear that comes to 1 mm clear sank nothing)
// A finger that sinks more than 1 mm is to be fitted again at the glove's own width with its fingers whole (its own fitter); the rest are drawn as they
// are. What each holds, in the gun's model space (x left, y up, z to the muzzle) as the tables were fitted there:
//   a gun's magazine or lever  the gun's collision shape (build\guns\<gun>.bin: the gun without its moving parts, as hands.cpp keeps the hands out of
//                              it) and those parts themselves (its magazine, its lever, its box: the bones the shape leaves out, src/shaperecipes.h)
//                              from the gun's mesh dump as a distance field of 1 mm cells, as tools/magfit.cpp measures the part it fits on; the
//                              fit's own numbers beside (its header's first line: the part alone, its segments without the joint before them) to
//                              show the measure is the fit's
//   the belt's pinch           the thumb's and the index's last parts: how far apart (a belt link is held between them)
//   the shell, the round       their own outline (each one's mesh turned about its own line, as tools/basegrip.cpp fitted them)
//   the launcher's case        a cylinder of 44.5 mm about its line, as tools/rocketfit.cpp fitted it
// The right hand: where it draws the table (handmag.cpp: a magazine, a handle on the gun's middle; the belt's pinch, the shell and the round, all
// flipped onto it with handpose::LeftToRight), the glove's mirror image on the gun mirrored about the part's middle (the hold as handmag::HoldFor
// mirrors it); a lever off the gun's middle is a fist in the right hand, no table. An object round its own line (the shell, the round) is the same for
// it as for the left, the mirror image of the same grip.
// Since the lanes of 2026-12-09 merged into int-1209, their tables too, fitted on the old glove that day: the AS Val's magazine and its two levers
// (lane-asval-1209: src/magposes/asval.h and asval_lever.h rigid, drawn as fitted; asval_lever_under.h widened), on the gun as the rest, and every
// gun's magazine held by its base (lane-magbase-1209: src/magposes/<gun>_base.h, all twelve widened; fitted again that evening at the glove's own
// width standing on the palm by its floor plate, the AS Val's with them, lane-asvalmag-1209: rigid), on its magazine as tools/magfit.cpp
// base and tools/magbasetest.cpp load it (its draw seated on the gun's frame, its other draws added: an AK's ribs, the Mk11's sleeve, the Saiga's
// shells) and on the gun's own shape (a hand taking the seated one out by its base), the right's the left's mirrored about the magazine's middle
// (handmag::MirrorHold). The knife's and the machete's hands (src/kniferows.h) are the game's own, recorded and made rigid: drawn as recorded, nothing
// to measure here (tools/leftliketest.cpp l9 holds them rigid). Comrades' street guns (lane-streetguns-1209, merged after the refit): the F2000's,
// the SG 553's, the G36C's and the P90's magazines and levers, fitted on their lane at the glove's own width with the fingers whole, so rigid (made
// and whole the same), measured on their guns as the rest, from dumps of the game's own files (gamesounds --mesh) posed at their rows' rests
// (<gun>test --rest), as their fits were made on; their shapes made as the mod makes them (shaperecipes.h's rows).
// Usage: wholefit <dump folder>   (the gloves' mesh dump, each gun's, the shell's and the round's, and guns\<gun>.bin; read only, nothing written. A
// gun's shape that isn't there yet, the AS Val's on a PC that never held it, is made by build\gunshape.exe as the mod makes it, shaperecipes.h's
// arguments: "gunshape <dump folder> guns\asval.bin 0.003 15012 1 0,3", into a copy of the folder)
// The exit code is the number of tables with a finger that sinks more than 1 mm (each said).
// Since the same day's refits (tools/refit.h, each fitter's "refit": every table here that sank more than 1 mm drawn whole, and the 13 the lanes
// fitted on the old glove, fitted again at the glove's own width with the fingers whole, from the table as fitted, by the least bend at the joints that
// puts no part more than 1 mm further in than as fitted, each part that touched touching) those are rigid: made and whole the same, each header's
// note gives its numbers against the table as fitted on the old glove. The 13 still widened sink 1 mm or less drawn whole.

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "../src/f2000rows.h"  // (the street guns' tables come with their rows' headers: lane-streetguns-1209)
#include "../src/g36crows.h"
#include "../src/gunshape.h"
#include "../src/handpose.h"
#include "../src/m320carry.h"
#include "../src/magposes.h"
#include "../src/p90rows.h"
#include "../src/rocketposes.h"
#include "../src/sg553rows.h"
#include "../src/shellposes.h"
#include "magbase.h"
#include "meshdump.h"

namespace {

using meshdump::Apply;
constexpr int kBones = handpose::kBones;
using Table = float[kBones][12];
const char* const kPartName[6] = {"palm", "thumb", "index", "middle", "ring", "little"};
constexpr int8_t kDepth[kBones] = {0, 0, 3, 3, 0, 0, 0, 1, 0, 1, 3, 1, 0, 1, 0, 3, 2, 2, 1, 2, 2, 2, 3};  // (magfit.cpp's: each bone's joints from the palm)
constexpr float kSinkMost = 1.0f;  // mm: a finger further in than this drawn whole than as fitted is to be fitted again

void Compose(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        out[i * 4 + 3] += a[i * 4 + 3];
    }
}

void InvertRigid(const float* m, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        out[i * 4 + 3] = -(out[i * 4] * m[3] + out[i * 4 + 1] * m[7] + out[i * 4 + 2] * m[11]);
}

// ---- The left glove: its vertices by part (0 the palm without the cuff, 1-5 the thumb to the little finger), and each finger's segments as magfit.cpp
// has them (without the vertices by the joint before them, which a bend pinches in) ----
std::vector<meshdump::GloveVertex> g_glove;
std::vector<int> g_part[6];
std::vector<int> g_seg[5][4];

bool LoadGloveParts(const std::string& dir) {
    std::vector<int> tris;
    if (!meshdump::LoadGlove(dir, g_glove, tris))
        return false;
    float joints[5][4][3];
    handpose::Joints(joints);
    for (size_t i = 0; i < g_glove.size(); ++i) {
        const meshdump::GloveVertex& v = g_glove[i];
        int best = 0;
        for (int s = 1; s < 4; ++s)
            if (v.weight[s] > v.weight[best])
                best = s;
        const int b = v.bone[best];
        if (b >= kBones || v.finger < -1)
            continue;
        if (v.finger == -1) {
            if (b != 0 && b != 4 && b != 5)
                g_part[0].push_back(static_cast<int>(i));
            continue;
        }
        const int f = v.finger;
        g_part[f + 1].push_back(static_cast<int>(i));
        if (kDepth[b] >= 1) {
            const float* j0 = joints[f][kDepth[b] - 1];
            const float* j1 = joints[f][kDepth[b]];
            const float length = std::sqrt((j1[0] - j0[0]) * (j1[0] - j0[0]) + (j1[1] - j0[1]) * (j1[1] - j0[1]) + (j1[2] - j0[2]) * (j1[2] - j0[2]));
            const float margin = kDepth[b] >= 2 ? length * 0.35f : f == 0 ? 0.025f : 0.018f;
            const float dx = v.pos[0] - j0[0], dy = v.pos[1] - j0[1], dz = v.pos[2] - j0[2];
            if (std::sqrt(dx * dx + dy * dy + dz * dz) > margin)
                g_seg[f][kDepth[b]].push_back(static_cast<int>(i));
        }
    }
    return !g_part[0].empty();
}

// A vertex posed by a table's bones (bind space -> the glove's), then put on what's held by place.
void PoseVertex(int i, const float (*bones)[12], const float* place, float* out) {
    const meshdump::GloveVertex& v = g_glove[static_cast<size_t>(i)];
    float sum[3] = {};
    for (int s = 0; s < 4; ++s) {
        if (v.weight[s] <= 0.0f || v.bone[s] >= kBones)
            continue;
        float p[3];
        Apply(bones[v.bone[s]], v.pos, p);
        for (int k = 0; k < 3; ++k)
            sum[k] += v.weight[s] * p[k];
    }
    Apply(place, sum, out);
}

// ---- What's held: a distance from a point there (metres, negative in it) ----
struct Field {
    meshdump::Solid solid;
    std::vector<float> distance;
    bool made = false;
    float At(const float* p) const {
        int x, y, z;
        if (!made || !solid.Cell(p, x, y, z))
            return 0.05f;
        return distance[solid.At(x, y, z)];
    }
};

// The parts of a gun's draw (bones by number, "1,3") as a field of 1 mm cells with 3 cm of air round them (every triangle of theirs: each a whole piece,
// so the air's flood from the grid's faces finds their insides).
bool PartsField(const std::string& dir, int count, int start, int frame, const char* parts, Field& field, float* lo, float* hi) {
    meshdump::Mesh gun;
    if (!meshdump::LoadDraw(dir, count, frame, {}, gun, -1, 0, start))
        return false;
    std::vector<int> wanted;
    for (const char* c = parts; *c;) {
        wanted.push_back(std::atoi(c));
        while (*c && *c != ',')
            ++c;
        if (*c == ',')
            ++c;
    }
    meshdump::Mesh mesh;
    mesh.pos = gun.pos;
    mesh.part = gun.part;
    for (int k = 0; k < 3; ++k)
        lo[k] = 1e9f, hi[k] = -1e9f;
    for (size_t t = 0; t + 2 < gun.tris.size(); t += 3) {
        if (std::find(wanted.begin(), wanted.end(), gun.part[gun.tris[t]]) == wanted.end())
            continue;
        for (int c = 0; c < 3; ++c) {
            mesh.tris.push_back(gun.tris[t + c]);
            for (int k = 0; k < 3; ++k)
                lo[k] = std::min(lo[k], gun.pos[gun.tris[t + c] * 3 + k]), hi[k] = std::max(hi[k], gun.pos[gun.tris[t + c] * 3 + k]);
        }
    }
    if (mesh.tris.empty())
        return false;
    float from[3], to[3];
    for (int k = 0; k < 3; ++k)
        from[k] = lo[k] - 0.03f, to[k] = hi[k] + 0.03f;
    field.solid.Build(mesh, from, to, 0.001f, -1);
    field.distance = meshdump::DistanceField(field.solid);
    field.made = true;
    return true;
}

// The magazine held by its base (src/magposes/<gun>_base.h): its draw and its other draws on the gun's frame, as tools/magfit.cpp base was given them
// (docs/research/mag-base-grip.md has each gun's line) and tools/magbasetest.cpp reads them.
struct BaseTable {
    const char* name;
    const float (*fingers)[12];
    const float* hold;
    const char* file;   // its header in src\magposes
    const char* gun;    // build\guns\<gun>.bin
    const char* draw;   // magfit's colour indices: <count>[@<start>]
    const char* frame;  // its frame bone; <bone>@<count>@<start>: a magazine drawn apart (the Saiga's), its bone on that draw's frame bone
    int magBone;
    const char* adds;   // its other draws, as magfit's command line has them ("add ...")
    float middle;       // the magazine's middle's x (handmag::PartMiddle: grab's x): the right's hold its mirror about it (handmag::MirrorHold)
};

// The magazine on the gun's frame, as tools/magfit.cpp base loads it (tools/magbasetest.cpp's LoadMagazine, the same steps).
bool LoadBaseMagazine(const std::string& dir, const BaseTable& b, meshdump::Mesh& mesh) {
    int count = 0, start = 0;
    meshdump::ParseDraw(b.draw, count, start);
    const int frame = std::atoi(b.frame);
    float partOnFrame[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    const bool apart = std::strchr(b.frame, '@') != nullptr;
    if (apart) {
        int gunCount = 0, gunStart = 0;
        meshdump::ParseDraw(std::strchr(b.frame, '@') + 1, gunCount, gunStart);
        const auto own = meshdump::ReadAll(dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_bones.bin");
        const auto gun = meshdump::ReadAll(dir + "\\mesh_" + std::to_string(gunCount) + "_" + std::to_string(gunStart) + "_bones.bin");
        if (own.size() < 48u * (b.magBone + 1) || gun.size() < 48u * (frame + 1))
            return false;
        float inverse[12];
        magbase::Invert(reinterpret_cast<const float*>(gun.data()) + frame * 12, inverse);
        magbase::Compose(inverse, reinterpret_cast<const float*>(own.data()) + b.magBone * 12, partOnFrame);
    }
    if (!meshdump::LoadDraw(dir, count, apart ? b.magBone : frame, {}, mesh, b.magBone, 0, start))
        return false;
    std::vector<std::string> words;
    for (const char* p = b.adds; *p;) {
        while (*p == ' ')
            ++p;
        const char* end = p;
        while (*end && *end != ' ')
            ++end;
        if (end > p)
            words.emplace_back(p, end);
        p = end;
    }
    std::vector<char*> argv;
    for (std::string& w : words)
        argv.push_back(w.data());
    const int argc = static_cast<int>(argv.size());
    for (int i = 0; i < argc; ++i) {
        magbase::Piece piece;
        int used = 0;
        if (!magbase::ParsePiece(argc, argv.data(), i, piece, used))
            continue;
        if (!magbase::AddPiece(dir, piece, count, start, apart ? b.magBone : frame, mesh))
            return false;
        i += used - 1;
    }
    if (apart)
        for (size_t v = 0; v + 2 < mesh.pos.size(); v += 3) {
            float onFrame[3];
            meshdump::Apply(partOnFrame, &mesh.pos[v], onFrame);
            std::memcpy(&mesh.pos[v], onFrame, sizeof(onFrame));
        }
    return !mesh.tris.empty();
}

// A whole mesh (every triangle) as a field of 1 mm cells with 6 cm of air round it, as magbasetest makes the magazine's.
bool MeshField(const meshdump::Mesh& mesh, Field& field) {
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (int v : mesh.tris)
        for (int k = 0; k < 3; ++k)
            lo[k] = std::min(lo[k], mesh.pos[v * 3 + k]), hi[k] = std::max(hi[k], mesh.pos[v * 3 + k]);
    if (mesh.tris.empty())
        return false;
    float from[3], to[3];
    for (int k = 0; k < 3; ++k)
        from[k] = lo[k] - 0.06f, to[k] = hi[k] + 0.06f;
    field.solid.Build(mesh, from, to, 0.001f, -1);
    field.distance = meshdump::DistanceField(field.solid);
    field.made = true;
    return true;
}

// An object round its own line (tools/basegrip.cpp's profile, from tools/roundfit.cpp): its outline's radius along it, the hull of its mesh.
struct Profile {
    float axis[2] = {};
    std::vector<float> z, r;
    float base = 0.0f, nose = 0.0f;
    float RadiusAt(float zz) const {
        if (zz < base || zz > nose)
            return -1.0f;
        for (size_t i = 0; i + 1 < z.size(); ++i)
            if (zz <= z[i + 1]) {
                const float t = z[i + 1] > z[i] ? (zz - z[i]) / (z[i + 1] - z[i]) : 0.0f;
                return r[i] + (r[i + 1] - r[i]) * t;
            }
        return r.back();
    }
    float Distance(const float* q) const {
        const float zz = q[2], rho = std::hypot(q[0] - axis[0], q[1] - axis[1]);
        float best = 1e9f;
        auto edge = [&](float z0, float r0, float z1, float r1) {
            const float ez = z1 - z0, er = r1 - r0, pz = zz - z0, pr = rho - r0;
            const float l2 = ez * ez + er * er;
            const float t = l2 > 0.0f ? std::clamp((pz * ez + pr * er) / l2, 0.0f, 1.0f) : 0.0f;
            best = std::min(best, std::hypot(pz - ez * t, pr - er * t));
        };
        edge(base, 0.0f, z[0], r[0]);
        for (size_t i = 0; i + 1 < z.size(); ++i)
            edge(z[i], r[i], z[i + 1], r[i + 1]);
        edge(z.back(), r.back(), nose, 0.0f);
        const float R = RadiusAt(zz);
        return R >= 0.0f && rho <= R ? -best : best;
    }
};

bool MakeProfile(const std::string& dir, int count, int start, Profile& p) {
    meshdump::Mesh m;
    if (!meshdump::LoadDraw(dir, count, 0, {}, m, -1, 0, start))
        return false;
    std::vector<char> used(m.pos.size() / 3, 0);
    for (int t : m.tris)
        used[static_cast<size_t>(t)] = 1;
    float lo = 1e9f, hi = -1e9f;
    for (size_t v = 0; v < used.size(); ++v)
        if (used[v])
            lo = std::min(lo, m.pos[v * 3 + 2]), hi = std::max(hi, m.pos[v * 3 + 2]);
    double sx = 0, sy = 0;
    int n = 0;
    for (size_t v = 0; v < used.size(); ++v)
        if (used[v] && m.pos[v * 3 + 2] > lo + 0.002f && m.pos[v * 3 + 2] < hi - 0.001f)
            sx += m.pos[v * 3], sy += m.pos[v * 3 + 1], ++n;
    if (!n)
        return false;
    p.axis[0] = static_cast<float>(sx / n), p.axis[1] = static_cast<float>(sy / n);
    p.base = lo, p.nose = hi;
    std::vector<std::pair<float, float>> pts;
    for (size_t v = 0; v < used.size(); ++v)
        if (used[v])
            pts.push_back({m.pos[v * 3 + 2], std::hypot(m.pos[v * 3] - p.axis[0], m.pos[v * 3 + 1] - p.axis[1])});
    std::sort(pts.begin(), pts.end());
    std::vector<std::pair<float, float>> hull;
    for (const auto& q : pts) {
        while (hull.size() >= 2) {
            const auto& o = hull[hull.size() - 2];
            const auto& a = hull.back();
            if ((a.first - o.first) * (q.second - o.second) - (a.second - o.second) * (q.first - o.first) < 0.0f)
                break;
            hull.pop_back();
        }
        hull.push_back(q);
    }
    while (hull.size() >= 2 && hull[1].first - hull[0].first < 1e-5f)
        hull.erase(hull.begin());
    for (const auto& q : hull)
        p.z.push_back(q.first), p.r.push_back(q.second);
    return !p.z.empty();
}

// ---- The measure: each part's deepest, as fitted and whole ----
struct Deepest {
    float made[6], whole[6];
};

template <class Distance>
Deepest Measure(const float (*table)[12], const float* place, float mirrorAbout, Distance&& distance) {
    Table whole;
    handpose::SkinTable(table, whole);
    Deepest d;
    for (int part = 0; part < 6; ++part) {
        float made = 1.0f, drawn = 1.0f;
        for (const int i : g_part[part]) {
            float a[3], b[3];
            PoseVertex(i, table, place, a);
            PoseVertex(i, whole, place, b);
            if (!std::isnan(mirrorAbout))
                a[0] = 2.0f * mirrorAbout - a[0], b[0] = 2.0f * mirrorAbout - b[0];
            made = std::min(made, distance(a));
            drawn = std::min(drawn, distance(b));
        }
        d.made[part] = made * 1000.0f;
        d.whole[part] = drawn * 1000.0f;
    }
    return d;
}

float SinkOf(float made, float whole) {
    return std::max(0.0f, -whole) - std::max(0.0f, -made);
}

struct Line {
    std::string table, hand;
    float worstSink = 0.0f;
    int worstPart = 0;
    float made[6], whole[6];
};
std::vector<Line> g_lines;
int g_refit = 0;

void Say(const std::string& table, const char* hand, const Deepest& d, const char* what) {
    Line l{table, hand};
    std::memcpy(l.made, d.made, sizeof(l.made));
    std::memcpy(l.whole, d.whole, sizeof(l.whole));
    for (int p = 0; p < 6; ++p) {
        const float sink = SinkOf(d.made[p], d.whole[p]);
        if (sink > l.worstSink)
            l.worstSink = sink, l.worstPart = p;
    }
    std::printf("  %-34s %-5s against %s\n", table.c_str(), hand, what);
    std::printf("      deepest (mm, - in) made / whole / sink:");
    for (int p = 0; p < 6; ++p)
        std::printf("  %s %.1f/%.1f/%.1f", kPartName[p], d.made[p], d.whole[p], SinkOf(d.made[p], d.whole[p]));
    std::printf("\n      %s\n", l.worstSink > kSinkMost ? "SINKS: to be fitted again whole" : "as it is");
    g_refit += l.worstSink > kSinkMost;
    g_lines.push_back(l);
}

// The fit's own header line (src\magposes\<file>.h's first: "Each part's gap to the magazine in mm: ..."), as it says it.
std::string FitLine(const char* file) {
    std::ifstream in(std::string("src\\magposes\\") + file);
    std::string line;
    std::getline(in, line);
    const size_t at = line.find("in mm:");
    return at == std::string::npos ? std::string("(no fit line)") : line.substr(at + 7);
}

// The fit's own measure: on the part it was made on alone, the palm without its cuff and each finger's segments as magfit has them, as fitted (the
// left); its header's first line beside, to show the measure is the fit's.
void SayOwn(const Field& own, const float (*fingers)[12], const float* toGun, const std::string& which, const char* file) {
    float gaps[5][3], palm = 1.0f;
    for (const int i : g_part[0]) {
        float p[3];
        PoseVertex(i, fingers, toGun, p);
        palm = std::min(palm, own.At(p));
    }
    for (int f = 0; f < 5; ++f)
        for (int s = 1; s <= 3; ++s) {
            float gap = 1.0f;
            for (const int i : g_seg[f][s]) {
                float p[3];
                PoseVertex(i, fingers, toGun, p);
                gap = std::min(gap, own.At(p));
            }
            gaps[f][s - 1] = std::min(gap, 0.05f) * 1000.0f;
        }
    std::printf("  the fit's own measure (%s), as fitted: palm %.1f; thumb %.1f %.1f %.1f; index %.1f %.1f %.1f; middle %.1f %.1f %.1f; "
                "ring %.1f %.1f %.1f; little %.1f %.1f %.1f\n",
                which.c_str(), std::min(palm, 0.05f) * 1000.0f, gaps[0][0], gaps[0][1], gaps[0][2], gaps[1][0], gaps[1][1], gaps[1][2], gaps[2][0],
                gaps[2][1], gaps[2][2], gaps[3][0], gaps[3][1], gaps[3][2], gaps[4][0], gaps[4][1], gaps[4][2]);
    std::printf("  its header's (50.0: as far as it looks):            %s\n", FitLine(file).c_str());
}

struct GunTable {
    const char* name;
    const float (*fingers)[12];
    const float* hold;
    const char* file;   // its header in src\magposes
    const char* gun;    // build\guns\<gun>.bin
    int count, start, frame;  // the gun's draw in the mesh dump and its frame bone (src/shaperecipes.h)
    const char* parts;  // the bones its shape leaves out, the part the hand holds among them
    const char* own;    // the part the fit was made on (magfit's <magazine bone>), for its own numbers; null: not one alone
    float right;        // the part's middle (x) the right's hold is mirrored about; NAN: no table in the right hand (a fist)
};

}  // namespace

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc < 2) {
        std::fprintf(stderr, "usage: wholefit <dump folder>\n");
        return 1;
    }
    const std::string dir = argv[1];
    if (!LoadGloveParts(dir)) {
        std::fprintf(stderr, "the gloves' mesh dump (mesh_13755_15051_*) isn't in %s\n", dir.c_str());
        return 1;
    }
    std::printf("The fitted hands as fitted (palm 1.15, fingers 0.88) and drawn whole (SkinTable), on what they hold (%s)\n", dir.c_str());
    std::printf("the glove: palm %zu vertices; thumb %zu, index %zu, middle %zu, ring %zu, little %zu\n", g_part[0].size(), g_part[1].size(), g_part[2].size(),
                g_part[3].size(), g_part[4].size(), g_part[5].size());

    // ---- On a gun (handmag.cpp's tables): the right's where handmag gives it one (src/skin.cpp's and the rows' Gun: grab's x for a magazine, a lever's
    // x within 2 cm of the middle) ----
    const float none = NAN;
    const GunTable guns[] = {
        {"magposes::kAek971LeverUnderFingers", magposes::kAek971LeverUnderFingers, magposes::kAek971LeverUnderHold, "aek971_lever_under.h", "aek971", 21585, 0, 4, "0,2,3", "2", none},
        {"magposes::kAk74LeverUnderFingers", magposes::kAk74LeverUnderFingers, magposes::kAk74LeverUnderHold, "ak74_lever_under.h", "ak74", 21723, 0, 2, "1,3", "1", none},
        {"magposes::kAks74uLeverUnderFingers", magposes::kAks74uLeverUnderFingers, magposes::kAks74uLeverUnderHold, "aks74u_lever_under.h", "aks74u", 17991, 0, 2, "0,3", "0", none},
        {"magposes::kAn94LeverUnderFingers", magposes::kAn94LeverUnderFingers, magposes::kAn94LeverUnderHold, "an94_lever_under.h", "an94", 16188, 0, 0, "2,4,5", "2", none},
        {"magposes::kG3a3Fingers", magposes::kG3a3Fingers, magposes::kG3a3Hold, "g3a3.h", "g3a3", 23064, 0, 0, "1,3", "1", 0.0f},
        {"magposes::kKh2002Fingers", magposes::kKh2002Fingers, magposes::kKh2002Hold, "kh2002.h", "kh2002", 15237, 0, 3, "1,2", "1", 0.0f},
        {"magposes::kKh2002LeverFingers", magposes::kKh2002LeverFingers, magposes::kKh2002LeverHold, "kh2002_lever.h", "kh2002", 15237, 0, 3, "1,2", "2", 0.0f},
        {"magposes::kM16a4Fingers", magposes::kM16a4Fingers, magposes::kM16a4Hold, "m16a4.h", "m16a4", 17013, 312, 4, "0,2", "2", 0.0f},
        {"magposes::kM16a4LeverFingers", magposes::kM16a4LeverFingers, magposes::kM16a4LeverHold, "m16a4_lever.h", "m16a4", 17013, 312, 4, "0,2", "0", 0.0f},
        {"magposes::kM240LeverOverFingers", magposes::kM240LeverOverFingers, magposes::kM240LeverOverHold, "m240_lever_over.h", "m240", 27588, 2364, 3, "2,4", "2", none},
        {"magposes::kM240LeverUnderFingers", magposes::kM240LeverUnderFingers, magposes::kM240LeverUnderHold, "m240_lever_under.h", "m240", 27588, 2364, 3, "2,4", "2", none},
        {"magposes::kM249LeverOverFingers", magposes::kM249LeverOverFingers, magposes::kM249LeverOverHold, "m249_lever_over.h", "m249", 24291, 2808, 3, "0", "0", none},
        {"magposes::kM249LeverUnderFingers", magposes::kM249LeverUnderFingers, magposes::kM249LeverUnderHold, "m249_lever_under.h", "m249", 24291, 2808, 3, "0", "0", none},
        {"magposes::kM4a1Fingers", magposes::kM4a1Fingers, magposes::kM4a1Hold, "m4a1.h", "m4a1", 22194, 312, 2, "0,3", "3", 0.0f},
        {"magposes::kM4a1LeverFingers", magposes::kM4a1LeverFingers, magposes::kM4a1LeverHold, "m4a1_lever.h", "m4a1", 22194, 312, 2, "0,3", "0", 0.0f},
        {"magposes::kMk11LeverFingers", magposes::kMk11LeverFingers, magposes::kMk11LeverHold, "mk11_lever.h", "mk11", 12456, 2214, 0, "3", nullptr, 0.0f},
        {"magposes::kPkpLeverOverFingers", magposes::kPkpLeverOverFingers, magposes::kPkpLeverOverHold, "pkp_lever_over.h", "pkp", 23298, 2310, 7, "0,4", "4", none},
        {"magposes::kPkpLeverUnderFingers", magposes::kPkpLeverUnderFingers, magposes::kPkpLeverUnderHold, "pkp_lever_under.h", "pkp", 23298, 2310, 7, "0,4", "4", none},
        {"magposes::kRpkLeverOverFingers", magposes::kRpkLeverOverFingers, magposes::kRpkLeverOverHold, "rpk_lever_over.h", "rpk", 24492, 0, 3, "0,1", "0", none},
        {"magposes::kRpkLeverUnderFingers", magposes::kRpkLeverUnderFingers, magposes::kRpkLeverUnderHold, "rpk_lever_under.h", "rpk", 24492, 0, 3, "0,1", "0", none},
        {"magposes::kSaiga12kLeverUnderFingers", magposes::kSaiga12kLeverUnderFingers, magposes::kSaiga12kLeverUnderHold, "saiga12k_lever_under.h", "saiga12k", 14970, 0, 2, "0", "0", none},
        // The AS Val's (lane-asval-1209; its shape's recipe: draw 15012, frame bone 1, the slide 0 and the magazine 3 left out; its magazine's grab at x 0,
        // its bolt handle's knob at x -0.0284, off the middle: a fist in the right hand). The magazine and the lever over the top rigid: drawn as fitted.
        {"magposes::kAsValFingers", magposes::kAsValFingers, magposes::kAsValHold, "asval.h", "asval", 15012, 0, 1, "0,3", "3", 0.0f},
        {"magposes::kAsValLeverFingers", magposes::kAsValLeverFingers, magposes::kAsValLeverHold, "asval_lever.h", "asval", 15012, 0, 1, "0,3", "0", none},
        {"magposes::kAsValLeverUnderFingers", magposes::kAsValLeverUnderFingers, magposes::kAsValLeverUnderHold, "asval_lever_under.h", "asval", 15012, 0, 1, "0,3", "0", none},
        // Comrades' street guns (lane-streetguns-1209, merged after the refit), fitted on their lane at the glove's own width with the fingers whole
        // (rigid: made and whole the same): their recipes' draws, frame bones and parts (src/shaperecipes.h), each table's own part its row's magazine
        // or handle bone; the right's about the magazine's grab's x (the P90's box: wide, its middle 0), a lever's mirrored about 0 where its knob is
        // on the gun's middle (the G36C's handle, the P90's knobs), else a fist (the F2000's and the SG 553's handles, 4.2 and 3.0 cm to a side).
        // Their dumps are the game's own files' (gamesounds --mesh), posed at their rows' rests (<gun>test --rest), as the fits were made on.
        {"magposes::kF2000Fingers", magposes::kF2000Fingers, magposes::kF2000Hold, "f2000.h", "f2000", 18720, 0, f2000rows::kFrameBone, "1,2,3", "2", f2000rows::kGrab[0]},
        {"magposes::kF2000LeverFingers", magposes::kF2000LeverFingers, magposes::kF2000LeverHold, "f2000_lever.h", "f2000", 18720, 0, f2000rows::kFrameBone, "1,2,3", "1", none},
        {"magposes::kF2000LeverUnderFingers", magposes::kF2000LeverUnderFingers, magposes::kF2000LeverUnderHold, "f2000_lever_under.h", "f2000", 18720, 0, f2000rows::kFrameBone, "1,2,3", "1", none},
        {"magposes::kSg553Fingers", magposes::kSg553Fingers, magposes::kSg553Hold, "sg553.h", "sg553", 17937, 0, sg553rows::kFrameBone, "0,1", "1", sg553rows::kGrab[0]},
        {"magposes::kSg553LeverFingers", magposes::kSg553LeverFingers, magposes::kSg553LeverHold, "sg553_lever.h", "sg553", 17937, 0, sg553rows::kFrameBone, "0,1", "0", none},
        {"magposes::kSg553LeverUnderFingers", magposes::kSg553LeverUnderFingers, magposes::kSg553LeverUnderHold, "sg553_lever_under.h", "sg553", 17937, 0, sg553rows::kFrameBone, "0,1", "0", none},
        {"magposes::kG36cFingers", magposes::kG36cFingers, magposes::kG36cHold, "g36c.h", "g36c", 21105, 0, g36crows::kFrameBone, "2,3,4", "4", g36crows::kGrab[0]},
        {"magposes::kG36cLeverFingers", magposes::kG36cLeverFingers, magposes::kG36cLeverHold, "g36c_lever.h", "g36c", 21105, 0, g36crows::kFrameBone, "2,3,4", "2", 0.0f},
        {"magposes::kP90Fingers", magposes::kP90Fingers, magposes::kP90Hold, "p90.h", "p90", 16398, 0, p90rows::kFrameBone, "0,1", "0", 0.5f * (p90rows::kGrab[0] + p90rows::kGrabTo)},
        {"magposes::kP90LeverFingers", magposes::kP90LeverFingers, magposes::kP90LeverHold, "p90_lever.h", "p90", 16398, 0, p90rows::kFrameBone, "0,1", "1", 0.0f},
    };
    int missing = 0;
    for (const GunTable& g : guns) {
        std::printf("\n%s (%s: draw %d from %d, frame bone %d; the parts %s)\n", g.name, g.gun, g.count, g.start, g.frame, g.parts);
        const std::wstring shapePath = std::wstring(dir.begin(), dir.end()) + L"\\guns\\" + std::wstring(g.gun, g.gun + std::strlen(g.gun)) + L".bin";
        const bool shape = gunshape::Load(shapePath.c_str());
        Field parts;
        float lo[3], hi[3];
        const bool haveParts = PartsField(dir, g.count, g.start, g.frame, g.parts, parts, lo, hi);
        if (!shape || !haveParts) {
            std::printf("  not measured: %s%s\n", shape ? "" : "no build\\guns shape ", haveParts ? "" : "no mesh dump of its parts");
            ++missing;
            continue;
        }
        auto onGun = [&](const float* p) {
            float d = 0.05f;
            if (!gunshape::Distance(p, d))
                d = 0.05f;
            return std::min(d, parts.At(p));
        };
        float toGun[12];
        InvertRigid(g.hold, toGun);
        // The fit's own measure: the part it was made on alone, its segments as magfit has them, as fitted (the left).
        if (g.own) {
            Field own;
            float olo[3], ohi[3];
            if (PartsField(dir, g.count, g.start, g.frame, g.own, own, olo, ohi))
                SayOwn(own, g.fingers, toGun, std::string("its part, bone ") + g.own + ", alone", g.file);
        }
        Say(g.name, "left", Measure(g.fingers, toGun, NAN, onGun), "the gun's shape and its parts");
        if (!std::isnan(g.right)) {
            char what[96];
            std::snprintf(what, sizeof(what), "the same, the hand mirrored about x %.3f (its hold as handmag mirrors it)", g.right);
            Say(g.name, "right", Measure(g.fingers, toGun, g.right, onGun), what);
        } else {
            std::printf("  (the right: a fist on this lever, off the gun's middle: no table)\n");
        }
    }

    // ---- The magazine held by its base (lane-magbase-1209, fitted again on lane-asvalmag-1209 the same evening standing on the palm by its floor
    // plate, the AS Val's with them: src/magposes/<gun>_base.h, tools/magfit.cpp base), either hand: on its magazine
    // and on the gun's own shape with it seated (the hand that takes the seated one out by its base; a fresh one in the hand has only the magazine near
    // it, so the magazine's own numbers are said apart too) ----
    const BaseTable bases[] = {
        {"magposes::kAk74BaseFingers", magposes::kAk74BaseFingers, magposes::kAk74BaseHold, "ak74_base.h", "ak74", "21723", "2", 3, "add 894@22035 0 3 in 21723@0 at 7620", 0.0f},
        {"magposes::kAek971BaseFingers", magposes::kAek971BaseFingers, magposes::kAek971BaseHold, "aek971_base.h", "aek971", "21585", "4", 0, "", 0.0f},
        {"magposes::kAn94BaseFingers", magposes::kAn94BaseFingers, magposes::kAn94BaseHold, "an94_base.h", "an94", "16188", "0", 4, "", 0.0f},
        {"magposes::kRpkBaseFingers", magposes::kRpkBaseFingers, magposes::kRpkBaseHold, "rpk_base.h", "rpk", "24492", "3", 1, "", 0.0f},
        {"magposes::kAks74uBaseFingers", magposes::kAks74uBaseFingers, magposes::kAks74uBaseHold, "aks74u_base.h", "aks74u", "17991", "2", 3, "add 894@18063 0 3", 0.0f},
        {"magposes::kG3a3BaseFingers", magposes::kG3a3BaseFingers, magposes::kG3a3BaseHold, "g3a3_base.h", "g3a3", "23064", "0", 1, "", 0.0f},
        {"magposes::kKh2002BaseFingers", magposes::kKh2002BaseFingers, magposes::kKh2002BaseHold, "kh2002_base.h", "kh2002", "15237", "3", 1, "", 0.0f},
        {"magposes::kM16a4BaseFingers", magposes::kM16a4BaseFingers, magposes::kM16a4BaseHold, "m16a4_base.h", "m16a4", "17013@312", "4", 2, "", 0.0f},
        {"magposes::kM4a1BaseFingers", magposes::kM4a1BaseFingers, magposes::kM4a1BaseHold, "m4a1_base.h", "m4a1", "22194@312", "2", 3, "", 0.0f},
        {"magposes::kUmp45BaseFingers", magposes::kUmp45BaseFingers, magposes::kUmp45BaseHold, "ump45_base.h", "ump45", "19314@234", "2", 0, "", 0.0f},
        {"magposes::kMk11BaseFingers", magposes::kMk11BaseFingers, magposes::kMk11BaseHold, "mk11_base.h", "mk11", "12456@2214", "0", 3, "add 1902@0 1 3", 0.0f},
        {"magposes::kSaiga12kBaseFingers", magposes::kSaiga12kBaseFingers, magposes::kSaiga12kBaseHold, "saiga12k_base.h", "saiga12k", "1176", "2@14970@0", 0, "add 450@1176 0 0", -0.002f},
        // (The AS Val's, lane-asvalmag-1209, 2026-12-09 evening: fitted with the twelve's refit, the magazine standing on the palm; its magazine bone 3
        // of draw 15012 on frame bone 1, as tools/magbaserows.h has it.)
        {"magposes::kAsValBaseFingers", magposes::kAsValBaseFingers, magposes::kAsValBaseHold, "asval_base.h", "asval", "15012", "1", 3, "", 0.0f},
    };
    for (const BaseTable& b : bases) {
        std::printf("\n%s (%s: the magazine %s, frame bone %s, its bone %d%s%s)\n", b.name, b.gun, b.draw, b.frame, b.magBone, *b.adds ? "; " : "", b.adds);
        const std::wstring shapePath = std::wstring(dir.begin(), dir.end()) + L"\\guns\\" + std::wstring(b.gun, b.gun + std::strlen(b.gun)) + L".bin";
        const bool shape = gunshape::Load(shapePath.c_str());
        meshdump::Mesh mesh;
        Field magazine;
        const bool haveMagazine = LoadBaseMagazine(dir, b, mesh) && MeshField(mesh, magazine);
        if (!shape || !haveMagazine) {
            std::printf("  not measured: %s%s\n", shape ? "" : "no build\\guns shape ", haveMagazine ? "" : "no mesh dump of its magazine");
            ++missing;
            continue;
        }
        auto onMagazine = [&](const float* p) { return magazine.At(p); };
        auto withGun = [&](const float* p) {
            float d = 0.05f;
            if (!gunshape::Distance(p, d))
                d = 0.05f;
            return std::min(d, magazine.At(p));
        };
        float toGun[12];
        InvertRigid(b.hold, toGun);
        SayOwn(magazine, b.fingers, toGun, "its magazine, with its other draws", b.file);
        Say(b.name, "left", Measure(b.fingers, toGun, NAN, withGun), "the magazine and the gun's shape, the magazine seated");
        char what[128];
        std::snprintf(what, sizeof(what), "the same, the hand mirrored about x %.3f (the magazine's middle: handmag::MirrorHold)", b.middle);
        Say(b.name, "right", Measure(b.fingers, toGun, b.middle, withGun), what);
        const Deepest alone = Measure(b.fingers, toGun, NAN, onMagazine);
        float sinkAlone = 0.0f;
        for (int p = 0; p < 6; ++p)
            sinkAlone = std::max(sinkAlone, SinkOf(alone.made[p], alone.whole[p]));
        std::printf("  on the magazine alone (a fresh one in the hand), the most sunk: %.1f mm\n", sinkAlone);
    }

    // ---- The belt's pinch (m249rows.h, pkprows.h, skin.cpp's M240: either hand, the right's mirrored): a link held between the thumb and the index ----
    {
        std::printf("\nmagposes::kBeltPinchFingers (the belt's end link between the thumb and the index: tools/magfit.cpp \"pinch\", their tips about 12 mm apart)\n");
        Table whole;
        handpose::SkinTable(magposes::kBeltPinchFingers, whole);
        const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        auto apart = [&](const float (*bones)[12]) {
            float least = 1.0f;
            std::vector<float> thumb;
            for (const int i : g_seg[0][3]) {
                float p[3];
                PoseVertex(i, bones, identity, p);
                thumb.insert(thumb.end(), p, p + 3);
            }
            for (const int i : g_seg[1][3]) {
                float p[3];
                PoseVertex(i, bones, identity, p);
                for (size_t t = 0; t + 2 < thumb.size(); t += 3)
                    least = std::min(least, std::hypot(p[0] - thumb[t], p[1] - thumb[t + 1], p[2] - thumb[t + 2]));
            }
            return least * 1000.0f;
        };
        const float made = apart(magposes::kBeltPinchFingers), drawn = apart(whole);
        std::printf("  the pads' surfaces apart: made %.1f mm, whole %.1f mm (closer by %.1f; either hand, the mirror image)\n", made, drawn, made - drawn);
        std::printf("      %s\n", made - drawn > kSinkMost ? "SINKS: the pads close more than 1 mm onto the link: to be fitted again whole" : "as it is");
        Line l{"magposes::kBeltPinchFingers", "both"};
        l.worstSink = made - drawn;
        l.worstPart = 1;
        g_refit += made - drawn > kSinkMost;
        g_lines.push_back(l);
    }

    // ---- The shotgun's shell and the grenade launcher's round (either hand, the right's flipped: the same grip mirrored, on an object round its line) ----
    struct Round {
        const char* name;
        const float (*fingers)[12];
        const float* inGlove;
        int count, start;
        const char* what;
    };
    const Round rounds[] = {
        {"shellposes::kFingers", shellposes::kFingers, shellposes::kShellInGlove, 450, 13701, "the 12-gauge shell's outline (its draw 450 from 13701)"},
        {"m320carry::kFingers", m320carry::kFingers, m320carry::kRoundInGlove, 1440, 7848, "the 40 mm round's outline (its draw 1440 from 7848)"},
    };
    for (const Round& r : rounds) {
        std::printf("\n%s\n", r.name);
        Profile profile;
        if (!MakeProfile(dir, r.count, r.start, profile)) {
            std::printf("  not measured: no mesh dump of draw %d from %d\n", r.count, r.start);
            ++missing;
            continue;
        }
        float toRound[12];
        InvertRigid(r.inGlove, toRound);
        Say(r.name, "both", Measure(r.fingers, toRound, NAN, [&](const float* q) { return profile.Distance(q); }), r.what);
    }

    // ---- The launcher's case (rocket.cpp: the left hand alone) ----
    {
        std::printf("\nrocketposes::kFingers\n");
        float toCase[12];
        InvertRigid(rocketposes::kCaseInHand, toCase);
        // (rocketfit.cpp: the case's line at x 0, y -0.0935 on its bone, along its z; the body 44.5 mm round it)
        Say("rocketposes::kFingers", "left", Measure(rocketposes::kFingers, toCase, NAN, [](const float* q) { return std::hypot(q[0], q[1] + 0.0935f) - 0.0445f; }),
            "the case's body, 44.5 mm round its line");
    }

    std::printf("\n%-36s %-5s %s\n", "table", "hand", "the most sunk (mm) and where");
    for (const Line& l : g_lines)
        std::printf("%-36s %-5s %.1f (%s)%s\n", l.table.c_str(), l.hand.c_str(), l.worstSink, kPartName[l.worstPart], l.worstSink > kSinkMost ? "  SINKS" : "");
    std::printf("%d tables measured, %d with a finger sunk more than %.0f mm drawn whole; %d not measured (no dump)\n", static_cast<int>(g_lines.size()), g_refit,
                kSinkMost, missing);
    return g_refit;
}
