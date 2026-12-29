<#
    cc-build.ps1 —— 编译（可选运行）当前打开的 C / C++ 源文件

    为什么需要这个脚本：
      gcc 完全靠"文件扩展名"猜语言。于是有两类必炸的情况——
        1. 没有扩展名的源文件（比如 systematic_practice 里的 2_03）
           会被当成 .o / 链接脚本，报 file format not recognized + ld returned 1
        2. 用 gcc 去链接真正的 C++ 代码
           报一大串 undefined reference to `std::...'
      这里用 -x 显式告诉编译器语言，扩展名缺失也能编，C 用 gcc、C++ 用 g++。

    用法：
      powershell -NoProfile -ExecutionPolicy Bypass -File cc-build.ps1 -Source "D:\...\xxx.c"
      powershell ... -File cc-build.ps1 -Source "D:\...\xxx.cpp" -Run
#>
param(
    [Parameter(Mandatory = $true)]
    [string]$Source,

    # 编译成功后立刻运行（Code Runner 的 ▶ 按钮用这个）
    [switch]$Run
)

$ErrorActionPreference = 'Stop'

# ── 工具链位置：换机器时只改这一行 ──────────────────────────────
$MinGW = 'D:\mingw64\bin'
# ────────────────────────────────────────────────────────────────

$gcc = Join-Path $MinGW 'gcc.exe'
$gpp = Join-Path $MinGW 'g++.exe'

if (-not (Test-Path -LiteralPath $gcc)) {
    Write-Host ''
    Write-Host "  x 找不到编译器：$gcc" -ForegroundColor Red
    Write-Host "    请确认 MinGW-w64 装在 $MinGW，或改 tools\cc-build.ps1 顶部的 `$MinGW。" -ForegroundColor Yellow
    Write-Host ''
    exit 1
}

if (-not (Test-Path -LiteralPath $Source)) {
    Write-Host ''
    Write-Host "  x 找不到源文件：$Source" -ForegroundColor Red
    Write-Host '    先打开一个 .c / .cpp 文件，再按 Ctrl+Shift+B。' -ForegroundColor Yellow
    Write-Host ''
    exit 1
}

$full = (Resolve-Path -LiteralPath $Source).Path
$name = [System.IO.Path]::GetFileName($full)
$ext  = [System.IO.Path]::GetExtension($full).ToLowerInvariant()
$out  = [System.IO.Path]::ChangeExtension($full, '.exe')

# ── 判断 C 还是 C++ ─────────────────────────────────────────────
$isCpp = $false
switch ($ext) {
    '.cpp' { $isCpp = $true }
    '.cc'  { $isCpp = $true }
    '.cxx' { $isCpp = $true }
    '.c'   { $isCpp = $false }
    default {
        # 没有扩展名（或扩展名不认识）：读内容猜一次，猜不到就按 C 处理
        $head = Get-Content -LiteralPath $full -Raw -ErrorAction SilentlyContinue
        if ($head -match 'std::|#include\s*<\s*(iostream|string|vector|algorithm|map|set)\s*>|using\s+namespace\s+std') {
            $isCpp = $true
        }
    }
}

if ($isCpp) {
    $cc      = $gpp
    $langArg = 'c++'
    $stdArg  = 'c++17'
} else {
    $cc      = $gcc
    $langArg = 'c'
    $stdArg  = 'c17'
}

# -x 必须写在源文件之前；它让编译器忽略扩展名，强制按 $langArg 解析
$compilerArgs = @(
    '-x', $langArg,
    "-std=$stdArg",
    # 仓库源码统一为 UTF-8；Windows 终端默认按 GBK（代码页 936）解码程序输出
    '-finput-charset=UTF-8',
    '-fexec-charset=GBK',
    '-g',
    '-fdiagnostics-color=always',
    $full,
    '-o', $out
)

$ccName = [System.IO.Path]::GetFileName($cc)
Write-Host ''
Write-Host ("  -> {0} -x {1} -std={2}  {3}" -f $ccName, $langArg, $stdArg, $name) -ForegroundColor Cyan

& $cc @compilerArgs
$code = $LASTEXITCODE

if ($code -ne 0) {
    Write-Host ''
    Write-Host "  x 编译失败（退出码 $code），没有生成 exe。" -ForegroundColor Red
    Write-Host ''
    exit $code
}

Write-Host ''
Write-Host "  ok 编译成功：$out" -ForegroundColor Green
Write-Host '     F5 = 带调试运行，Ctrl+Shift+B = 只编译。' -ForegroundColor DarkGray
Write-Host ''

if ($Run) {
    & $out
    exit $LASTEXITCODE
}

exit 0
