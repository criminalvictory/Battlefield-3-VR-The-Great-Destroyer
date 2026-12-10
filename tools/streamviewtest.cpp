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
//   s7  the smoothed way ("streamsteady 2", src/streamsmooth.h) with a session: 108 frames 14 ms apart (by the clock: Paint times itself) of a head
//       turning 90 degrees a second from still, nodding 25 degrees and rolling 40 either way, then 10 frames jumping 12 degrees each (the
//       90-degree picture leaves 3.9 degrees of room: held to the picture's edge until the speed they make opens the filter), then still (1.1 s):
//       every pixel of every frame the left eye's (no black corner, none of the right eye's blue); the once-a-second line said, the jumps held
//   s8  streamview::SetSteady's lines, in a process of its own: 2 with numbers and without (the numbers kept), 0, 1 and 7 (as 1), numbers not
//       finite left out; the wiring read from src (from the project's folder or a worktree; SKIP elsewhere): weapon.txt's number passed as it is
//       (skin.cpp), bf3vr.ini's read as a way (config.cpp), the smoothed way drawn by Smoothed and a recenter's frames afresh (streamview.cpp)
//   s9  the smoothed way through a cutscene's picture (the owner's 105.9-degree eye, the left eye a gradient so where each pixel was read from
//       shows): the head held pitched 10 and rolled 8 at yaw 30, then the scene's pictures handed over as xr_runtime.cpp hands them (level at the
//       yaw the hand faced, 26), then the head's again: every frame the eye's own view as a frame started afresh draws it (no pixel more than 1
//       level off it: the scene never shown off its middle, at its start or its end), none of the right eye's blue; then a 4-degree nod of the
//       head's own still smoothed, not cut (the window's middle more than 1 degree off the eye's)
// Usage: streamviewtest. The exit code is the number of failed checks.
#include <windows.h>
#include <d3d11.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

#include "../src/config.h"
#include "../src/depth3d.h"
#include "../src/launchreport.h"
#include "../src/streamview.h"

// The lines logged, kept for s7.
std::string g_logged;

