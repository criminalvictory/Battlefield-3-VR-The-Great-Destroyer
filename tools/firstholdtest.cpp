// A gun's first moments in the hands without a frozen frame (Uprising's run, 2026-12-02: one frame of 368 ms as the kit's AKS-74u came into the
// hands after the stab; that second the scope's zoom compiled its shaders on the drawing thread, the Kobra's markings three more, and the gun's
// shape was read from its file there too). weapon.txt "firsthold 1" turns the fix on (off without the line till a game session has proved it:
// docs/research/missions/uprising.md section 7.1). Measured here, without the game:
//   x0  no firsthold line (the defaults, before anything turns them on): as before 2026-12-02, each Get compiles on its caller's thread (nothing
//       kept, nothing counted, no warm-up running) and UseSoon reads the shape on the caller's thread (never pending)
//   s1  each of the mod's gun-moment shaders (src/gunshaders.h) compiled as the code did before, on the caller's thread: the time each took; the
//       AKS-74u's first hold (the zoom's two, the Kobra's markings' three) and its first shot (the flash's quads, the casings, the game's casings
//       hidden). The zoom's two are the stall: about 150 ms each on the owner's PC
//   (the rows below with the switch on, as "firsthold 1" sets it, x1 and x2 apart)
//   s2  the warm-up (shadercache::Warm, as skin.cpp starts it) done, every one of them taken from the cache: each at once (the fastest of three
//       takes under 5 ms: one take put off by a loaded PC is not the cache's time), counted ready, byte for byte the code compiled before
//   s3  asked for while the warm-up is at it (the test waits till the warm-up's thread is compiling the zoom, the first of its queue, before it
//       asks): waited for, never compiled twice, the same code. A try that can't show the wait (the warm-up's lowest-priority thread given no time
//       for 10 s, or the zoom finished before the ask) is taken again, three times at most, then SKIP: never a FAIL for the PC's load
//   s4  never warmed: compiled where it's asked for, as before (counted so), and ready the second time (the fastest of three takes)
//   s5  a shader that doesn't compile: none, with the compiler's words, the second time at once (the fastest of three); warmed, the same
//   s6  eight threads asking for all of them while the warm-up runs: every one the same code, each compiled once
//   s7  the zoom with and without its own picture's macro: two codes, never mixed up
//   s8  the drawing thread's work left for the AKS-74u's first hold and first shot (each shader object made from the cached code on a graphics
//       device of this PC's): the time (SKIP without a device)
//   g1  a gun's shape the size of the largest (the Stinger's, 15.5 MB) asked for by gunshape::UseSoon: back at once (under 5 ms) with none yet,
//       read on a thread of its own, there a moment later with its distances; asked again meanwhile, no second read. A try where only a time went
//       over (the test's own thread put off by a loaded PC) is taken again under a new name, three times at most
//   g2  a gun with no shape file: none, known as none once read (shapemake then makes it), never pending for ever
//   g3  the owner's AKS-74u shape (build\guns\aks74u.bin, from the project's folder): its read on the caller's thread as before (the time), and
//       UseSoon back at once (three tries as g1; SKIP where build\guns has no such file)
//   g4  (run with the switch off, after x0) the held Javelin's shape as hands.cpp asks for it, UseSoon with always: a file of its 9.8 MB read on a
//       thread of its own even without a firsthold line, back at once with none yet, there a moment later (three tries as g1)
//   x1  weapon.txt "firsthold 0" (shadercache::SetAhead, gunshape::SetSoon off): as before 2026-12-02, each Get compiles on its caller's thread
//       every time (the same code, nothing kept, nothing counted), UseSoon reads on the caller's thread (never pending); on again, as above
//   x2  the switch as the sources have it (src\skin.cpp, src\dllmain.cpp of the folder it is run from): off without a line, "firsthold" alone or
//       "firsthold 1" on, the warm-up started only the first time the line turns it on, never at the mod's start (SKIP for sources older than the
//       switch: main before this lane's merge)
// Usage: firstholdtest   (the exit code is the number of failed checks)

#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

#include "../src/gunshape.h"
#include "../src/gunshaders.h"
#include "../src/shadercache.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[2048];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

void Skip(const char* id, const char* what, const char* why) {
    std::printf("%-4s %-5s %s | %s\n", id, "SKIP", what, why);
}

double Ms() {
    static LARGE_INTEGER f{};
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return 1000.0 * static_cast<double>(t.QuadPart) / static_cast<double>(f.QuadPart);
}

