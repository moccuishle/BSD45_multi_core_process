# build_kernel.ps1 - cross-build the 4.5BSD-Lite2 i386 kernel as UNIX ELF
# using the MSYS2 mingw32 (i686-w64-mingw32) gcc.
param(
    [switch]$NoLink,
    [string]$Only = "",
    [switch]$Unicode,
    [string]$Arch = "i386",
    [string]$Define = ""
)

$ErrorActionPreference = "Continue"
$ws   = Split-Path -Parent $MyInvocation.MyCommand.Path
$src  = Join-Path $ws "kernel"
$bld  = Join-Path $ws "build"
# Mirror build_kernel.sh: BSD45_OBJDIR keeps one object tree per port.
$obj  = if ($env:BSD45_OBJDIR) { $env:BSD45_OBJDIR } else { Join-Path $bld "obj" }

# The Windows path links with the mingw32 ld, which only speaks PE, and the
# compile flags here are 32-bit.  Every non-i386 port goes to build_kernel.sh.
if ($Arch -ne "i386") {
    Write-Error "ARCH=$Arch is not buildable from Windows: this path assembles and links 32-bit PE only."
    Write-Error "Use build_kernel.sh on Ubuntu for $Arch; see kernel/arch/$Arch/README.md"
    exit 1
}

. (Join-Path $ws "tools-find.ps1")
$bin  = Get-MingwBin
$ccb  = Get-CcBinArg $bin
$GCC  = "$bin\gcc.exe"
$AS   = "$bin\as.exe"
$LD   = "$bin\ld.exe"
$OC   = "$bin\objcopy.exe"
$OD   = "$bin\objdump.exe"
$gccinc = Get-GccInclude $bin

New-Item -ItemType Directory -Force -Path $bld, $obj | Out-Null

# ---------------------------------------------------------------- sources
# overlay of the files that were adjusted for modern GCC / PE linking.


# ---------------------------------------------------------------- headers
# S506: headers are real files, not build products.  <machine/*.h> is read
# from kernel\arch\$Arch\include\machine; kernel\include\machine holds the
# arch-neutral headers.  No copying, no layer merge, no include\i386 fallback.
if (!(Test-Path "$src\arch\$Arch\include\machine")) {
    throw "missing $src\arch\$Arch\include\machine (every port must ship <machine/*.h>)"
}
# ---------------------------------------------------------------- assym.s
# S506: assym.s and vector.s are generated once and committed; the build only
# checks that they exist.
foreach ($f in @("$src\arch\$Arch\include\assym.s", "$src\arch\$Arch\include\vector.s")) {
    if (!(Test-Path $f) -or (Get-Item $f).Length -eq 0) {
        throw "missing $f (generate once and commit)"
    }
}
# ---------------------------------------------------------------- blobs
# S506: embed.c is generated once from boot\ + arch\$Arch\ap_tramp.s and
# committed.  The build no longer assembles the blobs or writes C.
if (!(Test-Path "$src\arch\$Arch\embed.c")) {
    throw "missing $src\arch\$Arch\embed.c (generate once and commit)"
}
# ---------------------------------------------------------------- headers
$cflags = @(
    "-m32", "-std=gnu89", "-O2", "-ffreestanding",
    "-fno-pie", "-fno-pic", "-fcommon", "-fno-builtin",
    "-fno-stack-protector", "-fno-asynchronous-unwind-tables",
    "-fno-unwind-tables", "-fno-tree-loop-distribute-patterns",
    "-march=i386", "-mno-sse", "-mno-sse2", "-mno-mmx", "-mno-avx",
    "-mno-ms-bitfields", "-mpreferred-stack-boundary=2",
    "-ffunction-sections", "-fdata-sections",
    "-nostdinc", "-I", "$src\arch\$Arch\include", "-I", "$src\include", "-I", $src,
    "-I", (Join-Path $src "arch"), "-I", (Join-Path $src "fs"),
    "-I", (Join-Path $src "driver"), "-I", (Join-Path $src "net"),
    "-I", (Join-Path $src "net\bsd45"),
    "-isystem", $gccinc, "-DKERNEL", "-DARCH_$Arch", "-B", $ccb
)
if ($Unicode) { $cflags += "-DKERNEL_UNICODE=1" }
if ($Define) { foreach ($d in ($Define -split ',')) { $cflags += "-D$d" } }

