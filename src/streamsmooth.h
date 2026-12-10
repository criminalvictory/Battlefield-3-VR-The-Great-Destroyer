#pragma once
// The stream view's third way, weapon.txt "streamsteady 2" (bf3vr.ini [stereo] stream_steady=2): the desktop window, and OBS's game capture with
// it, follows the head's whole turn, its tilt (roll) kept, smoothed. streamview.cpp runs it; tools/streamsmoothtest.cpp tests it without the game.
//
// The owner, 2026-12-09, in the headset, looking at his monitor: "when I tilt my head left to right, why don't I see that tilt in like the mirrored
// stream?" (the steadied way, "streamsteady 1", takes the tilt out on purpose: the horizon level). Given the stream as the head moves
// ("streamsteady 0"): "Yeah, that's pretty cool. Is there any way you can also add like motion smoothing for the stream only? Because sometimes it
// looks a little jittery with my motions."
//
// The filter (Whole): the 1-euro filter's rule (Casiez, Roussel and Vogel, 2012) on the whole turn at once, not on angles. Each frame the window's
// turn is slerped toward the eye's (its tilt's way: "streamtilt N" turns it down about the head's own right, so it rolls with the head) by
// Alpha(cutoff, dt), the cutoff "held still" Hz and "speedUp" Hz faster per radian a second of turning: the steadied way's own numbers, 0.5 and 3
// ("streamsteady 2 0.5 3" tunes them, for both ways). Held still it follows at 0.5 Hz, so the head's small shakes and the head pose filter's own
// noise are taken out; in a steady turn of w radians a second it trails by w / (2 pi (0.5 + 3 w)), never more than 1 / (6 pi) radians, 3.04
// degrees: 2.31 degrees (77 ms) at 30 degrees a second, 2.62 (44 ms) at 60, 2.75 (31 ms) at 90, 2.89 (16 ms) at 180.
//
// The speed it opens up with: the eye's turn from the frame before as a vector about the room's axes, smoothed at 2 Hz as a vector (yaw, pitch and
// roll share one speed, and a there-and-back spike cancels itself), and the cutoff takes it as it stood BEFORE this frame's turn. Two changes from
// the steadied way's OneEuro (1 Hz, this frame's speed in its own cutoff), modelled on a head matching the log's "Head rough" (06:55-06:57): as
// steady (0.16 px of jitter held still, 0.48 against 0.46 in 20-60 degree a second turns; as the head moves 0.30 and 2.06), closer in deliberate
// turns (1.58 degrees behind on average against 1.94, 2.13 against 2.74 at the 95th percentile), and a single frame's jump can't open the filter
// for itself: a one-frame tracking hiccup of 7 degrees that comes back moves the window 0.29 degrees (the steadied way's rules 1.30). The price: a
// jump that STAYS (the head's pose found again after a loss) opens it a frame late with the whole jump still ahead, so the window glides after it
// over about a second: 7 degrees moves it 0.29, 1.87, 1.21 degrees in its first three frames (the steadied way's 1.30, 1.00, 0.78), 0.19 off
// after 0.5 s, 0.04 after 1 s; 12.8 degrees (past the owner's room, pulled) 2.64, 4.08, 2.23 (3.54, 2.42, 1.70).
//
// Cuts (Aim): a jump past kSnap (0.35 radians, 20 degrees; the steadied way's) from the last frame's turn is gone to at once, and the filter starts
// afresh (a recenter, a cut). A recenter starts it afresh on each of the next kFresh frames with a pose (streamview::Reset): the frame's picture is
// drawn with a pose 1 to 3 frames old (xr_runtime.cpp's drawnPoses), so the recentered pose reaches the window a frame or more after the recenter,
// and a recenter under 20 degrees ("Recentered (yaw 10 deg)") would otherwise glide in. A switch between the ways starts afresh too; reading
// weapon.txt again never does. A switch between a turn level about the room's up alone and any other starts afresh as well (Level, streamview.cpp's
// Smoothed): a cutscene's picture, drawn without the head's turn, is handed over level (xr_runtime.cpp, from its third picture in a row, at the yaw
// the hand faced) and with the head's turn again from the first picture after, so the turn the picture was drawn for jumps by the head's pitch, its
// roll and its yaw off the hand's while the picture itself goes on: under 20 degrees that glided, the scene shown off its middle as it began and as
// it ended (12.3 degrees on its third picture for a head pitched 10 and rolled 8, back within 0.3 degrees in a quarter of a second).
//
// On the picture: the window is drawn from the filter's turn when its corners land on the eye's picture (Fits); otherwise from the turn pulled
// toward the eye's (its tilt's way) only as far as it must to stay on it, the filter carrying on from there (as the steadied way does). The eye's
// own turn always fits (FitTilt: as much of the tilt as fits, as streamview.cpp's Plain), so no black corner is ever drawn, and a frame's lag never
// grows by more than the eye's own turn that frame. At the owner's picture (105.9 degrees, the window 85) there are about 10.2 degrees of room in
// yaw, 24 in pitch and any roll (the window as wide as the steadied way's, sqrt(1 + 1 / shape^2) in from the picture's edge so any roll fits).
//
// The frame interval (Pace): streamview.cpp's Paint times itself by the CPU's clock (13.1-14.9 ms in calm seconds at 72 Hz), while the poses are
// exactly 13.889 ms apart: the filter fed that steps unevenly (an even 60 degree a second turn with 0.45 ms of timing noise: 0.050 degrees a
// frame's turn off the last's, 0.010 paced). A missed frame (1.6 times the interval) is taken as it is; 8 in a row are the new interval (a 2 ms
// first sample, or three 5 ms ones, would otherwise have stopped it learning for good). Only this way uses it: the steadied way's timing is as it
// was.
//
// Meter: the once-a-second line's figures (streamview.cpp's "Stream view, smoothed: ..."), the eye's beside the window's.
//
// Header only and free of the game (no Windows or OpenXR headers): floats as streamview.cpp's, quaternions (x, y, z, w) in OpenXR's axes (x right,
// y up, -z forward), the turn from the eye's own axes into the room's.

