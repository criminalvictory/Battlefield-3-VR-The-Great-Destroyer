#pragma once

// The launch report's "the game's picture stays black" (launchreport.cpp, step 8), as a rule of its own. It used to be one black reading once the
// level had been on 20 s: Uprising's run (2026-12-02) got "LAUNCH 8/8 PROBLEM: in the level for 52 s, but the game's picture stays black" twice,
// each 52 s after the level came, the moment its 52 s opening film ended and the dark start of the next scene began (a lit film for 52 s, then a
// few seconds near black: no problem at all); 11-25's log the same after a 3-minute film. Now the picture must have been black in every reading for
// kStaysBlack seconds in a row, and a film (filmwatch.h) neither counts as black nor as the level's own picture: while one plays the watch waits.
//
// Header only: tools/filmtest.cpp runs it.

namespace blackwatch {

constexpr double kStaysBlack = 20.0;  // seconds of black readings in a row

struct State {
    double blackFrom = -1.0;  // the first black reading of this run (-1: none)
    double lastReading = -1.0;
};

// One look (the launch report's, once a second): whether a reading of this level's picture is there (fresh), when it was taken (seconds), whether
// it's black, whether a film is playing. True when the picture has been black in every reading from blackFrom on for kStaysBlack seconds.
inline bool Step(State& s, bool fresh, double takenAt, bool black, bool film) {
    if (film) {
        s.blackFrom = -1.0;  // a film's own dark scenes are no black level, and it isn't the level's picture
        return false;
    }
    if (!fresh)
        return false;
    if (takenAt != s.lastReading) {
        s.lastReading = takenAt;
        if (!black)
            s.blackFrom = -1.0;
        else if (s.blackFrom < 0.0)
            s.blackFrom = takenAt;
    }
    return s.blackFrom >= 0.0 && takenAt - s.blackFrom >= kStaysBlack;
}

}  // namespace blackwatch
