// The FGM-148 Javelin (Operation Guillotine's plaza) as src/javelin.h has it, without the game: its rows against its own mesh as the game's files have it
// (build\mesh_22698_72_* the body, build\gamemesh\fgm148_sp_1p_mesh\mesh_72_0_* its two lenses: written by gamesounds --mesh; the checks that read
// them are skipped, and the command named, where they aren't made), its data's identities and the rules of its lock, and the places in the mod's
// sources that take it. Each check prints PASS or FAIL (or SKIP), then the totals; the exit code is the number failed.
//   j1  the mesh: one bone (every vertex on palette 0, its weights whole); the two lenses (their rings' middles and radii); the CLU's line from them
//       (kCluUp, kCluRight, kCluSights on it at the muzzle's z); the tube's line from its axis (kTubeUp, kTubeRight, kTubeSights its front opening's
//       middle); the held Javelin's row line the tube's (kUp, kRight, kSights: the review of 2026-12-09; the CLU's only while its picture is on,
//       j11), the two lines 14.27 degrees apart (past the lock's 5-degree cone); the tube's axis (rings across it within 1 mm of the line, 14.9
//       degrees above z, 14.27 above the CLU's line); its front opening and rear end cap (their rings' middles); the handgrips' middles (vertices
//       round each); the stand-in palms 2 cm behind them, on no part of it (2 to 6 cm from its surface); the grips mirrored across kGripsMiddleX,
//       not across x = 0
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
//       let go of, a look again, the new array given. The lock by the tube (TubeNow, TubeNext; 2026-12-09): withheld at once with no hand on it or
//       past the aim's limit (27 of 30; given back only within 25: the band), one put-back; given again after 250 ms of the tube's line; a 181 ms
//       gap in the look's writes and a 3-frame loss of the controller's tracking withhold nothing, 400 ms of either does; nothing known of the aim:
//       as it is; the seek's want ((on and in the hands) or held) the old one bit for bit while the tube withholds nothing, and a withhold no new
//       stretch; the words
//   j8  its launches and the trigger's presses (ShotsNext): a drop of the count 1 -> 0 in one life with no write of the mod's one launch, said with
//       the time since the last press; a load, a refill, the mod's write none; a press of Fire with a round in it said once while held; no launch
//       within 2 s of a press said once
//   j9  the lock watch's guarded reads (HeapPage, TypeNameOf, LockDataAt, HolderOf, WatchBytes) on a made-up image and heap: a type named only
//       through the image's code and data, never a write-combined, no-cache, guard, mapped or image page read as heap, never a vtable outside the
//       image or a getType outside its code; the decoder says nothing while unmeasured; the lock's events (LockNext): locking, locked, lost, a new
//       target lost then locking; Route 1 alone (RouteHolder: the player's holder from his Javelin's weapon object a step or two on, never three,
//       never on a write-combined page, never past kHolderBack or behind a nearer typed object)
//   j10 telling the player its lock (the review of 2026-12-09): the tones' waves and clips, ToneNext (tracking at once and each 141 ms on by its
//       due times at any frame rate, locked once a lock), the mod's tones off till M1 and M2 are measured, then made by gamesounds.exe's rows
//   j5  the profile (gunprofile.h, In::handgrips): each hand on its own handgrip (the left's grip the game's left palm, the right's front the game's
//       right palm), the rest as any launcher-pose gun; without handgrips bit for bit as before (the mirror across x = 0); its row, its slot 5; its
//       loose body (gunbodies.h, a launcher's own hull of up to 64 points) and with it the handgrips profile, free hands awake for it
//   j6  its holster by the launchers' rule (holster.h): the left shoulder, behind the neck while a slot-1 gun has that shoulder; a launcher by its kind
//   j7  the sources take it so: skin.cpp (the row opt-in on "javelinbyhand", the lenses drawn with it, its scan and its writer of the start, its frame's
//       want by the tube and put-back with its reasons, the tube's facts from xr_runtime.cpp's note of the aim's source, the launches' lines, the lock
//       watch only with its word, the words read where they stand alone ("javelinlockwatch" and "pickpress" too), the launchers' sway scan for it, no
//       rifle path; the start put back 36 frames after its
//       last write whatever the words, a never-written start never put back, the look's rules and the give's bookkeeping wired as j3 and j4 have them),
//       hands.cpp (the handgrips into the profile, no steer by the other grip, its slot by ammo's names, its shot from its loaded count, its front grip's
//       buzz), ammo.cpp (the launchers' own count path, the loaded count alone, the life serial), recoilguns.h (its row's body and shape), gunbodies.h
//       (no body yet: free hands asleep for it)
//   j11 its CLU's own picture (2026-12-11, weapon.txt "cluscope"): its power the game's own Javelin view's (DefaultATSights's FieldOfView 40 of the
//       unzoomed 55: 1.43; the 40 against the zoom level's dump, build\gamedata\DefaultATSights.txt, SKIP without it), by the rule that gives the
//       powers the mod draws the other scopes at (acog.h's, skin.cpp's rows and its scope default, m98brows.h's); the live rule (CluOn: with
//       javelinbyhand, no cluscope line or 1, the magnifying on); the lens's frame (CluFrame: the rows of SightsTurn(kCluUp, kCluRight), its z the CLU's line through both lenses, put on the aim by the
//       hands' turn, its origin the eyepiece's ring); the plain marks' map (clumarks.h: a clear middle, the cross's arms, their dark edges, the seek
//       box's corners at 5 degrees, nothing past its reach, symmetric, every level the mean of the one before, the lens shader's layout word for
//       word); the sources: skin.cpp (the word read where it stands alone, the row's line live through HeldUp, RowRight and RowSights, the lens on
//       the glass draw and the window in the body only in a hand with the picture on, its start and stop said), scopezoom.cpp (the marks made on
//       the CPU whenever they're waiting, never held back by a sight waiting for the game's sheet: clumarks::WantedNow), no kCluPicture left
//   j12 on for every player since 0.1.24 (the owner's try of 2026-12-11: held, aimed through its CLU's picture, locked, fired, hit): with no line the
//       Javelin held in the hands (javelin::kByHandByDefault), its lock with no zoom (LockOn) and its CLU's picture (CluOn) with it; skin.cpp's
//       start, its read and its let-go of a weapon.txt gone all take that default; "javelinbyhand 0" still the game's own
// Usage: javelintest [build folder]   (from the project folder or the worktree: it reads src\*.cpp there)

#include <algorithm>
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

#include "../src/acog.h"
#include "../src/at4shot.h"
#include "../src/bodyfit.h"
#include "../src/clumarks.h"
#include "../src/g3a3sights.h"
#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/holster.h"
#include "../src/javelin.h"
#include "../src/m98brows.h"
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

// ---- j1: its lines (javelin.h's numbers alone) and the mesh ----
void J1Lines() {
    char what[512];
    constexpr float kDeg = 180.0f / 3.14159265f;
    // The CLU's line from the lenses: its angles and the sights' point.
    const float d[3] = {javelin::kObjective[0] - javelin::kEyepiece[0], javelin::kObjective[1] - javelin::kEyepiece[1],
                        javelin::kObjective[2] - javelin::kEyepiece[2]};
    const float up = -std::atan2(d[1], d[2]) * kDeg, right = std::atan2(-d[0], d[2]) * kDeg;
    float onLine[3];
    javelin::SightLineAt(javelin::kMuzzle[2], onLine);
    std::snprintf(what, sizeof(what), "j1 the CLU's line from its lenses: %.3f degrees below z (kCluUp %.2f), %.3f right (kCluRight %.2f); kCluSights on it at "
                  "the muzzle's z, %.2f mm off", up, javelin::kCluUp, right, javelin::kCluRight, Dist(onLine, javelin::kCluSights) * 1000.0f);
    Check(std::fabs(up - javelin::kCluUp) < 0.01f && std::fabs(right - javelin::kCluRight) < 0.01f && Dist(onLine, javelin::kCluSights) < 0.0002f, what);
    // The tube's line from its axis: its angles, its sights' point its front opening's middle (the axis's point), and how far above the CLU's line.
    const float* a = javelin::kTubeAxis;
    const float tubeUp = -std::atan2(a[1], a[2]) * kDeg, tubeRight = std::atan2(-a[0], a[2]) * kDeg;
    std::snprintf(what, sizeof(what), "j1 the tube's line from its axis: %.3f degrees below z (kTubeUp %.2f), %.3f right (kTubeRight %.3f); kTubeSights its "
                  "front opening's middle (%.2f mm off, %.2f off the axis's point); %.2f degrees above the CLU's line (kTubeAboveSights %.2f)",
                  tubeUp, javelin::kTubeUp, tubeRight, javelin::kTubeRight, Dist(javelin::kTubeSights, javelin::kMuzzle) * 1000.0f,
                  Dist(javelin::kTubeSights, javelin::kTubeAxisPoint) * 1000.0f, javelin::kCluUp - javelin::kTubeUp, javelin::kTubeAboveSights);
    Check(std::fabs(tubeUp - javelin::kTubeUp) < 0.01f && std::fabs(tubeRight - javelin::kTubeRight) < 0.01f &&
              Dist(javelin::kTubeSights, javelin::kMuzzle) < 1e-4f && Dist(javelin::kTubeSights, javelin::kTubeAxisPoint) < 1e-4f &&
              std::fabs(javelin::kCluUp - javelin::kTubeUp - javelin::kTubeAboveSights) < 0.02f,
          what);
    // The choice (the review of 2026-12-09), live since 2026-12-11: the row's line the tube's, the CLU's only while its picture is on (j11: CluOn, skin.cpp's
    // HeldUp, RowRight, RowSights); the two far apart for the lock's cone.
    const bool tube = javelin::kUp == javelin::kTubeUp && javelin::kRight == javelin::kTubeRight &&
                      std::memcmp(javelin::kSights, javelin::kTubeSights, sizeof(javelin::kSights)) == 0;
    std::snprintf(what, sizeof(what), "j1 the held Javelin's row line (kUp %.2f, kRight %.3f) the tube's, the CLU's only while its picture is on (j11); the two "
                  "lines %.2f degrees apart, past the lock's 5-degree cone (with no picture a VR player points the tube he sees)", javelin::kUp,
                  javelin::kRight, javelin::kTubeAboveSights);
    Check(tube && javelin::kTubeAboveSights > 5.0f, what);
}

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
    // (The CLU's line, the tube's and the aim line's choice: J1Lines, the mesh not needed.)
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
                  "it with their middles within 3 mm of it (the worst %.1f mm)", tubeUp, tubeUp + javelin::kCluUp, javelin::kTubeAboveSights, onAxis, rings,
                  worst * 1000.0);
    Check(rings >= 5 && onAxis == rings && std::fabs(tubeUp + javelin::kCluUp - javelin::kTubeAboveSights) < 0.02f, what);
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

