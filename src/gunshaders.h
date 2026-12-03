#pragma once

// The mod's own shaders made at a gun's first moments, here so they can be compiled ahead (shadercache.h) and measured offline
// (tools/firstholdtest.cpp): the scope's zoom and a sight's markings (scopezoom.cpp: the first sight seen, each new sight's markings), the
// casings moved with the gun (effects.cpp: the first casing) and the game's own casings hidden (casings.cpp), the flash's quads moved with the
// gun (effects.cpp: the first shot). Their texts are as they were in those files, byte for byte, and so is each one's compile (its source's
// name, function, profile, macros and flags): the code made is the same.

#include <d3dcompiler.h>

#include "shadercache.h"

namespace gunshaders {

inline constexpr char kScopeZoom[] = R"(
cbuffer Lens : register(b0) {
    float4x4 vp;          // the arms' space to clip
    float4x4 inverseVp;
    float4 scopeX, scopeY, scopeZ;  // its axes in the arms' space (xyz)
    float4 eye;           // this eye, in the arms' space; w: the power
    float4 middle;        // the eyepiece's middle in the arms' space; w: its radius
    float4 view;          // the viewport: x, y, width, height
    float4 size;          // the copy's width, height; z 1: dark glass
    float4 marksAt;       // x: the sheet of this sight's markings per unit of slope; y: 1 with any
    float4 sharpen;       // x: how much its edges are steepened
    float4 secondX, secondY, secondW;  // with its own picture: a way in the arms' space into that picture (scopeview.h)
};
Texture2D picture : register(t0);
Texture2D marks : register(t1);
SamplerState linearClamp : register(s0);
SamplerState marksSampler : register(s1);

// The picture is in light as it is, the sun many times brighter than anything: filters that overshoot are worked in light squeezed into 0-1, or the sun leaves a dark ring round it.
float3 Squeeze(float3 c) {
    c = max(c, 0.0);
    return c / (1.0 + max(max(c.r, c.g), c.b));
}
float3 Unsqueeze(float3 c) {
    return c / max(1.0 - max(max(c.r, c.g), c.b), 0.001);
}
float3 Read(float2 uv) {
    return Squeeze(picture.SampleLevel(linearClamp, uv, 0).rgb);
}

// The picture a good way nearer: each of its pixels is several of the lens's. A smooth cubic through them looks blurred (the user, 2026-11-05: "way too blurry"), a sharp one shows them as blocks. So an edge-following filter, AMD's FSR 1
// EASU (MIT licence: Copyright (c) 2021 Advanced Micro Devices, Inc.; this is its float form, in squeezed light): across an edge its kernel's narrow, along it long, so a staircase of pixels comes out a clean line. Twelve texels, by Gather.
void TapF(inout float3 aC, inout float aW, float2 off, float2 dir, float2 len, float lob, float clp, float3 c) {
    float2 v = float2(off.x * dir.x + off.y * dir.y, off.x * -dir.y + off.y * dir.x) * len;
    const float d2 = min(dot(v, v), clp);
    float wB = 2.0 / 5.0 * d2 - 1.0;
    float wA = lob * d2 - 1.0;
    wB *= wB;
    wA *= wA;
    wB = 25.0 / 16.0 * wB - (25.0 / 16.0 - 1.0);
    const float w = wB * wA;
    aC += c * w;
    aW += w;
}
void SetF(inout float2 dir, inout float len, float w, float lA, float lB, float lC, float lD, float lE) {
    const float dc = lD - lC, cb = lC - lB;
    float lenX = 1.0 / max(max(abs(dc), abs(cb)), 1e-5);
    const float dirX = lD - lB;
    dir.x += dirX * w;
    lenX = saturate(abs(dirX) * lenX);
    len += lenX * lenX * w;
    const float ec = lE - lC, ca = lC - lA;
    float lenY = 1.0 / max(max(abs(ec), abs(ca)), 1e-5);
    const float dirY = lE - lA;
    dir.y += dirY * w;
    lenY = saturate(abs(dirY) * lenY);
    len += lenY * lenY * w;
}
float3 Texel(float r, float g, float b) {
    return Squeeze(float3(r, g, b));
}
float3 Nearer(float2 uv) {
    const float2 texel = 1.0 / size.xy;
    float2 pp = uv * size.xy - 0.5;
    const float2 fp = floor(pp);
    pp -= fp;
    //    b c
    //  e f g h
    //  i j k l
    //    n o
    const float2 p0 = (fp + float2(1.0, -1.0)) * texel, p1 = (fp + float2(0.0, 1.0)) * texel, p2 = (fp + float2(2.0, 1.0)) * texel, p3 = (fp + float2(1.0, 3.0)) * texel;
    const float4 r0 = picture.GatherRed(linearClamp, p0), g0 = picture.GatherGreen(linearClamp, p0), b0 = picture.GatherBlue(linearClamp, p0);
    const float4 r1 = picture.GatherRed(linearClamp, p1), g1 = picture.GatherGreen(linearClamp, p1), b1 = picture.GatherBlue(linearClamp, p1);
    const float4 r2 = picture.GatherRed(linearClamp, p2), g2 = picture.GatherGreen(linearClamp, p2), b2 = picture.GatherBlue(linearClamp, p2);
    const float4 r3 = picture.GatherRed(linearClamp, p3), g3 = picture.GatherGreen(linearClamp, p3), b3 = picture.GatherBlue(linearClamp, p3);
    const float3 b_ = Texel(r0.x, g0.x, b0.x), c_ = Texel(r0.y, g0.y, b0.y);
    const float3 i_ = Texel(r1.x, g1.x, b1.x), j_ = Texel(r1.y, g1.y, b1.y), f_ = Texel(r1.z, g1.z, b1.z), e_ = Texel(r1.w, g1.w, b1.w);
    const float3 k_ = Texel(r2.x, g2.x, b2.x), l_ = Texel(r2.y, g2.y, b2.y), h_ = Texel(r2.z, g2.z, b2.z), g_ = Texel(r2.w, g2.w, b2.w);
    const float3 o_ = Texel(r3.z, g3.z, b3.z), n_ = Texel(r3.w, g3.w, b3.w);
    const float3 toLuma = float3(0.5, 1.0, 0.5);
    const float bL = dot(b_, toLuma), cL = dot(c_, toLuma), iL = dot(i_, toLuma), jL = dot(j_, toLuma), fL = dot(f_, toLuma), eL = dot(e_, toLuma), kL = dot(k_, toLuma), lL = dot(l_, toLuma), hL = dot(h_, toLuma), gL = dot(g_, toLuma), oL = dot(o_, toLuma), nL = dot(n_, toLuma);
    float2 dir = float2(0.0, 0.0);
    float len = 0.0;
    SetF(dir, len, (1.0 - pp.x) * (1.0 - pp.y), bL, eL, fL, gL, jL);
    SetF(dir, len, pp.x * (1.0 - pp.y), cL, fL, gL, hL, kL);
    SetF(dir, len, (1.0 - pp.x) * pp.y, fL, iL, jL, kL, nL);
    SetF(dir, len, pp.x * pp.y, gL, jL, kL, lL, oL);
    const float dirR = dot(dir, dir);
    if (dirR < 1.0 / 32768.0)
        dir = float2(1.0, 0.0);
    else
        dir /= sqrt(dirR);
    len = len * 0.5;
    len *= len;
    const float stretch = dot(dir, dir) / max(abs(dir.x), abs(dir.y));
    const float2 len2 = float2(1.0 + (stretch - 1.0) * len, 1.0 - 0.5 * len);
    const float lob = 0.5 + ((1.0 / 4.0 - 0.04) - 0.5) * len;
    const float clp = 1.0 / lob;
    const float3 min4 = min(min(f_, g_), min(j_, k_)), max4 = max(max(f_, g_), max(j_, k_));
    float3 aC = float3(0.0, 0.0, 0.0);
    float aW = 0.0;
    TapF(aC, aW, float2(0.0, -1.0) - pp, dir, len2, lob, clp, b_);
    TapF(aC, aW, float2(1.0, -1.0) - pp, dir, len2, lob, clp, c_);
    TapF(aC, aW, float2(-1.0, 1.0) - pp, dir, len2, lob, clp, i_);
    TapF(aC, aW, float2(0.0, 1.0) - pp, dir, len2, lob, clp, j_);
    TapF(aC, aW, float2(0.0, 0.0) - pp, dir, len2, lob, clp, f_);
    TapF(aC, aW, float2(-1.0, 0.0) - pp, dir, len2, lob, clp, e_);
    TapF(aC, aW, float2(1.0, 1.0) - pp, dir, len2, lob, clp, k_);
    TapF(aC, aW, float2(2.0, 1.0) - pp, dir, len2, lob, clp, l_);
    TapF(aC, aW, float2(2.0, 0.0) - pp, dir, len2, lob, clp, h_);
    TapF(aC, aW, float2(1.0, 0.0) - pp, dir, len2, lob, clp, g_);
    TapF(aC, aW, float2(1.0, 2.0) - pp, dir, len2, lob, clp, o_);
    TapF(aC, aW, float2(0.0, 2.0) - pp, dir, len2, lob, clp, n_);
    float3 color = clamp(aC / max(aW, 1e-5), min4, max4);
    // Then steepened a little, by how much it stands out from a picture's pixel round it; less near black or white. No further than what's really next to it, or it rings.
    if (sharpen.x > 0.0) {
        const float3 n0 = Read(uv + float2(0.0, -texel.y)), n1 = Read(uv + float2(-texel.x, 0.0)), n2 = Read(uv + float2(texel.x, 0.0)), n3 = Read(uv + float2(0.0, texel.y));
        const float3 lowest = min(min(min(n0, n1), min(n2, n3)), color), highest = max(max(max(n0, n1), max(n2, n3)), color);
        const float3 around = (n0 + n1 + n2 + n3) * 0.25;
        const float3 room = saturate(min(lowest, 1.0 - highest) / max(highest, 0.001));
        color = clamp(color + (color - around) * sqrt(room) * sharpen.x, lowest, highest);
    }
    return Unsqueeze(saturate(color));
}

float4 PS(float4 pos : SV_Position) : SV_Target {
    const float2 ndc = float2((pos.x - view.x) / view.z * 2.0 - 1.0, 1.0 - (pos.y - view.y) / view.w * 2.0);
    float4 far4 = mul(inverseVp, float4(ndc, 0.5, 1.0));
    const float3 ray = normalize(far4.xyz / far4.w - eye.xyz);
    // The disc's own mesh gives its shape. From the wrong side nothing is seen through it.
    const float along = dot(ray, scopeZ.xyz);
    if (along < 0.2)
        discard;
    const float3 toPlane = ray * dot(middle.xyz - eye.xyz, scopeZ.xyz) / along + eye.xyz - middle.xyz;
    const float off = length(toPlane);
    // The same way in, with its angle from the scope's line divided by the power: what's seen there.
    const float2 slope = float2(dot(ray, scopeX.xyz), dot(ray, scopeY.xyz)) / along / eye.w;
    const float3 way = scopeZ.xyz + scopeX.xyz * slope.x + scopeY.xyz * slope.y;
#ifdef OWN_PICTURE
    // A picture really drawn along the sight's line, for this frame: what's looked at where it is. The edge of it dark, past what it was drawn for.
    const float3 c2 = float3(dot(secondX.xyz, way), dot(secondY.xyz, way), dot(secondW.xyz, way));
    const float2 uv = c2.z > 0.0 ? float2(c2.x / c2.z * 0.5 + 0.5, 0.5 - c2.y / c2.z * 0.5) : float2(-1.0, -1.0);
    float3 color = Nearer(uv) * size.w;  // (its light against the eyes')
    color *= 1.0 - smoothstep(0.96, 1.0, max(abs(uv.x - 0.5), abs(uv.y - 0.5)) * 2.0);
#else
    const float4 clip = mul(vp, float4(eye.xyz + way * 1000.0, 1.0));
    const float2 at = float2(clip.x / clip.w * 0.5 + 0.5, 0.5 - clip.y / clip.w * 0.5);
    const float2 uv = (view.xy + at * view.zw) / size.xy;
    float3 color = size.z > 0.5 ? float3(0.0, 0.0, 0.0) : Nearer(uv);
#endif
    // Its lines, numbers and aim points, by the same slope: they stay on what's under them as the eye moves.
    if (marksAt.y > 0.5) {
        const float2 m = float2(0.5 + slope.x * marksAt.x, 0.5 - slope.y * marksAt.x);
        const float4 mark = marks.Sample(marksSampler, m);
        if (m.x >= 0.0 && m.x <= 1.0 && m.y >= 0.0 && m.y <= 1.0)
            color = color * (1.0 - mark.a) + mark.rgb * 5.0;  // bright ones as the game's: five times their colour
    }
    // A scope only shows so wide a view: with the eye well off its line, or looking in from far to one side, what's beyond that is black, as through a real one. Not a reflex sight, which has no such thing.
    if (eye.w > 1.2)
        color *= 1.0 - smoothstep(0.30, 0.38, length(slope) * eye.w);
    // The glass's edge a little dark, as the view's edge through a scope is.
    return float4(color * lerp(1.0, eye.w > 1.2 ? 0.25 : 1.0, smoothstep(0.82, 1.0, off / middle.w)), 1.0);
}

// A sight's markings onto a sheet of their own, once: from the game's sheet, each piece where its slope is.
cbuffer Map : register(b0) {
    float4 mapScale;  // x: to the sheet's -1..1
    float4 mapColor;
};
Texture2D gameSheet : register(t0);
SamplerState sheetSampler : register(s0);

void MarkVS(float2 at : POSITION, float2 st : TEXCOORD0, out float4 pos : SV_Position, out float2 uv : TEXCOORD0) {
    pos = float4(at * mapScale.x, 0.0, 1.0);
    uv = st;
}
float4 DarkPS(float4 pos : SV_Position, float2 uv : TEXCOORD0) : SV_Target {
    const float t = gameSheet.Sample(sheetSampler, uv).r;
    return float4(0.0, 0.0, 0.0, t);
}
float4 BrightPS(float4 pos : SV_Position, float2 uv : TEXCOORD0) : SV_Target {
    const float t = gameSheet.Sample(sheetSampler, uv).r;
    return float4(mapColor.rgb * t, t);
}
)";
inline constexpr char kCasingsMove[] = R"(
cbuffer Move : register(b0) { float4 d0, d1, d2, port, reach; uint count, pad0, pad1, pad2; };
RWByteAddressBuffer dst : register(u0);
[numthreads(16, 1, 1)] void Main(uint3 id : SV_DispatchThreadID) {
    if (id.x >= count)
        return;
    const uint at = id.x * 48;
    float4 m0 = asfloat(dst.Load4(at)), m1 = asfloat(dst.Load4(at + 16)), m2 = asfloat(dst.Load4(at + 32));
    // The gun's move times the casing's placement (3x4 rows: turn | place).
    float4 n0 = d0.x * m0 + d0.y * m1 + d0.z * m2 + float4(0, 0, 0, d0.w);
    float4 n1 = d1.x * m0 + d1.y * m1 + d1.z * m2 + float4(0, 0, 0, d1.w);
    float4 n2 = d2.x * m0 + d2.y * m1 + d2.z * m2 + float4(0, 0, 0, d2.w);
    // reach: all the way that near the port, not at all that far (metres).
    float w = reach.z * saturate((reach.y - distance(float3(m0.w, m1.w, m2.w), port.xyz)) / (reach.y - reach.x));
    dst.Store4(at, asuint(lerp(m0, n0, w)));
    dst.Store4(at + 16, asuint(lerp(m1, n1, w)));
    dst.Store4(at + 32, asuint(lerp(m2, n2, w)));
}
)";
inline constexpr char kFlashQuadsMove[] = R"(
cbuffer Move : register(b0) { float4 d0, d1, d2, muzzle, axis, reach; uint quads, stride, pad0, pad1; };
RWByteAddressBuffer vertices : register(u0);
[numthreads(64, 1, 1)] void Main(uint3 id : SV_DispatchThreadID) {
    if (id.x >= quads)
        return;
    const uint first = id.x * 4 * stride;
    float3 p[4];
    float3 centre = 0;
    for (uint k = 0; k < 4; ++k) {
        p[k] = asfloat(vertices.Load3(first + k * stride));
        centre += p[k] / 4;
    }
    // How far along the barrel's line from the muzzle, how far off it; reach: across, all the way and not at all, then along;
    // muzzle.w: how far behind the muzzle it counts all the way, axis.w: how much is left of the moment after firing.
    const float3 rel = centre - muzzle.xyz;
    const float along = dot(rel, axis.xyz);
    const float across = length(rel - along * axis.xyz);
    const float w = axis.w * saturate((reach.y - across) / (reach.y - reach.x)) * saturate((reach.w - along) / (reach.w - reach.z)) *
                    saturate((along + muzzle.w + 0.4) / 0.4);
    if (w <= 0)
        return;
    for (uint v = 0; v < 4; ++v) {
        const float3 moved = float3(dot(d0.xyz, p[v]) + d0.w, dot(d1.xyz, p[v]) + d1.w, dot(d2.xyz, p[v]) + d2.w);
        vertices.Store3(first + v * stride, asuint(lerp(p[v], moved, w)));
    }
}
)";
inline constexpr char kCasingsHide[] = R"(
cbuffer Hide : register(b0) { float4 port; uint count, pad0, pad1, pad2; };
RWByteAddressBuffer dst : register(u0);
[numthreads(16, 1, 1)] void Main(uint3 id : SV_DispatchThreadID) {
    if (id.x >= count)
        return;
    const uint at = id.x * 48;
    const float3 p = float3(asfloat(dst.Load(at + 12)), asfloat(dst.Load(at + 28)), asfloat(dst.Load(at + 44)));
    // Near the game's own gun: the player's, which the mod throws its own in place of. All its vertices on one point: nothing drawn.
    if (distance(p, port.xyz) < port.w) {
        dst.Store4(at, uint4(0, 0, 0, 0));
        dst.Store4(at + 16, uint4(0, 0, 0, 0));
        dst.Store4(at + 32, uint4(0, 0, 0, 0));
    }
}
)";

