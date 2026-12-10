// The AS Val (Comrades' starting gun, Dima's) as a held gun, without the game: its rows (src/asvalrows.h) against the gun's own mesh, the game's own
// hands and reloads in its recordings, its zoomed eye, its waves' cuts, and the places in the sources that carry it (docs/research/as-val.md). Each
// check prints PASS or FAIL, or SKIP with the command that makes what it reads; then the totals. The exit code is the number failed. Reads only.
//   A0  the rows themselves: its magazine's block every named place (top, grab, release, hook, mouth, knob, travel, rock-in, back edges, its fitted
//       hands); an AK's (no button, the knock on, no bolt catch, rocked in, not straight, no kick of its lever); the sights' line along z (up 0 and
//       right 0 till the runbook's R3) at the muzzle's distance and the eye's height; the eye's row (its rear past the eye); the palms and the eye
//       measured, the kick not; the clips' windows in order inside the long wave; the handle's moments in order; spread row 20, 333 m/s, "asval"
//   A1  draws and palettes: the game files' dumps (build\gamemesh\asval_1p_mesh\, gamesounds --mesh: their "skeleton" lines) give the body Wep_Slide,
//       Wep_Root, Wep_Trigger, Wep_Mag, the rounds Wep_Mag_Ammo, the irons Wep_Root, the depth pass the body's four and the rounds'; in its recordings
//       (build\survey\ASVal_partial.bin, ASVal_empty.bin) each frame's depth pass is the body's bones and the rounds', its irons' bone the frame, the
//       first frame's bones at the rows' rests, and the rounds on the magazine (its place, unturned) but in the game's own reloads, where they sink up
//       to 2.4 cm into it (ASVal_partial 4.33 to 5.3 s, ASVal_empty 3.0 to 3.75 and 7.0 to 7.7 s): never 1 mm off outside those (the by-hand reload
//       draws them at their seat)
//   A2  the magazine (build\mesh_15012_0_*, weapon.txt "dump 15012 0", or the game files' dump): its box Wep_Mag's vertices' to 0.1 mm; its top their
//       highest, over its top's middle; the hand's grab half way down what hangs under the receiver, at its slice's middle; its back edges its slices'
//       (x within 4 mm of its middle); its release inside the paddle's vertices, behind the magazine's back edge; its hook within 4 mm of its top's
//       front corner; its mouth: the top dropped by it clears the well's lowest lip, within 2 mm. And the fresh one on the hook in the recordings
//       (turned 30 to 31.6 degrees on its way home): in the empty reload (ASVal_empty 4.10 to 4.24 s, the reload the hook is the pivot of) its top
//       where Rock about the hook puts it, to 2 mm; in the tactical ones (ASVal_partial 5.30 to 5.45 s, ASVal_empty 7.95 to 8.10 s), hooked 2.7 to
//       3.1 cm lower, between Rock's and HookedAt's (the mouth's drop at that turn, as the module draws a fresh one coming in) to 3 mm
//   A3  the bolt handle: the knob the middle of the slide bone's knob vertices (x under -2.6 cm: on the RIGHT); in ASVal_empty the slide at rest till
//       kPullFrom (no bolt catch), drawn straight back (x and y within 0.1 mm, turned under 0.1 degrees) its 9.96 cm (to 1 mm), at full travel from by
//       kPullTo till kLetGo, home by kHome; in ASVal_partial never off its rest
//   A4  the palms: Dima's gloves' right hand's root (entry 7, bone 122) and left palm (entry 4, bone 50) with skin.cpp's palm points, on the frame, over
//       the still stretches of both recordings: each stretch's mean the rows' to 0.5 mm
//   A5  the eye: ASVal_zoom_all.txt's zoomed line in bone 1 the rows' (eye and forward to 0.001), in bones 0, 2 and 3 the same line less their rests
//       (to 1 mm); the Kobra's glass (build\gamemesh\kobra_1p_mesh\, at its socket) at kKobraGlassZ and kKobraGlassY to 0.5 mm, the eye within 0.5 mm
//       of its middle's height
//   A6  the muzzle the suppressor's front face (the frame's furthest vertices, their middle height), the data's flash inside it; the port on the
//       slide's span, on the gun's right
//   A7  skin.cpp: the row, its HeldMagBones, the word's default in its three places (the flag, its reset with no weapon.txt, a read with no line) all
//       asvalrows::kOnByDefault and none a bare true, false, 1 or 0, its parse (WordAt), its change line saying "the default" by it, KindOn, its count
//       in OptInRowsOneEach, its spread row and the rows' chain, 333 in IsBulletSpeed, kHeldParts' three rows, kHeldEyes' row and its static_assert, the
//       palm points A4 copies, the held bullets' dropped place said (the runbook's R4 reads it)
//   A8  the other tables: gunprofile's name (the row after the M98B's), shaperecipes::Find("asval") (its counts the buffer's), gunbodies::For("asval")
//       (20 rounds of 23 g, its hull the knob to the muzzle), loose.cpp's and casings.cpp's rows, kick.tsv's and recoilguns.h's (body 15012),
//       gamesounds' alias, its wave and its four cuts at asvalrows.h's times, bulletspeedtest's 333
//   A9  tools/dimagloves.h on both recordings: a Marines' gloves' record (45 bones) after every one of Dima's gloves' records, none missing; its right
//       root (entry 37) and left palm (entry 1) give the palms Dima's own entries 7 and 4 give, to 0.01 mm; the two records of each frame the same in
//       every entry a vertex uses (his gloves' 0 to 41 less 21, his fingers' 0 to 28: one cache for both, as skin.cpp's)
//   A10 the fitted hand on the bolt handle from below (magfit "under ... palm 7") against the gun's mesh (build\mesh_15012_0_* and the gloves'
//       build\mesh_13755_15051_*), as tools/magfit.cpp measures its lever fits (the gun less its slide bone, what lies between its two sides in it,
//       and the slide bone alone; 2 mm cells, as tools/m249test.cpp's w4 its M249's): its palm within 8 mm of the gun or its knob (the review of
//       2026-12-09: its first fit's palm stood 29.7 mm off, a fist hovering by the gun), the index's tip on the knob (3 mm), none of the hand more
//       than 4 mm in
// The heldmagtest, otherhandtest, leverfingerstest and stretchtest rows run its magazine and handle by either hand through the very module hands.cpp
// runs; seatresttest replays its recordings' seats; loosetest drops its magazine.
// Usage: asvaltest [build folder [src folder]]   (the dumps' and recordings' folder: build by default; the sources: this program's ..\src by default)

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "../src/asvalrows.h"
#include "../src/gunbodies.h"
#include "../src/gunprofile.h"
#include "../src/handpose.h"
#include "../src/shaperecipes.h"
#include "dimagloves.h"
#include "meshdump.h"

namespace {

int g_failed = 0, g_counted = 0, g_skipped = 0;

void Check(bool ok, const char* row, const char* what) {
    ++g_counted;
    if (!ok)
        ++g_failed;
    std::printf("%s %s %s\n", ok ? "PASS" : "FAIL", row, what);
}
void Skip(const char* row, const std::string& why) {
    ++g_skipped;
    std::printf("SKIP %s %s\n", row, why.c_str());
}
bool Near(float a, float b, float tol) {
    return std::fabs(a - b) <= tol;
}
constexpr float kPi = 3.14159265f;
constexpr float kDegree = kPi / 180.0f;

std::string ReadFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
}
// A source as text, its CRs taken out (the checkouts' CRLF), so a pattern over two lines reads as the file does.
std::string ReadText(const std::string& path) {
    std::string out;
    for (char c : ReadFile(path))
        if (c != '\r')
            out += c;
    return out;
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}

