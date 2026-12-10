// Fitted by tools\magfit.cpp: y -0.153, slide 0.479, tilt 16, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 1.0 -1.5 1.0; index 1.0 -1.5 -0.5; middle 1.0 -1.5 -1.5; ring 4.2 3.0 -1.5; little 2.0 3.0 -1.5.
// The magazine standing on the palm by its floor plate (magfit base, 2026-12-09 evening): the hand's middle on the frame at (-0.0045 -0.1533 0.4793); the plate leans 16.0 degrees (the tilt above); turned psi 30.0, tau 6.2, rho -7.50, the plate's middle moved 2.0 mm along the hand and 2.0 across from the hand's middle; the plate's middle 33.5 mm out from the hand's middle along the palm's normal, 2.8 mm from it in the palm's plane; the magazine's axis 10 degrees off the palm's normal; the forearm (0.86 -0.24 -0.45) on the frame (back: the player's side); above the plate (mm): the thumb's tip 53, index 36, middle 43, ring 50, little 41; each finger whole into the magazine at most (mm): thumb -1.5, index -1.5, middle -1.5, ring -1.5, little -1.5; clear of the gun's shape (mm): palm 50.0, thumb 49.9, index 50.0, middle 49.7, ring 50.0, little 50.0 (give 1.0); the fingers into each other beyond the glove as made at most (mm, magbase::FingersInto): the left hand 0.0, the right 0.0 (the thumb and the index 0.0, 0.0).
inline constexpr float kSaiga12kBaseHold[12] = {-0.78376f, -0.58210f, -0.21654f, 0.54803f, 0.53305f, -0.80939f, 0.24646f, 0.85822f, -0.31873f, 0.07774f, 0.94465f, -0.23534f};
inline constexpr float kSaiga12kBaseFingers[handpose::kBones][12] = {
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.97568f, 0.03565f, -0.21629f, 0.01773f, -0.19474f, 0.59393f, -0.78059f, 0.71198f, 0.10063f, 0.80373f, 0.58643f, -0.85078f},
    {0.30602f, 0.45208f, -0.83784f, 0.07387f, -0.93840f, -0.00512f, -0.34551f, 1.67145f, -0.16049f, 0.89196f, 0.42266f, -0.74866f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.54146f, 0.53015f, -0.65250f, -0.16606f, -0.84029f, 0.36613f, -0.39982f, 1.25294f, 0.02693f, 0.76478f, 0.64373f, -0.76229f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.64632f, 0.54331f, -0.53580f, -0.27054f, -0.75835f, 0.53529f, -0.37198f, 1.01226f, 0.08471f, 0.64674f, 0.75799f, -0.69428f},
    {0.31085f, 0.42211f, -0.85158f, 0.12331f, -0.94100f, 0.01061f, -0.33823f, 1.65933f, -0.13374f, 0.90648f, 0.40051f, -0.76141f},
    {0.52277f, 0.49283f, -0.69558f, -0.11206f, -0.85243f, 0.31076f, -0.42047f, 1.31140f, 0.00894f, 0.81274f, 0.58256f, -0.78951f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.43638f, 0.50188f, -0.74678f, -0.07395f, -0.89697f, 0.17732f, -0.40497f, 1.46788f, -0.07083f, 0.84657f, 0.52755f, -0.77548f},
    {1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 1.00000f, 0.00000f},
    {0.25123f, 0.50012f, -0.82871f, 0.07892f, -0.95609f, -0.00528f, -0.29303f, 1.67663f, -0.15093f, 0.86594f, 0.47683f, -0.71690f},
    {0.28444f, 0.44083f, -0.85133f, 0.10149f, -0.94226f, -0.03519f, -0.33304f, 1.70215f, -0.17677f, 0.89690f, 0.40537f, -0.74015f},
    {0.97850f, 0.10092f, -0.17988f, -0.06490f, -0.19738f, 0.71134f, -0.67456f, 0.55632f, 0.05988f, 0.69556f, 0.71597f, -0.74668f},
    {0.97556f, 0.20291f, -0.08434f, -0.19895f, -0.21934f, 0.87587f, -0.42981f, 0.32809f, -0.01334f, 0.43781f, 0.89897f, -0.46398f},
    {0.36377f, 0.54151f, -0.75792f, -0.04979f, -0.92885f, 0.14966f, -0.33888f, 1.51049f, -0.07008f, 0.82727f, 0.55742f, -0.74564f},
    {0.28976f, 0.41048f, -0.86461f, 0.15129f, -0.94522f, -0.01917f, -0.32587f, 1.68958f, -0.15034f, 0.91167f, 0.38244f, -0.75227f},
    {0.38987f, 0.50585f, -0.76949f, -0.02234f, -0.91859f, 0.15492f, -0.36357f, 1.51198f, -0.06470f, 0.84860f, 0.52507f, -0.76706f},
    {0.41181f, 0.51199f, -0.75384f, -0.04599f, -0.90989f, 0.18551f, -0.37106f, 1.47699f, -0.05014f, 0.83872f, 0.54225f, -0.77007f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate. And the magazine's axis there (up it).
inline constexpr float kSaiga12kBasePlate[3] = {-0.0023f, -0.1198f, 0.4734f};
inline constexpr float kSaiga12kBasePlateAxis[3] = {0.00000f, 0.96126f, -0.27564f};
