// The mod's table of bf3.exe's builds (src/gamebuild.h and src/gamebuild1210.h, header only) against the two images it was made from, without the
// game: build\bf3_mem.exe (bf3.exe 1.6.0.0 as the mod was made for it, decrypted, PE stamp 511C9356) and build\bf3_mem_20261210_update.exe (the
// 2026-12-10 update, Steam build 27127625, PE stamp 6B073CB0), both beside the test (every check but 7 SKIPs without them).
//   1  Judge, as the DLL's start reads the running game through it: the original's image the original build and the update's the update, each at
//      all its sites, its checksum read; not known, each with its reason in the verdict: the update's image stamped as the original and the
//      original's as the update (their sites' code not that build's), a stamp of neither, one byte of one site changed (that site named), the
//      sites' code not decrypted yet (zeros: the game just started), no PE header; every site a place whose bytes the update changed
//   2  every address of the update's table lands on the same kind of thing as the original's, in the same section. A word the mod checks there
//      (an immediate inside an instruction, a class's ids, a field's flags, a vtable's slot): the word table's in both. In code: the same
//      instructions from there, decoded side by side (MinHook's hde32) till a return, a jump or 8 of them, their numbers alike: the same, or each
//      the table's own (an address the table has, a call's target the table has, a word the table changes), or else two addresses in the same
//      section of their images that the table hasn't (two type infos of one type, the same string, else any two); a place inside an instruction
//      (a check from an address's last bytes on) decoded from the first of the 15 bytes before it from which both decode alike over it. In data:
//      a vtable for a vtable (.rdata: its first four slots code in both, each a type getter whose type is named alike, else its code alike), a
//      named thing for one named alike (a field record by its name and its field's offset, a type's data), a type info for one whose type is
//      named alike, a string for the same string, an import for the same DLL's same function (the original import table in .idata), a constant
//      for the same constant (an address for the table's), a global (.data) or a class's registration for one of the same alignment. 2b: each
//      address in data the code refers to as often in both builds (its four bytes in .text; within 1% when more than 100 times: a constant many
//      functions share). 2c: the comparison tells a wrong place: each address in code against the next one's place, each vtable against the
//      next vtable's, nearly never alike
//   3  every byte check: the original's bytes where the original's image has them, the update's where the update's has them ("??" aside), of
//      the same length, its place the address table's; in code, the two runs decoded side by side alike, as in 2, over their whole length
//   4  every hash: the original's code at its place hashes (FNV-1a 64) to the original's, the update's at its own to the update's; its place the
//      address table's
//   5  every word: the original's at its place, the update's at its own; its place the address table's; a word that is an address the table has:
//      the update's the table's
//   6  bf3vr.ini's pointer bases: each in .data in both builds, of the same alignment, the shipped ini's own among them
//   7  the lookups: in the original build every key itself; in a build not known every address kNowhere (the image base plus an offset too)
//      and every check of every row failing (Same, BytesOf, Pattern, Fnv, Word; IniBase 0); in the update a place its table hasn't kNowhere,
//      every check of it failing; gamebuild::Va and Rva the running build's (Set); the rows sorted by their key (the lookups' binary search),
//      no key with two places, every check's place in the address table
//   8  the time
// Usage: gamebuildtest (from anywhere: the images beside it). The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#include "../src/gamebuild.h"
#include "hde/hde32.h"

namespace {

namespace gb = gamebuild;
namespace u = gamebuild::u1210;

int g_counted = 0, g_failed = 0, g_skipped = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    ++g_counted;
    g_failed += !pass;
    char detail[8192];
    va_list args;
    va_start(args, format);
    std::vsnprintf(detail, sizeof(detail), format, args);
    va_end(args);
    std::printf("%-3s %s %s | %s\n", id, pass ? "PASS" : "FAIL", what, detail);
}

void Skip(const char* id, const char* why) {
    ++g_skipped;
    std::printf("%-3s SKIP %s\n", id, why);
}

