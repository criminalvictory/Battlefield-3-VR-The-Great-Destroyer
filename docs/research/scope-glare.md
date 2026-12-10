# Glares inside a magnified scope

2026-12-09, lane-scopeglare-1209. Offline only: **nothing here has been run in the game yet** (section 8 is the check). Off by default
(`scopeglare::kBuiltIn = 0`): without a `scopeglare` line in `build\weapon.txt` every draw is exactly as before.

## 1. The report

The owner, Operation Guillotine, 2026-12-09 06:33, through the SCAR-H's magnified sight at night: the light glares and reflections are
"not in par with the magnifications of the scope", and "sometimes they're not even connected to whatever light source they're coming from".

## 2. What the glares in the lens are (from the logs)

The glares he saw are the eyes' own lens-flare quads. Each eye's pass, as two logged frames show it (`weapon.txt` "tail":
`build\logs\bf3vr_1116_1325_glarehunt.log`, the sun's glares, 2026-11-16, its draws 2940-2996 logged; `build\logs\bf3vr_1105_1342.log`,
the ACOG, 2026-11-05, its draws 1953-2102 logged):

1. one depth-stencil view serves both eyes, cleared per eye: depth 1 and stencil 0 at the eye's start, its stencil cleared to 1 later in
   the eye's pass (the 11-16 log's "Tail order" lines: 703 and 1423 for the first eye, 2199 and 2919 for the second);
2. the transparents at stencil 2 (GREATER_EQUAL, REPLACE, depth tested LESS_EQUAL, not written) (11-05 Tails 1953-1994, 11-16 Tails
   2940-2980);
3. the first-person gun at stencil 32 (ALWAYS, REPLACE, depth written) (11-05 Tails 1996-2005), then the motion blur's full-screen
   quads, one testing 32 (NOT_EQUAL, KEEP, nothing written) (2006-2008);
4. **the sight's glass**: stencil 32, ALWAYS, REPLACE, depth LESS_EQUAL, not written (11-05: the ACOG's parts at 2009-2012, its glass 72
   indices at 2010; 11-16: 150 indices at 2981). This is the draw `scopezoom::Begin` gives the lens shader: the magnified picture
   replaces what's beneath it;
5. see-through parts after it, the same state (the ACOG's fibre, 129 indices, and its reticle, 12, at 2011 and 2012);
6. **the glare quads**: `Draw 6`, into the eye's HDR picture (format 10), depth tested LESS_EQUAL, depth not written, stencil off, blended
   (1, 1-srcA) (11-05: 2013-2017; 11-16: 2982-2987): the sun's yellow (`e50685070c30565d`, drawn at 35% by effects.cpp), the blue flare,
   the dirty lens's blobs, the aperture ghost (`b2c7fb2369dbfa58`, removed by shaders.cpp's kLensFlare);
7. the bloom: `Draw 6` at half size with **no depth view** (2018; 2988), then the tone map into the both-eyes picture (4320x2160 or
   4800x2400, format 28) with that picture's own depth view, depth and stencil off (2022; 2992); the HUD's stencil 1 and 2 draws (11-05
   Tails 2056-2072) use that both-eyes depth view too, not the eye's.

The glare quads are placed and sized for the eye's unmagnified picture (the engine's own lens-flare entities, from the eye's view and
the eye's occlusion queries), and they come after the glass: inside the lens, where the world is magnified P times about the sight's
line, a lamp at angle a off the line shows at P a while its glare stays at a, at 1/P of the size it should have; a ghost lined up
through the picture's middle lands in the lens with no light there. The scope's own picture (scopeview.cpp's second renderer) has the
engine's lens flares off (`OwnSettings`: its settings' +1BE and +1C1 at 0).

## 3. The design

### Word 1: the eyes' glares kept off a magnified lens

- **The mark.** The glass draw that carries the lens writes one private stencil bit where the lens is drawn: 0x80 for the left eye (or
  an eye not known), 0x40 for the right. It is the glass's own draw, so the mark is exactly the lens's drawn pixels: the glass's own
  depth test (a nearer part of the gun over the lens leaves no mark), the lens shader's own discards (none where it draws nothing).
  The game's own stencil is kept bit for bit (`scopeglare::MarkVariant`):
  - the glass's stencil off: on, nothing read, only the bit written, ALWAYS, the bit replaced where the glass passes its depth test;
  - on (the logged ALWAYS REPLACE 32): its read mask without the two bits (`& 0x3F`: they never change whether it passes), its
    reference without them (a reference that has them is refused), its write mask `(game's & 0x3F) | bit` with REPLACE (the game's own
    bits written exactly as the game writes them, the other eye's bit left alone, this eye's set), or the bit alone with KEEP (made
    REPLACE on the bit);
  - refused (the glass drawn as the game draws it, its lens not marked, said once in the log): a fail or depth-fail op that isn't KEEP (one
    write mask serves every op: the bit would be written where the glass isn't drawn), the faces' pass ops differing, any other pass op.
