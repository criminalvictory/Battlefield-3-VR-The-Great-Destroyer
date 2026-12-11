// weapon.txt's words (src/weaponwords.h) and the reader's chain (src/skin.cpp's ReadWeaponSelection), without the game:
//   w1  WordAt: a word found only where it stands alone (at the line's start or after a space, a tab or a sign; before a space, a number's point, a CR or
//       the line's end), never inside another word ("fxhold 1" has no "xhold") nor glued to one by an underscore (a clip's name: "sound bolt_xhold"),
//       the first standing alone after one inside it, a null line or word none
//   w2  the reader's chain, read from src\skin.cpp (run from the project folder): each handler's word in its order (std::strstr's way, WordAt's way, the
//       eye passes' table, the pose tries' table); every word's own line ("word 1") taken by its own handler, the first in the chain to find it; no word
//       with two handlers; the review's lines of 2026-11-25: "fxhold 1" the eye passes' A/B, "xhold 2" and "xhold 0" the test's X held
//   w3  the chain as it was before that review (xhold found std::strstr's way): "fxhold 1" taken by xhold, so w2 would have found it
//   w4  tools\weaponkeep.ps1's words never carried from the weapon.txt a film found ($wkOnce): filmtrigger and xhold among them (each acts at every read
//       with its line: one left over held X, or fired, again at every film write)
//   w5  the clips the mod plays (tools\gamesounds.cpp's g_cuts and g_modClips, each by the name sounds::Play takes: its part and its shape, a "generic"
//       one its part alone), each written as weapon.txt's "sound <clip>" line: none taken by a word read standing alone (the review of 2026-12-02: the
//       M98B's word "m98b" took "sound bolt_up_m98b" as "m98b 1", the clip never played and the M98B made the mod's; "scarh" the same with
//       "sound bolt_scarh"); every clip of a gun whose word is read standing alone taken by the sound handler. (The loose magazines' landing clips,
//       "..._loose", are taken by "loose", a word found std::strstr's way: said with the numbers, the reader's own since before this row.)
//   w6  a word's line with more words after its number (the review of lane-seat3-1202: "seatarms 1 any", the gunner's arms in any seat the player
//       controls): taken by its own handler, never by a word earlier in the chain found in what follows (skipped where the sources have no "seatarms")
//   w7  the base grip's switch (the magazine held by its base, lane-magbase-1209): "magbase 0" (magazines held only the old way), "magbase 1" and
//       "magbase 1 <split>" taken by its own handler (skipped where the sources have no "magbase")
//   w8  the base grip's default, off again since 0.1.23 (the owner, 2026-12-11: "it needs more work", for the polishing stage; on in 0.1.22):
//       skin.cpp's read with no "magbase" line off ("int magBase = 0;"), its reset with no weapon.txt off ("handmag::SetBaseGrip(false, 0.5f);"),
//       neither written on, and the word alone still on (its handler sets 1 before it reads the number) (skipped where the sources have no "magbase")
// Usage: weaponwordstest   (from the project folder: it reads src\skin.cpp, tools\weaponkeep.ps1 and tools\gamesounds.cpp)
// The exit code is the number of failed checks.

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/weaponwords.h"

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

std::string ReadText(const char* path) {
    std::string text;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return text;
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        text.append(buffer, n);
    std::fclose(f);
    std::string out;  // (CRs out: the source's lines as the compiler reads them)
    out.reserve(text.size());
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}

