// A recording of Dima's arms written again with the Marines' gloves' records in it (tools\dimagloves.h says how), so tools\magfit.cpp's grip and
// vanilla read the game's own hands on a gun of Comrades (the AS Val: docs/research/as-val.md) as they read the Marines' and, through
// tools\baregloves.ps1, the bare-armed levels'. Every record is kept as it is; the source is only read; an output that's there already is left as it
// is (nothing written).
//   dimagloves <in.bin> <out.bin>
//   dimagloves build\survey\ASVal_partial.bin build\survey\ASVal_partial_gloves.bin
// Exit code: 0 written; 1 a file not read or written; 2 written, but no gloves' record in it (no record of Dima's gloves, or none with its fingers).

#include <cstdio>
#include <filesystem>
#include <system_error>

#include "dimagloves.h"

int main(int argc, char** argv) {
    if (argc != 3) {
        std::fprintf(stderr, "usage: dimagloves <in.bin> <out.bin>\n");
        return 1;
    }
    std::error_code error;
    if (std::filesystem::exists(argv[2], error)) {
        std::printf("%s is there already: left as it is\n", argv[2]);
        return 1;
    }
    if (std::filesystem::equivalent(argv[1], argv[2], error)) {
        std::printf("%s is the recording itself: nothing written\n", argv[2]);
        return 1;
    }
    FILE* in = nullptr;
    if (fopen_s(&in, argv[1], "rb") || !in) {
        std::printf("No recording at %s\n", argv[1]);
        return 1;
    }
    FILE* out = nullptr;
    if (fopen_s(&out, argv[2], "wb") || !out) {
        std::fclose(in);
        std::printf("can't write %s\n", argv[2]);
        return 1;
    }
    bool written = true;
    const dimagloves::Counts n = dimagloves::Walk(in, [&](const std::vector<dimagloves::Record>& frame,
                                                         const std::vector<std::pair<size_t, dimagloves::Record>>& made) {
        size_t next = 0;
        for (size_t i = 0; i < frame.size(); ++i) {
            written = dimagloves::Write(out, frame[i]) && written;
            if (next < made.size() && made[next].first == i)
                written = dimagloves::Write(out, made[next++].second) && written;
        }
    });
    std::fclose(in);
    written = std::fclose(out) == 0 && written;
    if (!written) {
        std::printf("%s: not all written\n", argv[2]);
        return 1;
    }
    std::printf("%s: %ld records kept (%ld frames), %ld gloves' records (13755/15051) written after Dima's gloves' (9684/6759)\n", argv[2], n.records,
                n.frames, n.made);
    if (n.missing)
        std::printf("  %d of his gloves' records had no fingers' record of their frame: none written after those\n", n.missing);
    if (n.cut)
        std::printf("  its end isn't a record's end: read no further than the last whole record\n");
    if (!n.made) {
        std::printf("No record of Dima's gloves with its fingers' in it: the copy is the recording as it was.\n");
        return 2;
    }
    return 0;
}
