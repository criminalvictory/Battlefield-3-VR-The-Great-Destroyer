// The left glove on a launcher-pose gun through the game's own moves (src/gameleft.h, header only, as hands.cpp runs it), without the game:
//   g1  whose the left glove is, every case: the left tracked, never the game's, whatever its moves (a held gun's reload, the SMAW's own, the raise);
//       the left not tracked, the game's own left hand on the gun while the right holds its pistol grip, as before; a test's scripted left as before; the
//       right on the front grip, the gun lying or put away, no launcher hands, as before; weapon.txt gameleft 1 all as before
//   g2  the audit's moment 8 replayed (the owner's Uprising, 2026-12-02, 14:00:29.9-14:00:33.0: the KH2002 run dry, the game's hands off their rest 2.9 s
//       with the right on the pistol grip, the left tracked and on the handguard): the left the player's every frame; with gameleft 1 the game's from
//       its first moving frame to its last, as the log had it ("the game's own left hand on the KH2002")
//   g3  the cases that need the game's hand with the left NOT tracked still have it: the SMAW's own reload (X held), a held gun's reload, the left lost
//       in the middle of one (the game's while it's lost, the player's again as it's back), the gun at rest (the game's left on it while the left isn't
//       tracked: skin.cpp's DrawLauncherRig, as ever)
//   g4  the hold on the front grip: on the gun's rest while the left is the player's tracked hand; the game's hand as it is now otherwise, and with gameleft 1
//   g5  the raise after a scene, frame by frame as hands.cpp sees it (the scene's flag a frame late there): the owner's three (the stumble and the
//       get-up moving in the scene's first picture without its camera, the gate a frame later; 0.49-0.51 s long) followed 0 frames, said once each; the
//       branch's first judge (before its review) followed the stumble and the get-up whole; the flag two frames late, still the raise; a move of the
//       scene's own (a gun drawn in a ride) followed from its third frame, not cut at the scene's end; the lowering before a scene, a reload 3 s after,
//       a move 1.6 s after, no scene ever, followed; 1.4 s after and the gun back moving, the raise, to its end; gameleft 1 every move followed
//   g6  the wiring as the sources have it (src\hands.cpp, src\skin.cpp, src\xr_runtime.cpp of the folder it is run from; SKIP elsewhere or for
//       sources without it): the left glove's owner by gameleft::LeftFree from the left's tracking, the test hands, the game's moves and the right on
//       the pistol grip; a held gun's moves through FollowMove by the scene's flag and its end as SceneStep keeps them, the old lines gone; the hold by
//       LauncherLeftGrip at rest; skin.cpp's rest read, the word read standing alone and off again without its line, PlaceOnRig's left by
//       launcherLeftFree; hands::Update before the frame's scene is worked out (the flag a frame late, as g5 has it)
//   g7  the time
// Usage: gamelefttest   (the exit code is the number of failed checks)

#include <chrono>
#include <cstdlib>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>

#include "../src/gameleft.h"

namespace {

int g_failed = 0, g_counted = 0, g_skipped = 0;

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
    ++g_skipped;
}

std::string ReadText(const char* path) {
    std::string text;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return text;
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        text.append(buffer, n);
    std::fclose(f);
    std::string out;  // (CRs out: the source's lines as the compiler reads them)
    out.reserve(text.size());
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}

gameleft::Frame F(bool hands, bool tracked, bool testHand, bool moves, bool pistol, bool asBefore = false) {
    gameleft::Frame f;
    f.launcherHands = hands;
    f.trackedLeft = tracked;
    f.testLeft = testHand;
    f.gameMoves = moves;
    f.rightOnPistol = pistol;
    f.asBefore = asBefore;
    return f;
}

