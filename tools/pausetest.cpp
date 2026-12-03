// The game's pause menu from the controllers (src/pausemenu.h, header only, as input.cpp's PauseStep runs it), without the game, at 72 frames a second:
//   p1  B held 1.5 s: Escape down once at 1.5 s and up 0.1 s later, nothing before; held on for 10 s, nothing more; let go and held again, again (the
//       menu closed by the same)
//   p2  nothing pressed by a tap of B, by B held 1.4 s, nor by B held across many short holds
//   p3  never sent: off (pausebutton 0), bf3 not in front, a quick-time event live, a prompt to use, a scripted scene, the hold already the claymore's,
//       a Ctrl, Alt or Windows key down (the head's real crouch holding Left Ctrl: Ctrl+Esc is Windows' Start menu, the review of 2026-12-02): each said
//       once a hold; one that ends before the 1.5 s lets it go (the crouch let go too); one that begins at 1.5 s stops it; the keys taken for Ctrl, Alt
//       and Windows, and those not (Shift, Escape, E, X, Enter, Space)
//   p4  Escape never left down: bf3 out of front while it's down lets it go at once; the let-go of everything (the headset off) lets it go and forgets
//       the hold under way (no press later in it); EscapeDown from its press to its release only
//   p5  B on the controllers (src\input.cpp's own bindings and src\xrprofiles.h's Touch layout, read from the folder it's run from; SKIP elsewhere): the
//       right B on the Steam Frame, the Quest's Touch, the Index and the Touch layout's others; no D-pad and no View needed
//   p6  the wiring as the sources have it (SKIP for sources without it): B read before the seat's quiet rule and any other use, the step after the
//       mappings, Escape let go by ReleaseAll, sent as itself (no action of the player's on it), the weapon.txt word read standing alone and on again
//       without its line; Ctrl, Alt and the Windows keys read by the mod's own record and Windows' state, the head's crouch key held back while
//       Escape is down
//   p7  the time
// Usage: pausetest   (the exit code is the number of failed checks)

#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/pausemenu.h"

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
    std::string out;
    out.reserve(text.size());
    for (char c : text)
        if (c != '\r')
            out += c;
    return out;
}

// A run of frames: what's pressed and let go when, and each hold's refusal said.
struct Event {
    double at;  // ms
    bool press;
};
struct Run {
    std::vector<Event> events;
    std::vector<pausemenu::Why> said;
    bool downAtEnd = false;
};
// b(t), the rest of In by t too; lasting ms; letGoAt: the let-go of everything at that time (-1 none).
template <class B, class Fill>
Run Play(double ms, B b, Fill fill, double letGoAt = -1.0) {
    pausemenu::State s;
    Run r;
    bool down = false, letGone = false;
    for (double t = 0.0; t < ms; t += 1000.0 / 72.0) {
        if (letGoAt >= 0.0 && t >= letGoAt && !letGone) {
            letGone = true;
            if (pausemenu::LetGo(s)) {
                r.events.push_back({t, false});
                down = false;
            }
        }
        pausemenu::In in;
        in.nowMs = static_cast<unsigned long long>(t);
        in.b = b(t);
        in.front = true;
        fill(in, t);
        const pausemenu::Out o = pausemenu::Step(s, in);
        if (o.release) {
            r.events.push_back({t, false});
            down = false;
        }
        if (o.press) {
            r.events.push_back({t, true});
            down = true;
        }
        if (o.refused != pausemenu::Why::kNone)
            r.said.push_back(o.refused);
    }
    r.downAtEnd = down;
    return r;
}
auto kAsIs = [](pausemenu::In&, double) {};

std::string Events(const Run& r) {
    std::string s;
    char one[48];
    for (const Event& e : r.events) {
        std::snprintf(one, sizeof(one), "%s%s %.0f", s.empty() ? "" : ", ", e.press ? "down" : "up", e.at);
        s += one;
    }
    return s.empty() ? "nothing" : s;
}