// ---- j4: the lock by the tube (TubeNow, TubeNext, as JavelinFrame steps them: its want javelin::Next's with on && byTube) ----
// One frame of JavelinFrame's tube and want: in the hands with its lock the mod's, this frame's facts; the Step Next gives.
struct TubeRun {
    javelin::Tube t;
    javelin::When w;
    int putBacks = 0, wants = 0;
    javelin::Step Frame(javelin::TubeIn in, unsigned long long ms) {
        in.wasPast = t.off == javelin::TubeOff::kPastLimit;
        const bool byTube = javelin::TubeNext(t, javelin::TubeNow(in), ms);
        const javelin::Step s = javelin::Next(w, byTube, true, ms);
        putBacks += s == javelin::Step::kPutBack;
        wants += s == javelin::Step::kWant;
        return s;
    }
};
javelin::TubeIn Aim(float rightDeg = 0.0f, float upDeg = 0.0f) {
    javelin::TubeIn in;
    in.known = true;
    in.rightDeg = rightDeg, in.upDeg = upDeg, in.limitDeg = 30.0f;
    return in;
}
void J4Tube() {
    using javelin::Step;
    using javelin::TubeOff;
    char what[512];
    {
        // No hand on it (it lies on the ground, or it's put away): withheld at once, one put-back, nothing more while it lasts; given again 250 ms after.
        TubeRun r;
        bool ok = r.Frame(Aim(), 1000) == Step::kWant;
        javelin::TubeIn lying = Aim();
        lying.held = false;
        ok = ok && r.Frame(lying, 1014) == Step::kPutBack && r.t.off == TubeOff::kNotHeld;
        for (unsigned long long t = 1028; t < 3000; t += 14)
            ok = ok && r.Frame(lying, t) == Step::kNothing;
        unsigned long long back = 0;
        for (unsigned long long t = 3000; t < 3600 && !back; t += 14)
            if (r.Frame(Aim(), t) == Step::kWant)
                back = t;
        std::snprintf(what, sizeof(what), "j4 no hand holds it: the lock withheld at once (one put-back, %d), given again %llu ms after the tube's line is back "
                      "(250)", r.putBacks, back ? back - 3000 : 0);
        Check(ok && r.putBacks == 1 && back >= 3250 && back < 3264 && r.t.givenAt == back && r.t.withheldAt == 1014, what);
    }
    {
        // Past the aim's limit: withheld past 27 of 30 (either axis), given back only within 25 (the band), so 26 keeps it withheld.
        TubeRun r;
        bool ok = r.Frame(Aim(26.9f, 0.0f), 1000) == Step::kWant && r.Frame(Aim(0.0f, -26.9f), 1014) == Step::kWant;
        ok = ok && r.Frame(Aim(27.2f, 0.0f), 1028) == Step::kPutBack && r.t.off == TubeOff::kPastLimit;
        for (unsigned long long t = 1042; t < 2000; t += 14)
            ok = ok && r.Frame(Aim(26.0f, 0.0f), t) == Step::kNothing && r.t.off == TubeOff::kPastLimit;
        for (unsigned long long t = 2000; t < 2240; t += 14)
            ok = ok && r.Frame(Aim(24.5f, 0.0f), t) == Step::kNothing;
        unsigned long long back = 0;
        for (unsigned long long t = 2240; t < 2400 && !back; t += 14)
            if (r.Frame(Aim(24.5f, 0.0f), t) == Step::kWant)
                back = t;
        // Up past it too (the pitch), and the band again from there.
        ok = ok && r.Frame(Aim(0.0f, 28.0f), 3000) == Step::kPutBack && r.Frame(Aim(0.0f, 25.5f), 3014) == Step::kNothing;
        Check(ok && back >= 2250 && back < 2264 && r.putBacks == 2,
              "j4 past the aim's limit (30): withheld past 27, either axis; given back only within 25 (26 keeps it withheld: no flicker at the edge), 250 "
              "ms on");
    }
    {
        // The slow reasons: a 181 ms gap in the look's writes (the owner's tank fight) and three frames of the controller's tracking lost withhold
        // nothing; 400 ms of either (the two as one stretch) does.
        TubeRun r;
        bool ok = r.Frame(Aim(), 1000) == Step::kWant;
        javelin::TubeIn gap = Aim(), head = Aim();
        gap.written = false;
        head.handAim = false;
        for (unsigned long long t = 1014; t <= 1195; t += 14)
            ok = ok && r.Frame(gap, t) == Step::kWant;
        ok = ok && r.Frame(Aim(), 1209) == Step::kWant;
        for (unsigned long long t = 1223; t < 1265; t += 14)
            ok = ok && r.Frame(head, t) == Step::kWant;
        ok = ok && r.Frame(Aim(), 1265) == Step::kWant && r.putBacks == 0;
        // 200 ms of the head's aim then 200 of no write: one stretch of 400 ms.
        unsigned long long withheld = 0;
        for (unsigned long long t = 2000; t < 2200; t += 10)
            ok = ok && r.Frame(head, t) == Step::kWant;
        for (unsigned long long t = 2200; t < 2600 && !withheld; t += 10)
            if (r.Frame(gap, t) == Step::kPutBack)
                withheld = t;
        std::snprintf(what, sizeof(what), "j4 a 181 ms gap in the look's writes and 3 frames of the head's aim withhold nothing; 400 ms of the two as one "
                      "stretch does (withheld after %llu ms)", withheld ? withheld - 2000 : 0);
        Check(ok && withheld == 2400 && r.t.off == TubeOff::kNotWritten, what);
    }
    {
        // Nothing known of the aim (no note within 200 ms: head tracking off): the lock as it is. Withheld already, the reason as it is now (the words).
        TubeRun r;
        javelin::TubeIn unknown;  // (known false)
        unknown.held = false;
        bool ok = r.Frame(unknown, 1000) == Step::kWant && javelin::TubeNow(unknown) == TubeOff::kNone;
        javelin::TubeIn lying = Aim();
        lying.held = false;
        ok = ok && r.Frame(lying, 1014) == Step::kPutBack;
        javelin::TubeIn head = Aim();
        head.handAim = false;
        ok = ok && r.Frame(head, 1028) == Step::kNothing && r.t.off == TubeOff::kHeadAim;
        Check(ok, "j4 nothing known of the aim: the lock as it is; withheld already, its reason as it is now (no hand, then the head's aim)");
    }
    {
        // The seek's want: JavelinFrame's (on && inHands) || held is the old (step == kWant) || held bit for bit while the tube withholds nothing; a
        // tube's withhold ends no stretch (the old want would start a new one, a whole-memory look again).
        bool same = true;
        unsigned seed = 12345;
        javelin::When w;
        javelin::Seek oldSeek, newSeek;
        for (unsigned long long t = 1000; t < 200000; t += 14) {
            seed = seed * 1103515245u + 12345u;
            const bool on = (seed >> 16) % 7 != 0, inHands = (seed >> 20) % 5 != 0, held = inHands && (seed >> 24) % 3 == 0;
            const Step s = javelin::Next(w, on, inHands, t);
            const unsigned life = 1 + static_cast<unsigned>(t / 60000);
            const javelin::SeekStep a = javelin::SeekNext(oldSeek, s == Step::kWant || held, life, t, (seed >> 8) % 2 == 0, (seed >> 9) % 2 == 0, false);
            const javelin::SeekStep b = javelin::SeekNext(newSeek, (on && inHands) || held, life, t, (seed >> 8) % 2 == 0, (seed >> 9) % 2 == 0, false);
            same = same && a.forget == b.forget && a.look == b.look;
        }
        javelin::Seek withhold;
        bool kept = javelin::SeekNext(withhold, true, 1, 1000, false, false, false).look;
        for (unsigned long long t = 1014; t < 40000; t += 14)  // (withheld by the tube from 2 s to 30 s: the want stays, nothing afresh)
            kept = kept && !javelin::SeekNext(withhold, true, 1, t, true, true, false).forget;
        Check(same && kept, "j4 the seek's want with the tube's rule: the old one bit for bit over 14000 frames of every want and hold while the tube "
                            "withholds nothing; a withhold of 28 s starts no new stretch");
    }
    {
        char line[256];
        javelin::TubeLine(TubeOff::kPastLimit, -34.2f, 5.0f, 30.0f, line, sizeof(line));
        char up[256];
        javelin::TubeLine(TubeOff::kPastLimit, 3.0f, -29.0f, 30.0f, up, sizeof(up));
        char lying[256];
        javelin::TubeLine(TubeOff::kNotHeld, 0.0f, 0.0f, 30.0f, lying, sizeof(lying));
        std::snprintf(what, sizeof(what), "j4 the withholds' words: \"%s\"; \"%s\"; \"%s\"", line, up, lying);
        Check(std::strcmp(line, "the tube 34 degrees left of where the head looks, past the aim's limit (27 of 30): the game would aim at the limit's edge") == 0 &&
                  std::strstr(up, "the tube 29 degrees below where the head looks") == up && std::strcmp(lying, javelin::TubeWords(TubeOff::kNotHeld)) == 0 &&
                  std::strcmp(javelin::TubeWords(TubeOff::kNone), "nothing") == 0,
              what);
    }
}

