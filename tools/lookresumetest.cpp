// The look angles kept through a cutscene and taken up again at its end (src/lookresume.h, aim.cpp's ResumeFrame): its check against a simulated game,
// header only. The game reads one slot at each of its ticks (30 a second) and builds its weapon camera from it each frame (90 a second), a tick behind;
// it copies the slot it reads over the row's others at each tick. The mod writes the hand's look to the kept address from the third calm picture after a
// scene. Each check prints PASS or FAIL, then the totals; the exit code is the number failed.
//   r1  the slot the game reads, the hand 5 degrees off the scene's view, still: found within 150 ms of the first write
//   r2  ... the stick turning 2.5 degrees a frame (the owner's turns through every gap of 2026-12-03): found within 150 ms
//   r3  a copy the game rebuilds at each tick from the slot it reads: never found, failed within 100 ms
//   r4  a slot nothing reads or writes any more (kept, the camera never follows): never found, failed within 150 ms
//   r5  firing: failed at once
//   r6  the gun's raise after a scene (the camera's pitch 0.04 off, dying away in 0.5 s): found; 0.08 off: failed, never found
//   r7  one mouse move still landing (one build 2 degrees off): found; two: failed
//   r8  the game turning the look itself (a scripted turn, 2 degrees a frame): failed, never found
//   r9  never found without a build that moved 1.1 degrees or more in yaw on the writes (a sweep of hands still and turning, offsets, raises and the three
//       kinds of slot: only the slot the game reads is ever found), and the hand within 1.1 degrees of the scene's view isn't tried (HasPower)
//   r10 the wiring as the sources have it (srcim.cpp, skin.cpp, xr_runtime.cpp of the folder it is run from; SKIP elsewhere, or before this rule)
// Usage: lookresumetest. Reads the sources only (r10).

#include "../src/lookresume.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

