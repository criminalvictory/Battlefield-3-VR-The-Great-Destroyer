// The magazine in the hand as the mod draws it, without the game: the base grip (src/magposes/<gun>_base.h) and the middle grip (<gun>.h) on each gun of
// tools/magbaserows.h, the glove placed by handmag::GloveFor (the seated magazine) or put where a hand would be and the magazine drawn from it by
// handmag::HoldFor (glove * hold, as handmag.cpp's kHand draws it), the fingers by the grip's table through handpose::SkinTable (leftlikeright 1: the
// tables drawn whole, as hands.cpp draws every fitted table on the left glove), the right hand by handmag's own mirror (MirrorHold about the magazine's
// middle; the right glove's bind space the left's mirrored, its table the left's flipped). Pictures to look at, nothing measured for a pass:
//   basegripview <dump folder> <out folder> [shape ...]   (the shapes as tools/magbaserows.h has them: ak74 m4a1 aks74u ...; none: every one)
// Writes <shape>_grips.bmp, four tiles a row (the player's eye: behind, above and a little left of the magazine, looking forward and down, the gun
// behind the magazine left out there; from the gun's left; from its right; from below in front), a row each:
//   1 the left hand's base grip on the seated magazine (a pull by the base starts here: GloveFor(seated, base))
//   2 the same pulled 3 cm down the well's line (the gun's y), the hand with it
//   3 a fresh one from the belly by its base, as it is brought up to the well: the left glove 12 cm under the seated place and 8 cm back, turned as at
//     the well (what is drawn in the hand is glove * baseHold whatever the hand's place: the same grip); the gun's own seated one drawn in the well too
//   4 the left hand's middle grip on the seated magazine (the grip as it was, beside)
//   5 the right hand's base grip on the seated magazine (side 1: the left's mirrored about the magazine's middle)
//   6 the right hand's middle grip on the seated magazine
// and <shape>_hands.bmp, the grip as the hand turns it (the magazine drawn from the glove by a grip's hold, wherever the glove is; the glove brought 13
// cm down and 7 back out of the well's way, the gun's own seated magazine drawn in the well beside to show its right way):
//   1 the left glove where the middle grip has it at the well (the hand as it goes in with a magazine), the magazine drawn by the BASE grip's hold
//   2 the left glove palm up under the well, the floor plate on its middle, the fingers forward and to the right (the owner's words: the magazine
//     standing on the palm), the magazine drawn by the BASE grip's hold
//   3 the same palm-up glove, the magazine drawn by the MIDDLE grip's hold
//   4 the left glove where the middle grip has it at the well, the magazine drawn by the MIDDLE grip's hold (the middle grip in the hand off the gun)
// and <shape>_take.bmp, the take with "magbase 1" through handmag::Update itself: the left hand where the base grip has it on the seated magazine,
// turned about the gun's x through its middle by 0, 30, 45, 52, 60 and 90 degrees (a row each), squeezed, held, drawn 8 cm down and held there 4
// frames: the magazine by whichever grip took it in the glove as drawn (hands.cpp's BlendAbout of the real glove and the result's, about the palm
// point; none taken: the seated one in the well), the share and the grip printed (nothing drawn is between the two grips);
// and <shape>_heading.bmp, the same with the hand turned about its palm's normal instead (its heading, the review of 46d93e4): 0, +40, -40, +80, +90
// and 180 degrees (positive: the fingers towards the muzzle for the left hand);
// and <shape>_ease.bmp, the left hand at the base grip's place turned about its palm's normal so its forearm comes straight back along the gun (the
// review's case: 25 to 70 degrees off the base grip's heading on the thirteen), taken by its base and drawn down 1 cm a frame: the last frame on the
// gun, the frame it comes free, the next three (the glove easing back to the hand, the magazine in it by the base table), and last the real hand at
// the frame it came free with the magazine as that hand has it (where it was drawn at once before the review's fix);
// and <shape>_closeup.bmp (800 px square), the left hand's base grip on the seated magazine from the player's eye (the first tile's view) close up:
// 11 cm across round the thumb's and the index's last parts (the owner, the night of 2026-12-09, on the base grip's picture: "the orange finger is
// clipping through the red thumb"), four 400 px tiles of it, the gun as that view has it.
// Colours: the glove by finger (the palm brown, the thumb red, the index orange, the middle yellow, the ring green, the little blue), the forearm's line
// (the hand's own length back from the wrist: where the arm comes from) pale; the magazine grey with its FRONT face magenta and its FLOOR PLATE cyan
// (the plate as tools/magbase.h's FindPlate has it, the front by its faces' way along the plate's Z), the rest of the gun dark. Numbers for each grip
// printed: the floor plate's middle from the palm's middle (along the palm's normal and across it), the magazine's axis off the palm's normal, the
// forearm's way on the gun (its z: negative from behind the magazine, the player's side; positive from the muzzle's).
// The exit code: how many guns couldn't be drawn; 1 for a usage error.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "../src/handmag.h"
#include "../src/handpose.h"
#include "magbase.h"
#include "magbaserows.h"
#include "meshdump.h"

namespace {

using meshdump::Apply;
using meshdump::Cross;
using meshdump::Dot;
using meshdump::Normalize;

constexpr float kHandMiddle[3] = {0.5363f, 1.0976f, 0.2092f};  // the hand's middle in the left glove's bind space (handmag.cpp's kHandInGlove)

std::vector<meshdump::GloveVertex> g_glove;
std::vector<int> g_gloveTris;
std::vector<int> g_cuff;  // the cuff's vertices (the palm's, on the wrist's bones 0, 4, 5): the wrist, where the forearm starts
magbase::GloveSets g_sets;  // the glove's parts (the close-up's thumb and index)

void InvertRigid(const float* m, float* out) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = m[j * 4 + i];
    for (int i = 0; i < 3; ++i)
        out[i * 4 + 3] = -(out[i * 4] * m[3] + out[i * 4 + 1] * m[7] + out[i * 4 + 2] * m[11]);
}

