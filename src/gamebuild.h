#pragma once
// Which bf3.exe the mod is in, and every value of the game's that differs between its builds.
//
// The mod's source names the game's addresses, its code's bytes, its functions' hashes and its words as bf3.exe 1.6.0.0 had them when they were
// read (build\bf3_mem.exe, the PE stamp 0x511C9356: "the original build"), and they stay so, written where they always were: they are the keys.
// Each is read through here. A gamebuild::Va (an address) or gamebuild::Rva (an offset from the image base) is the running build's own wherever
// it's used as a number; Same, Pattern, Fnv and Word give a check its own build's expectation. The original build's answer is always the key
// itself. The 2026-12-10 update (Steam build 27127625, the PE stamp 0x6B073CB0, build\bf3_mem_20261210_update.exe) moved 379 of the 387
// addresses and changed the bytes of 30 of the 122 byte checks, 55 of the 76 hashes and 31 of the 49 words (24 of them addresses, 7 class
// ids), no struct offset: its values are all in gamebuild1210.h, generated from build\port\map_1210.json by tools\gamebuildgen.py
// (tools\portmap.py's map; build\port\PORT_NOTES.md says how a next update is mapped; tools\gamebuildtest.cpp checks the table against both
// images).
//
// A build of neither stamp, or one whose code isn't as its table has it at the sites Judge reads: every address kNowhere, every check failing,
// so nothing of the game's is read or written at a fixed place and each feature that needs one stays off (gamebuild.cpp's Begin, at the mod's
// start, says so in one line: "bf3.exe build not known: the mod's game reads are off"). VR starts all the same. Till the build is judged (the
// game decrypts its code as it starts) it isn't known either: every feature waits for it.
//
// Header-only but for the DLL's own detection (gamebuild.cpp): the tests read the same tables, set the build they check (Set), and run the mod's
// own checks against either image.

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace gamebuild {

constexpr uint32_t kImageBase = 0x00400000;  // both builds: no relocations (stripped), a fixed base, so always loaded here
// Where an address goes in a build not known, or one its table hasn't: in the first page, never mapped, so every read or write there faults (the
// mod's are all SafeRead/SafeWrite or under __try), a hook there is refused and no object's vtable is ever it (1, not 0: 0 is what a failed
// ReadPointer gives). An offset from the image base goes where base + offset is this.
constexpr uint32_t kNowhere = 1;

enum Build : int { kUnknown = 0, kOriginal = 1, kUpdate1210 = 2 };
constexpr int kBuilds = 3;

struct BuildInfo {
    Build build;
    const char* name;
    uint32_t stamp;       // FileHeader.TimeDateStamp
    uint32_t checksum;    // OptionalHeader.CheckSum (logged only)
    uint32_t codeEndRva;  // where the code section's last page ends (qtewatch's fallback when the section headers can't be read)
};
inline constexpr BuildInfo kInfo[kBuilds] = {
    {kUnknown, "not known", 0, 0, 0},
    {kOriginal, "bf3.exe 1.6.0.0 as the mod was made for it (PE stamp 511C9356)", 0x511C9356u, 0x01FB8AD7u, 0x1AF0000u},
    {kUpdate1210, "the 2026-12-10 update (Steam build 27127625, PE stamp 6B073CB0)", 0x6B073CB0u, 0x01FB8D5Du, 0x1AEE000u},
};

// A later build's table: each row its original build's key, then that build's own (gamebuild1210.h).
struct VaRow {
    uint32_t old, now;
};
struct BytesRow {
    uint32_t old, now;
    const char* was;  // hex bytes, "??" any
    const char* is;
};
struct FnvRow {
    uint32_t old, now;
    uint32_t size;
    uint64_t was, is;
};
struct WordRow {
    uint32_t old, now;
    uint32_t size;
    uint32_t was, is;
};
struct IniRow {
    uint32_t old, now;  // offsets from the image base
};

}  // namespace gamebuild

#include "gamebuild1210.h"

