// The right stick's crouch and prone (src/stance.h, header only, as input.cpp runs it) on the game's own pose (src/poseread.h, its reader, here on a
// memory image made up in the test), without the game: the mod's frames at 72 Hz, the game's side at its own 30 Hz by its rules as read in bf3.exe
// 1.6.0.0 (the pose input 0x011F7050, setPose 0x00591D30, the change's end 0x005913E0, the sprint's stand-up 0x011F8860, the jump's 0x011F6FF0).
// Each run three ways: the old stance (input.cpp's before 2026-11-19, copied here: the mod's belief alone, a sprint press resetting it, Z then X out of
// prone), the new with the game's pose read, the new without it (its belief and the game's own stand-ups).
//   1  the owner's sequence, 2026-11-19 00:58 and 01:03 ("if I flick up, I crouch"): crouched, a sprint press standing still, flicked down, up, down
//   2  a death while prone: the new soldier stands; flicked down and up
//   3  the RPG checkpoint's new soldier prone: flicked up (without the read: unknown till a flick down)
//   4  prone from a crouch, then up (the old Z then X crouched again); prone from a crouch, then down to a crouch
//   5  the game's own stand-up: the sprint with the stick forward stands it, the sprint standing still doesn't; a jump from prone
//   6  a change during a change the game doesn't take (its data's AllowPoseChangeDuringTransition 0): the new waits for its end
//   7  a scripted lock: a pose the game doesn't allow (its constraints) never pressed for; the game not reading the keys: pressed twice, given up,
//      the stance the game's; without the read, nothing sent in a scripted moment
//   8  no room to stand (prone under something): Z refused, given up, still prone
//   9  the head's real crouch (Left Ctrl): held steady, never on and off; a flick lets it go first; begun only from standing
//   10 a fist fight's prompt: nothing pressed; a cutscene: nothing pressed
//   11 the rules: every pose to every pose by KeyFor's one key (the game's AfterKey)
//   12 the reader on a made-up image: a soldier read; every check failing alone, named; never a fault
//   13 the proofs: on a made-up image each broken alone; against the real code (build\bf3_mem.exe beside the test, SKIP without it); 13u against
//      build\bf3_mem_20261210_update.exe (the 2026-12-10 update), by its own places and bytes (gamebuild.h)
//   14 the time (said last)
//   15 the review of 7b43fdf (2026-11-19): held down then up at once, out of prone then down at once (without the read the next key waits for the
//      game's change to end, kProneGap: it was refused in it and the belief parted); a scripted moment's one press a gesture, never two; a scripted
//      moment just after going prone (the game's own turn of the look): read, up still stands the soldier; the head's crouch named when a flick up
//      does nothing; a change under way when a fist fight's prompt opens: given up, never pressed after the prompt
//   16 the log's line for each change of the game's pose (poseread.h's SaidNext, input.cpp's "Stance: the game's pose: ..."): "never reached" only for
//      a target the soldier's pose never was (refused at its end, another asked for before it ended), never for one read with the soldier already in
//      the new pose (the proof of 2026-11-25: "standing (was prone, never reached: the soldier stayed standing)"); the old line shown saying it
//   17 the gestures' timing (the owner, 2026-11-26: "zero latency or delay"): a flick down from standing crouches the game as the stick crosses down
//      (under 50 ms; the rule before, as it came back: the flick's length and a tick), held on the game goes prone from the crouch no later than
//      before (Z at kHold either way, a change during a change taken or not); from a crouch a flick does nothing and a hold goes prone by Z alone;
//      from prone a hold does nothing and a flick crouches as it comes back; up stands as it crosses (as before); a thumb resting a third down,
//      drift, turning with some down or up in it and a hard diagonal press nothing; down and straight back up crouches and stands again; the review
//      of 32b5f2a: sprinting forward a hold presses Z alone at kHold, a dive to prone as before (was X refused, Z 238 ms late), a flick X as it
//      comes back; a scripted moment that takes Z but not X: prone by Z at kHold (was never pressed); X refused in play (no room to crouch): the
//      crossing's crouch dropped at kHold, Z then (was at 0.7 s); stance::Standing (the click's jump at its press only standing still, nothing
//      asked, no head's crouch); the click on the game's model: crouched or prone a click held 1.1 s to recenter leaves the soldier where he is
//      (32b5f2a's jump at the press stood him up, shown with the stance taken as standing), a quick click stands him up, standing a jump at once
//   18 a prompt on the game's crouch-and-hold (Uprising's CROUCH: Left Ctrl held 1.0 s, its hold counted from a press while it's targeted): crouched
//      at it, Left Ctrl held for the crouch, the prompt answered, never stood; a flick up its let-go, standing (no X); held down Z with it down, let go
//      once prone; crouched already as it comes into reach; the game's own stand-up, a death, everything let go (kept with bf3 in front), a fight's
//      prompt and a cutscene, the head's own crouch, no room to stand, prone not read, a press prompt, up before its second, the pose not read a
//      moment (kept) or 1.5 s (a vehicle's seat: let go); no prompt or no read: nothing of it; Left Ctrl never a stance key
//   19 the review of 7f71e28 (2026-11-25), each failing without its fix: the VR session lost for good with it held and bf3 in front: let go (it stayed down
//      for the rest of the run); kept with the headset off, its own ends still watched (a death, the game's own stand, bf3 not in front); the pose not
//      read right after the held-down Z: one Z, prone (a second stood the prone soldier); a frame or 0.2 s without a soldier read, the same soldier
//      found anew: kept (each stood the soldier); another soldier's object: let go
//   20 the recheck of 76a4ba2 (2026-11-25), each failing without its fix: the head's crouch across everything let go with a prone soldier laid meanwhile
//      (a checkpoint's): prone, no Left Ctrl at the return (it was held on at once, and the soldier came up to a crouch); the soldier stood by the let-go:
//      crouched again by one press; the crouch mapping's key kept (the stand-in's): held on; the VR session lost by its calls' results alone, no loss
//      event: the crouch-and-hold let go (it stayed down); input.cpp's crouch mapping word for word (src\input.cpp, run from the project's folder).
//      The model's frames take in the game's pose first, as WatchPose does every frame before Sync, the headset on or not
// Usage: stancetest
// The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "../src/inputrules.h"
#include "../src/poseread.h"
#include "../src/stance.h"

namespace {

int g_failed = 0, g_counted = 0, g_skipped = 0;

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

void Skip(const char* id, const char* what) {
    std::printf("%-4s SKIP  %s\n", id, what);
    ++g_skipped;
}

constexpr uint32_t kBase = 0x400000;
const char* P(int pose) {
    return stance::PoseName(pose);
}

// ------------------------------------------------------------------ a memory image ------------------------------------------------------------------

struct Image {
    std::map<uint32_t, std::vector<uint8_t>> pages;
    mutable int reads = 0;
    uint8_t* Page(uint32_t at) {
        std::vector<uint8_t>& p = pages[at >> 12];
        if (p.empty())
            p.assign(4096, 0);
        return p.data();
    }
    void Put(uint32_t at, const void* data, size_t n) {
        const uint8_t* b = static_cast<const uint8_t*>(data);
        for (size_t i = 0; i < n; ++i)
            Page(at + static_cast<uint32_t>(i))[(at + i) & 4095] = b[i];
    }
    void W32(uint32_t at, uint32_t v) { Put(at, &v, 4); }
    void W8(uint32_t at, uint8_t v) { Put(at, &v, 1); }
    void F32(uint32_t at, float v) { Put(at, &v, 4); }
    void Drop(uint32_t at) { pages.erase(at >> 12); }
    bool operator()(uint32_t at, void* out, size_t n) const {
        ++reads;
        uint8_t* o = static_cast<uint8_t*>(out);
        while (n) {
            const auto it = pages.find(at >> 12);
            if (it == pages.end())
                return false;
            const size_t off = at & 4095, take = n < 4096 - off ? n : 4096 - off;
            std::memcpy(o, it->second.data() + off, take);
            o += take;
            at += static_cast<uint32_t>(take);
            n -= take;
        }
        return true;
    }
};

// ------------------------------------------------------------- the game's side -------------------------------------------------------------

// The soldier's pose as bf3.exe 1.6.0.0's code keeps and changes it, its keys read at its own ticks (30 a second), written into the image where the
// reader finds it (the soldier's +0x164 its physics: +0x7C current, +0x80 changing to, +0x84 the time left, +0x90 the poses allowed, +0xB4 its data).
struct Game {
    int current = stance::kStand, target = stance::kStand;
    float timer = 0.0f;
    bool allowed[3] = {true, true, true};
    bool changeInTransition = false;  // (the soldier's data's: not known for the real one; both are run)
    bool room = true;                 // room to stand and crouch here (false: under something low, prone alone fits)
    bool onGround = true;
    bool keysRead = true;             // false: a scripted moment's lock, the soldier's keys not read
    bool zRead = true;                // false: an input restriction with Prone off (Uprising's wreck once its CROUCH is answered): Z not read
    bool xRead = true;                // false: its crouch toggle alone not read (a scripted moment that takes Z but not X: the review of 32b5f2a)
    bool alive = true;
    // The keyboard now (the mod's sends) and as the game saw it at its last tick.
    bool kx = false, kz = false, kctrl = false, kjump = false, ksprint = false;
    float kforward = 0.0f;
    bool sx = false, sz = false, sctrl = false, sjump = false;
    unsigned long long nextTick = 0;
    int xPresses = 0, zPresses = 0, ctrlEdges = 0, refused = 0;
    int targetChanges = 0;  // every change of the pose the toggles act on (+0x80), the game's own and the keys'
    int stoodCurrent = 0;   // ... and of the pose the body is in (+0x7C) to standing
    // A prompt on the crouch-and-hold (Clutch, Left Ctrl; Uprising's CROUCH: HoldToInteractTime 1.0, MaxUses 1): targeted while promptOn (the soldier
    // in its reach), its hold counted from a press of Left Ctrl while it's targeted (the strict reading: a key held into its reach doesn't count), used
    // once held its time, then off (its OnInteraction disables it).
    bool promptOn = false;
    float promptHold = 1.0f;
    int promptUses = 0, promptMax = 1;
    bool promptCounting = false;
    float promptHeld = 0.0f;
    // Where it lives in the image.
    uint32_t soldier = 0xE5D79910u, physics = 0xE6100000u, data = 0xE6200000u;
    unsigned serial = 1;

    static float Time(int from, int to) { return from == stance::kProne || to == stance::kProne ? 1.0f : 0.3f; }
    bool Room(int pose) const { return room || pose == stance::kProne; }
    // setPose (0x00591D30): pose, a2 (again: even if it's in it), a3 (at once), check (the room for it).
    bool SetPose(int pose, bool a2, bool a3, bool check) {
        if (pose == current && target == current && !a2)
            return true;
        const bool during = a3 || a2 || changeInTransition;
        if (current != target && !during)
            return target == pose;
        if (!allowed[pose] || (check && !Room(pose))) {
            ++refused;
            return false;
        }
        targetChanges += target != pose;
        target = pose;
        timer = a3 ? 0.0f : Time(current, pose);
        if (a3)
            current = target;
        return true;
    }
    // 0x005912E0: the target straight to a pose (the crouch-and-hold let go).
    void SetTarget(int pose) {
        if (!allowed[pose])
            return;
        targetChanges += target != pose;
        target = pose;
        timer = Time(current, pose);
    }
    void Spawn(int pose, uint32_t newSoldier) {
        current = target = pose;
        timer = 0.0f;
        soldier = newSoldier;
        physics += 0x1000;
        data += 0x1000;
        ++serial;
        alive = true;
    }
    void Tick(float dt) {
        // The change's end (0x005913E0): refused there (no room), back to where it was.
        if (current != target) {
            timer -= dt;
            if (timer <= 0.0f) {
                timer = 0.0f;
                if (!Room(target) || !allowed[target]) {
                    ++targetChanges;
                    target = current;
                } else {
                    stoodCurrent += target == stance::kStand;
                    current = target;
                }
            }
        }
        const bool ctrlPressed = kctrl && !sctrl, ctrlLetGo = !kctrl && sctrl;
        const bool xPressed = kx && !sx, zPressed = kz && !sz, jumpPressed = kjump && !sjump;
        if (kctrl != sctrl)
            ++ctrlEdges;
        xPresses += xPressed;
        zPresses += zPressed;
        sx = kx, sz = kz, sctrl = kctrl, sjump = kjump;
        if (!keysRead || !alive)
            return;
        // The prompt on the crouch-and-hold: Left Ctrl as this tick reads it (the Clutch action), counted from its press while targeted.
        if (promptOn && promptUses < promptMax) {
            if (ctrlPressed)
                promptCounting = true, promptHeld = 0.0f;
            if (!kctrl)
                promptCounting = false;
            if (promptCounting) {
                if (promptHeld + 1e-4f >= promptHold) {
                    ++promptUses;
                    promptCounting = false;
                } else {
                    promptHeld += dt;
                }
            }
        } else {
            promptCounting = false;
        }
        const bool wantSprint = ksprint && kforward > 0.5f;
        // The jump (0x011F6FF0): from prone, up (ProneToStandOnJump); from a crouch the jump stands it as well.
        if (jumpPressed && current == target && current != stance::kStand)
            SetPose(stance::kStand, false, false, true);
        // The pose input (0x011F7050), its order: crouch-and-hold pressed, let go; the crouch toggle; the prone toggle.
        const bool blocked = wantSprint;  // (no crouching while the sprint is wanted; deep water the same)
        if (ctrlPressed) {
            if (target != stance::kCrouch && !blocked)
                SetPose(stance::kCrouch, false, false, true);
        } else if (ctrlLetGo) {
            if (target != stance::kProne)
                SetTarget(stance::kStand);
        } else if (xPressed && !kctrl && xRead) {
            if (target == stance::kCrouch)
                SetPose(stance::kStand, false, false, true);
            else if (!blocked)
                SetPose(stance::kCrouch, false, false, true);
        } else if (zPressed && onGround && zRead) {
            if (target == stance::kProne)
                SetPose(stance::kStand, false, false, true);
            else
                SetPose(stance::kProne, false, false, false);
        }
        // The sprint's stand-up (0x011F8860: StandAutomaticallyIfSprinting, the soldier not standing).
        if (wantSprint && current != stance::kStand)
            SetPose(stance::kStand, false, false, true);
    }
    void Write(Image& m) const {
        m.W32(soldier, kBase + poseread::kSoldierVtable);
        m.W32(soldier + poseread::kSoldierPhysics, physics);
        m.W32(physics, kBase + poseread::kPhysicsVtable);
        m.W32(physics + poseread::kCurrent, static_cast<uint32_t>(current));
        m.W32(physics + poseread::kTarget, static_cast<uint32_t>(target));
        m.F32(physics + poseread::kTimer, timer);
        for (int i = 0; i < 3; ++i)
            m.W8(physics + poseread::kAllowed + i, allowed[i] ? 1 : 0);
        m.W32(physics + poseread::kData, data);
        m.W32(data, kBase + poseread::kDataVtable);
        m.W8(data + poseread::kDataChangeInTransition, changeInTransition ? 1 : 0);
    }
};

// ------------------------------------------------------------- the old stance -------------------------------------------------------------

// input.cpp's UpdateStance as it was (git 7e99b44), with the mapping loop's parts of it: the belief, g_crouchOn, a sprint held in the last 200 ms
// standing it, a jump held standing it, Z then X out of prone, the head's crouch only with the belief standing.
struct OldStance {
    int stance = stance::kStand;
    bool crouchOn = false;
    unsigned long long downSince = 0, upSince = 0, sprintAt = 0;
    bool downUsed = false;
    int key = 0, next = 0;
    unsigned long long keyUntil = 0, nextAt = 0;
    void Tap(Game& g, int k, int then, unsigned long long now) {
        if (key)
            Set(g, key, false);
        Set(g, k, true);
        key = k;
        keyUntil = now + 300;
        next = then;
        nextAt = keyUntil + 150;
    }
    static void Set(Game& g, int k, bool down) { (k == stance::kKeyX ? g.kx : g.kz) = down; }
    void Loop(bool sprint, bool jump, unsigned long long now) {
        if (sprint)
            sprintAt = now;
        if (jump && stance != stance::kStand) {
            crouchOn = false;
            stance = stance::kStand;
        }
    }
    bool HeadCrouch(bool wanted) const { return wanted && stance == stance::kStand; }
    void Update(Game& g, float x, float y, unsigned long long now) {
        if (key && now >= keyUntil) {
            Set(g, key, false);
            key = 0;
        }
        if (!key && next && now >= nextAt) {
            const int n = next;
            Tap(g, n, 0, now);
        }
        if (now - sprintAt < 200) {
            crouchOn = false;
            stance = stance::kStand;
        }
        const bool straight = std::fabs(x) < 0.35f * std::fabs(y);
        const bool down = y < -0.8f && straight, up = y > 0.8f && straight;
        if (down && !downSince) {
            downSince = now;
            downUsed = false;
        }
        if (downSince && !downUsed && down && now - downSince >= 450) {
            downUsed = true;
            if (stance != stance::kProne) {
                Tap(g, stance::kKeyZ, 0, now);
                stance = stance::kProne;
            }
        }
        if (downSince && y > -0.5f) {
            if (!downUsed && stance != stance::kCrouch) {
                if (stance == stance::kProne)
                    Tap(g, stance::kKeyZ, crouchOn ? 0 : stance::kKeyX, now);
                else
                    Tap(g, stance::kKeyX, 0, now);
                crouchOn = true;
                stance = stance::kCrouch;
            }
            downSince = 0;
        }
        if (up && !upSince) {
            upSince = now;
            if (stance != stance::kStand) {
                if (stance == stance::kProne)
                    Tap(g, stance::kKeyZ, crouchOn ? stance::kKeyX : 0, now);
                else
                    Tap(g, stance::kKeyX, 0, now);
                crouchOn = false;
                stance = stance::kStand;
            }
        }
        if (upSince && y < 0.5f)
            upSince = 0;
    }
};

// ------------------------------------------------------------- a run -------------------------------------------------------------

enum class Way { kOld, kRead, kNoRead };
const char* WayName(Way w) {
    return w == Way::kOld ? "the old stance" : w == Way::kRead ? "the new, the game's pose read" : "the new without the read";
}

struct Run {
    Way way;
    Game g;
    Image m;
    stance::State s;
    OldStance old;
    unsigned long long now = 1000000;
    // The controllers.
    float stickX = 0.0f, stickY = 0.0f;
    bool sprint = false, jump = false, cutscene = false, turn = false, fightGuard = false, headWanted = false;
    float forward = 0.0f;
    // input.cpp's crouch mapping: its key as last left (m.down: let go by everything let go, ReleaseAll), the head's part of it as last held
    // (g_headCrouchDown: written only by the mapping loop), the stick's crouch-and-hold's as last frame, and when that last let go.
    bool keyDown = false, headDown = false, crouchForClutch = false;
    unsigned long long clutchUpAt = 0;
    // What the mod did.
    int heldUps = 0;
    int ctrlAsKey = 0;  // a stance key to press or let go that was Left Ctrl (never: the crouch mapping holds it, never TapStance)
    int awayPresses = 0;  // a stance key pressed in a frame with the controllers not read (never: stance::Watch asks for nothing)
    std::vector<stance::Event> events;
    std::string poses;  // the game's pose after each gesture, as letters (S C P)

