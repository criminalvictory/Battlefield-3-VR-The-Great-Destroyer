#pragma once
// The knife in the hand, later (docs/research/knife.md section 4; PLAN A14's second half): its numbers, a header of its own as every held gun's
// rows have (saiga12krows.h, pkprows.h). What the game's own files give is measured here: the knife's, the machete's and the claymore's first-person
// meshes, their first LOD as gamesounds --mesh writes it (2026-11-25), each in its own vertices' space (no bone moved):
//   build\gamesounds.exe --mesh weapons/knife/knife_1p_mesh --out build\knife          (and machete/machete_1p_mesh into build\machete,
//                                                                                       gadgets/claymore/claymore_1p_mesh into build\claymore)
// tools/knifetest.cpp K15 measures them again from those dumps and checks every number here (SKIP without them). What only the game in play gives says
// where it comes from: the draws as the game binds them, the knife's frame bone and its slash (measured in Uprising on 2026-12-02), the game's own hand
// on its grip (measured from the second session's recording, 2026-12-02) and a swing's speed that is a stab (still UNMEASURED). Where it's kept on the
// body is the owner's decision, made (2026-11-30: the left hip or waist; moved by him on 2026-12-09, after Operation Guillotine, to the left rib
// cage, knifehip.h). Missing() names the first row unmeasured. The knife in the hand (knifehand.h, weapon.txt "knifehand") is ON by default
// since the owner looked at it in the headset (2026-12-02 ~17:30, Uprising's start, "knifehand test": "the placement looks good"): kHold below is
// measured (its rest on the game's palm and its slash's path) and approved by that look (HoldReady), the one row input.cpp's line names the first time
// the knife comes up; "knifehand 0" brings back the old way (the player's own empty hands, the knife not drawn: emptyhands.h). The swing (knifeswing.h)
// still goes by the controller's own speed and place, its speed a seated guess, off by default till a recording fills the swing's row. Dima's machete
// (Comrades) has its own rows after the knife's (docs/research/knife.md section 9): measured 2026-12-09 in the game, its grip fitted on his own hand,
// NOT approved yet: kMacheteApproval is the one switch that puts it in the hand for every player (weapon.txt "machetehand 1" films it before).

