// The left stick's walk while the look angles aren't written (src/walkturn.h, as xr_runtime.cpp feeds input::SetMoveTurn by it), replayed frame by frame
// at 72 Hz through the two logs' gaps after Semper Fidelis's climb-out scene, without the game.
//
// A player's report (release 0.1.18, a Meta Quest 3 through VDXR with Touch controllers, Semper Fidelis): "i can only move forward in the mission by
// turning sideways and using the joystick and pressing left to right ... only by standing sideways can i move". His log: the look angles found at
// 15:28:32 (by the pitch alone, 0 degrees off), the climb-out prompt at 15:30:26 and the scripted scenes after it, "the look angles forgotten (a
// cutscene)" at 15:31:32, mouse aim "from the picture's turn" at 15:31:34.955, then 1 min 45 s of searches whose candidates kept their nudge and the
// camera didn't follow, until "found again by the address that proved itself last, at once" at 15:33:19.881. While the look isn't written the walk went
// by the yaw the mod meant the game to face (mouse aim's, or the yaw the view holds); his game faced about 90 degrees from it, and he walked sideways.
// The owner's log of the same stretch (build\logs\bf3vr_1203owner_playthrough_0324.log, SteamVR, the Steam Frame): forgotten at 02:59:48.930, the scene
// over at 03:00:11.689, another 03:00:25.333 to 03:00:27.576, mouse aim from the picture's turn at 03:00:27.617, the view recentred at 03:00:28.703, the
// stick turning him 96 and 70 degrees, found again at 03:00:35.454; his game followed mouse aim (the weapon camera's yaw in the log goes where it steers).
//
// The model (the mod's side as xr_runtime.cpp runs it: the picture's body, the held yaw, mouse aim's yaw and its centring, the look written from the
// body when found; the game's side: its facing, the weapon camera it writes, a frame behind, following mouse aim half the gap a frame or not at all):
//   w1  walkturn::Turn alone: the look written is the old turn bit for bit; without it the game's facing against the picture's body; the old turn where
//       the facing or the body isn't known or isn't finite
//   w2  the player's timeline, his game not following mouse aim (about 90 degrees from its yaw, as he walked): across the gap every frame's walk within
//       3 degrees of where his head looks with the new rule; the old rule's walk as he had it (about 90 off)
//   w3  the owner's timeline, his game following mouse aim, his stick turns and the recentre, the game taking the walk a frame after the camera the turn
//       was made against: the new rule's walk off the head's line by no more than that frame's turn of the camera, under a degree on average, never
//       further than the old rule's
//   w4  the look written (before the scenes and after the find, both timelines): the new turn equal to the old one in every frame (the owner's walk
//       as it was)
//   w5  a scripted moment and a scene (no look yaw): the new turn equal to the old in every frame (the game's facing used in mouse aim's gap only)
//   w6  the wiring, read from src (the build folder's own sources, else the working folder's): xr_runtime.cpp's walk by walkturn::Turn, written from
//       aim::LookWritten or the seat, the game's facing from camera::GameWeaponAngles only while not written; aim.cpp's LookWritten (mouse aim's yaw
//       is not written)
//   w7  the look found again, said (aim.cpp): each quick try's answer counted for its address, said every 3 s and at its proof, never across a
//       loss; the tries' rules as they were (only the log changed)
// Usage: walkgaptest   (the exit code is the number of failed checks)

#include <windows.h>

#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "../src/walkturn.h"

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

constexpr float kPi = 3.14159265358979f;
constexpr float kDeg = 57.29578f;
constexpr double kFrameMs = 1000.0 / 72.0;

// A clock time of a log (hh:mm:ss.mmm) in milliseconds of the day.
constexpr uint64_t At(int h, int m, int s, int ms) {
    return ((static_cast<uint64_t>(h) * 60 + m) * 60 + s) * 1000 + ms;
}