function Compile-C([string]$file, [string]$out) {
    $args = $cflags + @("-c", "-o", $out, $file)
    $log = & $GCC $args 2>&1
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAIL $file" -ForegroundColor Red
        Write-Host ("   gcc rc={0}" -f $LASTEXITCODE)
        Write-Host ("   cmd: " + ($args -join " "))
        $log | ForEach-Object { Write-Host "   $_" }
        return $false
    }
    return $true
}

function Assemble([string]$file, [string]$out) {
    $args = @(
        "-m32", "-c", "-x", "assembler-with-cpp",
        "-nostdinc", "-I", "$src\arch\$Arch\include", "-I", "$src\include", "-I", $src,
        "-I", (Join-Path $src "arch"), "-I", (Join-Path $src "fs"),
        "-I", (Join-Path $src "driver"), "-I", (Join-Path $src "net"),
        "-DKERNEL", "-DLOCORE",
        "-B", $ccb,
        "-o", $out, $file
    )
    $log = & $GCC $args 2>&1
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAIL $file" -ForegroundColor Red
        Write-Host ("   gcc rc={0}" -f $LASTEXITCODE)
        Write-Host ("   cmd: " + ($args -join " "))
        $log | ForEach-Object { Write-Host "   $_" }
        return $false
    }
    return $true
}

# ---------------------------------------------------------------- sources
# i386 keeps its historic isa/ and i386/ subdirectories.  The four BSD45
# ports (amd64/arm/mips/riscv) keep the same file set at the top level of
# arch/<Arch>/ so these paths track -Arch just like the rest of the list.
if ($Arch -eq "i386") {
    $archLocore  = "$src\arch\i386\isa\locore.s"
    $archPmap    = "$src\arch\i386\isa\pmap.c"
    $archMachdep = "$src\arch\i386\isa\machdep.c"
    $archCons    = "$src\arch\i386\i386\cons.c"
} else {
    $archLocore  = "$src\arch\$Arch\locore.s"
    $archPmap    = "$src\arch\$Arch\ctx.c"
    $archMachdep = "$src\arch\$Arch\smp.c"
    $archCons    = "$src\arch\$Arch\cons.c"
}

