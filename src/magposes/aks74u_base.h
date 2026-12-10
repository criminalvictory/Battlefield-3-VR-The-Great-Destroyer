// Fitted by tools\magfit.cpp: y -0.083, slide 0.484, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -1.5 2.4 -2.5; index 7.0 -0.5 -0.5; middle 6.1 1.0 -1.5; ring 4.0 1.0 -1.5; little 1.0 -1.5 -1.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (-0.0073 -0.0833 0.4844); the floor plate leans 34.0 degrees (the tilt above); turned a 2.5, g -7.5, roll 26.25, the plate's front corner moved -2.5 mm along the hand and 2.0 across; the magazine's axis 98 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 52, index 74, middle 49, ring 19, little 0; the fist 11 mm below it; the thumb's last part 103 degrees off the magazine's axis, its tip 77 mm behind the plate's front; clear of the gun's shape (mm): palm 31.5, thumb 50.0, index 37.0, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.9/-1.9/-1.9; thumb -5.5/-6.5/-5.5; index
// -9.5/-8.8/-8.6; middle -1.5/-0.5/-1.5; ring -1.5/-1.5/-1.5; little -1.5/-2.5/-1.5. The most any joint changed: 1.00 degrees (the thumb).
inline constexpr float kAks74uBaseHold[12] = {-0.73196f, -0.19213f, 0.65370f, 0.19899f, 0.19475f, 0.86040f, 0.47095f, 0.94298f, -0.65292f, 0.47202f, -0.59236f, 0.52843f};
inline constexpr float kAks74uBaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.49494f, -0.85537f, -0.15265f, 1.69569f, 0.27326f, 0.01352f, -0.96181f, 1.15532f, 0.82480f, -0.51776f, 0.22707f, 0.31680f},
    {0.64183f, 0.51470f, -0.56844f, -0.23928f, -0.76586f, 0.46795f, -0.44101f, 1.08963f, 0.03901f, 0.71839f, 0.69455f, -0.73348f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.60930f, 0.53000f, -0.58979f, -0.21861f, -0.79016f, 0.46802f, -0.39574f, 1.11318f, 0.06631f, 0.70714f, 0.70395f, -0.73586f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.59447f, 0.55506f, -0.58182f, -0.24390f, -0.80173f, 0.46491f, -0.37562f, 1.11377f, 0.06201f, 0.68974f, 0.72139f, -0.72001f},
    {0.59429f, 0.49707f, -0.63225f, -0.17105f, -0.80289f, 0.41245f, -0.43041f, 1.17700f, 0.04683f, 0.76340f, 0.64422f, -0.77191f},
    {0.63392f, 0.49464f, -0.59454f, -0.19827f, -0.77064f, 0.46890f, -0.43156f, 1.09766f, 0.06532f, 0.73174f, 0.67844f, -0.75473f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.68054f, 0.50667f, -0.52929f, -0.25947f, -0.73067f, 0.52320f, -0.43862f, 1.00963f, 0.05471f, 0.68522f, 0.72627f, -0.71219f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.59447f, 0.55506f, -0.58182f, -0.24679f, -0.80173f, 0.46491f, -0.37562f, 1.11452f, 0.06201f, 0.68974f, 0.72139f, -0.72278f},
    {0.53984f, 0.51907f, -0.66268f, -0.16157f, -0.84171f, 0.32315f, -0.43255f, 1.28341f, -0.01037f, 0.79128f, 0.61136f, -0.76087f},
    {-0.46183f, -0.83164f, -0.30825f, 1.69484f, 0.29417f, 0.18424f, -0.93778f, 0.95151f, 0.83672f, -0.52379f, 0.15957f, 0.33553f},
    {-0.40754f, -0.74592f, -0.52672f, 1.62166f, 0.31338f, 0.42753f, -0.84790f, 0.64996f, 0.85769f, -0.51063f, 0.05955f, 0.33308f},
    {0.48655f, 0.56116f, -0.66960f, -0.16602f, -0.87364f, 0.31785f, -0.36843f, 1.30911f, 0.00609f, 0.76424f, 0.64490f, -0.74737f},
    {0.49126f, 0.48766f, -0.72170f, -0.07700f, -0.87097f, 0.26601f, -0.41311f, 1.36505f, -0.00946f, 0.83151f, 0.55542f, -0.78628f},
    {0.46093f, 0.52667f, -0.71425f, -0.09698f, -0.88736f, 0.26314f, -0.37862f, 1.38143f, -0.01145f, 0.80832f, 0.58864f, -0.76786f},
    {0.56800f, 0.53358f, -0.62664f, -0.19145f, -0.82169f, 0.41105f, -0.39480f, 1.19283f, 0.04693f, 0.73913f, 0.67192f, -0.75303f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kAks74uBasePlate[3] = {-0.0013f, -0.1618f, 0.4586f};
