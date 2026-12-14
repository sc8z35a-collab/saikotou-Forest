#!/bin/bash
# Cut UI sprites from the 2048x2048 and 2496x1664 transparent inventory sheets.
set -eu
root="$(cd "$(dirname "$0")"/.. && pwd)"
crop() {
    magick "$1" -crop "$2" +repage -trim +repage -resize 222x222 -background none -gravity center -extent 256x256 -strip -quality 94 "$root/assets/kit/$3.webp"
}
crop "$1" 504x847+1360+243 0
crop "$2" 395x415+154+614 1
crop "$1" 288x652+1140+1212 4
crop "$2" 480x365+1302+120 5
crop "$1" 358x715+590+231 7
for pair in can:2 shell:3 fire:6 nut:8 berries:9 cooked:10 fronds:11 hut:12;do
    inkscape "$root/tools/kit/${pair%:*}.svg" --export-type=png --export-width=512 --export-filename=- | magick png:- -background none -resize 236x236 -gravity center -extent 256x256 -quality 95 "$root/assets/kit/${pair#*:}.webp"
done
