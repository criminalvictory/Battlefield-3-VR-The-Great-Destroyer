// The base grip's twelve tables (src/magposes/<gun>_base.h, fitted by tools/magfit.cpp base: the magazine held by its base in the fist, the owner's
// grip of 2026-12-09) held to each gun's own meshes, without the game:
//   b1  on the magazine: each finger's and the thumb's last part on it (from 3 mm in to 3.5 mm off), each with two of its three parts within 3.5 mm,
//       or on the gun's own shape where it holds the part off the magazine (within 1.5 mm of the shape, no more than 6 mm off the magazine: the
//       Mk11's magazine shows 59 mm below its well, less than the fist is wide, and its index lies on the well's bottom edge, the well's wall
//       between it and the magazine), the palm from 3 mm in to 4 off, no part (as the fit measures them) more than 6 mm in it (the middle grip's
//       own tables go to 11.5); each finger
//       whole, the vertices at its joints that the bend pinches inwards too, no deeper in it than 6 mm or than the deepest any middle grip table
//       shipped today goes (11.5 mm, the M16A4's) and 1 mm (reported after every gun's other checks)
//   b2  the grip's shape: the thumb's tip on the magazine's left face and the index's first part on its right; above the floor plate, the thumb's tip
//       and the index's last part and the little finger's within tools/magbase.h's limits (the fit's: 45 to 90, 45 to 90 and at most 20 mm); the
//       fist's bottom from 6 mm above the plate to 25 under it (the plate about level with the fist's bottom, as in the owner's photos); the
//       magazine's axis 70 degrees or more off the palm's normal (90: in the palm's plane, through the fist; the review of a9975e5: the first fit's
//       tables stood the magazine on an upturned palm, 27.5 to 42.5 degrees)
//   b3  clear of the gun: no vertex of the hand more than 1 mm into the gun's own shape (build\guns\<gun>.bin, the shapes the game's hands use)
//   b4  the split between the grips (the owner's rule: by the base when the hand closes on the magazine's bottom, by the middle on its upper part;
//       handmag::BaseShare; and the grip as it was is kept, handmag::BaseOnPull): on the nine long magazines the base grip's fist's bottom (the little
//       finger's edge of the palm) 1 cm or more lower up the magazine than the middle grip's (the RPK's 6.5 cm: its long magazine curves so far forward
//       that the grips' hands' middles are under a centimetre apart in height), the middle grip's own place by the middle, 0.15 of the way or more off
//       the split, the base grip's own place by the base (1), the share BaseShare gives each the measure as it was (the middle grip's taken 3.3 cm above
//       the base grip's at least) within a micrometre's worth; on the KH2002, the Mk11 and the Saiga 12K the middle grip is round the bottom already
//       (its fist's bottom within 1.2 cm of the base grip's, or lower), so a hand at its own place measured 0.15 or more past the split as it was and
//       was given the base grip: there BaseOnPull is false (found from the fitted places: the measure at the middle grip's own place at or past one
//       half), the seated one never by its base, BaseShare -1 at both places; on the nine BaseOnPull true; a fresh one from the belly by its base on
//       all twelve (BaseFromBelly)
//   b5  either hand: the right's base grip (handmag::MirrorHold about the magazine's middle) puts the right glove's points where the left's are,
//       mirrored across the magazine's middle (to 10 micrometres)
//   b6  sound numbers: every number finite, the hold a turn (orthonormal to 1e-4, not a mirror), the fingers' bones no further off rigid than the middle
//       grip's own tables
// b1 to b3 need the dumps (the main checkout's build folder: read only); b4 to b6 run without them.
// Usage: magbasetest [build folder with the dumps]   (default: build; without the dumps b1 to b3 are skipped)
// The exit code is the number of failed checks.

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/gunshape.h"
#include "../src/handmag.h"
#include "../src/magposes.h"
#include "../src/saiga12krows.h"
#include "magbase.h"

