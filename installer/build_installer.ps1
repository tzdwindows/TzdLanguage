# ==============================================================================
# TzdTools Installer One-Click Build Script
# ==============================================================================
param(
    [string]$Version = "0.3.1"
)

$ErrorActionPreference = "Stop"

$RepoRoot = Split-Path -Parent $PSScriptRoot
$DistDir = Join-Path $RepoRoot "dist"
$StagingDir = Join-Path $DistDir "TzdTools"
$CpuStagingDir = Join-Path $DistDir "TzdTools_CPU"
$InstallerDir = Join-Path $RepoRoot "installer"
$ReleaseDir = Join-Path $RepoRoot "x64\Release"
$SevenZip = "C:\Program Files\7-Zip\7z.exe"
$MakeNSIS = "C:\Program Files (x86)\NSIS\makensis.exe"
$CudaBin = "C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.6\bin"
$MsvcRedist = "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Redist\MSVC\14.51.36231\x64\Microsoft.VC145.OpenMP"

Write-Host "============================================================" -ForegroundColor Cyan
Write-Host " Building TzdTools Installer & Distribution Package v$Version" -ForegroundColor Cyan
Write-Host "============================================================" -ForegroundColor Cyan

# 1. Verify Prerequisites
if (-not (Test-Path $SevenZip)) {
    throw "7-Zip not found at $SevenZip"
}
if (-not (Test-Path $MakeNSIS)) {
    throw "NSIS compiler not found at $MakeNSIS"
}
if (-not (Test-Path (Join-Path $ReleaseDir "TzdTools.exe"))) {
    throw "TzdTools.exe not found in $ReleaseDir. Please build the Release configuration first."
}

function Sync-FileIncremental {
    param(
        [string]$src,
        [string]$dest
    )
    if (-not (Test-Path $dest)) {
        Copy-Item $src $dest -Force
        return $true
    }
    $srcItem = Get-Item $src
    $destItem = Get-Item $dest
    if ($srcItem.Length -ne $destItem.Length -or $srcItem.LastWriteTime -gt $destItem.LastWriteTime) {
        Copy-Item $src $dest -Force
        return $true
    }
    return $false
}

# 2. Prepare Clean Staging Directory (增量同步保护磁盘)
Write-Host "[1/5] Preparing staging directory (incremental sync)..." -ForegroundColor Yellow
if (-not (Test-Path $StagingDir)) {
    New-Item -ItemType Directory -Path $StagingDir -Force | Out-Null
}

# Copy binary & runtime header
$NativeRuntimeSrc = if (Test-Path (Join-Path $RepoRoot "src\TzdNativeRuntime.hpp")) { Join-Path $RepoRoot "src\TzdNativeRuntime.hpp" } else { Join-Path $RepoRoot "TzdNativeRuntime.hpp" }
Sync-FileIncremental (Join-Path $ReleaseDir "TzdTools.exe") (Join-Path $StagingDir "TzdTools.exe") | Out-Null
if (Test-Path (Join-Path $ReleaseDir "tzdpkg.exe")) { Sync-FileIncremental (Join-Path $ReleaseDir "tzdpkg.exe") (Join-Path $StagingDir "tzdpkg.exe") | Out-Null }
Sync-FileIncremental (Join-Path $ReleaseDir "tzd.dll") (Join-Path $StagingDir "tzd.dll") | Out-Null
Sync-FileIncremental $NativeRuntimeSrc (Join-Path $StagingDir "TzdNativeRuntime.hpp") | Out-Null

# Copy stdlib
$StdlibDir = Join-Path $RepoRoot "stdlib"
if (Test-Path $StdlibDir) {
    Copy-Item $StdlibDir (Join-Path $StagingDir "stdlib") -Recurse -Force
}

# Copy include, lib, licenses
if (Test-Path (Join-Path $RepoRoot "include")) {
    Copy-Item (Join-Path $RepoRoot "include") (Join-Path $StagingDir "include") -Recurse -Force
}
if (Test-Path (Join-Path $DistDir "lib")) {
    Copy-Item (Join-Path $DistDir "lib") (Join-Path $StagingDir "lib") -Recurse -Force
}
if (Test-Path (Join-Path $RepoRoot "licenses")) {
    Copy-Item (Join-Path $RepoRoot "licenses") (Join-Path $StagingDir "licenses") -Recurse -Force
}