namespace gamebuild {

namespace detail {
#ifdef BF3VR_GAMEBUILD_DETECT
inline constexpr int kStartBuild = kUnknown;  // the DLL: nothing of the game's is read before dllmain's Start has judged the running game
#else
inline constexpr int kStartBuild = kOriginal;  // the tools and tests: the original build unless they say another
#endif
inline std::atomic<int> g_build{kStartBuild};

template <class Row, size_t N>
const Row* Find(const Row (&rows)[N], uint32_t old) {  // the first row of that key (the rows sorted by it)
    size_t lo = 0, hi = N;
    while (lo < hi) {
        const size_t mid = (lo + hi) / 2;
        if (rows[mid].old < old)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < N && rows[lo].old == old ? &rows[lo] : nullptr;
}
template <class Row, size_t N>
const Row* End(const Row (&rows)[N]) {
    return rows + N;
}
}  // namespace detail

inline Build Current() { return static_cast<Build>(detail::g_build.load(std::memory_order_acquire)); }
inline void Set(Build b) { detail::g_build.store(b, std::memory_order_release); }
inline bool Known() { return Current() != kUnknown; }
inline const char* Name(Build b) { return b >= 0 && b < kBuilds ? kInfo[b].name : kInfo[kUnknown].name; }

// ---- Addresses ----

// The running build's address of what the original build had at old: old itself there, the table's in a later build, kNowhere when the build
// isn't known or its table hasn't the place (then every read there fails and every check of it with it).
inline uint32_t MapVa(Build b, uint32_t old) {
    if (b == kOriginal)
        return old;
    if (b == kUpdate1210) {
        const VaRow* row = detail::Find(u1210::kVa, old);
        return row ? row->now : kNowhere;
    }
    return kNowhere;
}
// The same for an offset from the image base: kNowhere - kImageBase (wrapping) when there's no place, so that the image base plus it is kNowhere.
inline uint32_t MapRva(Build b, uint32_t oldRva) { return MapVa(b, oldRva + kImageBase) - kImageBase; }

// An address as the original build has it, read as the running build's wherever it's used as a number (old: the key itself). Its copy is its own
// (not trivial) so that the compiler's C4840, an error in this project, stops one handed to Log or printf as it is (the original build's number
// would be printed): such a place says static_cast<unsigned>(...) for the running build's.
struct Va {
    uint32_t old;
    constexpr Va(uint32_t v = 0) : old(v) {}
    constexpr Va(const Va& o) : old(o.old) {}
    constexpr Va& operator=(const Va& o) {
        old = o.old;
        return *this;
    }
    operator uintptr_t() const { return MapVa(Current(), old); }
    uintptr_t In(Build b) const { return MapVa(b, old); }
};
// An offset from the image base (bf3.exe+...), the same way.
struct Rva {
    uint32_t old;
    constexpr Rva(uint32_t v = 0) : old(v) {}
    constexpr Rva(const Rva& o) : old(o.old) {}
    constexpr Rva& operator=(const Rva& o) {
        old = o.old;
        return *this;
    }
    operator uintptr_t() const { return MapRva(Current(), old); }
    uintptr_t In(Build b) const { return MapRva(b, old); }
};

// An address as a pointer (a hook's target, a function to call), the running build's.
inline void* Ptr(const Va& v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }

// The key of an address or offset in the tables (the original build's VA).
inline constexpr uint32_t Key(const Va& v) { return v.old; }
inline constexpr uint32_t Key(const Rva& r) { return r.old + kImageBase; }

// ---- What the mod checks before it hooks, calls or reads ----

// "8B 46 ?? 08" as bytes and a mask (0 for "??"); how many, or 0 for anything else or more than most.
inline size_t ParseHex(const char* text, uint8_t* bytes, uint8_t* mask, size_t most) {
    size_t n = 0;
    const auto digit = [](char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; };
    for (const char* p = text; p && *p;) {
        if (*p == ' ') {
            ++p;
            continue;
        }
        if (n >= most || !p[1] || (p[2] && p[2] != ' '))
            return 0;
        if (p[0] == '?' && p[1] == '?') {
            bytes[n] = 0, mask[n] = 0;
        } else {
            const int hi = digit(p[0]), lo = digit(p[1]);
            if (hi < 0 || lo < 0)
                return 0;
            bytes[n] = static_cast<uint8_t>(hi * 16 + lo), mask[n] = 0xFF;
        }
        ++n;
        p += 2;
    }
    return n;
}

constexpr size_t kMostBytes = 256;

// Two hex patterns the same (bytes and "??" alike, spacing aside).
inline bool SamePattern(const char* a, const char* b) {
    uint8_t ab[kMostBytes], am[kMostBytes], bb[kMostBytes], bm[kMostBytes];
    const size_t an = ParseHex(a, ab, am, kMostBytes), bn = ParseHex(b, bb, bm, kMostBytes);
    return an && an == bn && std::memcmp(ab, bb, an) == 0 && std::memcmp(am, bm, an) == 0;
}

// The row of a later build's byte checks for the original build's place and bytes (the whole run, no "??" in it).
inline const BytesRow* BytesRowFor(Build b, uint32_t old, const uint8_t* was, size_t size) {
    if (b != kUpdate1210 || size == 0 || size > kMostBytes)
        return nullptr;
    for (const BytesRow* row = detail::Find(u1210::kBytes, old); row && row != detail::End(u1210::kBytes) && row->old == old; ++row) {
        uint8_t bytes[kMostBytes], mask[kMostBytes];
        if (ParseHex(row->was, bytes, mask, kMostBytes) == size && std::memcmp(bytes, was, size) == 0 &&
            std::memchr(mask, 0, size) == nullptr)
            return row;
    }
    return nullptr;
}

// Whether now (size bytes read from the running game at Va(old)) is what the build has there, given the original build's own bytes at old (was):
// was itself in the original build; the table's in a later one; never for a build not known or a place its table hasn't.
inline bool Same(Build b, uint32_t old, const uint8_t* was, const uint8_t* now, size_t size) {
    if (!now || !was)
        return false;
    if (b == kOriginal)
        return std::memcmp(now, was, size) == 0;
    const BytesRow* row = BytesRowFor(b, old, was, size);
    if (!row)
        return false;
    uint8_t bytes[kMostBytes], mask[kMostBytes];
    if (ParseHex(row->is, bytes, mask, kMostBytes) != size)
        return false;
    for (size_t i = 0; i < size; ++i)
        if ((now[i] & mask[i]) != (bytes[i] & mask[i]))
            return false;
    return true;
}
inline bool Same(uint32_t old, const uint8_t* was, const uint8_t* now, size_t size) { return Same(Current(), old, was, now, size); }

// The build's own bytes at Va(old) into out (size of them), given the original build's: false for a build not known or a place its table hasn't.
inline bool BytesOf(Build b, uint32_t old, const uint8_t* was, uint8_t* out, size_t size) {
    if (b == kOriginal) {
        std::memcpy(out, was, size);
        return true;
    }
    const BytesRow* row = BytesRowFor(b, old, was, size);
    uint8_t mask[kMostBytes];
    return row && ParseHex(row->is, out, mask, kMostBytes) == size && std::memchr(mask, 0, size) == nullptr;
}
inline bool BytesOf(uint32_t old, const uint8_t* was, uint8_t* out, size_t size) { return BytesOf(Current(), old, was, out, size); }

// A pattern in the source's hex text ("A1 ?? ?? ?? ?? 85 C0"): the build's own for the original build's place and pattern (the same text in the
// original build), nullptr for a build not known or a place its table hasn't.
inline const char* Pattern(Build b, uint32_t old, const char* was) {
    if (b == kOriginal)
        return was;
    if (b != kUpdate1210 || !was)
        return nullptr;
    for (const BytesRow* row = detail::Find(u1210::kBytes, old); row && row != detail::End(u1210::kBytes) && row->old == old; ++row)
        if (SamePattern(row->was, was))
            return row->is;
    return nullptr;
}
inline const char* Pattern(uint32_t old, const char* was) { return Pattern(Current(), old, was); }

// The FNV-1a 64 of size bytes at Va(old) in the build, given the original build's: was itself there, the table's in a later build, 0 (never a
// real function's) for a build not known or a function its table hasn't.
inline uint64_t Fnv(Build b, uint32_t old, uint32_t size, uint64_t was) {
    if (b == kOriginal)
        return was;
    if (b != kUpdate1210)
        return 0;
    for (const FnvRow* row = detail::Find(u1210::kFnv, old); row && row != detail::End(u1210::kFnv) && row->old == old; ++row)
        if (row->size == size && row->was == was)
            return row->is;
    return 0;
}
inline uint64_t Fnv(uint32_t old, uint32_t size, uint64_t was) { return Fnv(Current(), old, size, was); }

// The word the build has at Va(old), given the original build's (was): a vtable slot's function, a class id, a field record's word, a constant.
// False for a build not known or a word its table hasn't.
inline bool Word(Build b, uint32_t old, uint32_t was, uint32_t& is) {
    if (b == kOriginal) {
        is = was;
        return true;
    }
    if (b != kUpdate1210)
        return false;
    for (const WordRow* row = detail::Find(u1210::kWords, old); row && row != detail::End(u1210::kWords) && row->old == old; ++row)
        if (row->was == was) {
            is = row->is;
            return true;
        }
    return false;
}
inline bool Word(uint32_t old, uint32_t was, uint32_t& is) { return Word(Current(), old, was, is); }

// A pointer base from bf3vr.ini (an offset from the image base): as written in the original build; in a later one, where that build has the
// place the shipped ini names (one of its table's), or as written (one the finder saved in that build); 0 for a build not known (nothing of the
// game's read at a fixed place).
inline uint32_t IniBase(Build b, uint32_t raw) {
    if (b == kOriginal || raw == 0)
        return raw;
    if (b == kUpdate1210) {
        for (const IniRow& row : u1210::kIni)
            if (row.old == raw)
                return row.now;
        return raw;
    }
    return 0;
}
inline uint32_t IniBase(uint32_t raw) { return IniBase(Current(), raw); }

// ---- Telling the builds apart ----

// The code read to bear a stamp out: five places of the mod's features whose bytes the update changed (the original build's bytes at its places,
// the update's at its own), from the byte checks' table, so nothing is listed twice.
inline constexpr uint32_t kSites[] = {
    0x00696CD0,  // framemem: the shader system's end of frame
    0x01018215,  // fpbatch: the batch camera's origin test
    0x00EDEFC4,  // dllmain: the node step's own no-node path
    0x010A8510,  // vanknockrun: the animation signal's event handler
    0x00F985B9,  // ground: the level update's call of the flush
};

struct Verdict {
    Build build = kUnknown;      // the build, borne out
    Build stamped = kUnknown;    // the build its stamp names
    uint32_t stamp = 0;          // FileHeader.TimeDateStamp (0: the header not read)
    uint32_t checksum = 0;
    int sites = 0, same = 0;     // the code read and how much of it is as the stamped build's table has it
    uint32_t odd = 0;            // the first place that wasn't
};

// Judges an image through read(va, out, n) -> bool (the running game's own memory, or an image's): its PE header's stamp, then its code at kSites.
template <class Read>
Verdict Judge(Read&& read) {
    Verdict v;
    uint32_t peAt = 0, signature = 0;
    if (!read(kImageBase + 0x3C, &peAt, 4) || peAt < 0x40 || peAt > 0x1000 || !read(kImageBase + peAt, &signature, 4) || signature != 0x00004550u ||
        !read(kImageBase + peAt + 8, &v.stamp, 4))
        return v;
    read(kImageBase + peAt + 24 + 64, &v.checksum, 4);
    for (int b = kOriginal; b < kBuilds; ++b)
        if (kInfo[b].stamp == v.stamp)
            v.stamped = static_cast<Build>(b);
    if (v.stamped == kUnknown)
        return v;
    for (uint32_t site : kSites) {
        const BytesRow* row = nullptr;
        for (const BytesRow* r = detail::Find(u1210::kBytes, site); r && r != detail::End(u1210::kBytes) && r->old == site; ++r)
            if (!row)
                row = r;
        if (!row)
            continue;
        const char* text = v.stamped == kOriginal ? row->was : row->is;
        const uint32_t at = v.stamped == kOriginal ? row->old : row->now;
        uint8_t bytes[kMostBytes], mask[kMostBytes], now[kMostBytes];
        const size_t n = ParseHex(text, bytes, mask, kMostBytes);
        ++v.sites;
        bool same = n > 0 && read(at, now, n);
        for (size_t i = 0; same && i < n; ++i)
            same = (now[i] & mask[i]) == (bytes[i] & mask[i]);
        if (same)
            ++v.same;
        else if (!v.odd)
            v.odd = at;
    }
    if (v.sites == static_cast<int>(sizeof(kSites) / sizeof(kSites[0])) && v.same == v.sites)
        v.build = v.stamped;
    return v;
}

// The DLL's own (gamebuild.cpp). Begin, on the mod's start thread before anything reads the game: the running bf3.exe's stamp read at once (one
// of neither build, or an image not at 0x400000: kUnknown, said at once); a known stamp's code judged on a thread of its own every 25 ms (bf3.exe
// decrypts its code as it starts) till it's that build's at every site (the build set) or waitMs have gone by (kUnknown). The mod's start goes
// on meanwhile (the drawing and the controllers hooked as before); every feature that reads the game waits till the build is known. say(known,
// line): the verdict's one line, on the thread that reaches it.
using Say = void (*)(bool known, const char* line);
void Begin(unsigned waitMs, Say say);
// While the build is being judged, one more look at once (the game's own code calling the mod: its code is there by then; pad.cpp's controller
// callback, which comes once): whether the build is known.
bool Settle();

}  // namespace gamebuild
