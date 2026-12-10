// Fitted by tools\magfit.cpp: y -0.139, slide 0.526, tilt 16, yaw 0. Each part's gap to the magazine in mm: palm -2.5; thumb 1.4 2.0 -1.5; index 1.4 -1.5 -1.5; middle -0.5 -0.5 -0.5; ring -0.5 -1.5 -1.5; little -0.5 -1.5 -0.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0065 -0.1395 0.5259); the floor plate leans 15.5 degrees (the tilt above); turned a 2.5, g -7.5, roll -3.75, the plate's front corner moved -2.5 mm along the hand and 2.0 across; the magazine's axis 98 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 83, index 75, middle 49, ring 19, little 1; the fist 10 mm below it; the thumb's last part 85 degrees off the magazine's axis, its tip 94 mm behind the plate's front; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 41.0, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.9/-2.5/-2.5; thumb -2.5/-2.5/-2.5; index
// -9.4/-9.4/-9.4; middle -0.5/-0.5/-0.5; ring -1.5/-1.5/-1.5; little -1.5/-0.5/-1.5. The most any joint changed: 1.50 degrees (the little).
inline constexpr float kM4a1BaseHold[12] = {-0.41664f, -0.30737f, 0.85553f, 0.04691f, 0.60444f, 0.60927f, 0.51326f, 0.90910f, -0.67901f, 0.73096f, -0.06806f, 0.34917f};
inline constexpr float kM4a1BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {-0.62736f, -0.55863f, -0.54245f, 1.50768f, 0.54190f, 0.18704f, -0.81930f, 0.80877f, 0.55917f, -0.80799f, 0.18541f, 0.77067f},
    {0.27825f, 0.43744f, -0.85511f, 0.11451f, -0.94320f, -0.04382f, -0.32932f, 1.70710f, -0.18152f, 0.89817f, 0.40042f, -0.73158f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.44459f, 0.51955f, -0.72966f, -0.08219f, -0.89527f, 0.23120f, -0.38087f, 1.42587f, -0.02918f, 0.82256f, 0.56792f, -0.77587f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.46437f, 0.55961f, -0.68643f, -0.15243f, -0.88562f, 0.28753f, -0.36470f, 1.35084f, -0.00673f, 0.77726f, 0.62915f, -0.75576f},
    {0.34254f, 0.43800f, -0.83116f, 0.08010f, -0.93309f, 0.05536f, -0.35536f, 1.61556f, -0.10962f, 0.89726f, 0.42767f, -0.77708f},
    {0.47017f, 0.48314f, -0.73858f, -0.06281f, -0.88229f, 0.23611f, -0.40721f, 1.40565f, -0.02234f, 0.84310f, 0.53729f, -0.79485f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.57884f, 0.52007f, -0.62807f, -0.19711f, -0.81538f, 0.37839f, -0.43814f, 1.21267f, 0.00979f, 0.76572f, 0.64310f, -0.75690f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.19541f, 0.47113f, -0.86015f, 0.14042f, -0.96114f, -0.08242f, -0.26350f, 1.76004f, -0.19502f, 0.87820f, 0.43672f, -0.70507f},
    {0.29980f, 0.44891f, -0.84178f, 0.08671f, -0.93960f, -0.01380f, -0.34199f, 1.67664f, -0.16515f, 0.89346f, 0.41768f, -0.74038f},
    {-0.59554f, -0.47731f, -0.64606f, 1.43050f, 0.55344f, 0.33910f, -0.76066f, 0.62077f, 0.58219f, -0.81061f, 0.06224f, 0.79504f},
    {-0.53793f, -0.28063f, -0.79484f, 1.21600f, 0.55736f, 0.58896f, -0.58514f, 0.30011f, 0.63236f, -0.75782f, -0.16039f, 0.76160f},
    {0.21741f, 0.48326f, -0.84806f, 0.11150f, -0.95984f, -0.05198f, -0.27570f, 1.73066f, -0.17731f, 0.87393f, 0.45255f, -0.71528f},
    {0.23747f, 0.37792f, -0.89486f, 0.22133f, -0.95194f, -0.09292f, -0.29186f, 1.76437f, -0.19344f, 0.92116f, 0.33770f, -0.72890f},
    {0.29122f, 0.46748f, -0.83466f, 0.08878f, -0.94702f, 0.01727f, -0.32074f, 1.66621f, -0.13551f, 0.88383f, 0.44774f, -0.74792f},
    {0.31305f, 0.47749f, -0.82098f, 0.06170f, -0.94224f, 0.04775f, -0.33152f, 1.63457f, -0.11907f, 0.87734f, 0.46486f, -0.75554f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kM4a1BasePlate[3] = {-0.0002f, -0.2005f, 0.4975f};
