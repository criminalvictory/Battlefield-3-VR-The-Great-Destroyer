// The stream view's smoothed way (src/streamsmooth.h, header only, as src/streamview.cpp's Smoothed runs it with weapon.txt "streamsteady 2"),
// without the game. A head is a turn as the head replay makes one (src/headtest.h): Y(yaw) X(pitch) Z(roll) in degrees, OpenXR's axes, its roll to
// the left shoulder positive; 72 frames a second. Two pictures, as streamview.cpp's Paint makes them: the owner's (105.881 degrees square, the
// window 85 across, 16:9) and a 90-degree one (the window 81.6). The limits are a double-precision model's figures with a margin (in brackets).
//   m1  SteadyMode: 0, 1 and 2 as they are; 3, -1, 0.5, 2.0001, infinity and not a number are 1 (as stream_steady was read before)
//   m2  a still head's shake (0.3 degrees rms an axis at 4, 6.5 and 9 Hz, and 0.05 degrees of noise; at yaw 10, pitch -5, roll 3) taken out: the
//       window's frame-to-frame turn at most 0.2 of the eye's on average [0.108], 0.25 at the worst [0.138]; within 0.3 degrees of the head's own
//       middle [0.17]; then held still, the eye's own view (Plain's matrix within 1e-4 after 3 s [3e-6 after 2 s]), with no tilt and with 5 degrees
//   m3  deliberate turns from still at 30, 60, 90, 180 and 300 degrees a second: within 3.14 degrees of the eye from 0.4 s on [2.36-2.98], at most
//       2.7, 3.7, 4.5, 6.3 and 8.3 behind at the start [2.45, 3.34, 4.06, 5.73, 7.54], within 0.05 1.5 s after the stop [0.009], never held to the
//       picture's edge at the owner's; smooth turns of 30 degrees in 1 s and 90 in 0.6 s at most 3.3 and 6.0 behind [3.10, 5.58]
//   m4  a roll of 20 degrees in 0.5 s followed: the window's roll 19.5 or more 0.25 s after [19.77], within 0.05 of it 1 s after [0.022]
//   m5  cuts and jumps: a 30-degree jump and 15 left with 15 up (21.2) start afresh (Plain's matrix that frame); 15 degrees doesn't (it stays on the
//       picture, moves at most 5.5 that frame [4.84], within 0.05 after 0.5 s [0.039]); started afresh by the caller, even 2 degrees is gone to;
//       a one-frame spike of 7 degrees moves the window at most 0.4 [0.29], of 12.8 at most 3.0 [2.64, held]; a jump that stays of 7 and 12.8
//       moves it at most 2.0 and 4.3 a frame [1.87, 4.08], within 0.25 and 0.1 after 0.5 s [0.19, 0.065], within 0.05 after 1 s [0.040, 0.014];
//       a recenter (Reset: started afresh, kFresh frames) with the pose 10 degrees off a frame later: Plain's matrix that frame and the next 3,
//       then smoothed again
//   m6  54 s of flicks (yaw up to 450 degrees a second, pitch 270, roll 225; roll within 60, pitch within 80) at both pictures, with no tilt and with
//       5 degrees: every frame on the picture, each frame's lag at most the last's and the eye's own turn that frame (1e-3), started afresh only at
//       the first frame
//   m7  q and -q in turn: the same window (0.01 degrees) [2e-6]
//   m8  frames of 2 ms and of 100 ms: finite, on the picture, at most 4.0 and 5.5 degrees behind [3.62, 4.57]
//   m9  a yaw alone: a scalar copy of the same rules (0.01 degrees) [2e-4]
//   m10 the frame interval (Pace): with 0.45 ms of timing noise at most 0.35 of the measured one's error [0.23]; a missed frame taken as it is; a
//       120 Hz headset's from its first interval; learning again after 8 missed frames in a row (a 2 ms first sample; three 5 ms ones); an even
//       60 degree a second turn at most 0.35 as rough paced as timed by the measured intervals [0.20]
//   m11 the once-a-second figures (Meter): an even 60 degree a second turn's window 0.001 or less rough, turning 60 (0.5), 2.62 behind (0.05); m2's
//       shake: the eye's figure as worked out here, the window's at most 0.2 of it
//   m12 not finite: a pose not a number or not a turn, "streamsteady 2 0.5 inf", an infinite cutoff and a frame time not a number: the eye's own
//       view, finite, and the filter afresh
//   m13 the time: at most 5 microseconds a frame on average over m6 (the CPU's; nothing on the graphics card)
//   m14 a cutscene's picture (xr_runtime.cpp hands it over level at the yaw the hand faced, here the head's own, from its third picture in a row;
//       the head held pitched 10 and rolled 8: 12.8 degrees off it): Level tells that turn (either sign, the room's straight ahead too) from a
//       head's, and none of m2's shaking head is level; Aim alone glides to it and back (it's under kSnap: 12.3 degrees off the eye's turn on its
//       first frame [12.3]); started afresh at a switch between the two, as streamview.cpp's Smoothed does, the eye's own view (Plain's matrix) as
//       the scene begins and ends and every frame held still between, on the picture, afresh only at the start and the two switches
// Usage: streamsmoothtest. The exit code is the number of failed checks.
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <vector>

#include "../src/streamsmooth.h"

