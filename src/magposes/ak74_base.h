// Fitted by tools\magfit.cpp: y -0.209, slide 0.482, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -1.5 -0.5 1.0; index 1.4 -1.5 -0.5; middle 1.4 -0.5 -1.5; ring 6.4 5.0 -1.5; little 3.7 3.7 -1.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (-0.0002 -0.2090 0.4821); the plate leans 34.0 degrees (the tilt above); turned psi 30.0, tau 2.5, rho -3.75, the plate's middle moved 2.0 mm along the hand and 0.0 across from the hand's middle; the plate's middle 33.3 mm out from the hand's middle along the palm's normal, 2.0 mm from it in the palm's plane; the magazine's axis 5 degrees off the palm's normal; the forearm (0.87 -0.32 -0.39) on the frame (back: the player's side); above the plate (mm): the thumb's tip 56, index 37, middle 41, ring 46, little 26; each finger whole into the magazine at most (mm): thumb -1.5, index -1.5, middle -1.5, ring -1.5, little -1.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.0, the right 0.0 (the thumb and the index 0.0, 0.0).
inline constexpr float kAk74BaseHold[12] = {-0.73747f, -0.67469f, 0.03053f, 0.38112f, 0.60646f, -0.64163f, 0.46960f, 0.73762f, -0.29724f, 0.36483f, 0.88235f, -0.14219f};
inline constexpr float kAk74BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.93439f, 0.28844f, -0.20907f, -0.24188f, -0.33895f, 0.53918f, -0.77097f, 0.83838f, -0.10965f, 0.79125f, 0.60157f, -0.73912f},
    {-0.10476f, 0.04747f, -0.99336f, 0.77149f, -0.82067f, -0.56831f, 0.05938f, 2.10745f, -0.56172f, 0.82144f, 0.09850f, -0.37129f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.49880f, 0.52770f, -0.68756f, -0.13127f, -0.86671f, 0.30672f, -0.39336f, 1.33076f, 0.00332f, 0.79212f, 0.61035f, -0.77094f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.56320f, 0.55926f, -0.60831f, -0.22497f, -0.82499f, 0.42238f, -0.37548f, 1.17293f, 0.04695f, 0.71332f, 0.69927f, -0.73218f},
    {0.22730f, 0.37096f, -0.90040f, 0.23611f, -0.95261f, -0.10725f, -0.28467f, 1.77837f, -0.20217f, 0.92244f, 0.32900f, -0.72302f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.34118f, 0.53499f, -0.77290f, -0.02936f, -0.93611f, 0.11861f, -0.33112f, 1.54705f, -0.08547f, 0.83649f, 0.54128f, -0.74589f},
    {-0.09061f, 0.07143f, -0.99332f, 0.73815f, -0.83477f, -0.54938f, 0.03664f, 2.10136f, -0.54310f, 0.83251f, 0.10940f, -0.39637f},
    {0.92843f, 0.34749f, -0.13136f, -0.32439f, -0.33980f, 0.65146f, -0.67832f, 0.69103f, -0.15014f, 0.67441f, 0.72292f, -0.62347f},
    {0.91253f, 0.40899f, 0.00059f, -0.41504f, -0.35213f, 0.78640f, -0.50752f, 0.50782f, -0.20804f, 0.46293f, 0.86163f, -0.39000f},
    {0.36377f, 0.54151f, -0.75792f, -0.05353f, -0.92885f, 0.14966f, -0.33888f, 1.51232f, -0.07008f, 0.82727f, 0.55742f, -0.74962f},
    {0.20684f, 0.35629f, -0.91119f, 0.26628f, -0.95331f, -0.13606f, -0.26961f, 1.80483f, -0.22004f, 0.92441f, 0.31151f, -0.70995f},
    {0.34595f, 0.49094f, -0.79956f, 0.02504f, -0.93342f, 0.09366f, -0.34635f, 1.58225f, -0.09515f, 0.86615f, 0.49065f, -0.76114f},
    {0.32402f, 0.48219f, -0.81394f, 0.05105f, -0.93952f, 0.06307f, -0.33665f, 1.61510f, -0.11100f, 0.87379f, 0.47346f, -0.75504f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kAk74BasePlate[3] = {0.0000f, -0.1787f, 0.4670f};
inline constexpr float kAk74BasePlateAxis[3] = {0.00000f, 0.82904f, -0.55919f};
