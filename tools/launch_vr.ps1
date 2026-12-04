# BF3 in VR in one double-click ("Start BF3 VR.bat" in the folder above this one, or a desktop shortcut to this script): starts
# SteamVR, the mod's injector and Battlefield 3 (through Steam, or Battlelog in the browser for the EA app's copy), waits for the
# game and the mod, then clicks RESUME CAMPAIGN once the campaign has been played with the mod on this PC (the first time the
# game's menu is yours: START NEW CAMPAIGN or RESUME CAMPAIGN). The mod switches to the headset's view by itself the moment
# you're in a level. On the first start it also makes the mod's sounds from your own copy of the game (build\gamesounds.exe), and after
# an update of the mod in place the new version's new ones (only those: the ones there are left as they are).
# Works from any folder: everything is found from this script's own place (build\ and tools\ under the same folder).
#   tools\launch_vr.ps1          resume the campaign where it was left (the first time: the game's menu is yours)
#   tools\launch_vr.ps1 -Menu    stop at the campaign menu (to pick a mission: Replay Missions)
#   tools\launch_vr.ps1 -Check   only the checks and the sounds (the first start's, or a new version's missing ones): says what it finds and
#                                what it would do, starts nothing
#                                (no SteamVR, no injector, no game) and changes none of the game's settings
#   tools\launch_vr.ps1 -VDXR    through Virtual Desktop's own OpenXR runtime (VDXR) instead of SteamVR: SteamVR isn't started (one
#                                running is closed); "Start BF3 VR (VDXR).bat" starts it this way (tested on a Quest Pro and a Quest 3)
param([switch]$Menu, [switch]$Check, [switch]$VDXR)

$root = Split-Path $PSScriptRoot
$build = Join-Path $root 'build'
$injector = Join-Path $build 'injector.exe'
$dll = Join-Path $build 'bf3vr.dll'
$log = Join-Path $build 'bf3vr.log'
$injectorLog = Join-Path $build 'injector.log'
$stateFile = Join-Path $build 'launcher_state.txt'
$Host.UI.RawUI.WindowTitle = 'BF3 VR launcher'

# Everything this window says also goes into build\launcher.log (new each start), and each time it stops (and once the mod is in)
# "BF3 VR report.txt" is made in the mod's folder (tools\report.ps1): everything about this PC, the game and this start, private
# details taken out, the one file to send (the user, 2026-11-18: "we got to make a log that pretty much tells us everything").
$launcherLog = Join-Path $build 'launcher.log'
# (The last start's log kept beside it: a second try right after a failed one mustn't wipe what that one said; review.)
try { if (Test-Path -LiteralPath $launcherLog) { Move-Item -LiteralPath $launcherLog (Join-Path $build 'launcher.prev.log') -Force -ErrorAction Stop } } catch {}
try { Set-Content -LiteralPath $launcherLog -Value ("BF3 VR launcher, started {0:yyyy-MM-dd HH:mm:ss} with: {1}" -f (Get-Date), $(if ($MyInvocation.BoundParameters.Count) { ($MyInvocation.BoundParameters.Keys | ForEach-Object { "-$_" }) -join ' ' } else { 'no options' })) -Encoding UTF8 -ErrorAction Stop } catch {}
function Say([string]$text) {
    $line = "[{0:HH:mm:ss}] {1}" -f (Get-Date), $text
    Write-Host $line
    try { Add-Content -LiteralPath $launcherLog -Value $line -Encoding UTF8 -ErrorAction Stop } catch {}
}
function ReportNow([string]$why, [string]$note = '') {
    if (-not (Get-Command MakeReport -ErrorAction SilentlyContinue)) { return }
    $made = $null
    try { $made = MakeReport $why $note | Select-Object -Last 1 } catch {}
    if ($made) { Say 'Everything about this start is in "BF3 VR report.txt" in the mod''s folder: send that file when asking for help.' }
}
function Stop-Here([string]$text) {
    Say $text
    ReportNow ("the launcher, stopped: " + $text)
    Read-Host 'Press Enter to close' | Out-Null
    exit 1
}
# Anything unexpected: said plainly, never a window that closes before it can be read.
trap {
    Say "Something went wrong: $_"
    Say 'Run this again. If it happens again, the line above is the one to report.'
    ReportNow ("the launcher, after: " + $_)
    Read-Host 'Press Enter to close' | Out-Null
    exit 1
}
# The report maker (tools\report.ps1). A start goes on without it if it can't be loaded (an antivirus holding it, a half-unzipped folder).
$reportScript = Join-Path $PSScriptRoot 'report.ps1'
try { if (Test-Path -LiteralPath $reportScript) { . $reportScript } } catch { Say "(The report maker couldn't be loaded: $($_.Exception.Message))" }

# A gameplay line in the mod's log: the game's own view in use, the player's gun found, or the mod's own switch to the headset's
# view as the player's soldier comes in (tools\resume.ps1 waits for the same).
$gameplay = 'FOV: source 55\.0, render view 100|Ammo: the gun in hand|Mode -> stereo \(the player'

if (Get-Process bf3 -ErrorAction SilentlyContinue) {
    Stop-Here 'Battlefield 3 is already running. Close it first, then run this again (the mod loads only as the game starts).'
}
# (Every path of the package's own is taken literally: a folder named with [ ] in it would otherwise be read as a pattern.)
# Files that came in a downloaded zip carry Windows' "from the internet" mark: taken off this package's own programs and scripts so
# Windows doesn't stop them (nothing else is touched).
foreach ($spot in @(@($build, '*.exe'), @($build, '*.dll'), @($PSScriptRoot, '*.ps1'), @($root, '*.bat'))) {
    Get-ChildItem -LiteralPath $spot[0] -Filter $spot[1] -File -ErrorAction SilentlyContinue | Unblock-File -ErrorAction SilentlyContinue
}
# What to do when an antivirus took the mod's programs (Windows Security calls the injector a trojan by a machine-learning guess,
# since November 2026): its settings opened for the player, who lets just this folder be. Nothing of the antivirus is changed here.
function AntivirusHelp {
    try { Start-Process 'windowsdefender://threatsettings' -ErrorAction Stop } catch {}
    "The injector loads the mod into the game, which antivirus programs sometimes mistake for an attack. Let this mod's folder be: " +
    "Windows Security is opened for you at its settings: Exclusions, Add or remove exclusions, Add an exclusion, Folder, and pick " +
    "$root (only this folder; never switch your antivirus off; another antivirus has an exceptions list of its own). Then unzip the " +
    "whole package into this folder again and run this again."
}
foreach ($need in $injector, $dll) {
    if (-not (Test-Path -LiteralPath $need)) {
        Stop-Here ("The mod's file $need is missing. Unzip the whole package again (keep its folders as they are). If it's missing " +
                   "again right after unzipping, your antivirus removed it. " + (AntivirusHelp))
    }
}
# Which build this is: the package's VERSION file, and the DLL's own build, the commit it was built from (its version resource, written at every build
# since 2026-11-25: tools\buildinfo.cmake, src\bf3vr.rc). Never git's latest commit for the DLL's: a source changed after its build (pulled, not built
# again) was named as the build being played.
function DllBuild([string]$path) {
    $text = ''
    try { $text = [string][Diagnostics.FileVersionInfo]::GetVersionInfo($path).ProductVersion } catch {}
    if ($text -match '^commit ([0-9a-f]{7,40})(?: of (\d{4}-\d{2}-\d{2}))?(, with changes not committed)?$') {
        return New-Object PSObject -Property @{ Hash = $Matches[1]; Short = $Matches[1].Substring(0, 7); Date = [string]$Matches[2]; Dirty = [bool]$Matches[3] }
    }
    $null
}
$built = DllBuild $dll
$builtWords = if ($built) { "commit $($built.Short)$(if ($built.Date) { ' of ' + $built.Date })$(if ($built.Dirty) { ', with changes not committed' })" } else { '' }
$versionFile = Join-Path $root 'VERSION'
if (Test-Path -LiteralPath $versionFile) {
    Say ('BF3 VR ' + (Get-Content -LiteralPath $versionFile -TotalCount 1).Trim())
    # (The package's DLL is its commit's: another one put in its place is said.)
    $package = ''
    try { $package = [regex]::Match([IO.File]::ReadAllText($versionFile), 'Built from commit ([0-9a-f]{40})').Groups[1].Value } catch {}
    if ($built -and $package -and -not $package.StartsWith($built.Hash)) {
        Say ("(build\bf3vr.dll isn't this package's own build: it's {0}; the package's is commit {1})" -f $builtWords, $package.Substring(0, 7))
    }
} else {
    $when = (Get-Item -LiteralPath $dll).LastWriteTime
    $git = [bool](Get-Command git -ErrorAction SilentlyContinue)
    if ($built) {
        $subject = if ($git) { git -C $root log -1 --format=%s $built.Hash 2>$null } else { $null }
        Say ("The mod's build from {0:ddd d MMM, HH:mm}: {1}{2}" -f $when, $builtWords, $(if ($subject) { ": $subject" } else { '' }))
        $head = if ($git) { [string](git -C $root rev-parse HEAD 2>$null) } else { '' }
        if ($head -match '^[0-9a-f]{40}$' -and -not $head.StartsWith($built.Hash)) {
            $ahead = [string](git -C $root rev-list --count "$($built.Hash)..HEAD" 2>$null)
            Say ("(The source is at commit {0} now{1}, not built: this start plays the build above. build.bat builds the source into the mod.)" -f
                 $head.Substring(0, 7), $(if ($ahead -match '^\d+$') { ", $ahead commit$(if ($ahead -ne '1') { 's' }) on" } else { '' }))
        }
    } else {
        Say ("The mod's build from {0:ddd d MMM, HH:mm} (built before the mod's builds named their commit, so which one isn't known; build.bat builds it again)" -f $when)
    }
}

