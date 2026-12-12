#include "scopezoom.h"

#include <windows.h>
#include <d3dcompiler.h>
#include <share.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "clumarks.h"
#include "gunshaders.h"
#include "log.h"
#include "scopeglare.h"
#include "scopeview.h"
#include "shadercache.h"
#include "shaders.h"

namespace {

constexpr float kLeastPixels = 4.0f;  // a lens this small in the picture isn't worth a copy
constexpr UINT kMapSize = 1024;       // a sight's markings: its reach of slope across half of this

struct Constants {
    float vp[16];
    float inverseVp[16];
    float x[4], y[4], z[4];
    float eye[4];
    float middle[4];
    float view[4];
    float size[4];
    float marksAt[4];
    float sharpen[4];
    float second[12];
};

std::atomic<float> g_sharpen{0.35f};
std::atomic<float> g_ownGain{1.0f};  // weapon.txt "scopeviewgain": the picture of its own's light scaled

struct MapConstants {
    float scale[4];
    float color[4];
};

struct Resources {
    bool tried = false, ok = false;
    ID3D11PixelShader* ps = nullptr;
    ID3D11PixelShader* ownPs = nullptr;  // reading a picture of its own (scopeview.h)
    ID3D11Buffer* constants = nullptr;
    ID3D11SamplerState* sampler = nullptr;
    ID3D11SamplerState* marksSampler = nullptr;
    ID3D11BlendState* blend = nullptr;
    ID3D11Texture2D* copy = nullptr;
    ID3D11ShaderResourceView* copyView = nullptr;
    UINT width = 0, height = 0;
    DXGI_FORMAT format = DXGI_FORMAT_UNKNOWN;
} g;

template <class T>
void SafeRelease(T*& p) {
    if (p)
        p->Release();
    p = nullptr;
}

// The shader's code (gunshaders.h): with weapon.txt "firsthold 1" compiled ahead on a thread of its own (shadercache.h), so the first sight seen and
// each new sight's markings no longer compile on the drawing thread (the AKS-74u's Kobra after Uprising's stab: one frame of 368 ms, 2026-12-02);
// without the line compiled here, as before.
ID3DBlob* Compile(const shadercache::Shader& shader) {
    std::string error;
    ID3DBlob* code = shadercache::Get(shader, &error);
    if (!code)
        Log("Scope: shader %s failed: %s", shader.entry, error.c_str());
    return code;
}

bool CreateFixed(ID3D11Device* device) {
    if (g.tried)
        return g.ok;
    g.tried = true;
    ID3DBlob* ps = Compile(gunshaders::kZoom);
    bool ok = ps && SUCCEEDED(device->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &g.ps));
    SafeRelease(ps);
    ID3DBlob* ownPs = Compile(gunshaders::kZoomOwn);
    ok = ok && ownPs && SUCCEEDED(device->CreatePixelShader(ownPs->GetBufferPointer(), ownPs->GetBufferSize(), nullptr, &g.ownPs));
    SafeRelease(ownPs);
    D3D11_BUFFER_DESC cb{sizeof(Constants), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
    D3D11_SAMPLER_DESC sd{};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    D3D11_SAMPLER_DESC md = sd;
    md.Filter = D3D11_FILTER_ANISOTROPIC;
    md.MaxAnisotropy = 8;
    D3D11_BLEND_DESC bd{};
    bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    ok = ok && SUCCEEDED(device->CreateBuffer(&cb, nullptr, &g.constants)) && SUCCEEDED(device->CreateSamplerState(&sd, &g.sampler)) && SUCCEEDED(device->CreateSamplerState(&md, &g.marksSampler)) &&
         SUCCEEDED(device->CreateBlendState(&bd, &g.blend));
    g.ok = ok;
    Log("Scope: %s", ok ? "its zoom's shaders are ready" : "its zoom's shaders could not be made: the scopes stay as the game draws them");
    return ok;
}

bool PrepareCopy(ID3D11Device* device, const D3D11_TEXTURE2D_DESC& target, DXGI_FORMAT format) {
    if (g.copy && g.width == target.Width && g.height == target.Height && g.format == format)
        return true;
    SafeRelease(g.copyView);
    SafeRelease(g.copy);
    D3D11_TEXTURE2D_DESC d{};
    d.Width = target.Width;
    d.Height = target.Height;
    d.MipLevels = 1;
    d.ArraySize = 1;
    d.Format = format;
    d.SampleDesc.Count = 1;
    d.Usage = D3D11_USAGE_DEFAULT;
    d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (FAILED(device->CreateTexture2D(&d, nullptr, &g.copy)) || FAILED(device->CreateShaderResourceView(g.copy, nullptr, &g.copyView))) {
        SafeRelease(g.copyView);
        SafeRelease(g.copy);
        return false;
    }
    g.width = target.Width, g.height = target.Height, g.format = format;
    Log("Scope: reads a %ux%u copy of the picture, format %d, %u samples in the target", target.Width, target.Height, static_cast<int>(format), target.SampleDesc.Count);
    return true;
}

// A 4x4's inverse, rows; false if it hasn't one.
bool Invert4(const float* m, float* out) {
    float inv[16];
    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
    const float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (std::fabs(det) < 1e-12f)
        return false;
    for (int i = 0; i < 16; ++i)
        out[i] = inv[i] / det;
    return true;
}

// The pixel side's state, between Begin and End.
struct Kept {
    ID3D11PixelShader* ps = nullptr;
    ID3D11ShaderResourceView* srv[2] = {};
    ID3D11SamplerState* sampler[2] = {};
    ID3D11Buffer* cb = nullptr;
    ID3D11BlendState* blend = nullptr;
    FLOAT factor[4] = {};
    UINT mask = 0;
    // The glass's depth-stencil state and reference, while its lens is marked (MarkLens): End puts them back.
    ID3D11DepthStencilState* dss = nullptr;
    UINT stencilRef = 0;
    bool marked = false;
};
thread_local Kept t_kept;

// ---- The glares kept off a magnified lens (scopeglare.h) ----
std::atomic<int> g_glareMode{scopeglare::kBuiltIn};
// The context a lens's mark is open on (compared only): the Draw hooks' first test, without the lock.
std::atomic<ID3D11DeviceContext*> g_markCtx{nullptr};
std::mutex g_markMutex;
scopeglare::Mark g_mark;                // under g_markMutex
ID3D11Resource* g_markDepth = nullptr;  // the marked depth view's texture, held while the mark is open (under g_markMutex)

// Depth-stencil states made from the game's: each holds the game's state it was made from (a pointer handed out again can't stand for another).
struct Variant {
    ID3D11DepthStencilState* from = nullptr;
    UINT8 bit = 0;
    ID3D11DepthStencilState* made = nullptr;
};
constexpr int kVariants = 8;
Variant g_markStates[kVariants], g_keptOffStates[kVariants];  // under g_markMutex

// For the once-a-second line and the logs.
std::atomic<uint32_t> g_marked[2], g_keptOff[2], g_endedByDepth{0}, g_endedAtFrame{0}, g_ownGlares{0};
std::atomic<bool> g_markSaid[2], g_variantsFullSaid{false};
std::atomic<uint32_t> g_notMarkedSaid{0}, g_leftAsGameSaid{0};  // each reason once (bits)
ID3D11PixelShader* g_glareShadersSaid[8] = {};  // the glare quads' pixel shaders named in the log so far (compared only; under g_markMutex)

int EyeSlot(int eye) { return eye == 1 ? 1 : 0; }

// A reason the lens isn't marked, or a glare quad left as the game draws it: once each (reason's bit), into the log.
void SayOnce(std::atomic<uint32_t>& said, uint32_t bit, const char* what, const char* why) {
    if (!(said.fetch_or(bit, std::memory_order_relaxed) & bit))
        Log("Scope glare: %s: %s", what, why);
}

// The state made from the game's (null: D3D11's default) for this bit, from the list or made now; nullptr when it can't be (then nothing is changed).
ID3D11DepthStencilState* VariantFor(Variant (&list)[kVariants], ID3D11DeviceContext* c, ID3D11DepthStencilState* game, UINT8 bit,
                                    const D3D11_DEPTH_STENCIL_DESC& desc, uint32_t sayBit, std::atomic<uint32_t>& said, const char* what) {
    std::lock_guard lock(g_markMutex);
    for (const Variant& v : list)
        if (v.made && v.from == game && v.bit == bit)
            return v.made;
    Variant* room = nullptr;
    for (Variant& v : list)
        if (!v.made) {
            room = &v;
            break;
        }
    if (!room) {
        if (!g_variantsFullSaid.exchange(true, std::memory_order_relaxed))
            Log("Scope glare: %s: eight of the game's states already varied (no more are made)", what);
        return nullptr;
    }
    ID3D11Device* device = nullptr;
    c->GetDevice(&device);
    ID3D11DepthStencilState* made = nullptr;
    const HRESULT hr = device ? device->CreateDepthStencilState(&desc, &made) : E_FAIL;
    if (device)
        device->Release();
    if (FAILED(hr) || !made) {
        char why[64];
        std::snprintf(why, sizeof(why), "its state could not be made (%08X)", static_cast<unsigned>(hr));
        SayOnce(said, sayBit, what, why);
        return nullptr;
    }
    if (game)
        game->AddRef();
    room->from = game;
    room->bit = bit;
    room->made = made;
    return made;
}

// The game's depth-stencil state as bound, its description (none bound: D3D11's default).
D3D11_DEPTH_STENCIL_DESC DescOf(ID3D11DepthStencilState* state) {
    if (!state)
        return scopeglare::DefaultDesc();
    D3D11_DEPTH_STENCIL_DESC d{};
    state->GetDesc(&d);
    return d;
}

// The mark closed (the lock held): its depth texture let go.
void CloseMarkLocked() {
    g_mark.open = false;
    g_markCtx.store(nullptr, std::memory_order_relaxed);
    if (g_markDepth)
        g_markDepth->Release();
    g_markDepth = nullptr;
}

// The lens's glass marked in the stencil as it's drawn (scopeglare.h MarkVariant), between Begin and End: the glass's own state kept, the variant
// bound with its reference, the mark opened for the glare quads after it. Nothing changed when the mode is off, the sight is a reflex sight, the
// second renderer is drawing, or the glass's state can't be kept bit for bit (said once a reason).
void MarkLens(ID3D11DeviceContext* c, ID3D11DepthStencilView* dsv, const scopezoom::Lens& lens, Kept& kept) {
    kept.marked = false;
    if (!scopeglare::MarkWanted(g_glareMode.load(std::memory_order_relaxed), lens.power, scopeview::Drawing()) || !dsv)
        return;
    const char* const what = "the lens not marked";
    D3D11_DEPTH_STENCIL_VIEW_DESC vd{};
    dsv->GetDesc(&vd);
    if (!scopeglare::DepthCanMark(vd.Format, vd.Flags)) {
        char why[80];
        if (vd.Flags & D3D11_DSV_READ_ONLY_STENCIL)
            std::snprintf(why, sizeof(why), "its stencil is read-only");
        else
            std::snprintf(why, sizeof(why), "its depth view has no stencil (format %d)", static_cast<int>(vd.Format));
        SayOnce(g_notMarkedSaid, vd.Flags & D3D11_DSV_READ_ONLY_STENCIL ? 1u : 2u, what, why);
        return;
    }
    ID3D11DepthStencilState* game = nullptr;
    UINT ref = 0;
    c->OMGetDepthStencilState(&game, &ref);
    const D3D11_DEPTH_STENCIL_DESC g = DescOf(game);
    const UINT8 bit = scopeglare::EyeBit(lens.eyeIndex);
    D3D11_DEPTH_STENCIL_DESC m{};
    UINT mref = 0;
    const char* why = nullptr;
    if (!scopeglare::MarkVariant(g, ref, bit, m, mref, why)) {
        char line[160];
        std::snprintf(line, sizeof(line), "%s (ops %d/%d/%d, func %d, reference %u)", why, static_cast<int>(g.FrontFace.StencilFailOp),
                      static_cast<int>(g.FrontFace.StencilDepthFailOp), static_cast<int>(g.FrontFace.StencilPassOp), static_cast<int>(g.FrontFace.StencilFunc), ref);
        SayOnce(g_notMarkedSaid, 4u, what, line);
        if (game)
            game->Release();
        return;
    }
    ID3D11DepthStencilState* variant = VariantFor(g_markStates, c, game, bit, m, 8u, g_notMarkedSaid, what);
    if (!variant) {
        if (game)
            game->Release();
        return;
    }
    c->OMSetDepthStencilState(variant, mref);
    kept.dss = game;  // (held till End)
    kept.stencilRef = ref;
    kept.marked = true;
    ID3D11Resource* depth = nullptr;
    dsv->GetResource(&depth);
    {
        std::lock_guard lock(g_markMutex);
        CloseMarkLocked();
        g_markDepth = depth;  // (held while open)
        g_mark = scopeglare::Mark{c, depth, bit, lens.eyeIndex, true};
        g_markCtx.store(c, std::memory_order_relaxed);
    }
    const int slot = EyeSlot(lens.eyeIndex);
    g_marked[slot].fetch_add(1, std::memory_order_relaxed);
    if (!g_markSaid[slot].exchange(true, std::memory_order_relaxed)) {
        D3D11_TEXTURE2D_DESC td{};
        ID3D11Texture2D* texture = nullptr;
        if (depth && SUCCEEDED(depth->QueryInterface(IID_PPV_ARGS(&texture)))) {
            texture->GetDesc(&td);
            texture->Release();
        }
        Log("Scope glare: the lens marked in the stencil (bit %02X, eye %d) on depth view %ux%u format %d; the glass's state: stencil %s, read %02X write %02X, "
            "func %d, pass %d, fail %d, depth-fail %d, ref %u -> write %02X ref %u",
            bit, lens.eyeIndex, td.Width, td.Height, static_cast<int>(vd.Format), g.StencilEnable ? "on" : "off", g.StencilReadMask, g.StencilWriteMask,
            static_cast<int>(g.FrontFace.StencilFunc), static_cast<int>(g.FrontFace.StencilPassOp), static_cast<int>(g.FrontFace.StencilFailOp),
            static_cast<int>(g.FrontFace.StencilDepthFailOp), ref, m.StencilWriteMask, mref);
    }
}

// The once-a-second line, and the mode read from weapon.txt when it changes (OnFrame).
ULONGLONG g_glareLine = 0, g_glareRead = 0;
FILETIME g_glareWritten{};
bool g_glareFileSeen = false;

const char* ModeWords(int mode) {
    switch (mode) {
    case 0: return "the eyes' glares over a magnified lens as before; the scope's picture without glares";
    case 1: return "the eyes' glares kept off a magnified lens; the scope's picture without glares";
    default: return "the eyes' glares kept off a magnified lens; the scope's picture draws its own";
    }
}

// weapon.txt beside the DLL, every 300 ms when its time written changes: its first 1023 characters as skin.cpp's ReadWeaponSelection reads them
// (text mode, the same file). No file, or its line gone: the built-in (nothing sticks).
void ReadGlareWord(ULONGLONG now) {
    if (now - g_glareRead < 300)
        return;
    g_glareRead = now;
    wchar_t path[MAX_PATH] = {};
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&ReadGlareWord), &self);
    if (!GetModuleFileNameW(self, path, MAX_PATH))
        return;
    if (wchar_t* slash = wcsrchr(path, L'\\'))
        wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - path), L"weapon.txt");
    WIN32_FILE_ATTRIBUTE_DATA info{};
    int word = -1;
    if (GetFileAttributesExW(path, GetFileExInfoStandard, &info)) {
        if (g_glareFileSeen && CompareFileTime(&info.ftLastWriteTime, &g_glareWritten) == 0)
            return;
        FILE* f = _wfsopen(path, L"r", _SH_DENYNO);
        if (!f)
            return;  // (being written: tried again in 300 ms)
        char text[1024] = {};
        fread(text, 1, sizeof(text) - 1, f);
        fclose(f);
        g_glareFileSeen = true;
        g_glareWritten = info.ftLastWriteTime;
        word = scopeglare::WordIn(text);
    } else {
        g_glareFileSeen = false;  // (back with the same time written: read again)
    }
    static int s_lastWord = -2;
    if (word == s_lastWord)
        return;
    s_lastWord = word;
    const int mode = scopeglare::ModeOf(word);
    g_glareMode.store(mode, std::memory_order_relaxed);
    if (word < 0)
        Log("Scope glare: no scopeglare line: %d, the built-in (%s)", mode, ModeWords(mode));
    else
        Log("Scope glare: scopeglare %d (%s)", mode, ModeWords(mode));
}