#include <algorithm>
#include <cmath>

namespace streamsmooth {

constexpr float kPi = 3.14159265f;
constexpr float kSnap = 0.35f;       // radians: a jump bigger than this from the last frame's turn is gone to at once
constexpr float kSpeedHz = 2.0f;     // the turning speed's own smoothing
constexpr float kPaceShare = 0.3f;   // Pace: how much of each frame's measured interval is taken in
constexpr float kMissed = 1.6f;      // Pace: a frame this many intervals long is a missed one, taken as it is...
constexpr int kMissedRun = 8;        // ... and this many of them in a row are the new interval
constexpr int kFresh = 4;            // a recenter: the frames with a pose that start afresh after it

struct Quat {
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 1.0f;
};

// bf3vr.ini's stream_steady (weapon.txt's "streamsteady N" too) as a way: 0 as the head moves, 2 smoothed with the head's tilt kept, anything
// else (1, a number it doesn't know, not a number) steadied with the horizon level: as stream_steady was read before there was a 2 (any number but
// 0 on), so an older DLL reads 2 as 1.
inline int SteadyMode(float v) {
    return v == 0.0f ? 0 : v == 2.0f ? 2 : 1;
}

// The share of the way a first-order low-pass at cutoff Hz goes in dt seconds (the 1-euro filter's).
inline float Alpha(float cutoff, float dt) {
    return 1.0f / (1.0f + 1.0f / (2.0f * kPi * cutoff * dt));
}

inline Quat Mul(const Quat& l, const Quat& r) {
    return {l.w * r.x + l.x * r.w + l.y * r.z - l.z * r.y, l.w * r.y - l.x * r.z + l.y * r.w + l.z * r.x,
            l.w * r.z + l.x * r.y - l.y * r.x + l.z * r.w, l.w * r.w - l.x * r.x - l.y * r.y - l.z * r.z};
}
inline Quat Conj(const Quat& q) {
    return {-q.x, -q.y, -q.z, q.w};
}
inline Quat Neg(const Quat& q) {
    return {-q.x, -q.y, -q.z, -q.w};
}
inline float Dot(const Quat& a, const Quat& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}
inline bool Finite(const Quat& q) {
    return std::isfinite(q.x) && std::isfinite(q.y) && std::isfinite(q.z) && std::isfinite(q.w);
}
// Whether a turn is about the room's up alone, exactly (no pitch, no roll; either sign): as xr_runtime.cpp hands over a picture the game drew
// without the head's turn in its camera ({0, sin(yaw / 2), 0, cos(yaw / 2)}). A tracked head's turn is never exactly level, so a switch between the
// two is the picture's, not the head's (a cut: streamview.cpp's Smoothed starts afresh at it).
inline bool Level(const Quat& q) {
    return q.x == 0.0f && q.z == 0.0f;
}
// (Not a number stays one, so Aim's checks see it; none at all is no turn.)
inline Quat Unit(const Quat& q) {
    const float n = std::sqrt(Dot(q, q));
    return n == 0.0f ? Quat{} : Quat{q.x / n, q.y / n, q.z / n, q.w / n};
}

// The angle between two turns (radians, 0 to pi), from the vector part of the turn between them: exact for small angles too (the acos of their
// dot product isn't, in floats: 0.02 degrees is the least it tells from none).
inline float Angle(const Quat& a, const Quat& b) {
    const Quat d = Mul(Conj(a), b);
    return 2.0f * std::atan2(std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z), std::fabs(d.w));
}