// ---- w1 ----
void RowsTurn() {
    walkturn::Frame f;
    f.head = 0.4f, f.look = true, f.written = true, f.hand = -0.3f, f.held = 1.1f, f.haveBody = true, f.body = 2.0f, f.haveGame = true, f.game = -1.0f;
    const bool written = walkturn::Turn(f) == walkturn::Before(f) && walkturn::Before(f) == std::remainder(0.4f - -0.3f, walkturn::kTwoPi);
    f.written = false;
    const float byGame = walkturn::Turn(f);
    const bool game = std::fabs(byGame - std::remainder(0.4f - (2.0f - -1.0f), walkturn::kTwoPi)) < 1e-6f &&
                      walkturn::Apart(walkturn::WalkLine(f.game, byGame), walkturn::HeadLine(f.body, f.head)) < 1e-5f;
    walkturn::Frame g = f;
    g.haveGame = false;
    walkturn::Frame h = f;
    h.haveBody = false;
    walkturn::Frame n = f;
    n.game = std::nanf("");
    walkturn::Frame m = f;
    m.look = false;  // (no look yaw, a scripted moment or a scene: the held one, as before, even with the game's facing read)
    m.haveGame = true;
    const bool fallback = walkturn::Turn(g) == walkturn::Before(g) && walkturn::Turn(h) == walkturn::Before(h) && walkturn::Turn(n) == walkturn::Before(n) &&
                          walkturn::Turn(m) == std::remainder(0.4f - 1.1f, walkturn::kTwoPi);
    // Mouse aim's game facing its yaw exactly (body - hand): the new turn is the old one.
    walkturn::Frame k = f;
    k.game = k.body - k.hand;  // (the hand's line in BF3's yaw: the body less the hand's OpenXR yaw)
    const bool same = std::fabs(walkturn::Turn(k) - walkturn::Before(k)) < 1e-5f;
    Report("w1", "walkturn::Turn: written = the old turn bit for bit; not written = head - (body - game facing); the old turn without the facing, the body or a "
                 "finite yaw; the game facing mouse aim's yaw = the old turn",
           written && game && fallback && same, "written %d, by the game %d (%.4f), fallbacks %d, mouse aim followed %d", written, game, byGame, fallback, same);
}

// ---- The replay ----
// One gap's timeline: what the mod does at each time, and whether the game follows mouse aim.
struct Timeline {
    const char* name;
    uint64_t from, to;           // the replay
    uint64_t foundAt;            // the look angles found (written from here), 0 none before
    uint64_t scriptedFrom;       // a scripted moment (the game turns the look itself), 0 none
    struct Span {
        uint64_t from, to;
    };
    std::vector<Span> scenes;    // cutscenes (the look forgotten at each start; mouse aim from the picture's turn at each end)
    std::vector<uint64_t> recentres;  // the view recentred: mouse aim centred again on the game's camera
    uint64_t foundAgainAt;       // found again (written from the body)
    struct Turn {
        uint64_t from, to;
        float degrees;  // the stick's turn over the span, the game's way (right positive), as the log's "Turn (the game's camera)" nets
    };
    std::vector<Turn> turns;
    bool gameFollowsMouse;        // the game turns to mouse aim's yaw (half the gap a frame), or not at all
    float sceneLeavesFacing;      // the game's facing at a scene's end less mouse aim's first yaw (radians; the report's player: about 90 degrees)
};

struct Result {
    // The gap: mouse aim steering (frames after each scene's end until found again).
    int gapFrames = 0;
    float gapWorstNew = 0.0f, gapWorstOld = 0.0f, gapMeanNew = 0.0f, gapMeanOld = 0.0f;
    float gapNewOverOld = 0.0f;  // the most the new rule's walk was further off than the old's (degrees)
    float gapCameraStep = 0.0f;  // the most the game's camera turned in a frame in the gap (degrees)
    float gapNewOverStep = 0.0f; // the most the new rule's walk was off by more than that frame's turn of the camera (degrees)
    // The look written.
    int writtenFrames = 0, writtenDiffer = 0;
    // A scripted moment (follow mode, the game's camera shown).
    int scriptedFrames = 0, scriptedDiffer = 0, sceneFrames = 0, sceneDiffer = 0;
    float scriptedWorstNew = 0.0f, scriptedWorstOld = 0.0f;
};

bool InSpan(const std::vector<Timeline::Span>& spans, uint64_t t) {
    for (const auto& s : spans)
        if (t >= s.from && t < s.to)
            return true;
    return false;
}

