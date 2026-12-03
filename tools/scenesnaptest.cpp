// The hand-over after a scripted moment, frame by frame, without the game (src/aimrules.h CalmStep with its snap, src/gameleft.h's raise after a scene,
// src/emptyhands.h; weapon.txt "scenesnap", on by default).
//
// The owner after playing Semper Fidelis and Operation Swordbreaker in the headset (2026-12-03 02:57-03:24, main d55fa58; his log
// build\logs\bf3vr_1203owner_playthrough_0324.log): "Like defusing the bomb, right? You see like the gun, like your gun slowly lift up ... if there's a
// way that's not shown and it immediately just shows your free arms with the gun, that would be a lot better than seeing like the scripted hands after
// the animation's finished"; a minute later: "make sure that doesn't happen for any of the animations ... I want it to be snappy, like as quick as a
// snap ... once the whatever animation you're going through is over, like I want my arms back immediately". His log: after every one of 15 scene ends
// "Bare hands: allowed" came 503-529 ms after "Views: the game draws from its scripted camera no more" (the game's own arms raising its gun all that
// while: "Hands: the game raises the M4A1 after its scene"), and after each of two scripted turns 3.0 s after the game left the look alone.
//
//   r1  the old rule (scenesnap 0) gives the log's 17 "Bare hands: allowed" times within two frames, from the log's own scenes and scripted turns
//   r2  scenesnap 1: after every scene the gate opens in the frame the scene's end is known, so the next picture is the player's own hands: no picture of
//       the game's arms past the boundary one (drawn before its Present tells the scene is over); the old rule's count beside
//   r3  scenesnap 1 after a scripted turn: open the frame the game's turn is over (the aim's own 1.5 s of quiet), not 3 s after it
//   r4  a fist fight (input::QteFightLive): its turns 0.7 s apart keep the game's arms through the gaps (the old 3 s), the hands back the frame the
//       fight is over, never later than the old rule
//   r5  never open in a frame with a scene's flag or a scripted turn up, either rule, all through the log's 26.5 minutes
//   r6  frame by frame, a scene's end with the gun raised by the game (the breach, 03:20:33.967; the hands read the flag a frame late, the raise 0.5 s
//       from the scene's first picture without its camera): the arms, the left glove and the gun in each of the first 10 pictures after it, both rules
//   r7  empty hands (a gloved level, the knife up, no gun: Uprising's bazaar door, 2026-12-02): back two pictures after the scene's end (the hands' frame
//       reads the flags a frame late), was 38
//   r8  the wiring, read from src (the build folder's own sources, else the working folder's): xr_runtime.cpp's gate with the snap and the fight, the
//       burst at a scene's end before the picture is saved; skin.cpp's words (scenesnap on with no line, sceneburst off) and every bare draw behind the
//       gate; hands.cpp's empty hands by the gate and the raise not followed
//   r9  (the review, 2026-12-03) a fight's scene camera ending with the fight still live: the snap waits for the fight, opens the frame it ends
//   r10 (the review) one-picture dips in a scene's own evidence: the gate stays shut; so every real end costs one confirming picture (r2, r6, r7
//       count it: one picture of the game's arms past the boundary one, two for empty hands)
// Usage: scenesnaptest   (the exit code is the number of failed checks)

#include <windows.h>

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/aimrules.h"
#include "../src/emptyhands.h"
#include "../src/gameleft.h"
#include "../src/slotkeys.h"
#include "../src/weaponwords.h"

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

// A clock time of the owner's log (hh:mm:ss.mmm) in milliseconds of the day.
constexpr uint64_t At(int h, int m, int s, int ms) {
    return ((static_cast<uint64_t>(h) * 60 + m) * 60 + s) * 1000 + ms;
}
constexpr double kFrameMs = 1000.0 / 72.0;
constexpr int kRaiseFrames = 36;  // the game's raise after a scene: 0.49-0.51 s in the owner's play of 2026-12-02 (gameleft.h)

