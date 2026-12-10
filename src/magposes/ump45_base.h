// Fitted by tools\magfit.cpp: y -0.151, slide 0.510, tilt 10, yaw 0. Each part's gap to the magazine in mm: palm -1.9; thumb -1.5 -0.5 2.8; index 5.0 -1.5 -1.5; middle 4.0 -1.5 -0.5; ring 3.0 -0.5 -1.5; little 1.0 -0.5 -0.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (-0.0080 -0.1512 0.5104); the floor plate leans 10.5 degrees (the tilt above); turned a 7.5, g -7.5, roll 18.75, the plate's front corner moved -12.5 mm along the hand and 2.0 across; the magazine's axis 98 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 82, index 78, middle 52, ring 22, little 3; the fist 9 mm below it; the thumb's last part 83 degrees off the magazine's axis, its tip 84 mm behind the plate's front; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.5/-1.9/-1.9; thumb -1.5/-2.5/-1.5; index
// -9.6/-9.4/-9.4; middle -1.9/-2.5/-1.5; ring -1.5/-1.5/-1.5; little -2.5/-2.5/-2.5. The most any joint changed: 1.25 degrees (the thumb).
inline constexpr float kUmp45BaseHold[12] = {-0.71614f, -0.38239f, 0.58388f, 0.17544f, 0.33205f, 0.54916f, 0.76692f, 0.79220f, -0.61391f, 0.74310f, -0.26631f, 0.45034f};
inline constexpr float kUmp45BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.65848f, -0.70808f, -0.25482f, 1.62735f, 0.46396f, -0.11537f, -0.87826f, 1.19254f, 0.59251f, -0.69656f, 0.40452f, 0.58611f},
    {0.29440f, 0.44612f, -0.84516f, 0.09816f, -0.94059f, -0.02133f, -0.33889f, 1.68079f, -0.16920f, 0.89471f, 0.41335f, -0.73274f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.53350f, 0.52996f, -0.65918f, -0.15983f, -0.84550f, 0.35503f, -0.39884f, 1.26769f, 0.02265f, 0.77012f, 0.63750f, -0.76424f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.59447f, 0.55506f, -0.58182f, -0.24390f, -0.80173f, 0.46491f, -0.37562f, 1.11377f, 0.06201f, 0.68974f, 0.72139f, -0.72001f},
    {0.09883f, 0.26325f, -0.95965f, 0.44455f, -0.94137f, -0.28790f, -0.17592f, 1.92743f, -0.32258f, 0.92077f, 0.21938f, -0.61505f},
    {0.59429f, 0.49707f, -0.63225f, -0.17048f, -0.80289f, 0.41245f, -0.43041f, 1.17629f, 0.04683f, 0.76340f, 0.64422f, -0.77104f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.63442f, 0.51581f, -0.57570f, -0.23416f, -0.77216f, 0.45739f, -0.44109f, 1.10410f, 0.03580f, 0.72437f, 0.68849f, -0.73611f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.10956f, 0.41470f, -0.90334f, 0.26843f, -0.95704f, -0.20143f, -0.20855f, 1.86215f, -0.26843f, 0.88738f, 0.37482f, -0.64668f},
    {0.44639f, 0.50442f, -0.73912f, -0.07714f, -0.89251f, 0.19138f, -0.40842f, 1.44691f, -0.06455f, 0.84198f, 0.53563f, -0.76814f},
    {-0.62798f, -0.67414f, -0.38869f, 1.61081f, 0.48724f, 0.04883f, -0.87185f, 0.99938f, 0.60676f, -0.73691f, 0.29784f, 0.65176f},
    {-0.52596f, -0.43615f, -0.73010f, 1.37176f, 0.52471f, 0.50916f, -0.68215f, 0.42386f, 0.66929f, -0.74192f, -0.03893f, 0.70255f},
    {0.30682f, 0.52336f, -0.79496f, 0.00919f, -0.94543f, 0.07134f, -0.31793f, 1.59876f, -0.10967f, 0.84911f, 0.51670f, -0.73821f},
    {0.23747f, 0.37792f, -0.89486f, 0.22638f, -0.95194f, -0.09292f, -0.29186f, 1.76113f, -0.19344f, 0.92116f, 0.33770f, -0.72269f},
    {0.38161f, 0.50330f, -0.77528f, -0.01368f, -0.92165f, 0.14339f, -0.36056f, 1.52540f, -0.07030f, 0.85212f, 0.51860f, -0.76628f},
    {0.14513f, 0.37700f, -0.91477f, 0.29596f, -0.95544f, -0.18682f, -0.22857f, 1.85353f, -0.25705f, 0.90718f, 0.33309f, -0.66252f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kUmp45BasePlate[3] = {0.0001f, -0.2084f, 0.4802f};
