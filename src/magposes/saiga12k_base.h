// Fitted by tools\magfit.cpp: y -0.056, slide 0.521, tilt 16, yaw 0. Each part's gap to the magazine in mm: palm -2.5; thumb -1.5 3.0 -1.5; index -1.5 -1.5 -1.5; middle -0.5 -1.5 -1.5; ring -0.5 -0.5 -1.5; little -0.5 2.0 -0.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0124 -0.0562 0.5207); the floor plate leans 16.0 degrees (the tilt above); turned a 0.0, g -2.5, roll -11.25, the plate's front corner moved 5.0 mm along the hand and 2.0 across; the magazine's axis 92 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 83, index 77, middle 51, ring 22, little 2; the fist 10 mm below it; the thumb's last part 89 degrees off the magazine's axis, its tip 104 mm behind the plate's front; clear of the gun's shape (mm): palm 33.8, thumb 15.6, index 1.6, middle 37.3, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.5/-2.5/-2.5; thumb -3.5/-3.5/-3.5; index
// -11.9/-9.9/-9.9; middle -1.5/-1.5/-1.5; ring -1.5/-0.5/-1.5; little -2.7/-1.9/-1.9. The most any joint changed: 0.50 degrees (the ring).
inline constexpr float kSaiga12kBaseHold[12] = {-0.29880f, -0.37773f, 0.87638f, 0.06313f, 0.67629f, 0.56412f, 0.47372f, 0.87464f, -0.67332f, 0.73423f, 0.08689f, 0.21136f};
inline constexpr float kSaiga12kBaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.35889f, -0.72149f, -0.59206f, 1.56675f, 0.34858f, 0.48483f, -0.80207f, 0.57087f, 0.86579f, -0.49427f, 0.07752f, 0.29973f},
    {0.12716f, 0.33125f, -0.93493f, 0.34457f, -0.94264f, -0.25297f, -0.21784f, 1.90094f, -0.30866f, 0.90899f, 0.28010f, -0.63107f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.48800f, 0.52651f, -0.69617f, -0.12191f, -0.87284f, 0.29168f, -0.39125f, 1.35004f, -0.00293f, 0.79856f, 0.60191f, -0.77247f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.51113f, 0.55957f, -0.65241f, -0.18615f, -0.85934f, 0.34754f, -0.37517f, 1.27347f, 0.01681f, 0.75239f, 0.65850f, -0.74855f},
    {0.29488f, 0.41339f, -0.86148f, 0.14438f, -0.94427f, -0.01194f, -0.32895f, 1.68446f, -0.14626f, 0.91047f, 0.38684f, -0.75575f},
    {0.54851f, 0.49557f, -0.67345f, -0.13426f, -0.83583f, 0.34734f, -0.42516f, 1.26373f, 0.02322f, 0.79608f, 0.60473f, -0.78441f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.84295f, 0.41957f, -0.33674f, -0.29542f, -0.52955f, 0.75755f, -0.38171f, 0.63361f, 0.09493f, 0.50007f, 0.86076f, -0.56262f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.15525f, 0.44352f, -0.88271f, 0.19959f, -0.95984f, -0.14363f, -0.24099f, 1.81818f, -0.23365f, 0.88468f, 0.40342f, -0.68046f},
    {0.14726f, 0.34818f, -0.92579f, 0.31292f, -0.94550f, -0.22527f, -0.23512f, 1.87780f, -0.29040f, 0.90996f, 0.29603f, -0.64658f},
    {-0.32061f, -0.62132f, -0.71488f, 1.47084f, 0.34971f, 0.62376f, -0.69894f, 0.39054f, 0.88023f, -0.47412f, 0.01732f, 0.28658f},
    {-0.26487f, -0.43388f, -0.86109f, 1.26699f, 0.33820f, 0.79446f, -0.50432f, 0.16157f, 0.90297f, -0.42483f, -0.06368f, 0.23859f},
    {0.13393f, 0.42910f, -0.89327f, 0.23010f, -0.95837f, -0.17330f, -0.22693f, 1.84463f, -0.25216f, 0.88648f, 0.38804f, -0.66731f},
    {0.19152f, 0.34472f, -0.91896f, 0.29192f, -0.95325f, -0.15765f, -0.25779f, 1.82275f, -0.23373f, 0.92537f, 0.29842f, -0.69646f},
    {0.20512f, 0.41929f, -0.88438f, 0.20382f, -0.95711f, -0.10297f, -0.27081f, 1.78449f, -0.20459f, 0.90199f, 0.38019f, -0.70757f},
    {0.22640f, 0.43253f, -0.87273f, 0.17425f, -0.95595f, -0.07323f, -0.28428f, 1.75647f, -0.18686f, 0.89864f, 0.39690f, -0.71913f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kSaiga12kBasePlate[3] = {-0.0023f, -0.1198f, 0.4734f};
