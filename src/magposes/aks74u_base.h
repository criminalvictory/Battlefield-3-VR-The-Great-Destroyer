// Fitted by tools\magfit.cpp: y -0.189, slide 0.477, tilt 34, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -0.5 -0.5 -0.5; index 1.4 -1.5 -0.5; middle -0.5 1.0 -1.5; ring 7.0 6.0 -0.5; little 5.4 2.2 -0.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (0.0035 -0.1887 0.4767); the plate leans 34.0 degrees (the tilt above); turned psi 30.0, tau -1.2, rho 3.75, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 32.2 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 4 degrees off the palm's normal; the forearm (0.87 -0.26 -0.43) on the frame (back: the player's side); above the plate (mm): the thumb's tip 55, index 39, middle 41, ring 42, little 19; each finger whole into the magazine at most (mm): thumb -0.5, index -1.5, middle -1.5, ring -0.5, little -0.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.3, the right 0.0 (the thumb and the index 0.3, 0.0).
inline constexpr float kAks74uBaseHold[12] = {-0.66062f, -0.73825f, 0.13627f, 0.33507f, 0.69852f, -0.53796f, 0.47189f, 0.76911f, -0.27507f, 0.40692f, 0.87106f, -0.13046f};
inline constexpr float kAks74uBaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.93889f, 0.30746f, -0.15475f, -0.27532f, -0.31727f, 0.59872f, -0.73543f, 0.75573f, -0.13346f, 0.73959f, 0.65968f, -0.68197f},
    {-0.15534f, -0.05132f, -0.98653f, 0.90331f, -0.75707f, -0.63534f, 0.15226f, 2.12073f, -0.63459f, 0.77053f, 0.05984f, -0.26694f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.49880f, 0.52770f, -0.68756f, -0.13127f, -0.86671f, 0.30672f, -0.39336f, 1.33076f, 0.00332f, 0.79212f, 0.61035f, -0.77094f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.56320f, 0.55926f, -0.60831f, -0.22497f, -0.82499f, 0.42238f, -0.37548f, 1.17293f, 0.04695f, 0.71332f, 0.69927f, -0.73218f},
    {0.14690f, 0.30808f, -0.93995f, 0.35902f, -0.95011f, -0.22039f, -0.22072f, 1.87916f, -0.27516f, 0.92548f, 0.26034f, -0.66608f},
    {0.48087f, 0.48554f, -0.73008f, -0.07323f, -0.87665f, 0.25128f, -0.41029f, 1.38683f, -0.01577f, 0.83732f, 0.54648f, -0.79430f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.29606f, 0.51930f, -0.80167f, 0.02048f, -0.94792f, 0.05653f, -0.31345f, 1.61509f, -0.11745f, 0.85272f, 0.50899f, -0.73650f},
    {-0.14363f, -0.02624f, -0.98928f, 0.87089f, -0.77402f, -0.61992f, 0.12881f, 2.12014f, -0.61666f, 0.78422f, 0.06873f, -0.29389f},
    {0.93106f, 0.35717f, -0.07450f, -0.34734f, -0.32098f, 0.70475f, -0.63268f, 0.61394f, -0.17347f, 0.61298f, 0.77081f, -0.55312f},
    {0.91286f, 0.40410f, 0.05812f, -0.42074f, -0.33758f, 0.82719f, -0.44921f, 0.44392f, -0.22960f, 0.39045f, 0.89153f, -0.30412f},
    {0.31860f, 0.52758f, -0.78750f, -0.00529f, -0.94246f, 0.08756f, -0.32264f, 1.58182f, -0.10126f, 0.84498f, 0.52513f, -0.74226f},
    {0.16662f, 0.32484f, -0.93098f, 0.32759f, -0.95206f, -0.19267f, -0.23762f, 1.85589f, -0.25656f, 0.92594f, 0.27716f, -0.68195f},
    {0.30215f, 0.47260f, -0.82786f, 0.07709f, -0.94473f, 0.03254f, -0.32622f, 1.64815f, -0.12723f, 0.88068f, 0.45631f, -0.74902f},
    {0.28036f, 0.46218f, -0.84130f, 0.10451f, -0.94906f, 0.00213f, -0.31510f, 1.67937f, -0.14384f, 0.88679f, 0.43923f, -0.74090f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kAks74uBasePlate[3] = {-0.0013f, -0.1618f, 0.4586f};
inline constexpr float kAks74uBasePlateAxis[3] = {0.00000f, 0.82904f, -0.55919f};
