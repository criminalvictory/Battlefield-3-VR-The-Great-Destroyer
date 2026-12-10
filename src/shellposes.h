#pragma once

// The left hand holding a 12-gauge shell (the M1014's: its own draw 450 from 13701, 6.4 cm long, 2.1 cm across) by its base end in a fingertip pinch: the grip the
// user chose for the grenade launcher's round (m320carry.h, variant A of tools\basegrip.cpp: "at most three fingers ... at the end of the shell ... with his
// finger, middle finger, and thumb on that circle base"), fitted again on the shell itself: straight out along the index finger's own line, the index and middle
// pads on its base end, the thumb's pad across from them, the ring and little fingers folded and clear. Used for a shell carried from the belly and pushed up
// the loading port or laid into the ejection port (shellload.h); the right hand's is this flipped (handpose::Mirror, LeftToRight).
// Fitted on the meshes offline, not from the game's own hand (the level's bare arms have another skeleton): look at build\shellgrip\basegrip_A.bmp.
// Into the shell: the deepest the glove goes anywhere (all 23 bones' vertices) 1.00 mm (bone 15) into its outline, 0.09 into its own flat faces (2.5 the most).
// The pads touch it (gap, negative in): thumb -1.0 mm, index -1.0, middle -1.0; the rest of their last parts 0.3 5.4 7.9. Along the shell from its
// base's face the pads touch at: thumb 2.6 mm, index 10.0, middle 14.4; the thumb's touch 170 degrees round the shell from the index and middle's (180: straight across).
// Clear of it (mm): the palm 53.7, the ring finger 22.4, the little finger 46.0; the thumb's other parts 50.7 34.4, the index's 33.1 10.4, the middle's 28.0 6.4.
// The nose stands 3.2 cm out past all of the hand. The shell's way: 63.2 degrees out of the palm's plane from along the fingers, 0.0 towards the little
// finger (12 degrees off the index's last part's line).
// Thumb: spread 20.5, out 57.3, roll 43.9, base 7.5, knuckle 39.0, last 31.6. Fingers (knuckle, middle, last; turn towards the thumb): index 64.0 4.5 2.6 0.0,
// middle 63.9 5.0 2.8 1.0, ring 55.5 65.6 39.2, little 59.9 62.2 37.0.
// Bone 1, the palm, was handpose::Pose's at width 1.15 (PoseJoints doesn't move it), so a re-anchoring on the palm left the shell where it was fitted;
// since the refit below (2026-12-09) it's Pose's at width 1, the new hand's (5e-07 off): a re-anchoring leaves it where it's fitted.
// Made again by, from the project's folder in an x86 developer prompt (the mesh dumps mesh_450_13701_* and the gloves' in build\):
//   cl /nologo /EHsc /O2 /std:c++17 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /I src /I tools /Febuild\basegrip.exe /Fobuild\ tools\basegrip.cpp src\handpose.cpp
//   build\basegrip build <out folder> fit A shell12g starts=12        (then its two tables copied here under these names; on the old glove, as
//                                                                     fitted then: add "oldhand")
//   build\basegrip build <out folder> refit src\shellposes.h shell12g     (2026-12-09: fitted again for the new hand, in place)