const char* Label(const shadercache::Shader* s) {
    if (s == &gunshaders::kZoom)
        return "zoom PS";
    if (s == &gunshaders::kZoomOwn)
        return "zoom PS (own picture)";
    if (s == &gunshaders::kMarksVs)
        return "markings VS";
    if (s == &gunshaders::kMarksDark)
        return "markings dark PS";
    if (s == &gunshaders::kMarksBright)
        return "markings bright PS";
    if (s == &gunshaders::kCasings)
        return "casings CS";
    if (s == &gunshaders::kFlashQuads)
        return "flash quads CS";
    if (s == &gunshaders::kCasingsHidden)
        return "casings hidden CS";
    return "?";
}

// As the modules compiled before 2026-12-02: D3DCompile on the caller's thread.
std::vector<uint8_t> CompileDirect(const shadercache::Shader& s, double& ms) {
    const double from = Ms();
    ID3DBlob* code = nullptr;
    ID3DBlob* errors = nullptr;
    const HRESULT hr = D3DCompile(s.source, s.size, s.name, s.macros, nullptr, s.entry, s.profile, s.flags, 0, &code, &errors);
    ms = Ms() - from;
    std::vector<uint8_t> out;
    if (SUCCEEDED(hr) && code) {
        const uint8_t* p = static_cast<const uint8_t*>(code->GetBufferPointer());
        out.assign(p, p + code->GetBufferSize());
    }
    if (code)
        code->Release();
    if (errors)
        errors->Release();
    return out;
}

std::vector<uint8_t> Bytes(ID3DBlob* blob) {
    std::vector<uint8_t> out;
    if (blob) {
        const uint8_t* p = static_cast<const uint8_t*>(blob->GetBufferPointer());
        out.assign(p, p + blob->GetBufferSize());
    }
    return out;
}

// A source file of the folder the test is run from, its CRs taken out; empty when it isn't there.
std::string ReadText(const char* path) {
    std::string text;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return text;
    char buf[65536];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0)
        text.append(buf, n);
    fclose(f);
    std::string out;
    out.reserve(text.size());
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}

constexpr size_t kCount = sizeof(gunshaders::kAll) / sizeof(gunshaders::kAll[0]);
std::vector<uint8_t> g_direct[kCount];
double g_directMs[kCount];

bool WaitWarm(double limitMs) {
    const double from = Ms();
    while (shadercache::Count().warming) {
        if (Ms() - from > limitMs)
            return false;
        Sleep(2);
    }
    return true;
}

// ---- the shapes' files ----

std::wstring TempFolder() {
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    std::wstring dir = std::wstring(temp) + L"firstholdtest\\";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir;
}

// A version-2 shape (gunshape.cpp's file) of n cells, its distances a sphere's round the middle (negative inside).
bool WriteShape(const std::wstring& path, int nx, int ny, int nz) {
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"wb") || !f)
        return false;
    const char magic[4] = {'G', 'S', 'D', 'F'};
    const int32_t version = 2, n[3] = {nx, ny, nz};
    const float cell = 0.003f, origin[3] = {-nx * cell * 0.5f, -ny * cell * 0.5f, -nz * cell * 0.5f};
    bool ok = fwrite(magic, 1, 4, f) == 4 && fwrite(&version, 4, 1, f) == 1 && fwrite(n, 4, 3, f) == 3 && fwrite(origin, 4, 3, f) == 3 && fwrite(&cell, 4, 1, f) == 1;
    std::vector<int16_t> row(static_cast<size_t>(nx));
    const float radius = 0.05f;
    for (int z = 0; z < nz && ok; ++z)
        for (int y = 0; y < ny && ok; ++y) {
            for (int x = 0; x < nx; ++x) {
                const float px = origin[0] + x * cell, py = origin[1] + y * cell, pz = origin[2] + z * cell;
                const float d = std::sqrt(px * px + py * py + pz * pz) - radius;
                row[static_cast<size_t>(x)] = static_cast<int16_t>(std::clamp(d * 10000.0f, -32000.0f, 32000.0f));
            }
            ok = fwrite(row.data(), 2, row.size(), f) == row.size();
        }
    return fclose(f) == 0 && ok;
}