// ---- 3x4s, rows ----
void Apply(const float* m, const float* p, float* out) {
    for (int i = 0; i < 3; ++i)
        out[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
}
// A point in a rigid 3x4's own space (its turn's transpose).
void InverseApply(const float* m, const float* p, float* out) {
    const float d[3] = {p[0] - m[3], p[1] - m[7], p[2] - m[11]};
    for (int i = 0; i < 3; ++i)
        out[i] = m[i] * d[0] + m[4 + i] * d[1] + m[8 + i] * d[2];
}
// b in a's space: a's turn transposed times b (both rigid).
void Relative(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = a[i] * b[j] + a[4 + i] * b[4 + j] + a[8 + i] * b[8 + j];
    const float at[3] = {b[3], b[7], b[11]};
    float t[3];
    InverseApply(a, at, t);
    out[3] = t[0], out[7] = t[1], out[11] = t[2];
}
float Distance(const float* a, const float* b) {
    return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}
// How far a 3x4's turn is from none (radians).
float TurnOf(const float* m) {
    return std::acos(std::clamp((m[0] + m[5] + m[10] - 1.0f) * 0.5f, -1.0f, 1.0f));
}
// How far two 3x4s' turns are apart (radians).
float TurnBetween(const float* a, const float* b) {
    float trace = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            trace += a[i * 4 + j] * b[i * 4 + j];
    return std::acos(std::clamp((trace - 1.0f) * 0.5f, -1.0f, 1.0f));
}
const float* BoneOf(const dimagloves::Record& r, int bone) {
    return r.bones.data() + static_cast<size_t>(bone) * 12;
}
float Apart12(const float* a, const float* b) {
    float most = 0.0f;
    for (int i = 0; i < 12; ++i)
        most = std::max(most, std::fabs(a[i] - b[i]));
    return most;
}

// ---- The magazine on its way home (handmag.cpp's Rock and HookedAt, copied: its anonymous namespace's) ----
// The magazine turned about its front hook, bottom forward, by this much from the seat; then a point of it.
void RockPoint(const handmag::Gun& gun, float angle, const float* point, float* out) {
    const float c = std::cos(angle), s = std::sin(angle);
    const float d[3] = {point[0] - gun.hook[0], point[1] - gun.hook[1], point[2] - gun.hook[2]};
    out[0] = gun.hook[0] + d[0];
    out[1] = gun.hook[1] + c * d[1] + s * d[2];
    out[2] = gun.hook[2] - s * d[1] + c * d[2];
}
// HookedAt(x): rocked by rockIn * x and dropped by mouth * x.
void HookedPoint(const handmag::Gun& gun, float x, const float* point, float* out) {
    RockPoint(gun, gun.rockIn * x, point, out);
    out[1] += gun.mouth * x;
}

// ---------------------------------------------------------------- A0: the rows

void A0() {
    using namespace asvalrows;
    const handmag::Gun& g = kMag;
    auto same = [](const float* a, const float* b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; };
    const bool places = same(g.top, kTop) && same(g.grab, kGrab) && same(g.paddle, kRelease) && same(g.hook, kHook) && g.mouth == kMouth &&
                        same(g.lever, kKnob) && g.leverTravel == kHandleTravel && Near(g.rockIn, kRockInDegrees * kDegree, 1e-6f) &&
                        g.handOffset[0] == 0.0f && g.handOffset[1] == 0.0f && g.handOffset[2] == 0.0f;
    bool back = true;
    for (int i = 0; i < 3; ++i)
        back = back && g.back[i][0] == kBack[i][0] && g.back[i][1] == kBack[i][1];
    back = back && kBack[0][0] > kBack[1][0] && kBack[1][0] > kBack[2][0] && kBack[0][1] < kBack[1][1] && kBack[1][1] < kBack[2][1] &&
           Near(kBase[1], kBack[2][0], 0.0005f) && Near(kBase[2], kBack[2][1], 0.0005f) && kBase[0] == 0.0f;
    const bool hands = g.hold == magposes::kAsValHold && g.fingers == magposes::kAsValFingers && g.leverHold == magposes::kAsValLeverHold &&
                       g.leverFingers == magposes::kAsValLeverFingers && g.leverUnderHold == magposes::kAsValLeverUnderHold &&
                       g.leverUnderFingers == magposes::kAsValLeverUnderFingers && kReloadMeasured;
    const bool ak = !g.button && !g.noKnock && !g.boltCatch && !g.straight && g.kickLever == 0.0f && g.belt == nullptr && g.way == nullptr &&
                    g.leverNotch == 0.0f && g.leverSwing == 0.0f && !g.wide && g.rockIn > 0.5f;
    // Its sights: along z for now (up and right 0: one sample, inside the sway), at the muzzle's distance, at the eye's height; the eye's row's rear past
    // the eye; the zoomed eye at kEyeZ.
    const bool sights = kUp == 0.0f && kRight == 0.0f && kSights[0] == 0.0f && kSights[2] == kMuzzle[2] && kSights[1] == kZoomedEye[1] &&
                        kZoomedEye[2] == kEyeZ && kRearZ > kEyeZ && kRearZ < kKobraGlassZ && kEyeZ < kKobraGlassZ;
    const bool measured = kPalmsMeasured && kEyeMeasured && !kKickMeasured;
    const bool waves = kMagOutFrom < kMagOutTo && kMagOutTo < kMagInFrom && kMagInFrom < kMagInTo && kMagInTo < kLeverFrom && kLeverFrom < kLeverTo &&
                       kLeverTo < kBoltFrom && kBoltFrom < kBoltTo && kBoltTo < kLongWave && kShortWave < kLongWave && kMagOutFrom > 0.0;
    const bool handle = kPullFrom < kPullTo && kPullTo < kLetGo && kLetGo < kHome;
    const bool rows = kSpreadRow == 20 && kSpeed == 333.0f && std::strcmp(kShape, "asval") == 0 && kBody == 15012 && kDepth == 15450 &&
                      kRoundsStart == kBody && kIronsStart == kRoundsStart + kRoundsCount && kIndexBytes == 2 * (kBody + kRoundsCount + kIronsCount + kDepth) &&
                      kFrameBone == 1 && kMagBone == 3 && kSlideBone == 0 && kTriggerBone == 2 && kDepthRounds == 4 && same(kRoundsRest, kMagRest);
    char what[600];
    std::snprintf(what, sizeof(what), "its magazine's block every named place %d, its back edges in order %d, its own fitted hands %d, an AK's block %d; "
                                      "its sights along z at the eye's height %d; palms and eye measured, kick not %d; the clips in order in the %.3f s wave %d; "
                                      "the handle's moments in order %d; its draws, bones, spread row 20, 333 m/s, \"asval\" %d",
                  places, back, hands, ak, sights, measured, kLongWave, waves, handle, rows);
    Check(places && back && hands && ak && sights && measured && waves && handle && rows, "A0", what);
}

// ---------------------------------------------------------------- the mesh

struct Mesh {
    std::vector<float> p;       // 3 a vertex, moved by its bone's rest
    std::vector<int> bone;      // its heaviest bone
    std::vector<uint32_t> tri;  // the vertices' numbers here, 3 a triangle
    bool ok = false;
};
float Half(uint16_t h) {
    const uint32_t s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    float v;
    if (e == 0)
        v = std::ldexp(static_cast<float>(m), -24);
    else if (e == 31)
        v = INFINITY;
    else
        v = std::ldexp(static_cast<float>(m | 0x400), static_cast<int>(e) - 25);
    return s ? -v : v;
}
// A dump's draw (<stem>ib.bin, vb0.bin, dump.txt): its triangles, each vertex by its heaviest bone (stride 48 or 16; 32 a rigid draw's), moved by
// rest[bone] (null: as the buffer has it).
Mesh LoadMesh(const std::string& stem, unsigned count, unsigned start, const float (*rest)[3], int restCount) {
    Mesh m;
    const std::string vb = ReadFile(stem + "vb0.bin"), ib = ReadFile(stem + "ib.bin"), dump = ReadFile(stem + "dump.txt");
    if (vb.empty() || ib.empty() || dump.empty())
        return m;
    std::istringstream words(dump);
    std::string w;
    unsigned stride = 0, offset = 0;
    while (words >> w)
        if (w == "stride") {
            words >> stride >> w >> offset;
            break;
        }
    if (!stride || (static_cast<size_t>(start) + count) * 2 > ib.size())
        return m;
    std::vector<int> index(65536, -1);
    for (unsigned k = 0; k < count; ++k) {
        uint16_t v;
        std::memcpy(&v, ib.data() + (static_cast<size_t>(start) + k) * 2, 2);
        if (index[v] < 0) {
            const size_t at = offset + static_cast<size_t>(v) * stride;
            if (at + std::min<size_t>(stride, 16) > vb.size())
                return Mesh{};
            uint16_t h[3];
            std::memcpy(h, vb.data() + at, 6);
            float q[3] = {Half(h[0]), Half(h[1]), Half(h[2])};
            int bone = 0;
            if (stride == 48 || stride == 16) {  // (four bone bytes at 8, their weights at 12)
                const uint8_t* bi = reinterpret_cast<const uint8_t*>(vb.data() + at + 8);
                const uint8_t* bw = reinterpret_cast<const uint8_t*>(vb.data() + at + 12);
                int best = 0;
                for (int j = 1; j < 4; ++j)
                    if (bw[j] > bw[best])
                        best = j;
                bone = bi[best];
            }
            if (rest && bone < restCount)
                for (int i = 0; i < 3; ++i)
                    q[i] += rest[bone][i];
            index[v] = static_cast<int>(m.bone.size());
            m.p.insert(m.p.end(), q, q + 3);
            m.bone.push_back(bone);
        }
        m.tri.push_back(static_cast<uint32_t>(index[v]));
    }
    m.ok = !m.tri.empty();
    return m;
}
const float* P(const Mesh& m, uint32_t v) {
    return m.p.data() + static_cast<size_t>(v) * 3;
}
struct Box {
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    int n = 0;
    void Add(const float* q) {
        for (int i = 0; i < 3; ++i)
            lo[i] = std::min(lo[i], q[i]), hi[i] = std::max(hi[i], q[i]);
        ++n;
    }
};
Box BoxOf(const Mesh& m, const std::function<bool(const float*, int)>& keep) {
    Box b;
    for (size_t v = 0; v < m.bone.size(); ++v)
        if (keep(P(m, static_cast<uint32_t>(v)), m.bone[v]))
            b.Add(P(m, static_cast<uint32_t>(v)));
    return b;
}
// Where the triangles all of one bone cross the plane y = at, x within halfWidth of middleX: the least and the most z (false: none).
bool SliceY(const Mesh& m, int bone, float at, float middleX, float halfWidth, float& zMin, float& zMax) {
    zMin = 1e9f, zMax = -1e9f;
    for (size_t t = 0; t + 2 < m.tri.size(); t += 3) {
        const uint32_t v[3] = {m.tri[t], m.tri[t + 1], m.tri[t + 2]};
        if (m.bone[v[0]] != bone || m.bone[v[1]] != bone || m.bone[v[2]] != bone)
            continue;
        for (int e = 0; e < 3; ++e) {
            const float* a = P(m, v[e]);
            const float* b = P(m, v[(e + 1) % 3]);
            if ((a[1] - at) * (b[1] - at) > 0.0f || a[1] == b[1])
                continue;
            const float s = (at - a[1]) / (b[1] - a[1]);
            const float x = a[0] + s * (b[0] - a[0]), z = a[2] + s * (b[2] - a[2]);
            if (std::fabs(x - middleX) > halfWidth)
                continue;
            zMin = std::min(zMin, z), zMax = std::max(zMax, z);
        }
    }
    return zMin <= zMax;
}

// The body's colour draw, its bones at rest (in-game dump first, then the game files'), and where it was read from.
Mesh LoadBody(const std::string& dir, std::string& from) {
    using namespace asvalrows;
    const float rest[4][3] = {{kSlideRest[0], kSlideRest[1], kSlideRest[2]}, {0.0f, 0.0f, 0.0f}, {kTriggerRest[0], kTriggerRest[1], kTriggerRest[2]},
                              {kMagRest[0], kMagRest[1], kMagRest[2]}};
    for (const std::string& stem : {dir + "\\mesh_15012_0_", dir + "\\gamemesh\\asval_1p_mesh\\mesh_15012_0_"}) {
        Mesh m = LoadMesh(stem, kBody, kBodyStart, rest, 4);
        if (m.ok) {
            from = stem;
            return m;
        }
    }
    return Mesh{};
}
const char* kMakeBody = "weapon.txt \"dump 15012 0\" with the AS Val in hand, or gamesounds --mesh weapons/asval/asval_1p_mesh --out <build>\\gamemesh\\asval_1p_mesh";

// ---------------------------------------------------------------- the recordings

// Every record of a recording, a frame (its records in a row with one frame number) at a time. False: not there.
bool ForFrames(const std::string& path, const std::function<void(const std::vector<dimagloves::Record>&)>& each) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    std::vector<dimagloves::Record> frame;
    dimagloves::Record r;
    while (dimagloves::Read(f, r)) {
        if (!frame.empty() && frame.front().head[1] != r.head[1]) {
            each(frame);
            frame.clear();
        }
        frame.push_back(r);
    }
    if (!frame.empty())
        each(frame);
    std::fclose(f);
    return true;
}
const dimagloves::Record* First(const std::vector<dimagloves::Record>& frame, int count, int start, int bones) {
    for (const dimagloves::Record& r : frame)
        if (r.head[0] == count && r.head[3] == start && r.head[7] >= bones)
            return &r;
    return nullptr;
}
const char* kMakeRecordings = "the main session's allrec over the AS Val's reloads in Comrades (docs/research/as-val.md: the recordings, 2026-12-09)";