namespace shellposes {

// The shell's bone (draw 450's bone 0: the shell's line at x -0.0013, y -0.1026 on it, its base at z 0.049, its nose at 0.113) into the left glove's bind space
// (3x4 rows: rotation | translation, rigid).
constexpr float kShellInGlove[12] = {0.685538f, -0.624611f, -0.374031f, 0.456120f, -0.154214f, 0.377513f, -0.913073f, 1.117380f, 0.711517f, 0.683627f, 0.162476f, 0.297689f};

// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\basegrip.cpp refit (on its outline), from this table
// as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or off what it touched
// bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in), each that touched
// touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm 50.0/50.0/50.0; thumb -1.0/-0.4/-0.4; index -1.0/-3.5/-1.9; middle
// -1.0/-1.0/-1.0; ring 22.4/18.9/18.9; little 46.0/40.2/40.2. The most any joint changed: 1.25 degrees (the index).
// Each left glove bone (0-22) (bind space -> glove space): the fitted pinch, as handpose::PoseJoints gave it at width 1.15, fitted again for the new
// hand above.
constexpr float kFingers[23][12] = {
    {1.000000f, -0.000001f, -0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, -0.000000f, 0.000001f, 1.000000f, -0.000000f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {-0.088978f, -0.943866f, 0.318083f, 1.468903f, 0.277666f, -0.330195f, -0.902137f, 1.524789f, 0.956538f, 0.008051f, 0.291463f, -0.333338f},
    {-0.183866f, -0.195027f, -0.963409f, 1.074921f, -0.688386f, -0.674084f, 0.267836f, 2.078909f, -0.701655f, 0.712443f, -0.010312f, -0.134278f},
    {1.000000f, -0.000001f, -0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, -0.000000f, 0.000001f, 1.000000f, -0.000000f},
    {1.000000f, -0.000001f, -0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, -0.000000f, 0.000001f, 1.000000f, -0.000000f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.643071f, 0.516247f, -0.565638f, -0.228205f, -0.760997f, 0.513436f, -0.396570f, 1.047720f, 0.085692f, 0.685473f, 0.723039f, -0.727613f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.644430f, 0.557858f, -0.522976f, -0.288688f, -0.762952f, 0.514820f, -0.390980f, 1.041960f, 0.051127f, 0.650965f, 0.757384f, -0.680634f},
    {-0.176970f, -0.223879f, -0.958415f, 1.120442f, -0.683969f, -0.672245f, 0.283326f, 2.058711f, -0.707720f, 0.705667f, -0.034160f, -0.093240f},
    {0.736746f, 0.462223f, -0.493512f, -0.242979f, -0.665283f, 0.625968f, -0.406894f, 0.864134f, 0.120847f, 0.628104f, 0.768690f, -0.693895f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.694971f, 0.484051f, -0.531704f, -0.242935f, -0.711666f, 0.568664f, -0.412495f, 0.945076f, 0.102693f, 0.665069f, 0.739689f, -0.720348f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.570082f, 0.573415f, -0.588388f, -0.245028f, -0.821393f, 0.413366f, -0.392991f, 1.183422f, 0.017874f, 0.707336f, 0.706652f, -0.707676f},
    {0.062997f, 0.236110f, -0.969681f, 0.481160f, -0.935310f, -0.324999f, -0.139899f, 1.956091f, -0.348177f, 0.915768f, 0.200360f, -0.604205f},
    {0.006990f, -0.977011f, -0.213021f, 1.599544f, 0.358722f, 0.201298f, -0.911469f, 0.904788f, 0.933408f, -0.070045f, 0.351886f, -0.252453f},
    {0.161890f, -0.632281f, -0.757621f, 1.261067f, 0.371347f, 0.750348f, -0.546861f, 0.202911f, 0.914261f, -0.192811f, 0.356274f, -0.106867f},
    {0.597729f, 0.569073f, -0.564690f, -0.263130f, -0.801103f, 0.451094f, -0.393380f, 1.132026f, 0.030866f, 0.687511f, 0.725518f, -0.699618f},
    {0.080564f, 0.230676f, -0.969689f, 0.498297f, -0.939876f, -0.306339f, -0.150961f, 1.942758f, -0.331877f, 0.923552f, 0.192126f, -0.601161f},
    {0.592940f, 0.523565f, -0.611801f, -0.194961f, -0.802774f, 0.443837f, -0.398200f, 1.145841f, 0.063057f, 0.727248f, 0.683473f, -0.748391f},
    {0.564077f, 0.525231f, -0.637141f, -0.172704f, -0.824283f, 0.403715f, -0.396953f, 1.200044f, 0.048730f, 0.749097f, 0.660667f, -0.756462f},
};

}  // namespace shellposes