// x0: before anything turns the switch on.
void RowDefaults() {
    const bool aheadOff = !shadercache::Ahead();
    shadercache::ForgetForTests();
    const double t0 = Ms();
    ID3DBlob* a = shadercache::Get(gunshaders::kCasings);
    const double first = Ms() - t0;
    const double t1 = Ms();
    ID3DBlob* b = shadercache::Get(gunshaders::kCasings);
    const double second = Ms() - t1;
    const shadercache::Counts c = shadercache::Count();
    const bool compiledEach = a && b && Bytes(a) == Bytes(b) && c.ready == 0 && c.compiled == 0 && c.waited == 0 && c.warmed == 0 && !c.warming;
    if (a)
        a->Release();
    if (b)
        b->Release();
    const std::wstring dir = TempFolder();
    const bool written = WriteShape(dir + L"defaultsync.bin", 64, 64, 64);
    gunshape::SetFolder(dir.c_str());
    bool pending = true;
    const bool have = gunshape::UseSoon("defaultsync", pending);
    gunshape::SetFolder(nullptr);
    DeleteFileW((dir + L"defaultsync.bin").c_str());
    RemoveDirectoryW(dir.c_str());
    Report("x0", "no firsthold line: off, as before 2026-12-02 (each shader compiled on its caller's thread, nothing kept; the shape read there too)",
           aheadOff && compiledEach && written && have && !pending,
           "compiled ahead: %s; the casings' shader compiled each time (%.1f ms, again %.1f ms), %d ready, %d compiled-and-kept, %d warmed, warm-up running %s; "
           "the shape there at once, never pending: %s",
           aheadOff ? "no" : "YES", first, second, c.ready, c.compiled, c.warmed, c.warming ? "YES" : "no", have && !pending ? "yes" : "NO");
}

void RowCold() {
    std::string list;
    bool all = true;
    double hold = 0.0, shot = 0.0;
    for (size_t i = 0; i < kCount; ++i) {
        const shadercache::Shader* s = gunshaders::kAll[i];
        CompileDirect(*s, g_directMs[i]);  // (the first of a process pays the compiler's own start: timed again)
        g_direct[i] = CompileDirect(*s, g_directMs[i]);
        all &= !g_direct[i].empty();
        char one[96];
        std::snprintf(one, sizeof(one), "%s%s %.1f ms", list.empty() ? "" : ", ", Label(s), g_directMs[i]);
        list += one;
        if (s == &gunshaders::kZoom || s == &gunshaders::kZoomOwn || s == &gunshaders::kMarksVs || s == &gunshaders::kMarksDark || s == &gunshaders::kMarksBright)
            hold += g_directMs[i];
        else
            shot += g_directMs[i];
    }
    Report("s1", "each gun-moment shader compiled on the caller's thread, as before: the stall", all,
           "%s; the AKS-74u's first hold %.0f ms (the zoom's two and the Kobra's markings: the log's 331 ms between the gun in hand and the zoom ready, "
           "one frame of 368 ms), its first shot %.0f ms",
           list.c_str(), hold, shot);
}

void RowWarmThenGet() {
    shadercache::ForgetForTests();
    const double from = Ms();
    shadercache::Warm(gunshaders::kAll, kCount);
    const bool done = WaitWarm(60000.0);
    const double warmTook = Ms() - from;
    int slow = 0, differ = 0, missing = 0;
    double worst = 0.0;
    std::string list;
    for (size_t i = 0; i < kCount; ++i) {
        // (Taken three times, the fastest counted: a take put off by the PC's load is not the cache's time. The first one's code compared.)
        double took = 1e9;
        for (int k = 0; k < 3; ++k) {
            const double t0 = Ms();
            ID3DBlob* code = shadercache::Get(*gunshaders::kAll[i]);
            took = std::min(took, Ms() - t0);
            if (k == 0) {
                if (!code)
                    ++missing;
                else if (Bytes(code) != g_direct[i])
                    ++differ;
            }
            if (code)
                code->Release();
        }
        worst = std::max(worst, took);
        if (took > 5.0)
            ++slow;
        char one[80];
        std::snprintf(one, sizeof(one), "%s%s %.3f ms", list.empty() ? "" : ", ", Label(gunshaders::kAll[i]), took);
        list += one;
    }
    const shadercache::Counts c = shadercache::Count();
    Report("s2", "warmed ahead, every one taken at once from the cache, byte for byte as compiled before",
           done && slow == 0 && differ == 0 && missing == 0 && c.ready == 3 * static_cast<int>(kCount) && c.compiled == 0 && c.waited == 0 &&
               c.warmed == static_cast<int>(kCount),
           "the warm-up %.0f ms on its own thread (%.0f ms compiling); taken (the fastest of three): %s (worst %.3f ms); %d ready, %d compiled here, %d different, "
           "%d missing",
           warmTook, c.warmMs, list.c_str(), worst, c.ready, c.compiled, differ, missing);
}