struct Span {
    uint64_t from, to;
};
// The scene's flag up (xr_runtime.cpp's g_cutscene), from the log's "Views: the game draws from a scripted camera" (or "without the head's turn") to its
// "no more" (or "again"). Two pairs end a level, the next scene (its load) 0.19 and 0.27 s later.
const Span kScenes[] = {
    {At(2, 58, 32, 405), At(2, 58, 44, 522)},  {At(2, 59, 23, 669), At(2, 59, 27, 793)},  {At(2, 59, 30, 18), At(2, 59, 41, 262)},
    {At(2, 59, 48, 930), At(3, 0, 11, 689)},   {At(3, 0, 25, 333), At(3, 0, 27, 576)},    {At(3, 0, 38, 760), At(3, 0, 41, 650)},
    {At(3, 1, 22, 418), At(3, 1, 36, 17)},     {At(3, 1, 36, 205), At(3, 1, 49, 26)},     {At(3, 2, 3, 768), At(3, 3, 4, 450)},
    {At(3, 6, 1, 188), At(3, 6, 18, 893)},     {At(3, 11, 31, 352), At(3, 11, 38, 702)},  {At(3, 11, 38, 968), At(3, 11, 47, 175)},
    {At(3, 20, 32, 92), At(3, 20, 33, 967)},   {At(3, 20, 55, 592), At(3, 20, 58, 864)},  {At(3, 21, 3, 70), At(3, 21, 41, 772)},
    {At(3, 23, 58, 351), At(3, 24, 2, 557)},   {At(3, 24, 27, 393), At(3, 24, 40, 203)},
};
// The scene ends followed by a level's load (no "Bare hands: allowed" between: the load's own scene 0.19 and 0.27 s on).
const uint64_t kLevelEnds[] = {At(3, 1, 36, 17), At(3, 11, 38, 702)};
// Scripted turns (aim::Scripted): from "Aim: the game turned the look yaw itself" to "the game left the look yaw alone for 1.5 s", or to the scene that
// began just after it (aim::Forget ends a scripted moment as a scene begins).
const Span kTurns[] = {
    {At(3, 2, 3, 573), At(3, 2, 3, 768)},
    {At(3, 15, 27, 116), At(3, 15, 28, 617)},
    {At(3, 16, 11, 597), At(3, 16, 13, 105)},
    {At(3, 20, 32, 77), At(3, 20, 32, 92)},
};
// The log's "Bare hands: allowed" (the gate opening) from 02:58:00 on.
const uint64_t kAllowed[] = {
    At(2, 58, 45, 36),  At(2, 59, 28, 296), At(2, 59, 41, 776), At(3, 0, 12, 205),  At(3, 0, 28, 105),  At(3, 0, 42, 164),
    At(3, 1, 49, 535),  At(3, 3, 4, 953),   At(3, 6, 19, 407),  At(3, 11, 47, 686), At(3, 15, 31, 633), At(3, 16, 16, 114),
    At(3, 20, 34, 482), At(3, 20, 59, 380), At(3, 21, 42, 286), At(3, 24, 3, 73),   At(3, 24, 40, 726),
};
constexpr uint64_t kFrom = At(2, 58, 0, 0), kTo = At(3, 24, 45, 0);

