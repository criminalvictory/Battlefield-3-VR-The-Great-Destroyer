// The glares kept off a magnified lens (src/scopeglare.h, header only, as src/scopezoom.cpp and src/effects.cpp run it with weapon.txt "scopeglare"),
// and the scope's own lens flares' switch (src/scopeview.cpp's ApplyOwnFlares), without the game:
//   g1  the word: "scopeglare 2" 2, alone 1, a number clamped to 0..2, no line the built-in; never inside another word nor glued on by an underscore;
//       CRLF lines; the last line wins; a line past the first 1023 bytes not read (as skin.cpp reads weapon.txt)
//   g2  skin.cpp's chain (src\skin.cpp, from the project's folder or a worktree; SKIP elsewhere): the line taken by its own skip, the first handler to
//       find it, its body only the skip, so the bones' list at the chain's end never reads its number; without the skip nothing would take it (why it is
//       there); every other word's line taken by the same handler as without it
//   g3  which lenses are marked: magnified sights (1.2 and up), never a reflex sight (under 1.2), never with the mode off, never while the scope's own
//       picture is drawn
//   g4  which depth views can carry the mark: one with a stencil, not read-only there
//   g5  the glass's state with the mark (MarkVariant) for a grid of states (the logged ALWAYS REPLACE 32 among them), both eyes' bits, every start value
//       (the game's 64 with each of the mark's bits), depth passed or not, both faces: the glass's own test unchanged, the game's own bits written as
//       the game writes them, this eye's bit set exactly where the glass is drawn, the other eye's untouched; the states it must refuse refused
//   g6  which draws are kept off (GlareLike, OnDraw): the glare quads as logged; not the bloom, the motion blur, a quad writing depth, one testing the
//       stencil, a draw of 3 or 4; not on another context, into another target, while the scope's picture is drawn; the mark ended by the next depth
//       view or none, nothing kept off after
//   g7  the logged frames replayed (build\logs\bf3vr_1116_1325_glarehunt.log, the sun; bf3vr_1105_1342.log, the ACOG; SKIP without them): the mark
//       opened at the glass (its logged state markable), exactly the glare quads after it kept off (the sun's yellow among them; the ghost gone before
//       the guard), the mark ended by the bloom
//   g8  a 128x128 eye pair drawn as the logs draw it (the clears, the world, the gun at 32, the motion blur reading 32, the transparents at 2, the glass at
//       32 with its lens shader's discards and a nearer part over it, the ACOG's fibre after it, three glares): the glares kept off exactly where the lens
//       was drawn, less where a see-through draw after it covered it (the known limit); the stencil after the glares as before them; the game's own bits
//       and the depth as the game alone draws them; the right eye after its own clears its own lens only; with no clear between the eyes the left's bit
//       keeps nothing off in the right eye
//   g9  the kept-off state (KeptOff): the game's depth test, the stencil passing exactly where the eye's bit is clear, nothing written
//   g10 the scope's own lens flares (StepOwnFlares): on only for "scopeglare 2" with its flare object made and reading the second's own live settings;
//       written only on a change; off again with the mode or the object
//   g11 the wiring read from src (SKIP elsewhere): effects.cpp's Draw hooks make the guard after the ghost's removal, before the sun's dimming;
//       scopezoom.cpp marks just before the lens is begun, puts the glass's state back at End and the game's after each glare, ends a mark at the
//       frame's end; scopeview.cpp sets the flares before the second's dispatch, its settings made with them off; the ghost and the 35% yellow kept
// Usage: scopeglaretest (from the project's folder or a worktree's: it reads src\ and build\logs\, from a worktree inside the project's folder the
// main checkout's build\logs too; reads only). The exit code is the number of failed checks.

#include <windows.h>
#include <d3d11.h>

#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "../src/scopeglare.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[4096];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

void Skip(const char* id, const char* what) {
    std::printf("%-4s SKIP  %s\n", id, what);
}

bool SlurpFile(const std::string& path, std::string& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    out.clear();
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        out.append(buffer, n);
    std::fclose(f);
    std::string clean;  // (CRs out: the source's lines as the compiler reads them)
    clean.reserve(out.size());
    for (char c : out)
        if (c != '\r')
            clean += c;
    out.swap(clean);
    return true;
}

// Where the project's files are: beside the build folder this program is in, else the working folder.
std::vector<std::string> Roots() {
    std::vector<std::string> roots;
    char self[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::string dir(self, n);
        const size_t exe = dir.find_last_of("\\/");
        if (exe != std::string::npos) {
            dir.resize(exe);
            const size_t up = dir.find_last_of("\\/");
            if (up != std::string::npos)
                roots.push_back(dir.substr(0, up + 1));
        }
    }
    char cwd[MAX_PATH] = {};
    const DWORD c = GetCurrentDirectoryA(MAX_PATH, cwd);
    roots.push_back(c > 0 && c < MAX_PATH ? std::string(cwd) + "\\" : std::string());
    return roots;
}

bool SlurpSource(const char* relative, std::string& out) {
    for (const std::string& root : Roots())
        if (SlurpFile(root + relative, out))
            return true;
    return false;
}

// One of the owner's logs: build\logs beside this build or in the working folder, else in the nearest folder above either (up to four levels)
// whose build\logs has it (from a worktree inside the project's folder: the main checkout's). Read only.
bool SlurpLog(const char* name, std::string& out, std::string& where) {
    std::vector<std::string> roots = Roots(), dirs = roots;
    for (int level = 0; level < 4; ++level)
        for (std::string& dir : dirs) {
            while (!dir.empty() && (dir.back() == '\\' || dir.back() == '/'))
                dir.pop_back();
            const size_t up = dir.find_last_of("\\/");
            dir.resize(up == std::string::npos ? 0 : up + 1);  // (the folder above, its separator kept; none above a drive's root)
            if (!dir.empty())
                roots.push_back(dir);
        }
    for (const std::string& root : roots) {
        const std::string path = root + "build\\logs\\" + name;
        if (SlurpFile(path, out)) {
            where = path;
            return true;
        }
    }
    return false;
}

bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}

// ---- g1: the word ----
void RowWord() {
    struct Case {
        const char* text;
        int word;
    };
    const Case cases[] = {
        {"scopeglare 2", 2},
        {"scopeglare", 1},
        {"scopeglare 0", 0},
        {"scopeglare 1", 1},
        {"scopeglare 7", 2},
        {"scopeglare -1", 0},
        {"scopeglare +2", 2},
        {"scopeglare\t2", 2},
        {"  scopeglare 2", 2},
        {"scopeglare 2\r\n", 2},
        {"scopeglare\r\n", 1},
        {"scopeglare 2 (a test)", 2},
        {"scopeglare x", 1},
        {"", -1},
        {"standin 0\nstreamview 1\n", -1},
        {"xscopeglare 2", -1},
        {"scopeglare_x 2", -1},
        {"sound bolt_scopeglare", -1},
        {"scopeglares 2", -1},
        {"scopeglass 1\nscopeglare 2\nscopelens 1\n", 2},
        {"scopeglare 1\nscopeglare 0\n", 0},
        {"scopeglare 2\r\nscopeglass 1\r\n", 2},
    };
    int wrong = 0;
    std::string list;
    for (const Case& c : cases) {
        const int got = scopeglare::WordIn(c.text);
        if (got != c.word) {
            ++wrong;
            char one[128];
            std::snprintf(one, sizeof(one), "%s\"%s\" %d (wanted %d)", list.empty() ? "" : ", ", c.text, got, c.word);
            list += one;
        }
    }
    // The first 1023 bytes only, as skin.cpp's ReadWeaponSelection reads the file: a line from byte 1000 read, one cut at 1023 or past it not.
    auto padded = [](int lines) {
        std::string text;
        for (int i = 0; i < lines; ++i)
            text += "standin 0\n";  // (10 bytes)
        return text + "scopeglare 2\n";
    };
    const int at1000 = scopeglare::WordIn(padded(100).c_str()), at1020 = scopeglare::WordIn(padded(102).c_str()),
              at1030 = scopeglare::WordIn(padded(103).c_str());
    const bool reach = at1000 == 2 && at1020 == -1 && at1030 == -1;
    const bool none = scopeglare::WordIn(nullptr) == -1;
    const bool modes = scopeglare::ModeOf(-1) == scopeglare::kBuiltIn && scopeglare::ModeOf(0) == 0 && scopeglare::ModeOf(1) == 1 &&
                       scopeglare::ModeOf(2) == 2 && scopeglare::ModeOf(5) == 2 && scopeglare::kBuiltIn == 0;
    Report("g1", "the word: \"scopeglare 2\" 2, alone 1, clamped to 0..2, the last line wins, never inside another word nor glued on by an underscore, "
                 "CRLF; the first 1023 bytes only; no line the built-in (0)",
           wrong == 0 && reach && none && modes, "%d of %d lines read wrong%s%s; a line at byte 1000 %d, cut at 1023 %d, past it %d; null %s; modes %s",
           wrong, static_cast<int>(sizeof(cases) / sizeof(cases[0])), list.empty() ? "" : ": ", list.c_str(), at1000, at1020, at1030,
           none ? "none" : "READ", modes ? "as said" : "WRONG");
}

