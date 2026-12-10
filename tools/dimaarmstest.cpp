// Dima's first-person arms drawn by the Marines' rows (src/dimaarms.h, header only, as skin.cpp's DrawDimaArms runs it), without the game. Each check
// prints PASS, FAIL or SKIP with its numbers; the exit code is the number failed.
//   d1  the tables: seven draws, each palette no longer than a draw's block (60), no bone twice in one, every bone under the skeleton's count, the
//       entries no vertex uses inside their palettes; the six Marines' rows likewise; every key told only by its own count and start with base 0
//   d2  the Marines' rows' bone lists against skin.cpp's kArmDraws (read beside the build folder or in the working folder): each row's roles as many
//       as its bones, row for row
//   d3  the skeleton's numbers are the bones the Marines' maps were matched by, vertex by vertex: kGloveDepthLeft, kBodyDepthLeft, kForearmLeft and
//       kForearmRight (skin.cpp), handpose.h's kGloveDepthRight and kBodyDepthRight, each entry the gloves' bone of the same skeleton bone (or the
//       forearm's own bone, 5 and its twin 44, for an arm bone the gloves haven't; -1 for an entry no vertex uses); and the forearm maps (kGlovesForearm,
//       kGloveDepthForearm, kBareForearm, kSleevesForearm, kBodyDepthForearm) give every skeleton bone the same part of the solved arm in every row
//   d4  every bone of Dima's that a vertex uses has a source in a Marines' row whose role there moves it (never '-'), the same bone (but 80 with the
//       left collar, the body's with the spine); one source a bone, whatever draw of his it's in
//   d5  the rows each of his draws needs (RowsOf): the gloves', the bare forearms', the chest and sleeves', as the sources say
//   d6  no draw of his is any other the mod knows or the game drew on the levels with gloves (tools/barestatetest_draws.inc, 33 recordings; the gloves,
//       Blackburn's arms, the knife, the machete, the M67, the mortar, the AS Val's six, the F2000's six, the SG 553's six, the MP7's nine, the G36C's four, the P90's eight), nor another
//       count from his starts or the M4A1's
//       body (22194 from 312)
//   d7  RowPalette and FromRows on a frame drawn in the game's order (his depth passes, then the colour): each row's entry is its bone's matrix this
//       frame (the first draw's missing bones the frame before's), a row with a bone never seen refused, FromRows puts each entry its source's matrix
//       and leaves the entries no vertex uses, and a row not drawn refuses the whole draw
//   d8  the game's files (build\gamemesh\arms1p_rus_mesh and arms1p_bareglove03_mesh, gamesounds --mesh with its "skeleton" lines; SKIP without them):
//       each section's key, palette and unused entries as the tables say; his fingers' bind places against the Marines' (the fitted hands fit his)
//   d9  the wiring in src (beside the build folder or in the working folder): DrawIndexed hands Dima's draws to DrawDimaArms only with weapon.txt
//       "dimaarms" on, their gloves' draw counted as the Marines' gloves for empty hands' gate, DrawWithPalette's capture first, the word read and on
//       without a line, the machete his knife only while his arms are drawn (hands.cpp, DrawKnifePart); the machete in his hand (its own switch,
//       weapon.txt "machetehand", kniferows.h kMacheteApproval): the knife's way only on his levels, paired with his gloves' row, his glove by the
//       machete's own hand and grip
// Usage: dimaarmstest [--meshsets <folder of gamesounds --ui _mesh payloads>]   (the scan of every MeshSet of the game: d10, SKIP without it)

#include "../src/asvalrows.h"
#include "../src/f2000rows.h"
#include "../src/mp7rows.h"
#include "../src/sg553rows.h"
#include "../src/g36crows.h"
#include "../src/p90rows.h"
#include "../src/barestate.h"
#include "../src/dimaarms.h"
#include "../src/emptyhands.h"
#include "../src/handpose.h"
#include "../src/knifehand.h"

#include <windows.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

using dimaarms::kDraws;
using dimaarms::kMarineRows;

int g_failed = 0, g_counted = 0, g_skipped = 0;
void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[2048];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}
void Skip(const char* id, const char* what, const char* why) {
    std::printf("%-4s SKIP  %s | %s\n", id, what, why);
    ++g_skipped;
}

