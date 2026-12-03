// The G3A3's sights (Uprising's drops: bare, ACOG or RX01), their numbers in one place, every one from the game's own files: its blueprint
// Weapons/G3A3/G3A3 (its sockets, its zoom modifiers), the meshes its sockets name as gamesounds --mesh writes them, the zoom levels
// (docs/research/g3a3-sights.md). skin.cpp registers what is the G3A3's own from here; tools/g3a3sighttest.cpp holds every number to those files.
// Pure, no game.
//
// Every optic on the G3A3 sits on an HK claw rail the game draws apart, on the gun's Wep_Root, unturned: Wep_Root is the gun's frame (bone 0 of its body's
// draw, the model's own space): the rail placed where its socket says has its claws on the receiver's top, 0.8 mm from the gun's own vertices at the
// nearest (tools/g3a3sighttest s2). In a hand the mod moves every draw after the body by the frame, so each part stays where the game puts it on the gun.

#pragma once

namespace g3a3sights {

// Its sockets on Wep_Root (x left, y up, z to the muzzle, metres; none turned): the claw rail (with every optic), the ACOG, the RX01, and the RX01's dot (a
// socket of its own, drawn by the game only zoomed: rx01.h).
inline constexpr float kRailAt[3] = {0.0f, 0.0968772f, 0.3823951f};
inline constexpr float kAcogAt[3] = {0.0f, 0.0968772f, 0.3668924f};
inline constexpr float kRx01At[3] = {0.0f, 0.0968772f, 0.3795017f};
inline constexpr float kRx01DotAt[3] = {0.0f, 0.0968772f, 0.5601961f};

// The claw rail's draws (weapons/accessories/hkrail/hkrail_1p_mesh): its colour draw and its depth pass, on its own bone 0. The G3A3's own from its
// first draw (skin.cpp's kHeldParts): lying or flying with the gun, as its body is.
inline constexpr unsigned kRail[2] = {1362, 0}, kRailDepth[2] = {1362, 1362};

// The ACOG on it is the M416's own: its socket names the same two meshes (acog_scope_1p_mesh 58FB1314, acog_zoom_1p_mesh 818A3272) as the M416's, so its
// six draws are acog.h's and skin.cpp's ACOG row is its row. Zoomed: Aim_Default_4x (modifier 8189FFAD), whose 4_0xZoom is FOV 17.2 (acog::kPower's
// 3.44); its marks by the first person's projection at ZoomRenderFov 15 (modifier 6F5A355A: 7.596, what scopemarks::kAcog was baked with).
inline constexpr float kAcogZoomFov = 17.2f, kAcogWeaponFov = 15.0f;
// The RX01 on it: no aiming modifier, so the gun's own Aim_Default_IronSight (DefaultIronSights: FOV 40); its dot by ZoomRenderFov 17 (modifier
// EA4C9145). rx01.h's kWorld and kWeapon.
inline constexpr float kRx01ZoomFov = 40.0f, kRx01WeaponFov = 17.0f;

}  // namespace g3a3sights
