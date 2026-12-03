#pragma once

// The game's films in the headset (2026-12-02, Uprising's run; docs\research\films.md). Every mission opens with a film (the interrogations, 32 s to
// over 3 minutes; Kaffarov has a second one halfway, the last mission the epilogue), played by the level's PlayVideoEntityData: the game draws it
// over its whole window with black bars at the sides (16:9 in the window's 2:1), the level not drawn meanwhile. The headset was handed that window as
// the two eyes side by side, so each eye saw a different half of the film. Now, behind weapon.txt "filmscreen 1", the film goes on a flat screen in
// the room, both eyes the same picture, where the head looked as it began.
//
// How a film is told from play, by the mod's own count of what the game draws (no memory of the game's read): in per-eye stereo every frame of the
// level puts two finished pictures onto the window, the left eye's and the right eye's (overlay.cpp counts them: an unblended draw over the whole
// window); a film's frame puts one, the film itself, and nothing else of the level. Uprising's run logged it every second (gputime's "left eye"
// stretch with no "right eye"): exactly the two plays of the 52 s film, 100 of 7,742 seconds, and not one second else in 2 h 9 min of play,
// scripted scenes, the pause menu, deaths, loads and the rat's fight; older logs the same at every mission's first film. So: one picture a frame
// for kStartMs (and kStartFrames frames) with the count in force (stereo, the eyes' views the game's split screen, the right eye drawn at the
// left, and a level on: the player's soldier there, never the menus, where the window's picture is what the mouse clicks on) starts it; the first frame with two pictures again ends it at once (the level is back), and so does no one-picture frame for kEndMs (a
// load, the black after it) or the count no longer in force. Unsure is no film: the eyes as before.
//
// Header only: tools/filmtest.cpp runs it.

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace filmwatch {

constexpr double kStartMs = 300.0;  // one picture a frame this long ...
constexpr int kStartFrames = 20;    // ... and this many frames in a row (a load's odd frame never starts one)
constexpr double kEndMs = 500.0;    // no one-picture frame this long: over

struct State {
    bool on = false;
    double runFrom = -1.0;  // the first frame of this run of one-picture frames (-1: none)
    int runFrames = 0;
    double lastOne = -1.0;  // the last one-picture frame
    double since = 0.0;     // when it started (on)
    int frames = 0;         // its one-picture frames
};

enum class Change { kNone, kStarted, kEnded };
enum class Why { kNone, kTwoPictures, kNoFilmFrames, kNotCounting };

// One frame at Present. counting: the count of pictures means something (per-eye stereo with the right eye drawn at the left); pictures: the
// frame's unblended pictures over the whole window; ms: a clock in milliseconds.
inline Change Step(State& s, bool counting, int pictures, double ms, Why* why = nullptr) {
    if (why)
        *why = Why::kNone;
    if (!counting) {
        s.runFrom = -1.0, s.runFrames = 0;
        if (s.on) {
            s.on = false;
            if (why)
                *why = Why::kNotCounting;
            return Change::kEnded;
        }
        return Change::kNone;
    }
    if (pictures == 1) {
        if (s.runFrom < 0.0)
            s.runFrom = ms, s.runFrames = 0;
        ++s.runFrames;
        s.lastOne = ms;
        if (s.on) {
            ++s.frames;
            return Change::kNone;
        }
        if (s.runFrames >= kStartFrames && ms - s.runFrom >= kStartMs) {
            s.on = true;
            s.since = s.runFrom;
            s.frames = s.runFrames;
            return Change::kStarted;
        }
        return Change::kNone;
    }
    // Two or more: the level's eyes are back; none: a load, a black stretch, or a frame the game drew nothing new.
    if (pictures >= 2) {
        s.runFrom = -1.0, s.runFrames = 0;
        if (s.on) {
            s.on = false;
            if (why)
                *why = Why::kTwoPictures;
            return Change::kEnded;
        }
        return Change::kNone;
    }
    if (s.on && s.lastOne >= 0.0 && ms - s.lastOne >= kEndMs) {
        s.on = false;
        s.runFrom = -1.0, s.runFrames = 0;
        if (why)
            *why = Why::kNoFilmFrames;
        return Change::kEnded;
    }
    if (!s.on && s.lastOne >= 0.0 && ms - s.lastOne >= kEndMs)
        s.runFrom = -1.0, s.runFrames = 0;  // a run broken by more than a moment of nothing starts again
    return Change::kNone;
}

// Where the film is in the window's picture: as the game fits a 16:9 film, as wide as the picture allows and centred, the rest black.
struct Rect {
    int x = 0, y = 0, width = 0, height = 0;
};
inline Rect FilmRect(int width, int height, double aspect = 16.0 / 9.0) {
    Rect r;
    if (width <= 0 || height <= 0 || !(aspect > 0.0))
        return r;
    if (width >= height * aspect) {
        r.height = height;
        r.width = std::min(width, static_cast<int>(std::lround(height * aspect)));
    } else {
        r.width = width;
        r.height = std::min(height, static_cast<int>(std::lround(width / aspect)));
    }
    r.x = (width - r.width) / 2;
    r.y = (height - r.height) / 2;
    return r;
}

// The screen in the room (the headset's layers' space: x right, y up, -z ahead), placed once as the film begins: kDistance in front of the head
// along where it faced (its yaw alone: a head looking down or tilted still gets an upright screen straight ahead), its middle at the head's height,
// facing the head. A quad layer of the window's whole picture, its film's part kWidth across (ScreenSize), both eyes the same picture.
constexpr float kDistance = 3.0f;  // metres
constexpr float kWidth = 3.4f;     // the film's metres across: about 59 degrees from 3 m, a big cinema screen from its middle rows
constexpr float kLeast = 0.5f, kMostDistance = 20.0f, kMostWidth = 30.0f;

struct Pose {
    float orientation[4] = {0.0f, 0.0f, 0.0f, 1.0f};  // x, y, z, w: a turn about y alone
    float position[3] = {0.0f, 0.0f, 0.0f};
};

// The head's yaw (radians, about y, 0 looking along -z, positive turning left) from its orientation (x, y, z, w).
inline float Yaw(const float* q) {
    // The head's forward, (0, 0, -1) turned, on the floor.
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float fx = -2.0f * (x * z + w * y);
    const float fz = -(1.0f - 2.0f * (x * x + y * y));
    if (fx * fx + fz * fz < 1e-8f) {
        // Looking straight down (or up): the head's top points where it faces (or away from it).
        const float ux = 2.0f * (x * y - w * z), uz = 2.0f * (y * z + w * x);
        const float fy = -2.0f * (y * z - w * x);
        const float sx = fy < 0.0f ? ux : -ux, sz = fy < 0.0f ? uz : -uz;
        return std::atan2(-sx, -sz);
    }
    return std::atan2(-fx, -fz);
}

inline Pose ScreenPose(const float* headPosition, const float* headOrientation, float distance = kDistance) {
    distance = std::clamp(distance, kLeast, kMostDistance);
    const float yaw = Yaw(headOrientation);
    Pose p;
    p.orientation[0] = 0.0f;
    p.orientation[1] = std::sin(yaw * 0.5f);
    p.orientation[2] = 0.0f;
    p.orientation[3] = std::cos(yaw * 0.5f);
    // (0, 0, -distance) turned by yaw about y.
    p.position[0] = headPosition[0] - distance * std::sin(yaw);
    p.position[1] = headPosition[1];
    p.position[2] = headPosition[2] - distance * std::cos(yaw);
    return p;
}

// The quad that shows the window's whole picture (width x height pixels) with its film's part (FilmRect) filmWidth metres across: its size in
// metres. The black beside the film stays round it (dark in the headset), and anything the game anchors to the window's edges over a film (the save
// icon at the top right) is there, not cut. False for a picture of no size.
inline bool ScreenSize(int width, int height, float filmWidth, float& across, float& tall) {
    const Rect r = FilmRect(width, height);
    if (r.width <= 0 || r.height <= 0 || !(filmWidth > 0.0f))
        return false;
    across = filmWidth * static_cast<float>(width) / static_cast<float>(r.width);
    tall = across * static_cast<float>(height) / static_cast<float>(width);
    return true;
}

// How wide the screen looks from where it was placed, degrees.
inline float WidthDegrees(float distance, float width) {
    return 2.0f * std::atan(0.5f * width / std::max(distance, 0.01f)) * 57.2957795f;
}

// When the screen's place is taken (xr_runtime.cpp PlaceFilmScreen): only from the head as located for the very frame it is taken in, the headset
// asking for that frame and the frame not worked headless. A film that begins with the headset not asking (taken off, asleep) or with its frames
// worked headless (weapon.txt "forceheadless 1") gets its place at the first frame of it the headset asks for; a recenter has it taken again, then
// straight ahead of the head in the moved room. (The review of 2026-12-02: placed as the film began from the eyes as last located, which can be
// minutes old and face anywhere, behind the player too, the screen stayed there for the whole film; and a recenter kept its numbers, so the room's
// turn carried it as far again off to the side.) Header only: tools/filmtest.cpp p3 and p4 run it.
struct Placing {
    bool placed = false;  // this film's place taken
};
// A film begins or ends, or the room's space was recentered: the place is to be taken afresh.
inline void Forget(Placing& p) {
    p.placed = false;
}
// This frame: true when the screen is to be placed now, from the head located for this frame (locatedNow); false when it keeps the place it has, or
// has none yet and can't have one this frame.
inline bool PlaceNow(Placing& p, bool locatedNow) {
    if (p.placed || !locatedNow)
        return false;
    p.placed = true;
    return true;
}

}  // namespace filmwatch
