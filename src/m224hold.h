#pragma once
// The M224 mortar carried in the player's own tracked hands (Operation Guillotine's start; docs/research/m224-carry.md section 8).
//
// The owner played the carry on 2026-12-03 (~02:15, main 461f153 with weapon.txt "emptygear 1": his own hands at the controllers, the mortar not drawn):
// "the mortar disappears while I'm running through the field. I do like the idea of pressing grip to sort of put the mortar down to where they want it
// to be placed. That's good." So the hands stay his own (emptyhands.h's carried gear, now on by default) and the mortar is drawn IN them: never hidden,
// never the game's carry arms flat at the view.
//
// THE GAME'S OWN CARRY, MEASURED (tools\m224carryfit.cpp on build\survey\M224_carry.bin: weapon.txt "allrec 8" while walking with it, the Guillotine run's
// R2 of 2026-12-02, 1124 frames over 8.0 s, every one with the mortar's body 13155/0 and the Marines' gloves 13755/15051 paired by frame):
//   - The mortar's frame is its palette's bone 0 (3362 of the body's 4889 vertices: the tube, the M8 baseplate's bracket under it, the breech's ball);
//     its six other parts (the folded bipod's two legs, the sight, the collar, two levers) ride it as the game moves them.
//   - It is ONE rigid carry: the frame on the game's right palm (bone 32) moves at most 0.3 mm and 0.00 degrees through the walk, on the left palm
//     (bone 1) 0.4 mm, the left palm on the right 0.3 mm; the fingers on their palms 0.0 mm (only the wrists' and forearms' own bones move, 0, 4, 5).
//   - WHERE EACH PALM GOES, and why (the frame's space: z along the tube from the muzzle, z -0.15, to the breech's ball, z 0.92; the tube's middle
//     (-0.004 -0.022), 8.8 cm across at the hands): the RIGHT palm on the tube's side 35 cm ahead of the breech (its middle at (-0.080 -0.014 0.573),
//     36.6 mm off the tube's surface, (-0.045 -0.024 0.575)), the fingers over the top of the tube; the LEFT palm wrapped round the tube's other side
//     and underneath, 10.7 cm nearer the breech, by the M8 baseplate's bracket (its middle at (0.058 -0.068 0.679), 32.6 mm off the tube at
//     (0.028 -0.055 0.680)). Both on the TUBE, where it balances: the game's own animation puts them there, frame for frame (the owner's rule, the
//     game's own hold first). The bracket below them is the baseplate's: no palm is on the plate itself. 3.3 to 3.7 cm from a palm's middle (inside
//     the glove) to the tube is the glove's thickness and the fingers' wrap, as on every measured gun's grip (the SCAR-H's right palm 2.2 cm off its
//     grip's side).
//
// THE RULE IN THE HANDS (the steadiest two-hand rule this grip allows): the right hand CARRIES it, the left HOLDS it.
//   - The right glove at its own place (hands.cpp's free right glove, g_rightFree, as the knife in the hand's, approved by the owner) with the game's own
//     right hand of the carry (kRightHand, on its palm), and the mortar on that palm exactly as the game has it (kFrameOnRightPalm): wherever the right
//     controller goes, the mortar goes, rigid. Never dropped when a grip opens: it is the kit (the scene needs it); no trigger, no recoil (its row has
//     neither), never on a shoulder (holster.h: gear).
//   - The left: squeeze its grip with its palm within kReach of its place on the tube (the game's own left hold, as the right carries it) and the glove
//     goes onto the tube there with the game's own left hand (kLeftHand), eased over 5 frames; let go and it eases back to its controller. Held, it
//     stays held till its grip opens, as the handguard's (the owner's "locked no matter what until I let go"): a moment unseen folds the glove away and
//     it goes back on as soon as it's seen, still squeezed; beyond the arm's reach it comes off to the real hand and back on in reach (kOutOfReach,
//     the handguard's rule against a stretched sleeve, the owner's "Mr. Elastic"). Not a
//     steer: the game's palms are 10.7 cm apart along the tube and 13.8 cm across it, so the line between them is mostly ACROSS the tube; a two-hand
//     steer by that line would turn the tube about 0.31 degrees for every millimetre the left hand moves, mostly about its own length and across it
//     (the muzzle 75 cm out swinging 4 mm per millimetre of the left hand's tracking noise), and a hand moved along the tube would roll it. The game
//     itself holds both palms still on it (above): one rigid carry in the right hand with the left on it is that carry, with no jitter of its own.
//   - The right controller not seen: the left carries it alone the same way (kFrameOnLeftPalm, its glove at its controller); neither seen: not drawn
//     (the owner's rule: an untracked hand isn't shown, nor what it holds).
//   - The set-up prompt as before (usepoint.h: the left grip's click while it shows; the owner likes it): its let-go after holding the tube is that click.
//     Its scene (DeployMortar) is the game's own arms and mortar (emptyhands.h kScripted), as before.
// weapon.txt "gearcarry 0" leaves the mortar out while the hands are your own (the 2026-12-03 build's way); "emptygear 0" gives the game's own carry back.
// Pure, header only: tools/m224carrytest.cpp (c8) holds these rows to the recording and the mesh, and runs the rules as hands.cpp and skin.cpp do.

