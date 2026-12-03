// The game's films told from play and put on a screen in the room (src/filmwatch.h), and the launch report's black picture (src/blackwatch.h),
// without the game. The frames are as Uprising's run of 2026-12-02 logged them (build\logs\bf3vr_1202_meatmarket.log: the load at 30 frames a
// second with no picture, the 52 s film at 72 with one picture a frame, then the level's two eyes; gputime's "left eye" stretch with no
// "right eye" in exactly those seconds, 100 of 7,742).
//   f1  Uprising's opening: the load, the film, the level: on 0.3 to 0.5 s into the film, the whole film, off at the level's first frame
//   f2  10 minutes of play, the pause menu, scenes (two pictures a frame): never a film
//   f3  loads (no picture, 30 a second, 6 s; and 2 minutes): never a film
//   f4  a stray one-picture frame among the level's (every 50th, 10 minutes), and runs of 15: never a film
//   f5  a film with a quarter second of nothing in it stays one film; with 0.6 s of nothing it ends there, and the rest starts again
//   f6  the count not in force (not per-eye stereo): no film; going out of force mid-film ends it at once
//   f7  a film's frames at 30 a second (a slow PC): on within 0.7 s; the 11-25 log's 187 s film and Swordbreaker's 113 s: one film each
//   f8  Uprising's opening as the mod has it: the film's first 2 s before the player's soldier exists (the count not in force: xr_runtime.cpp
//       counts only in a level), then the soldier: on 0.3 s after it, off at the level's first frame
//   r1  the film's place in the window as the game fits 16:9: 4800x2400, 4320x2160, 1920x1080, 1000x1000, nothing
//   p1  the screen 3 m ahead where the head faced, at its height, upright and facing it: straight ahead, turned left 90, turned 30 and looking
//       down 40 rolled 20, looking straight down turned 45, behind (180)
//   p2  its size: the film 3.4 m across from 3 m, about 59 degrees, 1.91 m tall; the quad the window's whole picture round it (3.82 m at 2:1)
//   p3  when its place is taken (filmwatch.h PlaceNow, the review of 2026-12-02): a film begun with the headset not asking (the eyes last located
//       facing behind, minutes before) gets no place at its start nor in 10 s of the headset idle, then at the first frame it asks for, from that
//       frame's head (10 degrees left: the screen there, where the old rule left it behind at 180 for the whole film); kept for the rest of the
//       film; a film begun with its frames worked headless ("forceheadless 1") the same once they aren't; the next film its own place
//   p4  a recenter mid-film: placed again at the next frame the headset asks for, straight ahead of the head in the moved room (the old rule kept
//       its numbers: the player turned 60 degrees to face it, recentered, and it went to 120, 60 off to the side again); a recenter with the headset
//       not asking: placed at the next frame it asks for
//   b1  the launch report on Uprising's opening (a lit film 52 s, then 15 s near black, then lit): no "stays black" (the old rule's one read
//       after 20 s told it at 52 s, as the run's log did)
//   b2  a truly black level: told after 20 s of black readings in a row, not before; black 19 s, lit once, black 19 s: never
//   b3  a film's own dark scenes, 30 s: never; readings not of this level: nothing changes
// Usage: filmtest   (the exit code is the number of failed checks)

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/blackwatch.h"
#include "../src/filmwatch.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

// A stretch of frames: how long, how many a second, how many pictures each (or a pattern), whether the count is in force.
struct Stretch {
    double seconds;
    double perSecond;
    int pictures;
    bool counting = true;
    int strayEvery = 0;  // every Nth frame one picture instead (0: none)
};

struct Run {
    int starts = 0, ends = 0;
    double firstStart = -1.0, lastEnd = -1.0;
    std::vector<double> startAt, endAt;
    std::vector<filmwatch::Why> whys;
};

