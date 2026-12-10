#pragma once
// The Comrades street guns' offline tests' shared parts (lane-streetguns-1209: tools/f2000test.cpp first, then the G36C's, the SG 553's, the MP7's and
// the P90's; docs/research/street-guns.md), header only, so each test is its gun's GunSpec and the calls. Reads only.
//   - the checks' lines (PASS, FAIL, SKIP with the command that makes what's missing, UNPROVEN for what only the game can prove) and the totals;
//   - files as bytes and as text (a source's CRs taken out), 3x4s (rows: turn | place);
//   - the recordings (tools/allrec.ps1's records, tools/dimagloves.h's reader): read whole, a frame (its records in a row with one frame number) at a
//     time; a draw's record in a frame;
//   - the game's palms on a bone of the gun from Dima's gloves (9684/6759) and from the Marines' (13755/15051): the same two skeleton bones in both
//     (the left palm and the right hand's root), with skin.cpp's palm points, so one set of palms serves both arms;
//   - the rest before the first shot (the medians of the still frames), a bone's travel windows on the frame against that rest, the first round's kick
//     (back along the frame's -z, up about its x, cut at the second round's count) and held fire's push back, the count's rises;
//   - the mesh dumps (tools/gamesounds --mesh: <stem>ib.bin, vb0.bin, dump.txt and its "skeleton" line), posed by the bones' rests.
// The counts and the bones in a record are the recorder's: the draw's index count, the frame's serial, the eye, its start, the rounds the mod's tracker
// reads (the game's count for the gun in the AS Val's slot), the spare, the ms, the palette's entries (past a draw's own entries, stale: never read).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

#include "dimagloves.h"

namespace streetrec {

// ---------------------------------------------------------------- the checks

inline int g_failed = 0, g_counted = 0, g_skipped = 0, g_unproven = 0;

inline void Check(bool ok, const char* row, const char* what) {
    ++g_counted;
    if (!ok)
        ++g_failed;
    std::printf("%s %s %s\n", ok ? "PASS" : "FAIL", row, what);
}
inline void Skip(const char* row, const std::string& why) {
    ++g_skipped;
    std::printf("SKIP %s %s\n", row, why.c_str());
}
// What only the game in play proves (a zoomed eye on the line its mesh gives): said, never a failure.
inline void Unproven(const char* row, const char* what) {
    ++g_unproven;
    std::printf("UNPROVEN %s %s\n", row, what);
}
inline int Totals(const char* test) {
    std::printf("%s: %d checks, %d failed, %d skipped, %d unproven\n", test, g_counted, g_failed, g_skipped, g_unproven);
    return g_failed;
}
inline bool Near(float a, float b, float tol) {
    return std::fabs(a - b) <= tol;
}
inline constexpr float kPi = 3.14159265f;
inline constexpr float kDegree = kPi / 180.0f;

// ---------------------------------------------------------------- files

inline std::string ReadFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
}
// A source as text, its CRs taken out (the checkouts' CRLF), so a pattern over two lines reads as the file does.
inline std::string ReadText(const std::string& path) {
    std::string out;
    for (char c : ReadFile(path))
        if (c != '\r')
            out += c;
    return out;
}
inline bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}
inline bool Exists(const std::string& path) {
    return static_cast<bool>(std::ifstream(path, std::ios::binary));
}

// ---------------------------------------------------------------- 3x4s

inline void Apply(const float* m, const float* p, float* out) {
    for (int i = 0; i < 3; ++i)
        out[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
}
// a after b: out(p) = a(b(p)).
inline void Compose(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        out[i * 4 + 3] += a[i * 4 + 3];
    }
}
// A rigid 3x4's inverse (its turn's transpose).
inline void Invert(const float* m, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        out[i * 4 + 3] = -(out[i * 4] * m[3] + out[i * 4 + 1] * m[7] + out[i * 4 + 2] * m[11]);
}
// b in a's space (both rigid).
inline void Relative(const float* a, const float* b, float* out) {
    float inverse[12];
    Invert(a, inverse);
    Compose(inverse, b, out);
}
inline float Distance(const float* a, const float* b) {
    return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}
