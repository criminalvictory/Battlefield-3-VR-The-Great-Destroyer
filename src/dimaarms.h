#pragma once
// Dima's first-person arms (Comrades, and Kaffarov from the plane to the pool: the game's own characters/arms/arms1p_ru/arms1p_rus_mesh) drawn by the
// Marines' rows (skin.cpp's kArmDraws), so the player's own tracked hands, wrists and arms are Dima's exactly as they are the Marines': empty hands, the
// knife (the machete on his levels: emptyhands), held guns with the game's hold learned and the fitted hands, the reload by hand, the arms solved from the
// hands and never stretched, the game's own arms in its scenes. Read from the game's own files (2026-12-03), nothing run in the game yet
// (docs/research/dima-arms.md):
//
//   Which mesh. Comrades' kit (Characters/Soldiers/Customizations/SP_Dima_Sp_06) wears the visual unlock RUS_UpperBody_01, which links
//   arms1p_rus_mesh; Kaffarov's three kits (SP_Dima_Sp_10, _HALO, _Sniper) wear SP_RUS_Dima_Fullbody01, which links the same mesh with its variation
//   arms1p_rus_dima (its textures: the same sections, the same draws). gamesounds --dump of those assets.
//   Its draws. gamesounds --mesh writes each section of a mesh's first LOD as the game draws it: its index count, its first index, its vertices and its
//   palette. Run on the Marines' arms1p_bareglove03_mesh it gives every key kArmDraws has (8529/0, 4506/8529, 2016/13035, 13755/15051, 21189/28806,
//   7617/49995), and on Blackburn's arms1p_black_bare_mesh both of barestate.h's states: the way the Marines' and Blackburn's draws were found in the game
//   gives the same keys from the files. Dima's mesh has seven (kDraws). Each key is in no other MeshSet of the game's 6309, at any LOD (a scan of all of
//   them, 2026-12-03).
//   Its bones. Each section's palette is a list of the first-person skeleton's bones (the MeshSet's section, its list at +0x28); the Marines', Blackburn's
//   and Dima's meshes number the skeleton alike. The Marines' rows' maps that were matched by vertices (kGloveDepthLeft, kBodyDepthLeft, kForearmLeft,
//   handpose.h's kGloveDepthRight and kBodyDepthRight, kForearmRight) are those lists matched bone for bone, every entry (tools/dimaarmstest.cpp d3), and
//   their roles' '-' are the entries no vertex uses. The game's recordings show a bone's matrix the same in every draw of one frame, both eyes' alike
//   (the gloves and their depth pass, 1007 frames of build\survey\s2_knife_allrec14.bin bit for bit). Dima's fingers lie where the Marines' gloved ones
//   do in the bind space (each finger bone's vertices' weighted middle 2 to 11 mm from the Marines', 6 mm the median, his bare fingers a little thinner;
//   the wrists' and forearms' bones weigh other strips of each glove, up to 37 mm apart), so the hands fitted on the Marines' gloves fit his.
//
// How they're drawn. Each of Dima's skeleton bones is drawn by ONE entry of ONE Marines' row (SourceOf), the same in every draw of his: the hand's 45
// bones by the gloves' (the left forearm's 47, 48, 49 and the right's 121, 122 among them, as the gloves have them); the right forearm's own bone 120 and
// both elbows' helpers (77, 150) by the bare forearms' (drawn with the hand, as the left's 47 in the gloves, when an arm isn't solved); the collars and
// upper arms by the chest and sleeves' (folded into the forearm when an arm isn't solved, as the Marines' sleeves are); the body's bones folded as the
// chest is; bone 80 (two vertices on the left collar, a bone the Marines' arms don't use) with the left collar. A bone's palette entry is the move from the
// bind space to where it's drawn, so a vertex drawn by another bone's entry goes where that bone goes, rigidly.
// So a draw of Dima's is drawn as the Marines' rows it needs are (RowsOf): each row's palette made from his bones (RowPalette: this draw's own, the
// others as last drawn in his other draws: this frame's, the same in every draw of it; the frame before's for one not drawn yet this frame), drawn the
// Marines' way (skin.cpp's DrawLauncherRig and DrawArms, every rule of theirs: the game's hold learned, the left hand's table, the knife's hand, the folds)
// with its palette taken instead of drawn, and the moved entries put back in his draw's own order (FromRows). Entries no vertex uses stay as sent.
//
// weapon.txt "dimaarms 0" gives the game's own arms back on his levels (on by default: the foundation of those levels). Every other level's draws are
// none of these (DrawOf), so nothing of the Marines' or Blackburn's levels changes. Header only and pure: tools/dimaarmstest.cpp runs it.