void Compose(const float* a, const float* b, float* out) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j];
        out[i * 4 + 3] += a[i * 4 + 3];
    }
}

void Turn(const float* m, const float* v, float* out) {
    for (int i = 0; i < 3; ++i)
        out[i] = m[i * 4] * v[0] + m[i * 4 + 1] * v[1] + m[i * 4 + 2] * v[2];
}

// The left glove as hands.cpp draws it from a frame's result: BlendAbout of the real glove and the result's by its gloveBlend about the palm point
// (g_leftAnchor as shipped), the turn by its quaternions, the palm point straight between where each puts it.
void DrawnGlove(const float* real, const handmag::Result& r, float* out) {
    std::memcpy(out, real, 12 * sizeof(float));
    if (r.gloveBlend <= 0.0f)
        return;
    const auto quat = [](const float* m, float* q) {
        const float trace = m[0] + m[5] + m[10];
        if (trace > 0.0f) {
            const float k = std::sqrt(trace + 1.0f) * 2.0f;
            q[0] = (m[9] - m[6]) / k, q[1] = (m[2] - m[8]) / k, q[2] = (m[4] - m[1]) / k, q[3] = 0.25f * k;
        } else if (m[0] > m[5] && m[0] > m[10]) {
            const float k = std::sqrt(1.0f + m[0] - m[5] - m[10]) * 2.0f;
            q[0] = 0.25f * k, q[1] = (m[1] + m[4]) / k, q[2] = (m[2] + m[8]) / k, q[3] = (m[9] - m[6]) / k;
        } else if (m[5] > m[10]) {
            const float k = std::sqrt(1.0f + m[5] - m[0] - m[10]) * 2.0f;
            q[0] = (m[1] + m[4]) / k, q[1] = 0.25f * k, q[2] = (m[6] + m[9]) / k, q[3] = (m[2] - m[8]) / k;
        } else {
            const float k = std::sqrt(1.0f + m[10] - m[0] - m[5]) * 2.0f;
            q[0] = (m[2] + m[8]) / k, q[1] = (m[6] + m[9]) / k, q[2] = 0.25f * k, q[3] = (m[4] - m[1]) / k;
        }
    };
    float qa[4], qb[4], q[4];
    quat(real, qa);
    quat(r.glove, qb);
    if (qa[0] * qb[0] + qa[1] * qb[1] + qa[2] * qb[2] + qa[3] * qb[3] < 0.0f)
        for (float& v : qb)
            v = -v;
    for (int i = 0; i < 4; ++i)
        q[i] = qa[i] + (qb[i] - qa[i]) * r.gloveBlend;
    const float n = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    const float x = q[0] / n, y = q[1] / n, z = q[2] / n, w = q[3] / n;
    const float turn[9] = {1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w), 2 * (x * y + z * w), 1 - 2 * (x * x + z * z),
                           2 * (y * z - x * w), 2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)};
    const float anchor[3] = {0.502f, 1.146f, 0.144f};
    float pa[3], pb[3];
    Apply(real, anchor, pa);
    Apply(r.glove, anchor, pb);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            out[i * 4 + j] = turn[i * 3 + j];
        out[i * 4 + 3] = pa[i] + (pb[i] - pa[i]) * r.gloveBlend - (turn[i * 3] * anchor[0] + turn[i * 3 + 1] * anchor[1] + turn[i * 3 + 2] * anchor[2]);
    }
}

// A glove (on the gun's frame) turned by angle (radians) about an axis (a unit) through a point.
void TurnAboutAxis(const float* glove, const float* point, const float* axis, float angle, float* out) {
    const float c = std::cos(angle), s = std::sin(angle), k = 1.0f - c;
    const float x = axis[0], y = axis[1], z = axis[2];
    float turn[12] = {c + k * x * x, k * x * y - s * z, k * x * z + s * y, 0, k * y * x + s * z, c + k * y * y, k * y * z - s * x, 0,
                      k * z * x - s * y, k * z * y + s * x, c + k * z * z, 0};
    for (int i = 0; i < 3; ++i)
        turn[i * 4 + 3] = point[i] - (turn[i * 4] * point[0] + turn[i * 4 + 1] * point[1] + turn[i * 4 + 2] * point[2]);
    Compose(turn, glove, out);
}

// A coloured triangle soup, drawn into the tiles.
struct Soup {
    std::vector<float> pos;     // 9 a triangle
    std::vector<float> colour;  // 3 a triangle
    void Add(const float* a, const float* b, const float* c, const float* rgb) {
        pos.insert(pos.end(), a, a + 3);
        pos.insert(pos.end(), b, b + 3);
        pos.insert(pos.end(), c, c + 3);
        colour.insert(colour.end(), rgb, rgb + 3);
    }
};

constexpr float kFingerColour[6][3] = {{0.6f, 0.45f, 0.35f}, {0.9f, 0.25f, 0.2f}, {0.95f, 0.55f, 0.15f}, {0.9f, 0.85f, 0.2f}, {0.3f, 0.8f, 0.3f}, {0.3f, 0.5f, 0.95f}};
constexpr float kForearmColour[3] = {0.85f, 0.75f, 0.65f};
constexpr float kMagColour[3] = {0.62f, 0.62f, 0.66f};
constexpr float kFrontColour[3] = {0.95f, 0.2f, 0.85f};
constexpr float kPlateColour[3] = {0.2f, 0.9f, 0.95f};
constexpr float kGunColour[3] = {0.3f, 0.32f, 0.36f};