// Plays the stretches from time 0 (ms), returns the starts and ends; marks: each stretch's start time (ms).
Run Play(const std::vector<Stretch>& stretches, std::vector<double>* marks = nullptr) {
    filmwatch::State s;
    Run r;
    double t = 0.0;
    for (const Stretch& st : stretches) {
        if (marks)
            marks->push_back(t);
        const int frames = static_cast<int>(std::lround(st.seconds * st.perSecond));
        const double step = 1000.0 / st.perSecond;
        for (int i = 0; i < frames; ++i) {
            const int pictures = st.strayEvery && (i % st.strayEvery) == st.strayEvery - 1 ? 1 : st.pictures;
            filmwatch::Why why = filmwatch::Why::kNone;
            const filmwatch::Change c = filmwatch::Step(s, st.counting, pictures, t, &why);
            if (c == filmwatch::Change::kStarted) {
                ++r.starts;
                r.startAt.push_back(t);
                if (r.firstStart < 0.0)
                    r.firstStart = t;
            } else if (c == filmwatch::Change::kEnded) {
                ++r.ends;
                r.endAt.push_back(t);
                r.lastEnd = t;
                r.whys.push_back(why);
            }
            t += step;
        }
    }
    return r;
}

const char* WhyName(filmwatch::Why w) {
    switch (w) {
    case filmwatch::Why::kTwoPictures: return "two pictures";
    case filmwatch::Why::kNoFilmFrames: return "no film frames";
    case filmwatch::Why::kNotCounting: return "not counting";
    default: return "none";
    }
}

void RowUprising() {
    std::vector<double> marks;
    // The load (05:40:55-05:41:00 at 30 a second, no picture), the film (52 s at 72, one), the level (Solomon, 2 pictures).
    const Run r = Play({{5.0, 30.0, 0}, {52.0, 72.0, 1}, {20.0, 72.0, 2}}, &marks);
    const double into = r.firstStart - marks[1];
    const bool endAtLevel = r.ends == 1 && std::fabs(r.lastEnd - marks[2]) < 0.5 && r.whys[0] == filmwatch::Why::kTwoPictures;
    Report("f1", "Uprising's opening: on 0.3 to 0.5 s into the film, off at the level's first frame", r.starts == 1 && into >= 300.0 && into <= 500.0 && endAtLevel,
           "starts %d (%.0f ms into the film), ends %d (%.1f ms after the level's first frame, %s); the film shown %.1f s of 52", r.starts, into, r.ends,
           r.ends ? r.lastEnd - marks[2] : -1.0, r.ends ? WhyName(r.whys[0]) : "-", r.ends ? (r.lastEnd - r.firstStart) / 1000.0 : 0.0);
}

void RowPlay() {
    const Run play = Play({{600.0, 72.0, 2}});
    const Run menu = Play({{30.0, 72.0, 2}, {20.0, 60.0, 2}, {30.0, 72.0, 2}});
    Report("f2", "10 minutes of play, the pause menu and scenes (two pictures a frame): never a film", play.starts == 0 && menu.starts == 0,
           "starts %d in play, %d in the menu", play.starts, menu.starts);
}

void RowLoads() {
    const Run a = Play({{6.0, 30.0, 0}, {10.0, 72.0, 2}});
    const Run b = Play({{120.0, 30.0, 0}});
    Report("f3", "loads (no picture): never a film", a.starts == 0 && b.starts == 0, "starts %d after a 6 s load, %d in a 2 minute one", a.starts, b.starts);
}

void RowStrays() {
    const Run a = Play({{600.0, 72.0, 2, true, 50}});
    // Runs of 15 one-picture frames (0.21 s) between level frames.
    std::vector<Stretch> s;
    for (int i = 0; i < 40; ++i) {
        s.push_back({15.0 / 72.0, 72.0, 1});
        s.push_back({2.0, 72.0, 2});
    }
    const Run b = Play(s);
    Report("f4", "a stray one-picture frame (every 50th), and runs of 15: never a film", a.starts == 0 && b.starts == 0, "starts %d with strays, %d with runs of 15",
           a.starts, b.starts);
}

