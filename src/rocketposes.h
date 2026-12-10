#pragma once

#include "handpose.h"

namespace rocketposes {

// The left hand on the launcher's case, as a hand holds a cup (the user, 2026-11-04: "His thumb is going to wrap around the other perimeter of the circle of
// the cylinder"): the palm against it, the four fingers closed on it one way round, the thumb the other way. Fitted on the meshes offline by
// tools\rocketfit.cpp, every part of every finger closed from the palm out until it touches. Where along the case the hand is and how far it's turned on it are
// the game's own (in its reload it's the RIGHT hand that changes the rocket, the left staying on the front grip: tools\rocketgrip.cpp). Its fingers aren't: made
// for its one camera, they stand off the case, and from behind it the thumb lies on the same side as the fingers.
// The case's body is 8.9 cm across, z -0.44 to 0.06 on its bone (radius 43.7 to 44.7 mm); only its flange at the back, z -0.48 to -0.447, is 13.6.
// kCaseInHand: case -> the gloves' bind space. kFingers: each of the left glove's bones in the bind space, as handpose::Pose gave them (palm width 1.15),
// fitted again for the new hand (below).
// Fitted by tools\rocketfit.cpp: "pick 20 6 0.020". The thumb 144 degrees round from the palm, the fingers 89 103 107 84 the other way. Fitted again by
// "rocketfit <dump folder> <out.bmp> refit src\rocketposes.h" (2026-12-09; "oldhand" with pick makes the first fit again on the old glove).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\rocketfit.cpp refit (on the case's body), from this
// table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or off what it
// touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in), each that
// touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -2.5/-2.4/-2.4; thumb -4.0/-5.5/-3.7; index -3.8/-4.1/-4.0; middle
// -3.9/-3.9/-3.9; ring -3.6/-4.9/-2.7; little -2.5/-4.4/-3.0. The most any joint changed: 2.25 degrees (the ring).
constexpr float kCaseInHand[12] = {0.62688f, -0.68238f, 0.37600f, 0.46966f, -0.64138f, -0.72597f, -0.24819f, 0.95029f, 0.44232f, -0.08557f, -0.89276f, 0.13347f};
constexpr float kFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.51042f, -0.73602f, -0.44460f, 1.12373f, 0.14328f, 0.58261f, -0.79999f, 0.57604f, 0.84786f, 0.34463f, 0.40286f, -0.66743f},
    {0.45795f, 0.52565f, -0.71692f, -0.08816f, -0.88342f, 0.17903f, -0.43303f, 1.45720f, -0.09926f, 0.83165f, 0.54636f, -0.72112f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.88665f, 0.36898f, -0.27877f, -0.27195f, -0.44525f, 0.84401f, -0.29901f, 0.48894f, 0.12496f, 0.38923f, 0.91262f, -0.47231f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.93685f, 0.28226f, -0.20649f, -0.22367f, -0.32020f, 0.92974f, -0.18182f, 0.29548f, 0.14065f, 0.23645f, 0.96141f, -0.32555f},
    {0.43555f, 0.47603f, -0.76399f, -0.00004f, -0.89821f, 0.17393f, -0.40371f, 1.47208f, -0.05929f, 0.86205f, 0.50334f, -0.75623f},
    {0.87400f, 0.37646f, -0.30726f, -0.26798f, -0.47260f, 0.80564f, -0.35722f, 0.55176f, 0.11306f, 0.45741f, 0.88203f, -0.53027f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.88196f, 0.39091f, -0.26333f, -0.30101f, -0.46764f, 0.79548f, -0.38540f, 0.55864f, 0.05881f, 0.46304f, 0.88438f, -0.50708f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.43885f, 0.54573f, -0.71385f, -0.07801f, -0.89856f, 0.26553f, -0.34941f, 1.37354f, -0.00112f, 0.79477f, 0.60691f, -0.73686f},
    {0.80450f, 0.46336f, -0.37157f, -0.30859f, -0.59181f, 0.67849f, -0.43522f, 0.76482f, 0.05044f, 0.57002f, 0.82008f, -0.60076f},
    {0.58478f, -0.49233f, -0.64466f, 0.87331f, 0.12958f, 0.84122f, -0.52488f, 0.22600f, 0.80073f, 0.22341f, 0.55575f, -0.55209f},
    {0.64596f, -0.19954f, -0.73678f, 0.53690f, 0.08623f, 0.97810f, -0.18928f, 0.01868f, 0.75844f, 0.05872f, 0.64905f, -0.36836f},
    {0.76799f, 0.47896f, -0.42518f, -0.27948f, -0.62359f, 0.71057f, -0.32591f, 0.73872f, 0.14603f, 0.51543f, 0.84440f, -0.59454f},
    {0.69702f, 0.48451f, -0.52859f, -0.22489f, -0.71282f, 0.54820f, -0.43746f, 0.98196f, 0.07783f, 0.68170f, 0.72747f, -0.70820f},
    {0.65812f, 0.51863f, -0.54582f, -0.22858f, -0.74880f, 0.52659f, -0.40250f, 1.02672f, 0.07868f, 0.67358f, 0.73491f, -0.69986f},
    {0.46271f, 0.52448f, -0.71472f, -0.07296f, -0.88626f, 0.25459f, -0.38694f, 1.38732f, -0.02097f, 0.81246f, 0.58263f, -0.74408f},
};

}
