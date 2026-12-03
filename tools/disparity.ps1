# How far apart the two eyes see a thing: each patch of the left eye's picture found in the right eye's picture along the same rows, and the shift that
# fits it best, in pixels (the right eye's x less the left eye's: near things come out negative, the far world near 0). For the mounted gun's arms in
# stereo (docs/research/mounted_gun.md 14): the gunner's forearm against the M2's receiver beside it. A thing drawn the same for both eyes (the defect of
# 2026-12-02: the game's gunner arms in the Humvee's seat, 0 px while the receiver they hold was about -94 px) shows 0 here, however near it is.
# No game needed: it only reads pictures (the eye bursts' _L and _R pictures, tools\burst.ps1, each one eye).
#   disparity.ps1 -Left p_L.png -Right p_R.png -Patch "forearm:1040,1520,1160,1640;receiver:960,1060,1120,1160"
#   disparity.ps1 -Pair p.png -Patch ...      a picture of both eyes side by side (the left eye the left half): the halves are compared, each patch in the
#                                             left half's own pixels
#   disparity.ps1 -SelfTest                   made-up pictures with known shifts (a near thing, a thing drawn alike in both, a near thing a half pixel
#                                             further, a flat patch)
#   -Patch   name:x0,y0,x1,y1 (pixels of the left eye's picture, from its top left; x1 and y1 not included), as many as wanted, ";" between them
#   -Range   the shifts tried, each way (pixels; 200 by default)
#   -Against the patch the others are compared with (its name): each other patch's shift less its own, and whether a patch that ought to be as near (the
#            hands on the receiver's grips) is within -Within pixels of it (24 by default)
#   -Judge   with -Against, the patches judged against it (names, "," between them): only those can be OFF; the rest (the far street, a bar nearer than
#            the grip) are printed against it, "not judged" (each read on its own shift). Without it every other patch is judged (as before).
# What it prints, a line a patch: the best shift (to a tenth of a pixel, from the two shifts beside the best), the mean difference there and at 0 (0 to
# 255), the patch's own spread (a flat patch tells nothing: no verdict), and how clearly the best stands out (its difference against the median of all
# shifts tried); then, with -Against, each patch against that one. The exit code: 0 every patch told, 1 a patch could not be told (flat, out of the
# picture, or no clear best), 2 a judged patch with -Against more than -Within off.
param([string]$Left = '', [string]$Right = '', [string]$Pair = '', [string]$Patch = '', [int]$Range = 200, [string]$Against = '', [double]$Within = 24,
      [string]$Judge = '', [switch]$SelfTest)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;