// A turn as its axis times its angle (radians), the short way round.
inline void RotationVector(Quat d, float out[3]) {
    if (d.w < 0.0f)
        d = Neg(d);
    const float s = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    const float k = s > 1e-12f ? 2.0f * std::atan2(s, d.w) / s : 2.0f;
    out[0] = d.x * k, out[1] = d.y * k, out[2] = d.z * k;
}
inline Quat FromRotationVector(const float r[3]) {
    const float angle = std::sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    const float k = angle > 1e-12f ? std::sin(0.5f * angle) / angle : 0.5f;
    return Unit(Quat{r[0] * k, r[1] * k, r[2] * k, std::cos(0.5f * angle)});
}

// t of the way from a to b along the shortest arc (0: a, 1: b), whatever b's sign; exact at small angles (by the rotation vector between them).
inline Quat Slerp(const Quat& a, Quat b, float t) {
    if (Dot(a, b) < 0.0f)
        b = Neg(b);
    float r[3];
    RotationVector(Mul(b, Conj(a)), r);
    r[0] *= t, r[1] *= t, r[2] *= t;
    return Unit(Mul(FromRotationVector(r), a));
}

// A turn as a matrix, m[row][column]: its columns the turned x, y and z axes (streamview.cpp's Matrix).
inline void Matrix(const Quat& q, float m[3][3]) {
    const float x = q.x, y = q.y, z = q.z, w = q.w;
    m[0][0] = 1 - 2 * (y * y + z * z), m[0][1] = 2 * (x * y - w * z), m[0][2] = 2 * (x * z + w * y);
    m[1][0] = 2 * (x * y + w * z), m[1][1] = 1 - 2 * (x * x + z * z), m[1][2] = 2 * (y * z - w * x);
    m[2][0] = 2 * (x * z - w * y), m[2][1] = 2 * (y * z + w * x), m[2][2] = 1 - 2 * (x * x + y * y);
}
inline bool FiniteMatrix(const float m[3][3]) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (!std::isfinite(m[i][j]))
                return false;
    return true;
}

