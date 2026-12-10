#pragma once
// The glares inside a magnified lens (the owner, Operation Guillotine, 2026-12-09 06:33: "the light glares and reflections of light is not in par with
// the magnifications of the scope ... Sometimes they're not even connected to whatever light source they're coming from"). The glares he saw there are
// the eyes' own lens-flare quads: each a 6-vertex Draw into the eye's HDR picture, depth tested, never written, stencil off, placed and sized for the
// unmagnified eye from its own view and occlusion queries, drawn after the sight's glass (where scopezoom.cpp puts the magnified picture). At power P a
// lamp at angle a off the sight's line shows at P a inside the lens while its glare stays at a, 1/P of the size; a ghost lined up through the middle
// of the eye's picture lands in the lens with no light there. The scope's own picture (scopeview.cpp's second renderer) has its lens flares off.
//
// weapon.txt "scopeglare":
//   0  as before: the eyes' glares over a magnified lens; the scope's picture without glares of its own.
//   1  the eyes' glares kept off a magnified lens: the sight's glass draw that carries the lens writes one private stencil bit where it is drawn (0x80
//      the left eye, 0x40 the right), under the glass's own depth test and the lens shader's own discards, the game's own bits written exactly as the
//      game writes them; each glare quad after it in the same eye pass gets a stencil test added (NOT_EQUAL on that bit, nothing written), so it draws
//      everywhere but the lens. Outside the lens every glare is the game's (the sun's yellow at 35%, the blue flare, the dirty lens's blobs).
//   2  as 1, and the scope's picture draws the engine's own lens flares, placed, sized and occluded for the scope's camera (scopeview.cpp).
// "scopeglare" alone: 1. No line: kBuiltIn (the line taken away: the built-in again at the next read, nothing sticks). Reflex sights (power under
// lensaxes::kReflexBelow) are never marked.
//
// Pure and header only: no game, no D3D11 call (its types only). tools/scopeglaretest.cpp runs every rule here, the stencil's arithmetic on a grid,
// and the logged frames of 2026-11-05 and 2026-11-16 (docs/research/scope-glare.md).

#include <d3d11.h>

#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "lensaxes.h"
#include "weaponwords.h"

