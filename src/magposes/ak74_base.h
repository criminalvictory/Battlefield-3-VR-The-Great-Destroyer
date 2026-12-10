// Fitted by tools\magfit.cpp: y -0.097, slide 0.490, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -1.5 4.0 -1.5; index 1.0 1.4 1.0; middle 1.0 -1.5 -0.5; ring 1.0 -0.5 -1.5; little -1.5 -1.5 1.0.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0130 -0.0967 0.4898); the floor plate leans 34.0 degrees (the tilt above); turned a -2.5, g -7.5, roll -3.75, the plate's front corner moved 7.5 mm along the hand and 6.0 across; the magazine's axis 97 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 68, index 76, middle 50, ring 21, little 1; the fist 9 mm below it; the thumb's last part 106 degrees off the magazine's axis, its tip 88 mm behind the plate's front; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 44.4, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.5/-1.5/-1.5; thumb -1.5/-2.7/-1.5; index
// -9.4/-9.1/-9.1; middle -2.5/-2.2/-2.2; ring -2.5/-2.5/-2.5; little -1.5/-1.9/-1.5. The most any joint changed: 2.00 degrees (the thumb).
inline constexpr float kAk74BaseHold[12] = {-0.36120f, -0.05061f, 0.93111f, 0.08072f, 0.57101f, 0.77742f, 0.26377f, 1.03659f, -0.73721f, 0.62695f, -0.25190f, 0.40057f};
inline constexpr float kAk74BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.11174f, -0.91582f, -0.38561f, 1.61871f, 0.21565f, 0.35645f, -0.90904f, 0.80634f, 0.97001f, -0.18474f, 0.15769f, -0.10648f},
    {0.40283f, 0.50165f, -0.76556f, -0.04068f, -0.91253f, 0.15541f, -0.37832f, 1.48867f, -0.07081f, 0.85099f, 0.52038f, -0.76697f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.48800f, 0.52651f, -0.69617f, -0.12191f, -0.87284f, 0.29168f, -0.39125f, 1.35004f, -0.00293f, 0.79856f, 0.60191f, -0.77247f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.53039f, 0.56148f, -0.63516f, -0.20297f, -0.84722f, 0.37769f, -0.37359f, 1.23347f, 0.03013f, 0.73626f, 0.67603f, -0.74244f},
    {0.25822f, 0.39149f, -0.88321f, 0.19626f, -0.94992f, -0.06368f, -0.30594f, 1.73186f, -0.17601f, 0.91798f, 0.35545f, -0.73427f},
    {0.55365f, 0.49596f, -0.66895f, -0.13854f, -0.83235f, 0.35464f, -0.42595f, 1.25408f, 0.02598f, 0.79261f, 0.60916f, -0.78318f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.66259f, 0.51856f, -0.54042f, -0.25990f, -0.74649f, 0.51607f, -0.42004f, 1.02261f, 0.06110f, 0.68172f, 0.72905f, -0.71259f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.17359f, 0.45820f, -0.87173f, 0.17272f, -0.96150f, -0.11262f, -0.25067f, 1.78595f, -0.21301f, 0.88169f, 0.42101f, -0.69039f},
    {0.46823f, 0.51845f, -0.71552f, -0.10852f, -0.88305f, 0.24584f, -0.39974f, 1.38199f, -0.03132f, 0.81900f, 0.57293f, -0.76922f},
    {-0.12139f, -0.87441f, -0.46966f, 1.60013f, 0.17294f, 0.44730f, -0.87746f, 0.71880f, 0.97738f, -0.18775f, 0.09695f, -0.09066f},
    {0.09981f, -0.40426f, -0.90913f, 1.06522f, 0.24138f, 0.89625f, -0.37201f, 0.06958f, 0.96523f, -0.18234f, 0.18705f, -0.11106f},
    {0.23959f, 0.49455f, -0.83547f, 0.08600f, -0.95761f, -0.02135f, -0.28726f, 1.69784f, -0.15990f, 0.86888f, 0.46848f, -0.72102f},
    {0.32131f, 0.42756f, -0.84496f, 0.11145f, -0.93860f, 0.02536f, -0.34407f, 1.64250f, -0.12567f, 0.90363f, 0.40947f, -0.76320f},
    {0.33495f, 0.48666f, -0.80683f, 0.03742f, -0.93659f, 0.07831f, -0.34158f, 1.59945f, -0.10304f, 0.87007f, 0.48203f, -0.75901f},
    {0.22640f, 0.43253f, -0.87273f, 0.17605f, -0.95595f, -0.07323f, -0.28428f, 1.75320f, -0.18686f, 0.89864f, 0.39690f, -0.71595f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kAk74BasePlate[3] = {0.0000f, -0.1787f, 0.4670f};