std::wstring OwnFolder() {
    wchar_t self[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    const std::wstring s = self;
    return s.substr(0, s.find_last_of(L"\\/") + 1);
}

// A decrypted image of bf3.exe saved as it lies in memory (an address less the image base is its offset), its sections from its own headers.
struct Image {
    std::vector<uint8_t> bytes;
    struct Section {
        std::string name;
        uint32_t from = 0, to = 0, flags = 0;
    };
    std::vector<Section> sections;
    static constexpr uint32_t kBase = gb::kImageBase;

    bool Load(const std::wstring& path) {
        FILE* f = nullptr;
        if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f)
            return false;
        std::fseek(f, 0, SEEK_END);
        const long size = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        bytes.resize(size > 0 ? static_cast<size_t>(size) : 0);
        const bool read = !bytes.empty() && std::fread(bytes.data(), 1, bytes.size(), f) == bytes.size();
        std::fclose(f);
        if (!read || bytes.size() < 0x2000000) {
            bytes.clear();
            return false;
        }
        uint32_t pe = 0;
        uint16_t count = 0, optional = 0;
        if (!Read(kBase + 0x3C, &pe, 4) || !Read(kBase + pe + 6, &count, 2) || !Read(kBase + pe + 20, &optional, 2))
            return false;
        for (int i = 0; i < count; ++i) {
            const uint8_t* s = At(kBase + pe + 24 + optional + 40 * i, 40);
            if (!s)
                return false;
            Section sec;
            sec.name.assign(reinterpret_cast<const char*>(s), strnlen(reinterpret_cast<const char*>(s), 8));
            uint32_t vsize = 0, va = 0;
            std::memcpy(&vsize, s + 8, 4);
            std::memcpy(&va, s + 12, 4);
            std::memcpy(&sec.flags, s + 36, 4);
            sec.from = kBase + va, sec.to = sec.from + vsize;
            sections.push_back(sec);
        }
        return !sections.empty();
    }
    const uint8_t* At(uint32_t va, size_t n) const {
        if (va < kBase)
            return nullptr;
        const size_t o = va - kBase;
        return o <= bytes.size() && n <= bytes.size() - o ? bytes.data() + o : nullptr;
    }
    bool Read(uint32_t va, void* out, size_t n) const {
        const uint8_t* p = At(va, n);
        if (p)
            std::memcpy(out, p, n);
        return p != nullptr;
    }
    bool operator()(uint32_t va, void* out, size_t n) const { return Read(va, out, n); }  // (Judge's reader)
    uint32_t U32(uint32_t va) const {
        uint32_t v = 0;
        Read(va, &v, 4);
        return v;
    }
    const Section* SectionOf(uint32_t va) const {
        for (const Section& s : sections)
            if (va >= s.from && va < s.to)
                return &s;
        return nullptr;
    }
    std::string SectionName(uint32_t va) const {
        const Section* s = SectionOf(va);
        return s ? s->name : "";
    }
    bool Code(uint32_t va) const {
        const Section* s = SectionOf(va);
        return s && (s->flags & IMAGE_SCN_MEM_EXECUTE);
    }
    // A string at va: four printable characters or more, then a NUL (at most 200); "" otherwise. (Four: an address in the image, its top byte
    // 00 to 02, never reads as one.)
    std::string Text(uint32_t va) const {
        std::string s;
        for (uint32_t i = 0; i < 200; ++i) {
            const uint8_t* p = At(va + i, 1);
            if (!p || (*p && (*p < 0x20 || *p > 0x7E)))
                return "";
            if (!*p)
                return s.size() >= 4 ? s : "";
            s.push_back(static_cast<char>(*p));
        }
        return "";
    }
    // The string the word at va points to (a field record's or a type data's name), "" if none.
    std::string NameAt(uint32_t va) const { return At(va, 4) ? Text(U32(va)) : ""; }
    // A type info's type's name (one in the typeinfo section: its first word its data, whose first word its name), "" for anything else.
    std::string TypeName(uint32_t info) const { return SectionName(info) == "typeinfo" ? NameAt(U32(info)) : ""; }
    // What a slot of the import address table imports, "DLL!function" ("" if it isn't one), by the original import table in .idata (the
    // header's import directory is the protection's own small one): its descriptors looked for there, as globalpadtest does.
    std::string Import(uint32_t slot) const {
        const Section* idata = nullptr;
        for (const Section& s : sections)
            if (s.name == ".idata")
                idata = &s;
        if (!idata)
            return "";
        for (uint32_t at = idata->from; at + 20 <= idata->to; at += 4) {
            uint32_t d[5] = {};
            if (!Read(at, d, sizeof(d)) || !d[0] || !d[3] || !d[4] || d[0] > 0x3000000 || d[3] > 0x3000000 || d[4] > 0x3000000)
                continue;
            const std::string lib = Text(kBase + d[3]);
            if (lib.size() < 5 || _stricmp(lib.c_str() + lib.size() - 4, ".dll") != 0)
                continue;
            for (uint32_t i = 0; i < 4096; ++i) {
                const uint32_t name = U32(kBase + d[0] + 4 * i);
                if (!name)
                    break;
                if (kBase + d[4] + 4 * i != slot)
                    continue;
                if (name & 0x80000000u)
                    return lib + "!#" + std::to_string(name & 0xFFFF);
                return lib + "!" + Text(kBase + name + 2);
            }
        }
        return "";
    }
};

Image g_old, g_new;
bool g_haveImages = false;

// ------------------------------------------------------------------ decoding side by side ------------------------------------------------------------------

// Two numbers of 4 bytes in an instruction alike, the original's (x) and the update's (y): an address the table has: the table's; the same
// number; a word the table changes (a class id): its new one; else two addresses in the same section of their images (one the table hasn't).
bool Alike(uint32_t x, uint32_t y) {
    const uint32_t mapped = gb::MapVa(gb::kUpdate1210, x);
    if (mapped != gb::kNowhere)
        return y == mapped;
    if (x == y)
        return true;
    for (const gb::WordRow& w : u::kWords)
        if (w.size == 4 && w.was == x && w.is == y)
            return true;
    const std::string sx = g_old.SectionName(x);
    if (sx.empty() || sx != g_new.SectionName(y))
        return false;
    // Two addresses the table hasn't, in the same section: a type info for one of the same type, a string for the same string.
    const std::string tx = g_old.TypeName(x), ty = g_new.TypeName(y);
    if (!tx.empty() || !ty.empty())
        return tx == ty;
    const std::string cx = g_old.Text(x), cy = g_new.Text(y);
    if (!cx.empty() || !cy.empty())
        return cx == cy;
    return true;
}

struct Run {
    int decoded = 0;  // instructions alike
    bool same = true;
    uint32_t oddOld = 0, oddNew = 0;  // the first not alike
    const char* why = "";
    uint32_t before = 0;  // decoded from this many bytes before the place (one inside an instruction)
};

// The instructions at a (the original's image) and b (the update's), side by side: till a return, a jump or `most` of them; with span, over that
// many bytes instead.
Run SideBySide(uint32_t a, uint32_t b, int most, uint32_t span = 0) {
    Run r;
    uint32_t pa = a, pb = b;
    while (span ? pa - a < span : r.decoded < most) {
        const auto odd = [&](const char* why) {
            r.same = false, r.oddOld = pa, r.oddNew = pb, r.why = why;
        };
        const uint8_t* ca = g_old.At(pa, 16);
        const uint8_t* cb = g_new.At(pb, 16);
        if (!ca || !cb) {
            odd("outside the image");
            break;
        }
        hde32s ha{}, hb{};
        const unsigned la = hde32_disasm(ca, &ha), lb = hde32_disasm(cb, &hb);
        if ((ha.flags & F_ERROR) || (hb.flags & F_ERROR)) {
            odd("not decodable");
            break;
        }
        if (la != lb || ha.flags != hb.flags) {
            odd("another instruction");
            break;
        }
        const unsigned immSize = (ha.flags & F_IMM8 ? 1 : 0) + (ha.flags & F_IMM16 ? 2 : 0) + (ha.flags & F_IMM32 ? 4 : 0) + (ha.flags & F_2IMM16 ? 2 : 0);
        const unsigned dispSize = (ha.flags & F_DISP8 ? 1 : 0) + (ha.flags & F_DISP16 ? 2 : 0) + (ha.flags & F_DISP32 ? 4 : 0);
        if (immSize + dispSize > la) {
            odd("not decodable");
            break;
        }
        const unsigned head = la - immSize - dispSize, immAt = head + dispSize;
        if (std::memcmp(ca, cb, head) != 0) {
            odd("another instruction");
            break;
        }
        if (dispSize == 4 ? !Alike(ha.disp.disp32, hb.disp.disp32) : std::memcmp(ca + head, cb + head, dispSize) != 0) {
            odd("another displacement");
            break;
        }
        if (ha.flags & F_RELATIVE) {
            if (immSize == 4) {  // a call's or a jump's target: the table's when it has it, else code in both (a short jump's distance aside)
                const uint32_t ta = pa + la + ha.imm.imm32, tb = pb + lb + hb.imm.imm32, mapped = gb::MapVa(gb::kUpdate1210, ta);
                if (mapped != gb::kNowhere ? tb != mapped : !(g_old.Code(ta) && g_new.Code(tb))) {
                    odd("another target");
                    break;
                }
            }
        } else if (immSize == 4 && (ha.flags & F_IMM32) ? !Alike(ha.imm.imm32, hb.imm.imm32) : std::memcmp(ca + immAt, cb + immAt, immSize) != 0) {
            odd("another immediate");
            break;
        }
        ++r.decoded;
        pa += la, pb += lb;
        const uint8_t op = ha.opcode;
        const bool end = !(ha.flags & F_PREFIX_ANY) && (op == 0xC3 || op == 0xC2 || op == 0xCC || op == 0xE9 || op == 0xEB ||
                                                         (op == 0xFF && (ha.flags & F_MODRM) && (ha.modrm_reg == 4 || ha.modrm_reg == 5)));
        if (end && !span)
            break;
    }
    return r;
}