bool In(const Span* spans, size_t n, uint64_t ms) {
    for (size_t i = 0; i < n; ++i)
        if (ms >= spans[i].from && ms < spans[i].to)
            return true;
    return false;
}
bool SceneAt(uint64_t ms) {
    return In(kScenes, sizeof(kScenes) / sizeof(kScenes[0]), ms);
}
bool TurnAt(uint64_t ms) {
    return In(kTurns, sizeof(kTurns) / sizeof(kTurns[0]), ms);
}
// The frames (the Presents), 72 a second over the log's stretch: each one's time.
std::vector<uint64_t> Frames(uint64_t from, uint64_t to) {
    std::vector<uint64_t> f;
    for (double t = static_cast<double>(from); t < static_cast<double>(to); t += kFrameMs)
        f.push_back(static_cast<uint64_t>(t));
    return f;
}
// The gate at each frame (as xr_runtime.cpp runs it at that Present; it rules the next picture's arms), through the log's stretch.
std::vector<bool> Gate(const std::vector<uint64_t>& frames, bool snap) {
    aimrules::CalmGate g;
    std::vector<bool> open(frames.size());
    for (size_t k = 0; k < frames.size(); ++k)
        open[k] = aimrules::CalmStep(g, SceneAt(frames[k]), TurnAt(frames[k]), frames[k], snap, false);
    return open;
}
// The first frame at or after ms.
size_t FrameAt(const std::vector<uint64_t>& frames, uint64_t ms) {
    for (size_t k = 0; k < frames.size(); ++k)
        if (frames[k] >= ms)
            return k;
    return frames.size();
}
// Pictures drawn with the game's arms after the boundary picture of a moment ending at frame e (pictures e+1 on, each ruled by the gate at the frame
// before it), till the gate opens; and the ms from the moment's end to the opening.
int GameArmsAfter(const std::vector<uint64_t>& frames, const std::vector<bool>& open, size_t e, uint64_t endMs, uint64_t* openMs) {
    int n = 0;
    for (size_t k = e; k < frames.size(); ++k) {
        if (open[k]) {
            if (openMs)
                *openMs = frames[k] - endMs;
            return n;
        }
        ++n;  // (picture k+1 ruled by a closed gate)
    }
    return n;
}

// ---- r1-r3, r5: the owner's play replayed ----
void RowsReplay() {
    const std::vector<uint64_t> frames = Frames(kFrom, kTo);
    const std::vector<bool> oldOpen = Gate(frames, false), snapOpen = Gate(frames, true);
    {
        std::vector<uint64_t> opened;
        for (size_t k = 1; k < frames.size(); ++k)
            if (oldOpen[k] && !oldOpen[k - 1] && frames[k] >= kFrom + 5000)
                opened.push_back(frames[k]);
        int matched = 0;
        uint64_t worst = 0;
        for (uint64_t want : kAllowed)
            for (uint64_t got : opened)
                if (got + 30 >= want && got <= want + 30) {
                    ++matched;
                    worst = std::max<uint64_t>(worst, got > want ? got - want : want - got);
                    break;
                }
        Report("r1", "scenesnap 0 (as before): the log's 17 \"Bare hands: allowed\" from its own scenes and scripted turns, within two frames (0.5 s after "
                     "each scene, 3 s after each turn, none between a level's end and its load)",
               matched == 17 && opened.size() == 17, "%d of 17 matched, %zu openings in the replay, the worst %llu ms off", matched, opened.size(),
               static_cast<unsigned long long>(worst));
    }
    {
        int oldPictures = 0, snapPictures = 0, snapWorst = 0, scenes = 0;
        uint64_t snapOpenWorst = 0, oldOpenLeast = ~0ull, oldOpenMost = 0;
        for (const Span& s : kScenes) {
            bool levelEnd = false;
            for (uint64_t l : kLevelEnds)
                levelEnd = levelEnd || l == s.to;
            if (levelEnd)
                continue;  // (a load follows: no arms to hand back)
            const size_t e = FrameAt(frames, s.to);
            uint64_t oldMs = 0, snapMs = 0;
            const int o = GameArmsAfter(frames, oldOpen, e, s.to, &oldMs), n = GameArmsAfter(frames, snapOpen, e, s.to, &snapMs);
            oldPictures += o, snapPictures += n, ++scenes;
            snapWorst = std::max(snapWorst, n);
            snapOpenWorst = std::max(snapOpenWorst, snapMs);
            oldOpenLeast = std::min(oldOpenLeast, oldMs), oldOpenMost = std::max(oldOpenMost, oldMs);
        }
        Report("r2", "scenesnap 1: after every scene of the owner's play the gate opens in the frame its end is known: the next picture is the player's own "
                     "hands, no picture of the game's arms past the boundary one",
               scenes == 15 && snapPictures == scenes && snapWorst == 1 && snapOpenWorst < 30,
               "%d scene ends: pictures of the game's arms past the boundary %d (was %d, %.1f s in all: the gate opened %llu-%llu ms after each end); "
               "the gate open %llu ms after the end at the worst",
               scenes, snapPictures, oldPictures, oldPictures * kFrameMs / 1000.0, static_cast<unsigned long long>(oldOpenLeast),
               static_cast<unsigned long long>(oldOpenMost), static_cast<unsigned long long>(snapOpenWorst));
    }
    {
        int oldPictures = 0, snapPictures = 0, turns = 0;
        for (const Span& t : kTurns) {
            if (SceneAt(t.to))
                continue;  // (a scene began as it ended: the scene's end hands back)
            const size_t e = FrameAt(frames, t.to);
            oldPictures += GameArmsAfter(frames, oldOpen, e, t.to, nullptr);
            snapPictures += GameArmsAfter(frames, snapOpen, e, t.to, nullptr);
            ++turns;
        }
        Report("r3", "scenesnap 1 after a scripted turn (the owner's two at 03:15:27 and 03:16:11): open the frame the game's turn is over, not 3 s after",
               turns == 2 && snapPictures == 0, "%d turns: pictures of the game's arms after the turn's end %d (was %d, %.1f s)", turns, snapPictures,
               oldPictures, oldPictures * kFrameMs / 1000.0);
    }
    {
        int bad[2] = {}, openInGap = 0;
        for (size_t k = 0; k < frames.size(); ++k) {
            const bool busy = SceneAt(frames[k]) || TurnAt(frames[k]);
            bad[0] += busy && oldOpen[k];
            bad[1] += busy && snapOpen[k];
            for (uint64_t l : kLevelEnds)
                openInGap += snapOpen[k] && frames[k] >= l && frames[k] < l + 300;
        }
        Report("r5", "never open in a frame with a scene's flag or a scripted turn up, either rule, all through the owner's 26.5 minutes",
               bad[0] == 0 && bad[1] == 0,
               "frames open in a scene or a turn: %d (scenesnap 0), %d (scenesnap 1) of %zu; with the snap the gate is open %d frames in the two "
               "level ends' gaps before their loads (0.19 and 0.27 s; the game draws no arms there: \"Hands: draws placed ... 0\")",
               bad[0], bad[1], frames.size(), openInGap);
    }
}

