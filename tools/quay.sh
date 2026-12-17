#!/usr/bin/env bash
# Paint two in-world signs. The ship shelter and the panel use the same
# weathered timber finish. This sheet contains only the ink and faded paper.
set -euo pipefail
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -f "$work"/{a,b}.png; rmdir "$work"' EXIT
magick -size 1600x430 xc:'#e6dec8' -font Noto-Serif-CJK-JP-Bold \
    -fill '#241f1a' -pointsize 361 -gravity Center -annotate -2x-2-572+1 '船' \
    -annotate 1x1-191-8 'の' -annotate -3x-3+166-10 'り' -annotate 2x2+552-4 '場' \
    -resize 1024x256! "$work/a.png"
draw=''
for ((i=0;i<12;i+=1)); do y=$((187+66*i));draw+="line 43,$y 981,$y ";done
for x in 43 227 444 651 824 981;do draw+="line $x,187 $x,913 ";done
magick -size 1024x1024 xc:'#e4e1d4' -fill '#2d312c' -font Noto-Serif-CJK-JP-Bold \
    -pointsize 72 -gravity North -annotate +0+18 '連 絡 船　運 航 時 刻 表' \
    -pointsize 30 -annotate +0+126 '瀬　戸　内　航　路　　　　夏　季　運　航　表' \
    -stroke '#4b4944' -strokewidth 2 -draw "$draw" -stroke none \
    -font Noto-Sans-Mono-CJK-JP -pointsize 33 -gravity NorthWest \
    -annotate +75+193 '　便　　　発　 時 　　着　 時　　　潮 位　　 備 考' \
    -interline-spacing 17 -annotate +84+260 $'　１　　　０６ １５　　　０６ ４５　　 上げ\n　２　　　０７ １０　　　０７ ４０　　　　　　　 平日\n　３　　　０８ ４５　　　０９ １５　　 満潮\n　４　　　１０ ２０　　　１０ ５０\n　５　　　１１ ５０　　　１２ ２０　　 下げ\n　６　　　１３ ３５　　　１４ ０５\n　７　　　１５ １０　　　１５ ４０　　 干潮\n　８　　　１６ ４５　　　１７ １５\n　９　　　１７ ４０　　　１８ １０　　 上げ\n１０　　　１９ １０　　　１９ ４０　　　　　　　 最終' \
    -pointsize 28 -annotate +71+937 '荒天時は欠航となります。　　 　　　　　　　島　嶼　航　運' \
    "$work/b.png"
magick "$work/a.png" "$work/b.png" -append -strip -quality 90 assets/world/quay.webp
