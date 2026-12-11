# The mod on bf3.exe's 2026-12-10 update: how it was ported

The game's Steam update of 2026-12-10 (Steam build 27127625) moved almost all of bf3.exe's code and data. The mod read and checked the game at
fixed places, so on the update it found the game's code not as it had read it and turned most of its game features off (0.1.22's log of
2026-12-11: Animation list, Footsteps, Van knock-back and Frame memory said so, the QTE fight reader off, no view builder hook, no LAUNCH LEVEL
line, both eyes' graphics card timings 0.00). This port makes the mod work on both builds: it tells them apart at start-up and
reads every game value from one table per build.

Everything here was worked out from two memory images, with no game running. Nothing of it has been run in the game yet.

## The two builds

| | the original (the build the mod was made for) | the 2026-12-10 update |
|---|---|---|
| memory image | build\bf3_mem.exe | build\bf3_mem_20261210_update.exe |
| FileHeader.TimeDateStamp | 0x511C9356 | 0x6B073CB0 |
| OptionalHeader.CheckSum | 0x01FB8AD7 | 0x01FB8D5D |
| .text (RVA, size) | 0x1000, 0x1AEEC50 | 0x1000, 0x1AEC260 |
| ctr (RVA) | 0x1AF0000 | 0x1AEE000 |
| SizeOfImage, entry RVA | 0x208A000, 0x20894E0 | the same |

Both load at 0x00400000 (no relocations). Their code is decrypted only in memory, so both images are memory dumps (tools\dumpimage.ps1),
flat: a file offset is the VA minus 0x400000. The images are not in git (build\ is ignored); the tests read them from the build folder they run
in, so a worktree needs copies of both in its own build\. build\port\inventory.md has the full side-by-side headers.

## How the mod tells them apart (src\gamebuild.cpp)

dllmain's Start calls gamebuild::Begin before anything reads the game:

1. The image not at 0x00400000, or a PE stamp of neither build: not known, at once.
2. A known stamp: the code at five places (gamebuild.h kSites, places whose bytes the update changed, taken from the byte-check table) is
   compared with that build's bytes every 25 ms on a thread of its own (the game decrypts its code as it starts), till all five match (the
   build is set) or 60 s have gone by (not known). pad.cpp's controller callback, which comes from the game's own code, asks once more at once
   (gamebuild::Settle).
3. The start goes on meanwhile (the drawing and the controllers hooked as before). Every feature that reads the game waits till the build is
   known.

The verdict is one line in bf3vr.log (and the launch report). On the update:

    LAUNCH: bf3.exe build: the 2026-12-10 update (Steam build 27127625, PE stamp 6B073CB0) (checksum 01FB8D5D; its code as the mod's table has it at 5 of 5 places, N.N s after the mod went in): the mod's game reads go by its table

On the original build the name reads "bf3.exe 1.6.0.0 as the mod was made for it (PE stamp 511C9356)". On any other build, one of:

    LAUNCH PROBLEM: bf3.exe build not known: the mod's game reads are off (PE stamp ..., checksum ...: neither 511C9356, the build the mod was made for, nor 6B073CB0, the 2026-12-10 update). VR starts, ...
    LAUNCH PROBLEM: bf3.exe build not known: the mod's game reads are off (its stamp ... says ..., but its code isn't that build's at N of 5 places, the first at ..., N s after the mod went in). VR starts, ...
    LAUNCH PROBLEM: bf3.exe build not known: the mod's game reads are off (the game's image is at ..., not at 00400000 as both known builds are). VR starts, ...