// The same for a place that may begin inside an instruction (a check of the bytes from an address's last ones on): decoded at the place itself
// first; else from k bytes before it (k 1 to 15, the first k from which both decode alike over the place and as far past it).
Run AroundInstruction(uint32_t a, uint32_t b, int most, uint32_t span = 0) {
    const Run direct = SideBySide(a, b, most, span);
    if (direct.same && direct.decoded > 0)
        return direct;
    for (uint32_t k = 1; k < 16; ++k) {
        Run r = SideBySide(a - k, b - k, 0, k + (span ? span : 16));
        r.before = k;
        if (r.same && r.decoded > 0)
            return r;
    }
    return direct;
}

// A vtable (or a slot of one) alike: its first four slots (as many as are code in the original's) code in both, each a type getter (B8 <type>
// C3) whose type is named alike, else its code alike side by side (6 instructions). typed: whether its first slot is a type getter.
bool SlotsAlike(uint32_t x, uint32_t y, bool* typed, std::string* why) {
    for (int slot = 0; slot < 4; ++slot) {
        const uint32_t so = g_old.U32(x + 4 * slot), sn = g_new.U32(y + 4 * slot);
        if (!g_old.Code(so)) {
            if (slot == 0 && why)
                *why = "its first slot not code";
            return slot > 0;
        }
        const uint8_t* go = g_old.At(so, 6);
        const uint8_t* gn = g_new.At(sn, 6);
        char said[160];
        if (!g_new.Code(sn) || !go || !gn) {
            std::snprintf(said, sizeof(said), "slot %d code in the original's only", slot);
            if (why)
                *why = said;
            return false;
        }
        if (go[0] == 0xB8 && go[5] == 0xC3) {
            uint32_t to = 0, tn = 0;
            std::memcpy(&to, go + 1, 4);
            std::memcpy(&tn, gn + 1, 4);
            const std::string a = g_old.TypeName(to), b = gn[0] == 0xB8 && gn[5] == 0xC3 ? g_new.TypeName(tn) : "";
            if (slot == 0 && typed)
                *typed = !a.empty();
            if (!a.empty() || !b.empty()) {  // (one returning something else than a type: its code alike, below)
                if (a != b) {
                    std::snprintf(said, sizeof(said), "slot %d the type getter of %s for %s", slot, a.empty() ? "no type" : a.c_str(),
                                  b.empty() ? "none" : b.c_str());
                    if (why)
                        *why = said;
                    return false;
                }
                continue;
            }
        }
        const Run r = SideBySide(so, sn, 6);
        if (!r.same || r.decoded == 0) {
            std::snprintf(said, sizeof(said), "slot %d's code differs (%s at %08X/%08X)", slot, r.why, r.oddOld, r.oddNew);
            if (why)
                *why = said;
            return false;
        }
    }
    return true;
}

uint64_t Fnv(const uint8_t* p, size_t n) {
    uint64_t h = 14695981039346656037ull;
    for (size_t i = 0; i < n; ++i)
        h = (h ^ p[i]) * 1099511628211ull;
    return h;
}

// A short list of what didn't hold, for the report: its first few, then how many more.
struct Odd {
    std::string text;
    int count = 0;
    void Add(const char* format, ...) {
        if (++count > 12)
            return;
        char one[400];
        va_list args;
        va_start(args, format);
        std::vsnprintf(one, sizeof(one), format, args);
        va_end(args);
        text += count > 1 ? "; " : ": ";
        text += one;
    }
    std::string Said() const { return count > 12 ? text + "; and " + std::to_string(count - 12) + " more" : text; }
};

// ------------------------------------------------------------------ 1 Judge ------------------------------------------------------------------

// The first site's row (as Judge takes it) and the place of its first byte not "??" in the update's.
const gb::BytesRow* SiteRow(uint32_t site) {
    for (const gb::BytesRow& r : u::kBytes)
        if (r.old == site)
            return &r;
    return nullptr;
}

