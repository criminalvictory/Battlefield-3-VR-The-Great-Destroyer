// The standalone M320 (Operation Guillotine's pickup) as src/m320alone.h has it, without the game: its rows against its own mesh as the game's files have
// it (build\mesh_12450_0_*, mesh_1440_12450_*, mesh_13890_13890_*: written by gamesounds --mesh, their palettes at rest by this program's --rest; the
// checks that read them are skipped, and the commands named, where they aren't made), and the places in the mod's sources that take it. Each check
// prints PASS or FAIL (or SKIP), then the totals; the exit code is the number failed.
//   a1  the rest table: every skeleton bone of its sections has its rest (the blueprint's Mesh3pTransforms, unturned); PaletteAtRest gives each the
//       identity turn at its rest, refuses a bone with none; the sections' bone lists as the MeshSet has them
//   a2  the mesh at rest (its dumps, their palettes at rest): the barrel on its bone, its bore's line at kBore along z (rings at its breech, 4 cm on and
//       at its muzzle), its muzzle and breech, the round on the bore's line between kRoundBase and kRoundNose, the leaf sight folded on the receiver's
//       left, the stand-in palms at the grip and under the piece below the barrel, every vertex's weights whole
//   a3  skin.cpp takes it only with "m320alone 1": the row (its numbers from m320alone.h), its opt-in word, the round drawn with it (kHeldParts), its
//       count and reload the game's (no magazine row), its grenade's start the game's (no writer); the word read where it stands alone
//       (a palette that is neither the identity gamesounds writes nor the rest: a FAIL, not a skip: a dumpown of the game's posed frame written over
//       the data steps' file, docs/research/javelin.md R8; run the data steps 1 and 2 again)
//   a4  the tables beside it: gunprofile.h's name row, recoilguns.h's M320 row by its blueprint, body and shape (its own placeholder kick) and the
//       underbarrel's row of its own by its name (its recorded kick as before), gunbodies.h's body (after the merge's data steps: docs/research/javelin.md)
// Usage: m320alonetest [build folder]            (from the project folder or the worktree: it reads src\*.cpp there)
//        m320alonetest --rest <folder>           the three dumps' palettes at rest, as pumptest --rest does the 870's

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <array>
#include <iterator>
#include <string>
#include <vector>

#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/m320alone.h"
#include "../src/recoilguns.h"
#include "../src/weaponwords.h"

namespace {

int g_counted = 0, g_failed = 0, g_skipped = 0;
void Check(bool ok, const char* what) {
    ++g_counted;
    g_failed += ok ? 0 : 1;
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
}
void Skip(const char* what) {
    ++g_skipped;
    std::printf("SKIP %s\n", what);
}

std::string ReadText(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    std::string text{std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()}, out;
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}
std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}

// A dump's draw posed by its own palette (bones.bin): each vertex its weighted bones, with the bone that weighs most.
struct Vertex {
    float p[3];
    int bone;
    int weightSum;
};
bool LoadPosed(const std::string& dir, unsigned count, unsigned start, std::vector<Vertex>& out, std::vector<float>* palette = nullptr,
               std::vector<std::array<int, 3>>* triangles = nullptr) {
    const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
    const std::string dump = ReadText(stem + "dump.txt");
    const auto vb = ReadAll(stem + "vb0.bin"), ib = ReadAll(stem + "ib.bin"), bones = ReadAll(stem + "bones.bin");
    if (dump.empty() || vb.empty() || ib.empty() || bones.size() < 48)
        return false;
    unsigned stride = 0, offset = 0, base = 0, c = 0, s = 0;
    if (std::sscanf(dump.c_str(), "draw %u %u %u", &c, &s, &base) != 3 || c != count || s != start)
        return false;
    const char* vbLine = std::strstr(dump.c_str(), "vb 0 stride ");
    if (!vbLine || std::sscanf(vbLine, "vb 0 stride %u offset %u", &stride, &offset) != 2 || !stride)
        return false;
    const float* pal = reinterpret_cast<const float*>(bones.data());
    if (palette)
        palette->assign(pal, pal + bones.size() / sizeof(float));
    std::vector<int> seen(vb.size() / stride + 1, -1);
    out.clear();
    if (triangles)
        triangles->clear();
    std::array<int, 3> tri{};
    for (unsigned i = 0; i < count; ++i) {
        uint16_t v = 0;
        if ((start + i) * 2 + 2 > ib.size())
            return false;
        std::memcpy(&v, &ib[(start + i) * 2], 2);
        const size_t at = offset + static_cast<size_t>(v + base) * stride;
        if (at + 16 > vb.size())
            return false;
        const size_t slot = (at - offset) / stride;
        if (seen[slot] >= 0) {
            tri[i % 3] = seen[slot];
            if (triangles && i % 3 == 2)
                triangles->push_back(tri);
            continue;
        }
        seen[slot] = static_cast<int>(out.size());
        tri[i % 3] = seen[slot];
        if (triangles && i % 3 == 2)
            triangles->push_back(tri);
        uint16_t h[3];
        std::memcpy(h, &vb[at], 6);
        const float p[3] = {Half(h[0]), Half(h[1]), Half(h[2])};
        Vertex out1{{0, 0, 0}, 0, 0};
        int most = -1;
        for (int k = 0; k < 4; ++k) {
            const int b = vb[at + 8 + k], w = vb[at + 12 + k];
            if (!w)
                continue;
            if (static_cast<size_t>(b + 1) * 48 > bones.size())
                return false;
            const float* m = pal + b * 12;
            for (int r = 0; r < 3; ++r)
                out1.p[r] += (m[r * 4] * p[0] + m[r * 4 + 1] * p[1] + m[r * 4 + 2] * p[2] + m[r * 4 + 3]) * w;
            out1.weightSum += w;
            if (w > most)
                most = w, out1.bone = b;
        }
        if (out1.weightSum)
            for (float& f : out1.p)
                f /= static_cast<float>(out1.weightSum);
        out.push_back(out1);
    }
    return true;
}