$c_sources = [ordered]@{
    "locore.o"   = @("asm", $archLocore)
    "pmap.o"     = @("c",   $archPmap)
    "machdep.o"  = @("c",   $archMachdep)
    "cons.o"     = @("c",   $archCons)
    "bcmp.o"     = @("c",   "$src\lib\bcmp.c")
    "strcmp.o"   = @("c",   "$src\lib\strcmp.c")
    "strlen.o"   = @("c",   "$src\lib\strlen.c")
    "strings.o"  = @("c",   "$ws\kernel\lib\strings.c")
    # S534: usermode.c split along 4.5BSD module lines.
    "vm_init.o"  = @("c",   "$ws\kernel\vm\vm_init.c")
    "vm_page.o"  = @("c",   "$ws\kernel\vm\vm_page.c")
    "vm_map.o"   = @("c",   "$ws\kernel\vm\vm_map.c")
    "vm_fault.o" = @("c",   "$ws\kernel\vm\vm_fault.c")
    "vm_mmap.o"  = @("c",   "$ws\kernel\vm\vm_mmap.c")
    "vm_glue.o"  = @("c",   "$ws\kernel\vm\vm_glue.c")
    "vm_meter.o" = @("c",   "$ws\kernel\vm\vm_meter.c")
    "vm_kern.o"  = @("c",   "$ws\kernel\vm\vm_kern.c")
    "vm_pageout.o" = @("c", "$ws\kernel\vm\vm_pageout.c")
    "kern_exec.o" = @("c",  "$ws\kernel\sys\kern_exec.c")
    "kern_fork.o" = @("c",  "$ws\kernel\sys\kern_fork.c")
    "kern_exit.o" = @("c",  "$ws\kernel\sys\kern_exit.c")
    "kern_sig.o" = @("c",   "$ws\kernel\sys\kern_sig.c")
    "sys_process.o" = @("c", "$ws\kernel\sys\sys_process.c")
    "kern_proc.o" = @("c",  "$ws\kernel\sys\kern_proc.c")
    "kern_lock.o" = @("c",  "$ws\kernel\sys\kern_lock.c")
    "kern_clock.o" = @("c", "$ws\kernel\sys\kern_clock.c")
    "kern_syscall.o" = @("c", "$ws\kernel\sys\kern_syscall.c")
    "kern_tty.o" = @("c",   "$ws\kernel\sys\kern_tty.c")
    "thread_sched.o" = @("c", "$ws\kernel\thread\thread_sched.c")
    "thread_life.o" = @("c",  "$ws\kernel\thread\thread_life.c")
    "vfs_fd.o" = @("c",     "$ws\kernel\fs\vfs_fd.c")
    "vfs_pipe.o" = @("c",   "$ws\kernel\fs\vfs_pipe.c")
    "vfs_aio.o" = @("c",    "$ws\kernel\fs\vfs_aio.c")
    "vfs_lookup.o" = @("c", "$ws\kernel\fs\vfs_lookup.c")
    "vfs_page.o" = @("c",   "$ws\kernel\fs\vfs_page.c")
    "vfs_stat.o" = @("c",   "$ws\kernel\fs\vfs_stat.c")
    "usermode_asm.o" = @("asm", "$ws\kernel\arch\$Arch\usermode_asm.s")
    "embed.o"    = @("c",   "$src\arch\$Arch\embed.c")
    "pccon.o"    = @("c",   "$ws\kernel\driver\pc\pccon.c")
    "stubs.o"    = @("c",   "$ws\kernel\sys\stubs.c")
    "glue.o"     = @("c",   "$ws\kernel\sys\glue.c")
    # trap entry is machine-dependent and lives under arch/<port>/trap.c
    "trap.o"     = @("c",   "$ws\kernel\arch\$Arch\trap.c")
    # KDB (Reno kdb port): generic core in kernel\kdb + i386 machine layer
    "kdb_machdep.o" = @("c", "$ws\kernel\arch\$Arch\kdb_machdep.c")
    "kdb_message.o" = @("c", "$ws\kernel\kdb\kdb_message.c")
    "kdb_output.o"  = @("c", "$ws\kernel\kdb\kdb_output.c")
    "kdb_input.o"   = @("c", "$ws\kernel\kdb\kdb_input.c")
    "kdb_expr.o"    = @("c", "$ws\kernel\kdb\kdb_expr.c")
    "kdb_format.o"  = @("c", "$ws\kernel\kdb\kdb_format.c")
    "kdb_sym.o"     = @("c", "$ws\kernel\kdb\kdb_sym.c")
    "kdb_print.o"   = @("c", "$ws\kernel\kdb\kdb_print.c")
    "kdb_command.o" = @("c", "$ws\kernel\kdb\kdb_command.c")
    "kdb_trap.o"    = @("c", "$ws\kernel\kdb\kdb_trap.c")
    "mon.o"      = @("c",   "$ws\kernel\sys\mon.c")
    "intr.o"     = @("c",   "$ws\kernel\sys\intr.c")
    "ipi.o"      = @("c",   "$ws\kernel\sys\ipi.c")
    "intr_route.o" = @("c", "$ws\kernel\sys\intr_route.c")
    "acpi.o"     = @("c",   "$ws\kernel\arch\$Arch\acpi.c")
    "ioapic.o"   = @("c",   "$ws\kernel\arch\$Arch\ioapic.c")
    "atapi.o"    = @("c",   "$ws\kernel\driver\pc\atapi.c")
    "ata.o"      = @("c",   "$ws\kernel\driver\pc\ata.c")
    "isofs.o"    = @("c",   "$ws\kernel\fs\isofs.c")
    "ffs.o"      = @("c",   "$ws\kernel\fs\ffs\ffs.c")
    "jlfs.o"     = @("c",   "$ws\kernel\fs\jlfs\jlfs.c")
    "install.o"  = @("c",   "$ws\kernel\fs\ffs\install.c")
    "tmpfs.o"    = @("c",   "$ws\kernel\fs\tmpfs.c")
    "kstr.o"     = @("c",   "$ws\kernel\lib\kstr.c")
    # subsys/ personality layer removed: syscalls dispatch straight to
    # bsd45_syscall(); struct sysregs now lives in include/sys/platform.h
    "kthread.o"  = @("c",   "$ws\kernel\thread\kthread.c")
    "sync.o"     = @("c",   "$ws\kernel\thread\sync.c")
    "kipc.o"     = @("c",   "$ws\kernel\thread\kipc.c")
    "softirq.o"  = @("c",   "$ws\kernel\thread\softirq.c")
    "kswitch.o"  = @("asm", "$ws\kernel\arch\$Arch\kswitch.s")
    "hal_arch.o" = @("asm", "$ws\kernel\arch\$Arch\system.asm")
    "smp_ipi.o"  = @("asm", "$ws\kernel\arch\$Arch\smp_ipi.s")
    # ap_tramp.s is linked as a raw 0x7000 blob and embedded below (S412).
    # kernel/hal removed: context + timer folded into arch/i386, no IPL layer
    "smp.o"      = @("c",   "$ws\kernel\arch\$Arch\smp.c")
    "atomic.o"   = @("c",   "$ws\kernel\arch\$Arch\atomic.c")
    "ctx.o"      = @("c",   "$ws\kernel\arch\$Arch\ctx.c")
    "pmap_as.o"  = @("c",   "$ws\kernel\arch\$Arch\pmap_as.c")
    "timer.o"    = @("c",   "$ws\kernel\arch\$Arch\timer.c")
    "zcomp.o"    = @("c",   "$ws\kernel\vm\zcomp.c")
    "mem_plan.o" = @("c",   "$ws\kernel\vm\mem_plan.c")
    "aio.o"      = @("c",   "$ws\kernel\fs\aio.c")
    "vfs_bio.o"  = @("c",   "$ws\kernel\fs\vfs_bio.c")
    "vfs_cache.o" = @("c",  "$ws\kernel\fs\vfs_cache.c")
    "pagecache.o" = @("c",  "$ws\kernel\vm\pagecache.c")
"vfs.o"      = @("c",   "$ws\kernel\fs\vfs.c")
    # BSD45 network stack (4.4BSD-Lite2 protocol code + bsd45 adaptation)
    "net_mem.o" = @("c", "$ws\kernel\net\bsd45\net_mem.c")
    "net_compat.o" = @("c", "$ws\kernel\net\bsd45\net_compat.c")
    "net_sched.o" = @("c", "$ws\kernel\net\bsd45\net_sched.c")
    "net_wait.o" = @("c", "$ws\kernel\net\bsd45\net_wait.c")
    "net_socket.o" = @("c", "$ws\kernel\net\bsd45\net_socket.c")
    "net_syscall.o" = @("c", "$ws\kernel\net\bsd45\net_syscall.c")
    "net_e1000.o" = @("c", "$ws\kernel\net\bsd45\e1000.c")
    "uipc_domain.o" = @("c", "$ws\kernel\net\sys\uipc_domain.c")
    "uipc_mbuf.o" = @("c", "$ws\kernel\net\sys\uipc_mbuf.c")
    "uipc_socket.o" = @("c", "$ws\kernel\net\sys\uipc_socket.c")
    "uipc_socket2.o" = @("c", "$ws\kernel\net\sys\uipc_socket2.c")
    "net_if.o" = @("c", "$ws\kernel\net\net\if.c")
    "net_if_loop.o" = @("c", "$ws\kernel\net\net\if_loop.c")
    "net_if_ethersubr.o" = @("c", "$ws\kernel\net\net\if_ethersubr.c")
    "net_radix.o" = @("c", "$ws\kernel\net\net\radix.c")
    "net_route.o" = @("c", "$ws\kernel\net\net\route.c")
    "net_raw_cb.o" = @("c", "$ws\kernel\net\net\raw_cb.c")
    "net_raw_usrreq.o" = @("c", "$ws\kernel\net\net\raw_usrreq.c")
    "net_in.o" = @("c", "$ws\kernel\net\netinet\in.c")
    "net_in_cksum.o" = @("c", "$ws\kernel\net\netinet\in_cksum.c")
    "net_in_pcb.o" = @("c", "$ws\kernel\net\netinet\in_pcb.c")
    "net_in_proto.o" = @("c", "$ws\kernel\net\netinet\in_proto.c")
    "net_ip_icmp.o" = @("c", "$ws\kernel\net\netinet\ip_icmp.c")
    "net_ip_input.o" = @("c", "$ws\kernel\net\netinet\ip_input.c")
    "net_ip_output.o" = @("c", "$ws\kernel\net\netinet\ip_output.c")
    "net_raw_ip.o" = @("c", "$ws\kernel\net\netinet\raw_ip.c")
    "net_if_ether.o" = @("c", "$ws\kernel\net\netinet\if_ether.c")
    "net_tcp_input.o" = @("c", "$ws\kernel\net\netinet\tcp_input.c")
    "net_tcp_output.o" = @("c", "$ws\kernel\net\netinet\tcp_output.c")
    "net_tcp_subr.o" = @("c", "$ws\kernel\net\netinet\tcp_subr.c")
    "net_tcp_timer.o" = @("c", "$ws\kernel\net\netinet\tcp_timer.c")
    "net_tcp_usrreq.o" = @("c", "$ws\kernel\net\netinet\tcp_usrreq.c")
    "net_udp_usrreq.o" = @("c", "$ws\kernel\net\netinet\udp_usrreq.c")
    "net_igmp.o" = @("c", "$ws\kernel\net\netinet\igmp.c")
}