void JudgeImages() {
    if (!g_haveImages) {
        Skip("1", "the images not beside the test: Judge not tried on them");
        return;
    }
    const gb::Verdict o = gb::Judge(g_old), n = gb::Judge(g_new);
    const int sites = static_cast<int>(std::size(gb::kSites));
    Report("1a", "Judge on the original's image: the original build, at all its sites, its checksum read",
           o.build == gb::kOriginal && o.stamped == gb::kOriginal && o.sites == sites && o.same == sites && o.checksum == gb::kInfo[gb::kOriginal].checksum,
           "%s (stamp %08X, checksum %08X), %d of %d sites", gb::Name(o.build), o.stamp, o.checksum, o.same, o.sites);
    Report("1b", "Judge on the update's image: the update, at all its sites, its checksum read",
           n.build == gb::kUpdate1210 && n.stamped == gb::kUpdate1210 && n.sites == sites && n.same == sites &&
               n.checksum == gb::kInfo[gb::kUpdate1210].checksum,
           "%s (stamp %08X, checksum %08X), %d of %d sites", gb::Name(n.build), n.stamp, n.checksum, n.same, n.sites);

    // Doctored copies: a stamp, a site's byte, the sites' code zeroed, the header.
    const auto pe = [](const Image& m) { return m.U32(Image::kBase + 0x3C); };
    const auto stamped = [&](const Image& m, uint32_t stamp) {
        Image c = m;
        std::memcpy(&c.bytes[pe(m) + 8], &stamp, 4);
        return gb::Judge(c);
    };
    const gb::Verdict newAsOld = stamped(g_new, gb::kInfo[gb::kOriginal].stamp), oldAsNew = stamped(g_old, gb::kInfo[gb::kUpdate1210].stamp),
                      neither = stamped(g_new, 0x12345678u);
    Report("1c", "the update's image stamped as the original's, the original's as the update's: not known (their sites' code not that build's)",
           newAsOld.build == gb::kUnknown && newAsOld.stamped == gb::kOriginal && newAsOld.same < newAsOld.sites && newAsOld.odd &&
               oldAsNew.build == gb::kUnknown && oldAsNew.stamped == gb::kUpdate1210 && oldAsNew.same < oldAsNew.sites && oldAsNew.odd,
           "as the original: %s, %d of %d sites (the first odd %08X); as the update: %s, %d of %d (%08X)", gb::Name(newAsOld.build), newAsOld.same,
           newAsOld.sites, newAsOld.odd, gb::Name(oldAsNew.build), oldAsNew.same, oldAsNew.sites, oldAsNew.odd);
    Report("1d", "a stamp of neither build: not known, no site read", neither.build == gb::kUnknown && neither.stamped == gb::kUnknown && neither.sites == 0,
           "%s, stamp %08X, %d sites", gb::Name(neither.build), neither.stamp, neither.sites);

    // One byte of one site (the third, its first byte not "??"), in the update's image.
    const gb::BytesRow* row = SiteRow(gb::kSites[2]);
    uint8_t bytes[gb::kMostBytes], mask[gb::kMostBytes];
    const size_t size = row ? gb::ParseHex(row->is, bytes, mask, gb::kMostBytes) : 0;
    size_t first = 0;
    while (first < size && !mask[first])
        ++first;
    gb::Verdict changed;
    if (first < size) {
        Image c = g_new;
        c.bytes[row->now + first - Image::kBase] ^= 0x01;
        changed = gb::Judge(c);
    }
    Report("1e", "one byte of one site changed in the update's image: not known, that site named",
           first < size && changed.build == gb::kUnknown && changed.stamped == gb::kUpdate1210 && changed.same == sites - 1 && changed.odd == row->now,
           "%s, %d of %d sites, the odd one %08X (the changed one %08X)", gb::Name(changed.build), changed.same, changed.sites, changed.odd,
           row ? row->now : 0u);

    // The sites' code zeroed: the game just started, its code not decrypted yet (the DLL's start judges again every 25 ms).
    Image zeroed = g_new;
    for (uint32_t site : gb::kSites)
        if (const gb::BytesRow* r = SiteRow(site)) {
            const size_t n2 = gb::ParseHex(r->is, bytes, mask, gb::kMostBytes);
            std::memset(&zeroed.bytes[r->now - Image::kBase], 0, n2);
        }
    const gb::Verdict early = gb::Judge(zeroed);
    // No PE header to read: a reader that fails everywhere; a header that isn't one.
    const gb::Verdict none = gb::Judge([](uint32_t, void*, size_t) { return false; });
    Image noPe = g_new;
    noPe.bytes[pe(g_new)] = 'X';
    const gb::Verdict notPe = gb::Judge(noPe);
    Report("1f", "the sites' code not decrypted yet (zeros): not known (judged again till it is); no header read, a header not PE: not known, no stamp",
           early.build == gb::kUnknown && early.same == 0 && early.sites == sites && none.build == gb::kUnknown && none.stamp == 0 &&
               notPe.build == gb::kUnknown && notPe.stamp == 0,
           "zeros: %s, %d of %d; no header: %s, stamp %08X; not PE: %s, stamp %08X", gb::Name(early.build), early.same, early.sites, gb::Name(none.build),
           none.stamp, gb::Name(notPe.build), notPe.stamp);

    // Every site a place whose bytes the update changed: its pattern differs, and neither image has the other's bytes at the other's place.
    Odd odd;
    int differ = 0;
    for (uint32_t site : gb::kSites) {
        const gb::BytesRow* r = SiteRow(site);
        if (!r) {
            odd.Add("%08X has no row", site);
            continue;
        }
        uint8_t was[gb::kMostBytes], wasMask[gb::kMostBytes], is[gb::kMostBytes], isMask[gb::kMostBytes];
        const size_t nw = gb::ParseHex(r->was, was, wasMask, gb::kMostBytes), ni = gb::ParseHex(r->is, is, isMask, gb::kMostBytes);
        const auto matches = [](const Image& m, uint32_t at, const uint8_t* b, const uint8_t* k, size_t n2) {
            const uint8_t* p = m.At(at, n2);
            if (!p)
                return false;
            for (size_t i = 0; i < n2; ++i)
                if ((p[i] & k[i]) != (b[i] & k[i]))
                    return false;
            return true;
        };
        const bool different = !gb::SamePattern(r->was, r->is) && !matches(g_new, r->old, was, wasMask, nw) && !matches(g_old, r->now, is, isMask, ni);
        differ += different;
        if (!different)
            odd.Add("%08X tells the builds apart by no byte", site);
    }
    Report("1g", "every site a place whose bytes the update changed (neither image has the other build's bytes at the other's place)", differ == sites,
           "%d of %d%s", differ, sites, odd.Said().c_str());
}

// ------------------------------------------------------------------ 2 every address: the same kind of thing ------------------------------------------------------------------