void RowHoles() {
    std::vector<double> marks;
    const Run a = Play({{10.0, 72.0, 1}, {0.25, 72.0, 0}, {10.0, 72.0, 1}, {3.0, 72.0, 2}}, &marks);
    std::vector<double> m2;
    const Run b = Play({{10.0, 72.0, 1}, {0.6, 72.0, 0}, {10.0, 72.0, 1}, {3.0, 72.0, 2}}, &m2);
    const bool aOk = a.starts == 1 && a.ends == 1 && a.whys[0] == filmwatch::Why::kTwoPictures;
    const bool bOk = b.starts == 2 && b.ends == 2 && b.whys[0] == filmwatch::Why::kNoFilmFrames && b.endAt[0] >= m2[1] + 499.0 && b.endAt[0] <= m2[1] + 520.0 &&
                     b.startAt[1] - m2[2] >= 300.0 && b.startAt[1] - m2[2] <= 500.0;
    Report("f5", "a quarter second of nothing inside a film: one film; 0.6 s: it ends there and the rest starts again", aOk && bOk,
           "0.25 s hole: starts %d ends %d (%s); 0.6 s hole: starts %d ends %d, the first end %.0f ms into the hole (%s), again %.0f ms into the rest", a.starts,
           a.ends, a.ends ? WhyName(a.whys[0]) : "-", b.starts, b.ends, b.ends ? b.endAt[0] - m2[1] : -1.0, b.ends ? WhyName(b.whys[0]) : "-",
           b.starts > 1 ? b.startAt[1] - m2[2] : -1.0);
}

void RowCounting() {
    const Run a = Play({{30.0, 72.0, 1, false}});
    std::vector<double> marks;
    const Run b = Play({{10.0, 72.0, 1}, {5.0, 72.0, 1, false}}, &marks);
    const bool bOk = b.starts == 1 && b.ends == 1 && b.whys[0] == filmwatch::Why::kNotCounting && std::fabs(b.endAt[0] - marks[1]) < 1.0;
    Report("f6", "the count not in force: no film; out of force mid-film: ended at once", a.starts == 0 && bOk, "starts %d not counting; mid-film: ends %d at %.0f ms (%s)",
           a.starts, b.ends, b.ends ? b.endAt[0] - marks[1] : -1.0, b.ends ? WhyName(b.whys[0]) : "-");
}

void RowSoldier() {
    std::vector<double> marks;
    const Run r = Play({{5.0, 30.0, 0, false}, {2.0, 72.0, 1, false}, {50.0, 72.0, 1}, {20.0, 72.0, 2}}, &marks);
    const double after = r.firstStart - marks[2];
    Report("f8", "the film's first 2 s before the soldier, then the soldier: on 0.3 s after it, off at the level", r.starts == 1 && after >= 300.0 &&
           after <= 500.0 && r.ends == 1 && std::fabs(r.lastEnd - marks[3]) < 0.5 && r.whys[0] == filmwatch::Why::kTwoPictures,
           "starts %d (%.0f ms after the soldier came), ends %d (%.1f ms after the level's first frame); shown %.1f s", r.starts, after, r.ends,
           r.ends ? r.lastEnd - marks[3] : -1.0, r.ends ? (r.lastEnd - r.firstStart) / 1000.0 : 0.0);
}

