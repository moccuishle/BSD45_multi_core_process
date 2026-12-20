# stage_guest_headers.ps1 - S574: put a usable /usr/include view into the live ISO.
#
# Why this exists
#   Until now the guest had the 4.5BSD toolchain in /usr/bin but no headers, so
#   every real C program had to hand-declare printf().  The libc header tree
#   lives in bsd45/libc/include (4.4BSD-Lite2 sources); this script stages it
#   into <isodir>/usr/include with the machine/ view fixed up the same way
#   build_sh.ps1 does for the host-side compile.
#
# ISO9660 level 1 has 8.3 names, so anything whose basename is longer than 8
# characters or carries a second dot is skipped and listed.  Nothing the C
# compiler or make needs is in that set; kernel-private headers that only the
# in-kernel build uses are skipped too.
param(
    [Parameter(Mandatory = $true)][string]$Dest,
    [string]$Arch = "i386"
)
$ErrorActionPreference = "Stop"
$ws = Split-Path $PSScriptRoot -Parent
$incs = Join-Path $ws "libc\include"
if (!(Test-Path $incs)) { throw "missing $incs" }

$skip = New-Object System.Collections.ArrayList
function Copy-View([string]$from, [string]$to, [string[]]$only) {
    if (!(Test-Path $to)) { New-Item -ItemType Directory -Force -Path $to | Out-Null }
    Get-ChildItem $from -File -Filter *.h | ForEach-Object {
        $n = $_.Name
        $base = $_.BaseName
        $ok = ($base.Length -le 8) -and ($n.Split('.').Count -eq 2)
        if ($ok -and $only -and ($only -notcontains $n)) { $ok = $false }
        if ($ok) {
            Copy-Item $_.FullName (Join-Path $to $n) -Force
        } else {
            [void]$skip.Add($n)
        }
    }
}

New-Item -ItemType Directory -Force -Path $Dest | Out-Null
Copy-View $incs $Dest $null
Copy-View (Join-Path $incs "sys") (Join-Path $Dest "sys") $null
Copy-View (Join-Path $incs "net") (Join-Path $Dest "net") $null
Copy-View (Join-Path $incs "netinet") (Join-Path $Dest "netinet") $null
Copy-View (Join-Path $incs "arpa") (Join-Path $Dest "arpa") $null
$mach = if ($Arch -eq "amd64") { "amd64" } else { "i386" }
Copy-View (Join-Path $incs ("machine\" + $mach)) (Join-Path $Dest "machine") $null
if ($Arch -ne "amd64") {
    # Same hp300 override build_sh.ps1 uses: ansi.h/limits.h/float.h define the
    # byte order and scalar limits for the 32-bit port.
    foreach ($f in @("ansi.h", "limits.h", "float.h")) {
        $p = Join-Path $incs ("machine\hp300\" + $f)
        if (Test-Path $p) { Copy-Item $p (Join-Path $Dest ("machine\" + $f)) -Force }
    }
}
# 4.4BSD keeps the real definitions of these two in sys/; the historical
# top-level names still have to exist because programs (and ANSI C) include
# them unqualified.
foreach ($pair in @(@("errno.h", "sys/errno.h"), @("fcntl.h", "sys/fcntl.h"), @("termios.h", "sys/termios.h"))) {
    $p = Join-Path $Dest $pair[0]
    if (!(Test-Path $p)) {
        $body = "/* staged by tools/stage_guest_headers.ps1: real definitions live in " +
                $pair[1] + " */" + [char]10 + "#include <" + $pair[1] + ">"
        Set-Content -LiteralPath $p -Value $body -Encoding ascii
    }
}

$n = (Get-ChildItem $Dest -Recurse -File).Count
Write-Host ("guest headers: {0} files -> {1}" -f $n, $Dest)
if ($skip.Count) {
    Write-Host ("skipped (ISO9660 level 1 names): {0}" -f (($skip | Sort-Object -Unique) -join ' '))
}