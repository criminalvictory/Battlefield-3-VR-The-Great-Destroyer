#pragma once

// The left hand holding a 40 mm round by its base end in a fingertip pinch, variant A of four (tools\basegrip.cpp): the user, 2026-11-05, after the fist round
// its body: "you don't need a whole fist ... at most three fingers ... at the end of the shell ... with his finger, middle finger, and thumb on that circle
// base. I'm okay with the ring finger and pinky folding", with four photographs of a water bottle held so. Variant A, as photos 2 and 4: the round straight out
// along the index finger's own line, the index and middle pads on its base end, the thumb's pad across from them.
// Fitted on the meshes offline: the index and middle fingers shaped joint by joint, the round put where both their pads touch it, the thumb opposed and closed
// at its knuckle and last joint until its pad touches it from the other side; the most natural such hand (the search's) with nothing else on the round.
// Into the round: the deepest the glove goes anywhere (all 23 bones' vertices) 1.00 mm (bone 2) into its outline, 0.95 into its own flat faces (2.5 the most).
// The pads touch it (gap, negative in): thumb -1.0 mm, index -1.0, middle -1.0; the rest of their last parts 1.4 6.5 8.2. Along the round from its
// base's face the pads touch at: thumb 9.2 mm, index 10.0, middle 15.2; the thumb's touch 150 degrees round the round from the index and middle's (180: straight across).
// Clear of it (mm): the palm 55.7, the ring finger 7.6, the little finger 31.5; the thumb's other parts 48.3 28.6, the index's 30.9 10.0, the middle's 24.6 4.6.
// The nose stands 8.6 cm out past all of the hand. The round's way: 58.8 degrees out of the palm's plane from along the fingers, 0.8 towards the little
// finger (12 degrees off the index's last part's line). Its turn about its own length is the game's pinch's as near as goes (frame 7350).
// Thumb: spread 20.1, out 59.7, roll 39.6, base -0.2, knuckle 34.2, last 27.6. Fingers (knuckle, middle, last; turn towards the thumb): index 53.4 7.9 5.2 0.1,
// middle 53.3 8.3 5.5 0.9, ring 55.1 62.2 37.0, little 59.9 62.6 37.3.
// Bone 1, the palm, was handpose::Pose's at width 1.15 (PoseJoints doesn't move it: 0e+00 off), so hands.cpp's re-anchoring on the palm left the round where
// it was fitted; since the refit below (2026-12-09) it's Pose's at width 1, the new hand's, as hands.cpp poses the left now (5e-07 off): the
// re-anchoring leaves it where it's fitted. In the form of src\m320carry.h (hands.cpp's m320::SetHold(kCarry, ...)): put in its place to try it.
// Made again by, from the project's folder in an x86 developer prompt:
//   cl /nologo /EHsc /O2 /std:c++17 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /I src /I tools /Febuild\basegrip.exe /Fobuild\ tools\basegrip.cpp src\handpose.cpp
//   build\basegrip build <out folder> fit A starts=12     (on the old glove, as fitted then: add "oldhand")
//   build\basegrip build <out folder> refit src\m320carry.h     (2026-12-09: fitted again for the new hand, in place)

