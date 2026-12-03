// The window's one picture with no VR session (src/streamview.cpp DrawIdle, as src/xr_runtime.cpp DrawNoHeadset draws it) without the game: a
// back buffer of two eyes side by side (the left eye red, the right blue) on Windows' software graphics device (WARP: nothing of the graphics card
// the game uses), drawn over as the mod draws it, read back.
//   s1  no session: the window holds the left eye alone, none of the right eye's blue anywhere
//   s2  ... whatever the stream view's switch: off (Home, stream_view=0) the window still never shows both eyes with no session
//   s3  with a session, as before: the stream view off leaves both eyes as drawn, on draws the left eye alone
//   s4  a back buffer that isn't two eyes side by side (2:1) is left as it is
//   s5  the mod's wiring, read from src\xr_runtime.cpp (from the project's folder or a worktree; SKIP elsewhere): DrawNoHeadset in both of
//       OnPresent's no-session ways, the window fitted to the one eye's shape then, RenderFrame's own stream view as it was
//   s6  the launch report's one line (launchreport::NoHeadsetYet), each way in a process of its own: SteamVR's hint, VDXR's, VR that can't start,
//       the session stopped after VR was up; said once
// Usage: streamviewtest. The exit code is the number of failed checks.
#include <windows.h>
#include <d3d11.h>

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "../src/config.h"
#include "../src/depth3d.h"
#include "../src/launchreport.h"
#include "../src/streamview.h"

// What the stream view and the launch report call, standing in for the mod's own.
namespace logx {
void Write(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    std::printf("LOG: ");
    std::vprintf(fmt, args);
    va_end(args);
    std::printf("\n");
    std::fflush(stdout);
}
}  // namespace logx
namespace config {
const Settings& Get() {
    static Settings s;
    return s;
}
Settings& Mutable() { return const_cast<Settings&>(Get()); }
}  // namespace config
namespace depth3d {
bool SaveFinalIfAsked(ID3D11Device*, ID3D11Texture2D*, const wchar_t*) { return false; }
}  // namespace depth3d

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[4096];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    std::fflush(stdout);
    ++g_counted;
    g_failed += !pass;
}

struct Counts {
    int red = 0, blue = 0, other = 0, total = 0;
};

// The back buffer: its left half red, its right half blue (the eyes as the game draws them side by side).
void Fill(ID3D11DeviceContext* c, ID3D11Texture2D* back, UINT w, UINT h) {
    std::vector<uint32_t> pixels(static_cast<size_t>(w) * h);
    for (UINT y = 0; y < h; ++y)
        for (UINT x = 0; x < w; ++x)
            pixels[static_cast<size_t>(y) * w + x] = x < w / 2 ? 0xFF0000FFu : 0xFFFF0000u;  // (R8G8B8A8: red is the low byte)
    c->UpdateSubresource(back, 0, nullptr, pixels.data(), w * 4, 0);
}

Counts Read(ID3D11Device* d, ID3D11DeviceContext* c, ID3D11Texture2D* back, UINT w, UINT h) {
    Counts n;
    D3D11_TEXTURE2D_DESC sd{};
    back->GetDesc(&sd);
    sd.BindFlags = 0;
    sd.Usage = D3D11_USAGE_STAGING;
    sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ID3D11Texture2D* staging = nullptr;
    if (FAILED(d->CreateTexture2D(&sd, nullptr, &staging)))
        return n;
    c->CopyResource(staging, back);
    D3D11_MAPPED_SUBRESOURCE m{};
    if (SUCCEEDED(c->Map(staging, 0, D3D11_MAP_READ, 0, &m))) {
        for (UINT y = 0; y < h; ++y) {
            const uint32_t* row = reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(m.pData) + y * m.RowPitch);
            for (UINT x = 0; x < w; ++x) {
                const uint32_t v = row[x];
                const int r = v & 0xFF, b = (v >> 16) & 0xFF;
                ++n.total;
                if (r > 200 && b < 60)
                    ++n.red;
                else if (b > 200 && r < 60)
                    ++n.blue;
                else
                    ++n.other;
            }
        }
        c->Unmap(staging, 0);
    }
    staging->Release();
    return n;
}

ID3D11Texture2D* Back(ID3D11Device* d, UINT w, UINT h) {
    D3D11_TEXTURE2D_DESC td{};
    td.Width = w;
    td.Height = h;
    td.MipLevels = td.ArraySize = 1;
    td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    ID3D11Texture2D* t = nullptr;
    d->CreateTexture2D(&td, nullptr, &t);
    return t;
}

