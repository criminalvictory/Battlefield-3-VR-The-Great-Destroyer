#include "shaders.h"

#include <windows.h>
#include <d3d11.h>
#include <MinHook.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

#include "eyefx.h"
#include "hudmarks.h"
#include "log.h"
#include "postpin.h"

namespace {

using CreatePixelShaderFn = HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*,
                                                        ID3D11PixelShader**);
CreatePixelShaderFn g_origCreate = nullptr;

std::mutex g_mutex;
std::unordered_map<ID3D11PixelShader*, uint64_t> g_checksums;
// The sky's pixel shaders (eyefx.h IsSkyShader: by their constants and inputs, read from their bytecode as the game makes them): for skyrays.cpp.
std::unordered_set<ID3D11PixelShader*> g_sky;
std::atomic<uint32_t> g_skyMade{0};

// The lens flare's ghost: an aperture-shaped ring with a small one inside, drawn at the view's middle
// opposite the sun (found 2026-10-31 by hiding the flare's quads in turn with the sun in view, at three
// angles to it). Its other quads stay: the dirty lens's soft blobs below (c201dc354194ebac: the user
// likes those) and three that showed nothing. weapon.txt "flareps" adds more.
constexpr uint64_t kLensFlare[] = {0xb2c7fb2369dbfa58ull};
constexpr int kMostExtra = 8;
std::atomic<uint64_t> g_extra[kMostExtra] = {};
std::atomic<bool> g_keepFlare{false};

// Compiled shaders begin "DXBC" and a 16-byte checksum of the rest: its first 8 bytes do. Anything
// else (never seen) gets an FNV-1a hash of all of it.
uint64_t Checksum(const void* code, SIZE_T size) {
    const auto* p = static_cast<const uint8_t*>(code);
    uint64_t c = 0;
    if (size >= 20 && std::memcmp(p, "DXBC", 4) == 0) {
        std::memcpy(&c, p + 4, sizeof(c));
        return c ? c : 1;
    }
    c = 1469598103934665603ull;
    for (SIZE_T i = 0; i < size; ++i)
        c = (c ^ p[i]) * 1099511628211ull;
    return c ? c : 1;
}

// build\psdump.txt present at start: each pixel shader's bytecode is written to build\ps\<checksum>.dxbc as
// the game creates it (once each), to read what a post-process pass does (fxc /dumpbin): the suppression
// blur's square patches (2026-10-31).
bool g_dumpCode = false;
wchar_t g_dumpDir[MAX_PATH] = {};

void SaveCode(uint64_t checksum, const void* code, SIZE_T size) {
    wchar_t path[MAX_PATH];
    swprintf_s(path, L"%s%016llx.dxbc", g_dumpDir, static_cast<unsigned long long>(checksum));
    if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES)
        return;
    FILE* f = nullptr;
    if (_wfopen_s(&f, path, L"wb") != 0 || !f)
        return;
    fwrite(code, 1, size, f);
    fclose(f);
}

HRESULT STDMETHODCALLTYPE HookedCreatePixelShader(ID3D11Device* device, const void* code, SIZE_T size,
                                                  ID3D11ClassLinkage* linkage, ID3D11PixelShader** out) {
    const HRESULT hr = g_origCreate(device, code, size, linkage, out);
    if (SUCCEEDED(hr) && out && *out && code && size) {
        const uint64_t c = Checksum(code, size);
        const bool sky = eyefx::IsSkyShader(code, size);
        {
            std::lock_guard lock(g_mutex);
            g_checksums[*out] = c;  // a pointer the driver hands out again gets its new shader's
            if (sky)
                g_sky.insert(*out);
            else
                g_sky.erase(*out);
        }
        if (sky && g_skyMade.fetch_add(1, std::memory_order_relaxed) == 0)
            Log("Shaders: the sky's pixel shaders known by their constants and inputs (the first %016llx)", static_cast<unsigned long long>(c));
        postpin::NoteShader(*out, c);  // the vignette's shaders (postpin.h)
        if (g_dumpCode)
            SaveCode(c, code, size);
    }
    return hr;
}

// The vertex shaders too: where an effect is placed is theirs to say (the muzzle flash, 2026-11-02).
using CreateVertexShaderFn = HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*,
                                                         ID3D11VertexShader**);
CreateVertexShaderFn g_origCreateVs = nullptr;
std::unordered_map<ID3D11VertexShader*, uint64_t> g_vsChecksums;