namespace m320carry {

// The round's bone (draw 1440's bone 0, the space kRoundBaseOnBone and kRoundNoseOnBone are in) into the left glove's bind space (3x4 rows: rotation | translation,
// rigid).
constexpr float kRoundInGlove[12] = {0.735869f, -0.599178f, -0.315408f, 0.550244f, -0.095991f, 0.368791f, -0.924542f, 1.311504f, 0.670285f, 0.710619f, 0.213866f, 0.211693f};

// Fitted again for the new hand (the glove's own width, the fingers whole) 2026-12-09 by tools\basegrip.cpp refit (on its outline), from this table
// as fitted on the old glove (1.15 wide, the fingers at 0.88; tools/refit.h): drawn whole, each finger that went further in or off what it touched
// bent at its joints by the least that puts no part more than 1 mm further in than as fitted (as near as goes to no further in), each that touched
// touching. Deepest (mm, - in) as fitted / drawn whole before / now: palm 50.0/50.0/50.0; thumb -1.0/-2.6/-2.0; index -1.0/-2.4/-1.7; middle
// -1.0/-1.0/-1.0; ring 7.6/5.3/5.3; little 31.5/26.1/26.1. The most any joint changed: 1.00 degrees (the thumb).
// Each left glove bone (0-22) (bind space -> glove space): the fitted pinch, as handpose::PoseJoints gave it at width 1.15, fitted again for the new
// hand above.
constexpr float kFingers[23][12] = {
    {1.000000f, -0.000001f, -0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, -0.000000f, 0.000001f, 1.000000f, -0.000000f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {-0.009165f, -0.999676f, 0.023284f, 1.556538f, 0.253535f, -0.024847f, -0.966996f, 1.219981f, 0.967273f, -0.002960f, 0.253684f, -0.319311f},
    {-0.186691f, -0.204597f, -0.960878f, 1.085970f, -0.680924f, -0.678079f, 0.276680f, 2.076733f, -0.708160f, 0.705938f, -0.012723f, -0.123167f},
    {1.000000f, -0.000001f, -0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, -0.000000f, 0.000001f, 1.000000f, -0.000000f},
    {1.000000f, -0.000001f, -0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, -0.000000f, 0.000001f, 1.000000f, -0.000000f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.742769f, 0.483011f, -0.463674f, -0.271854f, -0.658859f, 0.650528f, -0.377780f, 0.837188f, 0.119162f, 0.586101f, 0.801429f, -0.656799f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.739062f, 0.517115f, -0.431717f, -0.317974f, -0.668082f, 0.644800f, -0.371348f, 0.843282f, 0.086343f, 0.562872f, 0.822022f, -0.619246f},
    {-0.152266f, -0.147714f, -0.977239f, 1.031864f, -0.741078f, -0.637145f, 0.211777f, 2.073312f, -0.653926f, 0.756457f, -0.012454f, -0.182507f},
    {0.740319f, 0.460816f, -0.489465f, -0.244345f, -0.661120f, 0.631044f, -0.405839f, 0.856105f, 0.121857f, 0.624046f, 0.771828f, -0.690773f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.695137f, 0.484004f, -0.531530f, -0.243013f, -0.711496f, 0.568898f, -0.412465f, 0.944723f, 0.102752f, 0.664903f, 0.739830f, -0.720230f},
    {1.000000f, -0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f},
    {0.609773f, 0.565903f, -0.554915f, -0.262405f, -0.791665f, 0.468453f, -0.392196f, 1.106368f, 0.038006f, 0.678458f, 0.733656f, -0.690136f},
    {0.058961f, 0.231723f, -0.970993f, 0.488417f, -0.933936f, -0.330707f, -0.135632f, 1.960367f, -0.352545f, 0.914844f, 0.196916f, -0.599933f},
    {0.091251f, -0.899742f, -0.426751f, 1.517510f, 0.299651f, 0.433486f, -0.849870f, 0.663668f, 0.949665f, -0.050326f, 0.309168f, -0.273512f},
    {0.227142f, -0.505458f, -0.832405f, 1.101674f, 0.284156f, 0.851951f, -0.439788f, 0.111257f, 0.931474f, -0.136640f, 0.337146f, -0.174442f},
    {0.663529f, 0.551040f, -0.506048f, -0.291621f, -0.745703f, 0.541784f, -0.387809f, 1.001242f, 0.060471f, 0.634685f, 0.770402f, -0.667357f},
    {0.115910f, 0.266593f, -0.956813f, 0.437018f, -0.948529f, -0.256119f, -0.186268f, 1.903522f, -0.294716f, 0.929157f, 0.223183f, -0.636033f},
    {0.666106f, 0.511603f, -0.542737f, -0.237204f, -0.739995f, 0.544365f, -0.395063f, 1.000767f, 0.093332f, 0.664777f, 0.741189f, -0.709353f},
    {0.611293f, 0.522339f, -0.594543f, -0.201822f, -0.788307f, 0.468290f, -0.399096f, 1.109742f, 0.069955f, 0.712647f, 0.698026f, -0.733633f},
};

}  // namespace m320carry
