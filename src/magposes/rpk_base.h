// Fitted by tools\magfit.cpp: y -0.203, slide 0.592, tilt 61, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -0.5 -0.5 1.0; index -0.5 -0.5 -0.5; middle 1.0 -0.5 -1.5; ring 4.0 3.0 -1.5; little 4.1 -0.5 -0.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (0.0069 -0.2027 0.5923); the plate leans 61.0 degrees (the tilt above); turned psi 30.0, tau -5.0, rho 11.25, the plate's middle moved 2.0 mm along the hand and -2.0 across from the hand's middle; the plate's middle 32.9 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 12 degrees off the palm's normal; the forearm (0.86 -0.39 -0.32) on the frame (back: the player's side); above the plate (mm): the thumb's tip 60, index 36, middle 35, ring 35, little 16; each finger whole into the magazine at most (mm): thumb -0.5, index -0.5, middle -1.5, ring -1.5, little -0.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.0, the right 0.0 (the thumb and the index 0.0, 0.0).
inline constexpr float kRpkBaseHold[12] = {-0.56865f, -0.59484f, 0.56816f, 0.08378f, 0.77829f, -0.16549f, 0.60570f, 0.70032f, -0.26627f, 0.78663f, 0.55706f, 0.03835f};
inline constexpr float kRpkBaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.83922f, -0.45376f, -0.29968f, 0.63640f, 0.18062f, 0.75241f, -0.63345f, 0.32626f, 0.51292f, 0.47748f, 0.71339f, -0.71766f},
    {-0.17680f, -0.10209f, -0.97894f, 0.96642f, -0.72123f, -0.66337f, 0.19943f, 2.11378f, -0.66976f, 0.74130f, 0.04366f, -0.21063f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.54146f, 0.53015f, -0.65250f, -0.16606f, -0.84029f, 0.36613f, -0.39982f, 1.25294f, 0.02693f, 0.76478f, 0.64373f, -0.76229f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.60537f, 0.55311f, -0.57236f, -0.25001f, -0.79311f, 0.47974f, -0.37526f, 1.09277f, 0.06702f, 0.68112f, 0.72910f, -0.71519f},
    {0.10837f, 0.27263f, -0.95600f, 0.42244f, -0.94358f, -0.27450f, -0.18524f, 1.92501f, -0.31292f, 0.92213f, 0.22750f, -0.63350f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.07896f, 0.39078f, -0.91709f, 0.31508f, -0.95180f, -0.24398f, -0.18591f, 1.89795f, -0.29640f, 0.88756f, 0.35268f, -0.62473f},
    {-0.06062f, 0.11824f, -0.99113f, 0.67097f, -0.86068f, -0.50908f, -0.00809f, 2.08379f, -0.50553f, 0.85256f, 0.13263f, -0.44438f},
    {0.86077f, -0.37119f, -0.34827f, 0.54824f, 0.16894f, 0.85380f, -0.49242f, 0.18327f, 0.48014f, 0.36502f, 0.79764f, -0.60071f},
    {0.88962f, -0.23385f, -0.39229f, 0.39054f, 0.13918f, 0.95692f, -0.25482f, 0.02911f, 0.43498f, 0.17209f, 0.88384f, -0.38240f},
    {0.27360f, 0.51014f, -0.81542f, 0.04798f, -0.95246f, 0.02557f, -0.30358f, 1.64740f, -0.13402f, 0.85971f, 0.49288f, -0.72886f},
    {0.08961f, 0.25397f, -0.96305f, 0.45478f, -0.93900f, -0.30082f, -0.16670f, 1.94485f, -0.33204f, 0.91924f, 0.21152f, -0.61502f},
    {0.25868f, 0.45093f, -0.85425f, 0.13356f, -0.95249f, -0.02814f, -0.30328f, 1.70935f, -0.16080f, 0.89212f, 0.42222f, -0.73077f},
    {0.11221f, 0.35046f, -0.92983f, 0.34556f, -0.95119f, -0.23285f, -0.20255f, 1.89444f, -0.28750f, 0.90717f, 0.30723f, -0.64010f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kRpkBasePlate[3] = {-0.0000f, -0.1861f, 0.5639f};
inline constexpr float kRpkBasePlateAxis[3] = {0.00000f, 0.48481f, -0.87462f};