// ---- g2: skin.cpp's chain ----
struct Handler {
    std::string word;
    bool alone = false;  // found by WordAt (standing alone), else std::strstr's way
    int line = 0;        // in src\skin.cpp
};

// Each handler of ReadWeaponSelection's chain in its order, from the loop over the file's lines to the generic tail ("watch", "pass" and the bones'
// list, which take whatever is left): std::strstr(line, "word"), weaponwords::WordAt(line, "word"), the eye passes' table (Word words[]), the pose
// tries' table (kTries). (As tools\weaponwordstest.cpp reads it.)
std::vector<Handler> ReadChain(const std::string& code) {
    std::vector<Handler> chain;
    const size_t fn = code.find("void ReadWeaponSelection()");
    if (fn == std::string::npos)
        return chain;
    const size_t from = code.find("for (char* line = text; line && *line;)", fn);
    const size_t to = from == std::string::npos ? std::string::npos : code.find("watch |= std::strstr(line, \"watch\")", from);
    if (from == std::string::npos || to == std::string::npos)
        return chain;
    auto lineOf = [&](size_t at) { return 1 + static_cast<int>(std::count(code.begin(), code.begin() + static_cast<std::ptrdiff_t>(at), '\n')); };
    auto quoted = [&](size_t at, std::string& word) {
        if (at >= code.size() || code[at] != '"')
            return std::string::npos;
        const size_t end = code.find('"', at + 1);
        if (end == std::string::npos)
            return end;
        word = code.substr(at + 1, end - at - 1);
        return end + 1;
    };
    auto table = [&](size_t open, bool firstOfEach) {
        const size_t close = code.find("};", open);
        size_t at = open;
        while (at < close) {
            const size_t q = firstOfEach ? code.find("{\"", at) : code.find('"', at);
            if (q == std::string::npos || q >= close)
                break;
            std::string word;
            const size_t end = quoted(firstOfEach ? q + 1 : q, word);
            if (end == std::string::npos)
                break;
            chain.push_back({word, false, lineOf(q)});
            at = end;
        }
        return close == std::string::npos ? close : close + 2;
    };
    static const char* const kStrstr = "std::strstr(line, \"";
    static const char* const kWordAt = "WordAt(line, \"";
    static const char* const kWords = "const Word words[] = {";
    static const char* const kTries = "kTries[camera::kPoseTryCount] = {";
    for (size_t at = from; at < to;) {
        const size_t s = code.find(kStrstr, at), w = code.find(kWordAt, at), t = code.find(kWords, at), p = code.find(kTries, at);
        const size_t next = std::min(std::min(s, w), std::min(t, p));
        if (next == std::string::npos || next >= to)
            break;
        if (next == s || next == w) {
            const bool alone = next == w;
            std::string word;
            const size_t end = quoted(next + std::strlen(alone ? kWordAt : kStrstr) - 1, word);
            if (end == std::string::npos)
                break;
            chain.push_back({word, alone, lineOf(next)});
            at = end;
        } else {
            at = table(next + std::strlen(next == t ? kWords : kTries) - 1, next == t);
            if (at == std::string::npos)
                break;
        }
    }
    return chain;
}

int Taker(const std::vector<Handler>& chain, const char* line) {
    for (size_t k = 0; k < chain.size(); ++k)
        if (chain[k].alone ? weaponwords::WordAt(line, chain[k].word.c_str()) != nullptr : std::strstr(line, chain[k].word.c_str()) != nullptr)
            return static_cast<int>(k);
    return -1;
}
int Own(const std::vector<Handler>& chain, const char* word) {
    for (size_t k = 0; k < chain.size(); ++k)
        if (chain[k].word == word)
            return static_cast<int>(k);
    return -1;
}
std::string WordOf(const std::vector<Handler>& chain, int k) {
    return k >= 0 && k < static_cast<int>(chain.size()) ? chain[k].word : std::string("nothing");
}

void RowChain() {
    std::string code;
    if (!SlurpSource("src\\skin.cpp", code)) {
        Skip("g2", "skin.cpp's chain: the sources not found beside the build folder nor in the working folder");
        return;
    }
    const std::vector<Handler> chain = ReadChain(code);
    const int own = Own(chain, "scopeglare");
    const char* const lines[] = {"scopeglare", "scopeglare 0", "scopeglare 1", "scopeglare 2", "scopeglare\t2", "  scopeglare 2", "scopeglare 2\r",
                                 "scopeglare 2 (a test)"};
    int wrong = 0;
    std::string list;
    for (const char* l : lines) {
        const int k = Taker(chain, l);
        if (own < 0 || k != own) {
            ++wrong;
            list += (list.empty() ? "" : ", ") + std::string("\"") + l + "\" by " + WordOf(chain, k);
        }
    }
    // Its body only the skip.
    bool skipOnly = false;
    const size_t at = code.find("weaponwords::WordAt(line, \"scopeglare\")");
    if (at != std::string::npos) {
        const size_t open = code.find('{', at), close = open == std::string::npos ? open : code.find('}', open);
        if (close != std::string::npos) {
            std::string compact;
            for (size_t i = open + 1; i < close; ++i)
                if (!std::isspace(static_cast<unsigned char>(code[i])))
                    compact += code[i];
            skipOnly = compact == "line=next;continue;";
        }
    }
    // Without it nothing in the chain takes the line: the bones' list at its end would read "2" as the M416's bone 2 (why it is there).
    std::vector<Handler> without = chain;
    if (own >= 0)
        without.erase(without.begin() + own);
    const int before = Taker(without, "scopeglare 2");
    // Every other word's own line taken by the same handler as without it.
    int moved = 0;
    std::string movedList;
    for (const Handler& h : chain) {
        if (h.word == "scopeglare")
            continue;
        const std::string line = h.word + " 1";
        const std::string by = WordOf(chain, Taker(chain, line.c_str())), was = WordOf(without, Taker(without, line.c_str()));
        if (by != was) {
            ++moved;
            movedList += (movedList.empty() ? "" : ", ") + line + " now " + by;
        }
    }
    Report("g2", "skin.cpp's chain: \"scopeglare N\" taken by its own skip (WordAt, its body only the skip), so the bones' list never reads its number; "
                 "nothing would take it without the skip; every other word's line taken as before",
           chain.size() > 100 && own >= 0 && chain[own].alone && wrong == 0 && skipOnly && before < 0 && moved == 0,
           "%zu handlers; its skip %s (line %d, %s); %d of %d lines taken otherwise%s%s; its body only the skip: %s; without it taken by %s; %d other "
           "lines moved%s%s",
           chain.size(), own >= 0 ? "found" : "NOT FOUND", own >= 0 ? chain[own].line : 0, own >= 0 && chain[own].alone ? "standing alone" : "NOT ALONE",
           wrong, static_cast<int>(sizeof(lines) / sizeof(lines[0])), list.empty() ? "" : ": ", list.c_str(), skipOnly ? "yes" : "NO",
           WordOf(without, before).c_str(), moved, movedList.empty() ? "" : ": ", movedList.c_str());
}

