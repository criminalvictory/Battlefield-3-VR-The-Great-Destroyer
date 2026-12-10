// Fitted by tools\magfit.cpp: y -0.087, slide 0.488, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -2.5; thumb -1.5 5.0 1.7; index -0.5 -1.5 -0.5; middle 1.0 -0.5 -0.5; ring -1.5 -0.5 -0.5; little -2.5 1.0 -0.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0121 -0.0872 0.4876); the floor plate leans 34.0 degrees (the tilt above); turned a 2.5, g -5.0, roll -7.50, the plate's front corner moved 2.5 mm along the hand and 2.0 across; the magazine's axis 95 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 49, index 75, middle 50, ring 20, little 1; the fist 10 mm below it; the thumb's last part 110 degrees off the magazine's axis, its tip 97 mm behind the plate's front; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 43.4, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.5/-2.5/-2.5; thumb -2.5/-2.5/-2.5; index
// -10.1/-9.7/-9.7; middle -1.5/-1.5/-1.5; ring -2.2/-2.9/-2.9; little -2.7/-3.7/-3.7. The most any joint changed: 1.00 degrees (the little).
inline constexpr float kAek971BaseHold[12] = {-0.37028f, -0.04413f, 0.92787f, 0.08525f, 0.64862f, 0.70276f, 0.29226f, 1.00890f, -0.66497f, 0.71006f, -0.23159f, 0.38990f};
inline constexpr float kAek971BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.23102f, -0.92293f, -0.30785f, 1.66721f, 0.05650f, 0.30315f, -0.95123f, 0.94500f, 0.97128f, -0.23716f, -0.01787f, -0.01533f},
    {0.13717f, 0.33980f, -0.93044f, 0.32030f, -0.94418f, -0.23917f, -0.22655f, 1.88522f, -0.29951f, 0.90957f, 0.28803f, -0.64394f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.44459f, 0.51955f, -0.72966f, -0.08219f, -0.89527f, 0.23120f, -0.38087f, 1.42587f, -0.02918f, 0.82256f, 0.56792f, -0.77587f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.46437f, 0.55961f, -0.68643f, -0.15243f, -0.88562f, 0.28753f, -0.36470f, 1.35084f, -0.00673f, 0.77726f, 0.62915f, -0.75576f},
    {0.30015f, 0.41632f, -0.85825f, 0.13526f, -0.94325f, -0.00450f, -0.33206f, 1.67659f, -0.14209f, 0.90920f, 0.39135f, -0.75978f},
    {0.47017f, 0.48314f, -0.73858f, -0.06281f, -0.88229f, 0.23611f, -0.40721f, 1.40565f, -0.02234f, 0.84310f, 0.53729f, -0.79485f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.63442f, 0.51581f, -0.57570f, -0.23416f, -0.77216f, 0.45739f, -0.44109f, 1.10410f, 0.03580f, 0.72437f, 0.68849f, -0.73611f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.19541f, 0.47113f, -0.86015f, 0.14042f, -0.96114f, -0.08242f, -0.26350f, 1.76004f, -0.19502f, 0.87820f, 0.43672f, -0.70507f},
    {0.35947f, 0.47623f, -0.80249f, 0.01691f, -0.92516f, 0.06949f, -0.37317f, 1.58647f, -0.12193f, 0.87657f, 0.46557f, -0.75587f},
    {-0.19234f, -0.86403f, -0.46519f, 1.62554f, 0.06743f, 0.46128f, -0.88465f, 0.74854f, 0.97898f, -0.20153f, -0.03044f, -0.05482f},
    {-0.08688f, -0.58843f, -0.80383f, 1.34216f, 0.06302f, 0.80202f, -0.59392f, 0.30445f, 0.99419f, -0.10227f, -0.03258f, -0.17272f},
    {0.21741f, 0.48326f, -0.84806f, 0.11150f, -0.95984f, -0.05198f, -0.27570f, 1.73066f, -0.17731f, 0.87393f, 0.45255f, -0.71528f},
    {0.27913f, 0.40429f, -0.87100f, 0.16355f, -0.94702f, -0.03419f, -0.31935f, 1.70639f, -0.15888f, 0.91399f, 0.37334f, -0.75013f},
    {0.24787f, 0.44498f, -0.86055f, 0.14434f, -0.95387f, -0.04325f, -0.29711f, 1.72799f, -0.16942f, 0.89449f, 0.41374f, -0.73074f},
    {0.26948f, 0.45664f, -0.84786f, 0.11594f, -0.95089f, -0.01307f, -0.30927f, 1.69809f, -0.15229f, 0.88955f, 0.43070f, -0.74036f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kAek971BasePlate[3] = {-0.0000f, -0.1610f, 0.4652f};
