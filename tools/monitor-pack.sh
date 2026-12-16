#!/usr/bin/env bash
# Convert the 25 supplied panel designs to independent, mipmapped ETC2
# compatible layers. The measured inner display is used for framed inputs.
set -euo pipefail
cd "$(dirname "$0")/.."
src="$(realpath "$1")"
out=$(mktemp -d)
mkdir -p "$out/data"
export MAGICK_THREAD_LIMIT=1
python3 - "$src" "$out" <<'PY'
from zipfile import ZipFile
from pathlib import Path
import sys
with ZipFile(sys.argv[1]) as z:
 s=[n for n in z.namelist() if n.lower().endswith(('.jpg','.jpeg','.png')) and not n.startswith('__MACOSX/')]
 assert len(s)==25
 for i,n in enumerate(s):
  (Path(sys.argv[2])/f"{i}.jpg").write_bytes(z.read(n))
PY
for i in {0..24};do
    case "$i" in
        0)  g=2056x1150+331+164;;
        3)  g=2012x1114+360+174;;
        5)  g=2080x1143+319+179;;
        8)  g=2343x1307+191+113;;
        9)  g=2022x1098+352+205;;
        15) g=1915x1084+390+154;;
        16) g=2440x1338+156+79;;
        17) g=2500x1397+121+71;;
        19) g=2414x1320+160+93;;
        21) g=2101x1185+313+170;;
        23) g=1912x1064+401+202;;
        24) g=2024x1112+315+192;;
        *) g=2720x1530+0+0;;
    esac
    w=1280; h=720
    magick "$out/$i.jpg" -crop "$g" +repage -strip -colorspace RGB -resize "${w}x${h}!" -colorspace sRGB -depth 8 "PNG24:$out/map.png"
    : > "$out/data/$i.bin"
    while true;do
        etc1tool "$out/map.png" --encodeNoHeader -o "$out/frame" >/dev/null
        cat "$out/frame" >> "$out/data/$i.bin"
        if ((w==1 && h==1)); then break;fi
        ((w=w>1?w/2:1)); ((h=h>1?h/2:1))
        magick "$out/map.png" -colorspace RGB -resize "${w}x${h}!" -colorspace sRGB -depth 8 "PNG24:$out/map.png"
    done
done
python3 tools/monitor_pack.py --bake "$out" --source "$src"
rm -f "$out/"{0..24}.jpg "$out/data/"{0..24}.bin "$out"/{frame,map.png}
rmdir "$out/data" "$out"