// ---- g1 ----
void RowTable() {
    struct Case {
        gameleft::Frame f;
        bool free;
        const char* what;
    };
    const Case cases[] = {
        {F(true, true, false, true, true), true, "tracked, the game's moves, the right on the pistol grip: the player's (was the game's)"},
        {F(true, true, false, false, true), true, "tracked, no moves: the player's"},
        {F(true, true, false, true, false), true, "tracked, moves, the right on the front grip: the player's"},
        {F(true, false, false, true, true), false, "not tracked, moves: the game's"},
        {F(true, false, false, false, true), false, "not tracked, at rest: the game's (DrawLauncherRig's own left)"},
        {F(true, false, true, true, true), false, "a test's scripted left, moves, right on the pistol grip: the game's, as before"},
        {F(true, false, true, false, true), true, "a test's scripted left, at rest: the test's, as before"},
        {F(false, true, false, true, true), false, "no launcher hands (launcherhands 0): the game's, as before"},
        {F(true, true, false, true, true, true), false, "gameleft 1: tracked, moves, pistol grip: the game's, as before"},
        {F(true, true, false, false, true, true), true, "gameleft 1: tracked, no moves: the player's, as before"},
        {F(true, true, true, true, true), true, "tracked and a test hand both: the tracked hand's"},
    };
    int wrong = 0;
    std::string list;
    for (const Case& c : cases)
        if (gameleft::LeftFree(c.f) != c.free) {
            ++wrong;
            list += list.empty() ? "" : "; ";
            list += c.what;
        }
    Report("g1", "whose the left glove is: tracked, never the game's whatever its moves; not tracked, a test's hand, no launcher hands or gameleft 1 as before",
           wrong == 0, "%d of %d cases wrong%s%s", wrong, static_cast<int>(sizeof(cases) / sizeof(cases[0])), list.empty() ? "" : ": ", list.c_str());
}

// ---- g2: the audit's moment 8 ----
// The KH2002 run dry at 14:00:29.876 (the chamber empty); the game's hands off their rest from 14:00:30.122 ("the game's own left hand on the KH2002") to
// 14:00:32.992 ("no more"); 72 frames a second; the left tracked all along (its real hand 0.2 cm), the right on the pistol grip.
void RowKh2002() {
    const double from = 29.876, movesAt = 30.122, movesTo = 32.992, to = 33.4, dt = 1.0 / 72.0;
    int frames = 0, gameNow = 0, gameBefore = 0, movingFrames = 0, beforeFirst = -1, beforeLast = -1;
    for (double t = from; t < to; t += dt, ++frames) {
        const bool moving = t >= movesAt && t < movesTo;
        movingFrames += moving;
        gameNow += !gameleft::LeftFree(F(true, true, false, moving, true));
        if (!gameleft::LeftFree(F(true, true, false, moving, true, true))) {
            ++gameBefore;
            if (beforeFirst < 0)
                beforeFirst = frames;
            beforeLast = frames;
        }
    }
    const int firstMoving = static_cast<int>((movesAt - from) / dt + 0.999);
    Report("g2", "the KH2002 run dry (the owner's 14:00:30): the left the player's own every frame of the game's 2.9 s of moves; gameleft 1 the game's then, as logged",
           gameNow == 0 && gameBefore == movingFrames && movingFrames > 200 && std::abs(beforeFirst - firstMoving) <= 1,
           "%d frames, %d of them the game's moves: the game's left now in %d frames; with gameleft 1 in %d (frames %d to %d)", frames, movingFrames, gameNow, gameBefore,
           beforeFirst, beforeLast);
}

