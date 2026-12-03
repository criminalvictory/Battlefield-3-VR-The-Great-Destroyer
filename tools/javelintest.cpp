// The FGM-148 Javelin (Operation Guillotine's plaza) as src/javelin.h has it, without the game: its rows against its own mesh as the game's files have it
// (build\mesh_22698_72_* the body, build\gamemesh\fgm148_sp_1p_mesh\mesh_72_0_* its two lenses: written by gamesounds --mesh; the checks that read
// them are skipped, and the command named, where they aren't made), its data's identities and the rules of its lock, and the places in the mod's
// sources that take it. Each check prints PASS or FAIL (or SKIP), then the totals; the exit code is the number failed.
//   j1  the mesh: one bone (every vertex on palette 0, its weights whole); the two lenses (their rings' middles and radii); the CLU's line from them
//       (kUp, kRight, kSights on it at the muzzle's z); the tube's axis (rings across it within 1 mm of the line, 14.8 degrees above z, 14.1 above the
//       CLU's line); its front opening and rear end cap (their rings' middles); the handgrips' middles (vertices round each); the stand-in palms 2 cm
//       behind them, on no part of it (2 to 6 cm from its surface); the grips mirrored across kGripsMiddleX, not across x = 0
//   j2  its shot: the data's start, direction and speed its own (ShotOurs), a start last written its own, its FiringFunctionData by the class's vtable,
//       RateOfFire 60 and ReloadTime 3.0 to the bit (FiringOurs), never the Stinger's shot nor the AT4's, another rate or reload, another class; the
//       start's bound (StartFits)
//   j3  its lock: the seven floats (LockFloats), its ZoomLevelLock arrays: its own {LockNever, LockOnRadar} given, given already, its secondary's never,
//       the Stinger's {LockTypeCount, LockOnHeat} and anything else never (LockWord); only a given one put back (LockPutBack); the enum's order (the
//       strings' reverse) borne out by the Stinger's two read in this game; the give's bookkeeping (GivenAfter: -1 only while arrays are still known)
//   j4  when (LockOn, Next): no "javelinlock" line as "javelinbyhand"; in the hands wanted each frame; out of them put back once after 0.5 s, at once
//       when turned off; never put back without a want before; by name (IsJavelinName) the SP and the multiplayer blueprints in any case, nothing else;
//       its data looked for (SeekNext): once a stretch, waiting for another scan; never again in a stretch after a look that kept nothing (a refused
//       lock); again once all it kept has gone, at most once in 15 s; afresh (forgotten, looked for again) after 15 s out of the hands or in a new life;
//       wanted for the start's writer while held with javelinlock 0 (the lock not); the review's sequence: given, put back, a load, the stale array
//       let go of, a look again, the new array given
//   j5  the profile (gunprofile.h, In::handgrips): each hand on its own handgrip (the left's grip the game's left palm, the right's front the game's
//       right palm), the rest as any launcher-pose gun; without handgrips bit for bit as before (the mirror across x = 0); its row, its slot 5
//   j6  its holster by the launchers' rule (holster.h): the left shoulder, behind the neck while a slot-1 gun has that shoulder; a launcher by its kind
//   j7  the sources take it so: skin.cpp (the row opt-in on "javelinbyhand", the lenses drawn with it, its scan and its writer of the start, its frame's
//       want and put-back, the words read where they stand alone, the launchers' sway scan for it, no rifle path; the start put back 36 frames after its
//       last write whatever the words, a never-written start never put back, the look's rules and the give's bookkeeping wired as j3 and j4 have them),
//       hands.cpp (the handgrips into the profile, no steer by the other grip, its slot by ammo's names, its shot from its loaded count, its front grip's
//       buzz), ammo.cpp (the launchers' own count path, the loaded count alone, the life serial), recoilguns.h (its row's body and shape), gunbodies.h
//       (no body yet: free hands asleep for it)
// Usage: javelintest [build folder]   (from the project folder or the worktree: it reads src\*.cpp there)

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "../src/at4shot.h"
#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/holster.h"
#include "../src/javelin.h"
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
float Dist(const float* a, const float* b) {
    return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}

// A dump's draw as its vertices are (the Javelin's one bone is the identity at rest: gamesounds' palette is its rest), and its triangles.
struct Vertex {
    float p[3];
    int bone, weightSum;
};
bool Load(const std::string& stem, unsigned count, unsigned start, std::vector<Vertex>& out, std::vector<std::array<int, 3>>& tris) {
    const std::string dump = ReadText(stem + "dump.txt");
    const auto vb = ReadAll(stem + "vb0.bin"), ib = ReadAll(stem + "ib.bin");
    unsigned c = 0, s = 0, base = 0, stride = 0, offset = 0;
    if (dump.empty() || vb.empty() || ib.empty() || std::sscanf(dump.c_str(), "draw %u %u %u", &c, &s, &base) != 3 || c != count || s != start)
        return false;
    const char* vbLine = std::strstr(dump.c_str(), "vb 0 stride ");
    if (!vbLine || std::sscanf(vbLine, "vb 0 stride %u offset %u", &stride, &offset) != 2 || stride < 16)
        return false;
    std::vector<int> index(vb.size() / stride + 1, -1);
    out.clear(), tris.clear();
    std::array<int, 3> tri{};
    for (unsigned i = 0; i < count; ++i) {
        uint16_t v = 0;
        if ((start + i) * 2 + 2 > ib.size())
            return false;
        std::memcpy(&v, &ib[(start + i) * 2], 2);
        const size_t at = offset + static_cast<size_t>(v + base) * stride;
        if (at + 16 > vb.size())
            return false;
        int& slot = index[(at - offset) / stride];
        if (slot < 0) {
            uint16_t h[3];
            std::memcpy(h, &vb[at], 6);
            Vertex x{{Half(h[0]), Half(h[1]), Half(h[2])}, vb[at + 8], 0};
            for (int k = 0; k < 4; ++k)
                x.weightSum += vb[at + 12 + k];
            slot = static_cast<int>(out.size());
            out.push_back(x);
        }
        tri[i % 3] = slot;
        if (i % 3 == 2)
            tris.push_back(tri);
    }
    return true;
}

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
    cx = -a[0][3] / a[0][0] / 2, cy = -a[1][3] / a[1][1] / 2;
    const double r2 = cx * cx + cy * cy - a[2][3] / a[2][2];
    if (r2 <= 0)
        return false;
    r = std::sqrt(r2);
    return true;
}

