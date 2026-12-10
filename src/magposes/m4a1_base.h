// Fitted by tools\magfit.cpp: y -0.224, slide 0.504, tilt 16, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -1.5 -0.5 1.4; index 13.2 3.2 2.0; middle 1.0 -0.5 -1.5; ring 4.9 1.0 -1.5; little 11.7 12.0 -1.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (-0.0012 -0.2243 0.5042); the plate leans 15.5 degrees (the tilt above); turned psi 45.0, tau 10.0, rho 7.50, the plate's middle moved 2.0 mm along the hand and -2.0 across from the hand's middle; the plate's middle 23.9 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 12 degrees off the palm's normal; the forearm (0.70 -0.35 -0.62) on the frame (back: the player's side); above the plate (mm): the thumb's tip 63, index 15, middle 55, ring 13, little 15; each finger whole into the magazine at most (mm): thumb -1.5, index 2.0, middle -1.5, ring -1.5, little -1.5; clear of the gun's shape (mm): palm 50.0, thumb 50.0, index 50.0, middle 50.0, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.4, the right 0.0 (the thumb and the index 0.4, 0.0).
inline constexpr float kM4a1BaseHold[12] = {-0.77719f, -0.60436f, 0.17528f, 0.31214f, 0.62894f, -0.73712f, 0.24714f, 0.80874f, -0.02016f, 0.30232f, 0.95299f, -0.20574f};
inline constexpr float kM4a1BaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.80289f, -0.59133f, -0.07539f, 0.76219f, 0.36968f, 0.59312f, -0.71523f, 0.42516f, 0.46765f, 0.54638f, 0.69481f, -0.76783f},
    {-0.24561f, -0.50807f, -0.82556f, 1.39515f, -0.36247f, -0.74173f, 0.56432f, 1.90233f, -0.89905f, 0.43784f, -0.00198f, 0.25048f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.54146f, 0.53015f, -0.65250f, -0.16606f, -0.84029f, 0.36613f, -0.39982f, 1.25294f, 0.02693f, 0.76478f, 0.64373f, -0.76229f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.64632f, 0.54331f, -0.53580f, -0.27054f, -0.75835f, 0.53529f, -0.37198f, 1.01226f, 0.08471f, 0.64674f, 0.75799f, -0.69428f},
    {-0.19391f, -0.66139f, -0.72454f, 1.51322f, -0.23538f, -0.68562f, 0.68886f, 1.72060f, -0.95236f, 0.30412f, -0.02274f, 0.44582f},
    {0.43852f, 0.47477f, -0.76308f, -0.03072f, -0.89772f, 0.19123f, -0.39691f, 1.46040f, -0.04252f, 0.85908f, 0.51007f, -0.79482f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.39294f, 0.48871f, -0.77895f, -0.02901f, -0.91421f, 0.11636f, -0.38817f, 1.53971f, -0.09906f, 0.86465f, 0.49251f, -0.77208f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {-0.08872f, -0.85744f, -0.50687f, 1.61013f, 0.19422f, -0.51400f, 0.83551f, 1.24600f, -0.97694f, -0.02431f, 0.21213f, 0.76131f},
    {-0.14363f, -0.02624f, -0.98928f, 0.87089f, -0.77402f, -0.61992f, 0.12881f, 2.12014f, -0.61666f, 0.78422f, 0.06873f, -0.29389f},
    {0.82414f, -0.54575f, -0.15145f, 0.72204f, 0.36513f, 0.71638f, -0.59454f, 0.26012f, 0.43297f, 0.43469f, 0.78967f, -0.65361f},
    {0.85606f, -0.45387f, -0.24730f, 0.62531f, 0.34544f, 0.85830f, -0.37946f, 0.06273f, 0.38448f, 0.23942f, 0.89154f, -0.43458f},
    {-0.17765f, 0.07295f, -0.98139f, 0.81470f, -0.79043f, -0.60464f, 0.09814f, 2.11918f, -0.58622f, 0.79315f, 0.16508f, -0.31314f},
    {-0.16612f, -0.15788f, -0.97339f, 1.03800f, -0.71882f, -0.65635f, 0.22913f, 2.09598f, -0.67505f, 0.73776f, -0.00446f, -0.17397f},
    {0.43370f, 0.51726f, -0.73780f, -0.06797f, -0.90034f, 0.21602f, -0.37779f, 1.44055f, -0.03603f, 0.82812f, 0.55939f, -0.77091f},
    {0.36791f, 0.49882f, -0.78474f, 0.00298f, -0.92644f, 0.12429f, -0.35533f, 1.54547f, -0.07971f, 0.85774f, 0.50786f, -0.76188f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kM4a1BasePlate[3] = {-0.0002f, -0.2005f, 0.4975f};
inline constexpr float kM4a1BasePlateAxis[3] = {0.00000f, 0.96363f, -0.26724f};