void RowSlowAndLong() {
    std::vector<double> m;
    const Run slow = Play({{2.0, 30.0, 0}, {20.0, 30.0, 1}, {2.0, 30.0, 2}}, &m);
    const double into = slow.firstStart - m[1];
    const Run longOne = Play({{10.0, 30.0, 0}, {187.0, 72.0, 1}, {5.0, 72.0, 2}});
    const Run sword = Play({{10.0, 30.0, 0}, {113.0, 72.0, 1}, {5.0, 72.0, 2}});
    Report("f7", "a film at 30 a second: on within 0.7 s; a 187 s and a 113 s film: one film each", slow.starts == 1 && into <= 700.0 && longOne.starts == 1 &&
           longOne.ends == 1 && sword.starts == 1 && sword.ends == 1, "30 a second: on %.0f ms in; 187 s: starts %d ends %d, shown %.1f s; 113 s: starts %d ends %d",
           into, longOne.starts, longOne.ends, (longOne.lastEnd - longOne.firstStart) / 1000.0, sword.starts, sword.ends);
}

void RowRect() {
    struct Case {
        int w, h, x, y, rw, rh;
    };
    const Case cases[] = {{4800, 2400, 266, 0, 4267, 2400}, {4320, 2160, 240, 0, 3840, 2160}, {1920, 1080, 0, 0, 1920, 1080}, {1000, 1000, 0, 218, 1000, 563},
                          {0, 0, 0, 0, 0, 0}};
    int wrong = 0;
    std::string list;
    for (const Case& c : cases) {
        const filmwatch::Rect r = filmwatch::FilmRect(c.w, c.h);
        char one[160];
        std::snprintf(one, sizeof(one), "%s%dx%d: (%d, %d) %dx%d", list.empty() ? "" : "; ", c.w, c.h, r.x, r.y, r.width, r.height);
        list += one;
        if (r.x != c.x || r.y != c.y || r.width != c.rw || r.height != c.rh)
            ++wrong, list += " WRONG";
    }
    Report("r1", "the film's place in the window, 16:9 fitted and centred", wrong == 0, "%s", list.c_str());
}

// a times b (Hamilton), quaternions as (x, y, z, w).
void Mul(const float a[4], const float b[4], float out[4]) {
    const float x = a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1];
    const float y = a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0];
    const float z = a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3];
    const float w = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
    out[0] = x, out[1] = y, out[2] = z, out[3] = w;
}

// A head turned by yaw (about y, left positive), then pitched (about its x, up positive), then rolled (about its z), as a quaternion (x, y, z, w).
void Turn(float yawDeg, float pitchDeg, float rollDeg, float q[4]) {
    const float k = 3.14159265f / 360.0f;
    const float qy[4] = {0.0f, std::sin(yawDeg * k), 0.0f, std::cos(yawDeg * k)};
    const float qx[4] = {std::sin(pitchDeg * k), 0.0f, 0.0f, std::cos(pitchDeg * k)};
    const float qz[4] = {0.0f, 0.0f, std::sin(rollDeg * k), std::cos(rollDeg * k)};
    float a[4];
    Mul(qy, qx, a);
    Mul(a, qz, q);
}

void Rotate(const float q[4], const float v[3], float out[3]) {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float m[3][3] = {{1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)},
                           {2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)},
                           {2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)}};
    for (int i = 0; i < 3; ++i)
        out[i] = m[i][0] * v[0] + m[i][1] * v[1] + m[i][2] * v[2];
}