    explicit Run(Way w, bool changeInTransition = false) : way(w) {
        g.changeInTransition = changeInTransition;
        g.Write(m);
        g.nextTick = now;
    }
    bool readLost = false;     // (a Way::kRead run's pose not read a while: a vehicle's seat, a frame it couldn't be read)
    bool soldierLost = false;  // (the mod's read of the player's soldier gives none a while, the soldier alive in the game: a read's glitch)
    bool Gone() const { return !g.alive || soldierLost; }
    stance::Read ReadNow() {
        stance::Read r;
        if (way != Way::kRead || readLost)
            return r;
        const poseread::Pose p = poseread::Read(m, kBase, Gone() ? 0 : g.soldier);
        r.ok = p.ok;
        r.current = p.current;
        r.target = p.target;
        r.timer = p.timer;
        for (int i = 0; i < 3; ++i)
            r.allowed[i] = p.allowed[i];
        r.changeInTransition = p.changeInTransition;
        return r;
    }
    // The game's ticks due by now.
    void Ticks() {
        while (g.nextTick <= now) {
            g.ksprint = sprint;
            g.kjump = jump;
            g.kforward = forward;
            g.Tick(1.0f / 30.0f);
            g.Write(m);
            g.nextTick += 33;
        }
    }
    // One of the mod's frames (14 ms), the game's ticks due in it first.
    void Frame() {
        now += 14;
        Ticks();
        if (way == Way::kOld) {
            old.Loop(sprint, jump, now);
            g.kctrl = old.HeadCrouch(headWanted);
            old.Update(g, stickX, stickY, now);
            if (watch)
                watch(*this);
            return;
        }
        // input.cpp's order: the game's pose taken in first (WatchPose, every frame the headset on or not, before Sync), the mapping loop's
        // crouch-and-hold (from the state as the last frame left it), then UpdateStance. The key: the head's part (held on only from its own key down
        // last frame, the mapping's key as left and not the stick's; begun 0.1 s after the stick's own let go) or the stick's crouch-and-hold.
        stance::Observe(s, ReadNow(), now);
        const bool clutchKey = stance::ClutchHeld(s);
        const bool headWas = keyDown && !crouchForClutch;
        if (!clutchKey && crouchForClutch)
            clutchUpAt = now;
        crouchForClutch = clutchKey;
        const bool head = headWanted && (headWas ? stance::HeadMayHold(s) : stance::HeadMayStart(s) && now - clutchUpAt >= 100);
        keyDown = head || clutchKey;
        g.kctrl = keyDown;
        headDown = keyDown && !clutchKey;
        stance::Frame f;
        f.now = now;
        f.stickX = stickX;
        f.stickY = stickY;
        f.read = ReadNow();
        f.soldier = Gone() ? 0 : g.soldier;
        f.noSoldier = way == Way::kRead && Gone();  // (the reader borne out, the soldier pointer 0; unknown game: the belief goes on)
        f.serial = g.serial;
        f.sprint = sprint;
        f.forward = forward;
        f.jump = jump;
        f.cutscene = cutscene;
        f.turn = turn;
        f.fightGuard = fightGuard;
        f.headHold = headDown;
        f.clutch = g.promptOn && g.promptUses < g.promptMax;  // (usepoint::ClutchPrompt: the game targets it, on, not used up)
        const stance::Out o = stance::Step(s, f);
        ctrlAsKey += o.release == stance::kKeyCtrl || o.press == stance::kKeyCtrl;
        if (o.release == stance::kKeyX || o.release == stance::kKeyZ)
            (o.release == stance::kKeyX ? g.kx : g.kz) = false;
        if (o.press == stance::kKeyX || o.press == stance::kKeyZ)
            (o.press == stance::kKeyX ? g.kx : g.kz) = true;
        heldUps += o.heldUp;
        for (int i = 0; i < o.events; ++i)
            events.push_back(o.event[i]);
        if (watch)
            watch(*this);
    }
    // Called after each of the mod's frames (row 16: the log's lines of the game's pose, as input.cpp's WatchPose reads it every frame).
    std::function<void(Run&)> watch;
    void Wait(unsigned long long ms) {
        const unsigned long long until = now + ms;
        while (now < until)
            Frame();
    }
    // One of the mod's frames with the controllers not read (input.cpp's LetGo, or Sync's frames out of focus): front, bf3 in front; lost, the VR
    // session gone for good (xr_runtime.cpp's g_failed, or a result saying so: inputrules::SessionLoss). As input.cpp: the game's pose taken in
    // (WatchPose, every frame), everything let go (ReleaseAll), the crouch mapping's Left Ctrl kept only as stance::KeepClutch says, then the stick's
    // crouch-and-hold's own ends watched on the game's reads (WatchClutch: stance::Watch). Nothing of the mapping loop (g_headCrouchDown and the
    // stick's last frame stay as the last frame read left them; the mapping's key is let go).
    // keepCrouch: the crouch mapping's key kept whatever stance::KeepClutch says (Sync's frames out of focus with the stand-in on and bf3 in front).
    void AwayFrame(bool front, bool lost, bool keepCrouch = false) {
        now += 14;
        Ticks();
        stance::Observe(s, ReadNow(), now);
        const bool keep = keepCrouch || stance::KeepClutch(s, front, lost);
        if (const int key = stance::LetGo(s, keep); key == stance::kKeyX || key == stance::kKeyZ)
            (key == stance::kKeyX ? g.kx : g.kz) = false;
        if (!keep)
            keyDown = g.kctrl = false;  // (ReleaseAll: the crouch mapping let go)
        stance::Frame f;
        f.now = now;
        f.read = ReadNow();
        f.soldier = Gone() ? 0 : g.soldier;
        f.noSoldier = way == Way::kRead && Gone();
        f.serial = g.serial;
        f.headHold = headDown;
        const stance::Out o = stance::Watch(s, f);
        ctrlAsKey += o.release == stance::kKeyCtrl || o.press == stance::kKeyCtrl;
        awayPresses += o.press != stance::kNoKey;
        if (o.release == stance::kKeyX || o.release == stance::kKeyZ)
            (o.release == stance::kKeyX ? g.kx : g.kz) = false;
        if (o.press == stance::kKeyX || o.press == stance::kKeyZ)
            (o.press == stance::kKeyX ? g.kx : g.kz) = true;
        for (int i = 0; i < o.events; ++i)
            events.push_back(o.event[i]);
    }
    void Away(unsigned long long ms, bool front, bool lost, bool keepCrouch = false) {
        const unsigned long long until = now + ms;
        while (now < until)
            AwayFrame(front, lost, keepCrouch);
    }
    // Frames with the controllers not read and bf3 in front, each with the runtime's call failing with that result (xrWaitFrame's, xrBeginFrame's or
    // xrSyncActions'), the session's loss event (g_failed) given or not: lost for good as xr_runtime.cpp's SessionLost() and input.cpp's g_xrLoss
    // take it (inputrules::NoteResult: once a result says so, for good).
    inputrules::SessionLoss xrLoss;
    void AwayResult(unsigned long long ms, int result, bool failed = false) {
        const unsigned long long until = now + ms;
        while (now < until)
            AwayFrame(true, inputrules::NoteResult(xrLoss, result) || failed);
    }
    void Stick(float y, unsigned long long ms) {
        stickY = y;
        Wait(ms);
        stickY = 0.0f;
    }
    // The gestures as a thumb makes them, then the time for the game's change (a prone one takes a second).
    void FlickDown() { Stick(-1.0f, 150); Wait(1500); Note(); }
    void HoldDown() { Stick(-1.0f, 700); Wait(1500); Note(); }
    void FlickUp() { Stick(1.0f, 150); Wait(1500); Note(); }
    void Note() { poses += g.target == stance::kStand ? 'S' : g.target == stance::kCrouch ? 'C' : 'P'; }
    void SprintClick() {
        sprint = true;
        Wait(100);
        sprint = false;
        Wait(300);
    }
    int Count(stance::Ev what) const {
        int n = 0;
        for (const stance::Event& e : events)
            n += e.what == what;
        return n;
    }
    // The stance as the mod takes it.
    int Taken() const { return way == Way::kOld ? old.stance : s.pose; }
};

// What a run did to the game, as the poses after each gesture against those wanted ("CSC" ...).
bool Matches(const Run& r, const char* want) {
    return r.poses == want;
}

// ------------------------------------------------------------- 1-10 the runs -------------------------------------------------------------

void OwnersSequence() {
    // 00:58:34 crouched; 00:58:56 "flicked down: crouched, from standing" again after a sprint press; then the inverted toggles of 01:03:11-01:03:17.
    for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.FlickDown();    // crouched
        r.SprintClick();  // the left stick's click standing still: the game stays crouched
        r.FlickDown();    // still crouched
        r.FlickUp();      // standing
        r.FlickDown();    // crouched
        char what[160];
        std::snprintf(what, sizeof(what), "the owner's sequence (crouch, a sprint press standing still, down, up, down), %s", WayName(w));
        if (w == Way::kOld)
            Report("1a", "the old stance goes wrong as in the headset: down stands, up crouches", r.poses == "CSCS",
                   "the game's pose after each gesture %s (wanted CCSC; the belief after the sprint press: standing, the soldier crouched)", r.poses.c_str());
        else
            Report(w == Way::kRead ? "1b" : "1c", what, Matches(r, "CCSC") && r.g.current == stance::kCrouch && r.Taken() == stance::kCrouch && r.g.xPresses == 3,
                   "the game's pose after each gesture %s (wanted CCSC), the mod's %s; X pressed %d times (wanted 3), Z %d", r.poses.c_str(), P(r.Taken()),
                   r.g.xPresses, r.g.zPresses);
    }
}

void DeathWhileProne() {
    for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.FlickDown();  // crouched
        r.HoldDown();   // prone
        // 01:02:04 "out of the level": the soldier dies, a moment without one (01:02:05 "flicked down: crouched, from prone" then), the new soldier standing.
        r.g.alive = false;
        r.Wait(300);
        const int xBefore = r.g.xPresses, zBefore = r.g.zPresses;
        r.Stick(-1.0f, 150);
        r.Wait(1500);
        const int keysInDeath = r.g.xPresses - xBefore + r.g.zPresses - zBefore;
        r.g.Spawn(stance::kStand, 0xE5C08480u);
        r.Wait(1500);
        r.FlickDown();  // crouched
        r.FlickUp();    // standing
        if (w == Way::kOld)
            Report("2a", "the old stance through a death while prone: its down in the death (Z, from a belief of prone) taken as crouched, so the new soldier's down "
                         "does nothing and its up crouches it",
                   r.poses == "CPSC", "the game's pose after each gesture %s (wanted CPCS)", r.poses.c_str());
        else
            // (With the read, a frame may come between the new soldier's pointer and its physics read: taken as standing then, as a new soldier is.)
            Report(w == Way::kRead ? "2b" : "2c",
                   w == Way::kRead ? "a death while prone, the game's pose read: no key while there's no soldier, the new soldier stands, down and up right"
                                   : "a death while prone without the read: the new soldier taken as standing, down and up right",
                   Matches(r, "CPCS") && r.Count(stance::Ev::kStood) == 1 && r.g.zPresses == 1 && (w == Way::kNoRead || (keysInDeath == 0 && r.Count(stance::Ev::kNoSoldier) == 1)),
                   "the game's pose after each gesture %s (wanted CPCS); taken as standing for a new soldier %d time(s); Z %d (wanted 1: no prone for the new one); "
                   "keys with no soldier %d, said %d",
                   r.poses.c_str(), r.Count(stance::Ev::kStood), r.g.zPresses, keysInDeath, r.Count(stance::Ev::kNoSoldier));
    }
}