Result Replay(const Timeline& tl) {
    Result r;
    enum Mode { kNone, kWritten, kScripted, kScene, kMouse };
    // The mod's side (xr_runtime.cpp's statics, aim.cpp's mouse aim and written base).
    float body = 0.0f, held = 0.0f;
    bool haveBody = false;
    int viewMode = -1;  // 0 look, 1 follow
    float mouseBase = 0.0f, mouseTurned = 0.0f, writtenBase = 0.0f, writtenTurned = 0.0f;
    bool mouseHave = false, recentre = false;
    // The latest picture (camera::ShownTurn: the camera's yaw as built, the yaw taken out), from the frame before.
    bool shown = false;
    float shownCamera = 0.0f, shownTaken = 0.0f;
    // The game's side: its facing (BF3's yaw), the weapon camera it wrote last (a frame behind), a scene's camera.
    float facing = 0.35f, camera = 0.35f;
    float sceneCamera = 0.0f, sceneYaw = 0.0f;
    bool sceneLatched = false;
    Mode was = kNone;
    double gapSumNew = 0.0, gapSumOld = 0.0;
    for (double ms = static_cast<double>(tl.from); ms < static_cast<double>(tl.to); ms += kFrameMs) {
        const uint64_t t = static_cast<uint64_t>(ms);
        const float s = static_cast<float>((ms - tl.from) / 1000.0);
        // The head sweeping about and the gun near its line (OpenXR's yaws).
        const float head = 0.45f * std::sin(2 * kPi * 0.13f * s) + 0.2f * std::sin(2 * kPi * 0.41f * s + 1.0f);
        const float hand = head + 0.18f * std::sin(2 * kPi * 0.29f * s + 0.4f);
        // The stick's turn this frame (OpenXR's way, left positive: the log's right turns go in negated).
        float stick = 0.0f;
        for (const auto& turn : tl.turns)
            if (t >= turn.from && t < turn.to)
                stick -= turn.degrees / kDeg * static_cast<float>(kFrameMs / static_cast<double>(turn.to - turn.from));
        Mode mode = kNone;
        if (InSpan(tl.scenes, t))
            mode = kScene;
        else if (tl.foundAgainAt && t >= tl.foundAgainAt)
            mode = kWritten;
        else if (tl.scriptedFrom && t >= tl.scriptedFrom && (tl.scenes.empty() || t < tl.scenes.front().from))
            mode = kScripted;
        else if (!tl.scenes.empty() && t >= tl.scenes.front().to)
            mode = kMouse;
        else if (tl.foundAt && t >= tl.foundAt)
            mode = kWritten;
        else
            mode = kMouse;
        for (const uint64_t at : tl.recentres)
            if (at >= static_cast<uint64_t>(ms - kFrameMs) && at < t + 1)
                recentre = true;
        // aim.cpp: a scene forgets the look and mouse aim's centring; found (again): the yaw written from the body.
        if (mode == kScene && was != kScene)
            mouseHave = false, sceneLatched = false;
        if (mode == kWritten && was != kWritten) {
            writtenBase = haveBody ? body - 0.0f /* no vehicle's turn: "0 degrees off" */ : facing + hand;
            writtenTurned = 0.0f;
        }
        bool look = false;
        float lookYaw = 0.0f;
        if (mode == kWritten) {
            writtenTurned += stick;
            lookYaw = writtenBase - (hand + writtenTurned);  // aim.cpp: base + sign * (hand + turned), sign -1
            look = true;
        } else if (mode == kMouse) {
            if (!mouseHave || recentre) {
                // From the picture's body, or after a recentre from the game's camera (MouseAim's centring).
                mouseBase = haveBody && !recentre ? body : camera + hand;
                mouseTurned = 0.0f;
                mouseHave = true;
                recentre = false;
            }
            mouseTurned += stick;
            lookYaw = mouseBase - (hand + mouseTurned);
            look = true;
        }
        // xr_runtime.cpp: the follow mode's body from the latest picture, the look's from the yaw and the hand.
        if (viewMode == 1 && shown)
            body = shownCamera + held, haveBody = true;
        if (look) {
            body = std::remainder(lookYaw + hand, 2 * kPi);
            viewMode = 0;
        } else {
            if (viewMode != 1)
                held = mode == kScripted || !shown || viewMode < 0 ? hand : shownTaken;
            if (mode == kScene && shown)
                held = shownTaken;
            if (shown)
                body = std::remainder(shownCamera + held, 2 * kPi);
            viewMode = 1;
        }
        haveBody = haveBody || look || shown;
        // The walk (walkturn.h), against the game's facing as it is when it walks.
        walkturn::Frame f;
        f.head = head;
        f.look = look;
        f.written = mode == kWritten;
        f.hand = hand;
        f.held = held;
        f.haveBody = haveBody && (look || shown);
        f.body = body;
        f.haveGame = !f.written;  // (the weapon camera written each frame; a scene's too)
        f.game = camera;
        const float turnNew = walkturn::Turn(f), turnOld = walkturn::Before(f);
        const float headLine = walkturn::HeadLine(body, head);
        // The game this frame: what it faces, then the camera it writes (read by the next frame), the picture's camera and what was taken out.
        const float before = facing;
        if (mode == kWritten) {
            facing = lookYaw;
        } else if (mode == kMouse) {
            if (tl.gameFollowsMouse)
                facing += 0.5f * std::remainder(lookYaw - facing, 2 * kPi);
        } else if (mode == kScripted) {
            facing += 0.004f;  // the game turning the look itself (the log's "moved the look yaw itself")
        } else if (mode == kScene) {
            sceneCamera = facing + 0.3f * std::sin(s);  // the scene's own camera
            if (!sceneLatched) {
                sceneYaw = head;  // sceneview.h: its straight ahead where the head faces as it begins
                sceneLatched = true;
            }
        }
        // A scene's end: the facing it leaves the soldier (the report's player: about 90 degrees from where mouse aim will steer).
        if (mode == kScene) {
            for (const auto& sc : tl.scenes)
                if (t < sc.to && static_cast<uint64_t>(ms + kFrameMs) >= sc.to)
                    facing = std::remainder(sceneCamera + sceneYaw - hand + tl.sceneLeavesFacing, 2 * kPi);  // mouse aim's first yaw, plus the offset
        }
        const float cameraStep = walkturn::Apart(facing, before) * kDeg;
        // The game takes the walk at its facing after this frame's turn (the stick's turn above was made against the camera of the frame before).
        const float offNew = walkturn::Apart(walkturn::WalkLine(facing, turnNew), headLine) * kDeg;
        const float offOld = walkturn::Apart(walkturn::WalkLine(facing, turnOld), headLine) * kDeg;
        camera = facing;
        if (mode == kScene) {
            shown = true, shownCamera = sceneCamera, shownTaken = sceneYaw;
        } else if (look) {
            shown = true, shownCamera = camera, shownTaken = hand - (camera - lookYaw);  // ViewTurnLocal with a look yaw: lookSign -1
        } else {
            shown = true, shownCamera = camera, shownTaken = held;
        }
        // The counts.
        if (mode == kWritten) {
            ++r.writtenFrames;
            r.writtenDiffer += turnNew != turnOld;
        } else if (mode == kMouse && !tl.scenes.empty() && t >= tl.scenes.front().to) {
            ++r.gapFrames;
            r.gapWorstNew = std::max(r.gapWorstNew, offNew), r.gapWorstOld = std::max(r.gapWorstOld, offOld);
            gapSumNew += offNew, gapSumOld += offOld;
            r.gapNewOverOld = std::max(r.gapNewOverOld, offNew - offOld);
            r.gapCameraStep = std::max(r.gapCameraStep, cameraStep);
            r.gapNewOverStep = std::max(r.gapNewOverStep, offNew - cameraStep);
        } else if (mode == kScripted) {
            ++r.scriptedFrames;
            r.scriptedDiffer += turnNew != turnOld;
            r.scriptedWorstNew = std::max(r.scriptedWorstNew, offNew), r.scriptedWorstOld = std::max(r.scriptedWorstOld, offOld);
        }
        if (!look && mode != kScripted) {
            ++r.sceneFrames;
            r.sceneDiffer += turnNew != turnOld;
        }
        was = mode;
    }
    if (r.gapFrames)
        r.gapMeanNew = static_cast<float>(gapSumNew / r.gapFrames), r.gapMeanOld = static_cast<float>(gapSumOld / r.gapFrames);
    return r;
}