namespace {

using streamsmooth::Quat;
namespace ss = streamsmooth;

constexpr double kPiD = 3.14159265358979323846;
constexpr float kDT = 1.0f / 72.0f;
constexpr float kDeg = 180.0f / ss::kPi;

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

// A turn about one axis (0 x, 1 y, 2 z) by degrees, worked out in doubles.
Quat Axis(int axis, double degrees) {
    const double h = 0.5 * degrees * kPiD / 180.0;
    Quat q{0.0f, 0.0f, 0.0f, static_cast<float>(std::cos(h))};
    (axis == 0 ? q.x : axis == 1 ? q.y : q.z) = static_cast<float>(std::sin(h));
    return q;
}
// The head replay's turn: Y(yaw) X(pitch) Z(roll).
Quat Head(double yaw, double pitch, double roll) {
    return ss::Mul(ss::Mul(Axis(1, yaw), Axis(0, pitch)), Axis(2, roll));
}
float Deg(const Quat& a, const Quat& b) {
    return ss::Angle(a, b) * kDeg;
}
// The roll of a turn: atan2 of its right axis's y and its up axis's y (headtest.h's), degrees.
float Roll(const Quat& q) {
    float m[3][3];
    ss::Matrix(q, m);
    return std::atan2(m[1][0], m[1][1]) * kDeg;
}
float MatrixOff(const float a[3][3], const float b[3][3]) {
    float worst = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            worst = std::max(worst, std::fabs(a[i][j] - b[i][j]));
    return worst;
}
double MinJerk(double s) {
    s = std::clamp(s, 0.0, 1.0);
    return 10 * s * s * s - 15 * s * s * s * s + 6 * s * s * s * s * s;
}
// The last head held so many frames more.
void Hold(std::vector<Quat>& eyes, int frames) {
    const Quat last = eyes.back();
    eyes.insert(eyes.end(), static_cast<size_t>(frames), last);
}

// A made-up but repeatable sequence (xorshift64*), and a normal one from it.
struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed) : s(seed * 0x9E3779B97F4A7C15ull + 1) {}
    double Uniform() {
        s ^= s >> 12, s ^= s << 25, s ^= s >> 27;
        return static_cast<double>((s * 0x2545F4914F6CDD1Dull) >> 11) * (1.0 / 9007199254740992.0);
    }
    double Gauss(double sigma) {
        const double u = std::max(Uniform(), 1e-300), v = Uniform();
        return sigma * std::sqrt(-2.0 * std::log(u)) * std::cos(2.0 * kPiD * v);
    }
    int Pick(int n) { return std::min(n - 1, static_cast<int>(Uniform() * n)); }
};

// The eye's picture and the window on it, as streamview.cpp's Paint works them out (a square picture fov degrees across).
struct Picture {
    float extent[2];
    float inside[4];
};
Picture MakePicture(float fovDeg, float askedDeg = 85.0f, float shape = 16.0f / 9.0f) {
    const float t = std::tan(0.5f * fovDeg * ss::kPi / 180.0f);
    const float picture[4] = {-t, t, t, -t};
    Picture p{};
    for (int i = 0; i < 4; ++i)
        p.inside[i] = picture[i] * 0.99f;
    const float asked = std::tan(0.5f * askedDeg * ss::kPi / 180.0f);
    const float smallest = std::min({-p.inside[0], p.inside[1], p.inside[2], -p.inside[3]});
    const float room = std::sqrt(1.0f + 1.0f / (shape * shape));
    const float across = std::min({asked, -p.inside[0], p.inside[1], shape * p.inside[2], -shape * p.inside[3], smallest / room});
    p.extent[0] = across;
    p.extent[1] = across / shape;
    return p;
}
const Picture kOwn = MakePicture(105.881f), kNinety = MakePicture(90.0f);

// One frame's result, kept.
struct Shot {
    ss::Frame f;
    float out[3][3];
    bool fits;
};

// A run of the filter over the eyes given (each frame kDT apart unless dts are given).
std::vector<Shot> Run(const std::vector<Quat>& eyes, const Picture& pic = kOwn, float tiltDeg = 0.0f, const std::vector<float>* dts = nullptr,
                      float still = 0.5f, float speedUp = 3.0f) {
    ss::Whole w;
    bool started = false;
    std::vector<Shot> shots(eyes.size());
    for (size_t k = 0; k < eyes.size(); ++k) {
        Shot& s = shots[k];
        s.f = ss::Aim(w, started, eyes[k], dts ? (*dts)[k] : kDT, tiltDeg * ss::kPi / 180.0f, still, speedUp, pic.extent, pic.inside, s.out);
        s.fits = ss::FiniteMatrix(s.out) && ss::Fits(s.out, pic.extent, pic.inside);
    }
    return shots;
}
float Lag(const Shot& s) {
    return Deg(s.f.window, s.f.target);
}
int Count(const std::vector<Shot>& shots, bool ss::Frame::*what) {
    int n = 0;
    for (const Shot& s : shots)
        n += s.f.*what;
    return n;
}
bool AllFit(const std::vector<Shot>& shots) {
    for (const Shot& s : shots)
        if (!s.fits)
            return false;
    return true;
}

// m2's head: a still head's shake at yaw 10, pitch -5, roll 3.
std::vector<Quat> ShakingHead(int frames) {
    const double waves[3][2] = {{4.0, 0.3}, {6.5, 1.1}, {9.0, 2.0}};  // Hz, phase
    Rng r(1);
    std::vector<Quat> eyes;
    for (int k = 0; k < frames; ++k) {
        const double t = k / 72.0;
        double a[3] = {};
        for (int ax = 0; ax < 3; ++ax)
            for (const auto& wave : waves)
                a[ax] += 0.245 * std::sin(2.0 * kPiD * wave[0] * t + wave[1] + ax);  // (0.3 degrees rms an axis from the three)
        const double y = 10 + a[0] + r.Gauss(0.05), p = -5 + a[1] + r.Gauss(0.05), roll = 3 + a[2] + r.Gauss(0.05);
        eyes.push_back(Head(y, p, roll));
    }
    return eyes;
}

