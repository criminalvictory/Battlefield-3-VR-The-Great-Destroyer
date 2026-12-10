#pragma once

// Hosting a lying gun's draws on the graphics card (hostrules.h says what and why; this is its graphics part).
//
// Kept (Begin, Note, End), on the thread that draws the gun lying (skin.cpp DrawHeldPart, a held gun let go of while it's still the game's weapon):
// every draw the mod makes of it then with its own palette is noted (its indices, the rasterizer state it's drawn with: a mirrored side, both faces,
// no near cut; its palette, the bones put on the gun's own frame: hostrules::Rel), and at its first time and then every 2 s the draw's whole state as
// the game set it: its input layout, the mesh (copied on the graphics card into a buffer of the mod's own, CopyResource: never mapped, never read by
// the processor, AMD's write-combined memory never touched; one over 8 MB is held as the game's instead), its shaders, their constant buffers (the
// views' left to each pass, the game's per-draw block to the mod's bones, an immutable one as the game's, every other copied on the card as it was for
// that draw), textures and samplers, its blend and depth states, and the kind of pass it's in (its targets, its depth, colour written or not).
//
// Hosted (Host), right after a draw of another gun the game draws (its colour draw, its depth pass): every kept draw of that pass's kind is drawn with
// its states, that pass's own view (each eye's: both eyes, each its depth), its bones placed on the gun's frame where loose has it now in that draw's
// space; in the G-buffer, so the game lights it as it lights its own. Everything touched is put back as it was (the input stage, the shaders and all
// they had bound, the rasterizer, blend and depth states, the predicate); targets, viewports and scissors are never touched.
//
// Which kept draws (the review of d43b6df): only those noted within hostrules::kNotedWithinMs of the kind's newest note (a part the game stopped drawing
// is let go of, with the mesh copies no kept draw uses any more); a pixel shader's view slot bound from the vertex shader's view when it has none of its
// own (hostrules::PickView: a stale view left bound in that slot never left a colour draw out again); and a kind's depth draws in an eye only right after
// its colour draws were all drawn in that eye's colour pass (hostrules::DepthAfterColour: never its depth and stencil alone, a silhouette).
//
// Threads. Begin, Note and End: the threads the game records its draws on (one draw at a time on each, a thread's notes its own). Host: likewise.
// Ready, Info, Sweep, Clear, the settings and the stats: any. One mutex of this file's own, never held while another of the mod's is waited for.

#include <d3d11.h>

#include <cstdint>

#include "hostrules.h"

namespace gunhost {

using DrawIndexedFn = void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, UINT, UINT, INT);
using MapFn = HRESULT(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, ID3D11Resource*, UINT, D3D11_MAP, UINT, D3D11_MAPPED_SUBRESOURCE*);
using UnmapFn = void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, ID3D11Resource*, UINT);
// The draw, map and unmap of that context past the mod's own hooks (skin.cpp's g_origDrawIndexed, g_origMap, g_origUnmap: the mod's palette is no
// upload of the game's to look at, its draws no game's draw to place), and which buffers the first-person views went into (skin::ViewBufferKind;
// null: by the 352-byte size alone).
struct Fns {
    DrawIndexedFn draw = nullptr;
    MapFn map = nullptr;
    UnmapFn unmap = nullptr;
    int (*viewKind)(ID3D11Resource*) = nullptr;
};

// The mod's own draws noted for one draw of the game's (a body round a handle drawn apart, a cover's two sides): the Mk11's depth body with its handle
// and shaft out is 9 (3 pieces, 2 handle runs, 4 shaft faces: the review of d43b6df; 8 left it unkept); more: that draw isn't kept (said: Stats::refused).
constexpr int kMostSubs = 12;
constexpr unsigned long long kRefreshMs = 2000;  // a kept draw's state kept again this often while the game draws it lying
constexpr UINT kMeshCopyMost = 8u << 20;  // bytes: a vertex or index buffer up to this is copied; a bigger one held as the game's

