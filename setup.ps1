$ErrorActionPreference = "Stop"

$root   = Split-Path -Parent $MyInvocation.MyCommand.Path
$sdkDir = Join-Path $root "thirdparty\rexglue-sdk"
$tag    = "v0.10.0"

Write-Host "== X-Men Destiny - ReXGlue project setup ==" -ForegroundColor Cyan

foreach ($tool in @("git", "cmake", "ninja", "clang")) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
        Write-Host "MISSING: $tool not found on PATH." -ForegroundColor Red
        Write-Host "  ReXGlue requires: Clang 18+, CMake 3.25+, Ninja, Visual Studio 2022 (Windows SDK)."
        exit 1
    }
}
Write-Host "Prerequisites OK." -ForegroundColor Green

if (Test-Path (Join-Path $sdkDir ".git")) {
    Write-Host "SDK already cloned at $sdkDir"
} else {
    Write-Host "Cloning ReXGlue SDK ($tag) into thirdparty\rexglue-sdk ..."
    git clone --branch $tag --depth 1 https://github.com/rexglue/rexglue-sdk.git $sdkDir
    if ($LASTEXITCODE -ne 0) { throw "git clone failed" }
}

Write-Host "Initializing SDK submodules (this can take a while) ..."
git -C $sdkDir submodule update --init --recursive --depth 1
if ($LASTEXITCODE -ne 0) { throw "submodule init failed" }

Write-Host "Replacing git symlinks with file copies ..."
$repos = @($sdkDir) + @(git -C $sdkDir submodule foreach --quiet --recursive 'echo $displaypath' | ForEach-Object { Join-Path $sdkDir $_ })
foreach ($repo in $repos) {
    foreach ($entry in @(git -C $repo ls-files -s)) {
        if ($entry -notmatch '^120000 \S+ \d\t(.+)$') { continue }
        $link = Join-Path $repo $Matches[1]
        $item = Get-Item -LiteralPath $link -ErrorAction SilentlyContinue
        if (-not $item -or $item.PSIsContainer -or $item.LinkType -or $item.Length -gt 1024) { continue }
        $source = Join-Path (Split-Path -Parent $link) ((Get-Content -LiteralPath $link -Raw).Trim())
        if (Test-Path -LiteralPath $source -PathType Leaf) {
            Copy-Item -LiteralPath $source -Destination $link -Force
            git -C $repo update-index --assume-unchanged $Matches[1]
        }
    }
}

Write-Host "Applying local SDK patches ..."
& (Join-Path $root "patches\apply_sdk_patches.ps1")
if ($LASTEXITCODE -ne 0) { throw "SDK patch application failed" }

Write-Host ""
Write-Host "Setup complete." -ForegroundColor Green
Write-Host "Next steps:"
Write-Host "  1. Extract your Xbox 360 ISO into .\game\ (entrypoint at game\default.xex)"
Write-Host "  2. Build the port:     cmake --preset win-amd64-release -DREXSDK_DIR=thirdparty\rexglue-sdk ; cmake --build out\build\win-amd64-release"
Write-Host "  3. Build the release:  .\build_release.ps1"