// ---- g3: the game's hand where it's needed ----
void RowUntracked() {
    // The SMAW's own reload (X held with it empty: g_launcherGameReload for its animation's length), the left not tracked: the game's left loads it.
    const bool smaw = !gameleft::LeftFree(F(true, false, false, true, true));
    // A held gun's reload, the left not tracked: the game's left on its magazine.
    const bool held = !gameleft::LeftFree(F(true, false, false, true, true));
    // The left lost in the middle of a reload: the game's while lost, the player's as soon as it's back (the moves still under way).
    bool lost = true;
    const bool trackedSeq[] = {true, true, false, false, false, true, true};
    const bool wantFree[] = {true, true, false, false, false, true, true};
    for (size_t i = 0; i < sizeof(trackedSeq); ++i)
        lost = lost && gameleft::LeftFree(F(true, trackedSeq[i], false, true, true)) == wantFree[i];
    // At rest with the left not tracked: the game's (skin.cpp draws the game's left on the gun whenever the left isn't the player's).
    const bool rest = !gameleft::LeftFree(F(true, false, false, false, true));
    // Its hold: no hold of the player's to keep at rest when the left isn't tracked: the game's hand as it is.
    const bool hold = !gameleft::GripAtRest(F(true, false, false, true, true));
    Report("g3", "the left NOT tracked: the game's own left hand through the SMAW's own reload and a held gun's, at rest, while lost in the middle of one "
                 "(the player's again once back)",
           smaw && held && lost && rest && hold, "SMAW reload %s, held gun reload %s, lost and back %s, at rest %s, its hold %s", smaw ? "the game's" : "NOT the game's",
           held ? "the game's" : "NOT the game's", lost ? "as wanted" : "NOT as wanted", rest ? "the game's" : "NOT the game's", hold ? "as the game has it" : "AT REST");
}

// ---- g4: the hold ----
void RowGrip() {
    const bool tracked = gameleft::GripAtRest(F(true, true, false, true, true)) && gameleft::GripAtRest(F(true, true, false, false, true));
    const bool untracked = !gameleft::GripAtRest(F(true, false, false, true, true)) && !gameleft::GripAtRest(F(true, false, true, true, true));
    const bool before = !gameleft::GripAtRest(F(true, true, false, true, true, true));
    Report("g4", "the hold on the front grip at the gun's rest while the left is the player's tracked hand; the game's hand as it is otherwise and with gameleft 1",
           tracked && untracked && before, "tracked %s, untracked or a test hand %s, gameleft 1 %s", tracked ? "at rest" : "NOT at rest",
           untracked ? "as the game has it" : "AT REST", before ? "as the game has it" : "AT REST");
}