#include <cstdint>
#include <cstring>

namespace dimaarms {

constexpr int kSkeletonBones = 160;  // every arms' mesh's palette names the first-person skeleton's bones below 151
constexpr int kPaletteBones = 60;    // a draw's block holds this many (skin.cpp's kPaletteBones)

// ---- Dima's draws: each section of arms1p_rus_mesh's first LOD (gamesounds --mesh), its palette's skeleton bones in order ----
inline constexpr uint8_t kPlasticBones[] = {6};
inline constexpr uint8_t kGlovesBones[] = {49, 48, 74, 65, 50, 47, 72, 122, 121, 58, 123, 120, 145, 68, 67, 53, 52, 63, 57, 62, 73,
                                           60, 59, 64, 54, 69, 70, 140, 141, 126, 125, 131, 130, 136, 135, 146, 132, 137, 127, 147, 142, 138};
inline constexpr uint8_t kFingersBones[] = {55,  58,  74,  65,  54,  53,  70,  69,  68,  73,  60,  59,  64,  63, 49,
                                            128, 127, 126, 143, 142, 141, 146, 147, 132, 131, 133, 137, 136, 138};
inline constexpr uint8_t kLegsBones[] = {14, 16, 74, 65, 15, 21, 29, 31, 36, 30, 18, 17, 58, 33, 32, 6, 7};
inline constexpr uint8_t kSleevesBones[] = {49, 48, 74, 65, 47, 46, 44, 45, 58, 77, 80, 9, 122, 121, 123, 120, 119, 118, 117, 150};
inline constexpr uint8_t kBodyDepthBones[] = {6,  7,  9,  14, 15, 16, 17, 18, 21, 29, 30, 31, 32, 33, 36,  44,  45,  46,  47,  48,  49,  50,  52,  53,  54,  55, 57,
                                              58, 59, 60, 62, 63, 64, 65, 67, 68, 69, 70, 72, 73, 74, 77, 80, 117, 118, 119, 125, 126, 127, 130, 131, 132, 141};
inline constexpr uint8_t kHandsDepthBones[] = {58,  62,  63,  65,  67,  68,  69,  70,  72,  73,  74,  117, 118, 119, 120, 121, 122, 123, 125,
                                               126, 127, 128, 130, 131, 132, 133, 135, 136, 137, 138, 140, 141, 142, 143, 145, 146, 147, 150};
// The entries no vertex of the section uses (weights read from its vertices): left as the game sends them.
inline constexpr uint8_t kGlovesEmpty[] = {21};
inline constexpr uint8_t kLegsEmpty[] = {2, 3, 12};
inline constexpr uint8_t kSleevesEmpty[] = {2, 3, 8};
inline constexpr uint8_t kHandsDepthEmpty[] = {0, 3, 10};

struct Draw {
    uint32_t count, start;  // its index count and first index (base vertex 0)
    const char* what;
    const uint8_t* bones;
    int boneCount;
    const uint8_t* empty;
    int emptyCount;
};
inline constexpr Draw kDraws[] = {
    {6759, 0, "the chest's plastic (one bone, the spine)", kPlasticBones, 1, nullptr, 0},
    {9684, 6759, "the gloves (the palms, the fingers' roots, the wrists)", kGlovesBones, 42, kGlovesEmpty, 1},
    {4890, 16443, "the bare fingers", kFingersBones, 29, nullptr, 0},
    {6039, 21333, "the legs", kLegsBones, 17, kLegsEmpty, 3},
    {3882, 27372, "the sleeves, shoulder to wrist", kSleevesBones, 20, kSleevesEmpty, 3},
    {22194, 31254, "the body's depth pass (the left arm and hand whole)", kBodyDepthBones, 53, nullptr, 0},
    {9060, 53448, "the hands' depth pass (the right arm and hand whole)", kHandsDepthBones, 38, kHandsDepthEmpty, 3},
};
constexpr int kDrawCount = static_cast<int>(sizeof(kDraws) / sizeof(kDraws[0]));
constexpr int kGloves = 1;  // the draw with both palms (the left's 50, the right's 122 and 123): the game's hands are read from the rows it makes

// Which of Dima's draws this is (its base vertex 0, as all of them), -1 none.
constexpr int DrawOf(uint32_t count, uint32_t start, int32_t base) {
    if (base != 0)
        return -1;
    for (int i = 0; i < kDrawCount; ++i)
        if (kDraws[i].count == count && kDraws[i].start == start)
            return i;
    return -1;
}
constexpr bool Empty(const Draw& d, int entry) {
    for (int i = 0; i < d.emptyCount; ++i)
        if (d.empty[i] == entry)
            return true;
    return false;
}

// ---- The Marines' rows (skin.cpp's kArmDraws, in its order), by their palettes' skeleton bones (arms1p_bareglove03_mesh, the same reading) ----
inline constexpr uint8_t kMarineGloves[] = {49,  50,  74,  65,  48,  47,  52,  53,  67,  68,  60,  58,  57,  63,  62,  70,  64,  73,  72,  69,  59,  54,  55,
                                            125, 140, 126, 141, 131, 130, 136, 135, 143, 123, 138, 137, 145, 146, 122, 142, 147, 133, 132, 127, 128, 121};
inline constexpr uint8_t kMarineGloveDepth[] = {58,  60,  62,  63,  64,  65,  67,  68,  69,  70,  72,  73,  74,  118, 119, 120, 121, 122, 123, 125,
                                                126, 127, 128, 130, 131, 132, 133, 135, 136, 137, 138, 140, 141, 142, 143, 145, 146, 147, 150};
inline constexpr uint8_t kMarineForearms[] = {47, 45, 48, 77, 49, 65, 46, 74, 50, 72, 120, 118, 121, 150, 122, 58, 119, 123};
inline constexpr uint8_t kMarineSleeves[] = {6, 45, 46, 44, 47, 48, 77, 9, 117, 118, 120, 121, 119, 150};
inline constexpr uint8_t kMarineBodyDepth[] = {6,  7,  9,  14, 15, 16, 17, 18, 21, 29, 30, 31, 32, 33, 36, 44,  45,  46,  47,  48,  49,  50,  52,  53,  54,  55,  57, 58,
                                               59, 60, 62, 63, 64, 65, 67, 68, 69, 70, 72, 73, 74, 77, 117, 118, 119, 120, 121, 125, 126, 127, 130, 131, 136, 141, 150};
inline constexpr uint8_t kMarineLegs[] = {18, 74, 65, 60, 17, 16, 33, 32, 31, 15, 14, 6, 30, 7, 21, 29, 36};
struct Row {
    const uint8_t* bones;
    int count;
    const char* what;
};
inline constexpr Row kMarineRows[] = {
    {kMarineGloves, 45, "the gloves (13755 from 15051)"},
    {kMarineGloveDepth, 39, "their depth pass (7617 from 49995)"},
    {kMarineForearms, 18, "the bare forearms (2016 from 13035)"},
    {kMarineSleeves, 14, "the chest and sleeves (8529 from 0)"},
    {kMarineBodyDepth, 55, "the body's depth pass (21189 from 28806)"},
    {kMarineLegs, 17, "the legs (4506 from 8529)"},
};
constexpr int kRowCount = static_cast<int>(sizeof(kMarineRows) / sizeof(kMarineRows[0]));
constexpr int kGlovesRow = 0, kForearmsRow = 2, kSleevesRow = 3;  // the three rows Dima's bones are drawn by

constexpr int IndexIn(const uint8_t* list, int count, int bone) {
    for (int i = 0; i < count; ++i)
        if (list[i] == bone)
            return i;
    return -1;
}
// The body's bones (the spine 6, the hips 7, the chest 9, the legs'): folded as the chest is.
inline constexpr uint8_t kBody[] = {6, 7, 9, 14, 15, 16, 17, 18, 21, 29, 30, 31, 32, 33, 36};

// The Marines' row and entry a skeleton bone of Dima's is drawn by; {-1, -1} none.
struct Source {
    int8_t row, entry;
};
constexpr Source SourceOf(int bone) {
    if (const int e = IndexIn(kMarineGloves, 45, bone); e >= 0)
        return {kGlovesRow, static_cast<int8_t>(e)};
    if (bone == 120 || bone == 77 || bone == 150)
        return {kForearmsRow, static_cast<int8_t>(IndexIn(kMarineForearms, 18, bone))};
    if (bone == 44 || bone == 45 || bone == 46 || bone == 117 || bone == 118 || bone == 119)
        return {kSleevesRow, static_cast<int8_t>(IndexIn(kMarineSleeves, 14, bone))};
    if (bone == 80)
        return {kSleevesRow, static_cast<int8_t>(IndexIn(kMarineSleeves, 14, 44))};
    if (IndexIn(kBody, static_cast<int>(sizeof(kBody)), bone) >= 0)
        return {kSleevesRow, static_cast<int8_t>(IndexIn(kMarineSleeves, 14, 6))};
    return {-1, -1};
}
// The rows a draw of Dima's needs (bit r: kMarineRows[r]): its entries' sources, those no vertex uses left out.
constexpr unsigned RowsOf(const Draw& d) {
    unsigned rows = 0;
    for (int k = 0; k < d.boneCount; ++k)
        if (!Empty(d, k))
            if (const Source s = SourceOf(d.bones[k]); s.row >= 0)
                rows |= 1u << s.row;
    return rows;
}

// ---- The bones as the game draws them, kept across Dima's draws ----
// A bone's matrix is the same in every draw of a frame and both eyes alike (the game's recordings): each draw's own bones are noted as it comes, and a
// row's palette takes the bones this draw hasn't from the others (this frame's, or the frame before's for one not drawn yet this frame).
struct Cache {
    float m[kSkeletonBones][12] = {};
    uint32_t frame[kSkeletonBones] = {};  // the frame it was noted in (0: never)
};
// A draw's own entry for a skeleton bone that a vertex uses (-1: none): an entry no vertex uses (Empty) may hold anything, never taken for a bone.
constexpr int OwnEntry(const Draw& d, int bone) {
    for (int k = 0; k < d.boneCount; ++k)
        if (d.bones[k] == bone && !Empty(d, k))
            return k;
    return -1;
}
// Only the entries a vertex uses are noted: one no vertex uses (Empty) may hold a stale or zero matrix the game never relies on.
inline void Note(Cache& c, const Draw& d, const float* palette, uint32_t frame) {
    for (int k = 0; k < d.boneCount; ++k) {
        if (Empty(d, k))
            continue;
        std::memcpy(c.m[d.bones[k]], palette + k * 12, sizeof(c.m[0]));
        c.frame[d.bones[k]] = frame ? frame : 1;
    }
}
// A Marines' row's palette (its first count entries of out) made from Dima's bones: this draw's own where a vertex of it uses the bone, else as last noted. fresh
// (if given): every one of them this frame's (the draw's own, or noted in frame): only such a row teaches the Marines' way what the game's hands do
// (the hold judged, the offsets learned, the game's right hand for the knife: skin.cpp's t_noLearn), so a bone of the frame before is never taken against
// this frame's gun. False, out partly written: one of the row's bones never seen (no row drawn from guesses).
inline bool RowPalette(const Cache& c, int row, const Draw& d, const float* palette, float* out, uint32_t frame = 0, bool* fresh = nullptr) {
    if (row < 0 || row >= kRowCount)
        return false;
    const Row& r = kMarineRows[row];
    bool now = true;
    for (int k = 0; k < r.count; ++k) {
        const int bone = r.bones[k];
        if (const int own = OwnEntry(d, bone); own >= 0) {
            std::memcpy(out + k * 12, palette + own * 12, 12 * sizeof(float));
        } else if (c.frame[bone]) {
            std::memcpy(out + k * 12, c.m[bone], 12 * sizeof(float));
            now = now && c.frame[bone] == (frame ? frame : 1);
        } else {
            return false;
        }
    }
    if (fresh)
        *fresh = now;
    return true;
}
// Dima's draw's palette from the rows drawn the Marines' way (rowOut[r]: row r's palette as it would have been drawn; null: not drawn): each entry a
// vertex uses its bone's source's matrix; the others, and any whose row wasn't drawn, as they were. True: every entry a vertex uses was taken.
inline bool FromRows(const Draw& d, const float* const (&rowOut)[kRowCount], float* palette) {
    bool all = true;
    for (int k = 0; k < d.boneCount && k < kPaletteBones; ++k) {
        if (Empty(d, k))
            continue;
        const Source s = SourceOf(d.bones[k]);
        if (s.row < 0 || !rowOut[s.row]) {
            all = false;
            continue;
        }
        std::memcpy(palette + k * 12, rowOut[s.row] + s.entry * 12, 12 * sizeof(float));
    }
    return all;
}

}  // namespace dimaarms