void CheckpointProne() {
    for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.Wait(500);
        r.g.Spawn(stance::kProne, 0xE5D520A0u);  // the RPG checkpoint lays the new soldier prone
        r.Wait(1500);
        r.FlickUp();
        r.FlickDown();
        r.FlickUp();
        if (w == Way::kOld)
            Report("3a", "the old stance at a checkpoint that lays the soldier prone: up does nothing", r.poses[0] == 'P',
                   "the game's pose after each gesture %s", r.poses.c_str());
        else if (w == Way::kRead)
            Report("3b", "the checkpoint's prone soldier, the game's pose read: up stands it, down crouches, up stands", Matches(r, "SCS"),
                   "the game's pose after each gesture %s (wanted SCS)", r.poses.c_str());
        else
            Report("3c", "... without the read: up does nothing (prone not known), down crouches it (X from prone), and from there right", Matches(r, "PCS"),
                   "the game's pose after each gesture %s (wanted PCS: the fallback's known limit at such a checkpoint)", r.poses.c_str());
    }
}

void ProneFromCrouch() {
    // Both ways the soldier's data may have it: the old's X after its Z lands in the game's change out of prone, lost (0) or taken (1).
    for (bool during : {false, true}) {
        for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
            Run r(w, during);
            r.FlickDown();  // crouched
            r.HoldDown();   // prone
            r.FlickUp();    // standing (the old: Z stands, then its X crouches if the game takes it in the change)
            r.FlickDown();  // crouched
            r.HoldDown();   // prone
            r.FlickDown();  // crouched (the old: Z alone, standing)
            char id[8];
            std::snprintf(id, sizeof(id), "4%c", "abcdef"[(during ? 3 : 0) + (w == Way::kOld ? 0 : w == Way::kRead ? 1 : 2)]);
            char what[200];
            if (w == Way::kOld)
                std::snprintf(what, sizeof(what), "the old stance out of a prone that came from a crouch (a change during a change %s): %s", during ? "taken" : "lost",
                              during ? "up crouches, then down stands, and down from prone stands" : "down from prone stands");
            else
                std::snprintf(what, sizeof(what), "prone from a crouch, then up and down, %s (a change during a change %s): one key each", WayName(w),
                              during ? "taken" : "lost");
            if (w == Way::kOld)
                Report(id, what, r.poses == (during ? "CPCSPS" : "CPSCPS"), "the game's pose after each gesture %s (wanted CPSCPC)", r.poses.c_str());
            else
                Report(id, what, Matches(r, "CPSCPC") && r.g.xPresses == 3 && r.g.zPresses == 3,
                       "the game's pose after each gesture %s (wanted CPSCPC); X %d, Z %d (wanted 3 and 3)", r.poses.c_str(), r.g.xPresses, r.g.zPresses);
        }
    }
}

void GameStandUps() {
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.FlickDown();  // crouched
        r.sprint = true;
        r.forward = 1.0f;  // sprinting forward: the game stands it
        r.Wait(1000);
        r.sprint = false;
        r.forward = 0.0f;
        r.Wait(500);
        const int afterSprint = r.g.target, takenAfterSprint = r.Taken();
        r.FlickDown();  // crouched again
        r.HoldDown();   // prone
        r.SprintClick();  // standing still: nothing
        const int afterClick = r.g.target, takenAfterClick = r.Taken();
        r.jump = true;  // a jump from prone stands it
        r.Wait(150);
        r.jump = false;
        r.Wait(1500);
        const int afterJump = r.g.target, takenAfterJump = r.Taken();
        r.FlickDown();
        Report(w == Way::kRead ? "5a" : "5b",
               w == Way::kRead ? "the game's own stand-ups, read: the sprint forward stands it, a sprint press prone doesn't, a jump from prone does"
                               : "... without the read: taken into the belief only as the game makes them (the stick forward over half, the jump)",
               afterSprint == stance::kStand && takenAfterSprint == stance::kStand && afterClick == stance::kProne && takenAfterClick == stance::kProne &&
                   afterJump == stance::kStand && takenAfterJump == stance::kStand && r.poses == "CCPC",
               "after the sprint forward the game %s, the mod %s; after a sprint press prone %s / %s; after the jump %s / %s; gestures %s (wanted CCPC)",
               P(afterSprint), P(takenAfterSprint), P(afterClick), P(takenAfterClick), P(afterJump), P(takenAfterJump), r.poses.c_str());
    }
}

void ChangeDuringChange() {
    for (Way w : {Way::kOld, Way::kRead}) {
        Run r(w, false);
        r.Stick(-1.0f, 700);  // held down: prone (a second's change)
        r.Wait(300);
        r.Stick(1.0f, 150);   // up while the change to prone is still under way
        r.Wait(2500);
        r.Note();
        if (w == Way::kOld)
            Report("6a", "the old stance: up during the game's change to prone is lost (the game takes no change then), the belief standing", r.poses == "P" && r.Taken() == stance::kStand,
                   "the game %s, the belief %s", r.poses.c_str(), P(r.Taken()));
        else
            Report("6b", "up during the game's change to prone, the game's pose read: its end awaited, then Z: standing", r.poses == "S" && r.g.zPresses == 2,
                   "the game %s (wanted S), Z pressed %d times (wanted 2)", r.poses.c_str(), r.g.zPresses);
    }
    {
        Run r(Way::kRead, true);  // a soldier whose data takes a change during a change: pressed at once
        r.Stick(-1.0f, 700);
        r.Stick(1.0f, 150);
        r.Wait(2500);
        r.Note();
        Report("6c", "... with the data's AllowPoseChangeDuringTransition 1: pressed without waiting, standing", r.poses == "S", "the game %s (wanted S)", r.poses.c_str());
    }
}

void ScriptedLocks() {
    {
        Run r(Way::kRead);
        r.g.allowed[stance::kCrouch] = false;  // the level's constraints: no crouching
        r.FlickDown();
        const int xLocked = r.g.xPresses;
        r.g.allowed[stance::kCrouch] = true;
        r.Wait(100);  // (the game's own ticks say it: the crouch is decided as the stick crosses now, its frame the next after this line)
        r.FlickDown();
        Report("7a", "a pose the game doesn't allow now never pressed for (said), and once allowed: crouched", r.poses == "SC" && xLocked == 0 && r.Count(stance::Ev::kNotAllowed) == 1,
               "the game %s (wanted SC), X while locked %d (wanted 0), said %d", r.poses.c_str(), xLocked, r.Count(stance::Ev::kNotAllowed));
    }
    {
        Run r(Way::kRead);
        r.g.keysRead = false;  // the RPG state: the soldier's keys not read
        r.FlickDown();
        const int xLocked = r.g.xPresses, notTaken = r.Count(stance::Ev::kNotTaken);
        const int taken = r.Taken();
        r.g.keysRead = true;
        r.FlickDown();
        Report("7b", "the game not reading the keys, read: X pressed twice, not taken, given up; the stance stays the game's; after the lock: crouched",
               r.poses == "SC" && xLocked == 2 && notTaken == 2 && taken == stance::kStand,
               "the game %s (wanted SC), X while locked %d (wanted 2), not-taken lines %d, the mod's stance then %s", r.poses.c_str(), xLocked, notTaken, P(taken));
    }
    {
        Run r(Way::kNoRead);
        r.g.keysRead = false;
        r.turn = true;  // the game turning the look itself
        r.FlickDown();
        const int xLocked = r.g.xPresses, taken = r.Taken();
        r.turn = false;
        r.g.keysRead = true;
        r.FlickDown();
        Report("7c", "... without the read, in a scripted moment: nothing sent, the belief unchanged; after it: crouched",
               r.poses == "SC" && xLocked == 0 && taken == stance::kStand && r.Count(stance::Ev::kScripted) == 1,
               "the game %s (wanted SC), X then %d (wanted 0), the belief then %s, said %d", r.poses.c_str(), xLocked, P(taken), r.Count(stance::Ev::kScripted));
    }
    {
        Run r(Way::kOld);
        r.g.keysRead = false;
        r.FlickDown();
        r.g.keysRead = true;
        r.FlickUp();
        Report("7d", "the old stance after a lock that ignored X: its belief crouched, so up crouches the standing soldier", r.poses == "SC",
               "the game %s (wanted SS)", r.poses.c_str());
    }
}

void NoRoom() {
    Run r(Way::kRead);
    r.HoldDown();  // prone
    r.g.room = false;  // crawled under something low
    r.FlickUp();
    Report("8", "no room to stand: Z refused by the game, pressed again once, given up; still prone, the mod's stance prone",
           r.poses == "PP" && r.g.zPresses == 3 && r.Count(stance::Ev::kNotTaken) == 2 && r.Taken() == stance::kProne,
           "the game %s (wanted PP), Z %d (wanted 3), not taken %d", r.poses.c_str(), r.g.zPresses, r.Count(stance::Ev::kNotTaken));
}

void HeadCrouch() {
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.headWanted = true;  // the head down: Left Ctrl held, the game crouched
        r.Wait(3000);
        const int edgesHeld = r.g.ctrlEdges, crouchedByHead = r.g.target;
        r.FlickDown();  // the stick's crouch: Left Ctrl let go, the game stands, X crouches
        const int edgesAfter = r.g.ctrlEdges;
        r.Wait(2000);    // the head still down: Left Ctrl not taken again (crouched by the stick)
        const int edgesLater = r.g.ctrlEdges;
        r.headWanted = false;
        r.Wait(500);
        r.FlickUp();
        r.headWanted = true;  // down again, standing: the head's crouch again
        r.Wait(1000);
        const int headAgain = r.g.target;
        Report(w == Way::kRead ? "9a" : "9b",
               w == Way::kRead ? "the head's real crouch, read: Left Ctrl held steady (never on and off), a flick lets it go and the game crouches by X, "
                                 "not taken again while the stick's crouch stands, again once standing"
                               : "... without the read: the same",
               crouchedByHead == stance::kCrouch && edgesHeld == 1 && edgesAfter == 2 && edgesLater == 2 && r.poses == "CS" && headAgain == stance::kCrouch,
               "crouched by the head %s, Left Ctrl's changes held %d (wanted 1), after the flick %d (wanted 2), 2 s later %d (wanted 2); gestures %s (wanted CS); "
               "the head again %s",
               P(crouchedByHead), edgesHeld, edgesAfter, edgesLater, r.poses.c_str(), P(headAgain));
    }
}

void GuardAndCutscene() {
    {
        Run r(Way::kRead);
        r.fightGuard = true;
        r.FlickDown();
        r.fightGuard = false;
        r.FlickDown();
        Report("10a", "a fist fight's prompt up: the gesture left undone (said by the caller), after it crouched", r.poses == "SC" && r.heldUps >= 1,
               "the game %s (wanted SC), held up %d", r.poses.c_str(), r.heldUps);
    }
    {
        Run r(Way::kRead);
        r.cutscene = true;
        r.FlickDown();
        r.HoldDown();
        r.cutscene = false;
        r.FlickDown();
        Report("10b", "a cutscene's camera: nothing pressed (said once), after it crouched", r.poses == "SSC" && r.Count(stance::Ev::kScripted) == 1,
               "the game %s (wanted SSC), said %d", r.poses.c_str(), r.Count(stance::Ev::kScripted));
    }
}

void Rules() {
    int right = 0, total = 0;
    for (int from = 0; from < 3; ++from)
        for (int want = 0; want < 3; ++want, ++total)
            right += stance::AfterKey(stance::KeyFor(from, want), from) == want && (from == want) == (stance::KeyFor(from, want) == stance::kNoKey);
    Report("11", "the rules: every pose to every pose by KeyFor's one key, as the game's AfterKey has it (X stand<->crouch and prone->crouch, Z into and out of prone)",
           right == total, "%d of %d", right, total);
}

// ------------------------------------------------------------- 12 the reader -------------------------------------------------------------

void Reader() {
    Game g;
    g.current = stance::kCrouch;
    g.target = stance::kProne;
    g.timer = 0.6f;
    g.allowed[2] = false;
    g.changeInTransition = true;
    Image m;
    g.Write(m);
    const poseread::Pose p = poseread::Read(m, kBase, g.soldier);
    Report("12a", "the reader on a soldier: the pose it's in, the one it changes to, the time left, the poses allowed, the data's rule", p.ok && p.current == 1 &&
           p.target == 2 && std::fabs(p.timer - 0.6f) < 1e-6f && p.allowed[0] && p.allowed[1] && !p.allowed[2] && p.changeInTransition && p.physics == g.physics,
           "ok %d, %s -> %s, %.2f s, allowed %d %d %d, change in a change %d", p.ok, P(p.current), P(p.target), p.timer, p.allowed[0], p.allowed[1], p.allowed[2],
           p.changeInTransition);
    struct Case {
        const char* what;
        poseread::Miss want;
        void (*breakIt)(Image&, const Game&);
    };
    const Case cases[] = {
        {"no soldier", poseread::Miss::kNoSoldier, nullptr},
        {"the soldier's vtable another's (a vehicle)", poseread::Miss::kSoldierType, [](Image& i, const Game& gg) { i.W32(gg.soldier, kBase + 0x1D4BD48); }},
        {"the soldier not readable", poseread::Miss::kSoldierType, [](Image& i, const Game& gg) { i.Drop(gg.soldier); }},
        {"no physics", poseread::Miss::kNoPhysics, [](Image& i, const Game& gg) { i.W32(gg.soldier + poseread::kSoldierPhysics, 0); }},
        {"the physics' vtable another's", poseread::Miss::kNoPhysics, [](Image& i, const Game& gg) { i.W32(gg.physics, kBase + poseread::kDataVtable); }},
        {"the physics not readable", poseread::Miss::kNoPhysics, [](Image& i, const Game& gg) { i.Drop(gg.physics); }},
        {"the current pose 5", poseread::Miss::kValues, [](Image& i, const Game& gg) { i.W32(gg.physics + poseread::kCurrent, 5); }},
        {"the target -1", poseread::Miss::kValues, [](Image& i, const Game& gg) { i.W32(gg.physics + poseread::kTarget, 0xFFFFFFFFu); }},
        {"the time not a number", poseread::Miss::kValues, [](Image& i, const Game& gg) { i.F32(gg.physics + poseread::kTimer, std::nanf("")); }},
        {"the time 1e6 s", poseread::Miss::kValues, [](Image& i, const Game& gg) { i.F32(gg.physics + poseread::kTimer, 1e6f); }},
        {"no data", poseread::Miss::kData, [](Image& i, const Game& gg) { i.W32(gg.physics + poseread::kData, 0); }},
        {"the data's vtable another's", poseread::Miss::kData, [](Image& i, const Game& gg) { i.W32(gg.data, kBase + poseread::kPhysicsVtable); }},
        {"the data not readable", poseread::Miss::kData, [](Image& i, const Game& gg) { i.Drop(gg.data); }},
    };
    int right = 0;
    char wrong[512] = "";
    for (const Case& c : cases) {
        Image mm;
        g.Write(mm);
        if (c.breakIt)
            c.breakIt(mm, g);
        const poseread::Pose q = poseread::Read(mm, kBase, c.breakIt ? g.soldier : 0);
        if (!q.ok && q.miss == c.want)
            ++right;
        else
            std::snprintf(wrong + std::strlen(wrong), sizeof(wrong) - std::strlen(wrong), " [%s: %s]", c.what, poseread::MissName(q.miss));
    }
    Report("12b", "the reader: every check failing alone, named (no soldier, a vehicle's vtable, no physics, not poses, a time not a time, no data, unreadable)",
           right == static_cast<int>(sizeof(cases) / sizeof(cases[0])), "%d of %zu%s", right, sizeof(cases) / sizeof(cases[0]), wrong);
}

// ------------------------------------------------------------- 13 the proofs -------------------------------------------------------------

