// Fitted by tools\magfit.cpp: y -0.185, slide 0.445, tilt 16, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 1.0 -0.5 -0.5; index 1.0 -1.5 -0.5; middle -1.5 -1.5 -1.5; ring 4.0 4.0 -1.5; little 10.0 8.0 -1.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (-0.0046 -0.1850 0.4446); the plate leans 15.5 degrees (the tilt above); turned psi 50.0, tau 6.2, rho -7.50, the plate's middle moved 2.0 mm along the hand and 0.0 across from the hand's middle; the plate's middle 33.5 mm out from the hand's middle along the palm's normal, 2.0 mm from it in the palm's plane; the magazine's axis 10 degrees off the palm's normal; the forearm (0.64 -0.31 -0.70) on the frame (back: the player's side); above the plate (mm): the thumb's tip 56, index 34, middle 42, ring 51, little 32; each finger whole into the magazine at most (mm): thumb -0.5, index -1.5, middle -1.5, ring -1.5, little -1.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.7, the right 0.0 (the thumb and the index 0.7, 0.0).
inline constexpr float kAsValBaseHold[12] = {-0.86256f, -0.50261f, 0.05812f, 0.41417f, 0.50563f, -0.86046f, 0.06291f, 0.91319f, 0.01839f, 0.08365f, 0.99633f, -0.22044f};
inline constexpr float kAsValBaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.96284f, 0.25600f, -0.08589f, -0.24359f, -0.20573f, 0.48946f, -0.84739f, 0.84303f, -0.17490f, 0.83359f, 0.52395f, -0.73916f},
    {-0.04482f, 0.14104f, -0.98899f, 0.63736f, -0.87246f, -0.48776f, -0.03002f, 2.06982f, -0.48663f, 0.86151f, 0.14491f, -0.46593f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.66365f, 0.51587f, -0.54171f, -0.24496f, -0.74331f, 0.53610f, -0.40012f, 1.01406f, 0.08400f, 0.66819f, 0.73923f, -0.71173f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.72373f, 0.51301f, -0.46157f, -0.29770f, -0.68084f, 0.63992f, -0.35631f, 0.85175f, 0.11258f, 0.57212f, 0.81240f, -0.64114f},
    {0.31085f, 0.42211f, -0.85158f, 0.12171f, -0.94100f, 0.01061f, -0.33823f, 1.66054f, -0.13374f, 0.90648f, 0.40051f, -0.76348f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.25123f, 0.50012f, -0.82871f, 0.08397f, -0.95609f, -0.00528f, -0.29303f, 1.67487f, -0.15093f, 0.86594f, 0.47683f, -0.71186f},
    {0.04147f, 0.24787f, -0.96790f, 0.47010f, -0.91908f, -0.37049f, -0.13426f, 1.99945f, -0.39187f, 0.89515f, 0.21245f, -0.57274f},
    {0.95520f, 0.29555f, -0.01465f, -0.30216f, -0.20328f, 0.61940f, -0.75828f, 0.67564f, -0.21503f, 0.72730f, 0.65174f, -0.63696f},
    {0.93832f, 0.33046f, 0.10160f, -0.35909f, -0.21167f, 0.78146f, -0.58693f, 0.46005f, -0.27336f, 0.52923f, 0.80322f, -0.42115f},
    {0.40888f, 0.55185f, -0.72682f, -0.09050f, -0.91168f, 0.21156f, -0.35225f, 1.43731f, -0.04062f, 0.80666f, 0.58962f, -0.74500f},
    {0.28976f, 0.41048f, -0.86461f, 0.14968f, -0.94522f, -0.01917f, -0.32587f, 1.69079f, -0.15034f, 0.91167f, 0.38244f, -0.75434f},
    {0.38987f, 0.50585f, -0.76949f, -0.01690f, -0.91859f, 0.15492f, -0.36357f, 1.50869f, -0.06470f, 0.84860f, 0.52507f, -0.76075f},
    {0.32402f, 0.48219f, -0.81394f, 0.05884f, -0.93952f, 0.06307f, -0.33665f, 1.60945f, -0.11100f, 0.87379f, 0.47346f, -0.74553f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kAsValBasePlate[3] = {0.0002f, -0.1517f, 0.4394f};
inline constexpr float kAsValBasePlateAxis[3] = {0.00000f, 0.96363f, -0.26724f};
