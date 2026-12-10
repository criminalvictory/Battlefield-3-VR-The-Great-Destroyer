// Fitted by tools\magfit.cpp: y -0.188, slide 0.484, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -1.5 -0.5 1.0; index -0.5 -1.5 -0.5; middle -0.5 1.0 -1.5; ring 7.0 5.0 -1.5; little 4.0 -0.5 -0.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (0.0048 -0.1876 0.4835); the plate leans 34.0 degrees (the tilt above); turned psi 25.0, tau -1.2, rho 3.75, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 32.1 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 4 degrees off the palm's normal; the forearm (0.91 -0.22 -0.36) on the frame (back: the player's side); above the plate (mm): the thumb's tip 45, index 40, middle 40, ring 42, little 20; each finger whole into the magazine at most (mm): thumb -1.5, index -1.5, middle -1.5, ring -1.5, little -0.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.0, the right 0.0 (the thumb and the index 0.0, 0.0).
inline constexpr float kAek971BaseHold[12] = {-0.63197f, -0.76981f, 0.08948f, 0.35237f, 0.68798f, -0.50410f, 0.52207f, 0.74772f, -0.35679f, 0.39150f, 0.84819f, -0.12801f};
inline constexpr float kAek971BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.99356f, 0.03773f, -0.10680f, -0.01484f, -0.09978f, 0.73776f, -0.66764f, 0.48473f, 0.05361f, 0.67400f, 0.73678f, -0.71534f},
    {-0.17680f, -0.10209f, -0.97894f, 0.96682f, -0.72123f, -0.66337f, 0.19943f, 2.11643f, -0.66976f, 0.74130f, 0.04366f, -0.21156f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.49880f, 0.52770f, -0.68756f, -0.13127f, -0.86671f, 0.30672f, -0.39336f, 1.33076f, 0.00332f, 0.79212f, 0.61035f, -0.77094f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.51999f, 0.56174f, -0.64347f, -0.19556f, -0.85382f, 0.36351f, -0.37263f, 1.25234f, 0.02458f, 0.74317f, 0.66865f, -0.74517f},
    {0.10837f, 0.27263f, -0.95600f, 0.42287f, -0.94358f, -0.27450f, -0.18524f, 1.92232f, -0.31292f, 0.92213f, 0.22750f, -0.63170f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.25123f, 0.50012f, -0.82871f, 0.07254f, -0.95609f, -0.00528f, -0.29303f, 1.68040f, -0.15093f, 0.86594f, 0.47683f, -0.72398f},
    {-0.11832f, 0.02319f, -0.99270f, 0.80490f, -0.80583f, -0.58639f, 0.08235f, 2.11350f, -0.58020f, 0.80970f, 0.08807f, -0.34612f},
    {0.99384f, 0.08498f, -0.07116f, -0.07626f, -0.10995f, 0.83677f, -0.53640f, 0.34624f, 0.01396f, 0.54092f, 0.84096f, -0.57771f},
    {0.98973f, 0.14284f, -0.00414f, -0.15401f, -0.13691f, 0.93957f, -0.31379f, 0.19443f, -0.04094f, 0.31114f, 0.94948f, -0.31847f},
    {0.31860f, 0.52758f, -0.78750f, -0.00701f, -0.94246f, 0.08756f, -0.32264f, 1.58300f, -0.10126f, 0.84498f, 0.52513f, -0.74425f},
    {0.16662f, 0.32484f, -0.93098f, 0.32759f, -0.95206f, -0.19267f, -0.23762f, 1.85589f, -0.25656f, 0.92594f, 0.27716f, -0.68195f},
    {0.21576f, 0.42603f, -0.87861f, 0.18943f, -0.95664f, -0.08809f, -0.27764f, 1.76988f, -0.19568f, 0.90041f, 0.38855f, -0.71270f},
    {0.23714f, 0.43887f, -0.86669f, 0.16014f, -0.95501f, -0.05822f, -0.29079f, 1.74138f, -0.17808f, 0.89666f, 0.40532f, -0.72378f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kAek971BasePlate[3] = {-0.0000f, -0.1610f, 0.4652f};
inline constexpr float kAek971BasePlateAxis[3] = {0.00000f, 0.82904f, -0.55919f};