#include <cmath>
#include <cstdint>
#include <cstring>

namespace m224hold {

// ---- The rows, measured (tools\m224carryfit.cpp's "header": the frame most like the walk's middle) ----
// Made by tools\m224carryfit.cpp from build\survey\M224_carry.bin (frame 70410, eye -1, 6093 ms: the frame most like the walk's middle) and build\gamemesh\m224_sponly_1p_mesh.
inline constexpr int kFrameBone = 0;
inline constexpr float kFrameOnRightPalm[12] = {-0.199166f, -0.865363f, -0.459871f, -0.269875f, -0.824713f, 0.401486f, -0.398320f, 1.296511f, 0.529323f, 0.299929f, -0.793638f, 0.651085f};
inline constexpr float kFrameOnLeftPalm[12] = {0.854569f, 0.269098f, 0.444184f, 0.204140f, 0.484985f, -0.719413f, -0.497228f, 1.358836f, 0.185748f, 0.640338f, -0.745296f, 0.746225f};
inline constexpr float kRightPalmOn[3] = {-0.0803f, -0.0141f, 0.5725f};
inline constexpr float kLeftPalmOn[3] = {0.0578f, -0.0681f, 0.6794f};
inline constexpr float kRightHand[22][12] = {
    {0.989854f, -0.080415f, 0.117135f, 0.065023f, 0.083150f, 0.996362f, -0.018644f, 0.049838f, -0.115210f, 0.028194f, 0.992940f, -0.089414f},
    {0.993969f, -0.060339f, 0.091569f, 0.048620f, 0.065455f, 0.996397f, -0.053935f, 0.046679f, -0.087985f, 0.059603f, 0.994337f, -0.110510f},
    {0.644866f, -0.521933f, 0.558330f, 0.253018f, 0.728478f, 0.640748f, -0.242407f, 0.843175f, -0.231229f, 0.563052f, 0.793413f, -0.688415f},
    {0.641406f, -0.535252f, 0.549638f, 0.267500f, 0.734048f, 0.636479f, -0.236786f, 0.844737f, -0.223093f, 0.555337f, 0.801143f, -0.678877f},
    {0.653228f, -0.489069f, 0.578017f, 0.221588f, 0.714365f, 0.651105f, -0.256407f, 0.826950f, -0.250949f, 0.580408f, 0.774694f, -0.711724f},
    {0.983749f, -0.111809f, 0.140484f, 0.093358f, 0.109554f, 0.993698f, 0.023711f, 0.059669f, -0.142250f, -0.007935f, 0.989799f, -0.062866f},
    {0.689603f, -0.462287f, 0.557439f, 0.225931f, 0.675247f, 0.688626f, -0.264262f, 0.762568f, -0.261702f, 0.558645f, 0.787037f, -0.696091f},
    {0.974555f, -0.151129f, 0.165538f, 0.128881f, 0.140449f, 0.987281f, 0.074494f, 0.075646f, -0.174691f, -0.049349f, 0.983386f, -0.033528f},
    {-0.443762f, 0.008032f, 0.896108f, -1.012274f, 0.792356f, -0.463603f, 0.396538f, 1.863578f, 0.418624f, 0.886006f, 0.199365f, -0.500473f},
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, -0.000000f, 0.000000f, 0.000000f, -0.000000f, 1.000000f, 0.000000f},
    {-0.232243f, -0.104930f, 0.966981f, -0.774651f, 0.950362f, -0.236121f, 0.202629f, 1.785316f, 0.207063f, 0.966042f, 0.154560f, -0.708740f},
    {0.137854f, -0.395131f, 0.908222f, -0.241116f, 0.986642f, 0.135140f, -0.090963f, 1.487697f, -0.086795f, 0.908630f, 0.408483f, -0.880390f},
    {0.998797f, 0.005677f, -0.048716f, 0.001360f, -0.006914f, 0.999657f, -0.025271f, 0.001344f, 0.048555f, 0.025578f, 0.998493f, -0.004891f},
    {0.795500f, -0.569330f, 0.207470f, 0.491555f, 0.363086f, 0.721967f, 0.589009f, 0.356070f, -0.485127f, -0.393227f, 0.781041f, 0.254957f},
    {0.954639f, 0.237077f, -0.180162f, -0.259718f, -0.253076f, 0.964808f, -0.071397f, -0.077880f, 0.156895f, 0.113753f, 0.981043f, -0.044548f},
    {-0.038025f, -0.423021f, 0.905321f, -0.329492f, 0.998478f, -0.052290f, 0.017505f, 1.658510f, 0.039935f, 0.904610f, 0.424366f, -0.801729f},
    {0.793216f, -0.573540f, 0.204595f, 0.495836f, 0.362208f, 0.714476f, 0.598605f, 0.361303f, -0.489503f, -0.400717f, 0.774475f, 0.262807f},
    {-0.396165f, 0.081729f, 0.914535f, -1.067665f, 0.825352f, -0.404713f, 0.393701f, 1.826797f, 0.402301f, 0.910784f, 0.092879f, -0.503963f},
    {-0.003805f, -0.347784f, 0.937567f, -0.396250f, 0.999950f, -0.009950f, 0.000367f, 1.624918f, 0.009201f, 0.937522f, 0.347805f, -0.831774f},
    {-0.028010f, -0.401227f, 0.915549f, -0.354466f, 0.999116f, -0.039931f, 0.013067f, 1.651127f, 0.031317f, 0.915107f, 0.401992f, -0.807274f},
    {-0.429832f, 0.029468f, 0.902427f, -1.034811f, 0.802120f, -0.446414f, 0.396633f, 1.850135f, 0.414544f, 0.894341f, 0.168246f, -0.494687f},
    {0.938774f, 0.320903f, -0.125397f, -0.370547f, -0.339040f, 0.925178f, -0.170580f, -0.061252f, 0.061275f, 0.202651f, 0.977332f, -0.192237f},
};
inline constexpr float kLeftHand[23][12] = {
    {0.957175f, 0.258124f, -0.131102f, -0.246329f, -0.283647f, 0.926798f, -0.246151f, 0.265979f, 0.057967f, 0.272796f, 0.960324f, -0.328753f},
    {1.000000f, 0.000000f, -0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, -0.000000f, -0.000000f, 1.000000f, 0.000000f},
    {0.678531f, -0.154222f, -0.718199f, 0.453116f, -0.185847f, 0.909862f, -0.370961f, 0.263990f, 0.710673f, 0.385184f, 0.588708f, -0.702574f},
    {0.507062f, 0.489737f, -0.709258f, -0.097887f, -0.827937f, 0.505511f, -0.242857f, 1.035065f, 0.239601f, 0.710364f, 0.661796f, -0.820111f},
    {0.913687f, 0.405831f, 0.021855f, -0.414317f, -0.395741f, 0.900639f, -0.179549f, 0.341598f, -0.092550f, 0.155403f, 0.983506f, -0.124374f},
    {0.952631f, 0.284936f, -0.106329f, -0.278082f, -0.302493f, 0.923923f, -0.234231f, 0.276821f, 0.031499f, 0.255299f, 0.966349f, -0.296707f},
    {1.000000f, -0.000195f, -0.000107f, 0.000237f, 0.000195f, 1.000000f, 0.000388f, -0.000166f, 0.000107f, -0.000388f, 1.000000f, 0.000380f},
    {0.738811f, 0.481027f, -0.471986f, -0.269905f, -0.632933f, 0.735782f, -0.240871f, 0.691164f, 0.231414f, 0.476694f, 0.848062f, -0.610253f},
    {0.991302f, 0.054987f, -0.119565f, -0.036346f, -0.059916f, 0.997478f, -0.038033f, 0.039867f, 0.117173f, 0.044866f, 0.992097f, -0.108361f},
    {0.785833f, 0.459804f, -0.413577f, -0.297573f, -0.578534f, 0.782889f, -0.228870f, 0.600138f, 0.218550f, 0.419123f, 0.881233f, -0.545688f},
    {0.095146f, 0.406039f, -0.908889f, 0.291945f, -0.993918f, 0.089606f, -0.064016f, 1.529071f, 0.055449f, 0.909452f, 0.412095f, -0.850312f},
    {0.720560f, 0.464839f, -0.514508f, -0.234771f, -0.646390f, 0.718849f, -0.255805f, 0.719248f, 0.250945f, 0.516895f, 0.818441f, -0.658733f},
    {1.000000f, -0.000434f, 0.000554f, 0.000394f, 0.000434f, 1.000000f, 0.000003f, -0.000225f, -0.000554f, -0.000003f, 1.000000f, 0.000290f},
    {0.867768f, 0.352977f, -0.349837f, -0.242717f, -0.443700f, 0.867352f, -0.225457f, 0.428222f, 0.223851f, 0.350867f, 0.909276f, -0.487894f},
    {0.991513f, 0.128597f, -0.019078f, -0.135708f, -0.129687f, 0.988633f, -0.076066f, 0.092244f, 0.009079f, 0.077895f, 0.996920f, -0.090951f},
    {0.192289f, 0.529350f, -0.826324f, 0.077020f, -0.977128f, 0.181188f, -0.111312f, 1.429457f, 0.090797f, 0.828829f, 0.552084f, -0.816792f},
    {0.573014f, 0.486712f, -0.659369f, -0.145044f, -0.779663f, 0.571670f, -0.255577f, 0.940692f, 0.252550f, 0.660534f, 0.707046f, -0.786266f},
    {0.595305f, 0.100095f, -0.797241f, 0.235495f, -0.268561f, 0.959934f, -0.080015f, 0.171511f, 0.757289f, 0.261741f, 0.598335f, -0.592290f},
    {0.873675f, 0.032688f, -0.485411f, 0.108209f, -0.312402f, 0.802557f, -0.508239f, 0.463239f, 0.372957f, 0.595679f, 0.711386f, -0.806093f},
    {0.417132f, 0.567966f, -0.709517f, -0.125991f, -0.891096f, 0.409121f, -0.196385f, 1.165122f, 0.178739f, 0.714166f, 0.676770f, -0.782562f},
    {0.423646f, 0.507469f, -0.750333f, -0.049576f, -0.881922f, 0.420118f, -0.213808f, 1.159759f, 0.206727f, 0.752314f, 0.625529f, -0.833396f},
    {0.230148f, 0.518671f, -0.823414f, 0.074403f, -0.966416f, 0.221220f, -0.130770f, 1.397689f, 0.114329f, 0.825858f, 0.552166f, -0.834592f},
    {0.008474f, 0.423267f, -0.905965f, 0.327120f, -0.999937f, -0.003024f, -0.010766f, 1.616818f, -0.007297f, 0.905999f, 0.423215f, -0.810170f},
};