std::vector<uint8_t> Bytes(const char* pattern, uint8_t fill = 0xCC) {
    std::vector<uint8_t> b;
    for (const char* p = pattern; *p;) {
        if (*p == ' ') {
            ++p;
            continue;
        }
        if (p[0] == '?') {
            b.push_back(fill);
        } else {
            unsigned v = 0;
            std::sscanf(p, "%2x", &v);
            b.push_back(static_cast<uint8_t>(v));
        }
        p += 2;
    }
    return b;
}

// Everything the 16 proofs read, made up where bf3.exe 1.6.0.0 has it. names: each vtable's name's address.
void ProofImage(Image& m, std::map<uint32_t, uint32_t>& names) {
    uint32_t fn = kBase + 0x1E80000, info = kBase + 0x2010000;
    const auto named = [&](uint32_t vtable, const char* name) {
        m.W32(vtable, fn);
        const uint8_t code[6] = {0xB8, static_cast<uint8_t>(info), static_cast<uint8_t>(info >> 8), static_cast<uint8_t>(info >> 16),
                                 static_cast<uint8_t>(info >> 24), 0xC3};
        m.Put(fn, code, 6);
        m.W32(info, info + 0x10);
        m.W32(info + 0x10, info + 0x20);
        m.Put(info + 0x20, name, std::strlen(name) + 1);
        names[vtable] = info + 0x20;
        fn += 0x10;
        info += 0x80;
    };
    const auto code = [&](uint32_t rva, const char* pattern) {
        const std::vector<uint8_t> b = Bytes(pattern);
        m.Put(kBase + rva, b.data(), b.size());
    };
    named(kBase + poseread::kSoldierVtable, "ClientSoldierEntity");
    named(kBase + poseread::kPhysicsVtable, "CharacterPhysicsEntity");
    named(kBase + poseread::kDataVtable, "CharacterPhysicsData");
    code(poseread::kPhysicsCtor, poseread::kPhysicsCtorBytes);
    m.W32(kBase + poseread::kPhysicsCtor + 2, kBase + poseread::kPhysicsVtable);
    code(poseread::kGetPose, poseread::kGetPoseBytes);
    code(poseread::kGetCurrentPose, poseread::kGetCurrentPoseBytes);
    code(poseread::kSetPose, poseread::kSetPoseBytes);
    code(poseread::kSetPoseAllowed, poseread::kSetPoseAllowedBytes);
    code(poseread::kSetPoseWrite, poseread::kSetPoseWriteBytes);
    code(poseread::kAllowedTest, poseread::kAllowedTestBytes);
    code(poseread::kSoldierMove, poseread::kSoldierMoveBytes);
    code(poseread::kMovePhysics, poseread::kMovePhysicsBytes);
    code(poseread::kSoldierCtor, poseread::kSoldierCtorBytes);
    code(poseread::kInputGetPose, poseread::kInputGetPoseBytes);
    code(poseread::kInputCrouch, poseread::kInputCrouchBytes);
    code(poseread::kInputCrouchRule, poseread::kInputCrouchRuleBytes);
    code(poseread::kInputProne, poseread::kInputProneBytes);
}

// Proof i not borne out by one change: a type's name, a byte of its code, the constructor's vtable.
void BreakProof(Image& m, int i, std::map<uint32_t, uint32_t>& names) {
    const auto name = [&](uint32_t vtable) { m.W8(names[vtable] + 1, 'X'); };
    const auto flip = [&](uint32_t rva, uint32_t offset) {
        uint8_t b = 0;
        m(kBase + rva + offset, &b, 1);
        m.W8(kBase + rva + offset, static_cast<uint8_t>(b ^ 0x01));
    };
    switch (i) {
    case 0: name(kBase + poseread::kSoldierVtable); break;
    case 1: name(kBase + poseread::kPhysicsVtable); break;
    case 2: name(kBase + poseread::kDataVtable); break;
    case 3: m.W32(kBase + poseread::kPhysicsCtor + 2, kBase + poseread::kPhysicsVtable + 8); break;
    case 4: flip(poseread::kGetPose, 2); break;            // (+0x81)
    case 5: flip(poseread::kGetCurrentPose, 2); break;     // (+0x7D)
    case 6: flip(poseread::kSetPose, 5); break;            // (+0x7D)
    case 7: flip(poseread::kSetPoseAllowed, 3); break;     // (+0x91)
    case 8: flip(poseread::kSetPoseWrite, 2); break;       // (+0x81)
    case 9: flip(poseread::kAllowedTest, 6); break;
    case 10: flip(poseread::kSoldierMove, 17); break;      // (+0x165)
    case 11: flip(poseread::kMovePhysics, 2); break;       // (+0x75)
    case 12: flip(poseread::kSoldierCtor, 2); break;
    case 13: flip(poseread::kInputGetPose, 3); break;      // (another call)
    case 14: flip(poseread::kInputCrouchRule, 2); break;   // (cmp ebp, 0)
    case 15: flip(poseread::kInputProne, 26); break;       // (cmp ebp, 3)
    default: break;
    }
}

struct FileImage {
    std::vector<uint8_t> bytes;
    bool operator()(uint32_t at, void* out, size_t n) const {
        if (at < kBase || at - kBase > bytes.size() || n > bytes.size() - (at - kBase))
            return false;
        std::memcpy(out, bytes.data() + (at - kBase), n);
        return true;
    }
};

bool LoadFile(const std::wstring& path, std::vector<uint8_t>& out) {
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f)
        return false;
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    out.resize(size > 0 ? static_cast<size_t>(size) : 0);
    const size_t got = out.empty() ? 0 : std::fread(out.data(), 1, out.size(), f);
    std::fclose(f);
    return got == out.size() && !out.empty();
}

std::wstring OwnFolder() {
    wchar_t self[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    std::wstring s = self;
    return s.substr(0, s.find_last_of(L"\\/") + 1);
}

void Proofs() {
    {
        Image m;
        std::map<uint32_t, uint32_t> names;
        ProofImage(m, names);
        const poseread::Proofs all = poseread::Prove(m, kBase);
        int alone = 0;
        char wrong[256] = "";
        for (int i = 0; i < poseread::kProofs; ++i) {
            Image b;
            std::map<uint32_t, uint32_t> n;
            ProofImage(b, n);
            BreakProof(b, i, n);
            const poseread::Proofs p = poseread::Prove(b, kBase);
            if (!p.ok && p.failed == i)
                ++alone;
            else
                std::snprintf(wrong + std::strlen(wrong), sizeof(wrong) - std::strlen(wrong), " %d (%s)", i, p.ok ? "borne out" : "another failed");
        }
        Report("13a", "the proofs on a made-up image: all borne out; each broken alone fails alone, named", all.ok && alone == poseread::kProofs,
               "all %s; %d of %d broken alone found%s", all.ok ? "borne out" : poseread::ProofName(all.failed), alone, poseread::kProofs, wrong);
    }
  for (const gamebuild::Build build : {gamebuild::kOriginal, gamebuild::kUpdate1210}) {
    const bool original = build == gamebuild::kOriginal;
    const wchar_t* const file = original ? L"bf3_mem.exe" : L"bf3_mem_20261210_update.exe";
    const char* const id = original ? "13b" : "13u";
    FileImage real;
    if (LoadFile(OwnFolder() + file, real.bytes) && real.bytes.size() >= 0x2000000) {
        gamebuild::Set(build);
        int borne = 0;
        char notBorne[512] = "";
        for (int i = 0; i < poseread::kProofs; ++i) {
            uint32_t at = 0;
            if (poseread::ProveOne(real, kBase, i, &at))
                ++borne;
            else
                std::snprintf(notBorne + std::strlen(notBorne), sizeof(notBorne) - std::strlen(notBorne), " %d %s (%08X)", i, poseread::ProofName(i), at);
        }
        const poseread::Proofs p = poseread::Prove(real, kBase);
        char what[300];
        std::snprintf(what, sizeof(what), "the real code (build\\%ls, %s decrypted): every one of the reader's constants borne out", file, gamebuild::Name(build));
        Report(id, what, p.ok && borne == poseread::kProofs, "%d of %d borne out%s", borne, poseread::kProofs, notBorne);
        gamebuild::Set(gamebuild::kOriginal);
    } else {
        char why[200];
        std::snprintf(why, sizeof(why), "no build\\%ls beside the test: the constants against the real code not checked", file);
        Skip(id, why);
    }
  }
}

// ------------------------------------------------------------- 15 the review's cases -------------------------------------------------------------

// The review of 7b43fdf (2026-11-19), on the game's model: a quick gesture after a key into or out of prone, a scripted moment's one press, the
// head's crouch named when a flick up does nothing, a change under way when a fight's prompt opens.
void ReviewCases() {
    // 15a, 15b: held down (Z at 0.45 s), flicked up 0.12 s after it (the owner's 01:10:10.848 and .969), the soldier's data taking no change during a
    // change (a second's change into prone): without the read the next key went 0.45 s after the first, into the change, and was refused (the soldier
    // prone, the belief standing: the toggles backwards again); now it waits for the change's end (kProneGap).
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w, false);
        r.Stick(-1.0f, 470);  // (the hold's Z at 450 ms)
        r.Wait(100);
        r.Stick(1.0f, 120);
        r.Wait(3000);
        r.Note();
        Report(w == Way::kRead ? "15a" : "15b",
               w == Way::kRead ? "held down, then up 0.12 s after the prone's Z (a soldier taking no change during a change), read: standing"
                               : "... without the read: the next key waits for the change into prone to end (kProneGap): standing, the belief the game's",
               r.poses == "S" && r.g.current == stance::kStand && r.Taken() == stance::kStand && r.g.zPresses == 2,
               "the game %s (wanted S), the mod's %s, Z %d (wanted 2)", r.poses.c_str(), P(r.Taken()), r.g.zPresses);
    }
    // 15c, 15d: out of prone by a flick up (Z, a second's change), then flicked down 0.3 s after it: crouched, by X once the change has ended. (Since
    // 2026-11-26 the hold down into prone crouches on its way, as the stick crosses: one X more, before the prone.)
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w, false);
        r.HoldDown();  // prone
        r.Stick(1.0f, 120);
        r.Wait(300);
        r.Stick(-1.0f, 120);
        r.Wait(3000);
        r.Note();
        Report(w == Way::kRead ? "15c" : "15d",
               w == Way::kRead ? "out of prone by a flick up, then down 0.3 s after it, read: X once the game's change has ended, crouched"
                               : "... without the read: the same by kProneGap, crouched, the belief the game's",
               r.poses == "PC" && r.g.current == stance::kCrouch && r.Taken() == stance::kCrouch && r.g.xPresses == 2 && r.g.zPresses == 2,
               "the game %s (wanted PC), the mod's %s; X %d (wanted 2: the hold's crouch on its way to prone, then this one), Z %d (wanted 2)",
               r.poses.c_str(), P(r.Taken()), r.g.xPresses, r.g.zPresses);
    }
    // 15e: read, a scripted moment whose game takes no keys (the game turning the look itself; its keys perhaps its own then, a quick-time event's Z):
    // one press a gesture, given up, never pressed twice (the review: two a gesture went); after the moment crouched by one X. (In a scripted moment
    // no crouch as the stick crosses down, since 2026-11-26 in play alone: the hold's one key is its Z, as before; the review of 32b5f2a.)
    {
        Run r(Way::kRead);
        r.g.keysRead = false;
        r.turn = true;
        r.FlickDown();
        r.HoldDown();
        const int xIn = r.g.xPresses, zIn = r.g.zPresses;
        int scriptedGiveUps = 0;
        for (const stance::Event& e : r.events)
            scriptedGiveUps += e.what == stance::Ev::kNotTaken && e.d == 2;
        r.turn = false;
        r.g.keysRead = true;
        r.FlickDown();
        Report("15e", "a scripted moment that takes no keys, read: one press a gesture, given up (said), never pressed twice; after it crouched",
               r.poses == "SSC" && xIn == 1 && zIn == 1 && scriptedGiveUps == 2 && r.g.xPresses == 2,
               "the game %s (wanted SSC), X %d and Z %d in the moment (wanted 1 and 1), given up there %d (wanted 2), X in all %d (wanted 2)",
               r.poses.c_str(), xIn, zIn, scriptedGiveUps, r.g.xPresses);
    }
    // 15f, 15g: a scripted moment just after going prone (the owner's log: 00:59:18.307 Z, 00:59:19.175 "the game turned the look yaw itself by 18.0
    // degrees", the game's own turn of the look as the soldier went down): read, a flick up in it still stands the soldier (its first press goes);
    // without the read nothing is sent in a scripted moment (the belief would part if the game took none), so up stands it once the moment is over.
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.HoldDown();  // prone
        r.turn = true;
        r.FlickUp();
        r.turn = false;
        r.FlickUp();
        if (w == Way::kRead)
            Report("15f", "a scripted moment just after going prone (the game's own turn of the look), read: a flick up in it still stands the soldier",
                   r.poses == "PSS" && r.g.zPresses == 2, "the game %s (wanted PSS), Z %d (wanted 2)", r.poses.c_str(), r.g.zPresses);
        else
            Report("15g", "... without the read: nothing sent in the moment (said once), the belief prone; after it up stands",
                   r.poses == "PPS" && r.Count(stance::Ev::kScripted) == 1 && r.Taken() == stance::kStand && r.g.zPresses == 2,
                   "the game %s (wanted PPS), said %d, the mod's %s, Z %d (wanted 2)", r.poses.c_str(), r.Count(stance::Ev::kScripted), P(r.Taken()),
                   r.g.zPresses);
    }
    // 15h, 15i: the head's real crouch holding the game's crouch-and-hold, a flick up: nothing pressed, and its line names the head's crouch (the review:
    // it said "already standing (the game's pose)" with the game crouched).
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.headWanted = true;
        r.Wait(2000);
        r.FlickUp();
        int named = 0, poseSaid = -1;
        for (const stance::Event& e : r.events)
            if (e.what == stance::Ev::kAlready && e.c == 1) {
                ++named;
                poseSaid = e.d;
            }
        const int wantSaid = w == Way::kRead ? stance::kCrouch : stance::kStand;  // (the game's pose, read; the belief, which the head's crouch leaves)
        Report(w == Way::kRead ? "15h" : "15i",
               w == Way::kRead ? "the head's crouch holding, a flick up, read: nothing pressed, its line names the head's crouch and the game's pose crouched"
                               : "... without the read: nothing pressed, the head's crouch named",
               r.poses == "C" && r.g.xPresses == 0 && r.g.zPresses == 0 && named == 1 && poseSaid == wantSaid,
               "the game %s (wanted C), X %d Z %d (wanted 0 0), named %d (wanted 1), the pose said %s (wanted %s)", r.poses.c_str(), r.g.xPresses,
               r.g.zPresses, named, P(poseSaid), P(wantSaid));
    }
    // 15j: a change under way (its press not taken in time) when a fist fight's prompt opens, read: given up then (the caller's "left undone" line), never
    // pressed after the prompt (the review: it was pressed once the prompt was down; without the read it was dropped already).
    {
        Run r(Way::kRead);
        r.g.keysRead = false;
        r.Stick(-1.0f, 100);  // flicked down: X
        r.Wait(200);
        r.fightGuard = true;  // the prompt opens before the 0.7 s of the press's taking are up
        r.Wait(1500);
        const int xDuring = r.g.xPresses;
        r.fightGuard = false;
        r.g.keysRead = true;  // (a press after the prompt would be taken: none must come)
        r.Wait(2500);
        r.Note();
        int guardGiveUps = 0;
        for (const stance::Event& e : r.events)
            guardGiveUps += e.what == stance::Ev::kNotTaken && e.d == 3;
        Report("15j", "a change under way when a fist fight's prompt opens, read: given up (said), never pressed after the prompt",
               r.poses == "S" && xDuring == 1 && r.g.xPresses == 1 && guardGiveUps == 1 && r.heldUps >= 1,
               "the game %s (wanted S), X by the prompt's end %d, in all %d (wanted 1 and 1), given up for the prompt %d (wanted 1), held up %d",
               r.poses.c_str(), xDuring, r.g.xPresses, guardGiveUps, r.heldUps);
    }
}