// ---- r4: a fist fight's turns ----
void RowsFight() {
    // Beats 2.5 s apart, each turning the look 0.3 s; aim::Scripted lasts its 1.5 s of quiet past each: up 0-1.8, 2.5-4.3, 5.0-6.8 s; the fight live
    // (input::QteFightLive: its prompt up, or 6 s past its last with a fight still read) to fightEnd.
    auto run = [](bool snap, double fightEnd, double& openAt, bool& gapsHeld) {
        aimrules::CalmGate g;
        openAt = -1.0;
        gapsHeld = true;
        for (double t = 0.0; t < 15.0; t += kFrameMs / 1000.0) {
            const double beat = t < 7.5 ? std::fmod(t, 2.5) : 99.0;
            const bool scripted = t < 7.5 && beat < 1.8;
            const bool fight = t < fightEnd;
            const bool open = aimrules::CalmStep(g, false, scripted, static_cast<uint64_t>(t * 1000.0) + 1, snap, fight);
            if (open && t < 6.8)
                gapsHeld = false;
            if (open && openAt < 0.0)
                openAt = t;
        }
    };
    double oldAt = 0, snapAt = 0, snapShortAt = 0, oldShortAt = 0;
    bool oldHeld = false, snapHeld = false, shortHeld = false, oldShortHeld = false;
    run(false, 8.0, oldAt, oldHeld);
    run(true, 8.0, snapAt, snapHeld);
    run(true, 6.0, snapShortAt, shortHeld);
    run(false, 6.0, oldShortAt, oldShortHeld);
    Report("r4", "a fist fight: the gaps between its turns (0.7 s) keep the game's arms, as before; the hands back the frame the fight is over, never later "
                 "than the old 3 s",
           oldHeld && snapHeld && shortHeld && snapAt >= 7.99 && snapAt < 8.02 && snapAt <= oldAt && snapShortAt >= 6.79 && snapShortAt < 6.82 &&
               snapShortAt <= oldShortAt,
           "the fight live to 8.0 s: open at %.2f s (scenesnap 0: %.2f s); live to 6.0 s: open at %.2f s (scenesnap 0: %.2f s); the gaps held %d/%d/%d",
           snapAt, oldAt, snapShortAt, oldShortAt, oldHeld, snapHeld, shortHeld);
}