// s6's child: the launch report's line one way, printed (its Log lines).
int Say(const wchar_t* how) {
    if (!wcscmp(how, L"vdxr"))
        launchreport::Vdxr(true);
    const bool stopped = !wcscmp(how, L"stopped") || !wcscmp(how, L"stopped2");
    if (stopped) {  // (VR was up, steps 1-7 reached, and its session stopped since, by an EXITING or LOSS_PENDING that marks it failed: SteamVR
                    // closed. Said at each loss: the caller, DrawNoHeadset, asks once for each stretch in a level without a session.)
        for (int s = launchreport::kModIn; s <= launchreport::kFocused; ++s)
            launchreport::Ok(static_cast<launchreport::Step>(s), "reached");
        launchreport::NoHeadsetYet(true);
        if (!wcscmp(how, L"stopped2"))
            launchreport::NoHeadsetYet(true);
        return 0;
    }
    launchreport::NoHeadsetYet(!wcscmp(how, L"failed"));
    launchreport::NoHeadsetYet(!wcscmp(how, L"failed"));  // (said once: the second says nothing)
    return 0;
}

std::string RunSay(const wchar_t* how) {
    wchar_t self[MAX_PATH];
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    std::wstring line = L"\"" + std::wstring(self) + L"\" --say " + how;
    SECURITY_ATTRIBUTES inherit{sizeof(inherit), nullptr, TRUE};
    HANDLE readEnd = nullptr, writeEnd = nullptr;
    if (!CreatePipe(&readEnd, &writeEnd, &inherit, 1 << 16))
        return {};
    SetHandleInformation(readEnd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = si.hStdError = writeEnd;
    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> buffer(line.begin(), line.end());
    buffer.push_back(0);
    const bool ok = CreateProcessW(self, buffer.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi) != 0;
    CloseHandle(writeEnd);
    std::string out;
    if (ok) {
        char chunk[4096];
        DWORD got = 0;
        while (ReadFile(readEnd, chunk, sizeof(chunk), &got, nullptr) && got)
            out.append(chunk, got);
        WaitForSingleObject(pi.hProcess, 10000);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    CloseHandle(readEnd);
    return out;
}

int Count(const std::string& text, const char* what) {
    int n = 0;
    for (size_t at = text.find(what); at != std::string::npos; at = text.find(what, at + 1))
        ++n;
    return n;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc >= 3 && !wcscmp(argv[1], L"--say"))
        return Say(argv[2]);
    ID3D11Device* d = nullptr;
    ID3D11DeviceContext* c = nullptr;
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0};
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, levels, 1, D3D11_SDK_VERSION, &d, nullptr, &c))) {
        std::printf("s0   FAIL Windows' software graphics device (WARP) | not made\n1 of 1 checks failed\n");
        return 1;
    }
    const UINT w = 512, h = 256;
    const float t = std::atan(1.0f);
    const XrFovf fov{-t, t, t, -t};  // each eye's picture 90 degrees across, as tall
    ID3D11Texture2D* back = Back(d, w, h);

    // s1: no session.
    Fill(c, back, w, h);
    streamview::DrawIdle(d, back, fov);
    const Counts idle = Read(d, c, back, w, h);
    Report("s1", "no session: the window holds the left eye alone, none of the right eye's blue", idle.total && !idle.blue && idle.red > idle.total * 9 / 10,
           "red %d, blue %d, other %d of %d pixels", idle.red, idle.blue, idle.other, idle.total);

    // s2: the stream view's switch off.
    streamview::SetOn(false);
    Fill(c, back, w, h);
    streamview::DrawIdle(d, back, fov);
    const Counts off = Read(d, c, back, w, h);
    Report("s2", "no session with the stream view off: still the left eye alone", off.total && !off.blue && off.red > off.total * 9 / 10,
           "red %d, blue %d, other %d of %d", off.red, off.blue, off.other, off.total);

    // s3: with a session, as before.
    Fill(c, back, w, h);
    streamview::Draw(d, back, nullptr, fov);
    const Counts sessionOff = Read(d, c, back, w, h);
    streamview::SetOn(true);
    Fill(c, back, w, h);
    streamview::Draw(d, back, nullptr, fov);
    const Counts sessionOn = Read(d, c, back, w, h);
    Report("s3", "with a session, as before: the stream view off leaves both eyes, on draws the left eye alone",
           sessionOff.red == sessionOff.total / 2 && sessionOff.blue == sessionOff.total / 2 && !sessionOn.blue && sessionOn.red > sessionOn.total * 9 / 10,
           "off: red %d, blue %d | on: red %d, blue %d, of %d", sessionOff.red, sessionOff.blue, sessionOn.red, sessionOn.blue, sessionOn.total);

    // s4: not two eyes side by side.
    ID3D11Texture2D* odd = Back(d, 300, h);
    Fill(c, odd, 300, h);
    streamview::DrawIdle(d, odd, fov);
    const Counts left = Read(d, c, odd, 300, h);
    Report("s4", "a back buffer that isn't two eyes side by side is left as it is", left.red == 150 * static_cast<int>(h) && left.blue == 150 * static_cast<int>(h),
           "red %d, blue %d of %d", left.red, left.blue, left.total);
    odd->Release();
    back->Release();
    c->Release();
    d->Release();

    // s5: the mod's wiring.
    std::ifstream f("src\\xr_runtime.cpp", std::ios::binary);
    if (!f) {
        std::printf("s5   SKIP the mod's wiring (src\\xr_runtime.cpp) | not here: run from the project's folder or a worktree\n");
    } else {
        const std::string s((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        if (s.find("void DrawNoHeadset(") == std::string::npos) {
            // (Sources older than this test: a folder whose src\ has no one-eye picture yet, as the project's own before this is merged in.)
            std::printf("s5   SKIP the mod's wiring (src\\xr_runtime.cpp) | the source here is older than this test (no DrawNoHeadset)\n");
        } else {
        const size_t present = s.find("void OnPresent(IDXGISwapChain* swap) {");
        const std::string body = present == std::string::npos ? std::string() : s.substr(present, s.find("void OnResize()", present) - present);
        const bool both = Count(body, "DrawNoHeadset(swap);") == 2;
        const bool shape = body.find("window::SetShape(streamDrawn || PerEyeNoSession() ? streamview::Aspect() : 0.0f);") != std::string::npos;
        const bool sessionWay = s.find("streamview::Draw(g_device, back, posed ? &g_eyePose[kLeftEye].orientation : nullptr, GameFov(true));") != std::string::npos;
        const bool rule = s.find("return config::Get().mode == config::Mode::Stereo && g_stereoTest == kTestViews && views::Active() && g_device && !(g_running && !g_failed);") !=
                          std::string::npos;
        const bool told = s.find("if (now - s_since >= 5000 && !s_asked)") != std::string::npos && s.find("launchreport::NoHeadsetYet(g_failed);") != std::string::npos;
        Report("s5", "the mod's wiring: DrawNoHeadset in both no-session ways, the window's shape then, the session's own stream view as it was, the line after 5 s",
               both && shape && sessionWay && rule && told, "both ways %d, shape %d, the session's %d, the rule %d, the line %d", both, shape, sessionWay, rule, told);
        }
    }

    // s6: the launch report's line.
    const std::string steam = RunSay(L"steamvr"), vdxr = RunSay(L"vdxr"), failed = RunSay(L"failed"), stopped = RunSay(L"stopped"), stopped2 = RunSay(L"stopped2");
    const char* head = "LAUNCH PROBLEM: you're in a level, but the headset isn't connected yet (no VR session running: still waiting for the VR runtime and the headset, step 3 of 8)";
    Report("s6", "the launch report's line, once: the headset not connected yet with SteamVR's hint or VDXR's; VR that can't start; the session stopped after VR was up (marked failed too), at each loss",
           Count(steam, head) == 1 && Count(steam, "LAUNCH PROBLEM") == 1 && steam.find("start SteamVR before the game") != std::string::npos &&
               steam.find("never the two side by side") != std::string::npos && Count(vdxr, head) == 1 &&
               vdxr.find("in the Virtual Desktop Streamer on this PC") != std::string::npos && Count(failed, "VR can't start in this game") == 1 &&
               Count(failed, "LAUNCH PROBLEM") == 1 && Count(stopped, "LAUNCH PROBLEM: you're in a level, but the VR session isn't running any more") == 1 &&
               Count(stopped, "LAUNCH PROBLEM") == 1 && Count(stopped, "can't start") == 0 &&
               Count(stopped2, "LAUNCH PROBLEM: you're in a level, but the VR session isn't running any more") == 2,
           "%s || %s || %s || %s || %s", steam.c_str(), vdxr.c_str(), failed.c_str(), stopped.c_str(), stopped2.c_str());

    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