namespace scopeglare {

// The built-in mode, with no "scopeglare" line: 0 until the main session's in-game films pass (then 2, or 1: docs/research/scope-glare.md, its verdict).
inline constexpr int kBuiltIn = 0;

// The eyes' private stencil bits: never in a reference the game draws with (its own are 0, 1, 2 and 32 in every logged frame).
inline constexpr UINT8 kLeftBit = 0x80, kRightBit = 0x40, kOurBits = 0xC0;
inline constexpr UINT8 EyeBit(int eye) { return eye == 1 ? kRightBit : kLeftBit; }  // (an eye not known: the left's)

// ---- The word ----
// The first 1023 bytes of weapon.txt (as skin.cpp's ReadWeaponSelection reads them), line by line; a word only where it stands alone
// (weaponwords::WordAt: never inside another word, nor glued on by an underscore). "scopeglare" alone 1; a number after it clamped to 0..2; the last
// such line wins. -1: no line.
inline int WordIn(const char* text) {
    if (!text)
        return -1;
    char copy[1024];
    size_t n = 0;
    while (n < sizeof(copy) - 1 && text[n])
        ++n;
    std::memcpy(copy, text, n);
    copy[n] = 0;
    int word = -1;
    for (char* line = copy; line && *line;) {
        char* next = std::strchr(line, '\n');
        if (next)
            *next++ = 0;
        if (const char* at = weaponwords::WordAt(line, "scopeglare")) {
            const char* p = at + 10;
            while (*p == ' ' || *p == '\t')
                ++p;
            long value = 1;
            if ((*p >= '0' && *p <= '9') || ((*p == '-' || *p == '+') && p[1] >= '0' && p[1] <= '9'))
                value = std::strtol(p, nullptr, 10);
            word = value < 0 ? 0 : value > 2 ? 2 : static_cast<int>(value);
        }
        line = next;
    }
    return word;
}

// The mode a word gives: no line (-1), the built-in.
inline int ModeOf(int word) { return word < 0 ? kBuiltIn : word > 2 ? 2 : word; }

// The scope's own picture draws the engine's lens flares (scopeview.cpp's ApplyOwnFlares).
inline bool OwnFlares(int mode) { return mode >= 2; }

// ---- Which lenses are marked ----
// A magnified sight's lens, the mode on, never while the second renderer draws (its own picture has no lens).
inline bool MarkWanted(int mode, float power, bool secondDrawing) { return mode >= 1 && power >= lensaxes::kReflexBelow && !secondDrawing; }

// A depth view the mark can be written into: one with a stencil, not read-only there.
inline bool DepthCanMark(DXGI_FORMAT format, UINT flags) {
    const bool stencil = format == DXGI_FORMAT_D24_UNORM_S8_UINT || format == DXGI_FORMAT_D32_FLOAT_S8X24_UINT;
    return stencil && !(flags & D3D11_DSV_READ_ONLY_STENCIL);
}

// D3D11's default depth-stencil state (what a null state draws with).
inline D3D11_DEPTH_STENCIL_DESC DefaultDesc() {
    D3D11_DEPTH_STENCIL_DESC d{};
    d.DepthEnable = TRUE;
    d.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    d.DepthFunc = D3D11_COMPARISON_LESS;
    d.StencilEnable = FALSE;
    d.StencilReadMask = D3D11_DEFAULT_STENCIL_READ_MASK;
    d.StencilWriteMask = D3D11_DEFAULT_STENCIL_WRITE_MASK;
    d.FrontFace = {D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_COMPARISON_ALWAYS};
    d.BackFace = d.FrontFace;
    return d;
}

// The glass's state with the mark: m from g, its depth test the game's; mref the reference to draw it with. False (why says it): the game's own
// stencil couldn't be kept bit for bit with the mark beside it, or the mark would reach past the glass's drawn pixels; then the glass is drawn as the
// game draws it and its lens isn't marked.
//   Stencil off: on, nothing read, only the bit written, ALWAYS, the bit replaced where the glass passes its depth test.
//   Stencil on: the game's test reading its own bits alone (read mask without ours: our bits never change whether it passes), its reference without
//     ours (refused if it has them); its pass op REPLACE: the game's bits written as it writes them, the other eye's bit left alone, this eye's set;
//     KEEP: only this eye's bit written (REPLACE on it). Refused: a fail or depth-fail op that isn't KEEP (one write mask for every op: the bit would be
//     written where the glass isn't drawn), the faces' pass ops differing, any other pass op (INCR, ZERO ...: the bit not set as one).
inline bool MarkVariant(const D3D11_DEPTH_STENCIL_DESC& g, UINT ref, UINT8 bit, D3D11_DEPTH_STENCIL_DESC& m, UINT& mref, const char*& why) {
    m = g;
    mref = 0;
    why = nullptr;
    if (!g.StencilEnable) {
        m.StencilEnable = TRUE;
        m.StencilReadMask = 0;
        m.StencilWriteMask = bit;
        for (D3D11_DEPTH_STENCILOP_DESC* face : {&m.FrontFace, &m.BackFace})
            *face = {D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_REPLACE, D3D11_COMPARISON_ALWAYS};
        mref = bit;
        return true;
    }
    if ((ref & kOurBits) || ref > 0xFF) {
        why = "the glass's reference uses the mark's bits";
        return false;
    }
    for (const D3D11_DEPTH_STENCILOP_DESC* face : {&g.FrontFace, &g.BackFace})
        if (face->StencilFailOp != D3D11_STENCIL_OP_KEEP || face->StencilDepthFailOp != D3D11_STENCIL_OP_KEEP) {
            why = "the glass's stencil fail ops would mark beyond the lens";
            return false;
        }
    if (g.FrontFace.StencilPassOp != g.BackFace.StencilPassOp) {
        why = "the glass's two faces' stencil pass ops differ";
        return false;
    }
    const D3D11_STENCIL_OP pass = g.FrontFace.StencilPassOp;
    if (pass != D3D11_STENCIL_OP_REPLACE && pass != D3D11_STENCIL_OP_KEEP) {
        why = "the glass's stencil pass op would not set the mark as one bit";
        return false;
    }
    m.StencilReadMask = static_cast<UINT8>(g.StencilReadMask & ~kOurBits);
    if (pass == D3D11_STENCIL_OP_REPLACE) {
        m.StencilWriteMask = static_cast<UINT8>((g.StencilWriteMask & ~kOurBits) | bit);
    } else {
        m.StencilWriteMask = bit;
        m.FrontFace.StencilPassOp = m.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
    }
    mref = (ref & ~static_cast<UINT>(kOurBits)) | bit;
    return true;
}

// ---- Which draws are kept off ----
// A glare quad's draw as the game makes them: 6 vertices, depth tested, depth never written, no stencil test of its own.
inline bool GlareLike(UINT vertexCount, const D3D11_DEPTH_STENCIL_DESC& d) {
    return vertexCount == 6 && d.DepthEnable && d.DepthWriteMask == D3D11_DEPTH_WRITE_MASK_ZERO && !d.StencilEnable;
}

// The glare's state kept off the lens: its depth test the game's; the stencil read on the bit alone, NOT_EQUAL, nothing written. Drawn with the
// bit as its reference: it passes exactly where the bit is clear (everywhere but the lens).
inline D3D11_DEPTH_STENCIL_DESC KeptOff(const D3D11_DEPTH_STENCIL_DESC& g, UINT8 bit) {
    D3D11_DEPTH_STENCIL_DESC k = g;
    k.StencilEnable = TRUE;
    k.StencilReadMask = bit;
    k.StencilWriteMask = 0;
    k.FrontFace = {D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_COMPARISON_NOT_EQUAL};
    k.BackFace = k.FrontFace;
    return k;
}

// ---- D3D11's stencil arithmetic (the tests run every state through it) ----
inline bool Compare(D3D11_COMPARISON_FUNC f, UINT8 a, UINT8 b) {
    switch (f) {
    case D3D11_COMPARISON_NEVER: return false;
    case D3D11_COMPARISON_LESS: return a < b;
    case D3D11_COMPARISON_EQUAL: return a == b;
    case D3D11_COMPARISON_LESS_EQUAL: return a <= b;
    case D3D11_COMPARISON_GREATER: return a > b;
    case D3D11_COMPARISON_NOT_EQUAL: return a != b;
    case D3D11_COMPARISON_GREATER_EQUAL: return a >= b;
    default: return true;  // ALWAYS
    }
}
// The stencil test: (reference & read mask) func (stored & read mask). Stencil off: it passes.
inline bool StencilPasses(const D3D11_DEPTH_STENCIL_DESC& d, bool frontFace, UINT ref, UINT8 stored) {
    if (!d.StencilEnable)
        return true;
    const D3D11_DEPTH_STENCILOP_DESC& face = frontFace ? d.FrontFace : d.BackFace;
    return Compare(face.StencilFunc, static_cast<UINT8>(ref & d.StencilReadMask), static_cast<UINT8>(stored & d.StencilReadMask));
}
inline UINT8 StencilOp(D3D11_STENCIL_OP op, UINT8 stored, UINT ref) {
    switch (op) {
    case D3D11_STENCIL_OP_ZERO: return 0;
    case D3D11_STENCIL_OP_REPLACE: return static_cast<UINT8>(ref);
    case D3D11_STENCIL_OP_INCR_SAT: return stored == 0xFF ? stored : static_cast<UINT8>(stored + 1);
    case D3D11_STENCIL_OP_DECR_SAT: return stored == 0 ? stored : static_cast<UINT8>(stored - 1);
    case D3D11_STENCIL_OP_INVERT: return static_cast<UINT8>(~stored);
    case D3D11_STENCIL_OP_INCR: return static_cast<UINT8>(stored + 1);
    case D3D11_STENCIL_OP_DECR: return static_cast<UINT8>(stored - 1);
    default: return stored;  // KEEP
    }
}
// The stored value after a pixel of a draw (its depth test passed or not): the op the tests pick, through the write mask. Stencil off: unchanged.
inline UINT8 StencilAfter(const D3D11_DEPTH_STENCIL_DESC& d, bool frontFace, UINT ref, UINT8 stored, bool depthPasses) {
    if (!d.StencilEnable)
        return stored;
    const D3D11_DEPTH_STENCILOP_DESC& face = frontFace ? d.FrontFace : d.BackFace;
    const D3D11_STENCIL_OP op = !StencilPasses(d, frontFace, ref, stored) ? face.StencilFailOp : !depthPasses ? face.StencilDepthFailOp : face.StencilPassOp;
    const UINT8 value = StencilOp(op, stored, ref);
    return static_cast<UINT8>((stored & ~d.StencilWriteMask) | (value & d.StencilWriteMask));
}

// ---- The mark, draw by draw ----
// The lens marked in an eye's pass: on the context its glass was drawn on, in that depth view's texture (both compared only: the caller holds the
// texture while the mark is open), with that eye's bit.
struct Mark {
    const void* ctx = nullptr;
    const void* depth = nullptr;
    UINT8 bit = 0;
    int eye = -1;
    bool open = false;
};
enum Verdict { kAsTheGame, kKeptOff, kClosed };
// A Draw of 6 vertices while a mark may be open:
//   kept off: on the mark's context, into its depth texture, an HDR target, glare-like;
//   closed: on its context with any other depth texture or none (the eye's pass is over: its bloom binds none; the caller lets go of the texture);
//   otherwise as the game draws it (another context, no mark, the second renderer drawing, not glare-like, not the HDR picture).
inline Verdict OnDraw(Mark& m, const void* ctx, const void* depthTexture, bool glareLike, bool hdrTarget, bool secondDrawing) {
    if (!m.open || secondDrawing || ctx != m.ctx)
        return kAsTheGame;
    if (depthTexture != m.depth) {
        m.open = false;
        return kClosed;
    }
    return glareLike && hdrTarget ? kKeptOff : kAsTheGame;
}

// ---- The scope's own lens flares (scopeview.cpp's ApplyOwnFlares, each dispatch of the second renderer) ----
// Its lens flares and their occlusion queries (its own settings' +1BE and +1C1, in the clone at +8988) on only for mode 2, its flare object made
// (+8BA4) and reading its own live settings (the object's +C the same as the renderer's +8984); else off. written: what the clone holds by the mod's
// last write (0 as OwnSettings made it). Written only when that changes.
enum class FlareWhy { kOn, kOff, kNoObject, kOtherSettings };
struct FlareStep {
    bool write = false;
    uint8_t value = 0;
    FlareWhy why = FlareWhy::kOff;
};
inline FlareStep StepOwnFlares(int mode, uint32_t flare, uint32_t flareReads, uint32_t ownLive, int written) {
    FlareStep s;
    if (!OwnFlares(mode))
        s.why = FlareWhy::kOff;
    else if (!flare)
        s.why = FlareWhy::kNoObject;
    else if (!ownLive || flareReads != ownLive)
        s.why = FlareWhy::kOtherSettings;
    else
        s.why = FlareWhy::kOn;
    s.value = s.why == FlareWhy::kOn ? 1 : 0;
    s.write = (written != 0) != (s.value != 0);
    return s;
}

}  // namespace scopeglare