// Least squares circle (Kasa) through points (x, y): its middle and radius; false for fewer than 3 or a degenerate set.
bool Circle(const std::vector<std::pair<double, double>>& pts, double& cx, double& cy, double& r) {
    if (pts.size() < 3)
        return false;
    double sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0, sxz = 0, syz = 0, sz = 0;
    for (const auto& q : pts) {
        const double z = q.first * q.first + q.second * q.second;
        sx += q.first, sy += q.second, sxx += q.first * q.first, syy += q.second * q.second, sxy += q.first * q.second;
        sxz += q.first * z, syz += q.second * z, sz += z;
    }
    const double n = static_cast<double>(pts.size());
    double a[3][4] = {{sxx, sxy, sx, -sxz}, {sxy, syy, sy, -syz}, {sx, sy, n, -sz}};
    for (int i = 0; i < 3; ++i) {
        int p = i;
        for (int k = i + 1; k < 3; ++k)
            if (std::fabs(a[k][i]) > std::fabs(a[p][i]))
                p = k;
        for (int k = 0; k < 4; ++k)
            std::swap(a[i][k], a[p][k]);
        if (std::fabs(a[i][i]) < 1e-15)
            return false;
        for (int k = 0; k < 3; ++k)
            if (k != i) {
                const double f = a[k][i] / a[i][i];
                for (int j = 0; j < 4; ++j)
                    a[k][j] -= f * a[i][j];
            }
    }
    const double d = a[0][3] / a[0][0], e = a[1][3] / a[1][1], f = a[2][3] / a[2][2];
    cx = -d / 2, cy = -e / 2;
    const double r2 = cx * cx + cy * cy - f;
    if (r2 <= 0)
        return false;
    r = std::sqrt(r2);
    return true;
}

// The distance from p to the triangle a, b, c (the closest point on it: Ericson's).
float PointTriangle(const float* p, const float* a, const float* b, const float* c) {
    auto sub = [](const float* x, const float* y, float* o) { o[0] = x[0] - y[0], o[1] = x[1] - y[1], o[2] = x[2] - y[2]; };
    auto dot = [](const float* x, const float* y) { return x[0] * y[0] + x[1] * y[1] + x[2] * y[2]; };
    float ab[3], ac[3], ap[3], q[3];
    sub(b, a, ab), sub(c, a, ac), sub(p, a, ap);
    const float d1 = dot(ab, ap), d2 = dot(ac, ap);
    auto at = [&](float u, float v) {
        for (int k = 0; k < 3; ++k)
            q[k] = a[k] + ab[k] * u + ac[k] * v;
        return std::sqrt((p[0] - q[0]) * (p[0] - q[0]) + (p[1] - q[1]) * (p[1] - q[1]) + (p[2] - q[2]) * (p[2] - q[2]));
    };
    if (d1 <= 0 && d2 <= 0)
        return at(0, 0);
    float bp[3];
    sub(p, b, bp);
    const float d3 = dot(ab, bp), d4 = dot(ac, bp);
    if (d3 >= 0 && d4 <= d3)
        return at(1, 0);
    const float vc = d1 * d4 - d3 * d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0)
        return at(d1 / (d1 - d3), 0);
    float cp[3];
    sub(p, c, cp);
    const float d5 = dot(ab, cp), d6 = dot(ac, cp);
    if (d6 >= 0 && d5 <= d6)
        return at(0, 1);
    const float vb = d5 * d2 - d1 * d6;
    if (vb <= 0 && d2 >= 0 && d6 <= 0)
        return at(0, d2 / (d2 - d6));
    const float va = d3 * d6 - d5 * d4;
    if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) {
        const float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        return at(1 - w, w);
    }
    const float denom = 1.0f / (va + vb + vc);
    return at(vb * denom, vc * denom);
}

