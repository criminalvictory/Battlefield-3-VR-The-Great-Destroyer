// The guns with a base grip (src/magposes/<gun>_base.h, tools/magfit.cpp base: the magazine's floor plate standing on the palm), each with what the
// checks and the pictures need, without the game: its magazine as tools/magfit.cpp base loads it from the mesh dumps (its draw count@start, its frame
// bone or <bone>@<count>@<start> for a magazine drawn apart, its bone, its other draws "add ..."), its shape's name (build\guns\<shape>.bin), its tables
// (the base grip's and the middle grip's: the middle grip only ever compared, never changed), its row's top and grab (skin.cpp's, the Saiga's
// saiga12krows.h's, the AS Val's asvalrows.h's), the floor plate's middle and the magazine's axis there as the fit found them (k<Gun>BasePlate,
// k<Gun>BasePlateAxis), and the whole gun's draw for pictures (tools/basegripview.cpp). The twelve guns of the first base grip and the AS Val.
// Shared by tools/magbasetest.cpp and tools/basegripview.cpp.

#pragma once

#include <cstring>

#include "../src/asvalrows.h"
#include "../src/handmag.h"
#include "../src/magposes.h"
#include "../src/saiga12krows.h"

namespace magbaserows {

struct Row {
    const char* name;
    const char* shape;
    const char* draw;
    const char* frame;
    int magBone;
    const char* adds;
    const float* baseHold;
    const float (*baseFingers)[12];
    const float* hold;
    const float (*fingers)[12];
    float middle;  // the magazine's middle's x on the frame (handmag::PartMiddle: grab's x)
    float top[3], grab[3];
    const float* plate;
    const float* plateAxis;  // the magazine's axis at the plate, up it
    const char* gunDraw;  // the whole gun's draw (count@start), drawn beside in pictures, and its frame bone
    int gunFrame;
};

inline const Row kRows[] = {
    {"AK-74M", "ak74", "21723", "2", 3, "add 894@22035 0 3 in 21723@0 at 7620", magposes::kAk74BaseHold, magposes::kAk74BaseFingers, magposes::kAk74Hold,
     magposes::kAk74Fingers, 0.0f, {0.0f, -0.002f, 0.417f}, {0.0f, -0.102f, 0.438f}, magposes::kAk74BasePlate, magposes::kAk74BasePlateAxis, "21723", 2},
    {"AEK-971", "aek971", "21585", "4", 0, "", magposes::kAek971BaseHold, magposes::kAek971BaseFingers, magposes::kAek971Hold, magposes::kAek971Fingers, 0.0f,
     {0.0f, 0.014f, 0.415f}, {0.0f, -0.088f, 0.436f}, magposes::kAek971BasePlate, magposes::kAek971BasePlateAxis, "21585", 4},
    {"AN-94", "an94", "16188", "0", 4, "", magposes::kAn94BaseHold, magposes::kAn94BaseFingers, magposes::kAn94Hold, magposes::kAn94Fingers, 0.0f,
     {0.0f, 0.033f, 0.386f}, {0.0f, -0.075f, 0.410f}, magposes::kAn94BasePlate, magposes::kAn94BasePlateAxis, "16188", 0},
    {"RPK-74M", "rpk", "24492", "3", 1, "", magposes::kRpkBaseHold, magposes::kRpkBaseFingers, magposes::kRpkHold, magposes::kRpkFingers, 0.0f,
     {0.0f, 0.013f, 0.414f}, {0.0f, -0.10f, 0.46f}, magposes::kRpkBasePlate, magposes::kRpkBasePlateAxis, "24492", 3},
    {"AKS-74u", "aks74u", "17991", "2", 3, "add 894@18063 0 3", magposes::kAks74uBaseHold, magposes::kAks74uBaseFingers, magposes::kAks74uHold,
     magposes::kAks74uFingers, 0.0f, {0.0f, 0.011f, 0.410f}, {0.0f, -0.092f, 0.430f}, magposes::kAks74uBasePlate, magposes::kAks74uBasePlateAxis, "17991", 2},
    {"G3A3", "g3a3", "23064", "0", 1, "", magposes::kG3a3BaseHold, magposes::kG3a3BaseFingers, magposes::kG3a3Hold, magposes::kG3a3Fingers, 0.0f,
     {0.0f, 0.033f, 0.481f}, {0.0f, -0.055f, 0.450f}, magposes::kG3a3BasePlate, magposes::kG3a3BasePlateAxis, "23064", 0},
    {"KH2002", "kh2002", "15237", "3", 1, "", magposes::kKh2002BaseHold, magposes::kKh2002BaseFingers, magposes::kKh2002Hold, magposes::kKh2002Fingers, 0.0f,
     {0.0f, -0.010f, 0.159f}, {0.0f, -0.060f, 0.150f}, magposes::kKh2002BasePlate, magposes::kKh2002BasePlateAxis, "15237", 3},
    {"M16A4", "m16a4", "17013@312", "4", 2, "", magposes::kM16a4BaseHold, magposes::kM16a4BaseFingers, magposes::kM16a4Hold, magposes::kM16a4Fingers, 0.0f,
     {0.0f, 0.016f, 0.451f}, {0.0f, -0.136f, 0.464f}, magposes::kM16a4BasePlate, magposes::kM16a4BasePlateAxis, "17013@312", 4},
    {"M4A1", "m4a1", "22194@312", "2", 3, "", magposes::kM4a1BaseHold, magposes::kM4a1BaseFingers, magposes::kM4a1Hold, magposes::kM4a1Fingers, 0.0f,
     {0.0f, 0.016f, 0.451f}, {0.0f, -0.133f, 0.461f}, magposes::kM4a1BasePlate, magposes::kM4a1BasePlateAxis, "22194@312", 2},
    {"UMP-45", "ump45", "19314@234", "2", 0, "", magposes::kUmp45BaseHold, magposes::kUmp45BaseFingers, magposes::kUmp45Hold, magposes::kUmp45Fingers, 0.0f,
     {0.0f, 0.027f, 0.436f}, {0.0f, -0.120f, 0.461f}, magposes::kUmp45BasePlate, magposes::kUmp45BasePlateAxis, "19314@234", 2},
    {"Mk11", "mk11", "12456@2214", "0", 3, "add 1902@0 1 3", magposes::kMk11BaseHold, magposes::kMk11BaseFingers, magposes::kMk11Hold, magposes::kMk11Fingers,
     0.0f, {0.0f, -0.026f, 0.450f}, {0.0f, -0.090f, 0.450f}, magposes::kMk11BasePlate, magposes::kMk11BasePlateAxis, "12456@2214", 0},
    {"Saiga 12K", "saiga12k", "1176", "2@14970@0", 0, "add 450@1176 0 0", magposes::kSaiga12kBaseHold, magposes::kSaiga12kBaseFingers,
     magposes::kSaiga12kHold, magposes::kSaiga12kFingers, -0.002f, {saiga12krows::kMag.top[0], saiga12krows::kMag.top[1], saiga12krows::kMag.top[2]},
     {saiga12krows::kMag.grab[0], saiga12krows::kMag.grab[1], saiga12krows::kMag.grab[2]}, magposes::kSaiga12kBasePlate, magposes::kSaiga12kBasePlateAxis, "14970@0", 2},
    {"AS Val", "asval", "15012", "1", 3, "", magposes::kAsValBaseHold, magposes::kAsValBaseFingers, magposes::kAsValHold, magposes::kAsValFingers, 0.0f,
     {asvalrows::kTop[0], asvalrows::kTop[1], asvalrows::kTop[2]}, {asvalrows::kGrab[0], asvalrows::kGrab[1], asvalrows::kGrab[2]}, magposes::kAsValBasePlate,
     magposes::kAsValBasePlateAxis, "15012", 1},
};

// The row's handmag::Gun as far as the grips go (the tables, top, grab, the plate): what handmag::HoldFor, GloveFor, BaseShare and BaseOnPull read.
inline handmag::Gun GunOf(const Row& row) {
    handmag::Gun gun{};
    std::memcpy(gun.top, row.top, sizeof(gun.top));
    std::memcpy(gun.grab, row.grab, sizeof(gun.grab));
    gun.hold = row.hold;
    gun.fingers = row.fingers;
    return handmag::WithBase(gun, row.baseHold, row.baseFingers, row.plate);
}

}  // namespace magbaserows