// What the stream view and the launch report call, standing in for the mod's own.
namespace logx {
void Write(const char* fmt, ...) {
    static char line[16384];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    std::printf("LOG: %s\n", line);
    std::fflush(stdout);
    g_logged += line;
    g_logged += '\n';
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

// s9's back buffer: its left half a gradient, red across and green down (where on the eye's picture each pixel of the window was read), its right
// half blue.
void FillGradient(ID3D11DeviceContext* c, ID3D11Texture2D* back, UINT w, UINT h) {
    const UINT half = w / 2;
    std::vector<uint32_t> pixels(static_cast<size_t>(w) * h);
    for (UINT y = 0; y < h; ++y)
        for (UINT x = 0; x < w; ++x)
            pixels[static_cast<size_t>(y) * w + x] = x < half ? 0xFF000000u | ((y * 255 / (h - 1)) << 8) | (x * 255 / (half - 1)) : 0xFFFF0000u;
    c->UpdateSubresource(back, 0, nullptr, pixels.data(), w * 4, 0);
}

// The back buffer's pixels, row by row.
std::vector<uint32_t> Pixels(ID3D11Device* d, ID3D11DeviceContext* c, ID3D11Texture2D* back, UINT w, UINT h) {
    std::vector<uint32_t> out;
    D3D11_TEXTURE2D_DESC sd{};
    back->GetDesc(&sd);
    sd.BindFlags = 0;
    sd.Usage = D3D11_USAGE_STAGING;
    sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ID3D11Texture2D* staging = nullptr;
    if (FAILED(d->CreateTexture2D(&sd, nullptr, &staging)))
        return out;
    c->CopyResource(staging, back);
    D3D11_MAPPED_SUBRESOURCE m{};
    if (SUCCEEDED(c->Map(staging, 0, D3D11_MAP_READ, 0, &m))) {
        out.resize(static_cast<size_t>(w) * h);
        for (UINT y = 0; y < h; ++y)
            std::memcpy(&out[static_cast<size_t>(y) * w], static_cast<const unsigned char*>(m.pData) + y * m.RowPitch, w * 4);
        c->Unmap(staging, 0);
    }
    staging->Release();
    return out;
}

// Two frames' pixels against each other: how many differ by more than 1 level in any colour, by how many levels at the most, and how many are the
// right eye's blue in the second.
struct Apart {
    int pixels = 0, most = 0, blue = 0;
};
Apart Compare(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b) {
    Apart n;
    if (a.empty() || a.size() != b.size()) {
        n.pixels = n.most = -1;
        return n;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        int worst = 0;
        for (int shift = 0; shift < 24; shift += 8)
            worst = std::max(worst, std::abs(static_cast<int>((a[i] >> shift) & 0xFF) - static_cast<int>((b[i] >> shift) & 0xFF)));
        n.pixels += worst > 1;
        n.most = std::max(n.most, worst);
        n.blue += ((b[i] >> 16) & 0xFF) > 200 && (b[i] & 0xFF) < 60 && ((b[i] >> 8) & 0xFF) < 60;
    }
    return n;
}

// The degrees between where the window's middle pixel was read from on the eye's picture in two frames (s9's gradient: red across, green down; the
// picture tan_half across either way from its middle).
float MiddleApart(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b, UINT w, UINT h, float tanHalf) {
    if (a.empty() || a.size() != b.size())
        return 180.0f;
    auto ray = [&](uint32_t v, float r[3]) {
        const float across = (v & 0xFF) / 255.0f, down = ((v >> 8) & 0xFF) / 255.0f;
        r[0] = tanHalf * (2.0f * across - 1.0f), r[1] = tanHalf * (1.0f - 2.0f * down), r[2] = -1.0f;
    };
    const size_t middle = static_cast<size_t>(h / 2) * w + w / 2;
    float p[3], q[3];
    ray(a[middle], p), ray(b[middle], q);
    const float dot = p[0] * q[0] + p[1] * q[1] + p[2] * q[2];
    const float lengths = std::sqrt((p[0] * p[0] + p[1] * p[1] + p[2] * p[2]) * (q[0] * q[0] + q[1] * q[1] + q[2] * q[2]));
    return std::acos(std::clamp(dot / lengths, -1.0f, 1.0f)) * 180.0f / 3.14159265f;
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

// A head turned Y(yaw) X(pitch) Z(roll), degrees (the head replay's turn, src/headtest.h), in OpenXR's axes.
XrQuaternionf HeadTurn(double yaw, double pitch, double roll) {
    auto axis = [](int a, double degrees) {
        const double h = 0.5 * degrees * 3.14159265358979323846 / 180.0;
        XrQuaternionf q{0.0f, 0.0f, 0.0f, static_cast<float>(std::cos(h))};
        (a == 0 ? q.x : a == 1 ? q.y : q.z) = static_cast<float>(std::sin(h));
        return q;
    };
    auto mul = [](const XrQuaternionf& l, const XrQuaternionf& r) {
        return XrQuaternionf{l.w * r.x + l.x * r.w + l.y * r.z - l.z * r.y, l.w * r.y - l.x * r.z + l.y * r.w + l.z * r.x,
                             l.w * r.z + l.x * r.y - l.y * r.x + l.z * r.w, l.w * r.w - l.x * r.x - l.y * r.y - l.z * r.z};
    };
    return mul(mul(axis(1, yaw), axis(0, pitch)), axis(2, roll));
}

// s8's child: streamview::SetSteady's lines each way, printed (its Log lines), a line of = between them.
int Steady() {
    const float inf = std::numeric_limits<float>::infinity(), nan = std::numeric_limits<float>::quiet_NaN();
    streamview::SetSteady(2, 0.4f, 2.5f);
    std::printf("=====\n");
    streamview::SetSteady(2);
    std::printf("=====\n");
    streamview::SetSteady(0);
    std::printf("=====\n");
    streamview::SetSteady(1);
    std::printf("=====\n");
    streamview::SetSteady(7);
    std::printf("=====\n");
    streamview::SetSteady(2, nan, inf);
    std::fflush(stdout);
    return 0;
}

// s6's child: the launch report's line one way, printed (its Log lines).
int Say(const wchar_t* how) {
    if (!wcscmp(how, L"steady"))
        return Steady();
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

    // s7: the smoothed way with a session, frames 14 ms apart by the clock (Paint times itself), the head moving.
    {
        streamview::SetSteady(2);
        const size_t logFrom = g_logged.size();
        LARGE_INTEGER frequency, start, now;
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&start);
        now = start;
        int frames = 0, whole = 0;
        Counts worst;
        double yaw = 0.0, pitch = 0.0, roll = 0.0;
        LONGLONG jumped = 0;  // the clock at the last jump
        // (Then held still, 170 frames in all and at least 1.1 s after the last jump, so a once-a-second line after them counts them.)
        for (int k = 0; k < 170 || (now.QuadPart - jumped < frequency.QuadPart * 11 / 10 && k < 400); ++k) {
            const LONGLONG due = start.QuadPart + frequency.QuadPart * 14 * k / 1000;
            do {
                QueryPerformanceCounter(&now);
                if (now.QuadPart < due)
                    Sleep(0);
            } while (now.QuadPart < due);
            if (k < 108) {
                const double s = k * 0.014, pi = 3.14159265358979323846;
                yaw = 90.0 * s, pitch = 25.0 * std::sin(2.0 * pi * 0.8 * s), roll = 40.0 * std::sin(2.0 * pi * 0.6 * s);
            } else if (k < 118) {
                yaw += 12.0;  // (under the 20 degrees that start afresh: held to the edge)
                jumped = now.QuadPart;
            }
            const XrQuaternionf q = HeadTurn(yaw, pitch, roll);
            Fill(c, back, w, h);
            streamview::Draw(d, back, &q, fov);
            const Counts n = Read(d, c, back, w, h);
            if (!frames || n.red < worst.red)
                worst = n;
            ++frames;
            whole += n.total > 0 && n.red == n.total;
        }
        // The once-a-second lines ("held to the picture's edge in P of N frames"): the frames held in all of them (the turn, nods and rolls hold
        // none: the first line's), and the first line's.
        const std::string said = g_logged.substr(logFrom);
        const char* edge = "held to the picture's edge in ";
        int lines = 0, heldAll = 0, firstHeld = -1, firstOf = -1;
        for (size_t line = said.find("Stream view, smoothed: turning "); line != std::string::npos;
             line = said.find("Stream view, smoothed: turning ", line + 1)) {
            const size_t at = said.find(edge, line);
            int held = 0, of = 0;
            if (at != std::string::npos && sscanf_s(said.c_str() + at + std::strlen(edge), "%d of %d", &held, &of) == 2) {
                heldAll += held;
                if (!lines)
                    firstHeld = held, firstOf = of;
            }
            ++lines;
        }
        // (The jumps are held to the edge until the speed they make opens the filter enough to land inside the room by itself: 6 to 8 of the 10 at
        // 14 ms a frame; on a machine too slow for 14 ms, frames of up to 30 ms still hold the first 3 or so.)
        Report("s7", "the smoothed way with a session: every pixel of every frame the left eye's, through turns, nods, rolls and jumps held to the edge",
               whole == frames && lines >= 2 && heldAll >= 3 && firstOf > 0,
               "%d of %d frames wholly the left eye's (the worst: red %d, blue %d, other %d of %d); the once-a-second line said %d times, held to the "
               "edge in %d of %d frames in the first, %d frames in all (the jumps')",
               whole, frames, worst.red, worst.blue, worst.other, worst.total, lines, firstHeld, firstOf, heldAll);
    }

    // s9: the smoothed way through a cutscene's picture. The game draws a cutscene without the head's turn; from its third picture in a row
    // xr_runtime.cpp hands each over level at the yaw the hand faced (g_viewTurnYaw), where the headset keeps it still in the room, and from the
    // first picture after with the head's turn again: the turn the picture was drawn for jumps (here 13.2 degrees: the head's pitch 10, its roll 8,
    // its yaw 4 off the hand's) while the picture itself goes on.
    {
        streamview::SetSteady(2);
        const float half = 0.5f * 105.881f * 3.14159265f / 180.0f;  // the owner's eye's picture (the window 85 degrees across in it)
        const XrFovf own{-half, half, half, -half};
        const XrQuaternionf head = HeadTurn(30.0, 10.0, 8.0);
        const float hand = 26.0f * 3.14159265f / 180.0f;
        const XrQuaternionf scene{0.0f, std::sin(hand / 2), 0.0f, std::cos(hand / 2)};  // (xr_runtime.cpp's g_eyePose for an unturned picture)
        auto frame = [&](const XrQuaternionf& q) {
            FillGradient(c, back, w, h);
            streamview::Draw(d, back, &q, own);
            return Pixels(d, c, back, w, h);
        };
        // The eye's own view: a frame started afresh (a recenter's, streamview::Reset) draws the window on the eye's turn, whatever the turn.
        streamview::Reset();
        const std::vector<uint32_t> plain = frame(head);
        // The head held (the recenter's frames afresh used up), the scene, the head again, each 8 frames.
        const XrQuaternionf* order[3] = {&head, &scene, &head};
        int off = 0, mostLevels = 0, blue = 0, frames = 0;
        float switchOff[2] = {}, worstMiddle = 0.0f;
        for (int part = 0; part < 3; ++part)
            for (int k = 0; k < 8; ++k) {
                const std::vector<uint32_t> p = frame(*order[part]);
                const Apart a = Compare(plain, p);
                const float middle = MiddleApart(plain, p, w, h, std::tan(half));
                off += a.pixels != 0;
                mostLevels = std::max(mostLevels, a.most < 0 ? 255 : a.most);
                blue += a.blue;
                worstMiddle = std::max(worstMiddle, middle);
                if (part && !k)
                    switchOff[part - 1] = middle;
                ++frames;
            }
        // A 4-degree nod of the head's own after the scene: smoothed, not cut (a tracked head's turn is never level about the room's up alone).
        const XrQuaternionf nod = HeadTurn(30.0, 14.0, 8.0);
        const std::vector<uint32_t> nodded = frame(nod);
        const float nodMiddle = MiddleApart(plain, nodded, w, h, std::tan(half));
        Report("s9", "the smoothed way through a cutscene's picture: the scene shown as the eye's own view at its start and end, a nod of the head's "
                     "own still smoothed",
               !plain.empty() && off == 0 && blue == 0 && nodMiddle > 1.0f,
               "%d of %d frames off the eye's own view (pixels %d levels off it at the most), the window's middle off it by %.2f degrees as the scene "
               "began, %.2f as it ended, %.2f at the worst; blue %d; a 4-degree nod after: the middle %.2f degrees off the eye's (smoothed; cut: 0)",
               off, frames, mostLevels, switchOff[0], switchOff[1], worstMiddle, blue, nodMiddle);
    }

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

    // s8: SetSteady's lines, in a process of its own; the wiring.
    {
        const std::string out = RunSay(L"steady");
        std::vector<std::string> parts;
        for (size_t from = 0;;) {
            const size_t sep = out.find("=====", from);
            parts.push_back(out.substr(from, sep == std::string::npos ? std::string::npos : sep - from));
            if (sep == std::string::npos)
                break;
            from = sep + 5;
        }
        const char* smoothed = "LOG: Stream view: smoothed, the head's tilt kept";
        const char* smoothing = "LOG: Stream view: smoothing held still 0.40 Hz, 2.50 Hz faster per radian a second";
        const char* steadied = "LOG: Stream view: steadied with the horizon level";
        const char* steadying = "LOG: Stream view: steadying held still 0.40 Hz, 2.50 Hz faster per radian a second";
        auto two = [&](const std::string& s) { return Count(s, smoothed) == 1 && Count(s, smoothing) == 1 && Count(s, "LOG: ") == 2; };
        auto one = [&](const std::string& s) { return Count(s, steadied) == 1 && Count(s, steadying) == 1 && Count(s, "LOG: ") == 2; };
        const bool lines = parts.size() == 6 && two(parts[0]) && two(parts[1]) && Count(parts[2], "LOG: Stream view: as the head moves") == 1 &&
                           Count(parts[2], "LOG: ") == 1 && one(parts[3]) && one(parts[4]) && two(parts[5]);
        Report("s8", "SetSteady's lines: 2 smoothed (its numbers kept when not given or not finite), 0 as the head moves, 1 and 7 steadied", lines,
               "%zu parts: %s", parts.size(), out.c_str());

        std::ifstream skin("src\\skin.cpp", std::ios::binary), config("src\\config.cpp", std::ios::binary), view("src\\streamview.cpp", std::ios::binary);
        if (!skin || !config || !view) {
            std::printf("s8   SKIP the wiring (src\\skin.cpp, config.cpp, streamview.cpp) | not here: run from the project's folder or a worktree\n");
        } else {
            const std::string sk((std::istreambuf_iterator<char>(skin)), std::istreambuf_iterator<char>()),
                cf((std::istreambuf_iterator<char>(config)), std::istreambuf_iterator<char>()),
                sv((std::istreambuf_iterator<char>(view)), std::istreambuf_iterator<char>());
            const bool word = sk.find("streamview::SetSteady(on, still, speedUp);") != std::string::npos &&
                              sk.find("streamview::SetSteady(on != 0") == std::string::npos;
            const bool ini = cf.find("s.streamSteady = streamsmooth::SteadyMode(ReadFloat(L\"stereo\", L\"stream_steady\", "
                                     "static_cast<float>(s.streamSteady)));") != std::string::npos;
            const bool drawn = sv.find("if (g_cam.mode == 2) {") != std::string::npos &&
                               sv.find("Smoothed(*image, dt, tilt, extent, inside, out);") != std::string::npos &&
                               sv.find("g_cam.whole.fresh = streamsmooth::kFresh;") != std::string::npos;
            Report("s8", "the wiring: weapon.txt's number as it is (skin.cpp), bf3vr.ini's as a way (config.cpp), the smoothed way drawn, a recenter's frames",
                   word && ini && drawn, "weapon.txt %d, bf3vr.ini %d, drawn %d", word, ini, drawn);
        }
    }

    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
