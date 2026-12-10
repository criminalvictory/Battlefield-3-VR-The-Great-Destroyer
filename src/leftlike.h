#pragma once
// The left glove posed as the right one is (weapon.txt "leftlikeright", on by default). The owner, 2026-12-09, in the headset: he likes how his right hand
// looks, "the thickness and everything", more than his left, which "looks a little awkward". The game's two gloves are one model mirrored in x (median
// 0.8 to 0.9 mm apart, the left adding a watch); what differed was the posing: since 2026-10-30 ("it looked skinny") the left's palm was widened 1.15
// across (grip.txt "leftwidth"), its fingers kept 0.88 of their width (handpose.cpp's slim then, kOldSlim below) and its cuff and forearm widened 1.075,
// while the right is posed at the glove's own proportions (PoseRight at width 1, slim 1) or is the game's own hand on the grip. With the word on, the left
// is posed as the right: the palm, cuff and forearm at the glove's own width, the fingers their whole width, every fitted hand table (made on the widened
// glove) drawn through handpose::SkinTable (each finger back on its own knuckle, every joint bent as it was; a rigid table, the game's own recorded hand,
// back bit for bit), as the bare hands of Semper Fidelis and The Great Destroyer have been drawn since 2026-11-18, and the two holds made of finger numbers
// rather than a table (the M416's charging handle, the belly magazine) by their own numbers fitted again at that width (below). Tracking, the controller's
// finger numbers, every table's data, the holds and the collision code are the same either way. "leftlikeright 0" gives the old left's own posing
// exactly (its palm grip.txt's leftwidth, 1.15, its fingers kOldSlim, its cuff and forearm half as wide again: leftliketest l1, l12) with today's
// tables, each drawn as it is: the 25 fitted on the old glove that day were fitted again for the new hand (tools/refit.h, docs/research/
// left-hand-like-right.md section 13), rigid, so with the word off those holds are drawn at the glove's own width with the fingers whole on the old
// left's free hand, as the old look has drawn its rigid holds all along (the AKs', the AN-94's, the RPK's magazines and the rest, rigid as fitted
// from 2026-11-05 on). At the wrist that's the old look's own (leftliketest l13, on the gloves' mesh): no crack, the step where the palm's weight meets the
// cuff's 0.97 mm at most as on its free hand and those holds, the palm a little narrower than the cuff where the tables as first fitted had it a
// little wider.
// The new hand, the default everywhere (the owner, 2026-12-09, about 10:30, on hearing that the shared finger code still fell back to the old 12%-thinner
// fingers: "Well this new hand has to be the default now"): handpose's unspecified slim is all of the fingers' width (it was 0.88), and with the word on the
// right glove's fitted tables (the left's flipped: a held gun's magazine or lever, a shell's pinch, the grenade launcher's) go through SkinTable as the
// left's do, so every hand drawn, left and right, gloved and bare, is at the glove's own width with its fingers whole. The old 0.88 and 1.15 are passed
// only where "leftlikeright 0" asks for the old look (both gloves then posed as before: the left widened, the right's tables as made, today's tables
// as they are, above), and a width or slim the player sets in grip.txt or freehands.txt is passed as he sets it. docs/research/left-hand-like-right.md
// (section 12: the new hand as the default). Header only: hands.cpp poses the hands with it, tools/leftliketest.cpp and tools/handednesstest.cpp check
// it.

#include "handpose.h"