// ---- g3: which lenses are marked ----
void RowWanted() {
    const float powers[] = {1.0f, 1.19f, 1.2f, 1.82f, 2.95f, 3.44f, 6.0f, 6.84f};
    int wrong = 0, marked = 0, cases = 0;
    for (int mode = 0; mode <= 2; ++mode)
        for (int second = 0; second <= 1; ++second)
            for (float power : powers) {
                ++cases;
                const bool want = mode >= 1 && power >= 1.2f && !second;
                const bool got = scopeglare::MarkWanted(mode, power, second != 0);
                wrong += got != want;
                marked += got;
            }
    Report("g3", "which lenses are marked: magnified sights (1.2 and up), never a reflex sight (under 1.2), never with the mode off, never while the "
                 "scope's own picture is drawn",
           wrong == 0 && marked == 12, "%d of %d wrong; %d marked (6 powers x modes 1 and 2)", wrong, cases, marked);
}

// ---- g4: which depth views can carry the mark ----
void RowDepthViews() {
    struct Case {
        DXGI_FORMAT format;
        UINT flags;
        bool can;
    };
    const Case cases[] = {
        {DXGI_FORMAT_D24_UNORM_S8_UINT, 0, true},
        {DXGI_FORMAT_D32_FLOAT_S8X24_UINT, 0, true},
        {DXGI_FORMAT_D24_UNORM_S8_UINT, D3D11_DSV_READ_ONLY_DEPTH, true},
        {DXGI_FORMAT_D24_UNORM_S8_UINT, D3D11_DSV_READ_ONLY_STENCIL, false},
        {DXGI_FORMAT_D32_FLOAT_S8X24_UINT, D3D11_DSV_READ_ONLY_DEPTH | D3D11_DSV_READ_ONLY_STENCIL, false},
        {DXGI_FORMAT_D32_FLOAT, 0, false},
        {DXGI_FORMAT_D16_UNORM, 0, false},
        {DXGI_FORMAT_UNKNOWN, 0, false},
    };
    int wrong = 0;
    for (const Case& c : cases)
        wrong += scopeglare::DepthCanMark(c.format, c.flags) != c.can;
    Report("g4", "which depth views can carry the mark: D24S8 and D32S8X24, depth read-only or not; never one without a stencil or read-only there",
           wrong == 0, "%d of %d wrong", wrong, static_cast<int>(sizeof(cases) / sizeof(cases[0])));
}

// ---- g5: the glass's state with the mark ----
D3D11_DEPTH_STENCIL_DESC StencilState(D3D11_COMPARISON_FUNC func, D3D11_STENCIL_OP pass, D3D11_STENCIL_OP fail, D3D11_STENCIL_OP depthFail, UINT8 read,
                                      UINT8 write) {
    D3D11_DEPTH_STENCIL_DESC d = scopeglare::DefaultDesc();
    d.DepthEnable = TRUE;
    d.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    d.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    d.StencilEnable = TRUE;
    d.StencilReadMask = read;
    d.StencilWriteMask = write;
    d.FrontFace = {fail, depthFail, pass, func};
    d.BackFace = d.FrontFace;
    return d;
}

// Every start value and outcome through a state the variant was made from: false and the first difference said when it isn't as the game's.
bool KeepsTheGame(const D3D11_DEPTH_STENCIL_DESC& g, UINT ref, UINT8 bit, const D3D11_DEPTH_STENCIL_DESC& m, UINT mref, std::string& why) {
    const UINT8 other = bit == scopeglare::kLeftBit ? scopeglare::kRightBit : scopeglare::kLeftBit;
    if (m.DepthEnable != g.DepthEnable || m.DepthWriteMask != g.DepthWriteMask || m.DepthFunc != g.DepthFunc) {
        why = "its depth test changed";
        return false;
    }
    for (int game = 0; game < 64; ++game)
        for (int ours = 0; ours < 4; ++ours)
            for (int depthPasses = 0; depthPasses <= 1; ++depthPasses)
                for (int front = 0; front <= 1; ++front) {
                    const UINT8 start = static_cast<UINT8>(game | (ours << 6));
                    const bool gamePasses = scopeglare::StencilPasses(g, front != 0, ref, static_cast<UINT8>(game));
                    const bool modPasses = scopeglare::StencilPasses(m, front != 0, mref, start);
                    const UINT8 gameAfter = scopeglare::StencilAfter(g, front != 0, ref, static_cast<UINT8>(game), depthPasses != 0);
                    const UINT8 modAfter = scopeglare::StencilAfter(m, front != 0, mref, start, depthPasses != 0);
                    const bool drawn = gamePasses && depthPasses;
                    char where[96];
                    std::snprintf(where, sizeof(where), " (start %02X, depth %s, %s face)", start, depthPasses ? "passed" : "failed", front ? "front" : "back");
                    if (modPasses != gamePasses)
                        why = std::string("its test changed") + where;
                    else if ((modAfter & 0x3F) != (gameAfter & 0x3F) || (gameAfter & scopeglare::kOurBits))
                        why = std::string("the game's own bits written otherwise") + where;
                    else if ((modAfter & bit) != (drawn ? bit : (start & bit)))
                        why = std::string("the eye's bit not set exactly where drawn") + where;
                    else if ((modAfter & other) != (start & other))
                        why = std::string("the other eye's bit changed") + where;
                    else
                        continue;
                    return false;
                }
    return true;
}

