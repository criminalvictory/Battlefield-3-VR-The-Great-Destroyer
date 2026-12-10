#pragma once

// A hand table fitted on the old left glove (its palm 1.15 across, its fingers slimmed to 0.88 of their width: tools/leftliketest.cpp's kWidenedToday
// and the tables fitted so since) fitted again for the new hand, the glove's own width with its fingers whole (every glove's since the owner's word of
// 2026-12-09: "Well this new hand has to be the default now"), by the fitter that made it and on what it holds as tools/wholefit.cpp measures it. Drawn
// whole (handpose::SkinTable: each finger back on its own knuckle with all of its width, every joint bent as it was) such a table's fingers lie up to
// 5 mm further into what they hold than as fitted: each finger an eighth thicker, the knuckles closer together across the narrower palm. So the table
// is drawn whole, then each finger that went further in is bent at its three joints and swung at its knuckle by the least that puts every part of it
// (its skin on the knuckle, its three parts) no deeper in than as fitted, each part that touched still touching (no further out than half a
// millimetre past where it was, or the surface): the grip's own look, its contacts where they were. A finger no deeper anywhere drawn whole stays as it
// is drawn whole; the hold (where the hand is on what it holds) and the palm are the whole hand's. Every bone of the result is rigid (a turn about a
// joint keeps it so), so SkinTable gives it back bit for bit and the glove draws it as fitted.
// The measure: the glove's vertices posed by the table (skinned, as the game draws them), put on what's held by place (the gloves' bind space into its
// space), each part's deepest by the fitter's own distance (metres, negative in; a hand drawn in either hand measures both: the nearer of the point
// and its mirror image). The palm without its cuff (bones 0, 4 and 5, which the forearm draws), each finger's vertices by the bone that moves each most.
// docs/research/left-hand-like-right.md section 13.

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#include "../src/handpose.h"
#include "meshdump.h"

