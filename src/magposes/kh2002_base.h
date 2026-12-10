// Fitted by tools\magfit.cpp: y -0.137, slide 0.157, tilt 6, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 1.0 1.4 -1.5; index -0.5 -0.5 -0.5; middle 1.0 -0.5 -1.5; ring 3.0 -0.5 -1.5; little 2.0 1.0 2.0.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (-0.0021 -0.1371 0.1569); the plate leans 5.5 degrees (the tilt above); turned psi 25.0, tau 10.0, rho -3.75, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 28.2 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 11 degrees off the palm's normal; the forearm (0.89 -0.21 -0.40) on the frame (back: the player's side); above the plate (mm): the thumb's tip 62, index 47, middle 51, ring 57, little 43; each finger whole into the magazine at most (mm): thumb -1.5, index -0.5, middle -1.5, ring -1.5, little 1.0; clear of the gun's shape (mm): palm 50.0, thumb 1.8, index 0.2, middle 0.5, ring 1.6, little 6.4 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.0, the right 0.0 (the thumb and the index 0.0, 0.0).
inline constexpr float kKh2002BaseHold[12] = {-0.76859f, -0.54562f, -0.33403f, 0.51302f, 0.50354f, -0.83801f, 0.21021f, 0.95119f, -0.39461f, -0.00663f, 0.91882f, 0.06115f};
inline constexpr float kKh2002BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.81756f, -0.53582f, -0.21094f, 0.72003f, 0.21151f, 0.62012f, -0.75545f, 0.47983f, 0.53559f, 0.57301f, 0.62032f, -0.81575f},
    {0.26297f, 0.42879f, -0.86429f, 0.12802f, -0.94523f, -0.06506f, -0.31987f, 1.73424f, -0.19338f, 0.90106f, 0.38819f, -0.73321f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.54146f, 0.53015f, -0.65250f, -0.16606f, -0.84029f, 0.36613f, -0.39982f, 1.25294f, 0.02693f, 0.76478f, 0.64373f, -0.76229f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.60537f, 0.55311f, -0.57236f, -0.25001f, -0.79311f, 0.47974f, -0.37526f, 1.09277f, 0.06702f, 0.68112f, 0.72910f, -0.71519f},
    {0.39593f, 0.46056f, -0.79444f, 0.01777f, -0.91552f, 0.13090f, -0.38038f, 1.52930f, -0.07120f, 0.87792f, 0.47348f, -0.78759f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.43135f, 0.55567f, -0.71075f, -0.11804f, -0.90179f, 0.24235f, -0.35782f, 1.40265f, -0.02658f, 0.79530f, 0.60563f, -0.75157f},
    {0.24163f, 0.41595f, -0.87670f, 0.15691f, -0.94730f, -0.09469f, -0.30602f, 1.76312f, -0.21030f, 0.90445f, 0.37115f, -0.72276f},
    {0.83994f, -0.46769f, -0.27525f, 0.65148f, 0.20707f, 0.74505f, -0.63404f, 0.31272f, 0.50161f, 0.47556f, 0.72265f, -0.71948f},
    {0.87161f, -0.34647f, -0.34677f, 0.51661f, 0.18741f, 0.88920f, -0.41738f, 0.11247f, 0.45296f, 0.29880f, 0.83997f, -0.52453f},
    {0.40888f, 0.55185f, -0.72682f, -0.09649f, -0.91168f, 0.21156f, -0.35225f, 1.43924f, -0.04062f, 0.80666f, 0.58962f, -0.75091f},
    {0.37460f, 0.45219f, -0.80944f, 0.04301f, -0.92317f, 0.10073f, -0.37096f, 1.56275f, -0.08621f, 0.88622f, 0.45518f, -0.78256f},
    {0.38987f, 0.50585f, -0.76949f, -0.02234f, -0.91859f, 0.15492f, -0.36357f, 1.51198f, -0.06470f, 0.84860f, 0.52507f, -0.76706f},
    {0.41181f, 0.51199f, -0.75384f, -0.04599f, -0.90989f, 0.18551f, -0.37106f, 1.47699f, -0.05014f, 0.83872f, 0.54225f, -0.77007f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kKh2002BasePlate[3] = {0.0000f, -0.1085f, 0.1550f};
inline constexpr float kKh2002BasePlateAxis[3] = {0.00000f, 0.99540f, -0.09585f};
