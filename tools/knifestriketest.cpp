// The knife's real-time swings (src/knifestrike.h, header only, as hands.cpp runs it; the owner, 2026-12-02 ~17:35: "I want real-time swings ...
// maneuver a swing and it'll create a knife attack"), without the game:
//   K1  off by default ("knifestrike 0"), or the knife in no hand: nothing cast, nothing struck, everything let go of
//   K2  a swing into a soldier: quiet first (armed), then 3 m/s: the blade cast from its guard past its tip, and the tip's path; the answer a frame on
//       (a character that isn't the player's own) strikes once, the game aimed at the point it met 0.45 s; a second contact of the same swing
//       presses nothing (one hit a swing); quiet again, the next swing strikes
//   K3  the player's own body passed by (its own character), the swing still armed: a soldier met later in the same swing strikes
//   K4  a contact cast under a swing's speed (knifeswing's 2.0 m/s, or weapon.txt's own) presses nothing; at the speed set it does
//   K5  the knife's pace: a strike within 0.35 s of the last presses nothing; after it, one does
//   K6  the world met (a wall) with "knifestrike 1": a strike once a swing, aimed at the point (the game's own hit there, its impact effect and sound
//       for the material); "knifestrike soldiers" never, said why; water or a trigger volume never
//   K7  barred (a scripted moment, a fight, a seat, off foot) or unseen: nothing cast, the tip's path starts afresh after
//   K8  the tip's path: cast between two frames' tips; never across a jump of the tracking (15 cm in a frame) or a gap (0.1 s); a hand change starts afresh
//   K9  a contact past the knife's reach (1.7 m from the eyes) presses nothing
//   K10 casts lost (said so, or not back in 0.4 s) dropped and counted; the pending list never overflows
//   K11 the aim: dropped at once by StopAim (the tap barred, a scene), ended at its time, a new strike's replacing it
//   K12 the knife come into the hand mid-move (the reach that drew it): nothing cast till the hand has been quiet
//   K13 the sneak takedown: a strike on a soldier, its tap pressed a frame on, then the game's own scene 0.4 s after the press, said as the takedown
//       with its time, the aim dropped, watched from the press (not before) through the frame the scene takes the knife from the hand
//   K14 no scene within 1.5 s: the slash alone, said once; a wall's strike, a strike whose tap pressed nothing, a scene with no strike: no takedown
//   K15 the takedown's conditions the game's own data's (MeleeCommonSettings: 2.7 m, 1.2 m, 150 degrees; their places in its type info)
//   K16 a strike at a stealth kill's guard answers its prompt as the stealth kills are answered today (knifeprompt.h: Fire once at the prompt); the
//       speed-only swing too, never in play
//   K17 "knifestrike test" (nobody in the headset): the stand-in's still hand taken as swinging 60 ms every 1.5 s: one strike each with its blade in
//       a soldier, the cast from the eye asked beside each blade's
//   The settle after the reviews of 1c43a51:
//   K18 the player's own body not known (the pose read missed): a soldier's body met presses nothing (it may be his own); known again, it strikes
//   K19 the aim's limit as xr_runtime.cpp clamps it (WithinAim, less 3 degrees): a point beyond it (a wall beside him, the floor under a level look)
//       presses nothing, said why
//   K20 the aim and the reach from the game's own eye, never the head's 6DoF lean (RoomWay: a 0.2 m lean beside a guard 0.5 m ahead, 20 degrees)
//   K21 a hard slash's path cast (the tip's step judged by the controller's own speeds, JumpLimit), a tracking jump not
//   K21b Dima's machete's longer tip (kMacheteTipArm) allows its longer arc, the knife's arm the default
//   K22 one press a swing: the speed-only swing's tap at a prompt spends the swing's blade contacts (Spend)
//   K23 the test's cast from the game's eye to past the blade's tip (a still blade: a guard it's in is met even when the blade's cast starts in him)
//   K24 the takedown watched from the tap's press; a strike whose tap was barred or never run drops its aim and watches nothing
//   S1  the wiring, read from src\hands.cpp, input.cpp, xr_runtime.cpp, skin.cpp and ground.cpp beside the build folder (else the working folder's)
//   T   the time: a frame's step
// Usage: knifestriketest   (from anywhere: S1 reads the sources beside its build folder first). The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/knifeprompt.h"
#include "../src/knifestrike.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[1536];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

bool SlurpFile(const std::string& path, std::string& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    out.clear();
    char buffer[65536];
    size_t n;
    while ((n = std::fread(buffer, 1, sizeof(buffer), f)) > 0)
        out.append(buffer, n);
    std::fclose(f);
    // (CRLF read as LF: the checks below are written with LF.)
    std::string lf;
    lf.reserve(out.size());
    for (char c : out)
        if (c != '\r')
            lf.push_back(c);
    out.swap(lf);
    return true;
}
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
bool Before(const std::string& text, const char* first, const char* second) {
    const size_t a = text.find(first), b = text.find(second);
    return a != std::string::npos && b != std::string::npos && a < b;
}

constexpr uint64_t kStepMs = 14;
constexpr uint32_t kSelf = 0x1A2B3C40, kGuard = 0x2C3D4E50;  // (the player's own character, a guard's)

// A made-up game: the knife in the right hand, its blade drawn from the hand's place; each cast answered the next frame by `answer`.
struct Game {
    knifestrike::State s;
    knifestrike::In in;
    uint64_t now = 5000000;
    float hand[3] = {0.0f, 1.2f, -0.3f};  // the knife's hand in the world (the eyes at (0, 1.6, 0))
    // What each cast meets: none, a soldier, the player's own body, the world, water; where (its distance from the eyes along the blade).
    int meets = 0;
    float meetsAt = 0.6f;
    struct Asked {
        uint32_t serial;
        knifestrike::Ask ask;
    };
    std::vector<Asked> asked;  // this frame's
    uint32_t serial = 100;
    int strikes = 0, misses = 0, asks = 0, paths = 0, eyeAsks = 0;
    knifestrike::Out last;
    knifestrike::Why lastWhy = knifestrike::Why::kNone;
    float lastMissOff = -1.0f;
    // The strike's tap as input.cpp's Sync takes it up the frame after (before the hands' next Update): pressed (Pressed) or barred (Unpressed).
    bool tapPresses = true, pressDue = false;
    // Each point met beyond the aim's limit (the caller's Back::beyond).
    bool beyond = false;
    Game() {
        in.mode = knifestrike::kModeAll;
        in.hand = 1;
        in.on = 2.0f;
        in.self = kSelf;
        in.eye[0] = 0.0f, in.eye[1] = 1.6f, in.eye[2] = 0.0f;
    }
    // One frame: the hand at speed m/s moving `step` m along -z (ahead) from its last place.
    knifestrike::Out Frame(float speed, float step = 0.0f, bool seen = true) {
        now += kStepMs;
        in.nowMs = now;
        if (pressDue) {
            if (tapPresses)
                knifestrike::Pressed(s, now);
            else
                knifestrike::Unpressed(s);
            pressDue = false;
        }
        hand[2] -= step;
        in.seen = seen;
        in.placed = true;
        in.speed = speed;
        for (int i = 0; i < 3; ++i)
            in.guard[i] = hand[i], in.tip[i] = hand[i];
        in.tip[2] -= 0.2f;  // (the blade 20 cm ahead of the guard)
        // Last frame's casts answered.
        in.backs = 0;
        for (const Asked& a : asked) {
            knifestrike::Back& b = in.back[in.backs++];
            b.serial = a.serial;
            b.status = 1;
            b.hit = meets != 0;
            const float p[3] = {in.eye[0], in.eye[1], in.eye[2] - meetsAt};
            std::memcpy(b.point, p, sizeof(p));
            b.what = meets == 1 || meets == 2 ? ground::kCharacter : meets == 3 ? ground::kStatic : ground::kWater;
            b.entity = meets == 1 ? kGuard : meets == 2 ? kSelf : 0x3000;
            b.material = 17;
            b.beyond = b.hit && beyond;
            b.offDeg = b.beyond ? 41.0f : -1.0f;
        }
        asked.clear();
        last = knifestrike::Step(s, in);
        for (int i = 0; i < last.asks; ++i) {
            asked.push_back({++serial, last.ask[i]});
            knifestrike::Asked(s, serial, in.speed, now, last.ask[i].fromEye);
            ++asks;
            paths += last.ask[i].path;
            eyeAsks += last.ask[i].fromEye;
        }
        pressDue = pressDue || last.strike;
        strikes += last.strike;
        if (last.missed) {
            ++misses;
            lastWhy = last.why;
            lastMissOff = last.missOffDeg;
        }
        return last;
    }
    void Quiet(int frames) {
        for (int i = 0; i < frames; ++i)
            Frame(0.2f);
    }
};