void RowWhileWarming() {
    const char* what = "asked for while the warm-up is at it: waited for, never compiled twice, the same code";
    char numbers[300] = "";
    for (int attempt = 1; attempt <= 3; ++attempt) {
        WaitWarm(60000.0);  // (none left running: ForgetForTests needs none)
        shadercache::ForgetForTests();
        shadercache::Warm(gunshaders::kAll, kCount);
        // The warm-up's thread at the zoom, the first of its queue (150 ms of compiling and more): looked for every millisecond, 10 s at most.
        const double from = Ms();
        bool at = false;
        while (Ms() - from < 10000.0) {
            if (shadercache::BeingCompiled(gunshaders::kZoom)) {
                at = true;
                break;
            }
            if (shadercache::Count().warmed > 0)
                break;  // the zoom finished between two looks
            Sleep(1);
        }
        if (!at) {
            std::snprintf(numbers, sizeof(numbers), "try %d: the warm-up's thread not seen at the zoom (%.0f ms looked)", attempt, Ms() - from);
            continue;
        }
        const double t0 = Ms();
        ID3DBlob* zoom = shadercache::Get(gunshaders::kZoom);
        const double took = Ms() - t0;
        ID3DBlob* last = shadercache::Get(*gunshaders::kAll[kCount - 1]);
        const bool done = WaitWarm(60000.0);
        const shadercache::Counts c = shadercache::Count();
        const bool same = zoom && Bytes(zoom) == g_direct[0] && last && Bytes(last) == g_direct[kCount - 1];
        if (zoom)
            zoom->Release();
        if (last)
            last->Release();
        std::snprintf(numbers, sizeof(numbers), "the zoom back in %.1f ms (the rest of its compile; seen being compiled after %.0f ms); %d waited, %d ready, %d compiled "
                      "here, %d warmed (8 distinct); try %d",
                      took, t0 - from, c.waited, c.ready, c.compiled, c.warmed, attempt);
        if (c.waited == 0)
            continue;  // (the zoom finished before the ask: this try can't show the wait)
        Report("s3", what, done && same && c.warmed + c.compiled == static_cast<int>(kCount) && c.waited + c.ready + c.compiled == 2 && c.waited >= 1, "%s",
               numbers);
        return;
    }
    WaitWarm(60000.0);
    char why[400];
    std::snprintf(why, sizeof(why), "the wait not caught in three tries (a loaded PC: run firstholdtest alone again); the last: %s", numbers);
    Skip("s3", what, why);
}

void RowNeverWarmed() {
    shadercache::ForgetForTests();
    const double t0 = Ms();
    ID3DBlob* a = shadercache::Get(gunshaders::kCasings);
    const double first = Ms() - t0;
    // (The second take timed three times, the fastest counted.)
    double second = 1e9;
    ID3DBlob* b = nullptr;
    for (int k = 0; k < 3; ++k) {
        const double t1 = Ms();
        ID3DBlob* again = shadercache::Get(gunshaders::kCasings);
        second = std::min(second, Ms() - t1);
        if (k == 0)
            b = again;
        else if (again)
            again->Release();
    }
    const shadercache::Counts c = shadercache::Count();
    size_t at = 0;
    for (size_t i = 0; i < kCount; ++i)
        if (gunshaders::kAll[i] == &gunshaders::kCasings)
            at = i;
    Report("s4", "never warmed: compiled where asked, as before; ready the second time", a && b && Bytes(a) == g_direct[at] && Bytes(b) == g_direct[at] &&
           c.compiled == 1 && c.ready == 3 && second < 5.0, "first %.1f ms (compiled here: %d), again %.3f ms (the fastest of three; ready: %d)", first, c.compiled,
           second, c.ready);
    if (a)
        a->Release();
    if (b)
        b->Release();
}

constexpr char kBroken[] = "float4 PS() : SV_Target { return undefinedThing; }";
const shadercache::Shader kBrokenShader{"broken", kBroken, sizeof(kBroken) - 1, "PS", "ps_5_0", nullptr, 0};

void RowBroken() {
    shadercache::ForgetForTests();
    std::string error;
    ID3DBlob* a = shadercache::Get(kBrokenShader, &error);
    // (The second take timed three times, the fastest counted; the first one's words compared.)
    std::string again;
    double second = 1e9;
    ID3DBlob* b = nullptr;
    for (int k = 0; k < 3; ++k) {
        std::string words;
        const double t0 = Ms();
        ID3DBlob* x = shadercache::Get(kBrokenShader, &words);
        second = std::min(second, Ms() - t0);
        if (k == 0)
            again = words, b = x;
        else if (x)
            x->Release();
    }
    shadercache::ForgetForTests();
    const shadercache::Shader* list[] = {&kBrokenShader};
    shadercache::Warm(list, 1);
    WaitWarm(30000.0);
    std::string warmed;
    ID3DBlob* c = shadercache::Get(kBrokenShader, &warmed);
    Report("s5", "a shader that doesn't compile: none, with the compiler's words; at once the second time; warmed the same",
           !a && !b && !c && error.find("undefinedThing") != std::string::npos && again == error && warmed.find("undefinedThing") != std::string::npos && second < 5.0,
           "the words: \"%.80s\"; again %.3f ms (the fastest of three)", error.c_str(), second);
    if (b)
        b->Release();
    if (c)
        c->Release();
}