// ---------------------------------------------------------------- A1: draws and palettes

std::vector<int> SkeletonLine(const std::string& dumpText) {
    std::vector<int> out;
    std::istringstream words(dumpText);
    std::string w;
    while (words >> w)
        if (w == "skeleton") {
            int n = 0, b = 0;
            words >> n;
            for (int i = 0; i < n && words >> b; ++i)
                out.push_back(b);
        }
    return out;
}

void A1(const std::string& dir) {
    using namespace asvalrows;
    // The game files' palettes: their skeleton's bones, in each draw's order (4 Wep_Slide, 1 Wep_Root, 3 Wep_Trigger, 7 Wep_Mag, 8 Wep_Mag_Ammo).
    const std::string files = dir + "\\gamemesh\\asval_1p_mesh\\";
    const std::vector<int> body = SkeletonLine(ReadFile(files + "mesh_15012_0_dump.txt")), rounds = SkeletonLine(ReadFile(files + "mesh_312_15012_dump.txt")),
                           irons = SkeletonLine(ReadFile(files + "mesh_126_15324_dump.txt")), depth = SkeletonLine(ReadFile(files + "mesh_15450_15450_dump.txt"));
    if (body.empty() || rounds.empty() || irons.empty() || depth.empty()) {
        Skip("A1", "no skeleton lines in " + files + " (gamesounds --mesh weapons/asval/asval_1p_mesh --out " + files + ")");
    } else {
        const bool bodyOk = body == std::vector<int>{4, 1, 3, 7};
        const bool roundsOk = rounds.size() == 1 && rounds[0] == 8;
        const bool ironsOk = irons.size() == 1 && irons[0] == body[kFrameBone];
        const bool depthOk = depth.size() == 5 && std::equal(body.begin(), body.end(), depth.begin()) && depth[kDepthRounds] == rounds[0];
        char what[400];
        std::snprintf(what, sizeof(what), "the game files' palettes: the body's Wep_Slide, Wep_Root, Wep_Trigger, Wep_Mag (bones %d %d %d %d) %d; the rounds' Wep_Mag_Ammo %d; "
                                          "the irons' the frame %d; the depth pass the body's four and the rounds' (its %d) %d",
                      kSlideBone, kFrameBone, kTriggerBone, kMagBone, bodyOk, roundsOk, ironsOk, kDepthRounds, depthOk);
        Check(bodyOk && roundsOk && ironsOk && depthOk, "A1", what);
    }
    struct Recording {
        const char* name;
        double sinks[2][2];  // s: the game's own reloads, where the rounds sink into the magazine (a little wider than measured)
    };
    const Recording recordings[] = {{"ASVal_partial", {{4.28, 5.35}, {-1.0, -1.0}}}, {"ASVal_empty", {{2.95, 3.80}, {6.95, 7.75}}}};
    for (const Recording& rec : recordings) {
        long frames = 0, depthFrames = 0, ironFrames = 0, roundsFrames = 0, roundsOff = 0;
        float depthWorst = 0.0f, ironsWorst = 0.0f, roundsOffMost = 0.0f, roundsSinkMost = 0.0f, restWorst = -1.0f, restTurn = 0.0f;
        const bool read = ForFrames(dir + "\\survey\\" + rec.name + ".bin", [&](const std::vector<dimagloves::Record>& frame) {
            const dimagloves::Record* b = First(frame, kBody, kBodyStart, 4);
            if (!b)
                return;
            ++frames;
            const dimagloves::Record* r = First(frame, kRoundsCount, kRoundsStart, 1);
            for (const dimagloves::Record& d : frame)
                if (d.head[0] == static_cast<int32_t>(kDepth) && d.head[3] == static_cast<int32_t>(kDepth) && d.head[7] > kDepthRounds) {
                    ++depthFrames;
                    for (int i = 0; i < 4; ++i)
                        depthWorst = std::max(depthWorst, Apart12(BoneOf(d, i), BoneOf(*b, i)));
                    if (r)
                        depthWorst = std::max(depthWorst, Apart12(BoneOf(d, kDepthRounds), BoneOf(*r, 0)));
                }
            for (const dimagloves::Record& d : frame)
                if (d.head[0] == static_cast<int32_t>(kIronsCount) && d.head[3] == static_cast<int32_t>(kIronsStart) && d.head[7] >= 1) {
                    ++ironFrames;
                    ironsWorst = std::max(ironsWorst, Apart12(BoneOf(d, 0), BoneOf(*b, kFrameBone)));
                }
            if (restWorst < 0.0f) {
                // The first frame: its bones at rest on the frame, as the rows have them.
                restWorst = 0.0f;
                const std::pair<int, const float*> rests[] = {{kSlideBone, kSlideRest}, {kTriggerBone, kTriggerRest}, {kMagBone, kMagRest}};
                for (const auto& [bone, at] : rests) {
                    float on[12];
                    Relative(BoneOf(*b, kFrameBone), BoneOf(*b, bone), on);
                    const float t[3] = {on[3], on[7], on[11]};
                    restWorst = std::max(restWorst, Distance(t, at));
                    restTurn = std::max(restTurn, TurnOf(on));
                }
            }
            if (r) {
                ++roundsFrames;
                float on[12];
                Relative(BoneOf(*b, kMagBone), BoneOf(*r, 0), on);
                const float zero[3] = {};
                const float t[3] = {on[3], on[7], on[11]};
                const float off = std::max(Distance(t, zero), TurnOf(on) * 0.1f);  // (a turn as the move it gives 10 cm out)
                const double s = b->head[6] / 1000.0;
                const bool sinking = (s >= rec.sinks[0][0] && s <= rec.sinks[0][1]) || (s >= rec.sinks[1][0] && s <= rec.sinks[1][1]);
                if (sinking)
                    roundsSinkMost = std::max(roundsSinkMost, off);
                else {
                    roundsOffMost = std::max(roundsOffMost, off);
                    roundsOff += off > 0.001f;
                }
            }
        });
        if (!read) {
            Skip("A1", std::string("no build\\survey\\") + rec.name + ".bin (" + kMakeRecordings + ")");
            continue;
        }
        char what[700];
        std::snprintf(what, sizeof(what), "%s: %ld frames; the depth pass the body's bones and the rounds' in %ld of them (the most off %.6f); the irons' bone the frame's in %ld "
                                          "(%.6f); the first frame's slide, trigger and magazine at the rows' rests (%.2f mm off, turned %.3f degrees); the rounds on the "
                                          "magazine in %ld frames: outside the game's own reloads %ld over 1 mm (the most %.2f mm), in them sunk %.1f mm at most",
                      rec.name, frames, depthFrames, depthWorst, ironFrames, ironsWorst, restWorst * 1000.0f, restTurn / kDegree, roundsFrames, roundsOff,
                      roundsOffMost * 1000.0f, roundsSinkMost * 1000.0f);
        Check(frames > 500 && depthFrames >= frames && depthWorst < 1e-4f && ironFrames >= frames && ironsWorst < 1e-4f && restWorst >= 0.0f &&
                  restWorst < 0.0005f && restTurn < 0.1f * kDegree && roundsFrames >= frames && roundsOff == 0 && roundsSinkMost < 0.025f,
              "A1", what);
    }
}