void RowsStrike() {
    using knifestrike::Kind;
    using knifestrike::Why;
    // K1: off, or no hand.
    {
        Game g;
        g.in.mode = knifestrike::kModeOff;
        g.meets = 1;
        g.Quiet(20);
        for (int i = 0; i < 20; ++i)
            g.Frame(3.0f, 0.04f);
        Game h;
        h.in.hand = -1;
        h.meets = 1;
        h.Quiet(20);
        for (int i = 0; i < 20; ++i)
            h.Frame(3.0f, 0.04f);
        Report("K1", "off by default and with no knife in a hand: nothing cast, nothing struck", g.asks == 0 && g.strikes == 0 && h.asks == 0 && h.strikes == 0 &&
                                                                                                    g.s.pendingCount == 0,
               "off: %d casts, %d strikes; no hand: %d casts, %d strikes", g.asks, g.strikes, h.asks, h.strikes);
    }
    // K2: a swing into a soldier.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        const int asksBefore = g.asks;
        knifestrike::Out first = g.Frame(3.0f, 0.04f);  // (asks: the blade, and the tip's path from the quiet frame before: 4 cm)
        const int firstAsks = first.asks;
        knifestrike::Out second = g.Frame(3.0f, 0.04f);  // (the first cast answered: a strike; asks the blade and the path... not armed now)
        const bool struck = second.strike && second.kind == Kind::kSoldier && second.entity == kGuard && second.hand == 1 && second.aim &&
                            std::fabs(second.distance - 0.6f) < 1e-4f;
        int aimFrames = 0;
        uint64_t aimFrom = g.now, aimTo = g.now;
        for (int i = 0; i < 60; ++i) {
            const knifestrike::Out o = g.Frame(i < 6 ? 3.0f : 0.2f, i < 6 ? 0.04f : 0.0f);
            if (o.aim)
                ++aimFrames, aimTo = g.now;
        }
        const uint64_t aimMs = aimTo - aimFrom;
        // (The same swing's other contacts: struck already.) A new swing after the quiet: another strike.
        const int strikesOne = g.strikes;
        for (int i = 0; i < 4; ++i)
            g.Frame(3.0f, 0.04f);
        Report("K2", "a swing into a soldier: the blade cast as the hand passes a swing's speed, the answer a frame on strikes once (the soldier, the hand, "
                     "0.6 m from the eyes), the game aimed at the point 0.45 s; the same swing strikes no more; quiet again, the next swing strikes",
               asksBefore == 0 && firstAsks == 2 && first.ask[1].path && struck && strikesOne == 1 && aimMs >= 420 && aimMs <= 450 && g.strikes == 2,
               "before %d casts; first frame %d; struck %d (kind %d, entity %08X, %.2f m); the aim %llu ms; one swing %d strike(s), two swings %d",
               asksBefore, firstAsks, struck, static_cast<int>(second.kind), second.entity, static_cast<double>(second.distance),
               static_cast<unsigned long long>(aimMs), strikesOne, g.strikes);
    }
    // K3: the player's own body passed by.
    {
        Game g;
        g.meets = 2;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        const bool passed = g.strikes == 0 && g.misses >= 1 && g.lastWhy == Why::kSelf && g.s.armed;
        g.meets = 1;
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        Report("K3", "the player's own body passed by (his own character), the swing still armed: a soldier met later in the same swing strikes",
               passed && g.strikes == 1, "passed %d (why %d), then %d strike(s)", passed, static_cast<int>(g.lastWhy), g.strikes);
    }
    // K4: too slow, then the speed weapon.txt sets.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.Frame(1.7f, 0.024f);  // (cast: 1.7 >= 1.5; under 2.0)
        g.Frame(1.7f, 0.024f);
        const bool slow = g.strikes == 0 && g.lastWhy == Why::kSlow;
        Game h;
        h.in.on = 1.6f;  // ("knifeswing 2 1.6")
        h.meets = 1;
        h.Quiet(10);
        h.Frame(1.7f, 0.024f);
        h.Frame(1.7f, 0.024f);
        Report("K4", "a contact cast under a swing's speed (2.0 m/s) presses nothing, said; at the speed weapon.txt sets (1.6) it strikes",
               slow && h.strikes == 1, "at 1.7 m/s: %d strikes (why %d); with 1.6 set: %d", g.strikes, static_cast<int>(g.lastWhy), h.strikes);
    }
    // K5: the pace.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);  // (strike)
        g.Quiet(9);            // (112 ms quiet from its first frame: armed again, 0.13 s after the strike)
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);  // (0.17 s after: within the pace)
        const bool paced = g.strikes == 1 && g.lastWhy == Why::kPace;
        g.Quiet(15);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        Report("K5", "the knife's pace: a swing's contact within 0.35 s of the last strike presses nothing, said; after it one strikes",
               paced && g.strikes == 2, "within: %d strike(s) (why %d); after: %d", paced ? 1 : 0, static_cast<int>(g.lastWhy), g.strikes);
    }
    // K6: the world (a wall: a static mesh), with "knifestrike 1" and with "knifestrike soldiers"; water and trigger volumes never.
    {
        Game g;
        g.meets = 3;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        const knifestrike::Out o = g.Frame(3.0f, 0.04f);
        const bool wall = o.strike && o.kind == Kind::kWorld && o.aim && o.material == 17 && std::fabs(o.aimAt[2] - (g.in.eye[2] - 0.6f)) < 1e-4f;
        for (int i = 0; i < 4; ++i)
            g.Frame(3.0f, 0.04f);
        Game h;
        h.in.mode = knifestrike::kModeSoldiers;
        h.meets = 3;
        h.Quiet(10);
        for (int i = 0; i < 4; ++i)
            h.Frame(3.0f, 0.04f);
        Game w;
        w.meets = 4;  // (water: left out by the cast's flags; were it met, nothing)
        w.Quiet(10);
        for (int i = 0; i < 4; ++i)
            w.Frame(3.0f, 0.04f);
        Report("K6", "the world met at a swing's speed (a wall): with \"knifestrike 1\" it strikes once a swing, the game aimed at the point the blade "
                     "met (its own hit there: its impact effect and sound for the material), the material said; \"knifestrike soldiers\" never, said why; "
                     "water or a trigger volume never",
               knifestrike::kWorldStrikes && wall && g.strikes == 1 && h.strikes == 0 && h.lastWhy == Why::kWorldOff && w.strikes == 0 && w.lastWhy == Why::kOther,
               "wall %d (kind %d, material %d), one a swing %d; soldiers alone %d strikes (why %d); water %d strikes (why %d)", wall,
               static_cast<int>(o.kind), o.material, g.strikes, h.strikes, static_cast<int>(h.lastWhy), w.strikes, static_cast<int>(w.lastWhy));
    }
    // K7: barred or unseen.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.in.barred = true;
        for (int i = 0; i < 6; ++i)
            g.Frame(3.0f, 0.04f);
        const int barredAsks = g.asks;
        g.in.barred = false;
        Game h;
        h.meets = 1;
        h.Quiet(10);
        for (int i = 0; i < 6; ++i)
            h.Frame(3.0f, 0.04f, false);
        Report("K7", "barred (a scene, a fight, a seat, off foot) or the hand unseen: nothing cast, nothing struck", barredAsks == 0 && g.strikes == 0 &&
                                                                                                                         h.asks == 0 && h.strikes == 0,
               "barred %d casts %d strikes; unseen %d casts %d strikes", barredAsks, g.strikes, h.asks, h.strikes);
    }
    // K8: the tip's path.
    {
        Game g;
        g.meets = 0;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        const knifestrike::Out a = g.Frame(3.0f, 0.04f);  // (the blade and the path, 4 cm)
        const bool path = a.asks == 2 && a.ask[1].path && std::fabs(a.ask[1].from[2] - a.ask[1].to[2] - 0.04f) < 1e-4f;
        const knifestrike::Out jump = g.Frame(3.0f, 0.20f);  // (a jump: no path)
        const knifestrike::Out after = g.Frame(3.0f, 0.04f);  // (the path again, from the jump's place)
        g.now += 150;                                         // (a gap)
        const knifestrike::Out gap = g.Frame(3.0f, 0.04f);
        g.in.hand = 0;                                        // (the other hand: afresh, quiet first)
        const knifestrike::Out other = g.Frame(3.0f, 0.04f);
        // The blade's cast: from the guard to 2 cm past the tip.
        const bool blade = !a.ask[0].path && std::fabs(a.ask[0].to[2] - (a.ask[0].from[2] - 0.22f)) < 1e-4f;
        Report("K8", "the tip's path cast between two frames' tips (and the blade from its guard to 2 cm past its tip); never across a jump (15 cm) or a "
                     "gap (0.1 s); a hand change starts afresh",
               path && blade && jump.asks == 1 && after.asks == 2 && gap.asks == 1 && other.asks == 0,
               "path %d, blade %d; jump %d casts, after %d, gap %d, other hand %d", path, blade, jump.asks, after.asks, gap.asks, other.asks);
    }
    // K9: past the reach.
    {
        Game g;
        g.meets = 1;
        g.meetsAt = 1.9f;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        Report("K9", "a contact past the knife's reach (1.9 m from the eyes; its hit reaches 1.8 m) presses nothing, said", g.strikes == 0 && g.lastWhy == Why::kFar,
               "%d strikes, why %d", g.strikes, static_cast<int>(g.lastWhy));
    }
    // K10: lost casts.
    {
        knifestrike::State s;
        knifestrike::In in;
        in.mode = knifestrike::kModeAll;
        in.hand = 1;
        in.nowMs = 1000;
        knifestrike::Step(s, in);
        for (int i = 0; i < 40; ++i)
            knifestrike::Asked(s, 500 + i, 3.0f, 1000);
        const bool capped = s.pendingCount == knifestrike::kPending && s.lost == 40 - knifestrike::kPending;
        in.backs = 1;
        in.back[0].serial = 539;
        in.back[0].status = -1;
        in.nowMs = 1100;
        knifestrike::Step(s, in);
        const bool dropped = s.pendingCount == knifestrike::kPending - 1;
        in.backs = 0;
        in.nowMs = 1500;
        knifestrike::Step(s, in);
        Report("K10", "casts lost (said lost, or not back in 0.4 s) dropped and counted; never more than 16 waiting", capped && dropped && s.pendingCount == 0 &&
                                                                                                                      s.lost == 40,
               "capped %d, one said lost dropped %d, all gone at 0.5 s %d (lost %u)", capped, dropped, s.pendingCount == 0, s.lost);
    }
    // K11: the aim.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        const bool on = g.last.aim;
        knifestrike::StopAim(g.s);
        const knifestrike::Out after = g.Frame(0.2f);
        Report("K11", "the aim at what was struck dropped at once by StopAim (its tap barred, a scene begun)", on && !after.aim, "on %d, after StopAim %d", on,
               after.aim);
    }
    // K12: the knife come into the hand mid-move.
    {
        Game g;
        g.meets = 1;
        for (int i = 0; i < 10; ++i)
            g.Frame(3.0f, 0.04f);
        const int moving = g.asks;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        Report("K12", "the knife come into the hand mid-move (the reach that drew it): nothing cast till the hand has been quiet, then the swing strikes",
               moving == 0 && g.strikes == 1, "moving %d casts; after quiet %d strike(s)", moving, g.strikes);
    }
}