// The scope's zoom read from a picture of its own (scopeview.h).
inline const D3D_SHADER_MACRO kOwnPicture[] = {{"OWN_PICTURE", "1"}, {nullptr, nullptr}};

// Each compile as its file made it.
inline const shadercache::Shader kZoom{"scopezoom", kScopeZoom, sizeof(kScopeZoom) - 1, "PS", "ps_5_0", nullptr, D3DCOMPILE_OPTIMIZATION_LEVEL3};
inline const shadercache::Shader kZoomOwn{"scopezoom", kScopeZoom, sizeof(kScopeZoom) - 1, "PS", "ps_5_0", kOwnPicture, D3DCOMPILE_OPTIMIZATION_LEVEL3};
inline const shadercache::Shader kMarksVs{"scopezoom", kScopeZoom, sizeof(kScopeZoom) - 1, "MarkVS", "vs_5_0", nullptr, D3DCOMPILE_OPTIMIZATION_LEVEL3};
inline const shadercache::Shader kMarksDark{"scopezoom", kScopeZoom, sizeof(kScopeZoom) - 1, "DarkPS", "ps_5_0", nullptr, D3DCOMPILE_OPTIMIZATION_LEVEL3};
inline const shadercache::Shader kMarksBright{"scopezoom", kScopeZoom, sizeof(kScopeZoom) - 1, "BrightPS", "ps_5_0", nullptr, D3DCOMPILE_OPTIMIZATION_LEVEL3};
inline const shadercache::Shader kCasings{"casings", kCasingsMove, sizeof(kCasingsMove) - 1, "Main", "cs_5_0", nullptr, 0};
inline const shadercache::Shader kFlashQuads{"flash quads", kFlashQuadsMove, sizeof(kFlashQuadsMove) - 1, "Main", "cs_5_0", nullptr, 0};
inline const shadercache::Shader kCasingsHidden{"casings hidden", kCasingsHide, sizeof(kCasingsHide) - 1, "Main", "cs_5_0", nullptr, 0};

// All of them, the slowest first (the zoom's two, about 150 ms each): what skin.cpp hands the warm-up when weapon.txt "firsthold 1" is first read.
inline const shadercache::Shader* const kAll[] = {&kZoom, &kZoomOwn, &kFlashQuads, &kCasings, &kMarksBright, &kMarksDark, &kCasingsHidden, &kMarksVs};

}  // namespace gunshaders
