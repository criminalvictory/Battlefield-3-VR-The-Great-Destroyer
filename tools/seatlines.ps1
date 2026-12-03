# seatlines.ps1: the gunner seat's per-second "Seat arms (seatarms 1: placed for each eye): this second ..." lines (src\skin.cpp's LogSeatArms) in a time
# span of a log, one row a second, judged by the moving-head check's rules (docs/research/mounted_gun.md 16.5, 18.3, 19.4), with the "View:", "Head test:"
# and seat lines beside them; and the totals. Reads the log only.
#   seatlines.ps1 [-From HH:mm:ss] [-To HH:mm:ss] [-Log path] [-Csv out.csv] [-Rows] [-PerFrame n] [-VpPerFrame n] [-Fold 0|1]
#   -Log         the mod's log (build\bf3vr.log beside this tools folder by default); -Tail its last lines read (400000)
#   -PerFrame    the gunner views a frame (the Humvee's 4: 2 a pass). 0 (the default): read from the seat's own seconds, the commonest N / frames among
#                the seconds with nothing left as the game made them, and said; a vehicle not yet seen (Swordbreaker's truck) is judged by its own count
#   -VpPerFrame  the weapon camera's 80-byte view-projections a frame (the Humvee's 6); 0: read the same way
#   -Fold        the seatfold the run had (the line says it each second; -1, the default: as each line says): with 1 every body draw is folded or
#                counted left (F + E = N), E is 0 in a second where nothing was left as the game made it, and otherwise no more than that pass's body draws
#                for each view left (N / frames / 2 each, rounded up); with 0, F and E are 0
# Lines from before the body draws were counted (main before lane-next-1202) parse too: their body columns stay empty and aren't judged.
param([string]$From = '00:00:00', [string]$To = '99', [string]$Log = '', [string]$Csv = '', [int]$Tail = 400000, [switch]$Rows, [int]$PerFrame = 0,
      [int]$VpPerFrame = 0, [int]$Fold = -1)