void RowThreads() {
    shadercache::ForgetForTests();
    shadercache::Warm(gunshaders::kAll, kCount);
    std::atomic<int> wrong{0}, none{0};
    std::vector<std::thread> threads;
    for (int t = 0; t < 8; ++t)
        threads.emplace_back([t, &wrong, &none] {
            for (size_t k = 0; k < kCount; ++k) {
                const size_t i = (k + static_cast<size_t>(t)) % kCount;
                ID3DBlob* code = shadercache::Get(*gunshaders::kAll[i]);
                if (!code)
                    ++none;
                else if (Bytes(code) != g_direct[i])
                    ++wrong;
                if (code)
                    code->Release();
            }
        });
    for (std::thread& t : threads)
        t.join();
    WaitWarm(60000.0);
    const shadercache::Counts c = shadercache::Count();
    Report("s6", "eight threads asking for all of them while the warm-up runs: the same code, each compiled once",
           wrong == 0 && none == 0 && c.warmed + c.compiled == static_cast<int>(kCount) && c.ready + c.waited + c.compiled == 8 * static_cast<int>(kCount),
           "%d wrong, %d none; %d warmed + %d compiled here (8 distinct); %d ready, %d waited", wrong.load(), none.load(), c.warmed, c.compiled, c.ready, c.waited);
}

void RowMacros() {
    shadercache::ForgetForTests();
    ID3DBlob* plain = shadercache::Get(gunshaders::kZoom);
    ID3DBlob* own = shadercache::Get(gunshaders::kZoomOwn);
    const bool ok = plain && own && Bytes(plain) == g_direct[0] && Bytes(own) == g_direct[1] && Bytes(plain) != Bytes(own);
    Report("s7", "the zoom with and without its own picture's macro: two codes, each its own", ok, "%zu and %zu bytes", plain ? plain->GetBufferSize() : 0,
           own ? own->GetBufferSize() : 0);
    if (plain)
        plain->Release();
    if (own)
        own->Release();
}

void RowDevice() {
    ID3D11Device* device = nullptr;
    D3D_FEATURE_LEVEL want = D3D_FEATURE_LEVEL_11_0, got{};
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, &want, 1, D3D11_SDK_VERSION, &device, &got, nullptr)) || !device) {
        Skip("s8", "the drawing thread's work left for a first hold and a first shot", "no graphics device of feature level 11 here");
        return;
    }
    shadercache::ForgetForTests();
    shadercache::Warm(gunshaders::kAll, kCount);
    WaitWarm(60000.0);
    double hold = 0.0, shot = 0.0;
    int failed = 0;
    std::string list;
    for (size_t i = 0; i < kCount; ++i) {
        const shadercache::Shader* s = gunshaders::kAll[i];
        const double t0 = Ms();
        ID3DBlob* code = shadercache::Get(*s);
        bool ok = code != nullptr;
        if (ok) {
            if (s->profile[0] == 'p') {
                ID3D11PixelShader* ps = nullptr;
                ok = SUCCEEDED(device->CreatePixelShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &ps));
                if (ps)
                    ps->Release();
            } else if (s->profile[0] == 'v') {
                ID3D11VertexShader* vs = nullptr;
                ok = SUCCEEDED(device->CreateVertexShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &vs));
                if (vs)
                    vs->Release();
            } else {
                ID3D11ComputeShader* cs = nullptr;
                ok = SUCCEEDED(device->CreateComputeShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &cs));
                if (cs)
                    cs->Release();
            }
            code->Release();
        }
        const double took = Ms() - t0;
        failed += !ok;
        const bool isHold = s == &gunshaders::kZoom || s == &gunshaders::kZoomOwn || s == &gunshaders::kMarksVs || s == &gunshaders::kMarksDark ||
                            s == &gunshaders::kMarksBright;
        (isHold ? hold : shot) += took;
        char one[80];
        std::snprintf(one, sizeof(one), "%s%s %.2f ms", list.empty() ? "" : ", ", Label(s), took);
        list += one;
    }
    double before = 0.0;
    for (size_t i = 0; i < kCount; ++i)
        before += g_directMs[i];
    device->Release();
    Report("s8", "the drawing thread's work left: each shader object made from the cached code (this PC's graphics card)",
           failed == 0 && hold + shot < 50.0 && hold + shot < 0.25 * before, "%s; the first hold %.1f ms, the first shot %.1f ms (compiling them there took %.0f ms)",
           list.c_str(), hold, shot, before);
}