# 增量复制所有运行时 DLL，排除非必要/调试冗余文件
$SkipGpuRuntimeFiles = @("cusolverMg64_11.dll", "cupti64_2023.1.1.dll", "libiompstubs5md.dll")
Get-ChildItem -Path $ReleaseDir -Filter "*.dll" | ForEach-Object {
    if ($SkipGpuRuntimeFiles -notcontains $_.Name) {
        Sync-FileIncremental $_.FullName (Join-Path $StagingDir $_.Name) | Out-Null
    }
}
foreach ($skipFile in $SkipGpuRuntimeFiles) {
    $stale = Join-Path $StagingDir $skipFile
    if (Test-Path $stale) { Remove-Item $stale -Force }
}
Remove-Item (Join-Path $StagingDir "*.pdb"),(Join-Path $StagingDir "*.exp") -Force -ErrorAction SilentlyContinue

# Ensure nvrtc-builtins64_126.dll is copied
$NvrtcBuiltins = Join-Path $CudaBin "nvrtc-builtins64_126.dll"
if (Test-Path $NvrtcBuiltins) {
    Copy-Item $NvrtcBuiltins (Join-Path $StagingDir "nvrtc-builtins64_126.dll") -Force
    Write-Host "  -> Included nvrtc-builtins64_126.dll" -ForegroundColor Green
}

# Ensure vcomp140.dll (OpenMP) is copied
$Vcomp = Join-Path $MsvcRedist "vcomp140.dll"
if (Test-Path $Vcomp) {
    Copy-Item $Vcomp (Join-Path $StagingDir "vcomp140.dll") -Force
    Write-Host "  -> Included vcomp140.dll" -ForegroundColor Green
}

# Create tzd CLI launcher
$TzdCmd = Join-Path $StagingDir "tzd.cmd"
"@echo off`r`nrem TzdLang CLI Launcher`r`n`"%~dp0TzdTools.exe`" %*`r`n" | Set-Content -Path $TzdCmd -Encoding ASCII

# Copy setup and uninstall helper scripts
Copy-Item (Join-Path $InstallerDir "setup_env.cmd") $StagingDir -Force -ErrorAction SilentlyContinue
Copy-Item (Join-Path $InstallerDir "uninstall.cmd") $StagingDir -Force -ErrorAction SilentlyContinue

# 3. Compress Payload with 7-Zip LZMA2 Ultra (最大化精简 GPU 版安装包体积)
Write-Host "[2/5] Compressing GPU payload with 7-Zip (LZMA2 Ultra)..." -ForegroundColor Yellow
$PayloadFile = Join-Path $InstallerDir "payload.7z"
if (Test-Path $PayloadFile) {
    Remove-Item $PayloadFile -Force
}
Push-Location $StagingDir
try {
    & $SevenZip a -y -mx=9 -m0=lzma2:d=64m -ms=on $PayloadFile "*" | Out-Null
} finally {
    Pop-Location
}
$PayloadSize = (Get-Item $PayloadFile).Length / 1MB
Write-Host "  -> GPU Payload compressed: $([Math]::Round($PayloadSize, 1)) MB" -ForegroundColor Green

# 4. Compile GPU NSIS Setup Executable
Write-Host "[3/5] Compiling NSIS Windows Installer (GPU Edition)..." -ForegroundColor Yellow
$NsiScript = Join-Path $InstallerDir "TzdTools_Installer.nsi"
& $MakeNSIS $NsiScript
$SetupExe = Join-Path $DistDir "TzdTools_Setup_v$Version.exe"
if (Test-Path $SetupExe) {
    $SetupSize = (Get-Item $SetupExe).Length / 1MB
    Write-Host "  -> GPU Installer generated: $SetupExe ($([Math]::Round($SetupSize, 1)) MB)" -ForegroundColor Green
} else {
    throw "NSIS compilation failed to produce $SetupExe"
}

# 5. Build CPU Edition Installer
Write-Host "[4/5] Preparing and compressing CPU Edition payload..." -ForegroundColor Yellow
if (-not (Test-Path $CpuStagingDir)) {
    New-Item -ItemType Directory -Path $CpuStagingDir -Force | Out-Null
}

Sync-FileIncremental (Join-Path $ReleaseDir "TzdTools.exe") (Join-Path $CpuStagingDir "TzdTools.exe") | Out-Null
if (Test-Path (Join-Path $ReleaseDir "tzdpkg.exe")) { Sync-FileIncremental (Join-Path $ReleaseDir "tzdpkg.exe") (Join-Path $CpuStagingDir "tzdpkg.exe") | Out-Null }
Sync-FileIncremental (Join-Path $ReleaseDir "tzd.dll") (Join-Path $CpuStagingDir "tzd.dll") | Out-Null
Sync-FileIncremental $NativeRuntimeSrc (Join-Path $CpuStagingDir "TzdNativeRuntime.hpp") | Out-Null
if (Test-Path $StdlibDir) {
    Copy-Item $StdlibDir (Join-Path $CpuStagingDir "stdlib") -Recurse -Force
}
if (Test-Path (Join-Path $RepoRoot "include")) {
    Copy-Item (Join-Path $RepoRoot "include") (Join-Path $CpuStagingDir "include") -Recurse -Force
}
if (Test-Path (Join-Path $DistDir "lib")) {
    Copy-Item (Join-Path $DistDir "lib") (Join-Path $CpuStagingDir "lib") -Recurse -Force
}
if (Test-Path (Join-Path $RepoRoot "licenses")) {
    Copy-Item (Join-Path $RepoRoot "licenses") (Join-Path $CpuStagingDir "licenses") -Recurse -Force
}

$ExcludeGpuPatterns = @("torch_cuda.dll", "cublas*", "cudnn*", "cufft*", "curand*", "cusolver*", "cusparse*", "nvJitLink*")
Get-ChildItem -Path $ReleaseDir -Filter "*.dll" | ForEach-Object {
    $dllName = $_.Name
    $isGpu = $false
    foreach ($pat in $ExcludeGpuPatterns) {
        if ($dllName -like $pat) {
            $isGpu = $true
            break
        }
    }
    if (-not $isGpu) {
        Sync-FileIncremental $_.FullName (Join-Path $CpuStagingDir $dllName) | Out-Null
    }
}

$TzdCmdCpu = Join-Path $CpuStagingDir "tzd.cmd"
"@echo off`r`nrem TzdLang CLI Launcher`r`n`"%~dp0TzdTools.exe`" %*`r`n" | Set-Content -Path $TzdCmdCpu -Encoding ASCII
Copy-Item (Join-Path $InstallerDir "setup_env.cmd") $CpuStagingDir -Force -ErrorAction SilentlyContinue
Copy-Item (Join-Path $InstallerDir "uninstall.cmd") $CpuStagingDir -Force -ErrorAction SilentlyContinue