bool SlurpFile(const std::string& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f)
        return false;
    std::stringstream s;
    s << f.rdbuf();
    out.clear();
    for (char c : s.str())
        if (c != '\r')
            out += c;
    return true;
}
// The folder above this program's (the project's or the worktree's own, its build folder beside its sources).
std::string Above() {
    char self[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
    if (n == 0 || n >= MAX_PATH)
        return {};
    std::string dir(self, n);
    size_t at = dir.find_last_of("\\/");
    if (at == std::string::npos)
        return {};
    dir.resize(at);
    at = dir.find_last_of("\\/");
    return at == std::string::npos ? std::string() : dir.substr(0, at + 1);
}
bool SlurpSource(const char* relative, std::string& out) {
    const std::string above = Above();
    return (!above.empty() && SlurpFile(above + relative, out)) || SlurpFile(relative, out);
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}
// A function's body by its head, to the closing brace at the line's start.
std::string BodyOf(const std::string& code, const char* head) {
    const size_t at = code.find(head);
    if (at == std::string::npos)
        return {};
    const size_t end = code.find("\n}\n", at);
    return end == std::string::npos ? std::string() : code.substr(at, end - at);
}

// ---- skin.cpp's tables, read from its text ----
// "constexpr int8_t <name>[] = {...};": its numbers.
bool ReadInts(const std::string& code, const std::string& name, std::vector<int>& out) {
    const std::string head = "constexpr int8_t " + name + "[] = {";
    size_t at = code.find(head);
    if (at == std::string::npos)
        return false;
    at += head.size();
    const size_t end = code.find("};", at);
    if (end == std::string::npos)
        return false;
    out.clear();
    std::string number;
    for (size_t i = at; i <= end; ++i) {
        const char c = code[i];
        if ((c >= '0' && c <= '9') || c == '-') {
            number += c;
        } else if (!number.empty()) {
            out.push_back(std::atoi(number.c_str()));
            number.clear();
        }
    }
    return !out.empty();
}
// kArmDraws' roles, row by row (the first string of each row).
bool ReadRoles(const std::string& code, std::vector<std::string>& roles) {
    const size_t at = code.find("constexpr ArmDraw kArmDraws[] = {");
    if (at == std::string::npos)
        return false;
    const size_t end = code.find("\n};", at);
    if (end == std::string::npos)
        return false;
    roles.clear();
    for (size_t i = at; i < end;) {
        const size_t q = code.find('"', i);
        if (q == std::string::npos || q >= end)
            break;
        const size_t r = code.find('"', q + 1);
        if (r == std::string::npos || r >= end)
            return false;
        roles.push_back(code.substr(q + 1, r - q - 1));
        i = r + 1;
    }
    return roles.size() == static_cast<size_t>(dimaarms::kRowCount);
}

int GlovesIndex(int bone) {
    return dimaarms::IndexIn(dimaarms::kMarineGloves, 45, bone);
}
// The part of the solved arm a skeleton bone is (skin.cpp's forearm maps: 0 the forearm's elbow end, 1 twist A, 2 twist B, 3 the upper arm, 4 the
// collar), -1 none: from the Marines' rows as d3 reads them, so that table is what's checked.
int ArmPart(int bone) {
    switch (bone) {
    case 47: case 77: case 120: case 150: return 0;
    case 48: case 121: return 1;
    case 49: case 122: return 2;
    case 45: case 46: case 118: case 119: return 3;
    case 44: case 117: return 4;
    default: return -1;
    }
}

// ---- d1 ----
void RowTables() {
    int wrong = 0;
    std::string why;
    for (const dimaarms::Draw& d : kDraws) {
        std::set<int> seen;
        if (d.boneCount <= 0 || d.boneCount > dimaarms::kPaletteBones)
            ++wrong, why += std::string(" ") + d.what + ": its palette's length";
        for (int k = 0; k < d.boneCount; ++k) {
            if (d.bones[k] >= dimaarms::kSkeletonBones || !seen.insert(d.bones[k]).second)
                ++wrong, why += std::string(" ") + d.what + ": a bone";
        }
        for (int e = 0; e < d.emptyCount; ++e)
            if (d.empty[e] >= d.boneCount)
                ++wrong, why += std::string(" ") + d.what + ": an unused entry outside it";
    }
    for (const dimaarms::Row& r : kMarineRows) {
        std::set<int> seen;
        for (int k = 0; k < r.count; ++k)
            if (r.bones[k] >= dimaarms::kSkeletonBones || !seen.insert(r.bones[k]).second)
                ++wrong, why += std::string(" ") + r.what;
    }
    bool keys = dimaarms::kDrawCount == 7;
    for (int i = 0; i < dimaarms::kDrawCount; ++i) {
        keys = keys && dimaarms::DrawOf(kDraws[i].count, kDraws[i].start, 0) == i && dimaarms::DrawOf(kDraws[i].count, kDraws[i].start, 1) == -1 &&
               dimaarms::DrawOf(kDraws[i].count + 3, kDraws[i].start, 0) == -1 && dimaarms::DrawOf(kDraws[i].count, kDraws[i].start + 3, 0) == -1;
    }
    Report("d1", "the tables: seven draws, palettes of 60 at most, no bone twice, unused entries inside; the Marines' six rows; each key its own", wrong == 0 && keys,
           "%d wrong%s; keys %s", wrong, why.c_str(), keys ? "each told by its count and start, base 0" : "NOT");
}

// ---- d2 ----
void RowRoles(const std::string& skin) {
    std::vector<std::string> roles;
    if (!ReadRoles(skin, roles)) {
        Report("d2", "skin.cpp's kArmDraws read", false, "src\\skin.cpp not found or its kArmDraws not read (%zu rows)", roles.size());
        return;
    }
    int wrong = 0;
    std::string said;
    for (int r = 0; r < dimaarms::kRowCount; ++r) {
        char line[96];
        std::snprintf(line, sizeof(line), " [%d] %zu/%d", r, roles[r].size(), kMarineRows[r].count);
        said += line;
        wrong += static_cast<int>(roles[r].size()) != kMarineRows[r].count;
    }
    Report("d2", "each Marines' row's roles as many as its palette's bones (skin.cpp's kArmDraws, row for row)", wrong == 0, "roles/bones:%s", said.c_str());
}

// ---- d3 ----
void SkeletonIsTheMatch(const std::string& skin) {
    const std::vector<std::string> names = {"kGloveDepthLeft", "kBodyDepthLeft", "kForearmLeft", "kForearmRight", "kGlovesForearm",
                                            "kGloveDepthForearm", "kSleevesForearm", "kBareForearm", "kBodyDepthForearm"};
    std::map<std::string, std::vector<int>> m;
    std::vector<std::string> roles;
    bool read = ReadRoles(skin, roles);
    for (const std::string& n : names)
        read = read && ReadInts(skin, n, m[n]);
    if (!read) {
        Report("d3", "skin.cpp's maps read", false, "not all of them found in src\\skin.cpp");
        return;
    }
    const dimaarms::Row& gloveDepth = kMarineRows[1];
    const dimaarms::Row& forearms = kMarineRows[2];
    const dimaarms::Row& bodyDepth = kMarineRows[4];
    int checked = 0, wrong = 0;
    std::string why;
    auto expect = [&](const char* map, int entry, int got, int want) {
        ++checked;
        if (got != want) {
            ++wrong;
            char line[96];
            std::snprintf(line, sizeof(line), " %s[%d] %d not %d", map, entry, got, want);
            why += line;
        }
    };
    // The left maps: each 'L' entry the gloves' bone of the same skeleton bone, '-' entries -1.
    const struct {
        const char* map;
        int row;
    } lefts[] = {{"kGloveDepthLeft", 1}, {"kBodyDepthLeft", 4}};
    for (const auto& l : lefts) {
        const std::vector<int>& v = m[l.map];
        const dimaarms::Row& row = kMarineRows[l.row];
        for (int k = 0; k < static_cast<int>(v.size()) && k < row.count; ++k) {
            const char role = roles[l.row][k];
            expect(l.map, k, v[k], role == 'L' ? GlovesIndex(row.bones[k]) : -1);
        }
    }
    // The bare forearms' left entries: a gloves' bone its own number, an arm bone the gloves haven't the forearm's own bone (5), unused -1.
    {
        const std::vector<int>& v = m["kForearmLeft"];
        for (int k = 0; k < static_cast<int>(v.size()); ++k) {
            const int g = GlovesIndex(forearms.bones[k]);
            expect("kForearmLeft", k, v[k], roles[2][k] == '-' ? -1 : g >= 0 ? g : 5);
        }
        const std::vector<int>& r = m["kForearmRight"];  // (its entries 10 on)
        for (int k = 0; k < static_cast<int>(r.size()); ++k) {
            const int g = GlovesIndex(forearms.bones[10 + k]);
            expect("kForearmRight", k, r[k], roles[2][10 + k] == '-' ? -1 : g >= 0 ? g : 44);
        }
    }
    // handpose.h's right maps: each 'R' entry the gloves' bone, everything else -1.
    for (int k = 0; k < static_cast<int>(std::size(handpose::kGloveDepthRight)); ++k)
        expect("kGloveDepthRight", k, handpose::kGloveDepthRight[k], roles[1][k] == 'R' ? GlovesIndex(gloveDepth.bones[k]) : -1);
    for (int k = 0; k < static_cast<int>(std::size(handpose::kBodyDepthRight)); ++k)
        expect("kBodyDepthRight", k, handpose::kBodyDepthRight[k], roles[4][k] == 'R' ? GlovesIndex(bodyDepth.bones[k]) : -1);
    // The forearm maps: a code 0-4 is the bone's part of the arm in every row (10 + g: the gloves' bone g of the same skeleton bone or of its hand).
    const struct {
        const char* map;
        int row;
    } arms[] = {{"kGlovesForearm", 0}, {"kGloveDepthForearm", 1}, {"kBareForearm", 2}, {"kSleevesForearm", 3}, {"kBodyDepthForearm", 4}};
    for (const auto& a : arms) {
        const std::vector<int>& v = m[a.map];
        const dimaarms::Row& row = kMarineRows[a.row];
        for (int k = 0; k < static_cast<int>(v.size()) && k < row.count; ++k) {
            if (v[k] >= 0 && v[k] <= 4)
                expect(a.map, k, v[k], ArmPart(row.bones[k]));
            else if (v[k] >= 10)
                expect(a.map, k, v[k] - 10, GlovesIndex(row.bones[k]));
        }
    }
    Report("d3", "the skeleton's numbers are what the Marines' maps were matched by (every left and right map, every forearm map)", wrong == 0 && checked >= 200,
           "%d entries checked, %d differ%s", checked, wrong, why.c_str());
}

// ---- d4, d5 ----
void Sources(const std::string& skin) {
    std::vector<std::string> roles;
    const bool haveRoles = ReadRoles(skin, roles);
    int checked = 0, wrong = 0;
    std::string why;
    std::map<int, std::pair<int, int>> byBone;
    for (const dimaarms::Draw& d : kDraws)
        for (int k = 0; k < d.boneCount; ++k) {
            if (dimaarms::Empty(d, k))
                continue;
            ++checked;
            const int bone = d.bones[k];
            const dimaarms::Source s = dimaarms::SourceOf(bone);
            const int sourceBone = s.row >= 0 && s.entry >= 0 && s.entry < kMarineRows[s.row].count ? kMarineRows[s.row].bones[s.entry] : -1;
            const int want = bone == 80 ? 44 : dimaarms::IndexIn(dimaarms::kBody, static_cast<int>(sizeof(dimaarms::kBody)), bone) >= 0 ? 6 : bone;
            const char role = haveRoles && s.row >= 0 && s.entry < static_cast<int>(roles[s.row].size()) ? roles[s.row][s.entry] : '?';
            const bool moves = role == 'L' || role == 'R' || role == 'l' || role == 'r' || role == 'c';
            const auto it = byBone.find(bone);
            const bool same = it == byBone.end() || (it->second.first == s.row && it->second.second == s.entry);
            byBone[bone] = {s.row, s.entry};
            if (sourceBone != want || !moves || !same) {
                ++wrong;
                char line[120];
                std::snprintf(line, sizeof(line), " %s bone %d: row %d entry %d (bone %d, role %c)", d.what, bone, s.row, s.entry, sourceBone, role);
                why += line;
            }
        }
    Report("d4", "every bone of his a vertex uses has a source whose role moves it, the same bone (80 the left collar's, the body's the spine's), one source a bone",
           haveRoles && wrong == 0, "%d entries, %zu bones, %d wrong%s%s", checked, byBone.size(), wrong, why.c_str(), haveRoles ? "" : "; skin.cpp's roles not read");
    // d5: the rows each draw needs.
    const unsigned want[] = {1u << 3, 1u << 0 | 1u << 2, 1u << 0, 1u << 3, 1u << 0 | 1u << 2 | 1u << 3, 1u << 0 | 1u << 2 | 1u << 3, 1u << 0 | 1u << 2 | 1u << 3};
    int rowsWrong = 0;
    std::string said;
    for (int i = 0; i < dimaarms::kDrawCount; ++i) {
        const unsigned rows = dimaarms::RowsOf(kDraws[i]);
        char line[64];
        std::snprintf(line, sizeof(line), " %u/%u:%s%s%s", kDraws[i].count, kDraws[i].start, rows & 1 ? " gloves" : "", rows & 4 ? " forearms" : "",
                      rows & 8 ? " sleeves" : "");
        said += line;
        rowsWrong += rows != want[i];
    }
    Report("d5", "the rows each of his draws needs (the gloves' for the hands, the bare forearms' for 77 120 150, the chest and sleeves' for the rest)", rowsWrong == 0,
           "%s", said.c_str());
}

// ---- d6 ----
constexpr std::pair<uint32_t, uint32_t> kGloved[] = {
#include "barestatetest_draws.inc"
};
void NobodyElses() {
    std::vector<std::pair<uint32_t, uint32_t>> others(std::begin(kGloved), std::end(kGloved));
    // The Marines' arms, Blackburn's in both states, the knife's and the machete's, the M67's, the mortar's.
    const std::pair<uint32_t, uint32_t> marines[] = {{13755, 15051}, {7617, 49995}, {2016, 13035}, {8529, 0}, {21189, 28806}, {4506, 8529}};
    others.insert(others.end(), std::begin(marines), std::end(marines));
    for (const barestate::State& s : barestate::kStates) {
        for (const barestate::Draw& d : {s.arms, s.cuff, s.torso, s.legs, s.bodyDepth, s.handDepth})
            if (d.count)
                others.push_back({d.count, d.start});
    }
    for (const barestate::Draw& d : barestate::kBodyEither)
        others.push_back({d.count, d.start});
    for (const knifehand::Draw& d : knifehand::kDraws)
        others.push_back({d.count, d.start});
    others.push_back({7065, 0});
    others.push_back({7065, 7065});
    // Comrades' AS Val, in his hands (src/asvalrows.h, 2026-12-09): its body, its depth pass, its rounds, its irons, its Kobra rail's two.
    others.push_back({asvalrows::kBody, asvalrows::kBodyStart});
    others.push_back({asvalrows::kDepth, asvalrows::kDepth});  // (its depth pass as drawn: 15450 from 15450, skin.cpp's "0" being "as many in as it has")
    others.push_back({asvalrows::kRoundsCount, asvalrows::kRoundsStart});
    others.push_back({asvalrows::kIronsCount, asvalrows::kIronsStart});
    others.push_back({asvalrows::kRailCount, asvalrows::kRailStart});
    others.push_back({asvalrows::kRailCount, asvalrows::kRailDepth});
    // Comrades' F2000, in his hands (src/f2000rows.h, 2026-12-09, the street guns' lane): its body, its depth pass, its rounds, its own sight's three.
    others.push_back({f2000rows::kBody, f2000rows::kBodyStart});
    others.push_back({f2000rows::kDepth, f2000rows::kDepth});  // (its depth pass as drawn: 19032 from 19032)
    others.push_back({f2000rows::kRoundsCount, f2000rows::kRoundsStart});
    others.push_back({f2000rows::kSightCount, f2000rows::kSightStart});
    others.push_back({f2000rows::kSightDotCount, f2000rows::kSightDotStart});
    others.push_back({f2000rows::kSightDepth, f2000rows::kSightDepth});
    // Comrades' SG 553 and MP7, in his hands (src/sg553rows.h, src/mp7rows.h, 2026-12-09, the street guns' lane): the SG 553's body, depth pass, rounds
    // and its irons' three; the MP7's body, depth pass, dots, its regular magazine's three and its extended one's three (sockets of their own).
    others.push_back({sg553rows::kBody, sg553rows::kBodyStart});
    others.push_back({sg553rows::kDepth, sg553rows::kDepth});  // (its depth pass as drawn: 18249 from 18249)
    others.push_back({sg553rows::kRoundsCount, sg553rows::kRoundsStart});
    others.push_back({sg553rows::kSightCount, sg553rows::kSightStart});
    others.push_back({sg553rows::kSightDotCount, sg553rows::kSightDotStart});
    others.push_back({sg553rows::kSightDepth, sg553rows::kSightDepth});
    others.push_back({mp7rows::kBody, mp7rows::kBodyStart});
    others.push_back({mp7rows::kDepth, mp7rows::kDepth});  // (24294 from 24294)
    others.push_back({mp7rows::kDotsCount, mp7rows::kDotsStart});
    others.push_back({mp7rows::kRoundsCount, mp7rows::kRoundsStart});
    others.push_back({mp7rows::kMagCount, mp7rows::kMagStart});
    others.push_back({mp7rows::kMagDepthCount, mp7rows::kMagDepthStart});
    others.push_back({mp7rows::kExtMagCount, mp7rows::kExtMagStart});
    others.push_back({mp7rows::kExtRoundsCount, mp7rows::kExtRoundsStart});
    others.push_back({mp7rows::kExtDepthCount, mp7rows::kExtDepthStart});
    // Comrades' G36C and P90, in his hands (src/g36crows.h, src/p90rows.h, 2026-12-09, the street guns' lane): the G36C's body, depth pass, rounds and
    // its sight's dots; the P90's body, depth pass and its irons' six (the shared back and front sights at its sockets).
    others.push_back({g36crows::kBody, g36crows::kBodyStart});
    others.push_back({g36crows::kDepth, g36crows::kDepth});  // (21525 from 21525)
    others.push_back({g36crows::kRoundsCount, g36crows::kRoundsStart});
    others.push_back({g36crows::kDotsCount, g36crows::kDotsStart});
    others.push_back({p90rows::kBody, p90rows::kBodyStart});
    others.push_back({p90rows::kDepth, p90rows::kDepth});  // (16398 from 16398)
    others.push_back({p90rows::kBackSightCount, p90rows::kBackSightStart});
    others.push_back({p90rows::kBackDotsCount, p90rows::kBackDotsStart});
    others.push_back({p90rows::kBackSightDepth, p90rows::kBackSightDepth});
    others.push_back({p90rows::kFrontSightCount, p90rows::kFrontSightStart});
    others.push_back({p90rows::kFrontDotCount, p90rows::kFrontDotStart});
    others.push_back({p90rows::kFrontSightDepth, p90rows::kFrontSightDepth});
    for (const emptyhands::Gear& g : emptyhands::kGear)
        for (const emptyhands::GearDraw& d : g.draws)
            others.push_back({d.count, d.start});
    int taken = 0;
    for (const auto& o : others)
        taken += dimaarms::DrawOf(o.first, o.second, 0) >= 0;
    // His own counts from other starts, and the M4A1's body (22194 from 312): never his.
    const bool m4 = dimaarms::DrawOf(22194, 312, 0) < 0 && dimaarms::DrawOf(9684, 0, 0) < 0 && dimaarms::DrawOf(6759, 6759, 0) < 0;
    // None of his drawn on the levels with gloves.
    Report("d6", "none of his draws is another the mod knows or one drawn on the levels with gloves (33 recordings); his counts from other starts aren't his",
           taken == 0 && m4, "%zu other draws checked, %d taken; the M4A1's 22194 from 312 and his counts from other starts %s", others.size(), taken, m4 ? "not his" : "TAKEN");
}

// ---- d7 ----
// A frame's pose: bone b's matrix in frame f (every number its own: the bone, the frame, the place in the matrix; exact in a float).
void Pose(int bone, uint32_t frame, float* m) {
    for (int i = 0; i < 12; ++i)
        m[i] = static_cast<float>(bone) * 100.0f + static_cast<float>(frame) * 100000.0f + static_cast<float>(i);
}
void Palette(const dimaarms::Draw& d, uint32_t frame, std::vector<float>& p) {
    p.assign(dimaarms::kPaletteBones * 12, -1.0f);
    for (int k = 0; k < d.boneCount; ++k)
        Pose(d.bones[k], frame, &p[k * 12]);
}
int BoneOf(const float* m, uint32_t* frame) {
    const int whole = static_cast<int>(std::lround(m[0]));
    if (frame)
        *frame = static_cast<uint32_t>(whole / 100000);
    return (whole % 100000) / 100;
}
void Flow() {
    // The game's order in a frame (assumed: the depth passes first; any order is checked below too): 5, 6, 0, 1, 2, 3, 4.
    const int order[] = {5, 6, 0, 1, 2, 3, 4};
    dimaarms::Cache cache;
    // Frame 1 drawn whole once; then frame 2, the rows made at each draw.
    int refusedFirst = 0;
    std::vector<float> p;
    for (int i : order) {
        Palette(kDraws[i], 1, p);
        dimaarms::Note(cache, kDraws[i], p.data(), 1);
    }
    int checked = 0, wrong = 0, stale = 0, staleWanted = 0, freshChecked = 0, freshWrong = 0;
    std::string why;
    for (int i : order) {
        const dimaarms::Draw& d = kDraws[i];
        Palette(d, 2, p);
        dimaarms::Note(cache, d, p.data(), 2);
        const unsigned rows = dimaarms::RowsOf(d);
        for (int r = 0; r < dimaarms::kRowCount; ++r) {
            if (!(rows >> r & 1u))
                continue;
            std::vector<float> out(dimaarms::kPaletteBones * 12, 0.0f);
            bool fresh = false;
            if (!dimaarms::RowPalette(cache, r, d, p.data(), out.data(), 2, &fresh)) {
                ++wrong, why += " a row refused";
                continue;
            }
            int rowStale = 0;
            for (int k = 0; k < kMarineRows[r].count; ++k)
                rowStale += BoneOf(&out[k * 12], nullptr) >= 0 && static_cast<int>(std::lround(out[k * 12])) / 100000 == 1;
            ++freshChecked;
            freshWrong += fresh != (rowStale == 0);
            for (int k = 0; k < kMarineRows[r].count; ++k) {
                uint32_t frame = 0;
                const int bone = BoneOf(&out[k * 12], &frame);
                ++checked;
                // A bone drawn this frame already (by this draw or one before it) is this frame's; else the frame before's.
                bool drawnThisFrame = false;
                for (int j : order) {
                    if (dimaarms::OwnEntry(kDraws[j], kMarineRows[r].bones[k]) >= 0)
                        drawnThisFrame = true;
                    if (j == i)
                        break;
                }
                stale += frame == 1;
                staleWanted += !drawnThisFrame;
                if (bone != kMarineRows[r].bones[k] || frame != (drawnThisFrame ? 2u : 1u))
                    ++wrong;
            }
        }
    }
    // A cache that never saw a bone refuses the row (no row drawn from guesses).
    {
        dimaarms::Cache empty;
        Palette(kDraws[1], 1, p);
        dimaarms::Note(empty, kDraws[1], p.data(), 1);
        std::vector<float> out(dimaarms::kPaletteBones * 12, 0.0f);
        refusedFirst = !dimaarms::RowPalette(empty, dimaarms::kGlovesRow, kDraws[1], p.data(), out.data());  // (the fingers' 55, 128, 133, 143 never seen)
        refusedFirst += !dimaarms::RowPalette(empty, dimaarms::kSleevesRow, kDraws[1], p.data(), out.data());
    }
    Report("d7", "a row's palette: each entry its bone's matrix this frame (the frame before's for a bone not drawn yet this frame), called fresh only with none of "
                 "those (only such a row teaches the Marines' way); refused with a bone never seen",
           wrong == 0 && checked > 300 && refusedFirst == 2 && freshWrong == 0 && freshChecked > 0,
           "%d entries checked, %d wrong%s; %d the frame before's (%d expected); %d rows told fresh or not, %d wrong; refused with bones never seen: %d of 2", checked,
           wrong, why.c_str(), stale, staleWanted, freshChecked, freshWrong, refusedFirst);
    // Entries no vertex uses (kHandsDepthEmpty, kSleevesEmpty, kLegsEmpty, kGlovesEmpty) filled with zeros, as the game might leave them: never noted, never
    // taken into a row; every row still made from the entries a vertex uses, all of them this frame's.
    {
        dimaarms::Cache junk;
        int junkTaken = 0, junkRows = 0, junkRefused = 0, junkEntries = 0;
        for (uint32_t f = 1; f <= 2; ++f) {
            for (int i : order) {
                const dimaarms::Draw& d = kDraws[i];
                Palette(d, f, p);
                for (int k = 0; k < d.boneCount; ++k)
                    if (dimaarms::Empty(d, k))
                        std::fill(p.begin() + k * 12, p.begin() + k * 12 + 12, 0.0f), junkEntries += f == 2;
                dimaarms::Note(junk, d, p.data(), f);
                if (f != 2)
                    continue;
                const unsigned rows = dimaarms::RowsOf(d);
                for (int r = 0; r < dimaarms::kRowCount; ++r) {
                    if (!(rows >> r & 1u))
                        continue;
                    std::vector<float> out(dimaarms::kPaletteBones * 12, -1.0f);
                    if (!dimaarms::RowPalette(junk, r, d, p.data(), out.data(), 2)) {
                        ++junkRefused;
                        continue;
                    }
                    ++junkRows;
                    for (int k = 0; k < kMarineRows[r].count; ++k)
                        junkTaken += BoneOf(&out[k * 12], nullptr) != kMarineRows[r].bones[k];
                }
            }
        }
        Report("d7b", "entries no vertex uses (zeros here) never noted nor taken into a row; every row still made", junkTaken == 0 && junkRefused == 0 &&
                   junkRows > 0 && junkEntries > 0,
               "%d unused entries zeroed; %d rows made, %d refused, %d entries taken from an unused one", junkEntries, junkRows, junkRefused, junkTaken);
    }
    // FromRows: each entry a vertex uses its source's matrix (the row's output, here the row's own palette moved: every number + 0.5), the others left.
    int fromChecked = 0, fromWrong = 0, leftAlone = 0, leftWanted = 0;
    bool refusedMissing = true;
    for (int i = 0; i < dimaarms::kDrawCount; ++i) {
        const dimaarms::Draw& d = kDraws[i];
        Palette(d, 2, p);
        std::vector<std::vector<float>> outs(dimaarms::kRowCount);
        const float* rowOut[dimaarms::kRowCount] = {};
        const unsigned rows = dimaarms::RowsOf(d);
        for (int r = 0; r < dimaarms::kRowCount; ++r) {
            if (!(rows >> r & 1u))
                continue;
            outs[r].assign(dimaarms::kPaletteBones * 12, 0.0f);
            dimaarms::RowPalette(cache, r, d, p.data(), outs[r].data());
            for (float& v : outs[r])
                v += 0.5f;
            rowOut[r] = outs[r].data();
        }
        std::vector<float> drawn = p;
        const bool all = dimaarms::FromRows(d, rowOut, drawn.data());
        fromWrong += !all;
        for (int k = 0; k < d.boneCount; ++k) {
            if (dimaarms::Empty(d, k)) {
                ++leftWanted;
                leftAlone += std::memcmp(&drawn[k * 12], &p[k * 12], 12 * sizeof(float)) == 0;
                continue;
            }
            ++fromChecked;
            const dimaarms::Source s = dimaarms::SourceOf(d.bones[k]);
            const int want = kMarineRows[s.row].bones[s.entry];
            uint32_t frame = 0;
            const int got = BoneOf(&drawn[k * 12], &frame);
            fromWrong += got != want || std::fabs(drawn[k * 12] - std::floor(drawn[k * 12]) - 0.5f) > 1e-3f;
        }
        // A row not drawn: the whole draw refused.
        if (rows) {
            int r = 0;
            while (!(rows >> r & 1u))
                ++r;
            const float* none[dimaarms::kRowCount] = {};
            for (int q = 0; q < dimaarms::kRowCount; ++q)
                none[q] = q == r ? nullptr : rowOut[q];
            std::vector<float> again = p;
            refusedMissing = refusedMissing && !dimaarms::FromRows(d, none, again.data());
        }
    }
    Report("d7", "FromRows: each entry a vertex uses its source's moved matrix, the unused ones as sent; a row not drawn refuses the draw",
           fromWrong == 0 && leftAlone == leftWanted && refusedMissing, "%d entries checked, %d wrong; %d of %d unused entries left as sent; a missing row %s", fromChecked,
           fromWrong, leftAlone, leftWanted, refusedMissing ? "refuses" : "DOESN'T refuse");
    // Any order of the frame's draws: every row entry is a bone's own matrix, never another bone's, once all were seen.
    int orderWrong = 0;
    const int orders[][7] = {{0, 1, 2, 3, 4, 5, 6}, {6, 5, 4, 3, 2, 1, 0}, {1, 2, 0, 4, 3, 6, 5}};
    for (const auto& o : orders) {
        for (int i : o) {
            Palette(kDraws[i], 3, p);
            dimaarms::Note(cache, kDraws[i], p.data(), 3);
            for (int r = 0; r < dimaarms::kRowCount; ++r) {
                if (!(dimaarms::RowsOf(kDraws[i]) >> r & 1u))
                    continue;
                std::vector<float> out(dimaarms::kPaletteBones * 12, 0.0f);
                orderWrong += !dimaarms::RowPalette(cache, r, kDraws[i], p.data(), out.data());
                for (int k = 0; k < kMarineRows[r].count; ++k)
                    orderWrong += BoneOf(&out[k * 12], nullptr) != kMarineRows[r].bones[k];
            }
        }
    }
    Report("d7", "in any order of the frame's draws every row's entry is its own bone's matrix", orderWrong == 0, "3 orders, %d wrong", orderWrong);
}

// ---- d8: the game's files ----
struct Section {
    uint32_t count = 0, start = 0, stride = 0, offset = 0;
    std::vector<int> skeleton;
    std::vector<uint8_t> vb, ib;
};
std::vector<uint8_t> ReadAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
float Half(uint16_t h) {
    const int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(m / 1024.0f, -14) : std::ldexp(1 + m / 1024.0f, e - 15);
    return s ? -v : v;
}
// A gamesounds --mesh folder: every section by its dump.txt.
std::string MeshFolder(const char* name) {
    const std::string above = Above();
    for (const std::string& base : {above + "build\\gamemesh\\", std::string("build\\gamemesh\\"), std::string("gamemesh\\")}) {
        const std::string dir = base + name;
        std::error_code ec;
        if (std::filesystem::is_directory(dir, ec))
            return dir;
    }
    return {};
}
bool ReadSections(const std::string& dir, std::vector<Section>& out) {
    out.clear();
    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
        const std::string name = entry.path().filename().string();
        if (name.rfind("mesh_", 0) != 0 || name.size() < 9 || name.compare(name.size() - 9, 9, "_dump.txt") != 0)
            continue;
        std::string text;
        if (!SlurpFile(entry.path().string(), text))
            continue;
        Section s;
        std::istringstream lines(text);
        std::string line;
        while (std::getline(lines, line)) {
            std::istringstream in(line);
            std::string word;
            in >> word;
            if (word == "draw") {
                in >> s.count >> s.start;
            } else if (word == "vb") {
                int slot = -1;
                std::string a, b;
                in >> slot >> a >> s.stride >> b >> s.offset;
            } else if (word == "skeleton") {
                int n = 0;
                in >> n;
                for (int b; n-- > 0 && in >> b;)
                    s.skeleton.push_back(b);
            }
        }
        const std::string prefix = entry.path().string().substr(0, entry.path().string().size() - 8);
        s.vb = ReadAll(prefix + "vb0.bin");
        s.ib = ReadAll(prefix + "ib.bin");
        out.push_back(std::move(s));
    }
    return !out.empty();
}
// Each palette entry's vertices (weights > 0) and their weighted middle in the bind space.
void Weigh(const Section& s, std::vector<int>& count, std::vector<double>& middle /* 4 a entry: x y z weight */) {
    const size_t n = s.skeleton.size();
    count.assign(n, 0);
    middle.assign(n * 4, 0.0);
    std::set<uint16_t> used;
    for (uint32_t i = s.start; i < s.start + s.count && (i + 1) * 2 <= s.ib.size(); ++i) {
        uint16_t v;
        std::memcpy(&v, &s.ib[i * 2], 2);
        used.insert(v);
    }
    for (uint16_t v : used) {
        const size_t o = s.offset + static_cast<size_t>(v) * s.stride;
        if (o + 16 > s.vb.size())
            continue;
        uint16_t h[3];
        std::memcpy(h, &s.vb[o], 6);
        const float p[3] = {Half(h[0]), Half(h[1]), Half(h[2])};
        for (int j = 0; j < 4; ++j) {
            const int k = s.vb[o + 8 + j], w = s.vb[o + 12 + j];
            if (!w || k >= static_cast<int>(n))
                continue;
            ++count[k];
            for (int c = 0; c < 3; ++c)
                middle[k * 4 + c] += p[c] * w / 255.0;
            middle[k * 4 + 3] += w / 255.0;
        }
    }
}
void Files() {
    const std::string dimaDir = MeshFolder("arms1p_rus_mesh"), marineDir = MeshFolder("arms1p_bareglove03_mesh");
    std::vector<Section> dima, marines;
    if (dimaDir.empty() || !ReadSections(dimaDir, dima)) {
        Skip("d8", "his mesh from the game's files",
             "no build\\gamemesh\\arms1p_rus_mesh (gamesounds --mesh characters/arms/arms1p_ru/arms1p_rus_mesh --out build\\gamemesh\\arms1p_rus_mesh)");
        return;
    }
    int wrong = 0;
    std::string why;
    for (const dimaarms::Draw& d : kDraws) {
        const auto it = std::find_if(dima.begin(), dima.end(), [&](const Section& s) { return s.count == d.count && s.start == d.start; });
        if (it == dima.end()) {
            ++wrong, why += std::string(" no section for ") + d.what;
            continue;
        }
        if (it->skeleton.size() != static_cast<size_t>(d.boneCount) || !std::equal(it->skeleton.begin(), it->skeleton.end(), d.bones)) {
            ++wrong, why += std::string(" ") + d.what + ": its palette";
            continue;
        }
        std::vector<int> count;
        std::vector<double> middle;
        Weigh(*it, count, middle);
        for (int k = 0; k < d.boneCount; ++k)
            if ((count[k] == 0) != dimaarms::Empty(d, k))
                ++wrong, why += std::string(" ") + d.what + ": an entry's vertices";
    }
    const bool sevenOnly = dima.size() == static_cast<size_t>(dimaarms::kDrawCount);
    Report("d8", "his mesh's sections (the game's files): each key, palette and unused entry as the tables have them, seven and no more", wrong == 0 && sevenOnly,
           "%zu sections in %s, %d wrong%s", dima.size(), dimaDir.c_str(), wrong, why.c_str());
    if (marineDir.empty() || !ReadSections(marineDir, marines)) {
        Skip("d8", "the Marines' mesh from the game's files", "no build\\gamemesh\\arms1p_bareglove03_mesh");
        return;
    }
    // The Marines' rows: each key, palette, and the entries no vertex uses are their roles' '-' (as d2's rows read them).
    const std::pair<uint32_t, uint32_t> keys[] = {{13755, 15051}, {7617, 49995}, {2016, 13035}, {8529, 0}, {21189, 28806}, {4506, 8529}};
    std::string skin;
    std::vector<std::string> roles;
    const bool haveRoles = SlurpSource("src\\skin.cpp", skin) && ReadRoles(skin, roles);
    int rowsWrong = 0;
    std::string rowsWhy;
    std::map<int, std::array<double, 4>> marineMiddle;
    for (int r = 0; r < dimaarms::kRowCount; ++r) {
        const auto it = std::find_if(marines.begin(), marines.end(), [&](const Section& s) { return s.count == keys[r].first && s.start == keys[r].second; });
        if (it == marines.end() || it->skeleton.size() != static_cast<size_t>(kMarineRows[r].count) ||
            !std::equal(it->skeleton.begin(), it->skeleton.end(), kMarineRows[r].bones)) {
            ++rowsWrong, rowsWhy += std::string(" ") + kMarineRows[r].what;
            continue;
        }
        std::vector<int> count;
        std::vector<double> middle;
        Weigh(*it, count, middle);
        for (int k = 0; haveRoles && k < kMarineRows[r].count; ++k)
            if ((count[k] == 0) != (roles[r][k] == '-'))
                ++rowsWrong, rowsWhy += std::string(" ") + kMarineRows[r].what + ": a '-'";
        if (r == 0)
            for (int k = 0; k < kMarineRows[r].count; ++k)
                if (middle[k * 4 + 3] > 0)
                    marineMiddle[kMarineRows[r].bones[k]] = {middle[k * 4] / middle[k * 4 + 3], middle[k * 4 + 1] / middle[k * 4 + 3], middle[k * 4 + 2] / middle[k * 4 + 3], 0.0};
    }
    Report("d8", "the Marines' mesh (the game's files): each row's key and palette as dimaarms.h has them, its unused entries its roles' '-'", rowsWrong == 0 && haveRoles,
           "%zu sections, %d wrong%s%s", marines.size(), rowsWrong, rowsWhy.c_str(), haveRoles ? "" : "; skin.cpp's roles not read");
    // His fingers' bind places (the gloves' and the fingers' draws together) against the Marines' gloves': the fitted hands fit his.
    std::map<int, std::array<double, 4>> his;
    for (int i : {1, 2}) {
        const auto it = std::find_if(dima.begin(), dima.end(), [&](const Section& s) { return s.count == kDraws[i].count && s.start == kDraws[i].start; });
        if (it == dima.end())
            continue;
        std::vector<int> count;
        std::vector<double> middle;
        Weigh(*it, count, middle);
        for (int k = 0; k < kDraws[i].boneCount; ++k) {
            auto& a = his[kDraws[i].bones[k]];
            for (int c = 0; c < 4; ++c)
                a[c] += middle[k * 4 + c];
        }
    }
    const std::set<int> wrists = {47, 48, 49, 50, 121, 122, 123};
    std::vector<double> apart;
    for (const auto& [bone, m] : marineMiddle) {
        const auto it = his.find(bone);
        if (wrists.count(bone) || it == his.end() || it->second[3] <= 0)
            continue;
        const double w = it->second[3];
        apart.push_back(std::sqrt(std::pow(it->second[0] / w - m[0], 2) + std::pow(it->second[1] / w - m[1], 2) + std::pow(it->second[2] / w - m[2], 2)));
    }
    std::sort(apart.begin(), apart.end());
    const bool fit = apart.size() == 38 && apart.back() < 0.012;
    Report("d8", "his fingers lie where the Marines' gloved ones do in the bind space (each finger bone's vertices' middle within 12 mm): the fitted hands fit his",
           fit, "%zu finger bones, %.1f mm the most apart, %.1f mm the median", apart.size(), apart.empty() ? 0.0 : apart.back() * 1000.0,
           apart.empty() ? 0.0 : apart[apart.size() / 2] * 1000.0);
}