void RowMarkVariant() {
    const D3D11_COMPARISON_FUNC funcs[] = {D3D11_COMPARISON_NEVER,   D3D11_COMPARISON_LESS,      D3D11_COMPARISON_EQUAL,         D3D11_COMPARISON_LESS_EQUAL,
                                           D3D11_COMPARISON_GREATER, D3D11_COMPARISON_NOT_EQUAL, D3D11_COMPARISON_GREATER_EQUAL, D3D11_COMPARISON_ALWAYS};
    const D3D11_STENCIL_OP passes[] = {D3D11_STENCIL_OP_KEEP,     D3D11_STENCIL_OP_REPLACE, D3D11_STENCIL_OP_ZERO, D3D11_STENCIL_OP_INCR_SAT,
                                       D3D11_STENCIL_OP_DECR_SAT, D3D11_STENCIL_OP_INVERT,  D3D11_STENCIL_OP_INCR, D3D11_STENCIL_OP_DECR};
    struct Fails {
        D3D11_STENCIL_OP fail, depthFail;
    };
    const Fails fails[] = {{D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP}, {D3D11_STENCIL_OP_REPLACE, D3D11_STENCIL_OP_KEEP}, {D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_ZERO}};
    const UINT8 reads[] = {0xFF, 0x3F, 0x20, 0x0F, 0x00};
    const UINT8 writes[] = {0xFF, 0x3F, 0x20, 0x00};
    const UINT refs[] = {0, 1, 2, 32, 63, 0x40, 0x80, 0xA0};
    int states = 0, accepted = 0, refused = 0, wrongVerdict = 0, wrongWork = 0;
    std::string first;
    auto check = [&](const D3D11_DEPTH_STENCIL_DESC& g, UINT ref, bool shouldTake) {
        for (UINT8 bit : {scopeglare::kLeftBit, scopeglare::kRightBit}) {
            ++states;
            D3D11_DEPTH_STENCIL_DESC m{};
            UINT mref = 0;
            const char* why = nullptr;
            const bool took = scopeglare::MarkVariant(g, ref, bit, m, mref, why);
            if (took != shouldTake || (!took && !why)) {
                ++wrongVerdict;
                if (first.empty()) {
                    char one[160];
                    std::snprintf(one, sizeof(one), "func %d pass %d fail %d/%d ref %u: %s", static_cast<int>(g.FrontFace.StencilFunc), static_cast<int>(g.FrontFace.StencilPassOp),
                                  static_cast<int>(g.FrontFace.StencilFailOp), static_cast<int>(g.FrontFace.StencilDepthFailOp), ref, took ? "TAKEN" : "REFUSED");
                    first = one;
                }
                continue;
            }
            if (!took) {
                ++refused;
                continue;
            }
            ++accepted;
            std::string why2;
            if (!KeepsTheGame(g, ref, bit, m, mref, why2)) {
                ++wrongWork;
                if (first.empty()) {
                    char one[200];
                    std::snprintf(one, sizeof(one), "func %d pass %d read %02X write %02X ref %u bit %02X: %s", static_cast<int>(g.FrontFace.StencilFunc),
                                  static_cast<int>(g.FrontFace.StencilPassOp), g.StencilReadMask, g.StencilWriteMask, ref, bit, why2.c_str());
                    first = one;
                }
            }
        }
    };
    for (D3D11_COMPARISON_FUNC f : funcs)
        for (D3D11_STENCIL_OP p : passes)
            for (const Fails& fl : fails)
                for (UINT8 r : reads)
                    for (UINT8 w : writes)
                        for (UINT ref : refs) {
                            const D3D11_DEPTH_STENCIL_DESC g = StencilState(f, p, fl.fail, fl.depthFail, r, w);
                            const bool take = !(ref & scopeglare::kOurBits) && fl.fail == D3D11_STENCIL_OP_KEEP && fl.depthFail == D3D11_STENCIL_OP_KEEP &&
                                              (p == D3D11_STENCIL_OP_KEEP || p == D3D11_STENCIL_OP_REPLACE);
                            check(g, ref, take);
                        }
    // The faces' pass ops differing: refused.
    {
        D3D11_DEPTH_STENCIL_DESC g = StencilState(D3D11_COMPARISON_ALWAYS, D3D11_STENCIL_OP_REPLACE, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, 0xFF, 0xFF);
        g.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
        check(g, 32, false);
    }
    // The stencil off (each depth test): on, the bit alone written where the glass is drawn.
    for (D3D11_COMPARISON_FUNC f : funcs)
        for (int write = 0; write <= 1; ++write) {
            D3D11_DEPTH_STENCIL_DESC g = scopeglare::DefaultDesc();
            g.DepthFunc = f;
            g.DepthWriteMask = write ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
            check(g, 0, true);
        }
    // The glass as logged (Tail 2981 of 2026-11-16, 2010 of 2026-11-05): stencil on, ALWAYS, REPLACE, reference 32, masks as the game's 0xFF.
    const D3D11_DEPTH_STENCIL_DESC logged = StencilState(D3D11_COMPARISON_ALWAYS, D3D11_STENCIL_OP_REPLACE, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, 0xFF, 0xFF);
    D3D11_DEPTH_STENCIL_DESC left{}, right{};
    UINT leftRef = 0, rightRef = 0;
    const char* why = nullptr;
    const bool asLogged = scopeglare::MarkVariant(logged, 32, scopeglare::kLeftBit, left, leftRef, why) &&
                          scopeglare::MarkVariant(logged, 32, scopeglare::kRightBit, right, rightRef, why) && left.StencilReadMask == 0x3F &&
                          left.StencilWriteMask == 0xBF && leftRef == 0xA0 && right.StencilReadMask == 0x3F && right.StencilWriteMask == 0x7F && rightRef == 0x60 &&
                          left.FrontFace.StencilFunc == D3D11_COMPARISON_ALWAYS && left.FrontFace.StencilPassOp == D3D11_STENCIL_OP_REPLACE;
    Report("g5", "the glass's state with the mark: its test unchanged, the game's own bits written as the game writes them, the eye's bit set exactly where "
                 "the glass is drawn, the other eye's untouched, for every start value, depth outcome and face; the states that can't be kept refused; the "
                 "logged ALWAYS REPLACE 32 -> read 3F, write BF/7F, reference A0/60",
           wrongVerdict == 0 && wrongWork == 0 && asLogged && accepted > 0 && refused > 0,
           "%d states x bits, %d taken (each through 1024 cases), %d refused; %d verdicts wrong, %d taken ones wrong%s%s; as logged: %s (left write %02X ref "
           "%02X, right write %02X ref %02X)",
           states, accepted, refused, wrongVerdict, wrongWork, first.empty() ? "" : "; first: ", first.c_str(), asLogged ? "yes" : "NO",
           left.StencilWriteMask, leftRef, right.StencilWriteMask, rightRef);
}

// ---- g6: which draws are kept off ----
D3D11_DEPTH_STENCIL_DESC AsLogged(bool depthOn, bool depthWrite, int depthFunc, bool stencilOn, int stencilFunc, int passOp) {
    D3D11_DEPTH_STENCIL_DESC d = scopeglare::DefaultDesc();
    d.DepthEnable = depthOn;
    d.DepthWriteMask = depthWrite ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    d.DepthFunc = static_cast<D3D11_COMPARISON_FUNC>(depthFunc);
    d.StencilEnable = stencilOn;
    d.FrontFace = {D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, static_cast<D3D11_STENCIL_OP>(passOp), static_cast<D3D11_COMPARISON_FUNC>(stencilFunc)};
    d.BackFace = d.FrontFace;
    return d;
}

void RowKeptOffDraws() {
    const D3D11_DEPTH_STENCIL_DESC glare = AsLogged(true, false, 4, false, 8, 1);        // "depth test func 4, stencil test off func 8 pass 1"
    const D3D11_DEPTH_STENCIL_DESC bloom = AsLogged(false, true, 2, false, 8, 1);        // "depth off+write func 2" (no depth view)
    const D3D11_DEPTH_STENCIL_DESC motionBlur = AsLogged(false, true, 2, true, 6, 1);    // Tail 2007 of 2026-11-05: NOT_EQUAL 32
    const D3D11_DEPTH_STENCIL_DESC transparent = AsLogged(true, false, 4, true, 7, 3);   // GREATER_EQUAL 2, REPLACE
    const D3D11_DEPTH_STENCIL_DESC gun = AsLogged(true, true, 4, true, 8, 3);            // ALWAYS 32, REPLACE, depth written
    const D3D11_DEPTH_STENCIL_DESC writing = AsLogged(true, true, 4, false, 8, 1);       // a quad writing depth
    const bool like = scopeglare::GlareLike(6, glare) && !scopeglare::GlareLike(3, glare) && !scopeglare::GlareLike(4, glare) &&
                      !scopeglare::GlareLike(6, bloom) && !scopeglare::GlareLike(6, motionBlur) && !scopeglare::GlareLike(6, transparent) &&
                      !scopeglare::GlareLike(6, gun) && !scopeglare::GlareLike(6, writing) && !scopeglare::GlareLike(6, scopeglare::DefaultDesc());
    int a = 0, b = 0, t = 0, u = 0;  // (only their addresses: two contexts, two depth textures)
    const void *ctxA = &a, *ctxB = &b, *depthT = &t, *depthU = &u;
    using scopeglare::OnDraw;
    scopeglare::Mark m;
    std::string wrong;
    auto expect = [&](const char* what, scopeglare::Verdict got, scopeglare::Verdict want, bool open) {
        if (got != want || m.open != open)
            wrong += (wrong.empty() ? "" : ", ") + std::string(what);
    };
    expect("no mark", OnDraw(m, ctxA, depthT, true, true, false), scopeglare::kAsTheGame, false);
    m = scopeglare::Mark{ctxA, depthT, scopeglare::kLeftBit, 0, true};
    expect("another context", OnDraw(m, ctxB, depthT, true, true, false), scopeglare::kAsTheGame, true);
    expect("the scope's picture drawing", OnDraw(m, ctxA, depthT, true, true, true), scopeglare::kAsTheGame, true);
    expect("not glare-like", OnDraw(m, ctxA, depthT, false, true, false), scopeglare::kAsTheGame, true);
    expect("not the HDR picture", OnDraw(m, ctxA, depthT, true, false, false), scopeglare::kAsTheGame, true);
    expect("a glare", OnDraw(m, ctxA, depthT, true, true, false), scopeglare::kKeptOff, true);
    expect("another glare", OnDraw(m, ctxA, depthT, true, true, false), scopeglare::kKeptOff, true);
    expect("the bloom (no depth view)", OnDraw(m, ctxA, nullptr, false, true, false), scopeglare::kClosed, false);
    expect("a glare after the bloom", OnDraw(m, ctxA, depthT, true, true, false), scopeglare::kAsTheGame, false);
    m = scopeglare::Mark{ctxA, depthT, scopeglare::kRightBit, 1, true};
    expect("another depth view", OnDraw(m, ctxA, depthU, true, true, false), scopeglare::kClosed, false);
    Report("g6", "which draws are kept off: the glare quads as logged, on the marked context, depth view and HDR picture; not the bloom, the motion blur, "
                 "a quad writing depth or testing the stencil, a draw of 3 or 4, another context or target, the scope's own picture; the mark ended by the "
                 "next depth view or none, nothing kept off after",
           like && wrong.empty(), "glare-like as logged: %s; the sequence: %s", like ? "yes" : "NO", wrong.empty() ? "as wanted" : wrong.c_str());
}