// ---- p1, p2 ----
void RowHold() {
    // Held from 200 ms for 10 s; let go at 10.2 s; held again from 11 s to 13 s.
    const Run r = Play(14000.0, [](double t) { return (t >= 200.0 && t < 10200.0) || (t >= 11000.0 && t < 13000.0); }, kAsIs);
    bool pass = r.events.size() == 4 && r.events[0].press && r.events[0].at >= 1700.0 && r.events[0].at < 1720.0 && !r.events[1].press &&
                r.events[1].at - r.events[0].at >= 100.0 && r.events[1].at - r.events[0].at < 115.0 && r.events[2].press && r.events[2].at >= 12500.0 &&
                r.events[2].at < 12520.0 && !r.events[3].press && r.said.empty() && !r.downAtEnd;
    Report("p1", "B held 1.5 s: Escape down once at 1.5 s, up 0.1 s later; held 10 s, once; let go and held again, again", pass, "%s; %zu refusals said",
           Events(r).c_str(), r.said.size());
    const Run tap = Play(3000.0, [](double t) { return t >= 200.0 && t < 500.0; }, kAsIs);
    const Run short1 = Play(3000.0, [](double t) { return t >= 200.0 && t < 1600.0; }, kAsIs);
    // Many short holds, 1.2 s each with 0.1 s between: never 1.5 s at once.
    const Run many = Play(12000.0, [](double t) { return std::fmod(t, 1300.0) < 1200.0; }, kAsIs);
    Report("p2", "nothing by a tap of B, by B held 1.4 s, nor by many holds of 1.2 s", tap.events.empty() && short1.events.empty() && many.events.empty(),
           "tap %s; 1.4 s %s; many %s", Events(tap).c_str(), Events(short1).c_str(), Events(many).c_str());
}

// ---- p3 ----
void RowRefused() {
    auto held = [](double t) { return t >= 200.0 && t < 3000.0; };
    struct Case {
        const char* what;
        pausemenu::Why why;
        void (*fill)(pausemenu::In&, double);
    };
    const Case cases[] = {
        {"pausebutton 0", pausemenu::Why::kOff, [](pausemenu::In& in, double) { in.on = false; }},
        {"bf3 not in front", pausemenu::Why::kBehind, [](pausemenu::In& in, double) { in.front = false; }},
        {"a quick-time event", pausemenu::Why::kQuickTime, [](pausemenu::In& in, double) { in.quickTime = true; }},
        {"a prompt to use", pausemenu::Why::kPrompt, [](pausemenu::In& in, double) { in.prompt = true; }},
        {"a scripted scene", pausemenu::Why::kScene, [](pausemenu::In& in, double) { in.scene = true; }},
        {"the hold the claymore's", pausemenu::Why::kTaken, [](pausemenu::In& in, double t) { in.taken = t >= 900.0; }},
        {"a quick-time event beginning at 1.5 s", pausemenu::Why::kQuickTime, [](pausemenu::In& in, double t) { in.quickTime = t >= 1690.0; }},
        // (The head's real crouch holding the game's crouch-and-hold, Left Ctrl, all through the hold: Ctrl+Esc would be Windows' Start menu.)
        {"the crouch key (Left Ctrl) held", pausemenu::Why::kModifier, [](pausemenu::In& in, double) { in.modifier = true; }},
        {"Ctrl going down at 1.5 s", pausemenu::Why::kModifier, [](pausemenu::In& in, double t) { in.modifier = t >= 1690.0; }},
    };
    int wrong = 0;
    std::string list;
    for (const Case& c : cases) {
        const Run r = Play(4000.0, held, c.fill);
        if (!r.events.empty() || r.said.size() != 1 || r.said[0] != c.why) {
            ++wrong;
            list += list.empty() ? "" : "; ";
            list += std::string(c.what) + ": " + Events(r) + ", said " + std::to_string(r.said.size());
        }
    }
    // A prompt that's over before the 1.5 s: sent at 1.5 s. Likewise a crouch let go (Left Ctrl up) at 1.2 s.
    const Run over = Play(4000.0, held, [](pausemenu::In& in, double t) { in.prompt = t < 1200.0; });
    const bool overSent = over.events.size() == 2 && over.events[0].press && over.said.empty();
    const Run stood = Play(4000.0, held, [](pausemenu::In& in, double t) { in.modifier = t < 1200.0; });
    const bool stoodSent = stood.events.size() == 2 && stood.events[0].press && stood.said.empty();
    // The keys that make Escape Windows' own: Left and Right Ctrl, Left and Right Alt, the Windows keys; never Shift (the sprint's), Escape, E or X.
    const unsigned char modifiers[] = {0x1D, 0x9D, 0x38, 0xB8, 0xDB, 0xDC}, others[] = {0x2A, 0x36, 0x01, 0x12, 0x2D, 0x1C, 0x39};
    int keysWrong = 0;
    for (unsigned char k : modifiers)
        keysWrong += !pausemenu::Modifier(k);
    for (unsigned char k : others)
        keysWrong += pausemenu::Modifier(k);
    Report("p3", "never sent off, behind, in a quick-time event, at a prompt, in a scene, on the claymore's hold, nor with Ctrl, Alt or a Windows key down "
                 "(the real crouch's Left Ctrl: Ctrl+Esc is Windows' Start menu): each said once a hold; a prompt gone or the crouch let go before 1.5 s "
                 "lets it go",
           wrong == 0 && overSent && stoodSent && keysWrong == 0, "%d of %d cases wrong%s%s; a prompt over at 1.2 s: %s; Ctrl let go at 1.2 s: %s; the keys "
           "taken for Ctrl, Alt or Windows: %d wrong of %d",
           wrong, static_cast<int>(sizeof(cases) / sizeof(cases[0])), list.empty() ? "" : ": ", list.c_str(), Events(over).c_str(), Events(stood).c_str(),
           keysWrong, static_cast<int>(sizeof(modifiers) + sizeof(others)));
}