// ---------------------------------------------------------------- A2: the magazine

void A2Mesh(const std::string& dir) {
    using namespace asvalrows;
    std::string from;
    const Mesh m = LoadBody(dir, from);
    if (!m.ok) {
        Skip("A2", std::string("no AS Val body dump in ") + dir + " (" + kMakeBody + ")");
        return;
    }
    // Its own box: Wep_Mag's vertices less its rest.
    const Box own = BoxOf(m, [](const float*, int b) { return b == kMagBone; });
    bool box = own.n > 100;
    for (int i = 0; i < 3; ++i)
        box = box && Near(own.lo[i] - kMagRest[i], kBoxMin[i], 0.0001f) && Near(own.hi[i] - kMagRest[i], kBoxMax[i], 0.0001f);
    const float middleX = (own.lo[0] + own.hi[0]) * 0.5f, bottom = own.lo[1];
    // Its top: the highest, over the top's middle.
    const Box tops = BoxOf(m, [&](const float* q, int b) { return b == kMagBone && q[1] > own.hi[1] - 0.001f; });
    const bool top = Near(kTop[1], own.hi[1], 0.0001f) && Near(kTop[2], (tops.lo[2] + tops.hi[2]) * 0.5f, 0.001f) && Near(kTop[0], middleX, 0.001f);
    // The grab: half way down what hangs under the receiver (its back edge's top, kBack[0]), the middle of its slice there.
    const float grabY = (kBack[0][0] + bottom) * 0.5f;
    float gz0 = 0, gz1 = 0;
    const bool grabSlice = SliceY(m, kMagBone, grabY, middleX, 1.0f, gz0, gz1);
    const bool grab = grabSlice && Near(kGrab[1], grabY, 0.001f) && Near(kGrab[2], (gz0 + gz1) * 0.5f, 0.001f) && kGrab[0] == kTop[0];
    // Its back edges: its slices', x within 4 mm of its middle.
    bool back = true;
    float backOff = 0.0f;
    for (int i = 0; i < 3; ++i) {
        float z0 = 0, z1 = 0;
        back = back && SliceY(m, kMagBone, kBack[i][0], middleX, 0.004f, z0, z1);
        backOff = std::max(backOff, std::fabs(z0 - kBack[i][1]));
    }
    back = back && backOff < 0.001f && kBack[2][0] - bottom < 0.005f && kBack[2][0] > bottom;
    // The release: the paddle behind the well (the frame's vertices there), behind the magazine's back edge at its height, within 6 mm of it.
    const Box paddle = BoxOf(m, [](const float* q, int b) {
        return b == kFrameBone && std::fabs(q[0]) < 0.016f && q[1] > -0.06f && q[1] < -0.028f && q[2] > 0.35f && q[2] < 0.38f;
    });
    float pz0 = 0, pz1 = 0;
    const bool behind = SliceY(m, kMagBone, kRelease[1], middleX, 0.004f, pz0, pz1) && kRelease[2] < pz0 && pz0 - kRelease[2] < 0.006f;
    const bool release = paddle.n > 20 && kRelease[1] > paddle.lo[1] && kRelease[1] < paddle.hi[1] && kRelease[2] > paddle.lo[2] && kRelease[2] < paddle.hi[2] &&
                         std::fabs(kRelease[0]) < paddle.hi[0] && paddle.hi[0] - paddle.lo[0] > 0.025f && behind;
    // The hook: within 4 mm of the top's front corner (the most forward of its top 8 mm).
    float corner[3] = {0, 0, -1e9f};
    for (size_t v = 0; v < m.bone.size(); ++v) {
        const float* q = P(m, static_cast<uint32_t>(v));
        if (m.bone[v] == kMagBone && q[1] > own.hi[1] - 0.008f && q[2] > corner[2])
            std::memcpy(corner, q, sizeof(corner));
    }
    const float hookOff = std::hypot(kHook[1] - corner[1], kHook[2] - corner[2]);
    const bool hook = hookOff < 0.004f && kHook[0] == 0.0f;
    // The mouth: the well's lowest lip (the frame's vertices at z 0.44 to 0.46, within 2 cm of x 0, under the receiver's top), the top dropped by the
    // mouth clearing it, within 2 mm.
    const Box lip = BoxOf(m, [](const float* q, int b) { return b == kFrameBone && q[2] >= 0.44f && q[2] <= 0.46f && std::fabs(q[0]) < 0.02f && q[1] > -0.04f && q[1] < 0.0f; });
    const float dropped = kTop[1] + kMouth;
    const bool mouth = lip.n > 0 && Near(lip.lo[1], kLowestLip, 0.0002f) && dropped < lip.lo[1] && lip.lo[1] - dropped < 0.002f;
    char what[900];
    std::snprintf(what, sizeof(what), "(%s) its box Wep_Mag's %d; its top (y %.4f) over its top's middle (z %.4f) %d; the grab at y %.4f, its slice z %.4f..%.4f %d; "
                                      "its back edges %d (%.2f mm at most); the release in the paddle (x %.4f..%.4f y %.4f..%.4f z %.4f..%.4f), %.1f mm behind the "
                                      "magazine %d; the hook %.1f mm from the top's front corner (%.4f %.4f %.4f) %d; the top dropped by the mouth at %.4f, the lip "
                                      "%.4f %d",
                  from.c_str(), box, own.hi[1], (tops.lo[2] + tops.hi[2]) * 0.5f, top, grabY, gz0, gz1, grab, back, backOff * 1000.0f, paddle.lo[0],
                  paddle.hi[0], paddle.lo[1], paddle.hi[1], paddle.lo[2], paddle.hi[2], (pz0 - kRelease[2]) * 1000.0f, release, hookOff * 1000.0f,
                  corner[0], corner[1], corner[2], hook, dropped, lip.lo[1], mouth);
    Check(box && top && grab && back && release && hook && mouth, "A2", what);
}

void A2Hooked(const std::string& dir) {
    using namespace asvalrows;
    struct Window {
        const char* name;
        double from, to;
        bool pivot;  // the empty reload's: its hook the pivot (Rock to 2 mm); the tactical: between Rock and HookedAt
    };
    const Window windows[] = {{"ASVal_empty", 4.10, 4.24, true}, {"ASVal_partial", 5.30, 5.45, false}, {"ASVal_empty", 7.95, 8.10, false}};
    float topOwn[3];
    for (int i = 0; i < 3; ++i)
        topOwn[i] = kTop[i] - kMagRest[i];
    for (const Window& w : windows) {
        int seen = 0, inside = 0;
        float worstRock = 0.0f, lowest = 0.0f, highest = -1.0f, worstZ = 0.0f;
        const bool read = ForFrames(dir + "\\survey\\" + w.name + ".bin", [&](const std::vector<dimagloves::Record>& frame) {
            const dimagloves::Record* b = First(frame, kBody, kBodyStart, 4);
            if (!b || b->head[6] < w.from * 1000.0 || b->head[6] > w.to * 1000.0)
                return;
            float on[12];
            Relative(BoneOf(*b, kFrameBone), BoneOf(*b, kMagBone), on);
            // About x, bottom forward. On the hook: 30 degrees and more (the empty reload's magazine sits at 30.5 to 30.6 for 80 ms; the frame before, at
            // 29.6, is still swinging onto the hook, its top 3.6 mm off Rock's), the tactical ones' peak 31.6.
            const float turn = std::atan2(-on[9], on[5]);
            if (turn < 30.0f * kDegree || turn > 31.6f * kDegree)
                return;
            ++seen;
            float top[3], rock[3], hooked[3];
            Apply(on, topOwn, top);
            RockPoint(kMag, turn, kTop, rock);
            HookedPoint(kMag, turn / kMag.rockIn, kTop, hooked);
            worstRock = std::max(worstRock, std::hypot(top[1] - rock[1], top[2] - rock[2]));
            const float below = rock[1] - top[1];  // how far under Rock's
            lowest = std::max(lowest, below);
            highest = highest < 0.0f ? below : std::min(highest, below);
            worstZ = std::max(worstZ, std::fabs(top[2] - rock[2]));
            inside += top[1] <= rock[1] + 0.003f && top[1] >= hooked[1] - 0.003f && std::fabs(top[2] - rock[2]) < 0.006f;
        });
        if (!read) {
            Skip("A2", std::string("no build\\survey\\") + w.name + ".bin (" + kMakeRecordings + ")");
            continue;
        }
        char what[500];
        if (w.pivot) {
            std::snprintf(what, sizeof(what), "%s %.2f to %.2f s, the fresh one on the hook (%d frames turned 30 to 31.6 degrees): its top where Rock about the hook "
                                              "puts it, %.1f mm at most (the empty reload's: the hook its pivot)",
                          w.name, w.from, w.to, seen, worstRock * 1000.0f);
            Check(seen >= 3 && worstRock < 0.002f, "A2", what);
        } else {
            std::snprintf(what, sizeof(what), "%s %.2f to %.2f s, a tactical reload's fresh one hooked (%d frames turned 30 to 31.6 degrees): %.1f to %.1f mm under "
                                              "Rock's top (z within %.1f mm), %d of them between Rock and HookedAt (its mouth's %.0f mm drop) to 3 mm",
                          w.name, w.from, w.to, seen, highest * 1000.0f, lowest * 1000.0f, worstZ * 1000.0f, inside, -kMouth * 1000.0f);
            Check(seen >= 3 && inside == seen, "A2", what);
        }
    }
}