// m6's flicks: 240 pieces of a turn about yaw, pitch, roll, all three or none, each 0.08-0.4 s at 60, 150, 300 or 450 degrees a second.
std::vector<Quat> Flicks() {
    Rng r(7);
    std::vector<Quat> eyes;
    double yaw = 0.0, pitch = 0.0, roll = 0.0;
    for (int piece = 0; piece < 240; ++piece) {
        const int kind = r.Pick(5);  // 0 yaw, 1 pitch, 2 roll, 3 all, 4 still
        const double speeds[4] = {60, 150, 300, 450};
        const double speed = speeds[r.Pick(4)];
        const double seconds = 0.08 + 0.32 * r.Uniform();
        const double dy = (kind == 0 || kind == 3) ? (r.Pick(2) ? 1 : -1) * speed : 0.0;
        const double dp = (kind == 1 || kind == 3) ? (r.Pick(2) ? 1 : -1) * speed * 0.6 : 0.0;
        const double dr = (kind == 2 || kind == 3) ? (r.Pick(2) ? 1 : -1) * speed * 0.5 : 0.0;
        for (int k = 0; k < static_cast<int>(seconds * 72); ++k) {
            yaw += dy / 72.0;
            pitch = std::clamp(pitch + dp / 72.0, -80.0, 80.0);
            roll = std::clamp(roll + dr / 72.0, -60.0, 60.0);
            eyes.push_back(Head(yaw, pitch, roll));
        }
    }
    return eyes;
}

// The frame-to-frame turn's change, on average (degrees), from the frame `from` on: of the windows (steps by Angle, as the model's).
float Roughness(const std::vector<Quat>& q, size_t from) {
    double sum = 0.0;
    int n = 0;
    for (size_t k = std::max<size_t>(from, 2); k < q.size(); ++k) {
        sum += std::fabs(Deg(q[k], q[k - 1]) - Deg(q[k - 1], q[k - 2]));
        ++n;
    }
    return n ? static_cast<float>(sum / n) : 0.0f;
}

void M1() {
    struct Row {
        float v;
        int want;
    } rows[] = {{0.0f, 0}, {1.0f, 1}, {2.0f, 2}, {3.0f, 1}, {-1.0f, 1}, {0.5f, 1}, {2.0001f, 1}, {std::numeric_limits<float>::infinity(), 1},
                {std::numeric_limits<float>::quiet_NaN(), 1}, {-0.0f, 0}};
    bool pass = true;
    char said[512] = "";
    for (const Row& r : rows) {
        const int got = ss::SteadyMode(r.v);
        pass = pass && got == r.want;
        char one[48];
        std::snprintf(one, sizeof(one), "%g->%d ", r.v, got);
        strcat_s(said, one);
    }
    Report("m1", "stream_steady read as a way: 0, 1, 2 as they are, anything else 1", pass, "%s", said);
}

void M2() {
    const std::vector<Quat> eyes = ShakingHead(72 * 6);
    const std::vector<Shot> shots = Run(eyes);
    double in = 0.0, out = 0.0;
    float inWorst = 0.0f, outWorst = 0.0f, off = 0.0f, eyeOff = 0.0f;
    const Quat middle = Head(10, -5, 3);
    for (size_t k = 72; k < eyes.size(); ++k) {
        const float a = Deg(eyes[k], eyes[k - 1]), b = Deg(shots[k].f.window, shots[k - 1].f.window);
        in += a, out += b;
        inWorst = std::max(inWorst, a), outWorst = std::max(outWorst, b);
        off = std::max(off, Deg(shots[k].f.window, middle));
        eyeOff = std::max(eyeOff, Deg(eyes[k], middle));
    }
    const float mean = static_cast<float>(out / in), worst = outWorst / inWorst;
    Report("m2", "a still head's shake taken out: the window's frame-to-frame turn against the eye's", mean <= 0.2f && worst <= 0.25f && AllFit(shots),
           "on average %.3f of the eye's (%.4f against %.4f degrees a frame), at the worst %.3f (%.4f against %.4f); held to the edge %d frames",
           mean, out / (eyes.size() - 72), in / (eyes.size() - 72), worst, outWorst, inWorst, Count(shots, &ss::Frame::held));
    Report("m2", "... and within 0.3 degrees of the head's own middle", off <= 0.3f, "%.3f degrees at the worst (the eye's own %.3f)", off, eyeOff);
    for (float tilt : {0.0f, 5.0f}) {
        std::vector<Quat> still(eyes.begin(), eyes.begin() + 144);
        still.resize(144 + 72 * 4, middle);
        const std::vector<Shot> held = Run(still, kOwn, tilt);
        float plain[3][3];
        ss::Tilted(ss::FitTilt(tilt * ss::kPi / 180.0f, kOwn.extent, kOwn.inside), plain);
        const float at2 = MatrixOff(held[144 + 144].out, plain), at3 = MatrixOff(held[144 + 216].out, plain);
        Report("m2", "... then held still: the eye's own view (Plain's matrix)", at3 <= 1e-4f && AllFit(held), "tilt %.0f: off by %.2e after 2 s, %.2e after 3 s",
               tilt, at2, at3);
    }
}

