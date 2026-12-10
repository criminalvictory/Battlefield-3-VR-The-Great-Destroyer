// Fitted by tools\magfit.cpp: y -0.149, slide 0.452, tilt 6, yaw 0. Each part's gap to the magazine in mm: palm -2.5; thumb 2.2 1.0 -1.5; index -1.5 -1.5 -1.5; middle -1.5 -0.5 -0.5; ring 1.0 -0.5 -1.5; little 8.1 5.0 -0.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (0.0023 -0.1494 0.4515); the plate leans 6.0 degrees (the tilt above); turned psi 50.0, tau 2.5, rho 3.75, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 31.8 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 5 degrees off the palm's normal; the forearm (0.64 -0.12 -0.76) on the frame (back: the player's side); above the plate (mm): the thumb's tip 23, index 36, middle 39, ring 44, little 28; each finger whole into the magazine at most (mm): thumb -1.5, index -1.5, middle -1.5, ring -1.5, little -0.5; clear of the gun's shape (mm): palm 50.0, thumb 32.9, index 11.1, middle 6.9, ring -0.3, little 20.2 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.6, the right 0.0 (the thumb and the index 0.6, 0.0).
inline constexpr float kMk11BaseHold[12] = {-0.75168f, -0.65785f, 0.04698f, 0.41926f, 0.65669f, -0.75315f, -0.03897f, 1.00158f, 0.06102f, 0.00156f, 0.99814f, -0.24359f};
inline constexpr float kMk11BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.98955f, 0.07087f, 0.12554f, -0.09768f, 0.00477f, 0.85426f, -0.51982f, 0.27524f, -0.14408f, 0.51498f, 0.84500f, -0.46837f},
    {-0.04482f, 0.14104f, -0.98899f, 0.63736f, -0.87246f, -0.48776f, -0.03002f, 2.06982f, -0.48663f, 0.86151f, 0.14491f, -0.46593f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.73831f, 0.48856f, -0.46497f, -0.27511f, -0.66549f, 0.63979f, -0.38445f, 0.85416f, 0.10966f, 0.59327f, 0.79750f, -0.65838f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.75981f, 0.49264f, -0.42425f, -0.30421f, -0.63847f, 0.68849f, -0.34400f, 0.77253f, 0.12262f, 0.53225f, 0.83766f, -0.60916f},
    {0.14690f, 0.30808f, -0.93995f, 0.35937f, -0.95011f, -0.22039f, -0.22072f, 1.87789f, -0.27516f, 0.92548f, 0.26034f, -0.66511f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.43135f, 0.55567f, -0.71075f, -0.10778f, -0.90179f, 0.24235f, -0.35782f, 1.39943f, -0.02658f, 0.79530f, 0.60563f, -0.74151f},
    {0.04147f, 0.24787f, -0.96790f, 0.47010f, -0.91908f, -0.37049f, -0.13426f, 1.99945f, -0.39187f, 0.89515f, 0.21245f, -0.57274f},
    {0.99257f, 0.08520f, 0.08680f, -0.10463f, -0.03894f, 0.89870f, -0.43682f, 0.22554f, -0.11523f, 0.43020f, 0.89535f, -0.40248f},
    {0.97665f, 0.08610f, 0.19680f, -0.12261f, -0.05701f, 0.98719f, -0.14898f, 0.07064f, -0.20710f, 0.13428f, 0.96906f, -0.04333f},
    {0.49807f, 0.56160f, -0.66070f, -0.16676f, -0.86705f, 0.33359f, -0.37007f, 1.28660f, 0.01257f, 0.75718f, 0.65309f, -0.73736f},
    {0.20684f, 0.35629f, -0.91119f, 0.26628f, -0.95331f, -0.13606f, -0.26961f, 1.80483f, -0.22004f, 0.92441f, 0.31151f, -0.70995f},
    {0.34595f, 0.49094f, -0.79956f, 0.03615f, -0.93342f, 0.09366f, -0.34635f, 1.57625f, -0.09515f, 0.86615f, 0.49065f, -0.74859f},
    {0.28036f, 0.46218f, -0.84130f, 0.11633f, -0.94906f, 0.00213f, -0.31510f, 1.67237f, -0.14384f, 0.88679f, 0.43923f, -0.72726f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kMk11BasePlate[3] = {-0.0008f, -0.1173f, 0.4483f};
inline constexpr float kMk11BasePlateAxis[3] = {0.00000f, 0.99452f, -0.10453f};