// ------------------------------------------------------------- 16 the log's lines -------------------------------------------------------------

// input.cpp's line for each change of the game's pose ("Stance: the game's pose: crouched (was standing)", poseread.h's SaidFirst and SaidNext, fed every
// read), and the line as it was before 2026-11-25: "never reached: the soldier stayed" by the new read's own +0x7C, which a change made at once has set
// to the new pose already.
struct PoseLog {
    poseread::Said said;
    int oldTarget = -1;
    std::vector<std::string> lines, oldLines;
    void Read(int current, int target) {
        char line[160];
        if (said.target < 0) {
            poseread::SaidFirst(said, current, target);
            oldTarget = target;
            return;
        }
        if (const poseread::Change c = poseread::SaidNext(said, current, target); c.say) {
            std::snprintf(line, sizeof(line), "%s (was %s%s%s)", P(c.target), P(c.was), c.neverReached ? ", never reached: the soldier stayed " : "",
                          c.neverReached ? P(c.stayed) : "");
            lines.push_back(line);
        }
        if (target != oldTarget) {
            std::snprintf(line, sizeof(line), "%s (was %s%s%s)", P(target), P(oldTarget), current != oldTarget ? ", never reached: the soldier stayed " : "",
                          current != oldTarget ? P(current) : "");
            oldLines.push_back(line);
            oldTarget = target;
        }
    }
    void Watch(Run& r) {  // every mod frame, as WatchPose: the soldier's pose read from the image
        const poseread::Pose p = poseread::Read(r.m, kBase, r.g.soldier);
        if (p.ok)
            Read(p.current, p.target);
    }
    static std::string Joined(const std::vector<std::string>& v) {
        std::string s;
        for (const std::string& l : v)
            s += (s.empty() ? "" : " | ") + l;
        return s.empty() ? "none" : s;
    }
};

void PoseLines() {
    using stance::kCrouch, stance::kProne, stance::kStand;
    {
        // The proof's (build\logs\bf3vr_1125_p114b_part1.log 16:27:54 to 16:28:01, 16:47:44 and 16:48:44): each change read with +0x7C and +0x80 both set
        // already (made at once, or ended between two reads): reached, every one.
        PoseLog log;
        const int reads[][2] = {{kStand, kStand}, {kStand, kStand}, {kProne, kProne}, {kProne, kProne}, {kCrouch, kCrouch}, {kStand, kStand}, {kStand, kStand},
                                {kProne, kProne}};
        for (const auto& r : reads)
            log.Read(r[0], r[1]);
        const std::string want = "prone (was standing) | crouched (was prone) | standing (was crouched) | prone (was standing)";
        Report("16a", "a change read with the soldier already in it (made at once: a checkpoint's prone soldier; ended between two reads): the one before was "
               "reached, no \"never reached\"", PoseLog::Joined(log.lines) == want, "%s", PoseLog::Joined(log.lines).c_str());
        Report("16b", "... the line as it was said the one before was never reached and the soldier stayed in the new pose (the proof's \"standing (was prone, "
               "never reached: the soldier stayed standing)\")",
               PoseLog::Joined(log.oldLines) != want && log.oldLines.size() == 4 && log.oldLines[3] == "prone (was standing, never reached: the soldier stayed prone)",
               "%s", PoseLog::Joined(log.oldLines).c_str());
    }
    {
        // The game's own pace (its keys at its 30 Hz, +0x80 at the press, +0x7C at the change's end), read every mod frame: four changes, each reached.
        Run r(Way::kRead);
        PoseLog log;
        r.watch = [&log](Run& run) { log.Watch(run); };
        r.FlickDown();
        r.FlickUp();
        r.HoldDown();  // (crouched as the stick crosses, then prone: since 2026-11-26)
        r.FlickUp();
        const std::string want = "crouched (was standing) | standing (was crouched) | crouched (was standing) | prone (was crouched) | standing (was prone)";
        Report("16c", "the game's own changes read every frame (the target first, the soldier's pose as the change ends): each reached", PoseLog::Joined(log.lines) == want && r.poses == "CSPS",
               "%s; the game %s (wanted CSPS)", PoseLog::Joined(log.lines).c_str(), r.poses.c_str());
    }
    {
        // Refused at its end (no room: the game puts +0x80 back to +0x7C): up from prone, something low over the soldier as it rises.
        Run r(Way::kRead);
        PoseLog log;
        r.watch = [&log](Run& run) { log.Watch(run); };
        r.HoldDown();
        r.Stick(1.0f, 150);
        r.Wait(200);
        r.g.room = false;  // (under something low now: the change to standing refused at its end)
        r.Wait(2500);
        const bool refused = !log.lines.empty() && log.lines.back() == "prone (was standing, never reached: the soldier stayed prone)";
        Report("16d", "a change refused at its end (no room to stand): the line says that target was never reached, the soldier staying prone", refused && log.lines.size() >= 4 &&
               log.lines[0] == "crouched (was standing)" && log.lines[1] == "prone (was crouched)" && log.lines[2] == "standing (was prone)", "%s",
               PoseLog::Joined(log.lines).c_str());
    }
    {
        // A change during a change (the data's AllowPoseChangeDuringTransition 1): held down, then up before the change to prone ends: prone never reached
        // (crouched on the way as the stick crossed, the soldier still crouched when up was asked).
        Run r(Way::kRead, true);
        PoseLog log;
        r.watch = [&log](Run& run) { log.Watch(run); };
        r.Stick(-1.0f, 700);
        r.Stick(1.0f, 150);
        r.Wait(2500);
        const std::string want = "crouched (was standing) | prone (was crouched) | standing (was prone, never reached: the soldier stayed crouched)";
        Report("16e", "another change asked for before the last ended: that target never reached, the soldier staying where it was", PoseLog::Joined(log.lines) == want, "%s",
               PoseLog::Joined(log.lines).c_str());
    }
}

// ------------------------------------------------------------- 17 the gestures' timing -------------------------------------------------------------

// The owner, 2026-11-26 in the headset: "make the jumping, the crouch, and the proning a bit more responsive ... zero latency or delay". When the game's
// pose (+0x80, what its toggles act on) changes after the stick first crosses (0.8, near straight), as the game's own ticks take the key (ms).
struct Seen {
    unsigned long long crossAt = 0, firstAt = 0, proneAt = 0, proneCurrentAt = 0, standAt = 0;
    int start = -1;
    void Watch(Run& r) {
        if (start < 0)
            start = r.g.target;
        if (!crossAt && (r.stickY < -0.8f || r.stickY > 0.8f) && std::fabs(r.stickX) < 0.35f * std::fabs(r.stickY))
            crossAt = r.now;
        if (crossAt && !firstAt && r.g.target != start)
            firstAt = r.now;
        if (crossAt && !proneAt && r.g.target == stance::kProne)
            proneAt = r.now;
        if (crossAt && !proneCurrentAt && r.g.current == stance::kProne)
            proneCurrentAt = r.now;
        if (crossAt && firstAt && !standAt && r.g.target == stance::kStand && start != stance::kStand)
            standAt = r.now;
    }
    long long After(unsigned long long at) const { return at && crossAt ? static_cast<long long>(at - crossAt) : -1; }
};

