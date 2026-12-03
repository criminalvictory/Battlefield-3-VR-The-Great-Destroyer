#pragma once
// The left glove on a launcher-pose gun (every held gun: the KH2002, the Saiga 12K, the AKS-74u...; the SMAW) through the game's own moves on it: whose it
// is. Before 2026-12-02 any move of the game's hands off their rest on a held gun (skin::HeldGameMoving: an empty gun's own reload starting, the raise
// after a scene) made hands.cpp's g_launcherGameReload, and with the right on the pistol grip that handed the left glove to the game (launcherLeftFree
// false: skin.cpp's PlaceOnRig drew the game's own left hand and solved its arm from it), and the glove holding the front grip followed the game's left hand
// as it moved (LauncherLeftGrip by the rig in use: the game's arms as they are). The owner's play of Uprising, 2026-12-02 (the audit's moment 8):
// "Arms: the game's own left hand on the KH2002 (the left not the player's)", "Hands: the left glove jumped 26 cm and 59 degrees in a frame, the real hand
// 0.2 cm" as the KH2002 ran dry, twice, and for half a second after the stumble, the gate and the get-up; "I should have free hands no matter what".
// Now (on by default; weapon.txt "gameleft 1": as before):
//   - the left controller tracked, the left glove is never the game's: the player's own hand, its hold on the front grip where the game's arms rest on the
//     gun; the game's moves are followed for the gun's own parts only (its magazine, its case: launcherGameHands, as before);
//   - the left not tracked (or a test's scripted left hand, nobody in the headset): as before: the game's own left hand on the gun while the right holds its
//     pistol grip, through its moves too (skin.cpp draws it whenever the left isn't the player's);
//   - the raise after a scene: a move of a held gun's hands that begins within kRaiseMs of a scripted scene's end is the game raising the gun it lowered
//     for its scene, not a move of its parts: not followed (g_launcherGameReload stays off), to its end (the hands back on their rest). The scene's flag
//     reaches hands::Update a frame late (xr_runtime.cpp works a frame's scene out after hands::Update and hands it on at the frame's end), and the
//     raise most often begins in the scene's first picture without its camera, which the hands still read as the scene's (the owner's stumble and
//     get-up: "Held gun: ... moving 1" and "Arms: the game's own left hand" logged before "Views: the game draws from its scripted camera no more", in
//     the same frame). So a move begun under the flag is held back (not followed) until the flag says whose it is: down within kHeldFrames, the raise,
//     never followed; still up after them, the scene's own move (a gun drawn in a ride), followed from then on, as before but kHeldFrames late.
// Header only, no game memory, no Windows calls: tools\gamelefttest.cpp runs it, and reads hands.cpp's wiring of it.