void RowPose() {
    struct Case {
        const char* name;
        float yaw, pitch, roll;  // the head's
        float wantYaw;           // the screen's
    };
    const Case cases[] = {{"straight ahead", 0, 0, 0, 0}, {"turned left 90", 90, 0, 0, 90}, {"turned 30, down 40, rolled 20", 30, -40, 20, 30},
                          {"straight down, turned 45", 45, -90, 0, 45}, {"behind", 180, 0, 0, 180}, {"turned right 60, up 70", -60, 70, 0, -60}};
    const float head[3] = {0.1f, 1.62f, -0.2f};
    int wrong = 0;
    std::string list;
    for (const Case& c : cases) {
        float q[4];
        Turn(c.yaw, c.pitch, c.roll, q);
        const filmwatch::Pose p = filmwatch::ScreenPose(head, q);
        const float yaw = filmwatch::Yaw(p.orientation) * 57.2957795f;
        float yawErr = std::fabs(std::remainder(yaw - c.wantYaw, 360.0f));
        // Upright: its turn about y alone; 3 m away along the floor; at the head's height; its face (+z turned) toward the head.
        const bool upright = std::fabs(p.orientation[0]) < 1e-5f && std::fabs(p.orientation[2]) < 1e-5f;
        const float dx = head[0] - p.position[0], dz = head[2] - p.position[2];
        const float away = std::sqrt(dx * dx + dz * dz);
        const float face[3] = {0, 0, 1};
        float n[3];
        Rotate(p.orientation, face, n);
        const float toward = (n[0] * dx + n[2] * dz) / std::max(away, 1e-6f);
        const bool ok = yawErr < 0.05f && upright && std::fabs(away - filmwatch::kDistance) < 1e-4f && std::fabs(p.position[1] - head[1]) < 1e-6f && toward > 0.9999f;
        char one[200];
        std::snprintf(one, sizeof(one), "%s%s: yaw %.2f, %.3f m away, facing %.4f%s", list.empty() ? "" : "; ", c.name, yaw, away, toward, ok ? "" : " WRONG");
        list += one;
        wrong += !ok;
    }
    Report("p1", "the screen 3 m ahead where the head faced, at its height, upright, facing it", wrong == 0, "%s", list.c_str());
    // The quad shows the window's whole picture, the film's part 3.4 m across: at 4800x2400 the film's 4267 columns are 3.4 m, the quad 3.82 m by
    // 1.91 m (the film's own height: the bars only beside it); at 4320x2160 3.83 by 1.91; at 1920x1080 the film is all of it.
    const float deg = filmwatch::WidthDegrees(filmwatch::kDistance, filmwatch::kWidth);
    struct Size {
        int w, h;
        float across, tall;
    };
    const Size sizes[] = {{4800, 2400, 3.8247f, 1.9124f}, {4320, 2160, 3.825f, 1.9125f}, {1920, 1080, 3.4f, 1.9125f}};
    int wrongSize = 0;
    std::string sizeList;
    for (const Size& s : sizes) {
        float across = 0.0f, tall = 0.0f;
        const bool ok = filmwatch::ScreenSize(s.w, s.h, filmwatch::kWidth, across, tall) && std::fabs(across - s.across) < 0.002f && std::fabs(tall - s.tall) < 0.002f;
        char one[120];
        std::snprintf(one, sizeof(one), "%s%dx%d: %.3f x %.3f m%s", sizeList.empty() ? "" : "; ", s.w, s.h, across, tall, ok ? "" : " WRONG");
        sizeList += one;
        wrongSize += !ok;
    }
    float a = 0.0f, t = 0.0f;
    const bool none = !filmwatch::ScreenSize(0, 0, filmwatch::kWidth, a, t) && !filmwatch::ScreenSize(4800, 2400, 0.0f, a, t);
    Report("p2", "its size: the film's part 3.4 m across from 3 m (about 59 degrees), the window's whole picture round it, 16:9 tall", deg > 58.0f && deg < 60.0f &&
           wrongSize == 0 && none, "the film %.1f degrees across, %.1f degrees tall; %s; no picture: no screen %s", deg,
           2.0 * std::atan(0.5 * 1.9125 / filmwatch::kDistance) * 57.2957795, sizeList.c_str(), none ? "yes" : "NO");
}

// The screen's yaw, degrees (left positive).
float YawDeg(const filmwatch::Pose& p) {
    return filmwatch::Yaw(p.orientation) * 57.2957795f;
}

float Off(float a, float b) {
    return std::fabs(std::remainder(a - b, 360.0f));
}