// ---- Keeping ----
void Begin();
bool Noting();
void Note(ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const void* palette, UINT size);
// Keeps what was noted since Begin for kind's draw (count, start, base): pose is the gun's frame where those draws placed it, in their space (the bones
// are kept on it); paletteBuffer the game's per-draw block bound for the draw (its slots are the palette's). Nothing noted, a pose that can't be
// inverted, or hosting off: nothing kept. now: ms (GetTickCount64).
void End(ID3D11DeviceContext* ctx, const Fns& fns, uint32_t kind, UINT count, UINT start, INT base, const float* pose, ID3D11Resource* paletteBuffer,
         unsigned long long now);
void Cancel();

// ---- Hosting ----
// The kind of pass the draw on ctx is in now, and its hash (0: no depth target: no pass of a kept draw's).
uint32_t PassNow(ID3D11DeviceContext* ctx, hostrules::Pass* out = nullptr);
// The first vertex shader constant buffer bound now that is a view's (fns.viewKind, or 352 bytes), for the once-a-pass key; 0 none.
uintptr_t ViewNow(ID3D11DeviceContext* ctx, const Fns& fns);
struct HostOut {
    int draws = 0;            // drawn (each noted draw of each kept draw of this pass)
    int kept = 0;             // its kept draws of this pass
    const char* why = "";     // nothing drawn: why
};
// Every kept draw of kind of the pass ctx is in, drawn as above, its gun's frame at frameInDraw (hostrules::FrameInDraw: this draw's space). eye: the
// view's (-1 not known, 0 left, 1 right: skin.cpp ToArms's); frame: the frame it's drawn for (skin.cpp's g_frameSerial): its depth draws wait on its
// colour draws in that eye (hostrules::DepthAfterColour).
HostOut Host(ID3D11DeviceContext* ctx, const Fns& fns, uint32_t kind, const float* frameInDraw, unsigned long long now, int eye, uint32_t frame);

// A colour draw of kind kept (with its state, noted lately: hostrules::NotedLately), not idle (kept again or hosted within hostrules::kIdleMs).
bool Ready(uint32_t kind, unsigned long long now);
struct KindInfo {
    int colour = 0, depth = 0, subs = 0;   // its kept draws that write colour, that don't; the mod's draws noted for them
    int meshCopied = 0, meshHeld = 0;      // its buffers copied on the card, held as the game's
    unsigned long long keptAt = 0;         // ms, its state last kept
    char draws[160] = "";                  // "22194/312 colour 2 subs, 22506/22506 depth" (for the log)
    char cbs[160] = "";                    // its first colour draw's constant buffers: " vs 0:352 view 2:4096 palette ps 1:64 copy"
};
bool Info(uint32_t kind, KindInfo& out);
// Kinds neither hosted (hosted[n]) nor kept again within hostrules::kIdleMs: let go (their references and copies). Once a second is plenty.
void Sweep(unsigned long long now, const uint32_t* hosted, int n);
// Everything let go of (weapon.txt "lyinghost 0").
void Clear();
// weapon.txt "lyinghostexact 1": a colour draw that tests EQUAL against its own depth draw drawn so (hostrules::Relaxed); 0, the default: LESS_EQUAL.
void SetExact(bool exact);

// ---- The grenade in the hand (grenadedraw.h, docs/research/grenade-hand.md): the game's own M67 draw kept as the game drew it, drawn at the mod's bones
// Keeps the draw on ctx now as the game drew it (its whole state as End keeps one; its mesh copied on the card): one sub-draw, the game's own (count,
// start, base, its rasterizer state), no noted draws of the mod's; block: the game's per-draw block for it as uploaded (the mod's own copy: never a
// mapped pointer), its bones replaced at each host, the rest kept. Kept again every kRefreshMs while the game draws it. A state the mod made for the kind
// (Adopt) is replaced by it. Its kind is counted as any other's for the cap unless pinned (Pin).
void KeepAsDrawn(ID3D11DeviceContext* ctx, const Fns& fns, uint32_t kind, UINT count, UINT start, INT base, ID3D11Resource* paletteBuffer, const void* block,
                 UINT size, unsigned long long now);