// ---- r6: the breach's end, frame by frame ----
struct Picture {
    bool scene = false;      // the scene's flag at its Present (xr_runtime.cpp)
    bool handsFlag = false;  // the flag hands::Update read for it (the Present before's)
    bool moving = false;     // the game's hands off their rest on the gun (its raise)
    bool playerArms = false; // the arms drawn the player's (the gate at the Present before)
    bool playerLeft = false; // the left glove the player's (gameleft::LeftFree with the targets of the Present before)
    bool gunFollows = false; // the gun's parts and the rig as the game's arms are now (launcherGameHands): following its raise
};
std::vector<Picture> Breach(bool snap, size_t& endFrame, std::vector<uint64_t>& frames) {
    const Span scene = {At(3, 20, 32, 92), At(3, 20, 33, 967)};
    const Span turn = {At(3, 20, 32, 77), At(3, 20, 32, 92)};
    frames = Frames(At(3, 20, 30, 0), At(3, 20, 36, 0));
    endFrame = FrameAt(frames, scene.to);
    aimrules::CalmGate g;
    gameleft::Raise raise;
    gameleft::SceneClock clock;
    std::vector<Picture> p(frames.size());
    bool open = true, follow = false, sceneWas = false;
    for (size_t k = 0; k < frames.size(); ++k) {
        const uint64_t ms = frames[k];
        Picture& pic = p[k];
        // Picture k: drawn by the targets and the gate of Present k-1.
        pic.playerArms = open;
        gameleft::Frame lf;
        lf.launcherHands = true, lf.trackedLeft = true, lf.gameMoves = follow, lf.rightOnPistol = true;
        pic.playerLeft = gameleft::LeftFree(lf);
        pic.gunFollows = follow;
        // Present k: the hands first (the flag of Present k-1, the raise seen in picture k's draws), then the scene, then the gate.
        pic.handsFlag = sceneWas;
        pic.moving = k >= endFrame && k < endFrame + kRaiseFrames;
        gameleft::SceneStep(clock, pic.handsFlag, ms);
        const gameleft::Step step = gameleft::FollowMove(raise, pic.moving, pic.handsFlag, gameleft::SceneEndAgo(clock, ms), false);
        follow = step.follow;
        pic.scene = ms >= scene.from && ms < scene.to;
        open = aimrules::CalmStep(g, pic.scene, ms >= turn.from && ms < turn.to, ms, snap, false);
        sceneWas = pic.scene;
    }
    return p;
}
void RowsBreach() {
    size_t eSnap = 0, eOld = 0;
    std::vector<uint64_t> frames;
    const std::vector<Picture> snap = Breach(true, eSnap, frames), old = Breach(false, eOld, frames);
    std::printf("     the breach's end (03:20:33.967), the boundary picture and the 10 after it (scenesnap 1 | scenesnap 0):\n");
    std::printf("       picture  ms after  scene  hands' flag  raise  | arms    left    gun          | arms    left    gun\n");
    int snapGame = 0, oldGame = 0, snapLeftGame = 0, followed = 0;
    for (size_t k = eSnap; k <= eSnap + 10 && k < snap.size(); ++k) {
        const Picture& s = snap[k];
        const Picture& o = old[k];
        std::printf("       %s%-6zu %8.0f  %-5s  %-11s  %-5s  | %-7s %-7s %-12s | %-7s %-7s %s\n", k == eSnap ? "B" : " ", k - eSnap,
                    static_cast<double>(frames[k]) - static_cast<double>(At(3, 20, 33, 967)), s.scene ? "up" : "down", s.handsFlag ? "up" : "down",
                    s.moving ? "yes" : "no", s.playerArms ? "player" : "GAME", s.playerLeft ? "player" : "GAME", s.gunFollows ? "FOLLOWS" : "in the hand",
                    o.playerArms ? "player" : "GAME", o.playerLeft ? "player" : "GAME", o.gunFollows ? "FOLLOWS" : "in the hand");
        if (k == eSnap)
            continue;  // (the boundary picture: drawn before its Present tells the scene is over)
        snapGame += !s.playerArms;
        oldGame += !o.playerArms;
        snapLeftGame += !s.playerLeft || !o.playerLeft;
        followed += s.gunFollows || o.gunFollows;
    }
    // Through the whole raise (36 pictures) too: the left the player's and the gun never following it, either rule.
    int raiseLeft = 0, raiseFollowed = 0;
    for (size_t k = eSnap + 1; k <= eSnap + kRaiseFrames + 1 && k < snap.size(); ++k)
        raiseLeft += !snap[k].playerLeft || !old[k].playerLeft, raiseFollowed += snap[k].gunFollows || old[k].gunFollows;
    Report("r6", "the breach's end frame by frame (the gun raised by the game 0.5 s from the scene's first picture without its camera, the hands reading "
                 "the flag a frame late): with scenesnap 1 the first 10 pictures after the boundary one have the player's own arms, the left glove the "
                 "player's and the gun in the hand, never following the game's raise",
           snapGame == 1 && oldGame == 10 && snapLeftGame == 0 && followed == 0 && raiseLeft == 0 && raiseFollowed == 0,
           "the game's arms in %d of 10 (scenesnap 0: %d of 10); the left glove the game's %d, the gun following the raise %d; through the whole raise "
           "(%d pictures) the left the game's %d, the gun following %d",
           snapGame, oldGame, snapLeftGame, followed, kRaiseFrames, raiseLeft, raiseFollowed);
}