// K17 ("knifestrike test"): the stand-in's still hand taken as swinging 60 ms every 1.5 s at 3 m/s: with its blade held in a soldier, one strike each
// test swing (its blade cast where it is, and from the eye to its tip: In::test), none between; the speed profile as knifestrike::TestSpeed has it.
void RowTestSwing() {
    Game g;
    g.meets = 1;
    g.in.test = true;
    g.now = 6000000;  // (a whole number of 1.5 s periods: the profile's swing at its start)
    int strikes = 0, fast = 0;
    for (int i = 0; i < 700; ++i) {  // (9.8 s)
        g.now += kStepMs;
        const float speed = knifestrike::TestSpeed(g.now);
        fast += speed >= 2.0f;
        g.now -= kStepMs;  // (Frame adds its own step)
        g.Frame(speed, 0.0f);
        strikes = g.strikes;
    }
    // (Each fast frame armed asks the blade and the cast from the eye: no tip's path, the hand still.)
    Report("K17", "the test word's swing (the stand-in's still hand, 60 ms every 1.5 s at 3 m/s): with its blade in a soldier one strike each test "
                  "swing, none between; the cast from the eye asked beside each blade's cast (the still blade has no path)",
           strikes >= 6 && strikes <= 7 && fast >= 25 && fast <= 35 && g.eyeAsks > 0 && g.eyeAsks * 2 == g.asks && g.paths == 0,
           "%d strikes in 9.8 s, %d fast frames; %d casts, %d of them from the eye, %d paths", strikes, fast, g.asks, g.eyeAsks, g.paths);
}

