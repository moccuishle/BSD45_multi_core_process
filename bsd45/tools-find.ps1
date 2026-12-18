# tools-find.ps1 - locate MSYS2 minw32 / mkisofs / QEMU on this machine.
# Dot-source it from the build scripts:  . (Join-Path $ws "tools-find.ps1")

function Find-Msys2Root {
    $cands = @()
    if ($env:MSYS2_ROOT) { $cands += $env:MSYS2_ROOT }
    $cands += @(
        "C:\msys64",
        "C:\msys2",
        (Join-Path $env:ProgramFiles "msys64"),
        (Join-Path ${env:ProgramFiles(x86)} "msys64")
    )
    foreach ($r in $cands) {
        if (-not $r) { continue }
        foreach ($sub in @("mingw32", "ucrt64", "mingw64")) {
            if (Test-Path (Join-Path $r "$sub\bin\gcc.exe")) { return (Resolve-Path $r).Path }
        }
    }
    $g = Get-Command "i686-w64-mingw32-gcc.exe" -ErrorAction SilentlyContinue
    if (-not $g) { $g = Get-Command "gcc.exe" -ErrorAction SilentlyContinue }
    if ($g -and $g.Source -match "^(.*)\\(mingw32|ucrt64|mingw64)\\bin\\[^\\]+$") { return $matches[1] }
    return $null
}

# The build only needs a gcc that can emit 32-bit COFF (-m32).  MSYS2's
# mingw32 (i686) toolchain is the classic choice, but any ucrt64/mingw64
# (x86_64) gcc also works: gas/ld/objcopy are multi-target and the driver
# accepts -m32.  Prefer an i686 toolchain when it exists.
function Find-CcBin {
    $msys = Find-Msys2Root
    $cands = @()
    if ($msys) {
        $cands += @(
            (Join-Path $msys "mingw32\bin"),
            (Join-Path $msys "ucrt64\bin"),
            (Join-Path $msys "mingw64\bin")
        )
    }
    foreach ($c in $cands) {
        if ($c -and (Test-Path (Join-Path $c "gcc.exe"))) { return $c }
    }
    $g = Get-Command "gcc.exe" -ErrorAction SilentlyContinue
    if ($g) { return (Split-Path -Parent $g.Source) }
    return $null
}

# value for gcc's -B switch: tell the driver where its as/ld live.
function Get-CcBinArg([string]$bin) {
    if (!$bin) { $bin = Get-MingwBin }
    return (($bin -replace "\\", "/") + "/")
}

function Get-MingwBin {
    $bin = Find-CcBin
    if ($bin) {
        $msys = Find-Msys2Root
        $env:PATH = "$bin;" + (Join-Path $msys "usr\bin") + ";" + $env:PATH
        return $bin
    }
    throw @"
No gcc found (looked for mingw32, ucrt64 and mingw64 under C:\msys64).
Install an MSYS2 toolchain:
  pacman -S mingw-w64-i686-gcc          # classic, or
  pacman -S mingw-w64-ucrt-x86_64-gcc   # works too (-m32)
or set the MSYS2_ROOT environment variable to the MSYS2 install directory.
"@
}

function Get-GccInclude([string]$bin) {
    $gcc = Join-Path $bin "gcc.exe"
    $inc = (& $gcc -print-file-name=include 2>$null | Select-Object -First 1)
    if ($inc -and (Test-Path $inc)) { return ($inc -replace "\\", "/") }
    $base = Join-Path $bin "..\lib\gcc\i686-w64-mingw32"
    $d = Get-ChildItem $base -Directory -ErrorAction SilentlyContinue |
         Sort-Object Name -Descending | Select-Object -First 1
    if ($d) { return ((Join-Path $d.FullName "include") -replace "\\", "/") }
    throw "cannot locate the GCC include directory under $bin"
}

# Link a PE image through an ld response file.  Passing 100+ object files on
# the Windows command line makes binutils 2.47 ld die with 0xC0000409 before
# printing anything (seen when linking /bin/sh, 140 objects).  An @file with
# forward slashes is the portable fix; backslashes would be eaten as escapes.
function Invoke-LdRsp {
    param(
        [string]$Ld,
        [string[]]$LdFlags,
        [string]$Out,
        [string[]]$Objects,
        [string[]]$Tail = @(),
        [string]$RspPath
    )
    if (!$RspPath) {
        $RspPath = Join-Path ([IO.Path]::GetTempPath()) ("bsd45-ld-" + [guid]::NewGuid().ToString("N") + ".rsp")
    }
    ($Objects | ForEach-Object { $_ -replace '\\', '/' }) | Set-Content -Encoding ASCII $RspPath
    $log = & $Ld @LdFlags -o $Out "@$RspPath" @Tail 2>&1
    $code = $LASTEXITCODE
    $log | Select-Object -First 40 | ForEach-Object { Write-Host $_ }
    return $code
}