# S438: the compiles below run in parallel (Invoke-CompileBatch, one gcc
# process per file, up to $env:BSD45_JOBS or the CPU count at a time).  The
# old sequential loop was the whole reason a kernel build took two minutes on
# a 16-core machine: 50 gcc runs, one after another, each ~1-2 s.
# ?????????????Invoke-CompileBatch??????? gcc ???????
# $env:BSD45_JOBS ? CPU ?????????????? 16 ????????????
# ??????50 ? gcc???????? 1?2 ??
$asmflags = @(
    "-m32", "-c", "-x", "assembler-with-cpp",
    "-nostdinc", "-I", "$src\arch\$Arch\include", "-I", "$src\include", "-I", $src,
    "-I", (Join-Path $src "arch"), "-I", (Join-Path $src "fs"),
    "-I", (Join-Path $src "driver"), "-I", (Join-Path $src "net"),
    "-DKERNEL", "-DLOCORE",
    "-B", $ccb
)

$objs = @()
$cspecs = @()
$aspecs = @()
foreach ($k in $c_sources.Keys) {
    if ($Only -and $k -ne $Only) { continue }
    $kind, $path = $c_sources[$k]
    $out = "$obj\$k"
    # a failed compile must not leave last build's object behind for the link
    Remove-Item $out -Force -ErrorAction SilentlyContinue
    if ($kind -eq "asm") {
        $aspecs += [pscustomobject]@{ Name = $k; Out = $out
            Args = ($asmflags + @("-o", $out, $path)) }
    } else {
        $cargs = $cflags
        if ($path -like "$ws\kernel\net\*") {
            $cargs = $cflags + @("-include", "$ws\kernel\net\bsd45\net_compat.h", "-DINET=1")
        }
        $cspecs += [pscustomobject]@{ Name = $k; Out = $out
            Args = ($cargs + @("-c", "-o", $out, $path)) }
    }
}