// Once a frame (OnFrame, at the frame's end): a mark still open closed (no glare of the next frame is kept off by this one's lens), the word read
// when weapon.txt changes, and once a second what was done.
void GlareFrame() {
    {
        std::lock_guard lock(g_markMutex);
        if (g_mark.open) {
            CloseMarkLocked();
            g_endedAtFrame.fetch_add(1, std::memory_order_relaxed);
        }
    }
    const ULONGLONG now = GetTickCount64();
    ReadGlareWord(now);
    if (now - g_glareLine < 1000)
        return;
    g_glareLine = now;
    const uint32_t markedLeft = g_marked[0].exchange(0, std::memory_order_relaxed), markedRight = g_marked[1].exchange(0, std::memory_order_relaxed);
    const uint32_t keptLeft = g_keptOff[0].exchange(0, std::memory_order_relaxed), keptRight = g_keptOff[1].exchange(0, std::memory_order_relaxed);
    const uint32_t byDepth = g_endedByDepth.exchange(0, std::memory_order_relaxed), atFrame = g_endedAtFrame.exchange(0, std::memory_order_relaxed);
    const uint32_t own = g_ownGlares.exchange(0, std::memory_order_relaxed);
    if (markedLeft | markedRight | keptLeft | keptRight | byDepth | atFrame | own)
        Log("Scope glare: the last second: lens marked %u + %u times (left + right), the eyes' glare quads kept off it %u + %u, %u marks ended by the next "
            "depth view, %u at the frame's end; the scope's own glare quads %u",
            markedLeft, markedRight, keptLeft, keptRight, byDepth, atFrame, own);
}