// Whether the window's four corners, seen from a camera turned by toImage from the eye's, land on the eye's picture within inside (its edges a
// little in, so the reads keep off them). The window's edges land as straight lines between them, so the corners are enough. (A matrix that isn't
// finite passes: the caller checks.)
inline bool Fits(const float toImage[3][3], const float extent[2], const float inside[4]) {
    for (int c = 0; c < 4; ++c) {
        const float v[3] = {c & 1 ? extent[0] : -extent[0], c & 2 ? extent[1] : -extent[1], -1.0f};
        float r[3];
        for (int i = 0; i < 3; ++i)
            r[i] = toImage[i][0] * v[0] + toImage[i][1] * v[1] + toImage[i][2] * v[2];
        if (r[2] > -1e-3f)
            return false;
        const float x = r[0] / -r[2], y = r[1] / -r[2];
        if (x < inside[0] || x > inside[1] || y > inside[2] || y < inside[3])
            return false;
    }
    return true;
}

// The eye's own camera turned down by t (radians) about its right: the window's turn into the eye's, as streamview.cpp's Plain draws it.
inline void Tilted(float t, float m[3][3]) {
    const float c = std::cos(t), s = std::sin(t);
    m[0][0] = 1.0f, m[0][1] = 0.0f, m[0][2] = 0.0f;
    m[1][0] = 0.0f, m[1][1] = c, m[1][2] = s;
    m[2][0] = 0.0f, m[2][1] = -s, m[2][2] = c;
}

// As much of the tilt (radians, down) as the window fits with, turned down from the eye's own camera: all of it unless the window can't take it.
inline float FitTilt(float tilt, const float extent[2], const float inside[4]) {
    float m[3][3];
    Tilted(tilt, m);
    if (tilt == 0.0f || Fits(m, extent, inside))
        return tilt;
    float lo = 0.0f, hi = 1.0f;
    for (int i = 0; i < 12; ++i) {
        const float mid = 0.5f * (lo + hi);
        Tilted(tilt * mid, m);
        (Fits(m, extent, inside) ? lo : hi) = mid;
    }
    return tilt * lo;
}

// The frame interval the filter is stepped by: the measured one smoothed, a missed frame's taken as it is.
struct Pace {
    float interval = 0.0f;  // seconds; 0 until the first
    int missed = 0;         // missed frames in a row
    float Step(float measured) {
        if (!(measured > 0.0f) || !std::isfinite(measured))
            return interval > 0.0f ? interval : 1.0f / 72.0f;
        if (!(interval > 0.0f)) {
            missed = 0;
            return interval = measured;
        }
        if (measured > kMissed * interval) {
            if (++missed < kMissedRun)
                return measured;
            missed = 0;
            return interval = measured;
        }
        missed = 0;
        return interval += kPaceShare * (measured - interval);
    }
};

// The filter on the whole turn.
struct Whole {
    Quat value;          // the window's turn
    Quat raw;            // the last frame's target
    float rate[3] = {};  // radians a second about the room's axes, smoothed
    int fresh = 0;       // frames with a pose still to start afresh (a recenter: kFresh)
    void Start(const Quat& t) {
        value = raw = t;
        rate[0] = rate[1] = rate[2] = 0.0f;
    }
    void Step(Quat t, float dt, float still, float speedUp) {
        if (Dot(t, raw) < 0.0f)
            t = Neg(t);
        const float cutoff = still + speedUp * std::sqrt(rate[0] * rate[0] + rate[1] * rate[1] + rate[2] * rate[2]);  // the speed before this turn
        float turn[3];
        RotationVector(Mul(t, Conj(raw)), turn);
        const float a = Alpha(kSpeedHz, dt);
        for (int i = 0; i < 3; ++i)
            rate[i] += a * (turn[i] / dt - rate[i]);
        raw = t;
        value = Slerp(value, t, Alpha(cutoff, dt));
    }
};

// What a frame did, for the meter (and the tests).
struct Frame {
    bool snapped = false;  // started afresh (the first frame, a jump past kSnap, a recenter's next frames)
    bool held = false;     // pulled toward the eye's turn to stay on its picture
    bool none = false;     // the pose or the filter not finite: the eye's own camera drawn, the filter afresh at the next
    float kept = 1.0f;     // held: the share of the way from the eye's turn to the filter's kept
    Quat target;           // the eye's turn, its tilt's way (the window held still ends there)
    Quat window;           // the window's turn as drawn
};