// The player's log (release 0.1.18, VDXR): found 15:28:32, the climb-out prompt 15:30:26 and its scripted moments, the cutscene 15:31:32 to
// 15:31:34.955, the gap to 15:33:19.881 (his game not following mouse aim, about 90 degrees from it), found again by the address that proved itself last.
Timeline Player() {
    Timeline tl;
    tl.name = "the player's";
    tl.from = At(15, 28, 20, 0), tl.to = At(15, 33, 40, 0);
    tl.foundAt = At(15, 28, 32, 0);
    tl.scriptedFrom = At(15, 30, 26, 0);
    tl.scenes = {{At(15, 31, 32, 0), At(15, 31, 34, 955)}};
    tl.foundAgainAt = At(15, 33, 19, 881);
    tl.turns = {{At(15, 32, 10, 0), At(15, 32, 11, 0), 45.0f}, {At(15, 32, 40, 0), At(15, 32, 41, 500), -60.0f}};  // (his own turns, made up: the log has none)
    tl.gameFollowsMouse = false;
    tl.sceneLeavesFacing = 90.0f / kDeg;
    return tl;
}

// The owner's log (bf3vr_1203owner_playthrough_0324.log): forgotten 02:59:48.930, the scene over 03:00:11.689, another 03:00:25.333-03:00:27.576,
// recentred 03:00:28.703, his stick turns (the log's "Turn (the game's camera)": +96.2 degrees in the second to 03:00:29.667, +67.7 to 03:00:30.655),
// found again 03:00:35.454; his game following mouse aim.
Timeline Owner() {
    Timeline tl;
    tl.name = "the owner's";
    tl.from = At(2, 59, 40, 0), tl.to = At(3, 0, 45, 0);
    tl.foundAt = At(2, 59, 42, 304);
    tl.scenes = {{At(2, 59, 48, 930), At(3, 0, 11, 689)}, {At(3, 0, 25, 333), At(3, 0, 27, 576)}};
    tl.recentres = {At(3, 0, 28, 703)};
    tl.foundAgainAt = At(3, 0, 35, 454);
    tl.turns = {{At(3, 0, 28, 667), At(3, 0, 29, 667), 96.2f}, {At(3, 0, 29, 667), At(3, 0, 30, 655), 67.7f}};
    tl.gameFollowsMouse = true;
    tl.sceneLeavesFacing = 25.0f / kDeg;  // (where the scene left him: mouse aim turns him there)
    return tl;
}