// ---- g7: the logged frames replayed ----
struct LoggedDraw {
    int n = -1;
    std::string type;
    unsigned count = 0;
    std::string context, checksum, depthView;
    int format = 0;
    bool depthOn = false, depthWrite = false, stencilOn = false;
    int depthFunc = 0, stencilFunc = 0, stencilPass = 0;
    unsigned ref = 0;
};

// A draw's line of the log's tail ("Tail 2982: Draw 6 x1, context ..., PS ... (checksum), target ... WxH format F, ..., stencil R; depth view WxH,
// depth test func 4, stencil test off func 8 pass 1, ..."; skin.cpp's Tail()).
bool ParseTail(const std::string& line, LoggedDraw& d) {
    const size_t t = line.find("] Tail ");
    if (t == std::string::npos)
        return false;
    const char* p = line.c_str() + t + 7;
    char* end = nullptr;
    const long n = std::strtol(p, &end, 10);
    if (end == p || *end != ':')
        return false;
    p = end + 1;
    while (*p == ' ')
        ++p;
    const char* space = std::strchr(p, ' ');
    if (!space || std::strncmp(p, "Draw", 4) != 0)
        return false;
    d.n = static_cast<int>(n);
    d.type.assign(p, space);
    d.count = static_cast<unsigned>(std::strtoul(space + 1, nullptr, 10));
    auto after = [&](const char* key) -> const char* {
        const size_t at = line.find(key);
        return at == std::string::npos ? nullptr : line.c_str() + at + std::strlen(key);
    };
    const char* ctx = after(", context ");
    const char* ps = after(" PS ");
    const char* target = after(", target ");
    const char* stencil = after(", stencil ");
    const char* view = after("; depth view ");
    const char* depth = after(", depth ");
    const char* test = after(", stencil test ");
    if (!ctx || !ps || !target || !stencil || !view || !depth || !test)
        return false;
    d.context.assign(ctx, std::strcspn(ctx, ","));
    if (const char* open = std::strchr(ps, '('))
        d.checksum.assign(open + 1, std::strcspn(open + 1, ")"));
    if (const char* format = std::strstr(target, " format "))
        d.format = std::atoi(format + 8);
    d.ref = static_cast<unsigned>(std::strtoul(stencil, nullptr, 10));
    d.depthView.assign(view, std::strcspn(view, ","));
    d.depthOn = std::strncmp(depth, "test", 4) == 0;
    d.depthWrite = std::strncmp(depth + (d.depthOn ? 4 : 3), "+write", 6) == 0;
    if (const char* f = std::strstr(depth, "func "))
        d.depthFunc = std::atoi(f + 5);
    d.stencilOn = std::strncmp(test, "on", 2) == 0;
    if (const char* f = std::strstr(test, "func "))
        d.stencilFunc = std::atoi(f + 5);
    if (const char* s = std::strstr(test, "pass "))
        d.stencilPass = std::atoi(s + 5);
    return true;
}

// The draw's depth-stencil state as logged (the masks aren't logged: the game's 0xFF; nor the fail ops: KEEP, as the mark's own line will say).
D3D11_DEPTH_STENCIL_DESC DescFrom(const LoggedDraw& d) {
    D3D11_DEPTH_STENCIL_DESC s = AsLogged(d.depthOn, d.depthWrite, d.depthFunc, d.stencilOn, d.stencilFunc, d.stencilPass);
    return s;
}

void RowReplay() {
    struct Replay {
        const char* log;
        const char* what;
        int glass;
        unsigned glassCount;
        std::vector<int> kept;
        int ends;
        int sun;  // the sun's yellow glare quads among them
    };
    const Replay replays[] = {
        {"bf3vr_1116_1325_glarehunt.log", "the sun's glares, 2026-11-16 (glass Tail 2981)", 2981, 150, {2982, 2983, 2984, 2985, 2986, 2987}, 2988, 2},
        {"bf3vr_1105_1342.log", "the ACOG, 2026-11-05 (glass Tail 2010; the fibre and reticle after it)", 2010, 72, {2013, 2014, 2015, 2017}, 2018, 0},
    };
    const char* const kGhost = "b2c7fb2369dbfa58";     // shaders.cpp kLensFlare: returned before the guard
    const char* const kSunYellow = "e50685070c30565d";  // effects.cpp kSunGlarePs: dimmed after the guard
    for (const Replay& r : replays) {
        std::string text, where;
        const char* id = &r == &replays[0] ? "g7a" : "g7b";
        if (!SlurpLog(r.log, text, where)) {
            char said[256];
            std::snprintf(said, sizeof(said), "the logged frame replayed: build\\logs\\%s not found (the owner's PC only)", r.log);
            Skip(id, said);
            continue;
        }
        std::vector<LoggedDraw> draws;
        for (size_t at = 0; at < text.size();) {
            const size_t end = text.find('\n', at);
            const std::string line = text.substr(at, end == std::string::npos ? std::string::npos : end - at);
            LoggedDraw d;
            if (ParseTail(line, d))
                draws.push_back(d);
            if (end == std::string::npos)
                break;
            at = end + 1;
        }
        size_t glass = draws.size();
        for (size_t i = 0; i < draws.size(); ++i)
            if (draws[i].n == r.glass && draws[i].type == "DrawIndexed" && draws[i].count == r.glassCount) {
                glass = i;
                break;
            }
        if (glass == draws.size()) {
            Report(id, r.what, false, "%s: %zu draws read, the glass's line not found", where.c_str(), draws.size());
            continue;
        }
        std::map<std::string, int> keys;
        auto key = [&](const std::string& s) -> const void* {
            if (s == "0x0")
                return nullptr;
            const auto it = keys.emplace(s, static_cast<int>(keys.size()) + 1).first;
            return reinterpret_cast<const void*>(static_cast<uintptr_t>(0x1000 * it->second));
        };
        const LoggedDraw& g = draws[glass];
        D3D11_DEPTH_STENCIL_DESC m{};
        UINT mref = 0;
        const char* why = nullptr;
        const bool markable = scopeglare::MarkVariant(DescFrom(g), g.ref, scopeglare::kLeftBit, m, mref, why);
        scopeglare::Mark mark{key("ctx " + g.context), key(g.depthView), scopeglare::kLeftBit, 0, markable};
        std::vector<int> kept;
        int ends = -1, sun = 0, ghosts = 0, guarded = 0;
        for (size_t i = glass + 1; i < draws.size() && i < glass + 60 && mark.open; ++i) {
            const LoggedDraw& d = draws[i];
            if (d.type != "Draw" || d.count != 6)
                continue;  // (only Draw0/Draw1 make the guard, for 6 vertices)
            if (d.checksum == kGhost) {
                ++ghosts;  // (LensFlare returned first)
                continue;
            }
            ++guarded;
            const scopeglare::Verdict v = scopeglare::OnDraw(mark, key("ctx " + d.context), key(d.depthView), scopeglare::GlareLike(6, DescFrom(d)),
                                                              d.format == DXGI_FORMAT_R16G16B16A16_FLOAT, false);
            if (v == scopeglare::kKeptOff) {
                kept.push_back(d.n);
                sun += d.checksum == kSunYellow;
            } else if (v == scopeglare::kClosed) {
                ends = d.n;
            }
        }
        std::string list;
        for (int n : kept)
            list += (list.empty() ? "" : " ") + std::to_string(n);
        Report(id, r.what, markable && kept == r.kept && ends == r.ends && sun == r.sun,
               "%s: %zu draws; the glass's state (stencil %s, func %d, pass %d, ref %u) %s (write %02X, ref %02X); kept off: %s (wanted %zu); the ghost "
               "gone before %d; the sun's yellow kept off %d; the mark ended at %d (wanted %d)",
               where.c_str(), draws.size(), g.stencilOn ? "on" : "off", g.stencilFunc, g.stencilPass, g.ref, markable ? "markable" : "NOT MARKABLE",
               m.StencilWriteMask, mref, list.empty() ? "none" : list.c_str(), r.kept.size(), ghosts, sun, ends, r.ends);
        (void)guarded;
    }
}

