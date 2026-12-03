# scenesnapcheck.ps1: the in-game check of the hand-over after a scripted moment (weapon.txt "scenesnap", on by default since 2026-12-03; its offline half
# is build\scenesnaptest.exe). The owner after Semper Fidelis and Swordbreaker in the headset: "once the whatever animation you're going through is
# over, like I want my arms back immediately". At each scene's end it sees it proves, from the mod's own log and both eyes' pictures:
#   - the hands' gate open in the frame the scene's end is known: "Bare hands: allowed" within 40 ms (two pictures: the boundary and one to confirm the end) of "Views: the game draws from its scripted camera
#     no more" (or "the head's turn is in the game's camera again"); before: 503-529 ms (the owner's log of 2026-12-03, 15 scene ends);
#   - the game's raise of the gun not followed ("Hands: the game raises the M4A1 after its scene ...: not followed"), when the game raises one;
#   - both eyes' pictures of the first frames after it (weapon.txt "sceneburst 10": build\eye_burst_0.bmp to _9.bmp, readied as the scene begins and
#     taken from the picture its end is known in), moved at once into <Hold>\<run>\scene_NN_<time>\ with a contact sheet (sheet.png) and, for each
#     picture, how much the arms' and the gun's part of each eye changed from the picture before (the game's raise: the gun and arms coming up from
#     below, a big change in pictures 1-9; the player's own hands still on the gun where the controllers hold it: small).
# What to look at in each sheet (a person or an agent): picture 0 is the boundary (drawn before the mod knew the scene was over: it may still show the
# game's arms); in pictures 1-9 the player's own arms holding the gun where the controllers are, in both eyes alike, no arms or gun rising from below,
# no gun drawn where the game holds it.
# It presses nothing and never starts, touches or closes the game: whoever plays (the owner in the headset, or a run's own driver) plays the scenes:
#   Semper Fidelis, the train: the carriages' scenes (the AKS-74u raised by the game after each: 03:00:11, 03:00:27, 03:00:41 in the owner's run), the
#     M1014 by the door, the train's end (a save just before the grapple: build\saves\sf_SaveBeforeC4_2026-11-18, the grapple 3-10 s on, won by Fire);
#   Operation Swordbreaker: the breach (the door kicked in: its scene 03:20:32 to 03:20:34 in the owner's run, the M4A1 raised after it) and the scenes after.
# Usage: powershell -ExecutionPolicy Bypass -File tools\scenesnapcheck.ps1 [-Scenes 8] [-Minutes 30] [-Old] [-Frames 10] [-Hold dir]
#   -Old      "scenesnap 0" (as before) for a run to compare against; else "scenesnap 1" is written (the default anyway)
#   -Scenes   stop after this many scene ends with their pictures (default 8); -Minutes stop after this long (default 30); Ctrl+C stops too
#   -Hold     where the pictures go (default build\survey\scenesnap)
#   -DryRun d a folder standing in for build\ (its bf3vr.log read from the start, its eye_burst_N.bmp copied, not moved; its weapon.txt written and put
#             back): the script's own check, no game needed
# weapon.txt: the check's lines put first (the mod reads the first 1023 bytes), the rest as found; put back byte for byte at the end (weaponkeep.ps1; a
# run killed outright leaves build\weapon.scenesnap.bak, which the next run takes as found). A short stall as each scene begins (the pictures' textures
# made then, in the scene), none at its end.
#   -BuildDir d  the folder the game's bf3vr.dll was loaded from (its log, weapon.txt and pictures are there); default: build\ beside this tools\ folder,
#             so run it from the project folder's tools\ (a lane's worktree has its own build\, which the game doesn't use)
param([int]$Scenes = 8, [double]$Minutes = 30, [switch]$Old, [int]$Frames = 10, [string]$Hold = '', [string]$DryRun = '', [string]$BuildDir = '')
$root = Split-Path $PSScriptRoot
$build = if ($DryRun) { $DryRun } elseif ($BuildDir) { $BuildDir } else { Join-Path $root 'build' }
if ($DryRun -and -not (Test-Path $DryRun)) { "no dry-run folder at $DryRun"; exit 1 }
$w = Join-Path $build 'weapon.txt'; $log = Join-Path $build 'bf3vr.log'
if (-not $Hold) { $Hold = Join-Path $build 'survey\scenesnap' }
if (-not (Test-Path $log)) { "no mod log at $log"; exit 1 }
if (-not $DryRun -and -not (Get-Process bf3 -ErrorAction SilentlyContinue)) { "BF3 isn't running: this check never starts it; start the game and load the level first"; exit 1 }
$Frames = [Math]::Max(2, [Math]::Min(16, $Frames))
. (Join-Path $PSScriptRoot 'weaponkeep.ps1')

Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public static class SnapPics {
    static byte[] Pixels(Bitmap b, out int stride) {
        var d = b.LockBits(new Rectangle(0, 0, b.Width, b.Height), ImageLockMode.ReadOnly, PixelFormat.Format32bppArgb);
        stride = d.Stride;
        var bytes = new byte[d.Stride * b.Height];
        Marshal.Copy(d.Scan0, bytes, 0, bytes.Length);
        b.UnlockBits(d);
        return bytes;
    }
    // The mean difference (0-255 a channel) between two pictures of both eyes side by side, in a box of each eye (fractions of an eye's width and
    // height): {left eye, right eye}. -1 when they can't be read or differ in size.
    public static double[] Diff(string a, string b, double x0, double x1, double y0, double y1) {
        try {
            using (var p = new Bitmap(a)) using (var q = new Bitmap(b)) {
                if (p.Width != q.Width || p.Height != q.Height) return new double[] { -1, -1 };
                int s1, s2;
                byte[] u = Pixels(p, out s1), v = Pixels(q, out s2);
                int eyeW = p.Width / 2;
                var r = new double[2];
                for (int eye = 0; eye < 2; ++eye) {
                    long sum = 0, n = 0;
                    int xa = eye * eyeW + (int)(x0 * eyeW), xb = eye * eyeW + (int)(x1 * eyeW), ya = (int)(y0 * p.Height), yb = (int)(y1 * p.Height);
                    for (int y = ya; y < yb; y += 2)
                        for (int x = xa; x < xb; x += 2) {
                            int i = y * s1 + x * 4;
                            sum += Math.Abs(u[i] - v[i]) + Math.Abs(u[i + 1] - v[i + 1]) + Math.Abs(u[i + 2] - v[i + 2]);
                            n += 3;
                        }
                    r[eye] = n > 0 ? (double)sum / n : -1;
                }
                return r;
            }
        } catch { return new double[] { -1, -1 }; }
    }
    // A contact sheet: the pictures in rows of cols, each thumbWidth wide, its label in its corner.
    public static void Sheet(string[] files, string[] labels, string output, int cols, int thumbWidth) {
        int w = 0, h = 0;
        using (var first = new Bitmap(files[0])) { w = first.Width; h = first.Height; }
        int th = Math.Max(1, h * thumbWidth / w), rows = (files.Length + cols - 1) / cols;
        using (var sheet = new Bitmap(cols * thumbWidth, rows * th))
        using (var g = Graphics.FromImage(sheet))
        using (var font = new Font("Arial", 12, FontStyle.Bold)) {
            g.Clear(Color.Black);
            for (int i = 0; i < files.Length; ++i) {
                int x = (i % cols) * thumbWidth, y = (i / cols) * th;
                try { using (var b = new Bitmap(files[i])) g.DrawImage(b, x, y, thumbWidth, th); } catch { }
                g.FillRectangle(Brushes.Black, x, y, 150, 20);
                g.DrawString(labels[i], font, Brushes.Yellow, x + 3, y + 2);
                g.DrawLine(Pens.Gray, x + thumbWidth / 2, y, x + thumbWidth / 2, y + th);
            }
            sheet.Save(output, ImageFormat.Png);
        }
    }
}
'@