// ---- j8: its launches and the trigger's presses (ShotsNext) ----
void J8() {
    using javelin::ShotsNext;
    char what[512];
    {
        // A press with a round in it, the launch 1.3 s on (the count 1 -> 0), the reload's 0 -> 1 3 s after: one press, one launch, nothing else.
        javelin::Shots s;
        int pressed = 0, launched = 0, noLaunch = 0;
        unsigned long long since = 0;
        for (unsigned long long t = 1000; t < 8000; t += 14) {
            const bool fire = t >= 2000 && t < 2300;
            const int loaded = t < 3300 ? 1 : t < 6300 ? 0 : 1;
            const javelin::ShotsOut o = ShotsNext(s, true, loaded, 1, 7, true, fire, t);
            pressed += o.pressed, launched += o.launched, noLaunch += o.noLaunch;
            if (o.launched)
                since = o.sincePress;
        }
        std::snprintf(what, sizeof(what), "j8 a press of Fire held 0.3 s with a round in it, its launch 1.3 s on, the reload: %d press, %d launch %llu ms after it, "
                      "%d without", pressed, launched, since, noLaunch);
        Check(pressed == 1 && launched == 1 && since >= 1290 && since <= 1310 && noLaunch == 0, what);
    }
    {
        // A load (a new life: 1 -> 0 with the serial moved), the mod's own write (its writes counted), a refill: no launch.
        javelin::Shots s;
        bool none = !ShotsNext(s, true, 1, 1, 7, true, false, 1000).launched;
        none = none && !ShotsNext(s, true, 0, 2, 7, true, false, 1014).launched;  // (a new life)
        none = none && !ShotsNext(s, true, 1, 2, 7, true, false, 1028).launched;  // (refilled)
        none = none && !ShotsNext(s, true, 0, 2, 8, true, false, 1042).launched;  // (the mod's write)
        none = none && !ShotsNext(s, false, 0, 2, 8, true, false, 1056).launched;  // (not read)
        none = none && !ShotsNext(s, true, 1, 2, 8, true, false, 1070).launched && !ShotsNext(s, false, 0, 2, 8, true, false, 1084).launched &&
               !ShotsNext(s, true, 0, 2, 8, true, false, 1098).launched;  // (a frame unread between: not a drop seen)
        const bool one = ShotsNext(s, true, 1, 2, 8, true, false, 1112).launched == false && ShotsNext(s, true, 0, 2, 8, true, false, 1126).launched;
        Check(none && one, "j8 a load, a refill, the mod's own write, a count unread: no launch; the next drop 1 -> 0 in one life one launch");
    }
    {
        // Presses: none with no round, none with the Fire unread, one per press however long held; no launch within 2 s said once.
        javelin::Shots s;
        int pressed = 0, noLaunch = 0;
        unsigned long long noLaunchAt = 0;
        for (unsigned long long t = 1000; t < 9000; t += 14) {
            const bool fire = (t >= 1100 && t < 1200) || (t >= 1500 && t < 1600) || (t >= 2000 && t < 2500);
            const int loaded = t < 1400 ? 0 : 1;
            const bool fireRead = !(t >= 1500 && t < 1600);
            const javelin::ShotsOut o = ShotsNext(s, true, loaded, 1, 7, fireRead, fire, t);
            pressed += o.pressed;
            noLaunch += o.noLaunch;
            if (o.noLaunch)
                noLaunchAt = t;
        }
        std::snprintf(what, sizeof(what), "j8 presses: none with no round in it, none with Fire unread, one for a press held 0.5 s; no launch within 2 s of it "
                      "said once (%d said, %llu ms after it)", noLaunch, noLaunchAt ? noLaunchAt - 2002 : 0);
        Check(pressed == 1 && noLaunch == 1 && noLaunchAt >= 4002 && noLaunchAt < 4016, what);
    }
}