namespace Disparity {

public class Grey {
    public int W, H;
    public float[] V;  // 0 to 255, rows from the top
    public static Grey From(Bitmap b, int x0, int width) {
        var g = new Grey { W = width, H = b.Height, V = new float[width * b.Height] };
        var data = b.LockBits(new Rectangle(0, 0, b.Width, b.Height), ImageLockMode.ReadOnly, PixelFormat.Format24bppRgb);
        try {
            var row = new byte[data.Stride];
            for (int y = 0; y < b.Height; ++y) {
                Marshal.Copy(IntPtr.Add(data.Scan0, y * data.Stride), row, 0, data.Stride);
                for (int x = 0; x < width; ++x) {
                    int i = (x0 + x) * 3;
                    g.V[y * width + x] = 0.114f * row[i] + 0.587f * row[i + 1] + 0.299f * row[i + 2];
                }
            }
        } finally {
            b.UnlockBits(data);
        }
        return g;
    }
}

public class Result {
    public string Name;
    public bool Told;
    public string Why = "";
    public double Shift, AtBest, AtZero, Spread, Median;
}

public static class Match {
    // The patch [x0, x1) x [y0, y1) of l found in r along the same rows: for each whole shift d in [-range, range] the mean absolute difference of the
    // pixels both pictures have; the best, refined to a tenth by the parabola through it and its two neighbours.
    public static Result Find(Grey l, Grey r, string name, int x0, int y0, int x1, int y1, int range) {
        var res = new Result { Name = name };
        if (x0 < 0 || y0 < 0 || x1 > l.W || y1 > l.H || x1 - x0 < 8 || y1 - y0 < 8) {
            res.Why = "out of the picture (or under 8 pixels)";
            return res;
        }
        double sum = 0, sum2 = 0;
        int n = 0;
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x) {
                double v = l.V[y * l.W + x];
                sum += v; sum2 += v * v; ++n;
            }
        double mean = sum / n;
        res.Spread = Math.Sqrt(Math.Max(0.0, sum2 / n - mean * mean));
        var diffs = new double[2 * range + 1];
        for (int k = 0; k <= 2 * range; ++k) {
            int d = k - range;
            double s = 0;
            int c = 0;
            for (int y = y0; y < y1; ++y) {
                int lo = Math.Max(x0, -d), hi = Math.Min(x1, r.W - d);
                for (int x = lo; x < hi; ++x) {
                    s += Math.Abs(l.V[y * l.W + x] - r.V[y * r.W + x + d]);
                    ++c;
                }
            }
            diffs[k] = c >= n / 2 ? s / c : double.MaxValue;
        }
        int best = 0;
        for (int k = 1; k <= 2 * range; ++k)
            if (diffs[k] < diffs[best])
                best = k;
        var sorted = (double[])diffs.Clone();
        Array.Sort(sorted);
        res.Median = sorted[sorted.Length / 2];
        res.AtBest = diffs[best];
        res.AtZero = diffs[range];
        double shift = best - range;
        if (best > 0 && best < 2 * range && diffs[best - 1] < double.MaxValue && diffs[best + 1] < double.MaxValue) {
            double a = diffs[best - 1], b = diffs[best], c = diffs[best + 1];
            double den = a - 2 * b + c;
            if (den > 1e-9)
                shift += 0.5 * (a - c) / den;
        }
        res.Shift = shift;
        if (res.Spread < 4.0)
            res.Why = "flat (its own spread under 4 of 255): tells nothing";
        else if (res.AtBest == double.MaxValue)
            res.Why = "not found in the other picture";
        else if (!(res.AtBest < 0.6 * res.Median))
            res.Why = "no clear best (its difference not under 0.6 of the median shift's)";
        else if (best == 0 || best == 2 * range)
            res.Why = "the best at the end of the range: try a wider -Range";
        else
            res.Told = true;
        return res;
    }

    // A made-up picture pair: a noisy texture, and patches of it the right picture has moved by known shifts.
    public static void Made(int w, int h, int seed, int[][] moved, out Grey l, out Grey r) {
        var rnd = new Random(seed);
        l = new Grey { W = w, H = h, V = new float[w * h] };
        r = new Grey { W = w, H = h, V = new float[w * h] };
        // A smooth texture (blobs) so a shift is told by its shape.
        var coarse = new float[(w / 8 + 2) * (h / 8 + 2)];
        for (int i = 0; i < coarse.Length; ++i)
            coarse[i] = (float)(rnd.NextDouble() * 200 + 20);
        int cw = w / 8 + 2;
        Func<double, double, float> tex = (x, y) => {
            double fx = x / 8.0, fy = y / 8.0;
            int ix = (int)Math.Floor(fx), iy = (int)Math.Floor(fy);
            double tx = fx - ix, ty = fy - iy;
            ix = Math.Max(0, Math.Min(cw - 2, ix)); iy = Math.Max(0, Math.Min(h / 8, iy));
            double a = coarse[iy * cw + ix], b = coarse[iy * cw + ix + 1], c = coarse[(iy + 1) * cw + ix], d = coarse[(iy + 1) * cw + ix + 1];
            return (float)(a * (1 - tx) * (1 - ty) + b * tx * (1 - ty) + c * (1 - tx) * ty + d * tx * ty);
        };
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                l.V[y * w + x] = r.V[y * w + x] = tex(x, y);
        // Each {x0, y0, x1, y1, shift tenths, flat}: drawn at x in the left picture and at x + shift in the right (its own texture, offset).
        foreach (var m in moved) {
            double s = m[4] / 10.0;
            for (int y = m[1]; y < m[3]; ++y)
                for (int x = m[0]; x < m[2]; ++x) {
                    float v = m[5] != 0 ? 128f : tex(x * 0.7 + 400, y * 0.9 + 50);
                    l.V[y * w + x] = v;
                }
            for (int y = m[1]; y < m[3]; ++y)
                for (int xr = 0; xr < w; ++xr) {
                    double xl = xr - s;
                    if (xl < m[0] || xl >= m[2] - 1)
                        continue;
                    float v = m[5] != 0 ? 128f : tex(xl * 0.7 + 400, y * 0.9 + 50);
                    r.V[y * w + xr] = v;
                }
        }
    }
}
}
'@

