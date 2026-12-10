#pragma once

namespace gunshape {

// Each gun's collision shape (tools/gunshape.cpp writes them from its mesh dump, to build\guns\<name>.bin next to the DLL; on a player's PC shapemake.h has it made the first time the gun is held; the user,
// 2026-11-05: "Give them all collision"): from a point in the gun's model
// space (x left, y up, z to the muzzle; metres), the distance to the gun's surface, negative inside, and the way out (a unit vector, the shape's gradient). False without the file, or off its grid (5 cm of
// air round the gun and more: nothing there touches it). Any thread once loaded; the first call loads it.
bool Distance(const float* p, float& distance, float* normal);
// The distance alone (a seventh of the work: no way out).
bool Distance(const float* p, float& distance);

// Which gun's shape Distance reads from now on. Loaded the first time it's asked for. False when it has none: Distance then says so, and nothing's kept out.
bool Use(const char* name);

// As Use, but never a file read on the caller's thread (hands.cpp's, the drawing thread: a shape is 2.5 to 15 MB, a Stinger's read from a hard disk
// would hold the picture a good part of a second; Uprising's run, 2026-12-02: a gun's first moments in the hands must never freeze it). A shape not
// loaded yet is read on a thread of its own, asked for by the first call; till it's there the gun has none (false, pending true: nothing's kept out,
// and nobody should make it: shapemake.h), and the first call after it's read has it, as Use would (pending false; false and not pending: it has
// none, its file isn't there). No thread to be had: read here, as Use. Only with SetSoon on; off (the default) it is Use itself, but with always:
// read on a thread of its own whatever SetSoon says (the held Javelin's, hands.cpp: its 9.8 MB shape at its first hold, in the middle of the tank fight,
// never on the drawing thread; the review of 2026-12-09). Every other gun's as before.
bool UseSoon(const char* name, bool& pending, bool always = false);
// weapon.txt "firsthold 1" turns it on (off without the line, and with "firsthold 0": UseSoon reads on the caller's thread, as Use, pending never
// true, as hands.cpp did before 2026-12-02). Never run in the game yet: docs/research/missions/uprising.md section 7.1.
void SetSoon(bool on);

// A shape made since it was found missing (shapemake.h): its file is loaded now, on the caller's thread, in place of the "none" kept for its name,
// so the next Use(name) has it. A shape already loaded is never replaced (Distance may be reading it). True when the name has a shape now.
bool Reload(const char* name);

// For tools (tools/shapemaketest.cpp): the folder the shapes are in (with its last backslash) instead of guns\ next to the module.
void SetFolder(const wchar_t* folder);

// For tools (tools/collidetest.cpp): the shape from the file at path instead of next to the module. True when it loaded.
bool Load(const wchar_t* path);

}