// ---- w1: WordAt ----
long At(const char* line, const char* word) {
    const char* at = weaponwords::WordAt(line, word);
    return at ? static_cast<long>(at - line) : -1;
}
void RowWordAt() {
    struct Case {
        const char* line;
        long at;  // where "xhold" stands alone, -1 nowhere
    };
    const Case cases[] = {
        {"xhold 2", 0},        {"xhold", 0},          {"xhold\r", 0},      {"  xhold\t0.5", 2},   {"-xhold 1", 1},       {"fxhold 1", -1},
        {"fxhold", -1},        {"xholds 1", -1},      {"xhold2", -1},      {"1xhold 2", -1},      {"fxhold 1 xhold 2", 9}, {"fxholdxhold 2", -1},
        {"standin 1 -70", -1}, {"", -1},
        // (Glued to a name by an underscore: a clip's, "<part>_<gun>", or a gun's word before one; one standing alone after them.)
        {"sound bolt_xhold", -1}, {"sound xhold_bolt", -1}, {"xhold_2", -1}, {"_xhold 2", -1}, {"sound bolt_xhold xhold 2", 17},
    };
    int wrong = 0;
    std::string list;
    for (const Case& c : cases) {
        const long got = At(c.line, "xhold");
        if (got != c.at) {
            ++wrong;
            char one[96];
            std::snprintf(one, sizeof(one), "%s\"%s\" at %ld (wanted %ld)", list.empty() ? "" : ", ", c.line, got, c.at);
            list += one;
        }
    }
    const bool nulls = !weaponwords::WordAt(nullptr, "xhold") && !weaponwords::WordAt("xhold 2", "") && !weaponwords::WordAt("xhold 2", nullptr);
    Report("w1", "WordAt: a word only where it stands alone, never inside another (\"fxhold 1\" has no \"xhold\") nor glued on by an underscore "
                 "(\"sound bolt_xhold\"), the first alone after one inside",
           wrong == 0 && nulls, "%d of %d lines found wrong%s%s; a null line, an empty or null word: %s", wrong, static_cast<int>(sizeof(cases) / sizeof(cases[0])),
           list.empty() ? "" : ": ", list.c_str(), nulls ? "none found" : "FOUND");
}

// ---- w2, w3: the reader's chain ----
struct Handler {
    std::string word;
    bool alone = false;  // found by WordAt (standing alone), else std::strstr's way
    int line = 0;        // in src\skin.cpp
};

// Each handler of ReadWeaponSelection's chain in its order, from the loop over the file's lines to the generic tail (the "watch" and "pass" lines, which
// take whatever is left). The chain's ways of finding a word: std::strstr(line, "word"), weaponwords::WordAt(line, "word"), the eye passes' table
// (Word words[]: each name by std::strstr), the pose tries' table (kTries: each by std::strstr).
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
    auto quoted = [&](size_t at, std::string& word) {  // the string literal starting at at (its opening quote): its end, or npos
        if (at >= code.size() || code[at] != '"')
            return std::string::npos;
        const size_t end = code.find('"', at + 1);
        if (end == std::string::npos)
            return end;
        word = code.substr(at + 1, end - at - 1);
        return end + 1;
    };
    // A table's names, in order: each string literal from its opening brace to its "};".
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

// The handler that takes a line: the first in the chain to find its word, -1 none.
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
const char* WordOf(const std::vector<Handler>& chain, int k) {
    return k >= 0 && k < static_cast<int>(chain.size()) ? chain[k].word.c_str() : "nothing";
}

