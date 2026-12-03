# Writes src\sightmodels.h from the game's own meshes: each part of a sight's markings the game swaps in only zoomed, as its triangles in the part's own bone 0
# (x y z, metres) and their place on the game's sheet of markings (u v). scopemarks.ps1 bakes such parts into slopes for the sights whose zoomed eye was
# measured; these wait for theirs (src\rx01.h bakes its own as soon as its numbers are in).
# The meshes come from the game's files, not from a recording (gamesounds --mesh, as docs\research\g3a3-sights.md says):
#   gamesounds --mesh weapons/accessories/rx01/rx01_reticule_small_1p_mesh --out build\gamemesh\rx01_reticule_small_1p_mesh
# Each part: its mesh's folder under build\gamemesh, its draw's count and start, where its u v are in a vertex (halves), whether its positions are float32.
param([string]$Dir = (Join-Path $PSScriptRoot '..\build\gamemesh'), [string]$Out = (Join-Path $PSScriptRoot '..\src\sightmodels.h'))
$parts = @(
    # The RX01's dot (Scope_HUD_Preset, drawn in its colour), as the G3A3 carries it zoomed (the socket B597CCCC: rx01_reticule_small_1p_mesh): 21 vertices,
    # a disc 0.67 mm round (0 0.0342), flat at z 0; its u v at +28 (the same layout as the ACOG's zoomed parts).
    @{ Name = 'Rx01Dot'; Folder = 'rx01_reticule_small_1p_mesh'; Count = 60; Start = 0; UvAt = 28; F32 = $false; What = 'weapons/accessories/rx01/rx01_reticule_small_1p_mesh 60/0' },
    # The Kobra's marks (Scope_HUD_Preset, drawn in its colour), as the AKS-74u carries them zoomed (its socket 1C687093: kobra_reticule_1p_mesh, the very
    # bytes of build\mesh_18_0_*, which scopemarks.ps1's Kobra row is baked from): 12 vertices, two bars and a post round (0 0.0402), flat at z 0; its u v
    # at +24. src\sightlines.h bakes it along the AKS-74u's own zoomed line.
    @{ Name = 'KobraMarks'; Folder = 'kobra_reticule_1p_mesh'; Count = 18; Start = 0; UvAt = 24; F32 = $false; What = 'weapons/accessories/kobra/kobra_reticule_1p_mesh 18/0' }
)
$code = @'
using System; using System.IO; using System.Globalization; using System.Text;
public static class SightModels {
  static float Half(ushort h) { int s = (h >> 15) & 1, e = (h >> 10) & 0x1F, m = h & 0x3FF; double v = e == 0 ? Math.Pow(2, -14) * (m / 1024.0) : Math.Pow(2, e - 15) * (1 + m / 1024.0); return (float)(s != 0 ? -v : v); }
  // A float as C++ reads it back to the same bits: the shortest round trip, always with a point or an exponent.
  static string F(float f) { string s = f.ToString("R", CultureInfo.InvariantCulture); if (s.IndexOf('.') < 0 && s.IndexOf('E') < 0) s += ".0"; return s + "f"; }
  // Each index's vertex: x y z u v.
  public static string Part(string dir, int count, int start, int uvAt, bool f32) {
    string name = Path.Combine(dir, "mesh_" + count + "_" + start + "_");
    int stride = 32, offset = 0;
    foreach (var l in File.ReadAllLines(name + "dump.txt")) { var p = l.Split(' '); if (p[0] == "vb" && p[1] == "0") { stride = int.Parse(p[3]); offset = int.Parse(p[5]); } }
    var vb = File.ReadAllBytes(name + "vb0.bin"); var ib = File.ReadAllBytes(name + "ib.bin");
    var sb = new StringBuilder();
    for (int i = start; i < start + count; i++) {
      int v = BitConverter.ToUInt16(ib, i * 2); int o = v * stride + offset;
      double x = f32 ? BitConverter.ToSingle(vb, o) : Half(BitConverter.ToUInt16(vb, o)), y = f32 ? BitConverter.ToSingle(vb, o + 4) : Half(BitConverter.ToUInt16(vb, o + 2)),
             z = f32 ? BitConverter.ToSingle(vb, o + 8) : Half(BitConverter.ToUInt16(vb, o + 4));
      double u = Half(BitConverter.ToUInt16(vb, o + uvAt)), w = Half(BitConverter.ToUInt16(vb, o + uvAt + 2));
      sb.Append("{" + F((float)x) + ", " + F((float)y) + ", " + F((float)z) + ", " + F((float)u) + ", " + F((float)w) + "},");
      if ((i - start) % 4 == 3) sb.Append("\n    "); else sb.Append(' ');
    }
    return sb.ToString();
  }
}
'@
if (-not ('SightModels' -as [type])) { Add-Type -TypeDefinition $code }
$sb = New-Object System.Text.StringBuilder
[void]$sb.AppendLine('// Written by tools\sightmodels.ps1 from the game''s own meshes (gamesounds --mesh, into build\gamemesh): each part of a sight''s markings the game swaps in')
[void]$sb.AppendLine('// only zoomed, as its triangles in the part''s own bone 0 (x y z, metres) and their place on the game''s sheet of markings (u v). Pure, no game.')
[void]$sb.AppendLine('#pragma once')
[void]$sb.AppendLine('')
[void]$sb.AppendLine('#include "scopemarks.h"')
[void]$sb.AppendLine('')
[void]$sb.AppendLine('namespace sightmodels {')
[void]$sb.AppendLine('')
[void]$sb.AppendLine('struct Vertex {')
[void]$sb.AppendLine('    float x, y, z, u, v;')
[void]$sb.AppendLine('};')
[void]$sb.AppendLine('')
[void]$sb.AppendLine('// A vertex baked as tools\scopemarks.ps1 bakes one, once the zoomed eye in its part''s bone 0 is known: its slope from that eye''s line,')
[void]$sb.AppendLine('// (x - eye x) / (z - eye z) and (y - eye y) / (z - eye z), in the world''s terms (scale: the first person''s zoomed projection over the world''s), and its')
[void]$sb.AppendLine('// place on the sheet.')
[void]$sb.AppendLine('constexpr scopemarks::Vertex Baked(const Vertex& v, const float* eye, float scale) {')
[void]$sb.AppendLine('    const float d = v.z - eye[2];')
[void]$sb.AppendLine('    return {(v.x - eye[0]) / d * scale, (v.y - eye[1]) / d * scale, v.u, v.v};')
[void]$sb.AppendLine('}')
[void]$sb.AppendLine('')
$missing = 0
foreach ($p in $parts) {
    $folder = Join-Path $Dir $p.Folder
    if (-not (Test-Path (Join-Path $folder "mesh_$($p.Count)_$($p.Start)_dump.txt"))) { "no dump of $($p.Count)/$($p.Start) in $folder for $($p.Name)"; $missing++; continue }
    [void]$sb.AppendLine("// $($p.What): each index's vertex")
    [void]$sb.AppendLine("inline constexpr Vertex k$($p.Name)[] = {")
    [void]$sb.AppendLine("    $(([SightModels]::Part($folder, $p.Count, $p.Start, $p.UvAt, $p.F32)).TrimEnd())")
    [void]$sb.AppendLine('};')
    "$($p.Name): $($p.Count) indices"
}
[void]$sb.AppendLine('')
[void]$sb.AppendLine('}  // namespace sightmodels')
if ($missing) { "nothing written: $missing part(s) without their dump"; exit 1 }
[IO.File]::WriteAllText($Out, ($sb.ToString() -replace "`r?`n", "`r`n"))  # (one kind of line ending, as a checkout has them)
$Out
