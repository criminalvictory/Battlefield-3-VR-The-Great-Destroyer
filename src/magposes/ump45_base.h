// Fitted by tools\magfit.cpp: y -0.234, slide 0.487, tilt 10, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 1.0 -1.5 1.4; index 9.0 8.0 -0.5; middle -1.5 -1.5 -1.5; ring -1.5 2.0 -1.5; little 2.0 1.0 2.0.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (0.0029 -0.2343 0.4875); the plate leans 10.5 degrees (the tilt above); turned psi 40.0, tau 6.2, rho 7.50, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 26.4 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 10 degrees off the palm's normal; the forearm (0.76 -0.22 -0.61) on the frame (back: the player's side); above the plate (mm): the thumb's tip 63, index 15, middle 51, ring 50, little 8; each finger whole into the magazine at most (mm): thumb -1.5, index -0.5, middle -1.5, ring -1.5, little 1.0; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.3, the right 0.0 (the thumb and the index 0.3, 0.0).
inline constexpr float kUmp45BaseHold[12] = {-0.74244f, -0.66900f, 0.03492f, 0.36544f, 0.66118f, -0.72338f, 0.19892f, 0.82964f, -0.10782f, 0.17077f, 0.97939f, -0.23010f};
inline constexpr float kUmp45BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.49673f, -0.86230f, -0.09843f, 1.21111f, 0.47777f, 0.36636f, -0.79844f, 0.63927f, 0.72456f, 0.34959f, 0.59396f, -0.65652f},
    {-0.22196f, -0.64400f, -0.73212f, 1.50244f, -0.20963f, -0.70178f, 0.68086f, 1.74713f, -0.95225f, 0.30460f, 0.02077f, 0.41477f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.54146f, 0.53015f, -0.65250f, -0.16606f, -0.84029f, 0.36613f, -0.39982f, 1.25294f, 0.02693f, 0.76478f, 0.64373f, -0.76229f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.60537f, 0.55311f, -0.57236f, -0.25001f, -0.79311f, 0.47974f, -0.37526f, 1.09277f, 0.06702f, 0.68112f, 0.72910f, -0.71519f},
    {0.22730f, 0.37096f, -0.90040f, 0.23611f, -0.95261f, -0.10725f, -0.28467f, 1.77837f, -0.20217f, 0.92244f, 0.32900f, -0.72302f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {-0.15032f, -0.80046f, -0.58023f, 1.60431f, 0.09968f, -0.59617f, 0.79664f, 1.39759f, -0.98360f, 0.06191f, 0.16940f, 0.68492f},
    {-0.20392f, -0.17924f, -0.96244f, 1.06111f, -0.66288f, -0.69816f, 0.27047f, 2.10692f, -0.72042f, 0.69314f, 0.02355f, -0.12783f},
    {0.52803f, -0.81795f, -0.22833f, 1.18172f, 0.48276f, 0.51031f, -0.71170f, 0.45591f, 0.69866f, 0.26557f, 0.66433f, -0.57044f},
    {0.58963f, -0.67639f, -0.44139f, 1.04133f, 0.47362f, 0.73223f, -0.48940f, 0.16231f, 0.65423f, 0.07951f, 0.75210f, -0.36051f},
    {-0.15047f, 0.12164f, -0.98110f, 0.74550f, -0.82254f, -0.56594f, 0.05599f, 2.10817f, -0.54843f, 0.81543f, 0.18521f, -0.36556f},
    {0.20684f, 0.35629f, -0.91119f, 0.26628f, -0.95331f, -0.13606f, -0.26961f, 1.80483f, -0.22004f, 0.92441f, 0.31151f, -0.70995f},
    {0.38987f, 0.50585f, -0.76949f, -0.02234f, -0.91859f, 0.15492f, -0.36357f, 1.51198f, -0.06470f, 0.84860f, 0.52507f, -0.76706f},
    {0.32402f, 0.48219f, -0.81394f, 0.05341f, -0.93952f, 0.06307f, -0.33665f, 1.61274f, -0.11100f, 0.87379f, 0.47346f, -0.75184f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kUmp45BasePlate[3] = {0.0001f, -0.2084f, 0.4802f};
inline constexpr float kUmp45BasePlateAxis[3] = {0.00000f, 0.98325f, -0.18224f};