# Each patch's line, then (with -Against) each against that one; the exit code in $script:Code (0, 1 a patch not told, 2 a judged one OFF). $judge: the
# names judged ("," between them; empty: every patch but the reference).
function Write-Results($results, $against, $within, [string]$judge = '') {
    $judged = @($judge -split ',' | ForEach-Object { $_.Trim() } | Where-Object { $_ })
    $script:Code = 0
    $ref = $null
    foreach ($r in $results) {
        if ($r.Told) {
            Write-Output ('{0,-12} shift {1,7:F1} px   difference there {2,6:F2}, at 0 {3,6:F2} (of 255); its spread {4,5:F1}; the median shift''s {5,6:F2}' -f $r.Name, $r.Shift, $r.AtBest, $r.AtZero, $r.Spread, $r.Median)
        } else {
            Write-Output ('{0,-12} NOT TOLD: {1} (best shift {2:F1}, there {3:F2}, at 0 {4:F2}, spread {5:F1})' -f $r.Name, $r.Why, $r.Shift, $r.AtBest, $r.AtZero, $r.Spread)
            $script:Code = [Math]::Max($script:Code, 1)
        }
        if ($against -and $r.Name -eq $against) { $ref = $r }
    }
    if (-not $against) { return }
    if (-not $ref -or -not $ref.Told) {
        Write-Output "against ${against}: not told, nothing compared"
        $script:Code = [Math]::Max($script:Code, 1)
        return
    }
    foreach ($r in $results) {
        if ($r.Name -eq $against -or -not $r.Told) { continue }
        $off = $r.Shift - $ref.Shift
        if ($judged.Count -gt 0 -and $judged -notcontains $r.Name) {
            Write-Output ('{0,-12} against {1}: {2,7:F1} px (not judged)' -f $r.Name, $against, $off)
            continue
        }
        $verdict = if ([Math]::Abs($off) -le $within) { 'within' } else { 'OFF' }
        Write-Output ('{0,-12} against {1}: {2,7:F1} px ({3} {4} px)' -f $r.Name, $against, $off, $verdict, $within)
        if ($verdict -eq 'OFF') { $script:Code = 2 }
    }
    # (a judged name with no patch of that name: said, not told)
    foreach ($j in $judged) {
        if (-not ($results | Where-Object { $_.Name -eq $j })) {
            Write-Output "judge ${j}: no patch of that name"
            $script:Code = [Math]::Max($script:Code, 1)
        }
    }
}

function Get-Patches([string]$text) {
    $list = @()
    foreach ($p in ($text -split ';')) {
        $p = $p.Trim()
        if (-not $p) { continue }
        $name, $box = $p -split ':', 2
        $n = $box -split ',' | ForEach-Object { [int]$_.Trim() }
        if ($n.Count -ne 4) { throw "a patch is name:x0,y0,x1,y1 ($p)" }
        $list += , @($name.Trim(), $n[0], $n[1], $n[2], $n[3])
    }
    return $list
}