// ---- j9: the lock watch's guarded reads (a made-up image and heap) ----
struct FakeMemory {
    struct Region {
        uint32_t begin, end;
        unsigned long state, type, protect;
        std::vector<uint8_t> bytes;
    };
    std::vector<Region> regions;
    javelin::Image image;
    mutable int heapReads = 0, imageReads = 0;
    Region* At(uint32_t at) {
        for (Region& r : regions)
            if (at >= r.begin && at < r.end)
                return &r;
        return nullptr;
    }
    const Region* At(uint32_t at) const {
        for (const Region& r : regions)
            if (at >= r.begin && at < r.end)
                return &r;
        return nullptr;
    }
    void Add(uint32_t begin, uint32_t size, unsigned long state, unsigned long type, unsigned long protect) {
        regions.push_back({begin, begin + size, state, type, protect, std::vector<uint8_t>(size)});
    }
    void Put(uint32_t at, const void* from, size_t n) {
        Region* r = At(at);
        if (r && at + n <= r->end)
            std::memcpy(r->bytes.data() + (at - r->begin), from, n);
    }
    void Word(uint32_t at, uint32_t v) { Put(at, &v, 4); }
    bool Copy(uint32_t at, void* out, size_t n) const {
        for (size_t i = 0; i < n; ++i) {
            const Region* r = At(at + static_cast<uint32_t>(i));
            if (!r)
                return false;
            static_cast<uint8_t*>(out)[i] = r->bytes[at + i - r->begin];
        }
        return true;
    }
    // The reader as skin.cpp's JavelinReader: heap only where every page passes HeapPage, the image only inside it.
    bool Heap(uint32_t at, void* out, size_t n) const {
        for (uint32_t page = at >> 12; n && page <= (at + static_cast<uint32_t>(n) - 1) >> 12; ++page) {
            const Region* r = At(page << 12 > at ? page << 12 : at);
            if (!r || !javelin::HeapPage(r->state, r->type, r->protect))
                return false;
        }
        ++heapReads;
        return n && Copy(at, out, n);
    }
    bool Image(uint32_t at, void* out, size_t n) const {
        if (!image.Holds(at, static_cast<uint32_t>(n)))
            return false;
        ++imageReads;
        return Copy(at, out, n);
    }
};
// bf3.exe's made-up image: 0x400000 to 0x2000000, its code 0x401000 to 0x1000000; a heap of 64 KB private read-write pages at 0x10000000, one
// write-combined at 0x20000000, one mapped at 0x30000000. Classes by name: each a vtable in the image's data, its getType "mov eax, ClassInfo; ret" in its
// code, the ClassInfo's data and the name's text in the image.
struct FakeGame : FakeMemory {
    uint32_t nextCode = 0x500000, nextData = 0x1500000;
    FakeGame() {
        image.begin = 0x400000, image.end = 0x2000000;
        image.code[0][0] = 0x401000, image.code[0][1] = 0x1000000;
        image.codeCount = 1;
        Add(0x400000, 0x1C00000, 0x1000, 0x1000000, 0x02);   // (the image: MEM_IMAGE, read-only)
        Add(0x10000000, 0x10000, 0x1000, 0x20000, 0x04);     // private, read-write
        Add(0x20000000, 0x1000, 0x1000, 0x20000, 0x404);     // ... write-combined
        Add(0x21000000, 0x1000, 0x1000, 0x20000, 0x204);     // ... no-cache
        Add(0x22000000, 0x1000, 0x1000, 0x20000, 0x104);     // ... a guard page
        Add(0x30000000, 0x1000, 0x1000, 0x40000, 0x04);      // mapped
    }
    // A class: its vtable's address.
    uint32_t Class(const char* name, bool getTypeInCode = true) {
        const uint32_t vtable = nextData, info = nextData + 0x40, data = nextData + 0x80, text = nextData + 0xC0;
        nextData += 0x100;
        const uint32_t getType = getTypeInCode ? nextCode : nextData + 0x20;
        nextCode += 0x10;
        const uint8_t code[6] = {0xB8, static_cast<uint8_t>(info), static_cast<uint8_t>(info >> 8), static_cast<uint8_t>(info >> 16),
                                 static_cast<uint8_t>(info >> 24), 0xC3};
        Word(vtable, getType);
        Put(getType, code, sizeof(code));
        Word(info, data);
        Word(data, text);
        Put(text, name, std::strlen(name) + 1);
        return vtable;
    }
};
void J9() {
    char what[512];
    // The page rule.
    Check(javelin::HeapPage(0x1000, 0x20000, 0x04) && !javelin::HeapPage(0x1000, 0x20000, 0x404) && !javelin::HeapPage(0x1000, 0x20000, 0x204) &&
              !javelin::HeapPage(0x1000, 0x20000, 0x104) && !javelin::HeapPage(0x1000, 0x40000, 0x04) && !javelin::HeapPage(0x1000, 0x1000000, 0x04) &&
              !javelin::HeapPage(0x2000, 0x20000, 0x04) && !javelin::HeapPage(0x1000, 0x20000, 0x02),
          "j9 a heap page read only committed, private and exactly read-write: never write-combined, no-cache, a guard page, mapped, the image, "
          "reserved or read-only (the AMD rule: never what the game mapped for the graphics card)");
    FakeGame g;
    const uint32_t lockData = g.Class("LockingControllerData"), holder = g.Class("ClientWeaponLockController"), badName = g.Class("Locking Data"),
                   noCode = g.Class("LockingControllerData", false);
    // D in the heap: its vtable, 0x10 bytes of header, the ZoomLevelLock pointer, its seven floats.
    const uint32_t d = 0x10000100;
    g.Word(d, lockData);
    const float floats[7] = {2.5f, 4.0f, 1.0f, 0.06f, 10.0f, 500.0f, 5.0f};
    g.Word(d + 0x10, 0x10000800);
    g.Put(d + 0x14, floats, sizeof(floats));
    char name[64] = "";
    const bool named = javelin::TypeNameOf(g, g.image, d, name, sizeof(name)) && std::strcmp(name, "LockingControllerData") == 0;
    // The same object on a write-combined page, a no-cache one, a mapped one: never read.
    g.Word(0x20000100, lockData);
    g.Word(0x21000100, lockData);
    g.Word(0x30000100, lockData);
    const int heapBefore = g.heapReads;
    const bool refused = !javelin::TypeNameOf(g, g.image, 0x20000100, name, sizeof(name)) && !javelin::TypeNameOf(g, g.image, 0x21000100, name, sizeof(name)) &&
                         !javelin::TypeNameOf(g, g.image, 0x30000100, name, sizeof(name));
    const int refusedReads = g.heapReads - heapBefore;  // (none: each refused before its read)
    // A vtable outside the image (on the heap), a getType outside the code, a name not a type's: none named.
    g.Word(0x10000200, 0x10000300);
    g.Word(0x10000300, 0x500000);
    g.Word(0x10000400, noCode);
    g.Word(0x10000500, badName);
    const bool outside = !javelin::TypeNameOf(g, g.image, 0x10000200, name, sizeof(name)) && !javelin::TypeNameOf(g, g.image, 0x10000400, name, sizeof(name)) &&
                         !javelin::TypeNameOf(g, g.image, 0x10000500, name, sizeof(name));
    // A name too long for out: refused, never cut.
    char small[8];
    const bool tooLong = !javelin::TypeNameOf(g, g.image, d, small, sizeof(small));
    std::snprintf(what, sizeof(what), "j9 TypeNameOf: \"%s\" named through the image's code and data; refused on a write-combined, no-cache or mapped page "
                  "(heap reads made: %d), with a vtable outside the image, a getType outside its code, a name not a type's, a name longer than room for it",
                  named ? "LockingControllerData" : "-", refusedReads);
    Check(named && refused && refusedReads == 0 && outside && tooLong, what);
    // LockDataAt from the word before the floats (FindJavelin's keptPlace - 4: D + 0x10): D, 0x10 back; from 0x24 back none (kDataBack 0x20).
    const uint32_t at = javelin::LockDataAt(g, g.image, d + 0x10);
    g.Word(0x10001000, lockData);
    const uint32_t far = javelin::LockDataAt(g, g.image, 0x10001024);
    // A holder of D: an object 0x48 bytes before the word equal to D; one 0x104 bytes before none (kHolderBack 0x100).
    const uint32_t h = 0x10002000;
    g.Word(h, holder);
    g.Word(h + 0x48, d);
    char type[48] = "";
    const uint32_t found = javelin::HolderOf(g, g.image, h + 0x48, type, sizeof(type));
    g.Word(0x10003000, holder);
    char none[48] = "";
    const uint32_t tooFar = javelin::HolderOf(g, g.image, 0x10003104, none, sizeof(none));
    std::snprintf(what, sizeof(what), "j9 LockDataAt: D %s from its floats' pointer (0x10 back), none 0x24 back; HolderOf: a %s 0x48 before D's word, none "
                  "0x104 before", at == d ? "found" : "not found", found == h ? type : "-");
    Check(at == d && !far && found == h && std::strcmp(type, "ClientWeaponLockController") == 0 && !tooFar, what);
    Check(javelin::WatchBytes(h, h + 0x48) == 0x100 && javelin::WatchBytes(h, h + 0x150) == 0x190 && javelin::WatchBytes(h, h + 0x1F0) == 0x200 &&
              javelin::WatchBytes(h, h - 4) == 0x100,
          "j9 the watch's window: to D's word and 0x40 past it, at least 0x100, at most 0x200");
    // The decoder while unmeasured, and the lock's events.
    uint8_t window[0x200];
    std::memset(window, 0x3F, sizeof(window));
    const javelin::LockSeen unmeasured = javelin::Decode(window, sizeof(window));
    using javelin::LockEvent;
    using javelin::LockState;
    javelin::LockTrack t;
    javelin::LockSeen locking, locked, other, nothing;
    locking.state = LockState::kLocking, locking.target = 0x10004000, locking.progress = 0.4f;
    locked = locking;
    locked.state = LockState::kLocked, locked.progress = 1.0f;
    other = locking;
    other.target = 0x10005000;
    bool events = javelin::LockNext(t, nothing, 1000) == LockEvent::kNothing && javelin::LockNext(t, locking, 1014) == LockEvent::kLocking &&
                  javelin::LockNext(t, locking, 1028) == LockEvent::kNothing && javelin::LockNext(t, locked, 3500) == LockEvent::kLocked &&
                  javelin::LockNext(t, locked, 3514) == LockEvent::kNothing && javelin::LockNext(t, nothing, 4000) == LockEvent::kLost &&
                  t.target == 0x10004000 && t.since == 1014 && javelin::LockNext(t, nothing, 4014) == LockEvent::kNothing;
    events = events && javelin::LockNext(t, locking, 5000) == LockEvent::kLocking && javelin::LockNext(t, other, 5014) == LockEvent::kLost &&
             javelin::LockNext(t, other, 5028) == LockEvent::kLocking && t.target == 0x10005000;
    Check(!javelin::kLockFieldsMeasured && unmeasured.state == LockState::kNone && events,
          "j9 its lock's fields unmeasured: the decoder says nothing of any window; the events: locking, locked, lost (its target and start kept for the "
          "line), a new target lost then locking");
    // Route 1 alone (RouteHolder, once measured without the word: the review of 2026-12-09): the player's holder found from his Javelin's weapon object
    // where the walk's rule calls it "the player's" (a word of the weapon's first 0x400 bytes, or of the first 0x100 of an object one points to), never
    // a step deeper, never another's holder, never one whose D word has a typed object nearer it (HolderOf's), never a write-combined page read.
    const uint32_t weapon1 = 0x10006000, holder1 = 0x10007000;  // depth 1: the weapon's word at +0x3FC (its last) points to the holder
    g.Word(weapon1, holder), g.Word(weapon1 + 0x3FC, holder1);
    g.Word(holder1, holder), g.Word(holder1 + 0x48, d);
    const uint32_t weapon2 = 0x10008000, inner2 = 0x10009000, holder2 = 0x1000A000;  // depth 2: weapon -> an object -> the holder, D 0x100 into it
    g.Word(weapon2 + 0x20, inner2), g.Word(inner2 + 0xFC, holder2);
    g.Word(holder2, holder), g.Word(holder2 + 0x100, d);
    const uint32_t weapon3 = 0x1000B000, a3 = 0x1000B800, b3 = 0x1000C000, holder3 = 0x1000C800;  // depth 3: too deep (the walk calls it another's)
    g.Word(weapon3 + 0x10, a3), g.Word(a3 + 0x10, b3), g.Word(b3 + 0x10, holder3);
    g.Word(holder3, holder), g.Word(holder3 + 0x40, d);
    const uint32_t weapon4 = 0x1000D000;  // a word to a write-combined page holding a holder and D: never read
    g.Word(weapon4 + 0x40, 0x20000200);
    g.Word(0x20000200, holder), g.Word(0x20000210, d);
    const uint32_t weapon5 = 0x1000E000, holder5 = 0x1000E800;  // a typed object nearer D's word than the one pointed to: HolderOf's, not it
    g.Word(weapon5 + 0x40, holder5);
    g.Word(holder5, holder), g.Word(holder5 + 0x20, lockData), g.Word(holder5 + 0x48, d);
    const uint32_t weapon6 = 0x1000F000, holder6 = 0x1000F800;  // D's word 0x104 into the object: past kHolderBack
    g.Word(weapon6 + 0x40, holder6);
    g.Word(holder6, holder), g.Word(holder6 + 0x104, d);
    uint32_t w1 = 0, w2 = 0, w3 = 1, w4 = 1, w5 = 1, w6 = 1, wNone = 1, wZero = 1;
    char t1[48] = "", t2[48] = "", t3[48] = "", tN[48] = "";
    const uint32_t r1 = javelin::RouteHolder(g, g.image, weapon1, d, w1, t1, sizeof(t1)), r2 = javelin::RouteHolder(g, g.image, weapon2, d, w2, t2, sizeof(t2)),
                   r3 = javelin::RouteHolder(g, g.image, weapon3, d, w3, t3, sizeof(t3)), r4 = javelin::RouteHolder(g, g.image, weapon4, d, w4, tN, sizeof(tN)),
                   r5 = javelin::RouteHolder(g, g.image, weapon5, d, w5, tN, sizeof(tN)), r6 = javelin::RouteHolder(g, g.image, weapon6, d, w6, tN, sizeof(tN)),
                   rNone = javelin::RouteHolder(g, g.image, 0, d, wNone, tN, sizeof(tN)), rZero = javelin::RouteHolder(g, g.image, weapon1, 0, wZero, tN, sizeof(tN)),
                   rOff = javelin::RouteHolder(g, g.image, 0x20000000, d, wZero, tN, sizeof(tN));
    std::snprintf(what, sizeof(what), "j9 RouteHolder (Route 1 alone, once measured: no walk of memory): a %s from the weapon's word at +0x3FC (D at +0x48), "
                  "a %s a step on (D at +0x100, its kHolderBack); none two steps on, none on a write-combined page, none with a typed object nearer "
                  "D's word, none 0x104 in, none with no weapon, no D or a weapon on a page it may not read",
                  r1 == holder1 ? t1 : "-", r2 == holder2 ? t2 : "-");
    Check(r1 == holder1 && w1 == holder1 + 0x48 && std::strcmp(t1, "ClientWeaponLockController") == 0 && r2 == holder2 && w2 == holder2 + 0x100 &&
              std::strcmp(t2, "ClientWeaponLockController") == 0 && !r3 && !w3 && !t3[0] && !r4 && !w4 && !r5 && !w5 && !r6 && !w6 && !rNone && !wNone &&
              !rZero && !wZero && !rOff,
          what);
}