void RowsReplays() {
    const Result p = Replay(Player());
    Report("w2", "the player's timeline (his game 90 degrees from mouse aim's yaw, not following it): across the 1 min 45 s gap every frame's walk within 3 "
                 "degrees of where the head looks; the old rule's walk about 90 off",
           p.gapFrames > 7000 && p.gapWorstNew <= 3.0f && p.gapMeanOld > 45.0f,
           "%d frames in the gap; new: worst %.2f, mean %.2f degrees; old: worst %.1f, mean %.1f", p.gapFrames, p.gapWorstNew, p.gapMeanNew, p.gapWorstOld,
           p.gapMeanOld);
    const Result o = Replay(Owner());
    Report("w3", "the owner's timeline (his game following mouse aim, his stick turns, the recentre; the game taking the walk a frame after the camera the "
                 "turn was made against): the new rule's walk off the head's line by no more than that frame's turn of the camera, under a degree on "
                 "average, never further than the old rule's",
           o.gapFrames > 1500 && o.gapNewOverStep <= 0.05f && o.gapMeanNew <= 1.0f && o.gapNewOverOld <= 0.05f,
           "%d frames; new: worst %.2f (past the frame's camera turn %.3f), mean %.2f; old: worst %.2f, mean %.2f; the new over the old at most %.3f; the "
           "camera's biggest frame %.2f degrees",
           o.gapFrames, o.gapWorstNew, o.gapNewOverStep, o.gapMeanNew, o.gapWorstOld, o.gapMeanOld, o.gapNewOverOld, o.gapCameraStep);
    Report("w4", "the look written (both timelines, before the scenes and after the find): the new turn equal to the old in every frame",
           p.writtenFrames > 9000 && o.writtenFrames > 1000 && p.writtenDiffer == 0 && o.writtenDiffer == 0,
           "the player's %d frames (%d differ), the owner's %d (%d differ)", p.writtenFrames, p.writtenDiffer, o.writtenFrames, o.writtenDiffer);
    Report("w5", "a scripted moment and a scene (no look yaw): the new turn equal to the old in every frame, the game's facing read or not",
           p.scriptedFrames > 4000 && p.scriptedDiffer == 0 && p.sceneDiffer == 0 && o.sceneFrames > 1000 && o.sceneDiffer == 0,
           "the player's scripted %d frames (%d differ), scenes %d (%d differ); the owner's scenes %d (%d differ); old worst off the head %.3f degrees",
           p.scriptedFrames, p.scriptedDiffer, p.sceneFrames, p.sceneDiffer, o.sceneFrames, o.sceneDiffer, p.scriptedWorstOld);
}

