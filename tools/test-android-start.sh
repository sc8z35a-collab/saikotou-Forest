#!/usr/bin/env bash
# Requires a completed tools/build-android.sh and qemu-user on Linux.
set -euo pipefail
cd "$(dirname "$0")/.."
out="${BUILD_DIR:-$PWD/.build/android}"
ndk="${ANDROID_NDK_HOME:-${ANDROID_HOME}/ndk/30.0.16248370}"
cxx="$ndk/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android37-clang++"
objects=()
for src in native/*.cpp;do
    if [[ "$src" != native/android.cpp ]];then
        objects+=("$out/objects/arm64-v8a/${src##*/}.o")
    fi
done
"$cxx" -static -std=c++17 -O3 -DNDEBUG -mtune=cortex-x4 -mbranch-protection=standard \
    -ffunction-sections -fdata-sections -I"${GLM_ROOT:-$out/glm-1.0.1}" -Inative -Itests \
    tests/android_start.cpp "${objects[@]}" -Wl,--gc-sections -lz -o "$out/start-arm64"
qemu-aarch64 -s 1048576 "$out/start-arm64"
