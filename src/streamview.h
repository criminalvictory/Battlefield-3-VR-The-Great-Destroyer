#pragma once

#include <d3d11.h>
#include <openxr/openxr.h>

namespace streamview {

// The desktop window, and with it OBS's game capture, in per-eye stereo: one view instead of the two eyes side
// by side (the user, 2026-11-01: "if we could just have it to be one display, and preferably the left eye ...
// so I could start showing people gameplay"). Once the headset has the frame, the back buffer is drawn over with
// the left eye's picture, cropped to fill it ([stereo] stream_fov degrees across), seen from a steadied camera
// with the horizon level: the head's small shakes and its tilt are taken out ([stereo] stream_steady=1, the
// default). stream_steady=2: smoothed, the head's whole turn followed with its tilt kept, the small shakes taken
// out (streamsmooth.h); 0: as the head moves.

// image: the orientation the left eye's picture was drawn for (in the headset layers' space), or null when the
// headset had no frame (idle): the middle of the eye's picture then. fov: what the left eye's picture covers.
// Nothing happens unless the back buffer holds two square eyes side by side.
void Draw(ID3D11Device* device, ID3D11Texture2D* back, const XrQuaternionf* image, const XrFovf& fov);

// No VR session running (none started yet, or the runtime gone): the same, the middle of the left eye's picture, whether the stream view is on or
// off: the window never shows the two eyes side by side then (a player's report, 2026-12-03: with no session the window showed both eyes, which
// Virtual Desktop streamed to his headset as two pictures). Said once in the log.
void DrawIdle(ID3D11Device* device, ID3D11Texture2D* back, const XrFovf& fov);

// On or off (Home in game, [stereo] stream_view, weapon.txt "streamview 0/1").
void SetOn(bool on);
bool On();
// Degrees across (weapon.txt "streamfov 85").
void SetFov(float degrees);
// The shape it's drawn for, width over height, squeezed into the window ([stereo] stream_aspect, weapon.txt
// "streamaspect 1.7778"): 16:9 by default, which OBS's "stretch to screen" on a 16:9 canvas shows in proportion;
// 0 = the window's own shape (2:1 in per-eye stereo).
void SetAspect(float aspect);
// That shape, 0 for the window's own (window.cpp fits the window to the monitor in it).
float Aspect();
// The whole eye's picture fitted into that shape, black at its sides, instead of the view filled with its middle
// ([stereo] stream_fit, weapon.txt "streamfit 1"): as the headset shows it, neither turned nor steadied.
void SetFit(bool on);
// mode 1: steadied with the horizon level; 2: smoothed, the head's tilt kept (the whole turn followed, its small
// shakes taken out: streamsmooth.h); 0: the eye's picture as it is (weapon.txt "streamsteady 0/1/2"; any other
// number is 1, as bf3vr.ini's stream_steady). still: the cut-off with the head held still (Hz, lower is steadier),
// speedUp: how much faster it follows per radian a second of turning, for 1 and 2 alike ("streamsteady 1 0.5 3",
// "streamsteady 2 0.5 3"); left as they were when not given or not finite. Logged; never starts the view afresh
// by itself (a switch between the ways does, at the next frame).
void SetSteady(int mode, float still = -1.0f, float speedUp = -1.0f);
// Looking this many degrees below where the head looks, to show more of the gun (weapon.txt "streamtilt 5").
void SetTilt(float degrees);

// The head's view jumped (a recenter, a mode switch): the steadying starts again from where it looks (smoothed, on
// the next frames with a pose too: their pictures can still be drawn with the pose from before).
void Reset();

// A film on the headset's screen (filmwatch.h, weapon.txt "filmscreen 1"), in place of Draw: the window shows the film, not the left eye's half of
// it. The film's part of the back buffer (x, y, width, height: as the game fits it) is copied out and drawn over the whole back buffer, stretched so
// the window's shape (Aspect) shows it in proportion, black at its sides or above and below where the shapes differ. Off (Home, "streamview 0"),
// or the window in its own 2:1 shape: nothing, the window as the game drew it (the film with its bars). GPU copies only.
void DrawFilm(ID3D11Device* device, ID3D11Texture2D* back, int x, int y, int width, int height);
// The film over: its copy let go of (about 40 MB of the graphics card's memory at the headset's picture size).
void FilmOver();

}
