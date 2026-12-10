// Fitted by tools\magfit.cpp: y -0.146, slide 0.491, tilt 7, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 2.0 1.0 -1.5; index -0.5 -1.5 -0.5; middle 1.0 1.0 -0.5; ring 2.2 2.0 -1.5; little -0.5 -0.5 -1.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (-0.0015 -0.1463 0.4913); the plate leans 7.0 degrees (the tilt above); turned psi 20.0, tau 10.0, rho 0.00, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 28.9 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 10 degrees off the palm's normal; the forearm (0.93 -0.21 -0.31) on the frame (back: the player's side); above the plate (mm): the thumb's tip 65, index 48, middle 51, ring 55, little 43; each finger whole into the magazine at most (mm): thumb -1.5, index -1.5, middle -0.5, ring -1.5, little -1.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 47.4, ring 34.9, little 39.7 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.2, the right 0.0 (the thumb and the index 0.0, 0.0).
inline constexpr float kG3a3BaseHold[12] = {-0.72528f, -0.59904f, -0.33930f, 0.61500f, 0.51120f, -0.79871f, 0.31740f, 0.82599f, -0.46114f, 0.05676f, 0.88551f, -0.22046f};
inline constexpr float kG3a3BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39471f, -0.85035f, -0.34797f, 1.29643f, 0.50864f, 0.51763f, -0.68799f, 0.43550f, 0.76516f, 0.09456f, 0.63684f, -0.40486f},
    {0.39294f, 0.48871f, -0.77895f, -0.02685f, -0.91421f, 0.11636f, -0.38817f, 1.53759f, -0.09906f, 0.86465f, 0.49251f, -0.76925f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.54146f, 0.53015f, -0.65250f, -0.16606f, -0.84029f, 0.36613f, -0.39982f, 1.25294f, 0.02693f, 0.76478f, 0.64373f, -0.76229f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.60537f, 0.55311f, -0.57236f, -0.25001f, -0.79311f, 0.47974f, -0.37526f, 1.09277f, 0.06702f, 0.68112f, 0.72910f, -0.71519f},
    {0.35330f, 0.44298f, -0.82398f, 0.07058f, -0.92997f, 0.07060f, -0.36079f, 1.59425f, -0.10165f, 0.89375f, 0.43690f, -0.77443f},
    {0.52277f, 0.49283f, -0.69558f, -0.11206f, -0.85243f, 0.31076f, -0.42047f, 1.31140f, 0.00894f, 0.81274f, 0.58256f, -0.78951f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.47953f, 0.51152f, -0.71301f, -0.11526f, -0.87640f, 0.23803f, -0.41865f, 1.39383f, -0.04443f, 0.82564f, 0.56244f, -0.77476f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.38635f, 0.54713f, -0.74255f, -0.07301f, -0.92070f, 0.18065f, -0.34593f, 1.47471f, -0.05513f, 0.81732f, 0.57354f, -0.74809f},
    {0.37117f, 0.48082f, -0.79438f, -0.00217f, -0.92156f, 0.08588f, -0.37862f, 1.57148f, -0.11383f, 0.87260f, 0.47498f, -0.76473f},
    {0.43128f, -0.76702f, -0.47504f, 1.22095f, 0.50595f, 0.64156f, -0.57654f, 0.27127f, 0.74699f, 0.00830f, 0.66477f, -0.30880f},
    {0.48574f, -0.60294f, -0.63285f, 1.04645f, 0.48936f, 0.78749f, -0.37466f, 0.07086f, 0.72427f, -0.12771f, 0.67758f, -0.14856f},
    {0.45372f, 0.55856f, -0.69437f, -0.13762f, -0.89105f, 0.27297f, -0.36266f, 1.36496f, -0.01302f, 0.78326f, 0.62156f, -0.75009f},
    {0.37460f, 0.45219f, -0.80944f, 0.04462f, -0.92317f, 0.10073f, -0.37096f, 1.56154f, -0.08621f, 0.88622f, 0.45518f, -0.78049f},
    {0.38987f, 0.50585f, -0.76949f, -0.02234f, -0.91859f, 0.15492f, -0.36357f, 1.51198f, -0.06470f, 0.84860f, 0.52507f, -0.76706f},
    {0.41181f, 0.51199f, -0.75384f, -0.04599f, -0.90989f, 0.18551f, -0.37106f, 1.47699f, -0.05014f, 0.83872f, 0.54225f, -0.77007f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kG3a3BasePlate[3] = {-0.0000f, -0.1171f, 0.4870f};
inline constexpr float kG3a3BasePlateAxis[3] = {0.00000f, 0.99255f, -0.12187f};