# A place under a folder, and whether a file is there: never an error, whatever the folder (a Steam library on a drive that's gone, a
# folder named with [ ] in it, a typing slip): Join-Path and Test-Path stop this window on those.
function Under([string]$dir, [string]$rest) { if (-not $dir) { return '' }; try { [IO.Path]::Combine($dir, $rest) } catch { '' } }
function FileThere([string]$path) { if (-not $path) { return $false }; try { [IO.File]::Exists($path) } catch { $false } }

# Every injector.exe running on this PC, whatever folder it runs from (a player's report, 2026-11-18: one from a try hours before
# still waiting, hidden, beside a newer copy of the mod unzipped into another folder: it would have put the OLD mod into the next
# game, or two would have put in two). One is the mod's when bf3vr.dll lies beside it, or when its file says so (its description,
# "BF3 VR injector"); any other program that happens to be named injector.exe is not, and is never touched.
function ShortPath([string]$path) {
    $home1 = [string]$env:USERPROFILE
    if ($path -and $home1.Length -ge 4 -and $path.StartsWith($home1, [StringComparison]::OrdinalIgnoreCase)) { return '%USERPROFILE%' + $path.Substring($home1.Length) }
    $path
}
function RunningInjectors {
    foreach ($p in @(Get-Process -Name injector -ErrorAction SilentlyContinue)) {
        $file = ''
        try { $file = [string]$p.Path } catch {}
        if (-not $file) {  # (one run as administrator: Windows still tells where it runs from, asked this way)
            try { $file = [string](Get-CimInstance Win32_Process -Filter ("ProcessId={0}" -f $p.Id) -ErrorAction Stop).ExecutablePath } catch {}
        }
        $folder = ''
        if ($file) { try { $folder = [IO.Path]::GetDirectoryName($file) } catch {} }
        $says = ''
        if (FileThere $file) { try { $says = [string][Diagnostics.FileVersionInfo]::GetVersionInfo($file).FileDescription } catch {} }
        $mods = [bool]($folder -and ((FileThere (Under $folder 'bf3vr.dll')) -or ($says -match '^BF3 VR injector')))
        New-Object PSObject -Property @{ Id = $p.Id; File = $file; Folder = $folder; Mods = $mods; Process = $p }
    }
}
# What's said of them: the mod's by folder, the others left alone, the ones Windows tells nothing of.
function InjectorsFound($all, [string]$verb) {
    $mods = @($all | Where-Object { $_.Mods })
    if ($mods.Count) {
        $folders = @($mods | Group-Object Folder | ForEach-Object { $(if ($_.Count -gt 1) { '{0} in ' -f $_.Count } else { '' }) + (ShortPath $_.Name) })
        Say ("{0} {1} of the mod's injectors left running from an earlier start, from: {2}." -f $verb, $mods.Count, ($folders -join '; '))
    }
    foreach ($o in @($all | Where-Object { -not $_.Mods -and $_.File })) {
        Say ("Another program named injector.exe is running from {0} (process {1}): not this mod's (no bf3vr.dll beside it), so it's left alone." -f (ShortPath $o.Folder), $o.Id)
    }
    foreach ($o in @($all | Where-Object { -not $_.File })) {
        Say ("A program named injector.exe is running (process {0}) and Windows doesn't say from where: left alone. If it's an old copy of this mod's, end it in Task Manager (Details, injector.exe, End task)." -f $o.Id)
    }
}
# The mod's ones stopped, every folder's; $true when none of them is left.
function StopModInjectors {
    $all = @(RunningInjectors)
    if (-not $all.Count) { return $true }
    $mods = @($all | Where-Object { $_.Mods })
    foreach ($m in $mods) { try { Stop-Process -Id $m.Id -Force -ErrorAction Stop } catch {} }
    $left = $mods
    for ($t = 0; $t -lt 20 -and $left.Count; $t++) {
        Start-Sleep -Milliseconds 250
        $left = @($mods | Where-Object { $gone = $true; try { $gone = $_.Process.HasExited } catch { $gone = -not (Get-Process -Id $_.Id -ErrorAction SilentlyContinue) }; -not $gone })
    }
    $leftIds = @($left | ForEach-Object { $_.Id })
    $stopped = @($mods | Where-Object { $leftIds -notcontains $_.Id })
    InjectorsFound (@($stopped) + @($all | Where-Object { -not $_.Mods })) 'Stopped'
    foreach ($l in $left) {
        Say ("One of the mod's injectors from an earlier start couldn't be stopped: process {0}, from {1}." -f $l.Id, (ShortPath $l.Folder))
    }
    -not $left.Count
}