// ---- --rest ----
int WriteRest(const std::string& dir) {
    auto put = [&](unsigned count, unsigned start, const int* bones, int n) {
        std::vector<float> palette(4096 / sizeof(float), 0.0f);
        for (size_t b = 0; b < palette.size() / 12; ++b)
            palette[b * 12] = palette[b * 12 + 5] = palette[b * 12 + 10] = 1.0f;
        if (!m320alone::PaletteAtRest(bones, n, palette.data()))
            return false;
        const std::string stem = dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
        if (!std::ifstream(stem + "vb0.bin")) {
            std::printf("m320alonetest --rest: no dump %u/%u in %s (gamesounds --mesh %s --out %s first)\n", count, start, dir.c_str(), m320alone::kMesh,
                        dir.c_str());
            return false;
        }
        std::ofstream o(stem + "bones.bin", std::ios::binary);
        o.write(reinterpret_cast<const char*>(palette.data()), static_cast<std::streamsize>(palette.size() * sizeof(float)));
        std::printf("m320alonetest --rest: %sbones.bin\n", stem.c_str());
        return static_cast<bool>(o);
    };
    const bool ok = put(m320alone::kBody, m320alone::kBodyStart, m320alone::kBodyBones, 4) &&
                    put(m320alone::kRoundCount, m320alone::kRoundStart, m320alone::kRoundBones, 1) &&
                    put(m320alone::kDepth, m320alone::kDepth, m320alone::kDepthBones, 5);
    return ok ? 0 : 1;
}

// ---- a1 ----
void A1() {
    bool all = true;
    for (const int* list : {m320alone::kBodyBones, m320alone::kRoundBones, m320alone::kDepthBones})
        for (int i = 0; i < (list == m320alone::kBodyBones ? 4 : list == m320alone::kRoundBones ? 1 : 5); ++i)
            all = all && m320alone::RestOf(list[i]) != nullptr;
    Check(all, "a1 every skeleton bone of its three sections has a rest (the blueprint's Mesh3pTransforms)");
    float pal[5 * 12];
    const bool made = m320alone::PaletteAtRest(m320alone::kDepthBones, 5, pal);
    bool turns = made;
    for (int i = 0; made && i < 5; ++i) {
        const float* m = pal + i * 12;
        const float* at = m320alone::RestOf(m320alone::kDepthBones[i]);
        turns = turns && m[0] == 1 && m[5] == 1 && m[10] == 1 && m[1] == 0 && m[2] == 0 && m[4] == 0 && m[6] == 0 && m[8] == 0 && m[9] == 0 &&
                m[3] == at[0] && m[7] == at[1] && m[11] == at[2];
    }
    Check(turns, "a1 PaletteAtRest: each bone the identity turn at its rest place (the depth pass's five)");
    const int unknown[2] = {1, 23};  // (skeleton 23 is no bone of its sections)
    Check(!m320alone::PaletteAtRest(unknown, 2, pal), "a1 PaletteAtRest refuses a bone with no rest");
    Check(m320alone::kBodyBones[0] == 1 && m320alone::kBodyBones[2] == 7 && m320alone::kDepthBones[4] == 8 && m320alone::kRoundBones[0] == 8 &&
              m320alone::kFrameBone == 0 && m320alone::kBarrelBone == 2 && m320alone::kDepthRoundBone == 4,
          "a1 the sections' bone lists: the body {1, 4, 7, 9} (the frame its palette 0, the barrel 2), the round {8}, the depth pass {1, 4, 7, 9, 8}");
    const float* frame = m320alone::RestOf(1);
    Check(frame && frame[0] == 0 && frame[1] == 0 && frame[2] == 0, "a1 the frame's rest is the identity: its vertices are the gun's own frame");
}