void RowChain(const std::string& code) {
    const std::vector<Handler> chain = ReadChain(code);
    // The words every build of the chain has had since the review (each kind of handler among them).
    const char* const known[] = {"bodystereo", "filmtrigger", "xhold", "standin", "fxhold", "hudscale", "forceheadless", "stretchcheck", "posefilter",
                                 "poserate", "heldtest", "dump"};
    int missing = 0;
    std::string missed;
    for (const char* k : known)
        if (Own(chain, k) < 0) {
            ++missing;
            missed += missed.empty() ? k : std::string(", ") + k;
        }
    const int xh = Own(chain, "xhold"), fx = Own(chain, "fxhold");
    const bool xholdAlone = xh >= 0 && chain[xh].alone;
    // Every word's own line taken by its own handler; no word with two handlers.
    int wrong = 0, twice = 0;
    std::string wrongList, twiceList;
    for (size_t k = 0; k < chain.size(); ++k) {
        const int own = Own(chain, chain[k].word.c_str());
        if (own != static_cast<int>(k)) {
            ++twice;
            char one[128];
            std::snprintf(one, sizeof(one), "%s%s (lines %d and %d)", twiceList.empty() ? "" : ", ", chain[k].word.c_str(), chain[own].line, chain[k].line);
            twiceList += one;
            continue;
        }
        const std::string line = chain[k].word + " 1";
        const int taker = Taker(chain, line.c_str());
        if (taker != own) {
            ++wrong;
            char one[160];
            std::snprintf(one, sizeof(one), "%s\"%s\" (line %d) taken by %s (line %d)", wrongList.empty() ? "" : ", ", line.c_str(), chain[k].line,
                          WordOf(chain, taker), taker >= 0 ? chain[taker].line : 0);
            wrongList += one;
        }
    }
    const int fxTaker = Taker(chain, "fxhold 1"), xhTaker = Taker(chain, "xhold 2"), xhStop = Taker(chain, "xhold 0");
    Report("w2", "the reader's chain: every word's own line taken by its own handler, none with two; \"fxhold 1\" the eye passes', \"xhold 2\" the test's X held",
           chain.size() >= 150 && missing == 0 && xholdAlone && wrong == 0 && twice == 0 && fx >= 0 && fxTaker == fx && xh >= 0 && xhTaker == xh && xhStop == xh,
           "%d handlers read from src\\skin.cpp (xhold %s); %d known words missing%s%s; %d lines taken by another%s%s; %d words with two handlers%s%s; "
           "\"fxhold 1\" by %s, \"xhold 2\" by %s, \"xhold 0\" by %s",
           static_cast<int>(chain.size()), xh < 0 ? "not found" : xholdAlone ? "found standing alone" : "found std::strstr's way", missing,
           missed.empty() ? "" : ": ", missed.c_str(), wrong, wrongList.empty() ? "" : ": ", wrongList.c_str(), twice, twiceList.empty() ? "" : ": ",
           twiceList.c_str(), WordOf(chain, fxTaker), WordOf(chain, xhTaker), WordOf(chain, xhStop));

    // w3: the chain as it was (xhold by std::strstr, early): the eye passes' A/B taken by the test's X held.
    std::vector<Handler> old = chain;
    for (Handler& h : old)
        if (h.word == "xhold")
            h.alone = false;
    const int oldFx = Taker(old, "fxhold 1");
    int oldWrong = 0;
    for (size_t k = 0; k < old.size(); ++k)
        if (Own(old, old[k].word.c_str()) == static_cast<int>(k) && Taker(old, (old[k].word + " 1").c_str()) != static_cast<int>(k))
            ++oldWrong;
    Report("w3", "the chain as it was before the review (xhold std::strstr's way): \"fxhold 1\" taken by the test's X held, the one line taken by another",
           xh >= 0 && oldFx == xh && oldWrong == 1, "\"fxhold 1\" by %s; %d lines taken by another", WordOf(old, oldFx), oldWrong);
}

// ---- w4: the film scripts' words never carried ----
void RowKeep(const std::string& keep) {
    const size_t at = keep.find("$wkOnce = @(");
    const size_t end = at == std::string::npos ? at : keep.find(')', at);
    const std::string list = at == std::string::npos || end == std::string::npos ? std::string() : keep.substr(at, end - at + 1);
    const bool film = list.find("'filmtrigger'") != std::string::npos, x = list.find("'xhold'") != std::string::npos;
    Report("w4", "tools\\weaponkeep.ps1: filmtrigger and xhold never carried from the weapon.txt a film found ($wkOnce)", !list.empty() && film && x,
           "%s; filmtrigger %s, xhold %s", list.empty() ? "no $wkOnce line read" : list.c_str(), film ? "in it" : "NOT in it", x ? "in it" : "NOT in it");
}