// ---- j10: telling the player its lock: the tones (javelin.md 8.5; the review of 2026-12-09) ----
// Frames every frameMs from 0 to ms with the state locking: how many tracking plays, and the gaps between them (most and least).
int TrackingPlays(double frameMs, double ms, unsigned long long* most = nullptr, unsigned long long* least = nullptr) {
    javelin::Tones t;
    int plays = 0;
    unsigned long long last = 0, hi = 0, lo = ~0ull;
    for (double at = 0.0; at < ms; at += frameMs) {
        const auto now = static_cast<unsigned long long>(at) + 100000ull;
        if (javelin::ToneNext(t, javelin::LockState::kLocking, now) == javelin::Tone::kTracking) {
            if (plays)
                hi = std::max(hi, now - last), lo = std::min(lo, now - last);
            last = now;
            ++plays;
        }
    }
    if (most)
        *most = hi;
    if (least)
        *least = lo;
    return plays;
}
void J10() {
    using javelin::LockState;
    using javelin::Tone;
    char what[512];
    // The measured waves: the tracking wave's length the repeat's period.
    Check(javelin::kToneTrackingMs == 141 && javelin::kTrackingSamples == 6734 && javelin::kLockedSamples == 1622 && javelin::kToneRate == 48000 &&
              std::strcmp(javelin::kToneTrackingClip, "tracking_fgm148") == 0 && std::strcmp(javelin::kToneLockedClip, "locked_fgm148") == 0 &&
              std::strcmp(javelin::kToneTrackingWave, "sound/weapons/shared_content/targeting/missile_tracking_handheld_wave") == 0 &&
              std::strcmp(javelin::kToneLockedWave, "sound/weapons/shared_content/targeting/missile_locked_handheld_wave") == 0,
          "j10 its tones: the game's own two waves (their chunks' headers: 6734 and 1622 samples at 48000 Hz), the tracking one again each 141 ms, its "
          "length; the clips <part>_<shape> as gamesounds.exe names them (tracking_fgm148, locked_fgm148)");
    // ToneNext: tracking at once as locking begins, then each due time on from the last (not from the frame), a gap afresh; locked once at the lock,
    // again only after a loss or a new locking; nothing with no lock.
    javelin::Tones t;
    const bool sequence = javelin::ToneNext(t, LockState::kNone, 1000) == Tone::kNone && javelin::ToneNext(t, LockState::kLocking, 1000) == Tone::kTracking &&
                          javelin::ToneNext(t, LockState::kLocking, 1014) == Tone::kNone && javelin::ToneNext(t, LockState::kLocking, 1140) == Tone::kNone &&
                          javelin::ToneNext(t, LockState::kLocking, 1141) == Tone::kTracking && t.due == 1282 &&
                          javelin::ToneNext(t, LockState::kLocking, 1290) == Tone::kTracking && t.due == 1423 &&
                          javelin::ToneNext(t, LockState::kLocking, 2000) == Tone::kTracking && t.due == 2141 &&
                          javelin::ToneNext(t, LockState::kLocked, 2050) == Tone::kLocked && t.due == 0 &&
                          javelin::ToneNext(t, LockState::kLocked, 2064) == Tone::kNone && javelin::ToneNext(t, LockState::kLocked, 6000) == Tone::kNone &&
                          javelin::ToneNext(t, LockState::kNone, 6100) == Tone::kNone && javelin::ToneNext(t, LockState::kLocked, 6200) == Tone::kLocked &&
                          javelin::ToneNext(t, LockState::kLocking, 6300) == Tone::kTracking && javelin::ToneNext(t, LockState::kLocked, 6400) == Tone::kLocked &&
                          javelin::ToneNext(t, LockState::kNone, 6500) == Tone::kNone && t.due == 0 && !t.lockedPlayed;
    // A whole lock's tracking (its LockTime 2.5 s; 3 s here) at 72, 60, 90 and 120 frames a second: the same count (one each 141 ms from the first),
    // never two closer than a frame short of 141 ms, never further than a frame past it.
    unsigned long long most72 = 0, least72 = 0;
    const int p72 = TrackingPlays(1000.0 / 72, 3000.0, &most72, &least72), p60 = TrackingPlays(1000.0 / 60, 3000.0), p90 = TrackingPlays(1000.0 / 90, 3000.0),
              p120 = TrackingPlays(1000.0 / 120, 3000.0);
    std::snprintf(what, sizeof(what), "j10 ToneNext: tracking at once as locking begins and each 141 ms on (the due times, not the frames: %d, %d, %d, %d plays "
                  "in 3 s at 72, 60, 90, 120 fps; at 72 the gaps %llu-%llu ms), a long gap afresh; locked once at the lock, again only after a loss or a "
                  "new locking; nothing without a lock",
                  p72, p60, p90, p120, least72, most72);
    Check(sequence && p72 == 22 && p60 == 22 && p90 == 22 && p120 == 22 && most72 <= 141 + 14 && least72 >= 141 - 14, what);
    // The mod's tones only with the lock decoded (M1) and the game measured silent with no zoom (M2): off today; once on, gamesounds.exe makes both clips
    // (two rows of its g_cuts, the waves whole), or they'd never be there to play.
    const std::string gamesounds = ReadText("tools\\gamesounds.cpp");
    const bool rows = gamesounds.find("{\"tracking\", \"fgm148\",") != std::string::npos && gamesounds.find("{\"locked\", \"fgm148\",") != std::string::npos;
    Check(javelin::kModTones == (javelin::kLockFieldsMeasured && javelin::kGameTones.measured && !javelin::kGameTones.gamePlays) && !javelin::kModTones &&
              !javelin::kGameTones.measured,
          "j10 the mod's tones off till M1 (the lock's fields) and M2 (the game silent with no zoom) are measured");
    Check(!javelin::kModTones || rows, "j10 the mod's tones on only with gamesounds.exe's two rows that make their clips (tracking_fgm148, locked_fgm148)");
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
    // Its loose body (gunbodyfit's launcher row, 2026-12-09: its own hull of up to 64 points, bodyfit::kMostHullLauncher; a gun's 22 left its mesh 4 to
    // 6 cm past them): with it free hands know the Javelin (with "javelinbyhand 1": hands.cpp's ProfileIdOfRow asks skin::HeldBodyOn too), its profile
    // the handgrips one, its box the hull's, either grip alone a full hold (Profile::handgrips, grasp.h Frame::handgrips).
    const gunbodies::Body* body = gunbodies::For(javelin::kShape);
    gunprofile::In with = JavelinIn(true);
    if (body) {
        with.body = body->spec;
        std::memcpy(with.bodyMin, body->hullMin, sizeof(with.bodyMin)), std::memcpy(with.bodyMax, body->hullMax, sizeof(with.bodyMax));
        with.bodySound = body->sound;
    }
    const gunprofile::Profile b = gunprofile::Make(with);
    const loose::Spec* spec = body ? body->spec : nullptr;
    bool awake = spec && spec->keep && spec->hull && spec->hullPoints > bodyfit::kMostHull && spec->hullPoints <= bodyfit::kMostHullLauncher &&
                 spec->trueRest && spec->capacity == 1 && b.pose == gunprofile::Pose::kLauncher && b.handgrips &&
                 b.body == spec && b.sound == gunprofile::Sound::kHeavy && std::strcmp(b.front, "other handgrip") == 0;
    for (int k = 0; awake && k < 3; ++k)
        awake = b.boxMin[k] == body->hullMin[k] && b.boxMax[k] == body->hullMax[k] && body->hullMin[k] < javelin::kRightGrip[k] &&
                body->hullMax[k] > javelin::kRightGrip[k] && body->hullMin[k] < javelin::kLeftGrip[k] && body->hullMax[k] > javelin::kLeftGrip[k];
    char said[320];
    std::snprintf(said, sizeof(said), "j5 gunbodies.h: its loose body (%d hull points, kept, resting only as the physics have it), its "
                  "profile the handgrips one with free hands awake (either grip alone a full hold), its box the hull's with both grips inside, a heavy knock",
                  spec ? spec->hullPoints : 0);
    Check(awake, said);
    // Every other held gun's profile keeps handgrips false (the AT4's above), and a body of a gun's 22 points stays so (the attachments' merge only
    // for those: hands.cpp).
    Check(!a.handgrips && !q.handgrips, "j5 without handgrips (the AT4, the Javelin's row without the word): Profile::handgrips false, bit for bit as before");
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
          "j7 skin.cpp: its row opt-in on \"javelinbyhand\" (kOptInJavelin, KindOn), its palms learned, no zoomed eye, javelin.h's aim line's right (the "
          "tube's while no CLU picture is drawn)");
    Check(Has(skin, "{javelin::kBody, javelin::kGlassCount, javelin::kGlassStart},"), "j7 skin.cpp: its two lenses drawn with it from its first draw (kHeldParts)");
    Check(Has(skin, "weaponwords::WordAt(line, \"javelinbyhand\")") && Has(skin, "weaponwords::WordAt(line, \"javelinlock\")") &&
              weaponwords::WordAt("javelinlock 0", "javelinlock") && !weaponwords::WordAt("javelinlocks 1", "javelinlock") &&
              !weaponwords::WordAt("javelinbyhand 1", "javelinlock"),
          "j7 skin.cpp: its words read where they stand alone");
    Check(Has(skin, "} else if (t.gun && kind.spreadGun == kJavelinGun) {") && Has(skin, "javelin::StartFits(start)") &&
              Has(skin, "if (!JavelinShotThere(place, g_javelinShotLast[n])) {"),
          "j7 skin.cpp: its missile's start written from the tube's front opening while a hand holds it, over its own data as read again each time");
    Check(Has(skin, "    JavelinFrame();  // (the Javelin in the hands: its lock with no zoom, its data looked for; half a second out, both put back)") &&
              Has(skin, "const javelin::Step step = javelin::Next(g_javelinWhen, on && byTube, inHands, now);") &&
              Has(skin, "    if (step == javelin::Step::kPutBack) {\n        if (!on || !inHands) {\n"
                        "            if (RestoreJavelinLock(!on ? \"its lock the game's own again\" : \"out of the hands\"))") &&
              Has(skin, "            if (RestoreJavelinLock(why, say, tail)) {") &&
              Has(skin, "            std::snprintf(why, sizeof(why), \"the lock withheld: %s\", words);"),
          "j7 skin.cpp: each frame its lock's want by the tube and its putting back (Update's JavelinFrame), at once when the word goes off or the tube's "
          "rule withholds it, each with its reason (\"out of the hands\", \"its lock the game's own again\", \"the lock withheld: \")");
    // The tube's facts: xr_runtime.cpp's aim block notes its source each frame (aim::NoteSource), JavelinFrame steps the rule on them while the lock is
    // the mod's and it's in the hands, and forgets it otherwise.
    {
        const std::string runtime = ReadText("src\\xr_runtime.cpp"), aim = ReadText("src\\aim.cpp");
        Check(Has(runtime, "        aim::NoteSource(!useHand    ? aim::Source::kHead\n") &&
                  Has(runtime, "                        aimRightDeg, aimUpDeg, config::Get().maxAimOffsetDeg, aimClamped, !(g_cutscene || seated));") &&
                  Has(aim, "Sourced LastSource() {") &&
                  Has(skin, "    if (on && inHands) {\n        tube = JavelinTubeIn(g_javelinTube.off == javelin::TubeOff::kPastLimit, now);\n"
                            "        byTube = javelin::TubeNext(g_javelinTube, javelin::TubeNow(tube), now);\n    } else {\n        g_javelinTube = javelin::Tube{};") &&
                  Has(skin, "    in.known = s.at && now >= s.at && now - s.at <= javelin::kTubeStaleMs;") && Has(skin, "    in.held = hands::HoldsGun();"),
              "j7 xr_runtime.cpp and skin.cpp: the aim's source noted each frame (its offset before the limit, the limit, whether the look is written), the "
              "tube's rule stepped on it while the lock is the mod's and it's in the hands, forgotten otherwise");
    }
    Check(Has(skin, "const javelin::ShotsOut o = javelin::ShotsNext(g_javelinShots, read, loaded, ammo::LifeSerial(), ammo::CountWrites(), fireRead, fire, now);") &&
              Has(skin, "Log(\"Javelin: launched (the game's own Javelin, slot %d: its count 1 -> 0%s; %s)\", slot, after, lock);") &&
              Has(skin, "    if (g_javelinLockWatch.load(std::memory_order_relaxed) || javelin::kLockFieldsMeasured)\n        JavelinWatchFrame(current, slot, now);") &&
              Has(skin, "if (keptPlace && (g_javelinLockWatch.load(std::memory_order_relaxed) || javelin::kLockFieldsMeasured)) {"),
          "j7 skin.cpp: its launches and presses said while it's the game's weapon (ShotsNext on ammo's count and qtewatch's Fire); the lock watch only "
          "with its word (or once its fields are measured)");
    Check(Has(skin, "        if (StartScan(watch ? FindJavelinHolders : FindJavelinRoute, nullptr) && watch)") &&
              Has(skin, "    h.at = javelin::RouteHolder(reader, image, weapon, d, h.dWord, h.type, sizeof(h.type));") &&
              Has(skin, "        if (watch && w.have) {") && Has(skin, "                JavelinLockSeen(reader, javelin::Decode(now8, w.h.bytes), nullptr, now);") &&
              Has(skin, "        JavelinLockSeen(reader, javelin::LockSeen{}, !current ? \"out of the hands\" : \"its lock's data forgotten\", now);") &&
              Has(skin, "        if (e != javelin::LockEvent::kNothing && JavelinLockLine()) {") && Has(skin, "        if constexpr (javelin::kModTones) {") &&
              Has(skin, "javelin::ToneNext(g_javelinTones, skin::JavelinHeld() ? seen.state : javelin::LockState::kNone, now);") &&
              Has(skin, "                    sounds::Play(clip, 0.0f);"),
          "j7 skin.cpp: once its lock's fields are measured, every player's: its holder by Route 1 alone without the word (no walk of memory), the "
          "watch's lines of changed words only with it, its lock made and lost said on a budget of its own (lost too as it leaves the hands), its "
          "tones only with kModTones and while the mod holds it");
    Check(Has(skin, "weaponwords::WordAt(line, \"javelinlockwatch\")") && Has(skin, "weaponwords::WordAt(line, \"pickpress\")") &&
              !weaponwords::WordAt("javelinlockwatch 1", "javelinlock") && weaponwords::WordAt("javelinlockwatch 1", "javelinlockwatch") &&
              !weaponwords::WordAt("javelinlock 1", "javelinlockwatch") && weaponwords::WordAt("pickpress launcher", "pickpress"),
          "j7 skin.cpp: \"javelinlockwatch\" and \"pickpress\" read where they stand alone (\"javelinlockwatch 1\" never \"javelinlock\")");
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
    Check(Has(skin, "const javelin::SeekStep seek = javelin::SeekNext(g_javelinSeek, (on && inHands) || held, ammo::LifeSerial(), now, known || anyLock,") &&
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
    Check(Has(hands, "    f.handgrips = p.handgrips;") &&
              Has(hands, "    if (g_profile.handgrips && g_profile.pose == gunprofile::Pose::kLauncher && skin::HeldHandgrips())\n"
                         "        return g_haveHandGun[0] && skin::LauncherLeftGrip(game, true);") &&
              Has(hands, "const bool haveGame = !gunAsleep && (pistolGrip ? LeftOnPistol(game)") &&
              Has(hands, "const bool ownRightGrip = lp && g_profile.handgrips && skin::HeldHandgrips();") &&
              Has(hands, "s_shapeLoaded = gunshape::UseSoon(shape, s_shapeReading, heldGun && skin::HeldHandgrips());") &&
              Has(hands, "const int n = in.held && b->spec->hullPoints <= bodyfit::kMostHull ? skin::AttachmentsOnGun("),
          "j7 hands.cpp: either grip alone a full hold (the grasp's handgrips), the left glove as the trigger hand and the right as the support the "
          "game's own on their own grips (never mirrored across x = 0), its shape read on a thread of its own at its first hold, no attachments merged "
          "into its 64-point hull");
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

// ---- j11: its CLU's own picture (2026-12-11, weapon.txt "cluscope") ----
// The number in a source's text right after what's given (a row's power, a default), NaN if what's given isn't there.
float NumberAfter(const std::string& text, const char* before) {
    const size_t at = text.find(before);
    return at == std::string::npos ? std::nanf("") : std::strtof(text.c_str() + at + std::strlen(before), nullptr);
}
// A zoom level's dump (the public dump's text, as build\gamedata's: a field a line of its own, after its tabs): the value of its first, empty if
// it has none.
std::string FieldOf(const std::string& text, const char* field) {
    const std::string key = std::string("\t") + field + " ";
    const size_t at = text.find(key);
    if (at == std::string::npos)
        return {};
    const size_t from = at + key.size();
    return text.substr(from, text.find('\n', from) - from);
}
void J11(const std::string& dir) {
    char what[640];
    constexpr float kRad = 3.14159265f / 180.0f;
    // Its power by the rule every scope's power follows, the unzoomed 55 against the zoom level's field of view (the other scopes' below, against the
    // powers the mod draws them at): DefaultATSights's FieldOfView 40.
    const auto powerOf = [&](float fov) { return std::tan(javelin::kUnzoomedFov * 0.5f * kRad) / std::tan(fov * 0.5f * kRad); };
    const float power = powerOf(javelin::kCluFov);
    std::snprintf(what, sizeof(what), "j11 its power the game's own Javelin view's: tan(%.1f) / tan(%.1f) = %.4f (kCluPower %.4f)", javelin::kUnzoomedFov * 0.5f,
                  javelin::kCluFov * 0.5f, power, javelin::kCluPower);
    Check(std::fabs(power - javelin::kCluPower) < 5e-4f && javelin::kCluPower > 1.0f && javelin::kCluPower < 1.5f, what);
    // The 40 against the game's own data (the public dump's zoom level, copied flat into build\gamedata as g3a3sighttest's 4_0xZoom.txt is).
    const std::string level = ReadText(dir + "\\gamedata\\DefaultATSights.txt");
    if (level.empty()) {
        Skip("j11 its zoom level's FieldOfView against the game's data (no build\\gamedata\\DefaultATSights.txt: the public dump's zoom level "
             "DefaultATSights, the one FGM148_SP's Aim_NoAssist_AT zooms to, copied flat as g3a3sighttest's are)");
    } else {
        const std::string name = FieldOf(level, "Name"), fov = FieldOf(level, "FieldOfView"), scaling = FieldOf(level, "AllowFieldOfViewScaling");
        const float fovData = fov.empty() ? std::nanf("") : std::strtof(fov.c_str(), nullptr);
        const std::string tail = "/DefaultATSights";
        const bool named = name.size() >= tail.size() && name.compare(name.size() - tail.size(), tail.size(), tail) == 0;
        std::snprintf(what, sizeof(what), "j11 its zoom level in the game's data: %s, FieldOfView %.4f (kCluFov %.1f), AllowFieldOfViewScaling %s", name.c_str(),
                      fovData, javelin::kCluFov, scaling.c_str());
        Check(named && std::fabs(fovData - javelin::kCluFov) < 1e-4f && scaling == "False", what);
    }
    // The live rule: with javelinbyhand, no cluscope line (-1) or 1, and the magnifying on; never with "cluscope 0", "scopepower 0" or without the row.
    const bool rule = javelin::CluOn(-1, true, 3.44f) && javelin::CluOn(1, true, 3.44f) && !javelin::CluOn(0, true, 3.44f) &&
                      !javelin::CluOn(-1, false, 3.44f) && !javelin::CluOn(1, false, 3.44f) && !javelin::CluOn(-1, true, 1.0f) &&
                      !javelin::CluOn(-1, true, 0.0f);
    Check(rule, "j11 its picture's rule (CluOn): on with javelinbyhand and no cluscope line or \"cluscope 1\", the magnifying on; off with \"cluscope 0\", "
                "\"scopepower 0\" or without javelinbyhand (the aim then the tube's, as before)");
    // The lens's frame: its axes the rows of SightsTurn(kCluUp, kCluRight), its z the CLU's line through both lenses, the gun's turn putting it on
    // the aim; its origin the eyepiece's ring's middle.
    float f[12], turn[9], line[3];
    javelin::CluFrame(f);
    gunprofile::SightsTurn(javelin::kCluUp, javelin::kCluRight, turn);
    at4shot::SightsLineOnFrame(javelin::kCluUp, javelin::kCluRight, line);
    float rows = 0.0f, square = 0.0f, onAim = 0.0f;
    for (int c = 0; c < 3; ++c)
        for (int i = 0; i < 3; ++i) {
            rows = std::fmax(rows, std::fabs(f[i * 4 + c] - turn[c * 3 + i]));
            float dot = 0.0f;
            for (int k = 0; k < 3; ++k)
                dot += f[k * 4 + c] * f[k * 4 + i];
            square = std::fmax(square, std::fabs(dot - (c == i ? 1.0f : 0.0f)));
        }
    for (int i = 0; i < 3; ++i) {
        float turned = 0.0f;
        for (int k = 0; k < 3; ++k)
            turned += turn[i * 3 + k] * f[k * 4 + 2];
        onAim = std::fmax(onAim, std::fabs(turned - (i == 2 ? 1.0f : 0.0f)));
    }
    const float d[3] = {javelin::kObjective[0] - javelin::kEyepiece[0], javelin::kObjective[1] - javelin::kEyepiece[1],
                        javelin::kObjective[2] - javelin::kEyepiece[2]};
    const float dl = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    const float cosLenses = (d[0] * f[2] + d[1] * f[6] + d[2] * f[10]) / dl;
    const float offLenses = std::acos(std::fmin(cosLenses, 1.0f)) / kRad;
    const float lineOff = std::fmax(std::fabs(f[2] - line[0]), std::fmax(std::fabs(f[6] - line[1]), std::fabs(f[10] - line[2])));
    const bool origin = f[3] == javelin::kEyepiece[0] && f[7] == javelin::kEyepiece[1] && f[11] == javelin::kEyepiece[2];
    std::snprintf(what, sizeof(what), "j11 its lens's frame (CluFrame): its axes the rows of SightsTurn(kCluUp, kCluRight) (%.1e off), square (%.1e), its z "
                  "SightsLineOnFrame's (%.1e) and the line through both lenses (%.3f degrees off), turned onto the aim by the hands' turn (%.1e off); "
                  "its origin the eyepiece's ring (%.4f %.4f %.4f, r %.4f: j1's)", rows, square, lineOff, offLenses, onAim, f[3], f[7], f[11],
                  javelin::kEyepieceRadius);
    Check(rows < 1e-6f && square < 1e-5f && lineOff < 1e-6f && offLenses < 0.01f && onAim < 1e-5f && origin, what);
    // The plain marks: their map as the lens shader reads it.
    const clumarks::Map map = clumarks::Make();
    const auto texelAt = [&](float x, float y) {
        const float k = 0.5f / (clumarks::kReach * 1.02f);
        const int i = static_cast<int>(std::floor((0.5f + x * k) * clumarks::kSize)), j = static_cast<int>(std::floor((0.5f - y * k) * clumarks::kSize));
        return map.texels[static_cast<size_t>(j) * clumarks::kSize + i];
    };
    const auto alpha = [](uint32_t t) { return static_cast<int>(t >> 24); };
    const auto red = [](uint32_t t) { return static_cast<int>(t & 0xFF); };
    const int light = static_cast<int>(std::lround(clumarks::kLight * 255.0f));
    const float s = clumarks::kSeek, h = clumarks::kCore * 0.5f, e = h + clumarks::kEdge * 0.5f;
    const uint32_t middle = texelAt(0.0f, 0.0001f), arm = texelAt(0.015f, 0.0001f), armUp = texelAt(0.0001f, 0.02f), edge = texelAt(0.015f, e),
                   corner = texelAt(s, s), cornerArm = texelAt(s - 0.015f, -s), cornerEnd = texelAt(-(s - 0.03f), s), inside = texelAt(0.05f, 0.05f),
                   beyond = texelAt(0.08f, 0.0f);
    bool clearPast = true, mirrored = true;
    const float k = 0.5f / (clumarks::kReach * 1.02f);
    for (int j = 0; j < clumarks::kSize; ++j)
        for (int i = 0; i < clumarks::kSize; ++i) {
            const uint32_t t = map.texels[static_cast<size_t>(j) * clumarks::kSize + i];
            const float x = ((i + 0.5f) / clumarks::kSize - 0.5f) / k, y = (0.5f - (j + 0.5f) / clumarks::kSize) / k;
            if (alpha(t) && (std::fabs(x) > s + h + clumarks::kEdge + 0.0004f || std::fabs(y) > s + h + clumarks::kEdge + 0.0004f))
                clearPast = false;
            mirrored = mirrored && t == map.texels[static_cast<size_t>(j) * clumarks::kSize + (clumarks::kSize - 1 - i)] &&
                       t == map.texels[static_cast<size_t>(clumarks::kSize - 1 - j) * clumarks::kSize + i];
        }
    std::snprintf(what, sizeof(what), "j11 its plain marks (clumarks.h, %dx%d): its middle clear (%d), the cross's arms light (%d %d of %d, solid), their edges "
                  "dark (light %d, cover %d: a texel across the 0.5 mrad edge), the seek box's corners at 5 degrees (%d, and their arms %d, "
                  "ending before %.3f: %d), clear between (%d, %d), nothing past the corners' edge, symmetric both ways", clumarks::kSize, clumarks::kSize, alpha(middle), red(arm), red(armUp), light,
                  red(edge), alpha(edge), alpha(corner), alpha(cornerArm), s - 0.03f, alpha(cornerEnd), alpha(inside), alpha(beyond));
    Check(map.side[0] == clumarks::kSize && alpha(middle) == 0 && red(arm) == light && alpha(arm) == 255 && red(armUp) == light && alpha(armUp) == 255 &&
              red(edge) == 0 && alpha(edge) > 128 && alpha(corner) == 255 && red(corner) == light && alpha(cornerArm) == 255 && alpha(cornerEnd) == 0 &&
              alpha(inside) == 0 && alpha(beyond) == 0 && clearPast && mirrored && clumarks::kMarks.reach == clumarks::kReach &&
              clumarks::kReach > s + h + clumarks::kEdge && !clumarks::kMarks.dark && !clumarks::kMarks.bright,
          what);
    // Every level the mean of the one before (the lens's sampler reads them all), down to one texel.
    bool means = map.levels == 10 && map.side[map.levels - 1] == 1 && map.texels.size() == static_cast<size_t>(map.offset[map.levels - 1]) + 1;
    double sum0 = 0.0;
    for (int t = 0; t < map.side[0] * map.side[0]; ++t)
        sum0 += alpha(map.texels[static_cast<size_t>(map.offset[0]) + t]);
    for (int l = 1; l < map.levels && means; ++l) {
        double sum = 0.0;
        for (int t = 0; t < map.side[l] * map.side[l]; ++t)
            sum += alpha(map.texels[static_cast<size_t>(map.offset[l]) + t]);
        means = std::fabs(sum * (1 << (2 * l)) - sum0) <= sum0 * 0.01 + (1 << (2 * l)) * 0.5 * map.side[l] * map.side[l];
    }
    std::snprintf(what, sizeof(what), "j11 its marks' map has every level (%d, the last %dx%d), each the mean of the one before", map.levels,
                  map.levels ? map.side[map.levels - 1] : 0, map.levels ? map.side[map.levels - 1] : 0);
    Check(means, what);
    // The lens shader's layout, word for word (the map is made for it): its marks by the slope, colour * (1 - cover) + light * 5.
    const std::string shaders = ReadText("src\\gunshaders.h"), zoom = ReadText("src\\scopezoom.cpp"), skin = ReadText("src\\skin.cpp"),
                      javelinH = ReadText("src\\javelin.h");
    if (shaders.empty() || zoom.empty() || skin.empty() || javelinH.empty()) {
        Skip("j11 the sources (src\\gunshaders.h, scopezoom.cpp, skin.cpp or javelin.h not there: run from the project folder or the worktree)");
        return;
    }
    // The rule its power follows, against the powers the mod draws the other scopes at (the review of 6c9b111: not numbers typed here): the ACOG's
    // (acog.h's, its row's and the rifle scope's default in skin.cpp) from its 4_0xZoom's 17.2 (g3a3sights.h's, g3a3sighttest holds it to the game's
    // data), the Mk11's (its row in skin.cpp) from its 8_0xZoom's 8.7, the M98B's (m98brows.h's, its row's) from its 12_0xZoom's 5.8 (m98brows.h's);
    // each its rule's to its two decimals.
    {
        const float acogRule = powerOf(g3a3sights::kAcogZoomFov), mk11Rule = powerOf(8.7f), m98bRule = powerOf(m98brows::kScopeFov);
        const float scopeDefault = NumberAfter(skin, "std::atomic<float> g_scopePower{"),
                    mk11Power = NumberAfter(skin, "    {{12642, 156, 0}, {12642, 12798, 0}, {156, 0, 0}, {0.0f, 0.0370f, -0.1296f}, 0.019f, ");
        const bool rows = Has(skin, "     acog::kRadius, acog::kPower, &scopemarks::kAcog, ") &&
                          Has(skin, "     m98brows::kScopeRadius, m98brows::kScopePower, nullptr, ") &&
                          Has(skin, "0.019f, 6.84f, &scopemarks::kRifleScope, {}},");
        std::snprintf(what, sizeof(what), "j11 the same rule gives the powers the mod draws the other scopes at: the ACOG's 17.2 %.4f (acog::kPower %.2f, "
                      "g_scopePower's default %.2f), the Mk11's 8.7 %.4f (its row's %.2f), the M98B's %.1f %.4f (m98brows::kScopePower %.2f); the rows "
                      "take them %s", acogRule, acog::kPower, scopeDefault, mk11Rule, mk11Power, m98brows::kScopeFov, m98bRule, m98brows::kScopePower,
                      rows ? "so" : "NOT so");
        Check(std::fabs(acogRule - acog::kPower) < 5e-3f && scopeDefault == acog::kPower && std::fabs(mk11Rule - mk11Power) < 5e-3f &&
                  std::fabs(m98bRule - m98brows::kScopePower) < 5e-3f && rows,
              what);
    }
    // Its marks made whenever they're waiting, wherever they stand among the maps (the review of 6c9b111: a sight still waiting for the game's
    // sheet, tried again each frame, held them back for good when its map came first); the other sights' as before (the first waiting).
    {
        struct FakeMap {
            const scopemarks::Marks* marks;
            const void* view;
            bool failed;
        };
        const scopemarks::Marks a{}, b{};
        const int made = 1;
        const std::vector<FakeMap> stuck{{&a, nullptr, false}, {&clumarks::kMarks, nullptr, false}},
            cluMade{{&a, nullptr, false}, {&clumarks::kMarks, &made, false}}, cluFailed{{&clumarks::kMarks, nullptr, true}, {&a, nullptr, false}},
            cluFirst{{&clumarks::kMarks, nullptr, false}, {&a, nullptr, false}},
            others{{&a, &made, false}, {&b, nullptr, true}, {&a, nullptr, false}, {&b, nullptr, false}}, none{};
        const clumarks::Wanted w1 = clumarks::WantedNow(stuck), w2 = clumarks::WantedNow(cluMade), w3 = clumarks::WantedNow(cluFailed),
                               w4 = clumarks::WantedNow(cluFirst), w5 = clumarks::WantedNow(others), w6 = clumarks::WantedNow(none);
        Check(w1.clu && w1.sheet == &a && !w2.clu && w2.sheet == &a && !w3.clu && w3.sheet == &a && w4.clu && w4.sheet == &a && !w5.clu && w5.sheet == &a &&
                  !w6.clu && !w6.sheet && Has(zoom, "        now = clumarks::WantedNow(g_maps);") && Has(zoom, "    if (now.clu) {") &&
                  Has(zoom, "    if (const scopemarks::Marks* const wanted = now.sheet) {") && !Has(zoom, "wanted == &clumarks::kMarks"),
              "j11 its marks wanted whenever they're waiting (clumarks::WantedNow, scopezoom.cpp's OnFrame): after a sight still waiting for the sheet, "
              "before it, never again once made or failed; the other sights' the first waiting, as before");
    }
    Check(Has(shaders, "        const float2 m = float2(0.5 + slope.x * marksAt.x, 0.5 - slope.y * marksAt.x);") &&
              Has(shaders, "            color = color * (1.0 - mark.a) + mark.rgb * 5.0;") &&
              Has(zoom, "                k.marksAt[0] = 0.5f / (lens.marks->reach * 1.02f);") &&
              Has(zoom, "        ID3D11ShaderResourceView* view = device ? CluMap(device) : nullptr;") &&
              Has(zoom, "    td.Usage = D3D11_USAGE_IMMUTABLE;\n    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;"),
          "j11 scopezoom.cpp and gunshaders.h: the marks' map in the lens shader's layout (u 0.5 + x k, v 0.5 - y k, k 0.5 / (reach 1.02); colour * "
          "(1 - cover) + light * 5), made on the CPU once (an immutable texture of every level, no sheet of the game's)");
    Check(Has(skin, "std::atomic<int> g_cluScope{-1};") && Has(skin, "weaponwords::WordAt(line, \"cluscope\")") &&
              Has(skin, "            sscanf_s(jc + 8, \"%d\", &cluScope);") && weaponwords::WordAt("cluscope 0", "cluscope") &&
              !weaponwords::WordAt("cluscopes 1", "cluscope") && !weaponwords::WordAt("scope 1", "cluscope") &&
              Has(skin, "    return javelin::CluOn(g_cluScope.load(std::memory_order_relaxed), g_javelinByHand.load(std::memory_order_relaxed),\n"
                        "                          g_scopePower.load(std::memory_order_relaxed));"),
          "j11 skin.cpp: \"cluscope\" read where it stands alone, live (-1 with no line), its picture's rule javelin.h's CluOn on the words as read");
    Check(Has(skin, "    return kind.optIn == kOptInJavelin && CluPictureOn();") &&
              Has(skin, "    if (CluLine(kind))\n        return javelin::kCluUp;\n    const sightlines::Line* line = HeldLine(kind, frameNow);\n"
                        "    return line ? sightlines::Up(*line) : kind.up;") &&
              Has(skin, "    suppressors::SightsAt(RowSights(kind), up, HeldSuppressor(kind, frameNow), out);") &&
              Has(skin, "    out.right = RowRight(kind);") && Has(skin, "at4shot::SightsLineOnFrame(heldUp, kind.right, onFrame);") &&
              !Has(skin, "kCluPicture") && !Has(javelinH, "kCluPicture"),
          "j11 skin.cpp: the Javelin's row line live (HeldUp, RowRight in HeldNow, RowSights in HeldSightsAtMuzzle: the CLU's while its picture is on, "
          "else the row's, every other row its own); the AT4's as before; no kCluPicture left");
    Check(Has(skin, "        if (t.gun && kind.optIn == kOptInJavelin && CluPictureOn()) {") &&
              Has(skin, "            const bool cluGlass = !colour && !depth && count == javelin::kGlassCount && start == javelin::kGlassStart && scopezoom::InScene(ctx);") &&
              Has(skin, "                    zoomWanted = ScopeLens(ctx, t, cluArms, at, 0.0f, javelin::kEyepieceRadius, javelin::kCluPower, false, zoomLens);") &&
              Has(skin, "                    zoomLens.marks = &clumarks::kMarks;") && Has(skin, "                    zoomLens.magnified = true;") &&
              Has(skin, "cluWindow = ViewOfDraw(ctx, vp, eye) && !(scopeview::PictureNow() && (eye == 0 || eye == 1)) &&") &&
              Has(skin, "ScopeWindow(ctx, vp, t.eyeInArms, cluArms, at, 0.0f, javelin::kEyepieceRadius, javelin::kCluPower, window);") &&
              Has(skin, "    if (cluWindow && DrawWithWindow(which, ctx, count, start, base, u.resource, t_rig.data(), window)) {\n        ++g_handsMovedDraws;\n"
                        "        drawCopies(shown);\n        drawShells();\n        return true;\n    }") &&
              Has(skin, "    CluPictureFrame(held, byHand, now);") && Has(skin, "Log(\"Javelin: its CLU picture on: ") &&
              Has(skin, "Log(\"Javelin: its CLU picture off (%s)%s\""),
          "j11 skin.cpp: the lens on its glass draw (along CluFrame on the frame, 1.43, the plain marks, magnified by its own word) and the window in its "
          "body and depth pass while no picture of the second renderer's is there, only in a hand with the picture on; its start and stop said "
          "(JavelinFrame)");
}

// j12: on for every player since 0.1.24, the default where skin.cpp starts, reads and lets go of weapon.txt.
void J12() {
    Check(javelin::kByHandByDefault, "j12 javelin::kByHandByDefault on: the Javelin held in the hands with no javelinbyhand line (since 0.1.24)");
    Check(javelin::LockOn(-1, javelin::kByHandByDefault) && !javelin::LockOn(0, javelin::kByHandByDefault) && !javelin::LockOn(-1, false),
          "j12 with no line its lock with no zoom on (LockOn: no javelinlock line as javelinbyhand); \"javelinlock 0\" and \"javelinbyhand 0\" "
          "leave it the game's own");
    const std::string skin = ReadText("src\\skin.cpp");
    if (skin.empty()) {
        Skip("j12 the sources (src\\skin.cpp not there: run from the project folder or the worktree)");
        return;
    }
    const float scopeDefault = NumberAfter(skin, "std::atomic<float> g_scopePower{");
    Check(javelin::CluOn(-1, javelin::kByHandByDefault, scopeDefault) && !javelin::CluOn(-1, false, scopeDefault) &&
              !javelin::CluOn(0, javelin::kByHandByDefault, scopeDefault),
          "j12 with no line its CLU's picture on (CluOn with skin.cpp's scope default); off with \"cluscope 0\" or \"javelinbyhand 0\"");
    Check(Has(skin, "std::atomic<bool> g_javelinByHand{javelin::kByHandByDefault};") &&
              Has(skin, "    int javelinByHand = javelin::kByHandByDefault ? 1 : 0, javelinLock = -1;") &&
              Has(skin, "        g_javelinByHand.store(javelin::kByHandByDefault, std::memory_order_relaxed);") &&
              Has(skin, "        g_javelinLock.store(-1, std::memory_order_relaxed);") &&
              Has(skin, "        g_cluScope.store(-1, std::memory_order_relaxed);") &&
              Has(skin, "            javelinByHand = 1;\n            sscanf_s(jb + 13, \"%d\", &javelinByHand);") &&
              !Has(skin, "g_javelinByHand{false}") && !Has(skin, "    int javelinByHand = 0,"),
          "j12 skin.cpp: its start, its read with no line and its let-go of a weapon.txt gone take the default (on); \"javelinbyhand 0\" read "
          "as off, a bare \"javelinbyhand\" as on");
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build";
    J1Lines();
    J1(dir);
    J2();
    J3();
    J4();
    J4Tube();
    J5();
    J6();
    J7();
    J8();
    J9();
    J10();
    J11(dir);
    J12();
    std::printf("javelintest: %d of %d passed, %d skipped\n", g_counted - g_failed, g_counted, g_skipped);
    return g_failed;
}
