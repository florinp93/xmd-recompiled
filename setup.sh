#!/usr/bin/env bash

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
sdk_dir="$root/thirdparty/rexglue-sdk"
tag="v0.10.0"
patch="$root/patches/sdk/rexglue-sdk-v0.10.0.patch"

echo "== X-Men Destiny - ReXGlue project setup =="

for tool in git cmake ninja clang; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "MISSING: $tool not found on PATH." >&2
        echo "  ReXGlue requires: Clang 18+, CMake 3.25+, Ninja." >&2
        exit 1
    fi
done
echo "Prerequisites OK."

if [ -d "$sdk_dir/.git" ]; then
    echo "SDK already cloned at $sdk_dir"
else
    echo "Cloning ReXGlue SDK ($tag) into thirdparty/rexglue-sdk ..."
    git clone --branch "$tag" --depth 1 https://github.com/rexglue/rexglue-sdk.git "$sdk_dir"
fi

echo "Initializing SDK submodules (this can take a while) ..."
git -C "$sdk_dir" submodule update --init --recursive --depth 1

if git -C "$sdk_dir" apply --reverse --check "$patch" 2>/dev/null; then
    echo "SDK patches already applied."
else
    echo "Applying local SDK patches ..."
    git -C "$sdk_dir" apply "$patch"
fi

echo ""
echo "Setup complete."
echo "Next steps:"
echo "  1. Extract your Xbox 360 ISO into ./game/ (entrypoint at game/default.xex)"
echo "  2. Build the port:  cmake --preset linux-amd64-release -DREXSDK_DIR=thirdparty/rexglue-sdk && cmake --build out/build/linux-amd64-release"