// ---- w5: the clips' "sound" lines ----
struct Clip {
    std::string name, shape;
};
// The clips the mod plays (gamesounds' --list: each row of g_cuts and g_modClips, each name once), by the name sounds::Play takes (gamesounds'
// soundsName): "<part>_<shape>", a "generic" row's its part alone.
std::vector<Clip> ReadClips(const std::string& sounds) {
    std::vector<Clip> clips;
    for (const char* table : {"static const Cut g_cuts[] = {", "static const Cut g_modClips[] = {"}) {
        const size_t from = sounds.find(table);
        const size_t to = from == std::string::npos ? from : sounds.find("\n};", from);
        if (to == std::string::npos)
            continue;
        for (size_t at = sounds.find("\n    {\"", from); at != std::string::npos && at < to; at = sounds.find("\n    {\"", at + 1)) {
            const size_t p0 = at + 7, p1 = sounds.find('"', p0);                                     // its part
            const size_t s0 = p1 == std::string::npos ? p1 : sounds.find('"', p1 + 1);               // its shape's opening quote
            const size_t s1 = s0 == std::string::npos ? s0 : sounds.find('"', s0 + 1);
            if (s1 == std::string::npos || s1 > to || sounds.compare(p1, 3, "\", ") != 0)
                continue;
            const std::string part = sounds.substr(p0, p1 - p0), shape = sounds.substr(s0 + 1, s1 - s0 - 1);
            const std::string name = shape == "generic" ? part : part + "_" + shape;
            if (std::none_of(clips.begin(), clips.end(), [&](const Clip& c) { return c.name == name; }))
                clips.push_back({name, shape});
        }
    }
    return clips;
}

void RowClips(const std::string& code, const std::string& sounds) {
    const std::vector<Handler> chain = ReadChain(code);
    const std::vector<Clip> clips = ReadClips(sounds);
    const int sound = Own(chain, "sound");
    int alone = 0, guns = 0, gunsHeard = 0, other = 0;
    std::string aloneList, gunList, otherWords;
    for (const Clip& c : clips) {
        const int taker = Taker(chain, ("sound " + c.name).c_str());
        // A gun whose word the reader reads standing alone (its opt-in word: "scarh", "m98b"): its clips are the sound handler's.
        const int gunWord = Own(chain, c.shape.c_str());
        if (gunWord >= 0 && chain[gunWord].alone) {
            ++guns;
            gunsHeard += taker == sound;
            if (taker != sound) {
                char one[160];
                std::snprintf(one, sizeof(one), "%s\"sound %s\" by %s", gunList.empty() ? "" : ", ", c.name.c_str(), WordOf(chain, taker));
                gunList += one;
            }
        }
        if (taker == sound)
            continue;
        if (taker >= 0 && chain[taker].alone) {
            ++alone;
            char one[160];
            std::snprintf(one, sizeof(one), "%s\"sound %s\" by %s (line %d)", aloneList.empty() ? "" : ", ", c.name.c_str(), WordOf(chain, taker),
                          chain[taker].line);
            aloneList += one;
        } else {
            ++other;
            const std::string w = WordOf(chain, taker);
            if (otherWords.find(w) == std::string::npos)
                otherWords += otherWords.empty() ? w : ", " + w;
        }
    }
    // The review's lines: the M98B's and the SCAR-H's clips the sound handler's (where their tables have them: the M98B's from this branch on).
    const int m98b = Taker(chain, "sound bolt_up_m98b"), scarh = Taker(chain, "sound bolt_scarh");
    Report("w5", "the clips' \"sound <clip>\" lines: none taken by a word read standing alone; a gun's clips (its word read alone) the sound handler's",
           clips.size() >= 150 && sound >= 0 && alone == 0 && guns >= 4 && gunsHeard == guns && m98b == sound && scarh == sound,
           "%d clips read from tools\\gamesounds.cpp; the sound handler %s; %d taken by a word read standing alone%s%s; %d of %d clips of a gun with its word "
           "read alone the sound handler's%s%s; \"sound bolt_up_m98b\" by %s, \"sound bolt_scarh\" by %s; %d taken by a word found std::strstr's way (%s: "
           "not a gun's word, the reader's since before this row)",
           static_cast<int>(clips.size()), sound >= 0 ? "found" : "NOT found", alone, aloneList.empty() ? "" : ": ", aloneList.c_str(), gunsHeard, guns,
           gunList.empty() ? "" : "; not: ", gunList.c_str(), WordOf(chain, m98b), WordOf(chain, scarh), other, otherWords.empty() ? "none" : otherWords.c_str());
}

