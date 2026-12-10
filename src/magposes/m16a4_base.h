// Fitted by tools\magfit.cpp: y -0.235, slide 0.491, tilt 16, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 1.0 -1.5 -1.5; index 13.0 1.4 -1.5; middle 2.0 -0.5 -1.5; ring 2.0 -1.5 -0.5; little 8.6 1.0 -0.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (-0.0033 -0.2346 0.4905); the plate leans 16.5 degrees (the tilt above); turned psi 25.0, tau 10.0, rho -3.75, the plate's middle moved 2.0 mm along the hand and 0.0 across from the hand's middle; the plate's middle 25.7 mm out from the hand's middle along the palm's normal, 2.0 mm from it in the palm's plane; the magazine's axis 11 degrees off the palm's normal; the forearm (0.89 -0.28 -0.35) on the frame (back: the player's side); above the plate (mm): the thumb's tip 60, index 49, middle 54, ring 13, little 16; each finger whole into the magazine at most (mm): thumb -1.5, index -1.5, middle -1.5, ring -1.5, little -0.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.0, the right 0.0 (the thumb and the index 0.0, 0.0).
inline constexpr float kM16a4BaseHold[12] = {-0.76859f, -0.59933f, -0.22378f, 0.50366f, 0.50354f, -0.78250f, 0.36625f, 0.73640f, -0.39461f, 0.16881f, 0.90321f, -0.19772f};
inline constexpr float kM16a4BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.97420f, 0.18420f, -0.13037f, -0.16176f, -0.21888f, 0.63074f, -0.74448f, 0.67463f, -0.05490f, 0.75381f, 0.65478f, -0.73472f},
    {-0.24561f, -0.50807f, -0.82556f, 1.39653f, -0.36247f, -0.74173f, 0.56432f, 1.90627f, -0.89905f, 0.43784f, -0.00198f, 0.24976f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.54146f, 0.53015f, -0.65250f, -0.16606f, -0.84029f, 0.36613f, -0.39982f, 1.25294f, 0.02693f, 0.76478f, 0.64373f, -0.76229f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.60537f, 0.55311f, -0.57236f, -0.25001f, -0.79311f, 0.47974f, -0.37526f, 1.09277f, 0.06702f, 0.68112f, 0.72910f, -0.71519f},
    {-0.17977f, -0.70131f, -0.68981f, 1.53801f, -0.18477f, -0.66469f, 0.72392f, 1.66123f, -0.96620f, 0.25759f, -0.01009f, 0.49894f},
    {0.43852f, 0.47477f, -0.76308f, -0.03072f, -0.89772f, 0.19123f, -0.39691f, 1.46040f, -0.04252f, 0.85908f, 0.51007f, -0.79482f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.29606f, 0.51930f, -0.80167f, 0.02525f, -0.94792f, 0.05653f, -0.31345f, 1.61212f, -0.11745f, 0.85272f, 0.50899f, -0.73114f},
    {-0.20392f, -0.17924f, -0.96244f, 1.06111f, -0.66288f, -0.69816f, 0.27047f, 2.10692f, -0.72042f, 0.69314f, 0.02355f, -0.12783f},
    {0.97001f, 0.23267f, -0.07025f, -0.22886f, -0.22356f, 0.74077f, -0.63346f, 0.52673f, -0.09535f, 0.63017f, 0.77058f, -0.61014f},
    {0.95815f, 0.28436f, 0.03272f, -0.30400f, -0.24221f, 0.86639f, -0.43668f, 0.35116f, -0.15252f, 0.41048f, 0.89902f, -0.36555f},
    {0.45372f, 0.55856f, -0.69437f, -0.13762f, -0.89105f, 0.27297f, -0.36266f, 1.36496f, -0.01302f, 0.78326f, 0.62156f, -0.75009f},
    {-0.18253f, -0.20859f, -0.96082f, 1.09786f, -0.68037f, -0.67867f, 0.27659f, 2.08555f, -0.70977f, 0.70420f, -0.01805f, -0.11515f},
    {0.43370f, 0.51726f, -0.73780f, -0.06797f, -0.90034f, 0.21602f, -0.37779f, 1.44055f, -0.03603f, 0.82812f, 0.55939f, -0.77091f},
    {0.45551f, 0.52163f, -0.72140f, -0.08991f, -0.88995f, 0.24642f, -0.38376f, 1.40435f, -0.02241f, 0.81681f, 0.57647f, -0.77184f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kM16a4BasePlate[3] = {-0.0008f, -0.2089f, 0.4857f};
inline constexpr float kM16a4BasePlateAxis[3] = {0.00000f, 0.95882f, -0.28402f};
