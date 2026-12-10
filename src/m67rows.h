#pragma once
// The M67's record (docs/research/grenade-hand.md sections 1, 4 and 5): what weapon.txt "grenadeprobe 3" measures once in the game (step M, nobody in the
// headset: build\m67\record.txt) and the build ships to every player, as grenaderows.h holds the fit. Every number says where it comes from; what isn't
// measured yet is OWED, and every rule that needs it reads its flag first: nothing runs from a number not measured.
//   - the game's own grenade drawn in the world (its projectile's draws, every level of detail found): the copy is hidden in the frame it's first drawn
//     near the copy (grenades::NoteGameGrenadeDrawn); none known: hidden at the game's count's drop and a frame (grenadedraw::HideNow's kOutByCount);
//   - the write's lead (the game's tick and its render interpolation): 1/72 s till measured;
//   - "visual" and "deploy": the game's own (nothing written) till steps D and DT measure what writing them does;
//   - the key-to-out times (measured, Uprising's second session 2026-12-02: below);
//   - Layer 2's pieces (the run's first take before the game has drawn its M67: m67kit): the shaders' checksums, the input layout, the textures, the
//     states and the material constants. OWED: Layer 2 is not built till they are (the first take of a run shows no grenade till the game draws its own
//     once: Layer 1, gunhost::KeepAsDrawn).

namespace m67rows {

// ---- The game's grenade in the world (step M's fingerprint search: the world's draws found near the copy from the out on). OWED: none known.
struct Print {
    unsigned count;  // its index count
    unsigned start;  // its first index
    int base;        // its base vertex
};
constexpr bool kPrintMeasured = false;
constexpr Print kProjectile[] = {{0u, 0u, 0}};  // (a row to keep the array whole: kProjectileCount says how many are real)
constexpr int kProjectileCount = 0;
inline bool IsProjectile(unsigned count, unsigned start, int base) {
    for (int k = 0; k < kProjectileCount; ++k)
        if (kProjectile[k].count == count && kProjectile[k].start == start && kProjectile[k].base == base)
            return true;
    return false;
}

// ---- The write's lead (s): the copy's state this far ahead of the frame is what's written (the game spawns its grenade a tick and its render's
// interpolation after the data it read). OWED: a frame (grenadedraw::kLeadDefault) till the handover line ("the game's grenade X cm from ours at its
// first drawn frame") calibrates it.
constexpr bool kLeadMeasured = false;
constexpr float kLead = 1.0f / 72.0f;

// ---- What the key writes besides the start and speed ("visual copy": the shot's SpawnVisualAtWeaponBone 0; "deploy 0": the firing data's DeployTime
// 0). Their defaults with no word in grenades.txt: OWED, the game's own (nothing written) till steps D and DT say writing them is right.
constexpr bool kVisualMeasured = false, kVisualCopy = false;
constexpr bool kDeployMeasured = false, kDeployZero = false;

// ---- Which start the game honours (step D: the start written, within 2 cm of where its grenade first is, with visual game, visual copy, nocamera).
// -1 OWED: not known (the converge slides the copy onto the game's own start rule's path when "converge 1").
constexpr int kStartRule = -1;

// ---- The key to the out (s), MEASURED (Uprising's second session, 2026-12-02 11:11-11:16, DLL 96ba2a3; docs/research/grenades.md): both delays 0
// 0.30-0.37 s, the game's delays 0.94-0.97 s. The copy's expected out (the converge's t-hat) till its count drops; the late cut-off is grenades.txt's
// "late" (0.45 and 1.10 s by default: past these by a margin).
constexpr float kOutZeroDelays = 0.33f, kOutGameDelays = 0.96f;

// ---- Layer 2 (OWED: m67kit isn't built). What the record will hold for it: the four shaders' checksums (the colour and depth draws' vertex and pixel
// shaders), the input layout's elements, each texture slot's width, height, mips, format and the hash of its first 4 KB, the samplers', blend, depth and
// rasterizer states' descriptions and the stencil reference, the material constant buffers' bytes and which slots hold the view and the palette.
constexpr bool kLayer2Measured = false;

}  // namespace m67rows
