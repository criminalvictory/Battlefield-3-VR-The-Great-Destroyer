#pragma once
// A recording of Dima's arms (Comrades: weapon.txt "allrec" over the AS Val's reloads, 2026-12-09) given the Marines' gloves' records, so the tools
// that read the game's own hands from a recording (tools\magfit.cpp's grip and vanilla, tools\holdpic.cpp) read his too, as tools\baregloves.ps1 does
// for the bare-armed levels. Pure, header only: tools\dimagloves.cpp runs it on a file, tools\asvaltest.cpp (A9) holds it to the recordings.
//   After each record of Dima's gloves (9684/6759) comes a gloves' record (13755/15051, its 45 bones the Marines' gloves' list, dimaarms::kMarineGloves)
//   of the same frame, eye and time. Each of its bones is Dima's own matrix of that frame, made as skin.cpp draws his gloves by the Marines' rows
//   (dimaarms::RowPalette, kGlovesRow): the gloves' draw's own entries (his right hand's root 122 its entry 7, the left palm 50 its entry 4: the
//   Marines' entries 37 and 1), and the five bones it has no vertex of (55, 60, 128, 133, 143) from the same frame's bare fingers (4890/16443).
//   One cache for the whole file, as skin.cpp's (dimaarms::Cache): the two records of each frame are the same in every entry a vertex uses (all three
//   AS Val recordings: the gloves' entries 0-41 less 21, the fingers' 0-28; only the stale entries past them differ) and the recorder's eye field is -1
//   in each, so the n-th gloves' record of a frame is paired with the n-th fingers' record of it. A frame without its fingers' record gets no gloves'
//   record (RowPalette's fresh: never a bone of another frame). Every record read is kept as it is.

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>

#include "../src/dimaarms.h"

namespace dimagloves {

constexpr int32_t kMarineCount = 13755, kMarineStart = 15051;  // the Marines' gloves' draw (skin.cpp's kArmDraws, dimaarms::kMarineRows[0])
constexpr int kMarineBones = 45;
constexpr int kDimaGloves = 1, kDimaFingers = 2;  // their rows in dimaarms::kDraws
static_assert(dimaarms::kDraws[kDimaGloves].count == 9684 && dimaarms::kDraws[kDimaGloves].start == 6759 &&
                  dimaarms::kDraws[kDimaFingers].count == 4890 && dimaarms::kDraws[kDimaFingers].start == 16443 &&
                  dimaarms::kMarineRows[dimaarms::kGlovesRow].count == kMarineBones,
              "Dima's gloves and bare fingers, and the Marines' gloves' 45 bones, as dimaarms.h has them");

// A record of a recording (tools\allrec.ps1's): 8 ints (the draw's index count, the frame, the eye, its start, the rounds, the spare, the ms, the bones'
// count), then 12 floats a bone (3 rows of 4).
struct Record {
    int32_t head[8] = {};
    std::vector<float> bones;
};

inline bool Read(FILE* f, Record& r) {
    if (std::fread(r.head, 4, 8, f) != 8 || r.head[7] <= 0 || r.head[7] > 64)
        return false;
    r.bones.resize(static_cast<size_t>(r.head[7]) * 12);
    return std::fread(r.bones.data(), 48, static_cast<size_t>(r.head[7]), f) == static_cast<size_t>(r.head[7]);
}
inline bool Write(FILE* f, const Record& r) {
    return std::fwrite(r.head, 4, 8, f) == 8 && std::fwrite(r.bones.data(), 48, static_cast<size_t>(r.head[7]), f) == static_cast<size_t>(r.head[7]);
}

// A record of one of Dima's draws (dimaarms::kDraws' row), with every entry it has.
inline bool Is(const Record& r, int draw) {
    const dimaarms::Draw& d = dimaarms::kDraws[draw];
    return r.head[0] == static_cast<int32_t>(d.count) && r.head[3] == static_cast<int32_t>(d.start) && r.head[7] >= d.boneCount &&
           r.bones.size() >= static_cast<size_t>(d.boneCount) * 12;
}

// The gloves' record for Dima's gloves' record g, f the bare fingers' record of the same frame paired with it (nullptr: none). False: none made (a bone
// not of this frame).
inline bool Make(dimaarms::Cache& cache, const Record& g, const Record* f, Record& out) {
    if (!Is(g, kDimaGloves))
        return false;
    const uint32_t frame = static_cast<uint32_t>(g.head[1]);
    if (f && Is(*f, kDimaFingers) && f->head[1] == g.head[1])
        dimaarms::Note(cache, dimaarms::kDraws[kDimaFingers], f->bones.data(), frame);
    out.bones.assign(static_cast<size_t>(kMarineBones) * 12, 0.0f);
    bool fresh = false;
    if (!dimaarms::RowPalette(cache, dimaarms::kGlovesRow, dimaarms::kDraws[kDimaGloves], g.bones.data(), out.bones.data(), frame, &fresh) || !fresh)
        return false;
    const int32_t head[8] = {kMarineCount, g.head[1], g.head[2], kMarineStart, g.head[4], g.head[5], g.head[6], kMarineBones};
    std::memcpy(out.head, head, sizeof(head));
    return true;
}

// One frame's records, in order (one frame number): the gloves' record made after each of Dima's gloves' records, by its place among them. missing
// counts those of his gloves' records with none.
inline std::vector<std::pair<size_t, Record>> Frame(dimaarms::Cache& cache, const std::vector<Record>& records, int& missing) {
    std::vector<const Record*> fingers;
    for (const Record& r : records)
        if (Is(r, kDimaFingers))
            fingers.push_back(&r);
    std::vector<std::pair<size_t, Record>> made;
    size_t nth = 0;
    for (size_t i = 0; i < records.size(); ++i) {
        if (!Is(records[i], kDimaGloves))
            continue;
        Record out;
        if (Make(cache, records[i], nth < fingers.size() ? fingers[nth] : nullptr, out))
            made.emplace_back(i, std::move(out));
        else
            ++missing;
        ++nth;
    }
    return made;
}

// A whole recording, frame by frame (a frame: the records in a row with one frame number). each(records, made) is called once a frame.
struct Counts {
    long records = 0, frames = 0, made = 0;
    int missing = 0;
    bool cut = false;  // its end wasn't a record's end (a record cut short or not one: read no further)
};
template <class Each>
Counts Walk(FILE* f, Each&& each) {
    Counts n;
    dimaarms::Cache cache;
    std::vector<Record> frame;
    Record r;
    auto flush = [&] {
        if (frame.empty())
            return;
        const auto made = Frame(cache, frame, n.missing);
        n.made += static_cast<long>(made.size());
        ++n.frames;
        each(frame, made);
        frame.clear();
    };
    for (;;) {
        const long at = std::ftell(f);
        if (!Read(f, r)) {
            std::fseek(f, 0, SEEK_END);
            n.cut = std::ftell(f) != at;
            break;
        }
        ++n.records;
        if (!frame.empty() && frame.front().head[1] != r.head[1])
            flush();
        frame.push_back(r);
    }
    flush();
    return n;
}

}  // namespace dimagloves