$jobs = Get-BuildJobs
Write-Host ("compiling {0} C and {1} asm objects, {2} at a time" -f
    $cspecs.Count, $aspecs.Count, [Math]::Min($jobs, $cspecs.Count + $aspecs.Count))
$bad = @()
if ($cspecs.Count) { $bad += Invoke-CompileBatch -Exe $GCC -Specs $cspecs -Parallel $jobs }
if ($aspecs.Count) { $bad += Invoke-CompileBatch -Exe $GCC -Specs $aspecs -Parallel $jobs }
$fail = @($bad).Count
if ($fail) { Write-Host "$fail file(s) failed" -ForegroundColor Red; exit 1 }

# Link order follows $c_sources; with -Only the untouched objects are reused.
$all = @($cspecs) + @($aspecs)
foreach ($k in $c_sources.Keys) {
    $hit = $null
    foreach ($s in $all) {
        if ($s.Name -eq $k) { $hit = $s.Out; break }
    }
    if ($hit) {
        if (Test-Path $hit) { $objs += $hit }
    } elseif (Test-Path "$obj\$k") {
        $objs += "$obj\$k"
    }
}
if ($NoLink) { Write-Host "objects built"; exit 0 }

# ------------------------------------------------------ shrink BSS objects
# i686-w64-mingw32-gcc is a PE/COFF target.  With -fdata-sections every
# *static* zero-initialised object is emitted as ".data$<name>" carrying its
# bytes, so `static char heap[256KB]` really puts 256 KB into the object and
# into the linked image.  A Linux ELF toolchain puts the same object in .bss,
# which costs no file space - that is the whole reason the Windows kernel came
# out ~572 KB while the Ubuntu one is ~123 KB.
# Rewriting those sections as bss is a pure representation change (an
# all-zero payload with no relocations *is* uninitialised data), so the
# kernel behaves identically while the image shrinks by ~400 KB.
$fixer = Join-Path $ws "tools\pe_bss_fix.py"
# A bare `Get-Command python` may resolve to the Microsoft Store stub, which
# runs nothing and makes this step silently a no-op -> the image keeps every
# zero-initialised static array in .data and grows past what the boot loader
# can stage (see os_vmware_debug.md).  Always resolve a working interpreter.
$py = Get-PythonExe
if ($py -and (Test-Path $fixer)) {
    & $py $fixer --recurse $obj | Out-Host
    if ($LASTEXITCODE -ne 0) { throw "pe_bss_fix.py failed" }
} else {
    Write-Host "warning: no working python found - zero-initialised static arrays stay in .data" -ForegroundColor Red
    Write-Host "         the kernel image will be ~450 KB larger than it should be" -ForegroundColor Red
}