// How far a 3x4's place is from another's.
inline float PlaceApart(const float* a, const float* b) {
    const float p[3] = {a[3], a[7], a[11]}, q[3] = {b[3], b[7], b[11]};
    return Distance(p, q);
}
// How far two 3x4s' turns are apart (radians): the turn from a to b (a's transpose times b), its sine from its skew part and its cosine from its trace,
// in doubles (an arc cosine of the trace alone reads float noise near 1 as up to 0.06 degrees: too coarse for a rest held to 0.01).
inline float TurnBetween(const float* a, const float* b) {
    double r[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            r[i][j] = static_cast<double>(a[i]) * b[j] + static_cast<double>(a[4 + i]) * b[4 + j] + static_cast<double>(a[8 + i]) * b[8 + j];
    const double x = r[2][1] - r[1][2], y = r[0][2] - r[2][0], z = r[1][0] - r[0][1];
    return static_cast<float>(std::atan2(0.5 * std::sqrt(x * x + y * y + z * z), 0.5 * (r[0][0] + r[1][1] + r[2][2] - 1.0)));
}
inline float Determinant(const float* m) {
    return m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
}
// How far a 3x4's turn is from a turn: its rows' lengths from 1 and their dot products from 0, the most of them.
inline float OffTurn(const float* m) {
    float most = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = i; j < 3; ++j) {
            const float d = m[i * 4] * m[j * 4] + m[i * 4 + 1] * m[j * 4 + 1] + m[i * 4 + 2] * m[j * 4 + 2];
            most = std::max(most, std::fabs(d - (i == j ? 1.0f : 0.0f)));
        }
    return most;
}

// ---------------------------------------------------------------- recordings

using Record = dimagloves::Record;
struct Frame {
    int32_t serial = 0;
    int ms = 0;
    std::vector<Record> records;
};
// A whole recording, a frame at a time. False: not there, or cut short (none of it then).
inline bool Load(const std::string& path, std::vector<Frame>& frames) {
    frames.clear();
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    Record r;
    while (dimagloves::Read(f, r)) {
        if (frames.empty() || frames.back().serial != r.head[1]) {
            frames.emplace_back();
            frames.back().serial = r.head[1];
            frames.back().ms = r.head[6];
        }
        frames.back().records.push_back(r);
    }
    const long at = std::ftell(f);
    std::fseek(f, 0, SEEK_END);
    const bool whole = std::ftell(f) == at;
    std::fclose(f);
    if (!whole)
        frames.clear();
    return whole && !frames.empty();
}
// A draw's first record in a frame with at least this many entries; null: not drawn.
inline const Record* Find(const Frame& f, unsigned count, unsigned start, int entries) {
    for (const Record& r : f.records)
        if (r.head[0] == static_cast<int32_t>(count) && r.head[3] == static_cast<int32_t>(start) && r.head[7] >= entries)
            return &r;
    return nullptr;
}
inline const float* Entry(const Record& r, int entry) {
    return r.bones.data() + static_cast<size_t>(entry) * 12;
}

// The gloves' draws and their palms' entries: Dima's (Comrades: his left palm, skeleton bone 50, entry 4; his right hand's root, 122, entry 7) and the
// Marines' (the same two bones, entries 1 and 37: dimaarms.h), and the points skin.cpp puts on them (its kLeftPalm and kRightPalm).
struct Gloves {
    unsigned count, start;
    int left, right;
    const char* name;
};
inline constexpr Gloves kDima{9684, 6759, 4, 7, "Dima's gloves"}, kMarines{13755, 15051, 1, 37, "the Marines' gloves"};
inline constexpr float kLeftPoint[3] = {0.537f, 1.098f, 0.207f}, kRightPoint[3] = {-0.505f, 1.129f, 0.150f};

// ---------------------------------------------------------------- the gun