$PayloadCpu = Join-Path $InstallerDir "payload_cpu.7z"
Push-Location $CpuStagingDir
try {
    if (Test-Path $PayloadCpu) {
        & $SevenZip u -y -mx=3 $PayloadCpu "TzdTools.exe" "TzdNativeRuntime.hpp" "stdlib" "tzd.dll" "include" "lib" "licenses" | Out-Null
    } else {
        & $SevenZip a -y -mx=3 $PayloadCpu "*" | Out-Null
    }
} finally {
    Pop-Location
}
$CpuPayloadSize = (Get-Item $PayloadCpu).Length / 1MB
Write-Host "  -> CPU Payload compressed: $([Math]::Round($CpuPayloadSize, 1)) MB" -ForegroundColor Green

Write-Host "[5/5] Compiling NSIS Windows Installer (CPU Edition)..." -ForegroundColor Yellow
$NsiCpuScript = Join-Path $InstallerDir "TzdTools_Installer_CPU.nsi"
if (Test-Path $NsiCpuScript) {
    & $MakeNSIS $NsiCpuScript
    $SetupCpuExe = Join-Path $DistDir "TzdTools_Setup_v${Version}_CPU.exe"
    if (Test-Path $SetupCpuExe) {
        $SetupCpuSize = (Get-Item $SetupCpuExe).Length / 1MB
        Write-Host "  -> CPU Installer generated: $SetupCpuExe ($([Math]::Round($SetupCpuSize, 1)) MB)" -ForegroundColor Green
    }
}

Write-Host "============================================================" -ForegroundColor Cyan
Write-Host " Build Complete! Artifacts available in ${DistDir}:" -ForegroundColor Cyan
Write-Host "   $SetupExe" -ForegroundColor Green
if (Test-Path (Join-Path $DistDir "TzdTools_Setup_v${Version}_CPU.exe")) {
    Write-Host "   $(Join-Path $DistDir "TzdTools_Setup_v${Version}_CPU.exe")" -ForegroundColor Green
}
Write-Host "============================================================" -ForegroundColor Cyan