// ---------------------------------------------------------------- A3: the bolt handle

void A3(const std::string& dir) {
    using namespace asvalrows;
    std::string from;
    const Mesh m = LoadBody(dir, from);
    if (!m.ok) {
        Skip("A3", std::string("no AS Val body dump in ") + dir + " (" + kMakeBody + ")");
    } else {
        const Box knob = BoxOf(m, [](const float* q, int b) { return b == kSlideBone && q[0] < -0.026f; });
        bool middle = knob.n > 10;
        for (int i = 0; i < 3; ++i)
            middle = middle && Near(kKnob[i], (knob.lo[i] + knob.hi[i]) * 0.5f, 0.0005f);
        char what[300];
        std::snprintf(what, sizeof(what), "the knob (%.4f %.4f %.4f) the middle of the slide's knob vertices (x %.4f..%.4f y %.4f..%.4f z %.4f..%.4f, %d), on the right %d",
                      kKnob[0], kKnob[1], kKnob[2], knob.lo[0], knob.hi[0], knob.lo[1], knob.hi[1], knob.lo[2], knob.hi[2], knob.n, kKnob[0] < -0.02f);
        Check(middle && kKnob[0] < -0.02f, "A3", what);
    }
    // Its own empty reload: the slide's way.
    for (const char* name : {"ASVal_empty", "ASVal_partial"}) {
        const bool empty = std::strcmp(name, "ASVal_empty") == 0;
        bool haveRest = false;
        float rest[12] = {};
        float deepest = 0.0f, sideways = 0.0f, turned = 0.0f, beforeOff = 0.0f;
        double fullFrom = -1.0, fullTo = -1.0, homeAt = -1.0, offFrom = -1.0;
        const bool read = ForFrames(dir + "\\survey\\" + name + ".bin", [&](const std::vector<dimagloves::Record>& frame) {
            const dimagloves::Record* b = First(frame, kBody, kBodyStart, 4);
            if (!b)
                return;
            float on[12];
            Relative(BoneOf(*b, kFrameBone), BoneOf(*b, kSlideBone), on);
            if (!haveRest) {
                std::memcpy(rest, on, sizeof(rest));
                haveRest = true;
            }
            const double s = b->head[6] / 1000.0;
            const float back = rest[11] - on[11];
            deepest = std::max(deepest, back);
            sideways = std::max({sideways, std::fabs(on[3] - rest[3]), std::fabs(on[7] - rest[7])});
            turned = std::max(turned, TurnBetween(on, rest));
            if (s < kPullFrom - 0.001)
                beforeOff = std::max(beforeOff, std::fabs(back));
            if (std::fabs(back) > 0.001f && offFrom < 0.0)
                offFrom = s;
            if (back > kHandleTravel - 0.001f) {
                if (fullFrom < 0.0)
                    fullFrom = s;
                fullTo = s;
            } else if (fullTo >= 0.0 && homeAt < 0.0 && std::fabs(back) < 0.001f) {
                homeAt = s;
            }
        });
        if (!read) {
            Skip("A3", std::string("no build\\survey\\") + name + ".bin (" + kMakeRecordings + ")");
            continue;
        }
        const float restAt[3] = {rest[3], rest[7], rest[11]};
        char what[600];
        if (empty) {
            std::snprintf(what, sizeof(what), "%s: the slide at rest (%.2f mm off the row's) till %.3f s (%.2f mm at most: no bolt catch), drawn %.2f cm (the row's %.2f), "
                                              "x and y within %.3f mm, turned %.3f degrees at most; at full travel %.3f to %.3f s (the rows: by %.3f, till %.3f), "
                                              "home %.3f s (by %.3f)",
                          name, Distance(restAt, kSlideRest) * 1000.0f, offFrom, beforeOff * 1000.0f, deepest * 100.0f, kHandleTravel * 100.0f, sideways * 1000.0f,
                          turned / kDegree, fullFrom, fullTo, kPullTo, kLetGo, homeAt, kHome);
            Check(Distance(restAt, kSlideRest) < 0.0001f && beforeOff < 0.0005f && Near(static_cast<float>(offFrom), static_cast<float>(kPullFrom), 0.017f) &&
                      Near(deepest, kHandleTravel, 0.001f) && sideways < 0.0001f && turned < 0.1f * kDegree && fullFrom >= kPullFrom && fullFrom <= kPullTo &&
                      Near(static_cast<float>(fullTo), static_cast<float>(kLetGo), 0.017f) && homeAt > kLetGo && homeAt <= kHome + 0.001,
                  "A3", what);
        } else {
            std::snprintf(what, sizeof(what), "%s (a tactical reload): the slide never off its rest (%.2f mm at most, turned %.3f degrees)", name, std::fabs(deepest) * 1000.0f,
                          turned / kDegree);
            Check(std::fabs(deepest) < 0.0005f && fullFrom < 0.0 && turned < 0.1f * kDegree, "A3", what);
        }
    }
}

// ---------------------------------------------------------------- A4: the palms

// skin.cpp's palm points in the gloves' bind space (kRightPalm on the right hand's root, kLeftPalm on the left palm: A7 holds this copy to it).
constexpr float kRightPalmPoint[3] = {-0.505f, 1.129f, 0.150f};
constexpr float kLeftPalmPoint[3] = {0.537f, 1.098f, 0.207f};
constexpr int kDimaRightRoot = 7, kDimaLeftPalm = 4;  // Dima's gloves' entries (dimaarms::kGlovesBones: 122 and 50)

void A4(const std::string& dir) {
    using namespace asvalrows;
    const bool entries = dimaarms::kGlovesBones[kDimaRightRoot] == 122 && dimaarms::kGlovesBones[kDimaLeftPalm] == 50;
    struct Stretch {
        const char* name;
        double from, to;
    };
    const Stretch stretches[] = {{"ASVal_partial", 0.0, 1.7}, {"ASVal_partial", 6.5, 11.0}, {"ASVal_empty", 0.0, 1.7}, {"ASVal_empty", 9.25, 15.984}};
    for (const Stretch& st : stretches) {
        double sum[2][3] = {};
        long n = 0;
        const bool read = ForFrames(dir + "\\survey\\" + st.name + ".bin", [&](const std::vector<dimagloves::Record>& frame) {
            const dimagloves::Record* b = First(frame, kBody, kBodyStart, 4);
            const dimagloves::Record* g = First(frame, 9684, 6759, 8);
            if (!b || !g || g->head[6] < st.from * 1000.0 || g->head[6] > st.to * 1000.0)
                return;
            float at[3], palm[2][3];
            Apply(BoneOf(*g, kDimaRightRoot), kRightPalmPoint, at);
            InverseApply(BoneOf(*b, kFrameBone), at, palm[0]);
            Apply(BoneOf(*g, kDimaLeftPalm), kLeftPalmPoint, at);
            InverseApply(BoneOf(*b, kFrameBone), at, palm[1]);
            for (int h = 0; h < 2; ++h)
                for (int i = 0; i < 3; ++i)
                    sum[h][i] += palm[h][i];
            ++n;
        });
        if (!read) {
            Skip("A4", std::string("no build\\survey\\") + st.name + ".bin (" + kMakeRecordings + ")");
            continue;
        }
        float mean[2][3] = {};
        for (int h = 0; h < 2; ++h)
            for (int i = 0; i < 3; ++i)
                mean[h][i] = n ? static_cast<float>(sum[h][i] / n) : 0.0f;
        const float dr = Distance(mean[0], kRightPalm), dl = Distance(mean[1], kLeftPalm);
        char what[400];
        std::snprintf(what, sizeof(what), "%s %.2f to %.2f s (%ld frames), the game's palms on the frame: right (%.4f %.4f %.4f) %.2f mm off the row's, left (%.4f %.4f %.4f) "
                                          "%.2f mm; Dima's entries 7 and 4 bones 122 and 50 %d",
                      st.name, st.from, st.to, n, mean[0][0], mean[0][1], mean[0][2], dr * 1000.0f, mean[1][0], mean[1][1], mean[1][2], dl * 1000.0f, entries);
        Check(n > 100 && dr < 0.0005f && dl < 0.0005f && entries, "A4", what);
    }
}

// ---------------------------------------------------------------- A5: the eye

// "15012: the view in its bone <b>: eye (x y z), forward (x y z), the game's FOV f" from the zoomed survey.
bool ViewLine(const std::string& text, int bone, float* eye, float* forward, float& fov) {
    char head[64];
    std::snprintf(head, sizeof(head), "15012: the view in its bone %d: eye (", bone);
    const size_t at = text.find(head);
    if (at == std::string::npos)
        return false;
    return std::sscanf(text.c_str() + at + std::strlen(head), "%f %f %f), forward (%f %f %f), the game's FOV %f", &eye[0], &eye[1], &eye[2], &forward[0],
                       &forward[1], &forward[2], &fov) == 7;
}