// ---- p4 ----
void RowLetGo() {
    // bf3 out of front 40 ms after Escape went down: let go at once (the next frame), not at 0.1 s.
    const Run behind = Play(4000.0, [](double t) { return t >= 200.0 && t < 3000.0; }, [](pausemenu::In& in, double t) { in.front = !(t >= 1730.0 && t < 2500.0); });
    const bool behindOk = behind.events.size() == 2 && behind.events[0].press && !behind.events[1].press && behind.events[1].at - behind.events[0].at < 60.0 &&
                          !behind.downAtEnd;
    // Everything let go (the headset off) 50 ms after Escape went down: up then; and a hold under way at the let-go never presses (held from 3 s, the let-go at
    // 3.5 s, held on to 6 s).
    const Run off = Play(4000.0, [](double t) { return t >= 200.0 && t < 3000.0; }, kAsIs, 1740.0);
    const bool offOk = off.events.size() == 2 && off.events[0].press && !off.events[1].press && off.events[1].at < 1760.0 && !off.downAtEnd;
    const Run forgot = Play(7000.0, [](double t) { return t >= 3000.0 && t < 6000.0; }, kAsIs, 3500.0);
    // EscapeDown from its press to its release only (input.cpp holds the head's crouch key back meanwhile, so no Ctrl goes down with it).
    pausemenu::State s;
    pausemenu::In in;
    in.front = in.b = true;
    bool downs[5] = {};
    const unsigned long long times[5] = {0, 1499, 1500, 1599, 1600};
    for (int i = 0; i < 5; ++i) {
        in.nowMs = times[i];
        pausemenu::Step(s, in);
        downs[i] = pausemenu::EscapeDown(s);
    }
    const bool escDown = !downs[0] && !downs[1] && downs[2] && downs[3] && !downs[4];
    Report("p4", "Escape never left down: bf3 out of front lets it go at once; the let-go of everything lets it go and forgets the hold under way; EscapeDown "
                 "only while it's down",
           behindOk && offOk && forgot.events.empty() && escDown, "out of front %s; the let-go %s; a hold under the let-go %s; EscapeDown at 0, 1499, 1500, "
           "1599, 1600 ms: %d %d %d %d %d",
           Events(behind).c_str(), Events(off).c_str(), Events(forgot).c_str(), downs[0], downs[1], downs[2], downs[3], downs[4]);
}

bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}

// ---- p5 ----
void RowControllers() {
    const char* what = "B on every controller asked for: the Steam Frame's right B, the Quest's Touch right B, the Index's right B, the Touch layout's others; no "
                       "D-pad or View needed";
    const std::string input = ReadText("src\\input.cpp"), profiles = ReadText("src\\xrprofiles.h");
    if (input.empty() || profiles.empty()) {
        Skip("p5", what, "src\\input.cpp or src\\xrprofiles.h not here (run from the project's folder or a lane's)");
        return;
    }
    // Each profile's own list in SuggestBindings: the crouch action (B's mapping) on the right B.
    auto inList = [&](const char* start) {
        const size_t at = input.find(start);
        if (at == std::string::npos)
            return false;
        const size_t end = input.find("}}", at);
        return input.find("{g_crouch, \"/user/hand/right/input/b/click\"}", at) < end;
    };
    const bool index = inList("Suggest(\"/interaction_profiles/valve/index_controller\"");
    const bool touch = inList("Suggest(\"/interaction_profiles/oculus/touch_controller\"");
    const bool frame = inList("std::vector<std::pair<XrAction, const char*>> frame = {");
    const bool others = Has(profiles, "{kCrouch, \"/user/hand/right/input/b/click\"}");
    const bool mapped = Has(input, "case xrprofiles::kCrouch: return g_crouch;");
    Report("p5", what, index && touch && frame && others && mapped, "the Index %s, the Touch (Quest 3 and 2) %s, the Frame %s, the Touch layout's others %s, mapped %s",
           index ? "yes" : "NO", touch ? "yes" : "NO", frame ? "yes" : "NO", others ? "yes" : "NO", mapped ? "yes" : "NO");
}