// One frame: eye, the turn the left eye's picture was drawn with; dt, the frame's interval (Pace's); tilt, radians down (streamtilt); still and
// speedUp, the cutoff's numbers; extent, the window's half width and height as tangents; inside, the eye picture's edges a little in. out: the turn
// from the window's camera into the eye's (streamview.cpp's toImage). started: false starts the filter afresh (streamview.cpp's g_cam.started).
inline Frame Aim(Whole& w, bool& started, Quat eye, float dt, float tilt, float still, float speedUp, const float extent[2], const float inside[4],
                 float out[3][3]) {
    Frame f;
    const float tiltFits = FitTilt(std::isfinite(tilt) ? tilt : 0.0f, extent, inside);
    // A pose that isn't a turn: the eye's own camera, and the filter starts afresh.
    if (!Finite(eye) || !(Dot(eye, eye) > 0.25f)) {
        Tilted(tiltFits, out);
        started = false;
        f.none = true;
        return f;
    }
    if (!(dt > 0.0f) || !std::isfinite(dt))
        dt = 1.0f / 72.0f;
    dt = std::clamp(dt, 0.001f, 0.25f);
    eye = Unit(eye);
    const Quat target = Unit(Mul(eye, Quat{-std::sin(0.5f * tiltFits), 0.0f, 0.0f, std::cos(0.5f * tiltFits)}));
    f.target = f.window = target;
    if (w.fresh > 0) {
        --w.fresh;
        started = false;
    }
    if (!started || Angle(target, w.raw) > kSnap) {
        w.Start(target);
        started = true;
        f.snapped = true;
    } else {
        w.Step(target, dt, still, speedUp);
    }
    const Quat toEye = Conj(eye);
    Matrix(Mul(toEye, w.value), out);
    if (!Finite(w.value) || !FiniteMatrix(out)) {
        // (Not a number from the numbers given: "streamsteady 2 0.5 inf" made one as soon as the speed was 0.)
        Tilted(tiltFits, out);
        started = false;
        f.none = true;
        return f;
    }
    if (Fits(out, extent, inside)) {
        f.window = w.value;
        return f;
    }
    // Pulled toward the eye's turn only as far as the window needs to stay on the picture; the filter carries on from there (its speed as it is).
    f.held = true;
    float m[3][3];
    Matrix(Mul(toEye, target), m);
    if (!Fits(m, extent, inside)) {
        // (Floats at the very edge of the tilt that fits: the eye's own camera exactly.)
        Tilted(tiltFits, out);
        w.value = target;
        f.kept = 0.0f;
        return f;
    }
    float r[3];  // the turn from the eye's to the filter's, about the room's axes
    RotationVector(Mul(w.value, Conj(target)), r);
    auto pulled = [&](float share) {  // share of the way from the eye's turn to the filter's (the slerp between them)
        const float part[3] = {r[0] * share, r[1] * share, r[2] * share};
        return Unit(Mul(FromRotationVector(part), target));
    };
    float lo = 0.0f, hi = 1.0f;
    for (int i = 0; i < 12; ++i) {
        const float mid = 0.5f * (lo + hi);
        Matrix(Mul(toEye, pulled(mid)), m);
        (Fits(m, extent, inside) ? lo : hi) = mid;
    }
    w.value = pulled(lo);
    Matrix(Mul(toEye, w.value), out);  // (lo's own matrix as the search made it, so it fits; at 0 the eye's turn normalised again)
    if (!Fits(out, extent, inside)) {
        Tilted(tiltFits, out);
        w.value = target;
        lo = 0.0f;
    }
    f.kept = lo;
    f.window = w.value;
    return f;
}