- **The glares kept off.** Each glare quad after the glass, in the same eye's pass (the glass's context, its depth view's texture, an
  HDR target, `GlareLike`: 6 vertices, depth tested, depth not written, no stencil test of its own) is drawn with a stencil test added
  (`scopeglare::KeptOff`): read mask the eye's bit, NOT_EQUAL, reference the bit, nothing written. It draws everywhere but the lens.
  The game's own depth test is kept, its state and reference put back after the draw.
- **The mark's end.** The first `Draw 6` on that context with another depth view or none (the eye's bloom) ends it; at the frame's end
  (`scopezoom::OnFrame`) any mark still open is ended. A new glass draw opens a new one.
- Outside the lens every glare is the game's: the sun's yellow at 35%, the blue anamorphic flare, the dirty lens's blobs; the ghost
  stays removed (its draw returns before the guard).
- Reflex sights (power under `lensaxes::kReflexBelow`, 1.2) are never marked: their picture isn't magnified, the glares line up.

Why writing the two bits is safe: after the glares nothing tests the eye's stencil before its next clear (the next eye's, Tail order 2199
in the 11-16 log). The bloom binds no depth view; the tone map and the HUD bind the both-eyes picture's own depth view; the motion
blur's stencil test (32) runs before the glass; the mod's own stencil reader (depth3d.cpp, the depth-3D mode's gun mask) tests only the
bits its mask names (32). The game's own references in every logged frame are 0, 1, 2 and 32: none uses bits 6 and 7. The see-through
parts after the glass use ALWAYS (they never test it).

Rejected: testing the game's own 32 (it marks the whole gun before the glass: glares over the gun would go too); copying the lens's
pixels and putting them back after the glares (a new shader, full-size copies, and only an approximation of the lens's coverage);
hooking the engine's flare draw (0x0178BFD0: would miss glares drawn by other paths; the sun has a SunFlareComponent of its own).

### Word 2: as 1, and the scope's own picture draws its own glares

The engine's own lens flares switched on in the second renderer's own settings (+1BE lens flares, +1C1 their occlusion queries, in its
clone at second+0x8988), so they are placed, sized and occluded by the engine for the scope's own camera, as in the flat game's zoom.
From the design's reading of bf3.exe 1.6 (not yet seen in the running game):

- the factory builds the second with the eyes' settings, and 017C789C-017C78E9 makes its flare object (second+0x8BA4) when +1BE is on
  (the eyes' flares are on in the game's own settings);
- the flare object reads the second's own live settings at second+0x8984 (its constructor 017995D0 takes [esi+8984h]); 017B9840 copies
  the clone at +0x8988 into them at every dispatch, so the bytes written just before the second's dispatch count in that dispatch;
- the flare draw at 017C0E61 depends only on the flare object, settings +0xF8 == 0 and flare+0x1001, not on the first-person
  switch, so the second reaches it; its prepare (0x01799C20, called at 017C3DC4) needs flare+0x1000, set by the occlusion pass
  (017BF476) the first time it makes its 500 queries;
- the ghost's removal and the 35% yellow apply to the second's draws as well (the same shaders through the same Draw hooks).

`ApplyOwnFlares` (scopeview.cpp, client thread, just before the second's dispatch): wanted only with mode 2, the flare object made
(second+0x8BA4 not 0) and reading the second's own live settings (flare+0xC == second+0x8984); then +1BE and +1C1 written 1, else 0.
Written only on a change (the clone holds what the mod last wrote: 0 as OwnSettings made it); a new level's second starts at 0 again.
`FrameHook` times the drawing in which flare+0x1000 goes from 0 to 1 (the first, with its 500 queries) and logs it.

If the scope's own glares turn out wrong (misplaced, popping, flickering) or costly, the built-in stays 1: no glare inside the lens
rather than a wrong one.

### weapon.txt

- `scopeglare 0`: as before (the eyes' glares over a magnified lens; the scope's picture without glares).
- `scopeglare 1`: the eyes' glares kept off a magnified lens.
- `scopeglare 2`: as 1, and the scope's own picture draws the engine's own glares for its own camera.
- `scopeglare` alone: 1. A number is clamped to 0..2; the last such line wins; read where the word stands alone
  (`weaponwords::WordAt`), in the first 1023 bytes as skin.cpp reads the file.
- No line: `kBuiltIn` (0 in this lane). Taking the line away gives the built-in again at the next read (nothing sticks).

## 4. The code

- `src/scopeglare.h` (new, header only, no game or D3D11 calls): the word (`WordIn`, `ModeOf`), which lenses are marked (`MarkWanted`,
  `DepthCanMark`), the glass's state with the mark (`MarkVariant`), which draws are kept off (`GlareLike`, `KeptOff`, `Mark`, `OnDraw`),
  D3D11's stencil arithmetic for the tests (`StencilPasses`, `StencilAfter`), the scope's own flares' switch (`OwnFlares`, `StepOwnFlares`).
- `src/scopezoom.h/.cpp`: `GlareMode()`, `GlareGuard`; `MarkLens` just before `begun = true` in `Begin` (the glass's state kept in
  `Kept`, put back in `End`); the variant states cached, eight each at most, each holding the game's state it was made from;
  `GlareFrame` in `OnFrame` (the word read every 300 ms when weapon.txt's time written changes, an open mark ended, the
  once-a-second line).
- `src/effects.cpp`: `#include "scopezoom.h"` and one line in each of `Draw0` and `Draw1`, after the ghost's return and before the
  sun's dimming: `scopezoom::GlareGuard keptOff(c, count);`.
- `src/scopeview.cpp`: `ApplyOwnFlares` before the second's dispatch, its first drawing timed in `FrameHook`; game memory read through
  `ReadChecked` (committed pages a program reads, never PAGE_GUARD, PAGE_NOCACHE or PAGE_WRITECOMBINE: the AMD rule; guarded) and the
  clone's two bytes written through `WriteByteChecked` (the same checks, guarded; never one without the other).
- `src/skin.cpp`: one skip in `ReadWeaponSelection`'s chain (section 5).
- `tools/scopeglaretest.cpp` and its CMakeLists.txt entry.

Per frame: with the mode off, one atomic load a `Draw 6` and a glass draw (and weapon.txt's time written looked at every 300 ms). With
it on: a few state reads a glass draw and a glare quad (about 6-10 a frame), no new shaders, textures, buffers or views, no full-screen
pass. Word 2 adds the engine's own flare pass to the second's picture
(to be measured: section 8, F1).

### Log lines

- `Scope glare: scopeglare N (...)` when the word changes; `Scope glare: no scopeglare line: 0, the built-in (...)`.
- Once per eye: `Scope glare: the lens marked in the stencil (bit 80, eye 0) on depth view WxH format F; the glass's state: stencil on,
  read FF write FF, func 8, pass 3, fail 1, depth-fail 1, ref 32 -> write BF ref 160` (func 8 ALWAYS, op 3 REPLACE, op 1 KEEP).
- Up to eight: `Scope glare: a glare quad kept off the lens (eye E): pixel shader <checksum>`.
- Once each: `Scope glare: the lens not marked: <why>`; `Scope glare: a glare quad left as the game draws it: <why>`.
- Once a second while anything happened: `Scope glare: the last second: lens marked L + R times (left + right), the eyes' glare quads
  kept off it L + R, N marks ended by the next depth view, M at the frame's end; the scope's own glare quads Q`.
- Word 2: `Scope view: its own lens flares on (its settings +1BE and +1C1; flare object X, reading settings Y, its own Z)`, `... off, as
  before`, `... can't be: <why>`, `Scope view: its own glares' first drawing took T ms on the render thread (the engine made its
  occlusion queries then)`.

## 5. What I learned

- **Every weapon.txt line with a number needs a handler in skin.cpp's chain, even one read elsewhere.** `ReadWeaponSelection`'s chain
  ends in a generic tail: a line no handler took has every number in it read as a bone of the weapon pass 0 (the M416's body), which
  sets `g_weaponShift` and sends that draw through `DrawShifted` instead of `DrawGun`. `scopeglare 2` would have selected bone 2. The
  design kept skin.cpp untouched (it said its test would prove the chain never takes the line; the chain does take it, in its tail), so
  this lane adds one skip (`WordAt(line, "scopeglare")`, its body `line = next; continue;`) next to the glare words; scopeglaretest g2
  checks it is the line's first handler, that nothing would take the line without it, and that no other word's line moved.
- **The mark's write mask must leave the other eye's bit alone.** With the game's write mask 0xFF, the design's `g.WriteMask | bit`
  writes the whole reference, which clears the other eye's bit where the glass is drawn; `(g.WriteMask & 0x3F) | bit` keeps it. And a
  pass op other than KEEP or REPLACE (INCR, ZERO ...) can't set the bit as one bit: refused. g5 runs every start value through both.
- D3D11's stencil arithmetic, as the tests use it: the test is `(ref & read) func (stored & read)`; the value written is
  `(stored & ~write) | (op's value & write)`, the op picked by the stencil test, then the depth test; a discarded pixel writes nothing.
- The glass draw has the depth test but doesn't write depth, so a see-through draw after it (the fibre) passes over the lens and,
  with the game's full write mask, clears the mark there (the known limit below).
- The baseline before this lane (main a27ae87, built in this worktree): of the 98 `build\*test.exe` (xrtest and playtest not run),
  bodytest fails 5 checks run from a worktree (its points file, `build\bodytest_points.bin`, is made by gunbodyfit and isn't in a fresh
  worktree; with the main checkout's file it passes 216 of 216) and grasptest fails its timing check (1e5 updates under 50 ms: 50.5 to
  56 ms with the game running beside it). With this lane: 99 run (scopeglaretest the new one), only bodytest exits non-zero, for the same
  reason (216 of 216 with the main checkout's points file, read only); grasptest's timing passed on that run.

## 6. Known limits

- A see-through draw over the lens after the glass writes the game's 32 with the game's full write mask and clears the bit under it: a
  glare shows on those pixels. The ACOG's fibre (where it overlaps the lens from the eye), the game's own reticle in the first frames
  before the sight's marks are drawn, and with `scopeglass 1` the game's glass drawn over the lens (the whole lens: word 1 does nothing
  then).
- The two bits are assumed free between the glass and the eye's next clear (refs 0, 1, 2 and 32 in every logged frame). A draw there
  that tested the stencil with bits 6 or 7 in its read mask would see the mark (none in the logged frames). Without the per-eye clear the
  left's 0x80 would stay in the right eye's stencil: its glares still keep off only its own 0x40 (g8), but the game's own tests there
  could see 0x80.
- A glass drawn on a deferred context marks only glares on that same context (the logged frames: the glass, its glares and the bloom
  all on one context).
- Word 2: the engine's flare visibility comes from occlusion queries read a few frames later (its ring of 4), so the scope's own glares
  can be 1-3 frames old after a raise; the first raise with them on makes 500 queries (its time logged). The sun's flare may come from
  the separate SunFlareComponent and not be drawn in the scope's picture. The engine's half-resolution glare elements (017BFA00) may be
  missing there, since the second's post is skipped (PostHook).
- Word 2 and `scopeviewset 1be/1c1`: switching word 2 off writes 0 over a hand poke of those bytes.

## 7. The offline checks (tools/scopeglaretest.cpp)

g1 the word; g2 skin.cpp's chain; g3 which lenses are marked; g4 which depth views; g5 the glass's state with the mark (61474 states x
bits, every start value, depth outcome and face); g6 which draws are kept off; g7 the two logged frames replayed (the 11-16 frame: the mark
opened at Tail 2981, exactly 2982-2987 kept off, the sun's two yellow quads among them, ended by the bloom at 2988; the 11-05 frame: opened
at 2010, the fibre 2011 and reticle 2012 not Draw calls, 2013, 2014, 2015 and 2017 kept off, the ghost 2016 gone before the guard, ended at
2018); g8 a 128x128 eye pair drawn as logged (the glares kept off exactly where the lens was drawn less the fibre's 40 pixels over it, the
stencil unchanged by them, the game's bits and depth as the game alone draws them, the right eye's own lens only, the left's bit keeping
nothing off in the right eye without a clear); g9 the kept-off state; g10 the scope's own flares' switch; g11 the wiring in src.

## 8. The in-game runbook (the main session; nobody in the headset)

Preparation:

- P1. Check nobody is wearing the headset (the main session's own check) and the owner has said a test may run.
- P2. Install this lane's bf3vr.dll with the main session's own install step (the lane never writes the main checkout's build\). Keep
  the hand-over weapon.txt. The log: `Scope view:` lines as before, and `Scope glare: no scopeglare line: 0, the built-in (...)`.
- P3. weapon.txt for films: `streamview 0`, `forceheadless 1`, the stand-in in the scope films' pose, as for the other scope films.
  Optional before installing (on the live DLL): `scopeviewset 1be 1 1` and `scopeviewset 1c1 1 1` show the engine's own flares in the
  scope's picture today (sticky: end with `scopeviewset 1be 1 0` and `scopeviewset 1c1 1 0`).

Night, a street lamp (Operation Guillotine, the SCAR-H's magnified sight; any magnified sight at night with a lamp in view):

- N1. `scopeglare 0`: the fault: a glare in the lens off the magnified lamp, too small. Film it.
- N2. `scopeglare 1`: no glare inside the lens; outside the lens the picture identical to N1's (compare the films). The log: `Scope
  glare: scopeglare 1`, both eyes' `the lens marked in the stencil` lines (bit 80 eye 0, bit 40 eye 1; fail 1, depth-fail 1), `a glare
  quad kept off the lens` lines, the once-a-second line with both eyes' marks near the frame rate and kept-off counts over 0, marks
  ended by the next depth view about as many as marked; no `the lens not marked` line.
- N3. `scopeglare 2`: a glare on the magnified lamp inside the lens, on the lamp, sized with it. The log: `Scope view: its own lens
  flares on (...)`, `its own glares' first drawing took T ms`, `the scope's own glare quads Q` over 0.
- N4. The lamp just outside the lens's edge: its glare outside as in N1; none inside with 1; with 2 one only if the lamp is in the scope's
  own view.
- N5. The head off the sight's line (the lens seen at an angle): no ring of glare at the lens's edge (glares still drawn over the rim).
- N6. `tail 1` with `scopeglare 1`, one frame: in both eyes the glare quads after the glass and before the bloom, no glare-like `Draw 6`
  into that depth view before the glass, the glass's fail ops KEEP (the mark's line).
- N7. `scopeglare 2`: raise and lower the sight 5 times, a dense film: no glare popping or flickering past a frame or three at a raise.

The sun (Operation Swordbreaker's Mk11, or Rock and a Hard Place's M416 with its ACOG):

- S1. Words 0, 1 and 2 with the sun inside the lens and 2-5 degrees beside it: with 1 neither the yellow nor the blue inside the lens,
  outside as with 0 (the yellow at 35%, the blue flare, the dirty lens); with 2 the scope's own sun glare on the magnified sun (or none:
  the sun's flare may be the SunFlareComponent's, a known limit).
- S2. A reflex sight (the Kobra, the holographic): no `the lens marked` line, the glares as before with every word.

The frame rate:

- F1. 30 s with each word, the sight up and down: 1 the same as 0 within the noise; 2 at most 0.1 ms more on the graphics card and the
  render thread (the `Scope view:` once-a-second line), its first drawing at most 7 ms; 72 frames a second hold, never under 60.

The verdict:

- All pass with 2: `kBuiltIn = 2`.
- 1 passes, 2 fails N3, N7, S1's placement or F1: `kBuiltIn = 1`.
- Anything outside the lens different from 0, a `the lens not marked` line, one eye only: stay 0 and report it.

Hand-over: no `scopeglare` line (unless the verdict's built-in is to be tried by the owner as a line), `streamview 1`, `forceheadless 0`,
`standin 0`, no `tail`, no `scopeviewset` pokes left; no new error in the log.

## 9. What the owner checks in the headset

- Operation Guillotine at night, the magnified sight on a street lamp: no glare floating in the lens away from the lamp (1); with 2 a
  glare sitting on the magnified lamp, as big as it looks there.
- The lamp at the lens's edge, and turning past it: nothing left floating inside.
- By day toward the sun: the lens clear of the flare's yellow and blue (1), or the scope's own sun glare on the sun (2); outside the
  lens the sun's glare as he liked it (the yellow at 35%).
- Each eye closed in turn: the same in both.
- 72 frames a second with the sight up.
- If anything is off: `scopeglare 1` (no glare in the lens) or `scopeglare 0` (as before) on a line of its own in `build\weapon.txt`.