void Addresses() {
    if (!g_haveImages) {
        Skip("2", "the images not beside the test: the addresses not compared");
        return;
    }
    int code = 0, inside = 0, words = 0, vtables = 0, typedVtables = 0, named = 0, fields = 0, types = 0, strings = 0, imports = 0, constants = 0,
        globals = 0, alike = 0;
    Odd odd;
    for (const gb::VaRow& row : u::kVa) {
        const uint32_t x = row.old, y = row.now;
        const Image::Section* so = g_old.SectionOf(x);
        const Image::Section* sn = g_new.SectionOf(y);
        if (!so || !sn || so->name != sn->name) {
            odd.Add("%08X (%s) at %08X (%s): another section", x, so ? so->name.c_str() : "outside", y, sn ? sn->name.c_str() : "outside");
            continue;
        }
        bool same = false;
        // A word the mod checks (an immediate inside an instruction, a class's ids, a field's flags, a vtable's slot): the original's and the
        // update's, as the word table has them (5 checks them all).
        const gb::WordRow* word = gb::detail::Find(u::kWords, x);
        if (word && word->now == y) {
            uint32_t a = 0, b = 0;
            same = word->size <= 4 && g_old.Read(x, &a, word->size) && g_new.Read(y, &b, word->size) && a == word->was && b == word->is;
            ++words;
            if (!same)
                odd.Add("%08X at %08X: a word not the word table's (%08X, %08X)", x, y, a, b);
            alike += same;
            continue;
        }
        if (so->flags & IMAGE_SCN_MEM_EXECUTE) {
            const Run r = AroundInstruction(x, y, 8);
            same = r.same && r.decoded > 0;
            ++code;
            inside += same && r.before;
            if (!same) {
                odd.Add("%08X at %08X: %s at %08X/%08X after %d alike", x, y, r.why, r.oddOld, r.oddNew, r.decoded);
                continue;
            }
            ++alike;
            continue;
        }
        const std::string& section = so->name;
        if (section == ".data" || section == ".tls") {  // a global: what's there at the dump's time is the game's state then, not compared
            ++globals;
            same = (x & 3) == (y & 3);
            if (!same)
                odd.Add("%08X at %08X: a global of another alignment", x, y);
            alike += same;
            continue;
        }
        const uint32_t wo = g_old.U32(x), wn = g_new.U32(y);
        if (section == ".rdata" && g_old.Code(wo)) {  // a vtable (or a slot of one): its first four slots alike
            ++vtables;
            bool typed = false;
            std::string why;
            same = SlotsAlike(x, y, &typed, &why);
            typedVtables += same && typed;
            if (!same)
                odd.Add("%08X at %08X: a vtable not alike: %s", x, y, why.c_str());
            alike += same;
            continue;
        }
        if (const std::string name = g_old.NameAt(x); !name.empty()) {  // a field record or a type's data: by its name
            const bool field = section == "fieldinf";
            same = g_new.NameAt(y) == name && (!field || g_old.U32(x + 4) == g_new.U32(y + 4));
            ++(field ? fields : named);
            if (!same)
                odd.Add("%08X at %08X: \"%s\" for \"%s\"%s", x, y, name.c_str(), g_new.NameAt(y).c_str(), field ? " (or another offset)" : "");
            alike += same;
            continue;
        }
        if (const std::string type = g_old.TypeName(x); !type.empty()) {  // a type info: its type's name
            ++types;
            same = g_new.TypeName(y) == type;
            if (!same)
                odd.Add("%08X at %08X: the type %s for %s", x, y, type.c_str(), g_new.TypeName(y).c_str());
            alike += same;
            continue;
        }
        if (const std::string text = g_old.Text(x); !text.empty()) {  // a string
            ++strings;
            same = g_new.Text(y) == text;
            if (!same)
                odd.Add("%08X at %08X: \"%s\" for \"%s\"", x, y, text.c_str(), g_new.Text(y).c_str());
            alike += same;
            continue;
        }
        if (section == ".idata") {  // an import: the same DLL's same function
            ++imports;
            const std::string a = g_old.Import(x), b = g_new.Import(y);
            same = !a.empty() && a == b;
            if (!same)
                odd.Add("%08X at %08X: the import %s for %s", x, y, a.c_str(), b.c_str());
            alike += same;
            continue;
        }
        if (section == ".rdata") {  // a constant: the same (an address: the table's)
            ++constants;
            same = Alike(wo, wn);
            if (!same)
                odd.Add("%08X at %08X: the constant %08X for %08X", x, y, wo, wn);
            alike += same;
            continue;
        }
        ++globals;  // a class's registration (its class ids are the game's own each run), a field's flags: by its alignment
        same = (x & 3) == (y & 3);
        if (!same)
            odd.Add("%08X at %08X: another alignment", x, y);
        alike += same;
    }
    const int rows = static_cast<int>(std::size(u::kVa));
    Report("2", "every address of the update's table on the same kind of thing as the original's, in the same section", alike == rows && odd.count == 0,
           "%d of %d: %d in code (decoded side by side; %d of them places inside an instruction), %d words the mod checks (the word table's), %d "
           "vtables (%d by their type getter's type), %d field records, %d named, %d type infos, %d strings, %d imports, %d constants, %d globals and "
           "registrations (by alignment)%s",
           alike, rows, code, inside, words, vtables, typedVtables, fields, named, types, strings, imports, constants, globals, odd.Said().c_str());

    // 2c: the comparison tells a wrong place: each address in code against the update's place of the next one in code (another function, or
    // another place in the same one), each vtable against the next vtable's: (nearly) never alike.
    int tries = 0, caught = 0;
    Odd missed;
    const size_t n = std::size(u::kVa);
    for (size_t i = 0; i < n; ++i) {
        const uint32_t x = u::kVa[i].old;
        if (gb::detail::Find(u::kWords, x))
            continue;
        const bool inCode = g_old.Code(x), vtable = !inCode && g_old.SectionName(x) == ".rdata" && g_old.Code(g_old.U32(x));
        if (!inCode && !vtable)
            continue;
        for (size_t j = i + 1; j < n; ++j) {
            const uint32_t other = u::kVa[j].now;
            if (gb::detail::Find(u::kWords, u::kVa[j].old) || g_new.Code(other) != inCode || other == u::kVa[i].now)
                continue;
            if (vtable && !(g_new.SectionName(other) == ".rdata" && g_new.Code(g_new.U32(other))))
                continue;
            ++tries;
            bool same = false;
            if (inCode) {
                const Run r = AroundInstruction(x, other, 8);
                same = r.same && r.decoded > 0;
            } else {
                same = SlotsAlike(x, other, nullptr, nullptr);
            }
            caught += !same;
            if (same)
                missed.Add("%08X against %08X (%08X's)", x, other, u::kVa[j].old);
            break;
        }
    }
    Report("2c", "the comparison tells a wrong place: each address in code against the update's place of the next one, each vtable against the next "
                 "vtable's: not alike (at least 98 of 100)",
           tries > 200 && caught * 100 >= tries * 98, "%d of %d told apart%s", caught, tries, missed.Said().c_str());

    // 2b: how often the code refers to each address in data (its four bytes anywhere in .text), in both builds.
    std::unordered_map<uint32_t, int> refsOld, refsNew;
    for (const gb::VaRow& row : u::kVa)
        if (!g_old.Code(row.old))
            refsOld[row.old] = 0, refsNew[row.now] = 0;
    const auto count = [](const Image& m, std::unordered_map<uint32_t, int>& refs) {
        const Image::Section* text = nullptr;
        for (const Image::Section& s : m.sections)
            if (s.name == ".text")
                text = &s;
        if (!text)
            return;
        uint32_t lo = UINT32_MAX, hi = 0;
        for (const auto& kv : refs)
            lo = std::min(lo, kv.first), hi = std::max(hi, kv.first);
        const uint8_t* p = m.At(text->from, text->to - text->from);
        if (!p)
            return;
        for (size_t i = 0; i + 4 <= text->to - text->from; ++i) {
            uint32_t v;
            std::memcpy(&v, p + i, 4);
            if (v < lo || v > hi)
                continue;
            if (auto it = refs.find(v); it != refs.end())
                ++it->second;
        }
    };
    count(g_old, refsOld);
    count(g_new, refsNew);
    Odd refsOdd;
    int checked = 0, asOften = 0, within = 0;
    for (const gb::VaRow& row : u::kVa) {
        if (g_old.Code(row.old))
            continue;
        ++checked;
        const int a = refsOld[row.old], b = refsNew[row.now];
        if (a == b) {
            ++asOften;
            continue;
        }
        if (a > 100 && std::abs(a - b) * 100 <= a) {
            ++within;
            continue;
        }
        refsOdd.Add("%08X %d times, %08X %d times", row.old, a, row.now, b);
    }
    Report("2b", "each address in data referred to by the code as often in both builds (within 1% when more than 100 times)", refsOdd.count == 0,
           "%d of %d as often, %d within 1%%%s", asOften, checked, within, refsOdd.Said().c_str());
}