void A5(const std::string& dir) {
    using namespace asvalrows;
    const std::string text = ReadFile(dir + "\\survey\\ASVal_zoom_all.txt");
    float eye[3], forward[3], fov = 0.0f;
    if (text.empty() || !ViewLine(text, kFrameBone, eye, forward, fov)) {
        Skip("A5", std::string("no zoomed line in build\\survey\\ASVal_zoom_all.txt (the main session's drawscan 40, zoomed, in Comrades)"));
    } else {
        bool line = Near(eye[0], kZoomedEye[0], 0.0005f) && Near(eye[1], kZoomedEye[1], 0.0005f) && Near(eye[2], kZoomedEye[2], 0.0005f) &&
                    Near(fov, 40.0f, 0.01f);
        for (int i = 0; i < 3; ++i)
            line = line && Near(forward[i], kZoomedForward[i], 0.0005f);
        // The same line in the slide's, the trigger's and the magazine's bones: the frame's less each one's rest.
        float worst = 0.0f;
        bool others = true;
        const std::pair<int, const float*> rests[] = {{kSlideBone, kSlideRest}, {kTriggerBone, kTriggerRest}, {kMagBone, kMagRest}};
        for (const auto& [bone, at] : rests) {
            float e[3], f[3], v = 0.0f;
            others = others && ViewLine(text, bone, e, f, v);
            for (int i = 0; i < 3 && others; ++i)
                worst = std::max(worst, std::fabs(e[i] - (kZoomedEye[i] - at[i])));
        }
        char what[400];
        std::snprintf(what, sizeof(what), "the zoomed line in bone 1: eye (%.3f %.3f %.3f), forward (%.4f %.4f %.4f), FOV %.2f: the rows' %d; in bones 0, 2 and 3 the "
                                          "frame's less their rests, %.2f mm at most %d",
                      eye[0], eye[1], eye[2], forward[0], forward[1], forward[2], fov, line, worst * 1000.0f, others && worst < 0.001f);
        Check(line && others && worst < 0.001f, "A5", what);
    }
    // The Kobra's glass at its socket.
    const Mesh glass = LoadMesh(dir + "\\gamemesh\\kobra_1p_mesh\\mesh_210_0_", 210, 0, &kKobraSocket, 1);
    if (!glass.ok) {
        Skip("A5", "no Kobra glass in " + dir + "\\gamemesh\\kobra_1p_mesh (gamesounds --mesh weapons/accessories/kobra/kobra_1p_mesh --out <build>\\gamemesh\\kobra_1p_mesh)");
        return;
    }
    const Box g = BoxOf(glass, [](const float*, int) { return true; });
    const float z = (g.lo[2] + g.hi[2]) * 0.5f, y = (g.lo[1] + g.hi[1]) * 0.5f;
    char what[300];
    std::snprintf(what, sizeof(what), "the Kobra's glass at its socket: z %.4f..%.4f (the row's %.4f), y %.4f..%.4f, its middle %.4f (the row's %.4f), the eye's height %.4f",
                  g.lo[2], g.hi[2], kKobraGlassZ, g.lo[1], g.hi[1], y, kKobraGlassY, kZoomedEye[1]);
    Check(Near(z, kKobraGlassZ, 0.0005f) && Near(y, kKobraGlassY, 0.0005f) && Near(kZoomedEye[1], y, 0.0005f) && g.hi[2] - g.lo[2] < 0.002f, "A5", what);
}

// ---------------------------------------------------------------- A6: the muzzle and the port

void A6(const std::string& dir) {
    using namespace asvalrows;
    std::string from;
    const Mesh m = LoadBody(dir, from);
    if (!m.ok) {
        Skip("A6", std::string("no AS Val body dump in ") + dir + " (" + kMakeBody + ")");
        return;
    }
    const Box frame = BoxOf(m, [](const float*, int b) { return b == kFrameBone; });
    const Box face = BoxOf(m, [&](const float* q, int b) { return b == kFrameBone && q[2] > frame.hi[2] - 0.003f; });
    const Box slide = BoxOf(m, [](const float*, int b) { return b == kSlideBone; });
    const bool muzzle = Near(kMuzzle[2], frame.hi[2], 0.0005f) && Near(kMuzzle[1], (face.lo[1] + face.hi[1]) * 0.5f, 0.0005f) &&
                        Near(kMuzzle[0], (face.lo[0] + face.hi[0]) * 0.5f, 0.001f) && kDataFlash[2] < kMuzzle[2] && kDataFlash[1] == kMuzzle[1];
    const bool port = kPort[2] > slide.lo[2] && kPort[2] < slide.hi[2] && kPort[0] < 0.0f && kPort[0] == -0.008f && kPort[1] == 0.028f && kPort[2] == 0.40f;
    char what[400];
    std::snprintf(what, sizeof(what), "the muzzle (%.3f %.3f %.3f) the suppressor's front face (z %.4f, y %.4f..%.4f), the data's flash %.1f cm inside it %d; the port at z %.2f on "
                                      "the slide's span (%.4f..%.4f), on the right %d",
                  kMuzzle[0], kMuzzle[1], kMuzzle[2], frame.hi[2], face.lo[1], face.hi[1], (kMuzzle[2] - kDataFlash[2]) * 100.0f, muzzle, kPort[2], slide.lo[2],
                  slide.hi[2], port);
    Check(muzzle && port, "A6", what);
}

// ---------------------------------------------------------------- A7, A8: the sources

void A7(const std::string& src) {
    const std::string skin = ReadText(src + "\\skin.cpp");
    if (skin.empty()) {
        Skip("A7", "no " + src + "\\skin.cpp");
        return;
    }
    const bool row = Has(skin, "#include \"asvalrows.h\"") &&
                     Has(skin, "{asvalrows::kBody, asvalrows::kFrameBone, asvalrows::kUp, {asvalrows::kSights[0], asvalrows::kSights[1], asvalrows::kSights[2]},") &&
                     Has(skin, "&kAsValBones, asvalrows::kDepth, asvalrows::kSpreadRow,") &&
                     Has(skin, "asvalrows::kShape, asvalrows::kBodyStart, -1, 0, asvalrows::kRight, !asvalrows::kPalmsMeasured, !asvalrows::kEyeMeasured, kOptInAsVal,") &&
                     Has(skin, "     !asvalrows::kReloadMeasured},");
    const bool bones = Has(skin, "constexpr HeldMagBones kAsValBones{.gun = &asvalrows::kMag, .colour = asvalrows::kMagBone, .spareColour = -1,") &&
                       Has(skin, ".rounds = 0, .depth = {asvalrows::kMagBone, asvalrows::kDepthRounds},") && Has(skin, ".spareDepth = -1, .lever = asvalrows::kSlideBone,");
    // Its default in one place (the review of 2026-12-09: the way back named the flag and its reset, not the read's own default, so a weapon.txt with no
    // "asval" line turned the gun on again): asvalrows::kOnByDefault where g_asVal starts, where it goes back with no weapon.txt, and what a read with
    // no line takes; none of them a bare true, false, 1 or 0; its change line saying "the default" by it.
    const bool byDefault = Has(skin, "std::atomic<bool> g_asVal{asvalrows::kOnByDefault};") &&
                           Has(skin, "g_asVal.store(asvalrows::kOnByDefault, std::memory_order_relaxed);") &&
                           Has(skin, "    int asval = asvalrows::kOnByDefault ? 1 : 0;") && !Has(skin, "g_asVal{true}") && !Has(skin, "g_asVal{false}") &&
                           !Has(skin, "g_asVal.store(true") && !Has(skin, "g_asVal.store(false") && !Has(skin, "int asval = 1;") && !Has(skin, "int asval = 0;") &&
                           Has(skin, "(asval != 0) == asvalrows::kOnByDefault ? (asval ? \", the default\" : \", or no line: the default\") : \"\";");
    const bool word = byDefault && Has(skin, "if (const char* av = weaponwords::WordAt(line, \"asval\")) {") &&
                      Has(skin, "if (g_asVal.exchange(asval != 0) != (asval != 0)) {") &&
                      Has(skin, "Log(\"Held gun: the AS Val held and worked by the mod (weapon.txt asval 1%s: its hold,") &&
                      Has(skin, "Log(\"Held gun: the AS Val the game's own, as before it (its hold and its reload: weapon.txt asval 0%s)\", byDefault);");
    const bool optIn = Has(skin, "constexpr int kOptInAsVal = 6;") && Has(skin, "case kOptInAsVal:\n        return g_asVal.load(std::memory_order_relaxed);") &&
                       Has(skin, "asval += k.optIn == kOptInAsVal;") && Has(skin, "if (asval != 1)") &&
                       Has(skin, "return pump == 1 && scarh == 1 && javelin == 1 && m320 == 1 && m98b == 1;");
    const bool spread = Has(skin, "asvalrows::kSpeed},  // the AS Val (asvalrows::kSpreadRow)") &&
                        (Has(skin, "m98brows::kSpreadRow + 1 == asvalrows::kSpreadRow && std::size(kGuns) == asvalrows::kSpreadRow + 1") ||
                         (Has(skin, "m98brows::kSpreadRow + 1 == asvalrows::kSpreadRow &&") &&
                          Has(skin, "asvalrows::kSpreadRow + 1 == f2000rows::kSpreadRow"))) &&  // (the street guns' rows after it, the F2000's first)
                        Has(skin, "v == asvalrows::kSpeed;") && Has(skin, "\"asvalrows.h's spread row is the AS Val's\"");
    const bool parts = Has(skin, "{asvalrows::kBody, asvalrows::kIronsCount, asvalrows::kIronsStart},") &&
                       Has(skin, "{asvalrows::kBody, asvalrows::kRailCount, asvalrows::kRailStart},") &&
                       Has(skin, "{asvalrows::kBody, asvalrows::kRailDepth, asvalrows::kRailDepth},");
    const bool eyes = Has(skin, "{asvalrows::kBody, asvalrows::kEyeZ, asvalrows::kRearZ},") && Has(skin, "static_assert(AsValEyeRow(), ");
    const bool palms = Has(skin, "constexpr float kRightPalm[3] = {-0.505f, 1.129f, 0.150f};") && Has(skin, "constexpr float kLeftPalm[3] = {0.537f, 1.098f, 0.207f};");
    const bool dropped = Has(skin, "Log(\"Held gun: its bullets' start at %p isn't there any more: not written\"");
    char what[600];
    std::snprintf(what, sizeof(what), "skin.cpp: its kHeldKinds row %d, its HeldMagBones %d, its default asvalrows::kOnByDefault (%s) in the flag, its reset, a read "
                                      "with no line and the change line, never a bare value %d, its word (WordAt, said) %d, opt-in 6 by KindOn, one row %d, its "
                                      "spread row after the M98B's and 333 m/s %d, kHeldParts' three rows %d, kHeldEyes' row %d, the palm points A4 copies %d, a "
                                      "held gun's dropped bullets' place said %d",
                  row, bones, asvalrows::kOnByDefault ? "on" : "off", byDefault, word, optIn, spread, parts, eyes, palms, dropped);
    Check(row && bones && word && optIn && spread && parts && eyes && palms && dropped, "A7", what);
}