namespace gameleft {

struct Frame {
    bool launcherHands = false;  // a launcher-pose gun in hand with the mod's hands on it (hands.cpp's launcherHands)
    bool trackedLeft = false;    // the left controller tracked this frame: the player's own hand (hands.cpp's trackedLeft)
    bool testLeft = false;       // a test's scripted left hand, nobody in the headset (weapon.txt rockettest, heldtest)
    bool gameMoves = false;      // the game's own moves on the gun followed this frame (g_launcherGameReload: the SMAW's own reload, a held gun's hands off rest)
    bool rightOnPistol = false;  // the right hand holds it by its pistol grip (the grasp: held, the trigger hand the right)
    bool asBefore = false;       // weapon.txt "gameleft 1"
};

// The left glove the player's (true), or the game's own left hand on the gun (false: skin.cpp draws the game's, its arm solved from it).
inline bool LeftFree(const Frame& f) {
    if (!f.launcherHands || !(f.trackedLeft || f.testLeft))
        return false;  // (no hand of the player's to draw: the game's on the gun, as ever)
    if (!f.gameMoves || !f.rightOnPistol)
        return true;
    return f.trackedLeft && !f.asBefore;  // the game's own moves with the right on the pistol grip: the game's only for a hand that isn't the player's
}

// The left glove's hold on the front grip: on the game's rest on the gun (true), or on the game's own left hand as it is just now (false: as before, and
// as ever while the game's arms aren't moving on it: then the two are the same).
inline bool GripAtRest(const Frame& f) {
    return f.trackedLeft && !f.asBefore;
}

// ---- The raise after a scene ----
// (The owner's log, 2026-12-02: the raises began in the scene's first picture without its camera (the stumble's, 14:02:03.106, and the get-up's,
// 14:06:18.747) or the one after (the gate's, 14:02:26.463), and lasted 0.49-0.51 s.)
constexpr unsigned long long kRaiseMs = 1500;
constexpr unsigned long long kNoScene = ~0ull;
// A move begun with the scene's flag still up is held back this many frames at most while the flag says whose it is. The flag is one frame late in
// hands::Update (the owner's stumble and get-up); the second frame is a margin. A scene's own move is followed that much later: 28 ms at 72 a second.
constexpr int kHeldFrames = 2;

// The scene's flag as hands.cpp reads it (input::InCutscene, a frame late), and when it was last seen going down.
struct SceneClock {
    bool on = false;
    bool ended = false;           // a scene's end seen since the start
    unsigned long long endAt = 0;  // ... then (ms)
};

// Each frame (hands.cpp, whatever is in hand): the flag as read, and now (ms).
inline void SceneStep(SceneClock& c, bool scene, unsigned long long nowMs) {
    if (c.on && !scene) {
        c.ended = true;
        c.endAt = nowMs;
    }
    c.on = scene;
}

// ms since the scene's end was seen (kNoScene: none seen).
inline unsigned long long SceneEndAgo(const SceneClock& c, unsigned long long nowMs) {
    return c.ended ? (nowMs >= c.endAt ? nowMs - c.endAt : 0) : kNoScene;
}

struct Raise {
    bool movingWas = false;  // the game's hands off their rest last frame (a held gun in hand)
    bool skipping = false;   // the move under way is the raise: not followed
    int heldBack = 0;        // the move under way begun under the scene's flag: the frames it has been held back so far (0: judged)
};

struct Step {
    bool follow = false;      // the game's move followed this frame (hands.cpp's g_launcherGameReload)
    bool raiseBegan = false;  // a raise after a scene found this frame (said)
    bool atSceneEnd = false;  // ... found as the scene's end came in, the move begun under its flag: in the scene's first picture without its camera
    bool sceneOwn = false;    // a move begun under the scene's flag found the scene's own (the flag still up kHeldFrames on): followed from now (said)
};

// Each frame with a held gun in hand: moving, its hands off their rest (skin::HeldGameMoving); sceneFlag, the scene's flag as the hands read it (a frame
// late); sceneEndAgo, SceneEndAgo of that flag. A frame without one in hand: Reset (its move, when it's back, begins afresh).
inline Step FollowMove(Raise& r, bool moving, bool sceneFlag, unsigned long long sceneEndAgo, bool asBefore) {
    Step s;
    if (asBefore) {
        r = Raise{};
        s.follow = moving;
        return s;
    }
    if (!moving) {
        r = Raise{};
        return s;
    }
    if (!r.movingWas) {
        r.movingWas = true;
        if (sceneFlag) {
            r.heldBack = 1;  // (whose it is, known when the flag catches up)
        } else {
            r.skipping = sceneEndAgo <= kRaiseMs;
            s.raiseBegan = r.skipping;
        }
    } else if (r.heldBack) {
        if (!sceneFlag) {  // the scene ended as the move began: the raise, to its end
            r.heldBack = 0;
            r.skipping = true;
            s.raiseBegan = s.atSceneEnd = true;
        } else if (r.heldBack >= kHeldFrames) {  // the scene goes on: its own move
            r.heldBack = 0;
            s.sceneOwn = true;
        } else {
            ++r.heldBack;
        }
    }
    s.follow = !r.skipping && !r.heldBack;
    return s;
}

inline void Reset(Raise& r) {
    r = Raise{};
}

}  // namespace gameleft
