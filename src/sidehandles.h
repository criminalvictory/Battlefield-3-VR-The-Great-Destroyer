// The side charging handle family (the plan of 2026-12-02: "one side handle for the SCAR-H, F2000, PDW-R and USAS-12"), read from the game's own files
// (docs/research/scar-h.md, section 4): each gun's handle, which is its Wep_Slide bone in its body's draw (the weapon skeleton's bone 4), where it stands
// out of the gun at rest, and what the game's own reloads do with it. One table, pure, no game: scarhrows.h takes the SCAR-H's, and tools/scarhtest.cpp
// holds every row to that gun's mesh (gamesounds --mesh) and its reload waves.
//
// What they share: a handle forward on the side of the gun, on the slide bone, drawn straight back along the gun by the hand that isn't on the pistol
// grip and let go (handmag's lever block: a knob, a travel, the over or under fist, either hand). What they don't: the SCAR-H's handle rides its bolt
// carrier (one bone with the carrier's side seen in the port) and its bolt holds open on an empty magazine, closed by the bolt release in its own empty
// reload (the handle never pulled there); the F2000's, the PDW-R's and the USAS-12's handles are parts of their own (no carrier on the bone) and their
// own empty reloads pull them, back and home (no hold-open). Their magazines are other blocks too (the catalogue's 4.2): the SCAR-H's a straight box
// ahead of the grip with a button (block C); the F2000's behind the grip, released in the grip and pulled out by hand, and the PDW-R's behind the grip, a
// mesh of its own, a button (both block B, the bullpup reach); the USAS-12's ahead of the grip, a mesh of its own with its shells, a button (block C).
// So the SCAR-H was built first (Guillotine's kit); each of the others gets its held row with its own level (Comrades, Kaffarov), its handle's numbers
// here: the F2000's since 2026-12-09 (Comrades' street, the street guns' lane: f2000rows.h, skin.cpp asserting its knob and rest on this row; its handle
// home 2.96 s into its long wave by its recording's bones, the 3.07 below the bolt's last sound).

#pragma once

namespace sidehandles {

struct Handle {
    const char* gun;           // its word in the logs
    unsigned body;             // its body's colour draw (index count, from 0)
    int slideBone;             // Wep_Slide in that draw's palette (gamesounds --mesh's section bone list)
    float slideRest[3];        // that bone at rest on the frame (the blueprint's Mesh3pTransforms[4])
    float knobMin[3], knobMax[3];  // the handle as it stands out of the gun at rest, on the frame (the slide bone's vertices outside the receiver)
    bool left, right;          // the side(s) it stands out of (+x is the gun's left)
    bool ridesCarrier;         // one bone with the bolt carrier (seen in the port): it moves with the bolt
    bool holdOpen;             // the bolt holds open on an empty magazine (its own empty reload closes it by the release, not the handle)
    double pullFrom, pullTo;   // where its own long (empty) reload's wave pulls the handle back and lets it home (s); 0 0 never
    double longWave;           // that wave's length (s)
    const char* built;         // built (where), or why not yet
};

inline constexpr Handle kHandles[] = {
    // The SCAR-H (Operation Guillotine's kit; Kaffarov): a round knob 9.6 mm across, 1.8 cm out of the receiver's left, on the slide bone with the
    // carrier's side in the port (z 0.3844 to 0.5062). Its long reload: seated 1.57 to 1.70, the bolt home by the release 2.18 to 2.30, no handle.
    {"SCAR-H", 15030, 2, {0.0f, -0.0189412f, 0.152467f}, {0.0114f, 0.0534f, 0.5504f}, {0.0296f, 0.0630f, 0.5599f}, true, false, true, true, 0.0, 0.0, 3.167,
     "built: scarhrows.h, weapon.txt scarh 1"},
    // The F2000 (Comrades' and Kaffarov's drops, Kaffarov's basement): a paddle 3 cm out of the gun's left, forward on its top, a part of its own. Its
    // long reload: the handle back 2.74 to 2.87, home 2.91 to 3.07 (five sharp sounds).
    {"F2000", 18720, 1, {0.0f, -0.0271f, 0.1048f}, {0.0267f, 0.0380f, 0.4979f}, {0.0567f, 0.0617f, 0.5801f}, true, false, false, false, 2.74, 3.07, 4.100,
     "built: f2000rows.h, weapon.txt f2000 1 (off by default till its runbook passes, f2000rows::kOnByDefault; lane-streetguns-1209): by hand on the "
     "held F2000, its magazine behind the grip by its button or by hand along its own reload's way (block B); racked after every empty magazine; "
     "Comrades and Kaffarov"},
    // The PDW-R (Kaffarov's drops): a bar across the gun's front top, out of both sides (3 cm each), a part of its own. Its long reload: the handle back
    // 2.63 to 2.75, home 2.82 to 2.93.
    {"PDW-R", 12336, 1, {0.0042f, -0.0489f, 0.1146f}, {-0.0305f, 0.0191f, 0.5086f}, {0.0301f, 0.0361f, 0.5282f}, true, true, false, false, 2.63, 2.93, 4.167,
     "not yet: a bullpup, its magazine a mesh of its own behind the grip (block B); either side's end taken; racked after every empty magazine; Kaffarov"},
    // The USAS-12 (Kaffarov's basement and drops): a knob 5.4 cm out of its forearm's left, far forward, a part of its own. Its long reload: the knob
    // back 2.48 to 2.66, home 2.97 to 3.11 (its short one ends on a pat at 2.43, no pull).
    {"USAS-12", 14136, 0, {0.0f, -0.0417f, 0.3377f}, {0.0043f, 0.0278f, 0.7339f}, {0.0536f, 0.0425f, 0.7479f}, true, false, false, false, 2.48, 3.11, 4.100,
     "not yet: a shotgun, its box a mesh of its own with its shells (as the Saiga 12K's), a button; the knob racked after every empty box; Kaffarov"},
};

inline const Handle* For(const char* gun) {
    if (!gun)
        return nullptr;
    for (const Handle& h : kHandles) {
        const char* a = h.gun;
        const char* b = gun;
        while (*a && *a == *b)
            ++a, ++b;
        if (!*a && !*b)
            return &h;
    }
    return nullptr;
}

}  // namespace sidehandles
