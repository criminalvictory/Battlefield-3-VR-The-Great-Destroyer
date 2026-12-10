// Fitted by tools\magfit.cpp: y -0.078, slide 0.468, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 3.0 -0.5 -1.5; index 5.7 -0.5 -1.5; middle 3.0 -1.5 -1.5; ring -1.5 -1.5 -1.5; little -1.9 -1.5 -1.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0038 -0.0782 0.4682); the floor plate leans 34.0 degrees (the tilt above); turned a 2.5, g 7.5, roll 7.50, the plate's front corner moved 0.0 mm along the hand and -6.0 across; the magazine's axis 83 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 77, index 78, middle 53, ring 25, little 3; the fist 21 mm below it; the thumb's last part 92 degrees off the magazine's axis, its tip 90 mm behind the plate's front; clear of the gun's shape (mm): palm 48.4, thumb 50.0, index 38.8, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching; the whole hand moved 3.8 mm on it first (the narrower palm's edge or a knuckle's skin, which no bend moves). Deepest
// (mm, - in) as fitted / drawn whole before / now: palm -1.5/-1.9/-1.5; thumb -2.5/-2.5/-1.5; index -5.5/-4.5/-4.5; middle -1.5/-1.5/-1.5; ring
// -3.5/-2.9/-4.1; little -1.5/-6.8/-2.5. The most any joint changed: 0.75 degrees (the middle).
inline constexpr float kAn94BaseHold[12] = {-0.53254f, -0.30050f, 0.79126f, 0.14277f, 0.45247f, 0.68900f, 0.56618f, 0.88611f, -0.71531f, 0.65954f, -0.23096f, 0.37233f};
inline constexpr float kAn94BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.94761f, 0.14783f, -0.28312f, -0.07976f, -0.30361f, 0.14168f, -0.94219f, 1.29040f, -0.09917f, 0.97880f, 0.17916f, -0.86941f},
    {0.46259f, 0.50814f, -0.72650f, -0.09226f, -0.88490f, 0.21416f, -0.41364f, 1.41956f, -0.05459f, 0.83421f, 0.54873f, -0.76775f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.48800f, 0.52651f, -0.69617f, -0.12191f, -0.87284f, 0.29168f, -0.39125f, 1.35004f, -0.00293f, 0.79856f, 0.60191f, -0.77247f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.50856f, 0.56178f, -0.65251f, -0.18717f, -0.86083f, 0.34791f, -0.37139f, 1.27292f, 0.01838f, 0.75056f, 0.66054f, -0.74790f},
    {0.47545f, 0.48435f, -0.73440f, -0.06784f, -0.87953f, 0.24360f, -0.40876f, 1.39649f, -0.01908f, 0.84027f, 0.54184f, -0.79454f},
    {0.51221f, 0.49131f, -0.70445f, -0.10259f, -0.85886f, 0.29576f, -0.41820f, 1.33066f, 0.00289f, 0.81922f, 0.57347f, -0.79114f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.66619f, 0.51010f, -0.54405f, -0.25216f, -0.74417f, 0.50270f, -0.43991f, 1.03949f, 0.04911f, 0.69791f, 0.71449f, -0.72033f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.32939f, 0.53122f, -0.78058f, -0.01970f, -0.93954f, 0.10239f, -0.32678f, 1.56740f, -0.09366f, 0.84101f, 0.53284f, -0.74746f},
    {0.44098f, 0.50306f, -0.74328f, -0.07029f, -0.89494f, 0.18378f, -0.40658f, 1.45552f, -0.06793f, 0.84448f, 0.53126f, -0.76650f},
    {0.94812f, 0.22190f, -0.22763f, -0.17599f, -0.28705f, 0.28990f, -0.91298f, 1.11197f, -0.13660f, 0.93096f, 0.33858f, -0.84104f},
    {0.94181f, 0.31274f, -0.12314f, -0.29795f, -0.27308f, 0.49842f, -0.82280f, 0.85180f, -0.19595f, 0.80855f, 0.55484f, -0.72385f},
    {0.30682f, 0.52336f, -0.79496f, 0.00570f, -0.94543f, 0.07134f, -0.31793f, 1.60103f, -0.10967f, 0.84911f, 0.51670f, -0.74219f},
    {0.41178f, 0.46624f, -0.78298f, 0.00134f, -0.90929f, 0.15334f, -0.38689f, 1.50227f, -0.06032f, 0.87126f, 0.48709f, -0.78812f},
    {0.34318f, 0.48988f, -0.80141f, 0.02786f, -0.93424f, 0.08979f, -0.34517f, 1.58690f, -0.09712f, 0.86715f, 0.48848f, -0.76102f},
    {0.40904f, 0.51126f, -0.75584f, -0.04584f, -0.91104f, 0.18164f, -0.37017f, 1.48426f, -0.05194f, 0.84000f, 0.54008f, -0.77354f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kAn94BasePlate[3] = {0.0000f, -0.1436f, 0.4361f};