void GestureTiming() {
    // 17a: a flick down from standing: crouched as the stick crosses, not as it comes back (the rule before: as it came back, after the flick's length).
    {
        long long at[3] = {};
        int xs[3] = {}, zs[3] = {}, ends[3] = {}, asked[3] = {}, already[3] = {};
        for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
            Run r(w);
            r.Wait(300);
            Seen seen;
            r.watch = [&seen](Run& run) { seen.Watch(run); };
            r.FlickDown();
            const int k = static_cast<int>(w);
            at[k] = seen.After(seen.firstAt), xs[k] = r.g.xPresses, zs[k] = r.g.zPresses, ends[k] = r.g.target;
            asked[k] = r.Count(stance::Ev::kGesture), already[k] = r.Count(stance::Ev::kAlready);
        }
        // (One gesture a push: the crouch asked at the crossing, nothing more as the stick comes back, not even "already crouched".)
        Report("17a", "a flick down from standing: the game crouched as the stick crosses down, not as it comes back, one gesture (read and not)",
               at[1] >= 0 && at[1] <= 50 && at[2] >= 0 && at[2] <= 50 && at[0] >= 150 && xs[1] == 1 && xs[2] == 1 && zs[1] == 0 && zs[2] == 0 &&
                   ends[1] == stance::kCrouch && ends[2] == stance::kCrouch && asked[1] == 1 && asked[2] == 1 && already[1] == 0 && already[2] == 0,
               "crouched %lld ms after the crossing read, %lld not read (the rule before: %lld ms, the flick's 150 ms and a tick); X %d and %d, Z %d and %d; "
               "gestures %d and %d, \"already\" %d and %d (wanted 1 and 0)",
               at[1], at[2], at[0], xs[1], xs[2], zs[1], zs[2], asked[1], asked[2], already[1], already[2]);
    }
    // 17b: held down from standing: crouched at once, prone held on from it: the change into prone no later than before (Z at kHold either way).
    {
        long long first[3] = {}, prone[3] = {}, proneNow[3] = {};
        int xs[3] = {}, zs[3] = {}, ends[3] = {};
        for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
            Run r(w);
            r.Wait(300);
            Seen seen;
            r.watch = [&seen](Run& run) { seen.Watch(run); };
            r.HoldDown();
            const int k = static_cast<int>(w);
            first[k] = seen.After(seen.firstAt), prone[k] = seen.After(seen.proneAt), proneNow[k] = seen.After(seen.proneCurrentAt);
            xs[k] = r.g.xPresses, zs[k] = r.g.zPresses, ends[k] = r.g.target;
        }
        // (A soldier whose data takes a change during a change: prone all the same.)
        bool duringProne = true;
        for (Way w : {Way::kRead, Way::kNoRead}) {
            Run r(w, true);
            r.Wait(300);
            r.HoldDown();
            duringProne = duringProne && r.g.target == stance::kProne && r.g.current == stance::kProne;
        }
        // (The game takes a key at its next tick, 30 a second, seen by the mod's frame after it: up to 47 ms after the press.)
        Report("17b", "held down from standing: crouched at once, prone held on from the crouch, no later than before (read and not)",
               first[1] >= 0 && first[1] <= 50 && first[2] >= 0 && first[2] <= 50 && prone[1] >= 450 && prone[1] <= 520 && prone[2] >= 450 && prone[2] <= 520 &&
                   proneNow[1] <= proneNow[0] + 40 && proneNow[2] <= proneNow[0] + 40 && xs[1] == 1 && zs[1] == 1 && xs[2] == 1 && zs[2] == 1 &&
                   ends[1] == stance::kProne && ends[2] == stance::kProne && duringProne,
               "the game crouched %lld / %lld ms after the crossing (before: %lld, straight to prone), prone asked %lld / %lld (before %lld), in it %lld / %lld "
               "(before %lld); X %d / %d, Z %d / %d; with a change during a change taken: prone %d",
               first[1], first[2], first[0], prone[1], prone[2], prone[0], proneNow[1], proneNow[2], proneNow[0], xs[1], xs[2], zs[1], zs[2], duringProne);
    }
    // 17c, 17d: from a crouch a flick down does nothing and a hold goes prone; from prone a hold does nothing (no crouch at the crossing to undo it),
    // a flick crouches as it comes back.
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.FlickDown();  // crouched
        const int x0 = r.g.xPresses, z0 = r.g.zPresses;
        r.FlickDown();  // already
        const int xFlick = r.g.xPresses - x0, zFlick = r.g.zPresses - z0;
        r.HoldDown();  // prone
        const int xHold = r.g.xPresses - x0, zHold = r.g.zPresses - z0;
        Report(w == Way::kRead ? "17c" : "17d",
               w == Way::kRead ? "from a crouch, read: a flick down does nothing (already), a hold goes prone by Z alone"
                               : "... without the read: the same",
               r.poses == "CCP" && xFlick == 0 && zFlick == 0 && xHold == 0 && zHold == 1, "the game %s (wanted CCP); the flick X %d Z %d, the hold X %d Z %d",
               r.poses.c_str(), xFlick, zFlick, xHold, zHold);
    }
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.HoldDown();  // prone (crouched on the way)
        const int x0 = r.g.xPresses, z0 = r.g.zPresses;
        Seen seen;
        r.watch = [&seen](Run& run) { seen.Watch(run); };
        r.HoldDown();  // held down again from prone: nothing
        const int xHold = r.g.xPresses - x0, zHold = r.g.zPresses - z0;
        r.FlickDown();  // a crouch, as the stick comes back
        Report(w == Way::kRead ? "17e" : "17f",
               w == Way::kRead ? "from prone, read: held down again nothing (stays prone, no crouch at the crossing), a flick down crouches as it comes back"
                               : "... without the read: the same",
               r.poses == "PPC" && xHold == 0 && zHold == 0 && r.g.xPresses - x0 == 1, "the game %s (wanted PPC); the hold X %d Z %d, the flick X %d", r.poses.c_str(),
               xHold, zHold, r.g.xPresses - x0 - xHold);
    }
    // 17g: up from a crouch: standing as the stick crosses up, as before.
    {
        long long at[3] = {};
        for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
            Run r(w);
            r.FlickDown();
            Seen seen;
            r.watch = [&seen](Run& run) { seen.Watch(run); };
            r.FlickUp();
            at[static_cast<int>(w)] = seen.After(seen.standAt);
        }
        Report("17g", "a flick up from a crouch: standing as the stick crosses up (as before)", at[1] >= 0 && at[1] <= 50 && at[2] >= 0 && at[2] <= 50 &&
               at[0] >= 0 && at[0] <= 50, "standing %lld / %lld ms after the crossing (before: %lld)", at[1], at[2], at[0]);
    }
    // 17h: nothing by accident: a thumb resting on the stick (pushed a third down), drift, turning (sideways with some down in it), a hard diagonal.
    {
        int keys = 0;
        char what[256] = "";
        for (Way w : {Way::kRead, Way::kNoRead}) {
            Run r(w);
            r.stickY = -0.3f;
            r.Wait(5000);  // resting
            for (int f = 0; f < 360; ++f) {  // drift, 5 s
                r.stickX = f % 2 ? 0.12f : -0.12f;
                r.stickY = f % 2 ? -0.15f : 0.15f;
                r.Frame();
            }
            r.stickX = 1.0f, r.stickY = -0.4f;
            r.Wait(2000);  // turning right, the thumb a little down
            r.stickX = -1.0f, r.stickY = 0.5f;
            r.Wait(2000);  // turning left, a little up
            r.stickX = 0.9f, r.stickY = -0.85f;
            r.Wait(1000);  // a hard diagonal (its side over a third of it)
            r.stickX = r.stickY = 0.0f;
            r.Wait(1500);
            keys += r.g.xPresses + r.g.zPresses;
            std::snprintf(what + std::strlen(what), sizeof(what) - std::strlen(what), "%s X %d Z %d, the game %s; ", WayName(w), r.g.xPresses, r.g.zPresses,
                          P(r.g.target));
        }
        Report("17h", "nothing by accident: a thumb resting a third down, drift, turning with some down or up in it, a hard diagonal", keys == 0, "%s", what);
    }
    // 17i: down and straight back up from standing (0.1 s apart): crouched at once, then standing again; ends standing.
    for (Way w : {Way::kRead, Way::kNoRead}) {
        Run r(w);
        r.Stick(-1.0f, 120);
        r.Wait(100);
        r.Stick(1.0f, 120);
        r.Wait(2000);
        r.Note();
        Report(w == Way::kRead ? "17i" : "17j",
               w == Way::kRead ? "down and straight back up from standing, read: crouched at once, then standing (X twice)" : "... without the read: the same",
               r.poses == "S" && r.g.current == stance::kStand && r.g.xPresses == 2 && r.g.zPresses == 0 && r.Taken() == stance::kStand,
               "the game %s (wanted S), X %d (wanted 2), Z %d, the mod's %s", r.poses.c_str(), r.g.xPresses, r.g.zPresses, P(r.Taken()));
    }
    // 17k: the review of 32b5f2a, finding 3: sprinting forward (the left stick's click held, the stick forward over half: the game takes no crouch then)
    // a hold down presses Z alone at kHold, the game's dive into prone asked as before (32b5f2a: X at the crossing, refused, and Z after its 0.7 s
    // watch, 238 ms late); a flick, X as the stick comes back, as before (never at the crossing).
    {
        long long proneAsked[3] = {-1, -1, -1};
        int xs[3] = {}, zs[3] = {}, flickXAtCross[3] = {}, flickX[3] = {};
        for (Way w : {Way::kOld, Way::kRead, Way::kNoRead}) {
            const int k = static_cast<int>(w);
            {
                Run r(w);
                r.Wait(300);
                r.sprint = true;
                r.forward = 1.0f;
                r.Wait(100);
                Seen seen;
                r.watch = [&seen](Run& run) { seen.Watch(run); };
                r.Stick(-1.0f, 700);
                r.Wait(300);
                proneAsked[k] = seen.After(seen.proneAt);
                xs[k] = r.g.xPresses, zs[k] = r.g.zPresses;
            }
            {
                Run r(w);
                r.Wait(300);
                r.sprint = true;
                r.forward = 1.0f;
                r.Wait(100);
                r.Stick(-1.0f, 150);
                flickXAtCross[k] = r.g.xPresses;  // (the stick still down: its come-back not yet read)
                r.Wait(300);
                flickX[k] = r.g.xPresses;
            }
        }
        Report("17k", "sprinting forward: a hold presses Z alone at kHold (the dive as before), a flick X as the stick comes back (as before), read and not",
               proneAsked[1] >= 450 && proneAsked[1] <= 520 && proneAsked[2] >= 450 && proneAsked[2] <= 520 && proneAsked[0] >= 450 && proneAsked[0] <= 520 &&
                   xs[1] == 0 && xs[2] == 0 && zs[1] == 1 && zs[2] == 1 && flickXAtCross[1] == 0 && flickXAtCross[2] == 0 && flickX[1] == 1 && flickX[2] == 1,
               "the hold: prone asked %lld / %lld ms after the crossing (before: %lld), X %d / %d, Z %d / %d; the flick: X at the crossing %d / %d, as it came "
               "back %d / %d (before: %d)",
               proneAsked[1], proneAsked[2], proneAsked[0], xs[1], xs[2], zs[1], zs[2], flickXAtCross[1], flickXAtCross[2], flickX[1], flickX[2], flickX[0]);
    }
    // 17l: a scripted moment (the game turning the look) whose game takes Z but not X, read: a hold down from standing presses Z at kHold, prone (32b5f2a:
    // X at the crossing, not taken, and the prone given up with it: never pressed).
    {
        Run r(Way::kRead);
        r.Wait(300);
        r.turn = true;
        r.g.xRead = false;
        Seen seen;
        r.watch = [&seen](Run& run) { seen.Watch(run); };
        r.Stick(-1.0f, 700);
        r.Wait(1500);
        const long long asked = seen.After(seen.proneAt);
        Report("17l", "a scripted moment that takes Z but not X, read: a hold presses Z alone at kHold, prone (was never pressed)",
               asked >= 450 && asked <= 520 && r.g.xPresses == 0 && r.g.zPresses == 1 && r.g.target == stance::kProne,
               "prone asked %lld ms after the crossing, X %d (wanted 0), Z %d (wanted 1), the game %s", asked, r.g.xPresses, r.g.zPresses, P(r.g.target));
    }
    // 17m: X refused in play (no room to crouch here, prone fits): a hold down from standing: the crossing's X not taken, dropped at kHold, Z then from
    // the pose the game shows (32b5f2a: after the X's 0.7 s watch); without the read the belief took the crouch, Z from it at kHold the same.
    {
        long long asked[3] = {-1, -1, -1};
        int xs[3] = {}, zs[3] = {}, ends[3] = {};
        for (Way w : {Way::kRead, Way::kNoRead}) {
            const int k = static_cast<int>(w);
            Run r(w);
            r.Wait(300);
            r.g.room = false;
            Seen seen;
            r.watch = [&seen](Run& run) { seen.Watch(run); };
            r.Stick(-1.0f, 700);
            r.Wait(1500);
            asked[k] = seen.After(seen.proneAt), xs[k] = r.g.xPresses, zs[k] = r.g.zPresses, ends[k] = r.g.target;
        }
        Report("17m", "X refused in play (no room to crouch): the crossing's crouch dropped at kHold, Z at once, prone (was at 0.7 s), read and not",
               asked[1] >= 450 && asked[1] <= 520 && asked[2] >= 450 && asked[2] <= 520 && xs[1] == 1 && xs[2] == 1 && zs[1] == 1 && zs[2] == 1 &&
                   ends[1] == stance::kProne && ends[2] == stance::kProne,
               "prone asked %lld / %lld ms after the crossing; X %d / %d, Z %d / %d (wanted 1 each); the game %s / %s", asked[1], asked[2], xs[1], xs[2], zs[1],
               zs[2], P(ends[1]), P(ends[2]));
    }
    // 17n: stance::Standing, the click's jump at its press: standing with nothing asked (read: both the pose its toggles act on and the one it's in);
    // not crouched, prone, getting up from prone, a crouch asked, the head's crouch holding or just let go; without the read the belief.
    {
        stance::State s;
        stance::Read r;
        int right = 0, cases = 0;
        char wrong[256] = "";
        const auto check = [&](const char* what, bool want, const stance::State& st, const stance::Read& rd) {
            ++cases;
            if (stance::Standing(st, rd, 1000) == want)
                ++right;
            else
                std::snprintf(wrong + std::strlen(wrong), sizeof(wrong) - std::strlen(wrong), " [%s]", what);
        };
        check("standing, no read", true, s, r);
        r.ok = true;
        check("standing, read", true, s, r);
        stance::Read up = r;
        up.target = stance::kStand, up.current = stance::kProne;
        check("getting up from prone", false, s, up);
        stance::Read crouched = r;
        crouched.target = crouched.current = stance::kCrouch;
        check("crouched, read", false, s, crouched);
        stance::State asked = s;
        asked.want = stance::kCrouch;
        check("a crouch asked", false, asked, r);
        stance::State head = s;
        head.headWas = true;
        check("the head's crouch holding", false, head, r);
        stance::State settle = s;
        settle.headSettleUntil = 1200;
        check("the head's crouch just let go", false, settle, r);
        stance::State belief = s;
        belief.pose = stance::kProne;
        check("prone by the belief", false, belief, stance::Read{});
        belief.pose = stance::kCrouch;
        check("crouched by the belief", false, belief, stance::Read{});
        stance::State standAsked = s;
        standAsked.want = stance::kStand;
        check("standing, a stand asked (taken)", true, standAsked, r);
        Report("17n", "stance::Standing: standing with nothing asked, read or by the belief; not crouched, prone, getting up, a crouch asked, the head's crouch",
               right == cases, "%d of %d right%s", right, cases, wrong);
    }
    // 17o: the click on the game's model (finding 1, the review's probe): crouched or prone, a click held 1.1 s to recenter leaves the soldier where he
    // is, recentered at 1 s with no jump; a quick click then stands him up, as before; standing, a quick click jumps at its press. With the stance
    // taken as standing whatever it is (32b5f2a's rule) the hold stands a crouched soldier up at its press.
    {
        struct ClickRun {
            int jumps = 0, recenters = 0;
            long long jumpAt = -1, recenterAt = -1;  // ms after the press
        };
        // (input.cpp's Sync each frame: the stance as the last frame left it, the game's pose as read; the jump's Space held kJumpPressMs.)
        const auto click = [](Run& r, unsigned long long heldMs, bool asStanding) {
            inputrules::ClickState cs;
            ClickRun out;
            unsigned long long jumpUntil = 0, pressAt = 0;
            const auto step = [&](bool held) {
                inputrules::ClickIn in;
                in.nowMs = r.now;
                in.held = held;
                in.standing = asStanding || stance::Standing(r.s, r.ReadNow(), r.now);
                const inputrules::ClickOut o = inputrules::StepClick(cs, in);
                if (o.jump) {
                    if (!out.jumps++)
                        out.jumpAt = static_cast<long long>(r.now - pressAt);
                    jumpUntil = r.now + inputrules::kJumpPressMs;
                }
                if (o.recenter && !out.recenters++)
                    out.recenterAt = static_cast<long long>(r.now - pressAt);
                r.jump = r.now < jumpUntil;
                r.Frame();
            };
            for (int i = 0; i < 5; ++i)
                step(false);
            pressAt = r.now;
            for (const unsigned long long until = r.now + heldMs; r.now < until;)
                step(true);
            for (const unsigned long long until = r.now + 500; r.now < until;)
                step(false);
            r.jump = false;
            r.Wait(1500);
            return out;
        };
        bool ok = true;
        char what[640] = "";
        for (Way w : {Way::kRead, Way::kNoRead}) {
            for (int pose : {static_cast<int>(stance::kCrouch), static_cast<int>(stance::kProne)}) {
                Run r(w);
                if (pose == stance::kCrouch)
                    r.FlickDown();
                else
                    r.HoldDown();
                const ClickRun held = click(r, 1100, false);
                const int afterHold = r.g.target;
                const ClickRun quick = click(r, 100, false);
                const int afterQuick = r.g.target;
                ok = ok && afterHold == pose && held.jumps == 0 && held.recenters == 1 && held.recenterAt >= 1000 && held.recenterAt < 1014 &&
                     quick.jumps == 1 && afterQuick == stance::kStand;
                std::snprintf(what + std::strlen(what), sizeof(what) - std::strlen(what), "%s from %s: held 1.1 s %s (jumps %d, recentered at %lld ms), a "
                              "quick click: %s (jumps %d); ", w == Way::kRead ? "read" : "the belief", P(pose), P(afterHold), held.jumps, held.recenterAt,
                              P(afterQuick), quick.jumps);
            }
        }
        Run st(Way::kRead);
        st.Wait(300);
        const ClickRun standing = click(st, 100, false);
        Run b(Way::kRead);
        b.FlickDown();
        const ClickRun asBefore = click(b, 1100, true);
        Report("17o", "the click on the game's model: crouched or prone, held to recenter the soldier stays (recentered, no jump); a quick click stands him "
                      "up; standing a jump at its press; taken as standing (32b5f2a's) the hold stood him up",
               ok && standing.jumps == 1 && standing.jumpAt == 0 && asBefore.jumps == 1 && asBefore.jumpAt == 0 && b.g.target == stance::kStand,
               "%sstanding: a jump %lld ms after the press (jumps %d); 32b5f2a's rule from crouched: jumps %d at %lld ms, the game %s", what, standing.jumpAt,
               standing.jumps, asBefore.jumps, asBefore.jumpAt, P(b.g.target));
    }
}

// ------------------------------------------------------------- 18 a prompt on the crouch-and-hold -------------------------------------------------------------

// The stick's crouch-and-hold's events: begun (a 1), let go (a 0) for that why (-1 any).
int Clutches(const Run& r, int begun, int why = -1) {
    int n = 0;
    for (const stance::Event& e : r.events)
        n += e.what == stance::Ev::kClutch && e.a == begun && (why < 0 || begun || e.b == why);
    return n;
}