void M3() {
    const float peaks[5] = {2.7f, 3.7f, 4.5f, 6.3f, 8.3f};
    const int speeds[5] = {30, 60, 90, 180, 300};
    for (int i = 0; i < 5; ++i) {
        std::vector<Quat> eyes(36, Head(0, 0, 0));
        for (int k = 1; k < 144; ++k)
            eyes.push_back(Head(speeds[i] * k / 72.0, 0, 0));
        Hold(eyes, 216);
        const std::vector<Shot> shots = Run(eyes);
        float peak = 0.0f, after = 0.0f;
        for (int k = 36; k < 36 + 144; ++k)
            peak = std::max(peak, Lag(shots[k]));
        for (int k = 36 + 28; k < 36 + 143; ++k)
            after = std::max(after, Lag(shots[k]));
        const int stop = 36 + 143;
        const float settled = Lag(shots[stop + 108]);
        const int held = Count(shots, &ss::Frame::held), snapped = Count(shots, &ss::Frame::snapped);
        Report("m3", "a deliberate turn from still followed closely, never held to the owner's picture's edge",
               after <= 3.14f && peak <= peaks[i] && settled <= 0.05f && held == 0 && snapped == 1 && AllFit(shots),
               "%3d degrees a second: %.2f behind at the most (at most %.1f), %.2f from 0.4 s on (3.14), %.4f 1.5 s after the stop; held %d, afresh %d",
               speeds[i], peak, peaks[i], after, settled, held, snapped);
    }
    const double turns[2][3] = {{30, 1.0, 3.3}, {90, 0.6, 6.0}};
    for (const auto& t : turns) {
        const int n = static_cast<int>(t[1] * 72);
        std::vector<Quat> eyes(36, Head(0, 0, 0));
        for (int k = 0; k <= n; ++k)
            eyes.push_back(Head(t[0] * MinJerk(static_cast<double>(k) / n), 0, 0));
        Hold(eyes, 144);
        const std::vector<Shot> shots = Run(eyes);
        float peak = 0.0f;
        for (const Shot& s : shots)
            peak = std::max(peak, Lag(s));
        const int held = Count(shots, &ss::Frame::held);
        Report("m3", "a smooth deliberate turn followed closely", peak <= t[2] && held == 0 && AllFit(shots),
               "%.0f degrees in %.1f s (%.0f degrees a second at the most): %.2f behind at the most (at most %.1f); held %d", t[0], t[1],
               t[0] * 1.875 / t[1], peak, t[2], held);
    }
}

void M4() {
    const int n = 36;
    std::vector<Quat> eyes(36, Head(20, 0, 0));
    for (int k = 0; k <= n; ++k)
        eyes.push_back(Head(20, 0, 20 * MinJerk(static_cast<double>(k) / n)));
    Hold(eyes, 144);
    const std::vector<Shot> shots = Run(eyes);
    const int end = 36 + n;
    const float atEnd = Roll(shots[end].f.window), quarter = Roll(shots[end + 18].f.window), second = Roll(shots[end + 72].f.window);
    Report("m4", "a roll followed: the horizon tilts with the head", quarter >= 19.5f && std::fabs(second - 20.0f) <= 0.05f && AllFit(shots),
           "the window's roll %.2f at the roll's end, %.2f 0.25 s after, %.3f 1 s after (the head's 20)", atEnd, quarter, second);
}