// ---- r7: empty hands at a knife-only scene's end ----
void RowsEmpty() {
    // Uprising's bazaar door with the knife alone (the owner's audit of 2026-12-02, moment 6: its scene 13:58:23.125 to 13:58:25.986): the game's hand
    // opens the door; with the gloves, the knife up, no gun. hands::Update reads the scene's flag and the gate of the Present before (g_scripted,
    // input::InCutscene, skin::BareHandsAllowedNow), so its empty hands are drawn a picture after that.
    const Span scene = {At(13, 58, 23, 125), At(13, 58, 25, 986)};
    auto run = [&](bool snap) {
        const std::vector<uint64_t> frames = Frames(At(13, 58, 20, 0), At(13, 58, 28, 0));
        const size_t e = FrameAt(frames, scene.to);
        aimrules::CalmGate g;
        emptyhands::State s;
        bool sceneWas = false, openWas = true, onWas = true;
        int gamePictures = 0;
        bool counting = true;
        for (size_t k = 0; k < frames.size(); ++k) {
            const uint64_t ms = frames[k];
            // Picture k by the targets of Present k-1.
            if (k > e && counting) {
                if (onWas)
                    counting = false;
                else
                    ++gamePictures;
            }
            emptyhands::In in;
            in.nowMs = ms, in.handsOn = true, in.weaponKnown = true, in.knife = true, in.gunProfile = false, in.gunFramesAgo = -1;
            in.knifeFramesAgo = 0, in.knifeInHand = false, in.bareArms = false, in.gloves = true, in.measuring = false;
            in.scripted = sceneWas;
            in.calm = openWas;
            onWas = emptyhands::Step(s, in).on;
            const bool sceneNow = ms >= scene.from && ms < scene.to;
            openWas = aimrules::CalmStep(g, sceneNow, false, ms, snap, false);
            sceneWas = sceneNow;
        }
        return gamePictures;
    };
    const int snapPictures = run(true), oldPictures = run(false);
    Report("r7", "empty hands (a gloved level, the knife up, no gun: Uprising's bazaar door): with scenesnap 1 the player's own hands one picture after the "
                 "boundary one (the hands' frame reads the flags a frame late)",
           snapPictures == 2 && oldPictures > 30, "pictures of the game's arm and knife past the boundary %d (scenesnap 0: %d, %.2f s)", snapPictures,
           oldPictures, oldPictures * kFrameMs / 1000.0);
}