// Every kept draw of kind of the pass ctx is in, drawn with these bones (n of them, in the draw's space; every other of the 60 zero; the rest of the block
// as kept), its own state; noNearCut: drawn with its rasterizer state's near cut off (a thing in a hand, nearer the eye than the 6 cm near plane). eye and
// frame as Host's (its depth draws only after its colour draws in that eye). A kept draw of the mod's making (Adopt) takes the first pass of its kind
// (colour or depth) it's hosted in.
HostOut HostBones(ID3D11DeviceContext* ctx, const Fns& fns, uint32_t kind, const float* bonesInDraw, int n, bool noNearCut, unsigned long long now, int eye,
                  uint32_t frame);
// Kept for the run: never let go by Sweep's idle rule nor by the cap on kinds (hostrules::Pins); let go only by Clear (lyinghost 0) or a device's change.
void Pin(uint32_t kind);
bool Pinned(uint32_t kind);
// Whether a draw of kind is kept as the game drew it (KeepAsDrawn), and whether only by the mod's making (Adopt).
bool KeptAsDrawn(uint32_t kind, bool* madeOnly = nullptr);
// A draw's state made by the mod from the game's own pieces (m67kit: Layer 2), referenced here. Its per-draw block is the mod's palette buffer (palette
// slots), its views each pass's own (view slots); every other constant buffer as given.
struct MadeDraw {
    UINT count = 0, start = 0;
    INT base = 0;
    bool colour = true;  // drawn in the colour pass (the G-buffer), else the depth pass
    ID3D11InputLayout* layout = nullptr;
    D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    ID3D11Buffer* ib = nullptr;
    DXGI_FORMAT ibFormat = DXGI_FORMAT_R16_UINT;
    ID3D11Buffer* vb = nullptr;
    UINT stride = 0;
    ID3D11VertexShader* vs = nullptr;
    ID3D11PixelShader* ps = nullptr;
    static constexpr int kSlots = 14;
    ID3D11Buffer* vsCb[kSlots] = {};
    ID3D11Buffer* psCb[kSlots] = {};
    UINT vsCbSize[kSlots] = {}, psCbSize[kSlots] = {};
    unsigned vsView = 0, psView = 0, vsPalette = 0, psPalette = 0;  // bit i: slot i is a view's, the per-draw block's
    ID3D11ShaderResourceView* psSrv[8] = {};
    ID3D11SamplerState* psSampler[8] = {};
    ID3D11BlendState* blend = nullptr;
    ID3D11DepthStencilState* depth = nullptr;
    UINT stencilRef = 0;
    ID3D11RasterizerState* rs = nullptr;
    uint8_t tail[hostrules::kPaletteBytes - hostrules::kBones * 48] = {};  // the per-draw block past the bones (the record's)
};
// Adopted for kind (pinned with it) while the game's own state isn't kept for it (hostrules::AdoptTakes); false: kept already, or nothing to adopt.
bool Adopt(uint32_t kind, const MadeDraw* draws, int n, unsigned long long now);

// What happened since the last ask, for the once-a-second line.
struct Stats {
    uint32_t keptStates = 0;     // draws' states kept (anew or again)
    uint32_t refused = 0;        // draws whose state couldn't be kept (or more of the mod's draws for one than kMostSubs)
    const char* refusal = "";    // ... the last one's why
    uint32_t letGo = 0;          // kept draws let go of (not noted for hostrules::kNotedWithinMs while their kind's others were)
    uint32_t passes = 0;         // passes hosted in
    uint32_t draws = 0;          // draws made there
    uint32_t noView = 0;         // kept draws not drawn: no view constants of their size in the pass (its vertex shader's)
    uint32_t noPass = 0;         // hosts with none of the kind's draws of that pass
    uint32_t noPalette = 0;      // the mod's palette couldn't be written
    uint32_t depthHeld = 0;      // depth passes its draws were left out of: its colour draws not all drawn in that eye just before
    uint32_t viewStandIns = 0;   // pixel shader view slots bound from the vertex shader's view or as kept (hostrules::PickView)
    double worstMs = 0.0;        // the longest host
};
Stats TakeStats();

}  // namespace gunhost
