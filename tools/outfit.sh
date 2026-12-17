#!/usr/bin/env bash
# Michael's four turnaround views, in the order of the supplied ZIP.
set -euo pipefail
cd "$(dirname "$0")/.."
src="$(realpath "$1")"
t=$(mktemp -d)
export MAGICK_THREAD_LIMIT=1
python3 - "$src" "$t" <<'PY'
import sys,zipfile,pathlib
with zipfile.ZipFile(sys.argv[1]) as z:
 files=[n for n in z.namelist() if n.lower().endswith(('.jpeg','.jpg','.png')) and not n.startswith('__MACOSX/')]
 assert len(files)==4
 for k,n in enumerate(files):
  (pathlib.Path(sys.argv[2])/f'{k}.jpg').write_bytes(z.read(n))
PY
tile(){
    # Drawing coordinates relative to a 1000 pixel front and 800 pixel profiles.
    local h=800
    if [[ "$2" == 3 ]];then h=1000;fi
    local rect="$((2720*$5/h))x$((2720*$6/h))+$((2720*$3/h))+$((2720*$4/h))"
    magick "$t/$2.jpg" -crop "$rect" +repage -resize 320x320! -strip -quality 99 "$t/t$1.png"
}
tile 00 3 248 79 70 111
tile 01 0 210 59 72 93
tile 02 1 168 59 74 93
tile 03 2 198 57 54 71
tile 04 3 208 251 96 87
tile 05 3 209 339 103 66
tile 06 2 174 189 94 149
tile 07 0 117 236 36 74
tile 08 0 185 178 32 140
tile 09 3 209 414 124 63
tile 10 3 199 493 50 159
tile 11 3 203 749 45 48
tile 12 3 192 659 49 69
tile 13 3 361 828 36 94
tile 14 2 163 353 122 32
tile 15 0 215 80 31 18
magick montage "$t"/t*.png -background '#625343' -tile 4x4 -geometry '320x320+0+0' \
    -strip -quality 91 -define webp:method=6 assets/world/michael.webp
test $(($(stat -c%s assets/world/michael.webp)*5)) -le "$(stat -c%s "$src")"
rm -f "$t/"{0..3}.jpg "$t"/t*.png
rmdir "$t"
