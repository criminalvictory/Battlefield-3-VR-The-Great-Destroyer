# savewatch.ps1: keeps every checkpoint of a run. Watches the game's four save files; each time they change and then stand still for 1.5 s, copies them
# to <To>\<Prefix>_<sid>_<Date><suffix> (the first free suffix of '', b, c, ...: never overwrites) with SHA256.txt, and writes one line a copy to the log.
# Reads the save folder only. Run it from a run's start (docs/research/mounted_gun.md 18.3: Swordbreaker's checkpoints as sb_<sid>_<date>).
#   savewatch.ps1 [-Prefix sb] [-Date 2026-12-03] [-Minutes 30] [-Log path] [-From folder] [-To folder]
#   -Prefix   the level's short name in the copies' names (og Guillotine, sb Swordbreaker, up Uprising; "sv" by default)
#   -Date     the date in the copies' names (today's, yyyy-MM-dd, by default)
#   -Log      the lines (build\survey\savewatch_<Prefix>.txt beside this tools folder by default)
#   -From     the game's save folder (Documents\Battlefield 3\settings by default); -To where the copies go (build\saves by default)
param([string]$Prefix = 'sv', [string]$Date = '', [int]$Minutes = 30, [string]$Log = '', [string]$From = '', [string]$To = '')
$root = Split-Path $PSScriptRoot
if (-not $Date) { $Date = (Get-Date).ToString('yyyy-MM-dd') }
if (-not $From) { $From = Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'Battlefield 3\settings' }
if (-not $To) { $To = Join-Path $root 'build\saves' }
if (-not $Log) { $Log = Join-Path $root "build\survey\savewatch_$Prefix.txt" }
if (-not (Test-Path $From)) { "no save folder at $From"; exit 1 }
foreach ($d in @($To, (Split-Path -Parent $Log))) { if ($d -and -not (Test-Path $d)) { New-Item -ItemType Directory -Force -Path $d | Out-Null } }
$files = 'PROF_SAVE_body', 'PROF_SAVE_header', 'PROF_SAVE_profile', 'meta.xml'
function Stamp { $s = ''; foreach ($f in $files) { $i = Get-Item (Join-Path $From $f) -ErrorAction SilentlyContinue; if ($i) { $s += "$($i.LastWriteTimeUtc.Ticks)/$($i.Length);" } else { $s += 'none;' } }; return $s }
function Say([string]$t) { "$((Get-Date).ToString('HH:mm:ss.fff')) $t" | Add-Content $Log }
$last = Stamp
Say "watch started ($Prefix, $Date; from $From to $To), stamp $last"
$end = (Get-Date).AddMinutes($Minutes)
$suffixes = @('') + @([char[]](98..122) | ForEach-Object { [string]$_ }) + @(97..122 | ForEach-Object { 'z' + [char]$_ })
while ((Get-Date) -lt $end) {
  Start-Sleep -Milliseconds 250
  $now = Stamp
  if ($now -eq $last) { continue }
  $meta0 = Get-Item (Join-Path $From 'meta.xml') -ErrorAction SilentlyContinue
  $first = if ($meta0) { $meta0.LastWriteTime } else { Get-Date }
  $stable = $now; $t = Get-Date
  while (((Get-Date) - $t).TotalMilliseconds -lt 1500) { Start-Sleep -Milliseconds 200; $n2 = Stamp; if ($n2 -ne $stable) { $stable = $n2; $t = Get-Date } }
  $last = $stable
  $meta = ''; try { $meta = [IO.File]::ReadAllText((Join-Path $From 'meta.xml')) } catch {}
  $sid = if ($meta -match 'sid="([^"]+)"') { $matches[1] } else { 'unknown' }
  $lvl = if ($meta -match 'level name="([^"]+)"') { $matches[1] } else { '?' }
  $name = $null
  foreach ($suf in $suffixes) { $cand = "${Prefix}_${sid}_$Date$suf"; if (-not (Test-Path (Join-Path $To $cand))) { $name = $cand; break } }
  if (-not $name) { Say "changed (sid $sid) but no free folder name"; continue }
  $dst = Join-Path $To $name
  New-Item -ItemType Directory -Path $dst | Out-Null
  $missing = @()
  foreach ($f in $files) { if (Test-Path (Join-Path $From $f)) { Copy-Item (Join-Path $From $f) (Join-Path $dst $f) } else { $missing += $f } }
  $lines = foreach ($f in $files) { if (Test-Path (Join-Path $dst $f)) { '{0}  {1}' -f (Get-FileHash (Join-Path $dst $f) -Algorithm SHA256).Hash, $f } }
  $lines | Set-Content (Join-Path $dst 'SHA256.txt') -Encoding ascii
  $times = ($files | Where-Object { Test-Path (Join-Path $From $_) } | ForEach-Object { "$_ " + (Get-Item (Join-Path $From $_)).LastWriteTime.ToString('HH:mm:ss.fff') }) -join ', '
  Say "copied to $name (level $lvl, sid $sid; $times; first seen changing $($first.ToString('HH:mm:ss.fff')))$(if ($missing.Count) { '; MISSING ' + ($missing -join ', ') })"
  foreach ($l in $lines) { Say "  $l" }
}
Say 'watch ended'
