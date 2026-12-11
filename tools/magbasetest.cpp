// The base grip's tables (src/magposes/<gun>_base.h, fitted by tools/magfit.cpp base) held to the grip the owner asked for on the evening of
// 2026-12-09: "the bottom of the magazine is on his palm ... they're resting on the palm of his hand ... he's using the palm of his hand as like a
// stabilizer" (the first base grip of the day, the magazine through the fist along the knuckles with its plate at the little finger: "he's holding it
// from the side ... I never wanted that ... and he's holding it in reverse too"). Without the game:
//   b1  on the magazine (the dumps): the palm's skin touching it (its nearest from 3 mm in to 3.5 mm off, over the palm's faces: the plate standing on
//       it, never through), each finger's and the thumb's last part on it (from 3 mm in to 3.5 mm off, or on the gun's own shape where that holds the
//       part off the magazine: within 1.5 mm of the shape, no more than 6 mm off the magazine), no part as the fit measures them more than 3 mm in
//       it, each finger whole (the vertices at its joints that the bend pinches inwards too) no more than 6 mm in it
//   b2  where the plate stands in the hand (the tables' own k<Gun>BasePlate and k<Gun>BasePlateAxis, no dumps needed): its middle within 15 mm of the
//       hand's middle in the palm's plane (on the palm's middle) and 22 to 38 mm out from it along the palm's normal (the glove's palm skin is 25.3 to
//       25.8 mm out there: standing on it, never through); the magazine's axis at its base within 30 degrees of the palm's normal (out of the hand
//       square to the palm, not through the fist in the palm's plane); the forearm from the player's side (the hand's length backwards, on the gun
//       with the magazine seated, at least 0.30 back along -z: never from the muzzle's side); with the dumps, each finger's last part and the thumb's
//       tip no more than 75 mm above the plate (round the magazine's lower part)
//   b3  clear of the gun: no vertex of the hand more than 1 mm into the gun's own shape (the dumps' guns\<gun>.bin, the shapes the game's hands use)
//   b4  the take ("magbase 1", handmag): the seated one offered by its base on every gun (BaseOnPull), a fresh one from the belly held so
//       (BaseFromBelly); either hand: the middle grip's own glove turned 0.15 or more short of the split (BaseShare) and never taken by its base
//       (BaseTakes), wherever on the magazine; the base grip's own glove the share 1 and taken by its base; moved 3 cm any of six ways still, 8 cm
//       down not (out of reach), turned 60 degrees about the gun's x through the hand's middle not (the palm no longer under the plate). Its
//       heading (the review of 46d93e4: a palm up under the plate was taken at any heading, the forearm from the muzzle's side too, and the
//       magazine came out of the gun into the real hand turned by all of it in one frame): the base grip's own glove turned about its palm's normal
//       through the hand's middle, every 5 degrees round, the share the heading's own (1 within 60 degrees, 0 at 100 or more, by the cosine, to
//       1e-4), never rising as it turns further, taken by its base just where it's at or past the split (to about 81 degrees either way); turned
//       so its forearm comes straight back, and straight from the hand's own side (the left's from the gun's left, the right's from its right),
//       taken by its base; from the muzzle's side never, at the split 0.5 and at 0 (a share of 0 never takes)
//   b5  either hand: the right's base grip (handmag::MirrorHold about the magazine's middle) puts the right glove's points where the left's are,
//       mirrored across the magazine's middle (to 10 micrometres)
//   b6  sound numbers: every number finite, the hold a turn (orthonormal to 1e-4, not a mirror), the plate's axis a unit, the fingers' bones no
//       further off rigid than the middle grip's own tables
//   b7  handmag's own start, before weapon.txt's first read (no handmag::SetBaseGrip yet): BaseGripOn false and on every gun BaseFromBelly and
//       BaseOnPull false and BaseShare -1, the middle grip alone, as before the base grip, so a test that links handmag alone has the old way unless
//       it turns the grip on. (A player's is skin.cpp's read: off with no "magbase" line again since 0.1.23, set at the first frame; "magbase 1" on.)
//   b8  no finger into another (the owner, the night of 2026-12-09, on the base grip's picture: "the orange finger is clipping through the red
//       thumb", the index through the thumb seen from the gun's left): each finger's skin a solid (magbase::BuildSkins: the glove's own faces of
//       that finger, closed at the palm), every other finger's skin measured into it every 1.5 mm (magbase::FingersInto), no further than
//       magbase::kIntoMost (1 mm) beyond the glove as made (fingers side by side are in each other in the glove's own mesh: the index and the
//       middle about 10 mm, the middle and the ring 3.5, the ring and the little finger 6.5 to 8.5; the thumb in none); both hands as hands.cpp
//       draws them (the left glove's skin by the table, the right glove's own skin by its mirror image, handpose::LeftToRight), seated
//       (handmag::GloveFor's base glove, the magazine seated) and in the hand (the glove where a controller has it, turned and moved: the same
//       numbers to 0.1 mm). The thumb and the index first, then every pair.
// The first base grip's tables fail b2 on every gun (the axis 77 to 98 degrees off the palm's normal, the plate 4 cm and more off the palm's middle;
// the M4A1's forearm from the gun's left, the AKS-74u's from the muzzle's side): docs/research/mag-base-grip.md section 14 has the run. The base
// grip's tables of 843daf3 fail b8 on ten guns (the index and the thumb through each other 12.1 to 13.6 mm on the M16A4, the M4A1 and the UMP-45,
// 2.3 on the AS Val, 1.3 on the AN-94; the little finger's first part into the ring's 1.0 to 1.2 on the AK-74M, the AEK-971, the RPK-74M, the
// AKS-74u and the G3A3): section 15 has the run.
// Usage: magbasetest [folder with the dumps]   (default: build, else build\dumps; without the dumps b1, b3, b8 and b2's heights are skipped)
// The exit code is the number of failed checks.

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/gunshape.h"
#include "magbase.h"
#include "magbaserows.h"

