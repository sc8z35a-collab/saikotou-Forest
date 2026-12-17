#!/usr/bin/env bash
# Typeset a single-channel atlas for the physical, double-line wall plaques.
# The display order is the Letter enum in native/arcade.hpp.
set -eu
cd "$(dirname "$0")/.."
font=$(fc-match -f '%{file}' 'Noto Sans CJK JP:style=Bold')
latin=$(fc-match -f '%{file}' 'DejaVu Sans:style=Book')
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
i=0
while IFS='|' read -r jp en;do
    x=$((512*(i%4)+256))
    y=$((120*(i/4)))
    n=46
    printf "gravity North font '%s' font-size %d kerning 2 fill 'white' text %d,%d '%s'\n" "$font" "$n" "$((x-1024))" "$((y+7))" "$jp" >> "$tmp/layout"
    printf "font '%s' font-size 20 kerning 3.2 fill '#d7d7d7' text %d,%d '%s'\n" "$latin" "$((x-1024))" "$((y+78))" "$en" >> "$tmp/layout"
    i=$((i+1))
done <<'NAMES'
あべのハルカス|ABENO HARUKAS
大阪阿部野橋|OSAKA ABENOBASHI
地下食品館|FOOD HALL
百貨店|DEPARTMENT STORE
中央コンコース|CENTRAL CONCOURSE
総合受付|RECEPTION
防災センター|CONTROL CENTRE
青 磁|CELADON CAFE
美術館|ART MUSEUM
北館|NORTH HALL
ダイニング|DINING
厨房|KITCHEN
天空庭園|SKY GARDEN
都ホテル|MIYAKO HOTEL
オフィス|OFFICES
光の庭|THE ATRIUM
サロン|SALON
メディカルフロア|MEDICAL CENTRE
図書室|LIBRARY
展望ラウンジ|PANORAMA LOUNGE
講堂|AUDITORIUM
クラブラウンジ|CLUB LOUNGE
ハルカス３００|HARUKAS 300
天上回廊|SKY WALK
自家発電室|POWER GENERATION
荷捌き場|LOADING BAY
駐車場|CAR PARK
機械室|PLANT ROOM
エスカレーター|ESCALATORS
エレベーター|LIFTS
給水所|DRINKING WATER
婦人|WOMEN
紳士|MEN
西館|WEST WING
東館|EAST WING
南大阪線|MINAMI OSAKA LINE
風待堂|KAZEMACHI GIFTS
穂波|HONAMI
香彩堂|PARFUMS
海の絹|OCEAN SILK
旅支度|TRAVEL
常設展|COLLECTION
工房|ATELIER
救護室|FIRST AID
お手洗い|RESTROOMS
資源循環設備|BIOGAS RECOVERY
氷蓄熱槽|ICE STORAGE
凪|NAGI SPA
ロビー|LOBBY
非常階段|FIRE STAIR
NAMES
test "$i" -eq 50
magick -size 2048x1560 xc:black -draw "$(cat "$tmp/layout")" -strip -define webp:lossless=true assets/world/arcade.webp