# The EA app's own log, watched while this window waits for the game (a player's report, 2026-11-18: the EA app itself failed to
# start the game, "Proxied launch timed out" then "Game launch error: [9] (LaunchFailed)", and nothing told the player). Only what's
# written after `from` (a place in the file, moved on to the end of the last whole line read) and, by each line's own time (UTC),
# not before `sinceUtc`. The EA app keeps the file open: read shared. What failed, in a few words, or ''.
$eaLog = Under ([Environment]::GetFolderPath('LocalApplicationData')) 'Electronic Arts\EA Desktop\Logs\EADesktop.log'
function EaLogEnd([string]$path) { try { if (FileThere $path) { return [long](New-Object IO.FileInfo $path).Length } } catch {}; [long]0 }
function EaLaunchFailure([string]$path, [ref]$from, [datetime]$sinceUtc) {
    if (-not (FileThere $path)) { return '' }
    $text = ''
    try {
        $stream = New-Object IO.FileStream($path, [IO.FileMode]::Open, [IO.FileAccess]::Read, ([IO.FileShare]'ReadWrite, Delete'))
        try {
            if ($stream.Length -lt $from.Value) { $from.Value = [long]0 }  # (a new file since)
            $count = [int][Math]::Min($stream.Length - $from.Value, 4MB)
            if ($count -le 0) { return '' }
            $null = $stream.Seek($from.Value, [IO.SeekOrigin]::Begin)
            $bytes = New-Object byte[] $count
            $got = 0
            while ($got -lt $count) { $n = $stream.Read($bytes, $got, $count - $got); if ($n -le 0) { break }; $got += $n }
        } finally { $stream.Dispose() }
        $end = if ($got -gt 0) { [Array]::LastIndexOf($bytes, [byte]10, $got - 1) } else { -1 }
        if ($end -lt 0) { return '' }
        $from.Value = [long]$from.Value + $end + 1
        $text = [Text.Encoding]::UTF8.GetString($bytes, 0, $end + 1)
    } catch { return '' }
    $failure = ''
    foreach ($line in ($text -split "`r?`n")) {
        if ($line -notmatch 'Game launch error|LaunchFailed|Proxied launch timed out') { continue }
        if ($line -match '\[(\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d)(?:\.\d+)?Z\]') {
            $when = $null
            try { $when = [datetime]::ParseExact($Matches[1], 'yyyy-MM-ddTHH:mm:ss', [Globalization.CultureInfo]::InvariantCulture, [Globalization.DateTimeStyles]'AssumeUniversal, AdjustToUniversal') } catch {}
            if ($when -and $when -lt $sinceUtc) { continue }
        }
        if ($line -match 'Game launch error: \[(\d+)\]\s*\((\w+)\)') { $failure = 'its error {0}, {1}' -f $Matches[1], $Matches[2] }
        elseif (-not $failure) { $failure = if ($line -match 'Proxied launch timed out') { 'its launch of the game timed out' } else { 'LaunchFailed' } }
    }
    $failure
}