namespace leftlike {

constexpr bool kDefault = true;  // weapon.txt "leftlikeright": on without a line

// The old left glove's fingers, how much of their width they kept (handpose's unspecified slim from 2026-10-30 to 2026-12-09): passed only for the old
// look, "leftlikeright 0" (Slim below), and by the fitters remaking a table fitted on that glove (handpose::Tune "slim").
constexpr float kOldSlim = 0.88f;

// The width the left glove's palm and cuff are posed at: the glove's own (1), as the right is, or grip.txt's leftwidth with the word off.
inline float Width(bool on, float fileWidth) { return on ? 1.0f : fileWidth; }
// How much of their width the left's fingers keep (handpose::Fingers::slim): all of it with the word on; with it off as given, and the old left's
// kOldSlim where none is given (0: before 2026-12-09 handpose's own unspecified slim was that 0.88, now it's all of it).
inline float Slim(bool on, float given) { return on ? 1.0f : given > 0.0f ? given : kOldSlim; }
// Whether a fitted hand's table is drawn through handpose::SkinTable on the left glove: with the word on, or on bare skin.
inline bool SkinTables(bool on, bool bareSkin) { return on || bareSkin; }
// Whether the right glove's fitted tables (the left's, flipped onto it) are drawn through handpose::SkinTable: on bare skin (as since 2026-11-18), or
// with the word on while the right glove is posed at the glove's own proportions (freehands.txt rightwidth's width and slim, 1 and 1 unless the player
// sets them): its fingers whole, as its own pose. A width or slim the player sets draws them as made, as before 2026-12-09, and so does the word off.
inline bool SkinRightTables(bool on, bool bareSkin, float rightWidth, float rightSlim) {
    return bareSkin || (on && rightWidth == 1.0f && rightSlim == 1.0f);
}
// Whether the right glove's two holds made of finger numbers (the belly magazine's curls; the V on the M416's charging handle keeps today's: below) take
// the numbers fitted at the glove's own width with the fingers whole: as its tables, with the word on while the right is posed at its own proportions.
inline bool WholeRight(bool on, float rightWidth, float rightSlim) { return on && rightWidth == 1.0f && rightSlim == 1.0f; }

// A fitted hand's table as the glove draws it: through handpose::SkinTable into scratch when skin is true (the widening it was made with taken off; a
// rigid table comes back as it is, bit for bit), else the table itself. Null in, null out. The result is scratch or table: used before scratch is
// written again.
using Table = const float (*)[12];
inline Table Skinned(bool skin, Table table, float (*scratch)[12]) {
    if (!skin || !table)
        return table;
    handpose::SkinTable(table, scratch);
    return scratch;
}

// The holds made of finger numbers (hands.cpp's kLever* and kOnMag*, fitted 2026-10-31 at the palm width 1.15 with the fingers slimmed), fitted again for
// the left posed with the word on (width 1, the fingers whole), the glove's place on each kept. A table goes through SkinTable; finger numbers are posed
// as they are, so the narrower palm moved these fingers onto their parts (the review of f257de6, measured on the 2026-10-30 dumps: the V's index 2.5 to
// 2.8 mm into the charging handle's neck behind its T bar, the middle 1.1 mm off the handle; the belly magazine's little finger 1.8 mm into it, 0.75 at
// today's posing). Used by hands.cpp for the left with the word on only; with it off, and on the right glove, today's numbers. tools/leftliketest.cpp's
// l10 measures both on the dumps (tools/leverv.h for the V). docs/research/left-hand-like-right.md, section 4a.
//
// The M416's charging handle (reload.h's kOnLever): tools/leverfit.cpp <dump> out.bmp 0.292,0.288,0.9,0.9,0.3,0.4 apart=16.4,-15.6,-14.4,-16.8 w=1
// slim=1 onlever=1 vfit=1, the V nearest today's that holds the handle as today's does at 1.15 by the same measures: nothing in the gun past the
// surface's own voxel, 0.25 mm (today's too; today's numbers at this width: 2.75 mm, the index 2.25 mm into the handle's neck, the middle 1.12 mm off
// it), the index and middle each 0.5 mm from the handle (the voxel beside its surface, today's), its neck, shaft and latch 2.9 and 1.8 mm clear of them
// (today's 2.5 and 1.8; the fit of 2026-10-31: "1.5 and 1.9"), the receiver clear at every pull of the handle (today's 0.28 mm in at a 20 mm pull). The
// index turned 7.5 degrees more towards the thumb and 0.01 less curled, the middle 0.5 degrees more away and 0.01 more curled; the ring, the little
// finger, the thumb (0.30) and the spread (0.4) as today's.
inline constexpr float kLeverCurl[4] = {0.282f, 0.298f, 0.90f, 0.90f};
inline constexpr float kLeverApart[4] = {23.9f, -16.1f, -14.4f, -16.8f};  // degrees towards the thumb (the V)
// The belly magazine (pouch.cpp's g_hold, the thumb opposed and pressed on as today): the little finger 0.006 less curled, 0.75 mm into the magazine at
// most as today's (today's curl at this width: 1.75, two vertices past magfit's 1.5 mm; by magfit's own measure, 1 mm voxels over each finger's parts,
// 1.5 mm as today's); the thumb, index, middle and ring by today's numbers (the thumb 1.12 mm in, today's 0.96; the others 0.25, as today's). From 0.141
// down the little finger lifts off it.
inline constexpr float kOnMag[4] = {0.306f, 0.281f, 0.219f, 0.150f};

}  // namespace leftlike