// ------------------------------------------------------------------ 3 to 6: the checks' own rows ------------------------------------------------------------------

bool Matches(const Image& m, uint32_t at, const char* pattern, size_t& size) {
    uint8_t bytes[gb::kMostBytes], mask[gb::kMostBytes];
    size = gb::ParseHex(pattern, bytes, mask, gb::kMostBytes);
    const uint8_t* p = m.At(at, size);
    if (!size || !p)
        return false;
    for (size_t i = 0; i < size; ++i)
        if ((p[i] & mask[i]) != (bytes[i] & mask[i]))
            return false;
    return true;
}

void ByteChecks() {
    if (!g_haveImages) {
        Skip("3", "the images not beside the test: the byte checks not compared");
        return;
    }
    int good = 0, decoded = 0, inside = 0;
    Odd odd;
    for (const gb::BytesRow& r : u::kBytes) {
        size_t nw = 0, ni = 0;
        const bool was = Matches(g_old, r.old, r.was, nw), is = Matches(g_new, r.now, r.is, ni);
        const bool placed = gb::MapVa(gb::kUpdate1210, r.old) == r.now;
        bool same = was && is && nw == ni && placed;
        if (same && g_old.Code(r.old)) {
            const Run run = AroundInstruction(r.old, r.now, 0, static_cast<uint32_t>(nw));
            same = run.same;
            decoded += same;
            inside += same && run.before;
            if (!same)
                odd.Add("%08X at %08X: %s at %08X/%08X", r.old, r.now, run.why, run.oddOld, run.oddNew);
        } else if (!same) {
            odd.Add("%08X at %08X: %s%s%s%s", r.old, r.now, was ? "" : "not the original's bytes ", is ? "" : "not the update's bytes ",
                    nw == ni ? "" : "another length ", placed ? "" : "not the address table's place");
        }
        good += same;
    }
    const int rows = static_cast<int>(std::size(u::kBytes));
    Report("3", "every byte check: the original's bytes in the original's image, the update's in the update's, the same length, the address table's "
                "place; in code, decoded side by side alike over their whole length",
           good == rows, "%d of %d (%d in code decoded alike, %d of them from inside an instruction)%s", good, rows, decoded, inside, odd.Said().c_str());
}

void Hashes() {
    if (!g_haveImages) {
        Skip("4", "the images not beside the test: the hashes not compared");
        return;
    }
    int good = 0, changed = 0;
    Odd odd;
    for (const gb::FnvRow& r : u::kFnv) {
        const uint8_t* a = g_old.At(r.old, r.size);
        const uint8_t* b = g_new.At(r.now, r.size);
        const bool was = a && Fnv(a, r.size) == r.was, is = b && Fnv(b, r.size) == r.is, placed = gb::MapVa(gb::kUpdate1210, r.old) == r.now;
        good += was && is && placed;
        changed += r.was != r.is;
        if (!(was && is && placed))
            odd.Add("%08X at %08X (%u bytes): %s%s%s", r.old, r.now, r.size, was ? "" : "not the original's hash ", is ? "" : "not the update's hash ",
                    placed ? "" : "not the address table's place");
    }
    const int rows = static_cast<int>(std::size(u::kFnv));
    Report("4", "every hash: the original's code hashes to the original's, the update's to the update's (FNV-1a 64), the address table's place",
           good == rows, "%d of %d (%d of them changed by the update)%s", good, rows, changed, odd.Said().c_str());
}

void Words() {
    if (!g_haveImages) {
        Skip("5", "the images not beside the test: the words not compared");
        return;
    }
    int good = 0, addresses = 0, changed = 0;
    Odd odd;
    for (const gb::WordRow& r : u::kWords) {
        uint32_t a = 0, b = 0;
        const bool read = r.size <= 4 && g_old.Read(r.old, &a, r.size) && g_new.Read(r.now, &b, r.size);
        const bool was = read && a == r.was, is = read && b == r.is, placed = gb::MapVa(gb::kUpdate1210, r.old) == r.now;
        const uint32_t mapped = gb::MapVa(gb::kUpdate1210, r.was);
        const bool address = r.size == 4 && mapped != gb::kNowhere;
        addresses += address;
        changed += r.was != r.is;
        const bool mine = !address || r.is == mapped;
        good += was && is && placed && mine;
        if (!(was && is && placed && mine))
            odd.Add("%08X at %08X: %s%s%s%s", r.old, r.now, was ? "" : "not the original's word ", is ? "" : "not the update's word ",
                    placed ? "" : "not the address table's place ", mine ? "" : "an address not the table's");
    }
    const int rows = static_cast<int>(std::size(u::kWords));
    Report("5", "every word: the original's at its place, the update's at its own, the address table's place; an address the table has: the table's",
           good == rows, "%d of %d (%d of them addresses the table has, %d changed by the update)%s", good, rows, addresses, changed, odd.Said().c_str());
}

