#pragma once
// BF3's own hit indicator: the X the HUD flashes round the middle of the view when a round of the player's hits a soldier (and, seated, the vehicle's
// same one). In a headset it sits locked to the middle of the view at infinity, copied into both eyes (overlay.cpp), not where the gun points: the owner,
// 2026-12-02, after Uprising: "Why am I seeing hit markers?". Left out of the HUD as the game's crosshair is (on by default), unless weapon.txt says
// "hitmarkers 1".
//
// Found offline in the game's own files (tools\gamesounds.cpp --ui, 2026-12-02): the HUD's Flash movie ui/assets/hitindicator (also imported whole by
// ui/assets/vehiclesimplehitindicator, the seat's) draws one picture, hitindicator_i1, a 16 x 16 BC3 (DXT5) sheet of one diagonal white stroke, one mip
// level (the texture's resource: version 10, format 2, 256 bytes), placed four times about the middle (mirrored, 15 to 20 px out on its 1280 x 720
// stage; eight at its "level3"), each a bitmap-filled rectangle: a 6-index quad on that sheet, as the crosshair's four ticks are on theirs (its own
// movie ui/assets/crosshair: crosshair_i1, 128 x 64 BC3, the rule overlay.cpp has had since 2026-10-31). In the 'tail' dumps of play (no hit: 10-30,
// 11-05, 11-16, 12-02 in the Humvee's seat) no HUD draw ever had a 16 x 16 sheet; the seat's own crosshair is the soldier's (its four ticks left out
// there too: the 12-02 seat dump's draws 6-9).
// Other 16 x 16 BC3 sheets the game has (the menus' "locked" icon, the jets' and helicopters' bank angle, missiles, radar altitude, the gunner's
// direction, the vehicles' warnings and static art: tools\gamesounds --ui ui/) are told apart by their data: the texture hook (shaders.cpp) hashes each
// 16 x 16 BC3 sheet's first mip as the game makes it and marks it on the texture itself (its private data, kMarkGuid: freed with it, so a pointer used
// again for another texture carries no old mark). A sheet whose making wasn't seen with its data (none given to CreateTexture2D) has no mark, and a
// 6-index quad on it is taken as the hit indicator by its size alone, as in play no other 16 x 16 BC3 sheet is on the soldier's HUD.
// (The damage indicator, the red arcs round the middle pointing where a hit came from, is its own movie, ui/assets/damageindicator: an 80 x 49 arc off its
// own sheet, damageindicator_i1, 128 x 64 BC3 like the crosshair's, each half a 6-index quad: the crosshair's rule of 2026-10-31 most likely takes it too.
// Not changed here.)
// Header only, no game memory: tools\overlaytest.cpp runs it.

#include <guiddef.h>

#include <cstddef>
#include <cstdint>

namespace hudmarks {

// The texture's private data: one byte, a Mark.
// {6f3b2c51-8d4e-4a7b-9c1f-2e5d7a9b0c43}
inline constexpr GUID kMarkGuid = {0x6f3b2c51, 0x8d4e, 0x4a7b, {0x9c, 0x1f, 0x2e, 0x5d, 0x7a, 0x9b, 0x0c, 0x43}};

enum Mark : uint8_t {
    kNone = 0,          // not marked: not a 16 x 16 BC3 sheet, or its making not seen with its data
    kHitIndicator = 1,  // the hit indicator's own sheet, by its data
    kOther = 2,         // another 16 x 16 BC3 sheet (a vehicle's HUD art, a menu's icon)
};

// FNV-1a 64 over the sheet's first mip as the game's own file has it (ui/assets/hitindicator/hitindicator_i1's chunk: its 256 bytes, four rows of four
// 16-byte blocks), the same hash shaders.cpp keeps for the scope sheet. (The others' differ: 0x033b2441e250f682 the vehicles' and aircraft's five,
// 0x529ffb77742f5a35 the missiles' two, 0x5d916c02e9ffe0cf the menus' "locked".)
constexpr uint64_t kHitIndicatorHash = 0xb609cb530023d105ull;
constexpr unsigned kSide = 16, kBlockRows = kSide / 4, kRowBytes = kSide / 4 * 16;  // a BC3 row of blocks: four 16-byte blocks

// DXGI's BC3 formats (typeless, UNORM, UNORM_SRGB: 76, 77, 78).
inline bool Bc3(int format) {
    return format == 76 || format == 77 || format == 78;
}

// A 16 x 16 BC3 sheet of one mip level, one slice: the hit indicator's kind.
inline bool Sheet16(uint32_t width, uint32_t height, int format, uint32_t mips, uint32_t slices = 1) {
    return width == kSide && height == kSide && Bc3(format) && mips == 1 && slices == 1;
}

// The hash of a 16 x 16 BC3 sheet's first mip as CreateTexture2D is given it (its rows of blocks pitch bytes apart): kRowBytes of each row.
inline uint64_t HashSheet(const void* data, size_t pitch) {
    uint64_t c = 1469598103934665603ull;
    const auto* p = static_cast<const uint8_t*>(data);
    for (unsigned row = 0; row < kBlockRows; ++row)
        for (unsigned i = 0; i < kRowBytes; ++i)
            c = (c ^ p[row * pitch + i]) * 1099511628211ull;
    return c;
}

// What a texture just made is (shaders.cpp's hook): kNone unless a 16 x 16 BC3 sheet made with its data (and a pitch that holds a row of blocks).
inline Mark MarkOf(uint32_t width, uint32_t height, int format, uint32_t mips, uint32_t slices, const void* data, size_t pitch) {
    if (!Sheet16(width, height, format, mips, slices) || !data || pitch < kRowBytes)
        return kNone;
    return HashSheet(data, pitch) == kHitIndicatorHash ? kHitIndicator : kOther;
}

// A HUD draw (count: its indices) whose pixel shader's first texture is that: left out (true) unless kept ("hitmarkers 1"). The hit indicator's own
// sheet by its mark whatever its count; a 16 x 16 BC3 sheet with no mark by its size, a quad's 6 indices only; another sheet's mark, never.
inline bool LeaveOut(bool keep, uint32_t count, uint32_t width, uint32_t height, int format, uint32_t mips, Mark mark) {
    if (keep)
        return false;
    if (mark == kHitIndicator)
        return true;
    if (mark == kOther)
        return false;
    return count == 6 && Sheet16(width, height, format, mips);
}

}  // namespace hudmarks