// ---- the shapes ----

void RowShapes() {
    const std::wstring dir = TempFolder();
    // (Up to three tries, each under names of its own (a shape stays loaded for good once read): a try where everything worked but a time went
    // over, the test's own thread put off by a loaded PC, is taken again.)
    for (int attempt = 1; attempt <= 3; ++attempt) {
        char soonName[32], syncName[32];
        std::snprintf(soonName, sizeof(soonName), "bigsoon%d", attempt);
        std::snprintf(syncName, sizeof(syncName), "bigsync%d", attempt);
        const std::wstring soonFile = dir + std::wstring(soonName, soonName + std::strlen(soonName)) + L".bin";
        const std::wstring syncFile = dir + std::wstring(syncName, syncName + std::strlen(syncName)) + L".bin";
        // The Stinger's 15,454,836 bytes: 40 + 2 x cells; 64 x 128 x 943 cells.
        const bool written = WriteShape(soonFile, 64, 128, 943) && WriteShape(syncFile, 64, 128, 943);
        if (!written) {
            Report("g1", "a 15.5 MB shape by UseSoon: back at once, read on its own thread", false, "the test's shape files couldn't be written in %%TEMP%%");
            DeleteFileW(soonFile.c_str());
            DeleteFileW(syncFile.c_str());
            break;
        }
        gunshape::SetFolder(dir.c_str());
        const double t0 = Ms();
        bool pending = false;
        const bool first = gunshape::UseSoon(soonName, pending);
        const double back = Ms() - t0;
        const bool firstPending = pending;
        float d = 1.0f;
        const float middle[3] = {0.0f, 0.0f, 0.0f};
        const bool noneMeanwhile = !gunshape::Distance(middle, d);
        int calls = 1;
        double worstCall = back;
        bool have = false;
        const double waitFrom = Ms();
        while (Ms() - waitFrom < 5000.0) {
            const double c0 = Ms();
            have = gunshape::UseSoon(soonName, pending);
            worstCall = std::max(worstCall, Ms() - c0);
            ++calls;
            if (!pending)
                break;
            Sleep(1);
        }
        const double arrived = Ms() - t0;
        const bool distance = have && gunshape::Distance(middle, d) && d < -0.04f;
        const double s0 = Ms();
        const bool sync = gunshape::Use(syncName);
        const double syncMs = Ms() - s0;
        gunshape::SetFolder(nullptr);
        DeleteFileW(soonFile.c_str());
        DeleteFileW(syncFile.c_str());
        const bool works = !first && firstPending && noneMeanwhile && have && !pending && distance && sync;
        const bool quick = back < 5.0 && worstCall < 5.0;
        if (works && !quick && attempt < 3)
            continue;
        Report("g1", "a 15.5 MB shape by UseSoon: back at once with none yet, read on its own thread, there a moment later", works && quick,
               "back in %.3f ms (pending %s), there after %.1f ms and %d looks (the slowest look %.3f ms), its middle %.3f m inside; read on the caller's thread "
               "as before: %.1f ms; try %d",
               back, firstPending ? "yes" : "no", arrived, calls, worstCall, -d, syncMs, attempt);
        break;
    }
    // g2: no such file.
    gunshape::SetFolder(dir.c_str());
    const double m0 = Ms();
    bool missingPending = false;
    const bool missing = gunshape::UseSoon("nosuchgun", missingPending);
    const double missingBack = Ms() - m0;
    bool after = true, stillPending = true;
    while (Ms() - m0 < 3000.0) {
        after = gunshape::UseSoon("nosuchgun", stillPending);
        if (!stillPending)
            break;
        Sleep(1);
    }
    Report("g2", "a gun with no shape file: none, known as none once looked for (never pending for ever)", !missing && missingPending && !after && !stillPending,
           "first back in %.3f ms pending %s; then none and not pending after %.1f ms", missingBack, missingPending ? "yes" : "no", Ms() - m0);
    gunshape::SetFolder(nullptr);
    RemoveDirectoryW(dir.c_str());
}