void IniBases() {
    if (!g_haveImages) {
        Skip("6", "the images not beside the test: the ini's bases not compared");
        return;
    }
    int good = 0;
    Odd odd;
    for (const gb::IniRow& r : u::kIni) {
        const uint32_t x = r.old + gb::kImageBase, y = r.now + gb::kImageBase;
        const bool same = g_old.SectionName(x) == ".data" && g_new.SectionName(y) == ".data" && (x & 3) == (y & 3);
        good += same;
        if (!same)
            odd.Add("%08X (%s) at %08X (%s)", x, g_old.SectionName(x).c_str(), y, g_new.SectionName(y).c_str());
    }
    // The shipped ini's own bases among them (config.cpp's [aim] default, the game camera's: bf3.exe+01F8AADC).
    bool aim = false;
    for (const gb::IniRow& r : u::kIni)
        aim |= r.old == 0x01F8AADC && r.now == gb::MapVa(gb::kUpdate1210, 0x0238AADC) - gb::kImageBase;
    const int rows = static_cast<int>(std::size(u::kIni));
    Report("6", "bf3vr.ini's pointer bases: each in .data in both builds, the same alignment; [aim]'s the game camera's place in the address table",
           good == rows && aim, "%d of %d; [aim] %s%s", good, rows, aim ? "the table's" : "NOT the table's", odd.Said().c_str());
}

// ------------------------------------------------------------------ 7 the lookups ------------------------------------------------------------------

template <class Row, size_t N>
bool Sorted(const Row (&rows)[N]) {
    for (size_t i = 1; i < N; ++i)
        if (rows[i].old < rows[i - 1].old)
            return false;
    return true;
}