void M5() {
    const float identity[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    {
        std::vector<Quat> eyes(72, Head(0, 0, 0));
        eyes.resize(72 + 144, Head(30, 0, 0));
        const std::vector<Shot> shots = Run(eyes);
        std::vector<Quat> diagonal(72, Head(0, 0, 0));
        diagonal.resize(82, Head(15, 15, 0));
        const std::vector<Shot> d = Run(diagonal);
        Report("m5", "a cut gone to at once: a 30-degree jump, 15 left with 15 up", shots[72].f.snapped && MatrixOff(shots[72].out, identity) <= 1e-5f &&
                                                                                         d[72].f.snapped && AllFit(shots) && AllFit(d),
               "30: afresh %d, off Plain's by %.1e; 15 and 15 (%.1f degrees): afresh %d", shots[72].f.snapped, MatrixOff(shots[72].out, identity),
               Deg(Head(0, 0, 0), Head(15, 15, 0)), d[72].f.snapped);
    }
    {
        std::vector<Quat> eyes(72, Head(0, 0, 0));
        eyes.resize(72 + 144, Head(15, 0, 0));
        const std::vector<Shot> shots = Run(eyes);
        const float moved = Deg(shots[72].f.window, shots[71].f.window), after = Lag(shots[72 + 36]);
        Report("m5", "a 15-degree jump isn't a cut: kept on the picture, glided to", !shots[72].f.snapped && moved <= 5.5f && after <= 0.05f && AllFit(shots),
               "afresh %d, held %d (kept %.3f), moved %.2f that frame, %.3f off after 0.5 s", shots[72].f.snapped, shots[72].f.held, shots[72].f.kept,
               moved, after);
    }
    {
        ss::Whole w;
        bool started = false;
        float out[3][3];
        for (int k = 0; k < 72; ++k)
            ss::Aim(w, started, Head(0, 0, 0), kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        started = false;
        const ss::Frame f = ss::Aim(w, started, Head(2, 0, 0), kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        Report("m5", "started afresh by the caller: even 2 degrees gone to at once", f.snapped && MatrixOff(out, identity) <= 1e-5f,
               "afresh %d, off Plain's by %.1e", f.snapped, MatrixOff(out, identity));
    }
    for (const float spike : {7.0f, 12.8f}) {
        std::vector<Quat> eyes(72, Head(0, 0, 0));
        eyes.push_back(Head(spike, 0, 0));
        eyes.resize(72 + 1 + 144, Head(0, 0, 0));
        const std::vector<Shot> shots = Run(eyes);
        float worst = 0.0f;
        for (size_t k = 72; k < shots.size(); ++k)
            worst = std::max(worst, Deg(shots[k].f.window, Head(0, 0, 0)));
        const float limit = spike < 10.0f ? 0.4f : 3.0f;
        Report("m5", "a one-frame spike (a tracking hiccup) hardly moves the window", worst <= limit && !shots[72].f.snapped && AllFit(shots),
               "%.1f degrees: the window off %.2f that frame, %.2f at the worst (at most %.1f), held %d, %.3f off after 0.5 s", spike,
               Deg(shots[72].f.window, Head(0, 0, 0)), worst, limit, shots[72].f.held, Deg(shots[72 + 36].f.window, Head(0, 0, 0)));
    }
    for (const float jump : {7.0f, 12.8f}) {
        std::vector<Quat> eyes(72, Head(0, 0, 0));
        eyes.resize(72 + 144, Head(jump, 0, 0));
        const std::vector<Shot> shots = Run(eyes);
        float worst = 0.0f;
        for (size_t k = 72; k < shots.size(); ++k)
            worst = std::max(worst, Deg(shots[k].f.window, shots[k - 1].f.window));
        const float half = Lag(shots[72 + 36]), whole = Lag(shots[72 + 72]);
        const bool small = jump < 10.0f;
        Report("m5", "a jump that stays glided to (the price of the spike's: opened a frame late)",
               worst <= (small ? 2.0f : 4.3f) && half <= (small ? 0.25f : 0.1f) && whole <= 0.05f && !shots[72].f.snapped && AllFit(shots),
               "%.1f degrees: moves %.2f %.2f %.2f in its first frames, %.2f at the worst (at most %.1f); off %.3f after 0.5 s, %.3f after 1 s", jump,
               Deg(shots[72].f.window, shots[71].f.window), Deg(shots[73].f.window, shots[72].f.window), Deg(shots[74].f.window, shots[73].f.window),
               worst, small ? 2.0f : 4.3f, half, whole);
    }
    {
        // A recenter: streamview::Reset, then Aim's started = false and whole.fresh = kFresh. The picture of that frame is still the old room's;
        // the recentered pose (here 10 degrees off) comes a frame later.
        ss::Whole w;
        bool started = false;
        float out[3][3];
        for (int k = 0; k < 72; ++k)
            ss::Aim(w, started, Head(0, 0, 0), kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        ss::Whole without = w;  // the same, started afresh once only
        bool startedWithout = false;
        float outWithout[3][3];
        started = false;
        w.fresh = ss::kFresh;
        bool plainEach = true, freshEach = true;
        float offWithout = 0.0f;
        for (int k = 0; k < ss::kFresh; ++k) {
            const Quat eye = k == 0 ? Head(0, 0, 0) : Head(10, 0, 0);
            const ss::Frame f = ss::Aim(w, started, eye, kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
            plainEach = plainEach && MatrixOff(out, identity) <= 1e-5f;
            freshEach = freshEach && f.snapped;
            const ss::Frame g = ss::Aim(without, startedWithout, eye, kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, outWithout);
            if (k == 1)
                offWithout = Lag(Shot{g, {}, true});
        }
        const ss::Frame next = ss::Aim(w, started, Head(12, 0, 0), kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        Report("m5", "a recenter: the eye's own view that frame and the next 3 (the pose a frame late), then smoothed",
               plainEach && freshEach && !next.snapped && Deg(next.window, next.target) > 1.0f && w.fresh == 0,
               "Plain's matrix each %d, afresh each %d; then a 2-degree turn: afresh %d, %.2f behind; started afresh once only, the window %.2f degrees "
               "off the eye a frame after",
               plainEach, freshEach, next.snapped, Deg(next.window, next.target), offWithout);
    }
}

// m6, and m13's time.
double M6() {
    const std::vector<Quat> eyes = Flicks();
    LARGE_INTEGER frequency, a, b;
    QueryPerformanceFrequency(&frequency);
    double seconds = 0.0;
    size_t frames = 0;
    struct Case {
        const char* name;
        const Picture* pic;
    } cases[2] = {{"the owner's 105.9 degrees, the window 85", &kOwn}, {"a 90-degree picture, the window 81.6", &kNinety}};
    for (const Case& c : cases)
        for (const float tilt : {0.0f, 5.0f}) {
            ss::Whole w;
            bool started = false;
            ss::Meter meter;
            std::vector<Shot> shots(eyes.size());
            QueryPerformanceCounter(&a);
            for (size_t k = 0; k < eyes.size(); ++k) {
                Shot& s = shots[k];
                s.f = ss::Aim(w, started, eyes[k], kDT, tilt * ss::kPi / 180.0f, 0.5f, 3.0f, c.pic->extent, c.pic->inside, s.out);
                meter.Add(s.f, kDT);
            }
            QueryPerformanceCounter(&b);
            seconds += static_cast<double>(b.QuadPart - a.QuadPart) / frequency.QuadPart;
            frames += eyes.size();
            int off = 0, grew = 0;
            float worstLag = 0.0f, worstGrowth = -1e9f;
            for (size_t k = 0; k < shots.size(); ++k) {
                Shot& s = shots[k];
                s.fits = ss::FiniteMatrix(s.out) && ss::Fits(s.out, c.pic->extent, c.pic->inside);
                off += !s.fits;
                worstLag = std::max(worstLag, Lag(s));
                if (k) {
                    const float growth = Lag(s) - Lag(shots[k - 1]) - Deg(s.f.target, shots[k - 1].f.target);
                    worstGrowth = std::max(worstGrowth, growth);
                    grew += growth > 1e-3f;
                }
            }
            const int snapped = Count(shots, &ss::Frame::snapped), held = Count(shots, &ss::Frame::held);
            Report("m6", "flicks: every frame on the eye's picture, a frame's lag never past the last's and the eye's own turn, afresh only at the start",
                   !off && !grew && snapped == 1 && shots[0].f.snapped,
                   "%s, tilt %.0f: %zu frames (%.0f s), off the picture %d, lag grown past the eye's turn %d (at most %+.4f), %.2f behind at the worst, "
                   "held to the edge %d, afresh %d",
                   c.name, tilt, shots.size(), shots.size() / 72.0, off, grew, worstGrowth, worstLag, held, snapped);
        }
    return seconds / frames * 1e6;
}

void M7() {
    std::vector<Quat> eyes, flipped;
    for (int k = 0; k < 400; ++k) {
        eyes.push_back(Head(30 * std::sin(k / 72.0 * 2), 10 * std::sin(k / 72.0 * 3), 15 * std::sin(k / 72.0)));
        flipped.push_back(k % 2 ? ss::Neg(eyes.back()) : eyes.back());
    }
    const std::vector<Shot> a = Run(eyes), b = Run(flipped);
    float worst = 0.0f, matrices = 0.0f;
    for (size_t k = 0; k < a.size(); ++k) {
        worst = std::max(worst, Deg(a[k].f.window, b[k].f.window));
        matrices = std::max(matrices, MatrixOff(a[k].out, b[k].out));
    }
    Report("m7", "q and -q in turn: the same window", worst <= 0.01f && AllFit(b), "%.2e degrees at the most apart (matrices %.1e)", worst, matrices);
}

void M8() {
    for (const float dt : {0.002f, 0.1f}) {
        std::vector<Quat> eyes;
        std::vector<float> dts;
        double yaw = 0.0;
        for (int k = 0; k < static_cast<int>(6.0f / dt); ++k) {
            yaw += (std::fmod(k * dt, 2.0) < 1.0 ? 60.0 : -60.0) * dt;
            eyes.push_back(Head(yaw, 0, 10));
            dts.push_back(dt);
        }
        const std::vector<Shot> shots = Run(eyes, kOwn, 0.0f, &dts);
        float worst = 0.0f;
        for (const Shot& s : shots)
            worst = std::max(worst, Lag(s));
        const float limit = dt < 0.01f ? 4.0f : 5.5f;
        Report("m8", "frames of 2 ms and of 100 ms: finite, on the picture, close", AllFit(shots) && worst <= limit && Count(shots, &ss::Frame::snapped) == 1,
               "%.0f ms: %zu frames, %.2f behind at the worst (at most %.1f), held %d, afresh %d", dt * 1000, shots.size(), worst, limit,
               Count(shots, &ss::Frame::held), Count(shots, &ss::Frame::snapped));
    }
}

void M9() {
    Rng r(11);
    std::vector<double> yaws{0.0};
    for (int k = 1; k < 72 * 10; ++k)
        yaws.push_back(yaws.back() + 40 * std::sin(k / 72.0 * 1.7) / 72.0 + r.Gauss(0.15));
    std::vector<Quat> eyes;
    for (double y : yaws)
        eyes.push_back(Head(y, 0, 0));
    const std::vector<Shot> shots = Run(eyes);
    // The same rules on the yaw alone, in doubles.
    const double dt = kDT;
    auto alpha = [dt](double fc) { return 1.0 / (1.0 + 1.0 / (2.0 * kPiD * fc * dt)); };
    double value = yaws[0] * kPiD / 180.0, raw = value, rate = 0.0;
    float worst = 0.0f;
    for (size_t k = 1; k < yaws.size(); ++k) {
        const double x = yaws[k] * kPiD / 180.0, cutoff = 0.5 + 3.0 * std::fabs(rate);
        rate += alpha(2.0) * ((x - raw) / dt - rate);
        raw = x;
        value += alpha(cutoff) * (x - value);
        worst = std::max(worst, Deg(shots[k].f.window, Head(value * 180.0 / kPiD, 0, 0)));
    }
    Report("m9", "a yaw alone: the same rules as a scalar copy", worst <= 0.01f && Count(shots, &ss::Frame::held) == 0, "%.2e degrees apart at the most",
           worst);
}

void M10() {
    {
        Rng r(4);
        const int n = 72 * 8;
        std::vector<double> e(n);
        for (double& x : e)
            x = r.Gauss(0.45e-3);
        std::vector<float> measured{kDT};
        for (int k = 1; k < n; ++k)
            measured.push_back(std::clamp(static_cast<float>(kDT + e[k] - e[k - 1]), 0.002f, 0.1f));
        ss::Pace pace;
        std::vector<float> paced;
        for (float m : measured)
            paced.push_back(pace.Step(m));
        double rawErr = 0.0, pacedErr = 0.0;
        for (int k = 1; k < n; ++k)
            rawErr += (measured[k] - kDT) * (measured[k] - kDT);
        for (int k = 10; k < n; ++k)
            pacedErr += (paced[k] - kDT) * (paced[k] - kDT);
        rawErr = std::sqrt(rawErr / (n - 1)) * 1000.0, pacedErr = std::sqrt(pacedErr / (n - 10)) * 1000.0;
        Report("m10", "the frame interval paced: 0.45 ms of timing noise mostly out", pacedErr <= 0.35 * rawErr,
               "off a frame's 13.889 ms by %.3f ms (rms) as measured, %.3f paced: %.2f of it", rawErr, pacedErr, pacedErr / rawErr);

        // An even 60 degree a second turn, timed by the measured intervals and by the paced ones.
        std::vector<Quat> eyes;
        for (int k = 0; k < n; ++k)
            eyes.push_back(Head(60.0 * k / 72.0, 0, 0));
        std::vector<float> even(n, kDT);
        float rough[3] = {};
        const std::vector<float>* ways[3] = {&even, &measured, &paced};
        for (int i = 0; i < 3; ++i) {
            const std::vector<Shot> shots = Run(eyes, kOwn, 0.0f, ways[i]);
            std::vector<Quat> windows;
            for (const Shot& s : shots)
                windows.push_back(s.f.window);
            rough[i] = Roughness(windows, 144);
        }
        Report("m10", "... an even turn as smooth paced as timed (the poses come exactly a frame apart)", rough[2] <= 0.35f * rough[1],
               "60 degrees a second: a frame's turn off the last's by %.4f degrees on average timed evenly, %.4f by the measured intervals, %.4f "
               "paced (%.2f of it)",
               rough[0], rough[1], rough[2], rough[2] / rough[1]);
    }
    {
        ss::Pace pace;
        std::vector<float> got;
        for (int k = 0; k < 26; ++k)
            got.push_back(pace.Step(k == 20 ? 2 * kDT : kDT));
        ss::Pace fast;
        float worst120 = 0.0f;
        for (int k = 0; k < 15; ++k)
            worst120 = std::max(worst120, std::fabs(fast.Step(1.0f / 120.0f) - 1.0f / 120.0f));
        Report("m10", "a missed frame taken as it is; a 120 Hz headset's interval from its first",
               std::fabs(got[20] - 2 * kDT) < 1e-7f && std::fabs(got[21] - kDT) < 1e-6f && std::fabs(got[25] - kDT) < 1e-6f && worst120 < 1e-7f,
               "the missed frame %.2f ms, the next %.2f ms; 120 Hz off by %.1e ms at the most", got[20] * 1000, got[21] * 1000, worst120 * 1000);
    }
    {
        // Learning again (the review of the design: below 1/1.6 of the real interval every frame was a missed one, for good).
        auto relearned = [](ss::Pace& pace) {  // frames of 13.889 ms until it holds that interval again (20: never)
            int frames = 0;
            while (std::fabs(pace.interval - kDT) > 1e-7f && frames < 20)
                pace.Step(kDT), ++frames;
            return frames;
        };
        ss::Pace first;
        first.Step(0.002f);
        const int steps = relearned(first);
        const float learnedFirst = first.interval;
        ss::Pace run;
        for (int k = 0; k < 20; ++k)
            run.Step(kDT);
        float low = 0.0f;
        for (int k = 0; k < 3; ++k)
            low = run.Step(0.005f);
        const int back = relearned(run);
        const float next = run.Step(1.1f * kDT);  // (learning: 30% of a 10% step)
        Report("m10", "the interval learned again after 8 missed frames in a row", steps == ss::kMissedRun && back == ss::kMissedRun &&
                                                                                       std::fabs(learnedFirst - kDT) < 1e-7f &&
                                                                                       std::fabs(next - (kDT + 0.3f * 0.1f * kDT)) < 1e-6f,
               "a 2 ms first sample: the frame's interval again after %d frames (%.3f ms); three 5 ms ones (%.2f ms): after %d frames, then %.3f ms for "
               "a frame 10%% longer",
               steps, learnedFirst * 1000, low * 1000, back, next * 1000);
    }
}

void M11() {
    {
        std::vector<Quat> eyes(36, Head(0, 0, 0));
        for (int k = 1; k <= 72 * 3; ++k)
            eyes.push_back(Head(60.0 * k / 72.0, 0, 0));
        ss::Whole w;
        bool started = false;
        ss::Meter meter;
        ss::Line line;
        float out[3][3];
        for (size_t k = 0; k < eyes.size(); ++k) {
            meter.Add(ss::Aim(w, started, eyes[k], kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out), kDT);
            if (k == eyes.size() - 73)
                meter.Take(line);  // (the start's two seconds)
        }
        const bool took = meter.Take(line);
        Report("m11", "the once-a-second figures: an even turn", took && line.rough <= 0.001f && std::fabs(line.turning - 60.0f) <= 0.5f &&
                                                                    std::fabs(line.behind - 2.62f) <= 0.05f && line.frames == 72 && !line.held && !line.fresh,
               "turning %.2f degrees a second; a frame's turn off the last's by %.5f (%.5f at the worst; the eye's %.5f); %.3f behind (%.3f at the "
               "worst); %d frames, held %d, afresh %d",
               line.turning, line.rough, line.roughWorst, line.eyeRough, line.behind, line.behindWorst, line.frames, line.held, line.fresh);
    }
    {
        const std::vector<Quat> eyes = ShakingHead(72 * 6);
        ss::Whole w;
        bool started = false;
        ss::Meter meter;
        ss::Line line;
        float out[3][3];
        for (size_t k = 0; k < eyes.size(); ++k) {
            meter.Add(ss::Aim(w, started, eyes[k], kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out), kDT);
            if (k == 71)
                meter.Take(line);
        }
        meter.Take(line);
        // The eye's own figure worked out here, in doubles: frames 72 on, each turn's change from the last's (rotation vectors).
        double sum = 0.0;
        int n = 0;
        auto step = [&](size_t k, double v[3]) {
            float r[3];
            ss::RotationVector(ss::Mul(eyes[k], ss::Conj(eyes[k - 1])), r);
            for (int i = 0; i < 3; ++i)
                v[i] = r[i];
        };
        for (size_t k = 72; k < eyes.size(); ++k) {
            double now[3], before[3];
            step(k, now), step(k - 1, before);
            sum += std::sqrt((now[0] - before[0]) * (now[0] - before[0]) + (now[1] - before[1]) * (now[1] - before[1]) +
                             (now[2] - before[2]) * (now[2] - before[2])) *
                   180.0 / kPiD;
            ++n;
        }
        const double direct = sum / n;
        Report("m11", "... a still head's shake: the eye's figure as worked out here, the window's a fraction of it",
               std::fabs(line.eyeRough - direct) <= 1e-3 * direct && line.rough <= 0.2f * line.eyeRough,
               "the eye's %.5f degrees (worked out here %.5f), the window's %.5f (%.3f of it); turning %.1f degrees a second, %.3f behind", line.eyeRough,
               direct, line.rough, line.rough / line.eyeRough, line.turning, line.behind);
    }
}

void M12() {
    const float inf = std::numeric_limits<float>::infinity(), nan = std::numeric_limits<float>::quiet_NaN();
    float plain[3][3];
    ss::Tilted(0.0f, plain);
    {
        // "streamsteady 2 0.5 inf" as the header would get it (streamview::SetSteady keeps numbers that aren't finite out).
        std::vector<Quat> eyes;
        for (int k = 0; k < 72; ++k)
            eyes.push_back(Head(40.0 * k / 72.0, 5, 3));
        const std::vector<Shot> up = Run(eyes, kOwn, 0.0f, nullptr, 0.5f, inf), still = Run(eyes, kOwn, 0.0f, nullptr, inf, 3.0f);
        float worstUp = 0.0f, worstStill = 0.0f;
        for (size_t k = 0; k < eyes.size(); ++k) {
            worstUp = std::max(worstUp, MatrixOff(up[k].out, plain));
            worstStill = std::max(worstStill, MatrixOff(still[k].out, plain));
        }
        Report("m12", "an infinite speed-up or cutoff: the eye's own view, finite", AllFit(up) && AllFit(still) && worstUp <= 1e-5f && worstStill <= 1e-5f,
               "off Plain's by %.1e and %.1e at the most; afresh %d of %zu frames (speed-up), %d (cutoff)", worstUp, worstStill,
               Count(up, &ss::Frame::snapped) + Count(up, &ss::Frame::none), eyes.size(), Count(still, &ss::Frame::snapped));
    }
    {
        ss::Whole w;
        bool started = false;
        float out[3][3];
        for (int k = 0; k < 10; ++k)
            ss::Aim(w, started, Head(k, 0, 0), kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        const ss::Frame a = ss::Aim(w, started, Quat{nan, 0.0f, 0.0f, 1.0f}, kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        const bool aPlain = MatrixOff(out, plain) == 0.0f, aStarted = started;
        const ss::Frame b = ss::Aim(w, started, Quat{0.0f, 0.0f, 0.0f, 0.4f}, kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        const bool bPlain = MatrixOff(out, plain) == 0.0f;
        const ss::Frame c = ss::Aim(w, started, Head(10, 0, 0), kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        const ss::Frame d = ss::Aim(w, started, Head(10.2, 0, 0), nan, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        const bool dFine = ss::FiniteMatrix(out) && ss::Fits(out, kOwn.extent, kOwn.inside) && !d.none && !d.snapped;
        // A tilt not a number ("streamtilt nan"): none.
        const ss::Frame e = ss::Aim(w, started, Head(10.4, 0, 0), kDT, nan, 0.5f, 3.0f, kOwn.extent, kOwn.inside, out);
        const bool eFine = ss::FiniteMatrix(out) && ss::Fits(out, kOwn.extent, kOwn.inside) && !e.none && !e.snapped && Deg(e.target, Head(10.4, 0, 0)) < 1e-3f;
        Report("m12", "a pose not a number or not a turn: the eye's own view, the filter afresh at the next; a frame time or a tilt not a number: none",
               a.none && aPlain && !aStarted && b.none && bPlain && c.snapped && dFine && eFine && ss::Finite(w.value),
               "not a number: drawn as Plain %d, afresh %d; |q| 0.4: %d; the next pose afresh %d; a frame time not a number: finite and on the picture %d; "
               "a tilt not a number: no tilt %d",
               a.none && aPlain, !aStarted, b.none && bPlain, c.snapped, dFine, eFine);
    }
}

void M14() {
    const float identity[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    const Quat head = Head(30, 10, 8);
    const float yaw = 30.0f * ss::kPi / 180.0f;
    const Quat scene{0.0f, std::sin(yaw / 2), 0.0f, std::cos(yaw / 2)};  // (xr_runtime.cpp's g_eyePose for an unturned picture)
    int shakingLevel = 0;
    for (const Quat& q : ShakingHead(72 * 6))
        shakingLevel += ss::Level(q);
    const bool tells = ss::Level(scene) && ss::Level(ss::Neg(scene)) && ss::Level(Quat{}) && !ss::Level(head) && !ss::Level(Head(30, 0.01, 0)) &&
                       !ss::Level(Head(30, 0, 0.01)) && shakingLevel == 0;
    // A second of the head held, a second of the scene's pictures, a second of the head's again.
    std::vector<Quat> eyes(72, head);
    eyes.resize(144, scene);
    eyes.resize(216, head);
    const std::vector<Shot> alone = Run(eyes);
    // As streamview.cpp's Smoothed runs it: a switch between a level turn and any other starts afresh.
    ss::Whole w;
    bool started = false, level = false;
    std::vector<Shot> cut(eyes.size());
    float worst = 0.0f;
    for (size_t k = 0; k < eyes.size(); ++k) {
        if (ss::Level(eyes[k]) != level) {
            level = !level;
            started = false;
        }
        Shot& s = cut[k];
        s.f = ss::Aim(w, started, eyes[k], kDT, 0.0f, 0.5f, 3.0f, kOwn.extent, kOwn.inside, s.out);
        s.fits = ss::FiniteMatrix(s.out) && ss::Fits(s.out, kOwn.extent, kOwn.inside);
        worst = std::max(worst, MatrixOff(s.out, identity));
    }
    const int snapped = Count(cut, &ss::Frame::snapped);
    Report("m14", "a cutscene's picture: its level turn told from a head's, gone to at once as the scene begins and ends (the eye's own view)",
           tells && !alone[72].f.snapped && Lag(alone[72]) > 10.0f && worst <= 1e-5f && cut[72].f.snapped && cut[144].f.snapped && snapped == 3 &&
               AllFit(cut),
           "level told %d (m2's shaking head level in %d frames); %.1f degrees between the head's turn and the scene's: Aim alone %.2f degrees off the "
           "eye's turn on the scene's first frame, %.2f, %.2f on the next, %.2f at 97 ms, %.2f at 250 ms (afresh %d), at its end %.2f; started afresh "
           "at the switches: off Plain's by %.1e at the most, afresh %d times (frames %d and %d), on the picture %d",
           tells, shakingLevel, Deg(head, scene), Lag(alone[72]), Lag(alone[73]), Lag(alone[74]), Lag(alone[79]), Lag(alone[90]), alone[72].f.snapped,
           Lag(alone[144]), worst, snapped, cut[72].f.snapped ? 72 : -1, cut[144].f.snapped ? 144 : -1, AllFit(cut));
}

}  // namespace

int main() {
    M1();
    M2();
    M3();
    M4();
    M5();
    const double micro = M6();
    M7();
    M8();
    M9();
    M10();
    M11();
    M12();
    Report("m13", "the time a frame (the CPU's: nothing on the graphics card)", micro <= 5.0, "%.2f microseconds a frame on average over m6's", micro);
    M14();
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