// ---- w6: the wiring ----
bool SlurpFile(const std::string& path, std::string& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    out.clear();
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        out.append(buffer, n);
    std::fclose(f);
    std::string clean;
    clean.reserve(out.size());
    for (char c : out)
        if (c != '\r')
            clean += c;
    out.swap(clean);
    return true;
}
// The source tree this program was built from (its build folder's parent), else the working folder's.
bool SlurpSource(const char* relative, std::string& out) {
    char self[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::string dir(self, n);
        const size_t exe = dir.find_last_of("\\/");
        if (exe != std::string::npos) {
            dir.resize(exe);
            const size_t up = dir.find_last_of("\\/");
            if (up != std::string::npos && SlurpFile(dir.substr(0, up + 1) + relative, out))
                return true;
        }
    }
    return SlurpFile(relative, out);
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}

void RowsWiring() {
    std::string runtime, aim;
    if (!SlurpSource("src\\xr_runtime.cpp", runtime) || !SlurpSource("src\\aim.cpp", aim)) {
        std::printf("w6   SKIP  the sources not found beside the build folder nor in the working folder\n");
        return;
    }
    const bool walk = Has(runtime, "walk.written = look && (seatView.on || aim::LookWritten());") &&
                      Has(runtime, "walk.haveGame = !walk.written && camera::GameWeaponAngles(walk.game, gamePitch);") &&
                      Has(runtime, "walk.haveBody = s_haveBody && (look || shown);") && Has(runtime, "walk.hand = s_facingYaw;") &&
                      Has(runtime, "walk.held = s_heldYaw;") && Has(runtime, "const float walkTurn = walkturn::Turn(walk);\n            input::SetMoveTurn(walkTurn);") &&
                      !Has(runtime, "input::SetMoveTurn(std::remainder(headYaw - (look ? s_facingYaw : s_heldYaw), 2 * kPi));");
    const bool written = Has(aim, "bool LookWritten() {\n    return g_haveTarget && !g_targetIsMouse;\n}") && Has(aim, "    g_haveTarget = true;\n    g_targetIsMouse = true;") &&
                         Has(aim, "    g_haveTarget = true;\n    g_targetIsMouse = false;");
    Report("w6", "the wiring: xr_runtime.cpp's walk by walkturn::Turn (written from aim::LookWritten or the seat, the game's facing from its weapon camera only "
                 "while not written); aim.cpp's LookWritten false for mouse aim's yaw",
           walk && written, "xr_runtime.cpp %d, aim.cpp %d", walk, written);
}

// ---- w7: the look found again, said (aim.cpp's quick tries) ----
// Each quick try's answer counted for its address and said every 3 s and at its proof, the counts never running across a loss; and the rules the tries
// go by as they were (only the log changed): 400 ms tries for 15 s, a known address nudged only with its pitch within 0.01 of the camera's, strikes after 5,
// no proof within 300 ms of firing.
void RowsQuickSaid() {
    std::string aim, rules;
    if (!SlurpSource("src\\aim.cpp", aim) || !SlurpSource("src\\aimrules.h", rules)) {
        std::printf("w7   SKIP  the sources not found beside the build folder nor in the working folder\n");
        return;
    }
    const bool said = Has(aim, "                }\n                SayQuickTry(tries[n], route, answer, apart);\n                if (route) {") &&
                      Has(aim, "if (answer != aimrules::Answer::kYes && now - said->since < kQuickSaidEvery)\n        return;") &&
                      Has(aim, "if (said->at != at || said->since < lost) {") && Has(aim, "constexpr ULONGLONG kQuickSaidEvery = 3000;");
    const bool rules0 = Has(aim, "constexpr ULONGLONG kQuickAgain = 400, kQuickFor = 15000;") &&
                        Has(aim, "if (apart < 0.01f) {\n                        switch (Proves(tries[n], true, true, &offset)) {") &&
                        Has(rules, "constexpr int kStrikes = 5;") && Has(rules, "constexpr float kLikelyPitch = 0.05f;") &&
                        Has(rules, "constexpr uint64_t kProofAfterFire = 300;");
    Report("w7", "the look found again, said: each quick try's answer counted for its address, said every 3 s and at its proof, never across a loss; the "
                 "tries' rules as they were (400 ms for 15 s, the pitch within 0.01, 5 strikes, 300 ms after firing)",
           said && rules0, "the log %d, the rules %d", said, rules0);
}

}  // namespace

int main() {
    RowsTurn();
    RowsReplays();
    RowsWiring();
    RowsQuickSaid();
    std::printf("%d of %d checks passed\n", g_counted - g_failed, g_counted);
    return g_failed;
}
