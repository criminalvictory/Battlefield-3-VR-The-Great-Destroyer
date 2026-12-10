// Fitted by tools\magfit.cpp: y -0.050, slide 0.209, tilt 6, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 1.0 2.0 -1.5; index 4.0 -0.5 -1.5; middle 3.0 -0.5 -1.5; ring -1.5 -0.5 -0.5; little -1.5 -0.5 -1.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (-0.0053 -0.0500 0.2094); the floor plate leans 5.5 degrees (the tilt above); turned a 0.0, g -7.5, roll 26.25, the plate's front corner moved 2.5 mm along the hand and 4.0 across; the magazine's axis 98 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 84, index 74, middle 49, ring 19, little 1; the fist 10 mm below it; the thumb's last part 87 degrees off the magazine's axis, its tip 73 mm behind the plate's front; clear of the gun's shape (mm): palm -0.5, thumb 1.9, index -0.6, middle -0.9, ring 17.4, little 20.2 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.5/-1.5/-1.5; thumb -1.5/-2.5/-1.5; index
// -6.5/-6.5/-6.5; middle -1.5/-1.5/-1.5; ring -1.5/-1.5/-1.5; little -1.5/-3.5/-1.5. The most any joint changed: 2.00 degrees (the little).
inline constexpr float kKh2002BaseHold[12] = {-0.70870f, -0.49880f, 0.49894f, 0.40383f, 0.18177f, 0.55424f, 0.81227f, 0.95661f, -0.68169f, 0.66634f, -0.30213f, 0.29992f};
inline constexpr float kKh2002BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.68828f, -0.69251f, -0.21582f, 1.61855f, 0.47595f, -0.20662f, -0.85479f, 1.28052f, 0.54740f, -0.69109f, 0.47186f, 0.59027f},
    {0.55031f, 0.51965f, -0.65354f, -0.16601f, -0.83495f, 0.33797f, -0.43433f, 1.26426f, -0.00481f, 0.78468f, 0.61988f, -0.75544f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.61397f, 0.52576f, -0.58874f, -0.21685f, -0.78683f, 0.46702f, -0.40349f, 1.11425f, 0.06284f, 0.71095f, 0.70042f, -0.73723f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.63576f, 0.54621f, -0.54540f, -0.26561f, -0.76770f, 0.52096f, -0.37314f, 1.03331f, 0.08032f, 0.65592f, 0.75055f, -0.70012f},
    {0.59429f, 0.49707f, -0.63225f, -0.16815f, -0.80289f, 0.41245f, -0.43041f, 1.17580f, 0.04683f, 0.76340f, 0.64422f, -0.76870f},
    {0.67236f, 0.48867f, -0.55600f, -0.22176f, -0.73574f, 0.52373f, -0.42940f, 1.01858f, 0.08136f, 0.69778f, 0.71168f, -0.73437f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.78087f, 0.46522f, -0.41691f, -0.29365f, -0.61883f, 0.66738f, -0.41432f, 0.78709f, 0.08547f, 0.58151f, 0.80904f, -0.63451f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.46436f, 0.55961f, -0.68643f, -0.14601f, -0.88562f, 0.28753f, -0.36471f, 1.34656f, -0.00673f, 0.77726f, 0.62914f, -0.74839f},
    {0.51077f, 0.51632f, -0.68740f, -0.13128f, -0.85931f, 0.28209f, -0.42663f, 1.33512f, -0.02635f, 0.80860f, 0.58776f, -0.76014f},
    {-0.65917f, -0.66629f, -0.34847f, 1.61083f, 0.50180f, -0.04467f, -0.86376f, 1.09266f, 0.55998f, -0.74426f, 0.36384f, 0.67115f},
    {-0.57541f, -0.49251f, -0.65285f, 1.44415f, 0.54265f, 0.36727f, -0.75533f, 0.58788f, 0.61182f, -0.78894f, 0.05596f, 0.76502f},
    {0.44205f, 0.55716f, -0.70297f, -0.12584f, -0.89677f, 0.25699f, -0.36023f, 1.38393f, -0.02004f, 0.78963f, 0.61326f, -0.74923f},
    {0.53302f, 0.49408f, -0.68686f, -0.11456f, -0.84598f, 0.32532f, -0.42248f, 1.28984f, 0.01471f, 0.80625f, 0.59138f, -0.78048f},
    {0.46635f, 0.52348f, -0.71308f, -0.09679f, -0.88446f, 0.26153f, -0.38645f, 1.38342f, -0.01580f, 0.81091f, 0.58496f, -0.76740f},
    {0.57290f, 0.52962f, -0.62553f, -0.19014f, -0.81849f, 0.40989f, -0.40259f, 1.19417f, 0.04318f, 0.74262f, 0.66832f, -0.75387f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kKh2002BasePlate[3] = {0.0000f, -0.1085f, 0.1550f};
