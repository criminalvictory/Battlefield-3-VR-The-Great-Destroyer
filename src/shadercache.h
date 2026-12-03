#pragma once

// The mod's own shaders made ready ahead (2026-12-02, Uprising's run): the first gun with a sight in the hands (the AKS-74u's Kobra, after the
// stab) froze the picture for 368 ms, one frame. That frame the scope's zoom compiled its two pixel shaders on the drawing thread (D3DCompile at
// its highest optimisation, about 150 ms each, measured offline: tools/firstholdtest.cpp), then the sight's markings three more. With weapon.txt
// "firsthold 1" (off by default till a game session has proved it: docs/research/missions/uprising.md section 7.1) every shader the mod makes at a
// gun's first moments (gunshaders.h: the scope's zoom, a sight's markings, the casings, the flash's quads) is compiled once on a thread of the
// mod's own at the lowest priority (Warm: skin.cpp starts it the first time the line is read, from the menus on, long before any gun is held); the
// drawing thread then only takes the code (Get) and makes the shader object from it, as before. Asked for before the warm-up got to it, it is
// compiled where it is asked for, as before: nothing is ever worse than it was. Without the line nothing here runs: Get compiles on its caller's
// thread every time, as the modules did before 2026-12-02, and no warm-up thread is started.
//
// Threads: Get from any (the draws come from several); Warm from any (skin.cpp's weapon.txt reader). One mutex of this file's own, never held while
// a shader compiles.

#include <cstddef>
#include <string>

#include <d3dcommon.h>  // ID3DBlob, D3D_SHADER_MACRO

namespace shadercache {

// One of the mod's shaders as D3DCompile takes it. Everything it points at is the mod's static data, there for the game's life.
struct Shader {
    const char* name;                // the source's name for D3DCompile (its errors name it), and for the log
    const char* source;              // the HLSL text
    size_t size;                     // its length
    const char* entry;               // the function compiled
    const char* profile;             // "ps_5_0", "cs_5_0", ...
    const D3D_SHADER_MACRO* macros;  // null, or ending in a pair of nulls
    unsigned flags;                  // D3DCOMPILE_*
};

// The shader's code, compiled once for the game's life: at once when the warm-up has it ready; waited for while the warm-up is compiling it;
// compiled here when nothing had asked for it before. The caller releases it. Null when it doesn't compile: *error (if given) has the compiler's
// words then.
ID3DBlob* Get(const Shader& shader, std::string* error = nullptr);

// These compiled now, one after the other, on a thread of the mod's own at the lowest priority (one thread however often it's called: a later
// call's are queued behind). What's already compiled or being compiled is skipped. The list's pointers must stay good for the game's life.
void Warm(const Shader* const* list, size_t count);

// weapon.txt "firsthold 1" turns it on (off without the line, and with "firsthold 0"). Off: Get compiles on its caller's thread every time it's
// asked, nothing kept, nothing counted, as the modules did before 2026-12-02 (the first sight seen then stalls the drawing thread as it did).
void SetAhead(bool on);
bool Ahead();

// For the log and the tests: what Get found, and the time each way took (ms, summed).
struct Counts {
    int warmed = 0;    // compiled ahead by the warm-up
    int ready = 0;     // Get found its code ready
    int waited = 0;    // Get waited for the warm-up to finish it
    int compiled = 0;  // Get compiled it on its caller's thread (not asked for ahead)
    double warmMs = 0.0, waitMs = 0.0, compileMs = 0.0;
    bool warming = false;  // the warm-up's thread still at work
};
Counts Count();

// For the tests: whether this shader is being compiled right now (asked for or warmed, not finished yet).
bool BeingCompiled(const Shader& shader);

// For tests: everything compiled is let go of, the counts start again (no warm-up may be running).
void ForgetForTests();

}  // namespace shadercache