// The glove posed by a table (through SkinTable: drawn whole) and put on the gun by toGun (the glove's bind space to the gun's frame). The right glove
// (right): its bind space the left's mirrored (x negated), its table the left's flipped onto it (handpose::LeftToRight), so its posed vertices are the
// left's mirrored in the bind space, put on the gun by the right's own toGun (handmag's GloveFor side 1: MirrorHold). The forearm's line from the cuff's
// middle 22 cm back along the hand's length.
void AddGlove(Soup& soup, const float (*table)[12], const float* toGun, bool right) {
    float whole[handpose::kBones][12];
    handpose::SkinTable(table, whole);
    std::vector<float> placed(g_glove.size() * 3);
    for (size_t i = 0; i < g_glove.size(); ++i) {
        float q[3];
        magbase::PosePoint(g_glove, whole, static_cast<int>(i), q);
        if (right)
            q[0] = -q[0];
        Apply(toGun, q, &placed[i * 3]);
    }
    for (size_t t = 0; t + 2 < g_gloveTris.size(); t += 3)
        soup.Add(&placed[g_gloveTris[t] * 3], &placed[g_gloveTris[t + 1] * 3], &placed[g_gloveTris[t + 2] * 3],
                 kFingerColour[g_glove[g_gloveTris[t]].finger + 1]);
    // The forearm: a box 5 cm across the hand and 3.5 through it, from the cuff's middle back along the hand's length (kAlong) 22 cm.
    float cuff[3] = {};
    for (int i : g_cuff) {
        float q[3];
        magbase::PosePoint(g_glove, whole, i, q);
        for (int k = 0; k < 3; ++k)
            cuff[k] += q[k] / g_cuff.size();
    }
    float corner[8][3];
    for (int c = 0; c < 8; ++c) {
        const float along = (c & 1) ? -0.22f : 0.0f, across = (c & 2) ? 0.025f : -0.025f, through = (c & 4) ? 0.0175f : -0.0175f;
        float q[3];
        for (int k = 0; k < 3; ++k)
            q[k] = cuff[k] + along * meshdump::kAlong[k] + across * meshdump::kAcross[k] + through * meshdump::kPalm[k];
        if (right)
            q[0] = -q[0];
        Apply(toGun, q, corner[c]);
    }
    const int faces[6][4] = {{0, 1, 3, 2}, {4, 5, 7, 6}, {0, 1, 5, 4}, {2, 3, 7, 6}, {0, 2, 6, 4}, {1, 3, 7, 5}};
    for (const auto& f : faces) {
        soup.Add(corner[f[0]], corner[f[1]], corner[f[2]], kForearmColour);
        soup.Add(corner[f[0]], corner[f[2]], corner[f[3]], kForearmColour);
    }
}

// The magazine (on the gun's frame, seated) put by place (the gun's frame to the gun's frame: where it's drawn), its front and floor plate coloured.
void AddMagazine(Soup& soup, const meshdump::Mesh& mag, const magbase::Plate& plate, const float* place) {
    for (size_t t = 0; t + 2 < mag.tris.size(); t += 3) {
        const float* a = &mag.pos[mag.tris[t] * 3];
        const float* b = &mag.pos[mag.tris[t + 1] * 3];
        const float* c = &mag.pos[mag.tris[t + 2] * 3];
        float e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, e2[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]}, n[3];
        Cross(e1, e2, n);
        Normalize(n);
        // (Which way it faces, from the magazine's middle: its faces' winding isn't trusted.)
        const float mid[3] = {(a[0] + b[0] + c[0]) / 3, (a[1] + b[1] + c[1]) / 3, (a[2] + b[2] + c[2]) / 3};
        const float height = Dot(mid, plate.Y) - plate.level;
        const float* colour = kMagColour;
        if (height < 0.004f && std::fabs(Dot(n, plate.Y)) > 0.7f)
            colour = kPlateColour;
        else if (std::fabs(Dot(n, plate.Z)) > 0.75f && Dot(mid, plate.Z) - Dot(plate.centre, plate.Z) > 0.0f && height > 0.004f)
            colour = kFrontColour;
        float pa[3], pb[3], pc[3];
        Apply(place, a, pa);
        Apply(place, b, pb);
        Apply(place, c, pc);
        soup.Add(pa, pb, pc, colour);
    }
}

const meshdump::View kViews[4] = {meshdump::MakeView(-0.12f, -0.45f, 0.88f, 0, 1, 0), meshdump::MakeView(-1, 0, 0, 0, 1, 0), meshdump::MakeView(1, 0, 0, 0, 1, 0),
                                  meshdump::MakeView(0.0f, 0.6f, -0.8f, 0, 1, 0)};

// The gun drawn beside (dark), but in the player's eye's view only its part ahead of clipZ (the stock and the grip behind the magazine would hide it).
meshdump::Mesh g_gun;
float g_clipZ = -1e9f;