// Uprising's CROUCH after the dig-out (MeatMarket_LOG.txt:920, the Venice-EBX dump: Clutch, Left Ctrl held 1.0 s, 2 m round, one use): the stick's X never
// answers it (its own action, X the game's CrouchAction), and the game's Left Ctrl let go stands the soldier. The game's model counts the prompt's hold from
// a press of Left Ctrl while it's targeted.
void ClutchPrompts() {
    // 18a: standing at the prompt, flicked down: X crouches, the stick's crouch-and-hold taken once crouched, the prompt answered 1 s on; the crouch then
    // held 4 s more, never stood; flicked up: Left Ctrl let go, standing (no X for it).
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        const int usesSoon = r.g.promptUses;
        r.Wait(4000);
        const bool heldThrough = stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch && r.g.current == stance::kCrouch;
        const int changesHeld = r.g.targetChanges;
        r.FlickUp();
        Report("18a", "Uprising's CROUCH (Left Ctrl held 1.0 s), read: flicked down, X crouches, Left Ctrl held once crouched, the prompt answered, the crouch held "
                      "on, never stood; flicked up: Left Ctrl let go, standing, no X for it",
               r.poses == "CS" && usesSoon == 1 && r.g.promptUses == 1 && heldThrough && changesHeld == 1 && r.g.targetChanges == 2 && r.g.stoodCurrent == 1 &&
                   r.g.xPresses == 1 && r.g.zPresses == 0 && r.g.ctrlEdges == 2 && Clutches(r, 1) == 1 && Clutches(r, 0, 0) == 1 && !r.g.kctrl &&
                   r.Taken() == stance::kStand && r.ctrlAsKey == 0,
               "the game %s (wanted CS); the prompt used %d by the flick's end, %d in all (wanted 1, 1); held through 4 s %d; the pose's changes %d while held "
               "(wanted 1), %d in all (wanted 2), stood %d (wanted 1: the flick up's); X %d Z %d (wanted 1 0); Left Ctrl's edges %d (wanted 2); taken %d, let "
               "go for the flick up %d; Left Ctrl down at the end %d",
               r.poses.c_str(), usesSoon, r.g.promptUses, heldThrough, changesHeld, r.g.targetChanges, r.g.stoodCurrent, r.g.xPresses, r.g.zPresses,
               r.g.ctrlEdges, Clutches(r, 1), Clutches(r, 0, 0), r.g.kctrl);
    }
    // 18b: held down from the crouch-and-hold: Z with Left Ctrl down, prone, then Left Ctrl let go (the soldier stays prone, never stood); up: Z, standing.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(2000);
        r.g.promptOn = false;  // (crawled on, out of its reach)
        r.HoldDown();
        const bool proneLetGo = !r.g.kctrl && r.g.target == stance::kProne && r.g.current == stance::kProne;
        r.FlickUp();
        Report("18b", "held down with the crouch-and-hold down: Z taken with Left Ctrl down, prone, Left Ctrl let go once prone (never stood); up: Z, standing",
               r.poses == "CPS" && proneLetGo && r.g.zPresses == 2 && r.g.xPresses == 1 && r.g.ctrlEdges == 2 && r.g.stoodCurrent == 1 &&
                   Clutches(r, 0, 1) == 1 && Clutches(r, 0) == 1 && r.ctrlAsKey == 0,
               "the game %s (wanted CPS); prone with Left Ctrl up %d; Z %d X %d (wanted 2 1); Left Ctrl's edges %d (wanted 2); stood %d (wanted 1: the last "
               "flick's); let go for prone %d, let go in all %d",
               r.poses.c_str(), proneLetGo, r.g.zPresses, r.g.xPresses, r.g.ctrlEdges, r.g.stoodCurrent, Clutches(r, 0, 1), Clutches(r, 0));
    }
    // 18c: crouched already as the prompt comes into reach: the crouch-and-hold taken with no gesture, the prompt answered, the pose never changed; out of
    // its reach the crouch held on; flicked up, standing.
    {
        Run r(Way::kRead);
        r.FlickDown();
        r.Wait(1000);
        const int edgesBefore = r.g.ctrlEdges;
        r.g.promptOn = true;  // (walked into its reach crouched)
        r.Wait(2000);
        const int uses = r.g.promptUses, changes = r.g.targetChanges;
        r.g.promptOn = false;
        r.Wait(2000);
        const bool still = stance::ClutchHeld(r.s) && r.g.target == stance::kCrouch;
        r.FlickUp();
        Report("18c", "crouched already as the prompt comes into reach: Left Ctrl held with no gesture, the prompt answered, the pose unchanged; out of its reach "
                      "held on; flicked up: standing",
               edgesBefore == 0 && uses == 1 && changes == 1 && still && r.poses == "CS" && r.g.xPresses == 1 && r.g.ctrlEdges == 2 && Clutches(r, 1) == 1,
               "Left Ctrl's edges before the prompt %d (wanted 0); used %d (wanted 1); the pose's changes by then %d (wanted 1); held out of its reach %d; the "
               "game %s (wanted CS); X %d (wanted 1); Left Ctrl's edges %d (wanted 2)",
               edgesBefore, uses, changes, still, r.poses.c_str(), r.g.xPresses, r.g.ctrlEdges);
    }
    // 18d: the game's own stand-up with it held (the sprint forward): let go at once (said why), standing; the prompt used, a flick down crouches by X.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(1000);
        r.sprint = true;
        r.forward = 1.0f;
        r.Wait(800);
        r.sprint = false;
        r.forward = 0.0f;
        r.Wait(500);
        const bool letGo = !r.g.kctrl && !stance::ClutchHeld(r.s) && r.g.target == stance::kStand;
        r.FlickDown();
        Report("18d", "the game's own stand-up with the crouch-and-hold down (the sprint forward): let go (said why), standing; then a flick down: X, crouched",
               letGo && Clutches(r, 0, 2) == 1 && r.poses == "CC" && r.g.xPresses == 2 && Clutches(r, 1) == 1,
               "let go after the sprint %d, said for the game's own change %d (wanted 1); the game %s (wanted CC); X %d (wanted 2); taken %d (wanted 1: the "
               "prompt used)",
               letGo, Clutches(r, 0, 2), r.poses.c_str(), r.g.xPresses, Clutches(r, 1));
    }
    // 18e: a death with it held: let go with no soldier (said), no key while there's none; the new soldier standing, Left Ctrl up.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(500);
        const int keysBefore = r.g.xPresses + r.g.zPresses;
        r.g.alive = false;
        r.Wait(600);
        const bool upInDeath = !r.g.kctrl;
        r.g.promptOn = false;
        r.g.Spawn(stance::kStand, 0xE5C08480u);
        r.Wait(1500);
        Report("18e", "a death with the crouch-and-hold down: let go with no soldier (said), no stance key then; the new soldier standing, Left Ctrl up",
               upInDeath && Clutches(r, 0, 4) == 1 && r.g.xPresses + r.g.zPresses == keysBefore && r.g.target == stance::kStand && !r.g.kctrl,
               "Left Ctrl up in the death %d; let go for no soldier %d (wanted 1); stance keys in it %d (wanted 0); the new soldier %s",
               upInDeath, Clutches(r, 0, 4), r.g.xPresses + r.g.zPresses - keysBefore, P(r.g.target));
    }
    // 18f: no prompt: crouch and stand by X as ever, Left Ctrl never pressed (nothing changed away from these prompts).
    {
        Run r(Way::kRead);
        r.FlickDown();
        r.Wait(3000);
        r.FlickUp();
        r.HoldDown();
        r.FlickUp();
        // (The hold from standing crouches as the stick crosses down, then Z at kHold from the crouch: main's gestures' timing, 2026-11-26, row 17;
        // before it the hold pressed Z alone, X 2.)
        Report("18f", "no prompt on the crouch-and-hold: the stick's X and Z as ever, Left Ctrl never pressed",
               r.poses == "CSPS" && r.g.ctrlEdges == 0 && Clutches(r, 1) == 0 && r.g.xPresses == 3 && r.g.zPresses == 2,
               "the game %s (wanted CSPS); Left Ctrl's edges %d (wanted 0); X %d Z %d (wanted 3 2: the hold's crouch at the crossing)", r.poses.c_str(),
               r.g.ctrlEdges, r.g.xPresses, r.g.zPresses);
    }
    // 18g: without the read: nothing of this (Left Ctrl never pressed, the prompt left as before), X as ever.
    {
        Run r(Way::kNoRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(3000);
        r.FlickUp();
        Report("18g", "without the game's pose read: no crouch-and-hold (Left Ctrl never pressed, the prompt left unanswered as before), X down and up",
               r.poses == "CS" && r.g.ctrlEdges == 0 && r.g.promptUses == 0 && Clutches(r, 1) == 0 && r.g.xPresses == 2,
               "the game %s (wanted CS); Left Ctrl's edges %d (wanted 0); used %d (wanted 0); X %d (wanted 2)", r.poses.c_str(), r.g.ctrlEdges, r.g.promptUses,
               r.g.xPresses);
    }
    // 18h: everything let go: with bf3 in front and the headset off (keepClutch) the crouch-and-hold stays; bf3 not in front, it goes (the soldier then
    // stands as the game reads the key let go: the known cost, never a key held into another window).
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(500);
        stance::LetGo(r.s, true);
        const bool kept = stance::ClutchHeld(r.s);
        r.Wait(500);
        const bool keptCrouched = r.g.kctrl && r.g.target == stance::kCrouch;
        stance::LetGo(r.s);
        const bool dropped = !stance::ClutchHeld(r.s);
        r.Wait(1000);
        Report("18h", "everything let go: kept with bf3 in front (the headset off), crouched; dropped otherwise (Left Ctrl let go, the game stands)",
               kept && keptCrouched && dropped && !r.g.kctrl && r.g.target == stance::kStand,
               "kept %d, crouched with it %d; dropped %d; Left Ctrl down after %d; the game %s", kept, keptCrouched, dropped, r.g.kctrl, P(r.g.target));
    }
    // 18i: a fist fight's prompt and a cutscene with it held: nothing pressed or let go (a flick up in the fight's prompt left undone), crouched all the while;
    // after them a flick up stands.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(1500);
        r.fightGuard = true;
        r.FlickUp();
        r.fightGuard = false;
        r.cutscene = true;
        r.Wait(1000);
        r.cutscene = false;
        const bool still = stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch;
        r.FlickUp();
        Report("18i", "a fight's prompt and a cutscene with the crouch-and-hold down: nothing let go (the flick up in the prompt left undone), crouched; after: up",
               still && r.poses == "CCS" && r.heldUps >= 1 && r.g.ctrlEdges == 2 && r.g.stoodCurrent == 1,
               "held and crouched through %d; the game %s (wanted CCS); held up %d; Left Ctrl's edges %d (wanted 2); stood %d (wanted 1)", still,
               r.poses.c_str(), r.heldUps, r.g.ctrlEdges, r.g.stoodCurrent);
    }
    // 18j: the head's real crouch at the prompt: its own Left Ctrl answers it; the stick's crouch-and-hold never taken over it.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.headWanted = true;
        r.Wait(2500);
        Report("18j", "the head's real crouch at the prompt: its own Left Ctrl answers it, the stick's crouch-and-hold not taken (the head's holds the key)",
               r.g.promptUses == 1 && Clutches(r, 1) == 0 && r.g.target == stance::kCrouch && r.g.ctrlEdges == 1,
               "used %d (wanted 1); the stick's taken %d (wanted 0); the game %s; Left Ctrl's edges %d (wanted 1)", r.g.promptUses, Clutches(r, 1), P(r.g.target),
               r.g.ctrlEdges);
    }
    // 18k: no room to stand (under the wreck): flicked up, Left Ctrl let go, the game's stand refused at its end (no room): crouched, never stood; the
    // prompt used, nothing taken again.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(2000);
        r.g.room = false;
        r.FlickUp();
        r.Wait(2000);
        Report("18k", "no room to stand: flicked up, Left Ctrl let go, the game's stand refused at its end: crouched, never stood, Left Ctrl up",
               r.g.target == stance::kCrouch && r.g.current == stance::kCrouch && r.g.stoodCurrent == 0 && !r.g.kctrl && r.Taken() == stance::kCrouch,
               "the game %s / %s (wanted crouched); stood %d (wanted 0); Left Ctrl down %d; the mod's %s", P(r.g.target), P(r.g.current), r.g.stoodCurrent,
               r.g.kctrl, P(r.Taken()));
    }
    // 18l: prone not read (the wreck's restriction once the prompt is answered: Prone off): held down, Z pressed, not taken, again, given up; Left Ctrl held
    // on, crouched, never stood.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(2000);
        r.g.zRead = false;
        r.HoldDown();
        r.Wait(1500);
        Report("18l", "prone not read (a restriction): Z pressed twice, given up; the crouch-and-hold held on, crouched, never stood",
               r.g.zPresses == 2 && stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch && r.g.stoodCurrent == 0 &&
                   r.Count(stance::Ev::kNotTaken) == 2,
               "Z %d (wanted 2); held %d, Left Ctrl down %d; the game %s; stood %d (wanted 0); not taken %d (wanted 2)", r.g.zPresses, stance::ClutchHeld(r.s),
               r.g.kctrl, P(r.g.target), r.g.stoodCurrent, r.Count(stance::Ev::kNotTaken));
    }
    // 18m: a press prompt on the crouch-and-hold (HoldToInteractTime 0): answered by the hold's press.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.g.promptHold = 0.0f;
        r.FlickDown();
        Report("18m", "a press prompt on the crouch-and-hold (hold 0): answered as Left Ctrl goes down", r.g.promptUses == 1 && Clutches(r, 1) == 1,
               "used %d (wanted 1)", r.g.promptUses);
    }
    // 18n: flicked up before the prompt's 1 s: standing, the prompt not used; down again: crouched, held, used.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.Stick(-1.0f, 150);
        r.Wait(700);  // (crouched, Left Ctrl down a moment)
        const bool heldEarly = stance::ClutchHeld(r.s);
        r.FlickUp();
        const int usesUp = r.g.promptUses;
        r.FlickDown();
        r.Wait(1000);
        Report("18n", "up before the prompt's second: standing, not used; down again: held, used",
               heldEarly && usesUp == 0 && r.poses == "SC" && r.g.promptUses == 1 && stance::ClutchHeld(r.s) && Clutches(r, 1) == 2,
               "held early %d; used at the flick up %d (wanted 0), in all %d (wanted 1); the game %s (wanted SC); taken %d (wanted 2)", heldEarly, usesUp,
               r.g.promptUses, r.poses.c_str(), Clutches(r, 1));
    }
    // 18o: the game's pose not read with it down: 0.2 s, held on (the soldier crouched); 2 s (a vehicle's seat, no soldier read as one), let go after 1.5 s
    // (said), the belief standing as Left Ctrl let go leaves a soldier on foot; read again: standing, the stance the game's.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.readLost = true;
        r.Wait(200);
        const bool shortKept = stance::ClutchHeld(r.s) && r.g.kctrl;
        r.readLost = false;
        r.Wait(500);
        r.readLost = true;
        r.Wait(1400);
        const bool keptAt14 = stance::ClutchHeld(r.s);
        r.Wait(600);
        const bool letGo = !stance::ClutchHeld(r.s) && Clutches(r, 0, 5) == 1;
        r.readLost = false;
        r.Wait(1000);
        Report("18o", "the pose not read with the crouch-and-hold down: 0.2 s held on; 1.5 s let go (a vehicle's seat: said), standing; read again, the game's",
               shortKept && keptAt14 && letGo && !r.g.kctrl && r.g.target == stance::kStand && r.Taken() == stance::kStand,
               "kept through 0.2 s %d, at 1.4 s %d; let go by 2 s %d; Left Ctrl down %d; the game %s, the mod's %s", shortKept, keptAt14, letGo, r.g.kctrl,
               P(r.g.target), P(r.Taken()));
    }
}

// ------------------------------------------------------- 19 the review of 7f71e28 (2026-11-25) -------------------------------------------------------

