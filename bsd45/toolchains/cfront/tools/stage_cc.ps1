# stage_cc.ps1 -- translate one cfront release's C++ sources with a given
# cfront binary (cpp -> cfront -> translated C).
#
# usage: stage_cc.ps1 -Cf <translator.exe> -Src <src dir> -Dst <out dir>
#                     [-Inc <extra include dir>,...] [-Files a,b,c]
param(
    [Parameter(Mandatory=$true)][string]$Cf,
    [Parameter(Mandatory=$true)][string]$Src,
    [Parameter(Mandatory=$true)][string]$Dst,
    [string]$Inc = "",
    [string]$Files = ""
)
$ErrorActionPreference = 'Stop'
$env:PATH = 'C:\msys64\mingw32\bin;C:\msys64\usr\bin;' + $env:PATH

$ex   = 'C:\Users\Administrator\Desktop\cfront\extract'
$incl = Join-Path $ex 'c12build\incl'
$tmp  = Join-Path $ex ('stage\pp_' + [IO.Path]::GetFileNameWithoutExtension($Dst))
New-Item -ItemType Directory -Force -Path $tmp, $Dst | Out-Null

$incArgs = @('-I', (Join-Path $ex 'stage\inc20'), '-I', $incl, '-I', $Src)
foreach ($i in ($Inc -split ',')) { if ($i) { $incArgs += @('-I', $i) } }

if ($Files) { $list = $Files -split ',' }
else {
    $list = @(Get-ChildItem (Join-Path $Src '*.c') | ForEach-Object { $_.BaseName })
}

$bad = 0
foreach ($n in $list) {
    $src = Join-Path $Src ($n + '.c')
    if (!(Test-Path $src)) { Write-Host "missing $n.c" -ForegroundColor Red; $bad++; continue }
    $pp = Join-Path $tmp ($n + '.i')
    & gcc -E -P -nostdinc @incArgs $src -o $pp
    if ($LASTEXITCODE -ne 0) { Write-Host "cpp failed: $n" -ForegroundColor Red; $bad++; continue }
    $out = Join-Path $Dst ($n + '.c')
    $err = Join-Path $tmp ($n + '.err')
    $p = Start-Process -FilePath $Cf -RedirectStandardInput $pp `
         -RedirectStandardOutput $out -RedirectStandardError $err -NoNewWindow -PassThru -Wait
    $e = @(Get-Content $err | Where-Object { $_ -match 'error:' })
    if ($e.Count) {
        Write-Host ("{0}: {1} error(s)" -f $n, $e.Count) -ForegroundColor Yellow
        $e | Select-Object -First 3 | ForEach-Object { Write-Host ("   " + $_) }
        $bad++
    }
}
Write-Output ("done, $bad file(s) with problems")