void Lookups() {
    // The original build: every key itself; Va and Rva the running build's.
    int identity = 0, unknownNowhere = 0, updateMapped = 0, vaRight = 0;
    for (const gb::VaRow& r : u::kVa) {
        identity += gb::MapVa(gb::kOriginal, r.old) == r.old && gb::MapRva(gb::kOriginal, r.old - gb::kImageBase) == r.old - gb::kImageBase;
        unknownNowhere += gb::MapVa(gb::kUnknown, r.old) == gb::kNowhere &&
                          gb::kImageBase + gb::MapRva(gb::kUnknown, r.old - gb::kImageBase) == gb::kNowhere;
        updateMapped += gb::MapVa(gb::kUpdate1210, r.old) == r.now && gb::MapRva(gb::kUpdate1210, r.old - gb::kImageBase) == r.now - gb::kImageBase;
        const gb::Va va = r.old;
        const gb::Rva rva = r.old - gb::kImageBase;
        bool right = true;
        for (const gb::Build b : {gb::kOriginal, gb::kUpdate1210, gb::kUnknown}) {
            gb::Set(b);
            const uintptr_t want = b == gb::kOriginal ? r.old : b == gb::kUpdate1210 ? r.now : gb::kNowhere;
            right &= static_cast<uintptr_t>(va) == want && va.In(b) == want && gb::kImageBase + static_cast<uintptr_t>(rva) == want &&
                     gb::kImageBase + rva.In(b) == want && gb::Ptr(va) == reinterpret_cast<void*>(want);
        }
        gb::Set(gb::kOriginal);
        vaRight += right;
    }
    const int rows = static_cast<int>(std::size(u::kVa));
    Report("7a", "the addresses: the original build's every key itself, the update's the table's, a build not known's kNowhere (the image base plus "
                 "an offset too); gamebuild::Va and Rva the running build's (Set), Ptr too",
           identity == rows && unknownNowhere == rows && updateMapped == rows && vaRight == rows, "%d, %d, %d, %d of %d", identity, updateMapped,
           unknownNowhere, vaRight, rows);

    // Every check of every row: as written in the original build, the table's in the update, failing in a build not known.
    int bytesRight = 0, fnvRight = 0, wordsRight = 0;
    for (const gb::BytesRow& r : u::kBytes) {
        uint8_t was[gb::kMostBytes], wasMask[gb::kMostBytes], is[gb::kMostBytes], isMask[gb::kMostBytes], out[gb::kMostBytes];
        const size_t n = gb::ParseHex(r.was, was, wasMask, gb::kMostBytes);
        gb::ParseHex(r.is, is, isMask, gb::kMostBytes);
        const bool whole = std::memchr(wasMask, 0, n) == nullptr;  // (Same and BytesOf take whole runs; patterns with "??" go by Pattern)
        bool right = n > 0 && gb::Pattern(gb::kOriginal, r.old, r.was) == r.was && gb::SamePattern(gb::Pattern(gb::kUpdate1210, r.old, r.was), r.is) &&
                     gb::Pattern(gb::kUnknown, r.old, r.was) == nullptr;
        if (whole) {
            right = right && gb::Same(gb::kOriginal, r.old, was, was, n) && gb::Same(gb::kUpdate1210, r.old, was, is, n) &&
                    !gb::Same(gb::kUnknown, r.old, was, was, n) && !gb::Same(gb::kUnknown, r.old, was, is, n) &&
                    gb::BytesOf(gb::kOriginal, r.old, was, out, n) && std::memcmp(out, was, n) == 0 && !gb::BytesOf(gb::kUnknown, r.old, was, out, n);
            // (the update's own bytes: whole when its pattern is)
            if (std::memchr(isMask, 0, n) == nullptr)
                right = right && gb::BytesOf(gb::kUpdate1210, r.old, was, out, n) && std::memcmp(out, is, n) == 0;
        }
        bytesRight += right;
    }
    for (const gb::FnvRow& r : u::kFnv)
        fnvRight += gb::Fnv(gb::kOriginal, r.old, r.size, r.was) == r.was && gb::Fnv(gb::kUpdate1210, r.old, r.size, r.was) == r.is &&
                    gb::Fnv(gb::kUnknown, r.old, r.size, r.was) == 0;
    for (const gb::WordRow& r : u::kWords) {
        uint32_t a = 0, b = 0, c = 0xDEADBEEF;
        wordsRight += gb::Word(gb::kOriginal, r.old, r.was, a) && a == r.was && gb::Word(gb::kUpdate1210, r.old, r.was, b) && b == r.is &&
                      !gb::Word(gb::kUnknown, r.old, r.was, c);
    }
    int iniRight = 0;
    for (const gb::IniRow& r : u::kIni)
        iniRight += gb::IniBase(gb::kOriginal, r.old) == r.old && gb::IniBase(gb::kUpdate1210, r.old) == r.now && gb::IniBase(gb::kUnknown, r.old) == 0;
    const bool iniOther = gb::IniBase(gb::kUpdate1210, 0x01234560) == 0x01234560 && gb::IniBase(gb::kOriginal, 0) == 0 && gb::IniBase(gb::kUnknown, 0x01234560) == 0;
    Report("7b", "every check of every row: as written in the original build, the table's in the update, failing in a build not known (Same, BytesOf, "
                 "Pattern, Fnv, Word; IniBase 0; a base the finder saved in the update as written)",
           bytesRight == static_cast<int>(std::size(u::kBytes)) && fnvRight == static_cast<int>(std::size(u::kFnv)) &&
               wordsRight == static_cast<int>(std::size(u::kWords)) && iniRight == static_cast<int>(std::size(u::kIni)) && iniOther,
           "bytes %d of %d, hashes %d of %d, words %d of %d, ini %d of %d, the rest %s", bytesRight, static_cast<int>(std::size(u::kBytes)), fnvRight,
           static_cast<int>(std::size(u::kFnv)), wordsRight, static_cast<int>(std::size(u::kWords)), iniRight, static_cast<int>(std::size(u::kIni)),
           iniOther ? "right" : "WRONG");

    // A place the update's table hasn't: nowhere, every check of it failing (its own value in the original build all the same).
    constexpr uint32_t kNotThere = 0x00401001;
    const uint8_t some[] = {0x55, 0x8B, 0xEC};
    uint8_t out[3];
    uint32_t word = 0;
    const bool notThere = gb::MapVa(gb::kUpdate1210, kNotThere) == gb::kNowhere && gb::MapVa(gb::kOriginal, kNotThere) == kNotThere &&
                          !gb::Same(gb::kUpdate1210, kNotThere, some, some, 3) && !gb::BytesOf(gb::kUpdate1210, kNotThere, some, out, 3) &&
                          gb::Pattern(gb::kUpdate1210, kNotThere, "55 8B EC") == nullptr && gb::Fnv(gb::kUpdate1210, kNotThere, 3, 0x1234) == 0 &&
                          !gb::Word(gb::kUpdate1210, kNotThere, 0x1234, word) && gb::Same(gb::kOriginal, kNotThere, some, some, 3);
    // A row's place with other bytes than its own: not the row's (the table's bytes are only for the original's own).
    const gb::BytesRow& first = u::kBytes[0];
    uint8_t was[gb::kMostBytes], mask[gb::kMostBytes];
    const size_t n = gb::ParseHex(first.was, was, mask, gb::kMostBytes);
    was[0] ^= 0xFF;
    const bool otherBytes = n > 0 && !gb::Same(gb::kUpdate1210, first.old, was, was, n) && gb::Pattern(gb::kUpdate1210, first.old, "CC CC") == nullptr;
    Report("7c", "a place the update's table hasn't: kNowhere there, every check of it failing (the original build's as written); a row's place with "
                 "other bytes than the original's: not the row's",
           notThere && otherBytes, "not there %s, other bytes %s", notThere ? "right" : "WRONG", otherBytes ? "right" : "WRONG");

    // The rows sorted by their key (Find's binary search), no address twice with two places, every check's place in the address table.
    bool twice = false;
    for (size_t i = 1; i < std::size(u::kVa); ++i)
        twice |= u::kVa[i].old == u::kVa[i - 1].old && u::kVa[i].now != u::kVa[i - 1].now;
    int unplaced = 0;
    for (const gb::BytesRow& r : u::kBytes)
        unplaced += gb::MapVa(gb::kUpdate1210, r.old) != r.now;
    for (const gb::FnvRow& r : u::kFnv)
        unplaced += gb::MapVa(gb::kUpdate1210, r.old) != r.now;
    for (const gb::WordRow& r : u::kWords)
        unplaced += gb::MapVa(gb::kUpdate1210, r.old) != r.now;
    const bool sorted = Sorted(u::kVa) && Sorted(u::kBytes) && Sorted(u::kFnv) && Sorted(u::kWords);
    Report("7d", "the rows sorted by their key, no address with two places, every check's place the address table's", sorted && !twice && unplaced == 0,
           "sorted %s, an address with two places %s, %d checks not placed by it", sorted ? "yes" : "NO", twice ? "YES" : "no", unplaced);

    // The builds' own facts: the names, stamps and the sites Judge reads.
    const bool facts = gb::kInfo[gb::kOriginal].stamp == 0x511C9356u && gb::kInfo[gb::kUpdate1210].stamp == 0x6B073CB0u &&
                       gb::kInfo[gb::kUnknown].stamp == 0 && std::strcmp(gb::Name(static_cast<gb::Build>(7)), gb::kInfo[gb::kUnknown].name) == 0 &&
                       gb::Current() == gb::kOriginal && gb::Known();
    Report("7e", "the builds' stamps, a build out of range named not known, the tests' start build the original", facts, "%s", facts ? "right" : "WRONG");
}

}  // namespace

int main() {
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
    setvbuf(stdout, nullptr, _IONBF, 0);
    const auto start = std::chrono::steady_clock::now();
    const std::wstring folder = OwnFolder();
    g_haveImages = g_old.Load(folder + L"bf3_mem.exe") && g_new.Load(folder + L"bf3_mem_20261210_update.exe");
    if (!g_haveImages)
        std::printf("(build\\bf3_mem.exe and build\\bf3_mem_20261210_update.exe not both beside the test: only the lookups checked)\n");
    JudgeImages();
    Addresses();
    ByteChecks();
    Hashes();
    Words();
    IniBases();
    Lookups();
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    Report("8", "the time", ms < 60000.0, "%.0f ms", ms);
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
