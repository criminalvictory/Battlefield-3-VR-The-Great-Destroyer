// The M4A1's two fingers on its T handle (m4a1_lever.h: the M416's own pull, the user's), moved to the Mk11's: the same handle, 2 mm higher and 18 mm further back on this frame
// (its ears at y 0.046 to 0.0565, z 0.269 to 0.280, from the mesh; the M4A1's at y 0.045 to 0.053, z 0.286 to 0.298). The fingers as fitted there; the hold that one with the handle's
// place taken off (tools\magfit.cpp's leverfrom does the same). The Mk11's own reloads never pull the handle (the hand goes to the bolt catch), so there is no hand of the game's on it.
// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\magfit.cpp refit (on its part and the gun's others,
// the gun's shape, either hand), from this table as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger
// that went further in or off what it touched bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as
// goes to no further in), each that touched touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm 50.0/50.0/50.0; thumb
// 14.1/11.6/11.6; index -3.3/-6.6/-3.4; middle -1.0/-1.7/-1.5; ring 28.1/25.4/25.4; little 47.3/41.8/41.8. The most any joint changed: 2.25 degrees
// (the index).
// Not the M4A1's rows as fitted again, copied as this table was made (m4a1_lever.h: its index opened 1.75 degrees at the knuckle): on this
// handle they put the index 5.1 mm in, 1.8 mm further than as fitted (4.5 and 1.6 the right), so this handle's own fit, the hold as it was.
inline constexpr float kMk11LeverHold[12] = {0.44528f, 0.62363f, 0.64250f, 0.29729f, -0.36841f, 0.78162f, -0.50334f, 1.12884f, -0.81609f, -0.01258f, 0.57779f, 0.09226f};
inline constexpr float kMk11LeverFingers[handpose::kBones][12] = {
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.95633f, -0.28701f, -0.05513f, 0.34925f, 0.19366f, 0.76360f, -0.61597f, 0.30774f, 0.21889f, 0.57838f, 0.78584f, -0.69723f},
    {-0.15375f, -0.94050f, -0.30300f, 1.67395f, 0.43212f, -0.33977f, 0.83536f, 0.96116f, -0.88862f, -0.00248f, 0.45866f, 0.60086f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00001f, -0.00000f, -0.00000f, 1.00000f, 0.00000f, -0.00000f, -0.00001f, 0.00000f, 1.00000f, -0.00000f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.91234f, 0.40402f, -0.06639f, -0.37506f, -0.38757f, 0.79989f, -0.45822f, 0.54283f, -0.13203f, 0.44377f, 0.88636f, -0.38236f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.82788f, 0.32827f, -0.45481f, -0.15301f, -0.35976f, 0.93286f, 0.01850f, 0.26315f, 0.43033f, 0.14830f, 0.89040f, -0.36740f},
    {-0.13127f, -0.93237f, -0.33683f, 1.66019f, 0.36595f, -0.36134f, 0.85762f, 0.99256f, -0.92133f, -0.01066f, 0.38864f, 0.65242f},
    {0.46994f, 0.61836f, -0.62991f, -0.23139f, -0.84773f, 0.11729f, -0.51730f, 1.53758f, -0.24599f, 0.77708f, 0.57933f, -0.60694f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.43710f, 0.65458f, -0.61682f, -0.26319f, -0.84528f, 0.06464f, -0.53038f, 1.58368f, -0.30731f, 0.75321f, 0.58158f, -0.55205f},
    {1.00000f, -0.00000f, -0.00000f, 0.00000f, -0.00000f, 1.00000f, -0.00000f, 0.00000f, -0.00000f, -0.00000f, 1.00000f, -0.00001f},
    {0.22094f, 0.30875f, -0.92513f, 0.34015f, -0.96050f, 0.23347f, -0.15145f, 1.39083f, 0.16923f, 0.92203f, 0.34815f, -0.89079f},
    {-0.40538f, -0.33858f, -0.84913f, 1.32267f, -0.27317f, -0.84156f, 0.46598f, 1.98708f, -0.87237f, 0.42088f, 0.24869f, 0.19899f},
    {0.96996f, -0.22919f, -0.08146f, 0.28618f, 0.17526f, 0.89077f, -0.41930f, 0.12499f, 0.16866f, 0.39242f, 0.90418f, -0.50021f},
    {0.98260f, -0.16022f, -0.09385f, 0.20570f, 0.14178f, 0.97377f, -0.17794f, -0.00573f, 0.11990f, 0.16152f, 0.97955f, -0.23527f},
    {0.45443f, 0.41615f, -0.78761f, 0.05309f, -0.81247f, 0.55614f, -0.17491f, 0.97170f, 0.36523f, 0.71938f, 0.59084f, -0.85902f},
    {-0.35933f, -0.33926f, -0.86935f, 1.31709f, -0.33926f, -0.82035f, 0.46037f, 1.99066f, -0.86935f, 0.46037f, 0.17969f, 0.18625f},
    {0.54194f, 0.66819f, -0.50972f, -0.32489f, -0.80569f, 0.24053f, -0.54130f, 1.39723f, -0.23910f, 0.70402f, 0.66872f, -0.53892f},
    {0.24409f, 0.62474f, -0.74169f, -0.04006f, -0.89278f, -0.15384f, -0.42340f, 1.82760f, -0.37863f, 0.76552f, 0.52023f, -0.47993f},
};
