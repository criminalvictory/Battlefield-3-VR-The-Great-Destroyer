// Fitted by tools\magfit.cpp: y -0.155, slide 0.534, tilt 16, yaw 0. Each part's gap to the magazine in mm: palm -2.5; thumb -1.5 -1.5 -0.5; index 2.2 -1.5 -1.9; middle -0.5 -0.5 -1.5; ring -1.5 -1.5 -0.5; little -0.5 -1.5 -1.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0036 -0.1545 0.5340); the floor plate leans 16.5 degrees (the tilt above); turned a -2.5, g 12.5, roll 11.25, the plate's front corner moved 10.0 mm along the hand and 2.0 across; the magazine's axis 77 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 84, index 82, middle 58, ring 30, little 9; the fist 18 mm below it; the thumb's last part 93 degrees off the magazine's axis, its tip 58 mm behind the plate's front; clear of the gun's shape (mm): palm 50.0, thumb 44.3, index 46.4, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.5/-2.5/-2.5; thumb -2.5/-1.5/-1.5; index
// -2.5/-3.3/-2.2; middle -1.5/-2.5/-1.5; ring -1.5/-1.9/-1.5; little -1.5/-2.9/-1.5. The most any joint changed: 3.00 degrees (the little).
inline constexpr float kM16a4BaseHold[12] = {-0.49536f, -0.63074f, 0.59731f, 0.12238f, 0.35739f, 0.47874f, 0.80192f, 0.74245f, -0.79176f, 0.61072f, -0.01173f, 0.31052f};
inline constexpr float kM16a4BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.23407f, -0.91751f, -0.32143f, 1.44159f, 0.08453f, 0.34857f, -0.93342f, 0.87504f, 0.96850f, 0.19132f, 0.15917f, -0.51770f},
    {0.43142f, 0.47563f, -0.76658f, -0.03001f, -0.89366f, 0.10894f, -0.43534f, 1.53905f, -0.12353f, 0.87287f, 0.47205f, -0.75267f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.57290f, 0.52962f, -0.62553f, -0.18942f, -0.81849f, 0.40989f, -0.40259f, 1.19385f, 0.04318f, 0.74262f, 0.66832f, -0.75309f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.53039f, 0.56148f, -0.63516f, -0.20297f, -0.84722f, 0.37769f, -0.37359f, 1.23347f, 0.03013f, 0.73626f, 0.67603f, -0.74244f},
    {0.40229f, 0.45077f, -0.79685f, 0.03571f, -0.91070f, 0.10784f, -0.39875f, 1.54892f, -0.09380f, 0.88609f, 0.45391f, -0.76698f},
    {0.68546f, 0.47623f, -0.55077f, -0.21688f, -0.72466f, 0.51978f, -0.45243f, 1.02153f, 0.07082f, 0.70924f, 0.70139f, -0.73856f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.67576f, 0.48765f, -0.55277f, -0.23183f, -0.73677f, 0.47038f, -0.48571f, 1.07879f, 0.02316f, 0.73547f, 0.67716f, -0.73865f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.39993f, 0.55008f, -0.73312f, -0.09151f, -0.91537f, 0.19929f, -0.34982f, 1.45598f, -0.04633f, 0.81098f, 0.58324f, -0.75465f},
    {0.45268f, 0.48145f, -0.75052f, -0.05240f, -0.88502f, 0.13996f, -0.44401f, 1.50365f, -0.10873f, 0.86522f, 0.48947f, -0.75751f},
    {0.27248f, -0.84247f, -0.46467f, 1.37861f, 0.09349f, 0.50385f, -0.85867f, 0.68049f, 0.95757f, 0.19053f, 0.21608f, -0.52662f},
    {0.34523f, -0.63872f, -0.68759f, 1.16547f, 0.09137f, 0.75204f, -0.65269f, 0.35779f, 0.93402f, 0.16250f, 0.31802f, -0.50671f},
    {0.37738f, 0.54501f, -0.74870f, -0.06871f, -0.92405f, 0.16834f, -0.34322f, 1.49175f, -0.06101f, 0.82135f, 0.56715f, -0.75256f},
    {0.46549f, 0.47055f, -0.74961f, -0.03455f, -0.88364f, 0.19917f, -0.42369f, 1.44442f, -0.05005f, 0.85959f, 0.50852f, -0.77953f},
    {0.37886f, 0.50243f, -0.77719f, -0.00911f, -0.92264f, 0.13957f, -0.35954f, 1.52852f, -0.07217f, 0.85327f, 0.51645f, -0.76388f},
    {0.45004f, 0.52062f, -0.72555f, -0.08426f, -0.89264f, 0.23879f, -0.38234f, 1.41358f, -0.02579f, 0.81971f, 0.57219f, -0.77156f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kM16a4BasePlate[3] = {-0.0008f, -0.2089f, 0.4857f};