// ---- d9: the wiring ----
void Wiring() {
    std::string skin, hands;
    if (!SlurpSource("src\\skin.cpp", skin) || !SlurpSource("src\\hands.cpp", hands)) {
        Report("d9", "src\\skin.cpp and hands.cpp", false, "not found beside the build folder nor in the working folder");
        return;
    }
    const std::string drawIndexed = BodyOf(skin, "void DrawIndexed(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
    const std::string dimaDraw = BodyOf(skin, "bool DrawDimaArms(");
    const std::string palette = BodyOf(skin, "bool DrawWithPalette(");
    const std::string knifePart = BodyOf(skin, "bool DrawKnifePart(");
    const std::string machete = BodyOf(skin, "bool MacheteOnDima(");
    const std::string emptyRead = BodyOf(hands, "void EmptyHandsRead() {");
    const size_t dispatch = drawIndexed.find("moved = DrawDimaArms(");
    const size_t findArm = drawIndexed.find("const ArmDraw* arms = FindArmDraw(key);");
    const bool gated = Has(drawIndexed, "if (dimaDraw >= 0 && g_dimaArms.load(std::memory_order_relaxed)) {") && dispatch != std::string::npos &&
                       findArm != std::string::npos && dispatch < findArm;
    const bool gloves = Has(drawIndexed, "if (dimaDraw == dimaarms::kGloves && g_dimaArms.load(std::memory_order_relaxed))") &&
                        Has(dimaDraw, "g_marineGlovesFrame.store(") && Has(dimaDraw, "NoteKnifeGameHand(row.key);");
    const std::string drawArms = BodyOf(skin, "bool DrawArms(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {");
    const std::string launcherRig = BodyOf(skin, "bool DrawLauncherRig(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {");
    const bool rows = Has(dimaDraw, "DrawLauncherRig(which, ctx, count, start, base, row)") && Has(dimaDraw, "DrawArms(which, ctx, count, start, base, row)") &&
                      Has(dimaDraw, "t_capture = t_rowOut[r].data();") && Has(dimaDraw, "t_capture = nullptr;") && Has(dimaDraw, "dimaarms::FromRows(") &&
                      Has(dimaDraw, "t_noLearn = !fresh[r];") && Has(dimaDraw, "t_noLearn = t_dimaRow = false;") && Has(drawArms, "if (t_noLearn) {") &&
                      Has(launcherRig, "PlaceOnRig(t, draw, bones, now, !t_noLearn)");
    const bool capture = palette.find("if (t_capture) {") != std::string::npos && palette.find("if (t_capture) {") < palette.find("BoundSlot(ctx, original)");
    const bool word = Has(skin, "weaponwords::WordAt(line, \"dimaarms\")") && Has(skin, "int dimaArms = 1;") &&
                      Has(skin, "g_dimaArms.store(true, std::memory_order_relaxed);  // (Dima's arms the player's own as with no line: \"dimaarms\" on)");
    const bool knife = Has(emptyRead, "melee == slotkeys::Kind::kMachete && skin::DimaArmsLately()") && Has(knifePart, "return MacheteOnDima(ctx, draw);") &&
                       Has(machete, "if (!skin::DimaArmsLately() ||");
    Report("d9", "the wiring: his draws to DrawDimaArms only with dimaarms on, before the Marines' rows are looked for; his gloves as the Marines' for empty hands and the "
                 "knife; each row the Marines' own way, its palette taken; the capture first; the word on without a line; the machete his knife only on his levels",
           gated && gloves && rows && capture && word && knife, "dispatch %s, gloves %s, rows %s, capture %s, word %s, machete %s", gated ? "yes" : "NO",
           gloves ? "yes" : "NO", rows ? "yes" : "NO", capture ? "yes" : "NO", word ? "yes" : "NO", knife ? "yes" : "NO");
    // ... and Dima's machete in his hand (Comrades: its own switch, weapon.txt "machetehand", kniferows.h kMacheteApproval): its draws the knife's way only on
    // his levels with its switch on (DrawKnifePart; MacheteOnDima as before otherwise), paired with his gloves' row as the Marines' gloves' (NoteKnifeGameHand
    // from DrawDimaArms, its fresh rows only: the row's 45 entries hold the right hand's 23-44 and its palm 32), his glove drawn by the machete's own hand
    // and grip (hands.cpp's GloveHand by the blade: kniferows.h kMacheteHoldHand, kMacheteGrip, fitted on his own hand).
    const std::string step = BodyOf(hands, "void KnifeInHandStep(skin::HandTargets& t) {");
    const int rowEntries = static_cast<int>(dimaarms::kMarineRows[dimaarms::kGlovesRow].count);
    const bool inHand = Has(knifePart, "if (draw.machete && !(skin::MacheteInHand() && skin::DimaArmsLately()))") &&
                        Has(dimaDraw, "if (fresh[r])\n                NoteKnifeGameHand(row.key);") &&
                        Has(step, "g_knifeMachete = kind == slotkeys::Kind::kMachete;") && Has(step, "in.machete);") &&
                        rowEntries >= knifehand::kFirst + knifehand::kBones && knifehand::kAnchor >= knifehand::kFirst &&
                        knifehand::kAnchor < knifehand::kFirst + knifehand::kBones && knifehand::kDraws[4].machete && knifehand::kDraws[5].machete;
    Report("d9", "Dima's machete in his hand: its draws the knife's way only on his levels with its switch on (as before otherwise), paired with his gloves' "
                 "fresh row (its entries hold the right hand 23-44 and the palm), his glove by the machete's own hand and grip",
           inHand, "%s (his gloves' row: %d entries)", inHand ? "yes" : "NO", rowEntries);
}

// ---- d10: every MeshSet of the game (optional) ----
uint32_t Le32(const std::vector<uint8_t>& b, size_t o) {
    uint32_t v = 0;
    if (o + 4 <= b.size())
        std::memcpy(&v, &b[o], 4);
    return v;
}
void EveryMeshSet(const std::string& dir) {
    if (dir.empty()) {
        Skip("d10", "his keys in no other MeshSet of the game", "no --meshsets folder given (gamesounds --ui _mesh --out <folder>: its ui\\*.49b156d4.bin)");
        return;
    }
    size_t sets = 0, hits = 0, others = 0;
    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
        const std::string name = entry.path().filename().string();
        if (name.size() < 13 || name.compare(name.size() - 13, 13, ".49b156d4.bin") != 0)
            continue;
        const std::vector<uint8_t> b = ReadAll(entry.path().string());
        ++sets;
        const bool his = name.find("arms1p_rus_mesh") != std::string::npos;
        for (int lod = 0; lod < 7; ++lod) {
            const uint32_t at = Le32(b, 0x30 + lod * 8);
            if (!at || at + 0x68 > b.size())
                continue;
            const uint32_t n = Le32(b, at + 4), sections = Le32(b, at + 8);
            if (!n || n > 64 || sections + n * 0x94 > b.size())
                continue;
            for (uint32_t s = 0; s < n; ++s) {
                const size_t o = sections + s * 0x94;
                if (dimaarms::DrawOf(Le32(b, o + 0x14) * 3, Le32(b, o + 0x18), 0) >= 0)
                    ++(his ? hits : others);
            }
        }
    }
    Report("d10", "his seven keys in his mesh alone among every MeshSet of the game, every LOD", sets > 1000 && hits == 7 && others == 0,
           "%zu MeshSets read, his keys found %zu times in his mesh, %zu in others", sets, hits, others);
}

}  // namespace

int main(int argc, char** argv) {
    SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS);
    std::string meshSets;
    for (int i = 1; i + 1 < argc; ++i)
        if (std::strcmp(argv[i], "--meshsets") == 0)
            meshSets = argv[++i];
    std::string skin;
    const bool haveSkin = SlurpSource("src\\skin.cpp", skin);
    RowTables();
    if (haveSkin) {
        RowRoles(skin);
        SkeletonIsTheMatch(skin);
    } else {
        Report("d2", "src\\skin.cpp", false, "not found beside the build folder nor in the working folder");
    }
    Sources(skin);
    NobodyElses();
    Flow();
    Files();
    Wiring();
    EveryMeshSet(meshSets);
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