// ---- r8: the wiring ----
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
std::string BodyOf(const std::string& code, const char* head) {
    const size_t at = code.find(head);
    if (at == std::string::npos)
        return {};
    const size_t end = code.find("\n}\n", at);
    return end == std::string::npos ? std::string() : code.substr(at, end - at);
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}
bool Before(const std::string& text, const char* a, const char* b) {
    const size_t x = text.find(a), y = text.find(b);
    return x != std::string::npos && y != std::string::npos && x < y;
}

// ---- r9, r10: the review's two cases (2026-12-03) ----
// The scene's flag as xr_runtime.cpp makes it: its own evidence per picture (raw), up after 3 pictures in a row, down on the first without it.
struct Flag {
    int run = 0;
    bool Step(bool raw) {
        run = raw ? run + 1 : 0;
        return run >= 3;
    }
};
void RowsSettled() {
    {
        // A fight's scene camera ending at 03:06:18.893 with the fight live (its triggers read) till 19.271: the snap waits for the fight, then opens
        // the frame it is over; the old rule opened at 19.407 (0.5 s after the scene).
        const uint64_t sceneFrom = At(3, 6, 10, 0), sceneTo = At(3, 6, 18, 893), fightTo = At(3, 6, 19, 271);
        const std::vector<uint64_t> frames = Frames(At(3, 6, 5, 0), At(3, 6, 22, 0));
        aimrules::CalmGate g;
        Flag f;
        int openInFight = 0;
        uint64_t openAt = 0;
        for (uint64_t ms : frames) {
            const bool raw = ms >= sceneFrom && ms < sceneTo;
            const bool flag = f.Step(raw);
            const bool open = aimrules::CalmStep(g, flag, false, ms, true, ms >= sceneFrom && ms < fightTo, raw ? 1 : 0);
            openInFight += open && ms >= sceneFrom + 100 && ms < fightTo;
            if (open && !openAt && ms >= sceneFrom + 100)
                openAt = ms;
        }
        Report("r9", "a fight's scene camera ending while the fight is live (03:06:18.893, its triggers till 19.271): the snap waits for the fight and "
                     "opens the frame it is over, never into the live fight",
               openInFight == 0 && openAt >= fightTo && openAt < fightTo + 15,
               "frames open with the fight live %d; open %.0f ms after the fight (the scene ended %.0f ms before it)", openInFight,
               static_cast<double>(openAt) - static_cast<double>(fightTo), static_cast<double>(fightTo) - static_cast<double>(sceneTo));
    }
    {
        // A scene with one-picture dips in its evidence (a camera cut) at 2 s and 4 s: never opened inside it; its real end opens the second picture.
        const std::vector<uint64_t> frames = Frames(0, 8000);
        aimrules::CalmGate g;
        Flag f;
        int openInScene = 0, dropsInScene = 0, afterEnd = -1;
        size_t k = 0;
        for (uint64_t ms : frames) {
            const bool dip = k == FrameAt(frames, 2000) || k == FrameAt(frames, 4000);  // (one picture each)
            const bool raw = ms >= 1000 && ms < 6000 && !dip;
            const bool flag = f.Step(raw);
            const bool open = aimrules::CalmStep(g, flag, false, ms, true, false, raw ? 1 : 0);
            dropsInScene += !flag && ms >= 1100 && ms < 6000;
            openInScene += open && ms >= 1100 && ms < 6000;  // (from the flag up: its first 3 pictures are before it, either rule)
            if (ms >= 6000 && afterEnd < 0 && open)
                afterEnd = static_cast<int>(k - FrameAt(frames, 6000));
            ++k;
        }
        Report("r10", "one-picture dips in a scene's evidence (a camera cut): the flag drops for its 3 pictures but the gate stays shut; the real end "
                      "opens it the second picture without the scene (one picture later than without the check)",
               dropsInScene >= 6 && openInScene == 0 && afterEnd == 1, "frames with the flag down inside the scene %d, open there %d; open %d frames "
               "after the scene's end", dropsInScene, openInScene, afterEnd);
    }
}