# Steam and its libraries (SteamVR comes with Steam; the game may be Steam's copy).
$steamDir = [string](Get-ItemProperty 'HKCU:\Software\Valve\Steam' -ErrorAction SilentlyContinue).SteamPath -replace '/', '\'
function SteamLibraries {
    if (-not $steamDir) { return @() }
    $libraries = @($steamDir)
    $vdf = Under $steamDir 'steamapps\libraryfolders.vdf'
    if (FileThere $vdf) {
        try { foreach ($m in [regex]::Matches([IO.File]::ReadAllText($vdf), '"path"\s+"([^"]+)"')) { $libraries += ($m.Groups[1].Value -replace '\\\\', '\') } } catch {}
    }
    $libraries | Select-Object -Unique
}
# Battlefield 3's folder: as the EA app installed it (Steam's copy is installed through it too), else in Steam's libraries, else where
# Windows lists it among the installed programs, else in the EA app's and Origin's usual folders, else the folder the player gave here
# before (build\gamefolder.txt). Without a trailing \ (a quoted "...\" would swallow its closing quote on a program's command line).
$gameFolderFile = Join-Path $build 'gamefolder.txt'
function IsGameFolder([string]$dir) { FileThere (Under $dir 'bf3.exe') }
function GameFolder {
    $dir = [string](Get-ItemProperty 'HKLM:\SOFTWARE\WOW6432Node\EA Games\Battlefield 3' -ErrorAction SilentlyContinue).'Install Dir'
    if (IsGameFolder $dir) { return $dir.TrimEnd('\') }
    foreach ($lib in SteamLibraries) {
        $manifest = Under $lib 'steamapps\appmanifest_1238820.acf'
        $name = 'Battlefield 3'
        try { if ((FileThere $manifest) -and ([IO.File]::ReadAllText($manifest) -match '"installdir"\s+"([^"]+)"')) { $name = $Matches[1] } } catch {}
        $candidate = Under $lib "steamapps\common\$name"
        if (IsGameFolder $candidate) { return $candidate.TrimEnd('\') }
    }
    foreach ($programs in 'HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\*', 'HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*') {
        foreach ($p in @(Get-ItemProperty $programs -ErrorAction SilentlyContinue)) {
            if ([string]$p.DisplayName -match '^Battlefield 3(\W|$)' -and (IsGameFolder $p.InstallLocation)) { return ([string]$p.InstallLocation).TrimEnd('\') }
        }
    }
    foreach ($usual in @((Under $env:ProgramFiles 'EA Games\Battlefield 3'), (Under ${env:ProgramFiles(x86)} 'Origin Games\Battlefield 3'),
                         (Under ${env:ProgramFiles(x86)} 'EA Games\Battlefield 3'))) {
        if (IsGameFolder $usual) { return $usual }
    }
    if (FileThere $gameFolderFile) {
        $given = ([string](Get-Content -LiteralPath $gameFolderFile -TotalCount 1 -ErrorAction SilentlyContinue)).Trim().Trim('"').TrimEnd('\')
        if (IsGameFolder $given) { return $given }
    }
    $null
}
# Whether Steam owns the copy (its manifest in one of Steam's libraries): then Steam starts it; else it's the EA app's.
function SteamCopy { foreach ($lib in SteamLibraries) { if (FileThere (Under $lib 'steamapps\appmanifest_1238820.acf')) { return $true } }; $false }
function SteamVrInstalled {
    foreach ($lib in SteamLibraries) { if (FileThere (Under $lib 'steamapps\common\SteamVR\bin\win64\vrserver.exe')) { return $true } }
    $paths = Under $env:LOCALAPPDATA 'openvr\openvrpaths.vrpath'
    if (FileThere $paths) {
        try { foreach ($r in ([IO.File]::ReadAllText($paths) | ConvertFrom-Json).runtime) { if (FileThere (Under $r 'bin\win64\vrserver.exe')) { return $true } } } catch {}
    }
    $false
}

# Virtual Desktop's own 32-bit OpenXR runtime (VDXR, part of the Virtual Desktop Streamer): its manifest, or '' (the same search as
# the mod's): among the runtimes registered as available (the one beside a 64-bit one too), else the 32-bit active one, else in the
# Streamer's usual folder.
function Vdxr32Manifest {
    foreach ($key in 'HKLM:\SOFTWARE\WOW6432Node\Khronos\OpenXR\1\AvailableRuntimes', 'HKLM:\SOFTWARE\Khronos\OpenXR\1\AvailableRuntimes') {
        $item = Get-Item -LiteralPath $key -ErrorAction SilentlyContinue
        if (-not $item) { continue }
        foreach ($name in $item.GetValueNames()) {
            $path = $name
            try { if ([IO.Path]::GetFileName($name) -ieq 'virtualdesktop-openxr.json') { $path = Under ([IO.Path]::GetDirectoryName($name)) 'virtualdesktop-openxr-32.json' } } catch { continue }
            if (([IO.Path]::GetFileName($path) -ieq 'virtualdesktop-openxr-32.json') -and (FileThere $path)) { return $path }
        }
    }
    $active = [string](Get-ItemProperty 'HKLM:\SOFTWARE\WOW6432Node\Khronos\OpenXR\1' -ErrorAction SilentlyContinue).ActiveRuntime
    try { if ($active -and ([IO.Path]::GetFileName($active) -ieq 'virtualdesktop-openxr-32.json') -and (FileThere $active)) { return $active } } catch {}
    $usual = Under $env:ProgramW6432 'Virtual Desktop Streamer\OpenXR\virtualdesktop-openxr-32.json'
    if (FileThere $usual) { return $usual }
    ''
}

$gameDir = GameFolder
if (-not $gameDir) {
    # Not found by itself (an install the EA app keeps somewhere unusual, a copy moved by hand): the player says where, kept for next time.
    Say 'Battlefield 3 wasn''t found by itself (not in the EA app''s or Steam''s records, nor in the usual folders).'
    Say 'If it''s installed, paste its folder here: the one with bf3.exe in it, for example C:\Program Files\EA Games\Battlefield 3.'
    Say 'If it isn''t installed: install it from Steam or the EA app and start it once the normal way (Battlelog''s PLAY CAMPAIGN) first.'
    while (-not $gameDir) {
        $answer = ([string](Read-Host 'Battlefield 3''s folder (just Enter to stop)')).Trim().Trim('"').TrimEnd('\')
        if (-not $answer) { Say 'Stopped: nothing started.'; Start-Sleep 3; exit 1 }
        if (IsGameFolder $answer) {
            $gameDir = $answer
            try { Set-Content -LiteralPath $gameFolderFile -Value $gameDir -Encoding UTF8 -ErrorAction Stop } catch {}
        } else {
            Say "There's no bf3.exe in $answer. Paste the folder that has bf3.exe in it."
        }
    }
}
Say "Battlefield 3: $gameDir"
if ($VDXR) {
    # VDXR (Start BF3 VR (VDXR).bat; abdelboss on a Quest 3, 2026-11-17: "can you include VDXR?"): Virtual Desktop's own OpenXR
    # runtime runs the game in the headset, no SteamVR. Its 32-bit half comes with the Virtual Desktop Streamer; the mod points the
    # game at it (build\runtime.txt "vdxr").
    $vdManifest = Vdxr32Manifest
    if (-not $vdManifest) {
        Stop-Here ('Virtual Desktop''s own OpenXR runtime (VDXR) isn''t on this PC: it comes with the Virtual Desktop Streamer. Install or ' +
                   'update the Streamer, or play through SteamVR: double-click "Start BF3 VR.bat" instead.')
    }
    Say "VDXR: the game will run on Virtual Desktop's own OpenXR runtime ($vdManifest), not SteamVR (tested on a Quest Pro and a Quest 3)."
} else {
if (-not $steamDir -or -not (FileThere (Under $steamDir 'steam.exe'))) {
    Stop-Here 'Steam isn''t installed. The mod needs SteamVR for the headset, and SteamVR comes with Steam: install Steam, then SteamVR from its Store (free), then run this again.'
}
if (-not (SteamVrInstalled)) {
    Stop-Here ('SteamVR isn''t installed. Install it from Steam''s Store (it''s free), connect your headset to it once (a Quest: Steam Link, ' +
               'Virtual Desktop in SteamVR mode, or Quest Link / Air Link), then run this again.')
}
}

# Other graphics hooks in the game folder (ReShade and the like) break the headset's view: say so first.
$hooks = foreach ($name in 'dxgi.dll', 'd3d11.dll', 'd3d9.dll', 'dinput8.dll') { if (FileThere (Under $gameDir $name)) { $name } }
if ($hooks) { Say ("Heads up: {0} in the game folder may fight the mod's view (ReShade or similar). Move it out if the headset shows nothing." -f ($hooks -join ', ')) }

# The game's own graphics settings: the ones the mod was tuned with (build\gamesettings.txt, read by tools\gamesettings.ps1), set in its
# settings file at every start, the old file kept beside it once. Always in a window: the mod sizes the game's picture for the headset (in
# the game's own full screen the picture stays the monitor's). Never the monitor's resolution or refresh rate. No gamesettings.txt (a build
# from source): the window alone, as before. A file it can't change (read-only, or kept from changes by Windows Security's Controlled folder
# access) only says so: the start goes on. No settings file at all: the game has never been started on this PC, and would open in full
# screen: said, and waited for.
. (Join-Path $PSScriptRoot 'gamesettings.ps1')
$profileFile = Under ([Environment]::GetFolderPath('MyDocuments')) 'Battlefield 3\settings\PROF_SAVE_profile'
$bytes = $null
if (FileThere $profileFile) {
    try { $bytes = [IO.File]::ReadAllBytes($profileFile) } catch { Say "Battlefield 3's settings file couldn't be read ($($_.Exception.Message)): if the game opens in full screen, set it to windowed in its OPTIONS, VIDEO." }
}
if ($bytes) {
    $latin = [Text.Encoding]::GetEncoding(28591)  # one letter a byte: the file comes back byte for byte but the values set
    $refused = $null
    $wanted = GsRead (Join-Path $build 'gamesettings.txt') ([ref]$refused)
    foreach ($r in $refused) { Say "build\gamesettings.txt: $r" }
    $result = GsApply ($latin.GetString($bytes)) $wanted
    $changes = $result[1]
    if ($result[2].Count) { Say ("Battlefield 3's settings file has no line for {0}: left to the game." -f (($result[2] | ForEach-Object { $_ -replace '^GstRender\.', '' }) -join ', ')) }
    if ($changes.Count -and $Check) { Say ("A real start sets {0} of Battlefield 3's graphics settings to the mod's: {1}." -f $changes.Count, ($changes -join '; ')) }
    elseif ($changes.Count) {
        $backup = "$profileFile.before-bf3vr"
        try {
            if (-not (FileThere $backup)) { Copy-Item -LiteralPath $profileFile -Destination $backup -ErrorAction Stop }
            [IO.File]::WriteAllBytes($profileFile, $latin.GetBytes($result[0]))
            Say (("Battlefield 3's graphics set to the ones the mod was tuned with ({0} changed: {1}). Your old settings file is kept as {2}. " +
                  "To keep a setting of your own, change it in build\gamesettings.txt.") -f $changes.Count, ($changes -join '; '), $backup)
        } catch {
            $full = @($changes | Where-Object { $_ -like 'FullscreenEnabled *' }).Count
            Say (("Battlefield 3's settings file couldn't be changed ({0}): its graphics stay as they are." -f $_.Exception.Message) +
                 $(if ($full) { ' It''s set to full screen: in the game''s OPTIONS, VIDEO, set FULLSCREEN to OFF (the mod needs a window for the headset''s picture; if the headset still shows nothing, close the game and run this again).' } else { '' }))
        }
    }
} elseif (-not (FileThere $profileFile)) {
    Say "Battlefield 3 has no settings on this PC yet ($profileFile isn't there): it seems it has never been started here, and it would open in full screen."
    Say 'Start it once the normal way first (Battlelog''s PLAY CAMPAIGN), set OPTIONS, VIDEO, FULLSCREEN to OFF and close it: the mod needs the game in a window.'
    if (-not $Check) { Read-Host 'Press Enter to start anyway, or close this window' | Out-Null }
}

# The first start: the mod's sounds (reloads, magazines, holsters, things landing) made from your own copy of the game. None ship with the
# mod: build\gamesounds.exe cuts them out of the game's own sound files into build\sounds, once. After an update of the mod in place the
# older version's clips are there and a new gun's aren't: gamesounds.exe names every clip the mod plays (--list, at once, the game not
# read) and makes only the ones not there (--missing: a few seconds to half a minute; no clip that's there is made again or touched).
$sounds = Join-Path $build 'sounds'
# The Windows user's own folder of the mod's clips (src\soundsdir.h, the rules the sound maker writes and the mod plays by): used when build\sounds
# can't be written (the mod under Program Files, a read-only folder, a full disk) or OneDrive syncs it. A clip plays from whichever holds it.
$userRoot = if ($env:LOCALAPPDATA) { Join-Path $env:LOCALAPPDATA 'BF3 VR' } elseif ($env:USERPROFILE) { Join-Path $env:USERPROFILE 'AppData\Local\BF3 VR' } else { '' }
$userSounds = if ($userRoot) { Join-Path $userRoot 'sounds' } else { '' }
$cutter = Join-Path $build 'gamesounds.exe'
# (Start-Process reads its working folder as a pattern: given escaped. The sound cutter's output goes to its log through .NET's own start,
# as Start-Process can't write to a file in a folder named with [ ] at all.)
function Literal([string]$path) { [Management.Automation.WildcardPattern]::Escape($path) }
# A clip there whole (soundsdir.h's Whole): a wave file whose header's size the file holds, more than a header. One cut short (the game closed, or
# a disk full, as it was written) isn't, and is made again.
function WholeWav([string]$file) {
    try {
        $stream = [IO.File]::Open($file, 'Open', 'Read', 'ReadWrite, Delete')
        try {
            if ($stream.Length -le 44) { return $false }
            $head = New-Object byte[] 12
            if ($stream.Read($head, 0, 12) -ne 12) { return $false }
            return ([Text.Encoding]::ASCII.GetString($head, 0, 4) -eq 'RIFF') -and ([Text.Encoding]::ASCII.GetString($head, 8, 4) -eq 'WAVE') -and
                   ([long][BitConverter]::ToUInt32($head, 4) + 8 -le $stream.Length)
        } finally { $stream.Dispose() }
    } catch { return $false }
}
function SoundsIn([string]$dir) {
    if (-not $dir) { return @() }
    @(Get-ChildItem -LiteralPath $dir -Filter '*.wav' -File -ErrorAction SilentlyContinue | Where-Object { WholeWav $_.FullName } | ForEach-Object { $_.BaseName.ToLowerInvariant() })
}
function SoundsThere { @(@(SoundsIn $sounds) + @(SoundsIn $userSounds) | Select-Object -Unique) }
# Where they are: build\sounds, the user's own folder, or both with their counts.
function SoundsWhere {
    $inMod = @(SoundsIn $sounds).Count; $inUser = @(SoundsIn $userSounds).Count
    if (-not $inUser) { $sounds } elseif (-not $inMod) { "$userSounds (the Windows user's own folder)" } else { "$inMod in $sounds, $inUser in $userSounds" }
}
function ShortList([string[]]$names) { if ($names.Count -gt 8) { (($names | Select-Object -First 8) -join ', ') + " and $($names.Count - 8) more" } else { $names -join ', ' } }
$soundsThere = @(SoundsThere)
# Every clip this version plays, as gamesounds.exe itself lists them (nothing when it isn't there, was blocked, or is an older one).
$soundsAll = @()
if (FileThere $cutter) {
    try {
        $start = New-Object Diagnostics.ProcessStartInfo
        $start.FileName = $cutter
        $start.Arguments = '--list'
        $start.WorkingDirectory = $build
        $start.UseShellExecute = $false
        $start.CreateNoWindow = $true
        $start.RedirectStandardOutput = $true
        $start.RedirectStandardError = $true
        $lister = [Diagnostics.Process]::Start($start)
        $listed = $lister.StandardOutput.ReadToEndAsync(); $null = $lister.StandardError.ReadToEndAsync()
        if (-not $lister.WaitForExit(20000)) { try { $lister.Kill() } catch {} }
        elseif ($lister.ExitCode -eq 0) {
            $names = @($listed.Result -split "`r?`n" | ForEach-Object { $_.Trim() } | Where-Object { $_ })
            if ($names.Count -and -not @($names | Where-Object { $_ -notmatch '^[a-z0-9_-]{1,63}$' }).Count) { $soundsAll = $names }
        }
    } catch {}
}
$soundsMissing = @($soundsAll | Where-Object { $soundsThere -notcontains $_ })
# All of them (none there yet: the first start), or only the missing ones (an update in place); nothing when all are there.
$soundsWhole = if ($soundsAll.Count) { $soundsMissing.Count -eq $soundsAll.Count } else { $soundsThere.Count -eq 0 }
if (-not $soundsWhole -and -not $soundsMissing.Count) {
    if ($soundsAll.Count) { Say "The mod's sounds: all $($soundsAll.Count) there ($(SoundsWhere))." }
    elseif ($Check) { Say "The mod's sounds: $($soundsThere.Count) there ($(SoundsWhere)); build\gamesounds.exe $(if (FileThere $cutter) { "didn't list this version's" } else { "isn't there" }), so not checked for new ones." }
} else {
    if (FileThere $cutter) {
        if ($soundsWhole) { Say 'First start: making the mod''s sounds from your own copy of the game (once; about a minute)...' }
        else {
            Say (("{0} of this version's {1} sounds aren't there yet ({2}): making only those from your own copy of the game " +
                  "(a few seconds to half a minute; the {3} there are left as they are)...") -f $soundsMissing.Count, $soundsAll.Count, (ShortList $soundsMissing), ($soundsAll.Count - $soundsMissing.Count))
        }
        $cut = $null
        try {
            $start = New-Object Diagnostics.ProcessStartInfo
            $start.FileName = $cutter
            $start.Arguments = ('{0} --game "{1}"' -f $(if ($soundsAll.Count) { '--missing' } else { '--mod' }), $gameDir)
            $start.WorkingDirectory = $build
            $start.UseShellExecute = $false
            $start.CreateNoWindow = $true
            $start.RedirectStandardOutput = $true
            $start.RedirectStandardError = $true
            $cut = [Diagnostics.Process]::Start($start)
        } catch {
            Say ("build\gamesounds.exe, which makes the sounds, couldn't be started ($($_.Exception.Message)): your antivirus may have blocked it. " +
                 'The mod works without them (the reloads by hand are then silent); to have them, allow build\gamesounds.exe in your antivirus ' +
                 '(Windows Security: Protection history, Allow) or add this folder to its exclusions. This is tried again next time, and as the game starts.')
        }
        if ($cut) {
            $watch = [Diagnostics.Stopwatch]::StartNew()
            $said = $cut.StandardOutput.ReadToEndAsync(); $errors = $cut.StandardError.ReadToEndAsync()
            $timedOut = $false
            if (-not $cut.WaitForExit(600000)) { try { $cut.Kill() } catch {}; $timedOut = $true; Say 'Making the sounds took more than 10 minutes: stopped.' }
            $cut.WaitForExit()
            # Its words into build\gamesounds.log, or the Windows user's own folder's (build\ not writable).
            $words = $said.Result + $(if ($errors.Result) { "`r`n" + $errors.Result } else { '' })
            try { [IO.File]::WriteAllText((Join-Path $build 'gamesounds.log'), $words) }
            catch { try { if ($userRoot) { $null = New-Item -ItemType Directory -Force -Path $userRoot -ErrorAction Stop; [IO.File]::WriteAllText((Join-Path $userRoot 'gamesounds.log'), $words) } } catch {} }
            # Where it wrote them ("sounds folder: ...", said when that's the Windows user's own folder), and what its ending means.
            $folderLine = [string]([regex]::Matches($words, '(?m)^sounds folder: .*$') | Select-Object -Last 1 | ForEach-Object { $_.Value.TrimEnd() })
            if ($folderLine -match 'LOCALAPPDATA') { Say ("The sound maker says: " + $folderLine) }
            $code = if ($timedOut) { $null } else { [int]$cut.ExitCode }
            $why = ''
            if ($null -eq $code) { $why = 'it took more than 10 minutes' }
            elseif ($code -eq 2) { $why = 'build\gamesounds.log says which and why' }
            elseif ($code -eq 3) { $why = "Battlefield 3's own sound files weren't found in $gameDir (no Data\cas.cat): the mod makes the sounds itself as the game starts, from the game's own folder; if they stay silent, have the game's files checked (Steam: Verify integrity of game files; the EA app: Manage, Repair)" }
            elseif ($code -eq 4) { $why = "there's nowhere to write them ($folderLine): free some disk space, or move the mod's folder to one you can write to (not under Program Files)" }
            elseif ($code -ne 0) { $why = ("build\gamesounds.exe stopped before it finished (exit code 0x{0:X8}): an antivirus most likely stopped it; allow build\gamesounds.exe in it (Windows Security: Protection history, Allow) or add this folder to its exclusions" -f $code) }
            $took = [int]$watch.Elapsed.TotalSeconds
            $now = @(SoundsThere)
            if ($soundsWhole) {
                $made = $now.Count
                if ($code -eq 0) { Say "Made $made sounds in $(SoundsWhere) ($took s)." }
                else {
                    Say (("The mod's sounds couldn't all be made ({0} made): {1}. The mod works without them: the reloads by hand are then silent. " +
                          "This is tried again next time.") -f $made, $why)
                }
            } else {
                $newlyMade = @($soundsMissing | Where-Object { $now -contains $_ })
                $still = @($soundsMissing | Where-Object { $now -notcontains $_ })
                if ($newlyMade.Count) { Say ("New sounds made in {1} ({2} s): {0}, {3}. {4} of {5} there now." -f $newlyMade.Count, (SoundsWhere), $took, (ShortList $newlyMade), ($soundsAll.Count - $still.Count), $soundsAll.Count) }
                if ($still.Count) {
                    Say (("{0} of the mod's sounds couldn't be made ({1}): {2}. The mod works without them: only those are silent. This is tried " +
                          "again next time.") -f $still.Count, (ShortList $still), $(if ($why) { $why } else { 'build\gamesounds.log says why' }))
                }
            }
        }
    } elseif ($soundsWhole) {
        Say ('No sounds yet and build\gamesounds.exe isn''t there to make them (an antivirus may have removed it): the reloads by hand will be silent. ' +
             'Unzip the release again into this folder; if it goes missing again, allow it in your antivirus.')
    }
}

# Whether the campaign has been played with the mod on this PC before: then the game's menu is clicked for you (RESUME CAMPAIGN).
# A new player has no RESUME CAMPAIGN in the menu; the first time it's yours to click. Read now, before this start's log replaces the last.
$playedBefore = (FileThere $stateFile) -or ((FileThere $log) -and (Select-String -LiteralPath $log -Pattern $gameplay -Quiet))
if ($Check) {
    $running = @(RunningInjectors)
    if ($running.Count) { InjectorsFound $running 'A real start stops' } else { Say 'No injector left running from an earlier start.' }
    ReportNow 'the launcher''s check (-Check)'
    Say ('Check done. A real start would now: {2}, start the injector, start the game {0}, and {1}.' -f
         $(if (SteamCopy) { 'through Steam (its copy)' } else { 'through Battlelog in the browser (the EA app''s copy)' }),
         $(if ($Menu) { 'stop at the campaign menu' } elseif ($playedBefore) { 'click RESUME CAMPAIGN for you' } else { 'leave the campaign menu to you (the first time)' }),
         $(if ($VDXR) { 'close SteamVR if it runs (VDXR: Virtual Desktop runs the headset)' } else { 'start SteamVR (or use the one running)' }))
    exit 0
}

# Which OpenXR runtime the mod points the game at: build\runtime.txt, read by the mod as the game first asks for the headset.
$runtimeFile = Join-Path $build 'runtime.txt'
try {
    [IO.File]::WriteAllText($runtimeFile, ("# Written by the launcher at each start: vdxr (Start BF3 VR (VDXR).bat) or steamvr (Start BF3 VR.bat).`r`n{0}`r`n" -f
                                           $(if ($VDXR) { 'vdxr' } else { 'steamvr' })))
} catch {
    if ($VDXR) { Stop-Here "build\runtime.txt couldn't be written ($($_.Exception.Message)), so the mod wouldn't know to use VDXR. Check the folder isn't read-only, then run this again." }
    # (One left from a VDXR start is gone or, older than this start, not used by the mod anyway.)
    try { Remove-Item -LiteralPath $runtimeFile -Force -ErrorAction Stop } catch {}
    Say "build\runtime.txt couldn't be written ($($_.Exception.Message)): the mod uses SteamVR, as it would anyway."
}

# SteamVR first, always (the user, 2026-11-01): without it the mod's tries to reach the headset stalled the game
# every few seconds ("the game is running really slow").
# And streaming over the Steam Frame's dongle (Valve's USB Wi-Fi adapter), not the home Wi-Fi: SteamVR takes the
# dongle only if the dongle's link to the headset is up when SteamVR starts; started before that, it streams over
# the home network and stays on it. The user's fix by hand: close SteamVR, wait for the headset to show the dongle
# active, start SteamVR again. This does the same. Any other headset: SteamVR's own link, nothing waited for.
function SteamVrUp { (Get-Process vrserver -ErrorAction SilentlyContinue) -and (Get-Process vrcompositor -ErrorAction SilentlyContinue) }
function DongleNic { Get-NetAdapter -ErrorAction SilentlyContinue | Where-Object { $_.InterfaceDescription -match 'for Valve' } | Select-Object -First 1 }
# The PC's address on the dongle's link to the headset, while it's up.
function DongleIp {
    $nic = DongleNic
    if (-not $nic -or $nic.Status -ne 'Up') { return $null }
    Get-NetIPAddress -InterfaceIndex $nic.ifIndex -AddressFamily IPv4 -ErrorAction SilentlyContinue |
        Where-Object { $_.IPAddress -notlike '169.254.*' } | Select-Object -First 1 -ExpandProperty IPAddress
}
# The PC's address SteamVR streams to the headset from, the newest since $since in its link driver's log
# ("Found primary link 10.35.78.25"); none before the headset connects.
function SteamVrLink([datetime]$since) {
    $file = if ($steamDir) { Join-Path $steamDir 'logs\driver_vrlink.txt' }
    if (-not $file -or -not (Test-Path $file)) { return $null }
    $link = $null
    foreach ($line in (Get-Content $file -Tail 4000 -ErrorAction SilentlyContinue)) {
        if ($line -match '^\w{3} (\w{3} \d{2} \d{4} \d{2}:\d{2}:\d{2}\.\d{3}) .*Found primary link (\S+)') {
            $when = [datetime]::ParseExact($Matches[1], 'MMM dd yyyy HH:mm:ss.fff', [Globalization.CultureInfo]::InvariantCulture)
            if ($when -ge $since) { $link = $Matches[2] }
        }
    }
    $link
}
function StopSteamVr {
    Get-Process vrmonitor, vrdashboard, vrcompositor, vrserver, vrwebhelper, vrstartup -ErrorAction SilentlyContinue |
        Stop-Process -Force -ErrorAction SilentlyContinue
    $t = 0
    while ((Get-Process vrserver, vrcompositor, vrmonitor -ErrorAction SilentlyContinue) -and $t -lt 20) { Start-Sleep 1; $t++ }
    Start-Sleep 3
}
function WaitForDongle {
    if (DongleIp) { return $true }
    Say 'Waiting for the Steam Frame''s dongle (up to 5 minutes): turn the headset on and wait until it shows the adapter active...'
    $t = 0
    while (-not (DongleIp) -and $t -lt 300) { Start-Sleep 1; $t++ }
    [bool](DongleIp)
}

if ($VDXR) {
    # No SteamVR with VDXR (Virtual Desktop's developer: exit SteamVR when using VDXR): one left running is closed.
    if (Get-Process vrmonitor, vrdashboard, vrcompositor, vrserver, vrstartup -ErrorAction SilentlyContinue) {
        Say 'Closing SteamVR: with VDXR, Virtual Desktop runs the game in the headset by itself.'
        StopSteamVr
    }
    Say 'VDXR: no SteamVR. On the headset, connect Virtual Desktop to this PC (its Streamer''s OpenXR runtime: VDXR or Automatic).'
} else {
# None plugged in (a cable, another headset): SteamVR's own choice. A Valve Index on its cable (USB VID_28DE PID_2300)
# with the Frame's dongle still plugged in has no link to wait for either: five minutes, then giving up (2026-11-02).
$cabled = Get-PnpDevice -PresentOnly -ErrorAction SilentlyContinue | Where-Object { $_.InstanceId -match '^USB\\VID_28DE&PID_2300\\' } | Select-Object -First 1
$dongle = if ($cabled) { $null } else { DongleNic }
if ($cabled) { Say 'A Valve Index is plugged in: no dongle to wait for.' }
if ($dongle -and (SteamVrUp)) {
    $link = SteamVrLink (Get-Process vrserver | Select-Object -First 1).StartTime
    if ($link -and $link -ne (DongleIp)) {
        Say "SteamVR is streaming over the home network ($link), not the dongle: restarting it."
        StopSteamVr
    }
}
for ($try = 1; -not (SteamVrUp) -and $try -le 2; $try++) {
    if ($dongle -and -not (WaitForDongle)) {
        Stop-Here 'The dongle''s link to the headset didn''t come up in 5 minutes. Check the headset is on and the dongle plugged in, then run this again.'
    }
    $since = Get-Date
    # Steam not running yet: it starts first (and may sign in or update before SteamVR), so it's given longer.
    $steamFirst = -not (Get-Process steam -ErrorAction SilentlyContinue)
    $wait = if ($steamFirst) { 240 } else { 90 }
    Start-Process 'steam://rungameid/250820'
    Say $(if ($steamFirst) { 'Starting Steam, then SteamVR (Steam may sign in or update first)...' } else { 'Starting SteamVR...' })
    $t = 0
    while (-not (SteamVrUp) -and $t -lt $wait) { Start-Sleep 1; $t++ }
    if (-not (SteamVrUp)) {
        Stop-Here (('SteamVR didn''t start within {0} seconds. Turn the headset on and connect it (a Quest: Steam Link, Virtual Desktop in ' +
                    'SteamVR mode, or Quest Link / Air Link), start SteamVR from Steam and wait until it shows the headset, then run this again.') -f $wait)
    }
    if ($dongle) {
        # Which way it streams once the headset connects (up to a minute; with the headset asleep, left be).
        $link = $null; $t = 0
        while (-not $link -and $t -lt 60) { Start-Sleep 1; $t++; $link = SteamVrLink $since }
        if ($link -and $link -ne (DongleIp) -and $try -lt 2) {
            Say "SteamVR took the home network ($link), not the dongle: restarting it."
            StopSteamVr
            continue
        }
    }
    Start-Sleep 5  # settled before the game asks for the headset
}
$link = if ($dongle) { SteamVrLink (Get-Process vrserver | Select-Object -First 1).StartTime }
if ($link -and $link -eq (DongleIp)) { Say 'SteamVR is running, streaming over the dongle.' }
elseif ($link) { Say "SteamVR is running, but streaming over the home network ($link). If the picture stutters: close the game and SteamVR, wait for the headset to show the dongle active, and run this again." }
else { Say 'SteamVR is running.' }
}

# The injector waits for bf3.exe and loads the mod into it as it starts, only into the campaign (Battlelog's PLAY CAMPAIGN): a
# multiplayer or co-op start is refused. Every injector of the mod's left over from before is stopped first, this folder's and
# any other copy's (an older version unzipped elsewhere): one left would put its own, old mod into the game. And this one ends by
# itself if this window is closed before the game starts: it's told which process this window is (BF3VR_LAUNCHER).
if (-not (StopModInjectors)) {
    Stop-Here ('It would put its own copy of the mod into the game, beside this one. End it by hand: Task Manager (Ctrl+Shift+Esc), Details, ' +
               'injector.exe, End task (or restart the PC), then run this again.')
}
Remove-Item -LiteralPath $injectorLog -ErrorAction SilentlyContinue
# The mod's last logs kept beside the next ones (each game start writes a new buildf3vr.log and launch.log), so a crash's log
# survives a second try (a player's VDXR crash, 2026-11-18: his second start wrote over it). The report shows them.
foreach ($name in 'bf3vr', 'launch') {
    $f = Join-Path $build "$name.log"
    try { if (Test-Path -LiteralPath $f) { Copy-Item -LiteralPath $f (Join-Path $build "$name.prev.log") -Force -ErrorAction Stop } } catch {}
}
$started = Get-Date
$env:BF3VR_LAUNCHER = [string]$PID
try {
    $inject = Start-Process -FilePath $injector -WorkingDirectory (Literal $root) -WindowStyle Hidden -PassThru -ErrorAction Stop
} catch {
    Stop-Here ("Windows wouldn't start the mod's build\injector.exe ($($_.Exception.Message)): your antivirus most likely blocked or " +
               "removed it. " + (AntivirusHelp))
}
$null = $inject.Handle  # (kept, so its exit code can be read once it's done)
Say 'The mod is waiting for the game.'

# Steam's copy is started through Steam, as the user starts it by hand: Steam starts the EA app signed in through the account Steam
# is linked to, and the EA app opens Battlelog. The EA app's own copy: Battlelog in the browser, whose PLAY CAMPAIGN has the EA app
# start the game.
function StartGame {
    if (SteamCopy) {
        Start-Process 'steam://rungameid/1238820'
        Say 'Starting Battlefield 3 through Steam: Steam starts the EA app, which opens Battlelog in your browser.'
    } else {
        Start-Process 'https://battlelog.battlefield.com/bf3/'
        Say 'Battlefield 3 here is the EA app''s copy: Battlelog is opening in your browser (the EA app starts the game from there).'
    }
}
$eaFrom = EaLogEnd $eaLog  # (the EA app's log from here on: what it says of this start)
$eaFails = 0
StartGame
Say 'In Battlelog, click PLAY CAMPAIGN (the one click left to you: the game''s own launch).'
Say '(If it asks you to sign in, sign in there with your EA account. This window never touches your account.)'
Say 'The mod is for the campaign only: it stays out of multiplayer and co-op by itself. Never use it online.'
Say 'If the game doesn''t start: double-click "Make a report.bat" in the mod''s folder and send the "BF3 VR report.txt" it makes.'

# Up to 10 minutes for the game and the mod in it. What the injector says (build\injector.log) is shown as it comes: a start it
# refused (multiplayer, co-op, or one it couldn't read) and why. A build of the injector from before the campaign-only rule writes
# no log: then the mod's own log alone.
$deadline = $started.AddMinutes(10)
$seenGame = $false
$everSeen = $false
$game = $null
$loaded = $false
$shown = @{}
while (-not $loaded -and (Get-Date) -lt $deadline) {
    Start-Sleep 1
    # The game's process followed: a start that closes again before the mod is in is said, with how long it ran and its exit code.
    if (-not $seenGame -and ($game = Get-Process bf3 -ErrorAction SilentlyContinue | Select-Object -First 1)) {
        $seenGame = $true; $everSeen = $true; $gameSeenAt = Get-Date
        try { $null = $game.Handle } catch {}
        Say ("Battlefield 3 is starting (process {0})." -f $game.Id)
    } elseif ($seenGame -and $game) {
        $gone = try { $game.HasExited } catch { -not (Get-Process -Id $game.Id -ErrorAction SilentlyContinue) }
        if ($gone) {
            $code = try { $game.ExitCode } catch { $null }
            Say ("Battlefield 3 closed again after {0:N0} s, before the mod was in{1}." -f ((Get-Date) - $gameSeenAt).TotalSeconds, $(if ($null -ne $code) { " (its exit code: 0x{0:X8})" -f $code } else { '' }))
            $seenGame = $false; $game = $null
        }
    }
    # The EA app failing to start the game (its own log): said, and set right once without the player: the EA app closed (its window
    # program only, never its background service) and the game started again the same way. A second time: what to try, and stop.
    $eaSays = EaLaunchFailure $eaLog ([ref]$eaFrom) ($started.ToUniversalTime().AddSeconds(-2))
    if ($eaSays -and -not $seenGame -and -not (Get-Process bf3 -ErrorAction SilentlyContinue)) {
        $eaFails++
        Say "The EA app failed to start Battlefield 3 ($eaSays, in its own log). That's the EA app, not the mod."
        if ($eaFails -ge 2) {
            if (-not $inject.HasExited) { Stop-Process -Id $inject.Id -Force -ErrorAction SilentlyContinue }
            Stop-Here ('The EA app failed to start the game a second time, so this window stops here (the mod''s injector is stopped). To try: restart the PC ' +
                       'and run this again; if it still fails, in the EA app''s menu (the three lines at its top left) choose Help, App recovery; ' +
                       'and have the game''s files checked (Steam: Battlefield 3, Properties, Installed Files, Verify integrity; the EA app: the ' +
                       'game''s Manage, Repair).')
        }
        Say 'Setting it right once: closing the EA app and starting the game again...'
        Get-Process EADesktop -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
        for ($w = 0; $w -lt 30 -and (Get-Process EADesktop -ErrorAction SilentlyContinue); $w++) { Start-Sleep 1 }
        if (Get-Process EADesktop -ErrorAction SilentlyContinue) { Say 'The EA app couldn''t be closed from here (close it yourself from its icon by the clock if the game doesn''t start); starting the game again anyway.' }
        Start-Sleep 3
        $eaFrom = EaLogEnd $eaLog  # (what it wrote of the failed start and of closing isn't read again)
        StartGame
        Say 'In Battlelog, click PLAY CAMPAIGN again. This window waits another 10 minutes.'
        $deadline = (Get-Date).AddMinutes(10)
    }
    $injectorSays = if ((FileThere $injectorLog) -and (Get-Item -LiteralPath $injectorLog).LastWriteTime -ge $started.AddSeconds(-2)) { @(Get-Content -LiteralPath $injectorLog -ErrorAction SilentlyContinue) } else { @() }
    foreach ($line in $injectorSays) {
        if ($line -match '\] (REFUSED: .*)$' -and -not $shown.ContainsKey($line)) {
            $shown[$line] = $true
            Say $Matches[1]
            Say 'This window keeps waiting: close that game, then click PLAY CAMPAIGN in Battlelog.'
        }
    }
    $fresh = (FileThere $log) -and (Get-Item -LiteralPath $log).LastWriteTime -gt $started
    $first = if ($fresh) { Get-Content -LiteralPath $log -TotalCount 1 -ErrorAction SilentlyContinue } else { $null }
    $loaded = $first -match 'bf3vr loaded'
    if (-not $loaded -and $first -match '(bf3vr stays out: .*)' -and -not $shown.ContainsKey($first)) { $shown[$first] = $true; Say $Matches[1] }
    if (-not $loaded -and $inject.HasExited) {
        $last = $injectorSays | Where-Object { $_ -notmatch 'Waiting for|Found ' } | Select-Object -Last 2
        # Unless its last words name another cause (the game run as administrator, the wrong build), an antivirus stopping it or the mod as
        # it goes into the game is the likely one.
        $otherCause = ($last | Select-Object -Last 1) -match 'administrator|Bitness'
        Stop-Here ("The mod's injector stopped before the mod was in (exit code {0}){1} Close Battlefield 3 if it's running, then run this again.{2}" -f
                   $inject.ExitCode, $(if ($last) { ': ' + (($last | ForEach-Object { $_ -replace '^\[[^\]]*\] ', '' }) -join ' ') } else { '.' }),
                   $(if ($otherCause) { '' } else { ' If your antivirus stopped build\injector.exe or build\bf3vr.dll, allow them there (only these files or this folder).' }))
    }
}
if (-not $loaded) {
    if (-not $inject.HasExited) { Stop-Process -Id $inject.Id -Force -ErrorAction SilentlyContinue }
    if (-not $everSeen) { Stop-Here 'The game didn''t start within 10 minutes. The mod''s injector is stopped; run this again when you''re ready.' }
    Stop-Here 'Battlefield 3 started, but the mod didn''t load into it within 10 minutes (the lines above say why, if anything did). Close Battlefield 3 and run this again.'
}
Say 'The mod is in. It switches to the headset as soon as you''re in a level.'
ReportNow 'the launcher, the mod in' ('MADE AS THE GAME STARTED, BEFORE ANY PLAY: nothing of the play after it is here. It is made again by itself when ' +
                                       'the game closes; or double-click "Make a report.bat" after playing, and send that one.')
# The report made again when the game closes, with the play in it (the audit of 2026-11-19: kilo's report, made 1 s after the mod went in,
# came with a question about a mission played minutes later, and held nothing of it). A small hidden watcher (tools\report.ps1 -AfterGame),
# reading only, at the lowest priority; the launcher's own window still closes as before. Nothing if it can't be started.
try {
    $bf3Now = Get-Process bf3 -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($bf3Now -and (Test-Path -LiteralPath $reportScript)) {
        $watcher = Start-Process powershell.exe -WindowStyle Hidden -PassThru -ErrorAction Stop -ArgumentList '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File',
                                 ('"{0}"' -f $reportScript), '-Quiet', '-AfterGame', $bf3Now.Id
        try { $watcher.PriorityClass = 'Idle' } catch {}
        Say 'When the game closes, "BF3 VR report.txt" is made again by itself, with your play in it.'
    }
} catch { Say "(The report won't be made again when the game closes: $($_.Exception.Message))" }
Say 'When you''re done, close the game before you play online: never join a multiplayer server from Battlelog while this game is open.'
function MarkPlayed { try { Set-Content -LiteralPath $stateFile -Value ("The campaign has been played with the mod on this PC (last seen {0:yyyy-MM-dd HH:mm}): the launcher clicks RESUME CAMPAIGN." -f (Get-Date)) -Encoding ASCII } catch {} }

if ($Menu) {
    Say 'Pick your mission in the campaign menu (Replay Missions). This window closes in 10 s.'
    Start-Sleep 10
    exit 0
}

if ($playedBefore) {
    Say 'Waiting for the menu, then clicking RESUME CAMPAIGN for you (if the menu stays, click it yourself)...'
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'resume.ps1')
    if ($LASTEXITCODE -ne 0) {
        Say 'The menu click didn''t take: click RESUME CAMPAIGN yourself in the game''s menu.'
        Start-Sleep 15
        exit 1
    }
    MarkPlayed
    Say 'Campaign resumed. Put on the headset. This window closes in 10 s.'
    Start-Sleep 10
    exit 0
}

# The first time with the mod on this PC: a new player has no RESUME CAMPAIGN, so nothing is clicked for you.
Say 'First start with the mod here: in the game''s menu click START NEW CAMPAIGN and pick a difficulty (or RESUME CAMPAIGN if you''ve played the campaign before).'
Say 'A new campaign opens with Semper Fidelis (the train). The mod switches to the headset as the level starts: put the headset on then.'
Say 'From the next start on, this window clicks RESUME CAMPAIGN for you.'
$t = 0
$inLevel = $false
while (-not $inLevel -and $t -lt 1800 -and (Get-Process bf3 -ErrorAction SilentlyContinue)) {
    Start-Sleep 2; $t += 2
    $inLevel = (FileThere $log) -and (Select-String -LiteralPath $log -Pattern $gameplay -Quiet)
}
if ($inLevel) {
    MarkPlayed
    Say 'You''re in the level: put on the headset. This window closes in 10 s.'
} else {
    Say 'No level started while this window waited (30 minutes, or the game closed). Next time, the menu is yours again until a level has started.'
}
Start-Sleep 10