// ---- g5: the raise after a scene ----
// Frames at 72 a second; frame 0 the scene's first picture without its camera. As hands.cpp has it: the scene's flag reaches the hands lag frames late
// (one in the game: xr_runtime.cpp works a frame's scene out after hands::Update and hands it on at the frame's end), its end's time kept by
// gameleft::SceneStep from that flag; an earlier scene's end 207 s before (the owner's scene 7, 13:58:35); the gun in hand (HeldNow) from inHand, its
// hands off their rest from moveAt to moveTo (frames).
struct Play {
    int sceneFrom = -266, sceneTo = 0;  // the scene's camera on in these frames (none: equal)
    int lag = 1;
    bool prior = true;                  // an earlier scene ended 207 s before
    int inHand = 0;                     // the gun in hand from this frame (kAllAlong: all along)
    int moveAt = 0, moveTo = 36;
    bool asBefore = false;              // weapon.txt gameleft 1
    bool oldJudge = false;              // the branch's first judge (before its review): the flag's lag unheeded
    int to = 500;
};
constexpr int kAllAlong = -100000;
struct Run {
    int followed = 0, frames = 0, began = 0, atEnd = 0, own = 0;
};
// The branch's first judge, as it was before its review: a move judged on its first frame by the time since the scene's end alone.
struct OldRaise {
    bool movingWas = false, skipping = false;
};
bool OldFollow(OldRaise& r, bool moving, unsigned long long ago) {
    if (moving && !r.movingWas)
        r.skipping = ago <= gameleft::kRaiseMs;
    else if (!moving)
        r.skipping = false;
    r.movingWas = moving;
    return moving && !r.skipping;
}
Run Replay(const Play& p) {
    const double base = 1.0e7;  // (ms: the run's clock)
    const auto at = [&](int frame) { return static_cast<unsigned long long>(base + frame * 1000.0 / 72.0 + 0.5); };
    gameleft::SceneClock clock;
    if (p.prior) {
        gameleft::SceneStep(clock, true, at(0) - 208000);
        gameleft::SceneStep(clock, false, at(0) - 207000);
    }
    gameleft::Raise r;
    OldRaise old;
    Run run;
    for (int k = -700; k <= p.to; ++k) {
        const unsigned long long now = at(k);
        const int seen = k - p.lag;  // the frame whose scene the hands read now
        const bool flag = seen >= p.sceneFrom && seen < p.sceneTo;
        gameleft::SceneStep(clock, flag, now);
        if (p.inHand != kAllAlong && k < p.inHand) {
            gameleft::Reset(r);
            old = OldRaise{};
            continue;
        }
        const bool moving = k >= p.moveAt && k < p.moveTo;
        run.frames += moving;
        if (p.oldJudge) {
            run.followed += OldFollow(old, moving, gameleft::SceneEndAgo(clock, now));
            continue;
        }
        const gameleft::Step s = gameleft::FollowMove(r, moving, flag, gameleft::SceneEndAgo(clock, now), p.asBefore);
        run.followed += s.follow;
        run.began += s.raiseBegan;
        run.atEnd += s.atSceneEnd;
        run.own += s.sceneOwn;
    }
    return run;
}
void RowRaise() {
    // The owner's three (2026-12-02): the Rift stumble (scene 8, 3.7 s; the Saiga in hand and moving in its first picture without its camera,
    // 14:02:03.106, 0.50 s), the school gate (scene 9, 2.9 s; in hand at 14:02:26.438 still, moving a frame later, 0.49 s), the get-up (scene 14, 5.8 s;
    // the AKS-74u in hand and moving at once, 14:06:18.747, 0.51 s).
    Play stumbleP;
    stumbleP.sceneFrom = -266, stumbleP.moveAt = 0, stumbleP.moveTo = 36;
    Play gateP;
    gateP.sceneFrom = -207, gateP.moveAt = 1, gateP.moveTo = 36;
    Play getUpP;
    getUpP.sceneFrom = -418, getUpP.moveAt = 0, getUpP.moveTo = 37;
    const Run stumble = Replay(stumbleP), gate = Replay(gateP), getUp = Replay(getUpP);
    const bool owners = stumble.followed == 0 && gate.followed == 0 && getUp.followed == 0 && stumble.began == 1 && gate.began == 1 && getUp.began == 1 &&
                        stumble.atEnd == 1 && getUp.atEnd == 1 && gate.atEnd == 0 && stumble.frames == 36 && gate.frames == 35 && getUp.frames == 37;
    // The same with the branch's first judge: the stumble and the get-up followed whole, the gate not (the reviews' finding, as the log had it).
    Play oldStumbleP = stumbleP, oldGateP = gateP, oldGetUpP = getUpP;
    oldStumbleP.oldJudge = oldGateP.oldJudge = oldGetUpP.oldJudge = true;
    const Run oldStumble = Replay(oldStumbleP), oldGate = Replay(oldGateP), oldGetUp = Replay(oldGetUpP);
    const bool caught = oldStumble.followed == oldStumble.frames && oldGetUp.followed == oldGetUp.frames && oldGate.followed == 0;
    // The flag two frames late: still the raise.
    Play lag2P = stumbleP;
    lag2P.lag = 2;
    const Run lag2 = Replay(lag2P);
    // The scene's own move (a gun drawn in a ride): begun under the flag, the scene going on; followed from its third frame, once said. One going on past
    // the scene's end: not cut there.
    Play rideP;
    rideP.sceneFrom = -500, rideP.sceneTo = 300, rideP.inHand = kAllAlong, rideP.moveAt = 0, rideP.moveTo = 200;
    const Run ride = Replay(rideP);
    Play ridePastP = rideP;
    ridePastP.sceneTo = 100, ridePastP.moveTo = 300;
    const Run ridePast = Replay(ridePastP);
    // The lowering before a scene (the stumble's start, 14:01:59.247): begun with no scene, the scene's camera on 12 frames later; followed whole.
    Play lowerP;
    lowerP.sceneFrom = 0, lowerP.sceneTo = 266, lowerP.inHand = kAllAlong, lowerP.moveAt = -12, lowerP.moveTo = 30;
    const Run lower = Replay(lowerP);
    // After the end: a reload 3 s on, followed; a move 1.4 s on, the raise; 1.6 s on, followed; the gun back in hand moving 200 ms on, the raise.
    Play reloadP;
    reloadP.sceneFrom = -200, reloadP.moveAt = 216, reloadP.moveTo = 396;
    const Run reload = Replay(reloadP);
    Play lateP = reloadP;
    lateP.moveAt = 101, lateP.moveTo = 173;
    const Run late = Replay(lateP);
    Play laterP = reloadP;
    laterP.moveAt = 117, laterP.moveTo = 189;
    const Run later = Replay(laterP);
    Play backP = reloadP;
    backP.inHand = 14, backP.moveAt = -20, backP.moveTo = 50;
    const Run back = Replay(backP);
    // No scene ever; gameleft 1 (the stumble followed whole, as before).
    Play neverP;
    neverP.sceneFrom = neverP.sceneTo = 0, neverP.prior = false, neverP.moveAt = 100, neverP.moveTo = 150;
    const Run never = Replay(neverP);
    Play asBeforeP = stumbleP;
    asBeforeP.asBefore = true;
    const Run asBefore = Replay(asBeforeP);
    const bool rest = lag2.followed == 0 && lag2.began == 1 && ride.followed == ride.frames - gameleft::kHeldFrames && ride.own == 1 && ride.began == 0 &&
                      ridePast.followed == ridePast.frames - gameleft::kHeldFrames && ridePast.began == 0 && lower.followed == lower.frames &&
                      lower.frames == 42 && lower.began == 0 && lower.own == 0 && reload.followed == reload.frames && reload.frames == 180 &&
                      late.followed == 0 && late.began == 1 && later.followed == later.frames && later.began == 0 && back.followed == 0 && back.began == 1 &&
                      never.followed == never.frames && never.frames == 50 && asBefore.followed == asBefore.frames && asBefore.began == 0;
    Report("g5", "the raise after a scene not followed, the owner's three as the log had them (the scene's flag a frame late in the hands: the stumble and "
                 "the get-up begun under it), said once each; the branch's first judge followed two of them; the flag two frames late still the raise; a "
                 "scene's own move followed from its third frame; the lowering before a scene, a reload 3 s on, a move 1.6 s on, no scene and gameleft 1 "
                 "followed; 1.4 s on and the gun back moving, the raise",
           owners && caught && rest,
           "stumble %d/%d followed (said %d, at the end %d), gate %d/%d (%d, %d), get-up %d/%d (%d, %d); the first judge: stumble %d/%d, gate %d/%d, "
           "get-up %d/%d; two frames late %d/%d (%d); the scene's own %d/%d (said %d), past its end %d/%d; the lowering %d/%d; reload 3 s on %d/%d; "
           "1.4 s on %d/%d (said %d); 1.6 s on %d/%d; back moving %d/%d (said %d); no scene %d/%d; gameleft 1 %d/%d",
           stumble.followed, stumble.frames, stumble.began, stumble.atEnd, gate.followed, gate.frames, gate.began, gate.atEnd, getUp.followed, getUp.frames,
           getUp.began, getUp.atEnd, oldStumble.followed, oldStumble.frames, oldGate.followed, oldGate.frames, oldGetUp.followed, oldGetUp.frames,
           lag2.followed, lag2.frames, lag2.began, ride.followed, ride.frames, ride.own, ridePast.followed, ridePast.frames, lower.followed, lower.frames,
           reload.followed, reload.frames, late.followed, late.frames, late.began, later.followed, later.frames, back.followed, back.frames, back.began,
           never.followed, never.frames, asBefore.followed, asBefore.frames);
}

