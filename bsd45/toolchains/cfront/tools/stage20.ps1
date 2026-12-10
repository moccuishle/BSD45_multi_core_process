# stage20.ps1 -- translate the cfront 2.0 C++ sources with cfront 1.2.1
#
# cfront 1.x expects preprocessed input (it only understands the "# line file"
# directives that cpp emits), so: cpp -> cfront 1.2.1 -> translated C.
# The translator runs through ProcessStartInfo so its stderr does not become a
# PowerShell error record (cfront always writes a stray "[C][O]" there).
$ErrorActionPreference = 'Stop'
$env:PATH = 'C:\msys64\mingw32\bin;C:\msys64\usr\bin;' + $env:PATH

$ex    = 'C:\Users\Administrator\Desktop\cfront\extract'
$c20   = Join-Path $ex 'v10\cmd\cfront\cfront2.00'
$incl  = Join-Path $ex 'c12build\incl'
$inc20 = Join-Path $ex 'stage\inc20'
$gen   = Join-Path $ex 'v10\cmd\cfront\libC\generic'
$cf    = Join-Path $ex 'c12.exe'
$tmp   = Join-Path $ex 'stage\pp'
$dst   = Join-Path $ex 'stage\c20\src'
New-Item -ItemType Directory -Force -Path $tmp, $dst | Out-Null

function Run-Cfront([string]$in, [string]$out, [string]$err) {
    $p = Start-Process -FilePath $cf -RedirectStandardInput $in `
         -RedirectStandardOutput $out -RedirectStandardError $err `
         -NoNewWindow -PassThru -Wait
    return $p.ExitCode
}

$ofiles = 'alloc','dcl','dcl2','dcl3','dcl4','del','error','expand','expr',
          'expr2','expr3','find','lalex','lex','main','norm','norm2','print',
          'print2','repr','simpl','simpl2','size','table','typ','typ2','y.tab'

$bad = 0
foreach ($n in $ofiles) {
    $src = Join-Path $c20 ($n + '.c')
    if (!(Test-Path $src)) { Write-Host "missing $n.c" -ForegroundColor Red; $bad++; continue }
    $pp = Join-Path $tmp ($n + '.i')
    & gcc -E -P -nostdinc -I $inc20 -I $incl -I $c20 -I $gen $src -o $pp
    if ($LASTEXITCODE -ne 0) { Write-Host "cpp failed: $n" -ForegroundColor Red; $bad++; continue }

    $out = Join-Path $dst ($n + '.c')
    $err = Join-Path $tmp ($n + '.err')
    Run-Cfront $pp $out $err
    $e = @(Get-Content $err | Where-Object { $_ -match 'error:' })
    if ($e.Count) {
        Write-Host ("{0}: {1} error(s)" -f $n, $e.Count) -ForegroundColor Yellow
        $e | Select-Object -First 4 | ForEach-Object { Write-Host ("   " + $_) }
        $bad++
    }
    else { Write-Output ("ok " + $n) }
}
Write-Output ("done, $bad file(s) with problems")