A build not known: every game address is gamebuild::kNowhere (1, in the never-mapped first page), every byte, hash and word check fails and
bf3vr.ini's pointer bases give 0, so nothing of the game's is read or written at a fixed place and no hook goes in: each game feature stays
off. VR itself (the headset's pictures, the controllers) starts all the same.

## Where the values are (src\gamebuild.h, src\gamebuild1210.h)

The source still names every game address, byte check, function hash and word as the original build has them. Those are the keys; they never
change. Each is read through gamebuild.h:

- gamebuild::Va (an address) and gamebuild::Rva (an offset from the image base) are the running build's own wherever they're used as a number;
  gamebuild::Ptr gives one as a pointer (a hook's target, a function to call). Handing a Va to Log or printf as it is doesn't compile (warning
  C4840 is an error in this project: it would print the original build's number); static_cast<unsigned>(va) prints the running build's.
- Same, BytesOf and Pattern (byte checks), Fnv (FNV-1a 64 hashes of functions), Word (vtable slots, class ids, field records) and IniBase
  (bf3vr.ini's pointer bases) give each check its own build's expectation.
- The update's values are src\gamebuild1210.h (namespace u1210), written by tools\gamebuildgen.py from build\port\map_1210.json. Never edit it
  by hand: change the map (tools\portmap.py) and generate it again.
- The DLL starts as "not known" (BF3VR_GAMEBUILD_DETECT); the tools and tests start as the original build and set the build they check.

## How the map was made (tools\portmap.py)

1. The inventory: every build-dependent value in src\ and in the shipped bf3vr.ini, 1132 entries: the hex literals in the image's range, the
   byte checks, hashes, words, ini bases, struct offsets and sizes. Literals that are no place in the game (sizes, masks, flags, the mod's own
   numbers) are named so by a rule with its reason (NOT_ADDRESSES), 137 of them. The build tables themselves (src\gamebuild*.h) are not read:
   they hold the keys again and the mapped builds' own values. portmap.py reads the source as the port left it (a Va's key is its .old); run
   on the source before the port (commit 5cea39b) it gives the same values, and one entry more (qtewatch.cpp's fallback code end, now
   gamebuild.h's kInfo).
2. Each address is mapped by every method that applies, in four families: content (a masked signature unique in the new code; the whole
   function the same but for moved addresses; the words around a global; a vtable whose every slot is the same code), graph (the instructions
   that name it, its callers, its place in its function), data (type info and reflection names, vtable layouts, neighbours) and by hand.
   HIGH: two families agree, or one strong one. MEDIUM: one family. LOW: they disagree. Unmapped: no answer.
3. What the methods left below HIGH was worked out by hand with dumpbin /disasm of both images side by side and written into portmap.py's HAND
   table with its evidence (13 places: ClientPlayer's small getters, the server entity buffer, the allocator states, the word next to the game
   camera, a vtable slot). A hand answer is one more family: it still has to agree with a method's own.
4. Four verifiers then checked a quarter of the map each against the images. They found two values wrong, both fixed: vanknockrun.cpp's class
   id words had been given as unchanged, but the game numbers its classes anew in each build (0x01E001E0 is 0x01FF01FF in the update,
   0x01CD01CD is 0x01EC01EC; read at the type infos' +0x14 by hand). What they could not bear out from the images was settled by hand
   (portmap.py's SETTLED, 12 entries: the ini's camera, aim and shoot bases and the look-angle row; see the doubts below).
5. Byte checks, hashes and words: the update's bytes read at the mapped place in its image, each hash worked out again over them, the class
   ids read from its type infos.
6. Struct offsets and sizes (351): all 4003 types in the game's reflection have the same size and field offsets in both builds, and of 12000
   functions sampled at random, 7883 map on their own signature and 7871 of those are the same code but for moved addresses. None of the 351
   changed, so gamebuild.h has no table of them.

## Counts

The map, build\port\map_1210.json (1132 entries):

- 986 mapped: 954 HIGH, 32 MEDIUM. All 32 MEDIUM are struct offsets or sizes that stayed the same (26 offsets, 6 sizes); none is an address.
- 9 changed (status changed-offset): 7 class id words and the two class id literals in vanknockrun.cpp. (qtewatch.cpp's fallback code end,
  0x1AF0000, is 0x1AEE000 in the update: gamebuild.h kInfo's codeEndRva, written by hand from the section headers, used only if the PE
  headers can't be read.)
- 137 not an address. 0 LOW, 0 unmapped.

The table, src\gamebuild1210.h:

| table | rows | changed by the update |
|---|---|---|
| kVa, the addresses: every place the mod names (369) and the places of its checks (18 more) | 387 | 379 moved, 8 the same |
| kBytes, byte checks | 122 | 121 at a new place; 30 with new bytes (moved addresses inside them) |
| kFnv, function hashes (78 uses: pickparts.cpp and pickups.cpp share two) | 76 | 55 new hashes |
| kWords, words | 49 | 31: 24 addresses (vtable slots, pointers), 7 class ids |
| kIni, bf3vr.ini pointer bases (11 keys in the shipped ini) | 6 | 6 moved |

## What is off on the update, and why

Nothing, by the map: every address, byte check, hash, word and ini base has the update's value, all of them HIGH, and each checks out
against the update's image (tools\gamebuildtest.cpp and the tests below).

What the images can't show (all of it needs a run in the game):

- bf3vr.ini's [camera] base (1EE8D14, 1EE8D94 in the update) lies inside the game allocator's state; the chain after it starts at whatever
  heap chunk was there, in both builds. The camera watch reads chance there, as it already did on the original build (2026-12-09: "Camera
  watch: watching 00000000 ..."), and writes only to a matrix that passes its LooksValid.
- [aim] yaw_base and pitch_base (1F8ABE4, 1F7E6F4 in the update): the chain is heap objects'. config.cpp only logs "aim=set"; aim.cpp finds
  and proves its own look angles at run time and never goes through them. [aim] shoot_base to shoot_base4: no code reads them.
- The look-angle row's layout (aimrules.h's slot words, the 0x40 step, +0xC) belongs to a heap object no instruction names: unchanged as far
  as the images can say, and aim.cpp writes nothing there till its slot test and nudge proof have passed.
- A base the F3 finder saves while the update runs is the update's own and is used as written (unless it happens to equal one of the six
  original bases, which would be taken for that one). A base saved on the original build that isn't one of the six is used as written too, so
  it reads the wrong place on the update (safely, through SafeRead): run the finder again. The live bf3vr.ini on this PC has only the six.
- A later update: its stamp is not known, so everything that reads the game at a fixed place is off, said in the one LAUNCH PROBLEM line.

## Tests

- tools\gamebuildtest.cpp (20 checks): Judge on both images and on doctored ones (the stamps swapped, a stamp of neither, one site byte
  changed, the sites zeroed, no header); every kVa row on the same kind of thing in both builds (code decoded side by side with hde32 and its
  numbers compared through the table; vtables by their slots and type names; type infos, field records, strings, an import, globals by section
  and alignment); a negative control (each place against the next row's: 299 of 302 told apart); code references to data as many in both
  (133 of 134, 1 within 1%); every byte check, hash, word and ini base against both images; the lookups for the original, the update and a
  build not known.
- The tests that read an image now read both: fpbatchtest 1b-1d and 1e-1g, at4test t9 and t9b, eyefxtest c1-c2 and c3-c4, globalpadtest
  3a-3d and 3e-3h, grenadetest g1 and g1b, mountguntest g8 and g8b, pickpartstest T11 and T11b, pickruntest R1 and R1b, qtetest 20a and 20u,
  stancetest 13b and 13u.
- Every build\*test.exe but xrtest and playtest exits 0 from the worktree's root. bodytest, which has nothing to do with the game's build,
  needs a build\bodytest_points.bin as new as the guns' bodies (gunbodyfit's, from the guns' mesh dumps): an older one fails it ("NONE for
  javelin, asval, f2000, sg553, mp7, g36c, p90"), none at all too.

## In the game: what bf3vr.log should say on the update

1. LAUNCH: bf3.exe build: the 2026-12-10 update (Steam build 27127625, PE stamp 6B073CB0) (...): the mod's game reads go by its table
2. Views: view builder hooked
3. QTE fight: the fights' reader's 18 constants borne out by the game's code and type names (...)
4. LAUNCH LEVEL: a level is on (the player is in it); the headset gets N pictures a second, and LAUNCH LEVEL: the headset gets the level's
   picture (...)
5. Ammo: the soldier's slots: ..., then Ammo: the gun in the hands is in slot N: ...
6. Graphics card timing (ms per frame): left eye X, right eye Y, ... with both eyes above 0 (the original build: about 3.5 and 7.1 ms; 0.1.22
   on the update: 0.00 and 0.00)

and none of "the game's code isn't as read" (Animation list, Footsteps, Van knock-back, FP batches, Pickups, Ground), "the game's code isn't
as it was read" (Frame memory) nor "QTE fight: ... isn't as this bf3.exe has it".

## Mapping the next update

1. Dump the updated game once it is up (in a level is surest: its code is decrypted as it starts), with the 32-bit PowerShell:
   C:\Windows\SysWOW64\WindowsPowerShell\v1.0\powershell.exe -File tools\dumpimage.ps1 -Out build\bf3_mem_<date>_update.exe
   Keep build\bf3_mem.exe as it is: the original build is the key of everything, and each update is mapped from it.
2. In tools\portmap.py, point NEW_PATH at the new image and rename what is written (map_1210.json, the inventory's title); the HAND and SETTLED
   tables are the 2026-12-10 update's answers: set them aside for the new one. Run python -I tools\portmap.py (a few minutes): it writes
   build\port\map_<date>.json and build\port\inventory.md.
3. Read inventory.md's "Read first" list. Settle every address below HIGH by hand, dumpbin /disasm:nobytes /range:0x...,0x... on both images,
   then write the answer and its evidence into HAND and run again, till no address is below HIGH. A struct offset or size that changed needs
   code: add a table of them to gamebuild.h the same way (the original build's value as the key, each build's own) and read it through there.
4. python -I tools\gamebuildgen.py --map build\port\map_<date>.json --out src\gamebuild<date>.h --ns u<date> --title "..."
5. In src\gamebuild.h: a new Build value (before kBuilds), its kInfo row (stamp, checksum, the code section's end RVA from its section
   headers), the new header included, and the new namespace's tables given to MapVa, BytesRowFor, Pattern, Fnv, Word and IniBase, as u1210's
   are; Judge reads its site rows from the stamped build's table. Each of the five kSites needs a row in the new table whose bytes differ
   from the other builds' (or pick byte checks that do). gamebuild.cpp's "neither ... nor ..." line names the known stamps.
6. Add the new image to the tests that read both (above) and to gamebuildtest, build with tools\make.bat (through start /LOW), and run every
   build\*test.exe but xrtest and playtest from the worktree's root: all must exit 0.