// ---- g6: the wiring ----
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}
void RowWiring() {
    const char* what = "the wiring: the left's owner by gameleft::LeftFree, a held gun's moves by FollowMove (the old line gone), the hold at rest, the word read "
                       "and reset, PlaceOnRig by launcherLeftFree";
    const std::string hands = ReadText("src\\hands.cpp"), skin = ReadText("src\\skin.cpp");
    if (hands.empty() || skin.empty()) {
        Skip("g6", what, "src\\hands.cpp or src\\skin.cpp not here (run from the project's folder or a lane's)");
        return;
    }
    if (!Has(hands, "gameleft::LeftFree(")) {
        Skip("g6", what, "these sources have no gameleft rule (main before this lane's merge)");
        return;
    }
    struct Want {
        const std::string* text;
        const char* line;
        bool present;
    };
    const Want wants[] = {
        {&hands, "#include \"gameleft.h\"", true},
        {&hands, "lf.trackedLeft = trackedLeft;", true},
        {&hands, "lf.testLeft = rocketTesting || heldTesting;", true},
        {&hands, "lf.gameMoves = g_launcherGameReload;", true},
        {&hands, "lf.rightOnPistol = g_graspNow.holder == grasp::Holder::kHeld && g_graspNow.trigger == 1;", true},
        {&hands, "t.launcherLeftFree = gameleft::LeftFree(lf);", true},
        {&hands, "gameleft::FollowMove(s_raise, skin::HeldGameMoving(), sceneFlag, endAgo, g_gameLeftAsBefore.load(std::memory_order_relaxed));", true},
        {&hands, "g_launcherGameReload = step.follow;", true},
        {&hands, "g_launcherGameReload = skin::HeldGameMoving();", false},
        {&hands, "if (!heldGun)\n            gameleft::Reset(s_raise);", true},
        {&hands, "const bool sceneFlag = input::InCutscene();\n        gameleft::SceneStep(s_scene, sceneFlag, raiseNow);", true},
        {&hands, "const unsigned long long endAgo = gameleft::SceneEndAgo(s_scene, raiseNow);", true},
        {&hands, "s_sceneEndAt ? now - s_sceneEndAt : gameleft::kNoScene", false},
        {&hands, "skin::LauncherLeftGrip(game, gripAtRest)", true},
        {&skin, "const RigSet& rig = atRest && g_rigFrozen ? g_rigRest : RigInUse();", true},
        {&skin, "weaponwords::WordAt(line, \"gameleft\")", true},
        {&skin, "if (!sawGameLeft)\n        hands::SetGameLeft(false);", true},
        {&skin, "const bool leftFree = (t.launcherLeftFree || t.stowed) && t.left;", true},
        {&skin, "const bool gameLeft = !leftFree && t.gun && t.rightOnPistol && !t.stowed;", true},
    };
    int wrong = 0;
    std::string list;
    for (const Want& w : wants)
        if (Has(*w.text, w.line) != w.present) {
            ++wrong;
            list += list.empty() ? "" : "; ";
            list += std::string(w.present ? "missing: " : "still there: ") + w.line;
        }
    // The scene's flag a frame late in the hands, as g5 has it: xr_runtime.cpp's hands::Update before the frame's scene is worked out and handed on.
    const std::string xr = ReadText("src\\xr_runtime.cpp");
    const size_t update = xr.find("        hands::Update(head);"), scene = xr.find("        g_cutscene = s_cutsceneRun >= 3;"),
                 handed = xr.find("    input::SetScripted(g_cutscene, ");
    const char* lag = xr.empty()                                                                                       ? "src\\xr_runtime.cpp not here"
                      : update != std::string::npos && scene != std::string::npos && handed != std::string::npos &&
                              update < scene && scene < handed                                                         ? "a frame late, as g5 has it"
                                                                                                                       : "NOT as g5 has it";
    const bool lagOk = xr.empty() || std::strncmp(lag, "a frame", 7) == 0;
    Report("g6", what, wrong == 0 && lagOk, "%d of %d lines as wanted%s%s; the scene's flag in the hands %s",
           static_cast<int>(sizeof(wants) / sizeof(wants[0])) - wrong, static_cast<int>(sizeof(wants) / sizeof(wants[0])), list.empty() ? "" : ": ",
           list.c_str(), lag);
}

}  // namespace

int main() {
    const auto start = std::chrono::steady_clock::now();
    RowTable();
    RowKh2002();
    RowUntracked();
    RowGrip();
    RowRaise();
    RowWiring();
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    Report("g7", "the time", ms < 2000.0, "%.1f ms", ms);
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
