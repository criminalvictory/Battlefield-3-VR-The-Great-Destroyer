// A gun's first draw in a launch, before its arms' rest is kept: the game's hands still on it yet (src/rigsettle.h, skin.cpp's TakeFrameOfRig), and the
// right glove's ease onto its grip (hands.cpp's RightGlove: its blend rule, copied below). Header only, without the game. Each check prints PASS or FAIL,
// then the totals; the exit code is the number failed.
//
// The owner's Mk11 (Operation Swordbreaker, 2026-12-03 20:15:57.9, build\logs\bf3vr_1203_2010.log): drawn by the right hand from the left shoulder, the
// first time in that launch. Nothing kept for it yet, so the right glove's ease had no grip to go to: a fist for 4 frames, then the game's grip in one,
// and it and the left glove on the front grip rode the game's raise till the rest was kept 2.25 s on. Every later draw was right.
//   s1  a raise at 90 Hz (the hands 2 cm a frame for 0.8 s): never still nor settled in it; still and settled 300 ms after the last move, not a frame before
//   s2  a pause of 150 ms in the raise settles nothing
//   s3  a slow drift (0.03 mm a frame) settles; 1 mm a frame never does
//   s4  settled stays so as the hands move again (the game's reload): still is false then, settled true; Forget (another gun) clears both
//   s5  a paused game (the same frame again and again) never settles; once going again, 300 ms still settles
//   s6  a frame with no number (NaN) begins the stay afresh
//   s7  the right glove's blend through that first draw: as it is, 0 while the grip isn't known, then up 0.2 a frame to 1 (never at 1 while unknown, never
//       a step over 0.2); with the rule as it was (copied), at 1 four frames in with the grip unknown: the jump the owner saw
//   s8  the wiring as the sources have it (src\skin.cpp and src\hands.cpp of the folder it is run from; SKIP elsewhere, or for sources
//       before this rule; the grips' part only for sources with it)
// The owner's Mk11 again (22:53:28, build\bf3vr.log): "His hand kind of hovers on the MK11 when I drawed it for the first time." Its palms within a
// centimetre of one place 0.57 s after the draw, not within 5 mm for 300 ms till 3.9 s after it (walking and turning sway the game's hands on the gun).
// Its row's rest known all along: at its grips (within kHome for kHomeFor) the gloves go on.
//   s9  its raise (0.57 s onto its grips) and then a walk's sway of 8 mm: as it was (no rest known) not on it 3 s after the draw; as it is, on it the
//       first frame kHomeFor after both palms are within kHome of their rest, by its grips, never before
//   s10 a raise passing through its grips (within kHome for 55 ms, then 4 cm off) settles nothing in it; back at them, kHomeFor later
//   s11 the palms still 3 cm off their rest: not by its grips; the stay of kStillFor as before
//   s12 a paused game at its grips settles (what's left of a raise is under kHome); paused off them never
//   s13 a rest with no number (NaN) is no rest: the stay as before
// Usage: rigsettletest. Reads the sources only (s8).

#include "../src/rigsettle.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <limits>
#include <sstream>
#include <string>