New-Item -ItemType Directory -Force -Path $Hold | Out-Null
$runDir = Join-Path $Hold ('run_' + (Get-Date -Format 'yyyyMMdd_HHmmss'))
New-Item -ItemType Directory -Force -Path $runDir | Out-Null
$notes = Join-Path $runDir 'notes.txt'
function Note([string]$s) { $line = '[{0}] {1}' -f (Get-Date -Format 'HH:mm:ss.fff'), $s; Write-Host $line; Add-Content -Path $notes -Value $line }
function Ms([string]$h, [string]$m, [string]$s, [string]$f) { return ((([int]$h * 60) + [int]$m) * 60 + [int]$s) * 1000 + [int]$f }

# The mod's log from its end now (a dry run's from its start), its new whole lines each look.
$script:pos = if ($DryRun) { 0 } else { (Get-Item $log).Length }
$script:rest = ''
function ReadNew {
    $fs = $null
    try {
        $fs = [IO.File]::Open($log, 'Open', 'Read', 'ReadWrite')
        if ($fs.Length -lt $script:pos) { $script:pos = 0 }  # (a new log: the game started again)
        [void]$fs.Seek($script:pos, 'Begin')
        $buf = New-Object byte[] ($fs.Length - $script:pos)
        $n = $fs.Read($buf, 0, $buf.Length)
        $script:pos += $n
        $text = $script:rest + [Text.Encoding]::UTF8.GetString($buf, 0, $n)
        $cut = $text.LastIndexOf("`n")
        if ($cut -lt 0) { $script:rest = $text; return @() }
        $script:rest = $text.Substring($cut + 1)
        return @($text.Substring(0, $cut) -split "`r?`n")
    } catch { return @() } finally { if ($fs) { $fs.Close() } }
}

