// Fitted by tools\magfit.cpp: y -0.173, slide 0.453, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -1.5 1.0 1.4; index 3.7 -1.5 -1.5; middle 1.4 1.0 -0.5; ring 6.6 4.0 -1.5; little 3.0 2.2 -1.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (0.0010 -0.1732 0.4528); the plate leans 34.0 degrees (the tilt above); turned psi 25.0, tau 2.5, rho -3.75, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 33.4 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 5 degrees off the palm's normal; the forearm (0.91 -0.27 -0.33) on the frame (back: the player's side); above the plate (mm): the thumb's tip 56, index 37, middle 41, ring 47, little 35; each finger whole into the magazine at most (mm): thumb -1.5, index -1.5, middle -0.5, ring -1.5, little -1.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.4, the right 0.0 (the thumb and the index 0.4, 0.0).
inline constexpr float kAn94BaseHold[12] = {-0.70398f, -0.70989f, -0.02165f, 0.42459f, 0.60149f, -0.61214f, 0.51332f, 0.75897f, -0.37765f, 0.34835f, 0.85793f, -0.12076f};
inline constexpr float kAn94BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.89155f, 0.39385f, -0.22362f, -0.33407f, -0.41143f, 0.49786f, -0.76344f, 0.91743f, -0.18935f, 0.77266f, 0.60592f, -0.68092f},
    {0.13794f, 0.34045f, -0.93009f, 0.30849f, -0.94429f, -0.23812f, -0.22720f, 1.89454f, -0.29882f, 0.90961f, 0.28863f, -0.65830f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.49880f, 0.52770f, -0.68756f, -0.13127f, -0.86671f, 0.30672f, -0.39336f, 1.33076f, 0.00332f, 0.79212f, 0.61035f, -0.77094f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.56320f, 0.55926f, -0.60831f, -0.22497f, -0.82499f, 0.42238f, -0.37548f, 1.17293f, 0.04695f, 0.71332f, 0.69927f, -0.73218f},
    {0.22730f, 0.37096f, -0.90040f, 0.23654f, -0.95261f, -0.10725f, -0.28467f, 1.77716f, -0.20217f, 0.92244f, 0.32900f, -0.72200f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.29606f, 0.51930f, -0.80167f, 0.01963f, -0.94792f, 0.05653f, -0.31345f, 1.61593f, -0.11745f, 0.85272f, 0.50899f, -0.73761f},
    {0.15819f, 0.35699f, -0.92061f, 0.27706f, -0.94668f, -0.21019f, -0.24418f, 1.87080f, -0.28067f, 0.91015f, 0.30471f, -0.67334f},
    {0.88235f, 0.45251f, -0.12914f, -0.41903f, -0.41097f, 0.60732f, -0.67989f, 0.77496f, -0.22923f, 0.65298f, 0.72185f, -0.56100f},
    {0.86094f, 0.50797f, 0.02705f, -0.50569f, -0.42079f, 0.74106f, -0.52321f, 0.59502f, -0.28582f, 0.43908f, 0.85177f, -0.32350f},
    {0.27360f, 0.51014f, -0.81542f, 0.04616f, -0.95246f, 0.02557f, -0.30358f, 1.64841f, -0.13402f, 0.85971f, 0.49288f, -0.73085f},
    {0.24796f, 0.38489f, -0.88903f, 0.20687f, -0.95103f, -0.07814f, -0.29907f, 1.74971f, -0.18458f, 0.91965f, 0.34666f, -0.73411f},
    {0.34595f, 0.49094f, -0.79956f, 0.02504f, -0.93342f, 0.09366f, -0.34635f, 1.58225f, -0.09515f, 0.86615f, 0.49065f, -0.76114f},
    {0.32402f, 0.48219f, -0.81394f, 0.05105f, -0.93952f, 0.06307f, -0.33665f, 1.61510f, -0.11100f, 0.87379f, 0.47346f, -0.75504f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kAn94BasePlate[3] = {0.0000f, -0.1436f, 0.4361f};
inline constexpr float kAn94BasePlateAxis[3] = {0.00000f, 0.82904f, -0.55919f};
