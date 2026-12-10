# unpack_c12.ps1 -- 用 pcat(Huffman "pack") 解包 cfront 1.2 的 C++ 源码
# pcat 是 cat 语义：把解包结果写到 stdout；参数必须用短文件名（其内部
# 文件名缓冲区只有 80 字节），所以先切到目标目录再逐个解包。
$ErrorActionPreference = 'Stop'
$pcat = 'C:\Users\Administrator\Desktop\cfront\extract\work\pcat.exe'
$src  = 'C:\Users\Administrator\Desktop\cfront\extract\c12build\src'
$incl = 'C:\Users\Administrator\Desktop\cfront\extract\c12build\incl'
$c12i = 'C:\Users\Administrator\Desktop\cfront\extract\c12\C++\incl'

function Unpack([string]$dir, [string]$zname) {
    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = $pcat
    $psi.Arguments = '"' + $zname + '"'
    $psi.WorkingDirectory = $dir
    $psi.RedirectStandardOutput = $true
    $psi.RedirectStandardError = $true
    $psi.UseShellExecute = $false
    $p = [System.Diagnostics.Process]::Start($psi)
    $ms = New-Object System.IO.MemoryStream
    $p.StandardOutput.BaseStream.CopyTo($ms)
    $err = $p.StandardError.ReadToEnd()
    $p.WaitForExit()
    if ($p.ExitCode -ne 0) { throw "pcat failed: $zname $err" }
    $out = Join-Path $dir $zname.Substring(0, $zname.Length - 2)
    [System.IO.File]::WriteAllBytes($out, $ms.ToArray())
}

New-Item -ItemType Directory -Force -Path $incl | Out-Null

foreach ($f in Get-ChildItem $src -Filter '*.z') {
    if ($f.Name -like '*.orig.z') { continue }
    if ($f.Name -like '*.o.z') { continue }
    Unpack $src $f.Name
    Write-Output ("unpacked " + $f.Name)
}

foreach ($f in Get-ChildItem $c12i -Filter '*.z') {
    if ($f.Name -like '*.orig.z') { continue }
    Unpack $c12i $f.Name
    Copy-Item (Join-Path $c12i ($f.Name.Substring(0, $f.Name.Length - 2))) $incl -Force
    Write-Output ("unpacked incl/" + $f.Name)
}

Copy-Item ($c12i + '\*') $incl -Force -Exclude '*.z'
Write-Output "done"
