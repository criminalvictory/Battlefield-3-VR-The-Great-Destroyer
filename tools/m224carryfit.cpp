// The M224 mortar carried in the hands (docs/research/m224-carry.md section 8): the game's own carry read from its recording, the hold the mod draws
// it with. Reads build\survey\M224_carry.bin (weapon.txt "allrec 8" while walking with the mortar at Operation Guillotine's start, 2026-12-02: the
// Guillotine run's R2) and the mortar's first-person mesh (build\gamemesh\m224_sponly_1p_mesh, gamesounds --mesh), and says:
//   - the mortar's parts: its body draw's bones, each with its vertices' count and extents in the mesh's own space (which one is the tube and baseplate);
//   - every frame and eye the mortar's body (13155/0) and the Marines' gloves (13755/15051) were both recorded: the mortar's frame bone on the game's
//     right palm (bone 32) and left palm (bone 1), how still each is through the walk, and where each palm's middle sits on the mortar's mesh (the
//     nearest part of it, its distance);
//   - the game's own hands on it, each finger's bone relative to its palm (as knifehand.h's tables), and how much they move through the walk.
// With "header <file>" it writes those rows (the frame most like the walk's middle) as src\m224hold.h's numbers.
// Built with the project (CMakeLists.txt's m224carryfit); run from the project's folder:
//   build\m224carryfit [recording] [mesh folder] [header <file>]   (the defaults: build\survey\M224_carry.bin, build\gamemesh\m224_sponly_1p_mesh)
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace {

std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}
std::string ReadText(const std::string& path) {
    const auto b = ReadAll(path);
    return std::string(b.begin(), b.end());
}
float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}

// 3x4 rows (rotation | translation), as the game's palettes.
using M = std::array<double, 12>;
M Compose(const M& a, const M& b) {
    M o{};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            o[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        o[i * 4 + 3] = a[i * 4] * b[3] + a[i * 4 + 1] * b[7] + a[i * 4 + 2] * b[11] + a[i * 4 + 3];
    }
    return o;
}
bool Invert(const M& m, M& o) {
    const double a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g = m[8], h = m[9], i = m[10];
    const double det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    if (!std::isfinite(det) || std::fabs(det) < 1e-12)
        return false;
    const double r[9] = {(e * i - f * h) / det, (c * h - b * i) / det, (b * f - c * e) / det, (f * g - d * i) / det, (a * i - c * g) / det,
                         (c * d - a * f) / det, (d * h - e * g) / det, (b * g - a * h) / det, (a * e - b * d) / det};
    for (int k = 0; k < 3; ++k) {
        o[k * 4] = r[k * 3], o[k * 4 + 1] = r[k * 3 + 1], o[k * 4 + 2] = r[k * 3 + 2];
        o[k * 4 + 3] = -(r[k * 3] * m[3] + r[k * 3 + 1] * m[7] + r[k * 3 + 2] * m[11]);
    }
    return true;
}
void Transform(const M& m, const double* p, double* out) {
    for (int i = 0; i < 3; ++i)
        out[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
}
// The angle (degrees) between two rotations' 3x3 parts (rigid ones).
double AngleBetween(const M& a, const M& b) {
    double tr = 0;
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 3; ++k)
            tr += a[i * 4 + k] * b[i * 4 + k];
    return std::acos(std::clamp((tr - 1.0) / 2.0, -1.0, 1.0)) * 57.29578;
}
double Dist(const M& a, const M& b) {
    const double d[3] = {a[3] - b[3], a[7] - b[7], a[11] - b[11]};
    return std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}
bool Rigid(const M& m) {
    for (int i = 0; i < 3; ++i) {
        const double n = std::sqrt(m[i * 4] * m[i * 4] + m[i * 4 + 1] * m[i * 4 + 1] + m[i * 4 + 2] * m[i * 4 + 2]);
        if (!(n > 0.95 && n < 1.05))
            return false;
    }
    return true;
}