// ---- p6 ----
void RowWiring() {
    const char* what = "the wiring: B read before any rule's use of it, the step after the mappings, Escape let go by ReleaseAll and sent as itself, the word";
    const std::string input = ReadText("src\\input.cpp"), skin = ReadText("src\\skin.cpp");
    if (input.empty() || skin.empty()) {
        Skip("p6", what, "src\\input.cpp or src\\skin.cpp not here (run from the project's folder or a lane's)");
        return;
    }
    if (!Has(input, "PauseStep(")) {
        Skip("p6", what, "these sources have no pause button (main before this lane's merge)");
        return;
    }
    // B as read: right after its state is read, before the seat's quiet rule (which makes it up) and the crouch's own rules.
    const size_t read = input.find("        if (m.action == &g_crouch)\n            bAsRead = down;");
    const size_t seat = input.find("if (seated && m.action != &g_fire && m.action != &g_use)");
    const size_t crouch = input.find("        if (m.action == &g_crouch) {\n            // (B itself, as read");
    const size_t loopEnd = input.find("    PauseStep(bAsRead);");
    const size_t select = input.find("    if (g_selectScan && GetTickCount64() >= g_selectUntil) {\n        SendKey(g_selectScan, false);\n        g_selectScan = 0;\n    }\n    PauseStep(bAsRead);");
    const bool order = read != std::string::npos && seat != std::string::npos && crouch != std::string::npos && read < seat && read < crouch &&
                       loopEnd != std::string::npos && loopEnd > crouch && select != std::string::npos;
    const size_t release = input.find("void ReleaseAll(");
    const bool letGo = release != std::string::npos && input.find("if (pausemenu::LetGo(g_pause)) {", release) < input.find("\n}\n", release);
    // Escape no action's key: BindingOf has no case for it (sent as itself), and the mod's own keys never include it.
    const bool itself = !Has(input, "case 0x01:") && Has(input, "SendKey(pausemenu::kScanEscape, true);") && Has(input, "SendKey(pausemenu::kScanEscape, false);");
    const bool word = Has(skin, "weaponwords::WordAt(line, \"pausebutton\")") && Has(skin, "if (!sawPauseButton)\n        input::SetPauseButton(true);");
    const bool state = Has(input, "in.quickTime = g_qteAnyLiveNow.load(std::memory_order_relaxed) || g_qteAwaitedNow || g_qteFightNow.load(") &&
                       Has(input, "in.prompt = (pickups::UseTarget(point) && point.entity && point.enabled && point.kind == 0 && (!point.maxUses || point.uses < "
                                  "point.maxUses)) ||\n                g_knife.live;") &&
                       Has(input, "in.scene = g_qteCutscene.load(") && Has(input, "in.front = GameHasFocus();");
    // Ctrl, Alt and the Windows keys: the mod's own by its record and Windows' state both, read while B is held; the head's crouch key held back while
    // Escape is down (its press after the step's in the button loop, the frames of the tap).
    const bool modifier = Has(input, "in.modifier = b && ModifierDown();") && Has(input, "        if (s.down && pausemenu::Modifier(s.as.dik))\n            return true;") &&
                          Has(input, "for (const int vk : {VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN})\n        if (GetAsyncKeyState(vk) & 0x8000)") &&
                          Has(input, "            if (down && !m.down && pausemenu::EscapeDown(g_pause) && pausemenu::Modifier(KeyNow(kScanCtrl).dik))\n"
                                     "                down = false;");
    Report("p6", what, order && letGo && itself && word && state && modifier,
           "order %s, ReleaseAll %s, Escape as itself %s, the word %s, the refusals' reads %s, Ctrl, Alt and Windows %s", order ? "as wanted" : "NOT as wanted",
           letGo ? "lets it go" : "DOESN'T", itself ? "yes" : "NO", word ? "read and on again" : "NOT as wanted", state ? "as wanted" : "NOT as wanted",
           modifier ? "read and the crouch held back" : "NOT as wanted");
}

}  // namespace

int main() {
    const auto start = std::chrono::steady_clock::now();
    RowHold();
    RowRefused();
    RowLetGo();
    RowControllers();
    RowWiring();
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    Report("p7", "the time", ms < 2000.0, "%.1f ms", ms);
    std::printf("%d checks, %d failed, %d skipped\n", g_counted, g_failed, g_skipped);
    return g_failed;
}