HRESULT STDMETHODCALLTYPE HookedCreateVertexShader(ID3D11Device* device, const void* code, SIZE_T size,
                                                   ID3D11ClassLinkage* linkage, ID3D11VertexShader** out) {
    const HRESULT hr = g_origCreateVs(device, code, size, linkage, out);
    if (SUCCEEDED(hr) && out && *out && code && size) {
        const uint64_t c = Checksum(code, size);
        {
            std::lock_guard lock(g_mutex);
            g_vsChecksums[*out] = c;
        }
        if (g_dumpCode)
            SaveCode(c, code, size);
    }
    return hr;
}

// The game's sheet of scope markings: every sight's lines, numbers and chevrons (512x512, one level, BC1). It's only bound when a sight's zoomed, so it's taken as the game makes it.
using CreateTexture2DFn = HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*, const D3D11_TEXTURE2D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture2D**);
CreateTexture2DFn g_origCreateTexture = nullptr;
constexpr uint64_t kSheetHash = 0x66a8ead231080280ull;  // its data, as seen 2026-11-05
ID3D11Texture2D* g_sheet = nullptr;  // the latest one made (a new level makes it again); ours to hold
bool g_sheetExact = false;

uint64_t HashBytes(const void* data, size_t size) {
    const auto* p = static_cast<const uint8_t*>(data);
    uint64_t c = 1469598103934665603ull;
    for (size_t i = 0; i < size; ++i)
        c = (c ^ p[i]) * 1099511628211ull;
    return c;
}

// The HUD's 16 x 16 BC3 sheets marked as they're made (hudmarks.h): the hit indicator's by its data, any other as another's. The hit indicator's said
// each time it's made, the first 32 a run (as its HUD movie is loaded: the game's start, maybe a level's load), with the texture's address for a 'tail'
// dump; said only once a run, a check at a later load found no line (the review of 2026-12-02). The others once each kind.
void MarkHudSheet(const D3D11_TEXTURE2D_DESC& desc, const D3D11_SUBRESOURCE_DATA* initial, ID3D11Texture2D* texture) {
    if (!hudmarks::Sheet16(desc.Width, desc.Height, static_cast<int>(desc.Format), desc.MipLevels, desc.ArraySize))
        return;
    const hudmarks::Mark mark = hudmarks::MarkOf(desc.Width, desc.Height, static_cast<int>(desc.Format), desc.MipLevels, desc.ArraySize,
                                                 initial ? initial->pSysMem : nullptr, initial ? initial->SysMemPitch : 0);
    if (mark != hudmarks::kNone)
        texture->SetPrivateData(hudmarks::kMarkGuid, 1, &mark);
    static std::atomic<bool> s_said[3] = {};
    static std::atomic<int> s_hitSaid{0};
    const bool say = mark == hudmarks::kHitIndicator ? s_hitSaid.fetch_add(1) < 32 : !s_said[mark].exchange(true);
    if (say)
        Log("Shaders: a 16x16 BC3 sheet made, %p: %s", static_cast<void*>(texture),
            mark == hudmarks::kHitIndicator ? "the game's hit indicator, by its data (left out of the HUD unless weapon.txt hitmarkers 1)"
            : mark == hudmarks::kOther      ? "another than the hit indicator, by its data (a vehicle's HUD or a menu's)"
                                            : "made with no data given: not marked (a quad on it is taken as the hit indicator by its size)");
}

HRESULT STDMETHODCALLTYPE HookedCreateTexture2D(ID3D11Device* device, const D3D11_TEXTURE2D_DESC* desc, const D3D11_SUBRESOURCE_DATA* initial, ID3D11Texture2D** out) {
    const HRESULT hr = g_origCreateTexture(device, desc, initial, out);
    if (SUCCEEDED(hr) && out && *out && desc)
        MarkHudSheet(*desc, initial, *out);
    if (SUCCEEDED(hr) && out && *out && desc && desc->Width == 512 && desc->Height == 512 && desc->MipLevels == 1 && desc->ArraySize == 1 &&
        (desc->Format == DXGI_FORMAT_BC1_UNORM || desc->Format == DXGI_FORMAT_BC1_TYPELESS || desc->Format == DXGI_FORMAT_BC1_UNORM_SRGB)) {
        const uint64_t hash = initial && initial->pSysMem && initial->SysMemPitch == 1024 ? HashBytes(initial->pSysMem, 1024 * 128) : 0;
        const bool exact = hash == kSheetHash;
        std::lock_guard lock(g_mutex);
        // Not the very same data (another build of the game): the only texture of its kind so far is the best there is.
        if (exact || !g_sheetExact) {
            Log("Shaders: the sheet of scope markings made, %p, %s", static_cast<void*>(*out), exact ? "its data as known" : "not the data known");
            if (g_sheet)
                g_sheet->Release();
            (*out)->AddRef();
            g_sheet = *out;
            g_sheetExact = exact;
        }
    }
    return hr;
}

}  // namespace