// ---- g8: an eye pair on a grid ----
constexpr int kN = 128;
struct Eye {
    std::vector<uint8_t> s = std::vector<uint8_t>(kN * kN, 0);
    std::vector<float> d = std::vector<float>(kN * kN, 1.0f);
};
using Mask = std::vector<char>;

bool DepthPasses(const D3D11_DEPTH_STENCIL_DESC& st, float z, float stored) {
    if (!st.DepthEnable)
        return true;
    switch (st.DepthFunc) {
    case D3D11_COMPARISON_NEVER: return false;
    case D3D11_COMPARISON_LESS: return z < stored;
    case D3D11_COMPARISON_EQUAL: return z == stored;
    case D3D11_COMPARISON_LESS_EQUAL: return z <= stored;
    case D3D11_COMPARISON_GREATER: return z > stored;
    case D3D11_COMPARISON_NOT_EQUAL: return z != stored;
    case D3D11_COMPARISON_GREATER_EQUAL: return z >= stored;
    default: return true;
    }
}

// One draw over the pixels cover says, at depth z, its pixel shader discarding where discard says (no test's writes there); drawn: where its colour
// reached the picture (both tests passed).
template <class Cover, class Z, class Discard>
Mask DrawOn(Eye& e, const D3D11_DEPTH_STENCIL_DESC& st, UINT ref, Cover cover, Z z, Discard discard) {
    Mask drawn(kN * kN, 0);
    for (int y = 0; y < kN; ++y)
        for (int x = 0; x < kN; ++x) {
            if (!cover(x, y) || discard(x, y))
                continue;
            const int i = y * kN + x;
            const float zz = z(x, y);
            const bool stencilPasses = scopeglare::StencilPasses(st, true, ref, e.s[i]);
            const bool depthPasses = DepthPasses(st, zz, e.d[i]);
            e.s[i] = scopeglare::StencilAfter(st, true, ref, e.s[i], depthPasses);
            if (stencilPasses && depthPasses) {
                if (st.DepthEnable && st.DepthWriteMask == D3D11_DEPTH_WRITE_MASK_ALL)
                    e.d[i] = zz;
                drawn[i] = 1;
            }
        }
    return drawn;
}

struct EyeResult {
    Mask lens, fibre, marked;
    std::vector<Mask> glares;
    std::vector<uint8_t> beforeGlares;
};

// An eye's pass as logged: its clears (or none), the full-screen REPLACE 0, the world, the gun at 32, the motion blur reading 32, the transparents at 2,
// the glass at 32 (with the mark when mod), the ACOG's fibre at 32 after it, three glare quads (kept off when mod).
EyeResult DrawEye(Eye& e, int cx, int cy, bool clears, bool mod, UINT8 bit) {
    EyeResult r;
    const auto all = [](int, int) { return true; };
    const auto none = [](int, int) { return false; };
    if (clears) {
        std::fill(e.d.begin(), e.d.end(), 1.0f);
        std::fill(e.s.begin(), e.s.end(), static_cast<uint8_t>(0));
        std::fill(e.s.begin(), e.s.end(), static_cast<uint8_t>(1));  // (the stencil cleared to 1 after)
        const D3D11_DEPTH_STENCIL_DESC full = AsLogged(false, false, 8, true, 8, 3);
        DrawOn(e, full, 0, all, [](int, int) { return 0.0f; }, none);
    }
    // The world: depth from 0.5 (top) to 0.9 (bottom), no stencil.
    DrawOn(e, AsLogged(true, true, 2, false, 8, 1), 0, all, [](int, int y) { return 0.5f + 0.4f * y / kN; }, none);
    const auto r2 = [cx, cy](int x, int y) { return (x - cx) * (x - cx) + (y - cy) * (y - cy); };
    const D3D11_DEPTH_STENCIL_DESC gun = AsLogged(true, true, 4, true, 8, 3);
    // The gun's body away from the sight, its sight's rim round the glass, and a nearer part over the glass's top (a notch in the lens).
    DrawOn(e, gun, 32, [](int x, int y) { return x >= 10 && x < 40 && y >= 96 && y < 124; }, [](int, int) { return 0.06f; }, none);
    DrawOn(e, gun, 32, [&](int x, int y) { return r2(x, y) >= 20 * 20 && r2(x, y) < 26 * 26; }, [](int, int) { return 0.04f; }, none);
    DrawOn(e, gun, 32, [cx, cy](int x, int y) { return x >= cx - 4 && x < cx + 4 && y >= cy - 22 && y < cy - 12; }, [](int, int) { return 0.02f; }, none);
    // The motion blur: reads the stencil (NOT_EQUAL 32), writes nothing.
    DrawOn(e, AsLogged(false, true, 2, true, 6, 1), 32, all, [](int, int) { return 0.0f; }, none);
    // The transparents: GREATER_EQUAL 2, REPLACE, depth tested.
    DrawOn(e, AsLogged(true, false, 4, true, 7, 3), 2, [](int x, int y) { return y < 24 || (x >= 24 && x < 56 && y >= 88); }, [](int, int) { return 0.3f; }, none);
    // The glass: the disc (radius 20) at 0.045, its lens shader discarding its outer band (18 and out); ALWAYS REPLACE 32, depth tested, not written.
    const D3D11_DEPTH_STENCIL_DESC glass = AsLogged(true, false, 4, true, 8, 3);
    D3D11_DEPTH_STENCIL_DESC state = glass;
    UINT ref = 32;
    if (mod) {
        const char* why = nullptr;
        scopeglare::MarkVariant(glass, 32, bit, state, ref, why);
    }
    r.lens = DrawOn(e, state, ref, [&](int x, int y) { return r2(x, y) < 20 * 20; }, [](int, int) { return 0.045f; },
                    [&](int x, int y) { return r2(x, y) >= 18 * 18; });
    // The ACOG's fibre after it: a strip over the lens's top at 0.03, ALWAYS REPLACE 32 (the game's masks).
    r.fibre = DrawOn(e, glass, 32, [cx, cy](int x, int y) { return x >= cx - 10 && x < cx + 10 && y >= cy - 9 && y < cy - 7; }, [](int, int) { return 0.03f; },
                     none);
    r.marked.assign(kN * kN, 0);
    for (int i = 0; i < kN * kN; ++i)
        r.marked[i] = (e.s[i] & bit) != 0;
    r.beforeGlares = e.s;
    // The glares: the sun's yellow over everything at the near plane, a ghost round the lens, a lamp's glare behind the near things (0.6).
    const D3D11_DEPTH_STENCIL_DESC glare = AsLogged(true, false, 4, false, 8, 1);
    const D3D11_DEPTH_STENCIL_DESC glareState = mod ? scopeglare::KeptOff(glare, bit) : glare;
    const UINT glareRef = mod ? bit : 0;
    r.glares.push_back(DrawOn(e, glareState, glareRef, all, [](int, int) { return 0.0f; }, none));
    r.glares.push_back(DrawOn(e, glareState, glareRef, [cx, cy](int x, int y) { return x >= cx - 30 && x < cx + 30 && y >= cy - 30 && y < cy + 30; },
                              [](int, int) { return 0.0f; }, none));
    r.glares.push_back(DrawOn(e, glareState, glareRef, all, [](int, int) { return 0.6f; }, none));
    return r;
}