// The distance from p to the triangle a, b, c (Ericson's closest point).
float PointTriangle(const float* p, const float* a, const float* b, const float* c) {
    auto sub = [](const float* x, const float* y, float* o) { o[0] = x[0] - y[0], o[1] = x[1] - y[1], o[2] = x[2] - y[2]; };
    auto dot = [](const float* x, const float* y) { return x[0] * y[0] + x[1] * y[1] + x[2] * y[2]; };
    float ab[3], ac[3], ap[3], q[3];
    sub(b, a, ab), sub(c, a, ac), sub(p, a, ap);
    auto at = [&](float u, float v) {
        for (int k = 0; k < 3; ++k)
            q[k] = a[k] + ab[k] * u + ac[k] * v;
        return Dist(p, q);
    };
    const float d1 = dot(ab, ap), d2 = dot(ac, ap);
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

// ---- j1: the mesh ----
void J1(const std::string& dir) {
    std::vector<Vertex> body, glass;
    std::vector<std::array<int, 3>> tris, glassTris;
    if (!Load(dir + "\\mesh_22698_72_", javelin::kBody, javelin::kBodyStart, body, tris)) {
        Skip("j1 the mesh (no build\\mesh_22698_72_*: gamesounds --mesh weapons/fgm148/fgm148_sp_1p_mesh --out build\\gamemesh\\fgm148_sp_1p_mesh, then "
             "its 22698_72 and 22770_22770 files copied into build: docs/research/javelin.md's data steps)");
        return;
    }
    bool oneBone = body.size() == 7007;
    for (const Vertex& v : body)
        oneBone = oneBone && v.bone == 0 && v.weightSum >= 250 && v.weightSum <= 260;
    Check(oneBone, "j1 its 7007 vertices all on its one bone (palette 0), the weights whole: rigid, nothing moves on it");
    char what[512];
    // The two lenses.
    if (Load(dir + "\\gamemesh\\fgm148_sp_1p_mesh\\mesh_72_0_", javelin::kGlassCount, javelin::kGlassStart, glass, glassTris) && glass.size() == 26) {
        // Each lens: its ring (every vertex but its dome's tip), split by z.
        double ex = 0, ey = 0, er = 0, ox = 0, oy = 0, orr = 0;
        std::vector<std::pair<double, double>> eye, obj;
        float eyeZ = 0, objZ = 0;
        int eyeN = 0, objN = 0;
        for (const Vertex& v : glass) {
            if (v.p[2] < 0.65f && std::fabs(v.p[2] - 0.4995f) < 0.0005f)
                eye.emplace_back(v.p[0], v.p[1]), eyeZ += v.p[2], ++eyeN;
            if (v.p[2] > 0.65f && std::fabs(v.p[2] - 0.8203f) < 0.0005f)
                obj.emplace_back(v.p[0], v.p[1]), objZ += v.p[2], ++objN;
        }
        const bool fit = Circle(eye, ex, ey, er) && Circle(obj, ox, oy, orr);
        std::snprintf(what, sizeof(what), "j1 its lenses: the eyepiece's ring (%.4f %.4f) r %.4f at z %.4f (%d sides), the objective's (%.4f %.4f) r %.4f at "
                      "z %.4f (%d): javelin.h's within 0.3 mm", ex, ey, er, eyeN ? eyeZ / eyeN : 0.0f, eyeN, ox, oy, orr, objN ? objZ / objN : 0.0f, objN);
        Check(fit && eyeN == 8 && objN == 16 && std::hypot(ex - javelin::kEyepiece[0], ey - javelin::kEyepiece[1]) < 3e-4 &&
                  std::fabs(er - javelin::kEyepieceRadius) < 3e-4 && std::hypot(ox - javelin::kObjective[0], oy - javelin::kObjective[1]) < 3e-4 &&
                  std::fabs(orr - javelin::kObjectiveRadius) < 3e-4,
              what);
    } else {
        Skip("j1 its lenses (no build\\gamemesh\\fgm148_sp_1p_mesh\\mesh_72_0_*: gamesounds --mesh weapons/fgm148/fgm148_sp_1p_mesh --out "
             "build\\gamemesh\\fgm148_sp_1p_mesh)");
    }
    // The CLU's line from the lenses: its angles and the sights' point.
    const float d[3] = {javelin::kObjective[0] - javelin::kEyepiece[0], javelin::kObjective[1] - javelin::kEyepiece[1],
                        javelin::kObjective[2] - javelin::kEyepiece[2]};
    const float up = -std::atan2(d[1], d[2]) * 180.0f / 3.14159265f, right = std::atan2(-d[0], d[2]) * 180.0f / 3.14159265f;
    float onLine[3];
    javelin::SightLineAt(javelin::kMuzzle[2], onLine);
    std::snprintf(what, sizeof(what), "j1 the CLU's line from its lenses: %.3f degrees below z (kUp %.2f), %.3f right (kRight %.2f); kSights on it at the "
                  "muzzle's z, %.2f mm off", up, javelin::kUp, right, javelin::kRight, Dist(onLine, javelin::kSights) * 1000.0f);
    Check(std::fabs(up - javelin::kUp) < 0.01f && std::fabs(right - javelin::kRight) < 0.01f && Dist(onLine, javelin::kSights) < 0.0002f, what);
    // The tube: its clean rings across its axis (slabs 8 mm thick every centimetre along it, points within 13 cm of it: a least-squares circle round
    // to 0.5 mm, 6 to 13 cm round), each one's middle within 3 mm of the axis.
    const float* a = javelin::kTubeAxis;
    float u[3] = {1, 0, 0};
    const float ua = u[0] * a[0];
    for (int k = 0; k < 3; ++k)
        u[k] -= ua * a[k];
    const float ul = std::sqrt(u[0] * u[0] + u[1] * u[1] + u[2] * u[2]);
    for (float& c : u)
        c /= ul;
    const float w[3] = {a[1] * u[2] - a[2] * u[1], a[2] * u[0] - a[0] * u[2], a[0] * u[1] - a[1] * u[0]};
    auto along = [&](const float* p) {
        float s = 0;
        for (int k = 0; k < 3; ++k)
            s += (p[k] - javelin::kTubeAxisPoint[k]) * a[k];
        return s;
    };
    auto radial = [&](const float* p) {
        const float t = along(p);
        float q[3];
        for (int k = 0; k < 3; ++k)
            q[k] = p[k] - javelin::kTubeAxisPoint[k] - a[k] * t;
        return std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
    };
    int rings = 0, onAxis = 0;
    double worst = 0;
    for (int step = -137; step <= 0; ++step) {
        const float t = step * 0.01f;
        std::vector<std::pair<double, double>> pts;
        for (const Vertex& v : body) {
            if (std::fabs(along(v.p) - t) > 0.004f || radial(v.p) > 0.13f)
                continue;
            float q[3];
            for (int k = 0; k < 3; ++k)
                q[k] = v.p[k] - javelin::kTubeAxisPoint[k];
            pts.emplace_back(q[0] * u[0] + q[1] * u[1] + q[2] * u[2], q[0] * w[0] + q[1] * w[1] + q[2] * w[2]);
        }
        double cu = 0, cw = 0, r = 0;
        if (pts.size() < 8 || !Circle(pts, cu, cw, r) || r < 0.06 || r > 0.13)
            continue;
        double rms = 0;
        for (const auto& q : pts)
            rms += (std::hypot(q.first - cu, q.second - cw) - r) * (std::hypot(q.first - cu, q.second - cw) - r);
        if (std::sqrt(rms / pts.size()) > 0.0005)
            continue;
        ++rings;
        worst = std::fmax(worst, std::hypot(cu, cw));
        onAxis += std::hypot(cu, cw) < 0.003 ? 1 : 0;
    }
    const float tubeUp = std::atan2(a[1], a[2]) * 180.0f / 3.14159265f;
    std::snprintf(what, sizeof(what), "j1 the tube's axis %.2f degrees above z (%.2f above the CLU's line, kTubeAboveSights %.2f): %d of %d clean rings across "
                  "it with their middles within 3 mm of it (the worst %.1f mm)", tubeUp, tubeUp + javelin::kUp, javelin::kTubeAboveSights, onAxis, rings,
                  worst * 1000.0);
    Check(rings >= 5 && onAxis == rings && std::fabs(tubeUp + javelin::kUp - javelin::kTubeAboveSights) < 0.02f, what);
    // Its two ends: the front opening and the rear end cap, each the middle of its flat ring (the vertices within 4 mm of its end along the axis).
    float tmin = 1e9f, tmax = -1e9f;
    for (const Vertex& v : body)
        if (radial(v.p) < 0.2f)
            tmin = std::fmin(tmin, along(v.p)), tmax = std::fmax(tmax, along(v.p));
    const float front = along(javelin::kMuzzle), rear = along(javelin::kRear);
    std::snprintf(what, sizeof(what), "j1 the tube's ends along its axis: the front opening's middle %.1f mm from its front face, %.1f mm off the axis; the rear "
                  "end cap's %.1f mm from its back, %.1f mm off", (tmax - front) * 1000.0f, radial(javelin::kMuzzle) * 1000.0f, (rear - tmin) * 1000.0f,
                  radial(javelin::kRear) * 1000.0f);
    Check(std::fabs(tmax - front) < 0.004f && radial(javelin::kMuzzle) < 0.001f && std::fabs(rear - tmin) < 0.004f && radial(javelin::kRear) < 0.003f, what);
    // The handgrips: vertices round each middle (within 3 cm), and the stand-in palms 2 cm behind them, off the launcher's surface by 1.5 to 6 cm.
    int nearRight = 0, nearLeft = 0;
    for (const Vertex& v : body)
        nearRight += Dist(v.p, javelin::kRightGrip) < 0.03f ? 1 : 0, nearLeft += Dist(v.p, javelin::kLeftGrip) < 0.03f ? 1 : 0;
    float rightOff = 1e9f, leftOff = 1e9f;
    for (const auto& t : tris) {
        rightOff = std::fmin(rightOff, PointTriangle(javelin::kStandInRightPalm, body[t[0]].p, body[t[1]].p, body[t[2]].p));
        leftOff = std::fmin(leftOff, PointTriangle(javelin::kStandInLeftPalm, body[t[0]].p, body[t[1]].p, body[t[2]].p));
    }
    std::snprintf(what, sizeof(what), "j1 its handgrips: %d and %d vertices within 3 cm of their middles; the stand-in palms 2 cm behind them, %.1f and %.1f mm from "
                  "its surface (on it, not in the air: within 3 cm)", nearRight, nearLeft, rightOff * 1000.0f, leftOff * 1000.0f);
    Check(nearRight >= 20 && nearLeft >= 20 && rightOff < 0.03f && leftOff < 0.03f &&
              std::fabs(javelin::kRightGrip[2] - javelin::kStandInRightPalm[2] - 0.02f) < 1e-4f &&
              std::fabs(javelin::kLeftGrip[2] - javelin::kStandInLeftPalm[2] - 0.02f) < 1e-4f,
          what);
    const float mirrored = 2.0f * javelin::kGripsMiddleX - javelin::kRightGrip[0];
    std::snprintf(what, sizeof(what), "j1 the grips mirror each other across x %.4f (the right's mirrored lands %.1f mm from the left's), not across x 0 (%.0f mm off)",
                  javelin::kGripsMiddleX, std::fabs(mirrored - javelin::kLeftGrip[0]) * 1000.0f, std::fabs(-javelin::kRightGrip[0] - javelin::kLeftGrip[0]) * 1000.0f);
    Check(std::fabs(mirrored - javelin::kLeftGrip[0]) < 0.001f && std::fabs(-javelin::kRightGrip[0] - javelin::kLeftGrip[0]) > 0.2f, what);
}

// A FiringFunctionData as the game lays it out (at4shot.h's places), with the given numbers.
std::vector<uint8_t> Firing(uint32_t vtable, float rate, float reload, const float* start, const float* direction, float speed) {
    std::vector<uint8_t> f(at4shot::kFiringBytes, 0);
    std::memcpy(f.data(), &vtable, 4);
    std::memcpy(f.data() + at4shot::kRateAt, &rate, 4);
    std::memcpy(f.data() + at4shot::kReloadAt, &reload, 4);
    float shot[11] = {start[0], start[1], start[2], 0, direction[0], direction[1], direction[2], 0, 0, 0, speed};
    std::memcpy(f.data() + at4shot::kShotAt, shot, sizeof(shot));
    return f;
}

// ---- j2: its shot ----
void J2() {
    const float start[3] = {-0.15f, -0.30f, 0.0f}, dir[3] = {0.0f, 0.12f, 1.0f};
    const auto own = Firing(at4shot::kFiringVtable, 60.0f, 3.0f, start, dir, 16.0f);
    Check(javelin::FiringOurs(own.data(), nullptr), "j2 its own FiringFunctionData (Venice-EBX's FGM148_SP: the class's vtable, 60, 3.0, its shot) is its own");
    const float written[3] = {0.25f, -0.05f, 0.62f};
    auto moved = own;
    std::memcpy(moved.data() + at4shot::kShotAt, written, sizeof(written));
    Check(!javelin::FiringOurs(moved.data(), nullptr) && javelin::FiringOurs(moved.data(), written),
          "j2 its start once written: its own only with the start last written there (the writer's and the putting back's read)");
    const float stingerStart[3] = {-0.2f, -0.065f, 0.35f};
    Check(!javelin::FiringOurs(Firing(at4shot::kFiringVtable, 60.0f, 3.0f, stingerStart, dir, 16.0f).data(), nullptr),
          "j2 the Stinger's shot (-0.2 -0.065 0.35, the same direction and speed) never its own");
    const float at4Start[3] = {-0.3f, -0.1f, 2.0f}, at4Dir[3] = {0.0f, 0.01f, 1.0f};
    Check(!javelin::FiringOurs(Firing(at4shot::kFiringVtable, 350.0f, 4.2f, at4Start, at4Dir, 40.0f).data(), nullptr) &&
              !javelin::FiringOurs(Firing(at4shot::kFiringVtable, 350.0f, 4.2f, start, dir, 16.0f).data(), nullptr),
          "j2 the AT4's never, nor its shot with the AT4's rate and reload");
    Check(!javelin::FiringOurs(Firing(at4shot::kFiringVtable, 60.0f, 4.3f, start, dir, 16.0f).data(), nullptr) &&
              !javelin::FiringOurs(Firing(at4shot::kFiringVtable + 4, 60.0f, 3.0f, start, dir, 16.0f).data(), nullptr) &&
              !javelin::FiringOurs(Firing(at4shot::kFiringVtable, 60.0f, 3.0f, start, dir, 40.0f).data(), nullptr),
          "j2 another reload time, another class (vtable) or another speed: never its own");
    const float far[3] = {0.5f, 0.5f, 3.2f}, nan[3] = {std::nanf(""), 0.0f, 0.5f};
    Check(javelin::StartFits(written) && !javelin::StartFits(far) && !javelin::StartFits(nan) && !javelin::StartFits(nullptr),
          "j2 a start written only within 3 m of the eye and finite (the AT4's bound)");
    uint32_t rateBits = 0, reloadBits = 0;
    std::memcpy(&rateBits, &javelin::kRate, 4), std::memcpy(&reloadBits, &javelin::kReload, 4);
    Check(rateBits == 0x42700000u && reloadBits == 0x40400000u, "j2 its rate and reload to the bit (42700000, 40400000)");
}

// ---- j3: its lock ----
void J3() {
    const float own[7] = {2.5f, 4.0f, 1.0f, 0.06f, 10.0f, 500.0f, 5.0f}, stinger[7] = {2.0f, 0.25f, 0.5f, 0.06f, 10.0f, 3000.0f, 5.0f};
    Check(javelin::LockFloats(own) && !javelin::LockFloats(stinger), "j3 its seven floats (2.5 4 1 0.06 10 500 5) its own, the Stinger's (2 0.25 0.5 ... 3000 5) never");
    using javelin::Lock;
    javelin::ZoomLocks z{2, 0.0f, javelin::kLockNever, 0.0f, javelin::kLockOnRadar};
    Check(javelin::LockWord(z) == Lock::kWrite, "j3 its own array {LockNever 4, LockOnRadar 1}: given");
    z.type0 = javelin::kLockOnRadar;
    Check(javelin::LockWord(z) == Lock::kAlready && javelin::LockPutBack(z), "j3 {1, 1}: given already, and put back once it's out of the hands");
    z = javelin::ZoomLocks{2, 0.0f, javelin::kLockNever, 0.0f, javelin::kLockNever};
    Check(javelin::LockWord(z) == Lock::kSecondary && !javelin::LockPutBack(z), "j3 its secondary controller's {4, 4}: never touched");
    const javelin::ZoomLocks stingers{2, 0.0f, javelin::kLockTypeCount, 0.0f, javelin::kLockOnHeat};
    const javelin::ZoomLocks three{3, 0.0f, javelin::kLockNever, 0.0f, javelin::kLockOnRadar};
    const javelin::ZoomLocks tagged{2, 50.0f, javelin::kLockNever, 0.0f, javelin::kLockOnRadar};
    const javelin::ZoomLocks heat{2, 0.0f, javelin::kLockNever, 0.0f, javelin::kLockOnHeat};
    Check(javelin::LockWord(stingers) == Lock::kNotOurs && javelin::LockWord(three) == Lock::kNotOurs && javelin::LockWord(tagged) == Lock::kNotOurs &&
              javelin::LockWord(heat) == Lock::kNotOurs && !javelin::LockPutBack(stingers),
          "j3 never: the Stinger's {5, 2}, a count other than 2, an outline distance, {4, 2}: said, nothing written");
    // The enum's order: bf3.exe's strings list its names in reverse (LockTypeCount, LockNever, LockOnLaserPainted, LockOnHeat, LockOnRadar, LockAlways);
    // the Stinger's two read in this game (other-guns.md: 5 its unzoomed LockTypeCount, 2 its zoomed LockOnHeat) are that order's.
    const char* strings[6] = {"LockTypeCount", "LockNever", "LockOnLaserPainted", "LockOnHeat", "LockOnRadar", "LockAlways"};
    const uint32_t mine[6] = {javelin::kLockTypeCount, javelin::kLockNever, javelin::kLockOnLaserPainted, javelin::kLockOnHeat, javelin::kLockOnRadar,
                              javelin::kLockAlways};
    bool reversed = true;
    for (int i = 0; i < 6; ++i)
        reversed = reversed && mine[i] == static_cast<uint32_t>(5 - i);
    Check(reversed && javelin::kLockTypeCount == 5 && javelin::kLockOnHeat == 2 && std::strcmp(strings[3], "LockOnHeat") == 0,
          "j3 LockType's numbers the strings' order reversed (LockAlways 0 .. LockTypeCount 5), the Stinger's 5 and 2 read in this game that order's");
    Check(sizeof(javelin::ZoomLocks) == 20, "j3 its array read whole from 4 bytes before it: the count and two {distance, type} (20 bytes)");
    Check(javelin::GivenAfter(1, 1) == 1 && javelin::GivenAfter(2, 2) == 2 && javelin::GivenAfter(0, 1) == -1 && javelin::GivenAfter(0, 0) == 0,
          "j3 the give's bookkeeping: the count given; none given with arrays still known (each given already) -1, read no more; none known any more "
          "(each gone or no longer its data's) 0, so the next array kept is given (the review: a -1 blocked the arrays a look kept after a load)");
}

// ---- j4: when ----
void J4() {
    Check(!javelin::LockOn(-1, false) && javelin::LockOn(-1, true) && javelin::LockOn(1, false) && !javelin::LockOn(0, true),
          "j4 its lock the mod's: no javelinlock line as javelinbyhand, \"javelinlock 1\" always, \"javelinlock 0\" never");
    javelin::When w;
    using javelin::Step;
    bool steps = javelin::Next(w, true, false, 1000) == Step::kNothing;  // (never wanted: nothing to put back)
    steps = steps && javelin::Next(w, true, true, 2000) == Step::kWant && javelin::Next(w, true, true, 2016) == Step::kWant;
    steps = steps && javelin::Next(w, true, false, 2400) == Step::kNothing && javelin::Next(w, true, false, 2517) == Step::kPutBack;
    steps = steps && javelin::Next(w, true, false, 2600) == Step::kNothing && javelin::Next(w, true, false, 9000) == Step::kNothing;
    Check(steps, "j4 in the hands: wanted each frame; out of them: nothing for 0.5 s, then put back once, then nothing");
    javelin::When w2;
    steps = javelin::Next(w2, true, true, 100) == Step::kWant && javelin::Next(w2, false, true, 116) == Step::kPutBack &&
            javelin::Next(w2, false, true, 132) == Step::kNothing;
    Check(steps, "j4 turned off while in the hands: put back at once, then nothing (the game's own lock)");
    javelin::When w3;
    steps = javelin::Next(w3, true, true, 0) == Step::kWant && javelin::Next(w3, true, false, 300) == Step::kNothing &&
            javelin::Next(w3, true, true, 400) == Step::kWant && javelin::Next(w3, true, false, 800) == Step::kNothing &&
            javelin::Next(w3, true, false, 900) == Step::kPutBack;
    Check(steps, "j4 back in the hands within 0.5 s (a holster's draw, a switch's frame): kept, the half second counted from the last frame in them");
    Check(javelin::IsJavelinName("Weapons/FGM148/FGM148_SP") && javelin::IsJavelinName("weapons/fgm148/fgm148_sp") && javelin::IsJavelinName("Weapons/FGM148/FGM148") &&
              !javelin::IsJavelinName("Weapons/FGM148/FGM148_SPX") && !javelin::IsJavelinName("Weapons/FIM92A/FIM92A_SP_Valley") &&
              !javelin::IsJavelinName("Weapons/M136/M136") && !javelin::IsJavelinName("") && !javelin::IsJavelinName(nullptr),
          "j4 by name: FGM148_SP and the multiplayer FGM148 in any case, never the Stinger, the AT4, another or none");
    // Its data looked for (SeekNext): once a stretch, afresh after 15 s out of the hands or in a new life.
    using javelin::SeekNext;
    using javelin::SeekStep;
    auto is = [](SeekStep s, bool forget, bool look) { return s.forget == forget && s.look == look; };
    {
        javelin::Seek s;
        bool ok = is(SeekNext(s, false, 1, 500, false, false, false), false, false);  // (not wanted: nothing)
        ok = ok && is(SeekNext(s, true, 1, 1000, false, false, true), true, false);   // the first want: a new stretch, the look waits for the scan running
        ok = ok && is(SeekNext(s, true, 1, 1016, false, false, false), false, true);  // ... and starts once it's over
        ok = ok && is(SeekNext(s, true, 1, 1032, false, false, false), false, false); // (its look under way: no other)
        for (unsigned long long t = 1048; t < 120000; t += 16)                         // found and known, two minutes held: no other
            ok = ok && is(SeekNext(s, true, 1, t, true, true, false), false, false);
        Check(ok, "j4 its data looked for once a stretch: not wanted nothing; the first want a new stretch, its look waiting for another scan, then made "
                  "once; found, never again while it's known (no scan every 15 s while held)");
    }
    {
        // The review's: a look that kept nothing (the enum not as read: each array refused), or found nothing, isn't made again while it's held.
        javelin::Seek s;
        bool ok = is(SeekNext(s, true, 1, 1000, false, false, false), true, true);
        for (unsigned long long t = 1016; t < 120000; t += 16)
            ok = ok && is(SeekNext(s, true, 1, t, false, false, false), false, false);
        Check(ok, "j4 a look that kept nothing (its lock's arrays refused, or nothing found): not made again in that stretch, two minutes held (the "
                  "review: a whole-memory walk every 15 s)");
    }
    {
        // Found, then all of it gone within the stretch (each read failed, or read as no Javelin's): looked for again, at most once in 15 s.
        javelin::Seek s;
        bool ok = is(SeekNext(s, true, 1, 1000, false, false, false), true, true);
        ok = ok && is(SeekNext(s, true, 1, 9000, false, true, false), false, false);    // (gone 8 s after the look: not yet)
        ok = ok && is(SeekNext(s, true, 1, 16000, false, true, false), false, true);    // 15 s after the look: again
        ok = ok && is(SeekNext(s, true, 1, 16016, false, false, false), false, false);  // (its look under way)
        ok = ok && is(SeekNext(s, true, 1, 20000, false, true, false), false, false);   // (gone again: 15 s from that look)
        ok = ok && is(SeekNext(s, true, 1, 31000, false, true, false), false, true);
        Check(ok, "j4 found, then all it kept gone within a stretch: looked for again 15 s after the last look, no sooner");
    }
    {
        javelin::Seek s;
        bool ok = is(SeekNext(s, true, 1, 1000, false, false, false), true, true);
        ok = ok && is(SeekNext(s, true, 1, 5000, true, true, false), false, false);
        ok = ok && is(SeekNext(s, false, 1, 6000, true, true, false), false, false);    // (out of the hands: nothing)
        ok = ok && is(SeekNext(s, true, 1, 19000, true, true, false), false, false);    // back after 14 s: the same stretch
        ok = ok && is(SeekNext(s, true, 1, 34000, true, true, false), true, true);      // back after 15 s: afresh, forgotten and looked for
        ok = ok && is(SeekNext(s, true, 2, 34016, true, true, false), true, true);      // a new life at once (a death, a checkpoint): afresh too
        ok = ok && is(SeekNext(s, true, 2, 34032, true, true, false), false, false);
        Check(ok, "j4 afresh (what's known put back and forgotten, then looked for) after 15 s out of the hands or in a new life, not after 14 s");
    }
    {
        // javelinbyhand 1 with javelinlock 0: the lock never wanted (Next), the data still looked for while held (the start's writer), its own stretch.
        javelin::When w;
        javelin::Seek s;
        const bool on = javelin::LockOn(0, true), held = true;
        const javelin::Step step = javelin::Next(w, on, held, 1000);
        const SeekStep seek = SeekNext(s, step == Step::kWant || held, 1, 1000, false, false, false);
        Check(!on && step == Step::kNothing && seek.look, "j4 javelinbyhand 1 with javelinlock 0: its lock never the mod's, its data looked for all the "
                                                          "same while held (its missile's start from the tube: the review)");
    }
    {
        // The review's sequence (finding 1 and 5): given, put back half a second out of the hands, a load (a new life) puts other things where its array
        // was and its data elsewhere; back in the hands: afresh, the stale array let go of, the new one kept by the look and given.
        javelin::When w;
        javelin::Seek s;
        javelin::ZoomLocks old{2, 0.0f, javelin::kLockNever, 0.0f, javelin::kLockOnRadar}, fresh = old;
        int given = 0;
        bool ok = javelin::Next(w, true, true, 1000) == Step::kWant && SeekNext(s, true, 1, 1000, false, false, false).look;
        // The look keeps the old array; the give writes it.
        ok = ok && javelin::LockWord(old) == javelin::Lock::kWrite;
        old.type0 = javelin::kLockOnRadar;
        given = javelin::GivenAfter(1, 1);
        ok = ok && given == 1 && javelin::LockWord(old) == javelin::Lock::kAlready;
        // Out of the hands (death): put back half a second on.
        ok = ok && javelin::Next(w, true, false, 1200) == Step::kNothing && javelin::Next(w, true, false, 1700) == Step::kPutBack && javelin::LockPutBack(old);
        old.type0 = javelin::kLockNever;
        given = 0;
        // The load: the old place reads as another's now.
        old = javelin::ZoomLocks{7, 1.5f, 99, 0.0f, 3};
        // Back in the hands in the new life, 9 s on: afresh (forget: the old array let go of), looked for: the new array kept, then given.
        ok = ok && javelin::Next(w, true, true, 10000) == Step::kWant;
        const SeekStep back = SeekNext(s, true, 2, 10000, true, true, false);
        ok = ok && back.forget && back.look && javelin::LockWord(old) == javelin::Lock::kNotOurs;
        ok = ok && given == 0 && javelin::LockWord(fresh) == javelin::Lock::kWrite && javelin::GivenAfter(1, 1) == 1;
        // Without the new life (the same life, back within 15 s), the stale array read as another's is let go of: none known, so 0, never -1; the look
        // again once all it kept has gone (15 s after the last look).
        javelin::Seek t;
        ok = ok && SeekNext(t, true, 1, 1000, false, false, false).look && javelin::GivenAfter(0, 0) == 0 &&
             is(SeekNext(t, true, 1, 9000, false, true, false), false, false) && is(SeekNext(t, true, 1, 16000, false, true, false), false, true);
        Check(ok, "j4 the review's sequence: given, put back, a load; back in the hands afresh, the stale array let go of, the new one kept and given "
                  "(never a -1 holding off the new array; the same life: looked for again once all it kept is gone)");
    }
}

// ---- j5: the profile ----
gunprofile::In JavelinIn(bool handgrips) {
    gunprofile::In in;
    in.held = true;
    in.heldId = javelin::kBody;
    in.heldShape = javelin::kShape;
    std::memcpy(in.launcherGrip, javelin::kStandInRightPalm, sizeof(in.launcherGrip));
    std::memcpy(in.launcherFront, javelin::kStandInLeftPalm, sizeof(in.launcherFront));
    in.launcherUp = javelin::kUp;
    in.launcherRight = javelin::kRight;
    static const loose::Spec spec{.name = "test", .boxMin = {-0.2f, -0.3f, -0.4f}, .boxMax = {0.3f, 0.2f, 0.9f}};
    in.body = &spec;
    const float lo[3] = {-0.2f, -0.3f, -0.4f}, hi[3] = {0.3f, 0.2f, 0.9f};
    std::memcpy(in.bodyMin, lo, sizeof(lo)), std::memcpy(in.bodyMax, hi, sizeof(hi));
    in.handgrips = handgrips;
    return in;
}
void J5() {
    Check(gunprofile::RowOf(javelin::kShape) == gunprofile::kJavelinRow && std::strcmp(gunprofile::NameOf(javelin::kShape), "Javelin") == 0 &&
              gunprofile::kJavelinRow == 20 && gunprofile::RowOf("r870") == 18 && gunprofile::RowOf("scarh") == 19 &&
              gunprofile::RowOf("m320alone") == 21 && gunprofile::RowOf("at4") == gunprofile::kAt4Row && gunprofile::RowOf("fim92") == gunprofile::kStingerRow,
          "j5 gunprofile.h: its row 20 (after the 870's 18 and the SCAR-H's 19, before the standalone M320's 21; the Stinger's 9 and the AT4's 15 as they "
          "were)");
    const gunprofile::Profile p = gunprofile::Make(JavelinIn(true));
    bool own = p.pose == gunprofile::Pose::kLauncher && p.id == javelin::kBody && p.slot == 5 && std::strcmp(p.name, "Javelin") == 0 &&
               std::strcmp(p.front, "other handgrip") == 0;
    for (int k = 0; k < 3; ++k)
        own = own && p.anchor[1][k] == javelin::kStandInRightPalm[k] && p.anchor[0][k] == javelin::kStandInLeftPalm[k] &&
              p.support[0][k] == javelin::kStandInLeftPalm[k] && p.support[1][k] == javelin::kStandInRightPalm[k];
    Check(own, "j5 handgrips: the right's grip its right palm, the left's grip the game's own left palm (never the right's mirrored), the right's front the "
               "game's right palm; slot 5, \"other handgrip\"");
    const gunprofile::Profile q = gunprofile::Make(JavelinIn(false));
    bool before = q.pose == gunprofile::Pose::kLauncher && std::strcmp(q.front, "handguard") == 0 && q.slot == 5;
    for (int k = 0; k < 3; ++k)
        before = before && q.anchor[0][k] == (k == 0 ? -javelin::kStandInRightPalm[0] : javelin::kStandInRightPalm[k]) &&
                 q.support[1][k] == (k == 0 ? -javelin::kStandInLeftPalm[0] : javelin::kStandInLeftPalm[k]);
    Check(before, "j5 without handgrips (every other gun): the mirror across x = 0 as before, bit for bit");
    // Every other held gun's profile is unchanged by the field: the AT4's row as a test.
    gunprofile::In at4 = JavelinIn(false);
    at4.heldShape = "at4", at4.heldId = 15987;
    const gunprofile::Profile a = gunprofile::Make(at4);
    Check(a.slot == 0 && std::strcmp(a.front, "front grip") == 0, "j5 the AT4's profile as before (slot 0 by its kit, \"front grip\")");
    // Its recoil row by its body and its shape (recoilgen from kick.tsv), its loose body (gunbodyfit).
    const recoilguns::Row* row = recoilguns::ByBody(javelin::kBody);
    Check(row && row == recoilguns::ByShape(javelin::kShape) && row->kind == recoil::Kind::kMissile && row->rate == 60.0f && row->speed == 16.0f &&
              recoilguns::SameName("Weapons/FGM148/FGM148_SP", row->blueprint),
          "j5 recoilguns.h: its row by its body 22698 and its shape, a missile, 60 a minute at 16 m/s, its blueprint FGM148_SP");
    // No loose body yet (a gun's 22 hull points leave its mesh 4 to 6 cm past them: tools/gunbodyfit.cpp): so its profile is none and free hands sleep
    // for it (the right hand holds it, it never drops, no holster by hand), the safe way, till a launcher's own hull is made.
    const gunbodies::Body* body = gunbodies::For(javelin::kShape);
    gunprofile::In none = JavelinIn(true);
    none.body = body ? body->spec : nullptr;
    Check(!body && gunprofile::Make(none).pose == gunprofile::Pose::kNone,
          "j5 gunbodies.h: no loose body for it yet: its profile none, free hands asleep for it (held by the right hand, never dropped)");
}

// ---- j6: its holster ----
void J6() {
    holster::Settings s;
    holster::SlotIn slots[holster::kSlots];
    slots[0].carried = true, slots[0].known = true;           // the M4A1
    slots[5].carried = true, slots[5].launcher = true;        // the Javelin, a missile by its kind
    slots[5].known = true;
    Check(holster::KitRole(slots, s, 5) == holster::Role::kLauncher, "j6 the Javelin in slot 5, a launcher by its kind: the launchers' role");
    Check(holster::PlaceOfRole(holster::Role::kLauncher, false, s) == holster::Place::kLeftShoulder,
          "j6 its place: the LEFT shoulder (the owner's launchers' shoulder, 2026-11-15)");
    slots[1].carried = true, slots[1].known = true;           // the 870 in slot 1: the secondary's left shoulder
    Check(holster::PlaceOfRole(holster::Role::kLauncher, true, s) == holster::Place::kNeck,
          "j6 with a slot-1 gun on the left shoulder (Guillotine's 870 put there): behind the neck (the launchers' rule)");
}

// ---- j7: the sources ----
bool Has(const std::string& text, const char* line) {
    return text.find(line) != std::string::npos;
}
void J7() {
    const std::string skin = ReadText("src\\skin.cpp"), hands = ReadText("src\\hands.cpp"), ammo = ReadText("src\\ammo.cpp");
    if (skin.empty() || hands.empty() || ammo.empty()) {
        Skip("j7 the sources (src\\skin.cpp, hands.cpp or ammo.cpp not there: run from the project folder or the worktree)");
        return;
    }
    // (A tree without the Javelin at all, main before this lane's merge, is another tree's sources: its checks there are the merge's, never passed.)
    if (!Has(skin, "#include \"javelin.h\"")) {
        Skip("j7 the sources there are a tree without the Javelin (src\\skin.cpp includes no javelin.h: main before this lane's merge): run from the worktree");
        return;
    }
    Check(Has(skin, "javelin::kBodyStart, -1, 0, javelin::kRight, !javelin::kPalmsMeasured, !javelin::kEyeMeasured, kOptInJavelin},") &&
              Has(skin, "    case kOptInJavelin:\n        return g_javelinByHand.load(std::memory_order_relaxed);"),
          "j7 skin.cpp: its row opt-in on \"javelinbyhand\" (kOptInJavelin, KindOn), its palms learned, no zoomed eye, the CLU's right");
    Check(Has(skin, "{javelin::kBody, javelin::kGlassCount, javelin::kGlassStart},"), "j7 skin.cpp: its two lenses drawn with it from its first draw (kHeldParts)");
    Check(Has(skin, "weaponwords::WordAt(line, \"javelinbyhand\")") && Has(skin, "weaponwords::WordAt(line, \"javelinlock\")") &&
              weaponwords::WordAt("javelinlock 0", "javelinlock") && !weaponwords::WordAt("javelinlocks 1", "javelinlock") &&
              !weaponwords::WordAt("javelinbyhand 1", "javelinlock"),
          "j7 skin.cpp: its words read where they stand alone");
    Check(Has(skin, "} else if (t.gun && kind.spreadGun == kJavelinGun) {") && Has(skin, "javelin::StartFits(start)") &&
              Has(skin, "if (!JavelinShotThere(place, g_javelinShotLast[n])) {"),
          "j7 skin.cpp: its missile's start written from the tube's front opening while a hand holds it, over its own data as read again each time");
    Check(Has(skin, "    JavelinFrame();  // (the Javelin in the hands: its lock with no zoom, its data looked for; half a second out, both put back)") &&
              Has(skin, "const javelin::Step step = javelin::Next(g_javelinWhen, on, inHands, now);") &&
              Has(skin, "    if (step == javelin::Step::kPutBack)\n        RestoreJavelinLock(!on);"),
          "j7 skin.cpp: each frame its lock's want and its putting back (Update's JavelinFrame), at once when the word goes off");
    // The review of 2026-12-02: the start put back by its own writes' frames (whatever the words), never a start never written; the look's rules and the
    // give's bookkeeping wired as j3 and j4 have them.
    {
        const size_t frame = skin.find("void JavelinFrame() {"), restore = skin.find("void RestoreJavelinShot() {");
        const std::string body = frame == std::string::npos ? "" : skin.substr(frame, 600);
        const std::string put = restore == std::string::npos ? "" : skin.substr(restore, 700);
        Check(body.find("    RestoreJavelinShot();\n") != std::string::npos &&
                  put.find("if (!frame || static_cast<int32_t>(g_frameSerial.load(std::memory_order_relaxed) - frame) < 36)") != std::string::npos &&
                  Has(skin, "g_javelinShotFrame = frameNow ? frameNow : 1;"),
              "j7 skin.cpp: its missile's start put back 36 frames after its writer's last write, whatever the words (javelinlock 0 too: the review)");
    }
    Check(Has(skin, "            std::memcmp(g_javelinShotLast[n], kJavelinNever, sizeof(kJavelinNever)) == 0)\n            continue;  // (as its data has it, or never written)") &&
              Has(skin, "                std::memcpy(g_javelinShotLast[n], kJavelinNever, sizeof(kJavelinNever));\n                g_javelinShot[n].store(place, std::memory_order_relaxed);"),
          "j7 skin.cpp: a place a look adds never written (its last 0), and a start never written never put back nor said (the review)");
    Check(Has(skin, "const javelin::SeekStep seek = javelin::SeekNext(g_javelinSeek, step == javelin::Step::kWant || held, ammo::LifeSerial(), now, known || anyLock,") &&
              Has(skin, "    if (seek.forget) {\n        ForgetJavelin();") && Has(skin, "    if (seek.look) {\n        g_javelinFound = false;\n        StartScan(FindJavelin, nullptr);") &&
              Has(skin, "    g_javelinFound = known > 0 || kept > 0;"),
          "j7 skin.cpp: its data looked for by SeekNext (for the lock's want or held, the life, what's known, the last look's find), forgotten afresh");
    Check(Has(skin, "        g_javelinLocksGiven = javelin::GivenAfter(given, kept);") && Has(skin, "        if (added)\n            g_javelinLocksGiven = 0;") &&
              Has(skin, "    else if (!known)\n        Log(\"Javelin: its missile's start not found"),
          "j7 skin.cpp: the give's bookkeeping GivenAfter's, an array kept anew given at the next want; \"start not found\" only with none known");
    Check(Has(skin, "} else if (kind.spreadGun == kJavelinGun || kind.spreadGun == kM320AloneGun) {\n") &&
              Has(skin, "kind.spreadGun != kAt4Gun && kind.spreadGun != kJavelinGun && kind.spreadGun != kM320AloneGun &&"),
          "j7 skin.cpp: the launchers' sway scan for it, never a rifle's scan or bullets' start");
    Check(Has(skin, "        if ((give && word == javelin::Lock::kWrite) || (!give && javelin::LockPutBack(z)))"),
          "j7 skin.cpp: the lock's word written only where LockWord says (given), put back only where it was given");
    Check(Has(hands, "    in.handgrips = in.held && skin::HeldHandgrips();") &&
              Has(hands, "const bool steering = on && skin::LauncherSteer() && !g_holdOutOfReachBy[side] && steer && !skin::HeldHandgrips();"),
          "j7 hands.cpp: each hand on its own handgrip (the profile), no steer by the other handgrip");
    Check(Has(hands, "javelin || m320Alone ? g_ownLauncherSlot :") && Has(hands, "((javelin || m320Alone) && ownLauncherShot ? 1 : 0);") &&
              Has(hands, "launcherHands ? smawDrawn || stinger || at4 || javelin || m320Alone : g_onM320By[1]"),
          "j7 hands.cpp: recoil's slot by its name, its shot from its own count, its other grip's buzz as a front grip's");
    Check(Has(hands, "        const int slot = who ? OwnLauncherSlot(who == 1) : -1;") && Has(hands, "const bool read = slot >= 0 && ammo::LoadedInSlot(slot, loaded);") &&
              Has(hands, "if (javelinNotM320 ? javelin::IsJavelinName(name) : s != 2 && recoilguns::SameName(name, m320alone::kBlueprint))") &&
              Has(ammo, "    if (!firing || !camera::SafeRead(firing + kLoaded, &count, sizeof(count)) || count < 0 || count >= 10000)") &&
              Has(ammo, "        g_lifeSerial.fetch_add(1, std::memory_order_relaxed);"),
          "j7 hands.cpp and ammo.cpp: its slot by ammo's own names of the slots (pickups off or not; never slot 2 for the M320), its shot by the loaded "
          "count alone (a spare of -1 never refuses it), the life serial at each new soldier (the review)");
    Check(Has(ammo, "row == gunprofile::kStingerRow || row == gunprofile::kAt4Row || row == gunprofile::kJavelinRow ? pickrules::Drawn::kOwnPath"),
          "j7 ammo.cpp: the launchers' own count path (the game's count: it reloads itself, 3.0 s, as its data has it)");
    // (Main's skin::HeldBodyOn since the SCAR-H's merge: KindOn of the opt-in row with that body, the 870's and the SCAR-H's, and so the Javelin's and the
    // standalone M320's by their own words; asked once, in ProfileIdOfRow's last line.)
    Check(Has(hands, "    return body && body->spec && skin::HeldBodyOn(row->body) ? row->body : 0;") && !Has(hands, "HeldRowOn") &&
              Has(skin, "bool HeldBodyOn(uint32_t body) {\n    for (const HeldKind& kind : kHeldKinds)\n        if (kind.optIn && kind.bodyIndices == body)\n"
                        "            return KindOn(kind);\n    return true;\n}") &&
              Has(skin, "static_assert(OptInBodiesOwn(), "),
          "j7 hands.cpp: a slot's gun known by the Javelin's or the standalone M320's row only while its word is on (ProfileIdOfRow through "
          "skin::HeldBodyOn, as the 870's and the SCAR-H's)");
    Check(Has(hands, "return slot == 2 && row && row->kind == recoil::Kind::kM320;") &&
              Has(hands, "out[k].known = out[k].carried && ProfileIdOfRow(row) != 0 && !UnderbarrelSlot(k, row);"),
          "j7 hands.cpp: the M320 row's body (the standalone's) never makes Rock's underbarrel in slot 2 a known gun (bit for bit as before)");
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build";
    J1(dir);
    J2();
    J3();
    J4();
    J5();
    J6();
    J7();
    std::printf("javelintest: %d of %d passed, %d skipped\n", g_counted - g_failed, g_counted, g_skipped);
    return g_failed;
}