namespace {

int g_checks = 0, g_failed = 0;
void Check(bool ok, const char* what) {
    ++g_checks;
    g_failed += !ok;
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
}

constexpr float kDeg = 3.14159265f / 180.0f;

enum class Kind { kRead, kCopy, kStale };

struct Run {
    Kind kind = Kind::kRead;
    float handOff = 5.0f * kDeg;  // the hand's yaw from the scene's view at the first write
    float turnPerFrame = 0.0f;    // the stick's turn a frame (rad)
    float pitchOff = 0.02f;       // the hand's pitch from the scene's view
    float raise = 0.0f;           // the camera's pitch off the slot's at the first write, dying away in 0.5 s
    int movesInFlight = 0;        // builds 2 degrees off (a mouse move landing), from the second build
    float gameTurn = 0.0f;        // the game's own turn of the slot it reads, a tick (rad)
    bool firingAt3 = false;       // firing from the third frame
    uint64_t tickPhase = 13;      // ms from the first write to the game's first tick
};

struct Result {
    lookresume::Step step = lookresume::Step::kGoingOn;
    uint64_t ms = 0;  // from the first write
    const char* why = nullptr;
    lookresume::Check check;
};

Result Simulate(const Run& run) {
    constexpr uint64_t kFrame = 11, kTick = 33, kFrom = 500000;
    const float scene[2] = {2.0f, 0.10f};  // where the scene left the game's view (and the slot it reads)
    float readSlot[2] = {scene[0], scene[1]}, ours[2] = {scene[0], scene[1]}, cameraFrom[2] = {scene[0], scene[1]};
    // The hand's look at time t (ms from the first write).
    const auto target = [&](uint64_t t, float* out) {
        out[0] = scene[0] + run.handOff + run.turnPerFrame * static_cast<float>(t / kFrame);
        out[1] = scene[1] + run.pitchOff;
    };
    const auto raise = [&](uint64_t t) { return t >= 500 ? 0.0f : run.raise * (1.0f - static_cast<float>(t) / 500.0f); };
    Result result;
    lookresume::Check& c = result.check;
    lookresume::Begin(c, scene[0], scene[1] + raise(0), kFrom);
    float want[2];
    target(0, want);
    ours[0] = want[0], ours[1] = want[1];
    if (run.kind == Kind::kRead)
        readSlot[0] = ours[0], readSlot[1] = ours[1];
    lookresume::Wrote(c, want[0], want[1]);
    uint64_t nextTick = run.tickPhase;
    int builds = 0;
    for (uint64_t t = kFrame; t <= 1000; t += kFrame) {
        while (nextTick <= t) {  // the game's tick: its own turn, the slot read, the copies rebuilt
            readSlot[0] += run.gameTurn;
            if (run.kind == Kind::kRead)
                ours[0] = readSlot[0], ours[1] = readSlot[1];
            cameraFrom[0] = readSlot[0], cameraFrom[1] = readSlot[1];
            if (run.kind == Kind::kCopy)
                ours[0] = readSlot[0], ours[1] = readSlot[1];
            nextTick += kTick;
        }
        ++builds;
        float cameraYaw = cameraFrom[0], cameraPitch = cameraFrom[1] + raise(t);
        if (builds >= 2 && builds < 2 + run.movesInFlight)
            cameraYaw += 2.0f * kDeg;
        const bool firing = run.firingAt3 && t >= 3 * kFrame;
        result.step = lookresume::Note(c, ours[0], ours[1], true, cameraYaw, cameraPitch, firing, kFrom + t, &result.why);
        result.ms = t;
        if (result.step != lookresume::Step::kGoingOn)
            return result;
        target(t, want);  // this frame's write, over the value just read
        ours[0] = want[0], ours[1] = want[1];
        if (run.kind == Kind::kRead)
            readSlot[0] = ours[0], readSlot[1] = ours[1];
        lookresume::Wrote(c, want[0], want[1]);
    }
    return result;
}

bool Found(const Result& r, uint64_t within) {
    return r.step == lookresume::Step::kFound && r.ms <= within;
}
bool Failed(const Result& r, uint64_t within) {
    return r.step == lookresume::Step::kFailed && r.ms <= within;
}

void Rows() {
    Run still;
    const Result r1 = Simulate(still);
    std::printf("     r1: %s at %llu ms (%d builds on the writes)\n", r1.step == lookresume::Step::kFound ? "found" : "not found",
                static_cast<unsigned long long>(r1.ms), r1.check.followed);
    Check(Found(r1, 150), "r1 the slot the game reads, the hand 5 degrees off, still: found within 150 ms of the first write");

    Run turning;
    turning.turnPerFrame = 2.5f * kDeg;
    Check(Found(Simulate(turning), 150), "r2 the slot the game reads, the stick turning 2.5 degrees a frame: found within 150 ms");
    turning.turnPerFrame = -2.5f * kDeg;
    turning.handOff = 0.5f * kDeg;
    Check(Found(Simulate(turning), 150), "r2 ... turning the other way from half a degree off: found within 150 ms");

    Run copy;
    copy.kind = Kind::kCopy;
    const Result r3 = Simulate(copy);
    Check(Failed(r3, 100), "r3 a copy the game rebuilds at each tick: failed within 100 ms, never found");

    Run stale;
    stale.kind = Kind::kStale;
    const Result r4 = Simulate(stale);
    Check(Failed(r4, 150), "r4 a slot nothing reads any more: failed within 150 ms, never found");

    Run firing;
    firing.firingAt3 = true;
    const Result r5 = Simulate(firing);
    Check(r5.step == lookresume::Step::kFailed && r5.why && std::string_view(r5.why) == "firing", "r5 firing: failed");

    Run raised;
    raised.raise = 0.04f;
    Check(Found(Simulate(raised), 150), "r6 the gun's raise (the camera's pitch 0.04 off, dying away): found");
    raised.raise = 0.08f;
    const Result r6b = Simulate(raised);
    Check(r6b.step != lookresume::Step::kFound, "r6 a raise of 0.08: never found");

    Run inFlight;
    inFlight.movesInFlight = 1;
    Check(Found(Simulate(inFlight), 150), "r7 one mouse move still landing: found");
    inFlight.movesInFlight = 2;
    Check(Simulate(inFlight).step == lookresume::Step::kFailed, "r7 two: failed");

    Run scripted;
    scripted.gameTurn = 6.0f * kDeg;  // a tick: 2 degrees a frame
    const Result r8 = Simulate(scripted);
    Check(r8.step == lookresume::Step::kFailed, "r8 the game turning the look itself: failed, never found");
}

void Sweep() {
    int runs = 0, wrongFinds = 0, readFound = 0, readRuns = 0, untried = 0;
    const Kind kinds[] = {Kind::kRead, Kind::kCopy, Kind::kStale};
    const float offs[] = {-12.0f, -5.0f, -1.5f, -0.8f, 0.5f, 1.5f, 3.0f, 8.0f, 20.0f};
    const float turns[] = {-3.0f, -1.0f, 0.0f, 0.5f, 2.5f};
    const float raises[] = {0.0f, 0.02f, 0.045f};
    const float pitches[] = {-0.04f, 0.0f, 0.03f};
    for (const Kind kind : kinds)
        for (const float off : offs)
            for (const float turn : turns)
                for (const float raise : raises)
                    for (const float pitch : pitches)
                        for (uint64_t phase = 1; phase <= 33; phase += 8) {
                            Run run;
                            run.kind = kind;
                            run.handOff = off * kDeg;
                            run.turnPerFrame = turn * kDeg;
                            run.raise = raise;
                            run.pitchOff = pitch;
                            run.tickPhase = phase;
                            if (!lookresume::HasPower(2.0f + run.handOff, 2.0f)) {
                                ++untried;
                                continue;
                            }
                            ++runs;
                            const Result r = Simulate(run);
                            if (r.step == lookresume::Step::kFound && (kind != Kind::kRead || !r.check.power))
                                ++wrongFinds;
                            if (kind == Kind::kRead) {
                                ++readRuns;
                                readFound += r.step == lookresume::Step::kFound && r.ms <= 200;
                            }
                        }
    std::printf("     r9: %d runs, %d of %d with the slot the game reads found within 200 ms, %d not tried\n", runs, readFound, readRuns, untried);
    Check(wrongFinds == 0, "r9 never found but the slot the game reads, with a build moved 1.1 degrees or more on the writes");
    Check(readFound == readRuns, "r9 the slot the game reads always found within 200 ms (hands still and turning, raises up to 0.045, any tick phase)");
    Check(!lookresume::HasPower(2.0f + 0.5f * kDeg, 2.0f) && lookresume::HasPower(2.0f + 1.5f * kDeg, 2.0f) &&
              lookresume::HasPower(0.005f, 6.28f) == false && lookresume::HasPower(0.05f, 6.27f) && untried > 0,
          "r9 the hand within 1.1 degrees of the scene's view isn't tried (across the turn's wrap too)");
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
    std::string aim, skin, xr;
    if (!Read("src\\aim.cpp", aim) || !Read("src\\skin.cpp", skin) || !Read("src\\xr_runtime.cpp", xr)) {
        std::printf("SKIP r10 the wiring: the sources not here (run from the project's folder or a lane's)\n");
        return;
    }
    if (aim.find("#include \"lookresume.h\"") == std::string::npos) {
        std::printf("SKIP r10 the wiring: these sources keep nothing through a scene (main before this lane's merge)\n");
        return;
    }
    struct Want {
        const std::string* text;
        const char* line;
    } const wants[] = {
        {&aim, "lookresume::Note(r.check, slotYaw, slotPitch, fresh, cameraYaw, cameraPitch, firing, now, &reason);"},
        {&aim, "KeepForScene(yawAddress, tick);"},
        {&aim, "if (g_mouseQuiet)"},
        {&skin, "aim::SetResume(lookResume != 0);"},
        {&xr, "aim::NoteScene(g_sceneRaw);"},
    };
    int wrong = 0;
    for (const Want& w : wants)
        if (w.text->find(w.line) == std::string::npos) {
            ++wrong;
            std::printf("     missing: %s\n", w.line);
        }
    Check(wrong == 0, "r10 the look kept at a match, the scenes counted, mouse aim quiet while written, \"lookresume\" read from weapon.txt");
}

}  // namespace

int main() {
    Rows();
    Sweep();
    Wiring();
    std::printf("%d checks, %d failed\n", g_checks, g_failed);
    return g_failed;
}