int Count(const Mask& m) {
    return static_cast<int>(std::count(m.begin(), m.end(), 1));
}

// The checks on one eye: the mark exactly the lens's drawn pixels less the fibre's, the glares kept off exactly there, the stencil unchanged by them,
// the game's own bits and the depth as the game's.
bool EyeAsWanted(const EyeResult& mod, const EyeResult& game, const Eye& em, const Eye& eg, UINT8 bit, std::string& said) {
    int markWrong = 0, glareWrong = 0, stencilChanged = 0, gameBits = 0, depthWrong = 0, lensWrong = 0, overlap = 0;
    for (int i = 0; i < kN * kN; ++i) {
        const bool want = mod.lens[i] && !mod.fibre[i];
        overlap += mod.lens[i] && mod.fibre[i];
        markWrong += (mod.marked[i] != 0) != want;
        lensWrong += mod.lens[i] != game.lens[i];
        for (size_t k = 0; k < mod.glares.size(); ++k)
            glareWrong += (mod.glares[k][i] != 0) != (game.glares[k][i] && !mod.marked[i]);
        stencilChanged += em.s[i] != mod.beforeGlares[i];
        gameBits += (em.s[i] & 0x3F) != (eg.s[i] & 0x3F) || (eg.s[i] & scopeglare::kOurBits);
        depthWrong += em.d[i] != eg.d[i];
    }
    const int lens = Count(mod.lens), marked = Count(mod.marked), sunKept = Count(game.glares[0]) - Count(mod.glares[0]);
    char line[400];
    std::snprintf(line, sizeof(line),
                  "bit %02X: the lens drawn on %d pixels (as the game's: %d differ), %d of them under the fibre after it, %d marked (%d wrong); the sun's quad "
                  "kept off %d, glare pixels wrong %d; the stencil changed by the glares %d; the game's bits otherwise %d, the depth %d",
                  bit, lens, lensWrong, overlap, marked, markWrong, sunKept, glareWrong, stencilChanged, gameBits, depthWrong);
    said = line;
    return lens > 300 && overlap > 0 && marked == lens - overlap && sunKept == marked && markWrong == 0 && lensWrong == 0 && glareWrong == 0 &&
           stencilChanged == 0 && gameBits == 0 && depthWrong == 0;
}

void RowGrid() {
    // The left eye, then the right after its own clears, its lens 6 pixels to the left.
    Eye modEye, gameEye;
    const EyeResult leftMod = DrawEye(modEye, 64, 64, true, true, scopeglare::kLeftBit);
    const EyeResult leftGame = DrawEye(gameEye, 64, 64, true, false, scopeglare::kLeftBit);
    std::string leftSaid;
    const bool left = EyeAsWanted(leftMod, leftGame, modEye, gameEye, scopeglare::kLeftBit, leftSaid);
    // (Kept for the right eye without a clear between.)
    const Eye leftEndMod = modEye, leftEndGame = gameEye;
    const EyeResult rightMod = DrawEye(modEye, 58, 64, true, true, scopeglare::kRightBit);
    const EyeResult rightGame = DrawEye(gameEye, 58, 64, true, false, scopeglare::kRightBit);
    std::string rightSaid;
    const bool right = EyeAsWanted(rightMod, rightGame, modEye, gameEye, scopeglare::kRightBit, rightSaid);
    int leftBitsLeft = 0;
    for (uint8_t s : modEye.s)
        leftBitsLeft += (s & scopeglare::kLeftBit) != 0;
    // No clear between the eyes: the left's marks still there, the right's glares kept off at its own lens only.
    Eye noClearMod = leftEndMod, noClearGame = leftEndGame;
    const EyeResult ncMod = DrawEye(noClearMod, 58, 64, false, true, scopeglare::kRightBit);
    const EyeResult ncGame = DrawEye(noClearGame, 58, 64, false, false, scopeglare::kRightBit);
    int leftStill = 0, keptWrong = 0, keptAtLeftOnly = 0;
    for (int i = 0; i < kN * kN; ++i) {
        const bool leftMark = (ncMod.beforeGlares[i] & scopeglare::kLeftBit) != 0, rightMark = (ncMod.beforeGlares[i] & scopeglare::kRightBit) != 0;
        leftStill += leftMark;
        for (size_t k = 0; k < ncMod.glares.size(); ++k) {
            const bool keptOff = ncGame.glares[k][i] && !ncMod.glares[k][i];
            keptWrong += keptOff != (ncGame.glares[k][i] && rightMark);
            keptAtLeftOnly += keptOff && leftMark && !rightMark;
        }
    }
    Report("g8", "a 128x128 eye pair drawn as logged: the glares kept off exactly where the lens was drawn (less where the fibre after it covered it: the "
                 "known limit), the stencil unchanged by them, the game's own bits and depth as the game alone draws them; the right eye after its own "
                 "clears its own lens only; with no clear between the eyes, the left's bit keeps nothing off in the right eye",
           left && right && leftBitsLeft == 0 && leftStill > 0 && keptWrong == 0 && keptAtLeftOnly == 0,
           "left %s; right %s; the left's bit after the right's clears on %d pixels; no clear between: the left's marks on %d pixels, the right's glares "
           "kept off wrong %d, at the left's marks alone %d",
           leftSaid.c_str(), rightSaid.c_str(), leftBitsLeft, leftStill, keptWrong, keptAtLeftOnly);
}

// ---- g9: the kept-off state ----
void RowKeptOffState() {
    int wrong = 0, cases = 0;
    std::string first;
    const D3D11_COMPARISON_FUNC depthFuncs[] = {D3D11_COMPARISON_LESS_EQUAL, D3D11_COMPARISON_LESS, D3D11_COMPARISON_ALWAYS, D3D11_COMPARISON_GREATER_EQUAL};
    for (D3D11_COMPARISON_FUNC f : depthFuncs)
        for (int depthOn = 0; depthOn <= 1; ++depthOn)
            for (UINT8 bit : {scopeglare::kLeftBit, scopeglare::kRightBit}) {
                D3D11_DEPTH_STENCIL_DESC g = AsLogged(depthOn != 0, false, f, false, 8, 1);
                const D3D11_DEPTH_STENCIL_DESC k = scopeglare::KeptOff(g, bit);
                const bool fields = k.DepthEnable == g.DepthEnable && k.DepthWriteMask == g.DepthWriteMask && k.DepthFunc == g.DepthFunc && k.StencilEnable &&
                                    k.StencilReadMask == bit && k.StencilWriteMask == 0;
                ++cases;
                if (!fields) {
                    ++wrong;
                    if (first.empty())
                        first = "its fields";
                    continue;
                }
                for (int s = 0; s < 256; ++s)
                    for (int front = 0; front <= 1; ++front)
                        for (int depthPasses = 0; depthPasses <= 1; ++depthPasses) {
                            ++cases;
                            const bool passes = scopeglare::StencilPasses(k, front != 0, bit, static_cast<UINT8>(s));
                            const UINT8 after = scopeglare::StencilAfter(k, front != 0, bit, static_cast<UINT8>(s), depthPasses != 0);
                            if (passes != ((s & bit) == 0) || after != s) {
                                ++wrong;
                                if (first.empty()) {
                                    char one[96];
                                    std::snprintf(one, sizeof(one), "bit %02X stored %02X: passes %d, after %02X", bit, s, passes ? 1 : 0, after);
                                    first = one;
                                }
                            }
                        }
            }
    Report("g9", "the kept-off state: the game's depth test, the stencil read on the eye's bit alone, passing exactly where it is clear, nothing written",
           wrong == 0, "%d of %d cases wrong%s%s", wrong, cases, first.empty() ? "" : "; first: ", first.c_str());
}

