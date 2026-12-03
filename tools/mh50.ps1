# mh50.ps1: the moving-head check of a gunner seat's .50 (docs/research/mounted_gun.md 16.5, 18.3, 19.4): one timed pass in the seat, the soldier already
# at its use. The game running, NOBODY IN THE HEADSET (the headless stand-in), the game's window able to come to the front. weapon.txt = this run's test
# lines first, then the hand-over copy's lines (-Bak: made from weapon.txt as it is if it isn't there yet, so make it while weapon.txt is the hand-over's).
# The head moved by build\headtest.txt (written only after the game started: in the seat, or right after the use for the climb-in's end). Bursts
# "burstnow N every": each burst's pictures moved out of build\ at once into -Hold\<plan>_<tag>\. Mouse and keys by SendInput, the game in front. Every
# step's time printed and appended to -Notes. Stops at once (keys and buttons let go, headtest.txt removed, weapon.txt = the copy) if SteamVR's log shows
# a controller waking or the headset's room view, or the mod's log a focused session (somebody in the headset).
#   mh50.ps1 -Plan A|B|C|BC|S [-Seat Humvee|Truck] [-Words 'seatfold 1','...'] [-Bak path] [-WaitUse 45] [-DryRun dir]
#   -Plan A   the hands aiming (mouseaim 1 with standin 1 0 20): the shake file, then the burst file, bursts in each; the gun fired 3 s
#   -Plan B   mouse aim waiting (mouseaim 0): the same head files and bursts; the climb-in's end filmed (burstnow 16 3)
#   -Plan C   the gun pitched to its stops with the head shaking (mouse aim waiting, the mouse turns the turret): bursts at the nose-up and nose-down stops
#             and at rest (the truck's: at its nose-down stop a burst with seatfold as -Words has it, then one with "seatfold 1": 18.3 step 6)
#   -Plan BC  the truck's alone (2026-12-03: every truck seat ends Swordbreaker and needs the owner's walk over the overpass, so its B and C share one
#             seat): mouse aim waiting from the use on (mouseaim 0); the climb-in's end filmed; B's shake at rest with a burst, the gun fired about 3 s with
#             a burst (5-10 s after the use); C's stops (10-20 s): the nose-up stop with the head shaking and a burst, the nose-down stop with the head
#             held 40 degrees right, then 40 left (15 down; tracks of two alike rows, build\headholdR.txt and headholdL.txt) and a burst with seatfold 0
#             and one with seatfold 1 each way; back toward rest; B's burst file (20-31 s) with two bursts; then one burst with seatarms 0 (the flat
#             picture: 18.3 step 7's far world against seatarms 0) and seatarms 1 any again, about 3 s before the truck's move-out (30.5 s)
#   -Plan S   the Humvee's arm spike (19.4): at the nose-down stop with the head shaking four bursts with seatfold as -Words has it, four with "seatfold 1";
#             then the head held 40 degrees right and 15 down (a track of two alike rows: one row is refused), a burst with seatfold 1 and one without
#   -DryRun   a folder standing in for build\ (weapon.txt, weapon.mh50.bak, bf3vr.log, headtest.txt, the bursts' bmp, survey\mh50\) and for SteamVR's log
#             (vrserver.txt in it): nothing is pressed or brought to the front (each SendInput the plan would make is written to input.txt there), the
#             game need not run; a stand-in game writes the log lines the plan waits for (the seat's line, the bursts', the scene's end, on foot)
#   -Seat Humvee  Uprising's Humvee (the 12-02 runs, unchanged): W walked while "usetest 120" uses the prompt ID_H_INT_SP_EARTHQUAKE2_ENTER_GUNNER_SEAT;
#                 its timeline (the seat about 70 s)
#   -Seat Truck   Swordbreaker's end truck (18.3; plan A run 2026-12-03 01:24, plan BC written then): no usetest (its entry isn't a scripted prompt), E tapped within 5 m till the seat's line
#                 "Mounted gun: a vehicle's seat: entry 1 of" comes; its timeline fits its 29 s seat (the climb-in 4.2 s, the earthquake at 19 s); its stops
#                 20 degrees each way (1.5 s and 3 s of mouse); its test words seatarms 1 any and seatfix 1 put in by itself
#   -Words    more test lines for the whole pass (one word each; e.g. 'seatfold 1')
# The lines to read after: tools\seatlines.ps1 -From <the use's time> (16.5's, 18.3's and 19.4's rules), tools\disparity.ps1 on the bursts.
param([string]$Plan = 'A', [ValidateSet('Humvee', 'Truck')][string]$Seat = 'Humvee', [string[]]$Words = @(), [string]$Bak = '', [double]$WaitUse = 45,
      [string]$Notes = '', [string]$Hold = '', [string]$DryRun = '')
