#pragma once
// The van's knock-back in the game (src/vanknock.h has the rule, vanknockrun.cpp runs it): weapon.txt "vanknock 1", OFF by default till its check in
// the game passes (docs/research/missions/swordbreaker.md, "The van's knock-back").

namespace vanknock {

// weapon.txt "vanknock 1" (skin.cpp's reader, the render thread): on, its two hooks put on the game's own code once every check of it passes; "vanknock
// 0" or no line: off (hooks already on pass everything through untouched; with the word never on, nothing of the game's is touched at all).
// "vanknock 1 burst" (a test's): as each throw begins, 16 pictures of the headset's two eyes 18 frames apart (0.25 s at 72 a second: the throw's 4 s),
// build\eye_burst_N.bmp as weapon.txt "burstnow" writes them.
void SetOn(bool on, bool burst = false);

// Once a frame (xr_runtime.cpp, the render thread, headset or not): the player's soldier for the game's thread, the hooks once on, the log.
void OnFrame();

// The throw's scene is on (any thread): the throw, the game's own or the mod's, less than kScene ago. hands.cpp hands nothing to the draws then (the
// game's own arms and legs as it animates them), skin.cpp places the game's first-person views for each eye (its seat's path).
bool InScene();

}  // namespace vanknock