# ---------------------------------------------------------------- parallel build
# S438: gcc/as invocations are independent processes, so a build can use every
# core.  Each compile is one Start-Process (no PowerShell job objects, no
# serialisation), at most $Parallel at a time.  The kernel used to take ~2 min
# and the userland ~5 min purely because 150 compiles ran one after another.
# BSD45_JOBS overrides the degree: `$env:BSD45_JOBS = 4` or `-Jobs 4`.
# 中文：gcc/as 之间互不依赖，构建本可以用满所有核。每次编译就是一个
# Start-Process（不用 job 对象、不做序列化），同时最多 $Parallel 个。内核原来
# 要 ~2 分钟、用户态 ~5 分钟，纯粹是 150 次编译在排队。BSD45_JOBS 可覆盖并发度。
function Get-BuildJobs {
    if ($env:BSD45_JOBS) {
        $n = 0
        if ([int]::TryParse($env:BSD45_JOBS, [ref]$n) -and $n -gt 0) { return $n }
    }
    # S576-20: the Windows host build is capped at 8 parallel compiles on the
    # 16-thread workstation (the guest build already runs -j6 on 6 vCPUs).
    return [Math]::Min(8, [Math]::Max(1, [Environment]::ProcessorCount))
}

# Invoke-CompileBatch - run $Exe once per spec, up to $Parallel at a time.
#
# spec: @{ Name = "usermode.c"; Args = @(...); Out = "build\obj\usermode.o" }
# Each spec is stamped Bad = $true on failure (and the first 40 lines of that
# compiler's stderr are printed), so the caller can filter its object list
# with `Where-Object { -not $_.Bad }`.  Returns the list of failed specs.
function Invoke-CompileBatch {
    param(
        [string]$Exe,
        [object[]]$Specs,
        [int]$Parallel = 0
    )
    $bad = @()
    if (!$Specs -or $Specs.Count -eq 0) { return $bad }
    if ($Parallel -le 0) { $Parallel = Get-BuildJobs }
    if ($Parallel -gt $Specs.Count) { $Parallel = $Specs.Count }

    if ($Parallel -le 1) {                 # serial: identical to the old loop
        foreach ($s in $Specs) {
            $log = & $Exe @($s.Args) 2>&1
            if ($LASTEXITCODE -ne 0) {
                Write-Host "FAIL $($s.Name)" -ForegroundColor Red
                $log | Select-Object -First 40 | ForEach-Object { Write-Host "   $_" }
                $s | Add-Member -NotePropertyName Bad -NotePropertyValue $true -Force
                $bad += $s
            }
        }
        return $bad
    }

    $tmp = Join-Path ([IO.Path]::GetTempPath()) ("bsd45-cc-" + [guid]::NewGuid().ToString("N"))
    New-Item -ItemType Directory -Force -Path $tmp | Out-Null
    # Start-Process copies $env into a case-insensitive dictionary before it
    # launches anything, so an environment block that holds the same name
    # twice in different case throws "key already added" and *no* compiler
    # ever starts.  This box has both HTTPS_PROXY and https_proxy; clear the
    # proxy variables for the duration of the batch and put them back after.
    # (gcc needs no network, so nothing is lost.)
    # 中文：Start-Process 在真正启动之前会把 $env 复制进一个大小写不敏感的字典，
    # 因此环境块里同名不同大小写的两个变量会让它抛"已添加了具有相同键的项"，
    # 一个编译器都起不来。本机同时有 HTTPS_PROXY 和 https_proxy；批量编译期间
    # 先清掉代理变量，结束后还原（gcc 不需要网络，没有损失）。
    $proxyNames = @("http_proxy", "HTTP_PROXY", "https_proxy", "HTTPS_PROXY",
                    "all_proxy", "ALL_PROXY", "no_proxy", "NO_PROXY")
    $savedEnv = @{}
    foreach ($n in $proxyNames) {
        $v = [Environment]::GetEnvironmentVariable($n)
        if ($v) { $savedEnv[$n] = $v; [Environment]::SetEnvironmentVariable($n, $null) }
    }
    $queue = New-Object System.Collections.Queue
    foreach ($s in $Specs) { $queue.Enqueue($s) }
    $run = @{}
    $done = New-Object System.Collections.ArrayList
    $n = 0
    while ($queue.Count -gt 0 -or $run.Count -gt 0) {
        while ($queue.Count -gt 0 -and $run.Count -lt $Parallel) {
            $s = $queue.Dequeue()
            $n++
            # A stale object from the previous build must never survive a
            # failed compile: success is decided by "the output exists".
            # 中文：上一次构建留下的 .o 绝不能在这次编译失败后继续存在——成败由
            # "输出文件是否生成"判定。
            if ($s.Out) { Remove-Item $s.Out -Force -ErrorAction SilentlyContinue }
            # Start-Process joins -ArgumentList with single spaces, so anything
            # that contains a space has to arrive pre-quoted.
            $argv = @()
            foreach ($a in $s.Args) {
                if ($a -match '\s' -and $a -notmatch '^".*"$') { $argv += "`"$a`"" } else { $argv += $a }
            }
            $so = Join-Path $tmp "$n.out"
            $se = Join-Path $tmp "$n.err"
            try {
                $p = Start-Process -FilePath $Exe -ArgumentList $argv -NoNewWindow -PassThru `
                    -RedirectStandardOutput $so -RedirectStandardError $se
            } catch {
                Write-Host "FAIL $($s.Name): cannot start $Exe ($_)" -ForegroundColor Red
                $s | Add-Member -NotePropertyName Bad -NotePropertyValue $true -Force
                $bad += $s
                continue
            }
            $run[$p.Id] = @{ P = $p; Spec = $s; Err = $se; Out = $so }
        }
        Start-Sleep -Milliseconds 15
        foreach ($id in @($run.Keys)) {
            $r = $run[$id]
            if (-not $r.P.HasExited) { continue }
            [void]$done.Add($r)
            $run.Remove($id)
        }
    }
    # Judge by output, not by ExitCode: a -PassThru process under -NoNewWindow
    # plus redirection does not expose ExitCode reliably on PS 5.1 (reading it
    # after HasExited gave $null, which marked every successful compile as a
    # failure; WaitForExit() then gave 0 for a compile that had really failed).
    # gcc/as write the object last and leave nothing behind on error, so the
    # existence of $s.Out is the honest signal.
    # 中文：用"输出是否生成"判定，而不是 ExitCode：在 -NoNewWindow + 重定向下
    # -PassThru 的进程在 PS 5.1 上拿不到可靠的 ExitCode（HasExited 之后读到
    # $null，于是每次成功都被判失败；调用 WaitForExit() 后又把真失败读成 0）。
    # gcc/as 都是最后才写出目标文件、失败时不留残留，所以"输出存在"才是可信信号。
    foreach ($f in $done) {
        if ($f.Spec.Out -and (Test-Path $f.Spec.Out)) { continue }
        Write-Host "FAIL $($f.Spec.Name)" -ForegroundColor Red
        if (Test-Path $f.Err) {
            Get-Content $f.Err | Select-Object -First 40 | ForEach-Object { Write-Host "   $_" }
        }
        $f.Spec | Add-Member -NotePropertyName Bad -NotePropertyValue $true -Force
        $bad += $f.Spec
    }
    Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue
    foreach ($n in $savedEnv.Keys) {
        [Environment]::SetEnvironmentVariable($n, $savedEnv[$n])
    }
    return $bad
}

function Get-Mkisofs {
    $cands = @()
    if ($env:MKISOFS) { $cands += $env:MKISOFS }
    $cands += @(
        (Join-Path ${env:ProgramFiles(x86)} "VMware\VMware Workstation\mkisofs.exe"),
        (Join-Path $env:ProgramFiles "VMware\VMware Workstation\mkisofs.exe"),
        (Join-Path ${env:ProgramFiles(x86)} "VMware\VMware Player\mkisofs.exe"),
        "C:\msys64\usr\bin\mkisofs.exe",
        "C:\msys64\usr\bin\xorriso.exe"
    )
    foreach ($c in $cands) {
        if ($c -and (Test-Path $c)) { return $c }
    }
    foreach ($n in "mkisofs.exe", "xorriso.exe") {
        $cmd = Get-Command $n -ErrorAction SilentlyContinue
        if ($cmd) { return $cmd.Source }
    }
    throw @"
mkisofs / xorriso not found.
Install cdrtools/xorriso, or VMware Workstation (ships mkisofs.exe),
or set the MKISOFS environment variable to the executable.
"@
}

function Get-Qemu {
    $cands = @()
    if ($env:QEMU) { $cands += $env:QEMU }
    $msys = Find-Msys2Root
    if ($msys) {
        $cands += @(
            (Join-Path $msys "ucrt64\bin\qemu-system-i386.exe"),
            (Join-Path $msys "mingw64\bin\qemu-system-i386.exe")
        )
    }
    $cands += @(
        (Join-Path $env:ProgramFiles "qemu\qemu-system-i386.exe"),
        (Join-Path ${env:ProgramFiles(x86)} "qemu\qemu-system-i386.exe")
    )
    foreach ($c in $cands) {
        if ($c -and (Test-Path $c)) { return $c }
    }
    $cmd = Get-Command "qemu-system-i386.exe" -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    return $null
}

# ---------------------------------------------------------------- python
# python.exe on PATH is often the Microsoft Store *stub* in
# %LOCALAPPDATA%\Microsoft\WindowsApps: running it opens the Store and
# returns non-zero without executing anything.  build_kernel.ps1 used to
# call `Get-Command python` and then silently skip tools/pe_bss_fix.py,
# which is exactly what inflated the Windows kernel image from ~170 KB to
# 618 KB and made the BIOS staging area overrun 0xA0000 (see
# os_vmware_debug.md).  Resolve a *real* interpreter and prove it runs.
function Test-PythonExe([string]$exe) {
    if (!$exe -or !(Test-Path $exe)) { return $false }
    if ($exe -match '\\WindowsApps\\') { return $false }
    try {
        $out = & $exe -c "print(1)" 2>$null
        return ("$out".Trim() -eq "1")
    } catch { return $false }
}

# ---------------------------------------------------------------- multi-arch
# BSD45 has four additional architecture ports under kernel/arch/.  The Bash
# build selects the cross toolchain there; on Windows the MSYS2 pacman
# packages provide the same prefixed tools (e.g. aarch64-linux-gnu-gcc).
# These helpers mirror tools-find.sh's ARCH switch so both build systems
# agree on which compiler/ld/objdump a given ARCH uses.
function Get-ArchPrefix([string]$Arch) {
    switch ($Arch) {
        "amd64" { return "x86_64-linux-gnu-" }
        "arm"   { return "arm-linux-gnueabi-" }
        "mips"  { return "mips-linux-gnu-" }
        "riscv" { return "riscv64-linux-gnu-" }
        default { return "" }
    }
}

function Get-ArchTool([string]$prefix, [string]$name, [string]$fallback) {
    if ($prefix) {
        $c = Get-Command "$prefix$name" -ErrorAction SilentlyContinue
        if ($c) { return $c.Source }
    }
    return $fallback
}

function Get-PythonExe {
    $cands = @()
    if ($env:PYTHON) { $cands += $env:PYTHON }
    $msys = Find-Msys2Root
    if ($msys) {
        $cands += @(
            (Join-Path $msys "ucrt64\bin\python.exe"),
            (Join-Path $msys "mingw64\bin\python.exe"),
            (Join-Path $msys "usr\bin\python.exe")
        )
    }
    $cands += @(
        (Join-Path $env:LOCALAPPDATA "Programs\Python\Python313\python.exe"),
        (Join-Path $env:LOCALAPPDATA "Programs\Python\Python312\python.exe"),
        (Join-Path $env:LOCALAPPDATA "Programs\Python\Python311\python.exe"),
        (Join-Path $env:ProgramFiles "Python313\python.exe"),
        (Join-Path $env:ProgramFiles "Python312\python.exe"),
        (Join-Path $env:ProgramFiles "Python311\python.exe")
    )
    foreach ($n in "python3.exe", "python.exe") {
        $cmd = Get-Command $n -ErrorAction SilentlyContinue
        if ($cmd) { $cands += $cmd.Source }
    }
    # versioned installs that are not on PATH
    foreach ($glob in @(
        (Join-Path $env:LOCALAPPDATA "Programs\Python\Python*\python.exe"),
        (Join-Path $env:USERPROFILE ".workbuddy\binaries\python\versions\*\python.exe"),
        "C:\Python*\python.exe"
    )) {
        Get-ChildItem $glob -ErrorAction SilentlyContinue | ForEach-Object {
            $cands += $_.FullName
        }
    }
    foreach ($c in $cands) {
        if (Test-PythonExe $c) { return $c }
    }
    return $null
}
