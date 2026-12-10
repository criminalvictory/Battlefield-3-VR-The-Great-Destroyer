// Fitted by tools\magfit.cpp: y -0.068, slide 0.548, tilt 7, yaw 0. Each part's gap to the magazine in mm: palm -1.5; thumb -1.5 4.0 -0.5; index 1.0 -1.5 -0.5; middle -1.5 -1.5 -0.5; ring 1.0 1.0 -2.5; little -1.5 -2.5 -0.5.
// The magazine by its base in the fist (magfit base): the hand's middle on the frame at (0.0234 -0.0682 0.5484); the floor plate leans 7.0 degrees (the tilt above); turned a 2.5, g 2.5, roll -18.75, the plate's front corner moved 7.5 mm along the hand and -2.0 across; the magazine's axis 88 degrees off the palm's normal (90: in the palm's plane); above the plate (mm): the thumb's tip 81, index 77, middle 52, ring 22, little 2; the fist 17 mm below it; the thumb's last part 96 degrees off the magazine's axis, its tip 99 mm behind the plate's front; clear of the gun's shape (mm): palm 50.0, thumb 3.0, index 25.2, middle 50.0, ring 50.0, little 50.0 (give 1.0).
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part, the gun's shape, either
// hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or
// off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in),
// each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm -1.5/-1.5/-1.5; thumb -1.5/-2.5/-1.5; index
// -7.5/-7.6/-7.6; middle -1.5/-1.5/-1.5; ring -2.5/-2.5/-2.5; little -1.5/-4.5/-2.5. The most any joint changed: 4.00 degrees (the little).
inline constexpr float kG3a3BaseHold[12] = {-0.24311f, -0.54721f, 0.80091f, 0.06614f, 0.77572f, 0.38605f, 0.49923f, 0.83237f, -0.58238f, 0.74265f, 0.33063f, 0.08994f};
inline constexpr float kG3a3BaseFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.42288f, -0.71583f, -0.55559f, 1.17284f, -0.32323f, 0.45363f, -0.83047f, 0.94228f, 0.84655f, 0.53079f, -0.03953f, -0.78843f},
    {0.19049f, 0.35107f, -0.91677f, 0.27941f, -0.92110f, -0.25910f, -0.29061f, 1.90654f, -0.33956f, 0.89978f, 0.27402f, -0.60672f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.57290f, 0.52962f, -0.62553f, -0.18942f, -0.81849f, 0.40989f, -0.40259f, 1.19385f, 0.04318f, 0.74262f, 0.66832f, -0.75309f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.60610f, 0.54462f, -0.57969f, -0.23926f, -0.79363f, 0.46265f, -0.39510f, 1.11676f, 0.05302f, 0.69951f, 0.71264f, -0.72368f},
    {0.06205f, 0.22475f, -0.97244f, 0.51115f, -0.93048f, -0.33946f, -0.13782f, 1.96517f, -0.36106f, 0.91338f, 0.18807f, -0.57538f},
    {0.63392f, 0.49464f, -0.59454f, -0.19827f, -0.77064f, 0.46890f, -0.43156f, 1.09766f, 0.06532f, 0.73174f, 0.67844f, -0.75473f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.75966f, 0.45873f, -0.46096f, -0.26614f, -0.64892f, 0.58111f, -0.49113f, 0.91147f, 0.04258f, 0.67220f, 0.73914f, -0.69387f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.08404f, 0.38139f, -0.92059f, 0.32249f, -0.94360f, -0.26646f, -0.19652f, 1.92116f, -0.32025f, 0.88518f, 0.33750f, -0.60703f},
    {0.33639f, 0.44013f, -0.83254f, 0.08072f, -0.91642f, -0.05060f, -0.39702f, 1.71127f, -0.21686f, 0.89650f, 0.38635f, -0.70200f},
    {0.45949f, -0.59852f, -0.65618f, 1.05304f, -0.31983f, 0.57772f, -0.75092f, 0.78337f, 0.82857f, 0.55492f, 0.07405f, -0.83631f},
    {0.55446f, -0.16500f, -0.81565f, 0.55796f, -0.34535f, 0.84612f, -0.40591f, 0.41825f, 0.75713f, 0.50675f, 0.41218f, -0.82363f},
    {0.23264f, 0.47965f, -0.84606f, 0.11192f, -0.95370f, -0.05798f, -0.29511f, 1.73505f, -0.19060f, 0.87554f, 0.44396f, -0.70192f},
    {0.19657f, 0.34859f, -0.91643f, 0.28818f, -0.95333f, -0.15054f, -0.26174f, 1.81451f, -0.22919f, 0.92511f, 0.30274f, -0.69548f},
    {0.24787f, 0.44498f, -0.86055f, 0.14899f, -0.95387f, -0.04325f, -0.29711f, 1.72353f, -0.16942f, 0.89449f, 0.41374f, -0.72453f},
    {0.10222f, 0.34190f, -0.93416f, 0.36270f, -0.94939f, -0.24685f, -0.19423f, 1.90500f, -0.29698f, 0.90674f, 0.29937f, -0.63060f},
};
// The floor plate's middle on the frame (the magazine seated): handmag's Gun::basePlate.
inline constexpr float kG3a3BasePlate[3] = {-0.0000f, -0.1171f, 0.4870f};