namespace {

int g_failed = 0, g_counted = 0, g_skipped = 0;

void Report(const char* id, const char* gun, bool pass, const char* format, ...) {
    char numbers[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-3s %-5s %-10s %s\n", id, pass ? "PASS" : "FAIL", gun, numbers);
    ++g_counted;
    g_failed += !pass;
}

// Each gun's magazine as tools/magfit.cpp base loads it (the fits' own runs): its draw (count@start), the frame bone (or <bone>@<count>@<start>: a
// magazine drawn apart, its bone on that draw's frame), its bone, its other draws ("add ..."), its shape's name; its tables; its row's top and grab
// (skin.cpp's, the Saiga's saiga12krows.h's) and the floor plate the fit found (k<Gun>BasePlate).
struct Row {
    const char* name;
    const char* shape;
    const char* draw;
    const char* frame;
    int magBone;
    const char* adds;
    const float* baseHold;
    const float (*baseFingers)[12];
    const float* hold;
    float middle;  // the magazine's middle's x on the frame (handmag::PartMiddle: grab's x)
    float top[3], grab[3];
    const float* plate;
    bool pullByMiddle;  // b4: its middle grip round the magazine's bottom already: the seated one by its middle wherever the hand closes (BaseOnPull false)
};

const Row kRows[] = {
    {"AK-74M", "ak74", "21723", "2", 3, "add 894@22035 0 3 in 21723@0 at 7620", magposes::kAk74BaseHold, magposes::kAk74BaseFingers, magposes::kAk74Hold, 0.0f,
     {0.0f, -0.002f, 0.417f}, {0.0f, -0.102f, 0.438f}, magposes::kAk74BasePlate, false},
    {"AEK-971", "aek971", "21585", "4", 0, "", magposes::kAek971BaseHold, magposes::kAek971BaseFingers, magposes::kAek971Hold, 0.0f, {0.0f, 0.014f, 0.415f},
     {0.0f, -0.088f, 0.436f}, magposes::kAek971BasePlate, false},
    {"AN-94", "an94", "16188", "0", 4, "", magposes::kAn94BaseHold, magposes::kAn94BaseFingers, magposes::kAn94Hold, 0.0f, {0.0f, 0.033f, 0.386f},
     {0.0f, -0.075f, 0.410f}, magposes::kAn94BasePlate, false},
    {"RPK-74M", "rpk", "24492", "3", 1, "", magposes::kRpkBaseHold, magposes::kRpkBaseFingers, magposes::kRpkHold, 0.0f, {0.0f, 0.013f, 0.414f},
     {0.0f, -0.10f, 0.46f}, magposes::kRpkBasePlate, false},
    {"AKS-74u", "aks74u", "17991", "2", 3, "add 894@18063 0 3", magposes::kAks74uBaseHold, magposes::kAks74uBaseFingers, magposes::kAks74uHold, 0.0f,
     {0.0f, 0.011f, 0.410f}, {0.0f, -0.092f, 0.430f}, magposes::kAks74uBasePlate, false},
    {"G3A3", "g3a3", "23064", "0", 1, "", magposes::kG3a3BaseHold, magposes::kG3a3BaseFingers, magposes::kG3a3Hold, 0.0f, {0.0f, 0.033f, 0.481f},
     {0.0f, -0.055f, 0.450f}, magposes::kG3a3BasePlate, false},
    {"KH2002", "kh2002", "15237", "3", 1, "", magposes::kKh2002BaseHold, magposes::kKh2002BaseFingers, magposes::kKh2002Hold, 0.0f, {0.0f, -0.010f, 0.159f},
     {0.0f, -0.060f, 0.150f}, magposes::kKh2002BasePlate, true},
    {"M16A4", "m16a4", "17013@312", "4", 2, "", magposes::kM16a4BaseHold, magposes::kM16a4BaseFingers, magposes::kM16a4Hold, 0.0f, {0.0f, 0.016f, 0.451f},
     {0.0f, -0.136f, 0.464f}, magposes::kM16a4BasePlate, false},
    {"M4A1", "m4a1", "22194@312", "2", 3, "", magposes::kM4a1BaseHold, magposes::kM4a1BaseFingers, magposes::kM4a1Hold, 0.0f, {0.0f, 0.016f, 0.451f},
     {0.0f, -0.133f, 0.461f}, magposes::kM4a1BasePlate, false},
    {"UMP-45", "ump45", "19314@234", "2", 0, "", magposes::kUmp45BaseHold, magposes::kUmp45BaseFingers, magposes::kUmp45Hold, 0.0f, {0.0f, 0.027f, 0.436f},
     {0.0f, -0.120f, 0.461f}, magposes::kUmp45BasePlate, false},
    {"Mk11", "mk11", "12456@2214", "0", 3, "add 1902@0 1 3", magposes::kMk11BaseHold, magposes::kMk11BaseFingers, magposes::kMk11Hold, 0.0f,
     {0.0f, -0.026f, 0.450f}, {0.0f, -0.090f, 0.450f}, magposes::kMk11BasePlate, true},
    {"Saiga 12K", "saiga12k", "1176", "2@14970@0", 0, "add 450@1176 0 0", magposes::kSaiga12kBaseHold, magposes::kSaiga12kBaseFingers, magposes::kSaiga12kHold,
     -0.002f, {saiga12krows::kMag.top[0], saiga12krows::kMag.top[1], saiga12krows::kMag.top[2]},
     {saiga12krows::kMag.grab[0], saiga12krows::kMag.grab[1], saiga12krows::kMag.grab[2]}, magposes::kSaiga12kBasePlate, true},
};

// The middle grip's own magazine tables: how far off rigid a fitted table's bones may be (b6).
const float (*const kMiddleTables[])[12] = {magposes::kAk74Fingers, magposes::kAek971Fingers, magposes::kAn94Fingers, magposes::kRpkFingers,
                                            magposes::kAks74uFingers, magposes::kG3a3Fingers, magposes::kKh2002Fingers, magposes::kM16a4Fingers,
                                            magposes::kM4a1Fingers, magposes::kUmp45Fingers, magposes::kMk11Fingers, magposes::kSaiga12kFingers};

constexpr float kHandInGlove[3] = {0.5363f, 1.0976f, 0.2092f};  // the hand's middle in the left glove's bind space (handmag.cpp's)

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

// The magazine on the gun's frame, as tools/magfit.cpp loads it.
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
    // Its other draws ("add", as magfit's command line has them).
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

// b1's numbers, reported once every gun's are in (its creases against the deepest of every middle grip table shipped).
struct B1 {
    bool have = false, pass = false;
    float creases = 0.0f, middleWhole = 0.0f;
    char text[1024] = {};
};

void RowWithMeshes(const std::string& dir, const Row& row, const float (*middleFingers)[12], const std::vector<meshdump::GloveVertex>& glove,
                   const magbase::GloveSets& sets, B1& b1) {
    meshdump::Mesh mesh;
    if (!LoadMagazine(dir, row, mesh)) {
        std::printf("%-3s %-5s %-10s %s\n", "b1", "SKIP", row.name, "its magazine's dumps aren't in the folder: b1 to b3 not checked");
        g_skipped += 3;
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
    // The gun's own shape (b3's; b1 counts a part it holds off the magazine as on the gun there). The nearest a set of the glove's vertices comes to it
    // (mm, negative in it; 50 with no shape).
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
    auto onGun = [](float magazine, float gun) { return magazine > 3.5f && magazine <= 6.0f && gun <= 1.5f; };

    // b1
    // (Each finger whole too, the vertices at its joints that the bend pinches inwards with them, which the fit's parts leave out; this gun's middle
    // grip table measured the same way, for the bar in main.)
    float middleToGun[12];
    magbase::Invert(row.hold, middleToGun);
    float gaps[5][3], whole[5], palm = Gap(field, glove, bones, toGun, sets.palmOnly), deepest = palm, middleWhole = 1.0f;
    bool tips = true, touching = true;
    std::string where, byGun;
    const char* const fingerName[5] = {"thumb", "index", "middle", "ring", "little"};
    for (int f = 0; f < 5; ++f) {
        int close = 0;
        bool tipOnGun = false;
        for (int d = 0; d < 3; ++d) {
            gaps[f][d] = Gap(field, glove, bones, toGun, sets.seg[f][d + 1]);
            deepest = std::min(deepest, gaps[f][d]);
            const bool held = onGun(gaps[f][d], gunGap(sets.seg[f][d + 1]));
            close += gaps[f][d] <= 3.5f || held;
            if (held) {
                tipOnGun = tipOnGun || d == 2;
                char part[64];
                std::snprintf(part, sizeof(part), "%s%s's part %d", byGun.empty() ? "" : ", ", fingerName[f], d + 1);
                byGun += part;
            }
        }
        whole[f] = Gap(field, glove, bones, toGun, sets.part[f + 1]);
        middleWhole = std::min(middleWhole, Gap(field, glove, middleFingers, middleToGun, sets.part[f + 1]));
        if (gaps[f][2] < -3.0f || (gaps[f][2] > 3.5f && !tipOnGun)) {
            tips = false;
            where += std::string(where.empty() ? "" : ", ") + fingerName[f] + "'s tip";
        }
        if (close < 2) {
            touching = false;
            where += std::string(where.empty() ? "" : ", ") + fingerName[f] + " off it";
        }
    }
    const bool palmOn = palm >= -3.0f && palm <= 4.0f;
    b1.have = true;
    b1.pass = tips && touching && palmOn && deepest >= -6.0f;
    b1.creases = *std::min_element(whole, whole + 5);
    b1.middleWhole = middleWhole;
    std::snprintf(b1.text, sizeof(b1.text),
           "on the magazine (mm, each part's nearest; negative in it): palm %.1f; thumb %.1f %.1f %.1f; index %.1f %.1f %.1f; middle %.1f %.1f %.1f; ring %.1f %.1f %.1f; little %.1f %.1f %.1f; the deepest %.1f (with the joints' creases, each finger whole: %.1f %.1f %.1f %.1f %.1f; this gun's middle grip table %.1f)%s%s",
           palm, gaps[0][0], gaps[0][1], gaps[0][2], gaps[1][0], gaps[1][1], gaps[1][2], gaps[2][0], gaps[2][1], gaps[2][2], gaps[3][0], gaps[3][1], gaps[3][2], gaps[4][0],
           gaps[4][1], gaps[4][2], deepest, whole[0], whole[1], whole[2], whole[3], whole[4], middleWhole, where.empty() ? "" : "; ", where.c_str());
    if (!byGun.empty()) {
        const size_t used = std::strlen(b1.text);
        std::snprintf(b1.text + used, sizeof(b1.text) - used, "; on the gun's own shape where it holds them off the magazine: %s", byGun.c_str());
    }

    // b2
    magbase::Plate plate;
    const bool found = magbase::FindPlate(magbase::FacePoints(mesh), false, plate, false);
    magbase::Measure m;
    if (found)
        magbase::Measures(glove, sets, toGun, bones, plate, m);
    const bool sides = m.thumbX > plate.middle && m.indexX < plate.middle;
    const bool heights = m.height[0] >= magbase::kThumbLeast && m.height[0] <= magbase::kThumbMost && m.height[1] >= magbase::kIndexLeast &&
                         m.height[1] <= magbase::kIndexMost && m.height[4] <= magbase::kLittleMost;
    const bool fist = m.below >= magbase::kBelowLeast && m.below <= magbase::kBelowMost;
    const bool axis = m.axisPalm >= magbase::kAxisPalmLeast;
    Report("b2", row.name, found && sides && heights && fist && axis,
           "the plate %s (leans %.1f degrees); the thumb's tip on the left face %d, the index on the right %d; above the plate (mm): thumb %.0f, index %.0f, middle %.0f, ring %.0f, little %.0f; the fist %.0f mm under it; the magazine's axis %.0f degrees off the palm's normal (at least %.0f); the thumb's last part %.0f degrees off the magazine's axis",
           found ? "found" : "NOT found", plate.phi, m.thumbX > plate.middle, m.indexX < plate.middle, m.height[0], m.height[1], m.height[2], m.height[3], m.height[4], m.below,
           m.axisPalm, magbase::kAxisPalmLeast, m.thumbLine);

    // b3
    if (!haveShape) {
        std::printf("%-3s %-5s %-10s %s\n", "b3", "SKIP", row.name, "its shape isn't in the folder's guns\\");
        ++g_skipped;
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

void RowWithout(const Row& row) {
    float toGun[12];
    magbase::Invert(row.baseHold, toGun);
    // b4: the grips' fists' bottoms up the magazine (handmag::UpMagazine), each grip's own glove's share (handmag::BaseShare, the gun's frame its view),
    // and the measure as it was before the grip as it was was kept (the same steps: the middle grip's taken 3.3 cm above the base grip's at least).
    {
        handmag::Gun gun{};
        std::memcpy(gun.top, row.top, sizeof(gun.top));
        std::memcpy(gun.grab, row.grab, sizeof(gun.grab));
        gun.hold = row.hold;
        gun = handmag::WithBase(gun, row.baseHold, row.baseFingers, row.plate);
        const float identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        constexpr float kFistBottom[3] = {0.5600f, 1.0692f, 0.1781f};  // (handmag.cpp's: the left glove's)
        constexpr float kBaseSpanLeast = 0.033f;                        // (handmag.cpp's)
        float glove[2][12], fist[2][3], up[2], share[2], was[2];
        for (int base = 0; base < 2; ++base) {
            handmag::GloveFor(gun, identity, glove[base], 0, base == 1);
            meshdump::Apply(glove[base], kFistBottom, fist[base]);
            up[base] = handmag::UpMagazine(gun, fist[base]);
            share[base] = handmag::BaseShare(gun, identity, glove[base], 0);
        }
        const float high = std::max(up[0], up[1] + kBaseSpanLeast);
        for (int base = 0; base < 2; ++base)
            was[base] = std::clamp((high - up[base]) / (high - up[1]), 0.0f, 1.0f);
        const float split = handmag::BaseGripSplit(), lower = (up[0] - up[1]) * 100.0f;
        const bool onPull = handmag::BaseOnPull(gun), fromBelly = handmag::BaseFromBelly(gun);
        // (Found from the fitted places: the middle grip's own place measured at or past one half as it was, the split as shipped.)
        const bool middleWasBase = was[0] >= 0.5f;
        const bool pass = onPull == !row.pullByMiddle && onPull == !middleWasBase && fromBelly && std::fabs(was[0] - split) >= 0.15f &&
                          (row.pullByMiddle ? lower <= 1.2f && share[0] == -1.0f && share[1] == -1.0f
                                            : lower >= 1.0f && share[1] >= 0.999f && std::fabs(share[0] - was[0]) <= 1e-6f && std::fabs(share[1] - was[1]) <= 1e-6f &&
                                                  share[0] < split);
        Report("b4", row.name, pass,
               "the fists' bottoms up the magazine from its floor plate: the middle grip's %.1f cm, the base grip's %.1f (%.1f cm lower); the middle grip's own place %.2f of the way to the base grip's as measured before the grip as it was was kept (the split %.2f): %s; BaseShare there %.2f, at the base grip's own %.2f; BaseOnPull %d%s; a fresh one from the belly by its base %d",
               up[0] * 100.0f, up[1] * 100.0f, lower, was[0], split,
               onPull ? "by its middle, the seated one by where the hand closes" : "the base grip's, so the seated one is taken by its middle wherever the hand closes", share[0],
               share[1], onPull, onPull == !row.pullByMiddle ? "" : " (NOT as it should be)", fromBelly);
    }

    // b5: points of the left glove (its bind space) and their mirror images in the right's (x negated): on the gun, the left's by the base hold, the
    // right's by its mirror (handmag::MirrorHold about the magazine's middle, as handmag::HoldFor has the right's).
    float mirrored[12], rightToGun[12];
    handmag::MirrorHold(row.baseHold, row.middle, mirrored);
    magbase::Invert(mirrored, rightToGun);
    float worst = 0.0f;
    const float points[4][3] = {{kHandInGlove[0], kHandInGlove[1], kHandInGlove[2]}, {0.45f, 1.20f, 0.25f}, {0.60f, 1.00f, 0.15f}, {0.50f, 1.15f, 0.30f}};
    for (const float* q : points) {
        const float qRight[3] = {-q[0], q[1], q[2]};
        float left[3], right[3];
        meshdump::Apply(toGun, q, left);
        meshdump::Apply(rightToGun, qRight, right);
        worst = std::max({worst, std::fabs(right[0] - (2.0f * row.middle - left[0])), std::fabs(right[1] - left[1]), std::fabs(right[2] - left[2])});
    }
    Report("b5", row.name, worst <= 1e-5f, "the right's base grip the left's mirrored across x %.3f: its points at worst %.1e m off", row.middle, worst);

    // b6
    bool finite = Finite(row.baseHold, 12);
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
    float off = 0.0f, allowed = 0.0f;
    for (int b = 0; b < handpose::kBones; ++b)
        off = std::max(off, handpose::OffRigid(row.baseFingers[b]));
    for (const auto* table : kMiddleTables)
        for (int b = 0; b < handpose::kBones; ++b)
            allowed = std::max(allowed, handpose::OffRigid(table[b]));
    Report("b6", row.name, finite && square <= 1e-4f && det > 0.0f && off <= allowed + 1e-3f,
           "every number finite %d; the hold's turn off orthonormal by %.1e, its determinant %.4f; its fingers' bones %.4f off rigid (the middle grip's tables up to %.4f)", finite,
           square, det, off, allowed);
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "build";
    std::vector<meshdump::GloveVertex> glove;
    std::vector<int> tris;
    const bool haveGlove = meshdump::LoadGlove(dir, glove, tris);
    magbase::GloveSets sets;
    if (haveGlove)
        magbase::BuildSets(glove, sets);
    else
        std::printf("(the gloves' mesh dump isn't in %s: b1 to b3 skipped; give the main checkout's build folder to run them)\n", dir.c_str());
    constexpr size_t kGuns = sizeof(kRows) / sizeof(kRows[0]);
    B1 b1[kGuns];
    for (size_t i = 0; i < kGuns; ++i) {
        const Row& row = kRows[i];
        if (haveGlove)
            RowWithMeshes(dir, row, kMiddleTables[i], glove, sets, b1[i]);
        else
            g_skipped += 3;
        RowWithout(row);
    }
    // b1: each finger whole (its joints' creases too) no deeper in the magazine than 6 mm, or than the deepest any middle grip table shipped today
    // goes and a millimetre.
    float shipped = 0.0f;
    for (const B1& b : b1)
        if (b.have)
            shipped = std::min(shipped, b.middleWhole);
    for (size_t i = 0; i < kGuns; ++i)
        if (b1[i].have)
            Report("b1", kRows[i].name, b1[i].pass && b1[i].creases >= std::min(-6.0f, shipped - 1.0f), "%s; the deepest crease of every middle grip table shipped %.1f",
                   b1[i].text, shipped);
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