namespace shaders {

void InstallTextureHook(void* createTexture2D) {
    if (!createTexture2D || MH_CreateHook(createTexture2D, &HookedCreateTexture2D, reinterpret_cast<void**>(&g_origCreateTexture)) != MH_OK)
        Log("Shaders: CreateTexture2D could not be hooked");
}

ID3D11Texture2D* ScopeSheet() {
    std::lock_guard lock(g_mutex);
    if (g_sheet)
        g_sheet->AddRef();
    return g_sheet;
}

void InstallVertexHook(void* createVertexShader) {
    if (!createVertexShader ||
        MH_CreateHook(createVertexShader, &HookedCreateVertexShader, reinterpret_cast<void**>(&g_origCreateVs)) != MH_OK)
        Log("Shaders: CreateVertexShader could not be hooked");
}

uint64_t ChecksumOfVs(ID3D11VertexShader* vs) {
    if (!vs)
        return 0;
    std::lock_guard lock(g_mutex);
    const auto it = g_vsChecksums.find(vs);
    return it == g_vsChecksums.end() ? 0 : it->second;
}

bool InstallHook(void* createPixelShader) {
    {
        wchar_t path[MAX_PATH] = {};
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&InstallHook), &self);
        GetModuleFileNameW(self, path, MAX_PATH);
        if (wchar_t* slash = wcsrchr(path, L'\\')) {
            slash[1] = 0;
            wchar_t flag[MAX_PATH];
            swprintf_s(flag, L"%spsdump.txt", path);
            if (GetFileAttributesW(flag) != INVALID_FILE_ATTRIBUTES) {
                swprintf_s(g_dumpDir, L"%sps\\", path);
                CreateDirectoryW(g_dumpDir, nullptr);
                g_dumpCode = true;
                Log("Shaders: each pixel shader's bytecode is saved to build\\ps (psdump.txt)");
            }
        }
    }
    if (!createPixelShader ||
        MH_CreateHook(createPixelShader, &HookedCreatePixelShader, reinterpret_cast<void**>(&g_origCreate)) != MH_OK) {
        Log("Shaders: CreatePixelShader could not be hooked (the lens flare stays)");
        return false;
    }
    return true;
}

uint64_t ChecksumOf(ID3D11PixelShader* ps) {
    if (!ps)
        return 0;
    std::lock_guard lock(g_mutex);
    const auto it = g_checksums.find(ps);
    return it == g_checksums.end() ? 0 : it->second;
}

bool IsSky(ID3D11PixelShader* ps) {
    if (!ps)
        return false;
    std::lock_guard lock(g_mutex);
    return g_sky.count(ps) != 0;
}

bool IsLensFlare(ID3D11PixelShader* ps) {
    if (g_keepFlare.load(std::memory_order_relaxed))
        return false;
    const uint64_t c = ChecksumOf(ps);
    if (!c)
        return false;
    for (uint64_t f : kLensFlare)
        if (f && f == c)
            return true;
    for (const auto& e : g_extra)
        if (const uint64_t f = e.load(std::memory_order_relaxed); f && f == c)
            return true;
    return false;
}

void SetLensFlare(bool keep, const uint64_t* extra, int extraCount) {
    const bool was = g_keepFlare.exchange(keep);
    bool changed = was != keep;
    for (int i = 0; i < kMostExtra; ++i) {
        const uint64_t v = i < extraCount && extra ? extra[i] : 0;
        changed |= g_extra[i].exchange(v) != v;
    }
    if (changed)
        Log("Shaders: the sun's lens flare %s%s", keep ? "kept (lensflare 1)" : "taken off",
            extraCount > 0 ? " (with weapon.txt's flareps)" : "");
}

}  // namespace shaders
