// The turn bolt family (the plan of 2026-12-02: "one bolt for the M98B, M40A5 and SV-98"), read from the game's own files (docs/research/m98b.md,
// section 4): each gun's bolt, its handle where it stands out of the gun at rest, the bore it turns about, the magazine's top round it feeds, and what
// the game's own bolt cycle and reloads do with it (their waves). One table, pure, no game: m98brows.h takes the M98B's, and tools/m98btest.cpp holds
// every row's places to that gun's own mesh (gamesounds --mesh) and blueprint: the knob, the bolt's front, the bore and the magazine's top round (M1 the
// M98B's, F1 the M40A5's and the SV-98's: the top round's vertices on Wep_Mag_Ammo plus that bone's rest, roundsRest, against topRound).
//
// What they share, all three, by their files:
//   - the bolt and its handle are one bone, the weapon skeleton's Wep_Slide (bone 4), in the body's draw: the handle turns and travels with the bolt;
//   - the handle stands out of the gun's RIGHT side, its knob a ball below the bore's line, forward of the pistol grip;
//   - the firing data fltSingleFireWithBoltAction: the game's own bolt cycle after each shot (BoltActionTime), held off till the trigger is let go
//     (HoldBoltActionUntilFireRelease) and, zoomed, till the zoom is let go, which it ends (HoldBoltActionUntilZoomRelease, UnZoomOnBoltAction);
//   - that cycle's wave in the same four sounds, in order: the handle turned up (the lugs unlocked), the bolt drawn back to its stop, pushed forward
//     (a round stripped off the magazine), turned down (locked);
//   - the empty reload: the bolt opened first (up and back), the magazine changed, the bolt closed (forward and down); the tactical reload never
//     touches the bolt (its waves);
//   - a round on Wep_Physic1 in the rounds' draw beside the magazine's top round on Wep_Mag_Ammo (the round the animation feeds and throws);
//   - no shell effect in the firing data (the case is the bolt animation's, not the shot's).
// What they don't: their places and sizes (each gun's own numbers below; the cartridges: .338 Lapua Magnum, 7.62x51 NATO, 7.62x54R), their palettes'
// order (the frame bone 3, 3 and 2), the lift (the real guns' lugs: three rows on the 98B and the SV-98, about 60 degrees; two on the M40A5's
// Remington 700 action, about 90: none of it read from the game, the animation curves aren't decoded), their magazines (the M98B's and the M40A5's
// 5 and 10 below the bore, the SV-98's 10).
// So the bolt by hand (src/turnbolt.h) is one module for the three, each with its own numbers; only the M98B is built (Operation Guillotine's bank);
// the M40A5 (Night Shift) and the SV-98 (Kaffarov) get their held rows with their own levels.

#pragma once