$Plan = $Plan.ToUpperInvariant()
if ($Plan -notin 'A', 'B', 'C', 'BC', 'S') { "-Plan A, B, C, BC or S"; exit 1 }
if ($Plan -eq 'S' -and $Seat -ne 'Humvee') { "-Plan S is the Humvee's (the truck's nose-down bursts are in its plan C)"; exit 1 }
if ($Plan -eq 'BC' -and $Seat -ne 'Truck') { "-Plan BC is the truck's (its B and C in one 26 s seat)"; exit 1 }
$root = Split-Path $PSScriptRoot
# build\, or the dry run's folder standing in for it
$build = if ($DryRun) { $DryRun } else { Join-Path $root 'build' }
if ($DryRun -and -not (Test-Path $DryRun)) { "no dry-run folder at $DryRun"; exit 1 }
$w = Join-Path $build 'weapon.txt'; $log = Join-Path $build 'bf3vr.log'; $ht = Join-Path $build 'headtest.txt'
if (-not $Bak) { $Bak = Join-Path $build 'weapon.mh50.bak' }
if (-not $Hold) { $Hold = Join-Path $build 'survey\mh50\bmphold' }
if (-not $Notes) { $Notes = Join-Path $build 'survey\mh50\seat_notes.txt' }
New-Item -ItemType Directory -Force -Path (Split-Path -Parent $Notes) | Out-Null
$steam = $null
try { $steam = (Get-ItemProperty 'HKCU:\Software\Valve\Steam' -ErrorAction Stop).SteamPath } catch {}
$vrLog = if ($DryRun) { Join-Path $DryRun 'vrserver.txt' } elseif ($steam) { Join-Path ($steam -replace '/', '\') 'logs\vrserver.txt' } else { 'C:\Program Files (x86)\Steam\logs\vrserver.txt' }
if (-not (Test-Path $vrLog)) { "no SteamVR log at ${vrLog}: nothing would stop the pass if somebody put the headset on; not run"; exit 1 }
if (-not (Test-Path $log)) { "no mod log at $log"; exit 1 }
# Somebody in the headset ALREADY (2026-12-03 01:53: the owner's walk left the session focused): the watch below reads only new lines, so the state as it
# is now first. The mod's last session state 5 (focused): not run (its head replay refuses then too, xr_runtime.cpp ReplayHead); SteamVR's headset
# (device 0) awake since its last "leaving standby": said.
$lastState = Select-String -Path $log -Pattern 'Session state -> (\d)' | Select-Object -Last 1
if ($lastState -and $lastState.Matches[0].Groups[1].Value -eq '5') {
  "the headset's session is focused (the mod's log: $($lastState.Line.Trim())): somebody may be wearing it, and the head replay refuses then; not run"; exit 4
}
$hmd = Select-String -Path $vrLog -Pattern ' - 0 - (entering|leaving) standby' | Select-Object -Last 1
if ($hmd -and $hmd.Matches[0].Groups[1].Value -eq 'leaving') { "note: SteamVR's headset is awake (its last standby line: $($hmd.Line.Trim()))" }
if (-not (Test-Path $Bak)) {
  if (-not (Test-Path $w)) { "no weapon.txt at $w"; exit 1 }
  Copy-Item $w $Bak
  "the hand-over copy made from weapon.txt as it is now: $Bak (it is put back after the pass)"
}
if ($DryRun) {
  # nothing pressed: each SendInput the plan would make written to input.txt (a fresh powershell.exe: the real input type must not be loaded here)
  if (('MhIn' -as [type]) -and -not ('MhIn' -as [type]).GetField('IsStub')) { 'a dry run needs a fresh powershell.exe (the real input type is loaded here)'; exit 1 }
  if (-not ('MhIn' -as [type])) {
Add-Type @'
using System;
public static class MhIn {
  public static bool IsStub = true;
  public static string LogPath = null;
  static void Rec(string s) { if (LogPath != null) System.IO.File.AppendAllText(LogPath, DateTime.Now.ToString("HH:mm:ss.fff") + " " + s + "\n"); }
  public static void Button(uint flag) { Rec("button 0x" + flag.ToString("X")); }
  public static void Move(int dx, int dy) { Rec("move " + dx + " " + dy); }
  public static void Scan(ushort sc, bool down) { Rec("scan 0x" + sc.ToString("X2") + (down ? " down" : " up")); }
}
'@
  }
  [MhIn]::LogPath = Join-Path $DryRun 'input.txt'
} elseif (('MhIn' -as [type]) -and ('MhIn' -as [type]).GetField('IsStub')) { 'the dry run''s input type is loaded here: run the pass from a fresh powershell.exe'; exit 1 }
if (-not ('MhIn' -as [type])) {
Add-Type @'
using System; using System.Runtime.InteropServices;
[StructLayout(LayoutKind.Sequential)] public struct MHKEY { public ushort wVk; public ushort wScan; public uint dwFlags; public uint time; public IntPtr dwExtraInfo; }
[StructLayout(LayoutKind.Sequential)] public struct MHMOUSE { public int dx; public int dy; public uint mouseData; public uint dwFlags; public uint time; public IntPtr dwExtraInfo; }
[StructLayout(LayoutKind.Explicit)] public struct MHINPUT { [FieldOffset(0)] public uint type; [FieldOffset(8)] public MHKEY ki; [FieldOffset(8)] public MHMOUSE mi; }
public static class MhIn {
  [DllImport("user32.dll")] public static extern uint SendInput(uint n, MHINPUT[] inputs, int size);
  [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
  [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  public static void Button(uint flag) { var i = new MHINPUT[1]; i[0].type = 0; i[0].mi.dwFlags = flag; SendInput(1, i, Marshal.SizeOf(typeof(MHINPUT))); }
  public static void Move(int dx, int dy) { var i = new MHINPUT[1]; i[0].type = 0; i[0].mi.dx = dx; i[0].mi.dy = dy; i[0].mi.dwFlags = 0x1; SendInput(1, i, Marshal.SizeOf(typeof(MHINPUT))); }
  public static void Scan(ushort sc, bool down) { var i = new MHINPUT[1]; i[0].type = 1; i[0].ki.wScan = sc; i[0].ki.dwFlags = 0x8u | (down ? 0u : 0x2u); SendInput(1, i, Marshal.SizeOf(typeof(MHINPUT))); }
}
'@
}
$game = if ($DryRun) { [pscustomobject]@{ Id = 0 } } else { Get-Process bf3 -ErrorAction SilentlyContinue | Select-Object -First 1 }
if (-not $game) { 'BF3 IS NOT RUNNING'; exit 1 }
function Now { (Get-Date).ToString('HH:mm:ss.fff') }
function Note([string]$what) { $l = "$(Now) [$Seat $Plan$(if ($DryRun) { ' dry' })] $what"; $l; Add-Content -Path $Notes -Value $l }
function Front { if ($DryRun) { return $true }; [void](New-Object -ComObject WScript.Shell).AppActivate($game.Id); Start-Sleep -Milliseconds 120; $p = [uint32]0; [void][MhIn]::GetWindowThreadProcessId([MhIn]::GetForegroundWindow(), [ref]$p); return ($p -eq $game.Id) }
$baseLines = @((Get-Content $Bak) | Where-Object { $_.Trim() })
function WKey([string]$l) { return (($l.Trim() -split '\s+')[0]).ToLowerInvariant() }
$script:state = [ordered]@{}
function SetL([string]$line) { $script:state[(WKey $line)] = $line }
function DropL([string]$word) { if ($script:state.Contains($word)) { $script:state.Remove($word) } }
function Put {
  $lines = @($script:state.Values); $keys = @{}; foreach ($l in $lines) { $keys[(WKey $l)] = $true }
  $text = ((@($lines) + @($baseLines | Where-Object { -not $keys.ContainsKey((WKey $_)) })) -join "`n") + "`n"
  for ($i = 0; $i -lt 20; $i++) { try { [IO.File]::WriteAllText($w, $text, (New-Object Text.UTF8Encoding $false)); break } catch { Start-Sleep -Milliseconds 30 } }
  Note ("weapon.txt: " + ($lines -join '; '))
}
function HT([string[]]$lines) {
  $text = ($lines -join "`n") + "`n"
  for ($i = 0; $i -lt 20; $i++) { try { [IO.File]::WriteAllText($ht, $text, (New-Object Text.UTF8Encoding $false)); break } catch { Start-Sleep -Milliseconds 30 } }
  Note ("headtest.txt: " + ($lines -join '; '))
}
function HTOff { if (Test-Path $ht) { Remove-Item $ht -Force; Note 'headtest.txt removed' } }
# the mod's log, read from its end on
$fs = [IO.File]::Open($log, 'Open', 'Read', 'ReadWrite'); [void]$fs.Seek(0, 'End'); $sr = New-Object IO.StreamReader($fs)
$script:seen = New-Object System.Collections.Generic.List[string]
$script:checked = 0
# SteamVR's log, read from its end on (somebody putting the headset on: a controller waking or the room view)
$vfs = [IO.File]::Open($vrLog, 'Open', 'Read', 'ReadWrite'); [void]$vfs.Seek(0, 'End'); $vsr = New-Object IO.StreamReader($vfs)
function Abort([string]$why) {
  foreach ($k in 0x11, 0x1E, 0x1F, 0x20, 0x1D, 0x2A, 0x13, 0x12, 0x2C, 0x2D) { [MhIn]::Scan([uint16]$k, $false) }
  [MhIn]::Button(0x4); [MhIn]::Button(0x10)
  if (Test-Path $ht) { Remove-Item $ht -Force }
  Copy-Item $Bak $w -Force
  Note "STOPPED: $why; keys and buttons let go, headtest.txt removed, weapon.txt = the copy (SHA1 $((Get-FileHash $w -Algorithm SHA1).Hash.Substring(0, 8)))"
  exit 3
}
function Pump {
  while ($true) { $l = $sr.ReadLine(); if ($null -eq $l) { break }; $script:seen.Add($l) }
  while ($true) { $v = $vsr.ReadLine(); if ($null -eq $v) { break }; if ($v -match ' - [12] - leaving standby|room view enabled') { Abort "SteamVR: $v" } }
  for (; $script:checked -lt $script:seen.Count; $script:checked++) { $l = $script:seen[$script:checked]; if ($l -match 'Session state -> 5|session is focused') { Abort "the mod: $l" } }
}
function WaitLine([string]$pat, [double]$sec, [int]$from = -1) {
  if ($from -lt 0) { $from = $script:seen.Count }
  $te = (Get-Date).AddSeconds($sec); $i = $from
  while ($true) { Pump; while ($i -lt $script:seen.Count) { if ($script:seen[$i] -match $pat) { return $script:seen[$i] }; $i++ }; if ((Get-Date) -gt $te) { return $null }; Start-Sleep -Milliseconds 15 }
}
function Short([string]$l) { if (-not $l) { return 'NOT SEEN' }; return $l.Substring(0, [Math]::Min(230, $l.Length)) }
function SinceUse { return ((Get-Date) - $script:useAt).TotalSeconds }
function WaitUntil([double]$s) { while ((SinceUse) -lt $s) { Pump; Start-Sleep -Milliseconds 20 } }
function Burst([string]$tag, [int]$n, [int]$every) {
  Pump; $from = $script:seen.Count
  SetL "burstnow $n $every"; Put; DropL 'burstnow'
  $r = WaitLine 'Depth 3D: burst: \d+ textures ready' 4 $from
  Put  # the burst line taken out at once: any later read of it would start another
  Note "burst ${tag} asked at $([Math]::Round((SinceUse), 2)) s after the use: $(Short $r)"
  $d = WaitLine 'Depth 3D: burst of \d+ pictures written' ([double]($n * $every) / 50.0 + 8) $from
  Note "burst ${tag}: $(Short $d)"
  $dir = Join-Path $Hold "$Seat`_$Plan`_$tag"; New-Item -ItemType Directory -Force $dir | Out-Null
  $files = @(Get-ChildItem (Join-Path $build 'eye_burst_*.bmp') -ErrorAction SilentlyContinue)
  foreach ($f in $files) { Move-Item $f.FullName (Join-Path $dir $f.Name) -Force }
  Note "burst ${tag}: $($files.Count) bmp moved to $dir"
}
function MouseY([int]$dy, [int]$frames, [string]$what) { [void](Front); Note "mouse Y $dy a frame for $frames frames ($what)"; for ($k = 0; $k -lt $frames; $k++) { [MhIn]::Move(0, $dy); Start-Sleep -Milliseconds 13 }; Note "$what done" }
function GetUp {
  $foot = WaitLine 'Mounted gun: on foot' 45 $script:useFrom
  Note "on foot: $(Short $foot) ($([Math]::Round((SinceUse), 2)) s after the use)"
  $gb = WaitLine 'Camera: a scripted scene begins' 4
  Note "after: $(Short $gb)"
  $ge = WaitLine 'Views: the game draws from its scripted camera no more' 12
  Note "after's end: $(Short $ge)"
  HTOff
  SetL 'standin 1 0 0'; Put
  Note 'pass done'
}
$shakeFile = @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 25', 'log 2')
$burstFile = @('burst yaw 60 250 400', 'seconds 15', 'log 2')
try {
  # ---- the use ----
  SetL 'forceheadless 1'; SetL 'standin 1 0 0'; SetL 'viewlog 20'
  if ($Seat -eq 'Truck') { SetL 'seatarms 1 any'; SetL 'seatfix 1' } else { SetL 'usetest 120' }
  foreach ($x in $Words) { if ($x.Trim()) { SetL $x } }
  Put
  if (-not (Front)) { Note 'BF3 NOT IN FRONT' }
  $from = $script:seen.Count; $use = $null; $te = (Get-Date).AddSeconds($WaitUse)
  if ($Seat -eq 'Truck') {
    # E (the use key) within 5 m of the truck: one tap, then up to 2.5 s for the seat's line (a second tap once seated would climb out again)
    while (-not $use -and (Get-Date) -lt $te) {
      [void](Front); [MhIn]::Scan(0x12, $true); Start-Sleep -Milliseconds 90; [MhIn]::Scan(0x12, $false)
      $use = WaitLine "Mounted gun: a vehicle's seat: entry 1 of" 2.5 $from
    }
  } else {
    while (-not $use -and (Get-Date) -lt $te) {
      $use = WaitLine 'game used the prompt ID_H_INT_SP_EARTHQUAKE2_ENTER_GUNNER_SEAT' 0.45 $from
      if (-not $use) { [void](Front); [MhIn]::Scan(0x11, $true); Start-Sleep -Milliseconds 150; [MhIn]::Scan(0x11, $false) }
    }
  }
  if (-not $use) { Note 'the seat was not used: stop'; DropL 'usetest'; Put; exit 1 }
  $script:useAt = Get-Date
  $script:useFrom = $script:seen.Count
  Note "the use: $(Short $use)"
  # the climb-in's end with the head moving: a 30-degree yaw shake from right after the use (not before: the walk follows the head)
  HT @('shake yaw 30 1.0', 'seconds 7', 'log 2')
  # (BC: mouse aim waiting from the use on, so the turret stays at rest through the climb-in too; mouse aim is on until a line says 0)
  if ($Plan -eq 'BC') { SetL 'mouseaim 0' }
  DropL 'usetest'; Put
  $truck = $Seat -eq 'Truck'
  if ($Plan -ne 'C' -and $Plan -ne 'S') {
    WaitUntil $(if ($truck) { 3.8 } else { 4.4 })
    Note "the climb-in's end film at $([Math]::Round((SinceUse), 2)) s after the use"
    Burst 'climbend' 16 3
  }
  $end = WaitLine 'Views: the game draws from its scripted camera no more' 8 $script:useFrom
  Note "climb-in over: $(Short $end)"
  if ($Plan -eq 'BC') {
    # The truck's B and C in its one seat (the climb-in 4.2 s, the earthquake at 19 s, on foot at 30.5 s in pass A), mouse aim waiting all through. Its
    # gun reaches a stop within about 0.4 s of the mouse (the Humvee's camera height in its pass C, 2026-12-02 20:11:53.95-54.25; the truck's stops are
    # 20 degrees each way, 2.2), so 30 frames of mouse up and 50 down; back toward rest about 190 (the Humvee's 333 for its 35 degrees).
    $hR = Join-Path $build 'headholdR.txt'; $hL = Join-Path $build 'headholdL.txt'
    [IO.File]::WriteAllText($hR, "0 -40 -15`n60000 -40 -15`n", (New-Object Text.UTF8Encoding $false))  # (yaw left positive: -40 is 40 to the right)
    [IO.File]::WriteAllText($hL, "0 40 -15`n60000 40 -15`n", (New-Object Text.UTF8Encoding $false))
    try {
      # B: the head shaking about the gun at rest; a burst; the gun fired about 3 s with a burst in it
      WaitUntil 5.6; HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 20', 'log 2')
      WaitUntil 6.6; Burst 'rest1' 4 9
      WaitUntil 7.4; [void](Front); [MhIn]::Button(0x2); Note 'left button down (the .50 fires)'
      WaitUntil 8.2; Burst 'fire' 4 9
      WaitUntil 10.2; [MhIn]::Button(0x4); Note 'left button up'
      # C: the nose-up stop with the head shaking, a burst
      WaitUntil 10.3; MouseY -40 30 'the gun up to its nose-up stop'
      WaitUntil 11.3; Burst 'up1' 4 9
      # the nose-down stop: the head held 40 degrees right (15 down), a burst with seatfold 0 (no line: off) and one with seatfold 1; then 40 left, a
      # burst with seatfold 1 and one with seatfold 0 (weapon.txt read live)
      WaitUntil 12.4; MouseY 40 50 'the gun down to its nose-down stop'
      WaitUntil 13.4; HT @('track headholdR.txt', 'seconds 12', 'log 2')
      WaitUntil 14.6; Burst 'downR_fold0' 4 9
      WaitUntil 15.4; SetL 'seatfold 1'; Put
      WaitUntil 15.8; Burst 'downR_fold1' 4 9
      WaitUntil 16.6; HT @('track headholdL.txt', 'seconds 12', 'log 2')
      WaitUntil 17.6; Burst 'downL_fold1' 4 9
      WaitUntil 18.4; SetL 'seatfold 0'; Put
      WaitUntil 18.8; Burst 'downL_fold0' 4 9
      WaitUntil 19.6; [void](Front); Note 'mouse Y -190 (back toward rest)'; $left = 190; while ($left -gt 0) { $m = [Math]::Min(30, $left); [MhIn]::Move(0, -$m); $left -= $m; Start-Sleep -Milliseconds 14 }
      # B's burst file (60-degree swings) through to the move-out, two bursts
      WaitUntil 19.8; HT @('burst yaw 60 250 400', 'seconds 12', 'log 2')
      WaitUntil 21.6; Burst 'burst1' 4 9
      WaitUntil 24.6; Burst 'burst2' 4 9
      # the flat picture beside them (seatarms 0: the game's own arms; 18.3 step 7's far world), then the test words again before the move-out
      WaitUntil 26.2; SetL 'seatarms 0'; Put
      WaitUntil 26.7; Burst 'flat0' 4 9
      SetL 'seatarms 1 any'; Put
      GetUp
    } finally { Remove-Item $hR, $hL -Force -ErrorAction SilentlyContinue }
    return
  }
  if ($Plan -eq 'C') {
    # the gun pitched to its stops with the head moving (mouse aim waiting, the mouse turns the turret)
    if ($truck) {
      # the truck's 29 s: its stops 20 degrees each way; the nose-down stop's bursts with seatfold as given, then with seatfold 1 (19.4)
      WaitUntil 5.0; [void](Front); SetL 'mouseaim 0'; Put
      WaitUntil 5.5; HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 22', 'log 2')
      WaitUntil 6.5; MouseY -40 115 'the gun up to its stop'
      WaitUntil 9.0; Burst 'up1' 4 9
      WaitUntil 11.0; MouseY 40 230 'the gun down to its other stop'
      WaitUntil 15.0; Burst 'down0' 4 9
      WaitUntil 16.5; SetL 'seatfold 1'; Put
      WaitUntil 17.5; Burst 'down1fold' 4 9
      WaitUntil 20.0; MouseY -40 115 'back toward rest'
      WaitUntil 23.0; Burst 'rest1' 4 9
      GetUp
      return
    }
    # the Humvee's, as on 12-02 (MOVINGHEAD_2026-12-02.md part 1, pass C)
    WaitUntil 8.0
    [void](Front)
    SetL 'mouseaim 0'; Put
    WaitUntil 9.0
    HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 40', 'log 2')
    WaitUntil 12.0
    MouseY -40 172 'the gun up to its stop'
    WaitUntil 16.0; Burst 'up1' 4 9
    WaitUntil 20.0; Burst 'up2' 4 9
    WaitUntil 23.0
    MouseY 40 344 'the gun down to its other stop'
    WaitUntil 30.0; Burst 'down1' 4 9
    WaitUntil 32.0
    [void](Front); Note 'mouse Y -333 (back toward rest)'; $left = 333; while ($left -gt 0) { $m = [Math]::Min(30, $left); [MhIn]::Move(0, -$m); $left -= $m; Start-Sleep -Milliseconds 14 }
    WaitUntil 35.0
    [void](Front); Note 'mouse X +5 a frame for 3 s (the turret turned right)'; for ($k = 0; $k -lt 215; $k++) { [MhIn]::Move(5, 0); Start-Sleep -Milliseconds 13 }
    Note 'mouse X -5 a frame for 3 s (back)'; for ($k = 0; $k -lt 215; $k++) { [MhIn]::Move(-5, 0); Start-Sleep -Milliseconds 13 }
    Note 'turret turns done'
    WaitUntil 44.0; Burst 'rest1' 4 9
    WaitUntil 49.5
    HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 30', 'log 2')
    GetUp
    return
  }
  if ($Plan -eq 'S') {
    # 19.4, the arm spike (the Humvee's): the nose-down stop with the head shaking, four bursts 3 s apart with seatfold as -Words has it (0 without),
    # then four with seatfold 1; then the held pose of C_down1_00 (the head 40 degrees right, 15 down: a track of two alike rows, build\headhold.txt),
    # a burst with seatfold 1 and one without; back toward rest.
    $sf = @($Words | Where-Object { (WKey $_) -eq 'seatfold' })
    WaitUntil 8.0; [void](Front); SetL 'mouseaim 0'; Put
    WaitUntil 9.0; HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 31', 'log 2')
    WaitUntil 12.0; MouseY 40 344 'the gun down to its stop'
    foreach ($k in 0..3) { WaitUntil (18.0 + 3.0 * $k); Burst "down_fold0_$k" 4 9 }
    WaitUntil 28.5; SetL 'seatfold 1'; Put
    foreach ($k in 0..3) { WaitUntil (30.0 + 3.0 * $k); Burst "down_fold1_$k" 4 9 }
    [IO.File]::WriteAllText((Join-Path $build 'headhold.txt'), "0 -40 -15`n60000 -40 -15`n", (New-Object Text.UTF8Encoding $false))
    WaitUntil 40.5; HT @('track headhold.txt', 'seconds 14', 'log 2')
    WaitUntil 43.0; Burst 'held_fold1' 4 9
    if ($sf.Count) { SetL $sf[0] } else { DropL 'seatfold' }; Put
    WaitUntil 46.0; Burst 'held_fold0' 4 9
    WaitUntil 48.0
    [void](Front); Note 'mouse Y -333 (back toward rest)'; $left = 333; while ($left -gt 0) { $m = [Math]::Min(30, $left); [MhIn]::Move(0, -$m); $left -= $m; Start-Sleep -Milliseconds 14 }
    WaitUntil 50.0; HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 30', 'log 2')
    Remove-Item (Join-Path $build 'headhold.txt') -ErrorAction SilentlyContinue
    GetUp
    return
  }
  # ---- A (the hands aiming) or B (mouse aim waiting) ----
  if ($truck) {
    # the truck's 29 s (18.3 steps 4 and 5): the shake file 12 s with the gun fired 3 s in it, then the burst file 8 s; two bursts in each
    WaitUntil 5.0; [void](Front); SetL 'mouseaim 0'; Put
    if ($Plan -eq 'A') { WaitUntil 6.0; $mFrom = $script:seen.Count; SetL 'mouseaim 1'; SetL 'standin 1 0 20'; Put; Note "mouse aim: $(Short (WaitLine 'Aim: the view steered with the mouse' 2.5 $mFrom))" }
    WaitUntil 6.5; HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 12', 'log 2')
    WaitUntil 8.5; Burst 'shake1' 4 9
    WaitUntil 10.0; [void](Front); [MhIn]::Button(0x2); Note 'left button down (the .50 fires)'
    WaitUntil 11.0; Burst 'fire' 4 9
    WaitUntil 13.0; [MhIn]::Button(0x4); Note 'left button up'
    WaitUntil 14.5; Burst 'shake2' 4 9
    WaitUntil 18.8; HT @('burst yaw 60 250 400', 'seconds 8', 'log 2')
    WaitUntil 21.0; Burst 'burst1' 4 9
    WaitUntil 25.0; Burst 'burst2' 4 9
    GetUp
    return
  }
  WaitUntil 8.0
  [void](Front)
  SetL 'mouseaim 0'; Put
  if ($Plan -eq 'A') {
    WaitUntil 9.0
    $mFrom = $script:seen.Count
    SetL 'mouseaim 1'; SetL 'standin 1 0 20'; Put
    $m = WaitLine 'Aim: the view steered with the mouse' 2.5 $mFrom
    Note "mouse aim: $(Short $m)"
  }
  WaitUntil 10.5
  HT $shakeFile
  WaitUntil 18.0; Burst 'shake1' 4 9
  WaitUntil 28.0; Burst 'shake2' 4 9
  WaitUntil 36.2
  HT $burstFile
  WaitUntil 40.0; Burst 'burst1' 4 9
  WaitUntil 46.0; Burst 'burst2' 4 9
  WaitUntil 51.8
  # the explosions' stretch (about 41-60 s after the use in the earlier runs) and the M2 fired, the head moving through the move-out
  HT @('shake both 40 15 0.8', 'noise 0.02 0.2', 'noisefast 0.26 60 180', 'seconds 27', 'log 2')
  WaitUntil 56.0; Burst 'expl1' 4 9
  WaitUntil 60.0
  [void](Front); [MhIn]::Button(0x2); Note 'left button down (the M2 fires)'
  WaitUntil 61.4; Burst 'fire' 4 9
  WaitUntil 63.0; [MhIn]::Button(0x4); Note 'left button up'
  WaitUntil 68.0; Burst 'expl2' 4 9
  GetUp
} finally {
  [MhIn]::Button(0x4); [MhIn]::Scan(0x11, $false); [MhIn]::Scan(0x12, $false)
  try { $sr.Close(); $fs.Close(); $vsr.Close(); $vfs.Close() } catch {}
}
