#pragma once

#include <d3d11.h>

#include <cstdint>
#include <functional>

namespace effects {

// The gun's effects, the muzzle flash and the spent casings, which BF3 draws where its own gun is
// rather than where free hands draw it.

// The draw calls skin.cpp doesn't hook: Draw, DrawInstanced, DrawIndexedInstanced and the two
// indirect ones, of the immediate and the deferred contexts. Call after MH_Initialize;
// MH_EnableHook(MH_ALL_HOOKS) turns them on.
struct DrawFunctions {
    void* draw[2];
    void* drawInstanced[2];
    void* drawIndexedInstanced[2];
    void* drawIndexedIndirect[2];
    void* drawIndirect[2];
};
bool InstallHooks(const DrawFunctions& functions);

// Every DrawIndexed (skin.cpp's hook), for the census and the probe: kHide skips the draw, kQuads draws it with DrawQuads.
enum DrawChoice { kNormal, kHide, kQuads };
int NoteDrawIndexed(ID3D11DeviceContext* ctx, UINT count, UINT start, INT base);

// A batch of particles, the flash's among them, drawn with those near the game's muzzle moved with the gun: draw gets the base
// vertex to use. False: draw it as usual.
bool DrawQuads(ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const std::function<void(INT)>& draw);
void SetFlashQuads(bool on, float across, float along);
// The sun's yellow glare (Swordbreaker's APC exit) drawn at this part of its light; below 0: the built-in amount (effects.cpp kSunGlare).
void SetSunGlare(float scale);
// weapon.txt "casings 0": the casings drawn where the game throws them; "casings 1 0.2 0.8": out of
// the ejection port of the gun in the hand, moved all the way within 0.2 m of the port, not at 0.8 m.
void SetCasings(bool on, float nearest, float farthest);
// Calls draw with the view constants changed so what it draws moves with the gun in the right hand
// (free hands). False when it can't be moved (then it hasn't drawn). which: the immediate (0) or
// deferred (1) context's functions.


// weapon.txt "hidefx 36 234": indexed draws with these index counts are skipped (up to four), to
// tell in the headset which draws are the muzzle flash and the casings.
void SetHidden(const UINT* counts, int n);
// weapon.txt "hideps 1B77A09C": draws with these pixel shaders (up to four, as the census logs
// them for this run of the game) are skipped.
void SetHiddenShaders(const uintptr_t* shaders, int n);
// weapon.txt "flashmats 6": which view constants a moved draw gets changed (1 the view, 2 the
// view-projection, 4 the one taking points less the eye, 8 the projection; a sum).
void SetMoveMatrices(int which);
// weapon.txt "flashlift 1": what's moved with the gun is lifted that many metres more, to see
// plainly whether a way of moving it works.

// For 800 ms from the next press of the fire button, every blended draw logged (weapon.txt "flashscan"); that many frames from
// the next press saved (weapon.txt "flashburst N").
void FlashScan();

void FlashBurst(int frames);
// That many frames saved from now, without a press (weapon.txt "burstnow 1"; buildeye_burst_N.bmp); one each `every` frames, the first `after` frames
// from now ("burstnow 16 2 96": 16 pictures 2 frames apart from 96 frames on; without the third number at once, as before).
void BurstNow(int frames, int every = 1, int after = 0);
// weapon.txt "drawburst 16 5": that many pictures, one each `every` frames (the first `after` frames on), from the next draw of a gun from its
// place on the body (holster.h's draw asked, or drawn at once): what the arms do as a gun comes off a shoulder, frame by frame
// (build\eye_burst_N.bmp). Armed once a read of weapon.txt. DrawBurstGo: hands.cpp's word that a draw began (nothing unless armed).
void DrawBurst(int frames, int every = 1, int after = 0);
void DrawBurstGo(const char* what);
// Every kind of draw for a moment and for that many ms from the next press, with what it places near the game's gun: one line a
// kind (weapon.txt "flashsurvey ms"). NoteMapped: skin.cpp's Map hook says where the game writes vertices meanwhile.
void FlashSurvey(int ms);
void NoteMapped(ID3D11Resource* resource, const void* data);

void SetLift(float metres);

// Milliseconds since the last shot (the rounds in the gun going down by one), for animations.
ULONGLONG MsSinceShot();

// When the last shot was seen (GetTickCount64), 0 before the first: a new value is a new shot.
ULONGLONG LastShot();
// weapon.txt "movefx 36": indexed instanced draws with these index counts (up to four) are drawn
// where the gun in the right hand is, not at the game's own gun (free hands).
void SetMoved(const UINT* counts, int n);
// weapon.txt "dumpfx 234": the next three indexed instanced draws with that index count log the
// start of the 4096-byte block they're drawn with.
void DumpNext(UINT count);

// weapon.txt "tail": the next frame's draws to window-sized targets logged in order, with their
// shaders, blending and viewport (to find the HUD's, drawn into one eye's half only).
void LogFrameTail();
// While "tail" records its frame: a depth-stencil clear (depth3d.cpp's hook) and a note from another module (the body
// lock's views, skin.cpp), logged in order among the frame's draws with the first-person ones (stencil 32), the eyes'
// pictures and each change of depth-stencil buffer: what the right eye's pass keeps from the left eye's.
bool TailRecording();
void TailClear(ID3D11DeviceContext* ctx, ID3D11DepthStencilView* dsv, UINT flags, float depth, UINT8 stencil);
void TailNote(const char* text);

// F18 (tools/drawhunt.ps1): a census of every draw for 6 s. The first 2 s are the baseline; fire
// during the rest, and the shaders drawn then that weren't in the baseline, or in more of the
// frames, are logged with what they were drawn with (stencil, blending, the views bound).
void StartCensus();
// Once a frame (render thread).
void Update();

// F19 (tools/drawhunt.ps1): for 10 s, every draw with something placed within 1 m of the game's
// own gun is logged once by its kind, with where (fire, with weapon.txt "watch").
void StartFlashProbe();

}
