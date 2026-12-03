// The G3A3's sights (Uprising's drops: bare, the ACOG or the RX01) held to the game's own files, without the game: src/g3a3sights.h, src/rx01.h,
// src/sightmodels.h (tools/sightmodels.ps1's) and src/acog.h (the ACOG row the G3A3's ACOG takes), against the meshes in the game's files as gamesounds
// --mesh writes them (build\gamemesh\<mesh>\), the game's own dumps of the M416's ACOG (build\survey\M249ACOG_mesh_*, on the bridge M249) and of the G3A3
// and the marks scopemarks.h was baked from (build\mesh_*), the G3A3's blueprint and the zoom data (build\gamedata\: the public dump of the game's data,
// docs/research/g3a3-sights.md), and skin.cpp's own lines (its rows of the G3A3 and the AKS-74u, the RX01's registration). Reads only.
//   g1  the tables: every number finite; the sockets on one rail height; the ACOG's power the 4x zoom level's and its marks' projection the one kAcog was
//       baked with; the RX01's projections from its FOVs, its row of the G3A3's (rx01::kOnGuns) the G3A3's own; its draws distinct from the ACOG's and the
//       gun's; the rail's two draws; every row of skin.cpp's kHeldSights against every other: no sight's own draw a body, the only own draw two rows share
//       the Kobra's and the RX01's glass (210/0); the RX01's hull corners in src/gunbodies.h
//   g2  the meshes (SKIP without build\gamemesh): the G3A3's ACOG mesh the M416's ACOG byte for byte (its six draws acog.h's; the zoomed model's marks the
//       ones kAcog was made from); the G3A3's own the game's dump of it; the rail's two draws; the rail at its socket on the receiver; the ACOG and the RX01
//       on the rail; the RX01's four draws; its glass round its eyepiece's line, the eyepiece its middle nearest the eye, the radius taking in its rim;
//       its ring; its dot (sightmodels::kRx01Dot) the mesh's own, round the eyepiece's line
//   g3  the game's data (SKIP without build\gamedata): the G3A3's sockets where g3a3sights.h has them, on Wep_Root, unturned, each naming the meshes said;
//       the ACOG's meshes the M416's own; its zoom modifiers (the ACOG Aim_Default_4x and 15, the RX01 none and 17), the gun's own controller, the zoom
//       levels' FOVs (17.2, 40); the M416's ACOG the same 4x and 15
//   g4  the line (skin.cpp's rows, src/lensaxes.h as scopezoom's shader reads it): HeldSight's gunsLine off by default, as before (the rows measured
//       along the gun's z keep it), on in the ACOG's row and the RX01's, and weapon.txt "sightsline 1" sets it for every row (0, the default, as
//       before); on the G3A3 the ACOG's lens and its bullets' start one line; the RX01's glass its bullets' line; the AKS-74u's Kobra: by default its dot
//       lies 7.3 mrad off its bullets' line, as it always did, with "sightsline 1" on it and its glass showing what's round it; the ACOG's marks' middle
//       showing what's along its bullets' line, its axes as before; the reflex axes only for a reflex sight's row, never by the magnifying asked for
//       (the M416's ACOG at "scopepower 1.1" keeps a magnified sight's); with no fall every axis the gun's, bit for bit
//   g5  the RX01's lens by the gun: drawn where its row is measured (the G3A3's, 2026-12-02, the runbook's R3), refused on every other gun (a gun with no
//       row refused with its own reason, never another gun's dot; the registration in skin.cpp), and on the G3A3 too till weapon.txt "rx01lens 1" (off
//       by default: R5 films it first); the G3A3's row the run's numbers, its dot baked across on its middle (on its line within 0.5 mrad; as measured,
//       5.2 mm right of it, it would sit 31 mrad off); the bake the one scopemarks.ps1 makes (kKobraBright and kAcog's dark lines made again from their
//       dumps to 6e-6 of slope); the RX01's bake along the zoomed view's own forward: along z it is that bake to the bit, tilted by the gun's up with the
//       eye on the dot's line it puts the dot's middle on the view's line; with an eye where it's expected, a dot on the line
//   g6  the Kobra's marks' projection: the game's own 6.314 (FOV 18, read off its draw on the AKS-74u, K1), as the game's data has it on every Kobra the
//       campaign gives (unlocks.tsv: 18; the UMP-45's own 19, given by no level; the DAO-12's none of its own); kKobra's reach that bake's
//   g7  which row a shared own draw is (src/sightpick.h, as skin.cpp's SightOwnRow): at a change from a Kobra's gun to an RX01's, the RX01's glass is the
//       RX01's from its first body (the first row with its body within 2 frames, as before, gave the Kobra's); a tie the first row; none drawn lately none
// Usage: g3a3sighttest [<build folder> [<src folder> [<unlocks.tsv>]]] (build, src and tools\recoil\unlocks.tsv by default, from the project's folder).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "../src/acog.h"
#include "../src/aimrules.h"
#include "../src/g3a3sights.h"
#include "../src/lensaxes.h"
#include "../src/rx01.h"
#include "../src/scopemarks.h"
#include "../src/sightmodels.h"
#include "../src/sightpick.h"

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
bool Finite(const float* p, int n) {
    for (int i = 0; i < n; ++i)
        if (!std::isfinite(p[i]))
            return false;
    return true;
}

float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}
std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
bool Exists(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return f.good();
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

// ---- A mesh dump (weapon.txt "dump" or gamesounds --mesh): its vertex buffer's stride and offset, its indices; positions halves (or float32) at +0 ----
struct Point {
    float at[3];
    float uv[2];
    int vertex;
};
struct Dump {
    bool read = false;
    unsigned stride = 0, offset = 0;
    std::vector<uint8_t> vb, ib;
    std::vector<Point> order, unique;
};
std::string Mesh(const std::string& dir, unsigned count, unsigned start) {
    return dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_";
}
Dump Load(const std::string& prefix, unsigned count, unsigned start, int uvAt = 28, bool f32 = false) {
    Dump d;
    d.vb = ReadAll(prefix + "vb0.bin"), d.ib = ReadAll(prefix + "ib.bin");
    std::ifstream text(prefix + "dump.txt");
    std::string word;
    while (text >> word)
        if (word == "vb") {
            int slot = -1;
            std::string a, b;
            unsigned stride = 0, offset = 0;
            if (text >> slot >> a >> stride >> b >> offset && slot == 0)
                d.stride = stride, d.offset = offset;
            break;
        }
    if (d.vb.empty() || d.stride < 8 || d.ib.size() < static_cast<size_t>(start + count) * 2)
        return d;
    std::vector<int> seen(65536, 0);
    for (unsigned i = start; i < start + count; ++i) {
        uint16_t v;
        std::memcpy(&v, &d.ib[2 * static_cast<size_t>(i)], 2);
        const size_t o = d.offset + static_cast<size_t>(v) * d.stride;
        if (o + d.stride > d.vb.size())
            return d;
        Point p{};
        if (f32) {
            std::memcpy(p.at, &d.vb[o], 12);
        } else {
            uint16_t h[3];
            std::memcpy(h, &d.vb[o], 6);
            for (int k = 0; k < 3; ++k)
                p.at[k] = Half(h[k]);
        }
        if (uvAt >= 0 && uvAt + 4 <= static_cast<int>(d.stride)) {
            uint16_t uv[2];
            std::memcpy(uv, &d.vb[o + uvAt], 4);
            p.uv[0] = Half(uv[0]), p.uv[1] = Half(uv[1]);
        }
        p.vertex = v;
        d.order.push_back(p);
        if (!seen[v]) {
            seen[v] = 1;
            d.unique.push_back(p);
        }
    }
    d.read = true;
    return d;
}
// The sections a gamesounds --mesh folder has (one folder a mesh): each "mesh_<count>_<start>_dump.txt" in it, by its own lines ("draw <count> <start> 0 ...",
// "vb 0 stride <n> ...").
struct Section {
    unsigned count, start, stride;
};
std::vector<Section> Sections(const std::string& folder) {
    std::vector<Section> out;
    std::error_code error;
    for (const auto& entry : std::filesystem::directory_iterator(folder, error)) {
        const std::string name = entry.path().filename().string();
        if (name.rfind("mesh_", 0) != 0 || name.size() < 9 || name.compare(name.size() - 9, 9, "_dump.txt") != 0)
            continue;
        Section s{};
        bool draw = false;
        for (const std::string& line : Lines(entry.path().string())) {
            unsigned a = 0, b = 0;
            if (std::sscanf(line.c_str(), "draw %u %u", &a, &b) == 2)
                s.count = a, s.start = b, draw = true;
            else if (std::sscanf(line.c_str(), "vb 0 stride %u", &a) == 1)
                s.stride = a;
        }
        if (draw)
            out.push_back(s);
    }
    return out;
}
bool HasSection(const std::vector<Section>& s, unsigned count, unsigned start) {
    return std::any_of(s.begin(), s.end(), [&](const Section& x) { return x.count == count && x.start == start; });
}
struct Box {
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    void Add(const float* p) {
        for (int k = 0; k < 3; ++k)
            lo[k] = std::min(lo[k], p[k]), hi[k] = std::max(hi[k], p[k]);
    }
};
// A circle's middle and radius through points of one plane (least squares, Kasa's).
bool Circle(const std::vector<const float*>& p, float* middle, float& radius) {
    double a[3][4] = {};
    for (const float* q : p) {
        const double x = q[0], y = q[1], z = x * x + y * y, row[3] = {x, y, 1.0};
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j)
                a[i][j] += row[i] * row[j];
            a[i][3] += row[i] * z;
        }
    }
    for (int i = 0; i < 3; ++i) {
        int pivot = i;
        for (int r = i + 1; r < 3; ++r)
            if (std::fabs(a[r][i]) > std::fabs(a[pivot][i]))
                pivot = r;
        std::swap(a[i], a[pivot]);
        if (std::fabs(a[i][i]) < 1e-18)
            return false;
        for (int r = 0; r < 3; ++r)
            if (r != i) {
                const double f = a[r][i] / a[i][i];
                for (int c = i; c < 4; ++c)
                    a[r][c] -= f * a[i][c];
            }
    }
    const double cx = a[0][3] / a[0][0] / 2, cy = a[1][3] / a[1][1] / 2, c = a[2][3] / a[2][2];
    middle[0] = static_cast<float>(cx), middle[1] = static_cast<float>(cy);
    radius = static_cast<float>(std::sqrt(c + cx * cx + cy * cy));
    return std::isfinite(radius);
}

