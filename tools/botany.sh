#!/usr/bin/env bash
set -eu
repo="$(cd "$(dirname "$0")"/.. && pwd)"
dest="$repo/assets/flora"
src="$(realpath "$1")"
scratch="$(mktemp -d)"
cd "$scratch"
for d in 'island_tree_01 leaves_diff leaves_alpha' 'shrub_01 Diffuse Alpha' 'fir_tree_01 twig_diff twig_alpha' 'fern_02 Diffuse Alpha' 'grass_medium_01 Diffuse Alpha' 'nettle_plant Diffuse Alpha'; do
    set -- $d
    magick "$src/${1}_$2.jpg" "$src/${1}_$3.jpg" -alpha off -compose CopyOpacity -composite -depth 8 "RGBA:$1.raw"
done
c++ -std=c++17 -O2 -I"$GLM_ROOT" "$repo/tools/botany.cpp" -o bake
./bake
for f in *.bin; do
    magick -size 1024x1024 -depth 8 "RGBA:$f" -resize 512x512 -strip -quality 91 "$dest/${f%.bin}.webp"
done
