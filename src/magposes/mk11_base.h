// Fitted by tools\magfit.cpp: y -0.073, slide 0.518, tilt 6, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb 3.0 2.0 3.0; index 7.8 4.0 4.0; middle 5.7 -0.5 -1.5; ring -0.5 -0.5 -0.5; little -2.5 -0.5 -1.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0182 -0.0728 0.5183); the floor plate leans 6.0 degrees (the tilt above); turned a -2.5, g 12.5, roll -15.00, the plate's front corner moved 7.5 mm along the hand and -2.0 across; the magazine's axis 77 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 47, index 81, middle 48, ring 29, little 5; the fist 20 mm below it; the thumb's last part 112 degrees off the magazine's axis, its tip 94 mm behind the plate's front; clear of the gun's shape (mm): palm 17.8, thumb -1.0, index -0.6, middle 3.9, ring 18.1, little 48.1 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -2.5/-2.5/-2.5; thumb -4.6/-3.8/-3.8; index
// -4.7/-3.5/-3.4; middle -1.5/-1.5/-1.5; ring -0.5/-0.5/-0.5; little -3.5/-3.5/-3.5. The most any joint changed: 3.75 degrees (the little).
inline constexpr float kMk11BaseHold[12] = {-0.27020f, -0.71037f, 0.64990f, 0.15331f, 0.72074f, 0.29831f, 0.62573f, 0.78227f, -0.63837f, 0.63748f, 0.43139f, 0.04146f};
inline constexpr float kMk11BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.73918f, -0.61384f, -0.27715f, 0.85629f, -0.43229f, -0.11685f, -0.89413f, 1.62740f, 0.51647f, 0.78073f, -0.35172f, -0.84897f},
    {-0.03530f, 0.15421f, -0.98741f, 0.63697f, -0.87900f, -0.47490f, -0.04274f, 2.05195f, -0.47550f, 0.86643f, 0.15233f, -0.45773f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.61397f, 0.52576f, -0.58874f, -0.21685f, -0.78683f, 0.46702f, -0.40349f, 1.11425f, 0.06284f, 0.71095f, 0.70042f, -0.73723f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.59447f, 0.55506f, -0.58182f, -0.24390f, -0.80173f, 0.46491f, -0.37562f, 1.11377f, 0.06201f, 0.68974f, 0.72139f, -0.72001f},
    {0.06205f, 0.22475f, -0.97244f, 0.51157f, -0.93048f, -0.33946f, -0.13782f, 1.96394f, -0.36106f, 0.91338f, 0.18807f, -0.57437f},
    {0.63392f, 0.49464f, -0.59454f, -0.19827f, -0.77064f, 0.46890f, -0.43156f, 1.09766f, 0.06532f, 0.73174f, 0.67844f, -0.75473f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.82824f, 0.43220f, -0.35668f, -0.29675f, -0.55252f, 0.73609f, -0.39103f, 0.67140f, 0.09355f, 0.52092f, 0.84846f, -0.58180f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.02844f, 0.34641f, -0.93765f, 0.39618f, -0.93822f, -0.31438f, -0.14460f, 1.95315f, -0.34486f, 0.88383f, 0.31607f, -0.58325f},
    {0.21178f, 0.39648f, -0.89328f, 0.21651f, -0.94872f, -0.13610f, -0.28533f, 1.79662f, -0.23470f, 0.90789f, 0.34734f, -0.68873f},
    {0.76578f, -0.53570f, -0.35581f, 0.77850f, -0.40785f, 0.02324f, -0.91275f, 1.46678f, 0.49723f, 0.84409f, -0.20068f, -0.94919f},
    {0.80267f, -0.39615f, -0.44584f, 0.62477f, -0.38220f, 0.23220f, -0.89443f, 1.21657f, 0.45786f, 0.88834f, 0.03498f, -1.03242f},
    {0.26190f, 0.50501f, -0.82242f, 0.06143f, -0.95448f, 0.00943f, -0.29816f, 1.66453f, -0.14280f, 0.86305f, 0.48450f, -0.72576f},
    {0.23747f, 0.37792f, -0.89486f, 0.22827f, -0.95194f, -0.09292f, -0.29186f, 1.76040f, -0.19344f, 0.92116f, 0.33770f, -0.72063f},
    {-0.25418f, -0.33769f, -0.90629f, 1.27995f, -0.51123f, -0.74854f, 0.42230f, 2.02486f, -0.82099f, 0.57067f, 0.01762f, 0.09936f},
    {-0.05633f, -0.87809f, -0.47516f, 1.60845f, 0.16291f, -0.47762f, 0.86334f, 1.22324f, -0.98503f, -0.02876f, 0.16994f, 0.77961f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kMk11BasePlate[3] = {-0.0008f, -0.1173f, 0.4483f};