$lines = @("sceneburst $Frames", $(if ($Old) { 'scenesnap 0' } else { 'scenesnap 1' }))
WkStart $w -HandOver -Name 'scenesnap'
WkPut $w $lines
Note ("weapon.txt: '" + ($lines -join "', '") + "' first, the rest as found. Play the scenes now (Semper Fidelis's train, Swordbreaker's breach); " +
      "pictures go to $runDir")

$done = New-Object System.Collections.ArrayList
$cur = $null
$deadline = (Get-Date).AddMinutes($Minutes)
$burstFiles = 0..($Frames - 1) | ForEach-Object { Join-Path $build "eye_burst_$_.bmp" }
try {
    while ((Get-Date) -lt $deadline -and $done.Count -lt $Scenes) {
        foreach ($l in (ReadNew)) {
            if ($l -notmatch '^\[(\d\d):(\d\d):(\d\d)\.(\d\d\d)\] (.*)$') { continue }
            $t = Ms $Matches[1] $Matches[2] $Matches[3] $Matches[4]; $text = $Matches[5]; $clock = $l.Substring(1, 12)
            if ($text -like 'Views: the game draws from its scripted camera no more*' -or $text -like "Views: the head's turn is in the game's camera again*") {
                $cur = [pscustomobject]@{ n = $done.Count + 1; end = $t; clock = $clock; allowed = $null; raise = ''; asked = $null; dir = ''; moved = 0; level = $false }
            } elseif (-not $cur) {
                continue
            } elseif ($text -like "Views: a scene's end: * pictures*") {
                $cur.asked = $t
            } elseif ($text -like 'Bare hands: allowed*' -and $null -eq $cur.allowed) {
                $cur.allowed = $t
            } elseif ($text -like 'Hands: the game raises the *') {
                $cur.raise = $text
            } elseif ($text -like 'LAUNCH LEVEL: out of the level*') {
                $cur.level = $true
            } elseif ($text -like 'Depth 3D: burst of * pictures written*') {
                $cur.dir = Join-Path $runDir ('scene_{0:D2}_{1}' -f $cur.n, ($clock -replace '[:.]', ''))
                New-Item -ItemType Directory -Force -Path $cur.dir | Out-Null
                for ($i = 0; $i -lt $Frames; $i++) {
                    $f = $burstFiles[$i]
                    if (-not (Test-Path $f)) { continue }
                    $to = Join-Path $cur.dir ('picture_{0}.bmp' -f $i)
                    if ($DryRun) { Copy-Item $f $to -Force } else { Move-Item $f $to -Force }
                    $cur.moved++
                }
                $gate = if ($null -ne $cur.allowed) { '{0} ms' -f ($cur.allowed - $cur.end) } else { 'not seen yet' }
                Note ("scene end {0} at {1}: the hands' gate opened {2} after it; {3}; {4} pictures kept" -f $cur.n, $cur.clock, $gate,
                      $(if ($cur.raise) { 'the game raised the gun: ' + ($cur.raise -replace '^Hands: ', '') } else { 'no raise said' }), $cur.moved)
                [void]$done.Add($cur)
                $cur = $null
            }
        }
        Start-Sleep -Milliseconds 200
        if ($DryRun -and $script:pos -ge (Get-Item $log).Length) { break }
    }
} finally {
    [void](WkBack $w)
    Note $script:wkSaid
}