void RowPlacing() {
    const float head[3] = {0.05f, 1.6f, -0.1f};
    float stale[4], now[4];
    Turn(180.0f, 0.0f, 0.0f, stale);  // the eyes as last located, the headset taken off minutes before, facing behind
    Turn(10.0f, -5.0f, 0.0f, now);    // the head at the first frame of the film the headset asks for
    // The film begins with the headset not asking: no head located for its frame.
    filmwatch::Placing pl;
    filmwatch::Forget(pl);
    const bool atStart = filmwatch::PlaceNow(pl, false);
    int idle = 0;
    for (int f = 0; f < 10 * 72; ++f)  // 10 s, the headset not asking
        idle += filmwatch::PlaceNow(pl, false);
    filmwatch::Pose pose;
    const bool then = filmwatch::PlaceNow(pl, true);
    if (then)
        pose = filmwatch::ScreenPose(head, now);
    int again = 0;
    for (int f = 0; f < 42 * 72; ++f)  // the rest of Uprising's 52 s, the headset asking
        again += filmwatch::PlaceNow(pl, true);
    const filmwatch::Pose old = filmwatch::ScreenPose(head, stale);  // the rule before the review: placed at the start from the last eyes seen
    const bool rightPlace = then && Off(YawDeg(pose), 10.0f) < 0.05f && Off(YawDeg(old), 180.0f) < 0.05f;
    // Begun with its frames worked headless (forceheadless 1): 5 s of them, then the line taken away and the headset's frames.
    filmwatch::Placing ph;
    filmwatch::Forget(ph);
    int headless = 0;
    for (int f = 0; f < 5 * 72; ++f)
        headless += filmwatch::PlaceNow(ph, false);
    const bool afterHeadless = filmwatch::PlaceNow(ph, true);
    // The film over, the next one begins with the headset asking: placed at once, its own place.
    filmwatch::Forget(pl);  // (over)
    filmwatch::Forget(pl);  // (the next begins)
    const bool next = filmwatch::PlaceNow(pl, true);
    Report("p3", "its place taken only from a head located for that frame: begun with the headset idle or headless, at the first frame it asks for",
           !atStart && idle == 0 && then && again == 0 && rightPlace && headless == 0 && afterHeadless && next,
           "at the start %s, in 10 s idle %d times; at the first frame asked for %s, the screen at %.1f degrees where the head faced 10 (the old rule: %.1f, "
           "behind, for the whole film); placed again in the rest of the film %d times; headless 5 s %d times, then %s; the next film %s",
           atStart ? "PLACED" : "not placed", idle, then ? "placed" : "NOT", then ? YawDeg(pose) : 0.0f, YawDeg(old), again, headless,
           afterHeadless ? "placed" : "NOT", next ? "placed at once" : "NOT");
}

void RowRecenter() {
    // The room's straight ahead at the world's yaw R; a yaw in the room is the world's less R. The film began with the head turned 60 degrees left:
    // its screen there. The player turns to face it (the world's 60) and recenters: the room's straight ahead becomes the world's 60, the head facing
    // the room's 0.
    const float head[3] = {0.0f, 1.65f, 0.0f};
    float at60[4], at0[4];
    Turn(60.0f, 0.0f, 0.0f, at60);
    Turn(0.0f, 0.0f, 0.0f, at0);
    filmwatch::Placing pl;
    filmwatch::Forget(pl);
    const bool first = filmwatch::PlaceNow(pl, true);
    const filmwatch::Pose before = filmwatch::ScreenPose(head, at60);  // the room's 60 (R 0)
    const float roomAfter = 60.0f;                                     // R after the recenter
    const float oldWorld = YawDeg(before) + roomAfter;                 // the rule before: its numbers kept in the moved room
    filmwatch::Forget(pl);                                             // (xr_runtime.cpp Recenter: FilmRoomMoved)
    const bool again = filmwatch::PlaceNow(pl, true);
    const filmwatch::Pose after = filmwatch::ScreenPose(head, at0);
    const float newWorld = YawDeg(after) + roomAfter;
    // The runtime's own recenter with the headset not asking (as it's put back on): placed at the next frame it asks for.
    filmwatch::Forget(pl);
    const bool idle = filmwatch::PlaceNow(pl, false);
    const bool back = filmwatch::PlaceNow(pl, true);
    Report("p4", "a recenter mid-film: placed again, straight ahead of the head in the moved room, at the next frame the headset asks for",
           first && again && Off(newWorld, 60.0f) < 0.05f && Off(oldWorld, 120.0f) < 0.05f && !idle && back,
           "the head at the world's 60 after its recenter: the screen at %.1f (the old rule: %.1f, %.0f degrees off to the side); recentered with the headset "
           "not asking: %s, then at its first frame asked for %s",
           newWorld, oldWorld, Off(oldWorld, 60.0f), idle ? "PLACED" : "not placed", back ? "placed" : "NOT");
}

