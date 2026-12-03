// Which sight of skin.cpp's kHeldSights a sight's own draw belongs to (its glass, its own marks, its other parts), when two sights share such a draw:
// the Kobra's glass and the RX01's are one key, 210/0 (both meshes start with a glass of 48 vertices), told apart by which body was drawn. Of the rows the
// draw is one of, the row whose body was drawn last, within `within` frames; on a tie the first row, as the table's order had it before. So at a change
// from a Kobra's gun to an RX01's, the RX01's glass is the RX01's from the RX01's first body (the Kobra's lens and dot no longer shown in it for the two
// frames the Kobra's body still counts as lately drawn). Pure, no game: tools/g3a3sighttest.cpp holds it.

#pragma once

#include <cstddef>
#include <cstdint>

namespace sightpick {

// isTheirs[n]: the draw is one of row n's own; bodyFrame[n]: the frame row n's body or depth pass was last drawn in. -1: none drawn lately.
inline int Latest(size_t rows, const bool* isTheirs, const uint32_t* bodyFrame, uint32_t frameNow, uint32_t within) {
    int best = -1;
    uint32_t bestAge = 0;
    for (size_t n = 0; n < rows; ++n) {
        if (!isTheirs[n])
            continue;
        const uint32_t age = frameNow - bodyFrame[n];  // (unsigned: a frame serial that wrapped round still counts its age)
        if (age > within)
            continue;
        if (best < 0 || age < bestAge)
            best = static_cast<int>(n), bestAge = age;
    }
    return best;
}

}  // namespace sightpick