// weapon.txt "glassdump": textures waiting for the frame's own thread to read them.
struct Pending {
    ID3D11Texture2D* texture = nullptr;
    char name[64] = {};
};
std::mutex g_pendingMutex;
std::vector<Pending> g_pending;

// Each sight's markings on a sheet of their own.
struct Map {
    const scopemarks::Marks* marks = nullptr;
    ID3D11ShaderResourceView* view = nullptr;  // null till it's drawn
    bool failed = false;
};
std::vector<Map> g_maps;  // under g_pendingMutex

ID3D11ShaderResourceView* MapFor(const scopemarks::Marks* marks) {
    std::lock_guard lock(g_pendingMutex);
    for (const Map& m : g_maps)
        if (m.marks == marks)
            return m.view;
    Map m;
    m.marks = marks;
    g_maps.push_back(m);
    return nullptr;
}

// One sight's markings drawn, on a context of its own, with the game's state as it was afterwards.
ID3D11ShaderResourceView* DrawMap(ID3D11Device* device, ID3D11DeviceContext* immediate, ID3D11Texture2D* sheet, const scopemarks::Marks& marks) {
    ID3DBlob* vsCode = Compile(gunshaders::kMarksVs);
    ID3DBlob* darkCode = Compile(gunshaders::kMarksDark);
    ID3DBlob* brightCode = Compile(gunshaders::kMarksBright);
    ID3D11VertexShader* vs = nullptr;
    ID3D11PixelShader* darkPs = nullptr;
    ID3D11PixelShader* brightPs = nullptr;
    ID3D11InputLayout* layout = nullptr;
    ID3D11Buffer* vertices = nullptr;
    ID3D11Buffer* constants = nullptr;
    ID3D11BlendState* blend = nullptr;
    ID3D11SamplerState* sampler = nullptr;
    ID3D11RasterizerState* raster = nullptr;
    ID3D11DepthStencilState* depth = nullptr;
    ID3D11Texture2D* map = nullptr;
    ID3D11RenderTargetView* rtv = nullptr;
    ID3D11ShaderResourceView* view = nullptr;
    ID3D11ShaderResourceView* sheetView = nullptr;
    ID3D11DeviceContext* deferred = nullptr;
    ID3D11CommandList* list = nullptr;
    bool ok = vsCode && darkCode && brightCode && SUCCEEDED(device->CreateVertexShader(vsCode->GetBufferPointer(), vsCode->GetBufferSize(), nullptr, &vs)) &&
              SUCCEEDED(device->CreatePixelShader(darkCode->GetBufferPointer(), darkCode->GetBufferSize(), nullptr, &darkPs)) &&
              SUCCEEDED(device->CreatePixelShader(brightCode->GetBufferPointer(), brightCode->GetBufferSize(), nullptr, &brightPs));
    if (ok) {
        const D3D11_INPUT_ELEMENT_DESC elements[] = {{"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0}};
        ok = SUCCEEDED(device->CreateInputLayout(elements, 2, vsCode->GetBufferPointer(), vsCode->GetBufferSize(), &layout));
    }
    std::vector<scopemarks::Vertex> all;
    if (marks.dark)
        all.insert(all.end(), marks.dark, marks.dark + marks.darkCount);
    if (marks.bright)
        all.insert(all.end(), marks.bright, marks.bright + marks.brightCount);
    if (ok && !all.empty()) {
        D3D11_BUFFER_DESC bd{static_cast<UINT>(all.size() * sizeof(all[0])), D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0};
        D3D11_SUBRESOURCE_DATA init{all.data(), 0, 0};
        ok = SUCCEEDED(device->CreateBuffer(&bd, &init, &vertices));
    }
    const float reach = marks.reach > 1e-5f ? marks.reach * 1.02f : 1.0f;
    const MapConstants mc{{1.0f / reach, 0.0f, 0.0f, 0.0f}, {marks.color[0], marks.color[1], marks.color[2], 1.0f}};
    if (ok) {
        D3D11_BUFFER_DESC bd{sizeof(MapConstants), D3D11_USAGE_IMMUTABLE, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        D3D11_SUBRESOURCE_DATA init{&mc, 0, 0};
        ok = SUCCEEDED(device->CreateBuffer(&bd, &init, &constants));
    }
    if (ok) {
        // Each over what's already there, as the game's own draws them.
        D3D11_BLEND_DESC bd{};
        D3D11_RENDER_TARGET_BLEND_DESC& rt = bd.RenderTarget[0];
        rt.BlendEnable = TRUE;
        rt.SrcBlend = rt.SrcBlendAlpha = D3D11_BLEND_ONE;
        rt.DestBlend = rt.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
        rt.BlendOp = rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
        rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        D3D11_SAMPLER_DESC sd{};
        sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sd.MaxLOD = D3D11_FLOAT32_MAX;
        D3D11_RASTERIZER_DESC rd{};
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = D3D11_CULL_NONE;
        D3D11_DEPTH_STENCIL_DESC dd{};
        D3D11_TEXTURE2D_DESC td{};
        td.Width = td.Height = kMapSize;
        td.MipLevels = 0;
        td.ArraySize = 1;
        td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_DEFAULT;
        td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        td.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        D3D11_TEXTURE2D_DESC sheetDesc{};
        sheet->GetDesc(&sheetDesc);
        D3D11_SHADER_RESOURCE_VIEW_DESC sheetViewDesc{};
        sheetViewDesc.Format = sheetDesc.Format == DXGI_FORMAT_BC1_TYPELESS ? DXGI_FORMAT_BC1_UNORM : sheetDesc.Format;
        sheetViewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        sheetViewDesc.Texture2D.MipLevels = 1;
        ok = SUCCEEDED(device->CreateBlendState(&bd, &blend)) && SUCCEEDED(device->CreateSamplerState(&sd, &sampler)) && SUCCEEDED(device->CreateRasterizerState(&rd, &raster)) &&
             SUCCEEDED(device->CreateDepthStencilState(&dd, &depth)) && SUCCEEDED(device->CreateTexture2D(&td, nullptr, &map)) && SUCCEEDED(device->CreateRenderTargetView(map, nullptr, &rtv)) &&
             SUCCEEDED(device->CreateShaderResourceView(map, nullptr, &view)) && SUCCEEDED(device->CreateShaderResourceView(sheet, &sheetViewDesc, &sheetView)) &&
             SUCCEEDED(device->CreateDeferredContext(0, &deferred));
    }
    if (ok) {
        const FLOAT clear[4] = {};
        deferred->ClearRenderTargetView(rtv, clear);
        deferred->OMSetRenderTargets(1, &rtv, nullptr);
        const D3D11_VIEWPORT viewport{0.0f, 0.0f, static_cast<float>(kMapSize), static_cast<float>(kMapSize), 0.0f, 1.0f};
        deferred->RSSetViewports(1, &viewport);
        deferred->RSSetState(raster);
        deferred->OMSetDepthStencilState(depth, 0);
        const FLOAT none[4] = {};
        deferred->OMSetBlendState(blend, none, 0xFFFFFFFF);
        deferred->IASetInputLayout(layout);
        deferred->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        const UINT stride = sizeof(scopemarks::Vertex), offset = 0;
        deferred->IASetVertexBuffers(0, 1, &vertices, &stride, &offset);
        deferred->VSSetShader(vs, nullptr, 0);
        deferred->VSSetConstantBuffers(0, 1, &constants);
        deferred->PSSetConstantBuffers(0, 1, &constants);
        deferred->PSSetShaderResources(0, 1, &sheetView);
        deferred->PSSetSamplers(0, 1, &sampler);
        if (marks.darkCount > 0) {
            deferred->PSSetShader(darkPs, nullptr, 0);
            deferred->Draw(marks.darkCount, 0);
        }
        if (marks.brightCount > 0) {
            deferred->PSSetShader(brightPs, nullptr, 0);
            deferred->Draw(marks.brightCount, marks.darkCount);
        }
        ID3D11RenderTargetView* noTarget = nullptr;
        deferred->OMSetRenderTargets(1, &noTarget, nullptr);
        deferred->GenerateMips(view);
        ok = SUCCEEDED(deferred->FinishCommandList(FALSE, &list));
    }
    if (ok)
        immediate->ExecuteCommandList(list, TRUE);  // TRUE: the game's state as it was
    SafeRelease(list);
    SafeRelease(deferred);
    SafeRelease(sheetView);
    SafeRelease(rtv);
    SafeRelease(map);
    SafeRelease(depth);
    SafeRelease(raster);
    SafeRelease(sampler);
    SafeRelease(blend);
    SafeRelease(constants);
    SafeRelease(vertices);
    SafeRelease(layout);
    SafeRelease(brightPs);
    SafeRelease(darkPs);
    SafeRelease(vs);
    SafeRelease(brightCode);
    SafeRelease(darkCode);
    SafeRelease(vsCode);
    if (!ok)
        SafeRelease(view);
    return view;
}

}

namespace scopezoom {

void SetSharpen(float amount) {
    g_sharpen = amount;
}

void SetOwnGain(float gain) {
    g_ownGain = gain;
}

bool InScene(ID3D11DeviceContext* c) {
    ID3D11RenderTargetView* rtv = nullptr;
    c->OMGetRenderTargets(1, &rtv, nullptr);
    if (!rtv)
        return false;
    D3D11_RENDER_TARGET_VIEW_DESC desc{};
    rtv->GetDesc(&desc);
    rtv->Release();
    return desc.Format == DXGI_FORMAT_R16G16B16A16_FLOAT;
}

bool Begin(ID3D11DeviceContext* c, const Lens& lens, bool* marked) {
    if (marked)
        *marked = false;
    ID3D11Device* device = nullptr;
    c->GetDevice(&device);
    if (!device)
        return false;
    ID3D11RenderTargetView* rtv = nullptr;
    ID3D11DepthStencilView* dsv = nullptr;
    c->OMGetRenderTargets(1, &rtv, &dsv);
    ID3D11Resource* resource = nullptr;
    ID3D11Texture2D* target = nullptr;
    bool begun = false;
    if (rtv) {
        rtv->GetResource(&resource);
        if (resource)
            resource->QueryInterface(IID_PPV_ARGS(&target));
    }
    D3D11_VIEWPORT viewport{};
    UINT viewportCount = 1;
    c->RSGetViewports(&viewportCount, &viewport);
    if (target && viewportCount == 1 && CreateFixed(device)) {
        D3D11_TEXTURE2D_DESC desc{};
        target->GetDesc(&desc);
        D3D11_RENDER_TARGET_VIEW_DESC viewDesc{};
        rtv->GetDesc(&viewDesc);
        // Only what's needed, for the frame rate: the picture round where the scope's line goes, and the lens's own pixels. Nothing at all once it's too small to see into.
        float lensAt[3], edgeAt[3], distant[3], atLens[2], atEdge[2], atFar[2];
        for (int i = 0; i < 3; ++i) {
            lensAt[i] = lens.scope[i * 4] * lens.middle[0] + lens.scope[i * 4 + 1] * lens.middle[1] + lens.scope[i * 4 + 2] * lens.middle[2] + lens.scope[i * 4 + 3];
            edgeAt[i] = lensAt[i] + lens.radius * lens.scope[i * 4 + 1];
            distant[i] = lens.eye[i] + 1000.0f * lens.scope[i * 4 + 2];
        }
        auto toPixels = [&](const float* p, float* out) {
            const float* v = lens.vp;
            const float x = v[0] * p[0] + v[1] * p[1] + v[2] * p[2] + v[3], y = v[4] * p[0] + v[5] * p[1] + v[6] * p[2] + v[7], w = v[12] * p[0] + v[13] * p[1] + v[14] * p[2] + v[15];
            if (w < 0.01f)
                return false;
            out[0] = viewport.TopLeftX + (x / w * 0.5f + 0.5f) * viewport.Width;
            out[1] = viewport.TopLeftY + (0.5f - y / w * 0.5f) * viewport.Height;
            return true;
        };
        const bool lensSeen = toPixels(lensAt, atLens) && toPixels(edgeAt, atEdge);
        const float lensPixels = lensSeen ? std::hypot(atEdge[0] - atLens[0], atEdge[1] - atLens[1]) : 0.0f;
        const bool farSeen = toPixels(distant, atFar);
        // The sight being looked through is what the picture of its own is drawn along.
        if (lensPixels >= kLeastPixels && farSeen && lens.haveView) {
            const float focal = 0.5f * viewport.Height * std::sqrt(lens.vp[4] * lens.vp[4] + lens.vp[5] * lens.vp[5] + lens.vp[6] * lens.vp[6]);
            scopeview::NoteLens(lens.eyeIndex, lens.viewToArms, lens.scope, lensPixels, std::hypot(atFar[0] - atLens[0], atFar[1] - atLens[1]), lens.power, focal,
                                lens.magnified);
        }
        float secondRows[12];
        // (A lens magnified under 1.5 by its own word, the Javelin's CLU: its own picture as a magnified sight's. Every other lens as before.)
        ID3D11ShaderResourceView* const ownPicture = lens.haveView && (lens.power > 1.5f || lens.magnified) && scopeview::PictureFrom(lens.eyeIndex, lens.viewToArms, secondRows)
                                                         ? scopeview::Picture()
                                                         : nullptr;
        if (lensPixels >= kLeastPixels && (ownPicture || PrepareCopy(device, desc, viewDesc.Format))) {
            D3D11_BOX box{0, 0, 0, 0, 0, 1};
            if (farSeen && !ownPicture) {
                const float half = (std::hypot(atFar[0] - atLens[0], atFar[1] - atLens[1]) + lensPixels) * 1.3f / lens.power + 8.0f;
                box.left = static_cast<UINT>(std::fmax(atFar[0] - half, 0.0f));
                box.top = static_cast<UINT>(std::fmax(atFar[1] - half, 0.0f));
                box.right = static_cast<UINT>(std::fmin(std::fmax(atFar[0] + half, 0.0f), static_cast<float>(desc.Width)));
                box.bottom = static_cast<UINT>(std::fmin(std::fmax(atFar[1] + half, 0.0f), static_cast<float>(desc.Height)));
            }
            const bool anything = box.right > box.left && box.bottom > box.top;
            if (ownPicture)
                ;
            else if (desc.SampleDesc.Count > 1)
                c->ResolveSubresource(g.copy, 0, target, 0, viewDesc.Format);
            else if (anything)
                c->CopySubresourceRegion(g.copy, 0, box.left, box.top, 0, target, 0, &box);
            Constants k{};
            k.sharpen[0] = g_sharpen.load(std::memory_order_relaxed);
            k.size[2] = anything || ownPicture ? 0.0f : 1.0f;  // its line's nowhere in the picture: dark glass
            if (ownPicture)
                std::memcpy(k.second, secondRows, sizeof(k.second));
            k.size[3] = g_ownGain.load(std::memory_order_relaxed);
            ID3D11ShaderResourceView* marks = lens.marks ? MapFor(lens.marks) : nullptr;
            if (marked)
                *marked = marks != nullptr;
            if (marks) {
                k.marksAt[0] = 0.5f / (lens.marks->reach * 1.02f);
                k.marksAt[1] = 1.0f;
            }
            // HLSL's default packing reads a float4x4 by columns: its rows are given as columns here (transposed).
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    k.vp[i * 4 + j] = lens.vp[j * 4 + i];
            float inverse[16];
            if (Invert4(lens.vp, inverse)) {
                for (int i = 0; i < 4; ++i)
                    for (int j = 0; j < 4; ++j)
                        k.inverseVp[i * 4 + j] = inverse[j * 4 + i];
                // The eye exactly as this draw's view has it, its centre of projection, where everything it draws converges: the third column of its inverse. (The eye the hands know is a little off that,
                // and a few millimetres at the lens is a good part of what a pixel of it looks at: a reflex sight's view through it didn't line up with the world round it.)
                const float homogeneous = inverse[14];
                for (int i = 0; i < 3; ++i) {
                    k.x[i] = lens.scope[i * 4];
                    k.y[i] = lens.scope[i * 4 + 1];
                    k.z[i] = lens.scope[i * 4 + 2];
                    k.eye[i] = std::fabs(homogeneous) > 1e-9f ? inverse[i * 4 + 2] / homogeneous : lens.eye[i];
                    k.middle[i] = lens.scope[i * 4] * lens.middle[0] + lens.scope[i * 4 + 1] * lens.middle[1] + lens.scope[i * 4 + 2] * lens.middle[2] + lens.scope[i * 4 + 3];
                }
                k.eye[3] = lens.power;
                k.middle[3] = lens.radius;
                k.view[0] = viewport.TopLeftX, k.view[1] = viewport.TopLeftY, k.view[2] = viewport.Width, k.view[3] = viewport.Height;
                k.size[0] = static_cast<float>(ownPicture ? scopeview::PictureSize() : desc.Width), k.size[1] = static_cast<float>(ownPicture ? scopeview::PictureSize() : desc.Height);
                c->UpdateSubresource(g.constants, 0, nullptr, &k, 0, 0);
                // The game's state, kept till End: only what the pixel side needs. The disc's own vertex shader, input and depth test stay as they are.
                Kept& kept = t_kept;
                c->PSGetShader(&kept.ps, nullptr, nullptr);
                c->PSGetShaderResources(0, 2, kept.srv);
                c->PSGetSamplers(0, 2, kept.sampler);
                c->PSGetConstantBuffers(0, 1, &kept.cb);
                c->OMGetBlendState(&kept.blend, kept.factor, &kept.mask);

                c->PSSetShader(ownPicture ? g.ownPs : g.ps, nullptr, 0);
                ID3D11ShaderResourceView* views[2] = {ownPicture ? ownPicture : g.copyView, marks};
                c->PSSetShaderResources(0, 2, views);
                ID3D11SamplerState* samplers[2] = {g.sampler, g.marksSampler};
                c->PSSetSamplers(0, 2, samplers);
                c->PSSetConstantBuffers(0, 1, &g.constants);
                const FLOAT none[4] = {};
                c->OMSetBlendState(g.blend, none, 0xFFFFFFFF);
                // weapon.txt "scopeglare": the lens's own pixels marked in the stencil as it's drawn, for the eye's glare quads after it (scopeglare.h).
                MarkLens(c, dsv, lens, kept);
                begun = true;
            }
        }
    }
    SafeRelease(target);
    SafeRelease(resource);
    SafeRelease(rtv);
    SafeRelease(dsv);
    device->Release();
    return begun;
}

void End(ID3D11DeviceContext* c) {
    Kept& kept = t_kept;
    c->PSSetShader(kept.ps, nullptr, 0);
    c->PSSetShaderResources(0, 2, kept.srv);
    c->PSSetSamplers(0, 2, kept.sampler);
    c->PSSetConstantBuffers(0, 1, &kept.cb);
    c->OMSetBlendState(kept.blend, kept.factor, kept.mask);
    if (kept.marked)  // (the glass's own depth-stencil state and reference: MarkLens)
        c->OMSetDepthStencilState(kept.dss, kept.stencilRef);
    kept.marked = false;
    SafeRelease(kept.ps);
    SafeRelease(kept.srv[0]);
    SafeRelease(kept.srv[1]);
    SafeRelease(kept.sampler[0]);
    SafeRelease(kept.sampler[1]);
    SafeRelease(kept.cb);
    SafeRelease(kept.blend);
    SafeRelease(kept.dss);
}

int GlareMode() {
    return g_glareMode.load(std::memory_order_relaxed);
}

GlareGuard::GlareGuard(ID3D11DeviceContext* c, UINT count) {
    if (count != 6)
        return;
    const int mode = g_glareMode.load(std::memory_order_relaxed);
    if (mode < 1)
        return;
    if (scopeview::Drawing()) {
        // The scope's own picture: its glare quads only counted ("scopeglare 2": the engine's own, for its own camera).
        if (mode >= 2) {
            ID3D11DepthStencilState* state = nullptr;
            UINT ref = 0;
            c->OMGetDepthStencilState(&state, &ref);
            if (scopeglare::GlareLike(count, DescOf(state)))
                g_ownGlares.fetch_add(1, std::memory_order_relaxed);
            SafeRelease(state);
        }
        return;
    }
    if (g_markCtx.load(std::memory_order_relaxed) != c)
        return;
    ID3D11RenderTargetView* rtv = nullptr;
    ID3D11DepthStencilView* dsv = nullptr;
    c->OMGetRenderTargets(1, &rtv, &dsv);
    ID3D11Resource* depth = nullptr;
    if (dsv)
        dsv->GetResource(&depth);
    bool hdr = false;
    if (rtv) {
        D3D11_RENDER_TARGET_VIEW_DESC rd{};
        rtv->GetDesc(&rd);
        hdr = rd.Format == DXGI_FORMAT_R16G16B16A16_FLOAT;
    }
    ID3D11DepthStencilState* game = nullptr;
    UINT ref = 0;
    c->OMGetDepthStencilState(&game, &ref);
    const D3D11_DEPTH_STENCIL_DESC g = DescOf(game);
    const bool glareLike = scopeglare::GlareLike(count, g);
    UINT8 bit = 0;
    int eye = -1;
    scopeglare::Verdict verdict;
    {
        std::lock_guard lock(g_markMutex);
        verdict = scopeglare::OnDraw(g_mark, c, depth, glareLike, hdr, false);
        bit = g_mark.bit;
        eye = g_mark.eye;
        if (verdict == scopeglare::kClosed) {
            CloseMarkLocked();
            g_endedByDepth.fetch_add(1, std::memory_order_relaxed);
        }
    }
    SafeRelease(depth);
    SafeRelease(dsv);
    SafeRelease(rtv);
    if (verdict != scopeglare::kKeptOff) {
        // A 6-vertex draw on the marked context and depth that tests the stencil itself is a glare left as the game draws it (said once).
        if (verdict == scopeglare::kAsTheGame && hdr && g.StencilEnable && g.DepthEnable && g.DepthWriteMask == D3D11_DEPTH_WRITE_MASK_ZERO) {
            char why[64];
            std::snprintf(why, sizeof(why), "its state tests the stencil already (func %d)", static_cast<int>(g.FrontFace.StencilFunc));
            SayOnce(g_leftAsGameSaid, 1u, "a glare quad left as the game draws it", why);
        }
        SafeRelease(game);
        return;
    }
    ID3D11DepthStencilState* variant = VariantFor(g_keptOffStates, c, game, bit, scopeglare::KeptOff(g, bit), 2u, g_leftAsGameSaid, "a glare quad left as the game draws it");
    if (!variant) {
        SafeRelease(game);
        return;
    }
    c->OMSetDepthStencilState(variant, bit);
    ctx_ = c;
    game_ = game;  // (held till the destructor puts it back)
    ref_ = ref;
    set_ = true;
    g_keptOff[EyeSlot(eye)].fetch_add(1, std::memory_order_relaxed);
    // Which glare quads were kept off: each pixel shader named once (eight at most).
    ID3D11PixelShader* ps = nullptr;
    c->PSGetShader(&ps, nullptr, nullptr);
    if (ps) {
        bool name = false;
        {
            std::lock_guard lock(g_markMutex);
            for (ID3D11PixelShader*& said : g_glareShadersSaid) {
                if (said == ps)
                    break;
                if (!said) {
                    said = ps;
                    name = true;
                    break;
                }
            }
        }
        if (name)
            Log("Scope glare: a glare quad kept off the lens (eye %d): pixel shader %016llx", eye, static_cast<unsigned long long>(shaders::ChecksumOf(ps)));
        ps->Release();
    }
}

GlareGuard::~GlareGuard() {
    if (!set_)
        return;
    ctx_->OMSetDepthStencilState(game_, ref_);
    SafeRelease(game_);
}

void NoteMaterial(ID3D11DeviceContext* c, const char* name) {
    ID3D11VertexShader* vs = nullptr;
    ID3D11PixelShader* ps = nullptr;
    c->VSGetShader(&vs, nullptr, nullptr);
    c->PSGetShader(&ps, nullptr, nullptr);
    Log("Glass %s: vertex shader %016llx, pixel shader %016llx, context %s", name, static_cast<unsigned long long>(shaders::ChecksumOfVs(vs)), static_cast<unsigned long long>(shaders::ChecksumOf(ps)),
        c->GetType() == D3D11_DEVICE_CONTEXT_IMMEDIATE ? "immediate" : "deferred");
    SafeRelease(vs);
    SafeRelease(ps);
    ID3D11DepthStencilState* depth = nullptr;
    UINT ref = 0;
    c->OMGetDepthStencilState(&depth, &ref);
    D3D11_DEPTH_STENCIL_DESC dd{};
    if (depth)
        depth->GetDesc(&dd);
    Log("Glass %s: depth %s, test %d, writes %d; stencil %d, ref %u", name, depth ? "state" : "default", dd.DepthEnable ? static_cast<int>(dd.DepthFunc) : 0, static_cast<int>(dd.DepthWriteMask), dd.StencilEnable ? 1 : 0, ref);
    SafeRelease(depth);
    ID3D11RasterizerState* raster = nullptr;
    c->RSGetState(&raster);
    D3D11_RASTERIZER_DESC rd{};
    if (raster)
        raster->GetDesc(&rd);
    Log("Glass %s: cull %d, front counter-clockwise %d, scissor %d, depth clip %d", name, static_cast<int>(rd.CullMode), rd.FrontCounterClockwise ? 1 : 0, rd.ScissorEnable ? 1 : 0, rd.DepthClipEnable ? 1 : 0);
    SafeRelease(raster);
    ID3D11Buffer* vb = nullptr;
    UINT stride = 0, offset = 0;
    c->IAGetVertexBuffers(0, 1, &vb, &stride, &offset);
    Log("Glass %s: vertices from byte %u, stride %u", name, offset, stride);
    SafeRelease(vb);
    // What its pixel shader is given: read as it is now, in the immediate context only.
    if (c->GetType() == D3D11_DEVICE_CONTEXT_IMMEDIATE) {
        ID3D11Device* device = nullptr;
        c->GetDevice(&device);
        ID3D11Buffer* buffers[4] = {};
        c->PSGetConstantBuffers(0, 4, buffers);
        for (int slot = 0; slot < 4; ++slot) {
            if (!buffers[slot])
                continue;
            D3D11_BUFFER_DESC bd{};
            buffers[slot]->GetDesc(&bd);
            D3D11_BUFFER_DESC sd{};
            sd.ByteWidth = bd.ByteWidth;
            sd.Usage = D3D11_USAGE_STAGING;
            sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            ID3D11Buffer* staging = nullptr;
            if (device && SUCCEEDED(device->CreateBuffer(&sd, nullptr, &staging))) {
                c->CopyResource(staging, buffers[slot]);
                D3D11_MAPPED_SUBRESOURCE mapped{};
                if (SUCCEEDED(c->Map(staging, 0, D3D11_MAP_READ, 0, &mapped))) {
                    const auto* f = static_cast<const float*>(mapped.pData);
                    // The view's: its projection (projMatrix at +112, the shaders' reflection), what a model's size on the screen goes by.
                    if (slot == 2 && bd.ByteWidth >= 116 && f[28] > 0.01f)
                        Log("Glass %s: the view's projection %.3f: a FOV of %.2f", name, f[28], 2.0f * std::atan(1.0f / f[28]) * 57.29578f);
                    const UINT count = std::min<UINT>(bd.ByteWidth / 4, slot == 1 ? 16 : 0);
                    for (UINT i = 0; i < count; i += 8) {
                        char line[200];
                        int used = 0;
                        for (UINT k = i; k < i + 8 && k < count && used < 180; ++k)
                            used += std::snprintf(line + used, sizeof(line) - used, " %.4g", f[k]);
                        Log("Glass %s: its pixel shader's constants %d, c%u:%s", name, slot, i / 4, line);
                    }
                    c->Unmap(staging, 0);
                }
                staging->Release();
            }
            buffers[slot]->Release();
        }
        SafeRelease(device);
    }
    ID3D11ShaderResourceView* views[8] = {};
    c->PSGetShaderResources(0, 8, views);
    for (int i = 0; i < 8; ++i) {
        if (!views[i])
            continue;
        ID3D11Resource* resource = nullptr;
        views[i]->GetResource(&resource);
        D3D11_RESOURCE_DIMENSION dim = D3D11_RESOURCE_DIMENSION_UNKNOWN;
        if (resource)
            resource->GetType(&dim);
        if (dim == D3D11_RESOURCE_DIMENSION_TEXTURE2D) {
            auto* texture = static_cast<ID3D11Texture2D*>(resource);
            D3D11_TEXTURE2D_DESC td{};
            texture->GetDesc(&td);
            Log("Glass %s: texture %d: %ux%u, format %d, %u mips, array %u, %s", name, i, td.Width, td.Height, static_cast<int>(td.Format), td.MipLevels, td.ArraySize, td.Width * td.Height > 4096 * 2048 ? "too big to keep" : "saved");
            if (td.Width * td.Height <= 4096 * 2048 && td.SampleDesc.Count == 1) {
                std::lock_guard lock(g_pendingMutex);
                Pending p;
                texture->AddRef();
                p.texture = texture;
                std::snprintf(p.name, sizeof(p.name), "%s_t%d", name, i);
                g_pending.push_back(p);
            }
        } else {
            Log("Glass %s: texture %d: not 2D (%d)", name, i, static_cast<int>(dim));
        }
        SafeRelease(resource);
        views[i]->Release();
    }
}

// The Javelin CLU's plain marks (clumarks.h), made on the CPU: an immutable texture of every level, nothing drawn and no context's state touched.
ID3D11ShaderResourceView* CluMap(ID3D11Device* device) {
    const clumarks::Map map = clumarks::Make();
    D3D11_TEXTURE2D_DESC td{};
    td.Width = td.Height = clumarks::kSize;
    td.MipLevels = static_cast<UINT>(map.levels);
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_IMMUTABLE;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA init[16] = {};
    for (int l = 0; l < map.levels; ++l)
        init[l] = {map.texels.data() + map.offset[l], static_cast<UINT>(map.side[l]) * 4u, 0};
    ID3D11Texture2D* texture = nullptr;
    ID3D11ShaderResourceView* view = nullptr;
    if (map.levels > 0 && SUCCEEDED(device->CreateTexture2D(&td, init, &texture)))
        device->CreateShaderResourceView(texture, nullptr, &view);
    SafeRelease(texture);  // (the view keeps it)
    return view;
}

void OnFrame() {
    GlareFrame();  // (weapon.txt "scopeglare": scopeglare.h)
    // A sight's markings wanted for the first time: the Javelin CLU's whenever they're waiting, wherever they stand among the maps (a sight still
    // waiting for the game's sheet never holds them back: they need none), and the first other sight's waiting, as always (clumarks::WantedNow).
    clumarks::Wanted now;
    {
        std::lock_guard lock(g_pendingMutex);
        now = clumarks::WantedNow(g_maps);
    }
    // The Javelin CLU's marks, the mod's own (no sheet of the game's): on the device the lens's own shaders were made on (they were, before any lens
    // asked for marks).
    if (now.clu) {
        ID3D11Device* device = nullptr;
        if (g.ps)
            g.ps->GetDevice(&device);
        ID3D11ShaderResourceView* view = device ? CluMap(device) : nullptr;
        Log("Scope: the Javelin CLU's plain marks %s: a centre cross and the seek box's corners (5 degrees off its line), reaching %.4f",
            view ? "made" : "could not be made", clumarks::kMarks.reach);
        {
            std::lock_guard lock(g_pendingMutex);
            for (Map& m : g_maps)
                if (m.marks == &clumarks::kMarks) {
                    m.view = view;
                    m.failed = !view;
                }
        }
        SafeRelease(device);
    }
    if (const scopemarks::Marks* const wanted = now.sheet) {
        if (ID3D11Texture2D* sheet = shaders::ScopeSheet()) {
            ID3D11Device* device = nullptr;
            sheet->GetDevice(&device);
            ID3D11DeviceContext* immediate = nullptr;
            if (device)
                device->GetImmediateContext(&immediate);
            ID3D11ShaderResourceView* view = immediate ? DrawMap(device, immediate, sheet, *wanted) : nullptr;
            Log("Scope: a sight's markings %s: %d dark, %d bright, reaching %.4f", view ? "drawn" : "could not be drawn", wanted->darkCount, wanted->brightCount, wanted->reach);
            {
                std::lock_guard lock(g_pendingMutex);
                for (Map& m : g_maps)
                    if (m.marks == wanted) {
                        m.view = view;
                        m.failed = !view;
                    }
            }
            SafeRelease(immediate);
            SafeRelease(device);
            sheet->Release();
        } else {
            static bool s_said = false;
            if (!s_said)
                Log("Scope: the game's sheet of markings hasn't been made: no lines in the glass");
            s_said = true;
        }
    }
    std::vector<Pending> list;
    {
        std::lock_guard lock(g_pendingMutex);
        list.swap(g_pending);
    }
    for (Pending& p : list) {
        ID3D11Device* device = nullptr;
        p.texture->GetDevice(&device);
        ID3D11DeviceContext* immediate = nullptr;
        if (device)
            device->GetImmediateContext(&immediate);
        D3D11_TEXTURE2D_DESC d{};
        p.texture->GetDesc(&d);
        const UINT from = D3D11CalcSubresource(0, 0, d.MipLevels);
        d.MipLevels = 1;
        d.ArraySize = 1;
        d.Usage = D3D11_USAGE_STAGING;
        d.BindFlags = 0;
        d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        d.MiscFlags = 0;
        ID3D11Texture2D* staging = nullptr;
        if (immediate && SUCCEEDED(device->CreateTexture2D(&d, nullptr, &staging))) {
            immediate->CopySubresourceRegion(staging, 0, 0, 0, 0, p.texture, from, nullptr);
            D3D11_MAPPED_SUBRESOURCE mapped{};
            if (SUCCEEDED(immediate->Map(staging, 0, D3D11_MAP_READ, 0, &mapped))) {
                char path[MAX_PATH] = {};
                HMODULE self = nullptr;
                GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(&OnFrame), &self);
                GetModuleFileNameA(self, path, MAX_PATH);
                if (char* slash = std::strrchr(path, '\\'))
                    slash[1] = 0;
                strcat_s(path, "glass\\");
                CreateDirectoryA(path, nullptr);
                char file[MAX_PATH];
                std::snprintf(file, sizeof(file), "%s%s_%ux%u_f%d_p%u.bin", path, p.name, d.Width, d.Height, static_cast<int>(d.Format), mapped.RowPitch);
                FILE* f = nullptr;
                if (fopen_s(&f, file, "wb") == 0 && f) {
                    // Blocks of 4 rows in the compressed formats; the pitch says each row's bytes.
                    const bool blocks = d.Format >= DXGI_FORMAT_BC1_TYPELESS && d.Format <= DXGI_FORMAT_BC5_SNORM;
                    const UINT rows = blocks ? (d.Height + 3) / 4 : d.Height;
                    fwrite(mapped.pData, mapped.RowPitch, rows, f);
                    fclose(f);
                    Log("Glass: saved %s", file);
                }
                immediate->Unmap(staging, 0);
            }
            staging->Release();
        }
        SafeRelease(immediate);
        SafeRelease(device);
        p.texture->Release();
    }
}

}