namespace turnbolts {

struct Bolt {
    const char* gun;             // its word in the logs
    const char* blueprint;       // its weapon blueprint
    unsigned body;               // its body's colour draw (index count, from 0)
    int frameBone, slideBone, magBone, triggerBone;  // in that draw's palette (gamesounds --mesh's section bone list)
    unsigned depth;              // its depth pass (count, from that count)
    unsigned rounds, roundsStart;  // its rounds' draw (on Wep_Mag_Ammo, then Wep_Physic1)
    float slideRest[3];          // Wep_Slide at rest on the frame (the blueprint's Mesh3pTransforms[4])
    float knobMin[3], knobMax[3];  // the handle where it stands out of the receiver's right (the slide bone's vertices at x < -0.03), at rest
    float boltFront;             // the bolt's front (its face) home, z on the frame: the slide bone's furthest forward
    float bore[2];               // the bore's line (x, y): its firing data's 1p muzzle effect and its barrel
    float boreAt;                // z on the frame where its barrel's slice gives that line (tools/m98btest.cpp F1): clear of its sights and fittings
    float topRound[2];           // the magazine's top round (its draw's bone 0) from its base to its tip, z on the frame
    float roundsRest[3];         // Wep_Mag_Ammo at rest on the frame (the blueprint's Mesh3pTransforms[8]): the top round's vertices are its own plus this
    float boltTime;              // the game's own bolt cycle after each shot (BoltActionTime, s)
    int capacity;                // MagazineCapacity: the magazine and the chambered one
    float speed;                 // InitialSpeed, m/s
    // Its bolt cycle's wave (s): the handle up, the bolt at its stop, forward, down (the loudest 10 ms of each; 0 none).
    const char* boltWave;
    float up, stop, forward, down;
    // Its empty reload's wave: the bolt opened, the magazine out, the fresh one in, the bolt forward, down (s).
    const char* emptyWave;
    float emptyOpen, emptyOut, emptyIn, emptyForward, emptyDown;
    const char* built;           // built (where), or why not yet
};

inline constexpr Bolt kBolts[] = {
    // The M98B (Operation Guillotine's bank, a pickup: its ballistic scope, its flash suppressor and its bipod).
    {"M98B", "weapons/model98b/model_98b", 17274, 3, 2, 0, 1, 17826, 552, 17274, {0.000940968f, -0.00386873f, 0.0314523f},
     {-0.0725f, 0.0365f, 0.4253f}, {-0.0491f, 0.0599f, 0.4470f}, 0.5891f, {0.0f, 0.0730f}, 1.38f, {0.4821f, 0.5816f}, {0.0f, 0.17797f, 0.423608f}, 1.3f, 6,
     650.0f,
     "sound/m98b_reload_bolt_wave", 0.40f, 0.59f, 0.90f, 1.11f,
     "sound/m98b_reload_long_wave", 0.56f, 1.72f, 2.89f, 4.03f, 4.26f, "built: m98brows.h, weapon.txt m98b 1 (its bolt by hand refused till measured)"},
    // The M40A5 (Night Shift's kit, its night scope; two pickups at the overwatch).
    {"M40A5", "weapons/m40a5/m40a5", 14127, 3, 1, 2, 0, 16011, 552, 14127, {-0.000625415f, -0.0365671f, 0.0335933f},
     {-0.0571f, -0.0059f, 0.4027f}, {-0.0306f, 0.0186f, 0.4193f}, 0.5312f, {0.0f, 0.0427f}, 1.10f, {0.4492f, 0.5180f}, {0.0f, 0.131982f, 0.378127f}, 1.1f,
     11, 490.0f,
     "sound/weapons/handheld/m40a5/m40a5_reload_bolt_wave", 0.38f, 0.56f, 0.88f, 0.92f,
     "sound/weapons/handheld/m40a5/m40a5_reload_long_wave", 0.58f, 1.31f, 2.32f, 3.09f, 3.35f, "not yet: Night Shift (its night scope's thermal picture first)"},
    // The SV-98 (Kaffarov's mercenary snipers, rarely within reach; its PKS-07).
    {"SV-98", "weapons/sv98/sv98", 16866, 2, 1, 3, 0, 17598, 678, 16866, {0.0000355911f, -0.0270628f, 0.00585985f},
     {-0.0512f, 0.0192f, 0.3904f}, {-0.0320f, 0.0387f, 0.4099f}, 0.5166f, {0.0f, 0.0498f}, 1.22f, {0.4554f, 0.5463f}, {0.0f, 0.128729f, 0.398204f}, 1.25f,
     11, 520.0f,
     nullptr, 0.0f, 0.0f, 0.0f, 0.0f,
     "sound/weapons/handheld/sv98/sv98_reload_full_wave", 1.00f, 2.20f, 3.05f, 4.07f, 4.23f, "not yet: Kaffarov (the rare two, the plan's last)"},
};

inline const Bolt* For(const char* gun) {
    if (!gun)
        return nullptr;
    for (const Bolt& b : kBolts) {
        const char* a = b.gun;
        const char* c = gun;
        while (*a && *a == *c)
            ++a, ++c;
        if (!*a && !*c)
            return &b;
    }
    return nullptr;
}

// The bolt's travel the mesh gives: its face from home back behind the magazine's top round's base, so that round can rise in front of it (DERIVED: the
// game's own stroke is in its animation, not decoded).
constexpr float FeedTravel(const Bolt& b) {
    return b.boltFront - b.topRound[0];
}

}  // namespace turnbolts