// g4: the held Javelin's shape, as hands.cpp asks for it (UseSoon's always): read on a thread of its own with no firsthold line (the switch off, as
// after x0), back at once with none yet, there a moment later. (Its first hold comes in the middle of Operation Guillotine's tank fight: the review of
// 2026-12-09.) A try where only the time went over is taken again under a new name, three times at most, as g1.
void RowAlways() {
    const char* what = "the held Javelin's 9.8 MB shape asked for with always: on a thread of its own with no firsthold line, back at once with none yet";
    const std::wstring dir = TempFolder();
    for (int attempt = 1; attempt <= 3; ++attempt) {
        char name[32];
        std::snprintf(name, sizeof(name), "javelinsoon%d", attempt);
        const std::wstring file = dir + std::wstring(name, name + std::strlen(name)) + L".bin";
        // The Javelin's 9,756,132 bytes: 36 + 2 x its 122 x 136 x 294 cells.
        if (!WriteShape(file, 122, 136, 294)) {
            Report("g4", what, false, "the test's shape file couldn't be written in %%TEMP%%");
            DeleteFileW(file.c_str());
            break;
        }
        gunshape::SetFolder(dir.c_str());
        bool pending = false;
        const double t0 = Ms();
        const bool first = gunshape::UseSoon(name, pending, true);
        const double back = Ms() - t0;
        const bool firstPending = pending;
        bool have = false;
        while (Ms() - t0 < 5000.0 && pending) {
            Sleep(1);
            have = gunshape::UseSoon(name, pending, true);
        }
        const double there = Ms() - t0;
        float d = 1.0f;
        const float middle[3] = {0.0f, 0.0f, 0.0f};
        const bool distance = have && gunshape::Distance(middle, d) && d < -0.04f;
        gunshape::SetFolder(nullptr);
        DeleteFileW(file.c_str());
        const bool works = !first && firstPending && have && !pending && distance;
        if (works && back >= 5.0 && attempt < 3)
            continue;
        Report("g4", what, works && back < 5.0, "back in %.3f ms (pending %s), there after %.1f ms, its middle %.3f m inside; try %d", back,
               firstPending ? "yes" : "NO", there, -d, attempt);
        break;
    }
    RemoveDirectoryW(dir.c_str());
}

void RowSwitch() {
    shadercache::ForgetForTests();
    shadercache::SetAhead(false);
    const double t0 = Ms();
    ID3DBlob* a = shadercache::Get(gunshaders::kZoom);
    const double first = Ms() - t0;
    const double t1 = Ms();
    ID3DBlob* b = shadercache::Get(gunshaders::kZoom);
    const double second = Ms() - t1;
    const shadercache::Counts c = shadercache::Count();
    const bool sameCode = a && b && Bytes(a) == g_direct[0] && Bytes(b) == g_direct[0];
    if (a)
        a->Release();
    if (b)
        b->Release();
    const std::wstring dir = TempFolder();
    const bool written = WriteShape(dir + L"switchsync.bin", 64, 64, 64);
    gunshape::SetFolder(dir.c_str());
    gunshape::SetSoon(false);
    bool pending = true;
    const bool have = gunshape::UseSoon("switchsync", pending);
    gunshape::SetSoon(true);
    gunshape::SetFolder(nullptr);
    DeleteFileW((dir + L"switchsync.bin").c_str());
    RemoveDirectoryW(dir.c_str());
    shadercache::SetAhead(true);
    ID3DBlob* again = shadercache::Get(gunshaders::kZoom);
    const shadercache::Counts on = shadercache::Count();
    const bool backOn = again && Bytes(again) == g_direct[0] && on.compiled == 1;
    if (again)
        again->Release();
    Report("x1", "firsthold 0: compiled where asked every time and the shape read on the caller's thread, as before; on again as above",
           sameCode && first > 20.0 && second > 20.0 && c.compiled == 0 && c.ready == 0 && written && have && !pending && backOn,
           "off: the zoom %.1f ms, again %.1f ms (nothing kept), the same code %s; the shape there at once, never pending %s; on again: compiled once and "
           "kept %s",
           first, second, sameCode ? "yes" : "NO", have && !pending ? "yes" : "NO", backOn ? "yes" : "NO");
}

