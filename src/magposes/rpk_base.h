// Fitted by tools\magfit.cpp: y -0.108, slide 0.547, tilt 61, yaw 0. Each part's gap to the magazine in mm: palm -1.9; thumb -1.5 2.0 -1.5; index 3.0 -0.5 -0.5; middle 2.0 -0.5 -1.5; ring -1.9 -0.5 -2.5; little -1.5 -0.5 1.0.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0001 -0.1084 0.5472); the floor plate leans 61.0 degrees (the tilt above); turned a 0.0, g -7.5, roll 18.75, the plate's front corner moved 2.5 mm along the hand and 4.0 across; the magazine's axis 98 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 82, index 73, middle 48, ring 19, little -0; the fist 11 mm below it; the thumb's last part 88 degrees off the magazine's axis, its tip 88 mm behind the plate's front; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.9/-1.9/-1.9; thumb -1.5/-2.7/-1.5; index
// -10.6/-10.5/-10.5; middle -1.5/-1.5/-1.5; ring -2.5/-2.5/-2.5; little -1.5/-1.5/-1.5. The most any joint changed: 2.25 degrees (the little).
inline constexpr float kRpkBaseHold[12] = {-0.64405f, 0.20622f, 0.73666f, 0.15628f, 0.29268f, 0.95614f, -0.01177f, 1.20806f, -0.70678f, 0.20803f, -0.67616f, 0.59959f};
inline constexpr float kRpkBaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.65391f, -0.66059f, -0.36865f, 1.60014f, 0.50727f, -0.02137f, -0.86145f, 1.06107f, 0.56122f, -0.75035f, 0.34912f, 0.67656f},
    {0.59649f, 0.52603f, -0.60621f, -0.21019f, -0.80136f, 0.43267f, -0.41305f, 1.14052f, 0.04501f, 0.73217f, 0.67964f, -0.74102f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.61397f, 0.52576f, -0.58874f, -0.21685f, -0.78683f, 0.46702f, -0.40349f, 1.11425f, 0.06284f, 0.71095f, 0.70042f, -0.73723f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.63576f, 0.54621f, -0.54540f, -0.26561f, -0.76770f, 0.52096f, -0.37314f, 1.03331f, 0.08032f, 0.65592f, 0.75055f, -0.70012f},
    {0.52269f, 0.48549f, -0.70078f, -0.09613f, -0.85251f, 0.29177f, -0.43372f, 1.33177f, -0.00610f, 0.82411f, 0.56639f, -0.78218f},
    {0.68111f, 0.48037f, -0.55257f, -0.21850f, -0.72840f, 0.52115f, -0.44479f, 1.02053f, 0.07431f, 0.70544f, 0.70487f, -0.73717f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.76867f, 0.47768f, -0.42541f, -0.29845f, -0.63165f, 0.67178f, -0.38696f, 0.78432f, 0.10092f, 0.56614f, 0.81811f, -0.62855f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.46436f, 0.55961f, -0.68643f, -0.14601f, -0.88562f, 0.28753f, -0.36471f, 1.34656f, -0.00673f, 0.77726f, 0.62914f, -0.74839f},
    {0.57590f, 0.52679f, -0.62516f, -0.19440f, -0.81674f, 0.40418f, -0.41180f, 1.17901f, 0.03576f, 0.74774f, 0.66303f, -0.74790f},
    {-0.62248f, -0.60796f, -0.49273f, 1.56006f, 0.52692f, 0.13988f, -0.83825f, 0.86845f, 0.57859f, -0.78147f, 0.23331f, 0.73298f},
    {-0.57385f, -0.49004f, -0.65607f, 1.44124f, 0.54490f, 0.36953f, -0.75260f, 0.58373f, 0.61128f, -0.78943f, 0.05499f, 0.76602f},
    {0.44205f, 0.55716f, -0.70297f, -0.12584f, -0.89677f, 0.25699f, -0.36023f, 1.38393f, -0.02004f, 0.78963f, 0.61326f, -0.74923f},
    {0.50192f, 0.48217f, -0.71804f, -0.07589f, -0.86472f, 0.26182f, -0.42863f, 1.36880f, -0.01866f, 0.83603f, 0.54836f, -0.78244f},
    {0.46635f, 0.52348f, -0.71308f, -0.09679f, -0.88446f, 0.26153f, -0.38645f, 1.38342f, -0.01580f, 0.81091f, 0.58496f, -0.76740f},
    {0.53084f, 0.52987f, -0.66140f, -0.15572f, -0.84721f, 0.35134f, -0.39850f, 1.27106f, 0.02122f, 0.77187f, 0.63543f, -0.76239f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kRpkBasePlate[3] = {-0.0000f, -0.1861f, 0.5639f};