// The nearest point of a triangle to p (Ericson's).
void Closest(const double* p, const double* a, const double* b, const double* c, double* out) {
    auto sub = [](const double* x, const double* y, double* o) { o[0] = x[0] - y[0], o[1] = x[1] - y[1], o[2] = x[2] - y[2]; };
    auto dot = [](const double* x, const double* y) { return x[0] * y[0] + x[1] * y[1] + x[2] * y[2]; };
    auto set = [&](const double* base, const double* d, double t) { for (int k = 0; k < 3; ++k) out[k] = base[k] + d[k] * t; };
    double ab[3], ac[3], ap[3], bp[3], cp[3], bc[3];
    sub(b, a, ab), sub(c, a, ac), sub(p, a, ap);
    const double d1 = dot(ab, ap), d2 = dot(ac, ap);
    if (d1 <= 0 && d2 <= 0) return set(a, ab, 0);
    sub(p, b, bp);
    const double d3 = dot(ab, bp), d4 = dot(ac, bp);
    if (d3 >= 0 && d4 <= d3) return set(b, ab, 0);
    const double vc = d1 * d4 - d3 * d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) return set(a, ab, d1 / (d1 - d3));
    sub(p, c, cp);
    const double d5 = dot(ab, cp), d6 = dot(ac, cp);
    if (d6 >= 0 && d5 <= d6) return set(c, ab, 0);
    const double vb = d5 * d2 - d1 * d6;
    if (vb <= 0 && d2 >= 0 && d6 <= 0) return set(a, ac, d2 / (d2 - d6));
    const double va = d3 * d6 - d5 * d4;
    sub(c, b, bc);
    if (va <= 0 && d4 - d3 >= 0 && d5 - d6 >= 0) return set(b, bc, (d4 - d3) / ((d4 - d3) + (d5 - d6)));
    const double den = 1 / (va + vb + vc), v = vb * den, w = vc * den;
    for (int k = 0; k < 3; ++k) out[k] = a[k] + ab[k] * v + ac[k] * w;
}

struct Rec {
    int kind, frame, eye, start, ms, bones;
    std::vector<float> m;
};
M Bone(const Rec& r, int b) {
    M o{};
    for (int k = 0; k < 12; ++k)
        o[k] = r.m[b * 12 + k];
    return o;
}

constexpr int kBody = 13155, kBodyStart = 0, kGloves = 13755, kGlovesStart = 15051;
constexpr int kRightPalmBone = 32, kLeftPalmBone = 1, kRightFirst = 23, kRightBones = 22, kLeftBones = 23;
const double kRightPalm[3] = {-0.505, 1.129, 0.150}, kLeftPalm[3] = {0.537, 1.098, 0.207};  // skin.cpp's palms' middles in the gloves' bind space

struct Vtx {
    double p[3];
    int bone;
};

}  // namespace