void RowOwnersShape() {
    const DWORD at = GetFileAttributesW(L"build\\guns\\aks74u.bin");
    if (at == INVALID_FILE_ATTRIBUTES) {
        Skip("g3", "the owner's AKS-74u shape: its read as before, and UseSoon at once", "no build\\guns\\aks74u.bin here (made on the owner's PC; run from the project folder)");
        return;
    }
    // Read once on the caller's thread as before (a name of its own: a shape stays loaded for good once read), then by UseSoon.
    wchar_t full[MAX_PATH];
    GetFullPathNameW(L"build\\guns\\", MAX_PATH, full, nullptr);
    gunshape::SetFolder(full);
    const double s0 = Ms();
    const bool sync = gunshape::Use("aks74u");
    const double syncMs = Ms() - s0;
    // The same file under another name, for UseSoon: a copy in %TEMP% (a new name each try, as g1).
    const std::wstring dir = TempFolder();
    for (int attempt = 1; attempt <= 3; ++attempt) {
        char name[32];
        std::snprintf(name, sizeof(name), "aks74usoon%d", attempt);
        const std::wstring file = dir + std::wstring(name, name + std::strlen(name)) + L".bin";
        CopyFileW(L"build\\guns\\aks74u.bin", file.c_str(), FALSE);
        gunshape::SetFolder(dir.c_str());
        bool pending = false;
        const double t0 = Ms();
        gunshape::UseSoon(name, pending);
        const double back = Ms() - t0;
        bool have = false;
        while (Ms() - t0 < 5000.0 && pending) {
            Sleep(1);
            have = gunshape::UseSoon(name, pending);
        }
        const double there = Ms() - t0;
        gunshape::SetFolder(nullptr);
        DeleteFileW(file.c_str());
        if (sync && have && back >= 5.0 && attempt < 3)
            continue;
        Report("g3", "the owner's AKS-74u shape: read on the caller's thread as before, and by UseSoon at once", sync && have && back < 5.0,
               "as before %.1f ms on the drawing thread (from the disk's cache: a first read from the disk is longer); UseSoon back in %.3f ms, there after %.1f ms; "
               "try %d",
               syncMs, back, there, attempt);
        break;
    }
    RemoveDirectoryW(dir.c_str());
}

// x2: the switch as the sources of the folder run from have it.
void RowSources() {
    const char* what = "the switch in the sources: off without a line, on by \"firsthold\" or \"firsthold 1\", the warm-up only under it, none at the mod's start";
    const std::string skin = ReadText("src\\skin.cpp"), dll = ReadText("src\\dllmain.cpp");
    if (skin.empty() || dll.empty()) {
        Skip("x2", what, "src\\skin.cpp or src\\dllmain.cpp not here (run from the project's folder or a lane's)");
        return;
    }
    if (skin.find("weaponwords::WordAt(line, \"firsthold\")") == std::string::npos) {
        Skip("x2", what, "these sources have no firsthold switch (main before this lane's merge)");
        return;
    }
    const bool off = skin.find("\n    int firstHold = 0;\n") != std::string::npos;
    const bool word = skin.find("weaponwords::WordAt(line, \"firsthold\")) {\n            firstHold = 1;\n            sscanf_s(fh + 9, \"%d\", &firstHold);\n") !=
                      std::string::npos;
    size_t warms = 0;
    for (size_t at = skin.find("shadercache::Warm("); at != std::string::npos; at = skin.find("shadercache::Warm(", at + 1))
        ++warms;
    const size_t guard = skin.find("        if (firstHold && !s_warmed) {\n            s_warmed = true;\n            shadercache::Warm(gunshaders::kAll, ");
    const size_t turned = skin.find("    if (shadercache::Ahead() != (firstHold != 0)) {\n        shadercache::SetAhead(firstHold != 0);\n        gunshape::SetSoon(firstHold != 0);\n");
    const bool underIt = guard != std::string::npos && turned != std::string::npos && guard > turned && guard - turned < 600;
    const bool dllNone = dll.find("shadercache::") == std::string::npos;
    Report("x2", what, off && word && warms == 1 && underIt && dllNone,
           "skin.cpp: off without a line %s, the word alone or 1 on %s, %zu warm-up call(s) (1 wanted), it under the switch's turning on %s; dllmain.cpp "
           "without the cache %s",
           off ? "yes" : "NO", word ? "yes" : "NO", warms, underIt ? "yes" : "NO", dllNone ? "yes" : "NO");
}

}  // namespace

int main() {
    RowDefaults();  // (first: nothing has turned the switch on yet)
    RowAlways();    // (the switch still off)
    // The rest as weapon.txt "firsthold 1" sets it (x1 turns it off and on again).
    shadercache::SetAhead(true);
    gunshape::SetSoon(true);
    RowCold();
    RowWarmThenGet();
    RowWhileWarming();
    RowNeverWarmed();
    RowBroken();
    RowThreads();
    RowMacros();
    RowDevice();
    RowShapes();
    RowOwnersShape();
    RowSwitch();
    RowSources();
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