// ---- a2 ----
void A2(const std::string& dir) {
    std::vector<Vertex> body, round;
    std::vector<float> palette;
    std::vector<std::array<int, 3>> tris;
    if (!LoadPosed(dir, m320alone::kBody, m320alone::kBodyStart, body, &palette, &tris) ||
        !LoadPosed(dir, m320alone::kRoundCount, m320alone::kRoundStart, round)) {
        Skip("a2 the mesh at rest (no build\\mesh_12450_0_* or mesh_1440_12450_*: gamesounds --mesh weapons/gadgets/m320/m320_1p_mesh --out build, then "
             "m320alonetest --rest build)");
        return;
    }
    // The palettes at rest, not the identity gamesounds writes: every bone of its four the identity turn at its rest place (m320alone::PaletteAtRest's).
    // The identity (data step 1 alone): a skip, step 2 not run yet. Anything else (a dumpown of the game's posed frame written over it, R8): a FAIL, so
    // its checks never skip unseen (the review of 2026-12-02).
    float rest[4 * 12];
    const bool made = m320alone::PaletteAtRest(m320alone::kBodyBones, 4, rest);
    bool atRest = made && palette.size() >= 48, identity = palette.size() >= 48;
    for (size_t i = 0; i < 48 && i < palette.size(); ++i) {
        const size_t j = i % 12;  // (a bone's 3x4, rows: its turn's diagonal at 0, 5 and 10)
        atRest = atRest && std::fabs(palette[i] - rest[i]) <= 1e-6f;
        identity = identity && palette[i] == (j == 0 || j == 5 || j == 10 ? 1.0f : 0.0f);
    }
    if (!atRest && identity) {
        Skip("a2 the mesh at rest (build\\mesh_12450_0_bones.bin is the identity: m320alonetest --rest build first)");
        return;
    }
    if (!atRest) {
        Check(false, "a2 build\\mesh_12450_0_bones.bin is neither the identity nor the rest: a palette of the game's (a dumpown over the data steps' "
                     "file: javelin.md R8 moves them aside first); run the data steps 1 and 2 again");
        return;
    }
    bool whole = true;
    for (const Vertex& v : body)
        whole = whole && v.weightSum >= 250 && v.weightSum <= 260;
    Check(whole && body.size() == 4908, "a2 its 4908 vertices, every one's weights whole (250-260)");
    std::vector<Vertex> barrel;
    for (const Vertex& v : body)
        if (v.bone == m320alone::kBarrelBone)
            barrel.push_back(v);
    // Rings across z: its breech (z 0.257-0.277), 4 cm on (0.30-0.32), its muzzle's last 3 mm.
    float zmin = 1e9f, zmax = -1e9f;
    for (const Vertex& v : barrel)
        zmin = std::fmin(zmin, v.p[2]), zmax = std::fmax(zmax, v.p[2]);
    Check(std::fabs(zmin - m320alone::kBreechZ) < 0.001f && std::fabs(zmax - m320alone::kMuzzleZ) < 0.001f,
          "a2 the barrel from its breech (z 0.257) to its muzzle (z 0.537), within 1 mm");
    int ringsOn = 0, rings = 0;
    char words[256] = "";
    const float bands[3][2] = {{0.257f, 0.277f}, {0.30f, 0.32f}, {zmax - 0.003f, zmax + 0.001f}};
    for (const auto& b : bands) {
        std::vector<std::pair<double, double>> pts;
        for (const Vertex& v : barrel)
            if (v.p[2] >= b[0] && v.p[2] < b[1])
                pts.emplace_back(v.p[0], v.p[1]);
        double cx = 0, cy = 0, r = 0;
        if (Circle(pts, cx, cy, r)) {
            ++rings;
            const double off = std::hypot(cx - m320alone::kBore[0], cy - m320alone::kBore[1]);
            ringsOn += off < 0.0005 ? 1 : 0;
            char one[80];
            std::snprintf(one, sizeof(one), "%s(%.4f %.4f) r %.4f", rings > 1 ? ", " : "", cx, cy, r);
            std::strncat(words, one, sizeof(words) - std::strlen(words) - 1);
        }
    }
    char what[400];
    std::snprintf(what, sizeof(what), "a2 its bore's line at (%.4f %.4f) along z: %d of 3 rings across it within 0.5 mm of it (%s)", m320alone::kBore[0],
                  m320alone::kBore[1], ringsOn, words);
    Check(rings == 3 && ringsOn == 3, what);
    float rz0 = 1e9f, rz1 = -1e9f, rx = 0, ry = 0;
    for (const Vertex& v : round)
        rz0 = std::fmin(rz0, v.p[2]), rz1 = std::fmax(rz1, v.p[2]), rx += v.p[0], ry += v.p[1];
    rx /= static_cast<float>(round.size()), ry /= static_cast<float>(round.size());
    std::snprintf(what, sizeof(what), "a2 the round in the chamber: its base z %.4f, its nose %.4f (kRoundBase %.3f, kRoundNose %.3f), its middle (%.4f %.4f) "
                  "within 1.5 mm of the bore's line", rz0, rz1, m320alone::kRoundBase, m320alone::kRoundNose, rx, ry);
    Check(std::fabs(rz0 - m320alone::kRoundBase) < 0.001f && std::fabs(rz1 - m320alone::kRoundNose) < 0.001f &&
              std::hypot(rx - m320alone::kBore[0], ry - m320alone::kBore[1]) < 0.0015f,
          what);
    float sx0 = 1e9f, sx1 = -1e9f, sy0 = 1e9f;
    for (const Vertex& v : body)
        if (v.bone == m320alone::kSightBone)
            sx0 = std::fmin(sx0, v.p[0]), sx1 = std::fmax(sx1, v.p[0]), sy0 = std::fmin(sy0, v.p[1]);
    Check(sx0 > 0.025f && sx1 < 0.055f && sy0 > 0.125f, "a2 the leaf sight folded on the receiver's LEFT (x 0.028 to 0.051), over the barrel (y from 0.131)");
    // The stand-ins: the right palm by the pistol grip (a frame vertex below the receiver within 3 cm), the left under the piece below the barrel.
    auto nearest = [&](const float* at, int bone) {
        float best = 1e9f;
        for (const auto& t : tris)
            if (body[t[0]].bone == bone && body[t[1]].bone == bone && body[t[2]].bone == bone)
                best = std::fmin(best, PointTriangle(at, body[t[0]].p, body[t[1]].p, body[t[2]].p));
        return best;
    };
    const float right = nearest(m320alone::kStandInRightPalm, m320alone::kFrameBone), left = nearest(m320alone::kStandInLeftPalm, m320alone::kLatchBone);
    std::snprintf(what, sizeof(what), "a2 the stand-in palms on the gun: the right %.1f mm from the frame's surface (its grip), the left %.1f mm from the "
                  "piece under the barrel (each within 2 cm)", right * 1000.0f, left * 1000.0f);
    Check(right < 0.02f && left < 0.02f, what);
}