if ($SelfTest) {
    # A near thing moved -94 px (the receiver), one drawn alike in both (0: the defect's arms), one moved -95.5 px (the arms put right, a half pixel),
    # a flat patch (no verdict).
    $w = 900; $h = 400
    $moved = @(
        [int[]]@(300, 40, 420, 140, -940, 0),
        [int[]]@(520, 40, 640, 140, 0, 0),
        [int[]]@(300, 200, 420, 300, -955, 0),
        [int[]]@(700, 200, 800, 300, 0, 1)
    )
    $l = $null; $r = $null
    [Disparity.Match]::Made($w, $h, 7, $moved, [ref]$l, [ref]$r)
    $results = @(
        [Disparity.Match]::Find($l, $r, 'near', 300, 40, 420, 140, 200),
        [Disparity.Match]::Find($l, $r, 'alike', 520, 40, 640, 140, 200),
        [Disparity.Match]::Find($l, $r, 'nearhalf', 300, 200, 420, 300, 200),
        [Disparity.Match]::Find($l, $r, 'flat', 700, 200, 800, 300, 200)
    )
    Write-Results $results 'near' 24
    $ok = $results[0].Told -and [Math]::Abs($results[0].Shift + 94.0) -lt 0.3 -and $results[1].Told -and [Math]::Abs($results[1].Shift) -lt 0.3 -and
          $results[2].Told -and [Math]::Abs($results[2].Shift + 95.5) -lt 0.4 -and -not $results[3].Told
    # -Judge: the three told patches against the near one, every one judged (the alike one OFF: 2), then only the half-pixel one judged (the alike one
    # printed, not judged: 0), then a judged name with no patch (1). The flat patch left out (not told: 1 on its own).
    $told = @($results[0], $results[1], $results[2])
    Write-Results $told 'near' 24; $all = $script:Code
    Write-Results $told 'near' 24 'nearhalf'; $one = $script:Code
    Write-Results $told 'near' 24 'nearhalf,hand'; $none = $script:Code
    $judgeOk = $all -eq 2 -and $one -eq 0 -and $none -eq 1
    if ($ok -and $judgeOk) { 'SELF-TEST PASS: -94 found, 0 found, -95.5 found to 0.4 px, the flat patch not told; -Judge: all judged 2, one judged 0, a name with no patch 1'; exit 0 }
    "SELF-TEST FAIL (shifts $ok; -Judge: all $all, one $one, no patch $none)"; exit 1
}

if (-not $Patch) { throw 'give -Patch "name:x0,y0,x1,y1;..." (or -SelfTest)' }
if ($Pair) {
    $b = [System.Drawing.Bitmap]::FromFile((Resolve-Path $Pair).Path)
    try {
        $half = [int]($b.Width / 2)
        $gl = [Disparity.Grey]::From($b, 0, $half)
        $gr = [Disparity.Grey]::From($b, $half, $half)
    } finally { $b.Dispose() }
} else {
    if (-not $Left -or -not $Right) { throw 'give -Left and -Right (or -Pair)' }
    $bl = [System.Drawing.Bitmap]::FromFile((Resolve-Path $Left).Path)
    $br = [System.Drawing.Bitmap]::FromFile((Resolve-Path $Right).Path)
    try {
        if ($bl.Width -ne $br.Width -or $bl.Height -ne $br.Height) { throw 'the two pictures are not the same size' }
        $gl = [Disparity.Grey]::From($bl, 0, $bl.Width)
        $gr = [Disparity.Grey]::From($br, 0, $br.Width)
    } finally { $bl.Dispose(); $br.Dispose() }
}
$results = @()
foreach ($p in (Get-Patches $Patch)) {
    $results += [Disparity.Match]::Find($gl, $gr, $p[0], $p[1], $p[2], $p[3], $p[4], $Range)
}
"pictures {0} x {1}, each patch searched {2} px each way" -f $gl.W, $gl.H, $Range
Write-Results $results $Against $Within $Judge
exit $script:Code