// A part's travel the gun's own reload gives it: in a recording (0 the part-used reload's, 1 the empty one's), between these ms, its furthest from its
// rest this far (m).
struct Window {
    int recording;
    int entry;
    int fromMs, toMs;
    float travel;
};
// The count rising in a recording to this at this ms (the game's own reload's end, as the mod's tracker reads it).
struct Rise {
    int recording;
    int to;
    int atMs;
};
struct GunSpec {
    const char* name;           // "F2000"
    const char* recordings[2];  // build\survey\<this>.bin: the part-used reload's, the empty one's
    unsigned body, bodyStart;   // its colour draw
    int bodyEntries, frame;     // its palette's entries the draw uses, the frame's
    unsigned depth;             // its depth pass, as many in as it has (start = count)
    int depthEntries;           // its entries: the body's, in its order, then its rounds' (depthRounds)
    unsigned rounds, roundsStart;
    int depthRounds;
    const char* const* entryNames;
    std::vector<int> physics;   // entries the game moves as it likes (by physics): never held to their rest
    int trigger;                // the trigger's: free while firing
    std::vector<Window> windows;
    std::vector<Rise> rises;
};

// The frames of a recording that have the body: their indices.
inline std::vector<size_t> WithBody(const std::vector<Frame>& frames, const GunSpec& g) {
    std::vector<size_t> out;
    for (size_t i = 0; i < frames.size(); ++i)
        if (Find(frames[i], g.body, g.bodyStart, g.bodyEntries))
            out.push_back(i);
    return out;
}
inline int Count(const Frame& f, const GunSpec& g) {
    const Record* b = Find(f, g.body, g.bodyStart, g.bodyEntries);
    return b ? b->head[4] : -1;
}
// The shots: the frames (indices into body) at which the count drops from the frame before.
inline std::vector<size_t> Shots(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g) {
    std::vector<size_t> out;
    for (size_t k = 1; k < body.size(); ++k) {
        const int before = Count(frames[body[k - 1]], g), now = Count(frames[body[k]], g);
        if (before >= 0 && now >= 0 && now < before)
            out.push_back(k);
    }
    return out;
}
// The still frames before the first shot (indices into body): from 0.1 s (the recorder's first frames left out) to the frame before it.
inline std::vector<size_t> Still(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& shots) {
    std::vector<size_t> out;
    const size_t end = shots.empty() ? body.size() : shots[0];
    for (size_t k = 0; k < end; ++k)
        if (frames[body[k]].ms >= 100)
            out.push_back(k);
    return out;
}

// The game's palms on the gun's entry this frame (that gloves' draw's palm entries with the palm points, in the entry's space). False: a draw missing.
inline bool PalmsOn(const Frame& f, const GunSpec& g, const Gloves& gl, int entry, float* right, float* left) {
    const Record* b = Find(f, g.body, g.bodyStart, g.bodyEntries);
    const Record* h = Find(f, gl.count, gl.start, std::max(gl.left, gl.right) + 1);
    if (!b || !h)
        return false;
    float inverse[12], r[3], l[3];
    Invert(Entry(*b, entry), inverse);
    Apply(Entry(*h, gl.right), kRightPoint, r);
    Apply(Entry(*h, gl.left), kLeftPoint, l);
    Apply(inverse, r, right);
    Apply(inverse, l, left);
    return true;
}
inline float Median(std::vector<float> v) {
    if (v.empty())
        return 0.0f;
    std::sort(v.begin(), v.end());
    const size_t n = v.size();
    return n % 2 ? v[n / 2] : 0.5f * (v[n / 2 - 1] + v[n / 2]);
}
// The medians of points, each of its three, and the most a point is from them.
inline void MedianOf(const std::vector<std::vector<float>>& points, float* median, float& spread) {
    for (int i = 0; i < 3; ++i) {
        std::vector<float> v;
        for (const auto& p : points)
            v.push_back(p[i]);
        median[i] = Median(v);
    }
    spread = 0.0f;
    for (const auto& p : points)
        spread = std::max(spread, Distance(p.data(), median));
}
// The palms at rest before the first shot: their medians on the entry, the most a still frame's is off them. False: no still frame with both draws.
struct Palms {
    float right[3] = {}, left[3] = {};
    float spread = 0.0f;
    int frames = 0;
};
inline bool RestPalms(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& still, const GunSpec& g,
                      const Gloves& gl, int entry, Palms& out) {
    std::vector<std::vector<float>> rights, lefts;
    for (size_t k : still) {
        float r[3], l[3];
        if (PalmsOn(frames[body[k]], g, gl, entry, r, l))
            rights.push_back({r[0], r[1], r[2]}), lefts.push_back({l[0], l[1], l[2]});
    }
    if (rights.empty())
        return false;
    float sr = 0.0f, sl = 0.0f;
    MedianOf(rights, out.right, sr);
    MedianOf(lefts, out.left, sl);
    out.spread = std::max(sr, sl);
    out.frames = static_cast<int>(rights.size());
    return true;
}