// ---- a3 ----
void A3() {
    const std::string skin = ReadText("src\\skin.cpp");
    if (skin.empty()) {
        Skip("a3 skin.cpp's lines (src\\skin.cpp not there: run from the project folder or the worktree)");
        return;
    }
    // (A tree without the standalone M320 at all, main before this lane's merge, is another tree's sources: its checks there are the merge's.)
    if (skin.find("#include \"m320alone.h\"") == std::string::npos) {
        Skip("a3 the sources there are a tree without the standalone M320 (src\\skin.cpp includes no m320alone.h: main before this lane's merge): run "
             "from the worktree");
        return;
    }
    Check(skin.find("m320alone::kShape, m320alone::kBodyStart, -1, 0, 0.0f, !m320alone::kPalmsMeasured, !m320alone::kEyeMeasured, kOptInM320Alone}") !=
              std::string::npos,
          "a3 skin.cpp's row: opt-in (kOptInM320Alone), its palms learned, no zoomed eye");
    Check(skin.find("    case kOptInM320Alone:\n        return g_m320Alone.load(std::memory_order_relaxed);") != std::string::npos,
          "a3 KindOn: the row the mod's only with weapon.txt m320alone");
    Check(skin.find("{m320alone::kBody, m320alone::kRoundCount, m320alone::kRoundStart},") != std::string::npos,
          "a3 kHeldParts: its round (1440/12450) drawn with it from its first draw");
    Check(skin.find("weaponwords::WordAt(line, \"m320alone\")") != std::string::npos, "a3 the reader takes \"m320alone\" where it stands alone");
    Check(skin.find("} else if (t.gun && kind.spreadGun == kM320AloneGun) {") != std::string::npos,
          "a3 its grenade's start the game's own (no writer: as the underbarrel's)");
    const std::string hands = ReadText("src\\hands.cpp");
    // (Its row's body known through main's skin::HeldBodyOn since the SCAR-H's merge: KindOn of the opt-in row with that body.)
    Check(hands.find("    return body && body->spec && skin::HeldBodyOn(row->body) ? row->body : 0;") != std::string::npos &&
              hands.find("HeldRowOn") == std::string::npos &&
              skin.find("        if (kind.optIn && kind.bodyIndices == body)\n            return KindOn(kind);") != std::string::npos &&
              hands.find("out[k].known = out[k].carried && ProfileIdOfRow(row) != 0 && !UnderbarrelSlot(k, row);") != std::string::npos,
          "a3 hands.cpp: its row's body known only with m320alone on (skin::HeldBodyOn), and never Rock's underbarrel M320 in slot 2 (its blueprint's "
          "name finds the standalone's row)");
    Check(weaponwords::WordAt("m320alone 1", "m320alone") != nullptr && weaponwords::WordAt("m320byhand 1", "m320alone") == nullptr &&
              weaponwords::WordAt("m320alone 1", "m320byhand") == nullptr,
          "a3 the word stands alone: the underbarrel's m320byhand isn't it, nor it the underbarrel's");
}