int main(int argc, char** argv) {
    const std::string rec = argc > 1 ? argv[1] : "build\\survey\\M224_carry.bin";
    const std::string meshDir = argc > 2 ? argv[2] : "build\\gamemesh\\m224_sponly_1p_mesh";
    const std::string header = argc > 4 && std::string(argv[3]) == "header" ? argv[4] : "";

    // ---- The mesh: the body draw's vertices, each with its heaviest bone (in the mesh's own space, as the palette moves it). ----
    std::vector<Vtx> verts;
    std::vector<std::array<int, 3>> tris;  // the body's triangles (verts' indices)
    {
        const std::string stem = meshDir + "\\mesh_13155_0_";
        const std::string dump = ReadText(stem + "dump.txt");
        const auto vb = ReadAll(stem + "vb0.bin"), ib = ReadAll(stem + "ib.bin");
        unsigned stride = 0, offset = 0;
        const char* vbLine = std::strstr(dump.c_str(), "vb 0 stride ");
        if (!vbLine || std::sscanf(vbLine, "vb 0 stride %u offset %u", &stride, &offset) != 2 || !stride) {
            std::printf("no mesh at %s\n", stem.c_str());
            return 1;
        }
        std::vector<int> seen(vb.size() / stride + 1, -1);
        std::array<int, 3> tri{};
        for (unsigned i = 0; i < 13155; ++i) {
            uint16_t v = 0;
            std::memcpy(&v, &ib[i * 2], 2);
            const size_t at = offset + static_cast<size_t>(v) * stride;
            if (at + 16 > vb.size())
                continue;
            if (seen[(at - offset) / stride] >= 0) {
                tri[i % 3] = seen[(at - offset) / stride];
                if (i % 3 == 2)
                    tris.push_back(tri);
                continue;
            }
            seen[(at - offset) / stride] = static_cast<int>(verts.size());
            tri[i % 3] = static_cast<int>(verts.size());
            if (i % 3 == 2)
                tris.push_back(tri);
            uint16_t h[3];
            std::memcpy(h, &vb[at], 6);
            Vtx x{{Half(h[0]), Half(h[1]), Half(h[2])}, -1};
            int most = -1;
            for (int k = 0; k < 4; ++k) {
                const int b = vb[at + 8 + k], w = vb[at + 12 + k];
                if (w > most)
                    most = w, x.bone = b;
            }
            verts.push_back(x);
        }
    }
    std::map<int, std::array<double, 7>> parts;  // bone: count, lo xyz, hi xyz
    for (const Vtx& v : verts) {
        auto it = parts.find(v.bone);
        if (it == parts.end())
            it = parts.emplace(v.bone, std::array<double, 7>{0, 1e9, 1e9, 1e9, -1e9, -1e9, -1e9}).first;
        auto& a = it->second;
        a[0] += 1;
        for (int k = 0; k < 3; ++k)
            a[1 + k] = std::min(a[1 + k], v.p[k]), a[4 + k] = std::max(a[4 + k], v.p[k]);
    }
    std::printf("The mortar's body (13155/0): %zu vertices\n", verts.size());
    int frameBone = -1;
    double most = 0;
    for (const auto& [b, a] : parts) {
        std::printf("  bone %2d: %5.0f vertices, x %.3f to %.3f, y %.3f to %.3f, z %.3f to %.3f (m, the mesh's space)\n", b, a[0], a[1], a[4], a[2], a[5],
                    a[3], a[6]);
        if (a[0] > most)
            most = a[0], frameBone = b;
    }
    std::printf("  its frame: bone %d (the most vertices)\n", frameBone);

    // ---- The recording ----
    std::vector<Rec> body, gloves, bombs;
    std::map<std::pair<int, int>, int> kinds;
    {
        std::ifstream f(rec, std::ios::binary);
        if (!f) {
            std::printf("no recording at %s\n", rec.c_str());
            return 1;
        }
        int32_t h[8];
        while (f.read(reinterpret_cast<char*>(h), sizeof(h))) {
            Rec r{h[0], h[1], h[2], h[3], h[6], h[7], {}};
            if (r.bones < 0 || r.bones > 512)
                break;
            r.m.resize(static_cast<size_t>(r.bones) * 12);
            if (!f.read(reinterpret_cast<char*>(r.m.data()), r.m.size() * 4))
                break;
            ++kinds[{r.kind, r.start}];
            if (r.kind == kBody && r.start == kBodyStart)
                body.push_back(std::move(r));
            else if (r.kind == kGloves && r.start == kGlovesStart)
                gloves.push_back(std::move(r));
            else if (r.kind == 696 && r.start == 13155)
                bombs.push_back(std::move(r));
        }
    }
    std::printf("The recording %s: %zu kinds of draw\n", rec.c_str(), kinds.size());
    for (const auto& [k, n] : kinds)
        if (n >= 20)
            std::printf("  %d/%d: %d records\n", k.first, k.second, n);
    // Pairs: the same frame and eye.
    std::map<std::pair<int, int>, size_t> gl;
    for (size_t i = 0; i < gloves.size(); ++i)
        gl[{gloves[i].frame, gloves[i].eye}] = i;
    struct Pair {
        size_t b, g;
        M relR, relL, palms;
        int ms;
    };
    std::vector<Pair> pairs;
    for (size_t i = 0; i < body.size(); ++i) {
        auto it = gl.find({body[i].frame, body[i].eye});
        if (it == gl.end())
            continue;
        const Rec& g = gloves[it->second];
        if (g.bones < 45 || body[i].bones <= frameBone)
            continue;
        const M frame = Bone(body[i], frameBone), rp = Bone(g, kRightPalmBone), lp = Bone(g, kLeftPalmBone);
        if (!Rigid(frame) || !Rigid(rp) || !Rigid(lp))
            continue;
        M irp, ilp;
        if (!Invert(rp, irp) || !Invert(lp, ilp))
            continue;
        pairs.push_back({i, it->second, Compose(irp, frame), Compose(ilp, frame), Compose(irp, lp), body[i].ms});
    }
    std::printf("Pairs (the body and the gloves of one frame and eye): %zu, %d to %d ms\n", pairs.size(), pairs.empty() ? 0 : pairs.front().ms,
                pairs.empty() ? 0 : pairs.back().ms);
    if (pairs.empty())
        return 1;
    // The walk's middle: per element medians of each rel; the pair nearest them all.
    auto median = [&](auto get) {
        M o{};
        for (int k = 0; k < 12; ++k) {
            std::vector<double> v;
            for (const Pair& p : pairs)
                v.push_back(get(p)[k]);
            std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
            o[k] = v[v.size() / 2];
        }
        return o;
    };
    const M medR = median([](const Pair& p) { return p.relR; }), medL = median([](const Pair& p) { return p.relL; }),
            medP = median([](const Pair& p) { return p.palms; });
    size_t best = 0;
    double bestScore = 1e9;
    double spreadR = 0, spreadL = 0, angR = 0, angL = 0, spreadP = 0, angP = 0;
    for (size_t i = 0; i < pairs.size(); ++i) {
        const Pair& p = pairs[i];
        const double s = Dist(p.relR, medR) + Dist(p.relL, medL) + 0.002 * (AngleBetween(p.relR, medR) + AngleBetween(p.relL, medL));
        if (s < bestScore)
            bestScore = s, best = i;
        spreadR = std::max(spreadR, Dist(p.relR, medR)), spreadL = std::max(spreadL, Dist(p.relL, medL));
        angR = std::max(angR, AngleBetween(p.relR, medR)), angL = std::max(angL, AngleBetween(p.relL, medL));
        spreadP = std::max(spreadP, Dist(p.palms, medP)), angP = std::max(angP, AngleBetween(p.palms, medP));
    }
    // How many are near the middle (the walk's steady carry vs its moments off it).
    int nearR = 0, nearL = 0;
    for (const Pair& p : pairs) {
        nearR += Dist(p.relR, medR) < 0.005 && AngleBetween(p.relR, medR) < 2.0;
        nearL += Dist(p.relL, medL) < 0.005 && AngleBetween(p.relL, medL) < 2.0;
    }
    std::printf("The mortar's frame on the game's right palm: at most %.1f mm and %.2f degrees off the walk's middle; %d of %zu within 5 mm and 2 degrees\n",
                spreadR * 1000, angR, nearR, pairs.size());
    std::printf("... on the left palm: at most %.1f mm and %.2f degrees off; %d of %zu within 5 mm and 2 degrees\n", spreadL * 1000, angL, nearL, pairs.size());
    std::printf("... the left palm on the right: at most %.1f mm and %.2f degrees off\n", spreadP * 1000, angP);
    const Pair& P = pairs[best];
    std::printf("The frame most like the walk's middle: frame %d eye %d at %d ms (%.1f mm, %.2f degrees from it)\n", body[P.b].frame, body[P.b].eye, P.ms,
                Dist(P.relR, medR) * 1000, AngleBetween(P.relR, medR));
    // The palms' middles on the mortar's frame (the mesh's space), and the nearest of its mesh.
    const Rec& G = gloves[P.g];
    const Rec& B = body[P.b];
    const M frame = Bone(B, frameBone);
    M iframe;
    Invert(frame, iframe);
    // Every vertex of the body posed as the game draws it this frame, into the frame's space.
    std::vector<std::array<double, 3>> posed(verts.size());
    for (size_t i = 0; i < verts.size(); ++i) {
        double world[3];
        Transform(Bone(B, verts[i].bone), verts[i].p, world);
        Transform(iframe, world, posed[i].data());
    }
    std::printf("The body as carried, on its frame (5 cm slices along its z: x and y extents, the parts):\n");
    for (double z0 = -0.40; z0 < 1.20; z0 += 0.05) {
        double lo[2] = {1e9, 1e9}, hi[2] = {-1e9, -1e9};
        int n = 0;
        std::map<int, int> bones;
        for (size_t i = 0; i < posed.size(); ++i)
            if (posed[i][2] >= z0 && posed[i][2] < z0 + 0.05) {
                ++n, ++bones[verts[i].bone];
                for (int k = 0; k < 2; ++k)
                    lo[k] = std::min(lo[k], posed[i][k]), hi[k] = std::max(hi[k], posed[i][k]);
            }
        if (!n)
            continue;
        std::printf("  z %+.2f: %4d, x %+.3f to %+.3f, y %+.3f to %+.3f, parts", z0, n, lo[0], hi[0], lo[1], hi[1]);
        for (const auto& [b, c] : bones)
            std::printf(" %d", b);
        std::printf("\n");
    }
    double palmOn[2][3];
    for (int side = 0; side < 2; ++side) {
        const M palm = Bone(G, side ? kRightPalmBone : kLeftPalmBone);
        double w[3];
        Transform(palm, side ? kRightPalm : kLeftPalm, w);
        Transform(iframe, w, palmOn[side]);
        double bestD = 1e9, at[3] = {};
        int bestBone = -1;
        for (const auto& t : tris) {
            double x[3];
            Closest(palmOn[side], posed[t[0]].data(), posed[t[1]].data(), posed[t[2]].data(), x);
            const double d = std::sqrt((x[0] - palmOn[side][0]) * (x[0] - palmOn[side][0]) + (x[1] - palmOn[side][1]) * (x[1] - palmOn[side][1]) +
                                       (x[2] - palmOn[side][2]) * (x[2] - palmOn[side][2]));
            if (d < bestD)
                bestD = d, bestBone = verts[t[0]].bone, std::memcpy(at, x, sizeof(at));
        }
        const M rel = Compose(iframe, palm);
        std::printf("The %s palm's middle on the mortar's frame: (%.4f %.4f %.4f); the body's surface %.1f mm off, part %d's at (%.4f %.4f %.4f); the palm "
                    "bone's axes on the frame: x (%.2f %.2f %.2f) y (%.2f %.2f %.2f) z (%.2f %.2f %.2f)\n",
                    side ? "right" : "left", palmOn[side][0], palmOn[side][1], palmOn[side][2], bestD * 1000, bestBone, at[0], at[1], at[2], rel[0], rel[4],
                    rel[8], rel[1], rel[5], rel[9], rel[2], rel[6], rel[10]);
    }
    // The bomb (696/13155) as drawn this frame, on the frame, and how near each palm is to it.
    for (const Rec& r : bombs)
        if (r.frame == B.frame && r.eye == B.eye) {
            const std::string stem = meshDir + "\\mesh_696_13155_";
            const std::string dump = ReadText(stem + "dump.txt");
            const auto vb = ReadAll(stem + "vb0.bin"), ib = ReadAll(stem + "ib.bin");
            unsigned stride = 0, offset = 0;
            const char* vbLine = std::strstr(dump.c_str(), "vb 0 stride ");
            if (!vbLine || std::sscanf(vbLine, "vb 0 stride %u offset %u", &stride, &offset) != 2 || !stride)
                break;
            double lo[3] = {1e9, 1e9, 1e9}, hi[3] = {-1e9, -1e9, -1e9}, nearest[2] = {1e9, 1e9};
            for (unsigned i = 0; i < 696; ++i) {
                uint16_t v = 0;
                std::memcpy(&v, &ib[(13155 + i) * 2], 2);
                const size_t at = offset + static_cast<size_t>(v) * stride;
                if (at + 16 > vb.size())
                    continue;
                uint16_t h[3];
                std::memcpy(h, &vb[at], 6);
                const double p[3] = {Half(h[0]), Half(h[1]), Half(h[2])};
                int bone = vb[at + 8], most = -1;
                for (int k = 0; k < 4; ++k)
                    if (vb[at + 12 + k] > most)
                        most = vb[at + 12 + k], bone = vb[at + 8 + k];
                double world[3], on[3];
                Transform(Bone(r, bone), p, world);
                Transform(iframe, world, on);
                for (int k = 0; k < 3; ++k)
                    lo[k] = std::min(lo[k], on[k]), hi[k] = std::max(hi[k], on[k]);
                for (int side = 0; side < 2; ++side)
                    nearest[side] = std::min(nearest[side], std::sqrt(std::pow(on[0] - palmOn[side][0], 2) + std::pow(on[1] - palmOn[side][1], 2) +
                                                                      std::pow(on[2] - palmOn[side][2], 2)));
            }
            std::printf("The bomb as drawn, on the frame: x %.3f to %.3f, y %.3f to %.3f, z %.3f to %.3f; the left palm's middle %.1f mm from its nearest "
                        "vertex, the right's %.1f\n",
                        lo[0], hi[0], lo[1], hi[1], lo[2], hi[2], nearest[0] * 1000, nearest[1] * 1000);
            break;
        }
    // The left hand's bones on its palm through the walk, each (the one that moves).
    {
        std::vector<M> first(kLeftBones);
        std::vector<double> spread(kLeftBones, 0.0);
        bool have = false;
        for (const Pair& p : pairs) {
            const Rec& g = gloves[p.g];
            M il;
            if (!Invert(Bone(g, kLeftPalmBone), il))
                continue;
            for (int b = 0; b < kLeftBones; ++b) {
                const M rel = Compose(il, Bone(g, b));
                if (!have)
                    first[b] = rel;
                else
                    spread[b] = std::max(spread[b], Dist(rel, first[b]));
            }
            have = true;
        }
        std::printf("The left hand's bones on its palm, the most each moved through the walk (mm):");
        for (int b = 0; b < kLeftBones; ++b)
            std::printf(" %d:%.1f", b, spread[b] * 1000);
        std::printf("\n");
    }
    // Every bone of the mortar on its frame this frame (its legs, sight, levers as the carry has them).
    std::printf("The mortar's bones on its frame (this frame):\n");
    for (const auto& [b, a] : parts) {
        const M rel = Compose(iframe, Bone(B, b));
        std::printf("  bone %2d at (%.4f %.4f %.4f), turned %.2f degrees\n", b, rel[3], rel[7], rel[11], AngleBetween(rel, M{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0}));
    }
    // The hands' tables on their palms: each bone relative to its palm (knifehand.h's way), and their spread through the walk.
    M right[kRightBones], left[kLeftBones];
    M irp, ilp;
    Invert(Bone(G, kRightPalmBone), irp);
    Invert(Bone(G, kLeftPalmBone), ilp);
    double rightMove = 0, leftMove = 0;
    for (int b = 0; b < kRightBones; ++b)
        right[b] = Compose(irp, Bone(G, kRightFirst + b));
    for (int b = 0; b < kLeftBones; ++b)
        left[b] = Compose(ilp, Bone(G, b));
    for (const Pair& p : pairs) {
        const Rec& g = gloves[p.g];
        M ir, il;
        if (!Invert(Bone(g, kRightPalmBone), ir) || !Invert(Bone(g, kLeftPalmBone), il))
            continue;
        for (int b = 0; b < kRightBones; ++b)
            if (b + kRightFirst != 37 && b + kRightFirst != 44)  // (not the wrist root nor the cuff: the arm's)
                rightMove = std::max(rightMove, Dist(Compose(ir, Bone(g, kRightFirst + b)), right[b]));
        for (int b = 0; b < kLeftBones; ++b)
            if (b != 0 && b != 22)
                leftMove = std::max(leftMove, Dist(Compose(il, Bone(g, b)), left[b]));
    }
    std::printf("The game's fingers on their palms through the walk: the right's move %.1f mm at most, the left's %.1f mm (the wrists and cuffs not counted)\n",
                rightMove * 1000, leftMove * 1000);
    std::printf("The left palm on the right (the walk's middle): (%.4f %.4f %.4f), the palms' middles %.1f cm apart\n", medP[3], medP[7], medP[11],
                std::sqrt(std::pow(palmOn[0][0] - palmOn[1][0], 2) + std::pow(palmOn[0][1] - palmOn[1][1], 2) + std::pow(palmOn[0][2] - palmOn[1][2], 2)) * 100);

    if (!header.empty()) {
        FILE* o = std::fopen(header.c_str(), "w");
        if (!o)
            return 1;
        auto row = [&](const M& m) {
            std::fprintf(o, "{");
            for (int k = 0; k < 12; ++k)
                std::fprintf(o, "%.6ff%s", m[k], k < 11 ? ", " : "");
            std::fprintf(o, "}");
        };
        std::fprintf(o, "// Made by tools\\m224carryfit.cpp from %s (frame %d, eye %d, %d ms: the frame most like the walk's middle) and %s.\n",
                     rec.c_str(), B.frame, B.eye, P.ms, meshDir.c_str());
        std::fprintf(o, "inline constexpr int kFrameBone = %d;\n", frameBone);
        std::fprintf(o, "inline constexpr float kFrameOnRightPalm[12] = ");
        row(P.relR);
        std::fprintf(o, ";\ninline constexpr float kFrameOnLeftPalm[12] = ");
        row(P.relL);
        std::fprintf(o, ";\ninline constexpr float kRightPalmOn[3] = {%.4ff, %.4ff, %.4ff};\n", palmOn[1][0], palmOn[1][1], palmOn[1][2]);
        std::fprintf(o, "inline constexpr float kLeftPalmOn[3] = {%.4ff, %.4ff, %.4ff};\n", palmOn[0][0], palmOn[0][1], palmOn[0][2]);
        std::fprintf(o, "inline constexpr float kRightHand[%d][12] = {\n", kRightBones);
        for (int b = 0; b < kRightBones; ++b) {
            std::fprintf(o, "    ");
            row(right[b]);
            std::fprintf(o, ",\n");
        }
        std::fprintf(o, "};\ninline constexpr float kLeftHand[%d][12] = {\n", kLeftBones);
        for (int b = 0; b < kLeftBones; ++b) {
            std::fprintf(o, "    ");
            row(left[b]);
            std::fprintf(o, ",\n");
        }
        std::fprintf(o, "};\n");
        std::fclose(o);
        std::printf("Wrote %s\n", header.c_str());
    }
    return 0;
}