// An entry on the frame entry this frame.
inline bool OnFrame(const Record& b, int frameEntry, int entry, float* out) {
    Relative(Entry(b, frameEntry), Entry(b, entry), out);
    return true;
}
// An entry's rest on the frame: the medians of its still frames, each of the twelve.
inline void RestOn(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& still, const GunSpec& g, int entry,
                   float* rest) {
    std::vector<float> v[12];
    for (size_t k : still) {
        float on[12];
        OnFrame(*Find(frames[body[k]], g.body, g.bodyStart, g.bodyEntries), g.frame, entry, on);
        for (int i = 0; i < 12; ++i)
            v[i].push_back(on[i]);
    }
    for (int i = 0; i < 12; ++i)
        rest[i] = Median(v[i]);
}
// Where an entry moves off its rest on the frame (over 1 mm or 0.2 degrees): its stretches (gaps under 120 ms joined), each with its furthest.
struct Stretch {
    int fromMs = 0, toMs = 0, furthestMs = 0;
    float furthest = 0.0f, turned = 0.0f;
};
inline std::vector<Stretch> Moves(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g, int entry, const float* rest,
                                  const std::function<bool(int ms)>& exempt = nullptr) {
    std::vector<Stretch> out;
    bool open = false;
    for (size_t k = 0; k < body.size(); ++k) {
        const Frame& f = frames[body[k]];
        float on[12];
        OnFrame(*Find(f, g.body, g.bodyStart, g.bodyEntries), g.frame, entry, on);
        const float apart = PlaceApart(on, rest), turn = TurnBetween(on, rest);
        const bool moving = (apart > 0.001f || turn > 0.2f * kDegree) && !(exempt && exempt(f.ms));
        if (moving) {
            if (!open && !out.empty() && f.ms - out.back().toMs < 120)
                open = true;  // (a gap under 120 ms: the same stretch)
            if (!open) {
                out.emplace_back();
                out.back().fromMs = f.ms;
                open = true;
            }
            Stretch& s = out.back();
            s.toMs = f.ms;
            if (apart > s.furthest)
                s.furthest = apart, s.furthestMs = f.ms;
            s.turned = std::max(s.turned, turn);
        } else {
            open = false;
        }
    }
    return out;
}

