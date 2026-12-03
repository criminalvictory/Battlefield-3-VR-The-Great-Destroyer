#pragma once
// The probe's look for the grenade's own flight (weapon.txt "grenadeprobe 2": src\grenades.cpp's watch): the walk of the game's memory itself, by
// src\grenade.h's watch rules. Run on the look's own thread at the lowest priority Windows gives (scanthread.h's ScanThread), never on a frame's.
// Windows, no game: tools\grenadetest.cpp walks its own memory with places it planted (rows w4-w7).
//
// AMD: only committed read-write pages with no modifier are read (never write-combined or uncached: what a driver maps for the card), a 256 KB piece
// that costs the thread more of its own cycles than plain RAM can (grenade::watch::kSlowCycles) leaves the rest of its region with none of its own
// places taken (never a place the sampling would read on a frame's thread: the review of 2026-12-02), each place's round read and kept only inside its
// own region (Hit's lo, hi: the sampling reads no further), and a walk past kLookMostSeconds stops: each said by the caller's lines.

#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <vector>

#include "aimmemory.h"
#include "grenade.h"

namespace grenadewalk {

struct Result {
    std::vector<grenade::watch::Hit> hits;
    int regions = 0;        // regions read
    int slow = 0;           // regions left part read: a piece too slow for plain RAM
    bool capped = false;    // kScanMost places taken: the rest of memory not looked at
    bool timedOut = false;  // past kLookMostSeconds: the rest not looked at
    float seconds = 0.0f;   // the walk's own time
    float endAt = 0.0f;     // s from the walk's `from` it ended
};

inline float SecondsSince(const LARGE_INTEGER& from) {
    LARGE_INTEGER now, frequency;
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&frequency);
    return frequency.QuadPart > 0 ? static_cast<float>(static_cast<double>(now.QuadPart - from.QuadPart) / static_cast<double>(frequency.QuadPart)) : 0.0f;
}

// Every place holding target in the memory a look reads (grenade::watch::Reads), but skip, every thread's stack (a thread's locals: the mod's own
// copies of the address, the game's of a moment), the walk's own (its piece, its buffer round a place) and a slow piece's (slowCycles: its thread's
// cycles for one, kSlowCycles but in tools\grenadetest.cpp): each with the time it was read (s from `from`), the memory round it as one number and, an eye
// given, how near a thing round it lies to that eye, and the window round it inside its region. Its own buffers wiped as it ends (never a place of a
// later walk's).
inline void Walk(uint32_t target, uintptr_t skip, const float* eye, const LARGE_INTEGER& from, Result& out,
                 uint64_t slowCycles = grenade::watch::kSlowCycles) {
    namespace w = grenade::watch;
    out = Result{};
    std::vector<uint32_t> piece(64 * 1024);
    const uint64_t pieceBytes = piece.size() * sizeof(uint32_t);
    const auto own = reinterpret_cast<uintptr_t>(piece.data());
    std::vector<uint8_t> round(w::kBefore + w::kAfter);
    const auto ownRound = reinterpret_cast<uintptr_t>(round.data());
    std::vector<uintptr_t> stacks;
    aimmemory::AddThreadStacks(stacks);
    {
        MEMORY_BASIC_INFORMATION mine{};
        VirtualQuery(&mine, &mine, sizeof(mine));  // (this thread's own, whatever the list gave)
        stacks.push_back(reinterpret_cast<uintptr_t>(mine.AllocationBase));
    }
    const auto aStack = [&](uintptr_t allocation) { return std::find(stacks.begin(), stacks.end(), allocation) != stacks.end(); };
    LARGE_INTEGER start;
    QueryPerformanceCounter(&start);
    const HANDLE self = GetCurrentProcess(), thread = GetCurrentThread();
    MEMORY_BASIC_INFORMATION info;
    for (uint64_t at = 0x10000; at < 0x100000000ull && VirtualQuery(reinterpret_cast<LPCVOID>(static_cast<uintptr_t>(at)), &info, sizeof(info)) == sizeof(info);) {
        const uint64_t base = reinterpret_cast<uintptr_t>(info.BaseAddress), end = base + info.RegionSize;
        if (w::Reads(info.State, info.Protect) && !aStack(reinterpret_cast<uintptr_t>(info.AllocationBase))) {
            ++out.regions;
            for (uint64_t from2 = base; from2 + 4 <= end;) {
                if (SecondsSince(start) > w::kLookMostSeconds) {
                    out.timedOut = true;
                    break;
                }
                const SIZE_T want = static_cast<SIZE_T>(std::min<uint64_t>(pieceBytes, end - from2));
                ULONG64 before = 0, after = 0;
                const bool cycles = QueryThreadCycleTime(thread, &before) != FALSE;
                SIZE_T got = 0;
                if (!ReadProcessMemory(self, reinterpret_cast<LPCVOID>(static_cast<uintptr_t>(from2)), piece.data(), want, &got) || got < 4)
                    break;
                // (Not plain RAM: the rest of this region left, and none of this piece's places taken, nor their rounds read: the sampling would read
                // round them on a frame's thread, 24 frames.)
                if (cycles && QueryThreadCycleTime(thread, &after) != FALSE && w::Slow(after - before, slowCycles)) {
                    ++out.slow;
                    break;
                }
                const float readAt = SecondsSince(from);
                for (size_t i = 0; i < got / 4; ++i) {
                    if (piece[i] != target)
                        continue;
                    const uint64_t place = from2 + i * 4;
                    if (place == skip || (place >= own && place < own + pieceBytes) || (place >= ownRound && place < ownRound + round.size()))
                        continue;
                    if (out.hits.size() >= static_cast<size_t>(w::kScanMost)) {
                        out.capped = true;
                        break;
                    }
                    grenade::watch::Hit h;
                    h.place = static_cast<uint32_t>(place);
                    h.at = readAt;
                    // The memory round it, within its region (the rest as 0xFF): one number, and the nearest thing to the eye in it; that window kept for
                    // the sampling (never past the region's ends).
                    std::fill(round.begin(), round.end(), static_cast<uint8_t>(0xFF));
                    const uint64_t lo = std::max<uint64_t>(place - w::kBefore, base), hi = std::min<uint64_t>(place + w::kAfter, end);
                    h.lo = static_cast<uint32_t>(lo);
                    h.hi = static_cast<uint32_t>(std::min<uint64_t>(hi, 0xFFFFFFFFull));
                    SIZE_T read = 0;
                    if (hi > lo)
                        ReadProcessMemory(self, reinterpret_cast<LPCVOID>(static_cast<uintptr_t>(lo)), round.data() + (lo - (place - w::kBefore)),
                                          static_cast<SIZE_T>(hi - lo), &read);
                    h.hash = w::Hash(round.data(), round.size());
                    if (eye)
                        h.toEye = w::Nearest(reinterpret_cast<const float*>(round.data()), w::kFloats, eye);
                    out.hits.push_back(h);
                }
                if (out.capped)
                    break;
                from2 += want;
            }
        }
        if (out.capped || out.timedOut || end <= at)
            break;
        at = end;
    }
    out.seconds = SecondsSince(start);
    out.endAt = SecondsSince(from);
    SecureZeroMemory(piece.data(), static_cast<SIZE_T>(pieceBytes));
    SecureZeroMemory(round.data(), round.size());
}

}  // namespace grenadewalk