# ---------------------------------------------------------------- link
$ldflags = @(
    # The kernel now lives at KERNBASE + 1 MB (phys 0x101000) so .data/.bss
    # may extend past 0xA0000 - see boot/i386/kernel.ld.  stage2 copies each
    # PT_LOAD segment to p_vaddr - KERNBASE, so only the file still has to
    # fit in the 576 KB staging area below 0x90000.
    "-m", "i386pe", "--image-base", "0xFE000000", "-Ttext", "0xFE101000",
    "--subsystem", "console", "-e", "start", "--gc-sections",
    # the kernel is loaded at a fixed address by stage2; a PE base-reloc
    # table is useless here and binutils >= 2.4x refuses to emit one for
    # images that contain 8-bit fixups ("8-bit reloc in dll").
    "--disable-reloc-section",
    "--file-alignment", "0x1000", "--section-alignment", "0x1000"
)

# pass 1: discover section layout with a harmless _end
$rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out "$bld\kernel.pe" -Objects $objs `
    -Tail @("--defsym", "_end=0xFE180000", "--defsym", "_edata=0xFE140000", "--defsym", "_etext=0xFE140000") `
    -RspPath "$bld\link_kernel.rsp"
if ($rc -ne 0) { Write-Host "link pass1 failed" -ForegroundColor Red; exit 1 }