$root = Split-Path $PSScriptRoot
if (-not $Log) { $Log = Join-Path $root 'build\bf3vr.log' }
if (-not (Test-Path $Log)) { "no log at $Log"; exit 1 }
$re = 'this second (\d+) of the gunner''s first-person views: (\d+) moved to their pass''s eye \((\d+) to the first view''s eye, (\d+) to the second''s; the longest ([\d.]+) mm\), (\d+) at their eye already; (\d+) of them told by their place alone \(their place ([\d.]+) mm off at the worst\), (\d+) given the picture''s own rows \(theirs, the weapon camera''s, ([\d.]+) degrees off on average, ([\d.]+) at the worst\); made from the eyes'' middle (\d+), the game''s camera (\d+), the first view''s eye (\d+), the second''s (\d+); the arms'' space''s origin ([^;]+); left as the game made them: (\d+) with their pass not known \((\d+) of them [^)]*\), (\d+) at no place of a view build[^,]*, (\d+) at a place of the body''s but looking elsewhere; the passes'' main views: the first pass at the first view''s eye (\d+), at the second''s (\d+), the second pass (\d+) and (\d+); (\d+) frames, each pass''s word from its main views: the first pass the first view (\d+), the second (\d+), none (\d+); the second pass the first (\d+), the second (\d+), none (\d+); (\d+) views in the world from the eyes'' middle; view-projections \(80 bytes, only counted, never moved\): (\d+) of the weapon camera''s in the world \((\d+) in the first view''s pass, (\d+) in the second''s, (\d+) with their pass not known; ([\d.]+) degrees across and ([\d.]+) up, the last\), (\d+) at a place of the body''s at another field of view, (\d+) at a place but looking elsewhere, (\d+) at an eye \(main views\), (\d+) in the arms'' space, (\d+) not the seat''s'
# The soldier's own body draws (since lane-next-1202): "N seen, F with their body's bones folded onto their eye, E <left unfolded ...> (seatfold S)".
$reBody = 'body draws \([^)]*\): (\d+) seen, (\d+) with their body''s bones folded onto their eye, (\d+) [^(]*\(seatfold (\d+)\)'
$lines = Get-Content $Log -Tail $Tail | Where-Object { $_.Length -gt 14 -and $_[0] -eq '[' -and $_.Substring(1, 12) -ge $From -and $_.Substring(1, 8) -le $To }
$out = New-Object System.Collections.Generic.List[object]
$other = New-Object System.Collections.Generic.List[string]
foreach ($l in $lines) {
  if ($l -match 'Seat arms \(seatarms 1: placed for each eye\): this second') {
    if ($l -match $re) {
      $g = $matches
      $row = [pscustomobject]@{ t = $l.Substring(1, 8); N = [int]$g[1]; moved = [int]$g[2]; a = [int]$g[3]; b = [int]$g[4]; longmm = [double]$g[5]; atEye = [int]$g[6]
        byPlace = [int]$g[7]; placemm = [double]$g[8]; rows = [int]$g[9]; degAvg = [double]$g[10]; degMax = [double]$g[11]; srcMid = [int]$g[12]; srcGame = [int]$g[13]
        src0 = [int]$g[14]; src1 = [int]$g[15]; origin = $g[16]; noPass = [int]$g[17]; noPassPic = [int]$g[18]; noPlace = [int]$g[19]; elsewhere = [int]$g[20]
        F = [int]$g[25]; world = [int]$g[32]; V = [int]$g[33]; c = [int]$g[34]; d = [int]$g[35]; vpNoPass = [int]$g[36]; vpAcross = [double]$g[37]; vpUp = [double]$g[38]
        vpOtherFov = [int]$g[39]; vpElsewhere = [int]$g[40]; vpMain = [int]$g[41]; vpInArms = [int]$g[42]; vpNotSeat = [int]$g[43]
        bodyN = $null; bodyF = $null; bodyE = $null; fold = $null }
      if ($l -match $reBody) { $row.bodyN = [int]$matches[1]; $row.bodyF = [int]$matches[2]; $row.bodyE = [int]$matches[3]; $row.fold = [int]$matches[4] }
      $out.Add($row)
    } else { $other.Add('UNPARSED ' + $l.Substring(0, [Math]::Min(300, $l.Length))) }
  } elseif ($l -match 'View: \d+ of the last second|Head test: (started|ended|off|another)|Mounted gun: on foot|Mounted gun: a vehicle''s seat|Mounted gun: seatarms|Seat arms \(seatarms 1\)|Views: the game draws from its scripted camera no more|Camera: a scripted scene begins|Aim: mouse aim|Aim: the view steered|Seat arms:   \+|Seat arms \(seatarms 1\):|Seat arms: the soldier') {
    $other.Add($l.Substring(0, [Math]::Min(400, $l.Length)))
  }
}
if ($Csv) { $out | Export-Csv -Path $Csv -NoTypeInformation }
"seconds parsed: $($out.Count) (from $Log)"
# The views a frame, read from the seat's own seconds when not given: the commonest whole N / frames among the seconds with nothing left as the game made
# them (the climb-in's first and last seconds aside). The Humvee's: 4 gunner views and 6 view-projections a frame.
function Commonest([object[]]$values) { ($values | Group-Object | Sort-Object Count -Descending | Select-Object -First 1).Name }
$clean = @($out | Where-Object { $_.F -gt 0 -and $_.noPass -eq 0 -and $_.noPlace -eq 0 -and $_.elsewhere -eq 0 })
if ($PerFrame -le 0 -and $clean.Count) { $PerFrame = [int](Commonest @($clean | ForEach-Object { [Math]::Round($_.N / $_.F) })); "gunner views a frame: $PerFrame (read from $($clean.Count) seconds with nothing left)" }
elseif ($PerFrame -gt 0) { "gunner views a frame: $PerFrame (given)" }
if ($VpPerFrame -le 0 -and $clean.Count) { $VpPerFrame = [int](Commonest @($clean | ForEach-Object { [Math]::Round($_.V / $_.F) })); "view-projections a frame: $VpPerFrame (read)" }
elseif ($VpPerFrame -gt 0) { "view-projections a frame: $VpPerFrame (given)" }
if ($Rows) { $out | Format-Table t, N, moved, a, b, longmm, atEye, byPlace, placemm, rows, degAvg, degMax, noPass, noPlace, elsewhere, F, V, c, d, vpNoPass, vpUp, vpAcross, vpOtherFov, bodyN, bodyF, bodyE, fold -AutoSize | Out-String -Width 300 }
$half = [Math]::Max(1, $PerFrame)
$bad = @($out | Where-Object { $_.moved -ne $_.N -or ($PerFrame -gt 0 -and $_.N -ne $PerFrame * $_.F) -or $_.noPass -gt 0 -or $_.noPlace -gt 0 -or $_.elsewhere -gt 0 -or $_.N -eq 0 -or [Math]::Abs($_.a - $_.b) -gt $half })
"seconds failing the per-second rule (every gunner view moved, N = $PerFrame x frames, a and b within $half, nothing left as the game made them): $($bad.Count) (16.5: 1-2 frames at no place at a stop or before the move-out are written down, more than 2 in a pass fail)"
foreach ($x in $bad) { '  {0}: N {1} moved {2} ({3}/{4}) frames {5} ({6}x = {7}); left: pass not known {8}, no place {9}, elsewhere {10}' -f $x.t, $x.N, $x.moved, $x.a, $x.b, $x.F, $PerFrame, ($PerFrame * $x.F), $x.noPass, $x.noPlace, $x.elsewhere }
$vbad = @($out | Where-Object { ($VpPerFrame -gt 0 -and $_.V -ne $VpPerFrame * $_.F) -or $_.vpOtherFov -gt 0 })
"seconds failing the view-projection rule (V = $VpPerFrame x frames, 0 at another field of view): $($vbad.Count)"
foreach ($x in $vbad) { '  {0}: V {1} ({2}/{3}, not known {4}) frames {5} ({6}x = {7}); another FOV {8}; up {9} across {10}' -f $x.t, $x.V, $x.c, $x.d, $x.vpNoPass, $x.F, $VpPerFrame, ($VpPerFrame * $x.F), $x.vpOtherFov, $x.vpUp, $x.vpAcross }
# 16.5's counting rule for their passes (c and d each V/2, 0 not known): the 12-02 runs counted every one "with their pass not known" (MOVINGHEAD_2026-12-02.md:
# a counting rule's FAIL, nothing is moved by them), so it is said apart, a count.
$vpass = @($out | Where-Object { [Math]::Abs($_.c - $_.d) -gt [Math]::Max(1, $VpPerFrame) -or $_.vpNoPass -gt 0 })
"seconds off 16.5's counting of the view-projections' passes (c and d within $([Math]::Max(1, $VpPerFrame)), 0 not known; only counted, never moved): $($vpass.Count) of $($out.Count), not known in all $(($out | Measure-Object vpNoPass -Sum).Sum)"
# The soldier's own body draws (19.4): N seen each second (0: these draws aren't the seat's: take a draw list); with seatfold 1 each folded or left (F + E
# = N), E only where a view was left as the game made it, at most that pass's body draws for each; with seatfold 0 none folded or counted left.
$withBody = @($out | Where-Object { $null -ne $_.bodyN })
if ($withBody.Count) {
  $bbad = New-Object System.Collections.Generic.List[string]
  foreach ($x in $withBody) {
    $fold = if ($Fold -ge 0) { $Fold } else { $x.fold }
    $left = $x.noPass + $x.noPlace + $x.elsewhere
    $perPass = if ($x.F -gt 0) { [Math]::Ceiling($x.bodyN / $x.F / 2.0) } else { 0 }
    $why = @()
    if ($x.bodyN -eq 0) { $why += 'no body draw seen (not the seat''s: take a draw list)' }
    if ($fold -eq 1) {
      if ($x.bodyF + $x.bodyE -ne $x.bodyN) { $why += "F + E = $($x.bodyF + $x.bodyE), not N" }
      if ($left -eq 0 -and $x.bodyE -gt 0) { $why += "E $($x.bodyE) with nothing left as the game made it" }
      if ($left -gt 0 -and $x.bodyE -gt $perPass * $left) { $why += "E $($x.bodyE) above $perPass x $left views left" }
    } elseif ($x.bodyF -ne 0 -or $x.bodyE -ne 0) { $why += "seatfold 0 but F $($x.bodyF), E $($x.bodyE)" }
    if ($why.Count) { $bbad.Add(('  {0}: N {1} F {2} E {3} (seatfold {4}; views left {5}, body draws a pass {6}): {7}' -f $x.t, $x.bodyN, $x.bodyF, $x.bodyE, $fold, $left, $perPass, ($why -join '; '))) }
  }
  "seconds failing the body-draw rule (N seen; with seatfold 1 F + E = N and E only for views left, at most a pass's draws each; with seatfold 0 F = E = 0): $($bbad.Count) of $($withBody.Count)"
  foreach ($b in $bbad) { $b }
  "body draws: $(($withBody | Measure-Object bodyN -Sum).Sum) seen, $(($withBody | Measure-Object bodyF -Sum).Sum) folded, $(($withBody | Measure-Object bodyE -Sum).Sum) left unfolded; a second $(($withBody | Measure-Object bodyN -Minimum).Minimum)-$(($withBody | Measure-Object bodyN -Maximum).Maximum)"
} else { 'body draws: not in these lines (a build from before lane-next-1202)' }
if ($out.Count) {
  $sumN = ($out | Measure-Object N -Sum).Sum; $sumM = ($out | Measure-Object moved -Sum).Sum; $sumF = ($out | Measure-Object F -Sum).Sum
  $sumL = ($out | ForEach-Object { $_.noPass + $_.noPlace + $_.elsewhere } | Measure-Object -Sum).Sum
  "totals: $sumN gunner views, $sumM moved, $sumL left as the game made them, $sumF frames; rows given $(($out | Measure-Object rows -Sum).Sum), their degrees off: average of the seconds' averages $([Math]::Round(($out | Measure-Object degAvg -Average).Average, 2)), worst $(($out | Measure-Object degMax -Maximum).Maximum); place worst $(($out | Measure-Object placemm -Maximum).Maximum) mm; frames a second $(($out | Measure-Object F -Minimum).Minimum)-$(($out | Measure-Object F -Maximum).Maximum)"
  "view-projections: $(($out | Measure-Object V -Sum).Sum) of the weapon camera's ($(($out | Measure-Object c -Sum).Sum) / $(($out | Measure-Object d -Sum).Sum), not known $(($out | Measure-Object vpNoPass -Sum).Sum)); up $(($out | Measure-Object vpUp -Minimum).Minimum)-$(($out | Measure-Object vpUp -Maximum).Maximum), across $(($out | Measure-Object vpAcross -Minimum).Minimum)-$(($out | Measure-Object vpAcross -Maximum).Maximum); another FOV $(($out | Measure-Object vpOtherFov -Sum).Sum)"
}
'--- other lines'
$other