namespace kniferows {

// A first-person mesh as its first LOD has it: its colour section and its depth pass (indices from, vertices), the box of the vertices the colour
// section's indices use (m), and for a blade along y (its tip at the least y, the pommel at the greatest) its guard and grip along y: the guard the
// vertices beyond guardBeyond off the mesh's middle on guardAxis (the knife's cross guard is its widest part, in x; the machete's its thickest, in z),
// the grip from the guard's back to the pommel.
struct Mesh {
    const char* name;
    const char* folder;  // build\<folder>: where K15 reads its dumps
    int colourCount, colourStart, colourVertices;
    int depthCount, depthStart, depthVertices;
    float lo[3], hi[3];
    bool blade;
    int guardAxis;      // 0 x, 2 z (-1: no blade)
    float guardBeyond;  // m
    float guard[2];     // y, m
    float grip[2];      // y, m: guard[1] to hi[1]
};
// The knife's mesh has two more sections, the multiplayer's dog tags (1620 indices from 4380, 398 vertices, bones 0-4, flat, 5 x 6 cm) and their
// chain (300 from 6000, 104 vertices, bones 0-6, 47 cm along z); its depth pass draws the knife and the tags. Whether the campaign's hand draws the
// tags at all: the drawscan of the first row of kOwed.
constexpr Mesh kKnife = {"weapons/knife/knife_1p_mesh", "knife", 4380, 0, 1475, 6000, 6300, 1028,
                         {-0.0436f, -0.2449f, -0.0161f}, {0.0446f, 0.0870f, 0.0166f}, true, 0, 0.025f, {-0.0503f, -0.0449f}, {-0.0449f, 0.0870f}};
constexpr Mesh kMachete = {"weapons/machete/machete_1p_mesh", "machete", 3990, 0, 1682, 3990, 3990, 678,
                           {-0.0622f, -0.3257f, -0.0197f}, {0.0449f, 0.0913f, 0.0197f}, true, 2, 0.017f, {-0.0651f, -0.0594f}, {-0.0594f, 0.0913f}};
constexpr Mesh kClaymore = {"weapons/gadgets/claymore/claymore_1p_mesh", "claymore", 8124, 0, 2631, 8124, 8124, 1427,
                            {-0.1080f, -0.1154f, -0.0603f}, {0.1080f, 0.0807f, 0.0736f}, false, -1, 0.0f, {0.0f, 0.0f}, {0.0f, 0.0f}};
constexpr const Mesh* kMeshes[] = {&kKnife, &kMachete, &kClaymore};
// The machete's own points in its mesh (kMachete above; knifehand.h has the knife's): its tip, its pommel, its grip's middle (y -0.0594 to +0.0913) and
// its guard's middle (y -0.0651 to -0.0594), all on its blade's line (x and z 0).
inline constexpr float kMacheteTip[3] = {0.0f, -0.3257f, 0.0f};
inline constexpr float kMachetePommel[3] = {0.0f, 0.0913f, 0.0f};
inline constexpr float kMacheteGripMiddle[3] = {0.0f, 0.01595f, 0.0f};
inline constexpr float kMacheteGuard[3] = {0.0f, -0.06225f, 0.0f};

// The game's own hold on the knife: its frame on the game's right PALM (the gloves' bone 32, knifehand.h's kAnchor), the right palm's middle on it and
// its tip in the hand, at rest, frame-paired (the knife's colour draw and the gloves' colour draw of the same frame: weapon.txt "knifehold N", whose
// "Knife hold: at rest" line prints this row's numbers as they go here), and the farthest it went on the palm through a slash; then the verdicts.
// knifehand.h draws the hold from the game's own bones (its rest on the palm: the knife held still in the hand, knifehand.h's Steady), never from a
// guess: these numbers are the evidence it was looked at, and the gate ("knifehand 1", the default, draws it only measured, its path recorded and
// approved: HoldReady; "knifehand test" runs it for the measuring sessions whatever the row says).
//   measured  the rest from the game, frame-paired: here from the second session's recording (2026-12-02, build\survey\s2_knife_allrec14.bin, 1007
//             frames paired by their frame numbers, offline: 185 idle frames, the knife on the palm within 0.07 mm and 0.001 degrees of this rest; on
//             the wrist bone 37 it swayed 1.5 mm and 1.2 degrees, any two frames 2.9 mm and 2.2 degrees apart: why the hold is taken on the palm);
//             weapon.txt "knifehold" prints the same numbers live, within 2 mm and 1 degree (docs/research/knife.md 4.4 step 3)
//   path      the slash's path on the palm recorded (kSlashPath below): the game's own slash moves the knife in the fingers (up to 147 mm off the palm
//             for a frame or two); it's the record the owner judged against: the knife stays at its rest in the hand through the slash since
//             2026-12-02 evening ("I want my knife to be in my hand no matter what": knifehand.h's Steady)
//   approved  the owner's own look in the headset (approval below): the knife in the right hand at the controller, the game's own hand on it, taken on
//             its palm. It replaced the three judges of docs/research/knife.md 4.4 step 7 (the owner is the judge: tracked-hands-always, 2026-12-02)
struct Hold {
    bool measured;            // the rest below comes from the game, frame-paired
    bool path;                // ... and the slash's path on the palm is recorded (kSlashPath)
    bool approved;            // the knife in the hand approved (approval: by whom, when, what was seen)
    float rel[12];            // the knife's frame on the game's right palm, 3x4 rows (rotation | translation), the gloves' bind space, m
    float palmOnKnife[3];     // the right palm's middle on the knife's frame (x, y along the blade's back to the pommel, z), m
    float tipInHand[3];       // the knife's tip on the palm's frame, m
    float slashMm, slashDeg;  // the farthest the knife's frame went on the palm through the slashes recorded (mm, degrees)
    const char* where;        // the session it was measured in (level, checkpoint, date)
    const char* approval;     // who approved it, when, and what they saw (null: not approved)
};
constexpr Hold kHold = {true,
                        true,
                        true,
                        {0.3870f, 0.5047f, 0.7717f, -0.5343f, 0.7370f, 0.3336f, -0.5878f, 1.0666f, -0.5541f, 0.7962f, -0.2428f, 0.2050f},
                        {0.0879f, -0.0082f, -0.0007f},
                        {-0.6579f, 0.9849f, 0.0100f},
                        147.0f,
                        25.5f,
                        "Uprising, SaveAfterIntro, 2026-12-02, DLL 96ba2a3: build\\survey\\s2_knife_allrec14.bin, frame-paired offline (two slashes, one F)",
                        "the owner's look in the headset, 2026-12-02 ~17:30 (Uprising's start, main 866f5f9, weapon.txt knifehand test written live, the "
                        "knife in the right hand): \"the placement looks good\" (the one note: the fingers to grip the handle tighter: kGrip below)"};
// The knife in the hand may be drawn for players ("knifehand 1", the default): the hold measured, its path recorded, approved.
constexpr bool HoldReady() {
    return kHold.measured && kHold.path && kHold.approved;
}

// The game's own slash, the knife on its palm frame by frame from the press's frame (72 a second: frame k is k / 72 s after it): its grip's middle and
// its tip moved from the rest (mm) and its turn (degrees). The first slash of the second session's recording (the press at 2674 ms, its frame 62480;
// the second, at 10963 ms, the same path a frame earlier: up to 147.5 mm and 23.9 degrees). What it shows: frames 5-6 (+70-90 ms) the knife 12-14 cm
// off the palm with only 9-10 degrees of turn while the arm sweeps 13-29 cm a frame (the game's knife and hand palettes a fraction of a frame apart),
// 1-22 mm through the strike; frames 34-35 (+470-490 ms) the same jump into the recovery (14 cm, 18-25.5 degrees); then the recovery itself: the knife
// 7 cm along the palm, coming back 2 mm a frame while it turns up to 24 degrees about its grip (the tip 11 cm), back within 2 degrees by frame 82
// (+1.1 s) and within 0.1 degree by frame 107. The hand follows it as the game draws it; the films judge whether it shows (knife.md 4.4 step 5).
struct PathPoint {
    float gripMm, tipMm, deg;
};
inline constexpr PathPoint kSlashPath[] = {
    {0.0f, 0.0f, 0.00f},       {0.0f, 0.0f, 0.00f},     {0.0f, 0.0f, 0.00f},     {0.0f, 0.0f, 0.00f},     {0.0f, 0.0f, 0.00f},     {118.2f, 121.3f, 9.28f},
    {136.0f, 130.5f, 10.06f},  {4.8f, 4.9f, 0.14f},     {14.1f, 14.3f, 0.38f},   {2.1f, 2.1f, 0.06f},     {20.8f, 21.6f, 0.81f},   {15.3f, 15.7f, 0.57f},
    {10.3f, 10.2f, 0.20f},     {16.9f, 16.7f, 0.30f},   {1.3f, 1.2f, 0.02f},     {21.7f, 21.7f, 0.29f},   {11.1f, 11.1f, 0.15f},   {14.9f, 15.0f, 0.16f},
    {16.0f, 16.2f, 0.19f},     {2.9f, 3.3f, 0.22f},     {7.4f, 8.7f, 0.57f},     {1.5f, 1.8f, 0.12f},     {4.5f, 5.0f, 0.19f},     {3.0f, 3.4f, 0.13f},
    {1.2f, 1.3f, 0.06f},       {1.9f, 2.2f, 0.11f},     {0.1f, 0.1f, 0.01f},     {1.4f, 1.6f, 0.05f},     {0.7f, 0.7f, 0.03f},     {1.5f, 1.6f, 0.07f},
    {1.6f, 1.6f, 0.07f},       {0.3f, 0.4f, 0.04f},     {0.9f, 1.1f, 0.11f},     {0.1f, 0.1f, 0.02f},     {141.3f, 134.7f, 25.50f}, {86.4f, 95.6f, 18.07f},
    {71.9f, 72.4f, 1.76f},     {70.0f, 70.9f, 2.21f},   {68.1f, 69.4f, 2.68f},   {66.3f, 68.4f, 3.43f},   {64.4f, 67.5f, 4.11f},   {62.7f, 67.0f, 4.86f},
    {60.8f, 66.7f, 5.69f},     {58.8f, 66.6f, 6.47f},   {57.0f, 66.9f, 7.35f},   {54.9f, 67.5f, 8.14f},   {53.2f, 68.3f, 8.98f},   {51.3f, 69.5f, 9.83f},
    {49.2f, 70.9f, 10.73f},    {47.4f, 72.5f, 11.58f},  {45.5f, 74.3f, 12.33f},  {43.7f, 76.1f, 13.21f},  {41.7f, 78.3f, 14.01f},  {39.8f, 80.0f, 14.78f},
    {37.7f, 82.5f, 15.65f},    {35.3f, 85.0f, 16.55f},  {33.4f, 87.5f, 17.36f},  {31.7f, 89.9f, 18.00f},  {29.9f, 91.4f, 18.67f},  {28.0f, 94.7f, 19.36f},
    {26.8f, 95.6f, 19.82f},    {25.1f, 97.6f, 20.40f},  {23.4f, 100.0f, 20.87f}, {22.1f, 101.2f, 21.35f}, {20.1f, 103.3f, 21.85f}, {18.5f, 105.2f, 22.30f},
    {16.8f, 106.6f, 22.70f},   {14.8f, 108.0f, 23.08f}, {13.3f, 109.2f, 23.39f}, {11.5f, 109.7f, 23.62f}, {9.7f, 110.4f, 23.85f},  {7.9f, 110.7f, 23.97f},
    {6.7f, 109.0f, 23.72f},    {5.5f, 106.5f, 23.23f},  {4.4f, 102.2f, 22.30f},  {3.7f, 93.9f, 20.58f},   {2.8f, 86.1f, 18.83f},   {2.4f, 72.5f, 15.94f},
    {1.8f, 59.8f, 13.21f},     {1.4f, 48.4f, 10.73f},   {1.1f, 33.1f, 7.44f},    {0.7f, 21.9f, 5.08f},    {0.5f, 13.2f, 3.28f},    {0.2f, 4.6f, 1.77f},
    {0.2f, 2.4f, 1.50f},       {0.2f, 0.3f, 1.32f},     {0.2f, 2.1f, 1.34f},     {0.1f, 2.1f, 1.25f},     {0.1f, 2.0f, 1.17f},     {0.1f, 1.9f, 1.09f},
    {0.1f, 1.7f, 0.99f},       {0.1f, 1.6f, 0.90f},     {0.2f, 1.5f, 0.81f},     {0.2f, 1.3f, 0.71f},     {0.3f, 1.2f, 0.62f},     {0.3f, 1.1f, 0.54f},
    {0.2f, 0.9f, 0.47f},       {0.2f, 0.8f, 0.40f},     {0.2f, 0.7f, 0.34f},     {0.1f, 0.6f, 0.29f},     {0.1f, 0.5f, 0.24f},     {0.1f, 0.4f, 0.20f},
    {0.1f, 0.3f, 0.17f},       {0.1f, 0.3f, 0.13f},     {0.1f, 0.2f, 0.10f},     {0.1f, 0.1f, 0.06f},     {0.1f, 0.1f, 0.05f},     {0.1f, 0.1f, 0.03f},
};
constexpr int kSlashPathFrames = static_cast<int>(sizeof(kSlashPath) / sizeof(kSlashPath[0]));
constexpr int kSlashPressFrame = 62480, kSlashPressMs = 2674;  // (where in the recording: its first slash's press, by SendInput)

// What only the game in play (or the owner) gives, with where it comes from. Each false until its recording fills it in here. Uprising's run of
// 2026-12-02 (build\handover\UPRISING_RUN_2026-12-02.md: drawscan 90, allrec 14 with two slashes and one F, the knife alone at SaveAfterIntro) gave the
// draws, the frame bone and the slash.
struct Owed {
    const char* what;
    const char* from;
    bool measured;
};
constexpr Owed kOwed[] = {
    {"the knife's first-person draws as the game binds them (their start, vertex offset and palette)",
     "measured 2026-12-02 in Uprising (drawscan 90): colour 4380 from 0 (stride 48, stencil 32, 60 bones), depth 6000 from 6300 (stride 16), the tags 1620 "
     "from 4380 and their chain 300 from 6000 (knifehand.h kDraws)",
     true},
    {"its frame bone in those draws", "measured 2026-12-02: palette bone 0 in the colour and the depth draw (bone 1 stale, its place jumping 1.8 m)", true},
    {"the game's own right hand on its grip (the knife's frame on the game's right palm, frame-paired: its rest and its slash's path)",
     "measured 2026-12-02 from the second session's recording (build\\survey\\s2_knife_allrec14.bin, frame-paired offline): kniferows.h kHold and "
     "kSlashPath; weapon.txt knifehold confirms it live (docs/research/knife.md 4.4)",
     kHold.measured && kHold.path},
    {"the slash's path and how long Fire with the knife is busy",
     "measured 2026-12-02 (allrec 14): moving 50-100 ms after the press, sweeping right to left from 0.63 m right to 0.30 m left, busy from 385 to 665 ms, "
     "at rest again at 1.46 s",
     true},
    {"a swing's speed that is a stab, not a hand moved about",
     "a recording of real swings in the headset (the controller's own speed: knifeswing.h's \"Knife: a move\" lines, docs/research/knife.md's runbook)",
     false},
    {"where the knife is kept on the body",
     "the owner's decision, 2026-12-09 (after Operation Guillotine's bathroom fight): the left rib cage (knifehip.h; the left hip or waist from "
     "2026-11-30)",
     true},
};
constexpr int kOwedCount = static_cast<int>(sizeof(kOwed) / sizeof(kOwed[0]));
constexpr int kOwedHand = 2, kOwedSwing = 4, kOwedPlace = 5;  // (the game's hand on it; the swing's speed; the body's place)

static_assert(!kHold.approved || kHold.approval, "an approved hold says who approved it");

// The game's own right hand on the knife at idle, on its palm (each of the gloves' bones 23-44 as inverse(bone 32) * bone, the palm's own entry the
// identity; the left hand's is this mirrored, handpose::RightToLeft): the second session's recording, its 185 idle frames, frame-paired, their mean,
// each bone made rigid again (tools/knifegrip.cpp --rows; at idle the game's fingers stay on the palm within 0.07 mm). With kHold's rest it is the
// hold the knife is drawn with while it's in a hand (knifehand.h's Steady: "I want my knife to be in my hand no matter what", the owner 2026-12-02):
// the game's own idle hold, never its slash's moves in the fingers. knifehandtest R3 reads it again from the recording.
inline constexpr float kHoldHand[22][12] = {
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 23
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 24
    {0.712897f, -0.430883f, 0.553279f, 0.182317f, 0.652203f, 0.697308f, -0.297310f, 0.756625f, -0.257699f, 0.572801f, 0.778132f, -0.713002f},  // 25
    {0.709981f, -0.459102f, 0.533996f, 0.216533f, 0.675418f, 0.658572f, -0.331804f, 0.817949f, -0.199343f, 0.596245f, 0.777660f, -0.705837f},  // 26
    {0.684030f, -0.461427f, 0.564968f, 0.199956f, 0.676741f, 0.690500f, -0.255405f, 0.766677f, -0.272259f, 0.557042f, 0.784589f, -0.706694f},  // 27
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 28
    {0.627733f, -0.489963f, 0.604886f, 0.198382f, 0.744241f, 0.605517f, -0.281877f, 0.897091f, -0.228159f, 0.627125f, 0.744754f, -0.751615f},  // 29
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 30
    {-0.440767f, 0.141720f, 0.886363f, -1.161193f, 0.676408f, -0.596699f, 0.431767f, 1.939287f, 0.590082f, 0.789852f, 0.167144f, -0.301497f},  // 31
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 32
    {-0.325491f, -0.005406f, 0.945530f, -0.939623f, 0.886438f, -0.349755f, 0.303149f, 1.844540f, 0.329065f, 0.936826f, 0.118634f, -0.608619f},  // 33
    {0.246753f, -0.455245f, 0.855491f, -0.113681f, 0.962377f, 0.218756f, -0.161172f, 1.404191f, -0.113771f, 0.863075f, 0.492096f, -0.878468f},  // 34
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 35
    {0.987678f, 0.058576f, 0.145125f, -0.103518f, -0.077366f, 0.988827f, 0.127422f, -0.052814f, -0.136039f, -0.137079f, 0.981174f, 0.092182f},  // 36
    {0.966627f, -0.251909f, -0.046634f, 0.272752f, 0.255756f, 0.959458f, 0.118449f, 0.156622f, 0.014905f, -0.126423f, 0.991864f, 0.150602f},  // 37
    {-0.238657f, -0.177719f, 0.954704f, -0.729380f, 0.910208f, -0.383596f, 0.156128f, 1.928614f, 0.338473f, 0.906240f, 0.253309f, -0.592752f},  // 38
    {0.965741f, 0.183324f, -0.183673f, -0.163302f, -0.246965f, 0.866630f, -0.433543f, 0.148736f, 0.079698f, 0.464052f, 0.882216f, -0.436437f},  // 39
    {-0.463972f, 0.316486f, 0.827385f, -1.341920f, 0.668794f, -0.487329f, 0.561449f, 1.786370f, 0.580900f, 0.813847f, 0.014443f, -0.287891f},  // 40
    {-0.226808f, -0.124147f, 0.965995f, -0.781403f, 0.951897f, -0.238080f, 0.192901f, 1.793012f, 0.206036f, 0.963278f, 0.172173f, -0.706398f},  // 41
    {-0.281028f, -0.057823f, 0.957956f, -0.888667f, 0.889241f, -0.391097f, 0.237262f, 1.903148f, 0.360934f, 0.918531f, 0.161328f, -0.561693f},  // 42
    {-0.442047f, 0.267747f, 0.856099f, -1.293203f, 0.642255f, -0.571789f, 0.510456f, 1.869031f, 0.626182f, 0.775480f, 0.080796f, -0.234386f},  // 43
    {0.893938f, -0.392293f, -0.216751f, 0.420422f, 0.433257f, 0.880176f, 0.193854f, 0.323635f, 0.114732f, -0.267202f, 0.956786f, 0.364778f},  // 44
};

// The game's own hold made firmer (the owner, 2026-12-02 ~17:30, the knife in his right hand in the headset: "have the fingers really grip the grip of
// the knife"): each finger of the game's idle hold turned at its three joints (degrees towards the palm, negative opening it; the thumb's base,
// knuckle and last joint, the others' knuckle, middle and last joint) about the right glove's own joints and axes (handpose::BendRightJoints), the
// left hand's the same mirrored. Fitted by tools/knifegrip.cpp on the game's own meshes: the right glove (the gloves' colour draw dumped in the game,
// build\mesh_13755_15051_*), the knife (gamesounds --mesh weapons/knife/knife_1p_mesh) and the game's idle hold of the second session's recording
// (its 185 idle frames, the hand and the knife on the palm), each finger's middle and last segments brought onto the handle's surface, into it never
// more than 1.5 mm (the glove's skin pressing), its first segment never deeper than the game's own, the knuckles turned 4 degrees at most, the thumb's
// base the game's. What the game's own hold has (before): the handle runs through the base of the fingers, the palm 10 mm and each finger's first
// segment 7-10 mm into it (inside the fist, unseen), the rest of each finger 2-12 mm off it and the thumb's tip 53 mm off (what the owner saw).
// knifehandtest F1 measures it again on the same meshes (SKIP without them), F2 the bend as drawn, S1 its wiring.
struct Grip {
    float bend[5][3];    // degrees at each joint, from the palm out: [0] the thumb ... [4] the little finger
    float before[5][3];  // each segment's nearest skin to the knife's surface in the game's own idle hold, mm (negative: into it)
    float after[5][3];   // ... made firmer
    const char* how;
};
constexpr Grip kGrip = {{{0.00f, -10.25f, 59.50f}, {-3.50f, 10.25f, 5.25f}, {3.25f, 11.25f, -4.75f}, {1.25f, 19.00f, -30.00f}, {1.25f, 29.25f, 13.75f}},
                        {{-0.2f, 0.0f, 52.6f}, {-9.6f, -0.1f, 3.6f}, {-7.0f, 5.2f, 5.8f}, {-7.9f, 6.4f, 7.4f}, {-9.5f, 1.9f, 12.4f}},
                        {{-0.2f, 0.5f, -0.9f}, {-9.0f, -1.0f, -0.0f}, {-7.4f, 0.3f, -1.0f}, {-8.5f, 1.4f, -0.9f}, {-9.4f, -1.0f, -0.0f}},
                        "tools/knifegrip.cpp, 2026-12-02: the right glove's dump, the knife's mesh from the game's files, the second session's idle hold"};
// Each finger's middle and last segments on the handle (within 1.5 mm off or into it), its first never deeper than the game's own less 1 mm.
constexpr bool GripHolds() {
    for (int f = 0; f < 5; ++f) {
        for (int s = 1; s < 3; ++s)
            if (kGrip.after[f][s] > 1.5f || kGrip.after[f][s] < -1.5f)
                return false;
        if (kGrip.after[f][0] < kGrip.before[f][0] - 1.0f)
            return false;
    }
    return true;
}
static_assert(GripHolds(), "kGrip: every finger's middle and last segments on the handle");

// ---- The machete in the hand: Dima's, in Comrades (docs/research/knife.md section 9) ----
// Comrades is played as Dima (his kit: slot 0 the AS Val, 1 the AKS-74u, 6 the M67, 7 the machete), and the machete is his knife there. The game's own
// hold on it was recorded in the game on 2026-12-09 (og_Save_IntroStart: build\survey\Machete_idle_slash.bin, the machete up at rest, then a slash by
// Fire) and its draws measured by a draw scan with it up (build\survey\Machete_draws.txt: its colour draw 3990 indices from 0, stride 48, stencil 32,
// and its depth pass 3990 from 3990, stride 16, the machete's frame on palette bone 0 in both: knifehand.h kDraws). Every machete colour draw of the
// recording paired offline with Dima's hands' row of its own frame (his gloves' draw made into the Marines' gloves' row as skin.cpp's DrawDimaArms
// makes it, paired as DrawKnifePart pairs: the row read before the machete's colour draw in the same frame): 860 frames of 860, 306 of them idle
// before the slash. What it shows: the game holds the machete with the knife's own animation. On the palm its rest is the knife's kHold within
// 0.062 mm and 0.000 degrees, and its fingers kHoldHand's within 0.001 mm and 0.028 degrees (the wrist 37 and the cuff 44 differ 1-1.6 mm: the arm's,
// not the hand on the handle). Its rows are its own all the same (tools/knifegrip.cpp --machete prints them: its rest, its slash, its hand), and its
// grip is fitted on Dima's own hand and the machete's own handle, thicker than the knife's (kMacheteGrip below).
//
// THE ONE SWITCH: kMacheteApproval. Null: not approved (the owner hasn't seen it in the headset yet), and with no weapon.txt line the machete is the
// game's own as before (Dima's own empty hands at the controllers with it up, its draws left out: skin.cpp's MacheteOnDima; the rib cage refuses it,
// said). weapon.txt "machetehand 1" draws it in the hand that holds it for the films whatever this says; "machetehand 0" never. Once the owner has
// looked at the pictures (docs/research/knife.md 9.4) his words go here (who, when, what he saw): the machete in the hand for every player, drawn,
// taken and put back at the left rib cage as the knife.
constexpr const char* kMacheteApproval = nullptr;
// The game's own hold on the machete, as kHold's on the knife (its frame on the game's right palm, the palm's middle on it, its tip in the hand, the
// farthest it went on the palm through the first slash): the recording's 306 idle frames' mean, on the palm within 0.077 mm and 0.028 degrees of it.
constexpr Hold kMacheteHold = {true,
                               true,
                               kMacheteApproval != nullptr,
                               {0.3871f, 0.5047f, 0.7717f, -0.5343f, 0.7370f, 0.3336f, -0.5878f, 1.0666f, -0.5541f, 0.7963f, -0.2428f, 0.2050f},
                               {0.0879f, -0.0082f, -0.0007f},
                               {-0.6987f, 0.9579f, -0.0543f},
                               144.5f,
                               26.96f,
                               "Comrades, og_Save_IntroStart, 2026-12-09: build\\survey\\Machete_idle_slash.bin, frame-paired offline (Dima's hands' row as "
                               "DrawDimaArms makes it: 860 machete frames of 860 paired, 306 idle)",
                               kMacheteApproval};
// The machete in the hand may be drawn for players with no weapon.txt line: its hold measured, its path recorded, approved (kMacheteApproval).
constexpr bool MacheteHoldReady() {
    return kMacheteHold.measured && kMacheteHold.path && kMacheteHold.approved;
}
// The game's own slash with the machete on its palm, frame by frame from the slash's first move (the press itself isn't in the recording's lines: its
// first move at 4344 ms, frame 141241; 72 frames a second): its grip's middle and its tip moved from the rest (mm) and its turn (degrees), the first
// slash till the machete is back at its rest (frame 101: within 0.2 mm and 0.05 degrees). The knife's slash again (kSlashPath): frames 0-1 the strike's
// jump (10-14 cm off the palm, 8-11 degrees), 1-22 mm through the strike, frames 28-30 the recovery's jump (15 cm, 27 degrees), then the drift along the
// palm turning up to 24 degrees (the tip 14 cm), back within 2 degrees by frame 79 (+1.1 s). Held still in the hand all the same (knifehand.h's Steady):
// this is the record, as the knife's.
inline constexpr PathPoint kMacheteSlashPath[] = {
    {141.0f, 142.7f, 10.91f}, {108.2f, 101.0f, 7.88f}, {8.9f, 9.1f, 0.25f},     {13.0f, 13.3f, 0.34f},   {1.5f, 1.6f, 0.06f},     {22.0f, 23.2f, 0.84f},
    {10.6f, 11.0f, 0.39f},   {13.9f, 13.7f, 0.26f},   {14.8f, 14.5f, 0.25f},   {8.2f, 8.2f, 0.12f},     {22.1f, 22.1f, 0.32f},   {4.8f, 4.8f, 0.07f},
    {17.5f, 17.8f, 0.21f},   {12.2f, 12.5f, 0.16f},   {4.7f, 5.6f, 0.35f},     {7.0f, 8.6f, 0.53f},     {0.4f, 0.5f, 0.03f},     {4.7f, 5.5f, 0.20f},
    {2.1f, 2.5f, 0.10f},     {1.6f, 1.9f, 0.08f},     {1.7f, 2.0f, 0.09f},     {0.5f, 0.6f, 0.03f},     {1.5f, 1.7f, 0.06f},     {0.3f, 0.3f, 0.00f},
    {1.7f, 1.8f, 0.07f},     {1.3f, 1.4f, 0.05f},     {0.6f, 0.7f, 0.06f},     {0.9f, 1.1f, 0.10f},     {13.5f, 13.1f, 2.33f},   {147.2f, 157.8f, 26.96f},
    {64.9f, 88.2f, 13.24f},  {71.6f, 72.4f, 1.83f},   {69.8f, 71.1f, 2.28f},   {67.8f, 70.0f, 2.83f},   {66.0f, 69.6f, 3.57f},   {64.1f, 69.2f, 4.23f},
    {62.4f, 69.6f, 5.04f},   {60.5f, 70.3f, 5.81f},   {58.5f, 71.4f, 6.64f},   {56.8f, 73.0f, 7.48f},   {54.7f, 74.8f, 8.24f},   {53.0f, 77.1f, 9.15f},
    {51.0f, 79.8f, 9.97f},   {49.1f, 82.6f, 10.83f},  {47.3f, 85.7f, 11.67f},  {45.3f, 88.9f, 12.47f},  {43.4f, 92.3f, 13.35f},  {41.4f, 96.1f, 14.14f},
    {39.4f, 99.3f, 14.98f},  {37.6f, 103.0f, 15.76f}, {35.7f, 106.2f, 16.47f}, {33.9f, 109.4f, 17.19f}, {32.2f, 113.6f, 17.89f}, {30.4f, 115.7f, 18.53f},
    {28.5f, 119.8f, 19.22f}, {27.0f, 122.5f, 19.81f}, {25.2f, 125.3f, 20.39f}, {23.4f, 128.9f, 20.96f}, {21.9f, 131.0f, 21.44f}, {19.8f, 134.2f, 21.98f},
    {18.4f, 136.4f, 22.39f}, {16.7f, 138.4f, 22.78f}, {14.9f, 140.4f, 23.14f}, {13.3f, 141.9f, 23.44f}, {11.5f, 142.7f, 23.65f}, {9.9f, 143.7f, 23.87f},
    {8.3f, 144.1f, 23.97f},  {6.9f, 141.9f, 23.70f},  {5.6f, 138.9f, 23.23f},  {4.7f, 134.1f, 22.42f},  {3.7f, 123.2f, 20.68f},  {3.0f, 112.6f, 18.86f},
    {2.4f, 96.9f, 16.29f},   {1.7f, 80.1f, 13.53f},   {1.3f, 63.9f, 10.84f},   {1.0f, 46.2f, 7.94f},    {0.7f, 30.8f, 5.45f},    {0.5f, 19.3f, 3.60f},
    {0.3f, 8.1f, 2.01f},     {0.2f, 2.7f, 1.46f},     {0.1f, 0.9f, 1.31f},     {0.1f, 2.9f, 1.31f},     {0.0f, 2.7f, 1.23f},     {0.0f, 2.6f, 1.14f},
    {0.0f, 2.4f, 1.04f},     {0.1f, 2.1f, 0.95f},     {0.1f, 2.0f, 0.85f},     {0.2f, 1.8f, 0.75f},     {0.2f, 1.6f, 0.66f},     {0.2f, 1.4f, 0.57f},
    {0.2f, 1.2f, 0.49f},     {0.2f, 1.1f, 0.43f},     {0.1f, 0.9f, 0.36f},     {0.1f, 0.8f, 0.33f},     {0.1f, 0.7f, 0.28f},     {0.1f, 0.6f, 0.23f},
    {0.1f, 0.5f, 0.19f},     {0.1f, 0.4f, 0.16f},     {0.1f, 0.3f, 0.13f},     {0.1f, 0.3f, 0.08f},     {0.1f, 0.2f, 0.06f},     {0.1f, 0.2f, 0.03f},
};
constexpr int kMacheteSlashPathFrames = static_cast<int>(sizeof(kMacheteSlashPath) / sizeof(kMacheteSlashPath[0]));
constexpr int kMacheteSlashFrame = 141241, kMacheteSlashMs = 4344;  // (where in the recording: its first slash's first move)
// The game's own right hand on the machete at idle, on its palm, as kHoldHand on the knife (each of the gloves' bones 23-44 as inverse(bone 32) * bone,
// the palm's own entry the identity; the left hand's this mirrored): the recording's 306 idle frames, frame-paired, their mean, each bone made rigid
// again (tools/knifegrip.cpp --machete --rows). The knife's own hand within 0.001 mm and 0.028 degrees but for the wrist 37 and the cuff 44.
inline constexpr float kMacheteHoldHand[22][12] = {
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 23
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 24
    {0.712897f, -0.430883f, 0.553279f, 0.182317f, 0.652203f, 0.697308f, -0.297310f, 0.756625f, -0.257700f, 0.572801f, 0.778132f, -0.713002f},  // 25
    {0.709981f, -0.459102f, 0.533996f, 0.216533f, 0.675418f, 0.658572f, -0.331804f, 0.817949f, -0.199343f, 0.596245f, 0.777660f, -0.705837f},  // 26
    {0.684030f, -0.461427f, 0.564968f, 0.199956f, 0.676741f, 0.690500f, -0.255405f, 0.766677f, -0.272259f, 0.557042f, 0.784589f, -0.706694f},  // 27
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 28
    {0.627733f, -0.489963f, 0.604886f, 0.198382f, 0.744241f, 0.605517f, -0.281877f, 0.897091f, -0.228159f, 0.627125f, 0.744754f, -0.751615f},  // 29
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 30
    {-0.440767f, 0.141721f, 0.886363f, -1.161193f, 0.676408f, -0.596699f, 0.431767f, 1.939287f, 0.590082f, 0.789852f, 0.167144f, -0.301497f},  // 31
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 32
    {-0.325490f, -0.005406f, 0.945530f, -0.939623f, 0.886438f, -0.349755f, 0.303149f, 1.844540f, 0.329065f, 0.936826f, 0.118634f, -0.608618f},  // 33
    {0.246753f, -0.455245f, 0.855491f, -0.113681f, 0.962377f, 0.218756f, -0.161172f, 1.404191f, -0.113771f, 0.863075f, 0.492096f, -0.878468f},  // 34
    {1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f, 0.000000f, 0.000000f, 0.000000f, 1.000000f, 0.000000f},  // 35
    {0.987678f, 0.058576f, 0.145125f, -0.103518f, -0.077366f, 0.988827f, 0.127422f, -0.052814f, -0.136039f, -0.137079f, 0.981174f, 0.092182f},  // 36
    {0.966419f, -0.252916f, -0.045481f, 0.273591f, 0.256620f, 0.959131f, 0.119221f, 0.157298f, 0.013469f, -0.126888f, 0.991826f, 0.150396f},  // 37
    {-0.238657f, -0.177718f, 0.954704f, -0.729380f, 0.910208f, -0.383596f, 0.156128f, 1.928614f, 0.338473f, 0.906240f, 0.253309f, -0.592752f},  // 38
    {0.965741f, 0.183324f, -0.183673f, -0.163302f, -0.246965f, 0.866630f, -0.433543f, 0.148736f, 0.079698f, 0.464052f, 0.882216f, -0.436437f},  // 39
    {-0.463972f, 0.316486f, 0.827385f, -1.341920f, 0.668794f, -0.487329f, 0.561449f, 1.786370f, 0.580900f, 0.813847f, 0.014443f, -0.287891f},  // 40
    {-0.226808f, -0.124147f, 0.965995f, -0.781403f, 0.951897f, -0.238080f, 0.192901f, 1.793012f, 0.206036f, 0.963278f, 0.172173f, -0.706398f},  // 41
    {-0.281028f, -0.057823f, 0.957956f, -0.888667f, 0.889241f, -0.391097f, 0.237262f, 1.903148f, 0.360934f, 0.918531f, 0.161328f, -0.561693f},  // 42
    {-0.442047f, 0.267747f, 0.856099f, -1.293203f, 0.642255f, -0.571789f, 0.510456f, 1.869031f, 0.626182f, 0.775480f, 0.080796f, -0.234386f},  // 43
    {0.893607f, -0.393527f, -0.215877f, 0.421498f, 0.434309f, 0.879514f, 0.194503f, 0.324803f, 0.113325f, -0.267567f, 0.956852f, 0.364455f},  // 44
};
// The game's own hold on the machete made firmer, as kGrip on the knife: fitted by tools/knifegrip.cpp --machete on Dima's own right hand from the
// game's files (characters/arms/arms1p_ru/arms1p_rus_mesh: his gloves' draw 9684 from 6759 and his bare fingers' 4890 from 16443, the hand drawn on his
// levels, at its own width, the fingers whole), the machete's own mesh (weapons/machete/machete_1p_mesh) and the idle hold above. What the game's own
// hold has (before): the handle, thicker than the knife's, through the base of the fingers, the palm 15.6 mm and the fingers' first segments 10-14 mm
// into it (inside the fist, unseen: the knife's 10 and 7-10), the four fingers' middle and last segments from 5 mm into it to 6 mm off it, and the
// thumb 11 mm through the pommel's end. Made firmer: the four fingers' middle and last segments on the handle within 1 mm, their first segments no
// deeper than the game's own less 1 mm (the little finger's 0.14 mm deeper); the thumb's base turned 36 degrees (the knife's stays the game's; on the
// machete the thumb can't reach the handle without it: bent at its other two joints alone it stood out of the fist) and its middle and last segments on
// the handle within 1 mm, over the pommel's side; the palm no deeper (15.2 mm: the thumb's base turned moves the skin at its root half a millimetre
// out). The guard (y -0.0651 to -0.0594) clear: the nearest skin 21.2 mm from it, no vertex of the hand inside it, before and after.
// knifehandtest MA6 measures it again on the same meshes (SKIP without them).
constexpr Grip kMacheteGrip = {
    {{-36.00f, 13.75f, 26.25f}, {-7.50f, 3.50f, 1.25f}, {0.00f, 1.00f, 0.50f}, {1.25f, 8.50f, 0.00f}, {-6.25f, 10.00f, 23.75f}},
    {{-5.4f, -11.0f, -3.4f}, {-14.1f, -4.6f, 1.5f}, {-10.4f, -0.5f, 0.6f}, {-9.6f, 3.1f, 4.5f}, {-13.8f, -2.5f, 5.6f}},
    {{-4.5f, -0.9f, -0.0f}, {-11.9f, -0.9f, -0.0f}, {-10.4f, -0.9f, -0.0f}, {-10.1f, -0.6f, -0.0f}, {-13.9f, -0.9f, -0.0f}},
    "tools/knifegrip.cpp --machete, 2026-12-09: Dima's right hand and the machete from the game's files, the Comrades recording's idle hold"};
// Each finger of the machete's grip on its handle, as GripHolds: its middle and last segments within 1.5 mm off or into it, its first never deeper
// than the game's own less 1 mm (the thumb's too, its base turned).
constexpr bool MacheteGripHolds() {
    for (int f = 0; f < 5; ++f) {
        for (int s = 1; s < 3; ++s)
            if (kMacheteGrip.after[f][s] > 1.5f || kMacheteGrip.after[f][s] < -1.5f)
                return false;
        if (kMacheteGrip.after[f][0] < kMacheteGrip.before[f][0] - 1.0f)
            return false;
    }
    return true;
}
static_assert(MacheteGripHolds(), "kMacheteGrip: every finger's middle and last segments on the handle");
static_assert(!kMacheteHold.approved || kMacheteHold.approval, "an approved hold says who approved it");
static_assert(sizeof(kMacheteHoldHand) == sizeof(kHoldHand), "the machete's hand table is the knife's shape (the gloves' bones 23-44)");

// Which blade's rows (knifehand.h draws either by them): the knife's (Uprising, Night Shift, Guillotine...) or Dima's machete (Comrades).
constexpr const Hold& HoldOf(bool machete) {
    return machete ? kMacheteHold : kHold;
}
constexpr const float (*HandOf(bool machete))[12] {
    return machete ? kMacheteHoldHand : kHoldHand;
}
constexpr const Grip& GripOf(bool machete) {
    return machete ? kMacheteGrip : kGrip;
}

// The first row still unmeasured, or null: every row measured.
inline const Owed* Missing() {
    for (const Owed& o : kOwed)
        if (!o.measured)
            return &o;
    return nullptr;
}
inline bool Ready() {
    return Missing() == nullptr;
}

}  // namespace kniferows
