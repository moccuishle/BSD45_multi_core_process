# build_all.ps1 - build userland + sh + /test + kernel + ISO in one shot
param(
    [switch]$NoSh,      # keep the small built-in sh instead of the 4.5BSD one
    [switch]$Unicode,   # build kernel strings as UTF-16 instead of ASCII
    [string]$Arch = "i386",  # i386 only; every other port needs build_all.sh
    [int]$Jobs = 0      # parallel compiler processes; 0 = every logical CPU
)

$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $ws "tools-find.ps1")
if ($Jobs -gt 0) { $env:BSD45_JOBS = "$Jobs" }
# Every step below compiles through Invoke-CompileBatch, which runs one gcc per
# source file up to this degree.  Say it out loud: a silent default of "one at a
# time" is what made the userland build feel slow in the first place.
Write-Host ("== parallel build degree: {0} (logical CPUs: {1})" -f `
    (Get-BuildJobs), [Environment]::ProcessorCount)

function Invoke-Step([string]$script, [string[]]$extra = @()) {
    $args = @("-NoProfile", "-ExecutionPolicy", "Bypass", "-File", (Join-Path $ws $script)) + $extra
    & powershell @args
    if ($LASTEXITCODE -ne 0) { throw "$script failed" }
}

# S483/S484: mirror build_all.sh.  The userland is i386 ELF32 and
# build_kernel.ps1 is i386 only (PE32 genassym host program, 32-bit assemble),
# so any other ARCH is a bash job on Ubuntu.
if ($Arch -ne "i386") {
    throw "ARCH=$Arch needs build_all.sh on Ubuntu: no Windows cross toolchain, the PE path is 32-bit only, and the flat-blob ports have no El Torito image"
}

Invoke-Step "build_userland.ps1"

if (-not $NoSh) {
    # S3: the real 4.5BSD /bin/sh (overwrites out\userland\sh.elf), plus the
    # small tools (/bin/echo, /bin/ls, /bin/cat, /bin/mkdir).
    Invoke-Step "build_sh.ps1"
    if (!(Test-Path (Join-Path $ws "out\userland\sh.elf"))) { throw "sh build failed" }

    # /test: the process/tty/tmpfs/proc self test that the monitor runs.
    Invoke-Step "build_sh.ps1" @("-Target", "test")

    # /bin/make: the guest make links against the same libc object set that
    # build_sh.ps1 just produced, so it has to come after it.  Without this
    # step a full build would keep shipping whatever make happened to sit in
    # rootfs_overlay\bin, i.e. the -j work would silently not reach the ISO.
    # 中文：/bin/make 链接的是 build_sh.ps1 刚产出的那份 libc 对象集，必须排在
    # 它后面。少了这一步，整机会一直发 rootfs_overlay\bin 里那份旧 make，
    # -j 的改动就悄悄进不了 ISO。
    Invoke-Step "tools\build_make.ps1"
}

Invoke-Step "build_kernel.ps1" $(if ($Unicode) { @("-Unicode") } else { @() })
Invoke-Step "build_iso.ps1"

Write-Host ""
Write-Host "Artifacts:"
Get-ChildItem (Join-Path $ws "out") | Select-Object Name, Length

exit 0