// ---- a4 ----
void A4() {
    Check(gunprofile::RowOf("m320alone") == gunprofile::kM320AloneRow && gunprofile::kM320AloneRow == 21 && gunprofile::RowOf("scarh") == 19 &&
              gunprofile::RowOf("javelin") == gunprofile::kJavelinRow && gunprofile::kJavelinRow == 20 &&
              std::strcmp(gunprofile::NameOf("m320alone"), "M320") == 0,
          "a4 gunprofile.h: its name row (\"M320\"), 21 (after the SCAR-H's 19 and the Javelin's 20)");
    // Its own recoil row (kick.tsv's "M320": by its blueprint, its body and its shape), a placeholder kick of its own (design 6's 4 cm and 6 degrees, till
    // its fire clip is recorded); Rock and a Hard Place's underbarrel M320 its own row by its name (recoilrun.cpp's M320Name), the recording it always had:
    // the standalone's measured kick goes into its own row without touching a finished mission's (the review of 2026-12-02).
    const recoilguns::Row* row = recoilguns::ByName("Weapons/Gadgets/M320/M320");
    const recoilguns::Row* under = recoilguns::ByName("M320 (under the M416)");
    Check(row && row->kind == recoil::Kind::kM320 && row == recoilguns::ByBody(m320alone::kBody) && row == recoilguns::ByShape(m320alone::kShape) &&
              std::fabs(row->kick.back.peak - 0.04f) < 1e-6f && std::fabs(row->kick.rise.peak - 6.0f) < 1e-6f,
          "a4 recoilguns.h: its own M320 row by its blueprint, its body 12450 and its shape, kind m320, its own placeholder kick (4 cm, 6 degrees)");
    Check(under && row && under != row && under->kind == recoil::Kind::kM320 && under->body == 0 && !under->shape &&
              std::strcmp(under->blueprint, row->blueprint) == 0 &&
              std::fabs(under->kick.back.peak - 0.027f) < 1e-6f && std::fabs(under->kick.rise.peak - 4.75f) < 1e-6f &&
              &recoilguns::Default(recoil::Kind::kM320) == under,
          "a4 recoilguns.h: the underbarrel's row of its own by its name, the same data, its recorded kick as before (2.7 cm, 4.75 drawn to 5.8 degrees), "
          "no body, the kind's default");
    const gunbodies::Body* body = gunbodies::For("m320alone");
    Check(body && body->spec && body->spec->massEmpty > 1.0f && body->spec->massEmpty < 2.0f,
          "a4 gunbodies.h: its loose body (gunbodyfit's, from its dump at rest: the merge's data steps)");
}

}  // namespace

int main(int argc, char** argv) {
    if (argc > 2 && std::strcmp(argv[1], "--rest") == 0)
        return WriteRest(argv[2]);
    const std::string dir = argc > 1 ? argv[1] : "build";
    A1();
    A2(dir);
    A3();
    A4();
    std::printf("m320alonetest: %d of %d passed, %d skipped\n", g_counted - g_failed, g_counted, g_skipped);
    return g_failed;
}