// ---- Its draws (emptyhands.h kGear's: the body, its round, the depth pass), as carried ----
inline constexpr unsigned kBodyCount = 13155, kBodyStart = 0;    // the body: the frame (bone 0) and its six parts (1-6)
inline constexpr unsigned kRoundCount = 696, kRoundStart = 13155;  // its round (the bomb), on a palette of its own: parked by the game 1.1 m off the frame
inline constexpr unsigned kDepthCount = 13851, kDepthStart = 13851;  // the depth pass: the body's bones 0-6 as the colour draw's (the same matrices, the
                                                                     // recording's 562 frames with all four draws), the round on its bone 7
inline constexpr int kBodyBones = 7;   // the body's parts in both palettes: 0-6
inline constexpr int kDepthRoundBone = 7;
inline constexpr int kPaletteBones = 60;

// ---- weapon.txt "gearcarry" ----
enum class Mode : int { kHidden = 0, kSeen = 1 };
constexpr Mode kDefault = Mode::kSeen;

// ---- 3x4 rows: rotation | translation (as the palettes) ----
inline void Compose(const float* a, const float* b, float* out) {
    float o[12];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            o[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        o[i * 4 + 3] = a[i * 4] * b[3] + a[i * 4 + 1] * b[7] + a[i * 4 + 2] * b[11] + a[i * 4 + 3];
    }
    std::memcpy(out, o, sizeof(o));
}
// A rigid one's inverse (its rotation's transpose): the rows are measured rigid (c8).
inline void InvertRigid(const float* m, float* out) {
    float o[12];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            o[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        o[i * 4 + 3] = -(o[i * 4] * m[3] + o[i * 4 + 1] * m[7] + o[i * 4 + 2] * m[11]);
    std::memcpy(out, o, sizeof(o));
}
inline void Transform(const float* m, const float* p, float* out) {
    float o[3];
    for (int i = 0; i < 3; ++i)
        o[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
    std::memcpy(out, o, sizeof(o));
}
inline bool Finite(const float* m, int n) {
    for (int i = 0; i < n; ++i)
        if (!std::isfinite(m[i]))
            return false;
    return true;
}

// ---- Who carries it ----
// 1 the right (seen: its glove the player's own), 0 the left alone (the right not seen), -1 neither (not drawn).
inline int Carrier(bool rightSeen, bool leftSeen) {
    return rightSeen ? 1 : leftSeen ? 0 : -1;
}
// The mortar's frame where its carrier's palm holds it: palm the glove's palm pose (the gloves' bind space into the view's: the palm drawn there, its
// table's palm the identity), side as Carrier.
inline void FrameOn(int side, const float* palm, float* frame) {
    Compose(palm, side == 1 ? kFrameOnRightPalm : kFrameOnLeftPalm, frame);
}
// The left palm's pose on the tube as the game holds it, with the frame where it is: frame * inverse(kFrameOnLeftPalm).
inline void LeftHoldPose(const float* frame, float* palm) {
    float inverse[12];
    InvertRigid(kFrameOnLeftPalm, inverse);
    Compose(frame, inverse, palm);
}

// ---- The left hand on the tube while the right carries it ----
constexpr float kReach = 0.20f;   // m: its palm (the glove's wrist fold, hands.cpp's leftWrist) within this of its place on the tube takes it
constexpr float kTake = 0.6f, kLetGo = 0.4f;  // the grip squeezed past this takes (a fresh squeeze), let go under this lets go (as a handguard's)
constexpr float kEase = 0.2f;     // its share onto the tube and off it, a frame: 5 frames (70 ms at 72 a second)
// Beyond the arm's reach (the handguard's rule, hands.cpp's kHoldOutOfReach and kHoldHandAway, held equal there; made for the owner's "Mr. Elastic" of
// 2026-11-04): its hold's wrist further than kOutOfReach from the square left shoulder AND the real hands further than kHandsAway apart (the right hand
// swung far out with the mortar, the left left behind), the glove eases off the tube to where the hand really is, the hold kept (the grip's still
// squeezed); back on by itself once the hold is within kInReach or the hands within kHandsBack. Ordinary carrying never comes near it.
constexpr float kOutOfReach = 0.80f, kInReach = 0.74f;   // m, the hold's wrist from the square left shoulder
constexpr float kHandsAway = 0.62f, kHandsBack = 0.52f;  // m, the real hands' grip points apart
struct LeftIn {
    bool rightCarries = false;  // the right hand carries it this frame
    bool seen = false;          // the left controller seen (its glove the player's own)
    float squeeze = 0.0f;       // its grip, 0 to 1
    bool owned = false;         // its squeeze another's: a prompt's use, a quick-time event's, a grenade's (one owner per squeeze)
    float apart = 1e9f;         // m, its palm from its place on the tube
    float reach = 0.0f;         // m, its hold's wrist from the square left shoulder (0: no body frame, never out of reach)
    float away = 0.0f;          // m, the real hands apart (their grip points)
};
struct LeftState {
    bool holding = false;
    bool fresh = true;        // let go since its last take (a squeeze begun elsewhere and brought to the tube takes it, as a handguard's)
    bool outOfReach = false;  // held, but off the tube at the real hand while the arm can't reach its hold (the handguard's g_holdOutOfReach)
    float share = 0.0f;       // 0 at its controller, 1 on the tube
};
// One frame; true as it takes the tube or lets go (for the line). Held, it's let go only by its grip opening or its squeeze becoming another's, never by
// a frame unseen (as the handguard's: hands.cpp keeps that hold while the left controller isn't seen, "locked no matter what until I let go", the owner
// 2026-10-30): the left unseen, or the right not carrying it (the left carrying it alone), its glove is off the tube at once (folded away, or at its
// controller with the mortar) and back on, eased, as soon as it's seen with the right carrying again, wherever the hand is then (the reach rule above
// still taking it off beyond the arm's reach).
inline bool LeftStep(LeftState& s, const LeftIn& in) {
    const bool was = s.holding;
    if (in.squeeze < kLetGo)
        s.fresh = true;
    if (in.owned)
        s.fresh = false;
    const bool there = in.rightCarries && in.seen;  // its hold can be drawn: the left seen, the right carrying it
    if (s.holding && (in.squeeze < kLetGo || in.owned))
        s.holding = false;
    else if (!s.holding && there && s.fresh && in.squeeze > kTake && in.apart < kReach)
        s.holding = true, s.fresh = false;
    if (!s.holding || !there)
        s.outOfReach = false;  // (decided afresh once it's there again, before its first frame back on)
    else if (!s.outOfReach && in.reach > kOutOfReach && in.away > kHandsAway)
        s.outOfReach = true;
    else if (s.outOfReach && (in.reach < kInReach || in.away < kHandsBack))
        s.outOfReach = false;
    if (!there)
        s.share = 0.0f;  // (unseen: folded away; carrying it alone: at its controller at once)
    else
        s.share = s.holding && !s.outOfReach ? std::fmin(1.0f, s.share + kEase) : std::fmax(0.0f, s.share - kEase);
    return s.holding != was;
}

// ---- The draws placed (skin.cpp's DrawGearCarried) ----
// Every bone of a palette by one rigid move, the game's frame bone (bone 0 of the body's and the depth pass's palettes) onto place: move = place *
// inverse(frame now). The depth pass's round (its bone 7) folded to nothing (a zero bone: its triangles collapse to a point and draw nothing), never a
// round floating a metre off the hands. False with the frame not rigid (a part the game hides is scaled to 1e-4: hidden, as the game has it) or a number
// not finite.
inline bool PlaceBones(const float* place, float* bones, bool depth) {
    const float* frame = bones + kFrameBone * 12;
    for (int i = 0; i < 3; ++i) {
        const float n = std::sqrt(frame[i * 4] * frame[i * 4] + frame[i * 4 + 1] * frame[i * 4 + 1] + frame[i * 4 + 2] * frame[i * 4 + 2]);
        if (!(n > 0.95f && n < 1.05f))
            return false;
    }
    if (!Finite(place, 12))
        return false;
    float inverse[12], move[12];
    InvertRigid(frame, inverse);
    Compose(place, inverse, move);
    for (int b = 0; b < kPaletteBones; ++b) {
        float* m = bones + b * 12;
        if (depth && b == kDepthRoundBone) {
            std::memset(m, 0, 12 * sizeof(float));
            continue;
        }
        Compose(move, m, m);
    }
    return true;
}

}  // namespace m224hold
