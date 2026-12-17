#!/bin/bash
set -eu
repo="$(cd "$(dirname "$0")"/.. && pwd)"
src="$(realpath "$1")"
tmp="$(mktemp -d)"
c++ -std=c++17 -O2 -I"$GLM_ROOT" "$repo/tools/sky.cpp" -o "$tmp/sky"
for item in 'kloofendal_48d_partly_cloudy_puresky 1.65 0' 'kloofendal_misty_morning_puresky 1.0 1' 'qwantani_dusk_2_puresky .68 2' 'qwantani_night_puresky .36 3'; do
    set -- $item
    "$tmp/sky" "$src/$1.hdr" "$2" "$tmp/sky.ppm"
    magick "$tmp/sky.ppm" -strip -quality 94 "$repo/assets/world/sky$3.webp"
done