# Each scene's pictures: the change in each eye's arms-and-gun part (the lower middle: 25-85 % across, 55-100 % down) from the picture before, and a sheet.
$report = @()
$fails = 0
foreach ($s in $done) {
    $pics = @(0..($Frames - 1) | ForEach-Object { Join-Path $s.dir ('picture_{0}.bmp' -f $_) } | Where-Object { Test-Path $_ })
    $moves = @()
    for ($i = 1; $i -lt $pics.Count; $i++) {
        $d = [SnapPics]::Diff($pics[$i - 1], $pics[$i], 0.25, 0.85, 0.55, 1.0)
        $moves += ('{0}: {1:N1}/{2:N1}' -f $i, $d[0], $d[1])
    }
    if ($pics.Count) {
        $labels = @(0..($pics.Count - 1) | ForEach-Object { if ($_ -eq 0) { '0 boundary' } else { "$_ (+$([int]($_ * 1000 / 72)) ms)" } })
        [SnapPics]::Sheet($pics, $labels, (Join-Path $s.dir 'sheet.png'), 5, 640)
    }
    $gateMs = if ($null -ne $s.allowed) { $s.allowed - $s.end } else { -1 }
    $gateOk = if ($Old) { $true } else { $gateMs -ge 0 -and $gateMs -le 40 }
    $raiseOk = -not $s.raise -or $s.raise -like '*not followed*'
    $ok = $gateOk -and $raiseOk -and $pics.Count -eq $Frames
    if (-not $ok -and -not $s.level) { $fails++ }
    $report += ('scene end {0} at {1}: {2}; the gate {3}; the raise {4}; pictures {5} of {6} ({7}); the change in each eye''s arms-and-gun part ' +
                'from the picture before (left/right, 0-255): {8}') -f $s.n, $s.clock, $(if ($s.level) { 'a level''s end (its load next)' } elseif ($ok) { 'PASS' } else { 'FAIL' }),
               $(if ($gateMs -ge 0) { "open $gateMs ms after it" + $(if ($Old) { ' (scenesnap 0)' } else { '' }) } else { 'not seen open' }),
               $(if ($s.raise) { if ($raiseOk) { 'not followed' } else { 'FOLLOWED' } } else { 'none said' }), $pics.Count, $Frames,
               $(if ($pics.Count) { Join-Path $s.dir 'sheet.png' } else { 'none' }), ($moves -join ', ')
}
Note '---- the hand-over at each scene end ----'
foreach ($r in $report) { Note $r }
Note (('{0} scene ends, {1} failed (the gate within 40 ms of the end, the raise not followed, every picture kept). Look at each sheet: picture 0 is ' +
       'the boundary; pictures 1-{2} must show your own arms holding the gun where the controllers are, both eyes alike, nothing rising from below.') -f $done.Count, $fails, ($Frames - 1))
exit $fails
