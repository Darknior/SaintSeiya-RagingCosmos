$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$enc = [Text.Encoding]::GetEncoding(28591)
$models = 'data/models.txt'
if (!(Test-Path $models)) { throw 'data/models.txt introuvable' }
$m = [IO.File]::ReadAllText((Resolve-Path $models),$enc)
if ($m -notmatch '(?im)^\s*(?:load|know)\s+horloge-segment\s+(\S+)') { throw 'Entree horloge-segment introuvable dans models.txt' }
$original = $Matches[1]
if (!(Test-Path $original)) { throw "Definition introuvable: $original" }
$folder = Split-Path $original
$source = 'data/chars/misc/timer/horloge-segment'
if ($folder -ne $source) { Copy-Item "$source/horloge-segment.txt" $original -Force; Copy-Item "$source/horloge-fond.txt" $folder -Force }
$fond = ($folder -replace '\\','/') + '/horloge-fond.txt'
if ($m -notmatch '(?im)^\s*(?:load|know)\s+horloge-fond\s+') {
 Copy-Item $models "$models.timer.bak" -Force
 [IO.File]::WriteAllText((Resolve-Path $models),($m.TrimEnd()+"`r`nload horloge-fond $fond`r`n"),$enc)
}
$count=0
Get-ChildItem 'data/levels' -Recurse -Filter '*.txt' | ForEach-Object {
 $s=[IO.File]::ReadAllText($_.FullName,$enc)
 if ($s -notmatch '(?im)^\s*spawn\s+horloge-fond\b') {
  $t=[regex]::Replace($s,'(?im)^[ \t]*spawn[ \t]+horloge-segment[ \t]*\r?\n[ \t]*coords[ \t]+[^\r\n]+\r?\n[ \t]*at[ \t]+[^\r\n]+', {param($a) $b=$a.Value -replace '(?i)horloge-segment','horloge-fond'; return ($b+"`r`n`r`n"+$b+"`r`n`r`n"+$b+"`r`n`r`n"+$a.Value)})
  if ($t -ne $s) { Copy-Item $_.FullName ($_.FullName+'.timer.bak') -Force; [IO.File]::WriteAllText($_.FullName,$t,$enc); $count++ }
 }
}
Write-Host "$count niveaux modifies."