namespace {

int g_checks = 0, g_failed = 0;
void Check(bool ok, const char* what) {
    ++g_checks;
    g_failed += !ok;
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
}

constexpr uint64_t kFrame = 11;  // ms, 90 Hz

struct Feed {
    rigsettle::State s;
    uint64_t now = 100000;
    float right[3] = {-0.026f, -0.141f, 0.061f}, left[3] = {0.039f, -0.073f, 0.315f};
    bool Step(float move, bool paused = false) {  // the hands move by `move` along x this frame
        right[0] += move;
        left[0] += move;
        now += kFrame;
        return rigsettle::Note(s, right, left, now, paused);
    }
};

void Raise() {
    Feed f;
    bool anyInRaise = false;
    for (int i = 0; i < 73; ++i)  // 0.8 s
        anyInRaise = f.Step(0.02f) || f.s.still || anyInRaise;
    const uint64_t lastMove = f.now;
    uint64_t settledAt = 0;
    for (int i = 0; i < 60 && !settledAt; ++i)
        if (f.Step(0.0f))
            settledAt = f.now;
    Check(!anyInRaise, "s1 never still nor settled while the game's hands move 2 cm a frame (its raise)");
    Check(settledAt >= lastMove + rigsettle::kStillFor && settledAt < lastMove + rigsettle::kStillFor + 2 * kFrame && f.s.still,
          "s1 still and settled 300 ms after the last move (the first frame from then), not before");

    Feed p;
    for (int i = 0; i < 30; ++i)
        p.Step(0.02f);
    bool pauseSettled = false;
    for (int i = 0; i < 14; ++i)  // 154 ms
        pauseSettled = p.Step(0.0f) || pauseSettled;
    for (int i = 0; i < 30; ++i)
        pauseSettled = p.Step(0.02f) || pauseSettled;
    Check(!pauseSettled, "s2 a pause of 150 ms in the raise settles nothing");
}

void Drift() {
    Feed slow, fast;
    bool slowSettled = false, fastSettled = false;
    for (int i = 0; i < 90; ++i) {
        slowSettled = slow.Step(0.00003f) || slowSettled;
        fastSettled = fast.Step(0.001f) || fastSettled;
    }
    Check(slowSettled, "s3 a slow drift (0.03 mm a frame, the game's breathing) settles");
    Check(!fastSettled, "s3 1 mm a frame for a second never settles (5 mm in 5 frames)");
}

void AfterSettled() {
    Feed f;
    for (int i = 0; i < 40; ++i)
        f.Step(0.0f);
    const bool settled = f.s.settled && f.s.still;
    f.Step(0.03f);  // the game's own reload takes its hands off
    Check(settled && !f.s.still && f.s.settled && f.Step(0.03f), "s4 settled stays so as the hands move again; still is false then");
    rigsettle::Forget(f.s);
    Check(!f.s.settled && !f.s.still && f.s.since == 0, "s4 Forget (another gun in hand) clears both");
}

void Paused() {
    Feed f;
    bool settled = false;
    for (int i = 0; i < 90; ++i)
        settled = f.Step(0.0f, true) || settled;
    Check(!settled, "s5 a paused game (the same frame for a second) never settles");
    uint64_t at = 0;
    const uint64_t going = f.now;
    for (int i = 0; i < 60 && !at; ++i)
        if (f.Step(0.0f))
            at = f.now;
    Check(at >= going + rigsettle::kStillFor && at < going + rigsettle::kStillFor + 2 * kFrame, "s5 going again, 300 ms still settles");

    Feed n;
    for (int i = 0; i < 20; ++i)
        n.Step(0.0f);
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float bad[3] = {nan, 0.0f, 0.0f};
    n.now += kFrame;
    rigsettle::Note(n.s, bad, n.left, n.now, false);
    bool early = false;
    for (int i = 0; i < 20; ++i)  // 220 ms
        early = n.Step(0.0f) || early;
    Check(n.s.since != 0 && !early, "s6 a frame with no number begins the stay afresh");
}

// hands.cpp's RightGlove: the right glove's blend onto its pistol grip, a frame (kGripBlendStep 0.2), as it is and as it was.
float BlendNow(float blend, bool onGrip, bool lp, bool gripKnown) {
    const bool gripUnknown = lp && onGrip && !gripKnown;
    return (onGrip && !gripUnknown) ? std::fmin(blend + 0.2f, 1.0f) : std::fmax(blend - 0.2f, 0.0f);
}
float BlendWas(float blend, bool onGrip) {
    return onGrip ? std::fmin(blend + 0.2f, 1.0f) : std::fmax(blend - 0.2f, 0.0f);
}

void Glove() {
    // The draw at frame 0; the game's hands still from frame 50 (its raise), settled 300 ms on: the grip known (FetchTriggerGrip) from that frame.
    Feed f;
    float now = 0.0f, was = 0.0f, worstStep = 0.0f;
    bool onWhileUnknown = false, wasOnWhileUnknown = false, known = false;
    int onAt = -1;
    for (int frame = 0; frame < 120; ++frame) {
        known = f.Step(frame < 50 ? 0.02f : 0.0f) && f.s.still ? true : known;
        const float next = BlendNow(now, true, true, known);
        worstStep = std::fmax(worstStep, std::fabs(next - now));
        now = next;
        was = BlendWas(was, true);
        onWhileUnknown = onWhileUnknown || (now >= 1.0f && !known);
        wasOnWhileUnknown = wasOnWhileUnknown || (was >= 1.0f && !known);
        if (onAt < 0 && now >= 1.0f)
            onAt = frame;
    }
    Check(!onWhileUnknown && worstStep <= 0.2001f && onAt > 50, "s7 as it is: 0 while the grip isn't known, then up 0.2 a frame to 1, never on it unknown");
    Check(wasOnWhileUnknown, "s7 as it was: on the game's grip with nothing known four frames into the raise (the jump the owner saw)");
    Check(std::fabs(BlendNow(0.0f, true, false, false) - 0.2f) < 1e-6f && std::fabs(BlendNow(1.0f, false, true, false) - 0.8f) < 1e-6f,
          "s7 any other gun eases on at once as before; letting go eases off as before");
}

// The Mk11's palms at rest on its frame (skin.cpp's kHeldKinds row; heldpalms.h took (-0.055 -0.113 0.254), (0.012 -0.041 0.611) in that run).
constexpr float kRestRight[3] = {-0.054f, -0.114f, 0.254f}, kRestLeft[3] = {0.012f, -0.041f, 0.612f};
constexpr int kRaiseFrames = 52;  // 0.57 s at 90 Hz

// Frame i of the draw: the raise (each palm from off the gun onto its rest, eased out), then a walk's sway of amp each way at hz (the hands out of step).
void DrawAt(int i, float amp, float hz, float* right, float* left) {
    const float offRight[3] = {0.0f, -0.06f, -0.08f}, offLeft[3] = {-0.05f, -0.15f, -0.25f};
    float away = 0.0f;
    if (i < kRaiseFrames) {
        const float t = static_cast<float>(i) / kRaiseFrames;
        away = 1.0f - (3.0f * t * t - 2.0f * t * t * t);
    }
    const float secs = static_cast<float>(i - kRaiseFrames) * kFrame / 1000.0f;
    const float w = 6.2831853f * hz * secs;
    const float sway = i < kRaiseFrames ? 0.0f : amp;
    for (int k = 0; k < 3; ++k) {
        right[k] = kRestRight[k] + away * offRight[k];
        left[k] = kRestLeft[k] + away * offLeft[k];
    }
    right[0] += sway * std::sin(w);
    right[1] += 0.5f * sway * std::sin(2.0f * w + 1.0f);
    left[0] += sway * std::sin(w + 1.3f);
    left[2] += 0.5f * sway * std::cos(w);
}

float Apart(const float* a, const float* b) {
    return rigsettle::Apart(a, b);
}

void Grips() {
    // s9: the owner's draw, as it was (no rest) and as it is (its row's rest).
    {
        rigsettle::State was, is;
        uint64_t now = 100000;
        const uint64_t drawn = now;
        uint64_t wasAt = 0, isAt = 0, homeAt = 0, homeAtSettle = 0;
        bool beforeHome = false, outside = false;
        for (int i = 0; i < 400; ++i) {  // 4.4 s
            float right[3], left[3];
            DrawAt(i, 0.008f, 1.8f, right, left);
            now += kFrame;
            const bool home = Apart(right, kRestRight) <= rigsettle::kHome && Apart(left, kRestLeft) <= rigsettle::kHome;
            outside = outside || (i > kRaiseFrames && !home);
            if (home && !homeAt)
                homeAt = now;
            if (!home)
                homeAt = 0;
            if (rigsettle::Note(was, right, left, now, false) && !wasAt)
                wasAt = now;
            const bool settled = rigsettle::Note(is, right, left, now, false, kRestRight, kRestLeft);
            if (settled && !isAt) {
                isAt = now;
                homeAtSettle = homeAt;
                beforeHome = !homeAt || now - homeAt < rigsettle::kHomeFor;
            }
        }
        std::printf("     the draw: as it was on it %s %llu ms after; as it is %llu ms after (both palms within %.0f mm of their rest from %llu ms on)\n",
                    wasAt ? "at" : "never in", static_cast<unsigned long long>(wasAt ? wasAt - drawn : now - drawn),
                    static_cast<unsigned long long>(isAt ? isAt - drawn : 0), rigsettle::kHome * 1000.0f,
                    static_cast<unsigned long long>(homeAtSettle ? homeAtSettle - drawn : 0));
        Check(!wasAt || wasAt - drawn > 3000, "s9 as it was: not on it 3 s after the draw, walking (the owner's 3.9 s)");
        Check(!outside, "s9 the sway keeps both palms within kHome of their rest (as the owner's held within a centimetre of one place)");
        Check(isAt && !beforeHome && isAt - drawn < 750 && is.byHome && is.still,
              "s9 as it is: on it by its grips kHomeFor after both palms are within kHome, under 0.75 s after the draw, never before");
    }
    // s10: through its grips and off again.
    {
        rigsettle::State s;
        uint64_t now = 200000;
        bool inPass = false;
        float right[3], left[3];
        auto put = [&](float off) {
            for (int k = 0; k < 3; ++k) {
                right[k] = kRestRight[k];
                left[k] = kRestLeft[k];
            }
            left[1] += off;
            now += kFrame;
            return rigsettle::Note(s, right, left, now, false, kRestRight, kRestLeft);
        };
        for (int i = 0; i < 10; ++i)
            inPass = put(0.08f - 0.008f * i) || inPass;  // coming, 8 cm off to under 1 cm
        for (int i = 0; i < 5; ++i)
            inPass = put(0.0f) || inPass;  // 55 ms at them
        for (int i = 0; i < 10; ++i)
            inPass = put(0.04f) || inPass;  // 4 cm off
        uint64_t back = 0, at = 0;
        for (int i = 0; i < 30 && !at; ++i) {
            if (put(0.0f))
                at = now;
            if (!back)
                back = now;
        }
        Check(!inPass, "s10 a raise through its grips (55 ms there, then 4 cm off) settles nothing");
        Check(at >= back + rigsettle::kHomeFor && at < back + rigsettle::kHomeFor + 2 * kFrame && s.byHome, "s10 back at its grips: kHomeFor later");
    }
    // s11: still, 3 cm off the rest.
    {
        rigsettle::State s;
        uint64_t now = 300000, at = 0;
        const uint64_t from = now + kFrame;
        float right[3] = {kRestRight[0], kRestRight[1], kRestRight[2]}, left[3] = {kRestLeft[0], kRestLeft[1] - 0.03f, kRestLeft[2]};
        for (int i = 0; i < 60 && !at; ++i) {
            now += kFrame;
            if (rigsettle::Note(s, right, left, now, false, kRestRight, kRestLeft))
                at = now;
        }
        Check(at >= from + rigsettle::kStillFor && at < from + rigsettle::kStillFor + 2 * kFrame && !s.byHome,
              "s11 still 3 cm off its grips: not by them; the stay of kStillFor as before");
    }
    // s12: paused.
    {
        rigsettle::State at, off;
        uint64_t now = 400000, atAt = 0;
        bool offSettled = false;
        float right[3] = {kRestRight[0], kRestRight[1], kRestRight[2]}, left[3] = {kRestLeft[0], kRestLeft[1], kRestLeft[2]};
        float leftOff[3] = {kRestLeft[0], kRestLeft[1] - 0.03f, kRestLeft[2]};
        const uint64_t from = now + kFrame;
        for (int i = 0; i < 90; ++i) {
            now += kFrame;
            if (rigsettle::Note(at, right, left, now, true, kRestRight, kRestLeft) && !atAt)
                atAt = now;
            offSettled = rigsettle::Note(off, right, leftOff, now, true, kRestRight, kRestLeft) || offSettled;
        }
        Check(atAt >= from + rigsettle::kHomeFor && atAt < from + rigsettle::kHomeFor + 2 * kFrame, "s12 a paused game at its grips settles kHomeFor on");
        Check(!offSettled, "s12 a paused game 3 cm off them never settles (a second)");
    }
    // s13: a rest with no number.
    {
        rigsettle::State s;
        const float nan = std::numeric_limits<float>::quiet_NaN();
        const float badRight[3] = {nan, kRestRight[1], kRestRight[2]};
        uint64_t now = 500000, at = 0;
        const uint64_t from = now + kFrame;
        for (int i = 0; i < 60 && !at; ++i) {
            now += kFrame;
            if (rigsettle::Note(s, kRestRight, kRestLeft, now, false, badRight, kRestLeft))
                at = now;
        }
        Check(at >= from + rigsettle::kStillFor && at < from + rigsettle::kStillFor + 2 * kFrame && !s.byHome,
              "s13 a rest with no number is no rest: the stay of kStillFor as before");
    }
}

bool Read(const char* path, std::string& out) {
    std::ifstream in(path, std::ios::binary);
    if (!in)
        return false;
    std::ostringstream s;
    s << in.rdbuf();
    out = s.str();
    return true;
}

void Wiring() {
    std::string skin, hands;
    if (!Read("src\\skin.cpp", skin) || !Read("src\\hands.cpp", hands)) {
        std::printf("SKIP s8 the wiring: src\\skin.cpp or src\\hands.cpp not here (run from the project's folder or a lane's)\n");
        return;
    }
    if (skin.find("rigsettle.h") == std::string::npos) {
        std::printf("SKIP s8 the wiring: these sources have no first-draw rule (main before this lane's merge)\n");
        return;
    }
    struct Want {
        const std::string* text;
        const char* line;
    } const wants[] = {
        {&skin, "if (atRest && !g_rigFrozen && !g_rigSettle.settled)"},
        {&skin, "const RigSet& rig = atRest && g_rigFrozen ? g_rigRest : RigInUse();"},
        {&skin, "if (!g_rigFrozen && !g_rigSettle.still)"},
        {&skin, "const RigSet& rig = g_rigFrozen ? g_rigRest : g_rigNow;"},
        {&skin, "rigsettle::Forget(g_rigSettle);"},
        {&hands, "const bool gripUnknown = lp && onGrip && !(g_haveRightGrip && g_rightGripFor == g_profile.id);"},
        {&hands, "g_rightBlend = (onGrip && !gripUnknown) || wantGuard ?"},
        {&hands, "if (!freetune::RightPose() && !gripUnknown) {"},
    };
    // The grips (s9-s13) as these sources have them; sources before them (main before this lane's merge) the stay alone.
    const bool grips = skin.find("bool RigSettleRest(float (*rest)[3]) {") != std::string::npos;
    const Want gripWants[] = {
        {&skin, "TransformPoint(next->second.rel[kRightRoot], kRightPalm, handsAt[0]);"},
        {&skin, "TransformPoint(next->second.rel[kLeftHand], kLeftPalm, handsAt[1]);"},
        {&skin, "const bool haveRest = RigSettleRest(rest);"},
        {&skin, "rigsettle::Note(g_rigSettle, handsAt[0], handsAt[1], now, paused, restRight, restLeft)"},
        {&skin, "std::memcpy(rest[0], kRigRightPalm, sizeof(kRigRightPalm));"},
        {&skin, "kind.bodyIndices && kind.bodyIndices == g_rigKind && !kind.palmsLearned"},
        {&skin, "std::memcpy(rest[0], g_heldPalms.palm[0], sizeof(g_heldPalms.palm[0]));"},
    };
    const Want stayWants[] = {
        {&skin, "rigsettle::Note(g_rigSettle, handsAt[0], handsAt[1], now, g_rigStillSince && now - g_rigStillSince > 250)"},
    };
    int wrong = 0;
    auto look = [&](const Want* list, size_t n) {
        for (size_t i = 0; i < n; ++i)
            if (list[i].text->find(list[i].line) == std::string::npos) {
                ++wrong;
                std::printf("     missing: %s\n", list[i].line);
            }
    };
    look(wants, std::size(wants));
    if (grips)
        look(gripWants, std::size(gripWants));
    else
        look(stayWants, std::size(stayWants));
    if (!grips)
        std::printf("     (these sources have the first-draw rule before its grips: the stay's wiring checked alone)\n");
    size_t resets = 0;
    for (size_t at = hands.find("NoteGunRough(nullptr, 0.0f, 0.0f);"); at != std::string::npos; at = hands.find("NoteGunRough(nullptr, 0.0f, 0.0f);", at + 1))
        ++resets;
    Check(wrong == 0, "s8 the gloves' gates and the stillness wired in skin.cpp and hands.cpp");
    Check(resets == 3, "s8 the gun's roughness forgotten at each frame with no gun in the right hand (3 places, beside NoteJump's)");
}

}  // namespace

int main() {
    Raise();
    Drift();
    AfterSettled();
    Paused();
    Glove();
    Grips();
    Wiring();
    std::printf("%d checks, %d failed\n", g_checks, g_failed);
    return g_failed;
}