// A second's figures, for the log line.
struct Line {
    int frames = 0, held = 0, fresh = 0;
    float turning = 0.0f;                          // the eye's degrees a second, on average
    float rough = 0.0f, roughWorst = 0.0f;         // the window's: degrees a frame's turn is off the last frame's
    float eyeRough = 0.0f, eyeRoughWorst = 0.0f;   // the eye's own (the window as the head moves, "streamsteady 0")
    float behind = 0.0f, behindWorst = 0.0f;       // degrees between the window's turn and the eye's (its tilt's way)
};

// The figures over the frames given since the last Take: a frame's turn off the last's is the length of the difference between their rotation
// vectors about the room's axes (0 in any even turn, the jitter's size in a shaking one), measured only between frames in a row (none across a
// start afresh or a frame without a pose).
struct Meter {
    int frames = 0, steps = 0, held = 0, fresh = 0;
    double seconds = 0.0, turned = 0.0, rough = 0.0, eyeRough = 0.0, behind = 0.0;
    float roughWorst = 0.0f, eyeRoughWorst = 0.0f, behindWorst = 0.0f;
    int have = 0;  // frames in a row before this one (0, 1, 2: enough for a turn's change)
    Quat eye, window;
    float eyeStep[3] = {}, windowStep[3] = {};

    void Add(const Frame& f, float dt) {
        constexpr float kDeg = 180.0f / kPi;
        if (f.none) {
            ++fresh;
            have = 0;
            return;
        }
        ++frames;
        held += f.held;
        if (f.snapped) {
            ++fresh;
            have = 0;
        }
        const float b = Angle(f.window, f.target) * kDeg;
        behind += b;
        behindWorst = std::max(behindWorst, b);
        if (have > 0) {
            float es[3], ws[3];
            RotationVector(Mul(f.target, Conj(eye)), es);
            RotationVector(Mul(f.window, Conj(window)), ws);
            seconds += dt;
            turned += std::sqrt(es[0] * es[0] + es[1] * es[1] + es[2] * es[2]) * kDeg;
            if (have > 1) {
                const float e = std::sqrt((es[0] - eyeStep[0]) * (es[0] - eyeStep[0]) + (es[1] - eyeStep[1]) * (es[1] - eyeStep[1]) +
                                          (es[2] - eyeStep[2]) * (es[2] - eyeStep[2])) * kDeg;
                const float v = std::sqrt((ws[0] - windowStep[0]) * (ws[0] - windowStep[0]) + (ws[1] - windowStep[1]) * (ws[1] - windowStep[1]) +
                                          (ws[2] - windowStep[2]) * (ws[2] - windowStep[2])) * kDeg;
                ++steps;
                eyeRough += e;
                rough += v;
                eyeRoughWorst = std::max(eyeRoughWorst, e);
                roughWorst = std::max(roughWorst, v);
            }
            for (int i = 0; i < 3; ++i)
                eyeStep[i] = es[i], windowStep[i] = ws[i];
        }
        have = std::min(have + 1, 2);
        eye = f.target;
        window = f.window;
    }

    // The figures since the last Take (false: no frame counted), and the sums afresh; the frames in a row go on.
    bool Take(Line& line) {
        if (!frames && !fresh)
            return false;
        line.frames = frames, line.held = held, line.fresh = fresh;
        line.turning = seconds > 0.0 ? static_cast<float>(turned / seconds) : 0.0f;
        line.rough = steps ? static_cast<float>(rough / steps) : 0.0f, line.roughWorst = roughWorst;
        line.eyeRough = steps ? static_cast<float>(eyeRough / steps) : 0.0f, line.eyeRoughWorst = eyeRoughWorst;
        line.behind = frames ? static_cast<float>(behind / frames) : 0.0f, line.behindWorst = behindWorst;
        frames = steps = held = fresh = 0;
        seconds = turned = rough = eyeRough = behind = 0.0;
        roughWorst = eyeRoughWorst = behindWorst = 0.0f;
        return true;
    }
};

}  // namespace streamsmooth