// ---- The game's data as the public dump writes it (an instance a line "<Type> <GUID>" at the margin, its fields indented by tabs) ----
struct Instance {
    std::string type, guid;
    std::vector<std::string> lines;  // its own, trimmed of the leading tabs
};
std::map<std::string, Instance> Instances(const std::string& path) {
    std::map<std::string, Instance> out;
    Instance* now = nullptr;
    for (const std::string& line : Lines(path)) {
        if (line.empty())
            continue;
        if (line[0] != '\t') {
            std::istringstream words(line);
            Instance i;
            words >> i.type >> i.guid;
            now = &(out[i.guid] = i);
            continue;
        }
        if (now)
            now->lines.push_back(line.substr(line.find_first_not_of('\t')));
    }
    return out;
}
// A field's value ("Name value"): the first such line, from the given one on.
std::string Field(const Instance& i, const std::string& name, size_t from = 0) {
    for (size_t k = from; k < i.lines.size(); ++k)
        if (i.lines[k].rfind(name + " ", 0) == 0)
            return i.lines[k].substr(name.size() + 1);
    return {};
}
// A LinearTransform's 12 numbers (right, up, forward, trans), the one whose header is "<name>::LinearTransform".
bool Transform(const Instance& i, const std::string& name, float* out) {
    for (size_t k = 0; k < i.lines.size(); ++k) {
        if (i.lines[k] != name + "::LinearTransform")
            continue;
        int got = 0;
        for (size_t j = k + 1; j < i.lines.size() && got < 12; ++j) {
            float v = 0.0f;
            char axis = 0;
            if (std::sscanf(i.lines[j].c_str(), "%c %f", &axis, &v) == 2 && (axis == 'x' || axis == 'y' || axis == 'z'))
                out[got++] = v;
        }
        return got == 12;
    }
    return false;
}
// The GUIDs listed under an array's header ("member(n) <GUID>" lines) up to the next field at the same depth.
std::vector<std::string> Members(const Instance& i, const std::string& header) {
    std::vector<std::string> out;
    for (size_t k = 0; k < i.lines.size(); ++k) {
        if (i.lines[k] != header)
            continue;
        for (size_t j = k + 1; j < i.lines.size() && i.lines[j].rfind("member(", 0) == 0; ++j) {
            const size_t space = i.lines[j].find(' ');
            if (space != std::string::npos)
                out.push_back(i.lines[j].substr(space + 1));
        }
        break;
    }
    return out;
}
// The last path part's GUID of a reference "path/GUID" and its path.
std::string GuidOf(const std::string& ref) {
    const size_t slash = ref.rfind('/');
    return slash == std::string::npos ? ref : ref.substr(slash + 1);
}
std::string PathOf(const std::string& ref) {
    const size_t slash = ref.rfind('/');
    return slash == std::string::npos ? ref : ref.substr(0, slash);
}
// The G3A3's (or the M416's) socket objects of one unlock: its SocketData's AvailableObjects, each a WeaponRegularSocketObjectData.
const Instance* SocketOf(const std::map<std::string, Instance>& all, const std::string& unlockPath) {
    for (const auto& [guid, i] : all)
        if (i.type == "SocketData" && PathOf(Field(i, "UnlockAsset")) == unlockPath)
            return &i;
    return nullptr;
}
// The modifiers of one unlock in the weapon's WeaponModifierData array: the GUIDs listed under its "UnlockAsset" line.
std::vector<std::string> ModifiersOf(const std::map<std::string, Instance>& all, const std::string& unlockPath) {
    std::vector<std::string> out;
    for (const auto& [guid, i] : all) {
        if (i.type != "SoldierWeaponData")
            continue;
        for (size_t k = 0; k < i.lines.size(); ++k) {
            if (i.lines[k].rfind("UnlockAsset ", 0) != 0 || PathOf(i.lines[k].substr(12)) != unlockPath)
                continue;
            for (size_t j = k + 1; j < i.lines.size() && i.lines[j].rfind("UnlockAsset ", 0) != 0 && i.lines[j].find("::WeaponModifierData") == std::string::npos; ++j) {
                if (i.lines[j].rfind("member(", 0) == 0) {
                    const size_t space = i.lines[j].find(' ');
                    if (space != std::string::npos)
                        out.push_back(i.lines[j].substr(space + 1));
                }
            }
        }
    }
    return out;
}
// One field of the only instance of a type in a file (a zoom level's FieldOfView, an aiming controller's second zoom level).
std::string OnlyField(const std::string& path, const std::string& type, const std::string& name) {
    for (const auto& [guid, i] : Instances(path))
        if (i.type == type)
            return Field(i, name);
    return {};
}

// ---- skin.cpp's own lines ----
// A row of kHeldKinds by its colour draw's index count: its frame bone, its up, its sights' line at its muzzle.
bool HeldKindRow(const std::vector<std::string>& skin, unsigned body, float& up, float* sights) {
    const std::string head = "    {" + std::to_string(body) + ", ";
    for (const std::string& line : skin) {
        if (line.rfind(head, 0) != 0)
            continue;
        unsigned b = 0;
        int frame = 0;
        if (std::sscanf(line.c_str(), " {%u, %d, %ff, {%ff, %ff, %ff}", &b, &frame, &up, &sights[0], &sights[1], &sights[2]) == 6 && b == body)
            return true;
    }
    return false;
}
int Count(const std::vector<std::string>& lines, const std::string& text) {
    int n = 0;
    for (const std::string& line : lines)
        for (size_t at = line.find(text); at != std::string::npos; at = line.find(text, at + 1))
            ++n;
    return n;
}

// skin.cpp's kHeldSights, row by row, in the table's order: each row's draws (count, start), its body, its depth pass, its glass, its own marks, its other
// parts. The rows written in numbers read from their line; the ACOG's and the RX01's, which name acog.h's and rx01.h's, from those.
struct SightKeys {
    unsigned body[2] = {}, depth[2] = {}, glass[2] = {}, marks[2] = {}, parts[2][2] = {};
};
std::vector<std::string> SightTable(const std::vector<std::string>& skin) {
    std::vector<std::string> out;
    bool in = false;
    for (const std::string& line : skin) {
        if (!in) {
            in = line.rfind("constexpr HeldSight kHeldSights[] = {", 0) == 0;
            continue;
        }
        if (line.rfind("};", 0) == 0)
            break;
        out.push_back(line);
    }
    return out;
}
std::vector<SightKeys> SightRows(const std::vector<std::string>& table) {
    std::vector<SightKeys> rows;
    const auto copy = [](unsigned* to, const unsigned* from) { to[0] = from[0], to[1] = from[1]; };
    for (const std::string& line : table) {
        SightKeys k;
        if (line.rfind("    {{acog::kBody", 0) == 0) {
            copy(k.body, acog::kBody), copy(k.depth, acog::kDepth), copy(k.glass, acog::kGlass), copy(k.marks, acog::kChevron);
            copy(k.parts[0], acog::kFibre[0]), copy(k.parts[1], acog::kFibre[1]);
            rows.push_back(k);
        } else if (line.rfind("    {{rx01::kBody", 0) == 0) {
            copy(k.body, rx01::kBody), copy(k.depth, rx01::kDepth), copy(k.glass, rx01::kGlass), copy(k.parts[0], rx01::kRing);
            rows.push_back(k);
        } else if (line.rfind("    {{", 0) == 0) {
            int base[3] = {};
            if (std::sscanf(line.c_str(), " {{%u, %u, %d}, {%u, %u, %d}, {%u, %u, %d}", &k.body[0], &k.body[1], &base[0], &k.depth[0], &k.depth[1], &base[1], &k.glass[0],
                            &k.glass[1], &base[2]) != 9)
                continue;
            // Its own marks: the braces after its marks' name, "{count, start, base}" or "{}".
            const size_t named = line.find("&scopemarks::");
            const size_t brace = named == std::string::npos ? std::string::npos : line.find('{', named);
            int markBase = 0;
            if (brace != std::string::npos)
                std::sscanf(line.c_str() + brace, "{%u, %u, %d}", &k.marks[0], &k.marks[1], &markBase);
            rows.push_back(k);
        }
    }
    return rows;
}
bool SameKey(const unsigned* a, const unsigned* b) {
    return a[0] && a[0] == b[0] && a[1] == b[1];
}