// The stick's crouch-and-hold let go only for its own ends, never for a glitch's, and never held on for good: the VR session lost (input.cpp's LetGo
// kept Left Ctrl down for the rest of the run), the controllers not read (its own ends unwatched), the read lost right after the held-down Z (a second
// Z stood the prone soldier), a frame without a soldier or the same soldier found anew (let go: standing, in Uprising's patrol area the mission fails).
void ClutchReview() {
    // 19a: the VR session lost for good with it held (SteamVR closed or crashed, the headset's link gone: g_failed, LetGo every frame from then, Sync
    // never again): Left Ctrl let go at once with bf3 in front, standing (the game's rule); the headset off a moment before it (the session able to come
    // back): kept, crouched, nothing pressed.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(1500);
        r.Away(3000, true, false);
        const bool keptOff = stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch && r.g.current == stance::kCrouch && r.g.stoodCurrent == 0;
        r.Away(100, true, true);
        const bool lostLetGo = !stance::ClutchHeld(r.s) && !r.g.kctrl;
        r.Away(10000, true, true);
        Report("19a", "the VR session lost for good with the crouch-and-hold down and bf3 in front: Left Ctrl let go at once (it stayed down for the rest of "
                      "the run), standing; the headset off a moment before: kept, crouched",
               keptOff && lostLetGo && !r.g.kctrl && r.g.target == stance::kStand && r.g.ctrlEdges == 2 && r.awayPresses == 0,
               "kept with the headset off %d; let go within 0.1 s of the loss %d; Left Ctrl down 10 s on %d (wanted 0); the game %s; Left Ctrl's edges %d "
               "(wanted 2); keys pressed away %d (wanted 0)",
               keptOff, lostLetGo, r.g.kctrl, P(r.g.target), r.g.ctrlEdges, r.awayPresses);
    }
    // 19b: kept with the headset off and bf3 in front, its own ends still watched on the game's reads: a death (no soldier 0.6 s) lets it go, Left Ctrl up
    // before the next soldier, who stands with it up; the game's own change of pose (a scripted stand) lets it go; bf3 not in front lets it go. It stayed
    // down till the controllers were read again (a death with the headset off: Left Ctrl held into the next soldier).
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(1500);
        r.Away(1000, true, false);
        r.g.alive = false;
        r.Away(600, true, false);
        const bool upInDeath = !r.g.kctrl && !stance::ClutchHeld(r.s);
        r.g.promptOn = false;
        r.g.Spawn(stance::kStand, 0xE5C08480u);
        r.Away(1500, true, false);
        const bool death = upInDeath && Clutches(r, 0, 4) == 1 && !r.g.kctrl && r.g.target == stance::kStand && r.awayPresses == 0;
        Run q(Way::kRead);
        q.g.promptOn = true;
        q.FlickDown();
        q.Wait(1500);
        q.Away(500, true, false);
        q.g.SetPose(stance::kStand, false, false, false);  // (a scripted pose: the game stands the soldier itself)
        q.Away(1500, true, false);
        const bool own = !stance::ClutchHeld(q.s) && !q.g.kctrl && Clutches(q, 0, 2) == 1 && q.g.target == stance::kStand && q.awayPresses == 0;
        Run b(Way::kRead);
        b.g.promptOn = true;
        b.FlickDown();
        b.Wait(1500);
        b.Away(500, true, false);
        const bool keptFront = stance::ClutchHeld(b.s) && b.g.kctrl;
        b.Away(100, false, false);
        const bool front = keptFront && !stance::ClutchHeld(b.s) && !b.g.kctrl;
        Report("19b", "kept with the headset off, its own ends still watched: a death lets it go (up before the next soldier, who stands), the game's own "
                      "stand lets it go, bf3 not in front lets it go; nothing pressed meanwhile",
               death && own && front,
               "the death: up in it %d, let go for no soldier %d (wanted 1), Left Ctrl down after %d, the new soldier %s, keys pressed %d; the game's own "
               "stand: held %d, Left Ctrl down %d, let go for it %d (wanted 1), the game %s; bf3 not in front: kept before %d, let go %d",
               upInDeath, Clutches(r, 0, 4), r.g.kctrl, P(r.g.target), r.awayPresses, stance::ClutchHeld(q.s), q.g.kctrl, Clutches(q, 0, 2), P(q.g.target),
               keptFront, front);
    }
    // 19c: held down with it down, the game's pose not read right after the Z goes (0.3, 0.7, 1.2 and 2 s): one Z, prone, never stood; Left Ctrl let go
    // once prone (the read back shows it, or 1.5 s on that Z taken as done). Its let-go taken as the stand pressed Z again 0.6 s on: 1.2 s and 2 s stood
    // the prone soldier (the review's probe).
    {
        int right = 0;
        std::string first;
        for (const unsigned long long lost : {300ull, 700ull, 1200ull, 2000ull}) {
            Run r(Way::kRead);
            r.g.promptOn = true;
            r.FlickDown();
            r.Wait(2000);
            r.stickY = -1.0f;
            for (int i = 0; i < 200 && !r.g.kz; ++i)
                r.Frame();
            const bool zWent = r.g.kz && r.g.kctrl;
            r.readLost = true;
            r.stickY = 0.0f;
            r.Wait(lost);
            r.readLost = false;
            r.Wait(2500);
            const bool ok = zWent && r.g.zPresses == 1 && r.g.target == stance::kProne && r.g.current == stance::kProne && r.g.stoodCurrent == 0 &&
                            !r.g.kctrl && !stance::ClutchHeld(r.s) && Clutches(r, 0, 1) == 1 && r.Taken() == stance::kProne;
            right += ok;
            if (!ok && first.empty()) {
                char text[300];
                std::snprintf(text, sizeof(text), "the read lost %llu ms: Z with Left Ctrl down %d, Z %d (wanted 1), the game %s / %s, stood %d, Left Ctrl down "
                              "%d, held %d, let go for prone %d, the mod's %s",
                              lost, zWent, r.g.zPresses, P(r.g.target), P(r.g.current), r.g.stoodCurrent, r.g.kctrl, stance::ClutchHeld(r.s),
                              Clutches(r, 0, 1), P(r.Taken()));
                first = text;
            }
        }
        Report("19c", "held down with the crouch-and-hold down, the pose not read right after the Z (0.3, 0.7, 1.2, 2 s): one Z, prone, never stood, Left "
                      "Ctrl let go once prone",
               right == 4, "%d of 4 right%s%s", right, first.empty() ? "" : "; the first wrong: ", first.c_str());
    }
    // 19d: a frame and then 0.2 s with no soldier read (the soldier alive in the game: a read's glitch), and the same soldier found anew (god.cpp's serial
    // alone) still read crouched: kept, crouched, never stood (each let it go, and the game stood the soldier: in the patrol area the mission fails a
    // second later); another soldier's object at once (a new life with no frame between): let go there, as before.
    {
        Run r(Way::kRead);
        r.g.promptOn = true;
        r.FlickDown();
        r.Wait(1500);
        r.soldierLost = true;
        r.Frame();
        r.soldierLost = false;
        r.Wait(500);
        const bool oneFrame = stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch && r.g.stoodCurrent == 0;
        r.soldierLost = true;
        r.Wait(200);
        r.soldierLost = false;
        r.Wait(500);
        const bool fifth = stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch && r.g.stoodCurrent == 0;
        ++r.g.serial;
        r.Wait(500);
        const bool anew = stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch && r.g.stoodCurrent == 0 && Clutches(r, 0) == 0;
        r.g.Spawn(stance::kCrouch, 0xE5C08480u);
        r.Wait(500);
        const bool another = !stance::ClutchHeld(r.s) && !r.g.kctrl && Clutches(r, 0, 3) == 1;
        Report("19d", "a frame and 0.2 s with no soldier read, the same soldier found anew still crouched: the crouch-and-hold kept, crouched, never stood; "
                      "another soldier's object: let go",
               oneFrame && fifth && anew && another,
               "a frame: kept %d; 0.2 s: kept %d; the same soldier anew: kept %d; another soldier: let go %d (let go in all %d, for a new soldier %d; "
               "the game %s, stood %d)",
               oneFrame, fifth, anew, another, Clutches(r, 0), Clutches(r, 0, 3), P(r.g.target), r.g.stoodCurrent);
    }
}

// ------------------------------------------------------- 20 the recheck of 76a4ba2 (2026-11-25) -------------------------------------------------------

// A source file as text, its line ends without CRs (empty: not there; run from the project's folder).
std::string ReadText(const wchar_t* path) {
    std::vector<uint8_t> b;
    if (!LoadFile(path, b))
        return std::string();
    std::string s(b.begin(), b.end());
    s.erase(std::remove(s.begin(), s.end(), '\r'), s.end());
    return s;
}

// The runtime's results the model's away frames are given (openxr.h's, as inputrules.h has the two lost ones).
constexpr int kXrTimeoutExpired = 1, kXrSessionNotFocused = 8, kXrRuntimeFailure = -2;

// The head's real crouch across everything let go: input.cpp's crouch mapping held it on by g_headCrouchDown, which only the mapping loop writes,
// where main went by the mapping's own key (m.down), which everything let go (ReleaseAll) lets go too; the VR session lost by its calls' results alone,
// with no loss event (xr_runtime.cpp's g_failed false); input.cpp's lines.
void Recheck() {
    // 20a: the head's crouch holding Left Ctrl (crouched), the controllers not read 2 s with bf3 in front (the headset off, the dashboard: everything let
    // go, Left Ctrl up, the game stands the soldier), the game laying a new soldier prone meanwhile (a checkpoint's, as Operation Swordbreaker's RPG),
    // then the controllers back with the head still low: prone, no Left Ctrl after the return (the head's crouch begun again only from standing). By
    // g_headCrouchDown it was held on at once and the prone soldier came up to a crouch (the recheck's probe: one edge, crouched).
    {
        Run r(Way::kRead);
        r.headWanted = true;
        r.Wait(1000);
        const bool crouched = r.g.target == stance::kCrouch && r.g.kctrl && r.g.ctrlEdges == 1;
        r.Away(1000, true, false);
        const bool letGo = !r.g.kctrl && r.g.target == stance::kStand;
        r.g.Spawn(stance::kProne, 0xE5D80000u);
        r.Away(1000, true, false);
        const int edges = r.g.ctrlEdges;
        r.Wait(2000);
        Report("20a", "the head's crouch across everything let go, the game laying a new soldier prone meanwhile (a checkpoint's), back with the head still "
                      "low: prone, no Left Ctrl (begun again only from standing; it was held on at once and the soldier came up to a crouch)",
               crouched && letGo && r.g.target == stance::kProne && r.g.current == stance::kProne && r.g.ctrlEdges == edges && !r.g.kctrl &&
                   r.Taken() == stance::kProne && r.awayPresses == 0,
               "crouched by the head %d; let go away %d; 2 s after the return the game %s / %s (wanted prone), Left Ctrl's edges after the return %d (wanted "
               "0), down %d; the mod's %s",
               crouched, letGo, P(r.g.target), P(r.g.current), r.g.ctrlEdges - edges, r.g.kctrl, P(r.Taken()));
    }
    // 20b: the same with the soldier left standing by the let-go (no new soldier): back with the head still low, the head's crouch begun again at once
    // (one fresh press: crouched), as main's.
    {
        Run r(Way::kRead);
        r.headWanted = true;
        r.Wait(1000);
        r.Away(2000, true, false);
        const bool stood = !r.g.kctrl && r.g.target == stance::kStand && r.g.ctrlEdges == 2;
        r.Wait(1000);
        Report("20b", "the head's crouch across everything let go, the soldier stood by it: back with the head still low, one fresh Left Ctrl, crouched",
               stood && r.g.ctrlEdges == 3 && r.g.kctrl && r.g.target == stance::kCrouch && r.g.current == stance::kCrouch,
               "stood away %d; Left Ctrl's edges %d (wanted 3), down %d; the game %s / %s (wanted crouched)", stood, r.g.ctrlEdges, r.g.kctrl, P(r.g.target),
               P(r.g.current));
    }
    // 20c: the crouch mapping's key kept through the frames away (Sync's out of focus with the stand-in on and bf3 in front: ReleaseAll's keepCrouch):
    // the head's crouch held on at the return, no new press, crouched all the while (the mapping's key still down: as main's m.down).
    {
        Run r(Way::kRead);
        r.headWanted = true;
        r.Wait(1000);
        r.Away(2000, true, false, true);
        const bool kept = r.g.kctrl && r.g.target == stance::kCrouch;
        r.Wait(1000);
        Report("20c", "the crouch mapping's key kept through the frames away (the stand-in's): held on at the return, no new press, crouched",
               kept && r.g.ctrlEdges == 1 && r.g.kctrl && r.g.target == stance::kCrouch && r.g.stoodCurrent == 0,
               "kept away %d; Left Ctrl's edges %d (wanted 1), down %d; the game %s, stood %d (wanted 0)", kept, r.g.ctrlEdges, r.g.kctrl, P(r.g.target),
               r.g.stoodCurrent);
    }
    // 20d: the VR session lost by its calls' results alone (SteamVR crashed, the headset's link gone: xrWaitFrame, xrBeginFrame or xrSyncActions return
    // XR_ERROR_SESSION_LOST, or XR_ERROR_INSTANCE_LOST, every frame with no loss event: g_failed false) with the stick's crouch-and-hold down and bf3 in
    // front: Left Ctrl let go at once, standing (it stayed down till a death, another soldier or Alt-Tab); before it, results of a session able to come
    // back (the headset off: XR_SESSION_NOT_FOCUSED; a timeout; a runtime's failure): kept, crouched; Left Ctrl up 5 s on with the results no longer
    // saying so (lost for good); the loss event alone, as 19a.
    {
        int right = 0;
        std::string first;
        for (int which = 0; which < 3; ++which) {
            Run r(Way::kRead);
            r.g.promptOn = true;
            r.FlickDown();
            r.Wait(1500);
            r.AwayResult(2000, kXrSessionNotFocused);
            r.AwayResult(300, kXrTimeoutExpired);
            r.AwayResult(300, kXrRuntimeFailure);
            const bool keptOff = stance::ClutchHeld(r.s) && r.g.kctrl && r.g.target == stance::kCrouch && r.g.current == stance::kCrouch;
            if (which < 2)
                r.AwayResult(100, which == 0 ? inputrules::kXrSessionLost : inputrules::kXrInstanceLost);
            else
                r.AwayResult(100, kXrSessionNotFocused, true);  // (the loss event, g_failed)
            const bool lostLetGo = !stance::ClutchHeld(r.s) && !r.g.kctrl;
            r.AwayResult(5000, kXrSessionNotFocused);
            const bool ok = keptOff && lostLetGo && !r.g.kctrl && r.g.target == stance::kStand && r.g.ctrlEdges == 2 && r.awayPresses == 0;
            right += ok;
            if (!ok && first.empty()) {
                char text[300];
                std::snprintf(text, sizeof(text), "%s: kept with the headset off %d; let go within 0.1 s of the loss %d; Left Ctrl down 5 s on %d (wanted 0); "
                              "the game %s; Left Ctrl's edges %d (wanted 2); keys pressed away %d (wanted 0)",
                              which == 0 ? "XR_ERROR_SESSION_LOST" : which == 1 ? "XR_ERROR_INSTANCE_LOST" : "the loss event", keptOff, lostLetGo, r.g.kctrl,
                              P(r.g.target), r.g.ctrlEdges, r.awayPresses);
                first = text;
            }
        }
        Report("20d", "the VR session lost by its calls' results alone (XR_ERROR_SESSION_LOST, XR_ERROR_INSTANCE_LOST every frame, no loss event) with the "
                      "crouch-and-hold down and bf3 in front: Left Ctrl let go at once, standing; the headset off, a timeout, a runtime's failure before: kept",
               right == 3, "%d of 3 right (the session's loss, the instance's, the loss event)%s%s", right, first.empty() ? "" : "; the first wrong: ",
               first.c_str());
    }
    // 20e: input.cpp's crouch mapping runs the model's rule (word for word: no test compiles it): the head's crouch held on by headWas, the mapping's key
    // as last left and not the stick's, taken before g_crouchForClutch is written; never by g_headCrouchDown.
    {
        const std::string input = ReadText(L"src\\input.cpp");
        if (input.empty()) {
            Skip("20e", "input.cpp's crouch mapping (src\\input.cpp not there: run from the project's folder)");
        } else {
            const size_t was = input.find("            const bool headWas = m.down && !g_crouchForClutch;\n"
                                          "            if (!clutchKey && g_crouchForClutch)\n"
                                          "                g_clutchUpAt = at;\n"
                                          "            g_crouchForClutch = clutchKey;\n"
                                          "            const bool head = !seated && headmove::CrouchWanted() && (headWas ? stance::HeadMayHold(g_stanceState)\n"
                                          "                                                                              : stance::HeadMayStart(g_stanceState) && at - g_clutchUpAt >= 100);\n"
                                          "            down = head || clutchKey;\n");
            const size_t clutch = input.find("            clutchKey = !seated && stance::ClutchHeld(g_stanceState);\n");
            const bool stale = input.find("g_headCrouchDown ? stance::HeadMayHold") != std::string::npos ||
                               input.find("g_headCrouchDown ? stance::HeadMayStart") != std::string::npos;
            const bool letGo = input.find("            Press(m, false), m.down = false;\n") != std::string::npos;
            Report("20e", "input.cpp's crouch mapping as the model's: held on by the mapping's key as last left and not the stick's (headWas, m.down, which "
                          "ReleaseAll lets go), taken before g_crouchForClutch is written; never by g_headCrouchDown",
                   was != std::string::npos && clutch != std::string::npos && clutch < was && !stale && letGo,
                   "the rule's lines %s; after the stick's key is read %d; picked by g_headCrouchDown anywhere %d (wanted 0); ReleaseAll's let-go of the "
                   "mappings %d",
                   was != std::string::npos ? "found" : "NOT found", clutch < was, stale, letGo);
        }
    }
}

}  // namespace

int main() {
    const auto start = std::chrono::steady_clock::now();
    OwnersSequence();
    DeathWhileProne();
    CheckpointProne();
    ProneFromCrouch();
    GameStandUps();
    ChangeDuringChange();
    ScriptedLocks();
    NoRoom();
    HeadCrouch();
    GuardAndCutscene();
    Rules();
    Reader();
    Proofs();
    ReviewCases();
    PoseLines();
    GestureTiming();
    ClutchPrompts();
    ClutchReview();
    Recheck();
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    Report("14", "the time", ms < 20000.0, "%.0f ms", ms);
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