// The first round's kick on the frame entry, against the frame before the count first drops: back along that frame's -z, up about its x, the most of
// each up to the second round's count (its ms from the first's); held fire's push back: the mean of the back from 150 ms after the first round to the
// last.
struct Kick {
    bool ok = false;
    int firstMs = 0, secondMs = 0, lastMs = 0, rounds = 0;
    float back = 0.0f, rise = 0.0f;  // m, radians
    int backMs = 0, riseMs = 0;      // from the first round's frame
    float held = 0.0f;               // m
    int heldFrames = 0;
};
inline Kick KickOf(const std::vector<Frame>& frames, const std::vector<size_t>& body, const std::vector<size_t>& shots, const GunSpec& g) {
    Kick k;
    if (shots.size() < 2 || shots[0] == 0)
        return k;
    const size_t first = shots[0], second = shots[1], last = shots.back();
    k.firstMs = frames[body[first]].ms, k.secondMs = frames[body[second]].ms, k.lastMs = frames[body[last]].ms;
    for (size_t s : shots)
        k.rounds += Count(frames[body[s - 1]], g) - Count(frames[body[s]], g);
    float restInverse[12];
    Invert(Entry(*Find(frames[body[first - 1]], g.body, g.bodyStart, g.bodyEntries), g.frame), restInverse);
    k.back = -1.0f, k.rise = -1.0f;
    double heldSum = 0.0;
    for (size_t i = first - 1; i <= last; ++i) {
        const Frame& f = frames[body[i]];
        float m[12];
        Compose(restInverse, Entry(*Find(f, g.body, g.bodyStart, g.bodyEntries), g.frame), m);
        const float back = -m[11], rise = std::atan2(m[6], m[10]);
        const int at = f.ms - k.firstMs;
        if (f.ms < k.secondMs) {
            if (back > k.back)
                k.back = back, k.backMs = at;
            if (rise > k.rise)
                k.rise = rise, k.riseMs = at;
        }
        if (at >= 150 && f.ms <= k.lastMs)
            heldSum += back, ++k.heldFrames;
    }
    k.held = k.heldFrames ? static_cast<float>(heldSum / k.heldFrames) : 0.0f;
    k.ok = true;
    return k;
}
// The count's rises: from, to, at ms.
struct CountRise {
    int from, to, ms;
};
inline std::vector<CountRise> Rises(const std::vector<Frame>& frames, const std::vector<size_t>& body, const GunSpec& g) {
    std::vector<CountRise> out;
    for (size_t k = 1; k < body.size(); ++k) {
        const int before = Count(frames[body[k - 1]], g), now = Count(frames[body[k]], g);
        if (before >= 0 && now > before)
            out.push_back({before, now, frames[body[k]].ms});
    }
    return out;
}

// ---------------------------------------------------------------- the mesh

