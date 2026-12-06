# build_all.ps1 - build userland + sh + /test + kernel + ISO in one shot
param(
    [switch]$NoSh,      # keep the small built-in sh instead of the 4.5BSD one
    [switch]$Unicode,   # build kernel strings as UTF-16 instead of ASCII
    [string]$Arch = "i386"   # i386 or amd64; other ports need the bash path
)

$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent $MyInvocation.MyCommand.Path

function Invoke-Step([string]$script, [string[]]$extra = @()) {
    $args = @("-NoProfile", "-ExecutionPolicy", "Bypass", "-File", (Join-Path $ws $script)) + $extra
    & powershell @args
    if ($LASTEXITCODE -ne 0) { throw "$script failed" }
}

# S483: mirror build_all.sh - the userland is i386 ELF32, so a non-i386 ARCH
# builds only the kernel, and the ISO step only knows i386 (build_iso.ps1).
if ($Arch -ne "i386" -and $Arch -ne "amd64") {
    throw "ARCH=$Arch needs build_all.sh on Ubuntu: no Windows cross toolchain, and the flat-blob ports have no El Torito path"
}
$userland = ($Arch -eq "i386")

if ($userland) { Invoke-Step "build_userland.ps1" }

if ($userland -and (-not $NoSh)) {
    # S3: the real 4.5BSD /bin/sh (overwrites out\userland\sh.elf), plus the
    # small tools (/bin/echo, /bin/ls, /bin/cat, /bin/mkdir).
    Invoke-Step "build_sh.ps1"
    if (!(Test-Path (Join-Path $ws "out\userland\sh.elf"))) { throw "sh build failed" }

    # /test: the process/tty/tmpfs/proc self test that the monitor runs.
    Invoke-Step "build_sh.ps1" @("-Target", "test")
}

$kernelArgs = @("-Arch", $Arch) + $(if ($Unicode) { @("-Unicode") } else { @() })
Invoke-Step "build_kernel.ps1" $kernelArgs
if ($Arch -eq "i386") {
    Invoke-Step "build_iso.ps1"
} else {
    # build_iso.ps1 has no 64-bit stage2 on the mingw path (ld emits PE only);
    # the amd64 ISO needs build_iso.sh on Ubuntu.  The kernel above is still
    # built, which is what the Windows path is for.
    Write-Host "note: ARCH=$Arch builds the kernel only on Windows; the ISO needs build_iso.sh on Ubuntu"
}

Write-Host ""
Write-Host "Artifacts:"
Get-ChildItem (Join-Path $ws "out") | Select-Object Name, Length

exit 0