namespace {

using magbaserows::Row;
using magbaserows::kRows;

int g_failed = 0, g_counted = 0, g_skipped = 0;

void Report(const char* id, const char* gun, bool pass, const char* format, ...) {
    char numbers[4000];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-3s %-5s %-10s %s\n", id, pass ? "PASS" : "FAIL", gun, numbers);
    ++g_counted;
    g_failed += !pass;
}

void Skip(const char* id, const char* gun, const char* why) {
    std::printf("%-3s %-5s %-10s %s\n", id, "SKIP", gun, why);
    ++g_skipped;
}

constexpr float kHandInGlove[2][3] = {{0.5363f, 1.0976f, 0.2092f}, {-0.5363f, 1.0976f, 0.2092f}};  // the hand's middle in each glove (handmag.cpp's)

struct Field {
    meshdump::Solid solid;
    std::vector<float> distance;
    float At(const float* p) const {
        int x, y, z;
        if (!solid.Cell(p, x, y, z))
            return 0.05f;
        return distance[solid.At(x, y, z)];
    }
};

bool Finite(const float* v, int n) {
    for (int i = 0; i < n; ++i)
        if (!std::isfinite(v[i]))
            return false;
    return true;
}

// The magazine on the gun's frame, as tools/magfit.cpp base loads it.
bool LoadMagazine(const std::string& dir, const Row& row, meshdump::Mesh& mesh) {
    int count = 0, start = 0;
    meshdump::ParseDraw(row.draw, count, start);
    const int frame = std::atoi(row.frame);
    float partOnFrame[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    const bool apart = std::strchr(row.frame, '@') != nullptr;
    if (apart) {
        int gunCount = 0, gunStart = 0;
        meshdump::ParseDraw(std::strchr(row.frame, '@') + 1, gunCount, gunStart);
        const auto own = meshdump::ReadAll(dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_bones.bin");
        const auto gun = meshdump::ReadAll(dir + "\\mesh_" + std::to_string(gunCount) + "_" + std::to_string(gunStart) + "_bones.bin");
        if (own.size() < 48u * (row.magBone + 1) || gun.size() < 48u * (frame + 1))
            return false;
        float inverse[12];
        magbase::Invert(reinterpret_cast<const float*>(gun.data()) + frame * 12, inverse);
        magbase::Compose(inverse, reinterpret_cast<const float*>(own.data()) + row.magBone * 12, partOnFrame);
    }
    if (!meshdump::LoadDraw(dir, count, apart ? row.magBone : frame, {}, mesh, row.magBone, 0, start))
        return false;
    std::vector<std::string> words;
    for (const char* p = row.adds; *p;) {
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
        if (!magbase::AddPiece(dir, piece, count, start, apart ? row.magBone : frame, mesh))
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

// The nearest a set of the glove's vertices comes to the magazine (mm, negative in it), the glove posed by bones and put on the gun by toGun.
float Gap(const Field& field, const std::vector<meshdump::GloveVertex>& glove, const float (*bones)[12], const float* toGun, const std::vector<int>& set) {
    float gap = 1.0f;
    for (int i : set) {
        float q[3], p[3];
        magbase::PosePoint(glove, bones, i, q);
        meshdump::Apply(toGun, q, p);
        gap = std::min(gap, field.At(p));
    }
    return gap * 1000.0f;
}

// The nearest the palm's skin comes to the magazine (mm, negative in it): points over each of the palm's triangles (its vertices are sparse in its
// middle, where the plate stands: 3 within 15 mm of the hand's middle), as tools/magfit.cpp base measures it.
float PalmGap(const Field& field, const std::vector<meshdump::GloveVertex>& glove, const std::vector<int>& tris, const std::vector<int>& palmOnly,
              const float (*bones)[12], const float* toGun) {
    std::vector<char> palm(glove.size(), 0);
    for (int i : palmOnly)
        palm[i] = 1;
    float gap = 1.0f;
    for (size_t t = 0; t + 2 < tris.size(); t += 3) {
        const int a = tris[t], b = tris[t + 1], c = tris[t + 2];
        if (!palm[a] || !palm[b] || !palm[c])
            continue;
        float span = 0.0f;
        for (int k = 0; k < 3; ++k)
            span = std::max({span, std::fabs(glove[b].pos[k] - glove[a].pos[k]), std::fabs(glove[c].pos[k] - glove[a].pos[k]), std::fabs(glove[c].pos[k] - glove[b].pos[k])});
        const int steps = std::clamp(static_cast<int>(span / 0.003f), 1, 12);
        float pa[3], pb[3], pc[3], q[3];
        magbase::PosePoint(glove, bones, a, q);
        meshdump::Apply(toGun, q, pa);
        magbase::PosePoint(glove, bones, b, q);
        meshdump::Apply(toGun, q, pb);
        magbase::PosePoint(glove, bones, c, q);
        meshdump::Apply(toGun, q, pc);
        for (int i = 0; i <= steps; ++i)
            for (int j = 0; i + j <= steps; ++j) {
                const float u = static_cast<float>(i) / steps, v = static_cast<float>(j) / steps;
                float p[3];
                for (int k = 0; k < 3; ++k)
                    p[k] = pa[k] + u * (pb[k] - pa[k]) + v * (pc[k] - pa[k]);
                gap = std::min(gap, field.At(p));
            }
    }
    return gap * 1000.0f;
}

void RowWithMeshes(const std::string& dir, const Row& row, const std::vector<meshdump::GloveVertex>& glove, const std::vector<int>& tris,
                   const magbase::GloveSets& sets) {
    meshdump::Mesh mesh;
    if (!LoadMagazine(dir, row, mesh)) {
        Skip("b1", row.name, "its magazine's dumps aren't in the folder: b1, b2's heights and b3 not checked");
        g_skipped += 2;
        return;
    }
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (int v : mesh.tris)
        for (int k = 0; k < 3; ++k)
            lo[k] = std::min(lo[k], mesh.pos[v * 3 + k]), hi[k] = std::max(hi[k], mesh.pos[v * 3 + k]);
    Field field;
    float from[3], to[3];
    for (int k = 0; k < 3; ++k)
        from[k] = lo[k] - 0.06f, to[k] = hi[k] + 0.06f;
    field.solid.Build(mesh, from, to, 0.001f, -1);
    field.distance = meshdump::DistanceField(field.solid);
    float toGun[12];
    magbase::Invert(row.baseHold, toGun);
    const float (*bones)[12] = row.baseFingers;
    const std::string shapePath = dir + "\\guns\\" + row.shape + ".bin";
    const bool haveShape = gunshape::Load(std::wstring(shapePath.begin(), shapePath.end()).c_str());
    auto gunGap = [&](const std::vector<int>& set) {
        float least = 50.0f;
        if (!haveShape)
            return least;
        for (int i : set) {
            float q[3], p[3], d = 0.05f;
            magbase::PosePoint(glove, bones, i, q);
            meshdump::Apply(toGun, q, p);
            if (gunshape::Distance(p, d))
                least = std::min(least, d * 1000.0f);
        }
        return least;
    };

    // b1
    const float palm = PalmGap(field, glove, tris, sets.palmOnly, bones, toGun);
    float gaps[5][3], whole[5], deepest = palm;
    std::string where, byGun;
    const char* const fingerName[5] = {"thumb", "index", "middle", "ring", "little"};
    for (int f = 0; f < 5; ++f) {
        for (int d = 0; d < 3; ++d) {
            gaps[f][d] = Gap(field, glove, bones, toGun, sets.seg[f][d + 1]);
            deepest = std::min(deepest, gaps[f][d]);
        }
        whole[f] = Gap(field, glove, bones, toGun, sets.part[f + 1]);
        const bool tipOnGun = gaps[f][2] > magbase::kTouching && gaps[f][2] <= 6.0f && gunGap(sets.seg[f][3]) <= 1.5f;
        if (tipOnGun)
            byGun += std::string(byGun.empty() ? "" : ", ") + fingerName[f] + "'s last part";
        if (gaps[f][2] < -magbase::kPartsIn || (gaps[f][2] > magbase::kTouching && !tipOnGun))
            where += std::string(where.empty() ? "" : ", ") + fingerName[f] + "'s last part";
        if (whole[f] < -magbase::kWholeIn)
            where += std::string(where.empty() ? "" : ", ") + fingerName[f] + " whole";
    }
    const bool palmOn = palm >= -magbase::kPartsIn && palm <= magbase::kTouching;
    if (!palmOn)
        where += std::string(where.empty() ? "" : ", ") + "the palm";
    if (deepest < -magbase::kPartsIn)
        where += std::string(where.empty() ? "" : ", ") + "a part too deep";
    Report("b1", row.name, where.empty(),
           "on the magazine (mm, each part's nearest; negative in it): the palm's skin %.1f; thumb %.1f %.1f %.1f; index %.1f %.1f %.1f; middle %.1f %.1f %.1f; ring %.1f %.1f %.1f; little %.1f %.1f %.1f; each whole %.1f %.1f %.1f %.1f %.1f%s%s%s%s",
           palm, gaps[0][0], gaps[0][1], gaps[0][2], gaps[1][0], gaps[1][1], gaps[1][2], gaps[2][0], gaps[2][1], gaps[2][2], gaps[3][0], gaps[3][1], gaps[3][2],
           gaps[4][0], gaps[4][1], gaps[4][2], whole[0], whole[1], whole[2], whole[3], whole[4], byGun.empty() ? "" : "; on the gun's own shape where it holds it off the magazine: ",
           byGun.c_str(), where.empty() ? "" : "; WRONG: ", where.c_str());

    // b2's heights: above the plate as the table has it (its middle and the magazine's axis there).
    magbase::Plate plate;
    std::memcpy(plate.Y, row.plateAxis, sizeof(plate.Y));
    meshdump::Normalize(plate.Y);
    plate.level = meshdump::Dot(row.plate, plate.Y);
    float height[5];
    magbase::Heights(sets, toGun, bones, plate, height);
    float highest = -1e9f, lowest = 1e9f;
    for (float h : height)
        highest = std::max(highest, h), lowest = std::min(lowest, h);
    Report("b2", row.name, highest <= magbase::kHeightMost && lowest >= -5.0f,
           "round the magazine's lower part: above the plate (mm) the thumb's tip %.0f, the index's last part %.0f, middle %.0f, ring %.0f, little %.0f (at most %.0f, none under the plate by more than 5)",
           height[0], height[1], height[2], height[3], height[4], magbase::kHeightMost);

    // b3
    if (!haveShape) {
        Skip("b3", row.name, "its shape isn't in the folder's guns\\");
        return;
    }
    float least = 50.0f;
    int tested = 0;
    for (size_t i = 0; i < glove.size(); ++i) {
        if (glove[i].finger < -1)
            continue;
        float q[3], p[3], d = 0.05f;
        magbase::PosePoint(glove, bones, static_cast<int>(i), q);
        meshdump::Apply(toGun, q, p);
        ++tested;
        if (gunshape::Distance(p, d))
            least = std::min(least, d * 1000.0f);
    }
    Report("b3", row.name, least >= -1.0f, "clear of the gun's own shape: %d vertices of the hand, the nearest %.1f mm from it (negative: in it; 1 mm of give)", tested, least);
}

// A glove (on the gun's frame: the gun's pose the identity) turned by angle about the gun's x through a point, or moved.
void TurnAbout(const float* glove, const float* point, float angle, float* out) {
    const float c = std::cos(angle), s = std::sin(angle);
    const float turn[12] = {1, 0, 0, 0, 0, c, -s, point[1] - (c * point[1] - s * point[2]), 0, s, c, point[2] - (s * point[1] + c * point[2])};
    magbase::Compose(turn, glove, out);
}

// ... or turned by angle about any axis (a unit) through a point.
void TurnAboutAxis(const float* glove, const float* point, const float* axis, float angle, float* out) {
    const float c = std::cos(angle), s = std::sin(angle), k = 1.0f - c;
    const float x = axis[0], y = axis[1], z = axis[2];
    float turn[12] = {c + k * x * x, k * x * y - s * z, k * x * z + s * y, 0, k * y * x + s * z, c + k * y * y, k * y * z - s * x, 0,
                      k * z * x - s * y, k * z * y + s * x, c + k * z * z, 0};
    for (int i = 0; i < 3; ++i)
        turn[i * 4 + 3] = point[i] - (turn[i * 4] * point[0] + turn[i * 4 + 1] * point[1] + turn[i * 4 + 2] * point[2]);
    magbase::Compose(turn, glove, out);
}

// The palm's normal (the way it faces) and the forearm's way (the hand's length backwards) in each glove's bind space (handmag.cpp's kPalmInGlove; the
// fitted hand's fingers along (0.437 -0.544 0.716) in the left's, as magfit's base mode has them; the right's x negated).
constexpr float kPalmInGlove[2][3] = {{-0.639f, -0.748f, -0.179f}, {0.639f, -0.748f, -0.179f}};
constexpr float kForearmInGlove[2][3] = {{-0.437f, 0.544f, -0.716f}, {0.437f, 0.544f, -0.716f}};

// A way in a glove's bind space on the gun's frame (a glove there), a unit.
void WayOnGun(const float* glove, const float* inGlove, float* out) {
    for (int i = 0; i < 3; ++i)
        out[i] = glove[i * 4] * inGlove[0] + glove[i * 4 + 1] * inGlove[1] + glove[i * 4 + 2] * inGlove[2];
    const float length = std::sqrt(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
    for (int i = 0; i < 3; ++i)
        out[i] /= length;
}

// The share BaseShare gives a heading this far off the base grip's with the palm as the base grip's faces (handmag.cpp's kBaseHeadingLeast and
// kBaseHeadingMost: 1 within 60 degrees, 0 at 100 or more, between by the cosine).
float HeadingShareWanted(float degrees) {
    const float c = std::cos(degrees * 3.14159265f / 180.0f), least = std::cos(60.0f * 3.14159265f / 180.0f), most = std::cos(100.0f * 3.14159265f / 180.0f);
    return std::clamp((c - most) / (least - most), 0.0f, 1.0f);
}

// b8: how far each finger is into each other one beyond the glove as made, both hands as drawn, seated and in the hand.
void RowFingers(const Row& row, const std::vector<meshdump::GloveVertex>* gloves, const magbase::FingerSkins* skins) {
    const handmag::Gun gun = magbaserows::GunOf(row);
    const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    // In the hand: the glove where a controller might have it, turned 35 degrees about a slanted axis (a unit) and moved 1.2 m.
    float inHand[12];
    {
        const float x = 0.36f, y = 0.48f, z = 0.8f, a = 35.0f * 3.14159265f / 180.0f;
        const float c = std::cos(a), s = std::sin(a), k = 1.0f - c;
        const float turn[12] = {c + k * x * x, k * x * y - s * z, k * x * z + s * y, 0.21f, k * y * x + s * z, c + k * y * y, k * y * z - s * x, 1.13f,
                                k * z * x - s * y, k * z * y + s * x, c + k * z * z, -0.42f};
        std::memcpy(inHand, turn, sizeof(turn));
    }
    float worst = 0.0f, apart = 0.0f;
    std::string text;
    for (int side = 0; side < 2; ++side) {
        std::vector<float> bind, placed;
        magbase::PoseByTable(gloves[side], side == 1, row.baseFingers, bind);
        float seat[12];
        handmag::GloveFor(gun, identity, seat, side, true);
        const float* frames[2] = {seat, inHand};
        magbase::Into at[2];
        for (int w = 0; w < 2; ++w) {
            placed.resize(bind.size());
            for (size_t v = 0; v + 2 < bind.size(); v += 3)
                meshdump::Apply(frames[w], &bind[v], &placed[v]);
            magbase::FingersInto(skins[side], placed, at[w]);
            worst = std::max(worst, at[w].Most());
        }
        char one[1200];
        int used = std::snprintf(one, sizeof(one), "%sthe %s hand seated:", side ? "; " : "", side ? "right" : "left");
        int deepA = 0, deepB = 1;
        for (int a = 0; a < 5; ++a)
            for (int b = a + 1; b < 5; ++b) {
                static const char* const kShort[5] = {"thumb", "index", "middle", "ring", "little"};
                used += std::snprintf(one + used, sizeof(one) - used, "%s %s-%s %.1f", a == 0 && b == 1 ? "" : ",", kShort[a], kShort[b], at[0].Pair(a, b));
                if (at[0].Pair(a, b) > at[0].Pair(deepA, deepB))
                    deepA = a, deepB = b;
                apart = std::max({apart, std::fabs(at[0].mm[a][b] - at[1].mm[a][b]), std::fabs(at[0].mm[b][a] - at[1].mm[b][a])});
            }
        // The deepest pair's way and parts (g's skin into f).
        const int g = at[0].mm[deepA][deepB] >= at[0].mm[deepB][deepA] ? deepA : deepB, f = g == deepA ? deepB : deepA;
        if (at[0].mm[g][f] > 0.0f)
            std::snprintf(one + used, sizeof(one) - used, "; the deepest the %s's %s %.1f mm into the %s's %s (%.1f in all, the glove as made %.1f)", magbase::FingerName(g),
                          magbase::PartName(at[0].gPart[g][f]), at[0].mm[g][f], magbase::FingerName(f), magbase::PartName(at[0].fPart[g][f]), at[0].raw[g][f],
                          skins[side].made[g][f] * 1000.0f);
        text += one;
    }
    Report("b8", row.name, worst <= magbase::kIntoMost,
           "no finger into another beyond the glove as made (mm, its skin every 1.5 mm; at most %.1f): %s; in the hand (the glove turned and moved as a controller has it) the same to %.2f mm; the most %.2f",
           magbase::kIntoMost, text.c_str(), apart, worst);
}

void RowWithout(const Row& row) {
    // b2: where the plate stands, from the tables alone.
    {
        magbase::Stand st;
        magbase::StandOf(row.baseHold, row.plate, row.plateAxis, st);
        const bool onMiddle = st.off <= magbase::kPlateOffMost;
        const bool up = st.up >= magbase::kPlateUp[0] && st.up <= magbase::kPlateUp[1];
        const bool square = st.axisOff <= magbase::kAxisOffMost;
        const bool fromBehind = -st.forearm[2] >= magbase::kForearmBack;
        std::string wrong;
        if (!onMiddle)
            wrong += "the plate off the palm's middle";
        if (!up)
            wrong += std::string(wrong.empty() ? "" : ", ") + (st.up < magbase::kPlateUp[0] ? "the plate through the palm" : "the plate off the palm");
        if (!square)
            wrong += std::string(wrong.empty() ? "" : ", ") + "the magazine not out of the hand square to the palm";
        if (!fromBehind)
            wrong += std::string(wrong.empty() ? "" : ", ") + (st.forearm[2] > 0.0f ? "the forearm from the muzzle's side" : "the forearm not from the player's side");
        Report("b2", row.name, wrong.empty(),
               "the plate's middle %.1f mm from the hand's middle in the palm's plane (%.1f along, %.1f across; at most %.0f) and %.1f mm out along the palm's normal (%.0f to %.0f); the magazine's axis %.1f degrees off the palm's normal (at most %.0f); the forearm (%+.2f %+.2f %+.2f) on the gun (z at most %.2f)%s%s",
               st.off, st.along, st.across, magbase::kPlateOffMost, st.up, magbase::kPlateUp[0], magbase::kPlateUp[1], st.axisOff, magbase::kAxisOffMost, st.forearm[0],
               st.forearm[1], st.forearm[2], -magbase::kForearmBack, wrong.empty() ? "" : "; WRONG: ", wrong.c_str());
    }

    // b4: the take, "magbase 1".
    {
        handmag::SetBaseGrip(true);
        const handmag::Gun gun = magbaserows::GunOf(row);
        const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        const float split = handmag::BaseGripSplit();
        const bool onPull = handmag::BaseOnPull(gun), fromBelly = handmag::BaseFromBelly(gun);
        bool pass = onPull && fromBelly;
        std::string sides;
        for (int side = 0; side < 2; ++side) {
            float middle[12], base[12], at[3], baseAt[3];
            handmag::GloveFor(gun, identity, middle, side, false);
            handmag::GloveFor(gun, identity, base, side, true);
            meshdump::Apply(middle, kHandInGlove[side], at);
            meshdump::Apply(base, kHandInGlove[side], baseAt);
            const float shareMiddle = handmag::BaseShare(gun, identity, middle, side), shareBase = handmag::BaseShare(gun, identity, base, side);
            const bool takesMiddle = handmag::BaseTakes(gun, at, shareMiddle, side);
            // (The middle grip's turn wherever on the magazine: slid down to the base grip's place.)
            const bool takesMiddleLow = handmag::BaseTakes(gun, baseAt, shareMiddle, side);
            const bool takesBase = handmag::BaseTakes(gun, baseAt, shareBase, side);
            int moved = 0;
            for (int way = 0; way < 6; ++way) {
                float p[3] = {baseAt[0], baseAt[1], baseAt[2]};
                p[way / 2] += way % 2 ? 0.03f : -0.03f;
                moved += handmag::BaseTakes(gun, p, shareBase, side);
            }
            const float down[3] = {baseAt[0], baseAt[1] - 0.08f, baseAt[2]};
            const bool takesDown = handmag::BaseTakes(gun, down, shareBase, side);
            float turned[12];
            TurnAbout(base, baseAt, 60.0f * 3.14159265f / 180.0f, turned);
            const float shareTurned = handmag::BaseShare(gun, identity, turned, side);
            const bool takesTurned = handmag::BaseTakes(gun, baseAt, shareTurned, side);
            // Its heading: turned about the palm's normal through the hand's middle, every 5 degrees round (either way).
            float palmOnGun[3];
            WayOnGun(base, kPalmInGlove[side], palmOnGun);
            float worstShare = 0.0f, last = 2.0f, takenMost = 0.0f, notTakenLeast = 180.0f;
            bool falls = true, splitRight = true;
            for (int k = -36; k <= 36; ++k) {
                float t[12];
                TurnAboutAxis(base, baseAt, palmOnGun, k * 5.0f * 3.14159265f / 180.0f, t);
                const float share = handmag::BaseShare(gun, identity, t, side);
                const bool takes = handmag::BaseTakes(gun, baseAt, share, side);
                const float off = std::fabs(k * 5.0f);
                worstShare = std::max(worstShare, std::fabs(share - HeadingShareWanted(off)));
                if (k >= 0) {
                    falls = falls && share <= last + 1e-4f;
                    last = share;
                }
                splitRight = splitRight && takes == (share >= split && share > 0.0f);
                if (takes)
                    takenMost = std::max(takenMost, off);
                else
                    notTakenLeast = std::min(notTakenLeast, off);
            }
            // The forearm straight back, straight from the hand's own side, from the muzzle's: the turn about the palm's normal that brings the forearm's
            // way in the gun's level plane (x the gun's left, z its front) nearest there, by tenths of a degree (the review's own reckoning).
            const float wants[3] = {0.0f, side == 1 ? -90.0f : 90.0f, 180.0f};  // (degrees to the gun's left of straight back)
            float reachShare[3], reachOff[3];
            bool reachTakes[3], muzzleAtNone = true;
            for (int w = 0; w < 3; ++w) {
                float bestErr = 1e9f, bestAngle = 0.0f;
                for (int d = -1800; d <= 1800; ++d) {
                    float t[12], forearm[3];
                    TurnAboutAxis(base, baseAt, palmOnGun, d * 0.1f * 3.14159265f / 180.0f, t);
                    WayOnGun(t, kForearmInGlove[side], forearm);
                    const float heading = std::atan2(forearm[0], -forearm[2]) * 180.0f / 3.14159265f;
                    const float err = std::fabs(std::remainder(heading - wants[w], 360.0f));
                    if (err < bestErr)
                        bestErr = err, bestAngle = d * 0.1f;
                }
                float t[12];
                TurnAboutAxis(base, baseAt, palmOnGun, bestAngle * 3.14159265f / 180.0f, t);
                reachShare[w] = handmag::BaseShare(gun, identity, t, side);
                reachTakes[w] = handmag::BaseTakes(gun, baseAt, reachShare[w], side);
                reachOff[w] = std::fabs(bestAngle);
                if (w == 2) {
                    handmag::SetBaseGrip(true, 0.0f);
                    muzzleAtNone = !handmag::BaseTakes(gun, baseAt, handmag::BaseShare(gun, identity, t, side), side);
                    handmag::SetBaseGrip(true, split);
                }
            }
            const bool headingOk = worstShare <= 1e-4f && falls && splitRight && takenMost >= 75.0f && takenMost <= 85.0f && reachTakes[0] && reachTakes[1] && !reachTakes[2] &&
                                   muzzleAtNone;
            const bool ok = shareMiddle >= 0.0f && shareMiddle <= split - 0.15f && !takesMiddle && !takesMiddleLow && shareBase >= 0.999f && takesBase && moved == 6 &&
                            !takesDown && shareTurned < split && !takesTurned && headingOk;
            pass = pass && ok;
            char one[900];
            std::snprintf(one, sizeof(one),
                          "%s%s hand: the middle grip's turn the share %.2f, taken by its base at its own place %d, at the base grip's %d; the base grip's own %.2f, taken %d; moved 3 cm %d of 6, 8 cm down %d; turned 60 degrees %.2f, taken %d; "
                          "turned about the palm's normal: the share the heading's own to %.1e, never rising %d, by its base just at or past the split %d, to %.0f degrees (from %.0f not); "
                          "the forearm straight back (%.0f degrees off) the share %.2f taken %d, straight from the %s (%.0f off) %.2f taken %d, from the muzzle's side (%.0f off) %.2f taken %d, at the split 0 %d",
                          side ? "; the right" : "the left", "", shareMiddle, takesMiddle, takesMiddleLow, shareBase, takesBase, moved, takesDown, shareTurned, takesTurned,
                          worstShare, falls, splitRight, takenMost, notTakenLeast, reachOff[0], reachShare[0], reachTakes[0], side ? "right" : "left", reachOff[1], reachShare[1],
                          reachTakes[1], reachOff[2], reachShare[2], reachTakes[2], !muzzleAtNone);
            sides += one;
        }
        Report("b4", row.name, pass, "magbase 1 (the split %.2f): BaseOnPull %d, a fresh one from the belly by its base %d; %s", split, onPull, fromBelly, sides.c_str());
        handmag::SetBaseGrip(false);
    }

    // b5: points of the left glove (its bind space) and their mirror images in the right's (x negated).
    float toGun[12], mirrored[12], rightToGun[12];
    magbase::Invert(row.baseHold, toGun);
    handmag::MirrorHold(row.baseHold, row.middle, mirrored);
    magbase::Invert(mirrored, rightToGun);
    float worst = 0.0f;
    const float points[4][3] = {{kHandInGlove[0][0], kHandInGlove[0][1], kHandInGlove[0][2]}, {0.45f, 1.20f, 0.25f}, {0.60f, 1.00f, 0.15f}, {0.50f, 1.15f, 0.30f}};
    for (const float* q : points) {
        const float qRight[3] = {-q[0], q[1], q[2]};
        float left[3], right[3];
        meshdump::Apply(toGun, q, left);
        meshdump::Apply(rightToGun, qRight, right);
        worst = std::max({worst, std::fabs(right[0] - (2.0f * row.middle - left[0])), std::fabs(right[1] - left[1]), std::fabs(right[2] - left[2])});
    }
    Report("b5", row.name, worst <= 1e-5f, "the right's base grip the left's mirrored across x %.3f: its points at worst %.1e m off", row.middle, worst);

    // b6
    bool finite = Finite(row.baseHold, 12) && Finite(row.plate, 3) && Finite(row.plateAxis, 3);
    for (int b = 0; b < handpose::kBones; ++b)
        finite = finite && Finite(row.baseFingers[b], 12);
    float square = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            const float dot = row.baseHold[i * 4] * row.baseHold[j * 4] + row.baseHold[i * 4 + 1] * row.baseHold[j * 4 + 1] + row.baseHold[i * 4 + 2] * row.baseHold[j * 4 + 2];
            square = std::max(square, std::fabs(dot - (i == j ? 1.0f : 0.0f)));
        }
    const float* r = row.baseHold;
    const float det = r[0] * (r[5] * r[10] - r[6] * r[9]) - r[1] * (r[4] * r[10] - r[6] * r[8]) + r[2] * (r[4] * r[9] - r[5] * r[8]);
    const float axisLength = std::sqrt(meshdump::Dot(row.plateAxis, row.plateAxis));
    float off = 0.0f, allowed = 0.0f;
    for (int b = 0; b < handpose::kBones; ++b)
        off = std::max(off, handpose::OffRigid(row.baseFingers[b]));
    for (const Row& other : kRows)
        for (int b = 0; b < handpose::kBones; ++b)
            allowed = std::max(allowed, handpose::OffRigid(other.fingers[b]));
    Report("b6", row.name, finite && square <= 1e-4f && det > 0.0f && std::fabs(axisLength - 1.0f) <= 1e-3f && off <= allowed + 1e-3f,
           "every number finite %d; the hold's turn off orthonormal by %.1e, its determinant %.4f; the plate's axis %.4f long; its fingers' bones %.4f off rigid (the middle grip's tables up to %.4f)",
           finite, square, det, axisLength, off, allowed);
}

}  // namespace

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    // b7 first: nothing has switched the grip on yet (handmag's own start; skin.cpp's read leaves it off with no "magbase" line again since 0.1.23).
    {
        const bool on = handmag::BaseGripOn();
        int offered = 0;
        for (const Row& row : kRows) {
            const handmag::Gun gun = magbaserows::GunOf(row);
            const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
            float base[12];
            handmag::GloveFor(gun, identity, base, 0, true);
            offered += handmag::BaseFromBelly(gun) || handmag::BaseOnPull(gun) || handmag::BaseShare(gun, identity, base, 0) != -1.0f;
        }
        Report("b7", "every gun", !on && offered == 0,
               "handmag's own start, before weapon.txt's first read (no SetBaseGrip yet; a player's default is off again since 0.1.23, skin.cpp's): the base grip on %d; offered on %d of %d guns (a fresh one from the belly, the seated one, or a share measured)", on,
               offered, static_cast<int>(sizeof(kRows) / sizeof(kRows[0])));
    }
    std::string dir = argc > 1 ? argv[1] : "build";
    std::vector<meshdump::GloveVertex> glove;
    std::vector<int> tris;
    bool haveGlove = meshdump::LoadGlove(dir, glove, tris);
    if (!haveGlove && argc <= 1) {
        dir = "build\\dumps";
        haveGlove = meshdump::LoadGlove(dir, glove, tris);
    }
    magbase::GloveSets sets;
    if (haveGlove)
        magbase::BuildSets(glove, sets);
    else
        std::printf("(the gloves' mesh dump isn't in %s: b1, b2's heights, b3 and b8 skipped; give a folder with the dumps to run them)\n", dir.c_str());
    // b8's skins: each finger of either glove one tube closed at the palm (the right glove's from the same dump, its bones 23 to 44).
    std::vector<meshdump::GloveVertex> gloves[2];
    std::vector<int> rightTris;
    magbase::FingerSkins skins[2];
    bool haveSkins = false;
    if (haveGlove) {
        gloves[0] = glove;
        haveSkins = magbase::LoadRightGlove(dir, gloves[1], rightTris) && magbase::BuildSkins(gloves[0], tris, false, skins[0]) &&
                    magbase::BuildSkins(gloves[1], rightTris, true, skins[1]);
        if (!haveSkins)
            Report("b8", "every gun", false, "the gloves' fingers aren't each one skin closed at the palm in %s (or the right glove's not in the dump): nothing measured", dir.c_str());
    }
    for (const Row& row : kRows) {
        if (haveGlove)
            RowWithMeshes(dir, row, glove, tris, sets);
        else
            g_skipped += 3;
        if (haveSkins)
            RowFingers(row, gloves, skins);
        else if (!haveGlove)
            ++g_skipped;
        RowWithout(row);
    }
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