// ---- g10: the scope's own lens flares ----
void RowOwnFlares() {
    using scopeglare::FlareWhy;
    struct Case {
        int mode;
        uint32_t flare, reads, live;
        int written;
        bool write;
        uint8_t value;
        FlareWhy why;
    };
    const Case cases[] = {
        {0, 0x1000, 0x2000, 0x2000, 0, false, 0, FlareWhy::kOff},
        {1, 0x1000, 0x2000, 0x2000, 0, false, 0, FlareWhy::kOff},
        {0, 0x1000, 0x2000, 0x2000, 1, true, 0, FlareWhy::kOff},          // the mode taken away: back to 0
        {1, 0, 0, 0, 1, true, 0, FlareWhy::kOff},                         // (nothing read when not wanted)
        {2, 0, 0, 0x2000, 0, false, 0, FlareWhy::kNoObject},
        {2, 0x1000, 0x3000, 0x2000, 0, false, 0, FlareWhy::kOtherSettings},
        {2, 0x1000, 0x2000, 0, 0, false, 0, FlareWhy::kOtherSettings},    // no live settings
        {2, 0x1000, 0, 0, 0, false, 0, FlareWhy::kOtherSettings},         // nothing read (a fault reads 0): never "the same"
        {2, 0x1000, 0x2000, 0x2000, 0, true, 1, FlareWhy::kOn},
        {2, 0x1000, 0x2000, 0x2000, 1, false, 1, FlareWhy::kOn},
        {2, 0x1000, 0x3000, 0x2000, 1, true, 0, FlareWhy::kOtherSettings},  // on, then its object reads others': off again
        {2, 0, 0, 0x2000, 1, true, 0, FlareWhy::kNoObject},
    };
    int wrong = 0;
    std::string list;
    for (const Case& c : cases) {
        const scopeglare::FlareStep s = scopeglare::StepOwnFlares(c.mode, c.flare, c.reads, c.live, c.written);
        if (s.write != c.write || s.value != c.value || s.why != c.why) {
            ++wrong;
            char one[96];
            std::snprintf(one, sizeof(one), "%smode %d written %d: write %d value %d why %d", list.empty() ? "" : ", ", c.mode, c.written, s.write ? 1 : 0, s.value,
                          static_cast<int>(s.why));
            list += one;
        }
    }
    // A run as the dispatches would make it: modes 2, 2, 0, 0, 2 with the object as it should be: written at the 1st, 3rd and 5th only.
    const int modes[] = {2, 2, 0, 0, 2};
    int written = 0, writes = 0, writeAt = 0;
    for (int i = 0; i < 5; ++i) {
        const scopeglare::FlareStep s = scopeglare::StepOwnFlares(modes[i], 0x1000, 0x2000, 0x2000, written);
        if (s.write) {
            written = s.value;
            ++writes;
            writeAt |= 1 << i;
        }
    }
    const bool run = writes == 3 && writeAt == 0x15 && written == 1;
    Report("g10", "the scope's own lens flares: on only for \"scopeglare 2\" with its flare object made and reading the second's own live settings; written "
                  "only on a change; off again with the mode or the object",
           wrong == 0 && run, "%d of %d wrong%s%s; a run 2 2 0 0 2: %d writes (at %X), left %d", wrong, static_cast<int>(sizeof(cases) / sizeof(cases[0])),
           list.empty() ? "" : ": ", list.c_str(), writes, writeAt, written);
}

// ---- g11: the wiring ----
// The text of a function's body: from its signature's opening brace to the closing one at the line's start.
std::string Body(const std::string& code, const char* signature) {
    const size_t at = code.find(signature);
    if (at == std::string::npos)
        return std::string();
    const size_t open = code.find('{', at);
    const size_t close = open == std::string::npos ? open : code.find("\n}", open);
    return close == std::string::npos ? std::string() : code.substr(at, close + 2 - at);
}
bool InOrder(const std::string& body, std::initializer_list<const char*> parts) {
    size_t at = 0;
    for (const char* p : parts) {
        const size_t found = body.find(p, at);
        if (found == std::string::npos)
            return false;
        at = found + std::strlen(p);
    }
    return true;
}

void RowWiring() {
    std::string effects, zoom, view, shaders;
    if (!SlurpSource("src\\effects.cpp", effects) || !SlurpSource("src\\scopezoom.cpp", zoom) || !SlurpSource("src\\scopeview.cpp", view) ||
        !SlurpSource("src\\shaders.cpp", shaders)) {
        Skip("g11", "the wiring: the sources not found beside the build folder nor in the working folder");
        return;
    }
    const char* const ghostReturn = "if (HiddenPs(c) || LensFlare(c, count))\n        return;\n";
    const char* const guard = "    scopezoom::GlareGuard keptOff(c, count);";
    bool hooks = Has(effects, "#include \"scopezoom.h\"");
    for (const char* draw : {"void STDMETHODCALLTYPE Draw0(", "void STDMETHODCALLTYPE Draw1("}) {
        const std::string body = Body(effects, draw);
        hooks = hooks && InOrder(body, {ghostReturn, guard, "if (SunGlare(c, count)) {"}) &&
                body.find(ghostReturn) + std::strlen(ghostReturn) == body.find(guard);
    }
    const bool sunAndGhost = Has(effects, "constexpr float kSunGlare = 0.35f;") && Has(shaders, "0xb2c7fb2369dbfa58");
    const std::string begin = Body(zoom, "bool Begin(ID3D11DeviceContext* c, const Lens& lens, bool* marked)");
    const std::string end = Body(zoom, "void End(ID3D11DeviceContext* c)");
    const std::string guardEnd = Body(zoom, "GlareGuard::~GlareGuard()");
    const std::string frame = Body(zoom, "void GlareFrame()");
    const std::string onFrame = Body(zoom, "void OnFrame()");
    const bool marks = InOrder(begin, {"c->OMSetBlendState(g.blend, none, 0xFFFFFFFF);", "MarkLens(c, dsv, lens, kept);\n                begun = true;"});
    const bool putBack = Has(end, "if (kept.marked)") && Has(end, "c->OMSetDepthStencilState(kept.dss, kept.stencilRef);") && Has(end, "SafeRelease(kept.dss);") &&
                         Has(guardEnd, "ctx_->OMSetDepthStencilState(game_, ref_);");
    const bool frameEnd = Has(onFrame, "GlareFrame();") && Has(frame, "CloseMarkLocked();") && Has(frame, "ReadGlareWord(now);");
    const std::string dispatch = Body(view, "void __fastcall DispatchHook(");
    const std::string settings = Body(view, "bool OwnSettings(uint8_t* second)");
    const bool flares = InOrder(dispatch, {"ApplyOwnFlares(g_second);", "g_dispatch(g_second, nullptr, &own, &a, &b);"}) &&
                        Has(settings, "own[0x1BE] = 0;") && Has(settings, "own[0x1C1] = 0;");
    Report("g11", "the wiring: the Draw hooks' guard after the ghost's removal and before the sun's dimming (35% kept, the ghost still removed); the mark "
                  "just before the lens is begun, the glass's state back at End and the game's after each glare, a mark ended at the frame's end; the "
                  "flares set before the second's dispatch, its settings made with them off",
           hooks && sunAndGhost && marks && putBack && frameEnd && flares,
           "effects.cpp %d (the sun and the ghost %d); scopezoom.cpp marks %d, puts back %d, the frame's end %d; scopeview.cpp %d", hooks, sunAndGhost, marks,
           putBack, frameEnd, flares);
}

}  // namespace

int main() {
    RowWord();
    RowChain();
    RowWanted();
    RowDepthViews();
    RowMarkVariant();
    RowKeptOffDraws();
    RowReplay();
    RowGrid();
    RowKeptOffState();
    RowOwnFlares();
    RowWiring();
    std::printf("%d checks, %d failed\n", g_counted, g_failed);
    return g_failed;
}