// ---- The settle after the reviews of 1c43a51 (2026-12-02) ----
void RowsSettle() {
    using knifestrike::Why;
    // K18: the player's own character not known (the pose read missed: In::self 0): a character met is never struck (it may be his own), said why; known
    // again, the same swing's guard strikes.
    {
        Game g;
        g.meets = 1;
        g.in.self = 0;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        const bool refused = g.strikes == 0 && g.misses >= 1 && g.lastWhy == Why::kSelfUnknown && g.s.armed;
        g.in.self = kSelf;
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        Game w;  // (the world struck all the same: no body of his own in it)
        w.meets = 3;
        w.in.self = 0;
        w.Quiet(10);
        w.Frame(3.0f, 0.04f);
        w.Frame(3.0f, 0.04f);
        Report("K18", "the player's own body not known (the pose read missed): a soldier's body met presses nothing (it may be his own), said why; the "
                      "swing still armed, known again a guard strikes; a wall strikes all the same",
               refused && g.strikes == 1 && w.strikes == 1, "refused %d (why %d), then %d strike(s); the wall %d", refused, static_cast<int>(g.lastWhy),
               g.strikes, w.strikes);
    }
    // K19: the aim's limit (xr_runtime.cpp: the look within max_aim_offset of where the head faces, yaw and pitch each): WithinAim as the clamp has it,
    // less 3 degrees; a point beyond it (Back::beyond) presses nothing, said why; the world alike (a wall 90 degrees to the side, a floor under a level
    // look).
    {
        const float ahead[3] = {0.0f, 0.0f, -1.0f};
        const auto way = [](float yawDeg, float pitchDeg, float* w) {
            const float y = yawDeg * 3.14159265f / 180.0f, p = pitchDeg * 3.14159265f / 180.0f;
            w[0] = -std::sin(y) * std::cos(p), w[1] = std::sin(p), w[2] = -std::cos(y) * std::cos(p);
        };
        float w[3], back[3], f[3];
        bool math = true;
        float yo = 0.0f, po = 0.0f;
        way(0.0f, 0.0f, w);
        math = math && knifestrike::WithinAim(w, ahead, 30.0f, &yo, &po) && std::fabs(yo) < 1e-3f && std::fabs(po) < 1e-3f;
        way(-25.0f, 0.0f, w);  // (25 degrees to the right: yaw about up from -z, right is negative)
        math = math && knifestrike::WithinAim(w, ahead, 30.0f, &yo, &po) && std::fabs(yo + 25.0f) < 0.01f;
        way(-28.0f, 0.0f, w);  // (inside the clamp, past its margin)
        math = math && !knifestrike::WithinAim(w, ahead, 30.0f);
        way(90.0f, 0.0f, w);  // (a wall beside the player, looking ahead)
        math = math && !knifestrike::WithinAim(w, ahead, 30.0f);
        way(0.0f, -60.0f, w);  // (the floor at his feet, looking level)
        math = math && !knifestrike::WithinAim(w, ahead, 30.0f, &yo, &po) && std::fabs(po + 60.0f) < 0.01f;
        way(0.0f, -55.0f, w);  // (looking down 40 degrees at a crate 55 degrees down: within)
        way(0.0f, -40.0f, f);
        math = math && knifestrike::WithinAim(w, f, 30.0f);
        way(175.0f, 0.0f, w);  // (the yaw wrapped: the head at -170, the way at 175: 15 degrees apart)
        way(-170.0f, 0.0f, back);
        math = math && knifestrike::WithinAim(w, back, 30.0f, &yo) && std::fabs(std::fabs(yo) - 15.0f) < 0.01f;
        way(0.0f, 0.0f, w);  // (a wider limit set in bf3vr.ini: 90 degrees takes the wall beside him)
        way(80.0f, 0.0f, f);
        math = math && knifestrike::WithinAim(f, w, 90.0f);
        Game g;
        g.meets = 1;
        g.beyond = true;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        const bool soldier = g.strikes == 0 && g.lastWhy == Why::kAimLimit && g.s.armed && g.lastMissOff == 41.0f;  // (how far off, said)
        Game h;
        h.meets = 3;
        h.beyond = true;
        h.Quiet(10);
        h.Frame(3.0f, 0.04f);
        h.Frame(3.0f, 0.04f);
        Report("K19", "the aim's limit as xr_runtime.cpp clamps it (30 degrees of yaw and of pitch from where the head faces, less 3): within it ahead, 25 "
                      "degrees right, a crate under a lowered look, across the yaw's wrap; beyond it 28 degrees right, a wall beside him, the floor under a "
                      "level look; a contact beyond it presses nothing (a soldier or the world), said why, the swing still armed",
               math && soldier && h.strikes == 0 && h.lastWhy == Why::kAimLimit, "the math %d; a soldier beyond %d (why %d); a wall beyond %d strikes (why %d)",
               math, soldier, static_cast<int>(g.lastWhy), h.strikes, static_cast<int>(h.lastWhy));
    }
    // K20: the aim and the reach from the game's own eye, never the head's lean (the review of 1c43a51: a 0.2 m lean beside a guard 0.5 m ahead): the
    // room's way from the game's eye (RoomWay: the world's turn into the head's space, then the head's into the room) points at the guard from there;
    // from the leaned head it would be 20 degrees off; with the room turned from the world (the stick's turn, the head's own turn) the way turns with it.
    {
        float toHead[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0}, headPose[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        const float gameEye[3] = {10.0f, 1.6f, 5.0f};
        const float head[3] = {gameEye[0] + 0.2f, gameEye[1], gameEye[2]};    // (the 6DoF lean: 0.2 m right of the soldier's eye)
        const float guard[3] = {head[0] - 0.3f, head[1], head[2] - 0.5f};       // (0.5 m ahead, 0.3 m left of the head)
        float w[3], yaw = 0.0f, pitch = 0.0f;
        const bool made = knifestrike::RoomWay(toHead, headPose, gameEye, guard, w) && knifestrike::LookOf(w, yaw, pitch);
        const float fromEye = yaw * 180.0f / 3.14159265f, fromHead = std::atan2(0.3f, 0.5f) * 180.0f / 3.14159265f;
        const bool eyeWay = made && std::fabs(fromEye - std::atan2(0.1f, 0.5f) * 180.0f / 3.14159265f) < 0.01f && fromHead - fromEye > 19.0f;
        // (The room turned 90 degrees from the world: the picture's head looks along the world's -x while the head looks along the room's -z; the world's
        // way -x is then the room's straight ahead.)
        const float r90[12] = {0, 0, 1, 0, 0, 1, 0, 0, -1, 0, 0, 0};  // (the head's space -> the world: its -z is the world's -x)
        float inv90[12] = {0, 0, -1, 0, 0, 1, 0, 0, 1, 0, 0, 0};      // (its inverse: the world -> the head's space)
        (void)r90;
        const float west[3] = {gameEye[0] - 1.0f, gameEye[1], gameEye[2]};
        const bool turned = knifestrike::RoomWay(inv90, headPose, gameEye, west, w) && std::fabs(w[0]) < 1e-5f && std::fabs(w[1]) < 1e-5f && w[2] < -0.99f;
        // The reach from the game's eye: a contact 1.65 m from the leaned head and 1.85 m from the game's eye presses nothing.
        Game g;
        g.meets = 1;
        g.meetsAt = 1.85f;  // (from In::eye, the game's: the caller's)
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        Report("K20", "the aim and the reach from the game's own eye, never the head's lean: a 0.2 m lean beside a guard 0.5 m ahead aims 11.3 degrees "
                      "left from the eye (31 from the head: 20 off, a miss); the room turned from the world turns the way with it; a contact 1.85 m from the "
                      "game's eye presses nothing whatever the head's distance",
               eyeWay && turned && g.strikes == 0 && g.lastWhy == Why::kFar, "from the eye %.1f degrees (from the head %.1f), made %d; turned %d; 1.85 m: %d "
                                                                              "strikes (why %d)",
               fromEye, fromHead, made, turned, g.strikes, static_cast<int>(g.lastWhy));
    }
    // K21: a hard slash's path: the tip's step judged against the controller's own speeds (JumpLimit), not a fixed 15 cm: at 6 m/s turning 20 rad/s a
    // 16 cm step a frame is cast; a 60 cm leap at that speed, or 20 cm with the hand slow, is a tracking jump; never under 15 cm nor over 50 cm.
    {
        const float hard = knifestrike::JumpLimit(6.0f, 20.0f, 14), slow = knifestrike::JumpLimit(3.0f, 0.0f, 14), still = knifestrike::JumpLimit(0.0f, 0.0f, 14),
                    gap = knifestrike::JumpLimit(11.0f, 20.0f, 100), bad = knifestrike::JumpLimit(std::nanf(""), -1.0f, 14);
        Game g;
        g.meets = 0;
        g.in.angular = 20.0f;
        g.Quiet(10);
        g.Frame(6.0f, 0.04f);
        const knifestrike::Out fast = g.Frame(6.0f, 0.16f);  // (a hard slash: 16 cm in a frame)
        const knifestrike::Out leap = g.Frame(6.0f, 0.60f);  // (a tracking jump)
        Game h;
        h.meets = 0;
        h.Quiet(10);
        h.Frame(3.0f, 0.04f);
        const knifestrike::Out jump = h.Frame(3.0f, 0.20f);  // (K8's: 20 cm with no speed to show for it)
        Report("K21", "a hard slash's path cast (16 cm a frame at 6 m/s turning 20 rad/s: the controller's own speeds allow it); a 60 cm leap, or 20 cm "
                      "at 3 m/s, a tracking jump (no path cast); the limit never under 15 cm nor over 50 cm, numbers not finite taken as none",
               fast.asks == 2 && fast.ask[1].path && leap.asks == 1 && jump.asks == 1 && hard > 0.3f && hard < 0.4f && std::fabs(slow - 0.15f) < 1e-6f &&
                   std::fabs(still - 0.15f) < 1e-6f && std::fabs(gap - 0.5f) < 1e-6f && std::fabs(bad - 0.15f) < 1e-6f,
               "the hard slash %d casts (path %d), the leap %d, 20 cm at 3 m/s %d; limits: hard %.3f, slow %.3f, still %.3f, a 0.1 s gap %.3f, not finite "
               "%.3f m",
               fast.asks, fast.asks == 2 && fast.ask[1].path, leap.asks, jump.asks, hard, slow, still, gap, bad);
        // ... Dima's machete (its tip 33 cm from the grip: knifestrike::kMacheteTipArm, hands.cpp's In::tipArm with it in the hand): the same hard slash
        // allows its tip's longer arc, the turn's share by its own arm; the knife's default arm as before.
        const float machete = knifestrike::JumpLimit(6.0f, 20.0f, 14, knifestrike::kMacheteTipArm);
        Report("K21b", "Dima's machete's tip (33 cm from the grip): the same hard slash allows its longer arc; the knife's arm the default, as before",
               machete > hard + 0.02f && machete <= knifestrike::kJumpMost && knifestrike::kMacheteTipArm > knifestrike::kTipArm &&
                   std::fabs(knifestrike::JumpLimit(6.0f, 20.0f, 14, knifestrike::kTipArm) - hard) < 1e-6f && knifestrike::In{}.tipArm == knifestrike::kTipArm,
               "the machete's limit %.3f m, the knife's %.3f m", machete, hard);
    }
    // K22: one press a swing: the speed-only swing's tap at a prompt (input.cpp: knifeswing answering a stealth kill) spends the swing (Spend): its blade's
    // contacts after press nothing, said why ("pressed already"); quiet again, the next swing strikes.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);       // (the blade cast; the speed-only swing's tap at the prompt this frame)
        knifestrike::Spend(g.s);
        g.Frame(3.0f, 0.04f);       // (the contact back: the swing pressed already)
        g.Frame(3.0f, 0.04f);
        const bool spent = g.strikes == 0 && g.lastWhy == Why::kStruck;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        Report("K22", "one press a swing: the speed-only swing's tap at a prompt spends the swing, its blade's contacts after press nothing (said: pressed "
                      "already); quiet again, the next swing strikes",
               spent && g.strikes == 1, "spent %d (why %d), the next swing %d strike(s)", spent, static_cast<int>(g.lastWhy), g.strikes);
    }
    // K23: the test's cast from the eye (In::test, the still blade: no path): asked from the game's eye to past the blade's tip; its contact strikes as the
    // blade's would, said as the eye's (Out::fromEye) and counted (eyeHits); never with a real swing's path cast, never with the eye not known.
    {
        Game g;
        g.meets = 1;
        g.in.test = true;
        g.Quiet(10);
        const knifestrike::Out a = g.Frame(3.0f, 0.0f);
        const bool asked = a.asks == 2 && !a.ask[0].fromEye && a.ask[1].fromEye && !a.ask[1].path && a.ask[1].from[1] == g.in.eye[1] &&
                           std::fabs(a.ask[1].to[2] - a.ask[0].to[2]) < 1e-6f;
        const knifestrike::Out b = g.Frame(3.0f, 0.0f);
        const bool struck = b.strike && b.kind == knifestrike::Kind::kSoldier && g.s.eyeHits >= 1;
        Game h;
        h.in.test = true;
        h.Quiet(10);
        h.Frame(3.0f, 0.04f);
        const knifestrike::Out moving = h.Frame(3.0f, 0.04f);  // (a moving blade: its path, no eye cast)
        Game n;
        n.in.test = true;
        n.in.eye[0] = std::nanf("");
        n.Quiet(10);
        const knifestrike::Out noEye = n.Frame(3.0f, 0.0f);
        Report("K23", "\"knifestrike test\": the still blade's cast from the game's eye to past its tip asked beside the blade's, its contact striking "
                      "(counted as the eye's); a moving blade casts its path instead; no eye known, none",
               asked && struck && moving.asks == 2 && moving.ask[1].path && !moving.ask[1].fromEye && noEye.asks == 1,
               "asked %d, struck %d (eye hits %u), moving %d casts (path %d), no eye %d casts", asked, struck, g.s.eyeHits, moving.asks,
               moving.asks == 2 && moving.ask[1].path, noEye.asks);
    }
    // K24: a strike's tap pressed watches for the takedown from its press; one barred (or never run: the hands' own word a frame on) drops the aim at once
    // and watches nothing; the aim stands from the strike till then (the game aims there before the press reaches it).
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        const knifestrike::Out s = g.Frame(3.0f, 0.04f);
        const bool before = s.strike && s.aim && g.s.pressSoldier && !g.s.watching;
        const knifestrike::Out after = g.Frame(0.2f);
        const bool pressed = after.aim && g.s.watching;
        Game u;
        u.meets = 1;
        u.tapPresses = false;
        u.Quiet(10);
        u.Frame(3.0f, 0.04f);
        u.Frame(3.0f, 0.04f);
        const knifestrike::Out ua = u.Frame(0.2f);
        int said = 0;
        for (int i = 0; i < 130; ++i) {
            const knifestrike::Out o = u.Frame(0.2f);
            said += o.takedown + o.slashOnly;
        }
        // (A wall struck, its tap pressed or not, while a soldier's watch runs leaves that watch be.)
        Game w;
        w.meets = 1;
        w.Quiet(10);
        w.Frame(3.0f, 0.04f);
        w.Frame(3.0f, 0.04f);  // (the soldier)
        w.Frame(0.2f);         // (its press: watched)
        w.Quiet(25);
        w.meets = 3;
        w.tapPresses = false;
        w.Frame(3.0f, 0.04f);
        w.Frame(3.0f, 0.04f);  // (the wall, 0.39 s on)
        w.Frame(0.2f);         // (its tap barred)
        const bool kept = w.strikes == 2 && w.s.watching;
        Report("K24", "a strike's tap pressed: its takedown watched from the press; barred or never run: the aim dropped at once, nothing watched (no "
                      "\"slash alone\" said for a slash never pressed); the aim stands from the strike to the press; a wall's strike leaves a soldier's "
                      "watch be",
               before && pressed && !ua.aim && !u.s.watching && said == 0 && kept,
               "before the press %d, pressed %d; unpressed: aim %d, watching %d, said %d; the watch kept through a wall's strike %d", before, pressed, ua.aim,
               u.s.watching, said, kept);
    }
}