$sect = & $OD -h "$bld\kernel.pe" 2>&1
$maxEnd = [long]0
$textEnd = [long]0
$dataEnd = [long]0
foreach ($l in $sect) {
    if ($l -match '^\s*(\d+)\s+(\.\S+)\s+([0-9a-f]{8})\s+([0-9a-f]{8})\s+([0-9a-f]{8})') {
        $name = $matches[2]
        $size = [long][Convert]::ToUInt32($matches[3], 16)
        $vma  = [long][Convert]::ToUInt32($matches[4], 16)
        if ($name -eq ".text") { $textEnd = $vma + $size }
        if ($name -eq ".bss")  { $dataEnd = $vma }
        if ($name -ne ".reloc" -and ($vma + $size) -gt $maxEnd) { $maxEnd = $vma + $size }
    }
}
$endAddr = [long](([math]::Floor(($maxEnd + 0xFFF) / 0x1000)) * 0x1000)
if ($textEnd -eq 0) { $textEnd = [long]0xFE101000 }
if ($dataEnd -eq 0) { $dataEnd = $maxEnd }
Write-Host ("sections end {0:x}, _end {1:x}, _edata {2:x}, _etext {3:x}" -f $maxEnd, $endAddr, $dataEnd, $textEnd)

$endSym  = "_end=0x{0:x}"   -f $endAddr
$dataSym = "_edata=0x{0:x}" -f $dataEnd
$textSym = "_etext=0x{0:x}" -f $textEnd
$rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out "$bld\kernel.pe" -Objects $objs `
    -Tail @("--defsym", $endSym, "--defsym", $dataSym, "--defsym", $textSym) `
    -RspPath "$bld\link_kernel.rsp"
if ($rc -ne 0) { Write-Host "link pass2 failed" -ForegroundColor Red; exit 1 }

& $OC -O elf32-i386 -R .idata -R .reloc "$bld\kernel.pe" "$bld\bsd45.elf"
if ($LASTEXITCODE -ne 0) { Write-Host "objcopy failed" -ForegroundColor Red; exit 1 }

# S495: the bash path does `mkdir -p "$ws/out"` here; the Windows path assumed
# the directory already existed AND swallowed the failure (-ErrorAction
# SilentlyContinue), so a clean tree produced a successful build with no
# out\BSD45.ELF and still exited 0.  Create it, and let a real failure surface.
$null = New-Item -ItemType Directory -Force -Path (Join-Path $ws "out")
Copy-Item "$bld\bsd45.elf" (Join-Path $ws "out\BSD45.ELF") -Force
if (!(Test-Path (Join-Path $ws "out\BSD45.ELF"))) { throw "copy to out\BSD45.ELF failed" }
$genSyms = Join-Path $ws "tools\gen_kdb_syms.py"
if ($py -and (Test-Path $genSyms)) {
    & $py $genSyms "$bld\bsd45.elf" (Join-Path $ws "out\BSD45.ELF") | Out-Host
    if ($LASTEXITCODE -ne 0) { throw "gen_kdb_syms.py failed" }
}
if ($py -and (Test-Path $genSyms)) {
    # Boot loader stages the ELF below 0x90000 (512 KiB); strip the full
    # symbol table after kdb symdata has been embedded in the load image.
    & $OC --strip-all (Join-Path $ws "out\BSD45.ELF")
    if ($LASTEXITCODE -ne 0) { throw "objcopy strip failed" }
}
Write-Host "built $bld\bsd45.elf"
& $OD -h "$bld\bsd45.elf" | Select-Object -First 12