// A dump's draw (<stem>ib.bin, vb0.bin, dump.txt): its vertices (by their heaviest bone of the draw's palette; a rigid draw's all 0), each posed by its
// bone's rest (a 3x4 each; null: as the buffer has it), and its triangles.
struct Mesh {
    std::vector<float> p;       // 3 a vertex
    std::vector<int> bone;
    std::vector<uint32_t> tri;  // the vertices' numbers here, 3 a triangle
    bool ok = false;
    const float* At(size_t v) const { return p.data() + v * 3; }
};
inline float Half(uint16_t h) {
    const uint32_t s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF;
    float v;
    if (e == 0)
        v = std::ldexp(static_cast<float>(m), -24);
    else if (e == 31)
        v = INFINITY;
    else
        v = std::ldexp(static_cast<float>(m | 0x400), static_cast<int>(e) - 25);
    return s ? -v : v;
}
inline Mesh LoadMesh(const std::string& stem, unsigned count, unsigned start, const float* const* rests = nullptr, int restCount = 0) {
    Mesh m;
    const std::string vb = ReadFile(stem + "vb0.bin"), ib = ReadFile(stem + "ib.bin"), dump = ReadFile(stem + "dump.txt");
    if (vb.empty() || ib.empty() || dump.empty())
        return m;
    std::istringstream words(dump);
    std::string w;
    unsigned stride = 0, offset = 0;
    while (words >> w)
        if (w == "stride") {
            words >> stride >> w >> offset;
            break;
        }
    if (!stride || (static_cast<size_t>(start) + count) * 2 > ib.size())
        return m;
    std::vector<int> index(65536, -1);
    for (unsigned k = 0; k < count; ++k) {
        uint16_t v;
        std::memcpy(&v, ib.data() + (static_cast<size_t>(start) + k) * 2, 2);
        if (index[v] < 0) {
            const size_t at = offset + static_cast<size_t>(v) * stride;
            if (at + std::min<size_t>(stride, 16) > vb.size())
                return Mesh{};
            uint16_t h[3];
            std::memcpy(h, vb.data() + at, 6);
            float q[3] = {Half(h[0]), Half(h[1]), Half(h[2])};
            int bone = 0;
            if (stride == 48 || stride == 16) {  // (four bone bytes at 8, their weights at 12)
                const uint8_t* bi = reinterpret_cast<const uint8_t*>(vb.data() + at + 8);
                const uint8_t* bw = reinterpret_cast<const uint8_t*>(vb.data() + at + 12);
                int best = 0;
                for (int j = 1; j < 4; ++j)
                    if (bw[j] > bw[best])
                        best = j;
                bone = bi[best];
            }
            if (rests && bone < restCount && rests[bone]) {
                float posed[3];
                Apply(rests[bone], q, posed);
                std::memcpy(q, posed, sizeof(q));
            }
            index[v] = static_cast<int>(m.bone.size());
            m.p.insert(m.p.end(), q, q + 3);
            m.bone.push_back(bone);
        }
        m.tri.push_back(static_cast<uint32_t>(index[v]));
    }
    m.ok = !m.tri.empty();
    return m;
}
// A dump's "skeleton" line: each palette entry's bone of the gun's skeleton, in order (gamesounds --mesh writes it from the game's files).
inline std::vector<int> Skeleton(const std::string& dumpText) {
    std::vector<int> out;
    std::istringstream words(dumpText);
    std::string w;
    while (words >> w)
        if (w == "skeleton") {
            int n = 0, b = 0;
            words >> n;
            for (int i = 0; i < n && words >> b; ++i)
                out.push_back(b);
        }
    return out;
}
// The size a dump says its buffer is ("<ib|vb 0> ... size N").
inline long SizeOf(const std::string& dumpText, const char* what) {
    std::istringstream lines(dumpText);
    std::string line;
    while (std::getline(lines, line))
        if (line.rfind(what, 0) == 0) {
            const size_t at = line.find(" size ");
            if (at != std::string::npos)
                return std::atol(line.c_str() + at + 6);
        }
    return -1;
}
struct Box {
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    int n = 0;
    void Add(const float* q) {
        for (int i = 0; i < 3; ++i)
            lo[i] = std::min(lo[i], q[i]), hi[i] = std::max(hi[i], q[i]);
        ++n;
    }
    bool Holds(const float* q, float margin = 0.0f) const {
        for (int i = 0; i < 3; ++i)
            if (q[i] < lo[i] - margin || q[i] > hi[i] + margin)
                return false;
        return n > 0;
    }
};
inline Box BoxOf(const Mesh& m, const std::function<bool(const float*, int)>& keep) {
    Box b;
    for (size_t v = 0; v < m.bone.size(); ++v)
        if (keep(m.At(v), m.bone[v]))
            b.Add(m.At(v));
    return b;
}
// Where the triangles cross the plane where axis is at (those whose vertices all keep): the points.
inline std::vector<std::vector<float>> Slice(const Mesh& m, int axis, float at, const std::function<bool(int)>& keepBone) {
    std::vector<std::vector<float>> out;
    for (size_t t = 0; t + 2 < m.tri.size(); t += 3) {
        const uint32_t v[3] = {m.tri[t], m.tri[t + 1], m.tri[t + 2]};
        if (!keepBone(m.bone[v[0]]) || !keepBone(m.bone[v[1]]) || !keepBone(m.bone[v[2]]))
            continue;
        for (int e = 0; e < 3; ++e) {
            const float* a = m.At(v[e]);
            const float* b = m.At(v[(e + 1) % 3]);
            if ((a[axis] - at) * (b[axis] - at) > 0.0f || a[axis] == b[axis])
                continue;
            const float s = (at - a[axis]) / (b[axis] - a[axis]);
            out.push_back({a[0] + s * (b[0] - a[0]), a[1] + s * (b[1] - a[1]), a[2] + s * (b[2] - a[2])});
        }
    }
    return out;
}

}  // namespace streetrec