namespace refit {

constexpr int kBones = handpose::kBones;
constexpr int8_t kDepth[kBones] = {0, 0, 3, 3, 0, 0, 0, 1, 0, 1, 3, 1, 0, 1, 0, 3, 2, 2, 1, 2, 2, 2, 3};  // (handpose.cpp's: each bone's joints from the palm)
const char* const kFinger[5] = {"thumb", "index", "middle", "ring", "little"};
constexpr float kSinkMost = 1.0f;  // mm: no part further in than this past where it was as fitted
constexpr float kNoise = 0.05f;    // mm: float error past a measure's step (its cells' middles 1 mm apart)
constexpr float kTouched = 0.5f;   // mm: a part this near or in as fitted touched it ...
constexpr float kStays = 0.5f;     // mm: ... and still does, no further out than this past where it was (or past the surface)
constexpr float kSoftCost = 25.0f; // degrees squared: a millimetre further in than the soft rule wants (Judge) as dear as a 5 degree bend
constexpr float kFar = 49.0f;      // mm: as far as a measure looks (a part off its grid)

// What's held: metres from a point in its space to its surface, negative in it.
using Distance = std::function<float(const float*)>;

// The glove's vertices as the measure takes them: the palm without its cuff, each finger's by the bone that moves each most (0 its skin over the
// knuckle on the palm's bones, 1-3 its parts from the palm out).
struct Sets {
    std::vector<int> palm, part[5][4];
};

inline Sets Split(const std::vector<meshdump::GloveVertex>& glove) {
    Sets s;
    for (size_t i = 0; i < glove.size(); ++i) {
        const meshdump::GloveVertex& v = glove[i];
        int best = 0;
        for (int k = 1; k < 4; ++k)
            if (v.weight[k] > v.weight[best])
                best = k;
        const int b = v.bone[best];
        if (b < 0 || b >= kBones || v.finger < -1)
            continue;
        if (v.finger == -1) {
            if (b != 0 && b != 4 && b != 5)
                s.palm.push_back(static_cast<int>(i));
            continue;
        }
        s.part[v.finger][kDepth[b]].push_back(static_cast<int>(i));
    }
    return s;
}

inline void Posed(const meshdump::GloveVertex& v, const float (*bones)[12], const float* place, float* out) {
    float sum[3] = {};
    for (int s = 0; s < 4; ++s) {
        if (v.weight[s] <= 0.0f || v.bone[s] < 0 || v.bone[s] >= kBones)
            continue;
        float p[3];
        meshdump::Apply(bones[v.bone[s]], v.pos, p);
        for (int k = 0; k < 3; ++k)
            sum[k] += v.weight[s] * p[k];
    }
    meshdump::Apply(place, sum, out);
}

// The deepest of a set of vertices, mm (negative in; kFar and more: none near).
inline float Deepest(const std::vector<meshdump::GloveVertex>& glove, const std::vector<int>& set, const float (*bones)[12], const float* place,
                     const Distance& distance) {
    float least = 0.05f;
    for (const int i : set) {
        float p[3];
        Posed(glove[static_cast<size_t>(i)], bones, place, p);
        least = std::min(least, distance(p));
    }
    return least * 1000.0f;
}

struct Finger {
    float made[4] = {}, before[4] = {}, after[4] = {};  // mm, its skin on the knuckle then its three parts: as fitted, drawn whole, fitted again
    float bend[3] = {}, swing = 0.0f;                    // degrees: its knuckle, middle and last joint (positive closes), its swing at the knuckle
    float missed = 0.0f;                                 // mm by which the hard rules are still broken (0: kept)
};

struct Fit {
    float bones[kBones][12] = {};
    float place[12] = {};  // the gloves' bind space into what's held's space: as given, or with the whole hand moved by move
    float move[3] = {};    // mm in the bind space: how far the whole hand moved on what it holds (0 0 0: not)
    float palm[3] = {};    // mm: as fitted, drawn whole, fitted again
    float palmMissed = 0.0f;
    Finger finger[5];
    float most = 0.0f;     // degrees: the largest change at any of the hand's joints
    int mostFinger = -1;
};

// The rules for one part (mm, negative in): made as fitted, now; give the fitter's own (how far into what it fits on it lets a part go); touch:
// whether its touching counts (the palm and the fingers' parts; not the skin over a knuckle, which no fit laid on anything).
//   hard  further in than 1 mm past where it was (the brief of 2026-12-09: no part more than 1 mm into what it holds), or a part that touched no
//         longer touching
//   soft  further in than where it was or the fitter's give, whichever is deeper: the least of it wanted (the grip as fitted)
inline void Judge(float made, float now, float give, bool touch, float& hard, float& soft) {
    if (made >= kFar && now >= kFar)
        return;
    const float inMade = std::max(0.0f, -made), inNow = std::max(0.0f, -now);
    hard += std::max(0.0f, inNow - inMade - kSinkMost - kNoise);
    soft += std::max(0.0f, inNow - std::max(inMade, give) - kNoise);
    if (touch && made <= kTouched)
        hard += std::max(0.0f, now - std::max(made, 0.0f) - kStays);
}

struct Try {
    float bend[3] = {}, swing = 0.0f;
};

inline void Bent(const float (*whole)[12], int finger, const Try& t, float (*out)[12]) {
    std::memcpy(out, whole, sizeof(float) * kBones * 12);
    if (t.swing != 0.0f)
        handpose::SwingFinger(out, finger, t.swing);
    if (t.bend[0] != 0.0f || t.bend[1] != 0.0f || t.bend[2] != 0.0f)
        handpose::BendFingerJoints(out, finger, t.bend);
}

// One finger fitted again: the least change (its joints' degrees squared, a swing twice as dear as a bend: the fingers' spread is the grip's look; a
// millimetre further in than the soft rule wants as dear as 5 degrees) that keeps the hard rules, on a grid of 2 degrees (each joint 16 either way,
// the swing 8), then finer about the best to a quarter of a degree; none keeps them: the one that breaks them least. One already within every rule
// drawn whole stays as it is.
inline void FitFinger(const std::vector<meshdump::GloveVertex>& glove, const Sets& sets, const float (*whole)[12], const float* place,
                      const Distance& distance, float give, int f, Finger& out) {
    float bones[kBones][12];
    auto measure = [&](const Try& t, float& hard, float& soft) {
        Bent(whole, f, t, bones);
        hard = soft = 0.0f;
        for (int s = 0; s < 4; ++s)
            if (!sets.part[f][s].empty())
                Judge(out.made[s], Deepest(glove, sets.part[f][s], bones, place, distance), give, s >= 1, hard, soft);
    };
    auto cost = [&](const Try& t, float hard, float soft) {
        return hard * 1000.0f + soft * kSoftCost + t.bend[0] * t.bend[0] + t.bend[1] * t.bend[1] + t.bend[2] * t.bend[2] + 2.0f * t.swing * t.swing;
    };
    Try best;
    float hard, soft;
    measure(best, hard, soft);
    float bestHard = hard, bestCost = cost(best, hard, soft);
    if (hard > 0.0f || soft > 0.0f) {
        for (int a = -8; a <= 8; ++a)
            for (int b = -8; b <= 8; ++b)
                for (int c = -8; c <= 8; ++c)
                    for (int w = -4; w <= 4; ++w) {
                        Try t;
                        t.bend[0] = 2.0f * a, t.bend[1] = 2.0f * b, t.bend[2] = 2.0f * c, t.swing = 2.0f * w;
                        if (cost(t, 0.0f, 0.0f) >= bestCost)
                            continue;
                        measure(t, hard, soft);
                        const float c2 = cost(t, hard, soft);
                        if (c2 < bestCost)
                            best = t, bestHard = hard, bestCost = c2;
                    }
        for (float step = 1.0f; step >= 0.25f; step /= 2.0f)
            for (bool moved = true; moved;) {
                moved = false;
                for (int k = 0; k < 4; ++k)
                    for (int sign = -1; sign <= 1; sign += 2) {
                        Try t = best;
                        (k < 3 ? t.bend[k] : t.swing) += sign * step;
                        if (cost(t, 0.0f, 0.0f) >= bestCost)
                            continue;
                        measure(t, hard, soft);
                        const float c2 = cost(t, hard, soft);
                        if (c2 < bestCost)
                            best = t, bestHard = hard, bestCost = c2, moved = true;
                    }
            }
    }
    std::memcpy(out.bend, best.bend, sizeof(out.bend));
    out.swing = best.swing;
    out.missed = bestHard;
}

// place with the whole hand moved by t (mm in the bind space).
inline void Moved(const float* place, const float* t, float* out) {
    std::memcpy(out, place, sizeof(float) * 12);
    for (int i = 0; i < 3; ++i)
        out[i * 4 + 3] += 0.001f * (place[i * 4] * t[0] + place[i * 4 + 1] * t[1] + place[i * 4 + 2] * t[2]);
}

// The whole hand moved on what it holds by the least (mm squared; a millimetre further in than the soft rule wants as dear as a millimetre's move)
// that keeps the palm's and the knuckles' hard rules, when drawn whole it breaks them: the narrower palm puts its edge or the skin over a knuckle
// where no bend of a finger moves it. On a grid of half a millimetre 6 mm each way, then finer to an eighth. Kept as it is otherwise.
inline void MoveHand(const std::vector<meshdump::GloveVertex>& glove, const Sets& sets, const float (*whole)[12], const float* place, const Distance& distance,
                     float give, Fit& fit) {
    std::memcpy(fit.place, place, sizeof(fit.place));
    auto measure = [&](const float* t, float& hard, float& soft) {
        float at[12];
        Moved(place, t, at);
        hard = soft = 0.0f;
        Judge(fit.palm[0], Deepest(glove, sets.palm, whole, at, distance), give, true, hard, soft);
        for (int f = 0; f < 5; ++f)
            if (!sets.part[f][0].empty())
                Judge(fit.finger[f].made[0], Deepest(glove, sets.part[f][0], whole, at, distance), give, false, hard, soft);
    };
    auto cost = [](const float* t, float hard, float soft) { return hard * 1000.0f + soft + t[0] * t[0] + t[1] * t[1] + t[2] * t[2]; };
    float best[3] = {}, hard, soft;
    measure(best, hard, soft);
    if (hard <= 0.0f)
        return;
    float bestCost = cost(best, hard, soft);
    for (int a = -12; a <= 12; ++a)
        for (int b = -12; b <= 12; ++b)
            for (int c = -12; c <= 12; ++c) {
                const float t[3] = {0.5f * a, 0.5f * b, 0.5f * c};
                if (cost(t, 0.0f, 0.0f) >= bestCost)
                    continue;
                measure(t, hard, soft);
                const float c2 = cost(t, hard, soft);
                if (c2 < bestCost)
                    std::memcpy(best, t, sizeof(best)), bestCost = c2;
            }
    for (float step = 0.25f; step >= 0.125f; step /= 2.0f)
        for (bool moved = true; moved;) {
            moved = false;
            for (int k = 0; k < 3; ++k)
                for (int sign = -1; sign <= 1; sign += 2) {
                    float t[3] = {best[0], best[1], best[2]};
                    t[k] += sign * step;
                    if (cost(t, 0.0f, 0.0f) >= bestCost)
                        continue;
                    measure(t, hard, soft);
                    const float c2 = cost(t, hard, soft);
                    if (c2 < bestCost)
                        std::memcpy(best, t, sizeof(best)), bestCost = c2, moved = true;
                }
        }
    std::memcpy(fit.move, best, sizeof(fit.move));
    Moved(place, best, fit.place);
}

// The table fitted again: old the table as fitted on the old glove, place the gloves' bind space into what's held's space (the hold's inverse), give
// the fitter's own (mm: how far into what it fits on it lets a part go).
inline Fit Refit(const float (*old)[12], const float* place, const Distance& distance, const std::vector<meshdump::GloveVertex>& glove, float give,
                 int threads = 2) {
    Fit fit;
    const Sets sets = Split(glove);
    float whole[kBones][12];
    handpose::SkinTable(old, whole);
    fit.palm[0] = Deepest(glove, sets.palm, old, place, distance);
    fit.palm[1] = Deepest(glove, sets.palm, whole, place, distance);
    for (int f = 0; f < 5; ++f)
        for (int s = 0; s < 4; ++s) {
            fit.finger[f].made[s] = sets.part[f][s].empty() ? 50.0f : Deepest(glove, sets.part[f][s], old, place, distance);
            fit.finger[f].before[s] = sets.part[f][s].empty() ? 50.0f : Deepest(glove, sets.part[f][s], whole, place, distance);
        }
    MoveHand(glove, sets, whole, place, distance, give, fit);
    // (The fingers apart: one's bends move no other's vertices.)
    std::vector<std::thread> pool;
    std::atomic<int> next{0};
    auto work = [&]() {
        for (int f = next++; f < 5; f = next++)
            FitFinger(glove, sets, whole, fit.place, distance, give, f, fit.finger[f]);
    };
    for (int t = 0; t < std::clamp(threads, 1, 5); ++t)
        pool.emplace_back(work);
    for (std::thread& t : pool)
        t.join();
    std::memcpy(fit.bones, whole, sizeof(whole));
    for (int f = 0; f < 5; ++f) {
        Try t;
        std::memcpy(t.bend, fit.finger[f].bend, sizeof(t.bend));
        t.swing = fit.finger[f].swing;
        float bent[kBones][12];
        Bent(fit.bones, f, t, bent);
        std::memcpy(fit.bones, bent, sizeof(bent));
        for (int k = 0; k < 4; ++k) {
            const float change = std::fabs(k < 3 ? t.bend[k] : t.swing);
            if (change > fit.most)
                fit.most = change, fit.mostFinger = f;
        }
    }
    fit.palm[2] = Deepest(glove, sets.palm, fit.bones, fit.place, distance);
    float soft = 0.0f;
    Judge(fit.palm[0], fit.palm[2], give, true, fit.palmMissed, soft);
    for (int f = 0; f < 5; ++f)
        for (int s = 0; s < 4; ++s)
            fit.finger[f].after[s] = sets.part[f][s].empty() ? 50.0f : Deepest(glove, sets.part[f][s], fit.bones, fit.place, distance);
    return fit;
}

// Each finger's deepest (its four sets' least) as fitted, drawn whole and fitted again, and its change: for the fitters' print and their headers.
inline float Least(const float v[4]) {
    return std::min(std::min(v[0], v[1]), std::min(v[2], v[3]));
}

inline void Print(const Fit& fit) {
    std::printf("fitted again for the new hand (deepest, mm, - in: as fitted on the old glove / drawn whole / now; the change, degrees):\n");
    std::printf("  palm   %6.1f / %6.1f / %6.1f%s\n", fit.palm[0], fit.palm[1], fit.palm[2], fit.palmMissed > 0.0f ? "   RULES BROKEN" : "");
    if (fit.move[0] != 0.0f || fit.move[1] != 0.0f || fit.move[2] != 0.0f)
        std::printf("  the whole hand moved %.2f mm on what it holds (%.2f %.2f %.2f in the bind space)\n", std::hypot(fit.move[0], fit.move[1], fit.move[2]),
                    fit.move[0], fit.move[1], fit.move[2]);
    for (int f = 0; f < 5; ++f) {
        const Finger& g = fit.finger[f];
        std::printf("  %-6s %6.1f / %6.1f / %6.1f   bends %5.2f %5.2f %5.2f, swing %5.2f%s\n", kFinger[f], Least(g.made), Least(g.before), Least(g.after),
                    g.bend[0], g.bend[1], g.bend[2], g.swing, g.missed > 0.0f ? "   RULES BROKEN" : "");
        std::printf("         knuckle %.1f/%.1f/%.1f  1st %.1f/%.1f/%.1f  2nd %.1f/%.1f/%.1f  3rd %.1f/%.1f/%.1f\n", g.made[0], g.before[0], g.after[0], g.made[1],
                    g.before[1], g.after[1], g.made[2], g.before[2], g.after[2], g.made[3], g.before[3], g.after[3]);
        if (g.missed > 0.0f)
            std::printf("         %.2f mm past the hard rules (summed over its parts)\n", g.missed);
    }
    std::printf("  the most any joint changed: %.2f degrees%s%s\n", fit.most, fit.mostFinger >= 0 ? ", the " : "", fit.mostFinger >= 0 ? kFinger[fit.mostFinger] : "");
}

// The line a fitter writes into the table's header under its own: what was done and the numbers.
inline std::string Note(const Fit& fit, const char* fitter, const char* how) {
    char line[3072];
    int n = std::snprintf(line, sizeof(line),
                          "Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by %s %s, from this table as fitted on the old "
                          "glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or off what it touched bent "
                          "at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in), each "
                          "that touched touching",
                          fitter, how);
    const bool moved = fit.move[0] != 0.0f || fit.move[1] != 0.0f || fit.move[2] != 0.0f;
    if (moved && n > 0 && n < static_cast<int>(sizeof(line)))
        n += std::snprintf(line + n, sizeof(line) - n, "; the whole hand moved %.1f mm on it first (the narrower palm's edge or a knuckle's skin, which no bend moves)",
                           std::hypot(fit.move[0], fit.move[1], fit.move[2]));
    if (n > 0 && n < static_cast<int>(sizeof(line)))
        n += std::snprintf(line + n, sizeof(line) - n, ". Deepest (mm, - in) as fitted / drawn whole before / now: palm %.1f/%.1f/%.1f", fit.palm[0], fit.palm[1],
                           fit.palm[2]);
    for (int f = 0; f < 5 && n > 0 && n < static_cast<int>(sizeof(line)); ++f) {
        const Finger& g = fit.finger[f];
        n += std::snprintf(line + n, sizeof(line) - n, "; %s %.1f/%.1f/%.1f", kFinger[f], Least(g.made), Least(g.before), Least(g.after));
    }
    if (n > 0 && n < static_cast<int>(sizeof(line)))
        n += std::snprintf(line + n, sizeof(line) - n, ". The most any joint changed: %.2f degrees%s%s.", fit.most, fit.mostFinger >= 0 ? " (the " : "",
                           fit.mostFinger >= 0 ? (std::string(kFinger[fit.mostFinger]) + ")").c_str() : "");
    return line;
}

// A line of text as comment lines of at most width characters ("// " and the words), each ended with a newline.
inline std::string Comment(const std::string& text, size_t width = 150) {
    std::string out, line;
    size_t at = 0;
    while (at < text.size()) {
        size_t end = text.find(' ', at);
        if (end == std::string::npos)
            end = text.size();
        const std::string word = text.substr(at, end - at);
        if (!line.empty() && 3 + line.size() + 1 + word.size() > width) {
            out += "// " + line + "\n";
            line.clear();
        }
        line += (line.empty() ? "" : " ") + word;
        at = end + 1;
    }
    if (!line.empty())
        out += "// " + line + "\n";
    return out;
}

// The numbers of k<name>[...] = {...} in a header (a table's text as written: rows of floats with an f), count of them; false: not all there.
inline bool ReadNumbers(const std::string& text, const std::string& name, float* out, int count) {
    size_t at = text.find(name + "[");
    if (at == std::string::npos)
        return false;
    at = text.find('{', at);
    if (at == std::string::npos)
        return false;
    int got = 0;
    const char* p = text.c_str() + at;
    while (*p && got < count) {
        if ((*p >= '0' && *p <= '9') || *p == '-' || *p == '.') {
            char* end = nullptr;
            out[got++] = std::strtof(p, &end);
            p = end;
            while (*p == 'f')
                ++p;
        } else {
            ++p;
        }
    }
    return got == count;
}

// s with each "\n" made "\r\n" when like has its lines so ended (the headers as checked out on Windows), else as it is.
inline std::string LinesLike(std::string s, const std::string& like) {
    if (like.find("\r\n") == std::string::npos)
        return s;
    for (size_t n = s.find('\n'); n != std::string::npos; n = s.find('\n', n + 2))
        if (n == 0 || s[n - 1] != '\r')
            s.insert(n, "\r");
    return s;
}

// The header's text with the numbers of k<name>[...] = {...} (one row, a hold's) written again (places: 5 as magfit writes them, 6 as basegrip).
inline bool ReplaceNumbers(std::string& text, const std::string& name, const float* values, int count, int places = 5) {
    const size_t at = text.find(name + "[");
    if (at == std::string::npos)
        return false;
    const size_t open = text.find('{', at), close = text.find("};", at);
    if (open == std::string::npos || close == std::string::npos)
        return false;
    std::string row = "{";
    char cell[32];
    for (int k = 0; k < count; ++k) {
        std::snprintf(cell, sizeof(cell), "%.*ff%s", places, values[k], k + 1 == count ? "" : ", ");
        row += cell;
    }
    text.replace(open, close - open, row);
    return true;
}

// The header's text with the table k<name>[...] = {...}; written again from bones (places as ReplaceNumbers), the rest as it was.
inline bool ReplaceTable(std::string& text, const std::string& name, const float (*bones)[12], int places = 5) {
    const size_t at = text.find(name + "[");
    if (at == std::string::npos)
        return false;
    const size_t open = text.find('{', at), close = text.find("};", at);
    if (open == std::string::npos || close == std::string::npos)
        return false;
    std::string rows = "{\n";
    char cell[32];
    for (int b = 0; b < kBones; ++b) {
        rows += "    {";
        for (int k = 0; k < 12; ++k) {
            std::snprintf(cell, sizeof(cell), "%.*ff%s", places, bones[b][k], k == 11 ? "},\n" : ", ");
            rows += cell;
        }
    }
    text.replace(open, close - open, LinesLike(rows, text));
    return true;
}

}  // namespace refit