// ---- The sneak takedown (part 6): the game's own, by its own conditions; watched, its scene the game's ----
void RowsTakedown() {
    // K13: a strike on a soldier, its tap pressed the frame after (input.cpp's Sync), then a scene 0.4 s on (the game's takedown: its camera, the knife out
    // of the hand that very frame): said as the takedown with its time from the press, the aim dropped at once; the watch goes on through the frame the
    // scene takes the knife out of the hand; nothing watched before the press.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);  // (strike)
        const bool awaiting = g.s.pressSoldier && !g.s.watching && g.last.aim;
        g.Frame(0.2f);  // (its tap pressed)
        const bool watching = g.s.watching && !g.s.pressSoldier && g.last.aim;
        bool takedown = false, aimAfter = true;
        uint64_t ms = 0;
        for (int i = 0; i < 60 && !takedown; ++i) {
            if (i == 27) {  // (0.39 s after the press: the scene begins, the knife out of the hand: knifehand's gate refuses in a scripted moment)
                g.in.scene = true;
                g.in.hand = -1;
            }
            const knifestrike::Out o = g.Frame(0.2f);
            if (o.takedown)
                takedown = true, ms = o.takedownMs, aimAfter = o.aim;
        }
        Report("K13", "a strike on a soldier, its tap pressed a frame on, then the game's own takedown scene 0.4 s after the press: said as the takedown "
                      "with its time, the aim at him dropped (the game's camera has the look), watched from the press (not before) through the frame the "
                      "scene takes the knife from the hand",
               awaiting && watching && takedown && ms >= 380 && ms <= 420 && !aimAfter && !g.s.watching,
               "awaiting its press %d, watching from it %d, takedown %d at %llu ms, aim after %d", awaiting, watching, takedown,
               static_cast<unsigned long long>(ms), aimAfter);
    }
    // K14: no scene within 1.5 s: the slash alone, said once; a world strike, a strike unpressed (its tap barred) and a scene with no strike watch nothing.
    {
        Game g;
        g.meets = 1;
        g.Quiet(10);
        g.Frame(3.0f, 0.04f);
        g.Frame(3.0f, 0.04f);
        int slash = 0, takedowns = 0;
        for (int i = 0; i < 130; ++i) {
            const knifestrike::Out o = g.Frame(0.2f);
            slash += o.slashOnly, takedowns += o.takedown;
        }
        Game w;
        w.meets = 3;
        w.Quiet(10);
        w.Frame(3.0f, 0.04f);
        w.Frame(3.0f, 0.04f);
        const bool wallWatch = w.s.watching;
        Game u;
        u.meets = 1;
        u.tapPresses = false;  // (its tap barred, or never run: input.cpp's word, or the hands' own a frame on)
        u.Quiet(10);
        u.Frame(3.0f, 0.04f);
        u.Frame(3.0f, 0.04f);
        u.in.scene = true;
        const knifestrike::Out uo = u.Frame(0.2f);
        Game n;
        n.Quiet(10);
        n.in.scene = true;
        const knifestrike::Out no = n.Frame(0.2f);
        Report("K14", "no scene within 1.5 s of a strike on a soldier: the game's slash alone, said once; a world strike, a strike whose tap pressed nothing "
                      "and a scene with no strike before it: no takedown said",
               slash == 1 && takedowns == 0 && !wallWatch && !uo.takedown && !uo.aim && !no.takedown && !no.slashOnly,
               "slash said %d, takedowns %d; the wall watched %d; unpressed takedown %d aim %d; a scene alone %d", slash, takedowns, wallWatch, uo.takedown,
               uo.aim, no.takedown);
    }
    // K15: the game's own conditions as its data has them (MeleeCommonSettings; MeleeEntityCommonData's places in the game's type info).
    Report("K15", "the takedown's conditions the game's own data's: 2.7 m (MeleeAttackDistance, +0x4C), 1.2 m of height (MaxAttackHeightDifference, "
                  "+0x50), 150 degrees (InvalidMeleeAttackZone, +0x48); the strike's reach inside them",
           knifestrike::kTakedownReach == 2.7f && knifestrike::kTakedownHeight == 1.2f && knifestrike::kTakedownInvalidZone == 150.0f &&
               knifestrike::kReach < knifestrike::kTakedownReach && knifestrike::kTakedownWatchMs >= 1000,
           "%.1f m, %.1f m, %.0f degrees; the strike's reach %.1f m; watched %llu ms", static_cast<double>(knifestrike::kTakedownReach),
           static_cast<double>(knifestrike::kTakedownHeight), static_cast<double>(knifestrike::kTakedownInvalidZone), static_cast<double>(knifestrike::kReach),
           static_cast<unsigned long long>(knifestrike::kTakedownWatchMs));
    // K16: a strike at a stealth kill's guard answers its prompt as knifeprompt answers the stealth kills: the strike's swing (input.cpp: kSwingAll for
    // its frame) at Uprising's stab prompt, live, taps the game's Fire once AT the prompt (counted the prompt's, not a slash in play); the same with the
    // speed-only swing (knifeswing held to the prompts while strikes are on) and with no prompt the strike's slash in play.
    {
        const auto stab = [] {
            knifeprompt::Prompt p;
            p.targeted = true, p.entity = 0x2E41A0C0, p.action = 7, p.kind = 0, p.hold = 0.0f, p.radius = 1.5f, p.enabled = true, p.uses = 0, p.maxUses = 1;
            return p;
        };
        const auto run = [&](bool prompt, int swingMode) {
            knifeprompt::State s;
            knifeprompt::In in;
            in.nowMs = 9000000;
            in.front = true;
            in.melee = knifeprompt::Melee::kKnife;
            in.onFoot = true;
            in.read[0] = in.read[1] = true;
            if (prompt)
                in.prompt = stab();
            knifeprompt::Step(s, in);  // (the prompt comes)
            in.nowMs += 300;
            in.swing = true;
            in.swingHand = 1;
            in.swingSpeed = 3.0f;
            in.swingMode = swingMode;
            const knifeprompt::Out o = knifeprompt::Step(s, in);
            return std::make_pair(o, s.taps);
        };
        const auto atPrompt = run(true, knifeprompt::kSwingAll), byPromptSwing = run(true, knifeprompt::kSwingPrompts), inPlay = run(false, knifeprompt::kSwingAll),
                   speedOnlyInPlay = run(false, knifeprompt::kSwingPrompts);
        const bool prompt = atPrompt.first.began && atPrompt.first.bySwing && !atPrompt.first.slash && atPrompt.second == 1 && atPrompt.first.fire;
        const bool speedOnly = byPromptSwing.first.began && !byPromptSwing.first.slash && byPromptSwing.second == 1;
        const bool slash = inPlay.first.began && inPlay.first.slash;
        const bool held = !speedOnlyInPlay.first.began && speedOnlyInPlay.first.swingBar == knifeprompt::Bar::kSwingOff;
        Report("K16", "a strike at a stealth kill's guard answers its prompt as the stealth kills are answered today (Fire tapped once at the prompt, "
                      "counted its own); the speed-only swing answers it too, and with no prompt presses nothing in play (the strike's slash does)",
               prompt && speedOnly && slash && held, "at the prompt %d, the speed-only swing %d, the strike in play %d, the speed-only swing in play held %d",
               prompt, speedOnly, slash, held);
    }
}