// The lens's line as skin.cpp's ScopeLens has it (the gun's z less fall times its y, in the gun's own terms) and HeldShotLine's start: where each is at z.
float LensAt(const float* through, float fall, float z) {
    return through[1] - (z - through[2]) * fall;
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build", src = argc > 2 ? argv[2] : "src", unlocks = argc > 3 ? argv[3] : "tools\\recoil\\unlocks.tsv";
    const std::string meshes = dir + "\\gamemesh", data = dir + "\\gamedata";
    char what[1400];

    // ---- g1: the tables ----
    {
        const float* at[4] = {g3a3sights::kRailAt, g3a3sights::kAcogAt, g3a3sights::kRx01At, g3a3sights::kRx01DotAt};
        bool sockets = true;
        for (const float* p : at)
            sockets = sockets && Finite(p, 3) && p[0] == 0.0f && p[1] == g3a3sights::kRailAt[1];
        std::snprintf(what, sizeof(what),
                      "g1 the G3A3's sockets on one height of its rail, y %.5f: the rail at z %.4f, the ACOG at %.4f, the RX01 at %.4f, its dot at %.4f (all on the "
                      "middle, all finite)",
                      g3a3sights::kRailAt[1], g3a3sights::kRailAt[2], g3a3sights::kAcogAt[2], g3a3sights::kRx01At[2], g3a3sights::kRx01DotAt[2]);
        Check(sockets && g3a3sights::kAcogAt[2] < g3a3sights::kRailAt[2] && g3a3sights::kRx01DotAt[2] - g3a3sights::kRx01At[2] > 0.15f, what);

        const float acogPower = std::tan(Rad(27.5f)) / std::tan(Rad(g3a3sights::kAcogZoomFov / 2)), acogWeapon = 1.0f / std::tan(Rad(g3a3sights::kAcogWeaponFov / 2));
        std::snprintf(what, sizeof(what),
                      "g1 the ACOG on the G3A3 zoomed from 55 to %.1f: %.4f times, acog::kPower %.2f; its marks by the first person's projection at %.0f, %.3f, the one "
                      "scopemarks::kAcog was baked with (7.596)",
                      g3a3sights::kAcogZoomFov, acogPower, acog::kPower, g3a3sights::kAcogWeaponFov, acogWeapon);
        Check(std::fabs(acogPower - acog::kPower) < 0.005f && std::fabs(acogWeapon - 7.596f) < 0.001f, what);

        const float weapon = 1.0f / std::tan(Rad(g3a3sights::kRx01WeaponFov / 2)), world = 1.0f / std::tan(Rad(g3a3sights::kRx01ZoomFov / 2));
        std::snprintf(what, sizeof(what), "g1 the RX01's dot by the first person's projection at %.0f (%.5f, rx01::kWeapon %.5f) over the world's at %.0f (%.5f, rx01::kWorld %.5f)",
                      g3a3sights::kRx01WeaponFov, weapon, rx01::kWeapon, g3a3sights::kRx01ZoomFov, world, rx01::kWorld);
        Check(std::fabs(weapon - rx01::kWeapon) < 2e-5f && std::fabs(world - rx01::kWorld) < 2e-5f, what);

        const float numbers[] = {rx01::kEyepiece[0], rx01::kEyepiece[1], rx01::kEyepiece[2], rx01::kRadius, rx01::kPower};
        std::snprintf(what, sizeof(what), "g1 the RX01's eyepiece (%.4f %.4f %.4f), %.1f mm round, %.0f time(s): finite, a reflex sight's 1", rx01::kEyepiece[0], rx01::kEyepiece[1],
                      rx01::kEyepiece[2], rx01::kRadius * 1000.0f, rx01::kPower);
        Check(Finite(numbers, 5) && rx01::kRadius > 0.005f && rx01::kPower == 1.0f, what);

        const unsigned* keys[] = {rx01::kBody, rx01::kDepth, rx01::kGlass, rx01::kRing, g3a3sights::kRail, g3a3sights::kRailDepth, acog::kBody, acog::kDepth,
                                  acog::kGlass, acog::kChevron, acog::kFibre[0], acog::kFibre[1]};
        bool distinct = true;
        for (size_t i = 0; i < std::size(keys); ++i)
            for (size_t j = i + 1; j < std::size(keys); ++j)
                distinct = distinct && !(keys[i][0] == keys[j][0] && keys[i][1] == keys[j][1]);
        for (const unsigned* k : keys)
            distinct = distinct && !(k[0] == 23064 && (k[1] == 0 || k[1] == 23064));
        std::snprintf(what, sizeof(what),
                      "g1 the RX01's draws (body %u/%u, depth %u/%u, glass %u/%u, ring %u/%u), the rail's (%u/%u, %u/%u), the ACOG's six and the G3A3's own two: none "
                      "the same",
                      rx01::kBody[0], rx01::kBody[1], rx01::kDepth[0], rx01::kDepth[1], rx01::kGlass[0], rx01::kGlass[1], rx01::kRing[0], rx01::kRing[1], g3a3sights::kRail[0],
                      g3a3sights::kRail[1], g3a3sights::kRailDepth[0], g3a3sights::kRailDepth[1]);
        Check(distinct && g3a3sights::kRail[0] == g3a3sights::kRailDepth[0] && g3a3sights::kRailDepth[1] == g3a3sights::kRail[0] + g3a3sights::kRail[1], what);

        // The RX01's numbers are the gun's (rx01::kOnGuns): its G3A3 row is the G3A3's (skin.cpp's kHeldKinds row 23064, the claw rail's gun) with the
        // projections above.
        const rx01::OnGun* g3 = rx01::On(23064);
        std::snprintf(what, sizeof(what), "g1 the RX01's row of the G3A3 (rx01::kOnGuns, %zu row(s)): %s, its projections %.5f over %.5f (rx01::kWeapon, kWorld)", std::size(rx01::kOnGuns),
                      g3 ? g3->gun : "none", g3 ? g3->weapon : 0.0f, g3 ? g3->world : 0.0f);
        Check(g3 && std::strcmp(g3->gun, "G3A3") == 0 && g3->weapon == rx01::kWeapon && g3->world == rx01::kWorld && Finite(g3->forward, 3), what);

        // Every row of skin.cpp's kHeldSights against every other (the ACOG's and the RX01's by acog.h and rx01.h): no sight's own draw (its glass, its
        // marks, its parts) is any row's body or depth pass; no two rows share a body or depth pass; the only own draw two rows share is the Kobra's and
        // the RX01's glass, 210/0, which skin.cpp gives to the row whose body was drawn last (g7).
        const std::vector<std::string> skinLines = Lines(src + "\\skin.cpp");
        const std::vector<SightKeys> rows = SightRows(SightTable(skinLines));
        bool ownNoBody = true, bodiesOnce = true;
        std::string shared;
        for (size_t i = 0; i < rows.size(); ++i) {
            const unsigned* own[] = {rows[i].glass, rows[i].marks, rows[i].parts[0], rows[i].parts[1]};
            for (size_t j = 0; j < rows.size(); ++j) {
                for (const unsigned* k : own)
                    ownNoBody = ownNoBody && !SameKey(k, rows[j].body) && !SameKey(k, rows[j].depth);
                if (j <= i)
                    continue;
                bodiesOnce = bodiesOnce && !SameKey(rows[i].body, rows[j].body) && !SameKey(rows[i].depth, rows[j].depth) && !SameKey(rows[i].body, rows[j].depth) &&
                             !SameKey(rows[i].depth, rows[j].body);
                const unsigned* theirs[] = {rows[j].glass, rows[j].marks, rows[j].parts[0], rows[j].parts[1]};
                for (const unsigned* a : own)
                    for (const unsigned* b : theirs)
                        if (SameKey(a, b))
                            shared += (shared.empty() ? "" : ", ") + std::to_string(a[0]) + "/" + std::to_string(a[1]) + " rows " + std::to_string(i) + " and " +
                                      std::to_string(j);
            }
        }
        std::snprintf(what, sizeof(what),
                      "g1 skin.cpp's kHeldSights, %zu rows: no sight's own draw a body or depth pass (%d), no body or depth pass two rows' (%d); own draws two rows "
                      "share: %s (the Kobra's glass and the RX01's among them: SightOwnRow takes any such by the body drawn last)",
                      rows.size(), ownNoBody, bodiesOnce, shared.empty() ? "none" : shared.c_str());
        Check(rows.size() >= 9 && Count(skinLines, "{\"PSO-1\", \"PKS-07\", \"PK-A\", \"PK-AS\", \"Kobra\", \"EoTech\", \"rifle scope\", \"ACOG\", \"RX01\"") == 1 &&
                  ownNoBody && bodiesOnce && shared.find("210/0 rows 4 and 8") != std::string::npos,
              what);

        // The RX01's hull corners (gunbodyfit from its body's mesh, as the other sights'): a dropped gun lying on its RX01 lies on it, not in it.
        int corners = 0;
        for (const std::string& line : Lines(src + "\\gunbodies.h"))
            corners += line.rfind("    {6642, 210, 0, ", 0) == 0 && line.find("// the RX01") != std::string::npos;
        std::snprintf(what, sizeof(what), "g1 src/gunbodies.h: the RX01's hull corners, a row of kAttach (%d)", corners);
        Check(corners == 1, what);
    }

    // ---- g2: the meshes ----
    const std::string acogDir = meshes + "\\acog_scope_1p_mesh", zoomDir = meshes + "\\acog_zoom_1p_mesh", railDir = meshes + "\\hkrail_1p_mesh",
                      rxDir = meshes + "\\rx_01_1p_mesh", dotDir = meshes + "\\rx01_reticule_small_1p_mesh", gunDir = meshes + "\\g3a3_1p_mesh";
    if (!Exists(Mesh(acogDir, acog::kBody[0], acog::kBody[1]) + "dump.txt") || !Exists(Mesh(rxDir, rx01::kBody[0], rx01::kBody[1]) + "dump.txt") ||
        !Exists(Mesh(railDir, g3a3sights::kRail[0], g3a3sights::kRail[1]) + "dump.txt") || !Exists(Mesh(gunDir, 23064, 0) + "dump.txt")) {
        Skip("g2 the meshes: no build\\gamemesh (gamesounds --mesh for each: docs/research/g3a3-sights.md)");
    } else {
        // The ACOG the G3A3's socket names: its six sections acog.h's, each byte for byte the game's own dump of the M416's ACOG (build\mesh_*).
        const std::vector<Section> acogSections = Sections(acogDir);
        const unsigned* six[6] = {acog::kBody, acog::kDepth, acog::kGlass, acog::kChevron, acog::kFibre[0], acog::kFibre[1]};
        bool all = acogSections.size() == 6;
        for (const unsigned* k : six)
            all = all && HasSection(acogSections, k[0], k[1]);
        // (The 11-19 dumps of the M416's ACOG in the game, on the bridge M249: build\survey\M249ACOG_mesh_*. The build folder's own mesh_12_0 is the zoomed
        // model's chevron, a draw of the same numbers.)
        int same = 0, compared = 0;
        for (const unsigned* k : six) {
            const std::string theirs = dir + "\\survey\\M249ACOG_mesh_" + std::to_string(k[0]) + "_" + std::to_string(k[1]) + "_";
            if (!Exists(theirs + "vb0.bin"))
                continue;
            ++compared;
            const Dump a = Load(Mesh(acogDir, k[0], k[1]), k[0], k[1], -1), b = Load(theirs, k[0], k[1], -1);
            bool sameVertices = a.read && b.read && a.unique.size() == b.unique.size();
            for (const Point& p : a.unique) {
                const size_t oa = a.offset + static_cast<size_t>(p.vertex) * a.stride, ob = b.offset + static_cast<size_t>(p.vertex) * b.stride;
                sameVertices = sameVertices && ob + b.stride <= b.vb.size() && a.stride == b.stride && std::memcmp(&a.vb[oa], &b.vb[ob], a.stride) == 0;
            }
            const bool sameIndices = std::memcmp(&a.ib[2 * static_cast<size_t>(k[1])], &b.ib[2 * static_cast<size_t>(k[1])], 2 * static_cast<size_t>(k[0])) == 0;
            same += sameVertices && sameIndices;
        }
        std::snprintf(what, sizeof(what), "g2 the G3A3's ACOG (acog_scope_1p_mesh from the game's files) draws %zu sections, acog.h's six", acogSections.size());
        Check(all, what);
        std::snprintf(what, sizeof(what), "g2 ... and %d of the six byte for byte the game's own dumps of the M416's ACOG (%s\\survey\\M249ACOG_mesh_*, 2026-11-19)", same, dir.c_str());
        if (compared < 6)
            Skip("g2 the ACOG's draws against the game's own dumps of the M416's ACOG: not all six in build\\survey (M249ACOG_mesh_*)");
        else
            Check(same == 6, what);
        // Its zoomed model's marks the ones scopemarks::kAcog was made from.
        int sameMarks = 0;
        for (const auto& k : {std::pair<unsigned, unsigned>{516, 6957}, {12, 0}}) {
            const Dump a = Load(Mesh(zoomDir, k.first, k.second), k.first, k.second), b = Load(Mesh(dir, k.first, k.second), k.first, k.second);
            bool sameMark = a.read && b.read && a.order.size() == b.order.size();
            for (size_t i = 0; sameMark && i < a.order.size(); ++i)
                sameMark = std::memcmp(a.order[i].at, b.order[i].at, 12) == 0 && std::memcmp(a.order[i].uv, b.order[i].uv, 8) == 0;
            sameMarks += sameMark;
        }
        std::snprintf(what, sizeof(what), "g2 its zoomed model (acog_zoom_1p_mesh): its dark lines 516/6957 and chevron 12/0 the very parts kAcog was baked from (%d of 2)", sameMarks);
        Check(sameMarks == 2, what);

        // The G3A3's own mesh the game's dump of it (the survey's).
        const Dump gun = Load(Mesh(gunDir, 23064, 0), 23064, 0, -1), theirs = Load(Mesh(dir, 23064, 0), 23064, 0, -1);
        bool sameGun = gun.read && theirs.read && gun.unique.size() == theirs.unique.size();
        for (size_t i = 0; sameGun && i < gun.unique.size(); ++i)
            sameGun = std::memcmp(gun.unique[i].at, theirs.unique[i].at, 12) == 0;
        std::snprintf(what, sizeof(what), "g2 the G3A3 (g3a3_1p_mesh 23064/0 from the game's files) the game's own dump of it: %zu vertices, the same places", gun.unique.size());
        if (!theirs.read)
            Skip("g2 the G3A3's mesh against the game's dump of it: no build\\mesh_23064_0_*");
        else
            Check(sameGun, what);

        // The rail: its two draws, and at its socket its claws on the receiver.
        const std::vector<Section> railSections = Sections(railDir);
        const Dump rail = Load(Mesh(railDir, g3a3sights::kRail[0], g3a3sights::kRail[1]), g3a3sights::kRail[0], g3a3sights::kRail[1], -1);
        std::snprintf(what, sizeof(what), "g2 the claw rail (hkrail_1p_mesh) draws %zu sections: %u/%u (stride 32) and %u/%u, its depth pass", railSections.size(), g3a3sights::kRail[0],
                      g3a3sights::kRail[1], g3a3sights::kRailDepth[0], g3a3sights::kRailDepth[1]);
        Check(railSections.size() == 2 && HasSection(railSections, g3a3sights::kRail[0], g3a3sights::kRail[1]) &&
                  HasSection(railSections, g3a3sights::kRailDepth[0], g3a3sights::kRailDepth[1]) && rail.read && rail.stride == 32,
              what);
        int within1 = 0, within3 = 0;
        float nearest = 1.0f;
        Box railOnGun;
        for (const Point& p : rail.unique) {
            const float q[3] = {p.at[0] + g3a3sights::kRailAt[0], p.at[1] + g3a3sights::kRailAt[1], p.at[2] + g3a3sights::kRailAt[2]};
            railOnGun.Add(q);
            float best = 1.0f;
            for (const Point& g : gun.unique) {
                const float d = std::hypot(q[0] - g.at[0], q[1] - g.at[1], q[2] - g.at[2]);
                best = std::min(best, d);
            }
            within1 += best < 0.001f, within3 += best < 0.003f;
            nearest = std::min(nearest, best);
        }
        std::snprintf(what, sizeof(what),
                      "g2 the rail at its socket sits on the G3A3's receiver: %d of its %zu vertices within 1 mm of the gun's own, %d within 3 mm, the nearest %.1f mm; "
                      "the rail from y %.4f to %.4f, z %.3f to %.3f",
                      within1, rail.unique.size(), within3, nearest * 1000.0f, railOnGun.lo[1], railOnGun.hi[1], railOnGun.lo[2], railOnGun.hi[2]);
        Check(within1 >= 3 && within3 >= 20 && nearest < 0.001f, what);
        // The ACOG's base and the RX01's on the rail's top (each clamps it: its lowest below the rail's top, above its bottom).
        const Dump acogBody = Load(Mesh(acogDir, acog::kBody[0], acog::kBody[1]), acog::kBody[0], acog::kBody[1], -1);
        const Dump rxBody = Load(Mesh(rxDir, rx01::kBody[0], rx01::kBody[1]), rx01::kBody[0], rx01::kBody[1], -1);
        Box acogBox, rxBox;
        for (const Point& p : acogBody.unique)
            acogBox.Add(p.at);
        for (const Point& p : rxBody.unique)
            rxBox.Add(p.at);
        const float acogBase = acogBox.lo[1] + g3a3sights::kAcogAt[1], rxBase = rxBox.lo[1] + g3a3sights::kRx01At[1];
        std::snprintf(what, sizeof(what),
                      "g2 the ACOG's base at y %.4f and the RX01's at %.4f clamp the rail (its top %.4f, its bottom %.4f): each within 1 cm under its top; the ACOG from z "
                      "%.3f to %.3f, the RX01 from %.3f to %.3f on the rail's %.3f to %.3f",
                      acogBase, rxBase, railOnGun.hi[1], railOnGun.lo[1], acogBox.lo[2] + g3a3sights::kAcogAt[2], acogBox.hi[2] + g3a3sights::kAcogAt[2],
                      rxBox.lo[2] + g3a3sights::kRx01At[2], rxBox.hi[2] + g3a3sights::kRx01At[2], railOnGun.lo[2], railOnGun.hi[2]);
        Check(acogBody.read && rxBody.read && acogBase < railOnGun.hi[1] && acogBase > railOnGun.hi[1] - 0.01f && rxBase < railOnGun.hi[1] && rxBase > railOnGun.hi[1] - 0.01f &&
                  acogBase > railOnGun.lo[1] && rxBase > railOnGun.lo[1],
              what);

        // The RX01's four draws.
        const std::vector<Section> rxSections = Sections(rxDir);
        std::snprintf(what, sizeof(what), "g2 the RX01 (rx_01_1p_mesh) draws %zu sections: its body %u/%u, depth %u/%u, glass %u/%u, ring %u/%u", rxSections.size(), rx01::kBody[0],
                      rx01::kBody[1], rx01::kDepth[0], rx01::kDepth[1], rx01::kGlass[0], rx01::kGlass[1], rx01::kRing[0], rx01::kRing[1]);
        Check(rxSections.size() == 4 && HasSection(rxSections, rx01::kBody[0], rx01::kBody[1]) && HasSection(rxSections, rx01::kDepth[0], rx01::kDepth[1]) &&
                  HasSection(rxSections, rx01::kGlass[0], rx01::kGlass[1]) && HasSection(rxSections, rx01::kRing[0], rx01::kRing[1]),
              what);
        // Its glass: two rings of one plane each, round its line; the eyepiece the inner one's middle on the dot's line, at its z; the radius takes in the rim.
        const Dump glass = Load(Mesh(rxDir, rx01::kGlass[0], rx01::kGlass[1]), rx01::kGlass[0], rx01::kGlass[1], -1);
        std::map<int, std::vector<const float*>> rings;  // by z in 0.01 mm
        for (const Point& p : glass.unique)
            rings[static_cast<int>(std::lround(p.at[2] * 1e5f))].push_back(p.at);
        float inner[2] = {}, rim[2] = {}, innerR = 0.0f, rimR = 0.0f, innerZ = 0.0f, rimZ = 0.0f;
        bool fitted = glass.read && rings.size() == 2;
        if (fitted) {
            const auto first = rings.begin(), second = std::next(first);
            fitted = Circle(first->second, inner, innerR) && Circle(second->second, rim, rimR);
            innerZ = first->first / 1e5f, rimZ = second->first / 1e5f;
        }
        float rimFar = 0.0f;
        for (const Point& p : glass.unique)
            rimFar = std::max(rimFar, std::hypot(p.at[0] - rx01::kEyepiece[0], p.at[1] - rx01::kEyepiece[1]));
        std::snprintf(what, sizeof(what),
                      "g2 its glass: %zu vertices on two planes, nearest the eye z %.5f (%.2f mm round (%.5f %.5f)), its rim z %.5f (%.2f mm round (%.5f %.5f)); the "
                      "eyepiece (%.4f %.4f %.4f) that middle on the dot's line within 0.3 mm, at its z within 0.1 mm; the rim %.2f mm from it at most, the radius %.1f",
                      glass.unique.size(), innerZ, innerR * 1000.0f, inner[0], inner[1], rimZ, rimR * 1000.0f, rim[0], rim[1], rx01::kEyepiece[0], rx01::kEyepiece[1],
                      rx01::kEyepiece[2], rimFar * 1000.0f, rx01::kRadius * 1000.0f);
        Check(fitted && glass.unique.size() == 48 && innerZ < rimZ && std::hypot(inner[0] - rx01::kEyepiece[0], inner[1] - rx01::kEyepiece[1]) < 0.0003f &&
                  std::fabs(innerZ - rx01::kEyepiece[2]) < 0.0001f && rimFar <= rx01::kRadius && rx01::kRadius - rimFar < 0.001f,
              what);
        // Its ring: one plane ahead of the glass, round the line, inside the rim.
        const Dump ring = Load(Mesh(rxDir, rx01::kRing[0], rx01::kRing[1]), rx01::kRing[0], rx01::kRing[1], -1);
        Box ringBox;
        std::vector<const float*> ringAt;
        for (const Point& p : ring.unique)
            ringBox.Add(p.at), ringAt.push_back(p.at);
        float ringMiddle[2] = {}, ringR = 0.0f;
        const bool ringFit = ring.read && Circle(ringAt, ringMiddle, ringR);
        std::snprintf(what, sizeof(what), "g2 its ring (%zu vertices): flat at z %.5f ahead of the glass, %.2f mm round (%.5f %.5f), inside the rim", ring.unique.size(), ringBox.lo[2],
                      ringR * 1000.0f, ringMiddle[0], ringMiddle[1]);
        Check(ringFit && ringBox.hi[2] - ringBox.lo[2] < 1e-5f && ringBox.lo[2] > rimZ && ringR < rimR &&
                  std::hypot(ringMiddle[0] - rx01::kEyepiece[0], ringMiddle[1] - rx01::kEyepiece[1]) < 0.0005f,
              what);
        // Its dot: sightmodels::kRx01Dot the mesh's own, index by index; round the eyepiece's line (its bone at the body's height on the G3A3).
        const Dump dot = Load(Mesh(dotDir, 60, 0), 60, 0, 28);
        bool sameDot = dot.read && dot.order.size() == std::size(sightmodels::kRx01Dot);
        for (size_t i = 0; sameDot && i < dot.order.size(); ++i) {
            const sightmodels::Vertex& v = sightmodels::kRx01Dot[i];
            sameDot = v.x == dot.order[i].at[0] && v.y == dot.order[i].at[1] && v.z == dot.order[i].at[2] && v.u == dot.order[i].uv[0] && v.v == dot.order[i].uv[1];
        }
        std::vector<const float*> dotAt;
        Box dotBox;
        for (const Point& p : dot.unique)
            dotBox.Add(p.at), dotAt.push_back(p.at);
        const float dotMiddle[2] = {(dotBox.lo[0] + dotBox.hi[0]) / 2, (dotBox.lo[1] + dotBox.hi[1]) / 2};
        std::snprintf(what, sizeof(what),
                      "g2 its dot (rx01_reticule_small_1p_mesh 60/0): sightmodels::kRx01Dot index by index; %zu vertices flat at z 0, %.2f mm round (%.5f %.5f), on the "
                      "eyepiece's line within 0.1 mm (the two sockets' y the same)",
                      dot.unique.size(), (dotBox.hi[0] - dotBox.lo[0]) * 500.0f, dotMiddle[0], dotMiddle[1]);
        Check(sameDot && dotBox.hi[2] == 0.0f && dotBox.lo[2] == 0.0f && std::hypot(dotMiddle[0] - rx01::kEyepiece[0], dotMiddle[1] - rx01::kEyepiece[1]) < 0.0001f &&
                  g3a3sights::kRx01DotAt[1] == g3a3sights::kRx01At[1],
              what);
    }

    // ---- g3: the game's data ----
    const std::string g3 = data + "\\G3A3.txt", m416 = data + "\\M416.txt";
    if (!Exists(g3) || !Exists(m416) || !Exists(data + "\\4_0xZoom.txt")) {
        Skip("g3 the game's data: no build\\gamedata (the public dump's Weapons/G3A3/G3A3 and the rest: docs/research/g3a3-sights.md)");
    } else {
        const std::map<std::string, Instance> gun = Instances(g3), rifle = Instances(m416);
        // Each socket of an unlock: its bone, its own transform unturned at 0; each socket object it lists, the meshes it names and its place.
        struct Want {
            const char* unlock;
            const char* mesh1p;
            const char* meshZoom;
            const float* at;
        };
        const Want wants[] = {
            {"Weapons/G3A3/U_G3A3_ACOG", "weapons/accessories/acog/acog_scope_1p_Mesh", "weapons/accessories/acog/acog_zoom_1p_Mesh", g3a3sights::kAcogAt},
            {"Weapons/G3A3/U_G3A3_ACOG", "weapons/accessories/hkrail/hkrail_1p_Mesh", "weapons/accessories/hkrail/hkrail_1p_Mesh", g3a3sights::kRailAt},
            {"Weapons/G3A3/U_G3A3_RX01", "weapons/accessories/rx01/rx_01_1p_Mesh", "weapons/accessories/rx01/rx_01_1p_Mesh", g3a3sights::kRx01At},
            {"Weapons/G3A3/U_G3A3_RX01", "weapons/accessories/hkrail/hkrail_1p_Mesh", "weapons/accessories/hkrail/hkrail_1p_Mesh", g3a3sights::kRailAt},
            {"Weapons/G3A3/U_G3A3_RX01", "*nullGuid*", "weapons/accessories/rx01/rx01_reticule_small_1p_Mesh", g3a3sights::kRx01DotAt},
        };
        std::string acogMeshes;  // the G3A3's ACOG's two meshes' GUIDs
        for (const Want& w : wants) {
            const Instance* socket = SocketOf(gun, w.unlock);
            float bone[12] = {}, own[12] = {};
            const bool socketOk = socket && Field(*socket, "BoneName") == "Wep_Root" && Transform(*socket, "BoneRigidTransform", bone) && Transform(*socket, "Transform", own);
            const float identity[12] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};
            const bool unturned = socketOk && std::equal(bone, bone + 12, identity) && std::equal(own, own + 12, identity);
            const Instance* object = nullptr;
            for (const std::string& guid : socket ? Members(*socket, "AvailableObjects::array") : std::vector<std::string>{}) {
                const auto it = gun.find(guid);
                if (it == gun.end())
                    continue;
                const std::string a1 = Field(it->second, "Asset1p"), az = Field(it->second, "Asset1pzoom");
                if ((a1 == "*nullGuid*" ? a1 : PathOf(a1)) == w.mesh1p && PathOf(az) == w.meshZoom)
                    object = &it->second;
            }
            float place[12] = {};
            const bool placed = object && Transform(*object, "Transform", place) && std::equal(place, place + 9, identity) && std::fabs(place[9] - w.at[0]) < 1e-6f &&
                                std::fabs(place[10] - w.at[1]) < 1e-6f && std::fabs(place[11] - w.at[2]) < 1e-6f;
            if (object && std::string(w.mesh1p).find("acog_scope") != std::string::npos)
                acogMeshes = GuidOf(Field(*object, "Asset1p")) + " " + GuidOf(Field(*object, "Asset1pzoom"));
            std::snprintf(what, sizeof(what), "g3 %s: on Wep_Root, unturned; it lists %s (zoomed %s) at (%.7f %.7f %.7f), unturned (the data: (%.7f %.7f %.7f))", w.unlock,
                          w.mesh1p, w.meshZoom, w.at[0], w.at[1], w.at[2], place[9], place[10], place[11]);
            Check(unturned && placed, what);
        }
        // The M416's ACOG: the same two meshes.
        std::string rifleAcog;
        if (const Instance* socket = SocketOf(rifle, "Weapons/M416/U_M416_ACOG"))
            for (const std::string& guid : Members(*socket, "AvailableObjects::array"))
                if (const auto it = rifle.find(guid); it != rifle.end() && PathOf(Field(it->second, "Asset1p")) == "weapons/accessories/acog/acog_scope_1p_Mesh")
                    rifleAcog = GuidOf(Field(it->second, "Asset1p")) + " " + GuidOf(Field(it->second, "Asset1pzoom"));
        std::snprintf(what, sizeof(what), "g3 the G3A3's ACOG's meshes (%s) the M416's ACOG's own (%s)", acogMeshes.c_str(), rifleAcog.c_str());
        Check(!acogMeshes.empty() && acogMeshes == rifleAcog, what);

        // The zoom modifiers: each unlock's, by type.
        const auto zoomOf = [&](const std::map<std::string, Instance>& all, const char* unlock, std::string& aiming, float& renderFov) {
            aiming.clear();
            renderFov = 0.0f;
            int found = 0;
            for (const std::string& guid : ModifiersOf(all, unlock)) {
                const auto it = all.find(guid);
                if (it == all.end())
                    continue;
                if (it->second.type == "WeaponAimingSimulationModifier")
                    aiming = PathOf(Field(it->second, "AimingController")), ++found;
                else if (it->second.type == "WeaponZoomModifier")
                    renderFov = std::stof("0" + Field(it->second, "ZoomRenderFov")), ++found;
            }
            return found;
        };
        std::string acogAim, rxAim, rifleAim, gunAim;
        float acogFov = 0.0f, rxFov = 0.0f, rifleFov = 0.0f;
        zoomOf(gun, "Weapons/G3A3/U_G3A3_ACOG", acogAim, acogFov);
        zoomOf(gun, "Weapons/G3A3/U_G3A3_RX01", rxAim, rxFov);
        zoomOf(rifle, "Weapons/M416/U_M416_ACOG", rifleAim, rifleFov);
        for (const auto& [guid, i] : gun)
            if (i.type == "SoldierWeaponData")
                gunAim = PathOf(Field(i, "AimingController"));
        std::snprintf(what, sizeof(what),
                      "g3 the G3A3's ACOG zoomed by %s, drawn at ZoomRenderFov %.0f; its RX01 by %s (none of its own), at %.0f; the gun's own controller %s; the M416's "
                      "ACOG by %s at %.0f",
                      acogAim.c_str(), acogFov, rxAim.empty() ? "nothing" : rxAim.c_str(), rxFov, gunAim.c_str(), rifleAim.c_str(), rifleFov);
        Check(acogAim == "Weapons/Common/AimingControllers/Aim_Default_4x" && acogFov == g3a3sights::kAcogWeaponFov && rxAim.empty() && rxFov == g3a3sights::kRx01WeaponFov &&
                  gunAim == "Weapons/Common/AimingControllers/Aim_Default_IronSight" && rifleAim == acogAim && rifleFov == acogFov,
              what);
        // The controllers' zoom levels and their FOVs.
        const std::string ironLevel = data + "\\DefaultIronSights.txt", fourLevel = data + "\\4_0xZoom.txt";
        std::vector<std::string> levels4, levelsIron;
        for (const auto& [guid, i] : Instances(data + "\\Aim_Default_4x.txt"))
            for (const std::string& m : Members(i, "ZoomLevels::array"))
                levels4.push_back(PathOf(m));
        for (const auto& [guid, i] : Instances(data + "\\Aim_Default_IronSight.txt"))
            for (const std::string& m : Members(i, "ZoomLevels::array"))
                levelsIron.push_back(PathOf(m));
        const float fov4 = std::stof("0" + OnlyField(fourLevel, "ZoomLevelData", "FieldOfView")), fovIron = std::stof("0" + OnlyField(ironLevel, "ZoomLevelData", "FieldOfView"));
        std::snprintf(what, sizeof(what), "g3 Aim_Default_4x zooms to %s: FOV %.1f (g3a3sights::kAcogZoomFov %.1f); Aim_Default_IronSight to %s: FOV %.0f (kRx01ZoomFov %.0f)",
                      levels4.size() == 2 ? levels4[1].c_str() : "?", fov4, g3a3sights::kAcogZoomFov, levelsIron.size() == 2 ? levelsIron[1].c_str() : "?", fovIron,
                      g3a3sights::kRx01ZoomFov);
        Check(levels4.size() == 2 && levels4[1] == "Weapons/Common/ZoomLevels/4_0xZoom" && levelsIron.size() == 2 && levelsIron[1] == "Weapons/Common/ZoomLevels/DefaultIronSights" &&
                  std::fabs(fov4 - g3a3sights::kAcogZoomFov) < 1e-4f && fovIron == g3a3sights::kRx01ZoomFov,
              what);
    }

    // ---- g4: the line ----
    {
        const std::vector<std::string> skin = Lines(src + "\\skin.cpp");
        float g3Up = 0.0f, g3Sights[3] = {}, aksUp = 0.0f, aksSights[3] = {};
        const bool rows = HeldKindRow(skin, 23064, g3Up, g3Sights) && HeldKindRow(skin, 17991, aksUp, aksSights);
        // HeldSight's gunsLine: off by default, as before; on in the ACOG's row and the RX01's, and in none of the seven rows of before (the PSO-1, the
        // PKS-07, the PK-A, the PK-AS, the Kobra, the EoTech, the rifle scope: each one line, by its body); every row's with weapon.txt "sightsline 1", off
        // again with its line taken away; the lens's fall from the two.
        int rowsBefore = 0, rowsOn = 0;
        for (const std::string& line : SightTable(skin))
            for (const char* body : {"    {{10599, 72, ", "    {{9084, 57, ", "    {{3723, 48, ", "    {{7884, 60, ", "    {{6492, 210, ", "    {{9384, 0, ", "    {{12642, 156, "})
                if (line.rfind(body, 0) == 0)
                    ++rowsBefore, rowsOn += line.find("true") != std::string::npos;
        const int defaultOff = Count(skin, "    bool gunsLine = false;"), defaultOn = Count(skin, "bool gunsLine = true;"),
                  acogRow = Count(skin, "{acog::kFibre[1][0], acog::kFibre[1][1], 0}}, true},"),
                  rxRow = Count(skin, "{{rx01::kRing[0], rx01::kRing[1], 0}, {}}, true, rx01::MarksOn, rx01::WhyNot}"),
                  either = Count(skin, "const bool gunsLine = sight.gunsLine || g_sightsLineAll.load(std::memory_order_relaxed);"),
                  fallBy = Count(skin, "const float fall = gunsLine ? std::tan(kind.up * 3.14159265f / 180.0f) : 0.0f;"),
                  word = Count(skin, "std::strstr(line, \"sightsline\")"), offAgain = Count(skin, "int sightsLine = 0;"),
                  set = Count(skin, "g_sightsLineAll.exchange(sightsLine != 0)"), startsOff = Count(skin, "std::atomic<bool> g_sightsLineAll{false};");
        std::snprintf(what, sizeof(what),
                      "g4 skin.cpp: HeldSight's gunsLine off by default (%d, on by default %d), as before; on in %d of the %d rows of before; on in the ACOG's (%d) and the RX01's (%d); "
                      "weapon.txt \"sightsline 1\" every row's (read %d, off unless a line says so %d %d, set %d), the lens's fall by either (%d %d); the G3A3's row up "
                      "%.2f, sights at (%.4f %.4f %.3f); the AKS-74u's up %.2f",
                      defaultOff, defaultOn, rowsOn, rowsBefore, acogRow, rxRow, word, offAgain, startsOff, set, either, fallBy, g3Up, g3Sights[0], g3Sights[1], g3Sights[2],
                      aksUp);
        Check(rows && defaultOff == 1 && defaultOn == 0 && rowsBefore == 7 && rowsOn == 0 && acogRow == 1 && rxRow == 1 && word == 1 && offAgain == 1 && startsOff == 1 && set == 1 &&
                  either == 1 && fallBy == 1,
              what);
        // The ACOG on the G3A3: its eyepiece on the frame (its socket plus acog.h's), the lens along its gun's line (ScopeLens: z less tan(up) times y) and its
        // bullets' start (HeldShotLine through that glass) one line; along the gun's z the chevron would stand off them.
        const float fall = std::tan(Rad(g3Up));
        float acogGlass[3], rxGlass[3];
        for (int k = 0; k < 3; ++k)
            acogGlass[k] = g3a3sights::kAcogAt[k] + acog::kEyepiece[k], rxGlass[k] = g3a3sights::kRx01At[k] + rx01::kEyepiece[k];
        float start[3];
        aimrules::HeldShotLine(g3Sights, g3Up, acogGlass, start);
        const float lensThere = LensAt(acogGlass, fall, start[2]), zThere = LensAt(acogGlass, 0.0f, start[2]);
        const float off0 = std::fabs(zThere - start[1]) / (start[2] - acogGlass[2]);
        std::snprintf(what, sizeof(what),
                      "g4 the ACOG on the G3A3: its glass on the frame (%.4f %.4f %.4f); at the muzzle's z %.3f its lens's line at y %.5f, its bullets' start at %.5f: one "
                      "line (along the gun's z it would be %.1f mrad off them)",
                      acogGlass[0], acogGlass[1], acogGlass[2], start[2], lensThere, start[1], off0 * 1000.0f);
        Check(std::fabs(lensThere - start[1]) < 1e-6f && start[0] == acogGlass[0] && off0 > 0.008f, what);
        aimrules::HeldShotLine(g3Sights, g3Up, rxGlass, start);
        std::snprintf(what, sizeof(what),
                      "g4 the RX01 on the G3A3: its glass on the frame (%.4f %.4f %.4f), %.1f mm over the irons' line there; its bullets' start through it (%.4f %.4f "
                      "%.3f), on its lens's line",
                      rxGlass[0], rxGlass[1], rxGlass[2], (rxGlass[1] - LensAt(g3Sights, fall, rxGlass[2])) * 1000.0f, start[0], start[1], start[2]);
        Check(std::fabs(LensAt(rxGlass, fall, start[2]) - start[1]) < 1e-6f && rxGlass[1] - LensAt(g3Sights, fall, rxGlass[2]) > 0.02f, what);
        // The lens as the shader reads it (lensaxes::Axes, scopezoom's PS): a ray's slope (ray.x, ray.y) / ray.z / power, what's seen along
        // z + slope.x x + slope.y y; a mark's middle where the ray is square to x and y. On a gun turned anyhow (a pose with every axis off the world's).
        const auto dot = [](const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
        const auto cross = [](const float* a, const float* b, float* out) {
            out[0] = a[1] * b[2] - a[2] * b[1], out[1] = a[2] * b[0] - a[0] * b[2], out[2] = a[0] * b[1] - a[1] * b[0];
        };
        const float c = std::cos(0.7f), s = std::sin(0.7f), c2 = std::cos(-0.3f), s2 = std::sin(-0.3f);
        // (rows: x y z of each axis in its column; a turn about y by 0.7, then about x by -0.3)
        const float pose[12] = {c, s * s2, s * c2, 0.1f, 0.0f, c2, -s2, 0.2f, -s, c * s2, c * c2, 0.3f};
        const auto lens = [&](float up, float power, bool reflex, float* x, float* y, float* z, float* middle, float* seenThere, float& shift) {
            const float f = std::tan(Rad(up));
            lensaxes::Axes(pose, f, reflex, x, y, z);
            cross(x, y, middle);  // the ray square to x and y: the marks' middle
            const float m = std::sqrt(dot(middle, middle)) * (dot(middle, z) < 0.0f ? -1.0f : 1.0f);
            for (int k = 0; k < 3; ++k)
                middle[k] /= m;
            const float sx = dot(middle, x) / dot(middle, z) / power, sy = dot(middle, y) / dot(middle, z) / power;
            for (int k = 0; k < 3; ++k)
                seenThere[k] = z[k] + x[k] * sx + y[k] * sy;
            // A ray 3 degrees off the line: how far what the lens shows there is off the ray itself (a reflex sight's glass: what's round it, 0).
            float ray[3];
            for (int k = 0; k < 3; ++k)
                ray[k] = z[k] + std::tan(Rad(3.0f)) * (0.6f * x[k] + 0.8f * y[k]);
            const float rx = dot(ray, x) / dot(ray, z) / power, ry = dot(ray, y) / dot(ray, z) / power;
            float way[3];
            for (int k = 0; k < 3; ++k)
                way[k] = z[k] + x[k] * rx + y[k] * ry;
            float across[3];
            cross(way, ray, across);
            shift = std::sqrt(dot(across, across)) / std::sqrt(dot(way, way)) / std::sqrt(dot(ray, ray));
        };
        const auto bulletLine = [&](float up, float* out) {  // the gun's sights' line, along the aim: z falling by tan(up), in the pose
            const float f = std::tan(Rad(up));
            for (int k = 0; k < 3; ++k)
                out[k] = pose[k * 4 + 2] - f * pose[k * 4 + 1];
            const float m = std::sqrt(dot(out, out));
            for (int k = 0; k < 3; ++k)
                out[k] /= m;
        };
        const auto apart = [&](const float* a, const float* b) {  // radians
            float cr[3];
            cross(a, b, cr);
            return std::atan2(std::sqrt(dot(cr, cr)), dot(a, b));
        };
        float x[3], y[3], z[3], middle[3], seen[3], shift = 0.0f, bullets[3];
        // The AKS-74u's Kobra (the kit of Uprising, 1x, a reflex sight): by default its row along the gun's z (fall 0), as it always was, its dot's middle
        // up degrees off its bullets' line; with "sightsline 1" (fall by its up) the dot's middle and what's seen there on that line, its glass showing
        // what's round it. The A/B the runbook's R5 films before the default changes.
        bulletLine(aksUp, bullets);
        lens(0.0f, 1.0f, true, x, y, z, middle, seen, shift);  // by default: along the gun's z
        const float aksBefore = apart(middle, bullets);
        lens(aksUp, 1.0f, true, x, y, z, middle, seen, shift);  // "sightsline 1"
        const float aksDot = apart(middle, bullets), aksSeen = apart(seen, bullets), aksShift = shift;
        std::snprintf(what, sizeof(what),
                      "g4 the AKS-74u's Kobra (up %.2f, 1x): by default (along the gun's z, as before) its dot's middle %.1f mrad off its bullets' line (%.0f cm at 50 "
                      "m); with \"sightsline 1\" %.3f off, what's seen there %.3f, through its glass what's round it (%.3f mrad off at 3 degrees)",
                      aksUp, aksBefore * 1000.0f, aksBefore * 5000.0f, aksDot * 1000.0f, aksSeen * 1000.0f, aksShift * 1000.0f);
        Check(rows && aksUp < -0.3f && aksDot < 1e-5f && aksSeen < 1e-5f && aksShift < 1e-5f && aksBefore > 0.007f, what);
        // The ACOG on the G3A3 (3.44x): as on the M416 and the M249, its marks' middle shows what's along its bullets' line.
        lens(g3Up, acog::kPower, false, x, y, z, middle, seen, shift);
        bulletLine(g3Up, bullets);
        const float acogSeen = apart(seen, bullets);
        float gz[3] = {pose[2], pose[6], pose[10]}, gy[3] = {pose[1], pose[5], pose[9]};
        const bool asBefore = std::equal(y, y + 3, gy);  // its y the gun's, as it always was
        std::snprintf(what, sizeof(what), "g4 the ACOG on the G3A3 (%.2fx): what its marks' middle shows %.3f mrad off its bullets' line; its axes as before (y the gun's: %d)",
                      acog::kPower, acogSeen * 1000.0f, asBefore);
        Check(acogSeen < 1e-5f && asBefore && apart(middle, gz) < 1e-5f, what);
        // The reflex axes by the sight's own kind, never by the magnifying asked for: the M416's ACOG at weapon.txt "scopepower 1.1" (its line falling by
        // kSightsFall) keeps a magnified sight's axes, its y the gun's; a held sight's by its row's own power (the game's); skin.cpp says so at both lenses.
        float my[3], mz[3], mx[3];
        lensaxes::Axes(pose, std::tan(Rad(g3Up)), false, mx, my, mz);
        const bool m416Magnified = std::equal(my, my + 3, gy);
        const int acogFalse = Count(skin, "kSightsFall, g_acogEyepieceRadius, power, false, zoomLens)"), heldByRow = Count(skin, "sight.power, SightReflex(sight), zoomLens)"),
                  rowPower = Count(skin, "return s.power < lensaxes::kReflexBelow;");
        std::snprintf(what, sizeof(what),
                      "g4 a reflex sight's axes by its kind: a magnified sight's lens with its line falling keeps the gun's y (%d) at any magnifying; the M416's ACOG "
                      "says it is one (%d), a held sight by its row's own power (%d, %d)",
                      m416Magnified, acogFalse, heldByRow, rowPower);
        Check(m416Magnified && acogFalse == 1 && heldByRow == 1 && rowPower == 1, what);
        // No fall: every axis the gun's, bit for bit, magnified or not.
        bool same = true;
        for (const bool reflex : {true, false}) {
            lensaxes::Axes(pose, 0.0f, reflex, x, y, z);
            for (int k = 0; k < 3; ++k) {
                const float zk = pose[k * 4 + 2] / std::sqrt(pose[2] * pose[2] + pose[6] * pose[6] + pose[10] * pose[10]);
                same = same && x[k] == pose[k * 4] && y[k] == pose[k * 4 + 1] && z[k] == zk;
            }
        }
        Check(same, "g4 a gun whose up is 0 (the AN-94, the M16A4, the M4A1, the Mk11...), or a row along the gun's z: the lens's axes the gun's, bit for bit, 1x and "
                    "magnified");
    }

    // ---- g5: the RX01's lens refused while unmeasured; the bake ----
    {
        // By the gun: on the guns that carry an RX01 and the mod holds (the G3A3, Uprising's; the UMP-45, Comrades' police; the AKS-74u), its marks
        // only where that gun's row is measured, else why not; a gun's marks its own row's, never another's. Today: no row measured anywhere.
        struct Carrier {
            const char* name;
            unsigned body;
        };
        const Carrier carriers[] = {{"G3A3", 23064}, {"UMP-45", 19314}, {"AKS-74u", 17991}};
        bool byGun = true, anyMeasured = false;
        std::string said;
        for (const Carrier& c : carriers) {
            const rx01::OnGun* row = rx01::On(c.body);
            const bool measured = row && row->eyeMeasured && rx01::kColourMeasured;
            const scopemarks::Marks* marks = rx01::MarksOn(c.body);
            const char* why = rx01::WhyNot(c.body);
            bool zeros = true;
            if (row)
                for (const scopemarks::Vertex& v : rx01::kDots[rx01::IndexOf(row)])
                    zeros = zeros && v.x == 0.0f && v.y == 0.0f;
            anyMeasured = anyMeasured || measured;
            byGun = byGun && (measured ? marks == &rx01::kMarks[rx01::IndexOf(row)] && !why && !zeros
                                       : !marks && why && std::strlen(why) > 20 && (!row || row->eyeMeasured || zeros));
            said += std::string(said.empty() ? "" : "; ") + c.name + (row ? " (its row" : " (no row") + (measured ? ", measured): drawn" : "): refused, \"") +
                    (why ? why : "") + (measured ? "" : "\"");
        }
        // (A gun with no row says so, not the unmeasured row's words: while both are refused, their reasons differ.)
        const char* g3Why = rx01::WhyNot(23064);
        const char* umpWhy = rx01::WhyNot(19314);
        const bool ownWords = !g3Why || !umpWhy || std::strcmp(g3Why, umpWhy) != 0;
        std::snprintf(what, sizeof(what), "g5 the RX01's lens by the gun: %s", said.c_str());
        Check(byGun && ownWords, what);
        const std::vector<std::string> skin = Lines(src + "\\skin.cpp");
        const int row = Count(skin, "rx01::kRadius, rx01::kPower, nullptr, {}, {{rx01::kRing[0], rx01::kRing[1], 0}, {}}, true, rx01::MarksOn, rx01::WhyNot}"),
                  name = Count(skin, "\"ACOG\", \"RX01\""), refused = Count(skin, "if (const char* why = SightRefused(sight, kind.bodyIndices)) {"),
                  once = Count(skin, "if (glass && SayRefusedOnce(n, kind.bodyIndices))"), marks = Count(skin, "zoomLens.marks = SightMarks(sight, kind.bodyIndices);"),
                  power = Count(skin, "!SightRefused(kHeldSights[n], kind.bodyIndices) ? kHeldSights[n].power : 1.0f");
        std::snprintf(what, sizeof(what),
                      "g5 skin.cpp: the RX01's row registered with its marks and why not by the gun (%d), named (%d); a sight refused on the gun in hand gets no lens "
                      "(%d), said once a launch for each gun (%d); its marks the gun's (%d); recoil no magnifying (%d)",
                      row, name, refused, once, marks, power);
        Check(row == 1 && name == 1 && refused == 1 && once == 1 && marks == 1 && power == 1, what);
        float g3Up = 0.0f, g3Sights[3] = {};
        HeldKindRow(skin, 23064, g3Up, g3Sights);
        // A measured row's forward taken as it came: within a degree of its gun's sights' line (the zoomed view looks along the aim), or it was misread.
        for (const rx01::OnGun& g : rx01::kOnGuns) {
            if (!g.eyeMeasured)
                continue;
            float up = 0.0f, sights[3] = {};
            const bool known = HeldKindRow(skin, g.body, up, sights);
            const float t = std::tan(Rad(up)), fl = std::sqrt(g.forward[0] * g.forward[0] + g.forward[1] * g.forward[1] + g.forward[2] * g.forward[2]);
            const float cosine = (-t * g.forward[1] + g.forward[2]) / (std::sqrt(1.0f + t * t) * fl);
            const float off = std::acos(std::min(1.0f, cosine)) * 180.0f / kPi;
            std::snprintf(what, sizeof(what), "g5 the RX01's measured forward on the %s %.2f degrees off its gun's sights' line (up %.2f)", g.gun, off, up);
            Check(known && off < 1.0f, what);
        }

        // Its bake from the zoomed view's own line (rx01::BakedAlong): with the view's forward along the dot's z, sightmodels::Baked to the bit (an eye where
        // it's expected); with the forward tilted down by a gun's up (the G3A3's) and the eye on the dot's middle's line along it, the dot's middle on the
        // view's line and its size as along z (a measured forward taken as it comes, R3).
        {
            const float eye[3] = {0.0f, 0.0342f, -0.42f}, alongZ[3] = {0.0f, 0.0f, 1.0f}, scale = rx01::kWeapon / rx01::kWorld;
            bool bitForBit = true;
            float middleAt[3] = {};
            for (const sightmodels::Vertex& v : sightmodels::kRx01Dot) {
                const scopemarks::Vertex a = rx01::BakedAlong(v, eye, alongZ, scale), b = sightmodels::Baked(v, eye, scale);
                bitForBit = bitForBit && a.x == b.x && a.y == b.y && a.u == b.u && a.v == b.v;
                if (v.u < 0.001f && v.v > 0.999f)
                    middleAt[0] = v.x, middleAt[1] = v.y, middleAt[2] = v.z;
            }
            // The dot's size seen from 0.42 m back on its middle's line, along z and tilted.
            const float tilt = std::tan(Rad(g3Up)), length = std::sqrt(1.0f + tilt * tilt);
            const float forward[3] = {0.0f, -tilt / length, 1.0f / length};
            float eyeTilted[3], eyeZ[3], reachZ = 0.0f, reachT = 0.0f, middleSlope = 1.0f;
            for (int k = 0; k < 3; ++k)
                eyeTilted[k] = middleAt[k] - 0.42f * forward[k], eyeZ[k] = middleAt[k] - 0.42f * alongZ[k];
            for (const sightmodels::Vertex& v : sightmodels::kRx01Dot) {
                const scopemarks::Vertex a = rx01::BakedAlong(v, eyeZ, alongZ, scale);
                reachZ = std::max(reachZ, std::hypot(a.x, a.y));
            }
            for (const sightmodels::Vertex& v : sightmodels::kRx01Dot) {
                const scopemarks::Vertex a = rx01::BakedAlong(v, eyeTilted, forward, scale);
                const float r = std::hypot(a.x, a.y);
                if (v.u < 0.001f && v.v > 0.999f)
                    middleSlope = r;
                reachT = std::max(reachT, r);
            }
            std::snprintf(what, sizeof(what),
                          "g5 the RX01's bake from the zoomed view's forward: along z the scopemarks bake to the bit (%d); tilted %.2f degrees, its middle %.2e off the "
                          "view's line, its reach %.5f against %.5f along z",
                          bitForBit, g3Up, middleSlope, reachT, reachZ);
            Check(bitForBit && middleSlope < 1e-6f && reachZ > 0.0f && std::fabs(reachT - reachZ) < 0.001f * reachZ && g3Up > 0.3f, what);
            if (!anyMeasured)
                std::printf("     (no gun's RX01 row measured yet: its lens refused on every gun, the runbook's R3)\n");
        }

        // The G3A3's row, measured 2026-12-02 (R3, the run's log): glassdump 87's eye in the dot's bone (-0.0052 0.0373 -0.4026), the heldlog's forward on
        // the frame over 13 s, its mean (0.00009 -0.00761 1), the colour c0 1 0 0, the projections 6.691 (FOV 17) and FOV 40 as the data has them.
        {
            const rx01::OnGun* g3 = rx01::On(23064);
            const bool numbers = g3 && g3->eyeMeasured && g3->eye[0] == -0.0052f && g3->eye[1] == 0.0373f && g3->eye[2] == -0.4026f && g3->forward[0] == 0.00009f &&
                                 g3->forward[1] == -0.00761f && g3->forward[2] == 1.0f && rx01::kColourMeasured && rx01::kColour[0] == 1.0f && rx01::kColour[1] == 0.0f &&
                                 rx01::kColour[2] == 0.0f && std::fabs(g3->weapon - 1.0f / std::tan(Rad(8.5f))) < 2e-4f && std::fabs(g3->world - 1.0f / std::tan(Rad(20.0f))) < 2e-4f;
            std::snprintf(what, sizeof(what),
                          "g5 the RX01's G3A3 row the run's numbers: eye (%.4f %.4f %.4f), forward (%.5f %.5f %.1f), colour (%.0f %.0f %.0f), projections %.3f %.3f",
                          g3 ? g3->eye[0] : 0.0f, g3 ? g3->eye[1] : 0.0f, g3 ? g3->eye[2] : 0.0f, g3 ? g3->forward[0] : 0.0f, g3 ? g3->forward[1] : 0.0f,
                          g3 ? g3->forward[2] : 0.0f, rx01::kColour[0], rx01::kColour[1], rx01::kColour[2], g3 ? g3->weapon : 0.0f, g3 ? g3->world : 0.0f);
            Check(numbers, what);
            // The decision: its dot baked from the eye moved across onto the dot's middle (rx01::BakeEye), along and up as measured. Its middle then on the
            // view's line (under 0.5 mrad of the world); as measured, 5.2 mm right, 31 mrad off it (1.6 m at 50 m). Its size the measured distance's.
            if (g3) {
                const std::array<float, 3> bakeEye = rx01::BakeEye(*g3);
                float middle[3] = {};
                for (const sightmodels::Vertex& v : sightmodels::kRx01Dot)
                    if (v.u < 0.001f && v.v > 0.999f)
                        middle[0] = v.x, middle[1] = v.y, middle[2] = v.z;
                const sightmodels::Vertex mv{middle[0], middle[1], middle[2], 0.0f, 0.0f};
                const float scale = g3->weapon / g3->world;
                const scopemarks::Vertex onLine = rx01::BakedAlong(mv, bakeEye.data(), g3->forward, scale), asMeasured = rx01::BakedAlong(mv, g3->eye, g3->forward, scale);
                const scopemarks::Marks* marks = rx01::MarksOn(23064);
                float bakedMiddle = 1.0f;
                for (size_t i = 0; i < std::size(sightmodels::kRx01Dot); ++i)
                    if (sightmodels::kRx01Dot[i].u < 0.001f && sightmodels::kRx01Dot[i].v > 0.999f)
                        bakedMiddle = std::hypot(rx01::kDots[rx01::IndexOf(g3)][i].x, rx01::kDots[rx01::IndexOf(g3)][i].y);
                std::snprintf(what, sizeof(what),
                              "g5 the RX01's dot on the G3A3 baked across on its middle (the eye x %.5f for %.4f): its middle %.2f mrad off the line (the table's %.2f); "
                              "as measured %.1f mrad off (%.2f m at 50 m); the dot %.3f degrees across (reach %.5f), from %.4f m",
                              bakeEye[0], g3->eye[0], std::hypot(onLine.x, onLine.y) * 1000.0f, bakedMiddle * 1000.0f, std::hypot(asMeasured.x, asMeasured.y) * 1000.0f,
                              std::hypot(asMeasured.x, asMeasured.y) * 50.0f, marks ? 2.0f * std::atan(marks->reach) * 180.0f / kPi : 0.0f, marks ? marks->reach : 0.0f,
                              -g3->eye[2]);
                Check(std::hypot(onLine.x, onLine.y) < 0.0005f && bakedMiddle < 0.0005f && std::hypot(asMeasured.x, asMeasured.y) > 0.025f && marks &&
                          marks->reach > 0.0035f && marks->reach < 0.0050f && bakeEye[1] == g3->eye[1] && bakeEye[2] == g3->eye[2],
                      what);
            }
            // Its lens waits for its word though measured: skin.cpp's kLensWords row (the RX01's body, g_rx01Lens, why), read from weapon.txt "rx01lens",
            // off unless a line says so, SightRefused answering by it after the row's own reason. Checked only in sources that have that word (those of the
            // branch that brought it, lane-sights-1202, and later: they have src\sightlines.h); main's of before its merge, read from the project's folder,
            // haven't it yet.
            if (!Exists(src + "\\sightlines.h")) {
                std::snprintf(what, sizeof(what), "g5 skin.cpp: the RX01's lens's word: %s isn't this test's sources (no sightlines.h in it)", src.c_str());
                Skip(what);
            } else {
                const int lensRow = Count(skin, "{{rx01::kBody[0], rx01::kBody[1], 0}, &g_rx01Lens,"), startsOff = Count(skin, "std::atomic<bool> g_rx01Lens{false};"),
                          word = Count(skin, "std::strstr(line, \"rx01lens\")"), offAgain = Count(skin, "int kobraLine = 0, rx01Lens = 0, suppressorOn = 0;"),
                          set = Count(skin, "g_rx01Lens.exchange(rx01Lens != 0)"), asked = Count(skin, "if (w.body == s.body && !w.on->load(std::memory_order_relaxed))"),
                          first = Count(skin, "if (const char* why = s.unmeasuredOn ? s.unmeasuredOn(gunBody) : nullptr)");
                std::snprintf(what, sizeof(what),
                              "g5 skin.cpp: the RX01's lens waits for weapon.txt \"rx01lens 1\" where measured (its row %d, off at the start %d, read %d, off again with its "
                              "line gone %d, set %d; refused by it %d after the row's own reason %d)",
                              lensRow, startsOff, word, offAgain, set, asked, first);
                Check(lensRow == 1 && startsOff == 1 && word == 1 && offAgain == 1 && set == 1 && asked == 1 && first == 1, what);
            }
        }

        // The bake is scopemarks.ps1's: the Kobra's dot and the ACOG's dark lines made again from their dumps with their rows' numbers.
        struct Bake {
            const char* name;
            unsigned count, start;
            int uvAt;
            float eye[3], weapon, world;
            const scopemarks::Vertex* baked;
            int bakedCount;
        };
        const Bake bakes[] = {{"the Kobra's dot (kKobraBright)", 18, 0, 24, {0.0f, 0.0402f, -0.4236f}, 6.314f, 2.747f, scopemarks::kKobraBright, scopemarks::kKobra.brightCount},
                              {"the ACOG's dark lines (kAcogDark)", 516, 6957, 28, {0.0f, 0.0317f, -0.2674f}, 7.596f, 6.612f, scopemarks::kAcogDark, scopemarks::kAcog.darkCount}};
        for (const Bake& b : bakes) {
            const Dump d = Load(Mesh(dir, b.count, b.start), b.count, b.start, b.uvAt);
            if (!d.read) {
                std::snprintf(what, sizeof(what), "g5 the bake against %s: no build\\mesh_%u_%u_*", b.name, b.count, b.start);
                Skip(what);
                continue;
            }
            float worst = 0.0f, worstUv = 0.0f;
            bool same = static_cast<int>(d.order.size()) == b.bakedCount;
            for (size_t i = 0; same && i < d.order.size(); ++i) {
                const sightmodels::Vertex v{d.order[i].at[0], d.order[i].at[1], d.order[i].at[2], d.order[i].uv[0], d.order[i].uv[1]};
                const scopemarks::Vertex m = sightmodels::Baked(v, b.eye, b.weapon / b.world);
                worst = std::max({worst, std::fabs(m.x - b.baked[i].x), std::fabs(m.y - b.baked[i].y)});
                worstUv = std::max({worstUv, std::fabs(m.u - b.baked[i].u), std::fabs(m.v - b.baked[i].v)});
            }
            std::snprintf(what, sizeof(what), "g5 sightmodels::Baked makes %s again from its dump: %zu vertices, %.7f of slope off at most (its five places), %.6f of the sheet (its four)",
                          b.name, d.order.size(), worst, worstUv);
            Check(same && worst <= 6e-6f && worstUv <= 6e-5f, what);
        }
        // With an eye where it's expected (the dot's middle, as far back as the Kobra's and the EoTech's were), the dot comes out round the line: what the lens
        // would show once measured, never used.
        for (const float back : {0.41f, 0.43f}) {
            const float eye[3] = {0.0f, 0.0342f, -back};
            float most = 0.0f, middle[2] = {};
            for (const sightmodels::Vertex& v : sightmodels::kRx01Dot) {
                const scopemarks::Vertex m = sightmodels::Baked(v, eye, rx01::kWeapon / rx01::kWorld);
                most = std::max(most, std::hypot(m.x, m.y));
                if (v.u < 0.001f && v.v > 0.999f)
                    middle[0] = m.x, middle[1] = m.y;
            }
            std::printf("     (were the eye %.2f m back: the dot %.3f degrees across, its middle %.2f mrad off the line)\n", back, 2.0f * std::atan(most) * 180.0f / kPi,
                        std::hypot(middle[0], middle[1]) * 1000.0f);
        }
    }

    // ---- g6: the Kobra's projection (K1, measured 2026-12-02 on the AKS-74u: "Glass 83_18_0: the view's projection 6.314: a FOV of 18.00") ----
    {
        // Every Kobra the campaign gives (docs/research/weapons-catalog.md: the AK-74M, RPK-74M, Saiga 12K, AKS-74u, KH2002, AN-94, AEK-971, the M1014's
        // forced kit, the AS Val's Comrades-only one, F2000, SCAR-H, USAS-12, PDW-R, MP7, PP-2000, Type 88) at the game's ZoomRenderFov 18; the DAO-12's has
        // no zoom of its own (its gun's); the UMP-45's own 19, on no UMP-45 any level gives.
        const char* campaign[] = {"ak74m/u_ak74m_kobra", "rpk/u_rpk_kobra", "saiga20k/u_saiga_20k_kobra", "aks74u/u_aks74u_kobra", "kh2002/u_kh2002_kobra",
                                  "an94/u_an94_kobra", "aek971/u_aek971_kobra", "m1014/u_m1014_kobra", "asval/u_asval_kobra_sp_paris", "f2000/u_f2000_kobra",
                                  "scar-h/u_scar-h_kobra", "usas-12/u_usas-12_kobra", "magpulpdr/u_magpulpdr_kobra", "mp7/u_mp7_kobra", "pp2000/u_pp2000_kobra",
                                  "type88/u_type88_kobra"};
        int kobras = 0, at18 = 0, campaignAt18 = 0, campaignFound = 0;
        std::string dao, ump;
        for (const std::string& line : Lines(unlocks)) {
            if (line.find("_kobra") == std::string::npos)
                continue;
            std::vector<std::string> cells;
            std::stringstream ss(line);
            for (std::string cell; std::getline(ss, cell, '\t');)
                cells.push_back(cell);
            if (cells.size() < 6)
                continue;
            ++kobras;
            at18 += cells[5] == "18";
            for (const char* c : campaign)
                if (cells[1] == c)
                    ++campaignFound, campaignAt18 += cells[5] == "18";
            if (cells[1] == "dao-12/u_dao-12_kobra")
                dao = cells[5];
            if (cells[1] == "ump45/u_ump45_kobra")
                ump = cells[5];
        }
        const float projection = 1.0f / std::tan(Rad(9.0f)), oldRatio = 7.596f / projection;
        const float reachNow = scopemarks::kKobra.reach, reachWas = 0.0284f;
        if (!kobras) {
            Skip("g6 the Kobra's projection against the game's data: no tools\\recoil\\unlocks.tsv");
        } else {
            std::snprintf(what, sizeof(what),
                          "g6 the Kobra's marks at the game's own projection %.3f (FOV 18), as the data has it on %d of the campaign's %zu Kobras (found %d; every gun: %d "
                          "of %d), the DAO-12's none of its own (\"%s\"), the UMP-45's %s (no level gives one); kKobra's reach %.4f, the 7.596 bake's %.4f over %.3f",
                          projection, campaignAt18, std::size(campaign), campaignFound, at18, kobras, dao.c_str(), ump.c_str(), reachNow, reachWas, oldRatio);
            Check(std::fabs(projection - 6.314f) < 0.001f && campaignFound == static_cast<int>(std::size(campaign)) && campaignAt18 == campaignFound && dao.empty() &&
                      ump == "19" && std::fabs(reachNow * oldRatio - reachWas) < 0.0003f,
                  what);
        }
    }

    // ---- g7: which row a shared own draw is (sightpick.h, skin.cpp's SightOwnRow) ----
    {
        // The table's rows (g1: the Kobra's 4 and the RX01's 8 share their glass, 210/0).
        constexpr size_t kRows = 9, kKobra = 4, kRx01 = 8;
        bool theirs[kRows] = {};
        theirs[kKobra] = theirs[kRx01] = true;
        uint32_t frames[kRows] = {};
        // An AKS-74u with its Kobra put away and a G3A3 with an RX01 drawn the next frame (the Kobra's body last at 1000, the RX01's from 1001): its glass at
        // 1001 and 1002, while the Kobra's body still counts as lately drawn.
        frames[kKobra] = 1000, frames[kRx01] = 1001;
        const int at1001 = sightpick::Latest(kRows, theirs, frames, 1001, 2), at1002 = sightpick::Latest(kRows, theirs, frames, 1002, 2);
        int before = -1;  // the rule before: the first row with its body within two frames
        for (size_t n = 0; n < kRows && before < 0; ++n)
            if (theirs[n] && 1001 - frames[n] <= 2)
                before = static_cast<int>(n);
        // Both bodies in one frame: the first row, as before. The Kobra's alone lately: its own. Neither within two frames: none. A frame serial that
        // wrapped round: its age still counted.
        frames[kKobra] = frames[kRx01] = 2000;
        const int tie = sightpick::Latest(kRows, theirs, frames, 2001, 2);
        frames[kKobra] = 3000, frames[kRx01] = 100;
        const int kobraAlone = sightpick::Latest(kRows, theirs, frames, 3001, 2), none = sightpick::Latest(kRows, theirs, frames, 3010, 2);
        frames[kKobra] = 0xFFFFFFF0u, frames[kRx01] = 0xFFFFFFFFu;
        const int wrapped = sightpick::Latest(kRows, theirs, frames, 1u, 2);
        std::snprintf(what, sizeof(what),
                      "g7 the Kobra's and the RX01's glass at a change from the Kobra's gun to the RX01's: the RX01's from its first body (%d, %d; the first row with its "
                      "body lately, as before: %d); a tie the first row (%d); the Kobra's alone its own (%d); none lately none (%d); a wrapped frame serial (%d)",
                      at1001, at1002, before, tie, kobraAlone, none, wrapped);
        Check(at1001 == static_cast<int>(kRx01) && at1002 == static_cast<int>(kRx01) && before == static_cast<int>(kKobra) && tie == static_cast<int>(kKobra) &&
                  kobraAlone == static_cast<int>(kKobra) && none == -1 && wrapped == static_cast<int>(kRx01),
              what);
        // (Of the rows on the gun in hand since the M98B's review of 2026-12-02: a sight only another gun carries, the ballistic scope's, is none of its
        // rows; every other row on every gun, as before.)
        const std::vector<std::string> skin = Lines(src + "\\skin.cpp");
        const int pick = Count(skin, "return sightpick::Latest(std::size(kHeldSights), theirs, g_heldSightFrame, frameNow, 2);"),
                  once = Count(skin, "const int ownRow = SightOwnRow(here, frameNow, kind.bodyIndices);"),
                  mine = Count(skin, "const bool mine = ownRow == static_cast<int>(n);"),
                  glass = Count(skin, "here == sight.glass && mine && scopezoom::InScene(ctx);"), noBodies = Count(skin, "static_assert(OwnDrawsAreNoBodies(),");
        std::snprintf(what, sizeof(what),
                      "g7 skin.cpp: SightOwnRow by sightpick (%d), taken once a draw before its bodies are noted (%d, no own draw a body: %d), each row's glass, parts and "
                      "marks by it (%d, %d)",
                      pick, once, noBodies, mine, glass);
        Check(pick == 1 && once == 1 && noBodies == 1 && mine == 1 && glass == 1, what);
    }

    std::printf("%d checks, %d failed, %d skipped\n", g_checks, g_failed, g_skipped);
    return g_failed ? 1 : 0;
}