// The launch report's rule before 2026-12-02: the first black reading once the level has been on 20 s.
struct OldRule {
    bool told = false;
    bool Step(bool fresh, double inFor, bool black) {
        if (!told && fresh && black && inFor >= 20.0)
            told = true;
        return told;
    }
};

void RowBlack() {
    // Uprising's opening from the level's start (05:41:01): readings once a second; the film lit to 52 s (05:41:53), then near black 15 s, then lit.
    blackwatch::State s, sFilmOff;
    OldRule old;
    double toldAt = -1.0, toldAtNoFilm = -1.0, oldAt = -1.0;
    for (int sec = 1; sec <= 90; ++sec) {
        const bool film = sec <= 52;
        const bool black = sec > 52 && sec <= 67;
        if (blackwatch::Step(s, true, sec, black, film) && toldAt < 0.0)
            toldAt = sec;
        if (blackwatch::Step(sFilmOff, true, sec, black, false) && toldAtNoFilm < 0.0)
            toldAtNoFilm = sec;
        if (old.Step(true, sec, black) && oldAt < 0.0)
            oldAt = sec;
    }
    Report("b1", "Uprising's opening: a lit film, 15 s near black, lit: never \"stays black\" (the old rule told it at 52 s)",
           toldAt < 0.0 && toldAtNoFilm < 0.0 && oldAt == 53.0, "told at %.0f s (film known), %.0f s (film not known); the old rule at %.0f s", toldAt, toldAtNoFilm,
           oldAt);
    blackwatch::State b;
    double at = -1.0;
    for (int sec = 0; sec <= 40; ++sec)
        if (blackwatch::Step(b, true, 100.0 + sec, true, false) && at < 0.0)
            at = sec;
    blackwatch::State c;
    bool cTold = false;
    for (int sec = 0; sec < 60; ++sec)
        cTold |= blackwatch::Step(c, true, sec, sec != 19 && sec != 39, false);
    Report("b2", "a truly black level: told after 20 s of black in a row; black 19 s, lit once, black 19 s: never", at == 20.0 && !cTold,
           "told %.0f s after the first black reading; broken by a lit one every 20 s: %s", at, cTold ? "told" : "never told");
    blackwatch::State d;
    bool dTold = false;
    for (int sec = 0; sec < 30; ++sec)
        dTold |= blackwatch::Step(d, true, sec, true, true);
    blackwatch::State e;
    bool eTold = false;
    for (int sec = 0; sec < 40; ++sec)
        eTold |= blackwatch::Step(e, false, sec, true, false);
    Report("b3", "a film's own dark scenes 30 s: never; readings not of this level: nothing", !dTold && !eTold, "film: %s; not fresh: %s", dTold ? "told" : "never",
           eTold ? "told" : "never");
}

}  // namespace

int main() {
    RowUprising();
    RowPlay();
    RowLoads();
    RowStrays();
    RowHoles();
    RowCounting();
    RowSlowAndLong();
    RowSoldier();
    RowRect();
    RowPose();
    RowPlacing();
    RowRecenter();
    RowBlack();
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