void A8(const std::string& src) {
    using namespace asvalrows;
    const std::string tools = src + "\\..\\tools";
    // Its name and row; its collision shape's recipe; its body.
    const bool name = std::strcmp(gunprofile::NameOf("asval"), "AS Val") == 0 && gunprofile::RowOf("asval") == gunprofile::RowOf("m98b") + 1;
    const shaperecipes::Recipe* recipe = shaperecipes::Find("asval");
    const bool shape = recipe && recipe->frameBone == kFrameBone && std::strcmp(recipe->leaveOut, "0,3") == 0 && recipe->drawCount == 1 &&
                       recipe->draws[0].count == kBody && recipe->draws[0].start == kBodyStart && recipe->draws[0].ibBytes == kIndexBytes &&
                       recipe->draws[0].vbBytes == kVertexBytes && recipe->draws[0].bones == 4 && recipe->draws[0].restCount == 1 &&
                       recipe->draws[0].rest[0].bone == kTriggerBone && recipe->draws[0].rest[0].at[1] == kTriggerRest[1] &&
                       recipe->draws[0].rest[0].at[2] == kTriggerRest[2];
    const gunbodies::Body* body = gunbodies::For("asval");
    const bool fitted = body && body->spec && body->spec->capacity == 20 && body->spec->massRound == 0.023f && body->spec->massEmpty == 2.5f &&
                        Near(body->hullMin[0], kKnob[0] - 0.0023f, 0.0005f) && Near(body->hullMax[2], kMuzzle[2], 0.0005f) && body->spec->hullPoints > 8;
    // loose.cpp's magazine, casings.cpp's casing, the kick's rows.
    const std::string loose = ReadText(src + "\\loose.cpp"), casings = ReadText(src + "\\casings.cpp"), kick = ReadText(tools + "\\recoil\\kick.tsv"),
                      recoil = ReadText(src + "\\recoilguns.h"), sounds = ReadText(tools + "\\gamesounds.cpp"), speeds = ReadText(tools + "\\bulletspeedtest.cpp");
    if (loose.empty() || casings.empty() || kick.empty() || recoil.empty() || sounds.empty() || speeds.empty()) {
        Skip("A8", "the sources not all there (" + src + ", " + tools + ")");
        return;
    }
    char want[200];
    std::snprintf(want, sizeof(want), "{\"asval\", {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, 0.036f, 0.0032f, 0.12f, 0.023f, 20, 1.0f},", kBoxMin[0], kBoxMin[1],
                  kBoxMin[2], kBoxMax[0], kBoxMax[1], kBoxMax[2]);
    const bool magazine = Has(loose, want);
    const bool casing = Has(casings, "{\"asval\", casings::k545, {-0.008f, 0.028f, 0.40f},");
    const bool kicks = Has(kick, "AS Val\tweapons/asval/asval\tsmg\t15012\tasval\tphysics\t") &&
                       Has(recoil, "{\"AS Val\", \"weapons/asval/asval\", \"asval\", recoil::Kind::kSmg, 15012, 900.0f, 333.0f, 21, 1,");
    // gamesounds: its alias, its long wave, and its four cuts at asvalrows.h's times.
    bool cuts = Has(sounds, "{\"AS Val\", {\"asval\", \"as_val\"}},") && Has(sounds, "static const char* const kAsValLong = \"asval/asval_reload_long_wave\";");
    const struct {
        const char* part;
        double from, to;
    } clips[] = {{"mag_out", kMagOutFrom, kMagOutTo}, {"mag_in", kMagInFrom, kMagInTo}, {"lever", kLeverFrom, kLeverTo}, {"bolt", kBoltFrom, kBoltTo}};
    for (const auto& c : clips) {
        std::snprintf(want, sizeof(want), "{\"%s\", \"asval\", kAsValLong, %.3f, %.3f, ", c.part, c.from, c.to);
        cuts = cuts && Has(sounds, want);
    }
    const bool speed = Has(speeds, ", 333};  // (333 the AS Val's: asvalrows.h)");
    char what[500];
    std::snprintf(what, sizeof(what), "its name \"AS Val\" after the M98B's %d; its shape's recipe (frame 1, the slide and the magazine left out, the buffer's sizes, its trigger's "
                                      "rest) %d; its body (20 rounds of 23 g, 2.5 kg, its hull the knob to the muzzle) %d; loose.cpp's magazine %d; casings.cpp's casing "
                                      "%d; kick.tsv's and recoilguns.h's rows %d; gamesounds' alias, wave and four cuts %d; bulletspeedtest's 333 %d",
                  name, shape, fitted, magazine, casing, kicks, cuts, speed);
    Check(name && shape && fitted && magazine && casing && kicks && cuts && speed, "A8", what);
}

// ---------------------------------------------------------------- A9: the Marines' gloves' records made from Dima's

void A9(const std::string& dir) {
    for (const char* name : {"ASVal_partial", "ASVal_empty"}) {
        const std::string path = dir + "\\survey\\" + name + ".bin";
        FILE* f = nullptr;
        if (fopen_s(&f, path.c_str(), "rb") || !f) {
            Skip("A9", "no build\\survey\\" + std::string(name) + ".bin (" + kMakeRecordings + ")");
            continue;
        }
        long gloves = 0, wrongHead = 0, frames = 0, pairs = 0, pairsDiffer = 0;
        float palmsOff = 0.0f;
        const dimagloves::Counts n = dimagloves::Walk(f, [&](const std::vector<dimagloves::Record>& frame,
                                                             const std::vector<std::pair<size_t, dimagloves::Record>>& made) {
            ++frames;
            std::vector<const dimagloves::Record*> own, fingers;
            for (const dimagloves::Record& r : frame) {
                if (dimagloves::Is(r, dimagloves::kDimaGloves))
                    own.push_back(&r);
                if (dimagloves::Is(r, dimagloves::kDimaFingers))
                    fingers.push_back(&r);
            }
            gloves += static_cast<long>(own.size());
            // The two records of a frame: the same in every entry a vertex uses (his gloves' 0 to 41 less 21, his fingers' 0 to 28).
            for (size_t k = 1; k < own.size(); ++k, ++pairs) {
                float most = 0.0f;
                for (int e = 0; e < 42; ++e)
                    if (e != 21)
                        most = std::max(most, Apart12(BoneOf(*own[0], e), BoneOf(*own[k], e)));
                pairsDiffer += most > 0.0f;
            }
            for (size_t k = 1; k < fingers.size(); ++k, ++pairs) {
                float most = 0.0f;
                for (int e = 0; e < 29; ++e)
                    most = std::max(most, Apart12(BoneOf(*fingers[0], e), BoneOf(*fingers[k], e)));
                pairsDiffer += most > 0.0f;
            }
            for (const auto& [i, r] : made) {
                const dimagloves::Record& g = frame[i];
                wrongHead += !(r.head[0] == dimagloves::kMarineCount && r.head[3] == dimagloves::kMarineStart && r.head[7] == dimagloves::kMarineBones &&
                               r.head[1] == g.head[1] && r.head[2] == g.head[2] && r.head[6] == g.head[6] &&
                               r.bones.size() == static_cast<size_t>(dimagloves::kMarineBones) * 12);
                // skin.cpp's palms from the Marines' rows (the right's root its entry 37, the left palm its entry 1) against Dima's own entries 7 and 4.
                float a[3], b[3];
                Apply(BoneOf(r, 37), kRightPalmPoint, a);
                Apply(BoneOf(g, kDimaRightRoot), kRightPalmPoint, b);
                palmsOff = std::max(palmsOff, Distance(a, b));
                Apply(BoneOf(r, 1), kLeftPalmPoint, a);
                Apply(BoneOf(g, kDimaLeftPalm), kLeftPalmPoint, b);
                palmsOff = std::max(palmsOff, Distance(a, b));
            }
        });
        std::fclose(f);
        char what[500];
        std::snprintf(what, sizeof(what), "%s: %ld records, %ld frames; %ld gloves' records of Dima's, %ld Marines' gloves' records made (45 bones, the frame's head: %ld "
                                          "wrong), %d without; their palms Dima's own to %.4f mm; the records of a frame alike in every entry used: %ld of %ld pairs "
                                          "differ%s",
                      name, n.records, n.frames, gloves, n.made, wrongHead, n.missing, palmsOff * 1000.0f, pairsDiffer, pairs, n.cut ? "; its end cut short" : "");
        Check(gloves > 500 && n.made == gloves && n.missing == 0 && wrongHead == 0 && palmsOff < 0.00001f && pairsDiffer == 0 && pairs > 0 && !n.cut, "A9", what);
    }
}