void DrawRow(meshdump::Image& img, int row, const Soup& soup, const float* centre, float span) {
    const float scale = meshdump::kTile / span;
    for (int v = 0; v < 4; ++v) {
        for (size_t t = 0; t + 2 < g_gun.tris.size(); t += 3) {
            const float* a = &g_gun.pos[g_gun.tris[t] * 3];
            const float* b = &g_gun.pos[g_gun.tris[t + 1] * 3];
            const float* c = &g_gun.pos[g_gun.tris[t + 2] * 3];
            if (v == 0 && std::min({a[2], b[2], c[2]}) < g_clipZ)
                continue;
            meshdump::DrawTriangle(img, v * meshdump::kTile, row * meshdump::kTile, kViews[v], centre, scale, a, b, c, kGunColour);
        }
        for (size_t t = 0; t < soup.colour.size() / 3; ++t)
            meshdump::DrawTriangle(img, v * meshdump::kTile, row * meshdump::kTile, kViews[v], centre, scale, &soup.pos[t * 9], &soup.pos[t * 9 + 3],
                                   &soup.pos[t * 9 + 6], &soup.colour[t * 3]);
    }
}

// The close-up: the left hand's base grip on the seated magazine from the player's eye (kViews[0], the gun cut as there), 800 px across span round
// the middle of the thumb's and the index's last parts as drawn; four 400 px tiles, each a quarter of it.
void DrawCloseUp(const std::string& out, const magbaserows::Row& row, const handmag::Gun& g, const meshdump::Mesh& mag, const magbase::Plate& plate) {
    const float seated[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    float glove[12];
    handmag::GloveFor(g, seated, glove, 0, true);
    float whole[handpose::kBones][12];
    handpose::SkinTable(row.baseFingers, whole);
    float centre[3] = {}, tip[2][3] = {};
    for (int f = 0; f < 2; ++f) {
        for (int i : g_sets.seg[f][3]) {
            float q[3], p[3];
            magbase::PosePoint(g_glove, whole, i, q);
            Apply(glove, q, p);
            for (int k = 0; k < 3; ++k)
                tip[f][k] += p[k] / static_cast<float>(g_sets.seg[f][3].size());
        }
        for (int k = 0; k < 3; ++k)
            centre[k] += tip[f][k] / 2;
    }
    Soup soup;
    AddMagazine(soup, mag, plate, seated);
    AddGlove(soup, row.baseFingers, glove, false);
    const float span = 0.11f, scale = 2 * meshdump::kTile / span;
    const meshdump::View& view = kViews[0];
    meshdump::Image img(meshdump::kTile * 2, meshdump::kTile * 2);
    for (int j = 0; j < 2; ++j)
        for (int i = 0; i < 2; ++i) {
            float c[3];
            for (int k = 0; k < 3; ++k)
                c[k] = centre[k] + (i ? 0.25f : -0.25f) * span * view.right[k] + (j ? -0.25f : 0.25f) * span * view.up[k];
            for (size_t t = 0; t + 2 < g_gun.tris.size(); t += 3) {
                const float* a = &g_gun.pos[g_gun.tris[t] * 3];
                const float* b = &g_gun.pos[g_gun.tris[t + 1] * 3];
                const float* d = &g_gun.pos[g_gun.tris[t + 2] * 3];
                if (std::min({a[2], b[2], d[2]}) < g_clipZ)
                    continue;
                meshdump::DrawTriangle(img, i * meshdump::kTile, j * meshdump::kTile, view, c, scale, a, b, d, kGunColour);
            }
            for (size_t t = 0; t < soup.colour.size() / 3; ++t)
                meshdump::DrawTriangle(img, i * meshdump::kTile, j * meshdump::kTile, view, c, scale, &soup.pos[t * 9], &soup.pos[t * 9 + 3], &soup.pos[t * 9 + 6],
                                       &soup.colour[t * 3]);
        }
    img.Save((out + "\\" + row.shape + "_closeup.bmp").c_str());
    const float apart = std::sqrt((tip[0][0] - tip[1][0]) * (tip[0][0] - tip[1][0]) + (tip[0][1] - tip[1][1]) * (tip[0][1] - tip[1][1]) + (tip[0][2] - tip[1][2]) * (tip[0][2] - tip[1][2]));
    std::printf("  close-up, the left hand's base grip from the player's eye: %.0f mm across round the thumb's and the index's last parts (their middles %.0f mm apart)\n",
                span * 1000.0f, apart * 1000.0f);
}

// The numbers of a grip as drawn: the glove on the gun (toGun: bind space to the gun's frame), the magazine where it's drawn (place). The right glove's
// measured in its own bind space mirrored back onto the left's (its hand's middle, palm and length the left's mirrored).
void Say(const char* what, const float* toGun, const float* place, const magbase::Plate& plate, bool right) {
    float bindFromGun[12], plateOnGun[3], plateIn[3], axis[3], axisIn[3];
    Apply(place, plate.centre, plateOnGun);
    Turn(place, plate.Y, axis);
    InvertRigid(toGun, bindFromGun);
    Apply(bindFromGun, plateOnGun, plateIn);
    Turn(bindFromGun, axis, axisIn);
    if (right)
        plateIn[0] = -plateIn[0], axisIn[0] = -axisIn[0];
    const float d[3] = {plateIn[0] - kHandMiddle[0], plateIn[1] - kHandMiddle[1], plateIn[2] - kHandMiddle[2]};
    const float up = Dot(d, meshdump::kPalm), along = Dot(d, meshdump::kAlong), across = Dot(d, meshdump::kAcross);
    const float off = std::acos(std::clamp(Dot(axisIn, meshdump::kPalm), -1.0f, 1.0f)) * 57.2958f;
    float forearm[3];
    const float back[3] = {right ? meshdump::kAlong[0] : -meshdump::kAlong[0], -meshdump::kAlong[1], -meshdump::kAlong[2]};
    Turn(toGun, back, forearm);
    std::printf("  %-58s the plate's middle %+.1f mm along the palm's normal from the hand's middle, %+.1f along the hand, %+.1f across (to the little "
                "finger); the magazine's axis %.0f degrees off the palm's normal; the forearm goes (%+.2f %+.2f %+.2f) on the gun (z %s)\n",
                what, up * 1000.0f, along * 1000.0f, across * 1000.0f, off, forearm[0], forearm[1], forearm[2],
                forearm[2] < 0.0f ? "back: from the player's side" : "FORWARD: from the muzzle's side");
}

bool Draw(const std::string& dir, const std::string& out, const magbaserows::Row& row) {
    meshdump::Mesh mag;
    {
        int count = 0, start = 0;
        meshdump::ParseDraw(row.draw, count, start);
        const int frame = std::atoi(row.frame);
        float partOnFrame[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        const bool apart = std::strchr(row.frame, '@') != nullptr;
        if (apart) {
            int gunCount = 0, gunStart = 0;
            meshdump::ParseDraw(std::strchr(row.frame, '@') + 1, gunCount, gunStart);
            const auto own = meshdump::ReadAll(dir + "\\mesh_" + std::to_string(count) + "_" + std::to_string(start) + "_bones.bin");
            const auto gun = meshdump::ReadAll(dir + "\\mesh_" + std::to_string(gunCount) + "_" + std::to_string(gunStart) + "_bones.bin");
            if (own.size() < 48u * (row.magBone + 1) || gun.size() < 48u * (frame + 1))
                return false;
            float inverse[12];
            magbase::Invert(reinterpret_cast<const float*>(gun.data()) + frame * 12, inverse);
            magbase::Compose(inverse, reinterpret_cast<const float*>(own.data()) + row.magBone * 12, partOnFrame);
        }
        if (!meshdump::LoadDraw(dir, count, apart ? row.magBone : frame, {}, mag, row.magBone, 0, start))
            return false;
        std::vector<std::string> words;
        for (const char* p = row.adds; *p;) {
            while (*p == ' ')
                ++p;
            const char* end = p;
            while (*end && *end != ' ')
                ++end;
            if (end > p)
                words.emplace_back(p, end);
            p = end;
        }
        std::vector<char*> argv;
        for (std::string& w : words)
            argv.push_back(w.data());
        for (int i = 0; i < static_cast<int>(argv.size()); ++i) {
            magbase::Piece piece;
            int used = 0;
            if (!magbase::ParsePiece(static_cast<int>(argv.size()), argv.data(), i, piece, used))
                continue;
            if (!magbase::AddPiece(dir, piece, count, start, apart ? row.magBone : frame, mag))
                return false;
            i += used - 1;
        }
        if (apart)
            for (size_t v = 0; v + 2 < mag.pos.size(); v += 3) {
                float onFrame[3];
                Apply(partOnFrame, &mag.pos[v], onFrame);
                std::memcpy(&mag.pos[v], onFrame, sizeof(onFrame));
            }
    }
    meshdump::Mesh& gun = g_gun;
    gun = meshdump::Mesh{};
    {
        int count = 0, start = 0;
        meshdump::ParseDraw(row.gunDraw, count, start);
        const bool sameDraw = std::strchr(row.frame, '@') == nullptr;
        if (!meshdump::LoadDraw(dir, count, row.gunFrame, sameDraw ? std::vector<int>{row.magBone} : std::vector<int>{}, gun, -1, 0, start))
            return false;
    }
    magbase::Plate plate;
    if (!magbase::FindPlate(magbase::FacePoints(mag), false, plate, false))
        return false;
    g_clipZ = plate.centre[2] - 0.07f;
    const handmag::Gun g = magbaserows::GunOf(row);
    const float seated[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    float centre[3];
    for (int k = 0; k < 3; ++k)
        centre[k] = (plate.centre[k] + row.grab[k]) / 2;
    centre[1] -= 0.01f;
    const float span = 0.30f;
    std::printf("%s (%s): the floor plate's middle (%.3f %.3f %.3f), its lean %.1f degrees\n", row.name, row.shape, plate.centre[0], plate.centre[1], plate.centre[2],
                plate.phi);

    meshdump::Image grips(meshdump::kTile * 4, meshdump::kTile * 6);
    // (A grip on the seated magazine: the glove where GloveFor has it, the magazine seated; the right's picture the left's mirror about the middle.)
    auto seatedRow = [&](int r, bool base, int side, float down) {
        float glove[12], toGun[12], place[12];
        const float pulled[12] = {1, 0, 0, 0, 0, 1, 0, -down, 0, 0, 1, 0};
        float magPose[12];
        std::memcpy(magPose, pulled, sizeof(magPose));
        handmag::GloveFor(g, magPose, glove, side, base);
        std::memcpy(toGun, glove, sizeof(toGun));
        std::memcpy(place, magPose, sizeof(place));
        Soup soup;
        AddMagazine(soup, mag, plate, place);
        AddGlove(soup, base ? row.baseFingers : row.fingers, toGun, side == 1);
        DrawRow(grips, r, soup, centre, span);
        char what[96];
        std::snprintf(what, sizeof(what), "%s hand, %s grip, %s:", side == 1 ? "right" : "left", base ? "base" : "middle", down > 0 ? "pulled 3 cm" : "seated");
        Say(what, toGun, place, plate, side == 1);
    };
    seatedRow(0, true, 0, 0.0f);
    seatedRow(1, true, 0, 0.03f);
    {
        // A fresh one from the belly, brought up: the glove as at the well, 12 cm lower and 8 cm back; the magazine in it by the base hold.
        float glove[12], hold[12], place[12];
        handmag::GloveFor(g, seated, glove, 0, true);
        glove[7] -= 0.12f, glove[11] -= 0.08f;
        handmag::HoldFor(g, hold, 0, true);
        Compose(glove, hold, place);
        Soup soup;
        AddMagazine(soup, mag, plate, seated);
        AddMagazine(soup, mag, plate, place);
        AddGlove(soup, row.baseFingers, glove, false);
        float c[3] = {centre[0], centre[1] - 0.06f, centre[2] - 0.04f};
        DrawRow(grips, 2, soup, c, span + 0.06f);
        Say("left hand, base grip, a fresh one from the belly:", glove, place, plate, false);
    }
    seatedRow(3, false, 0, 0.0f);
    seatedRow(4, true, 1, 0.0f);
    seatedRow(5, false, 1, 0.0f);
    grips.Save((out + "\\" + row.shape + "_grips.bmp").c_str());

    meshdump::Image hands(meshdump::kTile * 4, meshdump::kTile * 4);
    {
        // 1: the middle grip's glove at the well, the magazine by the base hold.
        float glove[12], hold[12], place[12];
        handmag::GloveFor(g, seated, glove, 0, false);
        glove[7] -= 0.13f, glove[11] -= 0.07f;
        handmag::HoldFor(g, hold, 0, true);
        Compose(glove, hold, place);
        Soup soup;
        AddMagazine(soup, mag, plate, seated);
        AddMagazine(soup, mag, plate, place);
        AddGlove(soup, row.baseFingers, glove, false);
        float c[3] = {centre[0], centre[1] - 0.07f, centre[2] - 0.035f};
        DrawRow(hands, 0, soup, c, span + 0.08f);
        Say("the middle grip's hand at the well, the base hold drawn:", glove, place, plate, false);
    }
    {
        // 2 and 3: the glove palm up under the plate, its middle 1.2 cm under the plate's middle; the fingers forward and to the right (45 degrees).
        float N[3] = {plate.Y[0], plate.Y[1], plate.Y[2]};
        float F[3] = {-0.7071f, 0.0f, 0.7071f};
        const float d = Dot(F, N);
        for (int k = 0; k < 3; ++k)
            F[k] -= d * N[k];
        Normalize(F);
        float A[3];
        Cross(F, N, A);
        // R maps the bind's (kAlong, kAcross, kPalm) to (F, A, N).
        float glove[12] = {};
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                glove[i * 4 + j] = F[i] * meshdump::kAlong[j] + A[i] * meshdump::kAcross[j] + N[i] * meshdump::kPalm[j];
        float m[3];
        Turn(glove, kHandMiddle, m);
        for (int i = 0; i < 3; ++i)
            glove[i * 4 + 3] = plate.centre[i] - 0.012f * N[i] - m[i];
        glove[7] -= 0.13f, glove[11] -= 0.07f;  // (brought down out of the well's way: the seated one drawn in the well beside)
        for (int base = 1; base >= 0; --base) {
            float hold[12], place[12];
            handmag::HoldFor(g, hold, 0, base == 1);
            Compose(glove, hold, place);
            Soup soup;
            AddMagazine(soup, mag, plate, seated);
            AddMagazine(soup, mag, plate, place);
            AddGlove(soup, base ? row.baseFingers : row.fingers, glove, false);
            float c[3] = {centre[0], centre[1] - 0.07f, centre[2] - 0.035f};
            DrawRow(hands, base ? 1 : 2, soup, c, span + 0.08f);
            Say(base ? "a palm-up hand under the well, the base hold drawn:" : "a palm-up hand under the well, the middle hold drawn:", glove, place, plate,
                false);
        }
    }
    {
        // 4: the middle grip in the hand off the gun: its glove at the well brought 13 cm down and 7 cm back, the magazine by the middle hold (a fresh
        // one from the belly with the base grip off, on its way up).
        float glove[12], hold[12], place[12];
        handmag::GloveFor(g, seated, glove, 0, false);
        glove[7] -= 0.13f, glove[11] -= 0.07f;
        handmag::HoldFor(g, hold, 0, false);
        Compose(glove, hold, place);
        Soup soup;
        AddMagazine(soup, mag, plate, seated);
        AddMagazine(soup, mag, plate, place);
        AddGlove(soup, row.fingers, glove, false);
        float c[3] = {centre[0], centre[1] - 0.07f, centre[2] - 0.035f};
        DrawRow(hands, 3, soup, c, span + 0.08f);
        Say("the middle grip in the hand off the gun:", glove, place, plate, false);
    }
    hands.Save((out + "\\" + row.shape + "_hands.bmp").c_str());

    // The take ("magbase 1", handmag::Update as the game feeds it): the left hand where the base grip has it on the seated one, turned about the gun's x
    // through its middle by these angles (the palm tipped towards the player); squeezed, held, drawn 8 cm down: what's drawn in the hand then (the
    // magazine by whichever grip took it, in the real hand; the seated one drawn in the well when none did).
    {
        const float angles[6] = {0.0f, 30.0f, 45.0f, 52.0f, 60.0f, 90.0f};
        meshdump::Image take(meshdump::kTile * 4, meshdump::kTile * 6);
        handmag::SetBaseGrip(true);
        for (int r = 0; r < 6; ++r) {
            float base[12], at[3];
            handmag::GloveFor(g, seated, base, 0, true);
            Apply(base, kHandMiddle, at);
            const float a = angles[r] * 3.14159265f / 180.0f, co = std::cos(a), si = std::sin(a);
            const float turn[12] = {1, 0, 0, 0, 0, co, -si, at[1] - (co * at[1] - si * at[2]), 0, si, co, at[2] - (si * at[1] + co * at[2])};
            float glove[12];
            Compose(turn, base, glove);
            handmag::Clear();
            handmag::Frame f;
            f.dt = 1.0f / 72.0f;
            f.gun = &g;
            f.gunTracked = true;
            std::memcpy(f.gunPose, seated, sizeof(f.gunPose));
            f.frontGrip[0] = 0.0f, f.frontGrip[1] = row.grab[1] + 0.09f, f.frontGrip[2] = row.grab[2] + 0.15f;
            f.left = true;
            f.spare = true;
            std::memcpy(f.glove, glove, sizeof(f.glove));
            handmag::Update(f);
            handmag::Update(f);
            f.squeeze = 1.0f;
            const handmag::Result taken = handmag::Update(f);
            handmag::Result last = taken;
            for (int i = 0; i < 20; ++i)
                last = handmag::Update(f);
            for (int i = 1; i <= 12; ++i) {
                float moved[12];
                std::memcpy(moved, glove, sizeof(moved));
                moved[7] -= 0.01f * std::min(i, 8);
                std::memcpy(f.glove, moved, sizeof(f.glove));
                last = handmag::Update(f);
            }
            Soup soup;
            float drawn[12];
            DrawnGlove(f.glove, last, drawn);
            if (last.mag) {
                AddMagazine(soup, mag, plate, last.magPose);
                AddGlove(soup, last.byBase ? row.baseFingers : row.fingers, drawn, false);
            } else {
                AddMagazine(soup, mag, plate, seated);
                AddGlove(soup, row.baseFingers, drawn, false);
            }
            float c[3] = {centre[0], centre[1] - 0.06f, centre[2]};
            DrawRow(take, r, soup, c, span + 0.06f);
            std::printf("  the take, the hand at the base grip's place turned %.0f degrees: the share %.2f; taken %d by its %s; 8 cm down: %s%s\n", angles[r], taken.baseShare,
                        taken.grabbed, taken.byBase ? "base" : "middle", last.mag ? (last.byBase ? "in the hand by its base" : "in the hand by its middle") : "nothing in the hand",
                        last.mag && !last.holding ? " (still on the gun)" : "");
        }
        handmag::SetBaseGrip(false);
        handmag::Clear();
        take.Save((out + "\\" + row.shape + "_take.bmp").c_str());
    }

    // A frame as the game feeds it: the left hand with this glove on the seated gun.
    const auto frameWith = [&](const float* glove) {
        handmag::Frame f;
        f.dt = 1.0f / 72.0f;
        f.gun = &g;
        f.gunTracked = true;
        std::memcpy(f.gunPose, seated, sizeof(f.gunPose));
        f.frontGrip[0] = 0.0f, f.frontGrip[1] = row.grab[1] + 0.09f, f.frontGrip[2] = row.grab[2] + 0.15f;
        f.left = true;
        f.spare = true;
        std::memcpy(f.glove, glove, sizeof(f.glove));
        return f;
    };
    // The base grip's glove at its place turned about its palm's normal through its middle.
    float baseGlove[12], baseAt[3], palmOnGun[3];
    handmag::GloveFor(g, seated, baseGlove, 0, true);
    Apply(baseGlove, kHandMiddle, baseAt);
    Turn(baseGlove, meshdump::kPalm, palmOnGun);
    Normalize(palmOnGun);

    // The heading: turned about the palm's normal, squeezed, held, drawn 8 cm down and held there.
    {
        const float angles[6] = {0.0f, 40.0f, -40.0f, 80.0f, 90.0f, 180.0f};
        meshdump::Image heading(meshdump::kTile * 4, meshdump::kTile * 6);
        handmag::SetBaseGrip(true);
        for (int r = 0; r < 6; ++r) {
            float glove[12];
            TurnAboutAxis(baseGlove, baseAt, palmOnGun, angles[r] * 3.14159265f / 180.0f, glove);
            handmag::Clear();
            handmag::Frame f = frameWith(glove);
            handmag::Update(f);
            handmag::Update(f);
            f.squeeze = 1.0f;
            const handmag::Result taken = handmag::Update(f);
            handmag::Result last = taken;
            for (int i = 0; i < 20; ++i)
                last = handmag::Update(f);
            for (int i = 1; i <= 12; ++i) {
                std::memcpy(f.glove, glove, sizeof(f.glove));
                f.glove[7] -= 0.01f * std::min(i, 8);
                last = handmag::Update(f);
            }
            Soup soup;
            float drawn[12];
            DrawnGlove(f.glove, last, drawn);
            if (last.mag) {
                AddMagazine(soup, mag, plate, last.magPose);
                AddGlove(soup, last.byBase ? row.baseFingers : row.fingers, drawn, false);
            } else {
                AddMagazine(soup, mag, plate, seated);
                AddGlove(soup, row.baseFingers, drawn, false);
            }
            float c[3] = {centre[0], centre[1] - 0.06f, centre[2]};
            DrawRow(heading, r, soup, c, span + 0.08f);
            const float share = handmag::BaseShare(g, seated, glove, 0);  // (the gun's pose the identity: its own inverse)
            std::printf("  the heading, the hand at the base grip's place turned %.0f degrees about its palm's normal: the share %.2f; %s%s; 8 cm down: %s%s\n", angles[r], share,
                        taken.grabbed ? "taken by its " : "not taken", taken.grabbed ? (taken.byBase ? "base" : "middle") : "",
                        last.mag ? (last.byBase ? "in the hand by its base" : "in the hand by its middle") : "nothing in the hand", last.mag && !last.holding ? " (still on the gun)" : "");
        }
        handmag::SetBaseGrip(false);
        handmag::Clear();
        heading.Save((out + "\\" + row.shape + "_heading.bmp").c_str());
    }

    // The ease: the forearm straight back along the gun (the turn about the palm's normal that brings the forearm's way in the gun's level plane nearest
    // straight back), taken by its base, drawn down 1 cm a frame.
    {
        float bestErr = 1e9f, bestAngle = 0.0f;
        for (int d = -1800; d <= 1800; ++d) {
            float t[12], forearm[3];
            TurnAboutAxis(baseGlove, baseAt, palmOnGun, d * 0.1f * 3.14159265f / 180.0f, t);
            const float back[3] = {-meshdump::kAlong[0], -meshdump::kAlong[1], -meshdump::kAlong[2]};
            Turn(t, back, forearm);
            const float err = std::fabs(std::atan2(forearm[0], -forearm[2]));
            if (err < bestErr)
                bestErr = err, bestAngle = d * 0.1f;
        }
        float glove[12];
        TurnAboutAxis(baseGlove, baseAt, palmOnGun, bestAngle * 3.14159265f / 180.0f, glove);
        meshdump::Image ease(meshdump::kTile * 4, meshdump::kTile * 6);
        handmag::SetBaseGrip(true);
        handmag::Clear();
        handmag::Frame f = frameWith(glove);
        handmag::Update(f);
        handmag::Update(f);
        f.squeeze = 1.0f;
        const handmag::Result taken = handmag::Update(f);
        for (int i = 0; i < 6; ++i)
            handmag::Update(f);
        handmag::Result lastOn{}, rows[4]{};
        float lastOnGlove[12] = {}, rowGlove[4][12] = {}, freeGlove[12] = {};
        int at = -1;
        for (int i = 1; i <= 16 && at < 3; ++i) {
            std::memcpy(f.glove, glove, sizeof(f.glove));
            f.glove[7] -= 0.01f * std::min(i, 10);
            const handmag::Result r = handmag::Update(f);
            if (at < 0 && !r.pulledOut) {
                lastOn = r;
                std::memcpy(lastOnGlove, f.glove, sizeof(lastOnGlove));
                continue;
            }
            if (at < 0)
                std::memcpy(freeGlove, f.glove, sizeof(freeGlove));
            ++at;
            rows[at] = r;
            std::memcpy(rowGlove[at], f.glove, sizeof(rowGlove[at]));
        }
        const auto drawFrame = [&](int r, const handmag::Result& result, const float* real) {
            Soup soup;
            float drawn[12];
            DrawnGlove(real, result, drawn);
            AddMagazine(soup, mag, plate, result.mag ? result.magPose : seated);
            AddGlove(soup, row.baseFingers, drawn, false);
            float c[3] = {centre[0], centre[1] - 0.03f, centre[2]};
            DrawRow(ease, r, soup, c, span + 0.16f);
        };
        drawFrame(0, lastOn, lastOnGlove);
        for (int k = 0; k < 4; ++k)
            drawFrame(k + 1, rows[k], rowGlove[k]);
        {
            // The real hand at the frame it came free, the magazine as that hand has it by the base table (where it went at once before the fix).
            float hold[12], place[12];
            handmag::HoldFor(g, hold, 0, true);
            Compose(freeGlove, hold, place);
            Soup soup;
            AddMagazine(soup, mag, plate, place);
            AddGlove(soup, row.baseFingers, freeGlove, false);
            float c[3] = {centre[0], centre[1] - 0.03f, centre[2]};
            DrawRow(ease, 5, soup, c, span + 0.16f);
        }
        std::printf("  the ease, the forearm straight back (turned %.1f degrees about the palm's normal): the share %.2f (the palm %.0f degrees off the base grip's, the "
                    "heading %.0f); taken %d by its %s; the glove drawn on the gun %.2f, then %.2f %.2f %.2f %.2f as it came free and after\n",
                    bestAngle, taken.baseShare, taken.basePalmOff, taken.baseHeadingOff, taken.grabbed, taken.byBase ? "base" : "middle", lastOn.gloveBlend,
                    rows[0].gloveBlend, rows[1].gloveBlend, rows[2].gloveBlend, rows[3].gloveBlend);
        handmag::SetBaseGrip(false);
        handmag::Clear();
        ease.Save((out + "\\" + row.shape + "_ease.bmp").c_str());
    }
    DrawCloseUp(out, row, g, mag, plate);
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc < 3) {
        std::fprintf(stderr, "usage: basegripview <dump folder> <out folder> [shape ...]\n");
        return 1;
    }
    const std::string dir = argv[1], out = argv[2];
    if (!meshdump::LoadGlove(dir, g_glove, g_gloveTris)) {
        std::fprintf(stderr, "the gloves' mesh dump isn't in %s\n", dir.c_str());
        return 1;
    }
    magbase::BuildSets(g_glove, g_sets);
    for (size_t i = 0; i < g_glove.size(); ++i) {
        const meshdump::GloveVertex& v = g_glove[i];
        int best = 0;
        for (int s = 1; s < 4; ++s)
            if (v.weight[s] > v.weight[best])
                best = s;
        if (v.finger == -1 && (v.bone[best] == 0 || v.bone[best] == 4 || v.bone[best] == 5))
            g_cuff.push_back(static_cast<int>(i));
    }
    int failed = 0;
    for (const magbaserows::Row& row : magbaserows::kRows) {
        bool wanted = argc == 3;
        for (int i = 3; i < argc; ++i)
            wanted = wanted || !std::strcmp(argv[i], row.shape);
        if (!wanted)
            continue;
        if (!Draw(dir, out, row)) {
            std::printf("%s: its dumps aren't all in %s\n", row.name, dir.c_str());
            ++failed;
        }
    }
    return failed;
}
