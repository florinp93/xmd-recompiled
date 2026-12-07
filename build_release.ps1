param(
    [string]$SdkDir = "thirdparty\rexglue-sdk"
)

$ErrorActionPreference = "Stop"

$root      = $PSScriptRoot
$sdk       = Join-Path $root $SdkDir
$gameBuild = Join-Path $root "out\build\win-amd64-release"
$launcherBuild = Join-Path $root "out\build\launcher-release"
$xisoBuild = Join-Path $root "installer\tools\extract-xiso\build"
$stageGame = Join-Path $root "installer\build\xmd\Release"
$stageLauncher = Join-Path $root "installer\build\launcher\Release"
$iscc      = "C:\Program Files (x86)\Inno Setup 6\ISCC.exe"

function Invoke-Step([string]$name, [scriptblock]$block) {
    Write-Host "== $name" -ForegroundColor Cyan
    & $block
    if ($LASTEXITCODE -ne 0) { throw "$name failed" }
}

if (-not (Test-Path $sdk)) { throw "SDK not found at $sdk. Run setup.ps1 first." }
if (-not (Test-Path (Join-Path $root "game\default.xex"))) { throw "game\default.xex not found. Extract the ISO into game\ first." }

Invoke-Step "SDK patches" { & (Join-Path $root "patches\apply_sdk_patches.ps1") -SdkDir $SdkDir }

Invoke-Step "Configure game" {
    cmake --preset win-amd64-release -S $root "-DREXSDK_DIR=$sdk" -DREXGLUE_ENABLE_TRACY=OFF -DREXGLUE_ENABLE_PERF_COUNTERS=OFF
}
Invoke-Step "Build game" { cmake --build $gameBuild --target xmd }

Invoke-Step "Configure launcher" {
    cmake -S (Join-Path $root "launcher") -B $launcherBuild -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_C_COMPILER=clang
}
Invoke-Step "Build launcher" { cmake --build $launcherBuild }

Invoke-Step "Configure extract-xiso" {
    cmake -S (Join-Path $root "tools\extract-xiso") -B $xisoBuild -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang
}
Invoke-Step "Build extract-xiso" { cmake --build $xisoBuild }

Write-Host "== Stage installer files" -ForegroundColor Cyan
foreach ($dir in @($stageGame, $stageLauncher)) {
    New-Item -ItemType Directory -Path $dir -Force | Out-Null
}
foreach ($f in @("xmd.exe", "rexruntime.dll", "rexgpu-xenos.dll")) {
    $src = Join-Path $gameBuild $f
    if (-not (Test-Path $src)) { throw "Missing game binary: $src" }
    Copy-Item $src $stageGame -Force
}
Copy-Item (Join-Path $launcherBuild "xmd_launcher.exe") $stageLauncher -Force

if (-not (Test-Path $iscc)) {
    Write-Host "Inno Setup 6 not found; staged files are in installer\build." -ForegroundColor Yellow
    exit 0
}
Invoke-Step "Compile installer" { & $iscc (Join-Path $root "installer\xmd_installer.iss") }
Write-Host "Installer: installer_output\xmd_installer.exe" -ForegroundColor Green