void RowsWiring() {
    std::string runtime, skin, hands;
    if (!SlurpSource("src\\xr_runtime.cpp", runtime) || !SlurpSource("src\\skin.cpp", skin) || !SlurpSource("src\\hands.cpp", hands)) {
        std::printf("r8   SKIP  the sources not found beside the build folder nor in the working folder\n");
        return;
    }
    const bool gate = Has(runtime, "skin::SetBareHandsAllowed(aimrules::CalmStep(s_calm, g_cutscene, aim::Scripted(), GetTickCount64(), skin::SceneSnap(), "
                                   "input::QteFightLive(), g_sceneRaw ? 1 : 0));") &&
                      Has(runtime, "        g_cutscene = s_cutsceneRun >= 3;\n        g_sceneRaw = s_cutsceneRun > 0;");
    const bool burst = Has(runtime, "if (!cutsceneWas && g_cutscene && frames > 0) {\n                depth3d::BurstArm(frames);") &&
                       Has(runtime, "} else if (cutsceneWas && !g_cutscene && frames > 0) {\n                if (s_burstReady)\n                    "
                                    "depth3d::BurstStart();") &&
                       Before(runtime, "depth3d::BurstStart();\n                else\n                    effects::BurstNow(frames, 1, 0);",
                              "depth3d::SaveIfAsked(g_device, back, L\"eye_both.bmp\");  // depth3d.txt");
    const bool words = Has(skin, "std::atomic<bool> g_sceneSnap{true};") && Has(skin, "weaponwords::WordAt(line, \"scenesnap\")") &&
                       Has(skin, "if (!sawSceneSnap)\n        SetSceneSnap(true);") && Has(skin, "weaponwords::WordAt(line, \"sceneburst\")") &&
                       Has(skin, "if (!sawSceneBurst)\n        SetSceneBurst(0);") && weaponwords::WordAt("scenesnap 0", "scenesnap") &&
                       !weaponwords::WordAt("sceneburst 10", "scenesnap") && !weaponwords::WordAt("scenesnap 1", "sceneburst");
    const std::string arms = BodyOf(skin, "bool DrawBareArms("), pistol = BodyOf(skin, "bool DrawBarePistol("),
                      sleeves = BodyOf(skin, "bool DrawBareSleeves(");
    const bool drawsGated = Has(arms, "!g_bareAllowed.load(std::memory_order_relaxed)") && Has(pistol, "!g_bareAllowed.load(std::memory_order_relaxed)") &&
                            Has(sleeves, "!g_bareAllowed.load(std::memory_order_relaxed)");
    const bool empty = Has(hands, "in.calm = skin::BareHandsAllowedNow();");
    const bool raise = Has(hands, "gameleft::FollowMove(s_raise, skin::HeldGameMoving(), sceneFlag, endAgo, g_gameLeftAsBefore.load(std::memory_order_relaxed));") &&
                       Has(hands, "g_launcherGameReload = step.follow;");
    Report("r8", "the wiring: xr_runtime.cpp's gate with the snap and the fight, a scene's burst before its picture is saved; skin.cpp's scenesnap (on with "
                 "no line) and sceneburst (off) words, the bare arms, pistol and sleeves behind the gate; hands.cpp's empty hands by it, the raise not "
                 "followed",
           gate && burst && words && drawsGated && empty && raise, "gate %d, burst %d, words %d, the bare draws gated %d, empty hands %d, the raise %d",
           gate, burst, words, drawsGated, empty, raise);
}

}  // namespace

int main() {
    RowsReplay();
    RowsFight();
    RowsBreach();
    RowsEmpty();
    RowsWiring();
    RowsSettled();
    std::printf("%d of %d checks passed\n", g_counted - g_failed, g_counted);
    return g_failed;
}