void RowsSource() {
    std::string hands, input, runtime, skin, ground;
    const bool read = SlurpSource("src\\hands.cpp", hands) && SlurpSource("src\\input.cpp", input) && SlurpSource("src\\xr_runtime.cpp", runtime) &&
                      SlurpSource("src\\skin.cpp", skin) && SlurpSource("src\\ground.cpp", ground);
    if (!read) {
        Report("S1", "the sources read", false, "src\\hands.cpp, input.cpp, xr_runtime.cpp, skin.cpp or ground.cpp NOT FOUND beside the build folder or here");
        return;
    }
    // hands.cpp: the step once a frame after the aim's publishing; the blade from the knife's glove at its rest (Place, kHold.rel), in the world by the
    // latest picture; the casts asked by Sweep with knifestrike's flags, each pending one's answer by SweepBack; barred in a scene, a fight, a seat, off
    // foot; the strike handed on by its serial.
    const std::string update = BodyOf(hands, "void Update(const XrPosef& head) {");
    const std::string step = BodyOf(hands, "void KnifeStrikeStep(const skin::HandTargets& t, const float* headPose) {");
    const bool handsOk = Before(update, "PublishAim(t, head, aim, headTurn, frameSeconds);", "KnifeStrikeStep(t, headPose);") &&
                         Has(step, "knifehand::Place(in.hand, glove, kniferows::HoldOf(machete).rel, knife);") &&
                         Has(step, "Transform(knife, machete ? kniferows::kMacheteTip : knifestrike::kTip, tip);") &&
                         Has(step, "in.tipArm = machete ? knifestrike::kMacheteTipArm : knifestrike::kTipArm;") && Has(step, "const bool machete = g_knifeMachete;") &&
                         Has(step, "skin::LatestSeenFrom(seenFrom, origin)") &&
                         Has(step, "ground::Sweep(o.ask[i].from, o.ask[i].to, knifestrike::kFlags)") && Has(step, "ground::SweepBack(b.serial, h)") &&
                         Has(step, "input::InCutscene() || input::QteFightLive() || mountseat::InVehicle() ||") && Has(step, "input::OnFoot() != 1") &&
                         Has(step, "g_strikeSerial.fetch_add(1, std::memory_order_release);") && Has(step, "in.self = input::PlayerPhysics();") &&
                         Has(step, "in.on = input::KnifeSwingSpeed();") && Has(step, "in.hand = g_on ? g_knifeInHand : -1;") &&
                         Has(BodyOf(hands, "bool KnifeStrikeNew(uint32_t& seen, int& hand, float& speed) {"), "if (now < at || now - at > kStrikeFreshMs) {") &&
                         Has(step, "in.scene = g_scripted.load(std::memory_order_relaxed) || input::InCutscene();") &&
                         Before(step, "in.scene = g_scripted.load(", "if (mode == knifestrike::kModeOff || in.hand < 0) {") &&
                         Has(step, "KnifeStrikeTakedownSay(o, in.nowMs);") &&
                         Has(step, "if (g_strikeTest.load(std::memory_order_relaxed) && input::StandingIn() && (in.hand == 1 ? g_rightSeen : t.left)) {") &&
                         Has(BodyOf(hands, "void KnifeStrikePressed(bool pressed, const char* why) {"), "knifestrike::Unpressed(g_strike);");
    // ... the settle of 1c43a51: the eye the game's own (GameShotEye; the picture's head only after it), the reach and the aim from it (RoomWay), each
    // point weighed against the aim's limit with the aim the hand's; the test's cast from the eye; the tip's turn; a strike not taken up by the next
    // Update said never pressed (before the mode's own return), the takedown watched from the press, the speed-only swing's tap spending the swing.
    const std::string pressedBody = BodyOf(hands, "void KnifeStrikePressed(bool pressed, const char* why) {");
    const bool settledHands =
        Has(step, "bool eyeKnown = skin::GameShotEye(in.eye) && Finite(in.eye, 3);") &&
        Before(step, "skin::GameShotEye(in.eye)", "in.eye[i] = seenFrom[i * 4 + 3] + origin[i];") &&
        Has(step, "knifestrike::RoomWay(back, headPose, in.eye, point, way)") &&
        Has(step, "const bool aimable = config::Get().controllerAim && config::Get().headTracking;") &&
        Has(step, "const bool made = b.status == 1 && b.hit && aimable && roomWay(b.point, way);") &&
        Has(step, "b.beyond = b.status == 1 && b.hit && (!made || !knifestrike::WithinAim(way, facing, limit, &yawOff, &pitchOff));") &&
        Has(step, "const float limit = config::Get().maxAimOffsetDeg;") && Has(step, "if (o.aim && roomWay(o.aimAt, d)) {") &&
        Has(step, "in.test = true;") && Has(step, "in.speed, in.nowMs, o.ask[i].fromEye);") && Has(step, "in.angular = ") &&
        Has(step, "serial != g_strikeTaken.load(std::memory_order_relaxed) && g_strikeMadeIn != g_updateSerial) {") &&
        Before(step, "g_strikeMadeIn != g_updateSerial) {", "if (mode == knifestrike::kModeOff || in.hand < 0) {") &&
        Has(step, "g_strikeMadeIn = g_updateSerial;") && Has(pressedBody, "knifestrike::Pressed(g_strike, GetTickCount64());") &&
        Has(BodyOf(hands, "bool KnifeStrikeNew(uint32_t& seen, int& hand, float& speed) {"), "g_strikeTaken.exchange(serial, std::memory_order_relaxed) == serial") &&
        Has(BodyOf(hands, "void KnifeStrikeSpend() {"), "knifestrike::Spend(g_strike);");
    // input.cpp: a strike pressed as a swing's tap in play (kSwingAll), the speed-only swing to the prompts alone while strikes are on (away from a prompt
    // on Fire not handed on), the word back, one press a swing both ways; the same in KnifeAlone (nobody in the headset: "knifestrike test" with the
    // stand-in, KnifeAloneOn); the player's own physics whenever proved.
    const std::string knifeStep = BodyOf(input, "bool KnifeStep(bool triggerDown) {"), strikeTake = BodyOf(input, "bool KnifeStrikeTake(knifeprompt::In& in) {"),
                      after = BodyOf(input, "void KnifeStrikeAfter(const knifeprompt::Out& o, bool strike) {"), alone = BodyOf(input, "void KnifeAlone() {");
    const bool inputOk = Has(strikeTake, "const bool strike = hands::KnifeStrikeNew(g_strikeSeen, hand, speed);") && Has(strikeTake, "in.swingMode = knifeprompt::kSwingAll;") &&
                         Has(strikeTake, "in.swingMode = knifeprompt::kSwingPrompts;\n    if (in.swing && !(knifeprompt::OnFire(in.prompt) && in.front))\n        in.swing = false;") &&
                         Has(BodyOf(input, "knifeswing::Out KnifeSwingStep(const knifeprompt::In& kin) {"),
                             "if (hands::KnifeStrikeMode() != 0)\n        in.mode = knifeswing::kModePrompts;") &&
                         Has(after, "hands::KnifeStrikePressed(tapped, tapped ? \"\" : knifeprompt::BarWord(o.swingBar));") &&
                         Has(after, "knifeswing::Spend(g_knifeSwing);") && Has(after, "hands::KnifeStrikeSpend();") &&
                         Before(knifeStep, "const bool strike = KnifeStrikeTake(in);", "const knifeprompt::Out o = knifeprompt::Step(g_knife, in);") &&
                         Before(knifeStep, "const knifeprompt::Out o = knifeprompt::Step(g_knife, in);", "KnifeStrikeAfter(o, strike);") &&
                         Before(alone, "const bool strike = KnifeStrikeTake(in);", "const knifeprompt::Out o = knifeprompt::Step(g_knife, in);") &&
                         Before(alone, "KnifeStrikeAfter(o, strike);", "KnifeAloneSend(o.fire);") &&
                         Has(BodyOf(input, "bool KnifeAloneOn() {"), "(hands::KnifeStrikeMode() != 0 && hands::KnifeStrikeTest())") &&
                         Has(BodyOf(input, "void WatchPose() {"), "g_playerPhysics.store(g_pose.physics, std::memory_order_relaxed);") &&
                         Has(BodyOf(input, "uint32_t PlayerPhysics() {"), "return g_playerPhysics.load(std::memory_order_relaxed);");
    // xr_runtime.cpp: the aim at what was struck before the aim's limit and its write.
    const bool aimOk = Has(runtime, "if (!fromHands && useHand && hands::KnifeStrikeAim(strikeAim))\n            LookAngles(strikeAim, yaw, pitch);") &&
                       Before(runtime, "hands::KnifeStrikeAim(strikeAim)", "float limit = config::Get().maxAimOffsetDeg * kPi / 180.0f;");
    // skin.cpp: the word (0 off, the default; 1; soldiers), off again with the line gone and with no file.
    const bool wordOk = Has(skin, "weaponwords::WordAt(line, \"knifestrike\")") && Has(skin, "weaponwords::WordAt(rest, \"soldiers\")") &&
                        Has(skin, "if (!sawKnifeStrike)\n        hands::SetKnifeStrike(knifestrike::kModeOff);") &&
                        Has(skin, "hands::SetKnifeStrike(knifestrike::kModeOff);  // (the knife's real-time swings off, as with no line)");
    // ground.cpp: the sweeps cast first, along their own segment, kept by serial and never remembered as the ground.
    const std::string take = BodyOf(ground, "int TakeLocked(Request* out, ULONGLONG now) {");
    const std::string store = BodyOf(ground, "void StoreLocked(const Cast& c, uint32_t generation, ULONGLONG now) {");
    const bool groundOk = Has(take, "for (const Purpose p : {kForSweep, kForProbe,") &&
                          Has(ground, "    if (q.purpose == kForSweep)\n        to = Vec4{{q.to[0], q.to[1], q.to[2], 0.0f}};") &&
                          Before(store, "if (p == kForSweep) {", "const Ray ray = RayOf(c, now);") && Has(store, "slot.serial = c.asked.serial;");
    Report("S1", "the wiring: hands.cpp's step after the aim's publishing (the blade at its rest in the knife's glove, in the world by the latest picture, "
                 "cast by Sweep with knifestrike's flags, answers by SweepBack, barred in scenes, fights, seats, off foot; a strike taken up late never "
                 "pressed; the game's own eye, the aim's limit, the test's cast from the eye, a strike no tap took up said, the watch from the press); "
                 "input.cpp's tap for a strike (kSwingAll, the speed-only swing to prompts alone, the word back, one press a swing, KnifeAlone's with the "
                 "stand-in, the player's physics whenever proved); xr_runtime.cpp's aim before its limit; skin.cpp's word, off by default; ground.cpp's "
                 "sweeps first, on their own segment, kept by serial",
           handsOk && settledHands && inputOk && aimOk && wordOk && groundOk, "hands %d (the settle's %d), input %d, aim %d, word %d, ground %d", handsOk,
           settledHands, inputOk, aimOk, wordOk, groundOk);
}

void RowTime() {
    Game g;
    g.meets = 1;
    const auto t0 = std::chrono::steady_clock::now();
    constexpr int kRuns = 20000;
    for (int i = 0; i < kRuns; ++i)
        g.Frame(i % 20 < 10 ? 0.2f : 3.0f, i % 20 < 10 ? 0.0f : 0.04f);
    const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / kRuns;
    Report("T", "a frame's step well under 5 us (a frame is 8-14 ms)", us < 5.0, "%.3f us a frame (%d frames, %d strikes)", us, kRuns, g.strikes);
}

}  // namespace

int main() {
    RowsStrike();
    RowsTakedown();
    RowTestSwing();
    RowsSettle();
    RowsSource();
    RowTime();
    std::printf("\nknifestriketest: %d checks, %d failed\n", g_counted, g_failed);
    return g_failed;
}