// ---------------------------------------------------------------- A10: the fitted hand on the bolt handle from below, against the gun

// The left glove against a mesh as tools/magfit.cpp measures its fits (tools/m249test.cpp's w4 the same way): the gloves' dump (13755_15051), the palm
// without the cuff, each finger's three parts (each vertex on its main bone, less those by the joint before it, which a bend pinches in); the gun a
// distance field, metres to its surface, negative in it.
constexpr int8_t kGloveDepth[handpose::kBones] = {0, 0, 3, 3, 0, 0, 0, 1, 0, 1, 3, 1, 0, 1, 0, 3, 2, 2, 1, 2, 2, 2, 3};  // magfit.cpp's kDepth
struct Glove {
    bool read = false;
    std::vector<meshdump::GloveVertex> vertices;
    std::vector<int> palm;
    std::vector<int> part[5][4];  // [finger][1-3]
};
Glove LoadGloveParts(const std::string& dir) {
    Glove g;
    std::vector<int> tris;
    if (!meshdump::LoadGlove(dir, g.vertices, tris))
        return g;
    float joints[5][4][3];
    handpose::Joints(joints);
    for (size_t i = 0; i < g.vertices.size(); ++i) {
        const meshdump::GloveVertex& v = g.vertices[i];
        if (v.finger < -1)
            continue;
        int best = 0;
        for (int s = 1; s < 4; ++s)
            if (v.weight[s] > v.weight[best])
                best = s;
        const int b = v.bone[best];
        if (b < 0 || b >= handpose::kBones)
            continue;
        if (v.finger == -1 && b != 0 && b != 4 && b != 5)
            g.palm.push_back(static_cast<int>(i));
        const int f = v.finger, d = kGloveDepth[b];
        if (f >= 0 && d >= 1) {
            const float margin = d >= 2 ? Distance(joints[f][d - 1], joints[f][d]) * 0.35f : f == 0 ? 0.025f : 0.018f;
            if (Distance(v.pos, joints[f][d - 1]) > margin)
                g.part[f][d].push_back(static_cast<int>(i));
        }
    }
    g.read = !g.palm.empty();
    return g;
}
// A rigid 3x4's inverse.
void InvertRigid(const float* m, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        out[i * 4 + 3] = -(out[i * 4] * m[3] + out[i * 4 + 1] * m[7] + out[i * 4 + 2] * m[11]);
}
// A glove vertex posed by a hand's bones (from the gloves' bind space), then put on the gun by toGun (the bones' space onto the gun's frame).
void PoseVertex(const meshdump::GloveVertex& v, const float (*bones)[12], const float* toGun, float* out) {
    float sum[3] = {};
    for (int s = 0; s < 4; ++s) {
        if (v.weight[s] <= 0.0f || v.bone[s] < 0 || v.bone[s] >= handpose::kBones)
            continue;
        float p[3];
        Apply(bones[v.bone[s]], v.pos, p);
        for (int k = 0; k < 3; ++k)
            sum[k] += v.weight[s] * p[k];
    }
    Apply(toGun, sum, out);
}
struct Field {
    meshdump::Solid solid;
    std::vector<float> distance;
    float At(const float* p) const {  // metres to the mesh's surface, negative inside; off the grid, a lot
        int x, y, z;
        return solid.Cell(p, x, y, z) ? distance[solid.At(x, y, z)] : 0.05f;
    }
};
// The gun as magfit's lever fits see it (its "under"): the gun less the lever's bone, what lies between its two sides at any height and place along it
// counted as in it (a gun's model is hollow, and open where a grid cuts it), and the lever's bone alone; a place's gap the nearer of the two.
struct LeverGun {
    Field rest, lever;
    float At(const float* p) const { return std::min(rest.At(p), lever.At(p)); }
};
Field FieldOf(const meshdump::Mesh& mesh, const float* lo, const float* hi, float cell, bool between) {
    Field f;
    f.solid.Build(mesh, lo, hi, cell, -1);
    f.distance = meshdump::DistanceField(f.solid);
    for (int z = 0; between && z < f.solid.n[2]; ++z)
        for (int y = 0; y < f.solid.n[1]; ++y) {
            int lowest = -1, highest = -1;
            for (int x = 0; x < f.solid.n[0]; ++x)
                if (f.solid.depth[f.solid.At(x, y, z)] >= 1) {
                    if (lowest < 0)
                        lowest = x;
                    highest = x;
                }
            for (int x = lowest + 1; lowest >= 0 && x < highest; ++x) {
                float& d = f.distance[f.solid.At(x, y, z)];
                d = std::min(d, -static_cast<float>(std::min(x - lowest, highest - x)) * f.solid.cell);
            }
        }
    return f;
}
// The nearest of these glove vertices to the gun's surface (metres, negative in it), the glove posed by bones and put on the gun by toGun.
float GapOf(const Glove& g, const std::vector<int>& set, const float (*bones)[12], const float* toGun, const LeverGun& gun) {
    float gap = 1.0f;
    for (int i : set) {
        float p[3];
        PoseVertex(g.vertices[static_cast<size_t>(i)], bones, toGun, p);
        gap = std::min(gap, gun.At(p));
    }
    return gap;
}

void A10(const std::string& dir) {
    using namespace asvalrows;
    const Glove glove = LoadGloveParts(dir);
    if (!glove.read) {
        Skip("A10", "no gloves' dump in " + dir + " (mesh_13755_15051_*: the hands' dump, weapon.txt \"dump 13755 15051\")");
        return;
    }
    meshdump::Mesh rest, slide;
    if (!meshdump::LoadDraw(dir, static_cast<int>(kBody), kFrameBone, {kSlideBone}, rest, -1, 0, static_cast<int>(kBodyStart)) ||
        !meshdump::LoadDraw(dir, static_cast<int>(kBody), kFrameBone, {}, slide, kSlideBone, 0, static_cast<int>(kBodyStart))) {
        Skip("A10", "no body's dump in " + dir + " (mesh_15012_0_*: weapon.txt \"dump 15012 0\" with the AS Val in hand)");
        return;
    }
    // Round the knob, 2 mm cells (tools/m249test.cpp's w4 likewise): magfit's own 1 mm give the fit from below palm 3.0 mm; thumb -1.0 -1.0 31.4;
    // index 10.5 7.0 -0.5 (its table's first line).
    const float lo[3] = {kKnob[0] - 0.12f, kKnob[1] - 0.12f, kKnob[2] - 0.14f}, hi[3] = {kKnob[0] + 0.10f, kKnob[1] + 0.10f, kKnob[2] + 0.14f};
    const LeverGun gun{FieldOf(rest, lo, hi, 0.002f, true), FieldOf(slide, lo, hi, 0.002f, false)};
    float toGun[12];
    InvertRigid(magposes::kAsValLeverUnderHold, toGun);
    const auto* fingers = magposes::kAsValLeverUnderFingers;
    const float palm = GapOf(glove, glove.palm, fingers, toGun, gun) * 1000.0f;
    float part[5][3], deepest = palm;
    for (int f = 0; f < 5; ++f)
        for (int d = 1; d <= 3; ++d) {
            part[f][d - 1] = GapOf(glove, glove.part[f][d], fingers, toGun, gun) * 1000.0f;
            deepest = std::min(deepest, part[f][d - 1]);
        }
    // On the knob, not somewhere else on the gun: the index's tip touching it (3 mm off at most, within 2 cm of the knob's middle).
    float toKnob = 1e9f;
    for (int i : glove.part[1][3]) {
        float p[3];
        PoseVertex(glove.vertices[static_cast<size_t>(i)], fingers, toGun, p);
        toKnob = std::min(toKnob, Distance(p, kKnob));
    }
    const bool onIt = part[1][2] <= 3.0f && toKnob <= 0.02f;
    char what[700];
    std::snprintf(what, sizeof(what), "the hand on the bolt handle from below (magfit under ... palm 7), against the gun and its knob (2 mm cells): palm %.1f mm (8 at "
                                      "most); thumb %.1f %.1f %.1f; index %.1f %.1f %.1f; middle %.1f %.1f %.1f; ring %.1f %.1f %.1f; little %.1f %.1f %.1f (- in it); "
                                      "the index's tip on the knob %d (%.1f mm from its middle); the deepest %.1f mm in (4 at most)",
                  palm, part[0][0], part[0][1], part[0][2], part[1][0], part[1][1], part[1][2], part[2][0], part[2][1], part[2][2], part[3][0], part[3][1],
                  part[3][2], part[4][0], part[4][1], part[4][2], onIt, toKnob * 1000.0f, -deepest);
    Check(palm <= 8.0f && palm >= -2.0f && onIt && deepest >= -4.0f, "A10", what);
}

std::string OwnSources() {
    char self[MAX_PATH] = {};
    GetModuleFileNameA(nullptr, self, MAX_PATH);
    std::string path = self;
    for (int up = 0; up < 2; ++up) {
        const size_t slash = path.find_last_of("\\/");
        if (slash == std::string::npos)
            return "src";
        path.resize(slash);
    }
    return path + "\\src";
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build";
    const std::string src = argc > 2 ? argv[2] : OwnSources();
    std::printf("The AS Val as a held gun (offline): the dumps and recordings in %s, the sources in %s\n", dir.c_str(), src.c_str());
    A0();
    A1(dir);
    A2Mesh(dir);
    A2Hooked(dir);
    A3(dir);
    A4(dir);
    A5(dir);
    A6(dir);
    A7(src);
    A8(src);
    A9(dir);
    A10(dir);
    std::printf("asvaltest: %d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