// ---- w6: a line with more words after its number ----
void RowMoreWords(const std::string& code) {
    const std::vector<Handler> chain = ReadChain(code);
    const int seat = Own(chain, "seatarms");
    if (seat < 0) {
        std::printf("%-4s %-5s %s\n", "w6", "SKIP", "no \"seatarms\" in these sources (main before the seat3 lane): nothing to check");
        return;
    }
    const char* const lines[] = {"seatarms 1 any", "seatarms 2 any", "seatarms 1", "seatarms 0 any"};
    int wrong = 0;
    std::string list;
    for (const char* line : lines) {
        const int taker = Taker(chain, line);
        if (taker != seat) {
            ++wrong;
            char one[128];
            std::snprintf(one, sizeof(one), "%s\"%s\" by %s", list.empty() ? "" : ", ", line, WordOf(chain, taker));
            list += one;
        }
    }
    Report("w6", "a word's line with more words after its number taken by its own handler: \"seatarms 1 any\" and the like by seatarms", wrong == 0,
           "%d of %d lines taken by another%s%s", wrong, static_cast<int>(sizeof(lines) / sizeof(lines[0])), list.empty() ? "" : ": ", list.c_str());
}

// ---- w7: the base grip's switch ----
void RowMagBase(const std::string& code) {
    const std::vector<Handler> chain = ReadChain(code);
    const int own = Own(chain, "magbase");
    if (own < 0) {
        std::printf("%-4s %-5s %s\n", "w7", "SKIP", "no \"magbase\" in these sources (main before the magbase lane): nothing to check");
        return;
    }
    const char* const lines[] = {"magbase 0", "magbase 1", "magbase 1 0.6", "magbase 1 0.35", "magbase 0 0.5"};
    int wrong = 0;
    std::string list;
    for (const char* line : lines) {
        const int taker = Taker(chain, line);
        if (taker != own) {
            ++wrong;
            char one[128];
            std::snprintf(one, sizeof(one), "%s\"%s\" by %s", list.empty() ? "" : ", ", line, WordOf(chain, taker));
            list += one;
        }
    }
    Report("w7", "the base grip's switch: \"magbase 0\", \"magbase 1\" and \"magbase 1 <split>\" taken by its own handler", wrong == 0,
           "%d of %d lines taken by another%s%s", wrong, static_cast<int>(sizeof(lines) / sizeof(lines[0])), list.empty() ? "" : ": ", list.c_str());
}

// ---- w8: the base grip's default ----
void RowMagBaseDefault(const std::string& code) {
    if (code.find("\"magbase\"") == std::string::npos) {
        std::printf("%-4s %-5s %s\n", "w8", "SKIP", "no \"magbase\" in these sources (main before the magbase lane): nothing to check");
        return;
    }
    const auto has = [&](const char* text) { return code.find(text) != std::string::npos; };
    const bool read = has("    int magBase = 0;") && !has("int magBase = 1;");
    const bool reset = has("handmag::SetBaseGrip(false, 0.5f);") && !has("handmag::SetBaseGrip(true, 0.5f);");
    const bool alone = has("magBase = 1;\n            sscanf_s(mb + 7, \"%d %f\", &magBase, &magBaseSplit);");
    Report("w8", "the base grip off by default again since 0.1.23: skin.cpp's read with no line off, its reset with no weapon.txt off, the word alone on",
           read && reset && alone, "the read's default off %d, the reset off %d, the word alone on %d", read, reset, alone);
}

}  // namespace

int main() {
    RowWordAt();
    const std::string code = ReadText("src\\skin.cpp"), keep = ReadText("tools\\weaponkeep.ps1"), sounds = ReadText("tools\\gamesounds.cpp");
    if (code.empty() || keep.empty() || sounds.empty()) {
        Report("w2", "the sources read (run from the project folder)", false, "src\\skin.cpp %s, tools\\weaponkeep.ps1 %s, tools\\gamesounds.cpp %s",
               code.empty() ? "not read" : "read", keep.empty() ? "not read" : "read", sounds.empty() ? "not read" : "read");
    } else {
        RowChain(code);
        RowKeep(keep);
        RowClips(code, sounds);
        RowMoreWords(code);
        RowMagBase(code);
        RowMagBaseDefault(code);
    }
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
